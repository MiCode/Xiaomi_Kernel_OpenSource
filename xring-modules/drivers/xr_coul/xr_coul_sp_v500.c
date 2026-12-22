// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * xr o3 coul cali driver for Xring coulomb meter
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <soc/xring/xr_nv_interface.h>
#include <soc/xring/xr_pmic_coul.h>
#include <dt-bindings/xring/platform-specific/pmic/coul1_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/coul2_ctrl.h>
#include "xr_coul_nv.h"
#include "xr_coul_sysfs.h"
#include "xr_coul_sp_v500.h"

#define REG_OTP_CHIPID          0x8ad
#define COUL_REG_STEP           0x200
#define REG_COUL_V_RO(coul_id)  (COUL1_CTRL_COUL1_V_RO_0 + (COUL_REG_STEP * coul_id))
#define REG_COUL_I_RO(coul_id)  (COUL1_CTRL_COUL1_I_RO_0 + (COUL_REG_STEP * coul_id))
#define REG_BYTES_NUM           3

#define MAX_SIGNED_DIGCODE_VAL  0x7FFFFF

/* coul cali driver */
static struct coul_ic_device *ic_dev;
static int coul_curr_mohm = COUL_C_R_MOHM;

static int coul_read(struct coul_ic_device *chip, u16 addr, u8 *val, int len)
{
	int rc;

	if (!chip) {
		coul_ic_err("chip is null addr:0x%x, len:%d\n", addr, len);
		return -EINVAL;
	}

	if (!chip->regmap) {
		coul_ic_err("chip->regmap is null addr:0x%x, len:%d\n", addr, len);
		return -EINVAL;
	}

	mutex_lock(&chip->bus_lock);
	rc = regmap_bulk_read(chip->regmap, addr, val, len);
	if (rc < 0) {
		coul_ic_err("Failed regmap_read for address %04x rc=%d\n", addr, rc);
		goto out;
	}

out:
	mutex_unlock(&chip->bus_lock);
	return rc;
}

static int coul_write(struct coul_ic_device *chip, u16 addr, u8 *val, int len)
{
	int rc;

	if (!chip) {
		coul_ic_err("chip is null addr:0x%x, len:%d\n", addr, len);
		return -EINVAL;
	}

	if (!chip->regmap) {
		coul_ic_err("chip->regmap is null addr:0x%x, len:%d\n", addr, len);
		return -EINVAL;
	}

	mutex_lock(&chip->bus_lock);

	if (len > 1)
		rc = regmap_bulk_write(chip->regmap, addr, val, len);
	else
		rc = regmap_write(chip->regmap, addr, *val);

	if (rc < 0) {
		coul_ic_err("Failed regmap_write for address %04x rc=%d\n",
				addr, rc);
		goto out;
	}
out:
	mutex_unlock(&chip->bus_lock);
	return rc;
}

u32 signed_regval_to_val(u32 reg_val)
{
	u32 val;

	if (reg_val & COUL_SING_BIT_MASK) {
		val = reg_val | COUL_ADC_REG_MASK;
		val = (~val + 1) & (~COUL_SING_BIT_MASK);
	} else {
		val = reg_val;
	}

	return val;
}

/*
 * voltage/current register value is in total of 24bits
 *   the MSB bit[23] is sign bit
 *   the low 23bit bit[22:0] is dig_code
 *
 * calculate the current without A/B value:
 *   current(A) = dig_code / 2^22 / 10 * 1.215 / Rsen_ohm
 *   current(A) = dig_code / 2^22 / 10 * 1.215 / (10^(-3) Rsen_mohm)
 *   current(uA) = (dig_code / 2^22 / 10 * 1.215 / (10^(-3) Rsen_mohm)) * 10^6
 *               = (dig_code * 1.215 * 10^9) / 2^22 / 10 / Rsen_mohm
 *               = (dig_code * 121500000 / 4194304) / Rsen_mohm
 *               = (dig_code * 3796875) / 131072 / Rsen_mohm
 *
 *   dig_code = current(uA) * Rsen_mohm * 131072 / 3796875
 *
 * calculate the current with A/B value:
 *   current(uA) = (dig_code * A + B) / AB_DIV_OFFSET
 *   dig_code = ((current(uA) * AB_DIV_OFFSET) - B) / A
 */
