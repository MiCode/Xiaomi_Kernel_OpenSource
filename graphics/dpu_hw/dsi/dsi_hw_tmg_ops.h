/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DSI_HW_TMG_OPS_H_
#define _DSI_HW_TMG_OPS_H_

#include "dpu_osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_dsi.h"
#include "dpu_hw_obuf.h"
#include "dsi_hw_tmg.h"

#define TMG_VIDEO_MODE    0x1
#define TMG_COMMAND_MODE  0x0
#define TMG_BASE_TIMING_NUM 4
#define TMG_DIMMING_SEQ_MAX_NUM 16

enum vrr_mode {
	CMD_MODE_AUTO_VRR,
	CMD_MODE_MANUAL_VRR,
	CMD_MODE_ACK_ATONCE_VRR,

	TMG_VRR_SKIP_FRAME_MODE,
	TMG_VRR_EM_PULSE_MODE,
	TMG_VRR_SKIP_AND_EM_MODE,
	TMG_VRR_LONG_V_MODE,
	TMG_VRR_LONG_H_MODE,
	TMG_VRR_MODE_MAX,
};

struct base_timing {
	struct dsi_sync_timing base0;
	struct dsi_sync_timing base1;
	struct dsi_sync_timing base2;
	struct dsi_sync_timing base3;
};

struct frame_params {
	uint8_t skip_num;
	uint8_t em_num;
};

struct vrr_cmd_parms {
	/* VRR next frame */
	uint32_t cmd_skip_te_next;
	/* 0 - mode 0, 1 - mode 1 not used*/
	uint8_t  cmd_man_mode;
	uint8_t  cmd_auto_en;
	/* 0- cmd mode vrr manual mode, 1- auto mode  */

	// TE Mode enumeration
	enum dsi_te_mode te_mode;

	// Whether DDIC EM feature is enabled
	bool ddic_em_en;

	// Number of EM in base frame
	uint32_t cmd_act_skip_em_num;

	// Number of EM in skip frame
	uint32_t cmd_blk_skip_em_num;

	uint32_t base_vfp;

	/* mi_sync */
	bool mi_sync_en;
	uint32_t ms_cwu_tout_thre;

	/* dimming */
	bool dimming_en;
	uint8_t dimming_seq_num;
	uint8_t dimming_repeat_times[TMG_DIMMING_SEQ_MAX_NUM];
	uint16_t dimming_tout_thre[TMG_DIMMING_SEQ_MAX_NUM];
};

struct vrr_vid_parms {
	uint32_t video_em_unit_num;
	uint8_t  video_sync_opt;
	uint32_t video_em_next_num;
	uint32_t video_skip_frame_num;
	uint32_t video_frame_em_num;
	uint32_t video_det_te_en;
	uint8_t hibernate_en;
};

struct vg_parms {
	/* 0:R, 1:G, 2:B, 3:User */
	uint8_t pat_sel;
	/* user pattern */
	uint32_t user_pattern;
	/* from tmg self or tpg */
	uint8_t src;
};

struct ipi_hsync_mask_parms {
	uint32_t mask_start;
	uint32_t mask_num;
};

