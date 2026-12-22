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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include "dpu_hw_init_module_ops.h"
#include "dpu_hw_power_ops.h"
#include "dpu_platform_reg_info.h"
#include "dpu_lpctrl.h"
#include "dpu_addr_map.h"

#define DPU_TMG0_MCLK_AUTO_EN_SHIFT                           5
#define DPU_TMG1_MCLK_AUTO_EN_SHIFT                           6
#define DPU_TMG2_MCLK_AUTO_EN_SHIFT                           7

#define DPU_CMDLIST_CHANNEL_NUM                               13
#define DPU_CMDLIST_OUTSTANDING_VALUE                         4

#define DPU_HW_VERSION_VALUE	0xF3250115

#ifndef GEN_MASK
#define GEN_MASK(h, l) (((BIT(h - l + 1)) - 1) << l)
#endif

/* P0/P1 init state check table */
struct dpu_hw_init_check_item {
	struct dpu_hw_blk_reg_map *hw_blk;
	uint32_t offset;
	const char *name;
	uint32_t mask;
};

static const struct dpu_hw_init_check_item p0_check_table[] = {
	/* MEDIA1_CRG_TOP: clock/reset status */
	{
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0828,
		.name   = "MEDIA1_CRG_0x0828 [25:20][9:6]",
		.mask   = GEN_MASK(25, 20) | GEN_MASK(9, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x082C,
		.name   = "MEDIA1_CRG_0x082C [25:20][9:6]",
		.mask   = GEN_MASK(25, 20) | GEN_MASK(9, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0838,
		.name   = "MEDIA1_CRG_0x0838 [30][19][13][11][0]",
		.mask   = BIT(30) | BIT(19) | BIT(13) | BIT(11) | BIT(0),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x083C,
		.name   = "MEDIA1_CRG_0x083C [30][19][13][11][0]",
		.mask   = BIT(30) | BIT(19) | BIT(13) | BIT(11) | BIT(0),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0858,
		.name   = "MEDIA1_CRG_0x0858 [21:19][11:10][2]",
		.mask   = GEN_MASK(21, 19) | GEN_MASK(11, 10) | BIT(2),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x085C,
		.name   = "MEDIA1_CRG_0x085C [21:19][11:10][2]",
		.mask   = BIT(19) | GEN_MASK(11, 10) | BIT(2),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0888,
		.name   = "MEDIA1_CRG_0x0888 [31][29:28][25][23:22][10:9][7:6]",
		.mask   = BIT(31) | GEN_MASK(29, 28) | BIT(25) |
			  GEN_MASK(23, 22) | GEN_MASK(10, 9) | GEN_MASK(7, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0898,
		.name   = "MEDIA1_CRG_0x0898 [20:17]",
		.mask   = GEN_MASK(20, 17),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0914,
		.name   = "MEDIA1_CRG_0x0914 [9:8]",
		.mask   = GEN_MASK(9, 8),
	},
	/* MEDIA1_CTRL: bus/interface status */
	{
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x0004,
		.name   = "MEDIA1_CTRL_0x0004 [4]",
		.mask   = BIT(4),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x11BC,
		.name   = "MEDIA1_CTRL_0x11BC [12:10]",
		.mask   = GEN_MASK(12, 10),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x11C8,
		.name   = "MEDIA1_CTRL_0x11C8 [1]",
		.mask   = BIT(1),
	},
	/* DPU_DVFS: voltage/frequency status */
	{
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1038,
		.name   = "DPU_DVFS_0x1038 [0]",
		.mask   = BIT(0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x103C,
		.name   = "DPU_DVFS_0x103C [21:16][5]",
		.mask   = GEN_MASK(21,16) | BIT(5),
	},
	/* PERI_CRG: peripheral clock/reset status */
	{
		.hw_blk = &g_peri_crg_hw,
		.offset = 0x0038,
		.name   = "PERI_CRG_0x0038 [25:24][0]",
		.mask   = GEN_MASK(25, 24) | BIT(0),
	}, {
		.hw_blk = &g_peri_crg_hw,
		.offset = 0x003C,
		.name   = "PERI_CRG_0x003C [0]",
		.mask   = BIT(0),
	},
	/* DPU_SYS_TOP: system top debug/clock status */
	{
		.hw_blk = &g_dpu_hw,
		.offset = DPU_SYS_TOP_ADDR + 0x0150,
		.name   = "DPU_SYS_TOP_0x0150 [30][28][26:24][22:20][18:16][13:0]",
		.mask   = BIT(30) | BIT(28) | GEN_MASK(26, 24) | GEN_MASK(22, 20) |
			  GEN_MASK(18, 16) | GEN_MASK(13, 0),
	}, {
		.hw_blk = &g_dpu_hw,
		.offset = DPU_SYS_TOP_ADDR + 0x0160,
		.name   = "DPU_SYS_TOP_0x0160 [27][25][23][21][19][17][14][12:11][9:3][1:0]",
		.mask   = BIT(27) | BIT(25) | BIT(23) | BIT(21) | BIT(19) | BIT(17) |
			  BIT(14) | GEN_MASK(12, 11) | GEN_MASK(9, 3) | GEN_MASK(1, 0),
	},
};

static const struct dpu_hw_init_check_item p1_check_table[] = {
	/* MEDIA1_CRG_TOP: clock/reset status (extended vs P0) */
	{
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0828,
		.name   = "MEDIA1_CRG_0x0828 [25:20][9:6]",
		.mask   = GEN_MASK(25, 20) | GEN_MASK(9, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x082C,
		.name   = "MEDIA1_CRG_0x082C [25:20][9:6]",
		.mask   = GEN_MASK(25, 20) | GEN_MASK(9, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0838,
		.name   = "MEDIA1_CRG_0x0838 [30][19][13][11][9:8][5][2:1][0]",
		.mask   = BIT(30) | BIT(19) | BIT(13) | BIT(11) |
			  GEN_MASK(9, 8) | BIT(5) | GEN_MASK(2, 1) | BIT(0),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x083C,
		.name   = "MEDIA1_CRG_0x083C [30][19][13][11][9:8][5][2:1][0]",
		.mask   = BIT(30) | BIT(19) | BIT(13) | BIT(11) |
			  GEN_MASK(9, 8) | BIT(5) | GEN_MASK(2, 1) | BIT(0),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0858,
		.name   = "MEDIA1_CRG_0x0858 [21:19][17:16][13:12][11:10][8:7][4:3][2]",
		.mask   = GEN_MASK(21, 19) | GEN_MASK(17, 16) | GEN_MASK(13, 12) |
			  GEN_MASK(11, 10) | GEN_MASK(8, 7) | GEN_MASK(4, 3) | BIT(2),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x085C,
		.name   = "MEDIA1_CRG_0x085C [21:19][17:16][13:12][11:10][8:7][4:3][2]",
		.mask   = BIT(19) | GEN_MASK(17, 16) | GEN_MASK(13, 12) |
			  GEN_MASK(11, 10) | GEN_MASK(8, 7) | GEN_MASK(4, 3) | BIT(2),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0888,
		.name   = "MEDIA1_CRG_0x0888 [31][29:28][25][23:22][10:9][7:6]",
		.mask   = BIT(31) | GEN_MASK(29, 28) | BIT(25) |
			  GEN_MASK(23, 22) | GEN_MASK(10, 9) | GEN_MASK(7, 6),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0898,
		.name   = "MEDIA1_CRG_0x0898 [29:28][24:23][20:17]",
		.mask   = GEN_MASK(29, 28) | GEN_MASK(24, 23) | GEN_MASK(20, 17),
	}, {
		.hw_blk = &g_media1_crg_hw,
		.offset = 0x0914,
		.name   = "MEDIA1_CRG_0x0914 [9:8]",
		.mask   = GEN_MASK(9, 8),
	},
	/* MEDIA1_CTRL: bus/interface status (extended vs P0) */
	{
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x0004,
		.name   = "MEDIA1_CTRL_0x0004 [12:11][4][3:2]",
		.mask   = GEN_MASK(12, 11) | BIT(4) | GEN_MASK(3, 2),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x11BC,
		.name   = "MEDIA1_CTRL_0x11BC [12:10]",
		.mask   = GEN_MASK(12, 10),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x11C8,
		.name   = "MEDIA1_CTRL_0x11C8 [1]",
		.mask   = BIT(1),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x1014,
		.name   = "MEDIA1_CTRL_0x1014 [12:10]",
		.mask   = GEN_MASK(12, 10),
	}, {
		.hw_blk = &g_media1_ctrl_hw,
		.offset = 0x1020,
		.name   = "MEDIA1_CTRL_0x1020 [1]",
		.mask   = BIT(1),
	},
	/* PERI_CRG: peripheral clock/reset status (extended vs P0) */
	{
		.hw_blk = &g_peri_crg_hw,
		.offset = 0x0038,
		.name   = "PERI_CRG_0x0038 [25:24][0]",
		.mask   = GEN_MASK(25, 24) | BIT(0),
	}, {
		.hw_blk = &g_peri_crg_hw,
		.offset = 0x003C,
		.name   = "PERI_CRG_0x003C [0]",
		.mask   = BIT(0),
	},
	/* DPU_SYS_TOP: system top debug/clock status */
	{
		.hw_blk = &g_dpu_hw,
		.offset = DPU_SYS_TOP_ADDR + 0x0150,
		.name   = "DPU_SYS_TOP_0x0150 [30][28][26:24][22:20][18:16][13:0]",
		.mask   = BIT(30) | BIT(28) | GEN_MASK(26, 24) | GEN_MASK(22, 20) |
			  GEN_MASK(18, 16) | GEN_MASK(13, 0),
	}, {
		.hw_blk = &g_dpu_hw,
		.offset = DPU_SYS_TOP_ADDR + 0x0160,
		.name   = "DPU_SYS_TOP_0x0160 [27][25][23][21][19][17][14][12:11][9:3][1:0]",
		.mask   = BIT(27) | BIT(25) | BIT(23) | BIT(21) | BIT(19) | BIT(17) |
			  BIT(14) | GEN_MASK(12, 11) | GEN_MASK(9, 3) | GEN_MASK(1, 0),
	},
};

static const struct dpu_hw_init_check_item dvfs_check_table[] = {
	{
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2028,
		.name   = "DPU_DVFS_0x2028",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x202C,
		.name   = "DPU_DVFS_0x202c",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2030,
		.name   = "DPU_DVFS_0x2030",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2034,
		.name   = "DPU_DVFS_0x2034",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2038,
		.name   = "DPU_DVFS_0x2038",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x203C,
		.name   = "DPU_DVFS_0x203C",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2040,
		.name   = "DPU_DVFS_0x2040",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2044,
		.name   = "DPU_DVFS_0x2044",
		.mask   = GEN_MASK(31, 0),
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x2048,
		.name   = "DPU_DVFS_0x2048",
		.mask   = GEN_MASK(31, 0),
	},
	/* 0x1028-0x105c: RO status/report registers, dump only (mask=0) */
	{
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1028,
		.name   = "DPU_DVFS_0x1028",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x102c,
		.name   = "DPU_DVFS_0x102c",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1030,
		.name   = "DPU_DVFS_0x1030",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1034,
		.name   = "DPU_DVFS_0x1034",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1038,
		.name   = "DPU_DVFS_0x1038",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x103c,
		.name   = "DPU_DVFS_0x103c",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1040,
		.name   = "DPU_DVFS_0x1040",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1044,
		.name   = "DPU_DVFS_0x1044",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1048,
		.name   = "DPU_DVFS_0x1048",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x104c,
		.name   = "DPU_DVFS_0x104c",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1050,
		.name   = "DPU_DVFS_0x1050",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1054,
		.name   = "DPU_DVFS_0x1054",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x1058,
		.name   = "DPU_DVFS_0x1058",
		.mask   = 0,
	}, {
		.hw_blk = &g_dpu_dvfs_hw,
		.offset = 0x105c,
		.name   = "DPU_DVFS_0x105c",
		.mask   = 0,
	},
};

void check_dpu_sys_top_hw_version(const char *stage, bool ub_autogt_done)
{
	uint32_t val;
	uint32_t golden;

	val = DPU_REG_READ_BARE_NO_LOG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x0040);
	if (val != DPU_HW_VERSION_VALUE) {
		DPU_WARN("%s DPU_SYS_TOP 0x0040 mismatch: val=0x%08X expected=0x%08X\n",
			 stage, val, DPU_HW_VERSION_VALUE);
	}

	val = DPU_REG_READ_BARE_NO_LOG(&g_dpu_hw, UB_AA_DISP0_PDS_WRAP_ADDR + 0x0);
	golden = ub_autogt_done ? 0 : 0x00ffffff;
	if (val != golden) {
		DPU_WARN("%s UB_AA_DISP0_PDS_WRAP 0x0 mismatch: val=0x%08X expected=0x%08X\n",
			 stage, val, golden);
	}
}

static bool dpu_init_check_registers(const struct dpu_hw_init_check_item *table,
		int count, const char *stage)
{
	int i;
	uint32_t val;
	bool pass = true;

	for (i = 0; i < count; i++) {
		val = DPU_REG_READ_BARE_NO_LOG(table[i].hw_blk, table[i].offset);
		if ((val & table[i].mask) != table[i].mask) {
			DPU_WARN("%s check FAIL: [%s] off=0x%04X val=0x%08X expected=0x%08X missing=0x%08X\n",
				  stage, table[i].name, table[i].offset, val,
				  table[i].mask, (val & table[i].mask) ^ table[i].mask);
			pass = false;
		}
	}

	return pass;
}

static void dpu_init_dump_all_registers(const struct dpu_hw_init_check_item *table, int count)
{
	int i;
	uint32_t val;

	DPU_INFO("=== DPU init check: register dump begin ===\n");
	for (i = 0; i < count; i++) {
		val = DPU_REG_READ_BARE_NO_LOG(table[i].hw_blk, table[i].offset);
		DPU_INFO("  [%s] off=0x%04X val=0x%08X\n",
			  table[i].name, table[i].offset, val);
	}
	DPU_INFO("=== DPU init check: register dump end ===\n");
}

#define P0_CHECK_COUNT (sizeof(p0_check_table) / sizeof(p0_check_table[0]))
#define P1_CHECK_COUNT (sizeof(p1_check_table) / sizeof(p1_check_table[0]))
#define DVFS_CHECK_COUNT (sizeof(dvfs_check_table) / sizeof(dvfs_check_table[0]))

void dpu_hw_auto_cg_reset(uint32_t part_id)
{
	dpu_hw_auto_cg_disable(part_id);
}

static void dpu_p0_auto_cg_config(bool enable)
{
	if (enable) {
		/* shut_down_p0_dbg_clk */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x160, 0x0, 0x5555a404);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x130, 0x0, 0xc0000);
		/* enable_p0_all_poweron_module_core_hw_clk_auto_gating */
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x104, 0x000003FF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x108, 0x000003FF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x114, 0x0000000F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x118, 0x00001FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x124, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x128, 0x0000003F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x12C, 0x00000001);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x130, 0x63fcff, 0x63fcff);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x0, 0xff);
	} else {
		/* disable_p0_all_powerdown_module_cfg_hw_clk_auto_gating */
		DPU_REG_WRITE_BARE(&g_media1_crg_hw, 0x910, ((0x1 << 1) | (0x00000002 << 16)));
	}
}

