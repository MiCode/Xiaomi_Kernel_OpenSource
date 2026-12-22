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

#include "dpu_hw_common.h"

#ifndef _DPU_HW_DSI_H_
#define _DPU_HW_DSI_H_

/**
 * Custom MIPI DSI message flags.
 * BIT(0) and BIT(1) are already defined in drm_mipi_dsi.h
 */
#define MIPI_DSI_MSG_REQ_ACK	BIT(0)
#define MIPI_DSI_MSG_USE_LPM	BIT(1)
#define MIPI_DSI_MSG_HOLD_COMMAND BIT(4)
#define MIPI_DSI_MSG_UNHOLD_COMMAND BIT(5)
#define MIPI_DSI_MSG_BATCH_COMMAND BIT(6)
#define MIPI_DSI_MSG_UNICAST_COMMAND BIT(7)

#define MIPI_DSI_VIDEO_MODE   (1)
#define MIPI_DSI_COMMAND_MODE (0)

#define CMD_WAITE_DATA_ENABLE     (1)
#define CMD_WAITE_DATA_DISABLE    (0)

#define MIPI_INIT_STEP_0      (0)
#define MIPI_INIT_STEP_1      (1)
#define MIPI_INIT_STEP_2      (2)
#define MIPI_INIT_STEP_3      (3)
#define MIPI_INIT_STEP_4      (4)
#define MIPI_INIT_STEP_5      (5)

#define DSI_HDR_MEM_MAX           (64)
#define DSI_PLD_MEM_MAX           (1280)

#define DSI_PORT_NUM          (2)

enum dsi_tmg_te_source {
	TMG_TE_FROM_GPIO = 0,
	TMG_TE_FROM_DSI,
	TMG_TE_FROM_SW,
	TMG_TE_NO_DETECT,
	TMG_TE_SOURCE_MAX,
};

enum dsi_ctrl_cri_mode {
	CRI_MODE_PKT_STACK = 0,
	CRI_MODE_PLD_MERGE,
};

enum ipi_mode_ctrl {
	IPI_IDLE_MODE = 0x0,
	IPI_AUTO_CAL_MODE,
	/* for CRI/PRI/UCS */
	IPI_COMMAND_MODE,
	IPI_VIDEO_MODE,
	/* command mode */
	IPI_DATA_STREAM_MODE,
	IPI_MODE_CTRL_MAX,
};

enum dsi_ctrl_fsm_type {
	DSI_FSM_CORE_MODE = 0,
	DSI_FSM_VID_REGION,
	DSI_FSM_CMD_REGION,
	DSI_FSM_CMD_REQ,
	DSI_FSM_PHY_AUTO_CALC,
	DSI_FSM_LPTX,
	DSI_FSM_LPTX_SEQ,
	DSI_FSM_LPDT_CAL,
	DSI_FSM_RX_CAL,
	DSI_FSM_MAX,
};

enum dsi_ctrl_fifo_type {
	DSI_FIFO_CMD_RD_PLD = 0,
	DSI_FIFO_CMD_WR_HDR,
	DSI_FIFO_CMD_WR_PLD,
	DSI_FIFO_U_IPI_PIXEL,
	DSI_FIFO_U_IPI_EVENT,
	DSI_FIFO_PHY_TXHS,
	DSI_FIFO_U_SYS_IPI_CMD,
	DSI_FIFO_U_SYS_HS_HDR,
	DSI_FIFO_U_SYS_LP_HDR,
	DSI_FIFO_U_SYS_LPDT_BYTE,
	DSI_FIFO_U_SYS_PRI_REQ,
	DSI_FIFO_MAX,
};

enum dsi_te_mode {
	DSI_TE_MODE_0 = 0,
	DSI_TE_MODE_1,
	DSI_TE_MODE_2,
	DSI_TE_MODE_3,
	DSI_TE_MODE_4,
	DSI_TE_MODE_MAX,
};

enum dsi_cfg_window_mode {
	DSI_CFG_WINDOW_NORMAL = 0,
	DSI_CFG_WINDOW_CWU,
	DSI_CFG_WINDOW_MAX,
};

enum dsi_debug {
	DSI_SET_PHY_AMPLITUDE,
	DSI_SET_PHY_EQ,
	DSI_GET_PHY_EQ_PARMS,
	DSI_DEBUG_MAX,
};

enum dsi_phy_amplitude {
	PHY_AMPLITUDE_100MV,
	PHY_AMPLITUDE_175MV,
	PHY_AMPLITUDE_225MV,
	PHY_AMPLITUDE_200MV,
	PHY_AMPLITUDE_237MV,
	PHY_AMPLITUDE_213MV,
	PHY_AMPLITUDE_188MV,
	PHY_AMPLITUDE_MAX,
};

