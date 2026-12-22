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
#include <linux/version.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/timer.h>
#include <asm/dma.h>
#include <linux/dma-mapping.h>
#include <linux/io.h>
#include <linux/of_device.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>
#include "xr-audio-log.h"
#include "xr-audio-cma.h"
#include "xr-acore-api.h"
#include "xr-hf.h"
#include "xr-acore.h"
#ifdef CONFIG_XRING_SND_SOC_V3_0
#include "xr-audio-nne.h"
#endif

#define DRV_NAME "xr-hf"

#define PLAYBACK_MIN_NUM_PERIODS    0
#define PLAYBACK_MAX_NUM_PERIODS    8
#define PLAYBACK_MAX_PERIOD_SIZE    122880
#define PLAYBACK_MIN_PERIOD_SIZE    0
#define CAPTURE_MIN_NUM_PERIODS     2
#define CAPTURE_MAX_NUM_PERIODS     8
#define CAPTURE_MAX_PERIOD_SIZE     122880
#define CAPTURE_MIN_PERIOD_SIZE     16
static struct snd_pcm_hardware xr_hf_hardware_capture = {
	.info =             (SNDRV_PCM_INFO_MMAP |
						SNDRV_PCM_INFO_BLOCK_TRANSFER |
						SNDRV_PCM_INFO_MMAP_VALID |
						SNDRV_PCM_INFO_INTERLEAVED |
						SNDRV_PCM_INFO_PAUSE | SNDRV_PCM_INFO_RESUME),
	.formats =			(SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
	.rates =			SNDRV_PCM_RATE_8000_384000,
	.rate_min =			8000,
	.rate_max =			384000,
	.channels_min =		1,
	.channels_max =		4,
	.buffer_bytes_max = CAPTURE_MAX_NUM_PERIODS * CAPTURE_MAX_PERIOD_SIZE,
	.period_bytes_min = CAPTURE_MIN_PERIOD_SIZE,
	.period_bytes_max = CAPTURE_MAX_PERIOD_SIZE,
	.periods_min =		CAPTURE_MIN_NUM_PERIODS,
	.periods_max =		CAPTURE_MAX_NUM_PERIODS,
	.fifo_size =		0,
};
static struct snd_pcm_hardware xr_hf_hardware_playback = {
	.info =             (SNDRV_PCM_INFO_MMAP |
						SNDRV_PCM_INFO_BLOCK_TRANSFER |
						SNDRV_PCM_INFO_MMAP_VALID |
						SNDRV_PCM_INFO_INTERLEAVED |
						SNDRV_PCM_INFO_PAUSE | SNDRV_PCM_INFO_RESUME),
	.formats =          (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
	.rates =			SNDRV_PCM_RATE_8000_384000,
	.rate_min =			8000,
	.rate_max =			384000,
	.channels_min =		1,
	.channels_max =		8,
	.buffer_bytes_max = PLAYBACK_MAX_NUM_PERIODS * PLAYBACK_MAX_PERIOD_SIZE,
	.period_bytes_min =	PLAYBACK_MIN_PERIOD_SIZE,
	.period_bytes_max = PLAYBACK_MAX_PERIOD_SIZE,
	.periods_min =		PLAYBACK_MIN_NUM_PERIODS,
	.periods_max =		PLAYBACK_MAX_NUM_PERIODS,
	.fifo_size =		0,
};

static struct xr_hf hf_info[2];

static int xr_hf_volume_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = hf_info[0].volume;

	return 0;
}

static int xr_hf_volume_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int volume_index = 0;

	volume_index = ucontrol->value.integer.value[0];
	ret = xr_acore_set_vol(hf_info[0].session_id, volume_index);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "set hfp play vol failed");
	else
		hf_info[0].volume = volume_index;

	AUD_LOG_INFO(AUD_COMM, "current hfp play volume = %d", hf_info[0].volume);
	return 1;
}

static int xr_hf_ul_mute_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = hf_info[1].mute;

	return 0;
}

static int xr_hf_ul_mute_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	uint8_t mute = 0;

	mute = ucontrol->value.integer.value[0];
	if ((mute == false) || (mute == true)) {
		ret = xr_acore_set_mute(hf_info[1].session_id, mute);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "fk acore set ul mute failed");
		else
			hf_info[1].mute = mute;
	} else {
		AUD_LOG_ERR(AUD_COMM, "hfp ul mute value invalid, mute %d", mute);
	}

	AUD_LOG_INFO(AUD_COMM, "current hfp ul mute = %d", hf_info[1].mute);
	return 1;
}

static const struct snd_kcontrol_new xr_audio_hf_controls[] = {
	SOC_SINGLE_EXT("HF_CLIENT VOLUME", SND_SOC_NOPM, 0, VOLUME_VALUE_MAX, 0,
		xr_hf_volume_get, xr_hf_volume_put),
	SOC_SINGLE_EXT("HF_CLIENT UL MUTE", SND_SOC_NOPM, 0, 1, 0,
		xr_hf_ul_mute_get, xr_hf_ul_mute_put),
};

static int xr_hf_probe(struct snd_soc_component *component)
{
	snd_soc_add_component_controls(component, xr_audio_hf_controls,
		ARRAY_SIZE(xr_audio_hf_controls));

	return 0;
}

