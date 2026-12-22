/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * xr-usb-reset.h - Constant define for XRing USB Module.
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __DT_BINDINGS_XR_USB_RESET_H__
#define __DT_BINDINGS_XR_USB_RESET_H__

#define USB_RESET_IDX_USBSYS_GLB	0
#define USB_RESET_IDX_USBSYS_APB	1
#define USB_IDX_VBUS_VALID		2
#define USB_RESET_IDX_USB_CONTROLLER	3
#define USB_RESET_IDX_USB2SYS_APB	4
#define USB_RESET_IDX_MAX		5

#define DWC3_IDX_USB_SMMU		0
#define DWC3_IDX_MAX			1

#endif /* __DT_BINDINGS_XR_USB_RESET_H__ */
