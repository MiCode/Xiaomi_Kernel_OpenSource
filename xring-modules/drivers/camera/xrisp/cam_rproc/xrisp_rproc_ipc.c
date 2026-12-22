// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#include "linux/compiler_attributes.h"
#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "rproc_ipc", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "rproc_ipc", __func__, __LINE__

#include <linux/slab.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "xrisp_ipcm_api.h"
#include "xrisp_rproc.h"
#include "xrisp_rproc_api.h"
#include "xrisp_log.h"

static struct rproc_mbox_msg_cb rproc_msg_cb[XRISP_RPROC_MSG_MAX];

void xrisp_rproc_msg_register(enum xrisp_rproc_msg_type msg_type, callback_func_t callback,
			      void *priv)
{
	if (!callback || !priv)
		return;

	rproc_msg_cb[msg_type].callback = callback;
	rproc_msg_cb[msg_type].priv = priv;
}

void xrisp_rproc_msg_unregister(enum xrisp_rproc_msg_type msg_type)
{
	rproc_msg_cb[msg_type].callback = NULL;
	rproc_msg_cb[msg_type].priv = NULL;
}

static void xrisp_rproc_mbox_rxwork(struct work_struct *work)
{
	struct rproc_mbox_work *rproc_work = container_of(work, struct rproc_mbox_work, work);

	if (rproc_work->callback)
		rproc_work->callback(rproc_work->priv, rproc_work->data);

	kfree(rproc_work);
}

__maybe_unused static void xrisp_rproc_mbox_recv_callback(void *rx_buff, void *arg)
{
	struct rproc_mbox_work *rproc_work;
	enum xrisp_rproc_msg_type msg_type;

	msg_type = *(uint32_t *)rx_buff;

	// XRISP_PR_DEBUG("rproc mbox recv %d", msg_type);

	if (!g_xrproc)
		return;

	if (msg_type >= XRISP_RPROC_MSG_MAX || msg_type <= XRISP_RPROC_MSG_INVALED) {
		XRISP_PR_WARN("unkown rproc msg %d", msg_type);
		return;
	}

	if (msg_type == XRISP_RPROC_MSG_KICK) {
		queue_work(g_xrproc->workqueue, &g_xrproc->kick_work);
		return;
	}

	if (!rproc_msg_cb[msg_type].callback || !rproc_msg_cb[msg_type].priv)
		XRISP_PR_WARN("no work to do for %d", msg_type);

	rproc_work = kzalloc(sizeof(struct rproc_mbox_work), GFP_ATOMIC);
	if (!rproc_work) {
		XRISP_PR_ERROR("alloc rproc_mbox_work failed");
		return;
	}
	memcpy(rproc_work->data, rx_buff, MBOX_MAX_DATA_REG * sizeof(uint32_t));
	rproc_work->priv = rproc_msg_cb[msg_type].priv;
	rproc_work->callback = rproc_msg_cb[msg_type].callback;
	INIT_WORK(&rproc_work->work, xrisp_rproc_mbox_rxwork);

	queue_work(g_xrproc->workqueue, &rproc_work->work);
}

int xrisp_rproc_mbox_init(void)
{
	int ret = 0;

	//ret = xr_rproc_fast_ack_recv_register(XRISP_RPROC_IPC_ID,
	//				      xrisp_rproc_mbox_recv_callback, NULL);
	if (ret)
		XRISP_PR_ERROR("rproc mbox init fail");
	memset(rproc_msg_cb, 0, sizeof(rproc_msg_cb));
	return ret;
}

void xrisp_rproc_mbox_exit(void)
{
	int ret = 0;

	memset(rproc_msg_cb, 0, sizeof(rproc_msg_cb));
	// ret = xr_rproc_fast_ack_recv_unregister(XRISP_RPROC_IPC_ID);
	if (ret)
		XRISP_PR_ERROR("rproc mbox exit fail");
}

static int xrisp_rproc_topic_ipcc_callback(void *data, unsigned int len)
{
	enum xrisp_rproc_msg_type msg_type;

	msg_type = *(uint32_t *)data;

	if (!g_xrproc)
		return -ENODEV;

	if (msg_type >= XRISP_RPROC_MSG_MAX || msg_type <= XRISP_RPROC_MSG_INVALED) {
		XRISP_PR_WARN("unkown rproc msg_type %d", msg_type);
		return -EINVAL;
	}

	if (rproc_msg_cb[msg_type].callback)
		rproc_msg_cb[msg_type].callback(rproc_msg_cb[msg_type].priv, data);
	else
		XRISP_PR_WARN("rproc msg_type %d callback is NULL", msg_type);

	return 0;
}

int xrisp_rproc_topic_ops_register(void)
{
	int ret = xrisp_ipcm_topic_ops_register(IPCC_TOPIC_RPROC, xrisp_rproc_topic_ipcc_callback);

	if (ret)
		XRISP_PR_ERROR("rproc topic init fail");

	memset(rproc_msg_cb, 0, sizeof(rproc_msg_cb));
	return ret;
}

void xrisp_rproc_topic_ops_unregister(void)
{
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_RPROC);
}

int xrisp_rproc_mbox_send_sync(unsigned int *tx_buffer, unsigned int len)
{
	return xrisp_rproc_ipcc_msg_send_sync(tx_buffer, len);
}

int xrisp_rproc_ipcc_msg_send_sync(unsigned int *tx_buffer, unsigned int len)
{
	return xrisp_ipcm_msg_send_from_drv(tx_buffer, len, 0, IPCC_TOPIC_RPROC);
}
