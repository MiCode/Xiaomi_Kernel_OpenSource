// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include "dpu_hw_lpctrl.h"
#include "dpu_hw_lpctrl_ops.h"

static int dpu_lpctrl_res_init(struct dpu_hw_lpctrl *hw_lpctrl,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong lpctrl hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_lpctrl->blk_cap = base;

	hw_lpctrl->hw.iomem_base = base_mem->base;
	hw_lpctrl->hw.base_addr = base_mem->addr;
	hw_lpctrl->hw.blk_id = base->id;
	hw_lpctrl->hw.blk_offset = base->addr;
	hw_lpctrl->hw.blk_len = base->len;
	hw_lpctrl->hw.features = base->features;

	return 0;
}

static void dpu_lpctrl_ops_init(struct dpu_hw_lpctrl_ops *ops)
{
	ops->dvfs_clr = dpu_hw_lpctrl_dvfs_clr;
	ops->dvfs_intr_clr = dpu_hw_lpctrl_dvfs_intr_clr;
	ops->dvfs_intr_enable = dpu_hw_lpctrl_dvfs_intr_enable;
	ops->dvfs_intr_disable = dpu_hw_lpctrl_dvfs_intr_disable;
	ops->dvfs_status_dump = dpu_hw_lpctrl_dvfs_status_dump;
	ops->dvfs_enable = dpu_hw_lpctrl_dvfs_enable;
	ops->dvfs_disable = dpu_hw_lpctrl_dvfs_disable;
	ops->doze_cfg = dpu_hw_lpctrl_doze_cfg;
	ops->gpc_lpctrl_init = dpu_hw_lpctrl_gpc_init;
}

struct dpu_hw_blk *dpu_hw_lpctrl_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_lpctrl *hw_lpctrl;
	int ret;

	hw_lpctrl = kzalloc(sizeof(*hw_lpctrl), GFP_KERNEL);
	if (!hw_lpctrl)
		return ERR_PTR(-ENOMEM);

	ret = dpu_lpctrl_res_init(hw_lpctrl, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init lpctrl hw blk %d\n",
				base->id);
		kfree(hw_lpctrl);
		return ERR_PTR(ret);
	}

	dpu_lpctrl_ops_init(&hw_lpctrl->ops);

	return &hw_lpctrl->hw;
}

void dpu_hw_lpctrl_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_lpctrl(hw));
}
