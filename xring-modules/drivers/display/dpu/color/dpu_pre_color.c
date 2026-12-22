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

#include "dpu_color.h"
#include "dpu_plane.h"
#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_power_mgr.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color_platform_private.h"

static int dpu_pre_color_set_property(struct drm_plane *plane,
		struct drm_plane_state *state,
		struct drm_property *property, uint64_t val)
{
	struct plane_color_state *color_state;
	struct drm_property_blob *blob = NULL;
	struct dpu_plane_state *plane_state;
	struct dpu_plane *dpu_plane;
	int prop_idx;

	dpu_plane = to_dpu_plane(plane);
	plane_state = to_dpu_plane_state(state);
	color_state = &plane_state->color_state;

	if (property == dpu_plane->prepq_ext_state_prop) {
		struct dpu_plane_prepq_ext_state *tmp = &color_state->prepq_ext;

		if (copy_from_user(tmp, u64_to_user_ptr(val), sizeof(*tmp))) {
			DPU_ERROR("copy_from_user prepq_ext failed\n");
			return -EFAULT;
		}

		color_state->prop_value[PLANE_COLOR_SCALER_EN].value = tmp->scaler_en;
		color_state->prop_value[PLANE_COLOR_SCALER_1D_8X8_EN].value = tmp->scaler_1d_8x8_en;
		color_state->prop_value[PLANE_COLOR_R2Y_EN].value = tmp->r2y_en;
		color_state->prop_value[PLANE_COLOR_Y2R_EN].value = tmp->y2r_en;
		color_state->prop_value[PLANE_COLOR_PREALPHA_EN].value = tmp->prealpha_en;
		color_state->prop_value[PLANE_COLOR_NON_PREALPHA_EN].value = tmp->non_prealpha_en;
		color_state->prop_value[PLANE_COLOR_TM_EN].value = tmp->tm_en;
		color_state->prop_value[PLANE_COLOR_LUT3D_EN].value = tmp->lut3d_en;
		color_state->prop_value[PLANE_COLOR_DITHER_LITE_EN].value = tmp->dither_lite_en;
		color_state->prop_value[PLANE_COLOR_CM_LITE_EN].value = tmp->cm_lite_en;
		color_state->prop_value[PLANE_COLOR_LTM_EN].value = tmp->ltm_en;
		color_state->prop_value[PLANE_COLOR_DE_EN].value = tmp->de_en;
		color_state->prop_value[PLANE_COLOR_BLUR_EN].value = tmp->blur_en;
		color_state->prop_value[PLANE_COLOR_CRC_CHECK_EN].value = tmp->crc_check_en;
		color_state->prop_value[PLANE_COLOR_HIST_READ_MODE].value = tmp->hist_read_mode;
		return 0;
	}

	prop_idx = color_property_index_get(dpu_plane->color, property);
	if (prop_idx < 0)
		return -EINVAL;

	color_state->prop_value[prop_idx].value = val;
	if (property->flags & DRM_MODE_PROP_BLOB) {
		if (color_state->prop_value[prop_idx].blob)
			drm_property_blob_put(color_state->prop_value[prop_idx].blob);

		color_state->prop_value[prop_idx].blob = NULL;
		blob = drm_property_lookup_blob(plane->dev, val);
		if (!blob) {
			DPU_ERROR("color property %d: invalid blob %lld\n",
					prop_idx, val);
			return -EINVAL;
		}

		color_state->prop_value[prop_idx].blob = blob;
	}

	DPU_PROPERTY_DEBUG("set property %d - %s: %lld, %s: %d\n",
			prop_idx, property->name, val,
			blob ? "blob id" : "ret",
			blob ? blob->base.id : 0);
	return 0;
}

static int dpu_pre_color_get_property(struct drm_plane *plane,
		const struct drm_plane_state *state,
		struct drm_property *property, u64 *val)
{
	struct plane_color_state *color_state;
	struct dpu_plane *dpu_plane;
	int prop_idx;

	dpu_plane = to_dpu_plane(plane);
	color_state = &(to_dpu_plane_state(state)->color_state);

	prop_idx = color_property_index_get(dpu_plane->color, property);
	if (prop_idx < 0)
		return -EINVAL;

	*val = color_state->prop_value[prop_idx].value;

	DPU_PROPERTY_DEBUG("get property %d - %s: %lld\n", prop_idx, property->name, *val);
	return 0;
}

static int dpu_pre_color_check_properties(struct drm_plane *plane,
		struct drm_plane_state *state)
{
	return 0;
}

