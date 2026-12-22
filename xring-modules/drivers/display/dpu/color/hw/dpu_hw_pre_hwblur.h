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

#ifndef _DPU_HW_PRE_HW_BLUR_H_
#define _DPU_HW_PRE_HW_BLUR_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct drm_plane;
struct plane_color;
struct plane_color_state;

/**
 * dpu_hw_pre_hwblur_ops - the external interface of hwblur
 */
struct dpu_hw_pre_hwblur_ops {
	/**
	 * enable - enable or disable hwblur
	 * @hw: the hwblur hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set hwblur cfg
	 * @hw: the hwblur hardware pointer
	 * @hw_cfg: pointer to tm_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the hwblur hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);

	/**
	 * status_dump - hw status dump
	 * @hw: the hwblur hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_pre_hwblur - hwblur hardware object
 * @hw: the hwblur hardware info
 * @blk_cap: the hwblur hardware resource and capability
 * @ops: the hwblur function table
 */
struct dpu_hw_pre_hwblur {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_pre_hwblur_ops ops;
};

static inline struct dpu_hw_pre_hwblur *to_dpu_hw_pre_hwblur(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_pre_hwblur, hw);
}

/**
 * dpu_hw_pre_hwblur_init - init hwblur hw block with its capability
 * @base: the hwblur capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_pre_hwblur_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_pre_hwblur_deinit - deinit de hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_pre_hwblur_deinit(struct dpu_hw_blk *hw);

void dpu_pre_blur_create_property(struct drm_plane *plane,
		struct plane_color *color);

void dpu_pre_blur_commit(struct plane_color *color,
		struct plane_color_state *color_state,
		struct prepq_hw_cfg *hw_cfg);

void dpu_pre_blur_status_dump(struct plane_color *color);

#endif /* _DPU_HW_TM_H_ */
