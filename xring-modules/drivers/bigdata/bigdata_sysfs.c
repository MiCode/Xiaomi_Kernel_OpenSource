// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <bigdata_priv.h>
#include <bigdata_rpc.h>

/* Custom attribute structures following the reference pattern */
struct bigdata_attr {
	struct attribute attr;
	ssize_t (*show)(struct kobject *kobj, char *buf);
	ssize_t (*store)(struct kobject *kobj, const char *buf, size_t count);
};

/* Device release function */
static void bigdata_dev_release(struct device *dev)
{
	struct bigdata_dev *bigdata_dev = container_of(dev, struct bigdata_dev, dev);

	/* Cleanup resources */
	if (bigdata_dev->rpc_dev.vmng)
		vote_mng_put(dev, bigdata_dev->rpc_dev.vmng);

	/* Device release function to prevent warnings */
	dev_info(dev, "bigdata device released\n");
}

/* Common show function for volt time attributes */
static ssize_t volt_time_show_common(struct bigdata_dev *dev, char *buf,
					uint8_t var_type, uint8_t sub_type,
					uint8_t volt_id)
{
	int ret;
	uint64_t time_value;

	ret = bigdata_rpc_get_volt_time(dev, var_type, sub_type, volt_id, &time_value);
	if (ret)
		return sprintf(buf, "ERR %d\n", ret);

	return sprintf(buf, "%llu\n", time_value);
}

/*
 * Voltage descriptor: defines the parameters for each volt attribute.
 * Used by VOLT_ATTR macro to generate show functions.
 */
struct volt_desc {
	const char *name;
	uint8_t var_type;
	uint8_t sub_type;
	uint8_t volt_id;
};

static struct volt_desc lpis_volts[] = {
	{ "volt0", DVFS_LPIS_VOLT_TIME, LPIS_VOTER_LPCTRL, LPIS_VOLT_600MV },
	{ "volt1", DVFS_LPIS_VOLT_TIME, LPIS_VOTER_LPCTRL, LPIS_VOLT_750MV },
	{ "volt2", DVFS_LPIS_VOLT_TIME, LPIS_VOTER_LPCTRL, LPIS_VOLT_800MV },
};

static struct volt_desc sensorhub_volts[] = {
	{ "volt0", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_SENSORHUB, LPIS_VOLT_600MV },
	{ "volt1", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_SENSORHUB, LPIS_VOLT_750MV },
	{ "volt2", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_SENSORHUB, LPIS_VOLT_800MV },
};

static struct volt_desc adsp_volts[] = {
	{ "volt0", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_AUDIO, LPIS_VOLT_600MV },
	{ "volt1", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_AUDIO, LPIS_VOLT_750MV },
	{ "volt2", DVFS_LPIS_SUB_VOLT_TIME, LPIS_VOTER_AUDIO, LPIS_VOLT_800MV },
};

static struct volt_desc peri_volts[] = {
	{ "volt0", DVFS_PERI_VOLT_TIME, DVS_PERI_SOFT_MAX_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_VOLT_TIME, DVS_PERI_SOFT_MAX_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_VOLT_TIME, DVS_PERI_SOFT_MAX_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_VOLT_TIME, DVS_PERI_SOFT_MAX_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_VOLT_TIME, DVS_PERI_SOFT_MAX_CH, PERI_VOLT_800MV },
};

static struct volt_desc mainbus_volts[] = {
	{ "volt0", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_LPCTRL_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_LPCTRL_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_LPCTRL_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_LPCTRL_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_LPCTRL_CH, PERI_VOLT_800MV },
};

static struct volt_desc isp_volts[] = {
	{ "volt0", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_ISP_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_ISP_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_ISP_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_ISP_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_ISP_CH, PERI_VOLT_800MV },
};

static struct volt_desc venc_volts[] = {
	{ "volt0", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VENC_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VENC_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VENC_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VENC_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VENC_CH, PERI_VOLT_800MV },
};

