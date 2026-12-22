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
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

int dpu_hw_pq_base_cap_init(struct dpu_hw_blk *hw, struct dpu_hw_base *cap,
	struct dpu_iomem *base_mem)
{
	uint32_t base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + cap->addr + cap->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong pq hw info 0x%x, %d, 0x%x, %d\n",
				cap->addr, cap->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}
	hw->iomem_base = base_mem->base;
	hw->base_addr = base_mem->addr;
	hw->blk_id = cap->id;
	hw->blk_offset = cap->addr;
	hw->blk_len = cap->len;
	hw->features = cap->features;

	return 0;
}
