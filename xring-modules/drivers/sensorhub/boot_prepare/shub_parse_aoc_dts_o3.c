// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/kernel.h>
#include <soc/xring/securelib/securec.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <linux/io.h>
#include "shub_private_dts.h"

static int aoc_cam_wldo_dts_parse(struct device_node *aoc_root,
	struct cam_wldo_info  *wldo_dev, char *wldo_name)
{
	struct device_node *child = NULL;
	const char *strings;
	uint32_t val = 0;
	int count, i, ret = 0;

	child = of_find_node_by_name(aoc_root, wldo_name);
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("aoc_wldo node not found!\n");
		return ret;
	}

	if (of_property_read_string(child, "i2c_mst_name", &strings)) {
		pr_err("of_property_read_string :i2c_mst_name, failed!");
		return -EINVAL;
	}
	memcpy_toio(wldo_dev->i2c_mst_name, strings, strlen(strings));

	if (of_property_read_u32(child, "i2c_mst_port", &val)) {
		pr_err("of_property_read_u32 i2c_mst_port failed!\n");
		return -EINVAL;
	}
	writew((uint16_t)val, &wldo_dev->i2c_mst_port);

	if (of_property_read_u32(child, "wldo_chipid", &val)) {
		pr_err("of_property_read_u32 wldo_chipid failed!\n");
		return -EINVAL;
	}
	writew((uint16_t)val, &wldo_dev->wldo_chipid);

	if (of_property_read_u32(child, "wldo_chipid_addr", &val)) {
		pr_err("of_property_read_u32 wldo_chipid_addr failed!\n");
		return -EINVAL;
	}
	writew((uint16_t)val, &wldo_dev->wldo_chipid_addr);

	if (of_property_read_u32(child, "wldo_en_addr", &val)) {
		pr_err("of_property_read_u32 wldo_en_addr failed!\n");
		return -EINVAL;
	}
	writew((uint16_t)val, &wldo_dev->wldo_en_addr);

	if (of_property_read_u32(child, "wldo_slave_addr", &val)) {
		pr_err("of_property_read_u32 wldo_slave_addr failed!\n");
		return -EINVAL;
	}
	writew((uint16_t)val, &wldo_dev->wldo_slave_addr);

	count = of_property_count_strings(child, "pre_gpio_names");
	if (count <= 0) {
		pr_info("no pre_gpio_names found.");
		count = 0;
	}
	wldo_dev->pre_gpio_cnt = count;

	for (i = 0; i < count; i++) {
		if (of_property_read_u32_index(child, "pre_gpio_nums", i, &val)) {
			pr_err("of_property_read_u32 pre_gpio_nums failed!,maby not used!\n");
			return -EINVAL;
		}
		writew((uint16_t)val, &wldo_dev->pre_gpio[i]);
	}

	if (of_property_read_u32(child, "wldo_en_io_num", &val))
		pr_info("of_property_read_u32 wldo_en_io_num failed!,maby not used!\n");
	writew((uint16_t)val, &wldo_dev->en_gpio);

	if (of_property_read_u32(child, "wldo_i2c_freq", &wldo_dev->wldo_i2c_freq)) {
		pr_err("of_property_read_u32 wldo_i2c_freq failed!\n");
		return -EINVAL;
	}

	if (of_property_read_u32(child, "delay_after_rst", &wldo_dev->delay_after_rst))
		pr_info("of_property_read_u32 delay_after_rst failed,maby not used!\n");

	count = of_property_count_strings(child, "ldo_names");
	if (count <= 0) {
		pr_err("no subldo-names found.");
		count = 0;
		return -EINVAL;
	}
	wldo_dev->ldo_count = count;

	for (i = 0; i < count; i++) {
		if (of_property_read_u32_index(child, "ldo_regaddrs", i, &val)) {
			pr_err("get ldo_regaddrs[%d] failed.", i);
			return -EINVAL;
		}
		writew((uint16_t)val, &wldo_dev->ldo_regaddr[i]);

		if (of_property_read_u32_index(child, "ldo_volt_base", i, &wldo_dev->ldo_volt_base[i])) {
			pr_err("get ldo_volt_base[%d] failed.", i);
			return -EINVAL;
		}

		if (of_property_read_u32_index(child, "ldo_volt_step", i, &wldo_dev->ldo_volt_step[i])) {
			pr_err("get ldo_volt_step[%d] failed.", i);
			return -EINVAL;
		}
		pr_info("ldo_regaddr[%d]=%d, ldo_volt_base[%d]=%d,ldo_volt_step[%d]=%d\n",
			i, wldo_dev->ldo_regaddr[i], i, wldo_dev->ldo_volt_base[i], i, wldo_dev->ldo_volt_step[i]);
	}

	return 0;
}

