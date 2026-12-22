// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023, The Linux Foundation. All rights reserved.
 * Copyright (c) 2023 XiaoMi, Inc. All rights reserved.
 */
#define pr_fmt(fmt)	"mi-dsi-display:[%s] " fmt, __func__

#include <linux/notifier.h>
#include <soc/xring/xr_pmic_key_event.h>

#include "dsi_display.h"
#include "dsi_panel.h"
#include "dsi_esd.h"
#include "dsi_host.h"
#include "dsi_connector.h"
#include <display/xring_dpu_drm.h>
#include "mi_disp_print.h"
#include "mi_dsi_display.h"
#include "mi_dsi_panel.h"
#include "mi_disp_feature.h"
#include "mi_panel_id.h"
#include "mi_disp_flatmode.h"
#include "drm/drm_mipi_dsi.h"

#define MAX_CMDLINE_PARAM_LEN	 512
#define MAX_DEBUG_POLICY_CMDLINE_LEN 64
#define MAX_RX_BUF_SIZE 256
static char display_debug_policy[MAX_DEBUG_POLICY_CMDLINE_LEN] = {0};

struct dsi_read_info {
	bool is_read_success;
	u32 rx_len;
	u8 rx_buf[MAX_RX_BUF_SIZE];
};

static struct dsi_read_info g_dsi_read_info;

int mi_get_disp_id(const char *display_type)
{
	if (!strncmp(display_type, "primary", 7))
		return MI_DISP_PRIMARY;
	else
		return MI_DISP_SECONDARY;
}

struct dsi_display *mi_get_primary_dsi_display(void)
{
	struct disp_feature *df = mi_get_disp_feature();
	struct disp_display *dd_ptr = NULL;
	struct dsi_display *dsi_display = NULL;

	if (df) {
		dd_ptr = &df->d_display[MI_DISP_PRIMARY];
		if (dd_ptr->display && dd_ptr->intf_type == MI_INTF_DSI) {
			dsi_display = (struct dsi_display *)dd_ptr->display;
			return dsi_display;
		} else {
			return NULL;
		}
	} else {
		return NULL;
	}
}

struct dsi_display *mi_get_secondary_dsi_display(void)
{
	struct disp_feature *df = mi_get_disp_feature();
	struct disp_display *dd_ptr = NULL;
	struct dsi_display *dsi_display = NULL;

	if (df) {
		dd_ptr = &df->d_display[MI_DISP_SECONDARY];
		if (dd_ptr->display && dd_ptr->intf_type == MI_INTF_DSI) {
			dsi_display = (struct dsi_display *)dd_ptr->display;
			return dsi_display;
		} else {
			return NULL;
		}
	} else {
		return NULL;
	}
}

int mi_dsi_display_set_disp_param(void *display,
			struct disp_feature_ctl *ctl)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	char trace_buf[64];
	int ret = 0;

	if (!dsi_display || !ctl) {
		DISP_ERROR("Invalid display or ctl ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(display);
	mi_dsi_acquire_wakelock(dsi_display->panel);
	snprintf(trace_buf, sizeof(trace_buf), "set_disp_param:%s",
			get_disp_feature_id_name(ctl->feature_id));
	ret = mi_dsi_panel_set_disp_param(dsi_display->panel, ctl);
	mi_dsi_release_wakelock(dsi_display->panel);
	dsi_display_unlock(display);

	return ret;
}

int mi_dsi_display_get_disp_param(void *display,
			struct disp_feature_ctl *ctl)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_get_disp_param(dsi_display->panel, ctl);
}

ssize_t mi_dsi_display_show_disp_param(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_show_disp_param(dsi_display->panel, buf, size);
}

void mi_dsi_display_set_dsi_phy_rw(struct disp_display *dd_ptr, const char *opt)
{
}

void mi_dsi_display_set_dsi_porch_rw(struct disp_display *dd_ptr, const char *opt)
{
}

ssize_t mi_dsi_display_show_dsi_phy_rw(void *display,
			char *buf, size_t size)
{
	int ret = 0;

	return ret;
}

ssize_t mi_dsi_display_show_dsi_porch_rw(void *display,
			char *buf, size_t size)
{
	ssize_t count = 0;

	return count;
}

ssize_t mi_dsi_display_show_pps_rw(void *display,
			char *buf, size_t size)
{
	ssize_t count = 0;

	return count;
}

int mi_dsi_display_write_dsi_cmd(void *display,
			struct dsi_cmd_rw_ctl *ctl)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(display);
	mi_dsi_acquire_wakelock(dsi_display->panel);
	ret = mi_dsi_panel_write_dsi_cmd(dsi_display->panel, ctl);
	mi_dsi_release_wakelock(dsi_display->panel);
	dsi_display_unlock(display);

	return ret;
}

int mi_dsi_display_read_dsi_cmd(void *display,
			struct dsi_cmd_rw_ctl *ctl)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_cmd_set cmd_set = {0};
	struct dsi_cmd_desc cmd_desc = {0};
	int i = 0, ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	cmd_set.cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set.type = DSI_CMD_SET_COMMON;
	cmd_set.num_infos = 0;
	cmd_set.num_cmds = 1;
	cmd_set.port_index = DSI_PORT_MAX;
	cmd_set.cmds = &cmd_desc;
	cmd_set.payload_size = 1;

	cmd_desc.msg.channel = 0;
	cmd_desc.msg.flags   |= MIPI_DSI_MSG_UNICAST_COMMAND;
	cmd_desc.msg.rx_len  = ctl->rx_len;
	cmd_desc.msg.rx_buf  = ctl->rx_ptr;
	cmd_desc.port_index  = ctl->is_master_port ? 0 : 1;

	dsi_display_lock(dsi_display);
	mi_dsi_acquire_wakelock(dsi_display->panel);
	ret = dsi_panel_create_cmd_packets(ctl->tx_ptr, ctl->tx_len, 1, &cmd_desc);
	if (ret) {
		DISP_ERROR("dsi_panel_create_cmd_packets failed\n");
		mi_dsi_release_wakelock(dsi_display->panel);
		dsi_display_unlock(dsi_display);
		return -EINVAL;
	}

	ret = dsi_cmd_set_send(dsi_display, cmd_set.type, &cmd_set, USE_CPU);
	mi_dsi_release_wakelock(dsi_display->panel);
	dsi_display_unlock(dsi_display);

	for (i = 0; i < cmd_desc.msg.rx_len; i++)
		DISP_INFO("read reg 0x%x: 0x%x\n",
			((u8 *)cmd_desc.msg.tx_buf)[0], ((u8 *)cmd_desc.msg.rx_buf)[i]);

	return ret;
}

