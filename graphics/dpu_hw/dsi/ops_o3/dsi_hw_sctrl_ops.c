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

#include "dpu_osal.h"
#include "dpu_hw_common.h"
#include "dsi_hw_ctrl_ops.h"
#include "dpu_hw_dsi.h"
#include "dsi_hw_ctrl.h"
#include "dsi_hw_phy.h"
#include "dsi_top_sctrl_reg.h"
#include "dsi_wrap_sctrl_reg.h"
#include "dsi_hw_sctrl_ops.h"

#define PHY_CLOCK_READY   (0x20)
#define PHY_IS_READY      (0x2)

#define PHY_1_LANE_READY  (0x400)
#define PHY_2_LANE_READY  (0x800)
#define PHY_3_LANE_READY  (0x1000)
#define PHY_4_LANE_READY  (0x2000)

#define PHY_INPUT_FREQ         (38400000UL)
#define PHY_INPUT_DIV_N        (2)

static struct freq_range_params freq_range[] = {
	/*        freq       vco    cpibas  p  gmp_cntrl*/
	{/* 00 */   40000, 0b101011, 0x00, 64, 0x1}, /* vco range 62.5 ~ 40 */
	{/* 01 */   44180, 0b101000, 0x00, 64, 0x1},
	{/* 02 */   53320, 0b101000, 0x00, 64, 0x2},
	{/* 03 */   60930, 0b101111, 0x00, 64, 0x1},
	{/* 04 */   62500, 0b101111, 0x00, 32, 0x1}, /* vco range 125 ~ 62.5 */
	{/* 05 */   73130, 0b100011, 0x00, 32, 0x1},
	{/* 06 */   88360, 0b100000, 0x00, 32, 0x1},
	{/* 07 */  106640, 0b100000, 0x00, 32, 0x2},
	{/* 08 */  121880, 0b011111, 0x00, 32, 0x1},
	{/* 09 */  125000, 0b011111, 0x00, 16, 0x1}, /* vco range 250 ~ 125 */
	{/* 10 */  146250, 0b011011, 0x00, 16, 0x1},
	{/* 11 */  176720, 0b011000, 0x00, 16, 0x1},
	{/* 12 */  213300, 0b011000, 0x00, 16, 0x2},
	{/* 13 */  243750, 0b010111, 0x00, 16, 0x1},
	{/* 14 */  250000, 0b010111, 0x00,  8, 0x1}, /* vco range 500 ~ 250 */
	{/* 15 */  292500, 0b010011, 0x00,  8, 0x1},
	{/* 16 */  353400, 0b010000, 0x00,  8, 0x1},
	{/* 17 */  426560, 0b010000, 0x00,  8, 0x2},
	{/* 18 */  487500, 0b001111, 0x00,  8, 0x1},
	{/* 19 */  500000, 0b001111, 0x00,  4, 0x1}, /* vco range 1000 ~ 500 */
	{/* 20 */  585000, 0b001011, 0x00,  4, 0x1},
	{/* 21 */  706875, 0b001000, 0x00,  4, 0x1},
	{/* 22 */  853125, 0b001000, 0x00,  4, 0x2},
	{/* 23 */  975000, 0b000111, 0x00,  4, 0x1},
	{/* 24 */ 1000000, 0b000111, 0x00,  2, 0x1}, /* vco range 2250 ~ 1000 */
	{/* 25 */ 1170000, 0b000011, 0x00,  2, 0x1},
	{/* 26 */ 1413750, 0b000000, 0x00,  2, 0x1},
	{/* 27 */ 1706250, 0b000000, 0x00,  2, 0x2},
	{/* 28 */ 2000000, 0b000000, 0x20,  2, 0x1},
	{/* 29 */ 2250000, 0b000000, 0x20,  2, 0x1}, /* vco range > 2250 */
	{/* 30 */ 2650000, 0b000000, 0x20,  2, 0x2},
	{/* 31 */ 4500001, 0b000000, 0x20,  2, 0x2}, /* range max */
};

static uint8_t g_phy_pclk_ctrl_en;
static uint8_t g_phy_pclk_en_status[DSI_PORT_NUM] = {0};

void dsi_hw_sctrl_debug(struct dsi_ctrl_hw_blk *hw)
{
	struct dpu_hw_blk *sctrl_hw, *sctrl_top_hw;
	uint32_t sreset_set, clkgate_set, div_ratio_gpclk, div_ratio_syscfg;
	uint32_t auto_gate_ctrl, phy_top_if_cfg;
	uint32_t phy_status0, phy_status1, phy_status2;

	sctrl_hw = hw->sctrl_blk;
	sctrl_top_hw = hw->sctrl_top_blk;

	if (sctrl_top_hw->blk_id == 0) {
		sreset_set = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET);
		clkgate_set = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI0_CLKGATE_SET);
		div_ratio_gpclk = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK);
		auto_gate_ctrl = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL);
	} else {
		sreset_set = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET);
		clkgate_set = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI1_CLKGATE_SET);
		div_ratio_gpclk = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK);
		auto_gate_ctrl = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL);
	}

	phy_top_if_cfg = DPU_REG_READ(sctrl_hw, DSI_WRAP_SCTRL_PHY_TOP_IF_CFG);
	div_ratio_syscfg = DPU_REG_READ(sctrl_top_hw, DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG);
	phy_status0 = DPU_REG_READ(sctrl_hw, DSI_WRAP_SCTRL_PHY_STATUS_0);
	phy_status1 = DPU_REG_READ(sctrl_hw, DSI_WRAP_SCTRL_PHY_STATUS_1);
	phy_status2 = DPU_REG_READ(sctrl_hw, DSI_WRAP_SCTRL_PHY_STATUS_2);

	DSI_INFO("[SCTRL] DSI-%d sreset=0x%x clkgate=0x%x div_gpclk=0x%x auto_gate=0x%x"
			" top_if_cfg=0x%x div_syscfg=0x%x phy_st0=0x%x phy_st1=0x%x phy_st2=0x%x\n",
			sctrl_top_hw->blk_id, sreset_set, clkgate_set,
			div_ratio_gpclk, auto_gate_ctrl, phy_top_if_cfg,
			div_ratio_syscfg, phy_status0, phy_status1, phy_status2);
}

