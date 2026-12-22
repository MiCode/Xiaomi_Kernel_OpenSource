// SPDX-License-Identifier: GPL-2.0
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

#include <linux/cdev.h>
#include <linux/fs.h>

#include <linux/module.h>
#include <linux/param.h>
#include <linux/err.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/consumer.h>
#include <linux/regulator/of_regulator.h>
#include <linux/of_device.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/regmap.h>
#include <linux/pinctrl/consumer.h>
#include <linux/version.h>
#include "et5907mv-regulator.h"

#include <linux/list.h>
#include <linux/mutex.h>

#include "../dsi/dsi_display.h"

#define et5907mv_err(message, ...) \
	pr_err("[%s] : "message, __func__, ##__VA_ARGS__)
#define et5907mv_info(message, ...) \
	pr_info("[%s] : "message, __func__, ##__VA_ARGS__)
#define et5907mv_debug(message, ...) \
	pr_debug("[%s] : "message, __func__, ##__VA_ARGS__)

#define ET5907MV_SLAVE_ADDR      0x6A

#define ET5907MV_REG_ENABLE      0x03
#define ET5907MV_REG_DISCHARGE   0x10
#define ET5907MV_REG_LDO0        0x04

#define LDO_VSET_REG(offset) ((offset) + ET5907MV_REG_LDO0)

#define VSET_DVDD_BASE_UV   600000
#define VSET_DVDD_STEP_UV   6000

#define VSET_AVDD_BASE_UV   1200000
#define VSET_AVDD_STEP_UV   10000

#define MAX_REG_NAME     64
#define ET5907MV_MAX_LDO  7

#define ET5907MV_CLASS_NAME       "satellite_ldo"
#define ET5907MV_NAME_FMT         "et5907mv%u"
#define ET5907MV_NAME_STR_LEN_MAX 64
#define ET5907MV_MAX_NUMBER       5

#define ET5907MV_PINCTRL_ENABLE       "et5907mv_enable"
#define ET5907MV_PINCTRL_DISABLE      "et5907mv_disable"
struct et5907mv_char_dev {
	dev_t dev_no;
	struct cdev *pcdev;
	struct device *pdevice;
};

static struct class *pet5907mv_class;
static struct et5907mv_char_dev et5907mv_dev_list[ET5907MV_MAX_NUMBER];
static void et5907mv_set_ldo_config(int index, u16 offset, int init_voltage, int max_uV);

struct et5907mv_regulator {
	struct device    *dev;
	struct regmap    *regmap;
	struct regulator_desc rdesc;
	struct regulator_dev  *rdev;
	struct regulator      *parent_supply;
	struct regulator      *en_supply;
	struct device_node    *of_node;
	u16         offset;
	int         min_dropout_uv;
	int         iout_ua;
	int         index;
};

struct regulator_data {
	char *name;
	char *supply_name;
	int   default_uv;
	int   min_dropout_uv;
	int   iout_ua;
};

/* Reset callback function type */
typedef void (*et5907mv_reset_callback_t)(void *data);

/* Reset callback structure */
struct et5907mv_reset_callback {
	et5907mv_reset_callback_t callback;
	void *data;
	struct list_head list;
};

/* LDO voltage config for reset */
struct et5907mv_ldo_config {
	u16 offset;
	int init_voltage;
	int max_uV;
	bool valid;
};

/* Reset context structure */
struct et5907mv_reset_context {
	struct regmap *regmap;
	struct mutex lock;
	struct list_head callback_list;
	bool reset_in_progress;
	bool suspended;
	bool ready;
	u32 display_index;
	struct pinctrl *pinctrl;
	struct pinctrl_state *gpio_state_enable;
	struct pinctrl_state *gpio_state_disable;
	struct et5907mv_ldo_config ldo_config[ET5907MV_MAX_LDO];
	/* NEW: rdev list for regulator notifier broadcasting */
	struct regulator_dev *rdev_list[ET5907MV_MAX_LDO];
	int rdev_count;
};

/* Global reset context */
static struct et5907mv_reset_context g_reset_ctx = {
	.regmap = NULL,
	.lock = __MUTEX_INITIALIZER(g_reset_ctx.lock),
	.callback_list = LIST_HEAD_INIT(g_reset_ctx.callback_list),
	.reset_in_progress = false,
	.suspended = false,
	.ready = false,
	.display_index = 0,
	.pinctrl = NULL,
	.gpio_state_enable = NULL,
	.gpio_state_disable = NULL,
	.rdev_count = 0,
};

static struct regulator_data reg_data[] = {
	{ "et5907mv-regulator-l1", "none", 1200000, 80000, 800000},
	{ "et5907mv-regulator-l2", "none", 1200000, 80000, 800000},
	{ "et5907mv-regulator-l3", "none", 3400000, 85000, 300000},
	{ "et5907mv-regulator-l4", "none", 1800000, 85000, 300000},
	{ "et5907mv-regulator-l5", "none", 1800000, 85000, 300000},
	{ "et5907mv-regulator-l6", "none", 1800000, 85000, 300000},
	{ "et5907mv-regulator-l7", "none", 2800000, 85000, 300000},
};

static const struct regmap_config et5907mv_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
};

/*common functions*/
static int et5907mv_read(struct regmap *regmap, u16 reg, u8 *val, int count)
{
	int rc;

	rc = regmap_bulk_read(regmap, reg, val, count);
	if (rc < 0)
		et5907mv_err("failed to read 0x%04x\n", reg);
	return rc;
}

static int et5907mv_write(struct regmap *regmap, u16 reg, u8 *val, int count)
{
	int rc;

	et5907mv_debug("Writing 0x%02x to 0x%02x\n", *val, reg);
	rc = regmap_bulk_write(regmap, reg, val, count);
	if (rc < 0)
		et5907mv_err("failed to write 0x%04x\n", reg);

	return rc;
}

static int et5907mv_masked_write(struct regmap *regmap, u16 reg, u8 mask, u8 val)
{
	int rc;

	et5907mv_debug("Writing 0x%02x to 0x%04x with mask 0x%02x\n", val, reg, mask);
	rc = regmap_update_bits(regmap, reg, mask, val);
	if (rc < 0)
		et5907mv_err("failed to write 0x%02x to 0x%04x with mask 0x%02x\n", val, reg, mask);
	return rc;
}

static int et5907mv_regulator_is_enabled(struct regulator_dev *rdev)
{
	struct et5907mv_regulator *fan_reg = rdev_get_drvdata(rdev);
	int rc;
	u8 reg;

	if (g_reset_ctx.suspended) {
		et5907mv_err("[%s] device suspended, skip is_enabled\n", fan_reg->rdesc.name);
		return -EPERM;
	}

	if (g_reset_ctx.reset_in_progress) {
		et5907mv_err("[%s] reset in progress, defer is_enabled\n", fan_reg->rdesc.name);
		return -EAGAIN;
	}

	rc = et5907mv_read(fan_reg->regmap,
		ET5907MV_REG_ENABLE, &reg, 1);
	if (rc < 0) {
		et5907mv_err("[%s] failed to read enable reg rc = %d\n", fan_reg->rdesc.name, rc);
		return rc;
	}
	return !!(reg & (1u << fan_reg->offset));
}

static int et5907mv_regulator_enable(struct regulator_dev *rdev)
{
	struct et5907mv_regulator *fan_reg = rdev_get_drvdata(rdev);
	int rc;

	if (g_reset_ctx.suspended) {
		et5907mv_err("[%s] device suspended, skip enable\n", fan_reg->rdesc.name);
		return -EPERM;
	}

	if (g_reset_ctx.reset_in_progress) {
		et5907mv_err("[%s] reset in progress, defer enable\n", fan_reg->rdesc.name);
		return -EAGAIN;
	}

	if (fan_reg->parent_supply) {
		rc = regulator_enable(fan_reg->parent_supply);
		if (rc < 0) {
			et5907mv_err("[%s] failed to enable parent rc=%d\n", fan_reg->rdesc.name, rc);
			return rc;
		}
	}

	rc = et5907mv_masked_write(fan_reg->regmap,
		ET5907MV_REG_ENABLE,
		1u << fan_reg->offset, 1u << fan_reg->offset);
	if (rc < 0) {
		et5907mv_err("[%s] failed to enable regulator rc=%d\n", fan_reg->rdesc.name, rc);
		goto remove_vote;
	}
	et5907mv_info("[%s][%d] regulator enable\n", fan_reg->rdesc.name, fan_reg->index);
	return 0;

remove_vote:
	if (fan_reg->parent_supply)
		rc = regulator_disable(fan_reg->parent_supply);
	if (rc < 0)
		et5907mv_err("[%s] failed to disable parent regulator rc=%d\n", fan_reg->rdesc.name, rc);
	return -ETIME;
}

static int et5907mv_regulator_disable(struct regulator_dev *rdev)
{
	struct et5907mv_regulator *fan_reg = rdev_get_drvdata(rdev);
	int rc;

	if (g_reset_ctx.suspended) {
		et5907mv_err("[%s] device suspended, skip disable\n", fan_reg->rdesc.name);
		return -EPERM;
	}

	if (g_reset_ctx.reset_in_progress) {
		et5907mv_err("[%s] reset in progress, defer disable\n", fan_reg->rdesc.name);
		return -EAGAIN;
	}

	rc = et5907mv_masked_write(fan_reg->regmap,
		ET5907MV_REG_ENABLE,
		1u << fan_reg->offset, 0);

	if (rc < 0) {
		et5907mv_err("[%s] failed to disable regulator rc=%d\n", fan_reg->rdesc.name, rc);
		return rc;
	}

	/*remove voltage vot from parent regulator */
	if (fan_reg->parent_supply) {
		rc = regulator_set_voltage(fan_reg->parent_supply, 0, INT_MAX);
		if (rc < 0) {
			et5907mv_err("[%s] failed to remove parent voltage rc=%d\n", fan_reg->rdesc.name, rc);
			return rc;
		}
		rc = regulator_disable(fan_reg->parent_supply);
		if (rc < 0) {
			et5907mv_err("[%s] failed to disable parent rc=%d\n", fan_reg->rdesc.name, rc);
			return rc;
		}
	}

	et5907mv_info("[%s][%d] regulator disabled\n", fan_reg->rdesc.name, fan_reg->index);
	return 0;
}

static int et5907mv_regulator_get_voltage(struct regulator_dev *rdev)
{
	struct et5907mv_regulator *fan_reg = rdev_get_drvdata(rdev);
	u8  vset = 0;
	int rc   = 0;
	int uv   = 0;

	if (g_reset_ctx.suspended) {
		et5907mv_err("[%s] device suspended, skip get_voltage\n", fan_reg->rdesc.name);
		return -EPERM;
	}

	if (g_reset_ctx.reset_in_progress) {
		et5907mv_err("[%s] reset in progress, defer get_voltage\n", fan_reg->rdesc.name);
		return -EAGAIN;
	}

	rc = et5907mv_read(fan_reg->regmap, LDO_VSET_REG(fan_reg->offset),
	&vset, 1);
	if (rc < 0) {
		et5907mv_err("[%s] failed to read regulator voltage rc = %d\n", fan_reg->rdesc.name, rc);
		return rc;
	}

	if (vset == 0) {
		uv = reg_data[fan_reg->offset].default_uv;
	} else {
		et5907mv_debug("[%s][%d] voltage read [%x]\n", fan_reg->rdesc.name, fan_reg->index, vset);
		if (fan_reg->offset == 0 || fan_reg->offset == 1)
			uv = VSET_DVDD_BASE_UV + vset * VSET_DVDD_STEP_UV; //DVDD
		else
			uv = VSET_AVDD_BASE_UV + vset * VSET_AVDD_STEP_UV; //AVDD
	}
	return uv;
}

static int et5907mv_write_voltage(struct et5907mv_regulator *fan_reg, int min_uv,
	int max_uv)
{
	int rc   = 0;
	u8  vset = 0;

	if (min_uv > max_uv) {
		et5907mv_err("[%s] requestd voltage above maximum limit\n", fan_reg->rdesc.name);
		return -EINVAL;
	}

	if (fan_reg->offset == 0 || fan_reg->offset == 1)
		vset = DIV_ROUND_UP(min_uv - VSET_DVDD_BASE_UV, VSET_DVDD_STEP_UV); //DVDD
	else
		vset = DIV_ROUND_UP(min_uv - VSET_AVDD_BASE_UV, VSET_AVDD_STEP_UV); //AVDD

	rc = et5907mv_write(fan_reg->regmap, LDO_VSET_REG(fan_reg->offset),
		&vset, 1);
	if (rc < 0) {
		et5907mv_err("[%s] failed to write voltage rc = %d\n", fan_reg->rdesc.name, rc);
		return rc;
	}

	et5907mv_debug("[%s][%d] VSET=[0x%2x]\n", fan_reg->rdesc.name, fan_reg->index, vset);
	return 0;
}

/**
 * et5907mv_write_voltage_direct - Write voltage directly using regmap and offset
 * @regmap: The regmap to use
 * @offset: The LDO offset
 * @min_uv: The minimum voltage in microvolts
 * @max_uv: The maximum voltage in microvolts
 *
 * This function writes voltage directly without needing et5907mv_regulator struct.
 * Used during reset operations.
 */
static int et5907mv_write_voltage_direct(struct regmap *regmap, u16 offset,
		int min_uv, int max_uv)
{
	int rc;
	u8 vset = 0;

	if (min_uv > max_uv) {
		et5907mv_err("requested voltage %d above maximum limit %d\n", min_uv, max_uv);
		return -EINVAL;
	}

	if (offset == 0 || offset == 1)
		vset = DIV_ROUND_UP(min_uv - VSET_DVDD_BASE_UV, VSET_DVDD_STEP_UV);
	else
		vset = DIV_ROUND_UP(min_uv - VSET_AVDD_BASE_UV, VSET_AVDD_STEP_UV);

	rc = et5907mv_write(regmap, LDO_VSET_REG(offset), &vset, 1);
	if (rc < 0) {
		et5907mv_err("failed to write voltage for offset 0x%x rc = %d\n", offset, rc);
		return rc;
	}

	et5907mv_debug("LDO offset 0x%x VSET=[0x%2x]\n", offset, vset);
	return 0;
}

static int et5907mv_regulator_set_voltage(struct regulator_dev *rdev,
		int min_uv, int max_uv, unsigned int *selector)
{
	struct et5907mv_regulator *fan_reg = rdev_get_drvdata(rdev);
	int rc;

	if (g_reset_ctx.suspended) {
		et5907mv_err("[%s] device suspended, skip set_voltage\n", fan_reg->rdesc.name);
		return -EPERM;
	}

	if (g_reset_ctx.reset_in_progress) {
		et5907mv_err("[%s] reset in progress, defer set_voltage\n", fan_reg->rdesc.name);
		return -EAGAIN;
	}

	if (fan_reg->parent_supply) {
		rc = regulator_set_voltage(fan_reg->parent_supply,
			fan_reg->min_dropout_uv + min_uv,
			INT_MAX);
		if (rc < 0) {
			et5907mv_err("[%s] failed to request parent supply voltage rc=%d\n", fan_reg->rdesc.name, rc);
			return rc;
		}
	}

	rc = et5907mv_write_voltage(fan_reg, min_uv, max_uv);
	if (rc < 0) {
		/* remove parentn's voltage vote */
		if (fan_reg->parent_supply) {
			rc = regulator_set_voltage(fan_reg->parent_supply, 0, INT_MAX);
			if (rc < 0) {
				et5907mv_err("[%s] failed to request parent supply voltage rc=%d\n", fan_reg->rdesc.name, rc);
				return rc;
			}
		}
	}
	et5907mv_info("[%s][%d] voltage set to %d\n", fan_reg->rdesc.name, fan_reg->index, min_uv);

	return rc;
}

static const struct regulator_ops et5907mv_regulator_ops = {
	.enable      = et5907mv_regulator_enable,
	.disable     = et5907mv_regulator_disable,
	.is_enabled  = et5907mv_regulator_is_enabled,
	.set_voltage = et5907mv_regulator_set_voltage,
	.get_voltage = et5907mv_regulator_get_voltage,
};

static int et5907mv_register_ldo(struct et5907mv_regulator *et5907mv_reg,
	const char *name)
{
	int rc = 0, i = 0, init_voltage = 0, step_volt_uv = 0;
	u32 min_voltage = 0, max_voltage = 0;
	struct regulator_config reg_config = {};
	struct regulator_init_data *init_data;

	struct device_node *reg_node = et5907mv_reg->of_node;
	struct device *dev           = et5907mv_reg->dev;
	char buff[MAX_REG_NAME];

	/* try to find ldo pre-defined in the regulator table */
	for (i = 0; i < ET5907MV_MAX_LDO; i++) {
		if (!strcmp(reg_data[i].name, name))
			break;
	}

	if (i == ET5907MV_MAX_LDO) {
		et5907mv_err("Invalid regulator name %s\n", name);
		return -EINVAL;
	}

	rc = of_property_read_u16(reg_node, "offset", &et5907mv_reg->offset);
	if (rc < 0) {
		et5907mv_err("%s:failed to get regulator offset rc = %d\n", name, rc);
		return rc;
	}

	//assign default value defined in code.
	et5907mv_reg->min_dropout_uv = reg_data[i].min_dropout_uv;
	rc = of_property_read_u32(reg_node, "min-dropout-voltage", &et5907mv_reg->min_dropout_uv);
	if (rc)
		et5907mv_debug("Failed to read min-dropout-voltage\n");
	et5907mv_reg->iout_ua = reg_data[i].iout_ua;
	rc = of_property_read_u32(reg_node, "iout_ua", &et5907mv_reg->iout_ua);
	if (rc)
		et5907mv_debug("Failed to read iout_ua\n");
	init_voltage = -EINVAL;
	rc = of_property_read_u32(reg_node, "init-voltage", &init_voltage);
	if (rc)
		et5907mv_err("Failed to read init-voltage\n");
	rc = of_property_read_u32(reg_node, "regulator-min-microvolt", &min_voltage);
	if (rc)
		et5907mv_err("Failed to read regulator-min-microvolt\n");
	rc = of_property_read_u32(reg_node, "regulator-max-microvolt", &max_voltage);
	if (rc)
		et5907mv_err("Failed to read regulator-max-microvolt\n");
	rc = of_property_read_u32(reg_node, "step-volt-uv", &step_volt_uv);
	if (rc)
		et5907mv_debug("Failed to read step-volt-uv\n");

	scnprintf(buff, MAX_REG_NAME, "%s-supply", reg_data[i].supply_name);
	if (of_find_property(dev->of_node, buff, NULL)) {
		et5907mv_reg->parent_supply = devm_regulator_get(dev,
			reg_data[i].supply_name);
		if (IS_ERR(et5907mv_reg->parent_supply)) {
			rc = PTR_ERR(et5907mv_reg->parent_supply);
			if (rc != EPROBE_DEFER)
				et5907mv_err("%s: failed to get parent regulator rc = %d\n",
					name, rc);
				return rc;
		}
	}

	init_data = of_get_regulator_init_data(dev, reg_node, &et5907mv_reg->rdesc);
	if (init_data == NULL) {
		et5907mv_err("%s: failed to get regulator data\n", name);
		return -ENODATA;
	}


	if (!init_data->constraints.name) {
		et5907mv_err("%s: regulator name missing\n", name);
		return -EINVAL;
	}

	/* configure the initial voltage for the regulator */
	if (init_voltage > 0) {
		rc = et5907mv_write_voltage(et5907mv_reg, init_voltage,
			init_data->constraints.max_uV);
		if (rc < 0)
			et5907mv_err("%s:failed to set initial voltage rc = %d\n", name, rc);
		/* Save LDO config for reset operations */
		et5907mv_set_ldo_config(i, et5907mv_reg->offset, init_voltage,
			init_data->constraints.max_uV);
	}

	init_data->constraints.input_uV = init_data->constraints.max_uV;
	init_data->constraints.valid_ops_mask |= REGULATOR_CHANGE_STATUS
		| REGULATOR_CHANGE_VOLTAGE;

	reg_config.dev         = dev;
	reg_config.init_data   = init_data;
	reg_config.driver_data = et5907mv_reg;
	reg_config.of_node     = reg_node;

	et5907mv_reg->rdesc.owner      = THIS_MODULE;
	et5907mv_reg->rdesc.type       = REGULATOR_VOLTAGE;
	et5907mv_reg->rdesc.ops        = &et5907mv_regulator_ops;
	et5907mv_reg->rdesc.name       = init_data->constraints.name;
	et5907mv_reg->rdesc.n_voltages = (max_voltage - min_voltage) / step_volt_uv + 1;

	et5907mv_info("try to register ldo %s\n", name);
	et5907mv_reg->rdev = devm_regulator_register(dev, &et5907mv_reg->rdesc,
		&reg_config);
	if (IS_ERR(et5907mv_reg->rdev)) {
		rc = PTR_ERR(et5907mv_reg->rdev);
		et5907mv_err("%s: failed to register regulator rc =%d\n",
		et5907mv_reg->rdesc.name, rc);
		return rc;
	}

	/* NEW: save rdev for regulator notifier broadcasting */
	mutex_lock(&g_reset_ctx.lock);
	if (g_reset_ctx.rdev_count < ET5907MV_MAX_LDO) {
		g_reset_ctx.rdev_list[g_reset_ctx.rdev_count] = et5907mv_reg->rdev;
		g_reset_ctx.rdev_count++;
		et5907mv_info("rdev saved for notifier: %s (count=%d)",
			name, g_reset_ctx.rdev_count);
	}
	mutex_unlock(&g_reset_ctx.lock);

	/*
	 * rc = et5907mv_regulator_disable(et5907mv_reg->rdev);
	 * if(rc < 0) {
	 *	 et5907mv_err("%s: regulator disable failed rc = %d\n", name, rc);
	 *}
	 */
	et5907mv_info("%s regulator register done\n", name);
	return 0;
}

static int et5907mv_parse_regulator(struct regmap *regmap, struct device *dev)
{
	int rc           = 0;
	int index        = 0;
	const char *name = NULL;
	struct device_node *child             = NULL;
	struct et5907mv_regulator *et5907mv_reg = NULL;

	rc = of_property_read_u32(dev->of_node, "index", &index);
	if (rc)
		et5907mv_err("Failed to read index property\n");

	/* parse each regulator */
	for_each_available_child_of_node(dev->of_node, child) {
		et5907mv_reg = devm_kzalloc(dev, sizeof(*et5907mv_reg), GFP_KERNEL);
		if (!et5907mv_reg)
			return -ENOMEM;

		et5907mv_reg->regmap  = regmap;
		et5907mv_reg->of_node = child;
		et5907mv_reg->dev     = dev;
		et5907mv_reg->index   = index;
		et5907mv_reg->parent_supply = NULL;

		rc = of_property_read_string(child, "regulator-name", &name);
		if (rc)
			continue;

		rc = et5907mv_register_ldo(et5907mv_reg, name);
		if (rc < 0) {
			et5907mv_err("failed to register regulator %s rc = %d\n", name, rc);
			return rc;
		}
	}
	return 0;
}

static int et5907mv_open(struct inode *a_inode, struct file *a_file)
{
	return 0;
}

static int et5907mv_release(struct inode *a_inode, struct file *a_file)
{
	return 0;
}

static long et5907mv_ioctl(struct file *a_file, unsigned int a_cmd,
			 unsigned long a_param)
{
	return 0;
}

static const struct file_operations et5907mv_file_operations = {
	.owner          = THIS_MODULE,
	.open           = et5907mv_open,
	.release        = et5907mv_release,
	.unlocked_ioctl = et5907mv_ioctl,
};

static ssize_t status_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct regmap *regmap = (struct regmap *)dev->driver_data;
	int rc;
	unsigned int val      = 0xFF;
	unsigned int len      = 0;

	if (!regmap) {
		et5907mv_err("regmap is NULL\n");
		return sprintf(buf, "fail\n");
	}

	if (g_reset_ctx.suspended) {
		et5907mv_err("device suspended, skip\n");
		return sprintf(buf, "suspended\n");
	}

	rc = regmap_read(regmap, 0x00, &val);
	if (rc < 0) {
		et5907mv_err("ET5907MV failed to get PID\n");
		len = sprintf(buf, "fail\n");
	} else {
		et5907mv_info("ET5907MV get Product ID: [%02x]\n", val);
		len = sprintf(buf, "success\n");
	}

	return len;
}

static ssize_t info_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct regmap *regmap = (struct regmap *)dev->driver_data;
	int rc;
	unsigned int val      = 0xFF;
	unsigned int len      = 0;
	int i = 0;

	if (!regmap) {
		et5907mv_err("regmap is NULL\n");
		return sprintf(buf, "fail\n");
	}

	if (g_reset_ctx.suspended) {
		et5907mv_err("device suspended, skip\n");
		return sprintf(buf, "suspended\n");
	}

	for (i = 0; i <= 0x1E; i++) {
		rc = regmap_read(regmap, i, &val);
		if (rc < 0)
			len += sprintf(buf+len, "read 0x%02x ==> fail\n", i);
		else
			len += sprintf(buf+len, "read 0x%02x ==> 0x%02x\n", i, val);
	}

	return len;
}

