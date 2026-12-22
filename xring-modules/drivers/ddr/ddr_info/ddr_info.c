// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include "ddr_info_internal.h"
#include <linux/module.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/kobject.h>
#include <linux/slab.h>
#include <linux/units.h>
#include <linux/sysfs.h>
#include <linux/version.h>
#include <soc/xring/ddr_info.h>
#include <soc/xring/securelib/securec.h>

#define REG_INDEX		0
#define REG_SHIFT		1
#define REG_MASK		2
#define DDR_INFO_NUM		3
#define DDR_INFO_REG_NUM	3
#undef pr_fmt
#define pr_fmt(fmt)		"ddr_info: " fmt

struct field_parser {
	const char *name;
	unsigned char *target;
};

static struct ddr_info g_ddr_info;

static ssize_t ddr_info_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int i;
	ssize_t cnt = 0;
	const char *dram_str;
	const char *width_str;
	bool is_lpddr6;

#if IS_ENABLED(CONFIG_XRING_DDR_V2)
	dram_str = g_ddr_info.dram_type ? "LPDDR6" : "LPDDR5X";
	is_lpddr6 = g_ddr_info.dram_type;
#else
	dram_str = g_ddr_info.dram_type ? "LPDDR5X" : "LPDDR5";
	is_lpddr6 = false;
#endif

	cnt += snprintf(buf + cnt, PAGE_SIZE - cnt,
		"Dram type: %s\n"
		"Rank Num: %d\n"
		"Manufacturer ID: 0x%x\n"
		"Capacity: %dGB\n",
		dram_str, g_ddr_info.rank_num, g_ddr_info.vendor, g_ddr_info.capacity);

	for (i = 0; i < g_ddr_info.rank_num; i++) {
		width_str = (g_ddr_info.width_type & BIT(i)) ?
			(is_lpddr6 ? "x12" : "x8") :
			(is_lpddr6 ? "x24" : "x16");

		cnt += snprintf(buf + cnt, PAGE_SIZE - cnt, "Rank%d: %s\n", i, width_str);
	}

	return cnt;
}

static DEVICE_ATTR_RO(ddr_info);

static struct attribute *g_ddr_info_attrs[] = {
	&dev_attr_ddr_info.attr,
	NULL,
};

static struct attribute_group g_ddr_info_attr_group = {
	.attrs = g_ddr_info_attrs,
};

int get_ddr_info(struct ddr_info *info)
{
	int ret;

	if (info == NULL) {
		pr_err("info is NULL!\n");
		return -EINVAL;
	}

#ifdef CONFIG_DDR_SAMPLE_BACK
	return 0;
#endif

	ret = memcpy_s(info, sizeof(struct ddr_info), &g_ddr_info, sizeof(struct ddr_info));
	if (ret != 0)
		pr_err("memcpy_s fail\n");

	return ret;
}
EXPORT_SYMBOL_GPL(get_ddr_info);

static int ddr_info_parse(struct device_node *ddr_info_node)
{
	int ret, i;
	void __iomem *ddr_info_addr[DDR_INFO_REG_NUM] = {0};
	unsigned int ddr_info_reg[DDR_INFO_REG_NUM];
	unsigned int params[DDR_INFO_NUM];
	const struct field_parser fields[] = {
		{"rank_num",   &g_ddr_info.rank_num},
		{"dram_type",  &g_ddr_info.dram_type},
		{"vendor",     &g_ddr_info.vendor},
		{"capacity",   &g_ddr_info.capacity},
		{"width_type", &g_ddr_info.width_type},
	};

	ret = of_property_read_u32_array(ddr_info_node, "ddr_info_reg",
		ddr_info_reg, DDR_INFO_REG_NUM);
	if (ret) {
		pr_err("Failed to get ddr_info_reg: %d\n", ret);
		return -EINVAL;
	}

	for (i = 0; i < DDR_INFO_REG_NUM; i++) {
		ddr_info_addr[i] = ioremap(ddr_info_reg[i], sizeof(unsigned int));
		if (!ddr_info_addr[i]) {
			pr_err("Failed to ioremap reg 0x%x\n", ddr_info_reg[i]);
			ret = -ENOMEM;
			goto cleanup;
		}
	}

	for (i = 0; i < ARRAY_SIZE(fields); i++) {
		ret = of_property_read_u32_array(ddr_info_node,
			fields[i].name, params, DDR_INFO_NUM);
		if (ret) {
			pr_err("Failed to get %s: %d\n", fields[i].name, ret);
			goto cleanup;
		}

		if (params[REG_INDEX] >= DDR_INFO_REG_NUM) {
			pr_err("Invalid reg index for %s: %u\n", fields[i].name, params[REG_INDEX]);
			ret = -EINVAL;
			goto cleanup;
		}

		*fields[i].target = (readl(ddr_info_addr[params[REG_INDEX]]) & params[REG_MASK])
			>> params[REG_SHIFT];
	}

	g_ddr_info.rank_num++;

cleanup:
	for (i = 0; i < DDR_INFO_REG_NUM; i++) {
		if (ddr_info_addr[i])
			iounmap(ddr_info_addr[i]);
	}

	return ret;
}

static int ddr_info_probe(struct platform_device *pdev)
{
	int ret;
	struct device *dev = &pdev->dev;

	ret = ddr_info_parse(dev->of_node);
	if (ret) {
		pr_err("Failed to parse ddr info\n");
		return ret;
	}

	ret = sysfs_create_group(&dev->kobj, &g_ddr_info_attr_group);
	if (ret) {
		pr_err("Failed to create sysfs group\n");
		return ret;
	}

	pr_info("ddr info probe success!\n");

	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6,12,0)
static int ddr_info_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

	sysfs_remove_group(&dev->kobj, &g_ddr_info_attr_group);

	pr_info("ddr info remove success!\n");

	return 0;
}
#else
static void ddr_info_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

	sysfs_remove_group(&dev->kobj, &g_ddr_info_attr_group);

	pr_info("ddr info remove success!\n");
}
#endif

static const struct of_device_id g_ddr_info_table[] = {
	{.compatible = "xring,ddr_info"},
	{},
};

MODULE_DEVICE_TABLE(of, g_ddr_info_table);

static struct platform_driver g_ddr_info_driver = {
	.probe = ddr_info_probe,
	.remove = ddr_info_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "ddr_info",
		.of_match_table = g_ddr_info_table,
	},
};

int ddr_info_init(void)
{
	return platform_driver_register(&g_ddr_info_driver);
}

void ddr_info_exit(void)
{
	platform_driver_unregister(&g_ddr_info_driver);
}
