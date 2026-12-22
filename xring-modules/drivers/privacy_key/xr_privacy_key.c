// SPDX-License-Identifier: GPL-2.0-only
/*
 * XRing privacy key driver.
 *
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/spinlock.h>
#include <linux/version.h>

#define PRIVACY_KEY_RELEASE 0
#define PRIVACY_KEY_PRESS   1

#define PRIVACY_KEY_INPUT_DEV_NAME  "privacy_key"
#define PRIVACY_KEY_INPUT_PHYS_PATH "privacy_key/input0"

#define PRIVACY_KEY_STATE          0x006c
#define PRIVACY_KEY_INT_RAW_ADDR   0x1144
#define PRIVACY_KEY_INT_RAW_FORCE  0x1148
#define PRIVACY_KEY_INT_MASK_ADDR  0x114c
#define PRIVACY_KEY_INT_STAT_ADDR  0x1150

struct privacy_key_device {
	struct device *dev;
	void __iomem *reg_base;
	struct input_dev *input;
	u32 code;
	int irq;
	spinlock_t lock;
	int last_key_stat;
};

static irqreturn_t privacy_key_irq_thread(int irq, void *data)
{
	struct privacy_key_device *pk_dev = (struct privacy_key_device *)data;
	u32 int_stat;
	u32 key_stat;
	int report_key_val;
	unsigned long flags;

	int_stat = readl(pk_dev->reg_base + PRIVACY_KEY_INT_STAT_ADDR);
	if (!int_stat) {
		pr_err("irq stat is not set\n");
		return IRQ_NONE;
	}
	/* clear irq */
	writel(0x1, pk_dev->reg_base + PRIVACY_KEY_INT_RAW_ADDR);

	spin_lock_irqsave(&pk_dev->lock, flags);

	key_stat = readl(pk_dev->reg_base + PRIVACY_KEY_STATE);
	if (key_stat)
		report_key_val = PRIVACY_KEY_PRESS;
	else
		report_key_val = PRIVACY_KEY_RELEASE;
	input_report_key(pk_dev->input, pk_dev->code, report_key_val);
	input_sync(pk_dev->input);
	pk_dev->last_key_stat = key_stat;

	spin_unlock_irqrestore(&pk_dev->lock, flags);

	pr_info("privacy key irq, key_stat=%d!\n", key_stat);

	return IRQ_HANDLED;
}

static int privacy_key_probe(struct platform_device *pdev)
{
	struct privacy_key_device *pk_dev = NULL;
	struct device *dev = &pdev->dev;
	struct resource *res;
	int ret = 0;

	pk_dev = devm_kzalloc(dev, sizeof(*pk_dev), GFP_KERNEL);
	if (pk_dev == NULL)
		return -ENOMEM;
	pk_dev->dev = dev;
	pk_dev->last_key_stat = -1;
	spin_lock_init(&pk_dev->lock);

	/* parse dts */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!res) {
		dev_err(&pdev->dev, "can not get resource!\n");
		return -EINVAL;
	}
	pk_dev->reg_base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
	if (!pk_dev->reg_base) {
		dev_err(&pdev->dev, "can not remap base addr!\n");
		return -EFAULT;
	}

	ret = of_property_read_u32(dev->of_node, "linux,code", &pk_dev->code);
	if (ret) {
		dev_err(dev, "get key code fail, ret=%d\n", ret);
		return ret;
	}
	pk_dev->irq = platform_get_irq(pdev, 0);
	if (pk_dev->irq < 0) {
		dev_err(dev, "get irq id fail, ret=%d\n", pk_dev->irq);
		return pk_dev->irq;
	}
	platform_set_drvdata(pdev, pk_dev);

	/* alloc input device */
	pk_dev->input = devm_input_allocate_device(dev);
	if (!pk_dev->input) {
		dev_err(dev, "allocate input device fail\n");
		return -ENOMEM;
	}
	input_set_capability(pk_dev->input, EV_KEY, pk_dev->code);

	pk_dev->input->name = PRIVACY_KEY_INPUT_DEV_NAME;
	pk_dev->input->phys = PRIVACY_KEY_INPUT_PHYS_PATH;

	/* clear and unmask irq */
	writel(0x1, pk_dev->reg_base + PRIVACY_KEY_INT_RAW_ADDR);
	writel(0x0, pk_dev->reg_base + PRIVACY_KEY_INT_MASK_ADDR);

	/* register irq */
	ret = devm_request_threaded_irq(dev, pk_dev->irq, NULL,
			privacy_key_irq_thread, IRQF_ONESHOT, "privacy_key", pk_dev);
	if (ret < 0) {
		dev_err(dev, "request irq fail, ret=%d\n", ret);
		return ret;
	}

	ret = input_register_device(pk_dev->input);
	if (ret) {
		dev_err(dev, "register input device fail, ret=%d\n", ret);
		return ret;
	}

	return 0;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int privacy_key_remove(struct platform_device *pdev)
#else
static void privacy_key_remove(struct platform_device *pdev)
#endif
{
	struct privacy_key_device *pk_dev = platform_get_drvdata(pdev);

	if (pk_dev != NULL)
		input_unregister_device(pk_dev->input);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static int privacy_key_suspend(struct device *dev)
{

	dev_info(dev, "%s ++\n", __func__);

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static int privacy_key_resume(struct device *dev)
{
	struct privacy_key_device *pk_dev = dev_get_drvdata(dev);
	u32 key_stat;
	int report_key_val;
	unsigned long flags;

	dev_info(dev, "%s ++\n", __func__);

	spin_lock_irqsave(&pk_dev->lock, flags);
	if (pk_dev->last_key_stat < 0)
		goto out_unlock;

	key_stat = readl(pk_dev->reg_base + PRIVACY_KEY_STATE);
	if (key_stat != pk_dev->last_key_stat) {
		if (key_stat)
			report_key_val = PRIVACY_KEY_PRESS;
		else
			report_key_val = PRIVACY_KEY_RELEASE;
		input_report_key(pk_dev->input, pk_dev->code, report_key_val);
		input_sync(pk_dev->input);
		pk_dev->last_key_stat = key_stat;
	}

out_unlock:
	spin_unlock_irqrestore(&pk_dev->lock, flags);

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static SIMPLE_DEV_PM_OPS(privacy_key_pm_ops, privacy_key_suspend, privacy_key_resume);

static const struct of_device_id privacy_key_id_table[] = {
	{ .compatible = "xring,privacy_key",},
	{ }
};
MODULE_DEVICE_TABLE(of, privacy_key_id_table);

static struct platform_driver privacy_key_driver = {
	.probe = privacy_key_probe,
	.remove = privacy_key_remove,
	.driver = {
		.name = "xr_privacy_key",
		.pm = &privacy_key_pm_ops,
		.of_match_table = of_match_ptr(privacy_key_id_table),
	},
};
module_platform_driver(privacy_key_driver);

MODULE_DESCRIPTION("Xring privacy key driver");
MODULE_LICENSE("GPL v2");
