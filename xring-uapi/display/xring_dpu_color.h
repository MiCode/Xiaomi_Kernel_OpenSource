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

#ifndef __XRING_DPU_COLOR_H__
#define __XRING_DPU_COLOR_H__

#ifndef CONFIG_UEFI_DISPLAY
#include <linux/types.h>
#endif

/* borrowed from linux/include/linux/compiler-gcc3.h */
#ifndef __aligned
#define __aligned(x)			__attribute__((aligned(x)))
#endif

enum dpu_acad_hist_mode {
	ACAD_HIST_MODE_SUBSAMPLE,
	ACAD_HIST_MODE_AVERAGE,
};

enum dpu_acad_curve_mode {
	ACAD_CURVE_MODE_LIMIT,
	ACAD_CURVE_MODE_NORM,
};

enum dpu_acad_tm_mode {
	ACAD_TM_MODE_MANUAL,
	ACAD_TM_MODE_AUTO,
};

struct dpu_pixel_location {
	uint16_t x;
	uint16_t y;
} __aligned(8);

struct dpu_region {
	uint16_t x;
	uint16_t y;
	uint16_t w;
	uint16_t h;
} __aligned(8);

#define GAMMA_CURVE_SIZE 257

/**
 * dpu_gamma_cfg - the gamma data structure
 * @r: r component lut
 * @b: b component lut
 * @g: g component lut
 */
struct dpu_gamma_cfg {
	uint16_t r[GAMMA_CURVE_SIZE];
	uint16_t b[GAMMA_CURVE_SIZE];
	uint16_t g[GAMMA_CURVE_SIZE];
} __aligned(8);

#define IGC_LUT_SIZE 71

struct dpu_igc_cfg {
	uint16_t lut[IGC_LUT_SIZE];
} __aligned(8);

#define POST_MATRIX_3X4_SIZE 9
#define POST_MATRIX_3X4_OFFSET_SIZE 3
struct dpu_post_matrix_3x4_cfg {
	int32_t matrix[POST_MATRIX_3X4_SIZE];
	int32_t offset_tbl[POST_MATRIX_3X4_OFFSET_SIZE];
} __aligned(8);

#define GC_SIZE 295

struct dpu_gc_cfg {
	uint16_t r[GC_SIZE];
	uint16_t b[GC_SIZE];
	uint16_t g[GC_SIZE];
} __aligned(8);

struct dpu_color_martix_cfg {
	bool igc_enable;
	struct dpu_igc_cfg igc;
	bool matrix_enable;
	struct dpu_post_matrix_3x4_cfg matrix;
	bool gc_enable;
	struct dpu_gc_cfg gc;
} __aligned(8);

#define DEMURA_GL_NODE_LENGTH 6
#define DEMURA_GAIN_LENGTH 16

struct dpu_demura_cfg {
	uint16_t width;
	uint16_t height;
	uint16_t reduce_data;
	bool dynamic_gain_rang;
	bool gray_gain_rang;
	bool offsetdata_precision_sel;
	uint8_t offset_layer;
	uint16_t glnode[DEMURA_GL_NODE_LENGTH];
	uint16_t glnode_diff_coef[DEMURA_GL_NODE_LENGTH];
	uint16_t gray_node[DEMURA_GAIN_LENGTH];
	uint16_t gray_node_diff_coef[DEMURA_GAIN_LENGTH];
	uint8_t gray_gain_r[DEMURA_GAIN_LENGTH];
	uint8_t gray_gain_g[DEMURA_GAIN_LENGTH];
	uint8_t gray_gain_b[DEMURA_GAIN_LENGTH];
	uint8_t dynamic_gain_r;
	uint8_t dynamic_gain_g;
	uint8_t dynamic_gain_b;
	uint32_t timeout_cnt;
} __aligned(8);

#define DCMP_ARRAY_COUNT 18

struct dpu_dcmp_cfg {
	uint16_t frame_width;
	uint16_t frame_height;
	uint8_t input_layers;
	uint8_t block_size;
	uint32_t cu_tar_bits;
	uint8_t pred_offset_3_de[DCMP_ARRAY_COUNT];
	uint8_t pred_offset_2_de[DCMP_ARRAY_COUNT];
	uint8_t long_glb_k[DCMP_ARRAY_COUNT];
	uint8_t short_glb_k[DCMP_ARRAY_COUNT];
	uint16_t pred_offset_3_nu[DCMP_ARRAY_COUNT];
	uint16_t pred_offset_2_nu[DCMP_ARRAY_COUNT];
	uint16_t pred_offset_1[DCMP_ARRAY_COUNT];
	uint16_t pred_offset_0[DCMP_ARRAY_COUNT];
	uint32_t timeout_cnt;
} __aligned(8);

struct dpu_demb_cfg {
	struct dpu_demura_cfg demura;
	struct dpu_dcmp_cfg dcmp;
} __aligned(8);

struct dpu_lm_local_curve_cfg {
	uint16_t lscurve_high_gain;
	uint16_t lscurve_high_x[5];
	uint16_t lscurve_high_y[5];
	uint32_t lscurve_high_slope[4];
	uint16_t lscurve_low_gain;
	uint16_t lscurve_low_x[5];
	uint16_t lscurve_low_y[5];
	uint32_t lscurve_low_slope[4];
	uint16_t lacurve_diff_th;
	uint16_t lacurve_upper_max_delta;
	uint16_t lacurve_under_max_delta;
	uint8_t lcurve_upper_gain;
	uint8_t lcurve_under_gain;
	uint8_t lacurve_mix_ratio;
	uint8_t lscurve_mix_ratio;
} __aligned(8);

struct dpu_lm_cfg {
	bool enable;
	bool first_frame_en;
	struct dpu_region roi;
	struct dpu_region sub_roi[4];
	uint16_t blk_width;
	uint16_t blk_height;
	uint8_t blk_num_hori;
	uint8_t blk_num_vert;
	enum dpu_acad_hist_mode hist_mode;
	uint8_t down_sample_ratio_w;
	uint8_t down_sample_ratio_h;
	enum dpu_acad_tm_mode tm_mode;
	uint8_t dst_alpha;
	uint8_t alpha_step;
	uint8_t skip_frames;
	bool debug_en;
	uint8_t debug_blk_x;
	uint8_t debug_blk_y;
	uint16_t array_r2y[4];
	uint16_t y_mix_ratio;
	struct dpu_lm_local_curve_cfg lcurve;
	uint8_t lcurve_mix_ratio;
	uint8_t gcurve_mix_ratio;
	uint16_t curve_alpha;
	uint16_t weight_scaler_x;
	uint16_t weight_scaler_y;
	uint8_t array_local_curve_gain[48];
	uint16_t array_global_curve[64];
} __aligned(8);

struct dpu_gce_cfg {
	bool enable;
	bool first_frame_en;
	struct dpu_region roi;
	struct dpu_region sub_roi[4];
	enum dpu_acad_hist_mode hist_mode;
	enum dpu_acad_tm_mode tm_mode;
	uint8_t dst_alpha;
	uint8_t alpha_step;
	uint8_t skip_frames;
	bool debug_en;
	uint16_t array_r2y[4];
	uint16_t y_mix_ratio;
	uint16_t array_global_curve[64];
} __aligned(8);

#define GAIN_CURVE_SIZE 65
#define LUMA_WEIGHT_SIZE 3

struct dpu_cm_lite_cfg {
	bool luma_correction_enable;
	int16_t gain_curve[GAIN_CURVE_SIZE];
	uint16_t thr_high;
	uint16_t thr_low;
	uint32_t thr_reciprocal;
	uint16_t luma_weight[LUMA_WEIGHT_SIZE];
	uint16_t blender;
} __aligned(8);

