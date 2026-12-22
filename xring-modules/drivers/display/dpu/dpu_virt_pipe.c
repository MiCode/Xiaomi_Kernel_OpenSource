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
#include <linux/kernel.h>

#include "dpu_kms.h"
#include "dpu_virt_pipe.h"
#include "dpu_hw_common.h"
#include "dpu_log.h"
#include "dpu_cont_display.h"
#include "dpu_wb.h"
#include "dpu_crtc.h"
#include "dpu_intr_core.h"
#include "dpu_trace.h"
#include "dpu_exception.h"
#include "dpu_dscw.h"
#include "dp_connector.h"

struct dpu_virt_pipeline *to_dpu_virt_pipe(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_device *drm_dev;
	u32 index;

	if (!crtc) {
		DPU_ERROR("invalid parameter %pK\n", crtc);
		return NULL;
	}

	drm_dev = crtc->dev;
	dpu_drm_dev = container_of(drm_dev, struct dpu_drm_device, drm_dev);
	index = drm_crtc_index(crtc);

	return &dpu_drm_dev->dpu_kms->virt_pipeline[index];
}

void dpu_virt_pipe_rch_update(struct dpu_virt_pipeline *pipeline,
		struct dpu_hw_rch *hw_rch,
		struct dpu_hw_rch_top *hw_rch_top)
{
	struct dpu_virt_pipe_state *pipe_state = &pipeline->pending_state;

	pipe_state->rch[hw_rch->hw.blk_id] = hw_rch;
	pipe_state->rch_top[hw_rch_top->hw.blk_id] = hw_rch_top;
}

void dpu_virt_pipe_prepq_update(struct dpu_virt_pipeline *pipeline,
		struct plane_color *color,
		u32 rch_id)
{
	struct dpu_virt_pipe_state *pipe_state = &pipeline->pending_state;
	struct dpu_pre_color_hw_blks *color_hw_blks;

	color_hw_blks = &pipe_state->prepq[rch_id];

	dpu_pre_color_hw_blk_update(color, color_hw_blks);
}

void dpu_virt_pipe_rch_mask_update(struct dpu_virt_pipeline *pipeline,
		u32 rch_mask)
{
	struct dpu_virt_pipe_state *pipe_state = &pipeline->pending_state;

	pipe_state->rch_mask = rch_mask;
}

void dpu_virt_pipe_state_clear(struct dpu_virt_pipeline *pipeline)
{
	struct dpu_virt_pipe_state *pipe_state = &pipeline->pending_state;

	memset(pipe_state, 0x0, sizeof(*pipe_state));
}

void dpu_virt_pipe_state_swap(struct dpu_virt_pipeline *pipeline)
{
	memcpy(&pipeline->working_state, &pipeline->pending_state,
			sizeof(pipeline->working_state));
	memset(&pipeline->pending_state, 0x0, sizeof(pipeline->pending_state));
}

void dpu_virt_pipe_partial_cfg_update(struct dpu_virt_pipeline *pipeline,
		u32 old_height,
		u32 new_height)
{
	pipeline->pending_state.partial_update = true;
	pipeline->pending_state.old_height = old_height;
	pipeline->pending_state.new_height = new_height;
}

bool need_enable_update(struct drm_crtc_state *new_state)
{
	struct dpu_crtc_state *dpu_crtc_state;

	if (is_cont_display_enabled() && is_dsi_display(new_state)) {
		DPU_DEBUG("cont display, return\n");
		return true;
	}

	if (!new_state->active && !new_state->active_changed)
		return false;

	/**
	 * the following sequence don't need enable update:
	 * 1. don't need to display at power-on frame
	 * 2. AOD sequence, at this point plane_mask is true, but plane_changed is false
	 * 3. power-off frame
	 */
	dpu_crtc_state = to_dpu_crtc_state(new_state);
	if ((!new_state->plane_mask && !dpu_crtc_state->solid_layer.count &&
			need_enable_crtc(new_state)) ||
			(new_state->plane_mask && !new_state->planes_changed) ||
			need_disable_crtc(new_state))
		return false;
	else
		return true;
}

