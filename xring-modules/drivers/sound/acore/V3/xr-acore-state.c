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

#include "xr-acore.h"
#include "xr-acore-utils.h"
#include "xr-acore-state.h"
#include "xr-acore-config.h"
#include "adsp_boot_driver.h"

#include "xr-audio-log.h"

/************************** function define begin ***************************/
static int acore_stream_startup(struct acore_stream *ac_strm);
static int acore_stream_shutdown(struct acore_stream *ac_strm);
static int acore_stream_start(struct acore_stream *ac_strm);
static int acore_stream_pause(struct acore_stream *ac_strm);
static int acore_stream_flush(struct acore_stream *ac_strm);
static int acore_stream_resume(struct acore_stream *ac_strm);
static int acore_stream_drain(struct acore_stream *ac_strm);
static int acore_stream_next_track(struct acore_stream *ac_strm);
static int acore_stream_stop(struct acore_stream *ac_strm);


/************************** function define end *****************************/

static struct acore_stream_ops phone_strm_ops[ACORE_STATE_MAX] = {
	/* ACORE_STATE_IDLE */
	{
		.startup = acore_stream_startup,
	},
	/* ACORE_STATE_PREPARE */
	{
		.shutdown = acore_stream_shutdown,
		.start = acore_stream_start,
		.pause = acore_stream_pause,
		.flush = acore_stream_flush,
	},
	/* ACORE_STATE_PAUSE */
	{
		.shutdown = acore_stream_shutdown,
		.start = acore_stream_start,
		.flush = acore_stream_flush,
		.resume = acore_stream_resume,
		.stop = acore_stream_stop,
		.drain = acore_stream_drain,
		.next_track = acore_stream_next_track,
	},
	/* ACORE_STATE_RUN */
	{
		.shutdown = acore_stream_shutdown,
		.pause = acore_stream_pause,
		.flush = acore_stream_flush,
		.stop = acore_stream_stop,
		.drain = acore_stream_drain,
		.next_track = acore_stream_next_track,
	},
};