static int aoc_cam_csiphy_dts_parse(struct device_node *aoc_root,
	struct csiphy_info *csiphy)
{
	struct device_node *child = NULL;
	const char *strings;
	int  ret = 0;
	uint32_t val = 0;
	int i = 0;

	child = of_find_node_by_name(aoc_root, "csiphy");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("csiphy node not found!\n");
		return ret;
	}

	if (of_property_read_string_index(child, "csi-fixvp", i, &strings)) {
		pr_err("of_property_read_string_index :csi-fixvp, failed!");
		return -EINVAL;
	}
	memcpy_toio(csiphy->csi_fixvp, strings, strlen(strings));

	if (of_property_read_string_index(child, "volt-names", i, &strings)) {
		pr_err("of_property_read_string_index :volt-names, failed!");
		return -EINVAL;
	}
	memcpy_toio(csiphy->volt_names, strings, strlen(strings));

	if (of_property_read_string_index(child, "clk_name", i, &strings)) {
		pr_err("of_property_read_string_index :clk_name, failed!");
		return -EINVAL;
	}
	memcpy_toio(csiphy->clk_name, strings, strlen(strings));

	if (of_property_read_u32_index(child, "clk_rate_low", i, &val)) {
		pr_err("get clk_rate_low :%d failed.", i);
		return -EINVAL;
	}
	writew((uint16_t)val, &csiphy->clk_rate_low);

	if (of_property_read_u32_index(child, "clk_rate_standby", i, &val)) {
		pr_err("get clk_rate_standby :%d failed.", i);
		return -EINVAL;
	}
	writew((uint16_t)val, &csiphy->clk_rate_standby);

	if (of_property_read_u32_index(child, "clk_rate_normal", i, &val)) {
		pr_err("get clk_rate_normal :%d failed.", i);
		return -EINVAL;
	}
	writew((uint16_t)val, &csiphy->clk_rate_normal);

	pr_info("csi_fixvp %s, volt_names %s, clk_name %s\n",
		csiphy->csi_fixvp, csiphy->volt_names, csiphy->clk_name);

	pr_info("clk_rate_low %d, clk_rate_standby %d, clk_rate_normal %d\n",
		csiphy->clk_rate_low, csiphy->clk_rate_standby, csiphy->clk_rate_normal);

	return 0;
}

static int aoc_cam_gpio_dts_parse(struct device_node *aoc_root,
	struct cam_io_info *cam_io)
{
	struct device_node *child = NULL;
	uint32_t val = 0;
	const char *strings;
	int count, i, ret = 0;

	child = of_find_node_by_name(aoc_root, "aoc_gpio");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("aoc_gpio node not found!\n");
		return ret;
	}
	count = of_property_count_strings(child, "gpio-names");
	if (count <= 0) {
		pr_err("no gpio-names found.");
		count = 0;
		return -EINVAL;
	}
	cam_io->gpio_count = count;
	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(child, "gpio-names", i, &strings)) {
			pr_err("get gpio-names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(cam_io->gpios[i].name, strings, strlen(strings));
		if (of_property_read_u32_index(child, "gpio-nums", i, &cam_io->gpios[i].gpio_num)) {
			pr_err("get gpio-nums :%d failed.", i);
			return -EINVAL;
		}
		if (of_property_read_u32_index(child, "gpio-mode", i, &val)) {
			pr_err("get gpio-mode :%d failed.", i);
			return -EINVAL;
		}
		writew((uint16_t)val, &cam_io->gpios[i].mode);
	}
	return 0;
}

