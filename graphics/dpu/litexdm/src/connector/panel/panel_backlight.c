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

#include <Library/BoardProjectInfo.h>

#include "panel_mgr.h"
#include "i2c/backlight_ktz8866a.h"
#include "i2c/backlight_ktz8866.h"
#include "i2c/backlight_ktz8866_k81.h"
#include "i2c/backlight_ktz8866b.h"
#include "panel_backlight.h"
#include "dpu_log.h"
#include "osal.h"

#define I2C_BACKLIGHT_ON_DELAY_MS 40

/* NOTE: add new backlight driver ops in here */
static struct backlight_i2c_info i2c_infos[BACKLIGHT_I2C_TYPE_MAX] = {
	{
		.available = true,
		.name = "ktz8866",
		.update_backlight = ktz8866_set_backlight,
		.power_on = ktz8866_power_on,
		.power_off = ktz8866_power_off,
		.init = ktz8866_init,
	},
	{
		.available = true,
		.name = "ktz8866a",
		.update_backlight = ktz8866a_set_backlight,
		.power_on = ktz8866a_power_on,
		.power_off = ktz8866a_power_off,
		.init = ktz8866a_init,
	},
	{
		.available = true,
		.name = "ktz8866_k81",
		.update_backlight = ktz8866_k81_set_backlight,
		.pre_power_on = ktz8866_k81_pre_power_on,
		.power_on = ktz8866_k81_power_on,
		.power_off = ktz8866_k81_power_off,
		.init = ktz8866_k81_init,
	},
	{
		.available = true,
		.name = "ktz8866b",
		.update_backlight = ktz8866b_set_backlight,
		.pre_power_on = ktz8866b_pre_power_on,
		.power_on = ktz8866b_power_on,
		.power_off = ktz8866b_power_off,
		.init = ktz8866b_init,
	},
};

int32_t panel_backlight_pre_power_on(struct platform_device *pdev)
{
	struct panel_drv_private *priv;
	struct panel_backlight *bl;

	DPU_DEBUG("+\n");

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");
	if (priv->is_fake_panel) {
		DPU_INFO("virtual panel return\n");
		return 0;
	}

	bl = &priv->backlight;
	if (!bl) {
		DPU_ERROR("get invalid parameter\n");
		return -1;
	}

	if (bl->bl_info.bl_type != BACKLIGHT_SET_BY_I2C) {
		DPU_INFO("not i2c bl, skip bl pre power on\n");
		return 0;
	}

	/* skip bl ops for fake panel */
	if (!bl->enabled) {
		DPU_INFO("bl is diabled, skip bl pre power on\n");
		return 0;
	}

	if (bl->bl_info.i2c_type >= BACKLIGHT_I2C_TYPE_MAX) {
		DPU_ERROR("get invalid i2c type %d, %a\n",
						bl->bl_info.i2c_type,
						bl->bl_info.i2c_driver_name);
		return -1;
	}

	if (i2c_infos[bl->bl_info.i2c_type].pre_power_on) {
		i2c_infos[bl->bl_info.i2c_type].pre_power_on();
	} else {
		DPU_INFO("no pre_power_on\n");
	}

	return 0;
}

static bool panel_backlight_need_delayed_power_on(struct panel_backlight *bl)
{
	EFI_ProjectInfoType project = EFI_PROJECTINFO_TYPE_UNKNOWN;
	EFI_STATUS Status;

	Status = BoardProjectInfoInit();
	if (Status != EFI_SUCCESS)
		DPU_ERROR("BoardProjectInfoInit failed:%r\n", Status);
	project = BoardProjectType();
	if (project == EFI_PROJECTINFO_TYPE_O81A)
		return true;

	return false;
}

int32_t panel_backlight_power_on(struct platform_device *pdev,
		uint32_t id, void *value)
{
	struct panel_drv_private *priv;
	struct panel_backlight *bl;

	DPU_DEBUG("+\n");

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");
	if (priv->is_fake_panel) {
		DPU_INFO("virtual panel return\n");
		return 0;
	}

	bl = &priv->backlight;
	if (!bl) {
		DPU_ERROR("get invalid parameter\n");
		return -1;
	}

	if (bl->bl_info.bl_type != BACKLIGHT_SET_BY_I2C) {
		DPU_INFO("not i2c bl, skip bl power on\n");
		return 0;
	}

	/* skip bl ops for fake panel */
	if (!bl->enabled) {
		DPU_INFO("bl is diabled, skip bl power on\n");
			return 0;
	}

	if (bl->bl_info.i2c_type >= BACKLIGHT_I2C_TYPE_MAX) {
		DPU_ERROR("get invalid i2c type %d, %a\n",
						bl->bl_info.i2c_type,
						bl->bl_info.i2c_driver_name);
		return -1;
	}

	if (panel_backlight_need_delayed_power_on(bl)) {
		dpu_mdelay(I2C_BACKLIGHT_ON_DELAY_MS);
		DPU_INFO("delayed %dms power on backlight\n",
				I2C_BACKLIGHT_ON_DELAY_MS);
	}
	i2c_infos[bl->bl_info.i2c_type].power_on();
		return 0;
}

