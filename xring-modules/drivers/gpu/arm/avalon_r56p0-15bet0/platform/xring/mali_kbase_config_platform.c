/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#include <mali_kbase.h>
#include <device/mali_kbase_device.h>
#include <mali_kbase_config.h>
#include <mali_kbase_defs.h>
#include "mali_kbase_config_platform.h"
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
#include "mali_kbase_xr_slc.h"
#endif
#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
#include "mali_kbase_xr_power_backup.h"
#endif

#include "mali_kbase_xr_dvfs.h"
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
#include <platform/xring/mali_kbase_xr_mdr.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_THERMAL_CONTROL)
#include "mali_kbase_xr_thermal_control.h"
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
#include <platform/xring/mali_kbase_xr_core_hotplug.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
#include <platform/xring/mali_kbase_xr_smart_gaming.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_BCL_CONTROL)
#include <mali_kbase_xr_bcl.h>
#endif

static int kbase_gpu_init_device_tree(struct kbase_device * const kbdev)
{
	struct device_node *np = NULL;
	KBASE_DEBUG_ASSERT(kbdev != NULL);
#ifdef CONFIG_OF
	/* read outstanding value from dts */
	np = of_find_compatible_node(NULL, NULL, "arm,mali-midgard");
	if (!np) {
		dev_err(kbdev->dev,
			"not find device node arm,mali_midgard!\n");
		return -EINVAL;
	}
#endif
	return 0;
}

/* Init GPU platform related register map */
static int kbase_gpu_register_map(struct kbase_device *kbdev)
{
	int i, err = 0;
	int map_cnt = UB_AA_GPU_WRAP_NUM - 1;

	kbdev->gpu_dev_data.subchip_ctrl_reg = ioremap(SYS_REG_GPU_SUBCHIP_CTRL,
			 GPU_SUBCHIP_CTRL_SIZE);
	if (!kbdev->gpu_dev_data.subchip_ctrl_reg) {
		dev_err(kbdev->dev, "Failed to remap SYS_REG_GPU_SUBCHIP_CTRL");
		err = -EINVAL;
		goto out_subchip_ctrl_ioremap;
	}

	for (i = 0; i < UB_AA_GPU_WRAP_NUM; i++) {
		kbdev->gpu_dev_data.ub_aa_gpu_reg[i] = ioremap(SYS_REG_UB_AA_GPU(i),
				 UB_AA_GPU_WRAP_SIZE);

		if (!kbdev->gpu_dev_data.ub_aa_gpu_reg[i]) {
			dev_err(kbdev->dev, "Failed to remap SYS_REG_UB_AA_GPU %d", i);
			err = -EINVAL;
			map_cnt = i;
			goto out_aa_gpu_ioremap;
		}
	}

	kbdev->gpu_dev_data.crg_reg = ioremap(SYS_REG_GPU_CRG_BASE_ADDR,
		SYS_REG_POWER_SIZE);
	if (!kbdev->gpu_dev_data.crg_reg) {
		dev_err(kbdev->dev, "Failed to remap SYS_REG_GPU_CRG_BASE_ADDR\n");
		err = -EINVAL;
		goto out_crg_reg_ioremap;
	}

#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
	err = kbase_xr_power_register_init(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Failed to init power register\n");
		goto out_gpu_power_backup;
	}
#endif
	return err;

#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
out_gpu_power_backup:
	iounmap(kbdev->gpu_dev_data.crg_reg);
#endif
out_crg_reg_ioremap:
out_aa_gpu_ioremap:
	for (i = 0; i <= map_cnt; i++)
		iounmap(kbdev->gpu_dev_data.ub_aa_gpu_reg[i]);
	iounmap(kbdev->gpu_dev_data.subchip_ctrl_reg);
out_subchip_ctrl_ioremap:
	return err;
}

static void kbase_gpu_register_unmap(struct kbase_device *kbdev)
{
	if (kbdev->gpu_dev_data.crg_reg != NULL)
		iounmap(kbdev->gpu_dev_data.crg_reg);
	for (int i = 0; i < UB_AA_GPU_WRAP_NUM; i++) {
		if (kbdev->gpu_dev_data.ub_aa_gpu_reg[i] != NULL)
			iounmap(kbdev->gpu_dev_data.ub_aa_gpu_reg[i]);
	}
	if (kbdev->gpu_dev_data.subchip_ctrl_reg != NULL)
		iounmap(kbdev->gpu_dev_data.subchip_ctrl_reg);
}

