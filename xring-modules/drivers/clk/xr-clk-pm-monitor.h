/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef __XR_CLK_PM_MONITOR_H__
#define __XR_CLK_PM_MONITOR_H__

#include <linux/platform_device.h>

#if IS_ENABLED(CONFIG_XRING_CLK_PM_MONITOR)
int xr_clk_pm_monitor_init(void);
void xr_clk_pm_monitor_exit(void);
#else
static inline int xr_clk_pm_monitor_init(void) { return 0; }
static inline int xr_clk_pm_monitor_exit(void) { return 0; }
#endif

#endif /* __XR_CLK_PM_MONITOR_H__ */
