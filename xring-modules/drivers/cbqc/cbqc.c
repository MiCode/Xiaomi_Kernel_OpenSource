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
#include <dt-bindings/xring/platform-specific/dsu_func_apb_reg.h>
#include <dt-bindings/xring/platform-specific/cbqc_qos.h>

enum cbqc_reg {
	CBUSY_PRI_MAP,
	CBUSY_OFF_MAP,
	CBUSY_CFG,
	QOS_NDI,
	QOS_NDD,
	QOS_NDT,
	QOS_NPI,
	QOS_NPD,
	QOS_NPT,
	QOS_SDI,
	QOS_SDD,
	QOS_SDT,
	QOS_SPI,
	QOS_SPD,
	QOS_SPT,
	QOS_CFG_1,
	QOS_CFG_2,
	QOS_INVALID_IRQ,
	REG_LAST,
};

#define cbqc_reg_read(_reg)					\
static ssize_t show_##_reg(struct device *dev,			\
			   struct device_attribute *attr,	\
			   char *buf)				\
{								\
	u32 val;						\
	struct arm_smccc_res res;				\
								\
	arm_smccc_smc(FID_BL31_CPU_REG_READ_CBQC_REG,		\
			_reg, 0, 0, 0, 0, 0, 0, &res);		\
	if (res.a0 != 0)					\
		return -EINVAL;					\
	val = res.a1;						\
								\
	return sprintf(buf, "%u\n", val);			\
}

#define cbqc_reg_write(_reg)					\
static ssize_t store_##_reg(struct device *dev,			\
			    struct device_attribute *attr,	\
			    const char *buf,			\
			    size_t count)			\
{								\
	unsigned int val;					\
	struct arm_smccc_res res;				\
								\
	if (kstrtouint(buf, 0, &val) != 0)			\
		return -EINVAL;					\
								\
	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_CBQC_REG,		\
			_reg, val, 0, 0, 0, 0, 0, &res);	\
	if (res.a0 != 0)					\
		return -EINVAL;					\
								\
	return count;						\
}

#define cbqc_reg_field_read(_struct, _field, _reg)			\
static ssize_t show_##_field(struct device *dev,			\
			     struct device_attribute *attr,		\
			     char *buf)					\
{									\
	_struct reg;							\
	struct arm_smccc_res res;					\
									\
	arm_smccc_smc(FID_BL31_CPU_REG_READ_CBQC_REG,			\
			_reg, 0, 0, 0, 0, 0, 0, &res);			\
	if (res.a0 != 0)						\
		return -EINVAL;						\
	reg.val = res.a1;						\
									\
	return sprintf(buf, "%u\n", reg.reg._field);			\
}

#define cbqc_reg_field_write(_struct, _field, _reg)			\
static ssize_t store_##_field(struct device *dev,			\
			      struct device_attribute *attr,		\
			      const char *buf,				\
			      size_t count)				\
{									\
	_struct reg;							\
	unsigned int val;						\
	struct arm_smccc_res res;					\
									\
	if (kstrtouint(buf, 0, &val) != 0)				\
		return -EINVAL;						\
									\
	arm_smccc_smc(FID_BL31_CPU_REG_READ_CBQC_REG,			\
			_reg, 0, 0, 0, 0, 0, 0, &res);			\
	if (res.a0 != 0)						\
		return -EINVAL;						\
									\
	reg.val = res.a1;						\
	reg.reg._field = val;						\
									\
	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_CBQC_REG,			\
			_reg, reg.val, 0, 0, 0, 0, 0, &res);		\
	if (res.a0 != 0)						\
		return -EINVAL;						\
									\
	return count;							\
}