bool need_cfg_rdy_update(struct dpu_virt_pipeline *virt_pipe,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dpu_crtc_state *dpu_crtc_state;

	if (!old_state->active && !new_state->active)
		return false;

	if (virt_pipe->is_clone_mode)
		return true;

	if (virt_pipe->is_offline) {
		dpu_crtc_state = to_dpu_crtc_state(new_state);
		return ((!new_state->plane_mask && !dpu_crtc_state->solid_layer.count) ||
				!new_state->connector_mask) ? false : true;
	}

	/* power on but unmount tmg, not irq when power off */
	if (!need_enable_update(old_state) && need_disable_crtc(new_state))
		return false;

	return true;
}

bool need_init_en(struct dpu_virt_pipeline *virt_pipe, struct drm_crtc_state *new_state)
{
	if (virt_pipe->updt_en)
		return false;

	if (need_enable_crtc(new_state)) {
		DPU_INFO("need_enable_crtc, return true\n");
		return true;
	}

	if (need_restore_after_idle(new_state->crtc, IDLE_RESTORE_P0)) {
		DPU_INFO("just exit idle, init_en=%d\n", need_disable_crtc(new_state) ? false : true);
		return need_disable_crtc(new_state) ? false : true;
	}

	return false;
}

bool need_restart_dpu_display(struct dpu_kms *dpu_kms,
		struct dpu_virt_pipeline *virt_pipeline,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	if (virt_pipeline->sw_clear_flag) {
		virt_pipeline->sw_clear_flag = false;
		DPU_INFO("software clear done\n");
		return true;
	}

	if (need_restore_after_idle(crtc, IDLE_RESTORE_P0))
		return need_disable_crtc(new_state) ? false : true;

	/**
	 * 1. power on
	 * 2. the first frame after power on without mount tmg
	 * 3. the first frame after exit cmd idle, if not update en
	 */
	if (need_enable_crtc(new_state)) {
		DPU_INFO("need enable crtc\n");
		return is_dsi_display(new_state) ? !is_cont_display_enabled() : true;
	}

	if (virt_pipeline->delay_mount_connector) {
		virt_pipeline->delay_mount_connector = false;
		DPU_INFO("delay mount connector finish\n");
		return true;
	}

	if (need_enable_crtc(old_state) && !need_enable_update(old_state)) {
		DPU_INFO("need restart when power on\n");
		return is_primary_display(new_state) ? !is_cont_display_enabled() : false;
	}
	return false;
}

static void dpu_hw_cfg_done_timeout_get(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc, struct drm_crtc_state *new_crtc_state)
{
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	struct dsi_display *display;
	struct dpu_kms *dpu_kms;
	u32 mask;

	dpu_kms = pipeline->dpu_kms;
	for_each_connector_per_crtc(connector, crtc->state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			display = dsi_connector->display;
			display_frame_timeout_get(display, &pipeline->frame_duration_ms);
			break;
		}
	}

	if (pipeline->frame_duration_ms < get_dpu_default_frame_timeout_ms())
		pipeline->frame_duration_ms = get_dpu_default_frame_timeout_ms();
}

static int dpu_virt_pipe_get_dsi_tmg_id(struct drm_connector *drm_connector)
{
	u32 tmg_mask;
	int tmg_id = -1;
	struct dsi_connector *dsi_connector;

	dsi_connector = to_dsi_connector(drm_connector);
	tmg_mask = dsi_connector->display->display_info.tmg_mask;

	/* dual mipi use tmg0 as tmg id */
	if ((tmg_mask & BIT(TMG0_DSI)) && (tmg_mask & BIT(TMG1_DSI)))
		tmg_id = TMG0_DSI;
	else if (tmg_mask & BIT(TMG0_DSI))
		tmg_id = TMG0_DSI;
	else if (tmg_mask & BIT(TMG1_DSI))
		tmg_id = TMG1_DSI;
	else
		DPU_ERROR("failed to select tmg id\n");

	return tmg_id;
}

