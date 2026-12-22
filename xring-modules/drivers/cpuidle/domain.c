// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * domain_idle_gov — OS-Initiated PSCI CPU cluster power domain governor
 *
 * Probes as a platform_driver matching "xring,domain-idle-gov".  The DT
 * overlay lists each managed power domain explicitly (cluster or system
 * scope), so there is no runtime topology walking.
 *
 * Sysfs layout
 * ────────────
 * /sys/devices/system/cpu/xring_idle/domain/
 *     <child-node-name>/
 *         enabled                  allow domain idle (default: 1)
 *         predict_enabled          master gate for history-based prediction
 *         percpu_predict_enabled   also scan per-CPU domain_cpu_predict[]
 *
 */

#include <linux/ktime.h>
#include <linux/kobject.h>
#include <linux/limits.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm_domain.h>
#include <linux/pm_runtime.h>
#include <linux/slab.h>
#include <linux/sysfs.h>
#include <linux/version.h>
#include <linux/suspend.h>
#include <trace/hooks/pm_domain.h>
#include <soc/xring/pm_comm.h>
#include "custom.h"
#include "custom_sysfs.h"
#include "domain.h"
#include "cpu_hotplug_vote.h"

#define CREATE_TRACE_POINTS
#include "domain_trace.h"

/* ── constants ─────────────────────────────────────────────────────────── */

#define NR_HIST_MAX      8
#define HIST_WINDOW_NS   (10LL * NSEC_PER_SEC)	/* recency window for history entries */

/* ── domain type ────────────────────────────────────────────────────────── */

enum domain_type {
	DOMAIN_TYPE_CLUSTER,
	DOMAIN_TYPE_SYSTEM,
};

/* ── data structures ────────────────────────────────────────────────────── */

struct history {
	int          idx;
	unsigned int data[NR_HIST_MAX];
	ktime_t      ts[NR_HIST_MAX];	/* 0 = slot never written (stale) */
};

struct power_domain {
	int                id;
	enum domain_type   type;
	int                enabled;
	int                predict_enabled;
	int                percpu_predict_enabled;    /* cluster domains only */
	int                entered;                   /* domain sleep attempt in flight */
	ktime_t            enter_time;
	ktime_t            exit_time;
	struct history     hist;
	int                hist_slot;                 /* ring index written at PRE_OFF; overwritten at ON */
	struct generic_pm_domain *genpd;              /* the genpd this domain governs */
};

struct domain_genpd_node {
	struct generic_pm_domain *genpd;
	struct platform_device   *vdev;
	struct notifier_block     nb;
	struct power_domain      *domain;             /* owning power_domain instance */
	struct kobject            kobj;               /* sysfs folder for this domain */
	struct list_head          list;
};

struct domain_attribute {
	struct attribute attr;
	ssize_t (*show)(struct power_domain *dom, char *buf);
	ssize_t (*store)(struct power_domain *dom, const char *buf, size_t count);
};

#define DOMAIN_ATTR(_name, _mode, _show, _store) \
	struct domain_attribute domain_attr_##_name = \
		__ATTR(_name, _mode, _show, _store)


static inline struct domain_genpd_node *kobj_to_node(struct kobject *kobj)
{
	return container_of(kobj, struct domain_genpd_node, kobj);
}

/* Global list of all registered domain nodes (for sysfs iteration). */
static LIST_HEAD(domain_genpd_nodes);


/* ── module parameters / global flags ──────────────────────────────────── */

static struct kobject *domain_kobj;

static DEFINE_MUTEX(domain_lock);

/* ── history helpers ────────────────────────────────────────────────────── */

static void domain_update_history(struct history *hist, unsigned int val)
{
	hist->data[hist->idx] = val;
	hist->ts[hist->idx]   = ktime_get();
	hist->idx++;
	if (hist->idx >= NR_HIST_MAX)
		hist->idx = 0;
}

static void domain_update_history_from_times(struct power_domain *dom)
{
	s64 duration_us;

	duration_us = ktime_to_us(ktime_sub(dom->exit_time, dom->enter_time));
	if (duration_us <= 0)
		return;

	/* Replace the potential estimate recorded at PRE_OFF with actual sleep */
	dom->hist.data[dom->hist_slot] = (unsigned int)duration_us;

	dom->enter_time = 0;
	dom->exit_time  = 0;
}