#define cbqc_attr_ro(_name) \
	DEVICE_ATTR(_name, 0444, show_##_name, NULL)
#define cbqc_attr_rw(_name) \
	DEVICE_ATTR(_name, 0644, show_##_name, store_##_name)

#if IS_ENABLED(CONFIG_XRING_CBQC_ENG_DEBUG)
#define cbqc_attr_eng_rw(_name)	cbqc_attr_rw(_name)
#else
#define cbqc_attr_eng_rw(_name)	DEVICE_ATTR(_name, 0444, show_##_name, NULL)
#endif

cbqc_reg_field_read(cbqc_qos_cfg1_t, qos_bypass, QOS_CFG_1);
cbqc_reg_field_read(cbqc_qos_cfg1_t, qos_regulator_bypass, QOS_CFG_1);
cbqc_reg_field_read(cbqc_qos_cfg1_t, qos_regulator_dec, QOS_CFG_1);
cbqc_reg_field_read(cbqc_qos_cfg1_t, qos_regulator_th, QOS_CFG_1);
cbqc_reg_field_read(cbqc_qos_cfg1_t, dyn_ckg_bypass, QOS_CFG_1);
cbqc_reg_field_read(cbqc_qos_cfg2_t, qos_regulator_sat, QOS_CFG_2);
cbqc_reg_field_read(cbqc_qos_cfg2_t, qos_regulator_tgt, QOS_CFG_2);
cbqc_reg_field_read(cbqc_qos_cfg2_t, qos_regulator_scale, QOS_CFG_2);

#if IS_ENABLED(CONFIG_XRING_CBQC_ENG_DEBUG)
cbqc_reg_field_write(cbqc_qos_cfg1_t, qos_bypass, QOS_CFG_1);
cbqc_reg_field_write(cbqc_qos_cfg1_t, qos_regulator_bypass, QOS_CFG_1);
cbqc_reg_field_write(cbqc_qos_cfg1_t, qos_regulator_dec, QOS_CFG_1);
cbqc_reg_field_write(cbqc_qos_cfg1_t, qos_regulator_th, QOS_CFG_1);
cbqc_reg_field_write(cbqc_qos_cfg1_t, dyn_ckg_bypass, QOS_CFG_1);
cbqc_reg_field_write(cbqc_qos_cfg2_t, qos_regulator_sat, QOS_CFG_2);
cbqc_reg_field_write(cbqc_qos_cfg2_t, qos_regulator_tgt, QOS_CFG_2);
cbqc_reg_field_write(cbqc_qos_cfg2_t, qos_regulator_scale, QOS_CFG_2);
#endif

cbqc_reg_read(QOS_NDI);
cbqc_reg_read(QOS_NDD);
cbqc_reg_read(QOS_NDT);
cbqc_reg_read(QOS_NPI);
cbqc_reg_read(QOS_NPD);
cbqc_reg_read(QOS_NPT);
cbqc_reg_read(QOS_SDI);
cbqc_reg_read(QOS_SDD);
cbqc_reg_read(QOS_SDT);
cbqc_reg_read(QOS_SPI);
cbqc_reg_read(QOS_SPD);
cbqc_reg_read(QOS_SPT);
cbqc_reg_read(CBUSY_CFG);
cbqc_reg_read(CBUSY_PRI_MAP);
cbqc_reg_read(CBUSY_OFF_MAP);

cbqc_reg_write(QOS_NDI);
cbqc_reg_write(QOS_NDD);
cbqc_reg_write(QOS_NDT);
cbqc_reg_write(QOS_NPI);
cbqc_reg_write(QOS_NPD);
cbqc_reg_write(QOS_NPT);
cbqc_reg_write(QOS_SDI);
cbqc_reg_write(QOS_SDD);
cbqc_reg_write(QOS_SDT);
cbqc_reg_write(QOS_SPI);
cbqc_reg_write(QOS_SPD);
cbqc_reg_write(QOS_SPT);

cbqc_attr_eng_rw(qos_bypass);
cbqc_attr_eng_rw(qos_regulator_bypass);
cbqc_attr_eng_rw(qos_regulator_dec);
cbqc_attr_eng_rw(qos_regulator_th);
cbqc_attr_eng_rw(dyn_ckg_bypass);
cbqc_attr_eng_rw(qos_regulator_sat);
cbqc_attr_eng_rw(qos_regulator_tgt);
cbqc_attr_eng_rw(qos_regulator_scale);
cbqc_attr_rw(QOS_NDI);
cbqc_attr_rw(QOS_NDD);
cbqc_attr_rw(QOS_NDT);
cbqc_attr_rw(QOS_NPI);
cbqc_attr_rw(QOS_NPD);
cbqc_attr_rw(QOS_NPT);
cbqc_attr_rw(QOS_SDI);
cbqc_attr_rw(QOS_SDD);
cbqc_attr_rw(QOS_SDT);
cbqc_attr_rw(QOS_SPI);
cbqc_attr_rw(QOS_SPD);
cbqc_attr_rw(QOS_SPT);
cbqc_attr_ro(CBUSY_CFG);
cbqc_attr_ro(CBUSY_PRI_MAP);
cbqc_attr_ro(CBUSY_OFF_MAP);

static struct attribute *cbqc_attrs[] = {
	&dev_attr_qos_bypass.attr,
	&dev_attr_qos_regulator_bypass.attr,
	&dev_attr_qos_regulator_dec.attr,
	&dev_attr_qos_regulator_th.attr,
	&dev_attr_dyn_ckg_bypass.attr,
	&dev_attr_qos_regulator_sat.attr,
	&dev_attr_qos_regulator_tgt.attr,
	&dev_attr_qos_regulator_scale.attr,
	&dev_attr_QOS_NDI.attr,
	&dev_attr_QOS_NDD.attr,
	&dev_attr_QOS_NDT.attr,
	&dev_attr_QOS_NPI.attr,
	&dev_attr_QOS_NPD.attr,
	&dev_attr_QOS_NPT.attr,
	&dev_attr_QOS_SDI.attr,
	&dev_attr_QOS_SDD.attr,
	&dev_attr_QOS_SDT.attr,
	&dev_attr_QOS_SPI.attr,
	&dev_attr_QOS_SPD.attr,
	&dev_attr_QOS_SPT.attr,
	&dev_attr_CBUSY_CFG.attr,
	&dev_attr_CBUSY_PRI_MAP.attr,
	&dev_attr_CBUSY_OFF_MAP.attr,
	NULL,
};
ATTRIBUTE_GROUPS(cbqc);

#include <asm/sysreg.h>
#include <linux/cpu.h>

#define SYS_MPAM0_EL1                   sys_reg(3, 0, 10, 5, 1)
#define SYS_MPAM1_EL1                   sys_reg(3, 0, 10, 5, 0)

union mpam0 {
	u64 val;
	struct {
		u64 partid_i:16;
		u64 partid_d:16;
	} data;
};

union mpam1 {
	u64 val;
	struct {
		u64 partid_i:16;
		u64 partid_d:16;
	} data;
};

#define cpu_sysreg_read(_struct, _field, _reg)				\
static void __read_##_struct##_##_field(void *arg)			\
{									\
	u32 *param = (u32 *)arg;					\
	union _struct reg;						\
									\
	reg.val = read_sysreg_s(_reg);					\
									\
	*param = reg.data._field;					\
}									\
static ssize_t show_##_struct##_##_field(struct device *dev,		\
			     struct device_attribute *attr,		\
			     char *buf)					\
{									\
	u32 val;							\
									\
	smp_call_function_single(dev->id, __read_##_struct##_##_field,	\
				 &val, true);				\
									\
	return sprintf(buf, "%u\n", val);				\
}

#define cpu_sysreg_write(_struct, _field, _reg)				\
static void __write_##_struct##_##_field(void *arg)			\
{									\
	u32 *param = (u32 *)arg;					\
	union _struct reg;						\
									\
	reg.val = read_sysreg_s(_reg);					\
	reg.data._field = *param;					\
	write_sysreg_s(reg.val, _reg);					\
}									\
static ssize_t store_##_struct##_##_field(struct device *dev,		\
			      struct device_attribute *attr,		\
			      const char *buf,				\
			      size_t count)				\
{									\
	u32 val;							\
									\
	if (kstrtouint(buf, 0, &val) != 0)				\
		return -EINVAL;						\
									\
	smp_call_function_single(dev->id, __write_##_struct##_##_field,	\
				 &val, true);				\
									\
	return count;							\
}

