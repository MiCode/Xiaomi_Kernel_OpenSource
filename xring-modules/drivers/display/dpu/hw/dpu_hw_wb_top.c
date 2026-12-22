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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include "dpu_hw_wb_top.h"

static void dpu_hw_init(struct dpu_hw_blk *hw)
{
	DPU_ERROR("init wb top\n");
}

static int dpu_hw_wb_top_res_init(struct dpu_hw_wb_top *hw_wb_top,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong wb_top hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_wb_top->blk_cap = base;

	hw_wb_top->hw.iomem_base = base_mem->base;
	hw_wb_top->hw.base_addr = base_mem->addr;
	hw_wb_top->hw.blk_id = base->id;
	hw_wb_top->hw.blk_offset = base->addr;
	hw_wb_top->hw.blk_len = base->len;
	hw_wb_top->hw.features = base->features;

	return 0;
}

static void dpu_wb_top_ops_init(unsigned long features,
		struct dpu_hw_wb_top_ops *ops)
{
	ops->init = dpu_hw_init;
	ops->status_dump = dpu_hw_wb_top_status_dump;
	ops->status_clear = dpu_hw_wb_top_status_clear;
	ops->debug_enable = dpu_hw_wb_top_ro_trig_enable;
	ops->dbg_irq_enable = dpu_hw_wb_top_dbg_irq_enable;
	ops->dbg_irq_clear = dpu_hw_wb_top_dbg_irq_clear;
	ops->dbg_irq_dump = dpu_hw_wb_top_dbg_irq_dump;
	ops->dbg_irq_parse = dpu_hw_wb_top_dbg_irq_parse;
	ops->wb_crc_enable = dpu_hw_wb_top_crc_enable;
	ops->wb_crc_get = dpu_hw_wb_top_crc_get;
}

struct dpu_hw_blk *dpu_hw_wb_top_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_wb_top *hw_wb_top;
	int ret;

	hw_wb_top = kzalloc(sizeof(*hw_wb_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_wb_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_wb_top_res_init(hw_wb_top, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init wb_top hw blk %d\n",
				base->id);
		kfree(hw_wb_top);
		return ERR_PTR(ret);
	}

	dpu_wb_top_ops_init(base->features, &hw_wb_top->ops);

	return &hw_wb_top->hw;
}

void dpu_hw_wb_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_wb_top(hw));
}
