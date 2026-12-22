// SPDX-License-Identifier: GPL-2.0-only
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
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_power_ops.h"
#include "dpu_mmu_top.h"
#include "dpu_mmu_tbu.h"
#include "dpu_addr_map.h"

#define CMDLIST_RESET_RESERVE_CFG        0x3c

static uint32_t tbu_offset_map[MODULE_TYPE_MAX] = {
	[MODULE_LEFT_RDMA] = 0x3000,
	[MODULE_RIGHT_RDMA] = 0x3400,
	[MODULE_WDMA] = 0x3000,
	[MODULE_DSC_WDMA] = 0x3000,
	[MODULE_DSC_RDMA] = 0x3000,
	[MODULE_DEBURNIN_RDMA] = 0x3000,
	[MODULE_DEBURNIN_WDMA] = 0x3000,
	[MODULE_DEMURA_RDMA] = 0x3000,
};

static uint32_t get_mmu_stash_index_part(struct framebuffer_info *fb_info)
{
	return fb_info->master_type == MODULE_RIGHT_RDMA ? 1 : 0;
}

static uint32_t get_mmu_stash_req_number(struct framebuffer_info *fb_info)
{
	uint32_t pitche_min;
	uint32_t req_number;
	uint32_t super_block_width;

	if (!fb_info->rotation)
		return 3;

	if (!fb_info->is_afbc) {
		pitche_min = fb_info->pitches[0];
		for (int i = 1; i < fb_info->plane_num; i++)
			pitche_min = fb_info->pitches[i] < pitche_min ? fb_info->pitches[i] : pitche_min;
		req_number = (pitche_min <= 16 * 1024) ? 3 : 0;
	} else {
		super_block_width = fb_info->is_fbc_32x8 ? 32 : 16;
		req_number = (fb_info->layer_width / super_block_width <= 16) ? 3 : 0;
	}

	return req_number;
}

static void dpu_mmu_tbu_stash_index_part_config(struct dpu_hw_blk *hw,
		struct framebuffer_info *fb_info, uint32_t tbu_offset, uint32_t cfg_type)
{
	dpu_mmu_tbu_stash_index_part_cfg_t stash_cfg = {0};

	stash_cfg.reg.stash_index_part = get_mmu_stash_index_part(fb_info);
	stash_cfg.reg.stash_req_number = get_mmu_stash_req_number(fb_info);
	stash_cfg.reg.soft_entry_en = 1;
	if (fb_info->smmu_en_mode == DPU_SMMU_MODE_STREAM_BYPASS)
		stash_cfg.reg.sid_bypass_smmu = 1;
	DPU_DEBUG("stash_index_part = %d, stash_req_number = %d, soft_entry_en = %d, sid_bypass_smmu = %d\n",
		stash_cfg.reg.stash_index_part, stash_cfg.reg.stash_req_number,
		stash_cfg.reg.soft_entry_en, stash_cfg.reg.sid_bypass_smmu);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_STASH_INDEX_PART_CFG, stash_cfg.val, cfg_type);
}

static bool is_wdma_master(enum module_type master_type)
{
	switch (master_type) {
	case MODULE_WDMA:
	case MODULE_DSC_WDMA:
	case MODULE_DEBURNIN_WDMA:
		return true;
	default:
		return false;
	}
	return false;
}

static void dpu_mmu_stash_tlb_num_config(struct dpu_hw_blk *hw,
		struct framebuffer_info *fb_info, uint32_t tbu_offset,
		uint32_t cfg_type)
{
	dpu_mmu_tbu_stash_tlb_num_t stash_tlb_num = {0};

	if (!fb_info->is_8k_mmu_image_size) {
		stash_tlb_num.reg.stash_tlb_number = 21;
		if (fb_info->is_afbc) {
			if (is_wdma_master(fb_info->master_type)) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 18;
				stash_tlb_num.reg.stash_plane1_tlb_number = 2;
			} else {
				stash_tlb_num.reg.stash_plane0_tlb_number = 0;
			}
		} else {
			if (fb_info->plane_num == 1) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 18;
			} else if (fb_info->plane_num == 2) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 13;
				stash_tlb_num.reg.stash_plane1_tlb_number = 8;
			} else if (fb_info->plane_num == 3) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 10;
				stash_tlb_num.reg.stash_plane1_tlb_number = 5;
				stash_tlb_num.reg.stash_plane2_tlb_number = 5;
			}
		}
	} else {
		stash_tlb_num.reg.stash_tlb_number = 37;
		if (fb_info->is_afbc) {
			if (is_wdma_master(fb_info->master_type)) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 34;
				stash_tlb_num.reg.stash_plane1_tlb_number = 2;
			} else {
				stash_tlb_num.reg.stash_plane0_tlb_number = 0;
			}
		} else {
			if (fb_info->plane_num == 1) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 34;
			} else if (fb_info->plane_num == 2) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 23;
				stash_tlb_num.reg.stash_plane1_tlb_number = 12;
			} else if (fb_info->plane_num == 3) {
				stash_tlb_num.reg.stash_plane0_tlb_number = 17;
				stash_tlb_num.reg.stash_plane1_tlb_number = 9;
				stash_tlb_num.reg.stash_plane2_tlb_number = 9;
			}
		}
	}

	DPU_DEBUG("stash_tlb_number = %d, stash_plane0_tlb_number = %d, stash_plane1_tlb_number = %d, stash_plane2_tlb_number = %d\n",
		stash_tlb_num.reg.stash_tlb_number, stash_tlb_num.reg.stash_plane0_tlb_number,
		stash_tlb_num.reg.stash_plane1_tlb_number, stash_tlb_num.reg.stash_plane2_tlb_number);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_STASH_TLB_NUM, stash_tlb_num.val, cfg_type);
}

