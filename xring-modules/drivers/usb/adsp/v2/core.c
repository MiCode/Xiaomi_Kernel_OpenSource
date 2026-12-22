// SPDX-License-Identifier: GPL-2.0
/*
 * core.c - Core Driver for XRing USB ADSP.
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#include "core.h"
#include "debugfs.h"
#include "hcd.h"
#include "ipc.h"
#include "xhci-helper.h"
#include "xr-usb-adsp.h"
#include "adsp-pm.h"

#include <xr-audio-memory.h>
#include <xr-audio-usb.h>
#include <core/usb.h>
#include <linux/atomic/atomic-instrumented.h>
#include <linux/completion.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/export.h>
#include <linux/gfp.h>
#include <linux/hid.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/mutex.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/pm.h>
#include <linux/pm_runtime.h>
#include <linux/if_link.h>
#include <linux/usb.h>
#include <linux/usb/audio.h>
#include <linux/usb/ch9.h>
#if IS_ENABLED(CONFIG_XRING_USB_XHCI_HCD)
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "../../gki-usb-612/host/xhci.h"
#include "../../gki-usb-612/host/xring-xhci-sideband.h"
#else
#include "../../gki-usb-618/host/xhci.h"
#include "../../gki-usb-618/host/xring-xhci-sideband.h"
#endif
#else
#include <host/xhci.h>
#include <linux/usb/xhci-sideband.h>
#endif

#define XR_USB_ADSP_DEFAULT_AUTOSUSPEND_DELAY 5000 /* ms */
#define XR_USB_ADSP_SHARED_BUF_TOTAL_SIZE     USB_MAX_SIZE
#define XR_USB_ADSP_SHARED_BUF_SIZE                                            \
	(XR_USB_ADSP_SHARED_BUF_TOTAL_SIZE / XR_USB_ADSP_SHARED_BUF_NUM)
#define USB_ADSP_STREAM_EMPTY_WAIT_TIMEOUT   5000 /* ms */

static DEFINE_MUTEX(g_usb_adsp_dev_mutex);

void xr_usb_adsp_dbg_trace(void (*trace)(struct va_format *), const char *fmt,
			   ...)
{
	struct va_format vaf;
	va_list args;

	va_start(args, fmt);
	vaf.fmt = fmt;
	vaf.va = &args;
	trace(&vaf);
	va_end(args);
}

/* Must called within usb_adsp->mutex */
int xr_usb_adsp_start_setting(struct xring_usb_adsp *usb_adsp,
		struct platform_device *xhci)
{
	struct xr_usb_adsp_hcd *adsp_hcd = NULL;
	int ret;

	pr_info("enter\n");
	if (!usb_adsp) {
		ret = -EINVAL;
		goto out;
	}

	adsp_hcd = usb_adsp->adsp_hcd;
	if (!xr_usb_adsp_hcd_valid(adsp_hcd)) {
		pr_err("usb adsp hcd invalid\n");
		ret = -ENODEV;
		goto out;
	}

	if (xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ORIGIN) {
		pr_err("usb adsp has been started\n");
		ret = 0;
		goto out;
	}

	xr_usb_adsp_hcd_set_state(adsp_hcd, USB_ADSP_HCD_STATE_SWITCH_ADSP);

	ret = xr_usb_adsp_switch_on(usb_adsp, xhci);
	if (ret) {
		pr_err("failed to switch to adsp - %d\n", ret);
		xr_usb_adsp_hcd_set_state(adsp_hcd, USB_ADSP_HCD_STATE_ORIGIN);
		goto out;
	}

	xr_usb_adsp_hcd_set_state(adsp_hcd, USB_ADSP_HCD_STATE_ADSP);
	WARN_ON(!try_module_get(THIS_MODULE));
out:
	pr_info("exit\n");
	return ret;
}

static int xr_usb_adsp_start(void *context, struct platform_device *xhci)
{
	int ret;
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)context;

	pr_info("enter\n");
	if (!usb_adsp || !xhci)
		return -EINVAL;

	mutex_lock(&usb_adsp->state_mutex);
	mutex_lock(&usb_adsp->mutex);

	pm_runtime_get_sync(usb_adsp->dev);
	ret = xr_usb_adsp_start_setting(usb_adsp, xhci);
	if (ret)
		pr_err("failed to start adsp - %d\n", ret);

	pm_runtime_mark_last_busy(usb_adsp->dev);
	pm_runtime_put_autosuspend(usb_adsp->dev);
	mutex_unlock(&usb_adsp->mutex);
	mutex_unlock(&usb_adsp->state_mutex);
	pr_info("exit\n");

	return ret;
}

/* Must called within usb_adsp->mutex */
int xr_usb_adsp_stop_setting(struct xring_usb_adsp *usb_adsp)
{
	int ret = 0;
	struct xr_usb_adsp_hcd *adsp_hcd = NULL;

	pr_info("enter\n");
	if (!usb_adsp)
		return -EINVAL;

	adsp_hcd = usb_adsp->adsp_hcd;
	if (!xr_usb_adsp_hcd_valid(adsp_hcd)) {
		pr_err("invalid adsp hcd\n");
		ret = -ENODEV;
		goto out;
	}

	if (atomic_read(&usb_adsp->stream_run) != 0) {
		pr_info("stream has not been removed all\n");
		ret = 0;
		goto out;
	}

	if (xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ADSP) {
		pr_info("not in adsp state\n");
		ret = 0;
		goto out;
	}

	xr_usb_adsp_hcd_set_state(adsp_hcd, USB_ADSP_HCD_STATE_SWITCH_ORIGIN);

	if (!usb_adsp->handling_adsp_exception) {
		ret = xr_usb_adsp_switch_off(usb_adsp);
	} else {
		pr_info("handling adsp exception\n");
		usb_adsp->xhci = NULL;
		usb_adsp->handling_adsp_exception = false;
	}

	xr_usb_adsp_hcd_set_state(adsp_hcd, USB_ADSP_HCD_STATE_ORIGIN);

	if (ret) {
		pr_err("failed to switch to adsp off - %d\n", ret);
		ret = 0;
		goto out;
	}

	module_put(THIS_MODULE);
out:
	pr_info("exit\n");
	return ret;
}

