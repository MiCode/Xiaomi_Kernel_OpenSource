// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/limits.h>
#include "../xr_soc_tm.h"

int xr_thermal_sysfs_setup(struct xr_thermal_data *data)
{
	struct class *class;

	/* create thermal class */
	class = class_create("xr_thermal");
	if (IS_ERR(class)) {
		pr_err("sysfs class create error\n");
		return (int)PTR_ERR(class);
	}
	data->class = class;

	/* create lpc device*/
	if (xr_thermal_lpc_sysfs_setup(data))
		pr_err("lpc sysfs create error\n");

	/* create xctrl device*/
	if (xr_thermal_xctrl_sysfs_setup(data))
		pr_err("xctrl sysfs create error\n");

	/* create bcl device*/
	if (xr_thermal_bcl_sysfs_setup(data))
		pr_err("bcl sysfs create error\n");

	return 0;
}

int xr_thermal_sysfs_teardown(struct xr_thermal_data *data)
{
	xr_thermal_bcl_sysfs_teardown(data);
	xr_thermal_xctrl_sysfs_teardown(data);
	xr_thermal_lpc_sysfs_teardown(data);
	class_destroy(data->class);
	return 0;
}
