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
#include "backlight_ktz_8866_reg.h"
#include "backlight_ktz8866_k81.h"
#include "dpu_log.h"
#include "osal.h"

struct backlight_i2c_bus_info g_ktz8866_k81_i2c_bus_info;

static void ktz8866_k81_i2c_write(uint8_t reg, uint8_t value)
{
	uint16_t addr = 0x11;
	uint32_t reg_len = 1;
	uint32_t data_len = 1;
	uint8_t buf_r[32] = {0};
	uint8_t buf_w[32] = {0};
	uint32_t ret, id, i;

	buf_w[0] = value;

	for (i = 0; i < g_ktz8866_k81_i2c_bus_info.bus_id_size; ++i) {
		id = g_ktz8866_k81_i2c_bus_info.bus_id[i];
		ret = i2c_write(id, addr, reg, reg_len, buf_w,  data_len);
		if(ret)
			DPU_ERROR("I2C_BUS_%d write reg 0x%x value 0x%x failed\n",
					id, reg, value);
		buf_r[0] = 0;
		i2c_read(id, addr, reg, reg_len, buf_r,data_len);
	}
}

void ktz8866_k81_set_backlight(unsigned int backlight_level)
{
	uint8_t value;

	DPU_DEBUG("+\n");

	value = (backlight_level >> 8) & 0x7;
	ktz8866_k81_i2c_write(KTZ8866_DISP_BB_LSB, value);

	value = backlight_level & 0xFF;
	ktz8866_k81_i2c_write(KTZ8866_DISP_BB_MSB, value);

	ktz8866_k81_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x5F);

	DPU_DEBUG("-\n");
}

void ktz8866_k81_pre_power_on(void)
{
	DPU_DEBUG("+\n");
	ktz8866_k81_i2c_write(KTZ8866_DISP_BC1, 0x52);
	ktz8866_k81_i2c_write(KTZ8866_DISP_FULL_CURRENT, 0x91);
	ktz8866_k81_i2c_write(KTZ8866_DISP_BC2, 0xCD);
	ktz8866_k81_i2c_write(KTZ8866_DISP_BIAS_CONF1, 0x9F);
	DPU_DEBUG("-\n");
}

void ktz8866_k81_power_on(void)
{
	DPU_DEBUG("+\n");
	/* set bl as 0 */
	ktz8866_k81_i2c_write(KTZ8866_DISP_BB_LSB, 0);
	ktz8866_k81_i2c_write(KTZ8866_DISP_BB_MSB, 0);
	/* enable the bl device */
	ktz8866_k81_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x5F);
	DPU_DEBUG("-\n");
}

void ktz8866_k81_power_off(void)
{
	DPU_DEBUG("+\n");

	ktz8866_k81_i2c_write(KTZ8866_DISP_BL_ENABLE, 0x0);

	DPU_DEBUG("-\n");
}

void ktz8866_k81_init(struct backlight_i2c_bus_info *i2c_bus_info)
{
	int i;

	g_ktz8866_k81_i2c_bus_info = *i2c_bus_info;

	for (i = 0; i < g_ktz8866_k81_i2c_bus_info.bus_id_size; ++i)
		DPU_INFO("bus_id[%d]:%d\n", i, g_ktz8866_k81_i2c_bus_info.bus_id[i]);

	DPU_INFO("bias bus id: %d\n", g_ktz8866_k81_i2c_bus_info.bias_ic_bus_id);
}
