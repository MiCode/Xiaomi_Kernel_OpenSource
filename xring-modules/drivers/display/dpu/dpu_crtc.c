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

#include <drm/drm_atomic_helper.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_writeback.h>
#include <drm/drm_vblank.h>
#include <drm/drm_atomic.h>
#include <drm/drm_framebuffer.h>
#include <soc/xring/xr_timestamp.h>

#include "dpu_hw_tpg_ops.h"
#include "dsi_encoder.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_plane.h"
#include "dpu_format.h"
#include "dpu_color.h"
#include "dpu_post_color.h"
#include "dpu_power_mgr.h"
#include "dpu_core_perf.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_idle_helper.h"
#include "dpu_cont_display.h"
#include "dsi_display.h"
#include "dpu_cmdlist_node.h"
#include "dpu_power_helper.h"
#include "dpu_trace.h"
#include "dksm_iommu.h"
#include "dpu_dsc_helper.h"
#include "dp_display.h"
#include "dpu_dscw.h"
#include "dpu_dscr.h"
#include "dpu_cmdlist.h"
#include "dpu_res_mgr.h"

#define PRINT_COMMIT_INFO_CNT 5
#define VSYNC_CALIBRATE_NUM 50
#define REGION_BIT_FIELD 16
#define MIXER_INSTANCE_TPG_OFFSET 0x800
#define POSTPIPE_INSTANCE_TPG_OFFSET 0x1B000

static u32 g_need_calib_vsync_count;

static void dpu_crtc_hw_vsync_activate(struct drm_crtc *crtc)
{
	if (!is_dsi_display(crtc->state))
		return;

	g_need_calib_vsync_count = VSYNC_CALIBRATE_NUM;
}

bool is_primary_display(struct drm_crtc_state *new_state)
{
	struct drm_connector *primary_conn;
	struct drm_connector *connector;
	struct drm_crtc *crtc;
	u32 mask;

	if (new_state == NULL)
		return false;

	crtc = new_state->crtc;
	primary_conn = dsi_primary_connector_get(crtc->dev);
	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector == primary_conn)
			return true;
	}

	return false;
}

bool is_dsi_display(struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	u32 mask;

	if (!new_state)
		return false;

	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI)
			return true;
	}

	return false;
}

bool is_dsi_display_for_type(struct drm_crtc_state *new_state, uint32_t type)
{
	struct drm_connector *obj_conn;
	struct drm_connector *connector;
	struct drm_crtc *crtc;
	u32 mask;

	if (new_state == NULL)
		return false;

	crtc = new_state->crtc;
	obj_conn = dsi_connector_get_for_type(crtc->dev, type);
	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector == obj_conn)
			return true;
	}

	return false;
}

bool is_pu_area_changed(struct drm_crtc_state *new_state, struct drm_atomic_state *state)
{
	struct dpu_crtc_state *last_state, *curr_state;
	struct dpu_virt_pipeline *pipeline;
	struct drm_crtc_state *old_state;
	struct dpu_drm_device *dpu_dev;
	u32 pipe_id;

	curr_state = to_dpu_crtc_state(new_state);
	if (!curr_state->pu_cfg.height)
		return false;

	pipe_id = drm_crtc_index(new_state->crtc);
	dpu_dev = to_dpu_drm_dev(new_state->crtc->dev);
	pipeline = &dpu_dev->dpu_kms->virt_pipeline[pipe_id];
	if (pipeline->sw_start_flag)
		return true;

	if (need_restore_after_idle(new_state->crtc, IDLE_RESTART_ALL_PARTIONS))
		return true;

	old_state = drm_atomic_get_old_crtc_state(state, new_state->crtc);
	last_state = to_dpu_crtc_state(old_state);
	return last_state->pu_cfg.panel_y != curr_state->pu_cfg.panel_y ||
			last_state->pu_cfg.height != curr_state->pu_cfg.height;
}

void get_crtc_size(struct dpu_crtc_state *dpu_cstate, u32 *crtc_width,
		u32 *crtc_height)
{
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(dpu_cstate->base.crtc);

	if (dpu_cstate->lm_width && dpu_cstate->lm_height) {
		*crtc_width = dpu_get_pipe_width(dpu_crtc, dpu_cstate);
		*crtc_height = dpu_cstate->lm_height;
	} else {
		*crtc_width = dpu_get_pipe_width(dpu_crtc, dpu_cstate);
		*crtc_height = dpu_cstate->base.mode.vdisplay;
	}
}

static int dpu_crtc_mixer_output_size_check(struct drm_crtc_state *crtc_state)
{
	struct dpu_crtc_state *dpu_cstate;

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	if (dpu_cstate->lm_width > MAX_LAYER_MIXER_OUTPUT_WIDTH ||
			dpu_cstate->lm_height > MAX_LAYER_MIXER_OUTPUT_HEIGHT) {
		DPU_ERROR("mixer size invalid, lm_width = %u, lm_height = %u",
				dpu_cstate->lm_width, dpu_cstate->lm_height);
		return -EINVAL;
	}

	return 0;
}

static int dpu_crtc_pu_cfg_check(struct drm_crtc_state *crtc_state)
{
	struct dpu_crtc_state *dpu_cstate;
	struct dpu_pu_cfg *cfg;

	if (!crtc_state->active && crtc_state->active_changed)
		return 0;

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	cfg = &dpu_cstate->pu_cfg;

	if (!cfg->height || !crtc_state->mode.vdisplay) {
		return 0;
	} else if (cfg->panel_y + cfg->height > crtc_state->mode.vdisplay) {
		DPU_ERROR("invalid pu area: %d %d, vdisplay: %d\n", cfg->panel_y,
				cfg->height, crtc_state->mode.vdisplay);
		return -EINVAL;
	}

	if (cfg->crop_en && (cfg->crop_y + cfg->height > crtc_state->mode.vdisplay)) {
		DPU_ERROR("invalid crop area: %d %d, vdisplay: %d\n", cfg->crop_y,
				cfg->height, crtc_state->mode.vdisplay);
		return -EINVAL;
	}

	return 0;
}

static int dpu_crtc_zorder_check(struct drm_crtc_state *crtc_state,
		struct drm_atomic_state *state)
{
	const struct drm_plane_state *pstate = NULL;
	u8 zpos_list[MAX_PLANE_COUNT] = {0};
	struct dpu_crtc_state *dpu_cstate;
	struct drm_plane *plane = NULL;
	u8 zorder, i;

	drm_atomic_crtc_state_for_each_plane(plane, crtc_state) {
		pstate = drm_atomic_get_new_plane_state(state, plane);
		if (!pstate)
			continue;

		zorder = pstate->zpos;
		if (zorder > MAX_PLANE_ZPOS) {
			DPU_ERROR("zorder range[0, %u], RDMA(%u) exceeded\n",
					MAX_PLANE_ZPOS, zorder);
			return -EINVAL;
		}

		zpos_list[zorder] += 1;
	}

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	dpu_crtc_for_each_solid_layer(dpu_cstate->solid_layer, i) {
		zorder = dpu_cstate->solid_layer.cfg[i].zpos;
		if (zorder > MAX_PLANE_ZPOS) {
			DPU_ERROR("zorder range[0, %u], SOLID(%u) exceeded\n",
					MAX_PLANE_ZPOS, zorder);
			return -EINVAL;
		}

		zpos_list[zorder] += 1;
	}

	for (i = 0; i < MAX_PLANE_COUNT; i++) {
		if (zpos_list[i] > 1) {
			DPU_ERROR("more than two layers using zorder:%u\n", i);
			return -EINVAL;
		}
	}

	return 0;
}

static int dpu_crtc_layer_count_check(struct drm_crtc_state *crtc_state)
{
	int32_t rdma_layer_count;
	int32_t solid_layer_count;
	struct dpu_crtc_state *dpu_cstate;

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	rdma_layer_count = hweight32(crtc_state->plane_mask);
	solid_layer_count = dpu_cstate->solid_layer.count;
	DPU_DEBUG("crtc:%d frame:%llu : rdma count[%d], solid count[%d]\n",
		crtc_state->crtc->index, dpu_cstate->frame_no, rdma_layer_count, solid_layer_count);
	if ((rdma_layer_count + solid_layer_count) > MAX_MIXER_LAYER_COUNT) {
		DPU_ERROR("rdma count[%d], solid count[%d] exceeds max layer count\n",
				rdma_layer_count, solid_layer_count);
		return -EINVAL;
	}

	return 0;
}

static int dpu_crtc_rdma_layer_check(struct drm_crtc_state *crtc_state,
		struct drm_atomic_state *state)
{
	const struct drm_plane_state *pstate = NULL;
	uint32_t dst_x, dst_y, dst_w, dst_h;
	struct dpu_crtc_state *dpu_cstate;
	struct drm_plane *plane = NULL;
	u32 crtc_width, crtc_height;

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	crtc_width = dpu_cstate->lm_width ?: crtc_state->mode.hdisplay;
	crtc_height = dpu_cstate->lm_height ?: crtc_state->mode.vdisplay;
	drm_atomic_crtc_state_for_each_plane(plane, crtc_state) {
		pstate = drm_atomic_get_new_plane_state(state, plane);
		if (!pstate)
			continue;

		dst_x = pstate->crtc_x;
		dst_y = pstate->crtc_y;
		dst_w = pstate->crtc_w;
		dst_h = pstate->crtc_h;

		if ((CHECK_LAYER_BOUNDS(dst_x, dst_w, crtc_width)) ||
				(CHECK_LAYER_BOUNDS(dst_y, dst_h, crtc_height))) {
			DPU_ERROR("layer zpos[%u] pos exceeds crtc size\n",
					pstate->zpos);
			DPU_ERROR("dst_x(%u) + dst_w(%u) > crtc_width(%u)\n",
					dst_x, dst_w, crtc_width);
			DPU_ERROR("dst_y(%u) + dst_h(%u) > crtc_height(%u)\n",
					dst_y, dst_h, crtc_height);
			return -EINVAL;
		}
	}

	return 0;
}

