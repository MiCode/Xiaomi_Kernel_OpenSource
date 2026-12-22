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

#include <linux/device.h>
#include <linux/delay.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/err.h>
#include <linux/string.h>
#include <linux/log2.h>
#include "dt-bindings/xring/xr-clk-provider.h"
#include "xrisp_clk.h"
#include "xrisp_clk_divider.h"

#define to_xrisp_clk_divider(_hw) container_of(_hw, struct xrisp_clk_divider, hw)


static inline u32 clk_div_readl(struct xrisp_clk_divider *divider)
{
	if (divider->flags & CLK_DIVIDER_BIG_ENDIAN)
		return ioread32be(divider->reg);
	else
		return readl(divider->reg);
}

static inline void clk_div_writel(struct xrisp_clk_divider *divider, u32 val)
{
	if (divider->flags & CLK_DIVIDER_BIG_ENDIAN)
		iowrite32be(val, divider->reg);
	else
		writel(val, divider->reg);
}

static unsigned int xrisp_get_maxdiv(u8 width, unsigned long flags)
{
	if (flags & CLK_DIVIDER_ONE_BASED)
		return clk_div_mask(width);
	else if (flags & CLK_DIVIDER_POWER_OF_TWO)
		return 1 << clk_div_mask(width);
	else
		return clk_div_mask(width) + 1;
}


static unsigned int xrisp_get_div(unsigned int val, unsigned long flags, u8 width)
{
	if (flags & CLK_DIVIDER_ONE_BASED)
		return val;
	else if (flags & CLK_DIVIDER_POWER_OF_TWO)
		return 1 << val;
	else if (flags & CLK_DIVIDER_MAX_AT_ZERO)
		return val ? val : clk_div_mask(width) + 1;
	else
		return val + 1;
}

static unsigned int xrisp_get_val(unsigned int div_val, unsigned long flags, u8 width)
{
	if (flags & CLK_DIVIDER_ONE_BASED)
		return div_val;
	else if (flags & CLK_DIVIDER_POWER_OF_TWO)
		return __ffs(div_val);
	else if (flags & CLK_DIVIDER_MAX_AT_ZERO)
		return (div_val == clk_div_mask(width) + 1) ? 0 : div_val;
	else
		return div_val - 1;
}

static unsigned long xrisp_divider_recalc_rate(struct clk_hw *hw, unsigned long parent_rate,
				unsigned int val, unsigned long flags, unsigned long width)
{
	unsigned int div_val;

	div_val = xrisp_get_div(val, flags, width);
	if (!div_val) {
		WARN(!(flags & CLK_DIVIDER_ALLOW_ZERO),
			"%s: Zero divisor and CLK_DIVIDER_ALLOW_ZERO not set\n",
			clk_hw_get_name(hw));
		return parent_rate;
	}

	return DIV_ROUND_UP_ULL((u64)parent_rate, div_val);
}

static unsigned long clk_divider_recalc_rate(struct clk_hw *hw,
		unsigned long parent_rate)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);
	unsigned int val = 0;

	val = clk_div_readl(divider) >> divider->shift;
	val &= clk_div_mask(divider->width);

	return xrisp_divider_recalc_rate(hw, parent_rate, val, divider->flags, divider->width);
}

static bool xrisp_is_valid_div(unsigned int div_val,	unsigned long flags)
{
	if (flags & CLK_DIVIDER_POWER_OF_TWO)
		return is_power_of_2(div_val);
	else
		return true;
}

static int xrisp_div_round_up(unsigned long parent_rate, unsigned long rate,
				unsigned long flags)
{
	int div_val = DIV_ROUND_UP_ULL((u64)parent_rate, rate);

	if (flags & CLK_DIVIDER_POWER_OF_TWO)
		div_val = __roundup_pow_of_two(div_val);

	return div_val;
}

static int xrisp_div_round_closest(unsigned long parent_rate, unsigned long rate,
			      unsigned long flags)
{
	int up, down;
	unsigned long up_rate, down_rate;

	up = DIV_ROUND_UP_ULL((u64)parent_rate, rate);
	down = parent_rate / rate;
	if (!down)
		down = 1;

	if (flags & CLK_DIVIDER_POWER_OF_TWO) {
		up = __roundup_pow_of_two(up);
		down = __rounddown_pow_of_two(down);
	}

	up_rate = DIV_ROUND_UP_ULL((u64)parent_rate, up);
	down_rate = DIV_ROUND_UP_ULL((u64)parent_rate, down);

	return (rate - up_rate) <= (down_rate - rate) ? up : down;
}

static int xrisp_div_round(unsigned long parent_rate, unsigned long rate,
				unsigned long flags)
{
	if (flags & CLK_DIVIDER_ROUND_CLOSEST)
		return xrisp_div_round_closest(parent_rate, rate, flags);
	else
		return xrisp_div_round_up(parent_rate, rate, flags);
}

