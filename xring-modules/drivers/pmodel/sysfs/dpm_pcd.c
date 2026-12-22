// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <pmodel_sysfs.h>
#include <pmodel_priv.h>

struct dpm_pcd_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_pcd_dev *data, char *buf);
	ssize_t (*store)(struct pmodel_pcd_dev *data, const char *buf, size_t count);
};

#define to_dpm_pcd(pcd_kobj)			container_of(pcd_kobj, struct pmodel_pcd_dev, kobj)
#define to_dpm_pcd_attr(val)			container_of(val, struct dpm_pcd_attr, attr)

static struct attribute *dpm_pcd_attrs[] = {
	NULL,
};
ATTRIBUTE_GROUPS(dpm_pcd);


static ssize_t _dpm_pcd_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_pcd_dev *pcd = to_dpm_pcd(kobj);
	struct dpm_pcd_attr *pcd_attr = to_dpm_pcd_attr(attr);
	ssize_t ret = -EIO;

	if (pcd_attr->show)
		ret = pcd_attr->show(pcd, buf);

	return ret;
}

static ssize_t _dpm_pcd_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_pcd_dev *pcd = to_dpm_pcd(kobj);
	struct dpm_pcd_attr *pcd_attr = to_dpm_pcd_attr(attr);
	ssize_t ret = -EIO;

	if (pcd_attr->store)
		ret = pcd_attr->store(pcd, buf, count);

	return ret;
}

static const struct sysfs_ops dpm_pcd_sysfs_ops = {
	.show	= _dpm_pcd_show,
	.store	= _dpm_pcd_store,
};

static struct kobj_type dpm_pcd_ktype = {
	.sysfs_ops = &dpm_pcd_sysfs_ops,
	.default_groups = dpm_pcd_groups,
};

void __pmodel_sysfs_dpm_pcd_init(struct pmodel_pcd_dev *pcd)
{
	struct pmodel_dpm_dev *dpm = pcd->parent;
	struct device *dev = &dpm->dev;

	if (kobject_init_and_add(&pcd->kobj, &dpm_pcd_ktype, &dpm->pcd_kset->kobj, pcd->name))
		dev_err(dev, "failed to init sysfs for pcd %s\n", pcd->name);

	__pmodel_sysfs_dpm_pcd_sub_init(pcd);
}

void __pmodel_sysfs_dpm_pcd_exit(struct pmodel_pcd_dev *pcd)
{
	__pmodel_sysfs_dpm_pcd_sub_exit(pcd);

	kobject_del(&pcd->kobj);
}
