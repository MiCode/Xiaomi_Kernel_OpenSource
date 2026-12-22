/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DSI_HW_PHY_H_
#define _DSI_HW_PHY_H_

#include "dpu_hw_common.h"
#include "dpu_hw_dsi.h"

#define PHY_OUTPUT_RATE_MIN    (160000000UL)
#define PHY_OUTPUT_RATE_MAX    (2500000000UL)
#define PHY_CLOCK_DIV          (2)
#define PHY_QUOT_GEN           (100000)
/* (2^16) = 65536 */
#define PHY_MPLL_COE           (65536)
#define PHY_MPLL_COE_DIV       (32)

#define CDPHY_IS_READY         (0x0010)

#define PHY_DATA_RATE_200M    (200000000UL)
#define PHY_DATA_RATE_1_5G    (1500000000UL)
#define PHY_DATA_RATE_2_5G    (2500000000UL)


enum phy_amplitude_r {
	AMPLITUDE_100MV = 0,
	AMPLITUDE_175MV = 2,
	AMPLITUDE_225MV = 3,
	AMPLITUDE_200MV = 4,
	AMPLITUDE_188MV = 5,
	AMPLITUDE_213MV = 6,
	AMPLITUDE_237MV = 7,
	AMPLITUDE_MAX = 0,
};

void dsi_hw_phy_hibernate_exit(struct dpu_hw_blk *hw);
void dsi_hw_phy_hibernate_exit_with_cmdlist(struct dpu_hw_blk *hw, int64_t node_id);

#endif /* _DSI_HW_PHY_H_ */
