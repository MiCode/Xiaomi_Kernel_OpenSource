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
#ifndef XR_DAILINK_H_
#define XR_DAILINK_H_

#include <sound/soc.h>

/* Phone FE dai-links */
SND_SOC_DAILINK_DEFS(xr_media0,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media0")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.2")));
SND_SOC_DAILINK_DEFS(xr_media1,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.1")));
SND_SOC_DAILINK_DEFS(xr_media2,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media2")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_media3,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media3")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_media4,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media4")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-compress-dsp")));
SND_SOC_DAILINK_DEFS(xr_media5,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media5")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-compress-dsp")));
SND_SOC_DAILINK_DEFS(xr_media6,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media6")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-voip-dsp")));
SND_SOC_DAILINK_DEFS(xr_media8,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media8")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-haptic")));
SND_SOC_DAILINK_DEFS(xr_voice,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_voice")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-voice-dsp")));
SND_SOC_DAILINK_DEFS(xr_loopback,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_Loopback")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-loopback-dsp")));
SND_SOC_DAILINK_DEFS(xr_lsm,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_lsm")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-lsm-dsp")));
SND_SOC_DAILINK_DEFS(xr_multichs,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_direct")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-direct-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_spatial,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_spatial")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-spatial")));
SND_SOC_DAILINK_DEFS(xr_mmap,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_mmap")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-mmap-dsp")));
SND_SOC_DAILINK_DEFS(xr_karaoke,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_Karaoke")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-karaoke")));
SND_SOC_DAILINK_DEFS(xr_incall,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_incall")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-incall-dsp")));
SND_SOC_DAILINK_DEFS(xr_hf,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_hf")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-hf-dsp")));
SND_SOC_DAILINK_DEFS(xr_asr,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_asr")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.4")));
SND_SOC_DAILINK_DEFS(xr_acd,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_acd")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-acd-dsp")));
SND_SOC_DAILINK_DEFS(xr_epu,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_epu")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-epu-dsp")));
SND_SOC_DAILINK_DEFS(xr_direct1,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_direct1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-direct-dsp.1")));
SND_SOC_DAILINK_DEFS(xr_proxy,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_proxy")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-proxy-dsp")));
SND_SOC_DAILINK_DEFS(xr_media9,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media9")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_media10,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media10")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_media11,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_media11")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-dsp.0")));
SND_SOC_DAILINK_DEFS(xr_bitplay,
	DAILINK_COMP_ARRAY(COMP_CPU("XR_bitplay")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-direct-dsp.2")));


/* BE dai-links */
SND_SOC_DAILINK_DEFS(xr_i2s0_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.0")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s0_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s0_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.0")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s0_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s1_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.2")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s1_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.3")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s2_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.4")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "xring-aif1")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s2_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.5")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "xring-aif1")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s2_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.4")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s2_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.5")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s3_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.6")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s3_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.7")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s4_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.8")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s4_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.9")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s5_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.10")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s5_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.11")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s6_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.12")),
	DAILINK_COMP_ARRAY(COMP_CODEC("cs35l41b", "xring-spk"), COMP_CODEC("bot-pa", "xring-spk"),
			COMP_CODEC("top-pa", "xring-spk"), COMP_CODEC("tfa_top", "tfa98xx-aif"),
			COMP_CODEC("tfa_bot", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s6_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.13")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s6_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.12")),
	DAILINK_COMP_ARRAY(COMP_CODEC("tfa_top", "tfa98xx-aif"), COMP_CODEC("tfa_bot", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s6_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.13")),
	DAILINK_COMP_ARRAY(COMP_CODEC("tfa_top", "tfa98xx-aif"), COMP_CODEC("tfa_bot", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.14")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "cs47l92-aif2"),
				COMP_CODEC("xring-codec", "cs47l92-aif3")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.15")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "cs47l92-aif2"),
				COMP_CODEC("xring-codec", "cs47l92-aif3")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_rx_pad,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.14")),
	DAILINK_COMP_ARRAY(COMP_CODEC("tfa_1", "tfa98xx-aif"), COMP_CODEC("tfa_2", "tfa98xx-aif"),
			COMP_CODEC("tfa_3", "tfa98xx-aif"), COMP_CODEC("tfa_4", "tfa98xx-aif"),
			COMP_CODEC("tfa_5", "tfa98xx-aif"), COMP_CODEC("tfa_6", "tfa98xx-aif"),
			COMP_CODEC("tfa_7", "tfa98xx-aif"), COMP_CODEC("tfa_8", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.14")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.15")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_rx_q81a,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.14")),
	DAILINK_COMP_ARRAY(COMP_CODEC("sipa_1", "sia91xx-aif-1-6c"), COMP_CODEC("sipa_2", "sia91xx-aif-0-6c"),
			COMP_CODEC("sipa_4", "sia91xx-aif-1-6d"), COMP_CODEC("sipa_3", "sia91xx-aif-0-6d"),
			COMP_CODEC("sipa_5", "sia91xx-aif-1-6e"), COMP_CODEC("sipa_6", "sia91xx-aif-0-6e"),
			COMP_CODEC("sipa_8", "sia91xx-aif-1-6f"), COMP_CODEC("sipa_7", "sia91xx-aif-0-6f")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s8_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.16")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "cs47l92-aif2"),
				COMP_CODEC("xring-codec", "cs47l92-aif3")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s8_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.17")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "cs47l92-aif2"),
				COMP_CODEC("xring-codec", "cs47l92-aif3")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s9_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.18")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s9_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.19")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s10_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.20")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "xring-aif1")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s10_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.21")),
	DAILINK_COMP_ARRAY(COMP_CODEC("xring-codec", "xring-aif1")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s10_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.20")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s10_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.21")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s11_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.22")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s11_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.23")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s11_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.22")),
	DAILINK_COMP_ARRAY(COMP_CODEC("haptic1", "aw8693xs-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s11_tx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.23")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s12_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.24")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s12_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.25")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s13_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.26")),
	DAILINK_COMP_ARRAY(COMP_CODEC("cs35l41b", "xring-spk"), COMP_CODEC("bot-pa", "xring-spk"),
						COMP_CODEC("top-pa", "xring-spk"), COMP_CODEC("tfa_top", "tfa98xx-aif"),
						COMP_CODEC("tfa_bot", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s13_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.27")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s13_rx_q18,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.26")),
	DAILINK_COMP_ARRAY(COMP_CODEC("tfa_top", "tfa98xx-aif"), COMP_CODEC("tfa_bot", "tfa98xx-aif")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s14_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.28")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s14_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.29")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s16_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.32")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_8_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.34")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_i2s7_8_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-i2s.35")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_pdm,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-pdm.0")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_pdm1,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-pdm.1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_vad_pdm3,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-vad-pdm.3")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_audio_proxy_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-proxy.0")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_audio_proxy_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-dai-proxy.1")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));

SND_SOC_DAILINK_DEFS(xr_audio_usb_rx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-aud-usb-dai-rx")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));
SND_SOC_DAILINK_DEFS(xr_audio_usb_tx,
	DAILINK_COMP_ARRAY(COMP_CPU("xr-aud-usb-dai-tx")),
	DAILINK_COMP_ARRAY(COMP_CODEC("snd-soc-dummy", "snd-soc-dummy-dai")),
	DAILINK_COMP_ARRAY(COMP_PLATFORM("xr-pcm-routing")));


#endif //_XR_DAILINK_H_
