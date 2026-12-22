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

#include <linux/init.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/gfp.h>
#include <linux/delay.h>
#include <linux/wait.h>
#include <linux/jiffies.h>
#include <linux/uaccess.h>
#include <linux/vmalloc.h>

#include "xr-audio-tool-user.h"
#include "xr-audio-tool-core.h"
#include "xr-audio-cma.h"
#include "xr-audio-memory.h"
#include "adsp_ssr_driver.h"
#include "xr-acore-utils.h"
#include "xr-dai-be.h"
#include "xr-acore-config.h"

#include "xr-audio-log.h"
#include "audio-trace.h"
#include "xr-audio-calibration.h"

#define LOG_UART_MASK       (1 << (LOG_UART - 1))
#define LOG_USB_P_MASK      (1 << (LOG_USB_P - 1))
#define LOG_USB_C_MASK      (1 << (LOG_USB_C - 1))

struct audio_tool_pdata tool_pdata_g;
struct dump_blk dump_blk_g;

/************************************************************************
 * function: xr_audio_tool_pdata_get
 * description: get audio tool globle pdata
 * parameter:
 *		struct audio_tool_pdata *
 * return:
 *		struct audio_tool_pdata *
 ************************************************************************/
struct audio_tool_pdata *xr_audio_tool_pdata_get(void)
{
	struct audio_tool_pdata *pdata;

	pdata = &tool_pdata_g;
	return pdata;
}

void xr_audio_tool_del_dump_by_type(uint16_t packet_type)
{
	struct dump_data_list_node *data_node = NULL;
	struct dump_data_list_node *data_node_tmp = NULL;
	struct audio_tool_pdata *pdata;
	struct packetheader *packetheader_t;

	pdata = xr_audio_tool_pdata_get();

	if (list_empty(&pdata->dump_data_list))
		return;

	list_for_each_entry_safe(data_node, data_node_tmp, &pdata->dump_data_list, data_list) {

		if (data_node) {
			packetheader_t = (struct packetheader *)data_node->p_buf.vir_addr;
			AUD_LOG_DBG(AUD_COMM, "packet_type:%d", packetheader_t->packet_type);
			if (packetheader_t->packet_type == packet_type) {
				AUD_LOG_DBG(AUD_COMM, "packet_type:%d delete from list", packet_type);

				if (packetheader_t->packet_type != DSP_DUMP_PCM)
					vfree(data_node->p_buf.vir_addr);

				list_del(&data_node->data_list);
				/* free data node resource */
				kfree(data_node);
			}
		} else
			break;
	}
}

/************************************************************************
 * function: xr_audio_tool_dump_read
 * description: put empty block buffer to dump data list.
 * parameter:
 *		buf : user buf
 *		len : len
 * return:
 *		size : success
 *		other : failure
 ************************************************************************/
int xr_audio_tool_dump_read(char __user *buf, size_t len)
{
	struct dump_data_list_node *data_node = NULL;
	struct packetheader *packetheader_t;
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	int size, ret = 0;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif

	if (!buf) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user buf.");
		return -EFAULT;
	}

	mutex_lock(&pdata->dump_list_lock);
	if (list_empty(&pdata->dump_data_list)) {
		mutex_unlock(&pdata->dump_list_lock);
		return -1;
	}

	/* get data node */
	data_node = list_first_entry(&pdata->dump_data_list,
			struct dump_data_list_node, data_list);
	if (data_node) {

		packetheader_t = (struct packetheader *)data_node->p_buf.vir_addr;
		AUD_LOG_DBG(AUD_COMM, "flag:%d,packet_type:%d,packet_len:%d,packet_wr_num:%d,packet_send_num:%d.core_id:%d",
			packetheader_t->flag, packetheader_t->packet_type, packetheader_t->packet_len,
			packetheader_t->packet_wr_num, packetheader_t->packet_send_num, packetheader_t->core_id);

		AUD_LOG_DBG(AUD_COMM, "vaddr:0x%llx, len:%u", (uint64_t)data_node->p_buf.vir_addr,
			data_node->p_buf.size);

		size = packetheader_t->packet_len;
		/* Dump data is read in blocks, and the size read by the user must be larger than the block.*/
		if (len < size) {
			AUD_LOG_ERR(AUD_COMM, "Invalid user buf.");
			mutex_unlock(&pdata->dump_list_lock);
			return -EFAULT;
		}

		if (packetheader_t->packet_type == DSP_DUMP_PCM) {
			struct packetheader pcm_packetheader;

			memset(&pcm_packetheader, 0, sizeof(struct packetheader));
			pcm_packetheader.packet_type = DSP_DUMP_PCM;
			pcm_packetheader.packet_len = size;
			pcm_packetheader.core_id = packetheader_t->core_id;
			pcm_packetheader.packet_send_num = packetheader_t->packet_send_num;

			if (pdata->pcm_blk_info[0].phy_addr != 0)
				ret = copy_to_user(buf, &pcm_packetheader, sizeof(struct packetheader));
			else {
				ret = 0;
				size = 0;
			}
		} else {
			size = min_t(uint32_t, size, data_node->p_buf.size);
			ret = copy_to_user(buf, data_node->p_buf.vir_addr, size);
		}

		if (ret) {
			AUD_LOG_DBG(AUD_COMM, "copy data to user fail.");
			mutex_unlock(&pdata->dump_list_lock);
			return -1;
		}

		if (packetheader_t->packet_type != DSP_DUMP_PCM)
			vfree(data_node->p_buf.vir_addr);

		list_del(&data_node->data_list);
		AUD_LOG_DBG(AUD_COMM, "free node(0x%llx)", (uint64_t)data_node);


		/* free data node resource */
		kfree(data_node);

		mutex_unlock(&pdata->dump_list_lock);

#ifdef ATRACE_MACRO
		AUD_TRACE("exit.");
#endif

		return size;
	}
	mutex_unlock(&pdata->dump_list_lock);
	return -1;
}


