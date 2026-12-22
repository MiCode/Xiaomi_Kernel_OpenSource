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

#include "platform_device.h"
#include "dpu_pipeline.h"
#include "panel_mgr.h"
#include "dpu_log.h"
#include "panel.h"
#include "dsi_hw_ctrl_ops.h"
#include "dsi_hw_ctrl.h"
#include "mipi_dsi_dev.h"
#include <string.h>
#include "osal.h"
#include "i2c/et5907mv-regulator.h"

#define READ_BACK_BUFFER_SIZE 256

static int panel_pinctrl_work_state_set(struct panel_seq_ctrl *seq_ctrl)
{
	int ret, i;
	uint32_t gpio_id;

	for (i = 0; i < seq_ctrl->seq_num; i++) {
		if (GPIO_TYPE != seq_ctrl->seq_info[i].io_type)
			continue;

		gpio_id = seq_ctrl->seq_info[i].id;
		ret = gpio_ioc_prepare(gpio_id, PINCTRL_FUNC0_GPIO, SINGLE_FUNC_IOC_NO_PULL);
		if (ret)
			DPU_ERROR("failed to set gpio %d config as work state\n",
					gpio_id);

		gpio_set_direction_output_value(gpio_id, 0, PANEL_IO_DELAY_1MS);
		DPU_DEBUG("set gpio %d as work state success\n", gpio_id);
	}

	return 0;
}

static void panel_pinctrl_sleep_state_set(struct panel_seq_ctrl *seq_ctrl)
{
	int i;
	uint32_t gpio_id;
	struct io_seq_info *seq_info;

	for (i = 0; i < seq_ctrl->seq_num; i++) {
		seq_info = &seq_ctrl->seq_info[i];
		if (GPIO_TYPE != seq_info->io_type)
			continue;

		gpio_id = seq_info->id;
		if (seq_info->ops_num >= 1 && seq_info->seq[seq_info->ops_num - 1].level == 1) {
			DPU_INFO("no need set gpio %d as sleep state\n", gpio_id);
			continue;
		}

		gpio_pull_status_set(gpio_id, SINGLE_FUNC_IOC_PULL_DOWN);
		gpio_set_direction_input_value(gpio_id, 0);
		DPU_INFO("set gpio %d as sleep state success\n", gpio_id);
	}

	return;
}

static int panel_pinctrl_state_set(struct panel_drv_private *priv,
		bool is_work_state)
{
	struct panel_seq_ctrl *power_on_seq_ctrl;
	struct panel_seq_ctrl *power_off_seq_ctrl;
	struct panel_seq_ctrl *reset_on_seq_ctrl;
	struct panel_seq_ctrl *reset_off_seq_ctrl;
	int ret;

	DPU_DEBUG("+\n");
	dpu_check_and_return(!priv, -1, "priv is null\n");

	power_on_seq_ctrl = &priv->power_on_seq_ctrl;
	power_off_seq_ctrl = &priv->power_off_seq_ctrl;
	reset_on_seq_ctrl = &priv->reset_on_seq_ctrl;
	reset_off_seq_ctrl = &priv->reset_off_seq_ctrl;

	if (is_work_state) {
		ret = panel_pinctrl_work_state_set(reset_on_seq_ctrl);
		if (ret) {
			DPU_ERROR("set te reset_on_seq_ctrl work error\n");
			return -1;
		}

		ret = panel_pinctrl_work_state_set(power_on_seq_ctrl);
		if (ret) {
			DPU_ERROR("set te power_on_seq_ctrl work error\n");
			return -1;
		}

		if (priv->need_te_func_switch) {
			ret = gpio_func_set(priv->lcd_te, PINCTRL_FUNC1_TE);
			if (ret) {
				DPU_ERROR("set te gpio %d as work error\n",
						priv->lcd_te);
				return -1;
			}
		}
		DPU_DEBUG("set all ioc as work state success\n");
	} else {
		panel_pinctrl_sleep_state_set(reset_off_seq_ctrl);
		panel_pinctrl_sleep_state_set(power_off_seq_ctrl);

		if (priv->need_te_func_switch) {
			ret = gpio_ioc_prepare(priv->lcd_te,
					PINCTRL_FUNC0_GPIO,
					SINGLE_FUNC_IOC_PULL_DOWN);
			if (ret)
				DPU_ERROR("set te gpio %d as sleep state error\n",
						priv->lcd_te);

			gpio_set_direction_input_value(priv->lcd_te, 0);
		}

		DPU_DEBUG("set all ioc as sleep state\n");
	}

	DPU_DEBUG("-\n");

	return 0;
}

