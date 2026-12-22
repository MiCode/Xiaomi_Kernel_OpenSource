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

#ifndef _DPU_HW_POSTPRE_PROC_H_
#define _DPU_HW_POSTPRE_PROC_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct color_postpq;
/**
 * dpu_hw_postpre_proc_ops - the external interface of post
 */
struct dpu_hw_postpre_proc_ops {
	/**
	 * feature_enable - enable or disable the post pre process module
	 * currently contain: eotf, mul_matrix, oetf
	 * @hw: the post_pre_proc hardware pointer
	 * @ctrl: true for enabling or false for disabling
	 */
	void (*feature_enable)(struct dpu_hw_blk *hw,
			struct postpq_feature_ctrl *ctrl);

	/**
	 * set_eotf - set eotf cfg
	 * @hw: the post pre process hardware pointer
	 * @hw_cfg: pointer to post_pre_proc_hw_cfg
	 */
	void (*set_eotf_oetf)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * set_mul_matrix - set mul matrix cfg
	 * @hw: the post pre process hardware pointer
	 * @hw_cfg: pointer to post_pre_proc_hw_cfg
	 */
	void (*set_mul_matrix)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the postpq_top hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_postpre_proc - post pre proc hardware object
 * @hw: the post pre proc hardware info
 * @blk_cap: the post pre proc hardware resource and capability
 * @ops: the post pre proc function table
 */
struct dpu_hw_postpre_proc {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_postpre_proc_ops ops;
};

static inline struct dpu_hw_postpre_proc *
	to_dpu_hw_postpre_proc(struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_postpre_proc, hw);
}

/**
 * dpu_hw_postpre_proc_init - init postpre_proc hw block with its capability
 * @base: the post capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_postpre_proc_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_postpre_proc_deinit - deinit postpre_proc hw block
 * @hw: base hw block pointer
 */
void dpu_hw_postpre_proc_deinit(struct dpu_hw_blk *hw);

void postpq_ltm_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq);

void postpq_ltm_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_ltm_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_mul_matrix_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_mul_matrix_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_pre_proc_flush(struct color_postpq *postpq);
#endif /* _DPU_HW_POSTPRE_PROC_H_ */
