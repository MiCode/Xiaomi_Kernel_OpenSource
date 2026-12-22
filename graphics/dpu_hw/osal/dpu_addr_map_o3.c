/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026-2026 XRing Technologies Co., Ltd.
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

#include "dpu_addr_map.h"
#include "dpu_osal.h"
#include "ops_o3/dpu_platform_reg_info.h"

static const struct dpu_addr_config_entry g_addr_config_o3[] = {
	{
		.type = MAPPING_TYPE_DPU,
		.paddr = DPU_BASE_ADDR,
		.size = DPU_BASE_SIZE,
		.hw_blk = &g_dpu_hw,
		.name = "DPU_BASE"
	},
	{
		.type = MAPPING_TYPE_PERI_CRG,
		.paddr = PERI_CRG_ADDR,
		.size = PERI_CRG_SIZE,
		.hw_blk = &g_peri_crg_hw,
		.name = "PERI_CRG"
	},
	{
		.type = MAPPING_TYPE_PCTRL,
		.paddr = PCTRL_ADDR,
		.size = PCTRL_SIZE,
		.hw_blk = &g_pctrl_hw,
		.name = "PCTRL"
	},
	{
		.type = MAPPING_TYPE_MEDIA1_CRG,
		.paddr = MEDIA1_CRG_ADDR,
		.size = MEDIA1_CRG_SIZE,
		.hw_blk = &g_media1_crg_hw,
		.name = "MEDIA1_CRG"
	},
	{
		.type = MAPPING_TYPE_MEDIA1_CTRL,
		.paddr = MEDIA1_CTRL_ADDR,
		.size = MEDIA1_CTRL_SIZE,
		.hw_blk = &g_media1_ctrl_hw,
		.name = "MEDIA1_CTRL"
	},
	{
		.type = MAPPING_TYPE_MEDIA1_SYS_CTRL,
		.paddr = MEDIA1_SYS_CTRL_BASE,
		.size = MEDIA1_SYS_CTRL_SIZE,
		.hw_blk = &g_media1_sys_ctrl_hw,
		.name = "MEDIA1_SYS_CTRL"
	},
	{
		.type = MAPPING_TYPE_LPIS_ACTRL,
		.paddr = LPIS_ACTRL_ADDR,
		.size = LPIS_ACTRL_SIZE,
		.hw_blk = &g_lpis_actrl_hw,
		.name = "LPIS_ACTRL"
	},
	{
		.type = MAPPING_TYPE_HSS1_CRG,
		.paddr = HSS1_CRG_ADDR,
		.size = HSS1_CRG_SIZE,
		.hw_blk = &g_hss1_crg_hw,
		.name = "HSS1_CRG"
	},
	{
		.type = MAPPING_TYPE_DPU_DVFS,
		.paddr = DPU_DVFS_ADDR,
		.size = DPU_DVFS_SIZE,
		.hw_blk = &g_dpu_dvfs_hw,
		.name = "DPU_DVFS"
	},
};

const struct dpu_addr_config_entry *dpu_addr_get_config_table(size_t *table_size)
{
	if (table_size)
		*table_size = sizeof(g_addr_config_o3) / sizeof(g_addr_config_o3[0]);

	return g_addr_config_o3;
}
