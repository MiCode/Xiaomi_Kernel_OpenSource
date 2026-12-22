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

#include <linux/device.h>
#include <linux/gpio/consumer.h>
#include <linux/of_gpio.h>
#include <linux/irqdesc.h>
#include <linux/slab.h>
#include <linux/irq.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/i2c.h>
#include <linux/string.h>

#include "dsi_panel_event_notifier.h"
#include "dpu_cont_display.h"
#include "dsi_panel.h"
#include "dsi_host.h"
#include "dpu_log.h"
#include "dpu_trace.h"
#include "dpu_hw_ulps.h"
#include "dsi_cmd_send.h"
#include "dsi_esd.h"

#ifdef MI_DISPLAY_MODIFY
#include "mi_disp_parser.h"
#include "mi_panel_id.h"
#include "mi_dsi_display.h"
#endif

#define CMD_SET_MIN_SIZE 7
#define UPDATE_INFO_MEMBER 3
#define FLAT_MODE_INFO_MEMBER 3
#define MAX_FPS_LIST_SIZE 32
#define PANEL_POWER_STATE_SIZE 2
#define RECHECK_TE_TIMEOUT_MS 300
#define READ_BACK_BUFFER_SIZE 256

static int dsi_panel_power_state_set(struct dsi_panel_power_supply *info, bool is_on_state);

void dsi_panel_vrr_dump(struct dsi_panel_mode *mode)
{
	struct dsi_panel_timing *timing;

	if (!mode) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	DSI_INFO("vrr type: %s, te mode:%s, skip_frame_num: %d\n",
			dsi_panel_vrr_type_name_get(mode->vrr_type),
			dsi_panel_te_mode_name_get(mode->te_mode),
			mode->skip_frame_num);

	DSI_INFO("cfg window mode:%s\n",
			dsi_cfg_window_mode_name_get(mode->cfg_window_mode));
	if (mode->cfg_window_mode == DSI_CFG_WINDOW_CWU)
		DSI_INFO("cwu_unit: %d, base_cwu_num: %d",
				mode->cwu_unit, mode->base_cwu_num);

	DSI_INFO("ddic_em: %d\n", mode->ddic_em_en);
	if (mode->ddic_em_en)
		DSI_INFO("act_skip_em_num: %d, blk_skip_em_num: %d\n",
				mode->act_skip_em_num,
				mode->blk_skip_em_num);

	timing = mode->cur_timing;
	DSI_INFO("Frame Rate:%d\n", timing->framerate);
	DSI_INFO("Hact:%d\n", timing->hdisplay);
	DSI_INFO("Vact:%d\n", timing->vdisplay);
	DSI_INFO("HPW:%d\n", timing->hpw);
	DSI_INFO("HFP:%d\n", timing->hfp);
	DSI_INFO("HBP:%d\n", timing->hbp);
	DSI_INFO("H Skew:%d\n", timing->h_skew);
	DSI_INFO("VPW:%d\n", timing->vpw);
	DSI_INFO("VFP:%d\n", timing->vfp);
	DSI_INFO("ETX_VFP:%d\n", timing->ext_vfp);
	DSI_INFO("VBP:%d\n", timing->vbp);
}

void dsi_cmd_set_dump(struct dsi_cmd_set *cmd_set)
{
	struct dsi_cmd_desc *cmd;
	int i, j;

	if (!cmd_set) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	DSI_DEBUG("cmd set %s info:\n", dsi_panel_cmd_set_name_get(cmd_set->type));
	DSI_DEBUG("type:%d\n", cmd_set->type);
	DSI_DEBUG("port_index:%d\n", cmd_set->port_index);
	DSI_DEBUG("payload_size:%d\n", cmd_set->payload_size);
	DSI_DEBUG("priority_level:%d\n", cmd_set->priority_level);
	DSI_DEBUG("delete_after_usage:%d\n", cmd_set->delete_after_usage);
	DSI_DEBUG("num_cmds:%d\n", cmd_set->num_cmds);
	for (i = 0; i < cmd_set->num_cmds; ++i) {
		cmd = &cmd_set->cmds[i];
		DSI_DEBUG("cmd[%d] tx_len: %zu\n", i, cmd->msg.tx_len);
		for (j = 0; j < cmd->msg.tx_len; j++)
			DSI_DEBUG("cmd[%d] tx_buf[%d]:0x%x\n", i, j, ((u8 *)cmd->msg.tx_buf)[j]);
	}
	DSI_DEBUG("num_infos:%d\n", cmd_set->num_infos);
	for (i = 0; i < cmd_set->num_infos; ++i) {
		DSI_DEBUG("info[%d] addr:0x%x, index:%d, len:%d\n",
				i, cmd_set->infos[i].addr,
				cmd_set->infos[i].index,
				cmd_set->infos[i].len);
	}

}

void dsi_panel_cmds_free(struct dsi_cmd_set *cmd_set)
{
	struct dsi_cmd_desc *cmd;
	int i;

	for (i = 0; i < cmd_set->num_cmds; i++) {
		cmd = &cmd_set->cmds[i];
		kfree(cmd->msg.tx_buf);
		kfree(cmd->msg.rx_buf);
	}

	kfree(cmd_set->cmds);
	cmd_set->cmds = NULL;
	cmd_set->num_cmds = 0;
}

static void dsi_cmd_set_content_free(struct dsi_cmd_set *cmd_set)
{
	if (cmd_set) {
		dsi_panel_cmds_free(cmd_set);
		kfree(cmd_set->infos);
		cmd_set->infos = NULL;
		cmd_set->num_infos = 0;
	}
}

void dsi_cmd_set_delete(struct dsi_cmd_set *cmd_set)
{
	if (cmd_set) {
		dsi_cmd_set_content_free(cmd_set);
		kfree(cmd_set);
	}
}

const struct dsi_cmd_set_info cmd_set_infos[DSI_CMD_SET_MAX] = {
	{
		"dsi-panel-common-command(generated dynamically)",
		"dsi-panel-common-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_CRITICAL,
	},
	{
		"dsi-panel-on-command",
		"dsi-panel-on-command-state",
		"dsi-panel-on-command-update",
		(const char *)NULL,
		PRIORITY_CRITICAL,
	},
	{
		"dsi-panel-off-command",
		"dsi-panel-off-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_HIGH,
	},
	{
		"dsi-panel-roi-command(generated dynamically)",
		"dsi-panel-roi-command-state(generated dynamically)",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_HIGH,
	},
	{
		"dsi-panel-timing-switch-command",
		"dsi-panel-timing-switch-command-state",
		"dsi-panel-timing-switch-command-update",
		(const char *)NULL,
		PRIORITY_HIGH,
	},
	{
		"dsi-panel-post-timing-switch-command",
		"dsi-panel-post-timing-switch-command-state",
		"dsi-panel-post-timing-switch-command-update",
		(const char *)NULL,
		PRIORITY_LOW,
	},
	{
		"dsi-panel-flat-mode-on-command",
		"dsi-panel-flat-mode-on-command-state",
		"dsi-panel-flat-mode-on-command-update",
		(const char *)NULL,
		PRIORITY_LOW,
	},
	{
		"dsi-panel-flat-mode-off-command",
		"dsi-panel-flat-mode-off-command-state",
		"dsi-panel-flat-mode-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"dsi-panel-backlight-command(generated dynamically)",
		"dsi-panel-backlight-command-state(generated dynamically)",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"dsi-panel-aod-on-command",
		"dsi-panel-aod-on-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"dsi-panel-aod-off-command",
		"dsi-panel-aod-off-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_LOW,
	},
	{
		"dsi-panel-status-command",
		"dsi-panel-status-command-state",
		"dsi-panel-status-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
#ifdef MI_DISPLAY_MODIFY
	{
		"mi,dsi-panel-dimmingon-command",
		"mi,dsi-panel-dimmingon-command-state",
		"mi,dsi-panel-dimmingon-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dimmingoff-command",
		"mi,dsi-panel-dimmingoff-command-state",
		"mi,dsi-panel-dimmingoff-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-apldimming-command",
		"mi,dsi-panel-apldimming-command-state",
		"mi,dsi-panel-apldimming-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-hbm-on-command",
		"mi,dsi-panel-hbm-on-command-state",
		"mi,dsi-panel-hbm-on-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-hbm-off-command",
		"mi,dsi-panel-hbm-off-command-state",
		"mi,dsi-panel-hbm-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-nolp-command",
		"mi,dsi-panel-nolp-command-state",
		"mi,dsi-panel-nolp-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-hbm-command",
		"mi,dsi-panel-doze-hbm-command-state",
		"mi,dsi-panel-doze-hbm-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-lbm-command",
		"mi,dsi-panel-doze-lbm-command-state",
		"mi,dsi-panel-doze-lbm-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-hbm-nolp-command",
		"mi,dsi-panel-doze-hbm-nolp-command-state",
		"mi,dsi-panel-doze-hbm-nolp-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-lbm-nolp-command",
		"mi,dsi-panel-doze-lbm-nolp-command-state",
		"mi,dsi-panel-doze-lbm-nolp-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-on-command",
		"mi,dsi-panel-flat-mode-on-command-state",
		"mi,dsi-panel-flat-mode-on-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-off-command",
		"mi,dsi-panel-flat-mode-off-command-state",
		"mi,dsi-panel-flat-mode-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-on-sec-command",
		"mi,dsi-panel-flat-mode-on-sec-command-state",
		"mi,dsi-panel-flat-mode-on-sec-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-off-sec-command",
		"mi,dsi-panel-flat-mode-off-sec-command-state",
		"mi,dsi-panel-flat-mode-off-sec-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-read-pre-command",
		"mi,dsi-panel-flat-mode-read-pre-command-state",
		"mi,dsi-panel-flat-mode-read-pre-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flat-mode-off-read-pre-command",
		"mi,dsi-panel-flat-mode-off-read-pre-command-state",
		"mi,dsi-panel-flat-mode-off-read-pre-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-on-command",
		"mi,dsi-panel-dc-on-command-state",
		"mi,dsi-panel-dc-on-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-off-command",
		"mi,dsi-panel-dc-off-command-state",
		"mi,dsi-panel-dc-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-low-dbv-dc-off-command",
		"mi,dsi-panel-low-dbv-dc-off-command-state",
		"mi,dsi-panel-low-dbv-dc-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-off-by-51-high-command",
		"mi,dsi-panel-dc-off-by-51-high-command-state",
		"mi,dsi-panel-dc-off-by-51-high-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-off-by-51-low-command",
		"mi,dsi-panel-dc-off-by-51-low-command-state",
		"mi,dsi-panel-dc-off-by-51-low-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-pwm-flicker-improvement-by-51-high-command",
		"mi,dsi-panel-pwm-flicker-improvement-by-51-high-command-state",
		"mi,dsi-panel-pwm-flicker-improvement-by-51-high-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-pwm-flicker-improvement-by-51-low-command",
		"mi,dsi-panel-pwm-flicker-improvement-by-51-low-command-state",
		"mi,dsi-panel-pwm-flicker-improvement-by-51-low-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-round-corner-on-command",
		"mi,dsi-panel-round-corner-on-command-state",
		"mi,dsi-panel-round-corner-on-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-round-corner-on-port0-command",
		"mi,dsi-panel-round-corner-on-port0-command-state",
		"mi,dsi-panel-round-corner-on-port0-command-update",
		"mi,dsi-panel-round-corner-on-port0-command-port",
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-round-corner-on-port1-command",
		"mi,dsi-panel-round-corner-on-port1-command-state",
		"mi,dsi-panel-round-corner-on-port1-command-update",
		"mi,dsi-panel-round-corner-on-port1-command-port",
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-round-corner-off-command",
		"mi,dsi-panel-round-corner-off-command-state",
		"mi,dsi-panel-round-corner-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-timing-switch-sec-command",
		"mi,dsi-panel-timing-switch-sec-command-state",
		"mi,dsi-panel-timing-switch-sec-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-to-off-command",
		"mi,dsi-panel-doze-to-off-command-state",
		"mi,dsi-panel-doze-to-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-param-read-state",
		"mi,dsi-panel-doze-param-read-state-state",
		"mi,dsi-panel-doze-param-read-state-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-doze-param-read-end-state",
		"mi,dsi-panel-doze-param-read-end-state-state",
		"mi,dsi-panel-doze-param-read-end-state-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-status-offset-command",
		"mi,dsi-panel-status-offset-command-state",
		"mi,dsi-panel-status-offset-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-status-after-command",
		"mi,dsi-panel-status-after-command-state",
		"mi,dsi-panel-status-after-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-build-id-read-command",
		"mi,dsi-panel-build-id-read-command-state",
		"mi,dsi-panel-build-id-read-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-build-id-sub-write1-command",
		"mi,dsi-panel-build-id-sub-write1-command-state",
		"mi,dsi-panel-build-id-sub-write1-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-build-id-sub-write2-command",
		"mi,dsi-panel-build-id-sub-write2-command-state",
		"mi,dsi-panel-build-id-sub-write2-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-build-id-sub-read-command",
		"mi,dsi-panel-build-id-sub-read-command-state",
		"mi,dsi-panel-build-id-sub-read-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-cell-id-read-command",
		"mi,dsi-panel-cell-id-read-command-state",
		"mi,dsi-panel-cell-id-read-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-cell-id-read-pre-tx-command",
		"mi,dsi-panel-cell-id-read-pre-tx-command-state",
		"mi,dsi-panel-cell-id-read-pre-tx-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-cell-id-read-after-tx-command",
		"mi,dsi-panel-cell-id-read-after-tx-command-state",
		"mi,dsi-panel-cell-id-read-after-tx-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-wp-read-command",
		"mi,dsi-panel-wp-read-command-state",
		"mi,dsi-panel-wp-read-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-wp-read-pre-tx-command",
		"mi,dsi-panel-wp-read-pre-tx-command-state",
		"mi,dsi-panel-wp-read-pre-tx-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"dsi-panel-lockdown-info-read-command",
		"dsi-panel-lockdown-info-read-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"dsi-panel-lockdown-info-read-pre-tx-command",
		"dsi-panel-lockdown-info-read-pre-tx-command-state",
		(const char *)NULL,
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flatmode-status-command",
		"mi,dsi-panel-flatmode-status-command-state",
		"mi,dsi-panel-flatmode-status-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flatmode-status-offset-command",
		"mi,dsi-panel-flatmode-status-offset-command-state",
		"mi,dsi-panel-flatmode-status-offset-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-flatmode-status-offset-end-command",
		"mi,dsi-panel-flatmode-status-offset-end-command-state",
		"mi,dsi-panel-flatmode-status-offset-end-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-timing-switch-from-auto-mode-command",
		"mi,dsi-panel-timing-switch-from-auto-mode-command-state",
		"mi,dsi-panel-timing-switch-from-auto-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-timing-switch-from-skip-mode-command",
		"mi,dsi-panel-timing-switch-from-skip-mode-command-state",
		"mi,dsi-panel-timing-switch-from-skip-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-timing-switch-from-normal-mode-command",
		"mi,dsi-panel-timing-switch-from-normal-mode-command-state",
		"mi,dsi-panel-timing-switch-from-normal-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-demura-hbm-command",
		"mi,dsi-panel-demura-hbm-command-state",
		"mi,dsi-panel-demura-hbm-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-demura-lbm-command",
		"mi,dsi-panel-demura-lbm-command-state",
		"mi,dsi-panel-demura-lbm-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-csc-by-temper-comp-off-mode-command",
		"mi,dsi-panel-csc-by-temper-comp-off-mode-command-state",
		"mi,dsi-panel-csc-by-temper-comp-off-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-csc-by-temper-comp-32-36-mode-command",
		"mi,dsi-panel-csc-by-temper-comp-32-36-mode-command-state",
		"mi,dsi-panel-csc-by-temper-comp-32-36-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-csc-by-temper-comp-36-40-mode-command",
		"mi,dsi-panel-csc-by-temper-comp-36-40-mode-command-state",
		"mi,dsi-panel-csc-by-temper-comp-36-40-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-csc-by-temper-comp-40-mode-command",
		"mi,dsi-panel-csc-by-temper-comp-40-mode-command-state",
		"mi,dsi-panel-csc-by-temper-comp-40-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-csc-by-temper-comp-45-mode-command",
		"mi,dsi-panel-csc-by-temper-comp-45-mode-command-state",
		"mi,dsi-panel-csc-by-temper-comp-45-mode-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-off-command",
		"mi,dsi-dbi-dc-off-command-state",
		"mi,dsi-dbi-dc-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp1-command",
		"mi,dsi-dbi-dc-temp1-command-state",
		"mi,dsi-dbi-dc-temp1-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp2-command",
		"mi,dsi-dbi-dc-temp2-command-state",
		"mi,dsi-dbi-dc-temp2-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp3-command",
		"mi,dsi-dbi-dc-temp3-command-state",
		"mi,dsi-dbi-dc-temp3-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp4-command",
		"mi,dsi-dbi-dc-temp4-command-state",
		"mi,dsi-dbi-dc-temp4-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp5-command",
		"mi,dsi-dbi-dc-temp5-command-state",
		"mi,dsi-dbi-dc-temp5-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-dc-temp6-command",
		"mi,dsi-dbi-dc-temp6-command-state",
		"mi,dsi-dbi-dc-temp6-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-off-command",
		"mi,dsi-dbi-pwm-off-command-state",
		"mi,dsi-dbi-pwm-off-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp1-command",
		"mi,dsi-dbi-pwm-temp1-command-state",
		"mi,dsi-dbi-pwm-temp1-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp2-command",
		"mi,dsi-dbi-pwm-temp2-command-state",
		"mi,dsi-dbi-pwm-temp2-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp3-command",
		"mi,dsi-dbi-pwm-temp3-command-state",
		"mi,dsi-dbi-pwm-temp3-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp4-command",
		"mi,dsi-dbi-pwm-temp4-command-state",
		"mi,dsi-dbi-pwm-temp4-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp5-command",
		"mi,dsi-dbi-pwm-temp5-command-state",
		"mi,dsi-dbi-pwm-temp5-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-dbi-pwm-temp6-command",
		"mi,dsi-dbi-pwm-temp6-command-state",
		"mi,dsi-dbi-pwm-temp6-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,mdss-dsi-cabcuion-command",
		"mi,mdss-dsi-cabcuion-command-state",
		"mi,mdss-dsi-cabcuion-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,mdss-dsi-cabcstillon-command",
		"mi,mdss-dsi-cabcstillon-command-state",
		"mi,mdss-dsi-cabcstillon-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,mdss-dsi-cabcmovieon-command",
		"mi,mdss-dsi-cabcmovieon-command-state",
		"mi,mdss-dsi-cabcmovieon-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,mdss-dsi-cabcoff-command",
		"mi,mdss-dsi-cabcoff-command-state",
		"mi,mdss-dsi-cabcoff-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-xeq-sync-command",
		"mi,dsi-panel-xeq-sync-command-state",
		"mi,dsi-panel-xeq-sync-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-sync-read-command",
		"mi,dsi-panel-dc-sync-read-command-state",
		"mi,dsi-panel-dc-sync-read-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-sync-read-pre-tx-command",
		"mi,dsi-panel-dc-sync-read-pre-tx-command-state",
		"mi,dsi-panel-dc-sync-read-pre-tx-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-on-sec-part-command",
		"mi,dsi-panel-dc-on-sec-part-command-state",
		"mi,dsi-panel-dc-on-sec-part-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-dc-off-sec-part-command",
		"mi,dsi-panel-dc-off-sec-part-command-state",
		"mi,dsi-panel-dc-off-sec-part-command-update",
		(const char *)NULL,
		PRIORITY_NORMAL,
	},
	{
		"mi,dsi-panel-timing-switch-for-dc-pwm-switch-command",
		"mi,dsi-panel-timing-switch-for-dc-pwm-switch-command-state",
		"mi,dsi-panel-timing-switch-for-dc-pwm-switch-command-update",
		(const char *)NULL,
		PRIORITY_HIGH,
	},
	{
		"mi,dsi-panel-timing-switch-for-90hz-switch-command",
		"mi,dsi-panel-timing-switch-for-90hz-switch-command-state",
		"mi,dsi-panel-timing-switch-for-90hz-switch-command-update",
		(const char *)NULL,
		PRIORITY_HIGH,
	},
#endif
};

enum dsi_cmd_set_priority dsi_cmd_set_priority_get(enum dsi_cmd_set_type type)
{
	return cmd_set_infos[type].priority;
}


void dsi_panel_mode_update(struct dsi_panel *panel,
		struct dsi_panel_mode *new_mode)
{
	if (!panel || !new_mode) {
		DSI_ERROR("get invalid parameters, %pK, %pK\n", panel, new_mode);
		return;
	}

	/* if UEFI is disabled, set old_mode = new_mode in first frame */
	if (!panel->panel_info.old_mode)
		panel->panel_info.old_mode = new_mode;

	panel->panel_info.current_mode = new_mode;
	if (panel->display)
		dpu_idle_fps_update(panel->display->display_type, new_mode->timing.framerate);
	DPU_DEBUG("update panel mode to %u fps\n", new_mode->timing.framerate);
}

inline void dsi_panel_lock(struct dsi_panel *panel)
{
	static int count;

	DSI_DEBUG("request panel lock %d\n", count);
	mutex_lock(&panel->panel_lock);
	count++;
}

inline void dsi_panel_unlock(struct dsi_panel *panel)
{
	static int count;

	DSI_DEBUG("release panel lock %d\n", count);
	mutex_unlock(&panel->panel_lock);
	count++;
}

int dsi_panel_power_mgr_init(struct dsi_panel_power_mgr **power_mgr)
{
	struct dsi_panel_power_mgr *dsi_panel_power_mgr;
	int ret = 0;

	if (*power_mgr) {
		POWER_ERROR("dsi panel power manager has been initialized\n");
		return -EINVAL;
	}

	dsi_panel_power_mgr = kzalloc(sizeof(struct dsi_panel_power_mgr), GFP_KERNEL);
	if (!dsi_panel_power_mgr) {
		DSI_ERROR("dsi_panel_power_mgr alloc failed!\n");
		return -ENOMEM;
	}

	dsi_panel_power_mgr->count = 0;
	mutex_init(&dsi_panel_power_mgr->lock);

	*power_mgr = dsi_panel_power_mgr;

	return ret;
}

void dsi_panel_power_mgr_deinit(struct dsi_panel_power_mgr *power_mgr)
{
	if (!power_mgr) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	mutex_destroy(&power_mgr->lock);
	kfree(power_mgr);
	power_mgr = NULL;
}

uint8_t dsi_panel_power_reg_read(struct dsi_panel *panel, uint8_t addr,
		uint8_t size)
{
	uint8_t payload_rx[READ_BACK_BUFFER_SIZE] = {0};
	struct dsi_cmd_desc cmd_desc = {0};
	struct dsi_cmd_set cmd_set = {0};
	uint8_t *payload_r;
	uint32_t ret = 0, i;
	uint8_t value = 0;

	if (!panel->panel_info.host_info.bta_en) {
		DSI_DEBUG("bta is disabled, no need to read power reg\n");
		return 0;
	}

	dsi_panel_lock(panel);

	if (!dsi_panel_initialized(panel)) {
		DSI_INFO("panel is not initialized\n");
		dsi_panel_unlock(panel);
		return 0;
	}

	payload_r = kzalloc(sizeof(uint8_t), GFP_KERNEL);
	payload_r[0] = addr;

	cmd_set.cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set.type = DSI_CMD_SET_COMMON;
	cmd_set.num_infos = 0;
	cmd_set.num_cmds = 1;
	cmd_set.port_index = DSI_PORT_MAX;
	cmd_set.cmds = &cmd_desc;
	cmd_set.payload_size = 1;

	cmd_desc.msg.channel = 0;
	cmd_desc.msg.flags   = MIPI_DSI_MSG_USE_LPM;
	cmd_desc.msg.tx_len  = 1;
	cmd_desc.msg.tx_buf  = payload_r;
	cmd_desc.msg.rx_len  = size;
	cmd_desc.msg.rx_buf  = payload_rx;
	cmd_desc.msg.type    = 0x14;

	ret = dsi_cmd_set_send(panel->display, DSI_CMD_SET_COMMON, &cmd_set, USE_CPU);
	if (!ret) {
		for (i = 0; i < cmd_desc.msg.rx_len; i++)
			DSI_INFO("[%s] panel reg 0x%x: 0x%x\n", panel->panel_info.name,
				payload_r[0], ((uint8_t *)cmd_desc.msg.rx_buf)[i]);
	} else {
		DSI_ERROR("failed to read panel reg 0x%x\n", addr);
	}

	value = ((uint8_t *)cmd_desc.msg.rx_buf)[0];
	kfree(payload_r);

	dsi_panel_unlock(panel);

	return value;
}

int dsi_panel_cmd_set_update(struct dsi_cmd_set *cmd_set,
		u8 info_index, u8 *data_buf, u32 data_len)
{
	struct dsi_cmd_set_update_info *info;
	size_t tx_len;
	u8 *tx_buf;
	int i;

	if (!cmd_set || !cmd_set->infos || !data_buf || !data_len) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	if (!cmd_set->num_cmds || !cmd_set->num_infos) {
		DSI_ERROR("num cmds:%d, num infos:%d\n",
				cmd_set->num_cmds, cmd_set->num_infos);
		return -EINVAL;
	}

	info = &cmd_set->infos[info_index];
	if (info->index >= cmd_set->num_cmds) {
		DSI_ERROR("cmd index:%d, num cmds:%d\n",
				info->index, cmd_set->num_cmds);
		return -EINVAL;
	}

	tx_buf = (u8 *)cmd_set->cmds[info->index].msg.tx_buf;
	tx_len = cmd_set->cmds[info->index].msg.tx_len;
	if (!tx_buf) {
		DSI_ERROR("invalid tx buffer");
		return -EINVAL;
	}

	if (tx_buf[0] != info->addr || tx_len < info->len) {
		DSI_ERROR("buf[0]:0x%X, info addr:0x%X, tx len:%zu, info len:%d",
				tx_buf[0], info->addr, tx_len, info->len);
		return -EINVAL;
	}

	memcpy(&tx_buf[1], data_buf, info->len);
	for (i = 0; i < tx_len; i++)
		DSI_DEBUG("tx_buf[%d]: 0x%x", i, tx_buf[i]);

	return 0;

}

int dsi_panel_cmd_set_gamma_cfg_update(struct dsi_panel *panel,
		enum dsi_cmd_set_type type)
{
	struct dsi_panel_flat_mode_info *flat_mode_info;
	struct dsi_cmd_set_update_info *info;
	struct dsi_panel_mode *current_mode;
	struct dsi_cmd_set *cmd_set;
	u8 gamma;
	int i, j;

	if (!panel || !panel->panel_info.current_mode) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	current_mode = panel->panel_info.current_mode;
	cmd_set = &current_mode->cmd_sets[type];
	if (!cmd_set->num_infos || !current_mode->flat_mode_info_num) {
		DSI_DEBUG("no update info or flat mode info %d, %d\n",
				cmd_set->num_infos,
				current_mode->flat_mode_info_num);
		return 0;
	}

	/* TODO: update flat mode status when flat mode feature is ready */
	for (i = 0; i < cmd_set->num_infos; ++i) {
		info = &cmd_set->infos[i];
		for (j = 0; j < current_mode->flat_mode_info_num; ++j) {
			flat_mode_info = &current_mode->flat_mode_infos[i];
			if (flat_mode_info->mipi_addr == info->addr) {
				gamma = flat_mode_info->flat_off_gamma;
				dsi_panel_cmd_set_update(cmd_set, i,
						&gamma, sizeof(gamma));
				DSI_DEBUG("mipi addr: %d, gamma: %u\n",
						info->addr, gamma);
			}
			DSI_DEBUG("%d %d\n", flat_mode_info->mipi_addr, info->addr);
		}
	}

	return 0;
}

int dsi_panel_timing_switch(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_timing_switch(panel);
#else
	dsi_panel_cmd_set_gamma_cfg_update(panel, DSI_CMD_SET_TIMING_SWITCH);
	ret = dsi_cmd_set_send(panel->display,
			DSI_CMD_SET_TIMING_SWITCH,
			NULL,
			DSI_CMDLIST_WRITE);
	if (ret)
		DSI_ERROR("failed to send timing switch command rc:%d\n", ret);
#endif

	DSI_DEBUG("switch panel timing success\n");
	return ret;
}

int dsi_panel_post_timing_switch(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	dsi_panel_cmd_set_gamma_cfg_update(panel, DSI_CMD_SET_POST_TIMING_SWITCH);

	ret = dsi_cmd_set_send(panel->display,
			DSI_CMD_SET_POST_TIMING_SWITCH,
			NULL,
			DSI_CMDLIST_WRITE);
	if (ret)
		DSI_ERROR("failed to send post timing switch command rc:%d\n",
				ret);

	DSI_DEBUG("post switch panel timing success\n");
	return ret;
}

static void dsi_panel_convert_to_panel_mode(struct drm_display_mode *drm_mode,
		struct dsi_panel_mode *panel_mode)
{
	if (!drm_mode) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	panel_mode->timing.framerate = drm_mode_vrefresh(drm_mode);

	panel_mode->timing.hdisplay = drm_mode->hdisplay;
	panel_mode->timing.hbp = drm_mode->htotal - drm_mode->hsync_end;
	panel_mode->timing.hpw = drm_mode->hsync_end - drm_mode->hsync_start;
	panel_mode->timing.hfp = drm_mode->hsync_start - drm_mode->hdisplay;
	panel_mode->timing.h_skew = drm_mode->hskew;

	panel_mode->timing.vdisplay = drm_mode->vdisplay;
	panel_mode->timing.vbp = drm_mode->vtotal - drm_mode->vsync_end;
	panel_mode->timing.vpw = drm_mode->vsync_end - drm_mode->vsync_start;
	panel_mode->timing.vfp = drm_mode->vsync_start - drm_mode->vdisplay;
}

static bool dsi_panel_mode_timing_compare(struct dsi_panel_mode *mode1,
		struct dsi_panel_mode *mode2)
{
	if (!mode1 || !mode2)
		return false;

	if (mode1->timing.hdisplay == mode2->timing.hdisplay &&
			mode1->timing.vdisplay == mode2->timing.vdisplay &&
			mode1->timing.framerate == mode2->timing.framerate &&
			mode1->timing.hbp == mode2->timing.hbp &&
			mode1->timing.hpw == mode2->timing.hpw &&
			mode1->timing.hfp == mode2->timing.hfp &&
			mode1->timing.h_skew == mode2->timing.h_skew &&
			mode1->timing.vbp == mode2->timing.vbp &&
			mode1->timing.vpw == mode2->timing.vpw &&
			mode1->timing.vfp == mode2->timing.vfp) {
		return true;
	}

	return false;
}

int dsi_panel_mode_search(struct dsi_panel *panel,
		struct drm_display_mode *drm_mode,
		struct dsi_panel_mode **result)
{
	struct dsi_panel_mode *mode, target_mode;
	struct dsi_panel_info *panel_info;
	int ret = -EINVAL;
	int i;

	if (!panel || !drm_mode || !panel->panel_info.modes) {
		DSI_ERROR("inalid parameters\n");
		return ret;
	}

	panel_info = &panel->panel_info;
	dsi_panel_convert_to_panel_mode(drm_mode, &target_mode);

	/* adjust hdisplay for sbs mode */
	if (panel_info->host_info.sbs_en)
		target_mode.timing.hdisplay /= DSI_PORT_MAX;

	for (i = 0; i < panel->panel_info.num_modes; i++) {
		mode = &panel->panel_info.modes[i];
		if (dsi_panel_mode_timing_compare(mode, &target_mode)) {
			*result = mode;
			ret = 0;
			DSI_DEBUG("set mode %d success\n", i);
			dsi_panel_timing_dump(mode->cur_timing);
			break;
		}
	}

	return ret;
}

int dsi_panel_doze(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	dsi_panel_lock(panel);

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_set_doze(panel);
#endif
	dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_BLANK_LP, panel);

	DPU_DEBUG("dsi panel enter doze");

	dsi_panel_unlock(panel);
	return ret;
}

