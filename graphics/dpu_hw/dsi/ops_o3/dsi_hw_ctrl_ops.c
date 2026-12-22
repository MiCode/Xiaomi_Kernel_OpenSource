// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 dpu Technologies Co., Ltd.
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
#include "dsi_hw_ctrl_ops.h"
#include "dsi_hw_sctrl_ops.h"
#include "dsi_hw_phy_ops.h"
#include "dsi_ctrl_reg.h"
#include "dsi_wrap_sctrl_reg.h"
#include "dsi_hw_ctrl.h"
#include "dsi_hw_phy.h"
#include "dsi_hw_sctrl_ops.h"

#define CRI_WR_HEADER_DEPTH   (64)
#define CRI_WR_PAYLOAD_DEPTH  (64)
#define CRI_WR_PAYLOAD_WIDTH  (20) /* byte */
#define CRI_RD_PAYLOAD_DEPTH  (128)
#define CRI_RD_PAYLOAD_WIDTH  (20) /* byte */
#define CRI_MAX_RT_PKT_SIZE   (64)

#define DSI_DUMP_INT    BIT(0)
#define DSI_DUMP_BASIC  BIT(1)
#define DSI_DUMP_FSM    BIT(2)
#define DSI_DUMP_FIFO   BIT(3)
#define DSI_DUMP_ALL    (0xFF)

void dsi_hw_sctrl_top_init(struct dpu_hw_blk *top_hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_top_phy_preset(struct dpu_hw_blk *top_hw);
void dsi_hw_sctrl_top_phy_reset(struct dpu_hw_blk *top_hw);
int dsi_hw_sctrl_wait_phy_ready(struct dpu_hw_blk *hw, struct dsi_phy_cfg *cfg);
int dsi_hw_sctrl_ohsync_set(struct dpu_hw_blk *wrap_hw, struct ohsync_parms *ohsync);
int dsi_ulps_exit(struct dsi_ctrl_hw_blk *hw);
int dsi_hw_sctrl_deep_lp11_check(struct dpu_hw_blk *hw, bool enter);
void dsi_hw_phy_deep_lp11_ctrl(struct dpu_hw_blk *hw, bool enter);
void dsi_hw_phy_prbs_en(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);

enum phy_select g_phy_select_type = SNPS_CDPHY_ASIC;

#define BIG_TO_LITTLE_32(A) \
	((((uint32_t)(A) & 0xFF000000) >> 24) | (((uint32_t)(A) & 0x00FF0000) >> 8) | \
	(((uint32_t)(A) & 0x0000FF00) << 8) | (((uint32_t)(A) & 0x000000FF) << 24))

static __maybe_unused char *dsi_hw_ctrl_fifo_type_name_get(enum dsi_ctrl_fifo_type fifo_type)
{
	switch (fifo_type) {
	case DSI_FIFO_CMD_RD_PLD:
		return "cmd_rd_pld_fifo";
	case DSI_FIFO_CMD_WR_HDR:
		return "cmd_wr_hdr_fifo";
	case DSI_FIFO_CMD_WR_PLD:
		return "cmd_wr_pld_fifo";
	case DSI_FIFO_U_IPI_PIXEL:
		return "ipi_pixel_fifo";
	case DSI_FIFO_U_IPI_EVENT:
		return "ipi_event_fifo";
	case DSI_FIFO_PHY_TXHS:
		return "phy_txhs_fifo";
	case DSI_FIFO_U_SYS_IPI_CMD:
		return "sys_ipi_cmd";
	case DSI_FIFO_U_SYS_HS_HDR:
		return "sys_hs_hdr_buffer";
	case DSI_FIFO_U_SYS_LP_HDR:
		return "sys_lp_header_buffer";
	case DSI_FIFO_U_SYS_LPDT_BYTE:
		return "sys_lpdt_byte_buffer";
	case DSI_FIFO_U_SYS_PRI_REQ:
		return "sys_pri_req";
	default:
		return "invalid";
	}
}

static __maybe_unused char *dsi_hw_ctrl_fsm_type_name_get(enum dsi_ctrl_fsm_type fsm_type)
{
	switch (fsm_type) {
	case DSI_FSM_CORE_MODE:
		return "fsm_st_core_mode";
	case DSI_FSM_VID_REGION:
		return "fsm_st_vid_region";
	case DSI_FSM_CMD_REGION:
		return "fsm_st_cmd_region";
	case DSI_FSM_CMD_REQ:
		return "fsm_st_cmd_req";
	case DSI_FSM_PHY_AUTO_CALC:
		return "fsm_st_phy_auto_calc";
	case DSI_FSM_LPTX:
		return "fsm_st_lptx";
	case DSI_FSM_LPTX_SEQ:
		return "fsm_st_lptx_req";
	case DSI_FSM_LPDT_CAL:
		return "fsm_st_lpdt_cal";
	case DSI_FSM_RX_CAL:
		return "fsm_st_rx_cal";
	default:
		return "invalid";
	}
}

static void dsi_hw_ctrl_fsm_dump(struct dpu_hw_blk *hw)
{
	uint32_t fsm_raw[DSI_FSM_MAX];
	int i;

	for (i = 0; i < DSI_FSM_MAX; ++i) {
		DPU_REG_WRITE(hw, CTRL_0X028_OBS_FSM_SEL, i, DIRECT_WRITE);
		fsm_raw[i] = DPU_REG_READ(hw, CTRL_0X02C_OBS_FSM_STATUS);
	}

	DSI_INFO("[FSM] DSI-%d core=0x%x vid=0x%x cmd=0x%x cmd_req=0x%x"
			" phy_calc=0x%x lptx=0x%x lptx_seq=0x%x lpdt=0x%x rx=0x%x\n",
			hw->blk_id, fsm_raw[0], fsm_raw[1], fsm_raw[2], fsm_raw[3],
			fsm_raw[4], fsm_raw[5], fsm_raw[6], fsm_raw[7], fsm_raw[8]);
}

static void dsi_hw_ctrl_fifo_dump(struct dpu_hw_blk *hw)
{
	uint32_t fifo_raw[DSI_FIFO_MAX];
	int i;

	for (i = 0; i < DSI_FIFO_MAX; ++i) {
		DPU_REG_WRITE(hw, CTRL_0X034_OBS_FIFO_SEL, i, DIRECT_WRITE);
		fifo_raw[i] = DPU_REG_READ(hw, CTRL_0X038_OBS_FIFO_STATUS);
	}

	DSI_INFO("[FIFO] DSI-%d rd_pld=0x%x wr_hdr=0x%x wr_pld=0x%x"
			" ipi_pix=0x%x ipi_evt=0x%x phy_txhs=0x%x"
			" sys_cmd=0x%x sys_hs=0x%x sys_lp=0x%x sys_lpdt=0x%x sys_pri=0x%x\n",
			hw->blk_id, fifo_raw[0], fifo_raw[1], fifo_raw[2],
			fifo_raw[3], fifo_raw[4], fifo_raw[5],
			fifo_raw[6], fifo_raw[7], fifo_raw[8], fifo_raw[9], fifo_raw[10]);
}

static void dsi_hw_ctrl_irq_cfg(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, CTRL_0X460_INT_UNMASK_PHY, 0xFFFFFFFF, DIRECT_WRITE);
	DPU_REG_WRITE(hw, CTRL_0X464_INT_UNMASK_TO,  0xFFFFFFFF, DIRECT_WRITE);
	DPU_REG_WRITE(hw, CTRL_0x468_INT_UNMASK_ACK, 0xFFFFFFFF, DIRECT_WRITE);
	DPU_REG_WRITE(hw, CTRL_0x46C_INT_UNMASK_IPI, 0xFFFFFFFF, DIRECT_WRITE);
	DPU_REG_WRITE(hw, CTRL_0x470_INT_UNMASK_RPI, 0xFFFFFFFF, DIRECT_WRITE);
	DPU_REG_WRITE(hw, CTRL_0x474_INT_UNMASK_CRI, 0xFFFFFFFF, DIRECT_WRITE);
}

static void dsi_hw_ctrl_basic_cfg_dump(struct dpu_hw_blk *hw)
{
	uint32_t pwr_up, soft_rst, mode_status, manual_mode, phy_mode, phy_status;
	uint32_t general, vid_tx, pix_pkt, core_status;
	uint32_t tx_ctrl;

	pwr_up = DPU_REG_READ(hw, CTRL_0X00C_PWR_UP);
	soft_rst = DPU_REG_READ(hw, CTRL_0X010_SOFT_RESET);
	mode_status = DPU_REG_READ(hw, CTRL_0X01C_MODE_STATUS);
	core_status = DPU_REG_READ(hw, CTRL_0X020_CORE_STATUS);
	manual_mode = DPU_REG_READ(hw, CTRL_0X024_MANUAL_MODE_CFG);
	phy_mode = DPU_REG_READ(hw, CTRL_0X100_PHY_MODE_CFG);
	phy_status = DPU_REG_READ(hw, CTRL_0X108_PHY_STATUS);
	general = DPU_REG_READ(hw, CTRL_0X200_DSI_GENERAL_CFG);
	vid_tx = DPU_REG_READ(hw, CTRL_0X20C_DSI_VID_TX_CFG);
	pix_pkt = DPU_REG_READ(hw, CTRL_0X344_PIX_PKT_CFG);
	tx_ctrl = DPU_REG_READ(hw, CTRL_0X2D0_RI_TX_CTRL);

	DSI_INFO("[BASIC] DSI-%d pwr_up: 0x%x, soft_rst: 0x%x, mode_status: 0x%x, "
			"core_status: 0x%x, manual_mode: 0x%x, phy_mode: 0x%x, "
			"phy_status: 0x%x, general: 0x%x, vid_tx: 0x%x, pix_pkt: 0x%x, tx_ctrl: 0x%x\n",
			hw->blk_id, pwr_up, soft_rst, mode_status, core_status, manual_mode,
			phy_mode, phy_status, general, vid_tx, pix_pkt, tx_ctrl);
}

static void dsi_hw_ctrl_int_dump(struct dpu_hw_blk *hw)
{
	uint32_t main, phy, to, ack, ipi, pri, cri;

	to = DPU_REG_READ(hw, CTRL_0X424_INT_ST_TO);
	phy = DPU_REG_READ(hw, CTRL_0X420_INT_ST_PHY);
	ack = DPU_REG_READ(hw, CTRL_0x428_INT_ST_ACK);
	ipi = DPU_REG_READ(hw, CTRL_0x42C_INT_ST_IPI);
	pri = DPU_REG_READ(hw, CTRL_0x430_INT_ST_RPI);
	cri = DPU_REG_READ(hw, CTRL_0x434_INT_ST_CRI);
	main = DPU_REG_READ(hw, CTRL_0X400_INT_ST_MAIN);

	DSI_INFO("[INT] DSI-%d main: 0x%x, phy: 0x%x, to: 0x%x, ack: 0x%x, "
			"ipi: 0x%x, pri: 0x%x, cri: 0x%x\n",
			hw->blk_id, main, phy, to, ack, ipi, pri, cri);
}

static void dsi_hw_ctrl_status_dump(struct dpu_hw_blk *hw, uint32_t mask)
{
	if (!hw)
		return;

	DSI_DEBUG("--------------- DSI-%d Status Dump Begin --------------------\n",
			hw->blk_id);

	if (mask & DSI_DUMP_INT)
		dsi_hw_ctrl_int_dump(hw);

	if (mask & DSI_DUMP_BASIC)
		dsi_hw_ctrl_basic_cfg_dump(hw);

	if (mask & DSI_DUMP_FSM)
		dsi_hw_ctrl_fsm_dump(hw);

	if (mask & DSI_DUMP_FIFO)
		dsi_hw_ctrl_fifo_dump(hw);

	DSI_DEBUG("---------------- DSI-%d Status Dump End ---------------------\n",
			hw->blk_id);
}

void dsi_hw_status_dump(struct dsi_ctrl_hw_blk *hw)
{
	dsi_hw_ctrl_status_dump(hw->ctrl_blk, DSI_DUMP_ALL);
	dsi_hw_sctrl_debug(hw);
}

static uint32_t dsi_ctrl_get_clk_mode(struct dpu_hw_blk *hw)
{
	uint32_t val;
	val = DPU_REG_READ(hw, CTRL_0X104_PHY_CLK_CFG);

	val = (val & CTRL_0X104_PHY_CLK_CFG_CLK_TYPE_MASK) >>
		CTRL_0X104_PHY_CLK_CFG_CLK_TYPE_SHIFT;

	return val;
}

static enum dsi_phy_lane dsi_ctrl_get_lane_number(struct dpu_hw_blk *hw)
{
	enum dsi_phy_lane val;
	val = DPU_REG_READ(hw, CTRL_0X100_PHY_MODE_CFG);

	val = (val & CTRL_0X100_PHY_MODE_CFG_PHY_LANES_MASK) >>
		CTRL_0X100_PHY_MODE_CFG_PHY_LANES_SHIFT;

