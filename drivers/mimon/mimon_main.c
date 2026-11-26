// SPDX-License-Identifier: GPL-2.0
/*
 * mimon.c - Xiaomi CPU monitor kernel module
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#define pr_fmt(fmt) "mimon: " fmt

#include <linux/module.h>
#include <trace/hooks/sched.h>
#include "cpu_load_monitor.h"
#include "cpu_netlink.h"
#include "cpu_stat.h"
#include "cpu_time_stats.h"
#include "task_track.h"
#include "sys_proc.h"

#define CREATE_TRACE_POINTS
#include "mimon_trace.h"

void __mimon_trace_format(const char *fmt, ...)
{
	va_list args;
	char buf[MAX_TRACE_STR_LEN];

	va_start(args, fmt);
	vscnprintf(buf, MAX_TRACE_STR_LEN, fmt, args);
	va_end(args);
	trace_mimon_trace(buf);
}

/* ---- Hook management ---- */

static void mimon_scheduler_tick(void *data, struct rq *rq)
{
	task_track_scheduler_tick(data, rq);
	cpu_stat_scheduler_tick(data, rq);
}

static int register_hooks(void)
{
	int ret;

	ret = register_trace_android_vh_scheduler_tick(
			mimon_scheduler_tick, NULL);
	if (ret) {
		pr_err("register scheduler_tick hook failed: %d\n", ret);
		return ret;
	}

	ret = register_trace_android_vh_free_task(
			task_track_free_task, NULL);
	if (ret) {
		pr_err("register free_task hook failed: %d\n", ret);
		unregister_trace_android_vh_scheduler_tick(
				mimon_scheduler_tick, NULL);
		return ret;
	}

	return 0;
}

static void unregister_hooks(void)
{
	unregister_trace_android_vh_free_task(
			task_track_free_task, NULL);
	unregister_trace_android_vh_scheduler_tick(
			mimon_scheduler_tick, NULL);
	tracepoint_synchronize_unregister();
}

/* ---- Module init / exit ---- */

static int __init mimon_init(void)
{
	int ret;

	ret = cpu_netlink_init();
	if (ret) {
		pr_err("netlink init failed: %d\n", ret);
		return ret;
	}

	ret = cpu_time_stats_init();
	if (ret) {
		pr_err("time_stats init failed: %d\n", ret);
		goto err_netlink;
	}

	ret = cpu_load_monitor_init();
	if (ret) {
		pr_err("cpuload init failed: %d\n", ret);
		goto err_time_stats;
	}

	ret = cpu_stat_init();
	if (ret) {
		pr_err("cpu_stat init failed: %d\n", ret);
		goto err_cpuload;
	}

	ret = task_track_init();
	if (ret) {
		pr_err("task_track init failed: %d\n", ret);
		goto err_cpustat;
	}

	ret = sys_proc_init();
	if (ret) {
		pr_err("sys_proc init failed: %d\n", ret);
		goto err_task_track;
	}

	ret = register_hooks();
	if (ret) {
		pr_err("register hooks failed: %d\n", ret);
		goto err_sys_proc;
	}

	pr_info("module loaded\n");
	return 0;

err_sys_proc:
	sys_proc_exit();
err_task_track:
	task_track_exit();
err_cpustat:
	/* cpu_stat has no exit — static data, nothing to free */
err_cpuload:
	cpu_load_monitor_exit();
err_time_stats:
	cpu_time_stats_exit();
err_netlink:
	cpu_netlink_exit();
	return ret;
}

static void __exit mimon_exit(void)
{
	unregister_hooks();
	sys_proc_exit();
	task_track_exit();
	cpu_load_monitor_exit();
	cpu_time_stats_exit();
	cpu_netlink_exit();
	pr_info("module unloaded\n");
}

module_init(mimon_init);
module_exit(mimon_exit);

MODULE_LICENSE("GPL");