int mi_dsi_display_set_mipi_rw(void *display, char *buf)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_cmd_rw_ctl ctl;
	int ret = 0;
	char *token = NULL, *input_copy = NULL, *input_dup = NULL;
	const char *delim = " ";
	bool is_read = false;
	bool is_master_port = true;
	char *buffer = NULL;
	char *alloc_buffer = NULL;
	u32 buf_size = 0;
	u32 tmp_data = 0;

	memset(&ctl, 0, sizeof(struct dsi_cmd_rw_ctl));
	memset(&g_dsi_read_info, 0, sizeof(struct dsi_read_info));

	DISP_TIME_INFO("[%s] input buffer:{%s}\n", dsi_display->panel->mi_panel.type, buf);

	if (dsi_display->panel->initialized == false) {
		DISP_ERROR("panel is not initialized\n");
		goto exit;
	}

	input_copy = kstrdup(buf, GFP_KERNEL);
	if (!input_copy) {
		ret = -ENOMEM;
		goto exit;
	}

	input_dup = input_copy;
	/* removes leading and trailing whitespace from input_copy */
	input_copy = strim(input_copy);

	/* Split a string into token */
	token = strsep(&input_copy, delim);
	ret = kstrtoint(token, 10, &tmp_data);
	if (ret) {
		DISP_ERROR("input buffer conversion failed\n");
		goto exit_free0;
	}
	is_read = !!(tmp_data & 0x1);
	is_master_port = !(tmp_data & 0x2);

	/* Removes leading whitespace from input_copy */
	if (input_copy)
		input_copy = skip_spaces(input_copy);
	else
		goto exit_free0;

	token = strsep(&input_copy, delim);
	if (token) {
		ret = kstrtoint(token, 10, &tmp_data);
		if (ret) {
			DISP_ERROR("input buffer conversion failed\n");
			goto exit_free0;
		}
		if (tmp_data > sizeof(g_dsi_read_info.rx_buf)) {
			DISP_ERROR("read size exceeding the limit %lu\n",
					sizeof(g_dsi_read_info.rx_buf));
			goto exit_free0;
		}
		ctl.rx_len = tmp_data;
		ctl.rx_ptr = g_dsi_read_info.rx_buf;
	}

	/* Removes leading whitespace from input_copy */
	if (input_copy)
		input_copy = skip_spaces(input_copy);
	else
		goto exit_free0;

	if (strlen(input_copy) > 0 && strlen(input_copy) <  128*1024) {
		alloc_buffer = kzalloc(strlen(input_copy)+1, GFP_KERNEL);
		if (!alloc_buffer) {
			ret = -ENOMEM;
			goto exit_free0;
		}
		buffer = alloc_buffer;
	} else {
		DISP_ERROR("read/write size exceeding the limit\n");
		ret = -ENOMEM;
		goto exit_free0;
	}
	token = strsep(&input_copy, delim);
	while (token) {
		ret = kstrtoint(token, 16, &tmp_data);
		if (ret) {
			DISP_ERROR("input buffer conversion failed\n");
			goto exit_free1;
		}
		DISP_INFO("buffer[%d] = 0x%02x\n", buf_size, tmp_data);
		buffer[buf_size++] = (tmp_data & 0xff);
		/* Removes leading whitespace from input_copy */
		if (input_copy) {
			input_copy = skip_spaces(input_copy);
			token = strsep(&input_copy, delim);
		} else {
			token = NULL;
		}
	}

	/* check buffer's fist num to find whether set LP/HS flag to send command: (00: LP)/(01:HS) */
	if (buffer[0] < MI_DSI_CMD_MAX_STATE) {
		if (buffer[0] == 0x00)
			ctl.tx_state = MI_DSI_CMD_LP_STATE;
		else if (buffer[0] == 0x01)
			ctl.tx_state = MI_DSI_CMD_HS_STATE;
		++buffer;
		--buf_size;
	} else {
		ctl.tx_state = MI_DSI_CMD_LP_STATE;
		DISP_INFO("transfer speed not set, default use LPM. buffer[0] = 0x%02x\n", buffer[0]);
	}
	DISP_INFO("ctl.tx_state= 0x%02x\n", ctl.tx_state);

	ctl.tx_len = buf_size;
	ctl.tx_ptr = buffer;
	ctl.is_master_port = is_master_port;
	if (is_read) {
		ret = mi_dsi_display_read_dsi_cmd(dsi_display, &ctl);
		if (ret) {
			DISP_ERROR("read dsi cmd transfer failed rc = %d\n", ret);
			ret = -EAGAIN;
		} else {
			g_dsi_read_info.is_read_success = true;
			g_dsi_read_info.rx_len = ctl.rx_len;
			ret = 0;
		}
	} else {
		ret = mi_dsi_display_write_dsi_cmd(dsi_display, &ctl);
	}

exit_free1:
	kfree(alloc_buffer);
exit_free0:
	kfree(input_dup);
exit:

	return ret;
}

ssize_t mi_dsi_display_show_mipi_rw(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	ssize_t count = 0;
	int i = 0;
	const char help_message[] = {
		"\tFirst byte means write/read: 00/01 (Decimalism)\n"
		"\tSecend byte means read back bytes size (Decimalism)\n"
		"\tThird byte means LP/HS send: 00/01 (Hexadecimal)\n"
		"\tExample:\n"
		"\t\twrite:00 00 00 39 00 00 00 00 00 03 51 07 FF\n"
		"\t\tread: 01 02 00 06 01 00 00 00 00 01 52\n"
	};

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	if (g_dsi_read_info.is_read_success) {
		for (i = 0; i < g_dsi_read_info.rx_len; i++) {
			if (i == g_dsi_read_info.rx_len - 1) {
				count += snprintf(buf + count, PAGE_SIZE - count, "0x%02X\n",
					 g_dsi_read_info.rx_buf[i]);
			} else {
				count += snprintf(buf + count, PAGE_SIZE - count, "0x%02X,",
					 g_dsi_read_info.rx_buf[i]);
			}
		}
	} else {
		count = snprintf(buf, PAGE_SIZE, "%s\n", help_message);
	}

	return count;
}