extern int dsi_panel_cmd_set_send(struct panel_drv_private *priv, enum dsi_cmd_set_type type);

void send_power_sequence(struct panel_seq_ctrl *power_seq_ctrl)
{
	struct io_seq_info *seq_info;
	int i, j;

	if(!power_seq_ctrl) {
		DPU_INFO("the current has no reset gpio \n");
		return;
	}

	for (i = 0; i < power_seq_ctrl->seq_num; i++) {
		seq_info = &power_seq_ctrl->seq_info[i];
		if (seq_info->io_type == GPIO_TYPE) {
			for (j = 0; j < seq_info->ops_num; j++)
				gpio_set_direction_output_value(seq_info->id,
						seq_info->seq[j].level, seq_info->seq[j].delay);
		} else if (seq_info->io_type == LDO_TYPE) {
			for (j = 0; j < seq_info->ops_num; j++)
				ldo_set_direction_output_value(seq_info->id,
						seq_info->seq[j].level, seq_info->seq[j].delay);
		} else if (seq_info->io_type == ET5907MV_TYPE) {
			et5907mv_power_init();
			for (j = 0; j < seq_info->ops_num; j++) {
				if (seq_info->id == 4) {
					et5907mv_ldo4_power_enable(seq_info->seq[j].level, seq_info->seq[j].delay);
				} else if (seq_info->id == 7) {
					et5907mv_ldo7_power_enable(seq_info->seq[j].level, seq_info->seq[j].delay);
				} else {
					DPU_ERROR("please check ldo set!!!\n");
				}
			}
		}
	}
}

static int32_t panel_power_on(struct platform_device *pdev)
{
	struct panel_drv_private *priv;
	int ret = 0;

	DPU_DEBUG("+\n");
	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	ret = panel_pinctrl_state_set(priv, true);
	if (ret)
		DPU_ERROR("failed to set io state as work\n");

	send_power_sequence(&priv->power_on_seq_ctrl);

	panel_backlight_pre_power_on(pdev);

	if (!priv->reset_after_lp11) {
		DPU_DEBUG("reset before lp11\n");
		send_power_sequence(&priv->reset_on_seq_ctrl);
	}
	DPU_DEBUG("-\n");

	return ret;
}

static int32_t panel_reset_flush(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;
	int ret = 0;

	DPU_DEBUG("+\n");
	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	send_power_sequence(&priv->reset_on_seq_ctrl);

	DPU_DEBUG("-\n");
	return ret;
}

static int32_t panel_power_off(struct platform_device *pdev)
{
	struct panel_drv_private *priv;

	DPU_DEBUG("+\n");
	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	send_power_sequence(&priv->reset_off_seq_ctrl);

	send_power_sequence(&priv->power_off_seq_ctrl);

	panel_pinctrl_state_set(priv, false);

	DPU_DEBUG("-\n");
	DPU_INFO("panel power off\n");
	return 0;
}

static int32_t lcd_send_initial_cmd(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	return dsi_panel_cmd_set_send(priv, DSI_CMD_SET_ON);
}

static int32_t lcd_send_display_off_cmd(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;

	DPU_DEBUG("+\n");
	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	return dsi_panel_cmd_set_send(priv, DSI_CMD_SET_OFF);
}

static int32_t lcd_send_timing_switch_cmd(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	return dsi_panel_cmd_set_send(priv, DSI_CMD_SET_TIMING_SWITCH);
}

static int32_t lcd_panel_power_reg_read(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;
	struct dsi_cmd_set cmd_set = {0};
	struct dsi_cmd_desc cmd_desc = {0};
	uint8_t payload_tx[READ_BACK_BUFFER_SIZE] = {0x0a};
	size_t tx_len = 1;
	uint8_t payload_rx[READ_BACK_BUFFER_SIZE] = {0};
	size_t rx_len = 1;
	int ret = 0;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	cmd_desc.msg.channel = 0;
	cmd_desc.msg.flags = MIPI_DSI_MSG_USE_LPM;
	cmd_desc.msg.tx_buf = payload_tx;
	cmd_desc.msg.tx_len = tx_len;
	cmd_desc.msg.rx_buf = payload_rx;
	cmd_desc.msg.rx_len = rx_len;
	cmd_desc.msg.type = 0x14;

	cmd_set.num_cmds = 1;
	cmd_set.cmds = &cmd_desc;

	if (!priv->base.bta_en) {
		DPU_DEBUG("bta is disabled, no need to read\n");
		return 0;
	}

	ret = dsi_panel_cmd_read(priv, &cmd_set, payload_rx, rx_len);
	if (ret) {
		DPU_ERROR("failed to read panel power reg\n");
		return -1;
	}

	DPU_INFO("panel reg 0x%x: 0x%x\n", payload_tx[0], payload_rx[0]);

	return 0;
}

