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

#include "dpu_color.h"
#include "dpu_plane.h"
#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_power_mgr.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color_platform.h"
#include "dpu_hw_prepipe_top.h"
#include "dpu_color_platform_private.h"

int dpu_pre_color_create_properties(struct drm_plane *plane)
{
	struct dpu_plane *dpu_plane;

	dpu_plane = to_dpu_plane(plane);

	dpu_pre_scaler_create_property(plane, dpu_plane->color);
	dpu_pre_csc_create_property(plane, dpu_plane->color);
	dpu_pre_alpha_create_property(plane, dpu_plane->color);
	dpu_pre_tm_create_property(plane, dpu_plane->color);
	dpu_pre_hist_create_property(plane, dpu_plane->color);
	dpu_pre_3dlut_create_property(plane, dpu_plane->color);
	dpu_pre_dither_lite_create_property(plane, dpu_plane->color);
	dpu_pre_cm_lite_create_property(plane, dpu_plane->color);
	dpu_pre_scaler_1d_create_property(plane, dpu_plane->color);
	dpu_pre_de_create_property(plane, dpu_plane->color);
	dpu_pre_blur_create_property(plane, dpu_plane->color);
	dpu_pre_ltm_create_property(plane, dpu_plane->color);
	dpu_pre_crc_create_property(plane, dpu_plane->color);

	dpu_plane->prepq_ext_state_prop = drm_property_create_range(plane->dev, 0,
			"plane_prepq_ext_state", 0, U64_MAX);
	if (!dpu_plane->prepq_ext_state_prop) {
		DPU_ERROR("create plane_prepq_ext_state prop failed\n");
		return -ENOMEM;
	}
	drm_object_attach_property(&plane->base,
			dpu_plane->prepq_ext_state_prop, 0);

	return 0;
}

static void dpu_pre_color_get_layer_config(struct dpu_plane_state *dpu_plane_state,
										   struct layer_config *current_layer_config)
{
	current_layer_config->layer_type = INVALID_LAYER_TYPE;
}

int dpu_pre_color_commit(struct drm_plane *plane)
{
	struct dpu_plane_state *dpu_plane_state;
	struct plane_color_state *color_state;
	struct dpu_plane *dpu_plane;
	struct prepq_hw_cfg hw_cfg;

	memset(&hw_cfg, 0, sizeof(hw_cfg));
	dpu_plane = to_dpu_plane(plane);
	dpu_plane_state = to_dpu_plane_state(plane->state);
	color_state = &(dpu_plane_state->color_state);

	struct layer_config current_layer_config;

	dpu_pre_color_get_layer_config(dpu_plane_state, &current_layer_config);

	dpu_pre_scaler_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_r2y_commit(dpu_plane->color, color_state, &hw_cfg, &current_layer_config);
	dpu_pre_y2r_commit(dpu_plane->color, color_state, &hw_cfg, &current_layer_config);
	dpu_pre_alpha_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_non_pre_alpha_commit(dpu_plane->color, color_state, &hw_cfg, &current_layer_config);
	dpu_tm_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_hist_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_3dlut_commit(dpu_plane->color, color_state, &hw_cfg, &current_layer_config);
	dpu_pre_dither_lite_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_scaler_1d_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_de_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_blur_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_prepq_top_enable(dpu_plane->color, dpu_plane_state);
	dpu_pre_cm_lite_commit(dpu_plane->color, color_state, &hw_cfg,
			&current_layer_config);
	dpu_pre_ltm_commit(dpu_plane->color, color_state, &hw_cfg);
	dpu_pre_crc_check_commit(dpu_plane->color, color_state, &hw_cfg);

	return 0;
}

int dpu_color_prepq_event_init(struct drm_crtc *crtc, void *event)
{
	struct dpu_crtc_event *color_event = event;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	if (!dpu_kms->color)
		return -EINVAL;

	switch (color_event->event_type) {
	case DRM_PRIVATE_EVENT_VCHN0_HISTOGRAM:
		strscpy(color_event->event_irq_name, "p1h0_hist_done", sizeof(color_event->event_irq_name));
		color_event->enable = color_v0_hist_event_enable;
		color_event->cb = color_v0_hist_event_cb;
		break;
	case DRM_PRIVATE_EVENT_VCHN2_HISTOGRAM:
		/* INTR_ONLINE0_P2_HIST_DONE */
		strscpy(color_event->event_irq_name, "p2_hist_done", sizeof(color_event->event_irq_name));
		color_event->enable = color_v2_hist_event_enable;
		color_event->cb = color_v2_hist_event_cb;
		break;
	case DRM_PRIVATE_EVENT_PRE_LTM:
		/* INTR_ONLINE0_P2_PRELTM_DONE */
		strscpy(color_event->event_irq_name, "p2_preltm_done", sizeof(color_event->event_irq_name));
		color_event->enable = color_pre_ltm_done_event_enable;
		color_event->cb = color_pre_ltm_done_event_cb;
		break;
	default:
		DPU_DEBUG("unsupported color event type 0x%x\n", color_event->event_type);
		return -ENOENT;
	}
	return 0;
}

