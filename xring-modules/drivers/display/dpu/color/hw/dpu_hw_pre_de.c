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
#include "dpu_hw_pre_de.h"
#include "dpu_hw_pre_de_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"

static inline void dpu_pre_de_ops_init(struct dpu_hw_pre_de_ops *ops)
{
	ops->enable = dpu_hw_pre_de_enable;
	ops->set = dpu_hw_pre_de_set;
	ops->flush = dpu_hw_pre_de_flush;
	ops->status_dump = dpu_hw_pre_de_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_de_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_de *de;
	int ret;

	de = kzalloc(sizeof(struct dpu_hw_pre_de), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(de))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&de->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre de hw blk %d\n",
				base->id);
		kfree(de);
		return ERR_PTR(ret);
	}
	de->blk_cap = base;
	dpu_pre_de_ops_init(&de->ops);

	return &de->hw;
}

void dpu_hw_pre_de_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_de(hw));
}

void dpu_pre_de_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_DE_EN",
		PLANE_COLOR_DE_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_DE", PLANE_COLOR_DE);
}

void dpu_pre_de_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *de_blob;
	bool de_enable;

	if (!color->hw_de)
		return;

	de_enable = color_state->prop_value[PLANE_COLOR_DE_EN].value;

	color->hw_de->ops.enable(&color->hw_de->hw, de_enable);

	if (de_enable) {
		de_blob = color_state->prop_value[PLANE_COLOR_DE].blob;
		if (!de_blob) {
			DPU_WARN("get null de_blob\n");
			return;
		}

		hw_cfg->data = de_blob->data;
		hw_cfg->len = de_blob->length;
		color->hw_de->ops.set(&color->hw_de->hw, hw_cfg);
	}
	color->hw_de->ops.flush(&color->hw_de->hw);
}

void dpu_pre_de_status_dump(struct plane_color *color)
{
	if (!color->hw_de)
		return;

	color->hw_de->ops.status_dump(&color->hw_de->hw);
}
