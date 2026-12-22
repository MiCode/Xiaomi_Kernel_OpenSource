// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_pre_3dlut.h"
#include "dpu_hw_3dlut_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static void dpu_pre_3dlut_ops_init(struct dpu_hw_pre_3dlut_ops *ops)
{
	ops->enable = dpu_hw_3dlut_enable;
	ops->set_3dlut = dpu_hw_pre_3dlut_set;
	ops->flush = dpu_hw_3dlut_flush;
	ops->get_3dlut = dpu_hw_3dlut_get;
}

struct dpu_hw_blk *dpu_hw_pre_3dlut_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_3dlut *hw_3dlut;
	struct dpu_pre_lut3d_cap *cap;
	int ret;

	cap = &dpu_cap->pre_lut3d[cap_idx];
	hw_3dlut = dpu_mem_alloc(sizeof(*hw_3dlut));
	dpu_check_and_return(!hw_3dlut, NULL, "hw_3dlut is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_3dlut->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_COLOR_ERROR("failed to init pre 3dlut hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_3dlut);
		return NULL;
	}

	dpu_pre_3dlut_ops_init(&hw_3dlut->ops);

	return &hw_3dlut->hw;
}

void dpu_hw_pre_3dlut_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_3dlut(hw));
}

void dpu_pre_3dlut_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	if (!color || !color->hw_3dlut || !hw_cfg->value)
		return;

	struct layer_config current_layer_config;
	if (!hw_cfg->value) {
		color->hw_3dlut->ops.enable(&color->hw_3dlut->hw, false, &current_layer_config);
	} else {
		color->hw_3dlut->ops.set_3dlut(&color->hw_3dlut->hw, hw_cfg, &current_layer_config);
		color->hw_3dlut->ops.enable(&color->hw_3dlut->hw, true, &current_layer_config);
		color->hw_3dlut->ops.flush(&color->hw_3dlut->hw, false, &current_layer_config);
	}
}