#define LUT_3D_SIZE 15606 // 18x17x17x3
/**
 * dpu_lut_3d_cfg - 3dlut register table
 * @lut_3d: 3dlut data
 */
struct dpu_lut_3d_cfg {
	uint16_t lut_3d[LUT_3D_SIZE];
} __aligned(8);

struct dpu_lut_3d_cfg_v1 {
	uint16_t lut_3d[LUT_3D_SIZE];
	uint16_t entry[17];
	uint32_t inter_reciprocal[16];
} __aligned(8);

struct dpu_lut_3d_roi_cfg {
	bool roi_en;
	struct dpu_region roi_region;
} __aligned(8);

struct dpu_lut_3d_cfg_v2 {
	uint16_t lut_3d[LUT_3D_SIZE];
	uint16_t entry[17];
	uint32_t inter_reciprocal[16];

	struct dpu_lut_3d_roi_cfg lft_roi_cfg;
	struct dpu_lut_3d_roi_cfg rgt_roi_cfg;
} __aligned(8);


#define DITHER_BAYER_MAP_SIZE 64
/**
 * dither_algo_mode - dither algorithm
 * 0: error diffusion, only dither_out_depth needed
 * 1: order pattern, all params needed
 */
enum dither_algo_mode {
	DITHER_MODE_ARM,
	DITHER_MODE_PATTERN,
};

/**
 * dpu_dither_cfg - dpu dither config data
 * @mode: dither handle algorithm
 * @dither_out_depthx: bit num after transfer
 * @bayermap: matrix used by order_pattern mode
 * @patternbits: max bit width in bayermap
 * @temporalvalue: pixel offset value
 * @rotatemode: rotate bayermap every 4 frame
 * @autotemp: auto calculate temporal value
 */
struct dpu_dither_cfg {
	enum dither_algo_mode mode;
	uint8_t dither_out_depth0;
	uint8_t dither_out_depth1;
	uint8_t dither_out_depth2;
	uint8_t bayermap[DITHER_BAYER_MAP_SIZE];
	uint8_t patternbits;
	uint8_t temporalvalue;
	uint8_t rotatemode;
	uint8_t autotemp;
} __aligned(8);

#define CSC_MATRIX_SIZE 12
/**
 * dpu_csc_matrix_cfg - r2y/y2r matrix
 * @matrix: matrix table data, size: 3x4
 */


struct dpu_csc_matrix_cfg{
	int16_t matrix[CSC_MATRIX_SIZE];
} __aligned(8);

struct dpu_pre_csc_matrix_cfg {
	struct dpu_csc_matrix_cfg lft_matrix;
	struct dpu_csc_matrix_cfg rgt_matrix;
} __aligned(8);

#define POST_MATRIX_3X3_SIZE 9
/**
 * dpu_post_matrix_3x3_cfg - csc matrix in dpp
 * @matrix: matrix table data, size: 3x3
 */
struct dpu_post_matrix_3x3_cfg {
	uint16_t matrix[POST_MATRIX_3X3_SIZE];
} __aligned(8);

enum dpu_tm_transfer_mode {
	TM_PQ = 0,
	TM_HLG,
	TM_SRGB,
	TM_BT709,
	TM_GAMMA22,
	TM_GAMMA26,
};

#define TM_TRANSFER_LUT_SIZE 71
/**
 * dpu_tm_transfer - tm gamma transfer mode
 * @eotf_mode:eotf mode
 * @oetf_mode:oetf mode
 * @oetf_max: value to clip the oetf curve
 * @eotf_tbl_size: to modify lut4 table size
 * @oetf_tbl_size: to modify lut5 table size
 * @eotf_user_tbl: tbl which set at eotf/oetf mode 4
 * @oetf_user_tbl: tbl which set at eotf/oetf mode 5
 */
struct dpu_tm_transfer {
	enum dpu_tm_transfer_mode eotf_mode;
	enum dpu_tm_transfer_mode oetf_mode;
	uint16_t oetf_max;
	uint8_t eotf_tbl_size;
	uint8_t oetf_tbl_size;
	uint32_t eotf_user_tbl[TM_TRANSFER_LUT_SIZE];
	uint32_t oetf_user_tbl[TM_TRANSFER_LUT_SIZE];
} __aligned(8);

enum dpu_tm_ootf_rgb_mode {
	TM_OOTF_RGB_MODE_ONLY_Y = 0,
	TM_OOTF_RGB_MODE_MAX_XYZ,
	TM_OOTF_RGB_MODE_SEPRATE,
};

#define TM_MATRIX_SIZE 9
#define TM_MATRIX_OFFSET_SIZE 3
struct dpu_tm_matrix {
	int16_t matrix[TM_MATRIX_SIZE];
	int32_t offset_tbl[TM_MATRIX_OFFSET_SIZE];
} __aligned(8);

#define END_OOTF_GAIN_TABLE_SIZE_V1 257
#define END_OOTF_GAIN_TABLE_SIZE 65
#define END_OOTF_WEIGHT_Y_TABLE_SIZE 3
struct dpu_tm_end_ootf {
	uint16_t gain_tbl[END_OOTF_GAIN_TABLE_SIZE_V1];
	uint16_t tbl_length;
	uint8_t shift_bits;
	enum dpu_tm_ootf_rgb_mode rgb_mode;
	uint16_t y_weight[END_OOTF_WEIGHT_Y_TABLE_SIZE];
} __aligned(8);

/**
 * dpu_tm_cfg - prepq tm config
 * @transfer_en: enable/disable eotf and oetf
 * @transfer: set eotf and oetf mode, oetf_max and lut table
 * @gain_to_full_en: enable/disable gain_to_full
 * @gain_to_full: set gain_to_full value
 * @matrix_en: enable/disable matrix
 * @matrix: set matrix table, size: 3x4
 * @end_ootf_en: enable/disable end ootf
 * @end_ootf: set end ootf config
 */
struct dpu_tm_cfg {
	bool transfer_en;
	struct dpu_tm_transfer transfer;
	bool gain_to_full_en;
	uint16_t gain_to_full;
	bool matrix_en;
	struct dpu_tm_matrix matrix;
	bool end_ootf_en;
	struct dpu_tm_end_ootf end_ootf;
} __aligned(8);

/**
 * dpu_ltm_cfg - ltm gamma transfer mode
 * same with hw/color/dpu_hw_color_api.h
 * @eotf_mode:eotf mode
 * @oetf_mode:oetf mode
 * @oetf_max: value to clip the oetf curve
 * @eotf_tbl_size: to judge lut4 table size
 * @oetf_tbl_size: to judge lut5 table size
 * @eotf_user_tbl: tbl which set at eotf/oetf mode 4
 * @oetf_user_tbl: tbl which set at eotf/oetf mode 5
 */
struct dpu_ltm_cfg {
	enum dpu_tm_transfer_mode eotf_mode;
	enum dpu_tm_transfer_mode oetf_mode;
	uint16_t oetf_max;
	uint8_t eotf_tbl_size;
	uint8_t oetf_tbl_size;
	uint32_t eotf_user_tbl[TM_TRANSFER_LUT_SIZE];
	uint32_t oetf_user_tbl[TM_TRANSFER_LUT_SIZE];
} __aligned(8);

#define PRE_LTM_RGB_MATRIX_SIZE 3
#define PRE_LTM_LOCAL_HIST_ARRAY_SIZE 6 * 4 * 128
#define PRE_LTM_LOCAL_CURVE_ARRAY_SIZE 1536

struct ltm_hist_data {
	uint32_t local_hist[PRE_LTM_LOCAL_HIST_ARRAY_SIZE];
} __aligned(8);

