/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef _DSI_BACKLIGHT_H_
#define _DSI_BACKLIGHT_H_

#include <drm/drm_connector.h>

#include "dsi_display.h"

/**
 * dsi_backlight_type - backlight setting type, i2c or cmd
 * @DSI_BACKLIGHT_TYPE_CMD: setting backlight by cmd
 * @DSI_BACKLIGHT_TYPE_I2C: setting backlight by i2c
 * @DSI_BACKLIGHT_TYPE_MAX:  invalid backlight setting method
 */
enum dsi_backlight_type {
	DSI_BACKLIGHT_TYPE_CMD = 0,
	DSI_BACKLIGHT_TYPE_I2C,
	DSI_BACKLIGHT_TYPE_MAX,
};

/**
 * dsi_backlight_i2c_type - i2c backlight setting type, i2c or cmd
 * @DSI_BACKLIGHT_I2C_TYPE_KTZ8866: setting backlight by cmd
 * @DSI_BACKLIGHT_I2C_TYPE_KTZ8866A:
 * @DSI_BACKLIGHT_I2C_TYPE_KTZ8866_K81: setting backlight for K81 panel
 * @DSI_BACKLIGHT_I2C_TYPE_KTZ8866B:
 * @DSI_BACKLIGHT_I2C_TYPE_MAX:  invalid backlight setting method
 */
enum dsi_backlight_i2c_type {
	DSI_BACKLIGHT_I2C_TYPE_KTZ8866 = 0,
	DSI_BACKLIGHT_I2C_TYPE_KTZ8866A,
	DSI_BACKLIGHT_I2C_TYPE_KTZ8866_K81,
	DSI_BACKLIGHT_I2C_TYPE_KTZ8866B,
	DSI_BACKLIGHT_I2C_TYPE_MAX,
};

struct dsi_backlight_i2c_info {
	bool available;
	const char *name;
	int (*init)(void);
	int (*update_backlight)(unsigned int backlight);
#ifdef MI_DISPLAY_MODIFY
	void (*pre_power_on)(void);
#endif
	void (*power_on)(void);
	void (*power_off)(void);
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
struct dsi_backlight_info {
	u32 brightness_min_level;
	u32 brightness_max_level;
	u32 brightness_init_level;
	u32 brightness;
	u32 current_brightness;

	enum dsi_backlight_type bl_type;
	enum dsi_backlight_i2c_type i2c_type;
	const char *i2c_driver_name;
#ifdef MI_DISPLAY_MODIFY
	bool bl_inverted_dbv;
	u32 actual_brightness_max_level;
#endif
};

struct dsi_backlight {
	struct backlight_device *bl_device;

	struct dsi_display *display;
	struct dsi_backlight_info bl_info;
	struct delayed_work power_on_work;
	bool enabled;
	struct mutex bl_lock;
	bool is_panel_power_up;

	uint64_t setting_times[CMD_TRANSFER_TYPE_MAX];
};

inline void dsi_backlight_lock(struct dsi_backlight *bl);

inline void dsi_backlight_unlock(struct dsi_backlight *bl);

const char *dsi_backlight_type_name_get(int bl_type);

/**
 * dsi_backlight_init - initialize the backlight for display
 * @display: the dsi display structure pointer
 * @dev: the drm_device structure pointer
 * @return returns 0 on success, a negative error code on failure.
 */
int dsi_backlight_init(struct dsi_display *display);

/**
 * dsi_backlight_deinit - deinitialize the backlight for display
 * @display: the dsi display structure pointer
 */
void dsi_backlight_deinit(struct dsi_display *display);

/**
 * dsi_backlight_set - set panel backlight level
 * @backlight: dsi backlight object pointer
 * @backlight_level: the panel backlight level tobe setted
 *
 * Called in backlight_device_set_brightness and protected by
 * dsi_panel_lock and dsi_display_lock.
 * May blocked in async-backlight senario.
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_backlight_set(struct dsi_backlight *backlight,
		u32 backlight_level, u8 bl_transfer_type);

void dsi_backlight_dump(struct dsi_backlight *backlight);

#ifdef MI_DISPLAY_MODIFY
int dsi_backlight_pre_power_on(struct dsi_backlight *backlight);
#endif

int dsi_backlight_power_on(struct dsi_backlight *backlight, bool need_delay);

int dsi_backlight_power_off(struct dsi_backlight *backlight);

bool need_delay_power_on_backlight(struct dsi_backlight *backlight);

#endif