static struct volt_desc vdec_volts[] = {
	{ "volt0", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VDEC_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VDEC_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VDEC_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VDEC_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_VDEC_CH, PERI_VOLT_800MV },
};

static struct volt_desc dpu_volts[] = {
	{ "volt0", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_DPU_CH, PERI_VOLT_550MV },
	{ "volt1", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_DPU_CH, PERI_VOLT_600MV },
	{ "volt2", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_DPU_CH, PERI_VOLT_700_1MV },
	{ "volt3", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_DPU_CH, PERI_VOLT_700_2MV },
	{ "volt4", DVFS_PERI_SUB_VOLT_TIME, DVS_PERI_SOFT_DPU_CH, PERI_VOLT_800MV },
};

/*
 * Generate a show function + bigdata_attr + attribute pointer for a voltage entry.
 * The show function uses container_of(kobj, struct bigdata_dev, dev.kobj)
 * because the kobject passed by sysfs_ops is &dev->dev.kobj.
 * _name must be a string literal for compile-time initialization.
 */
#define VOLT_ATTR(_prefix, _name, _volts, _idx)					\
	static ssize_t _prefix##_volt##_idx##_show(struct kobject *kobj,	\
						   char *buf)			\
	{									\
		struct bigdata_dev *bdev = container_of(kobj,			\
							 struct bigdata_dev,	\
							 dev.kobj);		\
		struct volt_desc *d = &(_volts)[_idx];				\
		return volt_time_show_common(bdev, buf, d->var_type,		\
					     d->sub_type, d->volt_id);		\
	}									\
	static struct bigdata_attr _prefix##_attr_volt##_idx = {		\
		.attr = { .name = _name, .mode = 0444 },			\
		.show = _prefix##_volt##_idx##_show,				\
	}

/* time_reset show/store (debug only) */
#ifdef CONFIG_XRING_BIGDATA_DEBUG
static ssize_t time_reset_show(struct kobject *kobj, char *buf)
{
	return sprintf(buf, "Enter 1 to reset time\n");
}

static ssize_t time_reset_store(struct kobject *kobj, const char *buf, size_t count)
{
	struct bigdata_dev *bdev = container_of(kobj, struct bigdata_dev,
						  dev.kobj);
	int ret;

	ret = bigdata_rpc_reset_time(bdev);
	if (ret)
		return ret;

	return count;
}

static struct bigdata_attr reset_attr_time_reset = {
	.attr = { .name = "time_reset", .mode = 0644 },
	.show = time_reset_show,
	.store = time_reset_store,
};
#endif

/*
 * Generic sysfs show/store callbacks.
 * kobj is &dev->XXX_kobj for the subdirectory.
 * container_of(kobj, struct bigdata_dev, XXX_kobj) recovers the
 * correct bigdata_dev, then &dev->dev.kobj is passed to a->show/store.
 */
#define BIGDATA_SHOW(_name)							\
	static ssize_t _bigdata_##_name##_show(struct kobject *kobj,		\
								struct attribute *attr,		\
								char *buf)			\
	{									\
		struct bigdata_dev *dev = container_of(kobj,			\
							struct bigdata_dev,	\
							_name##_kobj);		\
		struct bigdata_attr *a = container_of(attr,			\
							struct bigdata_attr,	\
							attr);			\
		ssize_t ret = -EIO;						\
		if (a->show)							\
			ret = a->show(&dev->dev.kobj, buf);			\
		return ret;							\
	}

#define BIGDATA_STORE(_name)							\
	static ssize_t _bigdata_##_name##_store(struct kobject *kobj,		\
						struct attribute *attr,		\
						const char *buf,		\
						size_t count)			\
	{									\
		struct bigdata_dev *dev = container_of(kobj,			\
							struct bigdata_dev,	\
							_name##_kobj);		\
		struct bigdata_attr *a = container_of(attr,			\
							struct bigdata_attr,	\
							attr);			\
		ssize_t ret = -EIO;						\
		if (a->store)							\
			ret = a->store(&dev->dev.kobj, buf, count);		\
		return ret;							\
	}

/* sysfs_ops + kobj_type for read-only kobject */
#define BIGDATA_KTYPE_RO(_name)							\
	BIGDATA_SHOW(_name)							\
	static const struct sysfs_ops _name##_sysfs_ops = {			\
		.show = _bigdata_##_name##_show,				\
	};									\
	static struct kobj_type _name##_ktype = {				\
		.sysfs_ops = &_name##_sysfs_ops,				\
		.default_groups = _name##_groups,				\
	}

