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
#include "xr-lsm.h"
#define DRV_NAME "xr-lsm"

static struct xr_audio_lsm lsm_info = {0};

static struct snd_pcm_hardware xr_lsm_hardware_listen = {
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

char *vir_addr;

int xr_acore_kws_vote(uint16_t sess_id, bool enable)
{
	int num = 0, ret = 0;

	mutex_lock(&lsm_info.lsm_lock);
	if (enable) {
		num = atomic_inc_return(&lsm_info.kws_vote_num);

		if (num == 1) {
			ret = xr_adsp_vote_register(sess_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power on failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d", num);
	} else {
		num = atomic_dec_return(&lsm_info.kws_vote_num);

		if (num == 0) {
			ret = xr_adsp_vote_unregister(sess_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power off failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d", num);
	}
	mutex_unlock(&lsm_info.lsm_lock);

	return ret;

}
/************************************************************************
 * function: xr_acore_set_fca_event
 * description: set fca_event
 * parameter:
 *		ac_strm : stream instance

 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_fca_event(struct acore_stream *ac_strm)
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
	event_msg.header.cmd_id = ADSP_KWS_CTRL;
	event_msg.header.func_id = ADSP_KWS_CTRL_FCA_EVENT;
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
 * function: xr_acore_set_vt_fca_flag
 * description: set vt_fca_flag
 * parameter:
 *		ac_strm : stream instance
 *		flag	:  vt/fca flag
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_vt_fca_flag(struct acore_stream *ac_strm, uint8_t flag)
{
	int ret = 0;
	struct xring_aud_msg flag_msg = {0};
	uint8_t *vt_fca_flag = NULL;
	int num = 0;
	bool voted = false;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}
	AUD_LOG_INFO(AUD_CORE, "flag= %d", flag);

	/*vote power on for fca_flag when vt in low power*/
	if (lsm_info.kws_state == KWS_START_REC) {
		mutex_lock(&lsm_info.lsm_lock);
		num = atomic_inc_return(&lsm_info.kws_vote_num);
		voted = true;

		if (num == 1) {
			ret = xr_adsp_vote_register(ac_strm->sess_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power on failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d on", num);
		mutex_unlock(&lsm_info.lsm_lock);
	}

	atomic_set(&ac_strm->vt_fca_flag_wait, 1);

	/* fill message */
	flag_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	flag_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;

	if (ac_strm->adsp_sc_t == ADSP_SCENE_KWS_RECORD) {
		flag_msg.header.cmd_id = ADSP_KWS_CTRL;
		flag_msg.header.func_id = ADSP_KWS_CTRL_VT_FCA_FLAG;
	} else {
		flag_msg.header.cmd_id = ADSP_AUD_CTRL;
	}

	flag_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);

	vt_fca_flag = &flag_msg.data[0];
	*vt_fca_flag = flag;

	ret = xr_acore_message_send((struct xring_aud_msg *)&flag_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send flag failure.");
		goto out;
	}

	ret = wait_event_timeout(ac_strm->cmd_wait_que,
				!atomic_read(&ac_strm->vt_fca_flag_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&ac_strm->vt_fca_flag_wait)) {
		//ret = -EINVAL;
		AUD_LOG_INFO(AUD_CORE, "set vt_fca_flag timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->vt_fca_flag_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "set vt_fca_flag success");
	}

out:
	/*vote power off for fca_flag when vt in low power*/
	if (voted) {
		int unreg_ret;

		mutex_lock(&lsm_info.lsm_lock);
		num = atomic_dec_return(&lsm_info.kws_vote_num);

		if (num == 0) {
			unreg_ret = xr_adsp_vote_unregister(ac_strm->sess_id);
			if (unreg_ret < 0)
				AUD_LOG_ERR(AUD_CORE, "vt vote adsp power off failed.");
		} else
			AUD_LOG_INFO(AUD_CORE, "kws_vote_num:%d off", num);
		mutex_unlock(&lsm_info.lsm_lock);
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_kws_event_status
 * description: kws load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_kws_event_status(struct acore_stream *ac_strm, uint32_t *event_data)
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
 * function: xr_acore_kws_load_module
 * description: kws load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_kws_load_module(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg kws_module_info_msg = {0};
	struct kws_module_info *tmp_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if (ac_strm->adsp_sc_t != ADSP_SCENE_KWS_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	/* fill message */
	kws_module_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_module_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_module_info_msg.header.cmd_id = ADSP_KWS_CTRL;
	kws_module_info_msg.header.func_id = ADSP_KWS_CTRL_LOAD_MODEL;

	kws_module_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	kws_module_info_msg.header.result = 0;

	tmp_info = (struct kws_module_info *)&kws_module_info_msg.data[0];

	memcpy(tmp_info, module_info, sizeof(struct kws_module_info));
	AUD_LOG_INFO(AUD_CORE, "send kws_module info num=%d id=%d size=%d 0x%llx",
				tmp_info->model_num, tmp_info->model_id,
				tmp_info->model_size, tmp_info->model_addr);

	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_module_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send kws_module info failure.");
		return ret;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_kws_unload_module
 * description: kws load module on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_kws_unload_module(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg kws_module_info_msg = {0};
	struct kws_module_info *tmp_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_KWS_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	ac_strm->det_event = VT_RET_VAL;
	atomic_set(&ac_strm->event_wait, 0);
	wake_up(&ac_strm->cmd_wait_que);

	/* fill message */
	kws_module_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_module_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_module_info_msg.header.cmd_id = ADSP_KWS_CTRL;
	kws_module_info_msg.header.func_id = ADSP_KWS_CTRL_UNLOAD_MODEL;

	kws_module_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	kws_module_info_msg.header.result = 0;

	tmp_info = (struct kws_module_info *)&kws_module_info_msg.data[0];

	memcpy(tmp_info, module_info, sizeof(struct kws_module_info));
	AUD_LOG_INFO(AUD_CORE, "send kws_module info num=%d id=%d size=%d 0x%llx",
				tmp_info->model_num, tmp_info->model_id,
				tmp_info->model_size, tmp_info->model_addr);

	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_module_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send del_kws_module info failure.");
		return ret;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_kws_start_rec
 * description: kws start rec on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_kws_start_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = EOK;
	struct xring_aud_msg kws_start_rec_msg = {0};

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	atomic_set(&ac_strm->start_rec_wait, 1);
	atomic_set(&ac_strm->put_block_no, 0);
	atomic_set(&ac_strm->rel_block_no, 0);

	/* fill scene startup message */
	kws_start_rec_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_start_rec_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_start_rec_msg.header.cmd_id = ADSP_KWS_CTRL;
	kws_start_rec_msg.header.func_id = ADSP_KWS_CTRL_START_RECOGNITION;

	kws_start_rec_msg.header.len = sizeof(struct xring_aud_msg_header);
	kws_start_rec_msg.header.result = 0;

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_start_rec_msg);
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
 * function: xr_acore_kws_stop_rec
 * description: kws stop rec on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_kws_stop_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg kws_stop_rec_msg = {0};
	struct wakeup_source *event_ws = xr_acore_get_wakeup_source();

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_KWS_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}
	atomic_set(&ac_strm->stop_rec_wait, 1);

	/*vote adsp poweron*/
	xr_acore_kws_vote(ac_strm->sess_id, true);

	/* fill message */
	kws_stop_rec_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_stop_rec_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_stop_rec_msg.header.cmd_id = ADSP_KWS_CTRL;
	kws_stop_rec_msg.header.func_id = ADSP_KWS_CTRL_STOP_RECOGNITION;

	kws_stop_rec_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	kws_stop_rec_msg.header.result = 0;

	/*wakeup 100ms*/
	__pm_wakeup_event(event_ws, EVENT_WAKEUP_TIMEOUT/2);

	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_stop_rec_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send kws stop rec failure.");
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

int xr_acore_kws_custom_keyword(struct acore_stream *ac_strm, struct kws_module_info *module_info)
{
	int ret = 0;
	struct xring_aud_msg kws_keyword_rec_msg = {0};
	struct kws_module_info *tmp_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_KWS_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	/* fill message */
	kws_keyword_rec_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_keyword_rec_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_keyword_rec_msg.header.cmd_id = ADSP_KWS_CTRL;
	kws_keyword_rec_msg.header.func_id = ADSP_KWS_CTRL_CUSTOM_INVOKE;

	kws_keyword_rec_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct kws_module_info);
	kws_keyword_rec_msg.header.result = 0;

	tmp_info = (struct kws_module_info *)&kws_keyword_rec_msg.data[0];

	memcpy(tmp_info, module_info, sizeof(struct kws_module_info));
	AUD_LOG_INFO(AUD_CORE, "send kws_module info num=%d id=%d size=%d 0x%llx",
				tmp_info->model_num, tmp_info->model_id,
				tmp_info->model_size, tmp_info->model_addr);

	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_keyword_rec_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send kws custom keyword send failure.");
		return ret;
	}

	return 0;
}

/************************************************************************
 * function: xr_acore_kws_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
void xr_acore_kws_ctrl_handle(struct xring_aud_msg *sc_msg,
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
		xr_acore_kws_vote(ac_strm->sess_id, false);

		break;
	case ADSP_KWS_CTRL_STOP_RECOGNITION:

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) STOP RSP.", ac_strm->sess_id);

		atomic_set(&ac_strm->stop_rec_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);
		break;
	case ADSP_KWS_CTRL_EVT_REPORT:

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) scene id(%d) EVENT RSP.", ac_strm->sess_id, ac_strm->adsp_sc_t);

		if (ac_strm->adsp_sc_t == ADSP_SCENE_KWS_RECORD) {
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
			lsm_info.kws_state = KWS_DETECT;
			wake_up(&ac_strm->cmd_wait_que);

			AUD_LOG_DBG(AUD_CORE, "kws event RSP. wait=%d.", atomic_read(&ac_strm->event_wait));
		}
		break;
	case ADSP_KWS_CTRL_READ:
		if (ac_strm->adsp_sc_t == ADSP_SCENE_KWS_RECORD ||
			ac_strm->adsp_sc_t == ADSP_SCENE_ASR_RECORD) {
			int rel_blks, put_blks;
			struct buf_blk *bufinfo = (struct buf_blk *)&pay_load.payload.buf_info;
			struct adsp_data_buf_info *rsp_data =
				(struct adsp_data_buf_info *)&sc_msg->data[0];

			pay_load.opCode = OP_CAPTURE_COPY;
			bufinfo->phy_addr = (phys_addr_t)(rsp_data->phy_addr & 0xFFFFFFFF);
			bufinfo->result = sc_msg->header.result;
			if (bufinfo->result != RSP_MSG_OK) {
				bufinfo->size = 0;
				AUD_LOG_DBG_LIM(AUD_CORE, "sess(%d) read fail(%d).",
					ac_strm->adsp_sc_t, rsp_data->len);
			} else {
				bufinfo->size = rsp_data->len;

				/* update total length info */
				ac_strm->total_len += rsp_data->len;
			}
			rel_blks = atomic_read(&ac_strm->rel_block_no);
			put_blks = atomic_read(&ac_strm->put_block_no);
			AUD_LOG_DBG_LIM(AUD_CORE,
					"read done:id(0x%x) len(%d) blk(%d)(%d)",
					ac_strm->sess_id, rsp_data->len, rel_blks, put_blks);
				/* update callback flag */
				cb_flag = 1;
				atomic_inc(&ac_strm->rel_block_no);
		} else
			/* trigger read done callback driectly when scene is ultra */
			AUD_LOG_DBG_LIM(AUD_CORE, "adsp scene(%d) read done unexpected.",
				ac_strm->adsp_sc_t);
		break;
	case ADSP_KWS_CTRL_LOAD_MODEL:
	case ADSP_KWS_CTRL_UNLOAD_MODEL:
	case ADSP_KWS_CTRL_CUSTOM_INVOKE:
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

static void lsm_event_handler(uint16_t session_id, void *priv, struct rsp_payload payload)
{
	struct xr_audio_lsm *lsm_prtd = priv;
	struct snd_pcm_substream *substream = lsm_prtd->substream;
	struct rsp_payload ptrmem = payload;

	AUD_LOG_DBG_LIM(AUD_SOC, "opcode=%d,buf_info.size=%d,buf_info pa=%llu state=%d",
		ptrmem.opCode, ptrmem.payload.buf_info.size, ptrmem.payload.buf_info.phy_addr, lsm_info.kws_state);
	if (payload.opCode == OP_CAPTURE_COPY && lsm_info.kws_state == KWS_DETECT) {
		if (!substream || !substream->runtime ||
		    !substream->runtime->status) {
			AUD_LOG_ERR(AUD_SOC, "lsm: substream or runtime is NULL");
			return;
		}
		if (substream->runtime->status->state != SNDRV_PCM_STATE_RUNNING) {
			AUD_LOG_INFO(AUD_SOC, "lsm: not running, state=%d",
				substream->runtime->status->state);
			return;
		}

		atomic_set(&lsm_prtd->pcm_reset, 0);
		lsm_prtd->pcm_irq_pos += ptrmem.payload.buf_info.size;
		lsm_prtd->pa = ptrmem.payload.buf_info.phy_addr;
		lsm_prtd->size = ptrmem.payload.buf_info.size;
		snd_pcm_period_elapsed(substream);
	}
}

static int xr_lsm_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = &lsm_info;

	substream->wait_time = PCM_WAIT_TIME;
	lsm_prtd->substream = substream;
	runtime->hw = xr_lsm_hardware_listen;
	runtime->private_data = lsm_prtd;
	lsm_prtd->kws_state = KWS_IDEL;
	lsm_info.module_id = -1;
	return ret;
}

static int xr_lsm_prepare(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;
	struct buf_blk p_buf;

	lsm_prtd->pcm_size = snd_pcm_lib_buffer_bytes(substream);
	lsm_prtd->pcm_count = snd_pcm_lib_period_bytes(substream);
	lsm_prtd->pcm_irq_pos = 0;
	/* rate and channels are sent to audio driver */
	lsm_prtd->samp_rate = runtime->rate;
	lsm_prtd->channel_mode = runtime->channels;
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
	ret = xr_acore_startup(lsm_prtd->session_id, st_format, smem);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
		return ret;
	}

	AUD_LOG_DBG(AUD_SOC, "dma_addr = 0x%llx, dma_area=%p",
		runtime->dma_addr, runtime->dma_area);
	p_buf.vir_addr = runtime->dma_area;
	p_buf.phy_addr = runtime->dma_addr;
	p_buf.result = 0;
	p_buf.size = runtime->period_size * runtime->periods *
		runtime->channels * bits_per_sample / 8;
	ret = xr_acore_capture_copy(lsm_prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore capture copy failed %d", ret);
		return ret;
	}
	return ret;

}

static int xr_lsm_copy(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, struct iov_iter *iter,
			 unsigned long bytes)
{
	int ret = 0;
	struct buf_blk p_buf;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;

	if (atomic_read(&lsm_prtd->pcm_reset)) {
		AUD_LOG_INFO(AUD_SOC, "pcm reset in progress, abort copy");
		return -EAGAIN;
	}

	if (lsm_info.kws_state == KWS_DETECT) {
		pos = lsm_info.count;
		lsm_info.count += bytes;
		if (lsm_info.count >= substream->dma_buffer.bytes)
			lsm_info.count = 0;
	}

	p_buf.vir_addr = runtime->dma_area + pos;
	p_buf.phy_addr = runtime->dma_addr + pos;
	p_buf.size = bytes;
	p_buf.result = 0;

	AUD_LOG_DBG_LIM(AUD_SOC, "read %lu bytes of buffer from adsp %p ", bytes, p_buf.vir_addr);

	if (copy_to_iter(p_buf.vir_addr, bytes, iter) != bytes) {
		ret = -EFAULT;
		AUD_LOG_ERR(AUD_SOC, "copy_to_iter failed");
		return ret;
	}
	ret = xr_acore_capture_copy(lsm_prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore capture copy failed %d", ret);
		return ret;
	}
	return ret;
}

static snd_pcm_uframes_t xr_lsm_pointer(struct snd_soc_component *component,
				     struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;

	if (lsm_prtd->pcm_irq_pos >= lsm_prtd->pcm_size)
		lsm_prtd->pcm_irq_pos = 0;

	return bytes_to_frames(runtime, (lsm_prtd->pcm_irq_pos));
}

static int xr_lsm_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;
	struct snd_dma_buffer *dma_buf = &substream->dma_buffer;

	lsm_prtd->session_id = get_pcm_session_id(substream);/*get session id*/
	dma_buf->bytes = params_buffer_bytes(params);/*valid data size*/
	dma_buf->area = xr_audio_memory_alloc(KWSPCM_MEM, component->dev, &dma_buf->addr, dma_buf->bytes);
	if (dma_buf->area == NULL) {
		AUD_LOG_ERR(AUD_SOC, "v_addr=%p p_addr=0x%llx", dma_buf->area, dma_buf->addr);
		return -ENOMEM;
	}
	snd_pcm_set_runtime_buffer(substream, &substream->dma_buffer);
	AUD_LOG_DBG(AUD_SOC, "sess_id = 0x%x,bytes=%lu, addr= 0x%llx,area = %p",
			lsm_prtd->session_id, runtime->dma_bytes,
			runtime->dma_addr, runtime->dma_area);
	ret = xr_acore_register(lsm_prtd->session_id, (xr_acore_cb)lsm_event_handler, lsm_prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}
	atomic_inc(&lsm_info.kws_vote_num);
	return ret;
}

static int xr_lsm_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	int vt_cmd = VT_CMD_INVALID;

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
		break;
	case SNDRV_PCM_TRIGGER_SUSPEND:
	case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
		vt_cmd = VT_CMD_PORT_SUSPEND;
		break;
	case SNDRV_PCM_TRIGGER_RESUME:
	case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:
		vt_cmd = VT_CMD_PORT_RESUME;
		break;
	case SNDRV_PCM_TRIGGER_STOP:
		break;
	default:
		vt_cmd = VT_CMD_INVALID;
		AUD_LOG_ERR(AUD_SOC,
			"unhandled trigger cmd %d\n", cmd);
		break;
	}

