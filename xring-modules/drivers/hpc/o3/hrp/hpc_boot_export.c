// SPDX-License-Identifier: GPL-2.0-or-later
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
#include <linux/module.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include "hpc_internal.h"
#include "soc/xring/xr_hpc_boot_interface.h"

static struct hpc_device *g_hpc_device;

struct hpc_device *hpc_get_device(void)
{
	return g_hpc_device;
}

int hpc_boot_device(void)
{
	struct hpc_device *hdev = hpc_get_device();

	if (!hdev) {
		pr_err("HPC device not initialized\n");
		return -ENODEV;
	}

	return hdev_boot(hdev);
}
EXPORT_SYMBOL_GPL(hpc_boot_device);

int hpc_shutdown_device(void)
{
	struct hpc_device *hdev = hpc_get_device();

	if (!hdev) {
		pr_err("HPC device not initialized\n");
		return -ENODEV;
	}

	return hdev_shutdown(hdev);
}
EXPORT_SYMBOL_GPL(hpc_shutdown_device);

bool hpc_is_device_booted(void)
{
	struct hpc_device *hdev = hpc_get_device();

	if (!hdev) {
		pr_err("HPC device not initialized\n");
		return false;
	}

	return hdev_booted(hdev);
}
EXPORT_SYMBOL_GPL(hpc_is_device_booted);

void hpc_set_device(struct hpc_device *hdev)
{
	g_hpc_device = hdev;
}

void hpc_clear_device(void)
{
	g_hpc_device = NULL;
}
