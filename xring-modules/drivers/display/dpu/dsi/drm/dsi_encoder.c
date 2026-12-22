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

#include <drm/drm_atomic_helper.h>
#include <linux/backlight.h>

#include "dpu_cont_display.h"
#include "dsi_connector.h"
#include "dsi_encoder.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_flow_ctrl.h"
#include "dpu_obuf.h"
#include "dsi_panel_event_notifier.h"
#include "dsi_esd.h"
#include "dsi_mipi_freq.h"
#include "dpu_trace.h"
#include "dsi_deeplp11.h"

#ifdef MI_DISPLAY_MODIFY
#include "mi_dsi_display.h"
#include "mi_dsi_panel.h"
#endif

enum pack_data_format dsi_encoder_pack_fmt_get(struct drm_encoder *encoder)
{
	struct dsi_encoder *dsi_encoder;
	enum dsi_pixel_format dsi_format;

	if (!encoder) {
		DSI_ERROR("invalid parameter\n");
		return POSTPIPE_PACK_FMT_MAX;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_format = dsi_encoder->display->panel->panel_info.host_info.color_fmt;

	switch (dsi_format) {
	case DSI_FMT_RGB666:
		return POSTPIPE_PACK_FMT_RGB666;
	case DSI_FMT_RGB888:
		return POSTPIPE_PACK_FMT_RGB888;
	case DSI_FMT_RGB101010:
		return POSTPIPE_PACK_FMT_RGB101010;
	case DSI_FMT_DSC:
		return POSTPIPE_PACK_FMT_DSC_BYTE;
	case DSI_FMT_SPR888:
		return POSTPIPE_PACK_FMT_SPR888;
	case DSI_FMT_SPR101010:
		return POSTPIPE_PACK_FMT_SPR101010;
	default:
		DSI_ERROR("unsupported dsi_format: %d\n", dsi_format);
		return POSTPIPE_PACK_FMT_MAX;
	}
}

int dsi_encoder_tmg_mask_get(struct drm_encoder *encoder, u32 *tmg_mask)
{
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;

	if (WARN_ON(!encoder)) {
		DSI_ERROR("get invalid params\n");
		return -EINVAL;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	display = dsi_connector->display;
	*tmg_mask = display->display_info.tmg_mask;
	return 0;
}

/**
 * need_update_pu_area - check whether current partial update area need update
 * @connector: the pointer for drm_connector
 *
 */
static inline bool need_update_pu_area(struct drm_connector *connector,
		struct drm_atomic_state *state, struct dsi_display *display)
{
	struct drm_crtc_state *new_state;
	struct dpu_crtc_state *dpu_cstate;

	new_state = connector->state->crtc->state;
	dpu_cstate = to_dpu_crtc_state(new_state);
	if (!display->panel->panel_info.partial_update_enable)
		return false;

	if (!new_state->plane_mask && !dpu_cstate->solid_layer.count)
		return false;

	return is_pu_area_changed(new_state, state);
}

static inline bool need_panel_timing_switch(struct drm_crtc_state *crtc_state)
{
	if (is_dpu_platform_id_o3())
		return need_mode_switch(crtc_state) && !crtc_state->active_changed;
	else
		return need_mode_switch(crtc_state);
}

static void dsi_encoder_pre_commit(struct drm_atomic_state *state, void *data)
{
	struct drm_crtc_state *new_crtc_state = NULL;
	struct dsi_connector *dsi_connector;
	struct drm_encoder *encoder = data;
	struct drm_crtc_state *crtc_state;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;
	struct dpu_crtc_state *dpu_cstate;
	bool obufen_updated = false;
	u32 obufen;
	int ret = 0;
	int i;
#ifdef MI_DISPLAY_MODIFY
	static bool need_exit_doze_mode;
	struct mi_dsi_panel_cfg *mi_cfg;
#endif

	if (!encoder) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	display = dsi_connector->display;
	if (!dsi_connector->base.state || !dsi_connector->base.state->crtc) {
		DSI_WARN("crtc disconnected, skip pre_commit\n");
		WARN_ON(true);
		return;
	}
	crtc_state = dsi_connector->base.state->crtc->state;
	dsi_connector->has_cmdlist_cmd = false;
	new_crtc_state = drm_atomic_get_new_crtc_state(state, dsi_encoder->base.crtc);
	if (!new_crtc_state) {
		DSI_DEBUG("new crtc state is null\n");
		return;
	}

	if (!is_dsi_display(new_crtc_state))
		return;

	if (need_panel_timing_switch(crtc_state)) {
		ret = dsi_display_panel_timing_switch(display);
		if (ret)
			DSI_ERROR("failed to switch mode\n");
		dsi_connector->has_cmdlist_cmd = true;

		dsi_deeplp11_update(dsi_encoder, display->panel->panel_info.current_mode);
	}

	dpu_cstate = to_dpu_crtc_state(new_crtc_state);

	if (dpu_cstate->bl_changed) {
		ret = dsi_backlight_set(&display->backlight, dpu_cstate->bl_level,
				DSI_CMDLIST_WRITE);
		dpu_cstate->bl_changed = false;
		if (ret)
			DSI_ERROR("failed to set bl_level\n");
		dsi_connector->has_cmdlist_cmd = true;
	}

	if (need_update_pu_area(dsi_encoder->connector, state, display)) {
		dsi_connector_pu_area_update(dsi_connector, state);
		dsi_connector->has_cmdlist_cmd = true;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &display->panel->mi_panel.mi_cfg;
	if (mi_get_panel_id(mi_cfg->mi_panel_id) == O80_PANEL_PA ||
		mi_get_panel_id(mi_cfg->mi_panel_id) == O80_PANEL_PB) {
		if (need_exit_doze_mode) {
			dsi_panel_exit_lp_locked(display->panel, USE_CMDLIST);
			need_exit_doze_mode = false;
			dsi_connector->has_cmdlist_cmd = true;
		}

		if (display->need_exit_doze) {
			need_exit_doze_mode = true;
			display->need_exit_doze = false;
		}
	}
#endif

	display_for_each_active_port(i, display) {
		obufen = dpu_obuf_check_obufen(i, &obufen_updated);
		/* obufen = 0 only allowed to be updated in disp off cmt (encoder_disable) */
		if (obufen_updated && obufen != 0) {
			dpu_obuf_update_obufen_cmt(i, obufen_updated);
			dsi_display_obuf_init(display, i);
			dsi_display_line_buf_level_cfg(display, i);
		}
	}

	if (dsi_cmd_set_send_debug(display->cmd_send))
		dsi_connector->has_cmdlist_cmd = true;

	if (dsi_connector->has_cmdlist_cmd)
		DSI_DEBUG("has cmdlist cmd in this frame\n");

	if (dsi_cmd_mgr_is_enabled(display->cmd_mgr)) {
		ret = dsi_cmd_mgr_flush(display->cmd_mgr);
		if (ret)
			DSI_ERROR("failed to flush all cmd set, ret = %d\n", ret);
		dsi_cmd_mgr_quota_reset(display->cmd_mgr);
	}
}

static bool need_tmg_frame_update(struct dsi_encoder *dsi_encoder,
		struct drm_atomic_state *state)
{
	struct dsi_panel_info *panel_info;
	struct drm_crtc_state *crtc_state;
	struct dpu_crtc_state *dpu_cstate;

	crtc_state = dsi_encoder->base.crtc->state;
	dpu_cstate = to_dpu_crtc_state(crtc_state);

	if (need_mode_switch(crtc_state))
		return true;

	panel_info = dsi_panel_info_get(dsi_encoder->connector);

	if (!crtc_state->plane_mask && !dpu_cstate->solid_layer.count)
		return false;

	if ((panel_info && panel_info->partial_update_enable))
		if (is_pu_area_changed(crtc_state, state))
			return true;
	return false;
}

static void dsi_encoder_post_commit(struct drm_atomic_state *state, void *data)
{
	struct drm_crtc_state *new_crtc_state = NULL;
	struct dsi_connector_state *dsi_state;
	struct dsi_connector *dsi_connector;
	struct drm_encoder *encoder = data;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!encoder) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	dsi_state = to_dsi_connector_state(dsi_connector->base.state);
	display = dsi_connector->display;
	new_crtc_state = drm_atomic_get_new_crtc_state(state, dsi_encoder->base.crtc);
	if (!new_crtc_state) {
		DSI_DEBUG("new crtc state is null\n");
		return;
	}

	if (!is_dsi_display(new_crtc_state))
		return;

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_set_dimming_after_first_frame(display->panel, new_crtc_state);
#endif

	if (need_tmg_frame_update(dsi_encoder, state)) {
		dsi_display_tmg_cfg_update(display, DSI_CMDLIST_WRITE, true);
		display_for_each_active_port(i, display) {
			tmg = display->port[i].tmg;
			dsi_display_line_buf_level_cfg(display, i);
			ret = dsi_tmg_frame_update(tmg, &display->tmg_cfg);
			if (ret)
				DSI_ERROR("failed to update tmg-%d\n",
						display->port[i].dsi_id);
		}
	}
}

int __maybe_unused dsi_encoder_tmg_enable(struct dsi_encoder *dsi_encoder)
{
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!dsi_encoder) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display = dsi_encoder->display;
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_enable(tmg);
		if (ret) {
			DSI_ERROR("display%u failed to enable %d-th tmg\n",
					display->display_type, i);
			goto error;
		}
	}
error:
	return ret;
}