static ssize_t enable_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct regmap *regmap = (struct regmap *)dev->driver_data;
	int rc;
	unsigned int val      = 0xFF;
	unsigned int len      = 0;

	if (!regmap) {
		et5907mv_err("regmap is NULL\n");
		return sprintf(buf, "fail\n");
	}

	if (g_reset_ctx.suspended) {
		et5907mv_err("device suspended, skip\n");
		return sprintf(buf, "suspended\n");
	}

	rc = regmap_read(regmap, ET5907MV_REG_ENABLE, &val);
	if (rc < 0)
		len = sprintf(buf, "read 0x%02x ==> fail\n", ET5907MV_REG_ENABLE);
	else
		len = sprintf(buf, "read 0x%02x ==> 0x%x\n", ET5907MV_REG_ENABLE, val);

	return len;
}

static ssize_t enable_store(struct device *dev,
	struct device_attribute *attr,
	const char *buf, size_t len)
{
	u8 val = 0;
	unsigned long temp_val;
	int ret;
	struct regmap *regmap = (struct regmap *)dev->driver_data;

	if (!regmap) {
		et5907mv_err("regmap is NULL\n");
		return -EINVAL;
	}

	if (g_reset_ctx.suspended) {
		et5907mv_err("device suspended, skip\n");
		return -EPERM;
	}

	if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X'))
		ret = kstrtoul(buf + 2, 16, &temp_val);
	else
		ret = kstrtoul(buf, 10, &temp_val);

	if (ret < 0) {
		et5907mv_err("Invalid input format: %s\n", buf);
		return ret;
	}

	if (temp_val > U8_MAX) {
		et5907mv_err("Value %lu exceeds u8 range\n", temp_val);
		return -EINVAL;
	}

	val = (u8)temp_val;

	et5907mv_write(regmap, ET5907MV_REG_ENABLE, &val, 1);

	return len;
}

