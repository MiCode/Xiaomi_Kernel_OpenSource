// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#define pr_fmt(fmt)	KBUILD_MODNAME ": " fmt

#include <linux/version.h>
#include <linux/cpu.h>
#include <linux/module.h>
#include <linux/tick.h>
#include <linux/ktime.h>
#include <trace/events/ipi.h>
#include <trace/events/power.h>
#include <trace/hooks/cpuidle.h>

#include "custom_sysfs.h"
#include "custom_util.h"
#include "domain.h"
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MAPE_GOVERNOR)
#include "mape.h"
#endif
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MENU_GOVERNOR)
#include "menu.h"
#endif

#define CREATE_TRACE_POINTS
#include "trace.h"

struct algo_ops *algo_ops[ALGO_MAX];

bool suspend_in_progress;

/* ── tracepoint handlers ─────────────────────────────────────────────────── */

/**
 * custom_suspend_trace - function to track the entrance and exit of system suspend
 */
static void custom_suspend_trace(void *unused, const char *action,
				 int event, bool start)
{
	if (start && !strcmp("dpm_suspend_late", action)) {
		WRITE_ONCE(suspend_in_progress, true);
		return;
	}

	if (!start && !strcmp("dpm_resume_early", action))
		WRITE_ONCE(suspend_in_progress, false);
}

/**
 * custom_ipi_raise - function to track the occurance of IPI events
 */
static void custom_ipi_raise(void *ignore, const struct cpumask *mask, const char *unused)
{
	int cpu;
	struct custom_device *custom;

	if (READ_ONCE(suspend_in_progress))
		return;

	for_each_cpu_and(cpu, mask, cpu_possible_mask) {
		custom = per_cpu_ptr(&custom_idle_device, cpu);

		atomic_set(&custom->ipi_pending, true);
	}
}

/**
 * custom_ipi_entry - function to track the IPI entry
 */
static void custom_ipi_entry(void *ignore, const char *unused)
{
	struct custom_device *custom;

	if (READ_ONCE(suspend_in_progress))
		return;

	custom = this_cpu_ptr(&custom_idle_device);

	atomic_set(&custom->ipi_pending, false);
}

/**
 * custom_idle_enter - function to track the entrance of idle events.
 * it will over-write the state to enter if necessary
 */
static void custom_idle_enter(void *unused, int *state, struct cpuidle_device *dev)
{
	struct custom_device *device = this_cpu_ptr(&custom_idle_device);

	if (*state == 0)
		return;

	/* Restrict to WFI state if there is an IPI pending on current CPU */
	if (atomic_read(&device->ipi_pending)) {
		*state = 0;
		device->reason = IPI;
	}
}

/* ── module init/exit ────────────────────────────────────────────────────── */

static int custom_init(void)
{
	int ret;

	ret = custom_sysfs_init();
	if (ret)
		return ret;

	ret = register_trace_suspend_resume(custom_suspend_trace, NULL);
	if (ret)
		goto err_sysfs;

	ret = register_trace_ipi_raise(custom_ipi_raise, NULL);
	if (ret)
		pr_warn("xring: failed to register ipi_raise trace\n");

	ret = register_trace_ipi_entry(custom_ipi_entry, NULL);
	if (ret)
		pr_warn("xring: failed to register ipi_entry trace\n");

	ret = register_trace_prio_android_vh_cpu_idle_enter(custom_idle_enter, NULL, INT_MIN);
	if (ret)
		pr_warn("xring: failed to register cpu_idle_enter trace\n");

	return 0;

err_sysfs:
	custom_sysfs_exit();
	return ret;
}

static void custom_exit(void)
{
	custom_sysfs_exit();

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_DOMAIN_GOVERNOR)
	domain_idle_gov_exit();
#endif

	unregister_trace_suspend_resume(custom_suspend_trace, NULL);
	unregister_trace_ipi_raise(custom_ipi_raise, NULL);
	unregister_trace_ipi_entry(custom_ipi_entry, NULL);
	unregister_trace_android_vh_cpu_idle_enter(custom_idle_enter, NULL);
}

/* ── default algo_ops (fallback when no algorithm is built) ────────────── */

static int default_select(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			  bool *stop_tick)
{
	ktime_t delta_tick;
	s64 next_timer_us;
	s64 latency_us;
	int lowest;

	latency_us = ktime_to_us(cpuidle_governor_latency_req(dev->cpu));
	if (latency_us < 0)
		latency_us = 0;

	next_timer_us = ktime_to_us(tick_nohz_get_sleep_length(&delta_tick));
	if (next_timer_us < 0)
		next_timer_us = 0;

	return custom_find_deepest_state(drv, dev, next_timer_us, latency_us, &lowest);
}

static void default_reflect(struct cpuidle_device *dev, int state)
{
}

static struct algo_ops default_algo_ops = {
	.name = "default",
	.select = default_select,
	.reflect = default_reflect,
};

/* ── xring governor ──────────────────────────────────────────────────────── */