int dsi_encoder_tmg_doze_enable(struct dsi_encoder *dsi_encoder)
{
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!dsi_encoder) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display = dsi_encoder->display;
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_doze_enable(tmg);
		if (ret) {
			DSI_ERROR("display%u failed to enable %d-th tmg doze\n",
					display->display_type, i);
			goto error;
		}
	}
error:
	return ret;
}

static void dsi_encoder_vsync_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;

	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	dsi_video_read_back_vsync_irq_handler(dsi_encoder, handler->intr_id);
}

static void dsi_encoder_vact_st_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;

	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	dsi_video_read_back_vact_st_irq_handler(dsi_encoder, handler->intr_id);
}

static void dsi_encoder_eof_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;

	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	dsi_video_read_back_eof_irq_handler(dsi_encoder, handler->intr_id);
}

static void dsi_encoder_te_tout_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;
	struct dsi_display *display;

	display = dsi_encoder->display;
	DSI_WARN("TE timeout from display%u, intr_id %d\n",
			display->display_type, handler->intr_id);
	display->is_te_tout = true;
}

static void dsi_encoder_te_det_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	trace_dsi_irq_handler("te detect", intr_pipe->intr_type);
	DPU_ISR_DEBUG("TE detect from crtc%d, intr_id %d\n",
			drm_crtc_index(intr_pipe->crtc), handler->intr_id);
}

