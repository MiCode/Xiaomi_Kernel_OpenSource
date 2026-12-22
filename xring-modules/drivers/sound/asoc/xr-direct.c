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

#include "xr-acore-api.h"
#include "xr-audio-cma.h"
#include "xr-audio-log.h"
#include "xr-direct.h"
#include "audio-trace.h"

#define DRV_NAME "xr-direct"

static struct snd_pcm_hardware xr_direct_hardware_playback = {
	.info =                 (SNDRV_PCM_INFO_MMAP |
				SNDRV_PCM_INFO_BLOCK_TRANSFER |
				SNDRV_PCM_INFO_MMAP_VALID |
				SNDRV_PCM_INFO_INTERLEAVED |
				SNDRV_PCM_INFO_PAUSE | SNDRV_PCM_INFO_RESUME),
	.formats =              (SNDRV_PCM_FMTBIT_S16_LE |
				SNDRV_PCM_FMTBIT_S24_LE |
				SNDRV_PCM_FMTBIT_S24_3LE |
				SNDRV_PCM_FMTBIT_S32_LE |
				SNDRV_PCM_FMTBIT_FLOAT_LE),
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

static struct xr_direct_pdata direct_pdata;

static void event_handler(uint16_t session_id, void *priv, struct rsp_payload payload)
{
	struct xr_direct *prtd = priv;
	struct snd_pcm_substream *substream = prtd->substream;
	struct rsp_payload ptrmem = payload;

	AUD_LOG_DBG_LIM(AUD_SOC, "opcode=%d,payload result=%d,buf_info result=%d",
		ptrmem.opCode, ptrmem.payload.result, ptrmem.payload.buf_info.result);
	if (payload.opCode == OP_PLAYBACK_COPY) {
		prtd->pcm_irq_pos += prtd->pcm_count;
		snd_pcm_period_elapsed(substream);
	}
}

static int xr_direct_playback_prepare(struct snd_pcm_substream *substream)
{
	int ret = 0;
	uint16_t bits_per_sample = 16;
	struct stream_format st_format = {0};
	struct share_mem smem = {0};
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;

	AUD_LOG_DBG(AUD_SOC, "session_id=0x%x format=%d", prtd->session_id, runtime->format);
	prtd->pcm_size = snd_pcm_lib_buffer_bytes(substream);
	prtd->pcm_count = snd_pcm_lib_period_bytes(substream);
	prtd->pcm_irq_pos = 0;
	/* rate and channels are sent to audio driver */
	prtd->samp_rate = runtime->rate;
	prtd->channel_mode = runtime->channels;
	st_format.codec_type = 0;

	switch (runtime->format) {
	case SNDRV_PCM_FORMAT_S32_LE:
		bits_per_sample = 32;
		break;
	case SNDRV_PCM_FORMAT_S24_LE:
		bits_per_sample = 32;
		st_format.codec_type = SNDRV_PCM_FORMAT_S24_LE;
		break;
	case SNDRV_PCM_FORMAT_S24_3LE:
		bits_per_sample = 24;
		break;
	case SNDRV_PCM_FORMAT_FLOAT_LE:
		bits_per_sample = 32;
		st_format.codec_type = SNDRV_PCM_FORMAT_FLOAT_LE;
		break;
	case SNDRV_PCM_FORMAT_S16_LE:
	default:
		bits_per_sample = 16;
		break;
	}
	st_format.samples = runtime->rate;
	st_format.channels = runtime->channels;
	st_format.bit_width = bits_per_sample;
	smem.p_addr = runtime->dma_addr;
	smem.vir_addr = runtime->dma_area;
	smem.periods_size = runtime->period_size;
	smem.periods_num = runtime->periods;
	ret = xr_acore_startup(prtd->session_id, st_format, smem);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "acore startup failed %d", ret);
	return ret;
}

