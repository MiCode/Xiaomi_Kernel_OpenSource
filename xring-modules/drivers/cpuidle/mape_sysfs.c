// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#include "mape.h"
#include "mape_agent.h"
#include "custom.h"
#include "custom_sysfs.h"
#include <linux/mutex.h>


unsigned int lookback_window_us __read_mostly = 10000;
unsigned int long_exec_us __read_mostly = 1000;
unsigned int shallow_wakeup_thres __read_mostly = 3;

/*
 * agent_conf_thres: minimum winning score for a behavioral agent to override
 * the timer constraint. When highest < agent_conf_thres — either because no
 * behavioral agent made a prediction (highest == -1) or the best prediction
 * was not yet confident enough — the governor falls back to timer_state and
 * treats next_timer_us as the authoritative duration.
 *
 * Default SCORE_STEP / 2 = 50: roughly one correct prediction required before
 * a behavioral agent is trusted over the hardware timer.
 */
unsigned int agent_conf_thres __read_mostly = SCORE_STEP / 2;

/*
 * idle_floor_enable / idle_floor_streak: when enabled, the idle-agent's
 * historical sleep prediction is used as a floor for the selected idle state,
 * but only when the winning agent has accumulated at least idle_floor_streak
 * consecutive too-shallow predictions. This avoids false triggers on workload
 * transitions where the idle history has not yet caught up.
 */
int idle_floor_enable __read_mostly = 1;
unsigned int idle_floor_streak __read_mostly = 2;
int agent_irq_enable __read_mostly;
int agent_sched_enable __read_mostly = true;

int prep_enable __read_mostly = true;
int prep_report_wakeup __read_mostly = true;
int prep_period_us __read_mostly = 500;
int prep_target_freq __read_mostly = FREQ_120HZ;
int prep_freq_thres __read_mostly = FREQ_THRES;
cpumask_t prep_active_mask __read_mostly;

/* xring_idle/mape/ global kobject */
static struct custom_kobj *mape_global_kobj;

/* mape/cpu{N}/ per-CPU kobject */
static DEFINE_PER_CPU(struct custom_kobj *, mape_per_cpu_kobj);

/* mape/cpu{N}/state{M}/ per-CPU per-state kobject pointers */
static DEFINE_PER_CPU(struct custom_kobj * [CPUIDLE_STATE_MAX], mape_state_kobj_ptrs);

/* Use common ktypes from custom_sysfs.c */
static ssize_t store_prep_active_mask(struct cpuidle_driver *drv,
				      struct cpuidle_device *dev,
				      int idx, const char *buf, size_t count)
{
	unsigned long bitmask = 0xFF;
	int ret;

	ret = kstrtoul(buf, 0, &bitmask);
	if (ret < 0)
		return ret;

	cpumask_and(&prep_active_mask, to_cpumask(&bitmask), cpu_possible_mask);

	return count;
}

static ssize_t show_prep_active_mask(struct cpuidle_driver *drv,
				     struct cpuidle_device *dev,
				     int idx, char *buf)
{
	int ret;

	ret = scnprintf(buf, PAGE_SIZE, "0x%lx\n", (*(cpumask_bits(&prep_active_mask))));

	return ret;
}

custom_attr_value_rw(lookback_window_us);
custom_attr_value_rw(shallow_wakeup_thres);
custom_attr_value_rw(long_exec_us);
custom_attr_value_rw(prep_enable);
custom_attr_value_rw(prep_report_wakeup);
custom_attr_value_rw(prep_period_us);
custom_attr_value_rw(prep_target_freq);
custom_attr_value_rw(prep_freq_thres);
custom_attr_value_rw(agent_conf_thres);
custom_attr_value_rw(idle_floor_enable);
custom_attr_value_rw(idle_floor_streak);
custom_attr_value_rw(agent_irq_enable);
custom_attr_value_rw(agent_sched_enable);
custom_idle_attr_rw(prep_active_mask);

static struct attribute *mape_attrs[] = {
	&attr_custom_lookback_window_us.attr,
	&attr_custom_shallow_wakeup_thres.attr,
	&attr_custom_long_exec_us.attr,
	&attr_custom_prep_enable.attr,
	&attr_custom_prep_report_wakeup.attr,
	&attr_custom_prep_period_us.attr,
	&attr_custom_prep_target_freq.attr,
	&attr_custom_prep_freq_thres.attr,
	&attr_custom_agent_conf_thres.attr,
	&attr_custom_idle_floor_enable.attr,
	&attr_custom_idle_floor_streak.attr,
	&attr_custom_prep_active_mask.attr,
	&attr_custom_agent_irq_enable.attr,
	&attr_custom_agent_sched_enable.attr,
	NULL
};
ATTRIBUTE_GROUPS(mape);