int xr_usb_adsp_stop(void *context)
{
	int ret = 0;
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)context;

	pr_info("enter\n");
	if (!usb_adsp)
		return -EINVAL;

	mutex_lock(&usb_adsp->state_mutex);
	mutex_lock(&usb_adsp->mutex);
	pm_runtime_get_noresume(usb_adsp->dev);

	ret = xr_usb_adsp_stop_setting(usb_adsp);
	if (ret)
		pr_err("failed to stop adsp - %d\n", ret);

	pm_runtime_put_sync_suspend(usb_adsp->dev);
	mutex_unlock(&usb_adsp->mutex);
	mutex_unlock(&usb_adsp->state_mutex);

	pr_info("exit\n");
	return ret;
}

struct xring_usb_adsp *of_xr_usb_adsp_get(const struct device_node *node)
{
	struct device_node *usb_adsp_node = NULL;
	struct platform_device *usb_adsp_dev = NULL;
	struct xring_usb_adsp *usb_adsp = NULL;

	if (!node)
		return ERR_PTR(-EINVAL);

	usb_adsp_node = of_parse_phandle(node, "usb-adsp", 0);
	if (!usb_adsp_node) {
		pr_err("failed to get usb_adsp node\n");
		return ERR_PTR(-ENODEV);
	}

	usb_adsp_dev = of_find_device_by_node(usb_adsp_node);
	if (!usb_adsp_dev) {
		pr_err("failed to get usb_adsp device\n");
		of_node_put(usb_adsp_node);
		return ERR_PTR(-ENODEV);
	}

	mutex_lock(&g_usb_adsp_dev_mutex);
	usb_adsp = platform_get_drvdata(usb_adsp_dev);
	if (!usb_adsp) {
		pr_err("failed to get usb_adsp\n");
		put_device(&usb_adsp_dev->dev);
	} else {
		WARN_ON(!try_module_get(THIS_MODULE));
	}
	mutex_unlock(&g_usb_adsp_dev_mutex);
	of_node_put(usb_adsp_node);

	return usb_adsp;
}
EXPORT_SYMBOL_GPL(of_xr_usb_adsp_get);

void of_xr_usb_adsp_put(struct xring_usb_adsp *usb_adsp)
{
	if (!usb_adsp)
		return;

	mutex_lock(&g_usb_adsp_dev_mutex);
	put_device(usb_adsp->dev);
	module_put(THIS_MODULE);
	mutex_unlock(&g_usb_adsp_dev_mutex);
}
EXPORT_SYMBOL_GPL(of_xr_usb_adsp_put);

enum xr_usb_adsp_usb_id_type {
	XR_USB_ADSP_USB_ID_HID = 0,
	XR_USB_ADSP_USB_ID_AUDIO_CTL,
	XR_USB_ADSP_USB_ID_AUDIO_DATA,
	XR_USB_ADSP_USB_ID_MAX,
};

static const struct usb_device_id xr_usb_adsp_usb_ids[] = {
	{ .match_flags = USB_DEVICE_ID_MATCH_INT_CLASS,
	  .bInterfaceClass = USB_INTERFACE_CLASS_HID },
	{ .match_flags = (USB_DEVICE_ID_MATCH_INT_CLASS |
			  USB_DEVICE_ID_MATCH_INT_SUBCLASS),
	  .bInterfaceClass = USB_CLASS_AUDIO,
	  .bInterfaceSubClass = USB_SUBCLASS_AUDIOCONTROL },
	{ .match_flags = (USB_DEVICE_ID_MATCH_INT_CLASS |
			  USB_DEVICE_ID_MATCH_INT_SUBCLASS),
	  .bInterfaceClass = USB_CLASS_AUDIO,
	  .bInterfaceSubClass = USB_SUBCLASS_AUDIOSTREAMING },
	{} /* Terminating entry */
};

static const struct usb_device_id xr_usb_adsp_quirk_support_ids[] = {
	{} /* Terminating entry */
};

static bool xr_usb_adsp_check_quirk_dev(struct usb_device *udev)
{
	const struct usb_device_id *match_id = NULL;

	/* Match quirk by device info */
	match_id = usb_device_match_id(udev, xr_usb_adsp_quirk_support_ids);
	if (!match_id)
		return false;

	return true;
}

static bool xr_usb_adsp_check_intf_has_eps(struct usb_interface *intf)
{
	int i;
	struct usb_host_interface *intf_alt = NULL;

	if (!intf->altsetting) {
		pr_err("intf has no altsetting\n");
		return false;
	}

	for (i = 0; i < intf->num_altsetting; i++) {
		intf_alt = intf->altsetting + i;
		if (intf_alt->desc.bNumEndpoints != 0) {
			pr_debug("intf[%d] alt[%d] has eps\n", intf_alt->desc.bInterfaceNumber,
					intf_alt->desc.bAlternateSetting);
			return true;
		}
	}

	return false;
}

bool xr_usb_adsp_check_supp_acpu_sleep(struct usb_device *udev)
{
	int i, j, found_type;
	bool is_audio = false;

	/* is root hub */
	if (!udev->parent)
		return false;

	if (!udev->actconfig) {
		pr_err("udev has no active configuration\n");
		return false;
	}

	/* is behind hub */
	if (udev->parent->parent)
		return false;


	if (xr_usb_adsp_check_quirk_dev(udev)) {
		pr_err("quirk audio dev not sleep\n");
		return false;
	}

	for (i = 1; i < udev->actconfig->desc.bNumInterfaces; i++) {
		struct usb_interface *usb_intf = udev->actconfig->interface[i];

		if (!usb_intf) {
			pr_debug("udev has invalid interface\n");
			return false;
		}

		if (!usb_intf->cur_altsetting) {
			pr_debug("interface has no invalid altsetting\n");
			return false;
		}

		found_type = -1;
		for (j = 0; j < XR_USB_ADSP_USB_ID_MAX; j++) {
			if (usb_match_one_id(usb_intf,
					     &xr_usb_adsp_usb_ids[j])) {
				found_type = j;
				break;
			}
		}

		pr_debug("usb_intf check dev intf:%d found_type:%d\n", i, found_type);

		if ((found_type == -1) && xr_usb_adsp_check_intf_has_eps(usb_intf)) {
			pr_info("check udev not support acpu sleep\n");
			return false;
		}

		if (found_type == XR_USB_ADSP_USB_ID_AUDIO_DATA)
			is_audio = true;
	}

	return is_audio;
}

