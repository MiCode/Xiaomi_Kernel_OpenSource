
// MIUI ADD: Task_Attribute_Sched
/*
 * Copyright (C) 2024 Xiaomi Inc.
 *
 * MIUI Task Attribute Scheduler Module - Cluster Packing Optimizer
 *
 * This module implements an optimized cluster packing strategy that:
 * 1. Prevents CPU0 overload by distributing tasks evenly
 * 2. Considers task utilization (only pack small tasks)
 * 3. Maintains cache locality (sticky prev_cpu when appropriate)
 * 4. Balances CPU load distribution
 * 5. Considers CPU frequency and migration costs
 *
 * Configuration via:
 *   /proc/sys/task_attribute/sys_miui_power_enhance (Feature bitmask)
 *   /proc/sys/task_attribute/cluster_packing_* (Packing parameters)
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/sysctl.h>
#include <linux/kstrtox.h>
#include <linux/cpumask.h>
#include <linux/percpu.h>
#include <linux/sched/walt.h>
#include <linux/sched.h>
#include <linux/cpu.h>
#include <linux/sched/clock.h>
#include <linux/rcupdate.h>
#include "task_attribute.h"
/* Global variable - exported for use by WALT scheduler */
unsigned int __read_mostly miui_power_enhance;
EXPORT_SYMBOL_GPL(miui_power_enhance);
/* External function from core_ctl.c */
extern void oem_corectl_cpu_busy(unsigned int flag, unsigned int val);
/* Helper functions are passed as parameters, no static cache needed */
/* ==================== Tunable Parameters ==================== */
/*
 * cluster_packing_mode - Select packing strategy
 * 0: DISABLED - No packing
 * 1: SIMPLE_SPREAD - Simple CPU0 skip
 * 2: LOAD_BALANCED - Load-aware CPU selection
 * 3: ADAPTIVE - Sticky + load-aware hybrid (Recommended)
 */
static unsigned int cluster_packing_mode = CLUSTER_PACKING_MODE_ADAPTIVE;
/*
 * cluster_packing_enabled_globally - Global enable/disable flag
 */
static unsigned int cluster_packing_enabled_globally = 1;
/*
 * cluster_packing_util_threshold - Max task utilization % for packing
 * Tasks with util >= this threshold will NOT be packed
 * Default: 30% - only pack small tasks
 */
static unsigned int cluster_packing_util_threshold = 30;
/*
 * cluster_packing_cpu_load_threshold - Max CPU load % for target CPU
 * Skip packing if target CPU utilization >= this threshold
 * Default: 60% - avoid packing to busy CPUs
 */
static unsigned int cluster_packing_cpu_load_threshold = 60;
/*
 * cluster_packing_nr_running_limit - Max nr_running on target CPU
 * [RESERVED] Not yet implemented: cpu_rq() is not exported to modules.
 * Variable retained for future use. Sysctl entry removed until
 * nr_running reading becomes available from scheduler.
 * Default: 3
 */
static unsigned int __maybe_unused cluster_packing_nr_running_limit = 3;
/*
 * cluster_packing_freq_threshold - Max CPU freq % for packing
 * Don't pack if CPU is running at high frequency
 * Default: 45% - avoid hotplug/freq transitions
 */
static unsigned int cluster_packing_freq_threshold = 45;
/*
 * cluster_packing_sticky_enabled - Enable sticky behavior
 * When 1, prefer prev_cpu if it's lightly loaded
 * Default: 1
 */
static unsigned int cluster_packing_sticky_enabled = 1;
/*
 * cluster_packing_sticky_threshold - prev_cpu util % to stay sticky
 * If prev_cpu util < this, keep task there for cache locality
 * Default: 15%
 */
static unsigned int cluster_packing_sticky_threshold = 15;
/*
 * cluster_packing_spread_threshold - prev_cpu util % to allow migration
 * If prev_cpu util >= this, consider spreading to other CPUs
 * Default: 30%
 */
static unsigned int cluster_packing_spread_threshold = 30;
/*
 * cluster_packing_skip_cpu0 - Skip CPU0 for packing
 * When 1, CPU0 is excluded from packing selection
 * Default: 1 (prevent CPU0 overload)
 */
