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
struct dpu_platform_addr_config {
	const struct dpu_addr_config_entry *config_table;
	size_t table_size;
};

struct dpu_hw_blk_reg_map g_dpu_hw;
struct dpu_hw_blk_reg_map g_media1_crg_hw;
struct dpu_hw_blk_reg_map g_peri_crg_hw;
struct dpu_hw_blk_reg_map g_media1_lpctrl_ft_hw;
struct dpu_hw_blk_reg_map g_pctrl_hw;
struct dpu_hw_blk_reg_map g_lpis_actrl_hw;
struct dpu_hw_blk_reg_map g_media1_ctrl_hw;
struct dpu_hw_blk_reg_map g_hss1_crg_hw;
struct dpu_hw_blk_reg_map g_dpu_dvfs_hw;
struct dpu_hw_blk_reg_map g_media1_sys_ctrl_hw;

static bool g_initialized;
static struct dpu_platform_addr_config g_platform_config;

int dpu_hw_addr_map_init(void)
{
	const struct dpu_addr_config_entry *config_table;
	const struct dpu_addr_config_entry *config_entry;
	size_t table_size;
	DPU_IOMEM vaddr;
	int i, ret = 0;

	if (g_initialized) {
		return 0;
	}

	config_table = dpu_addr_get_config_table(&table_size);
	if (!config_table || table_size == 0) {
		DPU_ERROR("Failed to get platform configuration\n");
		return -EINVAL;
	}

	g_platform_config.config_table = config_table;
	g_platform_config.table_size = table_size;

	for (i = 0; i < g_platform_config.table_size; i++) {
		config_entry = &g_platform_config.config_table[i];
		if (config_entry->paddr == 0 || config_entry->size == 0) {
			DPU_ERROR("Address type %d (%s) not configured, skipping\n",
					config_entry->type, config_entry->name);
			ret = -EINVAL;
			goto exit;
		}

		REG_MAP(vaddr, config_entry->paddr, config_entry->size);
		if (!vaddr) {
			DPU_ERROR("Failed to map %s (0x%x, size: 0x%zx)\n",
					config_entry->name, config_entry->paddr, config_entry->size);
			ret = -ENOMEM;
			goto exit;
		}

		if (config_entry->hw_blk) {
			config_entry->hw_blk->paddr = config_entry->paddr;
			config_entry->hw_blk->vaddr = vaddr;
			config_entry->hw_blk->size = config_entry->size;
			DPU_DEBUG("Bound %s to global variable at %p\n",
					config_entry->name, config_entry->hw_blk);
		} else {
			DPU_ERROR("No global variable bound for %s (type %d)\n",
					config_entry->name, config_entry->type);
		}

		DPU_DEBUG("Mapped %s: paddr=0x%x -> vaddr=%p (size: 0x%zx)\n",
				config_entry->name, config_entry->paddr, vaddr, config_entry->size);
	}

	g_initialized = true;
	DPU_INFO("DPU address mapping manager initialized\n");
	return 0;

exit:
	dpu_hw_addr_map_deinit();
	return ret;
}

void dpu_hw_addr_map_deinit(void)
{
	const struct dpu_addr_config_entry *config_entry;
	int i;

	if (!g_initialized)
		return;

	for (i = 0; i < g_platform_config.table_size; i++) {
		config_entry = &g_platform_config.config_table[i];
		if (config_entry->hw_blk)
			REG_UNMAP(config_entry->hw_blk->vaddr);
	}
	g_initialized = false;
	DPU_INFO("DPU address mapping manager cleaned up\n");
}
