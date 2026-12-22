/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#ifndef _XR_USB_ADSP_PM_H
#define _XR_USB_ADSP_PM_H

#include <linux/device.h>

struct xring_usb_adsp;
struct device_type;

struct xr_usb_adsp_type {
	const struct device_type *type_origin;
	struct device_type type_override;
	struct xring_usb_adsp *usb_adsp;
};

void xr_usb_adsp_type_add(struct xr_usb_adsp_type *type, struct device *dev);
void xr_usb_adsp_type_remove(struct xr_usb_adsp_type *type, struct device *dev);
int xr_usb_adsp_type_create(struct device *dev, struct xring_usb_adsp *usb_adsp);
void xr_usb_adsp_type_destroy(struct device *dev, struct xring_usb_adsp *usb_adsp);

#endif