	if (vt_cmd != VT_CMD_INVALID) {
		/*record/vioce etc ,vt suspend or resume*/
		/*TODO*/
	}
	return ret;
}

static int xr_lsm_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	int num;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;
	struct stream_params s_param;

	AUD_LOG_DBG(AUD_SOC, "sess_id = 0x%x,bytes=%lu, addr= 0x%llx,area = %p\n",
			lsm_prtd->session_id, runtime->dma_bytes,
			runtime->dma_addr, runtime->dma_area);

	memset(&s_param, 0x0, sizeof(struct stream_params));
	if (lsm_info.kws_state == KWS_START_REC || lsm_info.kws_state == KWS_DETECT) {
		s_param.type = PARAMS_KWS_STOP_RECOGNITON;
		ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "stop rec failed");
	}

	if (lsm_info.module_id != -1) {
		struct acore_stream *ac_strm = xr_acore_stream_get(lsm_prtd->session_id);
		struct kws_module_info module_info = {0, lsm_info.module_id, 0, 0};

		if (ac_strm) {
			ret = xr_acore_kws_unload_module(ac_strm, &module_info);
			if (ret < 0)
				AUD_LOG_ERR(AUD_SOC, "send kws_module_info on close failed");
		}
		lsm_info.module_id = -1;
	}

	lsm_info.substream = NULL;
	mutex_lock(&lsm_info.lsm_lock);
	num = atomic_read(&lsm_info.kws_vote_num);
	atomic_set(&lsm_info.kws_vote_num, 0);
	AUD_LOG_INFO(AUD_CORE, "kws_vote_num: set to 0, num:%d", num);
	mutex_unlock(&lsm_info.lsm_lock);

	ret = xr_acore_unregister(lsm_prtd->session_id);
	xr_audio_memory_free(KWSPCM_MEM, component->dev, runtime->dma_bytes,
							runtime->dma_area, runtime->dma_addr);
