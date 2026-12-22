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

#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/of_device.h>
#include <linux/types.h>
#include <linux/ioctl.h>
#include <linux/mutex.h>
#include <dt-bindings/xring/platform-specific/memory_layout.h>
#include <linux/mm.h>

#include "xr-audio-log.h"
#include "xr-audio-tool-core.h"
#include "xr-audio-car-cal.h"
#include "xr-acore-config.h"
#include "xr-audio-tool-user.h"
#include "xr-audio-calibration.h"
#include "xr-audio-memory.h"
#include "xr-audio-memlayout.h"
#include "xr-dai-be.h"

struct audio_calibration_pdata calibration_pdata_g;
struct miscdevice audio_calibration_misc;

#define SMARTPA_ALGMOD_PHONE	25
#define SMARTPA_ALGMOD_PAD	35

static uint16_t smartpa_algmod_get(void)
{
	int dev_type = get_device_snd_type();

	if (dev_type == SND_TYPE_PAD)
		return SMARTPA_ALGMOD_PAD;

	return SMARTPA_ALGMOD_PHONE;
}

static void xr_audio_calibration_memory_list_check(dma_addr_t phy_addr, uint16_t size);
static int xr_audio_calibration_get_cal_common(struct SneceContent *cal_data_t, uint32_t buf_addr,
	uint32_t buf_size, int16_t *date_length);

int xr_audio_cali_get_smartpa_algo(char *buffer, int16_t buffer_size, int16_t *date_length)
{
	void *cal_vaddr = NULL;
	dma_addr_t phy_addr;
	int ret = 0;
	struct SneceContent cal_data_t;
	int real_size;
	struct cal_dyn_para  *tmp_para;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

	if (buffer == NULL || buffer_size == 0) {
		AUD_LOG_ERR(AUD_COMM, "buffer == NULL or buffer_size:%d", buffer_size);
		return -1;
	}
	AUD_LOG_DBG(AUD_COMM, "buffer_size:%d", buffer_size);

	cal_data_t.param.stream = XR_MEDIA2;
	cal_data_t.param.port = drvdata->smartpai2s;

	real_size = buffer_size + sizeof(struct cal_dyn_para);
	cal_vaddr = xr_audio_memory_alloc(CAL_DYNAMIC_MEM, audio_tool_misc.parent, &phy_addr, real_size);
	if (!cal_vaddr) {
		AUD_LOG_ERR(AUD_COMM, "alloc cal failure.");
		return -1;
	}

	tmp_para = (struct cal_dyn_para  *)cal_vaddr;
	tmp_para->algmod = smartpa_algmod_get();
	tmp_para->ins = 0;
	tmp_para->size = buffer_size;

	ret = xr_audio_calibration_get_cal_common(&cal_data_t, phy_addr, real_size, date_length);

	if (!ret && *date_length <= buffer_size)
		memcpy(buffer, cal_vaddr + sizeof(struct cal_dyn_para), *date_length);

	xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, real_size, cal_vaddr, phy_addr);
	AUD_LOG_INFO(AUD_COMM, "smartpa algo real size:%d  exit succ", *date_length);
	return 0;
}
EXPORT_SYMBOL(xr_audio_cali_get_smartpa_algo);

int xr_audio_cali_set_smartpa_algo(char *buffer, int16_t size, bool isSetcal)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct xring_aud_msg cal_info_msg = {0};
	struct cal_param_info *param_info = NULL;
	struct cal_memory_list_node *memory_list_node = NULL;
	unsigned long jiffies_1, jiffies_diff, m_diff;
	void *cal_vaddr = NULL;
	struct acore_stream *ac_strm = NULL;
	int ret = 0;
	int real_size = 0;
	struct cal_dyn_para  *tmp_para;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();
	dma_addr_t phy_addr;

	if (buffer == NULL || size == 0) {
		AUD_LOG_ERR(AUD_COMM, "buffer == NULL or size:%d", size);
		return -1;
	}
	if (isSetcal == false) {
		/* get audio core stream by session id */
		ac_strm = xr_acore_stream_get_by_scene(ADSP_SCENE_NORMAL_PLAY, STRM_INS_1);
		if (!ac_strm || !atomic_read(&ac_strm->init_flag)) {
			AUD_LOG_ERR(AUD_CORE, "ac_strm idle.");
			return -1;
		}

		if (ac_strm->state != ACORE_STATE_RUN) {
			AUD_LOG_ERR(AUD_CORE, "ac_strm state=%d  error not runing", ac_strm->state);
			return -1;
		}
	}
	memory_list_node = kzalloc(sizeof(struct cal_memory_list_node), GFP_KERNEL);
	if (!memory_list_node) {
		AUD_LOG_ERR(AUD_COMM, "alloc memory node failure.");
		return -1;
	}

	real_size = sizeof(struct cal_dyn_para) + size;
	jiffies_1 = jiffies;
	cal_vaddr = xr_audio_memory_alloc(CAL_DYNAMIC_MEM, audio_tool_misc.parent, &phy_addr,
		real_size);
	jiffies_diff = jiffies - jiffies_1;
	m_diff = jiffies_to_msecs(jiffies_diff);
	if (m_diff > 100)
		AUD_LOG_INFO(AUD_COMM, "alloc cal timeout, m_diff:%lums.", m_diff);

	if (!cal_vaddr) {
		AUD_LOG_ERR(AUD_COMM, "alloc cal failure.");
		kfree(memory_list_node);
		return -1;
	}

	memory_list_node->phy_addr = phy_addr;
	memory_list_node->vir_addr = (uint64_t)cal_vaddr;
	memory_list_node->size = real_size;

	tmp_para = (struct cal_dyn_para  *)cal_vaddr;
	tmp_para->algmod = smartpa_algmod_get();
	tmp_para->ins = 0;
	tmp_para->size = size;

	memcpy(cal_vaddr + sizeof(struct cal_dyn_para), buffer, size);

	mutex_lock(&pdata->memory_list_lock);
	/* add memory node to tail of list */
	list_add_tail(&memory_list_node->data_list, &pdata->cal_memory_list);
	mutex_unlock(&pdata->memory_list_lock);

	cal_info_msg.header.scene_id = ADSP_SCENE_NORMAL_PLAY;
	cal_info_msg.header.ins_id = STRM_INS_1;
	cal_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct cal_param_info);
	cal_info_msg.header.result = 0;
	cal_info_msg.header.msg_source = AP_AUDIO_MSG;
	cal_info_msg.header.cmd_id = ADSP_PARAM_CTRL;
	cal_info_msg.header.func_id = ADSP_PARAM_CTRL_AUDIO_ALGO;

	param_info = (struct cal_param_info *)&cal_info_msg.data[0];
	param_info->stream = XR_MEDIA2;
	param_info->port = drvdata->smartpai2s;
	param_info->update_flag = 1;
	param_info->vir_addr = memory_list_node->vir_addr;
	param_info->phy_addr = memory_list_node->phy_addr;
	param_info->info.type = CALI_PARA_DYNAMIC;
	param_info->info.pos = CALI_PARA_POS_DEVICE0;
	param_info->info.size = memory_list_node->size;

	atomic_set(&pdata->smartpa_cal_wait, 1);
	ret = xr_acore_message_send((struct xring_aud_msg *)&cal_info_msg);
	if (ret < 0) {
		atomic_set(&pdata->smartpa_cal_wait, 0);
		AUD_LOG_ERR(AUD_COMM, "send smartpa algo error");
		xr_audio_calibration_memory_list_check(phy_addr, real_size);
		return ret;
	}

	ret = wait_event_timeout(pdata->smartpa_wait_que,
		!atomic_read(&pdata->smartpa_cal_wait), CAL_WAIT_TIMEOUT);

	if (!ret && atomic_read(&pdata->smartpa_cal_wait)) {
		AUD_LOG_INFO(AUD_COMM, "send smartpa algo timeout.");
		xr_audio_calibration_memory_list_check(phy_addr, real_size);
	} else
		AUD_LOG_DBG(AUD_COMM, "exit success size=%d", size);

	return 0;
}
EXPORT_SYMBOL(xr_audio_cali_set_smartpa_algo);
/************************************************************************
 * function: xr_audio_calibration_get_stream_id
 * description: get stream id by pcm id.
 * parameter:
 *		pcm_id : pcm id
 * return:
 *		stream_id: stream id
 ************************************************************************/
