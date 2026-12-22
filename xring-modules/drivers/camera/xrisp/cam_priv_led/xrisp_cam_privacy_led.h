/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_CAM_PRIVACY_LED_H
#define XRISP_CAM_PRIVACY_LED_H

#include <linux/mutex.h>
#include <linux/atomic.h>

struct privacy_led_node {
	struct kobject *isp_kobj;
	struct kobject *priv_led_kobj;
};
struct privacy_led_dev {
	struct device             *dev;
	struct mutex              mlock;
	atomic_t                  power_cnt;
	struct privacy_led_node   node;
	struct pinctrl            *pinctrl;
};

int xrisp_privacy_reminder_led_clear(void);
int xrisp_privacy_reminder_led_enable(void);
int xrisp_privacy_reminder_led_disable(void);

extern int xrisp_privacy_led_init(void);
extern void xrisp_privacy_led_exit(void);

#endif