/************************************************************************
 * function: xr_audio_tool_dump_copy_put
 * description: put empty block buffer to dump data list.
 * parameter:
 *		p_buf : dump buffer info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
void xr_audio_tool_dump_copy_put(struct dump_blk p_buf)
{
	struct dump_data_list_node *data_node = NULL;
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif
	data_node = kzalloc(sizeof(struct dump_data_list_node), GFP_KERNEL);
	if (!data_node) {
		AUD_LOG_ERR(AUD_COMM, "alloc dump data node failure.");
		return;
	}

	/* fill dump data node info */
	data_node->p_buf.vir_addr = p_buf.vir_addr;
	data_node->p_buf.phy_addr = p_buf.phy_addr;
	data_node->p_buf.size = p_buf.size;
	data_node->p_buf.count = p_buf.count;

	/* add data node to tail of list */
	mutex_lock(&pdata->dump_list_lock);
	list_add_tail(&data_node->data_list, &pdata->dump_data_list);
	mutex_unlock(&pdata->dump_list_lock);

	if (drvdata->async_queue)
		// Use real-time signal (queued, never coalesced):
		kill_fasync(&drvdata->async_queue, SIGRTMIN + 1, POLL_IN);

#ifdef ATRACE_MACRO
	AUD_TRACE("exit.");
#endif
}

