// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "wl28681", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "wl28681", __func__, __LINE__

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/of_device.h>
#include "xrisp_ldo_com.h"
#include "xrisp_ldo_top.h"
#include "xrisp_log.h"
#include "xrisp_wl2868c.h"

static void wl2868c_irq_process(void *data)
{
	struct chip_data *chip = (struct chip_data *)data;
	unsigned int int_stat = 0;

	if ((chip == NULL) || (chip->rmap == NULL) || (chip->name == NULL)) {
		XRISP_PR_ERROR("chip invalid!");
		return;
	}

	if (regmap_read(chip->rmap, WL2868C_INT_STAT_ADDR, &int_stat))
		XRISP_PR_ERROR("%s: read addr:0x%x failure", chip->name, WL2868C_INT_STAT_ADDR);

	XRISP_PR_ERROR("%s: int_sta:0x%x!", chip->name, int_stat);
}

static int wl2868c_regval_to_voltage(void *data, uint32_t val, uint32_t *uV)
{
	uint32_t current_uV = 0;
	uint32_t addr = 0;
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data;

	if ((rgltr == NULL) || (rgltr->chip == NULL)) {
		XRISP_PR_ERROR("Params are NULL");
		return -EINVAL;
	}
	chip = (struct chip_data *)rgltr->chip;
	if (chip->spec_data == NULL) {
		XRISP_PR_ERROR("spec_data is NULL");
		return -EINVAL;
	}
	spec_data = chip->spec_data;
	addr = rgltr->addr;

	if (uV == NULL) {
		XRISP_PR_ERROR("uV is NULL");
		return -EINVAL;
	}

	if ((addr == WL2868C_LDO1_ADDR) || (addr == WL2868C_LDO2_ADDR)) {
		if (val < spec_data->ldol_min_volt_val || val > spec_data->ldol_max_volt_val) {
			XRISP_PR_INFO(" val:%d set to %d", val, spec_data->ldol_min_volt_val);
			val = spec_data->ldol_min_volt_val;
		}
		current_uV = spec_data->ldol_min_volt_uv + spec_data->ldol_step_uv * val;
	} else if (addr >= WL2868C_LDO3_ADDR && addr <= WL2868C_LDO7_ADDR) {
		if (val < spec_data->ldoh_min_volt_val || val > spec_data->ldoh_max_volt_val) {
			XRISP_PR_INFO(" val:%d set to %d", val, spec_data->ldoh_min_volt_val);
			val = spec_data->ldoh_min_volt_val;
		}
		current_uV = spec_data->ldoh_min_volt_uv + spec_data->ldoh_step_uv * val;
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", addr);
		return -EFAULT;
	}

	*uV = current_uV;
	return 0;
}

static int wl2868c_voltage_to_regval(void *data, uint32_t uV, uint32_t *val)
{
	uint32_t reg_val = 0;
	uint32_t val_inc = 0;
	uint32_t addr = 0;
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data;

	if ((rgltr == NULL) || (rgltr->chip == NULL)) {
		XRISP_PR_ERROR("Params are NULL");
		return -EINVAL;
	}
	chip = (struct chip_data *)rgltr->chip;
	if (chip->spec_data == NULL) {
		XRISP_PR_ERROR("spec_data is NULL");
		return -EINVAL;
	}
	spec_data = chip->spec_data;
	addr = rgltr->addr;

	if (val == NULL) {
		XRISP_PR_ERROR("val is NULL");
		return -EINVAL;
	}

	if ((addr == WL2868C_LDO1_ADDR) || (addr == WL2868C_LDO2_ADDR)) {
		if ((uV - spec_data->ldol_min_volt_uv) % spec_data->ldol_step_uv)
			val_inc = 1;

		reg_val = (uV - spec_data->ldol_min_volt_uv) / spec_data->ldol_step_uv + val_inc;
	} else if (addr >= WL2868C_LDO3_ADDR && addr <= WL2868C_LDO7_ADDR) {
		if ((uV - spec_data->ldoh_min_volt_uv) % spec_data->ldoh_step_uv)
			val_inc = 1;

		reg_val = (uV - spec_data->ldoh_min_volt_uv) / spec_data->ldoh_step_uv + val_inc;
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", addr);
		return -EFAULT;
	}

	*val = reg_val;
	XRISP_PR_INFO("set addr:0x%x:0x%x uV:%d", addr, reg_val, uV);
	return 0;
}

static void wl2868c_voltage_map(void *data)
{
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data;

	if ((rgltr == NULL) || (rgltr->chip == NULL)) {
		XRISP_PR_ERROR("Params are NULL");
		return;
	}
	chip = (struct chip_data *)rgltr->chip;
	if (chip->spec_data == NULL) {
		XRISP_PR_ERROR("spec_data is NULL");
		return;
	}
	spec_data = chip->spec_data;

	if (rgltr->addr == WL2868C_LDO1_ADDR || rgltr->addr == WL2868C_LDO2_ADDR) {
		rgltr->desc.min_uV = spec_data->ldol_min_volt_uv;
		rgltr->desc.uV_step = spec_data->ldol_step_uv;
		rgltr->desc.n_voltages =
			(spec_data->ldol_max_volt_uv - spec_data->ldol_min_volt_uv) /
				spec_data->ldol_step_uv + 1;
	} else if (rgltr->addr >= WL2868C_LDO3_ADDR && rgltr->addr <= WL2868C_LDO7_ADDR) {
		rgltr->desc.min_uV = spec_data->ldoh_min_volt_uv;
		rgltr->desc.uV_step = spec_data->ldoh_step_uv;
		rgltr->desc.n_voltages =
			(spec_data->ldoh_max_volt_uv - spec_data->ldoh_min_volt_uv) /
				spec_data->ldoh_step_uv + 1;
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", rgltr->addr);
		return;
	}
	XRISP_PR_INFO("rgltr count:%d", rgltr->desc.n_voltages);
}

