// SPDX-License-Identifier: GPL-2.0
/*
 * sys_proc.c - Unified sysfs/procfs node management for mimon
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#define pr_fmt(fmt) "mimon: sys_proc: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#include "sys_proc.h"
#include "cpu_load_monitor.h"
#include "cpu_stat.h"
#include "task_track.h"
#include "mimon_trace.h"

/* ---- Sysfs: /sys/kernel/mimon/ ---- */

static struct kobject *mimon_kobj;

/* cpu_load_monitor attributes */
static struct attribute *cpu_load_monitor_attrs[] = {
	&highload_enable_attr.attr,
	&highload_cpumask_root_attr.attr,
	&highload_cpumask_bg_attr.attr,
	&highload_cpumask_big_attr.attr,
	&highload_threshold_attr.attr,
	NULL,
};

static const struct attribute_group cpu_load_monitor_attr_group = {
	.name = "cpu_load_monitor",
	.attrs = cpu_load_monitor_attrs,
};

#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
/* task_track v2 attributes (process-level only) */
static struct attribute *tasktrack_attrs[] = {
	&task_track_enable_attr.attr,
	&proc_short_window_ms_attr.attr,
	&proc_short_thresh_pct_attr.attr,
	&proc_long_window_multiplier_attr.attr,
	&proc_long_thresh_pct_attr.attr,
	NULL,
};

static const struct attribute_group tasktrack_attr_group = {
	.name = "task_track",
	.attrs = tasktrack_attrs,
};
#endif /* IS_ENABLED(CONFIG_MIMON_TASK_TRACK) */

/* cpu_stat attributes */
static struct attribute *cpustat_attrs[] = {
	&cpustat_enable_attr.attr,
	NULL,
};

static const struct attribute_group cpustat_attr_group = {
	.name = "cpu_stat",
	.attrs = cpustat_attrs,
};

/* ---- Procfs: /proc/mimon/ ---- */

static struct proc_dir_entry *mimon_proc_dir;
static struct proc_dir_entry *cpu_stat_proc_dir;

/* ---- Init / Exit ---- */

int sys_proc_init(void)
{
	int ret;

	/* Create sysfs directory: /sys/kernel/mimon/ */
	mimon_kobj = kobject_create_and_add("mimon", kernel_kobj);
	if (!mimon_kobj)
		return -ENOMEM;

	/* Create cpu_load_monitor sub-directory with attributes */
	ret = sysfs_create_group(mimon_kobj, &cpu_load_monitor_attr_group);
	if (ret) {
		pr_err("failed to create cpu_load_monitor sysfs group: %d\n", ret);
		goto err_kobj;
	}

	/* Create cpu_stat sub-directory with attributes */
	ret = sysfs_create_group(mimon_kobj, &cpustat_attr_group);
	if (ret) {
		pr_err("failed to create cpu_stat sysfs group: %d\n", ret);
		goto err_cpu_load_monitor;
	}

#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
	/* Create task_track v2 sub-directory with attributes */
	ret = sysfs_create_group(mimon_kobj, &tasktrack_attr_group);
	if (ret) {
		pr_err("failed to create task_track_v2 sysfs group: %d\n", ret);
		goto err_cpustat;
	}
#endif

	/* Create proc directory: /proc/mimon/ */
	mimon_proc_dir = proc_mkdir("mimon", NULL);
	if (!mimon_proc_dir) {
		pr_err("failed to create proc directory\n");
#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
		goto err_tasktrack;
#else
		goto err_cpustat;
#endif
	}

	/* Create /proc/mimon/cpu_stat/ sub-directory */
	cpu_stat_proc_dir = proc_mkdir("cpu_stat", mimon_proc_dir);
	if (!cpu_stat_proc_dir) {
		pr_err("failed to create cpu_stat proc directory\n");
		goto err_proc_mimon;
	}

	/* Create /proc/mimon/cpu_stat/ entries */
	if (!proc_create("avg_cpu_load", 0644, cpu_stat_proc_dir,
			 &avg_cpu_load_proc_ops)) {
		pr_err("failed to create avg_cpu_load proc entry\n");
		ret = -ENOMEM;
		goto err_proc_cpu_stat;
	}

	if (!proc_create("avg_cpu_util", 0644, cpu_stat_proc_dir,
			 &avg_cpu_util_proc_ops)) {
		pr_err("failed to create avg_cpu_util proc entry\n");
		ret = -ENOMEM;
		goto err_proc_avg_cpu_load;
	}

	pr_info("initialized\n");
	return 0;

err_proc_avg_cpu_load:
	remove_proc_entry("avg_cpu_load", cpu_stat_proc_dir);
err_proc_cpu_stat:
	proc_remove(cpu_stat_proc_dir);
	cpu_stat_proc_dir = NULL;
err_proc_mimon:
	proc_remove(mimon_proc_dir);
	mimon_proc_dir = NULL;
#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
err_tasktrack:
	sysfs_remove_group(mimon_kobj, &tasktrack_attr_group);
#endif
err_cpustat:
	sysfs_remove_group(mimon_kobj, &cpustat_attr_group);
err_cpu_load_monitor:
	sysfs_remove_group(mimon_kobj, &cpu_load_monitor_attr_group);
err_kobj:
	kobject_put(mimon_kobj);
	mimon_kobj = NULL;
	return ret;
}

void sys_proc_exit(void)
{
	if (cpu_stat_proc_dir) {
		remove_proc_entry("avg_cpu_util", cpu_stat_proc_dir);
		remove_proc_entry("avg_cpu_load", cpu_stat_proc_dir);
		proc_remove(cpu_stat_proc_dir);
		cpu_stat_proc_dir = NULL;
	}

	if (mimon_proc_dir) {
		proc_remove(mimon_proc_dir);
		mimon_proc_dir = NULL;
	}

	if (mimon_kobj) {
#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)
		sysfs_remove_group(mimon_kobj, &tasktrack_attr_group);
#endif
		sysfs_remove_group(mimon_kobj, &cpustat_attr_group);
		sysfs_remove_group(mimon_kobj, &cpu_load_monitor_attr_group);
		kobject_put(mimon_kobj);
		mimon_kobj = NULL;
	}

	pr_info("exited\n");
}
