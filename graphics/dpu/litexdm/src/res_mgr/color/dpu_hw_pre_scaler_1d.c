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
#include "dpu_hw_pre_scaler_1d.h"
#include "dpu_hw_pre_scaler_1d_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static inline void dpu_pre_scaler_1d_ops_init(struct dpu_hw_pre_scaler_1d_ops *ops)
{
	ops->enable = dpu_hw_pre_scaler_1d_enable;
	ops->set = dpu_hw_pre_scaler_1d_set;
	ops->flush = dpu_hw_pre_scaler_1d_flush;
}

struct dpu_hw_blk *dpu_hw_pre_scaler_1d_init(struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_scaler_1d *hw_scaler;
	struct dpu_pre_1dscl_cap *cap;
	int ret;

	cap = &dpu_cap->pre_1dscl[cap_idx];
	hw_scaler = dpu_mem_alloc(sizeof(struct dpu_hw_pre_scaler_1d));
	dpu_check_and_return(!hw_scaler, NULL, "hw_scaler is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_scaler->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init pre scaler hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_scaler);
		return NULL;
	}

	dpu_pre_scaler_1d_ops_init(&hw_scaler->ops);

	return &hw_scaler->hw;
}

void dpu_hw_pre_scaler_1d_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_scaler_1d(hw));
}

void dpu_pre_scaler_1d_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	bool scaler_1d_enable;

	if (!color->hw_scaler_1d || !hw_cfg->value)
		return;

	scaler_1d_enable = !!hw_cfg->value;
	color->hw_scaler_1d->ops.enable(&color->hw_scaler_1d->hw, scaler_1d_enable);

	if (scaler_1d_enable) {
		color->hw_scaler_1d->ops.set(&color->hw_scaler_1d->hw, hw_cfg);
	}
	color->hw_scaler_1d->ops.flush(&color->hw_scaler_1d->hw);
}
