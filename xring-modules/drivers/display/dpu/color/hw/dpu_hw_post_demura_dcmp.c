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
 * GNU General Public License for more details.
 */
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include "dpu_hw_post_demura_dcmp.h"
#include "dpu_hw_dcmp_ops.h"
#include "dpu_hw_base_ops.h"

static inline void dpu_post_demura_dcmp_ops_init(struct dpu_hw_post_demura_dcmp_ops *ops)
{
	ops->enable = dpu_hw_dcmp_enable;
	ops->set = dpu_hw_dcmp_set;
	ops->flush = dpu_hw_dcmp_flush;
	ops->status_dump = dpu_hw_dcmp_status_dump;
}

struct dpu_hw_blk *dpu_hw_post_demura_dcmp_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem)
{
	struct dpu_hw_post_demura_dcmp *demura_dcmp;
	int ret;

	demura_dcmp = kzalloc(sizeof(struct dpu_hw_post_demura_dcmp), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(demura_dcmp))
		return ERR_PTR(-ENOMEM);

	ret = dpu_hw_pq_base_cap_init(&demura_dcmp->hw, base, base_mem);
	if (ret) {
		DPU_ERROR("failed to init pre demura_dcmp hw blk %d\n",
				base->id);
		kfree(demura_dcmp);
		return ERR_PTR(ret);
	}
	demura_dcmp->blk_cap = base;
	dpu_post_demura_dcmp_ops_init(&demura_dcmp->ops);

	return &demura_dcmp->hw;
}

void dpu_hw_post_demura_dcmp_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		kfree(to_dpu_hw_post_demura_dcmp(hw));
}
