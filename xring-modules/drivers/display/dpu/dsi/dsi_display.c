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

#include <linux/component.h>
#include <linux/backlight.h>
#include <linux/module.h>
#include <linux/irq.h>
#include <linux/of.h>
#include <linux/version.h>

#include "dsi_panel_event_notifier.h"
#include "dpu_cont_display.h"
#include "dpu_module_drv.h"
#include "dsi_connector.h"
#include "dsi_encoder.h"
#include "dsi_display.h"
#include "dsi_power.h"
#include "dsi_host.h"
#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_drv.h"
#include "dpu_flow_ctrl.h"
#include "dpu_obuf.h"
#include "dpu_power_mgr.h"
#include "dsi_power.h"
#include "dpu_trace.h"
#include "dpu_fence_core.h"
#include "dpu_power_helper.h"
#include "dpu_virt_pipe.h"
#include "dsi_esd.h"
#include "dsi_mipi_freq.h"
#include "dsi_hw_ctrl.h"
#include "et5907mv-regulator.h"
#include "dpu_dts_desc.h"
#include "dpu_cmdlist.h"
#include "dpu_crtc.h"
#include "dpu_module_drv.h"
#include "dsi_deeplp11.h"

#ifdef MI_DISPLAY_MODIFY
#include "mi_dsi_display.h"
#endif

/* MIPI DCS standard command: Get Power Mode */
#define PANEL_POWER_MODE_REG 0x0A

#ifndef DSI_DISPLAY_DRV_NAME
#define DSI_DISPLAY_DRV_NAME "xring_dsi_display"
#endif

#define DSI_ESD_DISABLE_PERIOD 10000
#define TMG_CMD_WAIT_TIMEOUT_NS 50000000
#define LOCKDOWN_INFO_LEN 8

static struct dsi_display *disp_slots[DSI_DISPLAY_MAX];
static int g_dsi_connected_display_count;

/* control the low-power features of the DSI controller */
uint32_t g_dsi_ctrl_lp_mask = DSI_CTRL_LP_PHY_PCLK_DIS | DSI_CTRL_LP_DOZE_EN;

struct dsi_display_power_state {
	bool panel_need_enable;
	bool panel_need_disable;
	bool dsi_tmg_need_init;
	bool dsi_tmg_need_deinit;
	bool panel_need_enter_doze;
	bool panel_need_exit_doze;
	bool panel_need_enter_doze_suspend;
};

struct dsi_power_state_map {
	uint32_t current_power_mode;
	uint32_t new_power_mode;
	struct dsi_display_power_state state;
};

struct dsi_power_state_map g_dsi_power_state_map[] = {
	/* current_power_mode           new_power_mode               panelEn panelDis  tmgEn  tmgDis  enDoze  exDoze  enDozeSuspend*/
	{DPU_POWER_MODE_ON,           DPU_POWER_MODE_DOZE,            {false,  false,  false,  false,  true,   false,  false}},
	{DPU_POWER_MODE_ON,           DPU_POWER_MODE_OFF,             {false,  true,   false,  true,   false,  false,  false}},
	{DPU_POWER_MODE_DOZE,         DPU_POWER_MODE_ON,              {false,  false,  false,  false,  false,  true,   false}},
	{DPU_POWER_MODE_DOZE, DPU_POWER_MODE_DOZE_SUSPEND,            {false,  false,  false,  true,   false,  false,  true }},
	{DPU_POWER_MODE_DOZE,         DPU_POWER_MODE_OFF,             {false,  true,   false,  true,   false,  false,  false}},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_ON,              {false,  false,  true,   false,  false,  true,   false}},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_DOZE,            {false,  false,  true,   false,  false,  false,  false}},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_OFF,             {false,  true,   false,  false,  false,  false,  false}},
	{DPU_POWER_MODE_OFF,          DPU_POWER_MODE_ON,              {true,   false,  true,   false,  false,  false,  false}},
	{DPU_POWER_MODE_OFF,          DPU_POWER_MODE_DOZE,            {true,   false,  true,   false,  true,   false,  false}},
};

static void dsi_display_power_state_dump(struct dsi_display *display,
		struct dsi_display_power_state *state)
{
	if (!display || !state)
		return;

	DSI_DEBUG("display(%u) panel_enable       = %d\n", display->display_type, state->panel_need_enable);
	DSI_DEBUG("display(%u) panel_disable      = %d\n", display->display_type, state->panel_need_disable);
	DSI_DEBUG("display(%u) dsi_tmg_init       = %d\n", display->display_type, state->dsi_tmg_need_init);
	DSI_DEBUG("display(%u) dsi_tmg_deinit     = %d\n", display->display_type, state->dsi_tmg_need_deinit);
	DSI_DEBUG("display(%u) enter_doze         = %d\n", display->display_type, state->panel_need_enter_doze);
	DSI_DEBUG("display(%u) exit_doze          = %d\n", display->display_type, state->panel_need_exit_doze);
	DSI_DEBUG("display(%u) enter_doze_suspend = %d\n", display->display_type, state->panel_need_enter_doze_suspend);
}

static struct dsi_display_power_state *dsi_display_power_state_get(
		uint32_t current_power_mode,
		uint32_t new_power_mode)
{
	uint32_t size = ARRAY_SIZE(g_dsi_power_state_map);
	int i = 0;

	for (i = 0; i < size; i++) {
		if (g_dsi_power_state_map[i].current_power_mode == current_power_mode &&
			g_dsi_power_state_map[i].new_power_mode == new_power_mode)
			return &g_dsi_power_state_map[i].state;
	}

	return NULL;
}

static inline bool dsi_diplay_power_process_need_skip(struct dsi_display *display)
{
	struct drm_connector_state *conn_state;

	if (!is_cont_display_enabled())
		return false;

	conn_state = display->connector->state;
	if (conn_state->crtc && conn_state->crtc->state->active_changed &&
			conn_state->crtc->state->active)
		return true;

	return false;
}

int dsi_display_ulps_ctrl(struct dsi_display *display,
		u8 ulps_enable, u8 transfer_type, s64 node_id)
{
	struct dsi_ctrl_cfg ctrl_cfg = {0};
	struct dsi_ctrl *ctrl;
	int ret = 0;
	int i;

	if (!display) {
		DSI_ERROR("invalid display parameters\n");
		return -EINVAL;
	}

	dsi_display_ctrl_cfg_get(display, &ctrl_cfg);

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ctrl_cfg.cmdlist_flag = (transfer_type == USE_CMDLIST) ?
				CMDLIST_WRITE : DIRECT_WRITE;
		ctrl_cfg.cmdlist_node_id = node_id;
		if (ulps_enable)
			ret = dsi_ctrl_ulps_enter(ctrl, &ctrl_cfg);
		else
			ret = dsi_ctrl_ulps_exit(ctrl, &ctrl_cfg);
		if (ret)
			DSI_ERROR("dsi ctrl-%d ulps enter or exit failed\n", i);
	}

	DSI_DEBUG("dsi %s ulps by %s\n",
			ulps_enable ? "enter" : "exit",
			transfer_type == USE_CPU ? "cpu" : "cmdlist");

	return ret;
}

int dsi_display_check_ulps_state(struct dsi_display *display, bool enter)
{
	struct dsi_ctrl *ctrl;
	int ret = 0;
	int i;

	if (!display) {
		DSI_ERROR("invalid display parameters\n");
		return -EINVAL;
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = dsi_ctrl_check_ulps_state(ctrl, enter);
		DSI_INFO("dsi-%d check %s ulps state, ret=%d",
				i, enter ? "enter" : "exit", ret);
	}

	return ret;
}

int dsi_display_at_once_update(struct dsi_display *display)
{
	struct dsi_tmg *tmg;
	int ret, i;

	if (unlikely(!display)) {
		DSI_ERROR("invalid display %pK\n", display);
		return -EINVAL;
	}

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_at_once_update(tmg, &display->tmg_cfg);
		if (ret) {
			DSI_ERROR("failed to update at once config\n");
			return ret;
		}
	}

	return 0;
}

void __maybe_unused dsi_display_status_dump(struct drm_crtc_state *crtc_state)
{
	struct drm_connector *connector;
	struct dsi_connector *dsi_connector;
	u32 mask;
	struct dsi_tmg *tmg;
	int i;

	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			display_for_each_active_port(i, dsi_connector->display) {
				tmg = dsi_connector->display->port[i].tmg;
				dsi_tmg_status_dump(tmg);
			}
		}
	}
}

bool dsi_display_tmg_status_check(struct drm_crtc_state *crtc_state)
{
	struct drm_connector *connector;
	struct dsi_connector *dsi_connector;
	struct dsi_tmg *tmg;
	bool ret = false;
	u32 mask;
	int i;

	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			display_for_each_active_port(i, dsi_connector->display) {
				tmg = dsi_connector->display->port[i].tmg;
				ret = dsi_tmg_debug_v_check(tmg);
			}
		}
	}

	return ret;
}

int dsi_display_ctrl_deinit(struct dsi_display *display)
{
	int i;
	int ret = 0;
	struct dsi_ctrl *ctrl;

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = dsi_ctrl_hw_deinit(ctrl);
		if (ret)
			DSI_ERROR("dsi ctrl-%d hw deinit failled\n", i);
		else
			DSI_DEBUG("dsi ctrl-%d hw deinit success\n", i);
	}
	return ret;
}

int dsi_display_ctrl_init(struct dsi_display *display)
{
	struct dsi_ctrl_cfg ctrl_cfg = {0};
	struct dsi_panel *panel;
	int ret = 0;
	int i;

	if (unlikely(!display)) {
		DSI_ERROR("get invalid paramerters\n");
		return -EINVAL;
	}

	dsi_display_ctrl_cfg_get(display, &ctrl_cfg);
	display_for_each_active_port(i, display) {
		ret = dsi_ctrl_hw_init(display->port[i].ctrl, &ctrl_cfg);
		if (ret) {
			DSI_ERROR("dsi ctrl-%d hw init failled\n", i);
			goto exit;
		}
	}

	panel = display->panel;
	if (panel->panel_need_reset) {
		panel->panel_need_reset = false;
		if (dsi_panel_is_reset_after_lp11(panel)) {
			ret = dsi_panel_reset(panel);
			if (ret) {
				DSI_ERROR("failed to reset panel\n");
				goto exit;
			}
#ifdef MI_DISPLAY_MODIFY
			if (panel->mi_panel.mi_cfg.is_tddi_flag &&
				panel->mi_panel.mi_cfg.tddi_doubleclick_flag) {
				ret = dsi_panel_reset(panel);
				if (ret) {
					DSI_ERROR("failed to reset mi panel\n");
					goto exit;
				}
			}
#endif
			ret = dsi_panel_post_power_control_after_reset(panel, true);
			if (ret) {
				DSI_ERROR("failed to post power on panel\n");
				goto exit;
			}
#ifdef MI_DISPLAY_MODIFY
			if (panel->mi_panel.mi_cfg.is_tddi_flag &&
					panel->mi_panel.mi_cfg.tddi_doubleclick_flag &&
					panel->mi_panel.mi_cfg.mi_display_gesture_cb != NULL) {
				panel->mi_panel.mi_cfg.mi_display_gesture_cb();
				DSI_INFO("mi_display_gesture_cb call\n");
			}
#endif
		}
		DSI_DEBUG("success reset dsi display-%d panel", display->display_type);
	}

	/* Auto calculation */
	display_for_each_active_port(i, display) {
		ret = dsi_ctrl_hw_wait_ready(display->port[i].ctrl, &ctrl_cfg);
		if (ret) {
			DSI_ERROR("dsi ctrl-%d hw wait ready failled\n", i);
			goto exit;
		}
	}

	DSI_DEBUG("success init dsi display-%d ctrl\n", display->display_type);
	return 0;

exit:
	if (ret)
		DSI_ERROR("failed init dsi display-%d ctrl\n", display->display_type);
	return ret;
}

