// SPDX-License-Identifier: GPL-2.0-only
/*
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

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/idr.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <linux/idr.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/workqueue.h>
#include <linux/list.h>
#include <linux/version.h>

#include "xr-acore.h"
#include "xr-audio-ipc.h"

#include <soc/xring/ipc/xr_rproc.h>
#include <soc/xring/ipc/xr_ipc_test.h>

struct audio_ipc_priv audio_ipc_p;
static struct audio_callback_t audio_ipc_cb[MAX_SOURCE_TYPE_MSG];

//cpus is cpu number,audioCpuSet is open for 2~9
static int audioCpuSet = 1020;
static int cpus = 10;

static int xr_audio_peri_ipc_recv_workqueue(void *work)
{
	struct aud_mbx_drv_priv *mbx_drv = aud_mbx_drv_get(AUD_MBX_ID_1);
	struct xring_aud_msg aud_msg = {0};
	uint8_t source = 0;

	do {
		int ret = 0;

		if (wait_for_completion_interruptible(&audio_ipc_p.k_dsp2ap_signal) != 0)
			continue;

		reinit_completion(&audio_ipc_p.k_dsp2ap_signal);

		if (kthread_should_stop()) {
			AUD_LOG_INFO(AUD_COMM, "exit");
			break;
		}

		/* get message info */
		while (mbx_drv->ops->msg_get((void *)mbx_drv, (void *)&aud_msg) >= 0) {
			if ((aud_msg.header.func_id != ADSP_AUD_CTRL_WRITE) &&
				(aud_msg.header.func_id != ADSP_AUD_CTRL_READ)) {
				AUD_LOG_DBG(AUD_COMM, "scene_id = %d,ins_id = %d,cmd_id = %d,func_id = %d,source = %d",
					aud_msg.header.scene_id, aud_msg.header.ins_id,
					aud_msg.header.cmd_id, aud_msg.header.func_id,
					aud_msg.header.msg_source);
#ifdef ATRACE_MACRO
				AUD_TRACE("msg sid(%d) ins id(%d) cmd id(%d) fun id(%d) rsp",
					aud_msg.header.scene_id, aud_msg.header.ins_id,
					aud_msg.header.cmd_id, aud_msg.header.func_id);
#endif
			}

			if (aud_msg.header.msg_source >= MAX_SOURCE_TYPE_MSG) {
				AUD_LOG_DBG(AUD_COMM, "source(%d) data(%d)",
					aud_msg.header.msg_source, aud_msg.data[0]);
				aud_msg.header.msg_source = AP_AUDIO_MSG;
			}

			source = aud_msg.header.msg_source;
			if (audio_ipc_cb[source].callback)
				audio_ipc_cb[source].callback(&aud_msg, aud_msg.header.len,
					audio_ipc_cb[source].priv);

#ifdef ATRACE_MACRO
			if ((aud_msg.header.func_id != ADSP_AUD_CTRL_WRITE) &&
				(aud_msg.header.func_id != ADSP_AUD_CTRL_READ))
				AUD_TRACE("msg sid(%d) ins id(%d) cmd id(%d) fun id(%d) rsp end",
					aud_msg.header.scene_id, aud_msg.header.ins_id,
					aud_msg.header.cmd_id, aud_msg.header.func_id);
#endif

			/* dump mailbox message info when processing more than
			 * ten messages in one scheduling.
			 */
			if (++ret >= DSP_AP_MBX_BLK_NUM) {
				AUD_LOG_INFO(AUD_COMM, "Dump message start.");
				mbx_drv->ops->msg_dump((void *)mbx_drv);
				AUD_LOG_INFO(AUD_COMM, "Dump message complete.");
				break;
			}
		}
	} while (1);

	return 0;
}

