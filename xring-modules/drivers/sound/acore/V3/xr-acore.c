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
#include <linux/ktime.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/rtc.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/timer.h>

#include "xr-acore.h"
#include "xr-acore-state.h"
#include "xr-acore-utils.h"
#include "xr-acore-config.h"

#include "xr-dai-be.h"
#include "xr-audio-usb.h"
#include "xr-common-ctrl.h"
#include "xr-common-debugfs.h"
#include "xr-audio-tool-core.h"
#include "xr-audio-calibration.h"
#include "xr-audio-memory.h"
#include "xr-audio-mailbox.h"

#include "adsp_boot_driver.h"
#include "adsp_ssr_driver.h"
#include "audio-trace.h"
#include "xr-audif-drv.h"

#include "xr-lsm.h"
#include "asoc/xr-acd.h"
#include "xr-audio-nne.h"
#include "xr-audio-timer.h"


#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#endif

#define FRAME_PRINT_FREQ			(100)

static struct acore_client aclient;

static struct wakeup_source *event_ws;


struct wakeup_source *xr_acore_get_wakeup_source(void)
{
	return event_ws;
}
/************************************************************************
 * function: xr_acore_vad_check
 * description: kws-related
 * return:

 ************************************************************************/
bool xr_acore_check_kwsrelated_scene(enum adsp_scene_type adsp_sc_t)
{
	return (adsp_sc_t == ADSP_SCENE_KWS_RECORD ||
			adsp_sc_t == ADSP_SCENE_ASR_RECORD ||
			adsp_sc_t == ADSP_SCENE_ACD_RECORD);
}

int xr_acore_kwsrelated_vote(enum adsp_scene_type adsp_sc_t, uint16_t sess_id, bool enable)
{
	int ret = 0;

	switch (adsp_sc_t) {
	case ADSP_SCENE_KWS_RECORD:
		ret = xr_acore_kws_vote(sess_id, enable);
		break;
	case ADSP_SCENE_ACD_RECORD:
		ret = xr_acore_acd_vote(sess_id, enable);
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", adsp_sc_t);
		break;
	}
	return ret;
}
/************************************************************************
 * function: xr_acore_aud_ctrl_handle
 * description: response message process of audio control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
static void xr_acore_aud_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;
	struct rsp_payload pay_load = {0};
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;
	uint32_t *cur_timestamp = NULL;
	uint32_t *sample_rate = NULL;

	int cb_flag = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
	switch (func_id) {
	case ADSP_AUD_CTRL_WRITE:
		if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) {
			/* trigger write done callback driectly when scene is ultra */
			AUD_LOG_DBG_LIM(AUD_CORE, "adsp scene(%d) write done unexpected.",
				ac_strm->adsp_sc_t);
		} else {
			int blks = 0;
			int rel_blks, put_blks;
			int per_buffer_size = 0;
			struct buf_blk *bufinfo = (struct buf_blk *)&pay_load.payload.buf_info;
			struct adsp_data_buf_info *rsp_data =
				(struct adsp_data_buf_info *)&sc_msg->data[0];

			pay_load.opCode = OP_PLAYBACK_COPY;
			bufinfo->phy_addr = (phys_addr_t)(rsp_data->phy_addr & 0xFFFFFFFF);
			bufinfo->size = rsp_data->len;
			bufinfo->result = sc_msg->header.result;

			if (ac_strm->smem.vir_addr) {
				smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);

				if ((atomic_read(&ac_strm->rel_block_no) % 50) == 0)
					AUD_LOG_DBG(AUD_CORE, "write_done: id(%x) off(%d)(%d) rel_f_no(%d)",
						ac_strm->sess_id, smem_head_ptr->w_off, smem_head_ptr->r_off,
						atomic_read(&ac_strm->rel_block_no));
			}

			if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY)
				per_buffer_size = ac_strm->smem.periods_size;
			else
				per_buffer_size = ac_strm->smem.periods_size * ac_strm->fmt.channels *
					ac_strm->fmt.bit_width / 8;

			/* Note: the unit of periods_size is bytes in offload scenario*/
			if (rsp_data->len <= per_buffer_size)
				blks = 1;
			else
				blks = rsp_data->len / per_buffer_size;

			rel_blks = atomic_read(&ac_strm->rel_block_no);
			put_blks = atomic_read(&ac_strm->put_block_no);

			if ((rel_blks + blks) > put_blks) {
				AUD_LOG_INFO_LIM(AUD_CORE,
					"under run. blks(%d) rel(%d) put(%d)",
					blks, rel_blks, put_blks);

				if (put_blks > rel_blks) {
					blks = put_blks - rel_blks;
					AUD_LOG_INFO_LIM(AUD_CORE, "put blks(%d)", blks);

					bufinfo->size = per_buffer_size * blks;
					atomic_set(&ac_strm->rel_block_no, put_blks);
					cb_flag = 1;
				}
			} else {
				atomic_add(blks, &ac_strm->rel_block_no);
				cb_flag = 1;
			}
		}
		break;
	case ADSP_AUD_CTRL_READ:
		if (ac_strm->adsp_sc_t != ADSP_SCENE_ULTRA_FAST_RECORD) {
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
				if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_RECORD) {
					if (rsp_data->len > ac_strm->smem.periods_size) {
						AUD_LOG_ERR_LIM(AUD_CORE, "data len %d over",
							rsp_data->len);
						bufinfo->size = ac_strm->smem.periods_size;
						ac_strm->total_len += ac_strm->smem.periods_size;
						ac_strm->cur_timestamp = rsp_data->frame_no;
					} else {
						bufinfo->size = rsp_data->len;

						/* update total length info */
						ac_strm->total_len += rsp_data->len;
						ac_strm->cur_timestamp = rsp_data->frame_no;
					}
				} else {
					bufinfo->size = rsp_data->len;

					/* update total length info */
					ac_strm->total_len += rsp_data->len;
				}
				rel_blks = atomic_read(&ac_strm->rel_block_no);
				put_blks = atomic_read(&ac_strm->put_block_no);
				if ((put_blks % 10) == 0)
					AUD_LOG_DBG(AUD_CORE,
						"read done:id(0x%x) len(%d) blk(%d)(%d)",
						ac_strm->sess_id, rsp_data->len,
						rel_blks, put_blks);
			}

			/* update frame no when overrun */
			rel_blks = atomic_read(&ac_strm->rel_block_no);
			put_blks = atomic_read(&ac_strm->put_block_no);
			if (rel_blks >= put_blks) {
				AUD_LOG_INFO_LIM(AUD_CORE, "over run. block:(%d) (%d)",
					rel_blks, put_blks);
			} else {
				/* update callback flag */
				cb_flag = 1;
				atomic_inc(&ac_strm->rel_block_no);
			}
		} else {
			/* trigger read done callback driectly when scene is ultra */
			AUD_LOG_DBG_LIM(AUD_CORE, "adsp scene(%d) read done unexpected.",
				ac_strm->adsp_sc_t);
		}
		break;
	case ADSP_AUD_CTRL_START:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_DBG_LIM(AUD_CORE, "sess(0x%x) start fail.", ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			pay_load.payload.result = 0xFF;
		} else
			pay_load.payload.result = RSP_MSG_OK;

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) START RSP.", ac_strm->sess_id);

		pay_load.opCode = OP_START;
		atomic_set(&ac_strm->start_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		cb_flag = 1;
		break;
	case ADSP_AUD_CTRL_STOP:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) stop fail.",
				ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			pay_load.payload.result = 0xFF;
		}

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) STOP RSP.", ac_strm->sess_id);

		atomic_set(&ac_strm->stop_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		break;
	case ADSP_AUD_CTRL_PAUSE:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) pause fail.",
				ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;
		}

		/* pause operation trigger by stop */
		if (atomic_read(&ac_strm->stop_flag)) {
			pay_load.opCode = OP_STOP;
			cb_flag = 1;
			atomic_set(&ac_strm->stop_flag, 0);
		}

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) pause ack.", ac_strm->sess_id);
		break;
	case ADSP_AUD_CTRL_RESUME:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) pause fail.",
				ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PAUSE;
		}

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) resume ack.", ac_strm->sess_id);
		break;
	case ADSP_AUD_CTRL_FLUSH:
		if (sc_msg->header.result != RSP_MSG_OK)
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) flush fail.", ac_strm->sess_id);

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) flush ack.", ac_strm->sess_id);

		/* reset share memory head info */
		if (ac_strm->smem.vir_addr) {
			smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
			smem_head_ptr->w_off = 0;
			smem_head_ptr->r_off = 0;
			AUD_LOG_DBG(AUD_CORE, "w_off(%d) r_off(%d)", smem_head_ptr->w_off,
				smem_head_ptr->r_off);
		}

		/* reset put&release block NO */
		atomic_set(&ac_strm->put_block_no, 0);
		atomic_set(&ac_strm->rel_block_no, 0);

		atomic_set(&ac_strm->flush_flag, 0);
		ac_strm->cur_len = 0;

		break;
	case ADSP_AUD_CTRL_SEND_TIMESTAMP:
		cur_timestamp = (uint32_t *)&sc_msg->data[0];
		ac_strm->cur_timestamp = *cur_timestamp;
		sample_rate = (uint32_t *)&sc_msg->data[4];
		ac_strm->fmt.samples = *sample_rate;

		if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY)
			pay_load.payload.sfmt.samples = ac_strm->fmt.samples;

		pay_load.opCode = OP_GET_PARAMS;
		cb_flag = 1;
		/* wakeup timestamp get operation */
		atomic_set(&ac_strm->timestamp_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);
		break;
	case ADSP_AUD_CTRL_LAST_FRAME:
		if (ac_strm->smem.vir_addr) {
			smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
			AUD_LOG_DBG(AUD_CORE, "offset:read(%d) write(%d) flag(%d) len(%d)",
				smem_head_ptr->r_off, smem_head_ptr->w_off,
				smem_head_ptr->flag, smem_head_ptr->len);
		}

		pay_load.opCode = OP_DRAIN;
		cb_flag = 1;

		atomic_set(&ac_strm->last_frame, 1);
		wake_up(&ac_strm->cmd_wait_que);
		break;
	case ADSP_AUD_CTRL_ACTIVE:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_DBG_LIM(AUD_CORE, "sess(0x%x) active fail.", ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			pay_load.payload.result = 0xFF;
		} else
			pay_load.payload.result = RSP_MSG_OK;

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) ACTIVE RSP.", ac_strm->sess_id);

		pay_load.opCode = OP_START;
		atomic_set(&ac_strm->active_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		cb_flag = 1;
		break;
	case ADSP_AUD_CTRL_DEACTIVE:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) deactive fail.",
				ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			pay_load.payload.result = 0xFF;
		}

		AUD_LOG_INFO(AUD_CORE, "sess(0x%x) DEACTIVE RSP.", ac_strm->sess_id);

		atomic_set(&ac_strm->deactive_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "unexpect func_id(%d).", func_id);
		break;
	}

	if (cb_flag && ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, pay_load);
}

