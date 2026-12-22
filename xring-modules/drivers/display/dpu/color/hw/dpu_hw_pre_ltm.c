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
#include "dpu_hw_pre_ltm.h"
#include "dpu_hw_pre_ltm_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_color.h"

static inline void dpu_pre_ltm_ops_init(struct dpu_hw_pre_ltm_ops *ops)
{
	ops->enable = dpu_hw_pre_ltm_enable;
	ops->set = dpu_hw_pre_ltm_set;
	ops->flush = dpu_hw_pre_ltm_flush;
	ops->get_hist = dpu_hw_pre_ltm_get_hist;
	ops->status_dump = dpu_hw_pre_ltm_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_ltm_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_ltm *tm;
	int ret;

	tm = kzalloc(sizeof(struct dpu_hw_pre_ltm), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(tm))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&tm->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init preltm hw blk %d\n",
				base->id);
		kfree(tm);
		return ERR_PTR(ret);
	}
	tm->blk_cap = base;
	dpu_pre_ltm_ops_init(&tm->ops);

	return &tm->hw;
}

void dpu_hw_pre_ltm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_ltm(hw));
}

void dpu_pre_ltm_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_LTM_EN",
		PLANE_COLOR_LTM_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_LTM", PLANE_COLOR_LTM);
}

void dpu_pre_ltm_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *blob;
	bool preltm_enable;
	struct dpu_color *dpu_color;

	if (!color->hw_ltm)
		return;

	preltm_enable = color_state->prop_value[PLANE_COLOR_LTM_EN].value;
	dpu_color = color->color_private;

	color->hw_ltm->ops.enable(&color->hw_ltm->hw, preltm_enable);

	if (preltm_enable) {
		blob = color_state->prop_value[PLANE_COLOR_LTM].blob;
		if (!blob)
			return;

		hw_cfg->data = blob->data;
		hw_cfg->len = blob->length;

		dpu_color->pre_color.preltm_event.enable = true;
		dpu_color->pre_color.hw_ltm = color->hw_ltm;
		color->hw_ltm->ops.set(&color->hw_ltm->hw, hw_cfg);
	}
	color->hw_ltm->ops.flush(&color->hw_ltm->hw);
}

void dpu_pre_ltm_status_dump(struct plane_color *color)
{
	if (!color->hw_ltm)
		return;

	color->hw_ltm->ops.status_dump(&color->hw_ltm->hw);
}

static void dpu_pre_color_preltm_hist_get(struct drm_crtc *crtc,
		struct dpu_pre_color *pre_color)
{
	struct dpu_hw_pre_ltm *pre_ltm;
	struct ltm_hist_data *hist_data;
	struct dpu_drm_event_notify event;

	if (!pre_color)
		return;

	pre_ltm = pre_color->hw_ltm;
	hist_data = (struct ltm_hist_data *)pre_color->preltm_event.preltm_blob->data;
	memset(hist_data->local_hist, 0, sizeof(hist_data->local_hist));

	DPU_COLOR_DEBUG("PRELTM ops get hist start");
	DPU_POWER_P2_PROTECT_BEGIN();

	if (pre_ltm)
		pre_ltm->ops.get_hist(&pre_ltm->hw, hist_data);
	else
		DPU_ERROR("PRELTM NULL");

	DPU_POWER_P2_PROTECT_END();
	DPU_COLOR_DEBUG("PRELTM ops get hist done");

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_PRE_LTM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event,
			(u8 *)(&pre_color->preltm_event.preltm_blob->base.id));

	DPU_COLOR_DEBUG("sent preltm hist blob id 0x%x\n",
			pre_color->preltm_event.preltm_blob->base.id);
}

static void color_pre_ltm_hist_get(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("PRELTM HIST GET");
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_pre_color_preltm_hist_get(crtc, &dpu_kms->color->pre_color);
}

int color_pre_ltm_done_event_cb(struct drm_crtc *crtc)
{
	DPU_COLOR_DEBUG("PRELTM EVENT CB!");
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	if (!color->preltm_event.enable)
		return 0;

	dpu_crtc_intr_event_queue(crtc, color_pre_ltm_hist_get);
	return 0;
}

int color_pre_ltm_done_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	color->preltm_event.enable = false;

	DPU_COLOR_DEBUG("%s pre ltm done event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}
