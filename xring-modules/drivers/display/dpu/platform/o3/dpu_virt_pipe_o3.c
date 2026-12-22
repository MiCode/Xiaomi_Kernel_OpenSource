// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <drm/drm_atomic.h>
#include <drm/drm_plane.h>
#include <drm/drm_crtc.h>
#include <linux/sched.h>

#include "dpu_kms.h"
#include "dpu_cmdlist.h"
#include "dpu_cont_display.h"
#include "dpu_crtc.h"
#include "dp_connector.h"
#include "dsi_encoder.h"
#include "dpu_wb.h"
#include "dpu_exception.h"
#include "dpu_res_helper.h"
#include "dpu_virt_pipe_o3.h"
#include "dsi_connector.h"
#include "dpu_idle_helper.h"
#include "dpu_trace.h"

static bool need_update_rch_mask(struct drm_crtc_state *new_state)
{
	/* valid flip commit */
	if (new_state->plane_mask)
		return true;

	if (is_cont_display_enabled() &&
			need_enable_crtc(new_state) && is_dsi_display(new_state)) {
		DPU_INFO("cont display enable, shouldn't umount rch\n");
		return false;
	} else {
		return true;
	}
}

static void _virt_pipe_do_mount_rch(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_virt_pipeline *virt_pipeline = param->virt_pipe;
	struct dpu_hw_scene_ctl *hw_scene_ctl = virt_pipeline->hw_scene_ctl;
	struct dpu_dbg_ctx *dbg_ctx = dpu_kms->dbg_ctx;
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_plane *dpu_plane;
	struct drm_plane *plane;
	u32 rch_id = 0;
	u32 rch_mask = 0;
	bool rch_vrt = false;
	u32 intr_type;
	int ret;

	drm_for_each_plane_mask(plane, dpu_kms->drm_dev, new_state->plane_mask) {
		dpu_plane = to_dpu_plane(plane);

		if (dpu_plane->hw_rch) {
			rch_mask |= BIT(dpu_plane->hw_rch->hw.blk_id);
			rch_id = dpu_plane->hw_rch->hw.blk_id;
			dpu_virt_pipe_rch_update(virt_pipeline,
					dpu_plane->hw_rch, dpu_plane->hw_rch_top);
			if (dpu_plane->color)
				dpu_virt_pipe_prepq_update(virt_pipeline,
						dpu_plane->color, rch_id);

			dpu_plane_state = to_dpu_plane_state(plane->state);
			if (dpu_plane_state->extender_mode == EXTENDER_MODE_V)
				rch_vrt = true;
			hw_scene_ctl->ops.rch_vrt_config(&hw_scene_ctl->hw,
					dpu_plane->hw_rch->hw.blk_id, rch_vrt);
		} else {
			DPU_DEBUG("plane[%d]: hw_rch is null (expected if not in atomic state)\n",
					drm_plane_index(plane));
		}
	}
	to_dpu_crtc_state(new_state)->rch_mask = rch_mask;

	if (hw_scene_ctl) {
		dpu_virt_pipe_rch_mask_update(virt_pipeline, rch_mask);
		hw_scene_ctl->ops.rch_mount(&hw_scene_ctl->hw, rch_mask);
		DPU_DEBUG("mount rch 0x%x to scene control %u\n",
				rch_mask, hw_scene_ctl->hw.blk_id);
		if (dbg_ctx) {
			ret = dpu_intr_type_get(crtc, &intr_type);
			if (!ret) {
				dbg_ctx->work_data[intr_type].old_rch_mask =
						dbg_ctx->work_data[intr_type].new_rch_mask;
				dbg_ctx->work_data[intr_type].new_rch_mask = rch_mask;
			}
		}
	}
}

static void _virt_pipe_mount_rch(struct dpu_kms_module_param *param)
{
	if (need_update_rch_mask(param->new_state))
		_virt_pipe_do_mount_rch(param);

	dpu_exception_dbg_irq_enable(param);
}

