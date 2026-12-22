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

#ifndef _DPU_HW_TM_OPS_H_
#define _DPU_HW_TM_OPS_H_

#include "dpu_hw_color.h"

// gtm
void dpu_hw_gtm_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_hw_gtm_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg);
void dpu_hw_gtm_flush(struct dpu_hw_blk *hw);
void dpu_hw_gtm_status_dump(struct dpu_hw_blk *hw);

// gtm lite
void dpu_hw_gtm_lite_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_hw_gtm_lite_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg);
void dpu_hw_gtm_lite_flush(struct dpu_hw_blk *hw);
void dpu_hw_gtm_lite_status_dump(struct dpu_hw_blk *hw);

#endif