static ssize_t store_target_irq(struct cpuidle_driver *drv,
				struct cpuidle_device *dev,
				int idx, const char *buf, size_t count)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);
	int val;
	int ret;

	ret = kstrtoint(buf, 0, &val);
	if (ret < 0)
		return ret;

	data->target_irq = val;

	return count;
}

static ssize_t show_target_irq(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       int idx, char *buf)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);

	return sprintf(buf, "%d\n", data->target_irq);
}

custom_idle_attr_rw(target_irq);

static ssize_t show_prep_stat(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev,
			      int idx, char *buf)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);
	unsigned int total_hit = data->prep_hit + data->shallow_prep_hit;
	unsigned int hit_pct = data->prep_armed ?
		total_hit * 100 / data->prep_armed : 0;
	unsigned int normal_shallow = data->shallow_armed - data->shallow_prep_wait;
	unsigned int underest_pct = normal_shallow ?
		data->shallow_underest * 100 / normal_shallow : 0;
	ssize_t n = 0;

	/* prep timer row: label + 5 columns */
	n += scnprintf(buf + n, PAGE_SIZE - n, "%16s %8s %8s %10s %8s\n",
		"", "armed", "hit", "late_hit", "hit%");
	n += scnprintf(buf + n, PAGE_SIZE - n,
		"%-16s %8u %8u %10u %7u%%\n",
		"prep timer:", data->prep_armed, data->prep_hit,
		data->shallow_prep_hit, hit_pct);
	n += scnprintf(buf + n, PAGE_SIZE - n, "\n");

	/* shallow mon row: label + 4 columns */
	n += scnprintf(buf + n, PAGE_SIZE - n, "%16s %8s %12s %10s %12s\n",
		"", "armed", "prep_wait", "underest", "underest%");
	n += scnprintf(buf + n, PAGE_SIZE - n,
		"%-16s %8u %12u %10u %11u%%\n",
		"shallow mon:", data->shallow_armed, data->shallow_prep_wait,
		data->shallow_underest, underest_pct);
	return n;
}

static ssize_t store_prep_stat(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       int idx, const char *buf, size_t count)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);

	data->prep_armed        = 0;
	data->prep_hit          = 0;
	data->shallow_armed     = 0;
	data->shallow_prep_wait = 0;
	data->shallow_prep_hit  = 0;
	data->shallow_underest  = 0;
	return count;
}
custom_idle_attr_rw(prep_stat);

static struct attribute *mape_cpu_attrs[] = {
	&attr_custom_target_irq.attr,
	&attr_custom_prep_stat.attr,
	NULL
};
ATTRIBUTE_GROUPS(mape_cpu);

static ssize_t store_prep_time(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       int idx, const char *buf, size_t count)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);
	int val;

	if (idx < 0 || idx >= CPUIDLE_STATE_MAX)
		return -EINVAL;

	if (kstrtoint(buf, 0, &val) < 0)
		return -EINVAL;

	data->state[idx].prep_time_us = val;

	return count;
}

static ssize_t show_prep_time(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev,
			      int idx, char *buf)
{
	struct mape_cpu *data = per_cpu_ptr(&mape_cpus, dev->cpu);

	if (idx < 0 || idx >= CPUIDLE_STATE_MAX)
		return -EINVAL;

	return sprintf(buf, "%u\n", data->state[idx].prep_time_us);
}

custom_idle_attr_rw(prep_time);

static struct attribute *mape_state_attrs[] = {
	&attr_custom_prep_time.attr,
	NULL
};
ATTRIBUTE_GROUPS(mape_state);

