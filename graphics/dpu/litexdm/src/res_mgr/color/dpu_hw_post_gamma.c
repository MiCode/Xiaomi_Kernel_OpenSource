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
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_gamma_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static void dpu_post_gamma_ops_init(struct dpu_hw_post_gamma_ops *ops)
{
	ops->enable = dpu_hw_post_gamma_enable;
	ops->set_gamma = dpu_hw_post_gamma_set;
	ops->flush = dpu_hw_post_gamma_flush;
}

struct dpu_hw_blk *dpu_hw_post_gamma_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_gamma *hw_gamma;
	struct dpu_post_gamma_cap *cap;
	int ret;

	cap = &dpu_cap->post_gamma[cap_idx];
	hw_gamma = dpu_mem_alloc(sizeof(*hw_gamma));
	dpu_check_and_return(!hw_gamma, NULL, "hw_gamma is null\n");

	ret = dpu_hw_pq_base_cap_init(&hw_gamma->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init post gamma hw blk %d\n",
				cap->base.id);
		dpu_mem_free(hw_gamma);
		return NULL;
	}

	dpu_post_gamma_ops_init(&hw_gamma->ops);

	return &hw_gamma->hw;
}

void dpu_hw_post_gamma_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_gamma(hw));
}

void postpq_usr_gamma_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);

	if (!gamma || !hw_cfg->value)
		return;

	gamma->ops.set_gamma(&gamma->hw, hw_cfg);
}

void postpq_usr_gamma_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);
	uint32_t feature = BIT(DPU_CRTC_POSTPQ_USR_GAMMA_EN);

	if (!gamma)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= feature;
		gamma->ops.enable(&gamma->hw, true);
	} else {
		postpq->enabled_features &= ~feature;
		gamma->ops.enable(&gamma->hw, false);
	}
}

void postpq_usr_gamma_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_gamma *gamma = to_dpu_hw_post_feature(HW_POST_GAMMA, postpq);

	if (!gamma)
		return;

	gamma->ops.flush(&gamma->hw, false);
}
