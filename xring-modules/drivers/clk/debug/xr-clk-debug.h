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

#ifndef __XR_CLK_DEBUG_H__
#define __XR_CLK_DEBUG_H__

#if IS_ENABLED(CONFIG_XRING_CLK_DEBUG)
int xr_debug_clk_register(struct device *dev, struct clk_hw *clks[], unsigned int count);
void xr_debug_clk_unregister(void);
int xring_clk_debug_init(void);
void xring_clk_debug_exit(void);
#else
static inline int xr_debug_clk_register(struct device *dev, struct clk_hw *clks[],
								unsigned int count)
{
	return 0;
}
static inline void xr_debug_clk_unregister(void) {}
static inline int xring_clk_debug_init(void)
{
	return 0;
}
static inline void xring_clk_debug_exit(void) {}
#endif

#endif /* __XR_CLK_DEBUG_H__ */