static int coul_convert_ua2regval(int id, int ua, unsigned int *out_reg)
{
	u64 tmp_regval;
	u32 regval;
	u32 tmp_ua;
	struct coul_cali_params cali_params = {
		0, 0,
		DEFAULT_C_OFF_A, DEFAULT_C_OFFSET_B
	};

	get_coul_cali_params(&cali_params, id);
	if (ua > 0)
		tmp_ua = ua;
	else
		tmp_ua = -ua;

	/* the coul is not calibrated */
	if (!cali_params.c_offset_a ||
		(cali_params.c_offset_a == DEFAULT_C_OFF_A && cali_params.c_offset_b == 0)) {
		tmp_regval = (u64)tmp_ua * coul_curr_mohm;
		tmp_regval = tmp_regval * REG_TO_UA_DIV;
		tmp_regval = div_u64(tmp_regval, REG_TO_UA_MULTI);
	} else {
		tmp_regval = ((u64)tmp_ua * AB_DIV_OFFSET) - cali_params.c_offset_b;
		tmp_regval = div_u64(tmp_regval, cali_params.c_offset_a);
	}

	if (tmp_regval > MAX_SIGNED_DIGCODE_VAL) {
		coul_err("invalid calculated reg 0x%llx, ua=%d, id=%d, A=%d, B=%d, mohm=%d\n",
				tmp_regval, ua, id, cali_params.c_offset_a, cali_params.c_offset_b, coul_curr_mohm);
		return -EINVAL;
	}

	regval = (unsigned int)tmp_regval;
	if (ua < 0) {
		regval |= COUL_ADC_REG_MASK;
		regval = (~regval + 1) | COUL_SING_BIT_MASK;
	}

	coul_ic_debug("ua: %d, regval: 0x%x\n", ua, regval);
	*out_reg = regval;

	return 0;
}

/*
 * Description:  convert register value to uv
 * Input: reg_val:voltage reg value
 * Return: value of register in uV
 */
int coul_regval_convert_uv(unsigned int reg_val, int v_offset_a, int v_offset_b)
{
	u32 val;
	int volt;

	/*
	 * uv_val = code(23bit) * 1.215 * 5 * a * 10^6 / 2^22 + b
	 *     = code * 243 * 3125 * a / 2^16 / 8 + b
	 *     = code * 759375 *a / 524288 + b
	 */
	val = signed_regval_to_val(reg_val);

	if (!v_offset_a || (v_offset_a == DEFAULT_V_OFF_A && v_offset_b == 0)) {
		volt = (u64)val * REG_TO_UV_MULTI;
		volt = div_u64(volt, REG_TO_UV_DIV);
	} else {
		volt = div_u64((u64)val * v_offset_a + v_offset_b, AB_DIV_OFFSET);
	}

	coul_ic_debug("reg_val: 0x%x, uv: %d, v_offset_a:%d, v_offset_b:%d\n",
		reg_val, volt, v_offset_a, v_offset_b);

	if (reg_val & COUL_SING_BIT_MASK)
		volt = -volt;

	return volt;
}

/*
 * Description: convert register value to current(uA)
 * Remark:
 *  if Rsense in mohm, Current in mA
 *  if Rsense in uohm, Current in uA
 *  high bit = 1 is in, 0 is out
 */
int coul_regval_convert_ua(unsigned int reg_val, int c_offset_a, int c_offset_b)
{
	int curr;
	u32 val;

	/*
	 *  Current = code(23bit) * 1.215 * 10^9 a / 2^22 / 10 / Rsense + b
	 *                 = code * 3796875 * a/ 131072 / Rsense + b
	 */
	val = signed_regval_to_val(reg_val);

	if (!c_offset_a || (c_offset_a == DEFAULT_C_OFF_A && c_offset_b == 0)) {
		curr = div_u64((u64)val * REG_TO_UA_MULTI, REG_TO_UA_DIV);
		if (coul_curr_mohm)
			curr = curr / coul_curr_mohm;
	} else {
		curr = div_u64((u64)val * c_offset_a + c_offset_b, AB_DIV_OFFSET);
	}

	coul_ic_debug("reg_val: 0x%x, ua: %d, c_offset_a:%d, c_offset_b:%d\n",
		reg_val, curr, cali_params.c_offset_a, cali_params.c_offset_b);

	if (reg_val & COUL_SING_BIT_MASK)
		curr = -curr;

	return curr;
}

int coul_get_batt_vol_regval(unsigned int *regval, int coul_id)
{
	int ret;

	if (regval == NULL) {
		coul_ic_err("regval is NULL\n");
		return -EINVAL;
	}

	if (coul_id >= MAX_COUL_NUM) {
		coul_ic_err("invalid coul id %d\n", coul_id);
		return -EINVAL;
	}

	ret = coul_read(ic_dev, REG_COUL_V_RO(coul_id), (u8 *)(regval), REG_BYTES_NUM);
	if (ret)
		return ret;

	return 0;
}

int coul_get_batt_cur_regval(unsigned int *regval, int coul_id)
{
	int ret;

	if (regval == NULL) {
		coul_ic_err("regval is NULL\n");
		ret = -EINVAL;
		return ret;
	}

	if (coul_id >= MAX_COUL_NUM) {
		coul_ic_err("invalid coul id %d\n", coul_id);
		return -EINVAL;
	}

	ret = coul_read(ic_dev, REG_COUL_I_RO(coul_id), (u8 *)(regval), REG_BYTES_NUM);
	if (ret)
		return ret;

	return 0;
}

