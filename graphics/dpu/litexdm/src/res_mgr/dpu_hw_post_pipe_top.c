// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"

static int dpu_hw_post_pipe_cap_init(struct dpu_hw_post_pipe_top *hw_post_pipe_top,
		struct dpu_post_pipe_top_cap *post_pipe_top_cap, struct dpu_iomem *base_mem)
{
	const struct dpu_post_pipe_top_cap *blk_cap = post_pipe_top_cap;

	uint32_t base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + blk_cap->base.addr + blk_cap->base.len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong post_pipe_top hw info 0x%x, %d, 0x%x, %d\n",
				blk_cap->base.addr, blk_cap->base.len,
				base_mem->addr, base_mem->len);
		return -1;
	}

	hw_post_pipe_top->blk_cap = blk_cap;

	hw_post_pipe_top->hw.iomem_base = base_mem->base;
	hw_post_pipe_top->hw.base_addr = base_mem->addr;
	hw_post_pipe_top->hw.blk_id = blk_cap->base.id;
	hw_post_pipe_top->hw.blk_offset = blk_cap->base.addr;
	hw_post_pipe_top->hw.blk_len = blk_cap->base.len;
	hw_post_pipe_top->hw.features = blk_cap->base.features;

	return 0;
}

static void dpu_post_pipe_top_ops_init(unsigned long features,
		struct dpu_hw_post_pipe_top_ops *ops)
{
	ops->port_config = dpu_post_pipe_port_config;
	ops->rc_stream_config = dpu_post_pipe_rc_stream_config;
	ops->rc_config = dpu_post_pipe_rc_config;
	ops->rc_enable = dpu_post_pipe_rc_enable;
	ops->crc_dump = dpu_post_pipe_crc_dump;

	ops->mul_matrix_enable = dpu_post_pipe_mul_matrix_enable;
	ops->mul_matrix_set = dpu_post_pipe_mul_matrix_set;
	ops->dither_set = dpu_post_pipe_dither_set;
	ops->dither_enable = dpu_post_pipe_dither_enable;
	ops->r2y_enable = dpu_post_pipe_r2y_enable;
	ops->r2y_set = dpu_post_pipe_r2y_set;
	ops->y2r_enable = dpu_post_pipe_y2r_enable;
	ops->y2r_set = dpu_post_pipe_y2r_set;
	ops->scaler_output_size_set = dpu_post_pipe_scaler_out_size_set;
}

struct dpu_hw_blk *dpu_hw_post_pipe_top_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_post_pipe_top_cap *post_pipe_top_cap;
	int ret;

	post_pipe_top_cap = &dpu_cap->post_pipe_top[cap_idx];
	hw_post_pipe_top = dpu_mem_alloc(sizeof(*hw_post_pipe_top));
	if (!hw_post_pipe_top)
		return NULL;

	ret = dpu_hw_post_pipe_cap_init(hw_post_pipe_top, post_pipe_top_cap, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init mixer hw blk %d\n", post_pipe_top_cap->base.id);
		dpu_mem_free(hw_post_pipe_top);
		return NULL;
	}

	dpu_post_pipe_top_ops_init(post_pipe_top_cap->base.features, &hw_post_pipe_top->ops);

	return &hw_post_pipe_top->hw;
}

void dpu_hw_post_pipe_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_pipe_top(hw));
}
