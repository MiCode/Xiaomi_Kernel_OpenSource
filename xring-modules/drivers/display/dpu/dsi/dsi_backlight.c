// SPDX-License-Identifier: GPL-2.0-only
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

#include <display/xring_dpu_drm.h>
#include <linux/backlight.h>
#include <drm/drm_device.h>
#include <soc/xring/trace_hook_set.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>

#include "backlight/backlight_ktz8866a.h"
#include "backlight/backlight_ktz8866.h"
#include "backlight/backlight_ktz8866_k81.h"
#include "backlight/backlight_ktz8866b.h"
#include "dpu_cont_display.h"
#include "dsi_backlight.h"
#include "dsi_connector.h"

#ifdef MI_DISPLAY_MODIFY
#include "mi_dsi_display.h"
#include "mi_dsi_panel.h"
#endif


#define BL_NODE_NAME_SIZE 32
#define I2C_BACKLIGHT_ON_DELAY_MS 40

/* NOTE: add new i2c driver ops in here */
static struct dsi_backlight_i2c_info i2c_infos[DSI_BACKLIGHT_I2C_TYPE_MAX] = {
	{
		.available = true,
		.name = "ktz8866",
		.init = ktz8866_init,
		.update_backlight = ktz8866_update_status,
		.power_on = ktz8866_power_on,
		.power_off = ktz8866_power_off,
	},
	{
		.available = true,
		.name = "ktz8866a",
		.init = ktz8866a_init,
		.update_backlight = ktz8866a_update_status,
		.power_on = ktz8866a_power_on,
		.power_off = ktz8866a_power_off,
	},
	{
		.available = true,
		.name = "ktz8866_k81",
		.init = ktz8866_k81_init,
		.update_backlight = ktz8866_k81_update_status,
		.power_on = ktz8866_k81_power_on,
		.power_off = ktz8866_k81_power_off,
	},
	{
		.available = true,
		.name = "ktz8866b",
		.init = ktz8866b_init,
		.update_backlight = ktz8866b_update_status,
#ifdef MI_DISPLAY_MODIFY
		.pre_power_on = ktz8866b_pre_power_on,
#endif
		.power_on = ktz8866b_power_on,
		.power_off = ktz8866b_power_off,
	},
};

static const char *dsi_backlight_i2c_name_get(int i2c_type)
{
	if (i2c_type < 0 || i2c_type >=  DSI_BACKLIGHT_I2C_TYPE_MAX)
		return "invalid";

	if (i2c_infos[i2c_type].available == false)
		return "not available";

	return i2c_infos[i2c_type].name;
}

const char *dsi_backlight_type_name_get(int bl_type)
{
	switch (bl_type) {
	case DSI_BACKLIGHT_TYPE_CMD:
		return "CMD";
	case DSI_BACKLIGHT_TYPE_I2C:
		return "I2C";
	default:
		return "INVALID";
	}
}

inline void dsi_backlight_lock(struct dsi_backlight *bl)
{
	static int count;

	DSI_DEBUG("request bl_lock %d\n", count);
	mutex_lock(&bl->bl_lock);
	count++;
}

inline void dsi_backlight_unlock(struct dsi_backlight *bl)
{
	static int count;

	DSI_DEBUG("release bl_lock %d\n", count);
	mutex_unlock(&bl->bl_lock);
	count++;
}

static int __dsi_backlight_power_on(struct dsi_backlight *backlight)
{
	struct dsi_backlight_info *bl_info;

	bl_info = &backlight->bl_info;
	if (bl_info->bl_type != DSI_BACKLIGHT_TYPE_I2C) {
		DSI_DEBUG("not i2c, skip backlight module powre on\n");
		return 0;
	}

	if (unlikely(!backlight->enabled)) {
		DSI_INFO("backlight is disabled, skip backlight powre on\n");
		return 0;
	}

	if (unlikely(bl_info->i2c_type >= DSI_BACKLIGHT_I2C_TYPE_MAX)) {
		DSI_ERROR("get invalid i2c type %d\n", bl_info->i2c_type);
		return -EINVAL;
	}

	if (unlikely(!i2c_infos[bl_info->i2c_type].power_on)) {
		DSI_ERROR("get invalid i2c ops %pK\n", i2c_infos[bl_info->i2c_type].power_on);
		return -EINVAL;
	}

	i2c_infos[bl_info->i2c_type].power_on();

	return 0;
}

