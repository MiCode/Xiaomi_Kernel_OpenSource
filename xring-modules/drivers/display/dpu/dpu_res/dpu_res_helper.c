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

#include <linux/kernel.h>
#include <drm/drm_atomic.h>
#include <drm/drm_crtc.h>
#include <drm/drm_util.h>
#include <drm/drm_mode_object.h>
#include "dpu_res_helper.h"
#include "dpu_res_mgr.h"
#include "dpu_kms.h"
#include "dpu_wb.h"
#include "dsi_connector.h"
#include "dsi_display.h"
#include "dpu_post_color.h"
#include "dp_connector.h"
#include "dp_display.h"
#include "dpu_crtc.h"
#include "dpu_source_split.h"

static enum dpu_crtc_type get_crtc_type_by_mixer(int mixer_id)
{
	enum dpu_crtc_type type;

	switch (mixer_id) {
	case MIXER_0:
		type = DPU_CRTC_PRIMARY;
		break;
	case MIXER_1:
		type = DPU_CRTC_SECONDARY;
		break;
	case MIXER_2:
		type = DPU_CRTC_THIRD;
		break;
	case MIXER_3:
		type = DPU_CRTC_FOURTH;
		break;
	case MIXER_4:
		type = DPU_CRTC_FIFTH;
		break;
	case MIXER_5:
		type = DPU_CRTC_SIXTH;
		break;
	default:
		type = DPU_CRTC_NONE;
	}

	return type;
}

static int dpu_res_helper_connector_type_get(struct drm_atomic_state *state,
		struct drm_crtc *crtc)
{
	struct drm_connector_state *conn_state;
	struct drm_connector *connector;
	int connector_type;
	int i;

	for_each_new_connector_in_state(state, connector, conn_state, i) {
		if (!conn_state->crtc || conn_state->crtc != crtc)
			continue;

		connector_type = connector->connector_type;

		if (is_clone_mode(state, conn_state))
			connector_type = get_cloned_connector_type(state,
				conn_state, NULL);

		return connector_type;
	}

	return 0;
}

static inline enum dpu_crtc_type dpu_res_helper_res_available_check(
		enum dpu_crtc_type crtc_type, u8 connector_type)
{
	const struct dpu_res_reservation_table *res_item = &g_dpu_res_table[crtc_type];
	int i;

	for (i = 0; i < MAX_CRTC_COUNT; i++)
		if (res_item->connectors[i].type == connector_type)
			return crtc_type;

	return DPU_CRTC_NONE;
}

static enum dpu_crtc_type dpu_res_get_crtc_type_default(struct drm_atomic_state *state)
{
	struct drm_connector_state *conn_state;
	struct drm_connector *connector;
	struct dsi_connector *dsi_connector;
	int mixer_id = -1;
	enum dpu_crtc_type type;
	int i;

	for_each_new_connector_in_state(state, connector, conn_state, i) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			mixer_id = dsi_connector->display->sel_mixer_id;
			break;
		}
	}

	type = get_crtc_type_by_mixer(mixer_id);
	if (type != DPU_CRTC_NONE)
		return type;

	DPU_WARN("use crtc primary type as default\n");
	return DPU_CRTC_PRIMARY;
}

static inline enum dpu_crtc_type dpu_res_helper_res_crtc_type_get(
		struct drm_atomic_state *state,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	u8 connector_type;

	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	connector_type = dpu_res_helper_connector_type_get(state, crtc_state->crtc);
	if (!connector_type)
		return DPU_CRTC_NONE;

	if (dpu_crtc_state->type != DPU_CRTC_NONE)
		return dpu_res_helper_res_available_check(dpu_crtc_state->type,
				connector_type);

	return dpu_res_get_crtc_type_default(state);
}

