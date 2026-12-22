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
#include "dpu_hw_pre_scaler_1d.h"
#include "dpu_hw_pre_scaler_1d_ops.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_pre_scaler_1d_ops_init(struct dpu_hw_pre_scaler_1d_ops *ops)
{
	ops->enable = dpu_hw_pre_scaler_1d_enable;
	ops->set = dpu_hw_pre_scaler_1d_set;
	ops->flush = dpu_hw_pre_scaler_1d_flush;
	ops->get = dpu_hw_pre_scaler_1d_get;
	ops->status_dump = dpu_hw_pre_scaler_1d_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_scaler_1d_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_scaler_1d *hw_scaler;
	int ret;

	hw_scaler = kzalloc(sizeof(struct dpu_hw_pre_scaler_1d), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_scaler))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&hw_scaler->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre scaler hw blk %d\n",
				base->id);
		kfree(hw_scaler);
		return ERR_PTR(ret);
	}
	hw_scaler->blk_cap = base;
	dpu_pre_scaler_1d_ops_init(&hw_scaler->ops);

	return &hw_scaler->hw;
}

void dpu_hw_pre_scaler_1d_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_scaler_1d(hw));
}

void dpu_pre_scaler_1d_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_SCALER_1D_8X8_EN",
		PLANE_COLOR_SCALER_1D_8X8_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_SCALER_1D_8X8", PLANE_COLOR_SCALER_1D_8X8);
}

void dpu_pre_scaler_1d_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *scaler_1d_blob;
	bool scaler_1d_enable;

	if (!color->hw_scaler_1d)
		return;

	scaler_1d_enable = color_state->prop_value[PLANE_COLOR_SCALER_1D_8X8_EN].value;

	color->hw_scaler_1d->ops.enable(&color->hw_scaler_1d->hw, scaler_1d_enable);

	if (scaler_1d_enable) {
		scaler_1d_blob = color_state->prop_value[PLANE_COLOR_SCALER_1D_8X8].blob;
		if (!scaler_1d_blob) {
			DPU_WARN("get null scaler_1d_blob\n");
			return;
		}

		hw_cfg->data = scaler_1d_blob->data;
		hw_cfg->len = scaler_1d_blob->length;
		color->hw_scaler_1d->ops.set(&color->hw_scaler_1d->hw, hw_cfg);
	}
	color->hw_scaler_1d->ops.flush(&color->hw_scaler_1d->hw);
}

void dpu_pre_scaler_1d_status_dump(struct plane_color *color)
{
	if (!color->hw_scaler_1d)
		return;

	color->hw_scaler_1d->ops.status_dump(&color->hw_scaler_1d->hw);
}
