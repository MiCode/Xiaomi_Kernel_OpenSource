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
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_scaler_ops.h"
#include "dpu_post_color.h"
#include "dpu_crtc.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_post_scaler_ops_init(struct dpu_hw_post_scaler_ops *ops)
{
	ops->enable = dpu_hw_post_scaler_enable;
	ops->dump_enable = dpu_hw_post_scaler_dump_enable;
	ops->set = dpu_hw_post_scaler_set;
	ops->flush = dpu_hw_post_scaler_flush;
	ops->get = dpu_hw_post_scaler_get;
	ops->status_dump = dpu_hw_post_scaler_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_scaler_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_scaler *hw_scaler;
	int ret;

	hw_scaler = kzalloc(sizeof(struct dpu_hw_post_scaler), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_scaler))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_scaler->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post scaler hw blk %d\n",
				base->id);
		kfree(hw_scaler);
		return ERR_PTR(ret);
	}
	hw_scaler->blk_cap = base;
	dpu_post_scaler_ops_init(&hw_scaler->ops);

	return &hw_scaler->hw;
}

void dpu_hw_post_scaler_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_scaler(hw));
}

void postpq_scaler_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !scaler)
		return;

	scaler->ops.set(&scaler->hw, hw_cfg);
	scaler->ops.flush(&scaler->hw);
}

void postpq_scaler_enable_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	u32 feature = BIT(DPU_CRTC_POSTPQ_SCALER_EN);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !scaler)
		return;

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

void postpq_scaler_create_property_o3(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_SCALER",
			DPU_CRTC_POSTPQ_SCALER, sizeof(struct dpu_2d_scaler_cfg_v1));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_SCALER_EN",
			DPU_CRTC_POSTPQ_SCALER_EN, 0, 1);
}

void postpq_scaler_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_scaler *scaler = to_dpu_hw_post_feature(HW_POST_SCALER, postpq);

	if (!scaler)
		return;

	scaler->ops.status_dump(&scaler->hw);
}
