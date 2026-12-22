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
#include "dpu_hw_wb_scaler.h"

static int dpu_hw_wb_scaler_res_init(struct dpu_hw_wb_scaler *hw_wb_scaler,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong wb scaler hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_wb_scaler->blk_cap = base;

	hw_wb_scaler->hw.iomem_base = base_mem->base;
	hw_wb_scaler->hw.base_addr = base_mem->addr;
	hw_wb_scaler->hw.blk_id = base->id;
	hw_wb_scaler->hw.blk_offset = base->addr;
	hw_wb_scaler->hw.blk_len = base->len;
	hw_wb_scaler->hw.features = base->features;

	return 0;
}

static void dpu_wb_scaler_ops_init(unsigned long features,
		struct dpu_hw_wb_scaler_ops *ops)
{
	ops->enable = dpu_hw_wb_scaler_enable;
	ops->set = dpu_hw_wb_scaler_set;
}

struct dpu_hw_blk *dpu_hw_wb_scaler_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_wb_scaler *wb_scaler;
	int ret;

	wb_scaler = kzalloc(sizeof(*wb_scaler), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(wb_scaler))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_wb_scaler_res_init(wb_scaler, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init wb scaler hw blk %d\n",
				base->id);
		kfree(wb_scaler);
		return ERR_PTR(ret);
	}

	dpu_wb_scaler_ops_init(base->features, &wb_scaler->ops);

	return &wb_scaler->hw;
}

void dpu_hw_wb_scaler_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_wb_scaler(hw));
}
