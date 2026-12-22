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
#include "xr-acore-api.h"
#include "xr-audio-cma.h"
#include "xr-voip.h"
#include "xr-acore.h"
#ifdef CONFIG_XRING_SND_SOC_V3_0
#include "xr-audio-nne.h"
#endif
#define DRV_NAME "xr-voip"
static struct xr_voip voip_info[2];


static struct snd_pcm_hardware msm_voip_hardware = {
	.info =                 (SNDRV_PCM_INFO_MMAP |
				SNDRV_PCM_INFO_BLOCK_TRANSFER |
				SNDRV_PCM_INFO_MMAP_VALID |
				SNDRV_PCM_INFO_INTERLEAVED |
				SNDRV_PCM_INFO_PAUSE | SNDRV_PCM_INFO_RESUME),
	.formats =              (SNDRV_PCM_FMTBIT_S16_LE),
	.rates =                (SNDRV_PCM_RATE_8000 | SNDRV_PCM_RATE_16000 |
				SNDRV_PCM_RATE_32000 | SNDRV_PCM_RATE_48000),
	.rate_min =             8000,
	.rate_max =             48000,
	.channels_min =         1,
	.channels_max =         8,
	.buffer_bytes_max =     VOIP_MAX_Q_LEN * VOIP_MAX_PKT_SIZE,
	.period_bytes_min =     VOIP_MIN_PKT_SIZE,
	.period_bytes_max =     VOIP_MAX_PKT_SIZE,
	.periods_min =          VOIP_MIN_Q_LEN,
	.periods_max =          VOIP_MAX_Q_LEN,
	.fifo_size =            0,
};

static void voip_event_handler(uint16_t session_id, void *priv, struct rsp_payload payload)
{
	struct xr_voip *prtd = priv;
	struct snd_pcm_substream *substream = prtd->substream;
	struct rsp_payload ptrmem = payload;

	AUD_LOG_DBG_LIM(AUD_SOC, "ptrmem.opcode=%d,ptrmem.payload.result=%d,ptrmem.payload.buf_info.result=%d",
		ptrmem.opCode, ptrmem.payload.result, ptrmem.payload.buf_info.result);
	if ((payload.opCode == OP_PLAYBACK_COPY) || (payload.opCode == OP_CAPTURE_COPY)) {
		prtd->pcm_irq_pos += prtd->pcm_count;
		snd_pcm_period_elapsed(substream);
	}
}

static int xr_voip_dl_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	prtd->pcm_size = snd_pcm_lib_buffer_bytes(substream);
	prtd->pcm_count = snd_pcm_lib_period_bytes(substream);
	prtd->pcm_irq_pos = 0;
	/* rate and channels are sent to audio driver */
	prtd->samp_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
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
	prtd->bit_width = bits_per_sample;
	st_format.samples = runtime->rate;
	st_format.channels = runtime->channels;
	st_format.bit_width = bits_per_sample;
	st_format.codec_type = 0;
	smem.p_addr = runtime->dma_addr;
	smem.vir_addr = runtime->dma_area;
	smem.periods_size = runtime->period_size;
	smem.periods_num = runtime->periods;
	ret = xr_acore_startup(prtd->session_id, st_format, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
	return ret;
}

static int xr_voip_ul_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	struct buf_blk p_buf;

	prtd->pcm_size = snd_pcm_lib_buffer_bytes(substream);
	prtd->pcm_count = snd_pcm_lib_period_bytes(substream);
	prtd->pcm_irq_pos = 0;
	/* rate and channels are sent to audio driver */
	prtd->samp_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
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
	ret = xr_acore_startup(prtd->session_id, st_format, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
#ifdef CONFIG_XRING_SND_SOC_V3_0
	else {
		struct acore_stream *ac_strm = xr_acore_stream_get(prtd->session_id);

		xr_audio_nne_stream_load(ac_strm);
	}
#endif

	p_buf.vir_addr = runtime->dma_area;
	p_buf.phy_addr = runtime->dma_addr;
	p_buf.result = 0;
	p_buf.size = runtime->period_size * runtime->periods *
		runtime->channels * bits_per_sample / 8;
	ret = xr_acore_capture_copy(prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore capture copy failed %d", ret);
		return ret;
	}

	return ret;
}

