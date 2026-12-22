// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include "dse_platform.h"
#include <linux/string.h>

#define MAX_BUF_LEN	32

struct node_args_t {
	struct device *dev;
	char *show_buf;
	const char *store_buf;
	u32 id;
	size_t count;
};

#define TO_DSE_CPU_ATTR(_attr) container_of(_attr, struct dse_cpu_attr, dev_attr)
struct dse_cpu_attr {
	int cpu_id;
	char name_buf[MAX_BUF_LEN];
	struct device_attribute dev_attr;
};

#define SYSREG_SHOW_FUNC(reg_name) \
static ssize_t reg_name##_show( \
	struct device *dev, struct device_attribute __maybe_unused *attr, char *buf) \
{ \
	struct dse_cpu_attr *dse_cpu_attr = TO_DSE_CPU_ATTR(attr); \
	struct node_args_t args = {dev, buf, NULL, SYSREG_ID(reg_name)}; \
\
	smp_call_function_single(dse_cpu_attr->cpu_id, sysreg_show, (void *)&args, true); \
	return args.count; \
}

#define SYSREG_STORE_FUNC(reg_name) \
static ssize_t reg_name##_store( \
	struct device *dev, struct device_attribute __maybe_unused *attr, \
	const char *buf, size_t count) \
{ \
	struct dse_cpu_attr *dse_cpu_attr = TO_DSE_CPU_ATTR(attr); \
	struct node_args_t args = {dev, NULL, buf, SYSREG_ID(reg_name)}; \
\
	smp_call_function_single(dse_cpu_attr->cpu_id, sysreg_store, (void *)&args, true); \
	return count; \
}

#define MAKE_SYSREG_RO(reg_name) \
SYSREG_SHOW_FUNC(reg_name)

#define MAKE_SYSREG_RW(reg_name) \
SYSREG_SHOW_FUNC(reg_name); \
SYSREG_STORE_FUNC(reg_name)

#define DSE_CPU_ATTR_RO(_reg_name) { \
	.cpu_id = 0, \
	.name_buf = #_reg_name, \
	.dev_attr = { \
		.attr = {.name = NULL, .mode = VERIFY_OCTAL_PERMISSIONS(MODE_RO) }, \
		.show	= _reg_name##_show, \
		.store	= NULL, \
	} \
}

#define DES_CPU_ATTR_RW(_reg_name) { \
	.cpu_id = 0, \
	.name_buf = #_reg_name, \
	.dev_attr = { \
		.attr = {.name = NULL, .mode = VERIFY_OCTAL_PERMISSIONS(MODE_RW) }, \
		.show	= _reg_name##_show, \
		.store	= _reg_name##_store, \
	} \
}

static u64 read_sysreg64(struct device *dev, u32 id)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_SYSREG, id, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		dev_err(dev, "Failed to read from sysreg id %u.\n", id);
		return 0;
	}
	return (u64)res.a1;
}

static void write_sysreg64(struct device *dev, u32 id, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_SYSREG, id, val, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		dev_err(dev, "Failed to write to sysreg id %u, val 0x%llx\n", id, val);
}

static void sysreg_show(void *info)
{
	struct node_args_t *args = (struct node_args_t *)info;
	u64 value;

	value = read_sysreg64(args->dev, args->id);
	args->count = sprintf(args->show_buf, "0x%llx\n", value);
}

static void sysreg_store(void *info)
{
	struct node_args_t *args = (struct node_args_t *)info;
	u64 input;
	int ret;

	ret = kstrtoull(args->store_buf, 0, &input);
	if (ret != 0) {
		dev_err(args->dev, "input must be u64.\n");
		return;
	}

	write_sysreg64(args->dev, args->id, input);
}

MAKE_SYSREG_RO(CPUPPMCR);
#ifdef CONFIG_XRING_DSE_MPMM_RO
MAKE_SYSREG_RO(CPUMPMMCR);
MAKE_SYSREG_RO(CPUMPMMTUNE);
#else
MAKE_SYSREG_RW(CPUMPMMCR);
MAKE_SYSREG_RW(CPUMPMMTUNE);
#endif
MAKE_SYSREG_RW(CPUPPMPDPCR);
MAKE_SYSREG_RW(CPUPDPTUNE);
MAKE_SYSREG_RW(CPUPDPTUNE2);
MAKE_SYSREG_RW(CPUECTLR);
MAKE_SYSREG_RW(CPUECTLR2);
MAKE_SYSREG_RW(CPUECTLR3);

MAKE_SYSREG_RW(CMPXECTLR);

