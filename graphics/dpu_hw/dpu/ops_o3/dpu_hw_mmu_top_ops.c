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
#include "dpu_hw_power_ops.h"
#include "dpu_hw_mmu_top_ops.h"
#include "dpu_mmu_top.h"
#include "dpu_mmu_tbu.h"
#include "dpu_int.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

#define DPU_INT_OFFSET 0xc000
#define WDMA_MMU_TBU2_BASE 0xC27000

static void dpu_mmu_top_init(struct dpu_hw_blk_reg_map *hw,
		struct mmu_top_param *param, uint32_t mmu_top_base)
{
	DPU_DEBUG("+\n");
	if (param->smmu_en_mode == DPU_SMMU_MODE_TBU_BYPASS ||
	    param->smmu_en_mode == DPU_SMMU_MODE_GLOBAL_BYPASS) {
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_0, 0x40);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_1, 0x40);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_2, 0x40);
	} else {
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_0, 0x10040);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_1, 0x10040);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_STASH_AW_BUS_CFG_2, 0x10040);
	}

	if (param->smmu_en_mode == DPU_SMMU_MODE_TBU_BYPASS) {
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_BYPASS0, 0x1);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0, 0x1);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_BYPASS1, 0x1);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1, 0x1);
	} else {
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_BYPASS0, 0x0);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0, 0x0);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_BYPASS1, 0x0);
		DPU_REG_WRITE_BARE(hw, mmu_top_base + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1, 0x0);
	}
	DPU_DEBUG("-\n");
}

void dpu_hw_mmu_top_init(struct mmu_top_param *param, uint32_t part_id)
{
	DPU_DEBUG("part_id:%d\n", part_id);
	switch (part_id) {
	case DPU_PARTITION_0:
		dpu_mmu_top_init(&g_dpu_hw, param, DPU_P0_MMU_TOP_BASE);
		break;
	case DPU_PARTITION_1:
		dpu_mmu_top_init(&g_dpu_hw, param, DPU_P1H0_MMU_TOP_BASE);
		dpu_mmu_top_init(&g_dpu_hw, param, DPU_P1H1_MMU_TOP_BASE);
		break;
	case DPU_PARTITION_2:
		dpu_mmu_top_init(&g_dpu_hw, param, DPU_P2_MMU_TOP_BASE);
		break;
	default:
		break;
	}
}

void dpu_hw_smmu_irq_ctrl(bool enable)
{
	uint32_t value;

	DPU_DEBUG("smmu_intr: %s\n", enable ? "open" : "close");

	value = enable ? 0x0 : 0xff;
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_INT_OFFSET + DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK, value);
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_INT_OFFSET + DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_MASK, value);
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_INT_OFFSET + DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_MASK, value);
	DPU_REG_WRITE_BARE(&g_dpu_hw, DPU_INT_OFFSET + DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_MASK, value);
}

static void dump_reg(struct dpu_hw_blk_reg_map *hw, uint32_t mmu_top_base)
{
	int i;
	uint32_t addr0, addr1, addr2, addr3;

	for (i = 0; i < 110; i += 4) {
		addr0 = DPU_REG_READ_BARE(hw, mmu_top_base + 0x4 * i);
		addr1 = DPU_REG_READ_BARE(hw, mmu_top_base + 0x4 * (i + 1));
		addr2 = DPU_REG_READ_BARE(hw, mmu_top_base + 0x4 * (i + 2));
		addr3 = DPU_REG_READ_BARE(hw, mmu_top_base + 0x4 * (i + 3));
		DPU_REG_DEBUG("addr:%#x 0x0:%#x 0x4:%#x 0x8:%#x 0xc:%#x\n",
			mmu_top_base + 0x4 * i, addr0, addr1, addr2, addr3);
	}
}

void dump_mmu_top_status(uint32_t part_id)
{
	switch (part_id) {
	case DPU_PARTITION_0:
		dump_reg(&g_dpu_hw, DPU_P0_MMU_TOP_BASE);
		break;
	case DPU_PARTITION_1:
		dump_reg(&g_dpu_hw, DPU_P1H0_MMU_TOP_BASE);
		dump_reg(&g_dpu_hw, DPU_P1H1_MMU_TOP_BASE);
		break;
	case DPU_PARTITION_2:
		dump_reg(&g_dpu_hw, DPU_P2_MMU_TOP_BASE);
		break;
	default:
		break;
	}
}

