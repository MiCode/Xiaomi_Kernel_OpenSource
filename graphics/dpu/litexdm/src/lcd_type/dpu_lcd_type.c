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

#include <ApbGpio.h>
#include <Protocol/FdtProtocol.h>
#include <libfdt.h>
#include <Library/MiscIdLib.h>

#include "panel_mgr.h"
#include "dpu_lcd_type.h"
#include "dpu_log.h"
#include "panel.h"
#include "panel_info_parse.h"

#define MAX_LCD_ID_SIZE 32
#define MAX_LCD_NAME_SIZE 256
#define READ_BACK_BUFFER_SIZE 256
#define MAX_RETRY_TIMES 5
#define MAX_LCD_ID_NUM 3

enum LCD_ID_VALUE {
	PULL_DOWN_0=0,
	PULL_UP_1,
	FLOAT_2,
	ERROR_VALUE,
};

static int to_panel_id(const char *type) {
    if (strcmp(type, "primary") == 0) {
        return PANEL_PRIMARY;
    } else if (strcmp(type, "secondary") == 0) {
        return PANEL_SECONDARY;
    } else {
        DPU_ERROR("invalid type\n");
        return PANEL_PRIMARY;
    }
}

static const char *get_fake_lcd_name(void *fdt, int32_t offset)
{
	const char *fake_lcd_name;
	int32_t ret;

	ret = dpu_dts_parse_string(fdt, offset, "fake_lcd_name", &fake_lcd_name);
	if (ret < 0 || !fake_lcd_name)
		goto error;

	DPU_INFO("get fake lcd name: %a\n", fake_lcd_name);
	return fake_lcd_name;
error:
	DPU_ERROR("get fake lcd name failed, return fake_dsi_panel as default\n");
	return FAKE_PANEL_NAME;
}

static const char *get_lcd_info_by_name(void *fdt, int32_t offset)
{
	const char *lcd_name;
	int32_t ret;

	ret = dpu_dts_parse_string(fdt, offset, "lcd_name", &lcd_name);
	if (ret < 0 || !lcd_name)
		goto error;

	DPU_DEBUG("get lcd name: %a\n", lcd_name);
	return lcd_name;
error:
	DPU_ERROR("get lcd name failed, return fake_dsi_panel\n");
	return FAKE_PANEL_NAME;
}

static uint32_t get_pin_state(uint32_t lcd_gpio_id)
{
	uint32_t pull_up_value = FLOAT_2;
	uint32_t pull_down_value = FLOAT_2;
	int ret;

	ret = gpio_ioc_prepare(lcd_gpio_id, PINCTRL_FUNC0_GPIO,
			SINGLE_FUNC_IOC_PULL_UP);
	if (ret) {
		DPU_ERROR("failed to prepare for lcd gpio\n");
		goto error;
	}
	gpio_get_direction_input_value(lcd_gpio_id, (int *)&pull_up_value);

	ret = gpio_ioc_prepare(lcd_gpio_id, PINCTRL_FUNC0_GPIO,
			SINGLE_FUNC_IOC_PULL_DOWN);
	if (ret) {
		DPU_ERROR("failed to prepare for lcd gpio\n");
		goto error;
	}
	gpio_get_direction_input_value(lcd_gpio_id, (int *)&pull_down_value);
	ret = gpio_ioc_prepare(lcd_gpio_id, PINCTRL_FUNC0_GPIO,
			SINGLE_FUNC_IOC_NO_PULL);
	if (ret) {
		DPU_ERROR("failed to prepare for lcd gpio\n");
		goto error;
	}
	DPU_DEBUG("get gpio_id & pull_up_value & pull_down_value: %d & %d & %d\n",
			lcd_gpio_id, pull_up_value, pull_down_value);
	if ((pull_up_value == pull_down_value) && (pull_up_value == 0)) {
		return PULL_DOWN_0;
	} else if ((pull_up_value == pull_down_value) && (pull_up_value == 1)) {
		return PULL_UP_1;
	} else {
		return FLOAT_2;
	}

error:
	DPU_ERROR("get lcd_gpio_id failed, return error\n");
	return ERROR_VALUE;
}