static void dpu_p1_auto_cg_config(bool enable)
{
	if (enable) {
		/* shut_down_p1_dbg_clk */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x164, 0x0, 0xc0c);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x134, 0x0, 0x01000000);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x134, 0x0, 0x190000);
		/* enable_p1_all_poweron_module_core_hw_clk_auto_gating */
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x104, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x108, 0x0000003F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x10C, 0x0000003F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x114, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x118, 0x01FFFFFF);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x134, 0x600ffff, 0x600ffff);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1C4, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1CC, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1D4, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1DC, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1E4, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1EC, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x104, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x108, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x114, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x118, 0x00001FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x130, 0x0000010F);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x134, 0x66f800, 0x66f800);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x13C, 0x4FFF003F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x1C4, 0x0FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x1CC, 0x0000FFFF);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x0, 0x770000);
		/* enable_p1_all_poweron_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x3, 0x3);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x100, 0x0000003F);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x134, 0xff0000, 0xff0000);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1C0, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1C8, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1D0, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1D8, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1E0, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H0_TOP_ADDR + 0x1E8, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x100, 0x0000007F);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x134, 0x7ff, 0x7ff);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x138, 0x0000001F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x1C0, 0x0001FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P1H1_TOP_ADDR + 0x1C8, 0x0000000F);
	} else {
		/* disable_p1_all_powerdown_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x0, 0x3);
		/* disable_p1_all_powerdown_module_core_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x770000, 0x770000);
	}
}

static void dpu_p2_auto_cg_config(bool enable)
{
	if (enable) {
		/* shut_down_p2_dbg_clk */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x164, 0x0, 0xc0000);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x134, 0x0, 0x01000000);
		/* enable_p2_all_poweron_module_core_hw_clk_auto_gating */
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x104, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x108, 0x0000000F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x10C, 0x0000000F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x114, 0x00000001);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x118, 0x0003FFFF);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x134, 0x600ffff, 0x600ffff);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1C4, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1CC, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1D4, 0x0007FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1DC, 0x0007FFFF);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x0, 0x7000000);
		/* enable_p2_all_poweron_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x4, 0x00000004);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x100, 0x0000000F);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x134, 0xcf0000, 0xcf0000);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1C0, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1C8, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1D0, 0x00000FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P2_TOP_ADDR + 0x1D8, 0x00000FFF);
	} else {
		/* disable_p2_all_powerdown_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x0, 0x00000004);
		/* disable_p2_all_powerdown_module_core_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x7000000, 0x7000000);
	}
}

static void dpu_p3_auto_cg_config(bool enable)
{
	if (enable) {
		/* shut_down_p3_dbg_clk */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x164, 0x0, 0x04000000);
		/* enable_p3_all_poweron_module_core_hw_clk_auto_gating */
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x108, 0x000FFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x10C, 0x0000001F);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x130, 0x000000FF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x13C, 0x7FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1C4, 0x0FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1CC, 0x0FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1D4, 0x0FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1DC, 0x0FFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1E4, 0x0FFFFFFF);
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x0, 0x50000000);
		/* enable_p3_all_poweron_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x8, 0x00000008);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x100, 0x00003FFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x138, 0x01FFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1C0, 0x0001FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1C8, 0x0001FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1D0, 0x0001FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1D8, 0x0001FFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_P3_TOP_ADDR + 0x1E0, 0x0001FFFF);
	} else {
		/* disable_p3_all_powerdown_module_cfg_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x140, 0x0, 0x00000008);
		/* disable_p3_all_powerdown_module_core_hw_clk_auto_gating */
		WRITE_AFTER_READ_REG(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x158, 0x50000000, 0x50000000);
	}
}