static int dpu_crtc_solid_layer_check(struct drm_crtc_state *crtc_state)
{
	uint32_t dst_x, dst_y, dst_w, dst_h;
	struct dpu_crtc_state *dpu_cstate;
	u32 crtc_width, crtc_height;
	u8 blend_mode, solid_mode;
	u8 i;

	dpu_cstate = to_dpu_crtc_state(crtc_state);
	get_crtc_size(dpu_cstate, &crtc_width, &crtc_height);
	dpu_crtc_for_each_solid_layer(dpu_cstate->solid_layer, i) {
		dst_x = dpu_cstate->solid_layer.cfg[i].rect.x;
		dst_y = dpu_cstate->solid_layer.cfg[i].rect.y;
		dst_w = dpu_cstate->solid_layer.cfg[i].rect.w;
		dst_h = dpu_cstate->solid_layer.cfg[i].rect.h;

		if ((CHECK_LAYER_BOUNDS(dst_x, dst_w, crtc_width)) ||
				(CHECK_LAYER_BOUNDS(dst_y, dst_h, crtc_height))) {
			DPU_ERROR("layer zpos[%u] pos exceeds crtc size\n",
					dpu_cstate->solid_layer.cfg[i].zpos);
			DPU_ERROR("dst_x(%u) + dst_w(%u) > crtc_width(%u)\n",
					dst_x, dst_w, crtc_width);
			DPU_ERROR("dst_y(%u) + dst_h(%u) > crtc_height(%u)\n",
					dst_y, dst_h, crtc_height);
			return -EINVAL;
		}

		blend_mode = dpu_cstate->solid_layer.cfg[i].blend_mode;
		if (blend_mode >= DPU_BLEND_MODE_MAX) {
			DPU_ERROR("invalid blend mode: %u\n", blend_mode);
			return -EINVAL;
		}

		solid_mode = dpu_cstate->solid_layer.cfg[i].solid_mode;
		if (solid_mode >= SOLID_AREA_MAX) {
			DPU_ERROR("invalid solid mode: %u\n", solid_mode);
			return -EINVAL;
		}
	}

	return 0;
}

