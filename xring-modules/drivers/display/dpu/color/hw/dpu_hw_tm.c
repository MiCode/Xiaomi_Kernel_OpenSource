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
#include "dpu_hw_tm.h"
#include "dpu_hw_tm_ops.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_gtm_ops_init(struct dpu_hw_tm_ops *ops)
{
	ops->enable = dpu_hw_gtm_enable;
	ops->set_tm = dpu_hw_gtm_set;
	ops->flush = dpu_hw_gtm_flush;
	ops->status_dump = dpu_hw_gtm_status_dump;
}

static inline void dpu_gtm_lite_ops_init(struct dpu_hw_tm_ops *ops)
{
	ops->enable = dpu_hw_gtm_lite_enable;
	ops->set_tm = dpu_hw_gtm_lite_set;
	ops->flush = dpu_hw_gtm_lite_flush;
	ops->status_dump = dpu_hw_gtm_lite_status_dump;
}

struct dpu_hw_blk *dpu_hw_tm_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_tm *tm;
	int ret;

	tm = kzalloc(sizeof(struct dpu_hw_tm), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(tm))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&tm->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init tm hw blk %d\n",
				base->id);
		kfree(tm);
		return ERR_PTR(ret);
	}
	tm->blk_cap = base;
	if (test_bit(FEATURE_TM, &tm->hw.features))
		dpu_gtm_ops_init(&tm->ops);
	else
		dpu_gtm_lite_ops_init(&tm->ops);

	return &tm->hw;
}

void dpu_hw_tm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_tm(hw));
}

void dpu_pre_tm_create_property(struct drm_plane *plane,
		struct plane_color *color)
{
	color_create_range_property(plane, color,
		"PLANE_COLOR_TM_EN",
		PLANE_COLOR_TM_EN, 0, 1);

	color_create_blob_property(plane, color,
		"PLANE_COLOR_TM", PLANE_COLOR_TM);
}

void dpu_tm_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg)
{
	struct drm_property_blob *tm_blob;
	bool tm_enable;

	if (!color->hw_tm)
		return;

	tm_enable = color_state->prop_value[PLANE_COLOR_TM_EN].value;

	if (!tm_enable) {
		color->hw_tm->ops.enable(&color->hw_tm->hw, false);
	} else {
		tm_blob = color_state->prop_value[PLANE_COLOR_TM].blob;
		if (!tm_blob)
			return;

		hw_cfg->data = tm_blob->data;
		hw_cfg->len = tm_blob->length;
		color->hw_tm->ops.enable(&color->hw_tm->hw, true);
		color->hw_tm->ops.set_tm(&color->hw_tm->hw, hw_cfg);
	}
}

void dpu_tm_status_dump(struct plane_color *color)
{
	if (!color->hw_tm)
		return;

	color->hw_tm->ops.status_dump(&color->hw_tm->hw);
}
