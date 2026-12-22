// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <pmodel_sysfs.h>
#include <pmodel_priv.h>

struct dpm_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_dpm_dev *data, char *buf);
	ssize_t (*store)(struct pmodel_dpm_dev *data, const char *buf, size_t count);
};

#define to_dpm(val)				container_of(val, struct pmodel_dpm_dev, kobj)
#define to_dpm_attr(val)			container_of(val, struct dpm_attr, attr)

static struct attribute *dpm_attrs[] = {
	NULL,
};
ATTRIBUTE_GROUPS(dpm);

static ssize_t _dpm_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_dpm_dev *dpm = to_dpm(kobj);
	struct dpm_attr *dpm_attr = to_dpm_attr(attr);
	ssize_t ret = -EIO;

	if (dpm_attr->show)
		ret = dpm_attr->show(dpm, buf);

	return ret;
}

static ssize_t _dpm_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_dpm_dev *dpm = to_dpm(kobj);
	struct dpm_attr *dpm_attr = to_dpm_attr(attr);
	ssize_t ret = -EIO;

	if (dpm_attr->show)
		ret = dpm_attr->store(dpm, buf, count);

	return ret;
}

static const struct sysfs_ops dpm_sysfs_ops = {
	.show	= _dpm_show,
	.store	= _dpm_store,
};

static struct kobj_type dpm_ktype = {
	.sysfs_ops = &dpm_sysfs_ops,
	.default_groups = dpm_groups,
};

static void __dpm_release(struct device *dev)
{

}

void pmodel_dpm_sysfs_create(struct pmodel_dpm_dev *dpm)
{
	int i;
	struct device *dev = &dpm->dev;
	struct pmodel_data *pmodel = dpm->pmodel;

	dev_set_name(dev, dpm->name);
	dev->class = pmodel->class;
	dev->parent = pmodel->plat_dev;
	dev->release = __dpm_release;
	if (device_register(dev)) {
		pr_err("failed to register dpm device %s\n", dpm->name);
		return;
	}

	if (kobject_init_and_add(&dpm->kobj, &dpm_ktype, &dpm->dev.kobj, "dpm-wrap"))
		dev_err(dev, "%s failed to init sysfs\n", dpm->name);

	dpm->dpm_kset = kset_create_and_add("dpms", NULL, &dpm->dev.kobj);
	if (!dpm->dpm_kset)
		pr_err("%s failed to create dpm kset\n", dpm->name);
	for (i = 0; i < dpm->chan_num; i++) {
		if (dpm->chan_ids[i] != INVALID_DPM_CH)
			__pmodel_sysfs_dpm_per_ch_init(&pmodel->pmhub.chans[dpm->chan_ids[i]]);
	}

	if (dpm->pcd_num <= 0)
		return;

#ifdef CONFIG_XRING_PMODEL_DEBUG
	dpm->pcd_kset = kset_create_and_add("pcds", NULL, &dpm->dev.kobj);
	for (i = 0; i < dpm->pcd_num; i++)
		__pmodel_sysfs_dpm_pcd_init(&dpm->pcd_devs[i]);
#endif
}

void  pmodel_dpm_sysfs_destroy(struct pmodel_dpm_dev *dpm)
{
	struct device *dev = &dpm->dev;
#ifdef CONFIG_XRING_PMODEL_DEBUG
	int i;

	if (dpm->pcd_num > 0) {
		for (i = 0; i < dpm->pcd_num; i++)
			__pmodel_sysfs_dpm_pcd_exit(&dpm->pcd_devs[i]);
		kset_unregister(dpm->pcd_kset);
	}
#endif
	kset_unregister(dpm->dpm_kset);
	kobject_del(&dpm->kobj);
	device_unregister(dev);
}

static void ddr_dpm_release(struct device *dev)
{

}

void pmodel_ddr_dpm_sysfs_create(struct pmodel_dpm_dev *dpm)
{
	struct device *dev = &dpm->dev;
	struct pmodel_data *pmodel = dpm->pmodel;

	dev_set_name(dev, dpm->name);
	dev->class = pmodel->class;
	dev->parent = pmodel->plat_dev;
	dev->release = ddr_dpm_release;
	if (device_register(dev)) {
		pr_err("failed to register dpm device %s\n", dpm->name);
		return;
	}

	if (kobject_init_and_add(&dpm->kobj, &dpm_ktype, &dpm->dev.kobj, "dpm-wrap"))
		dev_err(dev, "%s failed to init sysfs\n", dpm->name);
}

void pmodel_ddr_dpm_sysfs_destroy(struct pmodel_dpm_dev *dpm)
{
	struct device *dev = &dpm->dev;

	kobject_del(&dpm->kobj);
	device_unregister(dev);
}
