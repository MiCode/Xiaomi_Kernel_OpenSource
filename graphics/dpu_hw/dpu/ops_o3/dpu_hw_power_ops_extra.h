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

#ifndef _DPU_HW_POWER_OPS_EXTRA_H_
#define _DPU_HW_POWER_OPS_EXTRA_H_

#include "dpu_osal.h"
#include "dpu_hw_init_module_ops.h"

enum dpu_partition_type {
	DPU_PARTITION_0 = 0,
	DPU_PARTITION_1 = 1,
	DPU_PARTITION_2 = 2,
	DPU_PARTITION_3 = 3,
	DPU_PARTITION_MAX_NUM,
};

/* profile for low temp，need differ from profile0-4 */
#define DPU_PROFILE_LOWTEMP 10

enum {
	DPU_PROFILE_0 = 0, // 0.55v profile
	DPU_PROFILE_1 = 1, // 0.6v profile
	DPU_PROFILE_2 = 2, // 0.65v profile
	DPU_PROFILE_3 = 3, // 0.75v profile
	DPU_PROFILE_4 = 4, // 0.8v profile
	DPU_PROFILE_MAX_NUM = 5,
};

#endif /* _DPU_HW_POWER_OPS_EXTRA_H_ */