static uint64_t __maybe_unused dsi_hw_sctrl_clk_debug(struct dpu_hw_blk *hw,
		enum debug_clk clk)
{
	dsi_wrap_sctrl_dsi_clk_frequcr_measure_t measure_set = {0};
	dsi_wrap_sctrl_dsi_clk_frequcr_measure_r_t measure_get = {0};
	uint64_t rate, t_apb_clk;
	uint32_t clk_circle;

	/**
	 * clk [3:1]: cfg_dsi_clk_measure_sel
	 * 0- sel ipi_clk;
	 * 1- sel sys clk;
	 * 2- sel_hstx clk;
	 * 3- sel lprx clk;
	 * 4- sel lptx clk
	 * 5- sel pllout 90 left
	 * apb_clk = 69630000UL;
	 * clk_circle = 65536;
	 * t_apb_clk = apb_clk / clk_circle * 1000
	 * t_clk_ns = 941096, about 1ms
	*/

	clk_circle = 65536;
	t_apb_clk = 1062469;

	measure_set.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE);
	measure_set.reg.cfg_dsi_clk_measure_sel = clk;
	measure_set.reg.cfg_dsi_clk_measure_num = clk_circle;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE,
			measure_set.val, DIRECT_WRITE);

	measure_set.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE);
	measure_set.reg.cfg_dsi_clk_measure_enable = 1;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE,
			measure_set.val, DIRECT_WRITE);

	DPU_USLEEP(1100);

	measure_get.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_R);

	/* rate = 69630000 * m / clk_circle; */
	rate = t_apb_clk * measure_get.reg.cfg_dsi_clk_measure_cnt / 1000;

	DSI_DEBUG("rate %lld, measure_set = 0%x, measure_get 0x%x\n",
			rate, measure_set.val, measure_get.val);

	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE, 0, DIRECT_WRITE);

	return rate;
}

void dsi_hw_clk_debug(struct dpu_hw_blk *hw)
{
	uint64_t rate;

	rate = dsi_hw_sctrl_clk_debug(hw, DEBUG_IPI_CLK);
	DSI_DEBUG("ipi_clk rate is %llu\n", rate);

	rate = dsi_hw_sctrl_clk_debug(hw, DEBUG_GP_CLK);
	DSI_DEBUG("gp_clk(pll out) rate is %llu\n", rate);

	rate = dsi_hw_sctrl_clk_debug(hw, DEBUG_SYS_CLK);
	DSI_DEBUG("sys_clk rate is %llu\n", rate);

	rate = dsi_hw_sctrl_clk_debug(hw, DEBUG_HSTX_CLK);
	DSI_DEBUG("hstx_clk rate is %llu\n", rate);

	rate = dsi_hw_sctrl_clk_debug(hw, DEBUG_LPTX_CLK);
	DSI_DEBUG("lptx_clk rate is %llu\n", rate);
}

static int dsi_hw_sctrl_top_ipi_div_config(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	dsi_top_sctrl_dsi0_div_ratio_gpclk_t dsi0_ratio_gpclk = {0};
	dsi_top_sctrl_dsi1_div_ratio_gpclk_t dsi1_ratio_gpclk = {0};
	uint64_t gp_clk, hs_clk, div_int, div_dec, div_tmp;
	uint32_t ipi_clk;
	int div = 0;

	if (cfg->ipi_clk <= 0) {
		DSI_ERROR("ipi clk cannont be negative, ipi clk: %u\n",
			cfg->ipi_clk);
		return -1;
	}

	ipi_clk = cfg->ipi_clk;
	hs_clk = cfg->phy_parms.phy_hs_speed;

	if ((hs_clk <= 4500000000) && (hs_clk >= 2000000000)) {
		gp_clk = hs_clk / 4;
	} else if ((hs_clk < 2000000000) && (hs_clk >= 1000000000)) {
		gp_clk = hs_clk / 2;
	} else if ((hs_clk < 1000000000) && (hs_clk >= 500000000)) {
		gp_clk = hs_clk;
	} else if ((hs_clk < 500000000) && (hs_clk >= 250000000)) {
		gp_clk = hs_clk * 2;
	} else if ((hs_clk < 250000000) && (hs_clk >= 125000000)) {
		gp_clk = hs_clk * 4;
	} else if ((hs_clk < 125000000) && (hs_clk >= 80000000)) {
		gp_clk = hs_clk * 8;
	} else {
		gp_clk = hs_clk;
		DSI_ERROR("Unsupported phy hs clock %llu\n", hs_clk);
		return -1;
	}

	DSI_DEBUG("hs_clk %llu, gp_clk %llu, ipi_clk %u\n",
		hs_clk, gp_clk, ipi_clk);

	div_tmp = gp_clk * 1000 / ipi_clk;
	div_int = gp_clk / ipi_clk * 1000;
	div_dec = div_tmp - div_int;

	if (div_dec >= 500)
		div = div_int / 1000;
	else
		div = div_int / 1000 - 1;

	/* ipi_clk_div = 0, use formula; ipi_clk_div = 0, use dtsi set div */
	if (cfg->ipi_clk_div != 0)
		div = cfg->ipi_clk_div;

	DSI_DEBUG("div_tmp %llu, div_int %llu, div_dec %llu, div %d\n",
		div_tmp, div_int, div_dec, div);

	if (hw->blk_id == 0) {
		dsi0_ratio_gpclk.val = DPU_REG_READ(hw, DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK);
		dsi0_ratio_gpclk.reg.div_clk_dsi_pll0_gpclk = div;
		dsi0_ratio_gpclk.reg._bm_ = 0xffff;  // mask
		DPU_REG_WRITE(hw, DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK,
				dsi0_ratio_gpclk.val, DIRECT_WRITE);
	} else {
		dsi1_ratio_gpclk.val = DPU_REG_READ(hw, DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK);
		dsi1_ratio_gpclk.reg.div_clk_dsi_pll1_gpclk = div;
		dsi1_ratio_gpclk.reg._bm_ = 0xffff;  // mask
		DPU_REG_WRITE(hw, DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK,
				dsi1_ratio_gpclk.val, DIRECT_WRITE);
	}

	return 0;
}

