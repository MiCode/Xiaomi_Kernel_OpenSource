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
#include <linux/moduleparam.h>
#include <linux/time.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <linux/version.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/timer.h>
#include <asm/dma.h>
#include <linux/dma-mapping.h>
#include <linux/io.h>

#include <sound/hwdep.h>
#include <linux/of_device.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>

#include "xr-audio-log.h"
#include "xr-acore.h"
#include "xr-acd.h"
#include "xr-audio-nne.h"

#define DRV_NAME "xr-acd"
static struct xr_audio_acd acd_info = {0};

static struct snd_pcm_hardware xr_acd_hardware_listen = {
	.info =	(SNDRV_PCM_INFO_BLOCK_TRANSFER |
		 SNDRV_PCM_INFO_MMAP_VALID |
		 SNDRV_PCM_INFO_INTERLEAVED |
		 SNDRV_PCM_INFO_PAUSE |
		 SNDRV_PCM_INFO_RESUME),
	.formats = (SNDRV_PCM_FMTBIT_S16_LE |
		    SNDRV_PCM_FMTBIT_S24_LE |
		    SNDRV_PCM_FMTBIT_S32_LE),
	.rates = (SNDRV_PCM_RATE_16000 | SNDRV_PCM_RATE_48000 |
		  SNDRV_PCM_RATE_192000 | SNDRV_PCM_RATE_384000),
	.rate_min = 8000,
	.rate_max = 384000,
	.channels_min =	1,
	.channels_max =	8,
	.buffer_bytes_max = LISTEN_MAX_NUM_PERIODS *
			    LISTEN_MAX_PERIOD_SIZE,
	.period_bytes_min = LISTEN_MIN_PERIOD_SIZE,
	.period_bytes_max = LISTEN_MAX_PERIOD_SIZE,
	.periods_min = LISTEN_MIN_NUM_PERIODS,
	.periods_max = LISTEN_MAX_NUM_PERIODS,
	.fifo_size = 0,
};
int xr_acore_acd_vote(uint16_t sess_id, bool enable)
{
	int num = 0, ret = 0;

	if (enable) {
		num = atomic_inc_return(&acd_info.acd_vote_num);

		if (num == 1) {
			ret = xr_adsp_vote_register(sess_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power on failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d", num);
	} else {
		num = atomic_dec_return(&acd_info.acd_vote_num);

		if (num == 0) {
			ret = xr_adsp_vote_unregister(sess_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power off failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d", num);
	}

	return ret;

}
/************************************************************************
 * function: xr_acore_acd_event_status
 * description: acd load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_acd_event_status(struct acore_stream *ac_strm, uint32_t *event_data)
{
	int ret = 0;
	struct acore_client *aclient = xr_acore_get_acore_client();

	atomic_set(&ac_strm->event_wait, 1);

	if (atomic_read(&aclient->ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "return error, because of adsp ssr");
		return -1;
	}

	ret = wait_event_freezable(ac_strm->cmd_wait_que,
		!atomic_read(&ac_strm->event_wait));
	if (!ret) {
		*event_data = ac_strm->det_event;
		AUD_LOG_INFO_LIM(AUD_CORE, "rec_event is %d", ac_strm->det_event);
	}
	AUD_LOG_DBG(AUD_CORE, "wait_event_freezable = %d", ret);
	return ret;
}

/************************************************************************
 * function: xr_acore_acd_load_module
 * description: acd load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_acd_load_module(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg acd_module_info_msg = {0};
	struct kws_module_info *tmp_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if (ac_strm->adsp_sc_t != ADSP_SCENE_ACD_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	/* fill message */
	acd_module_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	acd_module_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	acd_module_info_msg.header.cmd_id = ADSP_ACD_CTRL;
	acd_module_info_msg.header.func_id = ADSP_KWS_CTRL_LOAD_MODEL;

	acd_module_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	acd_module_info_msg.header.result = 0;

	tmp_info = (struct kws_module_info *)&acd_module_info_msg.data[0];

	memcpy(tmp_info, module_info, sizeof(struct kws_module_info));
	AUD_LOG_INFO(AUD_CORE, "send acd_module info num=%d id=%d size=%d addr=%llx",
				tmp_info->model_num, tmp_info->model_id,
				tmp_info->model_size, tmp_info->model_addr);

	ret = xr_acore_message_send((struct xring_aud_msg *)&acd_module_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send acd_module info failure.");
		return ret;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_acd_unload_module
 * description: acd load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_acd_unload_module(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg acd_module_info_msg = {0};
	struct kws_module_info *tmp_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_ACD_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	ac_strm->det_event = VT_RET_VAL;
	atomic_set(&ac_strm->event_wait, 0);
	wake_up(&ac_strm->cmd_wait_que);

	/* fill message */
	acd_module_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	acd_module_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	acd_module_info_msg.header.cmd_id = ADSP_ACD_CTRL;
	acd_module_info_msg.header.func_id = ADSP_KWS_CTRL_UNLOAD_MODEL;

	acd_module_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	acd_module_info_msg.header.result = 0;

	tmp_info = (struct kws_module_info *)&acd_module_info_msg.data[0];

	memcpy(tmp_info, module_info, sizeof(struct kws_module_info));
	AUD_LOG_INFO(AUD_CORE, "send acd_module info cmdid=%d funid=%d num=%d id=%d size=%d addr=%llx",
				acd_module_info_msg.header.cmd_id, acd_module_info_msg.header.func_id,
				tmp_info->model_num, tmp_info->model_id,
				tmp_info->model_size, tmp_info->model_addr);

	ret = xr_acore_message_send((struct xring_aud_msg *)&acd_module_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send del_acd_module info failure.");
		return ret;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_acd_start_rec
 * description: acd start rec on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_acd_start_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = EOK;
	struct xring_aud_msg acd_start_rec_msg = {0};

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	atomic_set(&ac_strm->start_rec_wait, 1);
	atomic_set(&ac_strm->put_block_no, 0);
	atomic_set(&ac_strm->rel_block_no, 0);

	/* fill scene startup message */
	acd_start_rec_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	acd_start_rec_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	acd_start_rec_msg.header.cmd_id = ADSP_ACD_CTRL;
	acd_start_rec_msg.header.func_id = ADSP_KWS_CTRL_START_RECOGNITION;

	acd_start_rec_msg.header.len = sizeof(struct xring_aud_msg_header);
	acd_start_rec_msg.header.result = 0;

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&acd_start_rec_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "send start message failure.");
		ret = -EINVAL;
	}

	ret = wait_event_timeout(ac_strm->cmd_wait_que,
				!atomic_read(&ac_strm->start_rec_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&ac_strm->start_rec_wait)) {
		//ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout start rec timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->start_rec_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "start rec success");
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_acd_stop_rec
 * description: acd stop rec on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_acd_stop_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg acd_stop_rec_msg = {0};

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if (ac_strm->adsp_sc_t != ADSP_SCENE_ACD_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}
	atomic_set(&ac_strm->stop_rec_wait, 1);

	/*vote adsp poweron*/
	int num = atomic_inc_return(&acd_info.acd_vote_num);

	if (num == 1) {
		ret = xr_adsp_vote_register(ac_strm->sess_id);
		if (ret < 0)
			AUD_LOG_ERR(AUD_CORE, "vt vote adsp power on failed.");
	} else
		AUD_LOG_INFO(AUD_CORE, "acd_vote_num:%d", num);

	/* fill message */
	acd_stop_rec_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	acd_stop_rec_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	acd_stop_rec_msg.header.cmd_id = ADSP_ACD_CTRL;
	acd_stop_rec_msg.header.func_id = ADSP_KWS_CTRL_STOP_RECOGNITION;

	acd_stop_rec_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	acd_stop_rec_msg.header.result = 0;

	ret = xr_acore_message_send((struct xring_aud_msg *)&acd_stop_rec_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send acd stop rec failure.");
		return ret;
	}
	ret = wait_event_timeout(ac_strm->cmd_wait_que,
				!atomic_read(&ac_strm->stop_rec_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&ac_strm->stop_rec_wait)) {
		ret = EOK;
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout stop rec timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->stop_rec_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "stop rec success");
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_set_acd_flag
 * description: set acd_flag
 * parameter:
 *		ac_strm : stream instance

 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_set_acd_flag(struct acore_stream *ac_strm)
{
	int ret = 0;
	struct xring_aud_msg event_msg = {0};

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	event_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	event_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	event_msg.header.cmd_id = ADSP_ACD_CTRL;
	event_msg.header.func_id = ADSP_KWS_CTRL_VT_FCA_FLAG;
	event_msg.header.len = sizeof(struct xring_aud_msg_header);
	event_msg.header.result = 0;

	ret = xr_acore_message_send((struct xring_aud_msg *)&event_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send event failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_acd_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
void xr_acore_acd_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;
	struct rsp_payload pay_load = {0};

	int cb_flag = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
	switch (func_id) {
	case ADSP_KWS_CTRL_START_RECOGNITION:

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) START RSP.", ac_strm->sess_id);

		pay_load.opCode = OP_START;
		atomic_set(&ac_strm->start_rec_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		cb_flag = 1;
		/*vote adsp poweroff*/
		int num = atomic_dec_return(&acd_info.acd_vote_num);

		if (num == 0)
			xr_adsp_vote_unregister(ac_strm->sess_id);
		else
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) acd_vote_num:%d", ac_strm->sess_id, num);

		break;
	case ADSP_KWS_CTRL_STOP_RECOGNITION:

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) STOP RSP.", ac_strm->sess_id);

		atomic_set(&ac_strm->stop_rec_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);
		break;
	case ADSP_KWS_CTRL_EVT_REPORT:

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) EVENT RSP.", ac_strm->sess_id);

		if (ac_strm->adsp_sc_t == ADSP_SCENE_ACD_RECORD) {
			struct adsp_data_buf_info *rsp_data = (struct adsp_data_buf_info *)&sc_msg->data[0];
			struct wakeup_source *event_ws = xr_acore_get_wakeup_source();

			if (sc_msg->header.result != RSP_MSG_OK) {
				AUD_LOG_DBG_LIM(AUD_CORE, "sess(0x%x) event report fail.", ac_strm->sess_id);
				/* update stream state */
				ac_strm->state = ACORE_STATE_PREPARE;

				pay_load.payload.result = 0xFF;
			}

			/*wakeup 200ms*/
			__pm_wakeup_event(event_ws, EVENT_WAKEUP_TIMEOUT);
			AUD_LOG_DBG(AUD_CORE, "wakeup event 200ms");
			ac_strm->det_event = rsp_data->len;
			pay_load.opCode = OP_START;
			atomic_set(&ac_strm->event_wait, 0);
			wake_up(&ac_strm->cmd_wait_que);

			AUD_LOG_DBG(AUD_CORE, "acd event RSP. wait=%d.", atomic_read(&ac_strm->event_wait));
		}
		break;
	case ADSP_KWS_CTRL_LOAD_MODEL:
	case ADSP_KWS_CTRL_UNLOAD_MODEL:
		break;
	case ADSP_KWS_CTRL_VT_FCA_FLAG:
		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) SET FLAG RSP.", ac_strm->sess_id);

		atomic_set(&ac_strm->vt_fca_flag_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);
		break;
	default:
		AUD_LOG_DBG_LIM(AUD_CORE, "unexpect func_id(%d).", func_id);
		break;
	}

	if (cb_flag && ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, pay_load);

	AUD_LOG_DBG_LIM(AUD_CORE, "exit");
}

static int xr_acd_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_acd *acd_prtd = &acd_info;

	substream->wait_time = PCM_WAIT_TIME;
	acd_prtd->substream = substream;
	runtime->hw = xr_acd_hardware_listen;
	runtime->private_data = acd_prtd;
	mutex_init(&acd_prtd->acd_lock);

	return ret;
}

static int xr_acd_prepare(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_acd *acd_prtd = runtime->private_data;
	struct buf_blk p_buf;

	acd_prtd->pcm_size = snd_pcm_lib_buffer_bytes(substream);
	acd_prtd->pcm_count = snd_pcm_lib_period_bytes(substream);
	acd_prtd->pcm_irq_pos = 0;
	/* rate and channels are sent to audio driver */
	acd_prtd->samp_rate = runtime->rate;
	acd_prtd->channel_mode = runtime->channels;
	switch (runtime->format) {
	case SNDRV_PCM_FORMAT_S32_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_S24_3LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_S16_LE:
	default:
		bits_per_sample = 16;
		break;
	}
	st_format.samples = runtime->rate;
	st_format.channels = runtime->channels;
	st_format.bit_width = bits_per_sample;
	st_format.codec_type = 0;
	smem.vir_addr = runtime->dma_area;
	smem.p_addr = runtime->dma_addr;
	smem.periods_size = runtime->period_size;
	smem.periods_num = runtime->periods;
	ret = xr_acore_startup(acd_prtd->session_id, st_format, smem);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
		return ret;
	}

	AUD_LOG_DBG(AUD_SOC, "dma_addr = 0x%llx, dma_area=0x%llx",
		runtime->dma_addr, (uint64_t)runtime->dma_area);
	p_buf.vir_addr = runtime->dma_area;
	p_buf.phy_addr = runtime->dma_addr;
	p_buf.result = 0;
	p_buf.size = runtime->period_size * runtime->periods *
		runtime->channels * bits_per_sample / 8;
	ret = xr_acore_capture_copy(acd_prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore capture copy failed %d", ret);
		return ret;
	}
	return ret;

}

static int xr_acd_copy(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, struct iov_iter *iter,
			 unsigned long bytes)
{
	return 0;
}

static snd_pcm_uframes_t xr_acd_pointer(struct snd_soc_component *component,
				     struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_acd *acd_prtd = runtime->private_data;

	if (acd_prtd->pcm_irq_pos >= acd_prtd->pcm_size)
		acd_prtd->pcm_irq_pos = 0;

	return bytes_to_frames(runtime, (acd_prtd->pcm_irq_pos));
}

static int xr_acd_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_acd *acd_prtd = runtime->private_data;
	struct snd_dma_buffer *dma_buf = &substream->dma_buffer;

	acd_prtd->session_id = get_pcm_session_id(substream);/*get session id*/
	dma_buf->bytes = params_buffer_bytes(params);/*valid data size*/
	dma_buf->area = xr_audio_memory_alloc(PCM_MEM, component->dev, &dma_buf->addr, dma_buf->bytes);
	if (dma_buf->area == NULL) {
		AUD_LOG_ERR(AUD_SOC, "v_addr=0x%llx p_addr=0x%llx",
			(uint64_t)dma_buf->area, dma_buf->addr);
		return -ENOMEM;
	}
	snd_pcm_set_runtime_buffer(substream, &substream->dma_buffer);
	ret = xr_acore_register(acd_prtd->session_id, NULL, acd_prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}
	atomic_inc(&acd_info.acd_vote_num);
	return ret;
}

