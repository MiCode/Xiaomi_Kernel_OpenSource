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
#include <linux/kernel.h>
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
	ops->get_flag = dpu_hw_post_3dlut_get_flag;
	ops->status_dump = dpu_hw_3dlut_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_3dlut_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_3dlut *hw_3dlut;
	int ret;

	hw_3dlut = kzalloc(sizeof(*hw_3dlut), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_3dlut))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_3dlut->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post 3dlut hw blk %d\n",
				base->id);
		kfree(hw_3dlut);
		return ERR_PTR(ret);
	}
	hw_3dlut->blk_cap = base;
	dpu_post_3dlut_ops_init(&hw_3dlut->ops);

	return &hw_3dlut->hw;
}

void dpu_hw_post_3dlut_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_3dlut(hw));
}

void postpq_3dlut_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);

	if (lut_3d)
		lut_3d->ops.set_3dlut(&lut_3d->hw, hw_cfg);
}

void postpq_3dlut_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);
	u32 feature = BIT(DPU_CRTC_POSTPQ_3DLUT_EN);

	if (lut_3d) {
		struct layer_config config = {INVALID_LAYER_TYPE};

		if (hw_cfg->value > 0) {
			postpq->enabled_features |= feature;
			lut_3d->ops.enable(&lut_3d->hw, true, &config);
		} else {
			postpq->enabled_features &= ~feature;
			lut_3d->ops.enable(&lut_3d->hw, false, &config);
		}
	}
}

void postpq_3dlut_flush_v1(struct color_postpq *postpq)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);
	bool val = 0;

	if (lut_3d) {
		struct layer_config config = {INVALID_LAYER_TYPE};

		if (postpq->lut3d_tag.use_cpu) {
			lut_3d->ops.flush(&lut_3d->hw, true, &config);
			postpq->lut3d_tag.use_cpu = false;
		} else {
			lut_3d->ops.flush(&lut_3d->hw, false, &config);
		}

		lut_3d->ops.get_flag(&lut_3d->hw, &val);
		/* Register flips after reg reload, invert to get post-flush state */
		postpq->lut3d_tag.pong = !val;
		DPU_COLOR_DEBUG("3dlut flush after, ping pong flag:%d\n", postpq->lut3d_tag.pong);
	}
}

void postpq_3dlut_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);

	if (lut_3d) {
		struct layer_config config = {INVALID_LAYER_TYPE};

		lut_3d->ops.flush(&lut_3d->hw, false, &config);
		if (!postpq->lut3d_tag.switched)
			postpq->lut3d_tag.pong = !postpq->lut3d_tag.pong;
		DPU_COLOR_DEBUG("3dlut flush after, ping pong flag:%d\n", postpq->lut3d_tag.pong);
	}
}

void postpq_3dlut_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);

	if (lut_3d)
		lut_3d->ops.status_dump(&lut_3d->hw);
}

void postpq_dpp_3dlut_create_property_o3(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_3DLUT",
		DPU_CRTC_POSTPQ_3DLUT, sizeof(struct dpu_lut_3d_cfg_v1));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_3DLUT_EN",
			DPU_CRTC_POSTPQ_3DLUT_EN, 0, 1);
}

void postpq_3dlut_get_pingpong(struct color_postpq *postpq)
{
	struct dpu_hw_post_3dlut *lut_3d  = to_dpu_hw_post_feature(HW_POST_3DLUT, postpq);
	bool val = 0;

	if (lut_3d) {
		lut_3d->ops.get_flag(&lut_3d->hw, &val);
		DPU_COLOR_DEBUG("3dlut get ping pong flag:%d, lut3d_tag.pong:%d\n",
				val, postpq->lut3d_tag.pong);
	}
}