static void xr_audio_peri_virt_ipc_recv_workqueue(struct work_struct *work)
{
	struct aud_mbx_drv_priv *mbx_drv = aud_mbx_drv_get(AUD_MBX_ID_3);
	struct xring_aud_msg aud_msg = {0};
	uint8_t source = 0;
	int ret = 0;

	/* get message info */
	while (mbx_drv->ops->msg_get((void *)mbx_drv, (void *)&aud_msg) >= 0) {
		AUD_LOG_DBG(AUD_COMM, "scene_id = %d,ins_id = %d,cmd_id = %d,func_id = %d,source = %d",
			aud_msg.header.scene_id, aud_msg.header.ins_id,
			aud_msg.header.cmd_id, aud_msg.header.func_id,
			aud_msg.header.msg_source);

		if (aud_msg.header.msg_source >= MAX_SOURCE_TYPE_MSG) {
			AUD_LOG_DBG(AUD_COMM, "source(%d) data(%d)",
				aud_msg.header.msg_source, aud_msg.data[0]);
			aud_msg.header.msg_source = AP_AUDIO_MSG;
		}

		source = aud_msg.header.msg_source;
		if (audio_ipc_cb[source].callback)
			audio_ipc_cb[source].callback(&aud_msg, aud_msg.header.len,
				audio_ipc_cb[source].priv);

		/* dump mailbox message info when processing more than
		 * ten messages in one scheduling.
		 */
		if (++ret >= DSP_AP_MBX_BLK_NUM) {
			AUD_LOG_INFO(AUD_COMM, "Dump message start.");
			mbx_drv->ops->msg_dump((void *)mbx_drv);
			AUD_LOG_INFO(AUD_COMM, "Dump message complete.");
			break;
		}
	}
}

static void xr_audio_aon_ipc_recv_workqueue(struct work_struct *work)
{
	struct aud_mbx_drv_priv *mbx_drv = aud_mbx_drv_get(AUD_MBX_ID_2);
	struct xring_aud_msg aud_msg = {0};
	uint8_t source = 0;
	int ret = 0;

	if (mbx_drv->ops) {
		/* get message info */
		while (mbx_drv->ops->msg_get((void *)mbx_drv, (void *)&aud_msg) >= 0) {
			if ((aud_msg.header.func_id != ADSP_DEBUG_CTRL_DSP_LOG_TELL_AP) &&
				(aud_msg.header.func_id != ADSP_DEBUG_CTRL_PCM_DUMP_TELL_AP))
				AUD_LOG_DBG(AUD_COMM, "scene_id = %d,ins_id = %d,cmd_id = %d,func_id = %d,source = %d",
					aud_msg.header.scene_id, aud_msg.header.ins_id,
					aud_msg.header.cmd_id, aud_msg.header.func_id,
					aud_msg.header.msg_source);

			if (aud_msg.header.msg_source >= MAX_SOURCE_TYPE_MSG) {
				AUD_LOG_DBG(AUD_COMM, "source(%d) data(%d)",
					aud_msg.header.msg_source, aud_msg.data[0]);
				aud_msg.header.msg_source = AP_AUDIO_MSG;
			}

			source = aud_msg.header.msg_source;
			if (audio_ipc_cb[source].callback)
				audio_ipc_cb[source].callback(&aud_msg, aud_msg.header.len,
					audio_ipc_cb[source].priv);

			/* dump mailbox message info when processing more than
			 * ten messages in one scheduling.
			 */
			if (++ret >= DSP_AP_MBX_BLK_NUM) {
				AUD_LOG_INFO(AUD_COMM, "Dump message start.");
				mbx_drv->ops->msg_dump((void *)mbx_drv);
				AUD_LOG_INFO(AUD_COMM, "Dump message complete.");
				break;
			}
		}
	} else {
		struct xring_aud_msg *aud_msg = &audio_ipc_p.recv_d[AON_1].msg;
		void *priv = NULL;

		AUD_LOG_DBG(AUD_COMM, "scene_id = %d,ins_id = %d,cmd_id = %d,func_id = %d,len = %d",
					aud_msg->header.scene_id, aud_msg->header.ins_id,
					aud_msg->header.cmd_id, aud_msg->header.func_id,
					aud_msg->header.len);

		source = aud_msg->header.msg_source;
		priv = audio_ipc_cb[source].priv;
		if (audio_ipc_cb[source].callback)
			audio_ipc_cb[source].callback(aud_msg, aud_msg->header.len, priv);
	}
}