static u32 et5907mv_get_cont_display_status(void)
{
	struct device_node *np;
	u32 val = 0;
	int ret;

	np = of_find_node_by_path("/soc/dpu@D0000000");
	if (!np) {
		et5907mv_err("Failed to find node by path\n");
		return -ENODEV;
	}

	ret = of_property_read_u32(np, "fastboot-display-continuous", &val);
	if (ret) {
		et5907mv_err("Failed to read property\n");
		of_node_put(np);
		return ret;
	}

	et5907mv_info("fastboot-display-continuous = %u\n", val);
	of_node_put(np);

	return val;
}

static DEVICE_ATTR_RO(status);
static DEVICE_ATTR_RO(info);
static DEVICE_ATTR_RW(enable);

static int et5907mv_driver_register(int index, struct regmap *regmap)
{
	unsigned long ret;
	char device_drv_name[ET5907MV_NAME_STR_LEN_MAX] = { 0 };
	struct et5907mv_char_dev et5907mv_dev = et5907mv_dev_list[index];

	snprintf(device_drv_name, ET5907MV_NAME_STR_LEN_MAX - 1,
		ET5907MV_NAME_FMT, index);

	/* Register char driver */
	if (alloc_chrdev_region(&(et5907mv_dev.dev_no), 0, 1,
			device_drv_name)) {
		et5907mv_err("[ET5907MV] Allocate device no failed\n");
		return -EAGAIN;
	}

	/* Allocate driver */
	et5907mv_dev.pcdev = cdev_alloc();
	if (et5907mv_dev.pcdev == NULL) {
		unregister_chrdev_region(et5907mv_dev.dev_no, 1);
		et5907mv_err("[ET5907MV] Allocate mem for kobject failed\n");
		return -ENOMEM;
	}

	/* Attatch file operation. */
	cdev_init(et5907mv_dev.pcdev, &et5907mv_file_operations);
	et5907mv_dev.pcdev->owner = THIS_MODULE;

	/* Add to system */
	if (cdev_add(et5907mv_dev.pcdev, et5907mv_dev.dev_no, 1)) {
		et5907mv_err("Attatch file operation failed\n");
		unregister_chrdev_region(et5907mv_dev.dev_no, 1);
		return -EAGAIN;
	}

	if (pet5907mv_class == NULL) {
#if (KERNEL_VERSION(6, 3, 0) <= LINUX_VERSION_CODE)
		pet5907mv_class = class_create(ET5907MV_CLASS_NAME);
#else
		pet5907mv_class = class_create(THIS_MODULE, ET5907MV_CLASS_NAME);
#endif
		if (IS_ERR(pet5907mv_class)) {
			int ret = PTR_ERR(pet5907mv_class);

			et5907mv_err("Unable to create class, err = %d\n", ret);
			return ret;
		}
	}

	et5907mv_dev.pdevice = device_create(pet5907mv_class, NULL,
			et5907mv_dev.dev_no, NULL, device_drv_name);
	if (IS_ERR(et5907mv_dev.pdevice)) {
		int ret = PTR_ERR(et5907mv_dev.pdevice);

		et5907mv_err("[ET5907MV] device_create failed, err = %d\n", ret);
		return ret;
	}

	et5907mv_dev.pdevice->driver_data = regmap;
	ret = sysfs_create_file(&(et5907mv_dev.pdevice->kobj), &dev_attr_status.attr);
	ret = sysfs_create_file(&(et5907mv_dev.pdevice->kobj), &dev_attr_info.attr);
	ret = sysfs_create_file(&(et5907mv_dev.pdevice->kobj), &dev_attr_enable.attr);

	return 0;
}
#if (KERNEL_VERSION(6, 3, 0) <= LINUX_VERSION_CODE)

