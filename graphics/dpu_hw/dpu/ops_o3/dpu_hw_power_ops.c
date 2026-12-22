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

#include "dpu_hw_power_ops.h"
#include "dpu_hw_dvfs_ops.h"
#include "dpu_hw_init_module_ops.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

#define HSS1_CRG_HSS1CTRL0_SHFIT 0x0100
#define HSS1_CRG_CLKDIV6_SHIFT   0x0090



static void media1_subsys_power_up(void)
{
	uint32_t value = 0;
	int err;

	/* task_pwron_mainbus_m1_autofs_bypass */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x1 << 1) | (0x00000002 << 16)));

	/* task_m1_cfgrs_clkonoff */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x60, (0x1 << 23));
	DPU_UDELAY(10);
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x64, (0x1 << 23));

	/* task_m1_chipip_rst */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D0, (0x1 << 25));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D0, (0x1 << 30));

	/* task_m1_cfgrs_clkon */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x3030, (0x1 << 0));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x60, (0x1 << 23));

	/* task_m1_chipip_clkon */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x128, ((0x1 << 0) | (0x00000001 << 16)));

	/* task_m1_mtcmos_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x0, ((0x1 << 0) | (0x00000001 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000100) == (0x1 << 8), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_m1_mem_exit_sd */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x20, ((0x0 << 0) | (0x00000001 << 16)));
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x3C, ((0x0 << 12) | (0x00001000 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x40,
			value, (value & 0x00000001) == (0x0 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x08000000) == (0x0 << 27), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_m1_subsys_crg_rst1 */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D0, (0x1 << 16));

	/* task_m1_subsys_pll_clkon */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30, ((0x1 << 9) | (0x1 << 6) | (0x1 << 3) | (0x1 << 0)));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30, ((0x1 << 25) | (0x1 << 24) | (0x1 << 23) | (0x1 << 22) | (0x1 << 21)));

	/* task_m1_subsys_cfg_clkon */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30, (0x1 << 19));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x3060, (0x1 << 28));

	/* task_m1_datars_clkonoff */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x50, (0x1 << 19));
	DPU_UDELAY(1);
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x54, (0x1 << 19));

	/* task_m1_deiso_mem_repair */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1828, ((0x0 << 0) | (0x00000001 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_lpis_actrl_hw.vaddr + 0x1F1C,
			value, (value & 0x00400000) == (0x1 << 22), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_m1_subsys_ipsrc_rst1_pll_clkon */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D0, (0x1 << 6));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 30));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 11));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 10));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 28));

	/* task_m1_datars_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 4));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 2));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 3));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x50, (0x1 << 19));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 18));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 16));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 1));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 0));

	/* task_m1_datapath_reconnect */
	value = DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x604);
	value = MERGE_BITS(value, (0x0 << 0), 0, 1);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x604, value);
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x316C, value);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x600,
			value, (value & 0x00000001) == (0x0 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x600,
			value, (value & 0x00000002) == (0x0 << 1), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3170,
			value, (value & 0x00000001) == (0x1 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3174,
			value, (value & 0x00000001) == (0x1 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_pwron_mainbus_m1_autofs_open */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x0 << 1) | (0x00000002 << 16)));
}

