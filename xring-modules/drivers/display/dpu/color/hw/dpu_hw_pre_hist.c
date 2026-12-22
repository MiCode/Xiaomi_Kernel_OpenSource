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

#include "dpu_hw_pre_hist.h"
#include "dpu_hw_pre_hist_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"

static void dpu_pre_hist_ops_init(struct dpu_hw_pre_hist_ops *ops)
{
	ops->enable = dpu_hw_pre_hist_enable;
	ops->set_hist = dpu_hw_pre_hist_set;
	ops->flush = dpu_hw_pre_hist_flush;
	ops->get_hist = dpu_hw_pre_hist_get;
	ops->enable_update = dpu_hw_pre_hist_enable_update;
	ops->status_dump = dpu_hw_pre_hist_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_hist_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_hist *hw_hist;
	int ret;

	hw_hist = kzalloc(sizeof(*hw_hist), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_hist))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_hist->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre hist hw blk %d\n",
				base->id);
		kfree(hw_hist);
		return ERR_PTR(ret);
	}
	hw_hist->blk_cap = base;
	dpu_pre_hist_ops_init(&hw_hist->ops);

	return &hw_hist->hw;
}

void dpu_hw_pre_hist_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_hist(hw));
}

void dpu_pre_hist_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_HIST_READ_MODE",
		PLANE_COLOR_HIST_READ_MODE, 0, HIST_READ_MODE_MAX);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_HIST", PLANE_COLOR_HIST);
}

void dpu_pre_hist_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *hist_blob;
	struct dpu_plane_state *pstate;
	struct dpu_color *colorp;
	u32 read_mode;
	struct color_hist_event *hist_event;

	if (!color->hw_hist)
		return;

	colorp = color->color_private;
	if (!colorp)
		return;

	pstate = container_of(color_state, struct dpu_plane_state, color_state);
	read_mode = color_state->prop_value[PLANE_COLOR_HIST_READ_MODE].value;

	if (color->hw_hist->blk_cap->id == 1) {
		hist_event = &colorp->pre_color.v0_hist_event;
		if (colorp && !colorp->pre_color.v0_hw_hist)
			colorp->pre_color.v0_hw_hist = color->hw_hist;
	} else {
		hist_event = &colorp->pre_color.v2_hist_event;
		if (colorp && !colorp->pre_color.v2_hw_hist)
			colorp->pre_color.v2_hw_hist = color->hw_hist;
	}

	if (read_mode != hist_event->hist_read_mode ||
			need_restore_after_idle(pstate->base.crtc, IDLE_RESTART_ALL_PARTIONS))
		color->hw_hist->ops.enable_update(&color->hw_hist->hw);

	hist_event->hist_read_mode = read_mode;
	if (read_mode == HIST_READ_DISABLE) {
		color->hw_hist->ops.enable(&color->hw_hist->hw, false);
		hist_event->enable = false;
	} else {
		DPU_DEBUG("PREHIST READ ENABLED");
		hist_blob = color_state->prop_value[PLANE_COLOR_HIST].blob;
		if (!hist_blob)
			return;

		hw_cfg->data = hist_blob->data;
		hw_cfg->len = hist_blob->length;
		color->hw_hist->ops.set_hist(&color->hw_hist->hw, hw_cfg);
		color->hw_hist->ops.enable(&color->hw_hist->hw, true);

		hist_event->enable = true;
		if (read_mode == HIST_READ_ONCE)
			atomic_inc(&hist_event->read_cnt);
	}
}