void dpu_hw_auto_cg_disable(uint32_t part_id)
{
	switch (part_id) {
	case DPU_PARTITION_0:
		dpu_p0_auto_cg_config(false);
		break;
	case DPU_PARTITION_1:
		dpu_p1_auto_cg_config(false);
		break;
	case DPU_PARTITION_2:
		dpu_p2_auto_cg_config(false);
		break;
	case DPU_PARTITION_3:
		dpu_p3_auto_cg_config(false);
		break;
	default:
		PERF_ERROR("invalid partition id:%u\n", part_id);
		break;
	}
}

void dpu_hw_auto_cg_enable(uint32_t part_id)
{
	switch (part_id) {
	case DPU_PARTITION_0:
		dpu_p0_auto_cg_config(true);
		break;
	case DPU_PARTITION_1:
		dpu_p1_auto_cg_config(true);
		break;
	case DPU_PARTITION_2:
		dpu_p2_auto_cg_config(true);
		break;
	case DPU_PARTITION_3:
		dpu_p3_auto_cg_config(true);
		break;
	default:
		PERF_ERROR("invalid partition id:%u\n", part_id);
		break;
	}
}

static void dpu_hw_top_core_clk_auto_cg_cfg(bool enable)
{
	uint32_t value;
	uint32_t mask;

	/*
	 * CLKGT3_SET (W1S):
	 *     0: gt close
	 *     1: gt open (default)
	 * [19]: gt_clk_dpu_core_p0_axi
	 * [18]: gt_clk_dpu_core_p2_axi
	 * [17]: gt_clk_dpu_core_p1h1_axi
	 * [16]: gt_clk_dpu_core_p1h0_axi
	 * [15]: gt_clk_dpu_core_p3
	 * [14]: gt_clk_dpu_core_p2
	 * [13]: gt_clk_dpu_core_p1h1
	 * [12]: gt_clk_dpu_core_p1h0
	 * [11]: gt_clk_dpu_core_p0
	 */
	value = BIT(19) | BIT(18) | BIT(17) | BIT(16) | BIT(15) |
			BIT(14) | BIT(13) | BIT(12) | BIT(11);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, CLK_GT3_SET, value);

	/*
	 * M1_DPU_BYPASS_0 (BMRW):
	 *     0: not bypass
	 *     1: bypass (default)
	 * [14]: autogt_dpu_core_p2_axi_bypass
	 * [13]: autogt_dpu_core_p1h1_axi_bypass
	 * [12]: autogt_dpu_core_p1h0_axi_bypass
	 * [11]: autogt_dpu_core_p0_axi_bypass
	 * [10]: autogt_dpu_core_p3_bypass
	 * [9]: autogt_dpu_core_p2_bypass
	 * [8]: autogt_dpu_core_p1h1_bypass
	 * [7]: autogt_dpu_core_p1h0_bypass
	 * [6]: autogt_dpu_core_p0_bypass
	 */
	if (enable)
		value = 0;
	else
		value = BIT(14) | BIT(13) | BIT(12) | BIT(11) | BIT(10) |
				BIT(9) | BIT(8) | BIT(7)| BIT(6);

	mask = (BIT(14) | BIT(13) | BIT(12) | BIT(11) | BIT(10) |
			BIT(9) | BIT(8) | BIT(7)| BIT(6)) << 16;
	value |= mask;
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, M1_DPU_BYPASS_0, value);
}

