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
#include "dpu_outctrl_pre_cmps.h"
#include "dpu_outctrl_pre0_cmps0.h"
#include "dpu_rc.h"
#include "dpu_postpipe.h"
#include "dpu_outctrl_pre1_cmps1.h"
#include "dpu_hw_post_pipe_top_ops.h"

extern uint32_t dpu_hw_outctrl_dsc_crc_get(void);

#define CMDLIST_RESET_RESERVE_CFG        0x3c

enum dpu_crtc_type {
	DPU_CRTC_NONE = 0,
	DPU_CRTC_PRIMARY,
	DPU_CRTC_SECONDARY,
	DPU_CRTC_THIRD,
	DPU_CRTC_FOURTH,
	DPU_CRTC_FIFTH,
	DPU_CRTC_SIXTH,
};

void dpu_outctrl_dd_crossbar_config(struct dpu_hw_blk *hw,
		struct out_ctrl_dd_crossbar_cfg *cfg, bool use_cmdlist)
{
	dpu_outctrl_pre0_cmps0_dsc_dbr_crossbar_t dsc_dbr = {0};

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	hw->blk_offset += 0x4000;
	switch (cfg->dd_crossbar) {
	case DD_CROSSBAR_DSC:
		dsc_dbr.reg.dsc_sel = 1;
		break;
	case DD_CROSSBAR_DEBURNIN:
		dsc_dbr.reg.dbr_sel = 1;
		break;
	default:
		break;
	}
	if ((cfg->dd_crossbar == DD_CROSSBAR_DSC)&& cfg->sbs_mode)
		dsc_dbr.reg.single_sbs_sel = 1;

	if (dsc_dbr.val != 0) {
		if (use_cmdlist)
			DPU_REG_WRITE(hw, 0x200 + DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR,
					dsc_dbr.val, CMDLIST_WRITE);
		else
			DPU_REG_WRITE(hw, 0x200 + DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR,
					dsc_dbr.val, DIRECT_WRITE);
	}
	DPU_DEBUG("DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR:%#x\n", dsc_dbr.val);
	hw->blk_offset -= 0x4000;
}

void dpu_post_pipe_top_status_dump(struct dpu_hw_blk *hw)
{
	dpu_postpipe_dd_format_t dd_format;
	dpu_postpipe_dd_crop_en_t crop_en;
	dpu_postpipe_dd_crop_x_t crop_x;
	dpu_postpipe_dd_crop_y_t crop_y;

	dd_format.val = DPU_REG_READ(hw, DPU_POSTPIPE_DD_FORMAT);
	crop_en.val = DPU_REG_READ(hw, DPU_POSTPIPE_DD_CROP_EN);
	crop_x.val = DPU_REG_READ(hw, DPU_POSTPIPE_DD_CROP_X);
	crop_y.val = DPU_REG_READ(hw, DPU_POSTPIPE_DD_CROP_Y);
	DPU_INFO("[post_pipe_top] dd_wb_format:%u crop:en=%u x_left=%u x_right=%u y_top=%u y_bot=%u\n",
			dd_format.reg.dd_out_format,
			crop_en.reg.dd_crop_en,
			crop_x.reg.crop0_x_left, crop_x.reg.crop0_x_right,
			crop_y.reg.crop0_y_top, crop_y.reg.crop0_y_bot);
}

void dpu_outctrl_dd_crossbar_disable(struct dpu_hw_blk *hw, enum dd_crossbar_output dd_crossbar, bool use_cmdlist)
{
	dpu_outctrl_pre0_cmps0_dsc_dbr_crossbar_t dsc_dbr = {0};

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	hw->blk_offset += 0x4000;

	dsc_dbr.val = DPU_REG_READ(hw, 0x200 + DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR);
	switch (dd_crossbar) {
	case DD_CROSSBAR_DSC:
		dsc_dbr.reg.dsc_sel = 0;
		break;
	case DD_CROSSBAR_DEBURNIN:
		dsc_dbr.reg.dbr_sel = 0;
		break;
	default:
		break;
	}
	if (dd_crossbar == DD_CROSSBAR_DSC)
		dsc_dbr.reg.single_sbs_sel = 0;

	if (use_cmdlist)
		DPU_REG_WRITE(hw, 0x200 + DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR,
				dsc_dbr.val, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, 0x200 + DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR,
				dsc_dbr.val, DIRECT_WRITE);
	DPU_DEBUG("DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR:%#x\n", dsc_dbr.val);
	hw->blk_offset -= 0x4000;
}

void dpu_post_pipe_port_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
}

