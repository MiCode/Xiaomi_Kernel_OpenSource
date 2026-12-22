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

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/input.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/pcm_params.h>
#include <sound/info.h>
#include <sound/soc-dai.h>
#include <linux/version.h>

#include "adsp_boot_driver.h"
#include "xr-acore-api.h"
#include "xr-pcm-routing.h"
#include "xr-dailink.h"
#include "xr-acore-define.h"
#include "xr-audio-pinctrl.h"

#include "xr-audio-log.h"

#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#include <linux/timer.h>
#include <linux/timex.h>
#include <linux/rtc.h>
#endif

#define DRV_NAME "asoc-snd"
#define __CHIPSET__ "xr"
#define XR_DAILINK_NAME(name) (__CHIPSET__#name)

struct xr_asoc_machine_data {
	uint32_t snd_type;
	uint32_t codec_fmt;
	uint32_t product_type;
};

static struct snd_soc_card xr_snd_card;

/********************* function define begin *******************/
static void xr_dai_component_check(struct snd_soc_card *card);

/********************* function define end *******************/

void xr_snd_card_dailinks_info(void)
{
	struct snd_soc_card *card = NULL;

	card = &xr_snd_card;

	xr_dai_component_check(card);
}

static int xr_be_hw_params_fixup(struct snd_soc_pcm_runtime *rtd,
				struct snd_pcm_hw_params *params)
{
	struct snd_soc_dai_link *dai_link = rtd->dai_link;
	struct snd_interval *rate = hw_param_interval(params,
					SNDRV_PCM_HW_PARAM_RATE);
	struct snd_interval *channels = hw_param_interval(params,
					SNDRV_PCM_HW_PARAM_CHANNELS);
	struct snd_mask *fmt = hw_param_mask(params, SNDRV_PCM_HW_PARAM_FORMAT);
	struct dai_format *aif_cfg = NULL;

	AUD_LOG_INFO(AUD_SOC, "dai_id= %d, format = %d, rate = %d",
		dai_link->id, params_format(params), params_rate(params));

	aif_cfg = xr_aif_dev_cfg_get(dai_link->id);
	if (aif_cfg == NULL) {
		AUD_LOG_INFO(AUD_SOC, "dai id (%d), use default value", dai_link->id);
		rate->min = rate->max = PORT_RATE_48KHZ;
		channels->min = channels->max = PORT_CHANNELS_2;
		snd_mask_set_format(fmt, SNDRV_PCM_FORMAT_S16_LE);
	} else {
		rate->min = rate->max = aif_cfg->samples;
		if (aif_cfg->bit_width == PORT_BITS_16)
			snd_mask_set_format(fmt, SNDRV_PCM_FORMAT_S16_LE);
		else if (aif_cfg->bit_width == PORT_BITS_24)
			snd_mask_set_format(fmt, SNDRV_PCM_FORMAT_S24_LE);
		else if (aif_cfg->bit_width == PORT_BITS_32)
			snd_mask_set_format(fmt, SNDRV_PCM_FORMAT_S32_LE);
		else
			AUD_LOG_DBG(AUD_SOC, "bit_width=%d", aif_cfg->bit_width);

		switch (dai_link->id) {
		case XR_I2S7_RX:
		case XR_I2S7_TX:
		case XR_I2S8_RX:
		case XR_I2S8_TX:
		case XR_I2S7_8_RX:
		case XR_I2S7_8_TX:
			/* I2S7 & I2S8 have 2 rx channel and tx channel */
			if (aif_cfg->channels > PORT_CHANNELS_2)
				channels->min = channels->max =
					aif_cfg->channels / MULTI_I2S_CHANNEL_DIV;
			else
				channels->min = channels->max = aif_cfg->channels;

			break;
		default:
			channels->min = channels->max = aif_cfg->channels;
			break;
		}
	}

	return 0;
}

static int xr_be_dailink_hw_params(struct snd_pcm_substream *substream,
	struct snd_pcm_hw_params *params)
{
	struct snd_soc_pcm_runtime *rtd = substream->private_data;
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct snd_soc_dai *codec_dai = snd_soc_rtd_to_codec(rtd, 0);
#else
	struct snd_soc_dai *codec_dai = asoc_rtd_to_codec(rtd, 0);
#endif
	struct snd_soc_dai_link *dai_link = rtd->dai_link;
	int port_id = dai_link->id;
	struct dai_format *aif_cfg = NULL;
	unsigned int channels = params_channels(params);
	int phy_width = PORT_PHYSICAL_WIDTH_BIT;
	unsigned int slot_mask;
	int rc = 0;

	if ((!codec_dai) || (!codec_dai->driver) ||
		(!codec_dai->driver->ops) || (!codec_dai->driver->ops->set_fmt))
		return 0;

	AUD_LOG_DBG(AUD_SOC, "name=%s stream:%d number:%d port_id:%d channel:%d",
		substream->name, substream->stream, substream->number, port_id, channels);

