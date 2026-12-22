// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "mpam_user_interface.h"
#include "mpam_partid_map_mgr.h"
#include "enhance/enhance.h"
#include <linux/cpu.h>

#define TAG "xring-mpam-interface: "

#define MPAM_PARTID_NAME_LENGTH 10
#define MODE_RO 0440
#define MODE_RW 0640

static struct kobject *mpam_kobj;

static ssize_t mpam_partid_map_cpu_store(struct kobject *kobj,
					 struct kobj_attribute *attr, const char *buf,
					 size_t count)
{
	int cpu_id = 0;
	u16 partid = 0;
	int ret = 0;

	ret = sscanf_s(buf, "%d %u", &cpu_id, &partid);
	if (ret != 2) {
		pr_err(TAG "cpu partid input error, ret = %d\n", ret);
		return -EINVAL;
	}

	mpam_set_cpu_partid(cpu_id, partid);

	return count;
}

static ssize_t mpam_partid_map_cgroup_store(struct kobject *kobj,
					    struct kobj_attribute *attr,
					    const char *buf, size_t count)
{
	u16 partid = 0;
	char str[MPAM_STRING_MAX] = { 0 };
	int ret = 0;
	int cgroup_id = 0;

	ret = sscanf_s(buf, "%s %u", str, ARRAY_SIZE(str), &partid);
	if (ret != 2) {
		pr_err(TAG "cgroup partid input error, ret = %d\n", ret);
		return -EINVAL;
	}

	ret = mpam_get_cgroup_subsys_id(str, &cgroup_id);
	if (ret) {
		pr_err(TAG "get cgroup subsys id error, errcode = %d\n", ret);
		return ret;
	}

	if (cgroup_id > 0) {
		mpam_set_cgroup_partid(cgroup_id, partid);
	} else {
		pr_err(TAG "path = %s, cgroup id = %d is not valid\n", str,
		       cgroup_id);
		return -EINVAL;
	}

	return count;
}

static ssize_t mpam_partid_map_task_store(struct kobject *kobj,
					  struct kobj_attribute *attr, const char *buf,
					  size_t count)
{
	int pid = 0;
	u16 partid = 0;
	int ret = 0;

	ret = sscanf_s(buf, "%d %u", &pid, &partid);
	if (ret != 2) {
		pr_err(TAG "task partid input error, ret = %d\n", ret);
		return -EINVAL;
	}

	ret = mpam_set_task_partid(pid, partid);
	if (ret) {
		pr_err(TAG "set task partid error, errorcode=%d\n", ret);
		return ret;
	}
	return count;
}

static ssize_t mpam_enable_store(struct kobject *kobj, struct kobj_attribute *attr,
				 const char *buf, size_t count)
{
	int err = 0;
	int enable = 0;

	err = kstrtoint(buf, 0, &enable);
	if (err) {
		pr_err(TAG "set enable error, input=%s, errorcode=%d\n", buf,
		       err);
		return err;
	}

	err = mpam_set_cpu_enable(enable);
	if (err)
		return err;
	else
		return count;
}

static ssize_t mpam_enable_show(struct kobject *kobj, struct kobj_attribute *attr,
			 char *buf)
{
	int ret = 0;

	ret = mpam_get_cpu_enable_status();
	return sprintf_s(buf, PAGE_SIZE, "%d\n", ret);
}

#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
static ssize_t mpam_partid_map_dump_show(struct kobject *kobj,
				  struct kobj_attribute *attr, char *buf)
{
	return mpam_map_mgr_dump(buf, PAGE_SIZE);
}

static ssize_t mpam_task_partid_dump_show(struct kobject *kobj,
				   struct kobj_attribute *attr, char *buf)
{
	return mpam_map_mgr_task_dump(buf, PAGE_SIZE);
}
#endif

static ssize_t mpam_partid_max_show(struct kobject *kobj, struct kobj_attribute *attr,
			     char *buf)
{
	return sprintf_s(buf, PAGE_SIZE - 1, "%u\n", mpam_get_max_partid());
}