const char *dsi_display_type_name_get(struct dsi_display *display)
{
	if (unlikely(!display))
		return "Unknown";
	return dis_display_type_to_str(display->display_type);
}

inline void dsi_display_lock(struct dsi_display *display)
{
	static int count;

	DSI_DEBUG("request display lock %d\n", count);
	mutex_lock(&display->display_lock);
	count++;
}

inline void dsi_display_unlock(struct dsi_display *display)
{
	static int count;

	DSI_DEBUG("release display lock %d\n", count);
	mutex_unlock(&display->display_lock);
	count++;
}

struct dsi_display *dsi_display_get(u8 index)
{
	if (index >= DSI_DISPLAY_MAX)
		return NULL;

	return disp_slots[index];
}

int dsi_connected_display_count_get(void)
{
	return g_dsi_connected_display_count;
}

static int dsi_display_post_init(struct dpu_iomem *dpu_mem)
{
	struct dsi_display *display;
	struct dsi_ctrl *ctrl;
	struct dsi_tmg *tmg;
	int i, j;

	if (!dpu_mem) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	for (i = 0; i < DSI_DISPLAY_MAX; i++) {
		display = dsi_display_get(i);
		if (IS_ERR_OR_NULL(display))
			continue;

		display_for_each_port(j, display) {
			tmg = display->port[j].tmg;
			ctrl = display->port[j].ctrl;
			tmg->tmg_hw.hw_blk.iomem_base = dpu_mem->base;
			tmg->tmg_hw.hw_blk.base_addr = dpu_mem->addr;
			tmg->tmg_hw.obuf_hw_blk.iomem_base = dpu_mem->base;
			tmg->tmg_hw.obuf_hw_blk.base_addr = dpu_mem->addr;
			ctrl->ctrl_hw.dctrl_blk.iomem_base = dpu_mem->base;
			ctrl->ctrl_hw.dctrl_blk.base_addr = dpu_mem->addr;
			ctrl->ctrl_hw.dsctrl_blk.iomem_base = dpu_mem->base;
			ctrl->ctrl_hw.dsctrl_blk.base_addr = dpu_mem->addr;
			ctrl->ctrl_hw.dpu_phy_blk.iomem_base = dpu_mem->base;
			ctrl->ctrl_hw.dpu_phy_blk.base_addr = dpu_mem->addr;
		}

		DSI_INFO("post init display-%d success\n", i);
	}

	return 0;
}

char *get_dpu_power_mode_name(int power_mode)
{
	switch (power_mode) {
	case DPU_POWER_MODE_ON:
		return "On";
	case DPU_POWER_MODE_DOZE:
		return "Doze";
	case DPU_POWER_MODE_DOZE_SUSPEND:
		return "Suspend";
	case DPU_POWER_MODE_OFF:
		return "Off";
	default:
		return "Unknown";
	}
}

static int dsi_display_tmg_cmd_vrr_cfg_updte(struct dsi_panel_info *panel_info,
		struct dsi_tmg_cfg *tmg_cfg)
{
	struct dsi_panel_mode *cur_mode = panel_info->current_mode;
	struct vrr_cmd_parms *vrr_cmd;
	int ret = 0;
	int i;

	tmg_cfg->vrr_en = cur_mode->vrr_type == DSI_VRR_NONE ? false : true;
	if (unlikely(!tmg_cfg->vrr_en))
		return 0;

	/**
	 * If you dynamically switch the TMG config window mode,
	 * having both mi_sync and vrr enabled can mess up the TMG,
	 * it'll lost the vact start and eof interrupt.
	 */
	if (cur_mode->mi_sync_en) {
		tmg_cfg->vrr_en = false;
		DSI_DEBUG("disable vrr_en when mi sync is enabled\n");
	}

	vrr_cmd = &tmg_cfg->vrr_cmd;
	vrr_cmd->cmd_man_mode = 0;
	vrr_cmd->cmd_auto_en = 0;
	vrr_cmd->base_vfp = panel_info->max_fps_mode->timing.vfp > cur_mode->timing.vfp ?
			cur_mode->timing.vfp : panel_info->max_fps_mode->timing.vfp;
	if (panel_info->max_fps_mode->timing.vfp > cur_mode->timing.vfp)
		DSI_WARN("max fps mode vfp(%d) > cur mode vfp(%d)\n",
				panel_info->max_fps_mode->timing.vfp,
				cur_mode->timing.vfp);

	vrr_cmd->te_mode = cur_mode->te_mode;
	vrr_cmd->ddic_em_en = cur_mode->ddic_em_en;
	if (vrr_cmd->ddic_em_en) {
		vrr_cmd->cmd_act_skip_em_num = cur_mode->act_skip_em_num;
		vrr_cmd->cmd_blk_skip_em_num = cur_mode->blk_skip_em_num;
	} else {
		vrr_cmd->cmd_act_skip_em_num = 0;
		vrr_cmd->cmd_blk_skip_em_num = 0;
	}

	switch (cur_mode->vrr_type) {
	case DSI_VRR_LONG_V:
		vrr_cmd->cmd_skip_te_next = 0;
		if (cur_mode->te_mode == DSI_TE_MODE_4)
			vrr_cmd->cmd_skip_te_next = cur_mode->skip_frame_num;
		tmg_cfg->vrr_mode = TMG_VRR_LONG_V_MODE;
		break;
	case DSI_VRR_LONG_H:
		vrr_cmd->cmd_skip_te_next = 0;
		tmg_cfg->vrr_mode = TMG_VRR_LONG_H_MODE;
		break;
	case DSI_VRR_SKIP_FRAME:
		vrr_cmd->cmd_skip_te_next = cur_mode->skip_frame_num;
		tmg_cfg->vrr_mode = TMG_VRR_SKIP_FRAME_MODE;
		break;
	default:
		DSI_ERROR("unsupported vrr type %d\n", cur_mode->vrr_type);
		ret = -ENOTSUPP;
		break;
	}

	vrr_cmd->mi_sync_en = cur_mode->mi_sync_en;
	vrr_cmd->ms_cwu_tout_thre = cur_mode->ms_cwu_tout_thre;
	vrr_cmd->dimming_en = cur_mode->dimming_en;
	vrr_cmd->dimming_seq_num = cur_mode->dimming_seq_num;
	for (i = 0; i < vrr_cmd->dimming_seq_num; i++) {
		vrr_cmd->dimming_repeat_times[i] = cur_mode->dimming_repeat_times[i];
		vrr_cmd->dimming_tout_thre[i] = cur_mode->dimming_tout_thre[i];
	}

	return ret;
}

static int dsi_display_tmg_vid_vrr_cfg_updte(struct dsi_panel_info *panel_info,
		struct dsi_tmg_cfg *tmg_cfg)
{
	struct dsi_panel_mode *cur_mode = panel_info->current_mode;
	int ret = 0;

	tmg_cfg->vrr_en = cur_mode->vrr_type == DSI_VRR_NONE ? false : true;
	if (unlikely(!tmg_cfg->vrr_en))
		return 0;

	switch (cur_mode->vrr_type) {
	case DSI_VRR_LONG_V:
		tmg_cfg->vrr_vid.video_skip_frame_num = 0;
		tmg_cfg->vrr_mode = TMG_VRR_LONG_V_MODE;
		break;
	case DSI_VRR_SKIP_FRAME:
		tmg_cfg->vrr_vid.video_skip_frame_num = cur_mode->skip_frame_num;
		tmg_cfg->vrr_mode = TMG_VRR_SKIP_FRAME_MODE;
		break;
	case DSI_VRR_LONG_H:
		tmg_cfg->vrr_vid.video_skip_frame_num = 0;
		tmg_cfg->vrr_mode = TMG_VRR_LONG_H_MODE;
		break;
	default:
		DSI_ERROR("unsupported vrr type %d\n", cur_mode->vrr_type);
		ret = -ENOTSUPP;
		break;
	}

	return ret;
}

static void dsi_display_tmg_timing_cfg_update(struct dsi_tmg_cfg *tmg_cfg,
		struct dsi_panel_info *panel_info)
{
	struct dsi_panel_timing *panel_timing;
	struct dsi_sync_timing *tmg_timing;

	/* the tmg has 4 base timing use base 0 by default */
	tmg_cfg->current_base = 0;
	panel_timing = panel_info->current_mode->cur_timing;
	tmg_timing = &tmg_cfg->base.base0;
	tmg_timing->hsa = panel_timing->hpw;
	tmg_timing->hbp = panel_timing->hbp;
	tmg_timing->hfp = panel_timing->hfp;
	tmg_timing->hact = panel_timing->hdisplay;
	tmg_timing->htotal = panel_timing->hdisplay + panel_timing->hfp + panel_timing->hbp + panel_timing->hpw;
	tmg_timing->vsa = panel_timing->vpw;
	tmg_timing->vbp = panel_timing->vbp;
	tmg_timing->vfp = panel_timing->vfp;
	tmg_timing->vact = panel_timing->vdisplay;
	tmg_timing->ext_vfp = panel_timing->ext_vfp;
	tmg_timing->hsync_mask = panel_timing->hsync_mask;
	tmg_timing->vtotal = panel_timing->vdisplay + panel_timing->vfp + panel_timing->vbp + panel_timing->vpw;

	if (panel_info->current_mode->vrr_type == DSI_VRR_SKIP_FRAME)
		tmg_cfg->fps_base = panel_timing->te_rate;
	else
		tmg_cfg->fps_base = panel_timing->framerate;

	tmg_cfg->fps_update = panel_timing->framerate;
	tmg_cfg->ipi_hs_mask.mask_start =
			tmg_timing->vsa + tmg_timing->vbp + tmg_timing->vfp + tmg_timing->vact - tmg_timing->hsync_mask;
	tmg_cfg->ipi_hs_mask.mask_num = tmg_timing->hsync_mask;
}

static void dsi_display_tmg_vrr_cfg_dump(struct dsi_tmg_cfg *tmg_cfg)
{
	int i;
	struct vrr_cmd_parms *vrr_cmd;
	struct vrr_vid_parms *vrr_vid;

	DSI_DEBUG("vrr_en: %d\n", tmg_cfg->vrr_en);

	DSI_DEBUG("%s vrr_mode: %s\n",
			dsi_ctrl_mode_name_get(tmg_cfg->tmg_mode),
			dsi_vrr_type_name_get(tmg_cfg->vrr_mode));

	if (tmg_cfg->tmg_mode == DSI_VIDEO_MODE) {
		vrr_vid = &tmg_cfg->vrr_vid;

		DSI_DEBUG("video_em_unit_num: %d\n",
				vrr_vid->video_em_unit_num);
		DSI_DEBUG("video_sync_opt: %d\n",
				vrr_vid->video_sync_opt);
		DSI_DEBUG("video_em_next_num: %d\n",
				vrr_vid->video_em_next_num);
		DSI_DEBUG("video_skip_frame_num: %d\n",
				vrr_vid->video_skip_frame_num);
		DSI_DEBUG("video_frame_em_num: %d\n",
				vrr_vid->video_frame_em_num);
		DSI_DEBUG("video_det_te_en: %d\n",
				vrr_vid->video_det_te_en);
	} else {
		vrr_cmd = &tmg_cfg->vrr_cmd;
		DSI_DEBUG("te_mode: %s\n", dsi_panel_te_mode_name_get(vrr_cmd->te_mode));
		DSI_DEBUG("cmd_skip_te_next: %d, base_vfp: %d\n",
				vrr_cmd->cmd_skip_te_next, vrr_cmd->base_vfp);
		DSI_DEBUG("cmd_man_mode: %d, cmd_auto_en: %d\n",
				vrr_cmd->cmd_man_mode,
				vrr_cmd->cmd_auto_en);

		DSI_DEBUG("ddic_em_en: %d, act_skip_em_num: %d, blk_skip_em_num: %d\n",
				vrr_cmd->ddic_em_en,
				vrr_cmd->cmd_act_skip_em_num,
				vrr_cmd->cmd_blk_skip_em_num);

		DSI_DEBUG("mi_sync_en: %d, ms_cwu_tout_thre: %d\n",
				vrr_cmd->mi_sync_en,
				vrr_cmd->ms_cwu_tout_thre);

		DSI_DEBUG("dimming_en: %d, seq_num: %d",
				vrr_cmd->dimming_en, vrr_cmd->dimming_seq_num);
		if (vrr_cmd->dimming_en) {
			for (i = 0; i < vrr_cmd->dimming_seq_num; i++)
				DSI_DEBUG("seq %d repeat_times %d tout_thre %d",
						i, vrr_cmd->dimming_repeat_times[i],
						vrr_cmd->dimming_tout_thre[i]);
		}
	}

	DSI_DEBUG("at_once: %d\n", tmg_cfg->at_once);
}