	aif_cfg = xr_aif_dev_cfg_get(dai_link->id);
	if (port_id <= XR_AUDIO_PORT_MAX) {
		if (channels > PORT_CHANNELS_2) {
			/* tdm mode (DSP A mode) */
			if (codec_dai->driver->ops->set_fmt) {
				rc = snd_soc_dai_set_fmt(codec_dai,
					SND_SOC_DAIFMT_CBC_CFC | SND_SOC_DAIFMT_DSP_A);
				if (rc) {
					AUD_LOG_INFO(AUD_SOC, "codec dai set fmt fail");
					return rc;
				}
				/* cs codec sync tdm frame offset to adsp */
				aif_cfg->tdm_frame_offset = TDM_FRAME_OFFSET_1;
			}

			if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
				slot_mask = 0xFFFFFFFF >> (32 - channels);
				AUD_LOG_DBG(AUD_SOC, "slot_mask=0x%x channels=%d phy_width=%d",
					slot_mask, channels, phy_width);
				if (codec_dai->driver->ops->set_tdm_slot) {
					rc = snd_soc_dai_set_tdm_slot(codec_dai, 0, slot_mask,
						channels, phy_width);
					if (rc) {
						AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
						return rc;
					}
				}
			} else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
				slot_mask = 0xFFFFFFFF >> (32 - channels);
				AUD_LOG_DBG(AUD_SOC, "slot_mask=0x%x channels=%d phy_width=%d",
					slot_mask, channels, phy_width);
				if (codec_dai->driver->ops->set_tdm_slot) {
					rc = snd_soc_dai_set_tdm_slot(codec_dai, slot_mask, 0,
						channels, phy_width);
					if (rc) {
						AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
						return rc;
					}
				}
			} else
				AUD_LOG_DBG(AUD_SOC, "steam=%d", substream->stream);
		} else {
			/* i2s mode */
			rc = snd_soc_dai_set_fmt(codec_dai,
				SND_SOC_DAIFMT_CBC_CFC | SND_SOC_DAIFMT_I2S);
			if (rc) {
				AUD_LOG_INFO(AUD_SOC, "codec dai set fmt fail");
				return -1;
			}

			rc = snd_soc_dai_set_tdm_slot(codec_dai, 0, 0, 2, phy_width);
			if (rc) {
				AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
				return -1;
			}
		}
	}

	return 0;
}

static int xr_q18_be_dailink_hw_params(struct snd_pcm_substream *substream,
	struct snd_pcm_hw_params *params)
{
	struct snd_soc_pcm_runtime *rtd = substream->private_data;
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct snd_soc_dai *codec_dai = snd_soc_rtd_to_codec(rtd, 0);
#else
	struct snd_soc_dai *codec_dai = asoc_rtd_to_codec(rtd, 0);
#endif
	struct snd_soc_dai_link *dai_link = rtd->dai_link;
	int port_id = dai_link->id;
	struct dai_format *aif_cfg = NULL;
	int channels, phy_width = PORT_PHYSICAL_WIDTH_BIT;
	unsigned int slot_mask;
	int rc = 0;

	if ((!codec_dai) || (!codec_dai->driver) ||
		(!codec_dai->driver->ops) || (!codec_dai->driver->ops->set_fmt))
		return 0;

	AUD_LOG_DBG(AUD_SOC, "name=%s stream=%d number=%d port_id=%d",
		substream->name, substream->stream, substream->number, port_id);

	aif_cfg = xr_aif_dev_cfg_get(dai_link->id);
	if (port_id <= XR_AUDIO_PORT_MAX) {
		if (aif_cfg->channels > PORT_CHANNELS_2) {
			/*
			 * tdm mode set, must set snd_soc_dai_set_fmt and
			 * sync tdm_frame_offset to dsp
			 */

			channels = aif_cfg->channels;
			/* tdm slots set */
			if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
				slot_mask = 0xFFFFFFFF >> (32 - channels);
				AUD_LOG_DBG(AUD_SOC, "slot_mask=0x%x channels=%d phy_width=%d",
					slot_mask, channels, phy_width);
				if (codec_dai->driver->ops->set_tdm_slot) {
					rc = snd_soc_dai_set_tdm_slot(codec_dai, 0, slot_mask,
						channels, phy_width);
					if (rc) {
						AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
						return rc;
					}
				}
			} else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
				slot_mask = 0xFFFFFFFF >> (32 - channels);
				AUD_LOG_DBG(AUD_SOC, "slot_mask=0x%x channels=%d phy_width=%d",
					slot_mask, channels, phy_width);
				if (codec_dai->driver->ops->set_tdm_slot) {
					rc = snd_soc_dai_set_tdm_slot(codec_dai, slot_mask, 0,
						channels, phy_width);
					if (rc) {
						AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
						return rc;
					}
				}
			} else
				AUD_LOG_DBG(AUD_SOC, "steam=%d", substream->stream);
		} else {
			/* i2s mode */
			rc = snd_soc_dai_set_fmt(codec_dai,
				SND_SOC_DAIFMT_CBC_CFC | SND_SOC_DAIFMT_I2S);
			if (rc) {
				AUD_LOG_INFO(AUD_SOC, "codec dai set fmt fail");
				return -1;
			}

			rc = snd_soc_dai_set_tdm_slot(codec_dai, 0, 0, 2, phy_width);
			if (rc) {
				AUD_LOG_INFO(AUD_SOC, "codec dai set tdm slot fail");
				return -1;
			}
		}
	}

	return 0;
}

const struct snd_soc_ops xr_be_dailink_ops = {
	.hw_params = &xr_be_dailink_hw_params,
};

const struct snd_soc_ops xr_q18_be_dailink_ops = {
	.hw_params = &xr_q18_be_dailink_hw_params,
};

/* Digital audio interface glue - connects codec <---> CPU */
static struct snd_soc_dai_link xr_phone_fe_dai_links[] = {
	/* FrontEnd DAI Links */
	/*ultra fast*/
	{/* hw:x,0 */
		.name = XR_DAILINK_NAME(Media0),
		.stream_name = "XR_media0",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA0,
		SND_SOC_DAILINK_REG(xr_media0),
	},
	/*fast*/
	{
		.name = XR_DAILINK_NAME(Media1),
		.stream_name = "XR_media1",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA1,
		SND_SOC_DAILINK_REG(xr_media1),
	},
	/*normal*/
	{
		.name = XR_DAILINK_NAME(Media2),
		.stream_name = "XR_media2",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA2,
		SND_SOC_DAILINK_REG(xr_media2),
	},
	{
		.name = XR_DAILINK_NAME(Media3),
		.stream_name = "XR_media3",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA3,
		SND_SOC_DAILINK_REG(xr_media3),
	},
	/*compress capture*/
	{
		.name = XR_DAILINK_NAME(compress_capture),
		.stream_name = "compress",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
				SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA4,
		SND_SOC_DAILINK_REG(xr_media4),
	},
	/*compress playback*/
	{
		.name = XR_DAILINK_NAME(compress_playback),
		.stream_name = "compress1",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
				SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA5,
		SND_SOC_DAILINK_REG(xr_media5),
	},

