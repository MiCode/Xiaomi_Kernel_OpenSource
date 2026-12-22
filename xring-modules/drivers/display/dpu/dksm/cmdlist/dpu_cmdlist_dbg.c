// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#include <linux/mm.h>
#include "dpu_cmdlist_dbg.h"
#include "dpu_cmdlist_priv.h"
#include "dpu_cmdlist_node.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_log.h"
#include "dksm_mem_pool.h"

static u8 g_cmdlist_dump_frame_cnt_normal;
static u8 g_cmdlist_has_dump_cnt_normal;

void dpu_cmdlist_dbg_enable(bool enable)
{
	struct cmdlist_base *cmdlist;

	cmdlist = get_cmdlist_instance(CMDLIST_TOP_DPU);
	if (!cmdlist->initialized)
		return;

	cmdlist_dbg_enable(cmdlist, enable);
}

void dpu_cmdlist_dbg_clear(void)
{
	struct cmdlist_base *cmdlist;

	cmdlist = get_cmdlist_instance(CMDLIST_TOP_DPU);
	if (!cmdlist) {
		DPU_CMDLIST_ERROR("cmdlist not enable or cmdlist is null!\n");
		return;
	}

	if (!cmdlist->initialized)
		return;

	cmdlist_dbg_clear(cmdlist);
}

uint32_t dpu_cmdlist_dbg_save(void)
{
	struct cmdlist_base *cmdlist;

	cmdlist = get_cmdlist_instance(CMDLIST_TOP_DPU);
	if (!cmdlist) {
		DPU_CMDLIST_ERROR("cmdlist not enable or cmdlist is null!\n");
		return -1;
	}

	if (!cmdlist->initialized)
		return 0;

	return cmdlist_dbg_save(cmdlist);
}

int dpu_cmdlist_frame_dump_to_file(s64 frame_id, u64 frame_no,
		unsigned int pipe_id, enum dpu_hw_cfg_dump_type type)
{
	return -EPERM;
}

void dpu_cmdlist_frame_set_dump_cnt(u8 cnt)
{
	g_cmdlist_dump_frame_cnt_normal = cnt;
	g_cmdlist_has_dump_cnt_normal = 0;
}

void parse_cmdlist_dbg_irq_status(u32 value)
{
	char s[128];
	int i;

	DPU_INFO("cmdlist_ch_clr_timeout_int_raw is 0x%x", value);

	for (i = 0; i < 13; i++) {
		if (value & BIT(i + 16))
			DPU_DFX_INFO("cmdlist ch", i, s, "clear timeout\n");
	}
}
