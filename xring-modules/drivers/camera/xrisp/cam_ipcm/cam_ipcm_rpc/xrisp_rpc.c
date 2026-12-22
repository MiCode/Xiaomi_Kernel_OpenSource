// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "drv_rpc", __func__, __LINE__

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/uaccess.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "xrisp_top.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_rpc.h"
#include "xrisp_log.h"

/* drv rpc server function structure */
struct xrisp_rpc_drv_func {
	xrisp_drvrpc_handler_t func;
	bool allow_reply;
};

struct xrisp_rpc_server_mgr {
	struct xrisp_rpc_drv_func func_tb[XRRPC_FUNCID_ISP2DRV_MAX];
	struct mutex mtx;
};

static struct xrisp_rpc_server_mgr g_server_mgr;

static inline void rpc_server_lock(void)
{
	mutex_lock(&g_server_mgr.mtx);
}

static inline void rpc_server_unlock(void)
{
	mutex_unlock(&g_server_mgr.mtx);
}

int xrisp_rpc_server_drv_func_register(uint8_t func_id, xrisp_drvrpc_handler_t func,
				       bool allow_reply)
{
	if (func_id >= XRRPC_FUNCID_ISP2DRV_MAX || !func) {
		XRISP_PR_ERROR("invalid parma, func_id=%d, func=%p\n", func_id, func);
		return -EINVAL;
	}

	rpc_server_lock();

	if (g_server_mgr.func_tb[func_id].func) {
		rpc_server_unlock();
		XRISP_PR_ERROR("func_id=%d already registered", func_id);
		return -EBUSY;
	}

	g_server_mgr.func_tb[func_id].func = func;
	g_server_mgr.func_tb[func_id].allow_reply = allow_reply;

	rpc_server_unlock();

	XRISP_PR_DEBUG("func_id=%d register ok", func_id);
	return 0;
}

int xrisp_rpc_server_drv_func_unregister(uint8_t func_id)
{
	if (func_id >= XRRPC_FUNCID_ISP2DRV_MAX) {
		XRISP_PR_ERROR("invalid func_id=%d", func_id);
		return -EINVAL;
	}

	rpc_server_lock();
	g_server_mgr.func_tb[func_id].func = NULL;
	g_server_mgr.func_tb[func_id].allow_reply = false;
	rpc_server_unlock();

	XRISP_PR_DEBUG("func_id=%d unregister ok", func_id);
	return 0;
}

static inline int xrisp_rpc_server_get_drv_func(uint32_t func_id,
						struct xrisp_rpc_drv_func *func_info)
{
	if (func_id >= XRRPC_FUNCID_ISP2DRV_MAX) {
		XRISP_PR_ERROR("invalid func_id=%d", func_id);
		return -ENOENT;
	}

	rpc_server_lock();
	*func_info = g_server_mgr.func_tb[func_id];
	rpc_server_unlock();
	if (!func_info->func) {
		XRISP_PR_ERROR("func_id=%d not registered", func_id);
		return -EINVAL;
	}

	return 0;
}