void dpu_post_pipe_rc_enable(struct dpu_hw_blk *hw, uint16_t width, uint16_t height, bool enable)
{

	DPU_REG_WRITE(hw, DPU_POSTPIPE_BYPASS_CTRL, !enable, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_POSTPIPE_FRAME_SIZE,
			(height << DPU_POSTPIPE_FRAME_SIZE_ACRP_FRAME_HEIGHT_SHIFT) | width, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_POSTPIPE_RELOAD_EN_NS, 2, CMDLIST_WRITE);
}

void dpu_post_pipe_mul_matrix_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_REG_WRITE(hw, DPU_POSTPIPE_MUL_MATRIX_EN, enable, CMDLIST_WRITE);
}

void dpu_post_pipe_mul_matrix_set(struct dpu_hw_blk *hw, void *hw_cfg)
{
	uint32_t val;
	int i;
	struct dpu_post_matrix_3x4_cfg *cfg = (struct dpu_post_matrix_3x4_cfg *)hw_cfg;

	if (!hw || !cfg) {
		DPU_ERROR("invalid hw %pK, cfg %pK\n", hw, cfg);
		return;
	}
/*
	if (!hw_cfg->data)
		return;

	if (cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
	}

	cfg = hw_cfg->data;
*/
	for (i = 0; i < POST_MATRIX_3X4_SIZE - 1; i = i + 2) {
		val = 0;
		val = MERGE_BITS(val, cfg->matrix[i],
				DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE0_SHIFT, 16);
		val = MERGE_BITS(val, cfg->matrix[i + 1],
				DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE1_SHIFT, 16);
		DPU_REG_WRITE(hw, DPU_POSTPIPE_MUL_MATRIX_TABLE_0 + (i << 1), val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_MUL_MATRIX_TABLE_4,
			cfg->matrix[POST_MATRIX_3X4_SIZE - 1], CMDLIST_WRITE);
	for (i = 0; i < POST_MATRIX_3X4_OFFSET_SIZE - 1; i = i + 2) {
		val = 0;
		val = MERGE_BITS(val, cfg->offset_tbl[i],
			DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET0_SHIFT, 13);
		val = MERGE_BITS(val, cfg->offset_tbl[i + 1],
			DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET1_SHIFT, 13);
		DPU_REG_WRITE(hw, DPU_POSTPIPE_MUL_MATRIX_OFFSET_0 + (i << 1), val, CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_POSTPIPE_MUL_MATRIX_OFFSET_1,
		cfg->offset_tbl[POST_MATRIX_3X4_OFFSET_SIZE - 1], CMDLIST_WRITE);
}

void dpu_post_pipe_dither_enable(struct dpu_hw_blk *hw, bool enable) {
	//enable = ctrl->enabled_features & BIT(DPU_CRTC_POSTPQ_DITHER_EN);
	DPU_REG_WRITE(hw, DPU_POSTPIPE_DITHER_EN, enable, CMDLIST_WRITE);
}

void dpu_post_pipe_dither_set(struct dpu_hw_blk *hw, void *hw_cfg)
{
	struct dpu_dither_cfg *dither_cfg;
	uint32_t val = 0;
	uint32_t map_val;
	int i;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	dither_cfg = (struct dpu_dither_cfg *)hw_cfg;

	val = MERGE_BITS(val, dither_cfg->mode,
			DPU_POSTPIPE_DITHER_MODE_DITHER_MODE_SHIFT,
			1);

	val = MERGE_BITS(val, dither_cfg->dither_out_depth0,
			DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH0_SHIFT,
			4);
	val = MERGE_BITS(val, dither_cfg->dither_out_depth1,
			DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH1_SHIFT,
			4);
	val = MERGE_BITS(val, dither_cfg->dither_out_depth2,
			DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH2_SHIFT,
			4);

	if (dither_cfg->mode == DITHER_MODE_PATTERN) {
		val = MERGE_BITS(val, dither_cfg->autotemp,
				DPU_POSTPIPE_DITHER_MODE_DITHER_AUTO_TEMP_SHIFT,
				1);
		val = MERGE_BITS(val, dither_cfg->rotatemode,
				DPU_POSTPIPE_DITHER_MODE_DITHER_ROTATE_MODE_SHIFT,
				2);
		val = MERGE_BITS(val, dither_cfg->temporalvalue,
				DPU_POSTPIPE_DITHER_MODE_DITHER_TEMP_VALUE_SHIFT,
				7);
		val = MERGE_BITS(val, dither_cfg->patternbits,
				DPU_POSTPIPE_DITHER_MODE_DITHER_PATTERN_BIT_SHIFT,
				3);

		for (i = 0; i < DITHER_BAYER_MAP_SIZE; i = i + 4) {
			map_val = 0;
			map_val = MERGE_BITS(map_val, dither_cfg->bayermap[i],
					DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP00_SHIFT,
					8);
			map_val = MERGE_BITS(map_val, dither_cfg->bayermap[i + 1],
					DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP01_SHIFT,
					8);
			map_val = MERGE_BITS(map_val, dither_cfg->bayermap[i + 2],
					DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP02_SHIFT,
					8);
			map_val = MERGE_BITS(map_val, dither_cfg->bayermap[i + 3],
					DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP03_SHIFT,
					8);
			DPU_REG_WRITE(hw, DPU_POSTPIPE_DITHER_MAP_1 + i, map_val,
					CMDLIST_WRITE);
		}
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_DITHER_MODE, val, CMDLIST_WRITE);
}

#define RC_BS_OFFSET (0x830000 - 0x820000)

void dpu_post_pipe_rc_stream_config(struct dpu_hw_blk *hw, void *rc_cfg)
{
	int i;
	struct dpu_rc_cfg *cfg = (struct dpu_rc_cfg *)rc_cfg;

	for (i = 0; i < cfg->acrp_bs_len; ++i)
		DPU_REG_WRITE(hw, RC_BS_OFFSET + i * 4, cfg->rc_bs[i], CMDLIST_WRITE);
}

void dpu_post_pipe_rc_config(struct dpu_hw_blk *hw, void *rc_cfg)
{
	uint32_t value = 0;
	struct dpu_rc_cfg *cfg = (struct dpu_rc_cfg *)rc_cfg;

	value = ((ACRP_PIXEL_FORMAT_REAL_RGB << DPU_POSTPIPE_WORK_MODE_ACRP_PIXEL_FORMAT_SHIFT) |
			(cfg->work_mode << DPU_POSTPIPE_WORK_MODE_ACRP_WORK_MODE_SHIFT) |
			(ACRP_SPR_POS << DPU_POSTPIPE_WORK_MODE_ACRP_SPR_POS_SHIFT) |
			(cfg->white_mode_en << DPU_POSTPIPE_WORK_MODE_ACRP_WHITE_MODE_EN_SHIFT));

	DPU_REG_WRITE(hw, DPU_POSTPIPE_WORK_MODE, value, CMDLIST_WRITE);

	value = ((cfg->set_val_r << DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_R_SHIFT) |
			(cfg->set_val_g << DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_G_SHIFT));

	DPU_REG_WRITE(hw, DPU_POSTPIPE_SETVAL0, value, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_POSTPIPE_SETVAL1, cfg->set_val_b, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_POSTPIPE_BS_LEN, cfg->acrp_bs_len, CMDLIST_WRITE);
}

void dpu_post_pipe_top_status_clear(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
}

uint32_t dpu_post_pipe_crc_dump(struct dpu_hw_blk *hw, bool dsc_crc_selected)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return -1;
	}

	if (dsc_crc_selected)
		return dpu_hw_outctrl_dsc_crc_get();
	else
		/* TODO: call frc crc func */
		return 0;
}

