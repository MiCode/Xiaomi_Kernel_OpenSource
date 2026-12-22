/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#ifndef __XRING_CPUIDLE_CUSTOM_UTIL_H__
#define __XRING_CPUIDLE_CUSTOM_UTIL_H__

#include <linux/cpuidle.h>
#include <soc/xring/xr_cpuidle.h>
#include "custom.h"

/*
 * allowed_depth and client_depth are defined in custom_util.c.
 * custom_sysfs.c reads allowed_depth for show_allowed_depth and
 * reads/writes client_depth for store_allowed_depth and
 * custom_create_state_attr.
 */
extern unsigned int allowed_depth[NR_CPUS];
extern int client_depth[NR_CPUS][IDLE_CLIENT_MAX];

int  custom_find_deepest_state(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       unsigned int duration_us,
			       unsigned int latency_us,
			       int *lowest);
int  custom_find_shallower_state(struct cpuidle_driver *drv,
				 struct cpuidle_device *dev,
				 int state_idx, unsigned int duration_us);
int  custom_get_allowed_depth(struct cpuidle_driver *drv, int cpu);
int  custom_get_allowed_depth_cluster(struct cpuidle_driver *drv, int this_cpu);
void cpuidle_set_allowed_depth(unsigned int cpu, unsigned int depth, int client);
void custom_collect_stat(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			 int selected, int duration_us);
void custom_clear_stat(int cpu);
bool custom_forced_state(void);
void custom_set_reason(enum reason reason);

#endif /* __XRING_CPUIDLE_CUSTOM_UTIL_H__ */
