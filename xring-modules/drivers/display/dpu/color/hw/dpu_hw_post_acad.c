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
#include "dpu_hw_post_acad.h"
#include "dpu_hw_post_acad_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_post_acad_ops_init(struct dpu_hw_post_acad_ops *ops)
{
	ops->enable = dpu_hw_acad_enable;
	ops->set_acad = dpu_hw_acad_set;
	ops->flush = dpu_hw_acad_flush;
}

struct dpu_hw_blk *dpu_hw_post_acad_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_acad *hw_acad;
	int ret;

	hw_acad = kzalloc(sizeof(*hw_acad), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_acad))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_acad->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post acad hw blk %d\n",
				base->id);
		kfree(hw_acad);
		return ERR_PTR(ret);
	}
	hw_acad->blk_cap = base;
	dpu_post_acad_ops_init(&hw_acad->ops);

	return &hw_acad->hw;
}

void dpu_hw_post_acad_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_acad(hw));
}

void postpq_acad_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_acad *acad  = to_dpu_hw_post_feature(HW_POST_ACAD, postpq);

	if (!acad)
		return;

	acad->ops.set_acad(&acad->hw, hw_cfg);
}

void postpq_acad_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_acad *acad = to_dpu_hw_post_feature(HW_POST_ACAD, postpq);
	u32 feature = BIT(DPU_CRTC_POSTPQ_ACAD_EN);

	if (!acad)
		return;

	if (hw_cfg->value > 0) {
		if (!(postpq->enabled_features & feature))
			DPU_COLOR_INFO("enable acad");

		postpq->enabled_features |= feature;
	} else {
		if (postpq->enabled_features & feature)
			DPU_COLOR_INFO("disable acad");

		postpq->enabled_features &= ~feature;
		acad->ops.enable(&acad->hw, false);
	}
}

void postpq_acad_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_acad *acad  = to_dpu_hw_post_feature(HW_POST_ACAD, postpq);

	if (!acad)
		return;

	acad->ops.flush(&acad->hw);
}

void postpq_acad_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_ACAD",
			DPU_CRTC_POSTPQ_ACAD, sizeof(struct dpu_acad_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_ACAD_EN",
			DPU_CRTC_POSTPQ_ACAD_EN, 0, 1);
}