static int32_t need_reset_after_lp11(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_drv_private *priv;

	DPU_DEBUG("+\n");
	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	DPU_DEBUG("-\n");
	return priv->reset_after_lp11;
}

static const char *panel_get_dsi_display_path(uint32_t id)
{
	return (id == 0) ? DSI_DISPLAY0_DTS_PATH : DSI_DISPLAY1_DTS_PATH;
}

static int32_t panel_update_lockdown_info(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_lockdown_config *panel_lockdown_config;
	struct panel_drv_private *priv;
	struct dsi_cmd_set *cmd_set;
	uint32_t lockdown_info_array[8] = {0};
	const char *dts_path;
	int ret = 0, i = 0;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	panel_lockdown_config = &priv->lockdown_config;
	cmd_set = &panel_lockdown_config->id_cmd;
	if (!panel_lockdown_config->lockdown_cmds_rlen || !cmd_set->cmds || !cmd_set->num_cmds) {
		DPU_DEBUG("invliad lockdown info config, normal return\n");
		return -1;
	}

	ret = dsi_panel_cmd_write(priv, &panel_lockdown_config->lockdown_tx_cmd);
	if (ret) {
		DPU_ERROR("failed to write panel lockdown pre tx cmd\n");
	}

	ret = dsi_panel_cmd_read(priv, cmd_set,
			panel_lockdown_config->lockdown_info, panel_lockdown_config->lockdown_cmds_rlen);
	if (ret) {
		DPU_ERROR("failed to read panel lockdown\n");
		return -1;
	}

	for(i = 0; i < panel_lockdown_config->lockdown_cmds_rlen; i++) {
		lockdown_info_array[i] = (uint32_t)panel_lockdown_config->lockdown_info[i];
	}

	dts_path = panel_get_dsi_display_path(id);
	dpu_save_update_dts_u32_array(dts_path, "lockdown_info", lockdown_info_array, 8);

	DPU_INFO("display %u: update lockdown_info value: %02x %02x %02x %02x %02x %02x %02x %02x\n",
		id, lockdown_info_array[0], lockdown_info_array[1],
		lockdown_info_array[2], lockdown_info_array[3],
		lockdown_info_array[4], lockdown_info_array[5],
		lockdown_info_array[6], lockdown_info_array[7]);
	return 0;
}

static int32_t panel_update_wp_info(struct platform_device *pdev, uint32_t id, void *value)
{
	struct panel_wp_info_config *panel_wp_info_config;
	struct panel_drv_private *priv;
	struct dsi_cmd_set *cmd_set;
	char *wp_info_str = NULL;
	const char *dts_path;
	int ret = 0, i = 0;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	panel_wp_info_config = &priv->wp_info_config;
	cmd_set = &panel_wp_info_config->id_cmd;
	if (!panel_wp_info_config->wp_info_cmds_rlen || !cmd_set->cmds || !cmd_set->num_cmds) {
		DPU_INFO("no need update wp_info\n");
		return -1;
	}

	ret = dsi_panel_cmd_write(priv, &panel_wp_info_config->wp_info_tx_cmd);
	if (ret) {
		DPU_ERROR("failed to write panel wp_info pre tx cmd\n");
	}

	panel_wp_info_config->return_buf = dpu_mem_alloc(panel_wp_info_config->wp_info_cmds_rlen);
	if (!panel_wp_info_config->return_buf) {
		DPU_ERROR("wp_info return_buf is null\n");
		return -1;
	}

	memset(panel_wp_info_config->return_buf, 0x0, panel_wp_info_config->wp_info_cmds_rlen);
	ret = dsi_panel_cmd_read(priv, cmd_set,
			panel_wp_info_config->return_buf, panel_wp_info_config->wp_info_cmds_rlen);
	if (ret) {
		DPU_ERROR("failed to read panel wp_info, ret = %d\n", ret);
		dpu_mem_free(panel_wp_info_config->return_buf);
		panel_wp_info_config->return_buf = NULL;
		return -1;
	}

	for (i = 0; i < panel_wp_info_config->wp_info_cmds_rlen; i++) {
		DPU_INFO("display %u: wp_info read raw[%d] = 0x%02x\n",
				id, i, panel_wp_info_config->return_buf[i]);
	}

	wp_info_str = dpu_mem_alloc(panel_wp_info_config->wp_info_cmds_rlen * 2 + 1);
	if (!wp_info_str) {
		DPU_ERROR("Failed to allocate memory for wp_info_str\n");
		dpu_mem_free(panel_wp_info_config->return_buf);
		panel_wp_info_config->return_buf = NULL;
		return -1;
	}
	for (i = 0; i < panel_wp_info_config->wp_info_cmds_rlen; i++) {
		uint8_t val = panel_wp_info_config->return_buf[i];
		wp_info_str[i * 2] = "0123456789abcdef"[(val >> 4) & 0x0F];
		wp_info_str[i * 2 + 1] = "0123456789abcdef"[val & 0x0F];
	}
	wp_info_str[panel_wp_info_config->wp_info_cmds_rlen * 2] = '\0';

	dts_path = panel_get_dsi_display_path(id);
	dpu_save_update_dts_string(dts_path, "panel_wp_info", wp_info_str);
	DPU_INFO("display %u: update wp_info = %s, len = %u\n",
			id, wp_info_str, panel_wp_info_config->wp_info_cmds_rlen);

	dpu_mem_free(panel_wp_info_config->return_buf);
	dpu_mem_free(wp_info_str);
	panel_wp_info_config->return_buf = NULL;
	wp_info_str = NULL;

	return 0;
}

