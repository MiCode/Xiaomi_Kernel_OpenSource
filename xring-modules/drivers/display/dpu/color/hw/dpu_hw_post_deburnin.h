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

#ifndef _DPU_HW_POST_DEBURIN_H_
#define _DPU_HW_POST_DEBURIN_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
#include "dpu_hw_post_deburnin_dcmp.h"

struct color_postpq;
/**
 * dpu_hw_post_deburnin_ops - the external interface of deburnin
 */
struct dpu_hw_post_deburnin_ops {
	/**
	 * enable - enable or disable deburnin
	 * @hw: the deburnin hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set deburnin cfg
	 * @hw: the deburnin hardware pointer
	 * @hw_cfg: pointer to deburnin_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the deburnin hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);

	/**
	 * status_dump - hw status dump
	 * @hw: the deburnin hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_post_deburnin - deburnin hardware object
 * @hw: the deburnin hardware info
 * @blk_cap: the deburnin hardware resource and capability
 * @ops: the deburnin function table
 */
struct dpu_hw_post_deburnin {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_post_deburnin_ops ops;
};

static inline struct dpu_hw_post_deburnin *to_dpu_hw_post_deburnin(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_deburnin, hw);
}

/**
 * dpu_hw_post_deburnin_init - init de hw block with its capability
 * @base: the deburnin capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_deburnin_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_post_deburnin_deinit - deinit de hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_deburnin_deinit(struct dpu_hw_blk *hw);

void postpq_deburn_in_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_deburn_in_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_deburnin_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq);

void postpq_deburn_in_status_dump(struct color_postpq *postpq);

#endif /* _DPU_HW_TM_H_ */
