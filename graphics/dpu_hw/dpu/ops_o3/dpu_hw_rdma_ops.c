// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024-2025 XRing Technologies Co., Ltd.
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

#include "dpu_hw_rdma_ops.h"
#include "dpu_rdma_path.h"
#include "dpu_rdma_top.h"
#include "dpu_v_pre_pipe_top.h"
#include "dpu_platform_reg_info.h"

#define GET_CONTIG_REG_ADDR(base, index)    ((base) + (index) * 0x04)
#define GET_LAYER_REG_ADDR(base, index)    ((base) + (index) * 0x50)

#define ADDR_LOW_BIT_SIZE    32
#define RDMA_LAYER_OFFSET_REG_NUM    2
#define NEXT_ONE_REG    1

#define CMDLIST_RESET_RESERVE_CFG        0x3c

#define ROI_REG_STRIDE    2
#define SIGNLE_LAYER_ROI_ENA_LENGTH    2
#define NEXT_ONE_REG    1
#define BIT_ENABLE      1
#define BIT_DISABLE     0
#define LEFT_LAYER      0
#define RIGHT_LAYER     1

#define DUMP_REG_BUF_SIZE 23
#define RDMA_BURST_LEN    31
#define RDMA_OUTSTANDING_NUM    31
#define RDMA_REQ_CONTI_NUM      1
#define NEED_DELAY_FRAME_NUM 1

#define RDMA_INT_MASK_ENABLE_VALUE (~0x80C0EA)

// temp to config y2r to support yuv format
#define V_PREPIPE_Y2R_REG_EN_OFFSET    (0x1C000 + DPU_V_PRE_PIPE_TOP_Y2R_EN)

const char* format_names[R_FORMAT_MAX] = {
	"ARGB2101010", "ABGR2101010", "RGBA1010102", "BGRA1010102", "ARGB8888", "ABGR8888", "RGBA8888", "BGRA8888",
	"XRGB8888", "XBGR8888", "RGBX8888", "BGRX8888", "RGB888", "BGR888", "RGBA5551", "BGRA5551",
	"ABGR1555", "ARGB1555", "RGBX5551", "BGRX5551", "XBGR1555", "XRGB1555", "RGB565", "BGR565",
	"ARGB16161616", "ABGR16161616", "BGRA16161616", "RGBA16161616", "null", "null", "null", "null",
	"XYUV_444_8", "XYUV_444_10", "VYUY_422_8", "YVYU_444_8", "null", "YUV420_P2_8", "YUV420_P3_8",
	"null", "YUV420_P2_10", "YUV420_P3_10",
};

static const char *dpu_hw_rdma_get_format_name(uint32_t format_index)
{
	if (format_index > (R_FORMAT_MAX - 1)) {
		DPU_ERROR("invalid format 0x%x", format_index);
		return "unknown";
	} else {
		return format_names[format_index];
	}
}

void dpu_hw_rdma_channel_default_refine(struct rch_channel_param *channel_param)
{
	if (!channel_param) {
		DPU_ERROR("input dpu_hw_blk was invalid parameter\n");
		return;
	}

	/* rdma path channel reg value default value init */
	channel_param->sram_part_size = 0x0;
	channel_param->drm_enable = false;
}

static void __config_rdma_base_mode(struct dpu_hw_blk *hw,
		struct rdma_pipe_cfg *pipe_cfg)
{
	dpu_rdma_path_frm_cfg_t pipe_reg;

	pipe_reg.val = 0;
	pipe_reg.reg.axi_port_sel = pipe_cfg->axi_port;
	pipe_reg.reg.layer_cmpsr_id = pipe_cfg->mixer_id;

	if (pipe_cfg->is_offline) {
		pipe_reg.reg.is_offline =  BIT_ENABLE;
		pipe_reg.reg.is_offline_wb0 = (pipe_cfg->offline_wb_id == WB0);
	}

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_FRM_CFG, pipe_reg.val, CMDLIST_WRITE);
}