static bool xr_usb_adsp_check_supp_usb_sleep(struct usb_device *udev)
{
	struct usb_host_config *config = udev->actconfig;
	int i;
	bool has_hid = false;
	bool remote_wakeup_supp = false;

	if (!config) {
		pr_err("check udev sleep support with no config\n");
		return false;
	}

	if (config->desc.bmAttributes & USB_CONFIG_ATT_WAKEUP)
		remote_wakeup_supp = true;

	for (i = 0; i < config->desc.bNumInterfaces; i++) {
		struct usb_interface *usb_intf = config->interface[i];

		if (!usb_intf) {
			pr_debug("udev has invalid interface\n");
			return false;
		}

		if (usb_match_one_id(usb_intf,
				&xr_usb_adsp_usb_ids[XR_USB_ADSP_USB_ID_HID])) {
			has_hid = true;
			break;
		}
	}

	if ((!has_hid || (has_hid && remote_wakeup_supp))) {
		pr_info("found usb audio device support usb suspend\n");
		return true;
	}

	return false;
}

static void xr_usb_adsp_udev_add(struct xring_usb_adsp *usb_adsp,
				 struct usb_device *udev)
{
	mutex_lock(&usb_adsp->mutex);
	if (!xr_usb_adsp_check_supp_acpu_sleep(udev)) {
		mutex_unlock(&usb_adsp->mutex);
		return;
	}

	pr_info("find usb audio dev in root port\n");
	usb_adsp->root_udev = udev;
	xr_usb_adsp_type_add(&usb_adsp->adsp_pm_type, &usb_adsp->root_udev->dev);

	if (xr_usb_adsp_check_supp_usb_sleep(udev) && usb_adsp->support_suspend)
		usb_adsp->autosuspend = true;

	if (usb_adsp->autosuspend) {
		pm_runtime_get_sync(usb_adsp->dev);
		pm_runtime_set_autosuspend_delay(&usb_adsp->root_udev->dev,
						USB_ADSP_AUTOSUSPEND_DELAY);
		usb_enable_autosuspend(usb_adsp->root_udev);
	}

	if (xr_usb_queue_adsp_on(usb_adsp->xr_usb, true))
		pr_err("failed to queue adsp on\n");

	mutex_unlock(&usb_adsp->mutex);
}

static void xr_usb_adsp_ensure_remove_streamlist(struct xring_usb_adsp *usb_adsp)
{
	struct audio_udev_stream *stream = NULL;
	struct audio_udev_stream *tmp = NULL;

	if (!usb_adsp)
		return;

	list_for_each_entry_safe(stream, tmp, &usb_adsp->stream_list, list) {
		pr_info("remove udev_stream data_ep(#%d), sync_ep(#%d) from stream list\n",
			stream->data_ep_index, stream->sync_ep_index);

		list_del(&stream->list);
		kfree(stream);
	}

	INIT_LIST_HEAD(&usb_adsp->stream_list);
	pr_info("stream list cleared\n");
}

static void xr_usb_adsp_udev_remove(struct xring_usb_adsp *usb_adsp,
				    struct usb_device *udev)
{
	mutex_lock(&usb_adsp->mutex);

	if (usb_adsp->cur_audio_udev == udev)
		usb_adsp->cur_audio_udev = NULL;

	if (usb_adsp->root_udev == udev) {
		if (usb_adsp->autosuspend) {
			usb_disable_autosuspend(usb_adsp->root_udev);
			/*
			 * If the USB device was runtime-suspended when it was
			 * physically disconnected, xr_adsp_usb_runtime_resume
			 * will never be called. Clean up the pending flag and
			 * balance the PM reference count that was dropped by
			 * xr_adsp_usb_runtime_suspend.
			 */
			if (atomic_cmpxchg(&usb_adsp->udev_suspend_pending, 1, 0) == 1) {
				pr_info("udev disconnect while suspended, clean up pending\n");
				pm_runtime_get(usb_adsp->dev);
			}
			pm_runtime_mark_last_busy(usb_adsp->dev);
			pm_runtime_put_autosuspend(usb_adsp->dev);
		}

		usb_adsp->autosuspend = false;
		WARN_ON(atomic_read(&usb_adsp->stream_run));
		atomic_set(&usb_adsp->stream_run, 0);
		xr_usb_adsp_ensure_remove_streamlist(usb_adsp);

		xr_usb_adsp_type_remove(&usb_adsp->adsp_pm_type,
					&usb_adsp->root_udev->dev);
		usb_adsp->root_udev = NULL;
		if (xr_usb_queue_adsp_on(usb_adsp->xr_usb, false))
			pr_err("failed to queue adsp off\n");
		usb_adsp->quirks = 0;
	}

	mutex_unlock(&usb_adsp->mutex);
}

static void xr_usb_adsp_ubus_add(struct xring_usb_adsp *usb_adsp,
				 struct usb_bus *ubus)
{
	struct usb_hcd *hcd = bus_to_hcd(ubus);

	mutex_lock(&usb_adsp->mutex);
	xr_usb_adsp_hcd_add(usb_adsp->adsp_hcd, hcd);
	mutex_unlock(&usb_adsp->mutex);
}

static void xr_usb_adsp_ubus_remove(struct xring_usb_adsp *usb_adsp,
				    struct usb_bus *ubus)
{
	struct usb_hcd *hcd = bus_to_hcd(ubus);

	pr_info("adsp_ubus remove\n");
	xr_usb_adsp_stop(usb_adsp);
	mutex_lock(&usb_adsp->mutex);
	xr_usb_adsp_hcd_remove(usb_adsp->adsp_hcd, hcd);
	mutex_unlock(&usb_adsp->mutex);
}

static int xr_usb_adsp_udev_notify(struct notifier_block *self,
				   unsigned long action, void *dev)
{
	struct xring_usb_adsp *usb_adsp =
		container_of(self, struct xring_usb_adsp, udev_nb);

	switch (action) {
	case USB_DEVICE_ADD:
		xr_usb_adsp_udev_add(usb_adsp, dev);
		break;
	case USB_DEVICE_REMOVE:
		xr_usb_adsp_udev_remove(usb_adsp, dev);
		break;
	case USB_BUS_ADD:
		xr_usb_adsp_ubus_add(usb_adsp, dev);
		break;
	case USB_BUS_REMOVE:
		xr_usb_adsp_ubus_remove(usb_adsp, dev);
		break;
	default:
		break;
	}
	return NOTIFY_OK;
}

