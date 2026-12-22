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
#include "dpu_hw_intr.h"

static int dpu_hw_intr_res_init(struct dpu_hw_intr *hw_intr,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong intr hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_intr->blk_cap = base;

	hw_intr->hw.iomem_base = base_mem->base;
	hw_intr->hw.base_addr = base_mem->addr;
	hw_intr->hw.blk_id = base->id;
	hw_intr->hw.blk_offset = base->addr;
	hw_intr->hw.blk_len = base->len;
	hw_intr->hw.features = base->features;

	hw_intr->intr_reg_num = dpu_hw_intr_get_nsec_irq_num();
	hw_intr->intr_reg_val =
			kcalloc(hw_intr->intr_reg_num, sizeof(u32), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_intr->intr_reg_val))
		return -ENOMEM;

	return 0;
}

static void dpu_intr_ops_init(unsigned long features,
		struct dpu_hw_intr_ops *ops)
{
	ops->enable = dpu_hw_intr_enable;
	ops->status_get = dpu_hw_intr_status_get;
	ops->raw_get = dpu_hw_intr_raw_get;
	ops->status_clear = dpu_hw_intr_status_clear;
	ops->status_dump = dpu_hw_intr_irq_status_dump;
	ops->pslverr_enable = dpu_hw_intr_pslverr_enable;
	ops->pslverr_clear = dpu_hw_intr_pslverr_clear;
	ops->pslverr_dump = dpu_hw_intr_pslverr_dump;
	ops->pslverr_parse = dpu_hw_intr_pslverr_parse;
	ops->status_get_all = dpu_hw_intr_irq_status_get_all;
	ops->status_get_from_cache = dpu_hw_intr_irq_status_get_from_cache;
}

struct dpu_hw_blk *dpu_hw_intr_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_intr *hw_intr;
	int ret;

	hw_intr = kzalloc(sizeof(*hw_intr), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_intr))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_intr_res_init(hw_intr, base, base_mem);

	if (ret) {
		DPU_ERROR("failed to init intr hw blk %d\n",
				base->id);
		kfree(hw_intr);
		return ERR_PTR(ret);
	}

	dpu_intr_ops_init(base->features, &hw_intr->ops);

	return &hw_intr->hw;
}

void dpu_hw_intr_deinit(struct dpu_hw_blk *hw)
{
	struct dpu_hw_intr *hw_intr;

	if (hw) {
		hw_intr = to_dpu_hw_intr(hw);
		kfree(hw_intr->intr_reg_val);
		kfree(hw_intr);
	}
}