static int dpu_res_helper_wb_res_reserve(struct drm_atomic_state *state,
		struct drm_crtc *crtc, struct drm_crtc_state *new_crtc_state,
		bool test_only)
{
	struct drm_connector_state *old_conn_state, *new_conn_state;
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_connector *connector;
	bool is_policy_offline;
	bool is_hwblur_offline;
	bool is_clone;
	int wb_blk_id;
	u32 index;
	u32 mask;

	index = drm_crtc_index(crtc);
	for_each_connector_per_crtc(connector, new_crtc_state, mask) {
		if (connector->connector_type != DRM_MODE_CONNECTOR_WRITEBACK)
			continue;

		new_conn_state = drm_atomic_get_new_connector_state(state, connector);
		old_conn_state = drm_atomic_get_old_connector_state(state, connector);
		if (old_conn_state->crtc || !new_conn_state->crtc)
			continue;

		is_clone = is_clone_mode(state, new_conn_state);
		dpu_crtc_state = to_dpu_crtc_state(new_crtc_state);
		wb_blk_id = dpu_crtc_state->wb_rv_info.wb_id;
		is_policy_offline = is_clone ? false : (dpu_crtc_state->wb_rv_info.is_policy_offline);
		is_hwblur_offline = is_clone ? false : (dpu_crtc_state->wb_rv_info.is_hwblur_offline);

		if (dpu_wb_resource_reserve(connector, index, wb_blk_id, test_only)) {
			DPU_ERROR("failed to reserve wb[%d] for pipe[%d][%s]\n", wb_blk_id, index,
					(is_clone ? "online wb" : (is_policy_offline ?
					"offline policy" : (is_hwblur_offline ? "offline hwblur" : "virtual display"))));
			return -EINVAL;
		}

		if (!test_only) {
			dpu_drm_dev = to_dpu_drm_dev(connector->dev);
			virt_pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[index];

			virt_pipeline->wb_id = wb_blk_id;
			virt_pipeline->is_wb_connector = true;
			virt_pipeline->is_offline = is_clone ? false : true;
			virt_pipeline->is_clone_mode = is_clone;
			virt_pipeline->is_policy_offline = is_policy_offline;
			virt_pipeline->is_hwblur_offline = is_hwblur_offline;

			DPU_INFO("success to reserve wb[%d] for pipe[%d][%s]\n", wb_blk_id, index,
					(is_clone ? "online wb" : (is_policy_offline ? "offline policy" : (is_hwblur_offline ? "offline hwblur" : "virtual display"))));
		}
	}

	return 0;
}

static void dpu_res_helper_wb_res_release(struct drm_atomic_state *state,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_crtc_state)
{
	struct drm_connector_state *old_conn_state, *new_conn_state;
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_connector *connector;
	u32 mask;
	int index;

	index = drm_crtc_index(crtc);
	for_each_connector_per_crtc(connector, old_crtc_state, mask) {
		if (connector->connector_type != DRM_MODE_CONNECTOR_WRITEBACK)
			continue;

		new_conn_state = drm_atomic_get_new_connector_state(state, connector);
		old_conn_state = drm_atomic_get_old_connector_state(state, connector);
		if (!old_conn_state->crtc || new_conn_state->crtc)
			continue;

		dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
		virt_pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[index];

		DPU_INFO("success to release wb[%d] for pipe[%d][%s]\n", virt_pipeline->wb_id, index,
				(virt_pipeline->is_clone_mode ?
					"online wb" :
					(virt_pipeline->is_policy_offline ? "offline policy" : "virtual display")));
		virt_pipeline->wb_id = -1;
		virt_pipeline->is_wb_connector = false;
		virt_pipeline->is_offline = false;
		virt_pipeline->is_clone_mode = false;
		virt_pipeline->is_policy_offline = false;
		virt_pipeline->is_hwblur_offline = false;

		dpu_wb_resource_release(connector);
	}
}

static void _reset_power_ctrl_state(struct dpu_power_ctrl *power_ctrl)
{
	power_ctrl->client = NULL;
	power_ctrl->desired_power_mask = 0;
	power_ctrl->actual_power_mask = 0;
	power_ctrl->crtc = NULL;
	power_ctrl->frame_ctrl_enabled = 0;
	power_ctrl->frame_power_max_refresh_rate = 0;
	power_ctrl->lowpower_ctrl = 0;
	power_ctrl->current_refresh_rate = 0;
	atomic_set(&power_ctrl->power_up_timeout, 0);
	atomic_set(&power_ctrl->need_restore, 0);
}

static void dpu_res_helper_power_res_release(struct dpu_power_ctrl *power_ctrl)
{
	dpu_power_client_free(power_ctrl->client);
	_reset_power_ctrl_state(power_ctrl);
}

static int dpu_res_helper_power_res_reserve(
		struct dpu_virt_pipeline *virt_pipeline,
		struct drm_atomic_state *state,
		struct drm_crtc *crtc)
{
	struct dpu_power_client_info client_info = {0};
	struct dsi_display_info *display_info;
	struct drm_connector_state *old, *new;
	struct drm_connector *connector;
	struct dpu_power_ctrl *power_ctrl;
	int ret;
	int i;

	power_ctrl = &virt_pipeline->power_ctrl;
	_reset_power_ctrl_state(power_ctrl);

