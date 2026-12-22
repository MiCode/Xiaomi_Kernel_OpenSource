// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)    KBUILD_MODNAME ": " fmt

#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/platform-specific/fstwkpc.h>

enum fastwakeup_regs {
	LVL,
	BP,
	SRC_CFG,
	TRANS_CFG,
	ADDR_CFG,
	PHMA_CFG,
	ADDR_PHMA0,
	ADDR_PHMA1,
	CNT_RD,
	CNT_WAKEUP,
	ADDR_RANK0,
	ADDR_RANK1,
	SUBSC_HASH,
	DMC_CTL0,
	DMC_CTL1,
	REG_LAST
};

struct reg_data {
	uint32_t reg;
	uint32_t value;
	uint32_t cpu;
};

#define CONFIG_DSU	BIT(0)
#define CONFIG_CPU	BIT(1)
#define CONFIG_ALL	(CONFIG_DSU | CONFIG_CPU)
#define PLAT_DSU_ID	NR_CPUS

static int config_target = CONFIG_ALL;

static DEFINE_MUTEX(lock);


static inline void fastwkp_reg_read(void *arg)
{
	struct reg_data *data = arg;
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_FSTWKP_REG,
			data->reg, data->cpu, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("failed to read reg %d on CPU%d, %lu",
			data->reg, data->cpu, res.a0);
	data->value = res.a1;
}

#define fastwkp_reg_field_update(_struct, _field, _reg)				\
static void fastwkp_update_##_reg##_##_field(void *arg)				\
{										\
	_struct reg;								\
	struct arm_smccc_res res;						\
	struct reg_data *data = arg;						\
	uint32_t cfg = data->value;						\
										\
	mutex_lock(&lock);							\
	arm_smccc_smc(FID_BL31_CPU_REG_READ_FSTWKP_REG,				\
		data->reg, data->cpu, 0, 0, 0, 0, 0, &res);			\
	if (res.a0 != 0)							\
		pr_err("failed to read reg %d on CPU%d, %lu",			\
			data->reg, data->cpu, res.a0);				\
										\
	reg.val = data->value;							\
	reg.reg._field = cfg;							\
										\
	data->value = reg.val;							\
										\
	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_FSTWKP_REG,			\
		data->reg, data->value, data->cpu, 0, 0, 0, 0, &res);		\
	if (res.a0 != 0)							\
		pr_err("failed to update reg %d on CPU%d, %lu",			\
			data->reg, data->cpu, res.a0);				\
	mutex_unlock(&lock);							\
}

#define fastwkp_reg_field_read(_struct, _field, _reg)				\
static ssize_t show_##_field(struct device *dev,				\
			     struct device_attribute *attr,			\
			     char *buf)						\
{										\
	_struct reg;								\
	struct arm_smccc_res res;						\
	struct reg_data data;							\
	int cpu;								\
	int offset = 0;								\
										\
	for_each_online_cpu(cpu) {						\
		data.reg = _reg;						\
										\
		smp_call_function_single(cpu, fastwkp_reg_read,			\
						&data, true);			\
		reg.val = data.value;						\
		offset += sprintf(buf + offset, "cpu%d: %u\n",			\
					cpu, reg.reg._field);			\
	}									\
										\
	arm_smccc_smc(FID_BL31_CPU_REG_READ_FSTWKP_REG,				\
		_reg, PLAT_DSU_ID, 0, 0, 0, 0, 0, &res);			\
	if (res.a0 != 0)							\
		return -EINVAL;							\
	reg.val = res.a1;							\
	offset += sprintf(buf + offset, "dsu: %u\n", reg.reg._field);		\
										\
	return offset;								\
}