	/* Voice Call */
	{
		.name = XR_DAILINK_NAME(Voice),
		.stream_name = "XR_voice",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_VOICE,
		SND_SOC_DAILINK_REG(xr_voice),
	},
	/* DSP Loopback */
	{
		.name = XR_DAILINK_NAME(Loopback),
		.stream_name = "XR_Loopback",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_LOOPBACK,
		SND_SOC_DAILINK_REG(xr_loopback),
	},

	/*voip*/
	{
		.name = XR_DAILINK_NAME(Media6),
		.stream_name = "XR_media6",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA6,
		SND_SOC_DAILINK_REG(xr_media6),
	},

	/*haptic*/
	{
		.name = XR_DAILINK_NAME(Haptic),
		.stream_name = "XR_media8",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA8,
		SND_SOC_DAILINK_REG(xr_media8),
	},

	/*voice trigger*/
	{
		.name = XR_DAILINK_NAME(voice_trigger),
		.stream_name = "XR_lsm",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
				SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_LSM,
		SND_SOC_DAILINK_REG(xr_lsm),
	},

	/*DIRECT*/
	{
		.name = XR_DAILINK_NAME(multichannels),
		.stream_name = "XR_direct",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_DIRECT,
		SND_SOC_DAILINK_REG(xr_multichs),
	},

	/*SPATIAL*/
	{
		.name = XR_DAILINK_NAME(Spatial),
		.stream_name = "XR_spatial",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_SPATIAL,
		SND_SOC_DAILINK_REG(xr_spatial),
	},

	/*MMAP*/
	{
		.name = XR_DAILINK_NAME(mmap),
		.stream_name = "XR_mmap",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MMAP,
		SND_SOC_DAILINK_REG(xr_mmap),
	},

	/*Karaoke*/
	{
		.name = XR_DAILINK_NAME(Karaoke),
		.stream_name = "XR_Karaoke",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
		.dpcm_playback = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_KARAOKE,
		SND_SOC_DAILINK_REG(xr_karaoke),
	},

	/*INCALL*/
	{
		.name = XR_DAILINK_NAME(incall),
		.stream_name = "XR_incall",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_INCALL,
		SND_SOC_DAILINK_REG(xr_incall),
	},
	/*HF*/
	{
		.name = XR_DAILINK_NAME(hf),
		.stream_name = "XR_hf",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_HF,
		SND_SOC_DAILINK_REG(xr_hf),
	},
	/*ASR*/
	{
		.name = XR_DAILINK_NAME(asr),
		.stream_name = "XR_asr",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
				SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_ASR,
		SND_SOC_DAILINK_REG(xr_asr),
	},

	/*ACD*/
	{
		.name = XR_DAILINK_NAME(acd),
		.stream_name = "XR_acd",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
				SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		.id = XR_ACD,
		SND_SOC_DAILINK_REG(xr_acd),
	},

	/* EPU */
	{
		.name = XR_DAILINK_NAME(epu),
		.stream_name = "XR_epu",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_EPU,
		SND_SOC_DAILINK_REG(xr_epu),
	},

	/*Hifi playback*/
	{
		.name = XR_DAILINK_NAME(direct1),
		.stream_name = "XR_direct1",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_DIRECT1,
		SND_SOC_DAILINK_REG(xr_direct1),
	},

	/*PROXY*/
	{
		.name = XR_DAILINK_NAME(proxy),
		.stream_name = "XR_proxy",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_PROXY,
		SND_SOC_DAILINK_REG(xr_proxy),
	},

	/*normal record_2*/
	{
		.name = XR_DAILINK_NAME(Media9),
		.stream_name = "XR_media9",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
		.dpcm_capture = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA9,
		SND_SOC_DAILINK_REG(xr_media9),
	},

	/*normal record_3*/
	{
		.name = XR_DAILINK_NAME(Media10),
		.stream_name = "XR_media10",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA10,
		SND_SOC_DAILINK_REG(xr_media10),
	},

	/*bit playback*/
	{
		.name = XR_DAILINK_NAME(bitplay),
		.stream_name = "XR_bitplay",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_BITPLAY,
		SND_SOC_DAILINK_REG(xr_bitplay),
	},

	/*normal record_4*/
	{
		.name = XR_DAILINK_NAME(Media11),
		.stream_name = "XR_media11",
		.dynamic = 1,
		.nonatomic = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.trigger = {SND_SOC_DPCM_TRIGGER_POST,
			SND_SOC_DPCM_TRIGGER_POST},
		.ignore_suspend = 1,
		/* this dainlink has playback support */
		.ignore_pmdown_time = 1,
		.id = XR_MEDIA11,
		SND_SOC_DAILINK_REG(xr_media11),
	},
};

static struct snd_soc_dai_link xr_i2s_phone_be_dai_links[] = {
	{
		.name = "XR_I2S0_RX",
		.stream_name = "XR_I2S0 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S0_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_rx),
	},
	{
		.name = "XR_I2S0_TX",
		.stream_name = "XR_I2S0 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S0_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_tx),
	},
	{
		.name = "XR_I2S1_RX",
		.stream_name = "XR_I2S1 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S1_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s1_rx),
	},
	{
		.name = "XR_I2S2_RX",
		.stream_name = "XR_I2S2 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S2_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		.ops = &xr_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s2_rx),
	},
	{
		.name = "XR_I2S2_TX",
		.stream_name = "XR_I2S2 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S2_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ops = &xr_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s2_tx),
	},
	{
		.name = "XR_I2S6_RX",
		.stream_name = "XR_I2S6 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S6_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 5,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		.ops = &xr_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s6_rx),
	},
	{
		.name = "XR_I2S9_RX",
		.stream_name = "XR_I2S9 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S9_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s9_rx),
	},
	{
		.name = "XR_I2S10_RX",
		.stream_name = "XR_I2S10 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S10_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s10_rx),
	},
	{
		.name = "XR_I2S10_TX",
		.stream_name = "XR_I2S10 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S10_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s10_tx),
	},
	{
		.name = "XR_I2S11_RX",
		.stream_name = "XR_I2S11 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S11_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s11_rx),
	},
	{
		.name = "XR_I2S13_RX",
		.stream_name = "XR_I2S13 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S13_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.num_codecs = 5,
		.ignore_pmdown_time = 1,
		.ops = &xr_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s13_rx),
	},
	{
		.name = "XR_PDM",
		.stream_name = "XR_PDM Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm),
	},
