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
#include "dpu_hw_post_de.h"
#include "dpu_hw_post_de_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_de_ops_init(struct dpu_hw_post_de_ops *ops)
{
	ops->enable = dpu_hw_post_de_enable;
	ops->set = dpu_hw_post_de_set;
	ops->flush = dpu_hw_post_de_flush;
	ops->status_dump = dpu_hw_post_de_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_de_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_de *de;
	int ret;

	de = kzalloc(sizeof(struct dpu_hw_post_de), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(de))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&de->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre de hw blk %d\n",
				base->id);
		kfree(de);
		return ERR_PTR(ret);
	}
	de->blk_cap = base;
	dpu_post_de_ops_init(&de->ops);

	return &de->hw;
}

void dpu_hw_post_de_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_de(hw));
}

void postpq_de_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_DE_EN);
		de->ops.enable(&de->hw, true);
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_DE_EN);
		de->ops.enable(&de->hw, false);
	}
}

void postpq_de_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	de->ops.set(&de->hw, hw_cfg);
}

void postpq_de_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	de->ops.flush(&de->hw);
}

void postpq_de_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	de->ops.status_dump(&de->hw);
}

void postpq_de_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_DE",
			DPU_CRTC_POSTPQ_DE, sizeof(struct dpu_de_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_DE_EN",
			DPU_CRTC_POSTPQ_DE_EN, 0, 1);
}
