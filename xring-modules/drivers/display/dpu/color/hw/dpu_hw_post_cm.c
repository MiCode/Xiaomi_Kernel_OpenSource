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
#include "dpu_hw_post_cm.h"
#include "dpu_hw_post_cm_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_cm_ops_init(struct dpu_hw_post_cm_ops *ops)
{
	ops->enable = dpu_hw_post_cm_enable;
	ops->set = dpu_hw_post_cm_set;
	ops->flush = dpu_hw_post_cm_flush;
	ops->status_dump = dpu_hw_post_cm_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_cm_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_cm *cm;
	int ret;

	cm = kzalloc(sizeof(struct dpu_hw_post_cm), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(cm))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&cm->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init cm hw blk %d\n",
				base->id);
		kfree(cm);
		return ERR_PTR(ret);
	}
	cm->blk_cap = base;
	dpu_post_cm_ops_init(&cm->ops);

	return &cm->hw;
}

void dpu_hw_post_cm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_cm(hw));
}

void postpq_cm_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.enable(&cm->hw, hw_cfg->value);
}

void postpq_cm_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.set(&cm->hw, hw_cfg);
}

void postpq_cm_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.flush(&cm->hw);
}

void postpq_cm_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_cm *cm = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.status_dump(&cm->hw);
}

void postpq_cm_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_CM",
		DPU_CRTC_POSTPQ_CM, sizeof(struct dpu_cm_cfg));
color_crtc_create_range_property(crtc, postpq,
		"DPU_CRTC_POSTPQ_CM_EN",
		DPU_CRTC_POSTPQ_CM_EN, 0, 1);
}