	return val;
}

static uint32_t dpu_hw_get_du_value(uint32_t ipi_clk, uint32_t hstx_clk, uint32_t value)
{
	uint32_t time;

	if (ipi_clk == 0) {
		DSI_ERROR("ipi clk cannont be 0, ipi clk: %u\n", ipi_clk);
		time = 0;
		return time;
	}

	time = (value >> 2) * ((hstx_clk * (1 << 16)) / ipi_clk);

	return time;
}

static bool dsi_hw_ctrl_wait_pri_is_avail(struct dpu_hw_blk *hw)
{
	uint32_t value, ulps;
	int ret;

	ret = DPU_READ_POLL_TIMEOUT(hw, CTRL_0X020_CORE_STATUS, value,
			!(value & CTRL_0X020_CORE_STATUS_PRI_BUSY_MASK), 10, 25000);
	if (ret < 0) {
		dsi_hw_ctrl_status_dump(hw, DSI_DUMP_ALL);

		ulps = DPU_REG_READ(hw, CTRL_0X108_PHY_STATUS);

		DSI_ERROR("wait pri avail timeout, core 0x:%x, ulps 0x:%x\n",
				value, ulps);
		return false;
	} else {
		DSI_DEBUG("wait pri avail in %dus\n", ret);
	}

	return true;
}

static bool dsi_hw_ctrl_cri_rd_data_avail(struct dsi_ctrl_hw_blk *hw, uint32_t timeout_ms)
{
	uint32_t value, ulps;
	int ret;

	ret = DPU_READ_POLL_TIMEOUT(hw->ctrl_blk, CTRL_0X020_CORE_STATUS, value,
			(value & CTRL_0X020_CORE_STATUS_CRI_RD_DATA_AVAIL_MASK), 0, timeout_ms * 1000);

	if (ret < 0) {
		dsi_hw_ctrl_status_dump(hw->ctrl_blk, DSI_DUMP_ALL);

		dsi_hw_sctrl_debug(hw);

		ulps = DPU_REG_READ(hw->ctrl_blk, CTRL_0X108_PHY_STATUS);

		DSI_ERROR("wait cri rd avail timeout core 0x%x, ulps 0x%x, timeout %d ms\n",
			value, ulps, timeout_ms);

		return false;
	} else {
		DPU_DEBUG("wait cri rd avail in %d us\n", ret);
	}

	return true;
}

int dsi_hw_ctrl_cri_is_busy(struct dsi_ctrl_hw_blk *hw, uint32_t timeout_ms)
{
	uint32_t value, ulps;
	int ret;

	/**
	 * Wait controller cri interface is not busy,
	 * read cri status cyscical in 25000ns
	 * 0: cri is not busy
	 * 1: cri is busy
	 */
	ret = DPU_READ_POLL_TIMEOUT(hw->ctrl_blk, CTRL_0X020_CORE_STATUS, value,
			!(value & CTRL_0X020_CORE_STATUS_CRI_BUSY_MASK), 10, 25 * 1000);
	if (ret < 0) {
		ulps = DPU_REG_READ(hw->ctrl_blk, CTRL_0X108_PHY_STATUS);
		if (ulps == 0x0) {
			DSI_INFO("need exit ulps just now\n");
			dsi_ulps_exit(hw);
		}
		DSI_INFO("need retry. core 0x%x, ulps 0x%x\n", value, ulps);
	} else {
		return (value & CTRL_0X020_CORE_STATUS_CRI_BUSY_MASK);
	}

	ret = DPU_READ_POLL_TIMEOUT(hw->ctrl_blk, CTRL_0X020_CORE_STATUS, value,
			!(value & CTRL_0X020_CORE_STATUS_CRI_BUSY_MASK), 10, timeout_ms * 1000);
	if (ret < 0) {
		dsi_hw_ctrl_status_dump(hw->ctrl_blk, DSI_DUMP_ALL);
		dsi_hw_sctrl_debug(hw);
		ulps = DPU_REG_READ(hw->ctrl_blk, CTRL_0X108_PHY_STATUS);
		DSI_ERROR("check cri busy timeout, core 0x%x, ulps 0x%x, timeout:%u ms\n",
			value, ulps, timeout_ms);
	}
	return (value & CTRL_0X020_CORE_STATUS_CRI_BUSY_MASK);
}

static void dsi_hw_ctrl_ipi_man_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	uint32_t hstx_clk, ipi_clk;
	uint32_t hline_time;
	uint32_t ipi_depth, ipi_format;
	uint32_t value;

	if (cfg->manual_mode_en == DSI_IPI_AUTO_MODE) {
		DSI_DEBUG("no need to do this in auto mode\n");
		return;
	}

	hstx_clk = cfg->phy_parms.phy_hs_speed / 2;
	ipi_clk = cfg->ipi_clk;

	switch (cfg->pixel_fomat) {
	case DSI_FMT_RGB565:
		ipi_depth = 0x2;
		ipi_format = 0x0;
		break;
	case DSI_FMT_RGB666:
		ipi_depth = 0x3;
		ipi_format = 0x0;
		break;
	case DSI_FMT_RGB888:
		ipi_depth = 0x5;
		ipi_format = 0x0;
		break;
	case DSI_FMT_RGB101010:
		ipi_depth = 0x6;
		ipi_format = 0x0;
		break;
	case DSI_FMT_RGB121212:
		ipi_depth = 0x7;
		ipi_format = 0x0;
		break;
	case DSI_FMT_YUV422:
		ipi_depth = 0x7;
		ipi_format = 0x1;
		break;
	case DSI_FMT_YUV420:
		ipi_depth = 0x5;
		ipi_format = 0x3;
		break;
	case DSI_FMT_YUV422_LOOSELY:
		ipi_depth = 0x6;
		ipi_format = 0x4;
		break;
	case DSI_FMT_RGB_LOOSELY:
		ipi_depth = 0x3;
		ipi_format = 0x5;
		break;
	case DSI_FMT_DSC:
	case DSI_FMT_SPR888:
	case DSI_FMT_SPR101010:
		ipi_depth = 0x5;
		ipi_format = 0xB;
		break;
	default:
		ipi_depth = 0x5;
		ipi_format = 0x0;
		break;
	}

	DSI_DEBUG("ipi_format: %d, ipi_depth: %d\n", ipi_format, ipi_depth);

	/* set ipi format */
	value = DPU_REG_READ(hw, CTRL_0X300_IPI_COLOR_MAN_CFG);
	value = MERGE_MASK_BITS(value, ipi_format,
		CTRL_0X300_IPI_COLOR_MAN_CFG_IPI_FORMAT_SHIFT,
		CTRL_0X300_IPI_COLOR_MAN_CFG_IPI_FORMAT_MASK);
	value = MERGE_MASK_BITS(value, ipi_depth,
		CTRL_0X300_IPI_COLOR_MAN_CFG_IPI_DEPTH_SHIFT,
		CTRL_0X300_IPI_COLOR_MAN_CFG_IPI_DEPTH_MASK);
	DPU_REG_WRITE(hw, CTRL_0X300_IPI_COLOR_MAN_CFG, value, DIRECT_WRITE);

	value = dpu_hw_get_du_value(ipi_clk, hstx_clk, cfg->timing.hsa);
	DPU_REG_WRITE(hw, CTRL_0X304_IPI_VID_HSA_MAN_CFG, value, DIRECT_WRITE);

	value = dpu_hw_get_du_value(ipi_clk, hstx_clk, cfg->timing.hbp);
	DPU_REG_WRITE(hw, CTRL_0X30C_IPI_VID_HBP_MAN_CFG, value, DIRECT_WRITE);

	value = dpu_hw_get_du_value(ipi_clk, hstx_clk, cfg->timing.hact);
	DPU_REG_WRITE(hw, CTRL_0X314_IPI_VID_HACT_MAN_CFG, value, DIRECT_WRITE);

	hline_time = (cfg->timing.hsa) + (cfg->timing.hbp) +
				(cfg->timing.hfp) + (cfg->timing.hact);

	value = dpu_hw_get_du_value(ipi_clk, hstx_clk, hline_time);
	DPU_REG_WRITE(hw, CTRL_0X31C_IPI_VID_HLINE_MAN_CFG, value, DIRECT_WRITE);

	DPU_REG_WRITE(hw, CTRL_0X324_IPI_VID_VSA_MAN_CFG, cfg->timing.vsa, DIRECT_WRITE);

	DPU_REG_WRITE(hw, CTRL_0X32C_IPI_VID_VBP_MAN_CFG, cfg->timing.vbp, DIRECT_WRITE);

	DPU_REG_WRITE(hw, CTRL_0X334_IPI_VID_VACT_MAN_CFG, cfg->timing.vact, DIRECT_WRITE);

	DPU_REG_WRITE(hw, CTRL_0X33C_IPI_VID_VFP_MAN_CFG, cfg->timing.vfp, DIRECT_WRITE);
}

static void dsi_hw_ctrl_hibernate_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg, uint8_t type)
{
	uint32_t value;
	uint32_t wakeup_time;
	uint32_t lp_speed;

	lp_speed = cfg->phy_parms.phy_lp_speed;

	wakeup_time = DIV_ROUND_UP(lp_speed, 1000) + 500;

	/**
	 * hib_ulps_wakeup_time: ULPS Twakeup time >=1ms
	 * phy_lptx_clk=10M, 1 cycle=100ns, value>=10000 cycle (0x2710)
	 * phy_lptx_clk=20M, 1 cycle=50ns, value>=20000 cycle (0x4E20)
	 */
	value = DPU_REG_READ(hw, CTRL_0X348_IPI_HIBERNATE_CFG);
	value = MERGE_MASK_BITS(value, wakeup_time,
		CTRL_0X348_IPI_HIBERNATE_CFG_HIB_ULPS_WAKEUP_TIME_SHIFT,
		CTRL_0X348_IPI_HIBERNATE_CFG_HIB_ULPS_WAKEUP_TIME_MASK);
	value = MERGE_MASK_BITS(value, type,
		CTRL_0X348_IPI_HIBERNATE_CFG_HIB_TYPE_SHIFT,
		CTRL_0X348_IPI_HIBERNATE_CFG_HIB_TYPE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X348_IPI_HIBERNATE_CFG, value, DIRECT_WRITE);
}

static void __maybe_unused dsi_ctrl_tear_cfg(struct dpu_hw_blk *hw,
		struct dsi_tear_parms *cfg)
{
	uint32_t value;

	/**
	 * hib_ulps_wakeup_time: ULPS Twakeup time >=1ms
	 * phy_lptx_clk=10M, 1 cycle=100ns, value>=10000 cycle (0x2710)
	 * phy_lptx_clk=20M, 1 cycle=50ns, value>=20000 cycle (0x4E20)
	 */

	value = DPU_REG_READ(hw, CTRL_0X214_DSI_TEAR_EFFECT_CFG);
	/* set_tear_scanline_args */
	value = MERGE_MASK_BITS(value, cfg->tear_scanline,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_SET_TEAR_SCANLINE_ARGS_HW_SHIFT,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_SET_TEAR_SCANLINE_ARGS_HW_MASK);
	/* set_tear_on_args */
	value = MERGE_MASK_BITS(value, cfg->tear_on,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_SET_TEAR_ON_ARGS_HW_SHIFT,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_SET_TEAR_ON_ARGS_HW_MASK);
	value = MERGE_MASK_BITS(value, cfg->te_type,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_TE_TYPE_HW_SHIFT,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_TE_TYPE_HW_MASK);
	/* auto_tear_bta_disable: 1- disable */
	value = MERGE_MASK_BITS(value, 0x1,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_AUTO_TEAR_BTA_DISABLE_SHIFT,
		CTRL_0X214_DSI_TEAR_EFFECT_CFG_AUTO_TEAR_BTA_DISABLE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X214_DSI_TEAR_EFFECT_CFG, value, DIRECT_WRITE);
}

static void dsi_hw_ctrl_manual_mode_en(struct dpu_hw_blk *hw, uint8_t enable)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0X024_MANUAL_MODE_CFG);

	if (enable == DSI_IPI_MANUAL_MODE) {
		value = MERGE_MASK_BITS(value, 1,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_SHIFT,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_MASK);
	} else if (enable == DSI_IPI_AUTO_MODE) {
		value = MERGE_MASK_BITS(value, 0,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_SHIFT,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_MASK);
	} else {
		DSI_ERROR("invalid manual mode enable 0x%x\n", enable);
		value = MERGE_MASK_BITS(value, 0,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_SHIFT,
			CTRL_0X024_MANUAL_MODE_CFG_MANUAL_MODE_EN_MASK);
	}

	DPU_REG_WRITE(hw, CTRL_0X024_MANUAL_MODE_CFG, value, DIRECT_WRITE);
}

