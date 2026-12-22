// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/arm-smccc.h>
#include <linux/version.h>
#include <soc/xring/flowctrl.h>
#include "flowctrl_internal.h"

#undef pr_fmt
#define pr_fmt(fmt) "[flowctrl]:%s:%d " fmt, __func__, __LINE__


/**
 * xring_flowctrl_device_suspend - Suspend callback from the OS.
 *
 * @dev:  The device to suspend
 *
 * This is called by Linux when the device should suspend.
 *
 * Return: A standard Linux error code on failure, 0 otherwise.
 */
static int xring_flowctrl_device_suspend(struct device *dev)
{
	pr_debug("save perf reg val\n");
	if (!dev)
		return -ENODEV;

	return 0;
}

/**
 * xring_flowctrl_device_resume - Resume callback from the OS.
 *
 * @dev:  The device to resume
 *
 * This is called by Linux when the device should resume from suspension.
 *
 * Return: A standard Linux error code
 */
static int xring_flowctrl_device_resume(struct device *dev)
{
	if (!dev)
		return -ENODEV;

	// reg cfg code start ....
	xring_flowctrl_center_cfg();

	pr_info("resume cfg done.\n");
	return 0;
}

static int xring_flowctrl_pdev_probe(struct platform_device *pdev)
{

	xr_flowctrl_init(pdev);

	xring_flowctrl_center_cfg();

	pr_notice("ioremap and get cfg table done! enable flowctrl\n");
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
static int xring_flowctrl_pdev_remove(struct platform_device *pdev)
{
	xr_flowctrl_uninit();

	return 0;
}
#else
static void xring_flowctrl_pdev_remove(struct platform_device *pdev)
{
	xr_flowctrl_uninit();
}
#endif

/* The power management operations for the platform driver.
 */
static const struct dev_pm_ops xring_flowctrl_dev_pm_ops = {
	.suspend = xring_flowctrl_device_suspend,
	.resume = xring_flowctrl_device_resume,
};

static const struct of_device_id flowctrl_of_match[] = {
	{ .compatible = "xring,perf_flowctrl", },
	{ /* sentinel */ }
};

MODULE_DEVICE_TABLE(of, flowctrl_of_match);

static struct platform_driver xring_flowctrl_platform_driver = {
	.probe = xring_flowctrl_pdev_probe,
	.remove = xring_flowctrl_pdev_remove,
	.driver = {
			.name = "perf_flowctrl",
			.owner = THIS_MODULE,
			.of_match_table = of_match_ptr(flowctrl_of_match),
			.pm = &xring_flowctrl_dev_pm_ops,
		},
};

module_platform_driver(xring_flowctrl_platform_driver);

MODULE_DESCRIPTION("X-RingTek flowctrl driver");
MODULE_LICENSE("GPL v2");
