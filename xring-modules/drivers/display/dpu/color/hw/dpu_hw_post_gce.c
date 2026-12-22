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
#include "dpu_hw_post_gce.h"
#include "dpu_hw_gce_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"
#include "dpu_crtc.h"

static inline void dpu_post_gce_ops_init(struct dpu_hw_post_gce_ops *ops)
{
	ops->enable = dpu_hw_gce_enable;
	ops->set = dpu_hw_gce_set;
	ops->flush = dpu_hw_gce_flush;
	ops->get = dpu_hw_gce_get;
	ops->status_dump = dpu_hw_gce_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_gce_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_gce *gce;
	int ret;

	gce = kzalloc(sizeof(struct dpu_hw_post_gce), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(gce))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&gce->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre gce hw blk %d\n",
				base->id);
		kfree(gce);
		return ERR_PTR(ret);
	}
	gce->blk_cap = base;
	dpu_post_gce_ops_init(&gce->ops);

	return &gce->hw;
}

void dpu_hw_post_gce_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_gce(hw));
}

void postpq_gce_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);
	struct color_base_event *gce_event = to_dpu_post_pq_event(HW_POST_GCE, postpq);

	if (!gce || !gce_event)
		return;

	gce->ops.enable(&gce->hw, hw_cfg->value);
	gce_event->enable = (hw_cfg->value != 0);
}

void postpq_gce_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce)
		return;

	gce->ops.set(&gce->hw, hw_cfg);
}

void postpq_gce_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce)
		return;

	gce->ops.flush(&gce->hw, false);
}

void postpq_gce_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce)
		return;

	gce->ops.status_dump(&gce->hw);
}

void postpq_gce_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_GCE",
		DPU_CRTC_POSTPQ_GCE, sizeof(struct dpu_gce_cfg));
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_GCE_EN",
			DPU_CRTC_POSTPQ_GCE_EN, 0, 1);
}


int color_postpq_gce_event_enable(struct drm_crtc *crtc,
	bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *gce_event = to_dpu_post_pq_event(HW_POST_GCE, postpq);

	if (!gce_event)
		return 0;

	gce_event->enable = false;

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

static void color_post_gce_get_base(struct drm_crtc *crtc, enum dpu_drm_event_type event_type)
{
	DPU_COLOR_DEBUG("post gce get");
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);
	struct dpu_gce_data *gce_data;
	struct dpu_drm_event_notify event;
	struct color_base_event *gce_event = to_dpu_post_pq_event(HW_POST_GCE, postpq);

	if (!gce || !gce_event)
		return;

	gce_data = (struct dpu_gce_data *)gce_event->blob->data;
	memset(gce_data, 0, sizeof(struct dpu_gce_data));

	DPU_POWER_PROTECT_BEGIN();
	gce->ops.get(&gce->hw, gce_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = event_type;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&gce_event->blob->base.id));

	DPU_COLOR_DEBUG("sent gce blob id 0x%x\n",
			gce_event->blob->base.id);
}

static void color_post_gce_get(struct drm_crtc *crtc)
{
	color_post_gce_get_base(crtc, DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM);
}

static void color_post_gce_get_v1(struct drm_crtc *crtc)
{
	color_post_gce_get_base(crtc, DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1);
}

int color_postpq_gce_event_cb(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *gce_event = to_dpu_post_pq_event(HW_POST_GCE, postpq);

	if (!gce_event || !gce_event->enable)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_post_gce_get);

	return 0;
}

int color_postpq_gce_event_cb_v1(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *gce_event = to_dpu_post_pq_event(HW_POST_GCE, postpq);

	if (!gce_event || !gce_event->enable)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_post_gce_get_v1);

	return 0;
}