static void __config_rdma_layer_format(struct dpu_hw_blk *hw, struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_pixle_cfg_t pixel_reg;
	dpu_v_pre_pipe_top_y2r_en_t y2r_en_reg;

	y2r_en_reg.val = 0;

	pixel_reg.val = 0;

	pixel_reg.reg.pixel_format = layer->pixel_format;
	if (layer->is_yuv) {
		pixel_reg.reg.uv_swap = layer->is_uv_swap ? BIT_ENABLE : BIT_DISABLE;
		pixel_reg.reg.is_narrow_yuv = layer->is_narrow_yuv ? BIT_ENABLE : BIT_DISABLE;
		y2r_en_reg.reg.y2r_en = BIT_ENABLE;
	}

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_PIXLE_CFG, pixel_reg.val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, V_PREPIPE_Y2R_REG_EN_OFFSET, y2r_en_reg.val, CMDLIST_WRITE);
}

static void __config_rdma_afbc_mode(struct dpu_hw_blk *hw, struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_layer_mode_t layer_mode;
	dpu_rdma_path_fbc_cfg_t fbc_cfg;
	dpu_rdma_path_ohdr_pxl_t hdr_0_pxl;

	layer_mode.val = 0;
	fbc_cfg.val = 0;
	hdr_0_pxl.val = 0;

	if (layer->is_afbc) {
		fbc_cfg.reg.fbc_split_mode = layer->is_fbc_split_mode ?
				BIT_ENABLE : BIT_DISABLE;
		fbc_cfg.reg.fbc_yuv_transform = layer->is_fbc_yuv_transform ?
				BIT_ENABLE : BIT_DISABLE;
		fbc_cfg.reg.fbc_sb_layout = layer->is_fbc_32x8 ?
				BIT_ENABLE : BIT_DISABLE;
		fbc_cfg.reg.fbc_tile_type = layer->is_fbc_tile_mode ?
				BIT_ENABLE : BIT_DISABLE;

		layer_mode.reg.layer_mode = BIT_ENABLE;

		// 0 hdr_enable
		fbc_cfg.reg.afbc_ohdr_enable = BIT_ENABLE;
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_OHDR_PXL, hdr_0_pxl.val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_FBC_CFG, fbc_cfg.val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_RDMA_PATH_LAYER_MODE, layer_mode.val, CMDLIST_WRITE);
}

void dpu_hw_rdma_channel_config(struct dpu_hw_blk *hw,
		struct rch_channel_param *channel_param,
		struct rdma_layer_cfg *layer_cfg,
		struct rdma_pipe_cfg *pipe_cfg)
{
	if (!hw) {
		DPU_ERROR("input dpu_hw_blk was invalid parameter\n");
		return;
	} else if (!pipe_cfg || !layer_cfg) {
		DPU_ERROR("input rdma_cfg was invalid parameter\n");
		return;
	}
	__config_rdma_base_mode(hw, pipe_cfg);

	__config_rdma_layer_format(hw, layer_cfg);

	__config_rdma_afbc_mode(hw, layer_cfg);
}

static void __conf_rdma_layer_process(struct dpu_hw_blk *hw,
		struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_r_ena_cfg_t ena_reg;
	uint32_t offset;

	ena_reg.val = 0;
	ena_reg.val = 0;

	ena_reg.reg.right_rot_mode = layer->layer_rot_mode;
	ena_reg.reg.right_flip_mode = layer->layer_flip_mode;
	ena_reg.reg.right_ext_roi0_ena = layer->roi0_en ? BIT_ENABLE : BIT_DISABLE;
	ena_reg.reg.right_ext_roi1_ena = layer->roi1_en ? BIT_ENABLE : BIT_DISABLE;
	ena_reg.reg.is_two_layers = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
			BIT_ENABLE : BIT_DISABLE;
	offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
			DPU_RDMA_PATH_R_ENA_CFG : DPU_RDMA_PATH_L_ENA_CFG;

	DPU_REG_WRITE(hw, offset, ena_reg.val, CMDLIST_WRITE);
}

