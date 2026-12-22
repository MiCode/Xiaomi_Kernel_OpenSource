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

#include <linux/kernel.h>
#include <linux/module.h>
#include "xr-platform-init.h"

int __init audio_platform_init(void)
{
	xr_fe_dai_init();
	xr_be_dai_init();
	xr_soc_routing_platform_init();
	xr_pcm_dsp_init();
	xr_proxy_dsp_init();
	xr_voice_dsp_init();
	xr_loopback_dsp_init();
	xr_compress_dsp_init();
	xr_voip_dsp_init();
	xr_haptic_init();
	xr_spat_init();
	xr_karaoke_init();
	xr_hf_dsp_init();
	xr_lsm_init();
	xr_mmap_dsp_init();
	xr_incall_dsp_init();
	xr_direct_dsp_init();
	xr_epu_init();
	xr_audio_usb_init();
	xr_asoc_machine_init();
	xr_acd_init();
	return 0;
}

void audio_platform_exit(void)
{
	xr_fe_dai_exit();
	xr_be_dai_exit();
	xr_soc_routing_platform_exit();
	xr_pcm_dsp_exit();
	xr_proxy_dsp_exit();
	xr_voice_dsp_exit();
	xr_loopback_dsp_exit();
	xr_compress_dsp_exit();
	xr_voip_dsp_exit();
	xr_haptic_exit();
	xr_spat_exit();
	xr_karaoke_exit();
	xr_hf_dsp_exit();
	xr_lsm_exit();
	xr_mmap_dsp_exit();
	xr_incall_dsp_exit();
	xr_direct_dsp_exit();
	xr_epu_exit();
	xr_audio_usb_exit();
	xr_asoc_machine_exit();
	xr_acd_exit();
}

