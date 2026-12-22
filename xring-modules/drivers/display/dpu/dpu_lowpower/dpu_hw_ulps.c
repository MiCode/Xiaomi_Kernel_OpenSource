// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#include <linux/delay.h>
#include <drm/drm_atomic.h>
#include <drm/drm_crtc.h>
#include <drm/drm_mode.h>

#include "dpu_crtc.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist.h"
#include "dpu_cmdlist_node.h"
#include "dpu_log.h"
#include "dpu_power_helper.h"
#include "dpu_hw_ulps.h"
#include "dsi_connector.h"

#if defined(CONFIG_XRING_DPU_DSI_ULPS)

#define HW_ULPS_REG_NUM 10

void dpu_hw_ulps_init(struct hw_ulps_state *hw_ulps)
{
	memset(hw_ulps, 0, sizeof(*hw_ulps));
	mutex_init(&hw_ulps->lock);
}

void dpu_hw_ulps_ctrl_dyn(struct drm_connector *connector, bool enable)
{
	struct dsi_connector *dsi_conn;
	struct hw_ulps_state *hw_ulps;

	if (!connector) {
		DPU_ERROR("find dsi connector failed\n");
		WARN_ON(1);
		return;
	}

	dsi_conn = to_dsi_connector(connector);
	hw_ulps = &dsi_conn->hw_ulps;

	mutex_lock(&hw_ulps->lock);
	if (enable)
		hw_ulps->vote_count--;
	else
		hw_ulps->vote_count++;
	mutex_unlock(&hw_ulps->lock);
}

static bool need_enter_hw_ulps(struct drm_crtc_state *new_state,
		struct hw_ulps_state *hw_ulps, struct dpu_crtc *dpu_crtc,
		struct dpu_crtc_state *dpu_crtc_state)
{
	struct dpu_power_ctrl *power_ctrl;
	u32 new_frame_rate;

	if (hw_ulps->vote_count > 0)
		return false;

	if ((dpu_crtc->underflow_frame_no > 0) &&
			(dpu_crtc_state->frame_no - dpu_crtc->underflow_frame_no < 10)) {
		DPU_INFO("cannot enter hw_ulps within 10 frames after dpu error occurs: cur frm:%llu error frm:%llu\n",
				dpu_crtc_state->frame_no, dpu_crtc->underflow_frame_no);
		return false;
	}

	if (hw_ulps->enable)
		return false;

	new_frame_rate = drm_mode_vrefresh(&new_state->mode);
	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl)
		return false;

	if (!new_state->active) {
		DSI_DEBUG("no need enable: power down\n");
		return false;
	}

	if (new_frame_rate > power_ctrl->hw_ulps_max_refresh_rate) {
		DSI_DEBUG("no need enable: fps:%u rate:%d\n",
				new_frame_rate, power_ctrl->hw_ulps_max_refresh_rate);
		return false;
	}

	DSI_DEBUG("need enter hw ulps, new_frame_rate:%u\n", new_frame_rate);
	return true;
}

static bool need_exit_hw_ulps(struct hw_ulps_state *hw_ulps)
{
	return hw_ulps->enable;
}

static void dpu_connector_ulps_prepare(struct dsi_connector_state *dsi_conn_state,
		int cmps_id, bool enable)
{
	if (enable)
		dsi_conn_state->ulps_enter_node_id = cmdlist_node_create(RCH_MAX + cmps_id,
				NORMAL_TYPE, 0, CMDLIST_TOP_DPU);
	else
		dsi_conn_state->ulps_exit_node_id = cmdlist_node_create(RCH_MAX + cmps_id,
				NORMAL_TYPE, PRI_NO_BUSY0, CMDLIST_TOP_DPU);
	DSI_DEBUG("create %s node: ch:%d\n",
			enable ? "enter" : "exit", RCH_MAX + cmps_id);
}

static int dpu_hw_ulps_config(struct drm_connector *connector, u8 transfer_type, bool enable)
{
	struct dsi_connector_state *dsi_conn_state;
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;
	int ret;

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	dsi_conn_state = to_dsi_connector_state(connector->state);

	if (enable)
		ret = dsi_display_ulps_ctrl(display, ENTER_ULPS, transfer_type,
					dsi_conn_state->ulps_enter_node_id);
	else
		ret = dsi_display_ulps_ctrl(display, EXIT_ULPS, transfer_type,
					dsi_conn_state->ulps_exit_node_id);
	if (ret)
		DPU_ERROR("[%s] ulps_config failed, enable:%d\n",
				connector->name, enable);

	return ret;
}

void dpu_hw_ulps_enable_with_cmdlist(struct drm_crtc_state *new_state)
{
	struct drm_connector *connector = NULL;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dsi_connector_state *dsi_conn_state;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_crtc *dpu_crtc;
	struct hw_ulps_state *hw_ulps;

	if (!new_state) {
		DPU_ERROR("new crtc state is null\n");
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	dpu_crtc_state = to_dpu_crtc_state(new_state);
	dpu_crtc = to_dpu_crtc(new_state->crtc);

	connector = find_connector(new_state->crtc->dev,
			new_state->connector_mask, DRM_MODE_CONNECTOR_DSI);
	if (!connector)
		return;

	hw_ulps = &to_dsi_connector(connector)->hw_ulps;

	mutex_lock(&hw_ulps->lock);
	if (!need_enter_hw_ulps(new_state, hw_ulps, dpu_crtc, dpu_crtc_state))
		goto exit;

	dpu_drm_dev = to_dpu_drm_dev(connector->dev);
	pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[drm_crtc_index(new_state->crtc)];
	dsi_conn_state = to_dsi_connector_state(connector->state);
	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_HW_ULPS, false);
	dpu_connector_ulps_prepare(dsi_conn_state, dpu_crtc->hw_mixer->hw.blk_id, true);
	dpu_hw_ulps_config(connector, DSI_CMDLIST_WRITE, true);
	cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
			&dsi_conn_state->ulps_enter_node_id, DELETE_WITH_FRAME);
	hw_ulps->enable = true;
	hw_ulps->enter_num++;
	hw_ulps->enter_frame_no = dpu_crtc_state->frame_no;
	DPU_INFO("[%s] enter hw_ulps, frame:%llu enter_num:%llu\n",
			connector->name, hw_ulps->enter_frame_no, hw_ulps->enter_num);

