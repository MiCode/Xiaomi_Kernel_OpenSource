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

#ifndef _DPU_POST_COLOR_H_
#define _DPU_POST_COLOR_H_

#include <drm/drm_crtc.h>
#include "dpu_post_color_platform.h"
struct dpu_res_mgr_ctx;
struct dpu_crtc;
/**
 * postpq_property_node - the property node data structure
 * @feature: the color feature in post pq
 * @prop_id: property id
 * @prop_flags: property flags
 * @prop_val: property value
 * @blob_ptr: point to blob property
 * @blob_size: blob size
 * @feature_head: list head of features
 * @dirty_head: dirty list head of features
 * @history_head: store list head of features
 * @is_stored: record feature whether stored
 */
struct postpq_property_node {
	u32 feature;
	u32 prop_id;
	u32 prop_flags;
	uint64_t prop_val;
	void *blob_ptr;
	u32 blob_size;

	struct list_head feature_head;
	struct list_head dirty_head;
	struct list_head history_head;
	bool is_stored;
};

/**
 * color_postpq_prop - the postpq property data structure
 * @flags: drm property flags
 * @value: property value
 * @blob_ptr: point to blob property
 */
struct color_postpq_prop {
	uint32_t flags;
	uint64_t value;
	void *blob_ptr;
};

/**
 * color_postpq_state - the postpq state data structure
 * @color_postpq_prop: post pq feature property
 * @dirty: dirt flag for each feature
 */
struct color_postpq_state {
	struct color_postpq_prop prop[DPU_CRTC_POSTPQ_FEATURE_MAX];
	u32 dirty[DPU_CRTC_POSTPQ_FEATURE_MAX];
};

/**
 * dpu_crtc_color_postpq_init - create the post-color instance for each crtc
 */
int dpu_crtc_color_postpq_init(struct drm_crtc *crtc);

/**
 * dpu_crtc_postpq_deinit - destroy the post-color instance
 */
void dpu_crtc_color_postpq_deinit(struct drm_crtc *crtc);

/**
 * dpu_res_helper_postpq_resource_release - release platform postpq resource
 */
void dpu_res_helper_postpq_resource_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc);
/**
 * dpu_res_helper_postpq_resource_reserve - reserve platform postpq resource
 */
void dpu_res_helper_postpq_resource_reserve(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc, u32 index, int blk_id);

/**
 * dpu_hw_postpq_blks_prepare - postpq block prepare
 */
void dpu_hw_postpq_blks_prepare(struct color_postpq *pq, s64 *node_id);

/**
 * color_postpq_get - private function to get the postpq instance
 */
struct color_postpq *color_postpq_get(struct drm_crtc *crtc);
#endif /* _DPU_POST_COLOR_H_ */