static int xr_acd_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	int ACD_cmd = ACD_CMD_INVALID;

	AUD_LOG_INFO(AUD_SOC, "cmd = %d", cmd);

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
		break;
	case SNDRV_PCM_TRIGGER_SUSPEND:
	case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
		ACD_cmd = ACD_CMD_PORT_SUSPEND;
		break;
	case SNDRV_PCM_TRIGGER_RESUME:
	case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:
		ACD_cmd = ACD_CMD_PORT_RESUME;
		break;
	case SNDRV_PCM_TRIGGER_STOP:
		break;
	default:
		ACD_cmd = ACD_CMD_INVALID;
		AUD_LOG_ERR(AUD_SOC,
			"unhandled trigger cmd %d\n", cmd);
		break;
	}

	if (ACD_cmd != ACD_CMD_INVALID) {
		/*record/vioce etc ,ACD suspend or resume*/
		/*TODO*/
	}
	return ret;
}

static int xr_acd_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_acd *acd_prtd = runtime->private_data;
	struct stream_params s_param;

	AUD_LOG_DBG(AUD_SOC, "sess_id = 0x%x,bytes=%lu, addr= 0x%llx,area = 0x%llx\n",
			acd_prtd->session_id, runtime->dma_bytes,
			runtime->dma_addr, (uint64_t)runtime->dma_area);
	memset(&s_param, 0x0, sizeof(struct stream_params));
	if (acd_info.start_flag) {
		s_param.type = SNDRV_ACD_STOP_RECOGNITION;
		ret = xr_acore_set_params(acd_prtd->session_id, &s_param);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "stop rec failed");
	}
	ret = xr_acore_unregister(acd_prtd->session_id);
	int num = atomic_dec_return(&acd_info.acd_vote_num);

	AUD_LOG_INFO(AUD_CORE, "acd_vote_num:%d", num);

	xr_audio_memory_free(PCM_MEM, component->dev, runtime->dma_bytes,
							runtime->dma_area, runtime->dma_addr);
