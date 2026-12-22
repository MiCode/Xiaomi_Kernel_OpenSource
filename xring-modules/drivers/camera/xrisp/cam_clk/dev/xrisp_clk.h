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

#ifndef XRISP_CLK_H
#define XRISP_CLK_H

#include <linux/clk-provider.h>
#include <linux/platform_device.h>
#include "xrisp_clk_common.h"
#include "xrisp_clk_fixed_rate.h"
#include "xrisp_clk_gate.h"
#include "xrisp_clk_divider.h"

extern struct platform_driver xrisp_hw_clk_driver;

#define get_friend_clk(_hw)     (_hw ? ((*_hw)->clk) : NULL)

enum xrisp_clk_basecrg_e {
	XRISP_CLK_MEDIA2CRG,
	XRISP_CLK_ISPCRG,
	XRISP_CLK_ISPMCU,
	XRISP_CLK_MAX_BASECRG,
};

static inline struct clk_hw *devm_xrisp_clk_hw_fixed(struct device *dev, const char *name, int rate)
{
	return devm_xrisp_clk_hw_fixed_rate(dev, NULL, name, NULL,
				NULL, NULL, 0, rate, 0, 0);
}

static inline struct clk_hw *devm_xrisp_clk_hw_divider(struct device *dev, const char *name,
						const char *parent,
						void __iomem *reg, u8 shift, u8 width,
						void __iomem *ack_reg, u8 ack_shift,
						u32 clk_divider_flags)
{
	spinlock_t *lock = get_xrisp_clk_lock();

	return	devm_xrisp_clk_hw_register_divider(dev, name, parent,
				CLK_SET_RATE_PARENT | CLK_OPS_PARENT_ENABLE,
				reg, shift, width, clk_divider_flags,
				ack_reg, ack_shift, lock);
}

static inline struct clk_hw *devm_xrisp_clk_hw_gt(struct device *dev, const char *name,
				const char *parent, struct clk_hw **friend_hw,
				void __iomem *reg, unsigned int offset,
				unsigned int bit_shift,
				unsigned int sync_time)
{
	spinlock_t *lock = get_xrisp_clk_lock();

	return devm_xrisp_clk_hw_gate(dev, name, parent, friend_hw, CLK_SET_RATE_PARENT,
				reg, offset, (1UL << bit_shift), sync_time,
				lock);
}

#endif /* XRISP_CLK_H */
