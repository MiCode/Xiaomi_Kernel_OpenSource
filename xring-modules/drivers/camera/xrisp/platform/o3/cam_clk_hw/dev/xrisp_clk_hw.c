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
#include <linux/version.h>
#include <linux/regulator/consumer.h>
#include <linux/of_address.h>
#include <linux/slab.h>
#include <linux/syscore_ops.h>
#include <linux/types.h>
#include "dt-bindings/xring/xrisp/xr-o3-isp-clk.h"
#include "dt-bindings/xring/platform-specific/media2_crg.h"
#include "dt-bindings/xring/platform-specific/isp_crg.h"
#include "dt-bindings/xring/platform-specific/mcu_crg.h"
#include "dt-bindings/xring/xr-clk-provider.h"
#include "xrisp_clk.h"
#include "debug/xrisp_clk_debug.h"

static struct clk_hw **g_hws;

static int xrisp_f3_clocks_probe(struct platform_device *pdev)
{
	struct clk_hw_onecell_data **clk_hw_data = xrisp_clk_hw_data_get();
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	void __iomem *isp_base, *mcu_base, *m2_base;
	struct regulator *rg_isp = NULL;
	struct regulator *rg_mcu = NULL;
	int ret;

	xrisp_clkinfo("start xrisp f3 clock probe!\n");

	isp_base = get_xrisp_clk_base(XRISP_CLK_ISPCRG);
	if (!isp_base) {
		xrisp_clkerr("get isp crg base failed!\n");
		return -ENODEV;
	}

	mcu_base = get_xrisp_clk_base(XRISP_CLK_ISPMCU);
	if (!mcu_base) {
		xrisp_clkerr("get isp mcu base failed!\n");
		return -ENODEV;
	}

	m2_base = get_xrisp_clk_base(XRISP_CLK_MEDIA2CRG);
	if (!m2_base) {
		xrisp_clkerr("get media2 crg base failed!\n");
		return -ENODEV;
	}

	*clk_hw_data = devm_kzalloc(dev, struct_size(*clk_hw_data, hws, XRISP_CLK_END), GFP_KERNEL);
	if (WARN_ON(!(*clk_hw_data)))
		return -ENOMEM;

	ret = of_clk_add_hw_provider(np, of_clk_hw_onecell_get, *clk_hw_data);
	if (ret < 0) {
		xrisp_clkerr("failed to register clks for xrisp, %d!\n", ret);
		return ret;
	}

	rg_isp = devm_regulator_get(dev, "ispclk");
	if (!rg_isp) {
		xrisp_clkerr("isp crg clock register failed cause regualtor fail get!\n");
		goto del_provider;
	}

	ret = regulator_enable(rg_isp);
	if (ret) {
		xrisp_clkerr("regualtor enable isp_subsys failed!\n");
		goto del_provider;
	}

	rg_mcu = devm_regulator_get(dev, "mcuclk");
	if (!rg_mcu) {
		xrisp_clkerr("isp mcu clock register failed cause regualtor fail get!\n");
		goto poweroff_isp_crg;
	}

	ret = regulator_enable(rg_mcu);
	if (ret) {
		xrisp_clkerr("regualtor enable isp_mcu failed!\n");
		goto poweroff_isp_crg;
	}

	(*clk_hw_data)->num = XRISP_CLK_END;
	g_hws = (*clk_hw_data)->hws;

	g_hws[XRISP_CLK_ISP2CSI_FE] = devm_xrisp_clk_hw_gt(dev, "clk_isp2csi_fe",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP2CSI_FE_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_TOP] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_top",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_TOP_HDR] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_top_hdr",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HDR_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_TOP_HRES0] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_top_hres0",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HRES0_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_TOP_HRES1] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_top_hres1",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HRES1_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_HDR] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_hdr",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HDR_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_HRES0] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_hres0",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HRES0_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_HRES1] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_hres1",
			"clk_isp_func1_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HRES1_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_BE] = devm_xrisp_clk_hw_gt(dev, "clk_isp_be",
			"clk_isp_func2_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_BE_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_PE] = devm_xrisp_clk_hw_gt(dev, "clk_isp_pe",
			"clk_isp_func2_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_PE_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_CVE_LA] = devm_xrisp_clk_hw_gt(dev, "clk_isp_cve_la",
			"clk_isp_func3_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CVE_LA_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_CVE_GA] = devm_xrisp_clk_hw_gt(dev, "clk_isp_cve_ga",
			"clk_isp_func3_ini", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CVE_GA_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_FE_TOP] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_fe_top",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_TOP_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_FE_HDR] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_fe_top_hdr",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HDR_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_FE_HRES0] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_fe_top_hres0",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HRES0_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_FE_HRES1] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_fe_top_hres1",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HRES1_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_NOC_DATA] = devm_xrisp_clk_hw_gt(dev, "clk_isp_noc_data",
			"aclk_isp_sub", NULL, m2_base, M2C_CLKGT0_SET,
			M2C_CLKGT0_SET_GT_CLK_ISP_NOC_DATA_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_AXIROUTER_CFG] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_axirouter_cfg",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_AXIROUTER_CFG_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_TOP_DJTAG] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_top_djtag",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_ACLK_ISP_TOP_DJTAG_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_BE] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_be",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_BE_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_PE] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_pe",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_PE_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_CVE_GA] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_cve_ga",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_CVE_GA_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_CVE_LA] = devm_xrisp_clk_hw_gt(dev, "aclk_isp_cve_la",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_CVE_LA_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_GPDMA] = devm_xrisp_clk_hw_gt(dev, "clk_isp_gpdma",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_GPDMA_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_CMDDMA] = devm_xrisp_clk_hw_gt(dev, "clk_isp_cmddma",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CMDDMA_SHIFT, 0);
	g_hws[XRISP_ACLK_ISP_MCU2ISP] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu2isp",
			"aclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_ACLK_ISP_MCU2ISP_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_NOC_CFG] = devm_xrisp_clk_hw_gt(dev, "clk_isp_noc_cfg",
			"pclk_isp_sub", NULL, m2_base, M2C_CLKGT0_SET,
			M2C_CLKGT0_SET_GT_CLK_ISP_NOC_CFG_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_NOC_CFG] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_noc_cfg",
			"pclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_CFG_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP2CSI_CFG] = devm_xrisp_clk_hw_gt(dev, "pclk_isp2csi_cfg",
			"pclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_PCLK_ISP2CSI_CFG_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_GPDMA] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_gpdma",
			"pclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_GPDMA_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_TPC] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_tpc",
			"pclk_isp_sub", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_TPC_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_TOP_DJTAG] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_top_djtag",
			"pclk_isp_sub", NULL, m2_base, M2C_CLKGT0_SET,
			M2C_CLKGT0_SET_GT_PCLK_ISP_TOP_DJTAG_SHIFT, 0);
	g_hws[XRISP_CLK_DEBUG_APB_SUBCHIP2ISP] = devm_xrisp_clk_hw_fixed(dev, "clk_debug_apb_subchip2isp",
			104448000);
	g_hws[XRISP_PCLK_ISP_MCU_DJTAG] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_djtag",
			"clk_debug_apb_subchip2isp", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_PCLK_ISP_MCU_DJTAG_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_DJTAG] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_djtag",
			"clk_debug_apb_subchip2isp", NULL, m2_base, M2C_CLKGT0_SET,
			M2C_CLKGT0_SET_GT_PCLK_ISP_DJTAG_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_PERF] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_perf",
			"pclk_perfmon_peri", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_PERF_SHIFT, 0);
	g_hws[XRISP_CLK_SYS_ISP] = devm_xrisp_clk_hw_gt(dev, "clk_sys_isp",
			"clk_sys_media2", NULL, isp_base, ISP_CRG_CLKDIV0,
			ISP_CRG_CLKDIV0_SC_GT_CLK_SYS_ISP_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_FE_PWR_CTRL] = devm_xrisp_clk_hw_gt(dev, "clk_isp_fe_pwr_ctrl",
			"clk_sys_media2", NULL, isp_base, ISP_CRG_CLKGT0_SET,
			ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_PWR_CTRL_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_32K] = devm_xrisp_clk_hw_gt(dev, "clk_isp_32k",
			"clkin_ref", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_CLK_ISP_32K_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_NOC_CORE] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_noc_core",
			"clk_isp_mcu_func_ini", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_CORE_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_NOC_UB_DIV] = devm_xrisp_clk_hw_divider(dev, "clk_isp_mcu_noc_ub_div",
			"clk_isp_mcu_func_ini", mcu_base + MCU_CRG_CLKDIV0,
			MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_NOC_UB_SHIFT,
			__builtin_popcount(MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_NOC_UB_MASK),
			mcu_base + MCU_CRG_PERISTAT0,
			MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_NOC_UB_SHIFT, CLK_DIVIDER_HIWORD_MASK | CLK_DYNAMIC_POFF_AREA);
	g_hws[XRISP_CLK_ISP_MCU_NOC_UB] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_noc_ub",
			"clk_isp_mcu_noc_ub_div", NULL, isp_base, ISP_CRG_CLKGT1_SET,
			ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_UB_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_MCU_WDT] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_wdt",
			"pclk_isp_sub", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_WDT_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_MCU_TIMER] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_timer",
			"pclk_isp_sub", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_TIMER_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_MCU_CPU] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_cpu",
			"pclk_isp_sub", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_CPU_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_DAP_PCMP] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_dap_pcmp",
			"pclk_perfmon_peri", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_DAP_PCMP_SHIFT, 0);
	g_hws[XRISP_CLK_DBG_PERI_INIT_ATB] = devm_xrisp_clk_hw_fixed(dev, "clk_dbg_peri_init_atb",
			104448000);
	g_hws[XRISP_CLK_ISP_MCU_ATB_MST] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_atb_mst",
			"clk_dbg_peri_init_atb", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_ATB_MST_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_TIMER0_DIV] = devm_xrisp_clk_hw_divider(dev, "clk_isp_mcu_timer0_div",
			"clk_sys_isp", mcu_base + MCU_CRG_CLKDIV0,
			MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_TIMER0_SHIFT,
			__builtin_popcount(MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_TIMER0_MASK),
			mcu_base + MCU_CRG_PERISTAT0,
			MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_TIMER0_SHIFT, CLK_DIVIDER_HIWORD_MASK | CLK_DYNAMIC_POFF_AREA);
	g_hws[XRISP_CLK_ISP_MCU_TIMER0] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_timer0",
			"clk_isp_mcu_timer0_div", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER0_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_TIMER1] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_timer1",
			"clk_sys_isp", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER1_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_TIMER2] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_timer2",
			"clk_sys_isp", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER2_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_TIMER3] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_timer3",
			"clk_sys_isp", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER3_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_MCU_UART] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_uart",
			"pclk_isp_sub", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_UART_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_WDT] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_wdt",
			"clkin_ref", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_WDT_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_CPU] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_cpu",
			"clk_isp_mcu_func_ini", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_CPU_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_INTC_DIV] = devm_xrisp_clk_hw_divider(dev, "clk_isp_mcu_intc_div",
			"clk_isp_mcu_func_ini", mcu_base + MCU_CRG_CLKDIV0,
			MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_INTC_SHIFT,
			__builtin_popcount(MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_INTC_MASK),
			NULL, 0, CLK_DIVIDER_HIWORD_MASK | CLK_DYNAMIC_POFF_AREA);
	g_hws[XRISP_CLK_ISP_MCU_INTC] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_intc",
			"clk_isp_mcu_intc_div", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_INTC_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_CPU_PERIPH] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_cpu_periph",
			"clk_isp_mcu_noc_ub_div", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_CPU_PERIPH_SHIFT, 0);
	g_hws[XRISP_PCLK_ISP_MCU_DAP_MST_DIV] = devm_xrisp_clk_hw_divider(dev, "pclk_isp_mcu_dap_mst_div",
			"clk_isp_mcu_func_ini", mcu_base + MCU_CRG_CLKDIV1,
			MCU_CRG_CLKDIV1_DIV_PCLK_ISP_MCU_DAP_MST_SHIFT,
			__builtin_popcount(MCU_CRG_CLKDIV1_DIV_PCLK_ISP_MCU_DAP_MST_MASK),
			mcu_base + MCU_CRG_PERISTAT0,
			MCU_CRG_PERISTAT0_DIV_DONE_PCLK_ISP_MCU_DAP_MST_SHIFT, CLK_DIVIDER_HIWORD_MASK | CLK_DYNAMIC_POFF_AREA);
	g_hws[XRISP_PCLK_ISP_MCU_DAP_MST] = devm_xrisp_clk_hw_gt(dev, "pclk_isp_mcu_dap_mst",
			"pclk_isp_mcu_dap_mst_div", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_DAP_MST_SHIFT, 0);
	g_hws[XRISP_CLK_ISP_MCU_ATB_DIV] = devm_xrisp_clk_hw_divider(dev, "clk_isp_mcu_atb_div",
			"clk_isp_mcu_func_ini", mcu_base + MCU_CRG_CLKDIV1,
			MCU_CRG_CLKDIV1_DIV_CLK_ISP_MCU_ATB_SHIFT,
			__builtin_popcount(MCU_CRG_CLKDIV1_DIV_CLK_ISP_MCU_ATB_MASK),
			mcu_base + MCU_CRG_PERISTAT0,
			MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_ATB_SHIFT, CLK_DIVIDER_HIWORD_MASK | CLK_DYNAMIC_POFF_AREA);
	g_hws[XRISP_CLK_ISP_MCU_ATB] = devm_xrisp_clk_hw_gt(dev, "clk_isp_mcu_atb",
			"clk_isp_mcu_atb_div", NULL, mcu_base, MCU_CRG_CLKGT0_SET,
			MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_ATB_SHIFT, 0);


	ret = xrisp_debug_clk_register(dev, g_hws, XRISP_CLK_END);
	if (ret < 0) {
		xrisp_clkerr("failed to register clks for Debug, %d!\n", ret);
		xrisp_unregister_hw_clocks(g_hws, XRISP_CLK_END);
		goto poweroff_isp_mcu;
	}

	regulator_disable(rg_mcu);
	regulator_disable(rg_isp);

	return 0;