//	kfree(lsm_prtd);
	return ret;
}

static int xr_lsm_hwdep_ioctl(struct snd_hwdep *hw, struct file *file,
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

	struct xr_audio_lsm *lsm_prtd = runtime->private_data;

	memset(&s_param, 0x0, sizeof(struct stream_params));

	switch (cmd) {
	case SNDRV_VA_LOAD_MODULE:{
			struct kws_module_info kws_module_info = {0};

			if (vir_addr == NULL) {
				AUD_LOG_ERR(AUD_SOC, "vir_addr = NULL failed\n");
				ret = -EINVAL;
				return ret;
			}

			if (copy_from_user(&kws_module_info, (void *)arg,
				   sizeof(kws_module_info))) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed\n");
				ret = -EINVAL;
				return ret;
			}
			kws_module_info.model_addr = lsm_prtd->ker_paddr;
			s_param.type = PARAMS_SET_KWS_MODULE_INFO;
			s_param.params.module_info = kws_module_info;
			ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "SNDRV_VA_LOAD_MODULE failed.");
				return ret;
			}
			lsm_info.module_id = kws_module_info.model_id;
		}
			break;
	case SNDRV_VA_UNLOAD_MODULE:{
			struct kws_module_info kws_module_info = {0};

			AUD_LOG_DBG(AUD_SOC, "SNDRV_VA_UNLOAD_MODULE ");
			if (copy_from_user(&kws_module_info, (void *)arg,
				   sizeof(kws_module_info))) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed.");
				ret = -EINVAL;
				return ret;
			}
			kws_module_info.model_addr = lsm_prtd->ker_paddr;
			s_param.type = PARAMS_DEL_KWS_MODULE_INFO;
			s_param.params.module_info = kws_module_info;
			ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "SNDRV_VA_UNLOAD_MODULE failed.");
				return ret;
			}
			lsm_info.module_id = -1;
		}
			break;
	case SNDRV_VA_START_RECOGNITION:{
			lsm_info.kws_state = KWS_START_REC;
			lsm_info.count = 0;
			s_param.type = PARAMS_KWS_START_RECOGNITON;

			ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "start rec failed");
				return ret;
			}
		}
			break;
	case SNDRV_VA_STOP_RECOGNITION:{
			lsm_info.kws_state = KWS_STOP_REC;
			s_param.type = PARAMS_KWS_STOP_RECOGNITON;

			ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "stop rec failed");
				return ret;
			}
		}
		break;
	case SNDRV_VA_WAIT_EVENT:
			s_param.type = PARAMS_KWS_EVENT_STATUS;

			ret = xr_acore_get_params(lsm_prtd->session_id, &s_param);
			if (ret >= 0) {
				det_status = s_param.params.value;
				AUD_LOG_DBG(AUD_SOC, "det_status=%d", det_status);
				put_user(det_status, (uint32_t __user *)arg);
			} else
				AUD_LOG_INFO(AUD_SOC, "wait event failed");

			break;