/* ── domain_predict(): history-based sleep prediction ──────────────────── */

/*
 * Returns the predicted sleep duration in microseconds if history supports
 * it, or UINT_MAX to signal "veto domain idle".
 *
 * wakeup_us:    the candidate wakeup timestamp in microseconds.
 * residency_us: the domain state's minimum beneficial sleep duration.
 *               History entries shorter than this indicate unprofitable sleeps.
 */
static unsigned int domain_predict(struct power_domain *dom, s64 now_us,
				    s64 wakeup_us, unsigned int residency_us)
{
	struct history *hist = &dom->hist;
	s64 duration;
	int cnt = 0;
	int i;

	if (wakeup_us <= now_us)
		return 0;

	/* Veto if half or more recent sleeps were shorter than residency —
	 * i.e., the domain idle overhead was historically not worth it.
	 * Skip entries that are older than HIST_WINDOW_NS.
	 */
	duration = wakeup_us - now_us;
	{
		ktime_t cutoff = ktime_sub_ns(ns_to_ktime(now_us * NSEC_PER_USEC), HIST_WINDOW_NS);

		for (i = 0; i < NR_HIST_MAX; i++) {
			if (!hist->ts[i] || ktime_before(hist->ts[i], cutoff))
				continue;	/* stale or too old */
			if (hist->data[i] < residency_us)
				cnt++;
		}
	}

	trace_domain_history(dom->id, duration,
			     hist->data[0], hist->data[1],
			     hist->data[2], hist->data[3],
			     hist->data[4], hist->data[5],
			     hist->data[6], hist->data[7]);

	if (cnt < NR_HIST_MAX / 2)
		return (unsigned int)duration;

	return UINT_MAX;
}

/* ── per-CPU prediction input interface ─────────────────────────────────── */

/*
 * External writers (e.g. a companion cpuidle governor hook) can store their
 * predicted wakeup time here.  The notifier reads this for cluster domains
 * when percpu_predict_enabled is set.  Default KTIME_MAX = "no prediction".
 */
DEFINE_PER_CPU(ktime_t, domain_cpu_predict) = KTIME_MAX;

/* ── domain_pre_off_check(): evaluate whether to allow domain power-off ─── */

/*
 * Called from GENPD_NOTIFY_PRE_OFF.  Returns true to allow, false to veto.
 *
 * The genpd cpu_power_down_ok() governor has already:
 *   1. verified QoS constraints and residency, and
 *   2. stored the aggregated next-hrtimer in genpd->gd->next_hrtimer.
 * We retrieve it via dev_pm_genpd_get_next_hrtimer() and layer our
 * history-based prediction on top as an additional veto.
 *
 * predict_enabled uses next_hrtimer as the wakeup input by default.
 * percpu_predict_enabled additionally scans domain_cpu_predict[] and takes
 * the minimum (cluster domains only).
 */
static bool domain_pre_off_check(struct power_domain *dom,
				  struct domain_genpd_node *node)
{
	struct generic_pm_domain *genpd = node->genpd;
	ktime_t next_hrtimer;
	ktime_t now = ktime_get();
	s64 domain_duration_ns;
	unsigned int state_idx;
	int cpu;

	/* Retrieve aggregated next wakeup set by cpu_power_down_ok() */
	next_hrtimer = dev_pm_genpd_get_next_hrtimer(&node->vdev->dev);
	if (next_hrtimer == KTIME_MAX)
		return true;  /* no constraint, allow */

	domain_duration_ns = ktime_to_ns(ktime_sub(next_hrtimer, now));
	if (domain_duration_ns <= 0)
		return false;

	/*
	 * Residency check omitted: cpu_power_down_ok() already verified
	 * domain_duration_ns >= residency_ns + latency_ns before firing
	 * GENPD_NOTIFY_PRE_OFF, so a re-check here can never trigger.
	 */

	/*
	 * Record this opportunity in history before any prediction decision.
	 * If prediction later allows and the domain actually sleeps, the slot
	 * is overwritten with the measured duration at GENPD_NOTIFY_ON.
	 * If prediction vetoes, the potential duration stays as the record.
	 */
	unsigned int potential_us = (unsigned int)(domain_duration_ns / NSEC_PER_USEC);

