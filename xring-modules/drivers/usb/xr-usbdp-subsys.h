/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef _XR_USBDP_SUBSYS_H
#define _XR_USBDP_SUBSYS_H

#include "xr-usb-core.h"

struct usbdp_vote_ops {
	int (*vote)(struct xring_usb *xr_usb,
		    enum xr_usbdp_voter voter);
	int (*unvote)(struct xring_usb *xr_usb,
		      enum xr_usbdp_voter voter);
};

#if IS_ENABLED(CONFIG_XRING_USB_SUBSYS)
int xr_usbdp_subsys_init(struct xring_usb *xr_usb);
void xr_usbdp_subsys_exit(struct xring_usb *xr_usb);
#else
static inline int xr_usbdp_subsys_init(struct xring_usb *xr_usb)
{
	xr_usb->vote_ops = NULL;
	xr_usb->vote_status = 0;

	return 0;
}

static inline void xr_usbdp_subsys_exit(struct xring_usb *xr_usb)
{
}
#endif /* CONFIG_XRING_USB_O3 */

#endif /* _XR_USBDP_SUBSYS_H */