/* dsi_tmg_cfg - dsi timing generator config data structure */
struct dsi_tmg_cfg {
	/* 1: DIRECT_WRITE(true), 0: CMDLIST_WRITE(false) */
	uint8_t cmdlist_flag;
	/* tmg init or frame update */
	uint8_t is_frame_update;
	/* dvfs enable: 1 enable, 0 disable */
	uint8_t dvfs_en;
	/* doze enter flag: 1 enable, 0 disable */
	uint8_t doze_enter;
	/* frame_power enable: 1 enable, 0 disable */
	uint8_t frame_power_en;
	/* frame power ctrl's max refresh rate */
	uint8_t frame_power_max_refresh_rate;
	/* need hw ulps : 1 need, 0 not need */
	uint8_t need_hw_ulps;
	/* hw ulps's max refresh rate */
	uint8_t hw_ulps_max_refresh_rate;
	/* vrr: only for skip_frame mode */
	uint8_t at_once;
	/* ulps enter or exit */
	uint8_t ulps_enter;
	uint8_t ulps_exit;
	/* tmg vrr function enable */
	uint8_t vrr_en;
	/* video or command mode */
	enum dsi_ctrl_mode tmg_mode;
	/* for dual port mipi dsi: 0 - disable, 1 - enable */
	uint8_t split_en;
	/* dsi vg test: 0 - disable, 1 - enable */
	uint8_t vg_en;
	/* side by side: 0 - disable, 1 - enable */
	uint8_t sbs_en;
	/* dsi vg pattern: 0 - Color-bar, 1 - R, 2 - G, 3 - B */
	uint8_t vg_dpmode;
	/* partial update mode: 0 - disable, 1 - enable */
	uint8_t partial_en;
	/* only command mode blurred screen: 0-Disable, 1-Enable */
	uint32_t cmd_wait_data_en;
	uint32_t cmd_wait_data_tout_ns;
	uint32_t ddic_vact_det_thre;

	/* dsi ipi clock : 1/4 pixel clock */
	uint32_t ipi_clk;
	/* frame rate for next frame */
	uint8_t fps_update;
	/* base frame rate */
	uint8_t fps_base;
	/* select one base frame from 4 base fames: 0/1/2/3 */
	uint8_t current_base;
	/* TE select: 0 - from GIPO TE, 1 - from MIPI DSI */
	uint8_t te_sel;

	/* CWU */
	enum dsi_cfg_window_mode cfg_window_mode;
	uint32_t cwu_unit;
	uint32_t base_cwu_num;

	/* base frame timing */
	struct base_timing base;
	/* pixel format: RGB88, RGB666, RGB101010, DSC */
	enum dsi_pixel_format format;
	/* vrr mode */
	enum vrr_mode vrr_mode;
	/* command mode vrr parameters */
	struct vrr_cmd_parms vrr_cmd;
	/* video mode vrr parameters */
	struct vrr_vid_parms vrr_vid;
	/* tmg self test enable: 0 - disable, 1 - enable */
	struct vg_parms vg;
	/* partial update mode enable: only for command mode */
	struct partial_parms partial;
	/* ipi hsync mask parameters */
	struct ipi_hsync_mask_parms ipi_hs_mask;
};

static inline const char *dsi_vrr_type_name_get(int dsi_vrr_type)
{
	switch (dsi_vrr_type) {
	case CMD_MODE_AUTO_VRR:
		return "AUTO_VRR";
	case CMD_MODE_MANUAL_VRR:
		return "MANUAL_VRR";
	case CMD_MODE_ACK_ATONCE_VRR:
		return "ACK_ATONCE_VRR";
	case TMG_VRR_SKIP_FRAME_MODE:
		return "SKIP_FRAME";
	case TMG_VRR_EM_PULSE_MODE:
		return "EM_PULSE";
	case TMG_VRR_SKIP_AND_EM_MODE:
		return "SKIP_AND_EM";
	case TMG_VRR_LONG_V_MODE:
		return "LONG_V";
	case TMG_VRR_LONG_H_MODE:
		return "LONG_H";
	default:
		return "UNKNOWN";
	}
}

struct dsi_tmg_crc {
	uint32_t val1;
	uint32_t val2;
};

void dsi_hw_tmg_reset(struct dpu_hw_blk *hw);
void dsi_hw_tmg_obuf_perf_stat_config(struct dpu_hw_blk *hw, struct obuf_parms *cfg);
void dsi_hw_tmg_obufen_config(struct dpu_hw_blk *hw, struct obuf_parms *cfg);
void dsi_hw_tmg_init(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);
void dsi_hw_tmg_enable(struct dpu_hw_blk *hw);
void dsi_hw_tmg_disable(struct dpu_hw_blk *hw);
void dsi_hw_tmg_doze_enable(struct dpu_hw_blk *hw);
int dsi_hw_tmg_ulps_entry(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);
int dsi_hw_tmg_ulps_exit(struct dpu_hw_blk *hw, uint8_t flag);