//	kfree(acd_prtd);
	return ret;
}

static int xr_acd_hwdep_ioctl(struct snd_hwdep *hw, struct file *file,
			       unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	uint32_t det_status = 0;
	struct stream_params s_param;

	if (!hw) {
		AUD_LOG_ERR(AUD_SOC, "HW is NULL");
		return -1;
	}
	struct snd_pcm *pcm = hw->private_data;

	if (!pcm || !&pcm->streams[SNDRV_PCM_STREAM_CAPTURE] || !pcm->streams[SNDRV_PCM_STREAM_CAPTURE].substream) {
		AUD_LOG_ERR(AUD_SOC, "pcm substream is NULL");
		return -1;
	}

	struct snd_pcm_substream *substream = pcm->streams[SNDRV_PCM_STREAM_CAPTURE].substream;
	struct snd_pcm_runtime *runtime = substream->runtime;

	if (!runtime || !runtime->private_data) {
		AUD_LOG_ERR(AUD_SOC, "runtime is NULL");
		return -1;
	}

	struct xr_audio_acd *acd_prtd = runtime->private_data;

	memset(&s_param, 0x0, sizeof(struct stream_params));

	AUD_LOG_INFO(AUD_CORE, "cmd:%u", cmd);

	switch (cmd) {
	case SNDRV_ACD_LOAD_MODULE:{
			struct kws_module_info kws_module_info = {0};

			if (copy_from_user(&kws_module_info, (void *)arg,
				   sizeof(kws_module_info))) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed\n");
				ret = -EINVAL;
				return ret;
			}
			s_param.type = PARAMS_SET_ACD_MODULE_INFO;
			s_param.params.module_info = kws_module_info;
			ret = xr_acore_set_params(acd_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "xr_acore_set_params failed.");
				return ret;
			}
		}
			break;
	case SNDRV_ACD_UNLOAD_MODULE:{
			struct kws_module_info kws_module_info = {0};

			AUD_LOG_DBG(AUD_SOC, "SNDRV_VA_UNLOAD_MODULE ");
			if (copy_from_user(&kws_module_info, (void *)arg,
				   sizeof(kws_module_info))) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed.");
				ret = -EINVAL;
				return ret;
			}
			s_param.type = PARAMS_DEL_ACD_MODULE_INFO;
			s_param.params.module_info = kws_module_info;
			ret = xr_acore_set_params(acd_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "xr_acore_set_params failed.");
				return ret;
			}
		}
			break;
	case SNDRV_ACD_START_RECOGNITION:{
			acd_info.start_flag = true;
			s_param.type = PARAMS_ACD_START_RECOGNITON;

			ret = xr_acore_set_params(acd_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "start rec failed");
				return ret;
			}
		}
			break;
	case SNDRV_ACD_STOP_RECOGNITION:{
			acd_info.start_flag = false;
			s_param.type = PARAMS_ACD_STOP_RECOGNITON;

			ret = xr_acore_set_params(acd_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "stop rec failed");
				return ret;
			}
		}
		break;
	case SNDRV_ACD_WAIT_EVENT:{
			s_param.type = PARAMS_ACD_EVENT_STATUS;

			ret = xr_acore_get_params(acd_prtd->session_id, &s_param);
			if (ret >= 0) {
				det_status = s_param.params.value;
				AUD_LOG_DBG(AUD_SOC, "det_status=%d", det_status);
				put_user(det_status, (uint32_t __user *)arg);
			} else
				AUD_LOG_ERR(AUD_SOC, "wait event failed");
		}
			break;
	default:
			AUD_LOG_INFO(AUD_SOC, "unsupport cmd");
			break;
	}
	return ret;
}

