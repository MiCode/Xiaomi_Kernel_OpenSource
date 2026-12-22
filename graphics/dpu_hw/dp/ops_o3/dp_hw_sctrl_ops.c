// SPDX-License-Identifier: GPL-2.0-only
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

#include "dp_hw_sctrl_ops.h"
#include "dpu_hw_common.h"

#define PCLK_CHANGE_OK_CHECK_DELAY_US                        100
#define PCLK_CHANGE_OK_CHECK_TIMEOUT_US                      1000000
#define PHY_STATUS_CHECK_DELAY_US                            10
#define PHY_STATUS_CHECK_TIMEOUT_US                          10000

enum dp_combo_mode g_combo_mode = DP_COMBO_MODE_DP4;
enum dp_orientation g_orientation = DP_ORIENTATION_OBSERVE;

void dp_hw_sctrl_set_g_combo_mode(enum dp_combo_mode combo_mode)
{
	if (combo_mode != DP_COMBO_MODE_DP4 && combo_mode != DP_COMBO_MODE_DP2) {
		DP_ERROR("invalid dp combo mode (%d)\n", combo_mode);
		return;
	}

	g_combo_mode = combo_mode;
}

void dp_hw_sctrl_set_g_orientation(enum dp_orientation orientation)
{
	if (orientation != DP_ORIENTATION_OBSERVE && orientation != DP_ORIENTATION_RESERVE) {
		DP_ERROR("invalid dp orientation (%d)\n", orientation);
		return;
	}

	g_orientation = orientation;
}

void dp_hw_sctrl_axi_address_config(struct dpu_hw_blk *hw)
{
	dptx_sctrl_dptx_axi_address_high_t tmp;
	tmp.reg.cfg_axi_waddr_high = 0;
	tmp.reg.cfg_axi_raddr_high = 0;

	dpu_sec_wirte_dp(DP_SCTRL, DPTX_SCTRL_DPTX_AXI_ADDRESS_HIGH, tmp.val);
}

void _dp_hw_sctrl_powerdown_rate_sync_bypass(struct dpu_hw_blk *hw)
{
	dptx_sctrl_powerdown_rate_sync_bypass_cfg_t bypass_cfg;

	bypass_cfg.reg.cfg_powerdown_rate_sync_bypass = 0x1;
	DP_REG_WRITE(hw, DPTX_SCTRL_POWERDOWN_RATE_SYNC_BYPASS_CFG, bypass_cfg.val);
}

void _dp_hw_sctrl_set_link_num(struct dpu_hw_blk *hw)
{
	dptx_sctrl_dptx_pipe_lane_link_num_cfg_t num_cfg;

	num_cfg.reg.cfg_dptx_pipe_lane0_link_num =
			(g_combo_mode == DP_COMBO_MODE_DP4) ? 0x0 : 0x1;
	num_cfg.reg.cfg_dptx_pipe_lane1_link_num =
			(g_combo_mode == DP_COMBO_MODE_DP4) ? 0x0 : 0x1;
	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_PIPE_LANE_LINK_NUM_CFG, num_cfg.val);
}

void __reset(struct dpu_hw_blk *hw)
{
	dptx_sctrl_ext_sdp_tx_vg_soft_reset_clr_t clr;

	/* SCR reg, W1S, W1C, READ */
	/* low level valid (low level means reset) */
	clr.reg.ip_rst_dptx_phy_n = 0x1;
	clr.reg.ip_rst_dptx_controller_n = 0x1;
	DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_CLR, clr.val);
}

void __clear_reset(struct dpu_hw_blk *hw)
{
	dptx_sctrl_ext_sdp_tx_vg_soft_reset_set_t rst;

	usleep_range(10, 20);

	rst.reg.ip_rst_dptx_phy_n = 0x1;
	rst.reg.ip_rst_dptx_controller_n = 0x1;
	DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_SET, rst.val);
}

void dp_hw_sctrl_reset_module(struct dpu_hw_blk *hw)
{
	__reset(hw);
	__clear_reset(hw);
}

