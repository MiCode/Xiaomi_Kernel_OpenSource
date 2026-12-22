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

#ifndef _DPU_PRE_COLOR_H_
#define _DPU_PRE_COLOR_H_

#include <drm/drm_plane.h>
#include <display/xring_dpu_drm.h>
#include "dpu_pre_color_platform.h"

/**
 * struct prepq_property_value - the member of property value array
 *                               for each drm object
 * @value: property value
 * @blob: Pointer to blob property, if available
 */
struct prepq_property_value {
	uint64_t value;
	struct drm_property_blob *blob;
};

struct plane_color_state {
	struct prepq_property_value prop_value[PLANE_COLOR_PROP_MAX];

	/* packed prepq EN bitmap + scalars, see dpu_plane_prepq_ext_state */
	struct dpu_plane_prepq_ext_state prepq_ext;
};

struct dpu_res_mgr_ctx;
struct dpu_pre_color_hw_blks;

/**
 * dpu_pre_color_init - create the pre-color instance for each plane
 */
int dpu_pre_color_init(struct drm_plane *plane);

/**
 * dpu_pre_color_deinit - destroy the pre-color instance
 */
void dpu_pre_color_deinit(struct drm_plane *plane);

/**
 * dpu_pre_color_set_cmd_node - update the cmd node for each plane
 */
void dpu_pre_color_set_cmd_node(struct plane_color *color, s64 *cmd_node);

int dpu_pre_color_hw_blk_release(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color);

int dpu_pre_color_hw_blk_reserve(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color, u8 extender_mode, u32 pipe, u32 rch_id, enum dpu_crtc_side crtc_side);

void dpu_pre_color_hw_blk_update(struct plane_color *color,
		struct dpu_pre_color_hw_blks *color_hw_blks);

void dpu_pre_color_status_dump(struct dpu_pre_color_hw_blks *color_hw);

#endif /* _DPU_PRE_COLOR_H_ */