/************************************************************************
 * function: xr_acore_voice_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
static void xr_acore_voice_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;
	struct rsp_payload payload = {0};

	int cb_flag = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
	switch (func_id) {
	case ADSP_VOICE_CTRL_RECORD:
		AUD_LOG_DBG_LIM(AUD_CORE, "voice record");
		payload.opCode = OP_VOICE_RECORD;

		cb_flag = 1;
		break;
	case ADSP_VOICE_CTRL_START:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_DBG_LIM(AUD_CORE, "sess(0x%x) start fail.", ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			payload.payload.result = 0xFF;
		}

		payload.opCode = OP_START;
		atomic_set(&ac_strm->start_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		AUD_LOG_DBG(AUD_CORE, "START RSP. wait=%d.",
			atomic_read(&ac_strm->start_wait));

		cb_flag = 1;
		break;
	case ADSP_VOICE_CTRL_STOP:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO(AUD_CORE, "sess(0x%x) stop fail.",
				ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			payload.payload.result = 0xFF;
		}

		atomic_set(&ac_strm->stop_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		AUD_LOG_DBG(AUD_CORE, "STOP RSP. wait=%d.",
			atomic_read(&ac_strm->stop_wait));

		break;
	default:
		AUD_LOG_DBG_LIM(AUD_CORE, "unexpect func_id(%d).", func_id);
		break;
	}

	if (cb_flag && ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, payload);
}

/************************************************************************
 * function: xr_acore_param_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
static void xr_acore_param_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
	AUD_LOG_DBG_LIM(AUD_CORE, "func_id(%d).", func_id);
}

/************************************************************************
 * function: xr_acore_hw_module_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
static void xr_acore_hw_module_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;
	int ret = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;

	if (func_id == ADSP_SET_DEV_PATH) {
		/*for kws switch dev*/
		ret = xr_acore_kwsrelated_vote(ac_strm->adsp_sc_t, ac_strm->sess_id, false);
		if (ret != 0)
			AUD_LOG_INFO(AUD_CORE, "scene(%d) kws related_vote ret=%d", ac_strm->adsp_sc_t, ret);
	} else
		AUD_LOG_DBG_LIM(AUD_CORE, "unexpect func_id(%d).", func_id);
}

/************************************************************************
 * function: xr_acore_sys_ctrl_handle
 * description: response message process of voice control
 * parameter:
 *		sc_msg : response message content
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
static void xr_acore_sys_ctrl_handle(struct xring_aud_msg *sc_msg,
	struct acore_stream *ac_strm)
{
	enum adsp_ctrl_type func_id = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
	switch (func_id) {
	case ADSP_SYS_CTRL_AP_WAKEUP:
	/*for adsp wakeup ap*/
	if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY)
		AUD_LOG_DBG(AUD_CORE, "offload play scene adsp wakeup ap.");
		break;
	default:
		AUD_LOG_DBG_LIM(AUD_CORE, "unexpect func_id(%d).", func_id);
		break;
	}
}

/************************************************************************
 * function: xr_acore_nne_ctrl
 * description: response message process of audio control
 * parameter:
 *		sc_msg : response message content
 * return:

 ************************************************************************/
void xr_acore_nne_ctrl(struct xring_aud_msg *sc_msg)
{
	enum adsp_ctrl_type func_id = 0;

	func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;

	AUD_LOG_INFO_LIM(AUD_CORE, "enter NNE RSP: func_id=%d", func_id);
	switch (func_id) {
	case ADSP_NNE_CTRL_LOAD:
	case ADSP_SYS_CTRL_DYLIB_LOAD:
		atomic_set(&aclient.nne_load_wait, 0);
		wake_up(&aclient.nne_wait_que);
		break;
	case ADSP_NNE_CTRL_UNLOAD:
	case ADSP_SYS_CTRL_DYLIB_UNLOAD:
		atomic_set(&aclient.nne_unload_wait, 0);
		wake_up(&aclient.nne_wait_que);
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "funcid=%d.", func_id);
		break;
	}

	AUD_LOG_DBG_LIM(AUD_CORE, "exit");
}

static bool xr_acore_pre_msg_handle(enum adsp_scene_ctrl_type sc_ctrl_type,
	struct xring_aud_msg *sc_msg)
{
	bool pre_msg_flag = true;
	enum adsp_ctrl_type func_id;

	switch (sc_ctrl_type) {
	case ADSP_GET_RTC_TIME:
		/* adsp get rtc time */
		xr_acore_get_rtc_time(sc_msg);
		break;
	case ADSP_DEBUG_CTRL:
		xr_acore_adsp_panic_handle(sc_msg);
		break;
	case ADSP_SEND_RTC_TIME:
		break;
	case ADSP_HW_MODULE_CTRL:
		func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
		if ((func_id == ADSP_SET_USB_CONNECT) ||
			(func_id == ADSP_SET_USB_DISCONNECT))
			xr_audio_usb_status_notify_complete(func_id);
		else
			pre_msg_flag = false;
		break;
	case ADSP_PARAM_CTRL:
		func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
		if (func_id == ADSP_PARAM_CTRL_FREE)
			xr_audio_tool_smem_free(NULL, sc_msg);
		else
			pre_msg_flag = false;
		break;
	case ADSP_SYS_CTRL:
		func_id = (enum adsp_ctrl_type)sc_msg->header.func_id;
		if (func_id == ADSP_SYS_CTRL_DYLIB_LOAD || func_id == ADSP_SYS_CTRL_DYLIB_UNLOAD)
			xr_acore_nne_ctrl(sc_msg);
		else
			pre_msg_flag = false;
		break;
	default:
		pre_msg_flag = false;
		break;
	}

	return pre_msg_flag;
}

/************************************************************************
 * function: xr_acore_msg_handle
 * description: response message process
 * parameter:
 *		msg : response message content
 *		len : length of message
 *		priv : private parameters of ipc callback
 * return:
 ************************************************************************/
void xr_acore_msg_handle(void *msg, int len, void *priv)
{
	struct xring_aud_msg *sc_msg = (struct xring_aud_msg *)msg;
	struct acore_stream *ac_strm = NULL;

	enum adsp_scene_ctrl_type sc_ctrl_type = 0;
	struct rsp_payload pay_load = {0};

	if (len != sc_msg->header.len)
		AUD_LOG_INFO_LIM(AUD_CORE, "len unmatch.(%d) (%d)", len, sc_msg->header.len);

	sc_ctrl_type = (enum adsp_scene_ctrl_type)sc_msg->header.cmd_id;
	if (xr_acore_pre_msg_handle(sc_ctrl_type, sc_msg) == true)
		return;

	if (sc_ctrl_type == ADSP_NNE_CTRL) {
		xr_acore_nne_ctrl(sc_msg);
		return;
	}

	if (sc_ctrl_type == ADSP_DEBUG_CTRL)
		xr_acore_adsp_panic_handle(sc_msg);

	/* get audio core stream by session id */
	ac_strm = xr_acore_stream_get_by_scene(sc_msg->header.scene_id, sc_msg->header.ins_id);
	if (!ac_strm || !atomic_read(&ac_strm->init_flag)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "scene_id(0x%x) ins_id(0x%x) idle.",
			sc_msg->header.scene_id, sc_msg->header.ins_id);
		return;
	}

	switch (sc_ctrl_type) {
	case ADSP_AUD_SCENE_STARTUP:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO_LIM(AUD_CORE, "sess(0x%x) startup fail.", ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_IDLE;
			pay_load.payload.result = 0xFF;
		} else {
			pay_load.payload.result = RSP_MSG_OK;
		}

		AUD_LOG_INFO(AUD_CORE, "sess(%x) STARTUP RSP", ac_strm->sess_id);

		pay_load.opCode = OP_STARTUP;
		atomic_set(&ac_strm->startup_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		if (ac_strm->cb)
			ac_strm->cb(ac_strm->sess_id, ac_strm->priv, pay_load);
		break;
	case ADSP_AUD_SCENE_SHUTDOWN:
		if (sc_msg->header.result != RSP_MSG_OK) {
			AUD_LOG_INFO_LIM(AUD_CORE, "sess(0x%x) start fail.", ac_strm->sess_id);
			/* update stream state */
			ac_strm->state = ACORE_STATE_PREPARE;
			pay_load.payload.result = 0xFF;
		} else {
			pay_load.payload.result = RSP_MSG_OK;
		}

		if (ac_strm->cb)
			ac_strm->cb(ac_strm->sess_id, ac_strm->priv, pay_load);

		AUD_LOG_INFO(AUD_CORE, "sess(%x) SHUTDOWN RSP", ac_strm->sess_id);

		pay_load.opCode = OP_UNREGISTER;
		atomic_set(&ac_strm->shutdown_wait, 0);
		wake_up(&ac_strm->cmd_wait_que);

		break;
	case ADSP_AUD_CTRL:
		xr_acore_aud_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_VOICE_CTRL:
		xr_acore_voice_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_PARAM_CTRL:
		xr_acore_param_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_KWS_CTRL:
		xr_acore_kws_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_ACD_CTRL:
		xr_acore_acd_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_HW_MODULE_CTRL:
		xr_acore_hw_module_ctrl_handle(sc_msg, ac_strm);
		break;
	case ADSP_SYS_CTRL:
		xr_acore_sys_ctrl_handle(sc_msg, ac_strm);
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "sc_ctrl_type=%d.", sc_ctrl_type);
		break;
	}
}
/************************************************************************
 * function: xr_acore_get_ins_id
 * description: get instance id by session id
 * parameter:
 *		session_id : identify stream
 *			bit[15:8]: scene id.		bit[7:0]: stream id
 * return:
 *		>= 0 : index of instance
 *		< 0 : failure
 ************************************************************************/