static unsigned int cluster_packing_skip_cpu0 = 1;
/*
 * cluster_packing_migrate_throttle - Min time (ns) between pack-ins to a CPU
 * Prevents excessive task thrashing on the target CPU's runqueue.
 * Default: 5000000 ns (5ms). 0 disables throttling.
 */
static unsigned int cluster_packing_migrate_throttle = 5000000;
/*
 * cluster_packing_debug - Enable debug logging
 * When 1, log packing decisions
 */
static unsigned int cluster_packing_debug = 0;
/* ==================== Per-CPU Pack-In Throttle ==================== */
/*
 * Per-target-CPU throttle for cluster packing: limit how fast tasks are
 * re-targeted *into* a given CPU. Replaces a pointer-hashed per-task cache
 * that collided on systems with thousands of active tasks (different tasks
 * could share a bucket and overwrite each other's timestamps).
 *
 * Rationale for switching from per-task to per-CPU:
 *  - The real concern driving cluster_packing_migrate_throttle is runqueue
 *    thrashing on the packed CPU, which is intrinsically a per-CPU property.
 *  - Per-CPU storage has no collisions, no fixed-size limit, no coupling to
 *    task_struct lifetime, and needs no fork/exit hooks.
 *
 * pack_count is a soft statistic; torn writes across CPUs are acceptable.
 */
struct cpu_pack_throttle {
	u64 last_pack_ns;
	u32 pack_count;
} ____cacheline_aligned_in_smp;
static DEFINE_PER_CPU(struct cpu_pack_throttle, pack_throttle);
/*
 * should_allow_pack_to_cpu - Is target_cpu currently below the pack rate limit?
 *
 * Returns true if the caller may route a packed task to @target_cpu now.
 * Safe to call with target_cpu == -1 or an out-of-range value (returns true,
 * i.e. throttle does not block in degenerate cases).
 */
static bool should_allow_pack_to_cpu(int target_cpu)
{
	struct cpu_pack_throttle *t;
	unsigned int throttle = READ_ONCE(cluster_packing_migrate_throttle);
	u64 now, last, delta;
	if (throttle == 0)
		return true;
	if (unlikely(target_cpu < 0 || target_cpu >= nr_cpu_ids))
		return true;
	preempt_disable();
	t = per_cpu_ptr(&pack_throttle, target_cpu);
	last = READ_ONCE(t->last_pack_ns);
	preempt_enable();
	if (last == 0)
		return true;			/* never packed on this CPU */
	now = sched_clock();
	/* Guard against sched_clock skew / rewind across CPUs. */
	if (unlikely(now <= last))
		return true;
	delta = now - last;
	return delta >= throttle;
}
/*
 * record_pack_to_cpu - Stamp target_cpu as having just received a packed task.
 *
 * Writes are WRITE_ONCE for torn-write safety; pack_count is a soft stat
 * (a lost increment under SMP race is harmless and avoids atomic overhead).
 */
static void record_pack_to_cpu(int target_cpu)
{
	struct cpu_pack_throttle *t;
	if (unlikely(target_cpu < 0 || target_cpu >= nr_cpu_ids))
		return;
	preempt_disable();
	t = per_cpu_ptr(&pack_throttle, target_cpu);
	WRITE_ONCE(t->last_pack_ns, sched_clock());
	t->pack_count++;
	preempt_enable();
}
/*
 * get_task_util_pct - Get task utilization as percentage of CPU capacity
 */
static unsigned int get_task_util_pct(struct task_struct *p,
				      task_attr_task_util_fn fn_util,
				      task_attr_capacity_fn fn_cap)
{
	unsigned long util, capacity;
	if (unlikely(!fn_util || !fn_cap))
		return 0;
	util = fn_util(p);
	capacity = fn_cap(task_cpu(p));
	if (!capacity)
		return 0;
	return (util * 100) / capacity;
}
/*
 * get_cpu_util_pct - Get CPU utilization as percentage
 */
static unsigned int get_cpu_util_pct(int cpu,
				     task_attr_cpu_util_fn fn_util,
				     task_attr_capacity_fn fn_cap)
{
	unsigned long util, capacity;
	if (unlikely(!fn_util || !fn_cap))
		return 0;
	util = fn_util(cpu);
	capacity = fn_cap(cpu);
	if (!capacity)
		return 0;
	return (util * 100) / capacity;
}
/*
 * get_cpu_freq_pct - Get CPU frequency as percentage of max
 */
