// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include "dse_platform.h"

#define MAX_BUF_LEN	32

/* utility bus registers */
#define CLUSTERECTLR_OFFSET	0x0060
#define CLUSTERPPMCR_OFFSET	0x0080
#define CLUSTERMPMMCR_OFFSET	0x0088

enum dev_type_id {
	DEV_TYPE_CLUSTER = 0,
	DEV_TYPE_CME,
};

#define TO_DSE_ATTRIBUTE(_attr) container_of(_attr, struct dse_attr, dev_attr)
struct dse_attr {
	u32 base;
	char name_buf[MAX_BUF_LEN];
	struct device_attribute dev_attr;
};

#define EXTREG64_SHOW_FUNC(reg_name) \
static ssize_t reg_name##_show( \
	struct device *dev, struct device_attribute __maybe_unused *attr, char *buf) \
{ \
	struct dse_attr *dse_attr = TO_DSE_ATTRIBUTE(attr); \
\
	return sprintf(buf, "0x%llx\n", read_extreg64(dev, dse_attr->base + reg_name##_OFFSET)); \
}

#define EXTREG64_STORE_FUNC(reg_name) \
static ssize_t reg_name##_store( \
	struct device *dev, struct device_attribute __maybe_unused *attr, \
	const char *buf, size_t count) \
{ \
	struct dse_attr *dse_attr = TO_DSE_ATTRIBUTE(attr); \
	u64 input; \
	int ret; \
\
	ret = kstrtoull(buf, 0, &input); \
	if (ret != 0) { \
		dev_err(dev, "input must be u64.\n"); \
		return -EINVAL; \
	} \
\
	write_extreg64(dev, dse_attr->base + reg_name##_OFFSET, input); \
	return count; \
}

#define CMEREG_SHOW_FUNC(reg_name) \
static ssize_t reg_name##_show( \
	struct device *dev, struct device_attribute __maybe_unused *attr, char *buf) \
{ \
	struct dse_attr *dse_attr = TO_DSE_ATTRIBUTE(attr); \
\
	return sprintf(buf, "0x%llx\n", \
		read_cme_sysreg64(dev, CME_SYSREG_ID(reg_name), dse_attr->base)); \
}

#define CMEREG_STORE_FUNC(reg_name) \
static ssize_t reg_name##_store( \
	struct device *dev, struct device_attribute __maybe_unused *attr, \
	const char *buf, size_t count) \
{ \
	struct dse_attr *dse_attr = TO_DSE_ATTRIBUTE(attr); \
	u64 input; \
	int ret; \
\
	ret = kstrtoull(buf, 0, &input); \
	if (ret != 0) { \
		dev_err(dev, "input must be u64.\n"); \
		return -EINVAL; \
	} \
\
	write_cme_sysreg64(dev, CME_SYSREG_ID(reg_name), dse_attr->base, input); \
	return count; \
}

#define MAKE_EXTREG64_RO(reg_name) \
EXTREG64_SHOW_FUNC(reg_name)

#define MAKE_EXTREG64_RW(reg_name) \
EXTREG64_SHOW_FUNC(reg_name); \
EXTREG64_STORE_FUNC(reg_name)

#define MAKE_CMEREG_RO(reg_name) \
CMEREG_SHOW_FUNC(reg_name)

#define MAKE_CMEREG_RW(reg_name) \
CMEREG_SHOW_FUNC(reg_name); \
CMEREG_STORE_FUNC(reg_name)

#define DSE_ATTR_RO(_reg_name) { \
	.base = 0, \
	.name_buf = #_reg_name, \
	.dev_attr = { \
		.attr = {.name = NULL, .mode = VERIFY_OCTAL_PERMISSIONS(MODE_RO) }, \
		.show	= _reg_name##_show, \
		.store	= NULL, \
	} \
}

#define DES_ATTR_RW(_reg_name) { \
	.base = 0, \
	.name_buf = #_reg_name, \
	.dev_attr = { \
		.attr = {.name = NULL, .mode = VERIFY_OCTAL_PERMISSIONS(MODE_RW) }, \
		.show	= _reg_name##_show, \
		.store	= _reg_name##_store, \
	} \
}

