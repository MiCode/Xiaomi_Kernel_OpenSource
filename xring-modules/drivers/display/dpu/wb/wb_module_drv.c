// SPDX-License-Identifier: GPL-2.0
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

#include <linux/module.h>
#include <linux/platform_device.h>

/* Interface declaration, and use it in the main DRM process */
#include "dpu_module_drv.h"
#include "wb_log.h"

#ifdef CONFIG_XUPE_WB_ENABLE
#include "xupe/xupe_wb_core.h"
#endif

#ifdef CONFIG_VEU_WB_ENABLE
#include "veu/veu_wb_core.h"
#endif

/**
 * wb_module_init - Module initialization
 *
 * Return: 0 on success, negative error code on failure
 */
int __init wb_module_init(void)
{
	int ret;

	WB_INFO("Module initializing...");

#ifdef CONFIG_XUPE_WB_ENABLE
	/* Register XUPE driver */
	ret = xupe_wb_drv_register();
	if (ret) {
		WB_ERROR("Failed to register XUPE driver: %d", ret);
		return ret;
	}
#endif

#ifdef CONFIG_VEU_WB_ENABLE
	/* Register VEU driver */
	ret = veu_wb_drv_register();
	if (ret) {
		WB_ERROR("Failed to register VEU driver: %d", ret);
		xupe_wb_drv_unregister();
		return ret;
	}
#endif

	WB_INFO("Module initialized successfully");
	return 0;
}

/**
 * wb_module_exit - Module cleanup
 */
void __exit wb_module_exit(void)
{
	WB_INFO("Module exiting...");

#ifdef CONFIG_VEU_WB_ENABLE
	veu_wb_drv_unregister();
#endif

#ifdef CONFIG_XUPE_WB_ENABLE
	xupe_wb_drv_unregister();
#endif

	WB_INFO("Module exited");
}