static void xr_audio_peri_ipc_recv_callback(void *rx_buff, void *arg)
{
	complete(&audio_ipc_p.k_dsp2ap_signal);
}

static void xr_audio_aon_ipc_recv_callback(void *rx_buff, void *data)
{
	queue_work(system_highpri_wq, &audio_ipc_p.recv_d[AON_1].work);
}

static void xr_audio_peri_virt_ipc_recv_callback(void *rx_buff, void *arg)
{
	schedule_work(&audio_ipc_p.recv_d[PERI_VIRT].work);
}

static void xr_audio_dump_ipc(void *ipc_priv)
{
	AUD_LOG_INFO(AUD_COMM, "dump audio ipc start!!!");
	/* dump peri ipc */
	AUD_LOG_INFO(AUD_COMM, "audio peri ipc send cnt:%d",
		audio_ipc_p.ipc_send_cnt[PERI_1]);
	xr_rproc_dump_async_cnt(audio_ipc_p.ipc_dev->peri_ipc_chan);
	/* dump aon ipc */
	AUD_LOG_INFO(AUD_COMM, "audio aon ipc send cnt:%d",
		audio_ipc_p.ipc_send_cnt[AON_1]);
	xr_rproc_dump_async_cnt(audio_ipc_p.ipc_dev->aon_ipc_chan);

	if (audio_ipc_p.ipc_dev->peri_virt_ipc_chan) {
		/* dump peri virt ipc */
		AUD_LOG_INFO(AUD_COMM, "audio peri virt ipc send cnt:%d",
			audio_ipc_p.ipc_send_cnt[PERI_VIRT]);
		xr_rproc_dump_async_cnt(audio_ipc_p.ipc_dev->peri_virt_ipc_chan);
	}

	AUD_LOG_INFO(AUD_COMM, "dump audio ipc end!!!");
}

static int xr_audio_reset_ipc_fifo(void *ipc_priv)
{
	int i, ret = 0;

	AUD_LOG_INFO(AUD_COMM, "reset audio ipc start!!!");
	for (i = 0; i < AUD_IPC_TYPE_MAX; i++)
		audio_ipc_p.ipc_send_cnt[i] = 0;

	/* reset peri ipc */
	ret = xr_rproc_async_fifo_reset(audio_ipc_p.ipc_dev->peri_ipc_chan);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "reset peri ipc fail.");
		return ret;
	}
	/* reset aon ipc */
	ret = xr_rproc_async_fifo_reset(audio_ipc_p.ipc_dev->aon_ipc_chan);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "reset aon ipc fail.");
		return ret;
	}

	if (audio_ipc_p.ipc_dev->peri_virt_ipc_chan) {
		/* dump peri virt ipc */
		ret = xr_rproc_async_fifo_reset(audio_ipc_p.ipc_dev->peri_virt_ipc_chan);
		if (ret) {
			AUD_LOG_ERR(AUD_COMM, "reset peri virt ipc fail.");
			return ret;
		}
	}

	AUD_LOG_INFO(AUD_COMM, "reset audio ipc end!!!");
	return ret;
}

