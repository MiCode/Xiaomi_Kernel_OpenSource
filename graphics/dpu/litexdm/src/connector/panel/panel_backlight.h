// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#ifndef _PANEL_BACKLIGHT_H_
#define _PANEL_BACKLIGHT_H_

#include "i2c/i2c_common.h"

enum backlight_set_type {
	BACKLIGHT_SET_BY_I2C,
	BACKLIGHT_SET_BY_DSI,
	BACKLIGHT_SET_MAX,
};

/**
 * backlight_i2c_type - i2c backlight setting type, i2c or cmd
 * @BACKLIGHT_I2C_TYPE_KTZ8866: setting backlight by cmd
 * @BACKLIGHT_I2C_TYPE_KTZ8866A:
 * @BACKLIGHT_I2C_TYPE_KTZ8866_K81: setting backlight for K81 panel
 * @BACKLIGHT_I2C_TYPE_KTZ8866B: setting backlight for Q81A panel
 * @BACKLIGHT_I2C_TYPE_MAX:  invalid backlight setting method
 */
enum backlight_i2c_type {
	BACKLIGHT_I2C_TYPE_KTZ8866 = 0,
	BACKLIGHT_I2C_TYPE_KTZ8866A,
	BACKLIGHT_I2C_TYPE_KTZ8866_K81,
	BACKLIGHT_I2C_TYPE_KTZ8866B,
	BACKLIGHT_I2C_TYPE_MAX,
};


struct backlight_i2c_info {
	bool available;
	const char *name;
	void (*update_backlight)(unsigned int backlight);
	void (*pre_power_on)(void);
	void (*power_on)(void);
	void (*power_off)(void);
	void (*init)(struct backlight_i2c_bus_info *i2c_bus_info);
};

/**
 * dsi_backlight_info - backlight configure info
 * @brightness_min_level: min brightness level
 * @brightness_max_level: max brightness level
 * @brightness_init_level: init brightness level
 * @brightness: panel brightness value cache, when the panel is power on,
 * the cached brightness value will be used to restore the panel brightness state.
 * @current_brightness: the current brightness in panel
 * @backlight_type: the backlight setting type, dcs cmd or i2c
 * @i2c_driver_name: i2c driver name
 *
 */
struct panel_backlight_info {
	uint32_t brightness_min_level;
	uint32_t brightness_max_level;
	uint32_t brightness_init_level;
	uint32_t brightness;
	uint32_t current_brightness;

	enum backlight_set_type bl_type;
	enum backlight_i2c_type i2c_type;
	struct backlight_i2c_bus_info i2c_bus_info;
	const char *i2c_driver_name;

};

struct panel_backlight {
	struct panel_backlight_info bl_info;
	bool enabled;
};

int panel_backlight_init(struct panel_backlight *backlight,
		const char *panel_node_name);
void panel_backlight_deinit(struct panel_backlight *bl);
int32_t panel_set_backlight(struct platform_device *pdev, uint32_t id, void *value);
int32_t panel_backlight_power_on(struct platform_device *pdev, uint32_t id, void *value);
int32_t panel_backlight_pre_power_on(struct platform_device *pdev);

#endif