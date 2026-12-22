/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VDEC_POWER_BASE_H_
#define _XRING_VDEC_POWER_BASE_H_

#include "xring/power_mgr/xring_vdec_power_common.h"
#include "xring/xring_vdec_log.h"

int xring_vdec_power_on(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level);
int xring_vdec_power_off(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level);

void xring_vdec_force_power_off(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level);
int xring_vdec_force_power_on(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level);

#endif // _XRING_VDEC_POWER_BASE_H_