int mape_sysfs_enable(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct custom_kobj **mcpu_ptr = per_cpu_ptr(&mape_per_cpu_kobj, dev->cpu);
	struct custom_kobj *mcpu;
	struct custom_kobj **state_ptrs = per_cpu_ptr(mape_state_kobj_ptrs, dev->cpu);
	int i, ret;

	if (!mape_global_kobj)
		return -EINVAL;

	/* mape/cpu{N}/ kobject */
	mcpu = kzalloc(sizeof(*mcpu), GFP_KERNEL);
	if (!mcpu)
		return -ENOMEM;

	*mcpu_ptr = mcpu;
	mcpu->dev = dev;
	mcpu->drv = drv;
	mcpu->idx = 0;

	ret = kobject_init_and_add(&mcpu->kobj, &ktype_custom,
				   &mape_global_kobj->kobj, "cpu%u", dev->cpu);
	if (ret) {
		pr_warn("mape: kobject_init_and_add failed for cpu%u: %d\n",
			dev->cpu, ret);
		goto err_cpu;
	}

	ret = sysfs_create_groups(&mcpu->kobj, mape_cpu_groups);
	if (ret) {
		pr_warn("mape: sysfs_create_groups(cpu) failed for cpu%u: %d\n",
			dev->cpu, ret);
		goto err_cpu;
	}

	/* mape/cpu{N}/state{M}/ kobjects */
	for (i = 0; i < drv->state_count; i++) {
		struct custom_kobj *sk = kzalloc(sizeof(*sk), GFP_KERNEL);

		if (!sk) {
			ret = -ENOMEM;
			goto err_state;
		}

		sk->dev = dev;
		sk->drv = drv;
		sk->idx = i;
		ret = kobject_init_and_add(&sk->kobj, &ktype_custom,
					   &mcpu->kobj, "state%u", i);
		if (ret) {
			kobject_put(&sk->kobj);
			goto err_state;
		}

		ret = sysfs_create_groups(&sk->kobj, mape_state_groups);
		if (ret) {
			kobject_put(&sk->kobj);
			goto err_state;
		}

		state_ptrs[i] = sk;
	}

	return 0;

err_state:
	for (i = i - 1; i >= 0; i--) {
		sysfs_remove_groups(&state_ptrs[i]->kobj, mape_state_groups);
		kobject_put(&state_ptrs[i]->kobj);
		state_ptrs[i] = NULL;
	}
	if (mcpu->kobj.state_in_sysfs)
		sysfs_remove_groups(&mcpu->kobj, mape_cpu_groups);

err_cpu:
	kobject_put(&mcpu->kobj);
	*mcpu_ptr = NULL;

	return ret;
}

void mape_sysfs_disable(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct custom_kobj *mcpu = *per_cpu_ptr(&mape_per_cpu_kobj, dev->cpu);
	struct custom_kobj **state_ptrs = per_cpu_ptr(mape_state_kobj_ptrs, dev->cpu);
	int i;

	for (i = 0; i < drv->state_count; i++) {
		if (state_ptrs[i]) {
			sysfs_remove_groups(&state_ptrs[i]->kobj, mape_state_groups);
			kobject_put(&state_ptrs[i]->kobj);
			state_ptrs[i] = NULL;
		}
	}

	if (mcpu && mcpu->kobj.state_in_sysfs) {
		sysfs_remove_groups(&mcpu->kobj, mape_cpu_groups);
		kobject_put(&mcpu->kobj);
		*per_cpu_ptr(&mape_per_cpu_kobj, dev->cpu) = NULL;
	}
}

int mape_sysfs_init(void)
{
	int ret;

	if (!root_kobj)
		return -EINVAL;

	mape_global_kobj = kzalloc(sizeof(*mape_global_kobj), GFP_KERNEL);
	if (!mape_global_kobj)
		return -ENOMEM;

	mape_global_kobj->dev = NULL;
	mape_global_kobj->drv = NULL;
	mape_global_kobj->idx = 0;
	ret = kobject_init_and_add(&mape_global_kobj->kobj, &ktype_custom,
					&root_kobj->kobj, "mape");
	if (ret) {
		kobject_put(&mape_global_kobj->kobj);
		mape_global_kobj = NULL;
		return ret;
	}

	ret = sysfs_create_groups(&mape_global_kobj->kobj, mape_groups);
	if (ret) {
		kobject_put(&mape_global_kobj->kobj);
		mape_global_kobj = NULL;
		return ret;
	}

	return ret;
}

void mape_sysfs_exit(void)
{
	if (mape_global_kobj && mape_global_kobj->kobj.state_in_sysfs) {
		sysfs_remove_groups(&mape_global_kobj->kobj, mape_groups);
		kobject_put(&mape_global_kobj->kobj);
		mape_global_kobj = NULL;
	}
}
