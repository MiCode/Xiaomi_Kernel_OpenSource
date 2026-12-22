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

#include <linux/slab.h>
#include "dpu_hw_post_pipe_top.h"

static int dpu_hw_post_pipe_cap_init(struct dpu_hw_post_pipe_top *hw_post_pipe_top,
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + base->addr + base->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong post_pipe_top hw info 0x%x, %d, 0x%x, %d\n",
				base->addr, base->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}

	hw_post_pipe_top->blk_cap = base;

	hw_post_pipe_top->hw.iomem_base = base_mem->base;
	hw_post_pipe_top->hw.base_addr = base_mem->addr;
	hw_post_pipe_top->hw.blk_id = base->id;
	hw_post_pipe_top->hw.blk_offset = base->addr;
	hw_post_pipe_top->hw.blk_len = base->len;
	hw_post_pipe_top->hw.features = base->features;

	return 0;
}

static void dpu_post_pipe_top_ops_init(unsigned long features,
		struct dpu_hw_post_pipe_top_ops *ops)
{
	ops->port_config = dpu_post_pipe_port_config;
	ops->rc_stream_config = dpu_post_pipe_rc_stream_config;
	ops->rc_config = dpu_post_pipe_rc_config;
	ops->rc_enable = dpu_post_pipe_rc_enable;
	ops->status_dump = dpu_post_pipe_top_status_dump;
	ops->mul_matrix_enable = dpu_post_pipe_mul_matrix_enable;
	ops->mul_matrix_set = dpu_post_pipe_mul_matrix_set;
	ops->dither_set = dpu_post_pipe_dither_set;
	ops->dither_enable = dpu_post_pipe_dither_enable;
	ops->status_clear = dpu_post_pipe_top_status_clear;
	ops->crc_dump = dpu_post_pipe_crc_dump;
#ifdef XRING_DPU_HAS_SOURCE_SPLIT
	ops->sourcesplit_enable = dpu_post_sourcesplit_enable;
	ops->s2o_config = dpu_post_s2o_config;
	ops->o2s_config = dpu_post_o2s_config;
#endif
	ops->r2y_enable = dpu_post_pipe_r2y_enable;
	ops->r2y_set = dpu_post_pipe_r2y_set;
	ops->y2r_enable = dpu_post_pipe_y2r_enable;
	ops->y2r_set = dpu_post_pipe_y2r_set;
	ops->scaler_output_size_set = dpu_post_pipe_scaler_out_size_set;
	ops->dd_wdma_config = dpu_post_pipe_dd_wdma_config;
	ops->dd_crossbar_config = dpu_outctrl_dd_crossbar_config;
	ops->dd_crossbar_disable = dpu_outctrl_dd_crossbar_disable;
	ops->get_postpipe_dbg_irq = dpu_post_pipe_dbg_irq_get;
	ops->set_second_level_dbg_irq = dpu_post_pipe_second_level_irq_set;
}

struct dpu_hw_blk *dpu_hw_post_pipe_top_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	int ret;

	hw_post_pipe_top = kzalloc(sizeof(*hw_post_pipe_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_post_pipe_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_post_pipe_cap_init(hw_post_pipe_top, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init mixer hw blk %d\n",
				base->id);
		kfree(hw_post_pipe_top);
		return ERR_PTR(ret);
	}

	dpu_post_pipe_top_ops_init(base->features, &hw_post_pipe_top->ops);

	return &hw_post_pipe_top->hw;
}

void dpu_hw_post_pipe_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_pipe_top(hw));
}
