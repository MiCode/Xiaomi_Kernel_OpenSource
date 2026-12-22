/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef XRISP_SENSOR_DEV_H
#define XRISP_SENSOR_DEV_H

#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/kthread.h>
#include <linux/completion.h>
#include "xrisp_sensor_utils.h"
#include "xrisp_cam_module_api.h"
#include <dt-bindings/xring/platform-specific/xrisp.h>

struct cam_power_ctrl_gpio {
	uint16_t gpio_num[SENSOR_SEQ_TYPE_MAX];
	uint8_t  valid[SENSOR_SEQ_TYPE_MAX];
};

struct cam_power_setting {
	enum xr_camera_power_seq_type seq_type;
	unsigned short seq_val;
	long config_val;
	unsigned short delay;
};

struct cam_power_ctrl_record {
	atomic_t power_cnt;
	int count;
	struct cam_power_setting *power_settings;
};

struct cam_power_ctrl_ois {
	bool wait;
	uint32_t sensor_id;
	struct completion complete;
};

struct cam_power_ctrl_info {
	struct cam_power_ctrl_gpio gpio_seq;
	struct cam_power_ctrl_record power_record[POWER_TYPE_MAX];
	struct cam_power_ctrl_ois ois;
};

struct cam_pm_dev {
	struct platform_device     *pdev;
	struct device              *dev;
	struct cam_hw_info         *hw_info;
	struct cam_power_ctrl_info power_info;
	uint32_t                   id;   //sensor_id
	bool                       virtual;
	struct mutex               mlock;
	atomic_t                   ap_ipc_pending;
	struct dentry              *dentry;
};

void xrisp_sensor_debugfs_exit(struct cam_pm_dev *cam_pm);
int xrisp_sensor_debugfs_init(struct cam_pm_dev *cam_pm);
void xrisp_sensor_ois_init(struct cam_pm_dev *cam_pm);
int xrisp_notify_shub_ois_power_down(void);
struct cam_pm_dev *xrisp_sensor_get_context(uint32_t idx);
int xrisp_sensor_ois_complete(uint32_t sensor_id);

int xrisp_sensor_core_power_down(struct cam_hw_info *hw_info, struct cam_power_ctrl_gpio *gpio_seq,
				 uint32_t power_setting_count,
				 struct cam_power_setting *power_settings, uint32_t force);

/* NEW: regulator notifier callback for reset detection */
extern int xrisp_rgltr_notifier_cb(struct notifier_block *nb,
				    unsigned long event, void *data);
#endif /* XRISP_SENSOR_DEV_H */
