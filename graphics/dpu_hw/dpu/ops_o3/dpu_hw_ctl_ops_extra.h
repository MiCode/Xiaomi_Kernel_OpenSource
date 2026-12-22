/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef _DPU_HW_DPU_CTL_OPS_EXTRA_H_
#define _DPU_HW_DPU_CTL_OPS_EXTRA_H_

#include "dpu_hw_common.h"

#define GET_WB_POS_AFTER_MIXER(scene_id) ((scene_id) + WB_POS_AFTER_MIXER0)
#define GET_WB_POS_AFTER_POSTPQ(scene_id) ((scene_id) + WB_POS_AFTER_POSTPQ0)
#define GET_WB_POS_BEFORE_PREPQ(prepq_id) ((prepq_id) * 2)
#define GET_WB_POS_AFTER_PREPQ(prepq_id) ((prepq_id) * 2 + 1)

enum dpu_hw_wb_position {
	WB_POS_BEFORE_PREPQ0 = 0,
	WB_POS_AFTER_PREPQ0,
	WB_POS_BEFORE_PREPQ1,
	WB_POS_AFTER_PREPQ1,
	WB_POS_BEFORE_PREPQ2,
	WB_POS_AFTER_PREPQ2,
	WB_POS_BEFORE_PREPQ3,
	WB_POS_AFTER_PREPQ3,
	WB_POS_BEFORE_PREPQ4,
	WB_POS_AFTER_PREPQ4,
	WB_POS_BEFORE_PREPQ5,
	WB_POS_AFTER_PREPQ5,
	WB_POS_BEFORE_PREPQ6,
	WB_POS_AFTER_PREPQ6,
	WB_POS_BEFORE_PREPQ7,
	WB_POS_AFTER_PREPQ7,
	WB_POS_BEFORE_PREPQ8,
	WB_POS_AFTER_PREPQ8,
	WB_POS_BEFORE_PREPQ9,
	WB_POS_AFTER_PREPQ9,
	WB_POS_AFTER_MIXER0,
	WB_POS_AFTER_MIXER1,
	WB_POS_AFTER_MIXER2,
	WB_POS_AFTER_MIXER3,
	WB_POS_AFTER_MIXER4,
	WB_POS_AFTER_MIXER5,
	WB_POS_AFTER_POSTPQ0,
	WB_POS_AFTER_RC,
	WB_POS_AFTER_POSTPQ2,
	WB_POS_AFTER_POSTPQ3,
	WB_POS_AFTER_POSTPQ4,
	WB_POS_AFTER_POSTPQ5,
	WB_POS_AFTER_DEBURNIN,
	WB_POS_AFTER_DSC,
	WB_POS_INVALID,
	WB_POS_MAX = WB_POS_INVALID,
};

#endif /* _DPU_HW_DPU_CTL_OPS_EXTRA_H_ */
