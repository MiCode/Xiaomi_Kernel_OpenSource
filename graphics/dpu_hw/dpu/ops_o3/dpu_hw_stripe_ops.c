// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_hw_stripe_ops.h"
#include "dpu_hw_mixer_ops.h"
#include "dpu_rdma_path.h"
#include "dpu_scl_2d.h"
#include "dpu_composer_x.h"
#include "dpu_wdma_wb_path.h"
#include "dpu_wb_pipe.h"
#include "dpu_scaler_8x6tap.h"
#include "dpu_scaler_8x8tap.h"
#include "dpu_de.h"


#define GET_LAYER_REG_ADDR(base, index)    ((base) + (index) * 0x50)
/* calculate the increase offset between each layer register */
#define INCREASE_OFFSET (DPU_COMPOSER_X_LYR1_X_START_END - DPU_COMPOSER_X_LYR0_X_START_END)
/* the shift and length of each layer are equal */
#define LAYER_AREA_LEFT_OFFSET(layer_zorder)                                       \
		(DPU_COMPOSER_X_LYR0_X_START_END + (layer_zorder * INCREASE_OFFSET))
/* the shift and length of each layer are equal */
#define LAYER_AREA_TOP_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_Y_START_END + (layer_zorder * INCREASE_OFFSET))
/* the shift and length of each layer are equal */
#define LAYER_BLEND_OFFSET(layer_zorder)                                   \
		(DPU_COMPOSER_X_LYR0_BLEND + (layer_zorder * INCREASE_OFFSET))
#define LAYER_EN_OFFSET(layer_zorder)                                              \
		(DPU_COMPOSER_X_LYR0_CTRL + (layer_zorder * INCREASE_OFFSET))

#define LEFT_LAYER    0
#define RIGHT_LAYER    1
#define PIPE_OFFSET 0x5000
#define PATH_OFFSET 0x4000

static void __conf_rdma_stripe_crop_area(struct dpu_hw_blk *hw, int64_t node_id,
		struct rdma_layer_stripe_cfg *layer_cfg, uint8_t reg_index)
{
	dpu_rdma_path_l_bbox_xpos_t xpos_reg;
	dpu_rdma_path_l_bbox_ypos_t ypos_reg;
	xpos_reg.val = 0;
	ypos_reg.val = 0;
	uint32_t offset = 0;

	if (!hw || !layer_cfg) {
		DPU_ERROR("input dpu_hw_blk or rdma_layer_stripe_cfg was invalid parameter\n");
		return;
	}

	offset = GET_LAYER_REG_ADDR(DPU_RDMA_PATH_L_BBOX_XPOS, reg_index);
	xpos_reg.reg.left_bbox_start_x = layer_cfg->crop_area.x1;
	xpos_reg.reg.left_bbox_end_x = layer_cfg->crop_area.x2;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset, xpos_reg.val);

	offset = GET_LAYER_REG_ADDR(DPU_RDMA_PATH_L_BBOX_YPOS, reg_index);
	ypos_reg.reg.left_bbox_start_y = layer_cfg->crop_area.y1;
	ypos_reg.reg.left_bbox_end_y = layer_cfg->crop_area.y2;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset, ypos_reg.val);
}