static int dpu_pre_color_duplicate_state(struct drm_plane_state *new_state,
		struct drm_plane_state *old_state)
{
	struct plane_color_state *old_color_state;
	struct plane_color_state *new_color_state;
	int i;

	old_color_state = &(to_dpu_plane_state(old_state)->color_state);
	new_color_state = &(to_dpu_plane_state(new_state)->color_state);

	for (i = 0; i < PLANE_COLOR_PROP_MAX; i++) {
		new_color_state->prop_value[i].value =
				old_color_state->prop_value[i].value;
		if (old_color_state->prop_value[i].blob) {
			new_color_state->prop_value[i].blob =
					old_color_state->prop_value[i].blob;
			drm_property_blob_get(new_color_state->prop_value[i].blob);
		}
	}
	memcpy(&new_color_state->prepq_ext, &old_color_state->prepq_ext,
			sizeof(new_color_state->prepq_ext));

	return 0;
}

static void dpu_pre_color_destroy_state(struct drm_plane *plane,
		struct drm_plane_state *state)
{
	struct plane_color_state *color_state;
	int i;

	color_state = &(to_dpu_plane_state(state)->color_state);

	for (i = 0; i < PLANE_COLOR_PROP_MAX; i++) {
		if (color_state->prop_value[i].blob) {
			drm_property_blob_put(color_state->prop_value[i].blob);
			color_state->prop_value[i].blob = NULL;
		}
	}
}

struct plane_color_funcs color_funcs = {
	.create_properties = dpu_pre_color_create_properties,
	.set_property = dpu_pre_color_set_property,
	.get_property = dpu_pre_color_get_property,
	.check_properties = dpu_pre_color_check_properties,
	.duplicate_state = dpu_pre_color_duplicate_state,
	.destroy_state = dpu_pre_color_destroy_state,
	.commit = dpu_pre_color_commit,
};

int dpu_pre_color_init(struct drm_plane *plane)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;
	struct dpu_plane *dpu_plane;
	struct plane_color *color;

	if (!plane) {
		DPU_ERROR("invalid parameters, %pK\n", plane);
		return -EINVAL;
	}

	dpu_drm_dev = to_dpu_drm_dev(plane->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	dpu_plane = to_dpu_plane(plane);
	if (dpu_plane->color)
		goto exit;

	color = kzalloc(sizeof(*color), GFP_KERNEL);
	if (!color) {
		DPU_ERROR("alloc color fail\n");
		return -ENOMEM;
	}

	color->funcs = &color_funcs;
	color->color_private = dpu_kms->color;

	dpu_plane->color = color;

	DPU_COLOR_DEBUG("done\n");
exit:
	return 0;
}

void dpu_pre_color_deinit(struct drm_plane *plane)
{
	struct dpu_plane *dpu_plane;
	struct plane_color *color;

	if (!plane) {
		DPU_ERROR("invalid plane, %pK\n", plane);
		return;
	}

	dpu_plane = to_dpu_plane(plane);
	color = dpu_plane->color;
	if (!color) {
		DPU_ERROR("invalid plane color, %pK\n", color);
		return;
	}

	kfree(color);
	dpu_plane->color = NULL;

	DPU_COLOR_DEBUG("done\n");
}

void dpu_pre_color_status_dump(struct dpu_pre_color_hw_blks *color_hw)
{
	if (!color_hw) {
		DPU_ERROR("invalid prepq color_hw, %pK\n", color_hw);
		return;
	}

	dpu_color_prepq_status_dump(color_hw);
}

void dpu_pre_color_set_cmd_node(struct plane_color *color, s64 *cmd_node)
{
	if (!color || !cmd_node) {
		DPU_ERROR("invalid color, %pK, cmd_node, %pK\n", color, cmd_node);
		return;
	}

	dpu_pre_color_set_cmd_node_platform(color, cmd_node);
}

int dpu_pre_color_hw_blk_release(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color)
{
	if (!color)
		return 0;
	return dpu_pre_color_hw_blk_release_platform(ctx, color);
}

int dpu_pre_color_hw_blk_reserve(struct dpu_res_mgr_ctx *ctx, struct plane_color *color,
		u8 extender_mode, u32 pipe, u32 rch_id, enum dpu_crtc_side crtc_side)
{
	if (!color)
		return 0;

	return dpu_pre_color_hw_blk_reserve_platform(ctx, color, extender_mode, pipe, rch_id);
}

void dpu_pre_color_hw_blk_update(struct plane_color *color,
		struct dpu_pre_color_hw_blks *color_hw_blks)
{
	if (!color || !color_hw_blks)
		return;
	dpu_pre_color_hw_blk_update_platform(color, color_hw_blks);
}