#ifdef CONFIG_XRING_SND_SOC_V3_0
	case SNDRV_VA_CUSTOM_KEYWORD:{
			struct kws_module_info kws_module_info = {0};

			if (vir_addr == NULL) {
				AUD_LOG_ERR(AUD_SOC, "vir_addr = NULL failed\n");
				ret = -EINVAL;
				return ret;
			}

			if (copy_from_user(&kws_module_info, (void *)arg,
				   sizeof(kws_module_info))) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed\n");
				ret = -EINVAL;
				return ret;
			}

			AUD_LOG_DBG(AUD_SOC, "model_size=%d", kws_module_info.model_size);

			if (copy_from_user(vir_addr + lsm_prtd->mmap_size - PAGE_SIZE, (void __user *)kws_module_info.model_addr,
				   kws_module_info.model_size)) {
				AUD_LOG_ERR(AUD_SOC, "copy_from_user failed\n");
				ret = -EINVAL;
				return ret;
			}

			kws_module_info.model_addr = lsm_prtd->mmap_size + lsm_prtd->ker_paddr - PAGE_SIZE;
			s_param.type = PARAMS_SET_KWS_MODULE_KEYWORD;
			s_param.params.module_info = kws_module_info;
			ret = xr_acore_set_params(lsm_prtd->session_id, &s_param);
			if (ret < 0) {
				AUD_LOG_ERR(AUD_SOC, "xr_acore_set_params failed.");
				return ret;
			}
		}
			break;
