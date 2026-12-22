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
#include <linux/cpu.h>
#include <asm/sysreg.h>
#include "sme.h"

#define CREATE_TRACE_POINTS
#include "trace.h"

/* CME Config */
#define IMP_CMESELR_EL1		sys_reg(3, 0, 15, 11, 1)
#define IMP_CMECFG_EL1		sys_reg(3, 0, 15, 11, 4)
#define IMP_CMEPWR_EL1		sys_reg(3, 0, 15, 11, 5)
#define IMP_CABECTLR_EL1	sys_reg(3, 0, 15, 12, 6)


union cmecfg {
	u64 val;
	struct {
		u64 timeout_switch:4;
		u64 timeout_smstop:4;
		u64 timeout_idle:4;
		u64 timeout_dbg_idle:4;
		u64 timeout_keep_arb:4;
		u64 fairshare_upper:4;
		u64 priority_ratio:2;
		u64 max_cpus_diff:2;
		u64 pf_disable:1;
		u64 ext_llc:1;
		u64 ram_cg_dis:1;
		u64 nt_disable:1;
		u64 pf_adv:2;
		u64 stream_disable:1;
		u64 reserved:29;
	} data;
};

union cmepwr {
	u64 val;
	struct {
		u64 timeout_to_clkgate:16;
		u64 reserved0:16;
		u64 timeout_to_pwrdwn:16;
		u64 reserved1:16;
	} data;
};

/* CME */
#define cme_sysreg_read(_struct, _field, _reg)                          \
static ssize_t show_##_field(struct device *dev,                        \
			     struct device_attribute *attr,             \
			     char *buf)                                 \
{                                                                       \
	union _struct reg;                                              \
									\
	write_sysreg_s(dev->id, IMP_CMESELR_EL1);                       \
	reg.val = read_sysreg_s(_reg);                                  \
									\
	return sprintf(buf, "%u\n", reg.data._field);                   \
}

#define cme_sysreg_write(_struct, _field, _reg)                         \
static ssize_t store_##_field(struct device *dev,                       \
			      struct device_attribute *attr,            \
			      const char *buf,                          \
			      size_t count)                             \
{                                                                       \
	union _struct reg;                                              \
	unsigned int val;                                               \
									\
	if (kstrtouint(buf, 0, &val) != 0)                              \
		return -EINVAL;                                         \
									\
	reg.val = U64_MAX;                                              \
	if (val > reg.data._field)                                      \
		return -EINVAL;                                         \
									\
	write_sysreg_s(dev->id, IMP_CMESELR_EL1);                       \
									\
	reg.val = read_sysreg_s(_reg);                                  \
	reg.data._field = val;                                          \
	write_sysreg_s(reg.val, _reg);                                  \
	isb();                                                          \
									\
	return count;                                                   \
}