static ssize_t mpam_partid_select_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	u16 partid = 0;
	int ret;
	struct mpam_msc *msc = NULL;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);

	ret = mpam_get_partid_sel(msc, &partid);
	if (ret)
		return ret;

	return sprintf_s(buf, PAGE_SIZE - 1, "%u\n", partid);
}

static ssize_t mpam_partid_select_store(struct device *dev,
				 struct device_attribute *attr, const char *buf,
				 size_t count)
{
	u16 reg = 0;
	int err = 0;
	struct mpam_msc *msc = NULL;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);

	err = kstrtou16(buf, 0, &reg);
	if (err) {
		dev_err(dev, "partid Input err, errcode = %d\n", err);
		return err;
	}

	err = mpam_set_partid_sel(msc, reg);
	if (err)
		return err;

	return count;
}

static ssize_t mpam_cpbm_show(struct device *dev, struct device_attribute *attr,
		       char *buf)
{
	struct mpam_msc *msc = NULL;
	u32 reg = 0;
	int ret = 0;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);
	ret = mpam_get_cpor_part_config(msc, &reg);
	if (ret)
		return ret;

	return sprintf_s(buf, PAGE_SIZE - 1, "0x%x\n", reg);
}

static ssize_t mpam_cpbm_store(struct device *dev, struct device_attribute *attr,
			const char *buf, size_t count)
{
	int ret = 0;
	u32 reg = 0;
	struct mpam_msc *msc = NULL;

	ret = kstrtouint(buf, 0, &reg);
	if (ret) {
		dev_err(dev, "cpbm input error %s, errorcode=%d\n", buf, ret);
		return ret;
	}

	msc = (struct mpam_msc *)dev_get_drvdata(dev);
	ret = mpam_set_cpor_part_config(msc, reg);
	if (ret)
		return ret;

	return count;
}

static ssize_t mpam_mbw_prop_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	int ret = 0;
	u32 reg = 0;
	struct mpam_msc *msc = NULL;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);

	ret = mpam_get_mbw_part_config(msc, &reg);
	if (ret)
		return ret;

	return sprintf_s(buf, PAGE_SIZE - 1, "0x%x\n", reg);
}

static ssize_t mpam_mbw_prop_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	int ret = 0;
	u32 reg = 0;
	struct mpam_msc *msc = NULL;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);
	ret = kstrtouint(buf, 0, &reg);
	if (ret) {
		dev_err(dev, "set mbw prop input %s error, errorcode=%d\n", buf,
			ret);
		return ret;
	}

	ret = mpam_set_mbw_part_config(msc, reg);
	if (ret)
		return ret;

	return count;
}

static ssize_t mpam_msc_lock_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	struct mpam_msc *msc = NULL;
	int lock_status = 0;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);
	lock_status = mpam_get_msc_lock(msc);

	if (lock_status < 0)
		dev_err(dev, "get lock status error, errorcode = %d\n",
			lock_status);

	return sprintf_s(buf, PAGE_SIZE - 1, "%d\n", lock_status);
}

static ssize_t mpam_msc_lock_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct mpam_msc *msc = NULL;
	int err = 0;

	msc = (struct mpam_msc *)dev_get_drvdata(dev);
	err = mpam_set_msc_lock(msc);
	if (err)
		dev_err(dev, "set lock Error, errorcode = %d\n", err);
	return count;
}

static ssize_t mpam_msc_partid_cpbm_show(struct mpam_msc *msc,
					 void *extra,
					 struct mpam_msc_attribute *attr,
					 char *buf)
{
	u32 partid = *(u32 *)extra;
	u32 cpbm = 0;
	int err = 0;

	err = mpam_get_partid_cpor_config(msc, partid, &cpbm);
	if (err)
		return err;

	return sprintf_s(buf, PAGE_SIZE - 1, "0x%x\n", cpbm);
}

