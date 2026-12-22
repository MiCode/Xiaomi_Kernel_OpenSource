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

#ifndef _MIPI_DSI_HW_H_
#define _MIPI_DSI_HW_H_

#include "dpu_conn_mgr.h"

/**
 * get_dsi_ctrl_hw - Get the dsi ctrl hw object
 *
 * @connector: connector object
 * @hw: dsi ctrl hw blk used in lowlevel
 */
void get_dsi_ctrl_hw(struct connector *connector, struct dsi_ctrl_hw_blk *hw);

/**
 * get_mipi_hw_res - Get the mipi resource
 *
 * @connector: connector object
 */
void get_mipi_hw_res(struct connector *connector);

/**
 * dsi_ctrl_need_auto_cal - Return if dsi needs auto cal
 *
 * @ctrl_mode: video mode or command mode
 */
bool dsi_ctrl_need_auto_cal(enum dsi_ctrl_mode ctrl_mode);

#endif