static void dsi_encoder_suspend_enter_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;
	struct dsi_display *display;

	display = dsi_encoder->display;
	mipi_dyn_freq = display->mipi_dyn_freq;

	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	atomic_set(&mipi_dyn_freq->tmg_state, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_ENTER);
	wake_up(&mipi_dyn_freq->dyn_freq_waitqueue);
}

static void dsi_encoder_suspend_exit_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;
	struct dsi_display *display;

	display = dsi_encoder->display;
	mipi_dyn_freq = display->mipi_dyn_freq;

	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	atomic_set(&mipi_dyn_freq->tmg_state, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_EXIT);
	wake_up(&mipi_dyn_freq->dyn_freq_waitqueue);
}

static void dsi_encoder_cmdlist_cmps_cfg_done_irq_handler(
		struct dpu_intr_pipe *intr_pipe, struct dpu_irq_handler *handler)
{
	struct dsi_encoder *dsi_encoder = handler->data;

	trace_dsi_irq_handler("cmdlist cmps cfg done", intr_pipe->intr_type);
	DPU_ISR_DEBUG("handler->intr_id is %d\n", handler->intr_id);

	if (!dsi_encoder->connector)
		return;

	dsi_cmdlist_cfg_rdy_clr_handler(to_dsi_connector(dsi_encoder->connector));
}

static void dsi_encoder_register_irqs(struct dsi_encoder *dsi_encoder,
		struct drm_device *drm_dev)
{
	struct dpu_intr_context *intr_ctx;
	struct dpu_kms *dpu_kms;

	dpu_kms = to_dpu_kms(drm_dev);
	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;

	dsi_encoder->vsync_irq = dpu_interrupt_register(intr_ctx, "vsync",
			dsi_encoder_vsync_irq_handler, dsi_encoder);
	dsi_encoder->vstart_irq = dpu_interrupt_register(intr_ctx, "vact_st",
			dsi_encoder_vact_st_irq_handler, dsi_encoder);
	dsi_encoder->eof_irq = dpu_interrupt_register(intr_ctx, "eof",
			dsi_encoder_eof_irq_handler, dsi_encoder);
	dsi_encoder->cmdlist_cmps0_cfg_done_irq = dpu_interrupt_register(intr_ctx,
			"cmdlist_composer0_cfg_done",
			dsi_encoder_cmdlist_cmps_cfg_done_irq_handler, dsi_encoder);