void dump_smmu_tcu_on_fail_regs(void)
{
	uint32_t offset;

	DPU_INFO("=== smmu tcu on fail regs dump ===\n");

	/* DPU_DVFS */
	DPU_INFO("[DPU_DVFS] 0x%x: 0x%x\n", DPU_DVFS_ADDR + 0x1004,
			DPU_REG_READ_BARE(&g_dpu_dvfs_hw, 0x1004));
	DPU_INFO("[DPU_DVFS] 0x%x: 0x%x\n", DPU_DVFS_ADDR + 0x1008,
			DPU_REG_READ_BARE(&g_dpu_dvfs_hw, 0x1008));
	DPU_INFO("[DPU_DVFS] 0x%x: 0x%x\n", DPU_DVFS_ADDR + 0x1018,
			DPU_REG_READ_BARE(&g_dpu_dvfs_hw, 0x1018));
	for (offset = 0x1028; offset <= 0x1050; offset += 4)
		DPU_INFO("[DPU_DVFS] 0x%x: 0x%x\n", DPU_DVFS_ADDR + offset,
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, offset));
	for (offset = 0x2028; offset <= 0x2048; offset += 4)
		DPU_INFO("[DPU_DVFS] 0x%x: 0x%x\n", DPU_DVFS_ADDR + offset,
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, offset));

	/* PERI_CRG */
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x19EC,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x19EC));
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x040C,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x040C));
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x0398,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x0398));
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x0614,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x0614));
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x0340,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x0340));
	DPU_INFO("[PERI_CRG] 0x%x: 0x%x\n", PERI_CRG_ADDR + 0x0738,
			DPU_REG_READ_BARE(&g_peri_crg_hw, 0x0738));

	/* MEDIA1_CRG_TOP */
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0828,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0828));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x082C,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x082C));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0838,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0838));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x083C,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x083C));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0858,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0858));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x085C,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x085C));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0888,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0888));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0B70,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0B70));
	DPU_INFO("[MEDIA1_CRG_TOP] 0x%x: 0x%x\n", MEDIA1_CRG_ADDR + 0x0A10,
			DPU_REG_READ_BARE(&g_media1_crg_hw, 0x0A10));

	/* MEDIA1_CTRL */
	DPU_INFO("[MEDIA1_CTRL] 0x%x: 0x%x\n", MEDIA1_CTRL_ADDR + 0x0044,
			DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x0044));
	DPU_INFO("[MEDIA1_CTRL] 0x%x: 0x%x\n", MEDIA1_CTRL_ADDR + 0x11BC,
			DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x11BC));
	DPU_INFO("[MEDIA1_CTRL] 0x%x: 0x%x\n", MEDIA1_CTRL_ADDR + 0x11C8,
			DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x11C8));
	DPU_INFO("[MEDIA1_CTRL] 0x%x: 0x%x\n", MEDIA1_CTRL_ADDR + 0x0600,
			DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x0600));
	DPU_INFO("[MEDIA1_CTRL] 0x%x: 0x%x\n", MEDIA1_CTRL_ADDR + 0x0608,
			DPU_REG_READ_BARE(&g_media1_ctrl_hw, 0x0608));

	/* UB_AA_DISP0_PDS_WRAP */
	DPU_INFO("[UB_AA_DISP0_PDS_WRAP] 0x%x: 0x%x\n",
			DPU_BASE_ADDR + UB_AA_DISP0_PDS_WRAP_ADDR + 0x01A0,
			DPU_REG_READ_BARE(&g_dpu_hw, UB_AA_DISP0_PDS_WRAP_ADDR + 0x01A0));

	/* UB_AA_DISP1_PDS_WRAP */
	DPU_INFO("[UB_AA_DISP1_PDS_WRAP] 0x%x: 0x%x\n",
			DPU_BASE_ADDR + UB_AA_DISP1_PDS_WRAP_ADDR + 0x01A0,
			DPU_REG_READ_BARE(&g_dpu_hw, UB_AA_DISP1_PDS_WRAP_ADDR + 0x01A0));
}

void dump_smmu_sid_err_regs(void)
{
	uint32_t sid;
	uint32_t offset;

	DPU_INFO("=== smmu sid err regs dump ===\n");

	/* MEDIA1_SYS_CTRL: SID config */
	for (sid = DPU_SID_START; sid <= DPU_SID_END; sid++) {
		offset = 0x4000 + (sid - DPU_SID_START) * 4;
		DPU_INFO("[MEDIA1_SYS_CTRL] 0x%x: 0x%x\n",
				MEDIA1_SYS_CTRL_BASE + offset,
				DPU_REG_READ_BARE(&g_media1_sys_ctrl_hw, offset));
	}

	/* P1H1 MMU_TOP: STASH_ESCAPE_REG */
	DPU_INFO("[P1H1_MMU_TOP] 0x%x: 0x%x\n",
			DPU_BASE_ADDR + DPU_P1H1_MMU_TOP_BASE + DPU_MMU_TOP_STASH_ESCAPE_REG,
			DPU_REG_READ_BARE(&g_dpu_hw, DPU_P1H1_MMU_TOP_BASE + DPU_MMU_TOP_STASH_ESCAPE_REG));

	/* WDMA_MMU_TBU2: SID_SEL */
	DPU_INFO("[WDMA_MMU_TBU2] 0x%x: 0x%x\n",
			DPU_BASE_ADDR + WDMA_MMU_TBU2_BASE + DPU_MMU_TBU_SID_SEL,
			DPU_REG_READ_BARE(&g_dpu_hw, WDMA_MMU_TBU2_BASE + DPU_MMU_TBU_SID_SEL));
}
