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
#include "xr-acore-utils.h"
#include "xr-acore-config.h"
#include "xr-acore-define.h"

#include "xr-dai-be.h"
#include "xr-audio-usb.h"
#include "xr-common-ctrl.h"
#include "xr-common-debugfs.h"
#include "xr-audio-log.h"
#include "adsp_boot_driver.h"

#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#endif

#define XR_ACORE_ADSP_PANIC_EVENT_ID 906010002
#define XR_ACORE_ADSP_PANIC_ERR_LEN 512

/*************************************************************************************/

#if IS_ENABLED(CONFIG_MIEV)
static void xr_acore_adsp_panic_mievent_report(struct dsp_assert_info *adsp_assert_info)
{
	struct misight_mievent *mievent;
	struct timespec64 tv;
	struct rtc_time tm;
	char error_type[XR_ACORE_ADSP_PANIC_ERR_LEN];

	ktime_get_real_ts64(&tv);
	rtc_time64_to_tm(tv.tv_sec, &tm);

	scnprintf(error_type, sizeof(error_type),
		"time=%04d-%02d-%02d %02d:%02d:%02d.%06lu core=0x%x cause=0x%x addr=0x%x pc=0x%x tcb=%.*s scene=0x%x s=0x%x l=0x%x h=0x%x",
		tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
		tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec / 1000,
		adsp_assert_info->header.core_id, adsp_assert_info->header.exccause,
		adsp_assert_info->header.excvaddr, adsp_assert_info->header.excpc,
		MAX_TASK_NAME_LEN, (char *)adsp_assert_info->header.tcb_name,
		adsp_assert_info->header.scene_flag, adsp_assert_info->header.stackoverflow,
		adsp_assert_info->header.deadlock, adsp_assert_info->header.heap);
	AUD_LOG_ERR(AUD_CORE, "adsp panic errorType: %s", error_type);

	mievent = cdev_tevent_alloc(XR_ACORE_ADSP_PANIC_EVENT_ID);
	if (!mievent) {
		AUD_LOG_ERR(AUD_CORE, "alloc adsp panic mievent fail");
		return;
	}

	cdev_tevent_add_str(mievent, "errorType", error_type);
	cdev_tevent_write(mievent);
	cdev_tevent_destroy(mievent);
}
#endif

static struct ec_ref_info ec_ref_cfg[XR_MEDIA_MAX][REF_DEV_MAX] = {
};

static struct channel_map_info chan_map_cfg_tx[XR_MEDIA_MAX] = {
	[XR_MEDIA2] = {2, {CHAN_1, CHAN_2, CHAN_NONE,
		CHAN_NONE, CHAN_NONE, CHAN_NONE, CHAN_NONE, CHAN_NONE}},
};

static struct channel_map_info chan_map_cfg_rx[XR_MEDIA_MAX] = {
	[XR_MEDIA2] = {2, {CHAN_1, CHAN_2, CHAN_NONE,
		CHAN_NONE, CHAN_NONE, CHAN_NONE, CHAN_NONE, CHAN_NONE}},
};

static struct channel_map_item chan_map_item_table[XR_MEDIA_MAX][2] = {
	/* map table */
	/*XR_MEDIA2 playback*/
	[XR_MEDIA2][0] = {.name = "XR_media2 Out Channel Map",
		.scene_id = SCENE_PCM_PLAYBACK, .stream_id = XR_MEDIA2,
		.map_info = &chan_map_cfg_rx[XR_MEDIA2]},
	/*XR_MEDIA2 capture*/
	[XR_MEDIA2][1] = {.name = "XR_media2 In Channel Map",
		.scene_id = SCENE_PCM_CAPTURE, .stream_id = XR_MEDIA2,
		.map_info = &chan_map_cfg_tx[XR_MEDIA2]},
};

struct scene_topo_map topo_map_table = {
	.total_num = 0,
};

/*************************************************************************************/

static int xr_acore_chan_map_info_fill(struct acore_stream *strm,
	struct adsp_dev_port_info *info);

/************************************************************************************/

int xr_scene_topo_map_config(struct scene_topo_map *topo_map)
{
	int i = 0, j = 0;
	int dev_id, strm_dir, sc_mode, topo_id;

	if (IS_ERR_OR_NULL(topo_map)) {
		AUD_LOG_ERR(AUD_CORE, "topo map ptr invalid");
		return -1;
	}

	AUD_LOG_INFO(AUD_CORE, "topo map total num %d", topo_map->total_num);

	if (topo_map->total_num > TOPO_MAP_MAX) {
		AUD_LOG_ERR(AUD_CORE, "top map number %d invalid", topo_map->total_num);
		return -1;
	}

	for (i = 0; i < topo_map->total_num; i++) {
		dev_id = topo_map->items[i].dev_id;
		strm_dir = topo_map->items[i].strm_dir;
		sc_mode = topo_map->items[i].sc_mode;
		topo_id = topo_map->items[i].topo_id;

		if ((dev_id >= XR_MEDIA_MAX) || (strm_dir > STRM_DIR_CAPTURE) ||
			(sc_mode > SCENE_MODE_DSP0_1_0)) {
			AUD_LOG_ERR(AUD_CORE, "topo %d map invalid, dev_id(%d),strm_dir(%d), sc_mode(%d)",
				i, dev_id, strm_dir, sc_mode);
			continue;
		}

		AUD_LOG_INFO(AUD_CORE, "dev_id %d, strm_dir %d, topo_id %d, sc_mode %d", dev_id, strm_dir, topo_id, sc_mode);

		for (j = 0; j < topo_map_table.total_num; j++) {
			if ((topo_map_table.items[j].dev_id == dev_id) && (topo_map_table.items[j].strm_dir == strm_dir)) {
				topo_map_table.items[j].sc_mode = sc_mode;
				topo_map_table.items[j].topo_id = topo_id;
				break;
			}
		}

		if (j == topo_map_table.total_num)
			AUD_LOG_ERR(AUD_CORE, "topo_map_table did not have this scene");
	}

	return 0;
}

int xr_acore_strm_info_config(struct acore_stream *ac_strm, struct stream_info *strm_info)
{
	strm_info->sample_rate = ac_strm->fmt.samples;
	strm_info->channels = (uint8_t)(ac_strm->fmt.channels & 0xFF);

	if ((ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_RECORD) &&
				(ac_strm->adsp_sc_t != ADSP_SCENE_OFFLOAD_PLAY)) {
		switch (ac_strm->fmt.bit_width) {
		case PCM_FMTBIT_24:
			strm_info->format = PCM_FORMAT_S24_3LE;
			break;
		case PCM_FMTBIT_32:
			if (ac_strm->fmt.codec_type  == SNDRV_PCM_FORMAT_S24_LE)
				strm_info->format = PCM_FORMAT_S24_LE;
			else if (ac_strm->fmt.codec_type == SNDRV_PCM_FORMAT_FLOAT_LE)
				strm_info->format = PCM_FORMAT_FLOAT32_LE;
			else
				strm_info->format = PCM_FORMAT_S32_LE;
			break;
		case PCM_FMTBIT_16:
			strm_info->format = PCM_FORMAT_S16_LE;
			break;
		default:
			strm_info->format = PCM_FORMAT_S16_LE;
			break;
		}
	} else {
		if (strm_info->codec_type == CODEC_NONE)
			strm_info->format = ac_strm->fmt.bit_width;
		else
			strm_info->format = PCM_FORMAT_S16_LE;
	}

	AUD_LOG_DBG(AUD_CORE, "sample(%d) channels(%d) pcm format(%d).",
		strm_info->sample_rate, strm_info->channels, strm_info->format);

	return 0;
}

/************************************************************************
 * function: xr_acore_mem_info_config
 * description: mem info set.
 * parameter:
 *		ac_strm : acore stream ins
 *		smem    : stream mem info
 * return:
 *		0 or -EINVAL
 ************************************************************************/
int xr_acore_mem_info_config(struct acore_stream *ac_strm, struct share_mem smem)
{
	int adsp_sc_id = ac_strm->adsp_sc_t;

	if (ac_strm->adsp_sc_t >= MAX_SCENE_NUM) {
		AUD_LOG_ERR(AUD_CORE, "invalid adsp scene id:%d, please check.",
			ac_strm->adsp_sc_t);
		return -EINVAL;
	}

	switch (adsp_sc_id) {
	case ADSP_SCENE_NORMAL_RECORD:
	case ADSP_SCENE_OFFLOAD_RECORD:
	case ADSP_SCENE_FAST_RECORD:
	case ADSP_SCENE_ULTRA_FAST_RECORD:
	case ADSP_SCENE_KWS_RECORD:
	case ADSP_SCENE_ASR_RECORD:
	case ADSP_SCENE_ACD_RECORD:
	case ADSP_SCENE_KMUSIC_RECORD:
	case ADSP_SCENE_ULTRA_FAST_PLAY:
	case ADSP_SCENE_FAST_PLAY:
	case ADSP_SCENE_NORMAL_PLAY:
	case ADSP_SCENE_OFFLOAD_PLAY:
	case ADSP_SCENE_MUSIC_INCALL_PLAY:
	case ADSP_SCENE_VOIP_DL:
	case ADSP_SCENE_VOIP_UL:
	case ADSP_SCENE_HFP:
	case ADSP_SCENE_LOOPBACK:
	case ADSP_SCENE_HAPTIC:
	case ADSP_SCENE_SPATIAL_PLAY:
	case ADSP_SCENE_MMAP_PLAY:
	case ADSP_SCENE_MMAP_RECORD:
	case ADSP_SCENE_VOICE_CALL_RECORD:
	case ADSP_SCENE_DIRECT_PLAY:
	case ADSP_SCENE_CABIN_QUICK_PLAY:
	case ADSP_SCENE_ULTRA_HAPTIC:
	case ADSP_SCENE_MULTIMIC_RECORD:
	case ADSP_SCENE_CORE1_PLAY:
	case ADSP_SCENE_PROXY_DL:
	case ADSP_SCENE_PROXY_UL:
	case ADSP_SCENE_CORE0_PLAY:
		if ((smem.p_addr >> 32) & 0xFFFFFFFF) {
			AUD_LOG_ERR(AUD_CORE, "invalid physical addr 0x%llx.", smem.p_addr);
			return -EINVAL;
		}
		/* update share memory info */
		ac_strm->smem.vir_addr = smem.vir_addr;
		ac_strm->smem.p_addr = smem.p_addr;
		ac_strm->smem.periods_size = smem.periods_size;
		ac_strm->smem.periods_num = smem.periods_num;
		AUD_LOG_DBG(AUD_CORE, "period size(%d) period num(%d)",
			smem.periods_size, smem.periods_num);

		break;
	default:
		AUD_LOG_DBG(AUD_CORE, "this adsp scene no need to alloc mem.");
		break;
	}

	return 0;
}

