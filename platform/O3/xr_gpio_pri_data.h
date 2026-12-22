/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#ifndef __XR_GPIO_PRI_DATA_H__
#define __XR_GPIO_PRI_DATA_H__

#define GPIO_LPIS_AREA_START  0
#define GPIO_LPIS_AREA_END    108

#define GPIO_PERIL_AREA_START  109
#define GPIO_PERIL_AREA_END    174
#define GPIO_PERIR_AREA_START  175
#define GPIO_PERIR_AREA_END    209

#define GPIO_CSI_AREA_START  210
#define GPIO_CSI_AREA_END    226

#define GPIO_HSS2_2_AREA1_START  227
#define GPIO_HSS2_2_AREA1_END    257

#define GPIO_HSS2_1_AREA_START  258
#define GPIO_HSS2_1_AREA_END    269

#define GPIO_HSS2_2_AREA2_START  270
#define GPIO_HSS2_2_AREA2_END    270
#define GPIO_HSS2_2_AREA3_START  271
#define GPIO_HSS2_2_AREA3_END    275

#define GPIO_BIT(nr)			(1UL << (nr))
#define GPIO_INVALID_VALUE		0xFFFF

#define GPIO_IP_MAX_GPIO_NUMS	32
#define LPIS_SHIFT	(19)
#define PERIL_SHIFT	(30 + LPIS_SHIFT)
#define PERIR_SHIFT	(29 + PERIL_SHIFT)
#define CSI_SHIFT	(15 + PERIR_SHIFT)
#define HSS2_2_AREA1_SHIFT	(1 + CSI_SHIFT)
#define HSS2_1_SHIFT	(20 + HSS2_2_AREA1_SHIFT - 1)
#define HSS2_1_IO_NUM  12

#define TO_GPIO_PIN_INDEX(pin)		((pin) % GPIO_IP_MAX_GPIO_NUMS)
#define TO_GPIO_CONTROLLER(pin)		((pin) / GPIO_IP_MAX_GPIO_NUMS)

#define CONVERT_GPIO_AND_IP(gpio_pin, controller_id, gpio) do { \
	if (gpio_pin <= GPIO_LPIS_AREA_END) { \
		gpio = gpio_pin; \
	} else if (gpio_pin >= GPIO_PERIL_AREA_START && gpio_pin <= GPIO_PERIL_AREA_END) { \
		gpio = gpio_pin + LPIS_SHIFT; \
	} else if (gpio_pin >= GPIO_PERIR_AREA_START && gpio_pin <= GPIO_PERIR_AREA_END) { \
		gpio = gpio_pin + PERIL_SHIFT; \
	} else if (gpio_pin >= GPIO_CSI_AREA_START && gpio_pin <= GPIO_CSI_AREA_END) { \
		gpio = gpio_pin + PERIR_SHIFT; \
	} else if (gpio_pin >= GPIO_HSS2_2_AREA1_START && gpio_pin <= GPIO_HSS2_2_AREA1_END) { \
		gpio = gpio_pin + CSI_SHIFT; \
	} else if (gpio_pin >= GPIO_HSS2_1_AREA_START && gpio_pin <= GPIO_HSS2_1_AREA_END) { \
		gpio = gpio_pin + HSS2_2_AREA1_SHIFT; \
	} else if (gpio_pin >= GPIO_HSS2_2_AREA2_START && gpio_pin <= GPIO_HSS2_2_AREA2_END) { \
		gpio = gpio_pin + CSI_SHIFT - HSS2_1_IO_NUM; \
	} else if (gpio_pin >= GPIO_HSS2_2_AREA3_START && gpio_pin <= GPIO_HSS2_2_AREA3_END) { \
		gpio = gpio_pin + HSS2_1_SHIFT; \
	} else { \
		controller_id = GPIO_INVALID_VALUE; \
		break; \
	} \
	controller_id = TO_GPIO_CONTROLLER(gpio); \
	gpio = TO_GPIO_PIN_INDEX(gpio); \
} while(0)

#endif