static void dsi_display_tmg_config_window_update(struct dsi_panel_info *panel_info,
		struct dsi_tmg_cfg *tmg_cfg)
{
	struct dsi_panel_mode *cur_mode = panel_info->current_mode;

	/**
	 * the te mode 3 and te mode 4 only support cwu mode
	 * te mode 0/1/2 only support normal mode
	 */
	if ((cur_mode->te_mode != DSI_TE_MODE_3) &&
			(cur_mode->te_mode != DSI_TE_MODE_4) &&
			(cur_mode->cfg_window_mode != DSI_CFG_WINDOW_NORMAL)) {
		DSI_ERROR("%s is not supported in %s\n",
				dsi_cfg_window_mode_name_get(cur_mode->cfg_window_mode),
				dsi_panel_te_mode_name_get(cur_mode->te_mode));
		return;
	}

	tmg_cfg->cfg_window_mode = cur_mode->cfg_window_mode;
	if (tmg_cfg->cfg_window_mode == DSI_CFG_WINDOW_NORMAL)
		return;

	tmg_cfg->cwu_unit = cur_mode->cwu_unit;
	tmg_cfg->base_cwu_num = cur_mode->base_cwu_num;
}

int dsi_display_tmg_cfg_update(struct dsi_display *display,
		u8 transfer_type, bool is_frame_update)
{
	struct dsi_panel_info *panel_info;
	struct dsi_tmg_cfg *tmg_cfg;
	int ret = 0;

	if (unlikely(!display)) {
		DSI_ERROR("get invalid display %pK\n", display);
		return -EINVAL;
	}

	/* update the tmg config for next frame */
	tmg_cfg = &display->tmg_cfg;
	tmg_cfg->is_frame_update = is_frame_update;
	panel_info = &display->panel->panel_info;

	/* only for the cmd panel, the TMG can wait for data to prevent underflow. */
	if (tmg_cfg->tmg_mode == DSI_CMD_MODE) {
		tmg_cfg->cmd_wait_data_en = g_cmd_wait_data_en;
		tmg_cfg->cmd_wait_data_tout_ns = TMG_CMD_WAIT_TIMEOUT_NS;
	}

	/* update timing cfg */
	dsi_display_tmg_timing_cfg_update(tmg_cfg, panel_info);

	/* update cfg by cmdlist or cpu */
	tmg_cfg->cmdlist_flag = (transfer_type == USE_CMDLIST) ?
			CMDLIST_WRITE : DIRECT_WRITE;

	/* update vrr config */
	if (tmg_cfg->tmg_mode == DSI_VIDEO_MODE) {
		ret = dsi_display_tmg_vid_vrr_cfg_updte(panel_info, tmg_cfg);
		if (ret)
			DSI_ERROR("failed to update tmg video vrr config\n");
	} else {
		ret = dsi_display_tmg_cmd_vrr_cfg_updte(panel_info, tmg_cfg);
		if (ret)
			DSI_ERROR("failed to update tmg cmd vrr config\n");
	}

	/* update tmg config window mode */
	dsi_display_tmg_config_window_update(panel_info, tmg_cfg);

	dsi_display_tmg_cfg_dump(tmg_cfg);
	return ret;
}

int dsi_display_panel_timing_switch(struct dsi_display *display)
{
	struct dsi_panel_info *panel_info;
	int ret;

	panel_info = &display->panel->panel_info;

	if (unlikely(!panel_info->current_mode)) {
		DSI_ERROR("display%u get invalid current mode\n", display->display_type);
		return -EINVAL;
	}

	ret = dsi_panel_timing_switch(display->panel);
	if (ret) {
		DSI_ERROR("display%u failed to switch panel timing\n", display->display_type);
		return ret;
	}

	ret = dsi_panel_post_timing_switch(display->panel);
	if (ret) {
		DSI_ERROR("display%u failed to post switch panel timing\n", display->display_type);
		return ret;
	}

	return 0;
}

static void dsi_display_info_init(struct dsi_display *display,
		struct dsi_display_info *info)
{
	struct dsi_panel_info *panel_info;

	panel_info = &display->panel->panel_info;

	info->dsc_en = panel_info->host_info.dsc_parms.dsc_en;
	info->spr_en = panel_info->host_info.spr_pack_format;
	info->is_dual_port = panel_info->host_info.sbs_en;
	info->dsi_id = display->port[0].enabled ? 0 : 1;
	info->hdisplay = panel_info->modes[0].timing.hdisplay;
	info->vdisplay = panel_info->modes[0].timing.vdisplay;
	info->width_mm = panel_info->physical_info.width_mm;
	info->height_mm = panel_info->physical_info.height_mm;
	info->tmg_mask = panel_info->host_info.port_mask;
	info->ctrl_mode = panel_info->host_info.ctrl_mode;
	info->pixel_clk_rate = panel_info->host_info.cur_pixel_clk_rate;
	info->ipi_pll_sel = panel_info->host_info.ipi_pll_sel;
	info->boot_up_profile = panel_info->boot_up_profile;
	info->lowpower_ctrl = panel_info->lowpower_ctrl;
	info->idle_policy = panel_info->idle_policy;
	info->idle_enter_time = panel_info->idle_enter_time;
	info->frame_power_max_refresh_rate = panel_info->frame_power_max_refresh_rate;
	info->hw_ulps_max_refresh_rate = panel_info->hw_ulps_max_refresh_rate;
	info->deeplp11_fps_threshold = panel_info->deeplp11_fps_threshold;
	info->frame_power_mask = panel_info->frame_power_mask;
	info->is_source_split = panel_info->is_source_split;

	DSI_DEBUG("dsc_en: %d\n", info->dsc_en);
	DSI_DEBUG("ap_spr_en: %d\n", info->spr_en);
	DSI_DEBUG("is_dual_port: %d\n", info->is_dual_port);
	DSI_DEBUG("dsi_id: %d\n", info->dsi_id);
	DSI_DEBUG("hdisplay: %d\n", info->hdisplay);
	DSI_DEBUG("vdisplay: %d\n", info->vdisplay);
	DSI_DEBUG("width_mm: %d\n", info->width_mm);
	DSI_DEBUG("height_mm: %d\n", info->height_mm);
	DSI_DEBUG("tmg_mask: %d\n", info->tmg_mask);
	DSI_DEBUG("ctrl_mode: %d\n", info->ctrl_mode);
	DSI_DEBUG("pixel_clk_rate: %lu\n", info->pixel_clk_rate);
	DSI_DEBUG("boot up profile is %d\n", info->boot_up_profile);
	DSI_DEBUG("lowpower_ctrl: 0x%x\n", info->lowpower_ctrl);
	DSI_DEBUG("idle_policy: 0x%x\n", info->idle_policy);
	DSI_DEBUG("frame_power_mask: 0x%x\n", info->frame_power_mask);
	DSI_DEBUG("frame_power_mask_rr: %d\n", info->frame_power_max_refresh_rate);
	DSI_DEBUG("ipi_pll_sel: %d\n", info->ipi_pll_sel);
	DSI_DEBUG("hw_ulps_max_refresh_rate: %d\n", info->hw_ulps_max_refresh_rate);
	DSI_DEBUG("deeplp11_fps_threshold: %d\n", info->deeplp11_fps_threshold);
}

struct dsi_panel_info *dsi_panel_info_get(
		struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;

	if (!connector) {
		DSI_ERROR("get invalid parameters\n");
		return ERR_PTR(-EINVAL);
	}

	dsi_connector = to_dsi_connector(connector);
	return &dsi_connector->display->panel->panel_info;
}

struct dsi_display_info *dsi_display_info_get(
		struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;

	if (!connector) {
		DSI_ERROR("get invalid parameters\n");
		return ERR_PTR(-EINVAL);
	}

	dsi_connector = to_dsi_connector(connector);
	return &dsi_connector->display->display_info;
}

int dsi_display_ctrl_mode_get(struct dsi_display *display,
		enum dsi_ctrl_mode *ctrl_mode)
{
	struct dsi_panel_info *panel_info;
	int ret = 0;

	if (!display || !display->panel) {
		DSI_ERROR("get invalid parameters\n");
		ret = -EINVAL;
		goto error;
	}

	panel_info = &display->panel->panel_info;
	*ctrl_mode = panel_info->host_info.ctrl_mode;

error:
	return ret;
}

bool dsi_display_is_cmd_mode(struct dsi_display *display)
{
	enum dsi_ctrl_mode ctrl_mode;
	int ret;

	ret = dsi_display_ctrl_mode_get(display, &ctrl_mode);
	if (ret) {
		DSI_ERROR("failed to get dsi ctrl mode\n");
		return true;
	}

	if (ctrl_mode == DSI_VIDEO_MODE)
		return false;

	return true;
}

bool dsi_display_is_ipi_command_mode(struct dsi_display *display)
{
	struct dsi_ctrl *ctrl;
	int ret = 0;
	int i;

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = ctrl->ctrl_hw.ops.dsi_mode_check(&ctrl->ctrl_hw.ctrl_blks, IPI_COMMAND_MODE);
		if (ret)
			return false;
	}

	return true;
}