static void __conf_rdma_stripe_exclusive_roi_area(struct dpu_hw_blk *hw,
		int64_t node_id, struct rdma_layer_stripe_cfg *layer_cfg, enum rdma_extender_mode mode)
{
	dpu_rdma_path_lroi0_x_cfg_t roi_x_reg;
	dpu_rdma_path_lroi0_y_cfg_t roi_y_reg;
	dpu_rdma_path_rroi1_x_cfg_t roi1_x_reg;
	dpu_rdma_path_rroi1_y_cfg_t roi1_y_reg;
	dpu_rdma_path_l_ena_cfg_t l_ena_cfg;
	uint32_t offset = 0;
	roi_x_reg.val = 0;
	roi_y_reg.val = 0;
	roi1_x_reg.val = 0;
	roi1_y_reg.val = 0;
	l_ena_cfg.val = 0;

	if (!hw || !layer_cfg) {
		DPU_ERROR("input dpu_hw_blk or rdma_layer_stripe_cfg was invalid parameter\n");
		return;
	}

	l_ena_cfg.reg.left_ext_roi0_ena = layer_cfg->roi0_en;
	l_ena_cfg.reg.left_ext_roi1_ena = layer_cfg->roi1_en;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset, l_ena_cfg.val);

	if (layer_cfg->roi0_en) {
		roi_x_reg.reg.left_ext_roi0_start_x = layer_cfg->roi0_area.x1;
		roi_x_reg.reg.left_ext_roi0_end_x = layer_cfg->roi0_area.x2;
		roi_y_reg.reg.left_ext_roi0_start_y = layer_cfg->roi0_area.y1;
		roi_y_reg.reg.left_ext_roi0_end_y = layer_cfg->roi0_area.y2;
		offset = (mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI0_X_CFG : DPU_RDMA_PATH_LROI0_X_CFG;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset, roi_x_reg.val);
		offset = (mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI0_Y_CFG : DPU_RDMA_PATH_LROI0_Y_CFG;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset, roi_y_reg.val);
	}

	if (layer_cfg->roi1_en) {
		roi1_x_reg.reg.right_ext_roi1_start_x = layer_cfg->roi1_area.x1;
		roi1_x_reg.reg.right_ext_roi1_end_x = layer_cfg->roi1_area.x2;
		roi1_y_reg.reg.right_ext_roi1_start_y = layer_cfg->roi1_area.y1;
		roi1_y_reg.reg.right_ext_roi1_end_y = layer_cfg->roi1_area.y2;
		offset = (mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI1_X_CFG : DPU_RDMA_PATH_LROI1_X_CFG;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset, roi1_x_reg.val);
		offset = (mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI1_Y_CFG : DPU_RDMA_PATH_LROI1_Y_CFG;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset, roi1_y_reg.val);
	}
}

void dpu_hw_stripe_pre_de_set(struct dpu_hw_blk *hw,
		int64_t node_id, struct dpu_stripe_param *hw_cfg)
{
	struct dpu_1d_scaler_8x8_cfg scaler8x8;
	struct dpu_2d_scaler_cfg_v1 scaler;
	dpu_de_de_img_size_t de_img_size;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	de_img_size.val = 0;
	if (hw_cfg->scaler_mode == PRE_SCALER_MODE_1D8x8) {
		scaler8x8 = hw_cfg->scaler1d8x8;
		de_img_size.reg.img_height = scaler8x8.output_height;
		de_img_size.reg.img_width = scaler8x8.output_width;
	} else if (hw_cfg->scaler_mode == PRE_SCALER_MODE_2DV1) {
		scaler = hw_cfg->scaler2d_v1;
		de_img_size.reg.img_height = scaler.in_height;
		de_img_size.reg.img_width = scaler.in_width;
	} else {
		de_img_size.reg.img_height = hw_cfg->de_input_height;
		de_img_size.reg.img_width = hw_cfg->de_input_width;
	}

	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_DE_DE_IMG_SIZE, de_img_size.val);
}

void dpu_hw_stripe_rdma_layer_config(struct dpu_hw_blk *hw, int64_t node_id,
		struct rdma_layer_stripe_cfg *layer_cfg, enum rdma_extender_mode mode)
{
	uint8_t index;

	if (!hw || !layer_cfg) {
		DPU_ERROR("input dpu_hw_blk or rdma_layer_stripe_cfg was invalid parameter\n");
		return;
	}

	index = (mode == EXTENDER_MODE_RIGHT) ?
		RIGHT_LAYER : LEFT_LAYER;
	__conf_rdma_stripe_crop_area(hw, node_id, layer_cfg, index);

	if(layer_cfg->roi0_en)
		__conf_rdma_stripe_exclusive_roi_area(hw, node_id, layer_cfg, mode);
}

