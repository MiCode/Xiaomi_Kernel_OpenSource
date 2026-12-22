/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#ifndef _MALI_KBASE_PLATFORM_H_
#define _MALI_KBASE_PLATFORM_H_

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
#include "mali_kbase_xr_slc.h"
#endif


#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
#include <mali_kbase_xr_smart_gaming.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
#include <mali_kbase_xr_mdr.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
#include <mali_kbase_xr_core_hotplug.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_THERMAL_CONTROL)
#include <dt-bindings/xring/xr_thermal_cdev.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_BCL_CONTROL)
#include <dt-bindings/xring/xr_bcl.h>
#endif
#include <mali_kbase_xr_pm.h>
/**
 * struct kbase_gpu_device_data - all gpu platform data in device level.
 * @gpu_subchip: gpu regulator.
 * @gpu_subsys: gpu regulator.
 * @gpu_core: gpu regulator
 * @slc_enable_wq: Wait queue for slc enable.
 * @slc_enabled: slc enable flag.
 * @slc_enable_claimed: slc enable async flag.
 * subchip_ctrl_reg: gpu subchip ctrl register.
 * ub_aa_gpu_reg: gpu ub aa register[0:3]
 * crg_reg: gpu crg register
 * peri_crg_reg: gpu peri crg register.
 * xctrl_cpu_cfg_reg: xctrl cpu cfg register.
 * lpis_actrl_reg: lpis actrl register.
 * peri_pctrl_reg: peri pctrl register.
 * subchip_crg_reg: gpu subchip crg register.
 * is_slc_available: is slc available to use.
 * partid_alloc_policy_sel: SLC policy select 0-cfg, 1-gpu overwrite.
 * partid_map: SLC partid and GPU vpartid remap.
 * is_partid_map_update: is partid map is updated by debugfs.
 * @regulator_refcount: refcount for regulator, should be '1' after call regulator_enable()
 *                     and be '0' after call regulator_disable().
 * @gpufreq_ops: Operation functions to be registered to DVFS.
 * @dvfs_type: The gpu dvfs debug type.
 * @dvfs_id: The gpu dvfs debug id.
 * @gpudvfs_ready: The ops register status.
 * @gpufreq_refcount: represent gpufreq suspend/resume status, 1 for resume, 0 for suspend.
 * @opp_lowest_freq_khz: The lowest gpu freq in dts opp table.
 * @is_get_utilization: Indentify whether kbase_xr_get_utilisation is invoked.
 * @core_freq: GPU core freq.
 * @mdr_type: The error type to be reported to mdr.
 * @mdr_threshold: The threshold for mdr.
 * @mdr_count: The count for mdr.
 * @mdr_lock: The mutex lock for mdr.
 * @gpu_mdr_workq: Work queue to report mdr.
 * @gpu_mdr_work: Work to report mdr.
 * @modid: The modid for mdr.
 * @kctx: The kbase context of each process to report mdr.
 * @arg1: The parameter 1 for mdr report funciton.
 * @arg2: The parameter 2 for mdr report function.
 * @vfreq_status: Whether virtual freq is enabled.
 * @core_info: The structure used to set coremask.
 * @core_num: GPU core num.
 * @thermal_ops: The structure thermal control implements.
 * @qos_int_id: The gpu qos remap int id.
 * @qos_remap_mode_val: The mode value corresponding to gpu int id.
 * @qos_lock: The mutex lock for qos remap.
 */
struct kbase_gpu_device_data {
#if defined(CONFIG_REGULATOR)
	struct regulator *gpu_subchip;
	struct regulator *gpu_subsys;
	struct regulator *gpu_core;
#endif
	wait_queue_head_t slc_enable_wq;
	bool slc_enabled;
	atomic_t slc_enable_claimed;
	void __iomem *subchip_ctrl_reg;
	void __iomem *ub_aa_gpu_reg[4];
	void __iomem *crg_reg;
#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
	void __iomem *peri_crg_reg;
	void __iomem *xctrl_cpu_cfg_reg;
	void __iomem *lpis_actrl_reg;
	void __iomem *subchip_crg_reg;
	void __iomem *peri_pctrl_reg;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
	bool is_slc_available;
	u8 axcache_select;
	struct mutex slc_lock;
	struct gpu_vpartid vpartid[MAX_VPARTID_NUM];
#endif /* IS_ENABLED(CONFIG_MALI_XR_SLC) */
	atomic_t regulator_refcount;
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	struct xr_gpufreq_ops gpufreq_ops;
	u8 dvfs_type;
	u8 dvfs_id;
	atomic_t gpudvfs_ready;
	atomic_t gpufreq_refcount;
	u64 opp_lowest_freq_khz;
	bool is_get_utilization;
	u32 core_freq;
#endif
#if IS_ENABLED(CONFIG_MALI_XRING_CL_DVFS)
	bool cl_high_accel_flag;
	bool cl_med_accel_flag;
	bool cl_low_accel_flag;
	bool cl_no_accel_flag;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
	u8 mdr_type;
	u8 mdr_threshold[MDR_GPU_TYPES_COUNT];
	u8 mdr_count[MDR_GPU_TYPES_COUNT];
	u32 total_error_count;
	struct mutex mdr_lock;
	struct workqueue_struct *gpu_mdr_workq;
	struct work_struct gpu_mdr_work;
	u32 modid;
	struct kbase_context *kctx;
	u32 arg1;
	u32 arg2;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
	atomic_t vfreq_status;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
	struct kbase_core_mask_info core_info;
	u32 core_num;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_THERMAL_CONTROL)
	struct xr_gpuhp_cdev_ops thermal_ops;
#endif
#if IS_ENABLED(CONFIG_MALI_XR_BCL_CONTROL)
	struct xr_gpuhp_bcl_ops gpuhp_bcl_ops;
#endif
	u8 qos_int_id;
	u8 qos_remap_mode_val;
	struct mutex qos_lock;
#if IS_ENABLED(CONFIG_MALI_XR_GPU_DEBUG)
	char debug_proc[64];
#endif
};

#endif /* MALI_KBASE_CONFIG_PLATFORM_H */