/**
 * et5907mv_register_reset_callback - Register a callback for reset completion
 * @callback: The callback function to be called when reset is complete
 * @data: Private data to be passed to the callback function
 *
 * Returns: 0 on success, negative error code on failure
 */
int et5907mv_register_reset_callback(et5907mv_reset_callback_t callback, void *data)
{
	struct et5907mv_reset_callback *reset_cb;

	if (!callback) {
		et5907mv_err("Invalid callback function");
		return -EINVAL;
	}

	reset_cb = kzalloc(sizeof(*reset_cb), GFP_KERNEL);
	if (!reset_cb)
		return -ENOMEM;

	reset_cb->callback = callback;
	reset_cb->data = data;

	mutex_lock(&g_reset_ctx.lock);
	list_add_tail(&reset_cb->list, &g_reset_ctx.callback_list);
	mutex_unlock(&g_reset_ctx.lock);

	et5907mv_info("Reset callback registered: %p", callback);

	return 0;
}
EXPORT_SYMBOL(et5907mv_register_reset_callback);

/**
 * et5907mv_unregister_reset_callback - Unregister a reset callback
 * @callback: The callback function to be unregistered
 */
void et5907mv_unregister_reset_callback(et5907mv_reset_callback_t callback)
{
	struct et5907mv_reset_callback *reset_cb, *tmp;

	if (!callback) {
		et5907mv_err("Invalid callback function");
		return;
	}

	mutex_lock(&g_reset_ctx.lock);
	list_for_each_entry_safe(reset_cb, tmp, &g_reset_ctx.callback_list, list) {
		if (reset_cb->callback == callback) {
			list_del(&reset_cb->list);
			kfree(reset_cb);
			et5907mv_info("Reset callback unregistered: %p", callback);
			break;
		}
	}
	mutex_unlock(&g_reset_ctx.lock);
}
EXPORT_SYMBOL(et5907mv_unregister_reset_callback);