static int xr_audio_calibration_get_stream_id(uint32_t pcm_id)
{
	uint32_t stream_id;

	switch (pcm_id) {
	case 0:
		stream_id = XR_MEDIA0;
		break;
	case 1:
		stream_id = XR_MEDIA1;
		break;
	case 2:
		stream_id = XR_MEDIA2;
		break;
	case 3:
		stream_id = XR_MEDIA3;
		break;
	case 4:
		stream_id = XR_MEDIA4;
		break;
	case 5:
		stream_id = XR_MEDIA5;
		break;
	case 6:
		stream_id = XR_VOICE;
		break;
	case 8:
		stream_id = XR_MEDIA6;
		break;
	case 10:
		stream_id = XR_LSM;
		break;
	case 11:
		stream_id = XR_DIRECT;
		break;
	case 12:
		stream_id = XR_SPATIAL;
		break;
	case 13:
		stream_id = XR_MMAP;
		break;
	case 14:
		stream_id = XR_KARAOKE;
		break;
	case 15:
		stream_id = XR_INCALL;
		break;
	case 18:
		stream_id = XR_ACD;
		break;
	case 22:
		stream_id = XR_MEDIA9;
		break;
	default:
		stream_id = pcm_id;
		AUD_LOG_DBG(AUD_COMM, "stream_id = pcm_id");
		break;
	}

	AUD_LOG_DBG(AUD_COMM, "pcm id:%d, stream id:%d.", pcm_id, stream_id);
	return stream_id;
}

/************************************************************************
 * function: xr_audio_calibration_store
 * description: store cal param
 * parameter:
 *		cal_data	: cal data
 *		pipeline_t	: address&len
 *		cal_id		: cal id
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_audio_calibration_store(struct cal_data_list_node *node)
{
	uint32_t len;
	void *cal_vaddr;
	void *user_data_addr;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct cal_memory_list_node *memory_list_node = NULL;
	unsigned long jiffies_1, jiffies_diff, m_diff;
	struct xml_info_t tmp_info = { 0 };

	/* static calibration para*/
	if (!node->cal_data[0].info.type)
		return 0;

	for (int i = 0; i < CALI_PARA_POS_MAX; i++) {

		if (node->cal_data[i].info.size == 0)
			continue;

		len = node->cal_data[i].info.size;
		tmp_info = node->cal_data[i].info;
		user_data_addr = (void *)node->cal_data[i].vir_addr;
		AUD_LOG_DBG(AUD_COMM, "v: 0x%llx, len: %d", (uint64_t)user_data_addr, len);

		if (len && len < CAL_MAX_SIZE) {
			if (!user_data_addr) {
				AUD_LOG_ERR(AUD_COMM, "Invalid user data");
				return -1;
			}

			if (!access_ok(user_data_addr, len)) {
				AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
				return -1;
			}

			memory_list_node = kzalloc(sizeof(struct cal_memory_list_node), GFP_KERNEL);
			if (!memory_list_node) {
				AUD_LOG_ERR(AUD_COMM, "alloc memory node failure.");
				return -1;
			}

			jiffies_1 = jiffies;
			cal_vaddr = xr_audio_memory_alloc(CAL_DYNAMIC_MEM, audio_tool_misc.parent, &node->cal_data[i].phy_addr,
				len);
			jiffies_diff = jiffies-jiffies_1;
			m_diff = jiffies_to_msecs(jiffies_diff);
			if (m_diff > 100)
				AUD_LOG_INFO(AUD_COMM, "alloc cal timeout, m_diff:%lums.", m_diff);
			if (!cal_vaddr) {
				AUD_LOG_ERR(AUD_COMM, "alloc cal failure.");
				kfree(memory_list_node);
				return -1;
			}

			memory_list_node->phy_addr = node->cal_data[i].phy_addr;
			memory_list_node->vir_addr = (uint64_t)cal_vaddr;
			memory_list_node->size = len;
			node->cal_data[i].info = tmp_info;

			if (copy_from_user(cal_vaddr, user_data_addr, len)) {
				xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, memory_list_node->size,
					(void *)memory_list_node->vir_addr, memory_list_node->phy_addr);
				kfree(memory_list_node);
				AUD_LOG_ERR(AUD_COMM, "Could not copy cal data from user.");
				return -1;
			}

			mutex_lock(&pdata->memory_list_lock);
			/* add memory node to tail of list */
			list_add_tail(&memory_list_node->data_list, &pdata->cal_memory_list);
			mutex_unlock(&pdata->memory_list_lock);
		}

	}

	return 0;
}