static const char *get_lcd_info_by_gpio(void *fdt, int32_t offset)
{
	int lcd_id, ret, target_lcd_id_size, target_lcd_name_size, i;
	const char *target_lcd_names[MAX_LCD_ID_NUM];
	uint32_t lcd_gpio_id, vddio_id, target_lcd_ids[MAX_LCD_ID_NUM];
	const char *fake_lcd_name;
	struct panel_seq_ctrl power_on_seq_ctrl = {0};
	struct panel_seq_ctrl power_off_seq_ctrl = {0};

	ret = dpu_dts_parse_u32(fdt, offset, "lcd_gpio_id", &lcd_gpio_id);
	if (ret) {
		DPU_ERROR("failed to get lcd_gpio_id, ret = %d\n", ret);
		goto error;
	}

	ret = parse_power_seq_info(fdt, offset, &power_on_seq_ctrl, "dsi-panel-power-on-seq");
	if (!ret && power_on_seq_ctrl.seq_num != 0) {
		DPU_INFO("parse dsi-panel-power-on-seq success!\n");
		send_power_sequence(&power_on_seq_ctrl);
	} else {
		ret = dpu_dts_parse_u32(fdt, offset, "lcd_vddio_id", &vddio_id);
		if (ret) {
			DPU_ERROR("failed to get lcd_vddio_id, ret = %d\n", ret);
			goto error;
		}
		ret = ldo_set_direction_output_value(vddio_id, PULL_UP,
				PANEL_IO_DELAY_2MS);
		if (ret) {
			DPU_ERROR("failed to enable vddio\n");
			goto error;
		}
	}
	lcd_id = get_pin_state(lcd_gpio_id);
	ret = parse_power_seq_info(fdt, offset, &power_off_seq_ctrl, "dsi-panel-power-off-seq");
	if (!ret && power_off_seq_ctrl.seq_num != 0) {
		DPU_INFO("parse dsi-panel-power-off-seq success\n");
		send_power_sequence(&power_off_seq_ctrl);
	} else {
		ldo_set_direction_output_value(vddio_id, PULL_DOWN, 0);
	}
	gpio_ioc_prepare(lcd_gpio_id, PINCTRL_FUNC0_GPIO,
			SINGLE_FUNC_IOC_PULL_DOWN);

	target_lcd_id_size = dpu_dts_get_u32_array_size(fdt, offset, "lcd_id");
	target_lcd_name_size = dpu_dts_get_string_array_size(fdt, offset,
			"lcd_name");
	if (target_lcd_id_size != target_lcd_name_size || !target_lcd_id_size) {
		DPU_ERROR("invalid target_lcd_id_size:%d, target_lcd_name_size: %d\n",
				target_lcd_id_size, target_lcd_name_size);
		goto error;
	}
	DPU_DEBUG("get target_lcd_name_size:%d\n", target_lcd_name_size);

	ret = dpu_dts_parse_u32_array(fdt, offset, "lcd_id", target_lcd_ids);
	if (ret) {
		DPU_ERROR("failed to get lcd_id, ret = %d\n", ret);
		goto error;
	}

	ret = dpu_dts_parse_string_array(fdt, offset, "lcd_name",
			target_lcd_names, target_lcd_name_size);
	if (ret < 0) {
		DPU_ERROR("failed to get lcd_name, ret = %d\n", ret);
		goto error;
	}

	for (i = 0; i < target_lcd_id_size; ++i) {
		DPU_DEBUG("get lcd_id: %d, name:%a\n",
				target_lcd_ids[i], target_lcd_names[i]);
	}

	for (i = 0; i < target_lcd_id_size; ++i) {
		if (lcd_id == target_lcd_ids[i]) {
			DPU_DEBUG("get lcd_id: %d, name:%a\n",
					lcd_id, target_lcd_names[i]);
			return target_lcd_names[i];
		}
	}

error:
	ret = dpu_dts_parse_string(fdt, offset, "fake_lcd_name", &fake_lcd_name);
	if (ret == 0 && fake_lcd_name) {
		DPU_INFO("failed to matche the lcd_id, return: %a\n", fake_lcd_name);
		return fake_lcd_name;
	} else {
		DPU_INFO("failed to matche the lcd_id, return fake_dsi_panel\n");
		return FAKE_PANEL_NAME;
	}
}

