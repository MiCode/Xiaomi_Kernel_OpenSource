// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <pmodel_sysfs.h>
#include <pmodel_priv.h>

struct pmodel_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_ctrl_device *pmodel, char *buf);
	ssize_t (*store)(struct pmodel_ctrl_device *pmodel, const char *buf, size_t count);
};

#define to_pmodel_ctrl(val)			container_of(val, struct pmodel_ctrl_device, state_kobj)
#define to_pmodel_attr(val)			container_of(val, struct pmodel_attr, attr)

#ifdef CONFIG_XRING_PMODEL_DEBUG
static struct attribute *pmodel_attrs[] = {
	NULL,
};
ATTRIBUTE_GROUPS(pmodel);

static ssize_t _pmodel_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_ctrl_device *pmodel = to_pmodel_ctrl(kobj);
	struct pmodel_attr *pmodel_attr = to_pmodel_attr(attr);
	ssize_t ret = -EIO;

	if (pmodel_attr->show)
		ret = pmodel_attr->show(pmodel, buf);

	return ret;
}

static ssize_t _pmodel_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_ctrl_device *pmodel = to_pmodel_ctrl(kobj);
	struct pmodel_attr *pmodel_attr = to_pmodel_attr(attr);
	ssize_t ret = -EIO;

	if (pmodel_attr->show)
		ret = pmodel_attr->store(pmodel, buf, count);

	return ret;
}

static const struct sysfs_ops pmodel_sysfs_ops = {
	.show	= _pmodel_show,
	.store	= _pmodel_store,
};

static struct kobj_type pmodel_ktype = {
	.sysfs_ops = &pmodel_sysfs_ops,
	.default_groups = pmodel_groups,
};
#endif

int pmodel_setup_sysfs(struct pmodel_data *data)
{
	int i;

#ifdef CONFIG_XRING_PMODEL_DEBUG
	struct pmodel_ctrl_device *ctrl_dev = &data->pmodel_ctrl;

	if (kobject_init_and_add(&ctrl_dev->state_kobj, &pmodel_ktype, &ctrl_dev->dev.kobj, "pmodel_state")) {
		dev_err(data->plat_dev, "failed to init sysfs\n");
		return -EINVAL;
	}
#endif

	/* dpm sysfs */
	for (i = 0; i < data->dpm_num; i++) {
		if (strcmp(data->dpm_devices[i].name, "ddr-dpm") == 0)
			pmodel_ddr_dpm_sysfs_create(&data->dpm_devices[i]);
		else
			pmodel_dpm_sysfs_create(&data->dpm_devices[i]);
	}

	return 0;
}

int pmodel_destory_sysfs(struct pmodel_data *data)
{
	int i;

	for (i = 0; i < data->dpm_num; i++) {
		if (strcmp(data->dpm_devices[i].name, "ddr-dpm") == 0)
			pmodel_ddr_dpm_sysfs_destroy(&data->dpm_devices[i]);
		else
			pmodel_dpm_sysfs_destroy(&data->dpm_devices[i]);
	}

#ifdef CONFIG_XRING_PMODEL_DEBUG
	kobject_del(&data->pmodel_ctrl.state_kobj);
#endif
	return 0;
}