int xr_acore_get_ins_id(uint16_t session_id)
{
	int ret = EOK;
	uint8_t scene_type = 0;
	uint8_t stream_id = 0;

	AUD_LOG_DBG_LIM(AUD_CORE, "session id is 0x%x.", session_id);

	/* session_id:
	 *     bit[15:8] : scene type
	 *     bit[7:0] : stream id, use to support multi-instance.
	 */
	scene_type = (session_id & 0xFF00) >> 8;
	stream_id = session_id & 0xFF;

	switch (scene_type) {
	case SCENE_PCM_PLAYBACK:
		switch (stream_id) {
		/* TODO: will supplement the definition of multiple instances in normal scene */
		case PCM_PLAYBACK_NORMAL:
		case PCM_PLAYBACK_LOWLATENCY:
		case PCM_PLAYBACK_ULTRA_LOWLATENCY:
		case PCM_PLAYBACK_DIRECT:
			ret = STRM_INS_1;
			break;
		case PCM_PLAYBACK_NORMAL_1:
		case PCM_PLAYBACK_DIRECT_1:
			ret = STRM_INS_2;
			break;
		case PCM_PLAYBACK_USB_BITPLAY:
		case PCM_PLAYBACK_NORMAL_2:
			ret = STRM_INS_3;
			break;
		default:
			AUD_LOG_INFO_LIM(AUD_CORE, "pcm playback stream(0x%x) unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	case SCENE_PCM_CAPTURE:
		switch (stream_id) {
		case PCM_CAPTURE_ULTRA_LOWLATENCY:
		case PCM_CAPTURE_LOWLATENCY:
		case PCM_CAPTURE_NORMAL:
		case PCM_CAPTURE_VOICE_TRIGGER:
			ret = STRM_INS_1;
			break;
		case PCM_CAPTURE_NORMAL_1:
		case PCM_CAPTURE_ASR:
			ret = STRM_INS_2;
			break;
		case PCM_CAPTURE_ACD:
		case PCM_CAPTURE_NORMAL_2:
			ret = STRM_INS_3;
			break;
		case PCM_CAPTURE_NORMAL_3:
			ret = STRM_INS_4;
			break;
		case PCM_CAPTURE_NORMAL_4:
			ret = STRM_INS_5;
			break;
		default:
			AUD_LOG_INFO_LIM(AUD_CORE, "pcm capture stream(0x%x) unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	case SCENE_COMPR_CAPTURE:
	case SCENE_COMPR_PLAYBACK:
	case SCENE_VOIP_CAPTURE:
	case SCENE_VOIP_PLAYBACK:
	case SCENE_VOICE_CAPTURE:
	case SCENE_VOICE_PLAYBACK:
	case SCENE_HPF:
	case SCENE_LOOPBACK:
	case SCENE_HAPTIC:
	case SCENE_MMAP_PLAYBACK:
	case SCENE_MMAP_CAPTURE:
	case SCENE_SPATIAL:
	case SCENE_KARAOKE_CAPTURE:
	case SCENE_KARAOKE_PLAYBACK:
	case SCENE_INCALL_PLAYBACK:
	case SCENE_INCALL_CAPTURE:
	case SCENE_HF_PLAYBACK:
	case SCENE_HF_CAPTURE:
	case SCENE_PROXY_PLAYBACK:
	case SCENE_PROXY_CAPTURE:
		ret = STRM_INS_1;
		break;
	case SCENE_EPU_PLAYBACK:
		switch (stream_id) {
		case XR_EPU:
			ret = STRM_INS_1;
			break;
			break;
		default:
			AUD_LOG_INFO(AUD_CORE, "epu stream %d unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	default:
		AUD_LOG_INFO_LIM(AUD_CORE, "session id(0x%x) unexpect.",
			session_id);
		ret = 0;
		break;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_get_stream_dir
 * description: get direct of stream by session id
 * parameter:
 *		session_id : identify stream
 *			bit[15:8]: scene id.		bit[7:0]: stream id
 * return:
 *		<= 0: failure
 *		STRM_DIR_PLAYBACK: playback
 *		STRM_DIR_CAPTURE: capture
 ************************************************************************/
int xr_acore_get_stream_dir(uint16_t session_id)
{
	int ret = STRM_DIR_MAX;
	uint8_t scene_type = 0;

	AUD_LOG_DBG_LIM(AUD_CORE, "session id is 0x%x.", session_id);

	scene_type = (session_id & 0xFF00) >> 8;
	switch (scene_type) {
	case SCENE_PCM_CAPTURE:
	case SCENE_COMPR_CAPTURE:
	case SCENE_VOIP_CAPTURE:
	case SCENE_VOICE_CAPTURE:
	case SCENE_MMAP_CAPTURE:
	case SCENE_KARAOKE_CAPTURE:
	case SCENE_INCALL_CAPTURE:
	case SCENE_HF_CAPTURE:
	case SCENE_PROXY_CAPTURE:
		ret = STRM_DIR_CAPTURE;
		break;
	case SCENE_PCM_PLAYBACK:
	case SCENE_COMPR_PLAYBACK:
	case SCENE_VOIP_PLAYBACK:
	case SCENE_VOICE_PLAYBACK:
	case SCENE_HAPTIC:
	case SCENE_MMAP_PLAYBACK:
	case SCENE_SPATIAL:
	case SCENE_KARAOKE_PLAYBACK:
	case SCENE_INCALL_PLAYBACK:
	case SCENE_HF_PLAYBACK:
	case SCENE_EPU_PLAYBACK:
	case SCENE_PROXY_PLAYBACK:
		ret = STRM_DIR_PLAYBACK;
		break;
	case SCENE_LOOPBACK:
	case SCENE_HPF:
		ret = STRM_DIR_DUAL;
		break;
	default:
		ret = -1;
		AUD_LOG_INFO_LIM(AUD_CORE, "session id(0x%x) unexpect.", session_id);
		break;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_get
 * description: get stream instance by session id
 * parameter:
 *		session_id : identify stream
 *			bit[15:8]: scene id.		bit[7:0]: stream id
 * return:
 *		NULL: failure
 *		other: success
 ************************************************************************/
struct acore_stream *xr_acore_stream_get(uint16_t session_id)
{
	struct acore_stream *acStrm = NULL;

	if (!aclient.init_flag) {
		AUD_LOG_INFO_LIM(AUD_CORE, "acore uninit");
		return NULL;
	}

	mutex_lock(&aclient.list_lock);

	list_for_each_entry(acStrm, &aclient.ac_strm_list, strm_list) {
		if (acStrm->sess_id == session_id) {
			mutex_unlock(&aclient.list_lock);
			//AC_LOG_DBG_LIM("get session(0x%x).", acStrm->sess_id);
			return acStrm;
		}
	}

	mutex_unlock(&aclient.list_lock);

	return NULL;
}

/************************************************************************
 * function: xr_acore_stream_get_by_scene
 * description: get stream instance by scene id and instance id
 * parameter:
 *		scene_id: adsp scene type id.		ins_id: instance id
 * return:
 *		NULL: failure
 *		other: success
 * Note:
 *		need remove audio client lock when in irq env
 ************************************************************************/
struct acore_stream *xr_acore_stream_get_by_scene(uint8_t scene_id, uint8_t ins_id)
{
	struct acore_stream *acStrm = NULL;

	//AUD_LOG_DBG_LIM(AUD_CORE, "scene_id(0x%x) ins_id(0x%x).", scene_id, ins_id);
	mutex_lock(&aclient.list_lock);

	list_for_each_entry(acStrm, &aclient.ac_strm_list, strm_list) {
		if ((acStrm->adsp_sc_t == scene_id) && (acStrm->adsp_ins_id == ins_id)) {
			mutex_unlock(&aclient.list_lock);
			return acStrm;
		}
	}

	mutex_unlock(&aclient.list_lock);

	return NULL;
}

struct acore_stream *xr_acore_stream_get_by_daiid(uint8_t dai_id)
{
	struct acore_stream *acStrm = NULL;

	mutex_lock(&aclient.list_lock);

	list_for_each_entry(acStrm, &aclient.ac_strm_list, strm_list) {
		if ((acStrm->sess_id & 0xFF) == dai_id) {
			mutex_unlock(&aclient.list_lock);
			return acStrm;
		}
	}

	mutex_unlock(&aclient.list_lock);

	return NULL;
}
/************************************************************************
 * function: xr_acore_stream_alloc
 * description: alloc stream instance, and bind by session id
 * parameter:
 *		session_id : identify stream
 *			bit[15:8]: scene id.		bit[7:0]: stream id
 * return:
 *		NULL: failure
 *		other: success
 ************************************************************************/
struct acore_stream *xr_acore_stream_alloc(uint16_t session_id)
{
	struct acore_stream *acStrm = NULL;
	int strm_dir = 0;
	int sc_type = 0;
	int ins_id = 0;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", session_id);

	if (atomic_read(&aclient.ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "adsp reset");
		return NULL;
	}

	/* update stream direction */
	strm_dir = xr_acore_get_stream_dir(session_id);
	if (strm_dir < 0) {
		AUD_LOG_ERR(AUD_CORE, "get stream dir fail(0x%x).", session_id);
		return NULL;
	}

	/* update stream scene type by session_id */
	sc_type = xr_acore_get_scene_id(session_id);
	if (sc_type < 0) {
		AUD_LOG_ERR(AUD_CORE, "session_id(0x%x) get scene fail.", session_id);
		return NULL;
	}

	/* update scene instance id by session_id */
	ins_id = xr_acore_get_ins_id(session_id);
	if (ins_id < 0) {
		AUD_LOG_ERR(AUD_CORE, "session_id(0x%x) get ins fail.", session_id);
		return NULL;
	}

	acStrm = kzalloc(sizeof(struct acore_stream), GFP_KERNEL);
	if (!acStrm) {
		AUD_LOG_ERR(AUD_CORE, "alloc struct fail: session id(0x%x).", session_id);
		return NULL;
	}

	spin_lock_init(&acStrm->strm_lock);

	/* init audio core stream */
	acStrm->fe_flag = 0;
	acStrm->be_flag = 0;
	acStrm->cb = NULL;
	acStrm->bypass_dsp = 0;
	acStrm->state = ACORE_STATE_IDLE;

	atomic_set(&acStrm->put_block_no, 0);
	atomic_set(&acStrm->rel_block_no, 0);
	acStrm->cur_len = 0;
	acStrm->total_len = 0;
	acStrm->cur_timestamp = 0;

	atomic_set(&acStrm->write_flag, 0);
	atomic_set(&acStrm->start_flag, 0);
	atomic_set(&acStrm->stop_flag, 0);
	atomic_set(&acStrm->resume_flag, 0);
	atomic_set(&acStrm->flush_flag, 0);
	atomic_set(&acStrm->last_frame, 0);

	/* init wait condition */
	init_waitqueue_head(&acStrm->cmd_wait_que);
	atomic_set(&acStrm->startup_wait, 0);
	atomic_set(&acStrm->start_wait, 0);
	atomic_set(&acStrm->stop_wait, 0);
	atomic_set(&acStrm->active_wait, 0);
	atomic_set(&acStrm->deactive_wait, 0);
	atomic_set(&acStrm->shutdown_wait, 0);
	atomic_set(&acStrm->timestamp_wait, 0);
	atomic_set(&acStrm->event_wait, 0);

	/* init stream mutex */
	mutex_init(&acStrm->cap_lock);
	mutex_init(&acStrm->play_lock);

	mutex_lock(&aclient.list_lock);
	list_add_tail(&acStrm->strm_list, &aclient.ac_strm_list);
	mutex_unlock(&aclient.list_lock);

	atomic_inc(&aclient.ac_num);
	/* update session id */
	acStrm->sess_id = session_id;

	/* update stream direction info */
	acStrm->strm_dir = (enum stream_dir)strm_dir;

	/* update scene type */
	acStrm->adsp_sc_t = (enum adsp_scene_type)sc_type;
	if (sc_type == ADSP_SCENE_OFFLOAD_PLAY) {
		/* init use gapless state */
		acStrm->use_gapless = 0;
		acStrm->initial_samples = 0;
		acStrm->trailing_samples = 0;
	}

	if ((sc_type == ADSP_SCENE_MMAP_PLAY) ||
		(sc_type == ADSP_SCENE_MMAP_RECORD)) {
		acStrm->mmap_offset_vaddr = xr_audio_memory_alloc(MMAP_OFFSET_MEM, NULL, &acStrm->mmap_offset_paddr, MMAP_OFFSET_SIZE);
		AUD_LOG_DBG(AUD_CORE, "acStrm->mmap_offset_paddr 0x%x.", acStrm->mmap_offset_paddr);
	} else
		acStrm->mmap_offset_vaddr = NULL;

	/* update instance id */
	acStrm->adsp_ins_id = (uint8_t)ins_id;

	acStrm->speech_status = false;

	atomic_set(&acStrm->init_flag, 1);

	return acStrm;
}

/************************************************************************
 * function: xr_acore_stream_prepare
 * description: prepare stream but not need alloc stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		EOK: success
 ************************************************************************/
int xr_acore_stream_prepare(struct acore_stream *ac_strm)
{
	int ret = EOK;
	unsigned long flags;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (atomic_read(&aclient.ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "adsp reset");
		return -1;
	}

	spin_lock_irqsave(&ac_strm->strm_lock, flags);

	ac_strm->state = ACORE_STATE_IDLE;

	atomic_inc(&aclient.ac_num);

	atomic_set(&ac_strm->init_flag, 1);

	spin_unlock_irqrestore(&ac_strm->strm_lock, flags);

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_idle
 * description: free stream but not destroy stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		EOK: success
 ************************************************************************/
void xr_acore_stream_idle(struct acore_stream *ac_strm)
{
	unsigned long flags;

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	spin_lock_irqsave(&ac_strm->strm_lock, flags);

	atomic_set(&ac_strm->init_flag, 0);

	atomic_dec(&aclient.ac_num);

	/* init audio core stream */
	ac_strm->fe_flag = 0;
	ac_strm->be_flag = 0;
	ac_strm->cb = NULL;
	ac_strm->bypass_dsp = 0;
	ac_strm->state = ACORE_STATE_IDLE;

	atomic_set(&ac_strm->put_block_no, 0);
	atomic_set(&ac_strm->rel_block_no, 0);
	ac_strm->cur_len = 0;
	ac_strm->total_len = 0;
	ac_strm->cur_timestamp = 0;

	atomic_set(&ac_strm->write_flag, 0);
	atomic_set(&ac_strm->start_flag, 0);
	atomic_set(&ac_strm->stop_flag, 0);
	atomic_set(&ac_strm->resume_flag, 0);
	atomic_set(&ac_strm->flush_flag, 0);
	atomic_set(&ac_strm->last_frame, 0);

	atomic_set(&ac_strm->startup_wait, 0);
	atomic_set(&ac_strm->start_wait, 0);
	atomic_set(&ac_strm->stop_wait, 0);
	atomic_set(&ac_strm->shutdown_wait, 0);
	atomic_set(&ac_strm->timestamp_wait, 0);
	atomic_set(&ac_strm->event_wait, 0);
	atomic_set(&ac_strm->start_rec_wait, 0);
	atomic_set(&ac_strm->stop_rec_wait, 0);
	atomic_set(&ac_strm->active_wait, 0);
	atomic_set(&ac_strm->deactive_wait, 0);

	ac_strm->speech_status = false;

	/* reset smem info */
	ac_strm->smem.vir_addr = NULL;
	ac_strm->smem.p_addr = 0;

	spin_unlock_irqrestore(&ac_strm->strm_lock, flags);
}

/************************************************************************
 * function: xr_acore_stream_free
 * description: free stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		NULL: failure
 *		other: success
 ************************************************************************/
int xr_acore_stream_free(struct acore_stream *ac_strm)
{
	int ret = EOK;

	AUD_LOG_DBG_LIM(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	mutex_lock(&aclient.list_lock);
	list_del(&ac_strm->strm_list);
	mutex_unlock(&aclient.list_lock);

	atomic_dec(&aclient.ac_num);

	kfree(ac_strm);

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_free_all
 * description: free all stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		NULL: failure
 *		other: success
 ************************************************************************/
void xr_acore_stream_free_all(void)
{
	struct acore_stream *acStrm = NULL;
	struct acore_stream *acStrm_temp;

	AUD_LOG_INFO(AUD_CORE, "begin.");

	if (!aclient.init_flag) {
		AUD_LOG_INFO(AUD_CORE, "acore uninit");
		return;
	}

	mutex_lock(&aclient.list_lock);

	list_for_each_entry_safe(acStrm, acStrm_temp, &aclient.ac_strm_list, strm_list) {
		list_del(&acStrm->strm_list);
		kfree(acStrm);
	}

	mutex_unlock(&aclient.list_lock);
}

/************************************************************************
 * function: xr_acore_stream_restartup
 * description: operation startup by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_restartup(struct acore_stream *ac_strm)
{
	int ret = EOK;
	int cnt = 0;

	AUD_LOG_DBG(AUD_CORE, "restart session(0x%x)", ac_strm->sess_id);

	while (atomic_read(&ac_strm->flush_flag)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "wait for flush completed");
		/* TODO: modify later */
		msleep(100);
		if (cnt++ > 10)
			break;
	}

	/* trigger stop before shutdown */
	ret = xr_acore_stream_trigger_stop(ac_strm);
	if (ret < 0)
		AUD_LOG_ERR(AUD_CORE, "no trigger stop");

	/* shutdown stream */
	ret = xr_acore_stream_shutdown(ac_strm);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "stream shutdown failure");
		return -EINVAL;
	}

	atomic_set(&ac_strm->put_block_no, 0);
	atomic_set(&ac_strm->rel_block_no, 0);

	ret = xr_acore_stream_startup(ac_strm);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "stream startup failure");
		return -EINVAL;
	}

	AUD_LOG_DBG(AUD_CORE, "complete.");

	return ret;
}

/************************************************************************
 * function: xr_acore_phone_stream_startup
 * description: operation startup by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_acore_phone_stream_startup(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *mievent;
#endif

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (atomic_read(&aclient.ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "adsp reset");
		return -1;
	}

	if (ac_strm->adsp_sc_t == ADSP_SCENE_LOOPBACK) {
		enum loopback_type lp_type = LP_TYPE_PCM_ALGO;

		lp_type = xr_loopback_type_query();
		if (lp_type >= LP_TYPE_MAX) {
			AUD_LOG_INFO(AUD_CORE, "loopback type(%d) unexpect.", lp_type);
			lp_type = LP_TYPE_PCM_ALGO;
		}
		ac_strm->lp_type = lp_type;
	}

	/* get operation function by stream state */
	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (xr_acore_check_kwsrelated_scene(ac_strm->adsp_sc_t))
		xr_audio_calibration_stream_set_cal(ac_strm);

	if (ops->startup) {
		/* init share memory head info */
		if (ac_strm->smem.vir_addr) {
			smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
			smem_head_ptr->w_off = 0;
			smem_head_ptr->r_off = 0;
			smem_head_ptr->flag = 0;
			smem_head_ptr->len = 0;
			AUD_LOG_DBG(AUD_CORE, "w_off(%d) r_off(%d) flag(%d) len(%d)",
				smem_head_ptr->w_off, smem_head_ptr->r_off,
				smem_head_ptr->flag, smem_head_ptr->len);
		}

		if (ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL) {
			enum voice_type voice_type = VOICE_TYPE_NORMAL;

			voice_type = xr_voice_type_query();
			xr_acore_set_pcie_bar_addr(ac_strm, voice_type);
		}

		atomic_set(&ac_strm->startup_wait, 1);
		ret = ops->startup(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "%s: startup failure", __func__);
			return ret;
		}

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_PREPARE;
		/* wait for dsp startup ack */
		ret = wait_event_timeout(ac_strm->cmd_wait_que,
			!atomic_read(&ac_strm->startup_wait), WAIT_TIMEOUT);
		if (!ret && atomic_read(&ac_strm->startup_wait)) {
			ret = -EINVAL;
				AUD_LOG_ERR(AUD_CORE, "audio ipc timeout startup timeout. state=%d wait=%d",
					ac_strm->state, atomic_read(&ac_strm->startup_wait));
				//xr_audio_dump_ipc();
				get_adsp_time();
				xr_audio_adsp_uncache_log_dump();
				/* TODO: reset adsp */
#if IS_ENABLED(CONFIG_MIEV)
				mievent  = cdev_tevent_alloc(906001052);
				cdev_tevent_add_str(mievent, "Keyword", "adsp timeout");
				cdev_tevent_write(mievent);
				cdev_tevent_destroy(mievent);
#endif
		} else if (ac_strm->state == ACORE_STATE_IDLE) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "startup fail. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->startup_wait));
#if IS_ENABLED(CONFIG_MIEV)
			mievent  = cdev_tevent_alloc(906001301);
			cdev_tevent_add_str(mievent, "Keyword", "adsp ack fail");
			cdev_tevent_write(mievent);
			cdev_tevent_destroy(mievent);
#endif
		} else {
			if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_RECORD) {
				ret = xr_acore_set_frames_info(ac_strm);
				if (ret < 0) {
					AUD_LOG_ERR(AUD_CORE, "set frames info failure");
					return -EINVAL;
				}
			} else if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY) {
				/* TODO: set gapless info if gapless mode is true */
				AUD_LOG_INFO(AUD_CORE, "gapless mode=%d",
					ac_strm->use_gapless);
				/* TODO: clear gaplss use flag */
			} else
				AUD_LOG_DBG(AUD_CORE, "sceneid=%d", ac_strm->adsp_sc_t);
			ret = EOK;
		}
	} else {
		AUD_LOG_INFO(AUD_CORE,
			"current state(%d) unsupport startup operation",
			(uint8_t)ac_strm->state);
	}

	if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) {
		ret = xr_audif_ap_dma_alloc(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "alloc tx dma failed");
			return -1;
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD) {
		ret = xr_audif_ar_dma_alloc(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "alloc rx dma failed");
			return -1;
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) {
		ret = xr_audif_da3_dma_alloc(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "alloc tx dma failed");
			return -1;
		}
	} else
		AUD_LOG_DBG(AUD_CORE, "sceneid=%d", ac_strm->adsp_sc_t);

	if (xr_acore_check_kwsrelated_scene(ac_strm->adsp_sc_t) == false)
		xr_audio_calibration_stream_set_cal(ac_strm);

	AUD_LOG_DBG(AUD_CORE, "sess id(0x%x) exit.", ac_strm->sess_id);

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_startup
 * description: operation startup by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_startup(struct acore_stream *ac_strm)
{
	int ret = EOK;
	bool usb_scene = (ac_strm->port_id == XR_AUDIO_USB_RX ||
		ac_strm->port_id == XR_AUDIO_USB_TX);

	xr_acore_usb_cfg_lock(usb_scene);
	ret = xr_acore_phone_stream_startup(ac_strm);
	xr_acore_usb_cfg_unlock(usb_scene);

	return ret;
}

static void xr_acore_release_usb_with_recover(struct acore_stream *ac_strm)
{
	int usb_port_type = -1;
	bool *usb_active = NULL;
	int ret;

	if (((ac_strm->port_id == XR_AUDIO_USB_RX) ||
	    (ac_strm->port_id == XR_AUDIO_USB_TX)) &&
	     ac_strm->be_flag) {
		ret = xr_audio_usb_offload_param_release(
			ac_strm->strm_dir, ac_strm->dai_fmt, ac_strm->usb_card_id);
		if (ret < 0)
			AUD_LOG_ERR(AUD_CORE, "usb parameter release fail");
		if (ac_strm->port_id == XR_AUDIO_USB_RX)
			ac_strm->rx_usb_active = false;
		else if (ac_strm->port_id == XR_AUDIO_USB_TX)
			ac_strm->tx_usb_active = false;
	} else
		AUD_LOG_DBG(AUD_CORE, "portid=%d", ac_strm->port_id);

	if (ac_strm->strm_dir == STRM_DIR_PLAYBACK && ac_strm->rx_usb_active) {
		usb_active = &ac_strm->rx_usb_active;
		usb_port_type = XR_AUDIO_USB_RX;
	} else if (ac_strm->strm_dir == STRM_DIR_CAPTURE && ac_strm->tx_usb_active) {
		usb_active = &ac_strm->tx_usb_active;
		usb_port_type = XR_AUDIO_USB_TX;
	} else
		AUD_LOG_DBG(AUD_CORE, "streamdir=%d", ac_strm->strm_dir);

	if (usb_active) {
		bool port_found = false;

		for (int i = 0; i < ac_strm->port_num; i++) {
			if (ac_strm->port_info[i] == usb_port_type) {
				port_found = true;
				break;
			}
		}
		if (port_found) {
			ret = xr_audio_usb_offload_param_release(
				ac_strm->strm_dir, ac_strm->dai_fmt, ac_strm->usb_card_id);
			if (ret < 0)
				AUD_LOG_ERR(AUD_CORE, "usb parameter release fail");
			*usb_active = false;
		}
	}
}


static int xr_acore_phone_stream_shutdown(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->state == ACORE_STATE_IDLE) {
		ac_strm->fe_flag = 0;
		AUD_LOG_DBG(AUD_CORE, "session(0x%x) already shutdown.", ac_strm->sess_id);
		return ret;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		AUD_LOG_INFO(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->shutdown) {
		/* update fe flag */
		ac_strm->fe_flag = 0;

		/* update audio core stream state */
		atomic_set(&ac_strm->shutdown_wait, 1);

		ret = ops->shutdown(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "shutdown failure");
			/* resume fe flag */
			ac_strm->fe_flag = 1;

			return ret;
		}

		ac_strm->state = ACORE_STATE_IDLE;
		if (atomic_read(&aclient.ssr_flag)) {
			AUD_LOG_INFO(AUD_CORE, "adsp reset");
			/* release audio usb */
			xr_acore_release_usb_with_recover(ac_strm);
			return ret;
		}

		/* wait for dsp shutdown ack */
		ret = wait_event_timeout(ac_strm->cmd_wait_que,
			!atomic_read(&ac_strm->shutdown_wait), WAIT_TIMEOUT);
		if (!ret && atomic_read(&ac_strm->shutdown_wait)) {
			//ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "audio ipc timeout shutdown timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->shutdown_wait));
			/* dump audio ipc */
			get_adsp_time();
			aclient.acore0_ipc->ops->dump(NULL);
			xr_audio_adsp_uncache_log_dump();
		} else {
			ret = EOK;
			AUD_LOG_DBG(AUD_CORE, "shutdown success");
		}

		/* release audio usb */
		xr_acore_release_usb_with_recover(ac_strm);
	} else {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "current state(%d) unsupport shutdown operation",
			(uint8_t)ac_strm->state);
	}

	AUD_LOG_DBG(AUD_CORE, "sess id(%d) completed.", ac_strm->sess_id);

	return ret;
}
/************************************************************************
 * function: xr_acore_stream_shutdown
 * description: operation shutdown by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_shutdown(struct acore_stream *ac_strm)
{
	int ret = EOK;
	bool usb_scene = (ac_strm->port_id == XR_AUDIO_USB_RX ||
		ac_strm->port_id == XR_AUDIO_USB_TX);

	xr_acore_usb_cfg_lock(usb_scene);
	ret = xr_acore_phone_stream_shutdown(ac_strm);
	xr_acore_usb_cfg_unlock(usb_scene);

	return ret;
}
static int xr_acore_phone_stream_trigger_start(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (atomic_read(&aclient.ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "adsp reset");
		return -1;
	}

	switch (ac_strm->adsp_sc_t) {
	case ADSP_SCENE_NORMAL_PLAY:
	case ADSP_SCENE_FAST_PLAY:
	case ADSP_SCENE_VOIP_DL:
	case ADSP_SCENE_MUSIC_INCALL_PLAY:
	case ADSP_SCENE_DIRECT_PLAY:
	case ADSP_SCENE_PROXY_DL:
		if (atomic_read(&ac_strm->write_flag) == 0) {
			atomic_set(&ac_strm->start_flag, 1);
			AUD_LOG_DBG(AUD_CORE, "set session(0x%x) start flag.", ac_strm->sess_id);
			return ret;
		}
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", ac_strm->adsp_sc_t);
		break;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->start) {
		atomic_set(&ac_strm->start_wait, 1);

		ret = ops->start(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "start failure");
			return ret;
		}

		AUD_LOG_DBG(AUD_CORE, "wait for start ack. wait=%d",
			atomic_read(&ac_strm->start_wait));
		/* wait for dsp start ack */
		ret = wait_event_timeout(ac_strm->cmd_wait_que,
			!atomic_read(&ac_strm->start_wait), WAIT_TIMEOUT);
		if (!ret && atomic_read(&ac_strm->start_wait)) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "audio ipc timeout start timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->start_wait));
			/* dump audio ipc */
			get_adsp_time();
			aclient.acore0_ipc->ops->dump(NULL);
			xr_audio_adsp_uncache_log_dump();
			/* update audio core stream state */
			ac_strm->state = ACORE_STATE_PREPARE;

			return ret;
		}

		ret = EOK;

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_RUN;

		/* send pending calibration params after state becomes RUN */
		xr_audio_calibration_stream_set_cal(ac_strm);

		if ((ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
			(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) ||
			(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
			AUD_LOG_DBG(AUD_CORE, "start ultra stream(%d)", ac_strm->adsp_sc_t);
			/* start ultra stream */
			xr_audif_start(ac_strm);
		}

		/*current share memory head info*/
		if (ac_strm->smem.vir_addr) {
			struct adsp_pcm_smem_head *smem_head_ptr = NULL;
			int rel_blks, put_blks;

			smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
			rel_blks = atomic_read(&ac_strm->rel_block_no);
			put_blks = atomic_read(&ac_strm->put_block_no);
			AUD_LOG_DBG(AUD_CORE,
				"w_off(%d) r_off(%d). put(%d) release(%d)",
				smem_head_ptr->w_off, smem_head_ptr->r_off,
				put_blks, rel_blks);
		}

		if (ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL)
			xr_acore_voice_speech_on_off(ac_strm, true);

	} else {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "current state(%d) unsupport start operation",
			(uint8_t)ac_strm->state);
	}

	return ret;
}
/************************************************************************
 * function: xr_acore_stream_trigger_start
 * description: operation start by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_start(struct acore_stream *ac_strm)
{
	int ret = EOK;

	ret = xr_acore_phone_stream_trigger_start(ac_strm);

	return ret;
}

int xr_acore_phone_stream_trigger_stop(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_INFO(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->state == ACORE_STATE_IDLE) {
		atomic_set(&ac_strm->start_flag, 0);
		AUD_LOG_INFO(AUD_CORE, "clear session(0x%x) start flag.",
			ac_strm->sess_id);
		return ret;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)",
			ac_strm->state);
		return ret;
	}

	if (ops->stop) {
		if (ac_strm->speech_status == true)
			xr_acore_voice_speech_on_off(ac_strm, false);

		if ((ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
			(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) ||
			(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
			AUD_LOG_DBG(AUD_CORE, "stop ultra stream(%d)", ac_strm->adsp_sc_t);
			/* stop ultra stream */
			xr_audif_stop(ac_strm);
		}

		atomic_set(&ac_strm->stop_wait, 1);

		ret = ops->stop(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "stop failure");
			return ret;
		}
		if (atomic_read(&aclient.ssr_flag)) {
			AUD_LOG_INFO(AUD_CORE, "adsp reset");
			return ret;
		}

		AUD_LOG_DBG_LIM(AUD_CORE, "wait for stop ack. wait=%d",
			atomic_read(&ac_strm->stop_wait));
		/* wait for dsp stop ack */
		ret = wait_event_timeout(ac_strm->cmd_wait_que,
				!atomic_read(&ac_strm->stop_wait), WAIT_TIMEOUT);
		if (!ret && atomic_read(&ac_strm->stop_wait)) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "audio ipc timeout stop timeout. state=%d wait=%d",
				ac_strm->state, atomic_read(&ac_strm->stop_wait));
			/* dump audio ipc */
			get_adsp_time();
			aclient.acore0_ipc->ops->dump(NULL);
			xr_audio_adsp_uncache_log_dump();
			return ret;
		}

		ret = EOK;

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_PREPARE;

		if ((ac_strm->adsp_sc_t != ADSP_SCENE_ULTRA_FAST_PLAY) &&
			(ac_strm->adsp_sc_t != ADSP_SCENE_ULTRA_HAPTIC) &&
			(ac_strm->adsp_sc_t != ADSP_SCENE_ULTRA_FAST_RECORD)) {
			/* reset share memory head */
			if (ac_strm->smem.vir_addr) {
				struct adsp_pcm_smem_head *smem_head_ptr = NULL;

				smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
				smem_head_ptr->w_off = 0;
				smem_head_ptr->r_off = 0;
				AUD_LOG_DBG(AUD_CORE, "w_off(%d) r_off(%d).", smem_head_ptr->w_off,
					smem_head_ptr->r_off);
			}
			/* reset frame count */
			atomic_set(&ac_strm->rel_block_no, 0);
			atomic_set(&ac_strm->put_block_no, 0);
		}
	} else {
		ret = EOK;
		AUD_LOG_INFO(AUD_CORE, "current state(%d)", (uint8_t)ac_strm->state);
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_stop
 * description: operation stop by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_stop(struct acore_stream *ac_strm)
{
	int ret = EOK;

	ret = xr_acore_phone_stream_trigger_stop(ac_strm);

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_pause
 * description: operation pause by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_pause(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
		xr_audif_stop(ac_strm);

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_PAUSE;
		return ret;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_INFO(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->pause) {
		ret = ops->pause(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "pause failure");
			return ret;
		}

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_PAUSE;
	} else {
		//ret = -EINVAL;
		AUD_LOG_INFO(AUD_CORE, "current state(%d) unsupport pause operation",
			(uint8_t)ac_strm->state);
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_resume
 * description: operation resume by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_resume(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
		xr_audif_start(ac_strm);
		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_RUN;
		return ret;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->resume) {
		ret = ops->resume(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "resume failure");
			return ret;
		}

		/* update audio core stream state */
		ac_strm->state = ACORE_STATE_RUN;
	} else {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "current state(%d) unsupport resume operation",
			(uint8_t)ac_strm->state);
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_flush
 * description: operation flush by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_flush(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
		AUD_LOG_INFO(AUD_CORE, "flush operation in scene(%d).",
			ac_strm->adsp_sc_t);
		return ret;
	}

	if (ac_strm->state == ACORE_STATE_RUN) {
		/* pause stream and will be resume after stream flush */
		AUD_LOG_DBG_LIM(AUD_CORE, "flush stream.");

		ret = xr_acore_stream_trigger_pause(ac_strm);
		if (ret < 0)
			AUD_LOG_INFO_LIM(AUD_CORE, "pause stream before flush fail.");
		else
			atomic_set(&ac_strm->resume_flag, 1);
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->flush) {
		atomic_set(&ac_strm->flush_flag, 1);
		ret = ops->flush(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "flush failure");
			return ret;
		}
	} else {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "current state(%d) unsupport flush operation",
			(uint8_t)ac_strm->state);
	}

	/* reinit share memory head info */
	if ((ac_strm->adsp_sc_t == ADSP_SCENE_MMAP_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_MMAP_RECORD)) {
		ret = xr_acore_mmap_offset_init(ac_strm->adsp_sc_t, ac_strm->mmap_offset_vaddr);
		if (ret < 0)
			AUD_LOG_ERR(AUD_CORE, "init mmap offset info fail");
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_drain
 * description: operation drain by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_drain(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_PLAY) {
		AUD_LOG_INFO(AUD_CORE, "just support drain on compress playback scene");
		return ret;
	}

	atomic_set(&ac_strm->last_frame, 0);
	smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);

	if (ac_strm->cur_len) {
		smem_head_ptr->len = ac_strm->cur_len;
		atomic_inc(&ac_strm->put_block_no);
		/* update write offset info to share memory head */
		smem_head_ptr->w_off = atomic_read(&ac_strm->put_block_no);
	} else
		smem_head_ptr->len = ac_strm->smem.periods_size;

	smem_head_ptr->flag = 1;
	AUD_LOG_DBG(AUD_CORE, "last frame len:%d. w_off:%d, r_off:%d",
		smem_head_ptr->len, smem_head_ptr->w_off, smem_head_ptr->r_off);

	AUD_LOG_DBG(AUD_CORE, "drain start");
	/* wait for dsp drain complete ack */
	ret = wait_event_timeout(ac_strm->cmd_wait_que,
		atomic_read(&ac_strm->last_frame), DRAIN_WAIT_TIMEOUT);
	if (!ret) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "drain timeout. state=%d", ac_strm->state);
		return ret;
	}

	AUD_LOG_DBG(AUD_CORE, "drain stop");
	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_next_track
 * description: operation next track by stream instance
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_next_track(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct acore_stream_ops *ops = NULL;

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	if (ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_PLAY) {
		AUD_LOG_INFO(AUD_CORE, "just support next on compress playback scene");
		return ret;
	}

	/* TODO: send new gapless info if gapless update */

	/* wait for dsp drain complete ack */
	ret = wait_event_timeout(ac_strm->cmd_wait_que,
		!atomic_read(&ac_strm->last_frame), WAIT_TIMEOUT);
	if (!ret) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "startup fail. state=%d", ac_strm->state);
		return ret;
	}

	ops = xr_stream_ops_get(ac_strm);
	if (!ops) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "get ops failure by state(%d)", ac_strm->state);
		return ret;
	}

	if (ops->next_track) {
		ret = ops->next_track(ac_strm);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "next track failure");
			return ret;
		}
	} else {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "current state(%d) unsupport next track operation",
			(uint8_t)ac_strm->state);
	}

	return ret;
}