// xrisp_rpc_drv_server() - Handle ISP -> DRV RPC request
static int xrisp_rpc_drv_server(void *data, unsigned int len)
{
	struct xrisp_rpc_head *rpc_head = data;
	uint8_t reply_msg[IPCC_PAYLOAD_MAX_SIZE] = { 0 };
	struct xrisp_rpc_head *reply_rpc_head = (struct xrisp_rpc_head *)(void *)reply_msg;
	ktime_t start_ts = xrisp_ipcm_get_ts_us();
	struct xrisp_rpc_drv_func func_info;
	int ret = XR_RPC_OK;

	if (!data || len < sizeof(*rpc_head) || len > IPCC_PAYLOAD_MAX_SIZE) {
		XRISP_PR_ERROR("invalid rpc request, data=%p len=%d", data, len);
		return -EINVAL;
	}

	if (rpc_head->size > XRRPC_LOAD_SIZE_MAX) {
		XRISP_PR_ERROR("req=%d seq=%d: invalid rpcload size, size=%u > max=%lu",
			       rpc_head->request_id, rpc_head->seq_id, rpc_head->size,
			       XRRPC_LOAD_SIZE_MAX);
		return -EINVAL;
	}

	ret = xrisp_rpc_server_get_drv_func(rpc_head->func_id, &func_info);
	if (ret) {
		XRISP_PR_ERROR("req=%d seq=%d: failed to get func %d, ret=%d", rpc_head->request_id,
			       rpc_head->seq_id, rpc_head->func_id, ret);
		return ret;
	}

#ifdef RPC_DEBUG_ENABLE
	XRISP_PR_INFO("func=%u seq_id=%u req_id=%u reply=%u run starting", rpc_head->func_id,
		      rpc_head->seq_id, rpc_head->request_id, rpc_head->need_reply);
#endif

	ret = func_info.func(rpc_head->rpcload, rpc_head->size, reply_rpc_head->rpcload,
			     &reply_rpc_head->size);
	if (ret < 0 && ret != -ENOMEM) {
		XRISP_PR_ERROR("req=%d seq=%d: func %d execute failed, ret=%d",
			       rpc_head->request_id, rpc_head->seq_id, rpc_head->func_id, ret);
	}

	if (reply_rpc_head->size > XRRPC_LOAD_SIZE_MAX) {
		XRISP_PR_WARN("result size=%u > max=%lu, truncated", reply_rpc_head->size,
			      XRRPC_LOAD_SIZE_MAX);
		reply_rpc_head->size = XRRPC_LOAD_SIZE_MAX;
	}

	if (!rpc_head->need_reply || !func_info.allow_reply) {
		XRISP_PR_DEBUG("req=%d seq=%d: func %d not need reply, ret=%d",
			       rpc_head->request_id, rpc_head->seq_id, rpc_head->func_id, ret);
		return 0;
	}

	reply_rpc_head->request_id = rpc_head->request_id;
	reply_rpc_head->func_id = rpc_head->func_id;
	reply_rpc_head->dir = XRISP_RPC_DIR_RESPONSE;
	reply_rpc_head->seq_id = rpc_head->seq_id;
	reply_rpc_head->ret = ret;
	reply_rpc_head->func_ts = (uint32_t)(xrisp_ipcm_get_ts_us() - start_ts);

	ret = xrisp_ipcm_msg_send_from_drv(reply_msg,
					   sizeof(*reply_rpc_head) + reply_rpc_head->size, 0,
					   IPCC_TOPIC_RPC_ISP2DRV);
	if (ret) {
		XRISP_PR_ERROR("req=%d seq=%d: func_id=%u reply failed: %d", rpc_head->request_id,
			       rpc_head->seq_id, rpc_head->func_id, ret);
	} else {
		XRISP_PR_DEBUG("req=%d seq=%d: func_id=%u reply success", rpc_head->request_id,
			       rpc_head->seq_id, rpc_head->func_id);
	}

	return ret;
}

static int xrisp_rpc_drv_server_init(void)
{
	return xrisp_ipcm_topic_ops_register(IPCC_TOPIC_RPC_ISP2DRV, xrisp_rpc_drv_server);
}

static void xrisp_rpc_drv_server_exit(void)
{
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_RPC_ISP2DRV);
}

int xrisp_rpc_init(void)
{
	int ret;

	mutex_init(&g_server_mgr.mtx);

	ret = xrisp_rpc_drv_server_init();
	if (ret) {
		XRISP_PR_ERROR("rpc drv server init failed: %d", ret);
		return ret;
	}

	ret = xrisp_rpc_client_init();
	if (ret) {
		XRISP_PR_ERROR("rpc client init failed: %d", ret);
		goto exit_server_stub;
	}

	ret = xrisp_rpc_heap_init();
	if (ret) {
		XRISP_PR_ERROR("rpc heap init failed: %d", ret);
		goto exit_client_proxy;
	}
	ret = xrisp_rpc_npu_power_init();
	if (ret) {
		XRISP_PR_ERROR("rpc npu power init failed: %d", ret);
		goto exit_rpc_heap;
	}

	XRISP_PR_INFO("rpc init success");
	return 0;
exit_rpc_heap:
	xrisp_rpc_heap_exit();
exit_client_proxy:
	xrisp_rpc_client_exit();
exit_server_stub:
	xrisp_rpc_drv_server_exit();

	XRISP_PR_ERROR("rpc init failed");
	return ret;
}

void xrisp_rpc_exit(void)
{
	xrisp_rpc_npu_power_exit();
	xrisp_rpc_heap_exit();
	xrisp_rpc_client_exit();
	xrisp_rpc_drv_server_exit();
	mutex_destroy(&g_server_mgr.mtx);
	XRISP_PR_INFO("rpc exit success");
}
