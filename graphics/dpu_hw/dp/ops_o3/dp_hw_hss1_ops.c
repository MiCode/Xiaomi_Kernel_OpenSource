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

#include "dp_hw_hss1_ops.h"
#include "dpu_reg_ops.h"
#include "dp_hw_hss1_crg.h"

/* read poll delay */
#define DIV_DONE_POLL_DELAY_US                              10
#define DIV_DONE_POLL_TIMEOUT_US                            100

/* MEDIA1_CRG reg configuration */
#define MEDIA1_CRG_CLKGT0_OFFSET                            0x820
#define GT_CLK_DPU_DP_IPI_3_SHIFT                           25
#define GT_CLK_DPU_DP_IPI_2_SHIFT                           24
#define GT_CLK_DPU_DP_IPI_1_SHIFT                           23
#define GT_CLK_DPU_DP_IPI_0_SHIFT                           22

void dp_hw_hss1_dptx_reset(struct dpu_hw_blk *hw)
{
	hss1_crg_rst0_clr_t clr;

	clr.reg.ip_rst_dptx_vcc_n = 0x1;
	clr.reg.ip_prst_dptx_sctrl_n = 0x1;
	clr.reg.ip_prst_dptx_trng_n = 0x1;

	DP_REG_WRITE(hw, HSS1_CRG_RST0_CLR, clr.val);
}

void dp_hw_hss1_dptx_clear_reset(struct dpu_hw_blk *hw)
{
	hss1_crg_rst0_set_t rst;

	rst.reg.ip_rst_dptx_vcc_n = 0x1;
	rst.reg.ip_prst_dptx_sctrl_n = 0x1;
	rst.reg.ip_prst_dptx_trng_n = 0x1;

	DP_REG_WRITE(hw, HSS1_CRG_RST0_SET, rst.val);
}

void dp_hw_hss1_dptx_clock_gate_on(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt0_set_t clk_gt;

	clk_gt.reg.gt_pclk_dptx_controller_apb0 = 0x1;
	clk_gt.reg.gt_clk_dptx_controller_aux16mhz = 0x1;
	clk_gt.reg.gt_pclk_dptx_sctrl_apb1 = 0x1;
	clk_gt.reg.gt_pclk_dptx_messagebus = 0x1;

	DP_REG_WRITE(hw, HSS1_CRG_CLKGT0_SET, clk_gt.val);
}

void dp_hw_hss1_dptx_clock_gate_off(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt0_clr_t clk_gt;

	clk_gt.reg.gt_pclk_dptx_controller_apb0 = 0x1;
	clk_gt.reg.gt_clk_dptx_controller_aux16mhz = 0x1;
	clk_gt.reg.gt_pclk_dptx_sctrl_apb1 = 0x1;
	clk_gt.reg.gt_pclk_dptx_messagebus = 0x1;

	DP_REG_WRITE(hw, HSS1_CRG_CLKGT0_CLR, clk_gt.val);
}

void dp_hw_hss1_trng_clock_gate_on(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt2_set_t clk_gt;

	clk_gt.reg.gt_pclk_dptx_trng_apb3 = 0x1;
	clk_gt.reg.gt_pclk_dptx_trng_abrg_slv = 0x1;

	dpu_sec_wirte_dp(HSS1_CRG, HSS1_CRG_CLKGT2_SET, clk_gt.val);
}

void dp_hw_hss1_trng_clock_gate_off(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt2_clr_t clk_gt;

	clk_gt.reg.gt_pclk_dptx_trng_apb3 = 0x1;
	clk_gt.reg.gt_pclk_dptx_trng_abrg_slv = 0x1;

	dpu_sec_wirte_dp(HSS1_CRG, HSS1_CRG_CLKGT2_CLR, clk_gt.val);
}

void dp_hw_hss1_esm_clock_gate_on(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt2_set_t clk_gt;

	clk_gt.reg.gt_aclk_dptx_esm = 0x1;
	clk_gt.reg.gt_pclk_dptx_esm_apb2 = 0x1;

	dpu_sec_wirte_dp(HSS1_CRG, HSS1_CRG_CLKGT2_SET, clk_gt.val);
}

void dp_hw_hss1_esm_clock_gate_off(struct dpu_hw_blk *hw)
{
	hss1_crg_clkgt2_clr_t clk_gt;

	clk_gt.reg.gt_aclk_dptx_esm = 0x1;
	clk_gt.reg.gt_pclk_dptx_esm_apb2 = 0x1;

	dpu_sec_wirte_dp(HSS1_CRG, HSS1_CRG_CLKGT2_CLR, clk_gt.val);
}

