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

#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_log.h"

static void cmdlist_ch_group_sel(struct cmdlist_base *cmdlist, uint8_t ch_id)
{
	u32 offset;
	u32 val;
	static u8 i = 0;

	DPU_CMDLIST_DEBUG("cmdlist->channel_count = %d, ch_id = %d, select group%d\n",
			cmdlist->channel_count, ch_id, i);

	offset = cmdlist->cmdlist_offset + DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0 + (ch_id << 2);
	val = cmdlist_inp32(cmdlist, offset);
	val = MERGE_MASK_BITS(val, i,
			DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0_CMDLIST_CH0_GROUP_SEL_SHIFT,
			DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0_CMDLIST_CH0_GROUP_SEL_MASK);
	cmdlist_outp32(cmdlist, offset, val);

	i = !i;
}

void cmdlist_first_addr_setup(struct cmdlist_base *cmdlist, uint8_t ch_id, uint64_t phy_addr)
{
	uint32_t addr;

	addr = (uint32_t)phy_addr & ~0xf;
	cmdlist_outp32(cmdlist, cmdlist->cmdlist_offset +
			CMDLIST_CH_START_ADDRL_OFFSET + (ch_id << 2), addr);

	addr = (uint32_t)(phy_addr >> 32);
	cmdlist_outp32(cmdlist, cmdlist->cmdlist_offset +
			CMDLIST_CH_START_ADDRH_OFFSET + (ch_id << 2), addr);

	DPU_CMDLIST_DEBUG("ch: %d 0x%llx\n", ch_id, phy_addr);

	if (cmdlist->channel_count > 1)
		cmdlist_ch_group_sel(cmdlist, ch_id);
}

void cmdlist_first_layer_y_setup(struct cmdlist_base *cmdlist, uint8_t ch_id, uint16_t y)
{
	uint32_t offset;
	uint32_t val;

	offset = cmdlist->cmdlist_offset + CMDLIST_CH_Y_FIRST_OFFSET + (ch_id << 2);

	val = cmdlist_inp32(cmdlist, offset);
	val = MERGE_MASK_BITS(val, y, CMDLIST_CH_Y_FIRST_SHIFT, CMDLIST_CH_Y_FIRST_MASK);
	cmdlist_outp32(cmdlist, offset, val);

	DPU_CMDLIST_DEBUG("ch: %d, y: %d\n", ch_id, y);
}

void cmdlist_config_enable(struct cmdlist_base *cmdlist, uint8_t ch_id, bool enable)
{
	if (!cmdlist) {
		DPU_ERROR("cmdlist base is null, ch: %d, enable: %d\n", ch_id, enable);
		return;
	}
	DPU_CMDLIST_DEBUG("ch: %d, enable: %d, cmdlist->ctl_top_offset = 0x%x\n",
			ch_id, enable, cmdlist->ctl_top_offset);

	if (ch_id < 10)
		cmdlist_outp32(cmdlist, cmdlist->ctl_top_offset + DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN0 +
				(ch_id << 2), enable ? 3 : 0);
	else
		cmdlist_outp32(cmdlist, cmdlist->ctl_top_offset + DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0 +
				((ch_id - 10) << 2), enable ? 3 : 0);
}


void cmdlist_outp32(struct cmdlist_base *cmdlist, uint32_t offset, uint32_t val)
{
	platform_writel(val, cmdlist->dpu_base + offset);
	DPU_REG_DEBUG("[W] offset: 0x%08x, val: 0x%08x\n", offset, val);
}

uint32_t cmdlist_inp32(struct cmdlist_base *cmdlist, uint32_t offset)
{
	return platform_readl(cmdlist->dpu_base + offset);
}

/* O3 cmdlist qos use default value */
void cmdlist_qos_config(struct cmdlist_base *cmdlist, uint8_t ch_id, uint32_t qos)
{
}

void cmdlist_dbg_enable(struct cmdlist_base *cmdlist, bool enable)
{
}

void cmdlist_dbg_clear(struct cmdlist_base *cmdlist)
{
}

uint32_t cmdlist_dbg_save(struct cmdlist_base *cmdlist)
{
	return 0;
}