static void dpu_p0_power_up(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_top_pwron_mainbus_autofs_off */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x1 << 9) | (0x00000200 << 16)));

	/* dpu_top_pwron_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11C8, 0xFFFFFFFE);

	/* dpu_top_pwron_mtcmos_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, ((0x1 << 0) | (0x00000001 << 16)));
	DPU_UDELAY(50);

	/* dpu_top_pwron_mem_lp_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, ((0x0 << 4) | (0x000000F0 << 16)));
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x3C, ((0x0 << 0) | (0x0000000F << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x11BC,
			value, (value & 0x00F00000) == (0x0 << 20), 1, 10);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x000F0000) == (0x0 << 16), 1, 10);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* dpu_top_pwron_crg_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 25));

	/* dpu_top_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, 0x03F083C0);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, 0x40082801);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x840, (0x1 << 8));
	DPU_UDELAY(1);

	/* dpu_top_pwron_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, 0x03F083C0);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, 0x40082801);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x844, (0x1 << 8));
	DPU_UDELAY(1);

	/* dpu_top_pwron_deiso_mem_repair */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, ((0x0 << 1) | (0x00000002 << 16)));
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, ((0x1 << 2) | (0x00000004 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x11BC,
			value, (value & 0x00001000) == (0x1 << 12), 1, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* dpu_top_pwron_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 22));

	/* dpu_top_pwron_derstip */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, 0xA08006C0);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, 0x001E0000);

	/* dpu_top_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, 0x03F083C0);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, 0x40082801);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x840, (0x1 << 8));
	DPU_UDELAY(1);

	/* dpu_top_pwron_bus_chain_on */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x3164, 0x00000001);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3168,
			value, (value & 0x00000001) == (0x1 << 0), 1, 50);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x11D4, ((0x0 << 3) | (0x00000008 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x11BC,
			value, (value & 0x00004000) == (0x0 << 14), 1, 50);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* dpu_top_pwron_mainbus_autofs_on */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x0 << 9) | (0x00000200 << 16)));
}

static void dpu_p1_power_up(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p1_pwron_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1020, 0xFFFFFFFE);

	/* dpu_p1_pwron_mtcmos_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00010001);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000004) == (0x1 << 2), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000008) == (0x1 << 3), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p1_pwron_mem_lp_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0xFFF00000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x0FFF0000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0xFFF00000) == (0x000 << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x0000FC00) == (0x0 << 10), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x000003F0) == (0x0 << 4), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p1_pwron_crg_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, ((0x1 << 24) | (0x1 << 23)));

	/* dpu_p1_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, ((0x1 << 14) | (0x1 << 13)));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, 0x0326);
	DPU_UDELAY(1);

	/* dpu_p1_pwron_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, ((0x1 << 14) | (0x1 << 13)));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, 0x0326);
	DPU_UDELAY(1);

	/* dpu_p1_pwron_deiso_mem_repair */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00020000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00040004);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0x00001000) == (0x1 << 12), 1, 100);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p1_pwron_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, ((0x1 << 29) | (0x1 << 28)));

	/* dpu_p1_pwron_derstip */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 15));

	/* dpu_p1_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, ((0x1 << 14) | (0x1 << 13)));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, 0x0326);
	DPU_UDELAY(1);

	/* dpu_p1_pwron_bus_chain_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00080000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0x00004000) == (0x0 << 14), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
}

static void dpu_p2_power_up(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p2_pwron_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10A0, 0xFFFFFFFE);

	/* dpu_p2_pwron_mtcmos_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00010001);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000002) == (0x1 << 1), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p2_pwron_mem_lp_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00100000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x10000000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1094,
			value, (value & 0x00100000) == (0x0 << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x00000004) == (0x0 << 2), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p2_pwron_crg_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 22));

	/* dpu_p2_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 12));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, ((0x1 << 3) | (0x1 << 10)));
	DPU_UDELAY(1);

	/* dpu_p2_pwron_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 12));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, ((0x1 << 3) | (0x1 << 10)));
	DPU_UDELAY(1);

	/* dpu_p2_pwron_deiso_mem_repair */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00020000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00040004);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1094,
			value, (value & 0x00001000) == (0x1 << 12), 1, 100);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p2_pwron_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 27));

	/* dpu_p2_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x820, (0x1 << 12));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, ((0x1 << 3) | (0x1 << 10)));
	DPU_UDELAY(1);

	/* dpu_p2_pwron_bus_chain_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00080000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1094,
			value, (value & 0x00004000) == (0x0 << 14), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
}

static void dpu_p3_power_up(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p3_pwron_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1148, 0xFFFFFFFE);

	/* dpu_p3_pwron_mtcmos_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00010001);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000001) == (0x1 << 0), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p3_pwron_mem_lp_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00100000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x20000000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x113C,
			value, (value & 0x00100000) == (0x0 << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x00000008) == (0x0 << 3), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p3_pwron_crg_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 21));

	/* dpu_p3_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, ((0x1 << 4) | (0x1 << 6)));
	DPU_UDELAY(1);

	/* dpu_p3_pwron_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, ((0x1 << 4) | (0x1 << 6)));
	DPU_UDELAY(1);

	/* dpu_p3_pwron_deiso_mem_repair */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00020000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00040004);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x113C,
			value, (value & 0x00001000) == (0x1 << 12), 1, 100);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p3_pwron_derst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x890, (0x1 << 26));

	/* dpu_p3_pwron_derstip */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x880, (0x1 << 14));

	/* dpu_p3_pwron_clkon */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x830, ((0x1 << 4) | (0x1 << 6)));
	DPU_UDELAY(1);
}