static int dpu_crtc_atomic_check(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	struct drm_crtc_state *crtc_state = NULL;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	struct dpu_crtc_state *dpu_crtc_state;
	u32 crtc_index;
	int ret;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return -EINVAL;
	}

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dpu_crtc = to_dpu_crtc(crtc);
	crtc_index = drm_crtc_index(crtc);

	crtc_state = drm_atomic_get_new_crtc_state(state, crtc);
	if (!crtc_state) {
		DPU_ERROR("failed to get new crtc state\n");
		return -EINVAL;
	}

	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	ret = dpu_kms->funcs->check(dpu_kms, state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do dpu kms check, ret %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	if (dpu_crtc->postpq) {
		ret = dpu_crtc->postpq->funcs->check_properties(crtc, crtc_state);
		if (ret) {
			DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do post pq check, ret %d\n",
					crtc_index, dpu_crtc_state->frame_no, ret);
			return ret;
		}
	}

	ret = dpu_crtc_mixer_output_size_check(crtc_state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do mixer size check: %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	ret = dpu_crtc_pu_cfg_check(crtc_state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do partial update check: %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	ret = dpu_crtc_zorder_check(crtc_state, state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do zorder check, ret %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	ret = dpu_crtc_rdma_layer_check(crtc_state, state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do rdma layer check: %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	ret = dpu_crtc_solid_layer_check(crtc_state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do solid layer check: %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	ret = dpu_crtc_layer_count_check(crtc_state);
	if (ret) {
		DPU_ERROR("[CRTC:%d][frame_no:%llu]: failed to do layer count check: %d\n",
				crtc_index, dpu_crtc_state->frame_no, ret);
		return ret;
	}

	return 0;
}

static struct dpu_rect_v2 get_dst_pos_rect(struct drm_plane_state *pstate, enum dpu_crtc_side crtc_side)
{
	struct dpu_plane_state *dpu_pstate;
	struct dpu_rect_v2 out_rect;
	struct dpu_crtc_state *dpu_cstate;
	u32 mixer_width, mixer_height;

	dpu_pstate = to_dpu_plane_state(pstate);
	dpu_cstate = to_dpu_crtc_state(pstate->crtc->state);

	get_crtc_size(dpu_cstate, &mixer_width, &mixer_height);
	DPU_DEBUG("mixer out size = [%d x %d]\n", mixer_width, mixer_height);

	out_rect.y = pstate->crtc_y;
	out_rect.h = pstate->crtc_h;

	if (dpu_pstate->layer_side == LEFT_SIDE) {
		out_rect.x = pstate->crtc_x;
		out_rect.w = pstate->crtc_w;
	} else if (dpu_pstate->layer_side == RIGHT_SIDE) {
		out_rect.x = pstate->crtc_x - mixer_width;
		out_rect.w = pstate->crtc_w;
	} else if (dpu_pstate->layer_side == BOTH_SIDE) {
		out_rect.x = (crtc_side == CRTC_LEFT_SIDE) ? pstate->crtc_x : 0;
		out_rect.w = (crtc_side == CRTC_LEFT_SIDE) ?
			mixer_width - out_rect.x : pstate->crtc_w + pstate->crtc_x - mixer_width;
	} else {
		out_rect.x = 0;
		out_rect.w = 0;
		DPU_ERROR("Invalid layer_side %d\n", dpu_pstate->layer_side);
	}

	return out_rect;
}

static void dpu_crtc_rdma_layer_commit(struct dpu_hw_mixer *hw_mixer,
		struct drm_plane *plane, enum dpu_crtc_side crtc_side)
{
	struct mixer_dma_layer_cfg mixer_layer_cfg;
	const struct dpu_format_map *dpu_format_map;
	struct mixer_blend_cfg *blend_cfg;
	struct dpu_plane_state *dpu_pstate;
	struct dpu_plane *dpu_plane;
	struct dpu_rect_v2 dst_pos;

	dpu_plane = to_dpu_plane(plane);
	if (!dpu_plane->hw_rch) {
		DPU_DEBUG("no rch on scene ctrl, mixer bypass layer config\n");
		return;
	}

	dpu_pstate = to_dpu_plane_state(plane->state);
	mixer_layer_cfg.layer_zorder = TO_HW_ZORDER(plane->state->zpos);

	mixer_layer_cfg.rdma_id = (crtc_side == CRTC_LEFT_SIDE) ?
			dpu_pstate->rch_id : dpu_pstate->source_split_param.rch_id_bind;
	dst_pos = get_dst_pos_rect(plane->state, crtc_side);
	mixer_layer_cfg.dst_pos_rect = dst_pos;

	blend_cfg = &mixer_layer_cfg.blend_cfg;
	dpu_format_map = dpu_format_get(FMT_MODULE_RCH,
			plane->state->fb->format->format,
			plane->state->fb->modifier);

	blend_cfg->blend_mode = plane->state->pixel_blend_mode;
	blend_cfg->has_pixel_alpha = dpu_format_map->has_alpha;
	blend_cfg->layer_alpha = (plane->state->alpha & 0xff);

	mixer_layer_cfg.layer_en = true;

	LAYER_DEBUG("zorder=%u, rdma_id=%u blend_mode=%s lyr_alpha = 0x%x\n",
			plane->state->zpos, mixer_layer_cfg.rdma_id,
			to_blend_mode_str(blend_cfg->blend_mode), blend_cfg->layer_alpha);
	LAYER_DEBUG("dst-[x, y, w, h] = [%u, %u, %u, %u]\n",
			mixer_layer_cfg.dst_pos_rect.x,
			mixer_layer_cfg.dst_pos_rect.y,
			mixer_layer_cfg.dst_pos_rect.w,
			mixer_layer_cfg.dst_pos_rect.h);

	hw_mixer->ops.rch_layer_config(&hw_mixer->hw, &mixer_layer_cfg);
}

static struct dpu_general_rect get_dst_pos_rect_for_solid(struct dpu_crtc_state *dpu_cstate,
		struct dpu_solid_layer_cfg *dpu_solid_cfg, enum dpu_crtc_side crtc_side)
{
	struct dpu_general_rect *input_rect = &dpu_solid_cfg->rect;
	struct dpu_general_rect out_rect = *input_rect;
	u32 mixer_width, mixer_height;

	get_crtc_size(dpu_cstate, &mixer_width, &mixer_height);
	DPU_DEBUG("side:%d mixer out size = [%d x %d]\n", dpu_solid_cfg->layer_side, mixer_width, mixer_height);

	if (dpu_solid_cfg->layer_side == RIGHT_SIDE) {
		out_rect.x = input_rect->x - mixer_width;
		out_rect.w = input_rect->w;
	} else if (dpu_solid_cfg->layer_side == BOTH_SIDE) {
		out_rect.x = (crtc_side == CRTC_LEFT_SIDE) ? input_rect->x : 0;
		out_rect.w = (crtc_side == CRTC_LEFT_SIDE) ?
				mixer_width - out_rect.x : (input_rect->w + input_rect->x - mixer_width);
	}

	return out_rect;
}

static void dpu_crtc_solid_layer_commit(struct dpu_hw_mixer *hw_mixer, struct dpu_crtc_state *dpu_cstate,
		struct dpu_solid_layer_cfg *dpu_solid_cfg, enum dpu_crtc_side crtc_side)
{
	struct mixer_solid_layer_cfg cmps_solid_cfg;
	struct dpu_general_rect dst_pos;

	cmps_solid_cfg.layer_zorder = TO_HW_ZORDER(dpu_solid_cfg->zpos);

	dst_pos = get_dst_pos_rect_for_solid(dpu_cstate, dpu_solid_cfg, crtc_side);
	cmps_solid_cfg.dst_pos_rect.x = dst_pos.x;
	cmps_solid_cfg.dst_pos_rect.y = dst_pos.y;
	cmps_solid_cfg.dst_pos_rect.w = dst_pos.w;
	cmps_solid_cfg.dst_pos_rect.h = dst_pos.h;

	cmps_solid_cfg.color.b = dpu_solid_cfg->color.b;
	cmps_solid_cfg.color.g = dpu_solid_cfg->color.g;
	cmps_solid_cfg.color.r = dpu_solid_cfg->color.r;
	cmps_solid_cfg.color.a = dpu_solid_cfg->color.a;
	cmps_solid_cfg.solid_area_mode = dpu_solid_cfg->solid_mode;

	cmps_solid_cfg.blend_cfg.blend_mode = dpu_solid_cfg->blend_mode;
	cmps_solid_cfg.blend_cfg.has_pixel_alpha = true;
	cmps_solid_cfg.blend_cfg.layer_alpha = (dpu_solid_cfg->plane_alpha & 0xff);

	cmps_solid_cfg.layer_en = true;

	COMPOSER_DEBUG("solid zorder = %u, solid_area_mode = %u\n",
			dpu_solid_cfg->zpos, cmps_solid_cfg.solid_area_mode);
	COMPOSER_DEBUG("blend_mode = %s\n",
			to_blend_mode_str(dpu_solid_cfg->blend_mode));
	COMPOSER_DEBUG("solid_color BGRA = [0x%x, 0x%x, 0x%x, 0x%x]\n",
			cmps_solid_cfg.color.b, cmps_solid_cfg.color.g,
			cmps_solid_cfg.color.r, cmps_solid_cfg.color.a);
	COMPOSER_DEBUG("dst-[x, y, w, h] = [%u, %u, %u, %u]\n",
			cmps_solid_cfg.dst_pos_rect.x,
			cmps_solid_cfg.dst_pos_rect.y,
			cmps_solid_cfg.dst_pos_rect.w,
			cmps_solid_cfg.dst_pos_rect.h);

	hw_mixer->ops.solid_layer_config(&hw_mixer->hw, &cmps_solid_cfg);
}

static void dpu_crtc_mixer_bg_color_commit(struct dpu_hw_mixer *hw_mixer,
		struct dpu_crtc_state *dpu_cstate)
{
	struct mixer_color_cfg bg_color;

	bg_color.b = ARGB_TO_COMPONENT_B(dpu_cstate->bg_color);
	bg_color.g = ARGB_TO_COMPONENT_G(dpu_cstate->bg_color);
	bg_color.r = ARGB_TO_COMPONENT_R(dpu_cstate->bg_color);
	bg_color.a = ARGB_TO_COMPONENT_A(dpu_cstate->bg_color);

	COMPOSER_DEBUG("bg_color BGRA = [0x%x, 0x%x, 0x%x, 0x%x]\n",
			bg_color.b, bg_color.g, bg_color.r, bg_color.a);

	hw_mixer->ops.bg_color_config(&hw_mixer->hw, &bg_color, CMDLIST_WRITE);
}

static void dpu_crtc_mixer_out_size_commit(struct dpu_hw_mixer *hw_mixer,
		struct dpu_crtc_state *dpu_cstate)
{
	u32 width, height;

	get_crtc_size(dpu_cstate, &width, &height);
	DPU_DEBUG("layer mixer[%d] out size = [%d x %d]\n", hw_mixer->hw.blk_id, width, height);

	hw_mixer->ops.output_size_config(&hw_mixer->hw, width, height, CMDLIST_WRITE);
}

static void dpu_crtc_mixer_commit(struct drm_crtc *crtc)
{
	struct dpu_crtc_state *dpu_cstate;
	struct dpu_plane_state *plane_state;
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_hw_mixer *hw_mixer_bind;
	struct drm_plane *plane = NULL;
	struct dpu_crtc *dpu_crtc;
	u16 i;

	dpu_crtc = to_dpu_crtc(crtc);
	dpu_cstate = to_dpu_crtc_state(crtc->state);
	if (!dpu_cstate) {
		DPU_ERROR("failed to get dpu crtc state\n");
		return;
	}

	hw_mixer = dpu_crtc->hw_mixer;
	if (hw_mixer) {
		hw_mixer->ops.reset(&hw_mixer->hw, CMDLIST_WRITE);

		dpu_crtc_mixer_out_size_commit(hw_mixer, dpu_cstate);
		dpu_crtc_mixer_bg_color_commit(hw_mixer, dpu_cstate);
		if (!!crtc->state->plane_mask && crtc->state->planes_changed) {
			drm_for_each_plane_mask(plane, crtc->dev, crtc->state->plane_mask) {
				plane_state = to_dpu_plane_state(plane->state);
				if (plane_state->layer_side != RIGHT_SIDE)
					dpu_crtc_rdma_layer_commit(hw_mixer, plane, CRTC_LEFT_SIDE);
			}
		}

		dpu_crtc_for_each_side_solid_layer(dpu_cstate->solid_layer, i, LEFT_SIDE)
			dpu_crtc_solid_layer_commit(hw_mixer, dpu_cstate,
					&dpu_cstate->solid_layer.cfg[i], CRTC_LEFT_SIDE);
	}

	hw_mixer_bind = dpu_crtc->hw_mixer_bind;
	if (hw_mixer_bind) {
		hw_mixer_bind->ops.reset(&hw_mixer_bind->hw, CMDLIST_WRITE);

		dpu_crtc_mixer_out_size_commit(hw_mixer_bind, dpu_cstate);
		dpu_crtc_mixer_bg_color_commit(hw_mixer_bind, dpu_cstate);
		if (!!crtc->state->plane_mask && crtc->state->planes_changed) {
			drm_for_each_plane_mask(plane, crtc->dev, crtc->state->plane_mask) {
				plane_state = to_dpu_plane_state(plane->state);
				if (plane_state->layer_side != LEFT_SIDE)
					dpu_crtc_rdma_layer_commit(hw_mixer_bind, plane, CRTC_RIGHT_SIDE);
			}
		}

		dpu_crtc_for_each_side_solid_layer(dpu_cstate->solid_layer, i, RIGHT_SIDE)
			dpu_crtc_solid_layer_commit(hw_mixer_bind, dpu_cstate,
					&dpu_cstate->solid_layer.cfg[i], CRTC_RIGHT_SIDE);
	}
}

static inline bool dpu_crtc_crc_dump_enable(struct drm_crtc *crtc)
{
	struct dpu_drm_device *dpu_dev;
	struct drm_device *drm_dev;
	struct dpu_kms *kms;

	drm_dev = crtc->dev;
	dpu_dev = to_dpu_drm_dev(drm_dev);
	kms = dpu_dev->dpu_kms;

	return kms->crc_dump_enable;
}

static void dpu_crtc_post_pipe_top_commit_common(struct drm_crtc *crtc, bool bind)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc_state *dpu_crtc_state;
	struct drm_crtc_state *crtc_state;
	struct drm_connector *connector;
	struct drm_encoder *encoder;
	struct post_pipe_cfg cfg = {0};
	struct dpu_crtc *dpu_crtc;
	struct dpu_dscw_cfg dscw_cfg = {0};
	struct dpu_dscr_cfg dscr_cfgs[DPU_DSCR_HW_TYPE_MAX] = {0};
	int dsc_id = -1;
	u32 tmg_mask;
	u32 mask;

	dpu_crtc = to_dpu_crtc(crtc);
	crtc_state = crtc->state;
	dpu_crtc_state = to_dpu_crtc_state(crtc_state);
	hw_post_pipe_top = bind ? dpu_crtc->hw_post_pipe_top_bind : dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top) {
		DPU_DEBUG("%s\n", bind ? "no post pipe bind hardware" : "no post pipe hardware");
		return;
	}

	cfg.mixer_id = bind ? dpu_crtc->hw_mixer_bind->hw.blk_id : dpu_crtc->hw_mixer->hw.blk_id;
	cfg.debug_ctrl.crossbar_en = true;
	cfg.debug_ctrl.tpg_tmg_test = GET_TMG_VG_FROM_TPG_ENABLE(g_dpu_tpg_ctrl);
	cfg.use_cmdlist = true;
	cfg.debug_ctrl.crc_en = dpu_crtc_crc_dump_enable(crtc);
	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			cfg.port0_sel = TMG_NONE;
			cfg.port1_sel = TMG_NONE;
			encoder = connector->encoder;
			dsi_encoder_tmg_mask_get(encoder, &tmg_mask);
			if ((tmg_mask & BIT(TMG0_DSI)) && (tmg_mask & BIT(TMG1_DSI))) {
				cfg.port0_sel = TMG0_DSI;
				cfg.port1_sel = TMG1_DSI;
				cfg.sbs_mode = true;
				/* TODO: add dual mipi config in here */
				cfg.debug_ctrl.split_en = true;
			} else if (tmg_mask & BIT(TMG0_DSI)) {
				cfg.port0_sel = TMG0_DSI;
			} else if (tmg_mask & BIT(TMG1_DSI)) {
				cfg.port0_sel = TMG1_DSI;
			} else {
				DPU_ERROR("failed to select dsc port\n");
			}

			cfg.pack_format = dsi_encoder_pack_fmt_get(encoder);
			if (dpu_crtc->hw_dsc && dpu_crtc->dsc_cfg.valid) {
				dsc_id = dpu_crtc->hw_dsc->hw.blk_id;
				cfg.dsc_cfg.valid = true;
				cfg.dsc_cfg.dsc_port0_en = cfg.port0_sel == TMG_NONE ? false : true;
				cfg.dsc_cfg.dsc_port1_en = cfg.port1_sel == TMG_NONE ? false : true;
			}

			DPU_DEBUG("crtc:%d, mixer:%d, dsc_id:%d, port0_sel:%d, port1_sel:%d, pack_format:%d\n",
					drm_crtc_index(crtc), cfg.mixer_id, dsc_id,
					cfg.port0_sel, cfg.port1_sel, cfg.pack_format);

			if (dpu_crtc->source_split_en)
				cfg.debug_ctrl.outctrl_hsize = crtc_state->mode.hdisplay / 2;
			else
				cfg.debug_ctrl.outctrl_hsize = crtc_state->mode.hdisplay;
			cfg.debug_ctrl.outctrl_vsize = crtc_state->mode.vdisplay;

			if (cfg.mixer_id == MIXER_0) {
				dpu_dscr_get_prop_cfg(dscr_cfgs, dpu_crtc_state);
				for (int i = 0; i < DPU_DSCR_HW_TYPE_MAX; i++) {
					dscr_cfgs[i].sbs_mode = cfg.sbs_mode;
					dscr_cfgs[i].dsi_port = cfg.port0_sel;
					dscr_cfgs[i].slc_en = 0;
					dscr_cfgs[i].use_cmdlist = true;
				}
				dpu_dscr_commit(crtc, dscr_cfgs);

				dpu_dscw_get_prop_cfg(&dscw_cfg, dpu_crtc_state);
				dscw_cfg.sbs_mode = cfg.sbs_mode;
				dscw_cfg.use_cmdlist = true;
				dscw_cfg.slc_en = 0;
				dpu_dscw_commit(crtc, &dscw_cfg);
			}
		} else if (connector->connector_type == DRM_MODE_CONNECTOR_DisplayPort) {
			cfg.port0_sel = dp_connector_port_sel(connector);
			cfg.port1_sel = TMG_NONE;
			cfg.pack_format = dp_connector_pack_fmt_get(connector);
			if (dpu_crtc->hw_dsc && dpu_crtc->dsc_cfg.valid) {
				cfg.dsc_cfg.valid = true;
				cfg.pack_format = POSTPIPE_PACK_FMT_DSC_BYTE;
				cfg.dsc_cfg.dsc_port0_en = true;
			}
			cfg.debug_ctrl.outctrl_hsize = crtc_state->mode.hdisplay;
			cfg.debug_ctrl.outctrl_vsize = crtc_state->mode.vdisplay;
		}

		cfg.crop_x = 0;
		cfg.crop_y = dpu_crtc_state->pu_cfg.crop_y;
		/* horizontal partial update disabled */
		cfg.crop_w = crtc_state->mode.hdisplay;
		cfg.crop_h = dpu_crtc_state->pu_cfg.height;
		cfg.crop_en = dpu_crtc_state->pu_cfg.crop_en;

		DPU_DEBUG("crop: enabled %d, x:%d y:%d w:%d h:%d\n", cfg.crop_en,
				cfg.crop_x, cfg.crop_y, cfg.crop_w, cfg.crop_h);

		if (dpu_crtc->platform_ops && dpu_crtc->platform_ops->post_pipe_config)
			dpu_crtc->platform_ops->post_pipe_config(crtc, &cfg);
	}
}