	dsi_encoder->te_tout_irq = dpu_interrupt_register(intr_ctx, "te_tout",
			dsi_encoder_te_tout_irq_handler, dsi_encoder);
	dsi_encoder->te_det_irq = dpu_interrupt_register(intr_ctx, "te_det",
			dsi_encoder_te_det_irq_handler, dsi_encoder);
	dsi_encoder->suspend_enter_irq = dpu_interrupt_register(intr_ctx,
			"frm_timing_suspend_enter",
			dsi_encoder_suspend_enter_irq_handler, dsi_encoder);
	dsi_encoder->suspend_exit_irq = dpu_interrupt_register(intr_ctx,
			"frm_timing_suspend_exit",
			dsi_encoder_suspend_exit_irq_handler, dsi_encoder);
	dsi_encoder->cmdlist_cmps1_cfg_done_irq = dpu_interrupt_register(intr_ctx,
			"cmdlist_composer1_cfg_done",
			dsi_encoder_cmdlist_cmps_cfg_done_irq_handler, dsi_encoder);
}

static void dsi_encoder_enable_irqs(struct dsi_encoder *dsi_encoder,
		struct drm_crtc *crtc, bool enable)
{
	enum dpu_intr_type intr_type;
	int ret;

	ret = dpu_intr_type_get(crtc, &intr_type);
	if (ret) {
		DPU_ERROR("failed to get intr type\n");
		return;
	}

	if (enable) {
		dpu_interrupt_enable(dsi_encoder->vsync_irq, intr_type);
		dpu_interrupt_enable(dsi_encoder->vstart_irq, intr_type);
		dpu_interrupt_enable(dsi_encoder->eof_irq, intr_type);

		if (intr_type == 0)
			dpu_interrupt_enable(dsi_encoder->cmdlist_cmps0_cfg_done_irq, intr_type);
		else if (intr_type == 1)
			dpu_interrupt_enable(dsi_encoder->cmdlist_cmps1_cfg_done_irq, intr_type);

		dpu_interrupt_enable(dsi_encoder->te_tout_irq, intr_type);
		dpu_interrupt_enable(dsi_encoder->te_det_irq, intr_type);
		dpu_interrupt_enable(dsi_encoder->suspend_enter_irq, intr_type);
		dpu_interrupt_enable(dsi_encoder->suspend_exit_irq, intr_type);
	} else {
		dpu_interrupt_disable(dsi_encoder->vsync_irq);
		dpu_interrupt_disable(dsi_encoder->vstart_irq);
		dpu_interrupt_disable(dsi_encoder->eof_irq);

		if (intr_type == 0)
			dpu_interrupt_disable(dsi_encoder->cmdlist_cmps0_cfg_done_irq);
		else if (intr_type == 1)
			dpu_interrupt_disable(dsi_encoder->cmdlist_cmps1_cfg_done_irq);

		dpu_interrupt_disable(dsi_encoder->te_tout_irq);
		dpu_interrupt_disable(dsi_encoder->te_det_irq);
		dpu_interrupt_disable(dsi_encoder->suspend_enter_irq);
		dpu_interrupt_disable(dsi_encoder->suspend_exit_irq);
	}
}

int dsi_encoder_status_dump(struct dsi_encoder *dsi_encoder)
{
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!dsi_encoder) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display = dsi_encoder->display;
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_status_dump(tmg);
		if (ret)
			DSI_ERROR("failed to dump %d-th tmg's status\n", i);

		ret = dsi_obuf_status_dump(tmg);
		if (ret)
			DSI_ERROR("failed to dump %d-th tmg's obuf status\n", i);

		ret = dsi_ctrl_status_dump(display->port[i].ctrl);
		if (ret)
			DSI_ERROR("failed to dump %d-th ctrl's status\n", i);
	}

	return ret;
}

