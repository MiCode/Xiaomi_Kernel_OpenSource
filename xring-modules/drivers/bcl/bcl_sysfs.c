// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/sysfs.h>
#include <linux/device.h>
#include <linux/device.h>
#include <linux/string.h>
#include "bcl_internal.h"

/*
 * BCL sysfs Interface
 *
 * Provides:
 * - power_sim: Analog power supply capacity value (read/write)
 * - power_sim_enable: 0/1 Controls the analog switch
 * - power_now: Read-only, current power supply capacity
 */
#ifdef CONFIG_XRING_BCL_DEBUG
static ssize_t power_sim_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%u\n", bcl->power_sim_val);
}

static ssize_t power_sim_store(struct device *dev,
			struct device_attribute *attr,
			const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	unsigned int val;
	int ret;

	ret = kstrtouint(buf, 0, &val);
	if (ret)
		return ret;

	bcl_set_sim_power(bcl, val, true);
	return count;
}
static DEVICE_ATTR_RW(power_sim);

static ssize_t power_sim_enable_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->power_sim_enabled);
}

static ssize_t power_sim_enable_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	if (enable)
		bcl_set_sim_power(bcl, bcl->power_sim_val, true);
	else
		bcl_set_sim_power(bcl, 0, false);

	return count;
}
static DEVICE_ATTR_RW(power_sim_enable);

static ssize_t temp_sim_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->battery_sim_temp);
}

static ssize_t temp_sim_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int val;
	int ret;

	ret = kstrtoint(buf, 0, &val);
	if (ret)
		return ret;

	bcl_set_sim_temp(bcl, val, true);

	return count;
}
static DEVICE_ATTR_RW(temp_sim);

static ssize_t temp_sim_enable_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->temp_sim_enabled);
}

static ssize_t temp_sim_enable_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	if (enable)
		bcl_set_sim_temp(bcl, bcl->battery_sim_temp, true);
	else
		bcl_set_sim_temp(bcl, 0, false);

	return count;
}
static DEVICE_ATTR_RW(temp_sim_enable);

static ssize_t soc_sim_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->battery_sim_soc);
}

static ssize_t soc_sim_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int val;
	int ret;

	ret = kstrtoint(buf, 0, &val);
	if (ret || val < 0 || val > 100)
		return -EINVAL;

	bcl_set_sim_soc(bcl, val, true);

	return count;
}
static DEVICE_ATTR_RW(soc_sim);

static ssize_t soc_sim_enable_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->soc_sim_enabled);
}

static ssize_t soc_sim_enable_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	if (enable)
		bcl_set_sim_soc(bcl, bcl->battery_sim_soc, true);
	else
		bcl_set_sim_soc(bcl, 0, false);

	return count;
}
static DEVICE_ATTR_RW(soc_sim_enable);

static ssize_t cycles_sim_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%u\n", bcl->battery_sim_cycles);
}

static ssize_t cycles_sim_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	u32 val;
	int ret;

	ret = kstrtou32(buf, 0, &val);
	if (ret)
		return ret;

	bcl_set_sim_cycles(bcl, val, true);

	return count;
}
static DEVICE_ATTR_RW(cycles_sim);

static ssize_t cycles_sim_enable_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->cycles_sim_enabled);
}

static ssize_t cycles_sim_enable_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	if (enable)
		bcl_set_sim_cycles(bcl, bcl->battery_sim_cycles, true);
	else
		bcl_set_sim_cycles(bcl, 0, false);

	return count;
}
static DEVICE_ATTR_RW(cycles_sim_enable);
#endif

static ssize_t power_now_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%u\n", bcl->power_now);
}
static DEVICE_ATTR_RO(power_now);

static ssize_t status_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return bcl_format_status(buf, PAGE_SIZE, bcl);
}
static DEVICE_ATTR_RO(status);

static ssize_t policies_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return bcl_format_policies(buf, PAGE_SIZE, bcl);
}
static DEVICE_ATTR_RO(policies);

static ssize_t battery_temp_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->battery_temp);
}
static DEVICE_ATTR_RO(battery_temp);

static ssize_t battery_soc_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->battery_soc);
}
static DEVICE_ATTR_RO(battery_soc);

static ssize_t battery_cycles_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%u\n", bcl->battery_cycles);
}
static DEVICE_ATTR_RO(battery_cycles);

static ssize_t power_calc_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	unsigned int power;
	int ret;

	ret = bcl_get_battery_power(bcl, &power);
	if (ret)
		return ret;

	return scnprintf(buf, PAGE_SIZE, "%u\n", power);
}
static DEVICE_ATTR_RO(power_calc);

/* soc_pcd sysfs interface */
static ssize_t soc_pcd_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int len = 0;
	int ret;

	if (!bcl->soc_pcd_capacities || !bcl->soc_pcd_thresholds)
		return scnprintf(buf, PAGE_SIZE, "soc-pcd-table not configured\n");

	struct dpm_sw_totpwr_th totpwr_th = {0};

	ret = pmodel_get_dpm_soc_pcd_cfg(0, 0, &totpwr_th);

	if (ret) {
		len += scnprintf(buf + len, PAGE_SIZE - len, "ERR: failed to get totpwr_th\n");
		return len;
	}
	len += scnprintf(buf + len, PAGE_SIZE - len, "soc_pcd_th : %u\n", totpwr_th.totpwr_th0);
	return len;
}

