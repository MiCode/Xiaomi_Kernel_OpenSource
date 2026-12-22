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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_HW_BASE_OPS_H_
#define _DPU_HW_BASE_OPS_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct color_postpq;

enum dpu_hw_pq_modules {
	HW_POST_3DLUT,
	HW_POST_ACAD,
	HW_POST_CM,
	HW_POST_COLOR_MATRIX,
	HW_POST_DE,
	HW_POST_DEBURNIN_DCMP,
	HW_POST_DEBURNIN,
	HW_POST_DEMURA_DCMP,
	HW_POST_DEMURA,
	HW_POST_GAMMA,
	HW_POST_GCE,
	HW_POST_HIST,
	HW_POST_INSPECT,
	HW_POST_LM,
	HW_POST_LPUS,
	HW_POST_RC,
	HW_POST_SCALER,
	HW_POST_SPR,
	HW_POST_PQ_TOP,
	HW_POST_PRE_PROC,
	HW_PRE_3DLUT,
	HW_PRE_CMLITE,
	HW_PRE_DE,
	HW_PRE_HIST,
	HW_PRE_HWBLUR,
	HW_PRE_LTM,
	HW_PRE_SCALER_1D,
	HW_PRE_SCALER,
	HW_PRE_PREPIPE_TOP,
	HW_PRE_TM,
	HW_PQ_MODULE_MAX,
};

int dpu_hw_pq_base_cap_init(struct dpu_hw_blk *hw, struct dpu_hw_base *cap,
		struct dpu_iomem *base_mem);

#endif /* _DPU_HW_BASE_OPS_H_ */