/************************************************************************
 * function: xr_audio_tool_message_send
 * description: send message to ipc.
 * parameter:
 *		msg : message content
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_message_send(struct xring_aud_msg *msg)
{
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();
	int ret = 0;

	AUD_LOG_DBG_LIM(AUD_COMM, "scene(0x%x) ins(0x%x) cmd(0x%x) func(0x%x) ",
		msg->header.scene_id, msg->header.ins_id,
		msg->header.cmd_id, msg->header.func_id);

	mutex_lock(&drvdata->power_lock);

	AUD_LOG_DBG(AUD_COMM, "poweron_cnt:%d", drvdata->poweron_cnt);
	if (drvdata->poweron_cnt == 0 && xr_adsp_vote_register(AUDIO_TOOL_CONN_SESS) < 0) {
		mutex_unlock(&drvdata->power_lock);
		AUD_LOG_ERR(AUD_COMM, "audio tool poweron err");
		return -1;
	}

	drvdata->poweron_cnt++;
	mutex_unlock(&drvdata->power_lock);

	msg->header.msg_source = AP_AUDIO_TOOL;
	ret = drvdata->tool_ipc->ops->send(drvdata->tool_ipc, (unsigned int *)msg,
		msg->header.len);

	return ret;
}

/************************************************************************
 * function: xr_audio_tool_set_log_param
 * description: set dsp log dump param
 * parameter:
 *		tool_type	: log dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_set_log_param(int32_t tool_type,
	size_t data_size, void *data)
{
	struct xring_aud_msg log_dump_info_msg = {0};
	struct dsp_log_dump_param_info *dsp_log_info = NULL;
	struct audio_tool_pdata *pdata;
	int ret = 0, core_id = 0;
	struct dsp_log_dump_param_info *tmp_pdata_log_param = NULL;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	pdata = xr_audio_tool_pdata_get();

	/* fill message */
	log_dump_info_msg.header.scene_id = ADSP_SCENE_NONE;
	log_dump_info_msg.header.ins_id = 0;
	log_dump_info_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	log_dump_info_msg.header.func_id = ADSP_DEBUG_CTRL_DSP_LOG;
	log_dump_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dsp_log_dump_param_info);
	log_dump_info_msg.header.result = 0;

	/* update log info */
	dsp_log_info = (struct dsp_log_dump_param_info *)&log_dump_info_msg.data[0];

	if (data_size != sizeof(struct dsp_log_dump_param_user)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	if (copy_from_user(&dsp_log_info->param, (struct dsp_log_dump_param_user *)data,
			data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EFAULT;
	}

	if ((dsp_log_info->param.core_id >= ADSP_CORE_CNT) ||
		(dsp_log_info->param.log_level > DSP_LOG_LEVEL_MAX) ||
		(dsp_log_info->param.log_port > DSP_LOG_PORT_MAX)) {
		AUD_LOG_ERR(AUD_COMM, "invalid params.");
		return -EFAULT;
	}

	core_id = dsp_log_info->param.core_id;
	tmp_pdata_log_param = &pdata->log_param[core_id];
	if ((dsp_log_info->param.core_id == tmp_pdata_log_param->param.core_id) &&
		(dsp_log_info->param.log_level == tmp_pdata_log_param->param.log_level) &&
		(dsp_log_info->param.log_port == tmp_pdata_log_param->param.log_port)) {
		AUD_LOG_INFO(AUD_COMM, "same params.");
		return 0;
	}

	if (pdata->log_blk_info[0].size == 0) {
		pdata->log_blk_info[0].vir_addr = xr_audio_memory_alloc(LOG_DUMP_MEM, NULL,
			(uint32_t *)&pdata->log_blk_info[0].phy_addr, DSP_LOG_DUMP_MEM_SIZE * ADSP_CORE_CNT);
		pdata->log_blk_info[0].size = DSP_LOG_DUMP_MEM_SIZE;

		for (int i = 1; i < ADSP_CORE_CNT; i++) {
			pdata->log_blk_info[i].size = DSP_LOG_DUMP_MEM_SIZE;
			pdata->log_blk_info[i].vir_addr = pdata->log_blk_info[0].vir_addr + i * DSP_LOG_DUMP_MEM_SIZE;
			pdata->log_blk_info[i].phy_addr = pdata->log_blk_info[0].phy_addr + i * DSP_LOG_DUMP_MEM_SIZE;
		}
	}

	dsp_log_info->blk_size = DSP_LOG_DUMP_BLK_SIZE;
	dsp_log_info->blk_num = DSP_LOG_DUMP_BLK_NUM;
	dsp_log_info->phy_addr = pdata->log_blk_info[core_id].phy_addr;

	if (dsp_log_info->param.log_level) {
		mutex_lock(&pdata->dump_list_lock);
		xr_audio_tool_del_dump_by_type(DSP_DUMP_LOG);
		mutex_unlock(&pdata->dump_list_lock);
	}

	AUD_LOG_INFO(AUD_COMM, "level%d,port%d,core_id:%d,phyaddr:0x%llx,viraddr:0x%llx",
		dsp_log_info->param.log_level, dsp_log_info->param.log_port,
		dsp_log_info->param.core_id, (uint64_t)dsp_log_info->phy_addr,
		(uint64_t)pdata->log_blk_info[core_id].vir_addr);

	ret = xr_audio_tool_message_send((struct xring_aud_msg *)&log_dump_info_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
		return ret;
	}

	memcpy(&tmp_pdata_log_param->param, &dsp_log_info->param,
		sizeof(struct dsp_log_dump_param_user));
	mutex_lock(&pdata->log_mem_lock[core_id]);
	pdata->log_blk_info[core_id].count = 0;
	mutex_unlock(&pdata->log_mem_lock[core_id]);

	return ret;
}

/************************************************************************
 * function: xr_audio_tool_set_log_dump
 * description: dsp log dump
 * parameter:
 *		tool_msg	: tool msg
 ************************************************************************/
static void xr_audio_tool_dsp_log_dump(struct xring_aud_msg *tool_msg, int core_id)
{
	struct dump_info *log_info;
	struct dump_blk dump_info = {0};
	int cnt = 0;
	struct packetheader *packetheader_t;
	struct audio_tool_pdata *pdata;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif

	pdata = xr_audio_tool_pdata_get();
	log_info = (struct dump_info *)&tool_msg->data[0];

#ifndef AUDIO_TOOL_DEBUG
	cnt = pdata->log_blk_info[core_id].count;

	dump_info.size = log_info->len;
	dump_info.vir_addr = vmalloc(dump_info.size);
	if (!dump_info.vir_addr) {
		AUD_LOG_ERR(AUD_COMM, "alloc vir addr failure.");
		return;
	}

	mutex_lock(&pdata->log_mem_lock[core_id]);
	memcpy(dump_info.vir_addr, pdata->log_blk_info[core_id].vir_addr + cnt * DSP_LOG_DUMP_BLK_SIZE,
		dump_info.size);
	pdata->log_blk_info[core_id].count++;
	if (pdata->log_blk_info[core_id].count >= DSP_LOG_DUMP_BLK_NUM)
		pdata->log_blk_info[core_id].count = 0;
	mutex_unlock(&pdata->log_mem_lock[core_id]);

	packetheader_t = (struct packetheader *)dump_info.vir_addr;
	AUD_LOG_DBG(AUD_COMM, "packet_send_num:%d,addr:0x%x,packetlen:%d,blk count:%d,infolen:%d.core_id:%d",
		packetheader_t->packet_send_num, log_info->phy_addr,
		packetheader_t->packet_len, pdata->log_blk_info[core_id].count, dump_info.size, core_id);

	xr_audio_tool_dump_copy_put(dump_info);
#ifdef ATRACE_MACRO
	AUD_TRACE("exit.");
#endif
#else
	cnt = pdata->log_blk_info[core_id].count;
	dump_blk_g.vir_addr = pdata->log_blk_info[core_id].vir_addr + cnt * DSP_LOG_DUMP_BLK_SIZE;
	pdata->log_blk_info[core_id].count++;
	if (pdata->log_blk_info[core_id].count >= DSP_LOG_DUMP_BLK_NUM)
		pdata->log_blk_info[core_id].count = 0;

	AUD_LOG_DBG(AUD_COMM, "blk count:%d", pdata->log_blk_info[core_id].count);
	dump_blk_g.size = log_info->len;
	AUD_LOG_DBG(AUD_COMM, "phy_addr:0x%llx, size:%d", (uint64_t)log_info->phy_addr,
		log_info->len);
#endif

}

/************************************************************************
 * function: xr_audio_tool_set_pcm_param
 * description: set dsp pcm dump param
 * parameter:
 *		tool_type	: pcm dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_set_pcm_param(int32_t tool_type,
	size_t data_size, void *data)
{
	struct xring_aud_msg pcm_dump_info_msg = {0};
	struct dsp_pcm_dump_param_info *dsp_pcm_info = NULL;
	struct audio_tool_pdata *pdata;
	int ret = 0, core_id = 0;
	struct dsp_pcm_dump_param_info *tmp_pdata_pcm_param = NULL;
	struct dump_blk *tmp_pdata_pcm_blk_info = NULL;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	pdata = xr_audio_tool_pdata_get();

	/* fill message */
	pcm_dump_info_msg.header.scene_id = ADSP_SCENE_NONE;
	pcm_dump_info_msg.header.ins_id = 0;
	pcm_dump_info_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	pcm_dump_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dsp_pcm_dump_param_info);
	pcm_dump_info_msg.header.result = 0;

	/* fill pcm info */
	dsp_pcm_info = (struct dsp_pcm_dump_param_info *)&pcm_dump_info_msg.data[0];

	if (data_size != sizeof(struct dsp_pcm_dump_param_user)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	if (copy_from_user(&dsp_pcm_info->param, (struct dsp_pcm_dump_param_user *)data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EFAULT;
	}

	core_id = dsp_pcm_info->param.core_id;
	if (core_id >= ADSP_CORE_CNT) {
		AUD_LOG_ERR(AUD_COMM, "invalid core_id:%d.", core_id);
		return -EFAULT;
	}
	tmp_pdata_pcm_param = &pdata->pcm_param[core_id];
	tmp_pdata_pcm_blk_info = &pdata->pcm_blk_info[core_id];

	if ((tmp_pdata_pcm_param->param.point1 == dsp_pcm_info->param.point1) &&
		(tmp_pdata_pcm_param->param.point2 == dsp_pcm_info->param.point2) &&
		(tmp_pdata_pcm_param->param.point3 == dsp_pcm_info->param.point3)
		&& (tmp_pdata_pcm_param->param.point4 == dsp_pcm_info->param.point4)
		) {
		AUD_LOG_INFO(AUD_COMM, "same param. core_id:%d", core_id);
		return 0;
	}


	/* the open and close cmd of pcm dump must in pairs */
	if (tmp_pdata_pcm_param->param.point1 || tmp_pdata_pcm_param->param.point2 ||
		tmp_pdata_pcm_param->param.point3 || tmp_pdata_pcm_param->param.point4) {
		if (dsp_pcm_info->param.point1 || dsp_pcm_info->param.point2 ||
		dsp_pcm_info->param.point3 || dsp_pcm_info->param.point4) {
			AUD_LOG_ERR(AUD_COMM, "dsp pcm dump has opened core_id:%d", core_id);
			return -EFAULT;
		}
	}

	dsp_pcm_info->blk_size = DSP_PCM_DUMP_BLK_SIZE;
	dsp_pcm_info->blk_num = DSP_PCM_DUMP_BLK_NUM;

	if (dsp_pcm_info->param.point1 || dsp_pcm_info->param.point2 ||
		dsp_pcm_info->param.point3 || dsp_pcm_info->param.point4) {
		pcm_dump_info_msg.header.func_id = ADSP_DEBUG_CTRL_PCM_DUMP_OPEN;
		tmp_pdata_pcm_blk_info->count = 0;

		mutex_lock(&pdata->dump_list_lock);
		xr_audio_tool_del_dump_by_type(DSP_DUMP_PCM);
		mutex_unlock(&pdata->dump_list_lock);

		if (tmp_pdata_pcm_blk_info->phy_addr)
			dsp_pcm_info->phy_addr = tmp_pdata_pcm_blk_info->phy_addr;
		else {
			AUD_LOG_ERR(AUD_COMM, "pcm mmap phy_addr=0 Error");
			return -1;
		}

		ret = xr_audio_tool_message_send((struct xring_aud_msg *)&pcm_dump_info_msg);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
			return ret;
		}
	} else if ((!(dsp_pcm_info->param.point1 || dsp_pcm_info->param.point2 ||
		dsp_pcm_info->param.point3 || dsp_pcm_info->param.point4)) && tmp_pdata_pcm_blk_info->phy_addr) {
		pcm_dump_info_msg.header.func_id = ADSP_DEBUG_CTRL_PCM_DUMP_CLOSE;
		dsp_pcm_info->phy_addr = 0;

		ret = xr_audio_tool_message_send((struct xring_aud_msg *)&pcm_dump_info_msg);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
			return ret;
		}
	}

	memcpy(tmp_pdata_pcm_param, dsp_pcm_info, sizeof(struct dsp_pcm_dump_param_info));
	AUD_LOG_INFO(AUD_COMM, "point1:%llx point2:%llx point3:%llx point4:%llx phy_addr:0x%llx size:%x core_id:%d",
		dsp_pcm_info->param.point1, dsp_pcm_info->param.point2,
		dsp_pcm_info->param.point3, dsp_pcm_info->param.point4, (uint64_t)dsp_pcm_info->phy_addr,
		dsp_pcm_info->blk_size, core_id);

	return ret;
}
/************************************************************************
 * function: xr_audio_tool_dsp_pcm_dump
 * description: dsp pcm dump
 * parameter:
 *		tool_msg	: tool msg
 ************************************************************************/