ssize_t mi_dsi_display_read_panel_info(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	char *pname = NULL;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	if (dsi_display->panel->panel_info.name) {
		/* find the last occurrence of a character in a string */
		pname = strrchr(dsi_display->panel->panel_info.name, ',');
		if (pname && *pname)
			ret = snprintf(buf, size, "panel_name=%s\n", ++pname);
		else
			ret = snprintf(buf, size, "panel_name=%s\n", dsi_display->panel->panel_info.name);
	} else {
		ret = snprintf(buf, size, "panel_name=%s\n", "null");
	}

	return ret;
}

int mi_dsi_display_read_panel_infos(struct dsi_display *display)
{
	char *buf = kmalloc(4095, GFP_KERNEL);

	if (!buf) {
		DSI_ERROR("Failed to allocate memory for buffer\n");
		return -ENOMEM;
	}

	if (!display || !display->panel) {
		DSI_ERROR("Invalid display or panel pointer\n");
		kfree(buf);
		return -EINVAL;
	}

	if (display->panel->mi_panel.mi_cfg.panel_build_id_read_needed) {
		if (mi_dsi_display_read_panel_build_id(display)) {
			DISP_INFO("[%s] DSI display read panel build id failed\n",
						display->panel->panel_info.name);
		}
	}

	mi_dsi_display_read_wp_info((void *)display, buf, 4095);
	mi_dsi_display_read_cell_id((void *)display, buf, 4095);
	mi_dsi_display_read_lockdown_info((void *)display, buf, 4095);

	kfree(buf);
	return 0;
}

int mi_dsi_display_read_panel_build_id(struct dsi_display *display)
{
	int rc = 0;
	struct drm_panel_build_id_config *config;
	struct dsi_cmd_desc cmd;
	struct dsi_panel *panel;
	struct mi_dsi_panel_cfg *mi_cfg;

	if (!display || !display->panel)
		return -EINVAL;

	panel = display->panel;
	mi_cfg = &panel->mi_panel.mi_cfg;
	if (!mi_cfg || !mi_cfg->panel_build_id_read_needed) {
		DISP_INFO("panel build id do not have to read\n");
		return 0;
	}

	config = &(panel->mi_panel.id_config);

	cmd = config->id_cmd.cmds[0];

	rc = mi_dsi_display_cmd_read(display, cmd, &config->build_id, config->id_cmds_rlen);

	if (rc) {
		DISP_ERROR("[DSI] Display command receive failed, rc=%d\n", rc);
	} else {
		mi_cfg->panel_build_id_read_needed = false;
		DISP_INFO("panel build id read success, build_id=0x%02X\n", config->build_id);
	}

	return rc;
}

ssize_t mi_dsi_display_read_panel_build_id_info(void *display,
		char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_panel *panel;
	int ret = 0;
	int real_build_id = 0;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	panel = dsi_display->panel;
	if (panel->mi_panel.id_config.build_id) {
		DISP_DEBUG("%llu-%d", panel->mi_panel.mi_cfg.mi_panel_id, panel->mi_panel.id_config.build_id);
		real_build_id = mi_get_panel_build_id(panel->mi_panel.mi_cfg.mi_panel_id, panel->mi_panel.id_config.build_id);
		ret = snprintf(buf, size, "P%02X\n", real_build_id);
	} else {
		ret = snprintf(buf, size, "%s\n", "Unsupported");
	}
	return ret;
}

static int mi_dsi_display_re_read_wp_info(struct dsi_display *display)
{
	int rc = 0;
	struct drm_panel_wp_config *config;
	struct dsi_cmd_desc cmd;
	struct dsi_cmd_set *cmd_sets = NULL;

	if (!display || !display->panel)
		return -EINVAL;

	config = &(display->panel->mi_panel.wp_config);
	if (config->wp_cmd.num_cmds == 0 || config->wp_cmds_rlen == 0)
		return -EINVAL;

	cmd_sets = &config->pre_tx_cmd;
	if (cmd_sets->num_cmds != 0) {
		rc = mi_dsi_display_cmd_write(display, cmd_sets);
		if (rc) {
			DISP_ERROR("send cell id pre cmd failed!");
			return rc;
		}
	}

	cmd = config->wp_cmd.cmds[0];
	if (!config->return_buf) {
		DISP_ERROR("[%s] wp_info return buffer is null, rc=%d\n",
			display->panel->panel_info.name, rc);
		return -ENOMEM;
	}

	memset(config->return_buf, 0x0, sizeof(*config->return_buf));

	rc = mi_dsi_display_cmd_read(display, cmd, config->return_buf, config->wp_cmds_rlen);
	if (rc)
		DISP_ERROR("[DSI] Display command receive failed, rc=%d\n", rc);
	return rc;
}

ssize_t mi_dsi_display_read_wp_info(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_panel *panel;
	struct drm_panel_wp_config *config;
	int display_id = 0;
	char *wp_info_str;
	int ret = 0, i = 0;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	display_id = dsi_display->display_type;
	panel = dsi_display->panel;
	config = &(dsi_display->panel->mi_panel.wp_config);

	if (strlen(config->wp_info) < 32 && config->wp_info && strstr(config->wp_info, "00000000") == NULL) {
		strcpy(config->oled_wp_info_str, config->wp_info);
		config->oled_wp_info_str[strlen(config->wp_info)] = '\0';
		DISP_INFO("display %d: wp_info form uefi is: %s\n", display_id, config->wp_info);
		ret = snprintf(buf, size, "%s\n", config->oled_wp_info_str);
		return ret;
	}

	wp_info_str = config->oled_wp_info_str;

	if (!strlen(wp_info_str) || strstr(wp_info_str, "00000000") != NULL) {
		DISP_WARN("[%s-%d]read oled_wp_info_str() failed from cmdline\n",
				dsi_display->panel->panel_info.name, display_id);
		if (mi_get_panel_id_by_dsi_panel(panel) == O81A_PANEL_PA) {
			DISP_INFO("failed to get wp_info from uefi, default wp_info is %s\n", wp_info_str);
		} else {
			ret = mi_dsi_display_re_read_wp_info(display);
			if (ret) {
				wp_info_str = NULL;
				DISP_ERROR("[%s-%d] read wp_info failed, rc=%d\n",
						dsi_display->panel->panel_info.name, display_id, ret);
				return ret;
			}

			for (i = 0; i < panel->mi_panel.wp_config.wp_cmds_rlen-panel->mi_panel.wp_config.wp_read_info_index; i++)
				snprintf(wp_info_str + i * 2, size - (i * 2), "%02x",
						panel->mi_panel.wp_config.return_buf[i +
						panel->mi_panel.wp_config.wp_read_info_index]);
		}
	}

	DISP_TIME_INFO("display %d wp info is %s,index is %d\n",
			dsi_display->display_type, wp_info_str,
			panel->mi_panel.wp_config.wp_read_info_index);
	ret = snprintf(buf, size, "%s\n", wp_info_str);
	return ret;
}

