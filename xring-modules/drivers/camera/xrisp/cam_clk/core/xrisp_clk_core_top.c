// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "clk", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "clk", __func__, __LINE__

#include <linux/io.h>
#include <linux/device.h>
#include <linux/version.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/err.h>
#include "xrisp_top.h"
#include "xrisp_clk_core.h"
#include "xrisp_log.h"

struct xrisp_clk_data *xrisp_clk_priv_p;

static int xrisp_clk_probe(struct platform_device *pdev)
{
	int ret = 0;
	int i;
	int clk_type_num;

	clk_type_num = clk_init_data_size;

	XRISP_PR_INFO("enter xrisp_clk probe");
	xrisp_clk_priv_p =
		devm_kzalloc(&pdev->dev, sizeof(struct xrisp_clk_data) * clk_type_num, GFP_KERNEL);
	if (xrisp_clk_priv_p == NULL) {
		XRISP_PR_ERROR("%s Out of memory", __func__);
		return -ENOMEM;
	}
	memset(xrisp_clk_priv_p, 0, sizeof(struct xrisp_clk_data) * clk_type_num);

	for (i = 0; i < clk_type_num; i++) {
		int clk_id = clk_init_data[i].clk_id;
		const char *clk_type_name = clk_init_data[i].type_name;
		int clk_num = clk_init_data[i].clk_num;
		struct xrisp_clk_data *priv = NULL;

		if (clk_id >= clk_type_num || clk_id < 0) {
			XRISP_PR_ERROR("%s clk_id %d is out of range", __func__, clk_id);
			continue;
		}
		priv = &xrisp_clk_priv_p[clk_id];

		xrisp_clk_init_priv_data(priv, &pdev->dev, clk_num, clk_type_name, clk_init_data[i].clk_name_arr);
	}

	platform_set_drvdata(pdev, xrisp_clk_priv_p);

	for (i = 0; i < clk_type_num; i++) {
		int clk_id = clk_init_data[i].clk_id;
		struct xrisp_clk_data *priv = NULL;

		if (clk_id >= clk_type_num || clk_id < 0) {
			XRISP_PR_ERROR("%s clk_id %d is out of range", __func__, clk_id);
			continue;
		}
		priv = &xrisp_clk_priv_p[clk_id];

		clk_debugfs_init(priv);
	}

	return ret;
}

static void xrisp_clk_remove(struct platform_device *pdev)
{
	int i;

	clk_debugfs_exit();

	if (xrisp_clk_priv_p) {
		for (i = 0; i < clk_init_data_size; i++)
			xrisp_clk_release_devs(&xrisp_clk_priv_p[i]);
		xrisp_clk_priv_p = NULL;
	}
}

static const struct of_device_id xrisp_clk_of_match[] = {
	{
		.compatible = "xring,cam-isp-clk",
	},
	{},
};
static struct platform_driver xrisp_clk_driver = {
	.probe = xrisp_clk_probe,
	.remove = xrisp_clk_remove,
	.driver = {
			.name = "cam-isp-clk",
			.of_match_table = xrisp_clk_of_match,
		},
};

int xrisp_clk_init(void)
{
	return platform_driver_register(&xrisp_clk_driver);
}

void xrisp_clk_exit(void)
{
	platform_driver_unregister(&xrisp_clk_driver);
}

MODULE_AUTHOR("dongjunbo <dongjunbo@xiaomi.com>");
MODULE_DESCRIPTION("Clk Driver for ISP");
MODULE_LICENSE("GPL v2");
