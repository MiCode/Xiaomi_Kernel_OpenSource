// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "log", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "log", __func__, __LINE__

#include <linux/sysfs.h>
#include <linux/debugfs.h>
#include <linux/kobject.h>
#include <linux/kstrtox.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_log.h"
#include "xrisp_edr_common.h"

static struct xrisp_log_data xrisp_log_priv = {
#if IS_ENABLED(CONFIG_XRING_DEBUG)
	.log_level = XRISP_LOG_DEBUG,
#else
	.log_level = XRISP_LOG_FORCE,
#endif
};

static int cam_log_set_level(int level)
{
	xrisp_log_priv.log_level = level;
	XRISP_PR_INFO("set xrisp log level = %d", xrisp_log_priv.log_level);
	return xrisp_log_priv.log_level;
}

int cam_log_get_level(void)
{
	return xrisp_log_priv.log_level;
}
EXPORT_SYMBOL_GPL(cam_log_get_level);

static ssize_t xrisp_log_level_show(struct kobject *kobj,
					struct kobj_attribute *attr, char *buf)
{
	ssize_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d\n", xrisp_log_priv.log_level);
	return len;
}

static ssize_t xrisp_log_level_store(struct kobject *kobj,
					struct kobj_attribute *attr, const
					char *buf, size_t count)
{
	if (kstrtos32(buf, 0, &xrisp_log_priv.log_level)) {
		XRISP_PR_ERROR("inherit enable store: parse enable failed");
		return -EINVAL;
	}
	XRISP_PR_INFO("write data %d", xrisp_log_priv.log_level);
	cam_log_set_level(xrisp_log_priv.log_level);

	return count;
}

static struct kobj_attribute log_level_attr = __ATTR_RW(xrisp_log_level);

static struct attribute *xrisp_log_attrs[] = {
	&log_level_attr.attr,
	NULL,
};

static const struct attribute_group xrisp_log_attr_group = {
	.attrs = xrisp_log_attrs,
};

struct kobject *xrisp_get_isp_kobj(void)
{
	if (xrisp_log_priv.sysfs_root) {
		kobject_get(xrisp_log_priv.sysfs_root);
		return xrisp_log_priv.sysfs_root;
	}

	return NULL;
}
EXPORT_SYMBOL_GPL(xrisp_get_isp_kobj);

void xrisp_put_isp_kobj(void)
{
	if (xrisp_log_priv.sysfs_root)
		kobject_put(xrisp_log_priv.sysfs_root);
}
EXPORT_SYMBOL_GPL(xrisp_put_isp_kobj);

struct dentry *xrisp_debugfs_get_root(void)
{
	return xrisp_log_priv.debugfs_root;
}
EXPORT_SYMBOL_GPL(xrisp_debugfs_get_root);

int xrisp_log_init(void)
{
	int ret = 0;

	xrisp_log_priv.sysfs_root = kobject_create_and_add("xrisp", kernel_kobj);
	if (!xrisp_log_priv.sysfs_root) {
		XRISP_PR_ERROR("xrisp sysfs create fail");
		return -ENOMEM;
	}

	ret = sysfs_create_group(xrisp_log_priv.sysfs_root, &xrisp_log_attr_group);
	if (ret) {
		XRISP_PR_ERROR("xrisp create log level sysfs fail ret:%d", ret);
		goto free_sysfs_root;
	}

	xrisp_log_priv.debugfs_root = debugfs_create_dir("xr-isp", NULL);
	if (IS_ERR_OR_NULL(xrisp_log_priv.debugfs_root)) {
		XRISP_PR_INFO("xrisp create debugfs ret:%ld",
			PTR_ERR(xrisp_log_priv.debugfs_root));
		xrisp_log_priv.debugfs_root = NULL;
	}
	edr_register_get_log_level(&cam_log_get_level);
	XRISP_PR_DEBUG("%s, create attribute success", __func__);

	return 0;

free_sysfs_root:
	kobject_put(xrisp_log_priv.sysfs_root);
	xrisp_log_priv.sysfs_root = NULL;
	return ret;
}

void xrisp_log_exit(void)
{
	if (xrisp_log_priv.sysfs_root) {
		sysfs_remove_group(xrisp_log_priv.sysfs_root, &xrisp_log_attr_group);
		xrisp_put_isp_kobj();
		xrisp_log_priv.sysfs_root = NULL;
	}

	debugfs_remove(xrisp_log_priv.debugfs_root);
	xrisp_log_priv.debugfs_root = NULL;
}