#ifdef CONFIG_COMPAT
static int xr_acd_hwdep_compat_ioctl(struct snd_hwdep *hw,
				      struct file *file,
				      unsigned int cmd,
				      unsigned long arg)
{
	/* we only support mmap fd. Handling is common in both modes */
	return xr_acd_hwdep_ioctl(hw, file, cmd, arg);
}
#else
static int xr_acd_hwdep_compat_ioctl(struct snd_hwdep *hw,
				      struct file *file,
				      unsigned int cmd,
				      unsigned long arg)
{
	return -EINVAL;
}
#endif

static int xr_acd_add_hwdep_dev(struct snd_soc_pcm_runtime *runtime)
{
	struct snd_hwdep *hwdep;
	int rc;
	char id[] = "acd_NN";

	rc = snd_hwdep_new(runtime->card->snd_card,
			   &id[0],
			   runtime->pcm->device,
			   &hwdep);
	if (!hwdep || rc < 0) {
		AUD_LOG_ERR(AUD_SOC, "hwdep intf failed to create %s - hwdep\n", id);
		return rc;
	}

	// hwdep->iface = SNDRV_HWDEP_IFACE_AUDIO_BE; /* for lack of a FE iface */
	hwdep->private_data = runtime->pcm; /* of type struct snd_pcm */
	hwdep->ops.ioctl = xr_acd_hwdep_ioctl;
	hwdep->ops.ioctl_compat = xr_acd_hwdep_compat_ioctl;
	return 0;
}

