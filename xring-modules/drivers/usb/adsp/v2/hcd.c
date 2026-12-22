// SPDX-License-Identifier: GPL-2.0
/*
 * hcd.c - Proxy HCD Driver of USB Audio Offload.
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#include "core.h"
#include "hcd.h"
#include "ipc.h"
#include "trace.h"
#include "xhci-helper.h"
#include "xr-usb-adsp.h"

#include <linux/version.h>
#include <linux/unaligned.h>
#if IS_ENABLED(CONFIG_XRING_USB_XHCI_HCD)
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "../../gki-usb-612/host/xhci.h"
#else
#include "../../gki-usb-618/host/xhci.h"
#endif
#else
#include <host/xhci.h>
#endif
#include <linux/atomic/atomic-instrumented.h>
#include <linux/compiler.h>
#include <linux/dma-map-ops.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/gfp.h>
#include <linux/irqreturn.h>
#include <linux/kernel.h>
#include <linux/kfifo.h>
#include <linux/list.h>
#include <linux/minmax.h>
#include <linux/mutex.h>
#include <linux/pm_runtime.h>
#include <linux/usb/ch9.h>
#include <linux/usb/ch11.h>
#include <linux/usb/hcd.h>
#include <linux/wait.h>
#include <linux/workqueue.h>
#include <soc/xring/securelib/securec.h>

#define USB_ADSP_WAIT_HCD_IDLE_TIMEOUT 20 /* 20 * 20ms = 400ms */
#define USB_ADSP_WAIT_STATE_TIMEOUT   5000

static inline struct xr_usb_adsp_hcd *hcd_to_adsp_hcd(struct usb_hcd *hcd)
{
	return container_of(hcd->driver, struct xr_usb_adsp_hcd,
			    driver_overrides);
}

static inline bool use_origin_hc_driver(struct xr_usb_adsp_hcd *adsp_hcd)
{
	return (xr_usb_adsp_hcd_get_state(adsp_hcd) ==
		USB_ADSP_HCD_STATE_ORIGIN);
}

static irqreturn_t adsp_xhci_irq(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;
	irqreturn_t ret;

	if (likely(use_origin_hc_driver(adsp_hcd)))
		return adsp_hcd->driver_origin->irq(hcd);

	/* usb irq take sys wake */
	pm_stay_awake(usb_adsp->dev);
	pm_runtime_get(usb_adsp->dev);

	ret = adsp_hcd->driver_origin->irq(hcd);

	pm_runtime_mark_last_busy(usb_adsp->dev);
	pm_runtime_put_autosuspend(usb_adsp->dev);

	return ret;
}

static int adsp_xhci_reset(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->reset(hcd);
}

static int adsp_xhci_start(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->start(hcd);
}

static void adsp_xhci_stop(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->stop(hcd);
}

static void adsp_xhci_shutdown(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->shutdown(hcd);
}

static int adsp_xhci_map_urb_for_dma(struct usb_hcd *hcd, struct urb *urb,
				     gfp_t mem_flags)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->map_urb_for_dma(hcd, urb,
							mem_flags);

}

static void adsp_xhci_unmap_urb_for_dma(struct usb_hcd *hcd, struct urb *urb)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->unmap_urb_for_dma(hcd, urb);
}

static bool check_urb_use_stream_ep(struct urb *urb,
		struct xring_usb_adsp *usb_adsp)
{
	struct audio_udev_stream *stream = NULL;
	unsigned int urb_epindex;
	bool found = false;

	if (!urb || !usb_adsp) {
		pr_err("urb or usb_adsp is NULL\n");
		return false;
	}

	if (!urb->ep) {
		pr_err("urb ep is NULL\n");
		return false;
	}

	urb_epindex = xhci_get_endpoint_index(&urb->ep->desc);

	rcu_read_lock();
	list_for_each_entry_rcu(stream, &usb_adsp->stream_list, list) {
		if (urb_epindex == stream->data_ep_index ||
		    urb_epindex == stream->sync_ep_index) {
			found = true;
			break;
		}
	}
	rcu_read_unlock();

	return found;
}

static int adsp_xhci_urb_enqueue(struct usb_hcd *hcd, struct urb *urb,
				 gfp_t mem_flags)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	if (!urb) {
		pr_err("urb is NULL\n");
		return -EINVAL;
	}

	if (urb->dev == usb_adsp->cur_audio_udev &&
	    usb_endpoint_xfer_isoc(&urb->ep->desc) &&
	    check_urb_use_stream_ep(urb, usb_adsp)) {
		pr_err_ratelimited("usb_audio submit isoc to ap\n");
		return -EINVAL;
	}

	return adsp_hcd->driver_origin->urb_enqueue(hcd, urb, mem_flags);
}