static void media1_subsys_power_down(void)
{
	uint32_t value = 0;
	int err;

	/* task_pwroff_mainbus_m1_autofs_bypass */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x1 << 1) | (0x00000002 << 16)));

	/* task_m1_datapath_deconnect */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x316C, ((0x0 << 0) | (0x1 << 16) | (0x0 << 1) | (0x2 << 16)));
	value = DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x604);
	value = MERGE_BITS(value, (0x1 << 0), 0, 1);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x604, value);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3174,
			value, (value & 0x00000001) == (0x0 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3170,
			value, (value & 0x00000001) == (0x0 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x600,
			value, (value & 0x00000001) == (0x1 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x600,
			value, (value & 0x00000002) == (0x1 << 1), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_m1_data_rs_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 4));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 2));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 3));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x54, (0x1 << 19));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 18));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 16));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 1));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 0));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x844, (0x1 << 7));

	/* task_m1_subsys_ipsrc_rst0 */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x884, (0x1 << 30));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 11));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 10));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x884, (0x1 << 28));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D4, (0x1 << 6));

	/* task_m1_iso_en1 */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1828, ((0x1 << 0) | (0x00000001 << 16)));

	/* task_m1_subsys_crg_rst0_clkoff */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x3064, (0x1 << 28));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x34, (0x1 << 19));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x34, ((0x1 << 25) | (0x1 << 24) | (0x1 << 23) | (0x1 << 22) | (0x1 << 21)));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x34, ((0x1 << 9) | (0x1 << 6) | (0x1 << 3) | (0x1 << 0)));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D4, (0x1 << 16));

	/* task_m1_mem_enter_sd */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x3C, ((0x1 << 12) | (0x00001000 << 16)));
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x20, ((0x1 << 0) | (0x00000001 << 16)));
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x08000000) == (0x1 << 27), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x40,
			value, (value & 0x00000001) == (0x1 << 0), 10, 100);
	if (err < 0)
		DPU_ERROR("wait timeout, 0x%x\n", value);

	/* task_m1_mtcmos_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x0, ((0x0 << 0) | (0x00000001 << 16)));

	/* task_m1_cfgrs_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x128, ((0x0 << 0) | (0x00000001 << 16)));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x3034, (0x1 << 0));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x64, (0x1 << 23));

	/* task_m1_chipip_rst0 */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D4, (0x1 << 30));
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x30D4, (0x1 << 25));

	/* task_pwroff_mainbus_m1_autofs_open */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x0 << 1) | (0x00000002 << 16)));
}

static void __maybe_unused dpu_p0_power_down(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_top_pwroff_mainbus_autofs_off */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, ((0x1 << 9) | (0x200 << 16)));

	/* dpu_top_pwroff_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11C8, 0xFFFFFFFE);

	/* dpu_top_pwroff_bus_chain_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, 0x00080008);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x11BC,
			value, (value & 0x00004000) == (0x1 << 14), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x3164, 0x00000000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_pctrl_hw.vaddr + 0x3168,
			value, (value & 0x00000001) == (0x0 << 0), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_top_pwroff_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, 0x03F083C0);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, 0x40082801);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x844, (0x1 << 8));
	DPU_UDELAY(1);

	/* dpu_top_pwroff_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x884, (0x1 << 22));

	/* dpu_top_pwroff_iso_en */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, 0x00020002);

	/* dpu_top_pwroff_crg_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x884, (0x1 << 25));

	/* dpu_top_pwroff_mem_lp_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0xFFF0FFF0);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0xFFF00000) == (0xFFF00000), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x3C, 0x000F000F);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, 0x00F000F0);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x000F0000) == (0xF << 16), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x11BC,
			value, (value & 0x00F00000) == (0xF << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_top_pwroff_mtcmos_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x11D4, 0x00010000);
	DPU_UDELAY(50);

	/* dpu_top_pwroff_mainbus_autofs_on */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x614, 0x2000000);

	/* dpu_top_pwroff_hss1_ipi_clkoff */
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x14, 0x3F);
	DPU_UDELAY(1);
}

