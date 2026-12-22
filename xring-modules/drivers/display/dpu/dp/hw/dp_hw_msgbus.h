/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef _DP_HW_MSGBUS_H_
#define _DP_HW_MSGBUS_H_

#include "dp_hw_msgbus_ops.h"
#include "dp_parser.h"

struct dp_hw_msgbus {
	struct dpu_hw_blk *hw;
};

void dp_hw_msgbus_set_vboost(u32 vboost);
void dp_hw_msgbus_set_ssc_val(u32 ssc_step_size, u32 ssc_peak);
void dp_hw_msgbus_set_vswing_preemp(
		struct dpu_hw_blk *hw,
		u32 (*signal_table)[4][3],
		u8 swing_level[DP_LANE_COUNT_MAX],
		u8 preemp_level[DP_LANE_COUNT_MAX]);

struct dp_hw_msgbus *dp_hw_msgbus_init(struct dp_parser *parser);
void dp_hw_msgbus_deinit(struct dp_hw_msgbus *hw_msgbus);

u32 (*dp_hw_msgbus_get_signal_table(void))[4][4][3];
void dp_hw_msgbus_set_signal_table_value(u8 link_rate, u8 swing_level, u8 preemp_level,
		u32 pre, u32 main, u32 post);
void dp_hw_msgbus_set_default_vboost(void);
#endif