#define cpu_attr_ro(_type, _name)					\
	struct device_attribute dev_attr_##_type##_##_name =		\
	__ATTR(_type##_##_name, 0444, show_##_type##_##_name, NULL)
#define cpu_attr_rw(_type, _name)					\
	struct device_attribute dev_attr_##_type##_##_name =		\
	__ATTR(_type##_##_name, 0644, show_##_type##_##_name, store_##_type##_##_name)

#if !IS_ENABLED(CONFIG_XRING_MPAM)
cpu_sysreg_read(mpam0, partid_i, SYS_MPAM0_EL1);
cpu_sysreg_read(mpam0, partid_d, SYS_MPAM0_EL1);
cpu_sysreg_read(mpam1, partid_i, SYS_MPAM1_EL1);
cpu_sysreg_read(mpam1, partid_d, SYS_MPAM1_EL1);

cpu_sysreg_write(mpam0, partid_i, SYS_MPAM0_EL1);
cpu_sysreg_write(mpam0, partid_d, SYS_MPAM0_EL1);
cpu_sysreg_write(mpam1, partid_i, SYS_MPAM1_EL1);
cpu_sysreg_write(mpam1, partid_d, SYS_MPAM1_EL1);

cpu_attr_rw(mpam0, partid_i);
cpu_attr_rw(mpam0, partid_d);
cpu_attr_rw(mpam1, partid_i);
cpu_attr_rw(mpam1, partid_d);

static struct attribute *cpu_attrs[] = {
	&dev_attr_mpam0_partid_d.attr,
	&dev_attr_mpam0_partid_i.attr,
	&dev_attr_mpam1_partid_d.attr,
	&dev_attr_mpam1_partid_i.attr,
	NULL,
};

static const struct attribute_group cpu_group = {
	.attrs = cpu_attrs,
	.name = "mpam"
};

static void mpam_init(void)
{
	int cpu;
	int ret;

	for_each_possible_cpu(cpu) {
		struct device *cpu_dev = get_cpu_device(cpu);

		ret = sysfs_create_group(&cpu_dev->kobj, &cpu_group);
		if (ret)
			pr_err("failed to create sysfs group for CPU%d!\n", cpu);
	}
}

#else
#define mpam_init()
#endif

static irqreturn_t cbqc_irq_handler(int irq, void *dev_id)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_CBQC_REG,
		QOS_INVALID_IRQ, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 == 0)
		pr_err_ratelimited("Invalid PartID %lu %lu!\n", res.a1, res.a2);

	return IRQ_HANDLED;
}

