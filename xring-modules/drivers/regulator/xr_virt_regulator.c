// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 */
#define pr_fmt(fmt)     "XR_VIRT_REGL: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include "xr_regulator_internal.h"

struct xr_regl_virt_data {
	struct regulator_desc rdesc;

	unsigned int enable_counter;
};

static int virt_regulator_is_enabled(struct regulator_dev *rdev)
{
	struct xr_regl_virt_data *drvdata = rdev_get_drvdata(rdev);

	return drvdata->enable_counter > 0;
}

static int virt_regulator_enable(struct regulator_dev *rdev)
{
	struct xr_regl_virt_data *drvdata = rdev_get_drvdata(rdev);

	blocking_notifier_call_chain(&rdev->notifier,
			REGULATOR_EVENT_PRE_ENABLE, NULL);

	drvdata->enable_counter++;

	return 0;
}

static int virt_regulator_disable(struct regulator_dev *rdev)
{
	struct xr_regl_virt_data *drvdata = rdev_get_drvdata(rdev);

	if (drvdata->enable_counter)
		drvdata->enable_counter--;

	return 0;
}

static const struct regulator_ops xr_regl_virt_ops = {
	.is_enabled  = virt_regulator_is_enabled,
	.enable      = virt_regulator_enable,
	.disable     = virt_regulator_disable,
};

static int xring_regulator_virt_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct xr_regl_virt_data *drvdata;
	struct regulator_init_data *init_data;
	struct regulator_desc *rdesc;
	struct regulator_config config = { };
	struct regulator_dev *rdev;
	int ret;

	drvdata = devm_kzalloc(dev, sizeof(struct xr_regl_virt_data), GFP_KERNEL);
	if (!drvdata)
		return -ENOMEM;
	rdesc = &drvdata->rdesc;

	init_data = of_get_regulator_init_data(dev, dev->of_node, rdesc);
	if (!init_data) {
		dev_err(dev, "get init_data failed\n");
		return -EINVAL;
	}
	init_data->constraints.apply_uV = 0;
	if (of_property_present(dev->of_node, "vin-supply"))
		init_data->supply_regulator = "vin";

	rdesc->name = init_data->constraints.name;
	rdesc->type = REGULATOR_VOLTAGE;
	rdesc->owner = THIS_MODULE;
	rdesc->ops = &xr_regl_virt_ops;

	config.dev = &pdev->dev;
	config.init_data = init_data;
	config.driver_data = drvdata;
	config.of_node = dev->of_node;

	platform_set_drvdata(pdev, drvdata);

	rdev = devm_regulator_register(&pdev->dev, rdesc, &config);
	if (IS_ERR(rdev)) {
		ret = PTR_ERR(rdev);
		dev_err(dev, "register regulator failed(%d)\n", ret);
		return ret;
	}

	return 0;
}

static void xring_regulator_virt_remove(struct platform_device *pdev)
{
}

static const struct of_device_id regl_virt_of_match_tbl[] = {
	{
		.compatible = "xring,regulator_virtual",
	},
	{ /* end */ },
};

static struct platform_driver xring_regulator_virt_driver = {
	.driver = {
		.name = "xr_regl_virt",
		.owner = THIS_MODULE,
		.of_match_table = regl_virt_of_match_tbl,
	},
	.probe = xring_regulator_virt_probe,
	.remove = xring_regulator_virt_remove,
};

int xring_regulator_virt_init(void)
{
	return platform_driver_register(&xring_regulator_virt_driver);
}

void xring_regulator_virt_exit(void)
{
	platform_driver_unregister(&xring_regulator_virt_driver);
}
