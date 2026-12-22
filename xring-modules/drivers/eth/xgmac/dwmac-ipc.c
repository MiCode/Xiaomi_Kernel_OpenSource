// SPDX-License-Identifier: GPL-2.0
/*
 * dwmac-ipc.c - IPC Driver for XRing ETH ADSP.
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/completion.h>
#include <linux/errno.h>
#include <linux/jiffies.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/types.h>

#include "xr-audio-ipc.h"
#include "xr-acore-define.h"
#include "xr-acore-utils.h"
#include "dwmac-ipc.h"

/* Per-message wait context */
struct eth_ipc_wait {
	unsigned int waiting : 1;
	struct completion comp;
	int result;
};

/* ETH IPC context */
struct xr_eth_ipc {
	struct device *dev;
	struct mutex wait_mutex;
	struct eth_ipc_wait ipcs_wait[XR_ETH_AP_MSG_ID_MAX];
};

static struct xr_eth_ipc *g_eth_ipc;

/* ETH IPC receive callback */
static void eth_ipc_recv(void *msg, int len, void *priv)
{
	struct eth_adsp_msg *eth_msg = (struct eth_adsp_msg *)msg;
	struct eth_ipc_wait *ipc_wait = NULL;

	if (!eth_msg || !g_eth_ipc ||
	    len < (int)sizeof(struct xring_aud_msg_header)) {
		pr_err("%s: invalid message\n", __func__);
		return;
	}

	if (eth_msg->header.msg_source != AP_ETH_MSG)
		return;

	if ((int)eth_msg->header.len != len) {
		dev_err(g_eth_ipc->dev, "message length %u does not match ipc len %d\n",
		       eth_msg->header.len, len);
		return;
	}

	if (eth_msg->header.cmd_id >= XR_ETH_AP_MSG_ID_MAX) {
		dev_err(g_eth_ipc->dev, "IPC invalid msg id %u\n", eth_msg->header.cmd_id);
		return;
	}

	dev_info(g_eth_ipc->dev, "IPC cmd %u receive ack message\n", eth_msg->header.cmd_id);

	mutex_lock(&g_eth_ipc->wait_mutex);
	ipc_wait = &g_eth_ipc->ipcs_wait[eth_msg->header.cmd_id];
	if (ipc_wait->waiting) {
		ipc_wait->result = eth_msg->header.result;
		complete(&ipc_wait->comp);
	}
	mutex_unlock(&g_eth_ipc->wait_mutex);
}

int xr_eth_ipc_send_msg_wait_ack(void *msg, unsigned int len,
				 unsigned long timeout)
{
	struct eth_adsp_msg *eth_msg = (struct eth_adsp_msg *)msg;
	struct audio_ipc_drv_priv *ipc_drv;
	struct eth_ipc_wait *ipc_wait = NULL;
	int ret;

	if (!g_eth_ipc || !eth_msg)
		return -EINVAL;

	if (eth_msg->header.cmd_id >= XR_ETH_AP_MSG_ID_MAX)
		return -EINVAL;

	ipc_drv = xr_audio_ipc_drv_get(AP_ETH_MSG);
	if (!ipc_drv) {
		dev_err(g_eth_ipc->dev, "failed to get audio IPC drv\n");
		return -EINVAL;
	}

	/* fill msg header */
	eth_msg->header.len = (uint16_t)len;
	eth_msg->header.msg_source = ipc_drv->source_id;

	mutex_lock(&g_eth_ipc->wait_mutex);
	ipc_wait = &g_eth_ipc->ipcs_wait[eth_msg->header.cmd_id];
	if (ipc_wait->waiting) {
		dev_err(g_eth_ipc->dev, "IPC message %u wait busy\n", eth_msg->header.cmd_id);
		mutex_unlock(&g_eth_ipc->wait_mutex);
		return -EBUSY;
	}

	reinit_completion(&ipc_wait->comp);
	ipc_wait->result = -EINPROGRESS;
	ipc_wait->waiting = true;
	mutex_unlock(&g_eth_ipc->wait_mutex);

	if (xr_adsp_vote_register(AUDIO_AVB_CONN_SESS) < 0)
		dev_err(g_eth_ipc->dev, "audio avb power up failed\n");

	ret = ipc_drv->ops->send(ipc_drv, (unsigned int *)(void *)eth_msg, len);
	if (ret) {
		dev_err(g_eth_ipc->dev, "failed to send IPC message\n");
		goto err_release_wait;
	}

	if (!wait_for_completion_timeout(&ipc_wait->comp,
					 msecs_to_jiffies(timeout))) {
		dev_err(g_eth_ipc->dev, "IPC timed out waiting for ack of cmd %u\n",
		       eth_msg->header.cmd_id);
		ret = -ETIMEDOUT;
		goto err_release_wait;
	}

	if (xr_adsp_vote_unregister(AUDIO_AVB_CONN_SESS) < 0)
		dev_err(g_eth_ipc->dev, "audio avb power down failed\n");

	mutex_lock(&g_eth_ipc->wait_mutex);
	ret = ipc_wait->result;
	ipc_wait->waiting = false;
	mutex_unlock(&g_eth_ipc->wait_mutex);

	return ret;

err_release_wait:
	if (xr_adsp_vote_unregister(AUDIO_AVB_CONN_SESS) < 0)
		dev_err(g_eth_ipc->dev, "audio avb power down failed\n");
	mutex_lock(&g_eth_ipc->wait_mutex);
	ipc_wait->waiting = false;
	mutex_unlock(&g_eth_ipc->wait_mutex);

	return ret;
}

int xr_eth_ipc_init(struct device *dev)
{
	int i;

	if (g_eth_ipc)
		return 0;

	g_eth_ipc = kzalloc(sizeof(*g_eth_ipc), GFP_KERNEL);
	if (!g_eth_ipc)
		return -ENOMEM;

	mutex_init(&g_eth_ipc->wait_mutex);
	g_eth_ipc->dev = dev;

	for (i = 0; i < XR_ETH_AP_MSG_ID_MAX; i++)
		init_completion(&g_eth_ipc->ipcs_wait[i].comp);

	xr_audio_ipc_register(AP_ETH_MSG, eth_ipc_recv, g_eth_ipc);

	dev_info(g_eth_ipc->dev, "eth ipc initialized\n");
	return 0;
}

void xr_eth_ipc_exit(void)
{
	if (!g_eth_ipc)
		return;

	xr_audio_ipc_unregister(AP_ETH_MSG);

	dev_info(g_eth_ipc->dev, "eth ipc destroyed\n");

	kfree(g_eth_ipc);
	g_eth_ipc = NULL;
}
