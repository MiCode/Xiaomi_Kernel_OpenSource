/* SPDX-License-Identifier: GPL-2.0 */
/*
 * cpu_time_stats.h - CPU frequency time statistics interface
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#ifndef CPU_TIME_STATS_H
#define CPU_TIME_STATS_H

#include <linux/types.h>

#if IS_ENABLED(CONFIG_MIMON_TIME_STATS)

/**
 * time_in_freq_get - Get CPU time in each frequency state
 * @cpu: CPU number to query
 * @time_in_state: Array to store time in each frequency state (in nanoseconds)
 * @state_count: Size of time_in_state array
 *
 * Returns: 0 on success, negative error code on failure
 *   -EINVAL: invalid arguments
 *   -ENODEV: CPU not initialized
 *   -EOVERFLOW: array too small
 */
int time_in_freq_get(unsigned int cpu, u64 *time_in_state,
		     unsigned int state_count);

/**
 * cpu_time_stats_init_bigcore - Initialize time stats for bigcore CPUs
 * @cpumask: bitmask of big-core CPUs to initialize
 *
 * Called on-demand when bigcore monitoring is enabled via sysfs.
 * Returns 0 if at least one CPU initialized successfully.
 */
int cpu_time_stats_init_bigcore(unsigned long cpumask);

int cpu_time_stats_init(void);
void cpu_time_stats_exit(void);

#else

static inline int time_in_freq_get(unsigned int cpu, u64 *time_in_state,
				   unsigned int state_count)
{
	return -ENODEV;
}

static inline int cpu_time_stats_init_bigcore(unsigned long cpumask)
{
	return -ENODEV;
}

static inline int cpu_time_stats_init(void) { return 0; }
static inline void cpu_time_stats_exit(void) {}

#endif /* IS_ENABLED(CONFIG_MIMON_TIME_STATS) */

#endif /* CPU_TIME_STATS_H */
