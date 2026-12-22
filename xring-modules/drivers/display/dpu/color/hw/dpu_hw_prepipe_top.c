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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include "dpu_hw_prepipe_top.h"
#include "dpu_hw_prepipe_top_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"
#include "dpu_plane.h"

static inline void dpu_vprepipe_top_ops_init(struct dpu_hw_prepipe_top_ops *ops)
{
	ops->feature_enable = dpu_hw_vprepipe_top_feature_enable;
	ops->dither_lite_enable = dpu_hw_vprepipe_top_dither_lite_enable;
	ops->set_r2y = dpu_hw_vprepipe_rgb2yuv_set;
	ops->set_y2r = dpu_hw_vprepipe_yuv2rgb_set;
	ops->set_nonpre_alpha = dpu_hw_vprepipe_non_prealpha_set;
	ops->flush = dpu_hw_vprepipe_top_flush;
	ops->crc_enable = dpu_hw_vprepipe_crc_enable;
	ops->set_crc = dpu_hw_vprepipe_crc_set;
	ops->get_crc_data = dpu_hw_vprepipe_crc_get;
	ops->status_dump = dpu_hw_vprepipe_status_dump;
}

static inline void dpu_gprepipe_top_ops_init(struct dpu_hw_prepipe_top_ops *ops)
{
	ops->feature_enable = dpu_hw_gprepipe_top_feature_enable;
	ops->dither_lite_enable = dpu_hw_gprepipe_top_dither_lite_enable;
	ops->set_r2y = dpu_hw_gprepipe_rgb2yuv_set;
	ops->set_y2r = dpu_hw_gprepipe_yuv2rgb_set;
	ops->set_nonpre_alpha = dpu_hw_gprepipe_non_prealpha_set;
	ops->flush = dpu_hw_gprepipe_top_flush;
	ops->crc_enable = dpu_hw_gprepipe_crc_enable;
	ops->set_crc = dpu_hw_gprepipe_crc_set;
	ops->get_crc_data = dpu_hw_gprepipe_crc_get;
	ops->status_dump = dpu_hw_gprepipe_status_dump;
}

struct dpu_hw_blk *dpu_hw_prepipe_top_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_prepipe_top *prepipe_top;
	int ret;

	prepipe_top = kzalloc(sizeof(struct dpu_hw_prepipe_top), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prepipe_top))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&prepipe_top->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init prepipe_top hw blk %d\n",
				base->id);
		kfree(prepipe_top);
		return ERR_PTR(ret);
	}
	prepipe_top->blk_cap = base;
	if (test_bit(PREPIPE_TOP_FULL, &prepipe_top->hw.features))
		dpu_vprepipe_top_ops_init(&prepipe_top->ops);
	else
		dpu_gprepipe_top_ops_init(&prepipe_top->ops);

	return &prepipe_top->hw;
}

void dpu_hw_prepipe_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_prepipe_top(hw));
}

void dpu_pre_csc_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_R2Y_EN",
		PLANE_COLOR_R2Y_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_R2Y", PLANE_COLOR_R2Y);

	color_create_range_property(plane, color,
		"PLANE_COLOR_Y2R_EN",
		PLANE_COLOR_Y2R_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_Y2R", PLANE_COLOR_Y2R);
}

void dpu_pre_alpha_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_PREALPHA_EN",
		PLANE_COLOR_PREALPHA_EN, 0, 1);

	color_create_range_property(plane, color,
		"PLANE_COLOR_NON_PREALPHA_EN",
		PLANE_COLOR_NON_PREALPHA_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_NON_PREALPHA", PLANE_COLOR_NON_PREALPHA);
}

void dpu_pre_dither_lite_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_DITHER_LITE_EN",
		PLANE_COLOR_DITHER_LITE_EN, 0, 1);
}

void dpu_pre_crc_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_CRC_CHECK_EN",
		PLANE_COLOR_CRC_CHECK_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_CRC_CHECK", PLANE_COLOR_CRC_CHECK);
}

void dpu_pre_y2r_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *current_layer_config)
{
	u32 feature = BIT(PLANE_COLOR_Y2R_EN);
	struct drm_property_blob *y2r_blob;
	struct dpu_hw_blk *hw;
	bool y2r_enable;

	if (!color->hw_prepipe_top)
		return;

	hw = &color->hw_prepipe_top->hw;
	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}
	if (test_bit(PREPIPE_TOP_LITE, &hw->features)) {
		DPU_COLOR_DEBUG("ppt lite not support, id %d, offset 0x%x, features 0x%lx\n",
				hw->blk_id, hw->blk_offset, hw->features);
		return;
	}

	y2r_enable = color_state->prop_value[PLANE_COLOR_Y2R_EN].value;

	if (y2r_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;

	if (y2r_enable) {
		y2r_blob = color_state->prop_value[PLANE_COLOR_Y2R].blob;
		if (!y2r_blob)
			return;

		hw_cfg->data = y2r_blob->data;
		hw_cfg->len = y2r_blob->length;

		color->hw_prepipe_top->ops.set_y2r(&color->hw_prepipe_top->hw, hw_cfg, current_layer_config);
	}
}

