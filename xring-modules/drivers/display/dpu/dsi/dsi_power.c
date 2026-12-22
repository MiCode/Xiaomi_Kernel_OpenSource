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

#include <linux/slab.h>
#include <linux/backlight.h>
#include <drm/drm_connector.h>

#include <soc/xring/trace_hook_set.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>

#include "dsi_power.h"
#include "dpu_cont_display.h"
#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_sensorhub.h"

#define XRING_CLK_DSI_SYS_DEFAULT  (208900000UL)

static struct dsi_power_mgr *g_dsi_power_mgr;

struct dsi_power_mgr *get_dsi_power_mgr(void)
{
	return g_dsi_power_mgr;
}

static void set_clk_dsi_sys_rate(struct clk *clk_dsi_sys)
{
	unsigned long clk_rate = 0;
	int ret;
	unsigned long dsi_sys_clk_rate;

	if (g_dsi_power_mgr->platform_ops->get_dsi_sys_clk_rate)
		dsi_sys_clk_rate = g_dsi_power_mgr->platform_ops->get_dsi_sys_clk_rate();
	else {
		DSI_ERROR("get_dsi_sys_clk_rate is null\n");
		dsi_sys_clk_rate = XRING_CLK_DSI_SYS_DEFAULT;
	}

	DSI_DEBUG("clk info: name: %s, rate: %lu\n",
			"clk_dsi_sys", dsi_sys_clk_rate);

	ret = clk_set_rate(clk_dsi_sys, dsi_sys_clk_rate);
	if (ret < 0) {
		DSI_ERROR("failed to set clk_dsi_sys to %lu, err:%d\n",
				dsi_sys_clk_rate, ret);
		return;
	}

	clk_rate = clk_get_rate(clk_dsi_sys);
	DSI_DEBUG("get clk_dsi_sys rate: %lu\n", clk_rate);
}

static void dsi_power_down(void)
{
	set_sr_keypoint(SR_KEYPOINT_DPU_OFF);

	clk_disable_unprepare(g_dsi_power_mgr->clk_dsi_sys);

	dsi_hw_power_down();
}

int dsi_ipi_clk_mode_get(u32 dsi_id, u8 pll_sel, bool is_dual_port)
{
	enum dsi_ipi_clk_mode mode;

	if (pll_sel == DSI_PIXEL_CLOCK_DPU_PLL) {
		DSI_DEBUG("use dsi backup ipi_clk mode %d\n", pll_sel);
		if (is_dual_port)
			mode = DSI_IPI_BACKUP_DUAL_PORT;
		else
			mode = (dsi_id == 0) ? DSI_IPI_BACKUP_PORT0 : DSI_IPI_BACKUP_PORT1;
	} else {
		if (is_dual_port)
			mode = DSI_IPI_MAIN_DUAL_PORT;
		else
			mode = (dsi_id == 0) ? DSI_IPI_MAIN_PORT0 : DSI_IPI_MAIN_PORT1;
	}

	return mode;
}

static void dsi_ipi_clk_down(struct dsi_connector *dsi_connector)
{
	struct dsi_display_info *dsi_info;

	dsi_info = &dsi_connector->display->display_info;

	if (g_dsi_power_mgr->platform_ops->ipi_clk_disable)
		g_dsi_power_mgr->platform_ops->ipi_clk_disable(g_dsi_power_mgr, dsi_info);
}

static void dsi_ipi_clk_up(struct dsi_connector *dsi_connector)
{
	struct dsi_display_info *dsi_info;

	dsi_info = &dsi_connector->display->display_info;

	if (g_dsi_power_mgr->platform_ops->ipi_clk_enable)
		g_dsi_power_mgr->platform_ops->ipi_clk_enable(g_dsi_power_mgr, dsi_info);
}

static void dsi_power_up(void)
{
	int ret = 0;

	set_sr_keypoint(SR_KEYPOINT_DPU_ON);

	DSI_DEBUG("clk_prepare_enable clk_dsi_sys");
	ret = clk_prepare_enable(g_dsi_power_mgr->clk_dsi_sys);
	if (ret < 0) {
		DSI_ERROR("failed to enable clk_dsi_sys clk\n");
		return;
	}

	set_clk_dsi_sys_rate(g_dsi_power_mgr->clk_dsi_sys);

	dsi_hw_power_up();
}

