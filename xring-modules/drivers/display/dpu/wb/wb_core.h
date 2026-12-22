/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#ifndef _WB_CORE_H_
#define _WB_CORE_H_

#include <linux/ktime.h>
#include <linux/mutex.h>
#include <linux/platform_device.h>
#include <linux/clk.h>
#include <linux/regulator/consumer.h>
#include "dksm_chrdev.h"
#include "wb_log.h"

/**
 * enum wb_backend_type - Defines the type of the writeback hardware backend.
 *
 * This enumeration is used to distinguish between different hardware
 * implementations (e.g., VEU, XUPE) that the core driver can interact with.
 */
enum wb_backend_type {
	WB_BACKEND_XUPE = 0,
	WB_BACKEND_VEU,
	WB_BACKEND_MAX,
};

/**
 * struct wb_mem_info - Describes a mapped memory region.
 * @name: The name of the memory region (e.g., from device tree).
 * @base: The kernel virtual address after ioremap.
 * @addr: The physical base address of the region.
 * @iomem_len: The length of the memory region.
 */
struct wb_mem_info {
	const char *name;
	void __iomem *base;
	uint32_t addr;
	uint32_t iomem_len;
};

/**
 * struct wb_irq_info - Generic interrupt management structure.
 *
 * Encapsulates all information required for handling writeback completion
 * interrupts, particularly the wait queue and flag for synchronization.
 *
 * @name: Name of the interrupt, used for lookup in the device tree.
 * @irq_id: The registered IRQ number.
 * @frm_done_wq: Wait queue used to block the 'present' function until the
 *               frame completion ISR is triggered.
 * @frm_done_flag: The completion flag. Set to 1 in the ISR and checked by the
 *                 'present' function to confirm completion.
 * @timeout_threshold: platform gets value(waiting-time for writeback done isr) from its own dts,
 *                     default value is 5000ms(in case undefined in dts).
 * @isr_fnc: Function pointer to the backend-specific Interrupt Service Routine.
 */
struct wb_irq_info {
	const char *name;
	int irq_id;
	wait_queue_head_t frm_done_wq;
	int frm_done_flag;
	u32 timeout_threshold;

	irqreturn_t (*isr_fnc)(int irq, void *ptr);
};

/**
 * struct clock_info - Describes a single clock resource.
 * @name: Clock name, corresponding to 'clock-names' in the device tree.
 * @rates: An array of available frequency rates in Hz.
 * @num_rates: The number of available frequency rates.
 * @clk: Pointer to the kernel 'struct clk'.
 */
struct clock_info {
	const char *name;
	u32 *rates;
	int num_rates;
	struct clk *clk;
};

/**
 * struct wb_clk_mgr - Manages all clock resources for a writeback device.
 * @num_clocks: The number of clocks managed by this structure.
 * @clocks: An array of clock_info structures.
 * @perf_level: The current performance level index, which typically corresponds
 *              to an index in the 'rates' array of the core clock.
 */
struct wb_clk_mgr {
	int num_clocks;
	struct clock_info *clocks;
	int perf_level;
};

/**
 * struct regulator_info - Describes a single regulator resource.
 * @name: Name of the regulator supply (e.g., "vdd-core").
 * @handler: Pointer to the kernel 'struct regulator'.
 */
struct regulator_info {
	const char *name;
	struct regulator *handler;
};

/**
 * struct wb_power_mgr - Manages all power resources for a writeback device.
 * @num_supplies: The number of regulator supplies managed.
 * @wb_supplies: An array of regulator_info structures.
 */
struct wb_power_mgr {
	int num_supplies;
	struct regulator_info *wb_supplies;
};

