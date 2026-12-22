// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "xrisp_clk_common.h"
#include "xrisp_clk.h"
#include <linux/err.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/slab.h>


#define DTS_REG_ATTRIBUTE_NUM	4

DEFINE_SPINLOCK(g_xrisp_clk_lock);

static struct clk_hw_onecell_data *g_xrisp_clk_hw_data;

struct clk_base {
	unsigned int id;
	void __iomem *base;
};

static struct clk_base base_desc[XRISP_CLK_MAX_BASECRG] = {
	[XRISP_CLK_MEDIA2CRG] = { XRISP_CLK_MEDIA2CRG, 0 },
	[XRISP_CLK_ISPCRG]    = { XRISP_CLK_ISPCRG, 0 },
	[XRISP_CLK_ISPMCU]    = { XRISP_CLK_ISPMCU, 0 },
};

void __iomem *get_xrisp_clk_base(unsigned int id)
{
	if (id >= XRISP_CLK_MAX_BASECRG) {
		xrisp_clkerr("invalid base id %u\n", id);
		return NULL;
	}
	return base_desc[id].base;
}
EXPORT_SYMBOL_GPL(get_xrisp_clk_base);

spinlock_t *get_xrisp_clk_lock(void)
{
	return &g_xrisp_clk_lock;
}
EXPORT_SYMBOL_GPL(get_xrisp_clk_lock);

struct clk_hw_onecell_data **xrisp_clk_hw_data_get(void)
{
	return &g_xrisp_clk_hw_data;
}
EXPORT_SYMBOL_GPL(xrisp_clk_hw_data_get);

int xrisp_crg_base_address_init(struct platform_device *pdev, unsigned long type)
{
	unsigned int reg[DTS_REG_ATTRIBUTE_NUM];
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	if (of_property_read_u32_array(np, "reg", reg, DTS_REG_ATTRIBUTE_NUM)) {
		xrisp_clkerr("get dts reg attribute info failed!\n");
		return -ENOENT;
	}

	base_desc[type].base = devm_ioremap(dev, reg[1], reg[3]);
	if (IS_ERR(base_desc[type].base)) {
		xrisp_clkerr("clk %lu ioremap error!\n", type);
		return PTR_ERR(base_desc[type].base);
	}

	//xrisp_clkinfo("clock addr map,base type=%lu\n", type);

	return 0;
}
EXPORT_SYMBOL_GPL(xrisp_crg_base_address_init);

void xrisp_unregister_hw_clocks(struct clk_hw *hws[], unsigned int count)
{
	unsigned int i;

	if (hws == NULL) {
		xrisp_clkerr("hws is NULL!\n");
		return;
	}

	for (i = 0; i < count; i++) {
		if (!IS_ERR_OR_NULL(hws[i]))
			clk_hw_unregister(hws[i]);
	}
}
EXPORT_SYMBOL_GPL(xrisp_unregister_hw_clocks);

struct clk_hw *xrisp_clk_hw_get(unsigned int clk_id)
{
	struct clk_hw_onecell_data *hw_data = g_xrisp_clk_hw_data;

	if (!hw_data) {
		xrisp_clkerr("g_xrisp_clk_hw_data do not init!\n");
		return NULL;
	}

	if (clk_id >= hw_data->num) {
		xrisp_clkerr("clk id err %u\n", clk_id);
		return NULL;
	}

	return hw_data->hws[clk_id];
}
EXPORT_SYMBOL_GPL(xrisp_clk_hw_get);