static int dsi_hw_ctrl_mode_wait(struct dpu_hw_blk *hw, uint8_t mode, int timeout_us)
{
	uint32_t value;
	int ret = 0;
	int time;

	time = DPU_READ_POLL_TIMEOUT(hw, CTRL_0X01C_MODE_STATUS, value,
			(value == mode), 0, timeout_us);
	if (time < 0) {
		dsi_hw_ctrl_status_dump(hw, DSI_DUMP_ALL);
		DSI_ERROR("get dsi ctrl mode timeout!, except mode: 0x%x, actual mode: 0x%x, %d\n",
				mode, value, timeout_us);
		ret = -1;
	} else {
		DSI_DEBUG("get dsi ctrl mode 0x%x, value 0x%x, wait %dms\n",
				mode, value, time / 1000);
	}

	return ret;
}

static int dsi_hw_ctrl_mode_set(struct dpu_hw_blk *hw,
		enum ipi_mode_ctrl mode, int timeout_us)
{
	/* config dsi is video mode or command mode */
	uint32_t value;
	int ret;

	value = mode << CTRL_0X018_MODE_CTRL_MODE_CTRL_SHIFT;
	DPU_REG_WRITE(hw, CTRL_0X018_MODE_CTRL, value, DIRECT_WRITE);

	ret = dsi_hw_ctrl_mode_wait(hw, mode, timeout_us);

	return ret;
}

static uint32_t dsi_hw_ctrl_mode_get(struct dpu_hw_blk *hw)
{
	uint32_t mode;

	mode = DPU_REG_READ(hw, CTRL_0X01C_MODE_STATUS);

	mode = ((mode >> CTRL_0X01C_MODE_STATUS_MODE_STATUS_SHIFT) &
		CTRL_0X01C_MODE_STATUS_MODE_STATUS_MASK);

	return mode;
}

int dsi_hw_ctrl_dsi_mode_ctrl(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode, int timeout_us)
{
	struct dpu_hw_blk *ctrl_blk;
	int ret;

	ctrl_blk = hw->ctrl_blk;

	ret = dsi_hw_ctrl_mode_set(ctrl_blk, mode, timeout_us);
	if (ret)
		DSI_ERROR("dsi ctrl mode change failed!\n");

	return ret;
}

void dsi_hw_ctrl_dsi_mode_set(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode)
{
	struct dpu_hw_blk *ctrl_blk;
	uint32_t value;

	ctrl_blk = hw->ctrl_blk;
	value = mode << CTRL_0X018_MODE_CTRL_MODE_CTRL_SHIFT;
	DPU_REG_WRITE(ctrl_blk, CTRL_0X018_MODE_CTRL, value, DIRECT_WRITE);
}

int dsi_hw_ctrl_dsi_mode_wait(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode, int timeout_us)
{
	struct dpu_hw_blk *ctrl_blk;
	int ret;

	ctrl_blk = hw->ctrl_blk;

	ret = dsi_hw_ctrl_mode_wait(ctrl_blk, mode, timeout_us);
	if (ret)
		DSI_ERROR("dsi ctrl mode change failed!\n");

	return ret;
}


int dsi_hw_ctrl_dsi_mode_check(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode)
{
	int value;

	value = DPU_REG_READ(hw->ctrl_blk, CTRL_0X01C_MODE_STATUS);

	return (value == mode) ? 0 : -1;
}

static void dsi_hw_ctrl_phy_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	struct dsi_phy_timing phy_timing = {0};
	uint32_t value, transferen_en;
	uint32_t lp_speed;

	lp_speed = cfg->phy_parms.phy_lp_speed;

	phy_timing.wakeup_time = DIV_ROUND_UP(lp_speed, 1000) + 500;

	transferen_en = 1;

	phy_timing.ulps_clk_lanes = 1;
	phy_timing.ulps_data_lanes = 1;
	phy_timing.to_hstx_value = 0;
	phy_timing.to_hstx_rdy_value = 0;
	phy_timing.to_lprx_value = 0;
	phy_timing.to_lprx_rdy_value = 0;
	phy_timing.to_lprx_trig_value = 0;
	phy_timing.to_lptx_ulps_value = 0;
	phy_timing.to_bta_value = 0;

	/* set all of field value = 0xFF */
	value = DPU_REG_READ(hw, CTRL_0X048_TO_HSTX_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_hstx_value,
		CTRL_0X048_TO_HSTX_CFG_TO_HSTX_VALUE_SHIFT,
		CTRL_0X048_TO_HSTX_CFG_TO_HSTX_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X048_TO_HSTX_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X04C_TO_HSTXRDY_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_hstx_rdy_value,
		CTRL_0X04C_TO_HSTXRDY_CFG_TO_HSTXRDY_VALUE_SHIFT,
		CTRL_0X04C_TO_HSTXRDY_CFG_TO_HSTXRDY_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X04C_TO_HSTXRDY_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X050_TO_LPRX_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_lprx_value,
		CTRL_0X050_TO_LPRX_CFG_TO_LPRX_VAULE_SHIFT,
		CTRL_0X050_TO_LPRX_CFG_TO_LPRX_VAULE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X050_TO_LPRX_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X054_TO_LPTXRDY_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_lprx_rdy_value,
		CTRL_0X054_TO_LPTXRDY_CFG_TO_LPTXRDY_VALUE_SHIFT,
		CTRL_0X054_TO_LPTXRDY_CFG_TO_LPTXRDY_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X054_TO_LPTXRDY_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X058_TO_LPTXTRIG_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_lprx_trig_value,
		CTRL_0X058_TO_LPTXTRIG_CFG_TO_LPTXTRIG_VALUE_SHIFT,
		CTRL_0X058_TO_LPTXTRIG_CFG_TO_LPTXTRIG_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X058_TO_LPTXTRIG_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X05C_TO_LPTXULPS_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_lptx_ulps_value,
		CTRL_0X05C_TO_LPTXULPS_CFG_TO_LPTXULPS_VALUE_SHIFT,
		CTRL_0X05C_TO_LPTXULPS_CFG_TO_LPTXULPS_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X05C_TO_LPTXULPS_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X060_TO_BTA_CFG);
	value = MERGE_MASK_BITS(value, phy_timing.to_bta_value,
		CTRL_0X060_TO_BTA_CFG_TO_BTA_VALUE_SHIFT,
		CTRL_0X060_TO_BTA_CFG_TO_BTA_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X060_TO_BTA_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X100_PHY_MODE_CFG);
	value = MERGE_MASK_BITS(value, cfg->phy_parms.ppi_width,
		CTRL_0X100_PHY_MODE_CFG_PPI_WIDTH_SHIFT,
		CTRL_0X100_PHY_MODE_CFG_PPI_WIDTH_MASK);
	value = MERGE_MASK_BITS(value, cfg->phy_parms.lanes_num,
		CTRL_0X100_PHY_MODE_CFG_PHY_LANES_SHIFT,
		CTRL_0X100_PHY_MODE_CFG_PHY_LANES_MASK);
	value = MERGE_MASK_BITS(value, cfg->phy_parms.phy_type,
		CTRL_0X100_PHY_MODE_CFG_PHY_TYPE_SHIFT,
		CTRL_0X100_PHY_MODE_CFG_PHY_TYPE_MASK);
	value = MERGE_MASK_BITS(value, transferen_en,
		CTRL_0X100_PHY_MODE_CFG_HS_TRANSFEREN_EN_SHIFT,
		CTRL_0X100_PHY_MODE_CFG_HS_TRANSFEREN_EN_MASK);
	DPU_REG_WRITE(hw, CTRL_0X100_PHY_MODE_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X1CC_PRI_ULPS_CTRL);
	value = MERGE_MASK_BITS(value, phy_timing.wakeup_time,
		CTRL_0X1CC_PRI_ULPS_CTRL_PHY_WAKEUP_TIME_SHIFT,
		CTRL_0X1CC_PRI_ULPS_CTRL_RPHY_WAKEUP_TIME_MASK);
	value = MERGE_MASK_BITS(value, phy_timing.ulps_clk_lanes,
		CTRL_0X1CC_PRI_ULPS_CTRL_PHY_ULPS_CLK_LANE_SHIFT,
		CTRL_0X1CC_PRI_ULPS_CTRL_PHY_ULPS_CLK_LANE_MASK);
	value = MERGE_MASK_BITS(value, phy_timing.ulps_data_lanes,
		CTRL_0X1CC_PRI_ULPS_CTRL_PHY_ULPS_DATA_LANES_SHIFT,
		CTRL_0X1CC_PRI_ULPS_CTRL_PHY_ULPS_DATA_LANES_MASK);
	DPU_REG_WRITE(hw, CTRL_0X1CC_PRI_ULPS_CTRL, value, DIRECT_WRITE);
}

static void dsi_hw_ctrl_phy_lptx_clk_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	struct dsi_phy_timing phy_timing;
	uint32_t value, sys_clk, lptx_clk;
	uint8_t div, div_reg;
	uint32_t phy_hstx_clk = 0, phy_stop_delay;

	phy_timing.lp2hs_time = 0x0016FBF0;
	phy_timing.hs2lp_time = 0x0016FBF0;
	phy_timing.max_rd_time = 0xFF;
	phy_timing.esc_cmd_time = 0x0029DD2C;
	phy_timing.esc_byte_time = 0x0013B360;
	phy_timing.ipi_ratio = 0x000326B4;
	phy_timing.sys_ratio = 0x0000D221;
	phy_timing.cal_time = 0;

	sys_clk = SYS_CLK_ASIC;
	lptx_clk = LPTX_CLK_ASIC;

	div = sys_clk / lptx_clk;
	div_reg = div / 2;

	DSI_DEBUG("sys_clk:%d, lptx_clk:%d, div:%d, div_reg:%d\n",
		sys_clk, lptx_clk, div, div_reg);

	value = DPU_REG_READ(hw, CTRL_0X104_PHY_CLK_CFG);
	value = MERGE_MASK_BITS(value, div_reg,
		CTRL_0X104_PHY_CLK_CFG_PHY_LPTX_CLK_DIV_SHIFT,
		CTRL_0X104_PHY_CLK_CFG_PHY_LPTX_CLK_DIV_MASK);
	value = MERGE_MASK_BITS(value, cfg->phy_parms.clk_type,
		CTRL_0X104_PHY_CLK_CFG_CLK_TYPE_SHIFT,
		CTRL_0X104_PHY_CLK_CFG_CLK_TYPE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X104_PHY_CLK_CFG, value, DIRECT_WRITE);

	if (cfg->manual_mode_en == DSI_IPI_MANUAL_MODE) {
		DPU_REG_WRITE(hw, CTRL_0X10C_PHY_LP2HS_MAN_CFG,
			phy_timing.lp2hs_time, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X11C_PHY_MAX_RD_T_MAN_CFG,
			phy_timing.max_rd_time, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X114_PHY_HS2LP_MAN_CFG,
			phy_timing.hs2lp_time, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X124_PHY_ESC_CMD_T_MAN_CFG,
			phy_timing.esc_cmd_time, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X12C_PHY_ESC_BYTE_T_MAN_CFG,
			phy_timing.esc_byte_time, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X134_PHY_IPI_RATIO_MAN_CFG,
			phy_timing.ipi_ratio, DIRECT_WRITE);

		DPU_REG_WRITE(hw, CTRL_0X13C_PHY_SYS_RATIO_MAN_CFG,
			phy_timing.sys_ratio, DIRECT_WRITE);
	}

	if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY) {
		if (cfg->phy_parms.ppi_width == PHY_PPI_WIDTH_8BIT)
			phy_hstx_clk = DIV_ROUND_UP(1000000000, (cfg->phy_parms.phy_hs_speed / 8));
		else if (cfg->phy_parms.ppi_width == PHY_PPI_WIDTH_16BIT)
			phy_hstx_clk = DIV_ROUND_UP(1000000000, (cfg->phy_parms.phy_hs_speed / 16));
		else if (cfg->phy_parms.ppi_width == PHY_PPI_WIDTH_32BIT)
			phy_hstx_clk = DIV_ROUND_UP(1000000000, (cfg->phy_parms.phy_hs_speed / 32));
		else
			DSI_ERROR("phy_hstx_clk cal error\n");
	} else { /* CPHY */
		phy_hstx_clk = DIV_ROUND_UP(1000000000, (cfg->phy_parms.phy_hs_speed / 7));
	}

	if (!phy_hstx_clk) {
		DSI_ERROR("invalid zero phy_hstx_clk\n");
		return;
	}
	phy_stop_delay = DIV_ROUND_UP(120, phy_hstx_clk);
	DSI_DEBUG("phy_hstx_clk:%d, phy_stop_delay:%d\n", phy_hstx_clk, phy_stop_delay);
	value = DPU_REG_READ(hw, CTRL_0X144_PHY_TOLERANCE_CFG);
	value = MERGE_MASK_BITS(value, phy_stop_delay,
		CTRL_0X144_PHY_TOLERANCE_CFG_PHY_STOPSTATE_DELAY_SHIFT,
		CTRL_0X144_PHY_TOLERANCE_CFG_PHY_STOPSTATE_DELAY_MASK);
	DPU_REG_WRITE(hw, CTRL_0X144_PHY_TOLERANCE_CFG, value, DIRECT_WRITE);
}