void dpu_hw_stripe_pre_scaler_set(struct dpu_hw_blk *hw,
		int64_t node_id, struct dpu_stripe_param *hw_cfg)
{
	dpu_scl_2d_stripe_init_phase_t stripe_init_phase_reg;
	dpu_scl_2d_step_phase_t step_phase_reg;
	dpu_scl_2d_out_image_t out_image_reg;
	dpu_scl_2d_in_image_t in_image_reg;
	struct dpu_2d_scaler_cfg_v1 scaler;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	scaler = hw_cfg->scaler2d_v1;
	in_image_reg.val = 0;
	in_image_reg.reg.in_height = scaler.in_height;
	in_image_reg.reg.in_width = scaler.in_width;

	DPU_DEBUG("scaler->input_width:%d, scaler->input_height:%d\n",
			scaler.in_width, scaler.in_height);
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCL_2D_IN_IMAGE, in_image_reg.val);

	out_image_reg.val = 0;
	out_image_reg.reg.out_height = scaler.out_height;
	out_image_reg.reg.out_width = scaler.out_width;
	DPU_DEBUG("scaler.out_width:%d, scaler.out_height:%d\n",
		scaler.out_width, scaler.out_height);
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCL_2D_OUT_IMAGE, out_image_reg.val);

	step_phase_reg.val = 0;
	step_phase_reg.reg.step_wid = scaler.step_phase_width;
	step_phase_reg.reg.step_hei = scaler.step_phase_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCL_2D_STEP_PHASE, step_phase_reg.val);

	stripe_init_phase_reg.val = 0;
	stripe_init_phase_reg.reg.stripe_init_phase = scaler.stripe_init_phase;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCL_2D_STRIPE_INIT_PHASE, stripe_init_phase_reg.val);
}

void dpu_hw_stripe_pre_1d_scaler_set(struct dpu_hw_blk *hw,
		int64_t node_id, struct dpu_stripe_param *scaler)
{
	dpu_scaler_8x8tap_scl_v_delta_phase_t scl_v_delta_phase;
	dpu_scaler_8x8tap_scl_h_delta_phase_t scl_h_delta_phase;
	dpu_scaler_8x8tap_scl_v_init_phase1_t scl_v_init_phase1;
	dpu_scaler_8x8tap_scl_v_init_phase32_t scl_v_init_phase32;
	dpu_scaler_8x8tap_scl_h_init_phase1_t scl_h_init_phase1;
	dpu_scaler_8x8tap_scl_h_init_phase32_t scl_h_init_phase32;
	dpu_scaler_8x8tap_scl_outputsize_t scl_outputsize;
	dpu_scaler_8x8tap_scl_inputsize_t scl_inputsize;
	struct dpu_1d_scaler_8x8_cfg scaler8x8;

	if (!hw || !scaler) {
		DPU_ERROR("input dpu_hw_blk or dpu_1d_scaler_cfg was invalid parameter\n");
		return;
	}

	scaler8x8 = scaler->scaler1d8x8;

	DPU_DEBUG("scaler->input_width:%d, scaler8x8->input_height:%d\n",
			scaler8x8.input_width, scaler8x8.input_height);
	DPU_DEBUG("scaler->output_width:%d, scaler8x8->output_height):%d\n",
			scaler8x8.output_width, scaler8x8.output_height);

	scl_inputsize.val = 0;
	scl_inputsize.reg.m_nscl_input_width = scaler8x8.input_width;
	scl_inputsize.reg.m_nscl_input_height = scaler8x8.input_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_INPUTSIZE, scl_inputsize.val);

	scl_outputsize.val = 0;
	scl_outputsize.reg.m_nscl_output_width = scaler8x8.output_width;
	scl_outputsize.reg.m_nscl_output_height = scaler8x8.output_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE, scl_outputsize.val);

	// m_nscl_hor_init_phase_h1b match hor_init_phase_h1b low_bit in O3
	scl_h_init_phase32.val = 0;
	scl_h_init_phase32.reg.m_nscl_hor_init_phase_h1b = scaler8x8.hor_init_phase_h1b & 0x00000001;
	// DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32 match hor_init_phase_h1b in O3
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32,
			scl_h_init_phase32.val);

	scl_h_init_phase1.val = 0;
	scl_h_init_phase1.reg.m_nscl_hor_init_phase_l32b = scaler8x8.hor_init_phase_l32b;
	// DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE1 match hor_init_phase_l32b in O3
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE1,
			scl_h_init_phase1.val);

	// m_nscl_ver_init_phase_h1b match ver_init_phase_h1b low_bit in O3
	scl_v_init_phase32.val = 0;
	scl_v_init_phase32.reg.m_nscl_ver_init_phase_h1b = scaler8x8.ver_init_phase_h1b & 0x00000001;
	// DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32 match ver_init_phase_h1b in O3
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32,
			scl_v_init_phase32.val);

	scl_v_init_phase1.val = 0;
	scl_v_init_phase1.reg.m_nscl_ver_init_phase_l32b = scaler8x8.ver_init_phase_l32b;
	// DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE1 match ver_init_phase_l32b in O3
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE1,
			scl_v_init_phase1.val);

	scl_h_delta_phase.val = 0;
	scl_h_delta_phase.reg.m_nscl_hor_delta_phase = scaler8x8.hor_delta_phase;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_H_DELTA_PHASE,
			scl_h_delta_phase.val);


	scl_v_delta_phase.val = 0;
	scl_v_delta_phase.reg.m_nscl_ver_delta_phase = scaler8x8.ver_delta_phase;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X8TAP_SCL_V_DELTA_PHASE,
			scl_v_delta_phase.val);
}

