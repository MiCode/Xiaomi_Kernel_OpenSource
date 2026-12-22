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
#include "dpu_hw_rch.h"

#define RCH_MAX_INSTANCES  10

static struct dpu_hw_rch *g_rch_instances[RCH_MAX_INSTANCES];
static int g_rch_count;

static void dpu_hw_rch_register(struct dpu_hw_rch *rch)
{
	if (g_rch_count < RCH_MAX_INSTANCES)
		g_rch_instances[g_rch_count++] = rch;
}

void dpu_hw_rch_drm_status_reset_all(void)
{
	int i;

	for (i = 0; i < g_rch_count; i++)
		g_rch_instances[i]->channel_param.drm_enable = false;
}

static int dpu_hw_rch_res_init(struct dpu_hw_rch *hw_rch,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong rch hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_rch->blk_cap = base;

	hw_rch->hw.iomem_base = base_mem->base;
	hw_rch->hw.base_addr = base_mem->addr;
	hw_rch->hw.blk_id = base->id;
	hw_rch->hw.blk_offset = base->addr;
	hw_rch->hw.blk_len = base->len;
	hw_rch->hw.features = base->features;

	return 0;
}

static void dpu_rch_ops_init(unsigned long features,
		struct dpu_hw_rch_ops *ops)
{
	ops->channel_default_refine = dpu_hw_rdma_channel_default_refine;
	ops->layer_config = dpu_hw_rdma_layer_config;
	ops->channel_config = dpu_hw_rdma_channel_config;
	ops->reset = dpu_hw_rdma_reset;
	ops->mmu_tbu_config = dpu_mmu_tbu_config;
	ops->status_dump = dpu_hw_rdma_path_status_dump;
	ops->status_clear = dpu_hw_rdma_status_clear;
	ops->dbg_irq_enable = dpu_hw_rdma_path_dbg_irq_enable;
	ops->dbg_irq_clear = dpu_hw_rdma_path_dbg_irq_clear;
	ops->dbg_irq_dump = dpu_hw_rdma_path_dbg_irq_dump;
	ops->dbg_irq_status = dpu_hw_rdma_path_dbg_irq_status;
	ops->need_dump_buff_data = need_dump_buff_data;
	ops->dbg_irq_parse = dpu_hw_rdma_path_dbg_irq_parse;
}

struct dpu_hw_blk *dpu_hw_rch_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_rch *hw_rch;
	int ret;

	hw_rch = kzalloc(sizeof(*hw_rch), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_rch))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_rch_res_init(hw_rch, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init rch hw blk %d\n",
				base->id);
		kfree(hw_rch);
		return ERR_PTR(ret);
	}

	dpu_rch_ops_init(base->features, &hw_rch->ops);

	hw_rch->ops.channel_default_refine(&hw_rch->channel_param);

	dpu_hw_rch_register(hw_rch);

	return &hw_rch->hw;
}

void dpu_hw_rch_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_rch(hw));
}
