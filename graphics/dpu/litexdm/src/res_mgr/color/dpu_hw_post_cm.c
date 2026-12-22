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
#include "dpu_hw_post_cm.h"
#include "dpu_hw_post_cm_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_cm_ops_init(struct dpu_hw_post_cm_ops *ops)
{
	ops->enable = dpu_hw_post_cm_enable;
	ops->set = dpu_hw_post_cm_set;
	ops->flush = dpu_hw_post_cm_flush;
}

struct dpu_hw_blk *dpu_hw_post_cm_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_cm *cm;
	struct dpu_post_cm_cap *cap;
	int ret;

	cap = &dpu_cap->post_cm[cap_idx];
	cm = dpu_mem_alloc(sizeof(struct dpu_hw_post_cm));
	dpu_check_and_return(!cm, NULL, "cm is null\n");

	ret = dpu_hw_pq_base_cap_init(&cm->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init cm hw blk %d\n",
				cap->base.id);
		dpu_mem_free(cm);
		return NULL;
	}

	dpu_post_cm_ops_init(&cm->ops);

	return &cm->hw;
}

void dpu_hw_post_cm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_cm(hw));
}

void postpq_cm_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.enable(&cm->hw, hw_cfg->value);
}

void postpq_cm_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm || !hw_cfg->value)
		return;

	cm->ops.set(&cm->hw, hw_cfg);
}

void postpq_cm_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_cm *cm  = to_dpu_hw_post_feature(HW_POST_CM, postpq);

	if (!cm)
		return;

	cm->ops.flush(&cm->hw);
}
