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
#include "dpu_hw_post_lm.h"
#include "dpu_hw_lm_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_post_lm_ops_init(struct dpu_hw_post_lm_ops *ops)
{
	ops->enable = dpu_hw_lm_enable;
	ops->set = dpu_hw_lm_set;
	ops->flush = dpu_hw_lm_flush;
	ops->get = dpu_hw_lm_get;
}

struct dpu_hw_blk *dpu_hw_post_lm_init(struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_lm *lm;
	struct dpu_post_lm_cap *cap;
	int ret;

	cap = &dpu_cap->post_lm[cap_idx];
	lm = dpu_mem_alloc(sizeof(struct dpu_hw_post_lm));
	dpu_check_and_return(!lm, NULL, "lm is null\n");

	ret = dpu_hw_pq_base_cap_init(&lm->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post hw blk %d\n",
				cap->base.id);
		dpu_mem_free(lm);
		return NULL;
	}

	dpu_post_lm_ops_init(&lm->ops);

	return &lm->hw;
}

void dpu_hw_post_lm_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_lm(hw));
}

void postpq_lm_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm)
		return;

	lm->ops.enable(&lm->hw, hw_cfg->value);
}

void postpq_lm_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm || !hw_cfg->value)
		return;

	lm->ops.set(&lm->hw, hw_cfg);
}

void postpq_lm_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_lm *lm = to_dpu_hw_post_feature(HW_POST_LM, postpq);

	if (!lm)
		return;

	lm->ops.flush(&lm->hw, false);
}
