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

#include <linux/slab.h>
#include "../dp_hw_hss1.h"

#define MEDIA1_CRG_ADDRESS                 0xD1D84000
#define MEDIA1_CRG_SIZE                    0x4000

static struct dpu_hw_blk media1_hw = {0};

static int dp_hw_hss1_ipi_clock_gate_on(struct dpu_hw_blk *hw)
{
	_dp_hw_hss1_ipi_clock_gate_on(hw, &media1_hw);

	return 0;
}

static void dp_hw_hss1_ipi_clock_gate_off(struct dpu_hw_blk *hw)
{
	_dp_hw_hss1_ipi_clock_gate_off(hw, &media1_hw);
}

static struct dp_hw_hss1_ops dp_hw_hss1_ops = {
	.ipi_clock_gate_on        = dp_hw_hss1_ipi_clock_gate_on,
	.ipi_clock_gate_off       = dp_hw_hss1_ipi_clock_gate_off,
	.set_ipi_clock_div_ratio  = dp_hw_hss1_set_ipi_clock_div_ratio,
};

struct dp_hw_hss1 *dp_hw_hss1_init(struct dp_parser *parser)
{
	struct dp_hw_hss1 *hw_hss1;

	hw_hss1 = kzalloc(sizeof(*hw_hss1), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_hss1))
		return ERR_PTR(-ENOMEM);

	hw_hss1->hw = &parser->hss1_hw;
	hw_hss1->ops = &dp_hw_hss1_ops;

	media1_hw.iomem_base = ioremap(MEDIA1_CRG_ADDRESS, MEDIA1_CRG_SIZE);
	if (!media1_hw.iomem_base) {
		DP_ERROR("failed to ioremap MEDIA1_CRG\n");
		kfree(hw_hss1);
		return ERR_PTR(-ENOMEM);
	}
	media1_hw.base_addr = MEDIA1_CRG_ADDRESS;
	media1_hw.blk_len = MEDIA1_CRG_SIZE;

	return hw_hss1;
}

void dp_hw_hss1_deinit(struct dp_hw_hss1 *hw_hss1)
{
	iounmap(media1_hw.iomem_base);
	kfree(hw_hss1);
}
