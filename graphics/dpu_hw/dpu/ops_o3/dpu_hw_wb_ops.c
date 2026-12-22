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

#include "dpu_hw_wb_ops.h"
#include "dpu_wb_pipe.h"
#include "dpu_wdma_wb_path.h"
#include "dpu_wdma_top.h"

#define GET_CONTINUOUS_REG_ADDR(base, index)    ((base) + (index) * 0x04)

#define WB_ADDR_OFFSET_REG_NUM    2
#define ADDR_LOW_BIT_SIZE         32
#define NEXT_ONE_REG              1
#define WB_OUTSTANDING_NUM        31
#define WB_BURST_LEN              15
#define WB_BOUNDARY_EN            1

#define CMDLIST_RESET_RESERVE_CFG 0x3c
#define WB_CORE_PIPE_TO_OFFSET    0x4000

#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_VAL    0xFFFF0000
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_VAL    0xFFFF0000
#define DPU_WDMA_TOP_WB_CRC_ENABLE_VAL           0x00000003

static void dpu_wb_module_enable_setup(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_mode_ctrl_t wb_mode;
	dpu_wdma_wb_path_wb_axi_side_signal_t signal;

	wb_mode.val = 0;
	wb_mode.reg.wb_offline_en = cfg->is_offline_mode;
	wb_mode.reg.wb_out_format = cfg->output_format;
	wb_mode.reg.wb_wdma_fbc_en = cfg->is_afbc;
	wb_mode.reg.wb_flip_mode = cfg->frame_flip_mode;
	wb_mode.reg.wb_rot_mode = cfg->frame_rot_mode;

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_MODE_CTRL, wb_mode.val, CMDLIST_WRITE);

	signal.reg.wb_wdma_qos = cfg->qos;
	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_AXI_SIDE_SIGNAL, signal.val, CMDLIST_WRITE);
}

/* set the configurations of input frame */
static void dpu_hw_wb_input_setup(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_in_size_t input_size;
	input_size.val = 0;
	input_size.reg.wb_in_height = cfg->input_height;
	input_size.reg.wb_in_width = cfg->input_width;

	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_IN_SIZE, input_size.val, CMDLIST_WRITE);
}

static void dpu_wb_pipe_enable_setup(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_offline_en_t offline_en;

	offline_en.val = 0;
	offline_en.reg.wb_offline_en = cfg->is_offline_mode;
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_OFFLINE_EN, offline_en.val, CMDLIST_WRITE);

	dpu_wb_pipe_wb_out_format_m_t out_format;
	out_format.val = 0;
	out_format.reg.wb_out_format_m = cfg->output_format;
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_OUT_FORMAT_M, out_format.val, CMDLIST_WRITE);
}

static void __conf_wb_output_original_area(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_out_ori_pic_size_t original_area;
	original_area.val = 0;
	original_area.reg.wb_out_ori_height = cfg->output_original_height;
	original_area.reg.wb_out_ori_width = cfg->output_original_width;
	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_OUT_ORI_PIC_SIZE, original_area.val, CMDLIST_WRITE);
}

static void __conf_wb_output_subframe_area(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_out_subframe_cord_t subframe_cord;
	subframe_cord.val = 0;
	subframe_cord.reg.wb_out_subframe_ltopx = cfg->output_subframe_rect.x;
	subframe_cord.reg.wb_out_subframe_ltopy = cfg->output_subframe_rect.y;
	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_OUT_SUBFRAME_CORD, subframe_cord.val, CMDLIST_WRITE);

	dpu_wdma_wb_path_wb_out_subframe_size_t subframe_size;
	subframe_size.val = 0;
	subframe_size.reg.wb_out_subframe_height = cfg->output_subframe_rect.h;
	subframe_size.reg.wb_out_subframe_width = cfg->output_subframe_rect.w;
	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_OUT_SUBFRAME_SIZE, subframe_size.val, CMDLIST_WRITE);
}

