// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#ifndef __MALI_KBASE_XR_DVFS__
#define __MALI_KBASE_XR_DVFS__
#include <mali_kbase.h>

#define MALI_XRING_DVFS_STUB 0

#if MALI_XRING_DVFS_STUB
struct xr_gpufreq_ops {
	void *data;
	u32 (*get_utilization)(void *data, u32 id);
	void (*notify_change)(void *data, u64 freq, u32 id);
	void (*gpufreq_suspend)(u32 id);
	void (*gpufreq_resume)(u32 id);
	u64 (*gpufreq_get_freq)(u32 id);
	int (*gpufreq_set_freq)(u64 freq, u32 id);
	int (*update_coremask)(void *data, u32 core_num);
	u32 (*get_cl_accel)(void *data, u32 id);
	int (*get_vfreq_status)(void *data, u32 id);
};

u64 xr_gpufreq_get_freq(u32 id);
int xr_gpufreq_set_freq(u64 freq, u32 id);
int xr_gpufreq_ops_register(struct xr_gpufreq_ops *ops);
void xr_gpufreq_ops_term(struct xr_gpufreq_ops *ops);
void xr_gpufreq_suspend(u32 id);
void xr_gpufreq_resume(u32 id);
#else
#include <soc/xring/xr_gpufreq.h>
#endif

int kbase_xr_register_dvfs_op(struct kbase_device *kbdev);
u32 kbase_xr_get_utilisation(void *data, u32 id);
void kbase_xr_notify_change(void *data, u64 top_freq, u64 core_freq);
void kbase_xr_unregister_dvfs_op(struct kbase_device *kbdev);
#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
u32 kbase_xr_get_cl_accel(void *data, u32 id);
#endif
#endif /* __MALI_KBASE_XR_DVFS__ */