static void cbqc_enable_interrupt(void)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_CBQC_REG,
		QOS_INVALID_IRQ, 0xff, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("Failed to enable cbqc invalid interrupt!\n");
}

static int cbqc_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	int irq;
	int ret;

	ret = platform_get_irq(pdev, 0);
	if (ret < 0) {
		dev_err(dev, "failed to get irq!\n");
		return ret;
	}

	irq = ret;
	ret = request_irq(irq, cbqc_irq_handler, IRQF_SHARED, pdev->name, dev);
	if (ret) {
		dev_err(dev, "failed to request irq!\n");
		return ret;
	}

	cbqc_enable_interrupt();

	/* create sysfs files */
	ret = sysfs_create_groups(&dev->kobj, cbqc_groups);
	if (ret) {
		dev_err(dev, "failed to create cbqc group!\n");
		return ret;
	}

	mpam_init();

	return 0;
}

static const struct of_device_id cbqc_of_match[] = {
	{
		.compatible = "xring,cbqc",
	},
	{},
};
MODULE_DEVICE_TABLE(of, cbqc_of_match);

static struct platform_driver cbqc_driver = {
	.probe = cbqc_probe,
	.driver = {
		.name = "cbqc",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(cbqc_of_match),
	},
};

static int __init cbqc_init(void)
{
	return platform_driver_register(&cbqc_driver);
}

module_init(cbqc_init);

MODULE_DESCRIPTION("XRing CBQC Driver");
MODULE_LICENSE("GPL v2");
