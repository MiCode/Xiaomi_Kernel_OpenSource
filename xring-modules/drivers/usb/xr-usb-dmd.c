// SPDX-License-Identifier: GPL-2.0
/* Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * USB Hub & Mass Storage reset DMD reporter
 *
 * Uses kprobe on usb_reset_device() to detect Hub/Mass Storage
 * device resets and report them via DMD framework.
 *
 * Safety guarantee:
 *   - Hub: hub_probe() does NOT call usb_reset_device(), only
 *     hub_event() error recovery (hub.c:5923) does. 100% abnormal.
 *   - Mass Storage: usb_stor_probe1/2() does NOT call usb_reset_device(),
 *     only transport Handle_Errors and SCSI EH bus_reset do. 100% abnormal.
 */
#include <linux/kprobes.h>
#include <linux/usb.h>
#include <linux/usb/ch9.h>
#include <linux/ratelimit.h>
#include <soc/xring/dmd.h>
#include "xr-usb-dmd.h"
#include "xr-usb-core.h"

#undef pr_fmt
#undef dev_fmt
#define pr_fmt(fmt) "[%s]: %s:%d: " fmt, KBUILD_MODNAME, __func__, __LINE__
#define dev_fmt(fmt) "[%s]: %s:%d: " fmt, KBUILD_MODNAME, __func__, __LINE__

enum usb_reset_dmd_type {
	RESET_DMD_NONE = 0,
	RESET_DMD_MASS_STORAGE,
	RESET_DMD_HUB,
};

static struct dmd_dev reset_dmd_dev = {
	.name		= "usb_reset",
	.module_name	= "USB",
	.buff_size	= 256,
	.fault_level	= "WARNING",
};

static struct dmd_client *reset_dmd_client;

/* Rate limit: at most 1 report per 2 seconds (align with DMD framework interval) */
static DEFINE_RATELIMIT_STATE(reset_dmd_ratelimit, 2 * HZ, 1);

/*
 * Classify device by type whitelist.
 *
 * Only Hub and Mass Storage are whitelisted — their drivers do NOT call
 * usb_reset_device() during probe, so any reset is guaranteed abnormal.
 * All other device types are excluded to avoid false positives from
 * drivers that call usb_reset_device() in their probe path (e.g., WiFi
 * dongles, USB network adapters).
 */
static enum usb_reset_dmd_type classify_device(struct usb_device *udev)
{
	struct usb_host_config *config;
	int i;

	/*
	 * Hub: bDeviceClass == USB_CLASS_HUB (0x09)
	 *
	 * hub_probe() -> hub_configure() -> hub_activate() — no reset.
	 * Only hub_event() hub->error recovery (hub.c:5923) triggers reset,
	 * i.e., interrupt URB consecutive errors >= 10.
	 */
	if (udev->descriptor.bDeviceClass == USB_CLASS_HUB)
		return RESET_DMD_HUB;

	/*
	 * Mass Storage: bInterfaceClass == USB_CLASS_MASS_STORAGE (0x08)
	 *
	 * usb-storage/uas probe does NOT call usb_reset_device().
	 * Only transport Handle_Errors and SCSI EH bus_reset trigger reset.
	 */
	config = udev->actconfig;
	if (!config)
		return RESET_DMD_NONE;

	for (i = 0; i < config->desc.bNumInterfaces; i++) {
		struct usb_interface *intf = config->interface[i];

		if (!intf || !intf->cur_altsetting)
			continue;
		if (intf->cur_altsetting->desc.bInterfaceClass
				== USB_CLASS_MASS_STORAGE)
			return RESET_DMD_MASS_STORAGE;
	}

	return RESET_DMD_NONE;
}

/*
 * kprobe pre_handler: classify device and report DMD immediately.
 * ARM64: first argument in regs->regs[0] (x0 register).
 */
static int reset_kprobe_pre_handler(struct kprobe *kp, struct pt_regs *regs)
{
	struct usb_device *udev = (struct usb_device *)regs->regs[0];
	enum usb_reset_dmd_type type;

	if (!udev || !reset_dmd_client)
		return 0;

	if (!__ratelimit(&reset_dmd_ratelimit))
		return 0;

	type = classify_device(udev);
	if (type == RESET_DMD_NONE)
		return 0;

	switch (type) {
	case RESET_DMD_MASS_STORAGE:
		dmd_client_record(reset_dmd_client,
			USB_DMD_USB_RESET_ERROR,
			"[mass_storage][%s][spd:%s][%04x:%04x][%s][%s]",
			udev->devpath,
			usb_speed_string(udev->speed),
			le16_to_cpu(udev->descriptor.idVendor),
			le16_to_cpu(udev->descriptor.idProduct),
			udev->manufacturer ? udev->manufacturer : "unknown",
			udev->product ? udev->product : "unknown");
		break;

	case RESET_DMD_HUB:
		dmd_client_record(reset_dmd_client,
			USB_DMD_USB_RESET_ERROR,
			"[hub][%s][spd:%s][%04x:%04x][%s][%s]",
			udev->devpath,
			usb_speed_string(udev->speed),
			le16_to_cpu(udev->descriptor.idVendor),
			le16_to_cpu(udev->descriptor.idProduct),
			udev->manufacturer ? udev->manufacturer : "unknown",
			udev->product ? udev->product : "unknown");
		break;

	default:
		break;
	}

	return 0;
}

static struct kprobe usb_reset_kp = {
	.symbol_name	= "usb_reset_device",
	.pre_handler	= reset_kprobe_pre_handler,
};

int xr_usb_dmd_init(struct xring_usb *xr_usb)
{
	struct device *dev = NULL;
	int ret;

	if (!xr_usb) {
		pr_err("xr_usb is NULL\n");
		return -EINVAL;
	}

	dev = xr_usb->dev;

	reset_dmd_client = dmd_register_client(&reset_dmd_dev);
	if (!reset_dmd_client) {
		dev_err(dev, "dmd register failed\n");
		return -ENOMEM;
	}

	ret = register_kprobe(&usb_reset_kp);
	if (ret < 0) {
		dev_err(dev, "register_kprobe failed, ret=%d\n", ret);
		dmd_unregister_client(reset_dmd_client, &reset_dmd_dev);
		reset_dmd_client = NULL;
		return ret;
	}

	dev_info(dev, "kprobe on usb_reset_device registered\n");

	return 0;
}

void xr_usb_dmd_exit(void)
{
	unregister_kprobe(&usb_reset_kp);

	if (reset_dmd_client) {
		dmd_unregister_client(reset_dmd_client, &reset_dmd_dev);
		reset_dmd_client = NULL;
	}
}