void dpu_post_pipe_scaler_out_size_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg)
{
	uint32_t val = 0;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	val = MERGE_BITS(val, hw_cfg->lm_width,
			DPU_POSTPIPE_POST_IN_SIZE_M_INWIDTH_SHIFT,
			16);
	val = MERGE_BITS(val, hw_cfg->lm_height,
			DPU_POSTPIPE_POST_IN_SIZE_M_INHEIGHT_SHIFT,
			16);
	DPU_REG_WRITE(hw, DPU_POSTPIPE_POST_IN_SIZE, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_BITS(val, hw_cfg->panel_width,
			DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_WIDTH_SHIFT, 16);
	val = MERGE_BITS(val, hw_cfg->panel_height,
			DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_HEIGHT_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_POSTPIPE_POST_OUT_SIZE, val, CMDLIST_WRITE);
	DPU_DEBUG("set post pipe size, input(WxH):(%dx%d), output(%dx%d)\n",
			hw_cfg->lm_width, hw_cfg->lm_height,
			hw_cfg->panel_width, hw_cfg->panel_height);
}

void dpu_post_pipe_r2y_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg)
{
	int i;
	uint32_t val;
	struct dpu_csc_matrix_cfg *matrix_cfg;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*matrix_cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*matrix_cfg));
	}

	matrix_cfg = hw_cfg->data;

	for (i = 0; i < (CSC_MATRIX_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_MASK_BITS(val, matrix_cfg->matrix[i << 1],
				DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX00_SHIFT,
				DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX00_MASK);
		val = MERGE_MASK_BITS(val, matrix_cfg->matrix[(i << 1) + 1],
				DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX01_SHIFT,
				DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX01_MASK);
		DPU_REG_WRITE(hw, DPU_POSTPIPE_R2Y_TABLE0 + (i << 2),
				val, CMDLIST_WRITE);
	}

	// for (i = 0; i < CSC_MATRIX_SIZE; ++i) {
	// 	DPU_INFO("HZF matrix[%d]:%d\n", i, matrix_cfg->matrix[i]);
	// }
}

