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
#include "et5907mv-regulator.h"
#include "dpu_log.h"
#include "osal.h"

#define ET5907MV_REG_LDO_EN			0x03
#define ET5907MV_REG_LDO_EN_MASK	0x7F

#define ET5907MV_REG_LDO1_VSET      0x04
#define ET5907MV_REG_LDO2_VSET		0x05
#define ET5907MV_REG_LDO3_VSET		0x06
#define ET5907MV_REG_LDO4_VSET		0x07
#define ET5907MV_REG_LDO5_VSET		0x08
#define ET5907MV_REG_LDO6_VSET		0x09
#define ET5907MV_REG_LDO7_VSET		0x0A

static uint8_t et5907mv_ldo_enable_status = 0;
static bool et5907mv_inited = false;
static bool et5907mv_i2c_disabled = false;

static int et5907mv_i2c_write(uint8_t reg, uint8_t value)
{
	uint32_t id = I2C_BUS_29;
	uint16_t addr = 0x35;
	uint32_t reg_len = 1;
	uint32_t data_len = 1;
	uint8_t buf_w[32] = {0};
	int ret;

	if (et5907mv_i2c_disabled) {
		DPU_ERROR("et5907mv i2c disabled, skip reg:0x%x\n", reg);
		return -1;
	}

	buf_w[0] = value;
	ret = i2c_write(id, addr, reg, reg_len, buf_w, data_len);
	if (ret) {
		DPU_ERROR("i2c write failed, reg:0x%x, value:0x%x\n", reg, value);
		return ret;
	}

	DPU_INFO("reg:0x%x, write:0x%x\n", reg, value);
	return 0;
}

static int et5907mv_i2c_read(uint8_t reg, uint8_t *value)
{
	uint32_t id = I2C_BUS_29;
	uint16_t addr = 0x35;
	uint32_t reg_len = 1;
	uint32_t data_len = 1;
	uint8_t buf_r[32] = {0};
	int ret;

	ret = i2c_read(id, addr, reg, reg_len, buf_r, data_len);
	if (ret) {
		DPU_ERROR("i2c read failed, reg:0x%x\n", reg);
		return ret;
	}

	*value = buf_r[0];
	DPU_INFO("reg:0x%x, read:0x%x\n", reg, *value);
	return 0;
}

void et5907mv_power_init(void)
{
	uint8_t chip_id = 0;
	int ret;

	DPU_INFO("\n");
	if (et5907mv_inited) {
		DPU_INFO("et5907mv already inited\n");
		return;
	}

	ret = et5907mv_i2c_read(0x00, &chip_id);
	if (ret) {
		DPU_ERROR("et5907mv probe failed, disable subsequent i2c ops\n");
		et5907mv_i2c_disabled = true;
		et5907mv_inited = true;
		return;
	}

	ret = et5907mv_i2c_write(0x1C, 0x7F); // mask UVP irq
	if (ret) {
		et5907mv_i2c_disabled = true;
		et5907mv_inited = true;
		return;
	}
	ret = et5907mv_i2c_write(0x11, 0x07); // LDO is not shutdown if a UVP or OCP event occurs
	if (ret) {
		et5907mv_i2c_disabled = true;
		et5907mv_inited = true;
		return;
	}
	et5907mv_inited = true;
}

void et5907mv_ldo4_power_enable(bool enable, uint32_t delay_ms)
{
	DPU_INFO("enter: enable %d\n", enable);
	et5907mv_i2c_write(ET5907MV_REG_LDO4_VSET, 0x3C); // set the voltage of ldo4 to 1.8v
	if (enable) {
		et5907mv_ldo_enable_status = et5907mv_ldo_enable_status | ((1 << 3) & 0x7F);
	} else {
		et5907mv_ldo_enable_status = et5907mv_ldo_enable_status & (~((1 << 3) & 0x7F));
	}
	et5907mv_i2c_write(ET5907MV_REG_LDO_EN, et5907mv_ldo_enable_status);
	dpu_mdelay(delay_ms);
}

void et5907mv_ldo7_power_enable(bool enable, uint32_t delay_ms)
{
	DPU_INFO("enter: enable %d\n", enable);
	et5907mv_i2c_write(ET5907MV_REG_LDO7_VSET, 0xB4); // set the voltage of ldo7 to 3.0v
	if (enable) {
		et5907mv_ldo_enable_status = et5907mv_ldo_enable_status | ((1 << 6) & 0x7F);
	} else {
		et5907mv_ldo_enable_status = et5907mv_ldo_enable_status & (~((1 << 6) & 0x7F));
	}
	et5907mv_i2c_write(ET5907MV_REG_LDO_EN, et5907mv_ldo_enable_status);
	dpu_mdelay(delay_ms);
}

