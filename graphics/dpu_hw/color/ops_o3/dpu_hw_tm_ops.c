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

#include "dpu_hw_tm_ops.h"
#include "dpu_gtm.h"
#include "dpu_gtm_lite.h"
#include "dpu_color_common.h"

// gtm
void dpu_hw_gtm_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_GTM_ENABLE, enable, CMDLIST_WRITE);
}

static void dpu_hw_gtm_eotf_oetf_set(struct dpu_hw_blk *hw, struct dpu_tm_transfer *cfg)
{
	int i;

	switch (cfg->eotf_mode) {
	case TM_PQ:
	case TM_HLG:
	case TM_SRGB:
	case TM_BT709:
		break;
	case TM_GAMMA22:
		if (cfg->eotf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LUT4_GROUP0 + (i << 2),
					cfg->eotf_user_tbl[i], CMDLIST_WRITE);
		break;
	case TM_GAMMA26:
		if (cfg->oetf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LUT5_GROUP0 + (i << 2),
					cfg->oetf_user_tbl[i], CMDLIST_WRITE);
		break;
	default:
		DPU_ERROR("invalid transfer mode\n");
		cfg->eotf_mode = TM_SRGB;
		break;
	}

	switch (cfg->oetf_mode) {
	case TM_PQ:
	case TM_HLG:
	case TM_SRGB:
	case TM_BT709:
		break;
	case TM_GAMMA22:
		if (cfg->eotf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LUT4_GROUP0 + (i << 2),
					cfg->eotf_user_tbl[i], CMDLIST_WRITE);
		break;
	case TM_GAMMA26:
		if (cfg->oetf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LUT5_GROUP0 + (i << 2),
					cfg->oetf_user_tbl[i], CMDLIST_WRITE);
		break;
	default:
		DPU_ERROR("invalid transfer mode\n");
		cfg->oetf_mode = TM_SRGB;
		break;
	}

	DPU_REG_WRITE(hw, DPU_GTM_EOTF_MODE, cfg->eotf_mode, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_OETF_MODE, cfg->oetf_mode, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_OETF_PARA, cfg->oetf_max, CMDLIST_WRITE);
}

static void dpu_hw_gtm_matrix_set(struct dpu_hw_blk *hw, struct dpu_tm_matrix *cfg)
{
	uint32_t val = 0;
	int i;

	val = MERGE_BITS(val, cfg->matrix[0],
			DPU_GTM_MATRIX_TABLE0_M_PMATRIX_TABLE0_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[1],
			DPU_GTM_MATRIX_TABLE0_M_PMATRIX_TABLE1_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_TABLE0, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[2],
			DPU_GTM_MATRIX_TABLE1_M_PMATRIX_TABLE2_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[3],
			DPU_GTM_MATRIX_TABLE1_M_PMATRIX_TABLE3_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_TABLE1, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[4],
			DPU_GTM_MATRIX_TABLE2_M_PMATRIX_TABLE4_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[5],
			DPU_GTM_MATRIX_TABLE2_M_PMATRIX_TABLE5_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_TABLE2, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[6],
			DPU_GTM_MATRIX_TABLE3_M_PMATRIX_TABLE6_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[7],
			DPU_GTM_MATRIX_TABLE3_M_PMATRIX_TABLE7_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_TABLE3, val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_TABLE4, cfg->matrix[8], CMDLIST_WRITE);

	for (i = 0; i < TM_MATRIX_OFFSET_SIZE; i++)
		DPU_REG_WRITE(hw, DPU_GTM_MATRIX_OFFSET0 + (i << 2),
					cfg->offset_tbl[i], CMDLIST_WRITE);
}

