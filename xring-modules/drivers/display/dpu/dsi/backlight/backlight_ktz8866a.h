/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _BACKLIGHT_KTZ8866A_H_
#define _BACKLIGHT_KTZ8866A_H_

#include <linux/regmap.h>
#include <linux/i2c.h>
#include "dsi_common.h"

struct ktz8866a_led;

struct ktz8866a_ops {
	void (*power_on)(struct ktz8866a_led *ktz);
	void (*power_off)(struct ktz8866a_led *ktz);
	int (*update_status)(struct ktz8866a_led *ktz, unsigned int level);
	int (*get_brightness)(struct ktz8866a_led *ktz,
			unsigned int reg, unsigned int *data);
};

/**
 * struct ktz8866_led -
 * @lock - Lock for reading/writing the device
 * @level - setting backlight level
 * @level - setting backlight status
 */

struct ktz8866a_led {
	int level;
	bool ktz8866a_status;
	bool dimming_status;
	struct regmap *regmap;
	struct list_head entry;
	const struct ktz8866a_ops *ops;
};

/**
 * dsi_ctrl_init - init the ctrl hw
 * @ctrl: the dsi ctrl pointer
 * @cfg: the pointer of dsi ctrl configure
 *
 * Return: 0 on success or a negative number on failure.
 */
int ktz8866a_init(void);
int ktz8866a_reg_read(unsigned int reg, unsigned int *data);
int ktz8866a_update_status(unsigned int backlight);
void ktz8866a_power_on(void);
void ktz8866a_power_off(void);

#endif /* _BACKLIGHT_KTZ8866_H_ */
