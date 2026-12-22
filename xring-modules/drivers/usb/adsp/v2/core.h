/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#ifndef _XR_USB_ADSP_CORE_H
#define _XR_USB_ADSP_CORE_H

#include "adsp-pm.h"

#include <linux/completion.h>
#include <linux/platform_device.h>
#include <linux/spinlock_types.h>
#include <linux/types.h>
#include <linux/usb.h>
#include <linux/usb/hcd.h>
#include <linux/wait.h>
#include <linux/usb/xhci-sideband.h>

#include <adsp_ssr_driver.h>
#include <soc/xring/xr_usbdp_event.h>
#include <xr-audio-memory.h>
#include <xr-audio-usb.h>
#include <card.h>

#undef pr_fmt
#undef dev_fmt
#define pr_fmt(fmt) "[%s]: %s:%d: " fmt, KBUILD_MODNAME, __func__, __LINE__
#define dev_fmt(fmt) "[%s]: %s:%d: " fmt, KBUILD_MODNAME, __func__, __LINE__

#define XR_USB_TRACE_MSG_MAX 500

struct usb_hcd;
struct xhci_hcd;
struct xr_usb_adsp_hcd;
struct xring_usb;
struct snd_ops;

struct xr_usb_adsp_shared_buf {
	u32 addr;
	u32 len;
	u32 index;
	u32 merge_num;
	u8 *virt_addr;
};

#define XR_USB_ADSP_SHARED_BUF_NUM 10
struct xr_usb_adsp_shared_buf_pool {
	u8 *virt_addr;
	spinlock_t lock;
	unsigned long usage_map;
	struct xr_usb_adsp_shared_buf bufs[XR_USB_ADSP_SHARED_BUF_NUM];
};

struct audio_udev {
	struct usb_device *udev;
	struct list_head list;
};

struct audio_udev_stream {
	struct usb_device *udev;
	unsigned int data_ep_index;
	unsigned int sync_ep_index;
	struct list_head list;
	struct list_head stop_node;
	struct rcu_head rcu;
};

struct xring_usb_adsp {
	struct device *dev;
	struct notifier_block udev_nb;
	struct xr_usb_adsp_ops ops;
	struct xring_usb *xr_usb;
	struct platform_device *xhci;
	struct xr_usb_adsp_hcd *adsp_hcd;
	struct xr_usb_adsp_type adsp_pm_type;

	struct xr_usb_adsp_ipc *ipc;
	struct usb_device *root_udev;
	struct usb_device *cur_audio_udev;
	struct mutex mutex;
	struct mutex state_mutex;
	struct xr_usb_adsp_shared_buf_pool buf_pool;
	struct dentry *debugfs_root;
	struct xhci_sideband *sb;
	spinlock_t audio_dev_lock;
	struct list_head audio_dev_list;
	struct list_head stream_list;
	wait_queue_head_t stream_wait;
	atomic_t stream_run;
	atomic_t udev_suspend_pending;
	u32 quirks;
	/* status */
	unsigned support_suspend : 1;
	unsigned autosuspend : 1;
	unsigned suspending : 1;
	unsigned suspended : 1;
	unsigned handling_adsp_exception : 1;

	struct recovery_ops adsp_recovery_ops;
	struct adsp_ssr_action *adsp_recovery_action;
	struct snd_ops adsp_snd_ops;
};

static inline bool usb_adsp_support_autosuspend(struct xring_usb_adsp *usb_adsp)
{
	return usb_adsp->autosuspend && usb_adsp->root_udev;
}

/* switch.c */
int xr_usb_adsp_switch_on(struct xring_usb_adsp *usb_adsp, struct platform_device *xhci);
int xr_usb_adsp_switch_off(struct xring_usb_adsp *usb_adsp);
int xr_usb_adsp_register_second_interrupter(struct xring_usb_adsp *usb_adsp, struct usb_device *udev);
void xr_usb_adsp_unregister_second_interrupter(struct xring_usb_adsp *usb_adsp, struct usb_device *udev);
int xr_usb_adsp_start_stream(void *context,
		struct snd_usb_substream *subs);
int xr_usb_adsp_stop_stream_process(struct xring_usb_adsp *usb_adsp,
				    struct audio_udev_stream *stream);
/* core.c */
bool xr_usb_adsp_check_supp_acpu_sleep(struct usb_device *udev);
int xr_usb_adsp_stop(void *context);
int xr_usb_adsp_start_setting(struct xring_usb_adsp *usb_adsp,
		struct platform_device *xhci);
int xr_usb_adsp_stop_setting(struct xring_usb_adsp *usb_adsp);
const struct xr_usb_adsp_shared_buf *
xr_usb_adsp_get_shared_buf(struct xring_usb_adsp *usb_adsp, u32 len);
void xr_usb_adsp_put_shared_buf(struct xring_usb_adsp *usb_adsp,
				const struct xr_usb_adsp_shared_buf *buf);
void xr_usb_adsp_switch_notify(struct xring_usb_adsp *usb_adsp,
			       unsigned long action);
void xr_usb_adsp_dbg_trace(void (*trace)(struct va_format *), const char *fmt,
			   ...);
bool adsp_check_audio_udev(struct usb_device *udev);
void adsp_add_audio_udev(struct xring_usb_adsp *usb_adsp,
			 struct usb_device *udev);
void adsp_remove_audio_udev(struct xring_usb_adsp *usb_adsp,
			    struct usb_device *udev);
bool adsp_check_udev_on_list(struct xring_usb_adsp *usb_adsp,
			     struct usb_device *udev);
#endif /* _XR_USB_ADSP_CORE_H */
