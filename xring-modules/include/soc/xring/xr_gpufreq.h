/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __XR_GPUFREQ_H__
#define __XR_GPUFREQ_H__

#include <linux/devfreq.h>
#include <linux/list.h>
#include <soc/xring/vote_mng.h>


#ifndef KTIME_NS2MS
#define KTIME_NS2MS(ns) ((ns) / 1000000)
#endif

enum xr_gpufreq_id_t {
	XR_GPUFREQ = 0,
	XR_GPUFREQ_TOP = 0,
	XR_GPUFREQ_CORE,
	XR_GPUFREQ_MAX = 2,
};

enum xr_gpuvolt_id_t {
	XR_GPUVOLT = 0,
	XR_GPUVOLT_TOP = 0,
	XR_GPUVOLT_CORE,
	XR_GPUVOLT_MEM,
	XR_GPUVOLT_MAX = 3,
};

enum xr_accel_flag {
	XR_ACCEL_HIGH = 1,
	XR_ACCEL_MED,
	XR_ACCEL_LOW,
	XR_ACCEL_COUNT,
};

struct xr_gpufreq_ops {
	void *data;
	void (*gpufreq_suspend)(u32 id);
	void (*gpufreq_resume)(u32 id);
	u64 (*gpufreq_get_freq)(u32 id);
	int (*gpufreq_set_freq)(u64 freq, u32 id);
	int (*update_coremask)(void *data, u32 core_num);
	u32 (*get_cl_accel)(void *data, u32 id);
	u64 (*gpuinfo_get_volt)(u32 id);
	u32 (*get_utilization)(void *data, u32 id);
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
	void (*notify_change)(void *data, u64 freq, u32 id);
	int (*get_vfreq_status)(void *data);
#else
	void (*notify_change)(void *data, u64 top_freq, u64 core_freq);
	int (*get_vfreq_status)(void *data, u32 id);
#endif
};

struct gpufreq_linked_info {
	uint32_t core_freq;
	uint32_t top_freq;
};

#define GPUFREQ_VOTE_CH 0
#define GPUFREQ_LINK_CH 1
#define GPUFREQ_CH_NUM  2


struct gpufreq_dvfs_policy {
	bool frame_boost_en;
	unsigned long frame_boost_freq;
	u64 threshold_ts;
	u64 suspend_ts;
};

struct xr_gpufreq {
	uint32_t id;
	struct gpufreq_dvfs_policy *dp;
	unsigned long boost_enable; /* enable boost or not */
	unsigned long boost_freq_num; /* boost freq num */
	struct device *dev;
	struct devfreq *df;
	struct vote_mng *vote;
	struct vote_mng *linked_vote;
	uint32_t vote_ch[GPUFREQ_CH_NUM];
	struct xr_gpufreq_ops *dev_ops;
	struct list_head boost_freq_table;
	uint32_t linked_table_size;
	bool linked_freq_disable;
	struct gpufreq_linked_info *linked_table;
	uint32_t vfreq_num; /* virtual freq num */
	unsigned long min_vfreq; /*min virtual freq */
	unsigned long max_vfreq; /*max virtual freq */
	struct xr_gpufreq_vfreq *vfreq_table;
};

int xr_gpufreq_ops_register(struct xr_gpufreq_ops *ops);
void xr_gpufreq_ops_term(struct xr_gpufreq_ops *ops);
struct device *xr_get_gpufreq_device(void);

#endif
