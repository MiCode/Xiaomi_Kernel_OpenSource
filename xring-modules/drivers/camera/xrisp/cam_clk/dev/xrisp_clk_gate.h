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

#ifndef XR_CLK_GATE_H
#define XR_CLK_GATE_H

#include <linux/clk-provider.h>
#include <linux/spinlock.h>

struct xrisp_clk_gate {
	struct clk_hw hw;
	void __iomem *enable;
	unsigned int ebits; /* bit mask */
	struct clk_hw **friend_hw;
	unsigned int sync_time;
	spinlock_t *lock;
};

struct clk_hw *devm_xrisp_clk_hw_gate(struct device *dev, const char *name,
				   const char *parent_name,
				   struct clk_hw **friend_hw,
				   unsigned long flags, void __iomem *reg,
				   unsigned int offset, unsigned int bit_mask,
				   unsigned int sync_time, spinlock_t *lock);

#endif /* XR_CLK_GATE_H */
