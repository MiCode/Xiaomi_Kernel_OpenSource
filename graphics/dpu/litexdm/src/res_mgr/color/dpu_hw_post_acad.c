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
#include "dpu_hw_post_acad.h"
#include "dpu_hw_post_acad_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_post_acad_ops_init(struct dpu_hw_post_acad_ops *ops)
{
	ops->enable = dpu_hw_acad_enable;
	ops->set_acad = dpu_hw_acad_set;
	ops->flush = dpu_hw_acad_flush;
}

struct dpu_hw_blk *dpu_hw_post_acad_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_acad *hw_acad;
	struct dpu_acad_cap *cap;
	int ret;

	cap = &dpu_cap->acad[cap_idx];
	hw_acad = dpu_mem_alloc(sizeof(*hw_acad));
	dpu_check_and_return(!hw_acad, NULL, "hw_scaler is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_acad->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post acad hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_acad);
		return NULL;
	}

	dpu_post_acad_ops_init(&hw_acad->ops);

	return &hw_acad->hw;
}

void dpu_hw_post_acad_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_acad(hw));
}

void postpq_acad_commit(struct color_postpq *postpq,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_acad *acad = postpq->hw_acad;

	if (!acad || !hw_cfg->value)
		return;

	acad->ops.set_acad(&acad->hw, hw_cfg);
	DPU_DEBUG("-\n");
}

void postpq_acad_enable(struct color_postpq *postpq,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_acad *acad = postpq->hw_acad;
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_ACAD_EN);

	if (!acad)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
	} else {
		postpq->enabled_features &= ~feature;
		acad->ops.enable(&acad->hw, false);
	}
	DPU_DEBUG("-\n");
}

void postpq_acad_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_acad *acad  = to_dpu_hw_post_feature(HW_POST_ACAD, postpq);

	if (!acad)
		return;

	acad->ops.flush(&acad->hw);
}