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

#include "dpu_lm.h"
#include "dpu_hw_lm_ops.h"
#include "dpu_color_common.h"

void dpu_hw_lm_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_LM_ENABLE_CTRL, enable, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("lm enable %d\n", enable);
}

void dpu_hw_lm_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_lm_cfg *cfg;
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
	DPU_REG_WRITE(hw, DPU_LM_FIRST_FRAME_CTRL, cfg->first_frame_en, CMDLIST_WRITE);
	if (cfg->first_frame_en) {
		DPU_REG_WRITE(hw, DPU_LM_HIST_READ_DONE, 1, CMDLIST_WRITE);
	}

	/* roi */
	val = 0;
	val = MERGE_BITS(val, cfg->roi.x, DPU_LM_ROI_COOR_ROI_X_SHIFT, 12);
	val = MERGE_BITS(val, cfg->roi.y, DPU_LM_ROI_COOR_ROI_Y_SHIFT, 12);
	DPU_REG_WRITE(hw, DPU_LM_ROI_COOR, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->roi.w, DPU_LM_ROI_SIZE_ROI_W_SHIFT, 13);
	val = MERGE_BITS(val, cfg->roi.h, DPU_LM_ROI_SIZE_ROI_H_SHIFT, 13);
	DPU_REG_WRITE(hw, DPU_LM_ROI_SIZE, val, CMDLIST_WRITE);

	/* sub roi */
	for (i = 0; i < 4; i++) {
		DPU_REG_WRITE(hw, SUBROI_X_BASE_0 + (i << 2), cfg->sub_roi[i].x, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_Y_BASE_0 + (i << 2), cfg->sub_roi[i].y, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_W_BASE_0 + (i << 2), cfg->sub_roi[i].w, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, SUBROI_H_BASE_0 + (i << 2), cfg->sub_roi[i].h, CMDLIST_WRITE);
	}

	/* blk */
	val = 0;
	val = MERGE_BITS(val, cfg->blk_num_hori, DPU_LM_BLK_NUM_BLK_NUM_HORI_SHIFT, 4);
	val = MERGE_BITS(val, cfg->blk_num_vert, DPU_LM_BLK_NUM_BLK_NUM_VERT_SHIFT, 3);
	DPU_REG_WRITE(hw, DPU_LM_BLK_NUM, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->blk_width, DPU_LM_BLK_SIZE_BLOCK_W_SHIFT, 10);
	val = MERGE_BITS(val, cfg->blk_height, DPU_LM_BLK_SIZE_BLOCK_H_SHIFT, 11);
	DPU_REG_WRITE(hw, DPU_LM_BLK_SIZE, val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_LM_HIST_MODE_SEL, cfg->hist_mode, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->down_sample_ratio_w, DPU_LM_HIST_SAMPLE_RATIO_DOWN_SAMPLE_RATIO_W_SHIFT, 3);
	val = MERGE_BITS(val, cfg->down_sample_ratio_h, DPU_LM_HIST_SAMPLE_RATIO_DOWN_SAMPLE_RATIO_H_SHIFT, 3);
	DPU_REG_WRITE(hw, DPU_LM_HIST_SAMPLE_RATIO, val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_LM_TM_MODE_SEL, cfg->tm_mode, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->dst_alpha, DPU_LM_TM_ALPHA_CTRL_DST_ALPHA_SHIFT, 8);
	val = MERGE_BITS(val, cfg->alpha_step, DPU_LM_TM_ALPHA_CTRL_ALPHA_STEP_SHIFT, 8);
	val = MERGE_BITS(val, cfg->skip_frames, DPU_LM_TM_ALPHA_CTRL_SKIP_FRAMES_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_LM_TM_ALPHA_CTRL, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->debug_blk_x, DPU_LM_DEBUG_BLK_COOR_DEBUG_BLOCK_X_SHIFT, 8);
	val = MERGE_BITS(val, cfg->debug_blk_y, DPU_LM_DEBUG_BLK_COOR_DEBUG_BLOCK_Y_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_LM_DEBUG_BLK_COOR, val, CMDLIST_WRITE);

	for (i = 0; i < 4; i++) {
		DPU_REG_WRITE(hw, RGB2Y_COEFF_BASE_0 + (i << 2), cfg->array_r2y[i], CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_LM_Y_MIX_RATIO, cfg->y_mix_ratio, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_LM_LSCURVE_HIGH_GAIN, cfg->lcurve.lscurve_high_gain, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_LM_LSCURVE_LOW_GAIN, cfg->lcurve.lscurve_low_gain, CMDLIST_WRITE);
	for (i = 0; i < 5; i++) {
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_APL_LOW_X_BASE_0 + (i << 2), cfg->lcurve.lscurve_low_x[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_APL_LOW_Y_BASE_0 + (i << 2), cfg->lcurve.lscurve_low_y[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_APL_HIGH_X_BASE_0 + (i << 2), cfg->lcurve.lscurve_high_x[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_APL_HIGH_Y_BASE_0 + (i << 2), cfg->lcurve.lscurve_high_y[i], CMDLIST_WRITE);
	}
	for (i = 0; i < 4; i++) {
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_LOW_SLOPE_BASE_0 + (i << 2), cfg->lcurve.lscurve_low_slope[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ARRAY_LSCURVE_HIGH_SLOPE_BASE_0 + (i << 2), cfg->lcurve.lscurve_high_slope[i], CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_LM_LACURVE_DIFF_TH, cfg->lcurve.lacurve_diff_th, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->lcurve.lacurve_upper_max_delta, DPU_LM_LACURVE_MAX_DELTA_LACURVE_UPPER_MAX_DELTA_SHIFT, 10);
	val = MERGE_BITS(val, cfg->lcurve.lacurve_under_max_delta, DPU_LM_LACURVE_MAX_DELTA_LACURVE_UNDER_MAX_DELTA_SHIFT, 10);
	DPU_REG_WRITE(hw, DPU_LM_LACURVE_MAX_DELTA, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->lcurve.lcurve_upper_gain, DPU_LM_LCURVE_GAIN_LCURVE_UPPER_GAIN_SHIFT, 8);
	val = MERGE_BITS(val, cfg->lcurve.lcurve_under_gain, DPU_LM_LCURVE_GAIN_LCURVE_UNDER_GAIN_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_LM_LCURVE_GAIN, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->lcurve.lacurve_mix_ratio, DPU_LM_CURVE_MIX_RATIO_LACURVE_MIX_RATIO_SHIFT, 8);
	val = MERGE_BITS(val, cfg->lcurve.lscurve_mix_ratio, DPU_LM_CURVE_MIX_RATIO_LSCURVE_MIX_RATIO_SHIFT, 8);
	val = MERGE_BITS(val, cfg->lcurve_mix_ratio, DPU_LM_CURVE_MIX_RATIO_LCURVE_MIX_RATIO_SHIFT, 8);
	val = MERGE_BITS(val, cfg->gcurve_mix_ratio, DPU_LM_CURVE_MIX_RATIO_GCURVE_MIX_RATIO_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_LM_CURVE_MIX_RATIO, val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_LM_CURVE_ALPHA, cfg->curve_alpha, CMDLIST_WRITE);
	val = 0;
	val = MERGE_BITS(val, cfg->weight_scaler_x, DPU_LM_WEIGHT_SCALER_WEIGHT_SCALER_X_SHIFT, 11);
	val = MERGE_BITS(val, cfg->weight_scaler_y, DPU_LM_WEIGHT_SCALER_WEIGHT_SCALER_Y_SHIFT, 11);
	DPU_REG_WRITE(hw, DPU_LM_WEIGHT_SCALER, val, CMDLIST_WRITE);
	for (i = 0; i < 12; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->array_local_curve_gain[i*4], DPU_LM_ARRAY_LOCAL_CURVE_GAIN0_ARRAY_LOCAL_CURVE_GAIN_0_SHIFT, 8);
		val = MERGE_BITS(val, cfg->array_local_curve_gain[i*4 + 1], DPU_LM_ARRAY_LOCAL_CURVE_GAIN0_ARRAY_LOCAL_CURVE_GAIN_1_SHIFT, 8);
		val = MERGE_BITS(val, cfg->array_local_curve_gain[i*4 + 2], DPU_LM_ARRAY_LOCAL_CURVE_GAIN0_ARRAY_LOCAL_CURVE_GAIN_2_SHIFT, 8);
		val = MERGE_BITS(val, cfg->array_local_curve_gain[i*4 + 3], DPU_LM_ARRAY_LOCAL_CURVE_GAIN0_ARRAY_LOCAL_CURVE_GAIN_3_SHIFT, 8);
		DPU_REG_WRITE(hw, DPU_LM_ARRAY_LOCAL_CURVE_GAIN0 + (i << 2), val, CMDLIST_WRITE);
		DPU_COLOR_DEBUG("LM array_local_curve_gain[%d]%d, array_local_curve_gain[%d]%d, array_local_curve_gain[%d]%d, array_local_curve_gain[%d]%d\n",
		i*4, cfg->array_local_curve_gain[i*4], i*4 + 1, cfg->array_local_curve_gain[i*4 + 1],
		i*4 + 2, cfg->array_local_curve_gain[i*4 + 2], i*4 + 3, cfg->array_local_curve_gain[i*4 + 3]);
	}
	for (i = 0; i < 32; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->array_global_curve[i*2], DPU_LM_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_0_SHIFT, 10);
		val = MERGE_BITS(val, cfg->array_global_curve[i*2 + 1], DPU_LM_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_1_SHIFT, 10);
		DPU_REG_WRITE(hw, DPU_LM_GLOBAL_CURVE0 + (i << 2), val, CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_LM_DEBUG_CTRL, cfg->debug_en, CMDLIST_WRITE);

	val = 0;
	val = DPU_REG_READ(hw, DPU_LM_CUR_ALPHA);
	DPU_COLOR_DEBUG("LM read cur_alpha(0:7) %d\n", val);
}

void dpu_hw_lm_flush(struct dpu_hw_blk *hw, bool use_cpu)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (use_cpu) {
		DPU_REG_WRITE(hw, DPU_LM_CURVE_WRITE_DONE, 1, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, DPU_LM_CURVE_WRITE_DONE, 1, CMDLIST_WRITE);
	}

	DPU_COLOR_DEBUG("LM done\n");
}

void dpu_hw_lm_get(struct dpu_hw_blk *hw, void *data)
{
	uint32_t i;
	struct dpu_lm_data *tbl_data;

	if (!hw || !data) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	tbl_data = (struct dpu_lm_data *)data;
	for (i = 0; i < 128; i++) {
		tbl_data->hist[i] = DPU_REG_READ(hw, GLOBAL_HIST_BASE_0 + (i << 2)) & DPU_LM_GLOBAL_HIST_20_ARRAY_GLOBAL_HIST_20_MASK;
	}
	DPU_COLOR_DEBUG("lm hist[0]%d, hist[1]%d, hist[2]%d, hist[3]%d, hist[4]%d, hist[5]%d, hist[6]%d, hist[7]%d\n",
		tbl_data->hist[0], tbl_data->hist[1], tbl_data->hist[2], tbl_data->hist[3],
		tbl_data->hist[4], tbl_data->hist[5], tbl_data->hist[6], tbl_data->hist[7]);
	DPU_COLOR_DEBUG("lm hist[100]%d, hist[101]%d, hist[102]%d, hist[103]%d, hist[104]%d, hist[105]%d, hist[106]%d, hist[107]%d\n",
		tbl_data->hist[100], tbl_data->hist[101], tbl_data->hist[102], tbl_data->hist[103],
		tbl_data->hist[104], tbl_data->hist[105], tbl_data->hist[106], tbl_data->hist[107]);
	DPU_REG_WRITE(hw, DPU_LM_HIST_READ_DONE, 1, DIRECT_WRITE);
}

void dpu_hw_lm_status_dump(struct dpu_hw_blk *hw)
{
	dpu_lm_enable_ctrl_t en_ctrl;
	dpu_lm_roi_coor_t roi_coor;
	dpu_lm_roi_size_t roi_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_LM_ENABLE_CTRL);
	roi_coor.val = DPU_REG_READ(hw, DPU_LM_ROI_COOR);
	roi_size.val = DPU_REG_READ(hw, DPU_LM_ROI_SIZE);

	DPU_COLOR_INFO("lm: en=%d, roi=(%d, %d, %d, %d)\n",
		en_ctrl.reg.enable,
		roi_coor.reg.roi_x,
		roi_coor.reg.roi_y,
		roi_size.reg.roi_w,
		roi_size.reg.roi_h);
}