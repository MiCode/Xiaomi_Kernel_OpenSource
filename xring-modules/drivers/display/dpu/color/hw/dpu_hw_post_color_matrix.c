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
#include "dpu_hw_post_color_matrix.h"
#include "dpu_hw_color_matrix_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_color_matrix_ops_init(struct dpu_hw_post_color_matrix_ops *ops)
{
	ops->enable = dpu_hw_color_matrix_enable;
	ops->set_matrix = dpu_hw_color_matrix_set;
	ops->flush = dpu_hw_color_matrix_flush;
	ops->status_dump = dpu_hw_color_matrix_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_color_matrix_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_color_matrix *color_matrix;
	int ret;

	color_matrix = kzalloc(sizeof(struct dpu_hw_post_color_matrix), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(color_matrix))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&color_matrix->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init color_matrix hw blk %d\n",
				base->id);
		kfree(color_matrix);
		return ERR_PTR(ret);
	}
	color_matrix->blk_cap = base;
	dpu_post_color_matrix_ops_init(&color_matrix->ops);

	return &color_matrix->hw;
}

void dpu_hw_post_color_matrix_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_color_matrix(hw));
}

void postpq_color_matrix_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_color_matrix *color_matrix = to_dpu_hw_post_feature(HW_POST_COLOR_MATRIX, postpq);

	if (!color_matrix)
		return;
	if (hw_cfg->value > 0) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_COLOR_MATRIX_EN);
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_COLOR_MATRIX_EN);
		color_matrix->ops.enable(&color_matrix->hw, false);
	}
}

void postpq_color_matrix_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_color_matrix *color_matrix = to_dpu_hw_post_feature(HW_POST_COLOR_MATRIX, postpq);

	if (!color_matrix)
		return;

	color_matrix->ops.set_matrix(&color_matrix->hw, hw_cfg);
}

void postpq_color_matrix_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_color_matrix *color_matrix = to_dpu_hw_post_feature(HW_POST_COLOR_MATRIX, postpq);

	if (!color_matrix)
		return;

	color_matrix->ops.status_dump(&color_matrix->hw);
}

void postpq_color_matrix_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_COLOR_MATRIX",
			DPU_CRTC_POSTPQ_COLOR_MATRIX, sizeof(struct dpu_color_martix_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_COLOR_MATRIX_EN",
			DPU_CRTC_POSTPQ_COLOR_MATRIX_EN, 0, 1);
}