static u64 read_cme_sysreg64(struct device *dev, u32 id, u32 cme_id)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CME_REG_READ_SYSREG, id, cme_id, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		dev_err(dev, "Failed to read from cme sysreg id %u.\n", id);
		return 0;
	}
	return (u64)res.a1;
}

static void write_cme_sysreg64(struct device *dev, u32 id, u32 cme_id, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CME_REG_WRITE_SYSREG, id, cme_id, val, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		dev_err(dev, "Failed to write to cme sysreg id %u, val 0x%llx\n", id, val);
}

static u64 read_extreg64(struct device *dev, u32 offset)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_EXTREG, offset, 64, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		dev_err(dev, "Read extreg64 fail. Offset: 0x%x\n", offset);
		return -EINVAL;
	}
	return (u64)res.a1;
}

static int write_extreg64(struct device *dev, u32 offset, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_EXTREG, offset, 64, val, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		dev_err(dev, "Write extreg64 fail. Offset: 0x%x, val: 0x%llx\n", offset, val);
		return -EINVAL;
	}
	return 0;
}

MAKE_EXTREG64_RW(CLUSTERECTLR)
MAKE_EXTREG64_RO(CLUSTERPPMCR)
MAKE_EXTREG64_RW(CLUSTERMPMMCR)

static struct dse_attr cluster_attrs[] = {
	DES_ATTR_RW(CLUSTERECTLR),
	DSE_ATTR_RO(CLUSTERPPMCR),
	DES_ATTR_RW(CLUSTERMPMMCR),
};

MAKE_CMEREG_RO(CMEPPMCR)
MAKE_CMEREG_RW(CMEMPMMCR)
MAKE_CMEREG_RW(CMEMPMMTUNE)

static struct dse_attr cme_attrs[] = {
	DSE_ATTR_RO(CMEPPMCR),
	DES_ATTR_RW(CMEMPMMCR),
	DES_ATTR_RW(CMEMPMMTUNE),
};

static int add_group(struct device *dev, int type, u32 id, u32 base)
{
	struct dse_attr *dse_attr_src;
	struct dse_attr *dse_attr_copy;
	u32 len;
	int ret;

	switch (type) {
	case DEV_TYPE_CLUSTER:
		len = ARRAY_SIZE(cluster_attrs);
		dse_attr_src = cluster_attrs;
		break;
	case DEV_TYPE_CME:
		len = ARRAY_SIZE(cme_attrs);
		dse_attr_src = cme_attrs;
		break;
	default:
		dev_err(dev, "Invalid type: %u\n", type);
		return -EINVAL;
	}

	dse_attr_copy = devm_kzalloc(dev, len * sizeof(*dse_attr_src), GFP_KERNEL);
	if (!dse_attr_copy)
		return -ENOMEM;

	(void)memcpy(dse_attr_copy, dse_attr_src, len * sizeof(*dse_attr_src));
	for (u32 i = 0; i < len; i++) {
		u32 name_len = strnlen(dse_attr_copy[i].name_buf, MAX_BUF_LEN);
		u32 left = MAX_BUF_LEN - name_len;

		dse_attr_copy[i].base = base;
		(void)snprintf(dse_attr_copy[i].name_buf + name_len, left, "_%u", id);
		dse_attr_copy[i].dev_attr.attr.name = dse_attr_copy[i].name_buf;
		ret = sysfs_add_file_to_group(&dev->kobj,
			&(dse_attr_copy[i].dev_attr.attr), NULL);
		if (ret) {
			dev_err(dev, "Failed to add file: %d\n", ret);
			return ret;
		}
	}

	return 0;
}

int cluster_add_group(struct device *dev, u32 id, u32 base)
{
	return add_group(dev, DEV_TYPE_CLUSTER, id, base);
}

int cme_add_group(struct device *dev, u32 id, u32 base)
{
	return add_group(dev, DEV_TYPE_CME, id, base);
}