static struct dse_cpu_attr cpu_attrs_type0[] = {
	DSE_CPU_ATTR_RO(CPUPPMCR),
#ifdef CONFIG_XRING_DSE_MPMM_RO
	DSE_CPU_ATTR_RO(CPUMPMMCR),
	DSE_CPU_ATTR_RO(CPUMPMMTUNE),
#else
	DES_CPU_ATTR_RW(CPUMPMMCR),
	DES_CPU_ATTR_RW(CPUMPMMTUNE),
#endif
	DES_CPU_ATTR_RW(CPUECTLR),
	DES_CPU_ATTR_RW(CMPXECTLR),
};

static struct dse_cpu_attr cpu_attrs_type1[] = {
	DSE_CPU_ATTR_RO(CPUPPMCR),
#ifdef CONFIG_XRING_DSE_MPMM_RO
	DSE_CPU_ATTR_RO(CPUMPMMCR),
	DSE_CPU_ATTR_RO(CPUMPMMTUNE),
#else
	DES_CPU_ATTR_RW(CPUMPMMCR),
	DES_CPU_ATTR_RW(CPUMPMMTUNE),
#endif
	DES_CPU_ATTR_RW(CPUPPMPDPCR),
	DES_CPU_ATTR_RW(CPUPDPTUNE),
	DES_CPU_ATTR_RW(CPUPDPTUNE2),
	DES_CPU_ATTR_RW(CPUECTLR),
	DES_CPU_ATTR_RW(CPUECTLR2),
};

static struct dse_cpu_attr cpu_attrs_type2[] = {
	DSE_CPU_ATTR_RO(CPUPPMCR),
#ifdef CONFIG_XRING_DSE_MPMM_RO
	DSE_CPU_ATTR_RO(CPUMPMMCR),
	DSE_CPU_ATTR_RO(CPUMPMMTUNE),
#else
	DES_CPU_ATTR_RW(CPUMPMMCR),
	DES_CPU_ATTR_RW(CPUMPMMTUNE),
#endif
	DES_CPU_ATTR_RW(CPUPPMPDPCR),
	DES_CPU_ATTR_RW(CPUPDPTUNE),
	DES_CPU_ATTR_RW(CPUPDPTUNE2),
	DES_CPU_ATTR_RW(CPUECTLR),
	DES_CPU_ATTR_RW(CPUECTLR2),
	DES_CPU_ATTR_RW(CPUECTLR3),
};

struct cpu_type_node {
	struct dse_cpu_attr *array;
	u32 size;
};

static struct cpu_type_node g_cpu_type_nodes[] = {
	{.array = cpu_attrs_type0, .size = ARRAY_SIZE(cpu_attrs_type0)},
	{.array = cpu_attrs_type1, .size = ARRAY_SIZE(cpu_attrs_type1)},
	{.array = cpu_attrs_type2, .size = ARRAY_SIZE(cpu_attrs_type2)},
};

int cpu_add_group(struct device *dev, u32 id, u32 type)
{
	struct dse_cpu_attr *dse_cpu_attr_src;
	struct dse_cpu_attr *dse_cpu_attr_copy;
	u32 len;
	int ret;

	if (type >= ARRAY_SIZE(g_cpu_type_nodes)) {
		dev_err(dev, "Invalid type: %u\n", type);
		return -EINVAL;
	}

	len = g_cpu_type_nodes[type].size;
	dse_cpu_attr_src = g_cpu_type_nodes[type].array;

	dse_cpu_attr_copy = devm_kzalloc(dev, len * sizeof(*dse_cpu_attr_src), GFP_KERNEL);
	if (!dse_cpu_attr_copy)
		return -ENOMEM;

	(void)memcpy(dse_cpu_attr_copy, dse_cpu_attr_src, len * sizeof(*dse_cpu_attr_src));
	for (u32 i = 0; i < len; i++) {
		u32 name_len = strnlen(dse_cpu_attr_copy[i].name_buf, MAX_BUF_LEN);
		u32 left = MAX_BUF_LEN - name_len;

		dse_cpu_attr_copy[i].cpu_id = id;
		(void)snprintf(dse_cpu_attr_copy[i].name_buf + name_len, left, "_c%u", id);
		dse_cpu_attr_copy[i].dev_attr.attr.name = dse_cpu_attr_copy[i].name_buf;
		ret = sysfs_add_file_to_group(&dev->kobj,
			&(dse_cpu_attr_copy[i].dev_attr.attr), NULL);
		if (ret) {
			dev_err(dev, "Failed to add file: %d\n", ret);
			return ret;
		}
	}

	return 0;
}
