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
#include "dpu_hw_post_demura.h"
#include "dpu_hw_demura_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_demura_ops_init(struct dpu_hw_post_demura_ops *ops)
{
	ops->enable = dpu_hw_demura_enable;
	ops->set = dpu_hw_demura_set;
	ops->flush = dpu_hw_demura_flush;
	ops->status_dump = dpu_hw_demura_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_demura_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_demura *demura;
	int ret;

	demura = kzalloc(sizeof(struct dpu_hw_post_demura), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(demura))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&demura->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre demura hw blk %d\n",
				base->id);
		kfree(demura);
		return ERR_PTR(ret);
	}
	demura->blk_cap = base;
	dpu_post_demura_ops_init(&demura->ops);

	return &demura->hw;
}

void dpu_hw_post_demura_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_demura(hw));
}

void postpq_demura_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_demura *demura = to_dpu_hw_post_feature(HW_POST_DEMURA, postpq);
	struct dpu_hw_post_demura_dcmp *demura_dcmp = to_dpu_hw_post_feature(HW_POST_DEMURA_DCMP, postpq);
	u32 feature = BIT(DPU_CRTC_POSTPQ_DEMURA_EN);

	if (!demura || !demura_dcmp)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		demura->ops.enable(&demura->hw, true);
		demura_dcmp->ops.enable(&demura_dcmp->hw, true);
	} else {
		postpq->enabled_features &= ~feature;
		demura->ops.enable(&demura->hw, false);
		demura_dcmp->ops.enable(&demura_dcmp->hw, false);
	}
}

void postpq_demura_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_demura *demura = to_dpu_hw_post_feature(HW_POST_DEMURA, postpq);
	struct dpu_hw_post_demura_dcmp *demura_dcmp = to_dpu_hw_post_feature(HW_POST_DEMURA_DCMP, postpq);

	if (!demura || !demura_dcmp)
		return;

	demura->ops.set(&demura->hw, hw_cfg);
	demura_dcmp->ops.set(&demura_dcmp->hw, hw_cfg);
}

void postpq_demura_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_demura *demura = to_dpu_hw_post_feature(HW_POST_DEMURA, postpq);
	struct dpu_hw_post_demura_dcmp *demura_dcmp = to_dpu_hw_post_feature(HW_POST_DEMURA_DCMP, postpq);

	if (!demura || !demura_dcmp)
		return;

	demura->ops.status_dump(&demura->hw);
	demura_dcmp->ops.status_dump(&demura_dcmp->hw);
}

void postpq_demura_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_DEMURA",
		DPU_CRTC_POSTPQ_DEMURA, sizeof(struct dpu_demb_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_DEMURA_EN",
			DPU_CRTC_POSTPQ_DEMURA_EN, 0, 1);
}
