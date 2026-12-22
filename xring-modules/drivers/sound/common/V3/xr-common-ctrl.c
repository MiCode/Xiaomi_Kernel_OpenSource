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
#include <linux/platform_device.h>
#include <linux/bitops.h>
#include <linux/mutex.h>
#include <linux/of_device.h>
#include <linux/slab.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>
#include <sound/hwdep.h>
#include <sound/pcm_params.h>
#include <sound/info.h>

#include "audio-trace.h"

#include "xr-common-ctrl.h"
#include "xr-audio-log.h"
#include "xr-audio-pinctrl.h"
#include "xr-acore.h"
#include "xr-audio-usb.h"
#include "adsp_boot_driver.h"

#define DIRECT_PLAY_SESSION 0xb
#define DP_IN_SCENE_DELAY 0
#define DP_IN_SCENE_DELAY_MAX 30

enum factory_mode {
	FACTORY_MODE_OFF,
	FACTORY_MODE_ON,
	FACTORY_MODE_MAX,
};

/********************** static parameter define begin ********************/
static int loopback_type_val = LP_TYPE_PCM;
static int audif_fmtbit_val = PCM_FMTBIT_16;
static int audio_tdm_fmtchs_val = PCM_FMTCHS_4;
static int audif_fmtchs_val = PCM_FMTCHS_2;
static int voice_type_val = VOICE_TYPE_NORMAL;
static int codec_type_val = PORT_DAI_CODEC_TYPE_NORMAL;
static int g_i2s5_func = PIN_INIT;
static int g_voice_port_func = PIN_INIT;
static int g_hfp_port_func = PIN_INIT;
static int audio_factory_mode = FACTORY_MODE_OFF;
static int dp_in_delay_time = DP_IN_SCENE_DELAY;
static int g_dpin_port_func = PIN_INIT;

static struct bt_codec_config g_bt_config;
static struct bt_codec_config g_lc3_config;
/*for ec config*/
static int xr_ec_ref_ch = 2;
static int xr_ec_ref_bit_format = 1;
static int xr_ec_ref_sampling_rate = 2;
static int xr_ec_type;
static int adsp_reset_done;
static int direct_play_volume;
static int adsp_temp;
static int g_device_type;
/* for epu port */
static int g_epu_port;
/* for pdm port type */
static int pdm_type = PDM0;
static int mic_mute_val;
/********************** static parameter define end **********************/

int xr_loopback_type_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "loopback type = %d", loopback_type_val);
	return loopback_type_val;
}
EXPORT_SYMBOL(xr_loopback_type_query);

static int xr_loopback_type_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = loopback_type_val;

	return 0;
}

static int xr_loopback_type_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if (ucontrol->value.integer.value[0] < LP_TYPE_MAX)
		loopback_type_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "loopback type value invalid");

	AUD_LOG_INFO(AUD_COMM, "current loopback type = %d", loopback_type_val);

	return 1;
}

int xr_audif_fmtchs_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "fmtchs value = %d", audif_fmtchs_val);
	return audif_fmtchs_val;
}
EXPORT_SYMBOL(xr_audif_fmtchs_query);

static int xr_audif_fmtchs_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = audif_fmtchs_val;

	return 0;
}

static int xr_audif_fmtchs_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if ((ucontrol->value.integer.value[0] == PCM_FMTCHS_2) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_4) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_6) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_8))
		audif_fmtchs_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "audif chs value invalid");

	AUD_LOG_INFO(AUD_COMM, "current audif chs value = %d", audif_fmtchs_val);

	return 1;
}


int xr_audif_fmtbit_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "fmtbit value = %d", audif_fmtbit_val);
	return audif_fmtbit_val;
}
EXPORT_SYMBOL(xr_audif_fmtbit_query);

static int xr_audif_fmtbit_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = audif_fmtbit_val;

	return 0;
}

static int xr_audif_fmtbit_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if ((ucontrol->value.integer.value[0] == PCM_FMTBIT_16) ||
		(ucontrol->value.integer.value[0] == PCM_FMTBIT_24) ||
		(ucontrol->value.integer.value[0] == PCM_FMTBIT_32))
		audif_fmtbit_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "audif bit value invalid");

	AUD_LOG_INFO(AUD_COMM, "current audif bit value = %d", audif_fmtbit_val);

	return 1;
}

int xr_audio_tdm_fmtchs_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "fmtchs value = %d", audio_tdm_fmtchs_val);
	return audio_tdm_fmtchs_val;
}
EXPORT_SYMBOL(xr_audio_tdm_fmtchs_query);

static int xr_audio_tdm_fmtchs_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = audio_tdm_fmtchs_val;

	return 0;
}

static int xr_audio_tdm_fmtchs_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if ((ucontrol->value.integer.value[0] == PCM_FMTCHS_2) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_4) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_6) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_8) ||
		(ucontrol->value.integer.value[0] == PCM_FMTCHS_16))
		audio_tdm_fmtchs_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "tdm chs value invalid");

	AUD_LOG_INFO(AUD_COMM, "current tdm chs value = %d", audio_tdm_fmtchs_val);

	return 1;
}

int xr_codec_type_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "codec type = %d", codec_type_val);
	return codec_type_val;
}
EXPORT_SYMBOL(xr_codec_type_query);

static int xr_codec_type_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = codec_type_val;
	return 0;
}

static int xr_codec_type_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if (ucontrol->value.integer.value[0] < PORT_DAI_CODEC_TYPE_MAX)
		codec_type_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "codec type value invalid");

	AUD_LOG_INFO(AUD_COMM, "current codec type = %d", codec_type_val);

	return 1;
}

int xr_voice_type_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "voice type = %d", voice_type_val);
	return voice_type_val;
}
EXPORT_SYMBOL(xr_voice_type_query);

