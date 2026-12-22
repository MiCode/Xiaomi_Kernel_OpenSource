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

#ifndef _DPU_HW_PRE_SCALER_1D_H_
#define _DPU_HW_PRE_SCALER_1D_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct plane_color;
/**
 * dpu_hw_pre_scaler_1d_ops - the external interface of pre scaler_1d
 */
struct dpu_hw_pre_scaler_1d_ops {
	/**
	 * enable - enable or disable scaler_1d
	 * @hw: the scaler_1d hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set pre scaler_1d parameter
	 * @hw: the pre scaler_1d hardware pointer
	 * @hw_cfg: pointer to prepq_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the pre scaler_1d hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_pre_scaler_1d - pre scaler hardware object
 * @hw: the pre scaler_1d hardware info
 * @blk_cap: the pre scaler_1d hardware resource and capability
 * @ops: the pre scaler_1d function table
 */
struct dpu_hw_pre_scaler_1d {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_pre_scaler_1d_ops ops;
};

static inline struct dpu_hw_pre_scaler_1d *to_dpu_hw_pre_scaler_1d(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_pre_scaler_1d, hw);
}

/**
 * dpu_hw_pre_scaler_1d_init - init pre scaler_1d hw block with its capability
 * @base: the pre scaler_1d capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_pre_scaler_1d_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);

/**
 * dpu_hw_pre_scaler_1d_deinit - deinit pre scaler_1d hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_pre_scaler_1d_deinit(struct dpu_hw_blk *hw);

void dpu_pre_scaler_1d_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg);
#endif /* _DPU_HW_PRE_SCALER_H_ */