/************************************************************************
 * function: xr_acore_get_session_id
 * description: get session id.
 * parameter:
 *		stream_id : stream id
 *		port_id   : port id
 * return:
 *		session_id: session id
 ************************************************************************/
int xr_acore_get_session_id(uint32_t stream_id, int port_id)
{
	int scene_type_id = 0;
	int session_id = -1;
	int stream = 0;

	switch (port_id) {
	case XR_I2S0_RX:
	case XR_I2S1_RX:
	case XR_I2S2_RX:
	case XR_I2S3_RX:
	case XR_I2S4_RX:
	case XR_I2S5_RX:
	case XR_I2S6_RX:
	case XR_I2S7_RX:
	case XR_I2S8_RX:
	case XR_I2S9_RX:
	case XR_I2S10_RX:
	case XR_I2S11_RX:
	case XR_I2S12_RX:
	case XR_I2S13_RX:
	case XR_I2S14_RX:
	case XR_I2S15_RX:
	case XR_I2S7_8_RX:
	case XR_AUDIO_PROXY_RX:
	case XR_AUDIO_USB_RX:
		/* playback */
		stream = SNDRV_PCM_STREAM_PLAYBACK;
		break;
	case XR_I2S0_TX:
	case XR_I2S1_TX:
	case XR_I2S2_TX:
	case XR_I2S3_TX:
	case XR_I2S4_TX:
	case XR_I2S5_TX:
	case XR_I2S6_TX:
	case XR_I2S7_TX:
	case XR_I2S8_TX:
	case XR_I2S9_TX:
	case XR_I2S10_TX:
	case XR_I2S11_TX:
	case XR_I2S12_TX:
	case XR_I2S13_TX:
	case XR_I2S14_TX:
	case XR_I2S15_TX:
	case XR_I2S16_TX:
	case XR_I2S17_TX:
	case XR_I2S7_8_TX:
	case XR_AUDIO_PROXY_TX:
	case XR_PDM:
	case XR_PDM1:
	case XR_PDM2:
	case XR_VAD_PDM3:
	case XR_AUDIO_USB_TX:
		/* capture */
		stream = SNDRV_PCM_STREAM_CAPTURE;
		break;
	default:
		AUD_LOG_ERR(AUD_CORE, "port_id=0x%x get session fail", port_id);
		break;
	}

	if (stream == SNDRV_PCM_STREAM_PLAYBACK) {
		switch (stream_id) {
		case XR_MEDIA0:
		case XR_MEDIA1:
		case XR_MEDIA2:
		case XR_MEDIA3:
		case XR_MEDIA9:
		case XR_LSM:
			scene_type_id = SCENE_PCM_PLAYBACK;
			break;
		case XR_MEDIA5:
			scene_type_id = SCENE_COMPR_PLAYBACK;
			break;
		case XR_MEDIA6:
			scene_type_id = SCENE_VOIP_PLAYBACK;
			break;
		case XR_MEDIA7:
			scene_type_id = SCENE_HAPTIC;
			break;
		case XR_VOICE:
			scene_type_id = SCENE_VOICE_PLAYBACK;
			break;
		case XR_MMAP:
			scene_type_id = SCENE_MMAP_PLAYBACK;
			break;
		case XR_SPATIAL:
			scene_type_id = SCENE_SPATIAL;
			break;
		case XR_KARAOKE:
			scene_type_id = SCENE_KARAOKE_PLAYBACK;
			break;
		default:
			scene_type_id = SCENE_PCM_PLAYBACK;
			break;
		}
	} else if (stream == SNDRV_PCM_STREAM_CAPTURE) {
		switch (stream_id) {
		case XR_MEDIA0:
		case XR_MEDIA1:
		case XR_MEDIA2:
		case XR_MEDIA3:
		case XR_LSM:
		case XR_ACD:
			scene_type_id = SCENE_PCM_CAPTURE;
			break;
		case XR_MEDIA4:
			scene_type_id = SCENE_COMPR_CAPTURE;
			break;
		case XR_MEDIA6:
			scene_type_id = SCENE_VOIP_CAPTURE;
			break;
		case XR_VOICE:
			scene_type_id = SCENE_VOICE_CAPTURE;
			break;
		case XR_MMAP:
			scene_type_id = SCENE_MMAP_CAPTURE;
			break;
		case XR_KARAOKE:
			scene_type_id = SCENE_KARAOKE_CAPTURE;
			break;
		default:
			scene_type_id = SCENE_PCM_CAPTURE;
			break;
		}
	} else
		AUD_LOG_DBG(AUD_CORE, "stream=%d", stream);

	session_id = (scene_type_id << 8)|(stream_id);
	AUD_LOG_DBG(AUD_CORE, "session=0x%x", session_id);

	return session_id;
}

/************************************************************************
 * function: xr_acore_get_scene_id
 * description: get scene id by session id
 * parameter:
 *		session_id : identify stream
 *			bit[15:8]: scene id.		bit[7:0]: stream id
 * return:
 *		other : adsp scene id
 *		< 0 : failure
 ************************************************************************/