static void dpu_hw_gtm_end_ootf_set(struct dpu_hw_blk *hw, struct dpu_tm_end_ootf *cfg)
{
	int length;
	uint32_t val;
	int i;

	if (cfg->tbl_length != END_OOTF_GAIN_TABLE_SIZE_V1) {
		DPU_ERROR("invalid data size %d at gtm end ootf!\n",
			cfg->tbl_length);
		return;
	}

	length = cfg->tbl_length;
	for (i = 0; i < length - 1; i = i + 2) {
		val = 0;
		val = MERGE_BITS(val, cfg->gain_tbl[i],
				DPU_GTM_END_OOTF_TABLE0_M_PEND_TMOOTF_GAIN_TABLE0_SHIFT,
				16);
		val = MERGE_BITS(val, cfg->gain_tbl[i + 1],
				DPU_GTM_END_OOTF_TABLE0_M_PEND_TMOOTF_GAIN_TABLE1_SHIFT,
				16);

		DPU_REG_WRITE(hw, DPU_GTM_END_OOTF_TABLE0 + (i << 1),
				val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_GTM_END_OOTF_TABLE0 + (((length - 1) >> 1) << 2),
			cfg->gain_tbl[length - 1], CMDLIST_WRITE);

	if (cfg->rgb_mode == TM_OOTF_RGB_MODE_ONLY_Y) {
		val = 0;
		val = MERGE_BITS(val, cfg->y_weight[0],
				DPU_GTM_OOTF_WEIGHT0_M_TMOOTF_WEIGHT_R_SHIFT, 12);
		val = MERGE_BITS(val, cfg->y_weight[1],
				DPU_GTM_OOTF_WEIGHT0_M_TMOOTF_WEIGHT_G_SHIFT, 12);
		DPU_REG_WRITE(hw, DPU_GTM_OOTF_WEIGHT0, val, CMDLIST_WRITE);

		DPU_REG_WRITE(hw, DPU_GTM_OOTF_WEIGHT1,
				cfg->y_weight[2], CMDLIST_WRITE);
	}

	val = 0;
	val = MERGE_BITS(val, cfg->shift_bits, DPU_GTM_END_OOTF_PARA_M_NEND_TMOOTF_SHIFT_BITS_SHIFT, 5);
	val = MERGE_BITS(val, cfg->rgb_mode, DPU_GTM_END_OOTF_PARA_M_NEND_TMOOTF_RGB_MODE_SHIFT, 2);
	DPU_REG_WRITE(hw, DPU_GTM_END_OOTF_PARA, val, CMDLIST_WRITE);
}

void dpu_hw_gtm_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_tm_cfg *cfg;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
		return;
	}

	cfg = hw_cfg->data;

	DPU_REG_WRITE(hw, DPU_GTM_FRONT_OOTF_EN, 0, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_EOTF_EN, cfg->transfer_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_OETF_EN, cfg->transfer_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_GTF_EN, cfg->gain_to_full_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_MATRIX_EN, cfg->matrix_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_END_OOTF_EN, cfg->end_ootf_en, CMDLIST_WRITE);

	if (cfg->transfer_en)
		dpu_hw_gtm_eotf_oetf_set(hw, &cfg->transfer);

	if (cfg->matrix_en)
		dpu_hw_gtm_matrix_set(hw, &cfg->matrix);

	if (cfg->end_ootf_en)
		dpu_hw_gtm_end_ootf_set(hw, &cfg->end_ootf);

	if (cfg->gain_to_full_en)
		DPU_REG_WRITE(hw, DPU_GTM_GAIN_TO_FULL, cfg->gain_to_full, CMDLIST_WRITE);
}

void dpu_hw_gtm_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_GTM_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_gtm_status_dump(struct dpu_hw_blk *hw)
{
	dpu_gtm_enable_t enable;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val   = DPU_REG_READ(hw, DPU_GTM_ENABLE);

	DPU_COLOR_INFO("gtm: en=%d\n", enable.reg.m_nlayer_pro_en);
}

///// gtm lite
void dpu_hw_gtm_lite_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_GTM_LITE_ENABLE, enable, CMDLIST_WRITE);
}

static void dpu_hw_gtm_lite_eotf_oetf_set(struct dpu_hw_blk *hw, struct dpu_tm_transfer *cfg)
{
	int i;

	switch (cfg->eotf_mode) {
	case TM_PQ:
	case TM_HLG:
	case TM_SRGB:
	case TM_BT709:
		break;
	case TM_GAMMA22:
		if (cfg->eotf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LITE_LUT4_GROUP0 + (i << 2),
					cfg->eotf_user_tbl[i], CMDLIST_WRITE);
		break;
	case TM_GAMMA26:
		if (cfg->oetf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LITE_LUT5_GROUP0 + (i << 2),
					cfg->oetf_user_tbl[i], CMDLIST_WRITE);
		break;
	default:
		DPU_ERROR("invalid transfer mode\n");
		cfg->eotf_mode = TM_SRGB;
		break;
	}

	switch (cfg->oetf_mode) {
	case TM_SRGB:
	case TM_BT709:
		break;
	case TM_GAMMA22:
		if (cfg->eotf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LITE_LUT4_GROUP0 + (i << 2),
					cfg->eotf_user_tbl[i], CMDLIST_WRITE);
		break;
	case TM_GAMMA26:
		if (cfg->oetf_tbl_size != TM_TRANSFER_LUT_SIZE) {
			DPU_ERROR("invalid lut tbl\n");
			break;
		}
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, DPU_GTM_LITE_LUT5_GROUP0 + (i << 2),
					cfg->oetf_user_tbl[i], CMDLIST_WRITE);
		break;
	default:
		DPU_ERROR("invalid transfer mode\n");
		cfg->oetf_mode = TM_SRGB;
		break;
	}

	DPU_REG_WRITE(hw, DPU_GTM_LITE_EOTF_MODE, cfg->eotf_mode, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_OETF_MODE, cfg->oetf_mode, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_OETF_PARA, cfg->oetf_max, CMDLIST_WRITE);
}