static void __conf_wb_base_addr(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	uint32_t reg_addr;
	int i;

	for (i = 0; i < cfg->plane_count; i++) {
		reg_addr = GET_CONTINUOUS_REG_ADDR(DPU_WDMA_WB_PATH_WB_WDMA_BASE_ADDR0_LOW,
			(i * WB_ADDR_OFFSET_REG_NUM));
		DPU_REG_WRITE(hw, reg_addr, cfg->wdma_base_addrs[i], CMDLIST_WRITE);

		reg_addr = GET_CONTINUOUS_REG_ADDR(reg_addr, NEXT_ONE_REG);
		DPU_REG_WRITE(hw, reg_addr,
			cfg->wdma_base_addrs[i] >> ADDR_LOW_BIT_SIZE, CMDLIST_WRITE);
	}
}

static void __conf_wb_format(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg)
{
	dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix0_t matrix;
	int i;

	matrix.val = 0;

	for (i = 0; i < (CSC_MATRIX_SIZE >> 1); i++) {
		matrix.reg.fmt_cvt_rgb2yuv_matrix00 = cfg->csc_cfg.matrix[i << 1];
		matrix.reg.fmt_cvt_rgb2yuv_matrix01 = cfg->csc_cfg.matrix[(i << 1) + 1];
		DPU_REG_WRITE(hw, DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0 + (i << 2), matrix.val, CMDLIST_WRITE);
	}
}

static void __conf_wb_crop_area(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_crop0_en_t crop0_en;
	dpu_wb_pipe_wb_crop1_en_t crop1_en;
	dpu_wb_pipe_wb_crop2_en_t crop2_en;

	dpu_wb_pipe_wb_crop0_ltop_t crop0_ltop;
	dpu_wb_pipe_wb_crop0_rbot_t crop0_rbot;

	dpu_wb_pipe_wb_crop1_ltop_t crop1_ltop;
	dpu_wb_pipe_wb_crop1_rbot_t crop1_rbot;

	dpu_wb_pipe_wb_crop2_ltop_t crop2_ltop;
	dpu_wb_pipe_wb_crop2_rbot_t crop2_rbot;

	crop0_en.val = 0;
	crop1_en.val = 0;
	crop2_en.val = 0;

	crop0_ltop.val = 0;
	crop0_rbot.val = 0;
	crop1_ltop.val = 0;
	crop1_rbot.val = 0;
	crop2_ltop.val = 0;
	crop2_rbot.val = 0;

	crop0_en.reg.wb_crop0_en = cfg->crop0_en;
	crop1_en.reg.wb_crop1_en = cfg->crop1_en;
	crop2_en.reg.wb_crop2_en = cfg->crop2_en;

	if (cfg->crop0_en) {
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP0_EN, crop0_en.val, CMDLIST_WRITE);
		crop0_ltop.reg.wb_crop0_ltopx = cfg->crop0_area.x1;
		crop0_ltop.reg.wb_crop0_ltopy = cfg->crop0_area.y1;

		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP0_LTOP, crop0_ltop.val, CMDLIST_WRITE);

		crop0_rbot.reg.wb_crop0_rbotx = cfg->crop0_area.x2;
		crop0_rbot.reg.wb_crop0_rboty = cfg->crop0_area.y2;
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP0_RBOT, crop0_rbot.val, CMDLIST_WRITE);
	}

	if (cfg->crop1_en) {
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP1_EN, crop1_en.val, CMDLIST_WRITE);
		crop1_ltop.reg.wb_crop1_ltopx = cfg->crop1_area.x1;
		crop1_ltop.reg.wb_crop1_ltopy = cfg->crop1_area.y1;

		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP1_LTOP, crop1_ltop.val, CMDLIST_WRITE);

		crop1_rbot.reg.wb_crop1_rbotx = cfg->crop1_area.x2;
		crop1_rbot.reg.wb_crop1_rboty = cfg->crop1_area.y2;
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP1_RBOT, crop1_rbot.val, CMDLIST_WRITE);
	}

	if (cfg->crop2_en) {
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP2_EN, crop2_en.val, CMDLIST_WRITE);
		crop2_ltop.reg.wb_crop2_ltopx = cfg->crop2_area.x1;
		crop2_ltop.reg.wb_crop2_ltopy = cfg->crop2_area.y1;

		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP2_LTOP, crop2_ltop.val, CMDLIST_WRITE);

		crop2_rbot.reg.wb_crop2_rbotx = cfg->crop2_area.x2;
		crop2_rbot.reg.wb_crop2_rboty = cfg->crop2_area.y2;
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_CROP2_RBOT, crop2_rbot.val, CMDLIST_WRITE);
	}

}

