// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__

#include <linux/delay.h>
#include "xrisp_regulator.h"
#include "xrisp_reg_ops_api.h"

static const char cpu_name[] = "cpu";

static void task_csi_mem_exit_sd_ds(void)
{
	write_reg(&regulator_reg_map[REG_PERI_PCTRL], 0x1820, 0x00030000, cpu_name);
	udelay(2);
}

static void task_csi_subsys_crg_rst1(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x100, 0x00100000, cpu_name);
}

static void task_csi_subsys_clkon_0(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x20, 0x00001000, cpu_name);
	write_reg(&regulator_reg_map[REG_LMS_CRG], 0x20, 0x00000001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x70, 0x00020000, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x60, 0x01000000, cpu_name);
	udelay(1);
}

static void task_csi_subsys_clkoff(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x24, 0x00001000, cpu_name);
	write_reg(&regulator_reg_map[REG_LMS_CRG], 0x24, 0x00000001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x74, 0x00020000, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x64, 0x01000000, cpu_name);
	udelay(1);
}

static void task_csi_deiso_mem_repair(void)
{
	write_reg(&regulator_reg_map[REG_PERI_PCTRL], 0x181C, 0x00010000, cpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL],
		0x1F1C, (0x1 << 5), 0x00000020, 10, 100, cpu_name);
}

static void task_csi_subsys_rst1(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x100, 0x00080000, cpu_name);
}

static void task_csi_subsys_clkon_1(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x20, 0x00001000, cpu_name);
	write_reg(&regulator_reg_map[REG_LMS_CRG], 0x20, 0x00000001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x70, 0x00020000, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x60, 0x01000000, cpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x650, 0x00000001, cpu_name);
	udelay(1);
}

static void task_csi_axi_datapath_reconnect(void)
{
	write_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1420, 0x00020000, cpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL],
		0x1424, (0x0 << 2), 0x00000004, 5, 50, cpu_name);
}
static void task_csi_clk_gt_enable(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x220, 0x20002000, cpu_name);
}

static void task_csi_clk_conf(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x31A0, 0x8, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x420, 0x10001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x220, 0xFC00040, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x330, 0xF0000, cpu_name);
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x604, 0xF0005, cpu_name);
}

void csi_power_on(void)
{
	task_csi_clk_gt_enable();
	udelay(5);
	task_csi_mem_exit_sd_ds();
	task_csi_subsys_crg_rst1();
	task_csi_subsys_clkon_0();
	task_csi_subsys_clkoff();
	task_csi_deiso_mem_repair();
	task_csi_subsys_rst1();
	task_csi_subsys_clkon_1();
	task_csi_axi_datapath_reconnect();
	udelay(5);
	task_csi_clk_conf();
}

static void task_csi_axi_datapath_disconnect(void)
{
	write_reg(&regulator_reg_map[REG_LPIS_ACTRL], 0x1420, 0x00020002, cpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL],
		0x1424, (0x1 << 2), 0x00000004, 5, 50, cpu_name);
	polling_reg(&regulator_reg_map[REG_LPIS_ACTRL],
		0x1424, (0x1 << 3), 0x00000008, 5, 50, cpu_name);
}

static void task_csi_subsys_clkoff_pwroff(void)
{
	write_reg(&regulator_reg_map[REG_CSI_SUBSYS_SCTRL], 0x654, 0x00000001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x24, 0x00001000, cpu_name);
	write_reg(&regulator_reg_map[REG_LMS_CRG], 0x24, 0x00000001, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x74, 0x00020000, cpu_name);
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x64, 0x01000000, cpu_name);
	udelay(1);
}

static void task_csi_subsys_rst0(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x104, 0x00080000, cpu_name);
}

static void task_csi_iso(void)
{
	write_reg(&regulator_reg_map[REG_PERI_PCTRL], 0x181C, 0x00010001, cpu_name);
	udelay(1);
}

static void task_csi_subsys_crg_rst0(void)
{
	write_reg(&regulator_reg_map[REG_PERI_CRG], 0x104, 0x00100000, cpu_name);
}

static void task_csi_mem_enter_sd_ds(void)
{
	write_reg(&regulator_reg_map[REG_PERI_PCTRL], 0x1820, 0x00030003, cpu_name);
	udelay(2);
}

void csi_power_off(void)
{
	task_csi_axi_datapath_disconnect();
	task_csi_subsys_clkoff_pwroff();
	task_csi_subsys_rst0();
	task_csi_iso();
	task_csi_subsys_crg_rst0();
	task_csi_mem_enter_sd_ds();
}
