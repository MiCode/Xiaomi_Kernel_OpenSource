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
#include "xrisp_wl28681c.h"

static void wl28681c_irq_process(void *data)
{
	struct chip_data *chip = (struct chip_data *)data;
	unsigned int uvp_sta = 0;
	unsigned int ocp_sta = 0;
	unsigned int vin_uvp_sta = 0;

	if ((chip == NULL) || (chip->rmap == NULL) || (chip->name == NULL)) {
		XRISP_PR_ERROR("chip invalid!");
		return;
	}

	if (regmap_write(chip->rmap, WL28681C_RESET_ADDR, WL28681C_RESET_SD_DISABLE)) {
		XRISP_PR_ERROR("%s: i2c write failed, addr:0x%x, val:0x%x",
			chip->name, WL28681C_RESET_ADDR, WL28681C_RESET_SD_DISABLE);
		return;
	}

	if (regmap_read(chip->rmap, WL28681C_UVP_ADDR, &uvp_sta))
		XRISP_PR_ERROR("%s: read addr:0x%x failure", chip->name, WL28681C_UVP_ADDR);
	if (regmap_read(chip->rmap, WL28681C_OCP_ADDR, &ocp_sta))
		XRISP_PR_ERROR("%s: read addr:0x%x failure", chip->name, WL28681C_OCP_ADDR);
	if (regmap_read(chip->rmap, WL28681C_VIN_UVP_ADDR, &vin_uvp_sta))
		XRISP_PR_ERROR("%s: read addr:0x%x failure", chip->name, WL28681C_VIN_UVP_ADDR);

	if (uvp_sta)
		XRISP_PR_ERROR("%s: uvp_sta:0x%x, uvp now!", chip->name, uvp_sta);
	if (ocp_sta)
		XRISP_PR_ERROR("%s: ocp_sta:0x%x, ocp now!", chip->name, ocp_sta);
	if (vin_uvp_sta)
		XRISP_PR_ERROR("%s: vin_uvp_sta:%d, vin uvp or tsd now!", chip->name, vin_uvp_sta);

	if (!(uvp_sta | ocp_sta | vin_uvp_sta))
		XRISP_PR_ERROR("%s: irq triggered but status is zero all!", chip->name);

	/* read the reg twice to clear the protect */
	if (regmap_read(chip->rmap, WL28681C_UVP_ADDR, &uvp_sta) < 0)
		XRISP_PR_ERROR("%s: uvp_sta read failure!", chip->name);
	if (regmap_read(chip->rmap, WL28681C_OCP_ADDR, &ocp_sta) < 0)
		XRISP_PR_ERROR("%s: ocp_sta read failure!", chip->name);
	if (regmap_read(chip->rmap, WL28681C_VIN_UVP_ADDR, &vin_uvp_sta) < 0)
		XRISP_PR_ERROR("%s: vin_uvp_sta read failure!", chip->name);
	if (regmap_write(chip->rmap, WL28681C_RESET_ADDR, WL28681C_RESET_SD_ENABLE)) {
		XRISP_PR_ERROR("%s: i2c write failure, addr:0x%x, val:0x%x",
			chip->name, WL28681C_RESET_ADDR, WL28681C_RESET_SD_ENABLE);
		return;
	}
}

