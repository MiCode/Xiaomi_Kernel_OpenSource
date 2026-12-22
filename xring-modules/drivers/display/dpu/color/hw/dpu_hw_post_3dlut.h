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

#ifndef _DPU_HW_POST_3DLUT_H_
#define _DPU_HW_POST_3DLUT_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct color_postpq;
/**
 * dpu_hw_post_3dlut_ops - the external interface of post 3dlut
 */
struct dpu_hw_post_3dlut_ops {
	/**
	 * enable - enable or disable the post 3dlut module
	 * @hw: the post_3dlut hardware pointer
	 * @enable: true for enabling or false for disabling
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
	 */
	void (*flush)(struct dpu_hw_blk *hw, bool use_cpu, struct layer_config *config);

	/**
	 * get_3dlut - get 3dlut data for debug
	 * @hw: the post_3dlut hardware pointer
	 * @tbl_data: pointer to 3dlut data
	 */
	void (*get_3dlut)(struct dpu_hw_blk *hw, void *tbl_data);

	/**
	 * get_flag - get 3dlut pingpong flag
	 * @hw: the post_3dlut hardware pointer
	 * @pong_flag: pointer to 3dlut pingpong flag
	 */
	void (*get_flag)(struct dpu_hw_blk *hw, bool *pong_flag);

	/**
	 * status_dump - hw status dump
	 * @hw: the post 3dlut hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_post_3dlut - post 3dlut hardware object
 * @hw: the post 3dlut hardware info
 * @blk_cap: the post 3dlut hardware resource and capability
 * @ops: the post 3dlut function table
 */
struct dpu_hw_post_3dlut {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_post_3dlut_ops ops;
};

static inline struct dpu_hw_post_3dlut *
	to_dpu_hw_post_3dlut(struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_3dlut, hw);
}

/**
 * dpu_hw_post_3dlut_init - init post 3dlut hw block with its capability
 * @base: the post 3dlut capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_3dlut_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_post_3dlut_deinit - deinit post 3dlut hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_3dlut_deinit(struct dpu_hw_blk *hw);

void postpq_3dlut_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_3dlut_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_3dlut_flush_v1(struct color_postpq *postpq);

void postpq_3dlut_flush(struct color_postpq *postpq);

void postpq_dpp_3dlut_create_property_o3(
		struct drm_crtc *crtc, struct color_postpq *postpq);

void postpq_3dlut_get_pingpong(struct color_postpq *postpq);

void postpq_3dlut_status_dump(struct color_postpq *postpq);

#endif /* _DPU_HW_POST_3DLUT_H_ */