static uint8_t dp_hw_sctrl_bpc_to_code(enum dp_bpc bpc)
{
	switch (bpc) {
	case DP_BPC_6:
		return 0x0;
	case DP_BPC_8:
		return 0x1;
	case DP_BPC_10:
		return 0x2;
	default:
		DP_INFO("unsupported bpc %d in vg, set default 8\n", bpc);
		return 0x1;
	}
}

void dp_hw_sctrl_config_idle(struct dpu_hw_blk *hw, bool enable)
{
	dptx_sctrl_dptx_phy_busy_cfg_t cfg;
	cfg.reg.dptx_phy_busy_cfg = enable;
	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_VG0_CFG0, cfg.val);
}

void _dp_hw_sctrl_set_ipi_src(struct dpu_hw_blk *hw, uint8_t stream_id)
{
	/* input source: ipi */
	DP_BIT_WRITE(hw, DPTX_SCTRL_DP_MUX_SEL_CFG, 0,
			DPTX_IPI0_MUX_SEL_SHIFT + stream_id, 1);
}

static uint32_t VG_CONFIG0_OFFSET[] = {
	DPTX_SCTRL_DPTX_VG0_CFG0, DPTX_SCTRL_DPTX_VG1_CFG0,
	DPTX_SCTRL_DPTX_VG2_CFG0, DPTX_SCTRL_DPTX_VG3_CFG0
};

static uint32_t VG_CONFIG1_OFFSET[] = {
	DPTX_SCTRL_DPTX_VG0_CFG1, DPTX_SCTRL_DPTX_VG1_CFG1,
	DPTX_SCTRL_DPTX_VG2_CFG1, DPTX_SCTRL_DPTX_VG3_CFG1
};

static uint32_t VG_CONFIG2_OFFSET[] = {
	DPTX_SCTRL_DPTX_VG0_CFG2, DPTX_SCTRL_DPTX_VG1_CFG2,
	DPTX_SCTRL_DPTX_VG2_CFG2, DPTX_SCTRL_DPTX_VG3_CFG2
};

static uint32_t VG_CONFIG3_OFFSET[] = {
	DPTX_SCTRL_DPTX_VG0_CFG3, DPTX_SCTRL_DPTX_VG1_CFG3,
	DPTX_SCTRL_DPTX_VG2_CFG3, DPTX_SCTRL_DPTX_VG3_CFG3
};

static uint32_t VG_CONFIG6_OFFSET[] = {
	DPTX_SCTRL_DPTX_VG0_CFG6, DPTX_SCTRL_DPTX_VG1_CFG6,
	DPTX_SCTRL_DPTX_VG2_CFG6, DPTX_SCTRL_DPTX_VG3_CFG6
};

bool dp_hw_sctrl_vg_checkboard_support(struct dpu_hw_blk *hw)
{
	return true;
}

static void dp_hw_sctrl_config_vg(struct dpu_hw_blk *hw, uint8_t stream_id,
		struct dp_hw_sctrl_vg_config *config, uint8_t test_index)
{
	struct dp_display_timing *timing = config->timing;
	enum dp_bpc bpc = config->bpc;

	/* configure DPTX_VG_CFG 0 - 3 */
	dptx_sctrl_dptx_vg0_cfg0_t cfg0;
	cfg0.reg.cfg_dptx_hbp_vg0 = timing->h_back_porch;
	cfg0.reg.cfg_dptx_hsa_vg0 = timing->h_sync_width;
	DP_REG_WRITE(hw, VG_CONFIG0_OFFSET[stream_id], cfg0.val);

	dptx_sctrl_dptx_vg0_cfg1_t cfg1;
	cfg1.reg.cfg_dptx_hfp_vg0 = timing->h_front_porch;
	cfg1.reg.cfg_dptx_hact_vg0 = timing->h_active;
	DP_REG_WRITE(hw, VG_CONFIG1_OFFSET[stream_id], cfg1.val);

