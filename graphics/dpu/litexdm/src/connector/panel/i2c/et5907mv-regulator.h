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

#ifndef _ET5907MV_REGULATOR_H_
#define _ET5907MV_REGULATOR_H_

#include "i2c_common.h"

void et5907mv_power_init(void);
void et5907mv_ldo4_power_enable(bool enable, uint32_t delay_ms);
void et5907mv_ldo7_power_enable(bool enable, uint32_t delay_ms);

#endif /* _ET5907MV_REGULATOR_H_ */
