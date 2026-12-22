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

#ifndef XRISP_CLK_DEBUG_H
#define XRISP_CLK_DEBUG_H

int xrisp_debug_clk_register(struct device *dev, struct clk_hw *clks[], unsigned int count);
void xrisp_debug_clk_unregister(void);
// struct clk_hw *find_clk_hw_by_name(const char *clk_name);
int xrisp_clk_debug_init(void);
void xrisp_clk_debug_exit(void);

#endif /* XRISP_CLK_DEBUG_H */
