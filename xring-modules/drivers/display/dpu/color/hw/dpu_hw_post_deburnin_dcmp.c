// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.`
 */
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include "dpu_hw_post_deburnin_dcmp.h"
#include "dpu_hw_dcmp_ops.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_post_deburnin_dcmp_ops_init(struct dpu_hw_post_deburnin_dcmp_ops *ops)
{
	ops->enable = dpu_hw_dcmp_enable;
	ops->set = dpu_hw_dcmp_set;
	ops->flush = dpu_hw_dcmp_flush;
	ops->status_dump = dpu_hw_dcmp_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_deburnin_dcmp_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_deburnin_dcmp *deburnin_dcmp;
	int ret;

	deburnin_dcmp = kzalloc(sizeof(struct dpu_hw_post_deburnin_dcmp), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(deburnin_dcmp))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&deburnin_dcmp->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre deburnin_dcmp hw blk %d\n",
				base->id);
		kfree(deburnin_dcmp);
		return ERR_PTR(ret);
	}
	deburnin_dcmp->blk_cap = base;
	dpu_post_deburnin_dcmp_ops_init(&deburnin_dcmp->ops);

	return &deburnin_dcmp->hw;
}

void dpu_hw_post_deburnin_dcmp_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_deburnin_dcmp(hw));
}