static ssize_t mpam_msc_partid_cpbm_store(struct mpam_msc *msc,
					  void *extra,
					  struct mpam_msc_attribute *attr,
					  const char *buf,
					  size_t count)
{
	u32 partid = *(u32 *)extra;
	u32 cpbm = 0;
	int err = 0;

	err = kstrtou32(buf, 0, &cpbm);
	if (err)
		return err;

	err = mpam_set_partid_cpor_config(msc, partid, cpbm);
	if (err)
		return err;

	return count;
}

static ssize_t mpam_msc_partid_mbw_prop_show(struct mpam_msc *msc,
					     void *extra,
					     struct mpam_msc_attribute *attr,
					     char *buf)
{
	u32 partid = *(u32 *)extra;
	u32 mbw = 0;
	int err = 0;

	err = mpam_get_partid_mbw_config(msc, partid, &mbw);
	if (err)
		return err;

	return sprintf_s(buf, PAGE_SIZE - 1, "0x%x\n", mbw);
}

static ssize_t mpam_msc_partid_mbw_prop_store(struct mpam_msc *msc,
					      void *extra,
					      struct mpam_msc_attribute *attr,
					      const char *buf,
					      size_t count)
{
	u32 partid = *(u32 *)extra;
	u32 mbw = 0;
	int err = 0;

	err = kstrtou32(buf, 0, &mbw);
	if (err) {
		dev_err(mpam_msc_dev(msc), "Invalid mbw value %s\n", buf);
		return err;
	}

	err = mpam_set_partid_mbw_config(msc, partid, mbw);
	if (err)
		return err;

	return count;
}

static struct mpam_msc_attribute mpam_msc_partid_cpbm_prop_attr =
	__ATTR(cpbm, MODE_RW, mpam_msc_partid_cpbm_show, mpam_msc_partid_cpbm_store);
static struct mpam_msc_attribute mpam_msc_partid_mbw_prop_attr =
	__ATTR(mbw, MODE_RW, mpam_msc_partid_mbw_prop_show, mpam_msc_partid_mbw_prop_store);

#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
static ssize_t mpam_msc_config_dump_show(struct device *dev,
				  struct device_attribute *attr, char *buf)
{
	struct mpam_msc *msc = (struct mpam_msc *)dev_get_drvdata(dev);

	if (IS_ERR_OR_NULL(msc))
		return -EINVAL;
	return mpam_msc_config_dump(msc, buf, PAGE_SIZE);
}

static ssize_t mpam_msc_info_dump_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct mpam_msc *msc = (struct mpam_msc *)dev_get_drvdata(dev);

	return mpam_msc_info_dump(msc, buf, PAGE_SIZE);
}
#endif

static DEVICE_ATTR(mpam_cpbm, MODE_RW, mpam_cpbm_show, mpam_cpbm_store);
static DEVICE_ATTR(mpam_mbw_prop, MODE_RW, mpam_mbw_prop_show,
		   mpam_mbw_prop_store);
static DEVICE_ATTR(mpam_partid_select, MODE_RW, mpam_partid_select_show,
		   mpam_partid_select_store);
static DEVICE_ATTR(mpam_msc_lock, MODE_RW, mpam_msc_lock_show,
		   mpam_msc_lock_store);
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
static DEVICE_ATTR(mpam_msc_config_dump, MODE_RO, mpam_msc_config_dump_show, NULL);
static DEVICE_ATTR(mpam_msc_info_dump, MODE_RO, mpam_msc_info_dump_show, NULL);
#endif
static struct attribute *mpam_msc_attrs[] = {
	&dev_attr_mpam_partid_select.attr, &dev_attr_mpam_msc_lock.attr,
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
	&dev_attr_mpam_msc_config_dump.attr, &dev_attr_mpam_msc_info_dump.attr,
#endif
	NULL
};
static const struct attribute_group mpam_msc_group = {
	.attrs = mpam_msc_attrs,
};

static struct kobj_attribute mpam_partid_max_attr =
	__ATTR_RO_MODE(mpam_partid_max, MODE_RO);
static struct kobj_attribute mpam_partid_map_cpu_attr =
	__ATTR_WO(mpam_partid_map_cpu);
