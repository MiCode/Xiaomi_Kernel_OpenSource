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

#ifndef _DPU_HW_BASE_OPS_H_
#define _DPU_HW_BASE_OPS_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_plane.h"

struct color_postpq;

enum dpu_hw_pq_modules {
	HW_POST_3DLUT,
	HW_POST_ACAD,
	HW_POST_CM,
	HW_POST_COLOR_MATRIX,
	HW_POST_DE,
	HW_POST_DEBURNIN_DCMP,
	HW_POST_DEBURNIN,
	HW_POST_DEMURA_DCMP,
	HW_POST_DEMURA,
	HW_POST_GAMMA,
	HW_POST_GCE,
	HW_POST_HIST,
	HW_POST_INSPECT,
	HW_POST_LM,
	HW_POST_LPUS,
	HW_POST_RC,
	HW_POST_SCALER,
	HW_POST_SPR,
	HW_POST_PQ_TOP,
	HW_POST_PRE_PROC,
	HW_PRE_3DLUT,
	HW_PRE_CMLITE,
	HW_PRE_DE,
	HW_PRE_HIST,
	HW_PRE_HWBLUR,
	HW_PRE_LTM,
	HW_PRE_SCALER_1D,
	HW_PRE_SCALER,
	HW_PRE_PREPIPE_TOP,
	HW_PRE_TM,
	HW_PQ_MODULE_MAX,
};

int dpu_hw_pq_base_cap_init(struct dpu_hw_blk *hw, struct dpu_hw_base *cap,
		struct dpu_iomem *base_mem);

void color_crtc_create_blob_property(struct drm_crtc *crtc,
		struct color_postpq *postpq, char *name, u32 feature, u32 blob_sz);

void color_crtc_create_range_property(struct drm_crtc *crtc,
		struct color_postpq *postpq, char *name, u32 feature,
		uint64_t min, uint64_t max);

void color_create_blob_property(struct drm_plane *plane,
		struct plane_color *color, char *name, u32 prop_index);

void color_create_range_property(struct drm_plane *plane,
		struct plane_color *color, char *name, u32 prop_index,
		uint64_t min, uint64_t max);

int color_property_index_get(struct plane_color *color,
		struct drm_property *property);
#endif /* _DPU_HW_BASE_OPS_H_ */
