/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_HW_WB_CORE_H_
#define _DPU_HW_WB_CORE_H_

#include "dpu_hw_common.h"
#include "dpu_hw_format.h"
#include "dpu_color_common.h"

/**
 * wb_planar_type - the wb planar type;
 * @WB_PLANAR_Y_RGB: the first componet-Y and RGB format.
 * @WB_PLANAR_UV: the second componet-UV of YUV_P2.
 * @WB_PLANAR_MAX: indicate stride sum number.
 */
enum wb_planar_type {
	WB_PLANAR_Y_RGB = 0,
	WB_PLANAR_UV,
	WB_PLANAR_MAX,
};

#define WB_LAYER_PLANAR_NUM_MAX    2

enum dpu_wb_rot_mode {
	DPU_WB_ROT_0 = 0,
	DPU_WB_ROT_90,
	DPU_WB_ROT_180,
	DPU_WB_ROT_270,
	DPU_WB_ROT_MAX,
};

enum dpu_wb_flip_mode {
	DPU_WB_NO_FLIP = 0,
	DPU_WB_H_FLIP,
	DPU_WB_V_FLIP,
	DPU_WB_HV_FLIP,
};

enum dpu_hw_wb_pos_type {
	WB_POS_TYPE_AFTER_MIXER = 0,
	WB_POS_TYPE_AFTER_POSTPQ,
	WB_POS_TYPE_AFTER_RC,
	WB_POS_TYPE_BEFORE_PREPQ,
	WB_POS_TYPE_AFTER_PREPQ,
	WB_POS_TYPE_AFTER_DEBURNOUT,
	WB_POS_TYPE_INVALID,
	WB_POS_TYPE_MAX = WB_POS_TYPE_INVALID,
};

struct dpu_wb_rect {
	uint16_t x1;
	uint16_t y1;
	uint16_t x2;
	uint16_t y2;
} __aligned(8);

struct wb_frame_cfg {
	/* hal server fill */
	uint16_t position;
	uint16_t prepq_id;
	uint16_t input_width;
	uint16_t input_height;
	uint16_t output_format;
	uint16_t plane_count;
	uint16_t raw_format_stride; /* the stride of RAW image */
	uint16_t frame_rot_mode;
	uint16_t frame_flip_mode;
	uint16_t output_original_width;   /* width of output original image */
	uint16_t output_original_height;  /* height of output original image */

	bool protected_buffer_enable;
	bool is_offline_mode;
	bool is_yuv;
	bool is_uv_swap;
	bool is_afbc;
	bool is_afbc_32x8;
	bool is_afbc_split;
	bool is_afbc_copy_mode;
	bool is_afbc_default_color;
	bool is_afbc_yuv_transform;
	bool is_afbc_tile_header_mode;
	uint64_t afbc_header_size;

	struct dpu_region output_subframe_rect; /* rect of output subframe rect */

	bool crop0_en;
	struct dpu_wb_rect crop0_area;

	bool crop1_en;
	struct dpu_wb_rect crop1_area;

	bool crop2_en;
	struct dpu_wb_rect crop2_area;

	struct dpu_csc_matrix_cfg csc_cfg;

	bool dither_en;
	struct dpu_dither_cfg dither_cfg;

	bool scl_en;
	struct dpu_1d_scaler_cfg scaler_1d_cfg;

	bool scl_blur_en;
	struct dpu_scaler_down_blur_cfg scl_blur_cfg;

	/* driver cal */
	bool slice_header_wren;
	uint16_t wfd_source_slice_num;
	uint16_t slice_num;
	uint16_t slice_size;
	uint16_t drm_enable_status;
	uint32_t sliceinfor_addr_low;
	uint32_t sliceinfor_addr_high;
	uint32_t qos;
	uint64_t wdma_base_addrs[WB_LAYER_PLANAR_NUM_MAX];
} __aligned(8);

