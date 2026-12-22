// SPDX-License-Identifier: GPL-2.0
/*
 * X-Ring rtl907x specific glue layer.
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */


#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/module.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <linux/version.h>
#include <dt-bindings/gpio/gpio.h>

struct switch_9071 {
	struct regulator *vcc_3v3;
	struct regulator *vdd_3v3;
	struct regulator *vdd_1v8;
	struct regulator *vdd_0v9;
	int reset_pin;
	u32 reset_delay;
	struct device *dev;
};

static int xr_rtl907x_get_switch_9071_res(struct switch_9071 *rtl907x)
{
	struct device_node *np = rtl907x->dev->of_node;
	int ret = 0;

	rtl907x->vcc_3v3 = devm_regulator_get(rtl907x->dev, "switch_vcc3v3");
	if (IS_ERR(rtl907x->vcc_3v3)) {
		dev_err(rtl907x->dev, "Can not get regulator: switch_vcc3v3\n");
		return PTR_ERR(rtl907x->vcc_3v3);
	}

	rtl907x->vdd_3v3 = devm_regulator_get(rtl907x->dev, "switch_vdd3v3");
	if (IS_ERR(rtl907x->vdd_3v3)) {
		dev_err(rtl907x->dev, "Can not get regulator: switch_vdd3v3\n");
		return PTR_ERR(rtl907x->vdd_3v3);
	}

	rtl907x->vdd_1v8 = devm_regulator_get(rtl907x->dev, "switch_vdd1v8");
	if (IS_ERR(rtl907x->vdd_1v8)) {
		dev_err(rtl907x->dev, "Can not get regulator: switch_vdd1v8\n");
		return PTR_ERR(rtl907x->vdd_1v8);
	}

	rtl907x->vdd_0v9 = devm_regulator_get(rtl907x->dev, "switch_vdd0v9");
	if (IS_ERR(rtl907x->vdd_0v9)) {
		dev_err(rtl907x->dev, "Can not get regulator: switch_vdd0v9\n");
		return PTR_ERR(rtl907x->vdd_0v9);
	}

	rtl907x->reset_pin = of_get_named_gpio(np, "switch-reset-gpio", 0);
	if (gpio_is_valid(rtl907x->reset_pin)) {
		ret = of_property_read_u32(np, "reset-assert-us", &rtl907x->reset_delay);
		if (ret) {
			rtl907x->reset_delay = 10000;
			dev_warn(rtl907x->dev, "Can not read property: switch-reset-delay-us. Use default value: %d\n",
				rtl907x->reset_delay);
		}

#if (KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE)
		ret = devm_gpio_request_one(rtl907x->dev, rtl907x->reset_pin, GPIOF_OUT_INIT_LOW, "switch-reset");
#else
		ret = devm_gpio_request(rtl907x->dev, rtl907x->reset_pin, "switch-reset");
#endif
		if (ret) {
			dev_err(rtl907x->dev, "fail to request switch reset gpio\n");
			return ret;
		}
	}

	return ret;
}

