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
#include <linux/module.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/bitops.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/of_device.h>
#include <linux/version.h>
#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/soc.h>
#include <sound/pcm_params.h>
#include <sound/asound.h>
#include "adsp_boot_driver.h"
#include "xr-acore-define.h"
#include "xr-dai-be.h"
#include "xr-dai-fe.h"
#include "xr-acore-api.h"

#include "xr-audio-usb.h"
#include "xr-audio-log.h"
#include "xr-i2s-drv.h"

enum port_func_mode {
	PORT_FUNC_PHONE = 0,
	PORT_FUNC_PAD,
	PORT_FUNC_MAX,
};

/************************************** DP EDID CTRL BEGIN *********************************************/
/*DP audio block_info form display driver*/
int get_audio_edid_blk_size(struct xr_disp_audio_edid_blk *blk)
{
	blk->audio_data_blk_size = sizeof(u8)*CTA_AUDIO_DATA_BLOCK_SIZE;
	blk->spk_alloc_data_blk_size = sizeof(u8)*CTA_SPEAKER_ALLOCATION_DATA_BLOCK_SIZE;
	return 0;
}

int get_audio_edid_blk(struct dp_audio_cta_blk *dp_blk)
{
	int ret = 0;

	ret  = dp_get_audio_cta_blk(dp_blk);
	if (ret < 0) {
		AUD_LOG_INFO(AUD_SOC, "get audio cta blk failed");
		return -EINVAL;
	}
	return ret;
}

static int xr_disp_edid_ctl_info(struct snd_kcontrol *kcontrol,
			struct snd_ctl_elem_info *uinfo)
{
	int ret = 0;
	struct xr_disp_audio_edid_blk edid_blk;

	memset(&edid_blk, 0x0, sizeof(struct xr_disp_audio_edid_blk));

	ret  = get_audio_edid_blk_size(&edid_blk);
	if (ret >= 0) {
		uinfo->type = SNDRV_CTL_ELEM_TYPE_BYTES;
		uinfo->count = edid_blk.audio_data_blk_size + edid_blk.spk_alloc_data_blk_size;
	}
	return ret;
}

static int xr_disp_edid_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	int ret = 0;
	struct xr_disp_audio_edid_blk edid_blk;

	memset(&edid_blk, 0x0, sizeof(struct xr_disp_audio_edid_blk));
	/*get blk size*/

	get_audio_edid_blk_size(&edid_blk);
	ret  = get_audio_edid_blk(&edid_blk.dp_blk);
	if (ret >= 0) {
		memcpy(ucontrol->value.bytes.data,
		       &edid_blk.dp_blk.audio_data_blk,
		       edid_blk.audio_data_blk_size);
		memcpy((ucontrol->value.bytes.data +
		       edid_blk.audio_data_blk_size),
		       &edid_blk.dp_blk.spk_alloc_data_blk,
		       edid_blk.spk_alloc_data_blk_size);
	}
		AUD_LOG_DBG(AUD_SOC, "audio_data_blk:%d,%d, spk_alloc_data_blk:%d, %d",
			edid_blk.dp_blk.audio_data_blk[0],
			edid_blk.dp_blk.audio_data_blk[1],
			edid_blk.dp_blk.spk_alloc_data_blk[0],
			edid_blk.dp_blk.spk_alloc_data_blk[1]);
		AUD_LOG_DBG(AUD_SOC, "data_blk_size:%d, spk_alloc_data_blk_size:%d",
			edid_blk.audio_data_blk_size,
			edid_blk.spk_alloc_data_blk_size);
	return 0;
}

/*DP block info kctl*/
static const struct snd_kcontrol_new xr_disp_codec_rx_controls[] = {
	{
		.access = SNDRV_CTL_ELEM_ACCESS_READ |
			  SNDRV_CTL_ELEM_ACCESS_VOLATILE,
		.iface  = SNDRV_CTL_ELEM_IFACE_PCM,
		.name   = "Display Port EDID",
		.info   = xr_disp_edid_ctl_info,
		.get    = xr_disp_edid_get,
	},
};

/************************************** DP EDID CTRL END *********************************************/