static void dsi_hw_ctrl_general_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	uint32_t sss_behavior, max_pixel_pkt, value;

	if(cfg->phy_parms.phy_type == DSI_PHY_TYPE_CPHY)
		sss_behavior = 1;
	else
		sss_behavior = 0;

	if (cfg->ctrl_mode == DSI_VIDEO_MODE)
		max_pixel_pkt = 0;
	else
		max_pixel_pkt = cfg->timing.hact;


	value = DPU_REG_READ(hw, CTRL_0X200_DSI_GENERAL_CFG);
	value = MERGE_MASK_BITS(value, sss_behavior,
		CTRL_0X200_DSI_GENERAL_CFG_SSS_BEHAVIOR_SHIFT,
		CTRL_0X200_DSI_GENERAL_CFG_SSS_BEHAVIOR_MASK);
	value = MERGE_MASK_BITS(value, cfg->bta_en,
		CTRL_0X200_DSI_GENERAL_CFG_BTA_EN_SHIFT,
		CTRL_0X200_DSI_GENERAL_CFG_BTA_EN_MASK);
	value = MERGE_MASK_BITS(value, cfg->eotp_en,
		CTRL_0X200_DSI_GENERAL_CFG_EOTP_TX_EN_SHIFT,
		CTRL_0X200_DSI_GENERAL_CFG_EOTP_TX_EN_MASK);
	DPU_REG_WRITE(hw, CTRL_0X200_DSI_GENERAL_CFG, value, DIRECT_WRITE);

	/* set vertual chanel is 0 */
	DPU_REG_WRITE(hw, CTRL_0X204_DSI_VCID_CFG, 0, DIRECT_WRITE);

	/* disable scrambling */
	value = DPU_REG_READ(hw, CTRL_0X208_DSI_SCRAMBLING_CFG);
	value = MERGE_MASK_BITS(value, 0XFFFF,
		CTRL_0X208_DSI_SCRAMBLING_CFG_SCRAMBLING_SEED_SHIFT,
		CTRL_0X208_DSI_SCRAMBLING_CFG_SCRAMBLING_SEED_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X208_DSI_SCRAMBLING_CFG_SCRAMBLING_EN_SHIFT,
		CTRL_0X208_DSI_SCRAMBLING_CFG_SCRAMBLING_EN_MASK);
	DPU_REG_WRITE(hw, CTRL_0X208_DSI_SCRAMBLING_CFG, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, CTRL_0X20C_DSI_VID_TX_CFG);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_LPDT_DISPLAY_CMD_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_LPDT_DISPLAY_CMD_EN_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VFP_DISABLE_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VFP_DISABLE_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_HFP_DISABLE_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_HFP_DISABLE_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VBP_DISABLE_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VBP_DISABLE_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VSA_DISABLE_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_CMD_VSA_DISABLE_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VFP_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VFP_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VBP_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VBP_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, 0,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VSA_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_VSA_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, 1,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HFP_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HFP_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, 1,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HBP_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HBP_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, 1,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HSA_HS_EN_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_BLK_HSA_HS_EN_MASK);
	value = MERGE_MASK_BITS(value, cfg->video_mode_type,
		CTRL_0X20C_DSI_VID_TX_CFG_VID_MODE_TYPE_SHIFT,
		CTRL_0X20C_DSI_VID_TX_CFG_VID_MODE_TYPE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X20C_DSI_VID_TX_CFG,
		value, DIRECT_WRITE);

	if (cfg->ctrl_mode == DSI_CMD_MODE) {
		value = DPU_REG_READ(hw, CTRL_0X218_DSI_DS_TX_CFG);
		value = MERGE_MASK_BITS(value, cfg->hs_link_en,
			CTRL_0X218_DSI_DS_TX_CFG_DS_HS_LINK_EN_SHIFT,
			CTRL_0X218_DSI_DS_TX_CFG_DS_HS_LINK_EN_MASK);
		DPU_REG_WRITE(hw, CTRL_0X218_DSI_DS_TX_CFG, value, DIRECT_WRITE);
	}

	DPU_REG_WRITE(hw, CTRL_0X210_DSI_MAX_RPS_CFG, 64, DIRECT_WRITE);

	if (cfg->ctrl_mode == DSI_CMD_MODE) {
		value = DPU_REG_READ(hw, CTRL_0X214_DSI_TEAR_EFFECT_CFG);
		value = MERGE_MASK_BITS(value, 1,
			CTRL_0X214_DSI_TEAR_EFFECT_CFG_AUTO_TEAR_BTA_DISABLE_SHIFT,
			CTRL_0X214_DSI_TEAR_EFFECT_CFG_AUTO_TEAR_BTA_DISABLE_MASK);
		DPU_REG_WRITE(hw, CTRL_0X214_DSI_TEAR_EFFECT_CFG, value, DIRECT_WRITE);
	}

	/* new in DSI Ctrl v1.2 version */
	value = DPU_REG_READ(hw, CTRL_0X2E0_CRI_FIFO_DEPTH_CFG);
	value = MERGE_MASK_BITS(value, 128,
		CTRL_0X2E0_CRI_FIFO_DEPTH_CFG_CMD_RD_PLD_FIFO_DEPTH_VALUE_SHIFT,
		CTRL_0X2E0_CRI_FIFO_DEPTH_CFG_CMD_RD_PLD_FIFO_DEPTH_VALUE_MASK);
	value = MERGE_MASK_BITS(value, 64,
		CTRL_0X2E0_CRI_FIFO_DEPTH_CFG_CMD_WR_PLD_FIFO_DEPTH_VALUE_SHIFT,
		CTRL_0X2E0_CRI_FIFO_DEPTH_CFG_CMD_WR_PLD_FIFO_DEPTH_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X2E0_CRI_FIFO_DEPTH_CFG, value, DIRECT_WRITE);

	dsi_hw_ctrl_hibernate_cfg(hw, cfg, DSI_HIBERNATE_ULPS);

	DPU_REG_WRITE(hw, CTRL_0X344_PIX_PKT_CFG, max_pixel_pkt, DIRECT_WRITE);

	/* new in DSI Ctrl v1.2 version */
	value = DPU_REG_READ(hw, CTRL_0X3C0_IPI_FIFO_DEPTH_CFG);
	value = MERGE_MASK_BITS(value, 960,
		CTRL_0X3C0_IPI_FIFO_DEPTH_CFG_IPI_FIFO_DEPTH_VALUE_SHIFT,
		CTRL_0X3C0_IPI_FIFO_DEPTH_CFG_IPI_FIFO_DEPTH_VALUE_MASK);
	DPU_REG_WRITE(hw, CTRL_0X3C0_IPI_FIFO_DEPTH_CFG, value, DIRECT_WRITE);
}

int dsi_hw_check_ulps_state(struct dsi_ctrl_hw_blk *ctrl_hw_blk, uint8_t enter)
{
	uint32_t value, clk_type;
	struct dpu_hw_blk *hw;
	uint32_t state = 0;
	int ret = 0;
	bool ulps_state_check_fail = false;
	enum dsi_phy_lane lane_num;

	if ((enter != DSI_ULPS_EXIT) && (enter != DSI_ULPS_ENTER))
		DSI_ERROR("please enter a valid ulps status, %d\n", enter);

	hw = ctrl_hw_blk->ctrl_blk;
	clk_type = dsi_ctrl_get_clk_mode(hw);
	lane_num = dsi_ctrl_get_lane_number(hw);

	state = CTRL_0X108_PHY_STATUS_PHY_L0_ULPSACTIVENOT_MASK;
	state |= lane_num >= DSI_PHY_2LANE ?
			CTRL_0X108_PHY_STATUS_PHY_L1_ULPSACTIVENOT_MASK : 0;
	state |= lane_num >= DSI_PHY_3LANE ?
			CTRL_0X108_PHY_STATUS_PHY_L2_ULPSACTIVENOT_MASK : 0;
	state |= lane_num >= DSI_PHY_4LANE ?
			CTRL_0X108_PHY_STATUS_PHY_L3_ULPSACTIVENOT_MASK : 0;

	if (clk_type == DSI_PHY_NON_CONTINUOUS_CLK)
		state |= CTRL_0X108_PHY_STATUS_PHY_CLK_ULPSACTIVENOT_MASK;

	if (enter == DSI_ULPS_ENTER) {
		ret = DPU_READ_POLL_TIMEOUT(hw, CTRL_0X108_PHY_STATUS, value,
			!(value & state), 10, 10000);
		if (ret < 0) {
			ulps_state_check_fail = true;
			DSI_INFO("check enter ulps failed, value 0x%x, state 0x%x\n", value, state);
		}
	}

	if (enter == DSI_ULPS_EXIT) {
		ret = DPU_READ_POLL_TIMEOUT(hw, CTRL_0X108_PHY_STATUS, value,
			(value & state), 10, 10000);
		if (ret < 0) {
			ulps_state_check_fail = true;
			DSI_INFO("check exit ulps failed, value 0x%x, state 0x%x\n", value, state);
		}
	}

	if (ulps_state_check_fail)
		dsi_hw_ctrl_status_dump(hw, DSI_DUMP_ALL);

	return ret;
}

static uint32_t dpu_hw_dsi_ctrl_wr_fifo_full(struct dpu_hw_blk *hw)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0X020_CORE_STATUS);

	value = (value & CTRL_0X020_CORE_STATUS_CRI_WR_FIFOS_NOT_EMPTY_MASK) >>
		CTRL_0X020_CORE_STATUS_CRI_WR_FIFOS_NOT_EMPTY_SHIFT;

	return value;
}

static void dsi_hw_ctrl_version_info_get(struct dpu_hw_blk *hw)
{
	uint32_t version, core_id;

	version = DPU_REG_READ(hw, CTRL_0X004_VERSION);
	core_id = DPU_REG_READ(hw, CTRL_0X000_CORE_ID);

	DSI_DEBUG("MIPI DSI version is: 0x%08X, core id is: 0x%08X\n",
		version, core_id);
}

static void dsi_ctrl_power_up(struct dpu_hw_blk *hw, uint8_t pwr_up)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0X00C_PWR_UP);
	value = MERGE_MASK_BITS(value, pwr_up,
		CTRL_0X00C_PWR_UP_PWR_UP_SHIFT,
		CTRL_0X00C_PWR_UP_PWR_UP_MASK);
	DPU_REG_WRITE(hw, CTRL_0X00C_PWR_UP, value, DIRECT_WRITE);
}

static void dsi_hw_ctrl_sw_reset(struct dpu_hw_blk *hw, int reset)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0X010_SOFT_RESET);

	value = MERGE_MASK_BITS(value, reset,
		CTRL_0X010_SOFT_RESET_SYS_RSTN_SHIFT,
		CTRL_0X010_SOFT_RESET_SYS_RSTN_MASK);
	value = MERGE_MASK_BITS(value, reset,
		CTRL_0X010_SOFT_RESET_PHY_RSTN_SHIFT,
		CTRL_0X010_SOFT_RESET_PHY_RSTN_MASK);
	value = MERGE_MASK_BITS(value, reset,
		CTRL_0X010_SOFT_RESET_IPI_RSTN_SHIFT,
		CTRL_0X010_SOFT_RESET_IPI_RSTN_MASK);
	DPU_REG_WRITE(hw, CTRL_0X010_SOFT_RESET, value, DIRECT_WRITE);
}

static void __maybe_unused dpu_hw_dsi_phy_alternatecal(struct dpu_hw_blk *hw)
{
	uint32_t value;

	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_ALTERNATECAL_SHIFT;

	DPU_REG_WRITE(hw, CTRL_0X1C0_PRI_TX_CMD, value, DIRECT_WRITE);
}

