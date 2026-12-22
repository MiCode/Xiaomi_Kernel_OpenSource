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

#include "regulator/xr-audio-regulator-drv.h"
#include "i2s/xr-i2s-drv.h"
#include "audif/xr-audif-drv.h"


static int __init xring_audio_hw_soc_init(void)
{
	xr_audif_init();
	xr_aud_regulator_init();

#if defined(CONFIG_XRING_SND_SOC_V3_0)
	xr_audio_i2s_init();
#endif
	return 0;
}

static void xring_audio_hw_soc_exit(void)
{
	xr_audif_exit();
	xr_aud_regulator_exit();

#if defined(CONFIG_XRING_SND_SOC_V3_0)
	xr_audio_i2s_exit();
#endif
}

module_init(xring_audio_hw_soc_init);
module_exit(xring_audio_hw_soc_exit);

MODULE_DESCRIPTION("Audio Soc hw driver");
MODULE_LICENSE("Dual BSD/GPL");
MODULE_SOFTDEP("pre: xr_ipc");


