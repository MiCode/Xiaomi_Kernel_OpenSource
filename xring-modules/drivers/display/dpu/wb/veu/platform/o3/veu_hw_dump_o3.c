// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include "dpu_hw_common.h"
#include "veu_wb_core.h"
#include "wb_log.h"
#include "veu_hw_config.h"
#include "veu_hw_base_addr_o3.h"
#include "dpu_osal.h"
#include "hw_reg/veu_reg_common.h"
#include "config/veu_defs_common.h"

#define VEU_RDMA_TOP_MAX_DUMP_CNT 25
#define VEU_INT_MAX_DUMP_CNT 10
#define VEU_RTBU_ERR 0x2
#define VEU_WTBU_ERR 0x20

static void __maybe_unused veu_dump_reg(struct veu_data *priv)
{
	uint32_t value;
	int i;

	#define VEU_SCENE_CTL_MAX_DUMP_REG 0x250
	#define VEU_RDMA_PATH_MAX_DUMP_REG 0x100
	#define VEU_MMU_TOP_MAX_DUMP_REG 0x100
	#define VEU_WB_CORE_MAX_DUMP_REG 0xb0
	#define VEU_PIPE_TOP_MAX_DUMP_REG 0xe8

	const uint32_t scene_base = VEU_REG_SCENE_CTL(&veu_reg_o3) + 0x40;
	const uint32_t rdma_path_base = VEU_REG_RDMA_TOP(&veu_reg_o3) + 0x40;
	const uint32_t mmu_base = VEU_REG_MMU_TOP(&veu_reg_o3) + 0x40;
	const uint32_t wb_core_base = VEU_REG_WB_CORE(&veu_reg_o3);
	const uint32_t pipe_base = VEU_REG_PIPE_TOP(&veu_reg_o3);

	for (i = 0; i < VEU_SCENE_CTL_MAX_DUMP_REG; i += 4) {
		value = wb_inp32(priv, scene_base + i);
		WB_INFO("[ctl&cmdlist] 0x%x value: 0x%x", scene_base + i, value);
	}

	for (i = 0; i < VEU_RDMA_PATH_MAX_DUMP_REG; i += 4) {
		value = wb_inp32(priv, rdma_path_base + i);
		WB_INFO("[rdma_path] 0x%x value: 0x%x", rdma_path_base + i, value);
	}

	for (i = 0; i < VEU_MMU_TOP_MAX_DUMP_REG; i += 4) {
		value = wb_inp32(priv, mmu_base + i);
		WB_INFO("[mmu&tbu] 0x%x value: 0x%x", mmu_base + i, value);
	}

	for (i = 0; i < VEU_WB_CORE_MAX_DUMP_REG; i += 4) {
		value = wb_inp32(priv, wb_core_base + i);
		WB_INFO("[wb_core] 0x%x value: 0x%x", wb_core_base + i, value);
	}

	for (i = 0; i < VEU_PIPE_TOP_MAX_DUMP_REG; i += 4) {
		value = wb_inp32(priv, pipe_base + i);
		WB_INFO("[veu_pipe] 0x%x value: 0x%x", pipe_base + i, value);
	}
}

