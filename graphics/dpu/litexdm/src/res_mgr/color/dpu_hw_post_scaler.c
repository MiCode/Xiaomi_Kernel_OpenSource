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
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_scaler_ops.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_scaler_ops_init(struct dpu_hw_post_scaler_ops *ops)
{
	ops->enable = dpu_hw_post_scaler_enable;
	ops->set = dpu_hw_post_scaler_set;
	ops->flush = dpu_hw_post_scaler_flush;
	ops->get = dpu_hw_post_scaler_get;
	ops->status_dump = dpu_hw_post_scaler_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_scaler_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_scaler *hw_scaler;
	struct dpu_post_scaler_cap *cap;
	int ret;

	cap = &dpu_cap->post_scaler[cap_idx];
	hw_scaler = dpu_mem_alloc(sizeof(struct dpu_hw_post_scaler));
	dpu_check_and_return(!hw_scaler, NULL, "hw_scaler is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_scaler->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post scaler hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_scaler);
		return NULL;
	}

	dpu_post_scaler_ops_init(&hw_scaler->ops);

	return &hw_scaler->hw;
}

void dpu_hw_post_scaler_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_scaler(hw));
}


void postpq_scaler_commit_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top || !scaler || !hw_cfg->value)
		return;

	hw_post_pipe_top->ops.scaler_output_size_set(&hw_post_pipe_top->hw, hw_cfg);
	scaler->ops.set(&scaler->hw, hw_cfg);
	scaler->ops.flush(&scaler->hw);
}

void postpq_scaler_enable_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_SCALER_EN);

	hw_post_pipe_top = postpq->hw_post_pipe_top;
	if (!hw_post_pipe_top || !scaler)
		return;

	hw_post_pipe_top->ops.scaler_output_size_set(&hw_post_pipe_top->hw, hw_cfg);

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		scaler->ops.enable(&scaler->hw, true);
	} else {
		postpq->enabled_features &= ~feature;
		scaler->ops.enable(&scaler->hw, false);
	}
}

void postpq_scaler_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);

	if (!scaler)
		return;

	scaler->ops.flush(&scaler->hw);
}