/**
 * et5907mv_reset_notify_callbacks - Notify all registered callbacks
 */
static void et5907mv_reset_notify_callbacks(void)
{
	struct et5907mv_reset_callback *reset_cb;

	mutex_lock(&g_reset_ctx.lock);
	list_for_each_entry(reset_cb, &g_reset_ctx.callback_list, list) {
		if (reset_cb->callback) {
			et5907mv_info("Calling reset callback: %p", reset_cb->callback);
			reset_cb->callback(reset_cb->data);
		}
	}
	mutex_unlock(&g_reset_ctx.lock);
}

/**
 * et5907mv_reset_notify_consumers - Notify regulator consumers via notifier chain
 * @event: The regulator notifier event (e.g. REGULATOR_EVENT_FAIL)
 *
 * Sends standard regulator notifier events to all registered consumers.
 */
static void et5907mv_reset_notify_consumers(unsigned long event)
{
	int i;

	mutex_lock(&g_reset_ctx.lock);
	for (i = 0; i < g_reset_ctx.rdev_count; i++) {
		if (g_reset_ctx.rdev_list[i]) {
			et5907mv_info("Notifying consumer rdev %s, event: 0x%lx",
				g_reset_ctx.rdev_list[i]->desc->name, event);
			regulator_notifier_call_chain(g_reset_ctx.rdev_list[i], event, NULL);
		}
	}
	mutex_unlock(&g_reset_ctx.lock);
}