static void __conf_wb_dither(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_dither_en_t dither_on;
	dpu_wb_pipe_wb_dither_t dither_cfg;
	dpu_wb_pipe_wb_dither_coef_1_t coef;
	int i;

	dither_on.val =  0;
	dither_cfg.val = 0;
	coef.val = 0;

	if (cfg->dither_en) {
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_DITHER_EN, dither_on.val, CMDLIST_WRITE);
		dither_cfg.reg.wb_dither_mode = cfg->dither_cfg.mode;
		dither_cfg.reg.wb_dither_out_dpth0 = cfg->dither_cfg.dither_out_depth0;
		dither_cfg.reg.wb_dither_out_dpth1 = cfg->dither_cfg.dither_out_depth1;
		dither_cfg.reg.wb_dither_out_dpth2 = cfg->dither_cfg.dither_out_depth2;

		if (cfg->dither_cfg.mode == DITHER_MODE_PATTERN) {
			dither_cfg.reg.wb_dither_auto_temp_en = cfg->dither_cfg.autotemp;
			dither_cfg.reg.wb_dither_rot_mode = cfg->dither_cfg.rotatemode;
			dither_cfg.reg.wb_dither_tmp_value = cfg->dither_cfg.temporalvalue;
			dither_cfg.reg.wb_dither_pattern_bits = cfg->dither_cfg.patternbits;

			for (i = 0; i < DITHER_BAYER_MAP_SIZE; i = i + 4) {
				coef.reg.wb_dither_bayer_map0 = cfg->dither_cfg.bayermap[i];
				coef.reg.wb_dither_bayer_map1 = cfg->dither_cfg.bayermap[i + 1];
				coef.reg.wb_dither_bayer_map2 = cfg->dither_cfg.bayermap[i + 2];
				coef.reg.wb_dither_bayer_map3 = cfg->dither_cfg.bayermap[i + 3];
				DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_DITHER_COEF_1 + i, coef.val,
						CMDLIST_WRITE);
				DPU_INFO("bayermap[%d] = %d, bayermap[%d] = %d, bayermap[%d] = %d, bayermap[%d] = %d\n",
					i, cfg->dither_cfg.bayermap[i], i+1, cfg->dither_cfg.bayermap[i+1],
					i+2, cfg->dither_cfg.bayermap[i+2], i+3, cfg->dither_cfg.bayermap[i+3]);
			}
		}
		DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_DITHER, dither_cfg.val, CMDLIST_WRITE);
	}
}

static void __conf_wb_afbc(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_afbc_mode_t afbc_mod;
	afbc_mod.val = 0;
	afbc_mod.reg.fbc_copy_mode_en = cfg->is_afbc_copy_mode;
	afbc_mod.reg.fbc_default_color_en = cfg->is_afbc_default_color;
	afbc_mod.reg.fbc_tile_wide = cfg->is_afbc_32x8;
	afbc_mod.reg.fbc_tile_split_en = cfg->is_afbc_split;
	afbc_mod.reg.fbc_yuv_transform_en = cfg->is_afbc_yuv_transform;
	afbc_mod.reg.fbc_tile_hd_mode_en = cfg->is_afbc_tile_header_mode;

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_AFBC_MODE, afbc_mod.val, CMDLIST_WRITE);
}

static void __conf_wb_stride(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg)
{
    dpu_wdma_wb_path_wb_wdma_stride_t reg;

    reg.val = 0;

    if (!cfg->is_afbc)
        reg.reg.wb_wdma_stride = cfg->raw_format_stride;

    DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_WDMA_STRIDE, reg.val, CMDLIST_WRITE);
}

