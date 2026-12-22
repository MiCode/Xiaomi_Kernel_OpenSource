// SPDX-License-Identifier: GPL-2.0
/*
 * switch.c - Switch Control of USB Audio Offload.
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#include "core.h"
#include "hcd.h"
#include "ipc.h"
#include "xhci-helper.h"

#include <asm-generic/errno-base.h>
#include <core/usb.h>
#include <linux/bits.h>
#include <linux/completion.h>
#include <linux/err.h>
#include <linux/hid.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/mod_devicetable.h>
#include <linux/mutex.h>
#include <linux/types.h>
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
#include <xr-audio-memory.h>
#include <xr-audio-usb.h>
#include <xr-acore-utils.h>
#include <card.h>

#define USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT     5000
#define USB_ADSP_WAIT_EVT_RING_EMPTY_TIMEOUT 20 /* 20 * 20ms = 400ms */

#define XHCI_ERST_PTR_MASK    (~0xFULL)
#define XHCI_CYCLE_STATE_MASK 1
#define CMD_RING_SEG_NUM      1
#define MAX_TRANS_RING_SEG    4

static int usb_adsp_check_xhci_status(struct xhci_hcd *xhci)
{
	int ret;
	unsigned long flags;

	spin_lock_irqsave(&xhci->lock, flags);
	if (xhci->xhc_state &
	    (XHCI_STATE_DYING | XHCI_STATE_HALTED | XHCI_STATE_REMOVING)) {
		ret = -ESHUTDOWN;
		goto err_unlock;
	}

	spin_unlock_irqrestore(&xhci->lock, flags);

	return 0;

err_unlock:
	spin_unlock_irqrestore(&xhci->lock, flags);
	pr_err("check xhci status error - %d\n", ret);
	return ret;
}

static inline int usb_adsp_get_dma_addr(dma_addr_t dma, u32 *out)
{
	pr_debug("get dma value 0x%pad\n", &dma);
	if (!dma || upper_32_bits(dma))
		return -EINVAL;

	*out = lower_32_bits(dma);

	return 0;
}

static int usb_adsp_get_xhci_evt_ring_info(struct xhci_hcd *xhci,
					   struct xhci_sideband *sb,
					   struct adsp_xhci_info *info)
{
	unsigned int i;
	struct xhci_segment *seg = NULL;
	struct xhci_ring *evt_ring = NULL;

	pr_info("enter\n");

	evt_ring = usb_adsp_get_xhci_sideband_evt_ring(sb);
	if (!evt_ring) {
		pr_err("sideband eventring is empty\n");
		return -EINVAL;
	}

	if (!evt_ring->num_segs) {
		pr_err("sideband eventring has no segs\n");
		return -EINVAL;
	}

	seg = evt_ring->first_seg;
	for (i = 0; i < evt_ring->num_segs; i++) {
		if (!seg->dma || upper_32_bits(seg->dma)) {
			pr_err("invalid event ring seg dma\n");
			return -EINVAL;
		}
		pr_debug("event ring%u dma 0x%pad\n", i, &seg->dma);
		seg = seg->next;
	}
	info->evt_ring_cycle = evt_ring->cycle_state;

	return 0;
}

static int usb_adsp_get_ep_ring_info(struct xhci_virt_ep *xhci_ep,
				     struct adsp_xhci_ep_info *ep_info)
{
	int ret;

	pr_info("enter\n");

	if (xhci_ep->ring->num_segs > MAX_TRANS_RING_SEG) {
		pr_err("invalid ep ring segment number %u\n",
		       xhci_ep->ring->num_segs);
		return -EINVAL;
	}
	ep_info->ep_index = xhci_ep->ep_index;
	ep_info->ring_type = xhci_ep->ring->type;
	ep_info->ring_seg_num = xhci_ep->ring->num_segs;
	pr_debug("ep%u ring dma 0x%pad\n", xhci_ep->ep_index,
		 &xhci_ep->ring->first_seg->dma);
	ret = usb_adsp_get_dma_addr(xhci_ep->ring->first_seg->dma,
				    &ep_info->ring_base);
	if (ret) {
		pr_err("invalid ep ring base\n");
		return ret;
	}