int dpu_prepq_blob_init(struct dpu_color **color, struct drm_device *dev)
{
	struct dpu_color *dpu_color;

	if (*color) {
		DPU_ERROR("dpu color has been initialized\n");
		return -EINVAL;
	}

	dpu_color = kzalloc(sizeof(*dpu_color), GFP_KERNEL);
	if (!dpu_color)
		return -ENOMEM;

	dpu_color->dev = dev;
	dpu_color->pre_color.v0_hw_hist = NULL;
	dpu_color->pre_color.v0_hist_event.enable = 0;
	dpu_color->pre_color.v0_hist_event.hist_blob = drm_property_create_blob(dev,
			sizeof(struct dpu_hist_data), NULL);
	if (IS_ERR(dpu_color->pre_color.v0_hist_event.hist_blob))
		dpu_color->pre_color.v0_hist_event.hist_blob = NULL;

	dpu_color->pre_color.v2_hw_hist = NULL;
	dpu_color->pre_color.v2_hist_event.enable = 0;
	dpu_color->pre_color.v2_hist_event.hist_blob = drm_property_create_blob(dev,
			sizeof(struct dpu_hist_data), NULL);
	if (IS_ERR(dpu_color->pre_color.v2_hist_event.hist_blob))
		dpu_color->pre_color.v2_hist_event.hist_blob = NULL;

	dpu_color->pre_color.hw_ltm = NULL;
	dpu_color->pre_color.preltm_event.enable = 0;
	dpu_color->pre_color.preltm_event.preltm_blob = drm_property_create_blob(dev,
			sizeof(struct ltm_hist_data), NULL);
	if (IS_ERR(dpu_color->pre_color.preltm_event.preltm_blob))
		dpu_color->pre_color.preltm_event.preltm_blob = NULL;

	*color = dpu_color;

	return 0;
}

void dpu_prepq_blob_deinit(struct dpu_color *color)
{
	if (!color)
		return;

	/**
	 * hist_blob would be free in drm_mode_config_cleanup,
	 * it would be called before kms->deinit.
	 */
	color->pre_color.v0_hist_event.hist_blob = NULL;
	color->pre_color.v2_hist_event.hist_blob = NULL;
	color->pre_color.preltm_event.preltm_blob = NULL;
	kfree(color);
}

void dpu_pre_color_set_cmd_node_platform(struct plane_color *color, s64 *cmd_node)
{
	if (color->hw_prepipe_top)
		color->hw_prepipe_top->hw.cmd_node = cmd_node;

	if (color->hw_scaler)
		color->hw_scaler->hw.cmd_node = cmd_node;

	if (color->hw_tm)
		color->hw_tm->hw.cmd_node = cmd_node;

	if (color->hw_hist)
		color->hw_hist->hw.cmd_node = cmd_node;

	if (color->hw_3dlut)
		color->hw_3dlut->hw.cmd_node = cmd_node;

	if (color->hw_cmlite)
		color->hw_cmlite->hw.cmd_node = cmd_node;

	if (color->hw_ltm)
		color->hw_ltm->hw.cmd_node = cmd_node;

	if (color->hw_scaler_1d)
		color->hw_scaler_1d->hw.cmd_node = cmd_node;

	if (color->hw_de)
		color->hw_de->hw.cmd_node = cmd_node;

	if (color->hw_hwblur)
		color->hw_hwblur->hw.cmd_node = cmd_node;
}

int dpu_pre_color_hw_blk_release_platform(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color)
{
	if (color->hw_prepipe_top) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_prepipe_top->hw);
		color->hw_prepipe_top = NULL;
	}

	if (color->hw_scaler) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_scaler->hw);
		color->hw_scaler = NULL;
	}

	if (color->hw_tm) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_tm->hw);
		color->hw_tm = NULL;
	}

	if (color->hw_hist) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_hist->hw);
		color->hw_hist = NULL;
	}

	if (color->hw_3dlut) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_3dlut->hw);
		color->hw_3dlut = NULL;
	}

	if (color->hw_cmlite) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_cmlite->hw);
		color->hw_cmlite = NULL;
	}

	if (color->hw_ltm) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_ltm->hw);
		color->hw_ltm = NULL;
	}

	if (color->hw_de) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_de->hw);
		color->hw_de = NULL;
	}

	if (color->hw_scaler_1d) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_scaler_1d->hw);
		color->hw_scaler_1d = NULL;
	}

	if (color->hw_hwblur) {
		dpu_res_mgr_block_release(ctx,
				&color->hw_hwblur->hw);
		color->hw_hwblur = NULL;
	}

	return 0;
}

static void get_default_color_blk_id(u32 rch_id, struct dpu_plane_color_blks *blks)
{
	blks->prepipe_id = rch_id;
	blks->scaler_id = -1;
	blks->lut3d_id = -1;
	blks->hist_id = -1;
	blks->cmlite_id = -1;
	blks->ltm_id = -1;
	blks->de_id = -1;
	blks->scaler1d_id = -1;
	blks->hwblur_id = -1;
}

