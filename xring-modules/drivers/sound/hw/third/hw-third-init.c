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

#include "smartpa/xring-smartpa.h"
#include "haptic/xring-haptic.h"
#include "codec/xring-codec.h"
#include "fm/tef668x/tef668x.h"

static int __init xring_audio_hw_third_init(void)
{
	pr_info("<%s>%s: aw_haptic driver version 1\n", "xring_audio_hw_third", __func__);
	xring_smartpa_i2c_init();
	pr_info("<%s>%s: aw_haptic driver version 2\n", "xring_audio_hw_third", __func__);
	xring_haptic_i2c_init();
	codec_init();
	fm_init();
	return 0;
}

static void xring_audio_hw_third_exit(void)
{
	codec_exit();
	xring_haptic_i2c_exit();
	xring_smartpa_i2c_exit();
	fm_exit();
}

module_init(xring_audio_hw_third_init);
module_exit(xring_audio_hw_third_exit);

MODULE_DESCRIPTION("Audio Third hw driver");
MODULE_LICENSE("Dual BSD/GPL");
MODULE_SOFTDEP("pre: xr_regulator");
MODULE_SOFTDEP("pre: xr_ipc");
MODULE_SOFTDEP("pre: xring_i2c");