	ep_info->ring_base |= xhci_ep->ring->cycle_state;

	ret = usb_adsp_get_dma_addr(
		xhci_trb_virt_to_dma(xhci_ep->ring->enq_seg,
				     xhci_ep->ring->enqueue),
		&ep_info->ring_enqueue);
	if (ret) {
		pr_err("invalid ep ring enqueue\n");
		return ret;
	}

	ret = usb_adsp_get_dma_addr(
		xhci_trb_virt_to_dma(xhci_ep->ring->deq_seg,
				     xhci_ep->ring->dequeue),
		&ep_info->ring_dequeue);
	if (ret) {
		pr_err("invalid ep ring dequeue\n");
		return ret;
	}

	return 0;
}

static int usb_adsp_get_subs_udev_ep_info(struct snd_usb_substream *subs,
					 struct snd_usb_endpoint *endpoint,
					 struct adsp_udev_ep_info *ep_info)
{
	struct usb_host_endpoint *ep = NULL;

	pr_info("enter\n");

	if (!subs->dev)
		return -EINVAL;

	ep = usb_pipe_endpoint(subs->dev, endpoint->pipe);
	if (!ep) {
		pr_err("data ep # %d context is null\n",
				endpoint->ep_num);
		return -ENODEV;
	}

	ep_info->pipe = endpoint->pipe;
	ep_info->max_packet_size = usb_endpoint_maxp(&ep->desc) *
				   usb_endpoint_maxp_mult(&ep->desc);
	ep_info->interval = ep->desc.bInterval;
	ep_info->ep_index = xhci_get_endpoint_index(&ep->desc);

	return 0;
}

static int usb_adsp_get_subs_udev_info(struct snd_usb_substream *subs,
				      struct audio_udev_info *info)
{
	pr_info("enter\n");

	if (!subs->data_endpoint)
		return -ENODEV;

	if (usb_adsp_get_subs_udev_ep_info(subs, subs->data_endpoint, &info->data_ep)) {
		pr_err("get data ep info fail\n");
		return -ENODEV;
	}

	if (subs->sync_endpoint) {
		pr_info("dev has sync ep\n");
		if (usb_adsp_get_subs_udev_ep_info(subs, subs->sync_endpoint,
						   &info->sync_ep)) {
			pr_err("get sync ep info fail\n");
			return -ENODEV;
		}
	}

	return 0;
}

static unsigned int usb_adsp_get_subs_ep_index(struct snd_usb_substream *subs,
		struct snd_usb_endpoint *endpoint)
{
	struct usb_host_endpoint *ep = NULL;

	pr_info("enter\n");

	if (!subs->dev)
		return 0;

	ep = usb_pipe_endpoint(subs->dev, endpoint->pipe);
	if (!ep) {
		pr_err("data ep # %d context is null\n",
				endpoint->ep_num);
		return 0;
	}

	return xhci_get_endpoint_index(&ep->desc);
}

static int usb_adsp_get_subs_ep_info(struct snd_usb_substream *subs,
				      struct snd_usb_endpoint *endpoint,
				      struct xhci_virt_device *dev,
				      struct adsp_xhci_info *info)
{
	unsigned int ep_index;
	struct xhci_virt_ep *xhci_ep = NULL;

	pr_info("enter\n");

	ep_index = usb_adsp_get_subs_ep_index(subs, endpoint);
	if (ep_index < 1 || ep_index >= ADSP_XHCI_EP_MAX) {
		pr_err("subs ep is invalid\n");
		return -ENODEV;
	}

	xhci_ep = &dev->eps[ep_index];
	usb_adsp_get_ep_ring_info(xhci_ep, &info->eps[ep_index]);
	info->ep_mask |= (1u << ep_index);

