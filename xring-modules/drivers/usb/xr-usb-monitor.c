// SPDX-License-Identifier: GPL-2.0
/* Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Monitor usb event
 */

#include "xr-usb-core.h"

#include <linux/version.h>
#if IS_ENABLED(CONFIG_XRING_USB_DWC3)
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "gki-usb-612/dwc3/core.h"
#else
#include "gki-usb-618/dwc3/core.h"
#endif
#else
#include <dwc3/core.h>
#endif

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/usb.h>
#include <linux/usb/ch9.h>
#include <linux/usb/gadget.h>

struct xr_usb_kprobe_handler {
	const char *symbol_name;
	kprobe_pre_handler_t pre_handler;
	kprobe_post_handler_t post_handler;
};

static void xr_usb_enable_5g_u1u2(struct xring_usb *xr_usb, struct usb_gadget *g, enum usb_device_state state)
{
	static bool save_u1_u2_config;
	static bool dis_u1_entry_quirk;
	static bool dis_u2_entry_quirk;
	struct dwc3 *dwc = dev_get_platdata(&g->dev);

	if (!dwc) {
		pr_err("gadget plat data is null\n");
		return;
	}

	if (!save_u1_u2_config) {
		dis_u1_entry_quirk = dwc->dis_u1_entry_quirk;
		dis_u2_entry_quirk = dwc->dis_u2_entry_quirk;
		save_u1_u2_config = true;
	}

	if (!xr_usb->en_u1u2_at_5g)
		return;

	if (g->speed != USB_SPEED_SUPER || state <= USB_STATE_DEFAULT) {
		if (dwc->dis_u1_entry_quirk != dis_u1_entry_quirk)
			pr_info("restore dis u1 u2 quirk\n");
		dwc->dis_u1_entry_quirk = dis_u1_entry_quirk;
		dwc->dis_u2_entry_quirk = dis_u2_entry_quirk;
	} else if (state == USB_STATE_ADDRESS) {
		if (dwc->dis_u1_entry_quirk) {
			pr_info("overlay dis u1 u2 quirk\n");
			dwc->dis_u1_entry_quirk = false;
		}
		if (dwc->dis_u2_entry_quirk)
			dwc->dis_u2_entry_quirk = false;
	}
}

/* kprobe for usb_gadget_state */
static int __kprobes usb_gadget_set_state_pre_handler(struct kprobe *p, struct pt_regs *regs)
{
	struct xring_usb *xr_usb = container_of(p, struct xring_usb, kprobes[XR_USB_KPROBE_USB_GADGET_SET_STATE]);
	struct usb_gadget *gadget = (struct usb_gadget *)regs->regs[0];
	enum usb_device_state state = (enum usb_device_state)regs->regs[1];

	xr_usb_enable_5g_u1u2(xr_usb, gadget, state);

	return 0;
}

#define usb_gadget_set_state_post_handler NULL

#define XR_USB_KPROBE_ENTRY(name) {          \
	.symbol_name = #name,                \
	.pre_handler = name##_pre_handler,   \
	.post_handler = name##_post_handler, \
}

struct xr_usb_kprobe_handler xr_usb_kprobe_handles[] = {
	XR_USB_KPROBE_ENTRY(usb_gadget_set_state),
};

int xr_usb_register_kprobes(struct xring_usb *xr_usb)
{
	int i;
	int ret;

	BUILD_BUG_ON(ARRAY_SIZE(xr_usb_kprobe_handles) != XR_USB_KPROBE_NUM);

	for (i = 0; i < ARRAY_SIZE(xr_usb->kprobes); ++i) {
		xr_usb->kprobes[i].symbol_name = xr_usb_kprobe_handles[i].symbol_name;
		xr_usb->kprobes[i].pre_handler = xr_usb_kprobe_handles[i].pre_handler;
		xr_usb->kprobes[i].post_handler = xr_usb_kprobe_handles[i].post_handler;
		ret = register_kprobe(&xr_usb->kprobes[i]);
		if (ret < 0) {
			pr_err("register_kprobe %s failed, returned %d\n", xr_usb->kprobes[i].symbol_name, ret);
			goto err;
		}
	}

	return 0;
 err:
	while (i--) {
		pr_err("unregister_kprobe %d\n", i);
		unregister_kprobe(&xr_usb->kprobes[i]);
	}
	return ret;
}

void xr_usb_unregister_kprobes(struct xring_usb *xr_usb)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(xr_usb->kprobes); ++i)
		unregister_kprobe(&xr_usb->kprobes[i]);
}
