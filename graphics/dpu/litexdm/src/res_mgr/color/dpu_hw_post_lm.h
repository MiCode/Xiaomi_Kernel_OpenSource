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

#ifndef _DPU_HW_POST_LM_H_
#define _DPU_HW_POST_LM_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct color_postpq;
/**
 * dpu_hw_post_lm_ops - the external interface of lm
 */
struct dpu_hw_post_lm_ops {
	/**
	 * enable - enable or disable lm
	 * @hw: the lm hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set lm cfg
	 * @hw: the lm hardware pointer
	 * @hw_cfg: pointer to lm_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the lm hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw, bool use_cpu);

	/**
	 * get - get module configurations
	 * @hw: the lm hardware pointer
	 */
	void (*get)(struct dpu_hw_blk *hw, void *data);
};

/**
 * dpu_hw_post_lm - lm hardware object
 * @hw: the lm hardware info
 * @blk_cap: the lm hardware resource and capability
 * @ops: the lm function table
 */
struct dpu_hw_post_lm {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_post_lm_ops ops;
};

static inline struct dpu_hw_post_lm *to_dpu_hw_post_lm(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_lm, hw);
}

/**
 * dpu_hw_post_lm_init - init de hw block with its capability
 * @base: the lm capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_lm_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);

/**
 * dpu_hw_post_lm_deinit - deinit de hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_lm_deinit(struct dpu_hw_blk *hw);

void postpq_lm_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_lm_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_lm_flush(struct color_postpq *postpq);

#endif /* _DPU_HW_TM_H_ */
