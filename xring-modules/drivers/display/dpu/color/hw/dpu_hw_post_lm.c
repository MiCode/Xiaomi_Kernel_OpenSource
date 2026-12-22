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
#include "dpu_hw_post_lm.h"
#include "dpu_hw_lm_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_base_ops.h"
#include "dpu_crtc.h"

static inline void dpu_post_lm_ops_init(struct dpu_hw_post_lm_ops *ops)
{
	ops->enable = dpu_hw_lm_enable;
	ops->set = dpu_hw_lm_set;
	ops->flush = dpu_hw_lm_flush;
	ops->get = dpu_hw_lm_get;
	ops->status_dump = dpu_hw_lm_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_lm_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_lm *lm;
	int ret;

	lm = kzalloc(sizeof(struct dpu_hw_post_lm), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(lm))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&lm->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post hw blk %d\n",
				base->id);
		kfree(lm);
		return ERR_PTR(ret);
	}
	lm->blk_cap = base;
	dpu_post_lm_ops_init(&lm->ops);

	return &lm->hw;
}

void dpu_hw_post_lm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_lm(hw));
}

void postpq_lm_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);
	struct color_base_event *lm_event = to_dpu_post_pq_event(HW_POST_LM, postpq);

	if (!lm || !lm_event)
		return;

	lm->ops.enable(&lm->hw, hw_cfg->value);
	lm_event->enable = (hw_cfg->value != 0);
}

void postpq_lm_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm)
		return;

	lm->ops.set(&lm->hw, hw_cfg);
}

void postpq_lm_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm)
		return;

	lm->ops.flush(&lm->hw, false);
}

void postpq_lm_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm)
		return;

	lm->ops.status_dump(&lm->hw);
}

void postpq_lm_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_LM",
		DPU_CRTC_POSTPQ_LM, sizeof(struct dpu_lm_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_LM_EN",
			DPU_CRTC_POSTPQ_LM_EN, 0, 1);
}

int color_postpq_lm_event_enable(struct drm_crtc *crtc,
	bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *lm_event = to_dpu_post_pq_event(HW_POST_LM, postpq);

	if (!lm_event)
		return 0;

	lm_event->enable = false;

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

static void color_post_lm_get(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("post lm get");
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);
	struct dpu_lm_data *lm_data;
	struct dpu_drm_event_notify event;
	struct color_base_event *lm_event = to_dpu_post_pq_event(HW_POST_LM, postpq);

	if (!lm || !lm_event)
		return;

	lm_data = (struct dpu_lm_data *)lm_event->blob->data;
	memset(lm_data, 0, sizeof(struct dpu_lm_data));

	DPU_POWER_PROTECT_BEGIN();
	lm->ops.get(&lm->hw, lm_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_POST_LM_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&lm_event->blob->base.id));

	DPU_COLOR_DEBUG("sent lm blob id 0x%x\n",
			lm_event->blob->base.id);
}

int color_postpq_lm_event_cb(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *lm_event = to_dpu_post_pq_event(HW_POST_LM, postpq);

	if (!lm_event || !lm_event->enable)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_post_lm_get);

	return 0;
}