void dsi_display_cmd_flush(struct dsi_display *display)
{
	struct dsi_panel_timing *panel_timing;
	struct dpu_power_ctrl *power_ctrl = NULL;
	struct drm_crtc *crtc = NULL;
	struct dsi_connector *connector;

	connector = to_dsi_connector(display->connector);
	crtc = connector->encoder->crtc;
	if (!crtc)
		return;

	power_ctrl = get_power_ctrl_inst(crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	panel_timing = display->panel->panel_info.current_mode->cur_timing;
	if (panel_timing->framerate <= display->display_info.hw_ulps_max_refresh_rate) {
		dpu_force_refresh_event_notify(display->connector);
		DSI_INFO("cur frame rate:%u\n", panel_timing->framerate);
	}
}

static void dsi_display_ctrl_cfg_dump(struct dsi_ctrl_cfg *ctrl_cfg)
{
	if (!ctrl_cfg) {
		DSI_ERROR("invalid parameters\n");
		return;
	}

	DSI_DEBUG("+");

	DSI_DEBUG("ipi_clk_from_phy: %d\n", ctrl_cfg->ipi_clk_from_phy);
	DSI_DEBUG("lp_ctrl: auto_gate_bypass=%d, phy_pclk_ctrl=%d, doze_ctrl=%d\n",
		ctrl_cfg->lp_ctrl.auto_gate_bypass,
		ctrl_cfg->lp_ctrl.phy_pclk_ctrl,
		ctrl_cfg->lp_ctrl.doze_ctrl);

	DSI_DEBUG("ctrl_mode: %s, pixel_format: %d, video_mode_type: %d\n",
			ctrl_cfg->ctrl_mode == DSI_VIDEO_MODE ? "video" : "cmd",
			ctrl_cfg->pixel_fomat, ctrl_cfg->video_mode_type);
	DSI_DEBUG("manual_mode_en: %d, auto_calc_en: %d, sbs_en: %d, hs_link_en:%d\n",
			ctrl_cfg->manual_mode_en, ctrl_cfg->auto_calc_en,
			ctrl_cfg->sbs_en, ctrl_cfg->hs_link_en);

	DSI_DEBUG("bta_en: %d, eotp_en: %d, virtual_channel: %d\n",
		ctrl_cfg->bta_en, ctrl_cfg->eotp_en, ctrl_cfg->virtual_channel);

	DSI_DEBUG("vg_en: %d, vg_dpmode: %d, vg_te_mode: %d\n",
			ctrl_cfg->vg_en, ctrl_cfg->vg_dpmode, ctrl_cfg->vg_te_mode);

	DSI_DEBUG("timing.hsa: %d, hbp: %d, hfp: %d, hact: %d\n",
			ctrl_cfg->timing.hsa, ctrl_cfg->timing.hbp,
			ctrl_cfg->timing.hfp, ctrl_cfg->timing.hact);
	DSI_DEBUG("timing.vsa: %d, vbp: %d, vfp: %d, vact: %d\n",
			ctrl_cfg->timing.vsa, ctrl_cfg->timing.vbp,
			ctrl_cfg->timing.vfp, ctrl_cfg->timing.vact);

	DSI_DEBUG("phy_parms.phy_sel: %d, phy_type: %s, ppi_width: %d, lanes_num: %d, clk_type: %d\n",
			ctrl_cfg->phy_parms.phy_sel,
			ctrl_cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY ? "DPHY" : "CPHY",
			ctrl_cfg->phy_parms.ppi_width, ctrl_cfg->phy_parms.lanes_num,
			ctrl_cfg->phy_parms.clk_type);

	DSI_DEBUG("phy_parms.phy_amplitude: %d, phy_oa_setr: %d, phy_eqa: %d, phy_eqb: %d\n",
		ctrl_cfg->phy_parms.phy_amplitude, ctrl_cfg->phy_parms.phy_oa_setr,
		ctrl_cfg->phy_parms.phy_eqa, ctrl_cfg->phy_parms.phy_eqb);

	DSI_DEBUG("ipi_clk: %d, ipi_clk_div: %d, sys_clk: %d, phy_lp_speed: %d, phy_hs_speed: %d\n",
			ctrl_cfg->ipi_clk, ctrl_cfg->ipi_clk_div, ctrl_cfg->phy_parms.sys_clk,
			ctrl_cfg->phy_parms.phy_lp_speed, ctrl_cfg->phy_parms.phy_hs_speed);

	DSI_DEBUG("clk_measure_en %d\n", ctrl_cfg->clk_measure);

	DSI_DEBUG("-");
}

int dsi_display_ctrl_cfg_get(struct dsi_display *display,
		struct dsi_ctrl_cfg *ctrl_cfg)
{
	struct dsi_panel_timing *max_fps_timing;
	struct dsi_panel_info *panel_info;
	int master_port_index = 0;
	struct dsi_phy *phy;

	if (!display || !ctrl_cfg || !display->panel) {
		DSI_ERROR("get invalid paramerters, display:%p, ctrl_cfg:%p",
				display, ctrl_cfg);
		return -EINVAL;
	}

	panel_info = &display->panel->panel_info;
	/* Initialize DSI with the highest speed timing. */
	max_fps_timing = panel_info->max_fps_mode->cur_timing;
	phy = display->port[master_port_index].phy;

	if (panel_info->host_info.ipi_pll_sel == DSI_PIXEL_CLOCK_PHY_PLL)
		ctrl_cfg->ipi_clk_from_phy = 1;
	else
		ctrl_cfg->ipi_clk_from_phy = 0;

	if (g_dsi_ctrl_lp_mask & DSI_CTRL_LP_AUTOGATE_EN)
		ctrl_cfg->lp_ctrl.auto_gate_bypass = 0;
	else
		ctrl_cfg->lp_ctrl.auto_gate_bypass = 1;

	if (g_dsi_ctrl_lp_mask & DSI_CTRL_LP_PHY_PCLK_DIS)
		ctrl_cfg->lp_ctrl.phy_pclk_ctrl = 1;
	else
		ctrl_cfg->lp_ctrl.phy_pclk_ctrl = 0;

	if (g_dsi_ctrl_lp_mask & DSI_CTRL_LP_DOZE_EN)
		ctrl_cfg->lp_ctrl.doze_ctrl = 1;
	else
		ctrl_cfg->lp_ctrl.doze_ctrl = 0;

	ctrl_cfg->ctrl_mode = panel_info->host_info.ctrl_mode;
	ctrl_cfg->video_mode_type =
			panel_info->host_info.burst_mode_type;
	ctrl_cfg->pixel_fomat = panel_info->host_info.color_fmt;
	ctrl_cfg->manual_mode_en = 0; // auto mode
	if (ctrl_cfg->ctrl_mode == DSI_VIDEO_MODE)
		ctrl_cfg->auto_calc_en = 1;
	else
		ctrl_cfg->auto_calc_en = 0;
	ctrl_cfg->sbs_en = display->tmg_cfg.sbs_en;
	ctrl_cfg->hs_link_en = 1; // only for cmd mode

	ctrl_cfg->bta_en = panel_info->host_info.bta_en;
	ctrl_cfg->eotp_en = panel_info->host_info.eotp_en;
	ctrl_cfg->virtual_channel =
			panel_info->host_info.virtual_channel;

	ctrl_cfg->vg_en = panel_info->host_info.vg_en;
	ctrl_cfg->vg_dpmode = 0;  // horizontal color bar
	ctrl_cfg->vg_te_mode = 2; // vg frame follow ddic te

	ctrl_cfg->timing.hsa = max_fps_timing->hpw;
	ctrl_cfg->timing.hbp = max_fps_timing->hbp;
	ctrl_cfg->timing.hfp = max_fps_timing->hfp;
	ctrl_cfg->timing.hact = max_fps_timing->hdisplay;
	ctrl_cfg->timing.htotal = max_fps_timing->hdisplay + max_fps_timing->hbp + max_fps_timing->hfp + max_fps_timing->hpw;

	ctrl_cfg->timing.vsa = max_fps_timing->vpw;
	ctrl_cfg->timing.vbp = max_fps_timing->vbp;
	ctrl_cfg->timing.vfp = max_fps_timing->vfp;
	ctrl_cfg->timing.vact = max_fps_timing->vdisplay;
	ctrl_cfg->timing.vtotal = max_fps_timing->vdisplay + max_fps_timing->vbp + max_fps_timing->vfp + max_fps_timing->vpw;

	ctrl_cfg->phy_parms.phy_sel = phy->phy_hw.hw_platform;
	ctrl_cfg->phy_parms.phy_type = panel_info->host_info.phy_info.phy_type;
	ctrl_cfg->phy_parms.ppi_width = phy->phy_hw.ppi_width;
	ctrl_cfg->phy_parms.lanes_num = panel_info->host_info.phy_info.lane_num;
	ctrl_cfg->phy_parms.clk_type = panel_info->host_info.phy_info.clk_type;

	ctrl_cfg->phy_parms.phy_amplitude = panel_info->host_info.phy_info.phy_amplitude;
	ctrl_cfg->phy_parms.phy_oa_setr = panel_info->host_info.phy_info.phy_oa_setr;
	ctrl_cfg->phy_parms.phy_eqa = panel_info->host_info.phy_info.phy_eqa;
	ctrl_cfg->phy_parms.phy_eqb = panel_info->host_info.phy_info.phy_eqb;
	ctrl_cfg->phy_parms.phy_boost = panel_info->host_info.phy_info.phy_boost;

	ctrl_cfg->ipi_clk = panel_info->host_info.cur_pixel_clk_rate;
	ctrl_cfg->ipi_clk_div = panel_info->host_info.pixel_clk_div;
	ctrl_cfg->phy_parms.sys_clk = 208900000; // 208.9MHz
	ctrl_cfg->phy_parms.phy_lp_speed = 17400000; //17.4MHz
	ctrl_cfg->phy_parms.phy_hs_speed =
			panel_info->host_info.phy_info.cur_lane_rate;

	if (panel_info->host_info.te_sel == TMG_TE_FROM_DSI)
		ctrl_cfg->tear.auto_tear_bta_en = 1;

	ctrl_cfg->clk_measure = g_dsi_clk_measure_en;

	dsi_display_ctrl_cfg_dump(ctrl_cfg);
	return 0;
}

void dsi_display_tmg_cfg_dump(struct dsi_tmg_cfg *tmg_cfg)
{
	DSI_DEBUG("---------------- tmg %s param dump begin ---------------------",
			tmg_cfg->is_frame_update ? "frame update" : "init");
	DSI_DEBUG("cfg type: %s\n", tmg_cfg->cmdlist_flag ? "CPU" : "CMDList");
	DSI_DEBUG("ctrl_mode: %s\n",
			dsi_ctrl_mode_name_get(tmg_cfg->tmg_mode));
	DSI_DEBUG("sbs_en: %d, wait_data_en: %d, wait_data_timeout_ns: %d\n",
			tmg_cfg->sbs_en,
			tmg_cfg->cmd_wait_data_en,
			tmg_cfg->cmd_wait_data_tout_ns);

	DSI_DEBUG("partial_en: %d\n", tmg_cfg->partial_en);
	if (tmg_cfg->partial_en)
		DSI_DEBUG("partial_parms: xs %d, ys %d, width %d, height %d\n",
				tmg_cfg->partial.xs, tmg_cfg->partial.ys,
				tmg_cfg->partial.width, tmg_cfg->partial.height);

	DSI_DEBUG("ipi_clk: %d\n", tmg_cfg->ipi_clk);
	DSI_DEBUG("pixel format: %s\n",
			dsi_pixel_format_name_get(tmg_cfg->format));
	DSI_DEBUG("te_sel: %s\n", dsi_te_sel_name_get(tmg_cfg->te_sel));
	DSI_DEBUG("fps_base: %d, fps_update: %d, timing index: %d\n",
			tmg_cfg->fps_base,
			tmg_cfg->fps_update,
			tmg_cfg->current_base);
	DSI_DEBUG("hsa: %d, hbp: %d, hfp: %d, hact: %d\n",
			tmg_cfg->base.base0.hsa,
			tmg_cfg->base.base0.hbp,
			tmg_cfg->base.base0.hfp,
			tmg_cfg->base.base0.hact);
	DSI_DEBUG("vsa: %d, vbp: %d, vfp: %d, ext_vfp: %d, vact: %d\n",
			tmg_cfg->base.base0.vsa,
			tmg_cfg->base.base0.vbp,
			tmg_cfg->base.base0.vfp,
			tmg_cfg->base.base0.ext_vfp,
			tmg_cfg->base.base0.vact);

	DSI_DEBUG("ddic_vact_det_thre: %d\n", tmg_cfg->ddic_vact_det_thre);
	dsi_display_tmg_vrr_cfg_dump(tmg_cfg);

	/* config window config */
	DSI_DEBUG("cfg_window_mode: %s\n",
			dsi_cfg_window_mode_name_get(tmg_cfg->cfg_window_mode));
	if (tmg_cfg->cfg_window_mode == DSI_CFG_WINDOW_CWU)
		DSI_DEBUG("cwu_unit: %d, base_cwu_num: %d\n",
				tmg_cfg->cwu_unit, tmg_cfg->base_cwu_num);

	/* dvfs*/
	DSI_DEBUG("dvfs_en: %d\n", tmg_cfg->dvfs_en);

	/* ulps */
	DSI_DEBUG("ulps_enter: %d, ulps_exit: %d\n",
			tmg_cfg->ulps_enter, tmg_cfg->ulps_exit);
	/* hw_ulps */
	DSI_DEBUG("need_hw_ulps: %d, hw_ulps_max_refresh_rate: %d\n",
			tmg_cfg->need_hw_ulps, tmg_cfg->hw_ulps_max_refresh_rate);

	/* tmg vg config */
	DSI_DEBUG("tmg vg_en: %d\n", tmg_cfg->vg_en);
	if (tmg_cfg->vg_en)
		DSI_DEBUG("vg_dpmode: %d, pat_sel: %d, user_pattern: %d, src: %d\n",
				tmg_cfg->vg_dpmode,
				tmg_cfg->vg.pat_sel,
				tmg_cfg->vg.user_pattern,
				tmg_cfg->vg.src);

	DSI_DEBUG("frame_power_en: %d\n", tmg_cfg->frame_power_en);
	DSI_DEBUG("frame_power_max_refresh_rate: %d\n",
			tmg_cfg->frame_power_max_refresh_rate);

	/* obuf config */
	DSI_DEBUG("---------------- tmg %s param dump end ---------------------",
			tmg_cfg->is_frame_update ? "frame update" : "init");
}

int dsi_display_tmg_cfg_init(struct dsi_display *display,
		struct dsi_tmg_cfg *tmg_cfg)
{
	struct dsi_panel_timing *panel_timing;
	struct dsi_panel_info *panel_info;
	int vtotal;

	if (unlikely(!display || !tmg_cfg)) {
		DSI_INFO("get invalid paramerters, display:%pK, tmg_cfg:%pK",
				display, tmg_cfg);
		return -EINVAL;
	}

	panel_info = &display->panel->panel_info;
	panel_timing = panel_info->current_mode->cur_timing;
	tmg_cfg->tmg_mode = panel_info->host_info.ctrl_mode;
	tmg_cfg->vg_dpmode = 0;
	/* tmg selftest mode, 0: red, 1: green, 2: blus, 3: user pattern */
	tmg_cfg->vg.pat_sel = 0;
	tmg_cfg->vg.user_pattern = 0x00FFFF;
	/* tmg selftest src, 0: tmg self, 1: tpg */
	tmg_cfg->vg.src = GET_TMG_VG_FROM_TPG_ENABLE(g_dpu_tpg_ctrl) ? 1 : 0;
	tmg_cfg->cmd_wait_data_en = g_cmd_wait_data_en;
	tmg_cfg->cmd_wait_data_tout_ns = TMG_CMD_WAIT_TIMEOUT_NS;
	tmg_cfg->sbs_en = display->display_info.is_dual_port;
	tmg_cfg->ipi_clk = panel_info->host_info.cur_pixel_clk_rate;
	tmg_cfg->te_sel = panel_info->host_info.te_sel;

	tmg_cfg->format = panel_info->host_info.color_fmt;
	tmg_cfg->cmdlist_flag = DIRECT_WRITE;

	tmg_cfg->vrr_en = false;
	tmg_cfg->vrr_mode = CMD_MODE_MANUAL_VRR;
	tmg_cfg->vrr_cmd.te_mode = DSI_TE_MODE_0;
	tmg_cfg->vrr_cmd.ddic_em_en = false;
	tmg_cfg->cfg_window_mode = DSI_CFG_WINDOW_NORMAL;
	tmg_cfg->ddic_vact_det_thre = 0;

	tmg_cfg->vrr_cmd.mi_sync_en = false;

	if ((display->display_info.lowpower_ctrl & DPU_LP_FRAME_POWER_CTRL_ENABLE) &&
			is_dpu_lp_enabled(DPU_LP_FRAME_POWER_CTRL_ENABLE)) {
		tmg_cfg->frame_power_en = true;
		tmg_cfg->frame_power_max_refresh_rate =
				display->display_info.frame_power_max_refresh_rate;
	} else {
		tmg_cfg->frame_power_en = false;
		tmg_cfg->frame_power_max_refresh_rate = 0;
	}

	vtotal = panel_timing->vpw + panel_timing->vbp + panel_timing->vfp + panel_timing->vdisplay;
	if (is_cont_display_enabled()) {
		tmg_cfg->ipi_hs_mask.mask_start = vtotal - panel_timing->hsync_mask;
		tmg_cfg->ipi_hs_mask.mask_num = panel_timing->hsync_mask;
	}

	if ((display->display_info.lowpower_ctrl & DPU_LP_HW_ULPS) &&
			is_dpu_lp_enabled(DPU_LP_HW_ULPS)) {
		tmg_cfg->need_hw_ulps = true;
		tmg_cfg->hw_ulps_max_refresh_rate =
				panel_info->hw_ulps_max_refresh_rate;
	} else {
		tmg_cfg->need_hw_ulps = false;
		tmg_cfg->hw_ulps_max_refresh_rate = 0;
	}

	dsi_display_tmg_cfg_dump(tmg_cfg);

	return 0;
}

int dsi_display_debug(struct dsi_display *display,
	enum dsi_debug type, u8 parm_cnt, u8 *parm)
{
	struct dsi_ctrl *ctrl;
	int ret = 0;
	int i;

	if (!display) {
		DSI_ERROR("invalid display parameters\n");
		return -EINVAL;
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = dsi_ctrl_debug(ctrl, type, parm_cnt, parm);
		if (ret)
			DSI_ERROR("dsi ctrl-%d dsi debug error\n", i);
	}

	return ret;
}

u64 dsi_display_timestamp_get(struct dsi_display *display)
{
	u32 port;

	if (!display) {
		DSI_ERROR("get invalid paramerters\n");
		return 0;
	}
	if (display->display_info.is_dual_port)
		port = 0; /* use vsync timestamp of tmg0 for dual port */
	else
		port = display->display_info.dsi_id;

	return dsi_tmg_timestamp_get(display->port[port].tmg);
}

int dsi_display_pu_area_update(struct dsi_display *display)
{
	struct dsi_cmd_set *cmd_set;
	struct dsi_cmd_desc cmd_y = {0};
	struct partial_parms par = {0};
	u8 tx_y[5] = {0};
	int ret = 0;

	par.xs = display->tmg_cfg.partial.xs;
	par.ys = display->tmg_cfg.partial.ys;
	par.width = display->tmg_cfg.partial.width;
	par.height = display->tmg_cfg.partial.height;

	tx_y[0] = MIPI_DCS_SET_PAGE_ADDRESS;
	tx_y[1] = par.ys >> 8;
	tx_y[2] = par.ys & 0xff;
	tx_y[3] = (par.ys + par.height - 1) >> 8;
	tx_y[4] = (par.ys + par.height - 1) & 0xff;

	DSI_DEBUG("par: xs %d, ys %d, width %d, height %d\n",
		par.xs, par.ys, par.width, par.height);

	cmd_set = &display->panel->panel_info.current_mode->cmd_sets[DSI_CMD_SET_DAMAGE_AREA];
	cmd_set->cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set->type = DSI_CMD_SET_DAMAGE_AREA;
	cmd_set->num_infos = 0;
	cmd_set->num_cmds = 1;
	cmd_set->port_index = DSI_PORT_MAX;
	cmd_set->cmds = &cmd_y;
	cmd_set->payload_size = 5;

	cmd_y.msg.channel = 0;
	cmd_y.msg.type = 0x39;
	cmd_y.msg.flags &= ~MIPI_DSI_MSG_USE_LPM;
	cmd_y.msg.tx_len = 5;
	cmd_y.msg.tx_buf = (const void *)tx_y;
	cmd_y.msg.rx_len = 0;

	ret = dsi_cmd_set_send(display, cmd_set->type, cmd_set, DSI_CMDLIST_WRITE);
	if (ret)
		DSI_WARN("failed to send %s failed\n", dsi_panel_cmd_set_name_get(cmd_set->type));

	return 0;
}

static void dsi_display_get_obuf_depth_info(struct dsi_display *display,
		int port_id, struct obuf_depth_info *depth_info)
{
	struct dsi_panel_info *panel_info;
	struct dsi_panel_timing *timing;
	struct dsc_parms_priv *parms;

	if (!display || !depth_info) {
		DSI_INFO("invalid parameters, display:%p, depth_info:%p\n",
				display, depth_info);
		return;
	}

	panel_info = &display->panel->panel_info;
	timing = &panel_info->current_mode->timing;
	parms = &display->panel->panel_info.host_info.dsc_parms;

	depth_info->sbs_en = display->panel->panel_info.host_info.sbs_en;
	depth_info->width = timing->hdisplay;
	depth_info->vtotal = timing->vdisplay + timing->vbp + timing->vfp + timing->vpw;
	depth_info->fps = timing->base_rate;
	depth_info->bpp = parms->dsc_en ? parms->bits_per_pixel : panel_info->host_info.bpp;
	depth_info->obuf_id = port_id;
	depth_info->obufen = dpu_obuf_get_obufen(port_id, port_id);
}

void dsi_display_line_buf_level_cfg(struct dsi_display *display, int port_id)
{
	struct obuf_depth_info depth_info;
	struct dpu_flow_ctrl *flow_ctrl;

	flow_ctrl = dpu_flow_ctrl_get(to_dsi_connector(display->connector)->drm_dev);
	dsi_display_get_obuf_depth_info(display, port_id, &depth_info);
	/* configure obuf level threshold */
	dpu_flow_line_buf_level_cfg(flow_ctrl,
			&display->port[port_id].tmg->tmg_hw.obuf_hw_blk,
			FLOW_OBUF_LEVEL_DSI, &depth_info);
}

void dsi_display_obuf_deinit(struct dsi_display *display, int id)
{
	struct obuf_parms obuf_cfg = {0};

	obuf_cfg.obuf_id = id;
	obuf_cfg.core_fm_timing_en = 0;

	dsi_hw_tmg_obufen_config(&display->port[id].tmg->tmg_hw.obuf_hw_blk, &obuf_cfg);
}

void dsi_display_obuf_init(struct dsi_display *display, int id)
{
	struct obuf_parms obuf_cfg = {0};

	obuf_cfg.obufen = dpu_obuf_get_obufen(id, id);
	obuf_cfg.obuf_id = id;
	obuf_cfg.split_en = display->tmg_cfg.sbs_en;
	obuf_cfg.core_fm_timing_en = 1;

	dsi_hw_tmg_obufen_config(&display->port[id].tmg->tmg_hw.obuf_hw_blk, &obuf_cfg);
	dpu_obuf_perf_stat_config(&display->port[id].tmg->tmg_hw.obuf_hw_blk, &obuf_cfg);
}

int dsi_display_tmg_init(struct dsi_display *display)
{
	struct dsi_tmg *tmg;
	int ret;
	int i;

	dsi_display_tmg_cfg_update(display, USE_CPU, false);

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		/* config obuf and mem enable */
		dsi_display_obuf_init(display, i);

		/* config obuffer level threshold */
		dsi_display_line_buf_level_cfg(display, i);

		ret = dsi_tmg_hw_init(tmg, &display->tmg_cfg);
		if (ret)
			DSI_ERROR("display%u failed to init %d-th tmg\n", display->display_type, i);
	}

	return 0;
}