static void dpu_hw_top_cfg_clk_auto_cg_cfg(bool enable)
{
	uint32_t value;
	uint32_t mask;

	/*
	 * CLKGT3_SET (W1S):
	 *     0: gt close
	 *     1: gt open (default)
	 * [10]: gt_clk_dpu_cfg_p0_axi
	 * [9]: gt_clk_dpu_cfg_p2_axi
	 * [8]: gt_clk_dpu_cfg_p1h1_axi
	 * [7]: gt_clk_dpu_cfg_p1h0_axi
	 * [6]: gt_clk_dpu_cfg_p3
	 * [5]: gt_clk_dpu_cfg_p2
	 * [4]: gt_clk_dpu_cfg_p1h1
	 * [3]: gt_clk_dpu_cfg_p1h0
	 * [2]: gt_clk_dpu_cfg_p0
	 */
	value = BIT(10) | BIT(9) | BIT(8) | BIT(7) | BIT(6) |
			BIT(5) | BIT(4) | BIT(3) | BIT(2);
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, CLK_GT3_SET, value);

	/*
	 * M1_DPU_BYPASS_0 (BMRW):
	 *     0: not bypass
	 *     1: bypass (default)
	 * [15]: autogt_dpu_cfg_p0_bypass
	 */
	if (enable)
		value = 0;
	else
		value = BIT(15);

	mask = BIT(15) << 16;
	value |= mask;
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, M1_DPU_BYPASS_0, value);

	/*
	 * M1_DPU_BYPASS_1 (BMRW):
	 *     0: not bypass
	 *     1: bypass (default)
	 * [7]: autogt_dpu_cfg_p2_axi_bypass
	 * [6]: autogt_dpu_cfg_p1h1_axi_bypass
	 * [5]: autogt_dpu_cfg_p1h0_axi_bypass
	 * [4]: autogt_dpu_cfg_p0_axi_bypass
	 * [3]: autogt_dpu_cfg_p3_bypass (prohibit)
	 * [2]: autogt_dpu_cfg_p2_bypass
	 * [1]: autogt_dpu_cfg_p1h1_bypass (prohibit)
	 * [0]: autogt_dpu_cfg_p1h0_bypass
	 */
	if (enable)
		value = 0;
	else
		value = BIT(7) | BIT(6) | BIT(5) | BIT(4) |
				BIT(2) | BIT(0);

	mask = (BIT(7) | BIT(6) | BIT(5) | BIT(4) |
			BIT(2) | BIT(0)) << 16;
	value |= mask;
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, M1_DPU_BYPASS_1, value);
}