#endif
	default:
			AUD_LOG_INFO(AUD_SOC, "unsupport cmd");
			break;
	}
	return ret;
}

#ifdef CONFIG_COMPAT
static int xr_lsm_hwdep_compat_ioctl(struct snd_hwdep *hw,
				      struct file *file,
				      unsigned int cmd,
				      unsigned long arg)
{
	/* we only support mmap fd. Handling is common in both modes */
	return xr_lsm_hwdep_ioctl(hw, file, cmd, arg);
}
#else
static int xr_lsm_hwdep_compat_ioctl(struct snd_hwdep *hw,
				      struct file *file,
				      unsigned int cmd,
				      unsigned long arg)
{
	return -EINVAL;
}
#endif

static void xr_audio_lsm_vma_close(struct vm_area_struct *vma)
{
	AUD_LOG_INFO(AUD_COMM, "vma closed");
}

static const struct vm_operations_struct xr_audio_lsm_vm_ops = {
	.close = xr_audio_lsm_vma_close,
};

static int xr_lsm_hwdep_mmap(struct snd_hwdep *hw, struct file *filp, struct vm_area_struct *vma)
{
	unsigned long start = (unsigned long)vma->vm_start;
	unsigned long size = (unsigned long)(vma->vm_end - vma->vm_start);
	int __maybe_unused dev_type = get_device_snd_type();
	struct xr_audio_lsm *lsm_prtd = &lsm_info;

	AUD_LOG_INFO(AUD_COMM, "enter size=%luk kaddr=0x%x", size/1024, lsm_prtd->ker_paddr);

	if (size > KWS_LEN(dev_type))
		return -ENOMEM;

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	vm_flags_set(vma, VM_DONTEXPAND | VM_DONTDUMP);

	if (vir_addr) {
		AUD_LOG_INFO(AUD_COMM, "KWS_MEM already allocated, free old one");
		xr_audio_memory_free(KWS_MEM, NULL, lsm_prtd->mmap_size, vir_addr, 0);
		vir_addr = NULL;
	}

	vir_addr = xr_audio_memory_alloc(KWS_MEM, NULL, &(lsm_prtd->ker_paddr), size);
	if (!vir_addr || remap_pfn_range(vma, start, lsm_prtd->ker_paddr >> PAGE_SHIFT, size, vma->vm_page_prot)) {

		AUD_LOG_ERR(AUD_COMM, "remap_pfn_range failed size:0x%lx kwslen:0x%x", size, KWS_LEN(dev_type));
		xr_audio_memory_free(KWS_MEM, NULL, size, vir_addr, lsm_prtd->ker_paddr);
		vir_addr = NULL;
		lsm_prtd->ker_paddr = 0;
		return -EAGAIN;
	}

	lsm_prtd->mmap_size = size;
	vma->vm_ops = &xr_audio_lsm_vm_ops;

	return 0;
}