int dsi_display_tmg_deinit(struct dsi_display *display, bool update_obufen)
{
	bool obufen_updated;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	display_for_each_active_port(i, display) {
		if (update_obufen) {
			(void)dpu_obuf_check_obufen(i, &obufen_updated);
			dpu_obuf_update_obufen_cmt(i, obufen_updated);
		}

		tmg = display->port[i].tmg;
		ret = dsi_tmg_disable(tmg);
		if (ret) {
			DSI_ERROR("display%u failed to disable %d-th tmg\n", display->display_type, i);
			return ret;
		}
		/*
		 * Fix F3 disp off wait cfg done timeout issue.
		 * F3 obuf_en is an immediate-effect register, not a shadow register.
		 * If it is configured at previous frame active period, it will cause tmg wait data timeout.
		 */
		//dsi_display_obuf_deinit(display, i);
	}
	return 0;
}

int dsi_display_ctrl_mode_init(struct dsi_display *display)
{
	struct dsi_ctrl_cfg ctrl_cfg = {0};
	struct dsi_cmd_lock_handle *lock;
	struct dsi_ctrl *ctrl;
	int ret = 0;
	int i;

	/*
	 * Serialize with any concurrent CPU MIPI command (e.g. backlight)
	 * through the entire DSI controller mode switch. Without this,
	 * dsi_ctrl_enable's DATA_STREAM_MODE transition can be blocked
	 * by the command FSM held by the CPU path, causing mode_wait
	 * timeout and subsequent cmd_send_lock failure.
	 */
	lock = dsi_cmd_send_lock_create(display->cmd_send);
	if (lock)
		dsi_cmd_send_lock(lock, DSI_CMD_LOCK_CALLER_CTRL_MODE_INIT);

	dsi_display_ctrl_cfg_get(display, &ctrl_cfg);

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = dsi_ctrl_enable(ctrl, &ctrl_cfg);
		if (ret) {
			DSI_ERROR("display%u dsi ctrl-%d enable failed\n", display->display_type, i);
			break;
		}
	}

	if (lock) {
		dsi_cmd_send_unlock(lock);
		dsi_cmd_send_lock_destroy(lock);
	}

	return ret;
}

