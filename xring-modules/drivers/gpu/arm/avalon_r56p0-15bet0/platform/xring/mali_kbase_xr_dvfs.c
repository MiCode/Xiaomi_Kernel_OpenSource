// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#include <mali_kbase.h>
#include <mali_kbase_config.h>
#include <backend/gpu/mali_kbase_pm_internal.h>
#include <mali_kbase_defs.h>
#include <csf/ipa_control/mali_kbase_csf_ipa_control.h>
#include <platform/xring/mali_kbase_xr_dvfs.h>
#include <platform/xring/mali_kbase_config_platform.h>
#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
#include <platform/xring/mali_kbase_xr_virtual_freq.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
#include <clock_trace.h>
#endif
#ifdef CONFIG_MALI_MIDGARD_DVFS
int kbase_platform_dvfs_event(struct kbase_device *kbdev, u32 *utilisation)
{
	return 1;
}
#endif /* CONFIG_MALI_MIDGARD_DVFS */

/* xr platform gpu dvfs interface for gpufreq */
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
u32 kbase_xr_get_utilisation(void *data, u32 id)
{
	struct device *dev = NULL;
	struct kbase_device *kbdev = NULL;
	u32 utilisation = 0;

	if (!data || id >= XR_GPUFREQ_MAX) {
		pr_err("Invalid input data parameter!");
		return -EINVAL;
	}

	dev = (struct device *)data;
	kbdev = dev_get_drvdata(dev);

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	if (kbdev->pm.backend.metrics.kbdev != kbdev) {
		dev_err(kbdev->dev, "%s pm backend metrics not initialized\n", __func__);
		return -EINVAL;
	}
	kbdev->gpu_dev_data.is_get_utilization = true;

	kbase_pm_get_dvfs_action(kbdev);
	utilisation = kbdev->pm.backend.metrics.utilisation[id];
#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
	if (kbdev->gpu_dev_data.cl_no_accel_flag == true)
	{
		/* We give a weight 1.5 here, this may change in the future depending on the actual scene */
		utilisation = utilisation * 3 / 2 > 100 ? 100 : utilisation * 3 / 2;
		kbdev->gpu_dev_data.cl_no_accel_flag = false;
	}
#endif
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
	trace_clock_set_rate("mali_top_util", kbdev->pm.backend.metrics.utilisation[0], 0);
	trace_clock_set_rate("mali_core_util", kbdev->pm.backend.metrics.utilisation[1], 0);
#endif
	return utilisation;
}

void kbase_xr_notify_change(void *data, u64 top_freq, u64 core_freq)
{
	struct device *dev = NULL;
	struct kbase_device *kbdev = NULL;

	if (!data)
		return;

	dev = (struct device *)data;
	kbdev = dev_get_drvdata(dev);

	if (!kbdev)
		return;

	kbdev->gpu_dev_data.core_freq = core_freq;

	kbase_xr_ipa_control_rate_change_notify(kbdev, top_freq);
}

#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
u32 kbase_xr_get_cl_accel(void *data, u32 id)
{
	struct device *dev = NULL;
	struct kbase_device *kbdev = NULL;
	u32 accel_level = 0;

	if (!data) {
		pr_err("Invalid input data parameter!");
		return -EINVAL;
	}

	dev = (struct device *)data;
	kbdev = dev_get_drvdata(dev);

	if (!kbdev)
		return -ENODEV;

	if (kbdev->gpu_dev_data.cl_high_accel_flag) {
		accel_level = XR_ACCEL_HIGH;
		if (id == XR_GPUFREQ_CORE) {
			kbdev->gpu_dev_data.cl_high_accel_flag = false;
			kbdev->gpu_dev_data.cl_med_accel_flag = false;
			kbdev->gpu_dev_data.cl_low_accel_flag = false;
		}
	} else if (kbdev->gpu_dev_data.cl_med_accel_flag) {
		accel_level = XR_ACCEL_MED;
		if (id == XR_GPUFREQ_CORE) {
			kbdev->gpu_dev_data.cl_med_accel_flag = false;
			kbdev->gpu_dev_data.cl_low_accel_flag = false;
		}
	} else if (kbdev->gpu_dev_data.cl_low_accel_flag) {
		accel_level = XR_ACCEL_LOW;
		if (id == XR_GPUFREQ_CORE)
			kbdev->gpu_dev_data.cl_low_accel_flag = false;
	}

	return accel_level;
}
#endif /* CONFIG_MALI_XRING_CL_DVFS */

int kbase_xr_register_dvfs_op(struct kbase_device *kbdev)
{
	int ret = 0;
	struct xr_gpufreq_ops *gpufreq_ops = &kbdev->gpu_dev_data.gpufreq_ops;
	kbdev->gpu_dev_data.is_get_utilization = false;

	gpufreq_ops->get_utilization = kbase_xr_get_utilisation;
	gpufreq_ops->notify_change = kbase_xr_notify_change;
#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
	gpufreq_ops->update_coremask = kbase_xr_vfreq_core_set;
	gpufreq_ops->get_vfreq_status = kbase_xr_vfreq_get_status;
#endif
#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
	gpufreq_ops->get_cl_accel = kbase_xr_get_cl_accel;
#endif
#if MALI_XRING_DVFS_STUB
	gpufreq_ops->gpufreq_suspend = xr_gpufreq_suspend;
	gpufreq_ops->gpufreq_resume  = xr_gpufreq_resume;
	gpufreq_ops->gpufreq_get_freq = xr_gpufreq_get_freq;
	gpufreq_ops->gpufreq_set_freq = xr_gpufreq_set_freq;
	gpufreq_ops->gpuinfo_get_volt = xr_gpuinfo_get_volt;
#endif
	gpufreq_ops->data = (void *)kbdev->dev;
	ret = xr_gpufreq_ops_register(gpufreq_ops);
	if (ret)
		dev_err(kbdev->dev, "Gpufreq ops register failed!");
	else
		atomic_inc(&kbdev->gpu_dev_data.gpudvfs_ready);

	return ret;
}

void kbase_xr_unregister_dvfs_op(struct kbase_device *kbdev)
{
	struct xr_gpufreq_ops *gpufreq_ops = &kbdev->gpu_dev_data.gpufreq_ops;

	atomic_dec(&kbdev->gpu_dev_data.gpudvfs_ready);
	xr_gpufreq_ops_term(gpufreq_ops);
	gpufreq_ops->get_utilization = NULL;
	gpufreq_ops->notify_change = NULL;
	gpufreq_ops->gpufreq_suspend = NULL;
	gpufreq_ops->gpufreq_resume  = NULL;
	gpufreq_ops->gpufreq_get_freq = NULL;
	gpufreq_ops->gpufreq_set_freq = NULL;
	gpufreq_ops->data = NULL;
}

#if MALI_XRING_DVFS_STUB
int xr_gpufreq_ops_register(struct xr_gpufreq_ops *ops)
{
	return 0;
}

void xr_gpufreq_ops_term(struct xr_gpufreq_ops *ops) {}

u64 xr_gpufreq_get_freq(u32 id)
{
	return 10000000;
}

int xr_gpufreq_set_freq(u64 freq, u32 id)
{
	return 0;
}

void xr_gpufreq_suspend(u32 id) {}

void xr_gpufreq_resume(u32 id) {}
#endif
#endif