/************************************************************************
 * function: xr_audio_calibration_memory_list_check
 * description: check cal memory list & free dup cal memory
 * parameter:
 *		phy_addr : physical address of share memory
 *		size     : size of share memory
 * return:
 *		null
 ************************************************************************/
static void xr_audio_calibration_memory_list_check(dma_addr_t phy_addr,
	uint16_t size)
{
	struct cal_memory_list_node *memory_node = NULL;
	struct list_head *ptr, *next;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;

	mutex_lock(&pdata->memory_list_lock);
	if (list_empty(&pdata->cal_memory_list)) {
		mutex_unlock(&pdata->memory_list_lock);
		AUD_LOG_DBG(AUD_COMM, "none memory list");
		return;
	}

	/* get data node */
	list_for_each_safe(ptr, next, &pdata->cal_memory_list) {
		memory_node = list_entry(ptr, struct cal_memory_list_node, data_list);
		if ((memory_node->phy_addr == (uint64_t)phy_addr) &&
			(memory_node->size == size)) {
			if (memory_node->vir_addr) {
				AUD_LOG_DBG(AUD_COMM, "matched free memory, v_addr:0x%llx",
					memory_node->vir_addr);
				xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, memory_node->size,
					(void *)memory_node->vir_addr, memory_node->phy_addr);
				list_del(&memory_node->data_list);
				/* free data node resource */
				kfree(memory_node);
			}
		}
	}
	mutex_unlock(&pdata->memory_list_lock);
}

/************************************************************************
 * function: xr_audio_tool_smem_free
 * description: free share memory between ap and adsp
 * parameter:
 *		phy_addr : physical address of share memory
 * return:
 *		char * : virtual address of share memory
 ************************************************************************/
void xr_audio_tool_smem_free(struct acore_stream *ac_strm,
	struct xring_aud_msg *sc_msg)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct cal_param_info *param_info;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif
	param_info = (struct cal_param_info *)&sc_msg->data[0];
	pdata->dyn_alog_size = param_info->info.size;

	AUD_LOG_DBG(AUD_COMM, "dyn_alog_size:%d port:%d type:%d", pdata->dyn_alog_size, param_info->port, param_info->info.type);

	/*static calibration para*/
	if (!param_info->info.type) {
		atomic_set(&pdata->cal_wait, 0);
		wake_up(&pdata->cal_wait_que);
		return;
	}

	if (param_info->port == drvdata->smartpai2s && (uintptr_t)param_info->vir_addr >= PAGE_OFFSET) {
		atomic_set(&pdata->smartpa_cal_wait, 0);
		wake_up(&pdata->smartpa_wait_que);
	} else {
		atomic_set(&pdata->cal_wait, 0);
		wake_up(&pdata->cal_wait_que);
	}

	AUD_LOG_DBG(AUD_COMM, "v_addr:0x%llx p_addr=0x%llx size %hu",
		(uint64_t)param_info->vir_addr, (uint64_t)param_info->phy_addr,
		param_info->info.size);

	xr_audio_calibration_memory_list_check(param_info->phy_addr,
		param_info->info.size);
#ifdef ATRACE_MACRO
	AUD_TRACE("exit.");
#endif
}

/************************************************************************
 * function: xr_audio_calibration_duplicate_del
 * description: del duplicate cal
 * parameter:
 *		node	: cal list node
 * return:
 ************************************************************************/
static void xr_audio_calibration_duplicate_del(struct cal_data_list_node *node)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct cal_data_list_node *cal_node = NULL;
	struct list_head *ptr, *next;
	int cal_id;

	mutex_lock(&pdata->cal_list_lock);
	if (list_empty(&pdata->cal_data_list)) {
		mutex_unlock(&pdata->cal_list_lock);
		AUD_LOG_DBG(AUD_COMM, "none cal list");
		return;
	}

	/* get data node */
	list_for_each_safe(ptr, next, &pdata->cal_data_list) {
		cal_node = list_entry(ptr, struct cal_data_list_node, data_list);

		if ((cal_node->stream == node->stream) &&
			(cal_node->port == node->port)) {
			for (cal_id = 0; cal_id < CALI_PARA_POS_MAX; cal_id++) {
				if (cal_node->cal_data[cal_id].phy_addr && cal_node->cal_data[cal_id].info.type
						&& cal_node->cal_data[cal_id].info.size)
					xr_audio_calibration_memory_list_check(cal_node->cal_data[cal_id].phy_addr,
						cal_node->cal_data[cal_id].info.size);
			}
			AUD_LOG_DBG(AUD_COMM, "duplicate cal");
			list_del(&cal_node->data_list);
			/* free data node resource */
			kfree(cal_node);
		}
	}

	mutex_unlock(&pdata->cal_list_lock);
	AUD_LOG_DBG(AUD_COMM, "exit");
}