static int xr_audio_ipc_send_async(void *ipc_priv,
	unsigned int *msg, unsigned int len)
{
	struct audio_ipc_drv_priv *ipc_p = (struct audio_ipc_drv_priv *)ipc_priv;
	struct xring_aud_msg *aud_msg = (struct xring_aud_msg *)msg;
	int ret = 0;
	int ipc_len = 0;
	int count = 0;

	if ((!ipc_priv) || (!msg) || (len > sizeof(struct xring_aud_msg))) {
		AUD_LOG_ERR(AUD_COMM, "invalid parameters");
		return -EINVAL;
	}

	if (ipc_p->source_id >= MAX_SOURCE_TYPE_MSG) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc parameters");
		return -EINVAL;
	}

	AUD_LOG_DBG(AUD_COMM, "scene_id = %d,ins_id = %d,cmd_id = %d,func_id = %d,len = %d",
						aud_msg->header.scene_id, aud_msg->header.ins_id,
						aud_msg->header.cmd_id, aud_msg->header.func_id,
						aud_msg->header.len);

	/* put message to mailbox message queue */
	AUD_LOG_DBG(AUD_COMM, "get mbx drv.");
	if (!ipc_p->mbx_drv) {
		AUD_LOG_ERR(AUD_COMM, "invalid mbx drv");
		return -EINVAL;
	}
	ret = ipc_p->mbx_drv->ops->msg_put((void *)ipc_p->mbx_drv, (void *)msg, len);
	if (ret < 0) {
		//xr_rproc_send_async(ADSP_IPC_ID, msg, ipc_len, cb, arg);
		AUD_LOG_ERR(AUD_COMM, "put message(0x%x) failure",
			*(uint32_t *)msg);
		/* trigger adsp reset */
		AUD_LOG_INFO(AUD_COMM, "Dump message start.");
		ipc_p->mbx_drv->ops->msg_dump((void *)ipc_p->mbx_drv);
		AUD_LOG_INFO(AUD_COMM, "Dump message complete.");
		/* dump ipc send count*/
		xr_audio_dump_ipc(ipc_p);
		/* 34: ap find adsp assert */
		adsp_send_debug_intr_reset();
	} else {
		ipc_len = (len <= CONFIG_IPC_MSG_DATA_LEN)?len:CONFIG_IPC_MSG_DATA_LEN;
		if (ipc_p->source_id == AP_AUDIO_TO_DSP1)
			ret = xr_rproc_send_async_with_core_id(ipc_p->ipc_id, msg, ipc_len,
				NULL, NULL, CORE_1);
		else
			ret = xr_rproc_send_async(ipc_p->ipc_id, msg, ipc_len,
				NULL, NULL);

		if (ret)
			AUD_LOG_ERR(AUD_COMM, "send failed, count(%d), err(%d)",
				ret, count);
		audio_ipc_p.ipc_send_cnt[ipc_p->ipc_type]++;
	}

	return ret;
}

static int xr_audio_ipc_recv_register(void *ipc_priv,
	recv_msg_cb cb, void *priv)
{
	struct audio_ipc_drv_priv *ipc_p = (struct audio_ipc_drv_priv *)ipc_priv;

	if ((!ipc_priv) || (!cb)) {
		AUD_LOG_ERR(AUD_COMM, "invalid parameters");
		return -EINVAL;
	}

	if (ipc_p->source_id >= MAX_SOURCE_TYPE_MSG) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc parameters");
		return -EINVAL;
	}

	/* register audio ipc cb */
	audio_ipc_cb[ipc_p->source_id].callback = cb;
	audio_ipc_cb[ipc_p->source_id].priv = priv;

	return 0;
}

static int xr_audio_ipc_recv_unregister(void *ipc_priv)
{
	struct audio_ipc_drv_priv *ipc_p = (struct audio_ipc_drv_priv *)ipc_priv;

	if (!ipc_priv) {
		AUD_LOG_ERR(AUD_COMM, "invalid parameters");
		return -EINVAL;
	}

	if (ipc_p->source_id >= MAX_SOURCE_TYPE_MSG) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc parameters");
		return -EINVAL;
	}

	/* unregister audio ipc cb */
	audio_ipc_cb[ipc_p->source_id].callback = NULL;
	audio_ipc_cb[ipc_p->source_id].priv = NULL;

	return 0;
}