static int xr_voice_type_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = voice_type_val;
	return 0;
}

static int xr_voice_type_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if (ucontrol->value.integer.value[0] < VOICE_TYPE_MAX)
		voice_type_val = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "voice type value invalid");

	AUD_LOG_INFO(AUD_COMM, "current voice type = %d", voice_type_val);

	return 1;
}

int xr_i2s5_func_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "i2s5 func = %d", voice_type_val);
	return g_i2s5_func;
}
EXPORT_SYMBOL(xr_i2s5_func_query);

static int xr_i2s5_func_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_i2s5_func;

	return 0;
}

static int xr_i2s5_func_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int action;

	if (ucontrol->value.integer.value[0] < PIN_STATE_MAX)
		g_i2s5_func = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "i2s5 func invalid");

	AUD_LOG_INFO(AUD_COMM, "i2s5 func = %d", g_i2s5_func);
	if (g_i2s5_func == PIN_DEFAULT)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	ret = xr_audio_pinctrl_switch_state(I2S5_FUNC, action);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "pinctrl switch state failed");

	return 1;
}

int xr_voice_port_func_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "voice_port func = %d", voice_type_val);
	return g_voice_port_func;
}
EXPORT_SYMBOL(xr_voice_port_func_query);

static int xr_voice_port_func_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_voice_port_func;

	return 0;
}

static int xr_voice_port_func_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int action;
	u8 func_t;

	if (ucontrol->value.integer.value[0] < PIN_STATE_MAX)
		g_voice_port_func = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "voice_port func invalid");

	if (g_voice_port_func == PIN_DEFAULT)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	func_t = aud_epu_dev_port_func_get(EPU_MODEM_T);
	if (func_t > EPU_DEV_T_MAX) {
		AUD_LOG_ERR(AUD_COMM, "false func type");
		return -1;
	}

	AUD_LOG_INFO(AUD_COMM, "func: %d, action: %d", func_t, action);
	ret = xr_audio_pinctrl_switch_state(func_t, action);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "pinctrl switch state failed");

	return 1;
}

static int xr_hfp_port_func_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_hfp_port_func;

	return 0;
}

static int xr_hfp_port_func_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int action;
	u8 func_t;

	if (ucontrol->value.integer.value[0] < PIN_STATE_MAX)
		g_hfp_port_func = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "hfp port func invalid");

	if (g_hfp_port_func == PIN_DEFAULT)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	func_t = aud_epu_dev_port_func_get(EPU_HFP_PHONE_T);

	if (func_t > EPU_DEV_T_MAX) {
		AUD_LOG_ERR(AUD_COMM, "false func type");
		return -1;
	}

	AUD_LOG_INFO(AUD_COMM, "func: %d, action: %d", func_t, action);

	ret = xr_audio_pinctrl_switch_state(func_t, action);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "pinctrl switch state failed");

	return 1;
}

static int xr_audio_factory_mode_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = audio_factory_mode;

	AUD_LOG_INFO(AUD_COMM, "audio_factory_mode:%d", audio_factory_mode);

	return 0;
}

static int xr_audio_factory_mode_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if (ucontrol->value.integer.value[0] < FACTORY_MODE_MAX)
		audio_factory_mode = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "audio_factory_mode invalid");

	AUD_LOG_INFO(AUD_COMM, "audio_factory_mode = %d", audio_factory_mode);

	return 1;
}

int xr_bt_config_query(struct bt_codec_config *bt_config)
{
	memcpy(bt_config, &g_bt_config, sizeof(struct bt_codec_config));

	AUD_LOG_DBG(AUD_COMM, "bt_codec_format %d", bt_config->port_info.codec_type);

	return 0;
}
EXPORT_SYMBOL(xr_bt_config_query);

static int bt_codec_cfg_info(struct snd_kcontrol *kcontrol,
					struct snd_ctl_elem_info *uinfo)
{
	uinfo->type = SNDRV_CTL_ELEM_TYPE_BYTES;
	uinfo->count = sizeof(struct bt_codec_config);

	return 0;
}