	for_each_oldnew_connector_in_state(state, connector, old, new, i) {
		if (old->crtc || !new->crtc)
			continue;

		if (connector && connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			display_info = dsi_display_info_get(connector);
			power_ctrl->lowpower_ctrl = display_info->lowpower_ctrl;
			power_ctrl->frame_power_max_refresh_rate =
					display_info->frame_power_max_refresh_rate;
			power_ctrl->frame_power_mask = display_info->frame_power_mask;
			power_ctrl->hw_ulps_max_refresh_rate =
					display_info->hw_ulps_max_refresh_rate;
			POWER_DEBUG("find %s\n",
					dsi_display_type_name_get(to_dsi_connector(connector)->display));
			POWER_DEBUG("lowpower_ctrl is 0x%x\n", power_ctrl->lowpower_ctrl);
			POWER_DEBUG("frame_power_max_refresh_rate is %d\n",
					power_ctrl->frame_power_max_refresh_rate);
			POWER_DEBUG("frame_power_mask is 0x%x\n",
					power_ctrl->frame_power_mask);
			POWER_DEBUG("hw_ulps_max_refresh_rate:%d\n",
					power_ctrl->hw_ulps_max_refresh_rate);
			break;
		}
	}

	client_info.scene_ctrl_id = virt_pipeline->hw_scene_ctl->hw.blk_id;

	power_ctrl->client = dpu_power_client_alloc(&client_info);
	if (IS_ERR_OR_NULL(power_ctrl->client)) {
		DPU_ERROR("failed to get power client\n");
		ret = -EINVAL;
		goto error;
	}
	power_ctrl->crtc = crtc;

	return 0;

error:
	return ret;
}



void dpu_res_helper_resource_release(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state, bool finish)
{
	struct drm_crtc_state *new_state, *old_state;
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_crtc *dpu_crtc;
	struct drm_crtc *crtc;
	int index;
	int i;

	res_mgr_ctx = dpu_kms->res_mgr_ctx;

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i) {
		if (!drm_atomic_crtc_needs_modeset(new_state))
			continue;

		if (finish)
			dpu_res_helper_wb_res_release(state, crtc, old_state);

		if (finish && (new_state->enable))
			continue;

		index = drm_crtc_index(crtc);
		dpu_crtc = to_dpu_crtc(crtc);
		virt_pipeline = &dpu_kms->virt_pipeline[index];

		if (virt_pipeline->hw_scene_ctl) {
			dpu_res_mgr_block_release(res_mgr_ctx,
					&virt_pipeline->hw_scene_ctl->hw);
			virt_pipeline->hw_scene_ctl = NULL;
		}

		if (dpu_crtc->hw_mixer) {
			dpu_res_mgr_block_release(res_mgr_ctx,
					&dpu_crtc->hw_mixer->hw);
			dpu_crtc->hw_mixer = NULL;
		}

		dpu_res_helper_postpq_resource_release(res_mgr_ctx, dpu_crtc);

		if (dpu_crtc->hw_post_pipe_top) {
			dpu_res_mgr_block_release(res_mgr_ctx,
					&dpu_crtc->hw_post_pipe_top->hw);
			dpu_crtc->hw_post_pipe_top = NULL;
		}

		if (need_disable_crtc(new_state))
			dpu_res_helper_power_res_release(&virt_pipeline->power_ctrl);

		if (res_mgr_ctx->platform_ops &&
				res_mgr_ctx->platform_ops->post_pipe_res_release)
			res_mgr_ctx->platform_ops->post_pipe_res_release(res_mgr_ctx, dpu_crtc);
	}
}