/**
 * struct wb_backend_ops - Operations for a writeback backend implementation.
 *
 * This is the "contract" that a backend driver must implement. The core layer
 * uses these function pointers to call hardware-specific functionality.
 *
 * @set_perf_level: Sets the performance level of the hardware.
 * @backend_data: Pointer to the backend's private data structure.
 * @perf_level: The performance level index, usually corresponding to a
 *              clock frequency defined in the device tree. Level 0 is
 *              typically the lowest power state.
 * Return: 0 on success, or a negative error code on failure.
 *
 * @present: Executes a single writeback operation. This function must handle
 *           the entire process from acquiring buffers, configuring hardware,
 *           to initiating the operation and waiting for completion.
 * @backend_data: Pointer to the backend's private data structure.
 * @frame: Pointer to a 'struct frame_info' containing all frame details
 *         (e.g., buffer fd, resolution, format) from userspace.
 * Return: 0 on success, or a negative error code (e.g., -ETIMEDOUT, -EINVAL)
 *         on failure.
 */
struct wb_backend_ops {
	int32_t (*set_perf_level)(void *backend_data, int perf_level);
	int32_t (*present)(void *backend_data, void *frame);
};

/**
 * struct wb_device - The core writeback device abstraction.
 *
 * Each hardware backend (e.g., VEU, XUPE) must create and initialize an
 * instance of this structure. It connects the generic character device
 * interface and power management logic with the backend-specific implementation.
 *
 * Lifecycle:
 * 1. Allocated and initialized in the backend driver's probe function.
 * 2. Registered with the core layer via wb_device_create().
 * 3. Unregistered in the backend driver's remove function via
 *    wb_device_destroy().
 *
 * @chrdev: The character device instance that handles ioctl calls from
 *          userspace.
 * @name: The name of the writeback device (e.g., "xring-wb-xupe",
 *        "xring-wb-veu"). Used for identification and debugging.
 * @index: A unique index for the device, used to distinguish multiple
 *         writeback instances.
 * @ref_cnt: A reference counter for runtime power management (Runtime PM).
 *           The device is powered on when the count goes from 0 to 1, and
 *           powered off when it goes from 1 to 0.
 * @backend_type: The type of the backend (from enum wb_backend_type).
 * @backend_ops: A pointer to the backend's implemented operations. This is
 *               filled by the backend driver during its probe sequence.
 * @backend_data: A void pointer to the backend's private data structure. The
 *                core layer passes this as the first argument when invoking
 *                any function in @backend_ops.
 * @lock: A mutex to protect against concurrent access to the device,
 *        especially for the 'present' operation.
 * @is_powered_on: A flag indicating the current power state of the device,
 *                 managed by Runtime PM.
 * @pdev: A pointer to the platform_device.
 * @pm_dev: The device pointer used for Runtime PM operations.
 */
struct wb_device {
	struct dksm_chrdev chrdev;
	const char *name;

	uint32_t index;
	atomic_t ref_cnt;

	enum wb_backend_type backend_type;
	struct wb_backend_ops *backend_ops;
	void *backend_data;

	struct mutex lock;
	bool is_powered_on;

	struct platform_device *pdev;
	struct device *pm_dev;
};

static inline struct wb_device *to_wb_device(struct cdev *cdev)
{
	struct dksm_chrdev *chrdev;

	chrdev = to_dksm_chrdev(cdev);
	return container_of(chrdev, struct wb_device, chrdev);
}

int wb_iomem_remap(struct platform_device *pdev, const char *name, struct wb_mem_info *out_info);
int wb_parse_irq_from_dt(struct platform_device *pdev, const char *name, struct wb_irq_info *out_info);
int wb_init_isr(struct platform_device *pdev, struct wb_irq_info *irq_info);
void wb_free_isr(struct wb_irq_info *irq_info);
int wb_parse_clocks_from_dt(struct platform_device *pdev, struct wb_clk_mgr *clk_mgr);
int wb_parse_regulator_from_dt(struct platform_device *pdev, struct wb_power_mgr *power_mgr);
int32_t wb_power_mgr_on(struct wb_power_mgr *power_mgr);
int32_t wb_power_mgr_off(struct wb_power_mgr *power_mgr);

/* Character device operations */
int wb_device_create(struct wb_device *wb_dev);
int wb_device_destroy(struct wb_device *wb_dev);

/* Core operations */
int32_t wb_set_perf_level(struct wb_device *wb_dev, void __user *argp);
int32_t wb_present(struct wb_device *wb_dev, void __user *argp);

#endif