static void dpu_crtc_post_pipe_top_commit(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);

	dpu_crtc_post_pipe_top_commit_common(crtc, false);
	if (dpu_crtc->source_split_en)
		dpu_crtc_post_pipe_top_commit_common(crtc, true);
}

static void dpu_crtc_tpg_config(struct dpu_crtc *dpu_crtc, struct dpu_crtc_state *dpu_crtc_state,
		struct dpu_hw_mixer *hw_mixer, struct tpg_config *cfg)
{
	struct drm_crtc_state *crtc_state;
	unsigned long mixer_feature;
	int tpg_pos;

	tpg_pos = GET_TPG_POSITION(g_dpu_tpg_ctrl);
	mixer_feature = hw_mixer->hw.features;
	crtc_state = &dpu_crtc_state->base;

	if (test_bit(MIXER_PRIMARY, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER0) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_get_pipe_width(dpu_crtc, dpu_crtc_state);
		} else if (tpg_pos == TPG_POS_POSTPQ0) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	} else if (test_bit(MIXER_SECONDARY, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER1) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_get_pipe_width(dpu_crtc, dpu_crtc_state);
		} else if (tpg_pos == TPG_POS_POSTPQ1) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	} else if (test_bit(MIXER_THIRD, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER2) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_crtc_state->lm_width;
		} else if (tpg_pos == TPG_POS_POSTPQ2) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	} else if (test_bit(MIXER_FOURTH, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER3) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_crtc_state->lm_width;
		} else if (tpg_pos == TPG_POS_POSTPQ3) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	} else if (test_bit(MIXER_FIFTH, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER4) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_crtc_state->lm_width;
		} else if (tpg_pos == TPG_POS_POSTPQ4) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	} else if (test_bit(MIXER_SIXTH, &mixer_feature)) {
		if (tpg_pos == TPG_POS_MIXER5) {
			cfg->height = dpu_crtc_state->lm_height;
			cfg->width = dpu_crtc_state->lm_width;
		} else if (tpg_pos == TPG_POS_POSTPQ5) {
			cfg->height = crtc_state->mode.vdisplay;
			cfg->width = crtc_state->mode.hdisplay;
		}
	}

	if (!cfg->height || !cfg->width)
		return;

	cfg->mode_index = GET_TPG_MODE(g_dpu_tpg_ctrl);
	cfg->tpg_enable = GET_TPG_ENABLE(g_dpu_tpg_ctrl);

	if (cfg->tpg_enable && (
			is_dpu_lp_enabled(DPU_LP_TOP_AUTO_CG_ENABLE) ||
			is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE)))
		DPU_ERROR("TPG need disable top clk auto cg & disable sram lp\n");

	dpu_tpg_param_set(cfg, g_dpu_tpg_param);
}

static void dpu_tpg_crtc_enable(struct drm_crtc *crtc)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_crtc *dpu_crtc;
	struct tpg_config cfg = {0};

	if (!g_dpu_tpg_ctrl)
		return;

	dpu_crtc = to_dpu_crtc(crtc);
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);

	dpu_crtc_tpg_config(dpu_crtc, dpu_crtc_state, dpu_crtc->hw_mixer, &cfg);
	dpu_hw_tpg_enable(dpu_crtc->hw_mixer->hw.iomem_base, GET_TPG_POSITION(g_dpu_tpg_ctrl), &cfg);

	if (dpu_crtc->source_split_en) {
		memset(&cfg, 0, sizeof(struct tpg_config));
		dpu_crtc_tpg_config(dpu_crtc, dpu_crtc_state, dpu_crtc->hw_mixer_bind, &cfg);
		dpu_hw_tpg_enable(dpu_crtc->hw_mixer_bind->hw.iomem_base, GET_TPG_POSITION(g_dpu_tpg_ctrl), &cfg);
	}
}

static void dpu_crtc_dsc_update(struct drm_crtc *crtc, struct drm_atomic_state *state)
{
	struct dsi_connector *dsi_connector;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_crtc_state *dpu_cstate;
	struct drm_crtc_state *crtc_state;
	struct dsi_panel_info *panel_info;
	struct dpu_drm_device *dpu_dev;
	struct dpu_crtc *dpu_crtc;
	struct dpu_hw_dsc *dsc;
	u32 old_height;
	u32 pipe_id;

	dpu_crtc = to_dpu_crtc(crtc);
	dsc = dpu_crtc->hw_dsc;
	if (!dsc || !is_pu_area_changed(crtc->state, state))
		return;

	crtc_state = drm_atomic_get_old_crtc_state(state, crtc);
	dpu_cstate = to_dpu_crtc_state(crtc_state);
	old_height = dpu_cstate->pu_cfg.height;

	crtc_state = crtc->state;
	dpu_cstate = to_dpu_crtc_state(crtc_state);
	pipe_id = drm_crtc_index(crtc);
	dpu_dev = to_dpu_drm_dev(crtc->dev);
	pipeline = &dpu_dev->dpu_kms->virt_pipeline[pipe_id];
	if (!pipeline->dsi_connector)
		return;

	dsi_connector = to_dsi_connector(pipeline->dsi_connector);
	panel_info = &dsi_connector->display->panel->panel_info;

	DPU_DEBUG("dsc height changed: %d\n", dpu_cstate->pu_cfg.height);
	dsc->ops.height_set(&dsc->hw, dpu_cstate->pu_cfg.height, panel_info->host_info.sbs_en);

	trace_dpu_crtc_dsc_update("pu_height", (u64)dpu_cstate->pu_cfg.height);
	dpu_virt_pipe_partial_cfg_update(pipeline, old_height, dpu_cstate->pu_cfg.height);
}

static void dpu_crtc_print_commit_info(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_device *drm_dev;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;

	if (!crtc->state)
		return;

	drm_dev = state->dev;
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);
	dpu_crtc = to_dpu_crtc(crtc);

	pipeline = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];
	if ((!pipeline->is_policy_offline && !pipeline->is_hwblur_offline) &&
			(dpu_crtc->print_commit_info_cnt < PRINT_COMMIT_INFO_CNT)) {
		DPU_INFO("[CRTC:%d:%s][frame_no:%llu] pipe %d commit\n",
				crtc->base.id, crtc->name, dpu_crtc_state->frame_no, drm_crtc_index(crtc));
		dpu_crtc->print_commit_info_cnt++;
	}

	if (!pipeline->is_offline && crtc->state->mode_changed) {
		DPU_INFO("[CRTC:%d][frame_no:%llu] new refresh rate is %d(hz)\n",
				crtc->base.id, dpu_crtc_state->frame_no,
				drm_mode_vrefresh(&crtc->state->mode));
	}
}

static void dpu_crtc_atomic_begin(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_crtc *dpu_crtc;
	int index;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);
	dpu_crtc_print_commit_info(crtc, state);

	/*
	 * If you send the display continuously and don't brush the frames,
	 * neither the rdma nor the mixer will match
	 */
	if (is_cont_display_enabled() &&
		(!crtc->state->plane_mask && dpu_crtc_state->solid_layer.count == 0) &&
		need_enable_crtc(crtc->state) && is_dsi_display(crtc->state)) {
		DPU_INFO("cont primary display enable, do not need commit\n");
		return;
	}

	dpu_cmdlist_node_wait_for_sync(dpu_crtc_state->node_id);
	for (index = 0; index < dpu_crtc_state->comp_slice.node_count; index++) {
		if (is_cmdlist_node(dpu_crtc_state->comp_slice.node_id[index]))
			dpu_cmdlist_node_wait_for_sync(dpu_crtc_state->comp_slice.node_id[index]);
	}

	dpu_crtc_mixer_commit(crtc);
	dpu_crtc_post_pipe_top_commit(crtc);
	dpu_tpg_crtc_enable(crtc);

	if (dpu_crtc->postpq) {
		dpu_crtc->postpq->funcs->pipe_init(crtc);
		dpu_crtc->postpq->funcs->commit(crtc);
	}

	dpu_crtc_dsc_update(crtc, state);
}

static void dpu_crtc_atomic_flush(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	unsigned long flags;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return;
	}

	spin_lock_irqsave(&crtc->dev->event_lock, flags);
	if (crtc->state->event) {
		drm_crtc_send_vblank_event(crtc, crtc->state->event);
		crtc->state->event = NULL;
	}
	spin_unlock_irqrestore(&crtc->dev->event_lock, flags);
}

static void dpu_crtc_hw_state_prepare(struct drm_crtc *crtc,
		bool *need_init_dsc)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	power_ctrl = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)].power_ctrl;

	if (need_enable_crtc(crtc->state) ||
			dpu_power_frame_ctrl_need_hw_restore(power_ctrl)) {
		*need_init_dsc = true;
	} else if (need_restore_after_idle(crtc, IDLE_RESTART_ALL_PARTIONS)) {
		*need_init_dsc = true;
	}
}