	domain_update_history(&dom->hist, potential_us);
	dom->hist_slot = (dom->hist.idx - 1 + NR_HIST_MAX) % NR_HIST_MAX;

	state_idx = genpd->state_idx;

	/* History-based prediction — cluster domains */
	if (dom->predict_enabled && dom->type == DOMAIN_TYPE_CLUSTER) {
		s64 now_us = ktime_to_us(now);
		s64 domain_wakeup_us = ktime_to_us(next_hrtimer);
		s64 wakeup_us = domain_wakeup_us;
		unsigned int predicted_us;
		unsigned int residency_us = (unsigned int)
			(genpd->states[state_idx].residency_ns / NSEC_PER_USEC);

		/*
		 * If percpu prediction is enabled, find the earliest fresh
		 * per-CPU cpuidle prediction and take the min with the kernel
		 * timer.  Discard stale entries (t_us <= now_us).
		 */
		if (dom->percpu_predict_enabled) {
			s64 earliest_predict_us = S64_MAX;

			for_each_cpu_and(cpu, genpd->cpus, cpu_online_mask) {
				ktime_t t = per_cpu(domain_cpu_predict, cpu);

				if (t != KTIME_MAX) {
					s64 t_us = ktime_to_us(t);

					if (t_us > now_us &&
					    t_us < earliest_predict_us)
						earliest_predict_us = t_us;
				}
			}

			if (earliest_predict_us != S64_MAX)
				wakeup_us = min(earliest_predict_us,
						domain_wakeup_us);
		}

		predicted_us = domain_predict(dom, now_us, wakeup_us, residency_us);
		if (predicted_us == UINT_MAX)
			return false;
	}

	/* History-based prediction — system domains use next_hrtimer only */
	if (dom->type == DOMAIN_TYPE_SYSTEM)
		/* no action */
		return false;

	trace_domain_select(dom->id, state_idx, domain_duration_ns,
			    (unsigned int)ktime_to_us(now));

	return true;
}

/* ── genpd power notifier ───────────────────────────────────────────────── */

static int domain_genpd_notify(struct notifier_block *nb,
				unsigned long action, void *data)
{
	struct domain_genpd_node *node =
		container_of(nb, struct domain_genpd_node, nb);
	struct power_domain *dom = node->domain;

	/*
	 * Guard against corrupted pointers. Should never fire if probe()
	 * and remove() are paired correctly.
	 */
	if (WARN_ON_ONCE(!dom))
		return NOTIFY_OK;

	switch (action) {
	case GENPD_NOTIFY_PRE_OFF:
		/*
		 * Veto decision.  Returning NOTIFY_BAD causes
		 * _genpd_power_off() to roll back.
		 */
		if (READ_ONCE(suspend_in_progress))
			return NOTIFY_OK;

		if (!dom->enabled)
			return NOTIFY_BAD;
		if (!domain_pre_off_check(dom, node))
			return NOTIFY_BAD;
		return NOTIFY_OK;

	case GENPD_NOTIFY_OFF:
		if (dom->type == DOMAIN_TYPE_SYSTEM &&
		    READ_ONCE(suspend_in_progress))
			xr_sys_pm_s2idle_enter();

		/* Domain actually powered off — record enter time, cancel retry */
		if (!READ_ONCE(suspend_in_progress) &&
		    dom->type == DOMAIN_TYPE_CLUSTER) {
			dom->enter_time = ktime_get();
			dom->entered    = 1;
		}

		return NOTIFY_OK;

	case GENPD_NOTIFY_ON:
		/* Domain powered back on — record exit, update history */
		if (dom->entered) {
			dom->exit_time = ktime_get();
			dom->entered   = 0;
			domain_update_history_from_times(dom);
		}

		if (dom->type == DOMAIN_TYPE_SYSTEM &&
		    READ_ONCE(suspend_in_progress))
			xr_sys_pm_s2idle_exit();

		return NOTIFY_OK;

	default:
		return NOTIFY_OK;
	}
}

/* ── per-domain sysfs ───────────────────────────────────────────────────── */

static ssize_t enabled_show(struct power_domain *dom, char *buf)
{
	return sysfs_emit(buf, "%u\n", dom->enabled);
}

