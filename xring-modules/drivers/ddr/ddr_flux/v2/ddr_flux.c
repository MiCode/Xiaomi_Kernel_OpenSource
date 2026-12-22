// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#include "ddr_flux/ddr_flux_internal.h"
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
#include <soc/xring/ddr_flux.h>
#include <soc/xring/perf_actuator.h>
#include <ddr_spec_define.h>
#include <ddr_soc_define.h>

#define L_REG			0
#define H_REG			1
#define REG_NUM			2
#define CMD_GET_DDR_FLUX	PERF_R_CMD(GET_DDR_FLUX, struct ddr_throughput)
#undef pr_fmt
#define pr_fmt(fmt)		"ddr_flux: " fmt

struct ddr_flux {
	void __iomem *ddr_flux_rd_addr[0x4][REG_NUM];
	void __iomem *ddr_flux_wr_addr[0x4][REG_NUM];
	unsigned long long ddr_flux_rd_bytes;
	unsigned long long ddr_flux_wr_bytes;
	unsigned int ddr_cnt_to_bytes;
	struct mutex flux_mutex;
	bool flux_initialized;
};

static struct ddr_flux g_ddr_flux;

static unsigned long long get_ddr_flux_cnt(void __iomem *l_reg, void __iomem *h_reg)
{
	unsigned long long cntl0, cnth0;
	unsigned long long cntl1, cnth1;

	cntl0 = readl(l_reg);
	cnth0 = readl(h_reg);
	cntl1 = readl(l_reg);
	cnth1 = readl(h_reg);

	return (cnth1 == cnth0) ? ((cnth1 << 32) | cntl1) : ((cnth0 << 32) | cntl0);
}

static int ddr_flux_dts_proccess(struct device_node *ddr_flux_node)
{
	int ret;
	unsigned int ch;
	unsigned int num;
	unsigned int ddr_flux_rd_reg[REG_NUM];
	unsigned int ddr_flux_wr_reg[REG_NUM];

	ret = of_property_read_u32_array(ddr_flux_node, "ddr_flux_rd_reg",
		ddr_flux_rd_reg, REG_NUM);
	if (ret) {
		pr_err("Failed to get ddr_flux_rd_reg!\n");
		return -EINVAL;
	}

	ret = of_property_read_u32_array(ddr_flux_node, "ddr_flux_wr_reg",
		ddr_flux_wr_reg, REG_NUM);
	if (ret) {
		pr_err("Failed to get ddr_flux_wr_reg!\n");
		return -EINVAL;
	}

	ret = of_property_read_u32_array(ddr_flux_node, "ddr_cnt_to_bytes",
		&g_ddr_flux.ddr_cnt_to_bytes, 1);
	if (ret) {
		pr_err("Failed to get ddr_cnt_to_bytes!\n");
		return -EINVAL;
	}

	for (ch = 0; ch < 0x4; ch++) {
		for (num = 0; num < REG_NUM; num++) {
			g_ddr_flux.ddr_flux_rd_addr[ch][num] = ioremap(ddr_flux_rd_reg[num] +
				(ch) * 0x2100000, sizeof(unsigned int));
			g_ddr_flux.ddr_flux_wr_addr[ch][num] = ioremap(ddr_flux_wr_reg[num] +
				(ch) * 0x2100000, sizeof(unsigned int));
			if (!g_ddr_flux.ddr_flux_rd_addr[ch][num] ||
					!g_ddr_flux.ddr_flux_wr_addr[ch][num]) {
				pr_err("Failed to ioremap ddr_flux_addr!\n");
				return -EINVAL;
			}
		}
	}

	return 0;
}

int get_ddr_throughput(struct ddr_throughput *throughput)
{
	unsigned int ch;
	unsigned long long rd_cnt = 0;
	unsigned long long wr_cnt = 0;

	if (throughput == NULL) {
		pr_err("get ddr throughput input is NULL!\n");
		return -EINVAL;
	}

#ifdef CONFIG_DDR_SAMPLE_BACK
	throughput->rd_bytes = 0;
	throughput->wr_bytes = 0;
	return 0;
#endif

	if (!g_ddr_flux.flux_initialized) {
		pr_err("ddr flux no probe!\n");
		return -EINVAL;
	}

	mutex_lock(&g_ddr_flux.flux_mutex);

	for (ch = 0; ch < 0x4; ch++) {
		rd_cnt += get_ddr_flux_cnt(g_ddr_flux.ddr_flux_rd_addr[ch][L_REG],
			g_ddr_flux.ddr_flux_rd_addr[ch][H_REG]);
		wr_cnt += get_ddr_flux_cnt(g_ddr_flux.ddr_flux_wr_addr[ch][L_REG],
			g_ddr_flux.ddr_flux_wr_addr[ch][H_REG]);
	}

	throughput->rd_bytes = rd_cnt * g_ddr_flux.ddr_cnt_to_bytes;
	throughput->wr_bytes = wr_cnt * g_ddr_flux.ddr_cnt_to_bytes;

	mutex_unlock(&g_ddr_flux.flux_mutex);

	return 0;
}
EXPORT_SYMBOL_GPL(get_ddr_throughput);