static int xring_select(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			bool *stop_tick)
{
	struct custom_device *cdev = this_cpu_ptr(&custom_idle_device);
	int cluster = cdev->cluster;
	enum algo_id new_algo = READ_ONCE(cluster_algo[cluster]);

	if (unlikely(cdev->active_algo != new_algo)) {
		if (algo_ops[cdev->active_algo] &&
		    algo_ops[cdev->active_algo]->deactivate)
			algo_ops[cdev->active_algo]->deactivate(dev);

		if (algo_ops[new_algo] && algo_ops[new_algo]->activate)
			algo_ops[new_algo]->activate(dev);

		cdev->active_algo = new_algo;
	}

	if (unlikely(!algo_ops[new_algo]))
		return -EINVAL;

	cdev->selected_algo = new_algo;
	return algo_ops[new_algo]->select(drv, dev, stop_tick);
}

static void xring_reflect(struct cpuidle_device *dev, int state)
{
	enum algo_id algo = __this_cpu_read(custom_idle_device.selected_algo);

	if (likely(algo_ops[algo]))
		algo_ops[algo]->reflect(dev, state);
}

static int xring_enable_device(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct custom_device *cdev = per_cpu_ptr(&custom_idle_device, dev->cpu);
	int cluster = cdev->cluster;
	enum algo_id default_algo = READ_ONCE(cluster_algo[cluster]);
	int i, ret;

	/* Create common per-CPU kobject (stat, ret_mode, allowed_depth)
	 * and per-state kobjects with residency/latency attrs.
	 */
	ret = custom_create_state_attr(drv, dev);
	if (ret)
		return ret;

	/* Eager: init all compiled-in algorithms */
	for (i = 0; i < ALGO_MAX; i++) {
		if (algo_ops[i] && algo_ops[i]->enable) {
			ret = algo_ops[i]->enable(drv, dev);
			if (ret) {
				/* Roll back previously enabled algos */
				while (--i >= 0) {
					if (algo_ops[i] && algo_ops[i]->disable)
						algo_ops[i]->disable(drv, dev);
				}
				custom_remove_state_attr(drv, dev);
				return ret;
			}
		}
	}

	/* Activate the cluster's default algorithm */
	cdev->active_algo   = default_algo;
	cdev->selected_algo = default_algo;
	if (algo_ops[default_algo] && algo_ops[default_algo]->activate)
		algo_ops[default_algo]->activate(dev);

	return 0;
}

static void xring_disable_device(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct custom_device *cdev = per_cpu_ptr(&custom_idle_device, dev->cpu);
	int i;

	if (algo_ops[cdev->active_algo] &&
	    algo_ops[cdev->active_algo]->deactivate)
		algo_ops[cdev->active_algo]->deactivate(dev);

	for (i = 0; i < ALGO_MAX; i++) {
		if (algo_ops[i] && algo_ops[i]->disable)
			algo_ops[i]->disable(drv, dev);
	}

	custom_remove_state_attr(drv, dev);
}

static struct cpuidle_governor xring_governor = {
	.name    = "xring",
	.rating  = 50,
	.enable  = xring_enable_device,
	.disable = xring_disable_device,
	.select  = xring_select,
	.reflect = xring_reflect,
};

static int __init cpuidle_init(void)
{
	int ret;

	/*
	 * custom_init() cleans up its own partial state on failure, so do NOT
	 * call custom_exit() if it returns an error — that would double-put
	 * the kobjects custom_init already released internally.
	 */
	ret = custom_init();
	if (ret)
		return ret;

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_DOMAIN_GOVERNOR)
	ret = domain_idle_gov_init();
	if (ret)
		goto error;
#endif

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MENU_GOVERNOR)
	ret = menu_init();
	if (ret)
		goto error;
	algo_ops[ALGO_MENU] = &menu_algo_ops;
#endif

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MAPE_GOVERNOR)
	ret = mape_init();
	if (ret)
		goto error;

	algo_ops[ALGO_MAPE] = &mape_algo_ops;
#endif

	/* Fallback: if no algorithm is built for a slot, use the default */
	if (!algo_ops[ALGO_MENU])
		algo_ops[ALGO_MENU] = &default_algo_ops;
	if (!algo_ops[ALGO_MAPE])
		algo_ops[ALGO_MAPE] = &default_algo_ops;

	ret = cpuidle_register_governor(&xring_governor);
	if (ret)
		goto error;

	return 0;

error:
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MAPE_GOVERNOR)
	if (algo_ops[ALGO_MAPE])
		mape_exit();
#endif
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MENU_GOVERNOR)
	if (algo_ops[ALGO_MENU])
		menu_exit();
#endif

	custom_exit();
	return ret;
}
module_init(cpuidle_init);

MODULE_DESCRIPTION("XRing CPU Idle Governor");
MODULE_LICENSE("GPL");
#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
MODULE_SOFTDEP("pre: sched-walt");
#endif