/*
 * rdma_buffer_level - rdma line buffer level infomation
 * @buf_lvl_down0: wb line buffer down level0
 * @buf_lvl_up0: wb line buffer up level0
 * @buf_urgent_down：wb line buffer urgent down level
 * @buf_urgent_up：wb line buffer urgent up level
 */
struct wb_line_buf_level {
	uint32_t buf_lvl_down0;
	uint32_t buf_lvl_up0;
	uint32_t buf_lvl_down1;
	uint32_t buf_lvl_up1;
	uint32_t buf_lvl_down2;
	uint32_t buf_lvl_up2;

	uint32_t buf_urgent_down;
	uint32_t buf_urgent_up;
};

struct dpu_wb_crc {
	int32_t wb_sel;
	uint32_t val1;
	uint32_t val2;
};

/**
 * dpu_hw_wb_cfg_setup - set input and output frame configurations
 * @hw: the wb hardware block pointer
 * @wb_frame_cfg: configurations of input and output frame
 */
void dpu_hw_wb_cfg_setup(struct dpu_hw_blk *hw, struct wb_frame_cfg *cfg);

/**
 * dpu_hw_wb_reset - reset the wb registers
 * @hw: the wb hardware block pointer
 */
void dpu_hw_wb_reset(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_core_status_dump - dump wb_core status for debug
 * @hw: the wb_core hardware block pointer
 */
void dpu_hw_wb_core_status_dump(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_status_dump - dump wb_top status for debug
 * @hw: the wb_top hardware block pointer
 */
void dpu_hw_wb_top_status_dump(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_status_clear - clear wb_top irq raw
 * @hw: the wb_top hardware block pointer
 */
void dpu_hw_wb_top_status_clear(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_ro_trig_enable - trigger the ro regs
 * @hw: the wb_top hardware block pointer
 * @enable: true for enabling or false for disabling
 */
void dpu_hw_wb_top_ro_trig_enable(struct dpu_hw_blk *hw, bool enable);

/**
 * dpu_hw_wb_core_ro_trig_enable - trigger the ro regs
 * @hw: the wb_core hardware block pointer
 * @enable: true for enabling or false for disabling
 */
void dpu_hw_wb_core_ro_trig_enable(struct dpu_hw_blk *hw, bool enable);

/**
 * dpu_hw_wb_top_dbg_irq_enable - unmask wdma dbg irq
 * @hw: the wb_top hardware block pointer
 * @enable: mask or unmask the irq
 */
void dpu_hw_wb_top_dbg_irq_enable(struct dpu_hw_blk *hw, bool enable);

/**
 * dpu_hw_wb_top_dbg_irq_clear - clear wdma dbg irq
 * @hw: the wb_top hardware block pointer
 */
void dpu_hw_wb_top_dbg_irq_clear(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_dbg_irq_dump - dump wdma dbg irq raw status
 * @hw: the wb_top hardware block pointer
 *
 * Returns: the value of dbg irq status
 */
uint32_t dpu_hw_wb_top_dbg_irq_dump(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_dbg_irq_parse - parse wdma dbg irq raw status
 * @id: wch id
 * @value: wdma dbg irq raw status
 */
void dpu_hw_wb_top_dbg_irq_parse(uint8_t id, uint32_t value);

/**
 * dpu_hw_wb_top_crc_enable - enable wdma dbg crc function
 * @hw: the wb_top hardware block pointer
 */
void dpu_hw_wb_top_crc_enable(struct dpu_hw_blk *hw);

/**
 * dpu_hw_wb_top_crc_get - get wdma dbg crc value
 * @hw: the wb_top hardware block pointer
 * @out: wb crc output
 */
void dpu_hw_wb_top_crc_get(struct dpu_hw_blk *hw, struct dpu_wb_crc *out);
uint32_t dpu_hw_wb_top_wb_dbg_irq_dump(struct dpu_hw_blk *hw);
#endif