void dpu_hw_stripe_mixer_wb_input_config(struct dpu_hw_blk *hw, int64_t node_id,
		uint16_t w, uint16_t h)
{
	dpu_composer_x_cmps_size_t dst_w_h_reg;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dst_w_h_reg.reg.dst_w = w;
	dst_w_h_reg.reg.dst_h = h;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_COMPOSER_X_CMPS_SIZE, dst_w_h_reg.val);
}

static void __dpu_hw_stripe_mixer_dma_layer_config(struct dpu_hw_blk *hw, int64_t node_id,
		struct dpu_rect_v2 *area_cfg, uint32_t zorder)
{
	dpu_composer_x_lyr0_x_start_end_t area_x_reg;
	dpu_composer_x_lyr0_y_start_end_t area_y_reg;
	area_x_reg.val = 0;
	area_y_reg.val = 0;

	if (!hw || !area_cfg) {
		DPU_ERROR("input dpu_hw_blk or dpu_rect_v2 was invalid parameter\n");
		return;
	}

	area_x_reg.reg.layer00_area_left = area_cfg->x;
	area_x_reg.reg.layer00_area_right = (area_cfg->w != 0) ? (area_cfg->x + area_cfg->w - 1) : area_cfg->x;
	area_y_reg.reg.layer00_area_top = area_cfg->y;
	area_y_reg.reg.layer00_area_bottom = (area_cfg->h != 0) ? (area_cfg->y + area_cfg->h - 1) : area_cfg->y;

	DPU_STRIPE_REG_WRITE(hw, node_id, LAYER_AREA_LEFT_OFFSET(zorder), area_x_reg.val);
	DPU_STRIPE_REG_WRITE(hw, node_id, LAYER_AREA_TOP_OFFSET(zorder), area_y_reg.val);
}