extern int dsi_panel_cmd_read(struct panel_drv_private *priv,
		struct dsi_cmd_set *cmd_set, uint8_t *rx_buf, uint32_t rx_len);

static int32_t panel_read_build_id(enum PANEL_ID panel_id, uint32_t *build_id)
{
	struct panel_build_id_config *id_config;
	struct panel_drv_private *priv;
	struct panel_dev *panel_dev;
	struct dsi_cmd_set *cmd_set;
	int ret = 0;

	*build_id = PANEL_BUILD_MAX;

	panel_dev = get_panel_dev(panel_id);
	dpu_check_and_return(!panel_dev, -1, "failed to get panel dev\n");
	priv = to_panel_priv(platform_get_drvdata(panel_dev->pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	id_config = &priv->id_config;
	cmd_set = &id_config->id_cmd;
	if (!id_config->id_cmds_rlen || !cmd_set->cmds || !cmd_set->num_cmds) {
		DPU_ERROR("invliad id config\n");
		return -1;
	}

	ret = dsi_panel_cmd_read(priv, cmd_set,
			&id_config->build_id, id_config->id_cmds_rlen);
	if (ret) {
		DPU_ERROR("failed to read panel build id\n");
		return -1;
	}

	*build_id = (uint32_t)id_config->build_id;
	return 0;
}

static int32_t get_panel_build_id_info(void *fdt, int32_t offset,
		const char **build_id_name,uint32_t *build_id,
		uint32_t *build_id_size)
{
	int32_t id_size, id_name_size, ret;

	*build_id_size = 0;
	id_size = dpu_dts_get_u32_array_size(fdt, offset, "build_id");
	id_name_size = dpu_dts_get_string_array_size(fdt, offset, "build_id_name");
	if (id_size <= 0 || id_name_size <= 0 ||
			id_size != id_name_size ||
			id_name_size > MAX_LCD_ID_SIZE) {
		DPU_ERROR("build_id or build_id_name is invalid %d, %d\n",
				id_size, id_name_size);
		return -1;
	}

	ret = dpu_dts_parse_u32_array(fdt, offset, "build_id", build_id);
	if (ret < 0) {
		DPU_INFO("parse build_id array property failed\n");
		return -1;
	}

	ret = dpu_dts_parse_string_array(fdt, offset, "build_id_name", build_id_name, id_name_size);
	if (ret < 0 ) {
		DPU_ERROR("failed to get build_id_name array, ret=%d\n", ret);
		return -1;
	}

	*build_id_size = id_size;
	return 0;
}

static int32_t dsi_minimal_enable(enum PANEL_ID panel_id)
{
	static struct comp_mgr *comp_mgr;
	struct dpu_power_mgr *pwr_mgr;
	uint32_t scene_id, conn_id;
	struct connector *connector;
	int ret = 0;

	scene_id = get_panel_scene_id(panel_id);
	conn_id = get_conn_id_from_scene_id(scene_id);
	connector = get_connector(conn_id);
	conn_mgr_prepare(scene_id);

	/* dsi power on */
	pwr_mgr = dpu_get_power_mgr();
	dpu_get_single_power_panel_info(&pwr_mgr->power_pinfo, conn_id);
	pwr_mgr->profile_id = 0;
	pwr_mgr->volt_level = 0;
	pwr_mgr->volt_val = 0;

	ret = dsi_minimal_power_on(pwr_mgr, scene_id);
	dpu_check_and_return(ret != 0, -1, "dsi minimal power on fail\n");

	/* panel power on & dsi init */
	comp_mgr = comp_mgr_get();
	pipeline_next_ops_handle(comp_mgr->pdev, "minimal_init", connector->id, NULL);

	DPU_INFO("scene id:%u, conn id:%u \n", scene_id, conn_id);
	return 0;
}

static void dsi_minimal_disable(enum PANEL_ID panel_id)
{
	uint32_t scene_id, conn_id;
	struct connector *connector;
	static struct comp_mgr *comp_mgr;
	struct dpu_power_mgr *pwr_mgr;

	scene_id = get_panel_scene_id(panel_id);
	conn_id = get_conn_id_from_scene_id(scene_id);
	DPU_DEBUG("scene id:%u, conn id:%u +\n", scene_id, conn_id);

	connector = get_connector(conn_id);
	comp_mgr = comp_mgr_get();
	pwr_mgr = dpu_get_power_mgr();

	pipeline_next_ops_handle(comp_mgr->pdev, "minimal_deinit",
			connector->id, (void *)&scene_id);

	conn_mgr_unprepare(scene_id);
	dsi_minimal_power_off(pwr_mgr);
	DPU_INFO("scene id:%u, conn id:%u -\n", scene_id, conn_id);
}

static bool get_connect_status_by_gpio_without_power_set(void *fdt, int32_t offset)
{
	int lcd_id, ret, target_lcd_id_size, i;
	uint32_t lcd_gpio_id, target_lcd_ids[MAX_LCD_ID_NUM];

	ret = dpu_dts_parse_u32(fdt, offset, "lcd_gpio_id", &lcd_gpio_id);
	if (ret) {
		DPU_INFO("failed to get lcd_gpio_id, ret = %d\n", ret);
		return true;
	}

	ret = dpu_dts_parse_u32_array(fdt, offset, "lcd_id", target_lcd_ids);
	if (ret) {
		DPU_ERROR("failed to get lcd_id, ret = %d\n", ret);
		return true;
	}

	lcd_id = get_pin_state(lcd_gpio_id);
	gpio_ioc_prepare(lcd_gpio_id, PINCTRL_FUNC0_GPIO,
			SINGLE_FUNC_IOC_PULL_DOWN);
	target_lcd_id_size = dpu_dts_get_u32_array_size(fdt, offset, "lcd_id");
	DPU_INFO("get target_lcd_id_size:%d\n", target_lcd_id_size);
	for (i = 0; i < target_lcd_id_size; ++i) {
		if (lcd_id == target_lcd_ids[i]) {
			DPU_INFO("get lcd_id: %d\n", lcd_id);
			return true;
		}
	}

	DPU_INFO("get lcd_id=%d, but mismatch!!!\n", lcd_id);
	return false;
}

static const char *get_lcd_info_by_build_id(void *fdt, int32_t offset)
{
	const char *build_id_name[MAX_LCD_ID_SIZE], *sel_lcd_info = FAKE_PANEL_NAME;
	uint32_t target_build_id, build_id_size = 0;
	uint32_t build_id[MAX_LCD_ID_SIZE];
	const char *base_panel_name;
	const char *type;
	bool matched = false;
	int ret, i, default_index;
	int panel_id;

	/* get base panel name */
	base_panel_name = get_lcd_info_by_name(fdt, offset);
	if (!dpu_str_cmp(base_panel_name, FAKE_PANEL_NAME) ||
			!dpu_str_cmp(base_panel_name, FAKE_PANEL_SEC_NAME)) {
		DPU_ERROR("get invalid base base_panel_name:%a", base_panel_name);
		return base_panel_name;
	}

	/* get fake lcd name */
	sel_lcd_info = get_fake_lcd_name(fdt, offset);

	ret = dpu_dts_parse_string(fdt, offset, "type", &type);
	if (ret) {
		DPU_INFO("parse type fail, use primary type\n");
		type = "primary";
	}

	DPU_DEBUG("panel type %a\n", type);
	panel_id = to_panel_id(type);

	/* get base config and create toplogic of dsi */
	ret = register_panel(panel_id, base_panel_name);
	if (ret) {
		DPU_ERROR("register panel:%a failed\n", base_panel_name);
		return FAKE_PANEL_NAME;
	}

	/* init dsi and panel by base config */
	ret = dsi_minimal_enable(panel_id);
	if (ret) {
		DPU_ERROR("failed to minimal init dsi\n");
		goto error_with_unregister_panel;
	}

	/* get panel connected status */
	if (get_connect_status_by_gpio_without_power_set(fdt, offset) == false) {
		DPU_ERROR("no panel connected, skip read build id\n");
		goto error_with_deinit;
	}

	/* parse build id table */
	ret = get_panel_build_id_info(fdt, offset, build_id_name,
			build_id, &build_id_size);
	if (ret) {
		DPU_ERROR("failed to get panel build id info\n");
		goto error_with_deinit;
	}

	/* read panel build id */
	for (i = 0; i < MAX_RETRY_TIMES; ++i) {
		ret = panel_read_build_id(panel_id, &target_build_id);
		if (ret) {
			DPU_ERROR("failed to read build id in %d times\n", i);
			target_build_id = PANEL_BUILD_MAX;
		} else {
			DPU_WARN("read build id:0x%x\n", target_build_id);
			break;
		}
	}

	/* select panel from build id table */
	for (i = 0; i < build_id_size; ++i) {
		DPU_DEBUG("build_id[%d]&target_build_id&build_id_name[%d]:0x%x&0x%x&%a\n",
				i, i, build_id[i], target_build_id, build_id_name[i]);
		if (build_id[i] == target_build_id) {
			DPU_WARN("get build_id[%d]&target_build_id&build_id_name[%d]:0x%x&0x%x&%a\n",
					i, i, build_id[i], target_build_id, build_id_name[i]);
			sel_lcd_info = build_id_name[i];
			matched = true;
		}
	}

	default_index = 0;
	if (!matched && (target_build_id != PANEL_BUILD_MAX)) {
		for (i = 0; i < build_id_size; ++i) {
			if (build_id[i] > build_id[default_index])
				default_index = i;
		}
		sel_lcd_info = build_id_name[default_index];
		DPU_ERROR("failed to get matched panel, set %a as default\n", sel_lcd_info);
	}

error_with_deinit:
	dsi_minimal_disable(panel_id);
error_with_unregister_panel:
	unregister_panel(panel_id);
	return sel_lcd_info;
}

typedef const char *(*detect_func)(void *fdt, int32_t offset);
static detect_func g_detect_func[] = {
	get_lcd_info_by_name,
	get_lcd_info_by_gpio,
	get_lcd_info_by_build_id,
};

static const char *dpu_get_lcd_name_by_detect_type(void *fdt, int32_t offset)
{
	uint32_t detect_type;
	int ret;

	ret = dpu_dts_parse_u32(fdt, offset, "lcd_detect_type", &detect_type);
	if (ret) {
		DPU_ERROR("parse lcd_detect_type failed, "
				"default detect by name\n");
		return g_detect_func[0](fdt, offset);
	}

	DPU_DEBUG("get detect_type: %d\n", detect_type);
	if (detect_type < ARRAY_SIZE(g_detect_func))
		return g_detect_func[detect_type](fdt, offset);

	DPU_WARN("failed to get lcd_detect_type, default detect lcd by name\n");
	return g_detect_func[0](fdt, offset);
}

static void dpu_update_lcd_name_by_hw_id(void *fdt, int32_t offset, const char **lcd_name)
{
	int32_t hw_id_size, hw_id_name_size;
	EFI_STATUS Status;
	UINT32 BoardId;
	const char *hw_id_name[MAX_LCD_ID_SIZE];
	uint32_t hw_id[MAX_LCD_ID_SIZE];
	int32_t ret, i;

	/* Bypass update lcd_name if hw_id/hw_id name is not configured */
	if (!dpu_dts_read_bool(fdt, offset, "hw_id") ||
			!dpu_dts_read_bool(fdt, offset, "hw_id_name")) {
		DPU_DEBUG("hw_id or hw_id_name is not configered\n");
		return;
	}

	/* Check that the hw_id size matches the hw_id_name size. */
	hw_id_size = dpu_dts_get_u32_array_size(fdt, offset, "hw_id");
	hw_id_name_size = dpu_dts_get_string_array_size(fdt, offset, "hw_id_name");
	if (hw_id_size <= 0 || hw_id_name_size <= 0 ||
			hw_id_size != hw_id_name_size ||
			hw_id_name_size > MAX_LCD_ID_SIZE) {
		DPU_ERROR("hw_id or hw_id_name is invalid %d, %d\n",
				hw_id_size, hw_id_name_size);
		return;
	}

	DPU_DEBUG("get hw_id_size %d, hw_id_name_size %d\n", hw_id_size, hw_id_name_size);

  	Status = GetBoardId(&BoardId);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("failed to get board id, ret=%d\n", Status);
		return;
	}

	ret = dpu_dts_parse_string_array(fdt, offset, "hw_id_name", hw_id_name, hw_id_name_size);
	if (ret < 0 ) {
		DPU_ERROR("failed to get hw_id_name array, ret=%d\n", ret);
		return;
	}

	ret = dpu_dts_parse_u32_array(fdt, offset, "hw_id", hw_id);
	if (ret < 0) {
		DPU_INFO("parse hw_id array property failed\n");
		return;
	}

	/* Identify panel by product sub lot id */
	for (i = 0; i < hw_id_size; ++i) {
		DPU_DEBUG("BoardId:0x%x, hw_id[%d]:0x%x\n", BoardId, i, hw_id[i]);
		if ((BoardId & 0xFF) == hw_id[i]) {
			*lcd_name = hw_id_name[i];
			DPU_INFO("get compatiable panel:%a by hw_id:%u\n",
					hw_id_name[i], hw_id[i]);
		}
	}
}

int32_t dpu_get_lcd_type(const char *path)
{
	void *fdt;
	int32_t offset;
	int32_t ret;
	uint32_t mixer_id;
	const char *lcd_name;
	const char *status;
	const char *type;

	fdt = dpu_get_fdt();
	if (!fdt) {
		goto err;
	}

	offset = dpu_get_fdt_offset(fdt, path);
	if (offset < 0) {
		DPU_ERROR("parse path fail\n");
		goto err;
	}

	ret = dpu_dts_parse_string(fdt, offset, "status", &status);
	if (!ret) {
		if (!dpu_str_cmp(status, "disabled")) {
			DPU_INFO("%a is disabled\n", path);
			return 0;
		}
	}

	/* detect panel is connected */
	lcd_name = dpu_get_lcd_name_by_detect_type(fdt, offset);
	if (dpu_check_display1_avaliable(path, lcd_name) == -1)
		return 0;
	DPU_INFO("panel %a selected in %a\n", lcd_name, path);

	/* if panel is connected, identify panel by hw id */
	if (dpu_str_cmp(lcd_name, FAKE_PANEL_NAME))
		dpu_update_lcd_name_by_hw_id(fdt, offset, &lcd_name);

	ret = dpu_dts_parse_string(fdt, offset, "type", &type);
	if (ret) {
		DPU_INFO("parse type fail, use primary type\n");
		type = "primary";
	}
	DPU_DEBUG("panel type %a\n", type);

	ret = dpu_dts_parse_u32(fdt, offset, "sel_mixer_id", &mixer_id);
	if (!ret)
		set_panel_to_mixer_table(to_panel_id(type), mixer_id);

	ret = register_panel(to_panel_id(type), lcd_name);
	if (ret) {
		DPU_ERROR("register panel: %a failed\n", lcd_name);
		goto err_with_update_sel_lcd_name;
	}

	dpu_save_update_dts_string(path, "sel_lcd_name", lcd_name);

	return 0;

err_with_update_sel_lcd_name:
	dpu_save_update_dts_string(path, "sel_lcd_name", FAKE_PANEL_NAME);
	set_panel_to_mixer_table(to_panel_id(type), -1);
err:
	ret = register_panel(PANEL_PRIMARY, FAKE_PANEL_NAME);
	if (ret)
		DPU_ERROR("register panel_fake failed\n");

	return ret;
}

int32_t dpu_get_fake_lcd_type(const char *name0, const char *name1)
{
	int32_t ret;

	if (!name0 || !name0[0]) {
		DPU_ERROR("name0 is null or empty\n");
		return -1;
	}

	ret = register_panel(PANEL_PRIMARY, name0);
	if (ret) {
		DPU_ERROR("register primary panel_fake failed\n");
		return ret;
	}

	/* secondary panel is optional */
	if (!name1 || !name1[0]) {
		DPU_INFO("no secondary fake panel configured, skip\n");
	} else {
		ret = register_panel(PANEL_SECONDARY, name1);
		if (ret)
			DPU_INFO("register secondary panel_fake failed, may not exist in dts\n");
	}

	ret = register_panel(PANEL_OFFLINE, "panel_offline");
	if (ret)
		DPU_ERROR("register panel: panel_offline failed\n");

	return ret;
}