static int wl28681c_regval_to_voltage(void *data, uint32_t val, uint32_t *uV)
{
	uint32_t current_uV = 0;
	uint32_t addr = 0;
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = (struct chip_data *)rgltr->chip;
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

	if ((addr == WL28681C_LDO1_ADDR) || (addr == WL28681C_LDO2_ADDR)) {
		if (val < spec_data->ldol_min_volt_val || val > spec_data->ldol_max_volt_val) {
			XRISP_PR_INFO(" val:%d set to %d", val, spec_data->ldol_min_volt_val);
			val = spec_data->ldol_min_volt_val;
		}
		current_uV = spec_data->ldol_min_volt_uv +
				spec_data->ldol_step_uv * (val - spec_data->ldol_min_volt_val);
	} else if (addr >= WL28681C_LDO3_ADDR && addr <= WL28681C_LDO7_ADDR) {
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

static int wl28681c_voltage_to_regval(void *data, uint32_t uV, uint32_t *val)
{
	uint32_t reg_val = 0;
	uint32_t val_inc = 0;
	uint32_t addr = 0;
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = (struct chip_data *)rgltr->chip;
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

	if ((addr == WL28681C_LDO1_ADDR) || (addr == WL28681C_LDO2_ADDR)) {
		if ((uV - spec_data->ldol_min_volt_uv) % spec_data->ldol_step_uv)
			val_inc = 1;

		reg_val = (uV - spec_data->ldol_min_volt_uv) / spec_data->ldol_step_uv +
			 61 + val_inc;
	} else if (addr >= WL28681C_LDO3_ADDR && addr <= WL28681C_LDO7_ADDR) {
		if ((uV - 1372 * UV_PER_MV) % (8 * UV_PER_MV))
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

static void wl28681c_voltage_map(void *data)
{
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = (struct chip_data *)rgltr->chip;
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

	if (rgltr->addr == WL28681C_LDO1_ADDR || rgltr->addr == WL28681C_LDO2_ADDR) {
		rgltr->desc.min_uV = spec_data->ldol_min_volt_uv;
		rgltr->desc.uV_step = spec_data->ldol_step_uv;
		rgltr->desc.n_voltages =
			(spec_data->ldol_max_volt_uv - spec_data->ldol_min_volt_uv) /
				spec_data->ldol_step_uv + 1;
	} else if (rgltr->addr >= WL28681C_LDO3_ADDR && rgltr->addr <= WL28681C_LDO7_ADDR) {
		rgltr->desc.min_uV = spec_data->ldoh_min_volt_uv;
		rgltr->desc.uV_step = spec_data->ldoh_step_uv;
		rgltr->desc.n_voltages =
			(spec_data->ldoh_max_volt_val - spec_data->ldoh_min_volt_val) /
				spec_data->ldoh_step_uv + 1;
	} else {
		XRISP_PR_ERROR("Invalid addr:0x%x", rgltr->addr);
		return;
	}
}

static struct chip_ldox_ops wl28681c_ldox_ops = {
	.regval_to_voltage = wl28681c_regval_to_voltage,
	.voltage_to_regval = wl28681c_voltage_to_regval,
	.voltage_map = wl28681c_voltage_map,
};

static struct chip_spec_data wl28681c_data = {
	.id_addr = WL28681C_ID_ADDR,
	.id_val = WL28681C_ID,
	.enable_reg = WL28681C_EN_ADDR,
	.max_addr = WL28681C_MAX_ADDR,
	.max_val = WL28681C_MAX_VAL,
	.ldol_min_volt_uv = WL28681C_LDOL_MIN_VOLT_UV,
	.ldol_max_volt_uv = WL28681C_LDOL_MAX_VOLT_UV,
	.ldol_step_uv = WL28681C_LDOL_STEP_VOLT_UV,
	.ldol_min_volt_val = WL28681C_LDOL_MIN_VOLT_VAL,
	.ldol_max_volt_val = WL28681C_LDOL_MAX_VOLT_VAL,
	.ldoh_min_volt_uv = WL28681C_LDOH_MIN_VOLT_UV,
	.ldoh_max_volt_uv = WL28681C_LDOH_MAX_VOLT_UV,
	.ldoh_step_uv = WL28681C_LDOH_STEP_VOLT_UV,
	.ldoh_min_volt_val = WL28681C_LDOH_MIN_VOLT_VAL,
	.ldoh_max_volt_val = WL28681C_LDOH_MAX_VOLT_VAL,
	.ldox_info = {
		[0] = { BIT(0), BIT(0) },  // LDO1
		[1] = { BIT(1), BIT(1) },  // LDO2
		[2] = { BIT(2), BIT(2) },  // LDO3
		[3] = { BIT(3), BIT(3) },  // LDO4
		[4] = { BIT(4), BIT(4) },  // LDO5
		[5] = { BIT(5), BIT(5) },  // LDO6
		[6] = { BIT(6), BIT(6) },  // LDO7
	},
	.ops = &wl28681c_ldox_ops,
	.ldo_irq_process = wl28681c_irq_process,
	.pu_count = 0,
	.pd_count = 0,
};

static const struct regmap_config wl28681c_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
	.max_register = WL28681C_MAX_ADDR,
};

static int wl28681c_probe(struct i2c_client *client)
{
	int ret = 0;

	ret = xrisp_ldo_probe(client, &wl28681c_data, &wl28681c_regmap_config);
	if (ret) {
		XRISP_PR_ERROR("wl28681c probe failure, ret:%d", ret);
		return ret;
	}

	return ret;
}

static void wl28681c_remove(struct i2c_client *client)
{
	xrisp_ldo_remove(client);
}

static const struct i2c_device_id wl28681c_i2c_id_table[] = {
	{"xring,xrisp_wl28681c", 0},
	{} /* NULL terminated */
};
MODULE_DEVICE_TABLE(i2c, wl28681c_i2c_id_table);

static const struct of_device_id wl28681c_i2c_of_match_table[] = {
	{ .compatible = "xring,xrisp_wl28681c" },
	{}
};
MODULE_DEVICE_TABLE(of, wl28681c_i2c_of_match_table);

static struct i2c_driver wl28681c_driver = {
	.id_table = wl28681c_i2c_id_table,
	.probe = wl28681c_probe,
	.remove = wl28681c_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "xring,xrisp_wl28681c",
		.of_match_table = wl28681c_i2c_of_match_table,
		.pm = pm_sleep_ptr(&xrisp_ldo_pm_ops),
		},
};

int xrisp_wl28681c_ldo_init(void)
{
	int ret = 0;

	ret = i2c_register_driver(THIS_MODULE, &wl28681c_driver);
	if (ret) {
		XRISP_PR_ERROR("wl28681c register i2c failure.");
		return ret;
	}

	return 0;
}

void xrisp_wl28681c_ldo_exit(void)
{
	i2c_del_driver(&wl28681c_driver);
}

MODULE_LICENSE("GPL");
