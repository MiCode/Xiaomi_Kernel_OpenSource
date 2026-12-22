/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2025 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_DMMU_TBU_H_
#define _DPU_HW_DMMU_TBU_H_

#include "dpu_hw_common.h"
#include "dpu_hw_mmu_top_ops.h"

#define DPU_MMU_PAGE_SHIFT (12)
#define DPU_MMU_PAGE_SIZE  (1UL << DPU_MMU_PAGE_SHIFT)

#define DPU_MMU_TBU_MAX_PLANE_NUM   3
#define DPU_MMU_NOC_DUMP_MASTER_NUM 15

/* module_type - rdma/wdma channel to operate */
enum module_type {
	MODULE_LEFT_RDMA = 0,
	MODULE_RIGHT_RDMA,
	MODULE_WDMA,
	MODULE_DSC_WDMA,
	MODULE_DSC_RDMA,
	MODULE_DEBURNIN_RDMA,
	MODULE_DEBURNIN_WDMA,
	MODULE_DEMURA_RDMA,

	MODULE_TYPE_MAX,
};

/**
 * framebuffer_info - framebuffer info for dmmu to use
 * @master_type: master type
 * @plane_num: plane num
 * @iova: iova address for hardware
 * @tlb_pa: tlb buffer phy address for hw
 * @iova_offsets: offset of plane iova base addr
 * @tlb_offsets: offset of plane tlb phy base addr
 * @is_afbc: is afbc mode or not
 * @qos: qos value
 * @dmmu_en: dmmu enable or not
 * @smmu_en_mode: smmu enable mode
 * @slc_en: slc enable or not
 * @use_cmdlist: use cmdlist or not
 * @is_fbc_32x8: is fbc 32x8 mode or not
 * @rotation: rotation 90° or 270°
 * @layer_width: layer width
 * @pitches: pitches of plane
 * @is_8k_mmu_image_size: resolution in 8k or not
 * @channel: rch channel id
 */
struct framebuffer_info {
	enum module_type master_type;
	uint8_t plane_num;
	uint64_t iova;
	dma_addr_t tlb_pa;
	unsigned int iova_offsets[DPU_MMU_TBU_MAX_PLANE_NUM];
	unsigned int tlb_offsets[DPU_MMU_TBU_MAX_PLANE_NUM];
	bool is_afbc;
	uint32_t qos;

	bool dmmu_en;
	enum dpu_smmu_mode smmu_en_mode;
	bool slc_en;
	bool use_cmdlist;

	bool is_fbc_32x8;
	bool rotation;
	uint32_t layer_width;
	uint32_t pitches[DPU_MMU_TBU_MAX_PLANE_NUM];
	bool is_8k_mmu_image_size;
	uint32_t channel; // only used for rdma
};

/**
 * dpu_mmu_tbu_config - configure tbu.
 * @hw: dpu_hw_blk struct pointer
 * @fb_info: pointer of framebuffer_info
 */
void dpu_mmu_tbu_config(struct dpu_hw_blk *hw, struct framebuffer_info *fb_info);

/**
 * dpu_mmu_tbu_read_tlb_pa - read TLB physical address for all masters.
 * @tlb_pa: output array [DPU_MMU_NOC_DUMP_MASTER_NUM], filled with each master's TLB PA
 */
void dpu_mmu_tbu_read_tlb_pa(uint64_t *tlb_pa);

#endif