static int adsp_xhci_urb_dequeue(struct usb_hcd *hcd, struct urb *urb,
				 int status)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	if (!urb) {
		pr_err("urb is NULL\n");
		return -EINVAL;
	}

	if (urb->dev == usb_adsp->cur_audio_udev &&
	    usb_endpoint_xfer_isoc(&urb->ep->desc) &&
	    check_urb_use_stream_ep(urb, usb_adsp)) {
		pr_err_ratelimited("usb_audio dequeue isoc to ap\n");
		return -EINVAL;
	}

	return adsp_hcd->driver_origin->urb_dequeue(hcd, urb, status);
}

static int adsp_xhci_alloc_dev(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->alloc_dev(hcd, udev);
}

static void adsp_xhci_free_dev(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	adsp_remove_audio_udev(usb_adsp, udev);
#endif

	adsp_hcd->driver_origin->free_dev(hcd, udev);
}

static int adsp_xhci_alloc_streams(struct usb_hcd *hcd, struct usb_device *udev,
				   struct usb_host_endpoint **eps,
				   unsigned int num_eps,
				   unsigned int num_streams, gfp_t mem_flags)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->alloc_streams(
		hcd, udev, eps, num_eps, num_streams, mem_flags);
}

static int adsp_xhci_free_streams(struct usb_hcd *hcd, struct usb_device *udev,
				  struct usb_host_endpoint **eps,
				  unsigned int num_eps, gfp_t mem_flags)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->free_streams(
		hcd, udev, eps, num_eps, mem_flags);
}

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
static int adsp_set_audio_udev_ep_flags(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct usb_host_config *config = udev->actconfig;
	struct xhci_hcd *xhci = hcd_to_xhci(hcd);
	struct xhci_virt_device *vdev = xhci->devs[udev->slot_id];
	struct usb_interface *intf = NULL;
	struct usb_host_interface *alt = NULL;
	struct usb_host_endpoint *ep = NULL;
	unsigned int ep_index;
	int i;
	int j;
	int k;

	if (!config || !udev->slot_id || !vdev) {
		pr_err("invalid input udev param\n");
		return -EINVAL;
	}

	for (i = 0; i < config->desc.bNumInterfaces; i++) {
		intf = config->interface[i];
		if (!intf)
			continue;
		for (j = 0; j < intf->num_altsetting; j++) {
			alt = &intf->altsetting[j];
			if (!alt)
				continue;
			for (k = 0; k < alt->desc.bNumEndpoints; k++) {
				ep = &alt->endpoint[k];
				if (usb_endpoint_xfer_isoc(&ep->desc)) {
					ep_index = xhci_get_endpoint_index(&ep->desc);
					vdev->eps[ep_index].is_audio_ep = true;
					pr_info("virt ep[%d] set audio ep flag\n", ep_index);
				}
			}
		}
	}

	return 0;
}
#endif

static int adsp_xhci_add_endpoint(struct usb_hcd *hcd, struct usb_device *udev,
				  struct usb_host_endpoint *ep)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

#if IS_ENABLED(CONFIG_XRING_USB_ADSP_USE_CMA)
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	if (adsp_check_audio_udev(udev) && !adsp_check_udev_on_list(usb_adsp, udev)) {
		if (!adsp_set_audio_udev_ep_flags(hcd, udev))
			adsp_add_audio_udev(usb_adsp, udev);
	}
#endif

	return adsp_hcd->driver_origin->add_endpoint(hcd, udev, ep);
}

static int adsp_xhci_drop_endpoint(struct usb_hcd *hcd, struct usb_device *udev,
			    struct usb_host_endpoint *ep)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->drop_endpoint(hcd, udev, ep);
}

static void adsp_xhci_endpoint_disable(struct usb_hcd *hcd,
				       struct usb_host_endpoint *host_ep)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->endpoint_disable(hcd, host_ep);
}

static void adsp_xhci_endpoint_reset(struct usb_hcd *hcd,
				     struct usb_host_endpoint *host_ep)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->endpoint_reset(hcd, host_ep);
}

static unsigned int xr_adsp_get_endpoint_flag(unsigned int ep_index)
{
	return 1 << (ep_index + 1);
}

static struct xhci_input_control_ctx *
xr_adsp_get_input_control_ctx(struct xhci_container_ctx *ctx)
{
	if (ctx->type != XHCI_CTX_TYPE_INPUT)
		return NULL;

	return (struct xhci_input_control_ctx *)ctx->bytes;
}

