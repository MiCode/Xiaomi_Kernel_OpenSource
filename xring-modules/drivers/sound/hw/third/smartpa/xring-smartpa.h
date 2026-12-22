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

#include "cs35l41b/cs35l41b_user.h"
#include "cs35l43/cs35l43-user.h"
#include "cs35l45/cs35l45-user.h"

#include "aw85xxx/aw85xxx_api.h"
#include "aw882xx/aw882xx_api.h"
#include "tfa98xx/tfa98xx_api.h"
#include "sia91xx/sipa_91xx.h"

#ifndef XRING_SMARTPA_H
#define XRING_SMARTPA_H

#define PA_INIT_MAX_COUNT    3

enum xring_smartpa_type {
	/* 0 is reserved for indicating failure to identify */
	XR_CS35L41B = 1,
	XR_CS35L43 = 2,
	XR_CS35L45 = 3,
	XR_AW85180 = 4,
	XR_AW88271 = 5,
	XR_TFA9865 = 6,
	XR_SIA91xx = 7,
};

struct xring_smartpa_priv {
	struct device *dev;
	enum xring_smartpa_type smartpa_type;
	const struct snd_soc_component_driver *component;
	struct snd_soc_dai_driver *dai_driver;
	struct device_node *rst_np;
	unsigned int reset_gpio;
	struct regmap *regmap;
	struct regmap *regmap_32bit;

	int num_dai;
};

int xring_smartpa_i2c_init(void);
void xring_smartpa_i2c_exit(void);

#endif

