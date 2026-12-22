// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__

#include <linux/delay.h>
#include "xrisp_regulator.h"
#include "xrisp_reg_ops_api.h"


static const char acpu_name[] = "acpu";

static void miniisp_power_on_lpctrl_clk_on(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2020, 0x00000004, acpu_name);
	udelay(1);
}

static void miniisp_power_on_lpctrl_clk_off(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2024, 0x00000004, acpu_name);
	udelay(1);
}

static void miniisp_power_on_lpctrl_rst1(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2004, 0x00000004, acpu_name);
}

static void miniisp_power_on_mtcmos_on(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2010, 0x00010001, acpu_name);
	polling_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2014, (0x1 << 0), 0x00000001, 10, 100, acpu_name);
}

static void miniisp_power_on_mem_exit_sd_ds(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2030, 0x00030000, acpu_name);
	udelay(10);
}

static void miniisp_power_on_subsys_clk_on(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2020, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0700, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0670, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0650, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x0070, 0x00020000, acpu_name);
	udelay(1);
}

static void miniisp_power_on_subsys_clk_off(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2024, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0704, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0674, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0654, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x0074, 0x00020000, acpu_name);
	udelay(1);
}

static void miniisp_power_on_deiso_mem_repair(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2020, 0x00010000, acpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1f1c, (0x1 << 6), 0x00000040, 10, 100, acpu_name);
}

static void miniisp_power_on_subsys_rst1(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2004, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0720, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0690, 0x00000003, acpu_name);
}

static void miniisp_axi_datapath_reconnect(void)
{
	write_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1420, 0x00020000, acpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1424, (0x0 << 2), 0x00000004, 5, 50, acpu_name);
}

void miniisp_power_on(void)
{
	miniisp_power_on_lpctrl_clk_on();
	miniisp_power_on_lpctrl_clk_off();
	miniisp_power_on_lpctrl_rst1();
	miniisp_power_on_lpctrl_clk_on();
	miniisp_power_on_mtcmos_on();
	miniisp_power_on_mem_exit_sd_ds();
	miniisp_power_on_subsys_clk_on();
	miniisp_power_on_subsys_clk_off();
	miniisp_power_on_deiso_mem_repair();
	miniisp_power_on_subsys_rst1();
	miniisp_power_on_subsys_clk_on();
	miniisp_axi_datapath_reconnect();
}

static void miniisp_axi_datapath_disconnect(void)
{
	write_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1420, 0x00020002, acpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1424, (0x1 << 2), 0x00000004, 5, 50, acpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1424, (0x1 << 3), 0x00000008, 5, 50, acpu_name);
}

static void miniisp_power_off_subsys_clk_off(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2024, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0704, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0674, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0654, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x0074, 0x00020000, acpu_name);
	udelay(1);
}

static void miniisp_power_off_subsys_rst0(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2008, 0x00000003, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0724, 0x00000001, acpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x0694, 0x00000003, acpu_name);
}

static void miniisp_power_off_iso(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2020, 0x00010001, acpu_name);
	udelay(1);
}

static void miniisp_power_off_mem_enter_sd_ds(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2030, 0x00030003, acpu_name);

	polling_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2034, (0x1 << 1), 0x00000002, 10, 100, acpu_name);
	polling_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2034, (0x1 << 0), 0x00000001, 10, 100, acpu_name);
}

static void miniisp_power_off_mtcmos_off(void)
{
	write_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2010, 0x00010000, acpu_name);
	polling_reg(&regulator_reg_map[REG_MINIISP_TOP_LPCTRL], 0x2014, (0x0 << 0), 0x00000001, 10, 100, acpu_name);
}

static void miniisp_power_off_lpctrl_clk_off(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2024, 0x00000004, acpu_name);
	udelay(1);
}

static void miniisp_power_off_lpctrl_rst0(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x2008, 0x00000004, acpu_name);
}

void miniisp_power_off(void)
{
	miniisp_axi_datapath_disconnect();
	miniisp_power_off_subsys_clk_off();
	miniisp_power_off_subsys_rst0();
	miniisp_power_off_iso();
	miniisp_power_off_mem_enter_sd_ds();
	miniisp_power_off_mtcmos_off();
	miniisp_power_off_lpctrl_clk_off();
	miniisp_power_off_lpctrl_rst0();
}
