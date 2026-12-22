/* SPDX-License-Identifier: GPL-2.0-or-later
 *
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
#ifndef _HPC_BOOT_EXPORT_H_
#define _HPC_BOOT_EXPORT_H_

#include <linux/types.h>

/**
 * @file xr_hpc_boot_interface.h
 * @brief HPC (High Performance Computing) Device Boot Interface Header
 *
 * This file defines external interface functions for HPC device boot, shutdown,
 * and status query operations. These interfaces allow other kernel modules or
 * userspace programs to control the lifecycle of HPC devices.
 */

/* External interface declarations */

/**
 * @brief Boot the HPC device
 *
 * @return int Operation result
 *         - 0: Boot successful
 *         - Negative value: Boot failed, returns error code
 */
int hpc_boot_device(void);

/**
 * @brief Shutdown the HPC device
 *
 * This function safely shuts down the HPC device. It stops device operation,
 * releases resources, and puts the device into a low-power state.
 *
 * @return int Operation result
 *         - 0: Shutdown successful
 *         - Negative value: Shutdown failed, returns error code
 */
int hpc_shutdown_device(void);

/**
 * @brief Check if HPC device is booted
 *
 * This function queries the current status of the HPC device to determine
 * if it has been successfully booted and is in a working state.
 *
 * @return bool Device status
 *         - true: Device is booted
 *         - false: Device is not booted
 */
bool hpc_is_device_booted(void);

/**
 * @brief Send cancel event to specified process
 *
 * This function sends a cancel/interrupt event to a specific process running
 * on the HPC device, typically used to terminate or pause executing tasks.
 *
 * @param pid Target process ID
 * @return int Operation result
 *         - 0: Event sent successfully
 *         - Negative value: Failed to send event, returns error code
 */
int xr_hpc_cancel_pid(uint32_t pid);

#endif /* _HPC_BOOT_EXPORT_H_ */
