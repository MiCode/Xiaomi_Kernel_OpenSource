// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <bigdata_priv.h>

static int bigdata_parse_dt(struct platform_device *pdev, struct bigdata_dev *dev)
{
	struct device_node *np = pdev->dev.of_node;
	const char *vote_mng_name;
	struct vote_mng *vmng;

	if (of_property_read_string(np, "vote-mng-names",
				   &vote_mng_name) != 0) {
		dev_err(&pdev->dev, "Failed to get vote-mng-names\n");
		return -EINVAL;
	}

	vmng = vote_mng_get(&pdev->dev, vote_mng_name);
	if (IS_ERR_OR_NULL(vmng)) {
		dev_err(&pdev->dev, "Failed to get vote-mng %s\n",
			vote_mng_name);
		return -ENODEV;
	}

	dev->rpc_dev.vmng = vmng;

	dev_info(&pdev->dev, "vote-mng %s initialized\n", vote_mng_name);

	return 0;
}

static int bigdata_probe(struct platform_device *pdev)
{
	int ret;
	struct device *dev = &pdev->dev;
	struct bigdata_dev *data;

	data = devm_kzalloc(dev, sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	platform_set_drvdata(pdev, data);

	ret = bigdata_parse_dt(pdev, data);
	if (ret)
		return ret;

	ret = bigdata_setup_sysfs(data);
	if (ret) {
		dev_err(&pdev->dev, "failed to setup sysfs\n");
		goto vote_mng_put;
	}

	data->inited = true;
	dev_info(&pdev->dev, "xr_bigdata driver initialized\n");

	return 0;

vote_mng_put:
	if (data->rpc_dev.vmng)
		vote_mng_put(&pdev->dev, data->rpc_dev.vmng);
	return ret;
}

static void bigdata_remove(struct platform_device *pdev)
{
	struct bigdata_dev *dev = platform_get_drvdata(pdev);

	if (dev && dev->inited) {
		dev->inited = false;
		bigdata_destroy_sysfs(dev);

		if (dev->rpc_dev.vmng)
			vote_mng_put(&pdev->dev, dev->rpc_dev.vmng);
	}

	dev_err(&pdev->dev, "xr_bigdata driver removed\n");
}

static const struct of_device_id of_xr_bigdata_match[] = {
	{
		.compatible = "xring,bigdata",
	},
	{ /* end */ }
};

MODULE_DEVICE_TABLE(of, of_xr_bigdata_match);

static struct platform_driver xr_bigdata_driver = {
	.driver = {
		.name = "xr_bigdata",
		.of_match_table = of_xr_bigdata_match,
	},
	.probe = bigdata_probe,
	.remove = bigdata_remove,
};

static int __init xr_bigdata_init(void)
{
	return platform_driver_register(&xr_bigdata_driver);
}

static void __exit xr_bigdata_exit(void)
{
	platform_driver_unregister(&xr_bigdata_driver);
}

module_init(xr_bigdata_init);
module_exit(xr_bigdata_exit);

MODULE_AUTHOR("X-Ring <support@xring.com>");
MODULE_DESCRIPTION("XRing Bigdata Driver");
MODULE_LICENSE("GPL v2");