void et5907mv_reset_before(void)
{
	struct dsi_display *display = NULL;

	if (!READ_ONCE(g_reset_ctx.ready)) {
		et5907mv_err("driver not ready, skip reset_before");
		return;
	}

	et5907mv_info("%s enter", __func__);
	g_reset_ctx.reset_in_progress = true;
	display = dsi_display_get(g_reset_ctx.display_index);
	if (display && display->panel)
		display->panel->mi_panel.mi_cfg.disable_report_panel_dead = true;
	else
		et5907mv_err("dsi_display/panel(%u) is NULL, skip",
			g_reset_ctx.display_index);

	/* NEW: notify via regulator notifier chain */
	et5907mv_reset_notify_consumers(REGULATOR_EVENT_FAIL);
}
EXPORT_SYMBOL(et5907mv_reset_before);

/**
 * et5907mv_reset - Reset the et5907mv regulator
 *
 * This function performs a hardware reset of the et5907mv regulator
 * by toggling the enable pin and reinitializing the device.
 *
 * Returns: 0 on success, negative error code on failure
 */
int et5907mv_reset(void)
{
	int rc = 0;
	int i = 0;
	u8 val = 0xFF;
	struct regmap *regmap = g_reset_ctx.regmap;
	struct dsi_display *display = NULL;

	if (!READ_ONCE(g_reset_ctx.ready)) {
		et5907mv_err("driver not ready, skip reset");
		return -ENODEV;
	}

	et5907mv_info("Starting et5907mv reset sequence");

	/* Step 1: reset gpio */
	rc = pinctrl_select_state(g_reset_ctx.pinctrl, g_reset_ctx.gpio_state_disable);
	if (rc)
		et5907mv_err("et5907mv_pmic: failed to set et5907mv pin to disable rc = %d\n", rc);
	msleep(25);
	rc = pinctrl_select_state(g_reset_ctx.pinctrl, g_reset_ctx.gpio_state_enable);
	if (rc)
		et5907mv_err("et5907mv_pmic: failed to set et5907mv pin to enable rc = %d\n", rc);
	msleep(25);

	/* Step 2: init reg */
	val = 0x7F;
	et5907mv_write(regmap, 0x1C, &val, 1); // mask UVP irq
	val = 0x07;
	et5907mv_write(regmap, 0x11, &val, 1); // LDO is not shutdown if a UVP or OCP event occurs

	/* Step 3: Restore LDO voltages from saved config */
	for (i = 0; i < ET5907MV_MAX_LDO; i++) {
		if (g_reset_ctx.ldo_config[i].valid &&
			g_reset_ctx.ldo_config[i].init_voltage > 0) {
			rc = et5907mv_write_voltage_direct(regmap,
					g_reset_ctx.ldo_config[i].offset,
					g_reset_ctx.ldo_config[i].init_voltage,
					g_reset_ctx.ldo_config[i].max_uV);
			if (rc < 0)
				et5907mv_err("LDO[%d]: failed to set initial voltage rc = %d\n", i, rc);
		}
	}
	g_reset_ctx.reset_in_progress = false;

	/* Step 4: Notify panel dead */
	display = dsi_display_get(g_reset_ctx.display_index);
	if (display && display->panel) {
		display->panel->mi_panel.mi_cfg.disable_report_panel_dead = false;
		dsi_panel_dead_notify(display);
	} else {
		et5907mv_err("dsi_display/panel is NULL, skip panel dead notify");
	}

	/* Step 5: Notify all registered callbacks */
	et5907mv_reset_notify_callbacks();
	/* NEW: also notify via regulator notifier chain */
	et5907mv_reset_notify_consumers(REGULATOR_EVENT_ENABLE);

	et5907mv_info("Ending et5907mv reset sequence");

	return 0;
}
EXPORT_SYMBOL(et5907mv_reset);

