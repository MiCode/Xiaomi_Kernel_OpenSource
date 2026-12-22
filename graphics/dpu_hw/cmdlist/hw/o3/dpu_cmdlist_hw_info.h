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

#ifndef __DPU_CMDLIST_REGS_H__
#define __DPU_CMDLIST_REGS_H__

#include "dpu_cmdlist_top.h"
#include "dpu_ctl_top.h"

/* redefine cmdlist top registers */
#define CMDLIST_CH_START_ADDRL_OFFSET DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_STA_ADDRL_NML
#define CMDLIST_CH_START_ADDRH_OFFSET DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_STA_ADDRH_NML
#define CMDLIST_CH_Y_FIRST_OFFSET DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0
#define CMDLIST_CH_Y_FIRST_SHIFT DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0_CMDLIST_CH0_Y_FIRST_SHIFT
#define CMDLIST_CH_Y_FIRST_MASK DPU_CMDLIST_TOP_DPU_CMDLIST_NML_NOD_EN0_CMDLIST_CH0_Y_FIRST_MASK
#define CMDLIST_RCH_EN_OFFSET DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN0
#define CMDLIST_CH_ARCACHE_OFFSET DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_FEATURE
#define CMDLIST_CH_ARQOS_SHIFT DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_FEATURE_CMDLIST_CH0_ARQOS_SHIFT
#define CMDLIST_CH_ARQOS_MASK DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_FEATURE_CMDLIST_CH0_ARQOS_MASK

#define DPU_CTL_RCH_START_CMPS_Y_OFFSET DPU_CTL_TOP_DPU_CTL_RCH0_START_Y
#define CMDLIST_CH0_Y_OTHER_OFFSET DPU_CMDLIST_TOP_DPU_CMDLIST_CH0_Y_OTHER
#define CMDLIST_CFG_RDY_OFFSET DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY

#define CMDLIST_WFD_IOVA_OFFSET 0x4c4088
#define CMDLIST_WFD_PA_OFFSET 0x4c7070
#define CMDLIST_WFD_CFG_RDY_OFFSET 0x4090
#define CMDLIST_ITEM_WFD_MASK (0x7 << 22)

/* define cfg_rdy and wait_event bit */
#define CMDLIST_RDMA_CFG_RDY(id) (1 << (id))
#define CMDLIST_PREPQ_CFG_RDY(id) (1 << ((id) + 10))
#define CMDLIST_CMPS_CFG_RDY(id) (1 << ((id) + 20))
#define CMDLIST_WB_CFG_RDY(id) (1 << ((id) + 26))

enum CMDLIST_WAIT_EVENT {
	RDMA_RELOAD = 0x10,
	PREPQ_RELOAD = 0x20,
	RDMA_SLICE_DONE = 0x40,
	WB0_SLICE_DONE = 0x80,
	WB1_SLICE_DONE = 0x100,
	WB_SLICE_DONE = WB0_SLICE_DONE | WB1_SLICE_DONE,
	WB0_RELOAD = 0x10,
	WB1_RELOAD = 0x20,
	WB_RELOAD = WB0_RELOAD | WB1_RELOAD,
	CMPS_SEC_RELOAD = 0x40,
	CMPS_RELOAD = 0x80,
	CMPS_WB0_SLICE_DONE = 0x100,
	CMPS_WB1_SLICE_DONE = 0x200,
	TMG_SOF = 0x400,
	TMG_EOF = 0x800,
	TMG_VACT_START = 0x1000,
	TMG_CFG_LINE = 0x2000,
	CRI_NO_BUSY0 = 0x4000,
	CRI_NO_BUSY1 = 0x8000,
	CRI_NO_BUSY = CRI_NO_BUSY0 | CRI_NO_BUSY1,
	CRI_BUSY0 = 0x10000,
	CRI_BUSY1 = 0x20000,
	CRI_BUSY = CRI_BUSY0 | CRI_BUSY1,
	PRI_NO_BUSY0 = 0x40000,
	PRI_NO_BUSY1 = 0x80000,
	PRI_NO_BUSY = PRI_NO_BUSY0 | PRI_NO_BUSY1,
	PRI_BUSY0 = 0x100000,
	PRI_BUSY1 = 0x200000,
	PRI_BUSY = PRI_BUSY0 | PRI_BUSY1
};

enum CMDLIST_VEU_WAIT_EVENT {
	VEU_WB0_RELOAD = 0x10,
	VEU_WB_RELOAD = VEU_WB0_RELOAD,
	VEU_RDMA_RELOAD = 0x40,
	VEU_PREPQ_RELOAD = 0x80,
	VEU_WB_SLICE_DONE = 0x100,
	VEU_CMPS_RELOAD = 0x0,
};

#define CFG_STROBE_UNIT        0x1
#define ITEM_CFG_STROBE(offset) (CFG_STROBE_UNIT << (offset))

/* define node layout depended on hardware platform */
struct item_info {
	union {
		uint32_t cfg_info;
		struct {
			uint32_t cfg_addr : 22;
			uint32_t cfg_strobe : 3;
			uint32_t reserved: 6;
			uint32_t last_row : 1;
		};
	};
};

/* 128bit align */
struct cmdlist_header {
	/**
	 * Indicates the starting address of the next node,
	 * and the normal node is valid;
	 */
	uint64_t next_node_addr : 39;
	uint64_t next_node_slc_sel : 1;
	/* 128bit as the unit */
	uint64_t node_length : 16;
	/**
	 * 0-nml_node; 1-last_node; 2-pending_node: need sw
	 * clear pending, and config cont_addr
	 */
	uint64_t node_type : 2;
	/* value = 1: next cmdlist_node_info is security */
	uint64_t next_node_secu : 1;
	uint64_t reserve1 : 5;
	uint64_t wait_event_l : 5;
	uint64_t wait_event_h : 59;
};

#endif