void dpu_hw_top_clk_auto_cg_cfg(uint32_t op)
{
	if (op == ENABLE_AUTO_CG) {
		dpu_hw_top_core_clk_auto_cg_cfg(true);
		dpu_hw_top_cfg_clk_auto_cg_cfg(true);
	} else if (op == DISABLE_AUTO_CG) {
		dpu_hw_top_core_clk_auto_cg_cfg(false);
		dpu_hw_top_cfg_clk_auto_cg_cfg(false);
	} else {
		PERF_ERROR("invalid auto cg op:%u\n", op);
	}
}

void dpu_hw_tmg_mclk_auto_cg_dump(void)
{

}

static void dpu_ub_auto_gt_config(bool autogt_enable)
{
	if (autogt_enable) {
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_AA_DISP0_PDS_WRAP_ADDR + 0x0, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_AA_DISP1_PDS_WRAP_ADDR + 0x0, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x4, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x1240, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x1244, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x4, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x1240, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x1244, 0x00000000);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DISP_CUB_CTRL_ADDR + 0x60, 0x00000000);
	} else {
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_AA_DISP0_PDS_WRAP_ADDR + 0x0, 0xFFFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_AA_DISP1_PDS_WRAP_ADDR + 0x0, 0xFFFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x4, 0xFFFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x1240, 0xFFF00FCF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_0_WRAP_ADDR + 0x1244, 0xFFF00FCF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x4, 0xFFFFFFFF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x1240, 0xFFF00FCF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				UB_PAXC_DISP_1_WRAP_ADDR + 0x1244, 0xFFF00FCF);
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DISP_CUB_CTRL_ADDR + 0x60, 0xFFFFFFFF);
	}
}