int xr_acore_get_scene_id(uint16_t session_id)
{
	int ret = -EINVAL;
	uint8_t scene_type = 0;
	uint8_t stream_id = 0;

	/* session_id:
	 *     bit[15:8] : scene type
	 *     bit[7:0] : stream id, use to support multi-instance.
	 */
	scene_type = (session_id & 0xFF00) >> 8;
	stream_id = session_id & 0xFF;

	AUD_LOG_DBG_LIM(AUD_CORE, "scene_type(0x%x) stream_id(0x%x).",
		scene_type, stream_id);

	switch (scene_type) {
	case SCENE_PCM_PLAYBACK:
		switch (stream_id) {
		case PCM_PLAYBACK_ULTRA_LOWLATENCY:
			ret = ADSP_SCENE_ULTRA_FAST_PLAY;
			break;
		case PCM_PLAYBACK_LOWLATENCY:
			ret = ADSP_SCENE_FAST_PLAY;
			break;
		case PCM_PLAYBACK_NORMAL:
		case PCM_PLAYBACK_NORMAL_1:
		case PCM_PLAYBACK_NORMAL_2:
			ret = ADSP_SCENE_NORMAL_PLAY;
			break;
		case PCM_PLAYBACK_DIRECT:
		case PCM_PLAYBACK_DIRECT_1:
		case PCM_PLAYBACK_USB_BITPLAY:
			ret = ADSP_SCENE_DIRECT_PLAY;
			break;
		default:
			AUD_LOG_INFO(AUD_CORE, "pcm playback stream(0x%x) unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	case SCENE_PCM_CAPTURE:
		switch (stream_id) {
		case PCM_CAPTURE_ULTRA_LOWLATENCY:
			ret = ADSP_SCENE_ULTRA_FAST_RECORD;
			break;
		case PCM_CAPTURE_LOWLATENCY:
			ret = ADSP_SCENE_FAST_RECORD;
			break;
		case PCM_CAPTURE_NORMAL:
		case PCM_CAPTURE_NORMAL_1:
		case PCM_CAPTURE_NORMAL_2:
		case PCM_CAPTURE_NORMAL_3:
		case PCM_CAPTURE_NORMAL_4:
			ret = ADSP_SCENE_NORMAL_RECORD;
			break;
		case PCM_CAPTURE_VOICE_TRIGGER:
			ret = ADSP_SCENE_KWS_RECORD;
			break;
		case PCM_CAPTURE_ASR:
			ret = ADSP_SCENE_ASR_RECORD;
			break;
		case PCM_CAPTURE_ACD:
			ret = ADSP_SCENE_ACD_RECORD;
			break;
		default:
			AUD_LOG_INFO(AUD_CORE, "pcm capture stream(0x%x) unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	case SCENE_HAPTIC:
		switch (stream_id) {
		case XR_MEDIA7:
			ret = ADSP_SCENE_HAPTIC;
			break;
		case XR_MEDIA8:
			ret = ADSP_SCENE_ULTRA_HAPTIC;
			break;
		default:
			AUD_LOG_INFO(AUD_CORE, "haptic stream(0x%x) unexpect.",
				stream_id);
			ret = -EINVAL;
			break;
		}
		break;
	case SCENE_COMPR_CAPTURE:
		ret = ADSP_SCENE_OFFLOAD_RECORD;
		break;
	case SCENE_COMPR_PLAYBACK:
		ret = ADSP_SCENE_OFFLOAD_PLAY;
		break;
	case SCENE_VOIP_CAPTURE:
		ret = ADSP_SCENE_VOIP_UL;
		break;
	case SCENE_VOIP_PLAYBACK:
		ret = ADSP_SCENE_VOIP_DL;
		break;
	case SCENE_VOICE_CAPTURE:
		ret = ADSP_SCENE_VOICE_CALL_UL;
		break;
	case SCENE_VOICE_PLAYBACK:
		ret = ADSP_SCENE_VOICE_CALL_DL;
		break;
	case SCENE_HPF:
		ret = ADSP_SCENE_HFP;
		break;
	case SCENE_LOOPBACK:
		ret = ADSP_SCENE_LOOPBACK;
		break;
	case SCENE_MMAP_PLAYBACK:
		ret = ADSP_SCENE_MMAP_PLAY;
		break;
	case SCENE_MMAP_CAPTURE:
		ret = ADSP_SCENE_MMAP_RECORD;
		break;
	case SCENE_SPATIAL:
		ret = ADSP_SCENE_SPATIAL_PLAY;
		break;
	case SCENE_KARAOKE_PLAYBACK:
		ret = ADSP_SCENE_KARAOKE_DL;
		break;
	case SCENE_KARAOKE_CAPTURE:
		ret = ADSP_SCENE_KARAOKE_UL;
		break;
	case SCENE_INCALL_PLAYBACK:
		ret = ADSP_SCENE_MUSIC_INCALL_PLAY;
		break;
	case SCENE_INCALL_CAPTURE:
		ret = ADSP_SCENE_VOICE_CALL_RECORD;
		break;
	case SCENE_HF_PLAYBACK:
		ret = ADSP_SCENE_HF_DL;
		break;
	case SCENE_HF_CAPTURE:
		ret = ADSP_SCENE_HF_UL;
		break;
	case SCENE_EPU_PLAYBACK:
		ret = ADSP_SCENE_EPU_PLAY;
		break;
	case SCENE_PROXY_PLAYBACK:
		ret = ADSP_SCENE_PROXY_DL;
		break;
	case SCENE_PROXY_CAPTURE:
		ret = ADSP_SCENE_PROXY_UL;
		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "session id(0x%x) unexpect.", session_id);
		ret = -EINVAL;
		break;
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_set_bt_fmt
 * description: set bt codec info.
 * parameter:
 *		port_info : audio interface port info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_acore_set_bt_fmt(struct adsp_dev_port_info *port_info)
{
	int ret = EOK;
	struct bt_codec_config bt_config = {0};

	xr_bt_config_query(&bt_config);

	memcpy(&port_info->bt_config, &bt_config, sizeof(struct bt_codec_config));

	return ret;
}

int xr_acore_reference_config_port(int port_id)
{
	int ec_port = 0;

	switch (port_id) {
	case XR_I2S0_TX:
		ec_port = PORT_ID_ADSP_IIS0;
		break;
	case XR_I2S1_TX:
		ec_port = PORT_ID_ADSP_IIS1;
		break;
	case XR_I2S2_TX:
		ec_port = PORT_ID_ADSP_IIS2;
		break;
	case XR_I2S3_TX:
		ec_port = PORT_ID_ADSP_IIS3;
		break;
	case XR_I2S4_TX:
		ec_port = PORT_ID_ADSP_IIS4;
		break;
	case XR_I2S5_TX:
		ec_port = PORT_ID_ADSP_IIS5;
		break;
	case XR_I2S6_TX:
		ec_port = PORT_ID_LMS_IIS6;
		break;
	case XR_I2S7_TX:
		ec_port = PORT_ID_LMS_IIS7;
		break;
	case XR_I2S10_TX:
		ec_port = PORT_ID_AUDIFIIS10;
		break;
	case XR_I2S12_TX:
		ec_port = PORT_ID_AUDIFIIS12;
		break;
	case XR_PDM:
		ec_port = PORT_ID_AUDIF_PDM0;
		break;
	case XR_VAD_PDM3:
		ec_port = PORT_ID_VAD_PDM3;
		break;
	case XR_AUDIO_PROXY_TX:
		ec_port = PORT_ID_PROXY;
		break;

	default:
		AUD_LOG_INFO(AUD_SOC, "no port for ec");
		break;
	}
	AUD_LOG_INFO(AUD_SOC, "ec port %d", ec_port);

	return ec_port;
}

/************************************************************************
 * function: xr_pdm_dev_port_get
 * description: get pdm dev port id.
 * parameter:
 *		port_id : be pdm port
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
uint32_t xr_pdm_dev_port_get(struct adsp_dev_port_info *port_info,
	int port_id)
{
	int pdm_dev_type = xr_pdm_dev_type_query();
	int adsp_port_id = 0;

	if (port_id != XR_PDM) {
		AUD_LOG_ERR(AUD_CORE, "not pdm port id:%d.", port_id);
		return -1;
	}

	AUD_LOG_DBG(AUD_CORE, "pdm dev type:%d.", pdm_dev_type);
	switch (pdm_dev_type) {
	case PDM0:
		adsp_port_id = PORT_ID_AUDIF_PDM0;
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM0;
			port_info->dai_info[1].port_id = PORT_ID_INVALID;
		}
		break;
	case PDM1:
		adsp_port_id = PORT_ID_AUDIF_PDM1;
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM1;
			port_info->dai_info[1].port_id = PORT_ID_INVALID;
		}
		break;
	case PDM2:
		adsp_port_id = PORT_ID_AUDIF_PDM2;
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM2;
			port_info->dai_info[1].port_id = PORT_ID_INVALID;
		}
		break;
	case PDM3:
		adsp_port_id = PORT_ID_VAD_PDM3;
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_VAD_PDM3;
			port_info->dai_info[1].port_id = PORT_ID_INVALID;
		}
		break;
	case PDM0_1:
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM0;
			port_info->dai_info[1].port_id = PORT_ID_AUDIF_PDM1;
		}
		break;
	case PDM0_1_2:
		adsp_port_id = PORT_ID_AUDIF_PDM_COMBINATION;
		if (port_info) {
			port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM_COMBINATION;
			port_info->dai_info[1].port_id = PORT_ID_INVALID;
		}
		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "unsupport pdm dev type:%d.", pdm_dev_type);
		break;
	}

	return adsp_port_id;
}

/************************************************************************
 * function: xr_acore_port_id_config
 * description: set audio interface id info.
 * parameter:
 *		port_info : audio interface port info
 *		port_id : audio interface port id
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
static int xr_acore_port_id_config(struct adsp_dev_port_info *port_info,
	int port_id)
{
	int ret = EOK;

	switch (port_id) {
	case XR_I2S0_TX:
	case XR_I2S0_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS0;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		xr_acore_set_bt_fmt(port_info);
		AUD_LOG_INFO(AUD_CORE, "bt: type %d, rate %d, chs %d, bits %d",
			port_info->bt_config.port_info.codec_type,
			port_info->bt_config.port_info.sample_rate,
			port_info->bt_config.port_info.channels,
			port_info->bt_config.port_info.bit_width);
		break;
	case XR_I2S1_TX:
	case XR_I2S1_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS1;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		xr_acore_set_bt_fmt(port_info);
		AUD_LOG_INFO(AUD_CORE, "bt: type %d, rate %d, chs %d, bits %d",
			port_info->bt_config.port_info.codec_type,
			port_info->bt_config.port_info.sample_rate,
			port_info->bt_config.port_info.channels,
			port_info->bt_config.port_info.bit_width);
		break;
	case XR_I2S2_TX:
	case XR_I2S2_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS2;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S3_TX:
	case XR_I2S3_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS3;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S4_TX:
	case XR_I2S4_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS4;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S5_TX:
	case XR_I2S5_RX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS5;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S6_RX:
	case XR_I2S6_TX:
		port_info->dai_info[0].port_id = PORT_ID_LMS_IIS6;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S7_RX:
	case XR_I2S7_TX:
		port_info->dai_info[0].port_id = PORT_ID_LMS_IIS7;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S8_RX:
	case XR_I2S8_TX:
		port_info->dai_info[0].port_id = PORT_ID_LMS_IIS8;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S9_RX:
	case XR_I2S9_TX:
		port_info->dai_info[0].port_id = PORT_ID_ADSP_IIS9;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S10_TX:
	case XR_I2S10_RX:
		port_info->dai_info[0].port_id = PORT_ID_AUDIFIIS10;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S11_RX:
	case XR_I2S11_TX:
		port_info->dai_info[0].port_id = PORT_ID_AUDIFIIS11;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S12_TX:
	case XR_I2S12_RX:
		port_info->dai_info[0].port_id = PORT_ID_AUDIFIIS12;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S13_RX:
	case XR_I2S13_TX:
		port_info->dai_info[0].port_id = PORT_ID_AUDIFIIS13;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S14_RX:
	case XR_I2S14_TX:
		port_info->dai_info[0].port_id = PORT_ID_AUDIFIIS14;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_I2S7_8_RX:
	case XR_I2S7_8_TX:
		port_info->dai_info[0].port_id = PORT_ID_LMS_IIS7;
		port_info->dai_info[1].port_id = PORT_ID_LMS_IIS8;
		break;
	case XR_PDM:
		ret = xr_pdm_dev_port_get(port_info, port_id);
		break;
	case XR_PDM1:
		port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM1;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_PDM2:
		port_info->dai_info[0].port_id = PORT_ID_AUDIF_PDM2;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_VAD_PDM3:
		port_info->dai_info[0].port_id = PORT_ID_VAD_PDM3;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_AUDIO_USB_TX:
	case XR_AUDIO_USB_RX:
		port_info->dai_info[0].port_id = PORT_ID_USB;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_AUDIO_PCIE_TX:
	case XR_AUDIO_PCIE_RX:
		port_info->dai_info[0].port_id = PORT_ID_PCIE;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	case XR_AUDIO_PROXY_TX:
	case XR_AUDIO_PROXY_RX:
		port_info->dai_info[0].port_id = PORT_ID_PROXY;
		port_info->dai_info[1].port_id = PORT_ID_INVALID;
		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "unsupport port(%d)", port_id);
		break;
	}

	return ret;
}

uint32_t xr_acore_port_dir_get(int port_id)
{
	int ret = 0;

	switch (port_id) {
	case XR_I2S0_TX:
	case XR_I2S1_TX:
	case XR_I2S2_TX:
	case XR_I2S3_TX:
	case XR_I2S4_TX:
	case XR_I2S5_TX:
	case XR_I2S6_TX:
	case XR_I2S7_TX:
	case XR_I2S8_TX:
	case XR_I2S9_TX:
	case XR_I2S10_TX:
	case XR_I2S11_TX:
	case XR_I2S12_TX:
	case XR_I2S13_TX:
	case XR_I2S14_TX:
	case XR_I2S15_TX:
	case XR_I2S16_TX:
	case XR_I2S17_TX:
	case XR_I2S7_8_TX:
	case XR_PDM:
	case XR_PDM1:
	case XR_PDM2:
	case XR_VAD_PDM3:
	case XR_AUDIO_USB_TX:
	case XR_AUDIO_PROXY_TX:
		ret = PORT_DIR_TX;
		break;
	case XR_I2S0_RX:
	case XR_I2S1_RX:
	case XR_I2S2_RX:
	case XR_I2S3_RX:
	case XR_I2S4_RX:
	case XR_I2S5_RX:
	case XR_I2S6_RX:
	case XR_I2S7_RX:
	case XR_I2S8_RX:
	case XR_I2S9_RX:
	case XR_I2S10_RX:
	case XR_I2S11_RX:
	case XR_I2S12_RX:
	case XR_I2S13_RX:
	case XR_I2S14_RX:
	case XR_I2S15_RX:
	case XR_I2S7_8_RX:
	case XR_AUDIO_USB_RX:
	case XR_AUDIO_PROXY_RX:
		ret = PORT_DIR_RX;
		break;
	default:
		AUD_LOG_ERR(AUD_CORE, "unknown port %d.", port_id);
		ret = PORT_DIR_TX;
		break;
	}
	return ret;
}

/************************************************************************
 * function: xr_acore_port_id_get
 * description: set audio interface id info.
 * parameter:
 *		port_id : audio interface port id
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
uint32_t xr_acore_port_id_get(int port_id)
{
	uint32_t adsp_port_id = 0;

	switch (port_id) {
	case XR_I2S0_TX:
	case XR_I2S0_RX:
		adsp_port_id = PORT_ID_ADSP_IIS0;
		break;
	case XR_I2S1_TX:
	case XR_I2S1_RX:
		adsp_port_id = PORT_ID_ADSP_IIS1;
		break;
	case XR_I2S2_TX:
	case XR_I2S2_RX:
		adsp_port_id = PORT_ID_ADSP_IIS2;
		break;
	case XR_I2S3_TX:
	case XR_I2S3_RX:
		adsp_port_id = PORT_ID_ADSP_IIS3;
		break;
	case XR_I2S4_TX:
	case XR_I2S4_RX:
		adsp_port_id = PORT_ID_ADSP_IIS4;
		break;
	case XR_I2S5_TX:
	case XR_I2S5_RX:
		adsp_port_id = PORT_ID_ADSP_IIS5;
		break;
	case XR_I2S6_TX:
	case XR_I2S6_RX:
		adsp_port_id = PORT_ID_LMS_IIS6;
		break;
	case XR_I2S7_TX:
	case XR_I2S7_RX:
		adsp_port_id = PORT_ID_LMS_IIS7;
		break;
	case XR_I2S8_TX:
	case XR_I2S8_RX:
		adsp_port_id = PORT_ID_LMS_IIS8;
		break;
	case XR_I2S9_TX:
	case XR_I2S9_RX:
		adsp_port_id = PORT_ID_ADSP_IIS9;
		break;
	case XR_I2S10_TX:
	case XR_I2S10_RX:
		adsp_port_id = PORT_ID_AUDIFIIS10;
		break;
	case XR_I2S11_TX:
	case XR_I2S11_RX:
		adsp_port_id = PORT_ID_AUDIFIIS11;
		break;
	case XR_I2S12_TX:
	case XR_I2S12_RX:
		adsp_port_id = PORT_ID_AUDIFIIS12;
		break;
	case XR_I2S13_TX:
	case XR_I2S13_RX:
		adsp_port_id = PORT_ID_AUDIFIIS13;
		break;
	case XR_I2S14_TX:
	case XR_I2S14_RX:
		adsp_port_id = PORT_ID_AUDIFIIS14;
		break;
	case XR_PDM:
		adsp_port_id = xr_pdm_dev_port_get(NULL, XR_PDM);
		break;
	case XR_PDM1:
		adsp_port_id = PORT_ID_AUDIF_PDM1;
		break;
	case XR_PDM2:
		adsp_port_id = PORT_ID_AUDIF_PDM2;
		break;
	case XR_VAD_PDM3:
		adsp_port_id = PORT_ID_VAD_PDM3;
		break;
	case XR_AUDIO_USB_TX:
	case XR_AUDIO_USB_RX:
		adsp_port_id = PORT_ID_USB;
		break;
	case XR_AUDIO_PCIE_TX:
	case XR_AUDIO_PCIE_RX:
		adsp_port_id = PORT_ID_PCIE;
		break;
	case XR_AUDIO_PROXY_TX:
	case XR_AUDIO_PROXY_RX:
		adsp_port_id = PORT_ID_PROXY;
		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "unsupport port(%d)", port_id);
		break;
	}

	return adsp_port_id;
}

/************************************************************************
 * function: xr_acore_loop_mode_set
 * description: set audio loopback mode
 * parameter:
 *		ac_strm : stream instance
 *		info : info ptr
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_loop_mode_set(struct acore_stream *ac_strm, void *info)
{
	int ret = EOK;

	if (ac_strm->strm_dir == STRM_DIR_DUAL) {
		struct adsp_scene_lp_startup_info *lp_startup_info = info;

		/* fill loopback type info */
		lp_startup_info->lp_type = (uint16_t)xr_loopback_type_query();
		AUD_LOG_DBG(AUD_CORE, "lp_type: %d", lp_startup_info->lp_type);
	} else
		ret = -1;

	return ret;
}

/************************************************************************
 * function: xr_acore_port_cmask_set
 * description: set port cmask.
 * parameter:
 *		port_info: audio interface port info
 *		port_id : be pdm port
 *		dai_fmt : be dai format info
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
void xr_acore_port_cmask_set(struct adsp_dev_port_info *port_info,
	int port_id, struct dai_format *dai_fmt)
{
	int pdm_dev_type = xr_pdm_dev_type_query();

	if (port_id != XR_PDM)
		return;

	AUD_LOG_DBG(AUD_CORE, "pdm dev type:%d.", pdm_dev_type);
	switch (pdm_dev_type) {
	case PDM0:
	case PDM1:
	case PDM2:
	case PDM3:
	case PDM0_1_2:
		port_info->dai_info[0].cmask = dai_fmt->cmask;
		break;
	case PDM0_1:
		port_info->dai_info[0].cmask = dai_fmt->cmask & PDM0_CMASK_MASK;
		port_info->dai_info[1].cmask = dai_fmt->cmask >> PDM1_CMASK_SHIFT
			& PDM1_CMASK_MASK;
		break;
	default:
		AUD_LOG_INFO(AUD_CORE, "unsupport pdm dev type:%d.", pdm_dev_type);
		break;
	}

	AUD_LOG_INFO(AUD_CORE, "cmask: dai_info[0]= 0x%x, dai_info[1]= 0x%x.",
		port_info->dai_info[0].cmask, port_info->dai_info[1].cmask);
}

/************************************************************************
 * function: xr_acore_port_avail
 * description: check audio interface status.
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		BOOL
 ************************************************************************/
static bool xr_acore_port_avail(struct acore_stream *ac_strm)
{
	int num = ac_strm->port_num;
	int status;
	int i;

	/* only usb hot plugging need currently */
	for (i = 0; i < num; i++) {
		if ((ac_strm->port_info[i] == XR_AUDIO_USB_RX) ||
			(ac_strm->port_info[i] == XR_AUDIO_USB_TX)) {
			status = xr_audio_usb_connect_status_get();
			if (status <= 0)
				return false;
		}
	}

	return true;
}

/************************************************************************
 * function: xr_acore_port_set
 * description: set audio interface id info.
 * parameter:
 *		ac_strm : stream instance
 *		info : info ptr
 *		en : 1 - open port
 *			 0 - close port
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_port_set(struct acore_stream *ac_strm, void *info, bool en)
{
	int ret = EOK;
	int portId;

	struct dai_format *dai_fmt;

	/* config port id */
	if (ac_strm->strm_dir == STRM_DIR_DUAL) {
		struct adsp_scene_lp_startup_info *lpStartupInfo =
			(struct adsp_scene_lp_startup_info *)info;

		dai_fmt = xr_aif_dev_cfg_get(ac_strm->in_port_id);
		lpStartupInfo->ul_dai_info.port_id = xr_acore_port_id_get(ac_strm->in_port_id);
		lpStartupInfo->ul_dai_info.ms_mode = dai_fmt->ms_mode;
		/* update port format info */
		lpStartupInfo->ul_dai_info.sample_rate = dai_fmt->samples;
		lpStartupInfo->ul_dai_info.bit_width = dai_fmt->bit_width;
		lpStartupInfo->ul_dai_info.channels = dai_fmt->channels;
		AUD_LOG_DBG(AUD_CORE, "ul_dai_info:port(%u) rate(%u) bits(%u) channels(%u) ms_mode(%u)",
			lpStartupInfo->ul_dai_info.port_id,
			lpStartupInfo->ul_dai_info.sample_rate,
			lpStartupInfo->ul_dai_info.bit_width,
			lpStartupInfo->ul_dai_info.channels,
			lpStartupInfo->ul_dai_info.ms_mode);

		dai_fmt = xr_aif_dev_cfg_get(ac_strm->out_port_id);
		lpStartupInfo->dl_dai_info.port_id = xr_acore_port_id_get(ac_strm->out_port_id);
		lpStartupInfo->dl_dai_info.ms_mode = dai_fmt->ms_mode;
		/* update port format info */
		lpStartupInfo->dl_dai_info.sample_rate = dai_fmt->samples;
		lpStartupInfo->dl_dai_info.bit_width = dai_fmt->bit_width;
		lpStartupInfo->dl_dai_info.channels = dai_fmt->channels;
		AUD_LOG_DBG(AUD_CORE, "dl_dai_info:port(%u) rate(%u) bits(%u) channels(%u) ms_mode(%u)",
			lpStartupInfo->dl_dai_info.port_id,
			lpStartupInfo->dl_dai_info.sample_rate,
			lpStartupInfo->dl_dai_info.bit_width,
			lpStartupInfo->dl_dai_info.channels,
			lpStartupInfo->dl_dai_info.ms_mode);
	} else {
		struct adsp_dev_port_info *portInfo = info;

		portId = ac_strm->port_id;
		ret = xr_acore_port_id_config(portInfo, portId);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_CORE, "config port(%d) fail", portId);
			goto done;
		}

		dai_fmt = xr_aif_dev_cfg_get(portId);
		/* update port format info */
		portInfo->dai_info[0].sample_rate = dai_fmt->samples;
		portInfo->dai_info[0].bit_width = dai_fmt->bit_width;
		portInfo->dai_info[0].channels = dai_fmt->channels;
		portInfo->dai_info[0].ms_mode = dai_fmt->ms_mode;
		portInfo->dai_info[0].tdm_frame_offset = dai_fmt->tdm_frame_offset;
		portInfo->dai_info[1].sample_rate = dai_fmt->samples;
		portInfo->dai_info[1].bit_width = dai_fmt->bit_width;
		portInfo->dai_info[1].channels = dai_fmt->channels;
		portInfo->dai_info[1].ms_mode = dai_fmt->ms_mode;
		portInfo->dai_info[1].tdm_frame_offset = dai_fmt->tdm_frame_offset;
		xr_acore_port_cmask_set(portInfo, portId, dai_fmt);

		AUD_LOG_INFO(AUD_CORE, "port(%d): rate(%u) bits(%u) channels(%u) codec_type(%u)",
			ac_strm->port_id,
			portInfo->dai_info[0].sample_rate,
			portInfo->dai_info[0].bit_width,
			portInfo->dai_info[0].channels,
			portInfo->dai_info[0].codec_type);

		/* config port enable status */
		if (en) {
			bool port_avail = true;

			port_avail = xr_acore_port_avail(ac_strm);
			if (port_avail == false) {
				AUD_LOG_ERR(AUD_CORE, "audio port invaild.");
				ret = -EINVAL;
				goto done;
			}

			portInfo->enable_flag = 1;

			ret = xr_acore_chan_map_info_fill(ac_strm, portInfo);
			if (ret < 0)
				goto done;

			if ((ac_strm->port_id == XR_AUDIO_USB_RX) ||
				(ac_strm->port_id == XR_AUDIO_USB_TX)) {
				struct aud_usb_offload_info info;

				ret = xr_audio_usb_offload_param_get((struct aud_usb_offload_info *)&info,
					ac_strm->strm_dir, ac_strm->dai_fmt, &ac_strm->usb_card_id);
				if (ret < 0) {
					AUD_LOG_INFO(AUD_CORE, "usb parameter get fail");
					goto done;
				}
				if (ac_strm->port_id == XR_AUDIO_USB_RX)
					ac_strm->rx_usb_active = true;
				else
					ac_strm->tx_usb_active = true;

				/* config usb interface info */
				portInfo->usb_info.intf_num = info.intf_num;
				portInfo->usb_info.alt_num = info.alt_setting;
				portInfo->usb_info.idle_intf_num = info.idle_intf_num;
				portInfo->usb_info.idle_alt_num = info.idle_alt_setting;
				portInfo->usb_info.pipe = info.pipe;
				portInfo->usb_info.datainterval = info.datainterval;
				portInfo->usb_info.clock_id = info.clock_id;
				portInfo->usb_info.protocol = info.protocol;
				portInfo->usb_info.ctrl_intf = info.ctrl_intf;
				portInfo->usb_info.sync_pipe = info.sync_pipe;
				portInfo->usb_info.sync_interval = info.sync_interval;
				portInfo->usb_info.attributes = info.attributes;
				portInfo->usb_info.dev_type = info.dev_type;
				/* config usb dai info */
				portInfo->usb_info.format = ac_strm->dai_fmt.pcm_fmt;
				portInfo->usb_info.bits = ac_strm->dai_fmt.bit_width;
				AUD_LOG_INFO(AUD_CORE, "usb dai info. format(%d) bits(%d) type(%d)",
					portInfo->usb_info.format, portInfo->usb_info.bits,
					portInfo->usb_info.dev_type);
			}
		} else {
			/* release audio usb */
			if ((ac_strm->port_id == XR_AUDIO_USB_RX) ||
				(ac_strm->port_id == XR_AUDIO_USB_TX)) {
				ret = xr_audio_usb_offload_param_release(
					ac_strm->strm_dir, ac_strm->dai_fmt, ac_strm->usb_card_id);
				if (ret < 0)
					AUD_LOG_ERR(AUD_CORE, "usb parameter release fail");

				if (ac_strm->port_id == XR_AUDIO_USB_RX)
					ac_strm->rx_usb_active = false;
				else
					ac_strm->tx_usb_active = false;
			}

			portInfo->enable_flag = 0;
		}

		AUD_LOG_DBG(AUD_CORE, "port(%d) enable flag(%d)", portId,
			portInfo->enable_flag);
	}

done:
	return ret;
}