static bool xrisp_is_best_div(unsigned long rate, unsigned long now,
			 unsigned long best, unsigned long flags)
{
	if (flags & CLK_DIVIDER_ROUND_CLOSEST)
		return abs(rate - now) < abs(rate - best);
	else
		return now <= rate && now > best;
}

static int xrisp_next_div(int div_val, unsigned long flags)
{
	div_val++;

	if (flags & CLK_DIVIDER_POWER_OF_TWO)
		return __roundup_pow_of_two(div_val);
	else
		return div_val;
}

static int clk_divider_bestdiv(struct clk_hw *hw, struct clk_hw *parent,
					unsigned long rate,
					unsigned long *best_parent_rate,
					u8 width, unsigned long flags)
{
	int i, bestdiv = 0;
	unsigned long parent_rate, best = 0, now, maxdiv;
	unsigned long parent_rate_saved = *best_parent_rate;

	if (!rate)
		rate = 1;

	maxdiv = xrisp_get_maxdiv(width, flags);

	if (!(clk_hw_get_flags(hw) & CLK_SET_RATE_PARENT)) {
		parent_rate = *best_parent_rate;
		bestdiv = xrisp_div_round(parent_rate, rate, flags);
		bestdiv = bestdiv == 0 ? 1 : bestdiv;
		bestdiv = bestdiv > maxdiv ? maxdiv : bestdiv;
		return bestdiv;
	}
	/*
	 * The maximum divider we can use without overflowing
	 * unsigned long in rate * i below
	 */
	maxdiv = min((ULONG_MAX / rate), (maxdiv));

	for (i = xrisp_next_div(0, flags); i <= maxdiv;
						i = xrisp_next_div(i, flags)) {
		if (rate * i == parent_rate_saved) {
			/*
			 * It's the most ideal case if the requested rate can be
			 * divided from parent clock without needing to change
			 * parent rate, so return the divider immediately.
			 */
			*best_parent_rate = parent_rate_saved;
			return i;
		}
		parent_rate = clk_hw_round_rate(parent, rate * i);
		now = DIV_ROUND_UP_ULL((u64)parent_rate, i);
		if (xrisp_is_best_div(rate, now, best, flags)) {
			bestdiv = i;
			best = now;
			*best_parent_rate = parent_rate;
		}
	}

	if (!bestdiv) {
		bestdiv = xrisp_get_maxdiv(width, flags);
		*best_parent_rate = clk_hw_round_rate(parent, 1);
	}

	return bestdiv;
}

static int xrisp_divider_determine_rate(struct clk_hw *hw,
				struct clk_rate_request *req,
				u8 width, unsigned long flags)
{
	int div_val;

	div_val = clk_divider_bestdiv(hw, req->best_parent_hw, req->rate,
					&req->best_parent_rate, width, flags);
	if (div_val == 0)
		return -EINVAL;
	req->rate = DIV_ROUND_UP_ULL((u64)req->best_parent_rate, div_val);

	return 0;
}

static long clk_divider_round_rate(struct clk_hw *hw, unsigned long rate,
				unsigned long *prate)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);

	/* if read only, just return current value */
	if (divider->flags & CLK_DIVIDER_READ_ONLY) {
		u32 val;

		val = clk_div_readl(divider) >> divider->shift;
		val &= clk_div_mask(divider->width);

		return divider_ro_round_rate(hw, rate, prate, NULL,
					divider->width, divider->flags, val);
	}
	return divider_round_rate(hw, rate, prate, NULL,
				  divider->width, divider->flags);
}

static int clk_divider_determine_rate(struct clk_hw *hw,
				struct clk_rate_request *req)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);

	return xrisp_divider_determine_rate(hw, req, divider->width,
				divider->flags);
}

static int xrisp_divider_get_val(unsigned long rate, unsigned long parent_rate,
				u8 width, unsigned long flags)
{
	unsigned int div_val, value;

	div_val = DIV_ROUND_UP_ULL((u64)parent_rate, rate);

	if (!xrisp_is_valid_div(div_val, flags))
		return -EINVAL;
	value = xrisp_get_val(div_val, flags, width);
	return min_t(unsigned int, value, clk_div_mask(width));
}

static int clk_divider_set_rate(struct clk_hw *hw, unsigned long rate,
				unsigned long parent_rate)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);
	int value;
	unsigned long flags = 0;
	u32 val;
	u8 ret = 0;

	value = xrisp_divider_get_val(rate, parent_rate,
					divider->width, divider->flags);
	if (value < 0)
		return value;

	if (divider->lock)
		spin_lock_irqsave(divider->lock, flags);
	else
		__acquire(divider->lock);

	/* unsecurity clk set rate here */
	if (divider->flags & CLK_DIVIDER_HIWORD_MASK) {
		val = clk_div_mask(divider->width) << (divider->shift + 16);
	} else {
		val = clk_div_readl(divider);
		val &= ~(clk_div_mask(divider->width) << divider->shift);
	}
	val |= (u32)value << divider->shift;

	clk_div_writel(divider, val);

	if (divider->lock)
		spin_unlock_irqrestore(divider->lock, flags);
	else
		__release(divider->lock);

	udelay(2);

	return ret;
}