void dsi_power_get(struct drm_connector *connector)
{
	struct dsi_power_mgr *power_mgr = g_dsi_power_mgr;
	struct dsi_connector *dsi_connector;

	if (!power_mgr || !connector) {
		DSI_ERROR("invalid parameters, %pK, %pK\n",
				power_mgr, connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);

	DSI_DEBUG("dsi power count is %d\n", power_mgr->count);

	mutex_lock(&power_mgr->lock);
	power_mgr->count++;
	if (power_mgr->count == 1) {
		dsi_poweron_status_safe_set();

		if (!is_cont_display_enabled()) {
			dsi_power_up();
			DSI_DEBUG("dsi power on\n");
		} else {
			DSI_INFO("cont enabled, skip dsi power up\n");
		}
	}

	dsi_connector->power_count++;
	if (dsi_connector->power_count == 1) {
		if (!is_cont_display_enabled()) {
			dsi_ipi_clk_up(dsi_connector);
			DSI_DEBUG("dsi%d ipi clk up\n",
				dsi_connector->display->display_info.dsi_id);
			dsi_display_ctrl_init(dsi_connector->display);
		} else {
			DSI_INFO("cont enabled, skip dsi ipi clk up\n");
		}
	}

	mutex_unlock(&power_mgr->lock);
}

void dsi_power_prepare_put(struct drm_connector *connector)
{
	struct dsi_power_mgr *power_mgr = g_dsi_power_mgr;
	struct dsi_connector *dsi_connector;
	int ret;

	if (!power_mgr || !connector) {
		DSI_ERROR("invalid parameters, %pK, %pK\n",
				power_mgr, connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);

	if (dsi_connector_is_cmd_mode(connector)) {
		ret = dsi_panel_disable(dsi_connector->display->panel);
		if (ret) {
			DSI_ERROR("failed to disable cmd panel\n");
			return;
		}
	}
}

bool dsi_power_put(struct drm_connector *connector)
{
	struct dsi_power_mgr *power_mgr = g_dsi_power_mgr;
	struct dsi_connector *dsi_connector;
	bool is_power_down = false;
	int ret;

	if (!power_mgr || !connector) {
		DSI_ERROR("invalid parameters, %pK, %pK\n",
				power_mgr, connector);
		return is_power_down;
	}

	if (WARN_ON(power_mgr->count == 0))
		return is_power_down;

	dsi_connector = to_dsi_connector(connector);

	DSI_DEBUG("dsi power count is %d\n", power_mgr->count);

	mutex_lock(&power_mgr->lock);
	dsi_connector->power_count--;
	if (dsi_connector->power_count == 0) {
		/* cmd mode enter ulps for aod */
		if (dsi_connector_is_cmd_mode(connector)) {
			ret = dsi_display_ulps_ctrl(dsi_connector->display, ENTER_ULPS, USE_CPU, 0);
			if (ret)
				DSI_INFO("ulps error when dsi power off, ret:%d\n", ret);
		}
		dsi_display_ctrl_deinit(dsi_connector->display);
		dsi_ipi_clk_down(dsi_connector);
		DSI_DEBUG("dsi%d ipi clk down\n",
			dsi_connector->display->display_info.dsi_id);
	}
	power_mgr->count--;
	if (power_mgr->count == 0) {
		dsi_power_down();
		DSI_DEBUG("dsi power off\n");
		is_power_down = true;

		dsi_poweroff_status_safe_set();
	}

	mutex_unlock(&power_mgr->lock);
	return is_power_down;
}

bool is_dsi_powered_on(struct drm_connector *connector)
{
	struct dsi_power_mgr *power_mgr = g_dsi_power_mgr;
	struct dsi_connector *dsi_connector;

	if (!power_mgr || !connector) {
		DSI_ERROR("invalid parameters\n");
		WARN_ON(1);
		return false;
	}

	dsi_connector = to_dsi_connector(connector);

	if (power_mgr->count > 0 && dsi_connector->power_count > 0)
		return true;
	else
		return false;
}

int dsi_power_mgr_init(struct dsi_display *display)
{
	struct dsi_power_mgr *dsi_power_mgr;
	int ret = 0;

	if (g_dsi_power_mgr) {
		if (!g_dsi_power_mgr->display[display->display_type])
			g_dsi_power_mgr->display[display->display_type] = display;
		DSI_INFO("dsi power mgr has already init\n");
		return 0;
	}

	if (!display) {
		DSI_ERROR("failed to init dsi power mgr\n");
		return -EINVAL;
	}

	dsi_power_mgr = kzalloc(sizeof(struct dsi_power_mgr), GFP_KERNEL);
	if (!dsi_power_mgr) {
		DSI_ERROR("dsi_power_mgr alloc failed!\n");
		return -ENOMEM;
	}

	dsi_power_mgr->count = 0;
	mutex_init(&dsi_power_mgr->lock);

	dsi_power_platform_ops_init(dsi_power_mgr);
	if (!dsi_power_mgr->platform_ops) {
		DSI_ERROR("failed to init dsi power mgr\n");
		ret = -EINVAL;
		goto error;
	}

	dsi_power_mgr->clk_dsi_sys =
			devm_clk_get(&display->pdev->dev, "clk_dsi_sys");
	if (IS_ERR(dsi_power_mgr->clk_dsi_sys)) {
		DSI_ERROR("failed to get clk_dsi_sys clk\n");
		ret = -EINVAL;
		goto error;
	}

	if (is_cont_display_enabled()) {
		DSI_DEBUG("clk_prepare_enable clk_dsi_sys");
		ret = clk_prepare_enable(dsi_power_mgr->clk_dsi_sys);
		if (ret < 0) {
			DSI_ERROR("failed to enable clk_dsi_sys clk\n");
			goto error_release_clk_dsi_sys;
		}
	}

	if (dsi_power_mgr->platform_ops->init) {
		ret = dsi_power_mgr->platform_ops->init(display, dsi_power_mgr);
		if (ret) {
			DSI_ERROR("failed to init dsi power mgr\n");
			goto error_unprepare_clk_dsi_sys;
		}
	}

	if (!dsi_power_mgr->display[display->display_type])
		dsi_power_mgr->display[display->display_type] = display;
	g_dsi_power_mgr = dsi_power_mgr;

	return 0;

error_unprepare_clk_dsi_sys:
	clk_disable_unprepare(dsi_power_mgr->clk_dsi_sys);
error_release_clk_dsi_sys:
	devm_clk_put(&display->pdev->dev, dsi_power_mgr->clk_dsi_sys);
error:
	kfree(dsi_power_mgr);
	return ret;
}

void dsi_power_mgr_deinit(void)
{
	if (g_dsi_power_mgr) {
		if (g_dsi_power_mgr->platform_ops->deinit)
			g_dsi_power_mgr->platform_ops->deinit(g_dsi_power_mgr);

		mutex_destroy(&g_dsi_power_mgr->lock);

		kfree(g_dsi_power_mgr);

		g_dsi_power_mgr = NULL;
	}
}