#define fastwkp_reg_field_write(_struct, _field, _reg)				\
fastwkp_reg_field_update(_struct, _field, _reg)					\
static ssize_t store_##_field(struct device *dev,				\
			      struct device_attribute *attr,			\
			      const char *buf,					\
			      size_t count)					\
{										\
	unsigned int val;							\
	struct reg_data data;							\
	int cpu;								\
	void (*func)(void *arg) = fastwkp_update_##_reg##_##_field;		\
										\
	if (kstrtouint(buf, 0, &val) != 0)					\
		return -EINVAL;							\
										\
	data.reg = _reg;							\
	data.value = val;							\
	if (config_target & CONFIG_CPU) {					\
		for_each_online_cpu(cpu) {					\
			data.cpu = cpu;						\
			smp_call_function_single(cpu, func,			\
						&data, true);			\
		}								\
	}									\
										\
	if (config_target & CONFIG_DSU) {					\
		data.cpu = PLAT_DSU_ID;						\
		func(&data);							\
	}									\
										\
	return count;								\
}

#define fastwkp_attr_ro(_name) \
	DEVICE_ATTR(_name, 0444, show_##_name, NULL)
#define fastwkp_attr_rw(_name) \
	DEVICE_ATTR(_name, 0644, show_##_name, store_##_name)

fastwkp_reg_field_read(fstwkpc_level_width_t, level_width, LVL);
fastwkp_reg_field_read(fstwkpc_bp_t, bypass_all, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, addr_diff_pre_en, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, opcode_pre_en, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, datsrc_pre_en, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, addr_wkp_slc_mask, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, addr_wkp_ddr_mask, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, opcode_wkp_slc_mask, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, opcode_wkp_ddr_mask, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, datsrc_wkp_slc_mask, BP);
fastwkp_reg_field_read(fstwkpc_bp_t, datsrc_wkp_ddr_mask, BP);
fastwkp_reg_field_read(fstwkpc_src_cfg_t, sample_period, SRC_CFG);
fastwkp_reg_field_read(fstwkpc_trans_cfg_t, read_flit_sel, TRANS_CFG);
fastwkp_reg_field_read(fstwkpc_trans_cfg_t, prefetchtgt, TRANS_CFG);
fastwkp_reg_field_read(fstwkpc_trans_cfg_t, table_walk, TRANS_CFG);
fastwkp_reg_field_read(fstwkpc_addr_cfg_t, th_addr_slc, ADDR_CFG);
fastwkp_reg_field_read(fstwkpc_addr_cfg_t, th_addr_ddr, ADDR_CFG);
fastwkp_reg_field_read(fstwkpc_cnt_rd_t, cnt_ddr, CNT_RD);
fastwkp_reg_field_read(fstwkpc_cnt_rd_t, cnt_slc, CNT_RD);
fastwkp_reg_field_read(fstwkpc_cnt_rd_t, cnt_all, CNT_RD);
fastwkp_reg_field_read(fstwkpc_cnt_wkp_t, cnt_l3, CNT_WAKEUP);
fastwkp_reg_field_read(fstwkpc_cnt_wkp_t, cnt_wakeup, CNT_WAKEUP);
fastwkp_reg_field_read(fstwkpc_cnt_wkp_t, cnt_wakeup_sel, CNT_WAKEUP);


fastwkp_reg_field_write(fstwkpc_level_width_t, level_width, LVL);
fastwkp_reg_field_write(fstwkpc_bp_t, bypass_all, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, addr_diff_pre_en, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, opcode_pre_en, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, datsrc_pre_en, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, addr_wkp_slc_mask, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, addr_wkp_ddr_mask, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, opcode_wkp_slc_mask, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, opcode_wkp_ddr_mask, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, datsrc_wkp_slc_mask, BP);
fastwkp_reg_field_write(fstwkpc_bp_t, datsrc_wkp_ddr_mask, BP);
fastwkp_reg_field_write(fstwkpc_src_cfg_t, sample_period, SRC_CFG);
fastwkp_reg_field_write(fstwkpc_trans_cfg_t, read_flit_sel, TRANS_CFG);
fastwkp_reg_field_write(fstwkpc_trans_cfg_t, prefetchtgt, TRANS_CFG);
fastwkp_reg_field_write(fstwkpc_trans_cfg_t, table_walk, TRANS_CFG);
fastwkp_reg_field_write(fstwkpc_addr_cfg_t, th_addr_slc, ADDR_CFG);
fastwkp_reg_field_write(fstwkpc_addr_cfg_t, th_addr_ddr, ADDR_CFG);
fastwkp_reg_field_write(fstwkpc_cnt_wkp_t, cnt_wakeup_sel, CNT_WAKEUP);


static ssize_t show_target(struct device *dev,
			   struct device_attribute *attr,
			   char *buf)
{
	return sprintf(buf, "%d\n", config_target);
}

static ssize_t store_target(struct device *dev,
			     struct device_attribute *attr,
			     const char *buf,
			     size_t count)
{
	u32 val;

	if (kstrtouint(buf, 0, &val) != 0)
		return -EINVAL;

	config_target = val;

	return count;
}

fastwkp_attr_rw(target);
fastwkp_attr_rw(level_width);
fastwkp_attr_rw(bypass_all);
fastwkp_attr_rw(addr_diff_pre_en);
fastwkp_attr_rw(opcode_pre_en);
fastwkp_attr_rw(datsrc_pre_en);
fastwkp_attr_rw(addr_wkp_slc_mask);
fastwkp_attr_rw(addr_wkp_ddr_mask);
fastwkp_attr_rw(opcode_wkp_slc_mask);
fastwkp_attr_rw(opcode_wkp_ddr_mask);
fastwkp_attr_rw(datsrc_wkp_slc_mask);
fastwkp_attr_rw(datsrc_wkp_ddr_mask);
fastwkp_attr_rw(sample_period);
fastwkp_attr_rw(read_flit_sel);
fastwkp_attr_rw(prefetchtgt);
fastwkp_attr_rw(table_walk);
fastwkp_attr_rw(th_addr_slc);
fastwkp_attr_rw(th_addr_ddr);
fastwkp_attr_rw(cnt_wakeup_sel);
fastwkp_attr_ro(cnt_ddr);
fastwkp_attr_ro(cnt_slc);
fastwkp_attr_ro(cnt_all);
fastwkp_attr_ro(cnt_l3);
fastwkp_attr_ro(cnt_wakeup);

static struct attribute *fastwkp_attrs[] = {
	&dev_attr_target.attr,
	&dev_attr_level_width.attr,
	&dev_attr_bypass_all.attr,
	&dev_attr_addr_diff_pre_en.attr,
	&dev_attr_opcode_pre_en.attr,
	&dev_attr_datsrc_pre_en.attr,
	&dev_attr_addr_wkp_slc_mask.attr,
	&dev_attr_addr_wkp_ddr_mask.attr,
	&dev_attr_opcode_wkp_slc_mask.attr,
	&dev_attr_opcode_wkp_ddr_mask.attr,
	&dev_attr_datsrc_wkp_slc_mask.attr,
	&dev_attr_datsrc_wkp_ddr_mask.attr,
	&dev_attr_sample_period.attr,
	&dev_attr_read_flit_sel.attr,
	&dev_attr_prefetchtgt.attr,
	&dev_attr_table_walk.attr,
	&dev_attr_th_addr_slc.attr,
	&dev_attr_th_addr_ddr.attr,
	&dev_attr_cnt_wakeup_sel.attr,
	&dev_attr_cnt_ddr.attr,
	&dev_attr_cnt_slc.attr,
	&dev_attr_cnt_all.attr,
	&dev_attr_cnt_l3.attr,
	&dev_attr_cnt_wakeup.attr,
	NULL,
};
ATTRIBUTE_GROUPS(fastwkp);

static int fastwkp_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	int ret;

	/* create sysfs files */
	ret = sysfs_create_groups(&dev->kobj, fastwkp_groups);
	if (ret) {
		dev_err(dev, "failed to create fastwakeup group!\n");
		return ret;
	}

	return 0;
}

static const struct of_device_id fastwkp_of_match[] = {
	{
		.compatible = "xring,fastwakeup",
	},
	{},
};
MODULE_DEVICE_TABLE(of, fastwkp_of_match);

static struct platform_driver fastwkp_driver = {
	.probe = fastwkp_probe,
	.driver = {
		.name = "fastwakeup",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(fastwkp_of_match),
	},
};

static int __init fastwkp_init(void)
{
	return platform_driver_register(&fastwkp_driver);
}

module_init(fastwkp_init);

MODULE_DESCRIPTION("XRing Fast Wakeup Driver");
MODULE_LICENSE("GPL v2");
