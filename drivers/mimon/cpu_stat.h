/* SPDX-License-Identifier: GPL-2.0 */
/*
 * cpu_stat.h - CPU statistics interface
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#ifndef CPU_STAT_H
#define CPU_STAT_H

#include <linux/kobject.h>
#include <linux/proc_fs.h>
#include <linux/sysfs.h>

#define CPUSTAT_HISTORY_SIZE 16

void cpu_stat_scheduler_tick(void *data, struct rq *rq);
int cpu_stat_init(void);

extern struct kobj_attribute cpustat_enable_attr;
extern const struct proc_ops avg_cpu_load_proc_ops;
extern const struct proc_ops avg_cpu_util_proc_ops;

#endif /* CPU_STAT_H */