static void xr_audio_tool_dsp_pcm_dump(struct xring_aud_msg *tool_msg, int core_id)
{
	struct dump_info *pcm_info;
	struct dump_blk dump_info = {0};
	struct audio_tool_pdata *pdata;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif

	pdata = xr_audio_tool_pdata_get();
	pcm_info = (struct dump_info *)&tool_msg->data[0];

#ifndef AUDIO_TOOL_DEBUG
	dump_info.size = pcm_info->len;
	dump_info.count = (pcm_info->phy_addr - pdata->pcm_blk_info[core_id].phy_addr) / DSP_PCM_DUMP_BLK_SIZE;

	mutex_lock(&pdata->mem_lock);
	if (!pdata->pcm_blk_info[core_id].vir_addr) {
		mutex_unlock(&pdata->mem_lock);
		return;
	}

	dump_info.vir_addr = pdata->pcm_blk_info[core_id].vir_addr + DSP_PCM_DUMP_BLK_SIZE * dump_info.count;
	AUD_LOG_INFO(AUD_COMM, "pdata_paddr:%llx,pdata_vaddr:%llx paddr:0x%x,sblk count:%d,vaddr:0x%llx,size:%d.",
		(uint64_t)pdata->pcm_blk_info[core_id].phy_addr, (uint64_t)pdata->pcm_blk_info[core_id].vir_addr, pcm_info->phy_addr,
		dump_info.count, (uint64_t)dump_info.vir_addr, dump_info.size);

	mutex_unlock(&pdata->mem_lock);
	xr_audio_tool_dump_copy_put(dump_info);
#ifdef ATRACE_MACRO
	AUD_TRACE("exit.");
#endif
#else
	cnt = pdata->pcm_blk_info[core_id].count;
	dump_blk_g.vir_addr = pdata->pcm_blk_info[core_id].vir_addr + cnt * DSP_PCM_DUMP_BLK_SIZE;
	pdata->pcm_blk_info[core_id].count++;
	if (pdata->pcm_blk_info[core_id].count >= DSP_PCM_DUMP_BLK_NUM)
		pdata->pcm_blk_info[core_id].count = 0;

	AUD_LOG_DBG(AUD_COMM, "blk count:%d", pdata->pcm_blk_info[core_id].count);
	dump_blk_g.size = pcm_info->len;
	AUD_LOG_DBG(AUD_COMM, "phy_addr:0x%llx, vir_addr: 0x%llx, size:%zu",
		(uint64_t)pcm_info->phy_addr, (uint64_t)dump_blk_g.vir_addr,
		pcm_info->len);
#endif
}

