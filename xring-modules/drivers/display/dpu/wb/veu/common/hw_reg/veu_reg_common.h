/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _VEU_REG_COMMON_H_
#define _VEU_REG_COMMON_H_

#include <linux/types.h>

/**
 * struct veu_reg_offset - VEU register offset abstraction
 * @top_base: VEU top level base address
 * @int_base: Interrupt controller base address
 * @scene_ctl: Scene control base address
 * @ctl_top: Control module base address
 * @cmdlist: Command list base address
 * @rdma_top: RDMA top level base address
 * @mmu_top: MMU top level base address
 * @wb_core: WB core base address
 * @pipe_top: Pipe top level base address
 */
struct veu_reg_offset {
	uint32_t top_base;
	uint32_t int_base;
	uint32_t scene_ctl;
	uint32_t ctl_top;
	uint32_t cmdlist;
	uint32_t rdma_top;
	uint32_t rdma_path;
	uint32_t mmu_top;
	uint32_t rdma_tbu;
	uint32_t wdma_tbu;
	uint32_t pipe_top;
	uint32_t wb_core;
};

/* Register access macros */
#define VEU_REG_TOP(regs) ((regs)->top_base)
#define VEU_REG_INT(regs) ((regs)->int_base)
#define VEU_REG_CTL_TOP(regs) ((regs)->ctl_top)
#define VEU_REG_SCENE_CTL(regs) ((regs)->scene_ctl)
#define VEU_REG_CMDLIST(regs) ((regs)->cmdlist)
#define VEU_REG_RDMA_TOP(regs) ((regs)->rdma_top)
#define VEU_REG_RDMA_PATH(regs) ((regs)->rdma_path)
#define VEU_REG_MMU_TOP(regs) ((regs)->mmu_top)
#define VEU_REG_RDMA_TBU(regs) ((regs)->rdma_tbu)
#define VEU_REG_WDMA_TBU(regs) ((regs)->wdma_tbu)
#define VEU_REG_WB_CORE(regs) ((regs)->wb_core)
#define VEU_REG_PIPE_TOP(regs) ((regs)->pipe_top)

#endif /* _VEU_REG_COMMON_H_ */