static int mi_dsi_display_re_read_lockdown_info(struct dsi_display *display)
{
	int rc = 0;
	struct drm_panel_lockdown_config *config;
	struct dsi_cmd_desc cmd;
	struct dsi_cmd_set *cmd_sets = NULL;

	if (!display || !display->panel)
		return -EINVAL;

	config = &(display->panel->mi_panel.lockdown_config);
	if (config->lockdown_cmd.num_cmds == 0 || config->lockdown_cmds_rlen == 0)
		return -EINVAL;

	cmd_sets = &config->pre_tx_cmd;
	if (cmd_sets->num_cmds != 0) {
		rc = mi_dsi_display_cmd_write(display, cmd_sets);
		if (rc) {
			DISP_ERROR("send lockdown pre cmd failed!");
			return rc;
		}
	}

	cmd = config->lockdown_cmd.cmds[0];
	if (!config->return_buf) {
		DISP_ERROR("[%s] lockdown_info return buffer is null, rc=%d\n",
			display->panel->panel_info.name, rc);
		return -ENOMEM;
	}

	memset(config->return_buf, 0x0, config->lockdown_cmds_rlen);

	rc = mi_dsi_display_cmd_read(display, cmd, config->return_buf, config->lockdown_cmds_rlen);
	if (rc)
		DISP_ERROR("[DSI] Display command receive failed, rc=%d\n", rc);
	return rc;
}

ssize_t mi_dsi_display_read_lockdown_info(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_panel *panel;
	struct drm_panel_lockdown_config *config;
	int display_id = 0;
	int ret = 0, i = 0;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	display_id = dsi_display->display_type;
	panel = dsi_display->panel;
	config = &(dsi_display->panel->mi_panel.lockdown_config);

	if (config->lockdown_cmd.num_cmds == 0 || config->lockdown_cmds_rlen == 0) {
		DISP_DEBUG("display %d: lockdown_info config not valid\n", display_id);
		return -EINVAL;
	}

	for (i = 0; i < config->lockdown_cmds_rlen; i++) {
		if (config->lockdown_info[i] != 0xFF) {
			DISP_INFO("[%s-%d]read lockdown_info success from cmdline\n",
					dsi_display->panel->panel_info.name, display_id);
			return 0;
		}
	}

	ret = mi_dsi_display_re_read_lockdown_info(display);
	if (ret) {
		DISP_ERROR("[%s-%d] read lockdown_info failed, rc=%d\n",
				dsi_display->panel->panel_info.name, display_id, ret);
		return ret;
	}

	/* Update lockdown_info */
	for (i = 0; i < config->lockdown_cmds_rlen && i < 32; i++)
		config->lockdown_info[i] = config->return_buf[i];
	config->lockdown_info_len = config->lockdown_cmds_rlen;

	memcpy(buf, config->lockdown_info, config->lockdown_cmds_rlen);

	return ret;
}

int mi_dsi_display_get_fps(void *display, struct disp_fps_info *fps_info)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_panel_mode *cur_mode = NULL;
	int ret = 0;

	if (!dsi_display || !dsi_display->panel || !fps_info) {
		DISP_ERROR("Invalid params\n");
		return -EINVAL;
	}

	mutex_lock(&dsi_display->display_lock);
	cur_mode = dsi_display->panel->panel_info.current_mode;
	if (cur_mode) {
		if (cur_mode->mi_timing.ddic_mode == DDIC_MODE_IDLE)
			fps_info->fps = cur_mode->mi_timing.ddic_min_refresh_rate;
		else
			fps_info->fps = cur_mode->cur_timing->framerate;
		memcpy(&fps_info->mode, &cur_mode->mi_timing, sizeof(struct mi_mode_info));
	} else {
		ret = -EINVAL;
	}
	mutex_unlock(&dsi_display->display_lock);

	return ret;
}

int mi_dsi_display_set_doze_brightness(void *display,
			u32 doze_brightness)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int disp_id = MI_DISP_PRIMARY;
	int ret = 0;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("invalid display/panel\n");
		return -EINVAL;
	}

	if (dsi_display->panel->mi_panel.mi_cfg.hwc_set_doze_brightness) {
		DISP_DEBUG("hwc_doze_brightness is enabled, skip set doze_brightness by mi_disp_ioctl\n");
		return ret;
	}

	dsi_display_lock(dsi_display);
	mi_dsi_acquire_wakelock(dsi_display->panel);
	mutex_lock(&dsi_display->panel->mi_panel.mi_cfg.doze_lock);
	ret = mi_dsi_panel_set_doze_brightness(dsi_display->panel,
				doze_brightness, USE_CPU);
	mutex_unlock(&dsi_display->panel->mi_panel.mi_cfg.doze_lock);
	mi_dsi_release_wakelock(dsi_display->panel);
	dsi_display_unlock(dsi_display);

	disp_id = mi_get_disp_id(dsi_display->panel->mi_panel.type);
	mi_disp_feature_event_notify_by_type(disp_id, MI_DISP_EVENT_DOZE,
			sizeof(doze_brightness), doze_brightness);

	return ret;

}

int mi_dsi_display_get_doze_brightness(void *display,
			u32 *doze_brightness)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_get_doze_brightness(dsi_display->panel,
				doze_brightness);
}