/* sysfs_ops + kobj_type for read-write kobject */
#define BIGDATA_KTYPE_RW(_name)							\
	BIGDATA_SHOW(_name)							\
	BIGDATA_STORE(_name)							\
	static const struct sysfs_ops _name##_sysfs_ops = {			\
		.show = _bigdata_##_name##_show,				\
		.store = _bigdata_##_name##_store,				\
	};									\
	static struct kobj_type _name##_ktype = {				\
		.sysfs_ops = &_name##_sysfs_ops,				\
		.default_groups = _name##_groups,				\
	}

/* Generate voltage attributes */
VOLT_ATTR(lpis, "volt0", lpis_volts, 0);
VOLT_ATTR(lpis, "volt1", lpis_volts, 1);
VOLT_ATTR(lpis, "volt2", lpis_volts, 2);

VOLT_ATTR(sensorhub, "volt0", sensorhub_volts, 0);
VOLT_ATTR(sensorhub, "volt1", sensorhub_volts, 1);
VOLT_ATTR(sensorhub, "volt2", sensorhub_volts, 2);

VOLT_ATTR(adsp, "volt0", adsp_volts, 0);
VOLT_ATTR(adsp, "volt1", adsp_volts, 1);
VOLT_ATTR(adsp, "volt2", adsp_volts, 2);

VOLT_ATTR(peri, "volt0", peri_volts, 0);
VOLT_ATTR(peri, "volt1", peri_volts, 1);
VOLT_ATTR(peri, "volt2", peri_volts, 2);
VOLT_ATTR(peri, "volt3", peri_volts, 3);
VOLT_ATTR(peri, "volt4", peri_volts, 4);

VOLT_ATTR(mainbus, "volt0", mainbus_volts, 0);
VOLT_ATTR(mainbus, "volt1", mainbus_volts, 1);
VOLT_ATTR(mainbus, "volt2", mainbus_volts, 2);
VOLT_ATTR(mainbus, "volt3", mainbus_volts, 3);
VOLT_ATTR(mainbus, "volt4", mainbus_volts, 4);

VOLT_ATTR(isp, "volt0", isp_volts, 0);
VOLT_ATTR(isp, "volt1", isp_volts, 1);
VOLT_ATTR(isp, "volt2", isp_volts, 2);
VOLT_ATTR(isp, "volt3", isp_volts, 3);
VOLT_ATTR(isp, "volt4", isp_volts, 4);

VOLT_ATTR(venc, "volt0", venc_volts, 0);
VOLT_ATTR(venc, "volt1", venc_volts, 1);
VOLT_ATTR(venc, "volt2", venc_volts, 2);
VOLT_ATTR(venc, "volt3", venc_volts, 3);
VOLT_ATTR(venc, "volt4", venc_volts, 4);

VOLT_ATTR(vdec, "volt0", vdec_volts, 0);
VOLT_ATTR(vdec, "volt1", vdec_volts, 1);
VOLT_ATTR(vdec, "volt2", vdec_volts, 2);
VOLT_ATTR(vdec, "volt3", vdec_volts, 3);
VOLT_ATTR(vdec, "volt4", vdec_volts, 4);