static int xr_switch_powerup(struct switch_9071 *rtl907x, bool powerup)
{
	int ret = 0;

	if (!gpio_is_valid(rtl907x->reset_pin))
		return ret;

	if (powerup) {
		ret = regulator_enable(rtl907x->vcc_3v3);
		if (ret) {
			dev_err(rtl907x->dev, "fail to enable switch vcc_3v3\n");
			return ret;
		}
		/* Match 9071 spec. */
		msleep(300);

		ret = regulator_enable(rtl907x->vdd_3v3);
		if (ret) {
			dev_err(rtl907x->dev, "fail to enable switch vdd_3v3\n");
			return ret;
		}

		ret = regulator_enable(rtl907x->vdd_1v8);
		if (ret) {
			dev_err(rtl907x->dev, "fail to enable switch vdd_1v8\n");
			return ret;
		}

		/* Match 9071 spec. */
		msleep(300);

		ret = regulator_enable(rtl907x->vdd_0v9);
		if (ret) {
			dev_err(rtl907x->dev, "fail to enable switch vdd_0v9\n");
			return ret;
		}

		/* Match 9071 spec. */
		msleep(300);

		/* Switch Release Reset */
		ret = gpio_direction_output(rtl907x->reset_pin, 1);
		if (ret) {
			dev_err(rtl907x->dev, "fail to set switch reset gpio direction\n");
			return ret;
		}

		msleep(100);
		ret = gpio_direction_output(rtl907x->reset_pin, 0);
		if (ret) {
			dev_err(rtl907x->dev, "fail to set switch reset gpio direction\n");
			return ret;
		}
	} else {
		/* Switch Reset */
		ret = gpio_direction_output(rtl907x->reset_pin, 1);
		if (ret) {
			dev_err(rtl907x->dev, "fail to set switch reset gpio direction\n");
			return ret;
		}
		msleep(100);

		ret = regulator_disable(rtl907x->vdd_0v9);
		if (ret) {
			dev_err(rtl907x->dev, "fail to disable switch vdd_0v9\n");
			return ret;
		}

		ret = regulator_disable(rtl907x->vdd_1v8);
		if (ret) {
			dev_err(rtl907x->dev, "fail to disable switch vdd_1v8\n");
			return ret;
		}

		ret = regulator_disable(rtl907x->vdd_3v3);
		if (ret) {
			dev_err(rtl907x->dev, "fail to disable switch vdd_3v3\n");
			return ret;
		}

		ret = regulator_disable(rtl907x->vcc_3v3);
		if (ret) {
			dev_err(rtl907x->dev, "fail to disable switch vcc_3v3\n");
			return ret;
		}
	}

	return ret;
}

static int xr_rtl907x_probe(struct platform_device *pdev)
{
	struct switch_9071 *rtl907x;
	int ret = 0;

	rtl907x = devm_kzalloc(&pdev->dev, sizeof(*rtl907x), GFP_KERNEL);
	if (!rtl907x)
		return -ENOMEM;

	platform_set_drvdata(pdev, rtl907x);
	rtl907x->dev = &pdev->dev;

	xr_rtl907x_get_switch_9071_res(rtl907x);

	ret = xr_switch_powerup(rtl907x, true);
	if (ret) {
		dev_err(&pdev->dev, "fail to power up switch\n");
		return ret;
	}

	return ret;
}

static void xr_rtl907x_remove(struct platform_device *pdev)
{
	struct switch_9071 *rtl907x = platform_get_drvdata(pdev);

	xr_switch_powerup(rtl907x, false);
}

#if IS_ENABLED(CONFIG_PM_SLEEP)
static int xr_rtl907x_suspend(struct device *dev)
{
	return 0;
}

static int xr_rtl907x_resume(struct device *dev)
{
	return 0;
}
#endif

static SIMPLE_DEV_PM_OPS(xr_rtl907x_pm_ops, xr_rtl907x_suspend, xr_rtl907x_resume);

static const struct of_device_id xr_rtl907x_match[] = {
	{ .compatible = "switch-907x" },
	{}
};

MODULE_DEVICE_TABLE(of, xr_rtl907x_match);

static struct platform_driver xr_rtl907x_driver = {
	.probe = xr_rtl907x_probe,
#if (KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE)
	.remove = xr_rtl907x_remove,
#else
	.remove_new = xr_rtl907x_remove,
#endif
	.driver = {
		.name = "switch-907x",
		.pm = &xr_rtl907x_pm_ops,
		.of_match_table = xr_rtl907x_match,
	},
};
module_platform_driver(xr_rtl907x_driver);

MODULE_AUTHOR("Xandy Xiong <xiongliang@xiaomi.com>");
MODULE_DESCRIPTION("X-Ring Switch 9071 Driver");
MODULE_LICENSE("GPL v2");