int mi_dsi_display_get_brightness(void *display,
			u32 *brightness)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_get_brightness(dsi_display->panel,
				brightness);
}

int mi_dsi_display_set_fp_unlock_state(void *display,
			u32 fp_unlock_value)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(dsi_display);
	mi_dsi_acquire_wakelock(dsi_display->panel);
	ret = mi_dsi_panel_set_fp_unlock_state(dsi_display->panel, fp_unlock_value);
	mi_dsi_release_wakelock(dsi_display->panel);
	dsi_display_unlock(dsi_display);

	return ret;
}

int mi_dsi_display_write_dsi_cmd_set(void *display,
			int type)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	mi_dsi_acquire_wakelock(dsi_display->panel);
	ret = mi_dsi_panel_write_dsi_cmd_set(dsi_display->panel, type);
	mi_dsi_release_wakelock(dsi_display->panel);

	return ret;
}

ssize_t mi_dsi_display_show_dsi_cmd_set_type(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_show_dsi_cmd_set_type(dsi_display->panel, buf, size);
}

int mi_dsi_display_set_brightness_clone(void *display,
			u32 brightness_clone)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	ret = mi_dsi_panel_set_brightness_clone(dsi_display->panel,
				brightness_clone);

	return ret;
}

int mi_dsi_display_get_brightness_clone(void *display,
			u32 *brightness_clone)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_get_brightness_clone(dsi_display->panel,
				brightness_clone);
}

int mi_dsi_display_get_max_brightness_clone(void *display,
			u32 *max_brightness_clone)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return mi_dsi_panel_get_max_brightness_clone(dsi_display->panel,
				max_brightness_clone);
}

ssize_t mi_dsi_display_get_hw_vsync_info(void *display,
			char *buf, size_t size)
{
	return 0;
}

static ssize_t compose_ddic_cell_id(struct dsi_display *display,
		char *outbuf, u32 outbuf_len, const char *inbuf, u32 inbuf_len)
{
	int i = 0;
	int idx = 0;
	ssize_t count = 0;
	const char ddic_cell_id_dictionary[36] = {
		'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B',
		'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
		'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	};
	/* ASCII字符和十进制对照表 (0-127) */
	const char ascii_table[128] = {
		/* 0-31: 控制字符 */
		' ', ' ', ' ', ' ',  /* 0-3: NUL, SOH, STX, ETX */
		' ', ' ', ' ', ' ',  /* 4-7: EOT, ENQ, ACK, BEL */
		' ', ' ', ' ', ' ',  /* 8-11: BS, TAB, LF, VT */
		' ', ' ', ' ', ' ',  /* 12-15: FF, CR, SO, SI */
		' ', ' ', ' ', ' ',  /* 16-19: DLE, DC1, DC2, DC3 */
		' ', ' ', ' ', ' ',  /* 20-23: DC4, NAK, SYN, ETB */
		' ', ' ', ' ', ' ',  /* 24-27: CAN, EM, SUB, ESC */
		' ', ' ', ' ', ' ',  /* 28-31: FS, GS, RS, US */
		/* 32-126: 可打印字符 */
		' ', '!', '"', '#',  /* 32-35: 空格, !, ", # */
		'$', '%', '&', '\'', /* 36-39: $, %, &, ' */
		'(', ')', '*', '+',  /* 40-43: (, ), *, + */
		',', '-', '.', '/',  /* 44-47: ,, -, ., / */
		'0', '1', '2', '3',  /* 48-51: 0, 1, 2, 3 */
		'4', '5', '6', '7',  /* 52-55: 4, 5, 6, 7 */
		'8', '9', ':', ';',  /* 56-59: 8, 9, :, ; */
		'<', '=', '>', '?',  /* 60-63: <, =, >, ? */
		'@', 'A', 'B', 'C',  /* 64-67: @, A, B, C */
		'D', 'E', 'F', 'G',  /* 68-71: D, E, F, G */
		'H', 'I', 'J', 'K',  /* 72-75: H, I, J, K */
		'L', 'M', 'N', 'O',  /* 76-79: L, M, N, O */
		'P', 'Q', 'R', 'S',  /* 80-83: P, Q, R, S */
		'T', 'U', 'V', 'W',  /* 84-87: T, U, V, W */
		'X', 'Y', 'Z', '[',  /* 88-91: X, Y, Z, [ */
		'\\', ']', '^', '_', /* 92-95: \, ], ^, _ */
		'`', 'a', 'b', 'c',  /* 96-99: `, a, b, c */
		'd', 'e', 'f', 'g',  /* 100-103: d, e, f, g */
		'h', 'i', 'j', 'k',  /* 104-107: h, i, j, k */
		'l', 'm', 'n', 'o',  /* 108-111: l, m, n, o */
		'p', 'q', 'r', 's',  /* 112-115: p, q, r, s */
		't', 'u', 'v', 'w',  /* 116-119: t, u, v, w */
		'x', 'y', 'z', '{',  /* 120-123: x, y, z, { */
		'|', '}', '~', ' '   /* 124-127: |, }, ~, DEL */
	};

	if (!outbuf || !inbuf) {
		DISP_ERROR("invalid params\n");
		return -EINVAL;
	}

	for (i = 0; i < inbuf_len; i++) {
		if (display->panel->mi_panel.cell_id_config.cell_id_map_use_ascii) {
			idx = inbuf[i] > 127 ? 127 : inbuf[i];
				count += snprintf(outbuf + count, outbuf_len - count, "%c",
					ascii_table[idx]);
		} else {
			idx = inbuf[i] > 35 ? 35 : inbuf[i];
				count += snprintf(outbuf + count, outbuf_len - count, "%c",
					ddic_cell_id_dictionary[idx]);
		}
		DISP_DEBUG("cell_id[%d] = 0x%02X, ch=%c\n", i, idx,
				ddic_cell_id_dictionary[idx]);
	}

	return count;
}

static ssize_t mi_dsi_display_read_ddic_cell_id(struct dsi_display *display,
		char *buf, size_t size)
{
	int rc = 0;
	struct drm_panel_cell_id_config *config;
	struct dsi_cmd_desc cmd;
	struct dsi_cmd_set *cmd_sets = NULL;

	if (!display || !display->panel)
		return -EINVAL;

	config = &(display->panel->mi_panel.cell_id_config);
	if (config->cell_id_cmd.num_cmds == 0 || config->cell_id_cmds_rlen == 0)
		return -EINVAL;

	cmd_sets = &config->pre_tx_cmd;
	if (cmd_sets->num_cmds != 0) {
		rc = mi_dsi_display_cmd_write(display, cmd_sets);
		if (rc) {
			DISP_ERROR("send cell id pre cmd failed!");
			return rc;
		}
	}

	cmd = config->cell_id_cmd.cmds[0];
	if (!config->return_buf) {
		DISP_ERROR("[%s] cell_id_info return buffer is null, rc=%d\n",
			display->panel->panel_info.name, rc);
		return -ENOMEM;
	}

	memset(config->return_buf, 0x0, sizeof(*config->return_buf));
	rc = mi_dsi_display_cmd_read(display, cmd, config->return_buf, config->cell_id_cmds_rlen);
	if (!rc) {
		rc = compose_ddic_cell_id(display, buf, size, config->return_buf, config->cell_id_cmds_rlen);
		DISP_INFO("[%s] cell_id = %s\n", display->panel->panel_info.name, buf);
	} else {
		DISP_ERROR("[%s] failed to read panel cell id, rc = %d\n", display->panel->panel_info.name, rc);
		return -EINVAL;
	}

	cmd_sets = &config->after_tx_cmd;
	if (cmd_sets->num_cmds != 0) {
		rc = mi_dsi_display_cmd_write(display, cmd_sets);
		if (rc) {
			DISP_ERROR("[%s] send cell id post cmd failed!", display->panel->panel_info.name);
			return rc;
		}
	}

	return rc;
}

ssize_t mi_dsi_display_read_cell_id(void *display,
			char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct drm_panel_cell_id_config *config;
	struct dsi_panel *panel;
	int ret = 0;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	config = &(dsi_display->panel->mi_panel.cell_id_config);
	panel = dsi_display->panel;

	if (strlen(config->cell_id) < 32 && config->cell_id && strstr(config->cell_id, "00000000") == NULL) {
		strcpy(config->cell_id_info_buffer, config->cell_id);
		config->cell_id_info_buffer[strlen(config->cell_id)] = '\0';
		DISP_INFO("display %d: cell_id form uefi is: %s\n", dsi_display->display_type, config->cell_id);
		ret = snprintf(buf, size, "%s\n", config->cell_id_info_buffer);
		return ret;
	}

	if (!strlen(config->cell_id_info_buffer) || strstr(config->cell_id_info_buffer, "00000000") != NULL) {
		if (mi_get_panel_id_by_dsi_panel(panel) == O81A_PANEL_PA) {
			DISP_INFO("failed to get cell_id from uefi, default cell_ id is %s\n", config->cell_id_info_buffer);
		} else {
			mi_dsi_acquire_wakelock(dsi_display->panel);
			mi_dsi_display_read_ddic_cell_id(dsi_display, config->cell_id_info_buffer, size);
			mi_dsi_release_wakelock(dsi_display->panel);
		}
	}
	ret = snprintf(buf, size, "%s\n", config->cell_id_info_buffer);
	DISP_INFO("display %d: cell_id: %s\n", dsi_display->display_type, config->cell_id_info_buffer);

	return ret;
}

int mi_dsi_display_set_disp_count(void *display, char *buf, size_t count)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return -EOPNOTSUPP;
}

