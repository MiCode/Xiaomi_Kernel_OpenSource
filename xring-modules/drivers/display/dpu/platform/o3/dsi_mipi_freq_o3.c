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

#include <linux/types.h>
#include <linux/debugfs.h>

#include "dpu_log.h"
#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_drv.h"
#include "dpu_kms.h"
#include "dpu_hw_scene_ctl.h"
#include "dsi_mipi_freq.h"

#define DSI_MIPI_FREQ_O3_SUPPORT    1

void dsi_mipi_freq_ops_init(struct dsi_mipi_freq_ops *ops);

static int dsi_mipi_freq_update_o3(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dsi_ctrl_cfg ctrl_cfg = {0};
	struct dsi_display_info *dsi_info;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dsi_connector *connector;
	struct dsi_display *display;
	struct dpu_kms *dpu_kms;
	struct dsi_ctrl *ctrl;
	struct dsi_tmg *tmg;
	int ret;
	int i;

	display = mipi_dyn_freq->display;

	/* change mipi rate cfg */
	ret = dsi_panel_lane_rate_update(display->panel,
			mipi_dyn_freq->request_freq_id);
	if (ret)
		goto end;

	/* disable ipi of dpu when dpu is not in idle */
	dsi_info = &display->display_info;
	if (mipi_dyn_freq->ipi_pll_type == DSI_PIXEL_CLOCK_DPU_PLL) {
		if (dsi_info->is_dual_port) {
			dpu_dsi_clk_ctrl(0, false);
			dpu_dsi_clk_ctrl(1, false);
		} else {
			dpu_dsi_clk_ctrl(dsi_info->dsi_id, false);
		}
	}

	/* update dsi timing and lane rate */
	dsi_display_ctrl_cfg_get(display, &ctrl_cfg);
	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = dsi_ctrl_mipi_freq_update(ctrl, &ctrl_cfg);
		if (ret) {
			DSI_ERROR("failed to update dsi ctrl-%d mipi freq\n", i);
			goto end;
		}
	}

	/* update tmg timing */
	if (mipi_dyn_freq->ipi_pll_type == DSI_PIXEL_CLOCK_DPU_PLL) {
		dsi_display_tmg_cfg_update(display, USE_CPU, false);
		display_for_each_active_port(i, display) {
			tmg = display->port[i].tmg;
			ret = dsi_tmg_dyn_freq_update(tmg, &display->tmg_cfg);
			if (ret) {
				DSI_ERROR("failed to update tmg-%d mipi freq\n", i);
				goto end;
			}
		}
	}

	/* enable ipi of dpu when dpu is not in idle */
	if (mipi_dyn_freq->ipi_pll_type == DSI_PIXEL_CLOCK_DPU_PLL) {
		if (dsi_info->is_dual_port) {
			dpu_dsi_clk_ctrl(0, true);
			dpu_dsi_clk_ctrl(1, true);
		} else {
			dpu_dsi_clk_ctrl(dsi_info->dsi_id, true);
		}
	}
end:
	/* exit suspend */
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_suspend_set(tmg, 0);
		if (ret)
			DSI_ERROR("failed to set tmg%d suspend\n", display->port[i].dsi_id);
	}

	connector = to_dsi_connector(display->connector);
	dpu_drm_dev = container_of(connector->drm_dev, struct dpu_drm_device, drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dvfs_mgr = &dpu_kms->core_perf->hw_dvfs_mgr;
	dpu_hw_dvfs_enable(dvfs_mgr);
	dpu_core_perf_clk_deactive();
	return ret;
}

static void dsi_mipi_freq_tmg_suspend_clear(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dsi_display *display;
	struct dsi_tmg *tmg;
	int ret;
	int i;

	display = mipi_dyn_freq->display;
	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_suspend_set(tmg, false);
		if (ret)
			DSI_ERROR("failed to get tmg ops %p\n", tmg);
	}
}

static int dsi_mipi_freq_prepare_o3(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dsi_connector *connector;
	struct dsi_display *display;
	struct dpu_kms *dpu_kms;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!mipi_dyn_freq) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	display = mipi_dyn_freq->display;
	connector = to_dsi_connector(display->connector);
	dpu_drm_dev = container_of(connector->drm_dev, struct dpu_drm_device, drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dvfs_mgr = &dpu_kms->core_perf->hw_dvfs_mgr;

	dpu_core_perf_clk_active();
	dpu_hw_dvfs_disable(dvfs_mgr);
	// TODO: check if mi-sync is needed

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_suspend_set(tmg, true);
		if (ret) {
			DSI_ERROR("failed to set suspend of tmg%d\n", display->port[i].dsi_id);
			goto end;
		}
	}

	return 0;
end:
	dpu_hw_dvfs_enable(dvfs_mgr);
	dpu_core_perf_clk_deactive();

	return ret;
}

static int dsi_mipi_freq_wait_o3(struct dsi_mipi_dyn_freq *mipi_dyn_freq,
		enum dsi_mipi_dyn_freq_tmg_state tmg_state)
{
	unsigned int msecs = WAIT_MIPI_DYN_FREQ_TIMEOUT_MS;
	struct dsi_connector *dsi_connector;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	int ret;

	dsi_connector = to_dsi_connector(mipi_dyn_freq->display->connector);

	if (!mipi_dyn_freq || !dsi_connector) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	dpu_drm_dev = container_of(dsi_connector->drm_dev,
			struct dpu_drm_device, drm_dev);
	dvfs_mgr = &dpu_drm_dev->dpu_kms->core_perf->hw_dvfs_mgr;

	ret = wait_event_interruptible_timeout(mipi_dyn_freq->dyn_freq_waitqueue,
			(atomic_read(&mipi_dyn_freq->tmg_state) == tmg_state),
			msecs_to_jiffies(msecs));
	if (ret <= 0) {
		dpu_hw_dvfs_enable(dvfs_mgr);
		dpu_core_perf_clk_deactive();
		dsi_mipi_freq_tmg_suspend_clear(mipi_dyn_freq);
		/* TODO: check if mi-sync need enable */

		DSI_INFO("wait dyn freq done exceeds %dms, state %d\n",
				msecs, atomic_read(&mipi_dyn_freq->tmg_state));
		return -ETIMEDOUT;
	}

	return 0;
}

static void dsi_mipi_freq_init_o3(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dsi_display *display;

	display = mipi_dyn_freq->display;

	if (!mipi_dyn_freq || !display) {
		DSI_ERROR("invalid parameters\n");
		return;
	}

	mipi_dyn_freq->enable = DSI_MIPI_FREQ_O3_SUPPORT &&
			dsi_display_is_cmd_mode(mipi_dyn_freq->display);
	mipi_dyn_freq->ipi_pll_type = display->display_info.ipi_pll_sel;
}

struct dsi_mipi_freq_ops mipi_freq_ops_o3 = {
	.init = dsi_mipi_freq_init_o3,
	.update = dsi_mipi_freq_update_o3,
	.wait = dsi_mipi_freq_wait_o3,
	.prepare = dsi_mipi_freq_prepare_o3,
};

void dsi_mipi_freq_ops_init(struct dsi_mipi_freq_ops *ops)
{
	if (!ops) {
		DPU_ERROR("ops is null\n");
		return;
	}

	*ops = mipi_freq_ops_o3;
}