#ifdef XR_HT_V3
	{
		.name = "XR_I2S3_TX",
		.stream_name = "XR_I2S3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S3_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s3_tx),
	},
	{
		.name = "XR_I2S6_TX",
		.stream_name = "XR_I2S6 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S6_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s6_tx),
	},
	{
		.name = "XR_I2S7_RX",
		.stream_name = "XR_I2S7 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S7_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_rx),
	},
	{
		.name = "XR_I2S7_TX",
		.stream_name = "XR_I2S7 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S7_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_tx),
	},
	{
		.name = "XR_I2S11_TX",
		.stream_name = "XR_I2S11 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S11_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s11_tx),
	},
	{
		.name = "XR_PDM1",
		.stream_name = "XR_PDM1 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM1,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm1),
	},
#endif
	{
		.name = "XR_VAD_PDM3",
		.stream_name = "XR_VAD_PDM3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.num_codecs = 1,
		.id = XR_VAD_PDM3,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_vad_pdm3),
	},

	{
		.name = "XR_AUDIO_PROXY_RX",
		.stream_name = "XR_AUDIO_PROXY Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_AUDIO_PROXY_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_rx),
	},
	{
		.name = "XR_AUDIO_PROXY_TX",
		.stream_name = "XR_AUDIO_PROXY Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_AUDIO_PROXY_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_tx),
	},
};

static struct snd_soc_dai_link xr_i2s_pad_be_dai_links[] = {
	{
		.name = "XR_I2S0_RX",
		.stream_name = "XR_I2S0 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S0_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_rx),
	},
	{
		.name = "XR_I2S0_TX",
		.stream_name = "XR_I2S0 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S0_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_tx),
	},
	{
		.name = "XR_I2S2_RX",
		.stream_name = "XR_I2S2 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S2_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s2_rx),
	},
	{
		.name = "XR_I2S2_TX",
		.stream_name = "XR_I2S2 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S2_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s2_tx),
	},
	{
		.name = "XR_I2S7_RX",
		.stream_name = "XR_I2S7 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S7_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 8,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_rx_pad),
	},
	{
		.name = "XR_I2S9_RX",
		.stream_name = "XR_I2S9 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S9_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s9_rx),
	},
	{
		.name = "XR_I2S11_RX",
		.stream_name = "XR_I2S11 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S11_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s11_rx),
	},
	{
		.name = "XR_PDM",
		.stream_name = "XR_PDM Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm),
	},
	{
		.name = "XR_VAD_PDM3",
		.stream_name = "XR_VAD_PDM3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.num_codecs = 1,
		.id = XR_VAD_PDM3,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_vad_pdm3),
	},

	{
		.name = "XR_AUDIO_PROXY_RX",
		.stream_name = "XR_AUDIO_PROXY Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_AUDIO_PROXY_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_rx),
	},
	{
		.name = "XR_AUDIO_PROXY_TX",
		.stream_name = "XR_AUDIO_PROXY Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_AUDIO_PROXY_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_tx),
	},
};

static struct snd_soc_dai_link xr_i2s_q81a_be_dai_links[] = {
	{
		.name = "XR_I2S0_RX",
		.stream_name = "XR_I2S0 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S0_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_rx),
	},
	{
		.name = "XR_I2S0_TX",
		.stream_name = "XR_I2S0 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S0_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_tx),
	},
	{
		.name = "XR_I2S7_RX",
		.stream_name = "XR_I2S7 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S7_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 8,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_rx_q81a),
	},
	{
		.name = "XR_PDM",
		.stream_name = "XR_PDM Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm),
	},
	{
		.name = "XR_VAD_PDM3",
		.stream_name = "XR_VAD_PDM3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.num_codecs = 1,
		.id = XR_VAD_PDM3,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_vad_pdm3),
	},

	{
		.name = "XR_I2S9_RX",
		.stream_name = "XR_I2S9 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S9_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s9_rx),
	},
	{
		.name = "XR_AUDIO_PROXY_RX",
		.stream_name = "XR_AUDIO_PROXY Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_AUDIO_PROXY_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_rx),
	},
	{
		.name = "XR_AUDIO_PROXY_TX",
		.stream_name = "XR_AUDIO_PROXY Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_AUDIO_PROXY_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_tx),
	},
};