static void dsi_encoder_enable(struct drm_encoder *encoder)
{
	struct dsi_connector *dsi_connector;
	struct dsi_connector_state *dsi_connector_state;
	struct drm_crtc_state *crtc_state;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;
	struct drm_crtc *crtc;

	if (!encoder) {
		DSI_ERROR("invalid parameters, %pK\n", encoder);
		return;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	crtc_state = encoder->crtc->state;
	crtc = dsi_encoder->connector->state->crtc;
	display = dsi_connector->display;
	dsi_connector_state = to_dsi_connector_state(display->connector->state);

	DSI_DEBUG("display%u active %d, active_changed %d, connectors_changed %d, mode_changed %d\n",
			display->display_type, crtc_state->active, crtc_state->active_changed,
			crtc_state->connectors_changed, crtc_state->mode_changed);
	if (crtc && (crtc->state->connectors_changed && !crtc->state->active_changed)) {
		DSI_DEBUG("connectors_changed, return\n");
		return;
	}

	dsi_encoder_enable_irqs(dsi_encoder, crtc, true);

	if (is_cont_display_enabled()) {
		DSI_INFO("display%u fastboot dsi already enabled\n", display->display_type);
		dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_UNBLANK, display->panel);
#ifdef MI_DISPLAY_MODIFY
		mi_dsi_display_read_panel_infos(display);
		mi_dsi_panel_enable(display->panel);
#endif

		dsi_esd_ctrl(display, true);
		dsi_cmd_cmdlist_node_list_init(display->cmd_send, crtc);
		dsi_deeplp11_init(dsi_encoder, DEEPLP11_TRIGGER_DSI_ENCODER);
		return;
	}

	if (crtc_state->active_changed && crtc_state->active) {
		dsi_cmd_cmdlist_node_list_init(display->cmd_send, crtc);
		dsi_deeplp11_init(dsi_encoder, DEEPLP11_TRIGGER_DSI_ENCODER);
	}
}

int dsi_encoder_tmg_disable(struct dsi_encoder *dsi_encoder)
{
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!dsi_encoder) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display = dsi_encoder->display;
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_disable(tmg);
		if (ret) {
			DSI_ERROR("display%u failed to disable %d-th tmg\n",
					display->display_type, i);
			goto error;
		}
	}

error:
	return ret;
}