static int bt_codec_cfg_get(struct snd_kcontrol *kcontrol,
				      struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int format_size = sizeof(struct bt_codec_port_info);

	memcpy(ucontrol->value.bytes.data, &g_bt_config.port_info, format_size);

	switch (g_bt_config.port_info.codec_type) {
	case CODEC_NONE:
		AUD_LOG_DBG(AUD_COMM, "pcm config: rate %d, chs %d, bits %d",
			g_bt_config.port_info.sample_rate,
			g_bt_config.port_info.channels,
			g_bt_config.port_info.bit_width);
		break;

	case CODEC_SBC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_bt_config.data,
			sizeof(struct sbc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: chs %d, blks %d, subbands %d",
			g_bt_config.data.sbc_config.channel_mode,
			g_bt_config.data.sbc_config.blocks,
			g_bt_config.data.sbc_config.subbands);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: method %d, min_bitpool %d, max_bitpool %d",
			g_bt_config.data.sbc_config.alloc_method,
			g_bt_config.data.sbc_config.min_bitpool,
			g_bt_config.data.sbc_config.max_bitpool);
		break;

	case CODEC_AAC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_bt_config.data,
			sizeof(struct aac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "aac config: profile %d, vbr %d",
			g_bt_config.data.aac_config.profile,
			g_bt_config.data.aac_config.vbr);
		break;

	case CODEC_LC3:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_bt_config.data,
			sizeof(struct lc3_codec_info));
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: hci_handle %d, octets_per_frame %d",
			g_bt_config.data.lc3_config.hci_handle,
			g_bt_config.data.lc3_config.octets_per_frame);
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: frame_dus %d, channel_mode %d, bips %d",
			g_bt_config.data.lc3_config.frame_dus,
			g_bt_config.data.lc3_config.channel_mode,
			g_bt_config.data.lc3_config.bips);
		break;

	case CODEC_LDAC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_bt_config.data,
			sizeof(struct ldac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: hci_handle %d, l2cap_cid %d",
			g_bt_config.data.ldac_config.hci_handle,
			g_bt_config.data.ldac_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: a2dp_mtu %d, a2dp_bitrate 0x%x, qualityIndex %d",
			g_bt_config.data.ldac_config.a2dp_mtu,
			g_bt_config.data.ldac_config.a2dp_bitrate,
			g_bt_config.data.ldac_config.qualityIndex);
		break;
	case CODEC_LHDCV3:
	case CODEC_LHDCV5:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_bt_config.data,
			sizeof(struct lhdc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: hci_handle %d, l2cap_cid %d",
			g_bt_config.data.lhdc_config.hci_handle,
			g_bt_config.data.lhdc_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: a2dp_mtu %d, a2dp_bitrate %d, version %d",
			g_bt_config.data.lhdc_config.a2dp_mtu,
			g_bt_config.data.lhdc_config.a2dp_bitrate,
			g_bt_config.data.lhdc_config.version);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: quality_target_index %d, quality_max_index %d, quality_min_index %d",
			g_bt_config.data.lhdc_config.quality_target_index,
			g_bt_config.data.lhdc_config.quality_max_index,
			g_bt_config.data.lhdc_config.quality_min_index);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: frame_duration %d, data_interval %d, codec_specific1 %d, codec_specific2 %d",
			g_bt_config.data.lhdc_config.frame_duration,
			g_bt_config.data.lhdc_config.data_interval,
			g_bt_config.data.lhdc_config.codec_specific1,
			g_bt_config.data.lhdc_config.codec_specific2);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: metadata( %d, %d, %d, %d, %d, %d, %d, %d)",
			g_bt_config.data.lhdc_config.meta_data[0], g_bt_config.data.lhdc_config.meta_data[1],
			g_bt_config.data.lhdc_config.meta_data[2], g_bt_config.data.lhdc_config.meta_data[3],
			g_bt_config.data.lhdc_config.meta_data[4], g_bt_config.data.lhdc_config.meta_data[5],
			g_bt_config.data.lhdc_config.meta_data[6], g_bt_config.data.lhdc_config.meta_data[7]);
		break;

	default:
		AUD_LOG_DBG(AUD_SOC, "Ignore enc config for unknown format = %d",
			g_bt_config.port_info.codec_type);
		break;
	}

	return ret;
}

static int bt_codec_cfg_put(struct snd_kcontrol *kcontrol,
				      struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int format_size = sizeof(struct bt_codec_port_info);

	memset(&g_bt_config, 0x0, sizeof(struct bt_codec_config));
	memcpy(&g_bt_config.port_info, ucontrol->value.bytes.data, format_size);
	AUD_LOG_DBG(AUD_SOC, "Received encoder config for %d format",
		g_bt_config.port_info.codec_type);

	switch (g_bt_config.port_info.codec_type) {
	case CODEC_NONE:
		AUD_LOG_DBG(AUD_COMM, "pcm cfg: rate %d, chs %d, bits %d",
			g_bt_config.port_info.sample_rate,
			g_bt_config.port_info.channels,
			g_bt_config.port_info.bit_width);
		break;

	case CODEC_SBC:
		memcpy(&g_bt_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct sbc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: ch_mode %d, blks %d, subbands %d",
			g_bt_config.data.sbc_config.channel_mode,
			g_bt_config.data.sbc_config.blocks,
			g_bt_config.data.sbc_config.subbands);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: method %d, min_bitpool %d, max_bitpool %d",
			g_bt_config.data.sbc_config.alloc_method,
			g_bt_config.data.sbc_config.min_bitpool,
			g_bt_config.data.sbc_config.max_bitpool);
		break;

	case CODEC_AAC:
		memcpy(&g_bt_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct aac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "aac config: profile %d, vbr %d",
			g_bt_config.data.aac_config.profile,
			g_bt_config.data.aac_config.vbr);
		break;

	case CODEC_LC3:
		memcpy(&g_bt_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct lc3_codec_info));
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: hci_handle %d, octets_per_frame %d",
			g_bt_config.data.lc3_config.hci_handle,
			g_bt_config.data.lc3_config.octets_per_frame);
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: frame_dus %d, channel_mode %d, bips %d",
			g_bt_config.data.lc3_config.frame_dus,
			g_bt_config.data.lc3_config.channel_mode,
			g_bt_config.data.lc3_config.bips);
		break;

	case CODEC_LDAC:
		memcpy(&g_bt_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct ldac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: hci_handle %d, l2cap_cid %d",
			g_bt_config.data.ldac_config.hci_handle,
			g_bt_config.data.ldac_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: a2dp_mtu %d, a2dp_bitrate 0x%x, qualityIndex %d",
			g_bt_config.data.ldac_config.a2dp_mtu,
			g_bt_config.data.ldac_config.a2dp_bitrate,
			g_bt_config.data.ldac_config.qualityIndex);
		break;
	case CODEC_LHDCV3:
	case CODEC_LHDCV5:
		memcpy(&g_bt_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct lhdc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: hci_handle %d, l2cap_cid %d",
			g_bt_config.data.lhdc_config.hci_handle,
			g_bt_config.data.lhdc_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: a2dp_mtu %d, a2dp_bitrate %d, version %d",
			g_bt_config.data.lhdc_config.a2dp_mtu,
			g_bt_config.data.lhdc_config.a2dp_bitrate,
			g_bt_config.data.lhdc_config.version);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: quality_target_index %d, quality_max_index %d, quality_min_index %d",
			g_bt_config.data.lhdc_config.quality_target_index,
			g_bt_config.data.lhdc_config.quality_max_index,
			g_bt_config.data.lhdc_config.quality_min_index);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: frame_duration %d, data_interval %d, codec_specific1 %d, codec_specific2 %d",
			g_bt_config.data.lhdc_config.frame_duration,
			g_bt_config.data.lhdc_config.data_interval,
			g_bt_config.data.lhdc_config.codec_specific1,
			g_bt_config.data.lhdc_config.codec_specific2);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: metadata( %d, %d, %d, %d, %d, %d, %d, %d)",
			g_bt_config.data.lhdc_config.meta_data[0], g_bt_config.data.lhdc_config.meta_data[1],
			g_bt_config.data.lhdc_config.meta_data[2], g_bt_config.data.lhdc_config.meta_data[3],
			g_bt_config.data.lhdc_config.meta_data[4], g_bt_config.data.lhdc_config.meta_data[5],
			g_bt_config.data.lhdc_config.meta_data[6], g_bt_config.data.lhdc_config.meta_data[7]);
		break;

	default:
		AUD_LOG_DBG(AUD_SOC, "Ignore enc config for unknown format = %d",
			g_bt_config.port_info.codec_type);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static int lc3_cfg_info(struct snd_kcontrol *kcontrol,
					struct snd_ctl_elem_info *uinfo)
{
	uinfo->type = SNDRV_CTL_ELEM_TYPE_BYTES;
	uinfo->count = sizeof(struct bt_codec_config);

