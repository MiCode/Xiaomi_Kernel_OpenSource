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

#ifndef _DPU_HW_POST_LPUS_H_
#define _DPU_HW_POST_LPUS_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"
struct color_postpq;
/**
 * dpu_hw_post_lpus_ops - the external interface of lpus
 */
struct dpu_hw_post_lpus_ops {
	/**
	 * enable - enable or disable lpus
	 * @hw: the lpus hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * set - set lpus cfg
	 * @hw: the lpus hardware pointer
	 * @hw_cfg: pointer to lpus_hw_cfg
	 */
	void (*set)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);

	/**
	 * flush - flush module configurations
	 * @hw: the lpus hardware pointer
	 */
	void (*flush)(struct dpu_hw_blk *hw);

	/**
	 * flush - flush module configurations
	 * @hw: the lpus hardware pointer
	 */
	void (*get)(struct dpu_hw_blk *hw, void *data);

	/**
	 * status_dump - hw status dump
	 * @hw: the lpus hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_post_lpus - lpus hardware object
 * @hw: the lpus hardware info
 * @blk_cap: the lpus hardware resource and capability
 * @ops: the lpus function table
 */
struct dpu_hw_post_lpus {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;
	struct dpu_hw_post_lpus_ops ops;
};

static inline struct dpu_hw_post_lpus *to_dpu_hw_post_lpus(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_post_lpus, hw);
}

/**
 * dpu_hw_post_lpus_init - init de hw block with its capability
 * @base: the lpus capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_post_lpus_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_post_lpus_deinit - deinit de hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_post_lpus_deinit(struct dpu_hw_blk *hw);

void postpq_lpus_enable(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_lpus_commit(struct drm_crtc *crtc,
	struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_lpus_flush(struct color_postpq *postpq);

void postpq_lpus_create_property(
	struct drm_crtc *crtc, struct color_postpq *postpq);

int color_postpq_lpus_event_cb(struct drm_crtc *crtc);

int color_postpq_lpus_event_cb_v1(struct drm_crtc *crtc);

int color_postpq_lpus_event_enable(struct drm_crtc *crtc,
		bool enable, void *event);

void postpq_lpus_status_dump(struct color_postpq *postpq);

#endif /* _DPU_HW_TM_H_ */