struct dpu_pre_ltm_cfg {
	bool is_first_frame;
	uint8_t block_num_h;
	uint8_t block_num_w;
	uint16_t block_height;
	uint16_t block_width;
	uint16_t block_h_reci;
	uint16_t block_w_reci;
	uint8_t sample_h_ratio;
	uint8_t sample_w_ratio;
	uint16_t rgb_matrix[PRE_LTM_RGB_MATRIX_SIZE];
	uint16_t local_curve[PRE_LTM_LOCAL_CURVE_ARRAY_SIZE];
} __aligned(8);

/**
 * dpu_acad_tm - acad enhanced tone mapping mode
 * @tm_mode: mode for enahanced tone mapping mode
 * @alpha_step: steps need for update
 * @skip_frames: skip frames to update
 */
struct dpu_acad_tm {
	enum dpu_acad_tm_mode tm_mode;
	uint8_t alpha_step;
	uint8_t skip_frames;
} __aligned(8);

/**
 * dpu_acad_internel_blk -acad hist block config
 * @blk_width: acad hist block width
 * @blk_height: acad hist block height
 * @blk_num_hori: acad hist block horizontal number
 * @blk_num_vert: acad hist block vertical number
 * @weight_threshold_x: acad weight x threshold
 * @weight_threshold_y: acad weight y threshold
 */
struct dpu_acad_internel_blk {
	uint16_t blk_width;
	uint16_t blk_height;
	uint8_t blk_num_hori;
	uint8_t blk_num_vert;
	uint16_t weight_threshold_x;
	uint16_t weight_threshold_y;
} __aligned(8);

#define CONTRAST_CURVE_NUM 4
#define CONTRAST_CURVE_SIZE 65
/**
 * dpu_acad_frame_curve - acad contrast curve data
 * @contrast_curve: four acad contrast curves, size: 4x64
 */
struct dpu_acad_frame_curve {
	uint16_t contrast_curve[CONTRAST_CURVE_NUM][CONTRAST_CURVE_SIZE];
} __aligned(8);

#define SUB_ROI_AREA_SUPPORT_MAX 4
/**
 * dpu_acad_cfg - acad config
 * @curve_alpha: blending coefficient of current and previous frame
 * @dst_alpha: destination intensity
 * @tp_alpha: blending ratio of rgb and y channel
 * @internel_blk: acad hist block config
 * @hist_mode: acad hist sampling mode
 * @curve_mode: acad contrast curve mode
 * @tm: acad enhanced tone mapping mode
 * @sub_roi: acad sub roi region
 * @roi: acad roi region
 * @contrast_curve: acad contrast curve
 * @segment_threshold: four sections' threshold of contrast curve
 */
struct dpu_acad_cfg {
	uint16_t curve_alpha;
	uint8_t dst_alpha;
	uint16_t tp_alpha;
	struct dpu_acad_internel_blk internel_blk;
	enum dpu_acad_hist_mode hist_mode;
	enum dpu_acad_curve_mode curve_mode;
	struct dpu_acad_tm tm;
	struct dpu_region sub_roi[SUB_ROI_AREA_SUPPORT_MAX];
	struct dpu_region roi;
	struct dpu_acad_frame_curve contrast_curve;
	uint8_t segment_threshold[CONTRAST_CURVE_NUM + 1];
} __aligned(8);

struct dpu_hist_region {
	uint16_t x_begin;
	uint16_t x_end;
	uint16_t y_begin;
	uint16_t y_end;
} __aligned(8);

enum dpu_hist_bit_type {
	HIST_BIT_TYPE_10,
	HIST_BIT_TYPE_8,
	HIST_BIT_TYPE_6,
};
enum dpu_hist_chnl_type {
	HIST_CHNL_TYPE_SINGLE,
	HIST_CHNL_TYPE_FOUR,
};

enum dpu_hist_calc_mode {
	HIST_CALC_MODE_MAXRGB,
	HIST_CALC_MODE_WEIGHT,
};

enum dpu_hist_event_read_mode {
	HIST_READ_DISABLE = 0,
	HIST_READ_ALWAYS,
	HIST_READ_ONCE,
	HIST_READ_MODE_MAX = HIST_READ_ONCE,
};

enum dpu_hist_update_mode {
	HIST_UPDATE_EACH_FRAME,
	HIST_UPDATE_WHEN_READ_DONE,
};

#define RGB_CHNL_NUM 3
/**
 * dpu_hist_mode_cfg - histogram calculate mode config
 * @hist_chnl: histogram calculate with one/four channels
 * @hist_cal_mode: the first/forth channel calculat way
 * @hist_cal_weight: r/g/b weight used at weight mode
 */
struct dpu_hist_mode {
	enum dpu_hist_chnl_type hist_chnl;
	enum dpu_hist_calc_mode hist_cal_mode;
	uint16_t hist_cal_weight[RGB_CHNL_NUM];
} __aligned(8);

#define HIST_DATA_SIZE 256
/**
 * dpu_hist_data - histogram collected data
 * @data: histogram collected data, size: 256
 */
struct dpu_hist_data {
	uint32_t data[HIST_DATA_SIZE];
} __aligned(8);

/**
 * dpu_hist_cfg - histogram config
 * @hist_pos: postpq 0: after mixer, 1: after dpp, prepq 0: after r2y, prepq 1: after tm
 * @read_mode: 0:update each frame, 1: update when read_done 1
 * @read_done: update the collected data to read_bin when mode 1
 * @hist_input_bit: input bit choice, currently only use after dpp
 * @roi_enable: enable/disable roi
 * @roi_region: roi region config
 * @blk_enable: enable/disable blk
 * @blk_region: blk region config
 * @roi_se_enable: enable/disable roi_se
 * @roi_se_region: roi_se region config
 * @mode_cfg: calculate mode config
 * @hist_left: choose the left/right channel layer, should be 1 in postpq
 */
struct dpu_hist_cfg {
	uint8_t hist_pos;
	enum dpu_hist_update_mode read_mode;
	enum dpu_hist_bit_type hist_input_bit;
	bool roi_enable;
	struct dpu_hist_region roi_region;
	bool blk_enable;
	struct dpu_hist_region blk_region;
	bool roi_se_enable;
	struct dpu_hist_region roi_se_region;
	struct dpu_hist_mode mode_cfg;
	bool hist_left; // only prepq use
} __aligned(8);

/**
 * post_pipe_inspect_cfg - inspect config
 * @roi_x_left: X Coordinates of the upper left corner of the roi Rect
 * @roi_y_top: Y Coordinates of the upper left corner of the roi Rect
 * @roi_width: roi Rect width
 * @roi_height: roi Rect height
 * @sub_roi_x_left: X Coordinates of the upper left corner of the subRoi Rect
 * @sub_roi_y_top: Y Coordinates of the upper left corner of the subRoi Rect
 * @sub_roi_width: subRoi Rect width
 * @sub_roi_height: subRoi Rect height
*/
struct post_pipe_inspect_cfg {
	uint16_t roi_x_left;
	uint16_t roi_y_top;
	uint16_t roi_width;
	uint16_t roi_height;
	uint16_t sub_roi_x_left;
	uint16_t sub_roi_y_top;
	uint16_t sub_roi_width;
	uint16_t sub_roi_height;
	uint16_t win_size_rb;
	uint16_t win_size_g;
} __aligned(8);

#define INSPECT_DATA_SIZE 3
/**
 * dpu_inspect_data - inspect collected data
 * @data: inspect collected data, size: 3 R/G/B
 */
struct dpu_inspect_data {
	uint32_t data[INSPECT_DATA_SIZE];
} __aligned(8);

struct dpu_none_prealpha_offset {
	uint16_t offset0;
	uint16_t offset1;
	uint16_t offset2;
} __aligned(8);