/************************************************************************
 * function: xr_acore_stream_data_send
 * description: send playback data
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : data buffer info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_data_send(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	int ret = EOK;
	int bytes_per_blk = 0;
	//void *buf_seek = NULL;
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;
	int blk_num = p_buf.size / (ac_strm->smem.periods_size *
				xr_acore_get_bytes_per_sample(ac_strm));
	int cnt = 0;

	ac_strm->total_len += p_buf.size;

	if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY)
		bytes_per_blk = ac_strm->smem.periods_size;
	else
		bytes_per_blk = (ac_strm->smem.periods_size *
			xr_acore_get_bytes_per_sample(ac_strm));

	blk_num = (p_buf.size + ac_strm->cur_len) /
		bytes_per_blk;
	/* calculate remaining data length */
	ac_strm->cur_len = (p_buf.size + ac_strm->cur_len) %
		bytes_per_blk;

	while (atomic_read(&ac_strm->flush_flag)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "wait for flush completed");
		msleep(20);
		if (cnt++ > 10)
			break;
	}

	switch (ac_strm->adsp_sc_t) {
	case ADSP_SCENE_HAPTIC:
	case ADSP_SCENE_NORMAL_PLAY:
	case ADSP_SCENE_FAST_PLAY:
	case ADSP_SCENE_VOIP_DL:
	case ADSP_SCENE_SPATIAL_PLAY:
	case ADSP_SCENE_KARAOKE_DL:
	case ADSP_SCENE_MUSIC_INCALL_PLAY:
	case ADSP_SCENE_DIRECT_PLAY:
	case ADSP_SCENE_OFFLOAD_PLAY:
	case ADSP_SCENE_CORE1_PLAY:
	case ADSP_SCENE_PROXY_DL: {
		int put_blks, rel_blks;

		if (!blk_num) {
			AUD_LOG_INFO_LIM(AUD_CORE,
				"Incomplete data block. b_size(%d) p_size(%d) c_len(%d)",
				p_buf.size, ac_strm->smem.periods_size, ac_strm->cur_len);
			return ret;
		}

		atomic_add(blk_num, &ac_strm->put_block_no);
		smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
		/* update write offset info to share memory head */
		smem_head_ptr->w_off = atomic_read(&ac_strm->put_block_no);
		smem_head_ptr->len = bytes_per_blk;

		/* correction put frame number when over boundary.
		 *  note: During the write operation, if interrupted
		 *        by the stop operation. So the write operation
		 *        at this time is invalid and cannot be included
		 *        in the frame count.
		 */

		rel_blks = atomic_read(&ac_strm->rel_block_no);
		put_blks = atomic_read(&ac_strm->put_block_no);
		if (put_blks > rel_blks + ac_strm->smem.periods_num)
			AUD_LOG_INFO_LIM(AUD_CORE, "over-boundary: put(%d) release(%d)",
				put_blks, rel_blks);

		AUD_LOG_DBG_LIM(AUD_CORE, "put(%d) release(%d) len(%d)",
			put_blks, rel_blks, smem_head_ptr->len);
		break;
	}
	case ADSP_SCENE_ULTRA_FAST_PLAY:
		ret = xr_audif_ap_buf_put(ac_strm, p_buf);
		if (ret < 0) {
			AUD_LOG_INFO_LIM(AUD_CORE, "scene(%d) send failure.",
			ac_strm->adsp_sc_t);
		}
		break;
	case ADSP_SCENE_ULTRA_HAPTIC:
		ret = xr_audif_da3_buf_put(ac_strm, p_buf);
		if (ret < 0) {
			AUD_LOG_INFO_LIM(AUD_CORE, "scene(%d) send failure.",
			ac_strm->adsp_sc_t);
		}
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", ac_strm->adsp_sc_t);
		break;
	}

	/* trigger resume when resume flag set */
	if ((ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY) &&
		atomic_read(&ac_strm->resume_flag)) {
		ret = xr_acore_stream_trigger_resume(ac_strm);
		if (ret < 0)
			AUD_LOG_INFO_LIM(AUD_CORE, "resume stream after flush fail.");
		else
			atomic_set(&ac_strm->resume_flag, 0);
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_data_recv
 * description: receive capture data
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : data buffer info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_data_recv(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	int ret = EOK;
	int blk_num = 0;

	struct adsp_pcm_smem_head *smem_head_ptr = NULL;

	/* print debug info */
	if ((atomic_read(&ac_strm->put_block_no) % FRAME_PRINT_FREQ) == 0) {
		AUD_LOG_DBG_LIM(AUD_CORE, "sess(0x%x): frame no(%d) total len(%d)",
			ac_strm->sess_id, atomic_read(&ac_strm->put_block_no),
			ac_strm->total_len);
	}

	switch (ac_strm->adsp_sc_t) {
	case ADSP_SCENE_OFFLOAD_RECORD:
		blk_num = p_buf.size / ac_strm->smem.periods_size;
		smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);

		atomic_add(blk_num, &ac_strm->put_block_no);
		ac_strm->total_len += p_buf.size;

		/* update read offset info to share memory head */
		smem_head_ptr->r_off = atomic_read(&ac_strm->put_block_no);

		break;
	case ADSP_SCENE_NORMAL_RECORD:
	case ADSP_SCENE_FAST_RECORD:
	case ADSP_SCENE_VOIP_UL:
	case ADSP_SCENE_VOICE_CALL_RECORD:
	case ADSP_SCENE_MULTIMIC_RECORD:
	case ADSP_SCENE_PROXY_UL:
		blk_num = p_buf.size / (ac_strm->smem.periods_size *
				xr_acore_get_bytes_per_sample(ac_strm));
		smem_head_ptr = (ac_strm->smem.vir_addr - SMEM_HEAD_SIZE);
		atomic_add(blk_num, &ac_strm->put_block_no);
		ac_strm->total_len += p_buf.size;

		/* update read offset info to share memory head */
		smem_head_ptr->r_off = atomic_read(&ac_strm->put_block_no);

		break;
	case ADSP_SCENE_ULTRA_FAST_RECORD:
		ret = xr_audif_ar_buf_put(ac_strm, p_buf);
		if (ret < 0)
			AUD_LOG_ERR_LIM(AUD_CORE, "scene(%d) send failure.", ac_strm->adsp_sc_t);
		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", ac_strm->adsp_sc_t);
		break;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_frames_info
 * description: get timestamp from adsp
 * parameter:
 *              ac_strm : stream instance
 *              timestamp : Relative timestamp information from startup.
 *                                      in milliseconds
 * return:
 *              0: success
 *              other: failure
 ************************************************************************/
int xr_acore_get_timestamp_info(struct acore_stream *ac_strm, uint32_t *timestamp)
{
	int ret = 0;
	struct xring_aud_msg frames_info_msg = {0};

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if ((ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_RECORD) &&
		(ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_PLAY)) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_RECORD) {
		*timestamp = ac_strm->cur_timestamp;
		AUD_LOG_INFO_LIM(AUD_CORE, "timestamp is %d", ac_strm->cur_timestamp);
		return 0;
	}

	/* fill message */
	frames_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	frames_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	frames_info_msg.header.cmd_id = ADSP_AUD_CTRL;
	frames_info_msg.header.func_id = ADSP_AUD_CTRL_GET_TIMESTAMP;
	frames_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(uint32_t);
	frames_info_msg.header.result = 0;
	frames_info_msg.header.msg_source = AP_AUDIO_MSG;

	atomic_set(&ac_strm->timestamp_wait, 1);

	/* send pause message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&frames_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		*timestamp = 0;
		AUD_LOG_ERR(AUD_CORE, "send timestamp info get message failure.");
		return ret;
	}

	/* wait for get timestamp ack */
	ret = wait_event_timeout(ac_strm->cmd_wait_que,
		!atomic_read(&ac_strm->timestamp_wait), WAIT_TIMEOUT);
	if (!ret) {
		ret = -EINVAL;
		*timestamp = 0;
		AUD_LOG_INFO(AUD_CORE, "get timestamp fail. state=%d", ac_strm->state);
	} else {
		*timestamp = ac_strm->cur_timestamp;
		AUD_LOG_INFO_LIM(AUD_CORE, "timestamp is %d", ac_strm->cur_timestamp);
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_frames_info
 * description: set frames of compress stream one buffer block to adsp
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_frames_info(struct acore_stream *ac_strm)
{
	int ret = 0;
	struct xring_aud_msg frames_info_msg = {0};
	uint32_t *frames_per_blk = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if (ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_RECORD) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	/* fill message */
	frames_info_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	frames_info_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	frames_info_msg.header.cmd_id = ADSP_AUD_CTRL;
	frames_info_msg.header.func_id = ADSP_AUD_CTRL_SET_FRAME_PER_BLK;
	frames_info_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(uint32_t);
	frames_info_msg.header.result = 0;
	frames_info_msg.header.msg_source = AP_AUDIO_MSG;

	/* update frames info */
	frames_per_blk = (uint32_t *)&frames_info_msg.data[0];
	*frames_per_blk = (uint32_t)(aclient.frames_per_blk & 0xFFFF);

	AUD_LOG_DBG(AUD_CORE, "frames is %d", *frames_per_blk);

	/* send pause message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&frames_info_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send frames info message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_get_frames_info
 * description: get frames of compress stream one buffer block
 * parameter:
 *		void
 * return:
 *		>=0: frames number
 *		<0: failure
 ************************************************************************/
int xr_acore_get_frames_info(void)
{
	int frames = aclient.frames_per_blk;

	return frames;
}

/************************************************************************
 * function: xr_acore_set_gapless_info
 * description: set gapless info on compress playback scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_gapless_info(struct acore_stream *ac_strm,
	uint32_t type, uint32_t value)
{
	int ret = EOK;

	if (ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_PLAY) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "stream scene(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	if (aclient.gapless_mode == false) {
		AUD_LOG_INFO(AUD_CORE, "gapless mode is false.");
		return ret;
	}

	if (type == PARAMS_GAPLESS_INIT_SAMPS) {
		ac_strm->initial_samples = value;
		AUD_LOG_INFO(AUD_CORE, "initial samples:%d.", ac_strm->initial_samples);
	} else if (type == PARAMS_GAPLESS_TRAIL_SAMPS) {
		ac_strm->trailing_samples = value;
		AUD_LOG_INFO(AUD_CORE, "trailing samples:%d.", ac_strm->trailing_samples);
	} else
		AUD_LOG_DBG(AUD_CORE, "type=%d", type);

	ac_strm->use_gapless = 1;

	return ret;
}

/************************************************************************
 * function: xr_acore_kws_ec_ref
 * description: kws ec ref on voice trigger scene
 * parameter:
 *		ac_strm : stream instance
 *		type	: gapless info type
 *		value	: parameter value
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_kws_ec_ref(struct acore_stream *ac_strm, struct ec_ctrl *kws_ec_ref)
{
	int ret = 0;
	struct xring_aud_msg kws_ec_ref_msg = {0};
	struct ec_ctrl *kws_ec_info;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if (xr_acore_check_kwsrelated_scene(ac_strm->adsp_sc_t) == false) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	kws_ec_ref_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	kws_ec_ref_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	kws_ec_ref_msg.header.cmd_id = ADSP_PARAM_CTRL;
	kws_ec_ref_msg.header.func_id = ADSP_PARAM_CTRL_EC;
	kws_ec_ref_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct ec_ctrl);
	kws_ec_ref_msg.header.result = 0;
	kws_ec_ref_msg.header.msg_source = AP_AUDIO_MSG;

	kws_ec_info = (struct ec_ctrl *)&kws_ec_ref_msg.data[0];
	kws_ec_info->ec_type = kws_ec_ref->ec_type;
	kws_ec_info->port_id = xr_acore_reference_config_port(kws_ec_ref->port_id);
	kws_ec_info->channel = kws_ec_ref->channel;
	kws_ec_info->bit_width = kws_ec_ref->bit_width;
	kws_ec_info->sample_rate = kws_ec_ref->sample_rate;

	ret = xr_acore_message_send((struct xring_aud_msg *)&kws_ec_ref_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send kws ec ref msg failure.");
		return ret;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_nne_open
 * description: nne hw open
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_nne_open(struct acore_stream *ac_strm)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};

	/* fill message */
	nne_model_ipc_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	nne_model_ipc_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	nne_model_ipc_msg.header.cmd_id = ADSP_NNE_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_NNE_CTRL_OPEN;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct nne_module_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	AUD_LOG_INFO(AUD_COMM, "session 0x%x", ac_strm->sess_id);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	return ret;
}

/************************************************************************
 * function: xr_acore_nne_load
 * description: nne model load
 * parameter:
 *		data : struct nne_module_info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_nne_load(struct acore_stream *ac_strm, struct adsp_nne_module_info *data)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};
	struct adsp_nne_module_info *nne_load_module_info;

	atomic_set(&aclient.nne_load_wait, 1);
	/* fill message */
	nne_model_ipc_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	nne_model_ipc_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	nne_model_ipc_msg.header.cmd_id = ADSP_NNE_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_NNE_CTRL_LOAD;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct adsp_nne_module_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	/* update reg read info */
	nne_load_module_info = (struct adsp_nne_module_info *)&nne_model_ipc_msg.data[0];
	memcpy(nne_load_module_info, data, sizeof(struct adsp_nne_module_info));

	AUD_LOG_INFO(AUD_COMM, "session 0x%x scene_id %d  module_num %d",
		ac_strm->sess_id, nne_load_module_info->scene_id, nne_load_module_info->module_num);

	for (int j = 0; j < nne_load_module_info->module_num; j++)
		AUD_LOG_DBG(AUD_COMM, "nne module info module_id=%d name=%s type=%d priority=%d modelAddr=0x%x modelSize=0x%x, arena_size=0x%x",
						nne_load_module_info->nne_mudule[j].id, nne_load_module_info->nne_mudule[j].name,
						nne_load_module_info->nne_mudule[j].type, nne_load_module_info->nne_mudule[j].priority,
						nne_load_module_info->nne_mudule[j].modelAddr, nne_load_module_info->nne_mudule[j].modelSize,
						nne_load_module_info->nne_mudule[j].arena_size);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	ret = wait_event_timeout(aclient.nne_wait_que,
				!atomic_read(&aclient.nne_load_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&aclient.nne_load_wait)) {
		ret = -1;
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout nne load timeout. ssr flag=%d wait=%d",
				atomic_read(&aclient.ssr_flag), atomic_read(&aclient.nne_load_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "nne load success");
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_nne_unload
 * description: nne model unload
 * parameter:
 *		data : struct nne_module_info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_nne_unload(struct acore_stream *ac_strm, struct adsp_nne_module_info *data)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};
	struct adsp_nne_module_info *nne_load_module_info;

	atomic_set(&aclient.nne_unload_wait, 1);

	/* fill message */
	nne_model_ipc_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	nne_model_ipc_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	nne_model_ipc_msg.header.cmd_id = ADSP_NNE_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_NNE_CTRL_UNLOAD;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct adsp_nne_module_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	/* update reg read info */
	nne_load_module_info = (struct adsp_nne_module_info *)&nne_model_ipc_msg.data[0];
	memcpy(nne_load_module_info, data, sizeof(struct adsp_nne_module_info));

	AUD_LOG_INFO(AUD_COMM, "session 0x%x scene_id %d  module_num %d",
		ac_strm->sess_id, nne_load_module_info->scene_id, nne_load_module_info->module_num);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	ret = wait_event_timeout(aclient.nne_wait_que,
				!atomic_read(&aclient.nne_unload_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&aclient.nne_unload_wait)) {
		ret = -1;
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout nne unload timeout. ssr_flag=%d wait=%d",
				atomic_read(&aclient.ssr_flag), atomic_read(&aclient.nne_unload_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "nne unload success");
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_nne_close
 * description: nne hw close
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_nne_close(struct acore_stream *ac_strm)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};

	/* fill message */
	nne_model_ipc_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	nne_model_ipc_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	nne_model_ipc_msg.header.cmd_id = ADSP_NNE_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_NNE_CTRL_CLOSE;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct nne_module_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	AUD_LOG_INFO(AUD_COMM, "session 0x%x", ac_strm->sess_id);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	return ret;
}

/************************************************************************
 * function: xr_acore_speech_bandwidth
 * description: set voice bandwidth
 * parameter:
 *		ac_strm : stream instance
 *		band	: bacndwidth
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_speech_bandwidth(struct acore_stream *ac_strm, enum speech_band band)
{
	int ret = 0;
	struct xring_aud_msg speech_bandwidth_msg = {0};
	uint32_t *band_info = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if ((ac_strm->adsp_sc_t != ADSP_SCENE_VOICE_CALL_DL) &&
		(ac_strm->adsp_sc_t != ADSP_SCENE_VOICE_CALL_UL)) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}


	/* fill message */
	speech_bandwidth_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	speech_bandwidth_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	speech_bandwidth_msg.header.cmd_id = ADSP_VOICE_CTRL;
	speech_bandwidth_msg.header.func_id = ADSP_VOICE_CTRL_SET_BANDWIDTH;
	speech_bandwidth_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(uint32_t);
	speech_bandwidth_msg.header.msg_source = AP_AUDIO_MSG;

	band_info = (uint32_t *)&speech_bandwidth_msg.data[0];
	*band_info = (uint32_t)band;

	ret = xr_acore_message_send((struct xring_aud_msg *)&speech_bandwidth_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send speech bandwidth failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_volume
 * description: set vol
 * parameter:
 *		ac_strm : stream instance
 *		volume	: vol
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_set_volume(struct acore_stream *ac_strm, int volume)
{
	int ret = 0;
	struct xring_aud_msg volume_msg = {0};
	int *volume_index = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	/* fill message */
	volume_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	volume_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL)) {
		volume_msg.header.cmd_id = ADSP_VOICE_CTRL;
		volume_msg.header.func_id = ADSP_VOICE_CTRL_VOL;
	} else {
		volume_msg.header.cmd_id = ADSP_AUD_CTRL;
		volume_msg.header.func_id = ADSP_AUD_CTRL_VOL;
	}

	volume_msg.header.msg_source = AP_AUDIO_MSG;

	volume_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);

	volume_index = (int *)&volume_msg.data[0];
	*volume_index = volume;

	ret = xr_acore_message_send((struct xring_aud_msg *)&volume_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send volume failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_mute_flag
 * description: set mute
 * parameter:
 *		ac_strm : stream instance
 *		mute	: mute flag
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/

int xr_acore_set_mute_flag(struct acore_stream *ac_strm, uint8_t mute)
{
	int ret = 0;
	struct xring_aud_msg mute_msg = {0};
	int *mute_flag = NULL;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	/* fill message */
	mute_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	mute_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;

	if (ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) {
		mute_msg.header.cmd_id = ADSP_VOICE_CTRL;
		mute_msg.header.func_id = ADSP_VOICE_CTRL_DL_MUTE;
	} else if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_HF_UL)) {
		mute_msg.header.cmd_id = ADSP_VOICE_CTRL;
		mute_msg.header.func_id = ADSP_VOICE_CTRL_UL_MUTE;
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_MMAP_RECORD) {
		mute_msg.header.cmd_id = ADSP_PARAM_CTRL;
		mute_msg.header.func_id = ADSP_VOICE_CTRL_UL_MUTE;
	} else {
		mute_msg.header.cmd_id = ADSP_AUD_CTRL;
	}

	mute_msg.header.msg_source = AP_AUDIO_MSG;

	mute_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);

	mute_flag = (int *)&mute_msg.data[0];
	*mute_flag = (int)mute;

	ret = xr_acore_message_send((struct xring_aud_msg *)&mute_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send mute failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_mic_mute
 * description: send mic mute/unmute message to ipc.
 * parameter:
 *		msg : message content
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_mic_mute(uint8_t mute)
{
	int ret = 0;
	struct xring_aud_msg mic_mute_msg = {0};

	/* fill message */
	mic_mute_msg.header.scene_id = ADSP_SCENE_NONE;
	mic_mute_msg.header.cmd_id = ADSP_PARAM_CTRL;
	mic_mute_msg.header.func_id = (mute == 0) ? ADSP_PARAM_CTRL_MIC_UNMUTE : ADSP_PARAM_CTRL_MIC_MUTE;
	mic_mute_msg.header.len = sizeof(struct xring_aud_msg_header);
	mic_mute_msg.header.msg_source = AP_AUDIO_MSG;

	ret = xr_aocre_common_message_send((struct xring_aud_msg *)&mic_mute_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send mic mute failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_peri_reset
 * description: send peri reset message to ipc.
 * parameter:
 *		msg : message content
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_peri_reset(void)
{
	int ret = 0;
	struct xring_aud_msg peri_reset_msg = {0};

	/* fill message */
	peri_reset_msg.header.scene_id = ADSP_SCENE_NONE;
	peri_reset_msg.header.cmd_id = ADSP_PARAM_CTRL;
	peri_reset_msg.header.func_id = ADSP_PARAM_CTRL_PERI_RESET;
	peri_reset_msg.header.len = sizeof(struct xring_aud_msg_header);
	peri_reset_msg.header.msg_source = AP_AUDIO_MSG;

	ret = xr_acore_message_send((struct xring_aud_msg *)&peri_reset_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send peri reset msg failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_lc3_cfg
 * description: set bt lc3 cfg
 * parameter:
 *		lc3_codec : lc3 codec info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_lc3_cfg(struct bt_codec_config *lc3_codec)
{
	int ret = 0;
	struct xring_aud_msg lc3_cfg_msg = {0};
	struct bt_codec_config *lc3_cfg = NULL;

	/* fill message */
	lc3_cfg_msg.header.scene_id = ADSP_SCENE_NONE;
	lc3_cfg_msg.header.cmd_id = ADSP_SYS_CTRL;
	lc3_cfg_msg.header.func_id = ADSP_SYS_CTRL_BT_CODEC;
	lc3_cfg_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct bt_codec_config);

	lc3_cfg = (struct bt_codec_config *)&lc3_cfg_msg.data[0];
	memcpy(lc3_cfg, lc3_codec, sizeof(struct bt_codec_config));

	ret = xr_acore_message_send((struct xring_aud_msg *)&lc3_cfg_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send lc3 cfg failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_message_send
 * description: send message to ipc.
 * parameter:
 *		msg : message content
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_message_send(struct xring_aud_msg *msg)
{
	int ret = EOK;

	AUD_LOG_DBG_LIM(AUD_CORE, "scene(0x%x) ins(0x%x) cmd(0x%x) func(0x%x) ",
		msg->header.scene_id, msg->header.ins_id,
		msg->header.cmd_id, msg->header.func_id);

	if (atomic_read(&aclient.ssr_flag)) {
		AUD_LOG_INFO(AUD_CORE, "adsp reset");
		return ret;
	}

	/* Ensure the ADSP is powered on before the message send */
	if (get_adsp_power_status() == false)
		AUD_LOG_INFO(AUD_CORE, "adsp power off");

	if (msg->header.msg_source == AP_AUDIO_TO_DSP1)
		ret = aclient.acore1_ipc->ops->send(aclient.acore1_ipc,
			(unsigned int *)msg, msg->header.len);
	else
		ret = aclient.acore0_ipc->ops->send(aclient.acore0_ipc,
			(unsigned int *)msg, msg->header.len);

	return ret;
}

/************************************************************************
 * function: xr_aocre_common_message_send
 * description: send message to ipc.
 * parameter:
 *		msg : message content
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_aocre_common_message_send(struct xring_aud_msg *msg)
{
	int ret = 0;

	AUD_LOG_DBG_LIM(AUD_COMM, "scene(0x%x) ins(0x%x) cmd(0x%x) func(0x%x) ",
		msg->header.scene_id, msg->header.ins_id,
		msg->header.cmd_id, msg->header.func_id);

	if (xr_adsp_vote_register(AUDIO_COMMON_CONN_SESS) < 0)
		AUD_LOG_DBG(AUD_COMM, "audio common dis power up.");


	msg->header.msg_source = AP_AUDIO_MSG;
	ret = aclient.acore0_ipc->ops->send(aclient.acore0_ipc, (unsigned int *)msg,
		msg->header.len);

	if (xr_adsp_vote_unregister(AUDIO_COMMON_CONN_SESS) < 0)
		AUD_LOG_DBG(AUD_COMM, "audio common disconnect power down.");

	return ret;
}

/************************************************************************
 * function: xr_acore_set_pcie_bar_addr
 * description: set pcie bar addr to adsp in voice call
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_pcie_bar_addr(struct acore_stream *ac_strm, enum voice_type voice_type)
{
	int ret = 0;
	struct xring_aud_msg pcie_bar_msg = {0};
	struct voice_pcie_bar_info *pcie_bar_info;

	if (!ac_strm) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "acore stream ptr is NULL");
		return ret;
	}

	if ((ac_strm->adsp_sc_t != ADSP_SCENE_VOICE_CALL_DL) &&
		(ac_strm->adsp_sc_t != ADSP_SCENE_VOICE_CALL_UL)) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "scene id(%d) unexpect.", ac_strm->adsp_sc_t);
		return ret;
	}

	/* fill message */
	pcie_bar_msg.header.scene_id = ADSP_SCENE_NONE;
	pcie_bar_msg.header.cmd_id = ADSP_VOICE_CTRL;
	pcie_bar_msg.header.func_id = ADSP_VOICE_CTRL_PCIE_BAR;
	pcie_bar_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(struct voice_pcie_bar_info);
	pcie_bar_msg.header.result = 0;
	pcie_bar_msg.header.msg_source = AP_AUDIO_MSG;

	/* update pcie bar addr */
	pcie_bar_info = (struct voice_pcie_bar_info *)&pcie_bar_msg.data[0];
	pcie_bar_info->BAR0_1_addr = ac_strm->bar_info.BAR0_1_addr;
	pcie_bar_info->BAR2_3_addr = ac_strm->bar_info.BAR2_3_addr;
	pcie_bar_info->voice_type = voice_type;

	/* send pause message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&pcie_bar_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send pcie bar info message failure.");
		return ret;
	}

	return ret;
}

int xr_acore_mmap_offset_get(enum adsp_scene_type adsp_sc_t, void *vaddr)
{
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;
	int ret = 0;

	if (!vaddr)
		return 0;

	smem_head_ptr = (struct adsp_pcm_smem_head *)vaddr;
	if (adsp_sc_t == ADSP_SCENE_MMAP_PLAY)
		ret = smem_head_ptr->r_off;
	else if (adsp_sc_t == ADSP_SCENE_MMAP_RECORD)
		ret = smem_head_ptr->w_off;
	else
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", adsp_sc_t);

	return ret;
}

int xr_acore_mmap_offset_init(enum adsp_scene_type adsp_sc_t, void *vaddr)
{
	struct adsp_pcm_smem_head *smem_head_ptr = NULL;
	int ret = 0;

	if (!vaddr)
		return 0;

	smem_head_ptr = (struct adsp_pcm_smem_head *)vaddr;
	if (adsp_sc_t == ADSP_SCENE_MMAP_PLAY)
		smem_head_ptr->r_off = 0;
	else if (adsp_sc_t == ADSP_SCENE_MMAP_RECORD)
		smem_head_ptr->w_off = 0;
	else
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d.", adsp_sc_t);

	AUD_LOG_DBG(AUD_CORE, "completed.");
	return ret;
}

/************************************************************************
 * function: xr_audio_set_dsp_temp
 * description: set adsp temperature ctrl cmd
 * parameter:
 *		temp : adsp temperature
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_set_dsp_temp(int temp)
{
	int ret = 0;
	struct xring_aud_msg cmd_msg = {0};
	int *temp_index = NULL;

	/* fill message */
	cmd_msg.header.scene_id = ADSP_SCENE_NONE;
	cmd_msg.header.cmd_id = ADSP_SYS_CTRL;
	cmd_msg.header.func_id = ADSP_SYS_CTRL_TEMP;

	cmd_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);

	temp_index = (int *)&cmd_msg.data[0];
	*temp_index = temp;

	ret = xr_aocre_common_message_send((struct xring_aud_msg *)&cmd_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send common msg failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_pre_ssr
 * description: pre-process when audio subsystem assert
 * parameter:
 *		void *priv : private parameter
 * return:
 *
 ************************************************************************/
void xr_acore_pre_ssr(void *priv)
{
	struct acore_stream *acStrm = NULL;
	struct acore_stream *acStrm_temp;

	AUD_LOG_INFO(AUD_CORE, "begin");

	atomic_set(&aclient.ssr_flag, 1);

	atomic_set(&aclient.vote_num, 0);

	aclient.vote_statue = 0;
	/* reset mailbox */
	aclient.acore0_ipc->mbx_drv->ops->reset(NULL);

	if (aclient.acore1_ipc)
		aclient.acore1_ipc->mbx_drv->ops->reset(NULL);

	/* Traverse the currently activated audio stream
	 * and update status information.
	 */
	mutex_lock(&aclient.list_lock);

	list_for_each_entry_safe(acStrm, acStrm_temp, &aclient.ac_strm_list, strm_list) {
		if (!atomic_read(&acStrm->init_flag))
			continue;

		AUD_LOG_INFO(AUD_CORE, "reset session(0x%x)", acStrm->sess_id);

		acStrm->det_event = VT_RET_VAL;
		atomic_set(&acStrm->flush_flag, 0);
		atomic_set(&acStrm->last_frame, 0);

		atomic_set(&acStrm->startup_wait, 0);
		atomic_set(&acStrm->start_wait, 0);
		atomic_set(&acStrm->stop_wait, 0);
		atomic_set(&acStrm->shutdown_wait, 0);
		atomic_set(&acStrm->timestamp_wait, 0);
		atomic_set(&acStrm->start_rec_wait, 0);
		atomic_set(&acStrm->stop_rec_wait, 0);
		atomic_set(&acStrm->active_wait, 0);
		atomic_set(&acStrm->deactive_wait, 0);
		wake_up(&acStrm->cmd_wait_que);

		atomic_set(&acStrm->put_block_no, 0);
		atomic_set(&acStrm->rel_block_no, 0);
	}

	mutex_unlock(&aclient.list_lock);

	xr_adsp_vote_reset();

	AUD_LOG_INFO(AUD_CORE, "end");
}

/************************************************************************
 * function: xr_acore_post_ssr
 * description: post-process when audio subsystem assert
 * parameter:
 *		void *priv : private parameter
 * return:
 ************************************************************************/
void xr_acore_post_ssr(void *priv)
{
	struct acore_stream *acStrm = NULL;
	struct acore_stream *acStrm_temp;

	AUD_LOG_INFO(AUD_CORE, "begin");

	mutex_lock(&aclient.list_lock);

	list_for_each_entry_safe(acStrm, acStrm_temp, &aclient.ac_strm_list, strm_list) {
		if (!atomic_read(&acStrm->init_flag))
			continue;

		AUD_LOG_INFO(AUD_CORE, "session(0x%x) still active", acStrm->sess_id);

		if (acStrm->state != ACORE_STATE_IDLE)
			AUD_LOG_ERR(AUD_CORE, "session(0x%x) state unexpect", acStrm->state);

		/* update stream state */
		atomic_set(&acStrm->init_flag, 0);
		acStrm->fe_flag = 0;
		acStrm->state = ACORE_STATE_IDLE;
	}

	mutex_unlock(&aclient.list_lock);

	atomic_set(&aclient.core0_act_tri, 0);
	atomic_set(&aclient.core1_act_flag, 0);
	atomic_set(&aclient.ssr_flag, 0);

	AUD_LOG_INFO(AUD_CORE, "end");
}

static struct recovery_ops acore_ssr_ops = {
	.pre_recovery = xr_acore_pre_ssr,
	.post_recovery = xr_acore_post_ssr,
};

/************************************************************************
 * function: xr_acore_get_acore_client
 * description:
 * parameter:
 * return:
 *		other: success
 *		NULL: failure
 ************************************************************************/
void *xr_acore_get_acore_client(void)
{
	return (void *)&aclient;
}

int __init xr_acore_init(void)
{
	int ret = 0;

	AUD_LOG_INFO(AUD_CORE, "enter");
	aclient.init_flag = 1;
	init_waitqueue_head(&aclient.nne_wait_que);

	/* init audio client lock */
	mutex_init(&aclient.ac_lock);
	mutex_init(&aclient.usb_cfg_lock);

	/* initial audio stream list */
	INIT_LIST_HEAD(&aclient.ac_strm_list);
	mutex_init(&aclient.list_lock);

	aclient.route_table = NULL;

	atomic_set(&aclient.ac_num, 0);
	atomic_set(&aclient.core1_act_flag, 0);
	atomic_set(&aclient.core0_act_tri, 0);

	/* init vote status */
	atomic_set(&aclient.vote_num, 0);
	aclient.vote_statue = 0;
	/* initial adsp vote list */
	INIT_LIST_HEAD(&aclient.vote_list);
	mutex_init(&aclient.vote_lock);

	aclient.acore0_ipc = xr_audio_ipc_drv_get(AP_AUDIO_MSG);
	if (!aclient.acore0_ipc) {
		AUD_LOG_ERR(AUD_COMM, "invalid core0 ipc driver!");
		return -1;
	}

	ret = aclient.acore0_ipc->ops->register_cb(aclient.acore0_ipc,
		xr_acore_msg_handle, NULL);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "register acore0 ipc cb failed");
		return ret;
	}


	/* register audio ssr operation */
	aclient.ssr_act = xr_adsp_ssr_register(&acore_ssr_ops, &aclient);

	audio_debugfs_init((struct acore_client *)&aclient);

	/* unsupport backdoor default */
	aclient.backdoor_boot = false;

	aclient.frames_per_blk = FRAMES_PER_BLOCK_DEFAULT;

	/* unsupport gapless mode default */
	aclient.gapless_mode = false;

	event_ws = wakeup_source_register(NULL, "audio_event_wakeup");

	return 0;
}

void xr_acore_exit(void)
{
	AUD_LOG_INFO(AUD_CORE, "enter");

	aclient.acore0_ipc->ops->unregister(aclient.acore0_ipc);

	if (aclient.acore1_ipc)
		aclient.acore1_ipc->ops->unregister(aclient.acore1_ipc);

	audio_debugfs_deinit((struct acore_client *)&aclient);

	xr_acore_stream_free_all();

	/* unregister audio ssr operation */
	xr_adsp_ssr_unregister(aclient.ssr_act);
}

// module_init(xr_acore_init);
// module_exit(xr_acore_exit);

// /* Module information */
// MODULE_DESCRIPTION("XRING AUDIO CORE driver");
// MODULE_LICENSE("Dual BSD/GPL");