/************************************************************************
 * function: xr_acore_epu_set
 * description: set audio epu.
 * parameter:
 *		ac_strm : stream instance
 *		info : info ptr
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_epu_set(struct acore_stream *ac_strm, void *info)
{
	struct adsp_scene_startup_info *startup_info = info;
	uint32_t epu_port_id = 0;
	struct dai_format *epu_format;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_PROXY_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_PROXY_UL)) {
		startup_info->epu_info.unit_type = TYPE_MODEM_I2S;
		startup_info->epu_info.u.i2s.port_id = PORT_ID_ADSP_IIS3;
		startup_info->epu_info.u.i2s.sample_rate = 48000;
		startup_info->epu_info.u.i2s.codec_type = 0;
		startup_info->epu_info.u.i2s.bit_width = PCM_FMTBIT_16;
		startup_info->epu_info.u.i2s.channels = 2;
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_EPU_PLAY) {
		if (ac_strm->adsp_ins_id == STRM_INS_1) {
			startup_info->epu_info.unit_type = TYPE_HDMI;
			epu_port_id = XR_I2S3_TX;
			/* reservre param is used to set delay time only in pad product */
			startup_info->epu_info.u.i2s.reserve =
				xr_audio_dpin_scene_delaytime_query();
		} else
			AUD_LOG_DBG(AUD_CORE, "adsp ins id=%d", ac_strm->adsp_ins_id);
		epu_format = xr_aif_dev_cfg_get(epu_port_id);
		startup_info->epu_info.u.i2s.port_id = xr_acore_port_id_get(epu_port_id);
		startup_info->epu_info.u.i2s.sample_rate = epu_format->samples;
		startup_info->epu_info.u.i2s.codec_type = 0;
		startup_info->epu_info.u.i2s.bit_width = epu_format->bit_width;
		startup_info->epu_info.u.i2s.channels = epu_format->channels;
		startup_info->epu_info.u.i2s.ms_mode = epu_format->ms_mode;
		startup_info->epu_info.u.i2s.tdm_frame_offset = epu_format->tdm_frame_offset;
	} else if ((ac_strm->adsp_sc_t == ADSP_SCENE_HF_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_HF_UL)) {
		startup_info->epu_info.unit_type = TYPE_BT;
		startup_info->epu_info.u.i2s.port_id = PORT_ID_ADSP_IIS0;
		startup_info->epu_info.u.i2s.sample_rate = 16000;
		startup_info->epu_info.u.i2s.codec_type = 0;
		startup_info->epu_info.u.i2s.bit_width = PCM_FMTBIT_16;
		startup_info->epu_info.u.i2s.channels = 2;
		startup_info->epu_info.u.i2s.ms_mode = DSP_IIS_MASTER_MODE;
	} else
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d", ac_strm->adsp_sc_t);

	AUD_LOG_DBG(AUD_CORE, "sample:%d,chan:%d,bitwidth:%d,ms mode:%d",
		startup_info->epu_info.u.i2s.sample_rate,
		startup_info->epu_info.u.i2s.channels,
		startup_info->epu_info.u.i2s.bit_width,
		startup_info->epu_info.u.i2s.ms_mode);
	return 0;
}