struct dpu_pre_none_prealpha_offset {
	struct dpu_none_prealpha_offset lft_offset;
	struct dpu_none_prealpha_offset rgt_offset;
} __aligned(8);

enum dpu_2d_scaler_interp_mode {
	SCALER_2D_LANCZOS3 = 0,
	SCALER_2D_EDGE_DIRECTED = 1,
};

#define SCALER_2D_KERNEL_LUT_NUM 129
struct dpu_2d_scaler_lanczos3_kernel {
	int16_t lanczos3_kernel_0_5[SCALER_2D_KERNEL_LUT_NUM];
	int16_t lanczos3_kernel_1_4[SCALER_2D_KERNEL_LUT_NUM];
	uint16_t lanczos3_kernel_2_3[SCALER_2D_KERNEL_LUT_NUM];
} __aligned(8);

struct dpu_2d_scaler_bicubic_kernel {
	int16_t bicubic_kernel_0_3[SCALER_2D_KERNEL_LUT_NUM];
	int16_t bicubic_kernel_1_2[SCALER_2D_KERNEL_LUT_NUM];
} __aligned(8);

#define GAUSS_KERNEL_NUM_5X5 6
#define GAUSS_KERNEL_NUM_9X9 15
/* dpu_2d_scaler_gauss_kernel - 2d scaler gauss kernel for detail enhance feature
 * @gauss_kernel_5x5: 5x5 gauss kernel
 * @gauss_kernel_9x9: 9x9 gauss kernel
 */
struct dpu_2d_scaler_gauss_kernel {
	uint16_t gauss_kernel_5x5[GAUSS_KERNEL_NUM_5X5];
	uint16_t gauss_kernel_9x9[GAUSS_KERNEL_NUM_9X9];
} __aligned(8);

/**
 * dpu_2d_scaler_cfg - 2d scaler config
 * @alpha_disable: enable/disable alpha component
 * @detail_enhance_enable: enable/disable detail enhance feature
 * @outlier_remove_enable: enable/disable outlier point remove feature
 * @interp_method: interpoloation mode
 * @stripe_height_in: height of the input stripe image
 * @stripe_width_in: width of the input stripe image
 * @stripe_height_out: height of the output stripe image
 * @stripe_width_out: width of the output stripe image
 * @x_step: height direction's mapping step
 * @y_step: width direction's mapping step
 * @base_threshold: base layer's luma threshold
 * @sigmoid_val0: diff0 layer's sigmoid mapping coefficient
 * @sigmoid_val1: diff1 layer's sigmoid mapping coefficient
 * @sigmoid_val2: base layer's sigmoid mapping coefficient
 * @outlier_threshold1: outlier remove's threshold 1
 * @outlier_threshold2: outlier remove's threshold 2
 * @threshold_number: outlier point remove's threshold number
 * @gradient_threshold: gradient check's threshold
 * @stripe_init_phase: stripe image's initial phase value
 * @crop_width_out_phase: output width direction's crop pix phase value
 * @crop_height_out_phase: output height direction's crop pix phase value
 * @gauss_kernel: gauss filter's coefficient for detail enhance
 * @lanczos3_kernel: SCALER_2D_MODE_LANCZOS3 interpolation kernel
 * @bicubic_kernel: BICUBIC interpolation kernel
 */
struct dpu_2d_scaler_cfg {
	bool alpha_disable;
	bool detail_enhance_enable;
	bool outlier_remove_enable;
	enum dpu_2d_scaler_interp_mode interp_method;
	uint16_t stripe_height_in;
	uint16_t stripe_width_in;
	uint16_t stripe_height_out;
	uint16_t stripe_width_out;
	uint32_t y_step;
	uint32_t x_step;
	uint32_t base_threshold;
	uint8_t sigmoid_val0;
	uint8_t sigmoid_val1;
	uint8_t sigmoid_val2;
	uint8_t outlier_threshold1;
	uint8_t outlier_threshold2;
	uint8_t threshold_number;
	uint16_t gradient_threshold;
	uint32_t stripe_init_phase;
	uint32_t crop_width_out_phase;
	uint32_t crop_height_out_phase;
	struct dpu_2d_scaler_gauss_kernel gauss_kernel;
	struct dpu_2d_scaler_lanczos3_kernel lanczos3_kernel;
	struct dpu_2d_scaler_bicubic_kernel bicubic_kernel;
} __aligned(8);

#define SR_8_TAP_COEF_SIZE 112
#define SR_6_TAP_COEF_SIZE 80
/**
 * dpu_1d_scaler_cfg - 1d scaler config
 * @input_height: the input image height of 1d scaler
 * @input_width: the input image width of 1d scaler
 * @output_height: the output image height of 1d scaler
 * @output_width: the output image widht of 1d scaler
 * @hor_init_phase_l32b: the horizontal init phase of lowe 32 bit
 * @hor_init_phase_h1b: the horizontal init phase of sign bit
 * @ver_init_phase_l32b: the vertical init phase of lowe 32 bit
 * @ver_init_phase_h1b: the vertical init phase of sign bit
 * @hor_delta_phase: the horizontal initial phase
 * @ver_delta_phase: the vertical initial phase
 * @hor_coef: horizontal direction's interpolation coefficient
 * @ver_coef: vertical direction's interpolation coefficient
 */
struct dpu_1d_scaler_cfg {
	uint32_t input_height;
	uint32_t input_width;
	uint32_t output_height;
	uint32_t output_width;
	uint32_t hor_init_phase_l32b;
	uint32_t hor_init_phase_h1b;
	uint32_t ver_init_phase_l32b;
	uint32_t ver_init_phase_h1b;
	uint32_t hor_delta_phase;
	uint32_t ver_delta_phase;
	int32_t hor_coef[SR_8_TAP_COEF_SIZE];
	int32_t ver_coef[SR_6_TAP_COEF_SIZE];
} __aligned(8);

struct dpu_1d_scaler_8x8_cfg {
	uint32_t input_height;
	uint32_t input_width;
	uint32_t output_height;
	uint32_t output_width;
	uint32_t hor_init_phase_l32b;
	uint32_t hor_init_phase_h1b;
	uint32_t ver_init_phase_l32b;
	uint32_t ver_init_phase_h1b;
	uint32_t hor_delta_phase;
	uint32_t ver_delta_phase;
	int32_t hor_coef[SR_8_TAP_COEF_SIZE];
	int32_t ver_coef[SR_8_TAP_COEF_SIZE];
} __aligned(8);

#define RC_BS_LEN 8192
/* dpu_rc_cfg - rc configs and stream data
 * @white_mode_en: enable use alpha seperately
 * @work_mode: enable fill color in punchout area
 * @set_val_r: color r in work mode
 * @set_val_g: color g in work mode
 * @set_val_b: color b in work mode
 * @acrp_bs_len: rc stream length
 * @rc_bs: rc stream, max length = 8192
 */
struct dpu_rc_cfg {
	bool white_mode_en;
	bool work_mode;
	uint32_t set_val_r;
	uint32_t set_val_g;
	uint32_t set_val_b;
	uint32_t acrp_bs_len;
	uint32_t rc_bs[RC_BS_LEN];
} __aligned(8);

enum dp_eotf {
	DP_EOTF_TRADITIONAL_GAMMA_SDR = 1 << 0,
	DP_EOTF_TRADITIONAL_GAMMA_HDR = 1 << 1,
	DP_EOTF_PQ = 1 << 2,
	DP_EOTF_HLG = 1 << 3,
};

enum static_metadata_type {
	STATIC_METADATA_TYPE_1 = 1 << 0,
};

