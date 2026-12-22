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
#include "dpu_hw_rch_top.h"

static void dpu_hw_enable_icg(struct dpu_hw_blk *hw,
		bool enable)
{
	DPU_ERROR("icg enable: %u\n", enable);
}

static int dpu_hw_rch_top_res_init(struct dpu_hw_rch_top *hw_rch_top,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong rch_top hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_rch_top->blk_cap = base;

	hw_rch_top->hw.iomem_base = base_mem->base;
	hw_rch_top->hw.base_addr = base_mem->addr;
	hw_rch_top->hw.blk_id = base->id;
	hw_rch_top->hw.blk_offset = base->addr;
	hw_rch_top->hw.blk_len = base->len;
	hw_rch_top->hw.features = base->features;

	return 0;
}

static void dpu_rch_top_ops_init(unsigned long features,
		struct dpu_hw_rch_top_ops *ops)
{
	ops->enable_icg = dpu_hw_enable_icg;
	ops->status_dump = dpu_hw_rdma_top_status_dump;
}

struct dpu_hw_blk *dpu_hw_rch_top_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_rch_top *hw_rch_top;
	int ret;

	hw_rch_top = kzalloc(sizeof(*hw_rch_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_rch_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_rch_top_res_init(hw_rch_top, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init rch_top hw blk %d\n",
				base->id);
		kfree(hw_rch_top);
		return ERR_PTR(ret);
	}

	dpu_rch_top_ops_init(base->features, &hw_rch_top->ops);

	return &hw_rch_top->hw;
}

void dpu_hw_rch_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_rch_top(hw));
}
