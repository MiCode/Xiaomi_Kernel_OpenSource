// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <drm/drm_mipi_dsi.h>

#include "dsi_display.h"
#include "dsi_host.h"
#include "dpu_idle_helper.h"
#include "dpu_hw_ulps.h"


#define to_dsi_display(x) container_of((x), struct dsi_display, host)


static int dsi_host_attach(struct mipi_dsi_host *host,
			   struct mipi_dsi_device *dsi)
{
	return 0;
}

static int dsi_host_detach(struct mipi_dsi_host *host,
		struct mipi_dsi_device *dsi)
{
	return 0;
}


static ssize_t dsi_host_transfer_msg(struct mipi_dsi_host *host,
		const struct mipi_dsi_msg *msg)
{
	struct dsi_cmd_set cmd_set = {0};
	struct dsi_cmd_desc cmd_desc = {0};
	struct dsi_display *display;
	int ret = 0;

	if (!host || !msg) {
		DSI_ERROR("get invalid params\n");
		return -EINVAL;
	}

	cmd_set.cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set.type = DSI_CMD_SET_COMMON;
	cmd_set.num_infos = 0;
	cmd_set.num_cmds = 1;
	cmd_set.port_index = DSI_PORT_MAX;
	cmd_set.cmds = &cmd_desc;
	cmd_set.payload_size = 1;

	memcpy(&cmd_desc.msg, msg, sizeof(*msg));
	cmd_desc.post_wait_us = 0;

	display = to_dsi_display(host);
	ret = dsi_cmd_set_send(display, DSI_CMD_SET_COMMON, &cmd_set, USE_CPU);
	if (ret)
		DSI_ERROR("failed to transfer cmd, ret = %d\n", ret);

	return ret;
}

static struct mipi_dsi_host_ops dsi_host_ops = {
	.attach = dsi_host_attach,
	.detach = dsi_host_detach,
	.transfer = dsi_host_transfer_msg,
};

int dsi_host_init(struct mipi_dsi_host *host, struct device *dev)
{
	host->dev = dev;
	host->ops = &dsi_host_ops;

	return mipi_dsi_host_register(host);
}

void dsi_host_deinit(struct mipi_dsi_host *host)
{

	mipi_dsi_host_unregister(host);

	host->dev = NULL;
	host->ops = NULL;
}