void veu_debug_regs_dump(struct veu_data *priv)
{
	int i;
	uint32_t value;
	uint32_t node_cnt;
	uint32_t addrl, addrh;

	const uint32_t cmdlist_base = VEU_REG_CMDLIST(&veu_reg_o3);
	const uint32_t rdma_top_base = VEU_REG_RDMA_TOP(&veu_reg_o3);
	const uint32_t rdma_path_base = VEU_REG_RDMA_TOP(&veu_reg_o3) + (RDMA_PATH - RDMA_TOP);
	const uint32_t ctl_top_base = VEU_REG_CTL_TOP(&veu_reg_o3);
	const uint32_t int_base = VEU_REG_INT(&veu_reg_o3);
	const uint32_t wb_core_base = VEU_REG_WB_CORE(&veu_reg_o3);
	const uint32_t rdma_tbu_base = VEU_REG_RDMA_TBU(&veu_reg_o3);
	const uint32_t wdma_tbu_base = VEU_REG_WDMA_TBU(&veu_reg_o3);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_CH_DBG);
	WB_INFO("veu cmdlist debug regs 0x%x value: 0x%x\n",
			cmdlist_base + VEU_CMDLIST_CH_DBG, value);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_ERR_INT0);
	WB_INFO("veu cmdlist debug regs 0x%x value: 0x%x\n",
			cmdlist_base + VEU_CMDLIST_ERR_INT0, value);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_ERR_INT1);
	WB_INFO("veu cmdlist debug regs 0x%x value: 0x%x\n",
			cmdlist_base + VEU_CMDLIST_ERR_INT1, value);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_ERR_INT2);
	WB_INFO("veu cmdlist debug regs 0x%x value: 0x%x\n",
			cmdlist_base + VEU_CMDLIST_ERR_INT2, value);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_TOP_DBG);
	WB_INFO("veu cmdlist debug regs 0x%x value: 0x%x\n",
			cmdlist_base + VEU_CMDLIST_TOP_DBG, value);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_CUR_NOD_ADDRL_NML_DBG);
	node_cnt = value & 0xf;
	addrl = value >> 4;

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_CUR_NOD_ADDRH_NML_DBG);
	addrh = value & 0x7f;
	WB_INFO("veu cmdlist ch current have read node cnt:%d, and is reading node addrh:0x%x, addrl:0x%x\n",
			node_cnt, addrh, addrl);

	value = wb_inp32(priv, cmdlist_base + VEU_CMDLIST_EVENT_NOGET_DBG);
	WB_INFO("veu cmdlist event no get 0x%x", value);

	value = wb_inp32(priv, rdma_path_base + RDMA_DBG_INT);
	WB_INFO("rdma path debug regs 0x%x value: 0x%x\n",
			rdma_path_base + RDMA_DBG_INT, value);

	// dbg int indicates rdma tbu_size_err, check rdma tbu&dma addr config
	if (value & VEU_RTBU_ERR) {
		// rdma tbu va & tbu size
		for (i = 0x88; i <= 0x9c; i += 4) {
			value = wb_inp32(priv, rdma_tbu_base + i);
			WB_INFO("[rdma tbu] 0x%x value: 0x%x", rdma_tbu_base + i, value);
		}

		// rdma addr
		for (i = 0x88; i <= 0x98; i += 8) {
			value = wb_inp32(priv, rdma_path_base + i);
			WB_INFO("[rdma] 0x%x value: 0x%x", rdma_path_base + i, value);
		}
	}

	value = wb_inp32(priv, rdma_top_base + RDMA_TOP_DBG_INT);
	WB_INFO("rdma top debug regs 0x%x value: 0x%x\n",
			rdma_top_base + RDMA_TOP_DBG_INT, value);

	// dbg int indicates wdma tbu_size_err, check wdma tbu&dma addr config
	if (value & VEU_WTBU_ERR) {
		// wdma tbu va & tbu size
		for (i = 0x88; i <= 0x9c; i += 4) {
			value = wb_inp32(priv, wdma_tbu_base + i);
			WB_INFO("[rdma tbu] 0x%x value: 0x%x", wdma_tbu_base + i, value);
		}


		// wb addr
		for (i = 0x50; i <= 0x58; i += 8) {
			value = wb_inp32(priv, wb_core_base + i);
			WB_INFO("[wb core] 0x%x value: 0x%x", wb_core_base + i, value);
		}
	}

	value = wb_inp32(priv, ctl_top_base + 0x204);
	WB_INFO("veu ctrl top debug regs 0x204 value: 0x%x\n", value);

	value = wb_inp32(priv, ctl_top_base + 0x2a0);
	WB_INFO("veu ctrl top debug regs 0x2a0 value: 0x%x\n", value);

	value = wb_inp32(priv, int_base + 0x40);
	WB_INFO("veu int regs 0x%x value: 0x%x\n", int_base + 0x40, value);
}

static void cpu_bit_write(struct veu_data *priv, uint32_t offset,
		uint32_t val, uint32_t bit_start, uint32_t bit_mask)
{
	uint32_t reg_val;

	reg_val = wb_inp32(priv, offset);
	WB_DEBUG("previous val: %x", reg_val);
	reg_val = MERGE_MASK_BITS(reg_val, val, bit_start, bit_mask);

	WB_DEBUG("addr: %x, current val: %x", priv->mem_info.addr + offset, reg_val);
	wb_outp32(priv, offset, reg_val);
}

int veu_hw_sw_clear(struct veu_data *priv)
{
	uint32_t clear_status;
	uint32_t clear_st_mask;
	uint32_t sw_clr_reg;
	uint32_t sw_clr_st_reg;
	uint32_t pre_mount_value;
	int ret = 0;

	pre_mount_value = wb_inp32(priv, VEU_REG_SCENE_CTL(&veu_reg_o3) + DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	wb_outp32(priv, VEU_REG_SCENE_CTL(&veu_reg_o3) + DPU_SCENE_CTL_DPU_CTL_MODULE_EN, 0);

	sw_clr_reg = VEU_REG_SCENE_CTL(&veu_reg_o3) + 0x48;
	cpu_bit_write(priv, sw_clr_reg, 0x1, 0, 1);
	clear_st_mask = BITS_MASK(0, 1);

	sw_clr_st_reg = VEU_REG_SCENE_CTL(&veu_reg_o3) + 0x26C;

	ret = WB_READ_POLL_TIMEOUT(priv, sw_clr_st_reg, clear_status,
		(clear_status & clear_st_mask) == 0, 1000, 16000);
	if (ret)
		WB_ERROR("wait ctl clear timeout! value 0x%x\n", clear_status);

	wb_outp32(priv, VEU_REG_SCENE_CTL(&veu_reg_o3) + DPU_SCENE_CTL_DPU_CTL_MODULE_EN, pre_mount_value);

	return ret;
}
