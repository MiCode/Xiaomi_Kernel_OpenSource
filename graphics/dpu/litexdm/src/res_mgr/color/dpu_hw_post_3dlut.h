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

#ifndef _DPU_HW_POST_3DLUT_H_
#define _DPU_HW_POST_3DLUT_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct color_postpq;
/**
 * dpu_hw_post_3dlut_ops - the external interface of post 3dlut
 */
struct dpu_hw_post_3dlut_ops {
	/**
	 * enable - enable or disable the post 3dlut module
	 * @hw: the pre_3dlut hardware pointer
	 * @ctrl: true for enabling or false for disabling
	 * @config: pointer to layer config
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable, struct layer_config *config);

	/**
	 * set_3dlut - set 3dlut table
	 * @hw: the post_3dlut hardware pointer
	 * @hw_cfg: pointer to postpq_hw_cfg
	 */
	void (*set_3dlut)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the post_3dlut hardware pointer
	 * @use_cpu: use or not cpu to cfg reg
	 */
	void (*flush)(struct dpu_hw_blk *hw, bool use_cpu, struct layer_config *config);

	/**
	 * get_3dlut - get 3dlut data for debug
	 * @hw: the post_3dlut hardware pointer
	 * @tbl_data: pointer to 3dlut data
	 */
	void (*get_3dlut)(struct dpu_hw_blk *hw, void *tbl_data);
};

/**
 * dpu_hw_post_3dlut - post 3dlut hardware object
 * @hw: the post 3dlut hardware info
 * @blk_cap: the post 3dlut hardware resource and capability
 * @ops: the post 3dlut function table
 */
struct dpu_hw_post_3dlut {
	struct dpu_hw_blk hw;
	const struct dpu_post_3dlut_cap *blk_cap;

	struct dpu_hw_post_3dlut_ops ops;
};

static inline struct dpu_hw_post_3dlut *
	to_dpu_hw_post_3dlut(struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_3dlut, hw);
}

/**
 * dpu_hw_post_3dlut_init - init post 3dlut hw block with its capability
 * @cap: the post 3dlut capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_3dlut_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);

/**
 * dpu_hw_post_3dlut_deinit - deinit post 3dlut hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_3dlut_deinit(struct dpu_hw_blk *hw);

void postpq_3dlut_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_3dlut_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_3dlut_flush(struct color_postpq *postpq);

#endif /* _DPU_HW_POST_3DLUT_H_ */
