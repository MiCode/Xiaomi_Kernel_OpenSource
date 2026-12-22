// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "rpc_npu_power", __func__, __LINE__

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/atomic.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/list.h>
#include <linux/dma-buf.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include <soc/xring/xr_hpc_boot_interface.h>

#include "xrisp_cbm_api.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_rproc.h"
#include "xrisp_rpc.h"
#include "xrisp_debug.h"
#include "xrisp_log.h"

static bool is_power_up;
static DEFINE_MUTEX(npu_power_mutex);

static int xrisp_rpc_npu_power_req(void *arg, uint32_t size, void *result, uint32_t *result_size)
{
	struct rpc_npu_power_req *req = arg;
	struct rpc_npu_power_result result_out;
	int ret = 0;

	if (!req || size != sizeof(*req) || !result || !result_size) {
		XRISP_PR_ERROR("Invalid parameters, arg=%p, size=%u, result=%p, result_size=%p",
			       arg, size, result, result_size);
		return -EINVAL;
	}

	mutex_lock(&npu_power_mutex);
	switch (req->req_power_state) {
		case POWER_UP: {
			XRISP_PR_DEBUG("req npu power up");
			ret = hpc_boot_device();
			if (ret)
				XRISP_PR_ERROR("req npu power up fail, ret = %d", ret);
			else
				is_power_up = true;
		} break;
		case POWER_DOWN: {
			XRISP_PR_DEBUG("req npu power down");
			ret = hpc_shutdown_device();
			if (ret)
				XRISP_PR_ERROR("req npu power down fail, ret = %d", ret);
			else
				is_power_up = false;
		} break;
		case POWER_RESET: {
			XRISP_PR_DEBUG("req npu power reset");
		} break;
		default: {
			XRISP_PR_ERROR("invalid power cmd");
			ret = -EINVAL;
			break;
		}
	}
	mutex_unlock(&npu_power_mutex);

	result_out.req_power_result = ret;

	memcpy(result, &result_out, sizeof(result_out));
	*result_size = sizeof(result_out);

	return ret;
}


//isp poweroff need to clean up heap resource
void xrisp_rpc_npu_power_cleanup(void)
{
	mutex_lock(&npu_power_mutex);
	if (is_power_up)
		hpc_shutdown_device();
	mutex_unlock(&npu_power_mutex);
	XRISP_PR_DEBUG("resource cleanup done");
}

int xrisp_rpc_npu_power_init(void)
{
	xrisp_rpc_server_drv_func_register(XRRPC_FUNCID_NPU_POWER_REQ, xrisp_rpc_npu_power_req, true);
	return 0;
}

void xrisp_rpc_npu_power_exit(void)
{
	xrisp_rpc_npu_power_cleanup();
	xrisp_rpc_server_drv_func_unregister(XRRPC_FUNCID_NPU_POWER_REQ);
}