static unsigned int get_cpu_freq_pct(int cpu,
				     task_attr_freq_capacity_fn fn_freq,
				     task_attr_capacity_fn fn_cap)
{
	unsigned long freq, capacity;
	if (unlikely(!fn_freq || !fn_cap))
		return 0;
	freq = fn_freq(cpu);
	capacity = fn_cap(cpu);
	if (!capacity)
		return 0;
	return (freq * 100) / capacity;
}
/*
 * get_prev_cpu_util_pct - Get prev_cpu utilization percentage
 */
static unsigned int get_prev_cpu_util_pct(struct task_struct *p,
					  task_attr_cpu_util_fn fn_util,
					  task_attr_capacity_fn fn_cap)
{
	return get_cpu_util_pct(task_cpu(p), fn_util, fn_cap);
}
/*
 * is_cpu_suitable_for_packing - Check if CPU is suitable
 * Returns true if CPU passes all checks
 */
static bool is_cpu_suitable_for_packing(int cpu, struct task_struct *p,
					const struct cpumask *unhalted_cpus,
					task_attr_cpu_util_fn fn_util,
					task_attr_capacity_fn fn_cap,
					task_attr_freq_capacity_fn fn_freq)
{
	unsigned int cpu_util_pct, freq_pct;
	unsigned int load_threshold, freq_threshold, debug;
	/* Basic checks */
	if (!cpu_online(cpu))
		return false;
	if (!cpumask_test_cpu(cpu, cpu_active_mask))
		return false;
	if (!cpumask_test_cpu(cpu, unhalted_cpus))
		return false;
	if (!cpumask_test_cpu(cpu, p->cpus_ptr))
		return false;
	/* CPU load check */
	cpu_util_pct = get_cpu_util_pct(cpu, fn_util, fn_cap);
	load_threshold = READ_ONCE(cluster_packing_cpu_load_threshold);
	debug = READ_ONCE(cluster_packing_debug);
	if (cpu_util_pct >= load_threshold) {
		if (debug)
			pr_debug("task_attribute: CPU %d util %u%% >= threshold %u%%\n",
				cpu, cpu_util_pct, load_threshold);
		return false;
	}
	/* Frequency check - don't pack to high-frequency CPUs */
	freq_pct = get_cpu_freq_pct(cpu, fn_freq, fn_cap);
	freq_threshold = READ_ONCE(cluster_packing_freq_threshold);
	if (freq_pct > freq_threshold) {
		if (debug)
			pr_debug("task_attribute: CPU %d freq %u%% > threshold %u%%\n",
				cpu, freq_pct, freq_threshold);
		return false;
	}
	return true;
}
/*
 * find_best_packing_cpu_load_balanced - Load-aware CPU selection
 * Finds CPU with lowest utilization that is suitable for packing
 */
static int find_best_packing_cpu_load_balanced(int packing_cpu,
					       const struct cpumask *unhalted_cpus,
					       struct task_struct *p,
					       task_attr_cpu_util_fn fn_util,
					       task_attr_capacity_fn fn_cap,
					       task_attr_freq_capacity_fn fn_freq)
{
	int cpu, best_cpu = -1;
	unsigned int min_util = UINT_MAX;
	for_each_cpu(cpu, unhalted_cpus) {
		if (!is_cpu_suitable_for_packing(cpu, p, unhalted_cpus,
						 fn_util, fn_cap, fn_freq))
			continue;
		{
			unsigned int util = get_cpu_util_pct(cpu, fn_util, fn_cap);
			/* Prefer lowest utilization */
			if (util < min_util) {
				min_util = util;
				best_cpu = cpu;
			}
		}
	}
	return best_cpu;
}
/*
 * find_best_packing_cpu_adaptive - Adaptive CPU selection
 * Balances sticky behavior with load distribution
 */