static struct kobj_attribute mpam_partid_map_cgroup_attr =
	__ATTR_WO(mpam_partid_map_cgroup);
static struct kobj_attribute mpam_partid_map_task_attr =
	__ATTR_WO(mpam_partid_map_task);
static struct kobj_attribute mpam_enable = __ATTR_RW_MODE(mpam_enable, MODE_RW);
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
static struct kobj_attribute mpam_partid_map_dump_attr =
	__ATTR_RO_MODE(mpam_partid_map_dump, MODE_RO);
static struct kobj_attribute mpam_partid_task_dump_attr =
	__ATTR_RO_MODE(mpam_task_partid_dump, MODE_RO);
#endif

static struct attribute *mpam_partid_map_attrs[] = {
	&mpam_partid_max_attr.attr,
	&mpam_partid_map_cpu_attr.attr,
	&mpam_partid_map_cgroup_attr.attr,
	&mpam_partid_map_task_attr.attr,
	&mpam_enable.attr,
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
	&mpam_partid_map_dump_attr.attr,
	&mpam_partid_task_dump_attr.attr,
#endif
	NULL
};

const struct attribute_group mpam_partid_map_group = {
	.attrs = mpam_partid_map_attrs,
};


static ssize_t mpam_ext_attr_show(struct kobject *kobj, struct attribute *attr,
				  char *buf)
{
	struct mpam_msc_kobj *kobj_data = container_of(kobj, struct mpam_msc_kobj, kobj);
	struct mpam_msc_attribute *mpam_msc_attr = container_of(attr, struct mpam_msc_attribute, attr);
	ssize_t ret = -EIO;

	if (mpam_msc_attr->show) {
		ret = mpam_msc_attr->show(kobj_data->msc,
					  kobj_data->extra,
					  mpam_msc_attr,
					  buf);
	}

	return ret;
}

static ssize_t mpam_ext_attr_store(struct kobject *kobj, struct attribute *attr,
				   const char *buf, size_t count)
{
	struct mpam_msc_kobj *kobj_data = container_of(kobj, struct mpam_msc_kobj, kobj);
	struct mpam_msc_attribute *mpam_msc_attr = container_of(attr, struct mpam_msc_attribute, attr);
	ssize_t ret = -EIO;

	if (mpam_msc_attr->store) {
		ret = mpam_msc_attr->store(kobj_data->msc,
					  kobj_data->extra,
					  mpam_msc_attr,
					  buf,
					  count);
	}

	return ret;
}

static const struct sysfs_ops mpam_partid_cfg_ops = {
	.show = mpam_ext_attr_show,
	.store = mpam_ext_attr_store,
};

const struct kobj_type mpam_partid_cfg_ktype = {
	.sysfs_ops = &mpam_partid_cfg_ops,
};

static int mpam_partid_sysfs_create(struct mpam_msc *msc, struct kobject *kobj, u32 partid)
{
	int ret = 0;
	struct device *dev = mpam_msc_dev(msc);

	if (mpam_has_feature(mpam_feat_cpor_part, &msc->prop)) {
		ret = sysfs_create_file(kobj, &mpam_msc_partid_cpbm_prop_attr.attr);
		if (ret) {
			dev_err(dev, "Failed to create sysfs file for partid %u cpbm,%d\n",
				partid, ret);
			return ret;
		}
	}

	if (mpam_has_feature(mpam_feat_mbw_prop, &msc->prop)) {
		ret = sysfs_create_file(kobj, &mpam_msc_partid_mbw_prop_attr.attr);
		if (ret) {
			dev_err(dev, "Failed to create sysfs file for partid %u mbw_prop,%d\n",
				partid, ret);
			return ret;
		}
	}

	return 0;
}

