// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "isp-regu", __func__, __LINE__

#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/err.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/stddef.h>
#include <linux/kernel.h>
#include <linux/atomic.h>
#include <linux/regmap.h>
#include <linux/dcache.h>
#include <linux/version.h>
#include <linux/debugfs.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/consumer.h>
#include <linux/regulator/of_regulator.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>

#include "xrisp_regulator.h"
#include "xrisp_reg_ops_api.h"

struct reg_addr_map regulator_reg_map[REG_CSI_MAP_MAX] = {
	[REG_LMS_CRG] = { ACPU_LMS_CRG, ACPU_LMS_CRG_SIZE, NULL, false, "LMS_CRG"},
	[REG_LPIS_ACTRL] = { ACPU_LPIS_ACTRL, ACPU_LPIS_ACTRL_SIZE, NULL, false, "LPIS_ACTRL"},
	[REG_PERI_PCTRL] = { ACPU_PERI_PCTRL, ACPU_PERI_PCTRL_SIZE, NULL, false, "PERI_PCTRL",},
	[REG_PERI_CRG] = { ACPU_PERI_CRG, ACPU_PERI_CRG_SIZE, NULL, false, "PERI_CRG",},
	[REG_CSI_SUBSYS_SCTRL] = {ACPU_CSI_SUBSYS_SCTRL, ACPU_CSI_SUBSYS_SCTRL_SIZE,
				  NULL, false, "CSI_SUBSYS_SCTRL"},
	[REG_MINIISP_TOP_LPCTRL] = {ACPU_MINIISP_TOP_LPCTRL, ACPU_MINIISP_TOP_LPCTRL_SIZE,
				    NULL, false, "MINIISP_TOP_LPCTRL"},
};

static struct dentry *debugfs_root;

static int isp_rgulator_is_enabled(struct regulator_dev *dev)
{
	struct xrisp_regulator_desc *regu_desc = rdev_get_drvdata(dev);

	dev_dbg(regu_desc->dev, "regulator is enable %d", atomic_read(&regu_desc->power_cnt));

	return atomic_read(&regu_desc->power_cnt);
}

static int isp_regulator_enabled(struct regulator_dev *dev)
{
	struct xrisp_regulator_desc *regu_desc = rdev_get_drvdata(dev);

	if (atomic_read(&regu_desc->power_cnt) == 0) {
		regu_desc->match_data->power_on();
		atomic_set(&regu_desc->power_cnt, 1);
	}
	dev_info(regu_desc->dev, "isp_csi enabled end,enable %d times",
		atomic_read(&regu_desc->power_cnt));

	return 0;
}

static int isp_regulator_disabled(struct regulator_dev *dev)
{
	struct xrisp_regulator_desc *regu_desc = rdev_get_drvdata(dev);

	if (atomic_read(&regu_desc->power_cnt) == 1) {
		regu_desc->match_data->power_off();
		atomic_set(&regu_desc->power_cnt, 0);
	}
	dev_info(regu_desc->dev, "isp_csi disabled end, enable %d times",
		atomic_read(&regu_desc->power_cnt));

	return 0;
}

const struct regulator_ops isp_regulator_ops = {
	.is_enabled = isp_rgulator_is_enabled,
	.enable = isp_regulator_enabled,
	.disable = isp_regulator_disabled,
};

static int power_set(void *data, u64 val)
{
	int ret = 0;
	struct xrisp_regulator_desc *regu_desc = data;

	dev_dbg(regu_desc->dev, "regulator set val %llu", val);

	if (val) {
		if (regu_desc->regu)
			return -EINVAL;
		regu_desc->regu =  regulator_get(regu_desc->dev, regu_desc->desc.name);
		if (IS_ERR_OR_NULL(regu_desc->regu)) {
			dev_err(regu_desc->dev, "get regulator fail");
			return -EINVAL;
		}
		ret = regulator_enable(regu_desc->regu);
		if (ret) {
			dev_err(regu_desc->dev, "regulator enable fail");
			return -EINVAL;
		}
	} else {
		if (!regu_desc->regu)
			return -EINVAL;
		ret = regulator_disable(regu_desc->regu);
		if (ret) {
			dev_err(regu_desc->dev, "regulator enable fail");
			return -EINVAL;
		}
		regulator_put(regu_desc->regu);
		regu_desc->regu = NULL;
	}
	return 0;
}

static int power_get(void *data, u64 *val)
{
	struct xrisp_regulator_desc *regu_desc = data;

	if (regu_desc->regu)
		*val = regulator_is_enabled(regu_desc->regu);

	return 0;
}

DEFINE_DEBUGFS_ATTRIBUTE(regulator_power_fops, power_get, power_set, "%llx\n");