#ifdef MI_DISPLAY_MODIFY
int dsi_backlight_pre_power_on(struct dsi_backlight *backlight)
{
	struct dsi_backlight_info *bl_info;

	if (unlikely(!backlight)) {
		DSI_ERROR("get invalid params %pK\n", backlight);
		return -EINVAL;
	}

	bl_info = &backlight->bl_info;
	if (bl_info->bl_type != DSI_BACKLIGHT_TYPE_I2C)
		return 0;

	if (unlikely(!backlight->enabled))
		return 0;

	if (unlikely(bl_info->i2c_type >= DSI_BACKLIGHT_I2C_TYPE_MAX))
		return -EINVAL;

	if (!i2c_infos[bl_info->i2c_type].pre_power_on)
		return 0;

	i2c_infos[bl_info->i2c_type].pre_power_on();

	return 0;
}
#endif

int dsi_backlight_power_on(struct dsi_backlight *backlight, bool need_delay)
{
	u32 frame_duration_ms;
	int ret = 0;

	if (unlikely(!backlight)) {
		DSI_ERROR("get invalid params %pK\n", backlight);
		return -EINVAL;
	}

	memset(&backlight->setting_times, 0, sizeof(backlight->setting_times));

	if (!need_delay) {
		ret = __dsi_backlight_power_on(backlight);
		if (ret)
			DSI_ERROR("failed to power on backlight, ret %d\n", ret);
		else
			DSI_DEBUG("backlight power on done without delay\n");
		return ret;
	}

	display_frame_duration_get(backlight->display, &frame_duration_ms);
	frame_duration_ms += I2C_BACKLIGHT_ON_DELAY_MS;
	schedule_delayed_work(&backlight->power_on_work,
			msecs_to_jiffies(frame_duration_ms));
	DSI_DEBUG("trigger bl power on after %d ms\n",
			frame_duration_ms);
	return ret;
}

int dsi_backlight_power_off(struct dsi_backlight *backlight)
{
	struct dsi_backlight_info *bl_info;

	if (unlikely(!backlight)) {
		DSI_ERROR("get invalid params %pK\n", backlight);
		return -EINVAL;
	}

	bl_info = &backlight->bl_info;
	if (bl_info->bl_type != DSI_BACKLIGHT_TYPE_I2C) {
		DSI_DEBUG("not i2c, skip backlight module powre off\n");
		return 0;
	}

	if (unlikely(!backlight->enabled)) {
		DSI_INFO("backlight is disabled, skip backlight powre off\n");
		return 0;
	}

	if (unlikely(bl_info->i2c_type >= DSI_BACKLIGHT_I2C_TYPE_MAX)) {
		DSI_ERROR("get invalid i2c type %d\n", bl_info->i2c_type);
		return -EINVAL;
	}

	if (unlikely(!i2c_infos[bl_info->i2c_type].power_off)) {
		DSI_ERROR("get invalid i2c ops %pK\n", i2c_infos[bl_info->i2c_type].power_off);
		return -EINVAL;
	}

	dsi_backlight_lock(backlight);
	/* cancel i2c power on work before power off */
	cancel_delayed_work_sync(&backlight->power_on_work);
	i2c_infos[bl_info->i2c_type].power_off();
	dsi_backlight_unlock(backlight);
	return 0;
}