void dpu_hw_stripe_mixer_rch_layer_config(struct dpu_hw_blk *hw, int64_t node_id,
		struct mixer_blend_cfg *blend_cfg, struct dpu_rect_v2 *area_cfg,
		uint32_t zorder, uint32_t dma_id)
{
	dpu_composer_x_lyr0_ctrl_t ctrl_reg;
	ctrl_reg.val = 0;

	if (!hw || !blend_cfg || !area_cfg) {
		DPU_ERROR("input has invalid parameter\n");
		return;
	}

	if (area_cfg->h == 0 || area_cfg->w == 0) {
		ctrl_reg.reg.layer00_en = false;
		DPU_STRIPE_REG_WRITE(hw, node_id, LAYER_EN_OFFSET(zorder), ctrl_reg.val);
		return;
	} else {
		/* enable the use of layer */
		ctrl_reg.reg.layer00_en = true;
		ctrl_reg.reg.layer00_solid_en = false;
		ctrl_reg.reg.layer00_dma_id = dma_id;
		DPU_STRIPE_REG_WRITE(hw, node_id, LAYER_EN_OFFSET(zorder), ctrl_reg.val);
	}
	__dpu_hw_stripe_mixer_dma_layer_config(hw, node_id, area_cfg, zorder);
}

static void __conf_stripe_wb_top(struct dpu_hw_blk *hw, int64_t node_id,
		struct wb_stripe_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_mode_ctrl_t wb_mode_ctrl_reg;
	wb_mode_ctrl_reg.val = 0;
	uint32_t offset = 0;

	if (!hw || !cfg) {
		DPU_ERROR("input dpu_hw_blk or wb_stripe_frame_cfg was invalid parameter\n");
		return;
	}

	offset = PIPE_OFFSET;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_SCALER_8X6TAP_SCL_EN, cfg->scl_en);
	offset = PATH_OFFSET;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_DITHER_EN, cfg->dither_en);
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP0_EN, cfg->crop0_en);
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP1_EN, cfg->crop1_en);
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP2_EN, cfg->crop2_en);

	wb_mode_ctrl_reg.reg.wb_offline_en = cfg->is_offline_mode;
	wb_mode_ctrl_reg.reg.wb_rot_mode = cfg->frame_rot_mode;
	wb_mode_ctrl_reg.reg.wb_flip_mode = cfg->frame_flip_mode;
	wb_mode_ctrl_reg.reg.wb_out_format = cfg->output_format;
	wb_mode_ctrl_reg.reg.wb_wdma_fbc_en = cfg->is_afbc;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_WDMA_WB_PATH_WB_MODE_CTRL, wb_mode_ctrl_reg.val);
}

static void __dpu_stripe_hw_wb_input_setup(struct dpu_hw_blk *hw, int64_t node_id,
		struct wb_stripe_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_in_size_t wb_in_size_reg;
	wb_in_size_reg.val = 0;
	uint32_t offset = 0;

	if (!hw || !cfg) {
		DPU_ERROR("input dpu_hw_blk or wb_stripe_frame_cfg was invalid parameter\n");
		return;
	}

	__conf_stripe_wb_top(hw, node_id, cfg);
	offset = PATH_OFFSET;
	wb_in_size_reg.reg.wb_in_width = cfg->input_width;
	wb_in_size_reg.reg.wb_in_height = cfg->input_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_IN_SIZE, wb_in_size_reg.val);
}

static void __conf_stripe_wb_output_subframe_area(struct dpu_hw_blk *hw, int64_t node_id,
		struct wb_stripe_frame_cfg *cfg)
{
	dpu_wdma_wb_path_wb_out_subframe_size_t wb_out_subframe_size_reg;
	dpu_wdma_wb_path_wb_out_subframe_cord_t wb_out_subframe_cord_reg;
	wb_out_subframe_size_reg.val = 0;
	wb_out_subframe_cord_reg.val = 0;

	if (!hw || !cfg) {
		DPU_ERROR("input dpu_hw_blk or wb_stripe_frame_cfg was invalid parameter\n");
		return;
	}

	wb_out_subframe_cord_reg.reg.wb_out_subframe_ltopx = cfg->output_subframe_rect.x;
	wb_out_subframe_cord_reg.reg.wb_out_subframe_ltopy = cfg->output_subframe_rect.y;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_WDMA_WB_PATH_WB_OUT_SUBFRAME_CORD, wb_out_subframe_cord_reg.val);
	wb_out_subframe_size_reg.reg.wb_out_subframe_width = cfg->output_subframe_rect.w;
	wb_out_subframe_size_reg.reg.wb_out_subframe_height = cfg->output_subframe_rect.h;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_WDMA_WB_PATH_WB_OUT_SUBFRAME_SIZE, wb_out_subframe_size_reg.val);
}