void dsi_hw_sctrl_top_init(struct dpu_hw_blk *top_hw, struct dsi_ctrl_cfg *cfg)
{
	dsi_top_sctrl_dsi0_clkgate_set_t dsi_clkgate_set = {0};
	dsi_top_sctrl_dsi0_auto_gate_ctrl_t dsi_auto_gate_ctrl = {0};
	dsi_top_sctrl_dsi0_sreset_read_t dsi_sreset_read = {0};

	if (!top_hw) {
		DSI_ERROR("top_hw is null\n");
		return;
	}

	if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC) {
		dsi_hw_sctrl_top_ipi_div_config(top_hw, cfg);

		// sys_clk is 209 MHz; after 3-frequency division, apb_clk becomes 69 MHz.
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG,
				0xff0002, DIRECT_WRITE);
	}

	dsi_clkgate_set.reg.gt_clk_dsi_ohsync_ipi0 = cfg->ohsync.ohsync_en;
	dsi_clkgate_set.reg.gt_clk_dsi_pll0_gpclk = cfg->ipi_clk_from_phy;
	dsi_clkgate_set.reg.gt_clk_dsi_ctrl0_hstx = 1;
	dsi_clkgate_set.reg.gt_clk_dsi_ctrl_ipi0 = 1;
	dsi_clkgate_set.reg.gt_clk_phy0_cfg = 1;
	dsi_clkgate_set.reg.gt_clk_dsi_sys_ctrl0 = 1;
	dsi_clkgate_set.reg.gt_pclk_dsi_sctrl0 = 1;
	dsi_clkgate_set.reg.gt_pclk_dsi_phy0 = 1;
	dsi_clkgate_set.reg.gt_pclk_dsi_ctrl0 = 1;
	dsi_clkgate_set.reg.gt_clk_dsi_vg_ipi0 = cfg->vg_en;

	dsi_auto_gate_ctrl.reg.gt_auto_dsi0_hstx_clk_bypass = cfg->lp_ctrl.auto_gate_bypass;
	dsi_auto_gate_ctrl.reg.gt_auto_dsi0_sys_clk_bypass = cfg->lp_ctrl.auto_gate_bypass;
	dsi_auto_gate_ctrl.reg.gt_auto_dsi0_ipi_clk_bypass = cfg->lp_ctrl.auto_gate_bypass;

	dsi_sreset_read.reg.ip_rst_dsi0_ohsync_n = cfg->ohsync.ohsync_en;
	dsi_sreset_read.reg.ip_rst_dsi0_vg_n = cfg->vg_en;
	dsi_sreset_read.reg.ip_prst_dsi0_ctrl_n = 1;
	dsi_sreset_read.reg.ip_prst_dsi0_sctrl_n = 1;

	if (top_hw->blk_id == 0) {
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_CLKGATE_SET, dsi_clkgate_set.val, DIRECT_WRITE);

		if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC)
			DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL, dsi_auto_gate_ctrl.val, DIRECT_WRITE);

		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET, dsi_sreset_read.val, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_CLKGATE_SET, dsi_clkgate_set.val, DIRECT_WRITE);

		if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC)
			DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL, dsi_auto_gate_ctrl.val, DIRECT_WRITE);

		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET, dsi_sreset_read.val, DIRECT_WRITE);
	}

	g_phy_pclk_en_status[top_hw->blk_id] = 1;
	g_phy_pclk_ctrl_en = cfg->lp_ctrl.phy_pclk_ctrl;
}

void dsi_hw_sctrl_phy_reset(struct dpu_hw_blk *top_hw, struct dsi_ctrl_cfg *cfg)
{
	if (!top_hw) {
		DSI_ERROR("top_hw is null\n");
		return;
	}

	if (top_hw->blk_id == 0) {
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_CLKGATE_CLR, 0xffff, DIRECT_WRITE);
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_CLR, 0xffff, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_CLKGATE_CLR, 0xffff, DIRECT_WRITE);
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_CLR, 0xffff, DIRECT_WRITE);
	}
}

void dsi_hw_sctrl_top_phy_preset(struct dpu_hw_blk *top_hw)
{
	dsi_top_sctrl_dsi0_sreset_set_t dsi0_sreset = {0};
	dsi_top_sctrl_dsi1_sreset_set_t dsi1_sreset = {0};

	if (!top_hw)
		return;

	if (top_hw->blk_id == 0) {
		dsi0_sreset.val = DPU_REG_READ(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET);
		dsi0_sreset.reg.ip_prst_phy0_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET, dsi0_sreset.val, DIRECT_WRITE);
	} else {
		dsi1_sreset.val = DPU_REG_READ(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET);
		dsi1_sreset.reg.ip_prst_phy1_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET, dsi1_sreset.val, DIRECT_WRITE);
	}
}

void dsi_hw_sctrl_top_phy_reset(struct dpu_hw_blk *top_hw)
{
	dsi_top_sctrl_dsi0_sreset_set_t dsi0_sreset = {0};
	dsi_top_sctrl_dsi1_sreset_set_t dsi1_sreset = {0};

	if (!top_hw)
		return;

	if (top_hw->blk_id == 0) {
		dsi0_sreset.val = DPU_REG_READ(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET);
		dsi0_sreset.reg.ip_rst_phy0_shutdown_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET, dsi0_sreset.val, DIRECT_WRITE);

		dsi0_sreset.reg.ip_rst_phy0_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI0_SRESET_SET, dsi0_sreset.val, DIRECT_WRITE);
	} else {
		dsi1_sreset.val = DPU_REG_READ(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET);
		dsi1_sreset.reg.ip_rst_phy1_shutdown_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET, dsi1_sreset.val, DIRECT_WRITE);

		dsi1_sreset.reg.ip_rst_phy1_n = 1;
		DPU_REG_WRITE(top_hw, DSI_TOP_SCTRL_DSI1_SRESET_SET, dsi1_sreset.val, DIRECT_WRITE);
	}
}

