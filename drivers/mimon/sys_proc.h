/* SPDX-License-Identifier: GPL-2.0 */
/*
 * sys_proc.h - Unified sysfs/procfs node management for mimon
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#ifndef SYS_PROC_H
#define SYS_PROC_H

#include <linux/kconfig.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>

/* Sysfs attribute groups from cpu_load_monitor */
extern struct kobj_attribute highload_enable_attr;
extern struct kobj_attribute highload_cpumask_root_attr;
extern struct kobj_attribute highload_cpumask_bg_attr;
extern struct kobj_attribute highload_cpumask_big_attr;
extern struct kobj_attribute highload_threshold_attr;

#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
/* Sysfs attribute groups from task_track v2 */
extern struct kobj_attribute task_track_enable_attr;
extern struct kobj_attribute proc_short_window_ms_attr;
extern struct kobj_attribute proc_short_thresh_pct_attr;
extern struct kobj_attribute proc_long_window_multiplier_attr;
extern struct kobj_attribute proc_long_thresh_pct_attr;
#endif

/* Init / Exit */
int sys_proc_init(void);
void sys_proc_exit(void);

#endif /* SYS_PROC_H */