/**
 * et5907mv_set_reset_regmap - Set the regmap for reset operations
 * @regmap: The regmap to be used for reset operations
 *
 * This function should be called during probe to set the regmap
 * that will be used for reset operations.
 */
static void et5907mv_set_reset_regmap(struct regmap *regmap)
{
	if (!regmap) {
		et5907mv_err("Invalid regmap");
		return;
	}

	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.regmap = regmap;
	mutex_unlock(&g_reset_ctx.lock);

	et5907mv_info("Reset regmap set: %p", regmap);
}

/**
 * et5907mv_set_display_index - Set the display index for dsi_display_get
 * @display_index: The display index to be used for dsi_display_get
 *
 * This function should be called during probe to set the display index
 * that will be used for dsi_display_get in reset operations.
 */
static void et5907mv_set_display_index(u32 display_index)
{
	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.display_index = display_index;
	mutex_unlock(&g_reset_ctx.lock);

	et5907mv_info("Display index set: %u", display_index);
}

/**
 * et5907mv_set_pinctrl - Set the pinctrl for reset operations
 * @pinctrl: The pinctrl handle
 * @enable: The enable pinctrl state
 * @disable: The disable pinctrl state
 *
 * This function should be called during probe to set the pinctrl
 * that will be used for reset operations.
 */
static void et5907mv_set_pinctrl(struct pinctrl *pinctrl,
		struct pinctrl_state *enable, struct pinctrl_state *disable)
{
	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.pinctrl = pinctrl;
	g_reset_ctx.gpio_state_enable = enable;
	g_reset_ctx.gpio_state_disable = disable;
	mutex_unlock(&g_reset_ctx.lock);

	et5907mv_info("Pinctrl set: %p", pinctrl);
}

/**
 * et5907mv_set_ldo_config - Set the LDO config for reset operations
 * @index: The LDO index
 * @offset: The LDO offset
 * @init_voltage: The initial voltage
 * @max_uV: The maximum voltage
 *
 * This function should be called during register_ldo to save the LDO config
 * that will be used for reset operations.
 */
static void et5907mv_set_ldo_config(int index, u16 offset, int init_voltage, int max_uV)
{
	if (index < 0 || index >= ET5907MV_MAX_LDO) {
		et5907mv_err("Invalid LDO index: %d", index);
		return;
	}

	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.ldo_config[index].offset = offset;
	g_reset_ctx.ldo_config[index].init_voltage = init_voltage;
	g_reset_ctx.ldo_config[index].max_uV = max_uV;
	g_reset_ctx.ldo_config[index].valid = true;
	mutex_unlock(&g_reset_ctx.lock);

	et5907mv_info("LDO[%d] config set: offset=0x%x, init_voltage=%d, max_uV=%d",
		index, offset, init_voltage, max_uV);
}

static int et5907mv_regulator_probe(struct i2c_client *client)
#else
static int et5907mv_regulator_probe(struct i2c_client *client,
	const struct i2c_device_id *id)
