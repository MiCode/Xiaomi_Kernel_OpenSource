// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_utils", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_utils", __func__, __LINE__

#include <linux/device.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/pinctrl/consumer.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include "xrisp_sensorgroup_api.h"
#include "xrisp_sensor_utils.h"
#include "xrisp_io_mgr_api.h"
#include "xrisp_log.h"

void xrisp_sensor_util_msleep(uint32_t ms)
{
	if (ms > 20) {
		msleep(ms);
	} else {
		if (ms)
			usleep_range(ms * 1000, (ms * 1000) + 1000);
	}
}

int xrisp_sensor_util_get_dt_power_settings(struct device *dev,
	struct device_node *of_node, struct cam_power_ctrl *power_info)
{
	int count;
	struct cam_hw_power_setting *power_settings;
	int i;

	if ((of_node == NULL) || (power_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -EINVAL;

	}
	count = of_property_count_strings(of_node, "seq-names");
	if (count <= 0) {
		XRISP_PR_ERROR("no seq-names found.");
		power_info->count = 0;
		return -EINVAL;
	}

	power_info->count = count;
	power_settings = devm_kcalloc(dev, count,
		sizeof(struct cam_hw_power_setting), GFP_KERNEL);
	if (!power_settings)
		return -ENOMEM;

	for (i = 0; i < count; i++) {
		if (of_property_read_u32_index(of_node,
			"seq-table", i, &power_settings[i].seq_type)) {
			XRISP_PR_ERROR("get seq table:%d failed.", i);
			return -EINVAL;
		}

		if (of_property_read_u32_index(of_node,
			"seq-delay", i, &power_settings[i].seq_delay)) {
			XRISP_PR_ERROR("get seq delay:%d failed.", i);
			return -EINVAL;
		}

		if (of_property_read_u32_index(of_node,
			"seq-val", i, &power_settings[i].seq_val)) {
			XRISP_PR_ERROR("get seq val:%d failed.", i);
			return -EINVAL;
		}
	}

	power_info->power_settings = power_settings;
	return 0;
}

int xrisp_sensor_util_get_dt_regulator_info(struct device *dev, struct cam_hw_info *hw_info)
{
	struct device_node  *of_node;
	int i, count;

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;

	if (!of_property_read_bool(of_node, "rgltr-supported")) {
		XRISP_PR_DEBUG("Not support regulator control");
		hw_info->rgltr_supported = 0;
		return 0;
	}
	hw_info->rgltr_supported = 1;
	count = of_property_count_strings(of_node, "volt-names");
	if (count <= 0) {
		XRISP_PR_ERROR("read volt-names failed.");
		hw_info->num_rgltr = 0;
		return -EINVAL;
	}
	hw_info->num_rgltr = count;
	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(of_node,
			"volt-names", i,
			&hw_info->rgltr_nd_name[i])) {
			XRISP_PR_ERROR("no rgltr_nd_name at cnt=%d", i);
			return -ENODEV;
		}
		if (of_property_read_string(of_node,
			hw_info->rgltr_nd_name[i],
			&hw_info->rgltr_name[i])) {
			XRISP_PR_ERROR("no rgltr_name at cnt=%d", i);
			return -ENODEV;
		}
	}

	if (of_property_read_u32_array(of_node, "rgltr-min-voltage",
		hw_info->rgltr_min_volt,
		hw_info->num_rgltr)) {
		XRISP_PR_ERROR("No minimum volatage value found.");
		return -EINVAL;
	}
	if (of_property_read_u32_array(of_node, "rgltr-max-voltage",
		hw_info->rgltr_max_volt,
		hw_info->num_rgltr)) {
		XRISP_PR_ERROR("No maximum volatage value found");
		return -EINVAL;
	}
	if (of_property_read_u32_array(of_node, "rgltr-load-current",
		hw_info->rgltr_op_mode,
		hw_info->num_rgltr)) {
		XRISP_PR_ERROR("No Load current found");
		return -EINVAL;
	}

	return 0;
}

