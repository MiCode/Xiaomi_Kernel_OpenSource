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

static int ois_cam_rgltr_info_dts_parse(struct device_node *ois_root,
	struct ois_rgltr_info *ois_rgltr)
{
	struct device_node *child = NULL;
	uint32_t val = 0;
	const char *strings;
	int i = 0;
	int ret = 0;

	child = of_find_node_by_name(ois_root, "ois_rgltr");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("ois_rgltr node not found!\n");
		return ret;
	}

	if (of_property_read_string(child, "wldo_name", &strings)) {
		pr_err("get wldo_name failed.");
		return -EINVAL;
	}
	memcpy_toio(ois_rgltr->wldo_name, strings, strlen(strings));

	if (of_property_read_u32_index(child, "i2c_mst_port", i, &val)) {
		pr_err("get i2c_mst_port :%d failed.", i);
		return -EINVAL;
	}
	ois_rgltr->i2c_mst_port = val;

	if (of_property_read_u32_index(child, "rgltr_slave_addr", i, &val)) {
		pr_err("get rgltr_slave_addr :%d failed.", i);
		return -EINVAL;
	}
	ois_rgltr->rgltr_slave_addr = val;


	if (of_property_read_u32_index(child, "wldo_i2c_freq", i, &ois_rgltr->wldo_i2c_freq)) {
		pr_err("get rgltr-min-voltage :%d failed.", i);
		return -EINVAL;
	}
	pr_info("get wldo_i2c_freq %d", ois_rgltr->wldo_i2c_freq);

	if (of_property_read_u32_index(child, "ldo_regaddrs", i, &ois_rgltr->ldo_regaddrs)) {
		pr_err("get rgltr-min-voltage :%d failed.", i);
		return -EINVAL;
	}
	pr_info("get ldo_regaddrs %d", ois_rgltr->ldo_regaddrs);

	if (of_property_read_u32_index(child, "rgltr-voltage", i, &ois_rgltr->volt)) {
		pr_err("get rgltr-max-voltage :%d failed.", i);
		return -EINVAL;
	}
	pr_info("get max_volt %d", ois_rgltr->volt);

	if (of_property_read_u32(child, "shub_power_ctl", &val)) {
		pr_err("shub_power_ctl failed!\n");
		return -EINVAL;
	}
	ois_rgltr->shub_power_ctl = val;
	pr_info("shub_power_ctl %d.\n", ois_rgltr->shub_power_ctl);

	return 0;
}

static int ois_config_dts_parse(struct device_node *ois_root,
	struct ois_config_info *ois_config)
{
	struct device_node *child = NULL;
	uint32_t val = 0;
	int ret = 0;

	child = of_find_node_by_name(ois_root, "ois");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("ois node not found!\n");
		return ret;
	}

	if (of_property_read_u32(child, "spi_bus_num", &val)) {
		pr_err("of_property_read_u32 spi_bus_num failed!\n");
		return -EINVAL;
	}
	ois_config->spi_bus_num = val;
	pr_info("spi_bus_num %d.\n", ois_config->spi_bus_num);

	if (of_property_read_u32(child, "spi_bus_speed_khz", &val)) {
		pr_err("of_property_read_u32 spi_bus_speed_khz failed!\n");
		return -EINVAL;
	}
	ois_config->spi_bus_speed_khz = val;
	pr_info("spi_bus_speed_khz %d.\n", ois_config->spi_bus_speed_khz);

	if (of_property_read_u32(child, "ois_bus_num", &val)) {
		pr_err("of_property_read_u32 ois_bus_num failed!\n");
		return -EINVAL;
	}
	ois_config->ois_bus_num = val;
	pr_info("ois_bus_num %d.\n", ois_config->ois_bus_num);

	if (of_property_read_u32(child, "ois_slave_addr", &val)) {
		pr_err("of_property_read_u32 ois_slave_addr failed!\n");
		return -EINVAL;
	}
	ois_config->ois_slave_addr = val;
	pr_info("ois_slave_addr %x.\n", ois_config->ois_slave_addr);

	if (of_property_read_u32(child, "bus_speed_khz", &val)) {
		pr_err("of_property_read_u32 bus_speed_khz failed!\n");
		return -EINVAL;
	}
	ois_config->bus_speed_khz = val;
	pr_info("bus_speed_khz %d.\n", ois_config->bus_speed_khz);

	return 0;
}


static int ois_cam_gpio_dts_parse(struct device_node *ois_root,
	struct ois_io_info *ois_io)
{
	struct device_node *child = NULL;
	uint32_t val = 0;
	const char *strings;
	int count = 0;
	int i = 0;
	int ret = 0;

	child = of_find_node_by_name(ois_root, "gpio");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("gpio node not found!\n");
		return ret;
	}
	count = of_property_count_strings(child, "gpio-names");
	if (count <= 0) {
		pr_err("no gpio-names found.");
		count = 0;
		return -EINVAL;
	}
	ois_io->gpio_count = count;
	pr_info("gpio count %d", count);

	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(child, "gpio-names", i, &strings)) {
			pr_err("get gpio-names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(ois_io->gpios_config[i].name, strings, strlen(strings));
		if (of_property_read_u32_index(child, "gpio-nums", i, &val)) {
			pr_err("get gpio-nums :%d failed.", i);
			return -EINVAL;
		}
		ois_io->gpios_config[i].gpio_num = val;

		if (of_property_read_u32_index(child, "gpio-mode", i, &val)) {
			pr_err("get gpio-mode :%d failed.", i);
			return -EINVAL;
		}
		ois_io->gpios_config[i].mode = val;
		pr_info("mode %d", val);
	}
	return 0;
}

