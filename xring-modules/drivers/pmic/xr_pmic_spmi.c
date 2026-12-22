// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024, The Linux Foundation. All rights reserved.
 */

#include <linux/spmi.h>
#include <linux/regmap.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <soc/xring/xr-pmic-spmi.h>
#include <dt-bindings/xring/platform-specific/pmic/top_reg.h>
#include <linux/of_platform.h>
#include <linux/of.h>
#include <linux/version.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/pmu/include/xr_spmi_common.h>
#include <linux/arm-smccc.h>
#include "soc/xring/xsp_ffa.h"

#define SPMI_SEC_RW_IN_XSP 1

#define SPMI_SEC_REG_MIN 0x2000
#define SMC_SPMI_RW_MAX_BYTES 8
#define CLK_O3_DS_MAX 7

static const struct of_device_id pmic_spmi_id_table[] = {
	{ .compatible = "xring,pmic-spmi",},
	{ }
};

static const struct regmap_config spmi_regmap_config = {
	.reg_bits	= 16,
	.val_bits	= 8,
	.max_register	= 0xffff,
	.fast_io	= true,
};

static struct regmap *regmap;
static bool s_spmi_stub;

static int clk_o3_ds_set(struct spmi_device *sdev, u32 ds)
{
	return 0;
}

static int pmic_init(struct spmi_device *sdev)
{
	struct device_node *np = sdev->dev.of_node;
	u32 o3_ds;
	int ret;

	/* optional param */
	ret = of_property_read_u32(np, "clk_o3_ds", &o3_ds);
	if (ret == 0) {
		ret = clk_o3_ds_set(sdev, o3_ds);
		if (ret)
			return ret;
	}

	return 0;
}

static int pmic_spmi_probe(struct spmi_device *sdev)
{
	struct device *xr_spmi_dev;

	xr_spmi_dev = sdev->ctrl->dev.parent;
	s_spmi_stub = of_property_read_bool(xr_spmi_dev->of_node, "xr_spmi_stub");

	dev_info(&sdev->dev, "spmi_stub=%d\n", s_spmi_stub);

	regmap = devm_regmap_init_spmi_ext(sdev, &spmi_regmap_config);
	if (IS_ERR(regmap))
		return PTR_ERR(regmap);

	pmic_init(sdev);

	return devm_of_platform_populate(&sdev->dev);
}

#if SPMI_SEC_RW_IN_XSP
static int reg_ffa_write(unsigned int slave_id,
		unsigned int reg, unsigned int len,
		unsigned int val1, unsigned int val2)
{
	int ret;
	struct xsp_ffa_msg ffa_msg;

	if (len > SMC_SPMI_RW_MAX_BYTES) {
		pr_err("ffa write reg invalid len %d\n", len);
		return -EINVAL;
	}

	ffa_msg.fid = FID_SPMI_BURST_WRITE;
	ffa_msg.data0 = ENCODE_PMU_ID_ADDR(slave_id, reg);
	ffa_msg.data1 = len;
	ffa_msg.data2 = val1;
	ffa_msg.data3 = val2;

	ret = xrsp_ffa_direct_message(&ffa_msg);
	if (ret) {
		pr_err("xrsp ffa trans fail.\n");
		return ret;
	}

	if (ffa_msg.ret) {
		pr_err("ffa write fail, addr=0x%x, len=%d\n", reg, len);
		return -EINVAL;
	}

	return ret;
}

static int reg_ffa_read(unsigned int slave_id,
		unsigned int reg, unsigned int len,
		unsigned int *val1, unsigned int *val2)
{
	int ret;
	struct xsp_ffa_msg ffa_msg;

	if (len > SMC_SPMI_RW_MAX_BYTES) {
		pr_err("ffa read reg invalid len %d\n", len);
		return -EINVAL;
	}

	ffa_msg.fid = FID_SPMI_BURST_READ;
	ffa_msg.data0 = ENCODE_PMU_ID_ADDR(slave_id, reg);
	ffa_msg.data1 = len;
	ffa_msg.data2 = 0;
	ffa_msg.data3 = 0;

	ret = xrsp_ffa_direct_message(&ffa_msg);
	if (ret) {
		pr_err("xrsp ffa trans fail.\n");
		return ret;
	}

	if (ffa_msg.ret) {
		pr_err("ffa read fail, reg=0x%x, len=%d\n", reg, len);
		return -EINVAL;
	}

	if (val1)
		*val1 = ffa_msg.data2;
	if (val2)
		*val2 = ffa_msg.data3;

	return ret;
}
#endif

int xr_pmic_reg_read(unsigned int reg, unsigned int *val)
{
	int ret;

	if (s_spmi_stub)
		return 0;

	if (val == NULL) {
		pr_err("val is null\n");
		return -EINVAL;
	}

	if (reg >= SPMI_SEC_REG_MIN) {
		ret = reg_ffa_read(MAIN_PMIC_SLAVE_ID, reg, 1, val, NULL);
		if (ret) {
			pr_err("pmic read reg failed\n");
			return -EINVAL;
		}
		return ret;
	}

	if (!regmap) {
		pr_err("regmap spmi failed\n");
		return -EINVAL;
	}

	return regmap_read(regmap, reg, val);
}
EXPORT_SYMBOL(xr_pmic_reg_read);