enum dp_colorimetry_space {
	DP_COLORIMETRY_BT601 = 1 << 0,
	DP_COLORIMETRY_BT709 = 1 << 1,
	DP_COLORIMETRY_BT2020 = 1 << 2,
	DP_COLORIMETRY_ADOBE_RGB = 1 << 3,
	DP_COLORIMETRY_DCIP3 = 1 << 4,
};

/**
 * struct dp_hdr_caps_sink - the hdr capabilities of sink
 *
 * @caps_valid: if sink have cea extension edid block and medadata data block
 * @eotf_supported: eotf supported by sink
 * @static_metadata_type_supported: static metadata type supported by sink,
 *     according to CTA-861-G Table 86 Supported Static Metadata Descriptor.
 *     currently the value only can be 1
 * @max_cll: sink desired max content luminance code value,
 *       actual value = 50 * 2^(code_value / 32)
 * @max_fall: sink desired max frame-average luminance code value,
 *       actual value = 50 * 2^(code_value / 32)
 * @min_cll: sink desired min content luminance code value,
 *       actual value = max_cll * (code_value / 255)^2 / 100
 * @hdr_dolby_supported: if sink supports hdr dolby
 * @hdr_dolby_metadata_version: hdr dolby metadata version supported by sink
 * @hdr_dolby_supported: if sink supports hdr10 plus
 * @hdr_dolby_metadata_version: hdr10 plus metadata version supported by sink
 * @colorimetry_supported: sink supported colorimetry
 * @max_metadata_size: supported maximum metadata size, in units of byte
 */
struct dp_hdr_caps_sink {
	bool caps_valid;
	uint8_t eotf_supported;
	uint8_t static_metadata_type_supported;

	uint8_t max_cll;
	uint8_t max_fall;
	uint8_t min_cll;

	bool hdr_dolby_supported;
	uint8_t hdr_dolby_metadata_version;
	bool hdr10_plus_supported;
	uint8_t hdr10_plus_metadata_version;

	uint8_t colorimetry_supported;
	uint32_t max_metadata_size;
} __aligned(8);

/**
 * struct dp_hdr_static_metadata - hdr static metadata
 * @eotf: eotf
 * @static_metadata_type: static metadata type
 * @display_primaries_red_x: x-axis coordinate of red in color gamut,
 *     in units of 0.00002
 * @display_primaries_red_y: y-axis coordinate of red in color gamut,
 *     in units of 0.00002
 * @display_primaries_green_x: x-axis coordinate of green in color gamut,
 *     in units of 0.00002
 * @display_primaries_green_y: y-axis coordinate of green in color gamut,
 *     in units of 0.00002
 * @display_primaries_blue_x: x-axis coordinate of blue in color gamut,
 *     in units of 0.00002
 * @display_primaries_blue_y: y-axis coordinate of blue in color gamut,
 *     in units of 0.00002
 * @white_point_x: x-axis coordinate of white point in color gamut,
 *     in units of 0.00002
 * @white_point_y: y-axis coordinate of white point in color gamut,
 *     in units of 0.00002
 * @max_display_luminance: max display mastering luminance, in units of 1 cd/㎡
 * @min_display_luminance: min display mastering luminance,
 *     in units of 0.0001 cd/㎡
 * @max_cll: max content light level, in units of 1 cd/㎡
 * @max_fall: max frame-average light level, in units of 1 cd/㎡
 */
struct dp_hdr_static_metadata {
	enum dp_eotf eotf;
	enum static_metadata_type static_metadata_type;

	uint16_t display_primaries_red_x;
	uint16_t display_primaries_red_y;
	uint16_t display_primaries_green_x;
	uint16_t display_primaries_green_y;
	uint16_t display_primaries_blue_x;
	uint16_t display_primaries_blue_y;
	uint16_t white_point_x;
	uint16_t white_point_y;
	uint16_t max_display_luminance;
	uint16_t min_display_luminance;
	uint16_t max_cll;
	uint16_t max_fall;
} __aligned(8);

#define DP_MAX_METADATA_SIZE 128

/**
 * struct dp_hdr_dynamic_metadta - hdr dynamic metadata
 *
 * @data: payload of dynamic metadata
 * @size: size of payload
 */
struct dp_hdr_dynamic_metadata {
	uint8_t data[DP_MAX_METADATA_SIZE];
	uint32_t size;
} __aligned(8);

enum dp_metadata_type {
	DP_STATIC_METADATA = 0,
	DP_DYNAMIC_METADATA_HDR10_PLUS = 1,
};

/**
 * struct dp_hdr_metadata - dp hdr metadata
 *
 * @type: indicate static or dynamic metadata
 * @buffer: static or dynamic metadata pointer of userspace
 * @size: static or dynamic metadata size
 */
struct dp_hdr_metadata {
	enum dp_colorimetry_space colorimetry;
	enum dp_metadata_type type;
	void *buffer;
	uint32_t size;
} __aligned(8);

#define COLOR_PRIMATIES_COORDS 8
/**
 * dsi_panel_hdr_caps -hdr info of the screen
 * @hdr_enabled: indicate HDR support in panel
 * @color_primaties: w/r/g/b coordinates
 * @peak_brightness: the panel peak brightness
 * @blackness_level: the panel blackness level
 */
struct dsi_panel_hdr_caps {
	bool hdr_enabled;
	uint32_t color_primaries[COLOR_PRIMATIES_COORDS];
	uint32_t peak_brightness;
	uint32_t blackness_level;
} __aligned(8);

#define MAX_DSI_PANEL_NAME_LENGTH 128
/**
 * dsi_vrr_type - Variable Refresh Rate support type
 * @DSI_VRR_NONE: VRR is not supported.
 * @DSI_VRR_LONG_H:
 * @DSI_VRR_LONG_V:
 * @DSI_VRR_SKIP_FRAME:
 */
enum dsi_vrr_type {
	DSI_VRR_NONE = 0,
	DSI_VRR_LONG_H,
	DSI_VRR_LONG_V,
	DSI_VRR_SKIP_FRAME,
} __aligned(8);

struct dsi_panel_vrr_caps {
	enum dsi_vrr_type vrr_type;
	uint16_t frame_rate;
	uint16_t h_skew;
	uint16_t te_rate;
	uint16_t base_rate;
	uint16_t avr_step_rate;
} __aligned(8);

#define DSI_MODE_MAX 32
/**
 * dsi_panel_caps - capabilities of the panel
 * @hdr_caps: hdr capabilities of the screen
 * @name: the panel name
 * @min_brightness: the panel min brightness
 * @init_brightness: the init brightness before first frame
 * @aod_mode: the panel support always on display mode
 * @is_pad: is pad product
 * @is_video: is video mode panel
 */
struct dsi_panel_caps {
	struct dsi_panel_hdr_caps hdr_caps;
	char name[MAX_DSI_PANEL_NAME_LENGTH];
	uint32_t min_brightness;
	uint32_t init_brightness;
	uint32_t aod_mode;
	struct dsi_panel_vrr_caps vrr_caps[DSI_MODE_MAX];
	uint32_t num_modes;
	uint32_t is_pad;
	uint32_t is_video;
	uint32_t is_source_split;
} __aligned(8);


/**
 * pre_crc_mux_sel - prepipe crc check channel select
 * @w38_4p_mux_sel: 4PPC 38bit scene crc check channel select
 * @w38_2p_mux_sel: 2PPC 38bit scene crc check channel select
 * @w44_2p_mux_sel: 2PPC 44bit scene crc check channel select
 */
struct pre_crc_mux_sel {
	uint8_t w38_4p_mux_sel;
	uint8_t w38_2p_mux_sel;
	uint8_t w44_2p_mux_sel;
} __aligned(8);