static int mpam_create_kobject_partid(struct mpam_msc *msc)
{
	int ret = 0;
	struct device *dev = mpam_msc_dev(msc);
	struct kobject *kobj_base = kobject_get(&dev->kobj);
	struct mpam_msc_kobj *mkobj;
	u32 sys_partid_count = mpam_get_max_partid() + 1;

	msc->kobj_partids = devm_kcalloc(dev, sys_partid_count, sizeof(*(msc->kobj_partids)),
					 GFP_KERNEL);
	if (!msc->kobj_partids)
		return -ENOMEM;

	for (u32 i = 0; i < sys_partid_count; ++i) {
		mkobj = msc->kobj_partids[i] = devm_kzalloc(dev, sizeof(*mkobj), GFP_KERNEL);
		if (!mkobj) {
			ret = -ENOMEM;
			goto kobj_loop_back;
		}

		mkobj->msc = msc;
		mkobj->extra = devm_kzalloc(dev, sizeof(u32), GFP_KERNEL);
		if (!mkobj->extra) {
			ret = -ENOMEM;
			goto kobj_loop_back;
		}

		*(u32 *)mkobj->extra = i;

		ret = kobject_init_and_add(&mkobj->kobj, &mpam_partid_cfg_ktype, kobj_base, "p%u", i);
		if (ret) {
			dev_err(dev, "Failed to create kobject for partid %u\n", i);
			goto kobj_loop_back;
		}

		ret = mpam_partid_sysfs_create(msc, &mkobj->kobj, i);
		if (ret) {
			dev_err(dev, "Failed to create sysfs interface for partid %u\n", i);
			goto kobj_release;
		}

		continue;
kobj_release:
		kobject_put(&mkobj->kobj);
kobj_loop_back:
		for (u32 j = 0; j < i; ++j)
			kobject_put(&msc->kobj_partids[j]->kobj);
		return ret;
	}
	return ret;
}

int mpam_msc_sysfs_interface_init(struct mpam_msc *msc)
{
	int ret = 0;
	struct device *dev = mpam_msc_dev(msc);

	lockdep_assert_held(&msc->lock);

	ret = mpam_create_kobject_partid(msc);
	if (ret) {
		dev_err(dev, "Failed to create kobject for partids\n");
		return ret;
	}

	ret = device_add_group(dev, &mpam_msc_group);
	if (ret) {
		dev_err(dev,
			"Create mpam msc base interface Error, errorcode = %d\n",
			ret);
		goto group_err;
	}

	if (mpam_has_feature(mpam_feat_cpor_part, &msc->prop)) {
		ret = device_create_file(dev, &dev_attr_mpam_cpbm);
		if (ret) {
			dev_err(dev,
				"Create mpam msc cpbm interface Error, errorcode = %d\n",
				ret);
			goto cpbm_err;
		}
	}

	if (mpam_has_feature(mpam_feat_mbw_prop, &msc->prop)) {
		ret = device_create_file(dev, &dev_attr_mpam_mbw_prop);
		if (ret) {
			dev_err(dev,
				"Create mpam msc mbw prop interface Error, errorcode = %d\n",
				ret);
			goto prop_err;
		}
	}

	return 0;
prop_err:
	if (mpam_has_feature(mpam_feat_cpor_part, &msc->prop))
		device_remove_file(dev, &dev_attr_mpam_cpbm);
cpbm_err:
	device_remove_group(dev, &mpam_msc_group);
group_err:
	return ret;
}

int mpam_sysfs_interface_init(void)
{
	int err = 0;
	struct device *dev_root = bus_get_dev_root(&cpu_subsys);

	if (!dev_root) {
		pr_err(TAG "Get CPU Subsys dev_root failed\n");
		return -ENODEV;
	}
	mpam_kobj = kobject_create_and_add("mpam", &dev_root->kobj);
	put_device(dev_root);
	if (IS_ERR_OR_NULL(mpam_kobj)) {
		pr_err(TAG "mpam sysfs node create error, errorcode = %ld\n",
		       (long)mpam_kobj);
		return (long)mpam_kobj;
	}

	err = sysfs_create_group(mpam_kobj, &mpam_partid_map_group);
	if (err) {
		pr_err(TAG "mpam sysfs create group error, errorcode = %d\n",
		       err);
		kobject_put(mpam_kobj);
	}
	return err;
}