static void dsi_hw_ctrl_phy_deskewcal(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	uint32_t value, hs_ui, sys_clk_ui, sys_clk_cycles;
	uint32_t t_skewcal_min, t_skewcal_max, t_skewcal;
	int ret;
	int timeout_us = 20000;

	/* dsi phy deskew function enable: phy hs speed >= 1.5Gbps */
	if (cfg->phy_parms.phy_hs_speed < DESKEW_RATE_1G5) {
		DSI_DEBUG("lane rate(%d) < 1.5G\n", cfg->phy_parms.phy_hs_speed);
		return;
	} else {
		DSI_INFO("deskew enable\n");
	}

	/* only dphy support phy deskew */
	if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_CPHY) {
		DSI_INFO("cphy no deskew required, phy: %d\n",
			cfg->phy_parms.phy_type);
		return;
	}

	hs_ui = DIV_ROUND_UP(1000000000, (cfg->phy_parms.phy_hs_speed / 1000));
	sys_clk_ui = DIV_ROUND_UP(1000000000, (cfg->phy_parms.sys_clk / 1000));

	/* T_skewcal Min: 2^15 hs_speed's ui, T_skewcal Max: 100us */
	t_skewcal_min = DIV_ROUND_UP(hs_ui * POWER_2_15, 1000);
	t_skewcal_max = DSI_DESKEW_MAX_100US;
	t_skewcal = t_skewcal_min + (t_skewcal_max - t_skewcal_min) / 2;

	sys_clk_cycles = DIV_ROUND_UP(t_skewcal * 1000, sys_clk_ui);

	DSI_DEBUG("hs_ui %u, skewcal_min %u, skewcal %u, cycles %u\n",
			hs_ui, t_skewcal_min, t_skewcal, sys_clk_cycles);

	ret = dsi_hw_ctrl_wait_pri_is_avail(hw);
	if (!ret)
		DSI_ERROR("dsi phy deskew wait pri vaild timeout\n");

	ret = dsi_hw_ctrl_mode_set(hw, IPI_COMMAND_MODE, timeout_us);
	if (ret < 0)
		DSI_ERROR("ctrl mode set failed, ret %d\n", ret);

	DPU_REG_WRITE(hw, CTRL_0X1C8_PRI_CAL_CTRL, sys_clk_cycles, DIRECT_WRITE);

	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_DESCKEWCAL_SHIFT;
	DPU_REG_WRITE(hw, CTRL_0X1C0_PRI_TX_CMD, value, DIRECT_WRITE);

	ret = dsi_hw_ctrl_wait_pri_is_avail(hw);
	if (!ret)
		DSI_WARN("dsi phy deskew failed, ret %d\n", ret);
	else
		DSI_INFO("dsi phy deskew success\n");
}

static void dsi_hw_ctrl_clk_rate_get(struct dpu_hw_blk *hw)
{
	uint32_t lp2hx, hs2lp, max_rd_t, esc_cmd_t, esc_byte_t, ipi_ratio, sys_ratio;

	lp2hx = DPU_REG_READ(hw, CTRL_0X110_PHY_LP2HX_AUTO);
	hs2lp = DPU_REG_READ(hw, CTRL_0X118_PHY_HS2LP_AUTO);
	max_rd_t = DPU_REG_READ(hw, CTRL_0X120_PHY_MAX_RD_T_AUTO);
	esc_cmd_t = DPU_REG_READ(hw, CTRL_0X128_PHY_ESC_CMD_T_AUTO);
	esc_byte_t = DPU_REG_READ(hw, CTRL_0X130_PHY_ESC_BYTE_T_AUTO);
	ipi_ratio = DPU_REG_READ(hw, CTRL_0X138_PHY_IPI_RATIO_AUTO);
	sys_ratio = DPU_REG_READ(hw, CTRL_0X140_PHY_SYS_RATIO_AUTO);

	DSI_DEBUG("LP2HX:%d, HS2LP:%d, MAX_RD_T:%d, ESC_CMD_T:%d, "
		"ESC_BYTE_T:%d, IPI_RATIO:%d, SYS_RATIO:%d\n",
		lp2hx, hs2lp, max_rd_t, esc_cmd_t,
		esc_byte_t, ipi_ratio, sys_ratio);
}

int dsi_hw_wait_ready(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	int ret = 0;
	int timeout_us = 50000;

	/* dsi phy de-skew calculate */
	dsi_hw_ctrl_phy_deskewcal(hw->ctrl_blk, cfg);

	if (cfg->prbs_en) {
		dsi_hw_sctrl_phy_pclk_en(hw->sctrl_blk, true);
		dsi_hw_phy_prbs_en(hw->phy_blk, cfg);
		DSI_INFO("dsi prbs enable\n");
		return 0;
	}

	if (cfg->auto_calc_en) {
		DSI_DEBUG("auto cal mode Enable! timeoutus %d\n", timeout_us);
		dsi_hw_ctrl_mode_set(hw->ctrl_blk, IPI_AUTO_CAL_MODE, timeout_us);

		/* switch from auto-cal mode to idle mode automatically */
		ret = dsi_hw_ctrl_mode_wait(hw->ctrl_blk, IPI_IDLE_MODE, timeout_us);
		if (ret) {
			DSI_ERROR("wait auto cal timeout!\n");
			dsi_hw_sctrl_debug(hw);
		}
	}

	dsi_hw_ctrl_clk_rate_get(hw->ctrl_blk);

	dsi_hw_ctrl_mode_set(hw->ctrl_blk, IPI_COMMAND_MODE, timeout_us);

	return ret;
}

void dpu_dsi_ctrl_hw_gen_tx_hdr(struct dpu_hw_blk *hw,
		struct cri_tx_hdr *hdr)
{
	uint32_t value = 0;

	dpu_hw_dsi_ctrl_wr_fifo_full(hw);

	/*
	 * Note:
	 * Use only the data types described in MIPI DSI-2 Specification.
	 * Do not use the CMD_HDR_LONG and CMD_HDR_RD filed of the CRI_TX_HDR
	 * register. Base on above reasons:
	 * cmd_hdr_rd must set to 0
	 * cmd_hdr_long must set to 0
	 */
	hdr->cmd_hdr_rd = 0;
	hdr->cmd_hdr_long = 0;

	value = MERGE_MASK_BITS(value, hdr->cmd_hdr_long,
		CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_LONG_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_LONG_MASK);
	value = MERGE_MASK_BITS(value, hdr->cmd_hdr_rd,
		CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_RD_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_RD_MASK);
	value = MERGE_MASK_BITS(value, hdr->cmd_tx_mode,
		CTRL_0X2C0_CRI_TX_HDR_CMD_TX_MODE_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_CMD_TX_MODE_MASK);
	value = MERGE_MASK_BITS(value, hdr->wc_msb,
		CTRL_0X2C0_CRI_TX_HDR_WC_MSB_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_WC_MSB_MASK);
	value = MERGE_MASK_BITS(value, hdr->wc_lsb,
		CTRL_0X2C0_CRI_TX_HDR_WC_LSB_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_WC_LSB_MASK);
	value = MERGE_MASK_BITS(value, hdr->virtual_channel,
		CTRL_0X2C0_CRI_TX_HDR_VIRTUAL_CHANNEL_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_VIRTUAL_CHANNEL_MASK);
	value = MERGE_MASK_BITS(value, hdr->data_type,
		CTRL_0X2C0_CRI_TX_HDR_DATA_TYPE_SHIFT,
		CTRL_0X2C0_CRI_TX_HDR_DATA_TYPE_MASK);

	DPU_REG_WRITE(hw, CTRL_0X2C0_CRI_TX_HDR, value, DIRECT_WRITE);
}

void dpu_dsi_ctrl_hw_gen_tx_pld(struct dpu_hw_blk *hw, uint32_t payload)
{
	DPU_REG_WRITE(hw, CTRL_0X2C4_CRI_TX_PLD, payload, DIRECT_WRITE);
}

uint32_t dpu_dsi_ctrl_hw_get_rx_hdr(struct dpu_hw_blk *hw,
		struct cri_rx_hdr *hdr)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0X2C8_CRI_RX_HDR);

	hdr->wc_msb = (value & CTRL_0X2C8_CRI_RX_HDR_WC_MSB_MASK) >>
		CTRL_0X2C8_CRI_RX_HDR_WC_MSB_SHIFT;

	hdr->wc_lsb = (value & CTRL_0X2C8_CRI_RX_HDR_WC_LSB_MASK) >>
		CTRL_0X2C8_CRI_RX_HDR_WC_LSB_SHIFT;

	hdr->virtual_channel =
		(value >> 6) & CTRL_0X2C8_CRI_RX_HDR_VIRTUAL_CHANNEL_MASK;
	hdr->data_type = (value) & CTRL_0X2C8_CRI_RX_HDR_DATA_TYPE_MASK;

	return value;
}

uint32_t dpu_dsi_ctrl_hw_get_rx_pld(struct dpu_hw_blk *hw)
{
	uint32_t payload;

	payload = DPU_REG_READ(hw, CTRL_0X2CC_CRI_RX_PLD);

	return payload;
}

static bool __maybe_unused dsi_packet_is_short(uint8_t type)
{
	switch (type) {
	case MIPI_DSI_V_SYNC_START:
	case MIPI_DSI_V_SYNC_END:
	case MIPI_DSI_H_SYNC_START:
	case MIPI_DSI_H_SYNC_END:
	case MIPI_DSI_COMPRESSION_MODE:
	case MIPI_DSI_END_OF_TRANSMISSION:
	case MIPI_DSI_COLOR_MODE_OFF:
	case MIPI_DSI_COLOR_MODE_ON:
	case MIPI_DSI_SHUTDOWN_PERIPHERAL:
	case MIPI_DSI_TURN_ON_PERIPHERAL:
	case MIPI_DSI_GENERIC_SHORT_WRITE_0_PARAM:
	case MIPI_DSI_GENERIC_SHORT_WRITE_1_PARAM:
	case MIPI_DSI_GENERIC_SHORT_WRITE_2_PARAM:
	case MIPI_DSI_GENERIC_READ_REQUEST_0_PARAM:
	case MIPI_DSI_GENERIC_READ_REQUEST_1_PARAM:
	case MIPI_DSI_GENERIC_READ_REQUEST_2_PARAM:
	case MIPI_DSI_DCS_SHORT_WRITE:
	case MIPI_DSI_DCS_SHORT_WRITE_PARAM:
	case MIPI_DSI_DCS_READ:
	case MIPI_DSI_EXECUTE_QUEUE:
	case MIPI_DSI_SET_MAXIMUM_RETURN_PACKET_SIZE:
		return true;
	}

	return false;
}

static bool __maybe_unused dsi_packet_is_long(uint8_t type)
{
	switch (type) {
	case MIPI_DSI_NULL_PACKET:
	case MIPI_DSI_BLANKING_PACKET:
	case MIPI_DSI_GENERIC_LONG_WRITE:
	case MIPI_DSI_DCS_LONG_WRITE:
	case MIPI_DSI_PICTURE_PARAMETER_SET:
	case MIPI_DSI_COMPRESSED_PIXEL_STREAM:
	case MIPI_DSI_LOOSELY_PACKED_PIXEL_STREAM_YCBCR20:
	case MIPI_DSI_PACKED_PIXEL_STREAM_YCBCR24:
	case MIPI_DSI_PACKED_PIXEL_STREAM_YCBCR16:
	case MIPI_DSI_PACKED_PIXEL_STREAM_30:
	case MIPI_DSI_PACKED_PIXEL_STREAM_36:
	case MIPI_DSI_PACKED_PIXEL_STREAM_YCBCR12:
	case MIPI_DSI_PACKED_PIXEL_STREAM_16:
	case MIPI_DSI_PACKED_PIXEL_STREAM_18:
	case MIPI_DSI_PIXEL_STREAM_3BYTE_18:
	case MIPI_DSI_PACKED_PIXEL_STREAM_24:
	case MIPI_DSI_RX_GENERIC_LONG_READ_RESPONSE:
		return true;
	}

	return false;
}

int dsi_hw_ctrl_send_pkt(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg)
{
	struct dpu_hw_blk *ctrl_blk;
	struct cri_tx_hdr hdr = {0};
	bool debug_flag = false;
	int pld_data_bytes;
	int len, ret = 0;
	const uint8_t *tx;
	uint32_t word;

	ctrl_blk = hw->ctrl_blk;
	pld_data_bytes = sizeof(uint32_t);

	/* do some minimum sanity checking */
	if (!dsi_packet_is_long(msg->type) && !dsi_packet_is_short(msg->type)) {
		DSI_ERROR("Please input correct type!, dt:%d\n", msg->type);
		return -1;
	}
	/* do virtual channel checking */
	if (msg->channel > 3) {
		DSI_ERROR("Please input correct vc!, vc:%d\n", msg->channel);
		return -1;
	}

	tx = msg->tx_buf;
	len = msg->tx_len;

	if (len > CRI_PLD_FIFO_MAX) {
		DSI_ERROR("Params length too large!, len:%zu\n", msg->tx_len);
		ret = -1;
	}
	/* Step 2: Write CRI TX Payload */
	if (dsi_packet_is_long(msg->type)) {
		while (len) {
			if (len < pld_data_bytes) {
				word = 0;
				memcpy(&word, tx, len);
				dpu_dsi_ctrl_hw_gen_tx_pld(ctrl_blk, word);
				len = 0;
			} else {
				memcpy(&word, tx, pld_data_bytes);
				dpu_dsi_ctrl_hw_gen_tx_pld(ctrl_blk, word);
				tx += pld_data_bytes;
				len -= pld_data_bytes;
			}
		}
	}

	hdr.virtual_channel = msg->channel;
	hdr.data_type = msg->type;

	if (dsi_packet_is_long(msg->type)) {
		hdr.wc_msb = (msg->tx_len >> 8) & 0xff;
		hdr.wc_lsb = (msg->tx_len >> 0) & 0xff;
	} else {
		hdr.wc_msb = (msg->tx_len > 1) ? tx[1] : 0;
		hdr.wc_lsb = (msg->tx_len > 0) ? tx[0] : 0;
	}

	if (msg->flags & MIPI_DSI_MSG_USE_LPM)
		hdr.cmd_tx_mode = CRI_SEND_BY_LP;
	else
		hdr.cmd_tx_mode = CRI_SEND_BY_HS;

	if(debug_flag)
		DSI_ERROR("cnt %zu, 0x%x, 0x%x, 0x%x, 0x%x\n",
			msg->tx_len, tx[0], tx[1], tx[2], tx[3]);

	dpu_dsi_ctrl_hw_gen_tx_hdr(ctrl_blk, &hdr);

	return ret;
}