static struct snd_soc_dai_link xr_i2s_q18_be_dai_links[] = {
	{
		.name = "XR_I2S0_RX",
		.stream_name = "XR_I2S0 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S0_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_rx_q18),
	},
	{
		.name = "XR_I2S0_TX",
		.stream_name = "XR_I2S0 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S0_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s0_tx_q18),
	},
	{
		.name = "XR_I2S1_RX",
		.stream_name = "XR_I2S1 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S1_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s1_rx),
	},
	{
		.name = "XR_I2S2_RX",
		.stream_name = "XR_I2S2 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S2_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s2_rx_q18),
	},
	{
		.name = "XR_I2S2_TX",
		.stream_name = "XR_I2S2 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S2_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s2_tx_q18),
	},
	{
		.name = "XR_I2S6_RX",
		.stream_name = "XR_I2S6 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S6_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 2,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		.ops = &xr_q18_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s6_rx_q18),
	},
	{
		.name = "XR_I2S6_TX",
		.stream_name = "XR_I2S6 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S6_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 2,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s6_tx_q18),
	},
	{
		.name = "XR_I2S9_RX",
		.stream_name = "XR_I2S9 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S9_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s9_rx),
	},
	{
		.name = "XR_I2S10_RX",
		.stream_name = "XR_I2S10 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S10_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s10_rx_q18),
	},
	{
		.name = "XR_I2S10_TX",
		.stream_name = "XR_I2S10 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S10_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s10_tx_q18),
	},
	{
		.name = "XR_I2S11_RX",
		.stream_name = "XR_I2S11 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S11_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s11_rx_q18),
	},
	{
		.name = "XR_I2S13_RX",
		.stream_name = "XR_I2S13 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S13_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		.num_codecs = 5,
		.ignore_pmdown_time = 1,
		.ops = &xr_q18_be_dailink_ops,
		SND_SOC_DAILINK_REG(xr_i2s13_rx_q18),
	},
	{
		.name = "XR_PDM",
		.stream_name = "XR_PDM Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm),
	},
#ifdef XR_HT_V3
	{
		.name = "XR_I2S3_TX",
		.stream_name = "XR_I2S3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S3_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s3_tx),
	},
	{
		.name = "XR_I2S7_RX",
		.stream_name = "XR_I2S7 Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_I2S7_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_rx_q18),
	},
	{
		.name = "XR_I2S7_TX",
		.stream_name = "XR_I2S7 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S7_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s7_tx_q18),
	},
	{
		.name = "XR_I2S11_TX",
		.stream_name = "XR_I2S11 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_I2S11_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_i2s11_tx_q18),
	},
	{
		.name = "XR_PDM1",
		.stream_name = "XR_PDM1 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_PDM1,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_pdm1),
	},
#endif
	{
		.name = "XR_VAD_PDM3",
		.stream_name = "XR_VAD_PDM3 Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.num_codecs = 1,
		.id = XR_VAD_PDM3,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_vad_pdm3),
	},

	{
		.name = "XR_AUDIO_PROXY_RX",
		.stream_name = "XR_AUDIO_PROXY Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_AUDIO_PROXY_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_rx),
	},
	{
		.name = "XR_AUDIO_PROXY_TX",
		.stream_name = "XR_AUDIO_PROXY Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_AUDIO_PROXY_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.num_codecs = 0,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(xr_audio_proxy_tx),
	},
};

static struct snd_soc_dai_link xr_usb_phone_be_dai_links[] = {
	{
		.name = "XR_AUDIO_USB_TX",
		.stream_name = "XR_AUDIO_USB Capture",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_capture = 1,
#else
		.capture_only = 1,
#endif
		.id = XR_AUDIO_USB_TX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_usb_tx),
	},

	{
		.name = "XR_AUDIO_USB_RX",
		.stream_name = "XR_AUDIO_USB Playback",
		.no_pcm = 1,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
		.dpcm_playback = 1,
#else
		.playback_only = 1,
#endif
		.id = XR_AUDIO_USB_RX,
		.be_hw_params_fixup = xr_be_hw_params_fixup,
		.ignore_suspend = 1,
		.ignore_pmdown_time = 1,
		SND_SOC_DAILINK_REG(xr_audio_usb_rx),
	},
};

static struct snd_soc_dai_link xr_snd_phone_dai_links[
	ARRAY_SIZE(xr_phone_fe_dai_links) +
	ARRAY_SIZE(xr_i2s_phone_be_dai_links) +
	ARRAY_SIZE(xr_usb_phone_be_dai_links)];

static struct snd_soc_dai_link xr_snd_pad_dai_links[
	ARRAY_SIZE(xr_phone_fe_dai_links) +
	ARRAY_SIZE(xr_i2s_pad_be_dai_links) +
	ARRAY_SIZE(xr_usb_phone_be_dai_links)];

static struct snd_soc_dai_link xr_snd_q18_dai_links[
	ARRAY_SIZE(xr_phone_fe_dai_links) +
	ARRAY_SIZE(xr_i2s_q18_be_dai_links) +
	ARRAY_SIZE(xr_usb_phone_be_dai_links)];

static struct snd_soc_dai_link xr_snd_q81a_dai_links[
	ARRAY_SIZE(xr_phone_fe_dai_links) +
	ARRAY_SIZE(xr_i2s_q81a_be_dai_links) +
	ARRAY_SIZE(xr_usb_phone_be_dai_links)];





static int xr_populate_dai_link_component_of_node(
					struct snd_soc_card *card)
{
	int i, j, index, ret = 0;
	struct device *cdev = card->dev;
	struct snd_soc_dai_link *dai_link = card->dai_link;
	struct device_node *np = NULL;
	int codecs_enabled = 0;
	struct snd_soc_dai_link_component *codecs_comp = NULL;

	if (!cdev) {
		AUD_LOG_ERR(AUD_SOC, "Sound card device memory NULL");
		return -ENODEV;
	}

	for (i = 0; i < card->num_links; i++) {
		if (dai_link[i].platforms->of_node && dai_link[i].cpus->of_node)
			continue;

		/* populate platform_of_node for snd card dai links */
		if (dai_link[i].platforms->name &&
		    !dai_link[i].platforms->of_node) {
			index = of_property_match_string(cdev->of_node,
						"asoc-platform-names",
						dai_link[i].platforms->name);
			if (index < 0) {
				AUD_LOG_ERR(AUD_SOC, "No match found for platform name: %s",
					dai_link[i].platforms->name);
				ret = index;
				goto err;
			}
			np = of_parse_phandle(cdev->of_node, "asoc-platform",
					      index);
			if (!np) {
				AUD_LOG_ERR(AUD_SOC,
					"retrieving phandle for platform %s, index %d failed",
					dai_link[i].platforms->name, index);
				ret = -ENODEV;
				goto err;
			}
			dai_link[i].platforms->of_node = np;
			dai_link[i].platforms->name = NULL;
		}

		/* populate cpu_of_node for snd card dai links */
		if (dai_link[i].cpus->dai_name && !dai_link[i].cpus->of_node) {
			index = of_property_match_string(cdev->of_node,
						 "asoc-cpu-names",
						 dai_link[i].cpus->dai_name);
			if (index >= 0) {
				np = of_parse_phandle(cdev->of_node, "asoc-cpu",
						index);
				if (!np) {
					AUD_LOG_ERR(AUD_SOC,
						"retrieving phandle for cpu dai %s failed",
						dai_link[i].cpus->dai_name);
					ret = -ENODEV;
					goto err;
				}
				dai_link[i].cpus->of_node = np;
				dai_link[i].cpus->dai_name = NULL;
			}
		}

		/* populate codec_of_node for snd card dai links */
		if (dai_link[i].num_codecs > 0) {
			for (j = 0; j < dai_link[i].num_codecs; j++) {
				if (dai_link[i].codecs[j].of_node ||
						!dai_link[i].codecs[j].name)
					continue;

				index = of_property_match_string(cdev->of_node,
						"asoc-codec-names",
						dai_link[i].codecs[j].name);
				if (index < 0)
					continue;
				np = of_parse_phandle(cdev->of_node,
						      "asoc-codec",
						      index);
				if (!np) {
					AUD_LOG_ERR(AUD_SOC,
						"retrieving phandle for codec %s failed",
						dai_link[i].codecs[j].name);
					ret = -ENODEV;
					goto err;
				}
				dai_link[i].codecs[j].of_node = np;
				dai_link[i].codecs[j].name = NULL;
			}
		}
	}