/* Default configuration of audio interface device */
static struct dai_format aud_port_dev_cfg[XR_AUDIO_PORT_MAX] = {
	[XR_I2S0_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S0_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S1_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S1_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S2_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S2_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S3_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S3_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S4_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S4_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S5_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S5_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S6_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S6_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S7_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S7_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S8_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S8_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S7_8_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_16, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S7_8_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_16, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	/* for DP */
	[XR_I2S9_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	/* AUDIF */
	[XR_I2S10_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S10_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S11_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S11_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S12_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S12_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S13_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S13_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S14_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S14_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},

	[XR_I2S15_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S15_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},

	[XR_I2S16_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S17_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},

	[XR_PDM] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_PDM1] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_PDM2] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_VAD_PDM3] = {PORT_RATE_16KHZ, PORT_BITS_16, PORT_CHANNELS_4, PCM_FORMAT_S16_LE, PORT_MASTER, 0},

	[XR_AUDIO_USB_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2,
		PCM_FORMAT_S16_LE},
	[XR_AUDIO_USB_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_1,
		PCM_FORMAT_S16_LE},

	[XR_AUDIO_PCIE_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_1},
	[XR_AUDIO_PCIE_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_1},

	[XR_AUDIO_PROXY_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_AUDIO_PROXY_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_2, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
};

static struct dai_format aud_port_dev_cfg_pad_diff[XR_AUDIO_PORT_MAX] = {
	[XR_I2S7_RX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_8, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
	[XR_I2S7_TX] = {PORT_RATE_48KHZ, PORT_BITS_16, PORT_CHANNELS_8, PCM_FORMAT_S16_LE, PORT_MASTER, 0},
};


struct dai_format *xr_aif_dev_cfg_get(int id)
{
	int snd_type;

	if (id >= XR_AUDIO_PORT_MAX)
		return NULL;

	snd_type = get_device_snd_type();

	if (snd_type == SND_TYPE_PAD) {
		for (int i = 0; i < XR_AUDIO_PORT_MAX; i++) {
			if (aud_port_dev_cfg_pad_diff[i].channels != 0)
				aud_port_dev_cfg[i].channels = aud_port_dev_cfg_pad_diff[i].channels;
		}
	}

