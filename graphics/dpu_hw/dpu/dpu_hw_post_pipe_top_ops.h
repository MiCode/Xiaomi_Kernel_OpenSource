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

#ifndef _DPU_HW_POST_PIPE_TOP_OPS_H_
#define _DPU_HW_POST_PIPE_TOP_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_hw_format.h"
#include "dpu_hw_color.h"

/**
 * tmg_type select of post_pipe_top
 * @TMG0_DSI: select tmg0
 * @TMG1_DSI: select tmg1
 * @TMG2_DP0: select tmg2
 * @TMG_NONE: select none must be 3
 */
enum tmg_type {
	TMG0_DSI = 0,
	TMG1_DSI,
	TMG2_DP0,
	TMG_NONE = 3,
};

enum postpipe_debug {
	CROP_EN = BIT(0),
	INSPECT_EN = BIT(1),
	CRC_EN = BIT(2),
	SPLIT_EN = BIT(3),
	POSTPIPE_DEBUG_MAX,
};

/**
 * post_pipe_debug_ctrl - crop/inspec/crc/split config in post pipe top
 * @inspect_en: inspect enable
 * @crc_en: crc enable
 * @split_en: split enable
 */
struct post_pipe_debug_ctrl {
	bool inspect_en;
	bool crc_en;
	bool split_en;
	bool crossbar_en;

	uint32_t outctrl_hsize;
	uint32_t outctrl_vsize;

	uint32_t tpg_tmg_test;
};

/**
 * post_pipe_top_type
 * @POST_PIPE_FULL_TOP: post pipe full top
 * @POST_PIPE_LITE_TOP: post pipe lite top
 */
enum post_pipe_top_type {
	POST_PIPE_FULL_TOP = 0,
	POST_PIPE_LITE_TOP,
};

/**
 * post_pipe_dsc_cfg - dsc config in post pipe top
 * @dsc_port0_en: dsc_port0 enable status
 * @dsc_port1_en: dsc_port1 enable status
 * @dsc_clr_per_frm_en: dsc_clr_per_frm_en enable status
 */
struct post_pipe_dsc_cfg {
	bool valid;
	bool dsc_port0_en;
	bool dsc_port1_en;
	bool dsc_clr_per_frm_en;
};

struct post_pipe_dd_wdma_cfg {
	bool dd_crop_en;
	uint16_t dd_crop_left;
	uint16_t dd_crop_right;
	uint16_t dd_crop_top;
	uint16_t dd_crop_bottom;
	uint8_t dd_wb_format;
	bool use_cmdlist;
};

enum dd_crossbar_output {
	DD_CROSSBAR_NONE = 0,
	DD_CROSSBAR_DSC,
	DD_CROSSBAR_DEBURNIN,
};

struct out_ctrl_dd_crossbar_cfg {
	enum dd_crossbar_output dd_crossbar;
	bool sbs_mode;
};

/* MUST be consistent with definition in dpu_hw_parser.h */
enum mixer_id {
	MIXERID_NONE = -1,
	MIXERID_0,
	MIXERID_1,
	MIXERID_2,
	MIXERID_3,
	MIXERID_4,
	MIXERID_5,
};

enum dsc_port_type {
	DSC_PORT_NONE = -1,
	DSC0_PORT0,
	DSC0_PORT1,
	DSC1_PORT0,
};

enum dsc_pq_type {
	PQ_NONE = -1,
	PQ_0,
	PQ_1,
	PQ_2,
	PQ_3,
	PQ_4,
	PQ_5,
};

enum obuf_type {
	OBUF_NONE = -1,
	OBUF_0,
	OBUF_1,
	OBUF_2,
	OBUF_3,
	OBUF_4,
	OBUF_5,
};

enum mixer_pipe_type {
	PIPE_NONE = -1,
	MIXER0_DSC0P0_PQ0 = 0,
	MIXER0_DSC0P1_PQ1 = 1,
	MIXER1_DSC0P0_PQ0 = 2,
	MIXER1_DSC0P1_PQ1 = 3,
	MIXER1_DSC1_PQ2 = 4,
	MIXER2_DSC1_PQ2 = 5,
	MIXER3_PQ3 = 6,
	MIXER4_PQ4 = 7,
	MIXER5_PQ5 = 8,
};

struct dsc_crossbar_cfg {
	char cross_name[128];
	enum mixer_id mixer_id;
	enum dsc_port_type dsc_port_type;
	enum dsc_pq_type dsc_pq_type;
};

/**
 * post_pipe_cfg - post pipe top all config info
 * @crop_en: crop enable
 * @crop_x: crop x
 * @crop_y: crop y
 * @crop_w: crop w
 * @crop_h: crop h
 * @port0_sel: obuf sel bit of per pq out
 * @port1_sel: post pipe port1 select status
 * @pack_format: pack data format
 * @dsc_cfg: all dsc config info in post pipe top
 * @dsc_crossbar_cfg: dsc crossbar cfg info
 * @mixer_id: mixer id
 * @sbs_mode: sbs mode
 * @dd_crossbar: dd crossbar output select
 * @use_cmdlist: use cmdlist
 */