	/* In multi-codec scenario, check if codecs are enabled for this platform */
	for (i = 0; i < card->num_links; i++) {
		codecs_enabled = 0;
		if (dai_link[i].num_codecs > 1) {
			for (j = 0; j < dai_link[i].num_codecs; j++) {
				if (!dai_link[i].codecs[j].of_node)
					continue;

				np = dai_link[i].codecs[j].of_node;
				if (!of_device_is_available(np)) {
					AUD_LOG_INFO(AUD_SOC, "codec is disabled: %s",
						np->full_name);
					dai_link[i].codecs[j].of_node = NULL;
					continue;
				}
				codecs_enabled++;
			}
			if (codecs_enabled > 0 &&
					codecs_enabled < dai_link[i].num_codecs) {
				codecs_comp = devm_kzalloc(cdev,
					sizeof(struct snd_soc_dai_link_component)
					* codecs_enabled, GFP_KERNEL);
				if (!codecs_comp) {
					AUD_LOG_ERR(AUD_SOC,
						"%s dailink codec component alloc failed",
						dai_link[i].name);
					ret = -ENOMEM;
					goto err;
				}
				index = 0;
				for (j = 0; j < dai_link[i].num_codecs; j++) {
					if (dai_link[i].codecs[j].of_node) {
						codecs_comp[index].of_node =
						  dai_link[i].codecs[j].of_node;
						codecs_comp[index].dai_name =
						  dai_link[i].codecs[j].dai_name;
						codecs_comp[index].name = NULL;
						index++;
					}
				}
				dai_link[i].codecs = codecs_comp;
				dai_link[i].num_codecs = codecs_enabled;
			}
		}
	}

err:
	return ret;
}

static const struct of_device_id xr_asoc_snd_machine_of_match[] = {
	{ .compatible = "xring,xr-asoc-snd"},
	{},
};

