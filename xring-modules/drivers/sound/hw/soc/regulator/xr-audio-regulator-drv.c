// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/module.h>
#include <linux/device.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/version.h>

#include "xr-audio-regulator-drv.h"

static int my_regulator_enable(struct regulator_dev *rdev)
{
	return 0;
}

static int my_regulator_disable(struct regulator_dev *rdev)
{
	return 0;
}

static int my_regulator_is_enabled(struct regulator_dev *rdev)
{
	return 1;
}

static const struct regulator_ops my_regulator_ops = {
	.enable = my_regulator_enable,
	.disable = my_regulator_disable,
	.is_enabled = my_regulator_is_enabled,
};

static struct regulator_desc my_regulator_desc = {
	.name = "vdd_aud_always_on",
	.ops = &my_regulator_ops,
	.type = REGULATOR_VOLTAGE,
	.id = 0,
};

static int my_regulator_probe(struct platform_device *pdev)
{
	struct regulator_config config = { 0 };
	struct regulator_dev *rdev;

	dev_info(&pdev->dev, "audio always on regulator probe enter!\n");

	config.dev = &pdev->dev;
	config.init_data = NULL;
	config.of_node = pdev->dev.of_node;

	rdev = devm_regulator_register(&pdev->dev, &my_regulator_desc, &config);
	if (IS_ERR(rdev)) {
		dev_err(&pdev->dev, "Failed to register regulator: %ld\n", PTR_ERR(rdev));
		return PTR_ERR(rdev);
	}

	platform_set_drvdata(pdev, rdev);
	dev_info(&pdev->dev, "audio always on regulator probe end!\n");
	return 0;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void my_regulator_remove(struct platform_device *pdev)
{
	struct regulator_dev *rdev = platform_get_drvdata(pdev);

	regulator_unregister(rdev);
}
#else
static int my_regulator_remove(struct platform_device *pdev)
{
	struct regulator_dev *rdev = platform_get_drvdata(pdev);

	regulator_unregister(rdev);
	return 0;
}
#endif

static const struct of_device_id my_regulator_of_match[] = {
	{ .compatible = "xring,aud-always-on-regulator", },
	{}
};

static struct platform_driver xr_audio_regulator = {
	.driver = {
		.name = "xr-audio-regulator",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(my_regulator_of_match),
	},
	.probe = my_regulator_probe,
	.remove = my_regulator_remove,
};

int xr_aud_regulator_init(void)
{
	return platform_driver_register(&xr_audio_regulator);
}

void xr_aud_regulator_exit(void)
{
	platform_driver_unregister(&xr_audio_regulator);
}

MODULE_DESCRIPTION("XR AUDIO HW REGULATOR");
MODULE_LICENSE("Dual BSD/GPL");
