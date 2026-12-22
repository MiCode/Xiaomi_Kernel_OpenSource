// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#include "hw_reg/veu_reg_common.h"
#include "veu_hw_base_addr_o3.h"
#include "veu_hw_config.h"

const struct veu_reg_offset veu_reg_o3 = {
	.top_base = VEU_TOP,
	.int_base = VEU_INT,
	.ctl_top = VEU_CTL_TOP,
	.scene_ctl = VEU_SCENE_CTL0,
	.cmdlist = VEU_CMDLIST,
	.rdma_top = RDMA_TOP,
	.rdma_path = RDMA_PATH,
	.mmu_top = MMU_TOP,
	.rdma_tbu = RDMA_TBU,
	.wdma_tbu = WDMA_TBU,
	.wb_core = WB_CORE,
	.pipe_top = PIPE_TOP,
};