static int xr_direct_playback_copy(struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, void __user *buf,
			 unsigned long bytes)
{
	int ret = 0;
	struct buf_blk p_buf;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;

	p_buf.vir_addr = runtime->dma_area + pos;
	p_buf.phy_addr = runtime->dma_addr + pos;
	p_buf.size = bytes;
	p_buf.result = 0;

	AUD_LOG_DBG_LIM(AUD_SOC, "write %lu bytes of buffer to adsp %p ", bytes, p_buf.vir_addr);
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

static int xr_direct_open(struct snd_soc_component *component, struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = NULL;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter");
#endif

	prtd = kzalloc(sizeof(struct xr_direct), GFP_KERNEL);
	if (prtd == NULL)
		return -ENOMEM;

	substream->wait_time = PCM_WAIT_TIME;
	prtd->substream = substream;
	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK)
		runtime->hw = xr_direct_hardware_playback;
	else {
		AUD_LOG_ERR(AUD_SOC, "Invalid Stream type %d", substream->stream);
		kfree(prtd);
		return -EINVAL;
	}

	runtime->private_data = prtd;

#ifdef ATRACE_MACRO
	AUD_TRACE("exit");
#endif

	return ret;
}

static int xr_direct_prepare(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream)
{
	int ret = 0;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter");
#endif

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK)
		ret = xr_direct_playback_prepare(substream);

#ifdef ATRACE_MACRO
	AUD_TRACE("exit");
#endif

	return ret;
}

static int xr_direct_copy(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream, int channel,
			 unsigned long pos, struct iov_iter *iter,
			 unsigned long bytes)
{
	int ret = 0;
	void __user *buf = iter->ubuf;

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK)
		ret = xr_direct_playback_copy(substream, channel, pos, buf, bytes);

	return ret;
}

static int xr_direct_memory_choice(uint16_t session_id)
{
	int ret = DIRECT_MEM;
	uint8_t stream_id = session_id & 0xFF;

	switch (stream_id) {
	case PCM_PLAYBACK_DIRECT_1:
	case PCM_PLAYBACK_USB_BITPLAY:
		ret = IOPERFECT_MEM;
		break;
	default:
		ret = DIRECT_MEM;
		break;
	};
	return ret;
}

static int xr_direct_hw_params(struct snd_soc_component *component,
			 struct snd_pcm_substream *substream,
			 struct snd_pcm_hw_params *params)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;
	struct snd_dma_buffer *dma_buf = &substream->dma_buffer;
	int mem_id = 0;

#ifdef ATRACE_MACRO
	AUD_TRACE("enter");
#endif

	prtd->session_id = get_session_id(substream);/*get session id*/
	//prtd->session_id = get_pcm_session_id(substream);/*get session id*/
	dma_buf->bytes = params_buffer_bytes(params);/*valid data size*/

	mem_id = xr_direct_memory_choice(prtd->session_id);
	if (mem_id == DIRECT_MEM) {
		if (dma_buf->bytes > DIRECT_MAX_SIZE) {
			AUD_LOG_ERR(AUD_SOC, "alloc memory failed: 0x%zx, 0x%x", dma_buf->bytes, DIRECT_MAX_SIZE);
			return -ENOMEM;
		}

		dma_buf->area = direct_pdata.direct_mem.area;
		dma_buf->addr = direct_pdata.direct_mem.addr;
	} else
		dma_buf->area = xr_audio_memory_alloc(mem_id, component->dev, &dma_buf->addr, dma_buf->bytes);

	if (dma_buf->area == NULL) {
		AUD_LOG_ERR(AUD_SOC, "alloc memory failed");
		return -ENOMEM;
	}
	snd_pcm_set_runtime_buffer(substream, &substream->dma_buffer);
	AUD_LOG_DBG(AUD_SOC, "sess_id=0x%x,bytes=%zu,addr= 0x%llx,area=0x%llx",
			prtd->session_id, runtime->dma_bytes,
			runtime->dma_addr, (uint64_t)runtime->dma_area);
	ret = xr_acore_register(prtd->session_id, (xr_acore_cb)event_handler, prtd);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_SOC, "acore register failed %d", ret);
		return ret;
	}

#ifdef ATRACE_MACRO
	AUD_TRACE("exit");
#endif

	return ret;
}

int xr_direct_trigger(struct snd_soc_component *component,
		       struct snd_pcm_substream *substream, int cmd)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;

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
			AUD_LOG_ERR(AUD_SOC, "trigger stop failed");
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