static int xr_lsm_add_hwdep_dev(struct snd_soc_pcm_runtime *runtime)
{
	struct snd_hwdep *hwdep;
	int rc;
	char id[] = "LSM_NN";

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
	hwdep->ops.ioctl = xr_lsm_hwdep_ioctl;
	hwdep->ops.ioctl_compat = xr_lsm_hwdep_compat_ioctl;
	hwdep->ops.mmap = xr_lsm_hwdep_mmap;

	return 0;
}

int xr_lsm_new(struct snd_soc_component *component,
			     struct snd_soc_pcm_runtime *rtd)
{
	// struct snd_card *card = rtd->card->snd_card;
	// struct snd_pcm *pcm = rtd->pcm;
	int ret = 0;

	ret = xr_lsm_add_hwdep_dev(rtd);
	if (ret) {
		AUD_LOG_DBG(AUD_SOC, "Could not add hw dep node\n");
		return ret;
	}
	return ret;
}

void xr_lsm_set_params(int flag)
{
	struct stream_params strm_param = {0};
	int ret = 0;

	strm_param.params.value = lsm_info.vt_flag|lsm_info.fca_flag;
	strm_param.type = PARAMS_SET_VT_FCA_FLAG;
	ret = xr_acore_set_params(lsm_info.session_id, &strm_param);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "fk acore set vt flag failed");
}