static void dpu_p0_lpctrl_reg_init(void)
{
	/* DPU_DVFS_TIMER */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x10000 + 0x44, 0x00000333);
	/* DDR_DVFS_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x10000 + 0x60, 0x00000001);
}

static void dpu_p0_qos_reg_init(void)
{
	/* URGENT QOS REMAP */
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0x240, 0x55550000);
}

static void dpu_p0_obuf_reg_init(void)
{
	/* OBUF0_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0x44, 0x00000001);
	/* OBUF1_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0x84, 0x00000001);
	/* OBUF2_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0xc4, 0x00000001);
	/* OBUF3_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0x104, 0x00000001);
	/* OBUF4_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0x144, 0x00000001);
	/* OBUF5_URGENT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x88000 + 0x184, 0x00000001);
}

static void dpu_p1_dsc_wdma_reg_init(void)
{
	/* AXI_CFG_0 */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0xc04800 + 0x40, 0x00050f1f);
}

static void dpu_lbus_timeout_disable(void)
{
	/* LBUS_TIMEOUT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0xE0, 0x2);
}

static void dpu_lbus_timeout_config(void)
{
	/* LBUS_TIMEOUT_EN */
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_ADDR + 0xE0, 0x102);
}

static void dpu_p0_dsc_rdma_tpc_config(void)
{
	/* dsc rd top tpc */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x81000 + 0x2c, 0x77777755);
}