	return (struct dai_format *)&aud_port_dev_cfg[id];
}

void adsp_be_port_info_set(int be_port, int smp,
	int bit_w, int ch, int fmt, int mode, int offset,
	int cmask, int loop_type)
{
	struct dai_format *be_port_info;

	be_port_info = xr_aif_dev_cfg_get(be_port);
	be_port_info->samples = smp;
	be_port_info->bit_width = bit_w;
	be_port_info->channels = ch;
	be_port_info->pcm_fmt = fmt;
	be_port_info->ms_mode = mode;
	be_port_info->tdm_frame_offset = offset;
	be_port_info->cmask = cmask;
	be_port_info->loop_type = loop_type;
	AUD_LOG_INFO(AUD_SOC, "port info set done.");
}

/* define backend route of audio port device about i2s.
 * Note: Add routes according to actual needs. Redundant routing
 *       will increase query time during path configuration.
 */
static const struct snd_soc_dapm_route audio_i2s_route_phone[] = {
	/* playback route */
	{"XR_I2S0 Playback", NULL, "XR_I2S0_RX"},
	{"XR_I2S1 Playback", NULL, "XR_I2S1_RX"},
	{"XR_I2S2 Playback", NULL, "XR_I2S2_RX"},
	{"XR_I2S6 Playback", NULL, "XR_I2S6_RX"},
	/*I2S9 for DP*/
	{"XR_I2S9 Playback", NULL, "XR_I2S9_RX"},
	{"XR_I2S10 Playback", NULL, "XR_I2S10_RX"},
	{"XR_I2S11 Playback", NULL, "XR_I2S11_RX"},
	{"XR_I2S13 Playback", NULL, "XR_I2S13_RX"},
	/* capture route */
	{"XR_I2S0_TX", NULL, "XR_I2S0 Capture"},
	{"XR_I2S2_TX", NULL, "XR_I2S2 Capture"},
	{"XR_I2S10_TX", NULL, "XR_I2S10 Capture"},
	{"XR_PDM", NULL, "XR_PDM Capture"},
#ifdef XR_HT_V3
	{"XR_I2S7 Playback", NULL, "XR_I2S7_RX"},
	{"XR_I2S3_TX", NULL, "XR_I2S3 Capture"},
	{"XR_I2S6_TX", NULL, "XR_I2S6 Capture"},
	{"XR_I2S7_TX", NULL, "XR_I2S7 Capture"},
	{"XR_I2S11_TX", NULL, "XR_I2S11 Capture"},
	{"XR_PDM1", NULL, "XR_PDM1 Capture"},
#endif
	{"XR_VAD_PDM3", NULL, "XR_VAD_PDM3 Capture"},
	{"XR_AUDIO_PROXY Playback", NULL, "XR_AUDIO_PROXY_RX"},
	{"XR_AUDIO_PROXY_TX", NULL, "XR_AUDIO_PROXY Capture"},
};

static const struct snd_soc_dapm_route audio_i2s_route_pad[] = {
	/* playback route */
	{"XR_I2S0 Playback", NULL, "XR_I2S0_RX"},
	{"XR_I2S2 Playback", NULL, "XR_I2S2_RX"},
	{"XR_I2S7 Playback", NULL, "XR_I2S7_RX"},
	{"XR_I2S9 Playback", NULL, "XR_I2S9_RX"},
	{"XR_I2S11 Playback", NULL, "XR_I2S11_RX"},
	/* capture route */
	{"XR_I2S0_TX", NULL, "XR_I2S0 Capture"},
	{"XR_I2S2_TX", NULL, "XR_I2S2 Capture"},
	{"XR_PDM", NULL, "XR_PDM Capture"},
	{"XR_VAD_PDM3", NULL, "XR_VAD_PDM3 Capture"},
	{"XR_AUDIO_PROXY Playback", NULL, "XR_AUDIO_PROXY_RX"},
	{"XR_AUDIO_PROXY_TX", NULL, "XR_AUDIO_PROXY Capture"},
};



static int xr_aud_i2s_dai_probe(struct snd_soc_dai *dai)
{
	struct snd_soc_dapm_context *dapm;
	int snd_type;

	snd_type = get_device_snd_type();
	dapm = snd_soc_component_get_dapm(dai->component);

	switch (snd_type) {
	case SND_TYPE_PAD:
		snd_soc_dapm_add_routes(dapm, audio_i2s_route_pad,
			ARRAY_SIZE(audio_i2s_route_pad));
		break;
	case SND_TYPE_PHONE:
	default:
		snd_soc_dapm_add_routes(dapm, audio_i2s_route_phone,
			ARRAY_SIZE(audio_i2s_route_phone));
		break;
	}

	return 0;
}

static int xr_aud_i2s_dai_remove(struct snd_soc_dai *dai)
{
	return 0;
}

static void xr_audio_i2s_cpu_cb(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	void *vir_addr;

	AUD_LOG_DBG_LIM(AUD_SOC, "cb");

	vir_addr = drv_p->rx_addr + (atomic_read(&drv_p->read) % drv_p->buf_nums)
		* drv_p->p_buf_len;
	drv_p->ops->read(drv_p, vir_addr, drv_p->fifo_dma_addr, drv_p->p_buf_len);

	if (drv_p->i2s_cb)
		drv_p->i2s_cb(drv_p->priv);

	atomic_inc(&drv_p->read);
}

static void xr_audio_i2s_dma_cb(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;

	AUD_LOG_DBG_LIM(AUD_SOC, "cb");

	if (drv_p->i2s_cb)
		drv_p->i2s_cb(drv_p->priv);
}

static int xr_aud_i2s_open(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	int ret;

	AUD_LOG_DBG(AUD_SOC, "i2s_open: i2s open");

	if ((!drv_p) || (!drv_p->ops) || (!drv_p->ops->startup))
		return -1;

	atomic_set(&drv_p->read, 0);

	if (!drv_p->dma_p->use_dma)
		ret = drv_p->ops->startup(xr_audio_i2s_cpu_cb, (void *)drv_p);
	else
		ret = drv_p->ops->startup(xr_audio_i2s_dma_cb, (void *)drv_p);

	AUD_LOG_DBG(AUD_SOC, "i2s_open: i2s open end.");

	return ret;
}

int xr_aud_i2s_dai_startup(struct snd_pcm_substream *substream,
		struct snd_soc_dai *dai)
{
	AUD_LOG_DBG(AUD_SOC, "name=%s stream=%d number=%d port_id=%d",
		substream->name, substream->stream, substream->number, dai->id);
	return 0;
}

int xr_aud_i2s_dai_trigger(struct snd_pcm_substream *substream, int cmd,
		struct snd_soc_dai *dai)
{
	int ret = 0;
	int port_id = dai->id;

	if (port_id != XR_I2S16_TX)
		return 0;

	AUD_LOG_DBG(AUD_SOC, "name=%s stream=%d number=%d port_id=%d",
		substream->name, substream->stream, substream->number, port_id);

	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:

		xr_aud_i2s_open((void *)i2s_p);

		if ((!i2s_p->ops->trigger_start) || (!i2s_p->ops->read))
			return -1;

