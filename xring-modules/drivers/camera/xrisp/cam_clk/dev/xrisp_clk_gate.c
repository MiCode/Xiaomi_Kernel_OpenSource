// SPDX-License-Identifier: GPL-2.0-only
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
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/slab.h>

#include "xrisp_clk.h"
#include "xrisp_clk_gate.h"

#define to_xrisp_clk_gate(_hw) container_of(_hw, struct xrisp_clk_gate, hw)

static int clk_gate_prepare(struct clk_hw *hw)
{
	struct xrisp_clk_gate *gate = to_xrisp_clk_gate(hw);
	struct clk *friend_clk = get_friend_clk((gate->friend_hw));
	int ret = 0;

	/* if friend clk exist,enable it */
	if (friend_clk != NULL) {
		ret = clk_prepare(friend_clk);
		if (ret) {
			xrisp_clkerr("friend clock:%s prepare failed!\n",
				__clk_get_name(friend_clk));
			return ret;
		}
	}

	return ret;
}

static int clk_gate_enable(struct clk_hw *hw)
{
	struct xrisp_clk_gate *gate = to_xrisp_clk_gate(hw);
	struct clk *friend_clk = get_friend_clk((gate->friend_hw));
	int ret = 0;

	/* enable clock */
	if (gate->enable != NULL)
		writel(gate->ebits, gate->enable);

	/* if friend clk exist,enable it */
	if (friend_clk != NULL) {
		ret = clk_enable(friend_clk);
		if (ret) {
			xrisp_clkerr("friend clock:%s enable failed!\n",
				__clk_get_name(friend_clk));
			return ret;
		}
	}

	if (gate->sync_time > 0)
		udelay(gate->sync_time);

	// clk_enable_trace_record(hw);

	return ret;
}

static void clk_gate_disable(struct clk_hw *hw)
{
#ifndef CONFIG_XRING_CLK_ALWAYS_ON
#define CLK_GATE_DISABLE_OFFSET		0x4
	struct xrisp_clk_gate *gate = to_xrisp_clk_gate(hw);
	struct clk *friend_clk = get_friend_clk((gate->friend_hw));

	if (gate->enable != NULL)
		writel(gate->ebits, gate->enable + CLK_GATE_DISABLE_OFFSET);

	/* if friend clk exist, disable it . */
	if (friend_clk != NULL)
		clk_disable(friend_clk);

	// clk_disable_trace_record(hw);
#endif
}

static void clk_gate_unprepare(struct clk_hw *hw)
{
#ifndef CONFIG_XRING_CLK_ALWAYS_ON
	struct xrisp_clk_gate *gate = to_xrisp_clk_gate(hw);
	struct clk *friend_clk = get_friend_clk((gate->friend_hw));

	if (friend_clk != NULL)
		clk_unprepare(friend_clk);

#endif
}

const struct clk_ops clk_gate_ops = {
	.prepare        = clk_gate_prepare,
	.unprepare      = clk_gate_unprepare,
	.enable         = clk_gate_enable,
	.disable        = clk_gate_disable,
};

struct clk_hw *devm_xrisp_clk_hw_gate(struct device *dev, const char *name,
				   const char *parent_name,
				   struct clk_hw **friend_hw,
				   unsigned long flags, void __iomem *reg,
				   unsigned int offset, unsigned int bit_mask,
				   unsigned int sync_time, spinlock_t *lock)

{
	struct xrisp_clk_gate *gate = NULL;
	struct clk_hw *hw = NULL;
	struct clk_init_data init;
	int ret;

	gate = devm_kzalloc(dev, sizeof(struct xrisp_clk_gate), GFP_KERNEL);
	if (!gate) {
		xrisp_clkerr("devm_kzalloc failed\n");
		return ERR_PTR(-ENOMEM);
	}

	/* if bit_mask is 0, represents the enable reg is fake */
	gate->enable = NULL;
	if (bit_mask)
		gate->enable = reg + offset;

	gate->ebits = bit_mask;
	gate->lock = lock;
	gate->sync_time = sync_time;
	gate->friend_hw = friend_hw;

	init.name = name;
	init.ops = &clk_gate_ops;
	init.flags = flags;
	init.parent_names = parent_name ? &parent_name : NULL;
	init.num_parents = parent_name ? 1 : 0;

	gate->hw.init = &init;
	hw = &gate->hw;

	ret = clk_hw_register(NULL, hw);
	if (ret) {
		xrisp_clkerr("clk_hw_register failed\n");
		return ERR_PTR(ret);
	}
	/* init is local variable, need set NULL before func */
	gate->hw.init = NULL;
	return hw;
}
EXPORT_SYMBOL_GPL(devm_xrisp_clk_hw_gate);
