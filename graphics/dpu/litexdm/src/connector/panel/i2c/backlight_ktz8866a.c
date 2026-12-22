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

#include <Library/BoardProjectInfo.h>
#include "backlight_ktz8866a.h"
#include "dpu_log.h"
#include "osal.h"
#include "backlight_ktz_8866a_reg.h"

struct backlight_i2c_bus_info g_ktz8866a_i2c_bus_info;

static void aw37504_i2c_write(uint8_t reg, uint8_t value)
{
	uint32_t id = g_ktz8866a_i2c_bus_info.bias_ic_bus_id;
	uint16_t addr = 0x3e;
	uint32_t reg_len = 1;
	uint32_t data_len = 1;
	uint8_t buf_r[32] = {0};
	uint8_t buf_w[32] = {0};
	int ret;

	buf_w[0] = value;
	ret = i2c_write(id, addr, reg, reg_len, buf_w, data_len);
	if (ret) {
		DPU_ERROR("aw37504 I2C_BUS_%d write reg 0x%x value 0x%x failed\n",
				id, reg, value);
		return;
	}

	buf_r[0] = 0;
	ret = i2c_read(id, addr, reg, reg_len, buf_r, data_len);
	if (ret)
		DPU_ERROR("aw37504 I2C_BUS_%d read reg 0x%x failed\n", id, reg);
}

static void aw37504_config(void)
{
	DPU_DEBUG("+\n");

	/* set the voltage of vsp/vsn to 6v */
	aw37504_i2c_write(AW37504_VOUTP, 0x12);
	aw37504_i2c_write(AW37504_VOUTN, 0x12);
	aw37504_i2c_write(AW37504_APPS, 0x5B);
	aw37504_i2c_write(AW37504_CTRL, 0x09);

	DPU_DEBUG("-\n");
}

static void ktz8866a_i2c_write(uint8_t reg, uint8_t value)
{
	uint16_t addr = 0x11;
	uint32_t reg_len = 1;
	uint32_t data_len = 1;
	uint8_t buf_r[32] = {0};
	uint8_t buf_w[32] = {0};
	uint32_t id;
	int i, ret = 0;

	buf_w[0] = value;

	for (i = 0; i < g_ktz8866a_i2c_bus_info.bus_id_size; ++i) {
		id = g_ktz8866a_i2c_bus_info.bus_id[i];
		ret = i2c_write(id, addr, reg, reg_len, buf_w,  data_len);
		if(ret)
			DPU_ERROR("I2C_BUS_%d write reg 0x%x value 0x%x failed\n",
					id, reg, value);
	}

	for (i = 0; i < g_ktz8866a_i2c_bus_info.bus_id_size; ++i) {
		buf_r[0] = 0;
		id = g_ktz8866a_i2c_bus_info.bus_id[i];
		ret = i2c_read(id, addr, reg, reg_len, buf_r, data_len);
		if (ret)
			DPU_ERROR("I2C_BUS_%d read reg 0x%x failed\n", id, reg);
	}
}

void ktz8866a_set_backlight(unsigned int backlight_level)
{
	int exponential_bl = backlight_level;
	int brightness = 0;
	const int normal_max_dvb = 1433;
	unsigned int v[2];

	DPU_DEBUG("+\n");

	if (exponential_bl <= BL_LEVEL_MAX) {
		exponential_bl = (exponential_bl * normal_max_dvb) / 2047;
	} else if (exponential_bl <= BL_LEVEL_MAX_HBM) {
		exponential_bl = ((exponential_bl - 2048) * (2047 - normal_max_dvb)) / 2047 + normal_max_dvb;
	} else {
		DPU_ERROR("ktz8866a backlight out of 4095 too large!!!\n");
	}

	if (exponential_bl >= 0 && exponential_bl < (ARRAY_SIZE(ktz8866a_bl_level_remap)))
		brightness = ktz8866a_bl_level_remap[exponential_bl];

	if (brightness < 0 || brightness > BL_LEVEL_MAX) {
		DPU_ERROR("ktz8866a backlight out of 2047 too large!!!\n");
	}

	if (brightness > 0) {
		ktz8866a_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x7f);
		DPU_DEBUG("ktz8866a backlight enable,dimming close");
	} else if (brightness == 0) {
		ktz8866a_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x3f);
		DPU_DEBUG("ktz8866a backlight disable,dimming close");
	}
	v[0] = (brightness >> 3) & 0xff;
	v[1] = brightness & 0x7;
	DPU_INFO("ktz8866a get backlight_level: %d, exponential_bl: %d, reg: %d ,MSB: 0x%02x, LSB: 0x%02x\n",
			backlight_level, exponential_bl, brightness, v[0], v[1]);
	ktz8866a_i2c_write(KTZ8866_DISP_BB_LSB, v[1]);
	ktz8866a_i2c_write(KTZ8866_DISP_BB_MSB, v[0]);
	DPU_DEBUG("-\n");
}

void ktz8866a_power_on(void)
{
	DPU_DEBUG("+\n");

	aw37504_config();

	ktz8866a_i2c_write(KTZ8866_DISP_BC1, 0x93);/* Backlight OVP 23.9V, exponential mapping, enable PWM*/
	ktz8866a_i2c_write(KTZ8866_DISP_FULL_CURRENT, 0xF9);
	ktz8866a_i2c_write(KTZ8866_DISP_BC2, 0xCD);
	/* set bl as 0 */
	ktz8866a_i2c_write(KTZ8866_DISP_BB_LSB, 0);
	ktz8866a_i2c_write(KTZ8866_DISP_BB_MSB, 0);
	/* enable the bl device */
	ktz8866a_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x7F);
	DPU_DEBUG("-\n");
}

void ktz8866a_power_off(void)
{
	DPU_DEBUG("+\n");

	ktz8866a_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x0);

	DPU_DEBUG("-\n");
}

void ktz8866a_init(struct backlight_i2c_bus_info *i2c_bus_info)
{
	int i;

	g_ktz8866a_i2c_bus_info = *i2c_bus_info;

	for (i = 0; i < g_ktz8866a_i2c_bus_info.bus_id_size; ++i) {
		DPU_INFO("bus_id[%d]:%d\n", i, g_ktz8866a_i2c_bus_info.bus_id[i]);
	}

	DPU_INFO("bias bus id: %d\n", g_ktz8866a_i2c_bus_info.bias_ic_bus_id);
}
