/* SPDX-License-Identifier: GPL-2.0-only */
/*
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

#ifndef _XUPE_WB_CORE_H_
#define _XUPE_WB_CORE_H_
#include "display/xring_wb.h"
#include "wb_core.h"
#include "wb_log.h"
#include "dpu_reg_ops.h"

/* Forward declarations */
struct wb_mem_info;
struct wb_irq_info;
struct wb_clk_mgr;
struct wb_power_mgr;
struct xupe_data;

enum xupe_hw_blk_index {
	HW_BLK_SCENE_CTL = 0,
	HW_BLK_CTL_TOP,
	HW_BLK_VEU_TOP,
	HW_BLK_MIXER,
	HW_BLK_WDMA,
	HW_BLK_RDMA,
	HW_BLK_RDMA_TOP,
	HW_BLK_CMDLIST_TOP,
	HW_BLK_MAX
};

/**
 * struct xupe_hw_ops - XUPE hardware operation interface
 *
 * This structure defines the hardware operation interfaces for XUPE,
 * which are implemented by different platform versions.
 *
 * @init: Initialize XUPE hardware
 * @deinit: Deinitialize XUPE hardware
 * @irq_enable: Enable XUPE interrupt
 * @irq_disable: Disable XUPE interrupt
 * @irq_handler: XUPE interrupt handler
 * @power_on: Power on XUPE
 * @power_off: Power off XUPE
 * @smmu_init: Initialize XUPE SMMU
 * @smmu_deinit: Deinitialize XUPE SMMU
 * @trigger_start_pre: Pre-processing before XUPE trigger start
 * @trigger_start: Start XUPE trigger
 * @regs_dump: Dump XUPE registers
 */
struct xupe_hw_ops {
	int (*init)(struct xupe_data *xupe_data);
	void (*deinit)(struct xupe_data *xupe_data);

	int (*irq_enable)(struct xupe_data *xupe_data);
	void (*irq_disable)(struct xupe_data *xupe_data);
	irqreturn_t (*irq_handler)(int irq, void *ptr);
	int (*is_wb_done)(struct xupe_data *xupe_data);
	void (*clear_irq_status)(struct xupe_data *xupe_data);

	int (*power_on)(struct xupe_data *xupe_data);
	void (*power_off)(struct xupe_data *xupe_data);

	int (*smmu_init)(struct xupe_data *xupe_data);
	void (*smmu_deinit)(struct xupe_data *xupe_data);

	int (*trigger_start_pre)(struct xupe_data *xupe_data, bool enable);
	int (*trigger_start)(struct xupe_data *xupe_data, bool enable);
	int (*regs_dump)(struct xupe_data *xupe_data);
};

/**
 * struct xupe_data - XUPE Core driver data structure
 *
 * This structure contains all the essential data for XUPE driver operation,
 * including hardware resources, power management, frame processing, and debug support.
 *
 * @pdev: Platform device for XUPE driver
 *
 * Hardware Resources:
 * @mem_info: hw mem info for XUPE
 * @irq_info: IRQ information for XUPE (from device tree)
 *
 * Power Management:
 * @clk_mgr: Clocks for XUPE clock control
 * @power_mgr: Power manager for XUPE regulator supplies
 * @is_power_on: Flag indicating XUPE power status
 * @pm_dev: Runtime PM device
 *
 * Frame Processing:
 * @node_id: Array of command list node IDs
 * @cmdlist_frame_id: Current frame command list ID
 * @cmdlist_node_count: Number of command list nodes from HAL
 *
 * @device_initialized: Flag to prevent repeated driver probe
 */
struct xupe_data {
	/* Platform device */
	struct platform_device *pdev;

	/* Hardware resources */
	struct wb_mem_info mem_info;
	struct wb_irq_info irq_info;

	struct dpu_hw_blk xupe_hw_blks[HW_BLK_MAX];
	int hw_blk_count; /* Count of hw_blk instances */

	/* Hardware operation interface */
	const struct xupe_hw_ops *hw_ops;

	/* Power management */
	struct wb_clk_mgr clk_mgr;
	struct wb_power_mgr power_mgr;
	bool is_power_on;
	struct device *pm_dev;

	/* Frame processing */
	struct mutex present_lock;
	s64 node_id[CMDLIST_CH_MAX_NODE_COUNT];
	s64 cmdlist_frame_id;
	int cmdlist_node_count;
	/*
	 * Bit field indicating whether a cmdlist node is the last node of a stripe.
	 * Bit position represents the cmdlist node index (0-based).
	 * Value 1 indicates the node is the last node of the stripe.
	 * Value 0 indicates the node is not the last node of the stripe.
	 */
	u32 stripe_last_node_mask;
	/*
	 * Each bit represents an enabled cmdlist channel.
	 * Total 8 channels:
	 *   bit[5:0] - RCH channels
	 *   bit[7:6] - CMPS channels
	 */
	u16 cmdlist_channels;

	bool device_initialized;
};

int xupe_wb_drv_register(void);
void xupe_wb_drv_unregister(void);

/* Hardware operation interface registration */
int xupe_register_hw_ops(struct xupe_data *xupe_data, const struct xupe_hw_ops *ops);
void xupe_unregister_hw_ops(struct xupe_data *xupe_data);
#endif /* _XUPE_WB_CORE_H_ */