int dsi_hw_sctrl_phy_pll_config(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	dsi_wrap_sctrl_phy_pll_cfg0_t phy_pll_cfg0 = {0};
	dsi_wrap_sctrl_phy_pll_cfg1_t phy_pll_cfg1 = {0};
	dsi_wrap_sctrl_phy_pll_cfg2_t phy_pll_cfg2 = {0};
	dsi_wrap_sctrl_phy_pll_cfg3_t phy_pll_cfg3 = {0};
	dsi_wrap_sctrl_phy_pll_cfg4_t phy_pll_cfg4 = {0};
	dsi_wrap_sctrl_phy_pll_cfg5_t phy_pll_cfg5 = {0};
	dsi_wrap_sctrl_phy_pll_cfg6_t phy_pll_cfg6 = {0};
	dsi_wrap_sctrl_phy_pll_cfg7_t phy_pll_cfg7 = {0};
	dsi_wrap_sctrl_phy_pll_cfg8_t phy_pll_cfg8 = {0};
	dsi_wrap_sctrl_phy_pll_cfg9_t phy_pll_cfg9 = {0};
	int ret, loop_div, m_int, div_int;
	uint64_t fout, mpll_frac_quot, m_dec, pll_prg;
	uint8_t  size, range;
	uint16_t pll_m;
	uint32_t value;

	ret = 0;
	value = 0;
	/* M */
	loop_div = 0;
	/* M quot */
	m_dec = 0;
	/* M fran */
	m_int = 0;

	if (cfg->phy_parms.phy_hs_speed < PHY_OUTPUT_RATE_MIN) {
		DSI_ERROR("Speed too low %d\n", cfg->phy_parms.phy_hs_speed);
		ret = -1;
	} else if (cfg->phy_parms.phy_hs_speed > PHY_OUTPUT_RATE_MAX) {
		DSI_ERROR("Speed too high %d\n", cfg->phy_parms.phy_hs_speed);
		ret = -1;
	}

	/* lane output clk, lane_rate / 2 */
	fout = cfg->phy_parms.phy_hs_speed / PHY_CLOCK_DIV;

	/* find fout range */
	size = ARRAY_SIZE(freq_range) - 1;

	DSI_DEBUG("size %d, fout %llu\n", size, fout);

	for (range = 0; range < size; range++) {
		if (((fout / 1000) >= freq_range[range].freq) &&
			((fout / 1000) < freq_range[range + 1].freq))
			break;
	}

	if (range > size){
		DSI_ERROR("input speed does not support, size:%d\n", size);
		return -1;
	}

	DSI_DEBUG("freq_range[%u].freq = %ul, p %d\n",
		range, freq_range[range].freq, freq_range[range].p);

	loop_div = fout * (freq_range[range].p) * PHY_INPUT_DIV_N /
		(PHY_INPUT_FREQ / PHY_QUOT_GEN);

	div_int = loop_div / PHY_QUOT_GEN * PHY_QUOT_GEN;
	m_int = loop_div / PHY_QUOT_GEN;

	if ((loop_div - div_int) >= (PHY_QUOT_GEN / 2)) {
		pll_m = m_int * 2 - 32 + 1;
		/* m_dec >= 0.5 ,neet to -0.5 */
		m_dec = (uint32_t)((loop_div - div_int) - (PHY_QUOT_GEN / 2));
	} else {
		pll_m = m_int * 2 - 32;
		m_dec = (uint32_t)(loop_div - div_int);
	}

	/* mpll_mint = pll_m */
	mpll_frac_quot = m_dec * (PHY_MPLL_COE / PHY_MPLL_COE_DIV) /
		(PHY_QUOT_GEN / PHY_MPLL_COE_DIV);

	pll_prg = 0; /* fixed config */

	DSI_DEBUG("cdphy pll cfg start!\n");
	DSI_DEBUG("loop_div %d, div_int %d, m_int %d m_dec %llu\n",
		loop_div, div_int, m_int, m_dec);
	DSI_DEBUG("pll_m %d, pll_mint %d, pll_n %d, N %d\n", pll_m, pll_m,
		PHY_INPUT_DIV_N - 1, PHY_INPUT_DIV_N);

	phy_pll_cfg0.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG0);
	phy_pll_cfg0.reg.cfg_pll_clksel = 1;
	phy_pll_cfg0.reg.cfg_pll_gmp_cntrl = freq_range[range].gmp_cntrl;
	phy_pll_cfg0.reg.cfg_pll_cpbias_cntrl = freq_range[range].cpibas_cntrl;
	phy_pll_cfg0.reg.cfg_pll_atb_sense_sel = 0;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG0, phy_pll_cfg0.val, DIRECT_WRITE);
	DSI_DEBUG("pll_clksel = %d\n", phy_pll_cfg0.reg.cfg_pll_clksel);
	DSI_DEBUG("pll_gmp_cntrl = %d\n", phy_pll_cfg0.reg.cfg_pll_gmp_cntrl);
	DSI_DEBUG("pll_cpbias_cntrl = %d\n", phy_pll_cfg0.reg.cfg_pll_cpbias_cntrl);
	DSI_DEBUG("pll_atb_sense_sel = %d\n", phy_pll_cfg0.reg.cfg_pll_atb_sense_sel);

	phy_pll_cfg1.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG1);
	phy_pll_cfg1.reg.cfg_mpll_prg_32 = 0;
	phy_pll_cfg1.reg.cfg_pll_n = (PHY_INPUT_DIV_N - 1);
	phy_pll_cfg1.reg.cfg_mpll_opmode = 16;
	phy_pll_cfg1.reg.cfg_pll_m = pll_m;
	phy_pll_cfg1.reg.cfg_pll_int_cntrl = 8;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG1, phy_pll_cfg1.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_prg_32 = %d\n", phy_pll_cfg1.reg.cfg_mpll_prg_32);
	DSI_DEBUG("pll_n = %d\n", phy_pll_cfg1.reg.cfg_pll_n);
	DSI_DEBUG("mpll_opmode = %d\n", phy_pll_cfg1.reg.cfg_mpll_opmode);
	DSI_DEBUG("pll_m = %d\n", phy_pll_cfg1.reg.cfg_pll_m);
	DSI_DEBUG("pll_int_cntrl = %d\n", phy_pll_cfg1.reg.cfg_pll_int_cntrl);

	phy_pll_cfg2.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG2);
	phy_pll_cfg2.reg.cfg_mpll_prg = (pll_prg & 0xffff);
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG2, phy_pll_cfg2.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_prg = 0x%x\n", phy_pll_cfg2.reg.cfg_mpll_prg);

	phy_pll_cfg3.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG3);
	phy_pll_cfg3.reg.cfg_pll_th3 = 1;
	phy_pll_cfg3.reg.cfg_pll_th2 = 10;
	phy_pll_cfg3.reg.cfg_pll_th1 = 18;
	phy_pll_cfg3.reg.cfg_pll_prop_cntrl = 20;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG3, phy_pll_cfg3.val, DIRECT_WRITE);
	DSI_DEBUG("pll_th3 = %d\n", phy_pll_cfg3.reg.cfg_pll_th3);
	DSI_DEBUG("pll_th2 = %d\n", phy_pll_cfg3.reg.cfg_pll_th2);
	DSI_DEBUG("pll_th1 = %d\n", phy_pll_cfg3.reg.cfg_pll_th1);
	DSI_DEBUG("pll_prop_cntrl = %d\n", phy_pll_cfg3.reg.cfg_pll_prop_cntrl);

	phy_pll_cfg4.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG4);
	phy_pll_cfg4.reg.cfg_pll_meas_iv = 0;
	phy_pll_cfg4.reg.cfg_pll_clkouten_left = 1;
	phy_pll_cfg4.reg.cfg_pll_vco_cntrl = freq_range[range].vco_cntrl;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG4, phy_pll_cfg4.val, DIRECT_WRITE);
	DSI_DEBUG("pll_meas_iv = %d\n", phy_pll_cfg4.reg.cfg_pll_meas_iv);
	DSI_DEBUG("pll_clkouten_left = %d\n", phy_pll_cfg4.reg.cfg_pll_clkouten_left);
	DSI_DEBUG("pll_vco_cntrl = %d\n", phy_pll_cfg4.reg.cfg_pll_vco_cntrl);

	phy_pll_cfg5.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG5);
	phy_pll_cfg5.reg.cfg_mpll_spread_type = 0;
	phy_pll_cfg5.reg.cfg_mpll_frac_en = 1;
	phy_pll_cfg5.reg.cfg_mpll_ssc_en = 0;
	phy_pll_cfg5.reg.cfg_mpll_fracn_update_en = 1;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG5, phy_pll_cfg5.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_spread_type = %d\n", phy_pll_cfg5.reg.cfg_mpll_spread_type);
	DSI_DEBUG("mpll_frac_en = %d\n", phy_pll_cfg5.reg.cfg_mpll_frac_en);
	DSI_DEBUG("mpll_ssc_en = %d\n", phy_pll_cfg5.reg.cfg_mpll_ssc_en);
	DSI_DEBUG("mpll_fracn_update_en = %d\n", phy_pll_cfg5.reg.cfg_mpll_fracn_update_en);

	phy_pll_cfg6.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG6);
	phy_pll_cfg6.reg.cfg_mpll_ssc_peak = 0;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG6, phy_pll_cfg6.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_ssc_peak = %d\n", phy_pll_cfg6.reg.cfg_mpll_ssc_peak);

	phy_pll_cfg7.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG7);
	phy_pll_cfg7.reg.cfg_mpll_stepsize = 0;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG7, phy_pll_cfg7.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_stepsize = %d\n", phy_pll_cfg7.reg.cfg_mpll_stepsize);

	phy_pll_cfg8.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG8);
	phy_pll_cfg8.reg.cfg_mpll_frac_quot = mpll_frac_quot;
	phy_pll_cfg8.reg.cfg_mpll_mint = pll_m;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG8, phy_pll_cfg8.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_frac_quot = %d\n", phy_pll_cfg8.reg.cfg_mpll_frac_quot);
	DSI_DEBUG("mpll_mint = %d\n", phy_pll_cfg8.reg.cfg_mpll_mint);

	phy_pll_cfg9.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG9);
	if (cfg->phy_parms.phy_hs_speed == 1360000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 2;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 3;
	} else if (cfg->phy_parms.phy_hs_speed == 640000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 1;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 3;
	} else if (cfg->phy_parms.phy_hs_speed == 204000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 0;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 1;
	} else {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 0;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 1;
	}
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG9, phy_pll_cfg9.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_frac_den = %d\n", phy_pll_cfg9.reg.cfg_mpll_frac_den);
	DSI_DEBUG("mpll_frac_rem = %d\n", phy_pll_cfg9.reg.cfg_mpll_frac_rem);

	return 0;
}