int dsi_panel_doze_suspend(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	dsi_panel_lock(panel);

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_set_doze_suspend(panel);
#endif
	dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_BLANK, panel);

	DPU_DEBUG("dsi panel enter doze suspend");

	dsi_panel_unlock(panel);
	return ret;
}

int dsi_panel_exit_lp_locked(struct dsi_panel *panel, u8 trans_type)
{
	int ret = 0;
#ifdef MI_DISPLAY_MODIFY
	struct mi_dsi_panel_cfg *mi_cfg;
#endif

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &panel->mi_panel.mi_cfg;
	if (trans_type == USE_CPU &&
			(mi_get_panel_id(mi_cfg->mi_panel_id) == O80_PANEL_PA ||
			mi_get_panel_id(mi_cfg->mi_panel_id) == O80_PANEL_PB)) {
		DSI_DEBUG("O80 panel, skip exit low power by cpu\n");
		return 0;
	}

	mi_dsi_panel_exit_lp_locked(panel, trans_type);
#endif
	dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_UNBLANK, panel);

	DPU_DEBUG("dsi panel exit low power");

	return ret;
}

static __maybe_unused int dsi_panel_te_scanline_update(struct dsi_panel *panel)
{
	struct dsi_cmd_set_update_info *info;
	struct dsi_panel_mode *current_mode;
	struct dsi_cmd_set *cmd_set;
	u8 te_scanline[2];
	int i;

	if (!panel || !panel->panel_info.current_mode) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	current_mode = panel->panel_info.current_mode;
	cmd_set = &current_mode->cmd_sets[DSI_CMD_SET_ON];
	if (!cmd_set->num_infos || panel->panel_info.te_scanline < 0) {
		DSI_DEBUG("no update info or te_scanline %d\n",
				cmd_set->num_infos);
		return 0;
	}

	for (i = 0; i < cmd_set->num_infos; ++i) {
		info = &cmd_set->infos[i];
		if (info->addr == MIPI_DCS_SET_TE_SCANLINE) {
			te_scanline[0] = (panel->panel_info.te_scanline & 0xFF00) >> 8;
			te_scanline[1] = panel->panel_info.te_scanline & 0xFF;
			dsi_panel_cmd_set_update(cmd_set, i,
					te_scanline, sizeof(te_scanline));
			DSI_DEBUG("mipi addr: 0x%x, te_scanline: 0x%x\n",
					info->addr, (panel->panel_info.te_scanline & 0xFFFF));
		}
	}

	return 0;
}

void dsi_panel_dead_notify(struct dsi_display *display)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_device *drm_dev;
	struct dsi_panel *panel;
	struct dpu_drm_event_notify event;
	bool dead;

	if (unlikely(!display) || !display->connector) {
		DSI_ERROR("invalid pramter\n");
		return;
	}

	panel = display->panel;
	if (atomic_read(&panel->panel_dead)) {
		DSI_INFO("%s display already in panel_dead status\n",
				dsi_display_type_name_get(display));
		return;
	}
#ifdef MI_DISPLAY_MODIFY
	if (panel->mi_panel.mi_cfg.disable_report_panel_dead) {
		DSI_INFO("%s display disable report panel dead\n",
				dsi_display_type_name_get(display));
		return;
	}
	panel->mi_panel.mi_cfg.panel_dead_flag = true;
#endif
	atomic_set(&panel->panel_dead, 1);
	dead = true;

	drm_dev = dev_get_drvdata(display->backlight.bl_device->dev.parent);
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	/* TODO: add DRM_PRIVATE_EVENT_PRIMARY/SECDONARY_PANEL_DEAD */
	event.type = DRM_PRIVATE_EVENT_PANEL_DEAD;
	event.length = sizeof(bool);
	event.object_id = display->connector->base.id;
	event.object_type = DRM_MODE_OBJECT_CONNECTOR;

	dpu_drm_event_notify(drm_dev, &event, (u8 *)&dead);
	DSI_INFO("Panel status error, notify for %s display\n",
			dsi_display_type_name_get(display));
}