#endif
{
	int rc                = 0;
	unsigned int val      = 0xFF;
	struct regmap *regmap = NULL;
	int index = 0;
	int retryCount = 0;
	u32 display_index = 0;
	struct pinctrl *pinctrl = NULL;
	struct pinctrl_state *gpio_state_enable = NULL;
	struct pinctrl_state *gpio_state_disable = NULL;

	et5907mv_err("et5907mv probe");

	pinctrl = devm_pinctrl_get(&client->dev);
	if (IS_ERR_OR_NULL(pinctrl)) {
		et5907mv_err("failed to get pinctrl, err = %ld",
			IS_ERR(pinctrl) ? PTR_ERR(pinctrl) : -ENODEV);
		return IS_ERR(pinctrl) ? PTR_ERR(pinctrl) : -ENODEV;
	}

	gpio_state_enable =  pinctrl_lookup_state(pinctrl, ET5907MV_PINCTRL_ENABLE);
	if (IS_ERR_OR_NULL(gpio_state_enable)) {
		et5907mv_err("et5907mv_pmic: failed to get et5907mv enabled pinctrl\n");
		return -EINVAL;
	}
	gpio_state_disable = pinctrl_lookup_state(pinctrl, ET5907MV_PINCTRL_DISABLE);
	if (IS_ERR_OR_NULL(gpio_state_disable)) {
		et5907mv_err("et5907mv_pmic: failed to get et5907mv disabled pinctrl\n");
		return -EINVAL;
	}

	/* Save pinctrl for reset operations */
	et5907mv_set_pinctrl(pinctrl, gpio_state_enable, gpio_state_disable);

	if (et5907mv_get_cont_display_status() != 1) {
		rc = pinctrl_select_state(pinctrl, gpio_state_disable);
		if (rc) {
			et5907mv_err("et5907mv_pmic: failed to set et5907mv pin to disable rc = %d\n",
					rc);
		}

		msleep(25);

		rc = pinctrl_select_state(pinctrl, gpio_state_enable);
		if (rc) {
			et5907mv_err("et5907mv_pmic: failed to set et5907mv pin to enable rc = %d\n",
					rc);
		}

		msleep(25);
	}

	client->addr =  (ET5907MV_SLAVE_ADDR >> 1);

	rc = of_property_read_u32(client->dev.of_node, "index", &index);
	if (rc) {
		et5907mv_err("failed to read index");
		return rc;
	}

	/* Read display-index from device tree for dsi_display_get */
	rc = of_property_read_u32(client->dev.of_node, "display-index", &display_index);
	if (rc) {
		et5907mv_info("display-index not found, using default value 1\n");
		display_index = 1;
	}
	et5907mv_set_display_index(display_index);

	regmap = devm_regmap_init_i2c(client, &et5907mv_regmap_config);
	if (IS_ERR(regmap)) {
		et5907mv_err("ET5907MV failed to allocate regmap\n");
		return PTR_ERR(regmap);
	}

	/* Set the regmap for reset operations */
	et5907mv_set_reset_regmap(regmap);

	rc = regmap_read(regmap, 0x00, &val);
	while (rc < 0) {
		if (retryCount == 3)
			break; //TODO: return -ENODEV;
		et5907mv_err("ET5907MV failed to get PID at %d time\n", retryCount++);
		rc = regmap_read(regmap, 0x00, &val);
		mdelay(1);
	}

	et5907mv_info("ET5907MV get Product ID: [%02x]\n", val);


	rc = et5907mv_parse_regulator(regmap, &client->dev);
	if (rc < 0) {
		et5907mv_err("ET5907MV failed to parse device tree rc=%d\n", rc);
		return -ENODEV;
	}

	et5907mv_driver_register(index, regmap);

	/* Mark driver ready only after all initialization succeeded.
	 * External callers (et5907mv_reset / et5907mv_reset_before) gate on this flag.
	 */
	smp_store_release(&g_reset_ctx.ready, true);
	et5907mv_info("et5907mv driver ready");

	return 0;
}
static void et5907mv_regulator_remove(struct i2c_client *i2c)
{
	/* Pair with smp_store_release(..., true) in probe; ensures all prior
	 * teardown is visible before callers observe ready == false.
	 */
	smp_store_release(&g_reset_ctx.ready, false);
}

static int et5907mv_regulator_suspend(struct device *dev)
{
	if (!READ_ONCE(g_reset_ctx.ready))
		return 0;

	et5907mv_info("enter suspend\n");
	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.suspended = true;
	mutex_unlock(&g_reset_ctx.lock);

	return 0;
}

static int et5907mv_regulator_resume(struct device *dev)
{
	if (!READ_ONCE(g_reset_ctx.ready))
		return 0;

	et5907mv_info("enter resume\n");
	mutex_lock(&g_reset_ctx.lock);
	g_reset_ctx.suspended = false;
	mutex_unlock(&g_reset_ctx.lock);

	return 0;
}

static const struct dev_pm_ops et5907mv_regulator_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS(et5907mv_regulator_suspend,
				et5907mv_regulator_resume)
};

static const struct of_device_id et5907mv_dt_ids[] = {
	{
		.compatible = "etek,et5907mv",
	},
	{ }
};

static struct i2c_driver et5907mv_regulator_driver = {
	.driver = {
		.name = "et5907mv-regulator",
		.of_match_table = of_match_ptr(et5907mv_dt_ids),
		.pm = &et5907mv_regulator_pm_ops,
	},
	.probe = et5907mv_regulator_probe,
	.remove = et5907mv_regulator_remove,
};

int et5907mv_regulator_init(void)
{
	int ret = -1;

	ret = i2c_add_driver(&et5907mv_regulator_driver);
	if (ret != 0)
		et5907mv_err("i2c add et5907mv_regulator_driver failed %d\n", ret);
	else
		et5907mv_info("i2c add et5907mv_regulator_driver success, ret %d\n", ret);

	return ret;
}

