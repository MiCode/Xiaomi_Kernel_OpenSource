// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#include "dpu_color_common.h"
#include "dpu_hw_pre_scaler_ops.h"
#include "dpu_scl_2d.h"

void dpu_hw_pre_scaler_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SCL_2D_SCL_2D_ENABLE, enable, CMDLIST_WRITE);
}

static void dpu_hw_pre_scaler_4x4_coef_set(struct dpu_hw_blk *hw,
		struct dpu_2d_scaler_cfg_v1 *scl_cfg)
{
	uint32_t val, tmp;
	int i;

	for (i = 0; i < SCALER_2D_COEF_LUT_NUM; ++i) {
		val = 0;
		/**
		 * coef_00.coef_0: [ 8 :  0] is signed in complement form,
		 * coef_00.coef_1: [17 :  9] is signed in complement form,
		 * coef_00.coef_2: [26 : 18] is signed in complement form,
		 */
		tmp = 0;
		tmp |= (scl_cfg->coef_00.coef_s9_0[i] & 0xFF) |
				(scl_cfg->coef_00.coef_s9_0[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_0_1_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_0_1_MASK);
		tmp = 0;
		tmp |= (scl_cfg->coef_00.coef_s9_1[i] & 0xFF) |
				(scl_cfg->coef_00.coef_s9_1[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_1_1_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_1_1_MASK);
		tmp = 0;
		tmp |= (scl_cfg->coef_00.coef_s9_2[i] & 0xFF) |
				(scl_cfg->coef_00.coef_s9_2[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_2_1_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_2_1_MASK);
		DPU_REG_WRITE(hw, ARRAY_COEF_00_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, scl_cfg->coef_01.coef_u10_0[i],
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_0_22_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_0_22_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->coef_01.coef_u10_1[i],
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_1_22_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_1_22_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->coef_01.coef_u10_2[i],
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_2_22_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_2_22_MASK);
		DPU_REG_WRITE(hw, ARRAY_COEF_01_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, scl_cfg->coef_02.coef_u10_0[i],
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_0_11_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_0_11_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->coef_02.coef_u10_1[i],
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_1_11_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_1_11_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->coef_02.coef_u10_2[i],
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_2_11_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_2_11_MASK);
		DPU_REG_WRITE(hw, ARRAY_COEF_02_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);

		/**
		 * coef_03.coef_0: [ 8 :  0] is signed in complement form,
		 * coef_03.coef_1: [17 :  9] is signed in complement form,
		 * coef_03.coef_2: [26 : 18] is signed in complement form,
		 */
		val = 0;
		tmp = 0;
		tmp |= (scl_cfg->coef_03.coef_s9_0[i] & 0xFF) |
				(scl_cfg->coef_03.coef_s9_0[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_0_5_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_0_5_MASK);
		tmp = 0;
		tmp |= (scl_cfg->coef_03.coef_s9_1[i] & 0xFF) |
				(scl_cfg->coef_03.coef_s9_1[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_1_5_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_1_5_MASK);
		tmp = 0;
		tmp |= (scl_cfg->coef_03.coef_s9_2[i] & 0xFF) |
				(scl_cfg->coef_03.coef_s9_2[i] >> 15 & 0x100);
		val = MERGE_MASK_BITS(val, tmp,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_2_5_SHIFT,
				DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_2_5_MASK);
		DPU_REG_WRITE(hw, ARRAY_COEF_03_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);
	}
}

static void dpu_hw_pre_scaler_edge_coef_set(struct dpu_hw_blk *hw,
		struct dpu_2d_scaler_cfg_v1 *scl_cfg)
{
	uint32_t val;
	int i;

	/* Var lut */
	for (i = 0; i < SCALER_2D_VAR_LUT_NUM; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, scl_cfg->var_lut0[i],
				DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT0_0_SHIFT,
				DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT0_0_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->var_lut1[i],
				DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT1_0_SHIFT,
				DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT1_0_MASK);
		DPU_REG_WRITE(hw, ARRAY_VAR_LUT_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);
	}

	/* Angle weight lut */
	val = 0;
	for (i = 0; i < SCALER_2D_ANGLE_WEIGHT_LUT_NUM; ++i) {
		val = MERGE_MASK_BITS(val, scl_cfg->angle_weight_lut[i],
				DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT1_SHIFT * i,
				DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT0_MASK <<
				(i * DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT1_SHIFT));
	}
	DPU_REG_WRITE(hw, DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT, val, CMDLIST_WRITE);

	/* Angle confidence lut */
	val = 0;
	for (i = 0; i < SCALER_2D_CONFI_LUT_NUM - 1; ++i) {
		val = MERGE_MASK_BITS(val, scl_cfg->confi_lut[i],
				DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT1_SHIFT * i,
				DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT0_MASK <<
				(i * DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT1_SHIFT));
	}
	DPU_REG_WRITE(hw, DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0, val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT1,
			scl_cfg->confi_lut[SCALER_2D_CONFI_LUT_NUM - 1], CMDLIST_WRITE);
}

static void __maybe_unused dpu_hw_pre_scaler_2d_dump(struct dpu_2d_scaler_cfg_v1 *scl_cfg)
{
	int i;

	DPU_INFO("angle_weight_lut:\n");
	for (i = 0; i < SCALER_2D_ANGLE_WEIGHT_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->angle_weight_lut[i]);
	}

	DPU_INFO("coef_00:\n");
	for (i = 0; i < SCALER_2D_COEF_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->coef_00.coef_s9_0[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_00.coef_s9_1[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_00.coef_s9_2[i]);
	}

	DPU_INFO("coef_01:\n");
	for (i = 0; i < SCALER_2D_COEF_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->coef_01.coef_u10_0[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_01.coef_u10_1[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_01.coef_u10_2[i]);
	}

	DPU_INFO("coef_02:\n");
	for (i = 0; i < SCALER_2D_COEF_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->coef_02.coef_u10_0[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_02.coef_u10_1[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_02.coef_u10_2[i]);
	}

	DPU_INFO("coef_03:\n");
	for (i = 0; i < SCALER_2D_COEF_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->coef_03.coef_s9_0[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_03.coef_s9_1[i]);
		DPU_INFO("%d,\n", scl_cfg->coef_03.coef_s9_2[i]);
	}

	DPU_INFO("confi_lut:\n");
	for (i = 0; i < SCALER_2D_CONFI_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->confi_lut[i]);
	}

	DPU_INFO("var_lut:\n");
	for (i = 0; i < SCALER_2D_VAR_LUT_NUM; ++i) {
		DPU_INFO("%d,\n", scl_cfg->var_lut0[i]);
		DPU_INFO("%d,\n", scl_cfg->var_lut1[i]);
	}

	DPU_INFO("edge_strength: %d,\n", scl_cfg->edge_strength);

	DPU_INFO("flat_value: %d,\n", scl_cfg->flat_value);

	DPU_INFO("in_height: %d,\n", scl_cfg->in_height);
	DPU_INFO("in_width: %d,\n", scl_cfg->in_width);

	DPU_INFO("interp_method: %d,\n", scl_cfg->interp_method);

	DPU_INFO("out_height: %d,\n", scl_cfg->out_height);
	DPU_INFO("out_width: %d,\n", scl_cfg->out_width);

	DPU_INFO("step_phase_height: %d,\n", scl_cfg->step_phase_height);
	DPU_INFO("step_phase_width: %d,\n", scl_cfg->step_phase_width);

	DPU_INFO("stripe_init_phase: %d,\n", scl_cfg->stripe_init_phase);

	DPU_INFO("threshlod_edge: %d,\n", scl_cfg->threshlod_edge);

	DPU_INFO("type_sum_th: %d,\n", scl_cfg->type_sum_th);
	DPU_INFO("val_clip0: %d,\n", scl_cfg->val_clip0);
	DPU_INFO("val_clip1: %d,\n", scl_cfg->val_clip1);
}

void dpu_hw_pre_scaler_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_2d_scaler_cfg_v1 *scl_cfg;
	uint32_t val = 0;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (unlikely(!hw_cfg->data || hw_cfg->len != sizeof(struct dpu_2d_scaler_cfg_v1))) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_2d_scaler_cfg_v1));
		return;
	}

	scl_cfg = hw_cfg->data;
	// DPU_INFO("scaler 2d cfg dump\n");
	// dpu_hw_pre_scaler_2d_dump(scl_cfg);
	/* Input size */
	val = MERGE_MASK_BITS(val, scl_cfg->in_width,
			DPU_SCL_2D_IN_IMAGE_IN_WIDTH_SHIFT,
			DPU_SCL_2D_IN_IMAGE_IN_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->in_height,
			DPU_SCL_2D_IN_IMAGE_IN_HEIGHT_SHIFT,
			DPU_SCL_2D_IN_IMAGE_IN_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_SCL_2D_IN_IMAGE, val, CMDLIST_WRITE);

	/* Output size */
	val = 0;
	val = MERGE_MASK_BITS(val, scl_cfg->out_width,
			DPU_SCL_2D_OUT_IMAGE_OUT_WIDTH_SHIFT,
			DPU_SCL_2D_OUT_IMAGE_OUT_WIDTH_SHIFT);
	val = MERGE_MASK_BITS(val, scl_cfg->out_height,
			DPU_SCL_2D_OUT_IMAGE_OUT_HEIGHT_SHIFT,
			DPU_SCL_2D_OUT_IMAGE_OUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_SCL_2D_OUT_IMAGE, val, CMDLIST_WRITE);

	/* Step phase*/
	val = 0;
	val = MERGE_MASK_BITS(val , scl_cfg->step_phase_width,
			DPU_SCL_2D_STEP_PHASE_STEP_WID_SHIFT,
			DPU_SCL_2D_STEP_PHASE_STEP_WID_MASK);
	val = MERGE_MASK_BITS(val , scl_cfg->step_phase_height,
			DPU_SCL_2D_STEP_PHASE_STEP_HEI_SHIFT,
			DPU_SCL_2D_STEP_PHASE_STEP_HEI_MASK);
	DPU_REG_WRITE(hw, DPU_SCL_2D_STEP_PHASE, val, CMDLIST_WRITE);

	/* Initial phase */
	DPU_REG_WRITE(hw, DPU_SCL_2D_STRIPE_INIT_PHASE,
			scl_cfg->stripe_init_phase, CMDLIST_WRITE);

	/* Interp method */
	DPU_REG_WRITE(hw, DPU_SCL_2D_INTERP_METHOD, scl_cfg->interp_method,
			CMDLIST_WRITE);

	dpu_hw_pre_scaler_4x4_coef_set(hw, scl_cfg);
	/* Edge strength */
	DPU_REG_WRITE(hw, DPU_SCL_2D_EDGE_STRERNGTH,
			scl_cfg->edge_strength, CMDLIST_WRITE);

	/* Edge threshlod */
	DPU_REG_WRITE(hw, DPU_SCL_2D_THRESHLOD_EDGE,
			scl_cfg->threshlod_edge, CMDLIST_WRITE);

	/* Variance clip value */
	val = 0;
	val = MERGE_MASK_BITS(val, scl_cfg->val_clip1,
			DPU_SCL_2D_CALU_VALUE_VAL_CLIP1_SHIFT,
			DPU_SCL_2D_CALU_VALUE_VAL_CLIP1_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->val_clip0,
			DPU_SCL_2D_CALU_VALUE_VAL_CLIP0_SHIFT,
			DPU_SCL_2D_CALU_VALUE_VAL_CLIP0_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->type_sum_th,
			DPU_SCL_2D_CALU_VALUE_TYPE_SUM_TH_SHIFT,
			DPU_SCL_2D_CALU_VALUE_TYPE_SUM_TH_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->flat_value,
			DPU_SCL_2D_CALU_VALUE_FLAT_VALUE_SHIFT,
			DPU_SCL_2D_CALU_VALUE_FLAT_VALUE_MASK);
	DPU_REG_WRITE(hw, DPU_SCL_2D_CALU_VALUE, val, CMDLIST_WRITE);

	dpu_hw_pre_scaler_edge_coef_set(hw, scl_cfg);

}

void dpu_hw_pre_scaler_flush(struct dpu_hw_blk *hw)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SCL_2D_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_pre_scaler_get(struct dpu_hw_blk *hw,
		uint16_t base_idx, uint16_t end_idx, void *data)
{
	DPU_ERROR("No implementation!\n");
}

void dpu_hw_pre_scaler_status_dump(struct dpu_hw_blk *hw)
{
	dpu_scl_2d_scl_2d_enable_t enable;
	dpu_scl_2d_in_image_t in_img;
	dpu_scl_2d_out_image_t out_img;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_SCL_2D_SCL_2D_ENABLE);
	in_img.val = DPU_REG_READ(hw, DPU_SCL_2D_IN_IMAGE);
	out_img.val = DPU_REG_READ(hw, DPU_SCL_2D_OUT_IMAGE);

	DPU_COLOR_INFO("pre_scaler: en=%d, in=%dx%d, out=%dx%d\n",
		enable.reg.scaler_2d_en,
		in_img.reg.in_width,
		in_img.reg.in_height,
		out_img.reg.out_width,
		out_img.reg.out_height);
}