void dsi_hw_sctrl_pll_fracn_cfg_update_enable(struct dpu_hw_blk *hw, bool enable)
{
	dsi_wrap_sctrl_phy_pll_cfg5_t cfg;

	cfg.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG5);
	cfg.reg.cfg_mpll_fracn_update_en = enable;

	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG5, cfg.val, DIRECT_WRITE);
}

void dsi_hw_sctrl_pll_clk_sel(struct dpu_hw_blk *hw, bool enable)
{
	dsi_wrap_sctrl_phy_pll_cfg0_t phy_pll_cfg0;

	phy_pll_cfg0.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG0);
	phy_pll_cfg0.reg.cfg_pll_clksel = enable;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG0, phy_pll_cfg0.val, DIRECT_WRITE);
}

static void dsi_hw_sctrl_vg_set(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	uint32_t color_depth = 1;	/* rgb8bist */
	uint32_t hbp, hsa, hfp, vbp, vsa, vfp;
	dsi_wrap_sctrl_dsi_vg_cfg0_t vg_cfg0 = {0};
	dsi_wrap_sctrl_dsi_vg_cfg2_t vg_cfg2 = {0};
	dsi_wrap_sctrl_dsi_vg_cfg3_t vg_cfg3 = {0};
	dsi_wrap_sctrl_dsi_vg_cfg4_t vg_cfg4 = {0};
	dsi_wrap_sctrl_dsi_vg_cfg5_t vg_cfg5 = {0};
	dsi_wrap_sctrl_dsi_vg_te_mode_t vg_te_mode = {0};

	/* set source of IPI interface to vg */
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_IPI_IF_SEL, 1, DIRECT_WRITE);

	if (cfg->ctrl_mode == DSI_CMD_MODE) {
		hbp = hsa = hfp = vbp = vsa = vfp = 0;
	} else { /* video mode */
		hbp = cfg->timing.hbp;
		hsa = cfg->timing.hsa;
		hfp = cfg->timing.hfp;
		vbp = cfg->timing.vbp;
		vsa = cfg->timing.vsa;
		vfp = cfg->timing.vfp;
	}

	/* hbp, hsa */
	vg_cfg2.reg.cfg_dsi_vg_hsa = hsa;
	vg_cfg2.reg.cfg_dsi_vg_hbp = hbp;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_CFG2, vg_cfg2.val, DIRECT_WRITE);

	/* hfp, hact */
	vg_cfg3.reg.cfg_dsi_vg_hact = cfg->timing.hact;
	vg_cfg3.reg.cfg_dsi_vg_hfp = hfp;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_CFG3, vg_cfg3.val, DIRECT_WRITE);

	/* vbp, vsa */
	vg_cfg4.reg.cfg_dsi_vg_vsa = vsa;
	vg_cfg4.reg.cfg_dsi_vg_vbp = vbp;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_CFG4, vg_cfg4.val, DIRECT_WRITE);

	/* vfp, vact */
	vg_cfg5.reg.cfg_dsi_vg_vact = cfg->timing.vact;
	vg_cfg5.reg.cfg_dsi_vg_vfp = vfp;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_CFG5, vg_cfg5.val, DIRECT_WRITE);

	if (cfg->ctrl_mode == DSI_CMD_MODE) {
		/* vg te mode */
		if (cfg->vg_te_mode == VG_TE_DDIC) {
			vg_te_mode.reg.cfg_vg_ddic_te_en = 1;
		} else if (cfg->vg_te_mode == VG_TE_IN_BIND) {
			vg_te_mode.reg.cfg_vg_auto_tear_en = 1;
		}
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_TE_MODE, vg_te_mode.val, DIRECT_WRITE);
	}

	switch (cfg->pixel_fomat) {
	case DSI_FMT_RGB666:
		color_depth = 0;
		break;
	case DSI_FMT_RGB888:
		color_depth = 1;
		break;
	case DSI_FMT_RGB101010:
		color_depth = 2;
		break;
	default:
		DSI_INFO("DSI VG mode does not support this pixel format: %d\n",
				cfg->pixel_fomat);
		color_depth = 1;
		break;
	}

	vg_cfg0.reg.cfg_dsi_vg_en = 1;
	vg_cfg0.reg.cfg_dsi_vg_opmode = cfg->ctrl_mode;
	vg_cfg0.reg.cfg_dsi_vg_color_depth = color_depth;
	vg_cfg0.reg.cfg_dsi_vg_dpmode = cfg->vg_dpmode;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_VG_CFG0, vg_cfg0.val, DIRECT_WRITE);
}

