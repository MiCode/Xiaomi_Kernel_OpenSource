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

#ifndef _DPU_ADDR_MAP_H_
#define _DPU_ADDR_MAP_H_

#include "dpu_osal.h"

extern struct dpu_hw_blk_reg_map g_dpu_hw;
extern struct dpu_hw_blk_reg_map g_media1_crg_hw;
extern struct dpu_hw_blk_reg_map g_peri_crg_hw;
extern struct dpu_hw_blk_reg_map g_media1_lpctrl_ft_hw;
extern struct dpu_hw_blk_reg_map g_pctrl_hw;
extern struct dpu_hw_blk_reg_map g_lpis_actrl_hw;
extern struct dpu_hw_blk_reg_map g_media1_ctrl_hw;
extern struct dpu_hw_blk_reg_map g_hss1_crg_hw;
extern struct dpu_hw_blk_reg_map g_dpu_dvfs_hw;
extern struct dpu_hw_blk_reg_map g_media1_sys_ctrl_hw;

typedef enum {
	MAPPING_TYPE_DPU = 0,
	MAPPING_TYPE_DPU_DVFS,
	MAPPING_TYPE_PERI_CRG,
	MAPPING_TYPE_PCTRL,
	MAPPING_TYPE_LPCTRL,
	MAPPING_TYPE_MEDIA1_CRG,
	MAPPING_TYPE_MEDIA1_CTRL,
	MAPPING_TYPE_MEDIA1_SYS_CTRL,
	MAPPING_TYPE_LPIS_ACTRL,
	MAPPING_TYPE_HSS1_CRG,
	MAPPING_TYPE_MEDIA1_LPCTRL_FT_HW,

	MAPPING_TYPE_MAX
} dpu_addr_type_t;

struct dpu_addr_config_entry {
	uint32_t type;
	uint32_t paddr;
	size_t size;
	struct dpu_hw_blk_reg_map *hw_blk;
	const char *name;
};

struct dpu_addr_mapping {
	uint32_t paddr;
	DPU_IOMEM vaddr;
	size_t size;
	const char *name;
	bool is_mapped;
};

int dpu_hw_addr_map_init(void);

void dpu_hw_addr_map_deinit(void);

const struct dpu_addr_config_entry *dpu_addr_get_config_table(size_t *table_size);

#endif /* _DPU_ADDR_MAP_H_ */