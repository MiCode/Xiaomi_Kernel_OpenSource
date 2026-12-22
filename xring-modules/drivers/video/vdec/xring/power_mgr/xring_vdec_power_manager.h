/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VDEC_POWER_MANAGER_H_
#define _XRING_VDEC_POWER_MANAGER_H_

#include "xring/power_mgr/xring_vdec_power_common.h"

static inline bool xring_vdec_power_is_desired(struct xring_vdec_power_mgr *pm)
{
	return (atomic_read(&pm->power[PD_LEVEL_0].power_count) &&
				pm->sr_status != POWER_IS_SUSPENDED);
}

static inline bool xring_vdec_power_is_suspending(struct xring_vdec_power_mgr *pm)
{
	return pm->sr_status == POWER_IS_SUSPENDING;
}

struct xring_vdec_power_mgr *xring_vdec_power_mgr_init(struct platform_device *pdev);
void xring_vdec_power_mgr_deinit(struct xring_vdec_power_mgr *pm);

int xring_vdec_pm_runtime_init(struct platform_device *pdev, struct xring_vdec_power_mgr *pm);
void xring_vdec_pm_runtime_deinit(struct platform_device *pdev);

int xring_vdec_runtime_power_get(struct xring_vdec_power_mgr *pm);
int xring_vdec_runtime_power_get_noresume(struct xring_vdec_power_mgr *pm);
void xring_vdec_runtime_power_put(vcmd_mgr_t *vcmd_mgr);

int xring_vdec_inst_power_get(struct xring_vdec_power_mgr *pm);
void xring_vdec_inst_power_put(struct xring_vdec_power_mgr *pm);

int xring_vdec_probe_power_get(struct xring_vdec_power_mgr *pm);
void xring_vdec_probe_power_put(struct xring_vdec_power_mgr *pm);

int xring_vdec_reset(struct device *dev);

/* Registered callback function */
int xring_vdec_pm_system_resume(struct device *dev);
int xring_vdec_pm_system_suspend(struct device *dev);

int xring_vdec_pm_runtime_suspend(struct device *dev);
int xring_vdec_pm_runtime_resume(struct device *dev);

#endif