void dpu_pre_r2y_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *current_layer_config)
{
	u32 feature = BIT(PLANE_COLOR_R2Y_EN);
	struct drm_property_blob *r2y_blob;
	struct dpu_hw_blk *hw;
	bool r2y_enable;

	if (!color->hw_prepipe_top)
		return;

	hw = &color->hw_prepipe_top->hw;
	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}
	if (test_bit(PREPIPE_TOP_LITE, &hw->features)) {
		DPU_COLOR_DEBUG("ppt lite not support, id %d, offset 0x%x, features 0x%lx\n",
				hw->blk_id, hw->blk_offset, hw->features);
		return;
	}

	r2y_enable = color_state->prop_value[PLANE_COLOR_R2Y_EN].value;

	if (r2y_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;

	if (r2y_enable) {
		r2y_blob = color_state->prop_value[PLANE_COLOR_R2Y].blob;
		if (!r2y_blob)
			return;

		hw_cfg->data = r2y_blob->data;
		hw_cfg->len = r2y_blob->length;

		color->hw_prepipe_top->ops.set_r2y(&color->hw_prepipe_top->hw, hw_cfg, current_layer_config);
	}
}

void dpu_pre_alpha_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(PLANE_COLOR_PREALPHA_EN);
	struct dpu_hw_blk *hw;
	bool alpha_enable;

	if (!color->hw_prepipe_top)
		return;

	hw = &color->hw_prepipe_top->hw;
	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}
	if (test_bit(PREPIPE_TOP_LITE, &hw->features)) {
		DPU_COLOR_DEBUG("ppt lite not support, id %d, offset 0x%x, features 0x%lx\n",
				hw->blk_id, hw->blk_offset, hw->features);
		return;
	}

	alpha_enable = color_state->prop_value[PLANE_COLOR_PREALPHA_EN].value;

	if (alpha_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;
}

void dpu_non_pre_alpha_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *current_layer_config)
{
	u32 feature = BIT(PLANE_COLOR_NON_PREALPHA_EN);
	struct drm_property_blob *offset_blob;
	bool non_prealpha_enable;

	if (!color->hw_prepipe_top)
		return;

	non_prealpha_enable =
			color_state->prop_value[PLANE_COLOR_NON_PREALPHA_EN].value;

	if (non_prealpha_enable) {
		offset_blob = color_state->prop_value[PLANE_COLOR_NON_PREALPHA].blob;
		if (!offset_blob)
			return;

		hw_cfg->data = offset_blob->data;
		hw_cfg->len = offset_blob->length;
		color->enabled_features |= feature;

		color->hw_prepipe_top->ops.set_nonpre_alpha(&color->hw_prepipe_top->hw, hw_cfg, current_layer_config);
	} else {
		color->enabled_features &= ~feature;
	}
}

void dpu_pre_dither_lite_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	bool dither_lite_en;

	if (!color->hw_prepipe_top)
		return;

	dither_lite_en = color_state->prop_value[PLANE_COLOR_DITHER_LITE_EN].value;
	color->hw_prepipe_top->ops.dither_lite_enable(&color->hw_prepipe_top->hw, dither_lite_en);
}

void dpu_pre_crc_check_commit(struct plane_color *color,
	struct plane_color_state *color_state,
	struct prepq_hw_cfg *hw_cfg)
{
	u32 feature = BIT(PLANE_COLOR_CRC_CHECK_EN);
	struct drm_property_blob *offset_blob;
	struct dpu_color *colorp;
	bool crc_check_enable;

	if (!color->hw_prepipe_top)
		return;

	colorp = color->color_private;
	if (!colorp)
		return;

	crc_check_enable =
			color_state->prop_value[PLANE_COLOR_CRC_CHECK_EN].value;
	color->hw_prepipe_top->ops.crc_enable(&color->hw_prepipe_top->hw, crc_check_enable);
	colorp->pre_color.crc_event.enable = crc_check_enable;

	if (crc_check_enable) {
		offset_blob = color_state->prop_value[PLANE_COLOR_CRC_CHECK].blob;
		if (!offset_blob)
			return;

		hw_cfg->data = offset_blob->data;
		hw_cfg->len = offset_blob->length;
		color->enabled_features |= feature;
		color->hw_prepipe_top->ops.set_crc(&color->hw_prepipe_top->hw, hw_cfg);

		if (colorp && !colorp->pre_color.hw_prepipe_top) {
			colorp->pre_color.hw_prepipe_top = color->hw_prepipe_top;
			DPU_COLOR_DEBUG("colorp->pre_color.hw_prepipe_top is %s\n",
				colorp->pre_color.hw_prepipe_top ==  NULL ? "nullptr" : "valid");
		}
	} else {
		color->enabled_features &= ~feature;
	}
}

void dpu_prepq_top_enable(struct plane_color *color, struct dpu_plane_state *plane_state)
{
	struct prepq_feature_ctrl ctrl_info;

	if (!color->hw_prepipe_top || !plane_state)
		return;

	ctrl_info.enabled_features = color->enabled_features;
	ctrl_info.left_right_reuse =
			(plane_state->extender_mode >= EXTENDER_MODE_LEFT) ? true : false;

	if (plane_state->extender_mode < EXTENDER_MODE_LEFT)
		ctrl_info.layer_type = SINGLE_LAYER;
	else if (plane_state->extender_mode == EXTENDER_MODE_LEFT)
		ctrl_info.layer_type = LFT_LAYER;
	else
		ctrl_info.layer_type = RGT_LAYER;

	color->hw_prepipe_top->ops.feature_enable(&color->hw_prepipe_top->hw, &ctrl_info);
}

void dpu_prepq_top_status_dump(struct dpu_hw_prepipe_top *hw_prepipe_top)
{
	if (!hw_prepipe_top)
		return;

	hw_prepipe_top->ops.status_dump(&hw_prepipe_top->hw);
}