static int aoc_cam_rgltr_info_dts_parse(struct device_node *aoc_root,
	struct cam_rgltr_info *cam_rgltr)
{
	struct device_node *child = NULL;
	const char *strings;
	int count, i, ret = 0;

	child = of_find_node_by_name(aoc_root, "cam_rgltr");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("cam_rgltr node not found!\n");
		return ret;
	}

	if (of_property_read_string(child, "wldo_name", &strings)) {
		pr_err("get wldo_name failed.");
		return -EINVAL;
	}
	memcpy_toio(cam_rgltr->wldo_name, strings, strlen(strings));

	count = of_property_count_strings(child, "volt-names");
	if (count <= 0) {
		pr_err("no volt-names found.");
		count = 0;
		return -EINVAL;
	}
	cam_rgltr->cam_rgltr_cnt = count;

	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(child, "volt-names", i, &strings)) {
			pr_err("get ldo-names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(cam_rgltr->rgltr_dev[i].name, strings, strlen(strings));

		if (of_property_read_string_index(child, "ldo-names", i, &strings)) {
			pr_err("get ldo-names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(cam_rgltr->rgltr_dev[i].ldo_dev.ldo_name, strings, strlen(strings));
		cam_rgltr->rgltr_dev[i].ldo_dev.index = i;

		if (of_property_read_u32_index(child, "rgltr-min-voltage", i, &cam_rgltr->rgltr_dev[i].min_volt)) {
			pr_err("get rgltr-min-voltage :%d failed.", i);
			return -EINVAL;
		}

		if (of_property_read_u32_index(child, "rgltr-max-voltage", i, &cam_rgltr->rgltr_dev[i].max_volt)) {
			pr_err("get rgltr-max-voltage :%d failed.", i);
			return -EINVAL;
		}
	}

	return 0;
}

static int aoc_cam_clk_dts_parse(struct device_node *aoc_root,
	struct cam_clk_info *cam_clk)
{
	struct device_node *child = NULL;
	const char *strings;
	int count = 0;
	int i = 0;

	child = of_find_node_by_name(aoc_root, "clk_info");
	if (child == NULL) {
		pr_info("clk_info node not found!\n");
		return 0;
	}
	count = of_property_count_strings(child, "clock-names");
	if (count <= 0) {
		pr_err("no clock-names found.");
		count = 0;
		return -EINVAL;
	}
	cam_clk->clk_cnt = count;
	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(child, "clock-names", i, &strings)) {
			pr_err("get clock-names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(cam_clk->name, strings, strlen(strings));

		if (of_property_read_u32_index(child, "clock-nums", i, &cam_clk->clock)) {
			pr_err("get clock :%d failed.", i);
			return -EINVAL;
		}

		if (of_property_read_u32_index(child, "clock-rates-normal", i, &cam_clk->clk_rate_normal)) {
			pr_err("get gpio-mode :%d failed.", i);
			return -EINVAL;
		}
	}
	return 0;
}

static int aoc_cam_power_dts_parse(struct device_node *aoc_root,
	struct cam_power_info *cam_power, struct device_node *child)
{
	uint32_t val = 0;
	int i = 0, ret = 0;

	if (child == NULL) {
		ret = -ENODEV;
		pr_err("csiphy node not found!\n");
		return ret;
	}

	if (of_property_read_u32_index(child, "aoc_cam_id", i, &val)) {
		pr_err("get aoc_cam_id :%d failed.", i);
		return -EINVAL;
	}
	writew((uint8_t)val, &cam_power->aoc_cam_id);

	if (of_property_read_u32_index(child, "ap_cam_id", i, &val)) {
		pr_err("get ap_cam_id :%d failed.", i);
		return -EINVAL;
	}
	writew((uint8_t)val, &cam_power->ap_cam_id);

	if (of_property_read_u32_index(child, "int_gpio", i, &val)) {
		pr_err("not found int_gpio");
		val = 0;
	}
	writew((uint8_t)val, &cam_power->int_gpio);

	ret = aoc_cam_rgltr_info_dts_parse(child, &cam_power->cam_rgltr);
	if (ret)
		pr_info("aoc_cam_rgltr_info_dts_parse not found!\n");

	ret = aoc_cam_gpio_dts_parse(child, &cam_power->cam_io);
	if (ret) {
		pr_err("aoc_cam_gpio_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	ret = aoc_cam_clk_dts_parse(child, &cam_power->cam_clk);
	if (ret) {
		pr_err("aoc_cam_clk_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	return 0;
}

int shub_parse_aoc_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block)
{
	struct sh_dts_aoc_cam_power_info *aoc_power_info = &dts_mem_block->aoc_power_info;
	struct device_node *aoc_root = NULL;
	const char *strings;
	int aoc_cam_count, wldo_count, i, ret, aoc_cam_id = 0;
	char aoc_cam_name[SH_AOC_NAME_LEN];
	struct device_node *child = NULL;

	aoc_root = of_find_node_by_name(parent, "aoc_cam");
	if (aoc_root == NULL) {
		ret = -ENODEV;
		pr_err("%s node not found!\n", "aoc_cam");
		return ret;
	}
	if (!of_device_is_available(aoc_root)) {
		ret = -EINVAL;
		pr_err("%s node not enabled!\n", "aoc_front");
		return ret;
	}

	aoc_cam_count = of_property_count_strings(aoc_root, "aoc_cam_names");
	if (aoc_cam_count <= 0 || aoc_cam_count > SH_AOC_CAM_MAX) {
		pr_err("aoc_cam_names count = %d.", aoc_cam_count);
		aoc_cam_count = 0;
		return -EINVAL;
	}
	aoc_power_info->aoc_cam_cnt = aoc_cam_count;

	wldo_count = of_property_count_strings(aoc_root, "aoc_wldo_names");
	if (wldo_count <= 0 || wldo_count > SH_AOC_WLDO_MAX) {
		pr_info("aoc_wldo not found.");
		wldo_count = 0;
	}
	aoc_power_info->wldo_dev_cnt = wldo_count;

	for (i = 0; i < wldo_count; i++) {
		if (of_property_read_string_index(aoc_root, "aoc_wldo_names", i, &strings)) {
			pr_err("get aoc_wldo_namess :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(aoc_power_info->wldo_dev[i].wldo_name, strings, strlen(strings));

		ret = aoc_cam_wldo_dts_parse(aoc_root, &aoc_power_info->wldo_dev[i], aoc_power_info->wldo_dev[i].wldo_name);
		if (ret) {
			pr_err("aoc_cam_wldo_dts_parse failed, ret = %d!\n", ret);
			return ret;
		}
	}

	ret = aoc_cam_csiphy_dts_parse(aoc_root, &aoc_power_info->csiphy);
	if (ret) {
		pr_err("aoc_cam_csiphy_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	for (i = 0; i < SH_AOC_CAM_MAX; i++)
		aoc_power_info->cam_power[i].is_used = 0;

	for (i = 0; i < aoc_cam_count; i++) {
		if (of_property_read_string_index(aoc_root, "aoc_cam_names", i, &strings)) {
			pr_err("get aoc_cam_names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(aoc_cam_name, strings, strlen(strings));

		child = of_find_node_by_name(aoc_root, aoc_cam_name);
		if (child == NULL) {
			ret = -ENODEV;
			pr_err("aoc camera node not found!\n");
			return ret;
		}

		if (of_property_read_u32_index(child, "aoc_cam_id", 0, &aoc_cam_id)) {
			pr_err("get aoc_cam_id :%d failed.", i);
			return -EINVAL;
		}

		if (aoc_cam_id >= SH_AOC_CAM_MAX) {
			pr_err("aoc_cam_id :%d failed.", aoc_cam_id);
			return -EINVAL;
		}

		ret = aoc_cam_power_dts_parse(aoc_root, &aoc_power_info->cam_power[aoc_cam_id], child);
		if (ret) {
			pr_err("aoc_cam_power_dts_parse failed, ret = %d!\n", ret);
			return ret;
		}
		aoc_power_info->cam_power[aoc_cam_id].is_used = 1;
	}

	pr_info("%s success!\n", __func__);
	return 0;
}
EXPORT_SYMBOL(shub_parse_aoc_dts);
