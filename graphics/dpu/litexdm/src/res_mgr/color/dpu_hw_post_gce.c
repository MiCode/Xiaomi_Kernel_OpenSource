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
#include "dpu_hw_post_gce.h"
#include "dpu_hw_gce_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_gce_ops_init(struct dpu_hw_post_gce_ops *ops)
{
	ops->enable = dpu_hw_gce_enable;
	ops->set = dpu_hw_gce_set;
	ops->flush = dpu_hw_gce_flush;
	ops->get = dpu_hw_gce_get;
}

struct dpu_hw_blk *dpu_hw_post_gce_init(struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_gce *gce;
	struct dpu_post_gce_cap *cap;
	int ret;

	cap = &dpu_cap->post_gce[cap_idx];
	gce = dpu_mem_alloc(sizeof(struct dpu_hw_post_gce));
	dpu_check_and_return(!gce, NULL, "gce is null\n");

	ret = dpu_hw_pq_base_cap_init(&gce->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init pre gce hw blk %d\n",
				cap->base.id);
		dpu_mem_free(gce);
		return NULL;
	}

	dpu_post_gce_ops_init(&gce->ops);

	return &gce->hw;
}

void dpu_hw_post_gce_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_gce(hw));
}

void postpq_gce_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce)
		return;

	gce->ops.enable(&gce->hw, hw_cfg->value);
}

void postpq_gce_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce || !hw_cfg->value)
		return;

	gce->ops.set(&gce->hw, hw_cfg);
}

void postpq_gce_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_gce *gce = to_dpu_hw_post_feature(HW_POST_GCE, postpq);

	if (!gce)
		return;

	gce->ops.flush(&gce->hw, false);
}