static int xr_lsm_vt_flag_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = lsm_info.vt_flag;
	return 0;
}

static int xr_lsm_vt_flag_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int vt_flag = 0;

	vt_flag = ucontrol->value.integer.value[0];
	AUD_LOG_DBG(AUD_COMM, "vt_flag=%d", vt_flag);

	if (vt_flag == true) {
		lsm_info.vt_flag |= vt_flag << 0;
		xr_lsm_set_params(lsm_info.vt_flag);
	} else if (vt_flag == false) {
		lsm_info.vt_flag ^= !vt_flag << 0;
		xr_lsm_set_params(lsm_info.vt_flag);
	} else {
		AUD_LOG_ERR(AUD_COMM, "vt flag value invalid, flag %d", vt_flag);
	}

	return ret;
}

static int xr_lsm_fca_flag_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = lsm_info.fca_flag;
	return 0;
}

static int xr_lsm_fca_flag_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int fca_flag = 0;

	fca_flag = ucontrol->value.integer.value[0];

	if (fca_flag == true) {
		lsm_info.fca_flag |= fca_flag << 1;
		xr_lsm_set_params(lsm_info.fca_flag);
	} else if (fca_flag == false) {
		lsm_info.fca_flag ^= !fca_flag << 1;
		xr_lsm_set_params(lsm_info.fca_flag);
	} else {
		AUD_LOG_ERR(AUD_COMM, "fca flag value invalid, flag %d", fca_flag);
	}

	return ret;
}

