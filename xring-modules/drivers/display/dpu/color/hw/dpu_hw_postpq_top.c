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
#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpq_top_ops.h"
#include "dpu_color.h"
#include "dpu_hw_base_ops.h"
#include "dpu_crtc.h"

static void dpu_hw_postpq_top_ops_init(struct dpu_hw_postpq_top_ops *ops)
{
	ops->init = dpu_hw_postpq_top_pipe_init;
	ops->feature_enable = dpu_hw_postpq_top_enable;
	ops->set_scaler_output_size = dpu_hw_post_scaler_output_size_set;
	ops->set_dither = dpu_hw_post_dither_set;
	ops->set_r2y = dpu_hw_post_rgb2yuv_set;
	ops->set_y2r = dpu_hw_post_yuv2rgb_set;
	ops->set_csc_matrix = dpu_hw_csc_matrix_set;
	ops->get_dither_loc = dpu_hw_post_dither_proc_loc_get;
	ops->get_loc = dpu_hw_post_proc_loc_get;
	ops->flush = dpu_hw_postpq_top_flush;
}

struct dpu_hw_blk *dpu_hw_postpq_top_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_postpq_top *hw_pospq_top;
	int ret;

	hw_pospq_top = kzalloc(sizeof(*hw_pospq_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_pospq_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_pospq_top->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init post pq top hw blk %d\n",
				base->id);
		kfree(hw_pospq_top);
		return ERR_PTR(ret);
	}
	hw_pospq_top->blk_cap = base;
	dpu_hw_postpq_top_ops_init(&hw_pospq_top->ops);

	return &hw_pospq_top->hw;
}

void dpu_hw_postpq_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_postpq_top(hw));
}

void postpq_pq_top_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_CSC_MATRIX",
			DPU_CRTC_POSTPQ_CSC_MATRIX, sizeof(struct dpu_post_matrix_3x3_cfg));
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_DITHER",
			DPU_CRTC_POSTPQ_DITHER, sizeof(struct dpu_dither_cfg));
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_R2Y",
			DPU_CRTC_POSTPQ_R2Y, sizeof(struct dpu_csc_matrix_cfg));
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_Y2R",
			DPU_CRTC_POSTPQ_Y2R, sizeof(struct dpu_csc_matrix_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_DITHER_LITE_EN",
			DPU_CRTC_POSTPQ_DITHER_LITE_EN, 0, 1);
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_R2Y_EN",
			DPU_CRTC_POSTPQ_R2Y_EN, 0, 1);
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_Y2R_EN",
			DPU_CRTC_POSTPQ_Y2R_EN, 0, 1);
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_CSC_MATRIX_EN",
			DPU_CRTC_POSTPQ_CSC_MATRIX_EN, 0, 1);
	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_DITHER_EN",
			DPU_CRTC_POSTPQ_DITHER_EN, 0, 1);

}

void postpq_r2y_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_ERROR("Invalid parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	hw_post_pipe_top->ops.r2y_set(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_r2y_enable_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;
	u32 feature = BIT(DPU_CRTC_POSTPQ_R2Y_EN);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_ERROR("Invalid parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;

	hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_dither_lite_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(DPU_CRTC_POSTPQ_DITHER_LITE_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_y2r_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_ERROR("Invalid parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	hw_post_pipe_top->ops.y2r_set(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_y2r_enable_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;
	u32 feature = BIT(DPU_CRTC_POSTPQ_Y2R_EN);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_cfg) {
		DPU_DEBUG("null parameter, %pK, %pK\n",
				hw_post_pipe_top, hw_cfg);
		return;
	}

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;

	hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, hw_cfg);
}

void postpq_csc_matrix_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top)
		return;

	postpq_top->ops.set_csc_matrix(&postpq_top->hw, hw_cfg);
}

void postpq_csc_matrix_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(DPU_CRTC_POSTPQ_CSC_MATRIX_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_dither_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;

	if (!hw_post_pipe_top)
		return;
	hw_post_pipe_top->ops.dither_set(&hw_post_pipe_top->hw, hw_cfg->data);
}

void postpq_dither_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(DPU_CRTC_POSTPQ_DITHER_EN);

	if (hw_cfg->value > 0)
		postpq->enabled_features |= feature;
	else
		postpq->enabled_features &= ~feature;
}

void postpq_top_flush(struct color_postpq *postpq)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top)
		return;

	postpq_top->ops.flush(&postpq_top->hw);
}

void postpq_top_init(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);

	if (!postpq_top) {
		DPU_COLOR_DEBUG("postpq_top is null\n");
		return;
	}

	postpq_top->ops.init(&postpq_top->hw, cfg);
}

int postpipe_irq_event_enable(struct drm_crtc *crtc,
	bool enable, void *event)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *postpipe_irq_event = to_dpu_post_pq_event(HW_POST_PQ_TOP, postpq);

	if (!postpipe_irq_event)
		return 0;

	postpipe_irq_event->enable = false;

	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

static void postpipe_irq_callback(struct drm_crtc *crtc)
{
	struct dpu_drm_event_notify event;
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *postpipe_irq_event = to_dpu_post_pq_event(HW_POST_PQ_TOP, postpq);

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev,
			&event, (u8 *)(&postpipe_irq_event->blob->base.id));

	DPU_COLOR_INFO("postpipe_irq_event blob id 0x%x\n",
		postpipe_irq_event->blob->base.id);
}

int postpipe_irq_event_cb(struct drm_crtc *crtc)
{
	uint32_t *data;
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct color_base_event *postpipe_irq_event = to_dpu_post_pq_event(HW_POST_PQ_TOP, postpq);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top) {
		DPU_COLOR_INFO("hw_post_pipe_top is nullptr, maybe deburn_in is timeout");
		return 0;
	}

	if (!postpipe_irq_event || !postpipe_irq_event->enable || !(postpipe_irq_event->blob)) {
		DPU_COLOR_INFO("postpipe_irq event nullptr, maybe deburn_in is timeout");
		return 0;
	}

	data = (uint32_t *)postpipe_irq_event->blob->data;
	memset(data, 0, sizeof(uint32_t));
	hw_post_pipe_top->ops.get_postpipe_dbg_irq(&hw_post_pipe_top->hw, data);

	dpu_crtc_intr_event_queue(crtc, postpipe_irq_callback);

	return 0;
}