static snd_pcm_uframes_t xr_direct_pointer(struct snd_soc_component *component,
				     struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;

	if (prtd->pcm_irq_pos >= prtd->pcm_size)
		prtd->pcm_irq_pos = 0;
	//AUD_LOG_DBG_LIM(AUD_SOC, "pcm_irq_pos=%d", prtd->pcm_irq_pos);
	return bytes_to_frames(runtime, (prtd->pcm_irq_pos));
}

static int xr_direct_close(struct snd_soc_component *component,
		     struct snd_pcm_substream *substream)
{
	int ret = 0;
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct xr_direct *prtd = runtime->private_data;
	int mem_id = 0;

	AUD_LOG_DBG(AUD_SOC, "sess_id=0x%x,bytes=%zu,addr=0x%llx,area=0x%llx",
		prtd->session_id, runtime->dma_bytes,
		runtime->dma_addr, (uint64_t)runtime->dma_area);
	ret = xr_acore_unregister(prtd->session_id);
	/*free audio share memory*/
	mem_id = xr_direct_memory_choice(prtd->session_id);
	if (mem_id == DIRECT_MEM) {
		memset(direct_pdata.direct_mem.area - SMEM_HEAD_SIZE, 0, DIRECT_MAX_SIZE);
	} else
		xr_audio_memory_free(mem_id, component->dev, runtime->dma_bytes,
							runtime->dma_area, runtime->dma_addr);
	kfree(prtd);
	return ret;
}
static int xr_asoc_pcm_new(struct snd_soc_component *component,
			     struct snd_soc_pcm_runtime *rtd)
{
	return 0;
}

const struct snd_soc_component_driver xr_soc_direct_component = {
	.name			= DRV_NAME,
	.open			= xr_direct_open,
	.prepare		= xr_direct_prepare,
	.copy			= xr_direct_copy,
	.pointer		= xr_direct_pointer,
	.hw_params		= xr_direct_hw_params,
	.trigger		= xr_direct_trigger,
	.close			= xr_direct_close,
	.pcm_construct	= xr_asoc_pcm_new,
};

static int xr_direct_probe(struct platform_device *pdev)
{
	struct snd_dma_buffer *dma_buf = &direct_pdata.direct_mem;

	if (dma_buf->area == NULL) {
		dma_buf->area = xr_audio_memory_alloc(DIRECT_MEM, &pdev->dev, &dma_buf->addr, DIRECT_MAX_SIZE - SMEM_HEAD_SIZE);

		if (dma_buf->area == NULL) {
			AUD_LOG_ERR(AUD_SOC, "alloc memory failed");
			return -ENOMEM;
		}

		AUD_LOG_INFO(AUD_SOC, "bytes=0x%x, 0x%llx", DIRECT_MAX_SIZE, dma_buf->addr);
	}

	return snd_soc_register_component(&pdev->dev,
					&xr_soc_direct_component,
					NULL, 0);
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_direct_remove(struct platform_device *pdev)
{
	struct snd_dma_buffer *dma_buf = &direct_pdata.direct_mem;

	xr_audio_memory_free(DIRECT_MEM, &pdev->dev, DIRECT_MAX_SIZE - SMEM_HEAD_SIZE, dma_buf->area, dma_buf->addr);
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_direct_remove(struct platform_device *pdev)
{
	struct snd_dma_buffer *dma_buf = &direct_pdata.direct_mem;

	xr_audio_memory_free(DIRECT_MEM, &pdev->dev, DIRECT_MAX_SIZE - SMEM_HEAD_SIZE, dma_buf->area, dma_buf->addr);
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_direct_dt_match[] = {
	{.compatible = "xring,xr-direct-dsp"},
	{}
};
MODULE_DEVICE_TABLE(of, xr_direct_dt_match);

static struct platform_driver xr_direct_driver = {
	.driver = {
		.name = "xr-direct-dsp",
		.owner = THIS_MODULE,
		.of_match_table = xr_direct_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_direct_probe,
	.remove = xr_direct_remove,
};

int __init xr_direct_dsp_init(void)
{

	return platform_driver_register(&xr_direct_driver);
}

void xr_direct_dsp_exit(void)
{
	platform_driver_unregister(&xr_direct_driver);
}

MODULE_DESCRIPTION("Direct module platform driver");
MODULE_LICENSE("Dual BSD/GPL");
