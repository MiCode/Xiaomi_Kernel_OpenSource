// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include "xrisp_com_top.h"

const struct xrisp_com_submodule xrisp_com_modules[] = {
	{ "cam-log", xrisp_log_init, xrisp_log_exit },
	{ "cam-io-mgr", xrisp_io_mgr_init, xrisp_io_mgr_exit },
	{ "cam-sensorgroup", xrisp_sensor_group_init, xrisp_sensor_group_exit },
};

static int __init xrisp_com_init(void)
{
	int ret = 0;
	int i = 0;

	pr_info("xrisp com sub_init.");

	for (i = 0; i < ARRAY_SIZE(xrisp_com_modules); i++) {
		pr_info("xrisp com register %s driver start",
			 xrisp_com_modules[i].submodule_name);
		ret = xrisp_com_modules[i].sub_init();
		if (ret) {
			pr_err("xrisp com module %s sub_init fail",
				xrisp_com_modules[i].submodule_name);
			goto modules_exit;
		}
	}
	pr_info("xrisp com sub_init finish.");
	return 0;

modules_exit:
	for (--i; i >= 0; i--)
		xrisp_com_modules[i].sub_exit();

	return ret;
}

static void __exit xrisp_com_exit(void)
{
	int i = 0;

	pr_info("xrisp com sub_exit");

	for (i = ARRAY_SIZE(xrisp_com_modules) - 1; i >= 0; i--)
		xrisp_com_modules[i].sub_exit();

	pr_info("xrisp com sub_exit finish");
}

module_init(xrisp_com_init);
module_exit(xrisp_com_exit);

MODULE_LICENSE("GPL");
