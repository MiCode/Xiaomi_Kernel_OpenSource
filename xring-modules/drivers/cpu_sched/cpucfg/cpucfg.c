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
#include <linux/cpu.h>
#include "util.h"

#define cpu_sysreg_read(_struct, _field, _reg)				\
static void __read_##_struct##_##_field(void *arg)			\
{									\
	u32 *param = (u32 *)arg;					\
	union _struct reg;						\
									\
	reg.val = read_sysreg64(_reg);					\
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
	reg.val = read_sysreg64(_reg);					\
	reg.data._field = *param;					\
	write_sysreg64(_reg, reg.val);					\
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
	__ATTR(_name, 0444, show_##_type##_##_name, NULL)
#define cpu_attr_rw(_type, _name)					\
	struct device_attribute dev_attr_##_type##_##_name =		\
	__ATTR(_name, 0644, show_##_type##_##_name, store_##_type##_##_name)

/* Travis, Alto CPU Configurations */
union travis_cpuectlr {
	u64 val;
	struct {
		u64:18;
		u64 ws_thr_dram:2;
		u64 ws_thr_l4:2;
		u64 ws_thr_l3:2;
		u64 ws_thr_l2:2;
		u64:10;
		u64 pft_if:2;
		u64 pft_ls:2;
		u64 pft_mm:2;
		u64:22;
	} data;
};

union travis_cpuectlr2 {
	u64 val;
	struct {
		u64 txreq_max:2;
		u64 txreq_limit_dynamic:1;
		u64 txreq_limit_inc:2;
		u64 txreq_limit_dec:2;
		u64 cbusy_filter_threshold:2;
		u64 cbusy_filter_window:2;
		u64:4;
		u64 txreq_min:2;
		u64:47;
	} data;
};

cpu_sysreg_read(travis_cpuectlr, ws_thr_dram, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, ws_thr_l4, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, ws_thr_l3, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, ws_thr_l2, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, pft_if, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, pft_ls, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr, pft_mm, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(travis_cpuectlr2, txreq_max, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, txreq_limit_dynamic, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, txreq_limit_inc, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, txreq_limit_dec, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, cbusy_filter_threshold, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, cbusy_filter_window, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(travis_cpuectlr2, txreq_min, SYSREG_ID(CPUECTLR2));

cpu_sysreg_write(travis_cpuectlr, ws_thr_dram, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, ws_thr_l4, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, ws_thr_l3, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, ws_thr_l2, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, pft_if, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, pft_ls, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr, pft_mm, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(travis_cpuectlr2, txreq_max, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, txreq_limit_dynamic, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, txreq_limit_inc, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, txreq_limit_dec, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, cbusy_filter_threshold, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, cbusy_filter_window, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(travis_cpuectlr2, txreq_min, SYSREG_ID(CPUECTLR2));

cpu_attr_rw(travis_cpuectlr, ws_thr_dram);
cpu_attr_rw(travis_cpuectlr, ws_thr_l4);
cpu_attr_rw(travis_cpuectlr, ws_thr_l3);
cpu_attr_rw(travis_cpuectlr, ws_thr_l2);
cpu_attr_rw(travis_cpuectlr, pft_if);
cpu_attr_rw(travis_cpuectlr, pft_ls);
cpu_attr_rw(travis_cpuectlr, pft_mm);
cpu_attr_rw(travis_cpuectlr2, txreq_max);
cpu_attr_rw(travis_cpuectlr2, txreq_limit_dynamic);
cpu_attr_rw(travis_cpuectlr2, txreq_limit_inc);
cpu_attr_rw(travis_cpuectlr2, txreq_limit_dec);
cpu_attr_rw(travis_cpuectlr2, cbusy_filter_threshold);
cpu_attr_rw(travis_cpuectlr2, cbusy_filter_window);
cpu_attr_rw(travis_cpuectlr2, txreq_min);

static struct attribute *travis_cpu_attrs[] = {
	&dev_attr_travis_cpuectlr_ws_thr_dram.attr,
	&dev_attr_travis_cpuectlr_ws_thr_l4.attr,
	&dev_attr_travis_cpuectlr_ws_thr_l3.attr,
	&dev_attr_travis_cpuectlr_ws_thr_l2.attr,
	&dev_attr_travis_cpuectlr_pft_if.attr,
	&dev_attr_travis_cpuectlr_pft_ls.attr,
	&dev_attr_travis_cpuectlr_pft_mm.attr,
	&dev_attr_travis_cpuectlr2_txreq_max.attr,
	&dev_attr_travis_cpuectlr2_txreq_limit_dynamic.attr,
	&dev_attr_travis_cpuectlr2_txreq_limit_inc.attr,
	&dev_attr_travis_cpuectlr2_txreq_limit_dec.attr,
	&dev_attr_travis_cpuectlr2_cbusy_filter_threshold.attr,
	&dev_attr_travis_cpuectlr2_cbusy_filter_window.attr,
	&dev_attr_travis_cpuectlr2_txreq_min.attr,
	NULL
};

static const struct attribute_group travis_cpu_group = {
	.attrs = travis_cpu_attrs,
	.name = "config"
};


/* Gelas CPU Configurations */
union gelas_cpuectlr {
	u64 val;
	struct {
		u64:13;
		u64 stream_thr_l3:2;
		u64 stream_thr_slc:2;
		u64 stream_thr_dram:2;
		u64:28;
		u64 pft_if:2;
		u64 pft_ls:2;
		u64 pft_mm:2;
		u64:11;
	} data;
};

union gelas_cpuectlr2 {
	u64 val;
	struct {
		u64:22;
		u64 cbusy_sample_period:2;
		u64 cbusy_fullness_rate:2;
		u64 cbusy_smooth_thres:2;
		u64 cbusy_single_sensitivity:2;
		u64 txreq_max:2;
		u64 txreq_limit_dynamic:1;
		u64 txreq_limit_inc:2;
		u64 txreq_limit_dec:2;
		u64 txreq_min:2;
		u64:25;
	} data;
};

cpu_sysreg_read(gelas_cpuectlr, stream_thr_l3, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr, stream_thr_slc, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr, stream_thr_dram, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr, pft_if, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr, pft_ls, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr, pft_mm, SYSREG_ID(CPUECTLR));
cpu_sysreg_read(gelas_cpuectlr2, cbusy_sample_period, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, cbusy_fullness_rate, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, cbusy_smooth_thres, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, cbusy_single_sensitivity, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, txreq_max, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, txreq_limit_dynamic, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, txreq_limit_inc, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, txreq_limit_dec, SYSREG_ID(CPUECTLR2));
cpu_sysreg_read(gelas_cpuectlr2, txreq_min, SYSREG_ID(CPUECTLR2));

cpu_sysreg_write(gelas_cpuectlr, stream_thr_l3, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr, stream_thr_slc, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr, stream_thr_dram, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr, pft_if, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr, pft_ls, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr, pft_mm, SYSREG_ID(CPUECTLR));
cpu_sysreg_write(gelas_cpuectlr2, cbusy_sample_period, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, cbusy_fullness_rate, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, cbusy_smooth_thres, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, cbusy_single_sensitivity, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, txreq_max, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, txreq_limit_dynamic, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, txreq_limit_inc, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, txreq_limit_dec, SYSREG_ID(CPUECTLR2));
cpu_sysreg_write(gelas_cpuectlr2, txreq_min, SYSREG_ID(CPUECTLR2));

cpu_attr_rw(gelas_cpuectlr, stream_thr_l3);
cpu_attr_rw(gelas_cpuectlr, stream_thr_slc);
cpu_attr_rw(gelas_cpuectlr, stream_thr_dram);
cpu_attr_rw(gelas_cpuectlr, pft_if);
cpu_attr_rw(gelas_cpuectlr, pft_ls);
cpu_attr_rw(gelas_cpuectlr, pft_mm);
cpu_attr_rw(gelas_cpuectlr2, cbusy_sample_period);
cpu_attr_rw(gelas_cpuectlr2, cbusy_fullness_rate);
cpu_attr_rw(gelas_cpuectlr2, cbusy_smooth_thres);
cpu_attr_rw(gelas_cpuectlr2, cbusy_single_sensitivity);
cpu_attr_rw(gelas_cpuectlr2, txreq_max);
cpu_attr_rw(gelas_cpuectlr2, txreq_limit_dynamic);
cpu_attr_rw(gelas_cpuectlr2, txreq_limit_inc);
cpu_attr_rw(gelas_cpuectlr2, txreq_limit_dec);
cpu_attr_rw(gelas_cpuectlr2, txreq_min);

static struct attribute *gelas_cpu_attrs[] = {
	&dev_attr_gelas_cpuectlr_stream_thr_l3.attr,
	&dev_attr_gelas_cpuectlr_stream_thr_slc.attr,
	&dev_attr_gelas_cpuectlr_stream_thr_dram.attr,
	&dev_attr_gelas_cpuectlr_pft_if.attr,
	&dev_attr_gelas_cpuectlr_pft_ls.attr,
	&dev_attr_gelas_cpuectlr_pft_mm.attr,
	&dev_attr_gelas_cpuectlr2_cbusy_sample_period.attr,
	&dev_attr_gelas_cpuectlr2_cbusy_fullness_rate.attr,
	&dev_attr_gelas_cpuectlr2_cbusy_smooth_thres.attr,
	&dev_attr_gelas_cpuectlr2_cbusy_single_sensitivity.attr,
	&dev_attr_gelas_cpuectlr2_txreq_max.attr,
	&dev_attr_gelas_cpuectlr2_txreq_limit_dynamic.attr,
	&dev_attr_gelas_cpuectlr2_txreq_limit_inc.attr,
	&dev_attr_gelas_cpuectlr2_txreq_limit_dec.attr,
	&dev_attr_gelas_cpuectlr2_txreq_min.attr,
	NULL
};

static const struct attribute_group gelas_cpu_group = {
	.attrs = gelas_cpu_attrs,
	.name = "config"
};

struct cpu_attr_map {
	const char *name;
	const struct attribute_group *grp;
};

struct cpu_attr_map cpu_attr_list[] = {
	{ .name = "travis",	.grp = &travis_cpu_group },
	{ .name = "alto",	.grp = &travis_cpu_group },
	{ .name = "gelas",	.grp = &gelas_cpu_group },
};

static int cpu_cfg_probe(struct platform_device *pdev)
{
	int cpu;
	const char *str;
	int ret;


	for_each_possible_cpu(cpu) {
		struct device *cpu_dev = get_cpu_device(cpu);
		struct device_node *node = cpu_dev->of_node;
		const struct attribute_group *grp = NULL;

		if (of_property_read_string(node, "xring,model", &str))
			continue;

		for (int i = 0; i < ARRAY_SIZE(cpu_attr_list); i++) {
			if (strcmp(str, cpu_attr_list[i].name) == 0)
				grp = cpu_attr_list[i].grp;
		}

		if (!grp)
			continue;

		ret = sysfs_create_group(&cpu_dev->kobj, grp);
		if (ret)
			pr_err("failed to create sysfs group for CPU%d!\n", cpu);
	}

	return 0;
}

static const struct of_device_id cpu_cfg_of_match[] = {
	{
		.compatible = "xring,cpucfg",
	},
	{}
};
MODULE_DEVICE_TABLE(of, cpu_cfg_of_match);

static struct platform_driver cpu_cfg_driver = {
	.probe = cpu_cfg_probe,
	.driver = {
		.name = "cpu_cfg",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(cpu_cfg_of_match),
	},
};

static int __init cpu_cfg_init(void)
{
	return platform_driver_register(&cpu_cfg_driver);
}
module_init(cpu_cfg_init);

MODULE_DESCRIPTION("XRing CPU Configuration Driver");
MODULE_LICENSE("GPL v2");
