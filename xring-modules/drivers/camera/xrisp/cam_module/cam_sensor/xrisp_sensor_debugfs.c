// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_debugfs", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_debugfs", __func__, __LINE__

#include <linux/of.h>
#include <linux/device.h>
#include <linux/debugfs.h>
#include "xrisp_cam_module_api.h"
#include "xrisp_sensor_dev.h"
#include "xrisp_log.h"

#define XRISP_SENSOR_DEBUG

#ifdef XRISP_SENSOR_DEBUG
static int xrisp_power_get(struct cam_pm_dev *cam_pm,
	enum cam_power_type type, uint64_t *val)
{
	struct cam_power_ctrl_record *power_info;

	if ((cam_pm == NULL) || (val == NULL)) {
		XRISP_PR_ERROR("cam_pm or val are null");
		return -ENOMEM;
	}

	power_info = &cam_pm->power_info.power_record[type];
	*val = atomic_read(&power_info->power_cnt);

	return 0;
}

static int xrisp_power_set(struct cam_pm_dev *cam_pm,
	enum cam_power_type type, uint64_t val)
{
	struct xrisp_sensor_power_ctrl *ctrl;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	int power_setting_count;
	int ret = 0;
	int i;

	if ((cam_pm == NULL) || (cam_pm->hw_info == NULL) ||
			(cam_pm->hw_info->power_tab == NULL)) {
		XRISP_PR_ERROR("cam_pm or hw_info or power_tab are null");
		return -ENOMEM;
	}
	hw_info = cam_pm->hw_info;
	power_tab = hw_info->power_tab;

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d.", type);
		return -EINVAL;
	}

	if (val)
		power_info = &power_tab->pu_settings[type];
	else
		power_info = &power_tab->pd_settings[type];

	if (!power_info) {
		XRISP_PR_ERROR("type:%d power_info is null.", type);
		return -EINVAL;
	}
	if (!power_info->count) {
		XRISP_PR_ERROR("type:%d power setting is not exist.", type);
		return -EINVAL;
	}
	if (power_info->power_settings == NULL) {
		XRISP_PR_ERROR("power_info->power_settings is null");
		return -ENOMEM;
	}
	power_setting_count = power_info->count;
	ctrl = kzalloc((sizeof(struct xrisp_sensor_power_ctrl) +
		(sizeof(struct xrisp_sensor_power_setting) * power_setting_count)),
		GFP_KERNEL);
	if (!ctrl) {
		XRISP_PR_ERROR("camid:%d alloc memory failed.", cam_pm->id);
		return -ENOMEM;
	}
	ctrl->sensor_id = cam_pm->id;
	ctrl->power_type = type;
	ctrl->count = power_setting_count;
	for (i = 0; i < power_setting_count; i++) {
		ctrl->power_settings[i].power_seq_type =
			(char)power_info->power_settings[i].seq_type;
		ctrl->power_settings[i].delay_milli_seconds =
			(short int)power_info->power_settings[i].seq_delay;
		ctrl->power_settings[i].power_seq_value =
			(uint64_t)power_info->power_settings[i].seq_val;
	}
	if (val) {
		ret = xrisp_sensor_power_up(ctrl);
		if (ret) {
			XRISP_PR_ERROR("cam:%d powerup failed.", cam_pm->id);
			goto free_ctrl;
		}
	} else {
		ret = xrisp_sensor_power_down(ctrl);
		if (ret) {
			XRISP_PR_ERROR("cam:%d powerdown failed.", cam_pm->id);
			goto free_ctrl;
		}
	}

	kfree(ctrl);
	return 0;

free_ctrl:
	kfree(ctrl);
	return ret;
}

static int xrisp_sensor_power_get(void *data, uint64_t *val)
{
	int ret;
	struct cam_pm_dev *cam_pm = (struct cam_pm_dev *)data;

	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	ret = xrisp_power_get(cam_pm, POWER_TYPE_SENSOR, val);
	if (ret) {
		XRISP_PR_ERROR("cam:%d get sensor power count failed.", cam_pm->id);
		return ret;
	}

	return ret;
}

static int xrisp_sensor_power_set(void *data, uint64_t val)
{
	int ret;
	struct cam_pm_dev *cam_pm = (struct cam_pm_dev *)data;

	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	ret = xrisp_power_set(cam_pm, POWER_TYPE_SENSOR, val);
	if (ret) {
		XRISP_PR_ERROR("cam:%d sensor power:%d failed.",
			cam_pm->id, (unsigned int)val);
		return ret;
	}

	return ret;
}

DEFINE_DEBUGFS_ATTRIBUTE(xrisp_sensor_power_fops, xrisp_sensor_power_get,
	xrisp_sensor_power_set, "%llu\n");

static int xrisp_af_power_get(void *data, uint64_t *val)
{
	int ret;
	struct cam_pm_dev *cam_pm = (struct cam_pm_dev *)data;

	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	ret = xrisp_power_get(cam_pm, POWER_TYPE_AF, val);
	if (ret) {
		XRISP_PR_ERROR("cam:%d get sensor power count failed.", cam_pm->id);
		return ret;
	}

	return ret;
}

static int xrisp_af_power_set(void *data, uint64_t val)
{
	int ret;
	struct cam_pm_dev *cam_pm = (struct cam_pm_dev *)data;

	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	ret = xrisp_power_set(cam_pm, POWER_TYPE_AF, val);
	if (ret) {
		XRISP_PR_ERROR("cam:%d sensor power:%d failed.",
			cam_pm->id, (unsigned int)val);
		return ret;
	}

	return ret;
}

DEFINE_DEBUGFS_ATTRIBUTE(xrisp_af_power_fops, xrisp_af_power_get,
	xrisp_af_power_set, "%llu\n");

int xrisp_sensor_debugfs_init(struct cam_pm_dev *cam_pm)
{
	int ret = 0;
	int id;
	char name[32];

	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	id = cam_pm->id;
	sprintf(name, "xrisp_cam%d", id);
	XRISP_PR_DEBUG("create debugfs:%s", name);
	cam_pm->dentry = debugfs_create_dir(name, NULL);
	if (IS_ERR_OR_NULL(cam_pm->dentry)) {
		XRISP_DEV_ERROR(cam_pm->dev, "create debugfs failed.");
		return -EINVAL;
	}

	debugfs_create_file("power", 0x80, cam_pm->dentry, cam_pm, &xrisp_sensor_power_fops);
	debugfs_create_file("af_power", 0x80, cam_pm->dentry, cam_pm, &xrisp_af_power_fops);

	// XRISP_PR_INFO("create debugfs.");
	return ret;
}

void xrisp_sensor_debugfs_exit(struct cam_pm_dev *cam_pm)
{
	debugfs_remove(cam_pm->dentry);
}

#else /* XRISP_SENSOR_DEBUG */

int xrisp_sensor_debugfs_init(struct cam_pm_dev *cam_pm)
{
	return 0;
}

void xrisp_sensor_debugfs_exit(struct cam_pm_dev *cam_pm)
{}

#endif /* XRISP_SENSOR_DEBUG */