void dsi_display_esd_te_no_detect(struct dsi_display *display)
{
	int i;

	DSI_DEBUG("BEG\n");

	if (!is_dpu_powered_on())
		return;

	if (!display || !display->panel)
		return;

	if (!atomic_read(&display->panel->panel_dead))
		return;

	if (!dsi_display_is_cmd_mode(display))
		return;

	DSI_INFO("panel dead detected, force TMG to NO_DETECT\n");
	display_for_each_active_port(i, display) {
		struct dsi_tmg *tmg = display->port[i].tmg;

		if (tmg)
			dsi_tmg_te_det_sel_force_update(tmg, TMG_TE_NO_DETECT);
	}

	DSI_DEBUG("END\n");
}

int dsi_display_power_mode_process(struct dsi_display *display, uint32_t new_power_mode)
{
	struct dsi_display_power_state *dsi_power_state;
	struct dsi_connector_state *dsi_connector_state;
	struct dsi_connector *dsi_connector;
	int current_power_mode;
	int ret = 0;

	if (unlikely(!display)) {
		DSI_ERROR("get invalid paramerters\n");
		return -EINVAL;
	}

	dsi_display_lock(display);

	dsi_connector_state = to_dsi_connector_state(display->connector->state);
	dsi_connector = to_dsi_connector(display->connector);
	current_power_mode = dsi_connector->current_power_mode;
	if (current_power_mode == new_power_mode) {
		DSI_WARN("display%u dsi power already in: %s, skip\n",
				display->display_type, get_dpu_power_mode_name(current_power_mode));
		ret = 0;
		goto exit;
	}

	dsi_power_state = dsi_display_power_state_get(current_power_mode, new_power_mode);
	if (!dsi_power_state) {
		DSI_ERROR("display%u failed to find dsi display power state: [%s] -> [%s]\n",
				display->display_type, get_dpu_power_mode_name(current_power_mode),
				get_dpu_power_mode_name(new_power_mode));
		ret = -EINVAL;
		goto exit;
	}

	dsi_display_power_state_dump(display, dsi_power_state);

	if (dsi_diplay_power_process_need_skip(display)) {
		DPU_INFO("fastboot already do, skip display[%u] power process\n",
				display->display_type);
		goto exit;
	}

	if (dsi_power_state->panel_need_enable) {
		ret = dsi_panel_enable(display->panel);
		if (ret) {
			DSI_ERROR("display%u failed to enable dsi panel: %d\n", display->display_type, ret);
			goto exit;
		}
		dsi_panel_power_reg_read(display->panel, PANEL_POWER_MODE_REG, 0x1);
		dsi_mipi_freq_state_set(display->mipi_dyn_freq, DSI_MIPI_DYN_FREQ_POWERON);
		dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_UNBLANK, display->panel);
	}

	if (dsi_power_state->dsi_tmg_need_init) {
		ret = dsi_display_tmg_init(display);
		if (ret) {
			DSI_ERROR("display%u failed to enable dsi tmg: %d\n", display->display_type, ret);
			goto exit;
		}
		DSI_DEBUG("dsi tmg init end\n");
	}

	if (dsi_power_state->panel_need_enter_doze) {
		ret = dsi_panel_doze(display->panel);
		if (ret) {
			DSI_ERROR("display%u failed to enter panel doze: %d\n", display->display_type, ret);
			goto exit;
		}
	}

	if (dsi_power_state->panel_need_exit_doze) {
		dsi_panel_lock(display->panel);
		ret = dsi_panel_exit_lp_locked(display->panel, USE_CPU);
		dsi_panel_unlock(display->panel);
		if (ret) {
			DSI_ERROR("display%u failed to exit panel doze: %d\n", display->display_type, ret);
			goto exit;
		}
#ifdef MI_DISPLAY_MODIFY
		display->need_exit_doze = true;
#endif
	}

	if (dsi_power_state->panel_need_disable) {
		/*
		 * Force-release cont_display on first power-off. Otherwise the
		 * fastboot-skip branch above stays armed, and a later Off->On
		 * (e.g. powerkey wake in charger mode) will skip the real
		 * dsi_panel_enable, leaving the panel uninitialized and DPU
		 * stuck in wait_for_hw_cfg_done timeout.
		 */
		if (is_cont_display_enabled())
			dpu_cont_display_res_force_release(display->connector->dev);

		if (!dsi_display_is_cmd_mode(display)) {
			ret = dsi_panel_disable(display->panel);
			if (ret) {
				DSI_ERROR("display%u failed to disable video panel: %d\n", display->display_type, ret);
				goto exit;
			}
		}
		dsi_mipi_freq_state_set(display->mipi_dyn_freq, DSI_MIPI_DYN_FREQ_POWEROFF);
	}

	if (dsi_power_state->dsi_tmg_need_deinit) {
		ret = dsi_display_tmg_deinit(display, dsi_power_state->panel_need_disable);
		if (ret) {
			DSI_ERROR("display%u failed to disable dsi tmg: %d\n", display->display_type, ret);
			goto exit;
		}
		DSI_DEBUG("dsi tmg deinit\n");
	}

	if (dsi_power_state->panel_need_enter_doze_suspend) {
		ret = dsi_panel_doze_suspend(display->panel);
		if (ret) {
			DSI_ERROR("display%u failed to enter doze suspend: %d\n", display->display_type, ret);
			goto exit;
		}
	}

exit:
	dsi_connector->current_power_mode = new_power_mode;
	dsi_connector_state->pm_changed = false;
	dsi_display_unlock(display);

	DSI_INFO("display (%u), power change from (%s) to (%s) : %s\n",
			display->display_type,
			get_dpu_power_mode_name(current_power_mode),
			get_dpu_power_mode_name(new_power_mode),
			(ret ? "failed" : "success"));

	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
int dsi_display_mode_validate(struct dsi_display *display,
		struct drm_display_mode *mode)
#else
int dsi_display_mode_validate(struct dsi_display *display,
		const struct drm_display_mode *mode)
#endif
{
	int ret = 0;

	ret = dsi_panel_mode_validate(display->panel, mode);
	if (ret) {
		DSI_ERROR("panel mode validation failed\n");
		return ret;
	}

	return ret;
}

int dsi_display_modes_get(struct drm_connector *connector,
		struct dsi_display *display)
{
	struct drm_display_mode *drm_mode, temp;
	struct dsi_panel_info *panel_info;
	int i, count = 0;
	u32 num_modes;

	if (!connector) {
		DSI_ERROR("invalid parameters\n");
		return 0;
	}

	panel_info = &display->panel->panel_info;
	num_modes = panel_info->num_modes;
	DSI_DEBUG("panel_info->vrr_enable:%d\n", panel_info->vrr_enable);
	for (i = 0; i < num_modes; i++) {
		dsi_panel_get_drm_mode(display->panel, i, &temp);

		/* if vrr is disabled, only probe the preferred mode */
		if (!panel_info->vrr_enable && !(temp.type & DRM_MODE_TYPE_PREFERRED))
			continue;

		drm_mode = drm_mode_duplicate(connector->dev, &temp);
		if (!drm_mode) {
			DSI_ERROR("failed to duplicate drm mode\n");
			return 0;
		}

		drm_mode_probed_add(connector, drm_mode);
		DSI_DEBUG("probe mode %s, skew %d, flag %d, type %d\n",
				drm_mode->name, drm_mode->hskew,
				drm_mode->flags, drm_mode->type);
		++count;
	}

	DSI_DEBUG("get mode count:%d\n", count);

	return count;
}

void dsi_display_modes_put(struct dsi_display *display)
{
	if (!display)
		return;

	dsi_panel_modes_destroy(display->panel);
}

int __maybe_unused dsi_display_front_porch_calculate(u32 src_fps, u32 dest_fps,
		u32 src_total, u32 src_fp, u32 *tgt_fp)
{
	s32 fp_gap, fps_gap, result_fp;

	if (!src_fps || !dest_fps || !tgt_fp || !src_total) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	/* Calculate front porch by source/target fps */
	if (src_fps < dest_fps) {
		DSI_ERROR("not supported src fps: %d, dest fps: %d\n",
				src_fps, dest_fps);
		return -EINVAL;
	}

	fps_gap = src_fps - dest_fps;
	fp_gap = mult_frac(src_total, fps_gap, dest_fps);
	fp_gap *= (src_fps > dest_fps ? 1 : -1);
	result_fp = src_fp + fp_gap;

	if (result_fp <= 0) {
		DSI_ERROR("failed to calculate new fp\n");
		return -EINVAL;
	}

	*tgt_fp = result_fp;
	DSI_DEBUG("src fps: %d, tgt fps: %d, src total: %d, src fp: %d, tgt fp: %d\n",
			src_fps, dest_fps, src_total, src_fp, result_fp);
	return 0;
}

int __maybe_unused dsi_display_skipped_te_cnt_calculate(u32 src_fps,
		u32 dest_fps, u32 *skip_te)
{
	if (!dest_fps || !skip_te) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	if (src_fps < dest_fps) {
		DSI_ERROR("invalid target fps\n");
		return -EINVAL;
	}

	*skip_te = (u32)mult_frac(1, src_fps, dest_fps);
	DSI_DEBUG("get skip_te:%d", *skip_te);

	return 0;
}

int dsi_display_mode_set(struct dsi_display *display,
		struct drm_display_mode *mode,
		struct drm_display_mode *adjusted_mode)
{
	struct dsi_panel_mode *panel_mode;
	struct dsi_panel *panel;
	int ret = 0;

	if (unlikely(!display || !mode || !adjusted_mode)) {
		DSI_ERROR("get invalid parameters, %pK, %pK, %pK\n",
				display, mode, adjusted_mode);
		return -EINVAL;
	}
	panel = display->panel;

	/**
	 * in order to find dsi_panel_mode by drm_display_mode,
	 * use mode insted of adjusted mode
	 */
	ret = dsi_panel_mode_search(panel, mode, &panel_mode);
	if (ret) {
		DSI_ERROR("display%u failed to search panel mode by drm mode\n", display->display_type);
		goto error;
	}

	if (panel->panel_info.current_mode) {
		DSI_DEBUG("current_mode->te_mode %d, panel_mode->te_mode %d",
				panel->panel_info.current_mode->te_mode, panel_mode->te_mode);
	}