static void dpu_p0_hw_init(struct dpu_hw_init_cfg *cfg)
{
	bool enable_auto_cg = cfg->auto_cg_cfg == ENABLE_AUTO_CG ? true : false;

	check_dpu_sys_top_hw_version("P0-0", false);

	/* dpu UB auto gate on */
	dpu_ub_auto_gt_config(true);

	dpu_p0_auto_cg_config(enable_auto_cg);

	check_dpu_sys_top_hw_version("P0-1", true);

	/* set lbus_timeout_en to 0 */
	dpu_lbus_timeout_config();

	check_dpu_sys_top_hw_version("P0-2", true);

	/* reg init */
	dpu_p0_lpctrl_reg_init();
	dpu_p0_qos_reg_init();
	dpu_p0_obuf_reg_init();

	check_dpu_sys_top_hw_version("P0-3", true);
	dpu_p0_dsc_rdma_tpc_config();

	/* P0 init check: verify expected bit states after P0 init */
	if (!dpu_init_check_registers(p0_check_table, P0_CHECK_COUNT, "P0")) {
		dpu_init_dump_all_registers(p0_check_table, P0_CHECK_COUNT);
		dpu_init_dump_all_registers(dvfs_check_table, DVFS_CHECK_COUNT);
	}
}

static void dpu_p1h0_rdma_tpc_config(void)
{
	/* rdma top p1h0 tpc */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x401000 + 0x2c, 0x77777755);
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x401800 + 0x2c, 0x77777755);
}

