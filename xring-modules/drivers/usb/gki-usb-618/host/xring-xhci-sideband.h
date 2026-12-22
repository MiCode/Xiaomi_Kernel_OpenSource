/* SPDX-License-Identifier: GPL-2.0 */
/*
 * XRING xHCI host controller sideband support
 *
 * Copyright (c) 2023-2025, Intel Corporation.
 *
 * Author: Dayu Jiang <jiangdayu@xiaomi.com>
 */
#ifndef __XRING_XHCI_SIDEBAND_H
#define __XRING_XHCI_SIDEBAND_H

#include "xhci-sideband.h"

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
struct xhci_sideband *
xring_xhci_sideband_register(struct usb_interface *intf, enum xhci_sideband_type type,
		int (*notify_client)(struct usb_interface *intf,
		struct xhci_sideband_event *evt));
void
xring_xhci_sideband_unregister(struct xhci_sideband *sb);
int
xring_xhci_sideband_create_interrupter(struct xhci_sideband *sb, int num_seg,
		bool ip_autoclear, u32 imod_interval, int intr_num);
#else
static inline struct xhci_sideband *
xring_xhci_sideband_register(struct usb_interface *intf, enum xhci_sideband_type type,
		int (*notify_client)(struct usb_interface *intf,
		struct xhci_sideband_event *evt)) { return NULL; }
static inline void
xring_xhci_sideband_unregister(struct xhci_sideband *sb) {}
static inline int
xring_xhci_sideband_create_interrupter(struct xhci_sideband *sb, int num_seg,
		bool ip_autoclear, u32 imod_interval, int intr_num) { return 0; }
#endif

#endif /* __XRING_XHCI_SIDEBAND_H */