static int adsp_xhci_check_bandwidth(struct usb_hcd *hcd,
				     struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;
	int ret;

	if (udev == usb_adsp->cur_audio_udev) {
		struct xhci_container_ctx *in_ctx;
		struct xhci_input_control_ctx *ctrl_ctx;
		struct audio_udev_stream *stream, *tmp;
		unsigned int drop_flag, add_flag;
		unsigned int stream_drop_flag, stream_add_flag;
		struct xhci_hcd *xhci = hcd_to_xhci(hcd);
		struct list_head stop_list;

		if (!xhci) {
			pr_err("Could not get xhci_hcd.\n");
			goto out;
		}

		in_ctx = xhci->devs[udev->slot_id]->in_ctx;
		ctrl_ctx = xr_adsp_get_input_control_ctx(in_ctx);
		if (!ctrl_ctx) {
			pr_err("Could not get input context, bad type.\n");
			goto out;
		}

		INIT_LIST_HEAD(&stop_list);
		rcu_read_lock();
		list_for_each_entry_rcu(stream, &usb_adsp->stream_list, list) {
			drop_flag = le32_to_cpu(ctrl_ctx->drop_flags);
			stream_drop_flag = drop_flag &
				xr_adsp_get_endpoint_flag(stream->data_ep_index);
			add_flag = le32_to_cpu(ctrl_ctx->add_flags);
			stream_add_flag = add_flag &
				xr_adsp_get_endpoint_flag(stream->data_ep_index);
			pr_info("drop:0x%x, stream_drop: 0x%x, add:0x%x, stream_add: 0x%x\n",
				drop_flag, stream_drop_flag, add_flag, stream_add_flag);
			if (stream->udev == udev && stream_drop_flag && !stream_add_flag)
				list_add(&stream->stop_node, &stop_list);
		}
		rcu_read_unlock();

		list_for_each_entry_safe(stream, tmp, &stop_list, stop_node) {
			list_del(&stream->stop_node);
			ret = xr_usb_adsp_stop_stream_process(usb_adsp, stream);
			if (ret) {
				pr_err("stop stream process fail, ret:%d\n", ret);
				continue;
			}
			mutex_lock(&usb_adsp->mutex);
			list_del_rcu(&stream->list);
			mutex_unlock(&usb_adsp->mutex);
			kfree_rcu(stream, rcu);
		}

		wake_up(&usb_adsp->stream_wait);
	}

out:
	return adsp_hcd->driver_origin->check_bandwidth(hcd, udev);
}

static void adsp_xhci_reset_bandwidth(struct usb_hcd *hcd,
				      struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->reset_bandwidth(hcd, udev);
}

static int adsp_xhci_address_device(struct usb_hcd *hcd,
				    struct usb_device *udev,
				    unsigned int timeout_ms)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->address_device(hcd, udev,
							timeout_ms);
}

static int adsp_xhci_enable_device(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->enable_device(hcd, udev);
}

static int adsp_xhci_update_hub_device(struct usb_hcd *hcd,
				       struct usb_device *hdev,
				       struct usb_tt *tt, gfp_t mem_flags)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->update_hub_device(hcd, hdev, tt,
								mem_flags);
}

static int adsp_xhci_reset_device(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->reset_device(hcd, udev);
}

static int adsp_xhci_get_frame_number(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->get_frame_number(hcd);
}

static int adsp_xhci_hub_control(struct usb_hcd *hcd, u16 typeReq, u16 wValue,
				 u16 wIndex, char *buf, u16 wLength)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	if (use_origin_hc_driver(adsp_hcd) || !usb_hcd_is_primary_hcd(hcd)) {
		pr_debug("control typeReq%04x v%04x i%04x l%u\n", typeReq, wValue,
			 wIndex, wLength);
	}
	return adsp_hcd->driver_origin->hub_control(
		hcd, typeReq, wValue, wIndex, buf, wLength);
}

static int adsp_xhci_hub_status_data(struct usb_hcd *hcd, char *buf)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->hub_status_data(hcd, buf);
}

static int adsp_xhci_bus_suspend(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	/*
	 * USB3 (shared HCD) always delegate to origin driver - safe even in ADSP mode
	 * because port power is off, xhci_bus_suspend will see PE=0 and skip
	 */
	if (!usb_hcd_is_primary_hcd(hcd)) {
		if (adsp_hcd->driver_origin && adsp_hcd->driver_origin->bus_suspend)
			return adsp_hcd->driver_origin->bus_suspend(hcd);
		return -ENOENT;
	}

	/* USB2 (primary HCD) - only suspend when audio udev is suspended */
	if (!atomic_read(&usb_adsp->udev_suspend_pending))
		return 0;

	pr_info("bus suspend\n");
	if (adsp_hcd->driver_origin && adsp_hcd->driver_origin->bus_suspend)
		return adsp_hcd->driver_origin->bus_suspend(hcd);

	return -ENOENT;
}

