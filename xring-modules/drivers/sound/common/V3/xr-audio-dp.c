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

#include <linux/types.h>
#include <linux/module.h>

struct dp_audio_fmt_info {
	u32 samp_rate;
	u16 bit_width;
	u16 ch_num;
};

int dp_enable_audio(struct dp_audio_fmt_info *audio_info, bool enable) { return 0; }
EXPORT_SYMBOL_GPL(dp_enable_audio);