	dsi_panel_mode_update(panel, panel_mode);

error:
	return ret;
}

static inline int dsi_display_phandle_num_get(struct device_node *dev_node,
		const char *name)
{
	int count = 0;

	count = of_property_count_u32_elems(dev_node, name);
	if (count < 0 || count > DSI_DISPLAY_MAX) {
		DSI_ERROR("failed to get %s count: %d\n", name, count);
		return -EINVAL;
	}

	return count;
}

static int dsi_display_port_create(struct dsi_display *display,
		struct device_node *dev_node)
{
	const char *ctrl_list_name = "dsi-ctrls";
	const char *phy_list_name = "dsi-phys";
	const char *tmg_list_name = "dsi-tmgs";
	const char *obuf_name = "dsi-obuf";
	u32 ctrl_count, phy_count, tmg_count;
	struct device_node *temp_node;
	int phy_id, ctrl_id, tmg_id, i;
	int ret = 0;

	ctrl_count = dsi_display_phandle_num_get(dev_node, ctrl_list_name);
	phy_count = dsi_display_phandle_num_get(dev_node, phy_list_name);
	tmg_count = dsi_display_phandle_num_get(dev_node, tmg_list_name);
	if (phy_count != ctrl_count || phy_count != tmg_count) {
		DSI_ERROR("get ctrl count=%d, phy count=%d, tmg count=%d\n",
				ctrl_count, phy_count, tmg_count);
		return -EINVAL;
	}

	DSI_DEBUG("get ctrl count=%d, phy count=%d, tmg count=%d\n",
			ctrl_count, phy_count, tmg_count);

	display->port_count = ctrl_count;
	display_for_each_port(i, display) {
		/* bind ctrl to dsi display port in here */
		temp_node = of_parse_phandle(dev_node, ctrl_list_name, i);
		display->port[i].ctrl = of_find_dsi_ctrl(temp_node);
		of_node_put(temp_node);
		if (IS_ERR_OR_NULL(display->port[i].ctrl)) {
			DSI_ERROR("failed to get dsi ctrl %d\n", i);
			ret = -EFAULT;
			goto error_release_tmg;
		}

		/* bind phy to dsi display port in here */
		temp_node = of_parse_phandle(dev_node, phy_list_name, i);
		display->port[i].phy = of_find_dsi_phy(temp_node);
		of_node_put(temp_node);
		if (IS_ERR_OR_NULL(display->port[i].phy)) {
			DSI_ERROR("failed to get dsi phy %d\n", i);
			ret = -EFAULT;
			goto error_release_tmg;
		}

		temp_node = of_parse_phandle(dev_node, tmg_list_name, i);
		display->port[i].tmg = dsi_tmg_create(display->pdev, temp_node);
		of_node_put(temp_node);
		if (IS_ERR_OR_NULL(display->port[i].tmg)) {
			DSI_ERROR("failed to get dsi tmg %d\n", i);
			ret = -EFAULT;
			goto error_release_tmg;
		}

		temp_node = of_parse_phandle(dev_node, obuf_name, i);
		ret = dsi_obuf_create(display->pdev, temp_node, display->port[i].tmg);
		of_node_put(temp_node);
		if (ret != 0) {
			DSI_ERROR("failed to get dsi obuf %d\n", i);
			ret = -EFAULT;
			goto error_release_tmg;
		}

		ctrl_id = dsi_ctrl_hw_blk_id_get(display->port[i].ctrl);
		phy_id = dsi_phy_id_get(display->port[i].phy);
		tmg_id = dsi_tmg_id_get(display->port[i].tmg);
		if (ctrl_id < 0 || phy_id < 0 || tmg_id < 0 ||
				ctrl_id != phy_id || ctrl_id != tmg_id) {
			DSI_ERROR("bad ctrl/phy/tmg hardware id, %d, %d, %d\n",
					ctrl_id, phy_id, tmg_id);
			ret = -EFAULT;
			goto error_release_tmg;
		}

		display->port[i].ctrl->ctrl_hw.ctrl_blks.phy_blk =
				&display->port[i].phy->phy_hw.hw_blk;

		display->port[i].dsi_id = ctrl_id;
		display->port[i].enabled = false;
		DSI_DEBUG("create dsi port %d with dsi id %d\n", i, ctrl_id);
	}
	return ret;

error_release_tmg:
	for (; i >= 0; i--)
		dsi_tmg_destroy(display->port[i].tmg);

	return ret;
}

static inline void dsi_display_port_destroy(struct dsi_display *display)
{
	int i;

	for (i = 0; i < display->port_count; i++) {
		if (display->port[i].tmg)
			dsi_tmg_destroy(display->port[i].tmg);
	}
}

static struct device_node *dsi_display_panel_node_get(
		struct device_node *dev_node)
{
	struct device_node *panel_np;
	const char *sel_lcd_name;
	int ret;

	ret = of_property_read_string(dev_node, "sel_lcd_name", &sel_lcd_name);
	if (ret) {
		DSI_ERROR("failed to parse sel_lcd_name\n");
		/* TODO: delete this after to */
		return ERR_PTR(ret);
	}

	DSI_INFO("get sel_lcd_name:%s\n", sel_lcd_name);
	panel_np = of_find_node_by_name(dev_node, sel_lcd_name);
	return panel_np;
}

static int dsi_display_panel_create(struct dsi_display *display,
		struct device_node *dev_node)
{
	struct device_node *panel_node;
	u8 port_mask;
	int i;

	panel_node = dsi_display_panel_node_get(dev_node);
	if (IS_ERR_OR_NULL(panel_node)) {
		DSI_ERROR("invalid panel node: %pK\n", panel_node);
		return -EFAULT;
	}

	display->panel = dsi_panel_create(panel_node, true,
			dsi_display_type_name_get(display));
	of_node_put(panel_node);
	if (IS_ERR_OR_NULL(display->panel)) {
		DSI_ERROR("create panel failed");
		return -EFAULT;
	}
	display->panel->display = display;

	/* update dsi port status */
	if (display->display_type == DSI_DISPLAY_PRIMARY)
		display->panel->panel_info.is_primary = true;
	else
		display->panel->panel_info.is_primary = false;

	port_mask = display->panel->panel_info.host_info.port_mask;
	for (i = 0; i < DSI_PORT_MAX; ++i) {
		if (port_mask & BIT(i)) {
			if (display->port_count  < i + 1) {
				DSI_ERROR("bad port count %d, mask:0x%x\n",
						display->port_count, port_mask);
				return -EINVAL;
			}
			display->port[i].enabled = true;
			DSI_DEBUG("dsi-%d is enabled\n", i);
		}
	}

	return 0;
}

static int dsi_display_resource_init(struct dsi_display *display)
{
	struct device_node *dev_node;
	int ret = 0;

	dev_node = display->pdev->dev.of_node;
	ret = dsi_display_port_create(display, dev_node);
	if (ret) {
		DSI_ERROR("failed to init display port\n");
		return ret;
	}

	return 0;
}

/**
 * dsi_display_resource_deinit - deinitializes the display object resource
 * All the resources acquired during resource init will be released.
 * @display: Handle to the display
 * Returns: Zero on success
 */
static void dsi_display_resource_deinit(struct dsi_display *display)
{
	dsi_display_port_destroy(display);
}

static void dsi_display_type_parse(struct dsi_display *display,
		struct platform_device *pdev)
{
	const char *display_type;

	/* parse display type primary/secondary for dual mipi dsi */
	display_type = of_get_property(pdev->dev.of_node, "type", NULL);
	if (!display_type) {
		display->display_type = DSI_DISPLAY_PRIMARY;
		DSI_DEBUG("get default display type: primary");
	} else {
		if (!strcmp(display_type, "primary")) {
			display->display_type = DSI_DISPLAY_PRIMARY;
		} else if (!strcmp(display_type, "secondary")) {
			display->display_type = DSI_DISPLAY_SECONDARY;
		} else {
			DSI_ERROR("get unknown display type\n");
			display->display_type = DSI_DISPLAY_MAX;
		}
	}
	DSI_DEBUG("get dispay type:%s\n", display_type);
}

static void dsi_display_pipe_mixer_id_init(struct dsi_display *display,
		struct device_node *dev_node)
{
	u32 mixer_id;
	int ret;

	ret = of_property_read_u32(dev_node, "sel_mixer_id", &mixer_id);
	if (ret) {
		DSI_INFO("not found dtsi mixer id, auto reserve\n");
		mixer_id = MIXER_MAX;
	}

	display->sel_mixer_id = mixer_id;
}

static int dsi_display_panel_lockdown_info_init(struct dsi_display *display,
		struct device_node *dev_node)
{
	u32 lockdown_array[8] = {0};
	u32 temp_count;
	int ret;

	temp_count = of_property_count_u32_elems(dev_node, "lockdown_info");
	if (temp_count != LOCKDOWN_INFO_LEN) {
		DSI_ERROR("set lockdown info length is error\n");
		return -EINVAL;
	}

	ret = of_property_read_u32_array(dev_node,
		"lockdown_info", lockdown_array, temp_count);
	if (ret)
		DSI_ERROR("error reading lockdown info values\n");

	dsi_panel_lockdown_info_set(lockdown_array);
#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_lockdown_info_set(display->panel, lockdown_array, LOCKDOWN_INFO_LEN);
#endif

	return ret;
}

