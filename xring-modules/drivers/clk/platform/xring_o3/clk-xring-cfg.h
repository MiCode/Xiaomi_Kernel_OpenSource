/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef __XR_CLK_XRING_O3_H__
#define __XR_CLK_XRING_O3_H__

#include <linux/platform_device.h>
#include "dt-bindings/xring/platform-specific/fcm_acpu_address_map.h"
#include "dt-bindings/xring/platform-specific/peri_crg.h"
#include "dt-bindings/xring/xr-o3-clock.h"

#define MEDIA1_RST_STAT_OFFSET PERI_CRG_CLKGT15_READ
#define MEDIA1_RST_STAT_MASK   PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA1_RS_PERI_MASK
#define MEDIA2_RST_STAT_OFFSET PERI_CRG_CLKGT15_READ
#define MEDIA2_RST_STAT_MASK   PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA2_RS_PERI_MASK
#define BASE_ACPU_PERI_CRG     ACPU_PERI_CRG
#define BASE_ACPU_MEDIA1_CRG   ACPU_MEDIA1_CRG_TOP
#define BASE_ACPU_M2_CRG       ACPU_M2_SUBSYS_CRG
#define BASE_ACPU_HSS1_CRG     ACPU_HSS1_CRG
#define BASE_ACPU_HSS2_CRG     ACPU_HSS2_CRG
#define BASE_ACPU_HSS2SUB_CRG     ACPU_HSS2_SUB_CRG
#define BASE_ACPU_LPIS_CRG     ACPU_LPIS_CRG
#define BASE_ACPU_LMS_CRG      ACPU_LMS_CRG
#define BASE_ACPU_LPIS_ACTRL   ACPU_LPIS_ACTRL

#if IS_ENABLED(CONFIG_XRING_CLK_O3)
int xring_clocks_init(void);
int xring_clocks_exit(void);
#else
static inline int xring_clocks_init(void) { return; }
static inline int xring_clocks_exit(void) { return; }
#endif

#endif /* __XR_CLK_XRING_O3_H__ */