static int xrisp_regulator_probe(struct platform_device *pdev)
{
	struct device_node *np;
	struct regulator_config config = {};
	struct regulator_init_data *initdata = NULL;
	struct xrisp_regulator_desc *regu_desc = NULL;
	const struct xrisp_regulator_match_data *regu_match_data = NULL;

	np = pdev->dev.of_node;

	regu_desc = devm_kmalloc(&pdev->dev, sizeof(struct xrisp_regulator_desc), GFP_KERNEL);
	if (!regu_desc)
		return -ENOMEM;

	platform_set_drvdata(pdev, regu_desc);

	regu_match_data = of_device_get_match_data(&pdev->dev);
	if (!regu_match_data) {
		dev_err(&pdev->dev, "get match data fail!");
		return -EINVAL;
	}

	initdata = of_get_regulator_init_data(&pdev->dev, np, NULL);
	if (!initdata) {
		dev_err(&pdev->dev, "get regulator init_data fail!");
		return -EINVAL;
	}

	atomic_set(&regu_desc->power_cnt, 0);
	regu_desc->desc.name = initdata->constraints.name;
	regu_desc->dev = &pdev->dev;
	regu_desc->desc.type = REGULATOR_VOLTAGE;
	regu_desc->desc.owner = THIS_MODULE;
	regu_desc->desc.ops = &isp_regulator_ops;
	regu_desc->desc.n_voltages = 1;
	regu_desc->desc.supply_name = of_get_property(np, "xrisp,supply_name", NULL);
	regu_desc->match_data = regu_match_data;

	config.dev = &pdev->dev;
	config.init_data = initdata;
	config.of_node = pdev->dev.of_node;
	config.ena_gpiod = NULL;
	config.driver_data = regu_desc;

	regu_desc->regu_dev = devm_regulator_register(&pdev->dev, &regu_desc->desc, &config);
	if (IS_ERR(regu_desc->regu_dev)) {
		dev_err(&pdev->dev, "regulator register fail ret =  %ld",
				 PTR_ERR(regu_desc->regu_dev));
		return -EINVAL;
	}

	regu_desc->dir = debugfs_create_dir(regu_desc->desc.name, debugfs_root);
	if (IS_ERR_OR_NULL(regu_desc->dir)) {
		dev_err(&pdev->dev, "debugfs create fail, probe exit");
		return -EINVAL;
	}
	regu_desc->power = debugfs_create_file("power", 0600, regu_desc->dir, regu_desc,
						&regulator_power_fops);
	if (IS_ERR_OR_NULL(regu_desc->power)) {
		dev_err(&pdev->dev, "debugfs create fail, probe exit");
		return -EINVAL;
	}

	dev_dbg(&pdev->dev, "register success supply %s",
		  regu_desc->regu_dev->supply_name);

	return 0;
}

static void xrisp_regulator_remove(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "remove finish");
}

struct xrisp_regulator_match_data match_data[2] = {
	[0] = {
		.power_on = csi_power_on,
		.power_off = csi_power_off,
	},
	[1] = {
		.power_on = miniisp_power_on,
		.power_off = miniisp_power_off,
	},
};

static const struct of_device_id of_match_tbl[] = {
	{
		.compatible = "xring,regulator_csi",
		.data = (void *)&match_data[0],
	},
	{
		.compatible = "xring,regulator_miniisp",
		.data = (void *)&match_data[1],
	},
	{ /* end */ }
};

static struct platform_driver xrisp_regulator_driver = {
	.driver = {
		.name = "xrisp_regulator",
		.owner = THIS_MODULE,
		.of_match_table = of_match_tbl,
	},
	.probe = xrisp_regulator_probe,
	.remove = xrisp_regulator_remove,
};

static int __init xrisp_regulator_driver_init(void)
{
	debugfs_root = debugfs_create_dir("xrisp_regulator", NULL);
	if (IS_ERR_OR_NULL(debugfs_root)) {
		pr_err("debugfs create fail, probe exit");
		return -EINVAL;
	}

	if (xrisp_reg_addr_ioremap(regulator_reg_map, ARRAY_SIZE(regulator_reg_map))) {
		pr_err("reg iomap failed, probe exit");
		debugfs_remove(debugfs_root);
		return -EINVAL;
	}

	return platform_driver_register(&xrisp_regulator_driver);
}

static void __exit xrisp_regulator_driver_exit(void)
{
	platform_driver_unregister(&xrisp_regulator_driver);

	xrisp_reg_addr_iounmap(regulator_reg_map, ARRAY_SIZE(regulator_reg_map));

	debugfs_remove(debugfs_root);
}

module_init(xrisp_regulator_driver_init);
module_exit(xrisp_regulator_driver_exit);

MODULE_DESCRIPTION("Regulator Driver for ISP");
MODULE_LICENSE("GPL");
