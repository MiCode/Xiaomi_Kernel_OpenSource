// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include "xctrl_ddr_sync_internal.h"
#include <linux/module.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/kobject.h>
#include <linux/slab.h>
#include <linux/units.h>
#include <linux/sysfs.h>
#include <linux/ktime.h>
#include <linux/delay.h>
#include <linux/version.h>
#include <soc/xring/vote_mng.h>
#include <soc/xring/xctrl_ddr_sync.h>

#undef pr_fmt
#define pr_fmt(fmt)		"xctrl_ddr_sync: " fmt
static struct vote_mng *g_xctrl_ddr_sync_vote_mng;

int xctrl_ddr_sync(void)
{
	int ret;
	unsigned int msg[VOTE_MNG_MSG_SIZE] = {0};

#ifdef CONFIG_DDR_SAMPLE_BACK
	return 0;
#endif

	ret = vote_mng_msg_send(g_xctrl_ddr_sync_vote_mng, msg, ARRAY_SIZE(msg), VOTE_MNG_MSG_SYNC);
	if (ret != 0) {
		pr_err("xctrl ddr sync vote msg send fail:%d\n", ret);
		return -EINVAL;
	}

	return ret;
}
EXPORT_SYMBOL_GPL(xctrl_ddr_sync);

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
static ssize_t xctrl_ddr_sync_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t len)
{
	int ret;

	ret = xctrl_ddr_sync();
	if (ret != 0) {
		pr_err("xctrl ddr sync fail, ret=%d\n", ret);
		return ret;
	}

	return len;
}
static DEVICE_ATTR_WO(xctrl_ddr_sync);

static struct attribute *g_xctrl_ddr_sync_attrs[] = {
	&dev_attr_xctrl_ddr_sync.attr,
	NULL,
};

static struct attribute_group g_xctrl_ddr_sync_attr_group = {
	.attrs = g_xctrl_ddr_sync_attrs,
};
#endif

static int xctrl_ddr_sync_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct device *dev = &pdev->dev;

	g_xctrl_ddr_sync_vote_mng = vote_mng_get(dev, "xctrl_ddr_sync_vote_mng");
	if (IS_ERR_OR_NULL(g_xctrl_ddr_sync_vote_mng)) {
		pr_err("get g_xctrl_ddr_sync_vote_mng failed!\n");
		return -EINVAL;
	}

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	ret = sysfs_create_group(&dev->kobj, &g_xctrl_ddr_sync_attr_group);
	if (ret) {
		pr_err("failed to create sysfs group!\n");
		return -EINVAL;
	}
#endif

	pr_info("xctrl_ddr_sync probe success!\n");

	return ret;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6,12,0)
static int xctrl_ddr_sync_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	sysfs_remove_group(&pdev->dev.kobj, &g_xctrl_ddr_sync_attr_group);
#endif

	vote_mng_put(dev, g_xctrl_ddr_sync_vote_mng);

	pr_info("xctrl_ddr_sync remove success!\n");

	return 0;
}
#else
static void xctrl_ddr_sync_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	sysfs_remove_group(&pdev->dev.kobj, &g_xctrl_ddr_sync_attr_group);
#endif

	vote_mng_put(dev, g_xctrl_ddr_sync_vote_mng);

	pr_info("xctrl_ddr_sync remove success!\n");
}
#endif

static const struct of_device_id g_xctrl_ddr_sync_table[] = {
	{.compatible = "xring,xctrl_ddr_sync"},
	{},
};

MODULE_DEVICE_TABLE(of, g_xctrl_ddr_sync_table);

static struct platform_driver g_xctrl_ddr_sync_driver = {
	.probe = xctrl_ddr_sync_probe,
	.remove = xctrl_ddr_sync_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "xctrl_ddr_sync",
		.of_match_table = g_xctrl_ddr_sync_table,
	},
};

int xctrl_ddr_sync_init(void)
{
	return platform_driver_register(&g_xctrl_ddr_sync_driver);
}

void xctrl_ddr_sync_exit(void)
{
	platform_driver_unregister(&g_xctrl_ddr_sync_driver);
}