	dptx_sctrl_dptx_vg0_cfg2_t cfg2;
	cfg2.reg.cfg_dptx_vbp_vg0 = timing->v_back_porch;
	cfg2.reg.cfg_dptx_vsa_vg0 = timing->v_sync_width;
	DP_REG_WRITE(hw, VG_CONFIG2_OFFSET[stream_id], cfg2.val);

	dptx_sctrl_dptx_vg0_cfg3_t cfg3;
	cfg3.reg.cfg_dptx_vfp_vg0 = timing->v_front_porch;
	cfg3.reg.cfg_dptx_vact_vg0 = timing->v_active;
	DP_REG_WRITE(hw, VG_CONFIG3_OFFSET[stream_id], cfg3.val);

	/* configure VG color depth and vg output mode */
	dptx_sctrl_dptx_vg0_cfg6_t cfg6;
	cfg6.reg.cfg_dptx_color_depth_vg0 = dp_hw_sctrl_bpc_to_code(bpc);
	cfg6.reg.cfg_dptx_dpmode_vg0 = test_index;
	DP_REG_WRITE(hw, VG_CONFIG6_OFFSET[stream_id], cfg6.val);
}

void dp_hw_sctrl_enable_self_test(struct dpu_hw_blk *hw, uint8_t stream_id,
		struct dp_hw_sctrl_vg_config *config, bool enable)
{
	if (enable) {
		if (config->test_index >= DP_TEST_VG_MAX) {
			DP_ERROR("vg self test idx is out of range (0-%d), idx:%d\n", DP_TEST_VG_MAX, config->test_index);
			return;
		}
		DP_STREAM_INFO("vg mode idx:%d, enable:%d\n", stream_id, config->test_index, enable);

		/* clear reset state */
		DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_SET,
				BIT(IP_RST_DPTX_VG0_N_SHIFT + stream_id));

		usleep_range(10, 20);
		/* turn on clock */
		DP_REG_WRITE(hw, DPTX_SCTRL_CLK_GATE_EN_SET,
				BIT(GT_CLK_DPTX_PIXEL_VG0_SHIFT + stream_id));

		/* input source: vg */
		DP_BIT_WRITE(hw, DPTX_SCTRL_DP_MUX_SEL_CFG, 1,
				DPTX_IPI0_MUX_SEL_SHIFT + stream_id, 1);

		dp_hw_sctrl_config_vg(hw, stream_id, config, config->test_index - 1);

		/* vg enable */
		dptx_sctrl_dptx_vg0_cfg6_t cfg6;
		cfg6.val = DP_REG_READ(hw, VG_CONFIG6_OFFSET[stream_id]);
		cfg6.reg.cfg_dptx_ivg0_en = 1;
		DP_REG_WRITE(hw, VG_CONFIG6_OFFSET[stream_id], cfg6.val);
	} else {
		/* turn off clock */
		DP_REG_WRITE(hw, DPTX_SCTRL_CLK_GATE_EN_CLR,
				BIT(GT_CLK_DPTX_PIXEL_VG0_SHIFT + stream_id));

		/* input source: ipi */
		DP_BIT_WRITE(hw, DPTX_SCTRL_DP_MUX_SEL_CFG, 0,
				DPTX_IPI0_MUX_SEL_SHIFT + stream_id, 1);

		/* enter reset state */
		DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_CLR,
				BIT(IP_RST_DPTX_VG0_N_SHIFT + stream_id));
	}
}

void dp_hw_sctrl_hpd_trigger(struct dpu_hw_blk *hw, bool high)
{
	dptx_sctrl_dptx_hpd_cfg_t cfg;
	cfg.reg.cfg_dptx_hpd = high;

	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_HPD_CFG, cfg.val);
}