int dpu_pre_color_hw_blk_reserve_platform(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color, u8 extender_mode, u32 pipe, u32 rch_id)
{
	struct dpu_plane_color_blks blks;
	struct dpu_hw_blk *hw_blk;

	if (ctx->platform_ops && ctx->platform_ops->get_prepq_blk_id)
		ctx->platform_ops->get_prepq_blk_id(rch_id, &blks);
	else {
		DPU_ERROR("failed to get prqpq blk id\n");
		get_default_color_blk_id(rch_id, &blks);
	}

	if (blks.prepipe_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
			pipe, BLK_PREPIPE_TOP, blks.prepipe_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve prepipe top %d\n", blks.prepipe_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_prepipe_top = to_dpu_hw_prepipe_top(hw_blk);
	} else {
		color->hw_prepipe_top = NULL;
	}

	if (blks.scaler_id >= 0 && extender_mode <= EXTENDER_MODE_V) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_SCALER, blks.scaler_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre scaler %d\n", blks.scaler_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_scaler = to_dpu_hw_pre_scaler(hw_blk);
	} else {
		color->hw_scaler = NULL;
	}

	hw_blk = dpu_res_mgr_block_reserve_id(ctx,
			pipe, BLK_TM, rch_id, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve pre tm %d\n", rch_id);
		return PTR_ERR(hw_blk);
	}
	color->hw_tm = to_dpu_hw_tm(hw_blk);

	if (blks.hist_id >= 0 && extender_mode == EXTENDER_MODE_NONE) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_HIST, blks.hist_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre hist %d\n", blks.hist_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_hist = to_dpu_hw_pre_hist(hw_blk);
	} else {
		color->hw_hist = NULL;
		RES_DEBUG("pre hist id: %d, extender mode: %d\n",
				blks.hist_id, extender_mode);
	}

	if (blks.lut3d_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_3DLUT, blks.lut3d_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre 3dlut %d\n", blks.lut3d_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_3dlut = to_dpu_hw_pre_3dlut(hw_blk);
	} else {
		color->hw_3dlut = NULL;
	}

	if (blks.cmlite_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_CMLITE, blks.cmlite_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre cmlite %d\n", blks.cmlite_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_cmlite = to_dpu_hw_pre_cmlite(hw_blk);
	} else {
		color->hw_cmlite = NULL;
	}

	if (blks.ltm_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_LTM, blks.ltm_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre ltm %d\n", blks.ltm_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_ltm = to_dpu_hw_pre_ltm(hw_blk);
	} else {
		color->hw_ltm = NULL;
	}

	if (blks.de_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_DE, blks.de_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre de %d\n", blks.de_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_de = to_dpu_hw_pre_de(hw_blk);
	} else {
		color->hw_de = NULL;
	}

	if (blks.scaler1d_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_SCALER_1D, blks.scaler1d_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre scaler1d %d\n", blks.scaler1d_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_scaler_1d = to_dpu_hw_pre_scaler_1d(hw_blk);
	} else {
		color->hw_scaler_1d = NULL;
	}

	if (blks.hwblur_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				pipe, BLK_PRE_HWBLUR, blks.hwblur_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve pre hwblur %d\n", blks.hwblur_id);
			return PTR_ERR(hw_blk);
		}
		color->hw_hwblur = to_dpu_hw_pre_hwblur(hw_blk);
	} else {
		color->hw_hwblur = NULL;
	}

	return 0;
}

void dpu_pre_color_hw_blk_update_platform(struct plane_color *color,
		struct dpu_pre_color_hw_blks *color_hw_blks)
{
	color_hw_blks->hw_prepipe_top = color->hw_prepipe_top;

	color_hw_blks->hw_scaler = color->hw_scaler;

	color_hw_blks->hw_tm = color->hw_tm;

	color_hw_blks->hw_hist = color->hw_hist;

	color_hw_blks->hw_3dlut = color->hw_3dlut;

	color_hw_blks->hw_cmlite = color->hw_cmlite;

	color_hw_blks->hw_ltm = color->hw_ltm;

	color_hw_blks->hw_de = color->hw_de;

	color_hw_blks->hw_scaler_1d = color->hw_scaler_1d;

	color_hw_blks->hw_hwblur = color->hw_hwblur;
}

void dpu_color_prepq_status_dump(struct dpu_pre_color_hw_blks *color_hw_blks)
{
	if (color_hw_blks->hw_scaler)
		color_hw_blks->hw_scaler->ops.status_dump(&color_hw_blks->hw_scaler->hw);

	if (color_hw_blks->hw_hist)
		color_hw_blks->hw_hist->ops.status_dump(&color_hw_blks->hw_hist->hw);

	if (color_hw_blks->hw_de)
		color_hw_blks->hw_de->ops.status_dump(&color_hw_blks->hw_de->hw);

	if (color_hw_blks->hw_scaler_1d)
		color_hw_blks->hw_scaler_1d->ops.status_dump(&color_hw_blks->hw_scaler_1d->hw);

	if (color_hw_blks->hw_hwblur)
		color_hw_blks->hw_hwblur->ops.status_dump(&color_hw_blks->hw_hwblur->hw);
}
