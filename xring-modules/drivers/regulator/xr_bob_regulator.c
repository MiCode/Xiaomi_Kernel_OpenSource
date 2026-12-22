// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * buckboost regulator
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#define pr_fmt(fmt)     "BOB_REGULATOR: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/i2c.h>
#include <linux/regmap.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/delay.h>
#include <linux/time.h>
#include "soc/xring/xr_timestamp.h"
#include "soc/xring/xr_regulator_mng.h"
#include "xr_bob_regulator.h"
#include "soc/xring/xr_pmic.h"

#define BUCKBOOST_REG_CONTROL 0x1
#define BUCKBOOST_REG_STATUS  0x2
#define BUCKBOOST_REG_DEVID   0x3
#define BUCKBOOST_REG_VOUT1   0x4
#define BUCKBOOST_REG_VOUT2   0x5
#define BUCKBOOST_REG_MAX     BUCKBOOST_REG_VOUT2

#define UV_PER_MV             1000
#define BUCKBOOST_VOUT_MIN_MV 1800

#define BUCKBOOST_REG_CONTROL_FPWM  BIT(3)

struct xring_regulator_bob_data {
	struct i2c_client           *client;
	struct regmap               *reg;
	struct regulator_desc       desc;
	struct regulator_init_data  *init_data;
	struct regulator_dev        *rdev;
	struct xr_regulator_manager regulator_mng;
	u32                         sub_regulator_on_delay; // unit: us
	u32                         vout_addr;
	u32                         step_mv;
};

int xr_bob_fpwm_set_enable(struct regulator *bob_regulator, bool en)
{
	struct xr_regulator_manager *mng;
	struct xring_regulator_bob_data *drvdata;
	struct i2c_client *client;
	unsigned int reg_val = 0;
	unsigned int reg_wr_val = 0;
	int ret;

	if (bob_regulator == NULL) {
		pr_err("bob_regulator null_ptr!\n");
		return -EINVAL;
	}

	mng = regulator_get_drvdata(bob_regulator);
	drvdata = container_of(mng, struct xring_regulator_bob_data, regulator_mng);
	client = drvdata->client;

	ret = regmap_read(drvdata->reg, BUCKBOOST_REG_CONTROL, &reg_val);
	if (ret < 0) {
		dev_err(&client->dev, "read BUCKBOOST_REG_CONTROL fail, ret=%d!\n", ret);
		return ret;
	}

	if (en)
		reg_wr_val = reg_val | BUCKBOOST_REG_CONTROL_FPWM;
	else
		reg_wr_val = reg_val & (~BUCKBOOST_REG_CONTROL_FPWM);
	dev_info(&client->dev, "xring_bob_set_fpwm %s: reg_val=0x%x, reg_wr_val=0x%x\n",
			(en ? "enable" : "disable"), reg_val, reg_wr_val);

	ret = regmap_write(drvdata->reg, BUCKBOOST_REG_CONTROL, reg_wr_val);
	if (ret < 0)
		dev_err(&client->dev, "write BUCKBOOST_REG_CONTROL fail, ret=%d!\n", ret);

	return ret;
}
EXPORT_SYMBOL(xr_bob_fpwm_set_enable);

/*
 * helper function to ensure when it returns it is at least 'delay_us'
 * after 'since'.
 */
static void ensured_time_after(u64 since_us, u32 delay_us)
{
	u64 now_us;
	u64 elapsed_us;
	u32 actual_us32 = 0;

	now_us = xr_timestamp_gettime();
	do_div(now_us, NSEC_PER_USEC);
	elapsed_us = now_us - since_us;
	if (delay_us > elapsed_us) {
		actual_us32 = (u32)(delay_us - elapsed_us);
		if (actual_us32 >= 1000) {
			msleep(actual_us32 / 1000);
			udelay(actual_us32 % 1000);
		} else if (actual_us32 > 0) {
			udelay(actual_us32);
		}
	}

	pr_debug("PMIC: since:%llu, now:%llu, delay %d us",
			since_us, now_us, actual_us32);
}

static int bob_sub_reg_enabling(struct xr_regulator_manager *mng,
			struct regulator_dev *sub_rdev)
{
	struct xring_regulator_bob_data *drvdata;

	drvdata = container_of(mng, struct xring_regulator_bob_data, regulator_mng);
	if (drvdata->sub_regulator_on_delay) {
		mutex_lock(&mng->lock);

		ensured_time_after(mng->last_enable_time, drvdata->sub_regulator_on_delay);

		mng->last_enable_time = xr_timestamp_gettime();
		do_div(mng->last_enable_time, NSEC_PER_USEC);
		mutex_unlock(&mng->lock);
	}

	return 0;
}