int dsi_hw_ctrl_send_pkt_by_cmdlist(struct dsi_ctrl_hw_blk *hw,
		struct dsi_msg *msg)
{
#define DSI_SEND_PKT_REG_WRITE(hw, msg, offset, val) do { \
	if (msg->cmdlist_node_id) \
		DPU_REG_WRITE_WITH_NODE_ID(hw, msg->cmdlist_node_id, offset, val); \
	else \
		DPU_REPEAT_WRITE(hw, offset, val, CMDLIST_WRITE); \
	} while(0)

	struct dpu_hw_blk *ctrl_blk;
	struct cri_tx_hdr hdr;
	int pld_data_bytes;
	uint32_t word, header;
	const uint8_t *tx;
	int len;

	word = 0;
	header = 0;

	DSI_DEBUG("+\n");
	if (hw == NULL) {
		DSI_ERROR("hw is null! \n");
		return -1;
	}

	if (hw->dctrl_blk == NULL) {
		DSI_ERROR("hw->dctrl_blk is null! \n");
		return -1;
	}

	ctrl_blk = hw->dctrl_blk;

	/* do some minimum sanity checking */
	if (!dsi_packet_is_long(msg->type) && !dsi_packet_is_short(msg->type)) {
		DSI_WARN("incorrect type!, dt:%d\n", msg->type);
	}

	/* do virtual channel checking */
	if (msg->channel > 3) {
		DSI_ERROR("Please input correct vc!, vc:%d\n", msg->channel);
		return -1;
	}

	pld_data_bytes = sizeof(uint32_t);
	tx = msg->tx_buf;
	len = msg->tx_len;

	if (len > CRI_PLD_FIFO_MAX) {
		DSI_ERROR("Params length too large!, len:%zu\n", msg->tx_len);
		return -1;
	}

	if (msg->flags & MIPI_DSI_MSG_HOLD_COMMAND)
		DSI_SEND_PKT_REG_WRITE(ctrl_blk, msg, CTRL_0X2D0_RI_TX_CTRL, 0x1);

	if (dsi_packet_is_long(msg->type)) {
		while (len) {
			if (len < pld_data_bytes) {
				word = 0;
				memcpy(&word, tx, len);
				DSI_SEND_PKT_REG_WRITE(ctrl_blk, msg,
					CTRL_0X2C4_CRI_TX_PLD, word);
				len = 0;
			} else {
				memcpy(&word, tx, pld_data_bytes);
				DSI_SEND_PKT_REG_WRITE(ctrl_blk, msg,
					CTRL_0X2C4_CRI_TX_PLD, word);
				tx += pld_data_bytes;
				len -= pld_data_bytes;
			}
		}
	}

	hdr.virtual_channel = msg->channel;
	hdr.data_type = msg->type;
	hdr.cmd_hdr_rd = 0;
	hdr.cmd_hdr_long = 0;

	if (dsi_packet_is_long(msg->type)) {
		hdr.wc_msb = (msg->tx_len >> 8) & 0xff;
		hdr.wc_lsb = (msg->tx_len >> 0) & 0xff;
	} else {
		hdr.wc_msb = (msg->tx_len > 1) ? tx[1] : 0;
		hdr.wc_lsb = (msg->tx_len > 0) ? tx[0] : 0;
	}

	if (msg->flags & MIPI_DSI_MSG_USE_LPM)
		hdr.cmd_tx_mode = CRI_SEND_BY_LP;
	else
		hdr.cmd_tx_mode = CRI_SEND_BY_HS;

	header = (hdr.cmd_hdr_long <<
		CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_LONG_SHIFT) |
		(hdr.cmd_hdr_rd << CTRL_0X2C0_CRI_TX_HDR_CMD_HDR_RD_SHIFT) |
		(hdr.cmd_tx_mode << CTRL_0X2C0_CRI_TX_HDR_CMD_TX_MODE_SHIFT) |
		(hdr.wc_msb << CTRL_0X2C0_CRI_TX_HDR_WC_MSB_SHIFT) |
		(hdr.wc_lsb << CTRL_0X2C0_CRI_TX_HDR_WC_LSB_SHIFT) |
		(hdr.virtual_channel <<
		CTRL_0X2C0_CRI_TX_HDR_VIRTUAL_CHANNEL_SHIFT) |
		(hdr.data_type << CTRL_0X2C0_CRI_TX_HDR_DATA_TYPE_SHIFT);

		DSI_SEND_PKT_REG_WRITE(ctrl_blk, msg, CTRL_0X2C0_CRI_TX_HDR, header);

	if (msg->flags & MIPI_DSI_MSG_UNHOLD_COMMAND)
		DSI_SEND_PKT_REG_WRITE(ctrl_blk, msg,
			CTRL_0X2D0_RI_TX_CTRL, 0x0);

	DSI_DEBUG("-\n");
	return 0;

#undef DSI_SEND_PKT_REG_WRITE
}

int dsi_hw_ctrl_cmdlist_send(struct dsi_ctrl_hw_blk *hw, struct dsi_cmds *cmds)
{
	struct dsi_msg *msg;
	int hdr_count = 0;
	int pld_count = 0;
	int i = 0;
	int size;
	int ret = 0;

	size = cmds->count;

	DPU_REPEAT_WRITE(hw->dctrl_blk, CTRL_0X2D0_RI_TX_CTRL,
		0x1, CMDLIST_WRITE);

	for (i = 0; i < cmds->count; i++) {
		msg = cmds[i].msg;
		ret = dsi_hw_ctrl_send_pkt_by_cmdlist(hw, msg);
		hdr_count = 0;
		pld_count = 0;
	}

	DPU_REPEAT_WRITE(hw->dctrl_blk, CTRL_0X2D0_RI_TX_CTRL,
		0x0, CMDLIST_WRITE);

	return ret;
}

int dsi_hw_ctrl_read_pkt_pre_tx(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg)
{
	struct cri_tx_hdr tx_hdr = {0};
	int tx_len;
	const uint8_t *tx;

	/* do some minimum sanity checking */
	if (!dsi_packet_is_long(msg->type) && !dsi_packet_is_short(msg->type)) {
		DSI_ERROR("Please input correct type!, dt:%d\n", msg->type);
		return -1;
	}
	/* do virtual channel checking */
	if (msg->channel > 3) {
		DSI_ERROR("Please input correct vc!, vc:%d\n", msg->channel);
		return -1;
	}

	tx = msg->tx_buf;
	tx_len = msg->tx_len;
	tx_hdr.virtual_channel = msg->channel;
	if (msg->flags & MIPI_DSI_MSG_USE_LPM)
		tx_hdr.cmd_tx_mode = CRI_SEND_BY_LP;
	else
		tx_hdr.cmd_tx_mode = CRI_SEND_BY_HS;

	tx_hdr.data_type = MIPI_DSI_SET_MAXIMUM_RETURN_PACKET_SIZE;
	tx_hdr.wc_msb = (msg->rx_len >> 8) & 0xff;
	tx_hdr.wc_lsb = (msg->rx_len >> 0) & 0xff;
	dpu_dsi_ctrl_hw_gen_tx_hdr(hw->ctrl_blk, &tx_hdr);

	tx_hdr.data_type = msg->type;
	tx_hdr.wc_msb = 0;
	tx_hdr.wc_lsb = ((uint8_t *)msg->tx_buf)[0];
	dpu_dsi_ctrl_hw_gen_tx_hdr(hw->ctrl_blk, &tx_hdr);

	return 0;
}

static void dsi_ctrl_cri_int_parse(struct dpu_hw_blk *hw)
{
	uint32_t value;

	value = DPU_REG_READ(hw, CTRL_0x434_INT_ST_CRI);
	DPU_INFO("cri int status: 0x%x\n", value);

	for (int i = 0; i < 21; i++) {
		if (value & BIT(0))
				DSI_WARN("cri err due to timing exceed error\n");

		if (value & BIT(1))
				DSI_WARN("cri err due to header invalid data type\n");

		if (value & BIT(2))
				DSI_WARN("cri err due to header invalid virtual channel\n");

		if (value & BIT(3))
				DSI_WARN("cri err due to packet with an invalid length\n");

		if (value & BIT(4))
				DSI_WARN("cri err due to header with single ECC error\n");

		if (value & BIT(5))
				DSI_WARN("cri err due to header with multiple ECC error\n");

		if (value & BIT(6))
				DSI_WARN("cri err due to long packet payload with CRC error.\n");

		if (value & BIT(16))
				DSI_WARN("cri err due to command read payload fifo is full\n");

		if (value & BIT(17))
				DSI_WARN("cri err due to command read payload fifo is empty\n");

		if (value & BIT(18))
				DSI_WARN("cri err due to command write payload fifo is full\n");

		if (value & BIT(19))
				DSI_WARN("cri err due to command write payload fifo is empty\n");

		if (value & BIT(20))
				DSI_WARN("cri err due to command write header fifo is full\n");

		if (value & BIT(21))
				DSI_WARN("cri err due to command write header fifo is empty\n");
	}
}

int dsi_hw_ctrl_read_pkt_cmd(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg, uint32_t wait_timeout)
{
	struct cri_rx_hdr rx_hdr;
	bool debug_flag = 0;
	int rx_len;
	uint32_t word, header;
	uint8_t data_type = 0;
	int i = 0;
	uint8_t *rx;

	/* do some minimum sanity checking */
	if (!dsi_packet_is_long(msg->type) && !dsi_packet_is_short(msg->type)) {
		DSI_ERROR("Please input correct type!, dt:%d\n", msg->type);
		return -1;
	}
	/* do virtual channel checking */
	if (msg->channel > 3) {
		DSI_ERROR("Please input correct vc!, vc:%d\n", msg->channel);
		return -1;
	}

	if(dsi_hw_ctrl_cri_rd_data_avail(hw, wait_timeout)) {
		header = dpu_dsi_ctrl_hw_get_rx_hdr(hw->ctrl_blk, &rx_hdr);
		data_type = header & CRI_RX_DATA_TYPE;
		rx_len = msg->rx_len;
		if (debug_flag == 1)
			DSI_INFO("dt 0x%x, len 0x%x, lsb 0x%x, msb 0x%x\n",
				data_type, rx_len,
				rx_hdr.wc_lsb, rx_hdr.wc_msb);

		/* short pkt format WC_LSB and WC_MSB: Data 0 and Data 1 */
		((uint8_t *)msg->rx_buf)[0] = rx_hdr.wc_lsb;
		((uint8_t *)msg->rx_buf)[1] = rx_hdr.wc_msb;

		if (dsi_packet_is_short(data_type))
			return 0;

		rx = &((uint8_t *)msg->rx_buf)[0];

		for(i = 0; i< DIV_ROUND_UP(rx_len, 4); i++){
			if (dsi_hw_ctrl_cri_rd_data_avail(hw, wait_timeout)) {
				word = dpu_dsi_ctrl_hw_get_rx_pld(hw->ctrl_blk);
				memcpy(rx, &word, 4);
				rx += 4;
			} else {
				word = dpu_dsi_ctrl_hw_get_rx_pld(hw->ctrl_blk);
			}
		}
	} else {
		/* parse cmd send error reason */
		dsi_ctrl_cri_int_parse(hw->ctrl_blk);
		header = dpu_dsi_ctrl_hw_get_rx_hdr(hw->ctrl_blk, &rx_hdr);
		rx_len = msg->rx_len;
		DSI_ERROR("hdr 0x%x, dt 0x%x, len 0x%x, lsb 0x%x, msb 0x%x\n",
			header, data_type, rx_len, rx_hdr.wc_lsb, rx_hdr.wc_msb);
		return -EAGAIN;
	}

	return 0;
}

static int dsi_hw_ctrl_read_pkt_video(struct dsi_ctrl_hw_blk *hw,
		struct dsi_msg *msg, int timeout_us)
{
	int video_timeout_us = 40000;
	int ret;

	ret = dsi_hw_ctrl_read_pkt_cmd(hw, msg, video_timeout_us);
	if (ret)
		DSI_ERROR("failed to read pkt\n");

	return ret;
}