static int xr_voip_dl_copy(struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, void __user *buf,
			 unsigned long bytes)
{
	int ret = 0;
	struct buf_blk p_buf;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	AUD_LOG_DBG_LIM(AUD_SOC, "channel = %d, pos = %lu, bytes = %lu", channel, pos, bytes);

	p_buf.vir_addr = runtime->dma_area + pos;
	p_buf.phy_addr = runtime->dma_addr + pos;
	p_buf.size = bytes;
	p_buf.result = 0;

	if (copy_from_user(p_buf.vir_addr, buf, bytes)) {
		ret = -EFAULT;
		AUD_LOG_ERR(AUD_SOC, "copy_from_user failed");
		return ret;
	}

	ret = xr_acore_playback_copy(prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore playback copy failed %d", ret);
		return ret;
	}
	return ret;
}

static int xr_voip_ul_copy(struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, void __user *buf,
			 unsigned long bytes)
{
	int ret = 0;
	struct buf_blk p_buf;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	AUD_LOG_DBG_LIM(AUD_SOC, "channel = %d, pos = %lu, bytes = %lu", channel, pos, bytes);

	p_buf.vir_addr = runtime->dma_area + pos;
	p_buf.phy_addr = runtime->dma_addr + pos;
	p_buf.size = bytes;
	p_buf.result = 0;

	if (copy_to_user(buf, p_buf.vir_addr, bytes)) {
		ret = -EFAULT;
		AUD_LOG_ERR(AUD_SOC, "copy_from_user failed");
		return ret;
	}
	ret = xr_acore_capture_copy(prtd->session_id, p_buf);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore capture copy failed %d", ret);
		return ret;
	}
	return ret;
}

static int xr_voip_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = NULL;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		prtd = &voip_info[0];
	} else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
		prtd = &voip_info[1];
	} else {
		AUD_LOG_ERR(AUD_SOC, "Invalid Stream type %d", substream->stream);
		return -EINVAL;
	}

	substream->wait_time = PCM_WAIT_TIME;
	prtd->substream = substream;
	runtime->hw = msm_voip_hardware;
	runtime->private_data = prtd;
	return ret;
}

static int xr_voip_prepare(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream)
{
	int ret = 0;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK)
		ret = xr_voip_dl_prepare(substream);
	else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE)
		ret = xr_voip_ul_prepare(substream);
	else
		AUD_LOG_DBG(AUD_SOC, "stream=%d", substream->stream);
	return ret;
}

static int xr_voip_copy(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, struct iov_iter *iter,
			 unsigned long bytes)
{
	int ret = 0;
	void __user *buf = iter->ubuf;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK)
		ret = xr_voip_dl_copy(substream, channel, pos, buf, bytes);
	else if (substream->stream == SNDRV_PCM_STREAM_CAPTURE)
		ret = xr_voip_ul_copy(substream, channel, pos, buf, bytes);
	else
		AUD_LOG_DBG(AUD_SOC, "stream=%d", substream->stream);
	return ret;
}

