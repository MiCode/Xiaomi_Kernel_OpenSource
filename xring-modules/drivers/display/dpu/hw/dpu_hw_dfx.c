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
#include "dpu_hw_dfx.h"

static int dpu_hw_dfx_res_init(struct dpu_hw_dfx *hw_dfx,
		struct dpu_hw_base *base, struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong dfx hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_dfx->blk_cap = base;

	hw_dfx->hw.iomem_base = base_mem->base;
	hw_dfx->hw.base_addr = base_mem->addr;
	hw_dfx->hw.blk_id = base->id;
	hw_dfx->hw.blk_offset = base->addr;
	hw_dfx->hw.blk_len = base->len;
	hw_dfx->hw.features = base->features;

	return 0;
}

static void dpu_dfx_ops_init(struct dpu_hw_dfx_ops *ops)
{
	ops->tc_enable = dpu_hw_dfx_tc_enable;
	ops->irq_enable = dpu_hw_dfx_irq_enable;
	ops->irq_clear = dpu_hw_dfx_irq_clear;
	ops->irq_dump = dpu_hw_dfx_irq_dump;
	ops->irq_status = dpu_hw_dfx_irq_status;
	ops->tc_wave_complete = dpu_hw_dfx_tc_waveform_complete;
	ops->snapshot_capture = dpu_hw_dfx_snapshot_capture;
}

struct dpu_hw_blk *dpu_hw_dfx_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_dfx *hw_dfx;
	int ret;

	hw_dfx = kzalloc(sizeof(*hw_dfx), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_dfx))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_dfx_res_init(hw_dfx, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init dfx hw blk %d\n",
				base->id);
		kfree(hw_dfx);
		return ERR_PTR(ret);
	}

	dpu_dfx_ops_init(&hw_dfx->ops);

	return &hw_dfx->hw;
}

void dpu_hw_dfx_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_dfx(hw));
}
