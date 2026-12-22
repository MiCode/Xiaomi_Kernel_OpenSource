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
#include "dpu_hw_post_de.h"
#include "dpu_hw_post_de_ops.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

static inline void dpu_post_de_ops_init(struct dpu_hw_post_de_ops *ops)
{
	ops->enable = dpu_hw_post_de_enable;
	ops->set = dpu_hw_post_de_set;
	ops->flush = dpu_hw_post_de_flush;
}

struct dpu_hw_blk *dpu_hw_post_de_init(struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_post_de *de;
	struct dpu_post_de_cap *cap;
	int ret;

	cap = &dpu_cap->post_de[cap_idx];
	de = dpu_mem_alloc(sizeof(struct dpu_hw_post_de));
	dpu_check_and_return(!de, NULL, "de is null\n");

	ret = dpu_hw_pq_base_cap_init(&de->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init pre de hw blk %d\n",
				cap->base.id);
		dpu_mem_free(de);
		return NULL;
	}

	dpu_post_de_ops_init(&de->ops);

	return &de->hw;
}

void dpu_hw_post_de_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_post_de(hw));
}

void postpq_de_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	if (hw_cfg->value > 0) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_DE_EN);
		de->ops.enable(&de->hw, true);
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_DE_EN);
		de->ops.enable(&de->hw, false);
	}
}

void postpq_de_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de || !hw_cfg->value)
		return;

	de->ops.set(&de->hw, hw_cfg);
}

void postpq_de_flush(struct color_postpq *postpq)
{
	struct dpu_hw_post_de *de = to_dpu_hw_post_feature(HW_POST_DE, postpq);

	if (!de)
		return;

	de->ops.flush(&de->hw);
}
