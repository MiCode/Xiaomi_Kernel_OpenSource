// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_ldo", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "xrisp_ldo", __func__, __LINE__

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/i2c.h>
#include <linux/irq.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/debugfs.h>
#include <linux/regmap.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include "xrisp_ldo_com.h"
#include "xrisp_io_mgr_api.h"
#include "xrisp_ldo_debugfs.h"
#include "xrisp_log.h"
#include "xrisp_sensorgroup_api.h"

static bool ldo_is_in_share_table(
	struct chip_gpio_info *gpio_info, uint32_t idx)
{
	int i = 0;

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
		if (gpio_info->pin_share_tbl[i] == idx)
			return true;
	}

	return false;
}

static int ldo_get_idx_in_gpio_tab_by_name(
	struct chip_gpio_info *gpio_info, const char *name)
{
	int i = 0;

	if ((gpio_info == NULL) || (name == NULL) || (gpio_info->gpio_tbl == NULL)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	for (i = 0; i < gpio_info->gpio_tbl_size; i++) {
		if (!strcmp(gpio_info->gpio_tbl[i].label, name))
			return i;
	}

	return -EINVAL;
}

static int ldo_set_gpio_by_name(struct chip_gpio_info *gpio_info,
	const char *name, int value)
{
	int ret = 0;
	int idx = 0;

	if ((gpio_info == NULL)  || (name == NULL)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	if (gpio_info->gpio_tbl_size == 0) {
		XRISP_PR_INFO("gpio_tbl_size 0.");
		return 0;
	}

	idx = ldo_get_idx_in_gpio_tab_by_name(gpio_info, name);
	if (idx < 0) {
		XRISP_PR_ERROR("Invalid idx:%d, name:%s.", idx, name);
		return -EINVAL;
	}

	if (ldo_is_in_share_table(gpio_info, idx)) {
		ret = xrisp_io_mgr_pin_set_value(gpio_info->gpio_tbl[idx].gpio, value);
		if (ret) {
			XRISP_PR_ERROR("share gpio:%d name:%s set to %d failure.",
				gpio_info->gpio_tbl[idx].gpio,
				gpio_info->gpio_tbl[idx].label, value);
			return ret;
		}
	} else {
		gpio_set_value_cansleep(gpio_info->gpio_tbl[idx].gpio, value);
	}

	return ret;
}

static int ldo_share_pin_select_state(struct device *dev,
	struct chip_gpio_info *gpio_info, bool active)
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
			if (idx >= gpio_info->gpio_tbl_size) {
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
			if (idx >= gpio_info->gpio_tbl_size) {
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
			if (idx >= gpio_info->gpio_tbl_size) {
				XRISP_PR_ERROR("Invalid idx:%d max:%d for suspend",
					idx, gpio_info->gpio_tbl_size);
				continue;
			}
			xrisp_io_mgr_pin_suspend(dev, gpio_info->gpio_tbl[idx].gpio);
		}
	}
	return ret;
}

static int ldo_free_gpio(struct device *dev, struct chip_gpio_info *gpio_info)
{
	int ret = 0;
	int idx = 0;
	int i = 0;

	if ((gpio_info == NULL) || (dev == NULL)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	if (gpio_info->gpio_req_tbl_size == 0) {
		XRISP_PR_ERROR("No need free gpio.");
		return 0;
	}

	if ((gpio_info->gpio_tbl == NULL) || (gpio_info->gpio_req_tbl == NULL)) {
		XRISP_PR_ERROR("Invalid gpio table.");
		return -EINVAL;
	}

	for (i = 0; i < gpio_info->gpio_req_tbl_size; i++) {
		idx = gpio_info->gpio_req_tbl[i];
		if ((idx >= gpio_info->gpio_tbl_size) || (idx < 0)) {
			XRISP_PR_ERROR("Invalid idx:%d.", idx);
			continue;
		}
		if (ldo_is_in_share_table(gpio_info, idx)) {
			ret = xrisp_io_mgr_pin_free(dev, gpio_info->gpio_tbl[idx].gpio);
			if (ret) {
				XRISP_PR_ERROR("share gpio:%d name:%s free failure.",
					gpio_info->gpio_tbl[idx].gpio,
					gpio_info->gpio_tbl[idx].label);
				continue;
			}
		} else {
			gpio_free(gpio_info->gpio_tbl[idx].gpio);
			XRISP_PR_INFO("gpio:%d free.", gpio_info->gpio_tbl[idx].gpio);
		}
	}

	return ret;
}

static int ldo_request_gpio(struct device *dev, struct chip_gpio_info *gpio_info)
{
	int ret = 0;
	int idx = 0;
	int i = 0, j = 0;

	if ((gpio_info == NULL) || (dev == NULL)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	if (gpio_info->gpio_req_tbl_size == 0) {
		XRISP_PR_ERROR("No need request gpio.");
		return 0;
	}

	if ((gpio_info->gpio_tbl == NULL) || (gpio_info->gpio_req_tbl == NULL)) {
		XRISP_PR_ERROR("Invalid gpio table.");
		return -EINVAL;
	}

	// gpio request
	for (i = 0; i < gpio_info->gpio_req_tbl_size; i++) {
		idx = gpio_info->gpio_req_tbl[i];
		if ((idx >= gpio_info->gpio_tbl_size) || (idx < 0)) {
			XRISP_PR_ERROR("Invalid idx:%d.", idx);
			ret = -EINVAL;
			goto free_gpio;
		}

		if (ldo_is_in_share_table(gpio_info, idx)) {
			ret = xrisp_io_mgr_pin_request(dev, gpio_info->gpio_tbl[idx].gpio);
			if (ret) {
				XRISP_PR_ERROR("share gpio:%d name:%s request failure.",
					gpio_info->gpio_tbl[idx].gpio,
					gpio_info->gpio_tbl[idx].label);
				goto free_gpio;
			}
		} else {
			ret = gpio_request_one(gpio_info->gpio_tbl[idx].gpio,
				 GPIOF_OUT_INIT_LOW, gpio_info->gpio_tbl[idx].label);
			if (ret) {
				XRISP_PR_ERROR("gpio:%d name:%s request failure ret:%d.",
					gpio_info->gpio_tbl[idx].gpio,
					gpio_info->gpio_tbl[idx].label, ret);
				goto free_gpio;
			}
		}
	}

	return ret;

free_gpio:
	for (j = 0; j < i; j++) {
		idx = gpio_info->gpio_req_tbl[j];
		if ((idx >= gpio_info->gpio_tbl_size) || (idx < 0)) {
			XRISP_PR_ERROR("Invalid idx:%d.", idx);
			continue;
		}
		if (ldo_is_in_share_table(gpio_info, idx)) {
			ret = xrisp_io_mgr_pin_free(dev, gpio_info->gpio_tbl[idx].gpio);
			if (ret) {
				XRISP_PR_ERROR("share gpio:%d name:%s free failure.",
					gpio_info->gpio_tbl[idx].gpio,
					gpio_info->gpio_tbl[idx].label);
				continue;
			}
		} else {
			gpio_free(gpio_info->gpio_tbl[idx].gpio);
		}
	}

	return ret;
}


static int ldo_set_volt(struct regulator_dev *rdev, int min_uV, int max_uV,
					unsigned int *selector)
{
	int ret = 0;
	struct chip_regulator_desc *regulator_desc;
	uint32_t reg_val;

	regulator_desc = (struct chip_regulator_desc *)rdev_get_drvdata(rdev);
	if (regulator_desc == NULL) {
		XRISP_PR_ERROR("get chip regulator_desc failure.");
		return -EINVAL;
	}

	if (regulator_desc->ops->voltage_to_regval == NULL) {
		XRISP_PR_ERROR("voltage_to_regval is NULL.");
		return -EINVAL;
	}

	ret = regulator_desc->ops->voltage_to_regval(
		regulator_desc, min_uV, &reg_val);
	if (ret) {
		XRISP_PR_ERROR("regulator:%s addr:0x%x convert volt:%d to val failure.",
			rdev->constraints->name, regulator_desc->addr, min_uV);
		return ret;
	}

	ret = regmap_write(rdev->regmap, regulator_desc->addr, reg_val);
	if (ret < 0) {
		XRISP_PR_ERROR("regulator:%s set voltage:%d failure, ret=%d",
				rdev->constraints->name, min_uV, ret);
		return ret;
	}

	XRISP_PR_DEBUG("regulator:%s set voltage:%d reg_val:0x%x success",
		rdev->constraints->name, min_uV, reg_val);
	return ret;
}

static int ldo_get_volt(struct regulator_dev *rdev)
{
	int ret = 0;
	struct chip_regulator_desc *regulator_desc;
	unsigned int reg_val = 0;
	uint32_t voltage = 0;

	if (!rdev) {
		XRISP_PR_ERROR("rdev is null");
		return -EINVAL;
	}
	regulator_desc = (struct chip_regulator_desc *)rdev_get_drvdata(rdev);
	if (regulator_desc == NULL) {
		XRISP_PR_ERROR("get chip regulator desc failure");
		return -EINVAL;
	}
	ret = regmap_read(rdev->regmap, regulator_desc->addr, &reg_val);
	if (ret < 0) {
		XRISP_PR_ERROR("regulator:%s read  failure, ret=%d", rdev->constraints->name, ret);
		return ret;
	}

	if (regulator_desc->ops->regval_to_voltage) {
		ret = regulator_desc->ops->regval_to_voltage(
			regulator_desc, reg_val, &voltage);
		if (ret) {
			XRISP_PR_ERROR("regulator:%s addr:0x%x convert val:0x%x to volt failure.",
				rdev->constraints->name, regulator_desc->addr, reg_val);
			return ret;
		}
	}

	return voltage;
}

static int ldo_regulator_is_enabled(struct regulator_dev *rdev)
{
	struct chip_regulator_desc *rdesc = rdev_get_drvdata(rdev);
	struct chip_data *chip = rdesc ? rdesc->chip : NULL;

	if (chip && chip->suspended)
		return 0;

	return regulator_is_enabled_regmap(rdev);
}

static const struct regulator_ops ldo_reg_control_ops = {
	.enable = regulator_enable_regmap,
	.disable = regulator_disable_regmap,
	.is_enabled = ldo_regulator_is_enabled,
	.set_voltage = ldo_set_volt,
	.get_voltage = ldo_get_volt,
};

static int ldo_id_compare(struct chip_data *chip)
{
	int ret = 0;
	unsigned int chip_id = 0;
	struct chip_spec_data *spec_data = NULL;

	if ((chip == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("Param NULL failure!");
		return -EINVAL;
	}
	spec_data = chip->spec_data;
	ret = regmap_read(chip->rmap, spec_data->id_addr, &chip_id);
	if (ret) {
		XRISP_PR_ERROR("%s: read chipid failure, ret:%d", chip->name, ret);
		return -EINVAL;
	}
	if (chip_id != spec_data->id_val) {
		XRISP_PR_ERROR("%s: id not match, id:%d, exp:%d!\n", chip->name,
		       chip_id, spec_data->id_val);
		return -EINVAL;
	}

	if (spec_data->ldo_irq_mask_config)
		spec_data->ldo_irq_mask_config(chip);

	return ret;
}

static irqreturn_t ldo_irq_handler(int vec, void *info)
{
	struct chip_data *chip = (struct chip_data *)info;
	struct chip_spec_data *spec_data = NULL;

	if ((chip == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("chip or spec_data are NULL!");
		return IRQ_HANDLED;
	}

	spec_data = chip->spec_data;
	if (spec_data->ldo_irq_process)
		spec_data->ldo_irq_process(chip);

	return IRQ_HANDLED;
}

static int ldo_power_up(struct chip_data *chip)
{
	int ret;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	struct chip_gpio_info *gpio_info = NULL;
	struct chip_spec_data *spec_data = NULL;
	struct chip_power_setting *pu_settings;
	int i = 0;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;
	gpio_info = &chip->gpio_info;
	spec_data = chip->spec_data;

	// private pinctrl config to active
	if (chip->pinctrl) {
		ret = pinctrl_select_state(chip->pinctrl, chip->pin_active);
		if (ret) {
			XRISP_PR_ERROR("private pinctrl select to active failure.");
			return ret;
		}
	}
	// share pinctrl config to active
	if (gpio_info->pin_share_tbl_size > 0) {
		ret = ldo_share_pin_select_state(dev, gpio_info, true);
		if (ret) {
			XRISP_PR_ERROR("Config share pinctrl to active failure.");
			goto private_pin_suspend;
		}
	}

	// gpio request
	ret = ldo_request_gpio(dev, gpio_info);
	if (ret) {
		XRISP_PR_ERROR("request gpio failure.");
		goto share_pin_suspend;
	}

	// gpio set value
	for (i = 0; i < spec_data->pu_count; i++) {
		pu_settings = &spec_data->pu_settings[i];
		ret = ldo_set_gpio_by_name(gpio_info,
			pu_settings->seq_name, pu_settings->seq_val);
		if (ret) {
			XRISP_PR_ERROR("enable gpio failure.");
			goto free_gpio;
		}
	}

	return ret;

free_gpio:
	ret = ldo_free_gpio(dev, gpio_info);
	if (ret)
		XRISP_PR_ERROR("free gpio failure.");

share_pin_suspend:
	if (gpio_info->pin_share_tbl_size > 0) {
		ret = ldo_share_pin_select_state(dev, gpio_info, false);
		if (ret)
			XRISP_PR_ERROR("Config share pinctrl to suspend failure.");
	}

private_pin_suspend:
	if (chip->pinctrl) {
		ret = pinctrl_select_state(chip->pinctrl, chip->pin_suspend);
		if (ret)
			XRISP_PR_ERROR("private pinctrl select to suspend failure.");
	}

	return -EINVAL;
}

static int ldo_power_down(struct chip_data *chip)
{
	int ret = 0;
	int ret_tmp = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	struct chip_gpio_info *gpio_info = NULL;
	struct chip_spec_data *spec_data = NULL;
	struct chip_power_setting *pd_settings;
	int i = 0;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;
	gpio_info = &chip->gpio_info;
	spec_data = chip->spec_data;

	for (i = 0; i < spec_data->pd_count; i++) {
		pd_settings = &spec_data->pd_settings[i];
		ret_tmp = ldo_set_gpio_by_name(gpio_info,
			pd_settings->seq_name, pd_settings->seq_val);
		if (ret_tmp) {
			XRISP_PR_ERROR("disable gpio failure.");
			ret = ret_tmp;
		}
	}

	ret_tmp = ldo_free_gpio(dev, gpio_info);
	if (ret_tmp) {
		XRISP_PR_ERROR("free gpio failure.");
		ret = ret_tmp;
	}

	if (gpio_info->pin_share_tbl_size > 0) {
		ret_tmp = ldo_share_pin_select_state(dev, gpio_info, false);
		if (ret_tmp) {
			XRISP_PR_ERROR("Config share pinctrl to suspend failure.");
			ret = ret_tmp;
		}
	}

	if (chip->pinctrl) {
		ret_tmp = pinctrl_select_state(chip->pinctrl, chip->pin_suspend);
		if (ret_tmp) {
			XRISP_PR_ERROR("private pinctrl select to suspend failure.");
			ret = ret_tmp;
		}
	}

	return ret;
}

static int ldo_enable(struct chip_data *chip, int value)
{
	int ret = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	struct chip_gpio_info *gpio_info = NULL;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;
	gpio_info = &chip->gpio_info;

	ret = ldo_set_gpio_by_name(gpio_info, "LDO_RST", value);
	if (ret) {
		XRISP_PR_ERROR("reset failure.");
		return ret;
	}

	return ret;
}

static int ldo_init(struct chip_data *chip)
{
	int ret = 0;

	if (chip == NULL) {
		XRISP_PR_ERROR("chip is NULL.");
		return -EINVAL;
	}

	ret = ldo_power_up(chip);
	if (ret) {
		XRISP_PR_ERROR("power up failure");
		return -EINVAL;
	}

	ret = ldo_enable(chip, true);
	if (ret) {
		XRISP_PR_ERROR("chip enable failure");
		goto power_down;
	}

	msleep(20);
	ret = ldo_id_compare(chip);
	if (ret) {
		XRISP_PR_ERROR("wl2868c id mismatch.");
		goto chip_disable;
	}

	return 0;

chip_disable:
	ret = ldo_enable(chip, false);
	if (ret)
		XRISP_PR_ERROR("chip disable failure");

power_down:
	ret = ldo_power_down(chip);
	if (ret)
		XRISP_PR_ERROR("power down failure");

	return -EINVAL;
}

static int ldo_deinit(struct chip_data *chip)
{
	int ret_tmp = 0;
	int ret = 0;

	ret_tmp = ldo_enable(chip, false);
	if (ret_tmp) {
		XRISP_PR_ERROR("chip disable failure");
		ret = ret_tmp;
	}

	ret_tmp = ldo_power_down(chip);
	if (ret_tmp) {
		XRISP_PR_ERROR("power down failure");
		ret = ret_tmp;
	}

	return ret;
}

static int ldo_regulator_register(struct chip_data *chip)
{
	int ret = 0;
	uint32_t uV_regVal = 0;
	struct chip_regulator_desc  *rgltr = NULL;
	struct regulator_init_data *initdata = NULL;
	struct regulator_dev *rgltr_dev = NULL;
	struct regulator_config rgltr_config;
	struct chip_spec_data *spec_data = NULL;
	int i;

	if ((chip == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("chip or spec_data or ops are NULL.");
		return -EINVAL;
	}
	spec_data = chip->spec_data;
	if ((spec_data->ops == NULL) || (spec_data->ops->voltage_to_regval == NULL) ||
			(spec_data->ops->regval_to_voltage == NULL)) {
		XRISP_PR_ERROR("ops is NULL.");
		return -EINVAL;
	}

	for (i = 0; i < chip->rgltr_num; i++) {
		rgltr = &chip->rgltr[i];
		initdata = rgltr->initdata;
		if (!initdata) {
			XRISP_PR_ERROR("init data is NULL.");
			return -EINVAL;
		}
		rgltr->chip = chip;
		ret = spec_data->ops->voltage_to_regval(
			rgltr, initdata->constraints.min_uV, &uV_regVal);
		if (ret) {
			XRISP_PR_ERROR("get reg value failure.");
			return -EINVAL;
		}

		ret = regmap_write(chip->rmap, rgltr->addr, uV_regVal);
		if (ret < 0) {
			XRISP_PR_ERROR("regulator:%s set default voltage failure, ret:%d",
				rgltr->regulator_name, ret);
			return -EINVAL;
		}
		rgltr->ops = spec_data->ops;
		rgltr->desc.name = rgltr->regulator_name;
		rgltr->desc.type = REGULATOR_VOLTAGE;
		rgltr->desc.owner = THIS_MODULE;
		rgltr->desc.id = rgltr->id;
		rgltr->desc.enable_reg = spec_data->enable_reg;
		rgltr->desc.enable_val = spec_data->ldox_info[i].enable_bit;
		rgltr->desc.enable_mask = spec_data->ldox_info[i].enable_mask;
		rgltr->desc.ops = &ldo_reg_control_ops;
		if (spec_data->ops->voltage_map)
			spec_data->ops->voltage_map(rgltr);

		rgltr_config.init_data = initdata;
		rgltr_config.dev = chip->dev;
		rgltr_config.of_node = chip->dev->of_node;
		rgltr_config.ena_gpiod = NULL;
		rgltr_config.regmap = chip->rmap;
		rgltr_config.driver_data = (void *)rgltr;
		rgltr_dev = devm_regulator_register(chip->dev, &rgltr->desc, &rgltr_config);
		if (IS_ERR(rgltr_dev)) {
			XRISP_PR_ERROR("regulator:%s register failure ret:%ld",
				rgltr->regulator_name, PTR_ERR(rgltr_dev));
			return -EINVAL;
		}
		XRISP_PR_DEBUG("regulator:%s register success", rgltr->regulator_name);
	}

	XRISP_PR_INFO("All regulator register success");
	return ret;
}

static int ldo_dts_parse_pinctrl(struct chip_data *chip)
{
	struct device *dev = NULL;

	if (chip->dev == NULL) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}

	dev = chip->dev;
	chip->pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR(chip->pinctrl)) {
		XRISP_PR_INFO("No found  pinctrl.");
		chip->pinctrl = NULL;
		return 0;
	}
	if (chip->pinctrl == NULL) {
		XRISP_PR_INFO("No found  pinctrl.");
		return 0;
	}

	chip->pin_active =
		pinctrl_lookup_state(chip->pinctrl, "pin_active");
	if (IS_ERR(chip->pin_active)) {
		XRISP_PR_ERROR("get pinctrl active state failed.");
		return -EINVAL;
	}
	if (chip->pin_active == NULL) {
		XRISP_PR_ERROR("get pinctrl active state failed.");
		return -EINVAL;
	}
	chip->pin_suspend =
		pinctrl_lookup_state(chip->pinctrl, "pin_sleep");
	if (IS_ERR(chip->pin_suspend)) {
		XRISP_PR_ERROR("get pinctrl sleep state failed.");
		return -EINVAL;
	}
	if (chip->pin_suspend == NULL) {
		XRISP_PR_ERROR("get pinctrl sleep state failed.");
		return -EINVAL;
	}

	return 0;
}

static int ldo_dts_parse_share_pin(struct chip_data *chip)
{
	int ret = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	struct chip_gpio_info *gpio_info = NULL;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;
	gpio_info = &chip->gpio_info;

	ret = of_property_count_u32_elems(of_node, "pinctrl-share-tab");
	if (ret <= 0) {
		XRISP_PR_INFO("Not found pinctrl-share-tab, ret:%d.", ret);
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

static int ldo_dts_parse_gpio(struct chip_data *chip)
{
	int ret = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	int16_t gpio_array_num = 0;
	int16_t gpio_names_num = 0;
	struct chip_gpio_info *gpio_info = NULL;
	int i = 0;

	if ((chip == NULL) || (chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;
	gpio_info = &chip->gpio_info;

	gpio_array_num = of_count_phandle_with_args(of_node, "gpios", "#gpio-cells");
	if (gpio_array_num <= 0) {
		XRISP_PR_INFO("no gpios found");
		gpio_info->gpio_tbl_size = 0;
		return 0;
	}

	gpio_names_num = of_property_count_strings(of_node, "gpio-names");
	if (gpio_names_num != gpio_array_num) {
		XRISP_PR_ERROR("Mismatch between gpio_names_num:%d and gpio_array_num:%d.",
			gpio_names_num, gpio_array_num);
		return -EINVAL;
	}

	gpio_info->gpio_tbl = devm_kcalloc(dev, gpio_array_num,
		sizeof(struct gpio), GFP_KERNEL);
	if (!gpio_info->gpio_tbl) {
		XRISP_PR_INFO(" gpio table alloc failure.");
		return -ENOMEM;
	}
	for (i = 0; i < gpio_array_num; i++) {
		gpio_info->gpio_tbl[i].gpio = of_get_named_gpio(of_node, "gpios", i);
		ret = of_property_read_string_index(of_node,
			"gpio-names", i,
			&gpio_info->gpio_tbl[i].label);
		if (ret) {
			XRISP_PR_ERROR("get gpio-names failure ret:%d", ret);
			return -EINVAL;
		}
		XRISP_PR_DEBUG("gpio[%d]:%d name:%s.",
			i, gpio_info->gpio_tbl[i].gpio, gpio_info->gpio_tbl[i].label);
	}

	gpio_info->gpio_tbl_size = gpio_array_num;

	gpio_info->gpio_req_tbl_size = of_property_count_u32_elems(of_node, "gpio-req-tab-idx");
	if (gpio_info->gpio_req_tbl_size <= 0) {
		XRISP_PR_DEBUG("No Need request gpio.");
		gpio_info->gpio_req_tbl_size = 0;
		return 0;
	}

	gpio_info->gpio_req_tbl = devm_kcalloc(dev,
		gpio_info->gpio_req_tbl_size, sizeof(uint32_t), GFP_KERNEL);
	if (!gpio_info->gpio_req_tbl) {
		XRISP_PR_ERROR("gpio request table alloc failure.");
		return -ENOMEM;
	}

	ret = of_property_read_u32_array(of_node, "gpio-req-tab-idx",
		gpio_info->gpio_req_tbl, gpio_info->gpio_req_tbl_size);
	if (ret) {
		XRISP_PR_ERROR("get gpio-req-tab-idx failure, ret:%d", ret);
		return -EINVAL;
	}

	return ret;
}

static int ldo_dts_parse_irq(struct chip_data *chip)
{
	int ret = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;

	chip->irq_gpiod = devm_gpiod_get(dev, "irq", GPIOD_IN);
	if (IS_ERR(chip->irq_gpiod)) {
		XRISP_PR_DEBUG("No found irq_gpiod.");
		return 0;
	}
	if (chip->irq_gpiod == NULL) {
		XRISP_PR_DEBUG("No found irq_gpiod.");
		return 0;
	}
	chip->irq = gpiod_to_irq(chip->irq_gpiod);
	if (chip->irq < 0) {
		XRISP_PR_ERROR("Gpiod to irq failure ret:%d.", chip->irq);
		return -EINVAL;
	}

	return ret;
}

static int ldo_dts_parse_ldo(struct chip_data *chip)
{
	int ret = 0;
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	struct device_node *rgltr_node = NULL;
	struct chip_regulator_desc  *rgltr = NULL;
	int i;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;

	chip->rgltr_num = of_property_count_strings(of_node, "regulator-names");
	if ((chip->rgltr_num <= 0) || (chip->rgltr_num > REGULATOR_NUM_MAX)) {
		XRISP_PR_ERROR("Invalid regulator num:%d.", chip->rgltr_num);
		chip->rgltr_num = 0;
		return -EINVAL;
	}

	for (i = 0; i < chip->rgltr_num; i++) {
		rgltr = &chip->rgltr[i];
		ret = of_property_read_string_index(of_node,
			"regulator-names", i,
			&rgltr->regulator_name);
		if (ret) {
			XRISP_PR_ERROR("get regulator-names failure ret:%d", ret);
			return -EINVAL;
		}

		rgltr_node = of_get_child_by_name(of_node, rgltr->regulator_name);
		if (!rgltr_node) {
			XRISP_PR_ERROR("regulators:%s node not found", rgltr->regulator_name);
			return -EINVAL;
		}
		rgltr->initdata = of_get_regulator_init_data(chip->dev, rgltr_node, NULL);
		if (!rgltr->initdata) {
			XRISP_PR_ERROR("get regulator:%s init_data failure", rgltr->regulator_name);
			return -EINVAL;
		}
		if (of_property_read_u32(rgltr_node, "regulator-id",
			&(rgltr->id))) {
			XRISP_PR_ERROR("get regulator:%s id failure", rgltr->regulator_name);
			return -EINVAL;
		}
		if (of_property_read_u32(rgltr_node, "regulator-regaddr",
			&rgltr->addr)) {
			XRISP_PR_ERROR("get regulator:%s regaddr failure", rgltr->regulator_name);
			return -EINVAL;
		}
	}

	return ret;
}

static int ldo_dts_parse(struct chip_data *chip)
{
	int ret = 0;

	ret = ldo_dts_parse_pinctrl(chip);
	if (ret) {
		XRISP_PR_ERROR("dts parse pinctrl failure, ret:%d", ret);
		return -EINVAL;
	}

	ret = ldo_dts_parse_gpio(chip);
	if (ret) {
		XRISP_PR_ERROR("dts parse gpio failure, ret:%d", ret);
		return -EINVAL;
	}

	ret = ldo_dts_parse_share_pin(chip);
	if (ret) {
		XRISP_PR_ERROR("parse share pin failure ret:%d", ret);
		return -EINVAL;
	}

	ret = ldo_dts_parse_irq(chip);
	if (ret) {
		XRISP_PR_ERROR("parse irq failure ret:%d", ret);
		return -EINVAL;
	}

	ret = ldo_dts_parse_ldo(chip);
	if (ret) {
		XRISP_PR_ERROR("parse ldo failure ret:%d", ret);
		return -EINVAL;
	}

	return ret;
}

static int xrisp_ldo_get_sensorgroup_info(struct device *dev)
{
	struct device_node  *of_node;
	u32 type;
	int ret;

	if ((dev == NULL) || (dev->of_node == NULL))
		return -ENOMEM;

	of_node = dev->of_node;

	if (!of_property_read_bool(of_node, "sensorgroup-type")) {
		XRISP_PR_INFO("No sensorgroup support");
		return 0;
	}

	ret = of_property_read_u32(of_node, "sensorgroup-type", &type);
	if (ret) {
		XRISP_PR_ERROR("fail to get sensorgroup type");
		return -EINVAL;
	}

	XRISP_PR_DEBUG("get sensorgroup type = %u (0:invalid, 1: Base, 2: EXTERN)", type);

	if (type == xrisp_sensor_group_get())
		return 0;
	else
		return -ENODEV;
}

static int ldo_get_slave_id(struct chip_data *chip)
{
	struct device *dev = NULL;
	struct device_node *of_node = NULL;
	uint32_t slave_id = 0;

	if ((chip->dev == NULL) || (chip->dev->of_node == NULL)) {
		XRISP_PR_ERROR("Invalid chip dev data.");
		return -EINVAL;
	}
	dev = chip->dev;
	of_node = dev->of_node;

	if (!of_property_read_bool(of_node, "slave-id")) {
		XRISP_PR_DEBUG("No slave-id exist");
		return 0;
	}

	if (of_property_read_u32(of_node, "slave-id", &slave_id)) {
		XRISP_PR_ERROR("%s get slave-id failure", chip->name);
		return -EINVAL;
	}

	chip->client->addr = slave_id;
	XRISP_PR_DEBUG("%s slave_id:0x%x", chip->name, slave_id);
	return 0;
}

int xrisp_ldo_probe(struct i2c_client *client,
	struct chip_spec_data *spec_data, const struct regmap_config *config)
{
	int ret = 0;
	struct chip_data *chip = NULL;
	const char *node_name = (client->dev.of_node) ? (client->dev.of_node->name) : "no device";

	XRISP_PR_DEBUG("ldo start %s probe!\n", node_name);
	if (xrisp_ldo_get_sensorgroup_info(&client->dev)) {
		XRISP_PR_INFO("No match sensor dev for %s", node_name);
		return -ENODEV;
	}

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_I2C)) {
		XRISP_PR_ERROR("check i2c functionality failure\n");
		return -EIO;
	}

	if ((spec_data == NULL) || (config == NULL)) {
		XRISP_PR_ERROR("spec_data or regmap config are NULL");
		return -EINVAL;
	}

	chip = devm_kzalloc(&client->dev,
		sizeof(struct chip_data), GFP_KERNEL);
	if (chip == NULL) {
		XRISP_PR_ERROR("chip alloc failure!");
		return -ENOMEM;
	}

	chip->client = client;
	chip->dev = &client->dev;
	chip->name = client->dev.of_node->name;
	chip->spec_data = spec_data;
	dev_set_drvdata(chip->dev, chip);
	i2c_set_clientdata(chip->client, chip);

	ret = ldo_get_slave_id(chip);
	if (ret) {
		XRISP_PR_ERROR("name:%s get slave_id failure, ret:%d.\n", chip->name, ret);
		return ret;
	}

	chip->rmap = devm_regmap_init_i2c(client, config);
	if (IS_ERR(chip->rmap)) {
		ret = PTR_ERR(chip->rmap);
		XRISP_PR_ERROR("name:%s regmap_init failure, ret:%d.\n", chip->name, ret);
		return ret;
	}
	if (chip->rmap == NULL) {
		XRISP_PR_ERROR("name:%s regmap_init failure, ret:%d.\n", chip->name, ret);
		return -EINVAL;
	}

	ret = ldo_dts_parse(chip);
	if (ret) {
		XRISP_PR_ERROR("dts parse failure:%d!", ret);
		return ret;
	}

	if (chip->irq > 0) {
		ret = devm_request_threaded_irq(chip->dev, chip->irq, NULL, ldo_irq_handler,
			IRQF_TRIGGER_RISING | IRQF_ONESHOT, "ldo_interrupt", (void *)chip);
		if (ret) {
			XRISP_PR_ERROR("irq:%d request irq failure, ret:%d.", chip->irq, ret);
			return ret;
		}
	}

	ret = ldo_init(chip);
	if (ret) {
		XRISP_PR_ERROR("chip:%s init failure:%d!", chip->name, ret);
		return -EINVAL;
	}

	ret = ldo_regulator_register(chip);
	if (ret) {
		XRISP_PR_ERROR(" chip:%s register failure:%d!", chip->name, ret);
		goto err_deinit;
	}

	ret = ldo_debugfs_init(chip);
	if (ret) {
		XRISP_PR_ERROR("debugfs create fail");
		goto err_deinit;
	}

	XRISP_PR_DEBUG("%s probe success", chip->name);

	return ret;

err_deinit:
	ldo_deinit(chip);

	return ret;
}

void xrisp_ldo_remove(struct i2c_client *client)
{
	struct chip_data *chip;

	chip = i2c_get_clientdata(client);
	if (chip == NULL) {
		XRISP_PR_ERROR("Get chip data NULL.");
		return;
	}

	ldo_debugfs_exit(chip);
	ldo_deinit(chip);

	XRISP_PR_INFO("%s remove.", chip->name);
}

static int xrisp_ldo_suspend(struct device *dev)
{
	struct chip_data *chip = dev_get_drvdata(dev);

	if (chip)
		chip->suspended = true;

	return 0;
}

static int xrisp_ldo_resume(struct device *dev)
{
	struct chip_data *chip = dev_get_drvdata(dev);

	if (chip)
		chip->suspended = false;

	return 0;
}

DEFINE_SIMPLE_DEV_PM_OPS(xrisp_ldo_pm_ops, xrisp_ldo_suspend, xrisp_ldo_resume);
EXPORT_SYMBOL_GPL(xrisp_ldo_pm_ops);

MODULE_LICENSE("GPL");