static void virt_pipe_unmount_outctrl(struct drm_crtc *crtc, struct drm_crtc_state *state, bool enable)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc_state *dpu_crtc_state;
	struct post_pipe_cfg cfg = {0};
	struct dpu_crtc *dpu_crtc;

	if (enable)
		return;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	dpu_crtc_state = to_dpu_crtc_state(state);

	cfg.mixer_id = dpu_crtc->hw_mixer->hw.blk_id;
	cfg.debug_ctrl.crossbar_en = false;
	dpu_crtc_outctrl_cfg(crtc, &cfg);
}

static void _do_virt_pipe_mount_tmg(struct dpu_kms *dpu_kms,
		struct drm_crtc *crtc, struct drm_connector *connector,
		struct drm_crtc_state *new_state, bool enable)
{
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	const char *state_str;
	bool auto_refresh_en;
	bool is_cmd_mode;
	u32 tmg_mask = 0;
	u32 pipe_id;
	u32 blk_id;

	pipe_id = drm_crtc_index(crtc);
	virt_pipeline = &dpu_kms->virt_pipeline[pipe_id];
	hw_scene_ctl = virt_pipeline->hw_scene_ctl;
	state_str = enable ? "mount" : "unmount";
	blk_id = hw_scene_ctl->hw.blk_id;

	switch (connector->connector_type) {
	case DRM_MODE_CONNECTOR_DSI:
		if (is_cont_display_enabled() && is_dsi_display(new_state))
			return;

		if ((need_enable_crtc(new_state) || need_restore_after_idle(crtc, IDLE_RESTORE_P0)) &&
				!need_enable_update(new_state)) {
			virt_pipeline->delay_mount_connector = true;
			DPU_INFO("need mount connector delay a frame\n");
			return;
		}

		is_cmd_mode = dsi_connector_is_cmd_mode(connector);
		auto_refresh_en = !is_cmd_mode;
		hw_scene_ctl->ops.timing_engine_mode_set(&hw_scene_ctl->hw,
				is_cmd_mode, auto_refresh_en);

		if (enable) {
			dsi_encoder_tmg_mask_get(connector->encoder, &tmg_mask);
			dsi_connector_ctrl_mode_init(connector);
			dsi_encoder_tmg_enable(to_dsi_encoder(connector->encoder));
		}

		hw_scene_ctl->ops.timing_engine_mount(&hw_scene_ctl->hw, tmg_mask);
		DPU_DEBUG("%s dsi tmg mask: 0x%x to scene ctrl %u\n",
				state_str, tmg_mask, blk_id);

		/* unmount outctrl */
		virt_pipe_unmount_outctrl(crtc, new_state, enable);
		break;
	case DRM_MODE_CONNECTOR_DisplayPort:
		tmg_mask = enable ? dp_connector_get_mounted_tmg_id(connector) : 0;
		hw_scene_ctl->ops.timing_engine_mode_set(&hw_scene_ctl->hw,
				false, false);
		hw_scene_ctl->ops.timing_engine_mount(&hw_scene_ctl->hw,
				tmg_mask);
		DPU_DEBUG("%s dp tmg mask: 0x%x to scene ctrl %u\n",
				state_str, tmg_mask, blk_id);
		break;
	case DRM_MODE_CONNECTOR_WRITEBACK:
		break;
	default:
		DPU_ERROR("unsupported connector type %u\n",
				connector->connector_type);
		break;
	}
}

