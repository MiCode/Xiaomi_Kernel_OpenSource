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
#include "dpu_hw_pre_cmlite.h"
#include "dpu_hw_pre_cm_lite_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"

static inline void dpu_pre_cmlite_ops_init(struct dpu_hw_pre_cmlite_ops *ops)
{
	ops->enable = dpu_hw_pre_cm_lite_enable;
	ops->set = dpu_hw_pre_cm_lite_set;
	ops->flush = dpu_hw_pre_cm_lite_flush;
	ops->status_dump = dpu_hw_pre_cm_lite_status_dump;
}


struct dpu_hw_blk *dpu_hw_pre_cmlite_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_cmlite *cmlite;
	int ret;

	cmlite = kzalloc(sizeof(struct dpu_hw_pre_cmlite), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(cmlite))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&cmlite->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre cmlite hw blk %d\n",
				base->id);
		kfree(cmlite);
		return ERR_PTR(ret);
	}
	cmlite->blk_cap = base;
	dpu_pre_cmlite_ops_init(&cmlite->ops);

	return &cmlite->hw;
}

void dpu_hw_pre_cmlite_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_cmlite(hw));
}

void dpu_pre_cm_lite_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_CM_LITE_EN",
		PLANE_COLOR_CM_LITE_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_CM_LITE", PLANE_COLOR_CM_LITE);
}

void dpu_pre_cm_lite_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg,
		struct layer_config *current_layer_config)
{
	if (!color->hw_cmlite)
		return;

	bool cmlite_enable = color_state->prop_value[PLANE_COLOR_CM_LITE_EN].value;
	struct drm_property_blob *cmlite_blob;

	color->hw_cmlite->ops.enable(&color->hw_cmlite->hw, cmlite_enable,
			current_layer_config);

	if (cmlite_enable) {
		cmlite_blob = color_state->prop_value[PLANE_COLOR_CM_LITE].blob;
		if (!cmlite_blob)
			return;

		hw_cfg->data = cmlite_blob->data;
		hw_cfg->len = cmlite_blob->length;

		color->hw_cmlite->ops.set(&color->hw_cmlite->hw, hw_cfg,
				current_layer_config);
	}
	color->hw_cmlite->ops.flush(&color->hw_cmlite->hw);
}

void dpu_pre_cm_lite_status_dump(struct plane_color *color)
{
	if (!color->hw_cmlite)
		return;

	color->hw_cmlite->ops.status_dump(&color->hw_cmlite->hw);
}