	return 0;
}

static int usb_adsp_get_xhci_ep_info(struct snd_usb_substream *subs,
				     struct xhci_virt_device *dev,
				     struct adsp_xhci_info *info)
{
	pr_info("enter\n");

	if (!subs->data_endpoint)
		return -ENODEV;

	if (usb_adsp_get_subs_ep_info(subs, subs->data_endpoint, dev, info)) {
		pr_err("get data ep info fail\n");
		return -ENODEV;
	}

	if (subs->sync_endpoint) {
		pr_info("dev has sync ep\n");
		if (usb_adsp_get_subs_ep_info(subs, subs->sync_endpoint, dev, info))
			pr_info("get sync ep info invalid\n");
	}

	return 0;
}

static int xr_usb_adsp_add_streamlist(struct xring_usb_adsp *usb_adsp,
				       struct snd_usb_substream *subs)
{
	struct audio_udev_stream *udev_stream = NULL;

	pr_info("enter\n");

	/* allocate and init audio_dev structure */
	udev_stream = kzalloc(sizeof(*udev_stream), GFP_KERNEL);
	if (!udev_stream)
		return -ENOMEM;

	udev_stream->udev = subs->dev;
	if (subs->data_endpoint)
		udev_stream->data_ep_index = usb_adsp_get_subs_ep_index(subs,
						 subs->data_endpoint);
	if (subs->sync_endpoint)
		udev_stream->sync_ep_index = usb_adsp_get_subs_ep_index(subs,
						 subs->sync_endpoint);
	/* add audio_dev to audio_dev_list */
	list_add_tail_rcu(&udev_stream->list, &usb_adsp->stream_list);
	pr_info("add udev_stream data_ep(#%d), sync_ep(#%d) to stream list\n",
			udev_stream->data_ep_index, udev_stream->sync_ep_index);

	return 0;
}

static bool xr_usb_adsp_check_stream_invalid(struct xring_usb_adsp *usb_adsp,
					     struct snd_usb_substream *subs)
{
	struct audio_udev_stream *udev_stream = NULL;

	pr_info("enter\n");

	if (!subs->data_endpoint) {
		pr_err("data_endpoint is NULL\n");
		return true;
	}

	rcu_read_lock();
	list_for_each_entry_rcu(udev_stream, &usb_adsp->stream_list, list) {
		if (udev_stream->data_ep_index == usb_adsp_get_subs_ep_index(subs,
						subs->data_endpoint)) {
			rcu_read_unlock();
			pr_info("stream has been add to streamlist");
			return true;
		}
	}
	rcu_read_unlock();

	return false;
}

static int usb_adsp_get_start_stream_info(struct xring_usb_adsp *usb_adsp,
					  struct snd_usb_substream *subs,
					  struct xhci_hcd *xhci,
					  struct usb_adsp_start_stream_info *info)
{
	struct usb_device *udev = subs->dev;
	struct xhci_virt_device *dev = NULL;
	int ret;

	pr_info("enter\n");

	/* get init flag */
	if (!xr_usb_adsp_check_supp_acpu_sleep(udev)) {
		info->init_flag = 1;
		pr_info("udev quirk or behind hub\n");
	}

	if (udev->speed == USB_SPEED_HIGH)
		info->udev_info.flags = AUDIO_UDEV_FLGA_HS;
	else if (udev->speed == USB_SPEED_FULL)
		info->udev_info.flags = 0;
	else
		return -EINVAL;

	ret = usb_adsp_get_subs_udev_info(subs, &info->udev_info);
	if (ret) {
		pr_err("failed to get ep res - %d\n", ret);
		return ret;
	}

	info->xhci_info.slot_id = udev->slot_id;

	/* get xhci info */
	dev = usb_adsp_get_xhci_dev(xhci, udev->slot_id);
	if (IS_ERR_OR_NULL(dev)) {
		pr_err("failed to get xhci dev error - %ld\n", PTR_ERR(dev));
		return -ENODEV;
	}

