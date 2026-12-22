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


int dsi_tmg_ops_init(struct dsi_tmg_hw *tmg)
{
	tmg->ops.init = dsi_hw_tmg_init;
	tmg->ops.enable = dsi_hw_tmg_enable;
	tmg->ops.disable = dsi_hw_tmg_disable;
	tmg->ops.ulps_enter = dsi_hw_tmg_ulps_entry;
	tmg->ops.ulps_exit = dsi_hw_tmg_ulps_exit;
	tmg->ops.partial_update = dsi_hw_tmg_partial_update;
	tmg->ops.frame_update = dsi_hw_tmg_frame_update;
	tmg->ops.timestamp_get = dsi_hw_tmg_timestamp_get;
	tmg->ops.dyn_freq_update = dsi_hw_tmg_dyn_freq_update;
	tmg->ops.doze_enable = dsi_hw_tmg_doze_enable;
	tmg->ops.status_dump = dsi_hw_tmg_status_dump;
	tmg->ops.debugv_status = dsi_hw_tmg_debug_v_status_error;
	tmg->ops.obuf_status_dump = dsi_hw_obuf_status_dump;
	tmg->ops.at_once_update = dsi_hw_tmg_at_once_update;
	tmg->ops.deep_lp11_en = dsi_hw_tmg_deep_lp11_en;
	tmg->ops.suspend_set = dsi_hw_tmg_suspend_set;
	tmg->ops.ipi_hsync_set = dsi_hw_tmg_ipi_hsync_set;
	tmg->ops.ipi_hsync_get = dsi_hw_tmg_ipi_hsync_get;
	tmg->ops.tmg_crc_enable = dsi_hw_tmg_crc_enable;
	tmg->ops.tmg_crc_get = dsi_hw_tmg_crc_get;
	tmg->ops.te_det_sel_force_update = dsi_hw_tmg_te_det_sel_force_update;
	return 0;
}
