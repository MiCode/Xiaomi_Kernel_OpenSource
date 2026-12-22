// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include <linux/types.h>
#include <linux/io.h>
#include <linux/units.h>
#include <linux/ioport.h>
#include <linux/of.h>
#include <bm_shift.h>
#include "ddr_pub_res_ops.h"

static void __iomem *g_ddr_type_freq_addr;
static void __iomem *g_ddr_oprate_state_addr;

int ddr_pub_res_remap(struct device *dev)
{
	int ret;
	unsigned int ddr_type_freq_reg, ddr_oprate_state_reg;

	ret = of_property_read_u32_array(dev->of_node, "ddr_type_freq_reg", &ddr_type_freq_reg, 1);
	if (ret != 0) {
		dev_err(dev, "Failed to get ddr_type_freq_reg\n");
		return -EINVAL;
	}

	g_ddr_type_freq_addr = devm_ioremap(dev, (resource_size_t)(ddr_type_freq_reg), sizeof(unsigned int));
	if (g_ddr_type_freq_addr == NULL) {
		dev_err(dev, "ddr_type_freq_reg ioremap failed\n");
		return -ENOMEM;
	}

	ret = of_property_read_u32_array(dev->of_node, "ddr_oprate_state_reg", &ddr_oprate_state_reg, 1);
	if (ret != 0) {
		dev_err(dev, "Failed to get ddr_oprate_state_reg\n");
		return -EINVAL;
	}

	g_ddr_oprate_state_addr = devm_ioremap(dev, (resource_size_t)(ddr_oprate_state_reg), sizeof(unsigned int));
	if (g_ddr_oprate_state_addr == NULL) {
		dev_err(dev, "ddr_oprate_state_reg ioremap failed\n");
		return -ENOMEM;
	}

	return 0;
}

unsigned long ddr_get_current_freq(void)
{
	unsigned long freq_mbps;

	freq_mbps = (unsigned long)((readl(g_ddr_type_freq_addr) & 0x00007FFF)
		>> 0);
	return freq_mbps * HZ_PER_MHZ;
}

enum ddr_mode ddr_get_current_mode(void)
{
	return (enum ddr_mode)((readl(g_ddr_oprate_state_addr) & 0x00000200)
		>> 9);
}

enum ddr_type ddr_get_type(void)
{
	return (enum ddr_type)((readl(g_ddr_type_freq_addr) & 0x00008000)
		>> 15);
}

unsigned int ddr_get_lock_mode(void)
{
	return ((readl(g_ddr_oprate_state_addr) & 0x00000C00)
		>> 10);
}