static void dpu_p1_power_down(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p1_pwroff_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1020, 0xFFFFFFFE);

	/* dpu_p1_pwroff_bus_chain_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00080008);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0x00004000) == (0x1 << 14), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p1_pwroff_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, ((0x1 << 14) | (0x1 << 13)));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, 0x0326);
	DPU_UDELAY(1);

	/* dpu_p1_pwroff_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, ((0x1 << 29) | (0x1 << 28)));

	/* dpu_p1_pwroff_iso_en */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00020002);

	/* dpu_p1_pwroff_crg_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, ((0x1 << 24) | (0x1 << 23)));

	/* dpu_p1_pwroff_mem_lp_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x0FFF0FFF);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0xFFF0F7D0);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x0000FC00) == (0x3F << 10), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x000003F0) == (0x3F << 4), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1014,
			value, (value & 0xFFF00000) == (0xF7D00000), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p1_pwroff_mtcmos_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x102C, 0x00010000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000004) == (0x0 << 2), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000008) == (0x0 << 3), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
}

static void dpu_p2_power_down(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p2_pwroff_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10A0, 0xFFFFFFFE);

	/* dpu_p2_pwroff_bus_chain_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00080008);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1094,
			value, (value & 0x00004000) == (0x1 << 14), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p2_pwroff_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x824, (0x1 << 12));
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, ((0x1 << 3) | (0x1 << 10)));
	DPU_UDELAY(1);

	/* dpu_p2_pwroff_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 27));

	/* dpu_p2_pwroff_iso_en */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00020002);

	/* dpu_p2_pwroff_crg_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 22));

	/* dpu_p2_pwroff_mem_lp_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x10001000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00100010);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x00000004) == (0x1 << 2), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x1094,
			value, (value & 0x00100000) == (0x1 << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p2_pwroff_mtcmos_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x10AC, 0x00010000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000002) == (0x0 << 1), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
}

static void dpu_p3_power_down(void)
{
	uint32_t value = 0;
	int err;

	/* dpu_p3_pwroff_gpc_bypass */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1148, 0xFFFFFFFE);

	/* dpu_p3_pwroff_clkoff */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x834, ((0x1 << 4) | (0x1 << 6)));
	DPU_UDELAY(1);

	/* dpu_p3_pwroff_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 26));

	/* dpu_p3_pwroff_iso_en */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00020002);

	/* dpu_p3_pwroff_crg_rst */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x894, (0x1 << 21));

	/* dpu_p3_pwroff_mem_lp_on */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x28, 0x20002000);
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00100010);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x44,
			value, (value & 0x00000008) == (0x1 << 3), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x113C,
			value, (value & 0x00100000) == (0x1 << 20), 1, 10);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}

	/* dpu_p3_pwroff_mtcmos_off */
	DPU_REG_WRITE_BARE(&g_media1_ctrl_hw, 0x1154, 0x00010000);
	err = DPU_READ_POLL_TIMEOUT_BARE(g_media1_ctrl_hw.vaddr + 0x4,
			value, (value & 0x00000001) == (0x0 << 0), 1, 50);
	if (err < 0) {
		DPU_ERROR("wait timeout, 0x%x\n", value);
	}
}