int xr_pmic_reg_write(unsigned int reg, unsigned int val)
{
	int ret;

	if (s_spmi_stub)
		return 0;

	if (reg >= SPMI_SEC_REG_MIN) {
		ret = reg_ffa_write(MAIN_PMIC_SLAVE_ID, reg, 1, val, 0);
		if (ret) {
			pr_err("pmic write reg failed\n");
			return -EINVAL;
		}
		return ret;
	}

	if (!regmap) {
		pr_err("regmap spmi failed\n");
		return -EINVAL;
	}
	return regmap_write(regmap, reg, val);
}
EXPORT_SYMBOL(xr_pmic_reg_write);

int xr_pmic_reg_bulk_read(unsigned int reg, void *val, size_t val_count)
{
	unsigned int val1 = 0;
	unsigned int val2 = 0;
	u64 u64_val;
	int ret;

	if (s_spmi_stub)
		return 0;

	if (val == NULL) {
		pr_err("buck_read val null\n");
		return -EINVAL;
	}

	if (reg >= SPMI_SEC_REG_MIN) {
		if (val_count > sizeof(u64_val)) {
			pr_err("buck_read val_count %zu invalid\n", val_count);
			return -EINVAL;
		}

		ret = reg_ffa_read(MAIN_PMIC_SLAVE_ID, reg, val_count, &val1, &val2);
		if (ret) {
			pr_err("pmic read reg failed\n");
			return -EINVAL;
		}

		u64_val = val1 | ((u64)val2 << 32);
		memcpy(val, &u64_val, val_count);
		return ret;
	}

	if (!regmap) {
		pr_err("regmap spmi failed\n");
		return -EINVAL;
	}
	return regmap_bulk_read(regmap, reg, val, val_count);
}
EXPORT_SYMBOL(xr_pmic_reg_bulk_read);

int xr_pmic_reg_bulk_write(unsigned int reg, const void *val, size_t val_count)
{
	unsigned int val1 = 0;
	unsigned int val2 = 0;
	u64 u64_val = 0;
	int ret;

	if (s_spmi_stub)
		return 0;

	if (val == NULL) {
		pr_err("buck_write val null\n");
		return -EINVAL;
	}

	if (reg >= SPMI_SEC_REG_MIN) {
		if (val_count > sizeof(u64_val)) {
			pr_err("buck_write val_count %zu invalid\n", val_count);
			return -EINVAL;
		}

		memcpy(&u64_val, val, val_count);
		val1 = u64_val & 0xffffffff;
		val2 = u64_val >> 32;
		ret = reg_ffa_write(MAIN_PMIC_SLAVE_ID, reg, val_count, val1, val2);
		if (ret) {
			pr_err("pmic write reg failed\n");
			return -EINVAL;
		}
		return ret;
	}

	if (!regmap) {
		pr_err("regmap spmi failed\n");
		return -EINVAL;
	}
	return regmap_bulk_write(regmap, reg, val, val_count);
}
EXPORT_SYMBOL(xr_pmic_reg_bulk_write);

int xr_pmic_sec_reg_read(unsigned int sid, unsigned int reg, unsigned int *val)
{
	int ret;

	if (s_spmi_stub)
		return 0;

	if (val == NULL) {
		pr_err("%s val is null\n", __func__);
		return -EINVAL;
	}

	ret = reg_ffa_read(sid, reg, 1, val, NULL);
	if (ret) {
		pr_err("%s read reg failed(%d)\n", __func__, ret);
		return -EINVAL;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_sec_reg_read);

int xr_pmic_sec_reg_write(unsigned int sid, unsigned int reg, unsigned int val)
{
	int ret;

	if (s_spmi_stub)
		return 0;

	ret = reg_ffa_write(sid, reg, 1, val, 0);
	if (ret) {
		pr_err("%s write reg failed(%d)\n", __func__, ret);
		return -EINVAL;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_sec_reg_write);

static void pmic_spmi_remove(struct spmi_device *sdev)
{
	dev_info(&sdev->dev, "remove pmic_spmi\n");
}

MODULE_DEVICE_TABLE(of, pmic_spmi_id_table);

static struct spmi_driver xr_pmic_spmi_driver = {
	.probe = pmic_spmi_probe,
	.remove = pmic_spmi_remove,
	.driver = {
		.name = "xr-pmic-spmi",
		.of_match_table = pmic_spmi_id_table,
	},
};
module_spmi_driver(xr_pmic_spmi_driver);

MODULE_SOFTDEP("pre: xr-spmi-controller");
MODULE_DESCRIPTION("xr pmic spmi driver");
MODULE_LICENSE("GPL v2");