	ret = usb_adsp_get_xhci_ep_info(subs, dev, &info->xhci_info);
	if (ret) {
		pr_err("failed to get ep res - %d\n", ret);
		return ret;
	}

	if (atomic_read(&usb_adsp->stream_run) == 0) {
		pr_info("update context & event_ring\n");
		ret = usb_adsp_get_dma_addr(dev->out_ctx->dma,
					&info->xhci_info.out_ctx);
		if (ret) {
			pr_err("invalid dev out ctx\n");
			return ret;
		}

		ret = usb_adsp_get_dma_addr(dev->in_ctx->dma, &info->xhci_info.in_ctx);
		if (ret) {
			pr_err("invalid dev in ctx\n");
			return ret;
		}

		ret = usb_adsp_get_xhci_evt_ring_info(xhci, usb_adsp->sb,
						      &info->xhci_info);
		if (ret) {
			pr_err("failed to get event ring - %d\n", ret);
			return ret;
		}
	}

	return 0;
}

int xr_usb_adsp_start_stream(void *context,
		struct snd_usb_substream *subs)
{
	struct xring_usb_adsp *usb_adsp = (struct xring_usb_adsp *)context;
	struct usb_device *subsudev = NULL;
	struct usb_hcd *hcd = NULL;
	struct xhci_hcd *xhci_hcd = NULL;
	const struct xr_usb_adsp_shared_buf *shared_buf = NULL;
	struct usb_adsp_start_stream_info *info = NULL;
	struct usb_adsp_stop_stream_info *stop_info = NULL;
	struct platform_device *xhci = NULL;
	struct device *xhci_dev = NULL;
	bool force_start = false;
	bool pm_runtime_needs_put = false;
	u32 shared_buf_len;
	int ret;
	int ret_clr;

	pr_info("enter\n");

	if (!usb_adsp || !subs) {
		pr_err("invalid usb_adsp or subs\n");
		return -EINVAL;
	}

	mutex_lock(&usb_adsp->state_mutex);
	mutex_lock(&usb_adsp->mutex);

	if (!usb_adsp_support_autosuspend(usb_adsp)) {
		pm_runtime_get_sync(usb_adsp->dev);
		pm_runtime_needs_put = true;
	}

	subsudev = subs->dev;
	if (!subsudev) {
		pr_err("invalid subs usb device\n");
		ret = -ENODEV;
		goto out;
	}

	if (usb_adsp->cur_audio_udev != NULL && usb_adsp->cur_audio_udev != subsudev) {
		pr_err("invalid substream start stream\n");
		ret =  -EINVAL;
		goto out;
	}

	hcd = bus_to_hcd(subsudev->bus);
	if (!hcd) {
		pr_err("subsudev bus invalid\n");
		ret = -ENODEV;
		goto out;
	}

	xhci_hcd = hcd_to_xhci(hcd);
	if (!xhci_hcd) {
		pr_err("subsudev hcd invalid\n");
		ret = -ENODEV;
		goto out;
	}

	ret = usb_adsp_check_xhci_status(xhci_hcd);
	if (ret) {
		pr_err("failed to check xhci software status - %d\n", ret);
		goto out;
	}

	if (xr_usb_adsp_check_stream_invalid(usb_adsp, subs))
		goto out;

	if (usb_adsp->root_udev && usb_adsp->xhci == NULL) {
		if (!hcd->self.controller) {
			pr_err("fail start, xhci dev is null\n");
			goto out;
		}
		xhci_dev = hcd->self.controller;
		xhci = to_platform_device(xhci_dev);
		ret = xr_usb_adsp_start_setting(usb_adsp, xhci);
		if (ret) {
			pr_err("failed to start adsp setting - %d\n", ret);
			ret = -ENODEV;
			goto out;
		}
		force_start = true;
	}