int dsi_panel_enable(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	dsi_panel_lock(panel);

	/* clear the panel dead pending status */
	dsi_esd_recovery_state_clear(panel->display->esd);

	dsi_panel_te_scanline_update(panel);

	ret = dsi_cmd_set_send(panel->display, DSI_CMD_SET_ON, NULL, USE_CPU);
	if (ret) {
		DSI_ERROR("failed to send DSI_CMD_SET_ON cmds\n");
		goto error;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_enable(panel);
#endif

	panel->initialized = true;
	atomic_set(&panel->panel_dead, 0);

	dsi_panel_unlock(panel);

	dsi_esd_ctrl(panel->display, true);

	return 0;
error:
	panel->initialized = false;
	dsi_panel_unlock(panel);
	return ret;
}

int dsi_panel_disable(struct dsi_panel *panel)
{
	int ret = 0;

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	dsi_panel_event_notifier_trigger(DRM_PANEL_EVENT_BLANK, panel);
	dsi_esd_ctrl(panel->display, false);

	dsi_backlight_power_off(&panel->display->backlight);
	DSI_DEBUG("backlight power off before display off cmd\n");

	dsi_panel_lock(panel);
	panel->initialized = false;
	ret = dsi_cmd_set_send(panel->display, DSI_CMD_SET_OFF, NULL, USE_CPU);
	if (ret) {
		DSI_ERROR("failed to send DSI_CMD_SET_OFF cmds\n");
		goto error;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_disable(panel);
#endif

	atomic_set(&panel->panel_dead, 0);
error:
	dsi_panel_unlock(panel);
	return ret;
}

void dsi_panel_timing_dump(struct dsi_panel_timing *panel_timing)
{
	if (!panel_timing) {
		DSI_ERROR("get null panel timing\n");
		return;
	}

	DSI_DEBUG("--------------------Panel Timing--------------------\n");
	DSI_DEBUG("Frame Rate:%d\n", panel_timing->framerate);
	DSI_DEBUG("TE Rate:%d\n", panel_timing->te_rate);
	DSI_DEBUG("Base Rate:%d\n", panel_timing->base_rate);
	DSI_DEBUG("Avr Step Rate:%d\n", panel_timing->avr_step_rate);
	DSI_DEBUG("Hact:%d\n", panel_timing->hdisplay);
	DSI_DEBUG("Vact:%d\n", panel_timing->vdisplay);
	DSI_DEBUG("HPW:%d\n", panel_timing->hpw);
	DSI_DEBUG("HFP:%d\n", panel_timing->hfp);
	DSI_DEBUG("HBP:%d\n", panel_timing->hbp);
	DSI_DEBUG("H Skew:%d\n", panel_timing->h_skew);
	DSI_DEBUG("VPW:%d\n", panel_timing->vpw);
	DSI_DEBUG("VFP:%d\n", panel_timing->vfp);
	DSI_DEBUG("EXT_VFP:%d\n", panel_timing->ext_vfp);
	DSI_DEBUG("VBP:%d\n", panel_timing->vbp);
	DSI_DEBUG("--------------------Panel Timing--------------------\n");
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
int dsi_panel_mode_validate(struct dsi_panel *panel,
		struct drm_display_mode *drm_mode)
#else
int dsi_panel_mode_validate(struct dsi_panel *panel,
		const struct drm_display_mode *drm_mode)
#endif
{
	return 0;
}

static void __maybe_unused dsi_drm_mode_dump(struct drm_display_mode *drm_mode)
{
	DSI_DEBUG("drm mode name:%s\n", drm_mode->name);
	DSI_DEBUG("mode flags:%x\n", drm_mode->flags);

	DSI_DEBUG("hdisplay:%d\n", drm_mode->hdisplay);
	DSI_DEBUG("hsync_start:%d\n", drm_mode->hsync_start);
	DSI_DEBUG("hsync_end:%d\n", drm_mode->hsync_end);
	DSI_DEBUG("htotal:%d\n", drm_mode->htotal);
	DSI_DEBUG("hskew:%d\n", drm_mode->hskew);
	DSI_DEBUG("vdisplay:%d\n", drm_mode->vdisplay);
	DSI_DEBUG("vsync_start:%d\n", drm_mode->vsync_start);
	DSI_DEBUG("vsync_end:%d\n", drm_mode->vsync_end);
	DSI_DEBUG("vtotal:%d\n", drm_mode->vtotal);
	DSI_DEBUG("clock:%d\n", drm_mode->clock);
}

static int dsi_panel_convert_to_drm_mode(struct dsi_panel_mode *panel_mode,
		struct drm_display_mode *drm_mode)
{
	struct dsi_panel_timing *timing = &panel_mode->timing;
	u64 clock;

	memset(drm_mode, 0, sizeof(*drm_mode));

	if (timing->hdisplay > USHRT_MAX)
		DSI_ERROR("hdisplay %u is too large\n", timing->hdisplay);
	drm_mode->hdisplay = timing->hdisplay;

	if (drm_mode->hdisplay + timing->hfp > USHRT_MAX)
		DSI_ERROR("hdisplay+hfp %u is too large\n", drm_mode->hdisplay + timing->hfp);
	drm_mode->hsync_start = drm_mode->hdisplay + timing->hfp;

	if (drm_mode->hsync_start + timing->hpw > USHRT_MAX)
		DSI_ERROR("hsync_start+hpw %u is too large\n", drm_mode->hsync_start + timing->hpw);
	drm_mode->hsync_end = drm_mode->hsync_start + timing->hpw;

	if (drm_mode->hsync_end + timing->hbp > USHRT_MAX)
		DSI_ERROR("hsync_end+hbp %u is too large\n", drm_mode->hsync_end + timing->hbp);
	drm_mode->htotal = drm_mode->hsync_end + timing->hbp;

	if (timing->h_skew > USHRT_MAX)
		DSI_ERROR("h_skew %u is too large\n", timing->h_skew);
	drm_mode->hskew = timing->h_skew;

	if (timing->vdisplay > USHRT_MAX)
		DSI_ERROR("vdisplay %d is too large\n", timing->vdisplay);
	drm_mode->vdisplay = timing->vdisplay;

	if (drm_mode->vdisplay + timing->vfp > USHRT_MAX)
		DSI_ERROR("vdisplay+vfp %u is too large\n", drm_mode->vdisplay + timing->vfp);
	drm_mode->vsync_start = drm_mode->vdisplay + timing->vfp;

	if (drm_mode->vsync_start + timing->vpw > USHRT_MAX)
		DSI_ERROR("vsync_start+vpw %u is too large\n", drm_mode->vsync_start + timing->vpw);
	drm_mode->vsync_end = drm_mode->vsync_start + timing->vpw;

	if (drm_mode->vsync_end + timing->vbp > USHRT_MAX)
		DSI_ERROR("vsync_end+vbp %u is too large\n", drm_mode->vsync_end + timing->vbp);
	drm_mode->vtotal = drm_mode->vsync_end + timing->vbp;

	clock = (u64)drm_mode->htotal * drm_mode->vtotal;
	if (clock > UINT_MAX)
		DSI_ERROR("htotal %u X vtotal %u is too large\n", drm_mode->htotal, drm_mode->vtotal);
	clock *= timing->framerate;
	if (clock > UINT_MAX)
		DSI_ERROR("htotal %u X vtotal %u X framerate %u is too large\n",
				drm_mode->htotal, drm_mode->vtotal, timing->framerate);
	drm_mode->clock = (u32)(clock / 1000);

	drm_mode->flags |= (DRM_MODE_FLAG_NHSYNC | DRM_MODE_FLAG_NVSYNC);

	return 0;
}

static int dsi_edid_static_info_init(struct edid *edid)
{
	const u8 static_info[EDID_LENGTH] = {
		0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
		0x61, 0xA9, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,
		0xFF, 0x23, 0x01, 0x04, 0x80, 0x00, 0x00, 0x78,
		0x0A, 0x0D, 0xC9, 0xA0, 0x57, 0x47, 0x98, 0x27,
		0x12, 0x48, 0x4C, 0x00, 0x00, 0x00, 0x01, 0x01,
		0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
		0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
	};

	if (sizeof(*edid) != EDID_LENGTH) {
		DSI_ERROR("invalid edid size %lu %d\n", sizeof(*edid), EDID_LENGTH);
		return -EINVAL;
	}

	memcpy(edid, static_info, EDID_LENGTH);
	return 0;
}

/* store none pixel detailed info in the last detailed timings */
static int dsi_edid_name_update(struct dsi_panel *panel, struct edid *edid)
{
	char name_copy[256], first_two_words[256] = {0}, final_name[256] = {0};
	u8 standard_header[5] = {0x00, 0x00, 0x00, 0xFE, 0x00};
	u32 header_size = sizeof(standard_header);
	u8 *detailed_timing, *next_detailed_timing;
	u32 detailed_timing_size = 13, remaining_len, copy_len;
	int word_count = 0, total_len = 0;
	const char *name;
	char *token, *space_pos;
	int i;

	name = panel->panel_info.name;
	if (!name) {
		DSI_ERROR("invalid panel name\n");
		return -EINVAL;
	}

	/* Copy name and extract the first two words */
	strncpy(name_copy, name, sizeof(name_copy) - 1);
	name_copy[sizeof(name_copy) - 1] = '\0';
	DSI_DEBUG("name_copy: %s\n", name_copy);

	/* Extract first word */
	token = name_copy;
	space_pos = strchr(token, ' ');
	if (space_pos) {
		*space_pos = '\0';
		strcpy(first_two_words, token);
		total_len = strlen(token);
		word_count = 1;

		/* Extract second word */
		token = space_pos + 1;
		space_pos = strchr(token, ' ');
		if (space_pos)
			*space_pos = '\0';
		if (*token != '\0') {
			strcat(first_two_words, " ");
			strcat(first_two_words, token);
			total_len += 1 + strlen(token);
			word_count = 2;
		}
	} else {
		strcpy(first_two_words, token);
		total_len = strlen(token);
		word_count = 1;
	}
	DSI_DEBUG("first_two_words: %s, length: %d\n", first_two_words, total_len);

	/* Add DSI port number to the end of the name */
	snprintf(final_name, sizeof(final_name), "%s %d",
			first_two_words, panel->display->display_info.dsi_id);
	total_len = strlen(final_name);
	DSI_DEBUG("final panel name: %s, length: %d\n", final_name, total_len);

	/* Fill standard header */
	detailed_timing = (u8 *)&edid->detailed_timings[2];
	memcpy(detailed_timing, standard_header, header_size);

	/* Fill panel name with the max size of detailed_timing_size */
	if (total_len <= detailed_timing_size) {
		memcpy(detailed_timing + header_size, final_name, total_len);

		if (total_len < detailed_timing_size)
			memset(detailed_timing + header_size + total_len, 0x20,
					detailed_timing_size - total_len);
	} else {
		memcpy(detailed_timing + header_size, final_name, detailed_timing_size);

		next_detailed_timing = (u8 *)&edid->detailed_timings[3];
		remaining_len = total_len - detailed_timing_size;

		/* Fill standard header for next detailed timing */
		memcpy(next_detailed_timing, standard_header, header_size);

		/* Fill remaining part of name */
		copy_len = (remaining_len < detailed_timing_size) ? remaining_len : detailed_timing_size;
		memcpy(next_detailed_timing + header_size,
				final_name + detailed_timing_size,
				copy_len);

		if (copy_len < detailed_timing_size)
			memset(next_detailed_timing + header_size + copy_len, 0x20,
					detailed_timing_size - copy_len);
	}

	DSI_DEBUG("detailed_timings[2] dump:\n");
	detailed_timing = (u8 *)&edid->detailed_timings[2];
	for (i = 0; i < header_size + detailed_timing_size; i += 6)
		DSI_DEBUG("0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x\n",
				detailed_timing[i], detailed_timing[i + 1], detailed_timing[i + 2],
				detailed_timing[i + 3], detailed_timing[i + 4], detailed_timing[i + 5]);

	DSI_DEBUG("detailed_timings[3] dump:\n");
	next_detailed_timing = (u8 *)&edid->detailed_timings[3];
	for (i = 0; i < header_size + detailed_timing_size; i += 6)
		DSI_DEBUG("0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x\n",
				next_detailed_timing[i], next_detailed_timing[i + 1], next_detailed_timing[i + 2],
				next_detailed_timing[i + 3], next_detailed_timing[i + 4], next_detailed_timing[i + 5]);

	return 0;
}

static int dsi_edid_checksum_update(struct edid *edid)
{
	u32 i, sum = 0;
	const u8 *data;

	data = (u8 *)edid;
	/* Calculate the check sum of 0 ~ EDID_LENGTH - 1 */
	for (i = 0; i < EDID_LENGTH - 1; ++i)
		sum += data[i];

	edid->checksum = 0x100 - (sum & 0xFF);

	return 0;
}

static void dsi_edid_dump(struct edid *edid)
{
	const u8 *data;
	int i;

	data = (u8 *)edid;
	DSI_DEBUG("EDID dump:\n");
	for (i = 0; i < EDID_LENGTH && (i + 8 <= EDID_LENGTH); i += 8) {
		DSI_DEBUG("0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x\n",
				data[i], data[i + 1], data[i + 2], data[i + 3],
				data[i + 4], data[i + 5], data[i + 6], data[i + 7]);
	}
}

int dsi_panel_edid_get(struct dsi_panel *panel, struct edid *edid)
{
	int ret;

	ret = dsi_edid_static_info_init(edid);
	if (ret) {
		DSI_ERROR("failed to update static edid info, ret = %d\n", ret);
		return ret;
	}

	ret = dsi_edid_name_update(panel, edid);
	if (ret) {
		DSI_ERROR("failed to update edid name, ret = %d\n", ret);
		return ret;
	}

	ret = dsi_edid_checksum_update(edid);
	if (ret) {
		DSI_ERROR("failed to update edid checksum, ret = %d\n", ret);
		return ret;
	}

	dsi_edid_dump(edid);

	return 0;
}

int dsi_panel_get_drm_mode(struct dsi_panel *panel, u32 index,
		struct drm_display_mode *drm_mode)
{
	struct dsi_panel_info *panel_info;
	struct dsi_panel_mode *panel_mode;
	struct dsi_panel_timing *timing;

	if (!panel) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	panel_info = &panel->panel_info;

	panel_mode = &panel_info->modes[index];
	dsi_panel_convert_to_drm_mode(panel_mode, drm_mode);

	/* update timing for dual mipi */
	timing = panel_mode->cur_timing;
	if (panel_info->host_info.sbs_en) {
		drm_mode->hdisplay *= DSI_PORT_MAX;
		drm_mode->hsync_start = drm_mode->hdisplay + timing->hfp;
		drm_mode->hsync_end = drm_mode->hsync_start + timing->hpw;
		drm_mode->htotal = drm_mode->hsync_end + timing->hbp;

		drm_mode->clock = drm_mode->htotal * drm_mode->vtotal * timing->framerate;
		drm_mode->clock /= 1000;
	}

	drm_mode->width_mm = panel_info->physical_info.width_mm;
	drm_mode->height_mm = panel_info->physical_info.height_mm;
	/* set mode name */
	snprintf(drm_mode->name, DRM_DISPLAY_MODE_LEN, "%dx%dx%d",
			drm_mode->hdisplay, drm_mode->vdisplay,
			drm_mode_vrefresh(drm_mode));

	/* set the firset mode in dtsi as preferred mode */
	if (index == PREFERRED_MODE_INDEX) {
		drm_mode->type |= DRM_MODE_TYPE_PREFERRED;
		DSI_DEBUG("set drm mode %s as prefered\n", drm_mode->name);
	}

	return 0;
}

static int dsi_panel_parse_physical_info(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	struct dsi_panel_physical_info *physical_info =
			&panel_info->physical_info;
	const char *panel_type;
	int ret = 0;

	ret = of_property_read_string(np, "dsi-panel-physical-type",
			(const char **)&panel_type);

	DSI_DEBUG("get dsi-panel-physical-type: %s\n", panel_type);

	if (ret) {
		physical_info->type = DSI_PANEL_TYPE_LCD;
		DSI_WARN("set default panel physical type: lcd\n");
	} else if (panel_type && !strcmp(panel_type, "lcd"))
		physical_info->type = DSI_PANEL_TYPE_LCD;
	else if (panel_type && !strcmp(panel_type, "ltps"))
		physical_info->type = DSI_PANEL_TYPE_LTPS;
	else if (panel_type && !strcmp(panel_type, "ltpo"))
		physical_info->type = DSI_PANEL_TYPE_LTPO;
	else {
		DSI_WARN("invalid panel type %s, set as default lcd\n",
				panel_type);
		physical_info->type = DSI_PANEL_TYPE_LCD;
	}

	/**
	 * kernel is not friendly to floating-point arithmetic,
	 * the width_mm/height_mm parsed in here is multiplied by 10,
	 * the caller needs to divide by 10 when using it.
	 */
	ret = of_property_read_u32(np,
			"dsi-panel-physical-width-dimension",
			&physical_info->width_mm);
	if (ret) {
		DSI_WARN("dsi panel physical width is not defined, set as default 0\n");
		physical_info->width_mm = 0;
	} else {
		DSI_DEBUG("dsi panel physical width:%d\n",
				physical_info->width_mm);
	}

	ret = of_property_read_u32(np,
			"dsi-panel-physical-height-dimension",
			&physical_info->height_mm);
	if (ret) {
		DSI_ERROR("dsi panel physical height is not defined\n");
		physical_info->height_mm = 0;
		ret = 0;
	} else {
		DSI_DEBUG("dsi panel physical height:%d\n",
				physical_info->height_mm);
	}

	return 0;
}

static int dsi_panel_common_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	int ret = 0;

	panel_info->name = NULL;

	ret = of_property_read_string(np, "dsi-panel-name",
		(const char **)&panel_info->name);
	if (ret) {
		panel_info->name = "dsi_panel_default";
		DSI_WARN("set dsi-panel-name as default: dsi_panel_default\n");
	}

	panel_info->is_fake_panel = of_property_read_bool(np, "dsi-fake-panel-enable");
	ret = of_property_read_u32(np, "dsi-panel-id",
		&panel_info->panel_id);
	if (ret) {
		panel_info->panel_id = 0;
		DSI_WARN("set dsi panel id as default: 0\n");
	} else {
		DSI_DEBUG("get panel id: %d\n", panel_info->panel_id);
	}

	ret = of_property_read_u32(np, "dsi-panel-idle-policy",
		&panel_info->idle_policy);
	if (ret) {
		panel_info->idle_policy = 0;
		DSI_WARN("set dsi panel idle policy as default: 0\n");
	} else {
		DSI_DEBUG("get idle policy: 0x%x\n", panel_info->idle_policy);
	}

	ret = of_property_read_u32(np, "dsi-panel-idle-enter-time-ms",
		&panel_info->idle_enter_time);
	if (ret) {
		panel_info->idle_enter_time = 0;
		DSI_DEBUG("set dsi panel idle enter time as default: 0 ms\n");
	} else {
		DSI_DEBUG("get idle_enter_time: 0x%x\n", panel_info->idle_enter_time);
	}

	ret = of_property_read_u32(np, "dsi-panel-lowpower-ctrl",
		&panel_info->lowpower_ctrl);
	if (ret) {
		panel_info->lowpower_ctrl = 0;
		DSI_WARN("set dsi panel lowpower ctrl as default: 0\n");
	} else {
		DSI_INFO("get lowpower ctrl: 0x%x\n", panel_info->lowpower_ctrl);
	}

	ret = of_property_read_u32(np, "dsi-panel-frame-power-mask",
		&panel_info->frame_power_mask);
	if (ret) {
		panel_info->frame_power_mask = 0;
		DSI_WARN("set dsi panel frame power mask as default: 0\n");
	} else {
		DSI_DEBUG("get frame power mask: 0x%x\n", panel_info->frame_power_mask);
	}

	ret = of_property_read_u32(np, "dsi-panel-frame-power-max-refresh-rate",
		&panel_info->frame_power_max_refresh_rate);
	if (ret) {
		panel_info->frame_power_max_refresh_rate = 0;
		DSI_WARN("set dsi panel frame power max refresh rate as default: 0\n");
	} else {
		DSI_DEBUG("get frame power max refresh rate: 0x%x\n",
				panel_info->frame_power_max_refresh_rate);
	}

	ret = of_property_read_u32(np, "dsi-panel-hw-ulps-max-refresh-rate",
		&panel_info->hw_ulps_max_refresh_rate);
	if (ret) {
		panel_info->hw_ulps_max_refresh_rate = 0;
		DSI_DEBUG("set hw_ulps_max_refresh_rate as default: 0\n");
	} else {
		DSI_DEBUG("get hw_ulps_max_refresh_rate: 0x%x\n",
				panel_info->hw_ulps_max_refresh_rate);
	}

	ret = of_property_read_u32(np, "dsi-panel-deeplp11-fps-threshold",
		&panel_info->deeplp11_fps_threshold);
	if (ret) {
		panel_info->deeplp11_fps_threshold = 0;
		DSI_DEBUG("set deeplp11_fps_threshold as default: 0\n");
	} else {
		DSI_DEBUG("get deeplp11_fps_threshold: 0x%x\n",
				panel_info->deeplp11_fps_threshold);
	}

	ret = of_property_read_u32(np, "dsi-panel-boot-up-profile",
		&panel_info->boot_up_profile);
	if (ret) {
		panel_info->boot_up_profile = 0;
		DSI_WARN("set dsi panel boot up profile as default: 0\n");
	} else {
		DSI_DEBUG("get boot up profile: %d\n", panel_info->boot_up_profile);
	}

	ret = dsi_panel_parse_physical_info(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get panel physical type\n");

	panel_info->support_aod = of_property_read_bool(np, "dsi-panel-aod-enable");
	panel_info->is_source_split = of_property_read_bool(np, "dsi-panel-source-split-enable");

	panel_info->xring_doze_brightness_disable = of_property_read_bool(np, "dsi-panel-doze-brightness-disable");

	panel_info->partial_update_enable = of_property_read_bool(np, "partial-update-enabled");

	DSI_DEBUG("get aod support:%d, partial_update_enable:%d\n",
		panel_info->support_aod, panel_info->partial_update_enable);

	return ret;
}

static int dsi_panel_num_modes_get(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	const char *fps_list_name = "dsi-panel-supported-fps-list";
	struct device_node *timings_np, *child_timing_np;
	int num_timings = 0, num_modes = 0, ret = 0;
	int fps_list_size;

	panel_info->num_timings = 0;
	panel_info->num_modes = 0;

	timings_np = of_find_node_by_name(np, "dsi-display-timings");
	if (!timings_np) {
		DSI_ERROR("failed to find display timing nodes\n");
		ret = -EINVAL;
		goto exit;
	}

	num_timings = of_get_available_child_count(timings_np);
	if (num_timings <= 0 || num_timings > DSI_TIMING_MAX) {
		DSI_ERROR("get %d timings, max timing num %d\n",
				num_timings, DSI_TIMING_MAX);
		return -EINVAL;
	}

	num_modes = num_timings;
	for_each_available_child_of_node(timings_np, child_timing_np) {
		fps_list_size = of_property_count_u32_elems(child_timing_np,
				fps_list_name);
		if (fps_list_size < 0 || fps_list_size > MAX_FPS_LIST_SIZE) {
			DSI_DEBUG("fps_list_size undefined or invalid %d\n",
					fps_list_size);
			of_node_put(child_timing_np);
			continue;
		}

		num_modes += fps_list_size;
		DSI_DEBUG("get fps_list_size %d, current num modes %d\n",
				fps_list_size, num_modes);
		if (num_modes > DSI_MODE_MAX) {
			DSI_ERROR("get %d modes, max modes num %d\n",
					num_modes, DSI_MODE_MAX);
			ret = -EINVAL;
			of_node_put(child_timing_np);
			goto exit;
		}
		of_node_put(child_timing_np);
	}


	panel_info->num_timings = num_timings;
	panel_info->num_modes = num_modes;
	DSI_INFO("get %d timings, %d modes\n", num_timings, num_modes);

exit:
	of_node_put(timings_np);
	return ret;
}

static int dsi_panel_timing_parse(enum dsi_ctrl_mode ctrl_mode,
		struct dsi_panel_timing *timing, struct device_node *np)
{
	int ret = 0;

	ret = of_property_read_u32(np, "dsi-panel-frame-rate",
		&timing->framerate);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-frame-rate!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-te-rate",
		&timing->te_rate);
	if (ret) {
		if (ctrl_mode != DSI_CMD_MODE) {
			timing->te_rate = timing->framerate;
		} else {
			DSI_ERROR("failed to get dsi-panel-te-rate!\n");
			return ret;
		}
	}

	ret = of_property_read_u32(np, "dsi-panel-avr-step-rate",
		&timing->avr_step_rate);
	if (ret)
		timing->avr_step_rate = 0;

	ret = of_property_read_u32(np, "dsi-panel-base-rate",
		&timing->base_rate);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-base-rate!\n");
		timing->base_rate = timing->framerate;
	}

	ret = of_property_read_u32(np, "dsi-panel-h-front-porch",
		&timing->hfp);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-h-front-porch!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-h-back-porch",
		&timing->hbp);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-h-back-porch!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-h-pulse-width",
		&timing->hpw);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-h-pulse-width!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-h-sync-skew",
		&timing->h_skew);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-h-sync-skew!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-v-back-porch",
		&timing->vbp);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-v-back-porch!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-v-front-porch",
		&timing->vfp);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-v-front-porch!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-v-pulse-width",
		&timing->vpw);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-v-pulse-width!\n");
		return ret;
	}

	ret = of_property_read_u32(np, "dsi-panel-v-front-porch-ext",
		&timing->ext_vfp);
	if (ret) {
		DSI_DEBUG("set ext_vfp as default 0\n");
		timing->ext_vfp = 0;
	} else {
		DSI_DEBUG("get ext_vfp %d\n", timing->ext_vfp);
	}

	ret = of_property_read_u32(np, "dsi-panel-hsync-mask",
		&timing->hsync_mask);
	if (ret) {
		DSI_DEBUG("set hsync_mask as default 0\n");
		timing->hsync_mask = 0;
	} else {
		if (timing->hsync_mask > timing->vfp) {
			DSI_WARN("hsync_mask is invalid\n");
			timing->hsync_mask = 0;
		}
		DSI_DEBUG("get hsync_mask %d\n", timing->hsync_mask);
	}

	return 0;
}