static void dpu_update_virt_pipe_conn_info(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	u32 mask;

	if (!drm_atomic_crtc_needs_modeset(new_state))
		return;

	if (need_enable_crtc(new_state))
		pipeline->hw_tmg_id = -1;

	/* when disp off present, these pipeline connectors will be set NULL
	 * but follow-up for_each_connecter loop will not enter
	 */
	pipeline->wb_connector = NULL;
	pipeline->dsi_connector = NULL;
	pipeline->dp_connector = NULL;

	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			pipeline->dsi_connector = connector;
			pipeline->hw_tmg_id = dpu_virt_pipe_get_dsi_tmg_id(connector);
		} else if (connector->connector_type == DRM_MODE_CONNECTOR_DisplayPort) {
			pipeline->dp_connector = connector;
			pipeline->hw_tmg_id = dp_connector_port_sel(connector);
		} else if (connector->connector_type == DRM_MODE_CONNECTOR_WRITEBACK) {
			pipeline->wb_connector = connector;
		}
	}
}

static void dpu_update_virt_pipe_underflow_hw_id(struct dpu_virt_pipeline *pipeline,
	struct drm_crtc_state *new_state)
{
	struct dpu_hw_intr_info hw_intr_info = {0};
	int ret;

	if (!need_enable_crtc(new_state) || pipeline->is_offline)
		return;

	(void)dpu_intr_type_get(pipeline->crtc, &pipeline->intr_type);
	ret = dpu_get_hw_intr_info("underflow", pipeline->intr_type, &hw_intr_info);
	if (ret) {
		DPU_WARN("intr type[%d] has no irq underflow\n", pipeline->intr_type);
		return;
	}

	pipeline->underflow_hw_intr_id = hw_intr_info.intr_id;
}

void dpu_virt_pipe_update_info(struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_virt_pipe_state *pipe_state = &pipeline->pending_state;
	struct dpu_crtc_state *new_crtc_state = to_dpu_crtc_state(param->new_state);
	struct dpu_crtc_state *old_crtc_state = to_dpu_crtc_state(param->old_state);
	struct dpu_dscw_prop_cfg *new_dscw_prop_cfg = NULL;

	if (new_crtc_state->dscw_blob_ptr)
		new_dscw_prop_cfg = (struct dpu_dscw_prop_cfg *)new_crtc_state->dscw_blob_ptr->data;

	pipe_state->active_changed = new_state->active_changed;
	pipe_state->need_disable_crtc = need_disable_crtc(new_state);
	pipe_state->need_enable_crtc = need_enable_crtc(new_state);
	pipe_state->old_plane_mask = old_state->plane_mask;
	pipe_state->new_plane_mask = new_state->plane_mask;
	pipe_state->old_active = old_state->active;
	pipe_state->new_active = new_state->active;
	pipe_state->old_vrefresh_rate = drm_mode_vrefresh(&old_state->mode);
	pipe_state->old_connector_mask = old_state->connector_mask;
	pipe_state->new_vrefresh_rate = drm_mode_vrefresh(&new_state->mode);
	pipe_state->new_connector_mask = new_state->connector_mask;
	pipe_state->mode_changed = new_state->mode_changed;
	pipe_state->new_frame_num = new_crtc_state->frame_no;
	pipe_state->old_frame_num = old_crtc_state->frame_no;
	pipe_state->present_timestamp = ktime_to_us(ktime_get());
	if (new_dscw_prop_cfg) {
		pipe_state->dscw_dd_en = (new_dscw_prop_cfg->sel == DPU_DSCW_TYPE_DEBURNIN);
		pipe_state->dscw_dd_slice_id = new_dscw_prop_cfg->dd_slice_id;
		DPU_DEBUG("dscw_dd_en %d, dscw_dd_slice_id %d\n", pipe_state->dscw_dd_en,
				pipe_state->dscw_dd_slice_id);
	} else {
		DPU_DEBUG("not update dscw_dd_en, dscw_dd_slice_id\n");
	}

	pipeline->is_dsi_display = is_dsi_display(new_state) || is_dsi_display(old_state);
	pipeline->is_primary_display = is_primary_display(new_state) || is_primary_display(old_state);

	if (pipeline->is_dsi_display || pipeline->is_offline) {
		pipeline->updt_en = need_enable_update(new_state);
		pipeline->init_en = need_init_en(pipeline, new_state);
	} else {
		// dp power on sequence follows the config constraints of the chip
		pipeline->updt_en = true;
		pipeline->init_en = false;
	}

	pipeline->crtc = param->crtc;
	dpu_update_virt_pipe_underflow_hw_id(pipeline, new_state);
	dpu_update_virt_pipe_conn_info(pipeline, new_state);
	dpu_hw_cfg_done_timeout_get(pipeline, param->crtc, new_state);
}

