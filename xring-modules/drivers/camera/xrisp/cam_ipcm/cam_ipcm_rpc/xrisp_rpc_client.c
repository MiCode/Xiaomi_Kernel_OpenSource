// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "rpc_client", __func__, __LINE__

#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/completion.h>
#include <linux/uaccess.h>
#include <linux/idr.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "xrisp_ipcm.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_rpc.h"
#include "xrisp_log.h"

#define XR_RPC_REQUESTS_START (1)
#define XR_RPC_REQUESTS_MAX   (256)

struct xrisp_rpc_req_t {
	uint32_t seq_id;
	uint8_t req_id;
	uint8_t func_id;
	uint8_t sync_type;
	uint8_t need_reply;
	struct xrisp_rpc_send *rpc_arg;
	struct completion comp;
	int ret;
};

struct xrisp_rpc_client_mgr_t {
	struct idr req_idr;
	struct mutex mtx;
};

static struct xrisp_rpc_client_mgr_t g_client_mgr;

static inline void rpc_client_lock(void)
{
	mutex_lock(&g_client_mgr.mtx);
}

static inline void rpc_client_unlock(void)
{
	mutex_unlock(&g_client_mgr.mtx);
}

static struct xrisp_rpc_req_t *xrisp_rpc_client_req_alloc(uint8_t *req_id)
{
	struct xrisp_rpc_req_t *req;
	int idx;

	if (!req_id) {
		XRISP_PR_ERROR("req_id is NULL");
		return NULL;
	}

	req = kzalloc(sizeof(*req), GFP_KERNEL);
	if (!req) {
		XRISP_PR_ERROR("kzalloc rpc req failed");
		return NULL;
	}

	rpc_client_lock();
	idx = idr_alloc_cyclic(&g_client_mgr.req_idr, req, XR_RPC_REQUESTS_START,
			       XR_RPC_REQUESTS_MAX, GFP_KERNEL);
	rpc_client_unlock();

	if (idx <= 0) {
		kfree(req);
		XRISP_PR_ERROR("idr_alloc failed %d", idx);
		return NULL;
	}

	req->req_id = idx;
	init_completion(&req->comp);
	*req_id = idx;

	XRISP_PR_DEBUG("alloc req %d ok", idx);
	return req;
}

static void xrisp_rpc_client_req_free(uint8_t req_id)
{
	struct xrisp_rpc_req_t *req = NULL;

	rpc_client_lock();
	req = idr_find(&g_client_mgr.req_idr, req_id);
	if (req)
		idr_remove(&g_client_mgr.req_idr, req_id);

	rpc_client_unlock();

	kfree(req);

	if (!req)
		XRISP_PR_WARN("req %d not found", req_id);
	else
		XRISP_PR_DEBUG("req %d free", req_id);
}

/**
 * xrisp_rpc_client_send_request() - HAL send rpc request -> ISP
 * @rpc_arg: Pointer to the RPC parameter from HAL
 * @uid:  user_id
 */
int xrisp_rpc_client_send_request(struct xrisp_rpc_send *rpc_arg, uint32_t uid)
{
	uint8_t ipc_msg[IPCC_PAYLOAD_MAX_SIZE] = { 0 };
	struct xrisp_rpc_head *rpc_head = (struct xrisp_rpc_head *)(void *)ipc_msg;
	struct xrisp_rpc_req_t *req = NULL;
	uint8_t req_id = 0;
	int ret;

	if (rpc_arg->size > XRRPC_LOAD_SIZE_MAX || uid >= IPCM_SUPPORT_USER_MAX) {
		XRISP_PR_ERROR("invalid param,size=%d, uid=%d", rpc_arg->size, uid);
		return -EINVAL;
	}

#ifdef RPC_DEBUG_ENABLE
	XRISP_PR_INFO(
		"rpc_arg: seq=%d, func_id=%d, sync=%d, reply=%d, topic=%d, timeout=%d, size=%d",
		rpc_arg->seq_id, rpc_arg->func_id, rpc_arg->sync_type, rpc_arg->need_reply,
		rpc_arg->topic, rpc_arg->timeout_ms, rpc_arg->size);
#endif

	if (rpc_arg->sync_type == XRISP_RPC_SYNC_BLOCKING) {
		req = xrisp_rpc_client_req_alloc(&req_id);
		if (!req) {
			XRISP_PR_ERROR("failed to alloc rpc request");
			return -ENOMEM;
		}

		req->seq_id = rpc_arg->seq_id;
		req->func_id = rpc_arg->func_id;
		req->sync_type = rpc_arg->sync_type;
		req->need_reply = rpc_arg->need_reply;

		if (rpc_arg->need_reply)
			req->rpc_arg = rpc_arg;
	}

	//fill rpc_head
	*rpc_head = (struct xrisp_rpc_head){
		.request_id = req_id,
		.func_id = rpc_arg->func_id,
		.dir = XRISP_RPC_DIR_REQUEST,
		.seq_id = rpc_arg->seq_id,
		.need_reply = rpc_arg->need_reply,
		.size = rpc_arg->size,
	};
	memcpy(rpc_head->rpcload, rpc_arg->rpcload, rpc_arg->size);

	ret = xrisp_ipcm_msg_send_core((void *)ipc_msg, rpc_arg->size + sizeof(*rpc_head), 0,
				       rpc_arg->topic, uid);
	if (ret) {
		XRISP_PR_ERROR("ipc send failed, ret=%d", ret);
		if (req_id)
			xrisp_rpc_client_req_free(req_id);

		return ret;
	}

	if (rpc_arg->sync_type == XRISP_RPC_SYNC_BLOCKING) {
		long wait_jiffies = wait_for_completion_interruptible_timeout(
			&req->comp, msecs_to_jiffies(rpc_arg->timeout_ms));

		if (!wait_jiffies) {
			XRISP_PR_ERROR(
				"sync rpc request timeout, req_id=%d seq_id=%d func_id=%d wait=%dms",
				req_id, rpc_arg->seq_id, rpc_arg->func_id, rpc_arg->timeout_ms);
			ret = -ETIMEDOUT;
		} else {
			XRISP_PR_DEBUG("sync rpc request done, wait %d ms",
				       rpc_arg->timeout_ms - jiffies_to_msecs(wait_jiffies));

			ret = req->ret;
		}

		xrisp_rpc_client_req_free(req_id);
	}

	XRISP_PR_DEBUG("rpc req done ret=%d, req_id=%d seq_id=%d func_id=%d need_reply=%d sync=%d",
		       ret, req_id, rpc_arg->seq_id, rpc_arg->func_id, rpc_arg->need_reply,
		       rpc_arg->sync_type);

	return ret;
}