#define cme_attr_ro(_name) \
	DEVICE_ATTR(_name, 0444, show_##_name, NULL)
#define cme_attr_rw(_name) \
	DEVICE_ATTR(_name, 0644, show_##_name, store_##_name)

static ssize_t show_disable(struct device *dev,
			    struct device_attribute *attr,
			    char *buf)
{
	u32 disable;
	u64 val = read_sysreg_s(IMP_CABECTLR_EL1);

	disable = val & (1 << dev->id) ? 1 : 0;

	return sprintf(buf, "%u\n", disable);
}

static void cme_disable(u32 id, u32 disable)
{
	u64 val = read_sysreg_s(IMP_CABECTLR_EL1);

	if (disable)
		val |= (1ULL << id);
	else
		val &= ~(1ULL << id);

	write_sysreg_s(val, IMP_CABECTLR_EL1);
}

static ssize_t store_disable(struct device *dev,
			     struct device_attribute *attr,
			     const char *buf,
			     size_t count)
{
	u32 disable;

	if (kstrtouint(buf, 0, &disable) != 0)
		return -EINVAL;

	cme_disable(dev->id, disable);

	return count;
}

cme_sysreg_read(cmecfg, timeout_switch, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, timeout_smstop, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, timeout_idle, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, timeout_dbg_idle, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, timeout_keep_arb, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, fairshare_upper, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, priority_ratio, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, max_cpus_diff, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, pf_disable, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, ext_llc, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, ram_cg_dis, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, nt_disable, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, pf_adv, IMP_CMECFG_EL1);
cme_sysreg_read(cmecfg, stream_disable, IMP_CMECFG_EL1);
cme_sysreg_read(cmepwr, timeout_to_pwrdwn, IMP_CMEPWR_EL1);
cme_sysreg_read(cmepwr, timeout_to_clkgate, IMP_CMEPWR_EL1);

cme_sysreg_write(cmecfg, timeout_switch, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, timeout_smstop, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, timeout_idle, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, timeout_dbg_idle, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, timeout_keep_arb, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, fairshare_upper, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, priority_ratio, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, max_cpus_diff, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, pf_disable, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, ext_llc, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, ram_cg_dis, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, nt_disable, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, pf_adv, IMP_CMECFG_EL1);
cme_sysreg_write(cmecfg, stream_disable, IMP_CMECFG_EL1);
cme_sysreg_write(cmepwr, timeout_to_pwrdwn, IMP_CMEPWR_EL1);
cme_sysreg_write(cmepwr, timeout_to_clkgate, IMP_CMEPWR_EL1);

cme_attr_rw(timeout_switch);
cme_attr_rw(timeout_smstop);
cme_attr_rw(timeout_idle);
cme_attr_rw(timeout_dbg_idle);
cme_attr_rw(timeout_keep_arb);
cme_attr_rw(fairshare_upper);
cme_attr_rw(priority_ratio);
cme_attr_rw(max_cpus_diff);
cme_attr_rw(pf_disable);
cme_attr_rw(ext_llc);
cme_attr_rw(ram_cg_dis);
cme_attr_rw(nt_disable);
cme_attr_rw(pf_adv);
cme_attr_rw(stream_disable);
cme_attr_rw(timeout_to_pwrdwn);
cme_attr_rw(timeout_to_clkgate);
cme_attr_rw(disable);

static struct attribute *cme_attrs[] = {
	&dev_attr_timeout_switch.attr,
	&dev_attr_timeout_smstop.attr,
	&dev_attr_timeout_idle.attr,
	&dev_attr_timeout_dbg_idle.attr,
	&dev_attr_timeout_keep_arb.attr,
	&dev_attr_fairshare_upper.attr,
	&dev_attr_priority_ratio.attr,
	&dev_attr_max_cpus_diff.attr,
	&dev_attr_pf_disable.attr,
	&dev_attr_ext_llc.attr,
	&dev_attr_ram_cg_dis.attr,
	&dev_attr_nt_disable.attr,
	&dev_attr_pf_adv.attr,
	&dev_attr_stream_disable.attr,
	&dev_attr_timeout_to_pwrdwn.attr,
	&dev_attr_timeout_to_clkgate.attr,
	&dev_attr_disable.attr,
	NULL,
};
ATTRIBUTE_GROUPS(cme);

static int cme_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *node = dev->of_node;
	int ret;


	ret = of_property_read_u32(node, "phy-id", &dev->id);
	if (ret)
		return ret;

	/* create sysfs files */
	ret = sysfs_create_groups(&dev->kobj, cme_groups);
	if (ret) {
		dev_err(dev, "failed to create sysfs group!\n");
		return ret;
	}

	return 0;
}

static const struct of_device_id cme_of_match[] = {
	{
		.compatible = "xring,cme",
	},
	{},
};
MODULE_DEVICE_TABLE(of, cme_of_match);

static struct platform_driver cme_driver = {
	.probe = cme_probe,
	.driver = {
		.name = "cme",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(cme_of_match),
	},
};

static int __init cme_init(void)
{
	sme_init();

	return platform_driver_register(&cme_driver);
}

module_init(cme_init);

MODULE_DESCRIPTION("XRing CME Driver");
MODULE_LICENSE("GPL v2");