int xr_acd_new(struct snd_soc_component *component,
			     struct snd_soc_pcm_runtime *rtd)
{
	// struct snd_card *card = rtd->card->snd_card;
	// struct snd_pcm *pcm = rtd->pcm;
	int ret = 0;

	ret = xr_acd_add_hwdep_dev(rtd);
	if (ret) {
		AUD_LOG_DBG(AUD_SOC, "Could not add hw dep node\n");
		return ret;
	}
	return ret;
}

void xr_acd_set_params(int flag)
{
	struct stream_params strm_param = {0};
	int ret = 0;

	strm_param.params.value = acd_info.acd_flag;
	strm_param.type = PARAMS_SET_ACD_FLAG;
	ret = xr_acore_set_params(acd_info.session_id, &strm_param);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "fk acore set ACD flag failed");
}

static int xr_acd_flag_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = acd_info.acd_flag;
	return 0;
}

static int xr_acd_flag_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int acd_flag = 0;

	acd_flag = ucontrol->value.integer.value[0];

	if (acd_flag)
		acd_info.acd_flag = 1;
	else
		acd_info.acd_flag = 0;

	xr_acd_set_params(acd_info.acd_flag);

	return ret;
}

static int xr_acd_event_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = acd_info.acd_event;
	return 0;
}