static ssize_t enabled_store(struct power_domain *dom,
			      const char *buf, size_t count)
{
	unsigned int val;

	if (kstrtouint(buf, 0, &val))
		return -EINVAL;

	mutex_lock(&domain_lock);
	dom->enabled = val ? 1 : 0;
	mutex_unlock(&domain_lock);

	return (ssize_t)count;
}

static ssize_t predict_enabled_show(struct power_domain *dom, char *buf)
{
	return sysfs_emit(buf, "%u\n", dom->predict_enabled);
}

static ssize_t predict_enabled_store(struct power_domain *dom,
				      const char *buf, size_t count)
{
	unsigned int val;

	if (kstrtouint(buf, 0, &val))
		return -EINVAL;

	mutex_lock(&domain_lock);
	dom->predict_enabled = val ? 1 : 0;
	mutex_unlock(&domain_lock);

	return (ssize_t)count;
}

static ssize_t percpu_predict_enabled_show(struct power_domain *dom, char *buf)
{
	return sysfs_emit(buf, "%u\n", dom->percpu_predict_enabled);
}

static ssize_t percpu_predict_enabled_store(struct power_domain *dom,
					     const char *buf, size_t count)
{
	unsigned int val;

	if (kstrtouint(buf, 0, &val))
		return -EINVAL;

	mutex_lock(&domain_lock);
	dom->percpu_predict_enabled = val ? 1 : 0;
	mutex_unlock(&domain_lock);

	return (ssize_t)count;
}

static DOMAIN_ATTR(predict_enabled, 0644,
		   predict_enabled_show, predict_enabled_store);
static DOMAIN_ATTR(enabled, 0644, enabled_show, enabled_store);
static DOMAIN_ATTR(percpu_predict_enabled, 0644,
		   percpu_predict_enabled_show, percpu_predict_enabled_store);

static struct attribute *domain_node_attrs[] = {
	&domain_attr_enabled.attr,
	&domain_attr_predict_enabled.attr,
	&domain_attr_percpu_predict_enabled.attr,
	NULL,
};
ATTRIBUTE_GROUPS(domain_node);

/* sysfs_ops for the per-domain kobject type */
static ssize_t domain_node_attr_show(struct kobject *kobj,
				      struct attribute *attr, char *buf)
{
	struct domain_genpd_node *node = kobj_to_node(kobj);
	struct domain_attribute  *da   =
		container_of(attr, struct domain_attribute, attr);

	if (!da->show)
		return -EIO;
	return da->show(node->domain, buf);
}

static ssize_t domain_node_attr_store(struct kobject *kobj,
				       struct attribute *attr,
				       const char *buf, size_t count)
{
	struct domain_genpd_node *node = kobj_to_node(kobj);
	struct domain_attribute  *da   =
		container_of(attr, struct domain_attribute, attr);

	if (!da->store)
		return -EIO;
	return da->store(node->domain, buf, count);
}

static const struct sysfs_ops domain_node_sysfs_ops = {
	.show  = domain_node_attr_show,
	.store = domain_node_attr_store,
};

static void domain_node_kobj_release(struct kobject *kobj)
{
	/* The kobject is embedded in domain_genpd_node; nothing to free here.
	 * The node itself is freed by domain_detach_all().
	 */
}

static struct kobj_type domain_node_ktype = {
	.release        = domain_node_kobj_release,
	.sysfs_ops      = &domain_node_sysfs_ops,
	.default_groups = domain_node_groups,
};

/* ── global sysfs ───────────────────────────────────────────────────────── */

static int domain_sysfs_init(void)
{
	struct domain_genpd_node *node;
	int ret;

	if (!root_kobj)
		return -EINVAL;

	domain_kobj = kobject_create_and_add("domain", &root_kobj->kobj);
	if (!domain_kobj)
		return -ENOMEM;

	list_for_each_entry(node, &domain_genpd_nodes, list) {

		ret = kobject_init_and_add(&node->kobj, &domain_node_ktype,
					   domain_kobj,
					   "%s", node->genpd->name);
		if (ret) {
			pr_err("domain_idle_gov: sysfs init failed for '%s': %d\n",
			       node->genpd->name, ret);
			goto err_unwind;
		}
	}

	return 0;

err_unwind:
	list_for_each_entry(node, &domain_genpd_nodes, list) {
		if (node->kobj.state_initialized)
			kobject_put(&node->kobj);
	}
	kobject_put(domain_kobj);
	domain_kobj = NULL;
	return ret;
}