	return 0;
}

static int lc3_cfg_get(struct snd_kcontrol *kcontrol,
				      struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int format_size = sizeof(struct bt_codec_port_info);

	memcpy(ucontrol->value.bytes.data, &g_lc3_config.port_info, format_size);

	switch (g_lc3_config.port_info.codec_type) {
	case CODEC_SBC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_lc3_config.data,
			sizeof(struct sbc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: hci_handle %d, l2cap_cid %d, a2dp_mtu %d, a2dp_bitrate %d",
			g_lc3_config.data.sbc_config.hci_handle,
			g_lc3_config.data.sbc_config.l2cap_cid,
			g_lc3_config.data.sbc_config.a2dp_mtu,
			g_lc3_config.data.sbc_config.a2dp_bitrate);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: ch_mode %d, blks %d, subbands %d, method %d",
			g_lc3_config.data.sbc_config.channel_mode,
			g_lc3_config.data.sbc_config.blocks,
			g_lc3_config.data.sbc_config.subbands,
			g_lc3_config.data.sbc_config.alloc_method);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: min_bitpool %d, max_bitpool %d",
			g_lc3_config.data.sbc_config.min_bitpool,
			g_lc3_config.data.sbc_config.max_bitpool);
		break;

	case CODEC_AAC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_lc3_config.data,
			sizeof(struct aac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "aac cfg: hci_handle %d, l2cap_cid %d, a2dp_mtu %d, a2dp_bitrate %d",
			g_lc3_config.data.aac_config.hci_handle,
			g_lc3_config.data.aac_config.l2cap_cid,
			g_lc3_config.data.aac_config.a2dp_mtu,
			g_lc3_config.data.aac_config.a2dp_bitrate);
		AUD_LOG_DBG(AUD_COMM, "aac cfg: profile %d, vbr %d",
			g_lc3_config.data.aac_config.profile,
			g_lc3_config.data.aac_config.vbr);
		break;

	case CODEC_LC3:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_lc3_config.data,
			sizeof(struct lc3_codec_info));
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: hci_handle %d, octets_per_frame %d",
			g_lc3_config.data.lc3_config.hci_handle,
			g_lc3_config.data.lc3_config.octets_per_frame);
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: frame_dus %d, channel_mode %d, bips %d",
			g_lc3_config.data.lc3_config.frame_dus,
			g_lc3_config.data.lc3_config.channel_mode,
			g_lc3_config.data.lc3_config.bips);
		break;

	case CODEC_LDAC:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_lc3_config.data,
			sizeof(struct ldac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: hci_handle %d, l2cap_cid %d",
			g_lc3_config.data.ldac_config.hci_handle,
			g_lc3_config.data.ldac_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: a2dp_mtu %d, a2dp_bitrate 0x%x, qualityIndex %d",
			g_lc3_config.data.ldac_config.a2dp_mtu,
			g_lc3_config.data.ldac_config.a2dp_bitrate,
			g_lc3_config.data.ldac_config.qualityIndex);
		break;

	case CODEC_LHDCV3:
	case CODEC_LHDCV5:
		memcpy(ucontrol->value.bytes.data + format_size,
			&g_lc3_config.data,
			sizeof(struct lhdc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: hci_handle %d, l2cap_cid %d",
			g_lc3_config.data.lhdc_config.hci_handle,
			g_lc3_config.data.lhdc_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: a2dp_mtu %d, a2dp_bitrate %d, version %d",
			g_lc3_config.data.lhdc_config.a2dp_mtu,
			g_lc3_config.data.lhdc_config.a2dp_bitrate,
			g_lc3_config.data.lhdc_config.version);
		break;

	default:
		AUD_LOG_DBG(AUD_SOC, "Ignore get for unknown format = %d",
			g_lc3_config.port_info.codec_type);
		break;
	}

	return ret;
}