void dsi_hw_sctrl_init_phy_pre(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	dsi_wrap_sctrl_phy_top_if_cfg_t phy_top_if_cfg = {0};

	if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC) {
		phy_top_if_cfg.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_TOP_IF_CFG);
		if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY)
			phy_top_if_cfg.reg.cfg_phy_forcetxstopmode_dck = 1;

		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode0 =
			cfg->phy_parms.lanes_num >= DSI_PHY_1LANE ? 1 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode0;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode1 =
			cfg->phy_parms.lanes_num >= DSI_PHY_2LANE ? 1 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode1;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode2 =
			cfg->phy_parms.lanes_num >= DSI_PHY_3LANE ? 1 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode2;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode3 =
			cfg->phy_parms.lanes_num >= DSI_PHY_4LANE ? 1 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode3;

		phy_top_if_cfg.reg.cfg_phy_mode = cfg->phy_parms.phy_type;
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_TOP_IF_CFG,
				phy_top_if_cfg.val, DIRECT_WRITE);

		dsi_hw_sctrl_phy_pll_config(hw, cfg);

	} else {
		DSI_ERROR("no need to deal with phy type: %d\n", cfg->phy_parms.phy_sel);
	}
}

void dsi_hw_sctrl_init_phy(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	dsi_wrap_sctrl_phy_top_if_cfg_t phy_top_if_cfg = {0};
	dsi_wrap_sctrl_dsi_ipi_if_sel_t ipi_if_sel = {0};
	dsi_wrap_sctrl_phy_pll_cfg1_t pll_cfg1 = {0};

	if (cfg->phy_parms.phy_sel == SNPS_CDPHY_ASIC) {
		phy_top_if_cfg.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_TOP_IF_CFG);
		if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY)
			phy_top_if_cfg.reg.cfg_phy_forcetxstopmode_dck = 0;

		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode0 =
			cfg->phy_parms.lanes_num >= DSI_PHY_1LANE ? 0 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode0;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode1 =
			cfg->phy_parms.lanes_num >= DSI_PHY_2LANE ? 0 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode1;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode2 =
			cfg->phy_parms.lanes_num >= DSI_PHY_3LANE ? 0 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode2;
		phy_top_if_cfg.reg.cfg_phy_forcetxstopmode3 =
			cfg->phy_parms.lanes_num >= DSI_PHY_4LANE ? 0 : phy_top_if_cfg.reg.cfg_phy_forcetxstopmode3;
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_TOP_IF_CFG,
				phy_top_if_cfg.val, DIRECT_WRITE);

		pll_cfg1.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG1);
		pll_cfg1.reg.cfg_pll_gp_clken = cfg->ipi_clk_from_phy;
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG1, pll_cfg1.val, DIRECT_WRITE);
	}

	ipi_if_sel.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_DSI_IPI_IF_SEL);
	ipi_if_sel.reg.cfg_dsi_ipi_if_sel = (cfg->vg_en ? 1 : 0);
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_IPI_IF_SEL,
			ipi_if_sel.val, DIRECT_WRITE);

	/* doze ctrl */
	if (cfg->lp_ctrl.doze_ctrl)
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_DOZE_CTRL, 0, DIRECT_WRITE);
	else
		DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_DSI_DOZE_CTRL, 1, DIRECT_WRITE);
}