static int xr_usb_adsp_shared_buf_init(struct xr_usb_adsp_shared_buf_pool *pool)
{
	unsigned int i;
	uint32_t phy_addr = 0;

	pool->virt_addr = (u8 *)xr_audio_memory_alloc(
		USB_AUD_MEM, NULL, &phy_addr, XR_USB_ADSP_SHARED_BUF_TOTAL_SIZE);
	if (!pool->virt_addr) {
		pr_err("failed to ioremap shared buffer\n");
		return -ENOMEM;
	}
	spin_lock_init(&pool->lock);
	pool->usage_map = 0;
	for (i = 0; i < XR_USB_ADSP_SHARED_BUF_NUM; ++i) {
		pool->bufs[i].addr = phy_addr + i * XR_USB_ADSP_SHARED_BUF_SIZE;
		pool->bufs[i].len = XR_USB_ADSP_SHARED_BUF_SIZE;
		pool->bufs[i].virt_addr =
			pool->virt_addr + i * XR_USB_ADSP_SHARED_BUF_SIZE;
		pool->bufs[i].index = i;
		pool->bufs[i].merge_num = 1;
	}

	return 0;
}

const struct xr_usb_adsp_shared_buf *
xr_usb_adsp_get_shared_buf(struct xring_usb_adsp *usb_adsp, u32 len)
{
	unsigned long free_bit;
	u32 merge_num;
	u32 merge_mask;
	struct xr_usb_adsp_shared_buf *buf = NULL;
	bool found = false;

	if (!usb_adsp || len > XR_USB_ADSP_SHARED_BUF_TOTAL_SIZE)
		return NULL;
	if (!usb_adsp->buf_pool.virt_addr)
		return NULL;

	merge_num = (len + XR_USB_ADSP_SHARED_BUF_SIZE - 1) /
		    XR_USB_ADSP_SHARED_BUF_SIZE;
	if (merge_num > XR_USB_ADSP_SHARED_BUF_NUM || merge_num == 0)
		return NULL;

	merge_mask = BIT(merge_num) - 1;

	spin_lock(&usb_adsp->buf_pool.lock);
	do {
		free_bit = find_first_zero_bit(&usb_adsp->buf_pool.usage_map,
					       XR_USB_ADSP_SHARED_BUF_NUM);
		if (free_bit + merge_num <= XR_USB_ADSP_SHARED_BUF_NUM &&
		    !((usb_adsp->buf_pool.usage_map >> free_bit) & merge_mask))
			found = true;
	} while (!found && free_bit < XR_USB_ADSP_SHARED_BUF_NUM);

	if (found) {
		usb_adsp->buf_pool.usage_map |= merge_mask << free_bit;
		buf = &usb_adsp->buf_pool.bufs[free_bit];
		buf->merge_num = merge_num;
		buf = buf->virt_addr ? buf : NULL;
	}
	spin_unlock(&usb_adsp->buf_pool.lock);

	return buf;
}

void xr_usb_adsp_put_shared_buf(struct xring_usb_adsp *usb_adsp,
				const struct xr_usb_adsp_shared_buf *buf)
{
	u32 merge_mask;

	if (!usb_adsp || !buf)
		return;
	if (!usb_adsp->buf_pool.virt_addr)
		return;
	if (buf->index >= XR_USB_ADSP_SHARED_BUF_NUM)
		return;

	spin_lock(&usb_adsp->buf_pool.lock);
	merge_mask = BIT(buf->merge_num) - 1;
	usb_adsp->buf_pool.usage_map &= ~(merge_mask << buf->index);
	spin_unlock(&usb_adsp->buf_pool.lock);
}

static void
xr_usb_adsp_shared_buf_exit(struct xr_usb_adsp_shared_buf_pool *pool)
{
	if (pool->virt_addr) {
		xr_audio_memory_free(USB_AUD_MEM, NULL,
			XR_USB_ADSP_SHARED_BUF_TOTAL_SIZE,
			pool->virt_addr, 0);
		pool->virt_addr = NULL;
	}
}

static void xr_usb_adsp_exception_pre_handler(void *priv)
{
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)priv;

	if (!usb_adsp) {
		pr_err("priv is null\n");
		return;
	}

	mutex_lock(&usb_adsp->mutex);

	if (!usb_adsp->root_udev && !usb_adsp->cur_audio_udev) {
		usb_adsp->handling_adsp_exception = true;
		mutex_unlock(&usb_adsp->mutex);
		return;
	}

	pr_info("handle adsp exception\n");

	xr_usb_adsp_irq_close(usb_adsp->xr_usb);

	usb_adsp->handling_adsp_exception = true;
	xr_usb_exit_wait_ipc(usb_adsp);
	mutex_unlock(&usb_adsp->mutex);
}

static void xr_usb_adsp_exception_post_handler(void *priv)
{
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)priv;
	long wait_ret;
	int ret;

	if (!usb_adsp) {
		pr_err("priv is null\n");
		return;
	}

	mutex_lock(&usb_adsp->mutex);
	if (!usb_adsp->root_udev && !usb_adsp->cur_audio_udev)
		goto out;

	pr_info("adsp exception post handler\n");

	mutex_unlock(&usb_adsp->mutex);
	wait_ret = wait_event_timeout(usb_adsp->stream_wait,
			list_empty(&usb_adsp->stream_list),
			msecs_to_jiffies(USB_ADSP_STREAM_EMPTY_WAIT_TIMEOUT));
	if (wait_ret == 0) {
		pr_err("wait stream empty timeout\n");
		if (xr_usb_queue_adsp_restart(usb_adsp->xr_usb))
			pr_err("failed to queue adsp restart\n");
		return;
	}

	mutex_lock(&usb_adsp->mutex);
	if (usb_adsp->root_udev) {
		pm_runtime_get_sync(usb_adsp->dev);
		ret = xr_usb_adsp_stop_setting(usb_adsp);
		if (ret)
			pr_err("failed to stop adsp exception. %d\n", ret);

		if (xr_usb_queue_adsp_exception(usb_adsp->xr_usb))
			pr_err("failed to queue adsp exception\n");

		pm_runtime_mark_last_busy(usb_adsp->dev);
		pm_runtime_put_autosuspend(usb_adsp->dev);
	}

	xr_usb_adsp_irq_open(usb_adsp->xr_usb);
