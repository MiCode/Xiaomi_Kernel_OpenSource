// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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
#include "xrisp_clk.h"
#include <linux/clk.h>
#include <linux/clkdev.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/version.h>
#include <linux/platform_device.h>
#include "debug/xrisp_clk_debug.h"

static int xrisp_clk_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	int ret = 0;
	const void *data = of_device_get_match_data(dev);
	unsigned long type = 0;

	memcpy(&type, &data, sizeof(unsigned long));
	if (type >= XRISP_CLK_MAX_BASECRG) {
		xrisp_clkerr("invalid xr clk base enum: %lu\n", type);
		return -EINVAL;
	}

	/* parse clk reg base address */
	ret = xrisp_crg_base_address_init(pdev, type);

	return ret;
}

static void xrisp_clk_remove(struct platform_device *pdev)
{
	xrisp_clkinfo("Clk Driver Remove!\n");
}

static const struct of_device_id xrisp_clk_of_match[] = {
	{ .compatible = "xrisp,clk_media2_crg", .data = (void *)XRISP_CLK_MEDIA2CRG },
	{ .compatible = "xrisp,clk_isp_crg",    .data = (void *)XRISP_CLK_ISPCRG },
	{ .compatible = "xrisp,clk_isp_mcu",    .data = (void *)XRISP_CLK_ISPMCU },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, xrisp_clk_of_match);

static struct platform_driver xrisp_clk_driver = {
	.probe = xrisp_clk_probe,
	.remove = xrisp_clk_remove,
	.driver = {
		.name = "xrisp-clk-base",
		/*
		 * Disable bind attributes: clocks are not removed and
		 * reloading the driver will crash or break devices.
		 */
		.suppress_bind_attrs = true,
		.of_match_table = of_match_ptr(xrisp_clk_of_match),
	},
};

static int xrisp_clocks_init(void)
{
	int ret;

	ret = platform_driver_register(&xrisp_hw_clk_driver);
	if (ret) {
		pr_err("xrisp hw clocks register failed: %d\n", ret);
		return ret;
	}
	return 0;
}

static int xrisp_clocks_exit(void)
{
	platform_driver_unregister(&xrisp_hw_clk_driver);
	return 0;
}

static int __init xrisp_clk_init(void)
{
	int ret;

	/* parse crg base address and provide for other c file */
	ret = platform_driver_register(&xrisp_clk_driver);
	if (ret) {
		pr_err("platform_driver_register failed: %d\n", ret);
		return ret;
	}

	/* clk debug function init,need to be called after base address parsed */
	ret = xrisp_clk_debug_init();
	if (ret) {
		xrisp_clkerr("clk debug init fail,ret=%d\n", ret);
		return ret;
	}

	/* register all clock reg-info to kernel */
	ret = xrisp_clocks_init();
	if (ret) {
		xrisp_clkerr("xrisp clocks init, ret=%d\n", ret);
		return ret;
	}

	return ret;
}
module_init(xrisp_clk_init);

static void __exit xrisp_clk_exit(void)
{
	xrisp_clocks_exit();
	/* remove 'clock' debug directory if it exists */
	xrisp_clk_debug_exit();
	/* unregister clk platform driver */
	platform_driver_unregister(&xrisp_clk_driver);
}
module_exit(xrisp_clk_exit);

MODULE_SOFTDEP("pre: xr-clk");
MODULE_AUTHOR("dongjunbo <dongjunbo@xiaomi.com>");
MODULE_DESCRIPTION("Xrisp Clock Driver");
MODULE_LICENSE("GPL v2");
