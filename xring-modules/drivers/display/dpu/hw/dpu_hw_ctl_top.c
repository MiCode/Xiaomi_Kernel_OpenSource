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
#include "dpu_hw_ctl_top.h"
#include "dpu_hw_ctl_ops.h"

static int dpu_hw_ctl_top_res_init(struct dpu_hw_ctl_top *hw_ctl_top,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong ctl_top hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_ctl_top->blk_cap = base;

	hw_ctl_top->hw.iomem_base = base_mem->base;
	hw_ctl_top->hw.base_addr = base_mem->addr;
	hw_ctl_top->hw.blk_id = base->id;
	hw_ctl_top->hw.blk_offset = base->addr;
	hw_ctl_top->hw.blk_len = base->len;
	hw_ctl_top->hw.features = base->features;

	return 0;
}

static void dpu_ctl_top_ops_init(unsigned long features,
		struct dpu_hw_ctl_top_ops *ops)
{
	ops->wb_input_position_config = dpu_hw_wb_input_position_setup;
	ops->top_ctl_cfg_rdy = dpu_hw_top_ctl_cfg_rdy;
	ops->top_ctl_cfg_rdy_status = dpu_hw_top_ctl_cfg_rdy_status;
	ops->obuf_crossbar_config = dpu_hw_obuf_crossbar_config;
	ops->status_dump = dpu_hw_ctrl_top_status_dump;
	ops->status_clear = dpu_hw_ctrl_top_status_clear;
}

struct dpu_hw_blk *dpu_hw_ctl_top_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_ctl_top *hw_ctl_top;
	int ret;

	hw_ctl_top = kzalloc(sizeof(*hw_ctl_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_ctl_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_ctl_top_res_init(hw_ctl_top, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init ctl_top hw blk %d\n",
				base->id);
		kfree(hw_ctl_top);
		return ERR_PTR(ret);
	}

	dpu_ctl_top_ops_init(base->features, &hw_ctl_top->ops);

	return &hw_ctl_top->hw;
}

void dpu_hw_ctl_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_ctl_top(hw));
}
