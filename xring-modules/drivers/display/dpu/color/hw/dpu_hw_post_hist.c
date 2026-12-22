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

#include "dpu_hw_post_hist.h"
#include "dpu_hw_post_hist_ops.h"
#include "dpu_post_color.h"
#include "dpu_crtc.h"
#include "dpu_hw_base_ops.h"
#include "dpu_crtc.h"
static void dpu_post_hist_ops_init(struct dpu_hw_post_hist_ops *ops)
{
	ops->enable = dpu_hw_post_hist_enable;
	ops->set_hist = dpu_hw_post_hist_set;
	ops->flush = dpu_hw_post_hist_flush;
	ops->get_hist = dpu_hw_post_hist_get;
	ops->enable_update = dpu_hw_post_hist_enable_update;
	ops->status_dump = dpu_hw_post_hist_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_hist_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_hist *hw_hist;
	int ret;

	hw_hist = kzalloc(sizeof(*hw_hist), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_hist))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_hist->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post hist hw blk %d\n",
				base->id);
		kfree(hw_hist);
		return ERR_PTR(ret);
	}
	hw_hist->blk_cap = base;
	dpu_post_hist_ops_init(&hw_hist->ops);

	return &hw_hist->hw;
}

void dpu_hw_post_hist_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_hist(hw));
}

void postpq_hist_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_hist *hist = to_dpu_hw_post_feature(HW_POST_HIST, postpq);

	if (!hist)
		return;

	hist->ops.set_hist(&hist->hw, hw_cfg);
}

void postpq_hist_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_hist *hist = to_dpu_hw_post_feature(HW_POST_HIST, postpq);
	u32 feature = BIT(DPU_CRTC_POSTPQ_HIST_READ_MODE);
	u32 read_mode;
	struct color_hist_event *hist_event = to_dpu_post_pq_event(HW_POST_HIST, postpq);

	if (!hist || !hist_event)
		return;

	read_mode = hw_cfg->value;

	if (hist_event->hist_read_mode != read_mode ||
			need_restore_after_idle(crtc, IDLE_RESTART_ALL_PARTIONS))
		hist->ops.enable_update(&hist->hw);

	hist_event->hist_read_mode = read_mode;

	if (read_mode == HIST_READ_DISABLE) {
		postpq->enabled_features &= ~feature;
		hist->ops.enable(&hist->hw, false);
		hist_event->enable = false;
	} else {
		postpq->enabled_features |= feature;
		hist->ops.enable(&hist->hw, true);
		hist_event->enable = true;
		if (hist_event->hist_read_mode == HIST_READ_ONCE)
			atomic_inc(&hist_event->read_cnt);
	}
}

void postpq_hist_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_hist *hist = to_dpu_hw_post_feature(HW_POST_HIST, postpq);

	if (!hist)
		return;

	hist->ops.flush(&hist->hw);
}

void postpq_hist_status_dump(struct color_postpq *postpq)
{
	struct dpu_hw_post_hist *hist = to_dpu_hw_post_feature(HW_POST_HIST, postpq);

	if (!hist)
		return;

	hist->ops.status_dump(&hist->hw);
}

void postpq_hist_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_HIST",
			DPU_CRTC_POSTPQ_HIST, sizeof(struct dpu_hist_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_HIST_READ_MODE",
			DPU_CRTC_POSTPQ_HIST_READ_MODE, 0, HIST_READ_MODE_MAX);
}

static void dpu_crtc_color_hist_get(struct drm_crtc *crtc)
{
	DPU_DEBUG("color_postpq_hist_event_cb");
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_hw_post_hist *hist = to_dpu_hw_post_feature(HW_POST_HIST, postpq);
	struct dpu_hist_data *hist_data;
	struct dpu_drm_event_notify event;
	struct color_hist_event *hist_event = to_dpu_post_pq_event(HW_POST_HIST, postpq);

	if (!hist || !hist_event)
		return;

	hist_data = (struct dpu_hist_data *)hist_event->hist_blob->data;
	memset(hist_data->data, 0, sizeof(hist_data->data));

	DPU_POWER_PROTECT_BEGIN();
	hist->ops.get_hist(&hist->hw, 0, HIST_DATA_SIZE, hist_data);
	DPU_POWER_PROTECT_END();

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_POST_HISTOGRAM;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&hist_event->hist_blob->base.id));

	DPU_COLOR_DEBUG("sent hist blob id 0x%x\n",
			hist_event->hist_blob->base.id);
}

int color_postpq_hist_event_cb(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_hist_event *hist_event = to_dpu_post_pq_event(HW_POST_HIST, postpq);

	if (!hist_event || !hist_event->enable)
		return 0;

	if (hist_event->hist_read_mode == HIST_READ_ONCE) {
		if (atomic_read(&hist_event->read_cnt) <= 0)
			return 0;

		atomic_dec(&hist_event->read_cnt);
	}

	dpu_crtc_intr_event_queue(crtc, dpu_crtc_color_hist_get);

	return 0;
}

int color_postpq_hist_event_enable(struct drm_crtc *crtc,
		bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_hist_event *hist_event = to_dpu_post_pq_event(HW_POST_HIST, postpq);

	if (!hist_event)
		return 0;
	atomic_set(&hist_event->read_cnt, 0);
	hist_event->hist_read_mode = HIST_READ_DISABLE;
	hist_event->enable = false;

	DPU_COLOR_DEBUG("%s hist event\n", enable ? "enable" : "disable");
	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}
