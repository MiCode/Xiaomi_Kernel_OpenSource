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
#include "dpu_hw_post_lpus.h"
#include "dpu_hw_post_lpus_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_base_ops.h"
#include "dpu_crtc.h"

static inline void dpu_post_lpus_ops_init(struct dpu_hw_post_lpus_ops *ops)
{
	ops->enable = dpu_hw_post_lpus_enable;
	ops->set = dpu_hw_post_lpus_set;
	ops->flush = dpu_hw_post_lpus_flush;
	ops->get = dpu_hw_post_lpus_get;
	ops->status_dump = dpu_hw_post_lpus_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_lpus_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_lpus *lpus;
	int ret;

	lpus = kzalloc(sizeof(struct dpu_hw_post_lpus), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(lpus))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&lpus->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre lpus hw blk %d\n",
				base->id);
		kfree(lpus);
		return ERR_PTR(ret);
	}
	lpus->blk_cap = base;
	dpu_post_lpus_ops_init(&lpus->ops);

	return &lpus->hw;
}

void dpu_hw_post_lpus_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_lpus(hw));
}

void postpq_lpus_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lpus *lpus = to_dpu_hw_post_feature(HW_POST_LPUS, postpq);
	struct color_base_event *event = to_dpu_post_pq_event(HW_POST_LPUS, postpq);

	if (!lpus || !event)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_LPUS_EN);
		lpus->ops.enable(&lpus->hw, true);
		event->enable = true;
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_LPUS_EN);
		lpus->ops.enable(&lpus->hw, false);
		event->enable = false;
	}
}

void postpq_lpus_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lpus *lpus = to_dpu_hw_post_feature(HW_POST_LPUS, postpq);

	if (!lpus)
		return;

	lpus->ops.set(&lpus->hw, hw_cfg);
}

void postpq_lpus_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_lpus *lpus = to_dpu_hw_post_feature(HW_POST_LPUS, postpq);

	if (!lpus)
		return;

	lpus->ops.flush(&lpus->hw);
}

void postpq_lpus_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_lpus *lpus = to_dpu_hw_post_feature(HW_POST_LPUS, postpq);

	if (!lpus)
		return;

	lpus->ops.status_dump(&lpus->hw);
}

void postpq_lpus_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_LPUS",
		DPU_CRTC_POSTPQ_LPUS, sizeof(struct dpu_lpus_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_LPUS_EN",
			DPU_CRTC_POSTPQ_LPUS_EN, 0, 1);
}

static void color_post_lpus_get_base(struct drm_crtc *crtc, enum dpu_drm_event_type event_type)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_hw_post_lpus *lpus = to_dpu_hw_post_feature(HW_POST_LPUS, postpq);
	struct dpu_lpus_data *lpus_data;
	struct dpu_drm_event_notify event;
	struct color_base_event *lpus_event = to_dpu_post_pq_event(HW_POST_LPUS, postpq);

	if (!lpus || !lpus_event)
		return;

	lpus_data = (struct dpu_lpus_data *)lpus_event->blob->data;
	memset(lpus_data, 0, sizeof(struct dpu_lpus_data));

	DPU_POWER_PROTECT_BEGIN();
	lpus->ops.get(&lpus->hw, lpus_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = event_type;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&lpus_event->blob->base.id));

	DPU_COLOR_DEBUG("sent lpus blob id 0x%x\n",
			lpus_event->blob->base.id);
}

static void color_post_lpus_get(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("post0 lpus get");
	color_post_lpus_get_base(crtc, DRM_PRIVATE_EVENT_POST_LPUS);
}

static void color_post_lpus_get_v1(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("post1 lpus get");
	color_post_lpus_get_base(crtc, DRM_PRIVATE_EVENT_POST_LPUS_V1);
}

int color_postpq_lpus_event_cb(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("post0 lpus event callback!");
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *lpus_event = to_dpu_post_pq_event(HW_POST_LPUS, postpq);

	if (!lpus_event)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_post_lpus_get);

	return 0;
}

int color_postpq_lpus_event_cb_v1(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("post1 lpus event callback!");
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *lpus_event = to_dpu_post_pq_event(HW_POST_LPUS, postpq);

	if (!lpus_event)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_post_lpus_get_v1);

	return 0;
}

int color_postpq_lpus_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *lpus_event = to_dpu_post_pq_event(HW_POST_LPUS, postpq);

	if (!lpus_event)
		return 0;

	lpus_event->enable = false;

	DPU_COLOR_DEBUG("%s post lpus done event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}