	if (atomic_read(&usb_adsp->stream_run) == 0) {
		pr_info("new audio xhci sideband\n");
		ret = xr_usb_adsp_register_second_interrupter(usb_adsp, subsudev);
		if (ret) {
			pr_err("failed to register second interrupter - %d\n", ret);
			goto err_register_sec_intr;
		}
		usb_adsp->cur_audio_udev = subsudev;
		if (!usb_adsp->root_udev)
			xr_usb_adsp_irq_open(usb_adsp->xr_usb);
	} else {
		pr_debug("audio device already run\n");
	}

	shared_buf = xr_usb_adsp_get_shared_buf(usb_adsp, sizeof(*info));
	if (!shared_buf) {
		pr_err("failed to get shared buf\n");
		ret = -ENOMEM;
		goto err_get_shared_buf;
	}

	shared_buf_len = shared_buf->len * shared_buf->merge_num;
	memset(shared_buf->virt_addr, 0, shared_buf_len);

	info = (struct usb_adsp_start_stream_info *)shared_buf->virt_addr;
	ret = usb_adsp_get_start_stream_info(usb_adsp, subs, xhci_hcd, info);
	if (ret) {
		pr_err("failed to get start info - %d\n", ret);
		goto put_buf;
	}

	if (!usb_adsp->handling_adsp_exception) {
		mutex_unlock(&usb_adsp->mutex);
		ret = usb_adsp_send_start_stream_msg_wait_ack(
			usb_adsp->ipc, shared_buf->addr, shared_buf_len,
			USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);

		/* Send stop message if start error */
		if (ret) {
			pr_err("failed to handle start msg - %d\n", ret);
			memset(shared_buf->virt_addr, 0, shared_buf_len);
			stop_info = (struct usb_adsp_stop_stream_info *)shared_buf->virt_addr;
			if (subs->data_endpoint)
				stop_info->data_ep_index = usb_adsp_get_subs_ep_index(subs,
							   subs->data_endpoint);

			if (subs->sync_endpoint)
				stop_info->sync_ep_index = usb_adsp_get_subs_ep_index(subs,
							   subs->sync_endpoint);

			ret_clr = usb_adsp_send_stop_stream_msg_wait_ack(
				usb_adsp->ipc, shared_buf->addr, shared_buf_len,
				USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);
			if (ret_clr)
				pr_err("failed to send stop msg - %d\n", ret_clr);

			mutex_lock(&usb_adsp->mutex);
			goto put_buf;
		} else {
			mutex_lock(&usb_adsp->mutex);
			pr_info("start ack get success\n");
		}
	} else {
		ret = -ENODEV;
		pr_err("start stream exception\n");
		goto put_buf;
	}

	ret = xr_usb_adsp_add_streamlist(usb_adsp, subs);
	if (ret) {
		pr_err("add to streamlist fail\n");
		goto put_buf;
	}

	xr_usb_adsp_put_shared_buf(usb_adsp, shared_buf);

	if (!atomic_fetch_inc(&usb_adsp->stream_run)) {
		pr_info("first start stream run\n");
		pm_runtime_needs_put = true;
	}

	if (pm_runtime_needs_put) {
		pm_runtime_mark_last_busy(usb_adsp->dev);
		pm_runtime_put_autosuspend(usb_adsp->dev);
		pr_info("start stream put pm_runtime\n");
	}

	mutex_unlock(&usb_adsp->mutex);
	mutex_unlock(&usb_adsp->state_mutex);
	pr_info("exit\n");