/************************************************************************
 * function: xr_audio_vad_cal_info_send
 * description: vad cal info fill & send
 * parameter:
 *		ac_strm: ac data
 *		cal_info：cal param
 *		tool_type：cal type
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_audio_vad_cal_info_send(struct acore_stream *ac_strm,
	struct cal_param_info *cal_info, int tool_type)
{
	struct xring_aud_msg cal_info_msg = {0};
	struct cal_param_info *param_info = NULL;
	int ret = -1;

	/* fill message */
	cal_info_msg.header.scene_id = ac_strm->adsp_sc_t;
	cal_info_msg.header.ins_id = ac_strm->adsp_ins_id;
	cal_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct cal_param_info);
	cal_info_msg.header.result = 0;
	cal_info_msg.header.msg_source = AP_AUDIO_MSG;

	switch (tool_type) {
	case TOOL_TYPE_PIPE_PARAM:
	case TOOL_TYPE_DYN_PARAM:
		cal_info_msg.header.cmd_id = ADSP_PARAM_CTRL;
		cal_info_msg.header.func_id = ADSP_PARAM_CTRL_AUDIO_ALGO;
		break;
	case TOOL_TYPE_AUDIF_PARAM:
		cal_info_msg.header.cmd_id = ADSP_HW_MODULE_CTRL;
		cal_info_msg.header.func_id = ADSP_SET_AUDIOIF_MODULE;
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "tool type:%d -- ERROR", tool_type);
		break;
	}

	param_info = (struct cal_param_info *)&cal_info_msg.data[0];

	memcpy(param_info, cal_info, sizeof(struct cal_param_info));
	param_info->port = xr_acore_port_id_get(ac_strm->port_id);

	AUD_LOG_INFO(AUD_COMM, "sence:%d, port%d, size:%hu",
		param_info->stream, param_info->port, param_info->info.size);

	if (param_info->vir_addr) {
		/* send pause message */
		ret = xr_acore_message_send((struct xring_aud_msg *)&cal_info_msg);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "send cal param info message f.");
			return ret;
		}
	}

	return ret;
}


/************************************************************************
 * function: xr_audio_stream_cal_info_send
 * description: cal info fill & send
 * parameter:
 *		ac_strm: ac data
 *		cal_info：cal param
 *		tool_type：cal type
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_audio_stream_cal_info_send(struct acore_stream *ac_strm,
	struct cal_param_info *cal_info, int tool_type)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct xring_aud_msg cal_info_msg = {0};
	struct cal_param_info *param_info = NULL;
	int pcm_id, rc, ret = -1;

	if (cal_info->info.size == 0) {
		AUD_LOG_DBG(AUD_COMM, "size = 0, return");
		return ret;
	}

	pcm_id = (ac_strm->sess_id) & 0xFF;

	AUD_LOG_DBG(AUD_COMM, "pcm_id:%d steamid:%d, port:%d %d", pcm_id, cal_info->stream, cal_info->port, ac_strm->port_id);

	if ((cal_info->stream == XR_LSM) && xr_acore_check_kwsrelated_scene(ac_strm->adsp_sc_t)) {
		ret = xr_audio_vad_cal_info_send(ac_strm, cal_info, tool_type);
		return ret;
	}

	if ((cal_info->stream == pcm_id) && (cal_info->port == ac_strm->port_id)) {
		/* fill message */
		cal_info_msg.header.scene_id = ac_strm->adsp_sc_t;
		cal_info_msg.header.ins_id = ac_strm->adsp_ins_id;
		cal_info_msg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct cal_param_info);
		cal_info_msg.header.result = 0;
		cal_info_msg.header.msg_source = AP_AUDIO_MSG;

		switch (tool_type) {
		case TOOL_TYPE_PIPE_PARAM:
		case TOOL_TYPE_DYN_PARAM:
			cal_info_msg.header.cmd_id = ADSP_PARAM_CTRL;
			cal_info_msg.header.func_id = ADSP_PARAM_CTRL_AUDIO_ALGO;
			break;
		case TOOL_TYPE_AUDIF_PARAM:
			cal_info_msg.header.cmd_id = ADSP_HW_MODULE_CTRL;
			cal_info_msg.header.func_id = ADSP_SET_AUDIOIF_MODULE;
			break;
		default:
			AUD_LOG_ERR(AUD_COMM, "Error tool type:%d", tool_type);
			return -1;
		}

		if (cal_info->stream == XR_VOICE || cal_info->stream == XR_MEDIA6)
			cal_info_msg.header.func_id = ADSP_PARAM_CTRL_VOICE_ALGO;

		param_info = (struct cal_param_info *)&cal_info_msg.data[0];

		memcpy(param_info, cal_info, sizeof(struct cal_param_info));
		param_info->port = xr_acore_port_id_get(ac_strm->port_id);

		AUD_LOG_DBG(AUD_COMM, "sence:%d,port%d,paddr:0x%llx,vaddr: 0x%llx,size:%hu updateflag:%d",
			param_info->stream, param_info->port,
			(uint64_t)param_info->phy_addr, (uint64_t)param_info->vir_addr,
			param_info->info.size, param_info->update_flag);

		if (param_info->phy_addr) {
			/* send pause message */
			ret = xr_acore_message_send((struct xring_aud_msg *)&cal_info_msg);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_COMM, "send cal param info message f.");
				return ret;
			}

			atomic_set(&pdata->cal_wait, 1);
			rc = wait_event_timeout(pdata->cal_wait_que,
				!atomic_read(&pdata->cal_wait), CAL_WAIT_TIMEOUT);
			if (!rc && atomic_read(&pdata->cal_wait)) {
				AUD_LOG_INFO(AUD_COMM, "sess:0x%x,pord:%d,type:%d,dsp copy cal timeout.",
					ac_strm->sess_id, ac_strm->port_id, tool_type);
			}
		}
	}

	return ret;
}


