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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_post_color_matrix.h"
#include "dpu_hw_color_matrix_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_color_matrix_ops_init(struct dpu_hw_post_color_matrix_ops *ops)
{
	ops->enable = dpu_hw_color_matrix_enable;
	ops->set_matrix = dpu_hw_color_matrix_set;
	ops->flush = dpu_hw_color_matrix_flush;
}

struct dpu_hw_blk *dpu_hw_post_color_matrix_init(struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_color_matrix *color_matrix;
	struct dpu_post_color_matrix_cap *cap;
	int ret;

	cap = &dpu_cap->post_color_matrix[cap_idx];
	color_matrix = dpu_mem_alloc(sizeof(struct dpu_hw_post_color_matrix));
	dpu_check_and_return(!color_matrix, NULL, "color_matrix is null\n");

	ret = dpu_hw_pq_base_cap_init(&color_matrix->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init color_matrix hw blk %d\n",
				cap->base.id);
		dpu_mem_free(color_matrix);
		return NULL;
	}

	dpu_post_color_matrix_ops_init(&color_matrix->ops);

	return &color_matrix->hw;
}

void dpu_hw_post_color_matrix_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_color_matrix(hw));
}

void postpq_color_matrix_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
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

void postpq_color_matrix_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_color_matrix *color_matrix = to_dpu_hw_post_feature(HW_POST_COLOR_MATRIX, postpq);

	if (!color_matrix || !hw_cfg->value)
		return;

	color_matrix->ops.set_matrix(&color_matrix->hw, hw_cfg);
}