static int _regulator_select_voltage(struct regulator_dev *rdev,
		int min_uv, int max_uv, unsigned int *selector)
{
	bool is_range;
	int lim_min_uv, lim_max_uv;
	int vsel;
	int uV = 0;

	if (min_uv > max_uv) {
		dev_err(&rdev->dev, "request v=[%d, %d] invalid\n", min_uv, max_uv);
		return -EINVAL;
	}

	is_range = (min_uv != max_uv);

	lim_min_uv = rdev->desc->volt_table[0];
	lim_max_uv = rdev->desc->volt_table[rdev->desc->n_voltages - 1];

	if (max_uv < lim_min_uv || min_uv > lim_max_uv) {
		dev_err(&rdev->dev, "request v=[%d, %d] is outside possible v=[%d, %d]\n",
				min_uv, max_uv, lim_min_uv, lim_max_uv);
		return -EINVAL;
	}

	for (vsel = 0; vsel < rdev->desc->n_voltages; vsel++) {
		uV = rdev->desc->volt_table[vsel];

		if (is_range) {
			if ((min_uv <= uV) && (uV <= max_uv)) {
				*selector = vsel;
				break;
			}
		} else {
			/* If min_uv==max_uv, select a voltage not bigger than max_uv */
			if (uV == max_uv) {
				*selector = vsel;
				break;
			} else if (uV > max_uv) {
				if ((vsel > 0) && (rdev->desc->volt_table[vsel - 1] < max_uv)) {
					*selector = vsel - 1;
					break;
				}
			}
		}
	}

	if (vsel == rdev->desc->n_voltages) {
		dev_err(&rdev->dev, "request v=[%d, %d], no suitable voltage found\n",
				min_uv, max_uv);
		return -EINVAL;
	}

	return 0;
}

static int bob_regulator_is_enable(struct regulator_dev *rdev)
{
	return 1;
}

static int bob_regulator_set_voltage(struct regulator_dev *rdev, int min_uv, int max_uv,
		unsigned int *selector)
{
	struct xr_regulator_manager *mng;
	struct xring_regulator_bob_data *drvdata;
	int ret = 0;
	int uv = 0;
	int mv = 0;
	u8 reg_val = 0;

	if (!rdev)
		return -ENODEV;

	mng = rdev_get_drvdata(rdev);
	drvdata = container_of(mng, struct xring_regulator_bob_data, regulator_mng);

	ret = _regulator_select_voltage(rdev, min_uv, max_uv, selector);
	if (ret)
		return ret;
	uv = rdev->desc->volt_table[*selector];
	mv = uv / UV_PER_MV;

	reg_val = (mv - BUCKBOOST_VOUT_MIN_MV) / drvdata->step_mv;
	ret = regmap_write(drvdata->reg, drvdata->vout_addr, reg_val);
	if (ret) {
		dev_err(&rdev->dev, "set vout reg 0x%x, data=0x%x failed(%d)\n",
				drvdata->vout_addr, reg_val, ret);
		return ret;
	}

	dev_dbg(&rdev->dev, "set_voltage to %dmV\n", uv / UV_PER_MV);

	return ret;
}

static int bob_regulator_get_voltage(struct regulator_dev *rdev)
{
	struct xr_regulator_manager *mng;
	struct xring_regulator_bob_data *drvdata;
	unsigned int reg_val;
	int ret = 0;
	uint16_t mv = 0;

	if (!rdev)
		return -ENODEV;

	mng = rdev_get_drvdata(rdev);
	drvdata = container_of(mng, struct xring_regulator_bob_data, regulator_mng);

	ret = regmap_read(drvdata->reg, drvdata->vout_addr, &reg_val);
	if (ret) {
		dev_err(&rdev->dev, "get vout reg 0x%x, failed(%d)\n",
				drvdata->vout_addr, ret);
		return ret;
	}

	mv = (reg_val * drvdata->step_mv) + BUCKBOOST_VOUT_MIN_MV;

	dev_dbg(&rdev->dev, "get_voltage: %dmV\n", mv);

	return mv * UV_PER_MV;
}

static const struct regulator_ops regulator_bob_ops_null = {
};

static const struct regulator_ops regulator_bob_ops = {
	.is_enabled  = bob_regulator_is_enable,
	.set_voltage = bob_regulator_set_voltage,
	.get_voltage = bob_regulator_get_voltage,
};

static int of_get_regulator_bob_config(struct device *dev,
				struct xring_regulator_bob_data *drvdata)
{
	struct device_node *np = dev->of_node;
	struct regulator_desc *desc = &drvdata->desc;
	struct regulator_init_data *init_data;
	u32 min_uv, max_uv;
	int ret;

	init_data = of_get_regulator_init_data(dev, dev->of_node, desc);
	if (!init_data) {
		dev_err(dev, "Fail to get BOB regulator_init_data\n");
		return -EINVAL;
	}
	drvdata->init_data = init_data;
	init_data->constraints.apply_uV = 0;
	desc->name = init_data->constraints.name;

