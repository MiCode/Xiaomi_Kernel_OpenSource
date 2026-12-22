/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_FLASH_H
#define XRISP_FLASH_H

#include <linux/leds.h>
#include <linux/list.h>
#include <linux/errno.h>
#include <linux/device.h>
#include <linux/led-class-flash.h>

struct xrisp_flash;

struct xrisp_flash_ops {
	enum led_brightness (*intensity_to_led_brightness)
		(struct xrisp_flash *xrisp_flash, s32 intensity);
	s32 (*led_brightness_to_intensity)
		(struct xrisp_flash *xrisp_flash, enum led_brightness brightness);
};

struct xrisp_flash_init_data {
	/* device fwnode handle */
	struct fwnode_handle *fwnode;
};

struct xrisp_flash {
	struct led_classdev_flash *fled_cdev;
	struct led_classdev *led_cdev;
	const struct xrisp_flash_ops *ops;

	struct list_head list;
	struct device *parent;
	uint32_t flash_id;
};

#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
int xrisp_flash_register(struct device *parent,
			 struct xrisp_flash *xrisp_flash,
			 struct xrisp_flash_init_data *init_data);
void xrisp_flash_unregister(struct xrisp_flash *xrisp_flash);

int xrisp_devm_flash_register(struct device *parent,
			      struct xrisp_flash *xrisp_flash,
			      struct xrisp_flash_init_data *init_data);
void xrisp_devm_flash_unregister(struct device *dev,
				 struct xrisp_flash *xrisp_flash);

#else
static int xrisp_flash_register(struct device *parent,
				struct xrisp_flash *xrisp_flash,
				struct xrisp_flash_init_data *init_data)
{ return 0; }
static void xrisp_flash_unregister(struct xrisp_flash *xrisp_flash)
{ }
int xrisp_devm_flash_register(struct device *parent,
			      struct xrisp_flash *xrisp_flash,
			      struct xrisp_flash_init_data *init_data)
{ return 0; }
void xrisp_devm_flash_unregister(struct device *dev,
				 struct xrisp_flash *xrisp_flash)
{ }
#endif /* CONFIG_XRING_ISP_FLASH */

#endif /* XRISP_FLASH_H */
