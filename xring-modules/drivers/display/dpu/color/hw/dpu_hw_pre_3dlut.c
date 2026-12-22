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
#include <linux/kernel.h>
#include "dpu_hw_pre_3dlut.h"
#include "dpu_hw_3dlut_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"

static void dpu_pre_3dlut_ops_init(struct dpu_hw_pre_3dlut_ops *ops)
{
	ops->enable = dpu_hw_3dlut_enable;
	ops->set_3dlut = dpu_hw_pre_3dlut_set;
	ops->flush = dpu_hw_3dlut_flush;
	ops->get_3dlut = dpu_hw_3dlut_get;
	ops->status_dump = dpu_hw_3dlut_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_3dlut_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_3dlut *hw_3dlut;
	int ret;

	hw_3dlut = kzalloc(sizeof(*hw_3dlut), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_3dlut))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_3dlut->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre 3dlut hw blk %d\n",
				base->id);
		kfree(hw_3dlut);
		return ERR_PTR(ret);
	}
	hw_3dlut->blk_cap = base;
	dpu_pre_3dlut_ops_init(&hw_3dlut->ops);

	return &hw_3dlut->hw;
}

void dpu_hw_pre_3dlut_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_3dlut(hw));
}

void dpu_pre_3dlut_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_LUT3D_EN",
		PLANE_COLOR_LUT3D_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_LUT3D", PLANE_COLOR_LUT3D);
}

void dpu_pre_3dlut_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *current_layer_config)
{
	struct drm_property_blob *lut3d_blob;
	bool lut3d_enable;

	if (!color->hw_3dlut)
		return;

	lut3d_enable = color_state->prop_value[PLANE_COLOR_LUT3D_EN].value;

	if (!lut3d_enable) {
		color->hw_3dlut->ops.enable(&color->hw_3dlut->hw, false, current_layer_config);
	} else {
		lut3d_blob = color_state->prop_value[PLANE_COLOR_LUT3D].blob;
		if (!lut3d_blob)
			return;

		hw_cfg->data = lut3d_blob->data;
		hw_cfg->len = lut3d_blob->length;
		color->hw_3dlut->ops.set_3dlut(&color->hw_3dlut->hw, hw_cfg, current_layer_config);
		color->hw_3dlut->ops.enable(&color->hw_3dlut->hw, true, current_layer_config);
		color->hw_3dlut->ops.flush(&color->hw_3dlut->hw, false, current_layer_config);
	}
}

void dpu_pre_3dlut_status_dump(struct plane_color *color)
{
	if (!color->hw_3dlut)
		return;

	color->hw_3dlut->ops.status_dump(&color->hw_3dlut->hw);
}
