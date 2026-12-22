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

#ifndef _DP_HW_HSS1_H_
#define _DP_HW_HSS1_H_

#include "dp_hw_hss1_ops.h"
#include "dp_parser.h"

struct dp_hw_hss1_ops {
	/**
	 * ipi_clock_gate_on - turn on ipi clock gate
	 * @hw: hardware memory address
	 */
	int (*ipi_clock_gate_on)(struct dpu_hw_blk *hw);

	/**
	 * ipi_clock_gate_off - turn off ipi clock gate
	 * @hw: hardware memory address
	 */
	void (*ipi_clock_gate_off)(struct dpu_hw_blk *hw);

	/**
	 * set_ipi_clock_div_ratio - set ipi clock div ratio
	 * @hw: hardware memory address
	 * @div_ratio: should be in range [0x1, 0x40]
	 */
	int (*set_ipi_clock_div_ratio)(struct dpu_hw_blk *hw, u32 div_ratio);
};

/**
 * dp_hw_hss1 - handle of hss1 hardware module
 * @hw: hardware memory address
 * @ops: hss1 supported operations
 */
struct dp_hw_hss1 {
	struct dpu_hw_blk *hw;

	struct dp_hw_hss1_ops *ops;
};

struct dp_hw_hss1 *dp_hw_hss1_init(struct dp_parser *parser);
void dp_hw_hss1_deinit(struct dp_hw_hss1 *hw_hss1);

#endif