static void dpu_mmu_tlb_resolution_limit(struct dpu_hw_blk *hw,
		struct framebuffer_info *fb_info, uint32_t tbu_offset,
		uint32_t cfg_type)
{
	uint32_t value = 0x2;

	if ((fb_info->master_type != MODULE_LEFT_RDMA) &&
		(fb_info->master_type != MODULE_RIGHT_RDMA))
		return;

	if (fb_info->channel == 0 || fb_info->channel == 4) {
		if (!fb_info->is_8k_mmu_image_size) {
			DPU_DEBUG("tbu_4k_limit\n");
			value = MERGE_MASK_BITS(value, 1, DPU_MMU_TBU_INDEX_LIMIT_CFG_TBU_4K_LIMIT_SHIFT,
				DPU_MMU_TBU_INDEX_LIMIT_CFG_TBU_4K_LIMIT_MASK);
			DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_INDEX_LIMIT_CFG, value, cfg_type);
		}
	}
}

static void dpu_mmu_tbu_stash_config(struct dpu_hw_blk *hw,
		struct framebuffer_info *fb_info, uint32_t tbu_offset,
		uint32_t cfg_type)
{
	dpu_mmu_tbu_stash_index_part_config(hw, fb_info, tbu_offset, cfg_type);
	dpu_mmu_stash_tlb_num_config(hw, fb_info, tbu_offset, cfg_type);
	dpu_mmu_tlb_resolution_limit(hw, fb_info, tbu_offset, cfg_type);
}

static void dpu_mmu_tbu_fb_offset_config(struct dpu_hw_blk *hw,
		struct framebuffer_info *fb_info, uint32_t tbu_offset, uint32_t cfg_type)
{
	DPU_DEBUG("tbu0 [tlb_pa, iova]: 0x%llx 0x%llx\n", fb_info->tlb_pa,
			fb_info->iova >> DPU_MMU_PAGE_SHIFT);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_DDR_BASE_ADDR0_LOW,
			fb_info->tlb_pa, cfg_type);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_BASE_VA0,
			(fb_info->iova >> DPU_MMU_PAGE_SHIFT), cfg_type);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_SIZE0_CFG, 0xFFFF, cfg_type);

	if (fb_info->is_afbc) {
		DPU_DEBUG("tbu1 [tlb_pa, iova]: is afbc, config tbu1 same to tbu0.\n");
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_DDR_BASE_ADDR1_LOW,
				fb_info->tlb_pa, cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_BASE_VA1,
				(fb_info->iova >> DPU_MMU_PAGE_SHIFT), cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_SIZE1_CFG, 0xFFFF, cfg_type);
		return ;
	}

	if (fb_info->plane_num >= 2) {
		DPU_DEBUG("tbu1 [tlb_pa, iova]: 0x%llx 0x%llx\n",
				fb_info->tlb_pa + fb_info->tlb_offsets[1],
				(fb_info->iova + fb_info->iova_offsets[1]) >> DPU_MMU_PAGE_SHIFT);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_DDR_BASE_ADDR1_LOW,
				fb_info->tlb_pa + fb_info->tlb_offsets[1], cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_BASE_VA1,
				((fb_info->iova + fb_info->iova_offsets[1]) >> DPU_MMU_PAGE_SHIFT),
				cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_SIZE1_CFG, 0xFFFF, cfg_type);
	}

	if (fb_info->plane_num >= 3) {
		DPU_DEBUG("tbu2 [tlb_pa, iova]: 0x%llx 0x%llx\n",
				fb_info->tlb_pa + fb_info->tlb_offsets[2],
				(fb_info->iova + fb_info->iova_offsets[2]) >> DPU_MMU_PAGE_SHIFT);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_DDR_BASE_ADDR2_LOW,
				fb_info->tlb_pa + fb_info->tlb_offsets[2], cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_BASE_VA2,
				((fb_info->iova + fb_info->iova_offsets[2]) >> DPU_MMU_PAGE_SHIFT),
				cfg_type);
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_SIZE2_CFG, 0xFFFF, cfg_type);
	}
}