/**
 * pre_crc_four_module_input_common - common config of four PPC crc check input
 * @p0_init: PPC_0 init paramerter
 * @p1_init: PPC_1 init paramerter
 * @p2_init: PPC_2 init paramerter
 * @p3_init: PPC_3 init paramerter
 * @p0_xor: PPC_0 xor_out paramerter
 * @p1_xor: PPC_1 xor_out paramerter
 * @p2_xor: PPC_2 xor_out paramerter
 * @p3_xor: PPC_3 xor_out paramerter
 */
struct pre_crc_four_module_input_common {
	uint16_t p0_init;
	uint16_t p1_init;
	uint16_t p2_init;
	uint16_t p3_init;

	uint16_t p0_xor;
	uint16_t p1_xor;
	uint16_t p2_xor;
	uint16_t p3_xor;
} __aligned(8);

/**
 * pre_crc_four_module_output_common - common config of four PPC crc check output
 * @p0_out: PPC_0 crc res
 * @p1_out: PPC_1 crc res
 * @p2_out: PPC_2 crc res
 * @p3_out: PPC_3 crc res
 */
struct pre_crc_four_module_output_common {
	uint16_t p0_out;
	uint16_t p1_out;
	uint16_t p2_out;
	uint16_t p3_out;
} __aligned(8);

/**
 * pre_crc_two_module_input_common - common config of two PPC crc check input
 * @p0_init: PPC_0 init paramerter
 * @p1_init: PPC_1 init paramerter
 * @p0_xor: PPC_0 xor_out paramerter
 * @p1_xor: PPC_1 xor_out paramerter
 */
struct pre_crc_two_module_input_common {
	uint16_t p0_init;
	uint16_t p1_init;

	uint16_t p0_xor;
	uint16_t p1_xor;
} __aligned(8);

/**
 * pre_crc_two_module_output_common - common config of two PPC crc check output
 * @p0_out: PPC_0 crc res
 * @p1_out: PPC_1 crc res
 */
struct pre_crc_two_module_output_common {
	uint16_t p0_out;
	uint16_t p1_out;
} __aligned(8);

/**
 * dpu_pre_crc_cfg - prepipe crc check module cfg
 * @pre_crc_mux_sel: prepipe crc check channel select
 * @w38_4p: 4PPC 38bit scene crc check input
 * @w44_2p: 4PPC 38bit scene crc check input
 * @w38_2p: 4PPC 38bit scene crc check input
 */
struct dpu_pre_crc_cfg {
	struct pre_crc_mux_sel crc_mux_sel;
	struct pre_crc_four_module_input_common w38_4p;
	struct pre_crc_two_module_input_common w44_2p;
	struct pre_crc_two_module_input_common w38_2p;
} __aligned(8);

/**
 * dpu_pre_crc_cfg_v1 - prepipe crc check module V1 cfg
 * @p2_init: 2PPC 38bit scene crc init
 * @p2_xor: 2PPC 38bit scene crc xor
 */
struct dpu_pre_crc_cfg_v1 {
	uint16_t p2_init;
	uint16_t p2_xor;
} __aligned(8);

/**
 * dpu_pre_crc_data - prepipe crc check module res
 * @w38_4p_res: 4PPC 38bit scene crc check res
 * @w44_2p_res: 4PPC 38bit scene crc check res
 * @w38_2p_res: 4PPC 38bit scene crc check res
 */
struct dpu_pre_crc_data {
	struct pre_crc_four_module_output_common w38_4p_res;
	struct pre_crc_two_module_output_common w44_2p_res;
	struct pre_crc_two_module_output_common w38_2p_res;
} __aligned(8);

/**
 * dpu_pre_crc_data - prepipe crc check module V1 res
 * @p2_out_0: 2PPC 38bit scene crc16 check res
 * @p2_out_1: 2PPC 38bit scene crc16 check res
 */
struct dpu_pre_crc_data_v1 {
	uint16_t p2_out_0;
	uint16_t p2_out_1;
} __aligned(8);

#define LPUS_POW_LUT_SIZE 256
#define LPUS_LUT_SIZE 500
/**
 * dpu_lpus_cfg - post lpus module res
 * @x_center: lpus x center coordinate
 * @y_center: lpus y center coordinate
 * @max_len: lpus outer param change step
 * @min_left_radius: lpus inner region left radius
 * @mid_left_radius: lpus middle region left radius
 * @max_left_radius: lpus outer region left radius
 * @min_right_radius: lpus inner region right radius
 * @mid_right_radius: lpus middle region right radius
 * @max_right_radius: lpus outer region right radius
 * @min_top_radius: lpus inner region top radius
 * @mid_top_radius: lpus middle region top radius
 * @max_top_radius: lpus outer region top radius
 * @min_bot_radius: lpus inner region bottom radius
 * @mid_bot_radius: lpus middle region bottom radius
 * @max_bot_radius: lpus outer region bottom radius
 * @outer_top_cnt: the number of squares in outer top region(max_len)
 * @mid_top_cnt: the number of squares in middle top region(mid_len)
 * @mid_cnt: the number of squares in middle region(max_len)
 * @inner_cnt: the number of squares in inner region(min_len)
 * @outer_top_line_cnt: the number of squares in each outer top row(max_len)
 * @outer_mid_line_cnt: the number of squares in each outer mid row(max_len)
 * @mid_top_line_cnt: the number of squares in each middle top row(mid_len)
 * @mid_mid_line_cnt: the number of squares in each middle middle row(mid_len)
 * @inner_line_cnt: the number of squares in each inner row(min_len)
 * @pow_lut: power conversion LUT, 20bit * 256
 * @outer_para_cnt: the number of squares in outer region(mid_len)
 * @mid_para_cnt: the number of squares in outer region(max_len)
 * @parse_lut: array of parse LUT
 */
struct dpu_lpus_cfg {
	uint16_t x_center;
	uint16_t y_center;
	uint8_t max_len;
	uint8_t min_left_radius;
	uint8_t mid_left_radius;
	uint8_t max_left_radius;
	uint8_t min_right_radius;
	uint8_t mid_right_radius;
	uint8_t max_right_radius;
	uint8_t min_top_radius;
	uint8_t mid_top_radius;
	uint8_t max_top_radius;
	uint8_t min_bot_radius;
	uint8_t mid_bot_radius;
	uint8_t max_bot_radius;
	uint8_t outer_top_cnt;
	uint8_t mid_top_cnt;
	uint8_t mid_cnt;
	uint16_t inner_cnt;
	uint8_t outer_top_line_cnt;
	uint8_t outer_mid_line_cnt;
	uint8_t mid_top_line_cnt;
	uint8_t mid_mid_line_cnt;
	uint8_t inner_line_cnt;
	uint32_t pow_lut[LPUS_POW_LUT_SIZE];
	uint16_t outer_para_cnt;
	uint16_t mid_para_cnt;
	uint16_t parse_lut[LPUS_LUT_SIZE];
} __aligned(8);

struct dpu_lpus_data {
	uint64_t red_cnt[4];
	uint64_t green_cnt[4];
	uint64_t blue_cnt[4];
} __aligned(8);

struct dpu_lm_data {
	uint32_t hist[128];
} __aligned(8);

struct dpu_gce_data {
	uint32_t hist[128];
} __aligned(8);

#define AOD_MODE_DOZE_MASK (1 << 0)
#define AOD_MODE_SUSPEND_MASK (1 << 1)

#define DPU_SPR_FILTER_COEF_CNT (4)
#define DPU_SPR_BORDER_RATIO_CNT (3)