static void __conf_rdma_layer_roi_area(struct dpu_hw_blk *hw, struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_lroi0_x_cfg_t roi_x_reg;
	dpu_rdma_path_lroi0_y_cfg_t roi_y_reg;
	uint32_t offset = 0;

	roi_x_reg.val = 0;
	roi_y_reg.val = 0;

	if (layer->roi0_en) {
		roi_x_reg.reg.left_ext_roi0_start_x = layer->roi0_area.x1;
		roi_x_reg.reg.left_ext_roi0_end_x = layer->roi0_area.x2;
		roi_y_reg.reg.left_ext_roi0_start_y = layer->roi0_area.y1;
		roi_y_reg.reg.left_ext_roi0_end_y = layer->roi0_area.y2;

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI0_X_CFG : DPU_RDMA_PATH_LROI0_X_CFG;
		DPU_REG_WRITE(hw, offset, roi_x_reg.val, CMDLIST_WRITE);

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI0_Y_CFG : DPU_RDMA_PATH_LROI0_Y_CFG;
		DPU_REG_WRITE(hw, offset, roi_y_reg.val, CMDLIST_WRITE);
	}

	if (layer->roi1_en) {
		roi_x_reg.reg.left_ext_roi0_start_x = layer->roi1_area.x1;
		roi_x_reg.reg.left_ext_roi0_end_x = layer->roi1_area.x2;
		roi_y_reg.reg.left_ext_roi0_start_y = layer->roi1_area.y1;
		roi_y_reg.reg.left_ext_roi0_end_y = layer->roi1_area.y2;

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI1_X_CFG : DPU_RDMA_PATH_LROI1_X_CFG;
		DPU_REG_WRITE(hw, offset, roi_x_reg.val, CMDLIST_WRITE);

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RROI1_Y_CFG : DPU_RDMA_PATH_LROI1_Y_CFG;
		DPU_REG_WRITE(hw, offset, roi_y_reg.val, CMDLIST_WRITE);
	}
}

static void __conf_rdma_layer_crop_area(struct dpu_hw_blk *hw,
		struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_lcmpsr_y_offset_t y_offset_reg;
	dpu_rdma_path_l_bbox_xpos_t xpos_reg;
	dpu_rdma_path_l_bbox_ypos_t ypos_reg;

	y_offset_reg.val = 0;
	xpos_reg.val = 0;
	ypos_reg.val = 0;

	y_offset_reg.reg.left_cmpsr_y_offset = layer->layer_mixer_y_offset;

	xpos_reg.reg.left_bbox_start_x = layer->crop_area.x1;
	xpos_reg.reg.left_bbox_end_x = layer->crop_area.x2;
	ypos_reg.reg.left_bbox_start_y = layer->crop_area.y1;
	ypos_reg.reg.left_bbox_end_y = layer->crop_area.y2;

	if (layer->extender_mode == EXTENDER_MODE_RIGHT) {
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_RCMPSR_Y_OFFSET, y_offset_reg.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_R_BBOX_XPOS, xpos_reg.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_R_BBOX_YPOS, ypos_reg.val, CMDLIST_WRITE);
	} else {
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_LCMPSR_Y_OFFSET, y_offset_reg.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_L_BBOX_XPOS, xpos_reg.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_L_BBOX_YPOS, ypos_reg.val, CMDLIST_WRITE);
	}
}