/************************************************************************
 * function: xr_acore_dualcore_set
 * description: set audio dual core parameter.
 * parameter:
 *		ac_strm : stream instance
 *		info : info ptr
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_dualcore_set(struct acore_stream *ac_strm, void *info)
{
	struct adsp_dualcore_info *dual_info = (struct adsp_dualcore_info *)info;

	dual_info->enable_flag = 0;
	dual_info->topo_id = 0;
	dual_info->channel_mask = 0;
	return EOK;
}

/************************************************************************
 * function: xr_acore_add_path_config
 * description: Configure additional path
 * parameter:
 *		ac_strm : stream instance
 *		en :
 *			true : enable path
 *			false : disable path
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_acore_add_path_config(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct xring_aud_msg pathUpdateMsg = {0};
	struct adsp_dev_port_info *portInfo;
	struct dai_format *dai_fmt = NULL;
	int port_idx = 0;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_LOOPBACK) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "scene(%d)", ac_strm->adsp_sc_t);
		return ret;
	}

	/*for kwsvote adsp poweron*/
	ret = xr_acore_kwsrelated_vote(ac_strm->adsp_sc_t, ac_strm->sess_id, true);
	if (ret != 0)
		AUD_LOG_INFO(AUD_CORE, "scene(%d) kws related_vote ret=%d", ac_strm->adsp_sc_t, ret);

	for (port_idx = 1; port_idx < ac_strm->port_num; port_idx++) {
		/* update pord id */
		ac_strm->port_id = ac_strm->port_info[port_idx];

		dai_fmt = xr_aif_dev_cfg_get(ac_strm->port_id);
		if (dai_fmt != NULL) {
			/* update dai format info */
			ac_strm->dai_fmt.samples = dai_fmt->samples;
			ac_strm->dai_fmt.channels = dai_fmt->channels;
			ac_strm->dai_fmt.bit_width = dai_fmt->bit_width;

			AUD_LOG_INFO(AUD_CORE, "port(%d): rate(%d) channels(%d) bits(%d)",
				ac_strm->port_id, dai_fmt->samples,
				dai_fmt->channels, dai_fmt->bit_width);
		}

		portInfo = (struct adsp_dev_port_info *)&pathUpdateMsg.data[0];
		ret = xr_acore_port_set(ac_strm, (void *)portInfo, true);
		if (ret < 0) {
			AUD_LOG_INFO(AUD_CORE, "set port failure.");
			return ret;
		}

		//ret = xr_acore_peri_sel_set(ac_strm, (void *)portInfo);
		//if (ret < 0) {
		//	ret = -EINVAL;
		//	AUD_LOG_ERR(AUD_CORE, "port slot set failure.");
		//	return ret;
		//}

		/* fill path update message */
		pathUpdateMsg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
		pathUpdateMsg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
		pathUpdateMsg.header.cmd_id = ADSP_HW_MODULE_CTRL;
		pathUpdateMsg.header.func_id = ADSP_SET_DEV_PATH;
		pathUpdateMsg.header.result = 0;
		pathUpdateMsg.header.msg_source = AP_AUDIO_MSG;
		pathUpdateMsg.header.len = sizeof(struct xring_aud_msg_header) +
			sizeof(struct adsp_dev_port_info);

		AUD_LOG_DBG_LIM(AUD_CORE, "message info 0: %x %x %x %x",
			(uint32_t)pathUpdateMsg.data[0],
			(uint32_t)pathUpdateMsg.data[4],
			(uint32_t)pathUpdateMsg.data[8],
			(uint32_t)pathUpdateMsg.data[12]);
		AUD_LOG_DBG_LIM(AUD_CORE, "message info 1: %x %x %x %x",
			(uint32_t)pathUpdateMsg.data[16],
			(uint32_t)pathUpdateMsg.data[20],
			(uint32_t)pathUpdateMsg.data[24],
			(uint32_t)pathUpdateMsg.data[28]);

		/* send starup message */
		ret = xr_acore_message_send((struct xring_aud_msg *)&pathUpdateMsg);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "send path update message failure.");
			return ret;
		}
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_path_update
 * description: set path status
 * parameter:
 *		ac_strm : stream instance
 *		en :
 *			true : enable path
 *			false : disable path
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_acore_path_update(struct acore_stream *ac_strm, bool en)
{
	int ret = EOK;
	struct xring_aud_msg pathUpdateMsg = {0};
	struct adsp_dev_port_info *portInfo;
	bool usb_scene = (ac_strm->port_id == XR_AUDIO_USB_RX ||
		ac_strm->port_id == XR_AUDIO_USB_TX);

	AUD_LOG_INFO(AUD_CORE, "port(%d) status(%d) update.", ac_strm->port_id, en);

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_LOOPBACK) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "scene(%d)", ac_strm->adsp_sc_t);
		return ret;
	}

	/*for kwsvote adsp poweron*/
	ret = xr_acore_kwsrelated_vote(ac_strm->adsp_sc_t, ac_strm->sess_id, true);
	if (ret != 0)
		AUD_LOG_INFO(AUD_CORE, "scene(%d) kws related_vote ret=%d", ac_strm->adsp_sc_t, ret);

	xr_acore_usb_cfg_lock(usb_scene);

	portInfo = (struct adsp_dev_port_info *)&pathUpdateMsg.data[0];
	ret = xr_acore_port_set(ac_strm, (void *)portInfo, en);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "set port failure.");
		goto unlock_usb;
	}

	//ret = xr_acore_peri_sel_set(ac_strm, (void *)portInfo);
	//if (ret < 0) {
	//	ret = -EINVAL;
	//	AUD_LOG_ERR(AUD_CORE, "port slot set failure.");
	//	return ret;
	//}

	/* fill path update message */
	pathUpdateMsg.header.scene_id = (uint8_t)ac_strm->adsp_sc_t;
	pathUpdateMsg.header.ins_id = (uint8_t)ac_strm->adsp_ins_id;
	pathUpdateMsg.header.cmd_id = ADSP_HW_MODULE_CTRL;
	pathUpdateMsg.header.func_id = ADSP_SET_DEV_PATH;
	pathUpdateMsg.header.result = 0;
	pathUpdateMsg.header.msg_source = AP_AUDIO_MSG;
	pathUpdateMsg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct adsp_dev_port_info);

	AUD_LOG_DBG_LIM(AUD_CORE, "message info 0: %x %x %x %x",
		(uint32_t)pathUpdateMsg.data[0],
		(uint32_t)pathUpdateMsg.data[4],
		(uint32_t)pathUpdateMsg.data[8],
		(uint32_t)pathUpdateMsg.data[12]);
	AUD_LOG_DBG_LIM(AUD_CORE, "message info 1: %x %x %x %x",
		(uint32_t)pathUpdateMsg.data[16],
		(uint32_t)pathUpdateMsg.data[20],
		(uint32_t)pathUpdateMsg.data[24],
		(uint32_t)pathUpdateMsg.data[28]);

	/* send starup message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&pathUpdateMsg);
	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send path update message failure.");
	}

unlock_usb:
	xr_acore_usb_cfg_unlock(usb_scene);

	return ret;
}

void xr_acore_chan_map_item_init(struct channel_map_item *item,
	uint8_t scene_id, uint8_t stream_id, int dir)
{
	AUD_LOG_INFO(AUD_SOC, "stream id %d", stream_id);

	if (IS_ERR_OR_NULL(item)) {
		AUD_LOG_ERR(AUD_SOC, "item is null");
		return;
	}

	item->scene_id = scene_id;
	item->stream_id = stream_id;
	if (dir == STRM_DIR_PLAYBACK)
		item->map_info = (struct channel_map_info *)&chan_map_cfg_rx[stream_id];
	else
		item->map_info = (struct channel_map_info *)&chan_map_cfg_tx[stream_id];
	item->map_info->num = 2;
	item->map_info->info[0] = CHN_SLOT_0;
	item->map_info->info[1] = CHN_SLOT_1;

	if (scene_id == SCENE_PCM_CAPTURE)
		item->ref_info = (struct ec_ref_info *)&ec_ref_cfg[stream_id][0];
}

/************************************************************************
 * function: xr_acore_strm_chan_map_update
 * description: set channel map info to stream instance
 * parameter:
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_acore_strm_chan_map_update(uint8_t scene_id, uint8_t stream_id)
{
	int ret = EOK;
	int dir;
	uint16_t session_id = ((uint16_t)scene_id << 8) | stream_id;
	struct acore_stream *ac_strm = NULL;
	struct channel_map_item *item = NULL;

	dir = xr_acore_get_stream_dir(session_id);
	if (dir == STRM_DIR_PLAYBACK)
		item = (struct channel_map_item *)
			&chan_map_item_table[stream_id][STRM_DIR_PLAYBACK];
	else if (dir == STRM_DIR_CAPTURE)
		item = (struct channel_map_item *)
			&chan_map_item_table[stream_id][STRM_DIR_CAPTURE];
	else {
		AUD_LOG_INFO(AUD_SOC, "scene id %d dir[%d] unsupport",
			scene_id, dir);
		return ret;
	}

	if (IS_ERR_OR_NULL(item->map_info) || (item->map_info->num == 0))
		xr_acore_chan_map_item_init(item, scene_id, stream_id, dir);

	AUD_LOG_DBG(AUD_CORE, "sess id:%x chan num %d.", session_id,
		item->map_info->num);
	if (item->map_info->num > CHANNEL_NUM_MAX) {
		AUD_LOG_INFO(AUD_SOC, "invalid channel map num");
		return -EINVAL;
	}

	/* get audio core stream by session id */
	ac_strm = xr_acore_stream_get(session_id);
	if (!ac_strm) {
		AUD_LOG_ERR(AUD_CORE, "unexist session_id 0x%x.", session_id);
		return -EINVAL;
	}

	ac_strm->cmap_info = item->map_info;

	return ret;
}