void dpu_virt_pipe_update_info_late(struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_kms *dpu_kms = pipeline->dpu_kms;

	/* need_restart_dpu_display depends on virt_pipe->delay_mount_connector */
	pipeline->sw_start_flag = need_restart_dpu_display(dpu_kms, pipeline,
			param->crtc, param->old_state, param->new_state);

	if (need_cfg_rdy_update(pipeline, old_state, new_state))
		pipeline->need_trigger = true;
	else
		pipeline->need_trigger = false;
}

static void virt_pipe_irq_vsync_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;

	DPU_ISR_DEBUG("vsync interrupt, intr_type %d\n", intr_pipe->intr_type);
	trace_dsi_irq_handler("vsync interrupt", intr_pipe->intr_type);

	atomic_set(&virt_pipe->vsync_flag, 1);

	dpu_isr_notify_listener(&virt_pipe->commit_ctx.isr,
			INTS_FRM_TIMING_VSYNC, ktime_get_mono_fast_ns());
}

static void virt_pipe_irq_eof_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	DPU_ISR_DEBUG("enter, intr_type %d\n", intr_pipe->intr_type);
	trace_dsi_irq_handler("eof interrupt", intr_pipe->intr_type);
}

static void virt_pipe_irq_vact_st_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;

	DPU_ISR_DEBUG("vact_start interrupt, intr_type %d\n", intr_pipe->intr_type);
	trace_dsi_irq_handler("vact_start", intr_pipe->intr_type);

	atomic_set(&virt_pipe->vstart_flag, 1);
	wake_up(&virt_pipe->vstart_wq);
	dpu_isr_notify_listener(&virt_pipe->commit_ctx.isr,
			INTS_FRM_TIMING_VSTART, ktime_get_mono_fast_ns());
}

static void virt_pipe_irq_cfg_rdy_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;
	struct dpu_crtc_state *dpu_crtc_state;

	DPU_ISR_DEBUG("cfg_rdy_clr interrupt, intr_type %d\n", intr_pipe->intr_type);
	trace_dsi_irq_handler("cfg_rdy_clr", intr_pipe->intr_type);

	if (!virt_pipe->is_offline) {
		atomic_set(&virt_pipe->cfg_done_flag, 1);
		wake_up(&virt_pipe->cfg_done_wq);
		complete(&virt_pipe->async_off_done);

		dpu_crtc_state = to_dpu_crtc_state(intr_pipe->crtc->state);
		virt_pipe->cfg_rdy_clr_timestamp[virt_pipe->cfg_rdy_clr_idx] = ktime_get_mono_fast_ns();
		virt_pipe->cfg_rdy_clr_frame_no[virt_pipe->cfg_rdy_clr_idx] = dpu_crtc_state->frame_no;
		virt_pipe->cfg_rdy_clr_idx = (virt_pipe->cfg_rdy_clr_idx + 1) % DPU_TIMELINE_DEBUG_COUNT;

		if (virt_pipe->updt_en) {
			timeline_inc_step(&virt_pipe->commit_ctx.present_timeline);
			timeline_inc_step(&virt_pipe->commit_ctx.release_timeline);
		}
	} else {
		atomic_set(&virt_pipe->wb_clr_flag, 1);
	}

	atomic_set(&virt_pipe->vsync_flag, 0);
}

static void virt_pipe_irq_cfg_win_start_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	DPU_ISR_DEBUG("cfg win start interrupt, intr_type %d\n", intr_pipe->intr_type);
	trace_dsi_irq_handler("cfg win start interrupt", intr_pipe->intr_type);
}

#if IS_ENABLED(CONFIG_XRING_DRM_O3)
static void virt_pipe_irq_cfg_dd_frame_done_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;

	DPU_ISR_DEBUG("dd frame done interrupt\n");
	trace_dsi_irq_handler("dd frame done interrupt", intr_pipe->intr_type);

	dpu_dscw_event_notify(virt_pipe->crtc, DSCW_EVENT_TYPE_DD_FRAME_DONE);
}