static void domain_sysfs_exit(void)
{
	struct domain_genpd_node *node;

	list_for_each_entry(node, &domain_genpd_nodes, list) {
		if (node->kobj.state_initialized)
			kobject_put(&node->kobj);
	}

	if (domain_kobj) {
		kobject_put(domain_kobj);
		domain_kobj = NULL;
	}
}

/* ── virtual device attachment ──────────────────────────────────────────── */

/*
 * domain_attach_one_genpd() — attach a single always-suspended virtual device
 * to a genpd and register a power notifier for it.
 *
 * @args:    OF phandle args pointing to the target genpd node
 * @dom:     the power_domain instance for this DT domain child node
 * @dev_id:  unique platform_device id (domain->id is sufficient)
 */
static int domain_attach_one_genpd(const struct of_phandle_args *args,
				    struct power_domain *dom, int dev_id)
{
	struct generic_pm_domain *genpd;
	struct domain_genpd_node *node;
	struct platform_device   *pdev;
	int ret;

	node = kzalloc(sizeof(*node), GFP_KERNEL);
	if (!node)
		return -ENOMEM;

	pdev = platform_device_alloc("domain-idle-gov-obs", dev_id);
	if (!pdev) {
		ret = -ENOMEM;
		goto err_free_node;
	}

	ret = platform_device_add(pdev);
	if (ret)
		goto err_put_pdev;

	/*
	 * of_genpd_add_device() resolves the phandle to a genpd and attaches
	 * the device to it.  Returns -EPROBE_DEFER if the provider is not
	 * ready yet.
	 */
	ret = of_genpd_add_device(args, &pdev->dev);
	if (ret)
		goto err_del_pdev;

	/* Recover the genpd pointer from the now-attached pm_domain. */
	genpd = pd_to_genpd(pdev->dev.pm_domain);

	/*
	 * Enable runtime PM then immediately mark suspended.
	 * Usage count stays at zero → never blocks genpd power-off.
	 */
	pm_runtime_enable(&pdev->dev);
	pm_runtime_set_suspended(&pdev->dev);

	node->nb.notifier_call = domain_genpd_notify;
	ret = dev_pm_genpd_add_notifier(&pdev->dev, &node->nb);
	if (ret)
		goto err_pm_disable;

	dom->genpd   = genpd;
	node->genpd  = genpd;
	node->vdev   = pdev;
	node->domain = dom;
	list_add_tail(&node->list, &domain_genpd_nodes);

	pr_info("domain_idle_gov: domain %d (%s) attached observer to genpd '%s'\n",
		dom->id,
		dom->type == DOMAIN_TYPE_CLUSTER ? "cluster" : "system",
		genpd->name);
	return 0;

err_pm_disable:
	pm_runtime_disable(&pdev->dev);
	pm_genpd_remove_device(&pdev->dev);
err_del_pdev:
	platform_device_del(pdev);
err_put_pdev:
	platform_device_put(pdev);
err_free_node:
	kfree(node);
	return ret;
}

static void domain_detach_all(void)
{
	struct domain_genpd_node *node, *tmp;

	list_for_each_entry_safe(node, tmp, &domain_genpd_nodes, list) {
		dev_pm_genpd_remove_notifier(&node->vdev->dev);
		pm_runtime_disable(&node->vdev->dev);
		pm_genpd_remove_device(&node->vdev->dev);
		platform_device_unregister(node->vdev);
		list_del(&node->list);
		kfree(node->domain);
		kfree(node);
	}
}

/* ── platform driver probe / remove ────────────────────────────────────── */

