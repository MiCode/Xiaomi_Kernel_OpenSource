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
#include "dpu_hw_post_deburnin.h"
#include "dpu_hw_demura_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"
#include "dpu_crtc.h"

static inline void dpu_post_deburnin_ops_init(struct dpu_hw_post_deburnin_ops *ops)
{
	ops->enable = dpu_hw_demura_enable;
	ops->set = dpu_hw_demura_set;
	ops->flush = dpu_hw_demura_flush;
	ops->status_dump = dpu_hw_demura_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_deburnin_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_deburnin *deburnin;
	int ret;

	deburnin = kzalloc(sizeof(struct dpu_hw_post_deburnin), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(deburnin))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&deburnin->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre deburnin hw blk %d\n",
				base->id);
		kfree(deburnin);
		return ERR_PTR(ret);
	}
	deburnin->blk_cap = base;
	dpu_post_deburnin_ops_init(&deburnin->ops);

	return &deburnin->hw;
}

void dpu_hw_post_deburnin_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_deburnin(hw));
}

void postpq_deburn_in_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_post_deburnin *deburnin = to_dpu_hw_post_feature(HW_POST_DEBURNIN, postpq);
	struct dpu_hw_post_deburnin_dcmp *deburnin_dcmp = to_dpu_hw_post_feature(HW_POST_DEBURNIN_DCMP, postpq);
	struct color_base_event *postpipe_irq_event = to_dpu_post_pq_event(HW_POST_PQ_TOP, postpq);

	hw_post_pipe_top = to_dpu_crtc(crtc)->hw_post_pipe_top;
	u32 feature = BIT(DPU_CRTC_POSTPQ_DEBURNIN_EN);

	if (!deburnin || !deburnin_dcmp)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		deburnin->ops.enable(&deburnin->hw, true);
		deburnin_dcmp->ops.enable(&deburnin_dcmp->hw, true);
	} else {
		postpq->enabled_features &= ~feature;
		deburnin->ops.enable(&deburnin->hw, false);
		deburnin_dcmp->ops.enable(&deburnin_dcmp->hw, false);
	}

	if (hw_post_pipe_top)
		hw_post_pipe_top->ops.set_second_level_dbg_irq(&hw_post_pipe_top->hw, (hw_cfg->value > 0));

	if (postpipe_irq_event)
		postpipe_irq_event->enable = (hw_cfg->value > 0);
}

void postpq_deburn_in_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_deburnin *deburnin = to_dpu_hw_post_feature(HW_POST_DEBURNIN, postpq);
	struct dpu_hw_post_deburnin_dcmp *deburnin_dcmp = to_dpu_hw_post_feature(HW_POST_DEBURNIN_DCMP, postpq);

	if (!deburnin || !deburnin_dcmp)
		return;

	deburnin->ops.set(&deburnin->hw, hw_cfg);
	deburnin_dcmp->ops.set(&deburnin_dcmp->hw, hw_cfg);
}

void postpq_deburn_in_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_deburnin *deburnin = to_dpu_hw_post_feature(HW_POST_DEBURNIN, postpq);
	struct dpu_hw_post_deburnin_dcmp *deburnin_dcmp = to_dpu_hw_post_feature(HW_POST_DEBURNIN_DCMP, postpq);

	if (!deburnin || !deburnin_dcmp)
		return;

	deburnin->ops.status_dump(&deburnin->hw);
	deburnin_dcmp->ops.status_dump(&deburnin_dcmp->hw);
}

void postpq_deburnin_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_DEBURNIN",
		DPU_CRTC_POSTPQ_DEBURNIN, sizeof(struct dpu_demb_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_DEBURNIN_EN",
			DPU_CRTC_POSTPQ_DEBURNIN_EN, 0, 1);
}
