// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "top", __func__, __LINE__

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/platform_device.h>

#include "xrisp_top.h"
#include "xrisp_debug.h"

const struct xrisp_driver_submodule xrisp_driver_modules[] = {
	{ "cam-sysfs", xrisp_sysfs_init, xrisp_sysfs_exit },
	{ "cam-isp-clk", xrisp_clk_init, xrisp_clk_exit },
	{ "cam-isp-rgltr", xrisp_regulator_init, xrisp_regulator_exit },
	{ "cam-remote-proc", xrisp_rproc_init, xrisp_rproc_exit },
	{ "cam-buffer-manager", xrisp_cbm_init, xrisp_cbm_exit },
	{ "cam-ipcm", xrisp_ipcm_init, xrisp_ipcm_exit },
	{ "cam-ipcm-rpc", xrisp_rpc_init, xrisp_rpc_exit },
	{ "cam-sensor", xrisp_sensor_init, xrisp_sensor_exit },
	{ "cam_privacy_led", xrisp_privacy_led_init, xrisp_privacy_led_exit},
	{ "cam-csiphy", xrisp_csiphy_init, xrisp_csiphy_exit },
	{ "cam-parklens", xrisp_parklens_init, xrisp_parklens_exit },
	{ "edr-ipc", xrisp_edr_ipc_init, xrisp_edr_ipc_exit },
	{ "edr-ramlog", xring_edr_ramlog_init, xring_edr_ramlog_exit },
	{ "edr-wdt", xring_edr_wdt_init, xring_edr_wdt_exit },
	{ "edr-fatal", xring_fatal_monitor_init, xring_fatal_monitor_exit },
	{ "xrisp-aoc", xrisp_aoc_init, xrisp_aoc_exit },
	{ "cam-device-manager", xrisp_cdm_init, xrisp_cdm_exit },
};

const unsigned int xrisp_driver_modules_size = ARRAY_SIZE(xrisp_driver_modules);

static int __init xrisp_init(void)
{
	int ret = 0;
	int i = 0;

	pr_debug("xrisp init");

	for (i = 0; i < ARRAY_SIZE(xrisp_driver_modules); i++) {
		pr_debug("register %s driver start",
			 xrisp_driver_modules[i].submodule_name);
		ret = xrisp_driver_modules[i].submodule_init();
		if (ret) {
			pr_err("xrisp module %s init fail",
				xrisp_driver_modules[i].submodule_name);
			goto modules_exit;
		}
	}
	pr_debug("xrisp init finish");
	return 0;

modules_exit:
	for (--i; i >= 0; i--)
		xrisp_driver_modules[i].submodule_exit();

	return ret;
}

static void __exit xrisp_exit(void)
{
	int i = 0;

	pr_debug("xrisp exit");

	for (i = ARRAY_SIZE(xrisp_driver_modules) - 1; i >= 0; i--)
		xrisp_driver_modules[i].submodule_exit();

	pr_debug("xrisp exit finish");
}

module_init(xrisp_init);
module_exit(xrisp_exit);

MODULE_SOFTDEP("pre: xrisp_clk xrisp_ldo xrisp_com");
#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
MODULE_IMPORT_NS("DMA_BUF");
#else
MODULE_IMPORT_NS(DMA_BUF);
#endif
MODULE_DESCRIPTION("x-ring isp driver");
MODULE_LICENSE("GPL v2");