static int clk_divider_save_context(struct clk_hw *hw)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);
	u32 val;

	if (divider->flags & CLK_DYNAMIC_POFF_AREA)
		return 0;
	val = clk_div_readl(divider) >> divider->shift;
	divider->saved_div = val & clk_div_mask(divider->width);
	return 0;
}

static void clk_divider_restore_context(struct clk_hw *hw)
{
	struct xrisp_clk_divider *divider = to_xrisp_clk_divider(hw);
	u32 val;

	if (divider->flags & CLK_DYNAMIC_POFF_AREA)
		return;

	if (divider->flags & CLK_DIVIDER_HIWORD_MASK) {
		val = clk_div_mask(divider->width) << (divider->shift + 16);
	} else {
		val = clk_div_readl(divider);
		val &= ~(clk_div_mask(divider->width) << divider->shift);
	}
	val |= (u32)(divider->saved_div) << divider->shift;

	clk_div_writel(divider, val);
}

const struct clk_ops clk_divider_ops = {
	.recalc_rate = clk_divider_recalc_rate,
	.round_rate = clk_divider_round_rate,
	.determine_rate = clk_divider_determine_rate,
	.set_rate = clk_divider_set_rate,
	.save_context = clk_divider_save_context,
	.restore_context = clk_divider_restore_context,
};

static struct clk_hw *xrisp_clk_hw_register_divider(struct device *dev,
		const char *name, const char *parent_name, unsigned long flags,
		void __iomem *reg, u8 shift, u8 width, u32 clk_divider_flags,
		void __iomem *ack_reg, u8 ack_shift,
		spinlock_t *lock)
{
	struct xrisp_clk_divider *div_val;
	struct clk_hw *hw;
	struct clk_init_data init = {};
	int ret;

	if (clk_divider_flags & CLK_DIVIDER_HIWORD_MASK) {
		if (width + shift > 16) {
			xrisp_clkerr("divider value exceeds LOWORD field\n");
			return ERR_PTR(-EINVAL);
		}
	}
	/* allocate the divider */
	div_val = kzalloc(sizeof(*div_val), GFP_KERNEL);
	if (!div_val) {
		xrisp_clkerr("devm_xrisp_clk_hw_register_divider: kzalloc failed");
		return ERR_PTR(-ENOMEM);
	}

	init.name = name;
	init.ops = &clk_divider_ops;
	init.flags = flags;
	init.parent_names = parent_name ? &parent_name : NULL;
	if (parent_name)
		init.num_parents = 1;
	else
		init.num_parents = 0;

	/* struct xrisp_clk_divider assignments */
	div_val->reg = reg;
	div_val->shift = shift;
	div_val->width = width;
	div_val->flags = clk_divider_flags;
	div_val->lock = lock;
	div_val->hw.init = &init;
	div_val->ack_reg = ack_reg;
	div_val->ack_shift = ack_shift;

	/* register the clock */
	hw = &div_val->hw;
	ret = clk_hw_register(dev, hw);
	if (ret) {
		kfree(div_val);
		return ERR_PTR(ret);
	}

	return hw;
}

/**
 * xrisp_clk_hw_unregister_divider - unregister a clk divider
 * @hw: hardware-specific clock data to unregister
 */
static void xrisp_clk_hw_unregister_divider(struct clk_hw *hw)
{
	struct xrisp_clk_divider *div_ptr;

	div_ptr = to_xrisp_clk_divider(hw);

	clk_hw_unregister(hw);
	kfree(div_ptr);
}

static void devm_xrisp_clk_hw_release_divider(struct device *dev, void *res)
{
	xrisp_clk_hw_unregister_divider(*(struct clk_hw **)res);
}

struct clk_hw *devm_xrisp_clk_hw_register_divider(struct device *dev,
		const char *name, const char *parent_name, unsigned long flags,
		void __iomem *reg, u8 shift, u8 width, u32 clk_divider_flags,
		void __iomem *ack_reg, u8 ack_shift,
		spinlock_t *lock)
{
	struct clk_hw **ptr, *hw;

	ptr = devres_alloc(devm_xrisp_clk_hw_release_divider, sizeof(*ptr), GFP_KERNEL);
	if (!ptr) {
		xrisp_clkerr("devres_alloc failed");
		return ERR_PTR(-ENOMEM);
	}

	hw = xrisp_clk_hw_register_divider(dev, name, parent_name,
				flags, reg, shift, width, clk_divider_flags,
				ack_reg, ack_shift, lock);

	if (IS_ERR(hw)) {
		devres_free(ptr);
		return hw;
	}

	*ptr = hw;
	devres_add(dev, ptr);
	return hw;
}
EXPORT_SYMBOL_GPL(devm_xrisp_clk_hw_register_divider);