void dp_hw_sctrl_aux_enable(struct dpu_hw_blk *hw, bool enable)
{
	dptx_sctrl_dptx_aux_cfg_t cfg;

	cfg.val = DP_REG_READ(hw, DPTX_SCTRL_DPTX_AUX_CFG);
	/* aux hys tune */
	cfg.reg.dp_aux_hys_tune = 0x2;
	/* aux vod tune */
	cfg.reg.dp_aux_vod_tune = 0x1;
	/* aux ctrl */
	cfg.reg.dp_aux_ctrl = 0x1;
	/* aux pwdnb */
	cfg.reg.dp_aux_pwdnb = !!enable;

	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_AUX_CFG, cfg.val);
}

void _dp_hw_sctrl_set_aux_orientation(struct dpu_hw_blk *hw)
{
	dptx_sctrl_dptx_aux_cfg_t cfg;

	cfg.val = DP_REG_READ(hw, DPTX_SCTRL_DPTX_AUX_CFG);
	cfg.reg.dp_aux_dp_dn_swap = (g_orientation == DP_ORIENTATION_OBSERVE) ? 0 : 1;
	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_AUX_CFG, cfg.val);
}

void dp_hw_sctrl_phy_cfg_init(struct dpu_hw_blk *hw)
{
	dptx_sctrl_dptx_phy_cfg_t cfg;

	cfg.val = DP_REG_READ(hw, DPTX_SCTRL_DPTX_PHY_CFG);

	if (g_combo_mode == DP_COMBO_MODE_DP4) {
		cfg.reg.dpalt_disable_ack = 0x1;
		cfg.reg.pipe_lane0_maxpclkreq = 0x3;
		cfg.reg.pipe_lane1_maxpclkreq = 0x3;
	} else {
		cfg.reg.pipe_lane1_maxpclkreq = 0x3;
	}
	DP_REG_WRITE(hw, DPTX_SCTRL_DPTX_PHY_CFG, cfg.val);
}

int _dp_hw_sctrl_pll_request(struct dpu_hw_blk *hw, uint8_t req)
{
	uint32_t max_pclk_req_shift, max_pclk_req_len;
	uint32_t max_pclk_ack_shift, max_pclk_ack_len;
	uint32_t value;
	int ret;

	if (g_combo_mode == DP_COMBO_MODE_DP4) {
		max_pclk_req_shift = PIPE_LANE0_MAXPCLKREQ_SHIFT;
		max_pclk_req_len = 4;
		max_pclk_ack_shift = PIPE_LANE0_MAXPCLKACK_SHIFT;
		max_pclk_ack_len = 4;
	} else {
		max_pclk_req_shift = PIPE_LANE1_MAXPCLKREQ_SHIFT;
		max_pclk_req_len = 2;
		max_pclk_ack_shift = PIPE_LANE1_MAXPCLKACK_SHIFT;
		max_pclk_ack_len = 2;
	}

	value = (g_combo_mode == DP_COMBO_MODE_DP4) ? ((req << 2) | req) : req;

	/* set max pclk req */
	DP_BIT_WRITE(hw, DPTX_SCTRL_DPTX_PHY_CFG, value,
		max_pclk_req_shift, max_pclk_req_len);

	/* wait max pclk ack */
	ret = DP_READ_POLL_TIMEOUT(hw, DPTX_SCTRL_COMBO_PHY_OBSERVE, value,
			GET_BITS_VAL(value, max_pclk_ack_shift, max_pclk_ack_len) ==
			(g_combo_mode == DP_COMBO_MODE_DP4 ? ((req << 2) | req) : req),
			PCLK_CHANGE_OK_CHECK_DELAY_US, PCLK_CHANGE_OK_CHECK_TIMEOUT_US);
	if (ret < 0) {
		DP_WARN("time out in waiting max_pclk_ack 0x%x\n", req);
		return -EBUSY;
	}

	return 0;
}