static int xr_voip_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;
	struct snd_dma_buffer *dma_buf = &substream->dma_buffer;

	prtd->session_id = get_voip_session_id(substream);/*get session id*/
	dma_buf->bytes = params_buffer_bytes(params);/*valid data size*/
	dma_buf->area = xr_audio_memory_alloc(PCM_MEM, component->dev, &dma_buf->addr, dma_buf->bytes);
	if (dma_buf->area == NULL) {
		AUD_LOG_ERR(AUD_SOC, "v_addr=0x%llx p_addr=0x%llx",
			(uint64_t)dma_buf->area, dma_buf->addr);
		return -ENOMEM;
	}
	snd_pcm_set_runtime_buffer(substream, &substream->dma_buffer);
	AUD_LOG_INFO(AUD_SOC, "sess_id=0x%x,bytes=%zu",
		prtd->session_id, runtime->dma_bytes);
	ret = xr_acore_register(prtd->session_id, (xr_acore_cb)voip_event_handler, prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}
	return ret;
}

int xr_voip_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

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

static snd_pcm_uframes_t xr_voip_pointer(struct snd_soc_component *component,
				     struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	if (prtd->pcm_irq_pos >= prtd->pcm_size)
		prtd->pcm_irq_pos = 0;

	return bytes_to_frames(runtime, (prtd->pcm_irq_pos));
}

static int xr_voip_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_voip *prtd = runtime->private_data;

	AUD_LOG_INFO(AUD_SOC, "sess_id=0x%x,bytes=%zu\n",
		prtd->session_id, runtime->dma_bytes);

	ret = xr_acore_unregister(prtd->session_id);

	/*free audio share memory*/
	xr_audio_memory_free(PCM_MEM, component->dev, runtime->dma_bytes,
						runtime->dma_area, runtime->dma_addr);

	return ret;
}
static int xr_asoc_voip_new(struct snd_soc_component *component,
			     struct snd_soc_pcm_runtime *rtd)
{
	return 0;
}

static int xr_voip_volume_get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = voip_info[0].volume;

	return 0;
}

static int xr_voip_volume_put(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	int volume_index = 0;

	volume_index = ucontrol->value.integer.value[0];
	ret = xr_acore_set_vol(voip_info[0].session_id, volume_index);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "set voip play vol failed");
	else
		voip_info[0].volume = volume_index;

	AUD_LOG_INFO(AUD_COMM, "current voip play volume = %d", voip_info[0].volume);
	return 1;
}

static const struct snd_kcontrol_new xr_audio_voip_controls[] = {
	SOC_SINGLE_EXT("voip volume", SND_SOC_NOPM, 0, VOLUME_VALUE_MAX, 0,
		xr_voip_volume_get, xr_voip_volume_put),
};

static int xr_voip_probe(struct snd_soc_component *component)
{
	snd_soc_add_component_controls(component, xr_audio_voip_controls,
		ARRAY_SIZE(xr_audio_voip_controls));

	return 0;
}

const struct snd_soc_component_driver xr_soc_voip_component = {
	.name			= DRV_NAME,
	.probe			= xr_voip_probe,
	.open			= xr_voip_open,
	.prepare		= xr_voip_prepare,
	.copy			= xr_voip_copy,
	.pointer		= xr_voip_pointer,
	.hw_params		= xr_voip_hw_params,
	.trigger		= xr_voip_trigger,
	.close			= xr_voip_close,
	.pcm_construct	= xr_asoc_voip_new,
};

static int xr_voip_dev_probe(struct platform_device *pdev)
{
	return snd_soc_register_component(&pdev->dev,
					&xr_soc_voip_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_voip_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_voip_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_voip_dt_match[] = {
	{.compatible = "xring,xr-voip-dsp"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_voip_dt_match);

static struct platform_driver xr_voip_driver = {
	.driver = {
		.name = "xr-voip-dsp",
		.owner = THIS_MODULE,
		.of_match_table = xr_voip_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_voip_dev_probe,
	.remove = xr_voip_dev_remove,
};

int __init xr_voip_dsp_init(void)
{

	return platform_driver_register(&xr_voip_driver);
}

void xr_voip_dsp_exit(void)
{
	platform_driver_unregister(&xr_voip_driver);
}

MODULE_DESCRIPTION("VOIP module platform driver");
MODULE_LICENSE("Dual BSD/GPL");

