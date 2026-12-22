// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <linux/clk.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/regulator/consumer.h>
#include <linux/slab.h>
#include <linux/syscore_ops.h>
#include <linux/types.h>
#include <linux/version.h>
#include "soc/xring/pm_comm.h"
#include "dt-bindings/xring/xr-o3-clock.h"
#include "dt-bindings/xring/xr-clk-vote.h"
#include <lms_crg.h>
#include <lpis_crg.h>
#include "hss1_crg.h"
#include "hss2_crg.h"
#include "hss2_sub_crg.h"
#include "peri_crg.h"
#include "media1_crg.h"
#include "media1_ctrl.h"
#include "media2_crg.h"
#include "media2_subchip_crg.h"
#include "pmic/sys_crg.h"
#include "pmic/pmic_ctrl.h"
#include "clk_resource.h"

#include "dt-bindings/xring/common/pm/include/sys_doze.h"
#include <ip_regulator_define.h>

#include "clk.h"
#include "clk-xring-cfg.h"
#include "xr-dvs-cfg.h"

static struct clk_hw **g_hws;


static struct clk_pll_cfg_table ppll0_cfg = {
	.pll_id = XR_PPLL0,
	.vote_en = {PERI_CRG_PPLL0_VOTE_EN, PERI_CRG_PPLL0_VOTE_EN_PPLL0_VOTE_EN_SHIFT},
	.lock_ctrl = {PERI_CRG_PLL_LOCK_STATE, PERI_CRG_PLL_LOCK_STATE_PLL0_LOCK_STATE_SHIFT},
};

static struct clk_pll_cfg_table ppll1_cfg = {
	.pll_id = XR_PPLL1,
	.vote_en = {PERI_CRG_PPLL1_VOTE_EN, PERI_CRG_PPLL1_VOTE_EN_PPLL1_VOTE_EN_SHIFT},
	.lock_ctrl = {PERI_CRG_PLL_LOCK_STATE, PERI_CRG_PLL_LOCK_STATE_PLL1_LOCK_STATE_SHIFT},
};

static struct clk_pll_cfg_table ppll2_cfg = {
	.pll_id = XR_PPLL2,
	.vote_en = {PERI_CRG_PPLL2_VOTE_EN, PERI_CRG_PPLL2_VOTE_EN_PPLL2_VOTE_EN_SHIFT},
	.lock_ctrl = {PERI_CRG_PLL_LOCK_STATE, PERI_CRG_PLL_LOCK_STATE_PLL2_LOCK_STATE_SHIFT},
};

static struct clk_pll_cfg_table ppll3_cfg = {
	.pll_id = XR_PPLL3,
	.vote_en = {PERI_CRG_PPLL3_VOTE_EN, PERI_CRG_PPLL3_VOTE_EN_PPLL3_VOTE_EN_SHIFT},
	.lock_ctrl = {PERI_CRG_PLL_LOCK_STATE, PERI_CRG_PLL_LOCK_STATE_PLL3_LOCK_STATE_SHIFT},
};

static struct clk_pll_cfg_table pcie_pll_cfg = {
	.pll_id = XR_PCIE_PLL,
	.vote_en = {HSS2_SUB_CRG_PLL_VOTE_EN_PCIE_PLL, HSS2_SUB_CRG_PLL_VOTE_EN_PCIE_PLL_PLL_VOTE_EN_PCIE_PLL_SHIFT},
	.lock_ctrl = {HSS2_SUB_CRG_PLL_LOCK_STATE, HSS2_SUB_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_PCIE_PLL_SHIFT},
};

static struct clk_pll_cfg_table eth_pll_cfg = {
	.pll_id = XR_ETH_PLL,
	.vote_en = {HSS2_SUB_CRG_PLL_VOTE_EN_ETH_PLL, HSS2_SUB_CRG_PLL_VOTE_EN_ETH_PLL_PLL_VOTE_EN_ETH_PLL_SHIFT},
	.lock_ctrl = {HSS2_SUB_CRG_PLL_LOCK_STATE, HSS2_SUB_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_ETH_PLL_SHIFT},
};

static struct clk_pll_cfg_table dsi_pll0_cfg = {
	.pll_id = XR_DSI_PLL0,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DSI_PLL0, HSS1_CRG_PLL_VOTE_EN_DSI_PLL0_PLL_VOTE_EN_DSI_PLL0_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL0_SHIFT},
};

static struct clk_pll_cfg_table dsi_pll1_cfg = {
	.pll_id = XR_DSI_PLL1,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DSI_PLL1, HSS1_CRG_PLL_VOTE_EN_DSI_PLL1_PLL_VOTE_EN_DSI_PLL1_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL1_SHIFT},
};

static struct clk_pll_cfg_table dp_pll0_cfg = {
	.pll_id = XR_DP_PLL0,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DP_PLL0, HSS1_CRG_PLL_VOTE_EN_DP_PLL0_PLL_VOTE_EN_DP_PLL0_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL0_SHIFT},
};

static struct clk_pll_cfg_table dp_pll1_cfg = {
	.pll_id = XR_DP_PLL1,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DP_PLL1, HSS1_CRG_PLL_VOTE_EN_DP_PLL1_PLL_VOTE_EN_DP_PLL1_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL1_SHIFT},
};

static struct clk_pll_cfg_table dp_pll2_cfg = {
	.pll_id = XR_DP_PLL2,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DP_PLL2, HSS1_CRG_PLL_VOTE_EN_DP_PLL2_PLL_VOTE_EN_DP_PLL2_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL2_SHIFT},
};

static struct clk_pll_cfg_table dp_pll3_cfg = {
	.pll_id = XR_DP_PLL3,
	.vote_en = {HSS1_CRG_PLL_VOTE_EN_DP_PLL3, HSS1_CRG_PLL_VOTE_EN_DP_PLL3_PLL_VOTE_EN_DP_PLL3_SHIFT},
	.lock_ctrl = {HSS1_CRG_PLL_LOCK_STATE, HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL3_SHIFT},
};
/* output rate must be decreasing sequence */
static const struct clk_pll_rate_table ppll0_rate_table[] = {
	{
		.output_rate = 1344000000,
	},
};

static const struct clk_pll_rate_table ppll1_rate_table[] = {
	{
		.output_rate = 1190400000,
	},
};

/* output rate must be decreasing sequence */
static const struct clk_pll_rate_table ppll2_rate_table[] = {
	{
		.output_rate = 1459200000,
	},
};

static const struct clk_pll_rate_table ppll3_rate_table[] = {
	{
		.output_rate = 960000000,
	},
};

static const struct clk_pll_rate_table pcie_pll_rate_table[] = {
	{
		.output_rate = 100000000,
	},
};

/* ======== Generated Mux Sel Array START,Do not modify by hand! ======== */

static const char * const clk_hss12dpu_dsi_ipi0_mux_sels[] = {
	"clk_dsi_cdphy0_gpclk",	"clk_hss12dpu_dsi_ipi0_div",
};

static const char * const clk_hss12dpu_dsi_ipi1_mux_sels[] = {
	"clk_dsi_cdphy1_gpclk",	"clk_hss12dpu_dsi_ipi1_div",
};

static const char * const clk_hss2_sdio_mux_sels[] = {
	"clk_hss2_sdio_div_gpll",	"clk_hss2_sdio_div_ppll1",
};

static const char * const clk_isp_func1_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_isp_func2_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_isp_func3_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_isp_mcu_func_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll3_media2_sc_gt",
};

static const char * const clk_venc_core_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_media2_noc_data_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_media2_noc_cfg_sw_sels[] = {
	"clk_ppll0_media2_sc_gt",	"clk_gpll_media2_sc_gt",
	"clk_ppll1_media2_sc_gt",	"clk_ppll2_media2_sc_gt",
};

static const char * const clk_peri_timer0_mux_sels[] = {
	"clk_timer_h_ini",	"clkin_ref_peri",
};

static const char * const clk_peri_timer1_mux_sels[] = {
	"clk_timer_h_ini",	"clkin_ref_peri",
};

static const char * const clk_peri_timer2_mux_sels[] = {
	"clk_timer_h_ini",	"clkin_ref_peri",
};

static const char * const clk_peri_timer3_mux_sels[] = {
	"clk_timer_h_ini",	"clkin_ref_peri",
};

static const char * const clk_debug_apb_sw_sels[] = {
	"clk_gpll_peri",	"clk_sys_peri",	"clk_lppll_peri",
};

static const char * const clk_debug_trace_sw_sels[] = {
	"clk_gpll_peri",	"clk_sys_peri",	"clk_lppll_peri",
};

static const char * const clk_xctrl_ddr_sw_sels[] = {
	"clk_gpll_peri",	"clk_sys_peri",	"clk_lppll_peri",
};

static const char * const clk_xctrl_cpu_sw_sels[] = {
	"clk_gpll_peri",	"clk_sys_peri",	"clk_lppll_peri",
};

static const char * const clk_cpu_bus_sw_sels[] = {
	"clk_gpll_peri",	"clk_sys_peri",	"clk_lppll_peri",
};

static const char * const clk_cam1_mux_sels[] = {
	"clk_cam1_38p4_div",	"clk_cam1_lppll_div",
};

static const char * const clk_cam2_mux_sels[] = {
	"clk_cam1_38p4_div",	"clk_cam1_lppll_div",
};

static const char * const clk_cam3_mux_sels[] = {
	"clk_cam1_38p4_div",	"clk_cam1_lppll_div",
};

static const char * const clk_cam4_mux_sels[] = {
	"clk_cam1_38p4_div",	"clk_cam1_lppll_div",
};

static const char * const clk_dpu_veu_sw_sels[] = {
	"clk_ppll0_media1",	"clk_gpll_media1",	"clk_ppll2_media1",	"clk_ppll3_media1",
};

static const char * const clk_vdec_core_sw_sels[] = {
	"clk_ppll1_media1",	"clk_gpll_media1",	"clk_ppll2_media1",	"clk_ppll3_media1",
};

static const char * const clk_media1_noc_data_sw_sels[] = {
	"clk_ppll1_media1",	"clk_gpll_media1",	"clk_ppll2_media1",	"clk_ppll3_media1",
};

static const char * const pclk_media1_sys_cfg_sw_sels[] = {
	"clk_ppll1_media1",	"clk_gpll_media1",	"clk_ppll2_media1",	"clk_ppll3_media1",
};

static const char * const clk_lms_cam_mux_sels[] = {
	"clk_lppll",	"clk_lp32kpll",
};

static const char * const clk_lms_cam5_mux_sels[] = {
	"clk_cam_fixed_div",	"clk_cam_div",
};

static const char * const clk_lms_cam6_mux_sels[] = {
	"clk_cam_fixed_div",	"clk_cam_div",
};

/***************** dvfs feature reserved ******************/
/* isp */
static const struct dvfs_cfg ispfunc1_dvfs_cfg = { { 0, 396800, 557056, 595200, 729600 }, { 0, 1, 2, 3, 4 },
						5, 595200, 1 };
static const struct dvfs_cfg ispfunc2_dvfs_cfg = { { 0, 278530, 396800, 595200, 729600 }, { 0, 1, 2, 3, 4 },
						5, 595200, 1 };
static const struct dvfs_cfg ispfunc3_dvfs_cfg = { { 0, 278530, 396800, 595200, 729600 }, { 0, 1, 2, 3, 4 },
						5, 595200, 1 };

/* venc */
static const struct dvfs_cfg venc_dvfs_cfg = { { 0, 167117, 334234, 729600, 1190400 }, { 0, 1, 2, 3, 4 },
						5, 1190400, 1 };
/* vdec */
static const struct dvfs_cfg vdec_dvfs_cfg = { { 0, 139264, 238740, 595200, 960000 }, { 0, 1, 2, 3, 4 },
						5, 595200, 1 };

/* dpu veu */
static const struct dvfs_cfg dpu_veu_dvfs_cfg = { { 0, 208900, 417800, 557060, 835600 }, { 0, 1, 2, 3, 4 },
						5, 557060, 1 };

