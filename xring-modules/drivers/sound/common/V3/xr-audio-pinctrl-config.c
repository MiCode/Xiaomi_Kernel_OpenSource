// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/of.h>
#include <linux/device.h>
#include <linux/stddef.h>
#include <linux/types.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/atomic.h>
#include <linux/module.h>
#include <linux/regmap.h>
#include <linux/debugfs.h>
#include <linux/platform_device.h>
#include <linux/pinctrl/consumer.h>

#include "xr-audio-pinctrl.h"
#include "xr-audio-log.h"
#include "xr-dai-be.h"
#include "xr-common-ctrl.h"

struct audio_pinctrl_set_param apin_p;

struct audio_pinctrl_desc_s audio_pinctrl_desc[PINCTRL_FUNC_MAX][PIN_STATE_MAX] = {
	{{ "i2s0_init",    I2S0_FUNC, PIN_INIT },
	 { "i2s0_default", I2S0_FUNC, PIN_DEFAULT },
	 { "i2s0_sleep",   I2S0_FUNC, PIN_SLEEP },},

	{{ "i2s1_init",    I2S1_FUNC, PIN_INIT },
	 { "i2s1_default", I2S1_FUNC, PIN_DEFAULT },
	 { "i2s1_sleep",   I2S1_FUNC, PIN_SLEEP },},

	{{ "i2s2_init",    I2S2_FUNC, PIN_INIT },
	 { "i2s2_default", I2S2_FUNC, PIN_DEFAULT },
	 { "i2s2_sleep",   I2S2_FUNC, PIN_SLEEP },},

	{{ "i2s3_init",    I2S3_FUNC, PIN_INIT },
	 { "i2s3_default", I2S3_FUNC, PIN_DEFAULT },
	 { "i2s3_sleep",   I2S3_FUNC, PIN_SLEEP },},

	{{ "i2s4_init",     I2S4_FUNC, PIN_INIT },
	 { "i2s4_default",  I2S4_FUNC, PIN_DEFAULT },
	 { "i2s4_sleep",    I2S4_FUNC, PIN_SLEEP },},

	{{ "i2s5_init",    I2S5_FUNC, PIN_INIT },
	 { "i2s5_default", I2S5_FUNC, PIN_DEFAULT },
	 { "i2s5_sleep",   I2S5_FUNC, PIN_SLEEP },},

	{{ "i2s6_init",    I2S6_FUNC, PIN_INIT },
	 { "i2s6_default", I2S6_FUNC, PIN_DEFAULT },
	 { "i2s6_sleep",   I2S6_FUNC, PIN_SLEEP },},

	{{ "i2s7_init",    I2S7_FUNC, PIN_INIT },
	 { "i2s7_default", I2S7_FUNC, PIN_DEFAULT },
	 { "i2s7_sleep",   I2S7_FUNC, PIN_SLEEP },},

	{{ "i2s8_init",    I2S8_FUNC, PIN_INIT },
	 { "i2s8_default", I2S8_FUNC, PIN_DEFAULT },
	 { "i2s8_sleep",   I2S8_FUNC, PIN_SLEEP },},

	{{ "i2s10_init",    I2S10_FUNC, PIN_INIT },
	 { "i2s10_default", I2S10_FUNC, PIN_DEFAULT },
	 { "i2s10_sleep",   I2S10_FUNC, PIN_SLEEP },},

	{{ "i2s11_init",    I2S11_FUNC, PIN_INIT },
	 { "i2s11_default", I2S11_FUNC, PIN_DEFAULT },
	 { "i2s11_sleep",   I2S11_FUNC, PIN_SLEEP },},

	{{ "i2s12_init",    I2S12_FUNC, PIN_INIT },
	 { "i2s12_default", I2S12_FUNC, PIN_DEFAULT },
	 { "i2s12_sleep",   I2S12_FUNC, PIN_SLEEP },},

	{{ "i2s13_init",    I2S13_FUNC, PIN_INIT },
	 { "i2s13_default", I2S13_FUNC, PIN_DEFAULT },
	 { "i2s13_sleep",   I2S13_FUNC, PIN_SLEEP },},

	{{ "i2s14_init",    I2S14_FUNC, PIN_INIT },
	 { "i2s14_default", I2S14_FUNC, PIN_DEFAULT },
	 { "i2s14_sleep",   I2S14_FUNC, PIN_SLEEP },},

