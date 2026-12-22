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

#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_postpre_proc_ops.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_hw_postpre_proc_ops_init(struct dpu_hw_postpre_proc_ops *ops)
{
	ops->feature_enable = dpu_hw_post_preproc_enable;
	ops->set_eotf_oetf = dpu_hw_post_ltm_eotf_oetf_set;
	ops->set_mul_matrix = dpu_hw_post_mul_matrix_set;
	ops->flush = dpu_hw_post_preproc_flush;
}

struct dpu_hw_blk *dpu_hw_postpre_proc_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_postpre_proc *hw_post_pre_proc;
	struct dpu_post_pre_proc_cap *cap;
	int ret;

	cap = &dpu_cap->post_pre_proc[cap_idx];
	hw_post_pre_proc = dpu_mem_alloc(sizeof(*hw_post_pre_proc));
	dpu_check_and_return(!hw_post_pre_proc, NULL, "hw_post_pre_proc is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_post_pre_proc->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post pre proc hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_post_pre_proc);
		return NULL;
	}

	dpu_hw_postpre_proc_ops_init(&hw_post_pre_proc->ops);

	return &hw_post_pre_proc->hw;
}

void dpu_hw_postpre_proc_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_postpre_proc(hw));
}

void postpq_ltm_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_postpre_proc *pre_proc = to_dpu_hw_post_feature(HW_POST_PRE_PROC, postpq);

	if (!pre_proc || !hw_cfg->value)
		return;

	pre_proc->ops.set_eotf_oetf(&pre_proc->hw, hw_cfg);
}

void postpq_ltm_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_LTM_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_mul_matrix_commit_o3(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	hw_post_pipe_top = postpq->hw_post_pipe_top;

	if (!hw_post_pipe_top)
		return;
	hw_post_pipe_top->ops.mul_matrix_set(&hw_post_pipe_top->hw,
			hw_cfg->data);
}

void postpq_mul_matrix_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_MUL_MATRIX_EN);

	if (hw_cfg->value)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_pre_proc_flush(struct color_postpq *postpq)
{
	struct dpu_hw_postpre_proc *postpre_proc = to_dpu_hw_post_feature(HW_POST_PRE_PROC, postpq);

	if (!postpre_proc)
		return;

	postpre_proc->ops.flush(&postpre_proc->hw);
}