// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024-2024 XRing Technologies Co., Ltd.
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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <flowctrl_cfg_define.h>
#include "dpu_hw_ub_module_ops.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

#define UB_DPU_PAXC_DISP0_CONFIG_OFFSET 0x048000
#define UB_DPU_PAXC_DISP1_CONFIG_OFFSET 0x04c000

static struct ub_qos_map *g_flow_ub_qos_map = NULL;

void dpu_hw_ub_qos_cfg(void)
{
	if (!g_dpu_hw.vaddr || !g_flow_ub_qos_map) {
		DPU_ERROR("invalid ub init parameters\n");
		return;
	}

	const uint32_t ub_paxc_disp_offset_arr[] = {
		UB_DPU_PAXC_DISP0_CONFIG_OFFSET, UB_DPU_PAXC_DISP1_CONFIG_OFFSET,
	};
	uint32_t i = 0;

	for (i = 0; i < ARRAY_SIZE(ub_paxc_disp_offset_arr); i++) {
		DPU_REG_WRITE_BARE(&g_dpu_hw, ub_paxc_disp_offset_arr[i] +
			g_flow_ub_qos_map[UB_PAXC_DISP_CTRL0_QOS_ID].offset,
			g_flow_ub_qos_map[UB_PAXC_DISP_CTRL0_QOS_ID].val);

		DPU_REG_WRITE_BARE(&g_dpu_hw, ub_paxc_disp_offset_arr[i] +
			g_flow_ub_qos_map[UB_PAXC_DISP_LUT4_QOS_ID].offset,
			g_flow_ub_qos_map[UB_PAXC_DISP_LUT4_QOS_ID].val);

		DPU_REG_WRITE_BARE(&g_dpu_hw, ub_paxc_disp_offset_arr[i] +
			g_flow_ub_qos_map[UB_PAXC_DISP_LUT5_QOS_ID].offset,
			g_flow_ub_qos_map[UB_PAXC_DISP_LUT5_QOS_ID].val);
	}
}

void dpu_hw_ub_module_init(DPU_IOMEM dpu_base)
{
	g_flow_ub_qos_map = (struct ub_qos_map *)xring_flowctrl_get_cfg_table(MST_UB_QOS_ID);

	g_dpu_hw.paddr = DPU_BASE_ADDR;
	g_dpu_hw.size = DPU_BASE_SIZE;
	g_dpu_hw.vaddr = dpu_base;
}