static int xr_lsm_fca_event_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = lsm_info.fca_event;
	return 0;
}

static int xr_lsm_fca_event_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	struct stream_params strm_param = {0};

	lsm_info.fca_event = ucontrol->value.integer.value[0];
	if (lsm_info.fca_event) {
		strm_param.type = PARAMS_SET_FCA_EVENT;
		ret = xr_acore_set_params(lsm_info.session_id, &strm_param);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "fk acore set vt flag failed");
	}

	return ret;
}

static const struct snd_kcontrol_new xr_audio_lsm_lsm_controls[] = {
	SOC_SINGLE_EXT("enable VT flag", SND_SOC_NOPM, 0, 1, 0,
		xr_lsm_vt_flag_get, xr_lsm_vt_flag_put),
	SOC_SINGLE_EXT("enable fca flag", SND_SOC_NOPM, 0, 1, 0,
		xr_lsm_fca_flag_get, xr_lsm_fca_flag_put),
	SOC_SINGLE_EXT("fca event", SND_SOC_NOPM, 0, 1, 0,
		xr_lsm_fca_event_get, xr_lsm_fca_event_put),
};

static int xr_lsm_probe(struct snd_soc_component *component)
{
	snd_soc_add_component_controls(component, xr_audio_lsm_lsm_controls,
		ARRAY_SIZE(xr_audio_lsm_lsm_controls));
	return 0;
}

int xr_lsm_ioctl(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream,
		     unsigned int cmd, void *arg)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_audio_lsm *lsm_prtd = runtime->private_data;

	mutex_lock(&lsm_prtd->lsm_lock);

	if (cmd == SNDRV_PCM_IOCTL1_RESET) {
		lsm_prtd->pcm_irq_pos = 0;
		runtime->control->appl_ptr = 0;
		runtime->status->hw_ptr = 0;
		atomic_set(&lsm_prtd->pcm_reset, 1);
		memset(runtime->dma_area, 0, runtime->dma_bytes);
	} else
		AUD_LOG_DBG(AUD_COMM, "cmd=%d", cmd);
	mutex_unlock(&lsm_prtd->lsm_lock);

	return 0;
}

const struct snd_soc_component_driver xr_soc_lsm_component = {
	.name			= DRV_NAME,
	.probe			= xr_lsm_probe,
	.open			= xr_lsm_open,
	.prepare		= xr_lsm_prepare,
	.copy			= xr_lsm_copy,
	.pointer		= xr_lsm_pointer,
	.hw_params		= xr_lsm_hw_params,
	.trigger		= xr_lsm_trigger,
	.close			= xr_lsm_close,
	.ioctl			= xr_lsm_ioctl,
	.pcm_construct	= xr_lsm_new,
};

static int xr_dev_lsm_probe(struct platform_device *pdev)
{
	return snd_soc_register_component(&pdev->dev,
					&xr_soc_lsm_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_dev_lsm_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_dev_lsm_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_lsm_dt_match[] = {
	{.compatible = "xring,xr-lsm-dsp"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_lsm_dt_match);

static struct platform_driver xr_lsm_driver = {
	.driver = {
		.name = "xr-lsm-dsp",
		.owner = THIS_MODULE,
		.of_match_table = xr_lsm_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_dev_lsm_probe,
	.remove = xr_dev_lsm_remove,
};

int __init xr_lsm_init(void)
{
	mutex_init(&lsm_info.lsm_lock);
	return platform_driver_register(&xr_lsm_driver);
}

void xr_lsm_exit(void)
{
	platform_driver_unregister(&xr_lsm_driver);
}

MODULE_DESCRIPTION("lsm module platform driver");
MODULE_LICENSE("Dual BSD/GPL");
