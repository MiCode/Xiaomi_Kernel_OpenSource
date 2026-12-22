// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _PANEL_BACKLIGHT_KTZ8866_K81_H_
#define _PANEL_BACKLIGHT_KTZ8866_K81_H_

#include "i2c_common.h"

void ktz8866_k81_pre_power_on(void);

void ktz8866_k81_power_on(void);

void ktz8866_k81_power_off(void);

void ktz8866_k81_set_backlight(unsigned int backlight_level);

void ktz8866_k81_init(struct backlight_i2c_bus_info *i2c_bus_info);

#endif
