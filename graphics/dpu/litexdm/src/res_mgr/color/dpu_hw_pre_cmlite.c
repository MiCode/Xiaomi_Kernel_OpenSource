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
#include "dpu_hw_pre_cmlite.h"
#include "dpu_hw_pre_cm_lite_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static inline void dpu_pre_cmlite_ops_init(struct dpu_hw_pre_cmlite_ops *ops)
{
	ops->enable = dpu_hw_pre_cm_lite_enable;
	ops->set = dpu_hw_pre_cm_lite_set;
	ops->flush = dpu_hw_pre_cm_lite_flush;
}

struct dpu_hw_blk *dpu_hw_pre_cmlite_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_cmlite *cmlite;
	struct dpu_pre_cmlite_cap *cap;
	int ret;

	cap = &dpu_cap->pre_cmlite[cap_idx];
	cmlite = dpu_mem_alloc(sizeof(struct dpu_hw_pre_cmlite));
	dpu_check_and_return(!cmlite, NULL, "cmlite is null\n");

	ret = dpu_hw_pq_base_cap_init(&cmlite->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_COLOR_ERROR("failed to init pre cmlite hw blk %d\n",
				cap->base.id);
		dpu_mem_free(cmlite);
		return NULL;
	}

	dpu_pre_cmlite_ops_init(&cmlite->ops);

	return &cmlite->hw;
}

void dpu_hw_pre_cmlite_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_cmlite(hw));
}

void dpu_pre_cm_lite_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	struct layer_config config;
	bool enable;

	if (!color->hw_cmlite || !hw_cfg->value)
		return;

	dpu_mem_set(&config, 0, sizeof(config));

	enable = !!hw_cfg->value;
	color->hw_cmlite->ops.enable(&color->hw_cmlite->hw, enable, &config);

	if (enable) {
		color->hw_cmlite->ops.set(&color->hw_cmlite->hw, hw_cfg, &config);
	}
	color->hw_cmlite->ops.flush(&color->hw_cmlite->hw);
}