struct xr_audio_ipc_ops audio_ipc_ops = {
	.send = xr_audio_ipc_send_async,
	.register_cb = xr_audio_ipc_recv_register,
	.unregister = xr_audio_ipc_recv_unregister,
	.dump = xr_audio_dump_ipc,
	.reset = xr_audio_reset_ipc_fifo,
};

static struct audio_ipc_drv_priv audio_ipc_table[] = {
	{
		.source_id = AP_AUDIO_MSG,
		.ops = &audio_ipc_ops,
	},
	{
		.source_id = AP_USB_MSG,
		.ops = &audio_ipc_ops,
	},
	{
		.source_id = AP_AUDIO_TOOL,
		.ops = &audio_ipc_ops,
	},
	{
		.source_id = AP_AUDIO_TO_DSP1,
		.ops = &audio_ipc_ops,
	},
	{
		.source_id = AP_ETH_MSG,
		.ops = &audio_ipc_ops,
	},
};

struct audio_ipc_drv_priv *xr_audio_ipc_drv_get(unsigned int source_id)
{
	struct audio_ipc_drv_priv *ipc_drv_p = NULL;
	int table_size, i;

	table_size = sizeof(audio_ipc_table) / sizeof(struct audio_ipc_drv_priv);
	for (i = 0; i < table_size; i++) {
		if (source_id == audio_ipc_table[i].source_id) {
			ipc_drv_p = &audio_ipc_table[i];
			break;
		}
	}

	return ipc_drv_p;
}
EXPORT_SYMBOL(xr_audio_ipc_drv_get);

int xr_audio_ipc_data_send(unsigned int source_id, unsigned int *msg,
			unsigned int len)
{
	struct audio_ipc_drv_priv *ipc_drv = xr_audio_ipc_drv_get(source_id);

	if (!ipc_drv || !ipc_drv->ops) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver! source_id=%d", source_id);
		return -EINVAL;
	};

	return ipc_drv->ops->send(ipc_drv, (unsigned int *)msg, len);
}
EXPORT_SYMBOL(xr_audio_ipc_data_send);

void xr_audio_ipc_register(unsigned int source_id, recv_msg_cb cb, void *priv)
{
	struct audio_ipc_drv_priv *ipc_drv = xr_audio_ipc_drv_get(source_id);

	if (!ipc_drv || !ipc_drv->ops) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver! source_id=%d", source_id);
		return;
	};

	ipc_drv->ops->register_cb(ipc_drv, cb, priv);
}
EXPORT_SYMBOL(xr_audio_ipc_register);

void xr_audio_ipc_unregister(unsigned int source_id)
{
	struct audio_ipc_drv_priv *ipc_drv = xr_audio_ipc_drv_get(source_id);

	if (!ipc_drv || !ipc_drv->ops) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver! source_id=%d", source_id);
		return;
	};

	ipc_drv->ops->unregister(ipc_drv);
}
EXPORT_SYMBOL(xr_audio_ipc_unregister);

