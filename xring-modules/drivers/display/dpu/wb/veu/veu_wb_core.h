/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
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

#ifndef _VEU_WB_CORE_H_
#define _VEU_WB_CORE_H_

#include "display/xring_wb.h"

#include "wb_log.h"
#include "wb_core.h"

#include "config/veu_config_common.h"

/* Forward declarations */
struct wb_mem_info;
struct wb_irq_info;
struct wb_clk_mgr;
struct wb_power_mgr;

#define IS_POLL_READ_ENABLE(priv) \
	((priv)->plat_cfg && (priv)->plat_cfg->ops && (priv)->plat_cfg->ops->irq_hw_check)

#define VEU_MMU_NOC_DUMP_MASTER_NUM (2)

/**
 * struct veu_data - VEU Core driver data structure
 *
 * This structure contains all the essential data for VEU driver operation,
 * including hardware resources, power management, frame processing, and debug support.
 *
 * @pdev: Platform device for VEU driver
 *
 * Hardware Resources:
 * @mem_info: hw mem info for VEU
 * @irq_info: IRQ information for VEU (from device tree)
 *
 * Power Management:
 * @clk_mgr: Clocks for VEU clock control
 * @power_mgr: Power manager for VEU regulator supplies
 * @is_power_on: Flag indicating VEU power status
 * @pm_dev: Runtime PM device
 *
 * Frame Processing:
 * @node_id: Array of command list node IDs
 * @cmdlist_frame_id: Current frame command list ID
 * @cmdlist_node_count: Number of command list nodes from HAL
 *
 * @plat_cfg: hardware config for different platform
 *
 * @device_initialized: Flag to prevent repeated driver probe
 */
struct veu_data {
	/* Platform device */
	struct platform_device *pdev;

	/* Hardware resources */
	struct wb_mem_info mem_info;
	struct wb_irq_info irq_info;

	/* Power management */
	struct wb_clk_mgr clk_mgr;
	struct wb_power_mgr power_mgr;
	bool is_power_on;
	struct device *pm_dev;

	/* Frame processing */
	s64 node_id[CMDLIST_CH_MAX_NODE_COUNT];
	s64 cmdlist_frame_id;
	int cmdlist_node_count;

	bool drm_enable;

	const struct veu_platform_config *plat_cfg;

	bool device_initialized;

	bool dbg_irq_enable;

	/* SMMU fault dump */
	struct work_struct mmu_dump_work;
	uint64_t fault_tlb_pa[VEU_MMU_NOC_DUMP_MASTER_NUM];
	u64 fault_ts;
	u64 fault_frame_no;
};

static inline struct veu_data *to_veu_data(struct wb_irq_info *irq_info)
{
	return container_of(irq_info, struct veu_data, irq_info);
}

int veu_wb_drv_register(void);
void veu_wb_drv_unregister(void);

#endif /* _VEU_WB_CORE_H_ */