int dsi_hw_ctrl_read_pkt(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg, uint32_t timeout)
{
	uint32_t mode;
	int ret;

	mode = DPU_REG_READ(hw->ctrl_blk, CTRL_0X01C_MODE_STATUS);

	if (mode == IPI_VIDEO_MODE) {
		ret = dsi_hw_ctrl_read_pkt_video(hw, msg, timeout);
		if (ret)
			DSI_ERROR("failed to read pkt in video mode\n");
	} else {
		ret = dsi_hw_ctrl_read_pkt_cmd(hw, msg, timeout);
		if (ret)
			DSI_ERROR("failed to read pkt in cmd mode\n");
	}

	return ret;
}

int dsi_hw_ctrl_partial_update(struct dsi_ctrl_hw_blk *hw,
	struct partial_parms *cfg)
{
	struct dpu_hw_blk *ctrl_blk;
	uint32_t pld, hdr,xs, xe, ys, ye;

	ctrl_blk = hw->ctrl_blk;

	hdr = 0x21000539;
	xs = cfg->xs;
	xe = cfg->xs + cfg->width;
	ys = cfg->ys;
	ye = cfg->ys + cfg->height;

	pld = MIPI_DCS_SET_COLUMN_ADDRESS | ((xs >> 8) << 8) |
		((xs & 0xFF) << 16) | ((xe >> 8) << 24);
	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C4_CRI_TX_PLD, pld, DIRECT_WRITE);

	pld = xe & 0xFF;
	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C4_CRI_TX_PLD, pld, DIRECT_WRITE);

	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C0_CRI_TX_HDR, hdr, DIRECT_WRITE);

	pld = MIPI_DCS_SET_PAGE_ADDRESS | ((ys >> 8) << 8) |
		((ys & 0xFF) << 16) | ((ye >> 8) << 24);
	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C4_CRI_TX_PLD, pld, DIRECT_WRITE);

	pld = ye & 0xFF;
	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C4_CRI_TX_PLD, pld, DIRECT_WRITE);

	DPU_REG_WRITE(ctrl_blk, CTRL_0X2C0_CRI_TX_HDR, hdr, DIRECT_WRITE);

	return 0;
}

static int dsi_hw_ctrl_init(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	uint32_t state;

	dsi_hw_ctrl_version_info_get(hw);

	state = dsi_hw_ctrl_mode_get(hw);
	if (state == IPI_IDLE_MODE)
		DSI_DEBUG("DSI ctroller is power up, state: %d\n", state);
	else
		DSI_WARN("DSI ctroller has been powered up, state: %d\n", state);

	dsi_hw_ctrl_manual_mode_en(hw, cfg->manual_mode_en);

	dsi_hw_ctrl_phy_cfg(hw, cfg);

	dsi_hw_ctrl_phy_lptx_clk_cfg(hw, cfg);

	dsi_hw_ctrl_general_cfg(hw, cfg);

	if (cfg->manual_mode_en == DSI_IPI_MANUAL_MODE)
		dsi_hw_ctrl_ipi_man_cfg(hw, cfg);

	dsi_hw_ctrl_irq_cfg(hw);

	return 0;
}

static __maybe_unused void dsi_hw_ctrl_cfg_dump(struct dsi_ctrl_cfg *ctrl_cfg)
{
	if (!ctrl_cfg) {
		DSI_ERROR("invalid parameters\n");
		return;
	}

	DSI_DEBUG("+\n");

	DSI_DEBUG("ipi_clk_from_phy: %d\n", ctrl_cfg->ipi_clk_from_phy);
	DSI_DEBUG("lp_ctrl: auto_gate_bypass=%d, phy_pclk_ctrl=%d, doze_ctrl=%d\n",
		ctrl_cfg->lp_ctrl.auto_gate_bypass,
		ctrl_cfg->lp_ctrl.phy_pclk_ctrl,
		ctrl_cfg->lp_ctrl.doze_ctrl);

	DSI_DEBUG("ctrl_mode: %d, pixel_format: %d, video_mode_type: %d\n",
			ctrl_cfg->ctrl_mode, ctrl_cfg->pixel_fomat, ctrl_cfg->video_mode_type);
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

	DSI_DEBUG("phy_parms.phy_sel: %d, phy_type: %d, ppi_width: %d, lanes_num: %d, clk_type: %d\n",
			ctrl_cfg->phy_parms.phy_sel, ctrl_cfg->phy_parms.phy_type,
			ctrl_cfg->phy_parms.ppi_width, ctrl_cfg->phy_parms.lanes_num,
			ctrl_cfg->phy_parms.clk_type);

	DSI_DEBUG("phy_parms.phy_amplitude: %d, phy_oa_setr: %d, phy_eqa: %d, phy_eqb: %d\n",
		ctrl_cfg->phy_parms.phy_amplitude, ctrl_cfg->phy_parms.phy_oa_setr,
		ctrl_cfg->phy_parms.phy_eqa, ctrl_cfg->phy_parms.phy_eqb);

	DSI_DEBUG("ipi_clk: %d, ipi_clk_div: %d, sys_clk: %d, phy_lp_speed: %d, phy_hs_speed: %d\n",
			ctrl_cfg->ipi_clk, ctrl_cfg->ipi_clk_div, ctrl_cfg->phy_parms.sys_clk,
			ctrl_cfg->phy_parms.phy_lp_speed, ctrl_cfg->phy_parms.phy_hs_speed);

	DSI_DEBUG("-\n");
}

int dsi_hw_init(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	struct dpu_hw_blk *phy_blk;
	struct dpu_hw_blk *ctrl_blk;
	struct dpu_hw_blk *sctrl_blk;
	struct dpu_hw_blk *sctrl_top_blk;

	phy_blk = hw->phy_blk;
	ctrl_blk = hw->ctrl_blk;
	sctrl_blk = hw->sctrl_blk;
	sctrl_top_blk = hw->sctrl_top_blk;

	DSI_DEBUG("+, blk_id %d\n", sctrl_top_blk->blk_id);

	// dsi_hw_ctrl_cfg_dump(cfg);

	g_phy_select_type = cfg->phy_parms.phy_sel;

	dsi_hw_sctrl_top_init(sctrl_top_blk, cfg);

	dsi_hw_ctrl_init(ctrl_blk, cfg);

	dsi_hw_sctrl_init_phy_pre(sctrl_blk, cfg);

	dsi_hw_sctrl_top_phy_preset(sctrl_top_blk);

	dsi_hw_phy_init(phy_blk, cfg);

	dsi_hw_sctrl_top_phy_reset(sctrl_top_blk);

	if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC)
		dsi_hw_sctrl_wait_phy_ready(sctrl_blk, &cfg->phy_parms);

	dsi_hw_sctrl_init_phy(sctrl_blk, cfg);

	dsi_hw_sctrl_ohsync_set(sctrl_blk, &cfg->ohsync);

	dsi_ctrl_power_up(ctrl_blk, 1);

	if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC) {
		dsi_hw_sctrl_phy_pclk_en(sctrl_blk, false);

		if (cfg->clk_measure)
			dsi_hw_clk_debug(sctrl_blk);
	}

	DSI_DEBUG("-, blk_id %d\n", sctrl_top_blk->blk_id);

	return 0;
}

int dsi_hw_ctrl_init_phy(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	struct dpu_hw_blk *sctrl_blk;

	sctrl_blk = hw->sctrl_blk;

	dsi_hw_sctrl_init_phy(sctrl_blk, cfg);
	return 0;
}

void dsi_hw_ctrl_deinit(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	struct dpu_hw_blk *sctrl_top_blk;

	sctrl_top_blk = hw->sctrl_top_blk;

	dsi_hw_sctrl_phy_reset(sctrl_top_blk, cfg);
}

static int dsi_ulps_enter(struct dsi_ctrl_hw_blk *hw)
{
	struct dpu_hw_blk *ctrl_blk, *sctrl_blk;
	uint32_t value, state, clk_type;
	enum dsi_phy_lane lane_num;
	int ret;

	ctrl_blk = hw->ctrl_blk;
	sctrl_blk = hw->sctrl_blk;

	/* prevent entering ulps too quickly after exiting deep lp11 */
	ret = dsi_hw_sctrl_deep_lp11_check(sctrl_blk, false);
	if (ret < 0) {
		DSI_ERROR("deep lp11 check failed, ret = %d\n", ret);
		dsi_hw_ctrl_status_dump(ctrl_blk, DSI_DUMP_BASIC);
		dsi_hw_sctrl_debug(hw);
		return -1;
	}

	/* wait for pri_busy to 0 */
	ret = DPU_READ_POLL_TIMEOUT(ctrl_blk, CTRL_0X020_CORE_STATUS, value,
			!(value & CTRL_0X020_CORE_STATUS_PRI_BUSY_MASK), 10, 25000);
	if (ret < 0) {
		DSI_ERROR("dsi wait pri vaild timeout, value 0x%x\n", value);
		return -1;
	}

	/* request to enter ulps */
	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_ULPS_ENTRY_SHIFT;
	DPU_REG_WRITE(ctrl_blk, CTRL_0X1C0_PRI_TX_CMD, value, DIRECT_WRITE);

	/* check if enter ulps state */
	lane_num = dsi_ctrl_get_lane_number(ctrl_blk);
	state = DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT0_MASK;
	state |= lane_num >= DSI_PHY_2LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT1_MASK : 0;
	state |= lane_num >= DSI_PHY_3LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT2_MASK : 0;
	state |= lane_num >= DSI_PHY_4LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT3_MASK : 0;

	clk_type = dsi_ctrl_get_clk_mode(ctrl_blk);
	if (clk_type == DSI_PHY_NON_CONTINUOUS_CLK)
		state |= DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT_DCK_MASK;

	ret = DPU_READ_POLL_TIMEOUT(sctrl_blk, DSI_WRAP_SCTRL_PHY_STATUS_1, value,
			!(value & state), 10, 10000);
	if (ret < 0) {
		DSI_INFO("lane enter ulps failed, value 0x%x, state 0x%x\n", value, state);
		return -1;
	}

	return 0;
}

static void dsi_ulps_enter_with_cmdlist(struct dsi_ctrl_hw_blk *hw, int64_t node_id)
{
	struct dpu_hw_blk *ctrl_blk;
	uint32_t value;

	ctrl_blk = hw->dctrl_blk;

	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_ULPS_ENTRY_SHIFT;
	DPU_REG_WRITE_WITH_NODE_ID(ctrl_blk, node_id, CTRL_0X1C0_PRI_TX_CMD, value);
}

 int dsi_ulps_exit(struct dsi_ctrl_hw_blk *hw)
{
	struct dpu_hw_blk *ctrl_blk, *phy_blk, *sctrl_blk;
	uint32_t value, state, clk_type;
	enum dsi_phy_lane lane_num;
	int ret;

	ctrl_blk = hw->ctrl_blk;
	phy_blk = hw->phy_blk;
	sctrl_blk = hw->sctrl_blk;

	if (g_phy_select_type == SNPS_CDPHY_ASIC) {
		/* ensure the PHY has entered hibernate state */
		state = DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK |
				DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK;
		ret = DPU_READ_POLL_TIMEOUT(sctrl_blk, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
				!(value & state), 10, 10000);
		if (ret < 0) {
			DSI_INFO("exit ulps failed 0x%x\n", value);
			return -1;
		}

		/* phy exits hibernate */
		dsi_hw_sctrl_phy_pclk_en(sctrl_blk, true);
		dsi_hw_phy_hibernate_exit(phy_blk);
		dsi_hw_sctrl_phy_pclk_en(sctrl_blk, false);

		/* Ensure the PHY has exited hibernate state */
		state = DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK |
				DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK;
		ret = DPU_READ_POLL_TIMEOUT(sctrl_blk, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
				((value & state) == state), 10, 10000);
		if (ret < 0) {
			DSI_INFO("exit ulps failed 0x%x.\n", value);
			return -1;
		}
	}

	/* wait pri not busy */
	ret = DPU_READ_POLL_TIMEOUT(ctrl_blk, CTRL_0X020_CORE_STATUS, value,
			!(value & CTRL_0X020_CORE_STATUS_PRI_BUSY_MASK), 10, 25000);
	if (ret < 0) {
		DSI_ERROR("wait pri avail timeout, core 0x:%x\n", value);
		return -1;
	}

	/* exit ulps */
	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_ULPS_EXIT_SHIFT;
	DPU_REG_WRITE(ctrl_blk, CTRL_0X1C0_PRI_TX_CMD, value, DIRECT_WRITE);

	/* check if lanes exit ulps,
	 * stop states need to be 1, ulps states need to be 1 */
	lane_num = dsi_ctrl_get_lane_number(ctrl_blk);
	state = DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE0_MASK;
	state |= lane_num >= DSI_PHY_2LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE1_MASK : 0;
	state |= lane_num >= DSI_PHY_3LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE2_MASK : 0;
	state |= lane_num >= DSI_PHY_4LANE ?
			DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE3_MASK : 0;

	clk_type = dsi_ctrl_get_clk_mode(ctrl_blk);
	if (clk_type == DSI_PHY_NON_CONTINUOUS_CLK)
		state |= DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE_DCK_MASK;

	ret = DPU_READ_POLL_TIMEOUT(sctrl_blk, DSI_WRAP_SCTRL_PHY_STATUS_1, value,
			(value & state), 10, 10000);
	if (ret < 0) {
		DSI_INFO("exit ulps failed, excepted 0x%x but 0x%x\n", state, value);
		return -1;
	}

	return 0;
}