static int dsi_backlight_cmd_set_send(struct dsi_backlight *backlight,
		u32 brightness, u8 transfer_type, enum dsi_cmd_set_state cmd_state)
{
	enum dsi_cmd_set_type type = DSI_CMD_SET_BACKLIGHT;
	u8 tx_buf[3] = {0x51, 0x00, 0x00};
	struct dsi_cmd_desc cmd = {0};
	struct dsi_cmd_set *cmd_set, temp_cmd_set;
	struct dsi_panel *panel;
	int ret = 0;
#ifdef MI_DISPLAY_MODIFY
	struct mi_dsi_panel_cfg *mi_cfg;
#endif

	panel = backlight->display->panel;
	if (unlikely(!panel->panel_info.current_mode)) {
		DSI_ERROR("current_mode is null\n");
		return -EINVAL;
	}

	/* Make this function re-entry able. */
	if (transfer_type == USE_CMDLIST)
		cmd_set = &panel->panel_info.current_mode->cmd_sets[type];
	else
		cmd_set = &temp_cmd_set;

	cmd_set->cmd_state = cmd_state;
	cmd_set->type = type;
	cmd_set->num_infos = 0;
	cmd_set->num_cmds = 1;
	cmd_set->port_index = DSI_PORT_MAX;
	cmd_set->cmds = &cmd;
	cmd_set->payload_size = 3;

	tx_buf[1] = (brightness & 0xFF00) >> 8;
	tx_buf[2] = brightness & 0xFF;
	cmd.msg.channel = 0;
	cmd.msg.type = 0x39;
	cmd.msg.flags = 0;
	cmd.msg.tx_len = 3;
	cmd.msg.tx_buf = (const void *)tx_buf;
	cmd.msg.rx_len = 0;

	ret = dsi_cmd_set_send(backlight->display, type, cmd_set, transfer_type);
	if (ret)
		DSI_ERROR("failed to send DSI_CMD_SET_BACKLIGHT\n");

#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &panel->mi_panel.mi_cfg;
	if (mi_cfg->xeq_enabled) {
		ret = dsi_cmd_set_send(backlight->display, DSI_CMD_SET_MI_XEQ_SYNC, NULL, transfer_type);
		if (ret)
			DSI_ERROR("failed to send 6C cmd\n");
	}
#endif
	return ret;
}

static int dsi_backlight_set_internal(struct dsi_backlight *backlight,
		u32 brightness, u8 transfer_type)
{
	struct dsi_backlight_info *bl_info = &backlight->bl_info;
	struct dsi_panel *panel;
	enum dsi_cmd_set_state cmd_state = DSI_CMD_SET_STATE_HS;
	int ret;

	panel = backlight->display->panel;
#ifdef MI_DISPLAY_MODIFY
	ret = mi_dsi_panel_backlight_prepare(panel, brightness, transfer_type,
			&cmd_state);
	if (ret) {
		DSI_DEBUG("skip set panel backlight %d, ret %d\n", brightness, ret);
		return 0;
	}
#endif

	switch (bl_info->bl_type) {
	case DSI_BACKLIGHT_TYPE_CMD:
		ret = dsi_backlight_cmd_set_send(backlight, brightness,
				transfer_type, cmd_state);
		break;
	case DSI_BACKLIGHT_TYPE_I2C:
		ret = i2c_infos[bl_info->i2c_type].update_backlight(brightness);
		break;
	default:
		DSI_ERROR("get invalid backlight setting type\n");
		ret = -EINVAL;
		break;
	}

	if (!ret) {
#ifndef MI_DISPLAY_MODIFY
		DSI_INFO("set panel backlight as %d\n", brightness);
#endif
		bl_info->current_brightness = brightness;
		if (brightness != 0)
			bl_info->brightness = brightness;
	} else {
		DSI_ERROR("filed to setting %s backlight %d by cmd, ret %d\n",
				dsi_backlight_type_name_get(bl_info->bl_type),
				brightness, ret);
	}

	if (brightness < 1000)
		set_sr_keypoint(SR_KEYPOINT_DPU_BACKLIGHT_0);
	else if (brightness < 2000)
		set_sr_keypoint(SR_KEYPOINT_DPU_BACKLIGHT_1000);
	else if (brightness < 3000)
		set_sr_keypoint(SR_KEYPOINT_DPU_BACKLIGHT_2000);
	else if (brightness < 4000)
		set_sr_keypoint(SR_KEYPOINT_DPU_BACKLIGHT_3000);
	else
		set_sr_keypoint(SR_KEYPOINT_DPU_BACKLIGHT_4000);

	return ret;
}