void dpu_crtc_dsc_cfg_update(struct dpu_kms_module_param *param)
{
	struct drm_atomic_state *state = param->state;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_connector_state *conn_state, *old, *new;
	struct dsi_connector *dsi_connector;
	struct dsi_panel_info *panel_info;
	struct drm_connector *connector;
	struct dsc_caps_src dsc_caps_src;
	struct dsc_parms_priv dsc_parms = {0};
	struct dpu_crtc *dpu_crtc;
	int connector_type;
	int i;

	if (!drm_atomic_crtc_needs_modeset(new_state)
			|| !new_state->enable)
		return;

	dpu_crtc = to_dpu_crtc(crtc);
	if (!dpu_crtc->hw_dsc)
		return;

	connector_type = DRM_MODE_CONNECTOR_Unknown;

	for_each_oldnew_connector_in_state(state, connector, old, new, i) {
		conn_state = new;
		if (!conn_state->crtc || (&dpu_crtc->base != conn_state->crtc))
			continue;

		connector_type = connector->connector_type;
		switch (connector_type) {
		case DRM_MODE_CONNECTOR_DSI:
			dsi_connector = to_dsi_connector(connector);
			panel_info = &dsi_connector->display->panel->panel_info;
			if (panel_info->host_info.dsc_parms.dsc_en) {
				dpu_crtc->hw_dsc->ops.get_caps(&dpu_crtc->hw_dsc->hw, &dsc_caps_src);
				dpu_dsc_get_config(
						&panel_info->host_info.dsc_parms,
						NULL, &dsc_caps_src,
						&dpu_crtc->dsc_cfg);
			} else {
				dpu_crtc->dsc_cfg.valid = false;
			}
			break;
		case DRM_MODE_CONNECTOR_DisplayPort: {
			struct dp_connector *dp_connector;
			struct dp_panel *dp_panel;
			struct dsc_caps_sink *dsc_caps_sink;

			dp_connector = to_dp_connector(connector);
			dp_panel = dp_connector->stream->panel;
			dsc_caps_sink = &dp_panel->sink_caps.dsc_caps;

			dsc_parms.bits_per_component = dp_panel->video_info.bpc;
			dsc_parms.pic_height = dp_panel->video_info.timing.v_active;
			dsc_parms.pic_width = dp_panel->video_info.timing.h_active;

			if (dp_panel->dsc_en) {
				dpu_crtc->hw_dsc->ops.get_caps(&dpu_crtc->hw_dsc->hw, &dsc_caps_src);
				dpu_dsc_get_config(&dsc_parms, dsc_caps_sink, &dsc_caps_src, &dpu_crtc->dsc_cfg);
				if (!dpu_crtc->dsc_cfg.valid)
					DPU_ERROR("failed to get dp dsc config\n");
				dp_panel_preapre_dptx_dsc_config(dp_panel, &dpu_crtc->dsc_cfg);
			} else {
				dpu_crtc->dsc_cfg.valid = false;
			}
			break;
		}
		default:
			DPU_DEBUG("unsupported connector type %u\n",
					connector_type);
			return;
		}
	}
}

void dpu_crtc_dsc_ack_trigger(struct drm_crtc *crtc)
{
	struct drm_crtc_state *crtc_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	struct dpu_crtc *dpu_crtc;
	struct dpu_hw_dsc *hw_dsc;
	struct dsi_panel_info *panel_info;
	enum dsc_ack_trigger_mode trig_mode;
	bool dual_port;
	u32 mask;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_dsc = dpu_crtc->hw_dsc;
	if (!hw_dsc) {
		DPU_ERROR("hw_dsc is NULL\n");
		return;
	}

	crtc_state = crtc->state;
	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			panel_info = &dsi_connector->display->panel->panel_info;

			if (dsi_connector->sw_clr_fail_cnt > 0)
				trig_mode = DSC_ACK_TRIG_BY_INIT;
			else
				trig_mode = DSC_ACK_TRIG_BY_ECW;

			dual_port = panel_info->host_info.sbs_en;
			hw_dsc->ops.ack_trigger(&hw_dsc->hw, dual_port, trig_mode);
			if (dpu_crtc->hw_dsc_bind)
				dpu_crtc->hw_dsc_bind->ops.ack_trigger(
						&dpu_crtc->hw_dsc_bind->hw, dual_port, trig_mode);
		}
	}
}

void dpu_crtc_hw_state_init(struct drm_crtc *crtc)
{
	struct dsi_panel_info *panel_info;
	struct dsi_connector *dsi_connector;
	struct drm_crtc_state *crtc_state;
	struct drm_connector *connector;
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_crtc *dpu_crtc;
	struct dpu_hw_dsc *hw_dsc;
	bool need_init_dsc = false;
	bool dual_port;
	u32 mask;

	crtc_state = crtc->state;
	dpu_crtc = to_dpu_crtc(crtc);
	hw_mixer = dpu_crtc->hw_mixer;

	dpu_crtc_hw_state_prepare(crtc, &need_init_dsc);

	if (hw_mixer)
		hw_mixer->ops.enable(&hw_mixer->hw, true);

	if (dpu_crtc->hw_mixer_bind)
		dpu_crtc->hw_mixer_bind->ops.enable(&dpu_crtc->hw_mixer_bind->hw, true);

	if (need_init_dsc) {
		hw_dsc = dpu_crtc->hw_dsc;
		if (!hw_dsc)
			return;

		for_each_connector_per_crtc(connector, crtc_state, mask) {
			if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
				dsi_connector = to_dsi_connector(connector);
				panel_info = &dsi_connector->display->panel->panel_info;

				dual_port = panel_info->host_info.sbs_en;
				if (dpu_crtc->dsc_cfg.valid && !is_cont_display_enabled()) {
					hw_dsc->ops.enable(&hw_dsc->hw, &dpu_crtc->dsc_cfg, dual_port);
					if (dpu_crtc->hw_dsc_bind)
						dpu_crtc->hw_dsc_bind->ops.enable(&dpu_crtc->hw_dsc_bind->hw, &dpu_crtc->dsc_cfg, dual_port);
				}
			} else if (connector->connector_type == DRM_MODE_CONNECTOR_DisplayPort) {
				if (dpu_crtc->dsc_cfg.valid)
					hw_dsc->ops.enable(&hw_dsc->hw, &dpu_crtc->dsc_cfg, false);
			}
		}
	}
}

static void dpu_crtc_atomic_enable(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	struct dpu_crtc *dpu_crtc;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	if (!dpu_crtc || !dpu_crtc->hw_mixer) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", dpu_crtc, dpu_crtc->hw_mixer);
		return;
	}

	drm_crtc_vblank_on(crtc);

	DPU_DEBUG("connectors_changed %d, mode_changed %d, active_changed %d\n",
			crtc->state->connectors_changed,
			crtc->state->mode_changed,
			crtc->state->active_changed);

	if (!crtc->state->active_changed)
		return;

	dpu_crtc_hw_vsync_activate(crtc);
}

static void dpu_crtc_atomic_disable(struct drm_crtc *crtc,
		struct drm_atomic_state *state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct drm_crtc_state *crtc_state;
	struct drm_connector *connector;
	struct dpu_crtc *dpu_crtc;
	struct dpu_hw_mixer *hw_mixer;
	unsigned long flags;
	u32 mask;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return;
	}

	crtc_state = crtc->state;
	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_mixer = dpu_crtc->hw_mixer;

	drm_crtc_vblank_off(crtc);

	spin_lock_irqsave(&crtc->dev->event_lock, flags);
	if (crtc->state->event) {
		drm_crtc_send_vblank_event(crtc, crtc->state->event);
		crtc->state->event = NULL;
	}
	spin_unlock_irqrestore(&crtc->dev->event_lock, flags);

	DPU_DEBUG("connectors_changed %d, mode_changed %d, active_changed %d\n",
			crtc->state->connectors_changed,
			crtc->state->mode_changed,
			crtc->state->active_changed);

	if (!crtc->state->active_changed)
		return;

	if (hw_mixer)
		hw_mixer->ops.reset(&hw_mixer->hw, CMDLIST_WRITE);

	for_each_connector_per_crtc(connector, crtc->state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DisplayPort) {
			if (dpu_crtc->hw_dsc && dpu_crtc->dsc_cfg.valid)
				dpu_crtc->hw_dsc->ops.disable(&dpu_crtc->hw_dsc->hw);
		}
	}

	dpu_crtc->print_commit_info_cnt = 0;
	dpu_crtc->type = DPU_CRTC_NONE;
	dpu_crtc_state->lm_width = 0;
	dpu_crtc_state->lm_height = 0;
	dpu_crtc_state->keep_power_on = 0;
	if (dpu_crtc->postpq)
		dpu_crtc->postpq->funcs->clear(crtc, crtc_state);
	else
		DPU_ERROR("dpu_crtc->postpq is null");
}

static struct drm_crtc_state *dpu_crtc_atomic_duplicate_state(
		struct drm_crtc *crtc)
{
	struct dpu_crtc_state *new_state, *old_state;

	if (!crtc || !crtc->state) {
		DPU_ERROR("invalid parameters, %pK\n", crtc);
		return NULL;
	}

	old_state = to_dpu_crtc_state(crtc->state);

	new_state = kzalloc(sizeof(*new_state), GFP_KERNEL);
	if (!new_state)
		return NULL;

	__drm_atomic_helper_crtc_duplicate_state(crtc, &new_state->base);

	new_state->mixer_need_update = false;
	new_state->lm_width = old_state->lm_width;
	new_state->lm_height = old_state->lm_height;
	new_state->type = old_state->type;
	new_state->keep_power_on = old_state->keep_power_on;
	new_state->pu_cfg = old_state->pu_cfg;
	new_state->wb_info.value = old_state->wb_info.value;
	new_state->wb_rv_info.value = old_state->wb_rv_info.value;
	new_state->bg_color = old_state->bg_color;
	new_state->rch_mask = old_state->rch_mask;
	new_state->expected_present_time = old_state->expected_present_time;
	new_state->bl_level = old_state->bl_level;
	new_state->bl_changed = old_state->bl_changed;

	return &new_state->base;
}

static void dpu_crtc_atomic_destroy_state(struct drm_crtc *crtc,
		struct drm_crtc_state *state)
{
	struct dpu_crtc_state *dpu_state;
	struct dpu_crtc *dpu_crtc;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return;
	}
	dpu_crtc = to_dpu_crtc(crtc);
	dpu_state = to_dpu_crtc_state(state);
	COMPOSER_DEBUG("frame no:%llu\n", dpu_state->frame_no);

	if (is_cmdlist_node(dpu_state->node_id) &&
			is_cmdlist_node_unused(dpu_state->node_id) &&
			!dpu_state->is_usr_node)
		cmdlist_node_delete(dpu_state->node_id);

	if (dpu_state->dscw_blob_ptr) {
		drm_property_blob_put(dpu_state->dscw_blob_ptr);
		dpu_state->dscw_blob_ptr = NULL;
	}
	if (dpu_state->dscr_blob_ptr) {
		drm_property_blob_put(dpu_state->dscr_blob_ptr);
		dpu_state->dscr_blob_ptr = NULL;
	}

	if (dpu_crtc->postpq)
		dpu_crtc->postpq->funcs->destroy_state(crtc, state);

	__drm_atomic_helper_crtc_destroy_state(state);

	kfree(dpu_state);
	dpu_state = NULL;
}