static void __conf_rdma_base_addr(struct dpu_hw_blk *hw,
		struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_lbase_adr0_l_t base_addr_l;
	dpu_rdma_path_lbase_adr0_h_t base_addr_h;
	dpu_rdma_path_l_stride_t stride_reg;
	dpu_rdma_path_l_img_ratio_t img_ratio_reg;
	uint32_t offset;
	int i;

	for (i = 0; i < layer->plane_count; i++) {
		base_addr_h.val = 0;
		base_addr_l.reg.left_base_addr0_low = layer->layer_addrs[i];
		base_addr_h.reg.left_base_addr0_high = layer->layer_addrs[i] >> ADDR_LOW_BIT_SIZE;

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
			DPU_RDMA_PATH_RBASE_ADR0_L : DPU_RDMA_PATH_LBASE_ADR0_L;
		offset = GET_CONTIG_REG_ADDR(offset, i * RDMA_LAYER_OFFSET_REG_NUM);
		DPU_REG_WRITE(hw, offset, base_addr_l.val, CMDLIST_WRITE);

		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_RBASE_ADR0_H : DPU_RDMA_PATH_LBASE_ADR0_H;
		offset = GET_CONTIG_REG_ADDR(offset, i * RDMA_LAYER_OFFSET_REG_NUM);
		DPU_REG_WRITE(hw, offset, base_addr_h.val, CMDLIST_WRITE);
	}

	if (layer->is_afbc) {
		img_ratio_reg.val = 0;
		img_ratio_reg.reg.left_img_width = layer->img_size.w;
		img_ratio_reg.reg.left_img_height = layer->img_size.h;
		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_R_IMG_RATIO : DPU_RDMA_PATH_L_IMG_RATIO;
		DPU_REG_WRITE(hw, offset, img_ratio_reg.val, CMDLIST_WRITE);
	} else {
		stride_reg.val = 0;
		stride_reg.reg.left_rdma_stride0 = layer->layer_strides[STRIDE_Y_RGB];
		stride_reg.reg.left_rdma_stride1 = layer->layer_strides[STRIDE_UV];
		offset = (layer->extender_mode == EXTENDER_MODE_RIGHT) ?
				DPU_RDMA_PATH_R_STRIDE : DPU_RDMA_PATH_L_STRIDE;
		DPU_REG_WRITE(hw, offset, stride_reg.val, CMDLIST_WRITE);
	}
}

static void __conf_rdma_layer_sram_param(struct dpu_hw_blk *hw,
		struct rch_channel_param *channel_param,
		struct rdma_layer_cfg *layer)
{
	dpu_rdma_path_lbuf_mem_cfg_t total_lbuf_param;
	dpu_rdma_path_llbuf_cfg_t left_lbuf_size;
	dpu_rdma_path_rlbuf_cfg_t right_lbuf_size;
	dpu_rdma_path_lbuf_cfg0_t lbuf_ena;

	total_lbuf_param.val = 0;
	left_lbuf_size.val = 0;
	right_lbuf_size.val = 0;
	lbuf_ena.val = 0;

	lbuf_ena.reg.lbuf_rdma_en = BIT_ENABLE;
	left_lbuf_size.reg.left_lbuf_mem_size = layer->left_lbuf_size;
	right_lbuf_size.reg.right_lbuf_mem_size = layer->right_lbuf_size;

	total_lbuf_param.reg.lbuf_base_addr = layer->lbuf_base_addr;
	total_lbuf_param.reg.lbuf_mem_size = layer->left_lbuf_size + layer->right_lbuf_size;
	if (total_lbuf_param.reg.lbuf_mem_size < layer->lbuf_size) {
		total_lbuf_param.reg.lbuf_mem_size = layer->lbuf_size;
	}
	DPU_REG_WRITE(hw, DPU_RDMA_PATH_LBUF_CFG0, lbuf_ena.val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_RLBUF_CFG, right_lbuf_size.val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_RDMA_PATH_LLBUF_CFG, left_lbuf_size.val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_LBUF_MEM_CFG, total_lbuf_param.val, CMDLIST_WRITE);
}