static int domain_probe_one_child(struct device_node *child, int id)
{
	struct of_phandle_args args;
	struct power_domain *dom;
	const char *type_str;
	int ret;

	ret = of_parse_phandle_with_args(child, "power-domains",
					 "#power-domain-cells", 0, &args);
	if (ret) {
		pr_err("domain_idle_gov: child '%s': missing power-domains: %d\n",
		       child->name, ret);
		return ret;
	}

	dom = kzalloc(sizeof(*dom), GFP_KERNEL);
	if (!dom) {
		of_node_put(args.np);
		return -ENOMEM;
	}

	dom->id      = id;
	dom->enabled = 1;  /* enabled by default; writable via sysfs */

	/* xring,type: "cluster" or "system" (default: cluster) */
	ret = of_property_read_string(child, "xring,type", &type_str);
	if (ret == 0 && strcmp(type_str, "system") == 0)
		dom->type = DOMAIN_TYPE_SYSTEM;
	else
		dom->type = DOMAIN_TYPE_CLUSTER;

	/* xring,predict-enabled: enables history prediction via next_hrtimer */
	dom->predict_enabled = of_property_read_bool(child,
						      "xring,predict-enabled");

	/*
	 * xring,percpu-predict-enabled: additionally scan domain_cpu_predict[].
	 * Only meaningful for cluster domains; silently ignored for system ones.
	 */
	dom->percpu_predict_enabled =
		of_property_read_bool(child, "xring,percpu-predict-enabled");

	/*
	 * domain_attach_one_genpd() calls of_genpd_add_device() internally.
	 * It returns -EPROBE_DEFER if the genpd provider is not ready yet.
	 * dom->genpd is set inside after the genpd is resolved.
	 */
	ret = domain_attach_one_genpd(&args, dom, id);
	of_node_put(args.np);
	if (ret) {
		kfree(dom);
		return ret;
	}

	return 0;
}

static int domain_idle_gov_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	struct device_node *child;
	int id = 0;
	int ret;

	if (!np)
		return -ENODEV;

	for_each_child_of_node(np, child) {
		ret = domain_probe_one_child(child, id);
		if (ret) {
			of_node_put(child);
			domain_detach_all();
			return ret;
		}
		id++;
	}

	if (id == 0) {
		dev_warn(&pdev->dev, "no domain child nodes found in DT\n");
		return -ENODEV;
	}

	ret = domain_sysfs_init();
	if (ret) {
		dev_err(&pdev->dev, "sysfs init failed: %d\n", ret);
		domain_detach_all();
		return ret;
	}

	dev_info(&pdev->dev, "registered %d domain(s)\n", id);
	return 0;
}

static void domain_idle_gov_remove(struct platform_device *pdev)
{
	domain_sysfs_exit();
	domain_detach_all();

	dev_info(&pdev->dev, "unregistered\n");
}

#if (KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE)
static void cpu_domain_power_down_ok(void *unused, struct generic_pm_domain *genpd,
				     bool *ret, bool *done)
{
	struct domain_genpd_node *node;
	struct power_domain *dom;
	int cpu;

#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
	list_for_each_entry(node, &domain_genpd_nodes, list) {
		if (node->genpd == genpd)
			break;
	}
	if (&node->list == &domain_genpd_nodes)
		return;  /* not one of our domains */

	dom = node->domain;
	if (dom->type == DOMAIN_TYPE_CLUSTER) {
		if (is_idle_wa_triggered(genpd->cpus))
			goto done;

		for_each_cpu_and(cpu, genpd->cpus, cpu_online_mask) {
			if (!cpu_halted(cpu))
				return;
		}

done:
		genpd->state_idx = genpd->state_count - 1;
		genpd->gd->next_hrtimer = ktime_set(KTIME_SEC_MAX, 0);
		genpd->gd->last_enter = ktime_get();
		genpd->gd->reflect_residency = false;
		*ret = true;
		*done = true;
		trace_domain_pd_ok(genpd->cpus);
	}
#endif
}
#endif

/* ── platform driver wiring ─────────────────────────────────────────────── */

static const struct of_device_id domain_idle_gov_of_match[] = {
	{ .compatible = "xring,domain-idle-gov" },
	{ /* sentinel */ },
};
MODULE_DEVICE_TABLE(of, domain_idle_gov_of_match);

static struct platform_driver domain_idle_gov_driver = {
	.probe  = domain_idle_gov_probe,
	.remove = domain_idle_gov_remove,
	.driver = {
		.name           = "domain-idle-gov",
		.of_match_table = domain_idle_gov_of_match,
	},
};

int domain_idle_gov_init(void)
{
#if (KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE)
	register_trace_android_vh_cpu_domain_power_down_ok(cpu_domain_power_down_ok, NULL);
#endif

	return platform_driver_register(&domain_idle_gov_driver);
}

void domain_idle_gov_exit(void)
{
	platform_driver_unregister(&domain_idle_gov_driver);
}