extern int dsi_panel_cmd_set_send(struct panel_drv_private *priv, enum dsi_cmd_set_type type);
static void panel_backlight_cmd_set_send(struct panel_drv_private *priv,
		unsigned int backlight_level)
{
	enum dsi_cmd_set_type type = DSI_CMD_SET_BACKLIGHT;
	struct dsi_cmd_desc cmd = {0};
	struct dsi_cmd_set *cmd_set;
	uint8_t tx_buf[3];

	tx_buf[0] = 0x51;
	tx_buf[1] = (backlight_level & 0xFF00) >> 8;
	tx_buf[2] = backlight_level & 0xFF;

	cmd.msg.channel = 0;
	cmd.msg.type = 0x39;
	cmd.msg.tx_buf = tx_buf;
	cmd.msg.flags = MIPI_DSI_MSG_USE_LPM;
	cmd.msg.tx_len = 3;
	cmd.msg.tx_buf = (void *)tx_buf;
	cmd.msg.rx_len = 0;

	cmd_set = &priv->cmd_sets[type];
	cmd_set->cmd_state = DSI_CMD_SET_STATE_LP;
	cmd_set->type = type;
	cmd_set->num_cmds = 1;
	cmd_set->cmds = &cmd;

	dsi_panel_cmd_set_send(priv, DSI_CMD_SET_BACKLIGHT);
	if (priv->panel_xeq_enabled)
		dsi_panel_cmd_set_send(priv, DSI_CMD_SET_XEQ_SYNC);
}

int32_t panel_set_backlight(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;
		struct panel_backlight_info *bl_info;

	DPU_DEBUG("+\n");

	priv = to_panel_priv(platform_get_drvdata(pdev));

	dpu_check_and_return(!priv, -1, "priv is null\n");
	if (priv->is_fake_panel) {
		DPU_INFO("virtual panel return\n");
		return 0;
	}

	bl_info = &priv->backlight.bl_info;

	if (bl_info->bl_type == BACKLIGHT_SET_BY_I2C)
				i2c_infos[bl_info->i2c_type].update_backlight(
								bl_info->brightness_init_level);
	else
		panel_backlight_cmd_set_send(priv, bl_info->brightness_init_level);
	DPU_INFO("panel set backlight as %d\n", bl_info->brightness_init_level);
	return 0;
}

static int panel_backlight_i2c_info_parse(void *fdt, int32_t offset,
		struct panel_backlight_info *bl_info)
{
	const char *bias_i2c_bus_id_name = "dsi-panel-bias-ic-i2c-bus-id";
	const char *i2c_bus_ids_name = "dsi-panel-i2c-bus-ids";
	const char *i2c_driver_name;
	uint32_t bus_id_size;
	int ret, i;

	ret = dpu_dts_parse_string(fdt, offset,
			"dsi-panel-i2c-driver-name", &i2c_driver_name);
	if (ret < 0 || !i2c_driver_name) {
		DPU_WARN("failed to parse i2c driver name, set as default ktz8866\n");
		i2c_driver_name = "ktz8866";
	}

	bl_info->i2c_driver_name = i2c_driver_name;
	DPU_DEBUG("get panel i2c driver name %a\n", i2c_driver_name);

	/* parse i2c bus info */
	bus_id_size = dpu_dts_get_u32_array_size(fdt, offset, i2c_bus_ids_name);
	if (bus_id_size == 0 || bus_id_size >= I2C_BUS_ID_SIZE_MAX) {
		DPU_ERROR("invalid %a size: %d\n", i2c_bus_ids_name, bus_id_size);
		return 0;
	}

	ret = dpu_dts_parse_u32_array(fdt, offset, i2c_bus_ids_name,
			bl_info->i2c_bus_info.bus_id);
	if (ret < 0) {
		bl_info->i2c_bus_info.bus_id_size = 0;
		DPU_ERROR("parse %a property failed\n", i2c_bus_ids_name);
		return -1;
	}
	bl_info->i2c_bus_info.bus_id_size = bus_id_size;
	for (i = 0; i < bus_id_size; ++i) {
		DPU_DEBUG("i2c bus_id[%d]: %d\n", i, bl_info->i2c_bus_info.bus_id[i]);
	}

	ret = dpu_dts_parse_u32(fdt, offset, bias_i2c_bus_id_name,
			&bl_info->i2c_bus_info.bias_ic_bus_id);
	if (!ret) {
		DPU_DEBUG("get bias ic i2c bus %d\n",
				bl_info->i2c_bus_info.bias_ic_bus_id);
	}

