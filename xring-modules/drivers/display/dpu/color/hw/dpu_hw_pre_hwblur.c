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
#include "dpu_hw_pre_hwblur.h"
#include "dpu_hw_pre_blur_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_color.h"

static inline void dpu_pre_hwblur_ops_init(struct dpu_hw_pre_hwblur_ops *ops)
{
	ops->enable = dpu_hw_pre_blur_enable;
	ops->set = dpu_hw_pre_blur_set;
	ops->flush = dpu_hw_pre_blur_flush;
	ops->status_dump = dpu_hw_pre_blur_status_dump;
}

struct dpu_hw_blk *dpu_hw_pre_hwblur_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_pre_hwblur *blur;
	int ret;

	blur = kzalloc(sizeof(struct dpu_hw_pre_hwblur), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(blur))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&blur->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre de hw blk %d\n",
				base->id);
		kfree(blur);
		return ERR_PTR(ret);
	}
	blur->blk_cap = base;
	dpu_pre_hwblur_ops_init(&blur->ops);

	return &blur->hw;
}

void dpu_hw_pre_hwblur_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_pre_hwblur(hw));
}

void dpu_pre_blur_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_BLUR_EN",
		PLANE_COLOR_BLUR_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_BLUR", PLANE_COLOR_BLUR);
}

void dpu_pre_blur_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *blur_blob;
	bool blur_enable;

	if (!color->hw_hwblur)
		return;

	blur_enable = color_state->prop_value[PLANE_COLOR_BLUR_EN].value;

	color->hw_hwblur->ops.enable(&color->hw_hwblur->hw, blur_enable);

	if (blur_enable) {
		blur_blob = color_state->prop_value[PLANE_COLOR_BLUR].blob;
		if (!blur_blob)
			return;

		hw_cfg->data = blur_blob->data;
		hw_cfg->len = blur_blob->length;
		color->hw_hwblur->ops.set(&color->hw_hwblur->hw, hw_cfg);
	}
}

void dpu_pre_blur_status_dump(struct plane_color *color)
{
	if (!color->hw_hwblur)
		return;

	color->hw_hwblur->ops.status_dump(&color->hw_hwblur->hw);
}