void dsi_hw_tmg_partial_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);
uint64_t dsi_hw_tmg_timestamp_get(struct dpu_hw_blk *hw);
int dsi_hw_tmg_is_auto_selftest(struct dpu_hw_blk *hw);
void dsi_hw_tmg_frame_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);
/**
 * dsi_hw_tmg_obuf_level_config - config dsi obuffer level
 *
 * @hw: hardware resource of dsi
 * @obuffer: obuffer paramters to config
 */
void dsi_hw_tmg_obuf_level_config(struct dpu_hw_blk *hw, struct obuf_parms *obuf);

/**
 * dsi_hw_tmg_dyn_freq_update - update tmg timing for dynamic frequency
 * @hw: hardware resource of dsi
 * @cfg: dsi tmg config
 */
void dsi_hw_tmg_dyn_freq_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

bool dsi_hw_tmg_debug_v_status_error(struct dpu_hw_blk *hw);

/**
 * dsi_hw_tmg_status_dump - dump tmg debug information
 * @hw: hardware resource of tmg
 */
uint32_t dsi_hw_tmg_status_dump(struct dpu_hw_blk *hw);

/**
 * dsi_hw_obuf_status_dump - dump obuf debug information
 * @hw: hardware resource of tmg
 */
void dsi_hw_obuf_status_dump(struct dpu_hw_blk *hw);

/**
 * dsi_hw_tmg_deep_lp11_en - enable deep lp11
 * @hw: hardware resource of tmg
 * @enable: enable or disable deep lp11 function
 */
void dsi_hw_tmg_deep_lp11_en(struct dpu_hw_blk *hw, bool enable);

/**
 * dsi_hw_tmg_suspend_set - set suspend function
 * @hw: hardware resource of tmg
 * @enable: enable or disable suspend function
 */
void dsi_hw_tmg_suspend_set(struct dpu_hw_blk *hw, uint8_t enable);

/**
 * dsi_hw_tmg_at_once_update - update tmg at once config,
 * the at_once should triggerd after config ready.
 *
 * @hw: hardware resource of tmg
 * @cfg: dsi tmg config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_tmg_at_once_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

/**
 * dsi_hw_tmg_ipi_hsync_set - set ipi hsync function
 * @hw: hardware resource of tmg
 * @cfg: dsi tmg config
 */
void dsi_hw_tmg_ipi_hsync_set(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

/**
 * dsi_hw_tmg_ipi_hsync_get - set ipi hsync function
 * @hw: hardware resource of tmg
 */
uint32_t dsi_hw_tmg_ipi_hsync_get(struct dpu_hw_blk *hw);

/**
 * dsi_hw_tmg_crc_enable - enable tmg crc function
 * @hw: hardware resource of tmg
 */
void dsi_hw_tmg_crc_enable(struct dpu_hw_blk *hw);

/**
 * dsi_hw_tmg_crc_get - get tmg crc value
 * @hw: hardware resource of tmg
 * @out: tmg0 crc output
 */
void dsi_hw_tmg_crc_get(struct dpu_hw_blk *hw, struct dsi_tmg_crc *out);

/**
 * dsi_hw_tmg_te_det_sel_force_update - force update TE detect selection
 * @hw: hardware resource of tmg
 * @te_sel: TE source selection (TMG_TE_NO_DETECT to disable TE detection)
 *
 * CPU direct write with force pulse, takes effect immediately.
 * Used in ESD recovery to stop TMG from waiting for external TE.
 */
void dsi_hw_tmg_te_det_sel_force_update(struct dpu_hw_blk *hw, enum dsi_tmg_te_source te_sel);

#endif /* _DSI_HW_TMG_OPS_H_ */