out:
	usb_adsp->handling_adsp_exception = false;
	mutex_unlock(&usb_adsp->mutex);
}

static bool udev_supp_adsp(void *priv)
{
	struct usb_device *udev = (struct usb_device *)priv;

	if (!udev) {
		pr_err("priv is null\n");
		return false;
	}

	return xr_usb_adsp_check_supp_acpu_sleep(udev);
}

static void xr_usb_adsp_register_audio_func(struct xring_usb_adsp *usb_adsp)
{
	struct recovery_ops *ops = NULL;

	ops = &usb_adsp->adsp_recovery_ops;
	ops->pre_recovery = xr_usb_adsp_exception_pre_handler;
	ops->post_recovery = xr_usb_adsp_exception_post_handler;
	usb_adsp->adsp_recovery_action = xr_adsp_ssr_register(ops, usb_adsp);
	if (usb_adsp->adsp_recovery_action == NULL)
		pr_err("failed to register adsp ssr action\n");

	usb2aud_cb_register(udev_supp_adsp, usb_adsp);
}

static void xr_usb_adsp_unregister_audio_func(struct xring_usb_adsp *usb_adsp)
{
	if (usb_adsp->adsp_recovery_action != NULL) {
		xr_adsp_ssr_unregister(usb_adsp->adsp_recovery_action);
		usb_adsp->adsp_recovery_action = NULL;
	}

	usb2aud_cb_unregister();
}

static struct usb_interface *get_audio_interface(struct usb_device *udev)
{
	struct usb_interface *usb_intf = NULL;
	int i;

	if (!udev->actconfig) {
		pr_err("udev has no active configuration\n");
		return NULL;
	}

	for (i = 1; i < udev->actconfig->desc.bNumInterfaces; i++) {
		usb_intf = udev->actconfig->interface[i];
		if (!usb_intf) {
			pr_debug("udev has invalid interface\n");
			return NULL;
		}

		if (!usb_intf->cur_altsetting) {
			pr_debug("interface has no invalid altsetting\n");
			return NULL;
		}

		if (usb_match_one_id(usb_intf,
			&xr_usb_adsp_usb_ids[XR_USB_ADSP_USB_ID_AUDIO_DATA])) {
			pr_info("found sideband interface\n");
			return usb_intf;
		}
	}

	return NULL;
}

static int xr_xhci_enable_interrupter(struct xhci_interrupter *ir)
{
	u32 iman;

	if (!ir || !ir->ir_set)
		return -EINVAL;

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
	iman = readl(&ir->ir_set->irq_pending);
	writel(ER_IRQ_ENABLE(iman), &ir->ir_set->irq_pending);
#else
	iman = readl(&ir->ir_set->iman);
	iman &= ~IMAN_IP;
	iman |= IMAN_IE;
	writel(iman, &ir->ir_set->iman);

	/* Read operation to guarantee the write has been flushed from posted buffers */
	readl(&ir->ir_set->iman);
#endif

	return 0;
}

int xr_usb_adsp_register_second_interrupter(struct xring_usb_adsp *usb_adsp, struct usb_device *udev)
{
	int ret;
	struct xhci_sideband *sb = NULL;
	struct usb_interface *usb_intf = NULL;

	usb_intf = get_audio_interface(udev);
	if (!usb_intf) {
		pr_err("failed to register sec intr with no audio intf\n");
		return -ENOENT;
	}

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	sb = xring_xhci_sideband_register(usb_intf, XHCI_SIDEBAND_VENDOR, NULL);
#else
	sb = xhci_sideband_register(usb_intf, XHCI_SIDEBAND_VENDOR, NULL);
#endif
	if (!sb) {
		pr_err("failed to register second interrupter\n");
		return -ENOENT;
	}

	if (!sb->xhci)  {
		pr_err("sideband xhci invalid\n");
		return -ENOENT;
	}

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	ret = xring_xhci_sideband_create_interrupter(sb, 0, false,
				sb->xhci->imod_interval, 1);
#else
	ret = xhci_sideband_create_interrupter(sb, 0, false,
				sb->xhci->imod_interval, 1);
#endif
	if (ret < 0) {
		pr_err("failed to create second interrupter\n");
		goto err;
	}

	ret = xr_xhci_enable_interrupter(sb->ir);
	if (ret < 0) {
		pr_err("failed to enable second interrupter\n");
		goto err;
	}

	usb_adsp->sb = sb;

	pr_info("register second interrupter success\n");
	return 0;

err:
#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	xring_xhci_sideband_unregister(sb);
#else
	xhci_sideband_unregister(sb);
#endif
	usb_adsp->sb = NULL;
	return ret;
}

void xr_usb_adsp_unregister_second_interrupter(struct xring_usb_adsp *usb_adsp, struct usb_device *udev)
{
	if (!usb_adsp->sb) {
		pr_info("xhci-sideband has been removed\n");
		return;
	}

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	xring_xhci_sideband_unregister(usb_adsp->sb);
#else
	xhci_sideband_unregister(usb_adsp->sb);
#endif
	usb_adsp->sb = NULL;

	pr_info("unregister second interrupter success\n");
}

static void xr_usb_adsp_register_snd_stream_notify(struct xring_usb_adsp *usb_adsp)
{
	struct snd_ops *ops = NULL;

	pr_info("enter\n");

	ops = &usb_adsp->adsp_snd_ops;
	ops->start_stream = xr_usb_adsp_start_stream;
	ops->port_offload = udev_supp_adsp;
	/* todo snd driver register */
	usb2aud_ops_register((void *)ops, (void *)usb_adsp);
}

static void xr_usb_adsp_unregister_snd_stream_notify(struct xring_usb_adsp *usb_adsp)
{
	pr_info("enter\n");
	usb2aud_ops_unregister();
}

