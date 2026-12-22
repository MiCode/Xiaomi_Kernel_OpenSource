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
#include "dpu_hw_post_spr.h"
#include "dpu_hw_spr_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_post_spr_ops_init(struct dpu_hw_post_spr_ops *ops)
{
	ops->enable = dpu_hw_spr_enable;
	ops->set = dpu_hw_spr_set;
	ops->flush = dpu_hw_spr_flush;
	ops->status_dump = dpu_hw_spr_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_spr_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_spr *spr;
	int ret;

	spr = kzalloc(sizeof(struct dpu_hw_post_spr), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(spr))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&spr->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre spr hw blk %d\n",
				base->id);
		kfree(spr);
		return ERR_PTR(ret);
	}
	spr->blk_cap = base;
	dpu_post_spr_ops_init(&spr->ops);

	return &spr->hw;
}

void dpu_hw_post_spr_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_spr(hw));
}

void postpq_spr_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_spr *spr = to_dpu_hw_post_feature(HW_POST_SPR, postpq);

	if (!spr)
		return;

	spr->ops.enable(&spr->hw, hw_cfg->value);
}

void postpq_spr_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_spr *spr = to_dpu_hw_post_feature(HW_POST_SPR, postpq);

	if (!spr)
		return;

	spr->ops.set(&spr->hw, hw_cfg);
}

void postpq_spr_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_spr *spr = to_dpu_hw_post_feature(HW_POST_SPR, postpq);

	if (!spr)
		return;

	spr->ops.flush(&spr->hw);
}

void postpq_spr_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_spr *spr = to_dpu_hw_post_feature(HW_POST_SPR, postpq);

	if (!spr)
		return;

	spr->ops.status_dump(&spr->hw);
}

void postpq_spr_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_SPR",
			DPU_CRTC_POSTPQ_SPR, sizeof(struct dpu_spr_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_SPR_EN",
			DPU_CRTC_POSTPQ_SPR_EN, 0, 1);
}
