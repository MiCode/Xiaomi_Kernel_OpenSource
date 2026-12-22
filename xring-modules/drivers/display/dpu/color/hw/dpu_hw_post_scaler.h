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

#ifndef _DPU_HW_POST_SCALER_H_
#define _DPU_HW_POST_SCALER_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct color_postpq;
/**
 * dpu_hw_post_scaler_ops - the external interface of post scaler
 */
struct dpu_hw_post_scaler_ops {
	/**
	 * enable - enable or disable the post scaler
	 * @hw: the post scaler hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * dump_enable - enable or disable the post scaler debug reg
	 * @hw: the post scaler hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*dump_enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set post scaler parameter
	 * @hw: the post scaler hardware pointer
	 * @hw_cfg: pointer to postpq_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the post scaler hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);

	/**
	 * get - get post scaler register parameter
	 * @hw: the post scaler hardware pointer
	 */
	void (*get)(struct dpu_hw_blk *hw,
		u16 base_idx, u16 end_idx, void *data);

	/**
	 * status_dump - hw status dump
	 * @hw: the post scaler hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_post_scaler - post scaler hardware object
 * @hw: the post scaler hardware info
 * @blk_cap: the post scaler hardware resource and capability
 * @ops: the post scaler function table
 */
struct dpu_hw_post_scaler {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_post_scaler_ops ops;
};

static inline struct dpu_hw_post_scaler *to_dpu_hw_post_scaler(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_scaler, hw);
}

/**
 * dpu_hw_post_scaler_init - init post scaler hw block with its capability
 * @base: the post scaler capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_scaler_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_post_scaler_deinit - deinit post scaler hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_scaler_deinit(struct dpu_hw_blk *hw);

void postpq_scaler_commit_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_scaler_enable_o3(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_scaler_flush(struct color_postpq *postpq);

void postpq_scaler_create_property_o3(
		struct drm_crtc *crtc, struct color_postpq *postpq);

void postpq_scaler_status_dump(struct color_postpq *postpq);

#endif /* _DPU_HW_POST_SCALER_H_ */
