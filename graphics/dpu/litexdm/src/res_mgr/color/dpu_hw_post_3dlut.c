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
#include "dpu_hw_post_3dlut.h"
#include "dpu_hw_3dlut_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_post_3dlut_ops_init(struct dpu_hw_post_3dlut_ops *ops)
{
	ops->enable = dpu_hw_3dlut_enable;
	ops->set_3dlut = dpu_hw_post_3dlut_set;
	ops->flush = dpu_hw_3dlut_flush;
	ops->get_3dlut = dpu_hw_3dlut_get;
}

struct dpu_hw_blk *dpu_hw_post_3dlut_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_3dlut *hw_3dlut;
	struct dpu_post_3dlut_cap *cap;
	int ret;

	cap = &dpu_cap->post_3dlut[cap_idx];
	hw_3dlut = dpu_mem_alloc(sizeof(*hw_3dlut));
	dpu_check_and_return(!hw_3dlut, NULL, "hw_scaler is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_3dlut->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post 3dlut hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_3dlut);
		return NULL;
	}

	dpu_post_3dlut_ops_init(&hw_3dlut->ops);

	return &hw_3dlut->hw;
}

void dpu_hw_post_3dlut_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_3dlut(hw));
}

void postpq_3dlut_commit(struct color_postpq *postpq,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);

	if (!lut_3d || !hw_cfg->value)
		return;

	lut_3d->ops.set_3dlut(&lut_3d->hw, hw_cfg);
}

void postpq_3dlut_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_3DLUT_EN);

	if (!lut_3d)
		return;

	struct layer_config config;
	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		lut_3d->ops.enable(&lut_3d->hw, true, &config);
	} else {
		postpq->enabled_features &= ~feature;
		lut_3d->ops.enable(&lut_3d->hw, false, &config);
	}
}

void postpq_3dlut_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);

	if (!lut_3d)
		return;

	struct layer_config config;
	lut_3d->ops.flush(&lut_3d->hw, false, &config);
}
