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

#ifndef XR_DAI_FE_H_
#define XR_DAI_FE_H_

#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/soc.h>

/* Bit formats */
enum pcm_format {
	PCM_FORMAT_INVALID = -1,
	PCM_FORMAT_S16_LE = 0,  /* 16-bit signed */
	PCM_FORMAT_S32_LE,      /* 32-bit signed */
	PCM_FORMAT_S8,          /* 8-bit signed */
	PCM_FORMAT_S24_LE,      /* 24-bits in 4-bytes */
	PCM_FORMAT_S24_3LE,     /* 24-bits in 3-bytes */
	PCM_FORMAT_S32_BE,      /* 32-bit signed */
	PCM_FORMAT_FLOAT32_BE,
	PCM_FORMAT_FLOAT32_LE,
	PCM_FORMAT_MAX,
};

enum {
	XR_MEDIA0 = 0x0, /*ULTRA FAST*/
	XR_MEDIA1, /*FAST*/
	XR_MEDIA2, /*NORMAL*/
	XR_MEDIA3, /*NORMAL-1*/
	XR_MEDIA4, /*COMPRESS CAPTURE*/
	XR_MEDIA5, /*COMPRESS PLAYBACK*/
	XR_VOICE, /*VOICE*/
	XR_LOOPBACK, /*LOOPBACK*/
	XR_MEDIA6, /*VOIP*/
	XR_MEDIA8, /*ULTRA HAPTIC*/
	XR_LSM, /*VOICETRIGGER*/
	XR_DIRECT, /*DIRECT*/
	XR_SPATIAL, /*SPATIAL*/
	XR_MMAP, /*MUlIMEDIA*/
	XR_KARAOKE, /*KARAOKE*/
	XR_INCALL, /*INCALL*/
	XR_HF, /*HF*/
	XR_ASR, /*ASR*/
	XR_ACD, /*Audio context detect*/
	XR_EPU, /*EPU PLAYBACK*/
	XR_DIRECT1, /*DIRECT HIFI*/
	XR_PROXY, /*PORXY*/
	XR_MEDIA9, /*NORMAL-2*/
	XR_MEDIA10, /*NORMAL-3*/
	XR_MEDIA11, /*NORMAL-4*/
	XR_MEDIA7 = 48, /*HAPTIC*/
	XR_BITPLAY, /*BIT PERFECT*/
	XR_MEDIA_MAX,
};


int get_pcm_session_id(struct snd_pcm_substream *substream);
int get_voip_session_id(struct snd_pcm_substream *substream);
int get_compr_session_id(struct snd_compr_stream *cstream);
int get_voice_session_id(struct snd_pcm_substream *substream);
int get_haptic_session_id(struct snd_pcm_substream *substream);
int get_spat_session_id(struct snd_pcm_substream *substream);
int get_mmap_session_id(struct snd_pcm_substream *substream);
int get_karaoke_session_id(struct snd_pcm_substream *substream);
int get_incall_session_id(struct snd_pcm_substream *substream);
int get_hf_session_id(struct snd_pcm_substream *substream);
int get_epu_session_id(struct snd_pcm_substream *substream);
int get_proxy_session_id(struct snd_pcm_substream *substream);

int get_session_id(struct snd_pcm_substream *substream);

#endif //_XR_DAI_FE_H_
