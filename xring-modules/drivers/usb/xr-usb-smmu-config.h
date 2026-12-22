/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef _XR_USB_SMMU_CONFIG_H
#define _XR_USB_SMMU_CONFIG_H

#include "xr-usb-core.h"

#if IS_ENABLED(CONFIG_XRING_USB_SMMU)
int xr_usb_smmu_init(struct xring_usb *xr_usb);
void xr_usb_smmu_exit(struct xring_usb *xr_usb);
#else
static inline int xr_usb_smmu_init(struct xring_usb *xr_usb)
{
	return 0;
}

static inline void xr_usb_smmu_exit(struct xring_usb *xr_usb)
{
}
#endif /* CONFIG_XRING_USB_O3 */

#endif /* _XR_USB_SMMU_CONFIG_H */
