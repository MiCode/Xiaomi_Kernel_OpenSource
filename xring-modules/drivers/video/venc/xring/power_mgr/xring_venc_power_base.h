/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VENC_POWER_BASE_H_
#define _XRING_VENC_POWER_BASE_H_

#include "xring/power_mgr/xring_venc_power_common.h"
#include "xring/xring_venc_log.h"

int xring_venc_power_on(struct xring_venc_power_mgr *pm, enum xring_venc_pd_level pd_level);
int xring_venc_power_off(struct xring_venc_power_mgr *pm, enum xring_venc_pd_level pd_level);

void xring_venc_force_power_off(struct xring_venc_power_mgr *pm, enum xring_venc_pd_level pd_level);
int xring_venc_force_power_on(struct xring_venc_power_mgr *pm, enum xring_venc_pd_level pd_level);

#endif // _XRING_VENC_POWER_BASE_H_