int coul_get_chipid(u64 *chipid)
{
	int ret;

	if (chipid == NULL) {
		coul_ic_err("chipid is NULL\n");
		return -EINVAL;
	}

	ret = coul_read(ic_dev, REG_OTP_CHIPID, (u8 *)(chipid), sizeof(*chipid));
	if (ret)
		return ret;

	return 0;
}

/*
 * Description: set output current alert threshold
 * Param: ma, should > 0
 */
int coul_drv_set_oc_th(int id, int ma)
{
	int ret;
	unsigned int reg_val = 0;
	u16 reg_addr[MAX_COUL_NUM] = {
		COUL1_CTRL_SW_COUL1_I_OUT_OCD_TH_0,
		COUL2_CTRL_SW_COUL2_I_OUT_OCD_TH_0,
	};
	struct coul_cali_params cali_params = {
		0, 0,
		DEFAULT_C_OFF_A, DEFAULT_C_OFFSET_B
	};

	if (id >= MAX_COUL_NUM) {
		coul_err("invalid coul id %d\n", id);
		return -EINVAL;
	}

	get_coul_cali_params(&cali_params, id);
	/* check the coul is not calibrated, config the max threshold */
	if (!cali_params.c_offset_a ||
		(cali_params.c_offset_a == DEFAULT_C_OFF_A && cali_params.c_offset_b == DEFAULT_C_OFFSET_B)) {
		reg_val = MAX_SIGNED_DIGCODE_VAL;
		coul_info("coul[%d] is not calibrated, set max oc_th\n", id);
	} else {
		if (ma < 0)
			ma = -ma;
		ret = coul_convert_ua2regval(id, ma * PERMILLAGE, &reg_val);
		if (ret)
			return ret;
	}

	ret = coul_write(ic_dev, reg_addr[id], (u8 *)(&reg_val), REG_BYTES_NUM);

	return ret;
}
EXPORT_SYMBOL(coul_drv_set_oc_th);

static int coul_ic_v500_probe(struct platform_device *pdev)
{
	struct coul_ic_device *chip;
	int retval;

	chip = devm_kzalloc(&pdev->dev, sizeof(*chip), GFP_KERNEL);
	if (!chip)
		return -ENOMEM;

	chip->dev = &pdev->dev;
	chip->regmap = dev_get_regmap(chip->dev->parent, NULL);
	if (!chip->regmap) {
		coul_ic_err("Parent regmap is unavailable\n");
		return -ENXIO;
	}
	platform_set_drvdata(pdev, chip);
	ic_dev = chip;

	spin_lock_init(&chip->cali_status_lock);
	mutex_init(&chip->bus_lock);

	retval = of_property_read_u32(
			of_find_compatible_node(NULL, NULL, "xring,coul_core"),
			"coul_curr_mohm", &coul_curr_mohm);
	if (retval) {
		coul_curr_mohm = COUL_C_R_MOHM;
		coul_ic_err("coul_curr_mohm prop is not exist, use default %d mohm!\n",
				COUL_C_R_MOHM);
	}

	retval = coul_nv_data_initial();
	if (retval)
		return retval;

	retval = coul_sysfs_init(&pdev->dev, COUL0_ID, "coul0");
	if (retval) {
		coul_ic_err("init coul0 sysfs failed(%d)\n", retval);
		return retval;
	}
	retval = coul_sysfs_init(&pdev->dev, COUL1_ID, "coul1");
	if (retval) {
		coul_sysfs_exit(&pdev->dev, COUL0_ID);
		coul_ic_err("init coul1 sysfs failed(%d)\n", retval);
		return retval;
	}
	retval = sysfs_create_link(&THIS_MODULE->mkobj.kobj, &pdev->dev.kobj, "sysfs");
	if (retval)
		pr_err("sysfs_create_link fail(%d)\n", retval);

	coul_ic_debug("coul ic probe success!!!\n");

	return 0;
}

static void coul_ic_v500_remove(struct platform_device *pdev)
{
	struct coul_ic_device *chip = platform_get_drvdata(pdev);

	if (!chip) {
		coul_ic_err("chip is null\n");
		return;
	}

	sysfs_remove_link(&THIS_MODULE->mkobj.kobj, "sysfs");
	coul_sysfs_exit(&pdev->dev, COUL0_ID);
	coul_sysfs_exit(&pdev->dev, COUL1_ID);

	mutex_destroy(&chip->bus_lock);

	devm_kfree(&pdev->dev, chip);
}

static const struct of_device_id coul_cali_match_table[] = {
	{
		.compatible = "xring,coul_sp_v500",
	},
	{
	},
};

static struct platform_driver coul_cali_driver = {
	.probe = coul_ic_v500_probe,
	.remove = coul_ic_v500_remove,
	.driver = {
		.name = "xr_coul_sp_v500",
		.owner = THIS_MODULE,
		.of_match_table = coul_cali_match_table,
	},
};

module_platform_driver(coul_cali_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("XRing Technologies Co., Ltd");
MODULE_DESCRIPTION("xring coul driver");