void dpu_pre_hist_commit_v1(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg, struct dpu_plane_state *dpu_plane_state)
{
	struct drm_property_blob *hist_blob;
	struct dpu_plane_state *pstate;
	struct dpu_color *colorp;
	u32 read_mode;
	struct color_hist_event *hist_event;

	if (!color->hw_hist)
		return;

	colorp = color->color_private;
	if (!colorp)
		return;

	pstate = container_of(color_state, struct dpu_plane_state, color_state);
	read_mode = color_state->prop_value[PLANE_COLOR_HIST_READ_MODE].value;

	u32 rch_id = dpu_plane_state->rch_id;

	if (rch_id == 1) { // V0
		hist_event = &colorp->pre_color.v0_hist_event;
		if (colorp && !colorp->pre_color.v0_hw_hist)
			colorp->pre_color.v0_hw_hist = color->hw_hist;
	} else if (rch_id == 3) { // V1
		hist_event = &colorp->pre_color.v1_hist_event;
		if (colorp && !colorp->pre_color.v1_hw_hist)
			colorp->pre_color.v1_hw_hist = color->hw_hist;
	} else if (rch_id == 7) { // V2
		hist_event = &colorp->pre_color.v2_hist_event;
		if (colorp && !colorp->pre_color.v2_hw_hist)
			colorp->pre_color.v2_hw_hist = color->hw_hist;
	} else { // V3
		hist_event = &colorp->pre_color.v3_hist_event;
		if (colorp && !colorp->pre_color.v3_hw_hist)
			colorp->pre_color.v3_hw_hist = color->hw_hist;
	}

	if (read_mode != hist_event->hist_read_mode ||
			need_restore_after_idle(pstate->base.crtc, IDLE_RESTART_ALL_PARTIONS))
		color->hw_hist->ops.enable_update(&color->hw_hist->hw);

	hist_event->hist_read_mode = read_mode;
	if (read_mode == HIST_READ_DISABLE) {
		color->hw_hist->ops.enable(&color->hw_hist->hw, false);
		hist_event->enable = false;
	} else {
		DPU_DEBUG("PREHIST READ ENABLED");
		hist_blob = color_state->prop_value[PLANE_COLOR_HIST].blob;
		if (!hist_blob)
			return;

		hw_cfg->data = hist_blob->data;
		hw_cfg->len = hist_blob->length;
		color->hw_hist->ops.set_hist(&color->hw_hist->hw, hw_cfg);
		color->hw_hist->ops.enable(&color->hw_hist->hw, true);

		hist_event->enable = true;
		if (read_mode == HIST_READ_ONCE)
			atomic_inc(&hist_event->read_cnt);
	}
}

void dpu_pre_hist_status_dump(struct plane_color *color)
{
	if (!color->hw_hist)
		return;

	color->hw_hist->ops.status_dump(&color->hw_hist->hw);
}

static void dpu_color_v0_hist_get(struct drm_crtc *crtc,
		struct dpu_pre_color *pre_color)
{
	struct dpu_hw_pre_hist *hist;
	struct dpu_hist_data *hist_data;
	struct dpu_drm_event_notify event;

	if (!pre_color)
		return;

	hist = pre_color->v0_hw_hist;
	hist_data = (struct dpu_hist_data *)pre_color->v0_hist_event.hist_blob->data;
	memset(hist_data->data, 0, sizeof(hist_data->data));

	DPU_POWER_PROTECT_BEGIN();
	hist->ops.get_hist(&hist->hw, 0, HIST_DATA_SIZE, hist_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_VCHN0_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event,
			(u8 *)(&pre_color->v0_hist_event.hist_blob->base.id));

	DPU_COLOR_DEBUG("sent v0 hist blob id 0x%x\n",
			pre_color->v0_hist_event.hist_blob->base.id);
}

static void dpu_color_v1_hist_get(struct drm_crtc *crtc,
		struct dpu_pre_color *pre_color)
{
	struct dpu_hw_pre_hist *hist;
	struct dpu_hist_data *hist_data;
	struct dpu_drm_event_notify event;

	if (!pre_color)
		return;

	hist = pre_color->v1_hw_hist;
	hist_data = (struct dpu_hist_data *)pre_color->v1_hist_event.hist_blob->data;
	memset(hist_data->data, 0, sizeof(hist_data->data));

	DPU_POWER_PROTECT_BEGIN();
	hist->ops.get_hist(&hist->hw, 0, HIST_DATA_SIZE, hist_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_VCHN1_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event,
			(u8 *)(&pre_color->v1_hist_event.hist_blob->base.id));

	DPU_COLOR_DEBUG("sent v1 hist blob id 0x%x\n",
			pre_color->v1_hist_event.hist_blob->base.id);
}

static void dpu_color_v2_hist_get(struct drm_crtc *crtc,
		struct dpu_pre_color *pre_color)
{
	struct dpu_hw_pre_hist *hist;
	struct dpu_hist_data *hist_data;
	struct dpu_drm_event_notify event;

	if (!pre_color)
		return;

	hist = pre_color->v2_hw_hist;
	hist_data = (struct dpu_hist_data *)pre_color->v2_hist_event.hist_blob->data;
	memset(hist_data->data, 0, sizeof(hist_data->data));

	DPU_POWER_P2_PROTECT_BEGIN();
	hist->ops.get_hist(&hist->hw, 0, HIST_DATA_SIZE, hist_data);
	DPU_POWER_P2_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_VCHN2_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event,
			(u8 *)(&pre_color->v2_hist_event.hist_blob->base.id));

	DPU_COLOR_DEBUG("sent v2 hist blob id 0x%x\n",
			pre_color->v2_hist_event.hist_blob->base.id);
}