VOLT_ATTR(dpu, "volt0", dpu_volts, 0);
VOLT_ATTR(dpu, "volt1", dpu_volts, 1);
VOLT_ATTR(dpu, "volt2", dpu_volts, 2);
VOLT_ATTR(dpu, "volt3", dpu_volts, 3);
VOLT_ATTR(dpu, "volt4", dpu_volts, 4);

/* Attribute arrays */
static struct attribute *lpis_attrs[] = {
	&lpis_attr_volt0.attr, &lpis_attr_volt1.attr, &lpis_attr_volt2.attr, NULL,
};
ATTRIBUTE_GROUPS(lpis);

static struct attribute *sensorhub_attrs[] = {
	&sensorhub_attr_volt0.attr, &sensorhub_attr_volt1.attr,
	&sensorhub_attr_volt2.attr, NULL,
};
ATTRIBUTE_GROUPS(sensorhub);

static struct attribute *adsp_attrs[] = {
	&adsp_attr_volt0.attr, &adsp_attr_volt1.attr, &adsp_attr_volt2.attr, NULL,
};
ATTRIBUTE_GROUPS(adsp);

static struct attribute *peri_attrs[] = {
	&peri_attr_volt0.attr, &peri_attr_volt1.attr, &peri_attr_volt2.attr,
	&peri_attr_volt3.attr, &peri_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(peri);

static struct attribute *mainbus_attrs[] = {
	&mainbus_attr_volt0.attr, &mainbus_attr_volt1.attr,
	&mainbus_attr_volt2.attr, &mainbus_attr_volt3.attr,
	&mainbus_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(mainbus);

static struct attribute *isp_attrs[] = {
	&isp_attr_volt0.attr, &isp_attr_volt1.attr, &isp_attr_volt2.attr,
	&isp_attr_volt3.attr, &isp_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(isp);

static struct attribute *venc_attrs[] = {
	&venc_attr_volt0.attr, &venc_attr_volt1.attr, &venc_attr_volt2.attr,
	&venc_attr_volt3.attr, &venc_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(venc);

static struct attribute *vdec_attrs[] = {
	&vdec_attr_volt0.attr, &vdec_attr_volt1.attr, &vdec_attr_volt2.attr,
	&vdec_attr_volt3.attr, &vdec_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(vdec);

static struct attribute *dpu_attrs[] = {
	&dpu_attr_volt0.attr, &dpu_attr_volt1.attr, &dpu_attr_volt2.attr,
	&dpu_attr_volt3.attr, &dpu_attr_volt4.attr, NULL,
};
ATTRIBUTE_GROUPS(dpu);

static struct attribute *lpis_time_attrs[] = { NULL };
ATTRIBUTE_GROUPS(lpis_time);

static struct attribute *peri_time_attrs[] = { NULL };
ATTRIBUTE_GROUPS(peri_time);

#ifdef CONFIG_XRING_BIGDATA_DEBUG
static struct attribute *data_reset_attrs[] = {
	&reset_attr_time_reset.attr, NULL,
};
ATTRIBUTE_GROUPS(data_reset);
#endif

/* kobj_types */
BIGDATA_KTYPE_RO(lpis);
BIGDATA_KTYPE_RO(sensorhub);
BIGDATA_KTYPE_RO(adsp);
BIGDATA_KTYPE_RO(peri);
BIGDATA_KTYPE_RO(mainbus);
BIGDATA_KTYPE_RO(isp);
BIGDATA_KTYPE_RO(venc);
BIGDATA_KTYPE_RO(vdec);
BIGDATA_KTYPE_RO(dpu);
#ifdef CONFIG_XRING_BIGDATA_DEBUG
BIGDATA_KTYPE_RW(data_reset);
#endif

static struct kobj_type lpis_time_ktype = {
	.default_groups = lpis_time_groups,
};

static struct kobj_type peri_time_ktype = {
	.default_groups = peri_time_groups,
};

/* Helper for kobject creation */
static int bigdata_kobj_add(struct bigdata_dev *dev, struct kobject *kobj,
				struct kobj_type *ktype, struct kobject *parent,
				const char *name)
{
	int ret;

	kobject_init(kobj, ktype);
	ret = kobject_add(kobj, parent, "%s", name);
	if (ret) {
		dev_err(&dev->dev, "failed to add %s kobject: %d\n", name, ret);
		kobject_put(kobj);
		return ret;
	}

	return 0;
}

int bigdata_setup_sysfs(struct bigdata_dev *data)
{
	int ret;

	data->class = class_create("xr_bigdata");
	if (IS_ERR(data->class)) {
		dev_err(&data->dev, "failed to create class\n");
		return PTR_ERR(data->class);
	}

	dev_set_name(&data->dev, "bigdata");
	data->dev.class = data->class;
	data->dev.release = bigdata_dev_release;
	ret = device_register(&data->dev);
	if (ret) {
		dev_err(&data->dev, "failed to register device: %d\n", ret);
		goto err_class;
	}

	/* lpis_time and children */
	ret = bigdata_kobj_add(data, &data->lpis_time_kobj, &lpis_time_ktype,
					&data->dev.kobj, "lpis_time");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->lpis_kobj, &lpis_ktype,
					&data->lpis_time_kobj, "lpis");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->sensorhub_kobj, &sensorhub_ktype,
					&data->lpis_time_kobj, "sensorhub");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->adsp_kobj, &adsp_ktype,
					&data->lpis_time_kobj, "adsp");
	if (ret)
		return ret;

