// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/debugfs.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_irq.h>
#include <linux/irq.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/time64.h>

#include "xrisp_top.h"
#include "xrisp_ipc_common.h"
#include "xrisp_edr_common.h"
#include "xrisp_ipcm_api.h"
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

//edr ipc recv function

static int edr_ipc_rcv_cb(void *data, unsigned int len)
{
	struct edr_msg *msg = (struct edr_msg *)(data);
	int timeout = 2000;

	if (!msg) {
		edr_err("rcv data is null");
		return -1;
	}
#if EDR_DEBUG
	edr_debug("recv edr msg: %d bytes", len);
	edr_debug("msg->opcode: %d", msg->opcode);
	edr_debug("msg->mdr_needed: %d", msg->mdr_needed);
	edr_debug("msg->reserved: %d", msg->reserved);
	edr_debug("msg->msg_id: %d", msg->msg_id);
	edr_debug("msg->timestamp: %lld", msg->timestamp);
#endif
	switch (msg->opcode) {
	case EDR_MSG_OPCODE_EXCEPTION_EVENT:
	#if EDR_DEBUG
		edr_debug("msg->need_callback: %d", msg->exception_event.need_callback);
		edr_debug("msg->dev_id: %d", msg->exception_event.dev_id);
		edr_debug("msg->main_type: %d", msg->exception_event.main_type);
		edr_debug("msg->sub_type: %d", msg->exception_event.sub_type);
		edr_debug("msg->logdumpmask: %u", msg->exception_event.log_dump_mask);
		edr_debug("msg->frame_id: %llu", msg->exception_event.frame_id);
	#endif
		break;
	case EDR_MSG_OPCODE_BUF_INFO:
	#if EDR_DEBUG
		edr_debug("msg->size: %d", msg->buf_info.size);
		edr_debug("msg->hwaddr: %lld", msg->buf_info.hwaddr);
	#endif
		break;
	case EDR_MSG_OPCODE_FAULT_INJECT:
		break;
	case EDR_MSG_OPCODE_FAULT_INJECT_ACK:
		break;
	case EDR_MSG_OPCODE_RAMTRACE:
		break;
	case EDR_MSG_OPCODE_PERFEVENT:
		break;
	case EDR_MSG_OPCODE_THREAD_EXIT:
		break;
	case EDR_MSG_OPCODE_FW_POWERON:
		while (timeout > 0 && (atomic_read(&ramlog_init_done) == 0)) {
			timeout -= 1;
			usleep_range(1000, 1001);
		}
		break;
	default:
		edr_err("invaid opcode, pls check");
		return -1;
	}
	edr_fw_submit_api(msg);
	return 0;
}

void edr_ipc_rcv(void)
{
	edr_info("ipc register ok");
	xrisp_ipcm_topic_ops_register(IPCC_TOPIC_EDR, edr_ipc_rcv_cb);
}

void edr_ipc_exit(void)
{
	edr_info("ipc unregister ok");
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_EDR);
}

//edr ipc send function, flag: 0 ramlog； flag: 1 edr
int edr_ipc_send(void *data, unsigned int len, int flag)
{
	int ret;

	if (flag == 1) {
	#if EDR_DEBUG
		struct EdrIpcAp2Isp *val = (struct EdrIpcAp2Isp *)data;
	#endif
		if (!data) {
			edr_err("send data is null");
			return -1;
		}
		edr_debug("buffer: len:%d;msgid:%llu;opcode:%d;size:%d;iova:0x%llx",
			len, val->msgid, val->opcode, val->buf_info.size, val->buf_info.hwaddr);

		ret = xrisp_ipcm_msg_send_from_drv(data, len, 0, IPCC_TOPIC_EDR);
		if (ret != 0) {
			edr_err("send data failed, ret = %d", ret);
			return -1;
		}
	} else {
		ret = xrisp_ipcm_msg_send_from_drv(data, len, 0, IPCC_TOPIC_RAMLOG);
		if (ret != 0) {
			edr_err("set ramlog level failed, ret = %d", ret);
			return -1;
		}
	}
	return 0;
}

int xrisp_edr_ipc_init(void)
{
	edr_debug("edr ipc init");
	edr_register_ipc_send(&edr_ipc_send);
	edr_ipc_rcv();

	return 0;
}

void xrisp_edr_ipc_exit(void)
{
	edr_ipc_exit();
}