poweroff_isp_mcu:
	regulator_disable(rg_mcu);
poweroff_isp_crg:
	regulator_disable(rg_isp);
del_provider:
	of_clk_del_provider(np);
	return ret;
}

static void xrisp_f3_clocks_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	struct regulator *rg_isp = NULL;
	struct regulator *rg_mcu = NULL;

	xrisp_debug_clk_unregister();

	rg_isp = devm_regulator_get(dev, "ispclk");

	xrisp_clkinfo("clk module enable isp subsys\n");
	(void)regulator_enable(rg_isp);

	rg_mcu = devm_regulator_get(dev, "mcuclk");
	xrisp_clkinfo("clk module enable isp mcu\n");
	(void)regulator_enable(rg_mcu);

	of_clk_del_provider(np);
	if (g_hws != NULL)
		xrisp_unregister_hw_clocks(g_hws, XRISP_CLK_END);

	regulator_disable(rg_mcu);
	regulator_disable(rg_isp);
}

static const struct of_device_id xrisp_f3_clk_of_match[] = {
	{ .compatible = "xring,xrisp-f3-ccm" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, xrisp_f3_clk_of_match);

struct platform_driver xrisp_hw_clk_driver = {
	.probe = xrisp_f3_clocks_probe,
	.remove = xrisp_f3_clocks_remove,
	.driver = {
		.name = "xrisp-f3-ccm",
		/*
		 * Disable bind attributes: clocks are not removed and
		 * reloading the driver will crash or break devices.
		 */
		.suppress_bind_attrs = true,
		.of_match_table = of_match_ptr(xrisp_f3_clk_of_match),
	},
};