int dp_hw_hss1_esm_trng_clock_gate_on(struct dpu_hw_blk *hw)
{
	uint32_t div_done_mask;
	uint32_t value;
	int ret;

	dp_hw_hss1_trng_clock_gate_on(hw);
	dp_hw_hss1_esm_clock_gate_on(hw);

	div_done_mask = BITS_MASK(HSS1_CRG_CLKST3_DIV_DONE_ACLK_DPTX_ESM_SHIFT, 1);

	/* wait for aclk_dptx_esm stable */
	ret = DP_READ_POLL_TIMEOUT(hw, HSS1_CRG_CLKST3, value,
			((value & div_done_mask) != 0),
			DIV_DONE_POLL_DELAY_US, DIV_DONE_POLL_TIMEOUT_US);
	if (ret < 0) {
		DP_ERROR("reply timeout for aclk_dptx_esm stable, value = 0x%x\n", value);
		goto exit;
	}

	return 0;
exit:
	dp_hw_hss1_esm_trng_clock_gate_off(hw);
	return -EBUSY;
}

void dp_hw_hss1_esm_trng_clock_gate_off(struct dpu_hw_blk *hw)
{
	dp_hw_hss1_trng_clock_gate_off(hw);
	dp_hw_hss1_esm_clock_gate_off(hw);
}

void _dp_hw_hss1_ipi_clock_gate_on(struct dpu_hw_blk *hw, struct dpu_hw_blk *media1_hw)
{
	/* BMRW, hss1_crg, ipi div pre clock gate */
	hss1_crg_clkdiv4_t clk_div;
	clk_div.reg.sc_gt_clk_hss12dpu_dp_ipi0 = 0x1;
	DP_REG_WRITE(hw, HSS1_CRG_CLKDIV4, (HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_MASK << 16 | clk_div.val));

	/* SCR, hss1_crg, ipi clock gate */
	hss1_crg_clkgt1_set_t clk_gt;
	clk_gt.reg.gt_clk_hss12dpu_dp_ipi0 = 0x1;
	DP_REG_WRITE(hw, HSS1_CRG_CLKGT1_SET, clk_gt.val);

	/* SCR, media1_crg, ipi clock gate */
	DP_REG_WRITE(media1_hw, MEDIA1_CRG_CLKGT0_OFFSET, BIT(GT_CLK_DPU_DP_IPI_0_SHIFT));
}

void _dp_hw_hss1_ipi_clock_gate_off(struct dpu_hw_blk *hw, struct dpu_hw_blk *media1_hw)
{
	/* SCR, media1_crg, ipi clock gate */
	DP_REG_WRITE(media1_hw, MEDIA1_CRG_CLKGT0_OFFSET + 0x4, BIT(GT_CLK_DPU_DP_IPI_0_SHIFT));

	/* SCR, hss1_crg, ipi clock gate */
	hss1_crg_clkgt1_clr_t clk_gt;
	clk_gt.reg.gt_clk_hss12dpu_dp_ipi0 = 0x1;
	DP_REG_WRITE(hw, HSS1_CRG_CLKGT1_CLR, clk_gt.val);

	/* BMRW, hss1_crg, ipi div pre clock gate */
	hss1_crg_clkdiv4_t clk_div;
	clk_div.reg.sc_gt_clk_hss12dpu_dp_ipi0 = 0;
	DP_REG_WRITE(hw, HSS1_CRG_CLKDIV4, (HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_MASK << 16 | clk_div.val));
}

int dp_hw_hss1_set_ipi_clock_div_ratio(struct dpu_hw_blk *hw, uint32_t div_ratio)
{
	uint32_t val;
	int ret;

	/* BMRW, hss1_crg, ipi div */
	hss1_crg_clkdiv4_t clk_div;
	clk_div.reg.div_clk_hss12dpu_dp_ipi0 = div_ratio -1;
	DP_REG_WRITE(hw, HSS1_CRG_CLKDIV4, (HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_MASK << 16 | clk_div.val));

	ret = DPU_READ_POLL_TIMEOUT(hw, HSS1_CRG_CLKST3, val,
			val & BIT(HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_SHIFT),
			DIV_DONE_POLL_DELAY_US, DIV_DONE_POLL_TIMEOUT_US);
	if (ret < 0) {
		DP_ERROR("timeout in waiting for dp_ipi0 clock div ratio stable\n");
		return ret;
	}

	return 0;
}