bool adsp_check_audio_udev(struct usb_device *udev)
{
	struct usb_host_config *config = NULL;
	bool is_audio = false;
	int i;

	if (!udev) {
		pr_err("check audio udev with no udev\n");
		return false;
	}

	config = udev->actconfig;
	if (!config) {
		pr_err("check audio udev with no config\n");
		return false;
	}

	for (i = 0; i < config->desc.bNumInterfaces; i++) {
		struct usb_interface *usb_intf = config->interface[i];

		if (!usb_intf) {
			pr_debug("udev has invalid interface\n");
			return false;
		}

		if (usb_match_one_id(usb_intf,
		    &xr_usb_adsp_usb_ids[XR_USB_ADSP_USB_ID_AUDIO_DATA])) {
			is_audio = true;
			break;
		}
	}

	pr_info("usb audio device\n");
	return is_audio;
}

void adsp_add_audio_udev(struct xring_usb_adsp *usb_adsp,
			 struct usb_device *udev)
{
	struct audio_udev *audio_udev;
	int slot_id;

	/* allocate and init audio_dev structure */
	audio_udev = kzalloc(sizeof(*audio_udev), GFP_KERNEL);
	if (!audio_udev)
		return;

	/* set udev_device */
	audio_udev->udev = udev;

	/* add audio_dev to audio_dev_list */
	spin_lock(&usb_adsp->audio_dev_lock);
	list_add_tail(&audio_udev->list, &usb_adsp->audio_dev_list);
	spin_unlock(&usb_adsp->audio_dev_lock);
	slot_id = udev->slot_id;
	pr_info("add audio_dev slot(#%d) to audio list\n", slot_id);
}

void adsp_remove_audio_udev(struct xring_usb_adsp *usb_adsp,
			    struct usb_device *udev)
{
	struct audio_udev *audio_udev = NULL;
	struct audio_udev *tmp = NULL;
	struct audio_udev *tmp_n = NULL;
	int slot_id;

	spin_lock(&usb_adsp->audio_dev_lock);
	list_for_each_entry_safe(tmp, tmp_n, &usb_adsp->audio_dev_list, list) {
		if (!tmp) {
			pr_info("No audio device in list\n");
			break;
		}

		if (tmp->udev == udev) {
			list_del(&tmp->list);
			audio_udev = tmp;
			break;
		}
	}
	spin_unlock(&usb_adsp->audio_dev_lock);

	slot_id = udev->slot_id;
	if (audio_udev) {
		kfree(audio_udev);
		pr_info("remove audio_dev slot(#%d) from audio list\n", slot_id);
	} else {
		pr_err("failed to remove audio_dev slot(#%d) from audio list\n", slot_id);
	}
}

bool adsp_check_udev_on_list(struct xring_usb_adsp *usb_adsp,
			     struct usb_device *udev)
{
	struct audio_udev *audio_udev = NULL;
	struct audio_udev *tmp = NULL;
	bool found = false;

	spin_lock(&usb_adsp->audio_dev_lock);
	list_for_each_entry_safe(audio_udev, tmp, &usb_adsp->audio_dev_list, list) {
		if (!audio_udev) {
			pr_info("No audio device in list\n");
			break;
		}

		if (audio_udev->udev == udev) {
			found = true;
			break;
		}
	}
	spin_unlock(&usb_adsp->audio_dev_lock);

	return found;
}

static int xr_usb_adsp_xhci_suspend(void *context)
{
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)context;
	struct usb_hcd *primary_hcd = NULL;
	struct xhci_hcd *xhci = NULL;
	struct xhci_port **ports = NULL;
	unsigned long flags;
	unsigned int portsc, port_val;

	pr_info("enter\n");
	if (!usb_adsp) {
		pr_err("context is not valid\n");
		return -ENOENT;
	}

	mutex_lock(&usb_adsp->mutex);
	if (!usb_adsp->xhci) {
		mutex_unlock(&usb_adsp->mutex);
		pr_err("adsp xhci_hcd has been removed\n");
		return -ENOENT;
	}
	primary_hcd = dev_get_drvdata(&usb_adsp->xhci->dev);
	mutex_unlock(&usb_adsp->mutex);
	if (!primary_hcd) {
		pr_err("usb hcd has removed\n");
		return -ENODEV;
	}

	xhci = hcd_to_xhci(primary_hcd);
	if (!xhci) {
		pr_err("xhci hcd has removed\n");
		return -ENODEV;
	}

	ports = xhci->usb2_rhub.ports;
	spin_lock_irqsave(&xhci->lock, flags);
	portsc = readl(ports[XHCI_USB2_PORT]->addr);
	port_val = xhci_port_state_to_neutral(portsc);
	if (portsc & PORT_CONNECT) {
		port_val |= PORT_WKOC_E | PORT_WKDISC_E;
		port_val &= ~PORT_WKCONN_E;
	} else {
		spin_unlock_irqrestore(&xhci->lock, flags);
		return -EINVAL;
	}
	writel(port_val, ports[XHCI_USB2_PORT]->addr);
	spin_unlock_irqrestore(&xhci->lock, flags);

	return 0;
}

static int xr_usb_adsp_xhci_resume(void *context)
{
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)context;
	struct usb_hcd *primary_hcd = NULL;
	struct xhci_hcd *xhci = NULL;
	struct xhci_port **ports = NULL;
	struct xhci_intr_reg __iomem *ir_set = NULL;
	unsigned long flags;
	unsigned int portsc;
	u64 temp_64;

	pr_info("enter\n");
	if (!usb_adsp) {
		pr_err("context is not valid\n");
		return -ENOENT;
	}

	mutex_lock(&usb_adsp->mutex);
	if (!usb_adsp->xhci) {
		mutex_unlock(&usb_adsp->mutex);
		pr_err("adsp xhci_hcd has been removed\n");
		return -ENOENT;
	}
	primary_hcd = dev_get_drvdata(&usb_adsp->xhci->dev);
	mutex_unlock(&usb_adsp->mutex);
	if (!primary_hcd) {
		pr_err("usb hcd has removed\n");
		return -ENODEV;
	}

	xhci = hcd_to_xhci(primary_hcd);
	if (!xhci) {
		pr_err("xhci hcd has removed\n");
		return -ENODEV;
	}

	ir_set = usb_adsp_get_xhci_ir_set(xhci);
	if (!ir_set) {
		pr_err("get ir failed\n");
		return -EINVAL;
	}

	ports = xhci->usb2_rhub.ports;
	spin_lock_irqsave(&xhci->lock, flags);
	portsc = readl(ports[XHCI_USB2_PORT]->addr);
	portsc = xhci_port_state_to_neutral(portsc);
	portsc &= ~(PORT_RWC_BITS | PORT_CEC | PORT_WAKE_BITS);
	writel(portsc, ports[XHCI_USB2_PORT]->addr);

	temp_64 = xhci_read_64(xhci, &ir_set->erst_dequeue);
	temp_64 |= XHCI_EHB;
	xhci_write_64(xhci, temp_64, &ir_set->erst_dequeue);
	spin_unlock_irqrestore(&xhci->lock, flags);

	pr_info("exit\n");
	return 0;
}