static void __conf_wb_sliceinfo(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_slice_info_t slice_info;

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_SLICE_MODE_CTRL,
			cfg->slice_header_wren, CMDLIST_WRITE);

	slice_info.reg.wb_slice_size = cfg->slice_size;
	slice_info.reg.wb_slice_num = cfg->slice_num;
	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_SLICE_INFO, slice_info.val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_SLICEINFO_ADDR_LOW,
			cfg->sliceinfor_addr_low, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_SLICEINFO_HIGH,
			cfg->sliceinfor_addr_high, CMDLIST_WRITE);
}

/* set the configurations of output frame */
static void dpu_hw_wb_output_setup(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	__conf_wb_output_original_area(hw, cfg);

	__conf_wb_output_subframe_area(hw, cfg);

	__conf_wb_base_addr(hw, cfg);

	__conf_wb_stride(hw, cfg);

	__conf_wb_afbc(hw, cfg);

	__conf_wb_sliceinfo(hw, cfg);
}

static void dpu_hw_wb_pipe_scl_blur_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL0_DNBLUR_ENABLE, enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL1_DNBLUR_ENABLE, enable, CMDLIST_WRITE);
}

static void dpu_hw_wb_pipe_scl_blur_0_set(struct dpu_hw_blk *hw,
		struct dpu_scl_blur_4x4_cfg *cfg)
{
	uint32_t val, tmp;
	int i;

