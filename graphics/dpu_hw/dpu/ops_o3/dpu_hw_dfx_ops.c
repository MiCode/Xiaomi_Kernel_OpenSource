// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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
#include <linux/ktime.h>
#include <linux/vmalloc.h>

#include "dpu_hw_dfx_ops.h"
#include "dpu_int.h"
#include "dpu_sys_top.h"
#include "mm_tc.h"
#include "dpu_platform_reg_info.h"
#include "dpu_hw_reg_dump_ranges.h"
#include "dpu_addr_map.h"


#define DUMP_REG_BUF_SIZE 128

/* Status registers snapshot array - add actual registers as needed */
static struct dpu_reg_snapshot g_dfx_snapshot[] = {
	{ .hw_blk = &g_dpu_hw, .offset = 0x404274 },  /* rdma0 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x444274 },  /* rdma1 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x484274 },  /* rdma2 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x4c4274 },  /* rdma3 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x504274 },  /* rdma4 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x544274 },  /* rdma5 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x604274 },  /* rdma6 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x644274 },  /* rdma7 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x684274 },  /* rdma8 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0x6c4274 },  /* rdma9 dbg3 */
	{ .hw_blk = &g_dpu_hw, .offset = 0xC300 },    /* dpu smmu intr all */
	{ .hw_blk = &g_dpu_hw, .offset = 0xC304 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC308 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC30C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC310 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC314 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC318 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC31C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC320 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC324 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC32C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC328 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC330 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC334 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC338 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC33C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC340 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC344 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC348 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC34C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC350 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC354 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC358 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC35C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC360 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC364 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC368 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC36C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC370 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC374 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC378 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC37C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC380 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC384 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC388 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC38C },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC390 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC394 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC398 },
	{ .hw_blk = &g_dpu_hw, .offset = 0xC39C },
	{ .hw_blk = &g_pctrl_hw, .offset = 0x1358 },  /* noc intr raw */
	{ .hw_blk = &g_pctrl_hw, .offset = 0x1398 },  /* ub intr raw */
};

struct reg_range {
	uint32_t start;
	uint32_t end;
};

static const struct reg_range tc_reg_ranges[] = {
	{0xd0000300, 0xd0000354},
	{0xd0580304, 0xd0580308},
	{0xd0c28304, 0xd0c28308},
	{0xd0700304, 0xd0700308},
	{0xd0b40304, 0xd0b40308},
	{0xd0014000, 0xd00140c8},
};
#define RANGE_COUNT ARRAY_SIZE(tc_reg_ranges)
#define GET_OFFSET(addr) ((addr) - DPU_BASE_ADDR)

static void __maybe_unused dpu_hw_dfx_tc_cfg(struct file *cfg_f)
{
	DPU_DEBUG("STUB");
}

void dpu_hw_dfx_irq_enable(bool enable)
{
	uint32_t value;

	/* unmask below irq:
	 * [0] trigger
	 * [1] sram_full
	 * [6] timeout
	 */
	if (enable)
		value = ~0x43;
	else
		value = 0xFF;

	DPU_DEBUG("tc wr mask value = 0x%x", value);
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_MASK, value);
}

void dpu_hw_dfx_irq_clear(uint32_t value)
{
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_RAW, value);
}

uint32_t dpu_hw_dfx_irq_dump(void)
{
	return DPU_REG_READ_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_RAW);
}

uint32_t dpu_hw_dfx_irq_status(void)
{
	return DPU_REG_READ_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_STATUS);
}

/* Write registers/values case by case depending on the scenario */
void dpu_hw_dfx_tc_waveform_complete(uint32_t offset,
		uint32_t value, uint32_t cnt)
{
	DPU_DEBUG("+\n");

	for (int i = 0; i < cnt; i++) {
		DPU_REG_WRITE_BARE(&g_dpu_hw, offset, value);
		udelay(1);

		DPU_REG_WRITE_BARE(&g_dpu_hw, offset, 0x0);
		udelay(1);
	}

	DPU_DEBUG("-\n");
}

void dpu_hw_dfx_tc_enable(bool enable)
{
	uint32_t int_val;
	DPU_DEBUG("+\n");

	if (enable) {
		int_val = DPU_REG_READ_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_RAW);
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_INTR_INT_RAW, int_val);
	}

	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_DFX_TC_BASE + MM_TC_128_TC_EN, enable);

	if (enable) {
		DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_SYS_TOP_TC_CLEAR_CFG, 0x1);
		udelay(10);
	}

	/* TODO ASIC: close mm_tc clk */

	DPU_DEBUG("-\n");
}

void dpu_hw_dfx_snapshot_capture(struct dpu_reg_snapshot **snapshot, u32 *count)
{
	u32 i;

	for (i = 0; i < ARRAY_SIZE(g_dfx_snapshot); i++)
		g_dfx_snapshot[i].value = DPU_REG_READ_BARE_NO_LOG(
				g_dfx_snapshot[i].hw_blk,
				g_dfx_snapshot[i].offset);

	*snapshot = g_dfx_snapshot;
	*count = ARRAY_SIZE(g_dfx_snapshot);
}
