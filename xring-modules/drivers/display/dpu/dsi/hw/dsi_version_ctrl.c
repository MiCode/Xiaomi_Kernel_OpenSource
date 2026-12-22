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

#include "dsi_version_ctrl.h"
#include "dsi_ctrl_hw.h"
#include "dsi_phy_hw.h"
#include "dpu_log.h"

/**
 * dsi_ctrl_hw_2_0_ops_init() - init dsi controller hw callback func
 */
static void dsi_ctrl_hw_2_0_ops_init(struct dsi_ctrl_hw *ctrl)
{
	ctrl->ops.deinit = dsi_hw_ctrl_deinit;
	ctrl->ops.ulps_enter = dsi_hw_ctrl_ulps_enter;
	ctrl->ops.ulps_exit = dsi_hw_ctrl_ulps_exit;
	ctrl->ops.enable = dsi_hw_ctrl_enable;
	ctrl->ops.disable = dsi_hw_ctrl_disable;
	ctrl->ops.reset = dsi_hw_ctrl_reset;
	ctrl->ops.phy_init = dsi_hw_ctrl_init_phy;
	ctrl->ops.send_pkt = dsi_hw_ctrl_send_pkt;
	ctrl->ops.send_pkt_cmdlist = dsi_hw_ctrl_send_pkt_by_cmdlist;
	ctrl->ops.read_pkt = dsi_hw_ctrl_read_pkt;
	ctrl->ops.hw_init = dsi_hw_init;
	ctrl->ops.wait_ready = dsi_hw_wait_ready;
	ctrl->ops.mipi_freq_update = dsi_hw_ctrl_mipi_freq_update;
	ctrl->ops.dsi_mode_ctrl = dsi_hw_ctrl_dsi_mode_ctrl;
	ctrl->ops.dsi_mode_set = dsi_hw_ctrl_dsi_mode_set;
	ctrl->ops.dsi_mode_wait = dsi_hw_ctrl_dsi_mode_wait;
	ctrl->ops.dsi_mode_check = dsi_hw_ctrl_dsi_mode_check;
	ctrl->ops.dsi_debug = dsi_hw_debug;
	ctrl->ops.cri_is_busy = dsi_hw_ctrl_cri_is_busy;
	ctrl->ops.cri_tx_ctrl = dsi_hw_ctrl_tx_ctrl;
	ctrl->ops.read_pkt_pre_tx = dsi_hw_ctrl_read_pkt_pre_tx;
}

static void dsi_ctrl_hw_2_1_ops_init(struct dsi_ctrl_hw *ctrl)
{
	ctrl->ops.deinit = dsi_hw_ctrl_deinit;
	ctrl->ops.ulps_enter = dsi_hw_ctrl_ulps_enter;
	ctrl->ops.ulps_exit = dsi_hw_ctrl_ulps_exit;
	ctrl->ops.enable = dsi_hw_ctrl_enable;
	ctrl->ops.disable = dsi_hw_ctrl_disable;
	ctrl->ops.reset = dsi_hw_ctrl_reset;
	ctrl->ops.phy_init = dsi_hw_ctrl_init_phy;
	ctrl->ops.send_pkt = dsi_hw_ctrl_send_pkt;
	ctrl->ops.send_pkt_cmdlist = dsi_hw_ctrl_send_pkt_by_cmdlist;
	ctrl->ops.read_pkt = dsi_hw_ctrl_read_pkt;
	ctrl->ops.hw_init = dsi_hw_init;
	ctrl->ops.wait_ready = dsi_hw_wait_ready;
	ctrl->ops.mipi_freq_update = dsi_hw_ctrl_mipi_freq_update;
	ctrl->ops.dsi_mode_ctrl = dsi_hw_ctrl_dsi_mode_ctrl;
	ctrl->ops.dsi_mode_set = dsi_hw_ctrl_dsi_mode_set;
	ctrl->ops.dsi_mode_wait = dsi_hw_ctrl_dsi_mode_wait;
	ctrl->ops.dsi_mode_check = dsi_hw_ctrl_dsi_mode_check;
	ctrl->ops.dsi_debug = dsi_hw_debug;
	ctrl->ops.cri_is_busy = dsi_hw_ctrl_cri_is_busy;
	ctrl->ops.cri_tx_ctrl = dsi_hw_ctrl_tx_ctrl;
	ctrl->ops.read_pkt_pre_tx = dsi_hw_ctrl_read_pkt_pre_tx;
	ctrl->ops.deep_lp11_ctrl = dsi_hw_ctrl_deep_lp11_ctrl;
	ctrl->ops.deep_lp11_status = dsi_hw_ctrl_deep_lp11_status;
	ctrl->ops.status_dump = dsi_hw_status_dump;
}

/**
 * dsi_phy_hw_1_2_ops_init() - init dsi phy hw callback func
 */
static void dsi_phy_hw_1_2_ops_init(struct dsi_phy_hw *phy,
		enum dsi_phy_version version)
{
	switch (version) {
	case DSI_PHY_VERSION_1_2:
		/* TODO: add phy hw ops */
		phy->ops.deinit = dsi_hw_phy_deinit;
		phy->ops.wait_ready = dsi_hw_phy_wait_ready;
		DSI_DEBUG("regist v1.2 ops success\n");
		break;
	default:
		break;
	}
}

int dsi_ctrl_version_ctrl(struct dsi_ctrl_hw *ctrl)
{
	enum dsi_ctrl_version version = ctrl->version;

	switch (version) {
	case DSI_CTRL_VERSION_2_0:
		dsi_ctrl_hw_2_0_ops_init(ctrl);
		break;
	case DSI_CTRL_VERSION_2_1:
		dsi_ctrl_hw_2_1_ops_init(ctrl);
		break;
	default:
		DSI_ERROR("unsupported controller version: %d\n", version);
		return -EOPNOTSUPP;
	}

	return 0;
}

int dsi_phy_version_ctrl(struct dsi_phy_hw *phy)
{
	enum dsi_phy_version version = phy->version;

	switch (version) {
	case DSI_PHY_VERSION_1_2:
		dsi_phy_hw_1_2_ops_init(phy, version);
		break;
	default:
		DSI_ERROR("unsupported phy version: %d\n", version);
		return -EOPNOTSUPP;
	}

	return 0;
}

int dsi_tmg_version_ctrl(struct dsi_tmg_hw *tmg)
{
	return dsi_tmg_ops_init(tmg);
}