static void dpu_color_v3_hist_get(struct drm_crtc *crtc,
		struct dpu_pre_color *pre_color)
{
	struct dpu_hw_pre_hist *hist;
	struct dpu_hist_data *hist_data;
	struct dpu_drm_event_notify event;

	if (!pre_color)
		return;

	hist = pre_color->v3_hw_hist;
	hist_data = (struct dpu_hist_data *)pre_color->v3_hist_event.hist_blob->data;
	memset(hist_data->data, 0, sizeof(hist_data->data));

	DPU_POWER_P2_PROTECT_BEGIN();
	hist->ops.get_hist(&hist->hw, 0, HIST_DATA_SIZE, hist_data);
	DPU_POWER_P2_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_VCHN3_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event,
			(u8 *)(&pre_color->v3_hist_event.hist_blob->base.id));

	DPU_COLOR_DEBUG("sent v3 hist blob id 0x%x\n",
			pre_color->v3_hist_event.hist_blob->base.id);
}

static void color_v0_hist_get(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_color_v0_hist_get(crtc, &dpu_kms->color->pre_color);
}

static void color_v1_hist_get(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_color_v1_hist_get(crtc, &dpu_kms->color->pre_color);
}

static void color_v2_hist_get(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_color_v2_hist_get(crtc, &dpu_kms->color->pre_color);
}

static void color_v3_hist_get(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_color_v3_hist_get(crtc, &dpu_kms->color->pre_color);
}

int color_v0_hist_event_cb(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	if (!color->v0_hist_event.enable)
		return 0;

	if (color->v0_hist_event.hist_read_mode == HIST_READ_ONCE) {
		if (atomic_read(&color->v0_hist_event.read_cnt) <= 0)
			return 0;

		atomic_dec(&color->v0_hist_event.read_cnt);
	}

	dpu_crtc_intr_event_queue(crtc, color_v0_hist_get);
	return 0;
}

int color_v1_hist_event_cb(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	if (!color->v1_hist_event.enable)
		return 0;

	if (color->v1_hist_event.hist_read_mode == HIST_READ_ONCE) {
		if (atomic_read(&color->v1_hist_event.read_cnt) <= 0)
			return 0;

		atomic_dec(&color->v1_hist_event.read_cnt);
	}

	dpu_crtc_intr_event_queue(crtc, color_v1_hist_get);
	return 0;
}

int color_v2_hist_event_cb(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	if (!color->v2_hist_event.enable)
		return 0;

	if (color->v2_hist_event.hist_read_mode == HIST_READ_ONCE) {
		if (atomic_read(&color->v2_hist_event.read_cnt) <= 0)
			return 0;

		atomic_dec(&color->v2_hist_event.read_cnt);
	}

	dpu_crtc_intr_event_queue(crtc, color_v2_hist_get);
	return 0;
}

int color_v3_hist_event_cb(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	if (!color->v3_hist_event.enable)
		return 0;

	if (color->v3_hist_event.hist_read_mode == HIST_READ_ONCE) {
		if (atomic_read(&color->v3_hist_event.read_cnt) <= 0)
			return 0;

		atomic_dec(&color->v3_hist_event.read_cnt);
	}

	dpu_crtc_intr_event_queue(crtc, color_v3_hist_get);
	return 0;
}

int color_v0_hist_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	atomic_set(&color->v0_hist_event.read_cnt, 0);
	color->v0_hist_event.hist_read_mode = HIST_READ_DISABLE;
	color->v0_hist_event.enable = false;

	DPU_COLOR_DEBUG("%s pre v0 hist event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

int color_v1_hist_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	atomic_set(&color->v1_hist_event.read_cnt, 0);
	color->v1_hist_event.hist_read_mode = HIST_READ_DISABLE;
	color->v1_hist_event.enable = false;

	DPU_COLOR_DEBUG("%s pre v1 hist event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

int color_v2_hist_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	atomic_set(&color->v2_hist_event.read_cnt, 0);
	color->v2_hist_event.hist_read_mode = HIST_READ_DISABLE;
	color->v2_hist_event.enable = false;

	DPU_COLOR_DEBUG("%s pre v2 hist event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

int color_v3_hist_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_pre_color *color;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	color = &dpu_kms->color->pre_color;

	atomic_set(&color->v3_hist_event.read_cnt, 0);
	color->v3_hist_event.hist_read_mode = HIST_READ_DISABLE;
	color->v3_hist_event.enable = false;

	DPU_COLOR_DEBUG("%s pre v3 hist event\n", enable ? "enable" : "disable");

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}