enum dsi_phy_boost {
	PHY_BOOST_000,
	PHY_BOOST_001,
	PHY_BOOST_010,
	PHY_BOOST_011,
	PHY_BOOST_100,  // default
	PHY_BOOST_101,
	PHY_BOOST_110,
	PHY_BOOST_111,
	PHY_BOOST_MAX,
};

enum dsi_phy_ppi_width {
	PHY_PPI_WIDTH_8BIT,
	PHY_PPI_WIDTH_16BIT,
	PHY_PPI_WIDTH_32BIT,
	PHY_PPI_WIDTH_MAX,
};

enum dsi_phy_lane {
	DSI_PHY_1LANE = 0,
	DSI_PHY_2LANE = 1,
	DSI_PHY_3LANE = 2,
	DSI_PHY_4LANE = 3,
	DSI_PHY_LANE_MAX,
};

/**
 * enum dsi_phy_type - DSI phy types
 * @DSI_PHY_TYPE_DPHY: type for dsi DPHY
 * @DSI_PHY_TYPE_CPHY: type for dsi CPHY
 */
enum dsi_phy_type {
	DSI_PHY_TYPE_DPHY,
	DSI_PHY_TYPE_CPHY
};

enum dsi_phy_clk_type {
	DSI_PHY_CONTINUOUS_CLK,
	DSI_PHY_NON_CONTINUOUS_CLK,
};

enum dsi_manual_mode {
	DSI_IPI_AUTO_MODE,
	DSI_IPI_MANUAL_MODE,
	DSI_IPI_MODE_MAX,
};

enum dsi_pixel_format {
	DSI_FMT_RGB565,
	DSI_FMT_RGB666,
	DSI_FMT_RGB888,
	DSI_FMT_RGB101010,
	DSI_FMT_RGB121212,
	DSI_FMT_YUV422,
	DSI_FMT_YUV420,
	DSI_FMT_YUV422_LOOSELY,
	DSI_FMT_RGB_LOOSELY,
	DSI_FMT_SPR888,
	DSI_FMT_SPR101010,
	DSI_FMT_DSC,
	DSI_FMT_MAX,
};

enum dsi_pixel_depth {
	DSI_DEPTH_565,
	DSI_DEPTH_666,
	/* DSC use this */
	DSI_DEPTH_888,
	DSI_DEPTH_101010,
	DSI_DEPTH_121212,
	DSI_DEPTH_MAX,
};

enum dsi_hibernate_type {
	DSI_HIBERNATE_TYPE_LP11,
	DSI_HIBERNATE_TYPE_ULPS,
	DSI_HIBERNATE_TYPE_MAX,
};

/* dsi host engine work mode */
enum dsi_ctrl_mode {
	DSI_VIDEO_MODE = 0,
	DSI_CMD_MODE
};

/* dsi host video mode type */
enum video_mode_type {
	NON_BURST_WITH_SYNC_PULSES = 0x0,
	NON_BURST_WITH_SYNC_EVENTS,
	BURST_MODE,
	VID_MODE_TYPE_MAX,
};

/* dsi select phy */
enum phy_select {
	SNPS_CDPHY_ASIC = 0x0,
};

enum vg_te_mode {
	VG_TE_TRIGGER = 0x0,
	VG_TE_IN_BIND,
	VG_TE_DDIC,
};

/**
 * struct partial_parms - paritial update parmeters
 * @xs: x start, h_active start
 * @ys: y start, v_active start
 */
struct partial_parms {
	uint32_t width;
	uint32_t height;
	uint32_t xs;
	uint32_t ys;
};

struct dsi_msg {
	uint8_t channel;
	uint8_t type;
	uint16_t flags;

	size_t tx_len;
	const void *tx_buf;

	size_t rx_len;
	void *rx_buf;
	int64_t cmdlist_node_id;
};

struct dsi_cmds {
	uint32_t count;
	uint8_t transfer_type;
	struct dsi_msg *msg;
};

/* sctrl, phy: for phy pll calculate */
struct freq_range_params {
	uint32_t freq;
	uint32_t vco_cntrl;
	uint32_t cpibas_cntrl;
	/* phy pll calculate temporary parameter */
	uint8_t  p;
	uint8_t gmp_cntrl;
};

/* dsi controller PHY regiter */
struct dsi_ctrl_phy {
	enum dsi_phy_ppi_width ppi_width;
	/* lane number */
	enum dsi_phy_lane lanes_num;
	/* CPHY or DPHY */
	enum dsi_phy_type phy_type;
	/*for phy_lp divid */
	uint32_t sys_clk;
	/* for lp transfer speed MHz */
	uint32_t phy_lp_speed;
	/* lane_rate: for hs transfer speed: bps */
	uint32_t phy_hs_speed;
	/* continuous or non-continuous clock */
	enum dsi_phy_clk_type clk_type;
};

