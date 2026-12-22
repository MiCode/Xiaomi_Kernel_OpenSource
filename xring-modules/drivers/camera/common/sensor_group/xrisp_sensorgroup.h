/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef XRISP_SENSOR_GROUP_H
#define XRISP_SENSOR_GROUP_H

#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/spinlock.h>
#include <linux/pinctrl/consumer.h>
#include <dt-bindings/xring/platform-specific/xrisp_sensorgroup_def.h>

#define PINCTRL_STATE_NUM 3
#define PINCTRL_STATE_NAMELEN 32


struct pinctrl_info {
	struct pinctrl *pinctrl;
	struct pinctrl_state *states[PINCTRL_STATE_NUM];
	char state_names[PINCTRL_STATE_NUM][PINCTRL_STATE_NAMELEN];
};

struct sensor_group {
	bool group_supported;
	int type; /*0: invalid, 1: BASE, 2: Plate*/
	struct pinctrl_info *pinctrl_info;
	int gpio_num;
	struct platform_device *pdev;
	struct device *dev;
	struct device_node *np;
	struct dentry *dentry;
	struct kobject *kobj;
	void __iomem *sc_baseaddr;
	uint32_t bit_pos;
	spinlock_t reg_lock;
};

enum sensor_group_pin_value {
	PULLDOWN_PIN,
	PULLUP_PIN,
	FLOAT_PIN
};

#endif
