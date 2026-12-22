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

#ifndef _DPU_PRE_COLOR_PLATFORM_H_
#define _DPU_PRE_COLOR_PLATFORM_H_

#include <drm/drm_plane.h>
#include "dpu_hw_color.h"
#include "dpu_hw_prepipe_top.h"
#include "dpu_hw_pre_scaler.h"
#include "dpu_hw_tm.h"
#include "dpu_hw_pre_hist.h"
#include "dpu_hw_pre_3dlut.h"
#include "dpu_hw_pre_cmlite.h"
#include "dpu_hw_pre_ltm.h"
#include "dpu_hw_pre_de.h"
#include "dpu_hw_pre_scaler_1d.h"
#include "dpu_hw_pre_hwblur.h"
#include "dpu_color_platform_private.h"

/**
 * dpu_pre_color - the global private dpu pre color instance
 * @v0_hist_event: the rch v0 hist event instance
 * @v0_hw_hist: hw block of pre histogram in RCH-V0
 * @v2_hist_event: the rch v2 hist event instance
 * @v2_hw_hist: hw block of pre histogram in RCH-V2
 * @hw_prepipe_top: hw block of prepipe top
 * @crc_event: the prepq crc event instance
 */
struct dpu_pre_color {
	struct color_hist_event v0_hist_event;
	struct dpu_hw_pre_hist *v0_hw_hist;
	struct color_hist_event v1_hist_event;
	struct dpu_hw_pre_hist *v1_hw_hist;
	struct color_hist_event v2_hist_event;
	struct dpu_hw_pre_hist *v2_hw_hist;
	struct color_hist_event v3_hist_event;
	struct dpu_hw_pre_hist *v3_hw_hist;
	struct color_preltm_done_event preltm_event;
	struct dpu_hw_pre_ltm *hw_ltm;
	struct dpu_hw_prepipe_top *hw_prepipe_top;
	struct color_crc_event crc_event;
};

/**
 * plane_color - the prepq color data structure
 * @property: prepq property array
 * @hw_prepipe_top: pointer to the hw module of prepipe top
 * @hw_scaler: pointer to the hw module of pre scaler
 * @hw_tm: pointer to the hw module of tm
 * @hw_hist: pointer to the hw module of histogram
 * @enabled_features: record all the features enabled
 * @funcs: the callback functions for prepq
 * @color_private: pointer to the global dpu_color instance
 */
struct plane_color {
	struct drm_property *property[PLANE_COLOR_PROP_MAX];

	struct dpu_hw_prepipe_top *hw_prepipe_top;
	struct dpu_hw_pre_scaler *hw_scaler;
	struct dpu_hw_tm *hw_tm;
	struct dpu_hw_pre_hist *hw_hist;
	struct dpu_hw_pre_3dlut *hw_3dlut;

	struct dpu_hw_pre_cmlite *hw_cmlite;
	struct dpu_hw_pre_ltm *hw_ltm;
	struct dpu_hw_pre_de *hw_de;
	struct dpu_hw_pre_scaler_1d *hw_scaler_1d;
	struct dpu_hw_pre_hwblur *hw_hwblur;

	u32 enabled_features;

	void *color_private;

	struct plane_color_funcs *funcs;
};

struct dpu_pre_color_hw_blks {
	struct dpu_hw_prepipe_top *hw_prepipe_top;
	struct dpu_hw_pre_scaler *hw_scaler;
	struct dpu_hw_tm *hw_tm;
	struct dpu_hw_pre_hist *hw_hist;
	struct dpu_hw_pre_3dlut *hw_3dlut;

	struct dpu_hw_pre_cmlite *hw_cmlite;
	struct dpu_hw_pre_ltm *hw_ltm;
	struct dpu_hw_pre_de *hw_de;
	struct dpu_hw_pre_scaler_1d *hw_scaler_1d;
	struct dpu_hw_pre_hwblur *hw_hwblur;
};

#endif /* _DPU_PRE_COLOR_PLATFORM_H_ */