static void virt_pipe_irq_cfg_dd_overflow_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;

	DPU_ISR_DEBUG("dd overflow interrupt\n");
	trace_dsi_irq_handler("dd overflow interrupt", intr_pipe->intr_type);

	dpu_dscw_event_notify(virt_pipe->crtc, DSCW_EVENT_TYPE_DD_OVERFLOW);
}
#endif

static void virt_pipe_irq_wb_done(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe = handler->data;
	int wb_id;

	if (!virt_pipe)
		return;

	wb_id = dpu_irq_handle_match(virt_pipe->wb0_done_irq, handler) ? 0 : 1;

	DPU_ISR_DEBUG("wb%d_done\n", wb_id);
	trace_dpu_wb_irq_handler("wb done", intr_pipe->intr_type);

	if (virt_pipe->is_offline) {
		atomic_set(&virt_pipe->cfg_done_flag, 1);
		wake_up(&virt_pipe->cfg_done_wq);
		complete(&virt_pipe->async_off_done);
	}
}

static void dpu_virt_pipe_enable_irqs(struct dpu_virt_pipeline *virt_pipe,
		enum dpu_intr_type intr_type)
{
	dpu_interrupt_enable(virt_pipe->cfg_rdy_irq, intr_type);

	if (!virt_pipe->is_offline) {
		dpu_interrupt_enable(virt_pipe->vsync_irq, intr_type);
		dpu_interrupt_enable(virt_pipe->vact_st_irq, intr_type);
		dpu_interrupt_enable(virt_pipe->eof_irq, intr_type);
		dpu_interrupt_enable(virt_pipe->cfg_win_start_irq, intr_type);
		dpu_interrupt_enable(virt_pipe->dd_frame_done_irq, intr_type);
		dpu_interrupt_enable(virt_pipe->dd_overflow_irq, intr_type);
	} else {
		dpu_interrupt_enable(virt_pipe->wb1_done_irq, intr_type);
	}
}

static void dpu_virt_pipe_disable_irqs(struct dpu_virt_pipeline *virt_pipe)
{
	dpu_interrupt_disable(virt_pipe->cfg_rdy_irq);

	if (!virt_pipe->is_offline) {
		dpu_interrupt_disable(virt_pipe->vsync_irq);
		dpu_interrupt_disable(virt_pipe->vact_st_irq);
		dpu_interrupt_disable(virt_pipe->eof_irq);
		dpu_interrupt_disable(virt_pipe->cfg_win_start_irq);
		dpu_interrupt_disable(virt_pipe->dd_frame_done_irq);
		dpu_interrupt_disable(virt_pipe->dd_overflow_irq);
	} else {
		dpu_interrupt_disable(virt_pipe->wb1_done_irq);
	}
}

void dpu_virt_pipe_register_irqs(struct dpu_kms *dpu_kms,
		struct dpu_virt_pipeline *pipeline)
{
	struct dpu_intr_context *intr_ctx = dpu_kms->virt_ctrl.intr_ctx;

	/* common: cfg_rdy_clr for all pipes */
	pipeline->cfg_rdy_irq = dpu_interrupt_register(intr_ctx, "cfg_rdy_clr",
			virt_pipe_irq_cfg_rdy_handler, pipeline);

	/* online pipe IRQs */
	pipeline->vsync_irq = dpu_interrupt_register(intr_ctx, "vsync",
			virt_pipe_irq_vsync_handler, pipeline);
	pipeline->vact_st_irq = dpu_interrupt_register(intr_ctx, "vact_st",
			virt_pipe_irq_vact_st_handler, pipeline);
	pipeline->eof_irq = dpu_interrupt_register(intr_ctx, "eof",
			virt_pipe_irq_eof_handler, pipeline);
	pipeline->cfg_win_start_irq = dpu_interrupt_register(intr_ctx,
			"cfg_win_start",
			virt_pipe_irq_cfg_win_start_handler, pipeline);

#if IS_ENABLED(CONFIG_XRING_DRM_O3)
	pipeline->dd_frame_done_irq = dpu_interrupt_register(intr_ctx,
			"dd_frame_done",
			virt_pipe_irq_cfg_dd_frame_done_handler, pipeline);
	pipeline->dd_overflow_irq = dpu_interrupt_register(intr_ctx,
			"dd_overflow",
			virt_pipe_irq_cfg_dd_overflow_handler, pipeline);
#endif