static int adsp_xhci_bus_resume(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);
	struct xring_usb_adsp *usb_adsp = adsp_hcd->usb_adsp;

	/*
	 * USB3 (shared HCD) always delegate to origin driver
	 */
	if (!usb_hcd_is_primary_hcd(hcd)) {
		if (adsp_hcd->driver_origin && adsp_hcd->driver_origin->bus_resume)
			return adsp_hcd->driver_origin->bus_resume(hcd);
		return -ENOENT;
	}

	/* USB2 (primary HCD) - only resume when audio udev is suspended */
	if (!atomic_read(&usb_adsp->udev_suspend_pending))
		return 0;

	pr_info("bus resume\n");
	if (adsp_hcd->driver_origin && adsp_hcd->driver_origin->bus_resume)
		return adsp_hcd->driver_origin->bus_resume(hcd);

	return -ENOENT;
}

static unsigned long adsp_xhci_get_resuming_ports(struct usb_hcd *hcd)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	if (likely(use_origin_hc_driver(adsp_hcd)))
		return adsp_hcd->driver_origin->get_resuming_ports(hcd);

	return 0;
}

static int adsp_xhci_update_device(struct usb_hcd *hcd, struct usb_device *udev)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->update_device(hcd, udev);
}

static int adsp_xhci_set_usb2_hw_lpm(struct usb_hcd *hcd,
				     struct usb_device *udev, int enable)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->set_usb2_hw_lpm(hcd, udev,
							enable);
}

static int adsp_xhci_enable_usb3_lpm_timeout(struct usb_hcd *hcd,
					     struct usb_device *udev,
					     enum usb3_link_state state)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->enable_usb3_lpm_timeout(
		hcd, udev, state);
}

static int adsp_xhci_disable_usb3_lpm_timeout(struct usb_hcd *hcd,
					      struct usb_device *udev,
					      enum usb3_link_state state)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->disable_usb3_lpm_timeout(
		hcd, udev, state);
}

static int adsp_xhci_find_raw_port_number(struct usb_hcd *hcd, int port1)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	return adsp_hcd->driver_origin->find_raw_port_number(hcd,
							port1);
}

static void adsp_xhci_clear_tt_buffer_complete(struct usb_hcd *hcd,
					       struct usb_host_endpoint *ep)
{
	struct xr_usb_adsp_hcd *adsp_hcd = hcd_to_adsp_hcd(hcd);

	adsp_hcd->driver_origin->clear_tt_buffer_complete(hcd, ep);
}

/* hc driver overrides */
static const struct hc_driver xr_usb_adsp_hc_driver = {
	.description = "xhci-hcd",
	.product_desc = "xHCI Host Controller",
	.hcd_priv_size = sizeof(struct xhci_hcd),

	/*
	 * generic hardware linkage
	 */
	.irq = adsp_xhci_irq,
	.flags = HCD_MEMORY | HCD_DMA | HCD_USB3 | HCD_SHARED | HCD_BH,

	/*
	 * basic lifecycle operations
	 */
	.reset = adsp_xhci_reset, /* set in xhci_init_driver() */
	.start = adsp_xhci_start,
	.stop = adsp_xhci_stop,
	.shutdown = adsp_xhci_shutdown,

	/*
	 * managing i/o requests and associated device resources
	 */
	.map_urb_for_dma = adsp_xhci_map_urb_for_dma,
	.unmap_urb_for_dma = adsp_xhci_unmap_urb_for_dma,
	.urb_enqueue = adsp_xhci_urb_enqueue,
	.urb_dequeue = adsp_xhci_urb_dequeue,
	.alloc_dev = adsp_xhci_alloc_dev,
	.free_dev = adsp_xhci_free_dev,
	.alloc_streams = adsp_xhci_alloc_streams,
	.free_streams = adsp_xhci_free_streams,
	.add_endpoint = adsp_xhci_add_endpoint,
	.drop_endpoint = adsp_xhci_drop_endpoint,
	.endpoint_disable = adsp_xhci_endpoint_disable,
	.endpoint_reset = adsp_xhci_endpoint_reset,
	.check_bandwidth = adsp_xhci_check_bandwidth,
	.reset_bandwidth = adsp_xhci_reset_bandwidth,
	.address_device = adsp_xhci_address_device,
	.enable_device = adsp_xhci_enable_device,
	.update_hub_device = adsp_xhci_update_hub_device,
	.reset_device = adsp_xhci_reset_device,

	/*
	 * scheduling support
	 */
	.get_frame_number = adsp_xhci_get_frame_number,

	/*
	 * root hub support
	 */
	.hub_control = adsp_xhci_hub_control,
	.hub_status_data = adsp_xhci_hub_status_data,
	.bus_suspend = adsp_xhci_bus_suspend,
	.bus_resume = adsp_xhci_bus_resume,
	.get_resuming_ports = adsp_xhci_get_resuming_ports,

	/*
	 * call back when device connected and addressed
	 */
	.update_device = adsp_xhci_update_device,
	.set_usb2_hw_lpm = adsp_xhci_set_usb2_hw_lpm,
	.enable_usb3_lpm_timeout = adsp_xhci_enable_usb3_lpm_timeout,
	.disable_usb3_lpm_timeout = adsp_xhci_disable_usb3_lpm_timeout,
	.find_raw_port_number = adsp_xhci_find_raw_port_number,
	.clear_tt_buffer_complete = adsp_xhci_clear_tt_buffer_complete,
};