static struct ops_handle_table g_priv_handle[] = {
	{"set_backlight", panel_set_backlight},
	{"lcd_send_initial_cmd", lcd_send_initial_cmd},
	{"lcd_send_display_off_cmd", lcd_send_display_off_cmd},
	{"lcd_send_timing_switch_cmd", lcd_send_timing_switch_cmd},
	{"lcd_panel_power_reg_read", lcd_panel_power_reg_read},
	{"panel_reset_flush", panel_reset_flush},
	{"need_reset_after_lp11", need_reset_after_lp11},
	{"update_lockdown_info", panel_update_lockdown_info},
	{"update_wp_info", panel_update_wp_info},
	{"backlight_power_on", panel_backlight_power_on},
};

static int32_t panel_of_device_setup(struct platform_device *pdev)
{
	struct panel_drv_private *priv;
	struct dpu_panel_info *pinfo;
	int ret = 0;

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");
	priv->base.scene_id = -1;
	priv->base.external_connector_id = -1;

	if (!dpu_str_cmp(pdev->name, "panel_offline")) {
		DPU_DEBUG("parse panel_offline info\n");
		pinfo = &priv->base;
		pinfo->connector_id = CONNECTOR_WB0;
		pinfo->external_connector_id = CONNECTOR_WB1;
		pinfo->xres = 1440;
		pinfo->yres = 3200;
		pinfo->bpp = 4;

		priv->is_fake_panel = true;
	} else {
		DPU_DEBUG("parse %a info\n", pdev->name);
		ret = dsi_panel_info_parse(priv, pdev->name);
		if (ret) {
			DPU_ERROR("parse panel info failed, ret = %d\n", ret);
			return ret;
		}

		ret = panel_backlight_init(&priv->backlight, pdev->name);
		if (ret) {
			DPU_ERROR("init panel backlight failed, ret = %d\n", ret);
			return ret;
		}

	}

	return ret;
}

static void panel_of_device_remove(struct platform_device *pdev)
{
	struct panel_drv_private *priv;

	DPU_DEBUG("+\n");

	priv = to_panel_priv(platform_get_drvdata(pdev));
	dpu_check_and_no_retval(!priv, "priv is null\n");
	if (dpu_str_cmp(pdev->name, "panel_offline")) {
		DPU_DEBUG("release %a info\n", pdev->name);
		dsi_panel_info_release(priv);
	}

	DPU_DEBUG("-\n");
}

int32_t prepare_panel_data(struct platform_device *pdev, struct panel_dev *panel_dev)
{
	DPU_DEBUG("+\n");
	dpu_check_and_return(!panel_dev, -1, "panel dev is null\n");
	dpu_check_and_return(!pdev, -1, "platform_device is null\n");

	if (panel_of_device_setup(pdev)) {
		DPU_ERROR("Device initialization is failed!\n");
		return -1;
	}

	panel_dev->on = panel_power_on;
	panel_dev->off = panel_power_off;
	panel_dev->handle_table = g_priv_handle;
	panel_dev->ops_size = ARRAY_SIZE(g_priv_handle);

	DPU_DEBUG("-\n");
	return 0;
}

void unprepare_panel_data(struct platform_device *pdev)
{
	DPU_DEBUG("+\n");
	dpu_check_and_no_retval(!pdev, "platform_device is null\n");

	panel_of_device_remove(pdev);
	DPU_DEBUG("-\n");
}

