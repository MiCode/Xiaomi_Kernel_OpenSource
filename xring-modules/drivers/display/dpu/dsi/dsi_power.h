/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DSI_POWER_H_
#define _DSI_POWER_H_

#include <linux/clk.h>

#include "dsi_encoder.h"
#include "dsi_display.h"
#include "dpu_hw_power_ops.h"

enum {
	DSI0 = 0,
	DSI1 = 1,
};

struct dsi_power_mgr {
	u32 count;
	u32 cur_powered_num;
	struct mutex lock;
	struct clk *clk_dsi_sys;
	struct clk **clk_dpu_pll;
	struct dsi_display *display[DSI_DISPLAY_MAX];
	struct dsi_power_platform_ops *platform_ops;
};

struct dsi_power_platform_ops {
	int (*init)(struct dsi_display *display, struct dsi_power_mgr *mgr);
	void (*deinit)(struct dsi_power_mgr *mgr);
	void (*ipi_clk_enable)(struct dsi_power_mgr *mgr, struct dsi_display_info *dsi_info);
	void (*ipi_clk_disable)(struct dsi_power_mgr *mgr, struct dsi_display_info *dsi_info);
	unsigned long (*get_dsi_sys_clk_rate)(void);
};

int dsi_power_platform_ops_init(struct dsi_power_mgr *mgr);
void dsi_power_platform_ops_deinit(struct dsi_power_mgr *mgr);

int dsi_ipi_clk_mode_get(u32 dsi_id, u8 pll_sel, bool is_dual_port);

/**
 * dsi_display_cmd_power_prepare - try to power on dsi and dpu
 * @connector: the drm connector pointer for power control
 */
void dsi_display_cmd_power_prepare(struct drm_connector *connector);

/**
 * dsi_display_cmd_power_unprepare - try to power off dsi and dpu
 * @connector: the drm connector pointer for power control
 */
void dsi_display_cmd_power_unprepare(struct drm_connector *connector);

/**
 * dsi_power_get - power on dsi
 * @connector: the drm connector pointer for power control
 */
void dsi_power_get(struct drm_connector *connector);

/**
 * dsi_power_prepare_put - prepare dsi before do power put operation
 * @connector: the drm connector pointer for power control
 */
void dsi_power_prepare_put(struct drm_connector *connector);

/**
 * dsi_power_put - power off dsi
 * @connector: the drm connector pointer for power control
 */
bool dsi_power_put(struct drm_connector *connector);

/**
 * is_dsi_powered_on - whether the dsi&ddic is powered on
 * @connector: the drm connector pointer for power check
 *
 * Return: true on powered on, false on powered off
 */
bool is_dsi_powered_on(struct drm_connector *connector);

struct dsi_power_mgr *get_dsi_power_mgr(void);
/**
 * dsi_power_mgr_init - init dsi power mgr
 * @display: the phandle of dsi display
 *
 * Returns: 0: success, other values failure
 */
int dsi_power_mgr_init(struct dsi_display *display);

/**
 * dsi_power_mgr_deinit - deinit dsi power mgr
 */
void dsi_power_mgr_deinit(void);

#endif