static int xrisp_sensor_util_get_level_from_name(const char *name, enum cam_vote_level *level)
{
	if ((level == NULL) || (name == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}

	if (!strcmp(name, "suspend")) {
		*level = CAM_SUSPEND_VOTE;
	} else if (!strcmp(name, "low")) {
		*level = CAM_LOW_VOTE;
	} else if (!strcmp(name, "normal")) {
		*level = CAM_NORMAL_VOTE;
	} else if (!strcmp(name, "turbo")) {
		*level = CAM_TURBO_VOTE;
	} else {
		XRISP_PR_ERROR("Invalid level name:%s", name);
		return -EINVAL;
	}

	return 0;
}

int xrisp_sensor_util_get_dt_clk_info(struct device *dev, struct cam_hw_info *hw_info)
{
	int ret = 0;
	struct device_node    *of_node;
	int i, j, count;
	int num_clk_rates, num_clk_levels;
	int num_clk_level_strings;
	const char *clk_cntl_lvl_string;
	enum cam_vote_level level;

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;

	if (!of_property_read_bool(of_node, "clk-supported")) {
		XRISP_PR_DEBUG("Not support clock control");
		hw_info->clk_supported = 0;
		return 0;
	}
	hw_info->clk_supported = 1;
	count = of_property_count_strings(of_node, "clock-names");
	if (count < 0) {
		hw_info->num_clk = 0;
		XRISP_PR_ERROR("read clock-names failed, ret:%d.", count);
		return count;
	}

	hw_info->num_clk = count;
	for (i = 0; i < count; i++) {
		if (of_property_read_string_index(of_node,
			"clock-names", i,
			&hw_info->clk_name[i])) {
			XRISP_PR_ERROR("no clock_name at cnt=%d", i);
			return -ENODEV;
		}
	}

	num_clk_rates = of_property_count_u32_elems(of_node, "clock-rates");
	if (num_clk_rates <= 0) {
		XRISP_PR_ERROR("reading clock-rates count failed");
		return -EINVAL;
	}

	if ((num_clk_rates % hw_info->num_clk) != 0) {
		XRISP_PR_ERROR("mismatch clk/rates, number of clocks=%d, number of rates=%d",
			hw_info->num_clk, num_clk_rates);
		return -EINVAL;
	}

	num_clk_levels = (num_clk_rates / hw_info->num_clk);
	num_clk_level_strings = of_property_count_strings(of_node, "clock-cntl-level");
	if (num_clk_level_strings != num_clk_levels) {
		XRISP_PR_ERROR("Mismatch number of levels=%d, number of level string=%d",
			num_clk_levels, num_clk_level_strings);
		return -EINVAL;
	}
	for (i = 0; i < num_clk_levels; i++) {
		ret = of_property_read_string_index(of_node,
			"clock-cntl-level", i, &clk_cntl_lvl_string);
		if (ret) {
			XRISP_PR_ERROR("reading clock-cntl-level failed, ret:%d", ret);
			return ret;
		}

		ret = xrisp_sensor_util_get_level_from_name(clk_cntl_lvl_string, &level);
		if (ret) {
			XRISP_PR_ERROR("get clock level by string failed.");
			return ret;
		}

		hw_info->clk_level_valid[level] = true;
		for (j = 0; j < hw_info->num_clk; j++) {
			ret = of_property_read_u32_index(of_node, "clock-rates",
				((i * hw_info->num_clk) + j),
				&hw_info->clk_rate[level][j]);
			if (ret) {
				XRISP_PR_ERROR("reading clock-rates failed, ret:%d", ret);
				return ret;
			}

			XRISP_PR_DEBUG("hw_info->clk_rate[%d][%d]:%d", level, j,
				hw_info->clk_rate[level][j]);
		}
	}

	return 0;
}

static int xrisp_sensor_util_get_dt_gpio_req_tbl(struct device *dev,
	struct cam_gpio_info *gpio_info, uint16_t *gpio_array,
	uint16_t gpio_array_size)
{
	int32_t ret = 0, i = 0;
	uint32_t count = 0;
	int lenp = 0;
	uint32_t *val_array = NULL;
	struct device_node *of_node;

	if ((dev == NULL) || (dev->of_node == NULL) ||
			(gpio_info == NULL) || (gpio_array == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;

	if (!of_get_property(of_node, "gpio-req-tab-idx", &lenp))
		return 0;

	count = lenp / sizeof(uint32_t);
	if (!count) {
		XRISP_PR_ERROR("gpio-req-tab-idx 0");
		return 0;
	}

	val_array = kcalloc(count, sizeof(uint32_t), GFP_KERNEL);
	if (!val_array)
		return -ENOMEM;

	gpio_info->gpio_req_tbl = devm_kcalloc(dev, count, sizeof(struct gpio),
		GFP_KERNEL);
	if (!gpio_info->gpio_req_tbl) {
		ret = -ENOMEM;
		goto free_val_array;
	}
	gpio_info->gpio_req_tbl_idx = devm_kcalloc(dev, count, sizeof(uint32_t),
		GFP_KERNEL);
	if (!gpio_info->gpio_req_tbl_idx) {
		ret = -ENOMEM;
		goto free_val_array;
	}
	gpio_info->gpio_req_tbl_size = count;

	ret = of_property_read_u32_array(of_node, "gpio-req-tab-idx",
		val_array, count);
	if (ret) {
		XRISP_PR_ERROR("get gpio-req-tab-idx failed, ret:%d", ret);
		goto free_gpio_req_tbl;
	}

	for (i = 0; i < count; i++) {
		if (val_array[i] >= gpio_array_size) {
			XRISP_PR_ERROR("gpio req table index %d invalid", val_array[i]);
			goto free_gpio_req_tbl;
		}
		gpio_info->gpio_req_tbl[i].gpio = gpio_array[val_array[i]];
		gpio_info->gpio_req_tbl_idx[i] = val_array[i];
	}

	ret = of_property_read_u32_array(of_node, "gpio-req-tab-flags", val_array, count);
	if (ret) {
		XRISP_PR_ERROR("get gpio-req-tab-flags failed ret:%d", ret);
		goto free_gpio_req_tbl;
	}

	for (i = 0; i < count; i++)
		gpio_info->gpio_req_tbl[i].flags = val_array[i];


	for (i = 0; i < count; i++) {
		ret = of_property_read_string_index(of_node,
			"gpio-req-tab-label", i,
			&gpio_info->gpio_req_tbl[i].label);
		if (ret) {
			XRISP_PR_ERROR("get gpio-req-tab-label failed ret:%d", ret);
			goto free_gpio_req_tbl;
		}
	}

	kfree(val_array);

	return ret;

free_gpio_req_tbl:
	devm_kfree(dev, gpio_info->gpio_req_tbl);
free_val_array:
	kfree(val_array);
	gpio_info->gpio_req_tbl_size = 0;

	return ret;
}

int xrisp_sensor_util_get_dt_gpio_info(struct device *dev, struct cam_hw_info *hw_info)
{
	struct device_node    *of_node;
	struct cam_gpio_info  *gpio_info;
	int32_t ret, i;
	uint16_t *gpio_array;
	int16_t gpio_array_size;

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;

	gpio_array_size = of_count_phandle_with_args(of_node, "gpios", "#gpio-cells");
	if (gpio_array_size <= 0) {
		XRISP_PR_INFO("no gpios found");
		return 0;
	}

	gpio_array = kcalloc(gpio_array_size, sizeof(uint16_t), GFP_KERNEL);
	if (!gpio_array)
		return -ENOMEM;

	for (i = 0; i < gpio_array_size; i++)
		gpio_array[i] = of_get_named_gpio(of_node, "gpios", i);

	gpio_info = &hw_info->gpio_info;
	ret = xrisp_sensor_util_get_dt_gpio_req_tbl(dev, gpio_info, gpio_array,
		gpio_array_size);
	if (ret) {
		XRISP_PR_ERROR("get gpio request table failed.");
		goto free_gpio_array;
	}

	gpio_info->gpio_tbl = devm_kcalloc(dev, gpio_array_size,
		sizeof(struct gpio), GFP_KERNEL);
	if (!gpio_info->gpio_tbl) {
		ret = -ENOMEM;
		goto free_gpio_array;
	}

	for (i = 0; i < gpio_array_size; i++)
		gpio_info->gpio_tbl[i].gpio = gpio_array[i];

	gpio_info->gpio_tbl_size = gpio_array_size;
	kfree(gpio_array);

	return ret;

free_gpio_array:
	kfree(gpio_array);

	return ret;
}

int xrisp_sensor_util_get_dt_share_gpio_info(struct device *dev, struct cam_hw_info *hw_info)
{
	int ret = 0;
	struct device_node *of_node = NULL;
	struct cam_gpio_info *gpio_info = NULL;

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid dev data.");
		return -EINVAL;
	}
	of_node = dev->of_node;
	gpio_info = &hw_info->gpio_info;

	ret = of_property_count_u32_elems(of_node, "pinctrl-share-tab");
	if (ret <= 0) {
		XRISP_PR_DEBUG("Not found pinctrl-share-tab, ret:%d.", ret);
		gpio_info->pin_share_tbl_size = 0;
		return 0;
	}
	gpio_info->pin_share_tbl_size = ret;

	gpio_info->pin_share_tbl = devm_kcalloc(dev,
		gpio_info->pin_share_tbl_size, sizeof(uint32_t), GFP_KERNEL);
	if (!gpio_info->pin_share_tbl) {
		XRISP_PR_ERROR("gpio share table alloc failure.");
		return -ENOMEM;
	}
	ret = of_property_read_u32_array(of_node, "pinctrl-share-tab",
		gpio_info->pin_share_tbl, gpio_info->pin_share_tbl_size);
	if (ret) {
		XRISP_PR_ERROR("get pinctrl-share-tab failure, ret:%d", ret);
		return -EINVAL;
	}

	return ret;
}


int xrisp_sensor_util_share_pin_select_state(struct device *dev,
					     struct cam_gpio_info *gpio_info,
					     bool active)
{
	int i, j;
	int ret = 0;
	int ret_tmp = 0;
	int idx = 0;

	if ((!dev) || (!gpio_info)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	for (i = 0; i < gpio_info->pin_share_tbl_size; i++) {
		idx = gpio_info->pin_share_tbl[i];
		if (active) {
			if (idx > gpio_info->gpio_tbl_size) {
				XRISP_PR_ERROR("Invalid idx:%d max:%d",
					idx, gpio_info->gpio_tbl_size);
				goto free_pin_state;
			}
			XRISP_PR_INFO("active pin_share_tab[%d]:%d gpio_num:%d",
				i, idx, gpio_info->gpio_tbl[idx].gpio);
			ret = xrisp_io_mgr_pin_active(dev, gpio_info->gpio_tbl[idx].gpio);
			if (ret) {
				XRISP_PR_ERROR("pin:%d select to active failure",
					gpio_info->gpio_tbl[idx].gpio);
				goto free_pin_state;
			}
		} else {
			if (idx > gpio_info->gpio_tbl_size) {
				XRISP_PR_ERROR("Invalid idx:%d max:%d for suspend",
					idx, gpio_info->gpio_tbl_size);
				continue;
			}
			XRISP_PR_INFO("suspend pin_share_tab[%d]:%d gpio_num:%d",
				i, idx, gpio_info->gpio_tbl[idx].gpio);
			ret = xrisp_io_mgr_pin_suspend(dev, gpio_info->gpio_tbl[idx].gpio);
			if (ret) {
				XRISP_PR_ERROR("pin:%d select to suspend failure",
					gpio_info->gpio_tbl[idx].gpio);
				ret_tmp |= ret;
			}
		}
	}

	ret |= ret_tmp;
	return ret;

free_pin_state:
	if (i > 0) {
		for (j = (i - 1); j >= 0; j--) {
			idx = gpio_info->pin_share_tbl[j];
			if (idx > gpio_info->gpio_tbl_size) {
				XRISP_PR_ERROR("Invalid idx:%d max:%d for suspend",
					idx, gpio_info->gpio_tbl_size);
				continue;
			}
			xrisp_io_mgr_pin_suspend(dev, gpio_info->gpio_tbl[idx].gpio);
		}
	}
	return ret;
}

bool xrisp_sensor_util_is_in_share_table(struct cam_gpio_info *gpio_info,
					 uint32_t gpio_num)
{
	int i = 0;
	int idx = 0;

	if (gpio_info == NULL) {
		XRISP_PR_ERROR("gpio info is NULL.");
		return false;
	}
	if (gpio_info->pin_share_tbl_size == 0) {
		XRISP_PR_DEBUG("No found share table.");
		return false;
	}
	if (gpio_info->pin_share_tbl == NULL) {
		XRISP_PR_ERROR("pin share table is NULL.");
		return false;
	}

	for (i = 0; i < gpio_info->pin_share_tbl_size; i++) {
		idx = gpio_info->pin_share_tbl[i];
		if (gpio_info->gpio_tbl[idx].gpio == gpio_num)
			return true;
	}

	return false;
}

int xrisp_sensor_util_get_clk_resource(struct device *dev, struct cam_hw_info *hw_info)
{
	int i;

	if ((dev == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}

	/* Initialize clk */
	for (i = 0; i < hw_info->num_clk; i++) {
		hw_info->clk[i] = devm_clk_get(dev,
					hw_info->clk_name[i]);
		if (IS_ERR_OR_NULL(hw_info->clk[i])) {
			XRISP_PR_ERROR("get clk failed for %s.", hw_info->clk_name[i]);
			return -EINVAL;
		}
	}

	return 0;
}

int xrisp_sensor_util_get_regulator_resource(struct device *dev, struct cam_hw_info *hw_info)
{
	int i;

	if ((dev == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	if (!hw_info->rgltr_supported)
		return 0;

	/* Initialize regulators */
	for (i = 0; i < hw_info->num_rgltr; i++) {
		hw_info->rgltr[i] = devm_regulator_get(dev,
					hw_info->rgltr_name[i]);
		if (IS_ERR_OR_NULL(hw_info->rgltr[i])) {
			XRISP_PR_ERROR("get regulator failed for %s.", hw_info->rgltr_name[i]);
			return -EINVAL;
		}
	}

	return 0;
}

int xrisp_sensor_util_get_pinctrl_resource(struct device *dev, struct cam_hw_info *hw_info)
{
	struct cam_pinctrl_info  *pinctrl_info;
	struct device_node *of_node    = NULL;

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;

	pinctrl_info = &hw_info->pinctrl_info;
	if (!of_property_read_bool(of_node, "pinctrl-supported")) {
		XRISP_PR_INFO("Not support pinctrl control");
		pinctrl_info->pinctrl_supported = 0;
		return 0;
	}
	pinctrl_info->pinctrl_supported = 1;

	pinctrl_info->pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR_OR_NULL(pinctrl_info->pinctrl)) {
		XRISP_PR_ERROR("get pinctrl failed");
		return -EINVAL;
	}

	pinctrl_info->gpio_state_active =
		pinctrl_lookup_state(pinctrl_info->pinctrl, SENSOR_PINCTRL_STATE_ACTIVE);
	if (IS_ERR_OR_NULL(pinctrl_info->gpio_state_active)) {
		XRISP_PR_ERROR("get pinctrl active state failed.");
		return -EINVAL;
	}
	pinctrl_info->gpio_state_suspend =
		pinctrl_lookup_state(pinctrl_info->pinctrl, SENSOR_PINCTRL_STATE_SLEEP);
	if (IS_ERR_OR_NULL(pinctrl_info->gpio_state_suspend)) {
		XRISP_PR_ERROR("get pinctrl sleep state failed.");
		return -EINVAL;
	}

	return 0;
}

int xrisp_sensor_util_clk_set(struct cam_hw_info *hw_info, const char *name,
		uint32_t enable, int level)
{
	int ret, i;

	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info is NULL.");
		return -ENOMEM;
	}
	if (!hw_info->clk_supported) {
		XRISP_PR_ERROR("Clock not supported");
		return 0;
	}

	if (level < CAM_SUSPEND_VOTE || level >= CAM_MAX_VOTE) {
		XRISP_PR_ERROR("Invalid clock level:%d", level);
		return -EINVAL;
	}

	for (i = 0; i < hw_info->num_clk; i++) {
		if (!strcmp(hw_info->clk_name[i], name)) {
			if (enable) {
				ret = clk_set_rate(hw_info->clk[i],
					hw_info->clk_rate[level][i]);
				if (ret) {
					XRISP_PR_ERROR("clk:%s set rate:%d failed.",
						name, hw_info->clk_rate[level][i]);
					return -EINVAL;
				}
				ret = clk_prepare_enable(hw_info->clk[i]);
				if (ret) {
					XRISP_PR_ERROR("clk:%s enable failed.", name);
					return -EINVAL;
				}
			} else {
				ret = clk_set_rate(hw_info->clk[i],
					hw_info->clk_rate[level][i]);
				if (ret) {
					pr_err("clk:%s set rate:%d failed in disable.",
						name, hw_info->clk_rate[level][i]);
				}
				clk_disable_unprepare(hw_info->clk[i]);
			}
			return 0;
		}
	}

	XRISP_PR_ERROR("not found clk:%s.", name);
	return -EINVAL;
}

int xrisp_sensor_util_regulator_set(struct regulator *rgltr,
	const char *rgltr_name,
	uint32_t rgltr_min_volt,
	uint32_t rgltr_max_volt,
	uint32_t rgltr_op_mode,
	uint32_t rgltr_delay_ms,
	uint32_t enable)
{
	int ret = 0;

	if (rgltr == NULL) {
		XRISP_PR_ERROR("rgltr is NULL.");
		return -ENOMEM;
	}
	if (enable) {
		if (regulator_count_voltages(rgltr) > 1) {
			ret = regulator_set_voltage(rgltr, rgltr_min_volt, rgltr_max_volt);
			if (ret) {
				XRISP_PR_ERROR("%s set regulator voltage failed.", rgltr_name);
				return ret;
			}
		}

		ret = regulator_set_load(rgltr, rgltr_op_mode);
		if (ret) {
			XRISP_PR_ERROR("%s set regulator load current failed.", rgltr_name);
			return ret;
		}

		ret = regulator_enable(rgltr);
		if (ret) {
			XRISP_PR_ERROR("%s regulator enable failed", rgltr_name);
			return ret;
		}

		xrisp_sensor_util_msleep(rgltr_delay_ms);
	} else {
		ret = regulator_disable(rgltr);
		if (ret) {
			XRISP_PR_ERROR("%s regulator disable failed.", rgltr_name);
			return ret;
		}

		xrisp_sensor_util_msleep(rgltr_delay_ms);

		ret = regulator_set_load(rgltr, 0);
		if (ret) {
			XRISP_PR_ERROR("%s set regulator load failed in disable", rgltr_name);
			return ret;
		}

		if (regulator_count_voltages(rgltr) > 1) {
			ret = regulator_set_voltage(rgltr, 0, RGLTR_MAX_uV);
			if (ret) {
				XRISP_PR_ERROR("%s set regulator voltage failed in disable",
					rgltr_name);
				return ret;
			}
			XRISP_PR_DEBUG("%s set regulator voltage:0--%d", rgltr_name, RGLTR_MAX_uV);
		}
	}

	return ret;
}

int xrisp_sensor_util_regulator_set_by_name(struct cam_hw_info *hw_info,
	const char *name, uint32_t enable)
{
	int ret, i;

	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info is NULL.");
		return -ENOMEM;
	}
	if (!hw_info->rgltr_supported) {
		XRISP_PR_DEBUG("no support regulator:%s.", name);
		return 0;
	}

	for (i = 0; i < hw_info->num_rgltr; i++) {
		if (!strcmp(hw_info->rgltr_nd_name[i], name)) {
			ret = xrisp_sensor_util_regulator_set(hw_info->rgltr[i],
				hw_info->rgltr_name[i],
				hw_info->rgltr_min_volt[i],
				hw_info->rgltr_max_volt[i],
				hw_info->rgltr_op_mode[i],
				hw_info->rgltr_delay[i],
				enable);
			if (ret) {
				XRISP_PR_ERROR("regulator:%s set failed.", name);
				return ret;
			}
			return 0;
		}
	}

	XRISP_PR_ERROR("not found regulator:%s.", name);
	return -ENODEV;
}

int xrisp_sensor_util_get_sensorgroup_info(struct device *dev)
{
	struct device_node  *of_node;
	int type;
	int ret;

	if ((dev == NULL) || (dev->of_node == NULL))
		return -ENOMEM;

	of_node = dev->of_node;

	if (!of_property_read_bool(of_node, "sensorgroup-type")) {
		XRISP_PR_INFO("No sensorgroup support");
		return 0;
	}

	ret = of_property_read_s32(of_node, "sensorgroup-type", &type);
	if (ret) {
		XRISP_PR_ERROR("fail to get sensorgroup type");
		return -EINVAL;
	}

	XRISP_PR_DEBUG("get sensorgroup type = %d (0:invalid, 1: Base, 2: EXTERN)", type);

	if (type == xrisp_sensor_group_get())
		return 0;
	else
		return -ENODEV;

}

int xrisp_sensor_util_regulator_get(struct regulator *rgltr)
{
	int voltage;

	if (rgltr == NULL) {
		XRISP_PR_ERROR("rgltr is NULL");
		return 0;
	}

	voltage = regulator_get_voltage(rgltr);
	if (voltage < 0) {
		XRISP_PR_ERROR("regulator_get_voltage failed: %d", voltage);
		return 0;
	}

	return voltage;
}