int _dp_hw_sctrl_restart_combo_phy_pll(struct dpu_hw_blk *hw)
{
	uint32_t pclk_change_ok_shift, pclk_change_ok_len;
	uint32_t pclk_change_ack_shift, pclk_change_ack_len;
	uint32_t value = 0;
	int ret;

	if (g_combo_mode == DP_COMBO_MODE_DP4) {
		pclk_change_ok_shift = PIPE_LANE0_PCLKCHANGEOK_SHIFT;
		pclk_change_ok_len = 2;
		pclk_change_ack_shift = PIPE_LANE0_PCLKCHANGEACK_SHIFT;
		pclk_change_ack_len = 2;
	} else {
		pclk_change_ok_shift = PIPE_LANE1_PCLKCHANGEOK_SHIFT;
		pclk_change_ok_len = 1;
		pclk_change_ack_shift = PIPE_LANE1_PCLKCHANGEACK_SHIFT;
		pclk_change_ack_len = 1;
	}

	/* wait pclkchangeok */
	ret = DP_READ_POLL_TIMEOUT(hw, DPTX_SCTRL_COMBO_PHY_OBSERVE, value,
			GET_BITS_VAL(value, pclk_change_ok_shift, pclk_change_ok_len) ==
			(g_combo_mode == DP_COMBO_MODE_DP4 ? 0x3 : 0x1),
			PCLK_CHANGE_OK_CHECK_DELAY_US, PCLK_CHANGE_OK_CHECK_TIMEOUT_US);
	if (ret < 0) {
		DP_ERROR("time out in waiting pclk_change_ok 1 \n");
		return -EBUSY;
	}

	DPU_MDELAY(2);

	/* set maxpclkreq and wait maxpclkack, set 0b10 */
	ret = _dp_hw_sctrl_pll_request(hw, DP_MAXPCLKREQ_PLL_OFF_REF_CLK_ON);
	if (ret < 0) {
		DP_ERROR("time out in closing pll\n");
		return -EBUSY;
	}

	DPU_MDELAY(2);

	/* set maxpclkreq and wait maxpclkack, set 0b11 */
	ret = _dp_hw_sctrl_pll_request(hw, DP_MAXPCLKREQ_PLL_ON_REF_CLK_ON);
	if (ret < 0) {
		DP_ERROR("time out in opening pll\n");
		return -EBUSY;
	}

	DPU_MDELAY(2);

	/* set pclkchangeack, set 0b1 */
	DP_BIT_WRITE(hw, DPTX_SCTRL_DPTX_PHY_CFG,
			(g_combo_mode == DP_COMBO_MODE_DP4) ? 0x3 : 0x1,
			pclk_change_ack_shift, pclk_change_ack_len);

	/* wait pclkchangeok, wait for 0b0 */
	ret = DP_READ_POLL_TIMEOUT(hw, DPTX_SCTRL_COMBO_PHY_OBSERVE, value,
			GET_BITS_VAL(value, pclk_change_ok_shift, pclk_change_ok_len) == 0,
			PCLK_CHANGE_OK_CHECK_DELAY_US, PCLK_CHANGE_OK_CHECK_TIMEOUT_US);
	if (ret < 0) {
		DP_ERROR("time out in waiting pclk_change_ok 2 \n");
		return -EBUSY;
	}

	DPU_MDELAY(2);

	/* set pclkchangeack, set 0b0 */
	DP_BIT_WRITE(hw, DPTX_SCTRL_DPTX_PHY_CFG, 0,
			pclk_change_ack_shift, pclk_change_ack_len);

	return 0;
}

int _dp_hw_sctrl_wait_phy_status(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;
	uint32_t phy_status_mask;
	int ret;

	phy_status_mask = BITS_MASK(DPTX_PHY_LANE0_PHYSTATUS_SHIFT,
			g_combo_mode == DP_COMBO_MODE_DP4 ? 4 : 2);

	ret = DP_READ_POLL_TIMEOUT(hw, DPTX_SCTRL_COMBO_PHY_OBSERVE,
			value, (value & phy_status_mask) == 0,
			PHY_STATUS_CHECK_DELAY_US, PHY_STATUS_CHECK_TIMEOUT_US);
	if (ret < 0) {
		DP_ERROR("phy status busy 0x%x, ret %d\n", value, ret);
		return -EBUSY;
	}

	return 0;
}