	{{ "i2s15_init",    I2S15_FUNC, PIN_INIT },
	 { "i2s15_default", I2S15_FUNC, PIN_DEFAULT },
	 { "i2s15_sleep",   I2S15_FUNC, PIN_SLEEP },},

	{{ "i2s16_init",    I2S16_FUNC, PIN_INIT },
	 { "i2s16_default", I2S16_FUNC, PIN_DEFAULT },
	 { "i2s16_sleep",   I2S16_FUNC, PIN_SLEEP },},

	{{ "i2s17_init",    I2S17_FUNC, PIN_INIT },
	 { "i2s17_default", I2S17_FUNC, PIN_DEFAULT },
	 { "i2s17_sleep",   I2S17_FUNC, PIN_SLEEP },},

	{{ "pdm0_init",     PDM0_FUNC, PIN_INIT },
	 { "pdm0_default",  PDM0_FUNC, PIN_DEFAULT },
	 { "pdm0_sleep",    PDM0_FUNC, PIN_SLEEP },},

	{{ "pdm1_init",     PDM1_FUNC, PIN_INIT },
	 { "pdm1_default",  PDM1_FUNC, PIN_DEFAULT },
	 { "pdm1_sleep",    PDM1_FUNC, PIN_SLEEP },},

	{{ "pdm2_init",     PDM2_FUNC, PIN_INIT },
	 { "pdm2_default",  PDM2_FUNC, PIN_DEFAULT },
	 { "pdm2_sleep",    PDM2_FUNC, PIN_SLEEP },},

	{{ "pdm3_init",     PDM3_FUNC, PIN_INIT },
	 { "pdm3_default",  PDM3_FUNC, PIN_DEFAULT },
	 { "pdm3_sleep",    PDM3_FUNC, PIN_SLEEP },},

};

struct aud_epu_dev_pin_desc epu_dev_pin_desc_table[EPU_DEV_T_MAX] = {
	{EPU_MODEM_T,     I2S3_FUNC},
	{EPU_HDMI_T,      I2S6_FUNC},
	{EPU_FM_T,        I2S5_FUNC},
	{EPU_HFP_PHONE_T, I2S0_FUNC},
	{EPU_DPIN_T,      I2S3_FUNC},
};

int aud_epu_dev_port_func_get(enum audio_epu_device_type epu_dev)
{
	return epu_dev_pin_desc_table[epu_dev].func_t;
}

static int xr_audio_pinctrl_flag_set(u8 func_type, u8 action,
	char *pinctrl_state)
{
	struct audio_pinctrl_pdata *pinctrl_p = xr_audio_pinctrl_pdata_get();
	int ret = 0;

	AUD_LOG_DBG(AUD_COMM, "func_type: %d,action:%d,pinctrl_state: %s.",
		func_type, action, pinctrl_state);
	mutex_lock(&apin_p.active_flag_lock);
	if (action == PIN_DEFAULT) {
		if (func_type == PDM0_FUNC || func_type == PDM3_FUNC) {
			ret = xr_audio_pinctrl_func_set(pinctrl_p, pinctrl_state);
			if (ret)
				goto set_fail;
		} else {
			if (!apin_p.pinctrl_active_flag[func_type]) {
				ret = xr_audio_pinctrl_func_set(pinctrl_p, pinctrl_state);
				if (ret)
					goto set_fail;
			}
		}
		apin_p.pinctrl_active_flag[func_type]++;
		AUD_LOG_DBG(AUD_COMM, "pinctrl_active_flag:%d.",
			apin_p.pinctrl_active_flag[func_type]);
	}
	if (action == PIN_SLEEP) {
		if (!apin_p.pinctrl_active_flag[func_type])
			goto set_fail;
		apin_p.pinctrl_active_flag[func_type]--;
		AUD_LOG_DBG(AUD_COMM, "pinctrl_active_flag:%d.",
			apin_p.pinctrl_active_flag[func_type]);
		if (func_type == PDM0_FUNC || func_type == PDM3_FUNC) {
			if (!apin_p.pinctrl_active_flag[PDM0_FUNC] &&
				!apin_p.pinctrl_active_flag[PDM3_FUNC]) {
				ret = xr_audio_pinctrl_func_set(pinctrl_p, pinctrl_state);
				if (ret) {
					apin_p.pinctrl_active_flag[func_type]++;
					goto set_fail;
				}
			}
		} else {
			if (!apin_p.pinctrl_active_flag[func_type]) {
				ret = xr_audio_pinctrl_func_set(pinctrl_p, pinctrl_state);
				if (ret) {
					apin_p.pinctrl_active_flag[func_type]++;
					goto set_fail;
				}
			}
		}
	}
set_fail:
	mutex_unlock(&apin_p.active_flag_lock);
	return ret;
}