static inline u32 dsi_backlight_level_clip(struct dsi_backlight_info *bl_info, u32 backlight_level)
{
	u32 brightness;

	brightness = backlight_level;
	/* 0 indicate the panel power off event, skip clip */
	if (backlight_level) {
		if (brightness > bl_info->brightness_max_level)
			brightness = bl_info->brightness_max_level;
#ifdef MI_DISPLAY_MODIFY
		if (bl_info->actual_brightness_max_level && brightness > bl_info->actual_brightness_max_level)
			brightness = bl_info->actual_brightness_max_level;
#endif
		if (brightness < bl_info->brightness_min_level)
			brightness = bl_info->brightness_min_level;
	}

	return brightness;
}

int dsi_backlight_set(struct dsi_backlight *backlight,
		u32 backlight_level, u8 bl_transfer_type)
{
	struct dsi_backlight_info *bl_info;
	struct dsi_connector *dsi_conn;
	struct dsi_display *display;
	struct dsi_panel *panel;
	u32 brightness;
	int ret = 0;

	if (unlikely(!backlight)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display = backlight->display;

	if (unlikely(!backlight->enabled)) {
		DSI_INFO("[%s] dsi backlight is disabled, bypass the backlight set\n",
				dsi_display_type_name_get(display));
		return 0;
	}

	dsi_conn = to_dsi_connector(display->connector);
	panel = display->panel;

	/* Step 1: Check status. Make sure the power state is consistent with the hardware state. */
	DSI_DEBUG("[%s] set display backlight %d with %s\n",
			dsi_display_type_name_get(display),
			backlight_level, !bl_transfer_type ? "cmdlist" : "cpu");
	if (!dsi_panel_initialized(panel)) {
		DSI_WARN("[%s] failed to set backlight, panel is uninitialized\n",
				dsi_display_type_name_get(display));
		return 0;
	}

#ifdef MI_DISPLAY_MODIFY
	if (is_partial_aod_and_panel_initialized(panel) &&
			panel->mi_panel.sf_transfer_power_mode != HAL_POWERMODE_ON &&
			panel->mi_panel.mi_cfg.fp_unlock_value != FINGERPRINT_UNLOCK_SUCCESS) {
		if (!panel->panel_info.xring_doze_brightness_disable) {
			ret = mi_dsi_display_backlight_set_locked(display, backlight_level, bl_transfer_type);
			return 0;
		}
		DSI_DEBUG("xring bypass doze brightness cmd set, use common brightness cmd set");
	}
#endif

	if (bl_transfer_type == USE_CPU ||
			(bl_transfer_type == USE_CMDLIST && !is_dpu_lp_enabled(DPU_LP_HW_ULPS)))
		dsi_backlight_lock(backlight);

	backlight->setting_times[bl_transfer_type]++;
	if (is_dpu_lp_enabled(DPU_LP_HW_ULPS) &&
			backlight->setting_times[USE_CPU] != 0 &&
			backlight->setting_times[USE_CMDLIST] != 0) {
		DSI_WARN("[%s] not support to set backlight by cmdlist and cpu when hwulps enabled\n",
				dsi_display_type_name_get(display));
		WARN_ONCE(1, "[%s] not support to set backlight by cmdlist and cpu when hwulps enabled\n",
				dsi_display_type_name_get(display));
	}

	/* Make sure that the backlight level in legal range[min, max] or 0. */
	bl_info = &backlight->bl_info;
	brightness = dsi_backlight_level_clip(bl_info, backlight_level);

	/* Excute backlight set and update current brightness if ops is success. */
	ret = dsi_backlight_set_internal(backlight, brightness,
			bl_transfer_type);
	if (ret)
		DSI_ERROR("[%s] failed to set panel backlight\n",
				dsi_display_type_name_get(display));

	if (bl_transfer_type == USE_CPU ||
			(bl_transfer_type == USE_CMDLIST && !is_dpu_lp_enabled(DPU_LP_HW_ULPS)))
		dsi_backlight_unlock(backlight);

	return ret;
}

static int dsi_backlight_backlight_type_parse(struct dsi_backlight *backlight,
		struct device_node *np)
{
	struct dsi_backlight_info *bl_info;
	const char *type, *i2c_driver_name;
	int i, ret = 0;

	bl_info = &backlight->bl_info;

	ret = of_property_read_string(np,
			"dsi-panel-backlight-setting-type",
			(const char **)&type);

	if (ret) {
		bl_info->bl_type = DSI_BACKLIGHT_TYPE_CMD;
		DSI_WARN("get default backlight setting type: cmd\n");
	} else if (!strcmp(type, "cmd")) {
		bl_info->bl_type = DSI_BACKLIGHT_TYPE_CMD;
	} else if (!strcmp(type, "i2c")) {
		bl_info->bl_type = DSI_BACKLIGHT_TYPE_I2C;
	} else {
		bl_info->bl_type = DSI_BACKLIGHT_TYPE_CMD;
		DSI_ERROR("invalid backlight setting type:%s, set as cmd\n",
				type);
	}

	DSI_DEBUG("get panel backlight setting type:%s\n", type);
	/* parse i2c info */
	if (bl_info->bl_type != DSI_BACKLIGHT_TYPE_I2C)
		return 0;

	ret = of_property_read_string(np,
			"dsi-panel-i2c-driver-name",
			(const char **)&i2c_driver_name);
	if (ret) {
		DSI_ERROR("failed to parse i2c driver name, ret %d\n", ret);
		return ret;
	}
	DSI_DEBUG("panel i2c name:%s\n", i2c_driver_name);

	bl_info->i2c_type = DSI_BACKLIGHT_I2C_TYPE_MAX;
	for (i = 0; i < DSI_BACKLIGHT_I2C_TYPE_MAX; i++) {
		if (!i2c_infos[i].available)
			continue;
		if (strcmp(i2c_driver_name, i2c_infos[i].name) == 0) {
			bl_info->i2c_type = i;
			bl_info->i2c_driver_name = i2c_infos[i].name;
			DSI_INFO("get matched i2c driver %s\n", i2c_infos[i].name);
		}
	}

	if (bl_info->i2c_type == DSI_BACKLIGHT_I2C_TYPE_MAX) {
		DSI_ERROR("get invalid i2c driver name:%s\n", i2c_driver_name);
		return -EINVAL;
	}

	return ret;
}

static int dsi_backlight_info_parse(struct dsi_backlight *backlight)
{
	struct dsi_backlight_info *bl_info;
	struct device_node *np;
	int ret;

	np = backlight->display->panel->mipi_device.dev.of_node;
	if (!np) {
		DSI_ERROR("invalid device node %pK\n", np);
		return -EINVAL;
	}

	bl_info = &backlight->bl_info;
	ret = of_property_read_u32(np, "dsi-panel-brightness-min-level",
		&bl_info->brightness_min_level);
	if (ret) {
		bl_info->brightness_min_level = 0;
		DSI_ERROR("failed to parse min brightness, set as default 0\n");
	}

	ret = of_property_read_u32(np, "dsi-panel-brightness-max-level",
		&bl_info->brightness_max_level);
	if (ret) {
		bl_info->brightness_max_level = DSI_BL_LEVEL_MAX;
		DSI_ERROR("failed to parse max brightness, set as default %d\n",
				DSI_BL_LEVEL_MAX);
	} else if (bl_info->brightness_max_level >= DSI_BL_LEVEL_MAX) {
		DSI_ERROR("get invalid max brightness %d, set as default %d\n",
				bl_info->brightness_max_level, DSI_BL_LEVEL_MAX);
		bl_info->brightness_max_level = DSI_BL_LEVEL_MAX;
#ifdef MI_DISPLAY_MODIFY
	} else {
		ret = of_property_read_u32(np, "dsi-panel-actual-brightness-max-level",
			&bl_info->actual_brightness_max_level);
		if (!ret) {
			DSI_INFO("parse max brightness %d, actual max brightness %d\n",
				bl_info->brightness_max_level, bl_info->actual_brightness_max_level);
		}
#endif
	}

	ret = of_property_read_u32(np, "dsi-panel-brightness-init-level",
		&bl_info->brightness_init_level);
	if (ret) {
		DSI_INFO("brigheness-init-level 40%% max level as default\n");
		bl_info->brightness_init_level =
			(bl_info->brightness_max_level * 40) / 100;
		ret = 0;
	}

	dsi_backlight_backlight_type_parse(backlight, np);

	return ret;
}

static int dsi_backlight_i2c_init(struct dsi_backlight *backlight)
{
	int ret = 0;

	if (backlight->bl_info.bl_type != DSI_BACKLIGHT_TYPE_I2C)
		return 0;

	if (backlight->bl_info.i2c_type == DSI_BACKLIGHT_I2C_TYPE_MAX) {
		DSI_ERROR("invalid i2c type: %d\n", backlight->bl_info.i2c_type);
		return -EINVAL;
	}

	ret = i2c_infos[backlight->bl_info.i2c_type].init();
	if (ret) {
		DSI_ERROR("failed to init i2c driver %s, ret %d\n",
				backlight->bl_info.i2c_driver_name, ret);
		return ret;
	}

	return 0;
}

/* ops for  linux backlight device */
static int backlight_device_update_status(struct backlight_device *bd)
{
	struct dsi_backlight *backlight;
	struct dsi_display *display;
	int brightness;
	int ret;

	brightness = bd->props.brightness;

	backlight = bl_get_data(bd);
	if (unlikely(backlight == NULL || backlight->display == NULL)) {
		DSI_ERROR("invalid parameters, %pK, %pK\n",
				backlight, backlight->display);
		return -EINVAL;
	}

	display = backlight->display;
	dsi_display_lock(display);
	dsi_panel_lock(display->panel);
	ret = dsi_backlight_set(backlight, brightness, USE_CPU);
	if (ret)
		DPU_ERROR("unable to set backlight\n");

	dsi_panel_unlock(display->panel);
	dsi_display_unlock(display);
	return ret;
}


static int backlight_device_get_brightness(struct backlight_device *bd)
{
	struct dsi_backlight *backlight;
	int brightness;

	backlight = bl_get_data(bd);
	if (backlight == NULL) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	dsi_backlight_dump(backlight);
	dsi_backlight_lock(backlight);
	brightness = backlight->bl_info.current_brightness;
	dsi_backlight_unlock(backlight);
	return brightness;
}

static const struct backlight_ops dsi_backlight_device_ops = {
	.update_status = backlight_device_update_status,
	.get_brightness = backlight_device_get_brightness,
};

static int dsi_backlight_device_init(struct dsi_display *display)
{
	struct drm_device *drm_dev = display->connector->dev;
	char bl_node_name[BL_NODE_NAME_SIZE];
	struct backlight_properties props;
	struct dsi_backlight *backlight;
	const char *suffix;

	backlight = &display->backlight;

	/* init backlight device */
	memset(&props, 0, sizeof(props));
	props.type = BACKLIGHT_RAW;
	props.max_brightness = backlight->bl_info.brightness_max_level;
	props.brightness = backlight->bl_info.current_brightness;

	/* primary panel:0, secdonary: 1 */
	suffix = "";
	snprintf(bl_node_name, BL_NODE_NAME_SIZE, "panel%u-backlight%s",
			display->display_type, suffix);

	backlight->bl_device = backlight_device_register(bl_node_name,
			drm_dev->dev, backlight,
			&dsi_backlight_device_ops, &props);
	if (IS_ERR_OR_NULL(backlight->bl_device)) {
		DSI_ERROR("Failed to register backlight: %ld\n",
				PTR_ERR(backlight->bl_device));
		return -ENODEV;
	}

	return 0;
}

static void dsi_backlight_power_on_work(struct work_struct *work)
{
	struct dsi_backlight *backlight;
	struct dsi_panel *panel;

	backlight = container_of(to_delayed_work(work),
			struct dsi_backlight, power_on_work);
	if (unlikely(!backlight)) {
		DSI_ERROR("failed to get backlight\n");
		return;
	}

	panel = backlight->display->panel;
	dsi_panel_lock(panel);
	dsi_backlight_lock(backlight);
	if (!dsi_panel_initialized(backlight->display->panel)) {
		DSI_INFO("panel is uninitialized, skip power on\n");
		dsi_backlight_unlock(backlight);
		dsi_panel_unlock(panel);
		return;
	}

	__dsi_backlight_power_on(backlight);

	dsi_backlight_unlock(backlight);
	dsi_panel_unlock(panel);
}

int dsi_backlight_init(struct dsi_display *display)
{
	struct dsi_backlight_info *bl_info;
	struct dsi_panel_caps *panel_caps;
	struct dsi_backlight *backlight;
	struct dsi_connector *dsi_conn;
	int ret = 0;

	if (!display) {
		DSI_ERROR("invalid parameter, %pK\n",
				display);
		return -EINVAL;
	}

	backlight = &display->backlight;
	backlight->display = display;
	backlight->enabled = false;
	bl_info = &backlight->bl_info;

	/* parse backlight info in dts */
	dsi_backlight_info_parse(backlight);

	ret = dsi_backlight_i2c_init(backlight);
	if (ret)
		DSI_ERROR("init i2c driver failed, ret %d\n", ret);

	/* update current_brightness updated in uefi */
	if (is_cont_display_enabled())
		bl_info->current_brightness = bl_info->brightness_init_level;
	else
		bl_info->current_brightness = 0;

	mutex_init(&backlight->bl_lock);

	/* init backlight device */
	dsi_backlight_lock(backlight);
	dsi_backlight_device_init(display);
	INIT_DELAYED_WORK(&backlight->power_on_work,
			dsi_backlight_power_on_work);

	if (display->panel->panel_info.is_fake_panel) {
		backlight->enabled = false;
		DSI_INFO("fake panel, no backlight\n");
	} else
		backlight->enabled = true;

	dsi_backlight_unlock(backlight);

	dsi_conn = to_dsi_connector(display->connector);
	panel_caps = (struct dsi_panel_caps *)dsi_conn->panel_caps_blob->data;
	panel_caps->init_brightness = backlight->bl_info.brightness_init_level;
	panel_caps->min_brightness = backlight->bl_info.brightness_min_level;

	return 0;
}

void dsi_backlight_deinit(struct dsi_display *display)
{
	dsi_backlight_lock(&display->backlight);
	backlight_device_unregister(display->backlight.bl_device);
	display->backlight.bl_device = NULL;
	dsi_backlight_unlock(&display->backlight);
}

void dsi_backlight_dump(struct dsi_backlight *backlight)
{
	dsi_backlight_lock(backlight);

	DSI_DEBUG("[Backlight] enabled:%d\n", backlight->enabled);
	DSI_DEBUG("[Backlight] min_level:%d, max_level:%d, init_level:%d\n",
			backlight->bl_info.brightness_min_level,
			backlight->bl_info.brightness_max_level,
			backlight->bl_info.brightness_init_level);
	DSI_DEBUG("[Backlight] brightness:%d, current_brightness:%d\n",
			backlight->bl_info.brightness,
			backlight->bl_info.current_brightness);

	DSI_DEBUG("[Backlight] bl_type:%s\n",
			dsi_backlight_type_name_get(backlight->bl_info.bl_type));

#ifdef MI_DISPLAY_MODIFY
	DSI_DEBUG("[Backlight] bl_inverted_dbv:%d\n",
			backlight->bl_info.bl_inverted_dbv);
	DSI_DEBUG("[Backlight] actual_brightness_max_level:%d\n",
			backlight->bl_info.actual_brightness_max_level);
#endif

	if (backlight->bl_info.bl_type != DSI_BACKLIGHT_TYPE_I2C) {
		dsi_backlight_unlock(backlight);
		return;
	}

	DSI_DEBUG("[Backlight] i2c_type:%s\n",
			dsi_backlight_i2c_name_get(backlight->bl_info.i2c_type));

	dsi_backlight_unlock(backlight);
}

bool need_delay_power_on_backlight(struct dsi_backlight *backlight)
{
#ifdef MI_DISPLAY_MODIFY
	struct mi_dsi_panel_cfg *mi_cfg;
#endif
	if (!backlight) {
		DSI_ERROR("invalid paramters\n");
		return false;
	}

#ifdef MI_DISPLAY_MODIFY
	mi_cfg = &backlight->display->panel->mi_panel.mi_cfg;
	if (mi_get_panel_id(mi_cfg->mi_panel_id) == O81A_PANEL_PA ||
		mi_get_panel_id(mi_cfg->mi_panel_id) == Q81A_PANEL_PA)
		return true;
#endif

	return false;
}