static int xr_hf_playback_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = runtime->private_data;

	/* rate and channels are sent to audio driver */
	prtd->sample_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
	switch (runtime->format) {
	case SNDRV_PCM_FORMAT_S32_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_3LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_S16_LE:
	default:
		bits_per_sample = 16;
		break;
	}
	prtd->bit_width = bits_per_sample;
	st_format.samples = runtime->rate;
	st_format.channels = runtime->channels;
	st_format.bit_width = bits_per_sample;
	st_format.codec_type = 0;

	ret = xr_acore_startup(prtd->session_id, st_format, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
	return ret;
}
static int xr_hf_capture_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = runtime->private_data;

	/* rate and channels are sent to audio driver */
	prtd->sample_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
	switch (runtime->format) {
	case SNDRV_PCM_FORMAT_S32_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_3LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_S16_LE:
	default:
		bits_per_sample = 16;
		break;
	}
	prtd->bit_width = bits_per_sample;
	st_format.samples = runtime->rate;
	st_format.channels = runtime->channels;
	st_format.bit_width = bits_per_sample;
	st_format.codec_type = 0;

	ret = xr_acore_startup(prtd->session_id, st_format, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
#ifdef CONFIG_XRING_SND_SOC_V3_0
	else {
		struct acore_stream *ac_strm = xr_acore_stream_get(prtd->session_id);

		xr_audio_nne_stream_load(ac_strm);
	}
#endif

	return ret;
}

static int xr_hf_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = NULL;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		runtime->hw = xr_hf_hardware_playback;
		prtd = &hf_info[0];
	} else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
		runtime->hw = xr_hf_hardware_capture;
		prtd = &hf_info[1];
	} else {
		AUD_LOG_ERR(AUD_SOC, "unsupported stream type %d\n", substream->stream);
		return -EINVAL;
	}

	prtd->substream = substream;
	runtime->private_data = prtd;
	return 0;
}

static int xr_hf_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = runtime->private_data;

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
	case SNDRV_PCM_TRIGGER_RESUME:
	case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:
		ret = xr_acore_trigger(prtd->session_id, OP_START);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "acore trigger failed");
		break;
	case SNDRV_PCM_TRIGGER_STOP:
		ret = xr_acore_trigger(prtd->session_id, OP_STOP);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "acore trigger failed");
		break;
	case SNDRV_PCM_TRIGGER_SUSPEND:
	case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
		ret = xr_acore_trigger(prtd->session_id, OP_PAUSE);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "acore trigger failed");
		break;
	default:
		ret = -EINVAL;
		break;
	}
	return ret;
}

static int xr_hf_prepare(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream)
{
	int ret = 0;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		ret = xr_hf_playback_prepare(substream);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_SOC, "hf playback prepare failed %d", ret);
			return ret;
		}
	} else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
		ret = xr_hf_capture_prepare(substream);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_SOC, "hf capture prepare failed %d", ret);
			return ret;
		}
	} else
		AUD_LOG_DBG(AUD_SOC, "stream=%d", substream->stream);

	ret = xr_hf_trigger(component, substream, SNDRV_PCM_TRIGGER_START);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "hf trigger start failed %d", ret);
		return ret;
	}

	return ret;
}

static int xr_hf_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = runtime->private_data;

	prtd->session_id = get_hf_session_id(substream);

	ret = xr_acore_register(prtd->session_id, NULL, prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}
	return ret;
}

static int xr_hf_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_hf *prtd = runtime->private_data;

	AUD_LOG_INFO(AUD_SOC, "sess_id=0x%x,bytes=%zu\n",
		prtd->session_id, runtime->dma_bytes);
	ret = xr_acore_unregister(prtd->session_id);
	return ret;
}

static int xr_asoc_hf_new(struct snd_soc_component *component,
			     struct snd_soc_pcm_runtime *rtd)
{
	return 0;
}

const struct snd_soc_component_driver xr_soc_hf_component = {
	.name			= DRV_NAME,
	.probe			= xr_hf_probe,
	.open			= xr_hf_open,
	.prepare		= xr_hf_prepare,
	.hw_params		= xr_hf_hw_params,
	.trigger		= xr_hf_trigger,
	.close			= xr_hf_close,
	.pcm_construct	= xr_asoc_hf_new,
};
static int xr_hf_pcm_probe(struct platform_device *pdev)
{
	return snd_soc_register_component(&pdev->dev,
					&xr_soc_hf_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_hf_pcm_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_hf_pcm_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_hf_dt_match[] = {
	{.compatible = "xring,xr-hf-dsp"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_hf_dt_match);
static struct platform_driver xr_hf_driver = {
	.driver = {
		.name = "xr-hf-dsp",
		.owner = THIS_MODULE,
		.of_match_table = xr_hf_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_hf_pcm_probe,
	.remove = xr_hf_pcm_remove,
};
int __init xr_hf_dsp_init(void)
{
	return platform_driver_register(&xr_hf_driver);
}
void xr_hf_dsp_exit(void)
{
	platform_driver_unregister(&xr_hf_driver);
}
MODULE_DESCRIPTION("HF module platform driver");
MODULE_LICENSE("Dual BSD/GPL");

