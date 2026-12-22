/* SPDX-License-Identifier: GPL-2.0-only
 *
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
#ifndef XR_AUDIIO_PINCTRL_CONFIG_H_
#define XR_AUDIIO_PINCTRL_CONFIG_H_

/* audio pinctrl V3 include ports func */
enum audio_pinctrl_e {
	I2S0_FUNC,
	I2S1_FUNC,
	I2S2_FUNC,
	I2S3_FUNC,
	I2S4_FUNC,
	I2S5_FUNC,
	I2S6_FUNC,
	I2S7_FUNC,
	I2S8_FUNC,
	I2S9_FUNC,
	I2S10_FUNC,
	I2S11_FUNC,
	I2S12_FUNC,
	I2S13_FUNC,
	I2S14_FUNC,
	I2S15_FUNC,
	I2S16_FUNC,
	I2S17_FUNC,
	PDM0_FUNC,
	PDM1_FUNC,
	PDM2_FUNC,
	PDM3_FUNC,
	PINCTRL_FUNC_MAX,
};

struct audio_pinctrl_set_param {
	/* this flag use for count the func has opened frequency */
	int pinctrl_active_flag[PINCTRL_FUNC_MAX];
	struct mutex active_flag_lock;

	/* snd type */
	uint32_t snd_type;
	/* product type */
	uint32_t product_type;
};

#endif //_XR_AUDIIO_PINCTRL_CONFIG_H_