static void dpu_p1_hw_init(struct dpu_hw_init_cfg *cfg)
{
	bool enable_auto_cg = cfg->auto_cg_cfg == ENABLE_AUTO_CG ? true : false;

	/* P1 init check: verify expected bit states before P1 init */
	if (!dpu_init_check_registers(p1_check_table, P1_CHECK_COUNT, "P1")) {
		dpu_init_dump_all_registers(p1_check_table, P1_CHECK_COUNT);
		dpu_init_dump_all_registers(dvfs_check_table, DVFS_CHECK_COUNT);
	}
	check_dpu_sys_top_hw_version("P1-0", true);

	dpu_p1_auto_cg_config(enable_auto_cg);

	dpu_p1_dsc_wdma_reg_init();
	check_dpu_sys_top_hw_version("P1-1", true);
	dpu_p1h0_rdma_tpc_config();

	dpu_lbus_timeout_disable();
}

static void dpu_p2_rdma_tpc_config(void)
{
	/* rdma top p2 */
	DPU_REG_WRITE_BARE(&g_dpu_hw, 0x601000 + 0x2c, 0x77777755);
}

static void dpu_p2_hw_init(struct dpu_hw_init_cfg *cfg)
{
	bool enable_auto_cg = cfg->auto_cg_cfg == ENABLE_AUTO_CG ? true : false;

	check_dpu_sys_top_hw_version("P2-0", true);

	dpu_p2_auto_cg_config(enable_auto_cg);

	check_dpu_sys_top_hw_version("P2-1", true);

	dpu_p2_rdma_tpc_config();
}

static void dpu_p3_hw_init(struct dpu_hw_init_cfg *cfg)
{
	bool enable_auto_cg = cfg->auto_cg_cfg == ENABLE_AUTO_CG ? true : false;

	check_dpu_sys_top_hw_version("P3-0", true);

	dpu_p3_auto_cg_config(enable_auto_cg);

	check_dpu_sys_top_hw_version("P3-1", true);
}

void dpu_hw_do_hw_init(uint32_t part_id, struct dpu_hw_init_cfg *cfg)
{
	if (!cfg) {
		PERF_ERROR("invalid params\n");
		return;
	}

	switch (part_id) {
	case DPU_PARTITION_0:
		dpu_p0_hw_init(cfg);
		break;
	case DPU_PARTITION_1:
		dpu_p1_hw_init(cfg);
		break;
	case DPU_PARTITION_2:
		dpu_p2_hw_init(cfg);
		break;
	case DPU_PARTITION_3:
		dpu_p3_hw_init(cfg);
		break;
	default:
		PERF_ERROR("invalid partition id:%u\n", part_id);
		break;
	}
}
