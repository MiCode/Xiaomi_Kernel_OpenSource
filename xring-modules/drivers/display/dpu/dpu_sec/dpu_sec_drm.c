// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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
#include <drm/drm_atomic_helper.h>
#include <drm/drm_plane.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_writeback.h>
#include "dpu_hw_rch.h"
#include "dpu_plane.h"
#include "dpu_crtc.h"
#include "dpu_wb.h"
#include "dpu_kms.h"
#include "dpu_sec_drm.h"

void dpu_sec_drm_wb_cfg(struct dpu_wb_connector *dpu_wb_conn,
		uint8_t wb_protected_en, uint8_t wb_blk_id)
{
	uint16_t drm_enable_status;

	if (!dpu_wb_conn) {
		DPU_ERROR("invalid parameters, %pK\n", dpu_wb_conn);
		return;
	}

	drm_enable_status = HOLD;

	// if mid status is enable, it need to be changed to disable and reset mid register at first
	if (dpu_wb_conn->mid_enable) {
		drm_enable_status = SWITCH_OFF;
		dpu_wb_conn->mid_enable = false;
	}

	// if current frame is protected, it need to set mid register and record mid enable
	if (wb_protected_en) {
		drm_enable_status = SWITCH_ON;
		dpu_wb_conn->mid_enable = true;
	}

	if (drm_enable_status != HOLD)
		DPU_SEC_WB(wb_blk_id, drm_enable_status);
}

static bool dpu_sec_is_cmd_mode(struct drm_crtc *crtc)
{
	struct drm_connector *connector;
	bool is_cmd_mode = false;

	if (!crtc) {
		DPU_ERROR("drm_crtc is null");
		return false;
	}

	connector = dsi_primary_connector_get(crtc->dev);
	if (!connector)
		return false;

	if (connector->connector_type == DRM_MODE_CONNECTOR_DSI &&
			dsi_connector_is_cmd_mode(connector))
		is_cmd_mode = true;

	return is_cmd_mode;
}

static bool dpu_sec_crtc_has_active_drm_plane(struct drm_crtc *crtc)
{
	struct drm_plane *plane;

	drm_for_each_plane(plane, crtc->dev) {
		if (plane->crtc != crtc || !plane->state || !plane->state->fb)
			continue;
		if (to_dpu_plane_state(plane->state)->is_protected_buffer)
			return true;
	}

	return false;
}

enum protected_status dpu_sec_is_primary_protect_drm_frame(struct drm_crtc *crtc,
		struct drm_crtc_state *new_state, struct drm_atomic_state *state)
{
	struct drm_plane_state *new_plane_state, *old_plane_state;
	struct dpu_plane_state *dpu_old_plane_state;
	struct dpu_plane_state *dpu_new_plane_state;
	bool is_old_plane_has_protect = false;
	bool is_new_plane_has_protect = false;
	struct drm_plane *plane;
	int i;

	if (!crtc || !new_state || !state) {
		DPU_ERROR("has null point");
		return HOLD;
	}

	if (!is_primary_display(new_state))
		return HOLD;

	for_each_oldnew_plane_in_state(state, plane,
			old_plane_state, new_plane_state, i) {
		dpu_old_plane_state = to_dpu_plane_state(old_plane_state);
		dpu_new_plane_state = to_dpu_plane_state(new_plane_state);
		if (is_old_plane_has_protect == false &&
				dpu_old_plane_state->is_protected_buffer)
			is_old_plane_has_protect = true;
		if (is_new_plane_has_protect == false &&
				dpu_new_plane_state->is_protected_buffer)
			is_new_plane_has_protect = true;
	}

	if ((!is_old_plane_has_protect) && is_new_plane_has_protect)
		return SWITCH_ON;

	if (is_old_plane_has_protect && (!is_new_plane_has_protect))
		return SWITCH_OFF;

	return HOLD;
}

void dpu_sec_protect_drm_prepare(struct dpu_kms_module_param *param)
{
	enum protected_status drm_state = HOLD;
	static bool drm_idle_vote_enable;

	if (!param->new_state) {
		DPU_ERROR("new_state is null");
		return;
	}

	/* cmd mode support protect idle*/
	if (dpu_sec_is_cmd_mode(param->crtc))
		return;

	if (drm_idle_vote_enable && need_disable_crtc(param->new_state)) {
		IDLE_DEBUG("restore idle when power off");
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_SEC_PROTECT_DRM, true);
		drm_idle_vote_enable = false;
		return;
	}

	if (!drm_idle_vote_enable && need_enable_crtc(param->new_state) &&
			dpu_sec_crtc_has_active_drm_plane(param->crtc)) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_SEC_PROTECT_DRM, false);
		drm_idle_vote_enable = true;
		IDLE_DEBUG("frame_no:%llu stop idle on power on",
			to_dpu_crtc_state(param->new_state)->frame_no);
		return;
	}

	drm_state = dpu_sec_is_primary_protect_drm_frame(param->crtc, param->new_state, param->state);
	if (drm_state == SWITCH_ON && !drm_idle_vote_enable) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_SEC_PROTECT_DRM, false);
		drm_idle_vote_enable = true;
		IDLE_DEBUG("frame_no:%llu stop idle",
			to_dpu_crtc_state(param->new_state)->frame_no);
	}
	if (drm_state == SWITCH_OFF && drm_idle_vote_enable) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_SEC_PROTECT_DRM, true);
		drm_idle_vote_enable = false;
		IDLE_DEBUG("frame_no:%llu restore idle",
			to_dpu_crtc_state(param->new_state)->frame_no);
	}
}
