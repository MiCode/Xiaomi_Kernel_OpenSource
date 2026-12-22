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

#include "fs3001/fshaptic.h"
#include "cs40l26/include/cs40l26.h"
#include "aw86938/haptic_hv.h"

extern int cs40l26_codec_driver_init(void);
extern void cs40l26_codec_driver_exit(void);
extern int aw_i2c_init(void);
extern void aw_i2c_exit(void);
#ifndef XRING_HAPTIC_H
#define XRING_HAPTIC_H

#define HAPTIC_INIT_MAX_COUNT    3

enum xring_haptic_type {
	/* 0 is reserved for indicating failure to identify */
	XR_CS40L26 = 1,
	XR_FS3001 = 2,
	XR_AW86938 = 3,
};

struct xring_haptic_priv {
	struct device *dev;
	enum xring_haptic_type haptic_type;
	const struct snd_soc_component_driver *component;
	struct snd_soc_dai_driver *dai_driver;
	struct device_node *rst_np;
	unsigned int reset_gpio;
	struct regmap *regmap;
	struct regmap *regmap_32bit;

	int num_dai;
};

int xring_haptic_i2c_init(void);
void xring_haptic_i2c_exit(void);

#endif