exit:
	mutex_unlock(&hw_ulps->lock);
}

void dpu_hw_ulps_disable_with_cmdlist(struct drm_crtc_state *new_state)
{
	struct drm_connector *connector = NULL;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dsi_connector_state *dsi_conn_state;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_crtc *dpu_crtc;
	struct hw_ulps_state *hw_ulps;

	if (!new_state) {
		DPU_ERROR("new crtc state is null\n");
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	dpu_crtc_state = to_dpu_crtc_state(new_state);
	dpu_crtc = to_dpu_crtc(new_state->crtc);

	connector = find_connector(new_state->crtc->dev,
			new_state->connector_mask, DRM_MODE_CONNECTOR_DSI);
	if (!connector)
		return;

	hw_ulps = &to_dsi_connector(connector)->hw_ulps;

	mutex_lock(&hw_ulps->lock);
	if (!need_exit_hw_ulps(hw_ulps))
		goto exit;

	if (need_disable_crtc(new_state)) {
		DPU_INFO("[%s] disp off frame use cpu exit ulps, bypass\n",
			connector->name);
		goto exit;
	}

	dpu_drm_dev = to_dpu_drm_dev(connector->dev);
	pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[drm_crtc_index(new_state->crtc)];
	dsi_conn_state = to_dsi_connector_state(connector->state);
	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_HW_ULPS, true);
	dpu_connector_ulps_prepare(dsi_conn_state, dpu_crtc->hw_mixer->hw.blk_id, false);
	dpu_hw_ulps_config(connector, DSI_CMDLIST_WRITE, false);
	cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
			&dsi_conn_state->ulps_exit_node_id, DELETE_WITH_FRAME);
	hw_ulps->enable = false;
	hw_ulps->exit_num++;
	hw_ulps->exit_frame_no = dpu_crtc_state->frame_no;
	DPU_INFO("[%s] exit hw_ulps, frame:%llu exit_num:%llu\n",
			connector->name, hw_ulps->exit_frame_no, hw_ulps->exit_num);

exit:
	mutex_unlock(&hw_ulps->lock);
}

void dpu_hw_ulps_disable(struct dpu_kms_module_param *param)
{
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_connector *connector = NULL;
	struct dpu_power_ctrl *power_ctrl;
	struct hw_ulps_state *hw_ulps;

	if (!new_state) {
		DPU_ERROR("new crtc state is null\n");
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	connector = find_connector(new_state->crtc->dev,
			param->old_state->connector_mask, DRM_MODE_CONNECTOR_DSI);
	if (!connector)
		return;

	hw_ulps = &to_dsi_connector(connector)->hw_ulps;

	mutex_lock(&hw_ulps->lock);
	if (!need_exit_hw_ulps(hw_ulps) || !need_disable_crtc(new_state))
		goto exit;

	usleep_range(10000, 11000); /* Ensure the DPU hardware work is complete */
	dpu_hw_ulps_config(connector, USE_CPU, false);
	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_HW_ULPS, true);
	hw_ulps->enable = false;
	hw_ulps->exit_num++;
	DPU_INFO("[%s] disp off frame need exit ulps by cpu\n",
			connector->name);

exit:
	mutex_unlock(&hw_ulps->lock);
}

void dpu_hw_ulps_status_dump(struct drm_crtc_state *new_state)
{
#if !IS_ENABLED(CONFIG_XRING_DRM_O3)
	struct drm_connector *connector = NULL;
	struct dsi_connector *dsi_connector = NULL;
	struct hw_ulps_state *hw_ulps;
	struct dpu_power_ctrl *power_ctrl;
	int ret;

	if (!new_state) {
		DPU_ERROR("new crtc state is null\n");
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	connector = find_connector(new_state->crtc->dev,
			new_state->connector_mask, DRM_MODE_CONNECTOR_DSI);
	if (!connector)
		return;

	dsi_connector = to_dsi_connector(connector);
	hw_ulps = &dsi_connector->hw_ulps;
	DPU_INFO("[%s] status:%d last enter:%llu enter_num:%llu last exit:%llu exit_num:%llu\n",
			connector->name, hw_ulps->enable,
			hw_ulps->enter_frame_no, hw_ulps->enter_num,
			hw_ulps->exit_frame_no, hw_ulps->exit_num);

	ret = dsi_display_check_ulps_state(dsi_connector->display, ENTER_ULPS);
	if (!ret)
		DPU_INFO("[%s] dsi is in ulps state\n", connector->name);
	else
		DPU_INFO("[%s] dsi is not in ulps state\n", connector->name);
#endif
}

void dpu_hw_ulps_exception_recovery(struct drm_crtc_state *new_state,
		struct drm_connector *connector)
{
	struct dpu_power_ctrl *power_ctrl;

	if (!new_state || !connector) {
		DPU_ERROR("invalid input:%pK %pK\n", new_state, connector);
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return;

	dpu_hw_ulps_config(connector, USE_CPU, EXIT_ULPS);
}

#endif /* CONFIG_XRING_DPU_DSI_ULPS */