struct post_pipe_cfg {
	struct post_pipe_debug_ctrl debug_ctrl;
	bool crop_en;
	uint16_t crop_x;
	uint16_t crop_y;
	uint16_t crop_w;
	uint16_t crop_h;
	enum tmg_type port0_sel;
	enum tmg_type port1_sel;
	enum pack_data_format pack_format;
	struct post_pipe_dsc_cfg dsc_cfg;
	struct dsc_crossbar_cfg dsc_crossbar_cfg;
	uint32_t mixer_id;
	bool sbs_mode;
	enum dd_crossbar_output dd_crossbar;
	bool use_cmdlist;
};

#define ACRP_SPR_POS 1
#define ACRP_WORK_MODE_BYPASS 1
#define ACRP_SETVAL_BYPASS 0
#define ACRP_PIXEL_FORMAT_REAL_RGB 0

/**
 * dpu_post_pipe_port_config - init the post_pipe_top registers
 * @hw: the post_pipe_top hardware pointer
 * @cfg: the post_pipe_top config info
 */
void dpu_post_pipe_port_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

/**
 * dpu_post_pipe_rc_enable - enable the RC module
 * @enable true: enable, false: disable
 * @hw: the post_pipe_top hardware pointer
 */
void dpu_post_pipe_rc_enable(struct dpu_hw_blk *hw,
		uint16_t width, uint16_t height, bool enable);
/**
 * dpu_post_pipe_rc_stream_config - config the RC stream registers
 * @hw: the post_pipe_top hardware pointer
 * @cfg: RC stream
 */
void dpu_post_pipe_rc_stream_config(struct dpu_hw_blk *hw, void *cfg);
/**
 * dpu_post_pipe_rc_config - config the RC registers
 * @hw: the post_pipe_top hardware pointer
 * @cfg: RC config info
 */
void dpu_post_pipe_rc_config(struct dpu_hw_blk *hw, void *cfg);

void dpu_post_pipe_mul_matrix_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_post_pipe_mul_matrix_set(struct dpu_hw_blk *hw, void *hw_cfg);
void dpu_post_pipe_dither_set(struct dpu_hw_blk *hw, void *hw_cfg);
void dpu_post_pipe_dither_enable(struct dpu_hw_blk *hw, bool enable);
/**
 * dpu_post_pipe_top_status_dump - dump post_pipe_top status for debug
 * @hw: the post_pipe_top hardware pointer
 */
void dpu_post_pipe_top_status_dump(struct dpu_hw_blk *hw);

/**
 * dpu_post_pipe_top_status_clear - clear the post_pipe_top irq raw
 * @hw: the post_pipe_top hardware pointer
 */
void dpu_post_pipe_top_status_clear(struct dpu_hw_blk *hw);

/**
 * dpu_post_pipe_crc_dump - dump postpipe crc register
 * @hw: the post_pipe_top hardware pointer
 * @dsc_crc_selected: if true to choose dsc crc, false to choose postpipe crc
 *
 * @return: crc value on success, -1 on failure
 */
uint32_t dpu_post_pipe_crc_dump(struct dpu_hw_blk *hw, bool dsc_crc_selected);

/**
 * set_scaler_output_size - set postpq top scaler output size
 * @hw: the postpq_top hardware pointer
 * @hw_cfg: pointer to postpq_hw_cfg
 */
void dpu_post_pipe_scaler_out_size_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg);

/**
 * set_r2y - set r2y cfg
 * @hw: the postpq_top hardware pointer
 * @hw_cfg: pointer to postpq_hw_cfg
 */
void dpu_post_pipe_r2y_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg);
void dpu_post_pipe_r2y_enable(struct dpu_hw_blk *hw, bool enable);

/**
 * set_y2r - set y2r cfg
 * @hw: the postpq_top hardware pointer
 * @hw_cfg: pointer to postpq_hw_cfg
 */
void dpu_post_pipe_y2r_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg);
void dpu_post_pipe_y2r_enable(struct dpu_hw_blk *hw, bool enable);

void dpu_post_pipe_dd_wdma_config(struct dpu_hw_blk *hw, struct post_pipe_dd_wdma_cfg *dd_wdma_cfg);

void dpu_outctrl_dd_crossbar_config(struct dpu_hw_blk *hw,
		struct out_ctrl_dd_crossbar_cfg *cfg, bool use_cmdlist);

void dpu_outctrl_dd_crossbar_disable(struct dpu_hw_blk *hw,
		enum dd_crossbar_output dd_crossbar, bool use_cmdlist);

void dpu_post_pipe_dbg_irq_get(struct dpu_hw_blk *hw, uint32_t *data);
void dpu_post_pipe_second_level_irq_set(struct dpu_hw_blk *hw, bool enable);

#ifdef XRING_DPU_HAS_SOURCE_SPLIT
void dpu_post_sourcesplit_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_post_s2o_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);
void dpu_post_o2s_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);
#endif

#endif