static void _virt_pipe_mount_tmg(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_atomic_state *state = param->state;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct drm_connector *connector;
	struct dpu_kms_connector_iter iter;
	u32 mask;
	u32 pipe_id;

	pipe_id = drm_crtc_index(crtc);
	virt_pipeline = &dpu_kms->virt_pipeline[pipe_id];
	hw_scene_ctl = virt_pipeline->hw_scene_ctl;
	hw_ctl_top = dpu_kms->virt_ctrl.hw_ctl_top;

	if (!hw_scene_ctl || !hw_ctl_top)
		return;

	if (!drm_atomic_crtc_needs_modeset(new_state) &&
			!virt_pipeline->delay_mount_connector &&
			!need_restore_after_idle(crtc, IDLE_RESTORE_P0)) {
		return;
	}

	if (virt_pipeline->delay_mount_connector ||
			(need_restore_after_idle(crtc, IDLE_RESTORE_P0))) {
		for_each_connector_per_crtc(connector, new_state, mask)
			_do_virt_pipe_mount_tmg(dpu_kms,
					crtc, connector, new_state, true);
	}

	for_each_state_changed_connector_per_crtc(connector, state,
			old_state, new_state, iter)
		_do_virt_pipe_mount_tmg(dpu_kms, crtc,
				connector, new_state, iter.enabling);
}

void dpu_virt_pipe_prepare(struct dpu_kms_module_param *param)
{
	dpu_crtc_dsc_cfg_update(param);

	dpu_crtc_hw_state_init(param->crtc);
}

void dpu_virt_pipe_commit(struct dpu_kms_module_param *param)
{
	_virt_pipe_mount_rch(param);
	_virt_pipe_mount_tmg(param);
	dpu_virt_pipe_update_irq_state(param, true);
}

static void _disable_dsi_tmg_first(struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	u32 mask;

	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI)
			dsi_encoder_tmg_disable(to_dsi_encoder(connector->encoder));
	}
}

void dpu_virt_pipe_trigger(struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *virt_pipe = param->virt_pipe;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct dpu_kms *dpu_kms;

	if (!virt_pipe->need_trigger) {
		DPU_INFO("pipe %d no need trigger\n", virt_pipe->index);
		return;
	}

	dpu_kms = param->virt_pipe->dpu_kms;
	hw_scene_ctl = virt_pipe->hw_scene_ctl;
	hw_ctl_top = virt_pipe->hw_ctl_top;
	dpu_crtc_state = to_dpu_crtc_state(new_state);

	atomic_set(&virt_pipe->cfg_done_flag, 0);
	atomic_set(&virt_pipe->vsync_flag, 0);

	DPU_DEBUG("updt en:%d init_en:%d\n", virt_pipe->updt_en, virt_pipe->init_en);

	if (!virt_pipe->updt_en)
		DPU_INFO("pipe %d update_en is false\n", virt_pipe->index);

	if (virt_pipe->init_en) {
		DPU_INFO("pipe %d init en is true, disable dsi tmg\n", virt_pipe->index);
		_disable_dsi_tmg_first(new_state);
	}

	dpu_handle_expect_present_time(param);

	hw_scene_ctl->ops.init_en(&hw_scene_ctl->hw, virt_pipe->init_en);
	hw_scene_ctl->ops.cfg_ready_update(&hw_scene_ctl->hw,
			virt_pipe->updt_en, dpu_get_tui_state());

	hw_ctl_top->ops.top_ctl_cfg_rdy(&hw_ctl_top->hw,
			hw_scene_ctl->hw.blk_id, dpu_get_tui_state());

	if (virt_pipe->sw_start_flag && !virt_pipe->is_offline) {
		hw_scene_ctl->ops.first_frame_start(&hw_scene_ctl->hw);
		virt_pipe->sw_start_frame_no = dpu_crtc_state->frame_no;
		virt_pipe->sw_start_time = ktime_get();
	}
	virt_pipe->cfg_timestamp = ktime_get();
	if (g_debug_fence_timeline)
		DPU_INFO("frame_no %llu trigged\n", dpu_crtc_state->frame_no);

	dsi_connector_at_once_update(param);
}

void dpu_virt_pipe_finish(struct dpu_kms_module_param *param)
{
	dpu_virt_pipe_update_irq_state(param, false);
}