	min_uv = init_data->constraints.min_uV;
	max_uv = init_data->constraints.max_uV;

	if (min_uv == max_uv) {
		desc->fixed_uV = min_uv;
		desc->n_voltages = 1;
		desc->ops = &regulator_bob_ops_null;
	} else {
		u32 step_uv = 0;
		u32 vout_addr = 0;
		unsigned int *volt_table = NULL;
		int index;

		ret = of_property_read_u32(np, "xring,step-uV", &step_uv);
		if (ret) {
			dev_err(dev, "%s: get step-uV failed\n", desc->name);
			return ret;
		}
		if (step_uv == 0) {
			dev_err(dev, "%s: step-uV invalid\n", desc->name);
			return -EINVAL;
		}

		ret = of_property_read_u32(np, "xring,vout_addr", &vout_addr);
		if (ret) {
			dev_err(dev, "%s: get vout_addr failed\n", desc->name);
			return ret;
		}
		if (vout_addr != BUCKBOOST_REG_VOUT1 && vout_addr != BUCKBOOST_REG_VOUT2) {
			dev_err(dev, "%s: invalid vout_addr 0x%x\n", desc->name, vout_addr);
			return -EINVAL;
		}
		drvdata->step_mv = step_uv / UV_PER_MV;
		drvdata->vout_addr = vout_addr;

		desc->n_voltages = max_uv - min_uv;
		if (desc->n_voltages % step_uv)
			dev_warn(dev, "vol range is not multiple of step\n");
		desc->n_voltages = desc->n_voltages / step_uv + 1;

		volt_table = devm_kzalloc(dev, sizeof(unsigned int) * desc->n_voltages, GFP_KERNEL);
		if (!volt_table)
			return -ENOMEM;

		for (index = 0; index < desc->n_voltages; index++)
			volt_table[index] = min_uv + step_uv * index;

		desc->volt_table = volt_table;
		desc->ops = &regulator_bob_ops;
	}

	// this param is optional, do not return error if not exist
	// for converity check, add the ret assign
	ret = of_property_read_u32(np, "xring,sub_regulator_on_delay",
			&drvdata->sub_regulator_on_delay);

	return 0;
}


static const struct regmap_config buckboost_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
	.max_register = BUCKBOOST_REG_MAX,
};

static int xring_regulator_bob_probe(struct i2c_client *client)
{
	struct xring_regulator_bob_data *drvdata;
	struct regulator_config config = { };
	int ret;

	drvdata = devm_kzalloc(&client->dev, sizeof(struct xring_regulator_bob_data),
							GFP_KERNEL);
	if (!drvdata)
		return -ENOMEM;

	drvdata->client = client;
	drvdata->reg = devm_regmap_init_i2c(client, &buckboost_regmap_config);
	if (IS_ERR(drvdata->reg))
		return PTR_ERR(drvdata->reg);

	mutex_init(&drvdata->regulator_mng.lock);
	drvdata->regulator_mng.on_sub_regulator_enabling = bob_sub_reg_enabling;

	ret = of_get_regulator_bob_config(&client->dev, drvdata);
	if (ret < 0)
		return ret;

	drvdata->desc.type = REGULATOR_VOLTAGE;
	drvdata->desc.owner = THIS_MODULE;

	config.dev = &client->dev;
	config.init_data = drvdata->init_data;
	config.driver_data = &drvdata->regulator_mng;
	config.of_node = client->dev.of_node;

	drvdata->rdev = devm_regulator_register(&client->dev, &drvdata->desc, &config);
	if (IS_ERR(drvdata->rdev)) {
		ret = dev_err_probe(&client->dev, PTR_ERR(drvdata->rdev),
				    "Failed to register regulator: %ld\n",
				    PTR_ERR(drvdata->rdev));
		return ret;
	}

	i2c_set_clientdata(client, drvdata);

	dev_dbg(&client->dev, "xring bob regulator %s probe end\n",
			drvdata->desc.name);

	return 0;
}

static void xring_regulator_bob_remove(struct i2c_client *client)
{
	struct xring_regulator_bob_data *drvdata;

	drvdata = i2c_get_clientdata(client);

	mutex_destroy(&drvdata->regulator_mng.lock);
}

static const struct of_device_id bob_of_match[] = {
	{
		.compatible = "xring,buckboost-regulator",
	},
	{
	},
};
MODULE_DEVICE_TABLE(of, bob_of_match);

static struct i2c_driver xring_regulator_bob_driver = {
	.driver		= {
		.name		= "xring_regulator_bob",
		.of_match_table = of_match_ptr(bob_of_match),
	},
	.probe = xring_regulator_bob_probe,
	.remove = xring_regulator_bob_remove,
};

int xring_regulator_bob_init(void)
{
	return i2c_add_driver(&xring_regulator_bob_driver);
}

void xring_regulator_bob_exit(void)
{
	i2c_del_driver(&xring_regulator_bob_driver);
}
