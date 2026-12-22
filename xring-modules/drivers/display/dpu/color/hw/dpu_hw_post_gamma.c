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
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_gamma_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_post_gamma_ops_init(struct dpu_hw_post_gamma_ops *ops)
{
	ops->enable = dpu_hw_post_gamma_enable;
	ops->set_gamma = dpu_hw_post_gamma_set;
	ops->flush = dpu_hw_post_gamma_flush;
	ops->status_dump = dpu_hw_post_gamma_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_gamma_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_gamma *hw_gamma;
	int ret;

	hw_gamma = kzalloc(sizeof(*hw_gamma), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_gamma))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_gamma->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post gamma hw blk %d\n",
				base->id);
		kfree(hw_gamma);
		return ERR_PTR(ret);
	}
	hw_gamma->blk_cap = base;
	dpu_post_gamma_ops_init(&hw_gamma->ops);
	return &hw_gamma->hw;
}

void dpu_hw_post_gamma_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_gamma(hw));
}

void postpq_usr_gamma_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);

	if (!gamma)
		return;

	if (!postpq->usrgma_tag.switched)
		postpq->usrgma_tag.pong = !postpq->usrgma_tag.pong;

	gamma->ops.set_gamma(&gamma->hw, hw_cfg);
}

void postpq_usr_gamma_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);
	u32 feature = BIT(DPU_CRTC_POSTPQ_USR_GAMMA_EN);

	if (!gamma)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		gamma->ops.enable(&gamma->hw, true);
	} else {
		postpq->enabled_features &= ~feature;
		gamma->ops.enable(&gamma->hw, false);
	}
}

void postpq_usr_gamma_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);

	if (!gamma)
		return;

	gamma->ops.flush(&gamma->hw, false);
}

void postpq_usr_gamma_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);

	if (!gamma)
		return;

	gamma->ops.status_dump(&gamma->hw);
}

void postpq_dpp_gamma_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_USR_GAMMA",
			DPU_CRTC_POSTPQ_USR_GAMMA, sizeof(struct dpu_gamma_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_USR_GAMMA_EN",
			DPU_CRTC_POSTPQ_USR_GAMMA_EN, 0, 1);
}