static int kbase_xr_platform_early_init(struct kbase_device *kbdev)
{
	struct device *dev = NULL;
	int err = 0;
	KBASE_DEBUG_ASSERT(kbdev != NULL);
	if (!kbdev)
		return -ENODEV;
	dev = kbdev->dev;
	dev->platform_data = kbdev;
	/* init gpu_outstanding value, chip_type from device tree */
	err = kbase_gpu_init_device_tree(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Init special device tree setting failed\n");
		return err;
	}
	/* register map for GPU, especially for chip_type related regitser */
	err = kbase_gpu_register_map(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Can't remap gpu register\n");
		return err;
	}

	err = kbase_xr_power_init(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Power init failed\n");
		return err;
	}

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
	kbase_xr_slc_init(kbdev);
#endif

#if IS_ENABLED(CONFIG_MALI_XR_MDR)
	kbdev->gpu_dev_data.mdr_type = 0;
	kbase_xr_mdr_init(kbdev);
#endif

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	kbdev->gpu_dev_data.dvfs_type = 0;
	kbdev->gpu_dev_data.dvfs_id = 0;
	atomic_set(&kbdev->gpu_dev_data.gpudvfs_ready, 0);
	atomic_set(&kbdev->gpu_dev_data.gpufreq_refcount, 0);
	kbdev->gpu_dev_data.opp_lowest_freq_khz = 0;
#endif
#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
	kbdev->gpu_dev_data.cl_high_accel_flag = false;
	kbdev->gpu_dev_data.cl_med_accel_flag = false;
	kbdev->gpu_dev_data.cl_low_accel_flag = false;
	kbdev->gpu_dev_data.cl_no_accel_flag = false;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
	mutex_init(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
#endif

#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
	atomic_set(&kbdev->gpu_dev_data.vfreq_status, 1);
#endif
	return err;
}

static void kbase_xr_platform_early_term(struct kbase_device *kbdev)
{
	KBASE_DEBUG_ASSERT(kbdev != NULL);
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
	kbase_xr_slc_term(kbdev);
#endif
	kbase_gpu_register_unmap(kbdev);
}

static int kbase_xr_platform_late_init(struct kbase_device *kbdev)
{
	int err = 0;
	KBASE_DEBUG_ASSERT(kbdev != NULL);
	if (!kbdev)
		return -ENODEV;

#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
	kbase_xr_hotplug_core_init(kbdev);
#endif

#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
	kbase_gpu_query_register();
#endif

#if IS_ENABLED(CONFIG_MALI_XR_MDR)
	err = kbase_xr_mdr_exception_register(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Mdr gpu exception register fail.");
		return err;
	}
#endif

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	err = kbase_xr_register_dvfs_op(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Failed to register DVFS ops!");
		return err;
	}
#endif

#if IS_ENABLED(CONFIG_MALI_XR_THERMAL_CONTROL)
	kbase_xr_thermal_control_init(kbdev);
#endif
#if IS_ENABLED(CONFIG_MALI_XR_BCL_CONTROL)
	kbase_xr_bcl_control_init(kbdev);
#endif
	return err;
}

static void kbase_xr_platform_late_term(struct kbase_device *kbdev)
{
	int err = 0;

	KBASE_DEBUG_ASSERT(kbdev != NULL);

#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
	kbase_gpu_query_unregister();
#endif

#if IS_ENABLED(CONFIG_MALI_XR_MDR)
	err = kbase_xr_mdr_exception_unregister(kbdev);
	if (err)
		dev_err(kbdev->dev, "MDR unregister failed.");
#else
	CSTD_UNUSED(err);
#endif

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	kbase_xr_unregister_dvfs_op(kbdev);
#endif

#if IS_ENABLED(CONFIG_MALI_XR_THERMAL_CONTROL)
	kbase_xr_thermal_control_term();
#endif
#if IS_ENABLED(CONFIG_MALI_XR_BCL_CONTROL)
	kbase_xr_bcl_control_term();
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
	kbase_xr_hotplug_core_term(kbdev);
#endif
}

struct kbase_platform_funcs_conf platform_funcs = {
	.platform_init_func = &kbase_xr_platform_early_init,
	.platform_term_func = &kbase_xr_platform_early_term,
	.platform_late_init_func = &kbase_xr_platform_late_init,
	.platform_late_term_func = &kbase_xr_platform_late_term
};
