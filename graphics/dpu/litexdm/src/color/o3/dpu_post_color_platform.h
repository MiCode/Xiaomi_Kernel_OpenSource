/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2024 XRing Technologies Co., Ltd.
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

#ifndef _DPU_POST_COLOR_PLATFORM_H_
#define _DPU_POST_COLOR_PLATFORM_H_

#include "dpu_list.h"
#include "dpu_color_internal.h"
#include "dpu_pq_modules.h"
#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_3dlut.h"
#include "dpu_hw_post_acad.h"
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_hist.h"
#include "dpu_hw_tm.h"

#include "dpu_hw_post_cm.h"
#include "dpu_hw_post_color_matrix.h"
#include "dpu_hw_post_de.h"
#include "dpu_hw_post_gce.h"
#include "dpu_hw_post_lm.h"
#include "dpu_hw_post_rc.h"
#include "dpu_hw_post_spr.h"
#include "dpu_color_platform_private.h"

/**
 * color_postpq - the postpq color data structure
 * @hw_gamma: point to post gamma object
 * @hw_3dlut: point to post 3dlut object
 * @hw_pq_top: point to post pq_top object
 * @hw_pre_proc: point to post pre proc object
 * @hw_acad: point to acad object
 * @hw_hist: point to post hist object
 * @hw_scaler: point to post scaler object
 * @feature_list: post pq feature list
 * @enabled_features: record all the features enabled
 * @funcs: the callback functions for postpq
 * @scaler: point to post scl param struct
 * @enable: postpq enable flag
 */
struct color_postpq {
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_postpq_top *hw_pq_top;
	struct dpu_hw_postpre_proc *hw_pre_proc;
	struct dpu_hw_post_gce *hw_gce;
	struct dpu_hw_post_lm *hw_lm;
	struct dpu_hw_post_cm *hw_cm;
	struct dpu_hw_post_de *hw_de;
	struct dpu_hw_post_scaler *hw_scaler;
	struct dpu_hw_post_hist *hw_hist;
	struct dpu_hw_post_color_matrix *hw_color_matrix;
	struct dpu_hw_post_gamma *hw_gamma;
	struct dpu_hw_post_3dlut *hw_3dlut;
	struct dpu_hw_post_spr *hw_spr;

	struct list_head feature_list;
	uint64_t enabled_features;
	struct dpu_region rc_region;
	struct color_postpq_funcs *funcs;

	bool enable;
	bool dither_lite_en;
	bool r2y_en;
	bool y2r_en;
	dpu_gce_param_t *gce;
	dpu_lm_param_t *lm;
	dpu_cm_param_t *cm;
	dpu_de_param_t *de;
	dpu_spr_param_t *spr;
	dpu_post_color_matrix_param_t *color_matrix;

	dpu_ltm_param_t *ltm;
	dpu_matrix_3x4_param_t *mulmatrix;
	dpu_csc_matrix_param_t *r2y;
	dpu_csc_matrix_param_t *y2r;
	dpu_scl2d_v1_param_t *scaler;
	dpu_lut3d_v1_param_t *lut3d;
	dpu_matrix_3x3_param_t *cscmatrix;
	dpu_gamma_param_t *gma;
	dpu_dither_param_t *dither;
	dpu_hist_param_t *hist;
	dpu_rc_param_t *rc;
};

void dpu_mixer_color_postpq_init(struct color_postpq *postpq,
		display_post_t *in_post);
int32_t postpq_hw_blk_resource_get(struct color_postpq *postpq, int16_t id);
#endif