	/* peri_time and children */
	ret = bigdata_kobj_add(data, &data->peri_time_kobj, &peri_time_ktype,
					&data->dev.kobj, "peri_time");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->peri_kobj, &peri_ktype,
					&data->peri_time_kobj, "peri");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->mainbus_kobj, &mainbus_ktype,
					&data->peri_time_kobj, "mainbus");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->isp_kobj, &isp_ktype,
					&data->peri_time_kobj, "isp");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->venc_kobj, &venc_ktype,
					&data->peri_time_kobj, "venc");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->vdec_kobj, &vdec_ktype,
					&data->peri_time_kobj, "vdec");
	if (ret)
		return ret;

	ret = bigdata_kobj_add(data, &data->dpu_kobj, &dpu_ktype,
					&data->peri_time_kobj, "dpu");
	if (ret)
		return ret;

	/* data_reset (debug only) */
#ifdef CONFIG_XRING_BIGDATA_DEBUG
	ret = bigdata_kobj_add(data, &data->data_reset_kobj, &data_reset_ktype,
					&data->dev.kobj, "data_reset");
	if (ret)
		return ret;
#endif

	return 0;

err_class:
	class_destroy(data->class);
	return ret;
}

void bigdata_destroy_sysfs(struct bigdata_dev *dev)
{
	/* Destroy data_reset kobject (debug only) */
#ifdef CONFIG_XRING_BIGDATA_DEBUG
	kobject_del(&dev->data_reset_kobj);
#endif

	/* Destroy peri_time subdirectories */
	kobject_del(&dev->dpu_kobj);
	kobject_del(&dev->vdec_kobj);
	kobject_del(&dev->venc_kobj);
	kobject_del(&dev->isp_kobj);
	kobject_del(&dev->mainbus_kobj);
	kobject_del(&dev->peri_kobj);

	/* Destroy peri_time kobject */
	kobject_del(&dev->peri_time_kobj);

	/* Destroy lpis_time subdirectories */
	kobject_del(&dev->adsp_kobj);
	kobject_del(&dev->sensorhub_kobj);
	kobject_del(&dev->lpis_kobj);

	/* Destroy lpis_time kobject */
	kobject_del(&dev->lpis_time_kobj);

	/* Unregister device */
	device_unregister(&dev->dev);

	if (dev->class) {
		class_destroy(dev->class);
		dev->class = NULL;
	}
}
