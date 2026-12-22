/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef DPU_SMMU_H
#define DPU_SMMU_H

#include <linux/types.h>

struct dpu_kms;

void dpu_smmu_hw_init(uint32_t part_id);
void dpu_smmu_hw_deinit(uint32_t part_id);
int dpu_smmu_mgr_init(struct dpu_kms *dpu_kms);

#endif