static void __conf_rdma_qos(struct dpu_hw_blk *hw, struct rdma_qos_level rdma_qos)
{
	uint32_t value = 0;

	value = MERGE_MASK_BITS(value, rdma_qos.rdma_arqos_level0,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL0_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL0_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.rdma_arqos_level1,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL1_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL1_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.rdma_arqos_level2,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL2_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL2_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.rdma_arqos_level3,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL3_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL3_MASK);

	value = MERGE_MASK_BITS(value, rdma_qos.obuf_arqos_level0,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL0_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL0_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.obuf_arqos_level1,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL1_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL1_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.obuf_arqos_level2,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL2_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL2_MASK);
	value = MERGE_MASK_BITS(value, rdma_qos.obuf_arqos_level3,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL3_SHIFT,
			DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL3_MASK);

	DPU_REG_WRITE(hw, DPU_RDMA_PATH_QOS_LEVEL, value, CMDLIST_WRITE);
}

void dpu_hw_rdma_layer_config(struct dpu_hw_blk *hw,
		struct rch_channel_param *channel_param,
		struct rdma_layer_cfg *layer_cfg)
{
	if (!hw) {
		DPU_ERROR("input dpu_hw_blk was invalid parameter\n");
		return;
	} else if (!layer_cfg || !channel_param) {
		DPU_ERROR("input rdma_layer_cfg was invalid parameter\n");
		return;
	}

	//transform roi
	__conf_rdma_layer_process(hw, layer_cfg);

	__conf_rdma_layer_roi_area(hw, layer_cfg);

	__conf_rdma_layer_crop_area(hw, layer_cfg);

	//addr stride
	__conf_rdma_base_addr(hw, layer_cfg);

	// lbuf llbuf rlbuf
	__conf_rdma_layer_sram_param(hw, channel_param, layer_cfg);

	__conf_rdma_qos(hw, layer_cfg->qos_cfg);
}

void dpu_hw_rdma_reset(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_RDMA_PATH_REG_DEFAULT_NS, BIT_ENABLE, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, BIT_DISABLE, CMDLIST_WRITE);
}

static void dpu_hw_rdma_path_cfg_dump(struct dpu_hw_blk *hw)
{
	char s[128];
	dpu_rdma_path_pixle_cfg_t pixel_info;
	dpu_rdma_path_l_img_ratio_t l_layer;
	dpu_rdma_path_r_img_ratio_t r_layer;
	dpu_rdma_path_l_bbox_xpos_t l_bbox_x;
	dpu_rdma_path_l_bbox_ypos_t l_bbox_y;
	dpu_rdma_path_r_bbox_xpos_t r_bbox_x;
	dpu_rdma_path_r_bbox_ypos_t r_bbox_y;

	pixel_info.val = 0;
	l_layer.val = 0;
	r_layer.val = 0;
	l_bbox_x.val = 0;
	l_bbox_y.val = 0;
	r_bbox_x.val = 0;
	r_bbox_y.val = 0;

	pixel_info.val = DPU_REG_READ(hw, DPU_RDMA_PATH_PIXLE_CFG);
	l_layer.val = DPU_REG_READ(hw, DPU_RDMA_PATH_L_IMG_RATIO);
	r_layer.val = DPU_REG_READ(hw, DPU_RDMA_PATH_R_IMG_RATIO);
	l_bbox_x.val = DPU_REG_READ(hw, DPU_RDMA_PATH_L_BBOX_XPOS);
	l_bbox_y.val = DPU_REG_READ(hw, DPU_RDMA_PATH_L_BBOX_YPOS);
	r_bbox_x.val = DPU_REG_READ(hw, DPU_RDMA_PATH_R_BBOX_XPOS);
	r_bbox_y.val = DPU_REG_READ(hw, DPU_RDMA_PATH_R_BBOX_YPOS);

	DPU_DFX_INFO("rdma_path", hw->blk_id, s,
		"format %s, L %dx%d crop[%d,%d,%d,%d], R %dx%d crop[%d,%d,%d,%d]",
		dpu_hw_rdma_get_format_name(pixel_info.reg.pixel_format),
		l_layer.reg.left_img_width, l_layer.reg.left_img_height,
		l_bbox_x.reg.left_bbox_start_x, l_bbox_y.reg.left_bbox_start_y,
		l_bbox_x.reg.left_bbox_end_x, l_bbox_y.reg.left_bbox_end_y,
		r_layer.reg.right_img_width, r_layer.reg.right_img_height,
		r_bbox_x.reg.right_bbox_start_x, r_bbox_y.reg.right_bbox_start_y,
		r_bbox_x.reg.right_bbox_end_x, r_bbox_y.reg.right_bbox_end_y);
}