static int xr_q18_snd_card_dailinks(struct snd_soc_card *card, struct device *dev)
{
	int total_links = 0;
	uint32_t i2s_audio_intf = 0;
	u32 audio_usb_intf = 0;

	int ret;

	if (!card || !dev) {
		AUD_LOG_INFO(AUD_SOC, "card is NULL");
		return -1;
	}

	memcpy(xr_snd_q18_dai_links + total_links,
		xr_phone_fe_dai_links, sizeof(xr_phone_fe_dai_links));
	total_links += ARRAY_SIZE(xr_phone_fe_dai_links);

	ret = of_property_read_u32(dev->of_node, "xring,i2s-audio-intf",
		&i2s_audio_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match i2s audio interface");
	else {
		if (i2s_audio_intf) {
			memcpy(xr_snd_q18_dai_links + total_links,
				xr_i2s_q18_be_dai_links,
				sizeof(xr_i2s_q18_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_i2s_q18_be_dai_links);
			AUD_LOG_INFO(AUD_SOC, "Using i2s be dai");
		}
	}

	ret = of_property_read_u32(dev->of_node, "xring,audio-usb-intf",
		&audio_usb_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match audio usb interface");
	else {
		if (audio_usb_intf) {
			memcpy(xr_snd_q18_dai_links + total_links,
				xr_usb_phone_be_dai_links,
				sizeof(xr_usb_phone_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_usb_phone_be_dai_links);
			AUD_LOG_INFO(AUD_SOC, "Using usb be dai");
		}
	}

	card->dai_link = xr_snd_q18_dai_links;
	card->num_links = total_links;

	AUD_LOG_INFO(AUD_SOC, "q18 snd-card dailinks num is %d", total_links);

	return 0;
}

static int xr_phone_snd_card_dailinks(struct snd_soc_card *card, struct device *dev)
{
	int total_links = 0;
	uint32_t i2s_audio_intf = 0;
	u32 audio_usb_intf = 0;

	int ret;

	if (!card || !dev) {
		AUD_LOG_INFO(AUD_SOC, "card is NULL");
		return -1;
	}

	memcpy(xr_snd_phone_dai_links + total_links,
		xr_phone_fe_dai_links, sizeof(xr_phone_fe_dai_links));
	total_links += ARRAY_SIZE(xr_phone_fe_dai_links);

	ret = of_property_read_u32(dev->of_node, "xring,i2s-audio-intf",
		&i2s_audio_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match i2s audio interface");
	else {
		if (i2s_audio_intf) {
			memcpy(xr_snd_phone_dai_links + total_links,
				xr_i2s_phone_be_dai_links,
				sizeof(xr_i2s_phone_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_i2s_phone_be_dai_links);
			AUD_LOG_INFO(AUD_SOC, "Using i2s be dai");
		}
	}

	ret = of_property_read_u32(dev->of_node, "xring,audio-usb-intf",
		&audio_usb_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match audio usb interface");
	else {
		if (audio_usb_intf) {
			memcpy(xr_snd_phone_dai_links + total_links,
				xr_usb_phone_be_dai_links,
				sizeof(xr_usb_phone_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_usb_phone_be_dai_links);
			AUD_LOG_INFO(AUD_SOC, "Using usb be dai");
		}
	}

	card->dai_link = xr_snd_phone_dai_links;
	card->num_links = total_links;

	AUD_LOG_INFO(AUD_SOC, "phone snd-card dailinks num is %d", total_links);

	return 0;
}

static int xr_q81a_snd_card_dailinks(struct snd_soc_card *card, struct device *dev)
{
	int total_links = 0;
	uint32_t i2s_audio_intf = 0;
	u32 audio_usb_intf = 0;

	int ret;

	if (!card || !dev) {
		AUD_LOG_INFO(AUD_SOC, "card is NULL");
		return -1;
	}

	memcpy(xr_snd_q81a_dai_links + total_links,
		xr_phone_fe_dai_links, sizeof(xr_phone_fe_dai_links));
	total_links += ARRAY_SIZE(xr_phone_fe_dai_links);

	ret = of_property_read_u32(dev->of_node, "xring,i2s-audio-intf",
		&i2s_audio_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match i2s audio interface");
	else {
		if (i2s_audio_intf) {
			memcpy(xr_snd_q81a_dai_links + total_links,
				xr_i2s_q81a_be_dai_links,
				sizeof(xr_i2s_q81a_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_i2s_q81a_be_dai_links);
			AUD_LOG_DBG(AUD_SOC, "Using i2s be dai");
		}
	}

	ret = of_property_read_u32(dev->of_node, "xring,audio-usb-intf",
		&audio_usb_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match audio usb interface");
	else {
		if (audio_usb_intf) {
			memcpy(xr_snd_q81a_dai_links + total_links,
				xr_usb_phone_be_dai_links,
				sizeof(xr_usb_phone_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_usb_phone_be_dai_links);
			AUD_LOG_DBG(AUD_SOC, "Using usb be dai");
		}
	}

	card->dai_link = xr_snd_q81a_dai_links;
	card->num_links = total_links;

	AUD_LOG_INFO(AUD_SOC, "pad snd-card dailinks num is %d", total_links);

	return 0;
}

static int xr_pad_snd_card_dailinks(struct snd_soc_card *card, struct device *dev)
{
	int total_links = 0;
	uint32_t i2s_audio_intf = 0;
	u32 audio_usb_intf = 0;

	int ret;

	if (!card || !dev) {
		AUD_LOG_INFO(AUD_SOC, "card is NULL");
		return -1;
	}

	memcpy(xr_snd_pad_dai_links + total_links,
		xr_phone_fe_dai_links, sizeof(xr_phone_fe_dai_links));
	total_links += ARRAY_SIZE(xr_phone_fe_dai_links);

	ret = of_property_read_u32(dev->of_node, "xring,i2s-audio-intf",
		&i2s_audio_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match i2s audio interface");
	else {
		if (i2s_audio_intf) {
			memcpy(xr_snd_pad_dai_links + total_links,
				xr_i2s_pad_be_dai_links,
				sizeof(xr_i2s_pad_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_i2s_pad_be_dai_links);
			AUD_LOG_DBG(AUD_SOC, "Using i2s be dai");
		}
	}

	ret = of_property_read_u32(dev->of_node, "xring,audio-usb-intf",
		&audio_usb_intf);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "No DT match audio usb interface");
	else {
		if (audio_usb_intf) {
			memcpy(xr_snd_pad_dai_links + total_links,
				xr_usb_phone_be_dai_links,
				sizeof(xr_usb_phone_be_dai_links));
			total_links +=
				ARRAY_SIZE(xr_usb_phone_be_dai_links);
			AUD_LOG_DBG(AUD_SOC, "Using usb be dai");
		}
	}

	card->dai_link = xr_snd_pad_dai_links;
	card->num_links = total_links;

	AUD_LOG_INFO(AUD_SOC, "pad snd-card dailinks num is %d", total_links);

	return 0;
}



static struct snd_soc_card *xr_populate_snd_card_dailinks(struct device *dev,
	enum snd_card_type type, enum snd_product_type product_type)
{
	struct snd_soc_card *card = NULL;
	const struct of_device_id *match;

	int ret = 0;

	match = of_match_node(xr_asoc_snd_machine_of_match, dev->of_node);
	if (!match) {
		AUD_LOG_ERR(AUD_SOC, "No DT match found for sound card");
		return NULL;
	}

	card = &xr_snd_card;

	switch (type) {
	case SND_TYPE_PAD:
		if (product_type == PRODUCT_TYPE_Q81A)
			ret = xr_q81a_snd_card_dailinks(card, dev);
		else
			ret = xr_pad_snd_card_dailinks(card, dev);
		break;
	case SND_TYPE_PHONE:
	default:
		if (product_type == PRODUCT_TYPE_Q18)
			ret = xr_q18_snd_card_dailinks(card, dev);
		else
			ret = xr_phone_snd_card_dailinks(card, dev);
		break;
	}

	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "sound card type(%d) links fail", type);
		return NULL;
	}

	return card;
}

static void xr_asoc_product_type_set(enum snd_card_type type,
	enum snd_product_type product_type)
{
	xr_audio_pinctrl_product_type_set(type, product_type);
}

struct xr_asoc_machine_data *xr_asoc_machine_data_set(struct device *dev)
{
	struct xr_asoc_machine_data *pdata = NULL;
	int ret;

	pdata = devm_kzalloc(dev,
			sizeof(struct xr_asoc_machine_data), GFP_KERNEL);
	if (!pdata)
		return NULL;

	pdata->snd_type = get_device_snd_type();

	ret = of_property_read_u32(dev->of_node, "xring,codec-fmt",
				  &pdata->codec_fmt);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "No DT match xring,codec-fmt");
		pdata->codec_fmt = 1;
	}

	ret = of_property_read_u32(dev->of_node, "xring,product-type", &pdata->product_type);
	if (ret) {
		AUD_LOG_INFO(AUD_SOC, "No define product type, use default");
		pdata->product_type = PRODUCT_TYPE_UDP;
	}
	AUD_LOG_INFO(AUD_SOC, "machine type %d, product type %d",
			pdata->snd_type, pdata->product_type);

	xr_asoc_product_type_set(pdata->snd_type, pdata->product_type);

	return pdata;
}

static void xr_dai_component_check(struct snd_soc_card *card)
{
	struct snd_soc_dai_link *dai_link = card->dai_link;
	int num_links = card->num_links;
	struct snd_soc_dai_link_component *codec, *cpu;

	AUD_LOG_INFO(AUD_SOC, "DAI link number %d", num_links);

	for (int i = 0; i < num_links; i++) {
		int j = 0;

		AUD_LOG_DBG(AUD_SOC, "DAI link[%d] name %s", i, dai_link->name);

		for_each_link_cpus(dai_link, j, cpu) {
			if (!snd_soc_find_dai(cpu)) {
				AUD_LOG_ERR(AUD_SOC, "CPU DAI %s not registered",
					cpu->dai_name);
				break;
			}

			AUD_LOG_DBG(AUD_SOC, "cpu dai %s %s", cpu->name, cpu->dai_name);
		}

		/* Find CODEC from registered CODECs */
		for_each_link_codecs(dai_link, j, codec) {
			if (!snd_soc_find_dai(codec)) {
				AUD_LOG_ERR(AUD_SOC, "CODEC DAI %s not registered",
				codec->dai_name);
				break;
			}
			AUD_LOG_DBG(AUD_SOC, "CODEC DAI %s %s", codec->name, codec->dai_name);
		}

		dai_link++;

		if (i > 100) {
			AUD_LOG_DBG(AUD_SOC, "i break");
			break;
		}
	}
}

static int xr_asoc_machine_probe(struct platform_device *pdev)
{
	struct snd_soc_card *card = NULL;
	struct xr_asoc_machine_data *pdata = NULL;
	int ret = 0;
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *mievent;
	struct timespec64 curTime;
#endif

	AUD_LOG_INFO(AUD_SOC, "Sound card register begin");

	if (!pdev->dev.of_node) {
		AUD_LOG_ERR(AUD_SOC, "No platform supplied from device tree");
		return -EINVAL;
	}

	pdata = xr_asoc_machine_data_set(&pdev->dev);
	if (pdata == NULL) {
		AUD_LOG_ERR(AUD_SOC, "asoc machine data set failed");
		ret = -EINVAL;
		goto err;
	}

	card = xr_populate_snd_card_dailinks(&pdev->dev, pdata->snd_type, pdata->product_type);
	if (card == NULL) {
		AUD_LOG_ERR(AUD_SOC, "Card uninitialized");
		ret = -EINVAL;
		goto err;
	}

	card->dev = &pdev->dev;

	platform_set_drvdata(pdev, card);
	snd_soc_card_set_drvdata(card, pdata);
	ret = snd_soc_of_parse_card_name(card, "xring,model");
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "parse card name failed, err:%d", ret);
		goto err;
	}

	ret = xr_populate_dai_link_component_of_node(card);
	if (ret) {
		ret = -EPROBE_DEFER;
		AUD_LOG_ERR(AUD_SOC, "pop dai link component node, err:%d", ret);
		goto err;
	}

	ret = devm_snd_soc_register_card(&pdev->dev, card);
	if (ret == -EPROBE_DEFER) {
		AUD_LOG_INFO(AUD_SOC, "register card, err:%d", ret);
		xr_dai_component_check(card);
		ret = -EPROBE_DEFER;
		goto err;
	} else if (ret) {
		AUD_LOG_ERR(AUD_SOC, "snd_soc_register_card failed (%d)", ret);
		ret = -EPROBE_DEFER;
		goto err;
	} else
		AUD_LOG_INFO(AUD_SOC, "Sound card %s registered", card->name);

	return 0;
err:
#if IS_ENABLED(CONFIG_MIEV)
	if (ret != -EPROBE_DEFER) {
		AUD_LOG_DBG(AUD_SOC, "<%s><%d>: X, failed.non-DEFER skip sound card registration.\n", __func__, __LINE__);
		ktime_get_real_ts64(&curTime);
		mievent  = cdev_tevent_alloc(906001001);
		cdev_tevent_add_int(mievent, "CurrentTime", curTime.tv_sec);
		cdev_tevent_add_str(mievent, "Keyword", "sound_card_not_registered");
		cdev_tevent_write(mievent);
		cdev_tevent_destroy(mievent);
	}
#endif
	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_asoc_machine_remove(struct platform_device *pdev)
{
	struct snd_soc_card *card = platform_get_drvdata(pdev);

	snd_soc_unregister_card(card);
}
#else
static int xr_asoc_machine_remove(struct platform_device *pdev)
{
	struct snd_soc_card *card = platform_get_drvdata(pdev);

	snd_soc_unregister_card(card);
	return 0;
}
#endif

static struct platform_driver xr_asoc_snd_machine_driver = {
	.driver = {
		.name = DRV_NAME,
		.owner = THIS_MODULE,
		.pm = &snd_soc_pm_ops,
		.of_match_table = xr_asoc_snd_machine_of_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_asoc_machine_probe,
	.remove = xr_asoc_machine_remove,
};
int __init xr_asoc_machine_init(void)
{
	return platform_driver_register(&xr_asoc_snd_machine_driver);
}

void xr_asoc_machine_exit(void)
{
	platform_driver_unregister(&xr_asoc_snd_machine_driver);
}

MODULE_DESCRIPTION("ALSA SoC fk");
MODULE_LICENSE("Dual BSD/GPL");
MODULE_ALIAS("platform:" DRV_NAME);
MODULE_DEVICE_TABLE(of, xr_asoc_snd_machine_of_match);