static int lc3_cfg_put(struct snd_kcontrol *kcontrol,
				      struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int format_size = sizeof(struct bt_codec_port_info);

	memset(&g_lc3_config, 0x0, sizeof(struct bt_codec_config));
	memcpy(&g_lc3_config.port_info, ucontrol->value.bytes.data, format_size);
	AUD_LOG_DBG(AUD_SOC, "Received codec config for %d format",
		g_lc3_config.port_info.codec_type);

	switch (g_lc3_config.port_info.codec_type) {
	case CODEC_SBC:
		memcpy(&g_lc3_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct sbc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: hci_handle %d, l2cap_cid %d, a2dp_mtu %d, a2dp_bitrate %d",
			g_lc3_config.data.sbc_config.hci_handle,
			g_lc3_config.data.sbc_config.l2cap_cid,
			g_lc3_config.data.sbc_config.a2dp_mtu,
			g_lc3_config.data.sbc_config.a2dp_bitrate);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: ch_mode %d, blks %d, subbands %d, method %d",
			g_lc3_config.data.sbc_config.channel_mode,
			g_lc3_config.data.sbc_config.blocks,
			g_lc3_config.data.sbc_config.subbands,
			g_lc3_config.data.sbc_config.alloc_method);
		AUD_LOG_DBG(AUD_COMM, "sbc cfg: min_bitpool %d, max_bitpool %d",
			g_lc3_config.data.sbc_config.min_bitpool,
			g_lc3_config.data.sbc_config.max_bitpool);
		break;

	case CODEC_AAC:
		memcpy(&g_lc3_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct aac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "aac cfg: hci_handle %d, l2cap_cid %d, a2dp_mtu %d, a2dp_bitrate %d",
			g_lc3_config.data.aac_config.hci_handle,
			g_lc3_config.data.aac_config.l2cap_cid,
			g_lc3_config.data.aac_config.a2dp_mtu,
			g_lc3_config.data.aac_config.a2dp_bitrate);
		AUD_LOG_DBG(AUD_COMM, "aac cfg: profile %d, vbr %d",
			g_lc3_config.data.aac_config.profile,
			g_lc3_config.data.aac_config.vbr);
		break;

	case CODEC_LC3:
		memcpy(&g_lc3_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct lc3_codec_info));
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: hci_handle %d, octets_per_frame %d",
			g_lc3_config.data.lc3_config.hci_handle,
			g_lc3_config.data.lc3_config.octets_per_frame);
		AUD_LOG_DBG(AUD_COMM, "lc3 cfg: frame_dus %d, channel_mode %d, bips %d",
			g_lc3_config.data.lc3_config.frame_dus,
			g_lc3_config.data.lc3_config.channel_mode,
			g_lc3_config.data.lc3_config.bips);
		break;

	case CODEC_LDAC:
		memcpy(&g_lc3_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct ldac_enc_info));
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: hci_handle %d, l2cap_cid %d",
			g_lc3_config.data.ldac_config.hci_handle,
			g_lc3_config.data.ldac_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "ldac cfg: a2dp_mtu %d, a2dp_bitrate 0x%x, qualityIndex %d",
			g_lc3_config.data.ldac_config.a2dp_mtu,
			g_lc3_config.data.ldac_config.a2dp_bitrate,
			g_lc3_config.data.ldac_config.qualityIndex);
		break;

	case CODEC_LHDCV3:
	case CODEC_LHDCV5:
		memcpy(&g_lc3_config.data,
			ucontrol->value.bytes.data + format_size,
			sizeof(struct lhdc_enc_info));
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: hci_handle %d, l2cap_cid %d",
			g_lc3_config.data.lhdc_config.hci_handle,
			g_lc3_config.data.lhdc_config.l2cap_cid);
		AUD_LOG_DBG(AUD_COMM, "lhdc cfg: a2dp_mtu %d, a2dp_bitrate %d, version %d",
			g_lc3_config.data.lhdc_config.a2dp_mtu,
			g_lc3_config.data.lhdc_config.a2dp_bitrate,
			g_lc3_config.data.lhdc_config.version);
		break;

	default:
		AUD_LOG_ERR(AUD_COMM, "Ignore config for unknown format = %d",
			g_lc3_config.port_info.codec_type);
		ret = -EINVAL;
		return ret;
	}

	ret = xr_acore_set_lc3_cfg(&g_lc3_config);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send codec cfg failure.");

	return ret;
}

int xr_ec_ref_ch_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "ec ref channel = %d", xr_ec_ref_ch);
	return xr_ec_ref_ch;
}
EXPORT_SYMBOL(xr_ec_ref_ch_query);

int xr_ec_ref_bit_format_query(void)
{
	int bit_fmt = 0;

	switch (xr_ec_ref_bit_format) {
	case 0:
		bit_fmt = 0;
		break;
	case 1:
		bit_fmt = 16;
		break;
	case 2:
		bit_fmt = 24;
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport bit format");
		break;
	}
	AUD_LOG_DBG(AUD_COMM, "ec ref bit format = %d", bit_fmt);
	return bit_fmt;
}
EXPORT_SYMBOL(xr_ec_ref_bit_format_query);

int xr_ec_ref_sample_rate_query(void)
{
	int samp_rate = 0;

	switch (xr_ec_ref_sampling_rate) {
	case 0:
		samp_rate = 0;
		break;
	case 1:
		samp_rate = 8000;
		break;
	case 2:
		samp_rate = 16000;
		break;
	case 3:
		samp_rate = 24000;
		break;
	case 4:
		samp_rate = 32000;
		break;
	case 5:
		samp_rate = 44100;
		break;
	case 6:
		samp_rate = 48000;
		break;
	case 7:
		samp_rate = 96000;
		break;
	case 8:
		samp_rate = 192000;
		break;
	case 9:
		samp_rate = 384000;
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport sample rate");
		break;
	}
	AUD_LOG_DBG(AUD_COMM, "ec ref samplate rate = %d", samp_rate);
	return samp_rate;
}
EXPORT_SYMBOL(xr_ec_ref_sample_rate_query);

int xr_ec_ref_type_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "ec ref type = %d", xr_ec_type);

	return xr_ec_type;
}
EXPORT_SYMBOL(xr_ec_ref_type_query);