/************************************************************************
 * function: xr_acore_chan_map_info_fill
 * description: startup channel map info fill
 * parameter:
 *		strm : audio stream instance
 *		info: port parameter info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static int xr_acore_chan_map_info_fill(struct acore_stream *strm,
	struct adsp_dev_port_info *info)
{
	int i = 0;

	if (info == NULL) {
		AUD_LOG_ERR(AUD_CORE, "info is NULL.");
		return -EINVAL;
	}

	/* fill channel map info by hal config */
	if (strm->cmap_info) {
		if (strm->cmap_info->num > CHANNEL_NUM_MAX) {
			AUD_LOG_ERR(AUD_CORE, "sess id:%x chan num:%d invalid.",
				strm->sess_id, strm->cmap_info->num);
			return -EINVAL;
		}

		AUD_LOG_DBG(AUD_SOC, "chan map num %d", strm->cmap_info->num);

		for (i = 0; i < strm->cmap_info->num; i++) {
			int slot_idx = strm->cmap_info->info[i];

			if (slot_idx > CHN_SLOT_MAX) {
				AUD_LOG_INFO(AUD_CORE, "chan[%d] map slot idx %d invalid.",
					i, slot_idx);
				continue;
			}

			info->channel_map[slot_idx] = i + 1;
			AUD_LOG_DBG(AUD_SOC, "chan[%d] map to slot[%d]", (i + 1), slot_idx);
		}
	} else {
		/* default fill stereo */
		info->channel_map[CHN_SLOT_0] = CHAN_1;
		info->channel_map[CHN_SLOT_1] = CHAN_2;
		AUD_LOG_INFO(AUD_SOC, "chan map default");
	}

	return 0;
}

