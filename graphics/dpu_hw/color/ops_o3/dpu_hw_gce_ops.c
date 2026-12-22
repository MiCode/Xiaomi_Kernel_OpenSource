// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#include "dpu_gce.h"
#include "dpu_hw_gce_ops.h"
#include "dpu_color_common.h"

void dpu_hw_gce_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_GCE_ENABLE_CTRL, enable, CMDLIST_WRITE);
}

void dpu_hw_gce_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_gce_cfg *cfg;
	uint32_t val;
	uint32_t i;

	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
	}

	cfg = hw_cfg->data;
	DPU_DEBUG("GCE roi x %d,y %d, w %d, h %d\n", cfg->roi.x, cfg->roi.y, cfg->roi.w, cfg->roi.h);
	DPU_DEBUG("GCE hist_mode %d,tm_mode %d, dst_alpha %d, alpha_step %d, skip_frames %d, debug_en %d\n",
		cfg->hist_mode, cfg->tm_mode, cfg->dst_alpha, cfg->alpha_step, cfg->skip_frames, cfg->debug_en);
	DPU_DEBUG("GCE y_mix_ratio %d, array_global_curve %d, %d, %d, %d, %d, %d\n",
		cfg->y_mix_ratio, cfg->array_global_curve[0], cfg->array_global_curve[1] ,cfg->array_global_curve[2],
		cfg->array_global_curve[3], cfg->array_global_curve[4], cfg->array_global_curve[5]);

	DPU_REG_WRITE(hw, DPU_GCE_FIRST_FRAME_CTRL, cfg->first_frame_en, CMDLIST_WRITE);
	if (cfg->first_frame_en) {
		DPU_REG_WRITE(hw, DPU_GCE_HIST_READ_DONE, 1, CMDLIST_WRITE);
	}
	/* roi */
	val = 0;
	val = MERGE_BITS(val, cfg->roi.x, DPU_GCE_ROI_COOR_ROI_X_SHIFT, 13);
	val = MERGE_BITS(val, cfg->roi.y, DPU_GCE_ROI_COOR_ROI_Y_SHIFT, 12);
	DPU_REG_WRITE(hw, DPU_GCE_ROI_COOR, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->roi.w, DPU_GCE_ROI_SIZE_ROI_W_SHIFT, 13);
	val = MERGE_BITS(val, cfg->roi.h, DPU_GCE_ROI_SIZE_ROI_H_SHIFT, 13);
	DPU_REG_WRITE(hw, DPU_GCE_ROI_SIZE, val, CMDLIST_WRITE);

	/* sub roi */
	for (i = 0; i < 4; i++) {
		DPU_REG_WRITE(hw, SUBROI_X_BASE_0 + (i << 2), cfg->sub_roi[i].x, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_Y_BASE_0 + (i << 2), cfg->sub_roi[i].y, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_W_BASE_0 + (i << 2), cfg->sub_roi[i].w, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_H_BASE_0 + (i << 2), cfg->sub_roi[i].h, CMDLIST_WRITE);
		DPU_DEBUG("GCE sub_roi[%d] x %d,y %d, w %d, h %d\n", i, cfg->sub_roi[i].x, cfg->sub_roi[i].y, cfg->sub_roi[i].w, cfg->sub_roi[i].h);
	}

	DPU_REG_WRITE(hw, DPU_GCE_HIST_MODE_SEL, cfg->hist_mode, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GCE_TM_MODE_SEL, cfg->tm_mode, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->dst_alpha, DPU_GCE_TM_ALPHA_CTRL_DST_ALPHA_SHIFT, 8);
	val = MERGE_BITS(val, cfg->alpha_step, DPU_GCE_TM_ALPHA_CTRL_ALPHA_STEP_SHIFT, 8);
	val = MERGE_BITS(val, cfg->skip_frames, DPU_GCE_TM_ALPHA_CTRL_SKIP_FRAMES_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_GCE_TM_ALPHA_CTRL, val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GCE_DEBUG_CTRL, cfg->debug_en, CMDLIST_WRITE);
	for (i = 0; i < 4; i++) {
		DPU_REG_WRITE(hw, RGB2Y_COEFF_BASE_0 + (i << 2), cfg->array_r2y[i], CMDLIST_WRITE);
		DPU_DEBUG("GCE array_r2y[%d]  %d\n", i, cfg->array_r2y[i]);
	}
	DPU_REG_WRITE(hw, DPU_GCE_Y_MIX_RATIO, cfg->y_mix_ratio, CMDLIST_WRITE);
	for (i = 0; i < 32; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->array_global_curve[i*2], DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_0_SHIFT, 10);
		val = MERGE_BITS(val, cfg->array_global_curve[i*2 + 1], DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_1_SHIFT, 10);
		DPU_REG_WRITE(hw, DPU_GCE_GLOBAL_CURVE0 + (i << 2), val, CMDLIST_WRITE);
	}

	val = 0;
	val = DPU_REG_READ(hw, DPU_GCE_CUR_ALPHA);
	DPU_COLOR_DEBUG("GCE read cur_alpha(0:7) %d\n", val);
}

void dpu_hw_gce_flush(struct dpu_hw_blk *hw, bool use_cpu)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (use_cpu) {
		DPU_REG_WRITE(hw, DPU_GCE_CURVE_WRITE_DONE, 1, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, DPU_GCE_CURVE_WRITE_DONE, 1, CMDLIST_WRITE);
	}

	DPU_COLOR_DEBUG("gce done\n");
}

void dpu_hw_gce_get(struct dpu_hw_blk *hw, void *data)
{
	uint32_t i;
	struct dpu_gce_data *tbl_data;

	if (!hw || !data) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	tbl_data = (struct dpu_gce_data *)data;
	for (i = 0; i < 128; i++) {
		tbl_data->hist[i] = DPU_REG_READ(hw, GLOBAL_HIST_BASE_0 + (i << 2)) & DPU_GCE_GLOBAL_HIST_48_ARRAY_GLOBAL_HIST_48_MASK;
	}
	DPU_COLOR_DEBUG("gce hist[0]%d, hist[1]%d, hist[2]%d, hist[3]%d, hist[4]%d, hist[100]%d, hist[101]%d, hist[102]%d, hist[103]%d, hist[104]%d\n",
		tbl_data->hist[0], tbl_data->hist[1], tbl_data->hist[2], tbl_data->hist[3], tbl_data->hist[4],
		tbl_data->hist[100], tbl_data->hist[101], tbl_data->hist[102], tbl_data->hist[103], tbl_data->hist[104]);
	DPU_REG_WRITE(hw, DPU_GCE_HIST_READ_DONE, 1, DIRECT_WRITE);
}

void dpu_hw_gce_status_dump(struct dpu_hw_blk *hw)
{
	dpu_gce_enable_ctrl_t en_ctrl;
	dpu_gce_roi_coor_t roi_coor;
	dpu_gce_roi_size_t roi_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_GCE_ENABLE_CTRL);
	roi_coor.val = DPU_REG_READ(hw, DPU_GCE_ROI_COOR);
	roi_size.val = DPU_REG_READ(hw, DPU_GCE_ROI_SIZE);

	DPU_COLOR_INFO("gce: en=%d, roi=(%d, %d, %d, %d)\n",
		en_ctrl.reg.enable,
		roi_coor.reg.roi_x,
		roi_coor.reg.roi_y,
		roi_size.reg.roi_w,
		roi_size.reg.roi_h);
}