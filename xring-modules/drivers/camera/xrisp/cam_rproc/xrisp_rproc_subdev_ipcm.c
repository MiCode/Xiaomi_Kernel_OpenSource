// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "rproc_ipcm", __func__, __LINE__

#include <linux/delay.h>
#include <linux/stddef.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/remoteproc.h>
#include <soc/xring/xrisp/xrisp.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "xrisp_rproc.h"
#include "xrisp_ipcm.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_log.h"

#define IPCM_MEM_RSC_NAME "ipcm_shm"
#define XRISP_WAIT_WFI_ACK_TIMEOUT_MS (500)

#define to_xrisp_ipcm(subdev) container_of(subdev, struct xrisp_rproc_ipcm, subdev)


static bool xrisp_wfi_ack_open = true;
module_param(xrisp_wfi_ack_open, bool, 0600);
MODULE_PARM_DESC(xrisp_wfi_ack_open, "Enable wait for wfi ack from remote\n");

static int xrisp_ipcm_notify_remote_inio_wfi(struct cam_rproc *xrisp_rproc)
{
	uint32_t wfi_msg = XRISP_RPROC_SET_WFI;
	int ret;

	if (!xrisp_rproc)
		return -ENODEV;

	reinit_completion(&xrisp_rproc->rproc_ipcm.wfi_ack_complete);

	ret = xrisp_rproc_mbox_send_sync(&wfi_msg, sizeof(wfi_msg));
	if (ret) {
		XRISP_PR_ERROR("send wfi to remote failed\n");
		return ret;
	}

	XRISP_PR_INFO("send wfi msg to remote\n");

	if (xrisp_wfi_ack_open) {
		ktime_t start, end;

		start = ktime_get();
		ret = wait_for_completion_timeout(&xrisp_rproc->rproc_ipcm.wfi_ack_complete,
						  msecs_to_jiffies(XRISP_WAIT_WFI_ACK_TIMEOUT_MS));
		if (!ret) {
			XRISP_PR_WARN("wait for wfi ack timeout\n");
			return -ETIMEDOUT;
		}

		end = ktime_get();
		XRISP_PR_DEBUG("remote into wfi done, used %lld ms\n", ktime_ms_delta(end, start));
	}

	return 0;
}

static int xrisp_rproc_drv_ipcm_ready_notify(void)
{
	int stage = XRISP_BOOT_STAGE_DRV_IPCM_READY;

	return xrisp_ipcm_msg_send_from_drv(&stage, sizeof(stage), 0, IPCC_TOPIC_START);
}

static int xrisp_ipcm_subdev_start(struct rproc_subdev *subdev)
{
	struct xrisp_rproc_ipcm *ipcm = to_xrisp_ipcm(subdev);
	int ret = 0;

	if (ipcm->avail) {
		XRISP_PR_INFO("ipcm subdev already start");
		return 0;
	}

	XRISP_PR_DEBUG("ipcm subdev starting...");
	ipcm->mem = xrisp_rproc_find_carveout_by_name(ipcm->rproc, IPCM_MEM_RSC_NAME);
	if (!ipcm->mem) {
		XRISP_PR_ERROR("ipcm subdev not find mem carveout");
		return -ENODEV;
	}

	if (!ipcm->mem->va || !ipcm->mem->da || !ipcm->mem->len) {
		XRISP_PR_ERROR("ipcm mem not ready");
		return -ENOMEM;
	}

	XRISP_PR_DEBUG("ipcm mem kva=%p, da=0x%x, size=%zu", ipcm->mem->va, ipcm->mem->da,
		      ipcm->mem->len);

	if (ipcm->ipcm_start == NULL) {
		XRISP_PR_ERROR("ipcm start func not register");
		return -EINVAL;
	}

	ret = ipcm->ipcm_start(ipcm->mem);
	if (ret) {
		XRISP_PR_ERROR("ipcm start failed: %d", ret);
		return ret;
	}

	ret = xrisp_rproc_boot_stage_wait(XRISP_BOOT_STAGE_ISP_IPCM_READY,
					  STAGE_ISP_IPCM_READY_WAIT_TIMEOUT);
	if (ret) {
		XRISP_PR_ERROR("wait isp ipcm ready timeout");
		return ret;
	}

	ret = xrisp_rproc_drv_ipcm_ready_notify();
	if (ret) {
		XRISP_PR_ERROR("notify remote ipcm ready failed: %d", ret);
		return -EINVAL;
	}

	ipcm->avail = true;

	return ret;
}

static void xrisp_ipcm_subdev_stop(struct rproc_subdev *subdev, bool crashed)
{
	struct xrisp_rproc_ipcm *ipcm;
	int wfi_ret;

	ipcm = to_xrisp_ipcm(subdev);
	if (!ipcm->avail) {
		XRISP_PR_INFO("ipcm subdev not start");
		return;
	}

	wfi_ret = xrisp_ipcm_notify_remote_inio_wfi(g_xrproc);
	if (wfi_ret)
		xrisp_rproc_wfi_ack_irq_mask(g_xrproc);

	XRISP_PR_DEBUG("ipcm subdev stop");

	if (ipcm->mem && ipcm->ipcm_stop)
		ipcm->ipcm_stop(ipcm->mem, crashed);

	ipcm->mem = NULL;
	ipcm->avail = false;
}

int xrisp_register_ipcm_ops(int (*ipcm_start)(void *priv),
			    void (*ipcm_stop)(void *priv, bool crashed))
{
	if (!ipcm_start || !ipcm_stop)
		return -EINVAL;

	if (!g_xrproc)
		return -ENODEV;

	g_xrproc->rproc_ipcm.ipcm_start = ipcm_start;
	g_xrproc->rproc_ipcm.ipcm_stop = ipcm_stop;

	XRISP_PR_DEBUG("ipcm ops register success");
	return 0;
}
EXPORT_SYMBOL(xrisp_register_ipcm_ops);

int xrisp_unregister_ipcm_ops(void)
{
	if (!g_xrproc)
		return -ENODEV;

	g_xrproc->rproc_ipcm.ipcm_start = NULL;
	g_xrproc->rproc_ipcm.ipcm_stop = NULL;

	return 0;
}
EXPORT_SYMBOL(xrisp_unregister_ipcm_ops);

void xrisp_rproc_add_ipcm_subdev(struct cam_rproc *xrisp_rproc)
{
	struct xrisp_rproc_ipcm *ipcm;

	ipcm = &xrisp_rproc->rproc_ipcm;
	ipcm->rproc = xrisp_rproc->rproc;
	ipcm->subdev.start = xrisp_ipcm_subdev_start;
	ipcm->subdev.stop = xrisp_ipcm_subdev_stop;
	ipcm->ipcm_start = NULL;
	ipcm->ipcm_stop = NULL;

	ipcm->mem = NULL;
	ipcm->avail = false;

	rproc_add_subdev(ipcm->rproc, &ipcm->subdev);

	XRISP_PR_DEBUG("ipcm subdev add");
}

void xrisp_rproc_remove_ipcm_subdev(struct cam_rproc *xrisp_rproc)
{
	struct xrisp_rproc_ipcm *ipcm;

	ipcm = &xrisp_rproc->rproc_ipcm;
	ipcm->ipcm_start = NULL;
	ipcm->ipcm_stop = NULL;

	ipcm->mem = NULL;
	ipcm->avail = false;

	rproc_remove_subdev(ipcm->rproc, &ipcm->subdev);
}