/* for fast dfs clock */
struct fast_dfs_clock dpu_veu_fast_dfs = {
	.profile_freq = { 104448000, 208896000, 417792000, 557056000, 835584000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1671168000, 1671168000 },
	.profile_div  = { 16, 8, 4, 3, 2 },
	.profile_sw  = { 1, 1, 1, 1, 1 },
	.hw_cfg = {
		.sw_cfg = { MEDIA1_CRG_CLKSW2,
			MEDIA1_CRG_CLKSW2_SEL_CLK_DPU_VEU_INI_SHIFT, 4 },
		.sw_state_cfg = { MEDIA1_CRG_CLKST0,
			MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_VEU_INI_SHIFT, 4 },
		.scgt_cfg = { MEDIA1_CRG_CLKDIV1,
			MEDIA1_CRG_CLKDIV1_SC_GT_CLK_DPU_VEU_INI_SHIFT },
		.div_cfg = { MEDIA1_CRG_CLKDIV1,
			MEDIA1_CRG_CLKDIV1_DIV_SW_CLK_DPU_VEU_INI_SHIFT, 6 },
		.div_state_cfg = { MEDIA1_CRG_CLKST1,
			MEDIA1_CRG_CLKST1_DIV_DONE_CLK_DPU_VEU_INI_SHIFT },
	},
	.sw_sels = clk_dpu_veu_sw_sels,
	.sw_freq  = { 1190400000, 1671168000, 1459200000, 960000000 },
	.sw_sel_num = ARRAY_SIZE(clk_dpu_veu_sw_sels),
	.sw_ids = { XR_CLK_PPLL1_MEDIA1, XR_CLK_GPLL_MEDIA1,
		XR_CLK_PPLL2_MEDIA1, XR_CLK_PPLL3_MEDIA1 },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock vdec_core_fast_dfs = {
	.profile_freq = { 104448000, 139264000, 238740000, 595200000, 960000000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1190400000, 960000000 },
	.profile_div  = { 16, 12, 7, 2, 1 },
	.profile_sw  = { 1, 1, 1, 0, 3 },
	.hw_cfg = {
		.sw_cfg = { MEDIA1_CRG_CLKSW2,
			MEDIA1_CRG_CLKSW2_SEL_CLK_VDEC_CORE_SHIFT, 4 },
		.sw_state_cfg = { MEDIA1_CRG_CLKST0,
			MEDIA1_CRG_CLKST0_SW_ACK_CLK_VDEC_CORE_SHIFT, 4 },
		.scgt_cfg = { MEDIA1_CRG_CLKDIV2,
			MEDIA1_CRG_CLKDIV2_SC_GT_CLK_VDEC_CORE_SHIFT },
		.div_cfg = { MEDIA1_CRG_CLKDIV2,
			MEDIA1_CRG_CLKDIV2_DIV_CLK_VDEC_CORE_SHIFT, 6 },
		.div_state_cfg = { MEDIA1_CRG_CLKST1,
			MEDIA1_CRG_CLKST1_DIV_DONE_CLK_VDEC_CORE_SHIFT },
	},
	.sw_sels = clk_vdec_core_sw_sels,
	.sw_freq  = { 1190400000, 1671168000, 1459200000, 960000000 },
	.sw_sel_num = ARRAY_SIZE(clk_vdec_core_sw_sels),
	.sw_ids = { XR_CLK_PPLL1_MEDIA1, XR_CLK_GPLL_MEDIA1,
		XR_CLK_PPLL2_MEDIA1, XR_CLK_PPLL3_MEDIA1 },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock media1_noc_data_fast_dfs = {
	.profile_freq = { 26112000, 208896000, 417792000, 595200000, 960000000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1190400000, 960000000 },
	.profile_div  = { 64, 8, 4, 2, 1 },
	.profile_sw  = { 1, 1, 1, 0, 3 },
	.hw_cfg = {
		.sw_cfg = { MEDIA1_CRG_CLKSW0,
			MEDIA1_CRG_CLKSW0_SEL_CLK_MEDIA1_NOC_DATA_SHIFT, 4 },
		.sw_state_cfg = { MEDIA1_CRG_CLKST0,
			MEDIA1_CRG_CLKST0_SW_ACK_CLK_MEDIA1_NOC_DATA_SHIFT, 4 },
		.scgt_cfg = { 0, 0 },
		.div_cfg = { MEDIA1_CRG_CLKDIV2,
			MEDIA1_CRG_CLKDIV2_DIV_CLK_MEDIA1_NOC_DATA_SHIFT, 6 },
		.div_state_cfg = { MEDIA1_CRG_CLKST1,
			MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_NOC_DATA_SHIFT },
	},
	.sw_sels = clk_media1_noc_data_sw_sels,
	.sw_freq  = { 1190400000, 1671168000, 1459200000, 960000000 },
	.sw_sel_num = ARRAY_SIZE(clk_media1_noc_data_sw_sels),
	.sw_ids = { XR_CLK_PPLL1_MEDIA1, XR_CLK_GPLL_MEDIA1,
		XR_CLK_PPLL2_MEDIA1, XR_CLK_PPLL3_MEDIA1 },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock media1_sys_cfg_fast_dfs = {
	.profile_freq = { 26112000, 87960000, 119370000, 185690000, 238740000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1671168000, 1671168000 },
	.profile_div  = { 64, 19, 14, 9, 7 },
	.profile_sw  = { 1, 1, 1, 1, 1 },
	.hw_cfg = {
		.sw_cfg = { MEDIA1_CRG_CLKSW2,
			MEDIA1_CRG_CLKSW2_SEL_PCLK_MEDIA1_SYS_CFG_SHIFT, 4 },
		.sw_state_cfg = { MEDIA1_CRG_CLKST0,
			MEDIA1_CRG_CLKST0_SW_ACK_PCLK_MEDIA1_SYS_CFG_SHIFT, 4 },
		.scgt_cfg = { 0, 0 },
		.div_cfg = { MEDIA1_CRG_CLKDIV1,
			MEDIA1_CRG_CLKDIV1_DIV_PCLK_MEDIA1_SYS_CFG_SHIFT, 6 },
		.div_state_cfg = { MEDIA1_CRG_CLKST1,
			MEDIA1_CRG_CLKST1_DIV_DONE_PCLK_MEDIA1_SYS_CFG_SHIFT },
	},
	.sw_sels = pclk_media1_sys_cfg_sw_sels,
	.sw_freq  = { 1190400000, 1671168000, 1459200000, 960000000 },
	.sw_ids = { XR_CLK_PPLL1_MEDIA1, XR_CLK_GPLL_MEDIA1,
		XR_CLK_PPLL2_MEDIA1, XR_CLK_PPLL3_MEDIA1 },
	.sw_sel_num = ARRAY_SIZE(pclk_media1_sys_cfg_sw_sels),
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock ispfunc1_fast_dfs = {
	.profile_freq = { 26112000, 396800000, 557056000, 595200000, 729600000 },
	.profile_pll  = { 1671168000, 1190400000, 1671168000, 1190400000, 1459200000 },
	.profile_div  = { 64, 3, 3, 2, 2 },
	.profile_sw  = { 1, 2, 1, 2, 3 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKDIV5,
			M2C_CLKDIV5_SEL_CLK_ISP_FUNC1_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_ISP_FUNC1_SW_SHIFT, 4 },
		.scgt_cfg = { M2C_CLKDIV0,
			M2C_CLKDIV0_SC_GT_CLK_ISP_FUNC1_SHIFT },
		.div_cfg = { M2C_CLKDIV0,
			M2C_CLKDIV0_DIV_CLK_ISP_FUNC1_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_ISP_FUNC1_SHIFT },
	},
	.sw_sels = clk_isp_func1_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_isp_func1_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock ispfunc2_fast_dfs = {
	.profile_freq = { 26112000, 278530000, 396800000, 595200000, 729600000 },
	.profile_pll  = { 1671168000, 1671168000, 1190400000, 1190400000, 1459200000 },
	.profile_div  = { 64, 6, 3, 2, 2 },
	.profile_sw  = { 1, 1, 2, 2, 3 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKDIV5,
			M2C_CLKDIV5_SEL_CLK_ISP_FUNC2_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_ISP_FUNC2_SW_SHIFT, 4 },
		.scgt_cfg = { M2C_CLKDIV0,
			M2C_CLKDIV0_SC_GT_CLK_ISP_FUNC2_SHIFT },
		.div_cfg = { M2C_CLKDIV0,
			M2C_CLKDIV0_DIV_CLK_ISP_FUNC2_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_ISP_FUNC2_SHIFT },
	},
	.sw_sels = clk_isp_func2_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_isp_func2_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock ispfunc3_fast_dfs = {
	.profile_freq = { 26112000, 278530000, 396800000, 595200000, 729600000 },
	.profile_pll  = { 1671168000, 1671168000, 1190400000, 1190400000, 1459200000 },
	.profile_div  = { 64, 6, 3, 2, 2 },
	.profile_sw  = { 1, 1, 2, 2, 3 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKDIV5,
			M2C_CLKDIV5_SEL_CLK_ISP_FUNC3_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_ISP_FUNC3_SW_SHIFT, 4 },
		.scgt_cfg = { M2C_CLKDIV1,
			M2C_CLKDIV1_SC_GT_CLK_ISP_FUNC3_SHIFT },
		.div_cfg = { M2C_CLKDIV1,
			M2C_CLKDIV1_DIV_CLK_ISP_FUNC3_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_ISP_FUNC3_SHIFT },
	},
	.sw_sels = clk_isp_func3_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_isp_func3_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock isp_mcu_func_fast_dfs = {
	.profile_freq = { 26112000, 960000000, 1190400000 },
	.profile_pll  = { 1671168000, 960000000, 1190400000 },
	.profile_div  = { 64, 1, 1 },
	.profile_sw  = { 1, 3, 2 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKSEL0,
			M2C_CLKSEL0_SEL_CLK_ISP_MCU_FUNC_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_ISP_MCU_FUNC_SW_SHIFT,  4 },
		.scgt_cfg = {  M2C_CLKDIV2,
			M2C_CLKDIV2_SC_GT_CLK_ISP_MCU_FUNC_SHIFT },
		.div_cfg = { M2C_CLKDIV2,
			M2C_CLKDIV2_DIV_CLK_ISP_MCU_FUNC_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_ISP_MCU_FUNC_SHIFT },
	},
	.sw_sels = clk_isp_mcu_func_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 960000000 },
	.sw_sel_num = ARRAY_SIZE(clk_isp_mcu_func_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL3_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock venc_core_fast_dfs = {
	.profile_freq = { 26112000, 167116800, 334233600, 729600000, 1190400000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1459200000, 1190400000 },
	.profile_div  = { 64, 10, 5, 2, 1 },
	.profile_sw  = { 1, 1, 1, 3, 2 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKSEL0,
			M2C_CLKSEL0_SEL_CLK_VENC_CORE_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_VENC_CORE_SW_SHIFT, 4 },
		.scgt_cfg = { M2C_CLKDIV3,
			M2C_CLKDIV3_SC_GT_CLK_VENC_CORE_SHIFT },
		.div_cfg = { M2C_CLKDIV3,
			M2C_CLKDIV3_DIV_CLK_VENC_CORE_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_VENC_CORE_SHIFT },
	},
	.sw_sels = clk_venc_core_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_venc_core_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock media2_noc_data_fast_dfs = {
	.profile_freq = { 26112000, 238740000, 364800000, 557060000, 729600000 },
	.profile_pll  = { 1671168000, 1671168000, 1459200000, 1671168000, 1459200000 },
	.profile_div  = { 64, 7, 4, 3, 2 },
	.profile_sw  = { 1, 1, 3, 1, 3 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKDIV5,
			M2C_CLKDIV5_SEL_CLK_MEDIA2_NOC_DATA_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_MEDIA2_NOC_DATA_SW_SHIFT, 4 },
		.scgt_cfg = { 0, 0 },
		.div_cfg = { M2C_CLKDIV1,
			M2C_CLKDIV1_DIV_CLK_MEDIA2_NOC_DATA_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_MEDIA2_NOC_DATA_SHIFT },
	},
	.sw_sels = clk_media2_noc_data_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_media2_noc_data_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};

struct fast_dfs_clock media2_noc_cfg_fast_dfs = {
	.profile_freq = { 26112000, 119370000, 139264000, 198400000, 238740000 },
	.profile_pll  = { 1671168000, 1671168000, 1671168000, 1190400000, 1671168000 },
	.profile_div  = { 64, 14, 12, 6, 7 },
	.profile_sw  = { 1, 1, 1, 2, 1 },
	.hw_cfg = {
		.sw_cfg = { M2C_CLKSEL0,
			M2C_CLKSEL0_SEL_CLK_MEDIA2_NOC_CFG_SHIFT, 4 },
		.sw_state_cfg = { M2C_CLKST1,
			M2C_CLKST1_SW_ACK_CLK_MEDIA2_NOC_CFG_SW_SHIFT, 4 },
		.scgt_cfg = { 0, 0 },
		.div_cfg = { M2C_CLKDIV2,
			M2C_CLKDIV2_DIV_CLK_MEDIA2_NOC_CFG_SHIFT, 6 },
		.div_state_cfg = { M2C_CLKST2,
			M2C_CLKST2_DIV_DONE_CLK_MEDIA2_NOC_CFG_SHIFT },
	},
	.sw_sels = clk_media2_noc_cfg_sw_sels,
	.sw_freq  = { 1344000000, 1671168000, 1190400000, 1459200000 },
	.sw_sel_num = ARRAY_SIZE(clk_media2_noc_cfg_sw_sels),
	.sw_ids = { XR_CLK_PPLL0_MEDIA2_SC_GT, XR_CLK_GPLL_MEDIA2_SC_GT,
		XR_CLK_PPLL1_MEDIA2_SC_GT, XR_CLK_PPLL2_MEDIA2_SC_GT },
	.gate_flag = FAST_DFS_SCGT_NO_GATE,
	.mux_flag = CLK_MUX_INDEX_BIT,
};
 /* ======== Generated Mux Sel Array End,Do not modify by hand! ======== */

/* close clk SR because fpga is incomplete clipping logic */
#ifdef CONFIG_PM_SLEEP
static int o3_clk_suspend(void)
{
	clk_save_context();
	return 0;
}

static void o3_clk_resume(void)
{
	clk_restore_context();
}
#endif
static struct syscore_ops o3_clk_syscore_ops = {
#ifdef CONFIG_PM_SLEEP
	.suspend = o3_clk_suspend,
	.resume = o3_clk_resume,
#endif
};

static struct x_s2idle_ops clk_s2idle_ops = {
#ifdef CONFIG_PM_SLEEP
	.suspend = o3_clk_suspend,
	.resume = o3_clk_resume,
#endif
};

static int xring_o3_clocks_probe(struct platform_device *pdev)
{
	struct clk_hw_onecell_data **clk_hw_data = xr_clk_hw_data_get();
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	void __iomem *base;
	int power_stat;
	int ret;

	clkinfo("start xr o3 clock probe!\n");
	*clk_hw_data = devm_kzalloc(dev, struct_size(*clk_hw_data, hws, XR_CLK_END), GFP_KERNEL);
	if (WARN_ON(!(*clk_hw_data)))
		return -ENOMEM;

	ret = of_clk_add_hw_provider(np, of_clk_hw_onecell_get, *clk_hw_data);
	if (ret < 0) {
		clkerr("failed to register clks for XRing, %d!\n", ret);
		return ret;
	}

	(*clk_hw_data)->num = XR_CLK_END;
	g_hws = (*clk_hw_data)->hws;

	g_hws[XR_CLKIN_REF] = devm_xr_clk_hw_fixed(dev, "clkin_ref", 32764);
	g_hws[XR_CLKIN_SYS] = devm_xr_clk_hw_fixed(dev, "clkin_sys", 38400000);

	/* LMS_CRG */
	base = get_xr_clk_base(XR_CLK_LMSCRG);
	if (!base)
		goto init_out;
	g_hws[XR_CLK_LP32KPLL] = devm_xr_clk_hw_fixed(dev, "clk_lp32kpll", 49147000);
	g_hws[XR_CLK_LPPLL] = devm_xr_clk_hw_fixed(dev, "clk_lppll", 491520000);

	g_hws[XR_CLK_IP_LMS] = devm_xr_clk_hw_fixed_factor(dev, "clk_ip_lms",
		"clk_gpll", 1, 17);
	g_hws[XR_CLK_GPLL_LMS] = devm_xr_clk_hw_fixed_factor(dev, "clk_gpll_lms",
		"clk_ip_lms", 1, 2);

	g_hws[XR_PCLK_I3C7] = devm_xr_clk_hw_safe_gt(dev, "pclk_i3c7",
		"clk_ip_lms", NULL, SAFE_PCLK_I3C7_GT, 0);
	g_hws[XR_CLK_I3C7] = devm_xr_clk_hw_safe_gt(dev, "clk_i3c7",
		"clk_i3c5_div", NULL, SAFE_CLK_I3C7_GT, 0);
	g_hws[XR_PCLK_I3C8] = devm_xr_clk_hw_safe_gt(dev, "pclk_i3c8",
		"clk_ip_lms", NULL, SAFE_PCLK_I3C8_GT, 0);
	g_hws[XR_CLK_I3C8] = devm_xr_clk_hw_safe_gt(dev, "clk_i3c8",
		"clk_i3c5_div", NULL, SAFE_CLK_I3C8_GT, 0);
	g_hws[XR_CLK_I3C5_DIV] = devm_xr_clk_hw_sec_div(dev, "clk_i3c5_div",
		"clk_lppll", SAFE_CLK_I3C5_DIV, 6);
	g_hws[XR_PCLK_I3C5] = devm_xr_clk_hw_gt(dev, "pclk_i3c5",
					"clk_ip_lms", NULL, base, LMS_CRG_CLKGT2_SET,
					LMS_CRG_CLKGT2_SET_GT_PCLK_I3C5_VOTE_SHIFT, 0, 0);
	g_hws[XR_PCLK_I3C6] = devm_xr_clk_hw_gt(dev, "pclk_i3c6",
					"clk_ip_lms", NULL, base, LMS_CRG_CLKGT2_SET,
					LMS_CRG_CLKGT2_SET_GT_PCLK_I3C6_VOTE_SHIFT, 0, 0);
	g_hws[XR_CLK_I3C5] = devm_xr_clk_hw_gt(dev, "clk_i3c5",
					"clk_i3c5_div", NULL, base, LMS_CRG_CLKGT2_SET,
					LMS_CRG_CLKGT2_SET_GT_CLK_I3C5_VOTE_SHIFT, 0, 0);
	g_hws[XR_CLK_I3C6] = devm_xr_clk_hw_gt(dev, "clk_i3c6",
					"clk_i3c5_div", NULL, base, LMS_CRG_CLKGT2_SET,
					LMS_CRG_CLKGT2_SET_GT_CLK_I3C6_VOTE_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI10] = devm_xr_clk_hw_safe_gt(dev, "pclk_spi10",
		"clk_ip_lms", NULL, SAFE_PCLK_SPI10_GT, 0);
	g_hws[XR_CLK_SPI10] = devm_xr_clk_hw_safe_gt(dev, "clk_spi10",
		"clk_spi10_div", NULL, SAFE_CLK_SPI10_GT, 0);
	g_hws[XR_CLK_SPI10_DIV] = devm_xr_clk_hw_sec_div(dev, "clk_spi10_div",
		"clk_lppll", SAFE_CLK_SPI10_DIV, 6);

	g_hws[XR_PCLK_SPI11] = devm_xr_clk_hw_safe_gt(dev, "pclk_spi11",
		"clk_ip_lms", NULL, SAFE_PCLK_SPI11_GT, 0);
	g_hws[XR_CLK_SPI11] = devm_xr_clk_hw_safe_gt(dev, "clk_spi11",
		"clk_spi11_div", NULL, SAFE_CLK_SPI11_GT, 0);
	g_hws[XR_CLK_SPI11_DIV] = devm_xr_clk_hw_sec_div(dev, "clk_spi11_div",
		"clk_lppll", SAFE_CLK_SPI11_DIV, 6);

	g_hws[XR_ACLK_SPI15_DMA] = devm_xr_clk_hw_safe_gt(dev, "aclk_spi15_dma",
		"clkin_sys", NULL, SAFE_ACLK_SPI15_DMA_GT, 0);
	g_hws[XR_PCLK_SPI15_DMA] = devm_xr_clk_hw_safe_gt(dev, "pclk_spi15_dma",
		"clk_ip_lms", NULL, SAFE_PCLK_SPI15_DMA_GT, 0);
	g_hws[XR_CLK_SPI15_DMA] = devm_xr_clk_hw_safe_gt(dev, "clk_spi15_dma",
		"clk_spi15_dma_div", NULL, SAFE_CLK_SPI15_DMA_GT, 0);
	g_hws[XR_CLK_SPI15_DMA_DIV] = devm_xr_clk_hw_sec_div(dev, "clk_spi15_dma_div",
		"clk_lppll", SAFE_CLK_SPI15_DMA_DIV, 6);

	g_hws[XR_ACLK_SPI16_DMA] = devm_xr_clk_hw_safe_gt(dev, "aclk_spi16_dma",
		"clkin_sys", NULL, SAFE_ACLK_SPI16_DMA_GT, 0);
	g_hws[XR_PCLK_SPI16_DMA] = devm_xr_clk_hw_safe_gt(dev, "pclk_spi16_dma",
		"clk_ip_lms", NULL, SAFE_PCLK_SPI16_DMA_GT, 0);
	g_hws[XR_CLK_SPI16_DMA] = devm_xr_clk_hw_safe_gt(dev, "clk_spi16_dma",
		"clk_spi16_dma_div", NULL, SAFE_CLK_SPI16_DMA_GT, 0);
	g_hws[XR_CLK_SPI16_DMA_DIV] = devm_xr_clk_hw_sec_div(dev, "clk_spi16_dma_div",
		"clk_lppll", SAFE_CLK_SPI16_DMA_DIV, 6);

	g_hws[XR_CLK_CODEC_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_codec_sc_gt", "clk_gpll_lms",
		base + LMS_CRG_CLKDIV1, LMS_CRG_CLKDIV1_SC_GT_CLK_CODEC_SHIFT, CLK_GATE_HIWORD_MASK);
	g_hws[XR_CLK_CODEC_DIV] = devm_xr_clk_hw_divider(dev, "clk_codec_div",
		"clk_codec_sc_gt", base + LMS_CRG_CLKDIV1,
		LMS_CRG_CLKDIV1_DIV_CLK_CODEC_SHIFT, 6,
		base + LMS_CRG_PERISTAT0, LMS_CRG_PERISTAT0_DIV_DONE_CLK_CODEC_SHIFT,
		CLK_DIVIDER_HIWORD_MASK);
	g_hws[XR_CLK_CODEC] = devm_xr_clk_hw_gt(dev, "clk_codec", "clk_codec_div",
		NULL, base, LMS_CRG_CLKGT1_SET, LMS_CRG_CLKGT1_SET_GT_CLK_CODEC_SHIFT, 0, 0);

	g_hws[XR_CLK_CAM_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam_mux",
					base + LMS_CRG_CLKSEL0, LMS_CRG_CLKSEL0_SEL_CLK_CAM_MUX_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_lms_cam_mux_sels,
					ARRAY_SIZE(clk_lms_cam_mux_sels), NULL, 0, 0);
	g_hws[XR_CLK_CAM_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_cam_sc_gt", "clk_cam_mux",
					base + LMS_CRG_CLKDIV8, LMS_CRG_CLKDIV8_SC_GT_CLK_CAM_DIV_VOTE_SHIFT,
					CLK_GATE_HIWORD_MASK);
	g_hws[XR_CLK_CAM_DIV] = devm_xr_clk_hw_divider(dev, "clk_cam_div",
		"clk_cam_sc_gt", base + LMS_CRG_CLKDIV8,
		LMS_CRG_CLKDIV8_DIV_CLK_CAM_DIV_SHIFT, 6,
		base + LMS_CRG_PERISTAT0, LMS_CRG_PERISTAT0_DIV_DONE_CLK_CAM_DIV_SHIFT,
		CLK_DIVIDER_HIWORD_MASK);
	g_hws[XR_CLK_CAM_FIX_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_cam_fix_scgt", "clkin_sys",
					base + LMS_CRG_CLKDIV8, LMS_CRG_CLKDIV8_SC_GT_CLK_SYS_DIV_VOTE_SHIFT,
					CLK_GATE_HIWORD_MASK);
	g_hws[XR_CLK_CAM_FIXED_DIV] = devm_xr_clk_hw_fixed_factor(dev, "clk_cam_fixed_div", "clk_cam_fix_scgt",
					1, 2);
	g_hws[XR_CLK_CAM5_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam5_mux",
					base + LMS_CRG_CLKSEL0, LMS_CRG_CLKSEL0_SEL_CLK_CAM5_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_lms_cam5_mux_sels,
					ARRAY_SIZE(clk_lms_cam5_mux_sels), NULL, 0, 0);
	g_hws[XR_CLK_CAM6_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam6_mux",
					base + LMS_CRG_CLKSEL0, LMS_CRG_CLKSEL0_SEL_CLK_CAM6_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_lms_cam6_mux_sels,
					ARRAY_SIZE(clk_lms_cam6_mux_sels), NULL, 0, 0);
	g_hws[XR_CLK_CAM5] = devm_xr_clk_hw_gt(dev, "clk_cam5", "clk_cam5_mux",
		NULL, base, LMS_CRG_CLKGT0_SET, LMS_CRG_CLKGT0_SET_GT_CLK_CAM5_VOTE_SHIFT, 0, 0);
	g_hws[XR_CLK_CAM6] = devm_xr_clk_hw_gt(dev, "clk_cam6", "clk_cam6_mux",
		NULL, base, LMS_CRG_CLKGT0_SET, LMS_CRG_CLKGT0_SET_GT_CLK_CAM6_VOTE_SHIFT, 0, 0);

	/* PERI  */
	g_hws[XR_CLK_GPLL] = devm_xr_clk_hw_fixed(dev, "clk_gpll", 1671168000);
	g_hws[XR_CLK_SYS_PERI] = devm_xr_clk_hw_fixed_factor(dev, "clk_sys_peri", "clkin_sys",
					1, 1);

	g_hws[XR_CLK_REF_PERI] = devm_xr_clk_hw_fixed_factor(dev, "clkin_ref_peri", "clkin_ref",
					1, 1);

	g_hws[XR_CLK_LPPLL_PERI] = devm_xr_clk_hw_fixed_factor(dev, "clk_lppll_peri",
					"clk_lppll", 1, 1);

	g_hws[XR_CLK_PPLL0_FAKE] = devm_xr_clk_hw_fixed_factor(dev, "clk_ppll0_fake",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_PPLL1_FAKE] = devm_xr_clk_hw_fixed_factor(dev, "clk_ppll1_fake",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_PPLL2_FAKE] = devm_xr_clk_hw_fixed_factor(dev, "clk_ppll2_fake",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_PPLL3_FAKE] = devm_xr_clk_hw_fixed_factor(dev, "clk_ppll3_fake",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_GPLL_PERI] = devm_xr_clk_hw_fixed_factor(dev, "clk_gpll_peri",
					"clk_gpll", 1, 1);

	g_hws[XR_PCLK_CRG_PERI] = devm_xr_clk_hw_fixed_factor(dev, "pclk_crg_peri",
					"clk_gpll_peri", 1, 20);


	 /*****PERI_CRG*****/
	base = get_xr_clk_base(XR_CLK_CRGCTRL);
	if (!base)
		goto init_out;

	ppll0_cfg.base = base;
	g_hws[XR_CLK_PPLL0] = devm_xr_clk_hw_ppll(dev, "clk_ppll0", "clk_ppll0_fake",
					&ppll0_cfg, ppll0_rate_table, ARRAY_SIZE(ppll0_rate_table), 0,
					PLL_FLAGS_FIXED_RATE | PLL_FLAGS_DOZE_VOTE, VOTER_DOZAP_PPLL0);

	ppll1_cfg.base = base;
	g_hws[XR_CLK_PPLL1] = devm_xr_clk_hw_ppll(dev, "clk_ppll1", "clk_ppll1_fake",
					&ppll1_cfg, ppll1_rate_table, ARRAY_SIZE(ppll1_rate_table), 0,
					PLL_FLAGS_FIXED_RATE | PLL_FLAGS_DOZE_VOTE, VOTER_DOZAP_PPLL1);

	ppll2_cfg.base = base;
	g_hws[XR_CLK_PPLL2] = devm_xr_clk_hw_ppll(dev, "clk_ppll2", "clk_ppll2_fake",
					&ppll2_cfg, ppll2_rate_table, ARRAY_SIZE(ppll2_rate_table), 0,
					PLL_FLAGS_FIXED_RATE | PLL_FLAGS_DOZE_VOTE, VOTER_DOZAP_PPLL2);

	ppll3_cfg.base = base;
	g_hws[XR_CLK_PPLL3] = devm_xr_clk_hw_ppll(dev, "clk_ppll3", "clk_ppll3_fake",
					&ppll3_cfg, ppll3_rate_table, ARRAY_SIZE(ppll3_rate_table), 0,
					PLL_FLAGS_FIXED_RATE | PLL_FLAGS_DOZE_VOTE, VOTER_DOZAP_PPLL3);

	g_hws[XR_CLK_MAINBUS_DATA] = devm_xr_clk_hw_fixed_factor(dev, "clk_mainbus_data",
					"clk_ppll0", 1, 1);

	g_hws[XR_CLK_SYSBUS_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_sysbus_data_ini",
					"clk_gpll_peri", 1, 4);

	g_hws[XR_CLK_SYSBUS_XRDC] = devm_xr_clk_hw_gt(dev, "clk_sysbus_xrdc",
					"clk_sysbus_data_ini", NULL, base, PERI_CRG_CLKGT6_SET,
					PERI_CRG_CLKGT6_SET_GT_CLK_SYSBUS_XRDC_SHIFT, 0, 0);

	g_hws[XR_CLK_CFGBUS_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_cfgbus_ini",
					"clk_gpll_peri", 1, 9);

	g_hws[XR_CLK_CFGBUS] = devm_xr_clk_hw_fixed_factor(dev, "clk_cfgbus",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_PMPU_MR_INTRCFG] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_pmpu_mr_intrcfg", "clk_cfgbus", 1, 1);

	g_hws[XR_PCLK_DCC_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_dcc_abrg_slv",
					"clk_cfgbus", 1, 1);

	g_hws[XR_PCLK_DCC_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_dcc_abrg_mst",
					"clk_dcc", 1, 1);

	g_hws[XR_ACLK_DCC] = devm_xr_clk_hw_gt(dev, "aclk_dcc", "clk_sysbus_data_ini", NULL,
					base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_ACLK_DCC_SHIFT, 0, 0);

	g_hws[XR_CLK_DCC_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_dcc_ini", "clk_sys_peri",
					1, 1);

	g_hws[XR_CLK_DCC] = devm_xr_clk_hw_gt(dev, "clk_dcc", "clk_dcc_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_DCC_SHIFT, 0, 0);

	g_hws[XR_CLK_CFGBUS_XRDC] = devm_xr_clk_hw_gt(dev, "clk_cfgbus_xrdc", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT6_SET,
					PERI_CRG_CLKGT6_SET_GT_CLK_CFGBUS_XRDC_SHIFT, 0, 0);

	g_hws[XR_CLK_UHA_REF_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_uha_ref_ini",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_UHA_REF_PERI] = devm_xr_clk_hw_gt(dev, "clk_uha_ref_peri",
					"clk_uha_ref_ini", NULL, base, PERI_CRG_CLKGT14_SET,
					PERI_CRG_CLKGT14_SET_GT_CLK_UHA_REF_PERI_SHIFT, 0, 0);

	g_hws[XR_PCLK_SYSCUB_BIST] = devm_xr_clk_hw_gt(dev, "pclk_syscub_bist",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT5_SET,
					PERI_CRG_CLKGT5_SET_GT_PCLK_SYSCUB_BIST_SHIFT, 0, 0);

	g_hws[XR_PCLK_SYSDATA_BIST] = devm_xr_clk_hw_gt(dev, "pclk_sysdata_bist",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT5_SET,
					PERI_CRG_CLKGT5_SET_GT_PCLK_SYSDATA_BIST_SHIFT, 0, 0);

	g_hws[XR_CLK_SYSCUB_BIST] = devm_xr_clk_hw_gt(dev, "clk_syscub_bist",
					"clk_sysbus_data_ini", NULL, base, PERI_CRG_CLKGT5_SET,
					PERI_CRG_CLKGT5_SET_GT_CLK_SYSCUB_BIST_SHIFT, 0, 0);

	g_hws[XR_CLK_SYSDATA_BIST] = devm_xr_clk_hw_gt(dev, "clk_sysdata_bist",
					"clk_sysbus_data_ini", NULL, base, PERI_CRG_CLKGT5_SET,
					PERI_CRG_CLKGT5_SET_GT_CLK_SYSDATA_BIST_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_TIMER_NS] = devm_xr_clk_hw_gt(dev, "pclk_peri_timer_ns",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_TIMER_NS_SHIFT, 0, 0);

	g_hws[XR_CLK_TIMER_H_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_timer_h_sc_gt",
					"clk_sys_peri", base + PERI_CRG_CLKDIV0,
					PERI_CRG_CLKDIV0_SC_GT_CLK_TIMER_H_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_TIMER_H_DIV] = devm_xr_clk_hw_divider(dev, "clk_timer_h_div",
					"clk_timer_h_sc_gt", base + PERI_CRG_CLKDIV0,
					PERI_CRG_CLKDIV0_DIV_CLK_TIMER_H_SHIFT, 6, base + PERI_CRG_PERISTAT0,
					PERI_CRG_PERISTAT0_DIV_DONE_CLK_TIMER_H_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_TIMER_H_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_timer_h_ini",
					"clk_timer_h_div", 1, 1);

	g_hws[XR_CLK_PERI_TIMER0_MUX] = devm_xr_clk_hw_mux(dev, "clk_peri_timer0_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER0_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_peri_timer0_mux_sels,
					ARRAY_SIZE(clk_peri_timer0_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_PERI_TIMER0] = devm_xr_clk_hw_gt(dev, "clk_peri_timer0",
					"clk_peri_timer0_mux", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER0_SHIFT, 0, 0);

	g_hws[XR_CLK_PERI_TIMER1_MUX] = devm_xr_clk_hw_mux(dev, "clk_peri_timer1_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER1_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_peri_timer1_mux_sels,
					ARRAY_SIZE(clk_peri_timer1_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_PERI_TIMER1] = devm_xr_clk_hw_gt(dev, "clk_peri_timer1",
					"clk_peri_timer1_mux", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER1_SHIFT, 0, 0);

	g_hws[XR_CLK_PERI_TIMER2_MUX] = devm_xr_clk_hw_mux(dev, "clk_peri_timer2_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER2_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_peri_timer2_mux_sels,
					ARRAY_SIZE(clk_peri_timer2_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_PERI_TIMER2] = devm_xr_clk_hw_gt(dev, "clk_peri_timer2",
					"clk_peri_timer2_mux", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER2_SHIFT, 0, 0);

	g_hws[XR_CLK_PERI_TIMER3_MUX] = devm_xr_clk_hw_mux(dev, "clk_peri_timer3_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER3_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_peri_timer3_mux_sels,
					ARRAY_SIZE(clk_peri_timer3_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_PERI_TIMER3] = devm_xr_clk_hw_gt(dev, "clk_peri_timer3",
					"clk_peri_timer3_mux", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER3_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_WDT0] = devm_xr_clk_hw_gt(dev, "pclk_peri_wdt0", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_WDT0_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_WDT1] = devm_xr_clk_hw_gt(dev, "pclk_peri_wdt1", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_WDT1_SHIFT, 0, 0);

	g_hws[XR_CLK_PERI_WDT0] = devm_xr_clk_hw_gt(dev, "clk_peri_wdt0", "clkin_ref_peri",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_WDT0_SHIFT, 0, 0);

	g_hws[XR_CLK_PERI_WDT1] = devm_xr_clk_hw_gt(dev, "clk_peri_wdt1", "clkin_ref_peri",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_CLK_PERI_WDT1_SHIFT, 0, 0);

	g_hws[XR_CLK_IP_SW] = devm_xr_clk_hw_fixed_factor(dev, "clk_ip_sw",
					"clk_gpll", 1, 1);

	g_hws[XR_CLK_SPI2_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi2_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV10, PERI_CRG_CLKDIV10_SC_GT_CLK_SPI2_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI2_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi2_div", "clk_spi2_sc_gt",
					base + PERI_CRG_CLKDIV10, PERI_CRG_CLKDIV10_DIV_CLK_SPI2_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI2_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI2_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi2_ini",
					"clk_spi2_div", 1, 1);

	g_hws[XR_CLK_SPI2] = devm_xr_clk_hw_gt(dev, "clk_spi2", "clk_spi2_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI2_SHIFT, 0, 0);

	g_hws[XR_CLK_SPI3_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi3_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV11, PERI_CRG_CLKDIV11_SC_GT_CLK_SPI3_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI3_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi3_div", "clk_spi3_sc_gt",
					base + PERI_CRG_CLKDIV11, PERI_CRG_CLKDIV11_DIV_CLK_SPI3_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI3_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI3_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi3_ini",
					"clk_spi3_div", 1, 1);

	g_hws[XR_CLK_SPI3] = devm_xr_clk_hw_gt(dev, "clk_spi3", "clk_spi3_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI3_SHIFT, 0, 0);

	g_hws[XR_CLK_SPI4_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi4_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV12, PERI_CRG_CLKDIV12_SC_GT_CLK_SPI4_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI4_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi4_div", "clk_spi4_sc_gt",
					base + PERI_CRG_CLKDIV12, PERI_CRG_CLKDIV12_DIV_CLK_SPI4_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI4_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI4_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi4_ini",
					"clk_spi4_div", 1, 1);

	g_hws[XR_CLK_SPI4] = devm_xr_clk_hw_gt(dev, "clk_spi4", "clk_spi4_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI4_SHIFT, 0, 0);

	g_hws[XR_CLK_SPI5_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi5_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV12, PERI_CRG_CLKDIV12_SC_GT_CLK_SPI5_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI5_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi5_div", "clk_spi5_sc_gt",
					base + PERI_CRG_CLKDIV12, PERI_CRG_CLKDIV12_DIV_CLK_SPI5_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI5_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI5_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi5_ini",
					"clk_spi5_div", 1, 1);

	g_hws[XR_CLK_SPI5] = devm_xr_clk_hw_gt(dev, "clk_spi5", "clk_spi5_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI5_SHIFT, 0, 0);

	g_hws[XR_CLK_SPI6_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi6_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV13, PERI_CRG_CLKDIV13_SC_GT_CLK_SPI6_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI6_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi6_div", "clk_spi6_sc_gt",
					base + PERI_CRG_CLKDIV13, PERI_CRG_CLKDIV13_DIV_CLK_SPI6_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI6_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI6_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi6_ini",
					"clk_spi6_div", 1, 1);

	g_hws[XR_CLK_SPI6] = devm_xr_clk_hw_gt(dev, "clk_spi6", "clk_spi6_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI6_SHIFT, 0, 0);

	g_hws[XR_CLK_SPI8_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_spi8_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV13, PERI_CRG_CLKDIV13_SC_GT_CLK_SPI8_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SPI8_DIV] = devm_xr_clk_hw_divider(dev, "clk_spi8_div", "clk_spi8_sc_gt",
					base + PERI_CRG_CLKDIV13, PERI_CRG_CLKDIV13_DIV_CLK_SPI8_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI8_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_SPI8_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_spi8_ini",
					"clk_spi8_div", 1, 1);

	g_hws[XR_CLK_SPI8] = devm_xr_clk_hw_gt(dev, "clk_spi8", "clk_spi8_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_SPI8_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI2] = devm_xr_clk_hw_gt(dev, "pclk_spi2", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI2_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI3] = devm_xr_clk_hw_gt(dev, "pclk_spi3", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI3_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI4] = devm_xr_clk_hw_gt(dev, "pclk_spi4", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI4_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI5] = devm_xr_clk_hw_gt(dev, "pclk_spi5", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI5_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI6] = devm_xr_clk_hw_gt(dev, "pclk_spi6", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI6_SHIFT, 0, 0);

	g_hws[XR_PCLK_SPI8] = devm_xr_clk_hw_gt(dev, "pclk_spi8", "clk_cfgbus_ini", NULL,
		base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_SPI8_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C0] = devm_xr_clk_hw_gt(dev, "pclk_i2c0", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C0_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C1] = devm_xr_clk_hw_gt(dev, "pclk_i2c1", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C1_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C2] = devm_xr_clk_hw_gt(dev, "pclk_i2c2", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C2_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C3] = devm_xr_clk_hw_gt(dev, "pclk_i2c3", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C3_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C4] = devm_xr_clk_hw_gt(dev, "pclk_i2c4", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C4_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C5] = devm_xr_clk_hw_gt(dev, "pclk_i2c5", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C5_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C6] = devm_xr_clk_hw_gt(dev, "pclk_i2c6", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C6_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C7] = devm_xr_clk_hw_gt(dev, "pclk_i2c7", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C7_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C8] = devm_xr_clk_hw_gt(dev, "pclk_i2c8", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C8_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C9] = devm_xr_clk_hw_gt(dev, "pclk_i2c9", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C9_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C10] = devm_xr_clk_hw_safe_gt(dev, "pclk_i2c10", "clk_cfgbus_ini", NULL,
	SAFE_PCLK_I2C10_GT, 0);

	g_hws[XR_PCLK_I2C11] = devm_xr_clk_hw_gt(dev, "pclk_i2c11", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C11_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C12] = devm_xr_clk_hw_gt(dev, "pclk_i2c12", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C12_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C13] = devm_xr_clk_hw_gt(dev, "pclk_i2c13", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C13_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C14] = devm_xr_clk_hw_gt(dev, "pclk_i2c14", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C14_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C15] = devm_xr_clk_hw_gt(dev, "pclk_i2c15", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C15_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C16] = devm_xr_clk_hw_gt(dev, "pclk_i2c16", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C16_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C17] = devm_xr_clk_hw_gt(dev, "pclk_i2c17", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C17_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C18] = devm_xr_clk_hw_gt(dev, "pclk_i2c18", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C18_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2C19] = devm_xr_clk_hw_gt(dev, "pclk_i2c19", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT0_SET, PERI_CRG_CLKGT0_SET_GT_PCLK_I2C19_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_i2c_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV2, PERI_CRG_CLKDIV2_SC_GT_CLK_I2C_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_I2C0_DIV] = devm_xr_clk_hw_divider(dev, "clk_i2c0_div", "clk_i2c_sc_gt",
					base + PERI_CRG_CLKDIV2, PERI_CRG_CLKDIV2_DIV_CLK_I2C_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_I2C_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_I2C_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_i2c_ini", "clk_i2c0_div",
					1, 1);

	g_hws[XR_CLK_I2C0] = devm_xr_clk_hw_gt(dev, "clk_i2c0", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C0_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C1] = devm_xr_clk_hw_gt(dev, "clk_i2c1", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C1_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C2] = devm_xr_clk_hw_gt(dev, "clk_i2c2", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C2_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C3] = devm_xr_clk_hw_gt(dev, "clk_i2c3", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C3_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C4] = devm_xr_clk_hw_gt(dev, "clk_i2c4", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C4_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C5] = devm_xr_clk_hw_gt(dev, "clk_i2c5", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C5_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C6] = devm_xr_clk_hw_gt(dev, "clk_i2c6", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C6_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C7] = devm_xr_clk_hw_gt(dev, "clk_i2c7", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C7_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C8] = devm_xr_clk_hw_gt(dev, "clk_i2c8", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C8_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C9] = devm_xr_clk_hw_gt(dev, "clk_i2c9", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C9_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C10] = devm_xr_clk_hw_safe_gt(dev, "clk_i2c10", "clk_i2c_ini", NULL,
	SAFE_CLK_I2C10_GT, 0);

	g_hws[XR_CLK_I2C11] = devm_xr_clk_hw_gt(dev, "clk_i2c11", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C11_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C12] = devm_xr_clk_hw_gt(dev, "clk_i2c12", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C12_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C13] = devm_xr_clk_hw_gt(dev, "clk_i2c13", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C13_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C14] = devm_xr_clk_hw_gt(dev, "clk_i2c14", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C14_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C15] = devm_xr_clk_hw_gt(dev, "clk_i2c15", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C15_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C16] = devm_xr_clk_hw_gt(dev, "clk_i2c16", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C16_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C17] = devm_xr_clk_hw_gt(dev, "clk_i2c17", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C17_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C18] = devm_xr_clk_hw_gt(dev, "clk_i2c18", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C18_SHIFT, 0, 0);

	g_hws[XR_CLK_I2C19] = devm_xr_clk_hw_gt(dev, "clk_i2c19", "clk_i2c_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_I2C19_SHIFT, 0, 0);

	g_hws[XR_CLK_I3C_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_i3c_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV15, PERI_CRG_CLKDIV15_SC_GT_CLK_I3C_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_I3C0_DIV] = devm_xr_clk_hw_divider(dev, "clk_i3c0_div", "clk_i3c_sc_gt",
					base + PERI_CRG_CLKDIV15, PERI_CRG_CLKDIV15_DIV_CLK_I3C_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_I3C_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_I3C_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_i3c_ini", "clk_i3c0_div",
					1, 1);

	g_hws[XR_CLK_I3C0] = devm_xr_clk_hw_gt(dev, "clk_i3c0",
					"clk_i3c0_div", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_CLK_I3C0_SHIFT, 0, 0);
	g_hws[XR_CLK_I3C2] = devm_xr_clk_hw_gt(dev, "clk_i3c2",
					"clk_i3c0_div", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_CLK_I3C2_SHIFT, 0, 0);
	g_hws[XR_CLK_I3C3] = devm_xr_clk_hw_gt(dev, "clk_i3c3",
					"clk_i3c0_div", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_CLK_I3C3_SHIFT, 0, 0);
	g_hws[XR_CLK_I3C4] = devm_xr_clk_hw_gt(dev, "clk_i3c4",
					"clk_i3c0_div", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_CLK_I3C4_SHIFT, 0, 0);

	g_hws[XR_PCLK_I3C0] = devm_xr_clk_hw_gt(dev, "pclk_i3c0",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_PCLK_I3C0_SHIFT, 0, 0);
	g_hws[XR_PCLK_I3C2] = devm_xr_clk_hw_gt(dev, "pclk_i3c2",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_PCLK_I3C2_SHIFT, 0, 0);
	g_hws[XR_PCLK_I3C3] = devm_xr_clk_hw_gt(dev, "pclk_i3c3",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_PCLK_I3C3_SHIFT, 0, 0);
	g_hws[XR_PCLK_I3C4] = devm_xr_clk_hw_gt(dev, "pclk_i3c4",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_PCLK_I3C4_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_TZPC] = devm_xr_clk_hw_fixed_factor(dev, "pclk_peri_tzpc",
					"clk_cfgbus", 1, 1);

	g_hws[XR_PCLK_PERI_SPINLOCK] = devm_xr_clk_hw_gt(dev, "pclk_peri_spinlock",
					"clk_cfgbus_ini", NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_SPINLOCK_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_IPC0] = devm_xr_clk_hw_gt(dev, "pclk_peri_ipc0", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT8_SET,
					PERI_CRG_CLKGT8_SET_GT_PCLK_PERI_IPC0_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_IPC1] = devm_xr_clk_hw_gt(dev, "pclk_peri_ipc1", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC1_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_IPC2] = devm_xr_clk_hw_gt(dev, "pclk_peri_ipc2", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC2_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERI_IPC3] = devm_xr_clk_hw_gt(dev, "pclk_peri_ipc3", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT0_SET,
					PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC3_SHIFT, 0, 0);

	g_hws[XR_CLK_UART0_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_uart0_sc_gt", "clk_ip_sw",
					base + PERI_CRG_CLKDIV1, PERI_CRG_CLKDIV1_SC_GT_CLK_UART0_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_UART0_DIV] = devm_xr_clk_hw_divider(dev, "clk_uart0_div",
					"clk_uart0_sc_gt", base + PERI_CRG_CLKDIV1,
					PERI_CRG_CLKDIV1_DIV_CLK_UART0_SHIFT, 6, base + PERI_CRG_PERISTAT0,
					PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART0_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_UART0_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_uart0_ini",
					"clk_uart0_div", 1, 1);

	g_hws[XR_CLK_UART0] = devm_xr_clk_hw_gt(dev, "clk_uart0", "clk_uart0_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART0_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART0_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart0_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART0_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart0_abrg_mst",
					"clk_uart0", 1, 1);

	g_hws[XR_CLK_UART1] = devm_xr_clk_hw_gt(dev, "clk_uart1", "clk_uart0_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART1_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART1_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart1_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART1_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart1_abrg_mst",
					"clk_uart1", 1, 1);

	g_hws[XR_CLK_UART2] = devm_xr_clk_hw_gt(dev, "clk_uart2", "clk_uart0_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART2_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART2_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart2_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART2_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart2_abrg_mst",
					"clk_uart2", 1, 1);

	g_hws[XR_CLK_UART3_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_uart3_sc_gt",
					"clk_lppll_peri", base + PERI_CRG_CLKDIV15,
					PERI_CRG_CLKDIV15_SC_GT_CLK_UART3_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_UART3_DIV] = devm_xr_clk_hw_divider(dev, "clk_uart3_div",
					"clk_uart3_sc_gt", base + PERI_CRG_CLKDIV15,
					PERI_CRG_CLKDIV15_DIV_CLK_UART3_SHIFT, 6, base + PERI_CRG_PERISTAT0,
					PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART3_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_UART3_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_uart3_ini",
					"clk_uart3_div", 1, 1);

	g_hws[XR_CLK_UART3] = devm_xr_clk_hw_gt(dev, "clk_uart3", "clk_uart3_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART3_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART3_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart3_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART3_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart3_abrg_mst",
					"clk_uart3", 1, 1);

	g_hws[XR_CLK_UART4_MUX] = devm_xr_clk_hw_fixed_factor(dev, "clk_uart4_mux",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_UART4_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_uart4_sc_gt", "clk_uart4_mux",
					base + PERI_CRG_CLKDIV2, PERI_CRG_CLKDIV2_SC_GT_CLK_UART4_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_CLK_UART4_DIV] = devm_xr_clk_hw_divider(dev, "clk_uart4_div",
					"clk_uart4_sc_gt", base + PERI_CRG_CLKDIV2,
					PERI_CRG_CLKDIV2_DIV_CLK_UART4_SHIFT, 6, base + PERI_CRG_PERISTAT0,
					PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART4_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_UART4_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_uart4_ini",
					"clk_uart4_div", 1, 1);

	g_hws[XR_CLK_UART4] = devm_xr_clk_hw_gt(dev, "clk_uart4", "clk_uart4_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART4_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART4_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart4_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART4_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart4_abrg_mst",
					"clk_uart4", 1, 1);

	g_hws[XR_CLK_UART5] = devm_xr_clk_hw_gt(dev, "clk_uart5", "clk_uart4_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART5_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART5_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart5_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART5_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart5_abrg_mst",
					"clk_uart5", 1, 1);

	g_hws[XR_CLK_UART6] = devm_xr_clk_hw_gt(dev, "clk_uart6", "clk_uart4_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART6_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART6_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart6_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART6_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart6_abrg_mst",
					"clk_uart6", 1, 1);

	g_hws[XR_CLK_UART7] = devm_xr_clk_hw_gt(dev, "clk_uart7", "clk_uart4_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART7_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART7_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart7_abrg_slv",
					"clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART7_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev, "pclk_uart7_abrg_mst",
					"clk_uart7", 1, 1);

	g_hws[XR_CLK_UART15] = devm_xr_clk_hw_gt(dev, "clk_uart15", "clk_uart4_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_UART15_SHIFT, 0, 0);

	g_hws[XR_PCLK_UART15_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_uart15_abrg_slv", "clk_cfgbus_ini", 1, 1);

	g_hws[XR_PCLK_UART15_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_uart15_abrg_mst", "clk_uart15", 1, 1);

	g_hws[XR_CLK_DMA_BUS_DATA] = devm_xr_clk_hw_gt(dev, "clk_dma_bus_data",
					"clk_sysbus_data_ini", NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_CLK_DMA_BUS_DATA_SHIFT, 0, 0);

	g_hws[XR_CLK_CFGBUS_DMA] = devm_xr_clk_hw_gt(dev, "clk_cfgbus_dma", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_CLK_CFGBUS_DMA_SHIFT, 0, 0);

	g_hws[XR_CLK_DMA0] = devm_xr_clk_hw_gt(dev, "clk_dma0", "clk_sysbus_data_ini", NULL,
					base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_DMA0_SHIFT, 0, 0);

	g_hws[XR_CLK_DMA1] = devm_xr_clk_hw_gt(dev, "clk_dma1", "clk_sysbus_data_ini", NULL,
					base, PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_CLK_DMA1_SHIFT, 0, 0);

	g_hws[XR_PCLK_DMA0] = devm_xr_clk_hw_gt(dev, "pclk_dma0", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_DMA0_SHIFT, 0, 0);

	g_hws[XR_PCLK_DMA1] = devm_xr_clk_hw_gt(dev, "pclk_dma1", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT4_SET, PERI_CRG_CLKGT4_SET_GT_PCLK_DMA1_SHIFT, 0, 0);

	g_hws[XR_CLK_DMA0_TPC] = devm_xr_clk_hw_gt(dev, "clk_dma0_tpc", "clk_sysbus_data_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_CLK_DMA0_TPC_SHIFT, 0, 0);

	g_hws[XR_CLK_DMA1_TPC] = devm_xr_clk_hw_gt(dev, "clk_dma1_tpc", "clk_sysbus_data_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_CLK_DMA1_TPC_SHIFT, 0, 0);

	g_hws[XR_CLK_XRCP_TPC] = devm_xr_clk_hw_gt(dev, "clk_xrcp_tpc", "clk_sysbus_data_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_CLK_XRCP_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_DMA0_TPC] = devm_xr_clk_hw_gt(dev, "pclk_dma0_tpc", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_PCLK_DMA0_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_DMA1_TPC] = devm_xr_clk_hw_gt(dev, "pclk_dma1_tpc", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_PCLK_DMA1_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_XRCP_TPC] = devm_xr_clk_hw_gt(dev, "pclk_xrcp_tpc", "clk_cfgbus_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_PCLK_XRCP_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERFMON_PERI_SC_GT] = devm_xr_clk_hw_scgt(dev, "pclk_perfmon_peri_sc_gt",
					"clk_ip_sw", base + PERI_CRG_CLKDIV0,
					PERI_CRG_CLKDIV0_SC_GT_PCLK_PERFMON_PERI_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_PCLK_PERFMON_PERI_DIV] = devm_xr_clk_hw_divider(dev, "pclk_perfmon_peri_div",
					"pclk_perfmon_peri_sc_gt", base + PERI_CRG_CLKDIV0,
					PERI_CRG_CLKDIV0_DIV_PCLK_PERFMON_PERI_SHIFT, 6,
					base + PERI_CRG_PERISTAT0,
					PERI_CRG_PERISTAT0_DIV_DONE_PCLK_PERFMON_PERI_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_PCLK_PERFMON_PERI_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_perfmon_peri_ini", "pclk_perfmon_peri_div", 1, 1);

	g_hws[XR_PCLK_PERFMON_PERI] = devm_xr_clk_hw_gt(dev, "pclk_perfmon_peri",
					"pclk_perfmon_peri_ini", NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_PCLK_PERFMON_PERI_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERFCTRL] = devm_xr_clk_hw_fixed_factor(dev, "pclk_perfctrl",
					"pclk_perfmon_peri", 1, 1);

	g_hws[XR_PCLK_PERFCTRL_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_perfctrl_abrg_mst", "pclk_perfmon_peri", 1, 1);

	g_hws[XR_PCLK_PERFCTRL_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_perfctrl_abrg_slv", "clk_cfgbus_ini", 1, 1);

	g_hws[XR_ACLK_PERFCTRL] = devm_xr_clk_hw_gt(dev, "aclk_perfctrl", "clk_sysbus_data_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_ACLK_PERFCTRL_SHIFT, 0, 0);

	g_hws[XR_ACLK_PERFSTAT] = devm_xr_clk_hw_gt(dev, "aclk_perfstat", "clk_sysbus_data_ini",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_ACLK_PERFSTAT_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERFSTAT] = devm_xr_clk_hw_gt(dev, "pclk_perfstat", "pclk_perfmon_peri",
					NULL, base, PERI_CRG_CLKGT4_SET,
					PERI_CRG_CLKGT4_SET_GT_PCLK_PERFSTAT_SHIFT, 0, 0);


	g_hws[XR_CLK_CSI_SCAN] = devm_xr_clk_hw_gt(dev, "clk_csi_scan", "clk_ppll1", NULL, base,
					PERI_CRG_CLKGT2_SET, PERI_CRG_CLKGT2_SET_GT_CLK_CSI_SCAN_SHIFT, 0, 0);

	g_hws[XR_CLK_BBIP_REF] = devm_xr_clk_hw_gt(dev, "clk_bbip_ref", "clkin_ref_peri", NULL,
					base, PERI_CRG_CLKGT14_SET, PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_REF_SHIFT, 0,
					0);

	/* vote0:media1,vote1:media2,vote2:rsv */
	g_hws[XR_CLK_PPLL0_PERI_VOTE0] = devm_xr_clk_hw_gt(dev, "clk_ppll0_peri_vote0",
					"clk_ppll0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_PERI_VOTE_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL0_PERI_VOTE1] = devm_xr_clk_hw_gt(dev, "clk_ppll0_peri_vote1",
					"clk_ppll0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_PERI_VOTE_SHIFT + 1, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL0_PERI_VOTE2] = devm_xr_clk_hw_gt(dev, "clk_ppll0_peri_vote2",
					"clk_ppll0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_PERI_VOTE_SHIFT + 2, ALWAYS_ON, 0);

	/* vote0:media1,vote1:media2,vote2:rsv */
	g_hws[XR_CLK_PPLL1_PERI_VOTE0] = devm_xr_clk_hw_gt(dev, "clk_ppll1_peri_vote0",
					"clk_ppll1", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_PERI_VOTE_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL1_PERI_VOTE1] = devm_xr_clk_hw_gt(dev, "clk_ppll1_peri_vote1",
					"clk_ppll1", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_PERI_VOTE_SHIFT + 1, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL1_PERI_VOTE2] = devm_xr_clk_hw_gt(dev, "clk_ppll1_peri_vote2",
					"clk_ppll1", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_PERI_VOTE_SHIFT + 2, ALWAYS_ON, 0);

	/* vote0:media1,vote1:media2,vote2:rsv */
	g_hws[XR_CLK_PPLL2_PERI_VOTE0] = devm_xr_clk_hw_gt(dev, "clk_ppll2_peri_vote0",
					"clk_ppll2", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_PERI_VOTE_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL2_PERI_VOTE1] = devm_xr_clk_hw_gt(dev, "clk_ppll2_peri_vote1",
					"clk_ppll2", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_PERI_VOTE_SHIFT + 1, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL2_PERI_VOTE2] = devm_xr_clk_hw_gt(dev, "clk_ppll2_peri_vote2",
					"clk_ppll2", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_PERI_VOTE_SHIFT + 2, ALWAYS_ON, 0);

	/* vote0:media1,vote1:media2,vote2:audio,vote3:rsv */
	g_hws[XR_CLK_PPLL3_PERI_VOTE0] = devm_xr_clk_hw_gt(dev, "clk_ppll3_peri_vote0",
					"clk_ppll3", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_PERI_VOTE_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL3_PERI_VOTE1] = devm_xr_clk_hw_gt(dev, "clk_ppll3_peri_vote1",
					"clk_ppll3", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_PERI_VOTE_SHIFT + 1, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL3_PERI_VOTE2] = devm_xr_clk_hw_gt(dev, "clk_ppll3_peri_vote2",
					"clk_ppll3", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_PERI_VOTE_SHIFT + 2, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL3_PERI_VOTE3] = devm_xr_clk_hw_gt(dev, "clk_ppll3_peri_vote3",
					"clk_ppll3", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_PERI_VOTE_SHIFT + 3, ALWAYS_ON, 0);

	g_hws[XR_CLK_PCIE_AUX_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_pcie_aux_sc_gt",
					"clk_lppll_peri", base + PERI_CRG_CLKDIV23,
					PERI_CRG_CLKDIV23_SC_GT_CLK_PCIE_AUX_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_PCIE_AUX_DIV] = devm_xr_clk_hw_divider(dev, "clk_pcie_aux_div",
					"clk_pcie_aux_sc_gt", base + PERI_CRG_CLKDIV23,
					PERI_CRG_CLKDIV23_DIV_CLK_PCIE_AUX_SHIFT, 6, base + PERI_CRG_PERISTAT2,
					PERI_CRG_PERISTAT2_DIV_DONE_CLK_PCIE_AUX_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_PCIE_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie_aux", "clk_pcie_aux_div",
					NULL, base, PERI_CRG_CLKGT2_SET,
					PERI_CRG_CLKGT2_SET_GT_CLK_PCIE_AUX_SHIFT, 0, 0);

	g_hws[XR_PCLK_PWM0] = devm_xr_clk_hw_gt(dev, "pclk_pwm0", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_PCLK_PWM0_SHIFT, 0, 0);

	g_hws[XR_PCLK_PWM1] = devm_xr_clk_hw_gt(dev, "pclk_pwm1", "clk_cfgbus_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_PCLK_PWM1_SHIFT, 0, 0);

	g_hws[XR_CLK_PWM_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_pwm_sc_gt", "clk_sys_peri",
					base + PERI_CRG_CLKDIV1, PERI_CRG_CLKDIV1_SC_GT_CLK_PWM_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_PWM_DIV] = devm_xr_clk_hw_divider(dev, "clk_pwm_div", "clk_pwm_sc_gt",
					base + PERI_CRG_CLKDIV1, PERI_CRG_CLKDIV1_DIV_CLK_PWM_SHIFT, 6,
					base + PERI_CRG_PERISTAT0, PERI_CRG_PERISTAT0_DIV_DONE_CLK_PWM_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_PWM_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_pwm_ini", "clk_pwm_div",
					1, 1);

	g_hws[XR_CLK_PWM0] = devm_xr_clk_hw_gt(dev, "clk_pwm0", "clk_pwm_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_PWM0_SHIFT, 0, 0);

	g_hws[XR_CLK_PWM1] = devm_xr_clk_hw_gt(dev, "clk_pwm1", "clk_pwm_ini", NULL, base,
					PERI_CRG_CLKGT1_SET, PERI_CRG_CLKGT1_SET_GT_CLK_PWM1_SHIFT, 0, 0);

	g_hws[XR_PCLK_I2S16] = devm_xr_clk_hw_gt(dev, "pclk_i2s16", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT5_SET, PERI_CRG_CLKGT5_SET_GT_PCLK_I2S16_SHIFT, 0, 0);

	g_hws[XR_CLK_I2S16_EXT2PERI] = devm_xr_clk_hw_fixed(dev, "clk_i2s16_ext2peri", 65540000);

	g_hws[XR_CLK_I2S16_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_i2s16_ini",
					"clk_i2s16_ext2peri", 1, 1);

	g_hws[XR_CLK_I2S16] = devm_xr_clk_hw_gt(dev, "clk_i2s16", "clk_i2s16_ini", NULL, base,
					PERI_CRG_CLKGT5_SET, PERI_CRG_CLKGT5_SET_GT_CLK_I2S16_SHIFT, 0, 0);

	g_hws[XR_CLK_I2S16_INV] = devm_xr_clk_hw_fixed_factor(dev, "clk_i2s16_inv", "clk_i2s16",
					1, 1);

	g_hws[XR_PCLK_I2S17] = devm_xr_clk_hw_gt(dev, "pclk_i2s17", "clk_cfgbus_ini", NULL,
					base, PERI_CRG_CLKGT5_SET, PERI_CRG_CLKGT5_SET_GT_PCLK_I2S17_SHIFT, 0, 0);

	g_hws[XR_CLK_I2S17_EXT2PERI] = devm_xr_clk_hw_fixed(dev, "clk_i2s17_ext2peri", 65540000);

	g_hws[XR_CLK_I2S17_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_i2s17_ini",
					"clk_i2s17_ext2peri", 1, 1);

	g_hws[XR_CLK_I2S17] = devm_xr_clk_hw_gt(dev, "clk_i2s17", "clk_i2s17_ini", NULL, base,
					PERI_CRG_CLKGT5_SET, PERI_CRG_CLKGT5_SET_GT_CLK_I2S17_SHIFT, 0, 0);

	g_hws[XR_CLK_I2S17_INV] = devm_xr_clk_hw_fixed_factor(dev, "clk_i2s17_inv", "clk_i2s17",
					1, 1);

	g_hws[XR_PCLK_MFW_PERI] = devm_xr_clk_hw_fixed_factor(dev, "pclk_mfw_peri",
					"clk_cfgbus", 1, 1);

	g_hws[XR_CLK_CAM1_38P4_DIV_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_cam1_38p4_div_sc_gt",
					"clk_sys_peri", base + PERI_CRG_CLKDIV41,
					PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_38P4_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_CAM1_38P4_DIV] = devm_xr_clk_hw_divider(dev, "clk_cam1_38p4_div",
					"clk_cam1_38p4_div_sc_gt", base + PERI_CRG_CLKDIV41,
					PERI_CRG_CLKDIV41_DIV_CLK_CAM_38P4_SHIFT, 2, NULL, 0,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_CAM1_LPPLL_DIV_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_cam1_lppll_div_sc_gt", "clk_lppll_peri", base + PERI_CRG_CLKDIV41,
					PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_LPPLL_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_CAM1_LPPLL_DIV] = devm_xr_clk_hw_divider(dev, "clk_cam1_lppll_div",
					"clk_cam1_lppll_div_sc_gt", base + PERI_CRG_CLKDIV41,
					PERI_CRG_CLKDIV41_DIV_CLK_CAM_LPPLL_SHIFT, 5,
					NULL, 0, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_CAM1_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam1_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_CAM1_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_cam1_mux_sels, ARRAY_SIZE(clk_cam1_mux_sels),
					NULL, 0, 0);

	g_hws[XR_CLK_CAM1_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_cam1_ini",
					"clk_cam1_mux", 1, 1);

	g_hws[XR_CLK_CAM1] = devm_xr_clk_hw_gt(dev, "clk_cam1", "clk_cam1_ini", NULL, base,
					PERI_CRG_CLKGT2_SET, PERI_CRG_CLKGT2_SET_GT_CLK_CAM1_SHIFT, 0, 0);

	g_hws[XR_CLK_CAM2_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam2_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_CAM2_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_cam2_mux_sels, ARRAY_SIZE(clk_cam2_mux_sels),
					NULL, 0, 0);

	g_hws[XR_CLK_CAM2_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_cam2_ini",
					"clk_cam2_mux", 1, 1);

	g_hws[XR_CLK_CAM2] = devm_xr_clk_hw_gt(dev, "clk_cam2", "clk_cam2_ini", NULL, base,
					PERI_CRG_CLKGT2_SET, PERI_CRG_CLKGT2_SET_GT_CLK_CAM2_SHIFT, 0, 0);

	g_hws[XR_CLK_CAM3_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam3_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_CAM3_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_cam3_mux_sels, ARRAY_SIZE(clk_cam3_mux_sels),
					NULL, 0, 0);

	g_hws[XR_CLK_CAM3_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_cam3_ini",
					"clk_cam3_mux", 1, 1);

	g_hws[XR_CLK_CAM3] = devm_xr_clk_hw_gt(dev, "clk_cam3", "clk_cam3_ini", NULL, base,
					PERI_CRG_CLKGT2_SET, PERI_CRG_CLKGT2_SET_GT_CLK_CAM3_SHIFT, 0, 0);

	g_hws[XR_CLK_CAM4_MUX] = devm_xr_clk_hw_mux(dev, "clk_cam4_mux",
					base + PERI_CRG_CLKDIV4, PERI_CRG_CLKDIV4_SEL_CLK_CAM4_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_cam4_mux_sels, ARRAY_SIZE(clk_cam4_mux_sels),
					NULL, 0, 0);

	g_hws[XR_CLK_CAM4_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_cam4_ini",
					"clk_cam4_mux", 1, 1);

	g_hws[XR_CLK_CAM4] = devm_xr_clk_hw_gt(dev, "clk_cam4", "clk_cam4_ini", NULL, base,
					PERI_CRG_CLKGT2_SET, PERI_CRG_CLKGT2_SET_GT_CLK_CAM4_SHIFT, 0, 0);

	g_hws[XR_CLK_BBIP_PPLL1_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_bbip_ppll1_sc_gt",
					"clk_ppll1", base + PERI_CRG_CLKDIV10,
					PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_PPLL1_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_BBIP_LPPLL_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_bbip_lppll_sc_gt",
					"clk_lppll_peri", base + PERI_CRG_CLKDIV10,
					PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_LPPLL_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_BBIP_SW] = devm_xr_clk_hw_fixed_factor(dev, "clk_bbip_sw",
					"clk_ppll1", 1, 1);

	g_hws[XR_CLK_BBIP_DIV] = devm_xr_clk_hw_divider(dev, "clk_bbip_div", "clk_bbip_sw",
					base + PERI_CRG_CLKDIV10, PERI_CRG_CLKDIV10_DIV_CLK_BBIP_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_BBIP_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_BBIP_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_bbip_ini",
					"clk_bbip_div", 1, 1);

	g_hws[XR_CLK_BBIP_ORIGIN] = devm_xr_clk_hw_gt(dev, "clk_bbip_origin", "clk_bbip_ini",
					NULL, base, PERI_CRG_CLKGT14_SET,
					PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_ORIGIN_SHIFT, 0, 0);

	g_hws[XR_CLK_PPLL0_MEDIA1] = devm_xr_clk_hw_gt(dev, "clk_ppll0_media1",
					"clk_ppll0_peri_vote0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_MEDIA1_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL1_MEDIA1] = devm_xr_clk_hw_gt(dev, "clk_ppll1_media1",
					"clk_ppll1_peri_vote0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_MEDIA1_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL2_MEDIA1] = devm_xr_clk_hw_gt(dev, "clk_ppll2_media1",
					"clk_ppll2_peri_vote0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_MEDIA1_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_PPLL3_MEDIA1] = devm_xr_clk_hw_gt(dev, "clk_ppll3_media1",
					"clk_ppll3_peri_vote0", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_MEDIA1_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_GPLL_MEDIA1] = devm_xr_clk_hw_gt(dev, "clk_gpll_media1",
					"clk_gpll_peri", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_CLK_GPLL_MEDIA1_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_PCLK_MEDIA1_SYS_CFG] = devm_xr_clk_hw_gt(dev, "pclk_media1_sys_cfg",
					"pclk_media1_sys_cfg_ini", NULL, base, PERI_CRG_CLKGT3_SET,
					PERI_CRG_CLKGT3_SET_GT_PCLK_MEDIA1_SYS_CFG_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_HSS2_SDIO_MUX] = devm_xr_clk_hw_mux(dev,
					"clk_hss2_sdio_mux", base + PERI_CRG_CLKDIV32,
					PERI_CRG_CLKDIV32_SEL_CLK_HSS2_SDIO_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_hss2_sdio_mux_sels,
					ARRAY_SIZE(clk_hss2_sdio_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_HSS2_SDIO] = devm_xr_clk_hw_gt(dev, "clk_hss2_sdio",
					"clk_hss2_sdio_mux", NULL, base, PERI_CRG_CLKGT12_SET,
					PERI_CRG_CLKGT12_SET_GT_CLK_HSS2_SDIO_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_SDIO_DIV_GPLL] = devm_xr_clk_hw_divider(dev, "clk_hss2_sdio_div_gpll", "clk_hss2_sdio_gpll_sc_gt",
					base + PERI_CRG_CLKDIV33, PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_GPLL_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_GPLL_DIV_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_SDIO_DIV_PPLL1] = devm_xr_clk_hw_divider(dev, "clk_hss2_sdio_div_ppll1", "clk_hss2_sdio_ppll1_sc_gt",
					base + PERI_CRG_CLKDIV33, PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_PPLL1_SHIFT, 6,
					base + PERI_CRG_PERISTAT1, PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_PPLL1_DIV_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_SDIO_GPLL_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_hss2_sdio_gpll_sc_gt",
					"clk_gpll_peri", base + PERI_CRG_CLKDIV33,
					PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_GPLL_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_SDIO_PPLL1_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_hss2_sdio_ppll1_sc_gt",
					"clk_ppll1", base + PERI_CRG_CLKDIV33,
					PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_PPLL1_SHIFT, CLK_GATE_HIWORD_MASK);

	 /*****HSS1_CRG*****/
	base = get_xr_clk_base(XR_CLK_HSIF1CRG);
	if (!base)
		goto init_out;

	dsi_pll0_cfg.base = base;
	g_hws[XR_CLK_DSI_PLL0] = devm_xr_clk_hw_ppll(dev, "clk_dsi_pll0", "clkin_sys",
		&dsi_pll0_cfg, NULL, 0, SAFE_PLL_DSI_PLL0, PLL_FLAGS_DYNAMIC_RATE, 0);

	dsi_pll1_cfg.base = base;
	g_hws[XR_CLK_DSI_PLL1] = devm_xr_clk_hw_ppll(dev, "clk_dsi_pll1", "clkin_sys",
		&dsi_pll1_cfg, NULL, 0, SAFE_PLL_DSI_PLL1, PLL_FLAGS_DYNAMIC_RATE, 0);

	dp_pll0_cfg.base = base;
	g_hws[XR_CLK_DP_PLL0] = devm_xr_clk_hw_ppll(dev, "clk_dp_pll0", "clkin_sys",
		&dp_pll0_cfg, NULL, 0, SAFE_PLL_DP_PLL0, PLL_FLAGS_DYNAMIC_RATE, 0);

	dp_pll1_cfg.base = base;
	g_hws[XR_CLK_DP_PLL1] = devm_xr_clk_hw_ppll(dev, "clk_dp_pll1", "clkin_sys",
		&dp_pll1_cfg, NULL, 0, SAFE_PLL_DP_PLL1, PLL_FLAGS_DYNAMIC_RATE, 0);

	dp_pll2_cfg.base = base;
	g_hws[XR_CLK_DP_PLL2] = devm_xr_clk_hw_ppll(dev, "clk_dp_pll2", "clkin_sys",
		&dp_pll2_cfg, NULL, 0, SAFE_PLL_DP_PLL2, PLL_FLAGS_DYNAMIC_RATE, 0);

	dp_pll3_cfg.base = base;
	g_hws[XR_CLK_DP_PLL3] = devm_xr_clk_hw_ppll(dev, "clk_dp_pll3", "clkin_sys",
		&dp_pll3_cfg, NULL, 0, SAFE_PLL_DP_PLL3, PLL_FLAGS_DYNAMIC_RATE, 0);

	g_hws[XR_CLK_DSI_CDPHY0_GPCLK] = devm_xr_clk_hw_fixed(dev, "clk_dsi_cdphy0_gpclk", 135000000);

	g_hws[XR_CLK_DSI_CDPHY1_GPCLK] = devm_xr_clk_hw_fixed(dev, "clk_dsi_cdphy1_gpclk", 135000000);

	g_hws[XR_CLK_SYS_HSS1] = devm_xr_clk_hw_fixed(dev, "clk_sys_hss1", 38400000);

	g_hws[XR_CLK_HSS1] = devm_xr_clk_hw_fixed_factor(dev, "clk_hss1", "clk_gpll", 1, 2);

	g_hws[XR_CLK_HSS1_NOC_CFG_DIV] = devm_xr_clk_hw_divider(dev, "clk_hss1_noc_cfg_div",
					"clk_hss1", base + HSS1_CRG_CLKDIV0,
					HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_SHIFT, 6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS1_NOC_CFG_INI0_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss1_noc_cfg_ini0_ini", "clk_hss1_noc_cfg_div", 1, 1);

	g_hws[XR_CLK_HSS1_NOC_CFG_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss1_noc_cfg_ini", "clk_hss1_noc_cfg_ini0_ini", 1, 1);

	g_hws[XR_CLK_HSS1_NOC_UFS] = devm_xr_clk_hw_gt(dev, "clk_hss1_noc_ufs",
					"clk_ufs_core_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_UFS_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS1_NOC_USB] = devm_xr_clk_hw_gt(dev, "clk_hss1_noc_usb",
					"clk_usb_bus_early_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_USB_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS1_NOC_ESM] = devm_xr_clk_hw_gt(dev, "clk_hss1_noc_esm",
					"aclk_dptx_esm_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_ESM_SHIFT, 0, 0);

	g_hws[XR_CLK_UFS_CORE_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_ufs_core_sc_gt",
					"clk_hss1", base + HSS1_CRG_CLKDIV1,
					HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_UFS_CORE_DIV] = devm_xr_clk_hw_divider(dev, "clk_ufs_core_div",
					"clk_ufs_core_sc_gt", base + HSS1_CRG_CLKDIV1,
					HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_SHIFT, 6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_UFS_CORE_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_ufs_core_ini",
					"clk_ufs_core_div", 1, 1);

	g_hws[XR_CLK_UFS_CORE] = devm_xr_clk_hw_gt(dev, "clk_ufs_core", "clk_ufs_core_ini",
					NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_CORE_SHIFT, 0, 0);

	g_hws[XR_PCLK_UFS_APB] = devm_xr_clk_hw_gt(dev, "pclk_ufs_apb", "clk_hss1_noc_cfg_ini",
					NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_APB_SHIFT, 0, 0);

	g_hws[XR_CLK_UFS_MPHY_CFG_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_ufs_mphy_cfg_sc_gt",
					"clk_hss1", base + HSS1_CRG_CLKDIV1,
					HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_UFS_MPHY_CFG_DIV] = devm_xr_clk_hw_divider(dev, "clk_ufs_mphy_cfg_div",
					"clk_ufs_mphy_cfg_sc_gt", base + HSS1_CRG_CLKDIV1,
					HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_SHIFT, 6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_UFS_MPHY_CFG] = devm_xr_clk_hw_gt(dev, "clk_ufs_mphy_cfg",
					"clk_ufs_mphy_cfg_div", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_MPHY_CFG_SHIFT, 0, 0);

	g_hws[XR_PCLK_UFS_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_ufs_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_PERF_STAT_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_ACLK_UFS_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev, "aclk_ufs_perf_stat",
					"clk_ufs_core", 1, 1);

	g_hws[XR_PCLK_UFSCTRL_TPC] = devm_xr_clk_hw_gt(dev, "pclk_ufsctrl_tpc",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_PCLK_UFSCTRL_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_UFSCTRL_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_ufsctrl_tpc",
					"clk_ufs_core", 1, 1);

	g_hws[XR_CLK_UFS_ELA] = devm_xr_clk_hw_gt(dev, "clk_ufs_ela", "clk_cfgbus",
					NULL, base, HSS1_CRG_CLKGT1_SET, HSS1_CRG_CLKGT1_SET_GT_CLK_UFS_ELA_SHIFT,
					0, 0);

	g_hws[XR_PCLK_HSS1_SCTRL] = devm_xr_clk_hw_gt(dev, "pclk_hss1_sctrl",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_HSS1_SCTRL_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_COMBOPHY_SRAM] = devm_xr_clk_hw_gt(dev, "pclk_usb_combophy_sram",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_COMBOPHY_APB0] = devm_xr_clk_hw_gt(dev, "pclk_usb_combophy_apb0",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB0_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_COMBOPHY_APB1] = devm_xr_clk_hw_gt(dev, "pclk_usb_combophy_apb1",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB1_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_COMBOPHY_TCA] = devm_xr_clk_hw_gt(dev, "pclk_usb_combophy_tca",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_TCA_SHIFT, 0, 0);

	g_hws[XR_PCLK_EUSB_ABRG_SLV] = devm_xr_clk_hw_gt(dev, "pclk_eusb_abrg_slv",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_EUSB_ABRG_SLV_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_SUBSYS_SCTRL_APB] = devm_xr_clk_hw_gt(dev,
					"pclk_usb_subsys_sctrl_apb", "clk_hss1_noc_cfg_ini", NULL, base,
					HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT, 0, 0);

	g_hws[XR_PCLK_USB_EUSB_APB_SC_GT] = devm_xr_clk_hw_scgt(dev, "pclk_usb_eusb_apb_sc_gt",
					"clk_hss1_noc_cfg_ini0_ini", base + HSS1_CRG_CLKDIV1,
					HSS1_CRG_CLKDIV1_SC_GT_PCLK_USB_EUSB_APB_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_PCLK_USB_EUSB_APB_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_usb_eusb_apb_ini", "pclk_usb_eusb_apb_sc_gt", 1, 1);

	g_hws[XR_PCLK_USB_EUSB_APB] = devm_xr_clk_hw_gt(dev, "pclk_usb_eusb_apb",
					"pclk_usb_eusb_apb_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_EUSB_APB_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_BUS_EARLY_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_usb_bus_early_sc_gt",
					"clk_hss1", base + HSS1_CRG_CLKDIV2,
					HSS1_CRG_CLKDIV2_SC_GT_CLK_USB_BUS_EARLY_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_USB_BUS_EARLY_DIV] = devm_xr_clk_hw_divider(dev, "clk_usb_bus_early_div",
					"clk_usb_bus_early_sc_gt", base + HSS1_CRG_CLKDIV2,
					HSS1_CRG_CLKDIV2_DIV_CLK_USB_BUS_EARLY_SHIFT, 6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_USB_BUS_EARLY_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_USB_BUS_EARLY_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_bus_early_ini", "clk_usb_bus_early_div", 1, 1);

	g_hws[XR_CLK_USB_BUS_EARLY] = devm_xr_clk_hw_gt(dev, "clk_usb_bus_early",
					"clk_usb_bus_early_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_USB_BUS_EARLY_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_BUS_EARLY_NOGT] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_bus_early_nogt", "clk_usb_bus_early_ini", 1, 1);

	g_hws[XR_CLK_USB_COMBOPHY_FW] = devm_xr_clk_hw_gt(dev, "clk_usb_combophy_fw",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_USB_COMBOPHY_FW_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_COMBOPHY_FW_NOGT] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_combophy_fw_nogt", "clk_hss1_noc_cfg_ini", 1, 1);

	g_hws[XR_CLK_USB_COMBOPHY_SUSPEND] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_combophy_suspend", "clkin_ref", 1, 1);

	g_hws[XR_CLK_USB_CONTROLLER_SUSPEND] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_controller_suspend", "clkin_ref", 1, 1);

	g_hws[XR_CLK_USB_REF_ALT] = devm_xr_clk_hw_gt(dev, "clk_usb_ref_alt", "clk_sys_hss1",
					NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_USB_REF_ALT_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_EUSB_REF] = devm_xr_clk_hw_gt(dev, "clk_usb_eusb_ref", "clk_sys_hss1",
					NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_USB_EUSB_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_EUSB_REF_DIV] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_eusb_ref_div", "clk_sys_hss1", 1, 2);

	g_hws[XR_CLK_USB_CONTROLLER_REF_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_controller_ref_ini", "clk_usb_eusb_ref_div", 1, 1);

	g_hws[XR_CLK_USB_CONTROLLER_REF] = devm_xr_clk_hw_gt(dev, "clk_usb_controller_ref",
					"clk_usb_controller_ref_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_USB_CONTROLLER_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_USB_CONTROLLER_REF_NOGT] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_usb_controller_ref_nogt", "clk_usb_controller_ref_ini", 1, 1);

	g_hws[XR_PCLK_USB_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_usb_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_USB_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev, "aclk_usb_perf_stat",
					"clk_usb_bus_early", 1, 1);

	g_hws[XR_PCLK_USBCTRL_TPC] = devm_xr_clk_hw_gt(dev, "pclk_usbctrl_tpc",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_USBCTRL_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_USBCTRL_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_usbctrl_tpc",
					"clk_usb_bus_early", 1, 1);

	g_hws[XR_PCLK_DPTX_CONTROLLER_APB0] = devm_xr_clk_hw_gt(dev,
					"pclk_dptx_controller_apb0", "clk_hss1_noc_cfg_ini", NULL, base,
					HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT, 0, 0);

	g_hws[XR_PCLK_DPTX_SCTRL_APB1] = devm_xr_clk_hw_gt(dev, "pclk_dptx_sctrl_apb1",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_SCTRL_APB1_SHIFT, 0, 0);

	g_hws[XR_PCLK_DPTX_MESSAGEBUS] = devm_xr_clk_hw_gt(dev, "pclk_dptx_messagebus",
					"clk_hss1_noc_cfg_ini", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_MESSAGEBUS_SHIFT, 0, 0);

	g_hws[XR_CLK_DPTX_CONTROLLER_AUX16MHZ_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_dptx_ct_aux16mhz_sc_gt", "clk_hss1", base + HSS1_CRG_CLKDIV2,
					HSS1_CRG_CLKDIV2_SC_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_DPTX_CONTROLLER_AUX16MHZ_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_dptx_ct_aux16mhz_div", "clk_dptx_ct_aux16mhz_sc_gt",
					base + HSS1_CRG_CLKDIV2,
					HSS1_CRG_CLKDIV2_DIV_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT, 6,
					base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_DPTX_CONTROLLER_AUX16MHZ] = devm_xr_clk_hw_gt(dev,
					"clk_dptx_controller_aux16mhz", "clk_dptx_ct_aux16mhz_div", NULL,
					base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT, 0, 0);

	g_hws[XR_CLK_DPTX_ESM_AUX16MHZ] = devm_xr_clk_hw_gt(dev, "clk_dptx_esm_aux16mhz",
					"clk_dptx_ct_aux16mhz_div", NULL, base, HSS1_CRG_CLKGT0_SET,
					HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT, 0, 0);

	g_hws[XR_ACLK_DPTX_ESM_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_dptx_esm_ini",
					"clk_hss1", 1, 4);

	g_hws[XR_CLK_HSS12DPU_DP_IPI0_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dp_ipi0_sc_gt", "clk_dp_pll0", base + HSS1_CRG_CLKDIV4,
					HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI0_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dp_ipi0_div", "clk_hss12dpu_dp_ipi0_sc_gt",
					base + HSS1_CRG_CLKDIV4, HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI0_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI0] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dp_ipi0",
					"clk_hss12dpu_dp_ipi0_div", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI0_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DP_IPI1_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dp_ipi1_sc_gt", "clk_dp_pll1", base + HSS1_CRG_CLKDIV4,
					HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI1_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI1_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dp_ipi1_div", "clk_hss12dpu_dp_ipi1_sc_gt",
					base + HSS1_CRG_CLKDIV4, HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI1_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI1_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI1] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dp_ipi1",
					"clk_hss12dpu_dp_ipi1_div", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI1_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DP_IPI2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dp_ipi2_sc_gt", "clk_dp_pll2", base + HSS1_CRG_CLKDIV5,
					HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI2_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI2_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dp_ipi2_div", "clk_hss12dpu_dp_ipi2_sc_gt",
					base + HSS1_CRG_CLKDIV5, HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI2_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI2_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI2] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dp_ipi2",
					"clk_hss12dpu_dp_ipi2_div", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI2_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DP_IPI3_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dp_ipi3_sc_gt", "clk_dp_pll3", base + HSS1_CRG_CLKDIV5,
					HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI3_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI3_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dp_ipi3_div", "clk_hss12dpu_dp_ipi3_sc_gt",
					base + HSS1_CRG_CLKDIV5, HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI3_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI3_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DP_IPI3] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dp_ipi3",
					"clk_hss12dpu_dp_ipi3_div", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI3_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI0_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dsi_ipi0_sc_gt", "clk_dsi_pll0", base + HSS1_CRG_CLKDIV6,
					HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI0_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dsi_ipi0_div", "clk_hss12dpu_dsi_ipi0_sc_gt",
					base + HSS1_CRG_CLKDIV6, HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI0_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI0_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI0_MUX] = devm_xr_clk_hw_mux(dev,
					"clk_hss12dpu_dsi_ipi0_mux", base + HSS1_CRG_HSS1CTRL0,
					HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI0_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_hss12dpu_dsi_ipi0_mux_sels,
					ARRAY_SIZE(clk_hss12dpu_dsi_ipi0_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI0] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dsi_ipi0",
					"clk_hss12dpu_dsi_ipi0_mux", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI1_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_hss12dpu_dsi_ipi1_sc_gt", "clk_dsi_pll1", base + HSS1_CRG_CLKDIV6,
					HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI1_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_hss12dpu_dsi_ipi1_div", "clk_hss12dpu_dsi_ipi1_sc_gt",
					base + HSS1_CRG_CLKDIV6, HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI1_SHIFT,
					6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI1_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI1_MUX] = devm_xr_clk_hw_mux(dev,
					"clk_hss12dpu_dsi_ipi1_mux", base + HSS1_CRG_HSS1CTRL0,
					HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI1_SHIFT, 1,
					CLK_MUX_HIWORD_MASK, clk_hss12dpu_dsi_ipi1_mux_sels,
					ARRAY_SIZE(clk_hss12dpu_dsi_ipi1_mux_sels), NULL, 0, 0);

	g_hws[XR_CLK_HSS12DPU_DSI_IPI1] = devm_xr_clk_hw_gt(dev, "clk_hss12dpu_dsi_ipi1",
					"clk_hss12dpu_dsi_ipi1_mux", NULL, base, HSS1_CRG_CLKGT1_SET,
					HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT, 0, 0);

	g_hws[XR_CLK_REF_CDPHY] = devm_xr_clk_hw_gt(dev, "clk_ref_cdphy", "clk_sys_hss1", NULL,
					base, HSS1_CRG_CLKGT1_SET, HSS1_CRG_CLKGT1_SET_GT_CLK_REF_CDPHY_SHIFT, 0,
					0);

	g_hws[XR_CLK_DSI_SYS_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_dsi_sys_sc_gt", "clk_hss1",
					base + HSS1_CRG_CLKDIV10, HSS1_CRG_CLKDIV10_SC_GT_CLK_DSI_SYS_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_DSI_SYS_DIV] = devm_xr_clk_hw_divider(dev, "clk_dsi_sys_div",
					"clk_dsi_sys_sc_gt", base + HSS1_CRG_CLKDIV10,
					HSS1_CRG_CLKDIV10_DIV_CLK_DSI_SYS_SHIFT, 6, base + HSS1_CRG_CLKST3,
					HSS1_CRG_CLKST3_DIV_DONE_CLK_DSI_SYS_SHIFT, CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_DSI_SYS_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_dsi_sys_ini",
					"clk_dsi_sys_div", 1, 1);

	 /*****HSS2_CRG*****/
	base = get_xr_clk_base(XR_CLK_HSIF2CRG);
	if (!base)
		goto init_out;

	g_hws[XR_CLK_HSS2] = devm_xr_clk_hw_fixed_factor(dev, "clk_hss2", "clk_gpll_peri", 1, 4);

	g_hws[XR_CLK_SYS_HSS2] = devm_xr_clk_hw_fixed_factor(dev, "clk_sys_hss2", "clkin_sys",
					1, 1);

	g_hws[XR_CLK_HSS2_NOC_CFG_DIV] = devm_xr_clk_hw_divider(dev, "clk_hss2_noc_cfg_div",
					"clk_hss2", base + HSS2_CRG_CLKDIV0,
					HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_CFG_SHIFT, 6, base + HSS2_CRG_CLKST3,
					HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_CFG_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_NOC_CFG_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss2_noc_cfg_ini", "clk_hss2_noc_cfg_div", 1, 1);

	g_hws[XR_CLK_HSS2_NOC_DATA_DIV] = devm_xr_clk_hw_divider(dev, "clk_hss2_noc_data_div",
					"clk_hss2", base + HSS2_CRG_CLKDIV0,
					HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_DATA_SHIFT, 6, base + HSS2_CRG_CLKST3,
					HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_DATA_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_NOC_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss2_noc_data_ini", "clk_hss2_noc_data_div", 1, 1);

	g_hws[XR_CLK_HSS2_NOC_SYS1CFG_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss2_noc_sys1cfg_ini", "clk_cfgbus", 1, 1);

	g_hws[XR_CLK_HSS2_NOC_PCIE0] = devm_xr_clk_hw_gt(dev, "clk_hss2_noc_pcie0",
					"aclk_pcie0_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE0_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_NOC_PCIE1] = devm_xr_clk_hw_gt(dev, "clk_hss2_noc_pcie1",
					"aclk_pcie1_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE1_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_NOC_PCIE2] = devm_xr_clk_hw_gt(dev, "clk_hss2_noc_pcie2",
					"aclk_pcie2_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE2_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_NOC_PCIE3] = devm_xr_clk_hw_gt(dev, "clk_hss2_noc_pcie3",
					"aclk_pcie3_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE3_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_NOC_SDIO] = devm_xr_clk_hw_gt(dev, "clk_hss2_noc_sdio",
					"hclk_sdio_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_SDIO_SHIFT, 0, 0);

	g_hws[XR_PCLK_PCIE_SUB0_APB] = devm_xr_clk_hw_gt(dev, "pclk_pcie_sub0_apb",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB0_APB_SHIFT, 0, 0);

	g_hws[XR_PCLK_PCIE_SUB1_APB] = devm_xr_clk_hw_gt(dev, "pclk_pcie_sub1_apb",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB1_APB_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE0_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_pcie0_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV3,
					HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE0_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE0_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_pcie0_axi_div",
					"aclk_pcie0_axi_sc_gt", base + HSS2_CRG_CLKDIV3,
					HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE0_AXI_SHIFT, 6, base + HSS2_CRG_CLKST4,
					HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE0_AXI_MST_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE0_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie0_axi_ini",
					"aclk_pcie0_axi_div", 1, 1);

	g_hws[XR_ACLK_PCIE0_AXI_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie0_axi_mst",
					"aclk_pcie0_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE0_AXI_SLV] = devm_xr_clk_hw_gt(dev, "aclk_pcie0_axi_slv",
					"aclk_pcie0_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_SLV_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE_AUX_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_pcie_aux_ini",
					"clk_pcie_aux", 1, 1);

	g_hws[XR_CLK_PCIE0_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie0_aux", "clk_pcie_aux_ini",
					NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE0_AUX_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE0_FW_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_pcie0_fw_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV1,
					HSS2_CRG_CLKDIV1_SC_GT_CLK_PCIE0_FW_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_PCIE_FW_DIV] = devm_xr_clk_hw_divider(dev, "clk_pcie_fw_div",
					"clk_pcie0_fw_sc_gt", base + HSS2_CRG_CLKDIV1,
					HSS2_CRG_CLKDIV1_DIV_CLK_PCIE0_FW_SHIFT, 6, base + HSS2_CRG_CLKST3,
					HSS2_CRG_CLKST3_DIV_DONE_CLK_PCIE0_FW_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_PCIE_FW_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_pcie_fw_ini",
					"clk_pcie_fw_div", 1, 1);

	g_hws[XR_CLK_PCIE0_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie0_fw", "clk_pcie_fw_ini", NULL,
					base, HSS2_CRG_CLKGT0_SET, HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE0_FW_SHIFT, 0,
					0);

	g_hws[XR_CLK_PCIE_FW_NOGT] = devm_xr_clk_hw_fixed_factor(dev, "clk_pcie_fw_nogt",
					"clk_pcie_fw_ini", 1, 1);

	g_hws[XR_ACLK_PCIE1_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_pcie1_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV3,
					HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE1_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE1_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_pcie1_axi_div",
					"aclk_pcie1_axi_sc_gt", base + HSS2_CRG_CLKDIV3,
					HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE1_AXI_SHIFT, 6, base + HSS2_CRG_CLKST4,
					HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE1_AXI_MST_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE1_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie1_axi_ini",
					"aclk_pcie1_axi_div", 1, 1);

	g_hws[XR_ACLK_PCIE1_AXI_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie1_axi_mst",
					"aclk_pcie1_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE1_AXI_SLV] = devm_xr_clk_hw_gt(dev, "aclk_pcie1_axi_slv",
					"aclk_pcie1_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_SLV_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE1_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie1_aux", "clk_pcie_aux_ini",
					NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE1_AUX_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE1_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie1_fw", "clk_pcie_fw_ini", NULL,
					base, HSS2_CRG_CLKGT0_SET, HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE1_FW_SHIFT, 0,
					0);

	g_hws[XR_ACLK_PCIE2_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_pcie2_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV4,
					HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE2_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE2_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_pcie2_axi_div",
					"aclk_pcie2_axi_sc_gt", base + HSS2_CRG_CLKDIV4,
					HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE2_AXI_SHIFT, 6, base + HSS2_CRG_CLKST4,
					HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE2_AXI_MST_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE2_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie2_axi_ini",
					"aclk_pcie2_axi_div", 1, 1);

	g_hws[XR_ACLK_PCIE2_AXI_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie2_axi_mst",
					"aclk_pcie2_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE2_AXI_SLV] = devm_xr_clk_hw_gt(dev, "aclk_pcie2_axi_slv",
					"aclk_pcie2_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_SLV_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE2_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie2_aux", "clk_pcie_aux_ini",
					NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE2_AUX_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE2_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie2_fw", "clk_pcie_fw_ini", NULL,
					base, HSS2_CRG_CLKGT0_SET, HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE2_FW_SHIFT, 0,
					0);

	g_hws[XR_ACLK_PCIE3_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_pcie3_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV4,
					HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE3_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE3_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_pcie3_axi_div",
					"aclk_pcie3_axi_sc_gt", base + HSS2_CRG_CLKDIV4,
					HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE3_AXI_SHIFT, 6, base + HSS2_CRG_CLKST4,
					HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE3_AXI_MST_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE3_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie3_axi_ini",
					"aclk_pcie3_axi_div", 1, 1);

	g_hws[XR_ACLK_PCIE3_AXI_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie3_axi_mst",
					"aclk_pcie3_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE3_AXI_SLV] = devm_xr_clk_hw_gt(dev, "aclk_pcie3_axi_slv",
					"aclk_pcie3_axi_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_SLV_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE3_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie3_aux", "clk_pcie_aux_ini",
					NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE3_AUX_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE3_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie3_fw", "clk_pcie_fw_ini", NULL,
					base, HSS2_CRG_CLKGT0_SET, HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE3_FW_SHIFT, 0,
					0);

	g_hws[XR_HCLK_SDIO_SC_GT] = devm_xr_clk_hw_scgt(dev, "hclk_sdio_sc_gt", "clk_hss2",
					base + HSS2_CRG_CLKDIV1, HSS2_CRG_CLKDIV1_SC_GT_HCLK_SDIO_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_HCLK_SDIO_DIV] = devm_xr_clk_hw_divider(dev, "hclk_sdio_div",
					"hclk_sdio_sc_gt", base + HSS2_CRG_CLKDIV1,
					HSS2_CRG_CLKDIV1_DIV_HCLK_SDIO_SHIFT, 6, base + HSS2_CRG_CLKST3,
					HSS2_CRG_CLKST3_DIV_DONE_HCLK_SDIO_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_HCLK_SDIO_INI] = devm_xr_clk_hw_fixed_factor(dev, "hclk_sdio_ini",
					"hclk_sdio_div", 1, 1);

	g_hws[XR_HCLK_SDIO] = devm_xr_clk_hw_gt(dev, "hclk_sdio", "hclk_sdio_ini", NULL, base,
					HSS2_CRG_CLKGT1_SET, HSS2_CRG_CLKGT1_SET_GT_HCLK_SDIO_SHIFT, 0, 0);

	g_hws[XR_ACLK_SDIO] = devm_xr_clk_hw_gt(dev, "aclk_sdio", "hclk_sdio_ini", NULL, base,
					HSS2_CRG_CLKGT1_SET, HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_SHIFT, 0, 0);

	g_hws[XR_CLK_SDIO_BASE] = devm_xr_clk_hw_gt(dev, "clk_sdio_base", "hclk_sdio_ini", NULL,
					base, HSS2_CRG_CLKGT1_SET, HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_BASE_SHIFT, 0,
					0);

	g_hws[XR_CLK_SDIO_TIMER] = devm_xr_clk_hw_gt(dev, "clk_sdio_timer", "clkin_ref",
					NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TIMER_SHIFT, 0, 0);

	g_hws[XR_CLK_SDIO_CTIMER] = devm_xr_clk_hw_gt(dev, "clk_sdio_ctimer", "clkin_ref",
					NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CTIMER_SHIFT, 0, 0);

	g_hws[XR_CLK_SDIO_TX_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_sdio_tx_sc_gt",
					"clk_hss2_sdio", base + HSS2_CRG_CLKDIV1,
					HSS2_CRG_CLKDIV1_SC_GT_CLK_SDIO_TX_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_SDIO_TX_DIV0] = devm_xr_clk_hw_fixed_factor(dev, "clk_sdio_tx_div0",
					"clk_sdio_tx_sc_gt", 1, 1);

	g_hws[XR_CLK_SDIO_TX_DIV] = devm_xr_clk_hw_fixed_factor(dev, "clk_sdio_tx_div",
					"clk_sdio_tx_div0", 1, 1);

	g_hws[XR_CLK_SDIO_TX_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_sdio_tx_ini",
					"clk_sdio_tx_div", 1, 4);

	g_hws[XR_CLK_SDIO_TX] = devm_xr_clk_hw_gt(dev, "clk_sdio_tx", "clk_sdio_tx_ini", NULL,
					base, HSS2_CRG_CLKGT1_SET, HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TX_SHIFT, 0,
					0);

	g_hws[XR_CLK_SDIO_CARD] = devm_xr_clk_hw_gt(dev, "clk_sdio_card", "clk_sdio_tx_ini",
					NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CARD_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_TCU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_tcu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_TCU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_PCIE0_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_pcie0_tbu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE0_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_PCIE1_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_pcie1_tbu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE1_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_PCIE2_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_pcie2_tbu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE2_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_PCIE3_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_pcie3_tbu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE3_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_SDIO_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_sdio_tbu",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_SDIO_TBU_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SCTRL] = devm_xr_clk_hw_gt(dev, "pclk_hss2_sctrl",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SCTRL_SHIFT, 0, 0);

	g_hws[XR_PCLK_PCIE0_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_pcie0_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE0_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE0_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie0_perf_stat", "aclk_pcie0_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE1_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_pcie1_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE1_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE1_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie1_perf_stat", "aclk_pcie1_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE2_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_pcie2_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE2_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE2_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie2_perf_stat", "aclk_pcie2_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE3_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_pcie3_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE3_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE3_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie3_perf_stat", "aclk_pcie3_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_HSS2_TCU_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_hss2_tcu_perf_stat",
					"pclk_perfmon_peri", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_TCU_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_TCU_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_hss2_tcu_perf_stat", "aclk_hss2_tcu", 1, 1);

	g_hws[XR_ACLK_PCIE0_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie0_tpc",
					"aclk_pcie0_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE0_TPC] = devm_xr_clk_hw_gt(dev, "pclk_pcie0_tpc",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE0_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE1_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie1_tpc",
					"aclk_pcie1_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE1_TPC] = devm_xr_clk_hw_gt(dev, "pclk_pcie1_tpc",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE1_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE2_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie2_tpc",
					"aclk_pcie2_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE2_TPC] = devm_xr_clk_hw_gt(dev, "pclk_pcie2_tpc",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE2_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE3_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie3_tpc",
					"aclk_pcie3_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE3_TPC] = devm_xr_clk_hw_gt(dev, "pclk_pcie3_tpc",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE3_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_TCU_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_hss2_tcu_tpc",
					"aclk_hss2_tcu", 1, 1);

	g_hws[XR_PCLK_HSS2_TCU_TPC] = devm_xr_clk_hw_gt(dev, "pclk_hss2_tcu_tpc",
					"clk_hss2_noc_cfg_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_TCU_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_CRG_HSS2] = devm_xr_clk_hw_gt(dev, "pclk_crg_hss2", "pclk_crg_peri", NULL,
					base, PERI_CRG_CLKGT12_SET, PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_HSS2_SHIFT,
					0, 0);

	g_hws[XR_PCLK_CRG_HSS2_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_crg_hss2_abrg_slv", "clk_hss2_noc_cfg_ini", 1, 1);

	g_hws[XR_PCLK_CRG_HSS2_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_crg_hss2_abrg_mst", "pclk_crg_hss2", 1, 1);

	g_hws[XR_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV] = devm_xr_clk_hw_gt(dev,
					"pclk_hss2_smmu_sctrl_abrg_slv", "clk_hss2_noc_cfg_ini", NULL, base,
					HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SMMU_SCTRL_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_hss2_smmu_sctrl_abrg_mst", "aclk_hss2_tcu", 1, 1);

	g_hws[XR_PCLK_HSS2_SMMU_TCU_ABRG_SLV] = devm_xr_clk_hw_gt(dev,
					"pclk_hss2_smmu_tcu_abrg_slv", "clk_hss2_noc_cfg_ini", NULL, base,
					HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SMMU_TCU_ABRG_SLV_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SMMU_TCU_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_hss2_smmu_tcu_abrg_mst", "aclk_hss2_tcu", 1, 1);

	g_hws[XR_ACLK_SDIO_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "aclk_sdio_abrg_slv",
					"aclk_sdio", 1, 1);

	g_hws[XR_ACLK_SDIO_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_sdio_abrg_mst",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT1_SET,
					HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE0_AXI_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie0_axi_abrg_slv", "aclk_pcie0_axi_mst", 1, 1);

	g_hws[XR_ACLK_PCIE0_AXI_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie0_axi_abrg_mst",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE1_AXI_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie1_axi_abrg_slv", "aclk_pcie1_axi_mst", 1, 1);

	g_hws[XR_ACLK_PCIE1_AXI_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie1_axi_abrg_mst",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE2_AXI_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie2_axi_abrg_slv", "aclk_pcie2_axi_mst", 1, 1);

	g_hws[XR_ACLK_PCIE2_AXI_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie2_axi_abrg_mst",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE3_AXI_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie3_axi_abrg_slv", "aclk_pcie3_axi_mst", 1, 1);

	g_hws[XR_ACLK_PCIE3_AXI_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie3_axi_abrg_mst",
					"clk_hss2_noc_data_ini", NULL, base, HSS2_CRG_CLKGT0_SET,
					HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_SUB_PCIE_AUX] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss2_sub_pcie_aux", "clk_pcie_aux_ini", 1, 1);

	g_hws[XR_PCLK_HSS2_SUB_PERFMON] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_hss2_sub_perfmon", "pclk_perfmon_peri", 1, 1);

	g_hws[XR_CLK_HSS2_SUB_CFG] = devm_xr_clk_hw_fixed_factor(dev, "clk_hss2_sub_cfg",
					"clk_hss2_noc_cfg_ini", 1, 1);

	g_hws[XR_CLK_HSS2_SUB_DATA] = devm_xr_clk_hw_fixed_factor(dev, "clk_hss2_sub_data",
					"clk_hss2_noc_data_ini", 1, 1);

	g_hws[XR_ACLK_PCIE4_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_pcie4_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV5,
					HSS2_CRG_CLKDIV5_SC_GT_ACLK_PCIE4_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_PCIE4_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_pcie4_axi_div",
					"aclk_pcie4_axi_sc_gt", base + HSS2_CRG_CLKDIV5,
					HSS2_CRG_CLKDIV5_DIV_ACLK_PCIE4_AXI_SHIFT, 6, base + HSS2_CRG_CLKST4,
					HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE4_AXI_DIV_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_SUB_PCIE_FW] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_hss2_sub_pcie_fw", "clk_pcie_fw_ini", 1, 1);

	g_hws[XR_ACLK_XGMAC_AXI_SC_GT] = devm_xr_clk_hw_scgt(dev, "aclk_xgmac_axi_sc_gt",
					"clk_hss2", base + HSS2_CRG_CLKDIV2,
					HSS2_CRG_CLKDIV2_SC_GT_ACLK_XGMAC_AXI_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_ACLK_XGMAC_AXI_DIV] = devm_xr_clk_hw_divider(dev, "aclk_xgmac_axi_div",
					"aclk_xgmac_axi_sc_gt", base + HSS2_CRG_CLKDIV2,
					HSS2_CRG_CLKDIV2_DIV_ACLK_XGMAC_AXI_SHIFT, 6, base + HSS2_CRG_CLKST3,
					HSS2_CRG_CLKST3_DIV_DONE_ACLK_XGMAC_AXI_DIV_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_HSS2_SUB_NOC_CFG] = devm_xr_clk_hw_gt(dev, "clk_hss2_sub_noc_cfg",
					"clk_hss2_sub_cfg", NULL, base, HSS2_CRG_CLKGT2_SET,
					HSS2_CRG_CLKGT2_SET_GT_CLK_HSS2_SUB_NOC_CFG_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SUB_CRG] = devm_xr_clk_hw_gt(dev, "pclk_hss2_sub_crg",
					"clk_hss2_sub_cfg", NULL, base, HSS2_CRG_CLKGT2_SET,
					HSS2_CRG_CLKGT2_SET_GT_PCLK_HSS2_SUB_CRG_SHIFT, 0, 0);

	 /*****HSS2SUB_CRG*****/
	base = get_xr_clk_base(XR_CLK_HSIF2SUBCRG);
	if (!base)
		goto init_out;

	/* hss2 pll vote_en register is safety, handle to fixed in this version */
	pcie_pll_cfg.base = base;
	g_hws[XR_CLK_PCIE_PLL] = devm_xr_clk_hw_ppll(dev, "clk_pcie_pll", "clk_sys_hss2",
		&pcie_pll_cfg, pcie_pll_rate_table, ARRAY_SIZE(pcie_pll_rate_table),
		0, PLL_FLAGS_FIXED_RATE, 0);

	eth_pll_cfg.base = base;
	g_hws[XR_CLK_ETH_PLL] = devm_xr_clk_hw_ppll(dev, "clk_eth_pll", "clk_sys_hss2",
		&eth_pll_cfg, NULL, 0, SAFE_PLL_ETH_PLL, PLL_FLAGS_DYNAMIC_RATE, 0);

	g_hws[XR_CLK_HSS2_SUB_NOC_DATA] = devm_xr_clk_hw_gt(dev, "clk_hss2_sub_noc_data",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_HSS2_SUB_NOC_DATA_SHIFT, 0, 0);

	g_hws[XR_CLK_HSS2_SUB_NOC_PCIE4] = devm_xr_clk_hw_gt(dev, "clk_hss2_sub_noc_pcie4",
					"aclk_pcie4_axi_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_HSS2_SUB_NOC_PCIE4_SHIFT, 0, 0);

	g_hws[XR_PCLK_PCIE_SUB2_APB] = devm_xr_clk_hw_gt(dev, "pclk_pcie_sub2_apb",
					"clk_hss2_sub_cfg", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB2_APB_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE4_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie4_axi_ini",
					"aclk_pcie4_axi_div", 1, 1);

	g_hws[XR_ACLK_PCIE4_AXI_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie4_axi_mst",
					"aclk_pcie4_axi_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_ACLK_PCIE4_AXI_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE4_AXI_SLV] = devm_xr_clk_hw_gt(dev, "aclk_pcie4_axi_slv",
					"aclk_pcie4_axi_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_ACLK_PCIE4_AXI_SLV_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE4_AUX] = devm_xr_clk_hw_gt(dev, "clk_pcie4_aux",
					"clk_hss2_sub_pcie_aux", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_PCIE4_AUX_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE4_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie4_fw", "clk_hss2_sub_pcie_fw",
					NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_PCIE4_FW_SHIFT, 0, 0);

	g_hws[XR_CLK_PCIE5_FW] = devm_xr_clk_hw_gt(dev, "clk_pcie5_fw", "clk_hss2_sub_pcie_fw",
					NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_PCIE5_FW_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_TXPATH_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_xgmac_txpath_sc_gt",
					"clk_eth_pll", base + HSS2_SUB_CRG_CLKDIV0,
					HSS2_SUB_CRG_CLKDIV0_SC_GT_CLK_XGMAC_TXPATH_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_XGMAC_TXPATH_DIV] = devm_xr_clk_hw_divider(dev, "clk_xgmac_txpath_div",
					"clk_xgmac_txpath_sc_gt", base + HSS2_SUB_CRG_CLKDIV0,
					HSS2_SUB_CRG_CLKDIV0_DIV_CLK_XGMAC_TXPATH_SHIFT, 6,
					base + HSS2_SUB_CRG_CLKST3,
					HSS2_SUB_CRG_CLKST3_DIV_DONE_CLK_XGMAC_TXPATH_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_XGMAC_TXPATH_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_txpath_ini", "clk_xgmac_txpath_div", 1, 1);

	g_hws[XR_CLK_XGMAC_TXPATH] = devm_xr_clk_hw_gt(dev, "clk_xgmac_txpath",
					"clk_xgmac_txpath_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_TXPATH_SHIFT, 0, 0);

	g_hws[XR_PCLK_XGMAC_CSR] = devm_xr_clk_hw_gt(dev, "pclk_xgmac_csr", "clk_hss2_sub_cfg",
					NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_XGMAC_CSR_SHIFT, 0, 0);

	g_hws[XR_ACLK_XGMAC_AXI_INI] = devm_xr_clk_hw_fixed_factor(dev, "aclk_xgmac_axi_ini",
					"aclk_xgmac_axi_div", 1, 1);

	g_hws[XR_ACLK_XGMAC_AXI] = devm_xr_clk_hw_gt(dev, "aclk_xgmac_axi",
					"aclk_xgmac_axi_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_ACLK_XGMAC_AXI_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_PTP_REF] = devm_xr_clk_hw_gt(dev, "clk_xgmac_ptp_ref",
					"clk_hss2_sub_cfg", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_PTP_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_LOCAL_PTP_REF] = devm_xr_clk_hw_gt(dev, "clk_xgmac_local_ptp_ref",
					"clk_hss2_sub_cfg", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_LOCAL_PTP_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_PTP_TS_REF_SW] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_ptp_ts_ref_sw", "clk_hss2_sub_cfg", 1, 1);

	g_hws[XR_CLK_XGMAC_PTP_TS_REF] = devm_xr_clk_hw_gt(dev, "clk_xgmac_ptp_ts_ref",
					"clk_xgmac_ptp_ts_ref_sw", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_PTP_TS_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_PTP_PPS_REF_SW] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_ptp_pps_ref_sw", "clk_hss2_sub_cfg", 1, 1);

	g_hws[XR_CLK_XGMAC_PTP_PPS_REF] = devm_xr_clk_hw_gt(dev, "clk_xgmac_ptp_pps_ref",
					"clk_xgmac_ptp_pps_ref_sw", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_PTP_PPS_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_PTP_SCH_REF_SW] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_ptp_sch_ref_sw", "clk_hss2_sub_cfg", 1, 1);

	g_hws[XR_CLK_XGMAC_PTP_SCH_REF] = devm_xr_clk_hw_gt(dev, "clk_xgmac_ptp_sch_ref",
					"clk_xgmac_ptp_sch_ref_sw", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_PTP_SCH_REF_SHIFT, 0, 0);

	g_hws[XR_CLK_XGMAC_TX_INV] = devm_xr_clk_hw_fixed_factor(dev, "clk_xgmac_tx_inv",
					"clk_xgmac_txpath_ini", 1, 1);

	g_hws[XR_CLK_XGMAC_TXPATH_INV_MUX] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_txpath_inv_mux", "clk_hss2_sub_cfg", 1, 1);

	g_hws[XR_CLK_XGMAC_TXPATH_INV] = devm_xr_clk_hw_gt(dev, "clk_xgmac_txpath_inv",
					"clk_xgmac_txpath_inv_mux", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_TXPATH_INV_SHIFT, 0, 0);

	g_hws[XR_CLK_REGMII_RX] = devm_xr_clk_hw_fixed(dev, "clk_rgmii_rx", 125000000);

	g_hws[XR_CLK_XGMAC_RXPATH_INV_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_xgmac_rxpath_inv_ini", "clk_rgmii_rx", 1, 1);

	g_hws[XR_CLK_XGMAC_RXPATH_INV] = devm_xr_clk_hw_gt(dev, "clk_xgmac_rxpath_inv",
					"clk_xgmac_rxpath_inv_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_XGMAC_RXPATH_INV_SHIFT, 0, 0);

	g_hws[XR_SC_CLK_ETH_PHASE_MODULATOR] = devm_xr_clk_hw_scgt(dev,
					"sc_clk_eth_phase_modulator", "clk_eth_pll",
					base + HSS2_SUB_CRG_CLKDIV0,
					HSS2_SUB_CRG_CLKDIV0_SC_CLK_ETH_PHASE_MODULATOR_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_ETH_PHASE_MODULATOR_DIV] = devm_xr_clk_hw_divider(dev,
					"clk_eth_phase_modulator_div", "sc_clk_eth_phase_modulator",
					base + HSS2_SUB_CRG_CLKDIV0,
					HSS2_SUB_CRG_CLKDIV0_DIV_CLK_ETH_PHASE_MODULATOR_SHIFT, 6,
					base + HSS2_SUB_CRG_CLKST3,
					HSS2_SUB_CRG_CLKST3_DIV_DONE_CLK_ETH_PHASE_MODULATOR_SHIFT,
					CLK_DIVIDER_HIWORD_MASK);

	g_hws[XR_CLK_ETH_PHASE_MODULATOR_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_eth_phase_modulator_ini", "clk_eth_phase_modulator_div", 1, 1);

	g_hws[XR_CLK_ETH_PHASE_MODULATOR] = devm_xr_clk_hw_gt(dev, "clk_eth_phase_modulator",
					"clk_eth_phase_modulator_ini", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_CLK_ETH_PHASE_MODULATOR_SHIFT, 0, 0);

	g_hws[XR_PCLK_ETH_SCTRL] = devm_xr_clk_hw_gt(dev, "pclk_eth_sctrl", "clk_hss2_sub_cfg",
					NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_ETH_SCTRL_SHIFT, 0, 0);

	g_hws[XR_PCLK_XPCS_XGMII_CSR] = devm_xr_clk_hw_gt(dev, "pclk_xpcs_xgmii_csr",
					"clk_hss2_sub_cfg", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_XPCS_XGMII_CSR_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_PCIE4_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_pcie4_tbu",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE4_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_HSS2_ETH_TBU] = devm_xr_clk_hw_gt(dev, "aclk_hss2_eth_tbu",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_ACLK_HSS2_ETH_TBU_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SUB_SMMU_SCTRL] = devm_xr_clk_hw_gt(dev, "pclk_hss2_sub_smmu_sctrl",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_HSS2_SUB_SMMU_SCTRL_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SUB_SCTRL] = devm_xr_clk_hw_gt(dev, "pclk_hss2_sub_sctrl",
					"clk_hss2_sub_cfg", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_HSS2_SUB_SCTRL_SHIFT, 0, 0);

	g_hws[XR_PCLK_PCIE4_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_pcie4_perf_stat",
					"pclk_hss2_sub_perfmon", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_PCIE4_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE4_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie4_perf_stat", "aclk_pcie4_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_ETH_PERF_STAT] = devm_xr_clk_hw_gt(dev, "pclk_eth_perf_stat",
					"pclk_hss2_sub_perfmon", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_ETH_PERF_STAT_SHIFT, 0, 0);

	g_hws[XR_ACLK_ETH_PERF_STAT] = devm_xr_clk_hw_fixed_factor(dev, "aclk_eth_perf_stat",
					"aclk_eth_abrg_mst", 1, 1);

	g_hws[XR_ACLK_PCIE4_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_pcie4_tpc",
					"aclk_pcie4_axi_abrg_mst", 1, 1);

	g_hws[XR_PCLK_PCIE4_TPC] = devm_xr_clk_hw_gt(dev, "pclk_pcie4_tpc", "clk_hss2_sub_cfg",
					NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_PCIE4_TPC_SHIFT, 0, 0);

	g_hws[XR_ACLK_ETH_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_eth_tpc",
					"aclk_eth_abrg_mst", 1, 1);

	g_hws[XR_PCLK_ETH_TPC] = devm_xr_clk_hw_gt(dev, "pclk_eth_tpc", "clk_hss2_sub_cfg",
					NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_ETH_TPC_SHIFT, 0, 0);

	g_hws[XR_PCLK_HSS2_SUB_SMMU_SCTRL_ABRG_SLV] = devm_xr_clk_hw_gt(dev,
					"pclk_h2_sub_smmu_sc_slv", "clk_hss2_sub_cfg", NULL, base,
					HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_HSS2_SUB_SMMU_SCTRL_ABRG_SLV_SHIFT, 0,
					0);

	g_hws[XR_PCLK_HSS2_SUB_SMMU_SCTRL_ABRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_h2_sub_smmu_sc_mst", "pclk_hss2_sub_smmu_sctrl", 1, 1);

	g_hws[XR_ACLK_ETH_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev, "aclk_eth_abrg_slv",
					"aclk_xgmac_axi", 1, 1);

	g_hws[XR_ACLK_ETH_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_eth_abrg_mst",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_ACLK_ETH_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_ACLK_PCIE4_AXI_ABRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"aclk_pcie4_axi_abrg_slv", "aclk_pcie4_axi_mst", 1, 1);

	g_hws[XR_ACLK_PCIE4_AXI_ABRG_MST] = devm_xr_clk_hw_gt(dev, "aclk_pcie4_axi_abrg_mst",
					"clk_hss2_sub_data", NULL, base, HSS2_SUB_CRG_CLKGT0_SET,
					HSS2_SUB_CRG_CLKGT0_SET_GT_ACLK_PCIE4_AXI_ABRG_MST_SHIFT, 0, 0);

	g_hws[XR_CLK_ETH_COMBOPHY_REF] = devm_xr_clk_hw_gt(dev, "clk_eth_combophy_ref",
					"clk_eth_pll", NULL, base, HSS2_SUB_CRG_CLKGT1_SET,
					HSS2_SUB_CRG_CLKGT1_SET_GT_CLK_ETH_COMBOPHY_REF_SHIFT, 0, 0);

	 /*****MEDIA1_CRG*****/
	base = get_xr_clk_base(XR_CLK_MEDIA1CRG);
	if (!base)
		goto media2_init;

	power_stat = get_media_power_status(XR_CLK_MEDIA1CRG);
	if ((power_stat != MEDIA_POWER_OFF) && (power_stat != MEDIA_POWER_ON)) {
		clkerr("get media1 power state failed!\n");
		goto media2_init;
	} else if (power_stat == MEDIA_POWER_OFF)  {
		ret = crg_vote_media_power(XR_CLK_MEDIA1CRG, CLK_VOTE_MEDIA_ON);
		if (ret) {
			clkerr("clk vote media1 subsys power on failed!\n");
			goto media2_init;
		}
	}

	g_hws[XR_CLK_DPU_VEU_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_dpu_veu_dw",
		0, &dpu_veu_fast_dfs);

	g_hws[XR_CLK_VDEC_CORE_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_vdec_core_dw",
		0, &vdec_core_fast_dfs);

	g_hws[XR_CLK_MEDIA1_NOC_DATA_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_media1_noc_data_dw",
		0, &media1_noc_data_fast_dfs);

	g_hws[XR_CLK_MEDIA1_NOC_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_media1_noc_data_ini",
		"clk_media1_noc_data_dw", 1, 1);

	g_hws[XR_PCLK_MEDIA1_SYS_CFG_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "pclk_media1_sys_cfg_dw",
		0, &media1_sys_cfg_fast_dfs);

	g_hws[XR_PCLK_MEDIA1_SYS_CFG_INI] = devm_xr_clk_hw_fixed_factor(dev, "pclk_media1_sys_cfg_ini",
		"pclk_media1_sys_cfg_dw", 1, 1);

	g_hws[XR_CLK_DPU_VEU] = devm_xr_clk_hw_dvfs(dev, "clk_dpu_veu", &g_hws[XR_CLK_DPU_VEU_DW],
		CLK_DPUVEU_VOTE_ID, MEDIA_DVFS_VOTE, &dpu_veu_dvfs_cfg);

	g_hws[XR_CLK_VDEC_CORE] = devm_xr_clk_hw_dvfs(dev, "clk_vdec_core",
		&g_hws[XR_CLK_VDEC_CORE_DW], CLK_VDEC_VOTE_ID, MEDIA_DVFS_VOTE,
		&vdec_dvfs_cfg);

	g_hws[XR_ACLK_VDEC_DATA] = devm_xr_clk_hw_gt(dev, "aclk_vdec_data",
					"clk_media1_noc_data_ini", NULL, base, MEDIA1_CRG_CLKGT2_SET,
					MEDIA1_CRG_CLKGT2_SET_GT_ACLK_VDEC_DATA_SHIFT, 0, 0);

	g_hws[XR_PCLK_VDEC_CFG] = devm_xr_clk_hw_gt(dev, "pclk_vdec_cfg",
					"pclk_media1_sys_cfg_ini", NULL, base, MEDIA1_CRG_CLKGT2_SET,
					MEDIA1_CRG_CLKGT2_SET_GT_PCLK_VDEC_CFG_SHIFT, 0, 0);

	g_hws[XR_CLK_M1CUB_DATA] = devm_xr_clk_hw_gt(dev, "clk_m1cub_data",
					"clk_m1cub_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_CLK_M1CUB_DATA_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA1_NOC_DATA] = devm_xr_clk_hw_gt(dev, "clk_media1_noc_data",
					"clk_media1_noc_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_CLK_MEDIA1_NOC_DATA_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_CLK_M1NUB_DATA] = devm_xr_clk_hw_fixed_factor(dev, "clk_m1nub_data",
					"clk_media1_noc_data", 1, 1);

	g_hws[XR_CLK_VEU_NOC_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_veu_noc_data_ini", "clk_media1_noc_data", 1, 1);

	g_hws[XR_CLK_MEDIA1_NOC_CFG] = devm_xr_clk_hw_fixed_factor(dev, "clk_media1_noc_cfg",
					"pclk_media1_sys_cfg", 1, 1);

	g_hws[XR_CLK_M1CUB_CFG] = devm_xr_clk_hw_fixed_factor(dev, "clk_m1cub_cfg",
					"pclk_media1_sys_cfg", 1, 1);

	g_hws[XR_ACLK_MEDIA1_TCU] = devm_xr_clk_hw_gt(dev, "aclk_media1_tcu",
					"clk_media1_noc_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_TCU_SHIFT, 0, 0);

	g_hws[XR_ACLK_TCU_TPC] = devm_xr_clk_hw_fixed_factor(dev, "aclk_tcu_tpc",
					"aclk_media1_tcu", 1, 1);

	g_hws[XR_PCLK_TCU_TPC] = devm_xr_clk_hw_fixed_factor(dev, "pclk_tcu_tpc",
					"pclk_media1_sys_cfg", 1, 1);

	g_hws[XR_PCLK_MEDIA1_TCU_BRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_media1_tcu_brg_mst", "aclk_media1_tcu", 1, 1);

	g_hws[XR_PCLK_MEDIA1_TCU_BRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_media1_tcu_brg_slv", "pclk_media1_sys_cfg", 1, 1);

	g_hws[XR_ACLK_MEDIA1_BIST_SW] = devm_xr_clk_hw_gt(dev, "aclk_media1_bist_sw",
					"clk_media1_noc_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_BIST_SW_SHIFT, 0, 0);

	g_hws[XR_PCLK_MEDIA1_BIST] = devm_xr_clk_hw_gt(dev, "pclk_media1_bist",
					"pclk_media1_sys_cfg_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_BIST_SHIFT, 0, 0);

	g_hws[XR_ACLK_MEDIA1_PERF] = devm_xr_clk_hw_gt(dev, "aclk_media1_perf",
					"clk_media1_noc_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_PERF_SHIFT, 0, 0);

	g_hws[XR_PCLK_MEDIA1_PERF_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_media1_perf_ini", "pclk_perfmon_peri", 1, 1);

	g_hws[XR_PCLK_MEDIA1_PERF] = devm_xr_clk_hw_gt(dev, "pclk_media1_perf",
					"pclk_media1_perf_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_PERF_SHIFT, 0, 0);

	g_hws[XR_ACLK_MEDIA1_CUB_PERF] = devm_xr_clk_hw_gt(dev, "aclk_media1_cub_perf",
					"clk_m1cub_data_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_CUB_PERF_SHIFT, 0, 0);

	g_hws[XR_PCLK_MEDIA1_CUB_PERF] = devm_xr_clk_hw_gt(dev, "pclk_media1_cub_perf",
					"pclk_media1_perf_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_CUB_PERF_SHIFT, 0, 0);

	g_hws[XR_CLK_SYS_MEDIA1] = devm_xr_clk_hw_fixed_factor(dev, "clk_sys_media1",
					"clk_sys_peri", 1, 1);

	g_hws[XR_CLK_MEDIA1_HPM_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_media1_hpm_sc_gt",
					"clk_sys_media1", base + MEDIA1_CRG_CLKDIV4,
					MEDIA1_CRG_CLKDIV4_SC_GT_CLK_MEDIA1_HPM_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_MEDIA1_HPM_DIV] = devm_xr_clk_hw_divider(dev, "clk_media1_hpm_div",
					"clk_media1_hpm_sc_gt", base + MEDIA1_CRG_CLKDIV4,
					MEDIA1_CRG_CLKDIV4_DIV_CLK_MEDIA1_HPM_SHIFT, 6, base + MEDIA1_CRG_CLKST1,
					MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_HPM_SHIFT,
					CLK_DIVIDER_HIWORD_MASK|CLK_DYNAMIC_POFF_AREA);

	g_hws[XR_CLK_MEDIA1_HPM_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_media1_hpm_ini",
					"clk_media1_hpm_div", 1, 1);

	g_hws[XR_CLK_MEDIA1_HPM] = devm_xr_clk_hw_gt(dev, "clk_media1_hpm",
					"clk_media1_hpm_ini", NULL, base, MEDIA1_CRG_CLKGT0_SET,
					MEDIA1_CRG_CLKGT0_SET_GT_CLK_MEDIA1_HPM_SHIFT, 0, 0);

	g_hws[XR_PCLK_CRG_MEDIA1_INI] = devm_xr_clk_hw_fixed_factor(dev, "pclk_crg_media1_ini",
						"pclk_crg_peri", 1, 1);

	g_hws[XR_CLK_DPU_DVFS] = devm_xr_clk_hw_gt(dev, "clk_dpu_dvfs", "pclk_crg_media1_ini",
					NULL, base, MEDIA1_CRG_CLKGT2_SET,
					MEDIA1_CRG_CLKGT2_SET_GT_CLK_DPU_DVFS_SHIFT, 0, 0);

	g_hws[XR_PCLK_DPU_DVFS_BRG_SLV] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_dpu_dvfs_brg_slv", "pclk_media1_sys_cfg", 1, 1);

	g_hws[XR_PCLK_DPU_DVFS_BRG_MST] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_dpu_dvfs_brg_mst", "clk_dpu_dvfs", 1, 1);

	g_hws[XR_CLK_PCLK_VDEC_PERF] = devm_xr_clk_hw_gt(dev, "pclk_vdec_perf",
					"pclk_media1_perf_ini", NULL, base, MEDIA1_CRG_CLKGT2_SET,
					MEDIA1_CRG_CLKGT2_SET_GT_PCLK_VDEC_PERF_SHIFT, 0, 0);

	g_hws[XR_PCLK_VDEC_RS_PERF] = devm_xr_clk_hw_fixed_factor(dev, "pclk_vdec_rs_perf",
					"pclk_media1_perf_ini", 1, 1);

	 /*****M1CTRL_CRG*****/
	base = get_xr_clk_base(XR_CLK_MEDIA1_CTRL);
	if (!base)
		goto init_out;

	g_hws[XR_PCLK_PMEDIA1_PERF_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"pclk_pmedia1_perf_ini", "pclk_perfmon_peri", 1, 1);

	g_hws[XR_CLK_M1CUB_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_m1cub_data_ini",
					"clk_mainbus_data", 1, 1);

	g_hws[XR_CLK_MEDIA1_GPC_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_media1_gpc_sc_gt",
					"clk_sys_media1", base + MEDIA1_CTRL_GPC_CLK_GATE1,
					MEDIA1_CTRL_GPC_CLK_GATE1_SC_GT_CLK_MEDIA1_GPC_SHIFT,
					CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_MEDIA1_GPC_DIV] = devm_xr_clk_hw_divider(dev, "clk_media1_gpc_div",
					"clk_media1_gpc_sc_gt", base + MEDIA1_CTRL_GPC_CLK_DIV_GROUP,
					MEDIA1_CTRL_GPC_CLK_DIV_GROUP_DIV_CLK_MEDIA1_GPC_SHIFT, 6,
					base + MEDIA1_CTRL_GPC_CLK_DIV_DONE,
					MEDIA1_CTRL_GPC_CLK_DIV_DONE_DIV_DONE_CLK_MEDIA1_GPC_SHIFT,
					CLK_DIVIDER_HIWORD_MASK|CLK_DYNAMIC_POFF_AREA);

	g_hws[XR_CLK_MEDIA1_GPC_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_media1_gpc_ini",
					"clk_media1_gpc_div", 1, 1);

	g_hws[XR_CLK_DPU_PART1_GPC] = devm_xr_clk_hw_gt(dev, "clk_dpu_part1_gpc",
					"clk_media1_gpc_ini", NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART1_GPC_SHIFT, 0, 0);

	g_hws[XR_CLK_DPU_PART2_GPC] = devm_xr_clk_hw_gt(dev, "clk_dpu_part2_gpc",
					"clk_media1_gpc_ini", NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART2_GPC_SHIFT, 0, 0);

	g_hws[XR_CLK_DPU_PART3_GPC] = devm_xr_clk_hw_gt(dev, "clk_dpu_part3_gpc",
					"clk_media1_gpc_ini", NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART3_GPC_SHIFT, 0, 0);

	g_hws[XR_CLK_DISP_SUBSYS_GPC] = devm_xr_clk_hw_gt(dev, "clk_disp_subsys_gpc",
					"clk_media1_gpc_ini", NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DISP_SUBSYS_GPC_SHIFT, 0, 0);

	g_hws[XR_CLK_VDEC_GPC] = devm_xr_clk_hw_gt(dev, "clk_vdec_gpc", "clk_media1_gpc_ini",
					NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_VDEC_GPC_SHIFT, 0, 0);

	g_hws[XR_CLK_VEU_GPC] = devm_xr_clk_hw_gt(dev, "clk_veu_gpc", "clk_media1_gpc_ini",
					NULL, base, MEDIA1_CTRL_GPC_CLK_GATE0_SET,
					MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_VEU_GPC_SHIFT, 0, 0);

	if (power_stat == MEDIA_POWER_OFF) {
		ret = crg_vote_media_power(XR_CLK_MEDIA1CRG, CLK_VOTE_MEDIA_OFF);
		if (ret)
			clkerr("clk vote media1 subsys power off failed!\n");
	}

media2_init:
	 /*****MEDIA2SUBCHIP_CRG*****/
	base = get_xr_clk_base(XR_CLK_MEDIA2_SUBCHIP_CRG);
	if (!base)
		goto init_out;

	power_stat = get_media_power_status(XR_CLK_MEDIA2CRG);
	if ((power_stat != MEDIA_POWER_OFF) && (power_stat != MEDIA_POWER_ON)) {
		clkerr("clk get media2 subsys power state failed!\n");
		goto init_out;
	} else if (power_stat == MEDIA_POWER_OFF)  {
		ret = crg_vote_media_power(XR_CLK_MEDIA2CRG, CLK_VOTE_MEDIA_ON);
		if (ret) {
			clkerr("clk vote media2 subsys power on failed!\n");
			goto init_out;
		}
	}

	g_hws[XR_CLK_CFGBUS_SUBCHIP2SYS] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_cfgbus_subchip2sys", "clk_cfgbus", 1, 1);

	g_hws[XR_PCLK_CFGBUS_MEDIA2_CRG] = devm_xr_clk_hw_gt(dev,
					"pclk_cfgbus_media2_crg", "clk_cfgbus_subchip2sys", NULL, base,
					M2SC_CLKGT0_SET, M2SC_CLKGT0_SET_GT_PCLK_CFGBUS_MEDIA2_CRG_SHIFT, 0, 0);

	g_hws[XR_PCLK_CRG_MEDIA2] = devm_xr_clk_hw_gt(dev, "pclk_crg_media2",
					"pclk_crg_media2_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_PCLK_CRG_MEDIA2_SHIFT, 0, 0);

	g_hws[XR_CLK_MAINBUS_SUBCHIP2SYS_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_mainbus_subchip2sys_ini", "clk_mainbus_data", 1, 1);

	g_hws[XR_CLK_SYS_MEDIA2] = devm_xr_clk_hw_fixed_factor(dev, "clk_sys_media2",
					"clkin_sys", 1, 1);

	g_hws[XR_CLK_MEDIA2_GPC_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_media2_gpc_sc_gt",
					"clk_sys_media2", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_MEDIA2_GPC_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_MEDIA2_GPC0_DIV] = devm_xr_clk_hw_divider(dev, "clk_media2_gpc0_div",
					"clk_media2_gpc_sc_gt", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_DIV_CLK_MEDIA2_GPC_SHIFT, 6, base + M2SC_CLKST1,
					M2SC_CLKST1_DIV_DONE_CLK_MEDIA2_GPC_SHIFT,
					CLK_DIVIDER_HIWORD_MASK|CLK_DYNAMIC_POFF_AREA);

	g_hws[XR_CLK_MEDIA2_GPC0_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_media2_gpc0_ini",
					"clk_media2_gpc0_div", 1, 1);

	g_hws[XR_CLK_MEDIA2_GPC0] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc0",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC0_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_GPC1] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc1",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC1_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_GPC2] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc2",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC2_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_GPC3] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc3",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC3_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_GPC4] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc4",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC4_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_GPC5] = devm_xr_clk_hw_gt(dev, "clk_media2_gpc5",
					"clk_media2_gpc0_ini", NULL, base, M2SC_CLKGT0_SET,
					M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC5_SHIFT, 0, 0);

	g_hws[XR_CLK_GPLL_MEDIA2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_gpll_media2_sc_gt", "clk_gpll", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_GPLL_MEDIA2_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_CLK_PPLL0_MEDIA2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_ppll0_media2_sc_gt", "clk_ppll0_peri_vote1", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_PLL0_MEDIA2_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_CLK_PPLL1_MEDIA2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_ppll1_media2_sc_gt", "clk_ppll1_peri_vote1", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_PLL1_MEDIA2_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_CLK_PPLL2_MEDIA2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_ppll2_media2_sc_gt", "clk_ppll2_peri_vote1", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_PLL2_MEDIA2_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	g_hws[XR_CLK_PPLL3_MEDIA2_SC_GT] = devm_xr_clk_hw_scgt(dev,
					"clk_ppll3_media2_sc_gt", "clk_ppll3_peri_vote1", base + M2SC_CLKDIV0,
					M2SC_CLKDIV0_SC_GT_CLK_PLL3_MEDIA2_SHIFT,
					CLK_GATE_HIWORD_MASK | CLK_SCGATE_ALWAYS_ON_MASK);

	 /*****MEDIA2_CRG*****/
	base = get_xr_clk_base(XR_CLK_MEDIA2CRG);

	g_hws[XR_CLK_ISP_FUNC1_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_isp_func1_dw",
		0, &ispfunc1_fast_dfs);

	g_hws[XR_CLK_ISP_FUNC2_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_isp_func2_dw",
		0, &ispfunc2_fast_dfs);

	g_hws[XR_CLK_ISP_FUNC3_DW] = devm_xr_clk_hw_fast_dfs(dev, base, "clk_isp_func3_dw",
		0, &ispfunc3_fast_dfs);

	g_hws[XR_CLK_ISP_MCU_FUNC_DW] = devm_xr_clk_hw_fast_dfs(dev, base,
		"clk_isp_mcu_func_dw", 0, &isp_mcu_func_fast_dfs);

	g_hws[XR_CLK_ISP_MCU_FUNC_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_isp_mcu_func_ini",
					"clk_isp_mcu_func_dw", 1, 1);

	g_hws[XR_CLK_MEDIA2_NOC_DATA_DW] = devm_xr_clk_hw_fast_dfs(dev, base,
		"clk_media2_noc_data_dw", 0, &media2_noc_data_fast_dfs);

	g_hws[XR_CLK_MEDIA2_NOC_DATA_INI] = devm_xr_clk_hw_fixed_factor(dev,
		"clk_media2_noc_data_ini", "clk_media2_noc_data_dw", 1, 1);

	g_hws[XR_CLK_VENC_CORE_DW] = devm_xr_clk_hw_fast_dfs(dev, base,
		"clk_venc_core_dw", 0, &venc_core_fast_dfs);

	g_hws[XR_CLK_MEDIA2_NOC_CFG_DW] = devm_xr_clk_hw_fast_dfs(dev, base,
		"clk_media2_noc_cfg_dw", 0, &media2_noc_cfg_fast_dfs);

	g_hws[XR_CLK_MEDIA2_NOC_CFG_INI] = devm_xr_clk_hw_fixed_factor(dev,
					"clk_media2_noc_cfg_ini", "clk_media2_noc_cfg_dw", 1, 1);

	g_hws[XR_CLK_ISP_FUNC1_INI] = devm_xr_clk_hw_dvfs(dev, "clk_isp_func1_ini",
		&g_hws[XR_CLK_ISP_FUNC1_DW], CLK_ISPFUNC1_VOTE_ID, MEDIA_DVFS_VOTE,
		&ispfunc1_dvfs_cfg);

	g_hws[XR_CLK_ISP_FUNC2_INI] = devm_xr_clk_hw_dvfs(dev, "clk_isp_func2_ini",
		&g_hws[XR_CLK_ISP_FUNC2_DW], CLK_ISPFUNC2_VOTE_ID, MEDIA_DVFS_VOTE,
		&ispfunc2_dvfs_cfg);

	g_hws[XR_CLK_ISP_FUNC3_INI] = devm_xr_clk_hw_dvfs(dev, "clk_isp_func3_ini",
		&g_hws[XR_CLK_ISP_FUNC3_DW], CLK_ISPFUNC3_VOTE_ID, MEDIA_DVFS_VOTE,
		&ispfunc3_dvfs_cfg);

	g_hws[XR_CLK_ISP_MCU_FUNC] = devm_xr_clk_hw_fixed_factor(dev, "clk_isp_mcu_func",
					"clk_isp_mcu_func_ini", 1, 1);

	g_hws[XR_CLK_VENC_CORE] = devm_xr_clk_hw_dvfs(dev, "clk_venc_core",
		&g_hws[XR_CLK_VENC_CORE_DW], CLK_VENC_VOTE_ID, MEDIA_DVFS_VOTE,
		&venc_dvfs_cfg);

	g_hws[XR_CLK_M2NUB_DATA] = devm_xr_clk_hw_gt(dev, "clk_m2nub_data",
					"clk_media2_noc_data_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_M2NUB_DATA_SHIFT, 0, 0);

	g_hws[XR_ACLK_MEDIA2_BIST] = devm_xr_clk_hw_gt(dev, "aclk_media2_bist",
					"clk_media2_noc_data_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_ACLK_MEDIA2_BIST_SHIFT, 0, 0);

	g_hws[XR_ACLK_MEDIA2_SMMU] = devm_xr_clk_hw_gt(dev, "aclk_media2_smmu",
					"clk_media2_noc_data_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_ACLK_MEDIA2_SMMU_SHIFT, 0, 0);

	g_hws[XR_ACLK_MEDIA2_TBU] = devm_xr_clk_hw_gt(dev, "aclk_media2_tbu",
					"clk_media2_noc_data_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_ACLK_MEDIA2_TBU_SHIFT, 0, 0);

	g_hws[XR_ACLK_VENC_DATA] = devm_xr_clk_hw_gt(dev, "aclk_venc_data",
					"clk_media2_noc_data_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_ACLK_VENC_DATA_SHIFT, 0, 0);

	g_hws[XR_ACLK_ISP_SUB] = devm_xr_clk_hw_fixed_factor(dev, "aclk_isp_sub",
					"clk_media2_noc_data_ini", 1, 1);

	g_hws[XR_CLK_MEDIA2_NOC_CFG] = devm_xr_clk_hw_gt(dev, "clk_media2_noc_cfg",
					"clk_media2_noc_cfg_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_MEDIA2_NOC_CFG_SHIFT, ALWAYS_ON, 0);

	g_hws[XR_PCLK_MEDIA2_CFG] = devm_xr_clk_hw_gt(dev, "pclk_media2_cfg",
					"clk_media2_noc_cfg_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_MEDIA2_CFG_SHIFT, 0, 0);

	g_hws[XR_CLK_M2CUB_CFG] = devm_xr_clk_hw_fixed_factor(dev, "clk_m2cub_cfg",
					"pclk_media2_cfg", 1, 1);

	g_hws[XR_PCLK_VENC_CFG] = devm_xr_clk_hw_gt(dev, "pclk_venc_cfg",
					"clk_media2_noc_cfg_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_VENC_CFG_SHIFT, 0, 0);

	g_hws[XR_PCLK_ISP_SUB] = devm_xr_clk_hw_fixed_factor(dev, "pclk_isp_sub",
					"clk_media2_noc_cfg_ini", 1, 1);

	g_hws[XR_CLK_CFGBUS_MEDIA2_SUBSYS] = devm_xr_clk_hw_gt(dev, "clk_cfgbus_media2_subsys",
					"clk_cfgbus_subchip2sys", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_CFGBUS_MEDIA2_SUBSYS_SHIFT, 0, 0);

	g_hws[XR_PCLK_CFGBUS_MEDIA2_BIST] = devm_xr_clk_hw_gt(dev, "pclk_cfgbus_media2_bist",
					"clk_cfgbus_subchip2sys", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_CFGBUS_MEDIA2_BIST_SHIFT, 0, 0);

	g_hws[XR_PCLK_CFGBUS_MEDIA2_SMMU] = devm_xr_clk_hw_gt(dev, "pclk_cfgbus_media2_smmu",
					"clk_cfgbus_subchip2sys", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_CFGBUS_MEDIA2_SMMU_SHIFT, 0, 0);

	g_hws[XR_PCLK_CRG_MEDIA2_INI] = devm_xr_clk_hw_fixed_factor(dev, "pclk_crg_media2_ini",
					"pclk_crg_peri", 1, 1);

	g_hws[XR_CLK_M2CUB_DATA] = devm_xr_clk_hw_gt(dev, "clk_m2cub_data",
					"clk_mainbus_subchip2sys_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_M2CUB_DATA_SHIFT, 0, 0);

	g_hws[XR_PCLK_MEDIA2_PERF] = devm_xr_clk_hw_gt(dev, "pclk_media2_perf",
					"pclk_perfmon_peri", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_MEDIA2_PERF_SHIFT, 0, 0);

	g_hws[XR_PCLK_VENC_PERF] = devm_xr_clk_hw_gt(dev, "pclk_venc_perf",
					"pclk_perfmon_peri", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_PCLK_VENC_PERF_SHIFT, 0, 0);

	g_hws[XR_PCLK_PERF_SYS2ISP] = devm_xr_clk_hw_fixed_factor(dev, "pclk_perf_sys2isp",
					"pclk_perfmon_peri", 1, 1);

	g_hws[XR_CLK_MEDIA2_HPM_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_media2_hpm_sc_gt",
					"clk_sys_media2", base + M2C_CLKDIV3,
					M2C_CLKDIV3_SC_GT_CLK_MEDIA2_HPM_SHIFT, CLK_GATE_HIWORD_MASK);

	g_hws[XR_CLK_MEDIA2_HPM_DIV] = devm_xr_clk_hw_divider(dev, "clk_media2_hpm_div",
					"clk_media2_hpm_sc_gt", base + M2C_CLKDIV3,
					M2C_CLKDIV3_DIV_CLK_MEDIA2_HPM_SHIFT, 6, base + M2C_CLKST2,
					M2C_CLKST2_DIV_DONE_CLK_MEDIA2_HPM_SHIFT,
					CLK_DIVIDER_HIWORD_MASK|CLK_DYNAMIC_POFF_AREA);

	g_hws[XR_CLK_MEDIA2_HPM_INI] = devm_xr_clk_hw_fixed_factor(dev, "clk_media2_hpm_ini",
					"clk_media2_hpm_div", 1, 1);

	g_hws[XR_CLK_MEDIA2_HPM] = devm_xr_clk_hw_gt(dev, "clk_media2_hpm",
					"clk_media2_hpm_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_MEDIA2_HPM_SHIFT, 0, 0);

	g_hws[XR_CLK_MEDIA2_PROCM] = devm_xr_clk_hw_gt(dev, "clk_media2_procm",
					"clk_media2_hpm_ini", NULL, base, M2C_CLKGT0_SET,
					M2C_CLKGT0_SET_GT_CLK_MEDIA2_PROCM_SHIFT, 0, 0);

	if (power_stat == MEDIA_POWER_OFF) {
		ret = crg_vote_media_power(XR_CLK_MEDIA2CRG, CLK_VOTE_MEDIA_OFF);
		if (ret)
			clkerr("clk vote media2 subsys power off failed!\n");
	}

init_out:
	g_hws[XR_CLK_32K_O2] = devm_xr_clk_hw_pmu(dev, "clk_32k_o2", "clkin_ref",
		SYS_CRG_CRG_CONFIG3_2, SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO2_EN_SHIFT, 0);
	g_hws[XR_CLK_32K_O3] = devm_xr_clk_hw_pmu(dev, "clk_32k_o3", "clkin_ref",
		SYS_CRG_CRG_CONFIG3_2, SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO3_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O2] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o2", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF2_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O3] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o3", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF3_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O4] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o4", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF4_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O5] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o5", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF5_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O6] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o6", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF6_EN_SHIFT, 0);
	g_hws[XR_CLK_38M4_O7] = devm_xr_clk_hw_pmu(dev, "clk_38m4_o7", "clkin_sys",
		PMIC_CTRL_PCTRL_CONFIG1, PMIC_CTRL_PCTRL_CONFIG1_SW_CLK_BUF7_EN_SHIFT, 0);

	/* LPIS_CRG */
	base = get_xr_clk_base(XR_CLK_LPISCRG);
	g_hws[XR_CLK_SYS_LPIS] = devm_xr_clk_hw_fixed_factor(dev, "clk_sys_lpis", "clkin_sys",
		1, 1);
	g_hws[XR_CLK_CLK_OUT0_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_clk_out0_sc_gt",
		"clk_sys_lpis", base + LPIS_CRG_CLKDIV1,
		LPIS_CRG_CLKDIV1_SC_GT_CLK_OUT_DIV_SHIFT, CLK_GATE_HIWORD_MASK);
	g_hws[XR_CLK_CLK_OUT0] = devm_xr_clk_hw_gt(dev, "clk_clk_out0",
		"clk_clk_out0_sc_gt", NULL, base, LPIS_CRG_CLKGT0_SET,
		LPIS_CRG_CLKGT0_SET_GT_CLK_OUT0_SHIFT, 0, 0);

	g_hws[XR_PCLK_LPIS_BUS] = devm_xr_clk_hw_fixed_factor(dev, "pclk_lpis_bus", "clk_gpll",
		1, 20);
	g_hws[XR_PCLK_I2C28] = devm_xr_clk_hw_gt(dev, "pclk_i2c28",
		"pclk_lpis_bus", NULL, base, LPIS_CRG_CLKGT1_SET,
		LPIS_CRG_CLKGT1_SET_GT_PCLK_I2C28_VOTE_SHIFT, 0, 0);
	g_hws[XR_PCLK_I2C29] = devm_xr_clk_hw_gt(dev, "pclk_i2c29",
		"pclk_lpis_bus", NULL, base, LPIS_CRG_CLKGT1_SET,
		LPIS_CRG_CLKGT1_SET_GT_PCLK_I2C29_VOTE_SHIFT, 0, 0);

	g_hws[XR_CLK_LPIS_IP_SW] = devm_xr_clk_hw_fixed_factor(dev, "clk_lpis_ip_sw", "clk_lppll",
		1, 5);
	g_hws[XR_CLK_I2C_VOTE_SC_GT] = devm_xr_clk_hw_scgt(dev, "clk_i2c_vote_sc_gt",
					"clk_lpis_ip_sw", base + LPIS_CRG_CLKDIV3,
					LPIS_CRG_CLKDIV3_SC_GT_CLK_I2C_VOTE_SHIFT, CLK_GATE_HIWORD_MASK);
	g_hws[XR_CLK_I2C28] = devm_xr_clk_hw_gt(dev, "clk_i2c28",
		"clk_i2c_vote_sc_gt", NULL, base, LPIS_CRG_CLKGT1_SET,
		LPIS_CRG_CLKGT1_SET_GT_CLK_I2C28_VOTE_SHIFT, 0, 0);
	g_hws[XR_CLK_I2C29] = devm_xr_clk_hw_gt(dev, "clk_i2c29",
		"clk_i2c_vote_sc_gt", NULL, base, LPIS_CRG_CLKGT1_SET,
		LPIS_CRG_CLKGT1_SET_GT_CLK_I2C29_VOTE_SHIFT, 0, 0);

	g_hws[XR_CLK_UART12_GT] = devm_xr_clk_hw_fixed_factor(dev, "clk_uart12_gt", "clk_lppll",
		1, 10);
	g_hws[XR_CLK_UART12] = devm_xr_clk_hw_gt(dev, "clk_uart12",
		"clk_uart12_gt", NULL, base, LPIS_CRG_CLKGT0_SET,
		LPIS_CRG_CLKGT0_SET_GT_CLK_UART12_SHIFT, 0, 0);

/* ======== Generated Register Code End,Do not modify by hand! ======== */

	ret = xr_debug_clk_register(dev, g_hws, XR_CLK_END);
	if (ret < 0) {
		clkerr("failed to register clks for Debug, %d!\n", ret);
		goto unregister_provider;
	}

	register_syscore_ops(&o3_clk_syscore_ops);
	register_s2idle_ops(&clk_s2idle_ops);
	clkinfo("end o3 clock probe!\n");
	return 0;

unregister_provider:
	of_clk_del_provider(np);
	xr_unregister_hw_clocks(g_hws, XR_CLK_END);
	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int xring_o3_clocks_remove(struct platform_device *pdev)
#else
static void xring_o3_clocks_remove(struct platform_device *pdev)
#endif
{
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	xr_debug_clk_unregister();
	of_clk_del_provider(np);
	xr_unregister_hw_clocks(g_hws, XR_CLK_END);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static const struct of_device_id xring_o3_clk_of_match[] = {
	{ .compatible = "xring,xr-o3-ccm" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, xring_o3_clk_of_match);

static struct platform_driver xring_o3_clk_driver = {
	.probe = xring_o3_clocks_probe,
	.remove = xring_o3_clocks_remove,
	.driver = {
		.name = "xr-o3-ccm",
		/*
		 * Disable bind attributes: clocks are not removed and
		 * reloading the driver will crash or break devices.
		 */
		.suppress_bind_attrs = true,
		.of_match_table = of_match_ptr(xring_o3_clk_of_match),
	},
};

int xring_clocks_init(void)
{
	int ret;

	ret = platform_driver_register(&xring_o3_clk_driver);
	if (ret) {
		pr_err("xring o3 clocks register failed: %d\n", ret);
		return ret;
	}
	return 0;
}
EXPORT_SYMBOL_GPL(xring_clocks_init);

int xring_clocks_exit(void)
{
	platform_driver_unregister(&xring_o3_clk_driver);
	return 0;
}
EXPORT_SYMBOL_GPL(xring_clocks_exit);
