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
#include <linux/regmap.h>
#include "xrisp_ldo_com.h"
#include "xrisp_ldo_debugfs.h"
#include "xrisp_log.h"

#ifdef XRISP_LDO_DEBUG
static ssize_t ldo_reg_val_write(struct file *file, const char __user *user_buf,
		size_t count, loff_t *ppos)
{
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data = NULL;
	uint32_t reg_val;
	char buf[32];
	int ret;

	chip = (struct chip_data *)file->f_inode->i_private;
	if ((chip == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("chip or spec_data are null!");
		return -EINVAL;
	}
	spec_data = chip->spec_data;

	if (count >= sizeof(buf)) {
		XRISP_PR_ERROR("Invalid count:%zu", count);
		return -EINVAL;
	}

	if (copy_from_user(buf, user_buf, count)) {
		XRISP_PR_ERROR("cp data to kernel failure");
		return -EFAULT;
	}

	if (kstrtou32(buf, 16, &reg_val)) {
		XRISP_PR_ERROR("kstrtou32 failure");
		return -EINVAL;
	}

	if (reg_val > spec_data->max_val) {
		XRISP_PR_ERROR("Invalid reg val:0x%x max:0x%x", reg_val, spec_data->max_val);
		return -EINVAL;
	}

	if (chip->reg_addr > spec_data->max_addr) {
		XRISP_PR_ERROR("Invalid addr:0x%x max:0x%x!", chip->reg_addr, spec_data->max_addr);
		return -EINVAL;
	}

	ret = regmap_write(chip->rmap, chip->reg_addr, reg_val);
	if (ret) {
		XRISP_PR_ERROR("regmap write failure, chip:%s addr:0x%x val:0x%x",
			chip->name, chip->reg_addr, reg_val);
		return ret;
	}

	XRISP_PR_INFO("%s: write: 0x%x:0x%x\n", chip->name, chip->reg_addr, reg_val);

	return count;
}

static ssize_t ldo_reg_val_read(struct file *file, char __user *user_buf,
	size_t count, loff_t *ppos)
{
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data = NULL;
	uint32_t reg_val;
	char buf[32];
	int len;
	int ret;

	chip = (struct chip_data *)file->f_inode->i_private;
	if ((chip == NULL) || (chip->spec_data == NULL)) {
		XRISP_PR_ERROR("chip or spec_data are null!");
		return -EINVAL;
	}
	spec_data = chip->spec_data;

	if (chip->reg_addr > spec_data->max_addr) {
		XRISP_PR_ERROR("Invalid addr:0x%x max:0x%x!",
			chip->reg_addr, spec_data->max_addr);
		return -EINVAL;
	}

	ret = regmap_read(chip->rmap, chip->reg_addr, &reg_val);
	if (ret) {
		XRISP_PR_ERROR("regmap read failure, chip:%s addr:0x%x.",
			chip->name, chip->reg_addr);
		return ret;
	}

	len = snprintf(buf, sizeof(buf), "0x%x: 0x%x\n", chip->reg_addr, reg_val);
	return simple_read_from_buffer(user_buf, count, ppos, buf, len);
}

static const struct file_operations ldo_reg_val_fops = {
	.owner = THIS_MODULE,
	.write = ldo_reg_val_write,
	.read  = ldo_reg_val_read,
};

static int ldo_enable_get(void *data, u64 *val)
{
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct chip_data *chip = NULL;
	struct chip_spec_data *spec_data = NULL;
	uint32_t reg_val;
	int ret;

	if ((rgltr == NULL) || (rgltr->chip == NULL)) {
		XRISP_PR_ERROR("rgltr or chip are null!");
		return -EINVAL;
	}
	chip = (struct chip_data *)rgltr->chip;
	spec_data = chip->spec_data;
	if (spec_data == NULL) {
		XRISP_PR_ERROR("spec_data is null!");
		return -EINVAL;
	}

	ret = regmap_read(chip->rmap, spec_data->enable_reg, &reg_val);
	if (ret) {
		XRISP_PR_ERROR("regmap read failure, chip:%s addr:0x%x.",
			chip->name, spec_data->enable_reg);
		return ret;
	}

	*val = reg_val & rgltr->desc.enable_mask;

	XRISP_PR_INFO("%s: reg_val:%d.", rgltr->regulator_name, reg_val);
	return 0;
}

static int ldo_enable_set(void *data, u64 val)
{
	struct chip_regulator_desc *rgltr = (struct chip_regulator_desc *)data;
	struct regulator *handle;
	struct chip_data *chip = NULL;
	int ret;

	if ((rgltr == NULL) || (rgltr->chip == NULL)) {
		XRISP_PR_ERROR("rgltr or chip are null!");
		return -EINVAL;
	}
	chip = (struct chip_data *)rgltr->chip;

	if (val) {
		if (rgltr->regulator_handle == NULL) {
			handle = devm_regulator_get(chip->dev, rgltr->regulator_name);
			if (IS_ERR_OR_NULL(handle)) {
				XRISP_PR_ERROR("%s get failure.", rgltr->regulator_name);
				return -EINVAL;
			}
			rgltr->regulator_handle = handle;
		}
		ret = regulator_enable(rgltr->regulator_handle);
		if (ret) {
			XRISP_PR_ERROR("%s enable failure ret:%d", rgltr->regulator_name, ret);
			goto put_rgltr;
		}
		XRISP_PR_INFO("%s enable success", rgltr->regulator_name);
	} else {
		if (rgltr->regulator_handle) {
			ret = regulator_disable(rgltr->regulator_handle);
			if (ret) {
				XRISP_PR_ERROR("%s disable failure ret:%d.",
					rgltr->regulator_name, ret);
				goto put_rgltr;
			}
			devm_regulator_put(rgltr->regulator_handle);
			rgltr->regulator_handle = NULL;
			XRISP_PR_INFO("%s disable success", rgltr->regulator_name);
		}
	}

	return 0;

put_rgltr:
	if (rgltr->regulator_handle) {
		devm_regulator_put(rgltr->regulator_handle);
		rgltr->regulator_handle = NULL;
	}
	return ret;
}

DEFINE_DEBUGFS_ATTRIBUTE(ldo_enable_fops, ldo_enable_get,
		ldo_enable_set, "%llu\n");

int ldo_debugfs_init(struct chip_data *chip)
{
	int i;

	if (!chip) {
		XRISP_PR_ERROR("chip NULL ERR!");
		return -EINVAL;
	}
	chip->debugfs_dir = debugfs_create_dir(chip->name, NULL);
	if (chip->debugfs_dir == NULL) {
		XRISP_PR_ERROR("dir create failed");
		return -EINVAL;
	}
	if (IS_ERR(chip->debugfs_dir)) {
		XRISP_PR_ERROR("dir create failed %ld\n", PTR_ERR(chip->debugfs_dir));
		return -EINVAL;
	}
	debugfs_create_u32("addr", 0600, chip->debugfs_dir, &chip->reg_addr);
	debugfs_create_file("val", 0600, chip->debugfs_dir, chip, &ldo_reg_val_fops);
	XRISP_PR_DEBUG("create debug interface, rgltr_num:%d.", chip->rgltr_num);
	for (i = 0; i < chip->rgltr_num; i++) {
		debugfs_create_file(chip->rgltr[i].regulator_name, 0600,
			chip->debugfs_dir, &chip->rgltr[i], &ldo_enable_fops);
	}
	return 0;
}

void ldo_debugfs_exit(struct chip_data *chip)
{
	debugfs_remove(chip->debugfs_dir);
	chip->debugfs_dir = NULL;
}
#else
int ldo_debugfs_init(struct chip_data *chip)
{
	return 0;
}

void ldo_debugfs_exit(struct chip_data *chip)
{
}
#endif

MODULE_LICENSE("GPL");