	return 0;

put_buf:
	xr_usb_adsp_put_shared_buf(usb_adsp, shared_buf);
err_get_shared_buf:
	if (atomic_read(&usb_adsp->stream_run) == 0) {
		usb_adsp->cur_audio_udev = NULL;
		xr_usb_adsp_unregister_second_interrupter(usb_adsp, subsudev);
	}
err_register_sec_intr:
	if (force_start && (atomic_read(&usb_adsp->stream_run) == 0))
		xr_usb_adsp_stop_setting(usb_adsp);
out:
	/* if audio dev support suspend, pm_runtime put when stream */
	if (pm_runtime_needs_put) {
		pm_runtime_mark_last_busy(usb_adsp->dev);
		pm_runtime_put_autosuspend(usb_adsp->dev);
	}
	mutex_unlock(&usb_adsp->mutex);
	mutex_unlock(&usb_adsp->state_mutex);

	return ret;
}

/* Must called within usb_adsp->mutex */
int xr_usb_adsp_stop_stream_process(struct xring_usb_adsp *usb_adsp,
				    struct audio_udev_stream *stream)
{
	struct usb_device *udev = NULL;
	struct usb_hcd *hcd = NULL;
	struct xhci_hcd *xhci_hcd = NULL;
	const struct xr_usb_adsp_shared_buf *shared_buf = NULL;
	struct usb_adsp_stop_stream_info *info = NULL;
	u32 shared_buf_len;
	int stream_cnt;
	int ret;

	pr_info("enter\n");

	if (!usb_adsp || !stream) {
		pr_err("invalid usb_adsp or subs\n");
		return -EINVAL;
	}

	mutex_lock(&usb_adsp->state_mutex);
	mutex_lock(&usb_adsp->mutex);

	if (!usb_adsp_support_autosuspend(usb_adsp))
		pm_runtime_get_sync(usb_adsp->dev);

	udev = stream->udev;
	if (!udev) {
		pr_err("invalid subs usb device\n");
		ret = -ENODEV;
		goto out;
	}

	if (usb_adsp->cur_audio_udev != udev) {
		pr_err("invalid substream\n");
		ret = -EINVAL;
		goto out;
	}

	hcd = bus_to_hcd(udev->bus);
	if (!hcd) {
		ret = -ENODEV;
		goto out;
	}

	xhci_hcd = hcd_to_xhci(hcd);
	if (!xhci_hcd) {
		ret = -ENODEV;
		goto out;
	}

	if (atomic_read(&usb_adsp->stream_run) <= 0) {
		pr_err("no stream valid to stop\n");
		ret = -EINVAL;
		goto out;
	}

	shared_buf = xr_usb_adsp_get_shared_buf(usb_adsp, sizeof(*info));
	if (!shared_buf) {
		ret = -ENOMEM;
		goto out;
	}

	shared_buf_len = shared_buf->len * shared_buf->merge_num;
	memset(shared_buf->virt_addr, 0, shared_buf_len);

	info = (struct usb_adsp_stop_stream_info *)shared_buf->virt_addr;

	if (stream->data_ep_index)
		info->data_ep_index = stream->data_ep_index;

	if (stream->sync_ep_index)
		info->sync_ep_index = stream->sync_ep_index;

	mutex_unlock(&usb_adsp->mutex);
	if (!usb_adsp->handling_adsp_exception) {
		ret = usb_adsp_send_stop_stream_msg_wait_ack(usb_adsp->ipc,
						shared_buf->addr,
						shared_buf_len,
						USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);
	} else {
		pr_err("stop stream exception\n");
		ret = 0;
	}
	mutex_lock(&usb_adsp->mutex);

	if (ret) {
		pr_err("failed to handle stop msg - %d\n", ret);
		ret = -EFAULT;
		goto err_ipc;
	}

	stream_cnt = atomic_dec_return(&usb_adsp->stream_run);
	if (!stream_cnt) {
		pr_info("update event & transfer ring, remove interrupt1\n");
		xr_usb_adsp_unregister_second_interrupter(usb_adsp, udev);
		usb_adsp->cur_audio_udev = NULL;
		if (!usb_adsp->root_udev)
			xr_usb_adsp_irq_close(usb_adsp->xr_usb);

		if (usb_adsp_support_autosuspend(usb_adsp)) {
			pm_runtime_get(usb_adsp->dev);
			pr_info("stop stream pm_runtime\n");
		}
	}

err_ipc:
	xr_usb_adsp_put_shared_buf(usb_adsp, shared_buf);
out:
	if (!usb_adsp_support_autosuspend(usb_adsp)) {
		pm_runtime_mark_last_busy(usb_adsp->dev);
		pm_runtime_put_autosuspend(usb_adsp->dev);
	}
	mutex_unlock(&usb_adsp->mutex);
	mutex_unlock(&usb_adsp->state_mutex);

