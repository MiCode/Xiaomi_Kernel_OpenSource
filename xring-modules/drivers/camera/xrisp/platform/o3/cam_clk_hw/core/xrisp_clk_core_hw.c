// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "clk", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "clk", __func__, __LINE__

#include <linux/io.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/err.h>
#include "xrisp_log.h"
#include "xrisp_clk_core_hw.h"
#include "xrisp_clk_core.h"

static const char *xrisp_crg_clk_name[CLK_ISP_CRG_OUT_MAX] = {
	[CLK_ISP2CSI_FE] = "clk_isp2csi_fe",
	[CLK_ISP_FE_TOP] = "clk_isp_fe_top",
	[CLK_ISP_FE_TOP_HDR] = "clk_isp_fe_top_hdr",
	[CLK_ISP_FE_TOP_HRES0] = "clk_isp_fe_top_hres0",
	[CLK_ISP_FE_TOP_HRES1] = "clk_isp_fe_top_hres1",
	[CLK_ISP_FE_HDR] = "clk_isp_fe_hdr",
	[CLK_ISP_FE_HRES0] = "clk_isp_fe_hres0",
	[CLK_ISP_FE_HRES1] = "clk_isp_fe_hres1",
	[CLK_ISP_BE] = "clk_isp_be",
	[CLK_ISP_PE] = "clk_isp_pe",
	[CLK_ISP_CVE_LA] = "clk_isp_cve_la",
	[CLK_ISP_CVE_GA] = "clk_isp_cve_ga",
	[ACLK_ISP_FE_TOP] = "aclk_isp_fe_top",
	[ACLK_ISP_FE_HDR] = "aclk_isp_fe_hdr",
	[ACLK_ISP_FE_HRES0] = "aclk_isp_fe_hres0",
	[ACLK_ISP_FE_HRES1] = "aclk_isp_fe_hres1",
	[CLK_ISP_NOC_DATA] = "clk_isp_noc_data",
	[ACLK_ISP_AXIROUTER_CFG] = "aclk_isp_axirouter_cfg",
	[ACLK_ISP_TOP_DJTAG] = "aclk_isp_top_djtag",
	[ACLK_ISP_BE] = "aclk_isp_be",
	[ACLK_ISP_PE] = "aclk_isp_pe",
	[ACLK_ISP_CVE_GA] = "aclk_isp_cve_ga",
	[ACLK_ISP_CVE_LA] = "aclk_isp_cve_la",
	[CLK_ISP_GPDMA] = "clk_isp_gpdma",
	[CLK_ISP_CMDDMA] = "clk_isp_cmddma",
	[ACLK_ISP_MCU2ISP] = "aclk_isp_mcu2isp",
	[CLK_ISP_NOC_CFG] = "clk_isp_noc_cfg",
	[CLK_ISP_MCU_NOC_CFG] = "clk_isp_mcu_noc_cfg",
	[PCLK_ISP2CSI_CFG] = "pclk_isp2csi_cfg",
	[PCLK_ISP_GPDMA] = "pclk_isp_gpdma",
	[PCLK_ISP_TPC] = "pclk_isp_tpc",
	[PCLK_ISP_TOP_DJTAG] = "pclk_isp_top_djtag",
	[PCLK_ISP_MCU_DJTAG] = "pclk_isp_mcu_djtag",
	[PCLK_ISP_DJTAG] = "pclk_isp_djtag",
	[PCLK_ISP_PERF] = "pclk_isp_perf",
	[CLK_SYS_ISP] = "clk_sys_isp",
	[CLK_ISP_FE_PWR_CTRL] = "clk_isp_fe_pwr_ctrl",
	[CLK_ISP_32K] = "clk_isp_32k",
	[CLK_ISP_MCU_NOC_CORE] = "clk_isp_mcu_noc_core",
	[CLK_ISP_MCU_NOC_UB] = "clk_isp_mcu_noc_ub",
};

static const char *xrisp_mcu_clk_name[CLK_ISP_MCU_OUT_MAX] = {
	[PCLK_ISP_MCU_WDT] = "pclk_isp_mcu_wdt",
	[PCLK_ISP_MCU_TIMER] = "pclk_isp_mcu_timer",
	[PCLK_ISP_MCU_CPU] = "pclk_isp_mcu_cpu",
	[CLK_ISP_MCU_DAP_PCMP] = "clk_isp_mcu_dap_pcmp",
	[CLK_ISP_MCU_ATB_MST] = "clk_isp_mcu_atb_mst",
	[CLK_ISP_MCU_TIMER0] = "clk_isp_mcu_timer0",
	[CLK_ISP_MCU_TIMER1] = "clk_isp_mcu_timer1",
	[CLK_ISP_MCU_TIMER2] = "clk_isp_mcu_timer2",
	[CLK_ISP_MCU_TIMER3] = "clk_isp_mcu_timer3",
	[PCLK_ISP_MCU_UART] = "pclk_isp_mcu_uart",
	[CLK_ISP_MCU_WDT] = "clk_isp_mcu_wdt",
	[CLK_ISP_MCU_CPU] = "clk_isp_mcu_cpu",
	[CLK_ISP_MCU_INTC] = "clk_isp_mcu_intc",
	[CLK_ISP_MCU_CPU_PERIPH] = "clk_isp_mcu_cpu_periph",
	[PCLK_ISP_MCU_DAP_MST] = "pclk_isp_mcu_dap_mst",
	[CLK_ISP_MCU_ATB] = "clk_isp_mcu_atb",
};

static const char *xrisp_peri_clk_name[CLK_ISP_PERI_OUT_MAX] = {
	[PCLK_I2C15] = "pclk_i2c15",
	[PCLK_I2C16] = "pclk_i2c16",
	[PCLK_I2C18] = "pclk_i2c18",
	[PCLK_I2C19] = "pclk_i2c19",
	[CLK_I2C15] = "clk_i2c15",
	[CLK_I2C16] = "clk_i2c16",
	[CLK_I2C18] = "clk_i2c18",
	[CLK_I2C19] = "clk_i2c19",
	[PCLK_I3C2] = "pclk_i3c2",
	[PCLK_I3C3] = "pclk_i3c3",
	[PCLK_I3C4] = "pclk_i3c4",
	[CLK_I3C2] = "clk_i3c2",
	[CLK_I3C3] = "clk_i3c3",
	[CLK_I3C4] = "clk_i3c4",
};

struct xrisp_clk_init_data clk_init_data[] = {
	{XRISP_CRG_CLK, "xrisp_crg_clk", CLK_ISP_CRG_OUT_MAX, xrisp_crg_clk_name},
	{XRISP_MCU_CLK, "xrisp_mcu_clk", CLK_ISP_MCU_OUT_MAX, xrisp_mcu_clk_name},
	{XRISP_PERI_CLK, "xrisp_peri_clk", CLK_ISP_PERI_OUT_MAX, xrisp_peri_clk_name},
};

const int clk_init_data_size = ARRAY_SIZE(clk_init_data);
