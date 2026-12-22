/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef XR_DAI_BE_H_
#define XR_DAI_BE_H_

#include <soc/xring/display/dp_audio_interface.h>

#define XR_HT_V3

#define PORT_RATE_48KHZ			(48000)
#define PORT_RATE_16KHZ			(16000)
#define PORT_PHYSICAL_WIDTH_BIT	(32)
#define PORT_BITS_16			(16)
#define PORT_BITS_24			(24)
#define PORT_BITS_32			(32)
#define PORT_CHANNELS_64		(64)
#define PORT_CHANNELS_16		(16)
#define PORT_CHANNELS_8			(8)
#define PORT_CHANNELS_6			(6)
#define PORT_CHANNELS_4			(4)
#define PORT_CHANNELS_2			(2)
#define PORT_CHANNELS_1			(1)

#define PORT_DIR_RX				(0)
#define PORT_DIR_TX				(1)

#define PORT_SLAVE				(0)
#define PORT_MASTER				(1)

#define CHANNEL_NUM_MAX			(64)

#define MULTI_I2S_CHANNEL_DIV	(2)
/* DSP A mode tdm offset */
#define TDM_FRAME_OFFSET_1		(1)

/*struct for dp*/
struct xr_disp_audio_edid_blk {
	unsigned int audio_data_blk_size; /* in bytes */
	unsigned int spk_alloc_data_blk_size; /* in bytes */
	struct dp_audio_cta_blk dp_blk;
};
/*end for dp*/

struct dai_format {
	/* data sample rate */
	uint32_t samples;
	/* the number of valid bits for each sample */
	uint32_t bit_width;
	/* channel numbers */
	uint32_t channels;
	/* pcm format */
	uint32_t pcm_fmt;
	/* iis port mode, default 1; 0:slave 1:master */
	uint8_t ms_mode;
	/* default 0; range:0~31 */
	uint8_t tdm_frame_offset;
	/* cmask is param of phone/pad's dsp ul scene, dl scene set 0.
	 * cmask parameter describes whether the dmic corresponding to
	 * the slot is enabled.
	 */
	uint32_t cmask;
	/* loop_type parameter describes the configuration strategy for
	 * the PA protection algorithm.
	 */
	uint8_t loop_type;
};

/* port function refer to audio_dev_port_id_t */
/* audio_dev_port_id_t:
 *		port	phone		pad
 *		IIS0	BT			BT
 *		IIS1	HAPTIC		HAPTIC
 *		IIS2	CODEC		CODEC
 *		IIS3	MODEM		--
 *		IIS4	MODEM1		--
 *		IIS5	--			--
 *		IIS6	PA*2		HDMI-IN
 *		IIS7	--			PA*8
 *		IIS8	--			--
 *		IIS9	DP			DP
 *		IIS10	BT/CODEC	BT/CODEC(IIS0/2)
 *		IIS11	HAPTIC/M	HAPTIC/-(IIS1/3)
 *		IIS12	M1			--(IIS4/5)
 *		IIS13	PA*2		HDMI-IN(IIS6)
 *		IIS14	--			PA(IIS7/8)
 */
enum i2s_port {
	XR_I2S_BEGIN = 0X0,
	XR_I2S0_RX = XR_I2S_BEGIN,
	XR_I2S0_TX,
	XR_I2S1_RX,
	XR_I2S1_TX,
	XR_I2S2_RX,
	XR_I2S2_TX,
	XR_I2S3_RX,
	XR_I2S3_TX,
	XR_I2S4_RX,
	XR_I2S4_TX,
	XR_I2S5_RX,
	XR_I2S5_TX,
	XR_I2S6_RX,
	XR_I2S6_TX,
	XR_I2S7_RX,
	XR_I2S7_TX,
	XR_I2S8_RX,
	XR_I2S8_TX,
	XR_I2S9_RX,
	XR_I2S9_TX,
	XR_I2S10_RX,
	XR_I2S10_TX,
	XR_I2S11_RX,
	XR_I2S11_TX,
	XR_I2S12_RX,
	XR_I2S12_TX,
	XR_I2S13_RX,
	XR_I2S13_TX,
	XR_I2S14_RX,
	XR_I2S14_TX,
	XR_I2S15_RX = 30, //with iis10/12
	XR_I2S15_TX,
	XR_I2S16_TX, //FM&DAB1
	XR_I2S17_TX, //FM&DAB2
	XR_I2S7_8_RX, //Abstract port for 64 channels
	XR_I2S7_8_TX, //Abstract port for 64 channels
	XR_PDM, //with iis14
	XR_PDM1, //with iis14
	XR_PDM2,
	XR_VAD_PDM3, //with iis14

/* AUDIO USB */
	XR_AUDIO_USB_RX = 40,
	XR_AUDIO_USB_TX,
/* AUDIO PCIE */
	XR_AUDIO_PCIE_RX,
	XR_AUDIO_PCIE_TX,
	XR_AUDIO_PROXY_RX,
	XR_AUDIO_PROXY_TX,
	XR_AUDIO_PORT_MAX,
};

struct be_dai_info_priv {
	struct dai_format *format_info;
};

struct dai_format *xr_aif_dev_cfg_get(int id);
int dp_plugged_cb(void *priv_data, bool plugged);
void adsp_be_port_info_set(int be_port, int smp,
	int bit_w, int ch, int fmt, int mode, int offset,
	int cmask, int loop_type);

#endif //_XR_DAI_BE_H_