/************************************************************************
 * function: xr_audio_tool_reg_check
 * description: dsp reg check
 * parameter:
 *		  reg: reg
 * return:
 *		    0: valid
 *		other: invalid
 ************************************************************************/

static int xr_audio_tool_reg_check(uint32_t reg)
{
#if defined(CONFIG_XRING_SND_SOC_V3_0)
	if (reg >= ADSP_SYS_MEM_START_0 && reg <= ADSP_SYS_MEM_END_0)
		return 0;
	else
		return -EFAULT;
#else
		return -EFAULT;
#endif
}
/************************************************************************
 * function: xr_audio_tool_reg_value_read
 * description: dsp reg value read
 * parameter:
 *		tool_type	: log dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_reg_value_read(int32_t tool_type,
	size_t data_size, void *data)
{
	struct xring_aud_msg dsp_reg_info_msg = {0};
	struct dsp_reg_value_info *dsp_reg_info = NULL;
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	struct dsp_reg_read_info read_reg_info;
	int ret = 0;
	unsigned long cnt = 0;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (data_size != sizeof(struct dsp_reg_read_info)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	if (copy_from_user(&read_reg_info, (struct dsp_reg_read_info *)data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		ret = -EFAULT;
		return ret;
	}

	if (read_reg_info.user_addr == 0) {
		AUD_LOG_ERR(AUD_COMM, "user addr == 0");
		ret = -EFAULT;
		return ret;
	}

	ret = xr_audio_tool_reg_check(read_reg_info.reg);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Invalid reg:0x%x.", read_reg_info.reg);
		return -EFAULT;
	}

	/* fill message */
	dsp_reg_info_msg.header.scene_id = ADSP_SCENE_NONE;
	dsp_reg_info_msg.header.ins_id = 0;
	dsp_reg_info_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	dsp_reg_info_msg.header.func_id = ADSP_DEBUG_CTRL_REG_VALUE;
	dsp_reg_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dsp_reg_value_info);
	dsp_reg_info_msg.header.result = 0;

	/* update reg read info */
	dsp_reg_info = (struct dsp_reg_value_info *)&dsp_reg_info_msg.data[0];
	dsp_reg_info->type = DSP_REG_VALUE_READ;
	dsp_reg_info->reg_addr = read_reg_info.reg;
	dsp_reg_info->num = read_reg_info.len/sizeof(uint32_t);
	AUD_LOG_INFO(AUD_COMM, "reg: %d, num: %d", dsp_reg_info->reg_addr,
		dsp_reg_info->num);
	pdata->reg_blk_info.size = read_reg_info.len * 2 + DSP_REG_DUMP_PACKED_LEN;
	pdata->reg_blk_info.vir_addr = xr_audio_memory_alloc(REG_DUMP_MEM, audio_tool_misc.parent,
		&pdata->reg_blk_info.phy_addr, pdata->reg_blk_info.size);
	pdata->reg_blk_info.user_vir_addr = read_reg_info.user_addr;
	dsp_reg_info->phy_addr = pdata->reg_blk_info.phy_addr;
	AUD_LOG_DBG(AUD_COMM, "phy addr: 0x%llx, vir addr:%p, user_vir_addr: 0x%llx, size: %u",
		(uint64_t)pdata->reg_blk_info.phy_addr,
		pdata->reg_blk_info.vir_addr,
		pdata->reg_blk_info.user_vir_addr,
		pdata->reg_blk_info.size);

	/* send tool message */
	ret = xr_audio_tool_message_send((struct xring_aud_msg *)&dsp_reg_info_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
		goto err_free_mem;
	}

	atomic_set(&pdata->regread_wait, 1);

	ret = wait_event_timeout(pdata->reg_wait_que,
		!atomic_read(&pdata->regread_wait), msecs_to_jiffies(250));

	if (!ret && atomic_read(&pdata->regread_wait)) {
		AUD_LOG_ERR(AUD_CORE, "timeout --ERROR--; ret=%d", ret);
		goto err_free_mem;
	}

	if (!access_ok((void __user *)pdata->reg_blk_info.user_vir_addr,
		pdata->reg_blk_info.size)) {
		AUD_LOG_ERR(AUD_COMM, "access_ok failed, user_addr: 0x%llx, size: %u",
			pdata->reg_blk_info.user_vir_addr, pdata->reg_blk_info.size);
		ret = -EFAULT;
		goto err_free_mem;
	}

	cnt = copy_to_user((void __user *)pdata->reg_blk_info.user_vir_addr,
		pdata->reg_blk_info.vir_addr, pdata->reg_blk_info.size);

err_free_mem:
	xr_audio_memory_free(REG_DUMP_MEM, audio_tool_misc.parent, pdata->reg_blk_info.size,
			pdata->reg_blk_info.vir_addr, pdata->reg_blk_info.phy_addr);
	pdata->reg_blk_info.vir_addr = NULL;
	pdata->reg_blk_info.phy_addr = 0;

	AUD_LOG_DBG(AUD_COMM, "copy_to_user ret=%lu user_addr:0x%llx", cnt, pdata->reg_blk_info.user_vir_addr);
	AUD_LOG_DBG(AUD_CORE, "exit; ret=%d pid=%d size=%d", ret, current->pid, pdata->reg_blk_info.size);
	return ret;
}