static int dsi_panel_timing_bak_parse(struct dsi_panel_mode *mode,
		struct device_node *np,  struct dsi_panel_mode *def_mode)
{
	int i, ret = 0;
	u32 tmp_array[DSI_MIPI_DYN_FREQ_MAX] = {0};

	if (mode == def_mode) {
		mode->timing_baks_num =
				of_property_count_u32_elems(np, "dsi-panel-h-front-porch-bak");
	} else {
		mode->timing_baks_num = def_mode->timing_baks_num;
	}
	if (mode->timing_baks_num > DSI_MIPI_DYN_FREQ_MAX) {
		DSI_DEBUG("failed to count dsi-panel-h-front-porch-bak\n");
		mode->timing_baks_num = 0;
		goto error;
	}

	DSI_DEBUG("panel timing baks num %d\n", mode->timing_baks_num);
	if (mode->timing_baks_num == 0)
		/* there is no dsi-panel-h-front-porch-bak node if doesnt support
		 * mipi dynamic frequency
		 */
		goto error;

	for (i = 0; i < mode->timing_baks_num; i++)
		mode->timing_baks[i] = mode->timing;

	if (mode == def_mode) {
		ret = of_property_read_u32_array(np, "dsi-panel-h-front-porch-bak",
				tmp_array, mode->timing_baks_num);
		if (ret) {
			DSI_ERROR("failed to read dsi-panel-h-front-porch-bak\n");
			goto error;
		}
		for (i = 0; i < mode->timing_baks_num; i++) {
			mode->timing_baks[i].hfp = tmp_array[i];
			DSI_DEBUG("timing_baks[%d].hfp %d\n", i, mode->timing_baks[i].hfp);
		}
	} else {
		for (i = 0; i < mode->timing_baks_num; i++) {
			mode->timing_baks[i].hfp = def_mode->timing_baks[i].hfp;
			DSI_DEBUG("timing_baks[%d].hfp %d\n", i, mode->timing_baks[i].hfp);
		}
	}

error:
	return ret;
}

int dsi_panel_get_cmd_pkt_count(const char *cmd_data, u32 length,
		u32 *pkt_count)
{
	u32 count = 0;
	u32 packet_length;
	u32 tmp;

	while (length >= CMD_SET_MIN_SIZE) {
		packet_length = CMD_SET_MIN_SIZE;
		tmp = ((cmd_data[5] << 8) | (cmd_data[6]));
		packet_length += tmp;
		if (packet_length > length) {
			DSI_ERROR("command format error\n");
			return -EINVAL;
		}

		length -= packet_length;
		cmd_data += packet_length;
		count++;
	}

	*pkt_count = count;
	DSI_DEBUG("get cmd pkt count:%d\n", count);

	return 0;
}

int dsi_panel_create_cmd_packets(const char *raw_data, u32 length,
		u32 count, struct dsi_cmd_desc *dsi_cmd)
{
	int ret = 0;
	int idx, k;
	u8 *buf;
	u32 hdr_size = CMD_SET_MIN_SIZE;
	u32 alloc_sz;
	u16 tx_len;

	if (length < hdr_size) {
		DSI_ERROR("invalid params\n");
		return -EINVAL;
	}

	for (idx = 0; idx < count; idx++) {
		dsi_cmd[idx].msg.type = raw_data[0];
		dsi_cmd[idx].msg.channel = raw_data[2];
		dsi_cmd[idx].msg.flags |= raw_data[3];
		/* convert ms to us */
		dsi_cmd[idx].post_wait_us = raw_data[4] * 1000;
		tx_len = ((raw_data[5] << 8) | (raw_data[6]));
		dsi_cmd[idx].msg.tx_len = tx_len;

		alloc_sz = tx_len * sizeof(u8);

		if (alloc_sz + hdr_size > length) {
			DSI_ERROR("invalid params\n");
			return -EINVAL;
		}

		buf = kzalloc(alloc_sz, GFP_KERNEL);
		if (!buf) {
			ret = -ENOMEM;
			goto cleanup_alloc;
		}

		memcpy(buf, raw_data + hdr_size, tx_len);

		dsi_cmd[idx].msg.tx_buf = buf;
		raw_data += (hdr_size + tx_len);
	}

	return ret;

cleanup_alloc:
	for (k = idx - 1; k >= 0; k--)
		kfree(dsi_cmd[k].msg.tx_buf);

	return ret;
}

int dsi_panel_cmds_parse(struct dsi_cmd_set *cmd_set,
		struct device_node *np, const char *cmd_name)
{
	int raw_data_size = 0;
	char *raw_data;
	u32 num_cmds = 0;
	int ret = 0;
	int i;

	if (!np || !cmd_name) {
		DSI_ERROR("invalid params\n");
		ret = -EINVAL;
		goto error;
	}

	/* get cmd_set set source data */
	raw_data_size = of_property_count_u8_elems(np, cmd_name);
	if (raw_data_size < 1) {
		DSI_DEBUG("empty cmd:%s\n", cmd_name);
		ret = -EINVAL;
		goto error;
	}
	DSI_DEBUG("get cmd data size:%d\n", raw_data_size);

	raw_data = kcalloc(raw_data_size, sizeof(u8), GFP_KERNEL);
	if (!raw_data)
		return -ENOMEM;

	ret = of_property_read_u8_array(np, cmd_name, raw_data, raw_data_size);
	if (ret) {
		DSI_ERROR("failed to get cmd set: %s raw data\n", cmd_name);
		goto error_release_raw_data;
	}

	ret = dsi_panel_get_cmd_pkt_count(raw_data, raw_data_size, &num_cmds);
	if (ret) {
		DSI_ERROR("failed to get command packet count inside <%s>\n", cmd_name);
		goto error_release_raw_data;
	}

	DSI_DEBUG("%s: num_cmds: %d, sizeof(*cmds): %lu, total alloc size: %lu\n", cmd_name, num_cmds,
			sizeof(*cmd_set->cmds), num_cmds * sizeof(*cmd_set->cmds));
	cmd_set->cmds = kcalloc(num_cmds, sizeof(*cmd_set->cmds), GFP_KERNEL);
	if (!cmd_set->cmds)
		goto error_release_raw_data;

	cmd_set->num_cmds = num_cmds;
	ret = dsi_panel_create_cmd_packets(raw_data, raw_data_size,
			num_cmds, cmd_set->cmds);
	if (ret) {
		DSI_ERROR("failed to create cmd packets\n");
		goto error_release_cmds;
	}

	cmd_set->payload_size = 0;
	for (i = 0; i < cmd_set->num_cmds; i++) {
		cmd_set->payload_size += cmd_set->cmds[i].msg.tx_len;
		if (((uint8_t *)cmd_set->cmds[i].msg.tx_buf)[0] == MIPI_DCS_SET_TE_SCANLINE)
			DSI_DEBUG("mipi addr 0x44 index: %d\n", i);
	}
	DSI_DEBUG("cmd %s payload_size %d\n", cmd_name, cmd_set->payload_size);

	kfree(raw_data);
	return 0;

error_release_cmds:
	kfree(cmd_set->cmds);
error_release_raw_data:
	kfree(raw_data);
error:
	cmd_set->cmds = NULL;
	cmd_set->num_cmds = 0;
	return ret;
}


static int dsi_panel_cmd_update_infos_parse(
		struct dsi_cmd_set *cmd_set, struct device_node *np,
		const char *cmd_update_name)
{
	struct dsi_cmd_set_update_info *infos;
	int data_length, num_infos;
	u32 *data_buffer = NULL;
	int i, ret = 0;

	if (!cmd_update_name) {
		DSI_DEBUG("get null cmd update name\n");
		ret = -EINVAL;
		goto error;
	}

	data_length = of_property_count_u32_elems(np, cmd_update_name);
	DSI_DEBUG("%s: data_length: %d\n", cmd_update_name, data_length);
	if (data_length <= 0) {
		DSI_DEBUG("%s not defined\n", cmd_update_name);
		goto error;
	}

	if (data_length % UPDATE_INFO_MEMBER) {
		DSI_ERROR("[%s] invalid data lenght:%d\n",
				cmd_update_name, data_length);
		ret = -EINVAL;
		goto error;
	}

	DSI_DEBUG("data_length: %d, sizeof(*data_buffer): %lu",
			data_length, sizeof(*data_buffer));
	data_buffer = kcalloc(data_length, sizeof(*data_buffer), GFP_KERNEL);
	if (!data_buffer) {
		ret = -ENOMEM;
		goto error;
	}

	num_infos = data_length / UPDATE_INFO_MEMBER;
	DSI_DEBUG("num_infos: %d, sizeof(*infos): %lu",
			num_infos, sizeof(*infos));
	infos = kcalloc(num_infos, sizeof(*infos), GFP_KERNEL);
	if (!infos) {
		ret = ENOMEM;
		goto error_release_buffer;
	}

	ret = of_property_read_u32_array(np, cmd_update_name,
			data_buffer, data_length);
	if (ret) {
		DSI_ERROR("failed to get u32 array, prop name:%s\n",
				cmd_update_name);
		goto error_release_infos;
	}

	DSI_DEBUG("get cmd set update:%s\n", cmd_update_name);
	for (i = 0; i < num_infos; i++) {
		infos[i].addr = data_buffer[i * UPDATE_INFO_MEMBER];
		infos[i].index = data_buffer[i * UPDATE_INFO_MEMBER + 1];
		infos[i].len = data_buffer[i * UPDATE_INFO_MEMBER + 2];
		DSI_DEBUG("[%d-th info] index:%d, addr:0x%x, len:%d\n", i,
			infos[i].index, infos[i].addr, infos[i].len);
	}

	cmd_set->num_infos = num_infos;
	cmd_set->infos = infos;
	kfree(data_buffer);
	return 0;

error_release_infos:
	kfree(infos);
error_release_buffer:
	kfree(data_buffer);
error:
	cmd_set->num_infos = 0;
	cmd_set->infos = NULL;
	return ret;
}

static inline void dsi_panel_mode_destroy(struct dsi_panel_mode *mode)
{
	struct dsi_cmd_set *cmd_set;
	int i;

	if (!mode || mode->is_flattened_mode)
		return;

	for (i = 0; i < DSI_CMD_SET_MAX; i++) {
		cmd_set = &mode->cmd_sets[i];
		dsi_cmd_set_content_free(cmd_set);
	}

	kfree(mode->flat_mode_infos);
}

void dsi_panel_modes_destroy(struct dsi_panel *panel)
{
	struct dsi_panel_info *panel_info;
	struct dsi_panel_mode *modes;
	int i;

	if (!panel)
		return;

	panel_info = &panel->panel_info;
	modes = panel_info->modes;

	for (i = 0; i < panel_info->num_modes; i++)
		dsi_panel_mode_destroy(&modes[i]);

	kfree(panel_info->modes);
}

const char *dsi_panel_cmd_set_name_get(int type)
{
	if (type < 0 || type >= DSI_CMD_SET_MAX)
		return "invalid cmd set type";
	return cmd_set_infos[type].cmd_set_name;
}

static int dsi_panel_cmd_sets_parse(struct dsi_cmd_set *cmd_sets,
		struct device_node *np)
{
	struct dsi_cmd_set *cmd_set;
	u32 i, ret = 0;

	if (!cmd_sets || !np) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	for (i = DSI_CMD_SET_ON; i < DSI_CMD_SET_MAX; i++) {
		cmd_set = &cmd_sets[i];
		ret = dsi_panel_cmd_single_parse(cmd_set, i, np);
		if (ret) {
			DSI_ERROR("failed to parse cmd set: %s\n",
					dsi_panel_cmd_set_name_get(i));
			continue;
		}
	}
	return 0;
}

static void dsi_panel_cmd_port_index_info_parse(
		struct dsi_cmd_set *cmd_set, struct device_node *np,
		const char *cmd_port_index_name)
{
	int port_index, ret, i;

	if (!cmd_port_index_name) {
		DSI_DEBUG("get null cmd ctrl index name\n");
		port_index = DSI_PORT_MAX;
		goto exit;
	}

	ret = of_property_read_u32(np, cmd_port_index_name, &port_index);
	if (ret) {
		DSI_DEBUG("%s property is null\n", cmd_port_index_name);
		port_index = DSI_PORT_MAX;
		goto exit;
	}
	if (port_index < 0 || port_index > DSI_PORT_MAX) {
		DSI_INFO("get invald %s:%d, ret = %d\n",
				cmd_port_index_name, port_index, ret);
		port_index = DSI_PORT_MAX;
	}

exit:
	cmd_set->port_index = port_index;
	for (i = 0; i < cmd_set->num_cmds; ++i)
		cmd_set->cmds[i].port_index = cmd_set->port_index;

	DSI_DEBUG("get cmd port_index %s: %d\n", cmd_port_index_name, port_index);
}

int dsi_panel_cmd_single_parse(struct dsi_cmd_set *cmd_set,
		enum dsi_cmd_set_type cmd_type, struct device_node *np)
{
	const char *cmd_set_name = NULL;
	const char *cmd_state = NULL;
	u32 ret = 0;

	cmd_set_name = dsi_panel_cmd_set_name_get(cmd_type);
	DSI_DEBUG("cmd set:%s\n", cmd_set_name);

	/* parse single cmd set */
	ret = dsi_panel_cmds_parse(cmd_set, np, cmd_set_name);
	if (ret) {
		DSI_DEBUG("empty cmd set:%s\n", cmd_set_name);
		return 0;
	}
	cmd_set->type = cmd_type;

	/* parse single cmd set state */
	ret = of_property_read_string(np, cmd_set_infos[cmd_type].state_name,
			(const char **)&cmd_state);
	if (ret) {
		DSI_WARN("set cmd: %s state as default lp mode\n",
				cmd_set_name);
		cmd_set->cmd_state = DSI_CMD_SET_STATE_LP;
	} else if (!strcmp(cmd_state, "dsi_hs_mode")) {
		cmd_set->cmd_state = DSI_CMD_SET_STATE_HS;
	} else {
		cmd_set->cmd_state = DSI_CMD_SET_STATE_LP;
	}
	DSI_DEBUG("get cmd state:%s\n", cmd_state);

	ret = dsi_panel_cmd_update_infos_parse(cmd_set, np,
			cmd_set_infos[cmd_type].update_name);
	if (ret)
		DSI_DEBUG("get empty update info\n");

	dsi_panel_cmd_port_index_info_parse(cmd_set, np,
			cmd_set_infos[cmd_type].port_index_name);

	cmd_set->delete_after_usage = false;
	return 0;
}

static void dsi_panel_frame_duration_calculate(struct dsi_panel_mode *mode)
{
	mode->frame_duration_ms = (999 + mode->timing.framerate) /
			mode->timing.framerate;
	mode->frame_timeout_ms = 3 * mode->frame_duration_ms;
	DPU_DEBUG("framerate:%d, frame_duration_ms:%d, frame_timeout_ms: %d\n",
			mode->timing.framerate, mode->frame_duration_ms, mode->frame_timeout_ms);
}

static int dsi_panel_mode_flatten(struct dsi_panel_mode *modes, u32 num_modes,
		int *src_index, struct device_node *child_timing_np)
{
	const char *fps_list_name = "dsi-panel-supported-fps-list";
	struct dsi_panel_mode *src_mode, *flattened_mode;
	u32 src_fps, dest_fps, src_vfp, tgt_vfp, src_total;
	u32 fps_list_size, tgt_index;
	u32 *fps_list;
	int ret, i;

	fps_list_size = of_property_count_u32_elems(child_timing_np,
		fps_list_name);
	if (fps_list_size <= 0 || fps_list_size > MAX_FPS_LIST_SIZE) {
		DSI_DEBUG("no fps list to be flatten, %d\n", fps_list_size);
		return 0;
	}

	fps_list = kzalloc(fps_list_size * sizeof(*fps_list), GFP_KERNEL);
	if (!fps_list)
		return -ENOMEM;
	ret = of_property_read_u32_array(child_timing_np,
			fps_list_name, fps_list, fps_list_size);
	if (ret) {
		DSI_ERROR("failed to get fps list, ret = %d\n", ret);
		goto error;
	}

	src_mode = &modes[*src_index];
	src_vfp = src_mode->cur_timing->vfp;
	src_fps = src_mode->cur_timing->framerate;
	src_total = PANEL_TIMING_V_TOTAL(src_mode->cur_timing);
	tgt_index = *src_index;
	for (i = 0; i < fps_list_size; ++i) {
		dest_fps = fps_list[i];
		if (dest_fps == src_fps)
			continue;

		/* Only support src_fpc >= dest_fps */
		if (src_fps < dest_fps) {
			DSI_DEBUG("not supported tgt fps\n");
			continue;
		}

		ret = dsi_display_front_porch_calculate(src_fps, dest_fps,
				src_total, src_vfp, &tgt_vfp);
		if (ret) {
			DSI_ERROR("failed to get new vfp, ret = %d\n", ret);
			goto error;
		}

		tgt_index++;
		/* Update the flattened mode parameters */
		flattened_mode = &modes[tgt_index];
		memcpy(flattened_mode, src_mode, sizeof(*src_mode));
		flattened_mode->timing.framerate = dest_fps;
		flattened_mode->timing.vfp = tgt_vfp;
		flattened_mode->index = tgt_index;
		flattened_mode->is_flattened_mode = true;
		dsi_panel_frame_duration_calculate(flattened_mode);

		DSI_INFO("parse %d-th mode (fps = %d) success\n",
		flattened_mode->index,
		flattened_mode->timing.framerate);
	}

	DSI_DEBUG("src_index: %d, tgt_index: %d\n", *src_index, tgt_index);
	*src_index = tgt_index;
error:
	kfree(fps_list);
	return ret;
}