static void audio_ipc_table_init(struct audio_ipc_dev *dev)
{
	/* fill ipc chan info */
	audio_ipc_table[AP_AUDIO_MSG].ipc_id = dev->peri_ipc_chan;
	audio_ipc_table[AP_USB_MSG].ipc_id = dev->peri_ipc_chan;
	audio_ipc_table[AP_AUDIO_TOOL].ipc_id = dev->peri_ipc_chan;
	if (dev->ipc_chan_num == IPC_V2_CHANNEL_NUM) {
		audio_ipc_table[AP_AUDIO_TO_DSP1].ipc_id = dev->peri_virt_ipc_chan;
		audio_ipc_table[AP_ETH_MSG].ipc_id = dev->peri_ipc_chan;
	}

	/* fill mbx driver info */
	audio_ipc_table[AP_AUDIO_MSG].mbx_drv  = aud_mbx_drv_get(AUD_MBX_ID_1);
	audio_ipc_table[AP_USB_MSG].mbx_drv  = aud_mbx_drv_get(AUD_MBX_ID_1);
	audio_ipc_table[AP_AUDIO_TOOL].mbx_drv  = aud_mbx_drv_get(AUD_MBX_ID_1);
	if (dev->ipc_chan_num == IPC_V2_CHANNEL_NUM) {
		audio_ipc_table[AP_AUDIO_TO_DSP1].mbx_drv = aud_mbx_drv_get(AUD_MBX_ID_3);
		audio_ipc_table[AP_ETH_MSG].mbx_drv  = aud_mbx_drv_get(AUD_MBX_ID_1);
	}

	AUD_LOG_INFO(AUD_COMM, "end");
}

static int xr_audio_ipc_drv_init(struct audio_ipc_dev *dev)
{
	int ret, i;
	struct sched_param param = {.sched_priority = 1};
	struct cpumask cpu_mask;

	audio_ipc_p.ipc_dev = dev;

	INIT_WORK(&audio_ipc_p.recv_d[AON_1].work,
		xr_audio_aon_ipc_recv_workqueue);

	/* creat high priority to process peri ipc msg */
	{
		/* init wait complete signal */
		init_completion(&audio_ipc_p.k_dsp2ap_signal);

		//create dsp2ap message work thread
		audio_ipc_p.dsp2ap_msg_thrd = kthread_run(xr_audio_peri_ipc_recv_workqueue,
			NULL, "dsp2ap_msg_thrd");
		if (IS_ERR(audio_ipc_p.dsp2ap_msg_thrd)) {
			int err = PTR_ERR(audio_ipc_p.dsp2ap_msg_thrd);
			AUD_LOG_ERR(AUD_COMM, "create dsp2ap message thread failed:%d.", err);
		} else {
			//bind cpu
			cpumask_clear(&cpu_mask);
			for (i = 0; i < cpus; i++) {
				if ((1 << i) & audioCpuSet)
					cpumask_set_cpu(i, &cpu_mask);
			}
			//cpumask_or(&cpu_mask, cpumask_of(2), cpumask_of(3));
			set_cpus_allowed_ptr(audio_ipc_p.dsp2ap_msg_thrd, &cpu_mask);

			//set prio
			WARN_ON_ONCE(sched_setscheduler_nocheck(audio_ipc_p.dsp2ap_msg_thrd,
				SCHED_FIFO, &param));
		}
	}

	ret = xr_rproc_fast_ack_recv_register(dev->peri_ipc_chan,
		xr_audio_peri_ipc_recv_callback, NULL);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "AUDIO_PERI_IPC register failed");
		return ret;
	}

	ret = xr_rproc_fast_ack_recv_register(dev->aon_ipc_chan,
		xr_audio_aon_ipc_recv_callback, NULL);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "AUDIO_AON_IPC register failed");
		return ret;
	}

	if (dev->ipc_chan_num == IPC_V2_CHANNEL_NUM) {
		INIT_WORK(&audio_ipc_p.recv_d[PERI_VIRT].work,
			xr_audio_peri_virt_ipc_recv_workqueue);

		ret = xr_rproc_fast_ack_recv_register(dev->peri_virt_ipc_chan,
			xr_audio_peri_virt_ipc_recv_callback, NULL);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "AUDIO_PERI_VIRT_IPC register failed");
			return ret;
		}
	}

	AUD_LOG_INFO(AUD_COMM, "register ipc end");

	return 0;
}

