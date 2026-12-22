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
#ifndef XR_PCM_ROUTING_H_
#define XR_PCM_ROUTING_H_

#include <linux/init.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/platform_device.h>
#include <linux/bitops.h>
#include <linux/mutex.h>
#include <linux/of_device.h>
#include <linux/slab.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>
#include <sound/hwdep.h>

#include "xr-dai-be.h"

#ifndef XR_AUDIO_USB_OFFLOAD
#define XR_AUDIO_USB_OFFLOAD 1
#endif

struct kctrl_item {
	const char *name;
	int val;
	int scene_id;
	int stream_id;
	int port_id;
	int port_dir;
};

struct map_item {
	const char *name;
	int scene_id;
	int stream_id;
	struct channel_map_info *map_info;
};
#endif //_XR_PCM_ROUTING_H_
