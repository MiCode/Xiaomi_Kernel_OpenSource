// SPDX-License-Identifier: GPL-2.0
/*
 * cpu_time_stats.c - CPU frequency time-in-state statistics
 *
 * Tracks per-CPU time spent at each frequency.  Initialization is
 * deferred until explicitly requested (e.g. when bigcore monitoring
 * is enabled via sysfs), and hooks the cpu_frequency tracepoint to
 * track frequency changes.
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#define pr_fmt(fmt) "mimon: time_stats: " fmt

#include <linux/cpu.h>
#include <linux/cpufreq.h>
#include <linux/module.h>
#include <linux/sched/clock.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <trace/events/power.h>
#include <linux/tracepoint.h>

#include "cpu_time_stats.h"
#include "mimon_trace.h"

#if IS_ENABLED(CONFIG_MIMON_TIME_STATS)

#define INVALID_FREQ_INDEX	0xFFFFFFFF

struct cpu_freq_stats {
	unsigned int *freq_table;	/* [state_num] */
	u64 *time_in_state;		/* [state_num], nanoseconds */
	unsigned int state_num;
	unsigned int last_index;
	u64 last_time;
	spinlock_t lock;
	bool initialized;
};

static DEFINE_PER_CPU(struct cpu_freq_stats, cpu_stats);
static bool freq_trace_registered;

/* ---- Helpers ---- */

static unsigned int find_freq_index(const struct cpu_freq_stats *stats,
				    unsigned int freq)
{
	unsigned int i;

	for (i = 0; i < stats->state_num; i++) {
		if (stats->freq_table[i] == freq)
			return i;
	}

	return INVALID_FREQ_INDEX;
}

/* Must be called with stats->lock held */
static void update_time_in_state(struct cpu_freq_stats *stats)
{
	u64 now = local_clock();
	u64 delta;

	if (stats->last_index < stats->state_num) {
		delta = now - stats->last_time;
		stats->time_in_state[stats->last_index] += delta;

		mimon_trace_format("time_stats: cpu=%d freq=%u duration=%llu ns total=%llu ns",
				   raw_smp_processor_id(),
				   stats->freq_table[stats->last_index],
				   delta,
				   stats->time_in_state[stats->last_index]);
	}

	stats->last_time = now;
}

/* ---- Per-CPU init / cleanup ---- */

/*
 * Allocate freq_table[] and time_in_state[] as a single contiguous
 * block to reduce kmalloc overhead and improve cache locality:
 *
 *   [ freq_table (count * u32) ][ padding ][ time_in_state (count * u64) ]
 */
static int init_cpu_stats(unsigned int cpu)
{
	struct cpu_freq_stats *stats = &per_cpu(cpu_stats, cpu);
	struct cpufreq_policy *policy;
	struct cpufreq_frequency_table *pos;
	unsigned int *freq_table;
	u64 *time_in_state;
	unsigned int count = 0;
	unsigned long flags;
	size_t freq_table_size, total_size;
	void *block;

	if (stats->initialized)
		return 0;

	policy = cpufreq_cpu_get(cpu);
	if (!policy)
		return -ENODEV;

	cpufreq_for_each_valid_entry(pos, policy->freq_table)
		count++;

	if (!count) {
		cpufreq_cpu_put(policy);
		return -ENODEV;
	}

	/* Ensure u64 array is properly aligned */
	freq_table_size = ALIGN(count * sizeof(*freq_table), sizeof(u64));
	total_size = freq_table_size + count * sizeof(*time_in_state);

	block = kzalloc(total_size, GFP_KERNEL);
	if (!block) {
		cpufreq_cpu_put(policy);
		return -ENOMEM;
	}

	freq_table = block;
	time_in_state = (u64 *)((char *)block + freq_table_size);

	count = 0;
	cpufreq_for_each_valid_entry(pos, policy->freq_table)
		freq_table[count++] = pos->frequency;

	spin_lock_irqsave(&stats->lock, flags);

	/* Re-check under lock in case another path raced us */
	if (stats->initialized) {
		spin_unlock_irqrestore(&stats->lock, flags);
		kfree(block);
		cpufreq_cpu_put(policy);
		return 0;
	}

	stats->freq_table = freq_table;
	stats->time_in_state = time_in_state;
	stats->state_num = count;
	stats->last_index = find_freq_index(stats, policy->cur);
	stats->last_time = local_clock();

	/*
	 * Ensure all fields are visible before publishing initialized.
	 * Readers do a lockless check first (paired with smp_rmb).
	 */
	smp_wmb();
	stats->initialized = true;

	spin_unlock_irqrestore(&stats->lock, flags);

	cpufreq_cpu_put(policy);
	mimon_trace_format("time_stats: cpu%u init ok, %u states, cur_idx=%u",
			   cpu, count, stats->last_index);
	if (stats->last_index < count)
		pr_info("cpu%u init ok, %u freq states, cur_freq=%u KHz\n",
			cpu, count, stats->freq_table[stats->last_index]);
	else
		pr_info("cpu%u init ok, %u freq states, cur_freq=unknown\n",
			cpu, count);
	return 0;
}