#ifdef CONFIG_XRING_BCL_DEBUG
static ssize_t soc_pcd_store(struct device *dev, struct device_attribute *attr,
			     const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	unsigned int th;
	int ret;
	int i;

	ret = kstrtouint(buf, 0, &th);
	if (ret)
		return ret;

	if (!bcl->soc_pcd_capacities || !bcl->soc_pcd_thresholds)
		return -EINVAL;

	for (i = 0; i < bcl->soc_pcd_num_pairs; i++) {
		if (bcl->power_now <= bcl->soc_pcd_capacities[i]) {
			bcl->soc_pcd_thresholds[i] = th;
			break;
		}
	}

	if (i == bcl->soc_pcd_num_pairs)
		bcl->soc_pcd_thresholds[i - 1] = th;

	bcl->current_soc_pcd_th = th;
	pmodel_set_dpm_soc_pcd_cfg(0, 0, th);

	return count;
}
#endif

#ifdef CONFIG_XRING_BCL_DEBUG
static DEVICE_ATTR_RW(soc_pcd);
#else
static DEVICE_ATTR_RO(soc_pcd);
#endif

static struct attribute *bcl_attrs[] = {
	&dev_attr_battery_temp.attr,
	&dev_attr_battery_soc.attr,
	&dev_attr_battery_cycles.attr,
	&dev_attr_status.attr,
	&dev_attr_policies.attr,
	&dev_attr_power_now.attr,
	&dev_attr_power_calc.attr,
	&dev_attr_soc_pcd.attr,
#ifdef CONFIG_XRING_BCL_DEBUG
	&dev_attr_power_sim.attr,
	&dev_attr_power_sim_enable.attr,
	&dev_attr_temp_sim.attr,
	&dev_attr_temp_sim_enable.attr,
	&dev_attr_soc_sim.attr,
	&dev_attr_soc_sim_enable.attr,
	&dev_attr_cycles_sim.attr,
	&dev_attr_cycles_sim_enable.attr,
#endif
	NULL,
};
ATTRIBUTE_GROUPS(bcl);

/* ------------------ class device nodes (audio/display/camera power) ------------------ */
static ssize_t audio_power_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->audio_power);
}

static ssize_t audio_power_store(struct device *dev,
				 struct device_attribute *attr,
				 const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int val;

	if (kstrtoint(buf, 0, &val))
		return -EINVAL;
	bcl->audio_power = val;
	return count;
}
static DEVICE_ATTR_RW(audio_power);

static ssize_t display_power_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->display_power);
}

static ssize_t display_power_store(struct device *dev,
				  struct device_attribute *attr,
				  const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int val;

	if (kstrtoint(buf, 0, &val))
		return -EINVAL;
	bcl->display_power = val;
	return count;
}
static DEVICE_ATTR_RW(display_power);

static ssize_t camera_power_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", bcl->camera_power);
}

static ssize_t camera_power_store(struct device *dev,
				 struct device_attribute *attr,
				 const char *buf, size_t count)
{
	struct bcl_drv *bcl = dev_get_drvdata(dev);
	int val;

	if (kstrtoint(buf, 0, &val))
		return -EINVAL;
	bcl->camera_power = val;
	return count;
}
static DEVICE_ATTR_RW(camera_power);

static ssize_t enable_store(struct device *dev,
			    struct device_attribute *attr,
			    const char *buf, size_t count)
{
	unsigned int val;
	int ret;

	if (kstrtouint(buf, 0, &val))
		return -EINVAL;

	if (val) {
		ret = bcl_start();
		if (ret)
			return ret;
	}

	return count;
}
static DEVICE_ATTR_WO(enable);

static struct attribute *bcl_class_attrs[] = {
	&dev_attr_audio_power.attr,
	&dev_attr_display_power.attr,
	&dev_attr_camera_power.attr,
	&dev_attr_enable.attr,
	NULL,
};
ATTRIBUTE_GROUPS(bcl_class);

int bcl_sysfs_init(struct bcl_drv *bcl)
{
	return sysfs_create_groups(&bcl->dev->kobj, bcl_groups);
}

void bcl_sysfs_exit(struct bcl_drv *bcl)
{
	sysfs_remove_groups(&bcl->dev->kobj, bcl_groups);
}

int bcl_sysfs_init_class(struct bcl_drv *bcl)
{
	if (!bcl || !bcl->peripheral_dev)
		return -ENODEV;
	return sysfs_create_groups(&bcl->peripheral_dev->kobj, bcl_class_groups);
}

void bcl_sysfs_exit_class(struct bcl_drv *bcl)
{
	if (!bcl || !bcl->peripheral_dev)
		return;
	sysfs_remove_groups(&bcl->peripheral_dev->kobj, bcl_class_groups);
}