int mi_dsi_display_get_disp_count(void *display, char *buf, size_t size)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	return -EOPNOTSUPP;
}

int mi_dsi_display_esd_irq_ctrl(struct dsi_display *display,
			bool enable)
{
	int ret = 0;

	if (!display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(display);

	ret = mi_dsi_panel_esd_irq_ctrl(display->panel, enable);
	if (ret)
		DISP_ERROR("[%s] failed to set esd irq, rc=%d\n",
				display->panel->panel_info.name, ret);

	dsi_display_unlock(display);

	return ret;
}

void mi_dsi_display_wakeup_pending_doze_work(struct dsi_display *display)
{
	int disp_id = 0;
	struct disp_display *dd_ptr;
	struct disp_feature *df = mi_get_disp_feature();

	if (!display) {
		DISP_ERROR("Invalid display ptr\n");
		return;
	}

	disp_id = display->display_type;
	dd_ptr = &df->d_display[disp_id];
	DISP_DEBUG("display %d pending_doze_cnt = %d\n",
			display->display_type, atomic_read(&dd_ptr->pending_doze_cnt));
	if (atomic_read(&dd_ptr->pending_doze_cnt)) {
		DISP_INFO("display %d wake up pending doze work, pending_doze_cnt = %d\n",
			display->display_type, atomic_read(&dd_ptr->pending_doze_cnt));
		wake_up_interruptible_all(&dd_ptr->pending_wq);
	}
}

int mi_dsi_display_cmd_read_locked(struct dsi_display *display,
			      struct dsi_cmd_desc cmd_desc, u8 *rx_buf, u32 rx_len)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_cmd_set cmd_set = {0};
	int i = 0, ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	cmd_set.cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set.type = DSI_CMD_SET_COMMON;
	cmd_set.num_infos = 0;
	cmd_set.num_cmds = 1;
	cmd_set.port_index = DSI_PORT_MAX;
	cmd_set.cmds = &cmd_desc;
	cmd_set.payload_size = 1;

	cmd_desc.msg.type = 0x06;
	cmd_desc.msg.channel = 0;
	cmd_desc.msg.flags |= MIPI_DSI_MSG_UNICAST_COMMAND;
	cmd_desc.msg.rx_len = rx_len;
	cmd_desc.msg.rx_buf = rx_buf;
	mi_dsi_acquire_wakelock(dsi_display->panel);
	ret = dsi_cmd_set_send(dsi_display, cmd_set.type, &cmd_set, USE_CPU);
	mi_dsi_release_wakelock(dsi_display->panel);
	for (i = 0; i < cmd_desc.msg.rx_len; i++)
		DISP_DEBUG("read reg 0x%x: 0x%x\n",
			((u8 *)cmd_desc.msg.tx_buf)[0], ((u8 *)cmd_desc.msg.rx_buf)[i]);
	return ret;
}

