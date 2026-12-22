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
#include "dpu_hw_outctrl_pre_cmps.h"

static int dpu_hw_outctrl_pre_cmps_res_init(struct dpu_hw_outctrl_pre_cmps *hw_outctrl_pre_cmps,
		struct dpu_hw_base *base, struct dpu_iomem *base_mem)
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

	hw_outctrl_pre_cmps->blk_cap = base;

	hw_outctrl_pre_cmps->hw.iomem_base = base_mem->base;
	hw_outctrl_pre_cmps->hw.base_addr = base_mem->addr;
	hw_outctrl_pre_cmps->hw.blk_id = base->id;
	hw_outctrl_pre_cmps->hw.blk_offset = base->addr;
	hw_outctrl_pre_cmps->hw.blk_len = base->len;
	hw_outctrl_pre_cmps->hw.features = base->features;

	return 0;
}

static void dpu_outctrl_pre_cmps_ops_init(unsigned long features,
		struct dpu_hw_outctrl_pre_cmps_ops *ops)
{
	ops->port_config = dpu_hw_outctrl_pre_cmps_port_config;
	ops->inspect_enable = dpu_hw_outctrl_inspect_enable;
	ops->inspect_set = dpu_hw_outctrl_inspect_set;
	ops->inspect_get = dpu_hw_outctrl_inspect_get;
	ops->inspect_status_dump = dpu_hw_outctrl_inspect_status_dump;
	ops->status_dump = dpu_hw_outctrl_status_dump;
}

struct dpu_hw_blk *dpu_hw_outctrl_pre_cmps_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_outctrl_pre_cmps *hw_outctrl_pre_cmps;
	int ret;

	hw_outctrl_pre_cmps = kzalloc(sizeof(*hw_outctrl_pre_cmps), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_outctrl_pre_cmps))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_outctrl_pre_cmps_res_init(hw_outctrl_pre_cmps, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init outctrl_pre_cmps hw blk %d\n",
				base->id);
		kfree(hw_outctrl_pre_cmps);
		return ERR_PTR(ret);
	}

	dpu_outctrl_pre_cmps_ops_init(base->features, &hw_outctrl_pre_cmps->ops);

	return &hw_outctrl_pre_cmps->hw;
}

void dpu_hw_outctrl_pre_cmps_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_outctrl_pre_cmps(hw));
}