		ret = i2s_p->ops->trigger_start((void *)i2s_p);
		break;
	case SNDRV_PCM_TRIGGER_STOP:
		if ((!i2s_p->ops->trigger_stop) || (!i2s_p->ops->shutdown))
			return -1;
		ret = i2s_p->ops->trigger_stop((void *)i2s_p);
		mdelay(20);
		ret = i2s_p->ops->shutdown((void *)i2s_p);
		break;
	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

void xr_aud_i2s_dai_shutdown(struct snd_pcm_substream *substream,
		struct snd_soc_dai *dai)
{
	int port_id = dai->id;

	AUD_LOG_DBG(AUD_SOC, "name=%s stream=%d number=%d port_id=%d",
		substream->name, substream->stream, substream->number, port_id);
}

int xr_aud_i2s_dai_hw_params(struct snd_pcm_substream *substream,
	struct snd_pcm_hw_params *hw_params, struct snd_soc_dai *dai)
{
	AUD_LOG_DBG(AUD_SOC, "number=%d", substream->number);
	return 0;
}

int xr_aud_i2s_dai_hw_free(struct snd_pcm_substream *substream,
	struct snd_soc_dai *dai)
{
	struct dai_format *aif_cfg = NULL;
	struct dp_audio_fmt_info fmt_info;
	int port_id = dai->id;
	int ret = 0;

	if (port_id != XR_I2S9_RX) {
		AUD_LOG_DBG(AUD_SOC, "number=%d", substream->number);
		return 0;
	}

	memset(&fmt_info, 0x0, sizeof(struct dp_audio_fmt_info));

	aif_cfg = xr_aif_dev_cfg_get(dai->id);

	if (aif_cfg == NULL) {
		AUD_LOG_INFO(AUD_SOC, "dai id (%d), use default value", dai->id);
		fmt_info.ch_num = PORT_CHANNELS_2;
		fmt_info.bit_width = PORT_BITS_16;
		fmt_info.samp_rate = PORT_RATE_48KHZ;
	} else {
		fmt_info.ch_num = aif_cfg->channels;
		fmt_info.bit_width = aif_cfg->bit_width;
		fmt_info.samp_rate = aif_cfg->samples;
	}

	ret = dp_enable_audio(&fmt_info, false);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "disable DP devices failed");

	return ret;
}

int xr_aud_i2s_dai_prepare(struct snd_pcm_substream *substream,
	struct snd_soc_dai *dai)
{
	struct dai_format *aif_cfg = NULL;
	struct dp_audio_fmt_info fmt_info;
	int port_id = dai->id;
	int ret = 0;

	if (port_id != XR_I2S9_RX) {
		AUD_LOG_DBG(AUD_SOC, "number=%d", substream->number);
		return 0;
	}

	memset(&fmt_info, 0x0, sizeof(struct dp_audio_fmt_info));

	aif_cfg = xr_aif_dev_cfg_get(dai->id);

	if (aif_cfg == NULL) {
		AUD_LOG_INFO(AUD_SOC, "dai id (%d), use default value", dai->id);
		fmt_info.ch_num = PORT_CHANNELS_2;
		fmt_info.bit_width = PORT_BITS_16;
		fmt_info.samp_rate = PORT_RATE_48KHZ;
	} else {
		fmt_info.ch_num = aif_cfg->channels;
		fmt_info.bit_width = aif_cfg->bit_width;
		fmt_info.samp_rate = aif_cfg->samples;
	}
	AUD_LOG_DBG(AUD_SOC, "ch_num (%d), bit_width (%d),samp_rate (%d)", fmt_info.ch_num, fmt_info.bit_width, fmt_info.samp_rate);

	ret = dp_enable_audio(&fmt_info, true);
	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "disable DP devices failed");

	return ret;
}

int xr_aud_i2s_dai_set_fmt(struct snd_soc_dai *dai, unsigned int fmt)
{
	AUD_LOG_DBG(AUD_SOC, "fmt=%d", fmt);
	return 0;
}

static struct snd_soc_dai_ops xr_aud_i2s_dai_ops = {
	.probe = xr_aud_i2s_dai_probe,
	.remove = xr_aud_i2s_dai_remove,
	.startup	= xr_aud_i2s_dai_startup,
	.prepare	= xr_aud_i2s_dai_prepare,
	.hw_params	= xr_aud_i2s_dai_hw_params,
	.hw_free	= xr_aud_i2s_dai_hw_free,
	.set_fmt	= xr_aud_i2s_dai_set_fmt,
	.shutdown	= xr_aud_i2s_dai_shutdown,
	.trigger    = xr_aud_i2s_dai_trigger,
};

