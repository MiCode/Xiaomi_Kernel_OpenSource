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

#include <linux/kernel.h>
#include <linux/slab.h>
#include "dpu_hw_outctrl_pre_cmps_special.h"

static int dpu_hw_outctrl_pre_cmps_special_res_init(
		struct dpu_hw_outctrl_pre_cmps_special *hw_outctrl_pre_cmps_special,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong outctrl_pre_cmps hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_outctrl_pre_cmps_special->blk_cap = base;

	hw_outctrl_pre_cmps_special->hw.iomem_base = base_mem->base;
	hw_outctrl_pre_cmps_special->hw.base_addr = base_mem->addr;
	hw_outctrl_pre_cmps_special->hw.blk_id = base->id;
	hw_outctrl_pre_cmps_special->hw.blk_offset = base->addr;
	hw_outctrl_pre_cmps_special->hw.blk_len = base->len;
	hw_outctrl_pre_cmps_special->hw.features = base->features;

	return 0;
}

static void dpu_outctrl_pre_cmps_special_ops_init(unsigned long features,
		struct dpu_hw_outctrl_pre_cmps_special_ops *ops)
{
	ops->obuf_crossbar_config = dpu_hw_outctrl_obuf_crossbar_config;
	ops->dsc_crossbar_config = dpu_hw_outctrl_dsc_crossbar_config;
	ops->dsc_enable = dpu_hw_outctrl_dsc_enable;
	ops->sbs_cfg = dpu_hw_outctrl_sbs_cfg;
	ops->tpg_tmg_test_enable = dpu_hw_outctrl_tpg_tmg_test_enable;
	ops->dd_crossbar_config = dpu_hw_outctrl_dd_crossbar_config;
	ops->outctrl_status_dump = dpu_hw_outctrl_crossbar_status_dump;
}

struct dpu_hw_blk *dpu_hw_outctrl_pre_cmps_special_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_outctrl_pre_cmps_special *hw_outctrl_pre_cmps_special;
	int ret;

	hw_outctrl_pre_cmps_special = kzalloc(sizeof(*hw_outctrl_pre_cmps_special), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_outctrl_pre_cmps_special))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_outctrl_pre_cmps_special_res_init(hw_outctrl_pre_cmps_special,
			base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init outctrl_pre_cmps hw blk %d\n",
				base->id);
		kfree(hw_outctrl_pre_cmps_special);
		return ERR_PTR(ret);
	}

	dpu_outctrl_pre_cmps_special_ops_init(base->features,
			&hw_outctrl_pre_cmps_special->ops);

	return &hw_outctrl_pre_cmps_special->hw;
}

void dpu_hw_outctrl_pre_cmps_special_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_outctrl_pre_cmps_special(hw));
}
