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

#include "dpu_hw_power_ops.h"
#include "dpu_hw_glb_ops.h"

void dpu_hw_glb_hdc_update_avs_codes(uint8_t *avs_codes)
{
	/* O3 not used */
}

void dpu_hw_glb_hdc_enable(struct dpu_hw_blk *hw)
{
	/* O3 not used */
}

void dpu_hw_glb_hdc_disable(struct dpu_hw_blk *hw)
{
	/* O3 not used */
}

void dpu_hw_glb_hdc_config(struct dpu_hw_blk *hw, int profile_id)
{
	/* O3 not used */
}

void dpu_hw_glb_hdc_dump(struct dpu_hw_blk *hw, struct hdc_status *status, int flag)
{
	/* O3 not used */
}

uint32_t dpu_hw_glb_hdc_get_hw_vote_val(struct dpu_hw_blk *hw)
{
	/* O3 not used */
	return 0;
}