int mi_dsi_display_cmd_read(struct dsi_display *display,
			      struct dsi_cmd_desc cmd, u8 *rx_buf, u32 rx_len)
{
	int rc = 0;

	if (!display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(display);
	rc = mi_dsi_display_cmd_read_locked(display, cmd, rx_buf, rx_len);
	dsi_display_unlock(display);
	return rc;
}

int mi_dsi_display_cmd_write_locked(struct dsi_display *display, struct dsi_cmd_set *cmd_sets)
{
	int rc = 0;

	dsi_panel_lock(display->panel);
	rc = mi_dsi_panel_write_cmd_set(display->panel, cmd_sets);
	if (rc)
		DISP_ERROR("[%s] failed to send cmds, rc=%d\n", display->panel->mi_panel.type, rc);

	dsi_panel_unlock(display->panel);

	return rc;
}

int mi_dsi_display_cmd_write(struct dsi_display *display, struct dsi_cmd_set *cmd_sets)
{
	int rc = 0;

	if (!display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	dsi_display_lock(display);
	rc = mi_dsi_display_cmd_write_locked(display, cmd_sets);
	dsi_display_unlock(display);

	return rc;
}

int mi_dsi_display_check_flatmode_status(void *display, bool *status)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int rc = 0;

	if (!display || !status) {
		DISP_ERROR("Invalid display/status ptr\n");
		return -EINVAL;
	}

	*status = false;

	mi_dsi_acquire_wakelock(dsi_display->panel);
	rc = mi_dsi_panel_flatmode_validate_status(dsi_display, status);
	mi_dsi_release_wakelock(dsi_display->panel);

	return rc;
}

bool mi_dsi_display_ramdump_support(void)
{
	/* when debug policy is 0x0 or 0x20, full dump not supported */
	if (strcmp(display_debug_policy, "0x0") != 0 && strcmp(display_debug_policy, "0x20") != 0)
		return true;
	return false;
}

static void mi_display_pm_suspend_delayed_work_handler(struct kthread_work *k_work)
{
	struct kthread_delayed_work *kdelayed_work =
			container_of(k_work, struct kthread_delayed_work, work);
	struct disp_delayed_work *delayed_work =
			container_of(kdelayed_work, struct disp_delayed_work, delayed_work);
	struct dsi_panel *dsi_panel = (struct dsi_panel *)(delayed_work->data);
	struct mi_dsi_panel_cfg *mi_cfg = &dsi_panel->mi_panel.mi_cfg;
	int pmic_pwrkey_status = mi_cfg->pmic_pwrkey_status;
	int rc = 0;

	mi_dsi_acquire_wakelock(dsi_panel);

	if (dsi_panel->initialized && pmic_pwrkey_status == XR_POWERKEY_PRESS_HOLD_6S) {
		dsi_esd_ctrl(dsi_panel->display, false);
		mi_cfg->disable_report_panel_dead = true;
	}

	dsi_panel_lock(dsi_panel);
	if (dsi_panel->initialized && pmic_pwrkey_status == XR_POWERKEY_PRESS_HOLD_6S) {
		rc = dsi_cmd_set_send(dsi_panel->display, DSI_CMD_SET_OFF, NULL, USE_CPU);
		if (rc < 0) {
			DISP_ERROR("failed to send DSI_CMD_SET_OFF\n");
		} else {
			DISP_INFO("panel send DSI_CMD_SET_OFF\n");
			dsi_panel->initialized = false;
			mi_cfg->panel_state = PANEL_STATE_OFF;
		}
	} else {
		DISP_INFO("panel does not need to be off in advance\n");
		dsi_panel_unlock(dsi_panel);
		mi_dsi_release_wakelock(dsi_panel);
		kfree(delayed_work);
		return;
	}
	dsi_panel_unlock(dsi_panel);

	dsi_panel_power_force_off(dsi_panel->display->connector);
	DISP_INFO("panel power off after DSI_CMD_SET_OFF\n");

	mi_dsi_release_wakelock(dsi_panel);

	kfree(delayed_work);
}

int mi_display_pm_suspend_delayed_work(struct dsi_display *display)
{
	int disp_id = 0;
	int reboot_time;
	int delay_ms;
	struct disp_feature *df = mi_get_disp_feature();
	struct dsi_panel *panel = display->panel;
	struct disp_display *dd_ptr;
	struct disp_delayed_work *suspend_delayed_work;

	if (!panel) {
		DISP_ERROR("invalid params\n");
		return -EINVAL;
	}

	suspend_delayed_work = kzalloc(sizeof(*suspend_delayed_work), GFP_KERNEL);
	if (!suspend_delayed_work) {
		DISP_ERROR("failed to allocate delayed_work buffer\n");
		return -ENOMEM;
	}

	disp_id = mi_get_disp_id(panel->mi_panel.type);
	dd_ptr = &df->d_display[disp_id];

	kthread_init_delayed_work(&suspend_delayed_work->delayed_work,
			mi_display_pm_suspend_delayed_work_handler);
	suspend_delayed_work->dd_ptr = dd_ptr;
	suspend_delayed_work->wq = &dd_ptr->pending_wq;
	suspend_delayed_work->data = panel;

	reboot_time = panel->mi_panel.mi_cfg.pmic_pwrkey_longpress_reboot_time;
	// send panel off command and power off may cost sometime, especially dual display.
	// Make sure panel been off before cold boot, so take 1400ms in advance.
	delay_ms = reboot_time * 1000 - 1400;
	DISP_INFO("delay_ms=%d\n", delay_ms);

	return kthread_queue_delayed_work(dd_ptr->worker,
					  &suspend_delayed_work->delayed_work,
					  msecs_to_jiffies(delay_ms));
}

int mi_display_powerkey_callback(int status)
{
	struct dsi_display *dsi_display = mi_get_primary_dsi_display();
	struct dsi_panel *panel;
	struct mi_dsi_panel_cfg *mi_cfg;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("invalid dsi_display or dsi_panel ptr\n");
		return -EINVAL;
	}

	panel = dsi_display->panel;
	mi_cfg = &panel->mi_panel.mi_cfg;
	mi_cfg->pmic_pwrkey_status = status;

	if (status == XR_POWERKEY_PRESS_HOLD_6S)
		return mi_display_pm_suspend_delayed_work(dsi_display);

	return 0;
}