static irqreturn_t dsi_panel_te_irq_handler(int irq, void *data)
{
	struct dsi_panel *panel = (struct dsi_panel *)data;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return IRQ_HANDLED;
	}

	complete_all(&panel->te_check.te_completion);
	return IRQ_HANDLED;
}

static int dsi_panel_te_irq_register(struct dsi_panel *panel)
{
	struct dsi_te_check *te_check;
	int te_irq, ret;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	te_check = &panel->te_check;
	if (IS_ERR_OR_NULL(te_check->te_gpio)) {
		DSI_ERROR("invalid te_gpio %pK\n", te_check->te_gpio);
		return -EINVAL;
	}

	init_completion(&te_check->te_completion);
	te_irq = gpiod_to_irq(te_check->te_gpio);

	irq_set_status_flags(te_irq, IRQ_DISABLE_UNLAZY);

	ret = devm_request_irq(panel->drm_panel.dev, te_irq,
			dsi_panel_te_irq_handler,
			IRQF_TRIGGER_FALLING | IRQF_ONESHOT,
			"TE_GPIO", panel);
	if (ret) {
		DSI_ERROR("failed to request te irq, ret %d\n", ret);
		irq_clear_status_flags(te_irq, IRQ_DISABLE_UNLAZY);
		return ret;
	}

	disable_irq(te_irq);
	te_check->te_irq_enabled = false;
	return ret;
}

static void dsi_panel_te_irq_unregister(struct dsi_panel *panel)
{
	int te_irq;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	te_irq = gpiod_to_irq(panel->te_check.te_gpio);
	free_irq(te_irq, panel);
}

static void dsi_panel_te_irq_ctrl(struct dsi_panel *panel, bool enable)
{
	struct dsi_te_check *te_check;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	te_check = &panel->te_check;
	if (!te_check->te_irq_enabled && enable) {
		enable_irq(gpiod_to_irq(te_check->te_gpio));
		te_check->te_irq_enabled = true;
	}

	if (te_check->te_irq_enabled && !enable) {
		disable_irq(gpiod_to_irq(te_check->te_gpio));
		te_check->te_irq_enabled = false;
	}

	DSI_DEBUG("%s display te irq enabled = %d\n",
			dsi_display_type_name_get(panel->display),
			te_check->te_irq_enabled);
}

static void dsi_panel_te_parse(struct dsi_panel *panel)
{
	struct device_node *np;

	np = panel->mipi_device.dev.of_node;
	if (!panel->te_check.support_te_func_switch)
		return;

	/* the io_mux will be changed by devm_gpiod_get */
	panel->te_check.te_gpio = devm_gpiod_get(&panel->mipi_device.dev,
			"dsi-panel-te", GPIOD_ASIS);
	if (IS_ERR_OR_NULL(panel->te_check.te_gpio))
		DSI_ERROR("get invalid te_gpio: %pK\n", panel->te_check.te_gpio);
	else
		DSI_DEBUG("get te_gpio %pK\n", panel->te_check.te_gpio);
}

int __dsi_panel_te_check(struct dsi_panel *panel)
{
	struct dsi_panel_pinctrl_info *pinctrl_info;
	struct dsi_te_check *te_check;
	int ret = 0;
	u32 timeout_ms;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	te_check = &panel->te_check;
	if (!dsi_panel_te_support(panel) || !te_check->support_te_func_switch) {
		DSI_INFO("not support te check\n");
		return 0;
	}

	if (!te_check->te_gpio)
		dsi_panel_te_parse(panel);

	/* set pin function as gpio */
	pinctrl_info = &panel->panel_info.pinctrl_info;
	if (!pinctrl_info) {
		DSI_ERROR("failed to get pinctrl_info\n");
		return -EINVAL;
	}

	if (pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->te_gpio_state))
		DSI_ERROR("failed to set te gpio pinctrl to work state\n");

	/* prepare */
	ret = dsi_panel_te_irq_register(panel);
	if (unlikely(ret)) {
		DSI_ERROR("regist TE to irq failed, %d\n", ret);
		return ret;
	}
	dsi_panel_te_irq_ctrl(panel, true);

	/* wait te irq */
	display_frame_timeout_get(panel->display, &timeout_ms);
	reinit_completion(&te_check->te_completion);
	if (!wait_for_completion_timeout(&te_check->te_completion,
			msecs_to_jiffies(timeout_ms))) {
		ret = -EINVAL;
		DSI_ERROR("check TE failed\n");
	} else {
		DSI_INFO("get te irq within: %dms\n", timeout_ms);
	}

	/* unprepare */
	dsi_panel_te_irq_ctrl(panel, false);
	dsi_panel_te_irq_unregister(panel);

	if (pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->te_work_state))
		DSI_ERROR("failed to set te gpio pinctrl to work state\n");

	return ret;
}

int dsi_panel_te_check_with_timeout(struct dsi_panel *panel, u32 timeout_ms)
{
	struct dsi_panel_pinctrl_info *pinctrl_info;
	struct dsi_te_check *te_check;
	int ret = 0;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	te_check = &panel->te_check;
	if (!is_support_te_check(panel)) {
		DSI_INFO("not support te check");
		return 0;
	}

	/* set pin function as gpio */
	pinctrl_info = &panel->panel_info.pinctrl_info;
	if (!pinctrl_info) {
		DSI_ERROR("failed to get pinctrl_info\n");
		return -EINVAL;
	}

	if (pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->te_gpio_state))
		DSI_ERROR("failed to set te gpio pinctrl to work state\n");

	/* prepare */
	ret = dsi_panel_te_irq_register(panel);
	if (unlikely(ret)) {
		DSI_ERROR("regist TE to irq failed, %d\n", ret);
		return ret;
	}
	dsi_panel_te_irq_ctrl(panel, true);

	/* wait te irq */
	reinit_completion(&te_check->te_completion);
	if (!wait_for_completion_timeout(&te_check->te_completion,
			msecs_to_jiffies(timeout_ms))) {
		ret = -EINVAL;
		DSI_ERROR("check TE failed\n");
	} else {
		DSI_INFO("get te irq within: %dms\n", timeout_ms);
	}

	/* unprepare */
	dsi_panel_te_irq_ctrl(panel, false);
	dsi_panel_te_irq_unregister(panel);

	if (pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->te_work_state))
		DSI_ERROR("failed to set te gpio pinctrl to work state\n");

	return ret;
}

int dsi_panel_te_check(struct dsi_panel *panel)
{
	int ret = 0;

	dsi_panel_lock(panel);
	ret = __dsi_panel_te_check(panel);
	dsi_panel_unlock(panel);

	return ret;
}

int dsi_panel_te_check_trylock(struct dsi_panel *panel)
{
	int ret = 0;

	if (unlikely(!panel)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	if (!mutex_trylock(&panel->panel_lock)) {
		DSI_WARN("panel lock busy, skip TE check\n");
		return 0;
	}

	ret = __dsi_panel_te_check(panel);
	dsi_panel_unlock(panel);

	return ret;
}

static int dsi_config_window_parse(struct dsi_panel_mode *mode,
		struct device_node *np)
{
	u32 v_total;
	int ret;

	if (mode->cfg_window_mode != DSI_CFG_WINDOW_CWU)
		return 0;

	ret = of_property_read_u32(np, "dsi-panel-cwu-unit", &mode->cwu_unit);
	if (ret) {
		v_total = PANEL_TIMING_V_TOTAL(&mode->timing);
		mode->cwu_unit = v_total;
		DSI_ERROR("set default cwu_unit as v_total %d, ret = %d\n",
				v_total, ret);
	}

	ret = of_property_read_u32(np, "dsi-panel-base-cwu-num",
			&mode->base_cwu_num);
	if (ret) {
		mode->base_cwu_num = 1;
		DSI_ERROR("set default base_cwu_num as 1, ret = %d\n", ret);
	}

	return 0;
}

static void dsi_panel_misync_parse(struct dsi_panel_mode *mode,
		struct device_node *child_timing_np)
{
	const char *misync_tout_name = "dsi-panel-misync-tout";
	const char *dimming_name = "dsi-panel-dimming";
	int dimming_num = 0;
	u32 dimming_array[1 + 2 * TMG_DIMMING_SEQ_MAX_NUM] = {0};
	int i, idx;
	int ret;

	ret = of_property_read_u32(child_timing_np, misync_tout_name,
			&mode->ms_cwu_tout_thre);
	if (ret) {
		mode->mi_sync_en = false;
		goto end;
	} else {
		mode->mi_sync_en = true;
	}

	dimming_num = of_property_count_u32_elems(child_timing_np, dimming_name);
	if (dimming_num <= 0) {
		mode->dimming_en = false;
		goto end;
	} else {
		mode->dimming_en = true;
	}

	ret = of_property_read_u32_array(child_timing_np, dimming_name,
			(u32 *)&dimming_array, dimming_num);
	if (ret) {
		DSI_ERROR("failed to read %s", dimming_name);
		return;
	}
	mode->dimming_seq_num = dimming_array[0];
	idx = 1;
	for (i = 0; i < mode->dimming_seq_num; i++) {
		mode->dimming_repeat_times[i] = dimming_array[idx];
		idx++;
	}
	for (i = 0; i < mode->dimming_seq_num; i++) {
		mode->dimming_tout_thre[i] = dimming_array[idx];
		idx++;
	}

end:
	return;
}

static void dsi_panel_em_config_parse(struct dsi_panel_mode *mode,
		struct device_node *child_timing_np)
{
	const char *act_skip_name = "dsi-panel-act-skip-em-num";
	const char *blk_skip_name = "dsi-panel-blk-skip-em-num";
	int ret;

	mode->ddic_em_en = of_property_read_bool(child_timing_np, "dsi-panel-em-en");
	if (!mode->ddic_em_en)
		return;

	ret = of_property_read_u32(child_timing_np, act_skip_name,
			&mode->act_skip_em_num);
	if (ret) {
		DSI_ERROR("failed to parse %s, disable the em\n", act_skip_name);
		mode->ddic_em_en = false;
		return;
	}

	ret = of_property_read_u32(child_timing_np, blk_skip_name,
			&mode->blk_skip_em_num);
	if (ret) {
		DSI_ERROR("failed to parse %s, disable the em\n", blk_skip_name);
		mode->ddic_em_en = false;
	}
}

static void dsi_panel_te_mode_parse(struct dsi_panel_mode *mode,
		struct device_node *child_timing_np)
{
	int ret;

	/* parse te mode info */
	ret = of_property_read_u32(child_timing_np, "dsi-panel-te-mode",
			&mode->te_mode);
	if (ret) {
		DSI_DEBUG("set default te mode as DSI_TE_MODE_0\n");
		mode->te_mode = DSI_TE_MODE_0;
	} else if (mode->te_mode < 0 || mode->te_mode >= DSI_TE_MODE_MAX) {
		DSI_ERROR("get invalid te mode set as default DSI_TE_MODE_0\n");
		mode->te_mode = DSI_TE_MODE_0;
	}

	if (mode->te_mode == DSI_TE_MODE_3 || mode->te_mode == DSI_TE_MODE_4) {
		mode->cfg_window_mode = DSI_CFG_WINDOW_CWU;
		dsi_config_window_parse(mode, child_timing_np);
		dsi_panel_em_config_parse(mode, child_timing_np);
		dsi_panel_misync_parse(mode, child_timing_np);
	} else {
		mode->cfg_window_mode = DSI_CFG_WINDOW_NORMAL;
		mode->ddic_em_en = false;
	}
}

static int dsi_panel_vrr_parse(struct dsi_panel_mode *modes, u32 num_modes,
		int *index, struct device_node *child_timing_np)
{
	struct dsi_panel_mode *mode = &modes[*index];
	int ret;
	u8 DDIC_SKIP_FRAME_NUM = 1;

	dsi_panel_te_mode_parse(mode, child_timing_np);

	/* parse vrr type info */
	ret = of_property_read_u32(child_timing_np, "dsi-panel-vrr-type",
			&mode->vrr_type);
	if (ret) {
		DSI_DEBUG("set default vrr type as none\n");
		mode->vrr_type = DSI_VRR_NONE;
		ret = 0;
	}

	if ((mode->te_mode == DSI_TE_MODE_3 || mode->te_mode == DSI_TE_MODE_4) &&
			mode->vrr_type != DSI_VRR_LONG_V) {
		DSI_ERROR("te mode %s is not supported with vrr type %s\n",
				dsi_panel_te_mode_name_get(mode->te_mode),
				dsi_panel_vrr_type_name_get(mode->vrr_type));
	}


	switch (mode->vrr_type) {
	case DSI_VRR_SKIP_FRAME:
		if (mode->timing.te_rate < mode->timing.framerate) {
			DSI_DEBUG("get invalid te_rate %d, set it as %d\n",
					mode->timing.te_rate, mode->timing.framerate);
			mode->timing.te_rate = mode->timing.framerate;
		}
		DSI_DEBUG("get dsi-panel-te-rate: %d\n", mode->timing.te_rate);
		mode->skip_frame_num =
				mode->timing.te_rate / mode->timing.framerate - 1;

		DSI_DEBUG("get skip_frame_num: %d\n", mode->skip_frame_num);
		break;
	case DSI_VRR_LONG_V:
		if (mode->te_mode == DSI_TE_MODE_4) {
			mode->skip_frame_num = mode->act_skip_em_num;
			if (mode->ddic_em_en)
				mode->skip_frame_num += mode->blk_skip_em_num;
			else
				mode->skip_frame_num += mode->blk_skip_em_num * DDIC_SKIP_FRAME_NUM;
			DSI_INFO("get skip_frame_num: %d\n", mode->skip_frame_num);

		}
		ret = dsi_panel_mode_flatten(modes, num_modes, index, child_timing_np);
		if (ret)
			DSI_DEBUG("failed to flatten mode %d\n", ret);
		break;
	default:
		break;
	}

	DSI_DEBUG("get vrr type:%d\n", mode->vrr_type);

	return ret;
}

static int dsi_panel_flat_mode_info_parse(struct dsi_panel_mode *mode,
		struct device_node *np)
{
	struct dsi_panel_flat_mode_info *flat_mode_infos, *flat_mode_info;
	const char *gamma_cfg_name = "dsi-panel-flat-mode-gamma-cfg";
	int data_length, num_cfgs;
	int ret, i;
	u32 mipi_addr, flat_on_gamma, flat_off_gamma;

	data_length = of_property_count_u32_elems(np, gamma_cfg_name);
	if (data_length < 0 || data_length % FLAT_MODE_INFO_MEMBER) {
		DSI_DEBUG("dsi-panel-flat-mode-gamma-cfg undefined or invald %d\n",
				data_length);
		return 0;
	}

	num_cfgs = data_length / FLAT_MODE_INFO_MEMBER;
	if (!num_cfgs) {
		DSI_INFO("get empty gamma cfg\n");
		return 0;
	}
	DSI_DEBUG("get %d flat mode gamma cfg\n", num_cfgs);
	flat_mode_infos = kcalloc(num_cfgs, sizeof(*flat_mode_infos), GFP_KERNEL);
	if (!flat_mode_infos)
		return -ENOMEM;

	for (i = 0; i < num_cfgs; ++i) {
		flat_mode_info = &flat_mode_infos[i];
		ret = of_property_read_u32_index(np, gamma_cfg_name,
				i * FLAT_MODE_INFO_MEMBER, &mipi_addr);
		if (ret) {
			DSI_ERROR("failed to parse %d mipi_addr\n", i);
			goto error;
		}

		ret = of_property_read_u32_index(np, gamma_cfg_name,
				i * FLAT_MODE_INFO_MEMBER + 1, &flat_on_gamma);
		if (ret) {
			DSI_ERROR("failed to parse %d flat_on_gamma\n", i);
			goto error;
		}

		ret = of_property_read_u32_index(np, gamma_cfg_name,
				i * FLAT_MODE_INFO_MEMBER + 2, &flat_off_gamma);
		if (ret) {
			DSI_ERROR("failed to parse %d flat_off_gamma\n", i);
			goto error;
		}

		flat_mode_info->mipi_addr = mipi_addr;
		flat_mode_info->flat_on_gamma = flat_on_gamma;
		flat_mode_info->flat_off_gamma = flat_off_gamma;
		DSI_DEBUG("%d-th mode (fps = %d), %d-info, 0x%02X, 0x%02X, 0x%02X\n",
				mode->index, mode->timing.framerate, i,
				mipi_addr, flat_on_gamma, flat_off_gamma);
	}

	mode->flat_mode_info_num = num_cfgs;
	mode->flat_mode_infos = flat_mode_infos;
	return 0;
error:
	mode->flat_mode_info_num = 0;
	mode->flat_mode_infos = NULL;
	kfree(flat_mode_infos);
	return ret;
}

static int dsi_panel_modes_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	struct device_node *timings_np, *child_timing_np;
	struct dsi_panel_mode *modes, *mode, *max_fps_mode;
	int index = 0, ret = 0;
	u32 hdisplay, vdisplay;
	u32 num_modes;
	int i;

	panel_info->vrr_enable = of_property_read_bool(np, "dsi-panel-vrr-enable");
	DSI_DEBUG("panel_info->vrr_enable: %d\n", panel_info->vrr_enable);

	ret = dsi_panel_num_modes_get(panel_info, np);
	if (ret) {
		DSI_ERROR("failed to get the number of modes\n");
		goto error;
	}

	num_modes = panel_info->num_modes;
	modes = kcalloc(num_modes, sizeof(*panel_info->modes), GFP_KERNEL);
	if (!modes)
		return -ENOMEM;

	ret = of_property_read_u32(np, "dsi-panel-width",
		&hdisplay);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-width!\n");
		goto error_release_modes;
	}

	ret = of_property_read_u32(np, "dsi-panel-height",
		&vdisplay);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-height!\n");
		goto error_release_modes;
	}

	timings_np = of_find_node_by_name(np, "dsi-display-timings");
	if (!timings_np) {
		DSI_ERROR("failed to find timings node\n");
		ret = -EFAULT;
		goto error_release_modes;
	}
	for_each_available_child_of_node(timings_np, child_timing_np) {
		mode = &modes[index];
		mode->cur_timing = &mode->timing;
		mode->timing.hdisplay = hdisplay;
		mode->timing.vdisplay = vdisplay;
		ret = dsi_panel_timing_parse(panel_info->host_info.ctrl_mode,
			&mode->timing, child_timing_np);
		if (ret) {
			DSI_ERROR("failed to get panel timing\n");
			goto error_put_node;
		}

		ret = dsi_panel_timing_bak_parse(mode, child_timing_np, &modes[0]);
		if (ret)
			DSI_DEBUG("failed to get panel timing bak\n");

		ret = dsi_panel_cmd_sets_parse(mode->cmd_sets, child_timing_np);
		if (ret) {
			DSI_ERROR("failed to parse panel cmd sets\n");
			goto error_put_node;
		}

		mode->index = index;
		mode->is_flattened_mode = false;
		ret = dsi_panel_flat_mode_info_parse(mode, child_timing_np);
		if (ret) {
			DSI_ERROR("failed to parse flat mode info\n");
			goto error_put_node;
		}

		ret = dsi_panel_vrr_parse(modes, num_modes,
				&index, child_timing_np);
		if (ret) {
			DSI_ERROR("failed to parse panel vrr info\n");
			goto error_put_node;
		}

		dsi_panel_frame_duration_calculate(mode);
#ifdef MI_DISPLAY_MODIFY
		ret = mi_dsi_panel_parse_sub_timing(&mode->mi_timing, child_timing_np);
		if (ret)
			DSI_DEBUG("failed to parse panel mi timing, ret=%d\n", ret);
#endif
		index++;
		DSI_DEBUG("parse %d-th mode (fps = %d) success\n",
				mode->index, mode->timing.framerate);
		of_node_put(child_timing_np);
	}

	max_fps_mode = NULL;
	for (i = 0; i < index; ++i) {
		if (!max_fps_mode) {
			max_fps_mode = &modes[i];
			continue;
		}

		if (max_fps_mode->timing.framerate < modes[i].timing.framerate)
			max_fps_mode = &modes[i];
	}

	panel_info->max_fps_mode = max_fps_mode;
	panel_info->modes = modes;
	panel_info->num_modes = index;
	DSI_DEBUG("get %d timings, %d modes\n", panel_info->num_timings,
			panel_info->num_modes);
	of_node_put(timings_np);
	return 0;