/************************************************************************
 * function: xr_audio_tool_stream_set_cal
 * description: stream set cal param
 * parameter:
 *		ac_strm	: ac data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_calibration_stream_set_cal(struct acore_stream *ac_strm)
{
	struct cal_data_list_node *cal_node = NULL;
	struct list_head *ptr, *next;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	int cal_id, tool_type, ret = 0;

	if (!ac_strm) {
		AUD_LOG_ERR(AUD_COMM, "Invalid acore data.");
		return -EFAULT;
	}

	mutex_lock(&pdata->cal_list_lock);
	if (list_empty(&pdata->cal_data_list)) {
		mutex_unlock(&pdata->cal_list_lock);
		AUD_LOG_DBG(AUD_COMM, "none cal list");
		return -1;
	}

	/* get data node */
	list_for_each_safe(ptr, next, &pdata->cal_data_list) {
		cal_node = list_entry(ptr, struct cal_data_list_node, data_list);

		tool_type = cal_node->tool_type;
		if (tool_type == TOOL_TYPE_PIPE_PARAM || tool_type == TOOL_TYPE_DYN_PARAM) {
			for (cal_id = 0; cal_id < CALI_PARA_POS_MAX; cal_id++) {
				ret = xr_audio_stream_cal_info_send(ac_strm,
					&cal_node->cal_data[cal_id], tool_type);
				if (!ret)
					cal_node->send_flag++;
			}
		} else if (tool_type == TOOL_TYPE_AUDIF_PARAM) {
			AUD_LOG_ERR(AUD_COMM, "TOOL_TYPE_AUDIF_PARAM  need todo");
			if (!ret)
				cal_node->send_flag++;
		} else
			AUD_LOG_DBG(AUD_SOC, "tool_type=%d", tool_type);

		if (cal_node->send_flag) {
			list_del(&cal_node->data_list);
			/* free data node resource */
			kfree(cal_node);
			ret = 0;
			AUD_LOG_INFO(AUD_COMM, "sess id:0x%x,ac pord:%d send cal suc.",
				ac_strm->sess_id, ac_strm->port_id);
		}
	}

	mutex_unlock(&pdata->cal_list_lock);
	return ret;
}

static void xr_audio_calibration_tuning_cal_set(uint32_t stream_id, int port_id)
{
	uint16_t session_id = xr_acore_get_session_id(stream_id, port_id);
	struct acore_stream *ac_strm = xr_acore_stream_get(session_id);

	if (ac_strm == NULL) {
		AUD_LOG_DBG(AUD_COMM, "none sence.");
		return;
	}

	AUD_LOG_INFO(AUD_COMM, "state: %d", ac_strm->state);
	if (ac_strm->state == ACORE_STATE_RUN)
		xr_audio_calibration_stream_set_cal(ac_strm);
}

static int xr_audio_calibration_get_cal_common(struct SneceContent *cal_data_t, uint32_t buf_addr,
	uint32_t buf_size, int16_t *date_length)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct xring_aud_msg cal_info_msg = {0};
	struct cal_param_info *param_info = NULL;
	struct acore_stream *ac_strm = NULL;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();
	int ret;

	/* get audio core stream by session id */
	ac_strm = xr_acore_stream_get_by_daiid(cal_data_t->param.stream);
	if (!ac_strm || !atomic_read(&ac_strm->init_flag)) {
		AUD_LOG_ERR(AUD_CORE, "ac_strm idle.");
		return -1;
	}

	AUD_LOG_INFO(AUD_CORE, "ac_strm state=%d %d %d", ac_strm->state, ac_strm->port_id, ac_strm->port_num);

	cal_info_msg.header.scene_id = ac_strm->adsp_sc_t;
	cal_info_msg.header.ins_id = ac_strm->adsp_ins_id;
	cal_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct cal_param_info);
	cal_info_msg.header.result = 0;
	cal_info_msg.header.msg_source = AP_AUDIO_MSG;
	cal_info_msg.header.cmd_id = ADSP_PARAM_CTRL;
	cal_info_msg.header.func_id = ADSP_PARAM_CTRL_GET_ALGO;

	param_info = (struct cal_param_info *)&cal_info_msg.data[0];
	param_info->stream = cal_data_t->param.stream;
	param_info->port = cal_data_t->param.port;
	param_info->vir_addr = PAGE_OFFSET;
	param_info->phy_addr = buf_addr;
	param_info->info.type = CALI_PARA_DYNAMIC;
	param_info->info.pos = CALI_PARA_POS_DEVICE0;
	param_info->info.size = buf_size;

	mutex_lock(&pdata->dyn_alog_lock);
	ret = xr_acore_message_send((struct xring_aud_msg *)&cal_info_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "get cal ipc send error");
		mutex_unlock(&pdata->dyn_alog_lock);
		return ret;
	}

	if (cal_data_t->param.port == drvdata->smartpai2s) {
		atomic_set(&pdata->smartpa_cal_wait, 1);
		ret = wait_event_timeout(pdata->smartpa_wait_que,
			!atomic_read(&pdata->smartpa_cal_wait), CAL_WAIT_TIMEOUT * 2);
		if (!ret && atomic_read(&pdata->smartpa_cal_wait)) {
			AUD_LOG_ERR(AUD_COMM, "get cal ipc timeout.");
			mutex_unlock(&pdata->dyn_alog_lock);
			return -EAGAIN;
		}
	} else {
		atomic_set(&pdata->cal_wait, 1);
		ret = wait_event_timeout(pdata->cal_wait_que,
			!atomic_read(&pdata->cal_wait), CAL_WAIT_TIMEOUT * 2);
		if (!ret && atomic_read(&pdata->cal_wait)) {
			AUD_LOG_ERR(AUD_COMM, "get cal ipc timeout.");
			mutex_unlock(&pdata->dyn_alog_lock);
			return -EAGAIN;
		}
	}

	if (date_length != NULL)
		*date_length = pdata->dyn_alog_size;

	mutex_unlock(&pdata->dyn_alog_lock);
	return 0;
}

