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
#include "dpu_hw_tm.h"
#include "dpu_hw_tm_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static inline void dpu_tm_ops_init(struct dpu_hw_tm_ops *ops)
{
	ops->enable = dpu_hw_gtm_enable;
	ops->set_tm = dpu_hw_gtm_set;
	ops->flush = dpu_hw_gtm_flush;
}

struct dpu_hw_blk *dpu_hw_tm_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_tm *tm;
	struct dpu_tm_cap *cap;
	int ret;

	cap = &dpu_cap->tm[cap_idx];
	tm = dpu_mem_alloc(sizeof(struct dpu_hw_tm));
	dpu_check_and_return(!tm, NULL, "tm is null\n");

	ret = dpu_hw_pq_base_cap_init(&tm->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init tm hw blk %d\n",
				cap->base.id);
		dpu_mem_free(tm);
		return NULL;
	}

	dpu_tm_ops_init(&tm->ops);

	return &tm->hw;
}

void dpu_hw_tm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_tm(hw));
}

void dpu_tm_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	bool tm_enable;

	if (!color->hw_tm || !hw_cfg->value)
		return;

	tm_enable = !!hw_cfg->value;

	if (!tm_enable) {
		color->hw_tm->ops.enable(&color->hw_tm->hw, false);
	} else {
		color->hw_tm->ops.enable(&color->hw_tm->hw, true);
		color->hw_tm->ops.set_tm(&color->hw_tm->hw, hw_cfg);
	}
}