int xr_ec_type_from_val(int ec_val)
{
	int ec_type = 0;

	switch (ec_val) {
	case 0:
		ec_type = FROM_EC_NONE;
		break;
	case 1:
		ec_type = FROM_IIS_RX;
		break;
	case 2:
		ec_type = FROM_AUDIF_ADC;
		break;
	case 3:
		ec_type = FROM_DSP;
		break;
	case 4:
		ec_type = FROM_DSP_IIS_TX;
		break;
	case 5:
		ec_type = FROM_DSP_AUDIF_DAC;
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "unsupport ec type");
		break;
	}
	return ec_type;
}
EXPORT_SYMBOL(xr_ec_type_from_val);

static int xr_ec_ref_ch_get(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = xr_ec_ref_ch;
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_ch = %ld\n",
		ucontrol->value.integer.value[0]);
	return 0;
}

static int xr_ec_ref_ch_put(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	xr_ec_ref_ch = ucontrol->value.integer.value[0];
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_ch = %d\n", xr_ec_ref_ch);
	return 0;
}

static int xr_ec_ref_bit_format_get(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = xr_ec_ref_bit_format;
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_bit_format = %ld\n",
		ucontrol->value.integer.value[0]);
	return 0;
}

static int xr_ec_ref_bit_format_put(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	xr_ec_ref_bit_format = ucontrol->value.integer.value[0];
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_bit_format = %d\n", xr_ec_ref_bit_format);
	return 0;
}

static int xr_ec_ref_rate_get(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = xr_ec_ref_sampling_rate;
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_sampling_rate = %ld\n",
		ucontrol->value.integer.value[0]);
	return 0;
}

static int xr_ec_ref_rate_put(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	xr_ec_ref_sampling_rate = ucontrol->value.integer.value[0];
	AUD_LOG_DBG(AUD_COMM, "xr_ec_ref_sampling_rate = %d\n", xr_ec_ref_sampling_rate);
	return 0;
}

static int xr_ec_type_get(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = xr_ec_type;
	AUD_LOG_DBG(AUD_COMM, "xr_ec_type = %ld\n",
		ucontrol->value.integer.value[0]);
	return 0;
}

static int xr_ec_type_put(struct snd_kcontrol *kcontrol,
			       struct snd_ctl_elem_value *ucontrol)
{
	xr_ec_type = ucontrol->value.integer.value[0];
	AUD_LOG_DBG(AUD_COMM, "xr_ec_type = %d\n", xr_ec_type);
	return 0;
}

int xr_adsp_reset_done_query(void)
{
	return adsp_reset_done;
}

void xr_adsp_reset_done_set(int adsp_fixed)
{
	adsp_reset_done = adsp_fixed;
	AUD_LOG_INFO(AUD_COMM, "adsp_reset_done = %d", adsp_reset_done);
}

static int xr_adsp_reset_done_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = adsp_reset_done;

	return 0;
}

static int xr_adsp_reset_done_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	adsp_reset_done = ucontrol->value.integer.value[0];

	AUD_LOG_INFO(AUD_COMM, "adsp_reset_done = %d", adsp_reset_done);
	return 1;
}

static int xr_directpl_volume_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = direct_play_volume;

	return 0;
}

static int xr_directpl_volume_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int volume_index = 0;

	volume_index = ucontrol->value.integer.value[0];
	ret = xr_acore_set_vol(DIRECT_PLAY_SESSION, volume_index);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "set offload play vol failed");
	else
		direct_play_volume = volume_index;

	AUD_LOG_INFO(AUD_COMM, "current direct play volume = %d", direct_play_volume);
	return 1;
}

/************************************************************************
 * function: xr_adsp_temp_get
 * description: adsp low temperature ctrl get func
 * parameter:
 * return:
 ************************************************************************/

static int xr_adsp_temp_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = adsp_temp;

	return 0;
}

/************************************************************************
 * function: xr_adsp_temp_put
 * description: adsp low temperature ctrl put func
 * parameter:
 * return:
 ************************************************************************/

static int xr_adsp_temp_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int temp = 0;

	temp = ucontrol->value.integer.value[0];
	if (temp == 0 || temp == 1) {
		adsp_temp = temp;
		xr_acore_set_dsp_temp(temp);
	} else {
		AUD_LOG_ERR(AUD_COMM, "dsp temperature value invalid %d", adsp_temp);
	}
	AUD_LOG_INFO(AUD_COMM, "current dsp temperature = %d", adsp_temp);
	return 1;
}

void xr_device_type_set(int device_type)
{
	g_device_type = device_type;
	AUD_LOG_INFO(AUD_COMM, "g_device_type = %d", g_device_type);
}

static int xr_device_type_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_device_type;

	return 0;
}

static int xr_device_type_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	return 1;
}

int xr_epu_port_query(void)
{
	AUD_LOG_INFO(AUD_COMM, "epu port:%d", g_epu_port);
	return g_epu_port;
}

static int xr_epu_port_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_epu_port;

	return 0;
}

static int xr_epu_port_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	g_epu_port = ucontrol->value.integer.value[0];

	AUD_LOG_INFO(AUD_COMM, "epu port:%d", g_epu_port);
	return 1;
}

static const char * const ec_ref_ch_text[] = {"Zero", "One", "Two", "Three",
	"Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Eleven",
	"Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen"};

static const char * const ec_ref_bit_format_text[] = {"0", "S16_LE", "S24_LE"};

static const char * const ec_ref_rate_text[] = {"0", "8000", "16000",
	"24000", "32000", "44100", "48000", "96000", "192000", "384000"};

static const char * const ec_ref_type_text[] = {"FROM_EC_NONE", "FROM_IIS_RX",
	"FROM_AUDIF_ADC", "FROM_DSP", "FROM_DSP_IIS_TX", "FROM_DSP_AUDIF_DAC"};

