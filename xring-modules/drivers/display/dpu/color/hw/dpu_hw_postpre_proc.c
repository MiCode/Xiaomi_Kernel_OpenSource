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

#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_postpre_proc_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_base_ops.h"
#include "dpu_crtc.h"

static void dpu_hw_postpre_proc_ops_init(struct dpu_hw_postpre_proc_ops *ops)
{
	ops->feature_enable = dpu_hw_post_preproc_enable;
	ops->set_eotf_oetf = dpu_hw_post_ltm_eotf_oetf_set;
	ops->set_mul_matrix = dpu_hw_post_mul_matrix_set;
	ops->flush = dpu_hw_post_preproc_flush;
}

struct dpu_hw_blk *dpu_hw_postpre_proc_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_postpre_proc *hw_post_pre_proc;
	int ret;

	hw_post_pre_proc = kzalloc(sizeof(*hw_post_pre_proc), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_post_pre_proc))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_post_pre_proc->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post pre proc hw blk %d\n",
				base->id);
		kfree(hw_post_pre_proc);
		return ERR_PTR(ret);
	}
	hw_post_pre_proc->blk_cap = base;
	dpu_hw_postpre_proc_ops_init(&hw_post_pre_proc->ops);

	return &hw_post_pre_proc->hw;
}

void dpu_hw_postpre_proc_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_postpre_proc(hw));
}

void postpq_ltm_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_LTM",
			DPU_CRTC_POSTPQ_LTM, sizeof(struct dpu_ltm_cfg));

	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_MUL_MATRIX",
		DPU_CRTC_POSTPQ_MUL_MATRIX, sizeof(struct dpu_post_matrix_3x4_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_LTM_EN",
			DPU_CRTC_POSTPQ_LTM_EN, 0, 1);
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_MUL_MATRIX_EN",
			DPU_CRTC_POSTPQ_MUL_MATRIX_EN, 0, 1);
}

void postpq_ltm_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_postpre_proc *pre_proc = to_dpu_hw_post_feature(HW_POST_PRE_PROC, postpq);

	if (!pre_proc)
		return;

	pre_proc->ops.set_eotf_oetf(&pre_proc->hw, hw_cfg);
}

void postpq_ltm_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(DPU_CRTC_POSTPQ_LTM_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_mul_matrix_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;

	if (!hw_post_pipe_top)
		return;
	hw_post_pipe_top->ops.mul_matrix_set(&hw_post_pipe_top->hw,
			hw_cfg->data);
}

void postpq_mul_matrix_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(DPU_CRTC_POSTPQ_MUL_MATRIX_EN);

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