error_put_node:
	of_node_put(child_timing_np);
	of_node_put(timings_np);
error_release_modes:
	for (i = 0; i < index; i++)
		dsi_panel_mode_destroy(&modes[i]);

	kfree(modes);
error:
	panel_info->num_modes = 0;
	panel_info->modes = NULL;
	return ret;
}

static int dsi_panel_video_config_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	const char *burst_mode;
	int ret = 0;

	ret = of_property_read_string(np, "dsi-burst-mode", (const char **)&burst_mode);
	if (ret) {
		DSI_WARN("failed to get dsi-burst-mode, set as default: " \
				"non burst with sync pulses\n");
		panel_info->host_info.burst_mode_type = NON_BURST_WITH_SYNC_PULSES;
		ret = 0;
	} else if (!strcmp(burst_mode, "non_burst_sync_events")) {
		panel_info->host_info.burst_mode_type = NON_BURST_WITH_SYNC_EVENTS;
	} else if (!strcmp(burst_mode, "non_burst_sync_pulses")) {
		panel_info->host_info.burst_mode_type = NON_BURST_WITH_SYNC_PULSES;
	} else if (!strcmp(burst_mode, "burst_mode")) {
		panel_info->host_info.burst_mode_type = BURST_MODE;
	} else {
		DSI_ERROR("get invalid transmit mode, , set as default: " \
				"non burst with sync pulses\n");
		panel_info->host_info.burst_mode_type =
				NON_BURST_WITH_SYNC_PULSES;
	}

	DSI_INFO("get dsi-burst-mode %s\n", burst_mode);
	return ret;
}

static int dsi_panel_ctrl_mode_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	const char *work_mode;
	int ret = 0;

	ret = of_property_read_string(np,
			"dsi-panel-type", (const char **)&work_mode);

	if (ret) {
		DSI_WARN("failed to parse dsi-panel-type, set as default: cmd mode\n");
		panel_info->host_info.ctrl_mode = DSI_CMD_MODE;
		return 0;
	} else if (!strcmp(work_mode, "dsi_video_mode")) {
		panel_info->host_info.ctrl_mode = DSI_VIDEO_MODE;
		ret = dsi_panel_video_config_parse(panel_info, np);
		if (ret) {
			DSI_ERROR("failed to parse panel video mode config\n");
			ret = 0;
		}
	} else if (!strcmp(work_mode, "dsi_cmd_mode")) {
		panel_info->host_info.ctrl_mode = DSI_CMD_MODE;
	} else {
		DSI_ERROR("invalid panel op mode\n");
		return -EINVAL;
	}

	DSI_DEBUG("get dsi-panel-type: %s\n", work_mode);
	return 0;
}

static int dsi_panel_phy_type_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	const char *phy_type;
	int ret = 0;

	ret = of_property_read_string(np,
			"dsi-panel-phy-type", (const char **)&phy_type);

	if (ret) {
		DSI_WARN("set default panel phy type: dphy\n");
		panel_info->host_info.phy_info.phy_type = DSI_PHY_TYPE_DPHY;
		ret = 0;
		goto exit;
	} else if (!strcmp(phy_type, "dphy")) {
		panel_info->host_info.phy_info.phy_type = DSI_PHY_TYPE_DPHY;
	} else if (!strcmp(phy_type, "cphy")) {
		panel_info->host_info.phy_info.phy_type = DSI_PHY_TYPE_CPHY;
	} else {
		DSI_ERROR("invalid panel phy type:%s, set is as default dphy\n",
				phy_type);
		panel_info->host_info.phy_info.phy_type = DSI_PHY_TYPE_DPHY;
	}

	DSI_DEBUG("get panel phy type:%d(%s)\n",
			panel_info->host_info.phy_info.phy_type, phy_type);
exit:
	return ret;
}

static int dsi_panel_clk_type_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	const char *clk_type;
	int ret = 0;

	ret = of_property_read_string(np,
			"dsi-panel-clk-type", (const char **)&clk_type);

	if (ret) {
		DSI_WARN("set default panel clk type: dphy\n");
		panel_info->host_info.phy_info.clk_type =
				DSI_PHY_CONTINUOUS_CLK;
		ret = 0;
	} else if (!strcmp(clk_type, "continuous")) {
		panel_info->host_info.phy_info.clk_type =
				DSI_PHY_CONTINUOUS_CLK;
	} else if (!strcmp(clk_type, "non_continuous")) {
		panel_info->host_info.phy_info.clk_type =
				DSI_PHY_NON_CONTINUOUS_CLK;
	} else {
		DSI_WARN("invalid panel phy type:%s, set is as default non continus\n",
				clk_type);
		panel_info->host_info.phy_info.clk_type =
				DSI_PHY_NON_CONTINUOUS_CLK;
	}

	DSI_DEBUG("get panel clk type:%d(%s)\n",
			panel_info->host_info.phy_info.clk_type, clk_type);
	return ret;
}

static int dsi_panel_lane_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	u32 i, lane_num;
	int ret = 0;
	struct phy_info *phy_info = &panel_info->host_info.phy_info;

	ret = of_property_read_u32(np, "dsi-panel-lane-number", &lane_num);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-lane-number!\n");
		goto error;
	}
	switch (lane_num) {
	case 1:
		phy_info->lane_num = DSI_PHY_1LANE;
		break;
	case 2:
		phy_info->lane_num = DSI_PHY_2LANE;
		break;
	case 3:
		phy_info->lane_num = DSI_PHY_3LANE;
		break;
	default:
		phy_info->lane_num = DSI_PHY_4LANE;
		break;
	}

	DSI_DEBUG("get phy lane_num: %d\n", lane_num);

	ret = of_property_read_u32(np, "dsi-panel-lane-rate", &phy_info->lane_rate);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-lane-rate!\n");
		goto error;
	}
	phy_info->cur_lane_rate = phy_info->lane_rate;

	DSI_DEBUG("lane_rate: %d\n", phy_info->lane_rate);

	/*
	 * there is no dsi-panel-lane-rate-bak node if doesnt support
	 * mipi dynamic frequency
	 */
	phy_info->lane_rate_baks_num =
			of_property_count_u32_elems(np, "dsi-panel-lane-rate-bak");
	if (phy_info->lane_rate_baks_num > DSI_MIPI_DYN_FREQ_MAX) {
		DSI_DEBUG("failed to count dsi-panel-lane-rate-bak\n");
		phy_info->lane_rate_baks_num = 0;
		ret = 0;
	} else {
		DSI_DEBUG("dsi-panel-lane-rate-bak count is %d\n",
				phy_info->lane_rate_baks_num);

		ret = of_property_read_u32_array(np, "dsi-panel-lane-rate-bak",
				phy_info->lane_rate_baks, phy_info->lane_rate_baks_num);
		if (ret) {
			DSI_DEBUG("failed to get dsi-panel-lane-rate-bak\n");
			phy_info->lane_rate_baks_num = 0;
			ret = 0;
		} else {
			for (i = 0; i < phy_info->lane_rate_baks_num; i++)
				DSI_DEBUG("lane-rate-bak%d: %d\n", i, phy_info->lane_rate_baks[i]);
		}
	}

error:
	return ret;
}

static void __maybe_unused dsi_panel_dsc_info_dump(struct dsc_parms_priv *dsc)
{
	if (!dsc) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	DSI_DEBUG("dsc_en:%d\n", dsc->dsc_en);
	if (!dsc->dsc_en)
		return;

	DSI_DEBUG("dsc_version_major:%d\n", dsc->dsc_version_major);
	DSI_DEBUG("dsc_version_minor:%d\n", dsc->dsc_version_minor);
	DSI_DEBUG("pic_height:%d\n", dsc->pic_height);
	DSI_DEBUG("pic_width:%d\n", dsc->pic_width);
	DSI_DEBUG("slice_height:%d\n", dsc->slice_height);
	DSI_DEBUG("slice_width:%d\n", dsc->slice_width);
	DSI_DEBUG("bits_per_component:%d\n", dsc->bits_per_component);
	DSI_DEBUG("bits_per_pixel:%d\n", dsc->bits_per_pixel);
}

static int dsi_panel_parse_custom_pps(struct dsc_parms_priv *dsc,
		struct device_node *np)
{
	int pps_size, ret, i;
	u8 *customized_pps;
	const char *name = "dsi-panel-dsc-pps-table";

	pps_size = of_property_count_u8_elems(np, name);
	if (pps_size < 1) {
		DSI_INFO("no customized pps table size\n");
		return 0;
	}

	if (pps_size != DSC_PPS_TABLE_BYTES_SIZE) {
		DSI_ERROR("get invalid pps table size %d\n", pps_size);
		return -EINVAL;
	}

	customized_pps = kcalloc(pps_size, sizeof(u8), GFP_KERNEL);
	if (!customized_pps)
		return -ENOMEM;

	ret = of_property_read_u8_array(np, name, customized_pps, pps_size);
	if (ret) {
		DSI_ERROR("failed to get customized pps table\n");
		goto error;
	}

	DSI_DEBUG("get customized pps table\n");
	for (i = 0; i < DSC_PPS_TABLE_BYTES_SIZE; i++)
		DSI_DEBUG("PPS[%d]: 0x%x\n", i, customized_pps[i]);

	dsc->customized_pps_table = customized_pps;
	return 0;
error:
	kfree(customized_pps);
	return -EINVAL;
}

static int dsi_panel_dsc_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	struct dsc_parms_priv *dsc = &panel_info->host_info.dsc_parms;
	const char *compression_mode;
	u32 version;
	int ret;

	dsc->dsc_en = false;
	ret = of_property_read_string(np, "dsi-panel-dsc-compression-mode",
			(const char **)&compression_mode);
	DSI_DEBUG("ret = %d, compression mode = %s\n", ret, compression_mode);
	if (ret || strcmp(compression_mode, "dsc")) {
		DSI_INFO("panel not support dsc\n");
		goto exit;
	}

	ret = of_property_read_u32(np, "dsi-panel-dsc-version",
			&version);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-dsc-version!\n");
		goto dsc_parse_err;
	}
	dsc->dsc_version_major = DSC_VERSION_MAJOR_V1;
	switch (version) {
	case DSC_VERSION_V11:
		dsc->dsc_version_minor = DSC_VERSION_MINOR_V1;
		break;
	case DSC_VERSION_V12A:
		dsc->dsc_version_minor = DSC_VERSION_MINOR_V2A;
		break;
	default:
		DSI_ERROR("dsc version (0x%x) is out of range.\n", version);
		goto dsc_parse_err;
	}

	ret = of_property_read_u32(np, "dsi-panel-dsc-pic-height",
			&dsc->pic_height);
	if (ret) {
		DSI_ERROR("failed to get dsc-pic-heigh!\n");
		goto dsc_parse_err;
	}

	ret = of_property_read_u32(np, "dsi-panel-dsc-pic-width",
			&dsc->pic_width);
	if (ret) {
		DSI_ERROR("failed to get dsc-pic-heigh!\n");
		goto dsc_parse_err;
	}

	ret = of_property_read_u32(np, "dsi-panel-dsc-slice-height",
			&dsc->slice_height);
	if (ret) {
		DSI_ERROR("failed to get dsc-sliceh!\n");
		goto dsc_parse_err;
	}

	ret = of_property_read_u32(np, "dsi-panel-dsc-slice-width",
			&dsc->slice_width);
	if (ret) {
		DSI_ERROR("failed to get dsc-slicew!\n");
		goto dsc_parse_err;
	}

	ret = of_property_read_u8(np, "dsi-panel-dsc-bpc", &dsc->bits_per_component);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-dsc-bpc!\n");
		goto dsc_parse_err;
	}

	/* bits per pixel after dsc compression */
	ret = of_property_read_u8(np, "dsi-panel-dsc-bpp", &dsc->bits_per_pixel);
	if (ret) {
		DSI_ERROR("failed to get dsi-panel-dsc-bpp!\n");
		goto dsc_parse_err;
	}

	ret = dsi_panel_parse_custom_pps(dsc, np);
	if (ret) {
		DSI_ERROR("failed to get customized pps table!\n");
		goto dsc_parse_err;
	}

	dsc->dsc_en = true;
exit:
	dsi_panel_dsc_info_dump(dsc);
	return 0;

dsc_parse_err:
	DSI_ERROR("parse dsc info error, set dsc_en as false\n");
	dsc->dsc_en = false;
	return ret;
}

static int dsi_panel_color_format_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	struct dsc_parms_priv *parms_priv = &panel_info->host_info.dsc_parms;
	enum dsi_pixel_format color_fmt;
	bool dsc_en;
	int ret = 0;
	int bpp;

	ret = of_property_read_u32(np, "dsi-panel-bpp", &bpp);
	if (ret) {
		DSI_WARN("failed to get dsi-panel-bpp, set as default 24\n");
		bpp = 24;
	} else {
		DSI_DEBUG("get panel bpp %d!\n", bpp);
	}

	ret = of_property_read_u32(np, "dsi-panel-spr-pack-format",
			&panel_info->host_info.spr_pack_format);
	if (ret) {
		panel_info->host_info.spr_pack_format = 0;
	} else {
		parms_priv->native_422_en = true;
		DSI_DEBUG("get panel spr format %d!\n",
				panel_info->host_info.spr_pack_format);
	}

	switch (bpp) {
	case 18:
		color_fmt = DSI_FMT_RGB666;
		break;
	case 30:
		color_fmt = DSI_FMT_RGB101010;
		break;
	default:
		/* if DSC is enabled, the color format should be RGB888 */
		color_fmt = DSI_FMT_RGB888;
	}

	dsc_en = panel_info->host_info.dsc_parms.dsc_en;
	panel_info->host_info.bpp = bpp;
	panel_info->host_info.color_fmt = dsc_en ? DSI_FMT_DSC : color_fmt;

	switch (panel_info->host_info.spr_pack_format) {
	case 8:
		panel_info->host_info.color_fmt = DSI_FMT_SPR101010;
		break;
	case 10:
		panel_info->host_info.color_fmt = DSI_FMT_SPR101010;
		break;
	default:
		DSI_DEBUG("get color format failed: %d\n", panel_info->host_info.spr_pack_format);
		break;
	}

	DSI_DEBUG("get color format:%d\n",
			panel_info->host_info.color_fmt);

	return 0;
}

static int dsi_panel_host_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	int i;
	u8 port_mask;
	int ret = 0;
	struct dsi_panel_host_info *host_info = &panel_info->host_info;

	ret = dsi_panel_ctrl_mode_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get panel op mode\n");

	ret = dsi_panel_dsc_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get dsc info\n");

	/* The color format should be parsed after parsing the DSC info.*/
	ret = dsi_panel_color_format_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get panel color format !\n");

	ret = dsi_panel_phy_type_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get panel phy type\n");

	ret = dsi_panel_clk_type_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get panel clk type\n");

	ret = dsi_panel_lane_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to get lane info\n");

	ret = of_property_read_u32(np, "dsi-panel-pixel-clock",
			&host_info->pixel_clk_rate);
	if (ret)
		DSI_ERROR("failed to get dsi-panel-pixel-clock!\n");
	host_info->cur_pixel_clk_rate = host_info->pixel_clk_rate;

	ret = of_property_read_u32(np, "dsi-panel-pixel-clock-div",
			&host_info->pixel_clk_div);
	if (ret)
		host_info->pixel_clk_div = 0;

	DSI_DEBUG("get dsi pixel_clk_rate %d, div %d\n",
		host_info->pixel_clk_rate, host_info->pixel_clk_div);

	host_info->pixel_clk_rate_baks_num =
			of_property_count_u32_elems(np, "dsi-panel-pixel-clock-bak");
	if (host_info->pixel_clk_rate_baks_num > DSI_MIPI_DYN_FREQ_MAX) {
		DSI_DEBUG("failed to get dsi-panel-pixel-clock-bak!\n");
		host_info->pixel_clk_rate_baks_num = 0;
	} else {
		DSI_DEBUG("dsi-panel-pixel-clock-bak count %d\n",
				host_info->pixel_clk_rate_baks_num);

		ret = of_property_read_u32_array(np, "dsi-panel-pixel-clock-bak",
				host_info->pixel_clk_rate_baks,
				host_info->pixel_clk_rate_baks_num);
		if (ret)
			DSI_DEBUG("failed to get dsi-panel-pixel-clock-bak!\n");

		for (i = 0; i < host_info->pixel_clk_rate_baks_num; i++)
			DSI_DEBUG("dsi-panel-pixel-clock-baks[%d] %d\n",
					i, host_info->pixel_clk_rate_baks[i]);
	}

	ret = of_property_read_u32(np, "dsi-panel-ipi-pll-sel",
			&panel_info->host_info.ipi_pll_sel);
	if (ret) {
		panel_info->host_info.ipi_pll_sel = DSI_PIXEL_CLOCK_PHY_PLL;
		DSI_DEBUG("default use phy pll\n");
	}
	DSI_DEBUG("ipi pixel clock use %d\n", panel_info->host_info.ipi_pll_sel);

	ret = of_property_read_u32(np, "dsi-panel-phy-amplitude",
			&panel_info->host_info.phy_info.phy_amplitude);
	if (ret)
		panel_info->host_info.phy_info.phy_amplitude = PHY_AMPLITUDE_200MV;

	ret = of_property_read_u32(np, "dsi-panel-phy-oa-setr",
			&panel_info->host_info.phy_info.phy_oa_setr);
	if (ret)
		panel_info->host_info.phy_info.phy_oa_setr = 0;

	ret = of_property_read_u32(np, "dsi-panel-phy-eqa",
			&panel_info->host_info.phy_info.phy_eqa);
	if (ret)
		panel_info->host_info.phy_info.phy_eqa = 0;

	ret = of_property_read_u32(np, "dsi-panel-phy-eqb",
			&panel_info->host_info.phy_info.phy_eqb);
	if (ret)
		panel_info->host_info.phy_info.phy_eqb = 0;

	ret = of_property_read_u32(np, "dsi-panel-phy-boost",
			&panel_info->host_info.phy_info.phy_boost);
	if (ret)
		panel_info->host_info.phy_info.phy_boost = PHY_BOOST_100;

	ret = of_property_read_u32(np, "dsi-panel-virtual-channel",
			&host_info->virtual_channel);
	if (ret) {
		DSI_DEBUG("failed to get dsi-panel-virtual-channel, set as default 0!\n");
		host_info->virtual_channel = 0;
	} else {
		DSI_DEBUG("virtual_channel %d\n", host_info->virtual_channel);
	}

	host_info->bta_en = of_property_read_bool(np, "dsi-panel-bta-enable");
	DSI_DEBUG("bta_en %d!\n", host_info->bta_en);

	host_info->eotp_en = of_property_read_bool(np, "dsi-panel-eotp-enable");
	DSI_DEBUG("eotp_en %d!\n", host_info->eotp_en);

	ret = of_property_read_u8(np, "dsi-panel-port-mask", &port_mask);
	if (ret) {
		DSI_WARN("failed to get port mask, set it as default 0x1(dsi-0)\n");
		port_mask = BIT(DSI_PORT_0);
	}

	host_info->port_mask = port_mask;
	host_info->sbs_en = false;
	if ((port_mask & BIT(DSI_PORT_0)) && (port_mask & BIT(DSI_PORT_1)))
		host_info->sbs_en = true;

	ret = of_property_read_u8(np, "dsi-panel-te-sel", &host_info->te_sel);
	if (ret) {
		DSI_WARN("failed to get te select\n");
		host_info->te_sel = 0;  // gpio te
		ret = 0;
	}

	DSI_DEBUG("amplitude %d, oa_setr %d, eqa %d, eqb %d, port_mask %d, sbs %d\n",
		panel_info->host_info.phy_info.phy_amplitude,
		panel_info->host_info.phy_info.phy_oa_setr,
		panel_info->host_info.phy_info.phy_eqa,
		panel_info->host_info.phy_info.phy_eqb,
		host_info->port_mask,
		host_info->sbs_en);

	return ret;
}