static void dpu_lpctrl_gpc_bypass(void)
{
	uint32_t value;

	DPU_DEBUG("set LPCTRL.dpu_gpc_ctrl +\n");
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_LP_CTRL_OFFSET + 0x50, 0x0000003c);
	value = DPU_REG_READ_BARE(&g_dpu_hw, DPU_LP_CTRL_OFFSET + 0x50);
	DPU_DEBUG("set LPCTRL.dpu_gpc_ctrl -\n");
}

void dpu_hw_sel_clk_dpu2_dsi_ipi1(bool is_dual_port)
{
	uint32_t value = 0;

	dsi_clk_dpu_dsi_ipi_gt_off(TMG_DSI0);
	dsi_clk_dpu_dsi_ipi_gt_off(TMG_DSI1);

	value = DPU_REG_READ_BARE(&g_media1_crg_hw, 0x800);
	if (is_dual_port)
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x800, 0x10000000);
	else
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x800, 0x10001000);
	value = DPU_REG_READ_BARE(&g_media1_crg_hw, 0x800);
	DPU_DEBUG("dpu2dsi ipi1 value 0x%x\n", value);

	dsi_clk_dpu_dsi_ipi_gt_on(TMG_DSI0);
	dsi_clk_dpu_dsi_ipi_gt_on(TMG_DSI1);
}

void dpu_hw_sel_clk_dpu_dsc0(bool is_spr_en)
{
	if (is_spr_en) {
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x800, (0x1 << 11) | ((0x1 << 11) << 16));
	}
}

void dpu_hw_power_up(struct dpu_hw_init_cfg *cfg)
{
	if (!cfg) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	media1_subsys_power_up();
	dsi_set_ipi_mux_backup(DSI_IPI_BACKUP_DUAL_PORT);
	dpu_hw_sel_clk_dpu2_dsi_ipi1(cfg->is_dual_port);
	dpu_hw_media1_dvfs_init(DVFS_PROFILE_075, 0);
	dpu_p0_power_up();
	dpu_lpctrl_gpc_bypass();
	dpu_hw_do_hw_init(DPU_PARTITION_0, cfg);
	dpu_lpctrl_gpc_bypass();
	dpu_p1_power_up();
	dpu_hw_do_hw_init(DPU_PARTITION_1, cfg);
	dpu_p2_power_up();
	dpu_hw_do_hw_init(DPU_PARTITION_2, cfg);
	dpu_p3_power_up();
	dpu_hw_do_hw_init(DPU_PARTITION_3, cfg);
}

void dpu_hw_power_down(void)
{
	dpu_p3_power_down();
	dpu_hw_auto_cg_reset(DPU_PARTITION_3);
	dpu_p2_power_down();
	dpu_hw_auto_cg_reset(DPU_PARTITION_2);
	dpu_p1_power_down();
	dpu_hw_auto_cg_reset(DPU_PARTITION_1);
	dpu_p0_power_down();
	dpu_hw_auto_cg_reset(DPU_PARTITION_0);
	dpu_hw_media1_dvfs_deinit();
	media1_subsys_power_down();
}

/* power on dsi
 -----step1-----      -----step2-----      -----step3----------       --------step4-------
 |   mem exit  |      |   dsi crg   |      |  peri crg        |       |  hss1 crg        |
 |   sd & ds   | ---> |   reset to 1| ---> |  (relate to dsi) | --->  |  (relate to dsi) | --->
 |             |      |             |      |  clk on          |       |  clk on          |
 ---------------      ---------------      -------------------        --------------------

 -----step5-----      -----step6-----      -----step7----------       -----step8---------        -----step9-----
 |   dsi subsys|      |   dsi subsys|      |  wait mem        |       | dsi subsys      |        |   dsi subsys|
 |   clk off   | ---> |   iso to 0  | ---> |  mrb_ack=1       | --->  | rst release     |  --->  |   clk on    | --->
 |             |      |             |      |                  |       |                 |        |  (pwron end)|
 ---------------      ---------------      --------------------       ------------------         ---------------
*/
void dsi_hw_power_up(void)
{
	uint32_t value = 0;

	/* dsi mem exit sd & ds state */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1814, 0x000F0000);
	DPU_UDELAY(1);

	/* release dsi crg reset */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x100, 0x00400000);

	/* peri crg (relate to dsi) clk on */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x50, 0x00000020);

	/* hss1 crg (relate to dsi) clk on */
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x10, 0x00000040);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x0, 0x10000000);
	DPU_UDELAY(1);

	/* dsi subsys clk off  */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x54, 0x00000020);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x14, 0x00000040);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x4,  0x10000000);
	DPU_UDELAY(1);

	/* de-clamping dsi subsys */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1810, 0x00010000);

	/* waiting for mem repair to complete */
	DPU_UDELAY(100);
	value = DPU_REG_READ_BARE(&g_lpis_actrl_hw, 0x1F1C);
	if (!(value & (0x1 << 4))) {
		DPU_ERROR("failed to wait mem repair, value 0x%x\n", value);
	}

	/* release dsi subsys reset */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x100, 0x00200000);

	/* dsi subsys clk on  */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x50, 0x00000020);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x10, 0x00000040);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x0,  0x10000000);
	DPU_UDELAY(1);
}