	/* 0x130 input size */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->input_width,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_WIDTH_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, cfg->input_height,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_HEIGHT_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE,
			val, CMDLIST_WRITE);

	/* 0x134 output size */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->output_width,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_WIDTH_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, cfg->output_height,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_HEIGHT_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE,
			val, CMDLIST_WRITE);


	/* 0x140 step */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->step_hori_4x4,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_HORI_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_HORI_MASK);
	val = MERGE_MASK_BITS(val, cfg->step_vert_4x4,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_VERT_SHIFT,
			DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_VERT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP, val, CMDLIST_WRITE);

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_0; ++i) {
		/**
		 * coef_00.coef0: [ 9 :  0] is signed in complement form,
		 * coef_00.coef1: [19 :  10] is signed in complement form,
		 * coef_00.coef2: [29 :  20] is signed in complement form,
		 */
		val = 0;
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef0[i] & 0x1FF) |
				(cfg->array_coef_00.coef0[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_0_4_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_0_4_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef1[i] & 0x1FF) |
				(cfg->array_coef_00.coef1[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef2[i] & 0x1FF) |
				(cfg->array_coef_00.coef2[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_MASK);

		DPU_REG_WRITE(hw, WB_SCL0_BLUR_COEF_00_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);

		/**
		 * coef_03.coef0: [ 9 :  0] is signed in complement form,
		 * coef_03.coef1: [19 :  10] is signed in complement form,
		 * coef_03.coef2: [29 :  20] is signed in complement form,
		 */
		val = 0;
		tmp = 0;
		tmp |= ((cfg->array_coef_03.coef0[i] & 0x1FF) |
				(cfg->array_coef_03.coef0[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_0_30_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_0_30_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_03.coef1[i] & 0x1FF) |
				(cfg->array_coef_03.coef1[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_1_30_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_1_30_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_03.coef2[i] & 0x1FF) |
				(cfg->array_coef_03.coef2[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_2_30_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_2_30_MASK);

		DPU_REG_WRITE(hw, WB_SCL0_BLUR_COEF_03_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);
	}

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_1; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->array_coef_01.coef0[i],
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_0_25_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_0_25_MASK);
		val = MERGE_MASK_BITS(val, cfg->array_coef_01.coef1[i],
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_1_25_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_1_25_MASK);
		DPU_REG_WRITE(hw, WB_SCL0_BLUR_COEF_01_BASE_0, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->array_coef_02.coef0[i],
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_0_30_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_0_30_MASK);
		val = MERGE_MASK_BITS(val, cfg->array_coef_02.coef1[i],
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_1_30_SHIFT,
				DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_1_30_MASK);
		DPU_REG_WRITE(hw, WB_SCL0_BLUR_COEF_02_BASE_0, val, CMDLIST_WRITE);
	}
}

static void dpu_hw_wb_pipe_scl_blur_1_set(struct dpu_hw_blk *hw,
		struct dpu_scl_blur_4x4_cfg *cfg)
{
	uint32_t val, tmp;
	int i;

	/* 0x138 input size */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->input_width,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_WIDTH_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, cfg->input_height,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_HEIGHT_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE,
			val, CMDLIST_WRITE);

	/* 0x13c output size */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->output_width,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_WIDTH_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, cfg->output_height,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_HEIGHT_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE,
			val, CMDLIST_WRITE);

	/* 0x144 step */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->step_hori_4x4,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_HORI_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_HORI_MASK);
	val = MERGE_MASK_BITS(val, cfg->step_vert_4x4,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_VERT_SHIFT,
			DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_VERT_MASK);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP, val, CMDLIST_WRITE);

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_0; ++i) {
		/**
		 * coef_00.coef0: [ 9 :  0] is signed in complement form,
		 * coef_00.coef1: [19 :  10] is signed in complement form,
		 * coef_00.coef2: [29 :  20] is signed in complement form,
		 */
		val = 0;
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef0[i] & 0x1FF) |
				(cfg->array_coef_00.coef0[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_0_34_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_0_34_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef1[i] & 0x1FF) |
				(cfg->array_coef_00.coef1[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_1_34_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_1_34_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef2[i] & 0x1FF) |
				(cfg->array_coef_00.coef2[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_2_34_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_2_34_MASK);

		DPU_REG_WRITE(hw, WB_SCL1_BLUR_COEF_00_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);

		/**
		 * coef_03.coef0: [ 9 :  0] is signed in complement form,
		 * coef_03.coef1: [19 :  10] is signed in complement form,
		 * coef_03.coef2: [29 :  20] is signed in complement form,
		 */
		val = 0;
		tmp = 0;
		tmp |= ((cfg->array_coef_03.coef0[i] & 0x1FF) |
				(cfg->array_coef_03.coef0[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_0_22_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_0_22_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef1[i] & 0x1FF) |
				(cfg->array_coef_00.coef1[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_1_22_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_1_22_MASK);
		tmp = 0;
		tmp |= ((cfg->array_coef_00.coef2[i] & 0x1FF) |
				(cfg->array_coef_00.coef2[i] >> 15 & 0x200));
		val = MERGE_MASK_BITS(val, tmp,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_2_22_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_2_22_MASK);

		DPU_REG_WRITE(hw, WB_SCL1_BLUR_COEF_03_BASE_0 + (i << 2),
				val, CMDLIST_WRITE);
	}

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_1; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->array_coef_01.coef0[i],
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_0_18_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_0_18_MASK);
		val = MERGE_MASK_BITS(val, cfg->array_coef_01.coef1[i],
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_1_18_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_1_18_MASK);
		DPU_REG_WRITE(hw, WB_SCL1_BLUR_COEF_01_BASE_0, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->array_coef_02.coef0[i],
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_0_43_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_0_43_MASK);
		val = MERGE_MASK_BITS(val, cfg->array_coef_02.coef1[i],
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_1_43_SHIFT,
				DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_1_43_MASK);
		DPU_REG_WRITE(hw, WB_SCL1_BLUR_COEF_02_BASE_0, val, CMDLIST_WRITE);
	}
}

static void scl_blur_4x4_config_dump(struct dpu_scl_blur_4x4_cfg *cfg)
{
	int i;

	if (!cfg->enable)
		return;

	DPU_INFO("input size (WxH):(%dx%d), output size (WxH):(%dx%d)\n",
			cfg->input_width, cfg->input_height,
			cfg->output_width, cfg->output_height);
	DPU_INFO("hori step:%d, vert step: %d\n",
			cfg->step_hori_4x4,
			cfg->step_vert_4x4);

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_0; ++i) {
		DPU_INFO("coef_00[%d] 0:0x%x, 1:0x%x, 2:0x%x\n", i,
				cfg->array_coef_00.coef0[i],
				cfg->array_coef_00.coef1[i],
				cfg->array_coef_00.coef2[i]);
	}

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_1; ++i) {
		DPU_INFO("coef_01[%d] 0:0x%x, 1:0x%x\n", i,
				cfg->array_coef_01.coef0[i],
				cfg->array_coef_01.coef1[i]);
	}

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_1; ++i) {
		DPU_INFO("coef_02[%d] 0:0x%x, 1:0x%x\n", i,
				cfg->array_coef_02.coef0[i],
				cfg->array_coef_02.coef1[i]);
	}

	for (i = 0; i < SCL_BLUR_COEF_4_TAP_0; ++i) {
		DPU_INFO("coef_03[%d] 0:0x%x, 1:0x%x, 2:0x%x\n", i,
				cfg->array_coef_03.coef0[i],
				cfg->array_coef_03.coef1[i],
				cfg->array_coef_03.coef2[i]);
	}
}