static int ois_dvs_dts_parse(struct device_node *ois_root,
	struct ois_dvs_info *ois_dvs)
{
	struct device_node *child = NULL;
	int ret = 0;
	uint32_t val = 0;

	child = of_find_node_by_name(ois_root, "dvs");
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("gpio node not found!\n");
		return ret;
	}

	if (of_property_read_u32(child, "dvs_en", &val)) {
		pr_err("of_property_read_u32 dvs_en failed!\n");
		return -EINVAL;
	}
	ois_dvs->dvs_en = val;
	pr_info("dvs_en %d.\n", ois_dvs->dvs_en);

	if (of_property_read_u32(child, "gpio_num", &val)) {
		pr_err("of_property_read_u32 gpio_num failed!\n");
		return -EINVAL;
	}
	ois_dvs->gpio_num = val;
	pr_info("gpio_num %d.\n", ois_dvs->gpio_num);

	if (of_property_read_u32(child, "dvs_bus_num", &val)) {
		pr_err("of_property_read_u32 dvs_bus_num failed!\n");
		return -EINVAL;
	}
	ois_dvs->dvs_bus_num = val;
	pr_info("dvs_bus_num %d.\n", ois_dvs->dvs_bus_num);

	if (of_property_read_u32(child, "dvs_slave_addr", &val)) {
		pr_err("of_property_read_u32 dvs_slave_addr failed!\n");
		return -EINVAL;
	}
	ois_dvs->dvs_slave_addr = val;
	pr_info("dvs_slave_addr %x.\n", ois_dvs->dvs_slave_addr);

	if (of_property_read_u32(child, "dvs_bus_speed_khz", &val)) {
		pr_err("of_property_read_u32 dvs_bus_speed_khz failed!\n");
		return -EINVAL;
	}
	ois_dvs->dvs_bus_speed_khz = val;
	pr_info("dvs_bus_speed_khz %d.\n", ois_dvs->dvs_bus_speed_khz);
	return 0;
}

static int ois_cam_power_dts_parse(struct device_node *ois_root,
	struct ois_info *ois_info, char *ois_cam_name)
{
	struct device_node *child = NULL;
	uint32_t val = 0;
	int i = 0;
	int ret = 0;
	const char *strings;

	child = of_find_node_by_name(ois_root, ois_cam_name);
	if (child == NULL) {
		ret = -ENODEV;
		pr_err("csiphy node not found!\n");
		return ret;
	}

	if (of_property_read_u32_index(child, "cam_id", i, &val)) {
		pr_err("get cam_id :%d failed.", i);
		return -EINVAL;
	}

	ois_info->cam_id = val;
	pr_info("get cam_id :%d.", val);

	if (of_property_read_string_index(child, "ois_ic_name", i, &strings)) {
		pr_err("get ois_ic_name :%d failed.", i);
		return -EINVAL;
	}
	memcpy_toio(ois_info->ois_ic_name, strings, strlen(strings));

	ret = ois_cam_rgltr_info_dts_parse(child, &ois_info->ois_rgltr);
	if (ret) {
		pr_err("ois_cam_rgltr_info_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	ret = ois_cam_gpio_dts_parse(child, &ois_info->ois_io);
	if (ret) {
		pr_err("ois_cam_gpio_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	ret = ois_config_dts_parse(child, &ois_info->ois_config);
	if (ret) {
		pr_err("ois_config_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	ret = ois_dvs_dts_parse(child, &ois_info->ois_dvs);
	if (ret) {
		pr_err("ois_dvs_dts_parse failed, ret = %d!\n", ret);
		return ret;
	}

	return 0;
}

int shub_parse_multi_ois_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block)
{
	struct sh_dts_multi_ois_info *multi_ois_info = &dts_mem_block->multi_ois_info;
	struct device_node *multi_ois_root = NULL;
	const char *strings;
	int multi_ois_count = 0;
	int i = 0;
	int ret = 0;
	char multi_ois_name[SH_OIS_NAME_LEN];

	multi_ois_root = of_find_node_by_name(parent, "multi_ois");
	if (multi_ois_root == NULL) {
		ret = -ENODEV;
		pr_err("%s node not found!\n", "multi_ois");
		return ret;
	}
	if (!of_device_is_available(multi_ois_root)) {
		ret = -EINVAL;
		pr_err("%s node not enabled!\n", "multi_ois");
		return ret;
	}

	multi_ois_count = of_property_count_strings(multi_ois_root, "multi_ois_names");
	pr_info("multi_ois_names count = %d.", multi_ois_count);
	if (multi_ois_count <= 0 || multi_ois_count > SH_OIS_CAM_MAX) {
		pr_err("multi_ois_names count = %d.", multi_ois_count);
		multi_ois_count = 0;
		return -EINVAL;
	}
	multi_ois_info->ois_cnt = multi_ois_count;

	for (i = 0; i < multi_ois_count; i++) {
		if (of_property_read_string_index(multi_ois_root, "multi_ois_names", i, &strings)) {
			pr_err("get multi_ois_names :%d failed.", i);
			return -EINVAL;
		}
		memcpy_toio(multi_ois_name, strings, strlen(strings));

		ret = ois_cam_power_dts_parse(multi_ois_root, &multi_ois_info->ois_info[i], multi_ois_name);
		if (ret) {
			pr_err("ois_cam_power_dts_parse failed, ret = %d!\n", ret);
			return ret;
		}
	}

	pr_info("%s success!\n", __func__);
	return 0;
}
EXPORT_SYMBOL(shub_parse_multi_ois_dts);