int dsi_hw_sctrl_phy_pclk_check(struct dpu_hw_blk *hw)
{
	return g_phy_pclk_en_status[hw->blk_id];
}

void __maybe_unused dsi_hw_sctrl_phy_pclk_en(struct dpu_hw_blk *hw, bool enable)
{

	dsi_top_sctrl_dsi0_clkgate_set_t dsi_clkgate_set = {0};
	dsi_top_sctrl_dsi0_clkgate_clr_t dsi_clkgate_clr = {0};
	uint32_t reg_offset;
	int32_t blk_id;

	blk_id = hw->blk_id;

	if (!g_phy_pclk_ctrl_en)
		return;

	if (g_phy_pclk_en_status[blk_id] == enable) {
		DSI_WARN("%s phy pclk duplicate", enable ? "enable" : "disable");
		return;
	}

	if (enable) {
		if (blk_id == 0)
			reg_offset = DSI_TOP_SCTRL_DSI0_CLKGATE_SET;
		else
			reg_offset = DSI_TOP_SCTRL_DSI1_CLKGATE_SET;

		dsi_clkgate_set.val = DPU_REG_READ(hw, reg_offset);
		dsi_clkgate_set.reg.gt_pclk_dsi_phy0 = 1;
		DPU_REG_WRITE(hw, reg_offset, dsi_clkgate_set.val, DIRECT_WRITE);

		g_phy_pclk_en_status[blk_id] = 1;
	} else {
		if (blk_id == 0)
			reg_offset = DSI_TOP_SCTRL_DSI0_CLKGATE_CLR;
		else
			reg_offset = DSI_TOP_SCTRL_DSI1_CLKGATE_CLR;

		dsi_clkgate_clr.val = DPU_REG_READ(hw, reg_offset);
		dsi_clkgate_clr.reg.gt_pclk_dsi_phy0 = 1;
		DPU_REG_WRITE(hw, reg_offset, dsi_clkgate_clr.val, DIRECT_WRITE);

		g_phy_pclk_en_status[blk_id] = 0;
	}
}

int dsi_hw_sctrl_wait_phy_ready(struct dpu_hw_blk *hw, struct dsi_phy_cfg *cfg)
{
	dsi_wrap_sctrl_phy_status_0_t phy_status_0 = {0};
	dsi_wrap_sctrl_phy_status_1_t phy_status_1 = {0};
	uint32_t value;
	int ret;

	if (cfg->phy_type == DSI_PHY_TYPE_DPHY)
		phy_status_1.reg.cfg_stopstate_dck = 1;
	else /* DSI_PHY_TYPE_CPHY */
		phy_status_1.reg.cfg_stopstate_dck = 0;

	phy_status_1.reg.cfg_stopstate0 = cfg->lanes_num >= DSI_PHY_1LANE ? 1 : 0;
	phy_status_1.reg.cfg_stopstate1 = cfg->lanes_num >= DSI_PHY_2LANE ? 1 : 0;
	phy_status_1.reg.cfg_stopstate2 = cfg->lanes_num >= DSI_PHY_3LANE ? 1 : 0;
	phy_status_1.reg.cfg_stopstate3 = cfg->lanes_num >= DSI_PHY_4LANE ? 1 : 0;

	phy_status_0.reg.cfg_phy_ready = 1;
	phy_status_0.reg.cfg_pll_lock = 1;

	DSI_DEBUG("wait phy status1: 0x%x, phy status0: 0x%x\n",
			phy_status_1.val, phy_status_0.val);

	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_1, value,
			((value & phy_status_1.val) == phy_status_1.val), 100, 25000);
	if (ret < 0) {
		DSI_ERROR("wait phy stopstate timeout, need value 0x%x but got 0x%x\n",
				phy_status_1.val, value);
		return -1;
	} else {
		DSI_DEBUG("wait successfully, got phy_status_1 0x%x\n", value);
	}

	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
			((value & phy_status_0.val) == phy_status_0.val), 100, 25000);
	if (ret < 0) {
		DSI_ERROR("wait phy ready timeout, need value 0x%x but got 0x%x\n",
				phy_status_0.val, value);
		return -1;
	} else {
		DSI_DEBUG("wait successfully, got phy_status_0 0x%x\n", value);
	}

	return 0;
}

void dsi_hw_sctrl_vg_en(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	DSI_DEBUG("dsi vg_en %u\n", cfg->vg_en);

	if (cfg->vg_en) {
		dsi_hw_sctrl_vg_set(hw, cfg);
	}
}

void dsi_hw_sctrl_deinit(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	/* TODO */
}