static void dpu_crtc_destroy(struct drm_crtc *crtc)
{
	struct dpu_crtc_event *event, *tmp;
	struct dpu_crtc *dpu_crtc;

	if (!crtc) {
		DPU_ERROR("invalid parameters %pK\n", crtc);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);

	/* Free event nodes; framework handles handle cleanup in ctx_deinit */
	list_for_each_entry_safe(event, tmp, &dpu_crtc->event_list, head) {
		list_del(&event->head);
		kfree(event);
	}

	flush_workqueue(dpu_crtc->event_wq);
	destroy_workqueue(dpu_crtc->event_wq);
	dpu_crtc_color_postpq_deinit(crtc);

	drm_crtc_cleanup(crtc);

	kfree(dpu_crtc);
}

static void dpu_crtc_reset(struct drm_crtc *crtc)
{
	struct dpu_crtc_state *new_state;
	struct dpu_crtc *dpu_crtc;

	if (!crtc) {
		DPU_ERROR("invalid parameters, %pK\n", crtc);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);

	if (crtc->state) {
		dpu_crtc_atomic_destroy_state(crtc, crtc->state);
		crtc->state = NULL;
	}

	new_state = kzalloc(sizeof(*new_state), GFP_KERNEL);
	if (!new_state)
		return;

	new_state->mixer_need_update = false;
	new_state->bl_level = 0;
	new_state->bl_changed = false;

	__drm_atomic_helper_crtc_reset(crtc, &new_state->base);
}

static int dpu_crtc_enable_vblank(struct drm_crtc *crtc)
{
	return 0;
}

static void dpu_crtc_disable_vblank(struct drm_crtc *crtc)
{
	/* Do Nothing */
}

static int dpu_crtc_set_solid_layer(struct drm_crtc *crtc,
		struct dpu_crtc_state *state,
		void __user *user_ptr)
{
	struct dpu_solid_layer solid_layer;

	if (!user_ptr) {
		DPU_ERROR("invalid user pointer\n");
		return -EINVAL;
	}

	if (copy_from_user(&solid_layer, user_ptr, sizeof(solid_layer))) {
		DPU_ERROR("failed to copy solid layer\n");
		return -EINVAL;
	}

	if (solid_layer.count > MAX_DPU_SOLID_LAYER_COUNT) {
		DPU_ERROR("invalid solid layer count %u\n", solid_layer.count);
		return -EINVAL;
	}

	memcpy(&state->solid_layer, &solid_layer, sizeof(solid_layer));

	if (solid_layer.count)
		state->mixer_need_update = true;

	return 0;
}

static int dpu_crtc_set_composer_slice_info(struct drm_crtc *crtc,
		struct dpu_crtc_state *state, uint64_t value)
{
	struct composer_slice_node_info comp_slice_info;
	void __user *user_ptr = (void __user *)(uintptr_t)value;

	if (!user_ptr) {
		DPU_ERROR("invalid user pointer\n");
		return -EINVAL;
	}

	if (copy_from_user(&comp_slice_info, user_ptr, sizeof(comp_slice_info))) {
		DPU_ERROR("failed to copy comp slice info\n");
		return -EINVAL;
	}

	if (comp_slice_info.node_count > MAX_STRIPE_COUNT) {
		DPU_ERROR("invalid slice node count %llu\n", comp_slice_info.node_count);
		return -EINVAL;
	}

	memcpy(&state->comp_slice, &comp_slice_info, sizeof(comp_slice_info));
	return 0;
}

static int get_drm_property_blob_from_id(struct drm_device *dev, struct drm_property_blob **blob,
		uint64_t blob_id, ssize_t expected_size)
{
	struct drm_property_blob *new_blob = NULL;

	new_blob = drm_property_lookup_blob(dev, blob_id);
	if (new_blob == NULL) {
		DPU_ERROR("cannot find blob ID %llu\n", blob_id);
		return -EINVAL;
	}

	if (expected_size > 0 && new_blob->length != expected_size) {
		DPU_ERROR("[BLOB:%d] length %zu different from expected %zu\n",
				new_blob->base.id, new_blob->length, expected_size);
		drm_property_blob_put(new_blob);
		return -EINVAL;
	}

	if (*blob)
		drm_property_blob_put(*blob);
	*blob = new_blob;

	return 0;
}

static int dpu_crtc_atomic_set_property(struct drm_crtc *crtc,
		struct drm_crtc_state *state,
		struct drm_property *property,
		uint64_t val)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_crtc *dpu_crtc;
	int ret = -EINVAL;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return -EINVAL;
	}

	dpu_crtc_state = to_dpu_crtc_state(state);
	dpu_crtc = to_dpu_crtc(crtc);

	if (property == dpu_crtc->frame_number_prop) {
		dpu_crtc_state->frame_no = val;
	} else if (property == dpu_crtc->ext_state_prop) {
		struct dpu_crtc_ext_state tmp;

		if (copy_from_user(&tmp, u64_to_user_ptr(val), sizeof(tmp))) {
			DPU_ERROR("copy_from_user crtc_ext_state failed\n");
			return -EFAULT;
		}
		/* fan out to legacy fields so commit path keeps working */
		dpu_crtc_state->bg_color = tmp.bg_color & FMT_ARGB_VALUE_MASK;
		if (dpu_crtc_state->bg_color)
			dpu_crtc_state->mixer_need_update = true;
		dpu_crtc_state->lm_width = tmp.lm_width;
		dpu_crtc_state->lm_height = tmp.lm_height;
		dpu_crtc_state->pu_cfg.value = tmp.pu_cfg;
		if (tmp.mixer_type >= DPU_MIXER_MAX) {
			DPU_ERROR("invalid mixer_type %u\n", tmp.mixer_type);
			return -EINVAL;
		}
		dpu_crtc_state->type = tmp.mixer_type;
		dpu_crtc_state->keep_power_on = tmp.keep_power_on;
		dpu_crtc_state->wb_rv_info.value = tmp.wb_rv_info;
		dpu_crtc_state->expected_present_time = tmp.expected_present_time;
	} else if (property == dpu_crtc->solid_layer_prop) {
		ret = dpu_crtc_set_solid_layer(crtc, dpu_crtc_state,
				(void __user *)(uintptr_t)val);
		if (ret) {
			DPU_ERROR("failed to set solid layer, ret %d\n", ret);
			return ret;
		}
	} else if (property == dpu_crtc->dscw_blob_prop) {
		ret = get_drm_property_blob_from_id(crtc->dev, &dpu_crtc_state->dscw_blob_ptr,
				val, dpu_crtc->dscw_blob_size);
		if (ret) {
			DPU_ERROR("failed to set dscw_blob_prop, ret %d\n", ret);
			return ret;
		}
	} else if (property == dpu_crtc->dscr_blob_prop) {
		ret = get_drm_property_blob_from_id(crtc->dev, &dpu_crtc_state->dscr_blob_ptr,
				val, dpu_crtc->dscr_blob_size);
		if (ret) {
			DPU_ERROR("failed to set dscr_blob_prop, ret %d\n", ret);
			return ret;
		}
	} else if (property == dpu_crtc->present_fence_ptr_prop) {
		dpu_crtc_state->present_fence_ptr = val;
	} else if (property == dpu_crtc->release_fence_ptr_prop) {
		dpu_crtc_state->release_fence_ptr = val;
	} else if (property == dpu_crtc->cmdlist_node_prop) {
		dpu_crtc_state->node_id = val;
		dpu_crtc_state->is_usr_node = is_cmdlist_node(val);
	} else if (property == dpu_crtc->wb_info_prop) {
		dpu_crtc_state->wb_info.value = val;
	} else if (property == dpu_crtc->comp_slice_prop) {
		if (dpu_crtc_set_composer_slice_info(crtc, dpu_crtc_state, val))
			return -EINVAL;
	} else if (property == dpu_crtc->async_off_prop) {
		dpu_crtc_state->async_off_enable = val;
	} else if (property == dpu_crtc->bl_prop) {
		dpu_crtc_state->bl_level = (u32)val;
		dpu_crtc_state->bl_changed = true;
	} else {
		if (dpu_crtc->postpq)
			ret = dpu_crtc->postpq->funcs->set_property(crtc,
				state, property, val);
		if (ret) {
			DPU_ERROR("unknown property %s\n", property->name);
			return -EINVAL;
		}
	}

	DPU_PROPERTY_DEBUG("set property %s: %llu\n", property->name, val);

	return 0;
}

static int dpu_crtc_atomic_get_property(struct drm_crtc *crtc,
		const struct drm_crtc_state *state,
		struct drm_property *property,
		uint64_t *val)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_crtc *dpu_crtc;
	int ret = -EINVAL;

	if (!crtc || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", crtc, state);
		return -EINVAL;
	}

	dpu_crtc_state = to_dpu_crtc_state(state);
	dpu_crtc = to_dpu_crtc(crtc);

	if (property == dpu_crtc->frame_number_prop) {
		*val = dpu_crtc_state->frame_no;
	} else if (property == dpu_crtc->ext_state_prop) {
		*val = 0;
	} else if (property == dpu_crtc->solid_layer_prop) {
		*val = 0;
	} else if (property == dpu_crtc->present_fence_ptr_prop) {
		*val = 0;
	} else if (property == dpu_crtc->release_fence_ptr_prop) {
		*val = 0;
	} else if (property == dpu_crtc->dscw_blob_prop) {
		*val = dpu_crtc_state->dscw_blob_ptr ?
				dpu_crtc_state->dscw_blob_ptr->base.id : 0;
	} else if (property == dpu_crtc->dscr_blob_prop) {
		*val = dpu_crtc_state->dscr_blob_ptr ?
				dpu_crtc_state->dscr_blob_ptr->base.id : 0;
	} else if (property == dpu_crtc->cmdlist_node_prop) {
		*val = dpu_crtc_state->node_id;
	} else if (property == dpu_crtc->wb_info_prop) {
		*val = 0;
	} else if (property == dpu_crtc->comp_slice_prop) {
		*val = 0;
	} else if (property == dpu_crtc->async_off_prop) {
		*val = 0;
	} else if (property == dpu_crtc->bl_prop) {
		*val = dpu_crtc_state->bl_level;
	} else {
		if (dpu_crtc->postpq)
			ret = dpu_crtc->postpq->funcs->get_property(crtc, property, val);

		if (ret) {
			DPU_ERROR("unknown property %s\n", property->name);
			return -EINVAL;
		}
	}

	DPU_PROPERTY_DEBUG("get property %s: %lld\n", property->name, *val);
	return 0;
}

