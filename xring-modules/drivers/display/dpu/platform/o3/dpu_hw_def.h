/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_HW_DEF_H_
#define _DPU_HW_DEF_H_

#define IS_ODD_RCH(rch_id)    \
		((rch_id) == RCH_V_0 || (rch_id) == RCH_V_1 \
		|| (rch_id) == RCH_G_3 || (rch_id) == RCH_V_2 \
		|| (rch_id) == RCH_G_5)

/* offline use wb1 by default */
#define PLATFORM_SEL_WB 1

/* the index of dpu rch */
enum dpu_rch {
	RCH_NONE = -1,
	RCH_G_0 = 0,
	RCH_V_0,
	RCH_G_1,
	RCH_V_1,
	RCH_G_2,
	RCH_G_3,
	RCH_G_4,
	RCH_V_2,
	RCH_V_3,
	RCH_G_5,
	RCH_MAX
};

/* the index of dpu rch_top */
enum dpu_rch_top {
	RCH_TOP_NONE = -1,
	RCH_TOP_0 = 0,
	RCH_TOP_1,
	RCH_TOP_2,
	RCH_TOP_3,
	RCH_TOP_4,
	RCH_TOP_5,
	RCH_TOP_6,
	RCH_TOP_7,
	RCH_TOP_8,
	RCH_TOP_9,
	RCH_TOP_MAX
};
#endif
