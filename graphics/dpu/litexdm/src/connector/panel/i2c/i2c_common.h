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

#ifndef _I2C_COMMON_
#define _I2C_COMMON_

#include "osal.h"

#define I2C_BUS_ID_SIZE_MAX 3

struct backlight_i2c_bus_info {
	uint32_t bus_id[I2C_BUS_ID_SIZE_MAX];
	uint32_t bus_id_size;
	uint32_t bias_ic_bus_id;
};

#endif