static int xr_acd_event_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	struct acore_stream *ac_strm = NULL;

	acd_info.acd_event = ucontrol->value.integer.value[0];
	if (acd_info.acd_event) {
		ac_strm = xr_acore_stream_get(acd_info.session_id);
		if (ac_strm) {
			ac_strm->det_event = SNDRV_ACD_WAIT_EVENT;
			atomic_set(&ac_strm->event_wait, 0);
			wake_up(&ac_strm->cmd_wait_que);
			AUD_LOG_INFO(AUD_COMM, "wake up suc");
		} else
			AUD_LOG_ERR(AUD_COMM, "ac_strm == null err");
	}

	return ret;
}

static const struct snd_kcontrol_new xr_audio_acd_acd_controls[] = {
	SOC_SINGLE_EXT("enable Acd flag", SND_SOC_NOPM, 0, 1, 0,
		xr_acd_flag_get, xr_acd_flag_put),
	SOC_SINGLE_EXT("acd event", SND_SOC_NOPM, 0, 1, 0,
		xr_acd_event_get, xr_acd_event_put),
};

static int xr_acd_probe(struct snd_soc_component *component)
{
	snd_soc_add_component_controls(component, xr_audio_acd_acd_controls,
		ARRAY_SIZE(xr_audio_acd_acd_controls));
	return 0;
}


const struct snd_soc_component_driver xr_soc_acd_component = {
	.name			= DRV_NAME,
	.probe			= xr_acd_probe,
	.open			= xr_acd_open,
	.prepare		= xr_acd_prepare,
	.copy			= xr_acd_copy,
	.pointer		= xr_acd_pointer,
	.hw_params		= xr_acd_hw_params,
	.trigger		= xr_acd_trigger,
	.close			= xr_acd_close,
	.pcm_construct	= xr_acd_new,
};

static int xr_dev_acd_probe(struct platform_device *pdev)
{
	return snd_soc_register_component(&pdev->dev,
					&xr_soc_acd_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_dev_acd_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_dev_acd_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_acd_dt_match[] = {
	{.compatible = "xring,xr-acd-dsp"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_acd_dt_match);

static struct platform_driver xr_acd_driver = {
	.driver = {
		.name = "xr-acd-dsp",
		.owner = THIS_MODULE,
		.of_match_table = xr_acd_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_dev_acd_probe,
	.remove = xr_dev_acd_remove,
};

int __init xr_acd_init(void)
{

	return platform_driver_register(&xr_acd_driver);
}

void xr_acd_exit(void)
{
	platform_driver_unregister(&xr_acd_driver);
}

MODULE_DESCRIPTION("acd module platform driver");
MODULE_LICENSE("Dual BSD/GPL");