struct dpu_spr_cfg {
	uint32_t img_width;
	uint32_t img_height;
	uint8_t arrangement_mode;
	uint8_t filter_coef[DPU_SPR_FILTER_COEF_CNT];
	uint8_t up_border_ratio[DPU_SPR_BORDER_RATIO_CNT];
	uint8_t down_border_ratio[DPU_SPR_BORDER_RATIO_CNT];
	uint8_t left_border_ratio[DPU_SPR_BORDER_RATIO_CNT];
	uint8_t right_border_ratio[DPU_SPR_BORDER_RATIO_CNT];
	bool eotf_enable;
	uint32_t eotf_tbl[TM_TRANSFER_LUT_SIZE];
} __aligned(8);

#define GAUSS_KERNEL_NUM_3X3 9
#define GAUSS_KERNEL_NUM_3X5 15
struct dpu_de_gauss_kernel {
	uint16_t lyr0_gauss_kernel[GAUSS_KERNEL_NUM_3X3];
	uint16_t lyr1_gauss_kernel[GAUSS_KERNEL_NUM_3X5];
};

#define DE_PYRAMID_SIZE 2
struct dpu_de_pyramid_config {
	uint16_t lyr_0;
	uint16_t lyr_1;
};

#define DE_LUMA_LUT_SIZE 17
#define DE_UV_LUT_SIZE 65
struct dpu_de_cfg {
	bool uv_proc_en;
	bool outlier_remove_en;
	bool ns_en;
	bool ink_mode_en;

	uint16_t img_width;
	uint16_t img_height;

	struct dpu_de_gauss_kernel gauss_kernel;
	struct dpu_de_pyramid_config sft_bit_weight;
	struct dpu_de_pyramid_config sft_bit;

	uint16_t ink_lf_thd;
	uint16_t ink_mf_thd;

	uint16_t luma_lut[DE_LUMA_LUT_SIZE];
	uint16_t contrast_lut[DE_LUMA_LUT_SIZE];
	uint16_t lyr0_map[DE_UV_LUT_SIZE];
	uint16_t lyr1_map[DE_UV_LUT_SIZE];
	uint16_t contrast_smooth_ratio;

	struct dpu_de_pyramid_config offset_low;
	struct dpu_de_pyramid_config thd_high;
	uint16_t edge_ratio;

	struct dpu_de_pyramid_config blk_clp;
	struct dpu_de_pyramid_config wht_clp;
	uint8_t ublend_ratio;
	uint16_t uv_lut[DE_UV_LUT_SIZE];

	uint8_t outliter_threshold_number;
	uint16_t inlier_threshold;
	uint16_t outlier_threshold;

	/* smooth output */
	uint16_t lap_ratio;
	uint16_t noise_value;
	uint16_t median_ratio;
	uint16_t lyr_max_offset;
	uint16_t lyr_min_offset;
};

struct dpu_crc_cfg {
	bool enable;
	uint32_t mux_sel;
	uint32_t init_p1_p0;
	uint32_t init_p3_p2;
	uint32_t xor_out_p1_p0;
	uint32_t xor_out_p3_p2;
} __aligned(8);

/* 2D Scaler */
enum dpu_scaler_interp_mode {
	SCALER_INTERP_MODE_4x4 = 0,
	SCALER_INTERP_MODE_EDGE = 1,
};

#define SCALER_2D_VAR_LUT_NUM 3
#define SCALER_2D_ANGLE_WEIGHT_LUT_NUM 5
#define SCALER_2D_CONFI_LUT_NUM 6

#define SCALER_2D_COEF_LUT_NUM 43
struct dpu_scaler_coef_s9 {
	int16_t coef_s9_0[SCALER_2D_COEF_LUT_NUM];
	int16_t coef_s9_1[SCALER_2D_COEF_LUT_NUM];
	int16_t coef_s9_2[SCALER_2D_COEF_LUT_NUM];
};

struct dpu_scaler_coef_u10 {
	uint16_t coef_u10_0[SCALER_2D_COEF_LUT_NUM];
	uint16_t coef_u10_1[SCALER_2D_COEF_LUT_NUM];
	uint16_t coef_u10_2[SCALER_2D_COEF_LUT_NUM];
};

struct dpu_2d_scaler_cfg_v1 {
        enum dpu_scaler_interp_mode interp_method;
        uint16_t in_height;
        uint16_t in_width;
        uint16_t out_height;
        uint16_t out_width;
        uint8_t edge_strength;
        uint8_t threshlod_edge;
        uint32_t stripe_init_phase;
        uint16_t step_phase_width;
        uint16_t step_phase_height;
        uint8_t val_clip0;
        uint8_t val_clip1;
        uint8_t type_sum_th;
        uint8_t flat_value;
        uint16_t var_lut0[SCALER_2D_VAR_LUT_NUM];
        uint16_t var_lut1[SCALER_2D_VAR_LUT_NUM];
        uint8_t angle_weight_lut[SCALER_2D_ANGLE_WEIGHT_LUT_NUM];
        uint8_t confi_lut[SCALER_2D_CONFI_LUT_NUM];
        struct dpu_scaler_coef_s9 coef_00;
        struct dpu_scaler_coef_u10 coef_01;
        struct dpu_scaler_coef_u10 coef_02;
        struct dpu_scaler_coef_s9 coef_03;
} __aligned(8);

#define BLUR_ARRAY_SIZE 7
#define SCL_BLUR_LUT_SIZE 128
#define SCL_LUT_SIZE 128
#define NOISE_BLUR_LUT_SIZE 32
struct noise_blur_lut {
	uint8_t lut_y[NOISE_BLUR_LUT_SIZE];
	uint8_t lut_cb[NOISE_BLUR_LUT_SIZE];
	uint8_t lut_cr[NOISE_BLUR_LUT_SIZE];
};
struct dpu_blur_cfg {
        uint16_t in_height;
        uint16_t in_width;
        uint16_t out_height;
        uint16_t out_width;

	/* blur */
	uint16_t blur_weight[BLUR_ARRAY_SIZE];
	uint16_t blur_offset[BLUR_ARRAY_SIZE];

	/* scl blur */
	uint32_t step_hor;
	uint32_t step_ver;
	int32_t lut_coef_0[SCL_BLUR_LUT_SIZE];
	uint32_t lut_coef_1[SCL_BLUR_LUT_SIZE];
	uint32_t lut_coef_2[SCL_BLUR_LUT_SIZE];
	int32_t lut_coef_3[SCL_BLUR_LUT_SIZE];

	/* noise blur */
	bool mono_mode_en;
	bool gauss_mode_en;
	uint32_t init_seed;
	uint8_t gain_strength;
	struct noise_blur_lut noise_lut;
};

#define SCL_BLUR_COEF_4_TAP_0 43
#define SCL_BLUR_COEF_4_TAP_1 64
#define SCL_DOWN_BLUR_TAP_SIZE 4

struct scl_blur_coef_00 {
	int16_t coef0[SCL_BLUR_COEF_4_TAP_0];
	int16_t coef1[SCL_BLUR_COEF_4_TAP_0];
	int16_t coef2[SCL_BLUR_COEF_4_TAP_0];
};

struct scl_blur_coef_01 {
	uint16_t coef0[SCL_BLUR_COEF_4_TAP_1];
	uint16_t coef1[SCL_BLUR_COEF_4_TAP_1];
};

struct dpu_scl_blur_4x4_cfg {
	bool enable;
	uint16_t input_width;
	uint16_t input_height;
	uint16_t output_width;
	uint16_t output_height;
	uint16_t step_hori_4x4;
	uint16_t step_vert_4x4;
	struct scl_blur_coef_00 array_coef_00;
	struct scl_blur_coef_01 array_coef_01;
	struct scl_blur_coef_01 array_coef_02;
	struct scl_blur_coef_00 array_coef_03;
};

