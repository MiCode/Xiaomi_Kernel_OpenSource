/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef XR_AUDIO_IPC_H_
#define XR_AUDIO_IPC_H_

#include <linux/list.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>
#include <linux/sched/cputime.h>
#include <linux/sched/prio.h>
#include <linux/semaphore.h>

#include "xr-audio-mailbox.h"
#include "xr-acore.h"

#include <soc/xring/ipc/xr_ipc.h>

#define LPCORE_IPC_ID            (0)
#define CONFIG_IPC_MSG_DATA_LEN  (60)
#define IPC_V1_CHANNEL_NUM       (2)
#define IPC_V2_CHANNEL_NUM       (3)

typedef void (*recv_msg_cb)(void *msg, int len, void *priv);

struct audio_callback_t {
	recv_msg_cb callback;
	void *priv;
	ack_callback_t async_cb;
};

enum adsp_source_type {
	AP_AUDIO_MSG = 0,
	AP_USB_MSG = 1,
	AP_AUDIO_TOOL,
	AP_AUDIO_TO_DSP1,
	AP_ETH_MSG,
	MAX_SOURCE_TYPE_MSG,
};

struct send_data {
	struct xring_aud_msg send_msg;
	int ipc_id;
	int len;
	struct work_struct send_work;
};

struct recv_msg_list_node {
	struct list_head msg_list;
	struct xring_aud_msg msg;
	void *priv;
};

struct recv_data {
	struct work_struct work;
	struct xring_aud_msg msg;
};

struct wakeup_data {
	struct xring_aud_msg wakeup_msg;
	struct work_struct wakeup_work;
};

enum adsp_core_type {
	CORE_0,
	CORE_1,
	CORE_MAX,
};

enum audio_ipc_type {
	PERI_1 = 0,
	PERI_VIRT,
	AON_1,
	AUD_IPC_TYPE_MAX,
};

struct xr_audio_ipc_ops {
	int (*send)(void *ipc_priv, unsigned int *msg, unsigned int len);
	int (*register_cb)(void *ipc_priv, recv_msg_cb cb, void *priv);
	int (*unregister)(void *ipc_priv);
	int (*reset)(void *ipc_priv);
	void (*dump)(void *ipc_priv);
};

struct audio_ipc_drv_priv {
	enum adsp_source_type source_id;
	u32 ipc_id;
	enum audio_ipc_type ipc_type;
	struct xr_audio_ipc_ops *ops;
	struct aud_mbx_drv_priv *mbx_drv;
};

struct audio_ipc_priv {
	struct audio_ipc_dev *ipc_dev;

	struct recv_data recv_d[AUD_IPC_TYPE_MAX];

	/* ipc dump info */
	unsigned int ipc_send_cnt[AUD_IPC_TYPE_MAX];

	/* high priority thread to process peri ipc msg */
	struct task_struct *dsp2ap_msg_thrd;
	struct completion k_dsp2ap_signal;
};

struct audio_ipc_dev {
	struct device *dev;

	u32 ipc_chan_num;
	u32 aon_ipc_chan;
	u32 peri_ipc_chan;
	u32 peri_virt_ipc_chan;
};

struct audio_ipc_drv_priv *xr_audio_ipc_drv_get(unsigned int source_id);

int xr_audio_ipc_data_send(unsigned int source_id, unsigned int *msg,
			unsigned int len);
void xr_audio_ipc_register(unsigned int source_id, recv_msg_cb cb, void *priv);
void xr_audio_ipc_unregister(unsigned int source_id);

#endif