/* dsi_phy_cfg - dsi phy config data structure */
struct dsi_phy_cfg {
	enum phy_select phy_sel;
	/* initial step */
	uint8_t initial_step;
	/* CPHY or DPHY */
	enum dsi_phy_type phy_type;
	/* ppi interface width: 8, 16, 32 */
	enum dsi_phy_ppi_width ppi_width;
	/* lane number */
	enum dsi_phy_lane lanes_num;
	/*for phy_lp divid */
	uint32_t sys_clk;
	/* for lp transfer speed MHz */
	uint32_t phy_lp_speed;
	/* lane_rate: for hs transfer speed: bps */
	uint32_t phy_hs_speed;
	/* continuous or non-continuous clock */
	enum dsi_phy_clk_type clk_type;
	/* phy amplitude */
	enum dsi_phy_amplitude phy_amplitude;
	/* phy oa setr, should read back at runing */
	uint8_t phy_oa_setr;
	/* phy eq parmater : eqa */
	uint8_t phy_eqa;
	/* phy eq parmater : eqb */
	uint8_t phy_eqb;
	/* phy eq parmater : boost */
	uint8_t phy_boost;
};

struct dsi_ipi_format {
	enum dsi_pixel_format color_fmt;
	enum dsi_pixel_depth color_depth;
};

struct dsi_sync_timing {
	uint32_t hsa;
	uint32_t hbp;
	uint32_t hfp;
	uint32_t hact;
	uint32_t vsa;
	uint32_t vbp;
	uint32_t vfp;
	uint32_t ext_vfp;
	uint32_t hsync_mask;
	uint32_t vact;
	uint32_t vtotal;
	uint32_t htotal;
};

struct dsi_tear_parms {
	uint8_t tear_scanline;
	uint8_t tear_on;
	uint8_t te_type;
	uint8_t auto_tear_bta_en;
};

struct ohsync_parms {
	uint8_t ohsync_en;
	uint8_t delay_line;
	uint8_t polar;
	uint16_t delay_pix_num;
	uint16_t ohsync_len;
};

/* dsi low power features control */
struct dsi_lp_ctrl {
	/* 1: bypass auto gate, 0: enable auto gate */
	uint8_t auto_gate_bypass;
	/* control phy pclk enable and disable */
	uint8_t phy_pclk_ctrl;
	/* DSI_WRAP_SCTRL_DSI_DOZE_CTRL register value */
	uint8_t doze_ctrl;
};

/* dsi_ctrl_cfg - dsi controller config data structure */
struct dsi_ctrl_cfg {
	/* dsi id */
	uint8_t blk_id;
	/* ipi clk choice: 0 - dpu pll, 1 - phy pll */
	uint8_t ipi_clk_from_phy;
	/* 1: DIRECT_WRITE(true), 0: CMDLIST_WRITE(false) */
	uint8_t cmdlist_flag;
	/* cmdlist node id for hw ulps */
	int64_t cmdlist_node_id;
	/* for bta function: 0 - disable, 1 - enable */
	uint8_t bta_en;
	/* for eotp pkt send: 0 - disable, 1 - enable */
	uint8_t eotp_en;
	/* virtual channel: tx_vcid */
	uint8_t virtual_channel;
	/* video mode or command mode */
	enum dsi_ctrl_mode ctrl_mode;
	/* dsi controller timing calculate mode */
	uint8_t manual_mode_en;
	/* dsi phy clock calculate */
	uint8_t auto_calc_en;
	/* dsi vg test: 0 - disable, 1 - enable */
	uint8_t vg_en;
	/* dsi vg pattern: 0 - Color-bar, 1 - R, 2 - G, 3 - B */
	uint8_t vg_dpmode;
	/* dsi vg te mode sel: 0 - trigger, 1 - te in bind, 2 - ddic te */
	uint8_t vg_te_mode;
	/* ipi clock */
	uint32_t ipi_clk;
	/* ipi clock div */
	uint32_t ipi_clk_div;
	/* side by side: 0 - disable, 1 - enable */
	uint8_t sbs_en;
	/* hs link enable */
	uint8_t hs_link_en;
	/* phy parameters */
	struct dsi_phy_cfg phy_parms;
	/* video mode type: burst or non-burst */
	enum video_mode_type video_mode_type;
	/* pixel format: rgb888, dsc, and so on */
	enum dsi_pixel_format pixel_fomat;
	/* hsync and vsync timing informations */
	struct dsi_sync_timing timing;
	/* tear information */
	struct dsi_tear_parms tear;
	/* ohsync config */
	struct ohsync_parms ohsync;
	/* prbs enable */
	uint8_t prbs_en;
	/* eq enable */
	uint8_t eq_en;
	/* 1: enable clk_measure, 0: disable */
	uint8_t clk_measure;
	/* low power features control */
	struct dsi_lp_ctrl lp_ctrl;
};