/************************************************************************
 * function: xr_audio_tool_reg_value_write
 * description: dsp reg value write
 * parameter:
 *		tool_type	: log dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_reg_value_write(int32_t tool_type,
	size_t data_size, void *data)
{
	struct xring_aud_msg dsp_reg_info_msg = {0};
	struct dsp_reg_value_info *dsp_reg_info = NULL;
	struct dsp_reg_write_info write_reg_info;
	int ret = 0;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (data_size != sizeof(struct dsp_reg_write_info)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	if (copy_from_user(&write_reg_info, (struct dsp_reg_write_info *)data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		ret = -EFAULT;
		return ret;
	}

	ret = xr_audio_tool_reg_check(write_reg_info.reg);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Invalid reg:0x%x.", write_reg_info.reg);
		return -EFAULT;
	}
	/* fill message */
	dsp_reg_info_msg.header.scene_id = ADSP_SCENE_NONE;
	dsp_reg_info_msg.header.ins_id = 0;
	dsp_reg_info_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	dsp_reg_info_msg.header.func_id = ADSP_DEBUG_CTRL_REG_VALUE;
	dsp_reg_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dsp_reg_value_info);
	dsp_reg_info_msg.header.result = 0;

	/* update reg read info */
	dsp_reg_info = (struct dsp_reg_value_info *)&dsp_reg_info_msg.data[0];
	dsp_reg_info->type = DSP_REG_VALUE_WRITE;
	dsp_reg_info->reg_addr = write_reg_info.reg;
	dsp_reg_info->value = write_reg_info.value;
	AUD_LOG_INFO(AUD_COMM, "reg: %d, value: %d", dsp_reg_info->reg_addr,
		dsp_reg_info->value);

	/* send tool message */
	ret = xr_audio_tool_message_send((struct xring_aud_msg *)&dsp_reg_info_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_audio_tool_dsp_reg_dump
 * description: dsp reg dump
 * parameter:
 *		tool_msg	: tool msg
 ************************************************************************/
static void xr_audio_tool_dsp_reg_dump(struct xring_aud_msg *tool_msg)
{
	struct dump_info *reg_info;
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();

	reg_info = (struct dump_info *)&tool_msg->data[0];

	AUD_LOG_DBG(AUD_COMM, "size:%u pid:%d", reg_info->len, current->pid);

	atomic_set(&pdata->regread_wait, 0);
	wake_up(&pdata->reg_wait_que);
}

int xr_audio_tool_close_msg_send(void)
{
	struct xring_aud_msg pcm_dump_close_msg = {0};
	struct xring_aud_msg log_dump_close_msg = {0};
	struct audio_tool_pdata *pdata;
	struct dsp_log_dump_param_info *dsp_log_info = NULL;
	int ret = 0;
	bool need_close_pcm = false;

	pdata = xr_audio_tool_pdata_get();

	for (int i = 0; i < ADSP_CORE_CNT; i++) {
		if (pdata->pcm_param[i].param.point1 || pdata->pcm_param[i].param.point2 ||
			pdata->pcm_param[i].param.point3 || pdata->pcm_param[i].param.point4)
		{
			need_close_pcm = true;
			break;
		}
	}

	if (need_close_pcm) {
		pcm_dump_close_msg.header.scene_id = ADSP_SCENE_NONE;
		pcm_dump_close_msg.header.ins_id = 0;
		pcm_dump_close_msg.header.cmd_id = ADSP_DEBUG_CTRL;
		pcm_dump_close_msg.header.func_id = ADSP_DEBUG_CTRL_PCM_DUMP_CLOSE;
		pcm_dump_close_msg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct dsp_pcm_dump_param_info);
		pcm_dump_close_msg.header.result = 0;

		ret = xr_audio_tool_message_send((struct xring_aud_msg *)&pcm_dump_close_msg);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "send pcm dump close message failure.");
			return ret;
		}
		/* init pcm params for all cores */
		for (int i = 0; i < ADSP_CORE_CNT; i++)
			memset(&pdata->pcm_param[i].param, 0, sizeof(struct dsp_pcm_dump_param_user));
	}

	for (int i = 0; i < ADSP_CORE_CNT; i++) {
		if (pdata->log_param[i].param.log_level) {
			log_dump_close_msg.header.scene_id = ADSP_SCENE_NONE;
			log_dump_close_msg.header.ins_id = 0;
			log_dump_close_msg.header.cmd_id = ADSP_DEBUG_CTRL;
			log_dump_close_msg.header.func_id = ADSP_DEBUG_CTRL_DSP_LOG;
			log_dump_close_msg.header.len = sizeof(struct xring_aud_msg_header) +
				sizeof(struct dsp_log_dump_param_info);
			log_dump_close_msg.header.result = 0;

			dsp_log_info = (struct dsp_log_dump_param_info *)&log_dump_close_msg.data[0];
			pdata->log_param[i].param.log_level = 0;
			memcpy(dsp_log_info, &pdata->log_param[i], sizeof(struct dsp_log_dump_param_info));

			ret = xr_audio_tool_message_send((struct xring_aud_msg *)&log_dump_close_msg);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_COMM, "send log dump close message failure.");
				return ret;
			}

			memset(&pdata->log_param[i].param, 0, sizeof(struct dsp_log_dump_param_user));

		}
	}

	return ret;
}

