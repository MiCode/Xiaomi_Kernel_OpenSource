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
#ifndef XR_PLATFORM_INIT_H_
#define XR_PLATFORM_INIT_H_

int xr_fe_dai_init(void);
int xr_be_dai_init(void);
int xr_soc_routing_platform_init(void);
int xr_pcm_dsp_init(void);
int xr_proxy_dsp_init(void);
int xr_voice_dsp_init(void);
int xr_loopback_dsp_init(void);
int xr_compress_dsp_init(void);
int xr_voip_dsp_init(void);
int xr_haptic_init(void);
int xr_spat_init(void);
int xr_karaoke_init(void);
int xr_hf_dsp_init(void);
int xr_lsm_init(void);
int xr_mmap_dsp_init(void);
int xr_incall_dsp_init(void);
int xr_direct_dsp_init(void);
int xr_epu_init(void);
int xr_audio_usb_init(void);
int xr_asoc_machine_init(void);
int audio_platform_init(void);

void xr_fe_dai_exit(void);
void xr_be_dai_exit(void);
void xr_soc_routing_platform_exit(void);
void xr_pcm_dsp_exit(void);
void xr_proxy_dsp_exit(void);
void xr_voice_dsp_exit(void);
void xr_loopback_dsp_exit(void);
void xr_compress_dsp_exit(void);
void xr_voip_dsp_exit(void);
void xr_haptic_exit(void);
void xr_spat_exit(void);
void xr_karaoke_exit(void);
void xr_hf_dsp_exit(void);
void xr_lsm_exit(void);
void xr_mmap_dsp_exit(void);
void xr_incall_dsp_exit(void);
void xr_direct_dsp_exit(void);
void xr_epu_exit(void);
void xr_audio_usb_exit(void);
void xr_asoc_machine_exit(void);
void audio_platform_exit(void);


int xr_acd_init(void);

void xr_acd_exit(void);

#endif //_XR_PLATFORM_INIT_H_