static int dsi_panel_power_state_parse(struct device_node *np,
		const char *state_seq_name, int seq_index,
		struct dsi_panel_power_state *state)
{
	u32 level, delay_ms;
	int ret;

	ret = of_property_read_u32_index(np, state_seq_name, seq_index << 1,
			&level);
	if (ret) {
		DSI_ERROR("index-%d failed to parse state level\n", seq_index);
		return ret;
	}

	ret = of_property_read_u32_index(np, state_seq_name,
			(seq_index << 1) + 1, &delay_ms);
	if (ret) {
		DSI_ERROR("index-%d failed to parse state delay_ms\n", seq_index);
		return ret;
	}

	state->level = level;
	state->delay_ms = delay_ms;
	DSI_DEBUG("index-%d %s, level: %d, delay_ms: %d\n", seq_index,
			state_seq_name, level, delay_ms);
	return 0;
}

static int dsi_panel_reset_ctrl_parse(struct dsi_panel *panel,
		const char *gpio_name,
		const char *state_seq_name)
{
	struct reset_ctrl *reset_ctrl;
	struct device_node *np;
	u32 state_num, data_length = 0;
	u32 state_seq_size;
	int ret = 0;
	int i;

	np = panel->mipi_device.dev.of_node;
	reset_ctrl = &panel->panel_info.reset_ctrl;
	reset_ctrl->gpio = devm_gpiod_get(&panel->mipi_device.dev,
			gpio_name, GPIOD_ASIS);
	if (IS_ERR_OR_NULL(reset_ctrl->gpio)) {
		DSI_ERROR("%s is not set\n", gpio_name);
		reset_ctrl->state_num = 0;
		goto error;
	}

	/* parse state sequence */
	data_length = of_property_count_u32_elems(np, state_seq_name);
	if (!data_length || (data_length % 2)) {
		DSI_ERROR("invalid %s state sequence\n", state_seq_name);
		ret = -EINVAL;
		goto error;
	}

	DSI_DEBUG("get %d u32 raw data\n", data_length);
	state_num = data_length >> 1;
	state_seq_size = state_num * sizeof(struct dsi_panel_power_state);
	reset_ctrl->state_sequence = kzalloc(state_seq_size, GFP_KERNEL);
	if (!reset_ctrl->state_sequence) {
		ret = -ENOMEM;
		goto error;
	}

	for (i = 0; i < state_num; i++) {
		ret = dsi_panel_power_state_parse(np, state_seq_name, i,
				&reset_ctrl->state_sequence[i]);
		if (ret) {
			DSI_ERROR("failed to parse %d state sequence\n", i);
			goto error_release_sequence;
		}
	}

	ret = of_property_read_u32(np, "dsi-panel-delay-ms-before-reset-off",
			&reset_ctrl->delay_ms_before_reset_off);
	if (ret) {
		reset_ctrl->delay_ms_before_reset_off = 0;
		ret = 0;
		DSI_DEBUG("set delay_ms_before_reset_off as default 0\n");
	}

	DSI_DEBUG("get delay_ms_before_reset_off: %d\n",
			reset_ctrl->delay_ms_before_reset_off);

	reset_ctrl->reset_after_lp11 = of_property_read_bool(np,
			"dsi-panel-reset-after-lp11");
	DSI_DEBUG("reset_after_lp11:%d\n", reset_ctrl->reset_after_lp11);
	reset_ctrl->state_num = state_num;
	return 0;

error_release_sequence:
	reset_ctrl->state_num = 0;
	kfree(reset_ctrl->state_sequence);
error:
	return ret;
}

static void dsi_panel_reset_ctrl_release(struct reset_ctrl *reset_ctrl)
{
	kfree(reset_ctrl->state_sequence);
	reset_ctrl->state_sequence = NULL;
	reset_ctrl->state_num = 0;
}

static int dsi_panel_hdr_parse(struct dsi_panel_info *panel_info,
		struct device_node *np)
{
	struct dsi_panel_hdr_caps *hdr_info;
	int index;
	int ret = 0;

	hdr_info = &panel_info->hdr_info;
	hdr_info->hdr_enabled = of_property_read_bool(np,
			"dsi-panel-hdr-enabled");

	DSI_DEBUG("get hdr enabled:%d\n", hdr_info->hdr_enabled);

	if (hdr_info->hdr_enabled) {
		for (index = 0; index < COLOR_PRIMATIES_COORDS; index++) {
			ret = of_property_read_u32_index(np,
				"dsi-panel-hdr-color-primaries",
				index, &hdr_info->color_primaries[index]);
			if (ret)
				DSI_DEBUG("dsi panel peak brightness is not defined\n");
		}

		ret = of_property_read_u32(np,
				"dsi-panel-peak-brightness",
				&hdr_info->peak_brightness);
		if (ret) {
			DSI_ERROR("dsi panel peak brightness is not defined\n");
			hdr_info->hdr_enabled = false;
			goto error;
		}

		ret = of_property_read_u32(np,
				"dsi-panel-blackness-level",
				&hdr_info->blackness_level);
		if (ret) {
			DSI_ERROR("dsi panel blackness level is not defined\n");
			hdr_info->hdr_enabled = false;
			goto error;
		}

		DSI_DEBUG("get hdr peak brightness:%d, backness level:%d\n",
				hdr_info->peak_brightness,
				hdr_info->blackness_level);
	}

error:
	return ret;
}

static void dsi_panel_supply_add_device_link(struct device_node *np,
		struct dsi_panel_power_supply *power_supply_info,
		struct device *panel_dev)
{
	struct device_node *parent_node;
	struct platform_device *pdev;
	struct device_node *supplier_node;
	struct i2c_client *client;
	struct device *supplier = NULL;
	struct device_link *link;
	char supply_name[64];

	snprintf(supply_name, sizeof(supply_name), "%s-supply",
			power_supply_info->name);
	supplier_node = of_parse_phandle(np, supply_name, 0);
	if (!supplier_node)
		return;

	client = of_find_i2c_device_by_node(supplier_node);
	if (client) {
		supplier = &client->dev;
	} else {
		pdev = of_find_device_by_node(supplier_node);
		if (pdev)
			supplier = &pdev->dev;
	}

	if (!supplier) {
		parent_node = of_get_parent(supplier_node);
		if (parent_node) {
			client = of_find_i2c_device_by_node(parent_node);
			if (client) {
				supplier = &client->dev;
			} else {
				pdev = of_find_device_by_node(parent_node);
				if (pdev)
					supplier = &pdev->dev;
			}
			of_node_put(parent_node);
		}
	}
	of_node_put(supplier_node);

	if (!supplier)
		return;

	link = device_link_add(panel_dev, supplier,
			DL_FLAG_PM_RUNTIME | DL_FLAG_STATELESS);
	if (!link) {
		DSI_WARN("device_link_add to %s failed\n", dev_name(supplier));
		put_device(supplier);
		return;
	}
	put_device(supplier);

	power_supply_info->supplier = supplier;
}

static int dsi_panel_supply_seq_parse(struct device_node *np,
		const char *seq_name, const char *type_name, int index,
		struct dsi_panel_power_supply *power_supply_info,
		struct device *panel_dev)
{
	const char *power_name, *power_type;
	int ret;

	ret = of_property_read_string_index(np, seq_name, index, &power_name);
	if (ret) {
		DSI_ERROR("failed to parse power_name, index: %d\n", index);
		return ret;
	}
	DSI_DEBUG("index-%d power_name: %s\n", index, power_name);

	ret = of_property_read_string_index(np, type_name, index, &power_type);
	if (ret) {
		DSI_ERROR("failed to parse power_type, index: %d\n", index);
		power_supply_info->power_type = DSI_PANEL_POWER_TYPE_INVALID;
		return ret;
	}
	DSI_DEBUG("index-%d power_type: %s\n", index, power_type);

	if (!strcmp(power_type, "GPIO")) {
		power_supply_info->power_type = DSI_PANEL_POWER_TYPE_GPIO;
		power_supply_info->gpio_id =
				devm_gpiod_get(panel_dev, power_name, GPIOD_ASIS);
		if (IS_ERR_OR_NULL(power_supply_info->gpio_id)) {
			DSI_ERROR("index-%d invalid gpio: %s\n",
					index, power_name);
			return -EINVAL;
		}
	} else if (!strcmp(power_type, "LDO")) {
		power_supply_info->power_type = DSI_PANEL_POWER_TYPE_LDO;
		power_supply_info->regulator =
				regulator_get(panel_dev, power_name);
		if (IS_ERR_OR_NULL(power_supply_info->regulator)) {
			DSI_ERROR("index-%d failed to get regulator\n", index);
			return -EINVAL;
		}
		DSI_DEBUG("index-%d get ldo %s success\n", index, power_name);

		dsi_panel_supply_add_device_link(np, power_supply_info, panel_dev);

		/* Vote regulator when continus display */
		if (is_cont_display_enabled()) {
			ret = regulator_enable(power_supply_info->regulator);
			if (ret) {
				DSI_ERROR("index-%d enable regulator failed\n",
						index);
				return ret;
			}
			power_supply_info->enabled = true;
			power_supply_info->disable_failed = false;
			DSI_DEBUG("index-%d enable regulator success\n", index);
		}
	} else {
		power_supply_info->power_type = DSI_PANEL_POWER_TYPE_INVALID;
		DSI_ERROR("index-%d get invalid type %s\n", index, power_type);
		return ret;
	}

	power_supply_info->name = power_name;
	return ret;
}

static int dsi_panel_supply_state_parse(struct device_node *np,
		const char *on_state_name, const char *off_state_name,
		int index, struct dsi_panel_power_supply *power_supply_info)
{
	int ret;

	ret = dsi_panel_power_state_parse(np, on_state_name, index,
			&power_supply_info->on_state);
	if (ret) {
		DSI_ERROR("index-%d failed to parse %s\n", index, on_state_name);
		return ret;
	}

	ret = dsi_panel_power_state_parse(np, off_state_name, index,
			&power_supply_info->off_state);
	if (ret) {
		DSI_ERROR("index-%d failed to parse %s\n", index, off_state_name);
		return ret;
	}

	return 0;
}


static int dsi_panel_power_supply_parse(struct dsi_panel_power_seq *io_seq,
		struct device_node *np, struct device *panel_dev)
{
	struct dsi_panel_power_supply *power_supply_infos, *power_supply_info;
	const char *seq_name = "dsi-panel-power-seq";
	const char *type_name = "dsi-panel-power-type";
	const char *on_state_name = "dsi-panel-power-on-state";
	const char *off_state_name = "dsi-panel-power-off-state";
	const char *off_to_on_delay_name = "dsi-panel-power-off-to-on-delay-ms";
	int seq_size, type_size, on_state_size, off_state_size;
	int seq_idx;
	int ret = 0;

	seq_size = of_property_count_strings(np, seq_name);
	DSI_DEBUG("get power supply seq_size: %d\n", seq_size);
	type_size = of_property_count_strings(np, type_name);
	DSI_DEBUG("get power supply type_size: %d\n", type_size);
	on_state_size = of_property_count_u32_elems(np, on_state_name);
	if (on_state_size < 0 || on_state_size % PANEL_POWER_STATE_SIZE) {
		DSI_ERROR("get invalid on_state_size %d\n", on_state_size);
		return -EINVAL;
	}
	on_state_size >>= 1;
	DSI_DEBUG("get on_state_size: %d\n", on_state_size);

	off_state_size = of_property_count_u32_elems(np, off_state_name);
	if (off_state_size < 0 || off_state_size % PANEL_POWER_STATE_SIZE) {
		DSI_ERROR("get invalid off_state_size %d\n", off_state_size);
		return -EINVAL;
	}
	off_state_size >>= 1;
	DSI_DEBUG("get off_state_size: %d\n", off_state_size);
	if (seq_size != type_size || seq_size != on_state_size ||
			seq_size != off_state_size) {
		DSI_ERROR("get invalid power info size, " \
				"seq_size: %d," \
				"type_size: %d," \
				"on_state_size: %d," \
				"off_state_size: %d\n",
				seq_size, type_size,
				on_state_size, off_state_size);
		return -EINVAL;
	}

	power_supply_infos = kcalloc(seq_size, sizeof(*power_supply_info), GFP_KERNEL);
	if (!power_supply_infos)
		return -ENOMEM;

	for (seq_idx = 0; seq_idx < seq_size; ++seq_idx) {
		power_supply_info = &power_supply_infos[seq_idx];
		ret = dsi_panel_supply_seq_parse(np, seq_name, type_name,
				seq_idx, power_supply_info, panel_dev);
		if (ret) {
			DSI_ERROR("failed to parse %d-th power_type\n", seq_idx);
			goto error;
		}

		ret = dsi_panel_supply_state_parse(np, on_state_name,
				off_state_name, seq_idx, power_supply_info);
		if (ret) {
			DSI_ERROR("failed to parse %d-th power state\n", seq_idx);
			goto error;
		}
	}

	ret = of_property_read_u32(np, "dsi-panel-power-sub-seperate-index-after-reset",
		&io_seq->sub_seq_power_index_after_reset);
	if (ret) {
		io_seq->sub_seq_power_index_after_reset = seq_size;
		DSI_DEBUG("set dsi panel power seq index after reset as seq_size\n");
		ret = 0;
	} else {
		DSI_INFO("get sub_seq_power_index_after_reset: 0x%x\n",
			io_seq->sub_seq_power_index_after_reset);
	}

	ret = of_property_read_u32(np, off_to_on_delay_name,
			&io_seq->power_off_to_on_delay_ms);
	if (ret) {
		io_seq->power_off_to_on_delay_ms = 0;
		ret = 0;
	}
	DSI_DEBUG("power off to on delay: %u ms\n",
			io_seq->power_off_to_on_delay_ms);

	io_seq->supply_info_num = seq_size;
	io_seq->power_supply_infos = power_supply_infos;
	return ret;
error:
	io_seq->supply_info_num = 0;
	io_seq->power_off_to_on_delay_ms = 0;
	io_seq->power_supply_infos = NULL;
	kfree(power_supply_infos);
	return ret;
}

static int dsi_panel_pinctrl_info_parse(struct dsi_panel_info *panel_info,
		struct device *panel_dev)
{
	struct dsi_panel_pinctrl_info *pinctrl_info;
	bool support_te_func_switch;
	int ret = 0;

	pinctrl_info = &panel_info->pinctrl_info;

	pinctrl_info->pinctrl_ptr = pinctrl_get(panel_dev);
	if (IS_ERR_OR_NULL(pinctrl_info->pinctrl_ptr)) {
		DSI_ERROR("failed to get pinctrl handle\n");
		ret = PTR_ERR(pinctrl_info->pinctrl_ptr);
		goto error;
	}

	pinctrl_info->work_state = pinctrl_lookup_state(pinctrl_info->pinctrl_ptr,
			"work");
	if (IS_ERR_OR_NULL(pinctrl_info->work_state)) {
		DSI_ERROR("failed to get pinctrl work state\n");
		ret = PTR_ERR(pinctrl_info->work_state);
		goto error_with_release_pinctrl;
	} else {
		DSI_DEBUG("get default pinctrl state success\n");
	}

	pinctrl_info->sleep_state = pinctrl_lookup_state(pinctrl_info->pinctrl_ptr,
			"sleep");
	if (IS_ERR_OR_NULL(pinctrl_info->sleep_state)) {
		DSI_ERROR("failed to get pinctrl sleep state\n");
		ret = PTR_ERR(pinctrl_info->sleep_state);
		goto error_with_release_pinctrl;
	} else {
		DSI_DEBUG("get pinctrl state success\n");
	}

	support_te_func_switch = !of_property_read_bool(panel_dev->of_node, "dsi-panel-disable-te-func-switch");
	if (panel_info->host_info.ctrl_mode == DSI_CMD_MODE && support_te_func_switch) {
		pinctrl_info->te_work_state = pinctrl_lookup_state(
			pinctrl_info->pinctrl_ptr, "te_work");
		if (IS_ERR_OR_NULL(pinctrl_info->te_work_state)) {
			DSI_ERROR("failed to get pinctrl te_work state\n");
			ret = PTR_ERR(pinctrl_info->te_work_state);
			goto error_with_release_pinctrl;
		} else {
			DSI_DEBUG("get te_work state success\n");
		}

		pinctrl_info->te_gpio_state = pinctrl_lookup_state(
			pinctrl_info->pinctrl_ptr, "te_gpio");
		if (IS_ERR_OR_NULL(pinctrl_info->te_gpio_state)) {
			DSI_ERROR("failed to get pinctrl te_gpio state\n");
			ret = PTR_ERR(pinctrl_info->te_gpio_state);
			goto error_with_release_pinctrl;
		} else {
			DSI_DEBUG("get te_gpio state success\n");
		}

	}

	DSI_DEBUG("parse panel regulator success\n");
	return 0;

error_with_release_pinctrl:
	pinctrl_put(pinctrl_info->pinctrl_ptr);
error:
	return ret;
}

static void dsi_panel_resource_release(struct dsi_panel *panel)
{
	struct dsi_panel_power_supply *power_supply_infos, *power_supply_info;
	struct device *panel_dev = &panel->mipi_device.dev;
	u32 supply_info_num;
	int i;

	power_supply_infos = panel->panel_info.power_seq.power_supply_infos;
	supply_info_num = panel->panel_info.power_seq.supply_info_num;

	for (i = 0; i < supply_info_num; i++) {
		power_supply_info = &power_supply_infos[i];
		if (power_supply_info->power_type == DSI_PANEL_POWER_TYPE_GPIO) {
			power_supply_info->gpio_id = NULL;
			continue;
		}

		if (power_supply_info->power_type != DSI_PANEL_POWER_TYPE_LDO ||
		    !power_supply_info->supplier)
			continue;

		device_link_remove(panel_dev, power_supply_info->supplier);
		power_supply_info->supplier = NULL;
	}

	dsi_panel_reset_ctrl_release(&panel->panel_info.reset_ctrl);
}

static int dsi_panel_info_parse(struct dsi_panel *panel)
{
	struct dsi_panel_info *panel_info = &panel->panel_info;
	struct device_node *np;
	int ret = 0;

	np = panel->mipi_device.dev.of_node;
	if (!np) {
		DSI_ERROR("panel deivce node is null\n");
		return -EINVAL;
	}

	ret = dsi_panel_common_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to parse panel common info\n");

	ret = dsi_panel_hdr_parse(panel_info, np);
	if (ret)
		DSI_ERROR("failed to parse panel hdr info\n");

	ret = dsi_panel_host_parse(panel_info, np);
	if (ret) {
		DSI_ERROR("failed to get host info\n");
		return ret;
	}

	ret = dsi_panel_modes_parse(panel_info, np);
	if (ret) {
		DSI_ERROR("failed to parse panel mode info\n");
		return ret;
	}

	if (!dsi_panel_is_fake(panel)) {
		ret = dsi_panel_pinctrl_info_parse(panel_info, &panel->mipi_device.dev);
		if (ret)
			DSI_ERROR("failed to get pinctrl\n");
	} else {
		DSI_INFO("bypass the pinctrl parse for fake panel\n");
	}

	if (!dsi_panel_is_fake(panel)) {
		ret = dsi_panel_power_supply_parse(&panel_info->power_seq, np,
				&panel->mipi_device.dev);
		if (ret)
			DSI_ERROR("failed to parse panel power supply\n");

		/* parse reset ctrl */
		ret = dsi_panel_reset_ctrl_parse(panel,
				"dsi-panel-reset",
				"dsi-panel-reset-state");
		if (ret)
			DSI_ERROR("failed to parse reset gpio ctrl\n");

		if (panel_info->host_info.phy_info.clk_type == DSI_PHY_CONTINUOUS_CLK) {
			panel_info->reset_ctrl.reset_after_lp11 = false;
			DSI_WARN("reset_after_lp11 is not supported in continus clk\n");
		}
		if (dsi_panel_te_support(panel))
			panel->te_check.support_te_func_switch = !of_property_read_bool(np,
					"dsi-panel-disable-te-func-switch");
		DSI_DEBUG("support_te_func_switch: %d\n", panel->te_check.support_te_func_switch);
	} else {
		DSI_INFO("bypass the panel IO parse for fake panel\n");
	}

	return 0;
}

