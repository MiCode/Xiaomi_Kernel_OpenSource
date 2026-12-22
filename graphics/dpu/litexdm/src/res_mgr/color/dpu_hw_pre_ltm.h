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

#ifndef _DPU_HW_PRE_LTM_H_
#define _DPU_HW_PRE_LTM_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct plane_color;
/**
 * dpu_hw_pre_ltm_ops - the external interface of tm
 */
struct dpu_hw_pre_ltm_ops {
	/**
	 * enable - enable or disable ltm
	 * @hw: the ltm hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set ltm cfg
	 * @hw: the ltm hardware pointer
	 * @hw_cfg: pointer to tm_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the tm hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_tm - ltm hardware object
 * @hw: the ltm hardware info
 * @blk_cap: the ltm hardware resource and capability
 * @ops: the ltm function table
 */
struct dpu_hw_pre_ltm {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_pre_ltm_ops ops;
};

struct color_preltm_done_event {
	bool enable;
	struct drm_property_blob *preltm_blob;
};

static inline struct dpu_hw_pre_ltm *to_dpu_hw_pre_ltm(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_pre_ltm, hw);
}

/**
 * dpu_hw_pre_ltm_init - init tm hw block with its capability
 * @base: the tm capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_pre_ltm_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);

/**
 * dpu_hw_pre_ltm_deinit - deinit ltm hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_pre_ltm_deinit(struct dpu_hw_blk *hw);

void dpu_pre_ltm_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg);
#endif /* _DPU_HW_TM_H_ */