#ifdef MI_DISPLAY_MODIFY
static int dsi_display_panel_wp_info_init(struct dsi_display *display, struct device_node *dev_node)
{
	struct dsi_panel *panel;
	struct drm_panel_wp_config *config;
	int ret;

	if (!display || !display->panel) {
		DSI_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	panel = display->panel;
	config = &panel->mi_panel.wp_config;

	ret = of_property_read_string(dev_node, "panel_wp_info", &config->wp_info);
	if (ret) {
		config->wp_info = "00000000";
		DSI_ERROR("error reading wp info values!\n");
	}

	DSI_DEBUG("init panel wp info =%s\n", config->wp_info);
	return ret;
}

static int dsi_display_panel_cell_id_init(struct dsi_display *display, struct device_node *dev_node)
{
	struct dsi_panel *panel;
	struct drm_panel_cell_id_config *config;
	int ret;

	if (!display || !display->panel) {
		DSI_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	panel = display->panel;
	config = &panel->mi_panel.cell_id_config;

	ret = of_property_read_string(dev_node, "panel_cell_id", &config->cell_id);
	if (ret) {
		config->cell_id = "00000000";
		DSI_ERROR("error reading cell id values!\n");
	}

	DSI_DEBUG("init panel cell_id = %s\n", config->cell_id);
	return ret;
}
#endif

/**
 * dsi_display_bind - bind dsi device with controlling device
 * @dev:        Pointer to base of platform device
 * @master:     Pointer to container of drm device
 * @data:       Pointer to private data
 *
 * Returns:     Zero on success
 */
static int dsi_display_bind(struct device *dev,
		struct device *master, void *data)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dsi_encoder *dsi_encoder;
	struct drm_connector *connector;
	struct device_node *dev_node;
	struct platform_device *pdev;
	struct dsi_display *display;
	struct drm_encoder *encoder;
	struct drm_device *drm_dev;
	struct dpu_kms *dpu_kms;
	struct device_node *panel_node;
	int ret = 0;

	pdev = to_platform_device(dev);
	if (!dev || !pdev || !master) {
		DSI_ERROR("invalid param(s), dev %pK, pdev %pK, master %pK\n",
				dev, pdev, master);
		return -EINVAL;
	}
	DSI_DEBUG("%s enter\n", of_node_full_name(pdev->dev.of_node));

	drm_dev = dev_get_drvdata(master);
	display = platform_get_drvdata(pdev);
	if (!drm_dev || !display) {
		DSI_ERROR("invalid param(s), drm_dev %pK, display %pK\n",
				drm_dev, display);
		return -EINVAL;
	}

	dpu_drm_dev = container_of(drm_dev, struct dpu_drm_device, drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dev_node = display->pdev->dev.of_node;
	ret = dsi_display_panel_create(display, dev_node);
	if (ret) {
		DSI_ERROR("create panel failed, ret =%d\n", ret);
		return ret;
	}
	dsi_display_pipe_mixer_id_init(display, dev_node);

	ret = dsi_display_panel_lockdown_info_init(display, dev_node);
	if (ret)
		DSI_ERROR("getlockdown info failed, ret =%d\n", ret);

#ifdef MI_DISPLAY_MODIFY
	ret = dsi_display_panel_wp_info_init(display, dev_node);
	if (ret)
		DSI_ERROR("get wp info failed, ret =%d\n", ret);

	ret = dsi_display_panel_cell_id_init(display, dev_node);
	if (ret)
		DSI_ERROR("get cell id failed, ret =%d\n", ret);
#endif

	dsi_display_info_init(display, &display->display_info);
	dsi_display_tmg_cfg_init(display, &display->tmg_cfg);

	ret = dsi_host_init(&display->host, &display->pdev->dev);
	if (ret) {
		DSI_ERROR("failed to init host\n");
		goto error_release_panel;
	}
	display->panel->host = &display->host;
	display->panel->mipi_device.host = &display->host;

	encoder = dsi_encoder_create(drm_dev, display);
	if (IS_ERR_OR_NULL(encoder)) {
		DSI_ERROR("create encoder failed");
		goto error_release_host;
	}

	connector = dsi_connector_create(drm_dev, encoder, display);
	if (!connector) {
		DSI_ERROR("create dsi connector failed\n");
		dsi_encoder_destroy(encoder);
		goto error_release_encoder;
	}

	dsi_encoder = to_dsi_encoder(encoder);
	dsi_encoder->connector = connector;
	ret = drm_connector_attach_encoder(connector, encoder);
	if (ret) {
		DSI_ERROR("failed to attach drm_encoder\n");
		goto error_release_connector;
	}

	display->connector = connector;
	/* init backlight */
	ret = dsi_backlight_init(display);
	if (ret) {
		DSI_ERROR("failed to init backlight\n");
		goto error_release_connector;
	}

	ret = dsi_power_mgr_init(display);
	if (ret) {
		DSI_ERROR("failed to do dsi power mgr init\n");
		goto error_release_backlight;
	}

	ret = dsi_panel_power_mgr_init(&display->dsi_panel_power_mgr);
	if (ret) {
		DSI_ERROR("failed to do dsi panel power mgr init\n");
		goto error_release_dsi_power_mgr;
	}

	ret = dsi_display_post_init(&dpu_kms->res_mgr_ctx->dpu_cap.dpu_mem);
	if (ret) {
		DSI_ERROR("failed to post init dsi display, ret %d\n", ret);
		goto error_release_panel_power_mgr;
	}

	ret = dsi_mipi_freq_init(display);
	if (ret) {
		DSI_ERROR("failed to init mipi dyn freq\n");
		goto error_release_panel_power_mgr;
	}

	panel_node = dsi_display_panel_node_get(dev_node);
	ret = dsi_esd_init(display, panel_node);
	if (ret) {
		DSI_ERROR("failed to init esd, ret %d\n", ret);
		of_node_put(panel_node);
		panel_node = NULL;
		goto error_deinit_mipi_freq;
	}
	of_node_put(panel_node);
	panel_node = NULL;

	dpu_obuf_scene_trigger_dsi_port(
			(display->display_info.is_dual_port || dsi_connected_display_count_get() > 1) ?
			DPU_OBUF_SCENE_DSI_PORT_DUAL : DPU_OBUF_SCENE_DSI_PORT_SINGLE);

	ret = dsi_cmd_send_init(display);
	if (ret) {
		DSI_ERROR("failed to init dsi cmd send, ret %d\n", ret);
		goto error_deinit_mipi_freq;
	}

	ret = dsi_cmd_mgr_init(display);
	if (ret) {
		DSI_ERROR("failed to init dsi cmd mgr, ret %d\n", ret);
		goto error_deinit_cmd_send;
	}

	ret = dsi_video_read_back_init(display);
	if (ret) {
		DSI_ERROR("failed to init video bta, ret %d\n", ret);
		goto error_deinit_mgr_deinit;
	}

	ret = dsi_deeplp11_alloc(display);
	if (ret) {
		DSI_ERROR("failed to init deeplp11, ret %d\n", ret);
		goto error_deinit_video_read_back;
	}

#ifdef MI_DISPLAY_MODIFY
	ret = mi_disp_feature_attach_display(display,
			display->display_type, MI_INTF_DSI);
	if (ret) {
		DISP_ERROR("failed to attach %s display(%s intf)\n",
			dsi_display_type_name_get(display),
			get_disp_intf_type_name(MI_INTF_DSI));
		goto error;
	}
#endif

	return 0;

#ifdef MI_DISPLAY_MODIFY
error:
	dsi_deeplp11_free(display);
#endif
error_deinit_video_read_back:
	dsi_video_read_back_deinit(display);
error_deinit_mgr_deinit:
	dsi_cmd_mgr_deinit(display);
error_deinit_cmd_send:
	dsi_cmd_send_deinit(display);
error_deinit_mipi_freq:
	dsi_mipi_freq_deinit(display);
error_release_panel_power_mgr:
	dsi_panel_power_mgr_deinit(display->dsi_panel_power_mgr);
error_release_dsi_power_mgr:
	dsi_power_mgr_deinit();
error_release_backlight:
	dsi_backlight_deinit(display);
error_release_connector:
	dsi_connector_destroy(connector);
error_release_encoder:
	dsi_encoder_destroy(encoder);
error_release_panel:
	dsi_panel_destroy(display->panel);
error_release_host:
	(void)dsi_host_deinit(&display->host);
	return ret;
}

static void dsi_display_unbind(struct device *dev,
		struct device *master, void *data)
{
	struct platform_device *pdev;
	struct dsi_display *display;
#ifdef MI_DISPLAY_MODIFY
	int rc = 0;
#endif

	if (!dev || !master) {
		DSI_ERROR("invalid param(s)\n");
		return;
	}

	pdev = to_platform_device(dev);
	display = platform_get_drvdata(pdev);
	if (!display) {
		DSI_ERROR("invalid display\n");
		return;
	}

	dsi_deeplp11_free(display);

	dsi_esd_deinit(display);

	dsi_video_read_back_deinit(display);

	dsi_cmd_mgr_deinit(display);

	dsi_cmd_send_deinit(display);

	dsi_mipi_freq_deinit(display);

#ifdef MI_DISPLAY_MODIFY
	rc = mi_disp_feature_detach_display(display,
			display->display_type, MI_INTF_DSI);
	if (rc) {
		DISP_ERROR("failed to detach %s display(%s intf)\n",
			dsi_display_type_name_get(display),
			get_disp_intf_type_name(MI_INTF_DSI));
	}
#endif
	dsi_power_mgr_deinit();

	dsi_panel_power_mgr_deinit(display->dsi_panel_power_mgr);

	dsi_backlight_deinit(display);

	display->panel->host = NULL;
	display->panel->mipi_device.host = NULL;
	dsi_host_deinit(&display->host);

	dsi_panel_destroy(display->panel);

	DSI_DEBUG("dsi unbind\n");
}

static const struct component_ops dsi_display_comp_ops = {
	.bind = dsi_display_bind,
	.unbind = dsi_display_unbind,
};

static int dsi_display_init(struct dsi_display *display)
{
	struct platform_device *pdev = display->pdev;
	int ret = 0;

	mutex_init(&display->display_lock);

	/* parse display type */
	dsi_display_type_parse(display, pdev);

	/* create port/tmg/panel object */
	dsi_display_lock(display);
	ret = dsi_display_resource_init(display);
	dsi_display_unlock(display);
	if (ret) {
		DSI_ERROR("failed to initialize resources, ret=%d\n", ret);
		goto exit;
	}
exit:
	return ret;
}

static void dsi_display_deinit(struct dsi_display *display)
{
	dsi_display_lock(display);
	dsi_display_resource_deinit(display);
	dsi_display_unlock(display);
}

static int dsi_display_device_probe(struct platform_device *pdev)
{
	struct dsi_display *display = NULL;
	int ret = 0;

	if (!pdev || !pdev->dev.of_node) {
		DSI_ERROR("pdev not found\n");
		return -ENODEV;
	}

	DSI_DEBUG("%s enter\n", of_node_full_name(pdev->dev.of_node));

	display = kzalloc(sizeof(*display), GFP_KERNEL);
	if (!display)
		return -ENOMEM;

	display->pdev = pdev;
	platform_set_drvdata(pdev, display);

	ret = dsi_display_init(display);
	if (ret) {
		DSI_ERROR("init display object failed\n");
		goto error;
	}

	disp_slots[display->display_type] = display;

	ret = component_add(&pdev->dev, &dsi_display_comp_ops);
	if (ret) {
		DSI_ERROR("component add failed, ret=%d\n", ret);
		goto error_deinit;
	}

	g_dsi_connected_display_count++;

	return 0;

error_deinit:
	dsi_display_deinit(display);
error:
	kfree(display);
	platform_set_drvdata(pdev, NULL);
	return ret;
}

static void dsi_display_device_remove(struct platform_device *pdev)
{
	struct dsi_display *display;

	if (!pdev) {
		DSI_ERROR("Invalid device\n");
		return;
	}

	display = platform_get_drvdata(pdev);

	dsi_display_deinit(display);

	component_del(&pdev->dev, &dsi_display_comp_ops);
	platform_set_drvdata(pdev, NULL);

	kfree(display);
}

static struct platform_driver dsi_display_platform_driver = {
	.probe = dsi_display_device_probe,
	.remove = dsi_display_device_remove,
	.driver = {
		.name = DSI_DISPLAY_DRV_NAME,
		.of_match_table = dsi_display_dt_match,
		.suppress_bind_attrs = true,
	},
};

int __init dsi_display_drv_register(void)
{
	int ret = 0;

#ifdef MI_DISPLAY_MODIFY
	mi_disp_feature_init();
#endif
	ret = dsi_phy_drv_register();
	if (ret) {
		DSI_ERROR("dsi phy driver failed to register\n");
		return ret;
	}

	ret = dsi_ctrl_drv_register();
	if (ret) {
		DSI_ERROR("dsi ctrl driver failed to register\n");
		return ret;
	}

	dsi_panel_event_notifier_init();

	ret = platform_driver_register(&dsi_display_platform_driver);
	if (ret) {
		DSI_ERROR("dsi display driver failed to register\n");
		return ret;
	}

#ifdef MI_DISPLAY_MODIFY
	ret = et5907mv_regulator_init();
	if (ret) {
		DSI_ERROR("et5907mv regulator i2c dev failed to init\n");
		ret = 0;
	}
#endif
	DSI_DEBUG("dsi disaply drv register success\n");

	return ret;
}

void __exit dsi_display_drv_unregister(void)
{
	platform_driver_unregister(&dsi_display_platform_driver);
	dsi_panel_event_notifier_deinit();
	dsi_ctrl_drv_unregister();
	dsi_phy_drv_unregister();
#ifdef MI_DISPLAY_MODIFY
	mi_disp_feature_deinit();
#endif
}

int dsi_display_finish(struct dsi_display *display)
{
	struct dsi_panel *panel;

	if (unlikely(!display)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display->is_te_tout = false;
	panel = display->panel;
	panel->panel_info.old_mode = panel->panel_info.current_mode;
	DSI_DEBUG("%s-display update old mode as %d\n",
			dsi_display_type_name_get(display),
			panel->panel_info.old_mode->timing.framerate);
	return 0;
}
