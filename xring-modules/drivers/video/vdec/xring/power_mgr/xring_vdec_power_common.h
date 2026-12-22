/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_POWER_COMMON_H_
#define _XRING_VDEC_POWER_COMMON_H_

#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include "common/hantrovcmd_priv.h"
#include "plat/include/xring_vdec_platform_wrapper.h"

#define VDEC_RG_NAME_LEN 128

/**
 * @brief Power domain types
 *
 * Defines different functional scopes of power domains and their
 * associated hardware components.
 */
enum xring_vdec_pd_type {
	POWER_TYPE_VDEC_CORE,
	POWER_TYPE_VDEC_SUBSYS,
	POWER_TYPE_VDEC_MEDIA,
	POWER_TYPE_VDEC_MAX,
};

/**
 * @brief Power Domain Hierarchy Levels
 *
 * Indicates power level divided by relationship with vdec hardware power supply.
 * power domain that directly supplies power to the vdec hardware is level 0,
 * and other power domains that rely on hardware power are higher levels.
 *
 * Platform-specific mapping between power levels and types
 *
 * Mapping Rules:
 * -----------------------------------------------------------
 * | Platform | Power Level ==> Corresponding Power Type      |
 * |----------|-----------------------------------------------|
 * |   O1     | PD_LEVEL_0 ==> POWER_TYPE_VDEC_CORE           |
 * |          | PD_LEVEL_1 ==> POWER_TYPE_VDEC_SUBSYS         |
 * |----------|-----------------------------------------------|
 * |   O3     | PD_LEVEL_0 ==> POWER_TYPE_VDEC_SUBSYS         |
 * |          | PD_LEVEL_1 ==> POWER_TYPE_VDEC_MEDIA          |
 * -----------------------------------------------------------
 *
 * Note: The mapping relationship may vary across hardware architectures.
 * Implement platform-specific mapping logic when handling power operations.
 */
enum xring_vdec_pd_level {
	PD_LEVEL_0,
	PD_LEVEL_1,
	PD_LEVEL_MAX,
};

enum xring_vdec_sr_status {
	POWER_IS_NONSR,
	POWER_IS_SUSPENDING,
	POWER_IS_SUSPENDED,
	POWER_IS_RESUMING,
	POWER_IS_RESUMED,
};

struct xring_vdec_pd_level_info {
	char rg_name[VDEC_RG_NAME_LEN];
	struct regulator *rg;
	enum xring_vdec_pd_type pd_type;
	atomic_t power_count;
};

struct xring_vdec_pm_runtime {
	struct mutex rpm_lock;
	u8 idled;
	u8 enable;
};

struct xring_vdec_pm_core {
	int cores;
	u8 *hwregs[HXDEC_MAX_CORES][HW_CORE_MAX];
};

struct xring_vdec_power_mgr {
	struct device *dev;
	struct xring_vdec_power_smmu *smmu;
	struct xring_vdec_power_clock *clk_info;
	struct xring_vdec_power_qos qos;
	struct xring_vdec_pm_core core_info;
	struct xring_vdec_pd_level_info power[PD_LEVEL_MAX];
	struct xring_vdec_pm_runtime runtime;
	struct mutex pm_lock;
	enum xring_vdec_sr_status sr_status;
	u8 always_on;
	/* true means trigger abort but abort irq bottom half not execute, can't power off */
	u8 in_abort;
};

struct xring_vdec_pm_ops {
	struct xring_vdec_power_mgr*(*pm_init)(struct platform_device *pdev);
	void (*pm_deinit)(struct xring_vdec_power_mgr *pm);
	int  (*pm_inst_get)(struct xring_vdec_power_mgr *pm);
	void (*pm_inst_put)(struct xring_vdec_power_mgr *pm);
	int  (*pm_probe_get)(struct xring_vdec_power_mgr *pm);
	void (*pm_probe_put)(struct xring_vdec_power_mgr *pm);
	int  (*pm_runtime_init)(struct platform_device *pdev, struct xring_vdec_power_mgr *pm);
	void (*pm_runtime_deinit)(struct platform_device *pdev);
	int  (*pm_runtime_get)(struct xring_vdec_power_mgr *pm);
	int  (*pm_runtime_get_noresume)(struct xring_vdec_power_mgr *pm);
	void (*pm_runtime_put)(vcmd_mgr_t *vcmd_mgr);
	int  (*pm_hw_reset)(struct device *dev);
	bool (*power_is_desired)(struct xring_vdec_power_mgr *pm);
	bool (*power_is_suspending)(struct xring_vdec_power_mgr *pm);
};

extern const struct dev_pm_ops xring_vdec_dev_pm_ops;
extern struct xring_vdec_pm_ops xring_vdec_helper_pm_ops;
#endif // _XRING_VDEC_POWER_COMMON_H_
