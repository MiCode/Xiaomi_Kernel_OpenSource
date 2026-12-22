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

#include "madera/madera-codec-init.h"
#include "tlv320aic3x/tas5411.h"
#include "tlv320aic3x/tlv320aic3x-i2c.h"
#include "tlv320aic3x/tlv320aic3x.h"
#ifndef XRING_CODEC_H
#define XRING_CODEC_H

#define CODEC_INIT_MAX_COUNT    3 

enum xring_codec_type {
	/* 0 is reserved for indicating failure to identify */
	XR_CS47L92 = 5,
};

struct xring_codec_priv {
	struct device *dev;
	enum xring_codec_type codec_type;
	const struct snd_soc_component_driver *component;
	struct snd_soc_dai_driver *dai_driver;
	struct device_node *rst_np;
	unsigned int reset_gpio;
	struct regmap *regmap;
	struct regmap *regmap_32bit;

	int num_dai;
};

int __init codec_init(void);
void codec_exit(void);

#endif