int xr_audio_pinctrl_switch_state(u8 func_type, u8 action)
{
	struct audio_pinctrl_desc_s *p_desc = NULL;
	int ret = 0;
	int i, j;

	for (i = 0; i < PINCTRL_FUNC_MAX; i++) {
		for (j = 0; j < PIN_STATE_MAX; j++) {
			p_desc = &audio_pinctrl_desc[i][j];
			if ((func_type == p_desc->func_type) && (action == p_desc->action)) {
				ret = xr_audio_pinctrl_flag_set(func_type, action,
					p_desc->pinctrl_state);
				if (ret)
					return ret;
			}
		}
	}
	return ret;
}
EXPORT_SYMBOL(xr_audio_pinctrl_switch_state);

static int xr_audio_pdm_pinctrl_func_set(int port_id, u8 action)
{
	int pdm_dev_type = xr_pdm_dev_type_query();
	int ret = -1;

	if (port_id != XR_PDM) {
		AUD_LOG_ERR(AUD_COMM, "not pdm port id:%d.", port_id);
		return -1;
	}

	AUD_LOG_DBG(AUD_COMM, "pdm dev type:%d.", pdm_dev_type);
	switch (pdm_dev_type) {
	case PDM0:
		ret = xr_audio_pinctrl_switch_state(PDM0_FUNC, action);
		break;
	case PDM1:
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		break;
	case PDM2:
		ret = xr_audio_pinctrl_switch_state(PDM2_FUNC, action);
		break;
	case PDM3:
		ret = xr_audio_pinctrl_switch_state(PDM3_FUNC, action);
		break;
	case PDM0_1:
		ret = xr_audio_pinctrl_switch_state(PDM0_FUNC, action);
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		break;
	case PDM0_1_2:
		ret = xr_audio_pinctrl_switch_state(PDM0_FUNC, action);
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		ret = xr_audio_pinctrl_switch_state(PDM2_FUNC, action);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport pdm dev type:%d.", pdm_dev_type);
		break;
	}

	return ret;
}

static int xr_udp_port_pinctrl_func_set(int port_id, bool en)
{
	u8 action;
	int ret = 0;

	if (en == true)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	AUD_LOG_DBG(AUD_COMM, "port_id=%d, action=%d", port_id, action);
	switch (port_id) {
	case XR_I2S0_RX:
	case XR_I2S0_TX:
		ret = xr_audio_pinctrl_switch_state(I2S0_FUNC, action);
		break;
	case XR_I2S2_RX:
	case XR_I2S2_TX:
		ret = xr_audio_pinctrl_switch_state(I2S2_FUNC, action);
		break;
	case XR_I2S3_RX:
	case XR_I2S3_TX:
		ret = xr_audio_pinctrl_switch_state(I2S3_FUNC, action);
		break;
	case XR_I2S6_RX:
	case XR_I2S6_TX:
		ret = xr_audio_pinctrl_switch_state(I2S6_FUNC, action);
		break;
	case XR_I2S8_RX:
	case XR_I2S8_TX:
		ret = xr_audio_pinctrl_switch_state(I2S8_FUNC, action);
		break;
	case XR_I2S11_RX:
	case XR_I2S11_TX:
		ret = xr_audio_pinctrl_switch_state(I2S11_FUNC, action);
		break;
	case XR_I2S7_8_RX:
	case XR_I2S7_8_TX:
		ret = xr_audio_pinctrl_switch_state(I2S8_FUNC, action);
		break;
	case XR_PDM:
		ret = xr_audio_pdm_pinctrl_func_set(XR_PDM, action);
		break;
	case XR_PDM1:
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		break;
	case XR_PDM2:
		ret = xr_audio_pinctrl_switch_state(PDM2_FUNC, action);
		break;
	case XR_VAD_PDM3:
		ret = xr_audio_pinctrl_switch_state(PDM3_FUNC, action);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unused port_id=%d", port_id);
		break;
	};

	if (ret)
		AUD_LOG_ERR(AUD_COMM, "i2s pinctrl set fail");

	return ret;
}