static void dpu_hw_rdma_path_raw_dbg_int_dump(struct dpu_hw_blk *hw)
{
	dpu_rdma_path_rdma_dbg_int_int_raw_t dbg_raw_info;
	char s[256];
	int pos = 0;

	dbg_raw_info.val = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW);
	if (!dbg_raw_info.val)
		return;

	pos += snprintf(s + pos, sizeof(s) - pos, "0x%x: 0x%x", DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW, dbg_raw_info.val);
	if (pos >= sizeof(s))
		pos = sizeof(s) - 1;

	if (dbg_raw_info.val) {
		if (pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, ", ");

		if (dbg_raw_info.reg.rdma_mmu_tlb_miss_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mmu tlb miss, ");
		if (dbg_raw_info.reg.rdma_mmu_tbu_err_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mmu tbu size error, ");
		if (dbg_raw_info.reg.rdma_mmu_timeout_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mmu timeout, ");
		if (dbg_raw_info.reg.rdma_mmu_rsp_err_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mmu rsp error, ");
		if (dbg_raw_info.reg.rdma_arb_timeout_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma arb timeout, ");
		if (dbg_raw_info.reg.rdma_arb_rsp_err_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma arb rsp error, ");
		if (dbg_raw_info.reg.rdma_mem_conflict_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mem conflict, ");
		if (dbg_raw_info.reg.ly_mem_size_err_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mem size error, ");
		if (dbg_raw_info.reg.rdma_eof0_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma left layer process eof, ");
		if (dbg_raw_info.reg.rdma_eof1_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma right layer process eof, ");
		if (dbg_raw_info.reg.ly0_out_eof_pos_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma left layer output pos eof, ");
		if (dbg_raw_info.reg.ly1_out_eof_pos_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma right layer output pos eof, ");
		if (dbg_raw_info.reg.fbcdec_eof0_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma left layer afbc decode eof, ");
		if (dbg_raw_info.reg.fbcdec_eof1_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma right layer afbc decode eof, ");
		if (dbg_raw_info.reg.fbcdec_err0_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma left layer afbc decode err, ");
		if (dbg_raw_info.reg.fbcdec_err1_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma right layer afbc decode err, ");
		if (dbg_raw_info.reg.ly0_out_eof_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma left layer output eof, ");
		if (dbg_raw_info.reg.ly1_out_eof_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma right layer output eof, ");
		if (dbg_raw_info.reg.rdma_start_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma start, ");
		if (dbg_raw_info.reg.rdma_slice_req_done_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma slice req done, ");
		if (dbg_raw_info.reg.slice_restart_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma slice restart, ");
		if (dbg_raw_info.reg.rdma_urgent_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma urgent, ");
		if (dbg_raw_info.reg.rdma_mmu_va_mismatch_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma mmu va mismatch, ");
		if (dbg_raw_info.reg.sw_mem_size_err_raw && pos < sizeof(s) - 1)
			pos += snprintf(s + pos, sizeof(s) - pos, "rdma sw mem size error, ");

		if (pos >= sizeof(s))
			pos = sizeof(s) - 1;

		/* trim last ", " */
		if (pos >= 2 && s[pos - 2] == ',' && s[pos - 1] == ' ')
			pos -= 2;
	}

	DPU_DFX_INFO("rdma_path", hw->blk_id, s, "%s\n", s);
}

static void dpu_hw_rdma_path_parse_dbg_info(struct dpu_hw_blk *hw)
{
	char s[128];
	uint32_t v0, v1, v2, v3, v4, v5;

	v0 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG0);
	v1 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG1);
	v2 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG2);
	v3 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG3);
	v4 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG4);
	v5 = DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_PATH_DBG5);

	DPU_DFX_INFO("rdma_path", hw->blk_id, s,
		"0x%03x:0x%x, 0x%03x:0x%x, 0x%03x:0x%x, 0x%03x:0x%x, 0x%03x:0x%x, 0x%03x:0x%x",
		DPU_RDMA_PATH_RDMA_PATH_DBG0, v0,
		DPU_RDMA_PATH_RDMA_PATH_DBG1, v1,
		DPU_RDMA_PATH_RDMA_PATH_DBG2, v2,
		DPU_RDMA_PATH_RDMA_PATH_DBG3, v3,
		DPU_RDMA_PATH_RDMA_PATH_DBG4, v4,
		DPU_RDMA_PATH_RDMA_PATH_DBG5, v5);
}

void dpu_hw_rdma_path_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_hw_rdma_path_cfg_dump(hw);
	dpu_hw_rdma_path_raw_dbg_int_dump(hw);
	dpu_hw_rdma_path_parse_dbg_info(hw);
}

static void dpu_hw_rdma_top_raw_dbg_ints(struct dpu_hw_blk *hw)
{
	dpu_rdma_top_top_debug_int_int_raw_t dbg_raw_info;
	char s[128];

	dbg_raw_info.val = 0;

	DPU_DUMP_REG("rdma_top", hw->blk_id, DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW);

	dbg_raw_info.val = DPU_REG_READ(hw, DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW);

	if (dbg_raw_info.reg.cmdlist_rdma_timeout_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "cmdlist rdma timeout\n");
	}

	if (dbg_raw_info.reg.cmdlist_rdma_resp_err_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "cmdlist rdma resp err\n");
	}

	if (dbg_raw_info.reg.wb_wdma_timeout_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb wdma timeout\n");
	}

	if (dbg_raw_info.reg.wb_wdma_resp_err_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb wdma resp err\n");
	}

	if (dbg_raw_info.reg.wb_mmu_tlb_miss_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb mmu tlb miss\n");
	}

	if (dbg_raw_info.reg.wb_mmu_tbu_size_err_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb mmu tbu size err\n");
	}

	if (dbg_raw_info.reg.wb_mmu_rdma_timeout_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb mmu rdma timeout\n");
	}

	if (dbg_raw_info.reg.wb_mmu_rdma_resp_err_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb mmu rdma resp err\n");
	}

	if (dbg_raw_info.reg.wb_mmu_va_mismatch_raw) {
		DPU_DFX_INFO("rdma_path", hw->blk_id, s, "wb mmu va mismatch\n");
	}
}

void dpu_hw_rdma_top_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_hw_rdma_top_raw_dbg_ints(hw);
}

void dpu_hw_rdma_status_clear(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE_NO_LOG(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW, 0xFFFFFFFF);
}


void dpu_hw_rch_line_buf_level_config(struct dpu_hw_blk *hw)
{
}

void dpu_hw_rdma_path_dbg_irq_enable(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;

	/* unmask below error irq:
	 * [1] tbu_size_err
	 * [3] mmu_rdma_resp_err
	 * [5] rdma resp err
	 * [6] rdma memory conflict error
	 * [7] rdma memory size error
	 * [14] left layer afbc decode error
	 * [15] right layer afbc decode error
	 * [23] sw_mem_size_error
	 */
	if (enable) {
		value = RDMA_INT_MASK_ENABLE_VALUE;
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK, value, CMDLIST_WRITE);
	} else {
		value = 0xFFFFFF;
		DPU_REG_WRITE(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK, value, DIRECT_WRITE);
	}
}

void dpu_hw_rdma_path_dbg_irq_clear(struct dpu_hw_blk *hw)
{
	dpu_hw_rdma_status_clear(hw);
}

uint32_t dpu_hw_rdma_path_dbg_irq_dump(struct dpu_hw_blk *hw)
{
	return DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW);
}

uint32_t dpu_hw_rdma_path_dbg_irq_status(struct dpu_hw_blk *hw)
{
	return DPU_REG_READ(hw, DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS);
}

bool need_dump_buff_data(uint32_t value)
{
	uint32_t afbc_err_bit =
			BIT(DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR0_STATUS_SHIFT) |
			BIT(DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR1_STATUS_SHIFT) |
			BIT(DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_RSP_ERR_STATUS_SHIFT) |
			BIT(DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_ARB_RSP_ERR_STATUS_SHIFT);
	return !!(value & afbc_err_bit);
}

void dpu_hw_rdma_path_dbg_irq_parse(uint8_t rch_id, uint32_t value)
{
	char s[128];

	DPU_DFX_INFO("rdma_path", rch_id, s, "dbg irq raw status is 0x%x", value);

	if (value & BIT(0))
		DPU_DFX_INFO("rdma_path", rch_id, s, "tlb miss\n");

	if (value & BIT(1))
		DPU_DFX_INFO("rdma_path", rch_id, s, "tlb size err\n");

	if (value & BIT(2))
		DPU_DFX_INFO("rdma_path", rch_id, s, "mmu rdma timeout\n");

	if (value & BIT(3))
		DPU_DFX_INFO("rdma_path", rch_id, s, "mmu rdma resp err\n");

	if (value & BIT(4))
		DPU_DFX_INFO("rdma_path", rch_id, s, "rdma timeout\n");

	if (value & BIT(5))
		DPU_DFX_INFO("rdma_path", rch_id, s, "rdma resp err\n");

	if (value & BIT(6))
		DPU_DFX_INFO("rdma_path", rch_id, s, "memory conflict err\n");

	if (value & BIT(7))
		DPU_DFX_INFO("rdma_path", rch_id, s, "rdma memory size err\n");

	if (value & BIT(8))
		DPU_DFX_INFO("rdma_path", rch_id, s, "left layer rdma eof\n");

	if (value & BIT(9))
		DPU_DFX_INFO("rdma_path", rch_id, s, "right layer rdma eof\n");

	if (value & BIT(10))
		DPU_DFX_INFO("rdma_path", rch_id, s, "left layer all eof\n");

	if (value & BIT(11))
		DPU_DFX_INFO("rdma_path", rch_id, s, "right layer all eof\n");

	if (value & BIT(12))
		DPU_DFX_INFO("rdma_path", rch_id, s, "afbc dec eof for left layer\n");

	if (value & BIT(13))
		DPU_DFX_INFO("rdma_path", rch_id, s, "afbc dec eof for right layer\n");

	if (value & BIT(14))
		DPU_DFX_INFO("rdma_path", rch_id, s, "left layer afbc decode err\n");

	if (value & BIT(15))
		DPU_DFX_INFO("rdma_path", rch_id, s, "right layer afbc decode err\n");

	if (value & BIT(16))
		DPU_DFX_INFO("rdma_path", rch_id, s, "left layer output eof\n");

	if (value & BIT(17))
		DPU_DFX_INFO("rdma_path", rch_id, s, "right layer output eof\n");

	if (value & BIT(18))
		DPU_DFX_INFO("rdma_path", rch_id, s, "rdma sof\n");

	if (value & BIT(19))
		DPU_DFX_INFO("rdma_path", rch_id, s, "slice_req_done of video slice mode\n");

	if (value & BIT(20))
		DPU_DFX_INFO("rdma_path", rch_id, s, "re-start of video slice mode\n");

	if (value & BIT(21))
		DPU_DFX_INFO("rdma_path", rch_id, s, "rdma urgent irq\n");

	if (value & BIT(22))
		DPU_DFX_INFO("rdma_path", rch_id, s, "mmu va mismatch irq\n");

	if (value & BIT(23))
		DPU_DFX_INFO("rdma_path", rch_id, s, "sw mem size err\n");
}