static void __conf_stripe_wb_crop_area(struct dpu_hw_blk *hw, int64_t node_id,
		struct wb_stripe_frame_cfg *cfg)
{
	dpu_wb_pipe_wb_crop0_ltop_t wb_crop0_ltop_reg;
	dpu_wb_pipe_wb_crop0_rbot_t wb_crop0_rbot_reg;
	dpu_wb_pipe_wb_crop1_ltop_t wb_crop1_ltop_reg;
	dpu_wb_pipe_wb_crop1_rbot_t wb_crop1_rbot_reg;
	dpu_wb_pipe_wb_crop2_ltop_t wb_crop2_ltop_reg;
	dpu_wb_pipe_wb_crop2_rbot_t wb_crop2_rbot_reg;
	wb_crop0_ltop_reg.val = 0;
	wb_crop0_rbot_reg.val = 0;
	wb_crop1_ltop_reg.val = 0;
	wb_crop1_rbot_reg.val = 0;
	wb_crop2_ltop_reg.val = 0;
	wb_crop2_rbot_reg.val = 0;
	uint32_t offset = 0;
	offset = PATH_OFFSET;

	if (!hw || !cfg) {
		DPU_ERROR("input dpu_hw_blk or wb_stripe_frame_cfg was invalid parameter\n");
		return;
	}

	if (cfg->crop0_en) {
		wb_crop0_ltop_reg.reg.wb_crop0_ltopx = cfg->crop0_area.x1;
		wb_crop0_ltop_reg.reg.wb_crop0_ltopy = cfg->crop0_area.y1;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP0_LTOP, wb_crop0_ltop_reg.val);

		wb_crop0_rbot_reg.reg.wb_crop0_rbotx = cfg->crop0_area.x2;
		wb_crop0_rbot_reg.reg.wb_crop0_rboty = cfg->crop0_area.y2;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP0_RBOT, wb_crop0_rbot_reg.val);
	}

	if (cfg->crop1_en) {
		wb_crop1_ltop_reg.reg.wb_crop1_ltopx = cfg->crop1_area.x1;
		wb_crop1_ltop_reg.reg.wb_crop1_ltopy = cfg->crop1_area.y1;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP1_LTOP, wb_crop1_ltop_reg.val);

		wb_crop1_rbot_reg.reg.wb_crop1_rbotx = cfg->crop1_area.x2;
		wb_crop1_rbot_reg.reg.wb_crop1_rboty = cfg->crop1_area.y2;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP1_RBOT, wb_crop1_rbot_reg.val);
	}

	if (cfg->crop2_en) {
		wb_crop2_ltop_reg.reg.wb_crop2_ltopx = cfg->crop2_area.x1;
		wb_crop2_ltop_reg.reg.wb_crop2_ltopy = cfg->crop2_area.y1;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP2_LTOP, wb_crop2_ltop_reg.val);

		wb_crop2_rbot_reg.reg.wb_crop2_rbotx = cfg->crop2_area.x2;
		wb_crop2_rbot_reg.reg.wb_crop2_rboty = cfg->crop2_area.y2;
		DPU_STRIPE_REG_WRITE(hw, node_id, offset + DPU_WB_PIPE_WB_CROP2_RBOT, wb_crop2_rbot_reg.val);
	}
}

static void __dpu_stripe_hw_wb_output_setup(struct dpu_hw_blk *hw, int64_t node_id,
		struct wb_stripe_frame_cfg *cfg)
{
	__conf_stripe_wb_output_subframe_area(hw, node_id, cfg);
	__conf_stripe_wb_crop_area(hw, node_id, cfg);
}