static void mi_display_disable_report_panel_dead_work_handler(struct work_struct *work)
{
	struct mi_dsi_panel_cfg *mi_cfg = container_of(to_delayed_work(work),
			struct mi_dsi_panel_cfg, disable_report_panel_dead_work);

	mi_cfg->disable_report_panel_dead = false;
	DISP_INFO("reset disable_report_panel_dead after pwrkey timeout\n");
}

static int mi_display_pmic_key_notifier_call(struct notifier_block *nb,
					     unsigned long val, void *v)
{
	struct mi_dsi_panel_cfg *mi_cfg =
		container_of(nb, struct mi_dsi_panel_cfg, pmic_key_nb);
	struct dsi_panel *panel = mi_cfg->dsi_panel;
	struct xr_pmic_key_notifier_data *notifier_data = (struct xr_pmic_key_notifier_data *)v;
	struct dsi_display *dsi_display;

	if (val != XR_POWERKEY_PRESS_HOLD_6S && val != XR_POWERKEY_RELEASE)
		return NOTIFY_OK;

	if (!panel || !panel->host) {
		DISP_ERROR("invalid dsi_panel ptr\n");
		return NOTIFY_OK;
	}

	mi_cfg->pmic_pwrkey_status = val;
	if (val == XR_POWERKEY_RELEASE) {
		if (mi_cfg->disable_report_panel_dead && !panel->initialized) {
			mi_cfg->disable_report_panel_dead = false;
			dsi_display = container_of(panel->host,
					struct dsi_display, host);
			DISP_INFO("XR_POWERKEY_RELEASE, trigger recovery\n");
			dsi_panel_dead_notify(dsi_display);
		} else {
			DISP_INFO("XR_POWERKEY_RELEASE get\n");
		}
		return NOTIFY_OK;
	}

	dsi_display = container_of(panel->host, struct dsi_display, host);

	if (notifier_data) {
		DISP_INFO("pwrkey longpress reset secs=%d\n",
				notifier_data->pwrkey_longpress_reset_secs);
		if (notifier_data->pwrkey_longpress_reset_secs > 6)
			mi_cfg->pmic_pwrkey_longpress_reboot_time = notifier_data->pwrkey_longpress_reset_secs - 6;
	}

	if (mi_cfg->pmic_pwrkey_longpress_reboot_time > 0)
		/* Add 1s buffer to cover PMIC reset timing jitter and pending DPU recovery events. */
		mod_delayed_work(system_wq, &mi_cfg->disable_report_panel_dead_work,
				msecs_to_jiffies(mi_cfg->pmic_pwrkey_longpress_reboot_time * 1000 + 1000));

	mi_display_pm_suspend_delayed_work(dsi_display);

	return NOTIFY_OK;
}

int mi_display_powerkey_notifier_init(struct dsi_panel *panel)
{
	struct mi_dsi_panel_cfg *mi_cfg;

	if (!panel) {
		DISP_ERROR("invalid dsi_panel ptr\n");
		return -EINVAL;
	}

	mi_cfg = &panel->mi_panel.mi_cfg;
	INIT_DELAYED_WORK(&mi_cfg->disable_report_panel_dead_work,
			mi_display_disable_report_panel_dead_work_handler);
	mi_cfg->pmic_key_nb.notifier_call = mi_display_pmic_key_notifier_call;

	return xr_pmic_key_register_notifier(&mi_cfg->pmic_key_nb);
}

void mi_display_powerkey_notifier_deinit(struct dsi_panel *panel)
{
	struct mi_dsi_panel_cfg *mi_cfg;

	if (!panel)
		return;

	mi_cfg = &panel->mi_panel.mi_cfg;
	xr_pmic_key_unregister_notifier(&mi_cfg->pmic_key_nb);
	cancel_delayed_work_sync(&mi_cfg->disable_report_panel_dead_work);
}

int mi_dsi_display_set_count_info(void *display,
			struct disp_count_info *count_info)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	int ret = 0;

	if (!dsi_display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}

	ret = mi_dsi_panel_set_count_info(dsi_display->panel, count_info);

	return ret;
}

u32 mi_get_display_power_mode(struct dsi_display *display)
{
	struct dsi_connector *dsi_connector;

	if (!display) {
		DISP_ERROR("Invalid display ptr\n");
		return -EINVAL;
	}
	dsi_connector = to_dsi_connector(display->connector);
	if (!dsi_connector) {
		DISP_ERROR("invalid parameters, %pK\n", dsi_connector);
		return -EINVAL;
	}
	return dsi_connector->current_power_mode;
}

int mi_dsi_display_backlight_set_locked(struct dsi_display *display,
		u32 backlight_level, u8 bl_transfer_type)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;
	struct dsi_panel *panel;
	struct mi_dsi_panel_cfg *mi_cfg;
	int rc = 0;

	if (dsi_display == NULL || dsi_display->panel == NULL)
		return -EINVAL;

	panel = dsi_display->panel;
	mi_cfg = &panel->mi_panel.mi_cfg;

	if (mi_cfg->hwc_set_doze_brightness) {
		if (backlight_level == 0) {
			DISP_WARN("[%s] not allow set backlight zero in DOZE", panel->panel_info.name);
			goto exit;
		}
		if (mi_cfg->fp_unlock_value != FINGERPRINT_UNLOCK_SUCCESS)
			mi_dsi_panel_update_last_bl_level(panel, backlight_level);
		rc = mi_dsi_panel_set_doze_brightness_lock(panel,
					backlight_level > 150 ? DOZE_BRIGHTNESS_HBM : DOZE_BRIGHTNESS_LBM,
					bl_transfer_type);
		if (rc)
			DISP_ERROR("failed to set doze brightness\n");
		goto exit;
	}
exit:
	return rc;
}

int mi_dsi_display_cmd_set_send_locked(struct dsi_display *display,
		enum dsi_cmd_set_type type, struct dsi_cmd_set *cmd_set,
		u8 transfer_type)
{
	struct dsi_display *dsi_display = (struct dsi_display *)display;

	if (!dsi_display || !dsi_display->panel) {
		DISP_ERROR("invalid dsi_display or dsi_panel ptr\n");
		return -EINVAL;
	}

	return dsi_cmd_set_send(dsi_display, type, cmd_set, transfer_type);
}