static void dpu_hw_gtm_lite_matrix_set(struct dpu_hw_blk *hw, struct dpu_tm_matrix *cfg)
{
	uint32_t val = 0;
	int i;

	val = MERGE_BITS(val, cfg->matrix[0],
			DPU_GTM_LITE_MATRIX_TABLE0_M_PMATRIX_TABLE0_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[1],
			DPU_GTM_LITE_MATRIX_TABLE0_M_PMATRIX_TABLE1_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_TABLE0, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[2],
			DPU_GTM_LITE_MATRIX_TABLE1_M_PMATRIX_TABLE2_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[3],
			DPU_GTM_LITE_MATRIX_TABLE1_M_PMATRIX_TABLE3_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_TABLE1, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[4],
			DPU_GTM_LITE_MATRIX_TABLE2_M_PMATRIX_TABLE4_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[5],
			DPU_GTM_LITE_MATRIX_TABLE2_M_PMATRIX_TABLE5_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_TABLE2, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, cfg->matrix[6],
			DPU_GTM_LITE_MATRIX_TABLE3_M_PMATRIX_TABLE6_SHIFT, 16);
	val = MERGE_BITS(val, cfg->matrix[7],
			DPU_GTM_LITE_MATRIX_TABLE3_M_PMATRIX_TABLE7_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_TABLE3, val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_TABLE4, cfg->matrix[8], CMDLIST_WRITE);

	for (i = 0; i < TM_MATRIX_OFFSET_SIZE; i++)
		DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_OFFSET0 + (i << 2),
					cfg->offset_tbl[i], CMDLIST_WRITE);
}

static void dpu_hw_gtm_lite_end_ootf_set(struct dpu_hw_blk *hw, struct dpu_tm_end_ootf *cfg)
{
	int length;
	uint32_t val;
	int i;

	if (cfg->tbl_length != END_OOTF_GAIN_TABLE_SIZE) {
		DPU_ERROR("invalid data size %d at gtm lite end ootf!\n",
			cfg->tbl_length);
		return;
	}

	length = cfg->tbl_length;
	for (i = 0; i < length - 1; i = i + 2) {
		val = 0;
		val = MERGE_BITS(val, cfg->gain_tbl[i],
				DPU_GTM_LITE_END_OOTF_TABLE0_M_PEND_TMOOTF_GAIN_TABLE0_SHIFT,
				16);
		val = MERGE_BITS(val, cfg->gain_tbl[i + 1],
				DPU_GTM_LITE_END_OOTF_TABLE0_M_PEND_TMOOTF_GAIN_TABLE1_SHIFT,
				16);

		DPU_REG_WRITE(hw, DPU_GTM_LITE_END_OOTF_TABLE0 + (i << 1),
				val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_GTM_LITE_END_OOTF_TABLE0 + (((length - 1) >> 1) << 2),
			cfg->gain_tbl[length - 1], CMDLIST_WRITE);

	if (cfg->rgb_mode == TM_OOTF_RGB_MODE_ONLY_Y) {
		val = 0;
		val = MERGE_BITS(val, cfg->y_weight[0],
				DPU_GTM_LITE_OOTF_WEIGHT0_M_TMOOTF_WEIGHT_R_SHIFT, 12);
		val = MERGE_BITS(val, cfg->y_weight[1],
				DPU_GTM_LITE_OOTF_WEIGHT0_M_TMOOTF_WEIGHT_G_SHIFT, 12);
		DPU_REG_WRITE(hw, DPU_GTM_LITE_OOTF_WEIGHT0, val, CMDLIST_WRITE);

		DPU_REG_WRITE(hw, DPU_GTM_LITE_OOTF_WEIGHT1,
				cfg->y_weight[2], CMDLIST_WRITE);
	}

	val = 0;
	val = MERGE_BITS(val, cfg->shift_bits, DPU_GTM_LITE_END_OOTF_PARA_M_NEND_TMOOTF_SHIFT_BITS_SHIFT, 5);
	val = MERGE_BITS(val, cfg->rgb_mode, DPU_GTM_LITE_END_OOTF_PARA_M_NEND_TMOOTF_RGB_MODE_SHIFT, 2);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_END_OOTF_PARA, val, CMDLIST_WRITE);
}

void dpu_hw_gtm_lite_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_tm_cfg *cfg;
	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
		return;
	}

	cfg = hw_cfg->data;

	DPU_REG_WRITE(hw, DPU_GTM_LITE_FRONT_OOTF_EN, 0, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_EOTF_EN, cfg->transfer_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_OETF_EN, cfg->transfer_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_GTF_EN, cfg->gain_to_full_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_MATRIX_EN, cfg->matrix_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_GTM_LITE_END_OOTF_EN, cfg->end_ootf_en, CMDLIST_WRITE);

	if (cfg->transfer_en)
		dpu_hw_gtm_lite_eotf_oetf_set(hw, &cfg->transfer);

	if (cfg->matrix_en)
		dpu_hw_gtm_lite_matrix_set(hw, &cfg->matrix);

	if (cfg->end_ootf_en)
		dpu_hw_gtm_lite_end_ootf_set(hw, &cfg->end_ootf);

	if (cfg->gain_to_full_en)
		DPU_REG_WRITE(hw, DPU_GTM_LITE_GAIN_TO_FULL, cfg->gain_to_full, CMDLIST_WRITE);
}

void dpu_hw_gtm_lite_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_GTM_LITE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_gtm_lite_status_dump(struct dpu_hw_blk *hw)
{
	dpu_gtm_lite_enable_t enable;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_GTM_LITE_ENABLE);

	DPU_COLOR_INFO("gtm_lite: en=%d\n", enable.reg.m_nlayer_pro_en);
}