int xr_audio_calibration_get_cal(int32_t tool_type, size_t data_size, void *data)
{
	struct SneceContent cal_data_t;
	uint64_t buffer_head[8] = {0};
	int cal_id, ret = 0, buf_size;
	void *cal_vaddr = NULL;
	uint32_t phy_addr;
	int dyn_header_size = 0;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (data_size != sizeof(struct SneceContent)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}

	/* update cal info */
	if (copy_from_user(&cal_data_t, data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EFAULT;
	}

	/* get stream id by pcm id of hal set info */
	cal_data_t.param.stream = xr_audio_calibration_get_stream_id(cal_data_t.param.stream);
	if (cal_data_t.param.stream == 0xffff)
		return -EFAULT;

	AUD_LOG_INFO(AUD_COMM, "stream:0x%x,port:%d.", cal_data_t.param.stream,
		cal_data_t.param.port);

	if (!cal_data_t.piplelineAddr) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (copy_from_user(&buffer_head, cal_data_t.piplelineAddr, sizeof(buffer_head))) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy addr info from user.");
		return -EFAULT;
	}

	for (int i = 0; i < ARRAY_SIZE(buffer_head); i++)
		AUD_LOG_DBG(AUD_COMM, "i=%d 0x%llx", i, buffer_head[i]);

	for (cal_id = 0; cal_id < CALI_PARA_POS_MAX; cal_id++) {
		if (buffer_head[cal_id])
			break;
	}

	if (cal_id == CALI_PARA_POS_MAX) {
		AUD_LOG_ERR(AUD_COMM, "head addr error from user.");
		return -EFAULT;
	}
	buf_size = (uint32_t)buffer_head[cal_id + 4];
	dyn_header_size = sizeof(struct xml_info_t) + sizeof(int32_t);

	cal_vaddr = xr_audio_memory_alloc(CAL_DYNAMIC_MEM, audio_tool_misc.parent, &phy_addr, buf_size);
	if (!cal_vaddr) {
		AUD_LOG_ERR(AUD_COMM, "alloc dyn cal memory failure.");
		return -1;
	}

	if (buf_size > dyn_header_size) {
		if (copy_from_user(cal_vaddr, (void *)buffer_head[cal_id], dyn_header_size)) {
			AUD_LOG_ERR(AUD_COMM, "cannot copy xml info from user.");
			xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, buf_size, cal_vaddr, phy_addr);
			return -EFAULT;
		}
	} else {
		AUD_LOG_ERR(AUD_COMM, "buf size:%d error dyn_header_size:%d", buf_size, dyn_header_size);
		xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, buf_size, cal_vaddr, phy_addr);
		return -EFAULT;
	}

	ret = xr_audio_calibration_get_cal_common(&cal_data_t, phy_addr, buf_size, NULL);
	if (copy_to_user((void *)buffer_head[cal_id], cal_vaddr, buf_size)) {
		AUD_LOG_ERR(AUD_COMM, "Cannot copy para to user.");
		xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, buf_size, cal_vaddr, phy_addr);
		return -EFAULT;
	}

	xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_tool_misc.parent, buf_size, cal_vaddr, phy_addr);
	AUD_LOG_DBG(AUD_COMM, "exit success");
	return 0;
}
/************************************************************************
 * function: xr_audio_calibration_set_cal
 * description: set cal param
 * parameter:
 *		tool_type	: log dump type
 *		data_size	: data_size
 *		data		: data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_calibration_set_cal(int32_t tool_type,
	size_t data_size, void *data, bool dyn_flag)
{
	struct cal_data_list_node *cal_data_node = NULL;
	struct SneceContent cal_data_t;
	uint64_t buffer_head[8] = {0};
	int cal_id, ret = 0;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;

	if (!data) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (data_size != sizeof(struct SneceContent)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size:%zu.", data_size);
		return -EFAULT;
	}
#ifdef ATRACE_MACRO
	AUD_TRACE("enter.");
#endif

	/* update cal info */
	if (copy_from_user(&cal_data_t, data, data_size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EFAULT;
	}

	/* get stream id by pcm id of hal set info */
	cal_data_t.param.stream = xr_audio_calibration_get_stream_id(cal_data_t.param.stream);
	if (cal_data_t.param.stream == 0xffff)
		return -EFAULT;

	AUD_LOG_DBG(AUD_COMM, "stream:0x%x,port:%d.", cal_data_t.param.stream,
		cal_data_t.param.port);

	if (!cal_data_t.piplelineAddr) {
		AUD_LOG_ERR(AUD_COMM, "Invalid user data.");
		return -EFAULT;
	}

	if (copy_from_user(&buffer_head, cal_data_t.piplelineAddr, sizeof(buffer_head))) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy addr info from user.");
		return -EFAULT;
	}

	if (!buffer_head[4] && !buffer_head[5] && !buffer_head[6] && !buffer_head[7]) {
		AUD_LOG_DBG(AUD_COMM, "buffer_head[4-7] all zero, skip.");
		return 0;
	}

	cal_data_node = kzalloc(sizeof(struct cal_data_list_node), GFP_KERNEL);
	if (!cal_data_node) {
		AUD_LOG_DBG(AUD_COMM, "alloc cal data node failure.");
		return -ENOMEM;
	}

	cal_data_node->tool_type = tool_type;
	cal_data_node->stream = cal_data_t.param.stream;
	cal_data_node->port = cal_data_t.param.port;
	/* fill cal data node info */
	for (cal_id = 0; cal_id < CALI_PARA_POS_MAX; cal_id++) {
		cal_data_node->cal_data[cal_id].stream = cal_data_t.param.stream;
		cal_data_node->cal_data[cal_id].port = cal_data_t.param.port;
		cal_data_node->cal_data[cal_id].update_flag = cal_data_t.param.update_flag;

		if (!dyn_flag)
			cal_data_node->cal_data[cal_id].phy_addr = pdata->ker_paddr +
				buffer_head[cal_id] - pdata->user_vaddr;
		else
			cal_data_node->cal_data[cal_id].phy_addr = 0;

		cal_data_node->cal_data[cal_id].vir_addr = buffer_head[cal_id];
		cal_data_node->cal_data[cal_id].info.type = dyn_flag;
		cal_data_node->cal_data[cal_id].info.pos = cal_id;
		cal_data_node->cal_data[cal_id].info.size = (uint32_t)buffer_head[cal_id + 4];

		struct cal_param_info *tmp = &cal_data_node->cal_data[cal_id];

		AUD_LOG_DBG(AUD_COMM, "%d %d %d v:0x%llx p:0x%x type:%d %d size:%d",
			tmp->stream, tmp->port, tmp->update_flag, tmp->vir_addr, tmp->phy_addr, tmp->info.type,
			tmp->info.pos, tmp->info.size);
	}

	/* del duplicate cal */
	xr_audio_calibration_duplicate_del(cal_data_node);

	/* alloc cal memory */
	ret = xr_audio_calibration_store(cal_data_node);

	mutex_lock(&pdata->cal_list_lock);
	/* add data node to tail of list */
	list_add_tail(&cal_data_node->data_list, &pdata->cal_data_list);
	mutex_unlock(&pdata->cal_list_lock);
	/* set tuning cal*/
	xr_audio_calibration_tuning_cal_set(cal_data_t.param.stream, cal_data_t.param.port);