static void dpu_hw_scl_blur_config_dump(struct dpu_scaler_down_blur_cfg *scl_blur_cfg)
{
	struct dpu_scl_blur_4x4_cfg *cfg_00, *cfg_01;

	cfg_00 = &scl_blur_cfg->scl_blur_00_cfg;
	cfg_01 = &scl_blur_cfg->scl_blur_01_cfg;

	DPU_INFO("scl_blur_00 is %sable\n", cfg_00->enable ? "en" : "dis");
	scl_blur_4x4_config_dump(cfg_00);

	DPU_INFO("scl_blur_01 is %sable\n", cfg_01->enable ? "en" : "dis");
	scl_blur_4x4_config_dump(cfg_01);
}

static void dpu_hw_wb_pipe_scl_blur_set(struct dpu_hw_blk *hw,
		struct dpu_scaler_down_blur_cfg *scl_blur_cfg)
{
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL0_DNBLUR_ENABLE,
			scl_blur_cfg->scl_blur_00_cfg.enable,
			CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_WB_PIPE_WB_SCL1_DNBLUR_ENABLE,
			scl_blur_cfg->scl_blur_01_cfg.enable,
			CMDLIST_WRITE);

	if (scl_blur_cfg->scl_blur_00_cfg.enable)
		dpu_hw_wb_pipe_scl_blur_0_set(hw, &scl_blur_cfg->scl_blur_00_cfg);
	if (scl_blur_cfg->scl_blur_01_cfg.enable)
		dpu_hw_wb_pipe_scl_blur_1_set(hw, &scl_blur_cfg->scl_blur_01_cfg);

	dpu_hw_scl_blur_config_dump(scl_blur_cfg);
}

static void dpu_hw_wb_pipe_scl_blur_setup(struct dpu_hw_blk *hw,
		struct wb_frame_cfg *cfg)
{
	dpu_hw_wb_pipe_scl_blur_enable(hw, cfg->scl_blur_en);

	DPU_DEBUG("scl_blur_en %d\n", cfg->scl_blur_en);
	if (!cfg->scl_blur_en)
		return;

	dpu_hw_wb_pipe_scl_blur_set(hw, &cfg->scl_blur_cfg);
}

static void dpu_hw_wb_pipe_cfg_setup(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg)
{
	struct dpu_hw_blk hw_wb_pipe;

	if (!hw) {
		DPU_ERROR("input dpu_hw_blk was invalid parameter\n");
		return;
	} else if (!cfg) {
		DPU_ERROR("input wb_frame_cfg was invalid parameter\n");
		return;
	}

	dpu_mem_cpy(&hw_wb_pipe, hw, sizeof(struct dpu_hw_blk));
	hw_wb_pipe.blk_offset += WB_CORE_PIPE_TO_OFFSET;

	dpu_wb_pipe_enable_setup(&hw_wb_pipe, cfg);

	dpu_hw_wb_input_setup(&hw_wb_pipe, cfg);

	__conf_wb_crop_area(&hw_wb_pipe, cfg);

	__conf_wb_dither(&hw_wb_pipe, cfg);

	__conf_wb_format(&hw_wb_pipe, cfg);

	dpu_hw_wb_pipe_scl_blur_setup(&hw_wb_pipe, cfg);
}