static void dsi_encoder_disable(struct drm_encoder *encoder)
{
	struct dsi_connector *dsi_connector;
	struct drm_crtc_state *crtc_state;
	struct dsi_encoder *dsi_encoder;
	struct drm_crtc *crtc;

	if (!encoder) {
		DSI_ERROR("invalid parameters, %pK\n", encoder);
		return;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	crtc_state = encoder->crtc->state;
	crtc = dsi_encoder->connector->state->crtc;
	DSI_DEBUG("display%u active %d, active_changed %d, connectors_changed %d\n",
			dsi_connector->display->display_type, crtc_state->active, crtc_state->active_changed,
			crtc_state->connectors_changed);
	if (crtc && (crtc->state->connectors_changed && !crtc->state->active_changed)) {
		DSI_DEBUG("display%u connectors_changed, return\n", dsi_connector->display->display_type);
		return;
	}

	dsi_encoder_enable_irqs(dsi_encoder, encoder->crtc, false);

	if (crtc_state->active_changed && !crtc_state->active) {
		dsi_connector->sw_clr_fail_cnt = 0;
		dsi_connector->continous_succ_cnt = 0;
		dsi_cmd_cmdlist_node_list_deinit(dsi_connector->display->cmd_send);
		dsi_deeplp11_deinit(dsi_encoder, DEEPLP11_TRIGGER_DSI_ENCODER);
	}
}

void dsi_encoder_reset_panel_mode_to_preferred(struct drm_device *drm_dev)
{
	struct drm_connector *connector;
	struct dsi_connector *dsi_connector;

	connector = dsi_connector_get_for_type(drm_dev, DSI_DISPLAY_PRIMARY);
	if (IS_ERR(connector)) {
		DSI_ERROR("failed to get primary DSI connector\n");
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	if (dsi_connector->display && dsi_connector->display->panel) {
		struct dsi_panel *panel = dsi_connector->display->panel;

		if (!panel->panel_info.modes) {
			DSI_ERROR("no panel modes available\n");
			return;
		}

		dsi_panel_mode_update(panel, &panel->panel_info.modes[PREFERRED_MODE_INDEX]);
		DSI_INFO("reset current_mode to preferred mode %dx%dx%d\n",
			panel->panel_info.current_mode->timing.hdisplay,
			panel->panel_info.current_mode->timing.vdisplay,
			panel->panel_info.current_mode->timing.framerate);
	} else {
		DSI_ERROR("invalid display or panel pointer, display:%p, panel:%p\n",
			dsi_connector->display,
			dsi_connector->display ? dsi_connector->display->panel : NULL);
	}
}

static void dsi_encoder_mode_set(struct drm_encoder *encoder,
		struct drm_display_mode *mode,
		struct drm_display_mode *adjusted_mode)
{
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;
	int ret = 0;

	if (!encoder || !mode || !adjusted_mode) {
		DSI_ERROR("invalid parameters, %pK, %pK, %pK\n",
				encoder, mode, adjusted_mode);
		return;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_connector = to_dsi_connector(dsi_encoder->connector);
	display = dsi_connector->display;
	/* update panel current mode */
	ret = dsi_display_mode_set(display, mode, adjusted_mode);
	if (ret)
		DSI_ERROR("display%u failed to set current mode\n", display->display_type);
}

static int dsi_encoder_check_roi(struct dsi_encoder *dsi_encoder,
		struct dpu_crtc_state *dpu_cstate,
		struct dsi_connector_state *dsi_state)
{
	/* TODO: check roi <= crtc size in here */

	/* TODO: check roi alignment with panel in here */
	return 0;
}

static int dsi_encoder_atomic_check(struct drm_encoder *encoder,
		struct drm_crtc_state *crtc_state,
		struct drm_connector_state *conn_state)
{
	struct dsi_connector_state *dsi_state;
	struct dsi_encoder *dsi_encoder;
	struct dpu_crtc_state *dpu_cstate;
	int ret;

	if (!encoder || !crtc_state || !conn_state) {
		DSI_ERROR("invalid parameters, %pK, %pK, %pK\n",
				encoder, crtc_state, conn_state);
		return -EINVAL;
	}

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	dsi_state = to_dsi_connector_state(conn_state);
	dsi_encoder = to_dsi_encoder(encoder);

	ret = dsi_encoder_check_roi(dsi_encoder, dpu_cstate, dsi_state);
	if (ret) {
		DSI_ERROR("failed to check roi\n");
		return -EINVAL;
	}

	return 0;
}

static const struct drm_encoder_helper_funcs dsi_encoder_helper_funcs = {
	.enable = dsi_encoder_enable,
	.disable = dsi_encoder_disable,
	.mode_set = dsi_encoder_mode_set,
	.atomic_check = dsi_encoder_atomic_check,
};

static const struct drm_encoder_funcs dsi_encoder_funcs = {
	.destroy = dsi_encoder_destroy,
};

struct drm_encoder *dsi_encoder_create(struct drm_device *drm_dev,
		struct dsi_display *display)
{
	struct dsi_encoder *dsi_encoder;
	int ret;

	dsi_encoder = kzalloc(sizeof(struct dsi_encoder), GFP_KERNEL);
	if (!dsi_encoder)
		return ERR_PTR(-ENOMEM);

	dsi_encoder->base.possible_crtcs = BIT(MAX_CRTC_COUNT) - 1;

	ret = drm_encoder_init(drm_dev, &dsi_encoder->base,
			&dsi_encoder_funcs,
			DRM_MODE_ENCODER_DSI, NULL);
	if (ret) {
		DSI_ERROR("failed to init dsi drm encoder\n");
		goto error;
	}

	drm_encoder_helper_add(&dsi_encoder->base,
			&dsi_encoder_helper_funcs);

	ret = dpu_kms_pre_commit_cb_register(drm_dev,
			&dsi_encoder_pre_commit, &dsi_encoder->base);
	if (ret) {
		DSI_ERROR("failed to register pre-commit cb\n");
		goto pre_cb_fail;
	}

	ret = dpu_kms_post_commit_cb_register(drm_dev,
			&dsi_encoder_post_commit, &dsi_encoder->base);
	if (ret) {
		DSI_ERROR("failed to register post-commit cb\n");
		goto post_cb_fail;
	}

	dsi_encoder->display = display;

	/* Static registration of dsi_encoder IRQ handlers (no HW access) */
	dsi_encoder_register_irqs(dsi_encoder, drm_dev);

	return &dsi_encoder->base;

post_cb_fail:
	dpu_kms_pre_commit_cb_unregister(drm_dev, &dsi_encoder_pre_commit);
pre_cb_fail:
	drm_encoder_cleanup(&dsi_encoder->base);
error:
	kfree(dsi_encoder);
	return ERR_PTR(ret);
}

void dsi_encoder_destroy(struct drm_encoder *drm_encoder)
{
	struct dsi_encoder *dsi_encoder;

	if (!drm_encoder) {
		DSI_ERROR("invalid parameters, %pK\n", drm_encoder);
		return;
	}

	dsi_encoder = to_dsi_encoder(drm_encoder);
	DSI_DEBUG("display%u dsi encoder destroy\n",
			dsi_encoder->display ? dsi_encoder->display->display_type : 0xff);

	/* the tmg object will destroy with the dsi_display object */
	drm_encoder_cleanup(drm_encoder);

	kfree(dsi_encoder);
}
