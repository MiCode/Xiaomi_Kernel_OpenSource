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
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/timer.h>
#include <asm/dma.h>
#include <linux/dma-mapping.h>
#include <linux/io.h>
#include <linux/version.h>
#include <linux/of_device.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>

#include "xr-dai-fe.h"
#include "xr-acore-api.h"
#include "xr-audio-cma.h"
#include "xr-audio-log.h"

#include "xr-epu.h"
#define DRV_NAME "xr-epu"

struct xr_epu_volume g_epu_volume;

static struct snd_pcm_hardware xr_epu_hardware_playback = {
	.info =                 (SNDRV_PCM_INFO_MMAP |
				SNDRV_PCM_INFO_BLOCK_TRANSFER |
				SNDRV_PCM_INFO_MMAP_VALID |
				SNDRV_PCM_INFO_INTERLEAVED |
				SNDRV_PCM_INFO_PAUSE | SNDRV_PCM_INFO_RESUME),
	.formats =              (SNDRV_PCM_FMTBIT_S16_LE |
				SNDRV_PCM_FMTBIT_S24_LE |
				SNDRV_PCM_FMTBIT_S24_3LE |
				SNDRV_PCM_FMTBIT_S32_LE),
	.rates =                SNDRV_PCM_RATE_8000_384000,
	.rate_min =             8000,
	.rate_max =             384000,
	.channels_min =         1,
	.channels_max =         8,
	.buffer_bytes_max =     PLAYBACK_MAX_NUM_PERIODS *
				PLAYBACK_MAX_PERIOD_SIZE,
	.period_bytes_min =	PLAYBACK_MIN_PERIOD_SIZE,
	.period_bytes_max =     PLAYBACK_MAX_PERIOD_SIZE,
	.periods_min =          PLAYBACK_MIN_NUM_PERIODS,
	.periods_max =          PLAYBACK_MAX_NUM_PERIODS,
	.fifo_size =            0,
};

static int xr_epu_playback_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format strm_fmt = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_epu *prtd = runtime->private_data;

	AUD_LOG_DBG(AUD_SOC, "session_id=0x%x", prtd->session_id);
	/* rate and channels are sent to audio driver */
	prtd->samp_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
	strm_fmt.codec_type = 0;

	switch (runtime->format) {
	case SNDRV_PCM_FORMAT_S32_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_LE:
		bits_per_sample = 32;
		strm_fmt.codec_type = SNDRV_PCM_FORMAT_S24_LE;
		break;
	case SNDRV_PCM_FORMAT_S24_3LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_S16_LE:
	default:
		bits_per_sample = 16;
		break;
	}

	strm_fmt.samples = runtime->rate;
	strm_fmt.channels = runtime->channels;
	strm_fmt.bit_width = bits_per_sample;

	/* data stream bypass ap */
	smem.p_addr = 0;
	smem.vir_addr = NULL;

	ret = xr_acore_startup(prtd->session_id, strm_fmt, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
	return ret;
}

static int xr_epu_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_epu *prtd = NULL;

	prtd = kzalloc(sizeof(struct xr_epu), GFP_KERNEL);
	if (prtd == NULL)
		return -ENOMEM;

	substream->wait_time = PCM_WAIT_TIME;
	prtd->substream = substream;
	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		runtime->hw = xr_epu_hardware_playback;
	} else {
		AUD_LOG_ERR(AUD_SOC, "Invalid Stream type %d", substream->stream);
		kfree(prtd);
		return -EINVAL;
	}

	runtime->private_data = prtd;
	return ret;
}

int xr_epu_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_epu *prtd = runtime->private_data;

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
	case SNDRV_PCM_TRIGGER_RESUME:
	case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:
		ret = xr_acore_trigger(prtd->session_id, OP_START);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "trigger start failed");
		break;
	case SNDRV_PCM_TRIGGER_STOP:
		ret = xr_acore_trigger(prtd->session_id, OP_STOP);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "trigger start failed");
		break;
	case SNDRV_PCM_TRIGGER_SUSPEND:
	case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
		ret = xr_acore_trigger(prtd->session_id, OP_PAUSE);
		if (ret < 0)
			AUD_LOG_ERR(AUD_SOC, "trigger pause failed");
		break;
	default:
		ret = -EINVAL;
		break;
	}
	return ret;
}

static int xr_epu_prepare(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream)
{
	int ret = 0;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		ret = xr_epu_playback_prepare(substream);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_SOC, "epu prepare failed %d", ret);
			return ret;
		}
	}

	ret = xr_epu_trigger(component, substream, SNDRV_PCM_TRIGGER_START);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "epu trigger start failed %d", ret);
		return ret;
	}

	return ret;
}

static int xr_epu_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_epu *prtd = runtime->private_data;

	ret = get_epu_session_id(substream);/*get session id*/
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "get epu session fail");
		return -EINVAL;
	}

	prtd->session_id = ret;
	g_epu_volume.session_id = prtd->session_id;

	ret = xr_acore_register(prtd->session_id, NULL, prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}
	return ret;
}

static int xr_epu_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_epu *prtd = runtime->private_data;

	AUD_LOG_DBG(AUD_SOC, "sess_id=0x%x", prtd->session_id);
	ret = xr_acore_unregister(prtd->session_id);
	kfree(prtd);

	return ret;
}

static int xr_dpin_volume_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = g_epu_volume.dpin_volume;

	return 0;
}

static int xr_dpin_volume_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int volume_index = 0;

	volume_index = ucontrol->value.integer.value[0];
	ret = xr_acore_set_vol(g_epu_volume.session_id, volume_index);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "set dpin vol failed");
	else
		g_epu_volume.dpin_volume = volume_index;

	AUD_LOG_INFO(AUD_SOC, "current dpin volume: %d", g_epu_volume.dpin_volume);
	return 1;
}


static const struct snd_kcontrol_new xr_audio_dpin_controls[] = {
	SOC_SINGLE_EXT("Dpin Volume", SND_SOC_NOPM, 0, VOLUME_VALUE_MAX, 0,
		xr_dpin_volume_get, xr_dpin_volume_put),
};

static int xr_epu_component_probe(struct snd_soc_component *component)
{
	snd_soc_add_component_controls(component, xr_audio_dpin_controls,
		ARRAY_SIZE(xr_audio_dpin_controls));

	return 0;
}

const struct snd_soc_component_driver xr_epu_soc_component = {
	.name			= DRV_NAME,
	.probe			= xr_epu_component_probe,
	.open			= xr_epu_open,
	.prepare		= xr_epu_prepare,
	.hw_params		= xr_epu_hw_params,
	.trigger		= xr_epu_trigger,
	.close			= xr_epu_close,
};

static int xr_epu_probe(struct platform_device *pdev)
{
	return snd_soc_register_component(&pdev->dev,
					&xr_epu_soc_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_epu_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_epu_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_epu_dt_match[] = {
	{.compatible = "xring,xr-epu"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_epu_dt_match);

static struct platform_driver xr_epu_driver = {
	.driver = {
		.name = "xr-epu",
		.owner = THIS_MODULE,
		.of_match_table = xr_epu_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_epu_probe,
	.remove = xr_epu_remove,
};

int __init xr_epu_init(void)
{
	return platform_driver_register(&xr_epu_driver);
}

void xr_epu_exit(void)
{
	platform_driver_unregister(&xr_epu_driver);
}

MODULE_DESCRIPTION("Epu module platform driver");
MODULE_LICENSE("Dual BSD/GPL");
