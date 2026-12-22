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

#ifndef _DPU_POST_COLOR_PLATFORM_H_
#define _DPU_POST_COLOR_PLATFORM_H_

#include <drm/drm_crtc.h>
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_3dlut.h"
#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_post_acad.h"
#include "dpu_hw_post_hist.h"
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_color_matrix.h"
#include "dpu_pq_modules.h"
#include "dpu_color_platform_private.h"
#include <display/xring_dpu_color.h>
#include "dpu_hw_color.h"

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
 * @dirty_list: dirty feature list
 * @history_list: store feature list
 * @enabled_features: enabled feature
 * @rc_region: rc region
 * @funcs: the callback functions for postpq
 * @lut3d_tag: 3dlut ping pong status record
 * @usrgma_tag:user gamma ping pong status record
 */
struct color_postpq {
	struct dpu_hw_post_gamma *hw_gamma;
	struct dpu_hw_post_3dlut *hw_3dlut;
	struct dpu_hw_postpq_top *hw_pq_top;
	struct dpu_hw_postpre_proc *hw_pre_proc;
	struct dpu_hw_post_hist *hw_hist;
	struct dpu_hw_post_scaler *hw_scaler;

	struct dpu_hw_post_color_matrix *hw_color_matrix;
	struct dpu_hw_post_gce *hw_gce;
	struct dpu_hw_post_lm *hw_lm;
	struct dpu_hw_post_cm *hw_cm;
	struct dpu_hw_post_de *hw_de;
	struct dpu_hw_post_lpus *hw_lpus;
	struct dpu_hw_post_spr *hw_spr;
	struct dpu_hw_post_demura *hw_demura;
	struct dpu_hw_post_demura_dcmp *hw_demura_dcmp;
	struct dpu_hw_post_deburnin *hw_deburnin;
	struct dpu_hw_post_deburnin_dcmp *hw_deburn_in_dcmp;

	struct list_head feature_list;
	struct list_head dirty_list;
	struct list_head history_list;

	u64 enabled_features;
	struct dpu_region rc_region;
	struct color_postpq_funcs *funcs;

	struct color_hist_event hist_event;
	struct color_base_event lpus_event;
	struct color_base_event lm_event;
	struct color_base_event gce_event;
	struct color_base_event insp_event;
	struct color_base_event postpipe_irq_event;
	struct pingpong_tag lut3d_tag;
	struct pingpong_tag usrgma_tag;
};

#endif /* _DPU_POST_COLOR_PLATFORM_H_ */