/* cri: dsi controller command intercace */
struct cri_rx_hdr {
	/* word count msb */
	uint8_t wc_msb;
	/* word count lsb */
	uint8_t wc_lsb;
	/* virtural channel */
	uint8_t virtual_channel;
	/* data type for packet */
	uint8_t data_type;
};

struct cri_tx_hdr {
	/* 0- Short Pkt, 1- Long Pkt */
	uint8_t cmd_hdr_long;
	/* 0- Write, 1- Read */
	uint8_t cmd_hdr_rd;
	/* 0- Hight-speed, 1- Low-power */
	uint8_t cmd_tx_mode;
	/* word count msb */
	uint8_t wc_msb;
	/* word count lsb */
	uint8_t wc_lsb;
	/* virtural channel */
	uint8_t virtual_channel;
	/* data type for packet */
	uint8_t data_type;
};

struct dsi_ctrl_perf {
	uint32_t cri_wr_header_depth;
	uint32_t cri_wr_payload_depth;
	uint32_t cri_wr_payload_width;
	uint32_t cri_rd_payload_depth;
	uint32_t cri_rd_payload_width;
	uint32_t cri_max_rt_pkt_sz;
};

struct dsi_ctrl_hw_blk {
	struct dpu_hw_blk *ctrl_blk;
	struct dpu_hw_blk *sctrl_blk;
	struct dpu_hw_blk *phy_blk;
	struct dpu_hw_blk *sctrl_top_blk;

	struct dpu_hw_blk *dctrl_blk;
	struct dpu_hw_blk *dsctrl_blk;
	struct dpu_hw_blk *dpu_phy_blk;
};

static inline const char *dsi_te_sel_name_get(int te_sel)
{
	switch (te_sel) {
	case TMG_TE_FROM_GPIO:
		return "GPIO_TE";
	case TMG_TE_FROM_DSI:
		return "MIPI_DSI_TE";
	case TMG_TE_FROM_SW:
		return "SW_TE";
	case TMG_TE_NO_DETECT:
		return "NO_DETECT";
	default:
		return "UNKNOWN";
	}
}

static inline const char *dsi_pixel_format_name_get(int pixel_format)
{
	switch (pixel_format) {
	case DSI_FMT_RGB565:
		return "RGB565";
	case DSI_FMT_RGB666:
		return "RGB666";
	case DSI_FMT_RGB888:
		return "RGB888";
	case DSI_FMT_RGB101010:
		return "RGB101010";
	case DSI_FMT_RGB121212:
		return "RGB121212";
	case DSI_FMT_YUV422:
		return "YUV422";
	case DSI_FMT_YUV420:
		return "YUV420";
	case DSI_FMT_YUV422_LOOSELY:
		return "YUV422_LOOSELY";
	case DSI_FMT_RGB_LOOSELY:
		return "RGB_LOOSELY";
	case DSI_FMT_DSC:
		return "DSC";
	default:
		return "UNKNOWN";
	}
}

static inline const char *dsi_ctrl_mode_name_get(int ctrl_mode)
{
	switch (ctrl_mode) {
	case DSI_VIDEO_MODE:
		return "VIDEO_MODE";
	case DSI_CMD_MODE:
		return "CMD_MODE";
	default:
		return "UNKNOWN";
	}
}

static inline const char *dsi_panel_te_mode_name_get(int te_mode)
{
	switch (te_mode) {
	case DSI_TE_MODE_0:
		return "TE_MODE_0";
	case DSI_TE_MODE_1:
		return "TE_MODE_1";
	case DSI_TE_MODE_2:
		return "TE_MODE_2";
	case DSI_TE_MODE_3:
		return "TE_MODE_3";
	case DSI_TE_MODE_4:
		return "TE_MODE_4";
	default:
		return "UNKNOWN";
	}
}

static inline const char *dsi_cfg_window_mode_name_get(int cfg_window_mode)
{
	switch (cfg_window_mode) {
	case DSI_CFG_WINDOW_NORMAL:
		return "CFG_WINDOW_NORMAL";
	case DSI_CFG_WINDOW_CWU:
		return "CFG_WINDOW_CWU";
	default:
		return "UNKNOWN";
	}
}

#endif