static void cleanup_cpu_stats(unsigned int cpu)
{
	struct cpu_freq_stats *stats = &per_cpu(cpu_stats, cpu);
	void *block;
	unsigned long flags;

	if (!stats->initialized)
		return;

	spin_lock_irqsave(&stats->lock, flags);
	stats->initialized = false;
	block = stats->freq_table;	/* base of the single allocation */
	stats->freq_table = NULL;
	stats->time_in_state = NULL;
	stats->state_num = 0;
	stats->last_index = INVALID_FREQ_INDEX;
	spin_unlock_irqrestore(&stats->lock, flags);

	kfree(block);
}

/* ---- Frequency tracepoint probe ---- */

/*
 * Probe for the cpu_frequency tracepoint (trace/events/power.h).
 * Fires on every frequency transition with the new frequency in KHz
 * and the target CPU id — lighter weight than a notifier chain.
 */
static void cpu_frequency_trace_cb(void *data, unsigned int frequency,
				   unsigned int cpu_id)
{
	struct cpu_freq_stats *stats;
	unsigned long flags;
	unsigned int idx;

	if (cpu_id >= nr_cpu_ids)
		return;

	stats = &per_cpu(cpu_stats, cpu_id);

	if (!stats->initialized)
		return;

	spin_lock_irqsave(&stats->lock, flags);

	if (!stats->initialized) {
		spin_unlock_irqrestore(&stats->lock, flags);
		return;
	}

	update_time_in_state(stats);

	idx = find_freq_index(stats, frequency);
	if (idx != INVALID_FREQ_INDEX)
		stats->last_index = idx;

	spin_unlock_irqrestore(&stats->lock, flags);
}

/*
 * Register the tracepoint probe.
 * Idempotent — safe to call multiple times.
 */
static void ensure_freq_trace(void)
{
	int ret;

	if (freq_trace_registered)
		return;

	ret = register_trace_cpu_frequency(cpu_frequency_trace_cb, NULL);
	if (ret) {
		mimon_trace_format("time_stats: freq tracepoint register failed: %d", ret);
		pr_err("freq tracepoint register failed: %d\n", ret);
		return;
	}

	freq_trace_registered = true;
	mimon_trace_format("time_stats: freq tracepoint registered");
	pr_info("freq tracepoint registered\n");
}

/* ---- Public API ---- */

/**
 * time_in_freq_get - Get CPU time in each frequency state
 * @cpu: CPU number to query
 * @time_in_state: Array to store time in each state (nanoseconds)
 * @state_count: Size of @time_in_state array
 *
 * Returns 0 on success, negative error code on failure:
 *   -EINVAL:    invalid arguments
 *   -ENODEV:    CPU stats not yet initialized
 *   -EOVERFLOW: @state_count too small
 */
int time_in_freq_get(unsigned int cpu, u64 *time_in_state,
		     unsigned int state_count)
{
	struct cpu_freq_stats *stats;
	unsigned long flags;
	unsigned int count;

	if (!time_in_state || !state_count)
		return -EINVAL;

	if (cpu >= nr_cpu_ids)
		return -EINVAL;

	stats = &per_cpu(cpu_stats, cpu);

	/* Pair with smp_wmb() in init_cpu_stats() */
	smp_rmb();
	if (!stats->initialized)
		return -ENODEV;

	spin_lock_irqsave(&stats->lock, flags);

	if (!stats->initialized) {
		spin_unlock_irqrestore(&stats->lock, flags);
		return -ENODEV;
	}

	update_time_in_state(stats);

	count = stats->state_num;
	if (state_count < count) {
		spin_unlock_irqrestore(&stats->lock, flags);
		return -EOVERFLOW;
	}

	memcpy(time_in_state, stats->time_in_state, count * sizeof(u64));

	spin_unlock_irqrestore(&stats->lock, flags);
	return 0;
}

/**
 * cpu_time_stats_init_bigcore - Initialize time stats for bigcore CPUs
 * @cpumask: bitmask of big-core CPUs to initialize
 *
 * Called on-demand when bigcore monitoring is enabled via sysfs.
 * At this point cpufreq is guaranteed to be ready.
 *
 * Returns 0 if at least one CPU was initialized successfully,
 * negative error code if all failed.
 */
int cpu_time_stats_init_bigcore(unsigned long cpumask)
{
	unsigned int cpu;
	bool any_success = false;

	for_each_set_bit(cpu, &cpumask, nr_cpu_ids) {
		if (init_cpu_stats(cpu) == 0)
			any_success = true;
	}

	if (any_success)
		ensure_freq_trace();

	return any_success ? 0 : -ENODEV;
}

/* ---- Module init / exit ---- */

int cpu_time_stats_init(void)
{
	unsigned int cpu;

	for_each_possible_cpu(cpu) {
		struct cpu_freq_stats *stats = &per_cpu(cpu_stats, cpu);

		spin_lock_init(&stats->lock);
		stats->last_index = INVALID_FREQ_INDEX;
	}

	pr_info("initialized (deferred mode)\n");
	return 0;
}

void cpu_time_stats_exit(void)
{
	unsigned int cpu;

	if (freq_trace_registered) {
		unregister_trace_cpu_frequency(cpu_frequency_trace_cb, NULL);
		tracepoint_synchronize_unregister();
	}

	for_each_possible_cpu(cpu)
		cleanup_cpu_stats(cpu);

	pr_info("exited\n");
}

#endif /* IS_ENABLED(CONFIG_MIMON_TIME_STATS) */