static int perf_actuator_get_ddr_flux(void __user *uarg)
{
	int ret;
	struct ddr_throughput throughput;

	if (uarg == NULL)
		return -EINVAL;

	ret = get_ddr_throughput(&throughput);
	if (ret != 0)
		return ret;

	if (copy_to_user(uarg, &throughput, sizeof(struct ddr_throughput)))
		return -EFAULT;

	return 0;
}

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)

static ssize_t ddr_flux_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int ret;
	int cnt = 0;

	struct ddr_throughput throughput;

	ret = get_ddr_throughput(&throughput);
	if (ret) {
		pr_err("get_ddr_throughput err!\n");
		return -EINVAL;
	}

	cnt += sprintf(buf + cnt, "ddr flux rd bytes: 0x%llx\n", throughput.rd_bytes);
	cnt += sprintf(buf + cnt, "ddr flux wr bytes: 0x%llx\n", throughput.wr_bytes);

	return cnt;
}

static DEVICE_ATTR_RO(ddr_flux);

static struct attribute *g_ddr_flux_attrs[] = {
	&dev_attr_ddr_flux.attr,
	NULL,
};

static struct attribute_group g_ddr_flux_attr_group = {
	.attrs = g_ddr_flux_attrs,
};
#endif

static int ddr_flux_probe(struct platform_device *pdev)
{
	int ret;
	struct device *dev = &pdev->dev;

	ret = ddr_flux_dts_proccess(dev->of_node);
	if (ret) {
		pr_err("failed to ddr_flux_dts_proccess!\n");
		return -EINVAL;
	}

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	ret = sysfs_create_group(&dev->kobj, &g_ddr_flux_attr_group);
	if (ret) {
		pr_err("failed to create sysfs group!\n");
		return -EINVAL;
	}
#endif

	mutex_init(&g_ddr_flux.flux_mutex);
	g_ddr_flux.flux_initialized = true;

	register_perf_actuator(CMD_GET_DDR_FLUX, perf_actuator_get_ddr_flux);

	pr_info("ddr flux probe success!\n");

	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6,12,0)
static int ddr_flux_remove(struct platform_device *pdev)
{
	unsigned int ch;
	unsigned int num;

	mutex_lock(&g_ddr_flux.flux_mutex);

	unregister_perf_actuator(CMD_GET_DDR_FLUX);

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	sysfs_remove_group(&pdev->dev.kobj, &g_ddr_flux_attr_group);
#endif

	for (ch = 0; ch < 0x4; ch++) {
		for (num = 0; num < REG_NUM; num++) {
			if (g_ddr_flux.ddr_flux_rd_addr[ch][num])
				iounmap(g_ddr_flux.ddr_flux_rd_addr[ch][num]);

			if (g_ddr_flux.ddr_flux_wr_addr[ch][num])
				iounmap(g_ddr_flux.ddr_flux_wr_addr[ch][num]);
		}
	}

	mutex_unlock(&g_ddr_flux.flux_mutex);
	mutex_destroy(&g_ddr_flux.flux_mutex);
	pr_info("ddr flux remove success!\n");

	return 0;
}
#else
static void ddr_flux_remove(struct platform_device *pdev)
{
	unsigned int ch;
	unsigned int num;

	mutex_lock(&g_ddr_flux.flux_mutex);

	unregister_perf_actuator(CMD_GET_DDR_FLUX);

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	sysfs_remove_group(&pdev->dev.kobj, &g_ddr_flux_attr_group);
#endif

	for (ch = 0; ch < 0x4; ch++) {
		for (num = 0; num < REG_NUM; num++) {
			if (g_ddr_flux.ddr_flux_rd_addr[ch][num])
				iounmap(g_ddr_flux.ddr_flux_rd_addr[ch][num]);

			if (g_ddr_flux.ddr_flux_wr_addr[ch][num])
				iounmap(g_ddr_flux.ddr_flux_wr_addr[ch][num]);
		}
	}

	mutex_unlock(&g_ddr_flux.flux_mutex);
	mutex_destroy(&g_ddr_flux.flux_mutex);
	pr_info("ddr flux remove success!\n");
}
#endif

static const struct of_device_id g_ddr_flux_table[] = {
	{.compatible = "xring,ddr_flux"},
	{},
};

MODULE_DEVICE_TABLE(of, g_ddr_flux_table);

static struct platform_driver g_ddr_flux_driver = {
	.probe = ddr_flux_probe,
	.remove = ddr_flux_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "ddr_flux",
		.of_match_table = g_ddr_flux_table,
	},
};

int ddr_flux_init(void)
{
	return platform_driver_register(&g_ddr_flux_driver);
}

void ddr_flux_exit(void)
{
	platform_driver_unregister(&g_ddr_flux_driver);
}