static struct snd_soc_dai_driver xr_aud_port_dai_drv_phone[] = {
/* I2S0: BT */
	{
		.playback = {
			.stream_name = "XR_I2S0 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S0 playback",
		.id = XR_I2S0_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S0 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S0 capture",
		.id = XR_I2S0_TX,
	},
/* I2S1: HAPTIC */
	{
		.playback = {
			.stream_name = "XR_I2S1 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S1 playback",
		.id = XR_I2S1_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S1 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S1 capture",
		.id = XR_I2S1_TX,
	},
/* I2S2: CODEC */
	{
		.playback = {
			.stream_name = "XR_I2S2 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S2 playback",
		.id = XR_I2S2_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S2 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S2 capture",
		.id = XR_I2S2_TX,
	},
/* I2S5: FM */
	{
		.capture = {
			.stream_name = "XR_I2S5 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S5 capture",
		.id = XR_I2S5_TX,
	},
/* I2S6: SMART-PA */
	{
		.playback = {
			.stream_name = "XR_I2S6 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S6 playback",
		.id = XR_I2S6_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S6 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S6 capture",
		.id = XR_I2S6_TX,
	},
/* I2S9 for DP */
	{
		.playback = {
			.stream_name = "XR_I2S9 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S9 playback",
		.id = XR_I2S9_RX,
	},
/* I2S10 for BT&CODEC */
	{
		.playback = {
			.stream_name = "XR_I2S10 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S10 playback",
		.id = XR_I2S10_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S10 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S10 capture",
		.id = XR_I2S10_TX,
	},
/*I2S11 for HAPTIC */
	{
		.playback = {
			.stream_name = "XR_I2S11 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S11 playback",
		.id = XR_I2S11_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S11 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S11 capture",
		.id = XR_I2S11_TX,
	},
/* I2S13 for SmartPA */
	{
		.playback = {
			.stream_name = "XR_I2S13 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S13 playback",
		.id = XR_I2S13_RX,
	},
/* PDM0 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM capture",
		.id = XR_PDM,
	},
/* PDM1 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM1 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM1 capture",
		.id = XR_PDM1,
	},
/* PDM2 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM2 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM2 capture",
		.id = XR_PDM2,
	},
#ifdef XR_HT_V3
/* I2S3: LOOP */
	{
		.capture = {
			.stream_name = "XR_I2S3 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S3 capture",
		.id = XR_I2S3_TX,
	},
/* I2S6: LOOP */
	{
		.capture = {
			.stream_name = "XR_I2S6 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S6 capture",
		.id = XR_I2S6_TX,
	},
/* I2S7: LOOP */
	{
		.playback = {
			.stream_name = "XR_I2S7 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S7 playback",
		.id = XR_I2S7_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S7 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S7 capture",
		.id = XR_I2S7_TX,
	},
#endif
/* PDM3 for DMIC */
	{
		.capture = {
			.stream_name = "XR_VAD_PDM3 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR VAD PDM3 capture",
		.id = XR_VAD_PDM3,
	},
/* proxy */
	{
		.playback = {
			.stream_name = "XR_AUDIO_PROXY Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR AUDIO PROXY playback",
		.id = XR_AUDIO_PROXY_RX,
	},
	{
		.capture = {
			.stream_name = "XR_AUDIO_PROXY Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR AUDIO PROXY capture",
		.id = XR_AUDIO_PROXY_TX,
	},
};

static struct snd_soc_dai_driver xr_aud_port_dai_drv_pad[] = {
/* I2S0: BT */
	{
		.playback = {
			.stream_name = "XR_I2S0 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S0 playback",
		.id = XR_I2S0_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S0 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S0 capture",
		.id = XR_I2S0_TX,
	},
/* I2S2: CODEC */
	{
		.playback = {
			.stream_name = "XR_I2S2 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S2 playback",
		.id = XR_I2S2_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S2 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S2 capture",
		.id = XR_I2S2_TX,
	},
/* I2S3: DP-IN */
	{
		.capture = {
			.stream_name = "XR_I2S3 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S3 capture",
		.id = XR_I2S3_TX,
	},
/* I2S7: SMART-PA */
	{
		.playback = {
			.stream_name = "XR_I2S7 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S7 playback",
		.id = XR_I2S7_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S7 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S7 capture",
		.id = XR_I2S7_TX,
	},
/* I2S9 for DP */
	{
		.playback = {
			.stream_name = "XR_I2S9 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S9 playback",
		.id = XR_I2S9_RX,
	},
/*I2S11 for HAPTIC */
	{
		.playback = {
			.stream_name = "XR_I2S11 Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S11 playback",
		.id = XR_I2S11_RX,
	},
	{
		.capture = {
			.stream_name = "XR_I2S11 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR I2S11 capture",
		.id = XR_I2S11_TX,
	},
/* PDM0 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM capture",
		.id = XR_PDM,
	},
/* PDM1 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM1 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM1 capture",
		.id = XR_PDM1,
	},
/* PDM2 for DMIC */
	{
		.capture = {
			.stream_name = "XR_PDM2 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR PDM2 capture",
		.id = XR_PDM2,
	},
/* PDM3 for DMIC */
	{
		.capture = {
			.stream_name = "XR_VAD_PDM3 Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_i2s_dai_ops,
		.name = "XR VAD PDM3 capture",
		.id = XR_VAD_PDM3,
	},
/* proxy */
	{
		.playback = {
			.stream_name = "XR_AUDIO_PROXY Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR AUDIO PROXY playback",
		.id = XR_AUDIO_PROXY_RX,
	},
	{
		.capture = {
			.stream_name = "XR_AUDIO_PROXY Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 32,
			.rate_min =     8000,
			.rate_max =	384000,
		},
		.ops = &xr_aud_i2s_dai_ops,
		.name = "XR AUDIO PROXY capture",
		.id = XR_AUDIO_PROXY_TX,
	},
};


static const struct snd_soc_component_driver xr_aud_port_dai_component = {
	.name		= "xr-aud-port-dai-drv",
};

/*i2s9 component for DP*/
static const struct snd_soc_component_driver xr_dp_dai_component = {
	.name		= "xr-aud-dp-port-dai-drv",
	//.probe = xr_disp_audio_codec_rx_probe,
	//.remove =  xr_disp_audio_codec_rx_remove,
	.controls = xr_disp_codec_rx_controls,
	.num_controls = ARRAY_SIZE(xr_disp_codec_rx_controls),
};

static void xr_be_dai_format_info_set(struct platform_device *pdev, u32 dev_id)
{
	struct be_dai_info_priv *be_dai_info;
	int ret, be_dai_info_update;
	u32 val;

	ret = of_property_read_u32(pdev->dev.of_node, "xring,be-port-info-update",
		&be_dai_info_update);
	if (ret)
		return;

	if (!be_dai_info_update)
		return;

	be_dai_info = devm_kzalloc(&pdev->dev,
			sizeof(struct be_dai_info_priv), GFP_KERNEL);
	if (!be_dai_info)
		return;

	be_dai_info->format_info = xr_aif_dev_cfg_get(dev_id);
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-sample",
		&be_dai_info->format_info->samples);
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-bit-width",
		&be_dai_info->format_info->bit_width);
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-channels",
		&be_dai_info->format_info->channels);
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-ms-mode", &val);
	be_dai_info->format_info->ms_mode = val;
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-tdm-offset", &val);
	be_dai_info->format_info->tdm_frame_offset = val;
	of_property_read_u32(pdev->dev.of_node, "xring,be-port-loop-type", &val);
	be_dai_info->format_info->loop_type = val;
}

static int xr_aud_phone_port_dai_probe(struct platform_device *pdev)
{
	const char *port_dev_id = "xring,xr-aud-port-id";
	u32 dev_id = 0;
	int drv_num, idx = 0;
	int is_dp_interface = 0;
	int ret;

	ret = of_property_read_u32(pdev->dev.of_node, port_dev_id, &dev_id);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "missing id 0x%x in dt node", dev_id);
		return -1;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "xring,audio-dp-intf", &is_dp_interface);
	if (ret) {
		AUD_LOG_DBG(AUD_SOC, "dev id 0x%x not support DP audio", dev_id);
		is_dp_interface = 0;
	}

	AUD_LOG_DBG(AUD_SOC, "dev name(%s) id(%d)", dev_name(&pdev->dev), dev_id);
	xr_be_dai_format_info_set(pdev, dev_id);

	drv_num = ARRAY_SIZE(xr_aud_port_dai_drv_phone);
	if (drv_num > XR_AUDIO_PORT_MAX) {
		AUD_LOG_ERR(AUD_SOC, "drv number %d invalid", drv_num);
		return -1;
	}

	for (idx = 0; idx < drv_num; idx++) {
		if (xr_aud_port_dai_drv_phone[idx].id == dev_id)
			break;
	}

	if (idx >= drv_num) {
		AUD_LOG_ERR(AUD_SOC, "device id 0x%x unmatch", dev_id);
		return -1;
	}

	pdev->id = dev_id;
	if (is_dp_interface == 1)
		ret = snd_soc_register_component(&pdev->dev, &xr_dp_dai_component,
			&xr_aud_port_dai_drv_phone[idx], 1);
	else
		ret = snd_soc_register_component(&pdev->dev, &xr_aud_port_dai_component,
			&xr_aud_port_dai_drv_phone[idx], 1);

	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "fail to %s", __func__);

	return ret;
}

static int xr_aud_pad_port_dai_probe(struct platform_device *pdev)
{
	const char *port_dev_id = "xring,xr-aud-port-id";
	u32 dev_id = 0;
	int drv_num, idx = 0;
	int is_dp_interface = 0;
	int ret;

	ret = of_property_read_u32(pdev->dev.of_node, port_dev_id, &dev_id);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "missing id 0x%x in dt node", dev_id);
		return -1;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "xring,audio-dp-intf", &is_dp_interface);
	if (ret) {
		AUD_LOG_DBG(AUD_SOC, "dev id 0x%x not support DP audio", dev_id);
		is_dp_interface = 0;
	}

	AUD_LOG_DBG(AUD_SOC, "dev name(%s) id(%d)", dev_name(&pdev->dev), dev_id);
	xr_be_dai_format_info_set(pdev, dev_id);

	drv_num = ARRAY_SIZE(xr_aud_port_dai_drv_pad);
	if (drv_num > XR_AUDIO_PORT_MAX) {
		AUD_LOG_ERR(AUD_SOC, "drv number %d invalid", drv_num);
		return -1;
	}

	for (idx = 0; idx < drv_num; idx++) {
		if (xr_aud_port_dai_drv_pad[idx].id == dev_id)
			break;
	}

	if (idx >= drv_num) {
		AUD_LOG_ERR(AUD_SOC, "device id 0x%x unmatch", dev_id);
		return -1;
	}

	pdev->id = dev_id;
	if (is_dp_interface == 1)
		ret = snd_soc_register_component(&pdev->dev, &xr_dp_dai_component,
			&xr_aud_port_dai_drv_pad[idx], 1);
	else
		ret = snd_soc_register_component(&pdev->dev, &xr_aud_port_dai_component,
			&xr_aud_port_dai_drv_pad[idx], 1);

	if (ret < 0)
		AUD_LOG_ERR(AUD_SOC, "fail to %s", __func__);

	return ret;
}



static int xr_aud_port_dai_dev_probe(struct platform_device *pdev)
{
	int ret;
	int snd_type;

	snd_type = get_device_snd_type();
	switch (snd_type) {
	case SND_TYPE_PAD:
		ret = xr_aud_pad_port_dai_probe(pdev);
		break;
	case SND_TYPE_PHONE:
	default:
		ret = xr_aud_phone_port_dai_probe(pdev);
		break;
	}

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_aud_port_dai_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_aud_port_dai_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_aud_port_dai_dev_dt_match[] = {
	{ .compatible = "xring,xr-aud-port-dai-dev", },
	{ }
};

MODULE_DEVICE_TABLE(of, xr_aud_port_dai_dev_dt_match);

static struct platform_driver xr_aud_port_dai_plat_drv = {
	.probe  = xr_aud_port_dai_dev_probe,
	.remove  = xr_aud_port_dai_dev_remove,
	.driver = {
		.name = "xr-aud-port-dai-plat",
		.owner = THIS_MODULE,
		.of_match_table = xr_aud_port_dai_dev_dt_match,
		.suppress_bind_attrs = true,
	},
};

/**************************** usb dai ***************************/

static const struct snd_soc_dapm_route xr_aud_usb_dai_dapm_routes[] = {
	{"XR_AUDIO_USB Playback", NULL, "XR_AUDIO_USB_RX"},
	{"XR_AUDIO_USB_TX", NULL, "XR_AUDIO_USB Capture"},
};

static int xr_aud_usb_dai_probe(struct snd_soc_dai *dai)
{
	int ret = 0;
	struct snd_soc_dapm_context *dapm;

	AUD_LOG_INFO(AUD_SOC, "dai name(%s)", dai->name);

	dapm = snd_soc_component_get_dapm(dai->component);
	snd_soc_dapm_add_routes(dapm, xr_aud_usb_dai_dapm_routes,
		ARRAY_SIZE(xr_aud_usb_dai_dapm_routes));

	ret = xr_audio_usb_drv_init(dai);
	if (ret)
		AUD_LOG_INFO(AUD_SOC, "register usb jack. ret=%d", ret);

	return 0;
}

static int xr_aud_usb_dai_remove(struct snd_soc_dai *dai)
{
	return 0;
}

int xr_aud_usb_dai_startup(struct snd_pcm_substream *substream,
		struct snd_soc_dai *dai)
{
	AUD_LOG_DBG(AUD_SOC, "name=%s stream=%d number=%d",
		substream->name, substream->stream, substream->number);
	return 0;
}
void xr_aud_usb_dai_shutdown(struct snd_pcm_substream *substream,
		struct snd_soc_dai *dai)
{
	AUD_LOG_DBG(AUD_SOC, "number=%d", substream->number);
}

static const struct snd_soc_dai_ops xr_aud_usb_dai_rx_ops = {
	.probe = xr_aud_usb_dai_probe,
	.remove = xr_aud_usb_dai_remove,
	.startup	= xr_aud_usb_dai_startup,
	.shutdown	= xr_aud_usb_dai_shutdown,
};


/* Channel min and max are initialized base on platform data */
static struct snd_soc_dai_driver xr_aud_usb_dai_drv[] = {
	{
		.playback = {
			.stream_name = "XR_AUDIO_USB Playback",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 4,
			.rate_min = 8000,
			.rate_max = 384000,
		},
		.ops = &xr_aud_usb_dai_rx_ops,
		.name = "AUDIO USB Playback",
		.id = XR_AUDIO_USB_RX,
	},
	{
		.capture = {
			.stream_name = "XR_AUDIO_USB Capture",
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = (SNDRV_PCM_FMTBIT_S16_LE |
						SNDRV_PCM_FMTBIT_S24_LE |
						SNDRV_PCM_FMTBIT_S24_3LE |
						SNDRV_PCM_FMTBIT_S32_LE),
			.channels_min = 1,
			.channels_max = 2,
			.rate_min =  8000,
			.rate_max = 384000,
		},
		//.ops = &xr_aud_usb_dai_tx_ops,
		.name = "AUDIO USB Capture",
		.id = XR_AUDIO_USB_TX,
	}
};

static const struct snd_soc_component_driver xr_aud_usb_dai_component = {
	.name = "xr-aud-usb-dai-drv",
};

static int xr_aud_usb_dai_dev_probe(struct platform_device *pdev)
{
	const char *aud_usb_dai_id = "xring,xr-aud-usb-dai-id";
	u32 dai_id = 0;
	int ret;

	ret = of_property_read_u32(pdev->dev.of_node, aud_usb_dai_id,
				&dai_id);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "missing 0x%x in dt node", dai_id);
		goto rtn;
	}

	pdev->id = dai_id;

	AUD_LOG_INFO(AUD_SOC, "dev name %s. id %d", dev_name(&pdev->dev), dai_id);

	ret = snd_soc_register_component(&pdev->dev, &xr_aud_usb_dai_component,
		&xr_aud_usb_dai_drv[dai_id], 1);
	if (ret < 0)
		goto err_register;
	return 0;

err_register:
	AUD_LOG_ERR(AUD_SOC, "fail");
rtn:
	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_aud_usb_dai_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_aud_usb_dai_dev_remove(struct platform_device *pdev)
{
	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_aud_usb_dai_dev_dt_match[] = {
	{ .compatible = "xring,xr-aud-usb-dai-dev", },
	{ }
};

MODULE_DEVICE_TABLE(of, xr_aud_usb_dai_dev_dt_match);

static struct platform_driver xr_aud_usb_dai_plat_drv = {
	.probe  = xr_aud_usb_dai_dev_probe,
	.remove  = xr_aud_usb_dai_dev_remove,
	.driver = {
		.name = "xr-aud-usb-dai-plat-drv",
		.owner = THIS_MODULE,
		.of_match_table = xr_aud_usb_dai_dev_dt_match,
		.suppress_bind_attrs = true,
	},
};

/*********************** usb dai end ***************************/

static int xr_phone_be_platform_init(void)
{
	int ret;

	ret = platform_driver_register(&xr_aud_port_dai_plat_drv);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "fail to register i2s platform driver");
		goto out;
	}

	ret = platform_driver_register(&xr_aud_usb_dai_plat_drv);
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "fail to register audio usb platform driver");
		goto aud_port_dai_fail;
	}

	return ret;

aud_port_dai_fail:
	platform_driver_unregister(&xr_aud_port_dai_plat_drv);

out:
	return ret;
}

static void xr_phone_be_platform_deinit(void)
{
	platform_driver_unregister(&xr_aud_port_dai_plat_drv);
	platform_driver_unregister(&xr_aud_usb_dai_plat_drv);
}


int __init xr_be_dai_init(void)
{
	int ret;

	ret = xr_phone_be_platform_init();

	return ret;
}

void xr_be_dai_exit(void)
{
	xr_phone_be_platform_deinit();
}

/* Module information */
MODULE_DESCRIPTION("XR Backend DAI driver");
MODULE_LICENSE("Dual BSD/GPL");