	/* offline pipe IRQs */
	pipeline->wb0_done_irq = dpu_interrupt_register(intr_ctx, "wb0_done",
			virt_pipe_irq_wb_done, pipeline);
	pipeline->wb1_done_irq = dpu_interrupt_register(intr_ctx, "wb1_done",
			virt_pipe_irq_wb_done, pipeline);
}

void dpu_virt_pipe_update_irq_state(struct dpu_kms_module_param *param,
		bool before_cfg_done)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_intr_context *intr_ctx;
	enum dpu_intr_type intr_type;
	u32 type_u32;
	int ret;

	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;
	virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];

	if (new_state->active_changed) {
		if (new_state->active && before_cfg_done) {
			ret = dpu_intr_type_get(crtc, &type_u32);
			if (ret) {
				DPU_ERROR("failed to get intr type, ret %d\n", ret);
				return;
			}
			intr_type = (enum dpu_intr_type)type_u32;
			virt_pipe->intr_type = intr_type;

			dpu_virt_pipe_enable_irqs(virt_pipe, intr_type);
			dpu_exception_enable_irqs(intr_type, true);
			dpu_core_perf_enable_irqs(dpu_kms->core_perf, intr_type, true);
			dpu_crtc_flush_pending_event_irqs(crtc, intr_type);
			if (!virt_pipe->is_offline)
				dpu_interrupt_irq_enable(intr_ctx, crtc, true);
		} else if (!new_state->active && !before_cfg_done) {
			intr_type = virt_pipe->intr_type;

			if (!virt_pipe->is_offline)
				dpu_interrupt_irq_enable(intr_ctx, crtc, false);
			dpu_core_perf_enable_irqs(dpu_kms->core_perf, intr_type, false);
			dpu_virt_pipe_disable_irqs(virt_pipe);
			dpu_exception_enable_irqs(intr_type, false);
		}
	}

	if (virt_pipe->is_offline && before_cfg_done)
		dpu_interrupt_irq_enable(intr_ctx, crtc, true);
	else if (virt_pipe->is_offline && !before_cfg_done)
		dpu_interrupt_irq_enable(intr_ctx, crtc, false);
}

int dpu_handle_expect_present_time(struct dpu_kms_module_param *param)
{
	DPU_ATRACE_FUNC();
	struct dpu_crtc_state *dpu_crtc_state;
	uint64_t current_time_ns, target_time_ns, sleep_time_ns, sleep_time_us;

	dpu_crtc_state = to_dpu_crtc_state(param->new_state);
	if (!param->virt_pipe) {
		DPU_ERROR("invalid virt_pipe\n");
		return -EINVAL;
	}

	target_time_ns = dpu_crtc_state->expected_present_time;
	current_time_ns = ktime_to_ns(ktime_get());

	/* Check if target time is in the past */
	if (target_time_ns > current_time_ns) {
		sleep_time_ns = target_time_ns - current_time_ns;
	} else {
		sleep_time_ns = 0;
		DPU_DEBUG("target_time is in the past, skipping sleep\n");
		goto sleep_done;
	}

	/* Convert to microseconds for usleep_range */
	sleep_time_us = sleep_time_ns / NSEC_PER_USEC;
	usleep_range(sleep_time_us, sleep_time_us + 1);

sleep_done:
	trace_dpu_handle_expect_present_time(target_time_ns,
			current_time_ns, sleep_time_ns);

	return 0;
}

void dpu_virt_pipe_sw_start_dump(struct dpu_virt_pipeline *pipeline)
{
	if (!pipeline)
		return;

	DPU_INFO("pipe%d sw_start: frame_no=%u time=%lluus\n",
			pipeline->index,
			pipeline->sw_start_frame_no,
			ktime_to_us(pipeline->sw_start_time));
}
