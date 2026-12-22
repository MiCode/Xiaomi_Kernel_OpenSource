/* SPDX-License-Identifier: GPL-2.0 */
/* Copyright (C) 2025-2026 XiaoMi, Inc.
 */
#ifndef __XR_USB_DMD_H
#define __XR_USB_DMD_H

struct xring_usb;

/* DMD error number */
#define USB_DMD_USB_RESET_ERROR		924405002

#if IS_ENABLED(CONFIG_XRING_USB_RESET_DMD)
int xr_usb_dmd_init(struct xring_usb *xr_usb);
void xr_usb_dmd_exit(void);
#else
static inline int xr_usb_dmd_init(struct xring_usb *xr_usb) { return 0; }
static inline void xr_usb_dmd_exit(void) {}
#endif /* CONFIG_XRING_USB_RESET_DMD */

#endif /* __XR_USB_DMD_H */