int xr_acore_chan_map_info_cfg(struct channel_map_config *map_cfg)
{
	struct channel_map_item *item = NULL;
	int stream_id;

	AUD_LOG_DBG(AUD_SOC, "id:%d dir:%d ch:%d", map_cfg->pcm_id,
		map_cfg->dir, map_cfg->map_info.num);

	if (map_cfg->map_info.num > CHANNEL_NUM_MAX) {
		AUD_LOG_ERR(AUD_SOC, "channel num %d invalid",
			map_cfg->map_info.num);
		return -EINVAL;
	}

	stream_id = map_cfg->pcm_id;
	if (stream_id >= XR_MEDIA_MAX) {
		AUD_LOG_ERR(AUD_SOC, "stream id %d invalid", stream_id);
		return -EINVAL;
	}

	if (map_cfg->dir == STRM_DIR_PLAYBACK)
		item = (struct channel_map_item *)&chan_map_item_table[stream_id][0];
	else
		item = (struct channel_map_item *)&chan_map_item_table[stream_id][1];

	if (IS_ERR_OR_NULL(item->map_info)) {
		if (map_cfg->dir == STRM_DIR_PLAYBACK)
			xr_acore_chan_map_item_init(item, SCENE_PCM_PLAYBACK, stream_id, map_cfg->dir);
		else
			xr_acore_chan_map_item_init(item, SCENE_PCM_CAPTURE, stream_id, map_cfg->dir);
	}

	memcpy((void *)item->map_info, (void *)&map_cfg->map_info,
		sizeof(struct channel_map_info));

	AUD_LOG_DBG(AUD_SOC, "chan num %d map:%d %d %d %d %d %d %d",
		item->map_info->num, item->map_info->info[0],
		item->map_info->info[1], item->map_info->info[2],
		item->map_info->info[3], item->map_info->info[4],
		item->map_info->info[5], item->map_info->info[6]);
	AUD_LOG_DBG(AUD_SOC, "chan map:%d %d %d %d %d %d %d",
		item->map_info->info[7], item->map_info->info[8],
		item->map_info->info[9], item->map_info->info[10],
		item->map_info->info[11], item->map_info->info[12],
		item->map_info->info[13]);

	if (map_cfg->dir) {
		if (item->ref_info) {
			memcpy((void *)item->ref_info, (void *)&map_cfg->ref_info[0],
				sizeof(struct ec_ref_info));
			AUD_LOG_DBG(AUD_SOC, "ec-0: 0x%x 0x%x 0x%x", map_cfg->ref_info[0].ec_type,
				map_cfg->ref_info[0].port_id, map_cfg->ref_info[0].channel_mask);
			AUD_LOG_DBG(AUD_SOC, "ec-1: 0x%x 0x%x 0x%x", map_cfg->ref_info[1].ec_type,
				map_cfg->ref_info[1].port_id, map_cfg->ref_info[1].channel_mask);
		}
	}

	return 1;
}