static struct drm_property *dpu_crtc_create_range_property(struct drm_crtc *crtc,
		char *name, uint64_t min, uint64_t max)
{
	struct drm_property *prop;

	prop = drm_property_create_range(crtc->dev, 0,
			name, min, max);
	if (!prop)
		return NULL;

	drm_object_attach_property(&crtc->base, prop, 0);
	return prop;
}

static int dpu_crtc_create_properties(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;

	if (!crtc) {
		DPU_ERROR("invalid parameters, %pK\n", crtc);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);

	dpu_crtc->ext_state_prop = dpu_crtc_create_range_property(crtc,
			"crtc_ext_state", 0, U64_MAX);
	if (!dpu_crtc->ext_state_prop)
		return -ENOMEM;

	dpu_crtc->solid_layer_prop = dpu_crtc_create_range_property(crtc,
			"solid_layer", 0, U64_MAX);
	if (!dpu_crtc->solid_layer_prop)
		return -ENOMEM;

	dpu_crtc->frame_number_prop = dpu_crtc_create_range_property(crtc,
			"DPU_CRTC_FRAME_NUMBER", 0, U64_MAX);
	if (!dpu_crtc->frame_number_prop)
		return -ENOMEM;

	dpu_crtc->present_fence_ptr_prop = dpu_crtc_create_range_property(crtc,
			"present_fence_ptr", 0, U64_MAX);
	if (!dpu_crtc->present_fence_ptr_prop)
		return -ENOMEM;

	dpu_crtc->release_fence_ptr_prop = dpu_crtc_create_range_property(crtc,
			"release_fence_ptr", 0, U64_MAX);
	if (!dpu_crtc->release_fence_ptr_prop)
		return -ENOMEM;

	if (dpu_dscw_create_blob_properties(crtc, dpu_crtc))
		return -ENOMEM;

	if (dpu_dscr_create_blob_properties(crtc, dpu_crtc))
		return -ENOMEM;

	dpu_crtc->cmdlist_node_prop = dpu_crtc_create_range_property(crtc,
			"cmdlist_node_id", 0, S64_MAX);
	if (!dpu_crtc->cmdlist_node_prop) {
		DPU_ERROR("crtc cmdlist_node_id property create failed\n");
		return -ENOMEM;
	}

	dpu_crtc->wb_info_prop = dpu_crtc_create_range_property(crtc,
			"dpu_wb_info", 0, U64_MAX);
	if (!dpu_crtc->wb_info_prop) {
		DPU_ERROR("crtc dpu_wb_info property create failed\n");
		return -ENOMEM;
	}

	dpu_crtc->comp_slice_prop = dpu_crtc_create_range_property(crtc,
			"slice_cmdlist_node_id", 0, U64_MAX);
	if (!dpu_crtc->comp_slice_prop) {
		DPU_ERROR("crtc slice_cmdlist_node_id property create failed\n");
		return -ENOMEM;
	}

	dpu_crtc->async_off_prop = dpu_crtc_create_range_property(crtc,
			"dpu_async_off", 0, 1);
	if (!dpu_crtc->async_off_prop)
		return -ENOMEM;

	dpu_crtc->bl_prop = dpu_crtc_create_range_property(crtc,
			"brightness_level", 0, DSI_BL_LEVEL_MAX);
	if (!dpu_crtc->bl_prop) {
		DPU_ERROR("crtc brightness_level property create failed\n");
		return -ENOMEM;
	}

	return 0;
}

static const struct drm_crtc_helper_funcs dpu_crtc_helper_funcs = {
	.atomic_check = dpu_crtc_atomic_check,
	.atomic_begin = dpu_crtc_atomic_begin,
	.atomic_flush = dpu_crtc_atomic_flush,
	.atomic_enable = dpu_crtc_atomic_enable,
	.atomic_disable = dpu_crtc_atomic_disable,
};

static const struct drm_crtc_funcs dpu_crtc_funcs = {
	.set_config = drm_atomic_helper_set_config,
	.page_flip = drm_atomic_helper_page_flip,
	.destroy = dpu_crtc_destroy,
	.reset = dpu_crtc_reset,
	.enable_vblank = dpu_crtc_enable_vblank,
	.disable_vblank = dpu_crtc_disable_vblank,
	.atomic_duplicate_state = dpu_crtc_atomic_duplicate_state,
	.atomic_destroy_state = dpu_crtc_atomic_destroy_state,
	.atomic_set_property = dpu_crtc_atomic_set_property,
	.atomic_get_property = dpu_crtc_atomic_get_property,
};

static void dpu_crtc_event_work_handler(struct work_struct *work)
{
	struct dpu_crtc_event_work *event_work;
	struct dpu_crtc *dpu_crtc;

	if (!work) {
		DPU_ERROR("invalid work\n");
		return;
	}

	event_work = container_of(work, struct dpu_crtc_event_work, work);
	dpu_crtc = event_work->dpu_crtc;
	if (!dpu_crtc)
		return;

	if (event_work->cb)
		event_work->cb(&dpu_crtc->base);

	kfree(event_work);
}

void dpu_crtc_intr_event_queue(struct drm_crtc *crtc,
		void (*func)(struct drm_crtc *crtc))
{
	struct dpu_crtc_event_work *event_work;
	struct dpu_crtc *dpu_crtc;

	if (!crtc)
		return;

	event_work = kzalloc(sizeof(*event_work), GFP_ATOMIC);
	if (!event_work) {
		DPU_ERROR("failed to alloc intr event\n");
		return;
	}
	dpu_crtc = to_dpu_crtc(crtc);

	event_work->dpu_crtc = dpu_crtc;
	event_work->cb = func;
	INIT_WORK(&event_work->work, dpu_crtc_event_work_handler);

	queue_work(dpu_crtc->event_wq, &event_work->work);
}

static inline bool dpu_pre_crc_dump_enable(struct dpu_plane *dpu_plane)
{
	struct dpu_color *colorp = NULL;
	bool pre_crc_dump_enable;

	if (dpu_plane == NULL)
		return false;

	colorp = dpu_plane->color->color_private;
	pre_crc_dump_enable = colorp->pre_color.crc_event.enable;
	return pre_crc_dump_enable;
}

static void __maybe_unused dpu_pre_pipe_dump_crc(struct dpu_crtc *dpu_crtc)
{
	struct dpu_hw_prepipe_top *pipe_top;
	struct drm_crtc *crtc = &dpu_crtc->base;
	struct dpu_plane *dpu_plane = NULL;
	struct drm_plane *plane = NULL;
	struct dpu_color *colorp = NULL;

	if (!!crtc->state->plane_mask && crtc->state->planes_changed) {
		drm_atomic_crtc_for_each_plane(plane, crtc) {
			dpu_plane = to_dpu_plane(plane);
			colorp = dpu_plane->color->color_private;
			if (!dpu_pre_crc_dump_enable(dpu_plane))
				return;

			pipe_top = colorp->pre_color.hw_prepipe_top;
			if (pipe_top == NULL) {
				DPU_DEBUG("pipe_top is nullptr\n");
				return;
			}

			pipe_top->ops.get_crc_data(&pipe_top->hw, NULL);
		}
	}
}

static void __maybe_unused dpu_post_pipe_dump_crc(struct dpu_crtc *dpu_crtc)
{
	struct dpu_hw_post_pipe_top *pipe_top;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_drm_device *dpu_dev;
	struct drm_device *drm_dev;
	struct dpu_kms *kms;
	int pipe;

	if (!(dpu_crtc_crc_dump_enable(&dpu_crtc->base)))
		return;

	pipe = drm_crtc_index(&dpu_crtc->base);
	drm_dev = dpu_crtc->base.dev;
	dpu_dev = to_dpu_drm_dev(drm_dev);
	kms = dpu_dev->dpu_kms;
	pipeline = &kms->virt_pipeline[pipe];
	pipe_top = dpu_crtc->hw_post_pipe_top;
	pipeline->post_pipe_crc_value = pipe_top->ops.crc_dump(&pipe_top->hw, false);
}

/*
 * Every time primary panel power on, the first VSYNC_CALIBRATE_NUM frames use software vsync,
 * and align both software and hardware vsync simultaneously.
 * After VSYNC_CALIBRATE_NUM frames, use hardware vsync.
 * If hardware vsync is not available (set to 0), then use software vsync instead.
 * (HW Constraints: hw vsync timestamp will clear when tmg disable)
 */
u64 get_calibrated_vsync_timestamp(struct drm_crtc *crtc)
{
	struct dsi_connector_state *dsi_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_connector;
	u64 hw_time, sw_time;
	static u64 diff_max;
	u32 current_power_mode, new_power_mode;

	sw_time = ktime_to_ns(ktime_get());
	drm_connector = dsi_connector_get_from_crtc_state(crtc->state);
	if (!drm_connector || !drm_connector->state) {
		DPU_DEBUG("get drm_connector failed\n");
		return sw_time;
	}

	if (drm_connector->connector_type != DRM_MODE_CONNECTOR_DSI)
		return sw_time;

	dsi_connector = to_dsi_connector(drm_connector);
	dsi_state = to_dsi_connector_state(drm_connector->state);
	current_power_mode = dsi_connector->current_power_mode;
	new_power_mode = dsi_state->power_mode;
	/* the vsync calibration request may be triggered while ESD recovery is in progress */
	if (current_power_mode == DPU_POWER_MODE_DOZE_SUSPEND ||
			current_power_mode == DPU_POWER_MODE_OFF ||
			new_power_mode == DPU_POWER_MODE_DOZE_SUSPEND ||
			new_power_mode == DPU_POWER_MODE_OFF) {
		DPU_DEBUG("crtc %d, failed to calibration vsync, current power mode: %s, new power mode: %s\n",
				drm_crtc_index(crtc),
				get_dpu_power_mode_name(current_power_mode),
				get_dpu_power_mode_name(new_power_mode));
		return sw_time;
	}

	hw_time = dsi_display_timestamp_get(dsi_connector->display);
	/* get the timestamp closest to true vsync timestamp */
	if (g_need_calib_vsync_count > 0) {
		g_need_calib_vsync_count--;

		if ((hw_time > sw_time) && (hw_time - sw_time > diff_max)) {
			diff_max = hw_time - sw_time;
			DPU_ISR_DEBUG("soc:%lld hw:%lld sw:%lld diff:%llu\n",
					xr_timestamp_gettime(), hw_time, sw_time, diff_max);
		}
		return sw_time;
	}

	return (hw_time == 0) ? sw_time : hw_time - diff_max;
}

