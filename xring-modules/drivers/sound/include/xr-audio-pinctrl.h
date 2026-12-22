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
#ifndef XR_AUDIO_PINCTRL_H_
#define XR_AUDIO_PINCTRL_H_

#include <linux/pinctrl/consumer.h>

#include "xr-audio-pinctrl-config.h"

enum audio_pinctrl_s {
	PIN_INIT,
	PIN_DEFAULT,
	PIN_SLEEP,
	PIN_STATE_MAX,
};

enum audio_epu_device_type {
	EPU_MODEM_T,
	EPU_HDMI_T,
	EPU_FM_T,
	EPU_HFP_PHONE_T,
	EPU_DPIN_T,
	EPU_DEV_T_MAX,
};

struct audio_pinctrl_desc_s {
	char *pinctrl_state;
	u8 func_type;
	u8 action;
};

struct audio_pinctrl_pdata {
	struct device *dev;
	struct pinctrl *pinctrl_t;
	struct mutex pinctrl_lock;

	const char *bind_product;
};

struct aud_epu_dev_pin_desc {
	enum audio_epu_device_type dev_id;
	enum audio_pinctrl_e func_t;
};

struct audio_pinctrl_pdata *xr_audio_pinctrl_pdata_get(void);
int xr_audio_pinctrl_func_set(struct audio_pinctrl_pdata *pinctrl_p,
	char *pinctrl_state);

void audio_pinctrl_set_param_init(void);

int xr_audio_pinctrl_switch_state(u8 func_type, u8 action);
int xr_audio_port_pinctrl_func_set(int port_id, bool en);
int aud_epu_dev_port_func_get(enum audio_epu_device_type epu_dev);
void xr_audio_pinctrl_product_type_set(int type, int p_type);

#endif //_XR_AUDIO_PINCTRL_H_