/************************************************************************
 * function: xr_adsp_vote_info_get
 * description: get adsp power vote info.
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_adsp_vote_info_get(void)
{
	int ret = 0;
	struct adsp_vote_info *voteInfo = NULL;
	struct acore_client *ac = xr_acore_get_acore_client();

	if (!ac) {
		AUD_LOG_ERR(AUD_CORE, "audio client is null");
		ret = -1;
		return ret;
	}

	mutex_lock(&ac->vote_lock);

	list_for_each_entry(voteInfo, &ac->vote_list, vote_info_list) {
		if (voteInfo != NULL && (voteInfo->pu_vote_cnt > voteInfo->pd_vote_cnt)) {
			AUD_LOG_INFO(AUD_CORE, "audio_session(0x%x), pu: cnt(%d), pd: cnt(%d)",
				voteInfo->sess_id, voteInfo->pu_vote_cnt, voteInfo->pd_vote_cnt);
		}
	}

	mutex_unlock(&ac->vote_lock);

	return ret;
}

/************************************************************************
 * function: xr_adsp_vote_register
 * description: register adsp power vote.
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_adsp_vote_register(uint16_t session_id)
{
	int ret = 0;
	struct adsp_vote_info *voteInfo = NULL;
	struct acore_client *ac = xr_acore_get_acore_client();

	if (!ac) {
		AUD_LOG_ERR(AUD_CORE, "audio client is null");
		ret = -1;
		return ret;
	}

	if (atomic_read(&ac->ssr_flag))
		return ret;

	voteInfo = xr_adsp_vote_item_get(session_id);
	if (voteInfo != NULL) {
		if (voteInfo->vote_flag) {
			ret = -1;
			AUD_LOG_ERR(AUD_CORE, "re-vote PU: session id(0x%x).", session_id);
			return ret;
		}

		voteInfo->vote_flag = 1;
		voteInfo->pu_vote_cnt++;
	} else {
		AUD_LOG_DBG(AUD_CORE, "vote info alloc: session id(0x%x) tstamp(%lld).",
			session_id, (uint64_t)ktime_get_ns());
		voteInfo = kzalloc(sizeof(struct adsp_vote_info), GFP_KERNEL);
		if (voteInfo) {
			voteInfo->sess_id = session_id;
			voteInfo->vote_flag = 1;
			voteInfo->pu_vote_cnt++;

			mutex_lock(&ac->vote_lock);
			list_add(&voteInfo->vote_info_list, &ac->vote_list);
			mutex_unlock(&ac->vote_lock);
		} else
			AUD_LOG_ERR(AUD_CORE, "alloc vote info fail: session id(0x%x).", session_id);
	}

	mutex_lock(&ac->vote_lock);

	atomic_inc(&ac->vote_num);
	AUD_LOG_INFO(AUD_CORE, "session(0x%x) vote_num(%d)", session_id,
		atomic_read(&ac->vote_num));

	if (get_adsp_power_status() == false) {
		ret = adsp_poweron();
		if (ret < 0)
			AUD_LOG_ERR(AUD_CORE, "vote adsp power on fail");
	}

	mutex_unlock(&ac->vote_lock);

	return ret;
}
EXPORT_SYMBOL(xr_adsp_vote_register);

/************************************************************************
 * function: xr_adsp_vote_unregister
 * description: unregister adsp power vote.
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_adsp_vote_unregister(uint16_t session_id)
{
	int ret = 0;
	struct adsp_vote_info *voteInfo = NULL;
	struct acore_client *ac = xr_acore_get_acore_client();

	if (!ac) {
		AUD_LOG_ERR(AUD_CORE, "audio client is null");
		ret = -1;
		return ret;
	}

	if (atomic_read(&ac->ssr_flag))
		return ret;

	voteInfo = xr_adsp_vote_item_get(session_id);
	if (voteInfo != NULL) {
		if (!voteInfo->vote_flag) {
			ret = -1;
			AUD_LOG_INFO(AUD_CORE, "re-vote PD: session id(0x%x).", session_id);
			return ret;
		}

		voteInfo->vote_flag = 0;
		voteInfo->pd_vote_cnt++;
	} else {
		AUD_LOG_ERR(AUD_CORE, "vote PD unregister session(0x%x).", session_id);
		return ret;
	}

	if (voteInfo->pd_vote_cnt > voteInfo->pu_vote_cnt) {
		AUD_LOG_ERR(AUD_CORE, "session(0x%x) unvote more than vote, vote(0x%x), unvote(0x%x)",
			session_id, voteInfo->pu_vote_cnt, voteInfo->pd_vote_cnt);
		voteInfo->pu_vote_cnt = 0;
		voteInfo->pd_vote_cnt = 0;
		return 0;
	}

	mutex_lock(&ac->vote_lock);

	if (atomic_read(&ac->vote_num) > 0)
		atomic_dec(&ac->vote_num);
	AUD_LOG_INFO(AUD_CORE, "session(0x%x) vote_num(%d)", session_id,
		atomic_read(&ac->vote_num));

	if (!atomic_read(&ac->vote_num)) {
		ret = adsp_poweroff();
		if (ret < 0)
			AUD_LOG_ERR(AUD_CORE, "vote adsp power off fail");
	}

	mutex_unlock(&ac->vote_lock);

	ret = xr_adsp_vote_info_get();
	if (ret < 0)
		AUD_LOG_ERR(AUD_CORE, "get adsp vote info failed");

	return ret;
}
EXPORT_SYMBOL(xr_adsp_vote_unregister);

/************************************************************************
 * function: xr_adsp_vote_info_query
 * description: query adsp power vote info.
 * parameter:
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_adsp_vote_info_query(void)
{
	int ret = 0;
	struct adsp_vote_info *voteInfo = NULL;
	struct acore_client *ac = xr_acore_get_acore_client();

	AUD_LOG_INFO(AUD_CORE, "vote info query");

	if (!ac) {
		AUD_LOG_ERR(AUD_CORE, "audio client is null");
		ret = -1;
		return ret;
	}

	mutex_lock(&ac->vote_lock);

	list_for_each_entry(voteInfo, &ac->vote_list, vote_info_list) {
		if (voteInfo) {
			AUD_LOG_INFO(AUD_CORE, "session(0x%x), flag:%d, pu: cnt(%d), pd: cnt(%d)",
				voteInfo->sess_id, voteInfo->vote_flag,
				voteInfo->pu_vote_cnt, voteInfo->pd_vote_cnt);
		}
	}

	mutex_unlock(&ac->vote_lock);

	return ret;
}

/************************************************************************
 * function: xr_acore_voice_speech_on
 * description: set voice call speech on (off)
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_voice_speech_on_off(struct acore_stream *ac_strm, bool speech_status)
{
	return 0;
}

static int xr_acore_phone_stop_trigger(struct acore_stream *ac_strm)
{
	int ret;

	if ((ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_DL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_VOICE_CALL_UL) ||
		(ac_strm->adsp_sc_t == ADSP_SCENE_EPU_PLAY)) {
		ret = xr_acore_stream_trigger_stop(ac_strm);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "trigger stop failure");
		}
	} else {
		atomic_set(&ac_strm->stop_flag, 1);
		/* workaround for x-run */
		ret = xr_acore_stream_trigger_pause(ac_strm);
		if (ret < 0) {
			ret = -EINVAL;
			AUD_LOG_ERR(AUD_CORE, "trigger pause failure");
		} else {
			mdelay(1);
			ret = xr_acore_stream_trigger_flush(ac_strm);
			if (ret < 0) {
				ret = -EINVAL;
				AUD_LOG_DBG(AUD_CORE, "trigger flush failure");
			}
		}
	}

	return ret;
}

/************************************************************************
 * function: xr_acore_stream_trigger_stop_config
 * description: op stop trigger process
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_acore_stream_trigger_stop_config(struct acore_stream *ac_strm)
{
	int ret = EOK;

	ret = xr_acore_phone_stop_trigger(ac_strm);

	return ret;
}

/************************************************************************
 * function: xr_acore_adsp_panic_handle
 * description: adsp panic callback
 * parameter:
 *		sc_msg : aud msg form adsp
 * return:
 ************************************************************************/
void xr_acore_adsp_panic_handle(struct xring_aud_msg *sc_msg)
{
	struct dsp_assert_info *adsp_assert_info = NULL;

	if ((sc_msg->header.cmd_id != ADSP_DEBUG_CTRL) ||
		(sc_msg->header.func_id != ADSP_DEBUG_CTRL_DSP_PANIC)) {
		AUD_LOG_ERR(AUD_CORE, "current msg not adsp panic msg, cmd_id (%d), func_id (%d)",
			sc_msg->header.cmd_id, sc_msg->header.func_id);
		return;
	}

	adsp_assert_info = (struct dsp_assert_info *)&sc_msg->data[0];

	AUD_LOG_ERR(AUD_CORE, "core_id:         [0x%x]", adsp_assert_info->header.core_id);
	AUD_LOG_ERR(AUD_CORE, "exccause:        [0x%x]", adsp_assert_info->header.exccause);
	AUD_LOG_ERR(AUD_CORE, "excvaddr:        [0x%x]", adsp_assert_info->header.excvaddr);
	AUD_LOG_ERR(AUD_CORE, "excpc:           [0x%x]", adsp_assert_info->header.excpc);
	AUD_LOG_ERR(AUD_CORE, "tcb_name:        [%s]", adsp_assert_info->header.tcb_name);
	AUD_LOG_ERR(AUD_CORE, "scene_flag:      [0x%x]", adsp_assert_info->header.scene_flag);
	AUD_LOG_ERR(AUD_CORE, "stackoverflow:   [0x%x]", adsp_assert_info->header.stackoverflow);
	AUD_LOG_ERR(AUD_CORE, "deadlock:        [0x%x]", adsp_assert_info->header.deadlock);
	AUD_LOG_ERR(AUD_CORE, "heap:            [0x%x]", adsp_assert_info->header.heap);
	AUD_LOG_ERR(AUD_CORE, "int_enable:      [0x%llx]", adsp_assert_info->header.int_enable);
	AUD_LOG_ERR(AUD_CORE, "int_stauts:      [0x%llx]", adsp_assert_info->header.int_stauts);
	AUD_LOG_ERR(AUD_CORE, "enter_int_flag:  [0x%x]", adsp_assert_info->header.enter_int_flag);
	AUD_LOG_ERR(AUD_CORE, "which_int:       [0x%x]", adsp_assert_info->header.which_int);
	AUD_LOG_ERR(AUD_CORE, "int_storm:       [0x%x]", adsp_assert_info->header.int_storm);
	AUD_LOG_ERR(AUD_CORE, "freq_index:      [0x%x]", adsp_assert_info->header.freq_index);
	AUD_LOG_ERR(AUD_CORE, "dsp_flow:        [0x%x]", adsp_assert_info->header.dsp_flow);
	AUD_LOG_ERR(AUD_CORE, "ipc_rec:         [0x%x]", adsp_assert_info->header.ipc_rec);
	AUD_LOG_ERR(AUD_CORE, "ipc_send:        [0x%x]", adsp_assert_info->header.ipc_send);
	AUD_LOG_ERR(AUD_CORE, "ipc_ack:         [0x%x]", adsp_assert_info->header.ipc_ack);

#if IS_ENABLED(CONFIG_MIEV)
	xr_acore_adsp_panic_mievent_report(adsp_assert_info);
#endif

	adsp_reset(adsp_assert_info->header.core_id, adsp_assert_info->header.exccause);
}

int xr_acore_ctrl_info_set(unsigned long arg)
{
	void __user *argp = (void __user *)arg;
	uint32_t size;
	struct config_info_data cfg_data;
	int ret = 0;

	if (IS_ERR_OR_NULL(argp)) {
		AUD_LOG_ERR(AUD_COMM, "invalid ptr %lx.", arg);
		return -EINVAL;
	}

	if (copy_from_user(&size, argp, sizeof(size))) {
		AUD_LOG_ERR(AUD_COMM, "copy size value from user fail.");
		return -EINVAL;
	}

	if (size > sizeof(struct config_info_data)) {
		AUD_LOG_ERR(AUD_COMM, "invalid size %d.", size);
		return -EINVAL;
	}

	if (copy_from_user((void *)&cfg_data, argp, size)) {
		AUD_LOG_ERR(AUD_COMM, "copy data from user fail.");
		return -EINVAL;
	}

	switch (cfg_data.cmd) {
	case CFG_STRM_CH_MAP:
		ret = xr_acore_chan_map_info_cfg((struct channel_map_config *)&cfg_data.data[0]);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "config channel map info fail.");
		break;
	case CFG_TOPO_MAP:
		ret = xr_scene_topo_map_config((struct scene_topo_map *)&cfg_data.data[0]);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "config topo map info fail.");
		break;
	default:
		ret = 0;
		AUD_LOG_ERR(AUD_COMM, "cmd %d unsupport.", cfg_data.cmd);
		break;
	}

	return ret;
}