#ifdef ATRACE_MACRO
	AUD_TRACE("exit.");
#endif
	return ret;
}

static int xr_audio_calibration_open(struct inode *inode, struct file *f)
{
	AUD_LOG_DBG(AUD_COMM, "enter.");

	return 0;
}

static int xr_audio_calibration_mmap(struct file *filp, struct vm_area_struct *vma)
{
	unsigned long start = (unsigned long)vma->vm_start;
	unsigned long size = (unsigned long)(vma->vm_end - vma->vm_start);
	struct xr_audio_memlayout *pdata = xr_audio_memory_pdata_get();
	int __maybe_unused dev_type = get_device_snd_type();

	calibration_pdata_g.ker_paddr = AUDIO_CAL_MEM(pdata->base_addr, dev_type);

	AUD_LOG_DBG(AUD_COMM, "enter size=%lu k", size/1024);

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	if (size > CAL_LEN(dev_type) || remap_pfn_range(vma, start, calibration_pdata_g.ker_paddr >> PAGE_SHIFT, size, vma->vm_page_prot)) {

		AUD_LOG_ERR(AUD_COMM, "remap_pfn_range failed");
		calibration_pdata_g.user_vaddr = 0;
		calibration_pdata_g.ker_paddr = 0;
		return -EAGAIN;
	}

	calibration_pdata_g.user_vaddr = start;

	AUD_LOG_DBG(AUD_COMM, "user_vaddr=0x%llx ker_paddr=0x%x",
		calibration_pdata_g.user_vaddr, calibration_pdata_g.ker_paddr);

	return 0;
}

static void xr_calibration_mem_free(void *priv)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct cal_memory_list_node *memory_node = NULL;
	struct list_head *ptr, *next;

	/* free calibration mem */
	mutex_lock(&pdata->memory_list_lock);
	if (list_empty(&pdata->cal_memory_list)) {
		mutex_unlock(&pdata->memory_list_lock);
		AUD_LOG_INFO(AUD_COMM, "none cal memory list");
		return;
	}

	/* get data node */
	list_for_each_safe(ptr, next, &pdata->cal_memory_list) {
		memory_node = list_entry(ptr, struct cal_memory_list_node, data_list);

		if ((!memory_node->vir_addr) || (!memory_node->phy_addr) ||
			!memory_node->size) {
			mutex_unlock(&pdata->memory_list_lock);
			return;
		}

		AUD_LOG_DBG(AUD_COMM, "v_addr:0x%llx p_addr=0x%llx size %hu",
			(uint64_t)memory_node->vir_addr, (uint64_t)memory_node->phy_addr,
			memory_node->size);

		xr_audio_memory_free(CAL_DYNAMIC_MEM, audio_calibration_misc.parent, memory_node->size,
			(void *)memory_node->vir_addr, memory_node->phy_addr);
		list_del(&memory_node->data_list);
		/* free data node resource */
		kfree(memory_node);
	}
	mutex_unlock(&pdata->memory_list_lock);

}

static int xr_audio_calibration_release(struct inode *inode, struct file *f)
{
	void *priv = NULL;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;
	struct list_head *ptr, *next;
	struct cal_data_list_node *cal_node = NULL;

	xr_calibration_mem_free(priv);

	mutex_lock(&pdata->cal_list_lock);
	if (!list_empty(&pdata->cal_data_list)) {

		list_for_each_safe(ptr, next, &pdata->cal_data_list) {
			cal_node = list_entry(ptr, struct cal_data_list_node, data_list);
				list_del(&cal_node->data_list);
				/* free data node resource */
				kfree(cal_node);
		}
	}
	mutex_unlock(&pdata->cal_list_lock);

	AUD_LOG_DBG(AUD_COMM, "release exit.");
	return 0;
}