static struct chip_ldox_ops wl2868c_ldox_ops = {
	.regval_to_voltage = wl2868c_regval_to_voltage,
	.voltage_to_regval = wl2868c_voltage_to_regval,
	.voltage_map = wl2868c_voltage_map,
};

struct chip_power_setting wl2868c_pu_table[] = {
	{"LDO_VIN12", 0UL, 0UL, 1UL},
	{"LDO_VIN7", 0UL, 0UL, 1UL},
	{"OSC_1P8", 0UL, 0UL, 1UL},
};

struct chip_power_setting wl2868c_pd_table[] = {
	{"LDO_VIN12", 0UL, 0UL, 0UL},
	{"LDO_VIN7", 0UL, 0UL, 0UL},
	{"OSC_1P8", 0UL, 0UL, 0UL},
};

static struct chip_spec_data wl2868c_data = {
	.id_addr = WL2868C_ID_ADDR,
	.id_val = WL2868C_ID,
	.enable_reg = WL2868C_EN_ADDR,
	.max_addr = WL2868C_MAX_ADDR,
	.max_val = WL2868C_MAX_VAL,
	.ldol_min_volt_uv = WL2868C_LDOL_MIN_VOLT_UV,
	.ldol_max_volt_uv = WL2868C_LDOL_MAX_VOLT_UV,
	.ldol_step_uv = WL2868C_LDOL_STEP_VOLT_UV,
	.ldol_min_volt_val = WL2868C_LDOL_MIN_VOLT_VAL,
	.ldol_max_volt_val = WL2868C_LDOL_MAX_VOLT_VAL,
	.ldoh_min_volt_uv = WL2868C_LDOH_MIN_VOLT_UV,
	.ldoh_max_volt_uv = WL2868C_LDOH_MAX_VOLT_UV,
	.ldoh_step_uv = WL2868C_LDOH_STEP_VOLT_UV,
	.ldoh_min_volt_val = WL2868C_LDOH_MIN_VOLT_VAL,
	.ldoh_max_volt_val = WL2868C_LDOH_MAX_VOLT_VAL,
	.ldox_info = {
		[0] = { BIT(0), BIT(0) },  // LDO1
		[1] = { BIT(1), BIT(1) },  // LDO2
		[2] = { BIT(2), BIT(2) },  // LDO3
		[3] = { BIT(3), BIT(3) },  // LDO4
		[4] = { BIT(4), BIT(4) },  // LDO5
		[5] = { BIT(5), BIT(5) },  // LDO6
		[6] = { BIT(6), BIT(6) },  // LDO7
	},
	.ops = &wl2868c_ldox_ops,
	.ldo_irq_process = wl2868c_irq_process,
	.pu_count = ARRAY_SIZE(wl2868c_pu_table),
	.pu_settings = wl2868c_pu_table,
	.pd_count = ARRAY_SIZE(wl2868c_pd_table),
	.pd_settings = wl2868c_pd_table,
};

static const struct regmap_config wl2868c_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
	.max_register = WL2868C_MAX_ADDR,
};

static int wl2868c_probe(struct i2c_client *client)
{
	int ret = 0;

	ret = xrisp_ldo_probe(client, &wl2868c_data, &wl2868c_regmap_config);
	if (ret) {
		XRISP_PR_ERROR("wl2868c probe failure, ret:%d", ret);
		return ret;
	}

	return ret;
}

static void wl2868c_remove(struct i2c_client *client)
{
	xrisp_ldo_remove(client);
}

static const struct i2c_device_id wl2868c_i2c_id_table[] = {
	{"xring,xrisp_wl2868c", 0},
	{} /* NULL terminated */
};
MODULE_DEVICE_TABLE(i2c, wl2868c_i2c_id_table);

static const struct of_device_id wl2868c_i2c_of_match_table[] = {
	{ .compatible = "xring,xrisp_wl2868c" },
	{}
};
MODULE_DEVICE_TABLE(of, wl2868c_i2c_of_match_table);

static struct i2c_driver wl2868c_driver = {
	.id_table = wl2868c_i2c_id_table,
	.probe = wl2868c_probe,
	.remove = wl2868c_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "xring,xrisp_wl2868c",
		.of_match_table = wl2868c_i2c_of_match_table,
		.pm = pm_sleep_ptr(&xrisp_ldo_pm_ops),
		},
};

int xrisp_wl2868c_ldo_init(void)
{
	int ret = 0;

	ret = i2c_register_driver(THIS_MODULE, &wl2868c_driver);
	if (ret) {
		XRISP_PR_ERROR("wl2868c register i2c failure.");
		return ret;
	}

	return 0;
}

void xrisp_wl2868c_ldo_exit(void)
{
	i2c_del_driver(&wl2868c_driver);
}

MODULE_LICENSE("GPL");