static int find_best_packing_cpu_adaptive(int packing_cpu,
					  const struct cpumask *unhalted_cpus,
					  struct task_struct *p,
					  task_attr_cpu_util_fn fn_util,
					  task_attr_capacity_fn fn_cap,
					  task_attr_task_util_fn fn_task_util,
					  task_attr_freq_capacity_fn fn_freq)
{
	int best_cpu = -1;
	unsigned int task_util_val, prev_cpu_util;
	int prev_cpu;
	unsigned int util_threshold, sticky_enabled, sticky_threshold;
	unsigned int spread_threshold, debug;
	task_util_val = get_task_util_pct(p, fn_task_util, fn_cap);
	prev_cpu = task_cpu(p);
	prev_cpu_util = get_prev_cpu_util_pct(p, fn_util, fn_cap);
	/* Read tunables once */
	util_threshold = READ_ONCE(cluster_packing_util_threshold);
	sticky_enabled = READ_ONCE(cluster_packing_sticky_enabled);
	sticky_threshold = READ_ONCE(cluster_packing_sticky_threshold);
	spread_threshold = READ_ONCE(cluster_packing_spread_threshold);
	debug = READ_ONCE(cluster_packing_debug);
	/* Task too large - don't pack */
	if (task_util_val >= util_threshold) {
		if (debug)
			pr_debug("task_attribute: Task %s/%d util %u%% >= threshold %u%%\n",
				p->comm, p->pid, task_util_val, util_threshold);
		return -1;
	}
	/* Sticky behavior: if prev_cpu is lightly loaded and task is small, stay there */
	if (sticky_enabled) {
		if (prev_cpu_util < sticky_threshold &&
		    task_util_val < (sticky_threshold / 2) &&
		    is_cpu_suitable_for_packing(prev_cpu, p, unhalted_cpus,
						fn_util, fn_cap, fn_freq)) {
			if (debug)
				pr_debug("task_attribute: Sticky: Task %s/%d stays on cpu %d (util %u%%)\n",
					p->comm, p->pid, prev_cpu, prev_cpu_util);
			return prev_cpu;
		}
	}
	/* Find best CPU first -- throttle is per-target-CPU now. */
	best_cpu = find_best_packing_cpu_load_balanced(packing_cpu, unhalted_cpus, p,
						       fn_util, fn_cap, fn_freq);
	/*
	 * Pack-in throttle: if the chosen target CPU was just packed into,
	 * fall back to prev_cpu (sticky) to avoid runqueue thrashing.
	 * Self-pack (best_cpu == prev_cpu) is never throttled; best_cpu == -1
	 * defers to caller's fallback logic.
	 */
	if (best_cpu >= 0 && best_cpu != prev_cpu &&
	    !should_allow_pack_to_cpu(best_cpu)) {
		if (debug)
			pr_debug("task_attribute: Throttled: cpu%d busy, %s/%d stays on cpu%d\n",
				best_cpu, p->comm, p->pid, prev_cpu);
		return prev_cpu;
	}
	return best_cpu;
}
/* ==================== Main Decision Function ==================== */
/**
 * miui_walt_cluster_packing_decision - Choose optimal packing CPU
 * @packing_cpu: Current candidate packing CPU
 * @cluster_id: Current cluster ID
 * @num_sched_clusters: Number of scheduling clusters
 * @unhalted_cpus: Mask of unhalted, active CPUs
 * @p: Task to pack
 * @_get_cpu_util: Helper function to get CPU utilization
 * @_get_capacity_orig_of: Helper function to get CPU capacity
 * @_get_task_util: Helper function to get task utilization
 * @_get_freq_capacity: Helper function to get CPU frequency capacity
 *
 * This function implements an optimized cluster packing strategy that:
 * 1. Filters tasks by utilization (only pack small tasks)
 * 2. Considers CPU utilization and frequency
 * 3. Maintains cache locality with sticky behavior
 * 4. Throttles excessive pack-ins per target CPU
 *
 * Returns: Modified packing_cpu if cluster packing applies,
 *          original packing_cpu if packed prev_cpu,
 *          -1 if packing should be disabled
 */
