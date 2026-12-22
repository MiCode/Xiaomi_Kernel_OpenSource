// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sgm38121", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sgm38121", __func__, __LINE__

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/of_device.h>
#include "xrisp_ldo_com.h"
#include "xrisp_log.h"
#include "xrisp_sgm38121.h"

static int sgm38121_regval_to_voltage(void *data, uint32_t val, uint32_t *uV)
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

	if ((addr == SGM38121_DVDD1_ADDR) || (addr == SGM38121_DVDD2_ADDR)) {
		if (val < spec_data->ldol_min_volt_val || val > spec_data->ldol_max_volt_val) {
			XRISP_PR_INFO(" val:%d set to %d", val, spec_data->ldol_min_volt_val);
			val = spec_data->ldol_min_volt_val;
		}
		current_uV = spec_data->ldol_min_volt_uv +
				spec_data->ldol_step_uv * (val - spec_data->ldol_min_volt_val);
	} else if (addr == SGM38121_AVDD1_ADDR || addr == SGM38121_AVDD2_ADDR) {
		if (val < spec_data->ldoh_min_volt_val || val > spec_data->ldoh_max_volt_val) {
			XRISP_PR_INFO(" val:%d set to %d", val, spec_data->ldoh_min_volt_val);
			val = spec_data->ldoh_min_volt_val;
		}
		current_uV = spec_data->ldoh_min_volt_uv +
			spec_data->ldoh_step_uv * (val - spec_data->ldoh_min_volt_val);
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", addr);
		return -EFAULT;
	}

	*uV = current_uV;
	XRISP_PR_INFO("set addr:0x%x:%u val:%d", addr, current_uV, val);
	return 0;
}

static int sgm38121_voltage_to_regval(void *data, uint32_t uV, uint32_t *val)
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

	if ((addr == SGM38121_DVDD1_ADDR) || (addr == SGM38121_DVDD2_ADDR)) {
		if ((uV - spec_data->ldol_min_volt_uv) % spec_data->ldol_step_uv)
			val_inc = 1;
		reg_val = (uV - spec_data->ldol_min_volt_uv) / spec_data->ldol_step_uv +
			3 + val_inc;
	} else if (addr == SGM38121_AVDD1_ADDR || addr == SGM38121_AVDD2_ADDR) {
		if ((uV - 1372 * UV_PER_MV) % (8 * UV_PER_MV))
			val_inc = 1;

		reg_val = (uV - spec_data->ldoh_min_volt_uv) / spec_data->ldoh_step_uv +
		    15 + val_inc;
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", addr);
		return -EFAULT;
	}

	*val = reg_val;
	XRISP_PR_INFO("set addr:0x%x:0x%x uV:%d", addr, reg_val, uV);
	return 0;
}

static void sgm38121_voltage_map(void *data)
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

	if (rgltr->addr == SGM38121_DVDD1_ADDR || rgltr->addr == SGM38121_DVDD2_ADDR) {
		rgltr->desc.min_uV = spec_data->ldol_min_volt_uv;
		rgltr->desc.uV_step = spec_data->ldol_step_uv;
		rgltr->desc.n_voltages =
			(spec_data->ldol_max_volt_uv - spec_data->ldol_min_volt_uv) /
				spec_data->ldol_step_uv + 1;
	} else if (rgltr->addr >= SGM38121_AVDD1_ADDR && rgltr->addr <= SGM38121_AVDD2_ADDR) {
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

static struct chip_ldox_ops sgm38121_ldox_ops = {
	.regval_to_voltage = sgm38121_regval_to_voltage,
	.voltage_to_regval = sgm38121_voltage_to_regval,
	.voltage_map = sgm38121_voltage_map,
};

static struct chip_spec_data sgm38121_data = {
	.id_addr = SGM38121_ID_ADDR,
	.id_val = SGM38121_ID,
	.enable_reg = SGM38121_EN_ADDR,
	.max_addr = SGM38121_MAX_ADDR,
	.max_val = SGM38121_MAX_VAL,
	.ldol_min_volt_uv = SGM38121_LDOL_MIN_VOLT_UV,
	.ldol_max_volt_uv = SGM38121_LDOL_MAX_VOLT_UV,
	.ldol_step_uv = SGM38121_LDOL_STEP_VOLT_UV,
	.ldol_min_volt_val = SGM38121_LDOL_MIN_VOLT_VAL,
	.ldol_max_volt_val = SGM38121_LDOL_MAX_VOLT_VAL,
	.ldoh_min_volt_uv = SGM38121_LDOH_MIN_VOLT_UV,
	.ldoh_max_volt_uv = SGM38121_LDOH_MAX_VOLT_UV,
	.ldoh_step_uv = SGM38121_LDOH_STEP_VOLT_UV,
	.ldoh_min_volt_val = SGM38121_LDOH_MIN_VOLT_VAL,
	.ldoh_max_volt_val = SGM38121_LDOH_MAX_VOLT_VAL,
	.ldox_info = {
		{ BIT(0), BIT(0) },  // DVDD1
		{ BIT(1), BIT(1) },  // DVDD2
		{ BIT(2), BIT(2) },  // AVDD1
		{ BIT(3), BIT(3) },  // AVDD2
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
	},
	.ops = &sgm38121_ldox_ops,
	.pu_count = 0,
	.pd_count = 0,
};

static const struct regmap_config sgm38121_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
	.max_register = SGM38121_MAX_ADDR,
};

static int sgm38121_probe(struct i2c_client *client)
{
	int ret = 0;

	ret = xrisp_ldo_probe(client, &sgm38121_data, &sgm38121_regmap_config);
	if (ret) {
		XRISP_PR_ERROR("sgm38121 probe failure, ret:%d", ret);
		return ret;
	}

	return ret;
}

static void sgm38121_remove(struct i2c_client *client)
{
	xrisp_ldo_remove(client);
}

static const struct i2c_device_id sgm38121_i2c_id_table[] = {
	{"xring,xrisp_sgm38121", 0},
	{} /* NULL terminated */
};
MODULE_DEVICE_TABLE(i2c, sgm38121_i2c_id_table);

static const struct of_device_id sgm38121_i2c_of_match_table[] = {
	{ .compatible = "xring,xrisp_sgm38121" },
	{}
};
MODULE_DEVICE_TABLE(of, sgm38121_i2c_of_match_table);

static struct i2c_driver sgm38121_driver = {
	.id_table = sgm38121_i2c_id_table,
	.probe = sgm38121_probe,
	.remove = sgm38121_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "xring,xrisp_sgm38121",
		.of_match_table = sgm38121_i2c_of_match_table,
		.pm = pm_sleep_ptr(&xrisp_ldo_pm_ops),
		},
};

int xrisp_sgm38121_ldo_init(void)
{
	int ret = 0;

	ret = i2c_register_driver(THIS_MODULE, &sgm38121_driver);
	if (ret) {
		XRISP_PR_ERROR("sgm38121 register i2c failure.");
		return ret;
	}

	return 0;
}

void xrisp_sgm38121_ldo_exit(void)
{
	i2c_del_driver(&sgm38121_driver);
}

MODULE_LICENSE("GPL");
