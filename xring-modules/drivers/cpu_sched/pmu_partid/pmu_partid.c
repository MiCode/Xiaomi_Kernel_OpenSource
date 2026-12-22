// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * Description: XRing pmu partid driver
 */

#define pr_fmt(fmt)		"pmu partid: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/sysfs.h>
#include <linux/kobject.h>
#include <linux/string.h>
#include <linux/atomic.h>
#include <linux/mutex.h>
#include <linux/arm-smccc.h>
#include <linux/version.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>

#define PARTID_ATTR_MODE	0660

struct worker_context {
	int partid;
	atomic_t result;
};

static DEFINE_MUTEX(g_pmu_mutex);

static ssize_t pmu_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	struct arm_smccc_res res;
	int partid;

	mutex_lock(&g_pmu_mutex);
	arm_smccc_smc(FID_BL31_PMU_PARTID_CORE_READ, 0, 0, 0, 0, 0, 0, 0, &res);
	mutex_unlock(&g_pmu_mutex);
	if (res.a0 != 0) {
		pr_err("Failed to get pmu partid\n");
		return -1;
	}
	partid = (int)res.a1;

	return sprintf(buf, "%d\n", partid);
}

static void cpu_worker(void *info)
{
	struct worker_context *context = (struct worker_context *)info;
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_PMU_PARTID_CORE_WRITE, context->partid, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("core %d: failed to set dsu pmu partid %d\n",
			smp_processor_id(), context->partid);
		atomic_inc(&(context->result));
	}
}

static ssize_t pmu_store(struct kobject *kobj, struct kobj_attribute *attr,
	const char *buf, size_t count)
{
	struct worker_context context;
	int ret;

	ret = kstrtoint(buf, 0, &(context.partid));
	if (ret != 0) {
		pr_err("Failed to convert string to integer: %d\n", ret);
		return -1;
	}
	atomic_set(&(context.result), 0);
	mutex_lock(&g_pmu_mutex);
	on_each_cpu(cpu_worker, &context, 1);  // wait for all CPUs to finish
	mutex_unlock(&g_pmu_mutex);
	if (atomic_read(&(context.result)) != 0) {
		pr_err("Failed to set dsu pmu partid %d\n", context.partid);
		return -1;
	}

	return count;
}

static ssize_t dsu_pmu_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	struct arm_smccc_res res;
	int partid;

	arm_smccc_smc(FID_BL31_PMU_PARTID_DSU_READ, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Failed to get dsu pmu partid\n");
		return -1;
	}
	partid = (int)res.a1;

	return sprintf(buf, "%d\n", partid);
}

static ssize_t dsu_pmu_store(struct kobject *kobj, struct kobj_attribute *attr,
	const char *buf, size_t count)
{
	int partid;
	int ret;
	struct arm_smccc_res res;

	ret = kstrtoint(buf, 0, &partid);
	if (ret != 0) {
		pr_err("Failed to convert string to integer: %d\n", ret);
		return -1;
	}

	arm_smccc_smc(FID_BL31_PMU_PARTID_DSU_WRITE, partid, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Failed to set dsu pmu partid %d\n", partid);
		return -1;
	}

	return count;
}

static struct kobj_attribute pmu_attr = __ATTR_RW_MODE(pmu, PARTID_ATTR_MODE);
static struct kobj_attribute dsu_pmu_attr = __ATTR_RW_MODE(dsu_pmu, PARTID_ATTR_MODE);

static struct attribute *g_attrs[] = {
	&pmu_attr.attr,
	&dsu_pmu_attr.attr,
	NULL,
};

static struct attribute_group g_attr_group = {
	.attrs = g_attrs,
};

static struct kobject *g_kobj;

static int __init pmu_partid_init(void)
{
	int ret;

	g_kobj = kobject_create_and_add("pmu_partid", kernel_kobj);
	if (!g_kobj) {
		pr_err("Failed to create kobject\n");
		return -ENOMEM;
	}

	ret = sysfs_create_group(g_kobj, &g_attr_group);
	if (ret) {
		pr_err("Failed to create sysfs group\n");
		kobject_put(g_kobj);
		return ret;
	}

	return 0;
}

static void __exit pmu_partid_exit(void)
{
	kobject_put(g_kobj);
}

MODULE_DESCRIPTION("XRing pmu partid driver");
MODULE_LICENSE("GPL v2");
module_init(pmu_partid_init);
module_exit(pmu_partid_exit);