void dpu_stripe_hw_wb_cfg_setup(struct dpu_hw_blk *hw, int64_t node_id, struct wb_stripe_frame_cfg *cfg)
{
	if (!hw || !cfg) {
		DPU_ERROR("input dpu_hw_blk or wb_frame_cfg was invalid parameter\n");
		return;
	}

	__dpu_stripe_hw_wb_input_setup(hw, node_id, cfg);
	__dpu_stripe_hw_wb_output_setup(hw, node_id, cfg);
}

void dpu_hw_stripe_wb_scaler_set(struct dpu_hw_blk *hw, int64_t node_id,
		struct dpu_1d_scaler_cfg *scaler)
{
	dpu_scaler_8x6tap_scl_inputsize_t scl_inputsize_reg;
	dpu_scaler_8x6tap_scl_outputsize_t  scl_outputsize_reg;
	dpu_scaler_8x6tap_scl_v_init_phase1_t scl_v_init_phase1_reg;
	dpu_scaler_8x6tap_scl_v_init_phase32_t scl_v_init_phase32_reg;
	dpu_scaler_8x6tap_scl_h_init_phase1_t scl_h_init_phase1_reg;
	dpu_scaler_8x6tap_scl_h_init_phase32_t scl_h_init_phase32_reg;
	dpu_scaler_8x6tap_scl_h_delta_phase_t scl_h_delta_phase_reg;
	dpu_scaler_8x6tap_scl_v_delta_phase_t scl_v_delta_phase_reg;

	scl_inputsize_reg.val = 0;
	scl_outputsize_reg.val = 0;
	scl_v_init_phase1_reg.val = 0;
	scl_h_delta_phase_reg.val = 0;
	scl_v_delta_phase_reg.val = 0;
	scl_h_init_phase1_reg.val = 0;
	scl_v_init_phase32_reg.val = 0;
	scl_h_init_phase32_reg.val = 0;

	if (!hw || !scaler) {
		DPU_ERROR("input dpu_hw_blk or dpu_1d_scaler_cfg was invalid parameter\n");
		return;
	}
	scl_inputsize_reg.reg.m_nscl_input_width = scaler->input_width;
	scl_inputsize_reg.reg.m_nscl_input_height = scaler->input_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_INPUTSIZE, scl_inputsize_reg.val);

	scl_outputsize_reg.reg.m_nscl_output_width = scaler->output_width;
	scl_outputsize_reg.reg.m_nscl_output_height = scaler->output_height;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_OUTPUTSIZE, scl_outputsize_reg.val);

	// DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE32 match hor_init_phase_h1b in O3
	scl_h_init_phase32_reg.reg.m_nscl_hor_init_phase_h1b = scaler->hor_init_phase_h1b & 0x00000001;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE32,
			scl_h_init_phase32_reg.val);

	// DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE1 match hor_init_phase_l32b in O3
	scl_h_init_phase1_reg.reg.m_nscl_hor_init_phase_l32b = scaler->hor_init_phase_l32b;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE1, scl_h_init_phase1_reg.val);

	//DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE32 match ver_init_phase_h1b in O3
	scl_v_init_phase32_reg.reg.m_nscl_ver_init_phase_h1b = scaler->ver_init_phase_h1b & 0x00000001;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE32,
			scl_v_init_phase32_reg.val);

	// DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE1 match ver_init_phase_l32b in O3
	scl_v_init_phase1_reg.reg.m_nscl_ver_init_phase_l32b = scaler->ver_init_phase_l32b;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE1, scl_v_init_phase1_reg.val);

	scl_h_delta_phase_reg.reg.m_nscl_hor_delta_phase = scaler->hor_delta_phase;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_H_DELTA_PHASE, scl_h_delta_phase_reg.val);

	scl_v_delta_phase_reg.reg.m_nscl_ver_delta_phase = scaler->ver_delta_phase;
	DPU_STRIPE_REG_WRITE(hw, node_id, DPU_SCALER_8X6TAP_SCL_V_DELTA_PHASE, scl_v_delta_phase_reg.val);
}