static int xr_usb_adsp_probe(struct platform_device *pdev)
{
	int ret;
	struct device *dev = &pdev->dev;
	struct xring_usb_adsp *usb_adsp = NULL;

	usb_adsp = devm_kzalloc(dev, sizeof(*usb_adsp), GFP_KERNEL);
	if (!usb_adsp)
		return -ENOMEM;

	usb_adsp->dev = dev;
	usb_adsp->ops.start = xr_usb_adsp_start;
	usb_adsp->ops.stop = xr_usb_adsp_stop;
	usb_adsp->ops.resume = xr_usb_adsp_xhci_resume;
	usb_adsp->ops.suspend = xr_usb_adsp_xhci_suspend;
	usb_adsp->ops.context = usb_adsp;

	device_init_wakeup(dev, true);
	pm_runtime_get_noresume(dev);
	pm_runtime_set_active(dev);
	pm_runtime_use_autosuspend(dev);
	pm_runtime_set_autosuspend_delay(dev,
					 XR_USB_ADSP_DEFAULT_AUTOSUSPEND_DELAY);
	pm_runtime_enable(dev);

	pm_runtime_forbid(dev);

	usb_adsp->xr_usb = xr_usb_port_of_get(dev->of_node);
	if (IS_ERR_OR_NULL(usb_adsp->xr_usb)) {
		dev_err(dev, "failed to get xr_usb\n");
		usb_adsp->xr_usb = NULL;
		ret = -EPROBE_DEFER;
		goto err_pm_put;
	}

	usb_adsp->support_suspend = device_property_read_bool(usb_adsp->dev, "support-suspend");

	ret = xr_usb_adsp_ops_register(usb_adsp->xr_usb, &usb_adsp->ops);
	if (ret) {
		dev_err(dev, "failed to register ops\n");
		goto err_xr_usb_put;
	}

	usb_adsp->ipc = xr_usb_adsp_ipc_create(dev, usb_adsp);
	if (IS_ERR(usb_adsp->ipc)) {
		dev_err(dev, "failed to init ipc\n");
		ret = PTR_ERR(usb_adsp->ipc);
		goto err_remove_ops;
	}

	usb_adsp->adsp_hcd = xr_usb_adsp_hcd_create(dev, usb_adsp);
	if (IS_ERR(usb_adsp->adsp_hcd)) {
		dev_err(dev, "failed to init adsp_hcd\n");
		ret = PTR_ERR(usb_adsp->adsp_hcd);
		goto err_put_ipc;
	}

	ret = xr_usb_adsp_type_create(dev, usb_adsp);
	if (ret) {
		dev_err(dev, "failed to init audio pm\n");
		goto err_put_hcd;
	}

	ret = xr_usb_adsp_shared_buf_init(&usb_adsp->buf_pool);
	if (ret) {
		dev_err(dev, "failed to init shared buffer pool\n");
		goto err_put_pm;
	}

	mutex_init(&usb_adsp->mutex);
	mutex_init(&usb_adsp->state_mutex);

	atomic_set(&usb_adsp->udev_suspend_pending, 0);

	ret = xr_usb_adsp_debugfs_init(usb_adsp);
	if (ret) {
		dev_err(dev, "debugfs init failed\n");
		goto err_put_pm;
	}

	xr_usb_adsp_register_audio_func(usb_adsp);
	xr_usb_adsp_register_snd_stream_notify(usb_adsp);
	init_waitqueue_head(&usb_adsp->stream_wait);
	usb_adsp->udev_nb.notifier_call = xr_usb_adsp_udev_notify;
	usb_register_notify(&usb_adsp->udev_nb);

	mutex_lock(&g_usb_adsp_dev_mutex);
	platform_set_drvdata(pdev, usb_adsp);
	mutex_unlock(&g_usb_adsp_dev_mutex);

	spin_lock_init(&usb_adsp->audio_dev_lock);
	INIT_LIST_HEAD(&usb_adsp->audio_dev_list);
	INIT_LIST_HEAD(&usb_adsp->stream_list);

	pm_runtime_allow(dev);
	pm_runtime_put_sync_suspend(dev);
	dev_info(dev, "probe finished\n");

	return 0;

err_put_pm:
	xr_usb_adsp_type_destroy(dev, usb_adsp);

err_put_hcd:
	xr_usb_adsp_hcd_destroy(dev, usb_adsp->adsp_hcd);
	usb_adsp->adsp_hcd = NULL;
err_put_ipc:
	xr_usb_adsp_ipc_destroy(dev, usb_adsp->ipc);
	usb_adsp->ipc = NULL;
err_remove_ops:
	xr_usb_adsp_ops_unregister(usb_adsp->xr_usb);
err_xr_usb_put:
	xr_usb_port_of_put(usb_adsp->xr_usb);
	usb_adsp->xr_usb = NULL;
err_pm_put:
	pm_runtime_allow(dev);
	pm_runtime_disable(dev);
	pm_runtime_dont_use_autosuspend(dev);
	pm_runtime_set_suspended(dev);
	pm_runtime_put_noidle(dev);

	return ret;
}