/**
 * xrisp_rpc_client_sync_response() - Handle HAL->ISP sync rpc_response from ISP server
 */
static int xrisp_rpc_client_sync_response(void *data, unsigned int len)
{
	struct xrisp_rpc_head *rpc_head = (struct xrisp_rpc_head *)data;
	struct xrisp_rpc_req_t *req;
	uint32_t result_size;

	if (!rpc_head || len < sizeof(struct xrisp_rpc_head) || len > IPCC_PAYLOAD_MAX_SIZE) {
		XRISP_PR_ERROR("invalid param: data=%p, len=%u", data, len);
		return -EINVAL;
	}

#ifdef RPC_DEBUG_ENABLE
	XRISP_PR_INFO(
		"sync rpc response: req=%d, func_id=%d, dir=%d, seq_id=%d, func_ts=%u, ret=%d, size=%d, len=%d, result_size=%lu",
		rpc_head->request_id, rpc_head->func_id, rpc_head->dir, rpc_head->seq_id,
		rpc_head->func_ts, rpc_head->ret, rpc_head->size, len, len - sizeof(*rpc_head));
#endif

	if (rpc_head->dir != XRISP_RPC_DIR_RESPONSE) {
		XRISP_PR_ERROR("invalid rpc dir %d, exp %d", rpc_head->dir, XRISP_RPC_DIR_RESPONSE);
		return -EINVAL;
	}

	rpc_client_lock();
	req = idr_find(&g_client_mgr.req_idr, rpc_head->request_id);
	if (!req) {
		rpc_client_unlock();
		XRISP_PR_WARN("not found req %d", rpc_head->request_id);
		return -ENOENT;
	}

	if (req->sync_type != XRISP_RPC_SYNC_BLOCKING) {
		XRISP_PR_ERROR("unexpected sync_type %d, exp %d", req->sync_type,
			       XRISP_RPC_SYNC_BLOCKING);
		req->ret = -EINVAL;
		goto resp_unlock;
	}

	if (req->seq_id != rpc_head->seq_id) {
		XRISP_PR_WARN("seq_id mismatch: exp %d, got %d", req->seq_id, rpc_head->seq_id);
		req->ret = -ENOENT;
		goto resp_unlock;
	}

	if (req->need_reply) {
		if (!req->rpc_arg) {
			XRISP_PR_ERROR("req rpc_arg is NULL, copy to user failed");
			req->ret = -EFAULT;
			goto resp_unlock;
		}

		result_size = len - sizeof(struct xrisp_rpc_head);
		if (rpc_head->size > result_size) {
			XRISP_PR_WARN("truncating result_size %u -> %u", rpc_head->size,
				      result_size);
			rpc_head->size = result_size;
		}

		req->rpc_arg->size = rpc_head->size;
		memcpy(req->rpc_arg->rpcload, rpc_head->rpcload, rpc_head->size);
		req->ret = rpc_head->ret;
	}

resp_unlock:
	complete(&req->comp);
	rpc_client_unlock();

	XRISP_PR_DEBUG("rpc sync response complete, req_id=%d, ret=%d", rpc_head->request_id,
		       req->ret);
	return 0;
}

int xrisp_rpc_client_init(void)
{
	int ret;

	ret = xrisp_ipcm_topic_ops_register(IPCC_TOPIC_RPC_HAL2ISP, xrisp_rpc_client_sync_response);
	if (ret) {
		XRISP_PR_ERROR("rpc_client ops register failed, ret=%d", ret);
		return -EINVAL;
	}

	idr_init(&g_client_mgr.req_idr);
	mutex_init(&g_client_mgr.mtx);

	XRISP_PR_DEBUG("rpc client init done");
	return 0;
}

void xrisp_rpc_client_exit(void)
{
	struct xrisp_rpc_req_t *req;
	uint32_t id = XR_RPC_REQUESTS_START;

	rpc_client_lock();

	for (id = XR_RPC_REQUESTS_START; id < XR_RPC_REQUESTS_MAX; id++) {
		req = idr_find(&g_client_mgr.req_idr, id);
		if (!req)
			continue;

		XRISP_PR_INFO("cleaning up unfinished req_id %u", id);
		idr_remove(&g_client_mgr.req_idr, id);
		kfree(req);
	}

	idr_destroy(&g_client_mgr.req_idr);
	rpc_client_unlock();

	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_RPC_HAL2ISP);

	XRISP_PR_DEBUG("rpc client exited");
}