	return ret;
}

/* Must called within usb_adsp->mutex */
int xr_usb_adsp_switch_on(struct xring_usb_adsp *usb_adsp,
			  struct platform_device *xhci)
{
	struct usb_hcd *primary_hcd = dev_get_drvdata(&xhci->dev);
	struct usb_hcd *shared_hcd = NULL;
	struct xhci_hcd *xhci_hcd = NULL;
	int ret;

	pr_info("enter\n");

	if (usb_adsp->xhci)
		return -EBUSY;

	if (!primary_hcd)
		return -ENODEV;

	shared_hcd = primary_hcd->shared_hcd;
	if (!shared_hcd)
		return -ENODEV;

	xhci_hcd = hcd_to_xhci(primary_hcd);
	if (!xhci_hcd)
		return -ENODEV;

	ret = usb_adsp_check_xhci_status(xhci_hcd);
	if (ret) {
		pr_err("failed to check xhci software status - %d\n", ret);
		return ret;
	}

	/* ensure adsp vote poweron before ipc send */
	ret = xr_adsp_vote_register(USB_ADSP_CONN_SESS);
	if (ret)
		pr_err("failed to usb vote adsp - %d\n", ret);

	mutex_unlock(&usb_adsp->mutex);
	ret = usb_adsp_send_start_msg_wait_ack(
		usb_adsp->ipc, USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);

	/* Send stop message if start error */
	if (ret) {
		pr_err("failed to handle start msg - %d\n", ret);
		ret = usb_adsp_send_stop_msg_wait_ack(
			usb_adsp->ipc, USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);
		if (ret)
			pr_err("failed to send stop msg - %d\n", ret);

		/* if happened exception, no need to vote unregister */
		if (xr_adsp_vote_unregister(USB_ADSP_CONN_SESS))
			pr_err("failed to usb start exception unvote adsp\n");

		ret = -EFAULT;
	} else {
		pr_info("start ack get success\n");
	}
	mutex_lock(&usb_adsp->mutex);
	if (!ret)
		usb_adsp->xhci = xhci;

	return ret;
}

/* Must called within usb_adsp->mutex */
int xr_usb_adsp_switch_off(struct xring_usb_adsp *usb_adsp)
{
	int ret;
	struct usb_hcd *primary_hcd = NULL;
	struct xhci_hcd *xhci_hcd = NULL;

	pr_info("enter\n");

	if (!usb_adsp->xhci) {
		pr_err("has no valid xhci device\n");
		return 0;
	}

	primary_hcd = dev_get_drvdata(&usb_adsp->xhci->dev);

	if (!primary_hcd)
		return -ENODEV;

	xhci_hcd = hcd_to_xhci(primary_hcd);
	if (!xhci_hcd)
		return -ENODEV;

	mutex_unlock(&usb_adsp->mutex);
	ret = usb_adsp_send_stop_msg_wait_ack(usb_adsp->ipc,
					      USB_ADSP_WAIT_SWITCH_ACK_TIMEOUT);
	mutex_lock(&usb_adsp->mutex);
	if (ret) {
		pr_err("failed to handle stop msg - %d\n", ret);
		ret = -EFAULT;
	}

	/* if happened exception, no need to vote unregister */
	if (xr_adsp_vote_unregister(USB_ADSP_CONN_SESS))
		pr_err("failed to usb unvote adsp\n");

	usb_adsp->xhci = NULL;
	return ret;
}