int dpu_res_helper_resource_reserve(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state, bool test_only)
{
	struct drm_crtc_state *old_state, *new_state;
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_crtc_state *crtc_state;
	struct dpu_hw_blk *hw_blk_scene_ctl;
	struct dpu_hw_blk *hw_blk_mixer;
	struct dpu_hw_blk *hw_blk_mixer_bind;
	enum dpu_crtc_type crtc_type;
	enum dpu_crtc_type bind_crtc_type = DPU_CRTC_NONE;
	struct dpu_crtc *dpu_crtc;
	struct drm_crtc *crtc;
	unsigned long blk_feature;
	unsigned long bind_blk_feature;
	u32 index;
	int i;
	int ret;

	RES_DEBUG("Enter, test only %d\n", test_only);

	res_mgr_ctx = dpu_kms->res_mgr_ctx;

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i) {
		WARN_ON(test_only && !drm_modeset_is_locked(&crtc->mutex));

		if (!drm_atomic_crtc_needs_modeset(new_state)
				|| !new_state->enable)
			continue;

		index = drm_crtc_index(crtc);
		dpu_crtc = to_dpu_crtc(crtc);
		virt_pipeline = &dpu_kms->virt_pipeline[index];
		crtc_state = to_dpu_crtc_state(new_state);
		crtc_type = dpu_res_helper_res_crtc_type_get(state, new_state);
		if (!crtc_type && test_only) {
			DPU_ERROR("failed to get crtc type\n");
			return -EINVAL;
		} else if (!crtc_type) {
			DPU_ERROR("unknow crtc type\n");
			continue;
		}
		RES_DEBUG("index = %d, crtc_type = %d\n", index, crtc_type);

		if (is_source_split_enabled() &&
				(is_primary_display(new_state) || is_primary_display(old_state))) {
			bind_crtc_type = get_bind_crtc_type(crtc_type);
			RES_DEBUG("index = %d, bind_crtc_type = %d\n", index, bind_crtc_type);
		}
		ret = dpu_res_helper_wb_res_reserve(state, crtc, new_state, test_only);
		if (ret) {
			DPU_ERROR("failed to reserve wb resource\n");
			return ret;
		}

		if (dpu_crtc->hw_mixer && virt_pipeline->hw_scene_ctl)
			continue;

		if (res_mgr_ctx->platform_ops && res_mgr_ctx->platform_ops->get_mixer_feature) {
			ret = res_mgr_ctx->platform_ops->get_mixer_feature(crtc, crtc_type, &blk_feature);
			if (ret) {
				DPU_ERROR("failed to get feature\n");
				return ret;
			}
			if (bind_crtc_type != DPU_CRTC_NONE)  {
				ret = res_mgr_ctx->platform_ops->get_mixer_feature(crtc, bind_crtc_type, &bind_blk_feature);
				if (ret) {
					DPU_ERROR("failed to get feature\n");
					return ret;
				}
			}
		} else {
			DPU_ERROR("platform_ops->get_mixer_feature is NULL\n");
			return -EINVAL;
		}

		hw_blk_mixer = dpu_res_mgr_block_reserve_feature(res_mgr_ctx,
				index, BLK_MIXER, blk_feature, test_only);
		if (IS_ERR_OR_NULL(hw_blk_mixer)) {
			DPU_ERROR("failed to reserve mixer\n");
			ret = PTR_ERR(hw_blk_mixer);
			goto error;
		}

		if (bind_crtc_type != DPU_CRTC_NONE) {
			hw_blk_mixer_bind = dpu_res_mgr_block_reserve_feature(res_mgr_ctx,
					index, BLK_MIXER, bind_blk_feature, test_only);
			if (IS_ERR_OR_NULL(hw_blk_mixer_bind)) {
				DPU_ERROR("failed to reserve mixer\n");
				ret = PTR_ERR(hw_blk_mixer_bind);
				goto error;
			}
			dpu_crtc->source_split_en = true;
		}

		hw_blk_scene_ctl = dpu_res_mgr_block_reserve_id(res_mgr_ctx,
				index, BLK_SCENE_CTL, hw_blk_mixer->blk_id,
				test_only);
		if (IS_ERR_OR_NULL(hw_blk_scene_ctl)) {
			DPU_ERROR("failed to reserve scene ctrl\n");
			ret = PTR_ERR(hw_blk_scene_ctl);
			goto error;
		}

		if (test_only)
			continue;

		dpu_res_helper_postpq_resource_reserve(res_mgr_ctx,
				dpu_crtc, index, hw_blk_mixer->blk_id);

		if (hw_blk_mixer_bind)
			dpu_res_helper_postpq_resource_reserve(res_mgr_ctx,
					dpu_crtc, index, hw_blk_mixer_bind->blk_id);

		virt_pipeline->hw_scene_ctl = to_dpu_hw_scene_ctl(
				hw_blk_scene_ctl);
		RES_DEBUG("pipe[%u]: reserved scene-ctl-%u\n",
				index, virt_pipeline->hw_scene_ctl->hw.blk_id);

		virt_pipeline->hw_ctl_top = dpu_kms->virt_ctrl.hw_ctl_top;
		DPU_DEBUG("pipe[%u]: reserved ctl-top%u\n",
				index, virt_pipeline->hw_ctl_top->hw.blk_id);

		dpu_crtc->hw_mixer = to_dpu_hw_mixer(hw_blk_mixer);
		DPU_DEBUG("pipe[%u]: reserved mixer-%u\n",
				index, dpu_crtc->hw_mixer->hw.blk_id);

		if (hw_blk_mixer_bind) {
			dpu_crtc->hw_mixer_bind = to_dpu_hw_mixer(hw_blk_mixer_bind);
			DPU_DEBUG("pipe[%u]: reserved mixer-%u\n",
					index, dpu_crtc->hw_mixer_bind->hw.blk_id);

		}
		if (need_enable_crtc(new_state)) {
			ret = dpu_res_helper_power_res_reserve(virt_pipeline, state, crtc);
			if (ret) {
				DPU_ERROR("failed to reserve power res\n");
				goto error;
			}
		}

		if (res_mgr_ctx->platform_ops &&
				res_mgr_ctx->platform_ops->post_pipe_res_reserve) {
			ret = res_mgr_ctx->platform_ops->post_pipe_res_reserve(res_mgr_ctx,
					dpu_crtc, index, hw_blk_mixer->blk_id);
			if (ret) {
				DPU_ERROR("failed to reserev platform res\n");
				goto error;
			}
		}
	}

	return 0;

error:
	dpu_res_helper_resource_release(dpu_kms, state, false);

	return ret;
}