static uint32_t EXT_SDP_TX_CFG0_OFFSET[] = {
	DPTX_SCTRL_EXT_SDP_TX0_CFG0, DPTX_SCTRL_EXT_SDP_TX1_CFG0,
	DPTX_SCTRL_EXT_SDP_TX2_CFG0, DPTX_SCTRL_EXT_SDP_TX3_CFG0,
};

static uint32_t EXT_SDP_TX_CFG1_OFFSET[] = {
	DPTX_SCTRL_EXT_SDP_TX0_CFG1, DPTX_SCTRL_EXT_SDP_TX1_CFG1,
	DPTX_SCTRL_EXT_SDP_TX2_CFG1, DPTX_SCTRL_EXT_SDP_TX3_CFG1,
};

static uint32_t EXT_SDP_LINE_NUM_CFG_OFFSET[][4] = {
	{
		DPTX_SCTRL_EXT_SDP_TX0_CFG3, DPTX_SCTRL_EXT_SDP_TX0_CFG3,
		DPTX_SCTRL_EXT_SDP_TX0_CFG2, DPTX_SCTRL_EXT_SDP_TX0_CFG2,
	},
	{
		DPTX_SCTRL_EXT_SDP_TX1_CFG3, DPTX_SCTRL_EXT_SDP_TX1_CFG3,
		DPTX_SCTRL_EXT_SDP_TX1_CFG2, DPTX_SCTRL_EXT_SDP_TX1_CFG2,
	},
	{
		DPTX_SCTRL_EXT_SDP_TX2_CFG3, DPTX_SCTRL_EXT_SDP_TX2_CFG3,
		DPTX_SCTRL_EXT_SDP_TX2_CFG2, DPTX_SCTRL_EXT_SDP_TX2_CFG2,
	},
	{
		DPTX_SCTRL_EXT_SDP_TX3_CFG3, DPTX_SCTRL_EXT_SDP_TX3_CFG3,
		DPTX_SCTRL_EXT_SDP_TX3_CFG2, DPTX_SCTRL_EXT_SDP_TX3_CFG2,
	}
};

static uint32_t EXT_SDP_LINE_NUM_SHIFT[4] = {
	CFG_EXT_SDP_TX0_LINE_NUM1_SHIFT, CFG_EXT_SDP_TX0_LINE_NUM2_SHIFT,
	CFG_EXT_SDP_TX0_LINE_NUM3_SHIFT, CFG_EXT_SDP_TX0_LINE_NUM4_SHIFT
};

static uint32_t EXT_SDP_TX_CFG4_OFFSET[] = {
	DPTX_SCTRL_EXT_SDP_TX0_CFG4, DPTX_SCTRL_EXT_SDP_TX1_CFG4,
	DPTX_SCTRL_EXT_SDP_TX2_CFG4, DPTX_SCTRL_EXT_SDP_TX3_CFG4,
};

void dp_hw_sctrl_power_manage_ext_sdp(struct dpu_hw_blk *hw, uint8_t stream_id, bool enable)
{
	if (enable) {
		/* clear reset state */
		DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_SET,
				BIT(IP_RST_DPTX_EXT_SDP_TX0_N_SHIFT + stream_id));
		/* turn on clock */
		DP_REG_WRITE(hw, DPTX_SCTRL_CLK_GATE_EN_SET,
				BIT(GT_CLK_DPTX_EXT_SDP_TX0_SHIFT + stream_id));
		/* turn on ext sdp interrupt */
		DP_REG_WRITE(hw, EXT_SDP_TX_CFG0_OFFSET[stream_id], 0x1);
	} else {
		/* turn off ext sdp interrupt */
		DP_REG_WRITE(hw, EXT_SDP_TX_CFG0_OFFSET[stream_id], 0x0);
		/* turn off clock */
		DP_REG_WRITE(hw, DPTX_SCTRL_CLK_GATE_EN_CLR,
				BIT(GT_CLK_DPTX_EXT_SDP_TX0_SHIFT + stream_id));
		/* enter reset state */
		DP_REG_WRITE(hw, DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_CLR,
				BIT(IP_RST_DPTX_EXT_SDP_TX0_N_SHIFT + stream_id));
	}
}