/************************************************************************
 * function: acore_stream_startup
 * description: startup stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_startup(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct xring_aud_msg scene_startup_msg = {0};
	struct adsp_scene_startup_info *startup_info;
	struct adsp_scene_lp_startup_info *lp_startup_info;
	struct adsp_multimic_record_startup_info *mul_startup_info;

	/* fill scene startup message */
	scene_startup_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_startup_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_startup_msg.header.cmd_id = ADSP_AUD_SCENE_STARTUP;
	scene_startup_msg.header.result = 0;
	scene_startup_msg.header.msg_source = AP_AUDIO_MSG;

	if (ac_strm->adsp_sc_t == ADSP_SCENE_LOOPBACK) {
		scene_startup_msg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct adsp_scene_lp_startup_info);

		lp_startup_info = (struct adsp_scene_lp_startup_info *)&scene_startup_msg.data[0];

		/* config audio loopback mode parameter */
		ret = xr_acore_loop_mode_set(ac_strm, lp_startup_info);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "loopback mode set failure.");
			return ret;
		}

		ret = xr_acore_port_set(ac_strm, (void *)lp_startup_info, true);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "port set failure.");
			return ret;
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_MULTIMIC_RECORD) {
		scene_startup_msg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct adsp_multimic_record_startup_info);

		AUD_LOG_INFO(AUD_CORE, "mul-mic msg len %d", scene_startup_msg.header.len);

		mul_startup_info = (struct adsp_multimic_record_startup_info *)&scene_startup_msg.data[0];
		/* TODO: will fill by config */
		mul_startup_info->record_type = REC_DEFAULT;

		/* fill stream format info */
		mul_startup_info->strm_info.codec_type = CODEC_NONE;
		ret = xr_acore_strm_info_config(ac_strm,
			(struct stream_info *)&mul_startup_info->strm_info);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "config mul-mic stream info fail");
			return ret;
		}

		/* fill share memory info */
		mul_startup_info->smem.p_addr = (uint32_t)(ac_strm->smem.p_addr & 0xFFFFFFFF);
		mul_startup_info->smem.p_addr_head = ac_strm->smem.p_addr - SMEM_HEAD_SIZE;
		mul_startup_info->smem.blk_buf_size = ac_strm->smem.periods_size *
			(ac_strm->fmt.channels * ac_strm->fmt.bit_width / 8);
		mul_startup_info->smem.blk_buf_num = (uint16_t)(ac_strm->smem.periods_num & 0xFFFF);
		AUD_LOG_INFO(AUD_CORE, "buf size %d. num %d", mul_startup_info->smem.blk_buf_size,
			mul_startup_info->smem.blk_buf_num);

		/* fill port info */
		ret = xr_acore_port_set(ac_strm, (void *)&mul_startup_info->port_info, true);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "port set failure.");
			return ret;
		}

		/* TODO: fill ec info */
		mul_startup_info->ec_info[0].ec_type = NO_EC;
		mul_startup_info->ec_info[1].ec_type = NO_EC;
	} else {
		scene_startup_msg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct adsp_scene_startup_info);

		AUD_LOG_DBG(AUD_CORE, "msg len %d", scene_startup_msg.header.len);

		startup_info = (struct adsp_scene_startup_info *)&scene_startup_msg.data[0];

		/* fill stream data format info */
		if ((ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_RECORD) ||
				(ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY)) {
			ret = xr_acore_adsp_codec_caps_check(ac_strm);
			if (ret < 0) {
				ret = -EINVAL;
				AUD_LOG_ERR(AUD_CORE, "scene(%d) unsupport codec type(%d).",
					ac_strm->adsp_sc_t, ac_strm->fmt.codec_type);
				return ret;
			}

			startup_info->strm_info.codec_type =
				xr_acore_get_adsp_codec_type(ac_strm->fmt.codec_type);
		} else
			startup_info->strm_info.codec_type = CODEC_NONE;

		/* fill stream format info */
		ret = xr_acore_strm_info_config(ac_strm,
			(struct stream_info *)&startup_info->strm_info);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "config stream info fail");
			return ret;
		}

		/* fill share memory info */
		if ((ac_strm->adsp_sc_t == ADSP_SCENE_MMAP_PLAY) ||
			(ac_strm->adsp_sc_t == ADSP_SCENE_MMAP_RECORD)) {
			startup_info->smem.p_addr = ac_strm->smem.p_addr - SMEM_HEAD_SIZE;
			startup_info->smem.p_addr_head = ac_strm->mmap_offset_paddr;
		} else {
			startup_info->smem.p_addr = (uint32_t)(ac_strm->smem.p_addr & 0xFFFFFFFF);
			startup_info->smem.p_addr_head = ac_strm->smem.p_addr - SMEM_HEAD_SIZE;
		}
		startup_info->smem.blk_buf_size = ac_strm->smem.periods_size *
			(ac_strm->fmt.channels * ac_strm->fmt.bit_width / 8);
		startup_info->smem.blk_buf_num = (uint16_t)(ac_strm->smem.periods_num & 0xFFFF);

		/* check if share memory valid */
		if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_RECORD) {
			int expect_frames = 0;
			int actual_frames = 0;

			/* reuse periods_size in compress scene */
			startup_info->smem.blk_buf_size = ac_strm->smem.periods_size;

			expect_frames = xr_compr_frames_perblk_get(ac_strm,
				startup_info->smem.blk_buf_size);
			actual_frames = xr_acore_get_frames_info();
			if (expect_frames < actual_frames) {
				AUD_LOG_ERR(AUD_CORE, "share memory block size too small(%d).",
					startup_info->smem.blk_buf_size);
			}
		} else if (ac_strm->adsp_sc_t == ADSP_SCENE_OFFLOAD_PLAY) {
			startup_info->smem.blk_buf_size = ac_strm->smem.periods_size;
		} else
			AUD_LOG_DBG(AUD_CORE, "adsp scene=%d", ac_strm->adsp_sc_t);

		ret = xr_acore_port_set(ac_strm, (void *)&startup_info->port_info, true);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "port set failure.");
			return ret;
		}

		ret = xr_acore_dualcore_set(ac_strm, (void *)&startup_info->dualcore_info);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "dualcore set failure.");
			return ret;
		}

		ret = xr_acore_epu_set(ac_strm, (void *)startup_info);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "epu set failure.");
			return ret;
		}
	}

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_startup_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send startup message failure.");
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_shutdown
 * description: shutdown stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_shutdown(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct xring_aud_msg scene_shutdown_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene trigger message */
	scene_shutdown_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_shutdown_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_shutdown_msg.header.cmd_id = ADSP_AUD_SCENE_SHUTDOWN;
	scene_shutdown_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_shutdown_msg.header.result = 0;
	scene_shutdown_msg.header.msg_source = AP_AUDIO_MSG;

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_shutdown_msg);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "send shutdown message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_start
 * description: start stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_start(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct xring_aud_msg scene_trigger_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene startup message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL)) {
		scene_trigger_msg.header.cmd_id = ADSP_VOICE_CTRL;
		scene_trigger_msg.header.func_id = ADSP_VOICE_CTRL_START;
	} else {
		scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
		scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_START;
	}
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send start message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_pause
 * description: pause stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_pause(struct acore_stream *ac_strm)
{
	int ret = EOK;

	struct xring_aud_msg scene_trigger_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene pause message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
	scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_PAUSE;
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	/* send pause message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send pause message failure.");
		return ret;
	}

	/* update stream state */
	ac_strm->state = ACORE_STATE_PAUSE;

	return ret;
}