int dsi_panel_cmd_read(struct panel_drv_private *priv,
		struct dsi_cmd_set *cmd_set, uint8_t *rx_buf, uint32_t rx_len)
{
	struct dsi_ctrl_hw_blk hw = {0};
	struct connector *connector;
	struct dsi_cmd_desc *cmd;
	int i, ret = 0;

	if (!cmd_set || !rx_buf || !rx_len) {
		DPU_ERROR("get invalid parameters\n");
		return -1;
	}

	cmd = &cmd_set->cmds[0];
	if (!cmd) {
		DPU_ERROR("get invalid cmd\n");
		return -1;
	}

	if (!priv->base.bta_en) {
		DPU_INFO("bta is disabled, can't read\n");
		return 0;
	}

	if (cmd_set->cmd_state == DSI_CMD_SET_STATE_LP)
		cmd->msg.flags |= MIPI_DSI_MSG_USE_LPM;
	cmd->msg.flags |= MIPI_DSI_MSG_UNICAST_COMMAND;
	cmd->msg.rx_buf = rx_buf;
	cmd->msg.rx_len = rx_len;

	connector = get_connector(priv->base.connector_id);
	dpu_check_and_return(!connector, -1, "connector is null\n");
	get_dsi_ctrl_hw(connector, &hw);
	ret = dsi_ctrl_cmd_desc_transfer(&hw, cmd);
	if (ret) {
		DPU_ERROR("panel failed to read cmd\n");
		cmd->msg.rx_buf = NULL;
		cmd->msg.rx_len = 0;
		return ret;
	}

	for (i = 0; i < rx_len; ++i) {
		DPU_DEBUG("read reg 0x%x: 0x%x\n",
			((uint8_t *)(cmd->msg.tx_buf))[0], ((uint8_t *)(cmd->msg.rx_buf))[i]);
	}

	cmd->msg.rx_buf = NULL;
	cmd->msg.rx_len = 0;
	return 0;
}


int dsi_panel_cmd_write(struct panel_drv_private *priv, struct dsi_cmd_set *cmd_set)
{
	struct dsi_ctrl_hw_blk hw = {0};
	struct dsi_ctrl_hw_blk hw_bind = {0};
	struct dsi_cmd_desc *cmd_descs;
	struct dsi_cmd_desc *cmd_desc;
	enum dsi_cmd_set_state state;
	struct connector *connector;
	int num_cmds;
	int ret = 0;
	int i;

	if (!priv) {
		DPU_ERROR("priv is null\n");
		return -1;
	}

	cmd_descs = cmd_set->cmds;
	num_cmds = cmd_set->num_cmds;
	state = cmd_set->cmd_state;

	if (!cmd_descs) {
		DPU_ERROR("no commands to be send, num cmds = %d\n", num_cmds);
		goto error;
	}

	connector = get_connector(priv->base.connector_id);
	dpu_check_and_return(!connector, -1, "connector is null\n");

	get_dsi_ctrl_hw(connector, &hw);
	if (connector->bind_connector)
		get_dsi_ctrl_hw(connector->bind_connector, &hw_bind);

	if (state == DSI_CMD_SET_STATE_LP)
		DPU_DEBUG("transfer cmd with low power mode\n");

	for (i = 0; i < num_cmds; i++) {
		cmd_desc = &cmd_descs[i];

		if (state == DSI_CMD_SET_STATE_LP)
			cmd_desc->msg.flags |= MIPI_DSI_MSG_USE_LPM;

		ret = dsi_ctrl_cmd_desc_transfer(&hw, cmd_desc);
		if (ret) {
			DPU_ERROR("panel failed to send cmd set\n");
			return ret;
		}
		if (connector->bind_connector) {
			ret = dsi_ctrl_cmd_desc_transfer(&hw_bind, cmd_desc);
			if (ret) {
				DPU_ERROR("panel failed to send bind cmd set\n");
				return ret;
			}
		}

		if (cmd_desc->post_wait_us)
			dpu_udelay(cmd_desc->post_wait_us);
	}
error:
	return ret;
}

int dsi_panel_cmd_set_send(struct panel_drv_private *priv, enum dsi_cmd_set_type type)
{
	struct dsi_cmd_set *dsi_cmd_sets;
	int ret = 0;

	if (!priv) {
		DPU_ERROR("priv is null\n");
		return -1;
	}

	dsi_cmd_sets = &priv->cmd_sets[type];
	ret = dsi_panel_cmd_write(priv, dsi_cmd_sets);

	return ret;
}