void dpu_hw_wb_cfg_setup(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg)
{
	if (!hw) {
		DPU_ERROR("input dpu_hw_blk was invalid parameter\n");
		return;
	} else if (!cfg) {
		DPU_ERROR("input wb_frame_cfg was invalid parameter\n");
		return;
	}

	dpu_wb_module_enable_setup(hw, cfg);

	dpu_hw_wb_output_setup(hw, cfg);

	dpu_hw_wb_pipe_cfg_setup(hw, cfg);
}

static void dpu_hw_wb_pipe_reset(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_WB_PIPE_REG_DEFAULT_NS, REG_BANK_RESET_VAL, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, 0, CMDLIST_WRITE);
}

void dpu_hw_wb_reset(struct dpu_hw_blk *hw)
{
	struct dpu_hw_blk hw_wb_pipe;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_REG_DEFAULT_NS, REG_BANK_RESET_VAL, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, 0, CMDLIST_WRITE);

	dpu_wdma_wb_path_wb_axi_feature_t outstanding_num;
	outstanding_num.val = 0;
	outstanding_num.reg.wb_wdma_outstanding_num = 0x1f;
	outstanding_num.reg.wb_wdma_burst_len = WB_BURST_LEN;
	outstanding_num.reg.wb_wdma_boundary_en = WB_BOUNDARY_EN;

	dpu_mem_cpy(&hw_wb_pipe, hw, sizeof(struct dpu_hw_blk));
	hw_wb_pipe.blk_offset += WB_CORE_PIPE_TO_OFFSET;
	dpu_hw_wb_pipe_reset(&hw_wb_pipe);

	/* reconfigure wdma outstanding num after reset */
	// DPU_REG_WRITE(hw, DPU_WDMA_WB_PATH_WB_AXI_FEATURE, outstanding_num.val, CMDLIST_WRITE);
}

static void dpu_hw_wb_core_parse_dbg_bus0(struct dpu_hw_blk *hw)
{

}

static void dpu_hw_wb_core_parse_dbg_bus1(struct dpu_hw_blk *hw)
{

}

static void dpu_hw_wb_core_parse_dbg_bus2(struct dpu_hw_blk *hw)
{

}

static void dpu_hw_wb_core_parse_dbg_bus3(struct dpu_hw_blk *hw)
{

}

static void dpu_hw_wb_core_parse_dbg_bus4(struct dpu_hw_blk *hw)
{

}

void dpu_hw_wb_core_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_hw_wb_core_parse_dbg_bus0(hw);
	dpu_hw_wb_core_parse_dbg_bus1(hw);
	dpu_hw_wb_core_parse_dbg_bus2(hw);
	dpu_hw_wb_core_parse_dbg_bus3(hw);
	dpu_hw_wb_core_parse_dbg_bus4(hw);
}

static void dpu_hw_wb_top_parse_arg_dbg_info(struct dpu_hw_blk *hw)
{

}

static void dpu_hw_wb_top_parse_dbg_irq_raw(struct dpu_hw_blk *hw)
{
	uint32_t value;
	char s[128];
	int i;

	DPU_DUMP_REG("wb_top", hw->blk_id, DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW);

	value = DPU_REG_READ(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW);
	for (i = 0; i < 3; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "arb1_wr_timeout\n");
	}

	for (i = 0; i < 2; i++) {
		if (value & BIT(i + 3))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "arb0_wr_timeout\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 5))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "mmu_timeout_err\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 8))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "mmu_tbu_size_err\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 11))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "mmu_tlb_miss\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 14))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "va_missmatch\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 17))
			DPU_DFX_INFO("wb_top", hw->blk_id, s, "mmu_resp_err\n");
	}

	if (value & BIT(20))
		DPU_DFX_INFO("wb_top", hw->blk_id, s, "wdma_resp_err0\n");


	if (value & BIT(21))
		DPU_DFX_INFO("wb_top", hw->blk_id, s, "wdma_resp_err1\n");

	if (value & BIT(22))
		DPU_DFX_INFO("wb_top", hw->blk_id, s, "dd-dbg-in_pnum_err\n");
}

static void dpu_hw_wb_top_parse_irq_raw(struct dpu_hw_blk *hw)
{

}

void dpu_hw_wb_top_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_hw_wb_top_parse_arg_dbg_info(hw);
	dpu_hw_wb_top_parse_dbg_irq_raw(hw);
	dpu_hw_wb_top_parse_irq_raw(hw);
}