static const struct soc_enum xr_route_ec_ref_params_enum[] = {
	SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(ec_ref_ch_text), ec_ref_ch_text),
	SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(ec_ref_bit_format_text),
				ec_ref_bit_format_text),
	SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(ec_ref_rate_text), ec_ref_rate_text),
	SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(ec_ref_type_text), ec_ref_type_text),
};

static int xr_ausb_quirk_info(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_info *uinfo)
{
	uinfo->type = SNDRV_CTL_ELEM_TYPE_INTEGER;
	uinfo->count = 2;

	return 0;
}

static int xr_ausb_quirk_get(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_value *ucontrol)
{
	uint32_t usb_id = 0;

	xr_audio_usb_quirk_info_get(&usb_id);

	AUD_LOG_INFO(AUD_SOC, "GET USB DeivceID:%d", usb_id);

	ucontrol->value.integer.value[0] = usb_id;
	ucontrol->value.integer.value[1] = 0;

	return 0;
}

static int xr_ausb_quirk_put(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_value *ucontrol)
{
	char *sname = (char *)&ucontrol->id.name;
	uint32_t usb_id, quirk_type;

	AUD_LOG_INFO(AUD_SOC, "name:%s SET USB ID:%ld quirk_type:%ld",
		sname, ucontrol->value.integer.value[0],
		ucontrol->value.integer.value[1]);

	usb_id = ucontrol->value.integer.value[0];
	quirk_type = ucontrol->value.integer.value[1];

	xr_audio_usb_quirk_info_set(usb_id, quirk_type);

	return 1;
}


static const struct snd_kcontrol_new ec_ref_param_controls[] = {
	SOC_ENUM_EXT("EC Reference Channels", xr_route_ec_ref_params_enum[0],
		xr_ec_ref_ch_get, xr_ec_ref_ch_put),
	SOC_ENUM_EXT("EC Reference Bit Format", xr_route_ec_ref_params_enum[1],
		xr_ec_ref_bit_format_get, xr_ec_ref_bit_format_put),
	SOC_ENUM_EXT("EC Reference SampleRate", xr_route_ec_ref_params_enum[2],
		xr_ec_ref_rate_get, xr_ec_ref_rate_put),
	SOC_ENUM_EXT("EC Type", xr_route_ec_ref_params_enum[3],
		xr_ec_type_get, xr_ec_type_put),
};

/* pdm device type kcontrol */
int xr_pdm_dev_type_query(void)
{
	AUD_LOG_DBG(AUD_COMM, "pdm dev type:%d", pdm_type);
	return pdm_type;
}

static const char *const pdm_dev_type_text[] = {"None", "PDM0",
	"PDM1", "PDM2", "PDM3", "PDM0_1", "PDM0_1_2"};
static const struct soc_enum pdm_dev_type_enum =
	SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(pdm_dev_type_text), pdm_dev_type_text);

static int xr_pdm_dev_type_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	pdm_type = ucontrol->value.integer.value[0];
	if (pdm_type > PDM0_1_2) {
		AUD_LOG_ERR(AUD_SOC, "pdm dev port:%d", pdm_type);
		return -1;
	}

	AUD_LOG_INFO(AUD_SOC, "pdm dev port:%d", pdm_type);
	return 0;
}

static int xr_pdm_dev_type_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = pdm_type;
	return 0;
}

static int xr_mic_mute_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = mic_mute_val;

	return 0;
}

static int xr_mic_mute_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int mic_mute = 0;

	mic_mute = ucontrol->value.integer.value[0];
	if (mic_mute == 0 || mic_mute == 1) {
		mic_mute_val = mic_mute;
		xr_acore_set_mic_mute(mic_mute);
	} else {
		AUD_LOG_ERR(AUD_COMM, "mic mute value invalid %d", mic_mute);
	}
	AUD_LOG_INFO(AUD_COMM, "current mic mute value = %d", mic_mute_val);
	return 1;
}

static int xr_peri_reset_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	return 0;
}

static int xr_peri_reset_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	xr_acore_set_peri_reset();

	AUD_LOG_INFO(AUD_COMM, "peri reset");
	return 1;
}

int xr_audio_dpin_scene_delaytime_query(void)
{
	return dp_in_delay_time;
}

static int xr_audio_dpin_scene_delaytime_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = dp_in_delay_time;

	AUD_LOG_INFO(AUD_COMM, "dp_in_delay_time:%d", dp_in_delay_time);

	return 0;
}

static int xr_audio_dpin_scene_delaytime_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	if (ucontrol->value.integer.value[0] < DP_IN_SCENE_DELAY_MAX &&
		ucontrol->value.integer.value[0] > 0)
		dp_in_delay_time = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "dp_in_delay_time invalid");

	AUD_LOG_INFO(AUD_COMM, "dp_in_delay_time = %d", dp_in_delay_time);

	return 1;
}

static int xr_dpin_port_func_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_dpin_port_func;
	return 0;
}

static int xr_dpin_port_func_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int action;
	u8 func_t;

	if (ucontrol->value.integer.value[0] < PIN_STATE_MAX)
		g_dpin_port_func = ucontrol->value.integer.value[0];
	else
		AUD_LOG_INFO(AUD_COMM, "dpin_port func invalid");

	if (g_dpin_port_func == PIN_DEFAULT)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	func_t = aud_epu_dev_port_func_get(EPU_DPIN_T);
	if (func_t > EPU_DEV_T_MAX) {
		AUD_LOG_ERR(AUD_COMM, "false func type");
		return -1;
	}

	AUD_LOG_INFO(AUD_COMM, "func: %d, action: %d", func_t, action);
	ret = xr_audio_pinctrl_switch_state(func_t, action);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "pinctrl switch state failed");

	return 1;
}