static void dsi_ulps_exit_with_cmdlist(struct dsi_ctrl_hw_blk *hw, int64_t node_id)
{
	struct dpu_hw_blk *ctrl_blk, *dpu_phy_blk;
	uint32_t value;

	ctrl_blk = hw->dctrl_blk;
	dpu_phy_blk = hw->dpu_phy_blk;

	if (!dsi_hw_sctrl_phy_pclk_check(hw->sctrl_blk)) {
		DSI_ERROR("phy pclk disabled, unsupported to exit ulps by cmdlist\n");
		return;
	}

	/* phy exits hibernate */
	dsi_hw_phy_hibernate_exit_with_cmdlist(dpu_phy_blk, node_id);

	value = 1 << CTRL_0X1C0_PRI_TX_CMD_PHY_ULPS_EXIT_SHIFT;
	DPU_REG_WRITE_WITH_NODE_ID(ctrl_blk, node_id, CTRL_0X1C0_PRI_TX_CMD, value);
}

int dsi_hw_ctrl_ulps_enter(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	int ret = 0;

	if ((cfg->cmdlist_flag != CMDLIST_WRITE) &&
		(cfg->cmdlist_flag != DIRECT_WRITE)) {
		DSI_ERROR("cmdlist flag error, %d\n", cfg->cmdlist_flag);
		return -1;
	}

	if (cfg->cmdlist_flag == DIRECT_WRITE)
		ret = dsi_ulps_enter(hw);
	else
		dsi_ulps_enter_with_cmdlist(hw, cfg->cmdlist_node_id);

	return ret;
}

int dsi_hw_ctrl_ulps_exit(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	int ret = 0;

	if ((cfg->cmdlist_flag != CMDLIST_WRITE) &&
		(cfg->cmdlist_flag != DIRECT_WRITE)) {
		DSI_ERROR("cmdlist flag error, %d\n", cfg->cmdlist_flag);
		return -1;
	}

	if (cfg->cmdlist_flag == DIRECT_WRITE)
		ret = dsi_ulps_exit(hw);
	else
		dsi_ulps_exit_with_cmdlist(hw, cfg->cmdlist_node_id);

	return ret;
}

int dsi_hw_debug(struct dsi_ctrl_hw_blk *hw,
		enum dsi_debug type, uint8_t parm_cnt, uint8_t *parm)
{
	int ret = 0;

	switch (type) {
	case DSI_SET_PHY_AMPLITUDE:
		break;
	case DSI_SET_PHY_EQ:
		break;
	case DSI_GET_PHY_EQ_PARMS:
		ret = dsi_hw_phy_get_eq_parms(hw->phy_blk);
		break;
	default:
		DSI_ERROR("unsupported debug function, type %d\n", type);
		ret = -1;
		break;
	}

	return ret;
}

int dsi_hw_ctrl_enable(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	int timeout_us = 25000;

	DSI_DEBUG("+, blk_id %d\n", hw->sctrl_top_blk->blk_id);

	if (cfg->tear.auto_tear_bta_en) {
		DPU_REG_WRITE(hw->ctrl_blk, CTRL_0X214_DSI_TEAR_EFFECT_CFG, 0x0, DIRECT_WRITE);
	}

	if(cfg->vg_en)
		dsi_hw_sctrl_vg_en(hw->sctrl_blk, cfg);

	if (cfg->ctrl_mode == DSI_VIDEO_MODE)
		dsi_hw_ctrl_mode_set(hw->ctrl_blk, IPI_VIDEO_MODE, timeout_us);
	else
		dsi_hw_ctrl_mode_set(hw->ctrl_blk, IPI_DATA_STREAM_MODE, timeout_us);

	DSI_DEBUG("set dsi mode to mode %d\n", cfg->ctrl_mode);
	DSI_DEBUG("-, blk_id %d\n", hw->sctrl_top_blk->blk_id);

	return 0;
}

int dsi_hw_ctrl_disable(struct dsi_ctrl_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	struct dpu_hw_blk *ctrl_blk;

	ctrl_blk = hw->ctrl_blk;

	/* DSI ctrl power off */
	dsi_ctrl_power_up(ctrl_blk, 0);

	return 0;
}

void dsi_hw_ctrl_reset(struct dsi_ctrl_hw_blk *hw)
{
	struct dpu_hw_blk *ctrl_blk;

	ctrl_blk = hw->ctrl_blk;

	dsi_hw_ctrl_sw_reset(ctrl_blk, 0);

	DPU_USLEEP(1000);

	dsi_hw_ctrl_sw_reset(ctrl_blk, 1);
	DPU_USLEEP(2000);
}

int dsi_hw_ctrl_deep_lp11_ctrl(struct dsi_ctrl_hw_blk *hw, bool enter)
{
	struct dpu_hw_blk *sctrl_blk, *phy_blk;
	int ret = 0;

	phy_blk = hw->phy_blk;
	sctrl_blk = hw->sctrl_blk;

	dsi_hw_sctrl_phy_pclk_en(sctrl_blk, true);
	dsi_hw_phy_deep_lp11_ctrl(phy_blk, enter);
	dsi_hw_sctrl_phy_pclk_en(sctrl_blk, false);

	ret = dsi_hw_sctrl_deep_lp11_check(sctrl_blk, enter);

	return ret;
}

int dsi_hw_ctrl_deep_lp11_status(struct dsi_ctrl_hw_blk *hw)
{
	struct dpu_hw_blk *sctrl_blk;
	int ret = 0;

	sctrl_blk = hw->sctrl_blk;

	ret = dsi_hw_sctrl_deep_lp11_status(sctrl_blk);

	return ret;
}

void dsi_hw_ctrl_dyn_freq_wait_ready(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	enum ipi_mode_ctrl mode;
	int ret;
	int timeout_us = 25000;

	if (cfg->ctrl_mode == DSI_VIDEO_MODE)
		mode = IPI_VIDEO_MODE;
	else
		mode = IPI_DATA_STREAM_MODE;

	/* dsi phy de-skew calculate */
	dsi_hw_ctrl_phy_deskewcal(hw, cfg);

	if (cfg->auto_calc_en) {
		DSI_DEBUG("auto cal mode Enable!\n");
		dsi_hw_ctrl_mode_set(hw, IPI_AUTO_CAL_MODE, timeout_us);

		/* check dsi is in auto-calculate mode */
		ret = dsi_hw_ctrl_mode_wait(hw, IPI_IDLE_MODE, timeout_us);
		if (ret)
			DSI_ERROR("wait auto cal timeout!\n");
	}

	dsi_hw_ctrl_clk_rate_get(hw);

	/* set vide mode or command mode */
	if (cfg->ctrl_mode == DSI_VIDEO_MODE)
		dsi_hw_ctrl_mode_set(hw, IPI_COMMAND_MODE, timeout_us);
	else
		dsi_hw_ctrl_mode_set(hw, IPI_DATA_STREAM_MODE, timeout_us);
}

int dsi_hw_ctrl_mipi_freq_update(struct dsi_ctrl_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	struct dpu_hw_blk *sctrl_blk;
	struct dpu_hw_blk *ctrl_blk;
	struct dpu_hw_blk *phy_blk;
	int ret = 0;

	phy_blk = hw->phy_blk;
	ctrl_blk = hw->ctrl_blk;
	sctrl_blk = hw->sctrl_blk;

	if (cfg->phy_parms.phy_sel != SNPS_CDPHY_ASIC) {
		DSI_ERROR("unsupported phy type %d\n", cfg->phy_parms.phy_sel);
		return -EINVAL;
	}

	dsi_hw_sctrl_phy_pclk_en(sctrl_blk, true);

	/* 1. phy is in trasmission state
	 * note, all state can enter mipi frequency hopping,
	 * no need to check ctrl state
	 */

	/* 2. set pll_fracn_cfg_update_en */
	dsi_hw_sctrl_pll_fracn_cfg_update_enable(sctrl_blk, false);

	/* 3. set dphy common register */
	dsi_hw_phy_mipi_dphy_init(phy_blk, 0, false);

	/* 4. update pll ssc static configuration and hs-tx */
	dsi_hw_sctrl_dyn_mipi_phy_pll_config(sctrl_blk, cfg);

	/* 4.a update dphy register */
	dsi_hw_phy_mipi_freq_update(phy_blk, cfg);

	/* 5. set the phy to inactive mode, ulps or deep-lp11 */
	if (!dsi_hw_check_ulps_state(hw, true)) {
		if (!dsi_hw_sctrl_deep_lp11_check(ctrl_blk, true)) {
			ret = dsi_ulps_enter(hw);
			if (ret)
				DSI_WARN("enter ulps timeout, ret = %d\n", ret);
		}
	}

	/* 6. set pll_clksel */
	dsi_hw_sctrl_pll_clk_sel(sctrl_blk, false);

	/* 7. disable lp-dco clock */
	dsi_hw_phy_lp_dco_clk_dyn_gating_enable(phy_blk, false);
	/* 8. disable phy pll */
	dsi_hw_phy_pll_enable(phy_blk, false);
	/* 9. disable clear ssc logic */
	dsi_hw_phy_ssc_reset(phy_blk, false);

	/* 10. set pll_fracn_cfg_update_en */
	dsi_hw_sctrl_pll_fracn_cfg_update_enable(sctrl_blk, true);

	/* 11. wait for pll to unlock
	 * If step 5 is successful and you enter ulps or lp11,
	 * then it is unlock. Nothing to do
	 */

	/* 12.a/12.b set phy register */
	dsi_hw_phy_mipi_dphy_init(phy_blk, 0, true);

	/* 13. enable lp-dco clock */
	dsi_hw_phy_lp_dco_clk_dyn_gating_enable(phy_blk, true);
	/* 14. enable clear ssc logic */
	dsi_hw_phy_ssc_reset(phy_blk, true);
	/* 15. enable phy pll */
	dsi_hw_phy_pll_enable(phy_blk, true);

	/* exit ulps or deep lp11*/
	if (dsi_hw_check_ulps_state(hw, true)) {
		ret = dsi_ulps_exit(hw);
		if (ret)
			DSI_WARN("exit ulps timeout, ret = %d\n", ret);
	} else if (dsi_hw_sctrl_deep_lp11_check(ctrl_blk, true)) {
		dsi_hw_ctrl_deep_lp11_ctrl(hw, false);
	}

	/* 16. wait for pll to lock */
	dsi_hw_sctrl_dyn_freq_wait_pll_lock(sctrl_blk);

	/* 17. set pll_clksel */
	dsi_hw_sctrl_pll_clk_sel(sctrl_blk, true);

	/* 18. set pll_fracn_cfg_update_en */
	dsi_hw_sctrl_pll_fracn_cfg_update_enable(sctrl_blk, false);

	if (cfg->clk_measure)
		dsi_hw_clk_debug(sctrl_blk);

	dsi_hw_sctrl_phy_pclk_en(sctrl_blk, false);

	return 0;
}

int dsi_hw_ctrl_tx_ctrl(struct dsi_ctrl_hw_blk *hw, uint8_t cri_mode, uint8_t cri_hold)
{
	struct dpu_hw_blk *ctrl_blk;
	uint32_t value = 0;

	ctrl_blk = hw->ctrl_blk;

	value = MERGE_MASK_BITS(value, cri_hold, CTRL_0X2D0_RI_TX_CTRL_CRI_HOLD_SHIFT, CTRL_0X2D0_RI_TX_CTRL_CRI_HOLD_MASK);
	value = MERGE_MASK_BITS(value, cri_mode, CTRL_0X2D0_RI_TX_CTRL_CRI_MODE_SHIFT, CTRL_0X2D0_RI_TX_CTRL_CRI_MODE_MASK);
	DPU_REG_WRITE(ctrl_blk, CTRL_0X2D0_RI_TX_CTRL, value, DIRECT_WRITE);
	return 0;
}

void dsi_hw_ctrl_perf_get(struct dsi_ctrl_perf *ctrl_perf)
{
	ctrl_perf->cri_wr_header_depth = CRI_WR_HEADER_DEPTH;
	ctrl_perf->cri_wr_payload_depth = CRI_WR_PAYLOAD_DEPTH;
	ctrl_perf->cri_wr_payload_width = CRI_WR_PAYLOAD_WIDTH;
	ctrl_perf->cri_rd_payload_depth = CRI_RD_PAYLOAD_DEPTH;
	ctrl_perf->cri_rd_payload_width = CRI_RD_PAYLOAD_WIDTH;
	ctrl_perf->cri_max_rt_pkt_sz = CRI_MAX_RT_PKT_SIZE;
}
