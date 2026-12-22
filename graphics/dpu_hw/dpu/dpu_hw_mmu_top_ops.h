/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef DPU_HW_MMU_TOP_OPS_H
#define DPU_HW_MMU_TOP_OPS_H

#include "dpu_hw_common.h"

enum dpu_smmu_mode {
	DPU_SMMU_MODE_TBU_BYPASS = 0,
	DPU_SMMU_MODE_GLOBAL_BYPASS = 1,
	DPU_SMMU_MODE_STREAM_BYPASS = 2,
	DPU_SMMU_MODE_ENABLE = 3,
};

enum dpu_smmu_type {
	DPU_SMMU_0 = 0, /* for axi0 */
	DPU_SMMU_1,     /* for axi1 */
	DPU_SMMU_2,     /* for axi3 */
	DPU_SMMU_3,     /* for axi4 */
	DPU_SMMU_4,     /* for axi2 and axi5 */
	DPU_SMMU_5,     /* for axi6 */
	DPU_SMMU_6,     /* for axi7 */
	DPU_SMMU_NUM,
};

static const uint32_t g_smmu_tbu_id[DPU_SMMU_NUM] = {
	[DPU_SMMU_0] = DPU_PARTITION_1,
	[DPU_SMMU_1] = DPU_PARTITION_1,
	[DPU_SMMU_2] = DPU_PARTITION_2,
	[DPU_SMMU_3] = DPU_PARTITION_2,
	[DPU_SMMU_4] = DPU_PARTITION_1,
	[DPU_SMMU_5] = DPU_PARTITION_1,
	[DPU_SMMU_6] = DPU_PARTITION_0,
};

enum dpu_sid_type {
	DPU_SID_START = 4,
	DPU_RDMA0_SID = DPU_SID_START,
	DPU_RDMA1_SID,
	DPU_RDMA2_SID,
	DPU_RDMA3_SID,
	DPU_RDMA4_SID,
	DPU_RDMA5_SID,
	DPU_RDMA6_SID,
	DPU_RDMA7_SID,
	DPU_RDMA8_SID,
	DPU_RDMA9_SID,
	DPU_WB0_SID,
	DPU_WB1_SID,
	DPU_DSCW_SID,
	DPU_DEBURNIN_W_SID,
	DPU_DSCR_SID,
	DPU_DEBURNIN_R_SID,
	DPU_DEMURA_SID,
	DPU_SID_END = DPU_DEMURA_SID,
	DPU_BYPASS_SID = 3,

	DPU_RDMA0_DRM_SID = 44,
	DPU_RDMA1_DRM_SID,
	DPU_RDMA2_DRM_SID,
	DPU_RDMA3_DRM_SID,
	DPU_RDMA4_DRM_SID,
	DPU_RDMA5_DRM_SID,
	DPU_RDMA6_DRM_SID,
	DPU_RDMA7_DRM_SID,
	DPU_RDMA8_DRM_SID,
	DPU_RDMA9_DRM_SID,
	DPU_WB0_DRM_SID,
	DPU_WB1_DRM_SID,
	DPU_DSCW_DRM_SID,
	DPU_DEBURNIN_W_DRM_SID,
	DPU_DSCR_DRM_SID,
	DPU_DEBURNIN_R_DRM_SID,
	DPU_DEMURA_DRM_SID,
};

struct mmu_top_param {
	bool dmmu_en;
	enum dpu_smmu_mode smmu_en_mode;
};

void dpu_hw_mmu_top_init(struct mmu_top_param *param, uint32_t part_id);

void dpu_hw_smmu_irq_ctrl(bool enable);

void dump_mmu_top_status(uint32_t part_id);

void dump_smmu_tcu_on_fail_regs(void);

void dump_smmu_sid_err_regs(void);

#endif