static void xr_audio_ipc_drv_exit(struct audio_ipc_dev *dev)
{
	xr_rproc_fast_ack_recv_unregister(dev->peri_ipc_chan);

	xr_rproc_fast_ack_recv_unregister(dev->aon_ipc_chan);
	if (dev->ipc_chan_num == IPC_V2_CHANNEL_NUM)
		xr_rproc_fast_ack_recv_unregister(dev->peri_virt_ipc_chan);

	// stop workqueue thread
	kthread_stop(audio_ipc_p.dsp2ap_msg_thrd);
	complete(&audio_ipc_p.k_dsp2ap_signal);
	AUD_LOG_INFO(AUD_COMM, "unregister ipc end");
}

static int xr_audio_ipc_probe(struct platform_device *pdev)
{
	struct audio_ipc_dev *ipc_dev;
	int ret, i;

	ipc_dev = devm_kzalloc(&pdev->dev, sizeof(struct audio_ipc_dev), GFP_KERNEL);
	if (!ipc_dev)
		return -ENOMEM;

	ipc_dev->dev = &pdev->dev;
	platform_set_drvdata(pdev, ipc_dev);

	ret = of_property_read_u32(pdev->dev.of_node, "channel-num",
				&ipc_dev->ipc_chan_num);
	if (ret)
		AUD_LOG_INFO(AUD_COMM, "missing ipc channel num:%d", ipc_dev->ipc_chan_num);


	ret = of_property_read_u32(pdev->dev.of_node, "aon-chan-id",
				&ipc_dev->aon_ipc_chan);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "missing aon ipc chan:%d", ipc_dev->aon_ipc_chan);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "peri-chan-id",
				&ipc_dev->peri_ipc_chan);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "missing peri ipc chan:%d", ipc_dev->peri_ipc_chan);
		return -EINVAL;
	}

	if (ipc_dev->ipc_chan_num == IPC_V2_CHANNEL_NUM) {
		AUD_LOG_DBG(AUD_COMM, "ipc version2, add peri virt channel.");
		ret = of_property_read_u32(pdev->dev.of_node, "peri-virt-chan-id",
				&ipc_dev->peri_virt_ipc_chan);
		if (ret) {
			AUD_LOG_ERR(AUD_COMM, "missing peri virt ipc chan:%d",
				ipc_dev->peri_virt_ipc_chan);
			return -EINVAL;
		}
	}

	ret = xr_audio_ipc_drv_init(ipc_dev);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "ipc register failed");
		return ret;
	}

	for (i = 0; i < MAX_SOURCE_TYPE_MSG; i++) {
		audio_ipc_cb[i].callback = NULL;
		audio_ipc_cb[i].priv = NULL;
		audio_ipc_cb[i].async_cb = NULL;
	}

	audio_ipc_table_init(ipc_dev);

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_ipc_remove(struct platform_device *pdev)
{
	struct audio_ipc_dev *ipc_dev = platform_get_drvdata(pdev);

	xr_audio_ipc_drv_exit(ipc_dev);
	AUD_LOG_INFO(AUD_COMM, "end");
}
#else
static int xr_audio_ipc_remove(struct platform_device *pdev)
{
	struct audio_ipc_dev *ipc_dev = platform_get_drvdata(pdev);

	xr_audio_ipc_drv_exit(ipc_dev);
	AUD_LOG_INFO(AUD_COMM, "end");
	return 0;
}
#endif

static const struct of_device_id xr_audio_ipc_dt_match[] = {
	{ .compatible = "xring,audio-ipc-drv", },
	{},
};

static struct platform_driver xr_audio_ipc_driver = {
	.driver = {
		.name = "xr-audio-ipc",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_ipc_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_audio_ipc_probe,
	.remove = xr_audio_ipc_remove,
};

int xr_audio_ipc_init(void)
{
	return platform_driver_register(&xr_audio_ipc_driver);
}

void xr_audio_ipc_exit(void)
{
	platform_driver_unregister(&xr_audio_ipc_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO COMMON IPC");
MODULE_LICENSE("Dual BSD/GPL");