void xr_usb_adsp_hcd_died(struct xr_usb_adsp_hcd *adsp_hcd)
{
	pr_err("do hc died\n");
	if (adsp_hcd->hcd) {
		struct xhci_hcd *xhci = hcd_to_xhci(adsp_hcd->hcd);
		unsigned long flags;

		spin_lock_irqsave(&xhci->lock, flags);
		usb_adsp_xhci_hc_died(xhci);
		spin_unlock_irqrestore(&xhci->lock, flags);
	}
}

void xr_usb_adsp_hcd_start(struct xr_usb_adsp_hcd *adsp_hcd)
{
	xr_usb_adsp_hcd_enable_port(adsp_hcd);
}

void xr_usb_adsp_hcd_add(struct xr_usb_adsp_hcd *adsp_hcd, struct usb_hcd *hcd)
{
	if (!hcd->driver)
		return;

	if (!hcd->driver->description)
		return;

	if (strcmp(hcd->driver->description, "xhci-hcd"))
		return;

	if (!adsp_hcd->driver_origin)
		adsp_hcd->driver_origin = hcd->driver;

	if (usb_hcd_is_primary_hcd(hcd)) {
		atomic_set(&adsp_hcd->state, USB_ADSP_HCD_STATE_ORIGIN);
		adsp_hcd->hcd = hcd;
	}

	pr_info("Override xhci hcd driver\n");
	hcd->driver = &adsp_hcd->driver_overrides;

	/* set cma area */
	if (WARN_ON(!hcd->self.sysdev))
		return;

	hcd->self.sysdev->cma_area = dma_contiguous_default_area;
}

void xr_usb_adsp_hcd_remove(struct xr_usb_adsp_hcd *adsp_hcd,
			    struct usb_hcd *hcd)
{
	if (hcd->driver == &adsp_hcd->driver_overrides) {
		pr_info("Restore xhci hcd driver\n");

		hcd->driver = adsp_hcd->driver_origin;
		/* Primary hcd deleted after shared hcd */
		if (usb_hcd_is_primary_hcd(hcd)) {
			adsp_hcd->driver_origin = NULL;
			adsp_hcd->hcd = NULL;
		}
	}
}

struct xr_usb_adsp_hcd *xr_usb_adsp_hcd_create(struct device *dev,
					       struct xring_usb_adsp *usb_adsp)
{
	struct xr_usb_adsp_hcd *adsp_hcd = NULL;

	adsp_hcd = devm_kzalloc(dev, sizeof(*adsp_hcd), GFP_KERNEL);
	if (!adsp_hcd)
		return ERR_PTR(-ENOMEM);

	adsp_hcd->usb_adsp = usb_adsp;
	if (memcpy_s(&adsp_hcd->driver_overrides,
		     sizeof(adsp_hcd->driver_overrides), &xr_usb_adsp_hc_driver,
		     sizeof(xr_usb_adsp_hc_driver)) != EOK) {
		pr_err("failed to copy hc_driver\n");
		devm_kfree(dev, adsp_hcd);
		return ERR_PTR(-EFAULT);
	}

	return adsp_hcd;
}

void xr_usb_adsp_hcd_destroy(struct device *dev,
			     struct xr_usb_adsp_hcd *adsp_hcd)
{
	if (adsp_hcd->hcd) {
		xr_usb_adsp_hcd_remove(adsp_hcd, adsp_hcd->hcd->shared_hcd);
		xr_usb_adsp_hcd_remove(adsp_hcd, adsp_hcd->hcd);
	}
	devm_kfree(dev, adsp_hcd);
}
