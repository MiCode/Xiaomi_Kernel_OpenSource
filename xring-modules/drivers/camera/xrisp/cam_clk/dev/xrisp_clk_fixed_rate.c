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

#include <linux/clk-provider.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/err.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include "xrisp_clk_common.h"
#include "xrisp_clk_fixed_rate.h"

/*
 * DOC: basic fixed-rate clock that cannot gate
 *
 * Traits of this clock:
 * prepare - clk_(un)prepare only ensures parents are prepared
 * enable - clk_enable only ensures parents are enabled
 * rate - rate is always a fixed value.  No clk_set_rate support
 * parent - fixed parent.  No clk_set_parent support
 */

static struct clk_fixed_rate *xrisp_to_clk_fixed_rate(struct clk_hw *hw)
{
	return container_of(hw, struct clk_fixed_rate, hw);
}

static unsigned long xrisp_clk_fixed_rate_recalc_rate(struct clk_hw *hw,
		unsigned long parent_rate)
{
	struct clk_fixed_rate *fixed = xrisp_to_clk_fixed_rate(hw);

	return fixed->fixed_rate;
}

static unsigned long xrisp_clk_fixed_rate_recalc_accuracy(struct clk_hw *hw,
		unsigned long parent_accuracy)
{
	struct clk_fixed_rate *fixed = xrisp_to_clk_fixed_rate(hw);
	unsigned long accuracy;

	if (fixed->flags & CLK_FIXED_RATE_PARENT_ACCURACY)
		accuracy = parent_accuracy;
	else
		accuracy = fixed->fixed_accuracy;

	return accuracy;
}

const struct clk_ops xrisp_clk_fixed_rate_ops = {
	.recalc_rate = xrisp_clk_fixed_rate_recalc_rate,
	.recalc_accuracy = xrisp_clk_fixed_rate_recalc_accuracy,
};

struct clk_hw *devm_xrisp_clk_hw_fixed_rate(struct device *dev,
		struct device_node *np, const char *name,
		const char *parent_name, const struct clk_hw *parent_hw,
		const struct clk_parent_data *parent_data, unsigned long flags,
		unsigned long fixed_rate, unsigned long fixed_accuracy,
		unsigned long clk_fixed_flags)
{
	struct clk_fixed_rate *fixed;
	struct clk_hw *hw;
	struct clk_init_data init = {};
	int ret;

	/* allocate fixed-rate clock */
	fixed = devm_kzalloc(dev, sizeof(*fixed), GFP_KERNEL);
	if (!fixed) {
		xrisp_clkerr("allocate fixed-rate clock failed");
		return ERR_PTR(-ENOMEM);
	}

	init.name = name;
	init.ops = &xrisp_clk_fixed_rate_ops;
	init.flags = flags;
	init.parent_names = parent_name ? &parent_name : NULL;
	init.parent_hws = parent_hw ? &parent_hw : NULL;
	init.parent_data = parent_data;
	if (parent_name || parent_hw || parent_data)
		init.num_parents = 1;
	else
		init.num_parents = 0;

	/* struct clk_fixed_rate assignments */
	fixed->flags = clk_fixed_flags;
	fixed->fixed_rate = fixed_rate;
	fixed->fixed_accuracy = fixed_accuracy;
	fixed->hw.init = &init;

	/* register the clock */
	hw = &fixed->hw;

	ret = clk_hw_register(NULL, hw);
	if (ret) {
		xrisp_clkerr("register fixed-rate clock failed: %d", ret);
		fixed->hw.init = NULL;
		return ERR_PTR(ret);
	}
	/* init is local variable, need set NULL before func */
	fixed->hw.init = NULL;
	return hw;
}
EXPORT_SYMBOL_GPL(devm_xrisp_clk_hw_fixed_rate);