/************************************************************************
 * function: acore_stream_flush
 * description: flush stream buffer
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_flush(struct acore_stream *ac_strm)
{
	int ret = EOK;

	struct xring_aud_msg scene_trigger_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene flush message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
	scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_FLUSH;
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	/* send flush message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send flush message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_resume
 * description: resume stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_resume(struct acore_stream *ac_strm)
{
	int ret = EOK;

	struct xring_aud_msg scene_trigger_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene resume message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
	scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_RESUME;
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	/* send resume message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send resume message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_drain
 * description: drain stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_drain(struct acore_stream *ac_strm)
{
	int ret = EOK;

	struct xring_aud_msg scene_trigger_msg = {0};
	struct adsp_last_buf_info *last_buf;

	last_buf = (struct adsp_last_buf_info *)&scene_trigger_msg.data[0];

	/* fill scene drain message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
	scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_LAST_FRAME;
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct adsp_last_buf_info);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	if (ac_strm->cur_len) {
		last_buf->data_len = ac_strm->cur_len;
		atomic_inc(&ac_strm->put_block_no);
		last_buf->write_offset = atomic_read(&ac_strm->put_block_no);
	} else {
		last_buf->data_len = ac_strm->smem.periods_size;
		last_buf->write_offset = atomic_read(&ac_strm->put_block_no);
	}

	AUD_LOG_DBG(AUD_CORE, "last block: index(%d) len(%d)", last_buf->write_offset,
		last_buf->data_len);

	/* send drain message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_DBG(AUD_CORE, "send drain message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: acore_stream_next_track
 * description: next track stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_next_track(struct acore_stream *ac_strm)
{
	int ret = EOK;

	struct xring_aud_msg scene_trigger_msg = {0};

	struct stream_info *decode_info;

	decode_info = (struct stream_info *)&scene_trigger_msg.data[0];

	/* fill scene drain message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
	scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_SET_NEXT_TRACK;
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct stream_info);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	decode_info->codec_type = ac_strm->fmt.codec_type;
	/* Note: compress just need codec type */
	//decode_info->sample_rate = ac_strm->fmt.samples;
	//decode_info->channels = ac_strm->fmt.channels;
	//decode_info->bit_width = ac_strm->fmt.bit_width;
	AUD_LOG_DBG(AUD_CORE, "new track decode info: type(%d)",
		decode_info->codec_type);

	/* send drain message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send next track message failure.");
		return ret;
	}

	return ret;
}


/************************************************************************
 * function: acore_stream_stop
 * description: stop stream
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int acore_stream_stop(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct xring_aud_msg scene_trigger_msg = {0};

	AUD_LOG_DBG(AUD_CORE, "session id is 0x%x.", ac_strm->sess_id);

	/* fill scene stop message */
	scene_trigger_msg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	scene_trigger_msg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL)) {
		scene_trigger_msg.header.cmd_id = ADSP_VOICE_CTRL;
		scene_trigger_msg.header.func_id = ADSP_VOICE_CTRL_STOP;
	} else {
		scene_trigger_msg.header.cmd_id = ADSP_AUD_CTRL;
		scene_trigger_msg.header.func_id = ADSP_AUD_CTRL_STOP;
	}
	scene_trigger_msg.header.len = sizeof(struct xring_aud_msg_header);
	scene_trigger_msg.header.result = 0;
	scene_trigger_msg.header.msg_source = AP_AUDIO_MSG;

	/* send stop message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&scene_trigger_msg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send stop message failure.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: xr_stream_ops_get
 * description: get stream ops by state
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
struct acore_stream_ops *xr_stream_ops_get(struct acore_stream *ac_strm)
{
	struct acore_stream_ops *ops = NULL;

	if (ac_strm->state >= ACORE_STATE_MAX)
		return NULL;

	ops = (struct acore_stream_ops *)&phone_strm_ops[ac_strm->state];

	return ops;
}