void dpu_hw_wb_top_status_clear(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE_NO_LOG(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW, 0xFFFFFFFF);
	DPU_REG_WRITE_NO_LOG(hw, DPU_WDMA_TOP_WB_DBG_INT_INT_RAW, 0xFFFFFFFF);
}

void dpu_hw_wb_top_ro_trig_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
}

void dpu_hw_wb_core_ro_trig_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

}

void dpu_hw_wb_top_dbg_irq_enable(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;

	/* unmask below error irq:
	 * [4:0] master_wr_timeout
	 * [7:5] mmu_timeout_err
	 * [10:8] mmu_tbu_size_err
	 * [13:11] mmu_tlb_miss
	 * [19:17] mmu_resp_err
	 * [21:20] wdma_resp_err
	 */
	value = enable ? 0x3E3FFF : 0;
	DPU_REG_WRITE(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK, value, DIRECT_WRITE);
}

void dpu_hw_wb_top_dbg_irq_clear(struct dpu_hw_blk *hw)
{
	dpu_hw_wb_top_status_clear(hw);
}

uint32_t dpu_hw_wb_top_wb_dbg_irq_dump(struct dpu_hw_blk *hw)
{
	return DPU_REG_READ(hw, DPU_WDMA_TOP_WB_DBG_INT_INT_RAW);
}

uint32_t dpu_hw_wb_top_dbg_irq_dump(struct dpu_hw_blk *hw)
{
	return DPU_REG_READ(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW);
}

void dpu_hw_wb_top_dbg_irq_parse(uint8_t wch_id, uint32_t value)
{
	char s[128];
	int i;

	DPU_DFX_INFO("wb_top", wch_id, s, "dbg irq raw status is 0x%x", value);

	for (i = 0; i < 3; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("wb_top", wch_id, s, "arb1_wr_timeout\n");
	}

	for (i = 0; i < 2; i++) {
		if (value & BIT(i + 3))
			DPU_DFX_INFO("wb_top", wch_id, s, "arb0_wr_timeout\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 5))
			DPU_DFX_INFO("wb_top", wch_id, s, "mmu_timeout_err\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 8))
			DPU_DFX_INFO("wb_top", wch_id, s, "mmu_tbu_size_err\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 11))
			DPU_DFX_INFO("wb_top", wch_id, s, "mmu_tlb_miss\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 14))
			DPU_DFX_INFO("wb_top", wch_id, s, "va_missmatch\n");
	}

	for (i = 0; i < 3; i++) {
		if (value & BIT(i + 17))
			DPU_DFX_INFO("wb_top", wch_id, s, "mmu_resp_err\n");
	}

	if (value & BIT(20))
		DPU_DFX_INFO("wb_top", wch_id, s, "wdma_resp_err0\n");


	if (value & BIT(21))
		DPU_DFX_INFO("wb_top", wch_id, s, "wdma_resp_err1\n");

	if (value & BIT(22))
		DPU_DFX_INFO("wb_top", wch_id, s, "dd-dbg-in_pnum_err\n");
}

void dpu_hw_wb_top_crc_enable(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT,
		DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_VAL, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT,
		DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_VAL, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_WDMA_TOP_WB_CRC_ENABLE,
		DPU_WDMA_TOP_WB_CRC_ENABLE_VAL, DIRECT_WRITE);
}

void dpu_hw_wb_top_crc_get(struct dpu_hw_blk *hw, struct dpu_wb_crc *out)
{
	if (out->wb_sel == 0) {
		out->val1 =
			DPU_REG_READ(hw, DPU_WDMA_TOP_WB0_CRC_VALUE01);
		out->val2 =
			DPU_REG_READ(hw, DPU_WDMA_TOP_WB0_CRC_VALUE23);
	} else if (out->wb_sel == 1) {
		out->val1 =
			DPU_REG_READ(hw, DPU_WDMA_TOP_WB1_CRC_VALUE01);
		out->val2 =
			DPU_REG_READ(hw, DPU_WDMA_TOP_WB1_CRC_VALUE23);
	}
}
