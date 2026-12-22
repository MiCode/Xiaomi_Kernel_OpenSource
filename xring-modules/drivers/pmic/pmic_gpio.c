// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#define pr_fmt(fmt)     "PMIC_GPIO: " fmt

#include <linux/kernel.h>
#include <linux/errno.h>
#include <soc/xring/xr_pmic.h>
#include <soc/xring/xr-pmic-spmi.h>

#define XR_SPMI_READ(spmi_hld, addr, pdata)  xr_pmic_reg_read(addr, (unsigned int *)pdata)
#define XR_SPMI_WRITE(spmi_hld, addr, data)  xr_pmic_reg_write(addr, data)
#include "dt-bindings/xring/platform-specific/pmic/pmic_gpio_op.h"

int xr_pmic_gpio_set_value(int gpio, int value)
{
	int ret;

	if (!find_gpio_desc(gpio)) {
		pr_err("gpio_set_value: invalid gpio num %d\n", gpio);
		return -EINVAL;
	}

	/* set gpio output value */
	ret = _xr_pmic_gpio_set_value(gpio, value);
	if (ret) {
		pr_err("pmic gpio[%d] set_value failed(%d)\n", gpio, ret);
		return -EIO;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_gpio_set_value);

int xr_pmic_gpio_get_value(int gpio, uint8_t *value)
{
	int ret;

	if (!find_gpio_desc(gpio)) {
		pr_err("gpio_get_value: invalid gpio num %d\n", gpio);
		return -EINVAL;
	}

	/* get gpio output value */
	ret = _xr_pmic_gpio_get_value(gpio, value);
	if (ret) {
		pr_err("pmic gpio[%d] get_value failed(%d)\n", gpio, ret);
		return -EIO;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_gpio_get_value);

int xr_pmic_gpio_direction_output(int gpio, int value)
{
	int ret;

	if (!find_gpio_desc(gpio)) {
		pr_err("gpio_direction_output: invalid gpio num %d\n", gpio);
		return -EINVAL;
	}

	ret = _xr_pmic_gpio_direction_output(gpio, value);
	if (ret) {
		pr_err("pmic gpio[%d] direction_output failed(%d)\n", gpio, ret);
		return -EIO;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_gpio_direction_output);