static uint32_t EXT_SDP_TX_DATA_OFFSET[][4] = {
	{ /* for ext sdp TX 0 */
		DPTX_SCTRL_EXT_SDP_TX0_CFG32, /* for sdp packet 0 */
		DPTX_SCTRL_EXT_SDP_TX0_CFG5,  /* for sdp packet 1 */
		DPTX_SCTRL_EXT_SDP_TX0_CFG14, /* for sdp packet 2 */
		DPTX_SCTRL_EXT_SDP_TX0_CFG23 /* for sdp packet 3 */
	},
	{ /* for ext sdp TX 1 */
		DPTX_SCTRL_EXT_SDP_TX1_CFG32,
		DPTX_SCTRL_EXT_SDP_TX1_CFG5,
		DPTX_SCTRL_EXT_SDP_TX1_CFG14,
		DPTX_SCTRL_EXT_SDP_TX1_CFG23
	},
	{ /* for ext sdp TX 2 */
		DPTX_SCTRL_EXT_SDP_TX2_CFG32,
		DPTX_SCTRL_EXT_SDP_TX2_CFG5,
		DPTX_SCTRL_EXT_SDP_TX2_CFG14,
		DPTX_SCTRL_EXT_SDP_TX2_CFG23
	},
	{ /* for ext sdp TX 3 */
		DPTX_SCTRL_EXT_SDP_TX3_CFG32,
		DPTX_SCTRL_EXT_SDP_TX3_CFG5,
		DPTX_SCTRL_EXT_SDP_TX3_CFG14,
		DPTX_SCTRL_EXT_SDP_TX3_CFG23
	},
};

void dp_hw_sctrl_send_ext_sdp(struct dpu_hw_blk *hw, uint8_t stream_id, struct dp_sdp_packet *sdp,
		uint8_t count)
{
	uint8_t i, j;

	if (count == 0 || count > 4 || sdp == NULL)
		return;

	/* set all sdp 32Byte, set all sdp sended in vertical blanking */
	DP_REG_WRITE(hw, EXT_SDP_TX_CFG4_OFFSET[stream_id], 0x0);

	for (i = 0; i < count; i++) {
		/**
		 * hardware restriction:
		 * line number starts from vsync, can not be vtotal - vfp.
		 * displayport spec requires that metadata should be sended in
		 * [vsync, vact_start - prepared_time], so line number would not be
		 * vtotal - vfp, which is vact_end.
		 *
		 * for metadata sdp, here we fix line number to be 1, 2, 3, 4
		 * for adaptive sync sdp, here we fix line number to be 0
		 */
		 DP_BIT_WRITE(hw, EXT_SDP_LINE_NUM_CFG_OFFSET[stream_id][i], sdp[i].line_number,
				EXT_SDP_LINE_NUM_SHIFT[i], 16);

		DP_REG_WRITE(hw, EXT_SDP_TX_DATA_OFFSET[stream_id][i] + 8 * 0x04, sdp[i].header);

		for (j = 0; j < DP_SDP_PAYLOAD32_SIZE; j++)
			DP_REG_WRITE(hw, EXT_SDP_TX_DATA_OFFSET[stream_id][i] + (7 - j) * 0x04, sdp[i].payload[j]);
	}

	/* sdp enable */
	DP_REG_WRITE(hw, EXT_SDP_TX_CFG1_OFFSET[stream_id], BITS_MASK(0, count));
}

void dp_hw_sctrl_suspend_ext_sdp(struct dpu_hw_blk *hw, uint8_t stream_id)
{
	DP_REG_WRITE(hw, EXT_SDP_TX_CFG1_OFFSET[stream_id], 0x0);
}