int miui_walt_cluster_packing_decision(int packing_cpu, int cluster_id, int num_sched_clusters,
				       const struct cpumask *unhalted_cpus,
				       struct task_struct *p,
				       task_attr_cpu_util_fn _get_cpu_util,
				       task_attr_capacity_fn _get_capacity_orig_of,
				       task_attr_task_util_fn _get_task_util,
				       task_attr_freq_capacity_fn _get_freq_capacity)
{
	int best_cpu = -1;
	int prev_cpu;
	unsigned int task_util_val, prev_cpu_util;
	unsigned int mode, debug, skip_cpu0, enabled, util_threshold;
	/* Validate function pointers before any use */
	if (unlikely(!_get_cpu_util || !_get_capacity_orig_of ||
					!_get_task_util || !_get_freq_capacity)) {
		if (READ_ONCE(cluster_packing_debug))
				pr_debug("task_attribute: helper functions unavailable, skipping\n");
		return packing_cpu;
	}
	/* Feature not enabled - return original */
	if (!miui_power_enhance_feat(MIUI_POWER_ENHANCE_CLUSTER_PACKING))
		return packing_cpu;
	/* Global disable - return original */
	enabled = READ_ONCE(cluster_packing_enabled_globally);
	if (!enabled)
		return packing_cpu;
	/* Invalid cluster or single cluster system */
	if (num_sched_clusters <= 1)
		return packing_cpu;
	/* Max cluster (big CPUs) - no packing needed */
	if (cluster_id >= (num_sched_clusters - 1))
		return packing_cpu;
	/* Mode disabled - return original */
	mode = READ_ONCE(cluster_packing_mode);
	if (mode == CLUSTER_PACKING_MODE_DISABLED)
		return packing_cpu;
	/* Read debug flag once */
	debug = READ_ONCE(cluster_packing_debug);
	/* Use helper functions directly from parameters */
	task_util_val = get_task_util_pct(p, _get_task_util, _get_capacity_orig_of);
	prev_cpu = task_cpu(p);
	prev_cpu_util = get_prev_cpu_util_pct(p, _get_cpu_util, _get_capacity_orig_of);
	/* Filter: don't pack large tasks */
	util_threshold = READ_ONCE(cluster_packing_util_threshold);
	if (task_util_val >= util_threshold) {
		if (debug)
			pr_debug("task_attribute: Task %s/%d util %u%% too large for packing\n",
				p->comm, p->pid, task_util_val);
		return packing_cpu;
	}
	/* ================== Mode 1: SIMPLE SPREAD ================== */
	if (mode == CLUSTER_PACKING_MODE_SIMPLE_SPREAD) {
		skip_cpu0 = READ_ONCE(cluster_packing_skip_cpu0);
		if (skip_cpu0) {
			/* Find CPU after CPU0 */
			best_cpu = cpumask_next(0, unhalted_cpus);
			if (best_cpu >= nr_cpu_ids)
				best_cpu = cpumask_first(unhalted_cpus);
			if (debug && best_cpu != packing_cpu)
				pr_debug("task_attribute: Simple spread: %s/%d cpu%d->%d\n",
					p->comm, p->pid, packing_cpu, best_cpu);
		} else {
			best_cpu = packing_cpu;
		}
	}
	/* ================== Mode 2: LOAD BALANCED ================== */
	else if (mode == CLUSTER_PACKING_MODE_LOAD_BALANCED) {
		best_cpu = find_best_packing_cpu_load_balanced(packing_cpu, unhalted_cpus, p,
							       _get_cpu_util, _get_capacity_orig_of,
							       _get_freq_capacity);
		/* Fallback to original packing_cpu if no suitable CPU found */
		if (best_cpu == -1)
			best_cpu = packing_cpu;
		if (debug && best_cpu != packing_cpu)
			pr_debug("task_attribute: Load balanced: %s/%d cpu%d->%d\n",
				p->comm, p->pid, packing_cpu, best_cpu);
	}
	/* ================== Mode 3: ADAPTIVE (Recommended) ================== */
	else if (mode == CLUSTER_PACKING_MODE_ADAPTIVE) {
		best_cpu = find_best_packing_cpu_adaptive(packing_cpu, unhalted_cpus, p,
							  _get_cpu_util, _get_capacity_orig_of,
							  _get_task_util, _get_freq_capacity);
		if (best_cpu == prev_cpu) {
			/* Sticky behavior - keep on prev_cpu */
			if (debug)
				pr_debug("task_attribute: Adaptive sticky: %s/%d stays on cpu%d (util %u%%)\n",
					p->comm, p->pid, prev_cpu, prev_cpu_util);
		} else if (best_cpu != -1 && best_cpu != packing_cpu) {
			/* Migration to better CPU - record pack-in on the target CPU */
			record_pack_to_cpu(best_cpu);
			if (debug)
				pr_debug("task_attribute: Adaptive migrate: %s/%d cpu%d->%d (util %u%%)\n",
					p->comm, p->pid, packing_cpu, best_cpu, task_util_val);
		} else {
			best_cpu = packing_cpu;
		}
	}
	/* ================== Unknown Mode - fallback ================== */
	else {
		best_cpu = packing_cpu;
	}
	/* Skip CPU0 if configured */
	skip_cpu0 = READ_ONCE(cluster_packing_skip_cpu0);
	if (skip_cpu0 && best_cpu == 0) {
		int next_cpu = cpumask_next(0, unhalted_cpus);
		if (next_cpu < nr_cpu_ids) {
			if (debug)
				pr_debug("task_attribute: Skip CPU0: %s/%d cpu0->%d\n",
					p->comm, p->pid, next_cpu);
			best_cpu = next_cpu;
		}
	}
	return best_cpu;
}
/* ==================== Sysctl Handler ==================== */
/* Sysctl handler for miui_power_enhance */
static int sys_miui_power_enhance_handler(const struct ctl_table *table, int write,
					   void __user *buffer, size_t *lenp,
					   loff_t *ppos)
{
	int ret;
	unsigned int old_val, new_val;
	if (!write)
		return proc_douintvec_minmax(table, write, buffer, lenp, ppos);
	old_val = READ_ONCE(miui_power_enhance);
	ret = proc_douintvec_minmax(table, write, buffer, lenp, ppos);
	if (ret)
		return ret;
	new_val = READ_ONCE(miui_power_enhance);
	/* Handle CPU busy threshold feature change specifically */
	if ((old_val & MIUI_POWER_ENHANCE_CPU_BUSY_THRES) !=
	    (new_val & MIUI_POWER_ENHANCE_CPU_BUSY_THRES)) {
		if (new_val & MIUI_POWER_ENHANCE_CPU_BUSY_THRES) {
			/* High threshold mode */
			oem_corectl_cpu_busy(1, 70);
			oem_corectl_cpu_busy(0, 40);
			pr_info("task_attribute: CPU busy threshold set to high mode (70/40)\n");
		} else {
			/* Normal threshold mode */
			oem_corectl_cpu_busy(1, 60);
			oem_corectl_cpu_busy(0, 30);
			pr_info("task_attribute: CPU busy threshold set to normal mode (60/30)\n");
		}
	}
	/* Log other feature changes for debugging */
	if (old_val != new_val)
		pr_info("task_attribute: miui_power_enhance changed from 0x%x to 0x%x\n",
			old_val, new_val);
	return 0;
}
/* Sysctl table for MIUI task_attribute configuration */
/* Combined table for all /proc/sys/task_attribute/ entries */
static struct ctl_table miui_sysctl_table[] = {
	{
		.procname	= "sys_miui_power_enhance",
		.data		= &miui_power_enhance,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= sys_miui_power_enhance_handler,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_INT_MAX,
	},
	{
		.procname	= "cluster_packing_enabled_globally",
		.data		= &cluster_packing_enabled_globally,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "cluster_packing_mode",
		.data		= &cluster_packing_mode,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){3},
	},
	{
		.procname	= "cluster_packing_util_threshold",
		.data		= &cluster_packing_util_threshold,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){100},
	},
	{
		.procname	= "cluster_packing_cpu_load_threshold",
		.data		= &cluster_packing_cpu_load_threshold,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){100},
	},
	// {
	// 	.procname	= "cluster_packing_nr_running_limit",
	// 	.data		= &cluster_packing_nr_running_limit,
	// 	.maxlen		= sizeof(unsigned int),
	// 	.mode		= 0644,
	// 	.proc_handler	= proc_douintvec_minmax,
	// 	.extra1		= SYSCTL_ONE,
	// 	.extra2		= (void *)&(unsigned int){10},
	// },
	{
		.procname	= "cluster_packing_freq_threshold",
		.data		= &cluster_packing_freq_threshold,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){100},
	},
	{
		.procname	= "cluster_packing_sticky_enabled",
		.data		= &cluster_packing_sticky_enabled,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "cluster_packing_sticky_threshold",
		.data		= &cluster_packing_sticky_threshold,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){50},
	},
	{
		.procname	= "cluster_packing_spread_threshold",
		.data		= &cluster_packing_spread_threshold,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){100},
	},
	{
		.procname	= "cluster_packing_skip_cpu0",
		.data		= &cluster_packing_skip_cpu0,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "cluster_packing_migrate_throttle",
		.data		= &cluster_packing_migrate_throttle,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= (void *)&(unsigned int){10000000},
	},
	{
		.procname	= "cluster_packing_debug",
		.data		= &cluster_packing_debug,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0644,
		.proc_handler	= proc_douintvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
};
static struct ctl_table_header *sysctl_header;
/* ==================== Module Init/Exit ==================== */
static int __init task_attribute_init(void)
{
	pr_info("task_attribute: MIUI Task Attribute Scheduler module init\n");
	/* Initialize default configuration */
	miui_power_enhance = 0;
	/*
	 * Per-CPU pack_throttle state lives in BSS and is implicitly zeroed;
	 * a last_pack_ns of 0 means "never packed" and passes throttle.
	 */
	/* Register sysctl entries at /proc/sys/task_attribute/ */
	/* In newer kernels, register_sysctl takes path and table as arguments */
	sysctl_header = register_sysctl("task_attribute", miui_sysctl_table);
	if (!sysctl_header) {
		pr_err("task_attribute: failed to register sysctl\n");
		return -ENOMEM;
	}
	/* rcu_assign_pointer to ensure that all CPUs observe the new callback
	 */
	rcu_assign_pointer(miui_cluster_packing_callback, miui_walt_cluster_packing_decision);
	/*
	 * Pin this module as permanent. Rationale (review #735):
	 *
	 *  - miui_power_enhance is an EXPORT_SYMBOL_GPL variable living in
	 *    this module's .data section; any builtin reader going through
	 *    the miui_power_enhance_feat() macro does so without RCU or
	 *    module-refcount protection. rmmod would free .data while such
	 *    readers could still be executing in scheduler hot paths (UAF).
	 *  - The sysctl write path executes handler code in our .text.
	 *    unregister_sysctl_table() drains in-flight handlers, but the
	 *    ordering is fragile and easy to regress.
	 *  - synchronize_rcu() around miui_cluster_packing_callback only
	 *    protects that one pointer, not the two vectors above.
	 *
	 * Until those exported surfaces are moved to builtin storage, unload
	 * is unsafe. __module_get() bumps our refcount unconditionally and we
	 * intentionally never pair it with module_put, making rmmod fail
	 * with -EBUSY. When CONFIG_MODULE_UNLOAD=n this is a harmless no-op.
	 */
	__module_get(THIS_MODULE);
	pr_info("task_attribute: module loaded (pinned; rmmod disabled)\n");
	pr_info("task_attribute: sysctl available at /proc/sys/task_attribute/\n");
	pr_info("task_attribute: cluster packing mode = %u\n", cluster_packing_mode);
	return 0;
}
static void __exit task_attribute_exit(void)
{
	/*
	 * Defensive teardown order. __module_get() in init makes this path
	 * effectively unreachable (rmmod returns -EBUSY), but we keep it
	 * correct for rmmod -f and for future maintainers who might drop
	 * the pin once the exported surfaces are properly migrated.
	 *
	 * Order matters: drain userspace entry -> clear callback -> wait
	 * for in-flight callback readers.
	 *
	 *  1. unregister_sysctl_table : closes /proc/sys/task_attribute/
	 *     and blocks until all in-flight sysctl handlers (which live
	 *     in our .text) have completed.
	 *  2. rcu_assign_pointer(NULL): publishes NULL callback so no new
	 *     invocations enter our code.
	 *  3. synchronize_rcu        : waits for walt readers that already
	 *     dereferenced the old pointer to finish before our .text is
	 *     released by the module loader.
	 */
	pr_info("task_attribute: module exit\n");
	if (sysctl_header) {
		unregister_sysctl_table(sysctl_header);
		sysctl_header = NULL;
	}
	rcu_assign_pointer(miui_cluster_packing_callback, NULL);
	synchronize_rcu();
	pr_info("task_attribute: module unloaded successfully\n");
}
module_init(task_attribute_init);
module_exit(task_attribute_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Xiaomi Inc.");
MODULE_DESCRIPTION("MIUI Task Attribute Scheduler Module - Cluster Packing Optimizer");
MODULE_VERSION("2.3");
// END Task_Attribute_Sched