void dpu_post_pipe_y2r_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg)
{
	int i;
	uint32_t val;
	struct dpu_csc_matrix_cfg *matrix_cfg;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*matrix_cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*matrix_cfg));
	}

	matrix_cfg = hw_cfg->data;

	for (i = 0; i < (CSC_MATRIX_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_MASK_BITS(val, matrix_cfg->matrix[i << 1],
				DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX00_SHIFT,
				DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX00_MASK);
		val = MERGE_MASK_BITS(val, matrix_cfg->matrix[(i << 1) + 1],
				DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX01_SHIFT,
				DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX01_MASK);
		DPU_REG_WRITE(hw, DPU_POSTPIPE_Y2R_TABLE0 + (i << 2),
				val, CMDLIST_WRITE);
	}

	// for (i = 0; i < CSC_MATRIX_SIZE; ++i) {
	// 	DPU_INFO("HZF matrix[%d]:%d\n", i, matrix_cfg->matrix[i]);
	// }
}

void dpu_post_pipe_r2y_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_R2Y_EN, enable, CMDLIST_WRITE);
}

void dpu_post_pipe_y2r_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_Y2R_EN, enable, CMDLIST_WRITE);
}

void dpu_post_pipe_dd_wdma_config(struct dpu_hw_blk *hw, struct post_pipe_dd_wdma_cfg *dd_wdma_cfg)
{
	dpu_postpipe_dd_crop_en_t crop_en = {0};
	dpu_postpipe_dd_crop_x_t crop_x = {0};
	dpu_postpipe_dd_crop_y_t crop_y = {0};
	dpu_postpipe_dd_format_t dd_format = {0};
	bool flag;

	flag = dd_wdma_cfg->use_cmdlist ? CMDLIST_WRITE : DIRECT_WRITE;


	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	crop_en.reg.dd_crop_en = dd_wdma_cfg->dd_crop_en;
	DPU_REG_WRITE(hw, DPU_POSTPIPE_DD_CROP_EN, crop_en.val, flag);

	crop_x.reg.crop0_x_left = dd_wdma_cfg->dd_crop_left;
	crop_x.reg.crop0_x_right = dd_wdma_cfg->dd_crop_right;
	DPU_REG_WRITE(hw, DPU_POSTPIPE_DD_CROP_X, crop_x.val, flag);

	crop_y.reg.crop0_y_top = dd_wdma_cfg->dd_crop_top;
	crop_y.reg.crop0_y_bot = dd_wdma_cfg->dd_crop_bottom;
	DPU_REG_WRITE(hw, DPU_POSTPIPE_DD_CROP_Y, crop_y.val, flag);

	dd_format.reg.dd_out_format = dd_wdma_cfg->dd_wb_format;
	DPU_REG_WRITE(hw, DPU_POSTPIPE_DD_FORMAT, dd_format.val, flag);
}

void dpu_post_pipe_dbg_irq_get(struct dpu_hw_blk *hw, uint32_t *data)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_POSTPIPE_POSTPIPE_INT_INT_MASK, 0xff, DIRECT_WRITE);
	*data = DPU_REG_READ(hw, DPU_POSTPIPE_POSTPIPE_INT_INT_RAW);
	DPU_REG_WRITE(hw, DPU_POSTPIPE_POSTPIPE_INT_INT_RAW, 0xff, DIRECT_WRITE);
	DPU_COLOR_DEBUG("postpipe_irq_event cb is %u (0x%x)\n", *data, *data);
}

void dpu_post_pipe_second_level_irq_set(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	if (enable) {
		DPU_REG_WRITE(hw, DPU_POSTPIPE_POSTPIPE_INT_INT_MASK, 0x7, DIRECT_WRITE);
		DPU_COLOR_DEBUG("DPU_POSTPIPE_POSTPIPE_INT_INT_MASK is 0x7\n");
	} else {
		DPU_REG_WRITE(hw, DPU_POSTPIPE_POSTPIPE_INT_INT_MASK, 0xff, DIRECT_WRITE);
		DPU_COLOR_DEBUG("DPU_POSTPIPE_POSTPIPE_INT_INT_MASK is 0xff\n");
	}
}