int dsi_panel_lane_rate_update(struct dsi_panel *panel, u8 freq_id)
{
	int i;
	struct dsi_panel_info *panel_info = &panel->panel_info;

	dsi_panel_lock(panel);

	if (freq_id > panel_info->host_info.phy_info.lane_rate_baks_num ||
			freq_id > panel_info->host_info.pixel_clk_rate_baks_num) {
		DSI_ERROR("freq_id %d is over lane rate baks num\n", freq_id);
		dsi_panel_unlock(panel);
		return -EINVAL;
	}

	for (i = 0; i < panel_info->num_modes; i++) {
		if (freq_id > 0 && freq_id <= panel_info->modes[i].timing_baks_num) {
			panel_info->modes[i].cur_timing =
					&panel_info->modes[i].timing_baks[freq_id-1];
		} else {
			panel_info->modes[i].cur_timing = &panel_info->modes[i].timing;
		}
	}

	if (freq_id == 0) {
		panel_info->host_info.phy_info.cur_lane_rate =
				panel_info->host_info.phy_info.lane_rate;
	} else {
		panel_info->host_info.phy_info.cur_lane_rate =
				panel_info->host_info.phy_info.lane_rate_baks[freq_id-1];
	}

	if (freq_id == 0) {
		panel_info->host_info.cur_pixel_clk_rate =
				panel_info->host_info.pixel_clk_rate;
	} else {
		panel_info->host_info.cur_pixel_clk_rate =
				panel_info->host_info.pixel_clk_rate_baks[freq_id-1];
	}

	dsi_panel_unlock(panel);

	return 0;
}

inline bool dsi_panel_is_reset_after_lp11(struct dsi_panel *panel)
{
	return panel && panel->panel_info.reset_ctrl.reset_after_lp11;
}

int dsi_panel_reset(struct dsi_panel *panel)
{
	struct dsi_panel_power_state *gpio_state;
	struct reset_ctrl *reset_ctrl;
	int ret = 0;
	int i;

	if (!panel) {
		DSI_ERROR("invalid parameter\n");
		ret = -EINVAL;
		goto error;
	}

	reset_ctrl = &panel->panel_info.reset_ctrl;
	if (IS_ERR_OR_NULL(reset_ctrl->gpio)) {
		DSI_ERROR("reset gpio is invalid\n");
		ret = -EINVAL;
		goto error;
	}

	DSI_DEBUG("reset gpio is valid, start process %d state\n",
			reset_ctrl->state_num);

	if (reset_ctrl->state_num > 0) {
		ret = gpiod_direction_output(reset_ctrl->gpio,
				reset_ctrl->state_sequence[0].level);
		if (ret) {
			DSI_ERROR("failed to set reset gpio ret=%d\n", ret);
			goto error;
		}

		for (i = 0; i < reset_ctrl->state_num; i++) {
			gpio_state = &reset_ctrl->state_sequence[i];
			gpiod_set_value(reset_ctrl->gpio, gpio_state->level);

			if (gpio_state->delay_ms)
				mdelay(gpio_state->delay_ms);

			DSI_DEBUG("%d-th state with level:%d, delay_ms:%d\n",
					i,
					gpio_state->level,
					gpio_state->delay_ms);
		};
	}

error:
	return ret;
}

static int dsi_panel_pinctrl_work_state_set(struct dsi_panel_info *panel_info)
{
	struct dsi_panel_pinctrl_info *pinctrl_info;
	int ret = 0;

	pinctrl_info = &panel_info->pinctrl_info;
	if (IS_ERR_OR_NULL(pinctrl_info->pinctrl_ptr)) {
		DSI_INFO("get null pinctrl");
		return ret;
	}

	ret = pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->work_state);
	if (ret)
		DSI_ERROR("faile to set pinctrl to work state\n");
	else
		DSI_DEBUG("set pinctrl as work state\n");

	return ret;
}

static int dsi_panel_pinctrl_sleep_state_set(struct dsi_panel_info *panel_info)
{
	struct dsi_panel_pinctrl_info *pinctrl_info;
	int ret = 0;

	pinctrl_info = &panel_info->pinctrl_info;
	if (IS_ERR_OR_NULL(pinctrl_info->pinctrl_ptr)) {
		DSI_INFO("get null pinctrl");
		return 0;
	}

	ret = pinctrl_select_state(pinctrl_info->pinctrl_ptr,
			pinctrl_info->sleep_state);
	if (ret)
		DSI_ERROR("faile to set pinctrl to work state\n");
	else
		DSI_DEBUG("set pinctrl as sleep state\n");

	return ret;
}

static int dsi_panel_power_state_set(struct dsi_panel_power_supply *info,
	bool is_on_state)
{
	struct dsi_panel_power_state *state;
	int ret = 0;

	state = is_on_state ? &info->on_state : &info->off_state;
	switch (info->power_type) {
	case DSI_PANEL_POWER_TYPE_GPIO:
		ret = gpiod_direction_output(info->gpio_id, state->level);
		if (ret)
			DSI_ERROR("failed to set gpio %s\n", info->name);
		break;
	case DSI_PANEL_POWER_TYPE_LDO:
		if (state->level) {
			if (info->enabled) {
				info->disable_failed = false;
				break;
			}
			ret = regulator_enable(info->regulator);
			if (!ret) {
				info->enabled = true;
				info->disable_failed = false;
			}
		} else {
			if (!info->enabled) {
				info->disable_failed = false;
				break;
			}
			ret = regulator_disable(info->regulator);
			if (ret) {
				info->disable_failed = true;
			} else {
				info->enabled = false;
				info->disable_failed = false;
			}
		}
		if (ret)
			DSI_ERROR("failed to set regulator %s\n", info->name);
		break;
	default:
		DSI_ERROR("power_type is invalid, %s\n", info->name);
		ret = -EINVAL;
	}

	if (!ret) {
		mdelay(state->delay_ms);
		DSI_DEBUG("set %s as level %d, delay_ms: %d\n", info->name,
				state->level, state->delay_ms);
	}
	return ret;
}

static void dsi_panel_power_off_to_on_delay(struct dsi_panel_power_seq *power_seq)
{
	s64 elapsed_ms;
	u32 delay_ms;

	if (!power_seq->power_off_to_on_delay_ms ||
			!power_seq->last_power_off_time)
		return;

	elapsed_ms = ktime_ms_delta(ktime_get(), power_seq->last_power_off_time);
	if (elapsed_ms < 0)
		elapsed_ms = 0;

	if (elapsed_ms >= power_seq->power_off_to_on_delay_ms)
		return;

	delay_ms = power_seq->power_off_to_on_delay_ms - elapsed_ms;
	DSI_DEBUG("delay %u ms before panel power on\n", delay_ms);
	msleep(delay_ms);
}

static int dsi_panel_power_on(struct dsi_panel *panel)
{
	struct dsi_panel_power_seq *power_seq;
	struct dsi_panel_power_supply *power_supply_info;
	struct dsi_panel_info *panel_info;
	int supply_info_num, ret;
	int i = 0;
#ifdef MI_DISPLAY_MODIFY
	struct mi_dsi_panel_cfg *mi_cfg;
#endif

	if (!panel) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	panel_info = &panel->panel_info;
	if (dsi_panel_is_fake(panel)) {
		DSI_INFO("bypass the panel power_on operaction for fake panel\n");
		return 0;
	}

	ret = dsi_panel_pinctrl_work_state_set(panel_info);
	if (ret) {
		DSI_ERROR("failed to set pinctrl to work state, ret = %d\n", ret);
		return -EINVAL;
	}

	power_seq = &panel_info->power_seq;
	dsi_panel_power_off_to_on_delay(power_seq);
	if (power_seq->supply_info_num > power_seq->sub_seq_power_index_after_reset)
		supply_info_num = power_seq->sub_seq_power_index_after_reset;
	else
		supply_info_num = power_seq->supply_info_num;
	DSI_DEBUG("supply_info_num = %d\n", supply_info_num);
#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &panel->mi_panel.mi_cfg;
	if (!mi_cfg->is_tddi_flag ||
	    (mi_cfg->is_tddi_flag && (!mi_cfg->tddi_doubleclick_flag || mi_cfg->panel_dead_flag)) ||
	    mi_cfg->drm_shutdown) {
		if (mi_cfg->panel_dead_flag)
			mi_cfg->panel_dead_flag = false;

		dsi_backlight_pre_power_on(&panel->display->backlight);
#endif

		for (i = 0; i < supply_info_num; ++i) {
			power_supply_info = &power_seq->power_supply_infos[i];
			ret = dsi_panel_power_state_set(power_supply_info, true);
			if (ret) {
				DSI_ERROR("failed to set %s as power on\n", power_supply_info->name);
				goto error;
			}
		}

		if (!need_delay_power_on_backlight(&panel->display->backlight))
			dsi_backlight_power_on(&panel->display->backlight, false);
#ifdef MI_DISPLAY_MODIFY
		mi_cfg->drm_shutdown = false;
	} else if (mi_cfg->is_tddi_flag && mi_cfg->tddi_doubleclick_flag) {
		DSI_INFO("mi tddi doubleclick power on keep power on\n");
	}
#endif
	if (!dsi_panel_is_reset_after_lp11(panel)) {
		ret = dsi_panel_reset(panel);
		if (ret) {
			DSI_ERROR("failed to reset panel\n");
			goto error;
		}
		ret = dsi_panel_post_power_control_after_reset(panel, true);
		if (ret) {
			DSI_ERROR("failed to post power on panel\n");
			goto error;
		}
	}

	return 0;
error:
	while (--i >= 0) {
		power_supply_info = &power_seq->power_supply_infos[i];
		dsi_panel_power_state_set(power_supply_info, false);
	}
	(void)dsi_panel_pinctrl_sleep_state_set(panel_info);
	return ret;
}

int dsi_panel_post_power_control_after_reset(struct dsi_panel *panel, bool enable)
{
	struct dsi_panel_power_supply *power_supply_info;
	struct dsi_panel_power_seq *power_seq;
	int ret = 0;
	int i;

	power_seq = &panel->panel_info.power_seq;
	if (power_seq->supply_info_num > power_seq->sub_seq_power_index_after_reset) {
		for (i = power_seq->sub_seq_power_index_after_reset; i < power_seq->supply_info_num; ++i) {
			power_supply_info = &power_seq->power_supply_infos[i];
			ret = dsi_panel_power_state_set(power_supply_info, enable ? true : false);
			if (ret) {
				DSI_ERROR("failed to set %s as power %s\n", power_supply_info->name, enable ? "on" : "off");
				return ret;
			}
		}
	}
	return ret;
}

static int dsi_panel_power_off(struct dsi_panel *panel)
{
	struct dsi_panel_info *panel_info;
	struct dsi_panel_power_supply *power_supply_info;
	struct dsi_panel_power_seq *power_seq;
	int supply_info_num, i;
	int ret = 0;
#ifdef MI_DISPLAY_MODIFY
	struct mi_dsi_panel_cfg *mi_cfg;
#endif

	if (!panel) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	panel_info = &panel->panel_info;
	if (dsi_panel_is_fake(panel)) {
		DSI_INFO("bypass the panel power_off operaction for fake panel\n");
		return 0;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &panel->mi_panel.mi_cfg;
	if (mi_cfg->reset_post_off_delay) {
		usleep_range(mi_cfg->reset_post_off_delay * 1000,
				(mi_cfg->reset_post_off_delay * 1000 + 10));
	}
#endif

	if (panel_info->reset_ctrl.delay_ms_before_reset_off)
		mdelay(panel_info->reset_ctrl.delay_ms_before_reset_off);

#ifdef MI_DISPLAY_MODIFY
	if (!mi_cfg->is_tddi_flag ||
	    (mi_cfg->is_tddi_flag && (!mi_cfg->tddi_doubleclick_flag || mi_cfg->panel_dead_flag)) ||
	    mi_cfg->drm_shutdown) {
#endif
		ret = gpiod_direction_output(panel_info->reset_ctrl.gpio, 0);
		if (ret)
			DSI_ERROR("failed to set reset gpio as 0 ret=%d\n", ret);

		power_seq = &panel_info->power_seq;
		supply_info_num = power_seq->supply_info_num;

		for (i = supply_info_num - 1; i >= 0; --i) {
			power_supply_info = &power_seq->power_supply_infos[i];
			ret = dsi_panel_power_state_set(power_supply_info, false);
			if (ret) {
				DSI_ERROR("failed to set %s as power off\n", power_supply_info->name);
			}
		}

		ret = dsi_panel_pinctrl_sleep_state_set(panel_info);
		if (ret)
			DSI_ERROR("failed to set pinctrl to sleep state, ret = %d\n", ret);
#ifdef MI_DISPLAY_MODIFY
	} else if (mi_cfg->is_tddi_flag && mi_cfg->tddi_doubleclick_flag) {
		DSI_INFO("mi tddi doubleclick power off dont need reset_gpio and keep power on\n");
		ret = dsi_panel_post_power_control_after_reset(panel, false);
		if (ret)
			DSI_ERROR("failed to disable post power off panel\n");
	}
#endif
	panel_info->power_seq.last_power_off_time = ktime_get();

	return ret;
}

void dsi_panel_power_get(struct drm_connector *connector)
{
	struct dsi_panel_power_mgr *power_mgr;
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;
	int ret;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	power_mgr = display->dsi_panel_power_mgr;

	DSI_DEBUG("dsi panel power count is %d\n", power_mgr->count);

	mutex_lock(&power_mgr->lock);
	power_mgr->count++;
	if (power_mgr->count == 1) {
		if (!is_cont_display_enabled()) {
			display->panel->panel_need_reset = true;
			ret = dsi_panel_power_on(display->panel);
			if (ret) {
				DSI_ERROR("panel power on failed\n");
				goto exit;
			}
		}
		DSI_DEBUG("dsi panel power on\n");
	}

exit:
	mutex_unlock(&power_mgr->lock);
}

void dsi_panel_power_put(struct drm_connector *connector)
{
	struct dsi_panel_power_mgr *power_mgr;
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	power_mgr = display->dsi_panel_power_mgr;

	if (WARN_ON(power_mgr->count == 0))
		return;

	DSI_DEBUG("dsi panel power count is %d\n", power_mgr->count);

	mutex_lock(&power_mgr->lock);
	power_mgr->count--;
	if (power_mgr->count == 0) {
		dsi_panel_power_off(display->panel);
		DSI_DEBUG("dsi panel power off\n");
	}
	mutex_unlock(&power_mgr->lock);
}

void dsi_panel_power_force_off(struct drm_connector *connector)
{
	struct dsi_panel_power_mgr *power_mgr;
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;
	int ret;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	power_mgr = display->dsi_panel_power_mgr;

	mutex_lock(&power_mgr->lock);
	if (power_mgr->count == 0) {
		DSI_INFO("panel already powered off\n");
		mutex_unlock(&power_mgr->lock);
		return;
	}

	ret = dsi_panel_power_off(display->panel);
	if (ret)
		DSI_ERROR("force power off failed, ret=%d\n", ret);

	power_mgr->count = 0;
	DSI_INFO("panel force power off, count cleared\n");
	mutex_unlock(&power_mgr->lock);
}

bool is_dsi_panel_powered_on(struct dsi_panel_power_mgr *power_mgr)
{
	if (!power_mgr) {
		DSI_ERROR("invalid parameters\n");
		return false;
	}

	if (power_mgr->count > 0)
		return true;
	else
		return false;
}

static void dsi_panel_device_release(struct device *dev)
{
	DSI_INFO("release dsi panel device\n");
}

struct dsi_panel *dsi_panel_create(struct device_node *dev_node, bool is_asic,
		const char *type)
{
	struct dsi_panel *panel;
	struct device *panel_dev;
	char name[MAX_DSI_PANEL_NAME_LENGTH];
	int ret;

	if (!dev_node) {
		DSI_ERROR("invalid panel dev_node\n");
		return ERR_PTR(-EINVAL);
	}

	panel = kzalloc(sizeof(*panel), GFP_KERNEL);
	if (!panel)
		return ERR_PTR(-ENOMEM);


	panel_dev = &panel->mipi_device.dev;
	panel_dev->of_node = dev_node;
	panel_dev->release = dsi_panel_device_release;
	snprintf(name, sizeof(name), "dsi_panel_%s", type);
	ret = dev_set_name(panel_dev, name);
	if (ret)
		DSI_ERROR("failed to set panel device name\n");

	ret = device_register(panel_dev);
	if (ret)
		DSI_ERROR("failed to regist panel device\n");

	ret = dsi_panel_info_parse(panel);
	if (ret)
		DSI_ERROR("failed to parse panel info, ret=%d\n", ret);

	mutex_init(&panel->panel_lock);
	panel->panel_info.current_mode = NULL;
	panel->panel_info.old_mode = NULL;
	panel->panel_info.te_scanline = -1;
	drm_panel_init(&panel->drm_panel, &panel->mipi_device.dev,
			NULL, DRM_MODE_CONNECTOR_DSI);
	drm_panel_add(&panel->drm_panel);

#ifdef MI_DISPLAY_MODIFY
	panel->mi_panel.type = type;
	mi_dsi_panel_init(panel);
#endif

	atomic_set(&panel->panel_dead, 0);
	panel->panel_need_reset = false;
	if (is_cont_display_enabled()) {
		panel->initialized = true;
		if (panel->panel_info.num_modes <= PREFERRED_MODE_INDEX) {
			DSI_WARN("invalid preferred mode index %d, num_modes %d\n",
					PREFERRED_MODE_INDEX,
					panel->panel_info.num_modes);
		} else {
			dsi_panel_mode_update(panel,
					&panel->panel_info.modes[PREFERRED_MODE_INDEX]);
			panel->panel_info.old_mode = panel->panel_info.current_mode;
		}
	} else {
		panel->initialized = false;
		dsi_panel_mode_update(panel, &panel->panel_info.modes[PREFERRED_MODE_INDEX]);
		panel->panel_info.old_mode = panel->panel_info.current_mode;
	}

	return panel;
}


void dsi_panel_destroy(struct dsi_panel *panel)
{
	if (!panel)
		return;

#ifdef MI_DISPLAY_MODIFY
	mi_dsi_panel_deinit(panel);
#endif

	dsi_panel_modes_destroy(panel);

	dsi_panel_resource_release(panel);
	kfree(panel->panel_info.power_seq.power_supply_infos);
	if (!IS_ERR_OR_NULL(panel->panel_info.pinctrl_info.pinctrl_ptr))
		pinctrl_put(panel->panel_info.pinctrl_info.pinctrl_ptr);

	kfree(panel->panel_info.host_info.dsc_parms.customized_pps_table);

	drm_panel_remove(&panel->drm_panel);

	device_unregister(&panel->mipi_device.dev);
	kfree(panel);
}

int dsi_panel_alloc_cmd_packets(struct dsi_cmd_set *cmd,
		u32 packet_count)
{
	u32 size;

	size = packet_count * sizeof(*cmd->cmds);
	cmd->cmds = kzalloc(size, GFP_KERNEL);
	if (!cmd->cmds)
		return -ENOMEM;

	cmd->num_cmds = packet_count;
	return 0;
}