static const struct snd_kcontrol_new xr_audio_common_controls[] = {
	{
		.access = (SNDRV_CTL_ELEM_ACCESS_READWRITE |
			   SNDRV_CTL_ELEM_ACCESS_INACTIVE),
		.iface = SNDRV_CTL_ELEM_IFACE_PCM,
		.name = "A2DP Encoder Config",
		.info = bt_codec_cfg_info,
		.get = bt_codec_cfg_get,
		.put = bt_codec_cfg_put,
	},
	{
		.access = (SNDRV_CTL_ELEM_ACCESS_READWRITE |
			   SNDRV_CTL_ELEM_ACCESS_INACTIVE),
		.iface = SNDRV_CTL_ELEM_IFACE_PCM,
		.name = "lc3_config",
		.info = lc3_cfg_info,
		.get = lc3_cfg_get,
		.put = lc3_cfg_put,
	},
	{
		.iface = SNDRV_CTL_ELEM_IFACE_MIXER,
		.name = "ausb_quirk",
		.access = SNDRV_CTL_ELEM_ACCESS_READWRITE,
		.info = xr_ausb_quirk_info,
		.get = xr_ausb_quirk_get,
		.put = xr_ausb_quirk_put
	},
	SOC_SINGLE_EXT("Loopback_Type", SND_SOC_NOPM, 0, LP_TYPE_MAX, 0,
		xr_loopback_type_get, xr_loopback_type_put),
	SOC_SINGLE_EXT("audio_fmtbit", SND_SOC_NOPM, 0, PCM_FMTBIT_32, 0,
		xr_audif_fmtbit_get, xr_audif_fmtbit_put),
	SOC_SINGLE_EXT("voice_type", SND_SOC_NOPM, 0, VOICE_TYPE_MAX, 0,
		xr_voice_type_get, xr_voice_type_put),
	SOC_SINGLE_EXT("Codec Type", SND_SOC_NOPM, 0, PORT_DAI_CODEC_TYPE_MAX, 0,
		xr_codec_type_get, xr_codec_type_put),
	SOC_SINGLE_EXT("i2s5_func", SND_SOC_NOPM, 0, PIN_STATE_MAX, 0,
		xr_i2s5_func_get, xr_i2s5_func_put),
	SOC_SINGLE_EXT("Voice Port Pin", SND_SOC_NOPM, 0, PIN_STATE_MAX, 0,
		xr_voice_port_func_get, xr_voice_port_func_put),
	SOC_SINGLE_EXT("Hfp Port Pin", SND_SOC_NOPM, 0, PIN_STATE_MAX, 0,
		xr_hfp_port_func_get, xr_hfp_port_func_put),
	SOC_SINGLE_EXT("audio_tdm_fmtchs", SND_SOC_NOPM, 0, PCM_FMTCHS_2, 0,
		xr_audio_tdm_fmtchs_get, xr_audio_tdm_fmtchs_put),
	SOC_SINGLE_EXT("audio_fmtchs", SND_SOC_NOPM, 0, PCM_FMTCHS_2, 0,
		xr_audif_fmtchs_get, xr_audif_fmtchs_put),
	SOC_SINGLE_EXT("Factory Mode", SND_SOC_NOPM, 0, FACTORY_MODE_MAX, 0,
		xr_audio_factory_mode_get, xr_audio_factory_mode_put),
	SOC_SINGLE_EXT("adsp_reset_done", SND_SOC_NOPM, 0, 1, 0,
		xr_adsp_reset_done_get, xr_adsp_reset_done_put),
	SOC_SINGLE_EXT("direct playback volume", SND_SOC_NOPM, 0, VOLUME_VALUE_MAX, 0,
		xr_directpl_volume_get, xr_directpl_volume_put),
	SOC_SINGLE_EXT("adsp_temp", SND_SOC_NOPM, 0, 1, 0,
		xr_adsp_temp_get, xr_adsp_temp_put),
	SOC_SINGLE_EXT("device_type", SND_SOC_NOPM, 0, 1, 0,
		xr_device_type_get, xr_device_type_put),
	SOC_SINGLE_EXT("Epu Port", SND_SOC_NOPM, 0, PORT_ID_MAX, 0,
		xr_epu_port_get, xr_epu_port_put),
	SOC_ENUM_EXT("Pdm Dev Type", pdm_dev_type_enum,
		xr_pdm_dev_type_get, xr_pdm_dev_type_put),
	SOC_SINGLE_EXT("mic_mute", SND_SOC_NOPM, 0, 1, 0,
		xr_mic_mute_get, xr_mic_mute_put),
	SOC_SINGLE_EXT("peri_reset", SND_SOC_NOPM, 0, 1, 0,
		xr_peri_reset_get, xr_peri_reset_put),
	SOC_SINGLE_EXT("Dpin Scene Delay", SND_SOC_NOPM, 0, DP_IN_SCENE_DELAY_MAX, 0,
		xr_audio_dpin_scene_delaytime_get, xr_audio_dpin_scene_delaytime_put),
	SOC_SINGLE_EXT("Dpin Port Pin", SND_SOC_NOPM, 0, PIN_STATE_MAX, 0,
		xr_dpin_port_func_get, xr_dpin_port_func_put),
};

void xr_common_controls_add(struct snd_soc_component *component)
{
	/* init parameter */
	xr_ec_type = 0;
	/* init bt config params */
	g_bt_config.port_info.sample_rate = PORT_RATE_48KHZ;
	g_bt_config.port_info.bit_width = PORT_BITS_16;
	g_bt_config.port_info.channels = PORT_CHANNELS_2;

	snd_soc_add_component_controls(component, xr_audio_common_controls,
		ARRAY_SIZE(xr_audio_common_controls));
	snd_soc_add_component_controls(component, ec_ref_param_controls,
		ARRAY_SIZE(ec_ref_param_controls));
}
EXPORT_SYMBOL(xr_common_controls_add);


