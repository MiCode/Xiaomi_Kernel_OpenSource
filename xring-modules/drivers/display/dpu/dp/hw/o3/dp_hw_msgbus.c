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
#include "../dp_hw_msgbus.h"

#define CR_APB_ADDRESS                                 0xCC200000
#define CR_APB_SIZE                                    0x40000
#define DEFAULT_VBOOST                                 7

static struct dpu_hw_blk cr_hw = {0};

/**
 * pre main post adjusted table
 *
 * dimension 0：link rate, 0 for RBR, 1 for HBR, 2 for HBR2, 3 for HBR3
 * dimension 1: swing level
 * dimension 2: preemp level
 * dimension 3: adjusted signal type, 0 for pre, 1 for main, 2 for post
 *
 * eg: SIGNAL_TABLE[2][2][1][1] means value of main at swing leven 2, preemp
 * level 1 and link rate HBR2
 */
static u32 DEFAULT_SIGNAL_TABLE[4][4][4][3] = {
	{/* RBR */
		{ /* sw level = 0 */
			{0, 32, 0}, {0, 46, 6}, {0, 50, 12}, {0, 64, 32},
		},
		{ /* sw level = 1 */
			{0, 48, 0}, {0, 64, 10}, {0, 78, 18}, {0, 0, 0},
		},
		{ /* sw level = 2 */
			{0, 78, 4}, {0, 82, 14}, {0, 0, 0}, {0, 0, 0},
		},
		{ /* sw level = 3 */
			{0, 96, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
		},
	},
	{/* HBR */
		{ /* sw level = 0 */
			{0, 32, 0}, {0, 46, 6}, {0, 50, 12}, {0, 64, 32},
		},
		{ /* sw level = 1 */
			{0, 48, 0}, {0, 64, 10}, {0, 78, 18}, {0, 0, 0},
		},
		{ /* sw level = 2 */
			{0, 78, 4}, {0, 82, 14}, {0, 0, 0}, {0, 0, 0},
		},
		{ /* sw level = 3 */
			{0, 96, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
		},
	},
	{/* HBR2 */
		{ /* sw level = 0 */
			{0, 32, 0},  {0, 38, 6},  {0, 44, 12},  {0, 66, 24},
		},
		{ /* sw level = 1 */
			{0, 46, 2}, {0, 72, 12}, {0, 76, 18}, {0, 0, 0},
		},
		{ /* sw level = 2 */
			{0, 68, 2}, {0, 82, 14}, {0, 0, 0}, {0, 0, 0},
		},
		{ /* sw level = 3 */
			{0, 96, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
		},
	},
	{/* HBR3 */
		{ /* sw level = 0 */
			{0, 32, 0},  {0, 38, 6},  {0, 44, 12},  {0, 66, 24},
		},
		{ /* sw level = 1 */
			{0, 46, 2}, {0, 72, 12}, {0, 76, 18}, {0, 0, 0},
		},
		{ /* sw level = 2 */
			{0, 68, 2}, {0, 82, 14}, {0, 0, 0}, {0, 0, 0},
		},
		{ /* sw level = 3 */
			{0, 96, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
		},
	},
};

u32 (*dp_hw_msgbus_get_signal_table(void))[4][4][3]
{
	return DEFAULT_SIGNAL_TABLE;
}

void dp_hw_msgbus_set_signal_table_value(u8 link_rate, u8 swing_level, u8 preemp_level,
		u32 pre, u32 main, u32 post)
{
	if (link_rate >= 4 || swing_level >= 4 || preemp_level >= 4) {
		DP_ERROR("out of bounds: link_rate=%d, swing=%d, preemp=%d\n",
				link_rate, swing_level, preemp_level);
		return;
	}

	DEFAULT_SIGNAL_TABLE[link_rate][swing_level][preemp_level][0] = pre;
	DEFAULT_SIGNAL_TABLE[link_rate][swing_level][preemp_level][1] = main;
	DEFAULT_SIGNAL_TABLE[link_rate][swing_level][preemp_level][2] = post;

	DP_DEBUG("Signal table updated: link_rate=%d, swing=%d, preemp=%d, pre=%d, main=%d, post=%d\n",
			link_rate, swing_level, preemp_level, pre, main, post);
}

void dp_hw_msgbus_set_vswing_preemp(
		struct dpu_hw_blk *hw,
		u32 (*signal_table)[4][3],
		u8 swing_level[DP_LANE_COUNT_MAX],
		u8 preemp_level[DP_LANE_COUNT_MAX])
{
	_dp_hw_msgbus_set_vswing_preemp(
			hw, &cr_hw, signal_table, swing_level, preemp_level);
}

void dp_hw_msgbus_set_default_vboost(void)
{
	_dp_hw_msgbus_set_vboost(&cr_hw, DEFAULT_VBOOST);
}

void dp_hw_msgbus_set_vboost(u32 vboost)
{
	_dp_hw_msgbus_set_vboost(&cr_hw, vboost);
}

void dp_hw_msgbus_set_ssc_val(u32 ssc_step_size, u32 ssc_peak)
{
	_dp_hw_msgbus_set_ssc_val(&cr_hw, ssc_step_size, ssc_peak);
}

struct dp_hw_msgbus *dp_hw_msgbus_init(struct dp_parser *parser)
{
	struct dp_hw_msgbus *hw_msgbus;

	hw_msgbus = kzalloc(sizeof(*hw_msgbus), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_msgbus))
		return ERR_PTR(-ENOMEM);

	cr_hw.iomem_base = ioremap(CR_APB_ADDRESS, CR_APB_SIZE);
	if (!cr_hw.iomem_base) {
		DP_ERROR("failed to ioremap CR_APB\n");
		kfree(hw_msgbus);
		return ERR_PTR(-ENOMEM);
	}
	cr_hw.base_addr = CR_APB_ADDRESS;
	cr_hw.blk_len = CR_APB_SIZE;

	hw_msgbus->hw = &parser->msgbus_hw;

	return hw_msgbus;
}

void dp_hw_msgbus_deinit(struct dp_hw_msgbus *hw_msgbus)
{
	iounmap(cr_hw.iomem_base);
	kfree(hw_msgbus);
}
