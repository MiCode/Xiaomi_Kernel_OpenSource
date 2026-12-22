/* SPDX-License-Identifier: GPL-2.0-only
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

#ifndef _VEU_HW_CONFIG_H_
#define _VEU_HW_CONFIG_H_

#include <linux/bitops.h>
#include "veu_sys_top.h"
#include "dpu_ctl_top.h"
#include "dpu_scene_ctl.h"

struct veu_data;

enum VEU_IRQ_BIT {
	BIT_CMDLIST_FRM_CFG_DONE      = BIT(0),
	BIT_CMDLIST_ENTER_PEND_NML    = BIT(1),
	BIT_CMDLIST_ENTER_PEND_SEC    = BIT(2),
	BIT_CTL_NML_CFG_READY_CLR     = BIT(3),
	BIT_CTL_WB_FRM_DONE           = BIT(4),
	BIT_CTL_SW_CLR_DONE           = BIT(5),
	BIT_WB_SLICE_DONE             = BIT(6),
	BIT_SMMU_TBU_RAS              = BIT(7),
	BIT_SMMU_TBU_PMU              = BIT(8),
};

#define VEU_IRQ_WB_DONE_UNMASK    (~0x50)
#define VEU_DBG_IRQ_UNMASK    (~0x3)

void veu_hw_init(struct veu_data *priv);
int veu_smmu_init(struct veu_data *priv);

void veu_smmu_hw_init(struct veu_data *priv);
void veu_smmu_hw_deinit(struct veu_data *priv);

int veu_hw_sys_top_func_set(struct veu_data *priv, struct dpu_hw_veu_sys_top_config *core);
int veu_hw_ctl_top_common_set(struct veu_data *priv, struct dpu_hw_ctl_top_config *core);
int veu_hw_ctl_top_func_set(struct veu_data *priv, struct dpu_hw_ctl_top_config *core);
int veu_hw_scene_ctl_common_set(struct veu_data *priv, struct dpu_hw_scene_ctl_config *core);
int veu_hw_scene_ctl_func_set(struct veu_data *priv, struct dpu_hw_scene_ctl_config *core);

extern const struct veu_reg_offset veu_reg_o3;
extern const struct veu_ops veu_ops_o3;

#endif /* _VEU_HW_CONFIG_H_ */
