/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#ifndef __XRING_CPUIDLE_CUSTOM_SYSFS_H__
#define __XRING_CPUIDLE_CUSTOM_SYSFS_H__

#include <linux/cpuidle.h>
#include <linux/cpumask.h>
#include "custom.h"

/* Shared sysfs ops and kobj_type — used throughout the module. */
extern struct kobj_type ktype_custom;

/* Root kobject (xring_idle/) — parent of all per-CPU and cluster dirs */
extern struct custom_kobj *root_kobj;

/* Cluster topology */
#define CLUSTER_MAX	4
extern struct cpumask cluster_map[CLUSTER_MAX];

/*
 * Per-cluster algorithm selection. Written under lock in store_algorithm;
 * read locklessly in xring_select via READ_ONCE.
 */
extern enum algo_id cluster_algo[CLUSTER_MAX];

/* Per-CPU kobject lifecycle */
int  custom_create_state_attr(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev);
void custom_remove_state_attr(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev);

/*
 * Sysfs init/exit — called from custom_init/custom_exit in xring_gov.c.
 * custom_sysfs_init creates root_kobj, builds cluster_map, creates
 * cluster dir kobjects and initialises cluster_algo[].
 * On error custom_sysfs_init cleans up its own partial state.
 */
int  custom_sysfs_init(void);
void custom_sysfs_exit(void);

/* Algorithm ops — defined in menu.c and mape.c respectively */
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MENU_GOVERNOR)
extern struct algo_ops menu_algo_ops;
#endif
#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MAPE_GOVERNOR)
extern struct algo_ops mape_algo_ops;
#endif

#endif /* __XRING_CPUIDLE_CUSTOM_SYSFS_H__ */