void dpu_mmu_tbu_config(struct dpu_hw_blk *hw, struct framebuffer_info *fb_info)
{
	uint32_t tbu_offset;
	uint32_t cfg_type;
	uint32_t val;
	DPU_DEBUG("+\n");

	if (!hw || !fb_info) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", hw, fb_info);
		return;
	}

	cfg_type = fb_info->use_cmdlist ? CMDLIST_WRITE : DIRECT_WRITE;
	DPU_DEBUG("config with %s\n", fb_info->use_cmdlist ? "cmdlist" : "direct");

	tbu_offset = tbu_offset_map[fb_info->master_type];

	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_REG_DEFAULT_NS,
			REG_BANK_RESET_VAL, cfg_type);

	DPU_REG_WRITE(hw, tbu_offset + CMDLIST_RESET_RESERVE_CFG, 0, cfg_type);

	if (fb_info->smmu_en_mode == DPU_SMMU_MODE_ENABLE) {
		if ((fb_info->master_type == MODULE_DEBURNIN_RDMA) || (fb_info->master_type == MODULE_DEBURNIN_WDMA)) {
			DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_SID_SEL, 1, cfg_type);
			DPU_DEBUG("deburnin : sid sel = 1\n");
		}
		if ((fb_info->master_type == MODULE_DSC_RDMA) || (fb_info->master_type == MODULE_DSC_WDMA)) {
			DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_SID_SEL, 0, cfg_type);
			DPU_DEBUG("dsc wb : sid sel = 0\n");
		}
	}

	if (fb_info->slc_en) {
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_PART_ID0, 10, cfg_type);
		DPU_DEBUG("set partid = 10\n");
	} else {
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_PART_ID0, 0, cfg_type);
		DPU_DEBUG("set partid = 0\n");
	}

	if (!fb_info->dmmu_en) {
		DPU_DEBUG("dpu bypass mmu tbu.\n");
		DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_EN_CFG, 0, cfg_type);
		DPU_DEBUG("-\n");
		return;
	}

	if (fb_info->iova == 0) {
		DPU_ERROR("iova is 0!\n");
		return;
	}

	DPU_DEBUG("afbc=%d plane_num=%d\n", fb_info->is_afbc, fb_info->plane_num);

	dpu_mmu_tbu_stash_config(hw, fb_info, tbu_offset, cfg_type);
	dpu_mmu_tbu_fb_offset_config(hw, fb_info, tbu_offset, cfg_type);

	val = 0x0;
	val = MERGE_MASK_BITS(val, fb_info->is_afbc, DPU_MMU_TBU_TBU_CTRL_CFG_TBU_FBC_MODE_SHIFT,
			DPU_MMU_TBU_TBU_CTRL_CFG_TBU_FBC_MODE_MASK);
	val = MERGE_MASK_BITS(val, fb_info->plane_num - 1, DPU_MMU_TBU_TBU_CTRL_CFG_TBU_PLANE_NUM_SHIFT,
			DPU_MMU_TBU_TBU_CTRL_CFG_TBU_PLANE_NUM_MASK);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_CTRL_CFG, val, cfg_type);
	DPU_REG_WRITE(hw, tbu_offset + DPU_MMU_TBU_TBU_EN_CFG, 1, cfg_type);

	DPU_DEBUG("-\n");
}

/*
 * NOC dump: hardcoded TBU offsets from DPU base (0xd0000000).
 * Source: O3 DPU register map. Each entry is master_base + tbu_instance_offset.
 *
 * Virtual address = g_dpu_hw.vaddr + tbu_offset
 */
static const uint32_t noc_dump_tbu_offset[DPU_MMU_NOC_DUMP_MASTER_NUM] = {
	0x407000, /* rdma0 */
	0x447000, /* rdma1 */
	0x487000, /* rdma2 */
	0x4c7000, /* rdma3 */
	0x507000, /* rdma4 */
	0x547000, /* rdma5 */
	0x607000, /* rdma6 */
	0x647000, /* rdma7 */
	0x687000, /* rdma8 */
	0x6c7000, /* rdma9 */
	0xc07000, /* wb0 */
	0xc17000, /* wb1 */
	0xc27000, /* deburnin/dscw */
	0x087000, /* deburnin/dscr */
	0x087400, /* demura_r */
};

void dpu_mmu_tbu_read_tlb_pa(uint64_t *tlb_pa)
{
	uint32_t val_low, val_high;
	int i;

	if (!tlb_pa)
		return;

	for (i = 0; i < DPU_MMU_NOC_DUMP_MASTER_NUM; i++) {
		val_low = DPU_REG_READ_BARE_NO_LOG(&g_dpu_hw,
				noc_dump_tbu_offset[i] + DPU_MMU_TBU_DDR_BASE_ADDR0_LOW);
		val_high = DPU_REG_READ_BARE_NO_LOG(&g_dpu_hw,
				noc_dump_tbu_offset[i] + DPU_MMU_TBU_DDR_BASE_ADDR0_HIGH);
		tlb_pa[i] = ((uint64_t)val_high << 32) | val_low;
	}
}
