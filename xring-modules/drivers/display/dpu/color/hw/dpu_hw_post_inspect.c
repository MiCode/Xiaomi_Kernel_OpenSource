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
#include "dpu_hw_post_inspect.h"

#include <linux/slab.h>
#include <linux/kernel.h>
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"
#include "dpu_crtc.h"

void postpq_inspect_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_INSPECT",
		DPU_CRTC_POSTPQ_INSPECT, sizeof(struct post_pipe_inspect_cfg));
	color_crtc_create_range_property(crtc, postpq, "DPU_CRTC_POSTPQ_INSPECT_EN",
		DPU_CRTC_POSTPQ_INSPECT_EN, 0, 1);
}

void postpq_inspect_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_outctrl_pre_cmps *outctrl;
	struct dpu_crtc *dpu_crtc;
	bool enable = false;
	struct color_base_event *insp_event = to_dpu_post_pq_event(HW_POST_INSPECT, postpq);

	dpu_crtc = to_dpu_crtc(crtc);
	outctrl = dpu_crtc->hw_outctrl_pre_cmps;
	if (!outctrl || !insp_event)
		return;
	enable = hw_cfg->value;
	if (enable) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_INSPECT_EN);
		outctrl->ops.inspect_enable(&outctrl->hw, true);
		insp_event->enable  = true;
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_INSPECT_EN);
		outctrl->ops.inspect_enable(&outctrl->hw, false);
		insp_event->enable = false;
	}
}

void postpq_inspect_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_outctrl_pre_cmps *outctrl;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	outctrl = dpu_crtc->hw_outctrl_pre_cmps;
	if (!outctrl)
		return;
	outctrl->ops.inspect_set(&outctrl->hw, hw_cfg);
}

void postpq_inspect_status_dump(struct drm_crtc *crtc)
{
	struct dpu_hw_outctrl_pre_cmps *outctrl;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	outctrl = dpu_crtc->hw_outctrl_pre_cmps;

	if (!outctrl)
		return;

	outctrl->ops.inspect_status_dump(&outctrl->hw);
}

static void dpu_crtc_color_inspect_get(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_hw_outctrl_pre_cmps *outctrl;
	struct dpu_crtc *dpu_crtc;
	struct dpu_inspect_data *insp_data;
	struct dpu_drm_event_notify event;
	struct color_base_event *insp_event = to_dpu_post_pq_event(HW_POST_INSPECT, postpq);

	dpu_crtc = to_dpu_crtc(crtc);
	outctrl = dpu_crtc->hw_outctrl_pre_cmps;
	if (!outctrl || !insp_event)
		return;

	insp_data = (struct dpu_inspect_data *)insp_event->blob->data;
	memset(insp_data->data, 0, sizeof(insp_data->data));
	DPU_POWER_PROTECT_BEGIN();
	outctrl->ops.inspect_get(&outctrl->hw, insp_data);
	DPU_POWER_PROTECT_END();
	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_POST_INSPECT;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;

	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&insp_event->blob->base.id));
	DPU_COLOR_INFO("sent blob id 0x%x\n",
			insp_event->blob->base.id);
}

int color_postpq_inspect_event_cb(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *insp_event = to_dpu_post_pq_event(HW_POST_INSPECT, postpq);

	if (!insp_event || !insp_event->enable)
		return 0;

	dpu_crtc_intr_event_queue(crtc, dpu_crtc_color_inspect_get);
	return 0;
}

int color_postpq_inspect_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *insp_event = to_dpu_post_pq_event(HW_POST_INSPECT, postpq);

	if (!insp_event)
		return 0;

	insp_event->enable = false;
	DPU_COLOR_DEBUG("%s event\n", enable ? "enable" : "disable");
	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}