	return 0;
}

static int backlight_info_parse(void *fdt, int32_t offset,
		struct panel_backlight_info *bl_info)
{
	const char *bl_type;
	int ret = 0;

	ret = dpu_dts_parse_string(fdt, offset,
						"dsi-panel-backlight-setting-type", &bl_type);
	if (ret < 0 || !bl_type) {
		DPU_WARN("parse bl_type failed, set as default cmd\n");
		bl_info->bl_type = BACKLIGHT_SET_BY_DSI;
	} else if (!dpu_str_cmp(bl_type, "i2c")) {
		bl_info->bl_type = BACKLIGHT_SET_BY_I2C;
	} else if (!dpu_str_cmp(bl_type, "cmd")) {
		bl_info->bl_type = BACKLIGHT_SET_BY_DSI;
	} else {
		DPU_WARN("parse bl_type failed, set as default cmd\n");
		bl_info->bl_type = BACKLIGHT_SET_BY_DSI;
	}

	ret = dpu_dts_parse_u32(fdt, offset, "dsi-panel-brightness-max-level",
		&bl_info->brightness_max_level);
	if (ret) {
		DPU_ERROR("failed to get dsi-panel-brightness-max-level,"
				"set as default 2047\n");
		bl_info->brightness_max_level = 2047;
	}

	ret = dpu_dts_parse_u32(fdt, offset, "dsi-panel-brightness-min-level",
		&bl_info->brightness_min_level);
	if (ret) {
		DPU_ERROR("failed to get dsi-panel-brightness-min-level,"
				"set as default 16\n");
		bl_info->brightness_min_level = 16;
	}

	ret = dpu_dts_parse_u32(fdt, offset, "dsi-panel-brightness-init-level",
		&bl_info->brightness_init_level);
	if (ret) {
		DPU_ERROR("failed to get dsi-panel-brightness-init-level,"
				"set as default 1023\n");
		bl_info->brightness_init_level = 1023;
		ret = 0;
	}

	DPU_DEBUG("bl_type:%a, max:%u, min:%u, init:%u\n",
			bl_type, bl_info->brightness_max_level,
			bl_info->brightness_min_level,
			bl_info->brightness_init_level);

	if (bl_info->bl_type != BACKLIGHT_SET_BY_I2C)
		return ret;

	ret = panel_backlight_i2c_info_parse(fdt, offset , bl_info);
	if (ret)
		DPU_ERROR("failed to parse i2c info, ret %d\n", ret);
	return ret;
}

int backlight_i2c_init(struct panel_backlight_info *bl_info)
{
		int i;

	DPU_DEBUG("+\n");

	if (bl_info->bl_type != BACKLIGHT_SET_BY_I2C)
			return 0;

	bl_info->i2c_type = BACKLIGHT_I2C_TYPE_MAX;
	for (i = 0; i < BACKLIGHT_I2C_TYPE_MAX; ++i) {
		if (!i2c_infos[i].available)
			continue;

		if (!dpu_str_cmp(bl_info->i2c_driver_name, i2c_infos[i].name)) {
			bl_info->i2c_type = i;
			DPU_INFO("get matched i2c driver %a\n", i2c_infos[i].name);
		}
	}

	if (bl_info->i2c_type == BACKLIGHT_I2C_TYPE_MAX) {
		DPU_ERROR("no matched i2c driver for %a\n",
						bl_info->i2c_driver_name);
		return -1;
	}

	i2c_infos[bl_info->i2c_type].init(&bl_info->i2c_bus_info);
	DPU_DEBUG("-\n");
	return 0;
}

int panel_backlight_init(struct panel_backlight *backlight,
		const char *panel_node_name)
{
	int32_t offset;
	void *fdt;
	int ret = 0;

	if (!backlight || !panel_node_name) {
		DPU_ERROR("invalid input param, %pK, %pK\n", backlight, panel_node_name);
		return -1;
	}

	fdt = dpu_get_fdt();
	if (!fdt) {
		DPU_ERROR("dpu_get_fdt fail\n");
		return -1;
	}

	offset = dsi_panel_offset_get(fdt, panel_node_name);
	if (offset < 0) {
		DPU_ERROR("get invalid panel node offset, name:%a\n", panel_node_name);
		return -1;
	}

	backlight->enabled = true;
	ret = backlight_info_parse(fdt, offset, &backlight->bl_info);
	if (ret) {
		DPU_ERROR("failed to parse backlight info\n");
		backlight->enabled = false;
	}

	ret = backlight_i2c_init(&backlight->bl_info);
	if (ret) {
		DPU_ERROR("failed to init backlight i2c\n");
		backlight->enabled = false;
	}

	return 0;
}