void dsi_hw_sctrl_dyn_mipi_phy_pll_config(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	dsi_wrap_sctrl_phy_pll_cfg6_t phy_pll_cfg6 = {0};
	dsi_wrap_sctrl_phy_pll_cfg7_t phy_pll_cfg7 = {0};
	dsi_wrap_sctrl_phy_pll_cfg8_t phy_pll_cfg8 = {0};
	dsi_wrap_sctrl_phy_pll_cfg9_t phy_pll_cfg9 = {0};
	int loop_div, m_int, div_int;
	uint64_t fout, mpll_frac_quot, m_dec;
	uint8_t  size, range;
	uint16_t pll_m;

	/* lane output clk, lane_rate / 2 */
	fout = cfg->phy_parms.phy_hs_speed / PHY_CLOCK_DIV;

	/* find fout range */
	size = ARRAY_SIZE(freq_range) - 1;

	for (range = 0; range < size; range++) {
		if (((fout / 1000) > freq_range[range].freq) &&
			((fout / 1000) < freq_range[range + 1].freq))
			break;
	}

	if (range > size){
		DSI_ERROR("input speed does not support, size:%d\n", size);
		// return -1;
	}

	loop_div = fout * (freq_range[range].p) * PHY_INPUT_DIV_N /
		(PHY_INPUT_FREQ / PHY_QUOT_GEN);

	div_int = loop_div / PHY_QUOT_GEN * PHY_QUOT_GEN;
	m_int = loop_div / PHY_QUOT_GEN;

	if ((loop_div - div_int) >= (PHY_QUOT_GEN / 2)) {
		pll_m = m_int * 2 - 32 + 1;
		/* m_dec >= 0.5 ,neet to -0.5 */
		m_dec = (uint32_t)((loop_div - div_int) - (PHY_QUOT_GEN / 2));
	} else {
		pll_m = m_int * 2 - 32;
		m_dec = (uint32_t)(loop_div - div_int);
	}

	/* mpll_mint = pll_m */
	mpll_frac_quot = m_dec * (PHY_MPLL_COE / PHY_MPLL_COE_DIV) /
		(PHY_QUOT_GEN / PHY_MPLL_COE_DIV);

	phy_pll_cfg6.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG6);
	phy_pll_cfg6.reg.cfg_mpll_ssc_peak = 0;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG6, phy_pll_cfg6.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_ssc_peak = %d\n", phy_pll_cfg6.reg.cfg_mpll_ssc_peak);

	phy_pll_cfg7.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG7);
	phy_pll_cfg7.reg.cfg_mpll_stepsize = 0;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG7, phy_pll_cfg7.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_stepsize = %d\n", phy_pll_cfg7.reg.cfg_mpll_stepsize);

	phy_pll_cfg8.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG8);
	phy_pll_cfg8.reg.cfg_mpll_frac_quot = mpll_frac_quot;
	phy_pll_cfg8.reg.cfg_mpll_mint = pll_m;
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG8, phy_pll_cfg8.val, DIRECT_WRITE);

	phy_pll_cfg9.val = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG9);
	if (cfg->phy_parms.phy_hs_speed == 1360000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 2;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 3;
	} else if (cfg->phy_parms.phy_hs_speed == 640000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 1;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 3;
	} else if (cfg->phy_parms.phy_hs_speed == 204000000) {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 0;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 1;
	} else {
		phy_pll_cfg9.reg.cfg_mpll_frac_rem = 0;
		phy_pll_cfg9.reg.cfg_mpll_frac_den = 1;
	}
	DPU_REG_WRITE(hw, DSI_WRAP_SCTRL_PHY_PLL_CFG9, phy_pll_cfg9.val, DIRECT_WRITE);
	DSI_DEBUG("mpll_frac_den = %d\n", phy_pll_cfg9.reg.cfg_mpll_frac_den);
	DSI_DEBUG("mpll_frac_rem = %d\n", phy_pll_cfg9.reg.cfg_mpll_frac_rem);
}

int dsi_hw_sctrl_dyn_freq_wait_pll_lock(struct dpu_hw_blk *hw)
{
	int ret;
	uint32_t value;
	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
			(value & DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK), 50, 400);
	if (ret < 0)
		DSI_ERROR("wait sctrl pll lock timeout, value 0x%x!\n", value);
	return ret;
}

int dsi_hw_sctrl_dyn_freq_wait_pll_unlock(struct dpu_hw_blk *hw)
{
	int ret;
	uint32_t value;
	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
			((value & DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK) == 0), 50, 400);
	if (ret < 0)
		DSI_ERROR("wait sctrl pll unlock timeout, value 0x%x!\n", value);
	return ret;
}

int dsi_hw_sctrl_deep_lp11_check(struct dpu_hw_blk *hw, bool enter)
{
	int ret;
	uint32_t value, mask, expect_val;
	int delay_us = 5, timeout_us = 30;

	mask = DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK |
			DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK;
	if (enter) {
		expect_val = 0;
		delay_us = 1;
		timeout_us = 1;
	} else {
		expect_val = mask;
		delay_us = 5;
		timeout_us = 1000;
	}
	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
			((value & mask) == expect_val), delay_us, timeout_us);
	if (ret < 0)
		DSI_ERROR("wait deep lp11 %s failed, value 0x%x!\n",
				enter ? "enter" : "exit", value);
	return ret;
}

int dsi_hw_sctrl_deep_lp11_status(struct dpu_hw_blk *hw)
{
	int ret;
	uint32_t value, mask;
	uint32_t enter_val, exit_val;

	mask = DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK |
			DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK;
	enter_val = 0;
	exit_val = mask;

	value = DPU_REG_READ(hw, DSI_WRAP_SCTRL_PHY_STATUS_0);
	if ((value & mask) == enter_val) {
		ret = 1;
	} else if ((value & mask) == exit_val) {
		ret = 0;
	} else {
		DSI_WARN("deep_lp11 status 0x%x\n", value);
		ret = -1;
	}

	return ret;
}

int dsi_hw_sctrl_dyn_freq_wait_phy_ready(struct dpu_hw_blk *hw)
{
	int ret;
	uint32_t value;
	ret = DPU_READ_POLL_TIMEOUT(hw, DSI_WRAP_SCTRL_PHY_STATUS_0, value,
			(value & DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK), 1000, 25000);
	if (ret < 0)
		DSI_ERROR("wait phy ready timeout, value 0x%x!\n", value);
	return ret;
}

int dsi_hw_sctrl_ohsync_set(struct dpu_hw_blk *wrap_hw, struct ohsync_parms *ohsync)
{
	dsi_wrap_sctrl_dsi_ohsync_cfg0_t dsi_ohsync_cfg0 = {0};
	dsi_wrap_sctrl_dsi_ohsync_cfg1_t dsi_ohsync_cfg1 = {0};

	dsi_ohsync_cfg1.reg.cfg_ohsync_len = ohsync->ohsync_len;
	dsi_ohsync_cfg1.reg.cfg_ohsync_delay_pix_num = ohsync->delay_pix_num;

	dsi_ohsync_cfg0.reg.cfg_ohsync_enable = ohsync->ohsync_en;
	dsi_ohsync_cfg0.reg.cfg_ohsync_polar = ohsync->polar;
	dsi_ohsync_cfg0.reg.cfg_ohsync_delay_ind = ohsync->delay_line;

	DPU_REG_WRITE(wrap_hw, DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1, dsi_ohsync_cfg1.val, DIRECT_WRITE);
	DPU_REG_WRITE(wrap_hw, DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0, dsi_ohsync_cfg0.val, DIRECT_WRITE);

	return 0;
}
