/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#ifndef __XR_GPIO_PLATFORM_H__
#define __XR_GPIO_PLATFORM_H__

#include "dt-bindings/xring/platform-specific/gpio_apbif.h"

#define XR_GPIO_REG_DR GPIO_APBIF_GPIO_SWPORTA_DR_L
#define XR_GPIO_REG_DDR GPIO_APBIF_GPIO_SWPORTA_DDR_L
#define XR_GPIO_REG_INPUT GPIO_APBIF_GPIO_EXT_PORTA

#endif  /* __XR_GPIO_PLATFORM_H__ */