static void xr_usb_adsp_remove(struct platform_device *pdev)
{
	struct xring_usb_adsp *usb_adsp = platform_get_drvdata(pdev);

	mutex_lock(&g_usb_adsp_dev_mutex);
	platform_set_drvdata(pdev, NULL);
	mutex_unlock(&g_usb_adsp_dev_mutex);

	pm_runtime_get_sync(&pdev->dev);

	xr_usb_adsp_unregister_snd_stream_notify(usb_adsp);
	xr_usb_adsp_unregister_audio_func(usb_adsp);
	xr_usb_adsp_ops_unregister(usb_adsp->xr_usb);
	xr_usb_port_of_put(usb_adsp->xr_usb);
	usb_adsp->xr_usb = NULL;

	xr_usb_adsp_debugfs_exit(usb_adsp);
	usb_unregister_notify(&usb_adsp->udev_nb);
	xr_usb_adsp_hcd_destroy(&pdev->dev, usb_adsp->adsp_hcd);
	usb_adsp->adsp_hcd = NULL;
	xr_usb_adsp_type_destroy(&pdev->dev, usb_adsp);
	xr_usb_adsp_ipc_destroy(&pdev->dev, usb_adsp->ipc);
	usb_adsp->ipc = NULL;
	xr_usb_adsp_shared_buf_exit(&usb_adsp->buf_pool);

	pm_runtime_allow(&pdev->dev);
	pm_runtime_disable(&pdev->dev);
	pm_runtime_dont_use_autosuspend(&pdev->dev);
	pm_runtime_put_noidle(&pdev->dev);

	pm_runtime_set_suspended(&pdev->dev);
	device_init_wakeup(&pdev->dev, false);
}

#ifdef CONFIG_PM_SLEEP
static int xr_usb_adsp_suspend(struct device *dev)
{
	struct xring_usb_adsp *usb_adsp = dev_get_drvdata(dev);
	struct xr_usb_adsp_hcd *adsp_hcd = NULL;
	int ret = 0;

	dev_info(dev, "enter");
	mutex_lock(&usb_adsp->mutex);
	adsp_hcd = usb_adsp->adsp_hcd;
	if (xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ORIGIN &&
	    xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ADSP) {
		pr_err("usb adsp busy\n");
		ret = -EBUSY;
	}
	mutex_unlock(&usb_adsp->mutex);

	dev_info(dev, "exit");

	return ret;
}

static int xr_usb_adsp_resume(struct device *dev)
{
	dev_info(dev, "enter");

	return 0;
}

static int xr_usb_adsp_suspend_late(struct device *dev)
{
	struct xring_usb_adsp *usb_adsp = dev_get_drvdata(dev);
	struct xr_usb_adsp_hcd *adsp_hcd = NULL;
	int ret = 0;

	dev_info(dev, "enter");
	mutex_lock(&usb_adsp->mutex);
	adsp_hcd = usb_adsp->adsp_hcd;
	if (xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ORIGIN &&
	    xr_usb_adsp_hcd_get_state(adsp_hcd) != USB_ADSP_HCD_STATE_ADSP) {
		pr_err("usb adsp busy\n");
		ret = -EBUSY;
		mutex_unlock(&usb_adsp->mutex);
		return ret;
	}

	usb_adsp->suspending = false;
	usb_adsp->suspended = true;
	mutex_unlock(&usb_adsp->mutex);
	xr_usb_adsp_ipc_suspend(usb_adsp->ipc);

	dev_info(dev, "exit");

	return ret;
}

static int xr_usb_adsp_resume_early(struct device *dev)
{
	dev_info(dev, "enter");

	return 0;
}

static int xr_usb_adsp_pm_prepare(struct device *dev)
{
	struct xring_usb_adsp *usb_adsp = dev_get_drvdata(dev);

	dev_info(dev, "enter");
	mutex_lock(&usb_adsp->mutex);
	usb_adsp->suspending = true;
	mutex_unlock(&usb_adsp->mutex);

	dev_info(dev, "exit");

	return 0;
}

static void xr_usb_adsp_pm_complete(struct device *dev)
{
	struct xring_usb_adsp *usb_adsp = dev_get_drvdata(dev);

	dev_info(dev, "enter");
	mutex_lock(&usb_adsp->mutex);
	usb_adsp->suspending = false;
	usb_adsp->suspended = false;
	if (xr_usb_adsp_hcd_get_state(usb_adsp->adsp_hcd) ==
	    USB_ADSP_HCD_STATE_ADSP) {
		pm_runtime_get_sync(dev);
		pm_runtime_mark_last_busy(dev);
		pm_runtime_put_autosuspend(dev);
	}
	mutex_unlock(&usb_adsp->mutex);
	xr_usb_adsp_ipc_resume(usb_adsp->ipc);
	dev_info(dev, "exit");
}
#endif

#ifdef CONFIG_PM
static int xr_usb_adsp_runtime_suspend(struct device *dev)
{
	dev_info(dev, "enter");
	pm_relax(dev);
	return 0;
}

static int xr_usb_adsp_runtime_resume(struct device *dev)
{
	dev_info(dev, "enter");

	pm_stay_awake(dev);
	pm_runtime_mark_last_busy(dev);

	return 0;
}

static int xr_usb_adsp_runtime_idle(struct device *dev)
{
	dev_info(dev, "enter");
	pm_runtime_mark_last_busy(dev);
	pm_runtime_autosuspend(dev);

	return 0;
}
#endif

static const struct dev_pm_ops xr_usb_adsp_dev_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS(xr_usb_adsp_suspend, xr_usb_adsp_resume)
	LATE_SYSTEM_SLEEP_PM_OPS(xr_usb_adsp_suspend_late, xr_usb_adsp_resume_early)
	.prepare = pm_sleep_ptr(xr_usb_adsp_pm_prepare),
	.complete = pm_sleep_ptr(xr_usb_adsp_pm_complete),
	SET_RUNTIME_PM_OPS(xr_usb_adsp_runtime_suspend,
			   xr_usb_adsp_runtime_resume, xr_usb_adsp_runtime_idle)
};

static const struct of_device_id xr_usb_adsp_of_match[] = {
	{ .compatible = "xring,usb-adsp" },
	{ /* Sentinel */ }
};
MODULE_DEVICE_TABLE(of, xr_usb_adsp_of_match);

static struct platform_driver xr_usb_adsp_driver = {
	.probe	= xr_usb_adsp_probe,
	.remove	= xr_usb_adsp_remove,
	.driver	= {
		.name = "xring_usb_adsp",
		.of_match_table = xr_usb_adsp_of_match,
		.pm = &xr_usb_adsp_dev_pm_ops,
	},
};
module_platform_driver(xr_usb_adsp_driver);

MODULE_SOFTDEP("pre: xring_audio_asoc");
MODULE_SOFTDEP("pre: xring_usb");
MODULE_AUTHOR("Yu Chen <chenyu45@xiaomi.com>");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("USB ADSP Driver For XRing USB Audio Offload");
