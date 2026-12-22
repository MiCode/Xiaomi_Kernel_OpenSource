// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2024 XRing Technologies Co., Ltd.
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

#include "dpu_hw_pre_scaler.h"
#include "dpu_hw_pre_scaler_ops.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static inline void dpu_pre_scaler_ops_init(struct dpu_hw_pre_scaler_ops *ops)
{
	ops->enable = dpu_hw_pre_scaler_enable;
	ops->set = dpu_hw_pre_scaler_set;
	ops->flush = dpu_hw_pre_scaler_flush;
	ops->get = dpu_hw_pre_scaler_get;
}

struct dpu_hw_blk *dpu_hw_pre_scaler_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_scaler *hw_scaler;
	struct dpu_pre_scaler_cap *cap;
	int ret;

	cap = &dpu_cap->pre_scaler[cap_idx];
	hw_scaler = dpu_mem_alloc(sizeof(struct dpu_hw_pre_scaler));
	dpu_check_and_return(!hw_scaler, NULL, "hw_scaler is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_scaler->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init pre scaler hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_scaler);
		return NULL;
	}

	dpu_pre_scaler_ops_init(&hw_scaler->ops);

	return &hw_scaler->hw;
}

void dpu_hw_pre_scaler_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_scaler(hw));
}

void dpu_pre_scaler_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	bool scaler_enable;

	if (!color->hw_scaler || !hw_cfg->value)
		return;

	scaler_enable = !!hw_cfg->value;
	color->hw_scaler->ops.enable(&color->hw_scaler->hw, scaler_enable);

	if (scaler_enable) {
		color->hw_scaler->ops.set(&color->hw_scaler->hw, hw_cfg);
		color->hw_scaler->ops.flush(&color->hw_scaler->hw);
	}
}