/* power off dsi
 -----step1-----      -----step2-----      -----step3----------       --------step4-------
 |   dsi subsys|      |   dsi subsys|      |  dsi subsys      |       |  dsi crg         |
 |   clk off   | ---> |   reset to 0| ---> |  iso to 1        | --->  |  reset to 0      | --->
 |             |      |             |      |                  |       |                  |
 ---------------      ---------------      -------------------        --------------------

       -----step5--------
       |   dsi mem      |
  ---> |   entry sd/ds  |
       |   (pwr off end)|
      ------------------
*/
void dsi_hw_power_down(void)
{
	uint32_t value = 0;

	/* dsi subsys clk off  */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x54, 0x00000020);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x14, 0x00000040);
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x4,  0x10000000);
	DPU_UDELAY(1);

	/* reset dsi subsys */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x104, 0x00200000);
	DPU_UDELAY(1);

	/* clamp dsi subsys */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1810, 0x00010001);
	DPU_UDELAY(1);

	/* reset dsi crg */
	DPU_REG_WRITE_BARE(&g_peri_crg_hw, 0x104, 0x00400000);

	/* dsi mem enter sd & ds state */
	DPU_REG_WRITE_BARE(&g_pctrl_hw, 0x1814, 0x000F000F);
	DPU_UDELAY(10);
	value = DPU_REG_READ_BARE(&g_pctrl_hw, 0x1818);
	if (value != 0x0000000F) {
		DPU_INFO("failed to wait mem enter, value 0x%x\n", value);
	}
}

void dpu_dsi_ipi_gt_off(uint8_t port)
{
	/* media1_crg: [23]-dsi1, [22]-dsi0 */
	if (port == 0)
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x44, 0x400000);
	if (port == 1)
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x44, 0x800000);

	DPU_DEBUG("dpu dsi ipi gt off, port: %d\n", port);
}

void dpu_dsi_ipi_gt_on(uint8_t port)
{
	/* media1_crg: [23]-dsi1, [22]-dsi0 */
	if (port == 0)
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x40, 0x400000);
	if (port == 1)
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x40, 0x800000);

	DPU_DEBUG("dpu dsi ipi gt on, port: %d\n", port);
}

void dsi_clk_dpu_dsi_ipi_gt_off(uint8_t port)
{
	/* hss1_crg: [23]-dsi1, [22]-dsi0  */
	if (port == 0)
		DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x14, 0x10);
	if (port == 1)
		DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x14, 0x20);

	DPU_DEBUG("dsi ipi gt off, port: %d\n", port);
}

void dsi_clk_dpu_dsi_ipi_gt_on(uint8_t port)
{
	/* hss1_crg: [23]-dsi1, [22]-dsi0 */
	if (port == 0)
		DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x10, 0x10);
	if (port == 1)
		DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x10, 0x20);

	DPU_DEBUG("dsi ipi gt on, port: %d\n", port);
}