static int xr_udp_pad_port_pinctrl_func_set(int port_id, bool en)
{
	u8 action;
	int ret = 0;

	if (en == true)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	AUD_LOG_DBG(AUD_COMM, "port_id=%d, action=%d", port_id, action);
	switch (port_id) {
	case XR_I2S0_RX:
	case XR_I2S0_TX:
		ret = xr_audio_pinctrl_switch_state(I2S0_FUNC, action);
		break;
	case XR_I2S2_RX:
	case XR_I2S2_TX:
		ret = xr_audio_pinctrl_switch_state(I2S2_FUNC, action);
		break;
	case XR_I2S7_RX:
	case XR_I2S7_TX:
		ret = xr_audio_pinctrl_switch_state(I2S7_FUNC, action);
		break;
	case XR_I2S11_RX:
	case XR_I2S11_TX:
		ret = xr_audio_pinctrl_switch_state(I2S11_FUNC, action);
		break;
	case XR_PDM:
		ret = xr_audio_pdm_pinctrl_func_set(XR_PDM, action);
		break;
	case XR_PDM1:
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		break;
	case XR_PDM2:
		ret = xr_audio_pinctrl_switch_state(PDM2_FUNC, action);
		break;
	case XR_VAD_PDM3:
		ret = xr_audio_pinctrl_switch_state(PDM3_FUNC, action);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unused port_id=%d", port_id);
		break;
	};

	if (ret)
		AUD_LOG_ERR(AUD_COMM, "i2s pinctrl set fail");

	return ret;
}


static int xr_q18_port_pinctrl_func_set(int port_id, bool en)
{
	u8 action;
	int ret = 0;

	if (en == true)
		action = PIN_DEFAULT;
	else
		action = PIN_SLEEP;

	AUD_LOG_DBG(AUD_COMM, "port_id=%d, action=%d", port_id, action);
	switch (port_id) {
	case XR_I2S0_RX:
	case XR_I2S0_TX:
		ret = xr_audio_pinctrl_switch_state(I2S0_FUNC, action);
		break;
	case XR_I2S3_RX:
	case XR_I2S3_TX:
		ret = xr_audio_pinctrl_switch_state(I2S3_FUNC, action);
		break;
	case XR_I2S6_RX:
	case XR_I2S6_TX:
		ret = xr_audio_pinctrl_switch_state(I2S6_FUNC, action);
		break;
	case XR_I2S11_RX:
	case XR_I2S11_TX:
		ret = xr_audio_pinctrl_switch_state(I2S11_FUNC, action);
		break;
	case XR_PDM:
		ret = xr_audio_pdm_pinctrl_func_set(XR_PDM, action);
		break;
	case XR_PDM1:
		ret = xr_audio_pinctrl_switch_state(PDM1_FUNC, action);
		break;
	case XR_PDM2:
		ret = xr_audio_pinctrl_switch_state(PDM2_FUNC, action);
		break;
	case XR_VAD_PDM3:
		ret = xr_audio_pinctrl_switch_state(PDM3_FUNC, action);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unused port_id=%d", port_id);
		break;
	};

	if (ret)
		AUD_LOG_ERR(AUD_COMM, "i2s pinctrl set fail");

	return ret;
}


int xr_audio_port_pinctrl_func_set(int port_id, bool en)
{
	int ret = 0;

	switch (apin_p.snd_type) {
	case SND_TYPE_PAD:
		ret = xr_udp_pad_port_pinctrl_func_set(port_id, en);
		break;
	case SND_TYPE_PHONE:
	default:
		if (apin_p.product_type == PRODUCT_TYPE_Q18)
			ret = xr_q18_port_pinctrl_func_set(port_id, en);
		else
			ret = xr_udp_port_pinctrl_func_set(port_id, en);
		break;
	}

	return ret;
}
EXPORT_SYMBOL(xr_audio_port_pinctrl_func_set);

void xr_audio_pinctrl_product_type_set(int type, int p_type)
{
	apin_p.snd_type = type;
	apin_p.product_type = p_type;
}
EXPORT_SYMBOL(xr_audio_pinctrl_product_type_set);

void audio_pinctrl_set_param_init(void)
{
	mutex_init(&apin_p.active_flag_lock);
}