struct dpu_scaler_down_blur_cfg {
	struct dpu_scl_blur_4x4_cfg scl_blur_00_cfg;
	struct dpu_scl_blur_4x4_cfg scl_blur_01_cfg;
};

#define DPU_CM_ARRAY_WGT_HUE_SIZE 73
#define DPU_CM_ARRAY_WGT_SAT_SIZE 33
#define DPU_CM_ARRAY_WGT_VAL_SIZE 17
#define DPU_CM_ARRAY_HUE_HUE_PTS_SIZE 19
#define DPU_CM_ARRAY_HUE_SAT_PTS_SIZE 19
#define DPU_CM_ARRAY_HUE_VAL_PTS_SIZE 19
#define DPU_CM_ARRAY_HUE_PTS_RECI_SIZE 18
#define DPU_CM_ARRAY_SAT_PTS_RECI_SIZE 18
#define DPU_CM_ARRAY_VAL_PTS_RECI_SIZE 18
#define DPU_CM_ARRAY_HUE_HUE_OFFSET_SIZE 19
#define DPU_CM_ARRAY_GAIN_SIZE 19
#define DPU_CM_ARRAY_EDGE_CTRL_PTS_SIZE 8
#define DPU_CM_ARRAY_RECIPROCAL_SIZE 7

struct dpu_cm_cfg {
	bool roi_en;
	bool memory_color_en;
	bool skin_adj_en;
	bool greenery_adj_en;
	bool sky_adj_en;
	bool hue_proc_en;
	bool sat_proc_en;
	bool val_proc_en;
	bool adaptive_enhance_en;
	bool luma_correction_en;
	bool ink_mode_en;
	bool fixed_crtl_pts;

	uint16_t roi_h_start;
	uint16_t roi_h_size;
	uint16_t roi_v_start;
	uint16_t roi_v_size;

	uint16_t skin_wgt_hue[DPU_CM_ARRAY_WGT_HUE_SIZE];
	uint16_t skin_wgt_sat[DPU_CM_ARRAY_WGT_SAT_SIZE];
	uint16_t skin_wgt_val[DPU_CM_ARRAY_WGT_VAL_SIZE];

	uint16_t greenery_wgt_hue[DPU_CM_ARRAY_WGT_HUE_SIZE];
	uint16_t greenery_wgt_sat[DPU_CM_ARRAY_WGT_SAT_SIZE];
	uint16_t greenery_wgt_val[DPU_CM_ARRAY_WGT_VAL_SIZE];

	uint16_t sky_wgt_hue[DPU_CM_ARRAY_WGT_HUE_SIZE];
	uint16_t sky_wgt_sat[DPU_CM_ARRAY_WGT_SAT_SIZE];
	uint16_t sky_wgt_val[DPU_CM_ARRAY_WGT_VAL_SIZE];

	int16_t skin_hue_offset;
	int16_t skin_val_gain;
	int16_t skin_sat_gain;

	int16_t greenery_hue_offset;
	int16_t greenery_val_gain;
	int16_t greenery_sat_gain;

	int16_t sky_hue_offset;
	int16_t sky_val_gain;
	int16_t sky_sat_gain;

	uint16_t hue_hue_pts[DPU_CM_ARRAY_HUE_HUE_PTS_SIZE];
	uint16_t hue_sat_pts[DPU_CM_ARRAY_HUE_SAT_PTS_SIZE];
	uint16_t hue_val_pts[DPU_CM_ARRAY_HUE_VAL_PTS_SIZE];

	uint32_t hue_pts_reciprocal[DPU_CM_ARRAY_HUE_PTS_RECI_SIZE];
	uint32_t sat_pts_reciprocal[DPU_CM_ARRAY_SAT_PTS_RECI_SIZE];
	uint32_t val_pts_reciprocal[DPU_CM_ARRAY_VAL_PTS_RECI_SIZE];

	int16_t hue_hue_offset[DPU_CM_ARRAY_HUE_HUE_OFFSET_SIZE];

	uint16_t sat_edge_ctrl_pts[DPU_CM_ARRAY_EDGE_CTRL_PTS_SIZE];
	int16_t hue_sat_gain_low[DPU_CM_ARRAY_GAIN_SIZE];
	int16_t hue_sat_gain_mid[DPU_CM_ARRAY_GAIN_SIZE];
	int16_t hue_sat_gain_high[DPU_CM_ARRAY_GAIN_SIZE];
	uint32_t sat_smt_reciprocal[DPU_CM_ARRAY_RECIPROCAL_SIZE];

	uint16_t val_edge_ctrl_pts[DPU_CM_ARRAY_EDGE_CTRL_PTS_SIZE];
	int16_t hue_val_gain_low[DPU_CM_ARRAY_GAIN_SIZE];
	int16_t hue_val_gain_mid[DPU_CM_ARRAY_GAIN_SIZE];
	int16_t hue_val_gain_high[DPU_CM_ARRAY_GAIN_SIZE];
	uint32_t val_smt_reciprocal[DPU_CM_ARRAY_RECIPROCAL_SIZE];

	uint8_t adaptive_mode;
	uint16_t value_mean_reciptocal;
	uint16_t value_mean;
	int16_t mean_gain;
	int16_t gain_curve[GAIN_CURVE_SIZE];
	uint16_t sat_thr_high;
	uint16_t sat_thr_low;
	uint32_t sat_thr_reciprocal;
	uint16_t luma_weight[LUMA_WEIGHT_SIZE];
	uint16_t blender;
	uint16_t ink_thr;
} __aligned(8);

#define END_OOTF_GAIN_TABLE_SIZE_V2 272
struct dpu_tm_cfg_v1 {
	bool eotf_en;
	bool gain_to_full_en;
	bool matrix_en;
	bool ootf_en;
	bool oetf_en;
	bool eetf_en;

	struct dpu_tm_transfer transfer;

	uint16_t gain_to_full;
	struct dpu_tm_matrix matrix;

	uint16_t ootf_gain_tbl[END_OOTF_GAIN_TABLE_SIZE_V2];
	uint16_t ootf_tbl_length;
	uint8_t ootf_shift_bits;
	enum dpu_tm_ootf_rgb_mode ootf_rgb_mode;
	uint16_t y_weight[END_OOTF_WEIGHT_Y_TABLE_SIZE];

	uint16_t eetf_gain_tbl[END_OOTF_GAIN_TABLE_SIZE];
	uint8_t eetf_shift_bits;
	enum dpu_tm_ootf_rgb_mode eetf_rgb_mode;
} __aligned(8);

struct dpu_pre_ltm_cfg_v1 {
	bool is_first_frame;
	uint8_t block_num_h;
	uint8_t block_num_w;
	uint16_t block_height;
	uint16_t block_width;
	uint16_t block_h_reci;
	uint16_t block_w_reci;
	uint8_t sample_h_ratio;
	uint8_t sample_w_ratio;
	uint16_t sub_frame_start_idx;
	uint16_t sub_img_width;
	uint16_t rgb_matrix[PRE_LTM_RGB_MATRIX_SIZE];
	uint16_t local_curve[PRE_LTM_LOCAL_CURVE_ARRAY_SIZE];
} __aligned(8);

struct dpu_cm_lite_cfg_v1 {
	bool luma_correction_en_lft;
	int16_t gain_curve_lft[GAIN_CURVE_SIZE];
	uint16_t luma_weight_lft[LUMA_WEIGHT_SIZE];
	uint16_t blender_lft;
	bool luma_correction_en_rgt;
	int16_t gain_curve_rgt[GAIN_CURVE_SIZE];
	uint16_t luma_weight_rgt[LUMA_WEIGHT_SIZE];
	uint16_t blender_rgt;
} __aligned(8);

#endif /* __XRING_DPU_COLOR_H__ */