static void dpu_crtc_vsync_event(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;
	struct dpu_drm_event_notify event;
	s64 timestamp;

	dpu_crtc = to_dpu_crtc(crtc);
	timestamp = atomic64_read(&dpu_crtc->vsync_timestamp);

	DPU_ISR_DEBUG("crtc %d, VSYNC TIMESTAMP :%lld\n",
		drm_crtc_index(crtc), timestamp);

	event.type = DRM_PRIVATE_EVENT_VSYNC;
	event.length = sizeof(timestamp);
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;

	dpu_drm_event_notify(crtc->dev, &event, (u8 *)(&timestamp));
}

static void dpu_event_irq_callback(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_crtc_event *crtc_event = handler->data;

	if (!crtc_event) {
		DPU_ISR_DEBUG("crtc_event is null\n");
		return;
	}

	if (crtc_event->cb)
		crtc_event->cb(intr_pipe->crtc);
}

static int dpu_crtc_vsync_event_cb(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;
	s64 vsync_timestamp;

	dpu_crtc = to_dpu_crtc(crtc);

	vsync_timestamp = get_calibrated_vsync_timestamp(crtc);
	if (vsync_timestamp > 0) {
		atomic64_set(&dpu_crtc->vsync_timestamp, vsync_timestamp);
		dpu_crtc_intr_event_queue(crtc, dpu_crtc_vsync_event);
	}

	return 0;
}

static int dpu_crtc_vsync_event_enable(struct drm_crtc *crtc, bool enable, void *event)
{
	DPU_DEBUG("vsync enable : %u\n", enable);
	return dpu_crtc_event_irq_toggle(crtc, event, enable);
}

static int dpu_crtc_vsync_event_init(struct drm_crtc *crtc, struct dpu_crtc_event *event)
{
	if (!crtc || !event)
		return -EINVAL;

	switch (event->event_type) {
	case DRM_PRIVATE_EVENT_VSYNC:
		strscpy(event->event_irq_name, "vsync", sizeof(event->event_irq_name));
		event->cb = dpu_crtc_vsync_event_cb;
		event->enable = dpu_crtc_vsync_event_enable;
		break;
	default:
		DPU_WARN("unknow type %d", event->event_type);
		return -ENOENT;
	}

	return 0;
}

int dpu_crtc_event_irq_toggle(struct drm_crtc *crtc,
		struct dpu_crtc_event *event, bool enable)
{
	struct dpu_crtc *dpu_crtc = to_dpu_crtc(crtc);
	enum dpu_intr_type intr_type;
	unsigned long flags;
	int ret;

	if (!event->irq_handle)
		return 0;

	spin_lock_irqsave(&dpu_crtc->event_lock, flags);
	if (enable) {
		ret = dpu_intr_type_get(crtc, &intr_type);
		if (ret) {
			/* hw_mixer not ready, mark pending for screen-on */
			event->pending_enable = true;
			spin_unlock_irqrestore(&dpu_crtc->event_lock, flags);
			return 0;
		}
		ret = dpu_interrupt_enable(event->irq_handle, intr_type);
		if (ret) {
			DPU_WARN("event 0x%x irq enable failed, intr_type %d, ret %d\n",
					event->event_type, intr_type, ret);
			spin_unlock_irqrestore(&dpu_crtc->event_lock, flags);
			return ret;
		}
		event->pending_enable = false;
	} else {
		event->pending_enable = false;
		dpu_interrupt_disable(event->irq_handle);
	}
	spin_unlock_irqrestore(&dpu_crtc->event_lock, flags);

	return 0;
}


void dpu_crtc_flush_pending_event_irqs(struct drm_crtc *crtc,
		enum dpu_intr_type intr_type)
{
	struct dpu_crtc *dpu_crtc;
	struct dpu_crtc_event *event;
	unsigned long flags;

	if (!crtc)
		return;

	dpu_crtc = to_dpu_crtc(crtc);

	spin_lock_irqsave(&dpu_crtc->event_lock, flags);
	list_for_each_entry(event, &dpu_crtc->event_list, head) {
		if (event->active && event->pending_enable && event->irq_handle) {
			dpu_interrupt_enable(event->irq_handle, intr_type);
			event->pending_enable = false;
		}
	}
	spin_unlock_irqrestore(&dpu_crtc->event_lock, flags);
}

static struct dpu_crtc_event *dpu_crtc_event_create(struct drm_crtc *crtc,
		u32 event_type)
{
	struct dpu_crtc_event *event;
	int ret = 0;

	event = kzalloc(sizeof(*event), GFP_KERNEL);
	if (!event) {
		DPU_ERROR("failed to alloc event 0x%x\n", event_type);
		return NULL;
	}
	event->event_type = event_type;

	switch (event_type) {
	case DRM_PRIVATE_EVENT_POST_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_LPUS:
	case DRM_PRIVATE_EVENT_POST_LPUS_V1:
	case DRM_PRIVATE_EVENT_POST_LM_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1:
	case DRM_PRIVATE_EVENT_POST_INSPECT:
	case DRM_PRIVATE_EVENT_VCHN0_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN1_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN2_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN3_HISTOGRAM:
	case DRM_PRIVATE_EVENT_PRE_LTM:
	case DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT:
		ret = dpu_color_pq_event_init(crtc, event);
		break;
	case DRM_PRIVATE_EVENT_VSYNC:
		ret = dpu_crtc_vsync_event_init(crtc, event);
		break;
	case DRM_PRIVATE_EVENT_TUI:
		ret = dpu_tui_event_init(crtc, event);
		break;
	default:
		break;
	}

	if (ret)
		DPU_DEBUG("event 0x%x init skipped on this platform, ret %d\n", event_type, ret);

	return event;
}

int dpu_crtc_event_enable(struct drm_crtc *crtc,
		u32 event_type, bool enable)
{
	struct dpu_crtc *dpu_crtc = to_dpu_crtc(crtc);
	struct dpu_crtc_event *event;
	unsigned long flags;
	bool found = false;
	int ret = 0;

	spin_lock_irqsave(&dpu_crtc->event_lock, flags);
	list_for_each_entry(event, &dpu_crtc->event_list, head) {
		if (event->event_type == event_type) {
			found = true;
			break;
		}
	}
	spin_unlock_irqrestore(&dpu_crtc->event_lock, flags);

	if (!found) {
		DPU_ERROR("unknown event type 0x%x\n", event_type);
		return -EINVAL;
	}

	if (enable) {
		if (event->active)
			return 0;  /* idempotent */
		if (event->enable) {
			ret = event->enable(crtc, true, event);
			if (ret) {
				DPU_WARN("event 0x%x enable failed, ret %d\n",
						event_type, ret);
				return ret;
			}
		}
		event->active = true;
	} else {
		if (!event->active)
			return 0;  /* idempotent */
		if (event->enable)
			ret = event->enable(crtc, false, event);
		event->active = false;
	}

	EVENT_DEBUG("%s event 0x%x\n", enable ? "enable" : "disable", event_type);
	return ret;
}

struct drm_crtc *dpu_crtc_init(struct drm_device *drm_dev,
		struct drm_plane *primary)
{
	struct dpu_intr_context *intr_ctx;
	struct dpu_crtc_event *event, *tmp;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	char name[64];
	int ret;
	u32 i;

	DPU_DEBUG("crtc init\n");

	dpu_crtc = kzalloc(sizeof(*dpu_crtc), GFP_KERNEL);
	if (!dpu_crtc)
		return ERR_PTR(-ENOMEM);

	ret = dpu_crtc_register_platform_ops(&dpu_crtc->base);
	if (ret) {
		DPU_ERROR("failed to register platform ops\n");
		goto error;
	}

	ret = drm_crtc_init_with_planes(drm_dev, &dpu_crtc->base,
			primary, NULL, &dpu_crtc_funcs, NULL);
	if (ret) {
		DPU_ERROR("failed to init crtc, ret %d\n", ret);
		goto error;
	}

	drm_crtc_helper_add(&dpu_crtc->base, &dpu_crtc_helper_funcs);

	ret = dpu_crtc_create_properties(&dpu_crtc->base);
	if (ret) {
		DPU_ERROR("failed to create crtc properties, ret %d\n", ret);
		goto error_crtc;
	}

	ret = dpu_crtc_color_postpq_init(&dpu_crtc->base);
	if (ret) {
		DPU_ERROR("failed to init color postpq, ret %d\n", ret);
		goto error_crtc;
	}

	if (dpu_crtc->postpq)
		dpu_crtc->postpq->funcs->create_properties(&dpu_crtc->base);

	spin_lock_init(&dpu_crtc->event_lock);
	INIT_LIST_HEAD(&dpu_crtc->event_list);

	snprintf(name, 10, "crtc%d_wq", drm_crtc_index(&dpu_crtc->base));
	dpu_crtc->event_wq = create_singlethread_workqueue(name);
	if (IS_ERR_OR_NULL(dpu_crtc->event_wq)) {
		ret = -ENOMEM;
		DPU_ERROR("failed to create %s\n", name);
		goto error_postpq;
	}

	/* Pre-allocate all event types defined in dpu_drm_event_type */
	for (i = DRM_PRIVATE_EVENT_TYPE_MIN + 1; i < DRM_PRIVATE_EVENT_TYPE_MAX; i++) {
		event = dpu_crtc_event_create(&dpu_crtc->base, i);
		if (!event) {
			ret = -ENOMEM;
			DPU_ERROR("failed to alloc event 0x%x\n", i);
			goto error_wq;
		}
		list_add_tail(&event->head, &dpu_crtc->event_list);
	}

	/* Register event IRQs for this crtc (intr_ctx is ready) */
	dpu_kms = to_dpu_kms(drm_dev);
	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;
	if (intr_ctx) {
		list_for_each_entry(event, &dpu_crtc->event_list, head) {
			if (!event->event_irq_name[0])
				continue;
			event->irq_handle = dpu_interrupt_register(intr_ctx,
					event->event_irq_name,
					dpu_event_irq_callback, event);
		}
	}

	return &dpu_crtc->base;

error_wq:
	/* Free any already-allocated events */
	list_for_each_entry_safe(event, tmp, &dpu_crtc->event_list, head) {
		list_del(&event->head);
		kfree(event);
	}
	destroy_workqueue(dpu_crtc->event_wq);
error_postpq:
	dpu_crtc_color_postpq_deinit(&dpu_crtc->base);
error_crtc:
	drm_crtc_cleanup(&dpu_crtc->base);
error:
	kfree(dpu_crtc);
	return ERR_PTR(ret);
}