void dsi_hw_set_main_ipi_mux(enum dsi_ipi_clk_mode mode)
{
	uint32_t value, mask;

	value = DPU_REG_READ_BARE(&g_hss1_crg_hw, HSS1_CRG_HSS1CTRL0_SHFIT);

	if (mode == DSI_IPI_MAIN_PORT0) {
		mask = 0x1 << 16;
		value = 0x0 << 0;
		value |= mask;
		DPU_INFO("Set IPI main clock, port0:%d\n", mode);
	} else if (mode == DSI_IPI_MAIN_PORT1) {
		mask = 0x2 << 16;
		value = 0x0 << 1;
		value |= mask;
		DPU_INFO("Set IPI main clock, port1:%d\n", mode);
	} else if (mode == DSI_IPI_MAIN_DUAL_PORT) {
		mask = 0x3 << 16;
		value = (0x0 << 1) | (0x0 << 0);
		value |= mask;
		DPU_INFO("Set IPI main clock, dual port:%d\n", mode);
	} else {
		value = 0;
		DPU_ERROR("Unsupported mode(main ipi): %d\n", mode);
	}

	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, HSS1_CRG_HSS1CTRL0_SHFIT, value);
}

void dsi_hw_set_backup_ipi_gt_div(uint8_t div, enum dsi_ipi_clk_mode mode)
{
	uint32_t value = 0, mask = 0;

	DPU_DEBUG("clk_dpu_dsi_ipi0/1 gt and div set, mode:%d, div:%d\n",
		mode, div);

	if (mode == DSI_IPI_BACKUP_PORT0) {
		mask = ((0x1 << 12) | 0x3F) << 16;
		value = (0x1 << 12) | div;
		value |= mask;
	} else if (mode == DSI_IPI_BACKUP_PORT1) {
		mask = ((0x1 << 13) | (0x3F << 6)) << 16;
		value = (0x1 << 13) | (div << 6);
		value |= mask;
	} else if (mode == DSI_IPI_BACKUP_DUAL_PORT) {
		mask = ((0x1 << 12) | 0x3F) << 16;
		value = (0x1 << 12) | div;

		mask |= ((0x1 << 13) | (0x3F << 6)) << 16;
		value |= (0x1 << 13) | (div << 6);

		value |= mask;
	} else {
		DPU_ERROR("Backup ipi does not support this mode\n");
	}

	DPU_DEBUG("backup ipi div: mode %d, value 0x%x, mask 0x%x\n",
			mode, value, mask);

	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, HSS1_CRG_CLKDIV6_SHIFT, value);
}

static void __maybe_unused dsi_hw_set_backup_ipi1_dp(uint8_t div)
{
	uint32_t value, mask;

	mask = (0x2FC0 << 16);
	value = (0x1 << 13) | (div << 6);
	value |= mask;
	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, 0x58, value);
}

void dsi_set_ipi_mux_backup(enum dsi_ipi_clk_mode mode)
{
	uint32_t value = 0, mask = 0;

	value = DPU_REG_READ_BARE(&g_hss1_crg_hw, HSS1_CRG_HSS1CTRL0_SHFIT);
	DPU_DEBUG("backup ipi select: value 0x%x\n", value);

	if (mode == DSI_IPI_BACKUP_PORT0) {
		mask = 0x1 << 16;
		value = 0x1;
		value |= mask;
	} else if (mode == DSI_IPI_BACKUP_PORT1) {
		mask = 0x2 << 16;
		value = 0x2;
		value |= mask;
	} else if (mode == DSI_IPI_BACKUP_DUAL_PORT) {
		mask = 0x3 << 16;
		value = 0x3;
		value |= mask;
	} else {
		DPU_ERROR("Backup ipi does not support this mode: %d\n", mode);
	}

	DPU_DEBUG("backup ipi select: mode %d, value 0x%x, mask 0x%x\n",
			mode, value, mask);

	DPU_REG_WRITE_BARE(&g_hss1_crg_hw, HSS1_CRG_HSS1CTRL0_SHFIT, value);
}

void dpu_dsi_clk_ctrl(uint32_t dsi_idx, bool enable)
{
	if (enable)
		dpu_dsi_ipi_gt_on(dsi_idx);
	else
		dpu_dsi_ipi_gt_off(dsi_idx);
}