static int xr_audio_calibration_ioctl_common(unsigned long arg, struct aud_tool_context **data)
{
	int ret = 0;
	int32_t size;
	void __user *argp = (void __user *)arg;

	if (copy_from_user(&size, argp, sizeof(size))) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EINVAL;
	}

	if (size != sizeof(struct aud_tool_context)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size sent to driver: %d, min size is %lu.",
			size, sizeof(struct aud_tool_context));
		return -EINVAL;
	}

	*data = kmalloc(size, GFP_KERNEL);
	if (*data == NULL)
		return -ENOMEM;

	if (copy_from_user(*data, argp, size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy data from user.");
		ret = -EFAULT;
		goto err;
	}

	if (((*data)->tool_hdr.tool_type !=  TOOL_TYPE_PIPE_PARAM) &&
		((*data)->tool_hdr.tool_type != TOOL_TYPE_AUDIF_PARAM) &&
		((*data)->tool_hdr.tool_type != TOOL_TYPE_TOPO_MAP_PARAM) &&
		((*data)->tool_hdr.tool_type != TOOL_TYPE_DYN_PARAM)) {
		AUD_LOG_ERR(AUD_COMM, "cal type %d is Invalid!",
			(*data)->tool_hdr.tool_type);
		ret = -EINVAL;
		goto err;
	}

	AUD_LOG_DBG(AUD_COMM, "size:%d,type:%d,tool data size:%d",
		size, (*data)->tool_hdr.tool_type, (*data)->tool_data.tool_size);

	return 0;
err:
	kfree(*data);
	*data = NULL;
	return ret;
}

static long xr_audio_calibration_ioctl(struct file *f,
		unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	struct aud_tool_context *data = NULL;
	int type = get_device_snd_type();

	AUD_LOG_DBG(AUD_COMM, "audio calibration ioctl cmd:%d enter.", _IOC_NR(cmd));
	if (!arg) {
		AUD_LOG_ERR(AUD_COMM, "Invalid data pointer.");
		return -EINVAL;
	}

	switch (cmd) {
	case XR_GET_CALIBRATION:
		ret = xr_audio_calibration_ioctl_common(arg, &data);
		if (ret == 0)
			ret = xr_audio_calibration_get_cal(data->tool_hdr.tool_type,
						data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	case XR_SET_CALIBRATION:
		ret = xr_audio_calibration_ioctl_common(arg, &data);
		if (ret == 0)
			ret = xr_audio_calibration_set_cal(data->tool_hdr.tool_type,
						data->tool_data.tool_size, data->tool_data.tool_data, 1);
		break;
	case XR_SET_STATIC_CALIBRATION:
		ret = xr_audio_calibration_ioctl_common(arg, &data);
		if (ret == 0)
			ret = xr_audio_calibration_set_cal(data->tool_hdr.tool_type,
						data->tool_data.tool_size, data->tool_data.tool_data, 0);
		break;
	case XR_GET_DEVICE_SND_TYPE:
		if (put_user(type, (uint32_t __user *)arg))
			ret = -EFAULT;
		break;
	case XR_SET_CONFIG_INFO:
		ret = xr_acore_ctrl_info_set(arg);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "ctrl info fail.");
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "ioctl cmd:%d not found.", _IOC_NR(cmd));
		ret = -EINVAL;
		break;
	}

	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "calibration_set_cal failed.");
	}

	kfree(data);
	return ret;
}

static const struct file_operations audio_calibration_fops = {
	.owner = THIS_MODULE,
	.open = xr_audio_calibration_open,
	.mmap = xr_audio_calibration_mmap,
	.release = xr_audio_calibration_release,
	.unlocked_ioctl = xr_audio_calibration_ioctl,
};

struct miscdevice audio_calibration_misc = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "xring_audio_cal",
	.fops	= &audio_calibration_fops,
};

void xr_calibration_init_pdata(void)
{
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;

	INIT_LIST_HEAD(&pdata->cal_data_list);
	INIT_LIST_HEAD(&pdata->cal_memory_list);
	mutex_init(&pdata->memory_list_lock);
	mutex_init(&pdata->cal_list_lock);
	mutex_init(&pdata->dyn_alog_lock);

	init_waitqueue_head(&pdata->cal_wait_que);
	atomic_set(&pdata->cal_wait, 0);

	init_waitqueue_head(&pdata->smartpa_wait_que);
	atomic_set(&pdata->smartpa_cal_wait, 0);

	pdata->user_vaddr = 0;
	pdata->ker_paddr = 0;
}

int xr_audio_calibration_init(struct device *dev)
{
	int ret = 0;
	struct recovery_ops *ops = NULL;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;

	ops = kzalloc(sizeof(struct recovery_ops), GFP_KERNEL);
	ops->pre_recovery = xr_calibration_mem_free;

	pdata->ssr_action = xr_adsp_ssr_register(ops, NULL);
	if (pdata->ssr_action == NULL)
		AUD_LOG_ERR(AUD_COMM, "audio calibration register adsp ssr action failed");

	ret = misc_register(&audio_calibration_misc);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio_calibration: misc_register fail, ret=%d.", ret);
		return -1;
	}

	xr_calibration_init_pdata();
	audio_calibration_misc.parent = dev;

	struct audio_ipc_drv_priv *ipc_drv = xr_audio_ipc_drv_get(AP_AUDIO_TO_DSP1);

	if (!ipc_drv) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver for core1!");
		return -1;
	}
	pdata->core1_ipc = ipc_drv;

	register_smartpa_algo_ops(xr_audio_cali_set_smartpa_algo, xr_audio_cali_get_smartpa_algo);
	sipa_register_algo_ops(xr_audio_cali_set_smartpa_algo, xr_audio_cali_get_smartpa_algo);
	return ret;
}

int xr_audio_calibration_exit(void)
{
	int ret = 0;
	struct audio_calibration_pdata *pdata = &calibration_pdata_g;

	if (pdata->ssr_action != NULL) {
		ret = xr_adsp_ssr_unregister(pdata->ssr_action);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "audio_calibration: xr_adsp_ssr_unregister fail, ret=%d.", ret);
			return -1;
		}
	}

	misc_deregister(&audio_calibration_misc);

	return ret;
}