/************************************************************************
 * function: xr_audio_tool_uncache_log_enable
 * description: enable cache log
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_uncache_log_enable(uint8_t en)
{
	struct xring_aud_msg log_dump_info_msg = {0};
	int ret = 0;

	/* fill message */
	log_dump_info_msg.header.scene_id = ADSP_SCENE_NONE;
	log_dump_info_msg.header.ins_id = 0;
	log_dump_info_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	log_dump_info_msg.header.func_id = ADSP_DEBUG_CTRL_UNCACHE_LOG_ENABLE;
	log_dump_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(uint8_t);
	log_dump_info_msg.header.result = 0;

	log_dump_info_msg.data[0] = en;

	/* send dsp uncache log message */
	ret = xr_audio_tool_message_send((struct xring_aud_msg *)&log_dump_info_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_audio_tool_dsp_uncache_log
 * description: dsp uncache log en
 * parameter:
 *		tool_type	: log dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_tool_dsp_uncache_log(int32_t tool_type,
	size_t data_size, void *data)
{
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	uint32_t en_flag;
	int ret = 0;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (data_size != sizeof(uint32_t)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	if (copy_from_user(&en_flag, (uint32_t *)data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		ret = -EFAULT;
		return ret;
	}

	if (pdata->uncache_log_en_flag == en_flag) {
		AUD_LOG_INFO(AUD_COMM, "same flag:%d.", en_flag);
		return 0;
	}

	if (pdata->uncache_log_en_flag) {
		AUD_LOG_INFO(AUD_COMM, "already enable, flag:%d.", pdata->uncache_log_en_flag);
		return 0;
	}

	pdata->uncache_log_en_flag = en_flag;
	AUD_LOG_INFO(AUD_COMM, "flag: %d", pdata->uncache_log_en_flag);
	ret = xr_audio_tool_uncache_log_enable(pdata->uncache_log_en_flag);

	return ret;
}
/************************************************************************
 * function: xr_audio_tool_dsp_uncache_log_param_get
 * description: uncache dsp log param get
 * parameter:
 *		tool_msg	: tool msg
 ************************************************************************/
static void xr_audio_tool_dsp_uncache_log_param_get
	(struct xring_aud_msg *tool_msg)
{
	struct uncache_log_param *log_param;
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();

	log_param = (struct uncache_log_param *)&tool_msg->data[0];

	AUD_LOG_DBG(AUD_COMM, "type:%d,p_len:%d,p_addr:0x%x,c_len:%d,c_addr:0x%x",
		log_param->log_type, log_param->point_len, log_param->point_phy_addr,
		log_param->char_len, log_param->char_phy_addr);

	memcpy(&pdata->uncache_log_p, log_param, sizeof(struct uncache_log_param));
}

/************************************************************************
 * function: get_min_index_node
 * description: get min log node.
 * parameter:
 *      head : log node
 * return:
 *      min_node : min node
 ************************************************************************/
static struct log_node *get_min_index_node(struct log_node *head)
{
	struct log_node *min_node = head;
	struct log_node *current_node = head;

	while (current_node != NULL) {
		if (current_node->info.index < min_node->info.index)
			min_node = current_node;

		current_node = current_node->next;
	}
	return min_node;
}

/************************************************************************
 * function: xr_audio_adsp_uncache_log_dump
 * description: dump adsp uncache log.
 * parameter:
 * return:
 ************************************************************************/
void xr_audio_adsp_uncache_log_dump(void)
{
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	struct uncache_log_param *log_param;
	int i;

	if (pdata->uncache_log_dumped_flag)
		return;

	log_param = &pdata->uncache_log_p;

	AUD_LOG_DBG(AUD_COMM, "log type:%d.", log_param->log_type);
	AUD_LOG_INFO(AUD_COMM, "adsp has asserted.");

	if (log_param->log_type == LOG_USB_P) {
		struct log_node *head = NULL;
		struct log_node *current_node = NULL;
		struct log_node *free_node = NULL;
		void __iomem *p_vddr;
		int num_p;

		if ((!log_param->point_phy_addr) || (!log_param->point_len))
			return;

		p_vddr = ioremap((phys_addr_t)log_param->point_phy_addr,
			(unsigned long)log_param->point_len);
		num_p = log_param->point_len/DSP_UNCACHE_LOG_PONINT_LEN;
		AUD_LOG_DBG(AUD_COMM, "len:%d, addr:0x%x, num:%d.",
			log_param->point_len, log_param->point_phy_addr, num_p);

		for (i = 0; i <= num_p; i++) {
			struct uncache_log_info *log_info;
			struct log_node *new_node = kzalloc(sizeof(struct log_node), GFP_KERNEL);

			log_info = (struct uncache_log_info *)(p_vddr
				+ i * DSP_UNCACHE_LOG_PONINT_LEN);
			new_node->info.id = log_info->id;
			new_node->info.index = log_info->index;
			new_node->info.value = log_info->value;
			new_node->next = NULL;

			if (head == NULL) {
				head = new_node;
				free_node = new_node;
				current_node = new_node;
			} else {
				current_node->next = new_node;
				current_node = new_node;
			}
		}

		while (head != NULL) {
			struct log_node *min_node = get_min_index_node(head);
			struct log_node *prev = NULL;
			struct log_node *current_node = head;

			AUD_LOG_INFO(AUD_COMM, "INDEX:%x ID:%x VALUE:%x.",
				min_node->info.index, min_node->info.id,
				min_node->info.value);
			while (current_node != NULL) {
				if (current_node->info.index == min_node->info.index) {
					if (prev == NULL)
						head = current_node->next;
					else
						prev->next = current_node->next;

					break;
				}
				prev = current_node;
				current_node = current_node->next;
			}
		}

		while (free_node != NULL) {
			struct log_node *next = free_node->next;

			kfree(free_node);
			free_node = next;
		}
	}

	if (log_param->log_type & (LOG_UART_MASK | LOG_USB_C_MASK)) {
		struct dump_blk dump_info = {0};
		void __iomem *c_vddr;

		if ((!log_param->char_phy_addr) || (!log_param->char_len))
			return;

		c_vddr = ioremap((phys_addr_t)log_param->char_phy_addr,
			(unsigned long)log_param->char_len);
		AUD_LOG_DBG(AUD_COMM, "len:%d, addr:0x%x.",
			log_param->char_len, log_param->char_phy_addr);

		dump_info.size = log_param->char_len;
		dump_info.vir_addr = vmalloc(dump_info.size);
		if (!dump_info.vir_addr) {
			AUD_LOG_ERR(AUD_COMM, "alloc vir addr failure.");
			return;
		}
		AUD_LOG_DBG(AUD_COMM, "vir_addr:%p, size:%u", dump_info.vir_addr, dump_info.size);
		memcpy(dump_info.vir_addr, c_vddr, dump_info.size);
		xr_audio_tool_dump_copy_put(dump_info);
		pdata->uncache_log_dumped_flag++;
	}
}

/************************************************************************
 * function: xr_audio_pdata_init
 * description: log & pcm params of pdata init.
 * parameter:
 * return:
 ************************************************************************/
void xr_audio_pdata_init(void)
{
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();

	AUD_LOG_INFO(AUD_COMM, "log & pcm params of pdata init");

	/* init log params */
	for (int i = 0; i < ADSP_CORE_CNT; i++) {
		memset(&pdata->log_param[i].param, 0, sizeof(struct dsp_log_dump_param_user));
		/* init pcm params */
		memset(&pdata->pcm_param[i].param, 0, sizeof(struct dsp_pcm_dump_param_user));
	}
	/* init uncache log params */
	pdata->uncache_log_en_flag = 0;
}

void xr_audio_init_tool_dump_data(void)
{
	struct audio_tool_pdata *pdata;

	pdata = xr_audio_tool_pdata_get();

	mutex_lock(&pdata->mem_lock);
	for (int i = 0; i < ADSP_CORE_CNT; i++)
		pdata->pcm_blk_info[i].count = 0;
	mutex_unlock(&pdata->mem_lock);

	if (pdata->reg_blk_info.vir_addr != NULL && pdata->reg_blk_info.phy_addr != 0) {
		atomic_set(&pdata->regread_wait, 0);
		wake_up(&pdata->reg_wait_que);
	}

	for (int i = 0; i < ADSP_CORE_CNT; i++) {
		mutex_lock(&pdata->log_mem_lock[i]);
		pdata->log_blk_info[i].count = 0;
		mutex_unlock(&pdata->log_mem_lock[i]);
	}

	INIT_LIST_HEAD(&pdata->dump_data_list);
}

/************************************************************************
 * function: xr_audio_tool_recovery_mem_free
 * description: audio tool recovery memory free.
 * parameter:
 * return:
 ************************************************************************/
static void xr_audio_tool_recovery_mem_free(void)
{
	/* free pcm dump mem */
	xr_audio_init_tool_dump_data();
	/* init log&pcm dump params */
	xr_audio_pdata_init();
}

/************************************************************************
 * function: xr_audio_tool_recovery
 * description: audio tool recovery.
 * parameter:
 * return:
 ************************************************************************/
static void xr_audio_tool_recovery(void *priv)
{
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

	mutex_lock(&drvdata->power_lock);
	drvdata->poweron_cnt = 0;
	mutex_unlock(&drvdata->power_lock);
	AUD_LOG_INFO(AUD_COMM, "audio tool recovery.poweron_cnt=%d", drvdata->poweron_cnt);

	xr_audio_tool_recovery_mem_free();
}

int xr_audio_init_tool_pdata(void)
{
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	struct recovery_ops *ops = NULL;

	INIT_LIST_HEAD(&pdata->dump_data_list);
	mutex_init(&pdata->dump_list_lock);
	mutex_init(&pdata->mem_lock);
	pdata->uncache_log_dumped_flag = 0;

	for (int i = 0; i < ADSP_CORE_CNT; i++)
		mutex_init(&pdata->log_mem_lock[i]);

	init_waitqueue_head(&pdata->reg_wait_que);
	atomic_set(&pdata->regread_wait, 0);

	ops = kzalloc(sizeof(struct recovery_ops), GFP_KERNEL);
	ops->pre_recovery = xr_audio_tool_recovery;
	if (xr_adsp_ssr_register(ops, NULL) == NULL)
		AUD_LOG_ERR(AUD_COMM, "audio tool register adsp ssr action failed");

	return 0;
}

/************************************************************************
 * function: xr_audio_tool_msg_handle
 * description: response message process
 * parameter:
 *		msg : response message content
 *		len : length of message
 *		priv : private parameters of ipc callback
 * return:
 ************************************************************************/
void xr_audio_tool_msg_handle(void *msg, int len, void *priv)
{
	struct xring_aud_msg *tool_msg = (struct xring_aud_msg *)msg;
	enum adsp_ctrl_type tool_func_type = 0;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();
	if (len != tool_msg->header.len) {
		AUD_LOG_ERR(AUD_COMM, "len unmatch.(%d) (%d)", len, tool_msg->header.len);
		return;
	}

	tool_func_type = (enum adsp_ctrl_type)tool_msg->header.func_id;

	AUD_LOG_DBG(AUD_COMM, "tool_func_type:%d", tool_func_type);

	switch (tool_func_type) {
	case ADSP_DEBUG_CTRL_DSP_LOG:
	case ADSP_DEBUG_CTRL_PCM_DUMP_OPEN:
	case ADSP_DEBUG_CTRL_PCM_DUMP_CLOSE:
	case ADSP_DEBUG_CTRL_UNCACHE_LOG_ENABLE:
		mutex_lock(&drvdata->power_lock);

		AUD_LOG_DBG(AUD_COMM, "poweron_cnt:%d", drvdata->poweron_cnt);
		drvdata->poweron_cnt--;

		if (drvdata->poweron_cnt == 0 && xr_adsp_vote_unregister(AUDIO_TOOL_CONN_SESS) < 0) {
			mutex_unlock(&drvdata->power_lock);
			AUD_LOG_ERR(AUD_COMM, "audio tool powerdown err");
		}
		mutex_unlock(&drvdata->power_lock);
		break;
	case ADSP_DEBUG_CTRL_DSP_LOG_TELL_AP:
		xr_audio_tool_dsp_log_dump(tool_msg, 0);
		break;
	case ADSP_DEBUG_CTRL_PCM_DUMP_TELL_AP:
		xr_audio_tool_dsp_pcm_dump(tool_msg, 0);
		break;
	case ADSP_DEBUG_CTRL_DSP_LOG_CORE1_TELL_AP:
		xr_audio_tool_dsp_log_dump(tool_msg, 1);
		break;
	case ADSP_DEBUG_CTRL_PCM_DUMP_CORE1_TELL_AP:
		xr_audio_tool_dsp_pcm_dump(tool_msg, 1);
		break;
	case ADSP_DEBUG_CTRL_REG_VALUE_TELL_AP:
		xr_audio_tool_dsp_reg_dump(tool_msg);
		break;
	case ADSP_DEBUG_CTRL_UNCACHE_MEM_TELL_AP:
		xr_audio_tool_dsp_uncache_log_param_get(tool_msg);
		break;
	default:
		AUD_LOG_DBG(AUD_COMM, "tool_func_type=%d", tool_func_type);
		break;
	}
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO TOOL CORE DRIVER");
MODULE_LICENSE("Dual BSD/GPL");
