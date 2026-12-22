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

#ifndef _DPU_HW_PRE_SCALER_1D_H_
#define _DPU_HW_PRE_SCALER_1D_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct drm_plane;
struct plane_color;
struct plane_color_state;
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

	/**
	 * get - get pre scaler_1d register parameter
	 * @hw: the pre scaler_1d hardware pointer
	 */
	void (*get)(struct dpu_hw_blk *hw,
		u16 base_idx, u16 end_idx, void *data);

	/**
	 * status_dump - hw status dump
	 * @hw: the pre scaler_1d hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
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
struct dpu_hw_blk *dpu_hw_pre_scaler_1d_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_pre_scaler_1d_deinit - deinit pre scaler_1d hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_pre_scaler_1d_deinit(struct dpu_hw_blk *hw);

void dpu_pre_scaler_1d_create_property(struct drm_plane *plane,
		struct plane_color *color);

void dpu_pre_scaler_1d_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg);

void dpu_pre_scaler_1d_status_dump(struct plane_color *color);

#endif /* _DPU_HW_PRE_SCALER_H_ */
