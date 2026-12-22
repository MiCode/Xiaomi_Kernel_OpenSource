// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2024 XRing Technologies Co., Ltd.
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

#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpq_top_ops.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_hw_postpq_top_ops_init(struct dpu_hw_postpq_top_ops *ops)
{
	ops->init = dpu_hw_postpq_top_pipe_init;
	ops->feature_enable = dpu_hw_postpq_top_enable;
	ops->set_scaler_output_size = dpu_hw_post_scaler_output_size_set;
	ops->set_dither = dpu_hw_post_dither_set;
	ops->set_r2y = dpu_hw_post_rgb2yuv_set;
	ops->set_y2r = dpu_hw_post_yuv2rgb_set;
	ops->set_csc_matrix = dpu_hw_csc_matrix_set;
	ops->get_dither_loc = dpu_hw_post_dither_proc_loc_get;
	ops->get_loc = dpu_hw_post_proc_loc_get;
	ops->flush = dpu_hw_postpq_top_flush;
}

struct dpu_hw_blk *dpu_hw_postpq_top_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_postpq_top *hw_pospq_top;
	struct dpu_post_pq_top_cap *cap;
	int ret;

	cap = &dpu_cap->post_pq_top[cap_idx];
	hw_pospq_top = dpu_mem_alloc(sizeof(*hw_pospq_top));
	dpu_check_and_return(!hw_pospq_top, NULL, "hw_pospq_top is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_pospq_top->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post pq top hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_pospq_top);
		return NULL;
	}

	dpu_hw_postpq_top_ops_init(&hw_pospq_top->ops);

	return &hw_pospq_top->hw;
}

void dpu_hw_postpq_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_postpq_top(hw));
}

void postpq_r2y_commit_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	if (!postpq || !hw_cfg || !hw_cfg->value)
		return;

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top) {
		DPU_ERROR("Invalid parameter, %pK\n", hw_post_pipe_top);
		return;
	}

	hw_post_pipe_top->ops.r2y_set(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_r2y_enable_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_R2Y_EN);

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_ERROR("Invalid parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;

	hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_dither_lite_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_DITHER_LITE_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_y2r_commit_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	if (!postpq || !hw_cfg || !hw_cfg->value)
		return;

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top) {
		DPU_ERROR("Invalid parameter, %pK\n", hw_post_pipe_top);
		return;
	}

	hw_post_pipe_top->ops.y2r_set(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_y2r_enable_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_Y2R_EN);

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_DEBUG("null parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;

	hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_csc_matrix_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top || !hw_cfg->value)
		return;

	postpq_top->ops.set_csc_matrix(&postpq_top->hw, hw_cfg);
}

void postpq_csc_matrix_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_CSC_MATRIX_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_dither_commit_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	hw_post_pipe_top = postpq->hw_post_pipe_top;

	if (!hw_post_pipe_top || !hw_cfg->value)
		return;
	hw_post_pipe_top->ops.dither_set(&hw_post_pipe_top->hw, hw_cfg->data);
}

void postpq_dither_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_DITHER_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_top_flush(struct color_postpq *postpq)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top)
		return;

	postpq_top->ops.flush(&postpq_top->hw);
}

void postpq_top_init(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top) {
		DPU_COLOR_DEBUG("postpq_top is null\n");
		return;
	}

	postpq_top->ops.init(&postpq_top->hw, cfg);
}