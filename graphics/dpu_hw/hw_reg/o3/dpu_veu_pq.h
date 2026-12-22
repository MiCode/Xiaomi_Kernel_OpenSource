/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_veu_pq
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 32KiB
 * GenerateDate : 2024-12-19 19:26:21
 * author/date  : 2024.9.2/haoxiaofei
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_VEU_PQ_REGIF_H__
#define __DPU_VEU_PQ_REGIF_H__

#include "dpu_scaler_8x8tap.h"
#include "dpu_de.h"
#include "dpu_scl_2d.h"

#define DPU_VEU_PQ_REG_DEFAULT_NS                               0x0000
#define DPU_VEU_PQ_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                             0 /* reg_default_ns, W1P, 1 bit */
#define DPU_VEU_PQ_REG_DEFAULT_SE                               0x0004
#define DPU_VEU_PQ_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                             0 /* reg_default_se, W1P, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_NS                                 0x000c
#define DPU_VEU_PQ_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                              0
#define DPU_VEU_PQ_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                               0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                              1
#define DPU_VEU_PQ_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                               0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                               2
#define DPU_VEU_PQ_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_SE                                 0x0010
#define DPU_VEU_PQ_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                           0
#define DPU_VEU_PQ_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                            0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                           1
#define DPU_VEU_PQ_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                            0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_VEU_PQ_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                            2
#define DPU_VEU_PQ_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                             0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_VEU_PQ_FORCE_PULSE                                  0x0014
#define DPU_VEU_PQ_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                            0 /* force_update_pulse, W1P, 1 bit */
#define DPU_VEU_PQ_FORCE_PULSE_SE                               0x0018
#define DPU_VEU_PQ_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                      0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_VEU_PQ_SECU_EN                                      0x001c
#define DPU_VEU_PQ_SECU_EN_SECU_EN_SHIFT                                           0
#define DPU_VEU_PQ_SECU_EN_SECU_EN_MASK                                            0x00000001 /* secu_en, RW, 1 bit */
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_RAW                         0x0020
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                     0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_FORCE                       0x0024
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                   0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_MASK                        0x0028
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                   0
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                    0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_STATUS                      0x002c
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT               0
#define DPU_VEU_PQ_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK                0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_VEU_PQ_LBUS_ERR_INT_ADDR                            0x0030
#define DPU_VEU_PQ_ALPHA_DISABLE                                0x0040
#define DPU_VEU_PQ_ALPHA_DISABLE_ALPHA_DISABLE_SHIFT                               0
#define DPU_VEU_PQ_ALPHA_DISABLE_ALPHA_DISABLE_MASK                                0x00000001 /* alpha_disable, RW, 1 bit */
#define DPU_VEU_PQ_PREALPHA_ENABLE                              0x0044
#define DPU_VEU_PQ_PREALPHA_ENABLE_PREALPHA_EN_SHIFT                               0
#define DPU_VEU_PQ_PREALPHA_ENABLE_PREALPHA_EN_MASK                                0x00000001 /* prealpha_en, RW, 1 bit */
#define DPU_VEU_PQ_NONPREALPHA_ENABLE                           0x0048
#define DPU_VEU_PQ_NONPREALPHA_ENABLE_NONPREALPHA_EN_SHIFT                         0
#define DPU_VEU_PQ_NONPREALPHA_ENABLE_NONPREALPHA_EN_MASK                          0x00000001 /* nonprealpha_en, RW, 1 bit */
#define DPU_VEU_PQ_R2Y_ENABLE                                   0x004c
#define DPU_VEU_PQ_R2Y_ENABLE_RGB2YUV_EN_SHIFT                                     0
#define DPU_VEU_PQ_R2Y_ENABLE_RGB2YUV_EN_MASK                                      0x00000001 /* rgb2yuv_en, RW, 1 bit */
#define DPU_VEU_PQ_Y2R_ENABLE                                   0x0050
#define DPU_VEU_PQ_Y2R_ENABLE_YUV2RGB_EN_SHIFT                                     0
#define DPU_VEU_PQ_Y2R_ENABLE_YUV2RGB_EN_MASK                                      0x00000001 /* yuv2rgb_en, RW, 1 bit */
#define DPU_VEU_PQ_CROP1_ENABLE                                 0x0054
#define DPU_VEU_PQ_CROP1_ENABLE_CROP1_EN_SHIFT                                     0
#define DPU_VEU_PQ_CROP1_ENABLE_CROP1_EN_MASK                                      0x00000001 /* crop1_en, RW, 1 bit */
#define DPU_VEU_PQ_CROP2_ENABLE                                 0x0058
#define DPU_VEU_PQ_CROP2_ENABLE_CROP2_EN_SHIFT                                     0
#define DPU_VEU_PQ_CROP2_ENABLE_CROP2_EN_MASK                                      0x00000001 /* crop2_en, RW, 1 bit */
#define DPU_VEU_PQ_VEU_DITHER_ENABLE                            0x005c
#define DPU_VEU_PQ_VEU_DITHER_ENABLE_DITHER_EN_SHIFT                               0
#define DPU_VEU_PQ_VEU_DITHER_ENABLE_DITHER_EN_MASK                                0x00000001 /* dither_en, RW, 1 bit */
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12                         0x0060
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET1_SHIFT                  0
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET1_MASK                   0x000003ff /* nonprealpha_offset1, RW, 10 bit */
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET2_SHIFT                  10
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET2_MASK                   0x000ffc00 /* nonprealpha_offset2, RW, 10 bit */
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET3_SHIFT                  20
#define DPU_VEU_PQ_NONPREALPHA_OFFSET12_NONPREALPHA_OFFSET3_MASK                   0x3ff00000 /* nonprealpha_offset3, RW, 10 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_00_01                             0x0068
#define DPU_VEU_PQ_R2Y_MATRIX_00_01_RGB2YUV_MATRIX00_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_00_01_RGB2YUV_MATRIX00_MASK                          0x0000ffff /* rgb2yuv_matrix00, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_00_01_RGB2YUV_MATRIX01_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_00_01_RGB2YUV_MATRIX01_MASK                          0xffff0000 /* rgb2yuv_matrix01, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_02_03                             0x006c
#define DPU_VEU_PQ_R2Y_MATRIX_02_03_RGB2YUV_MATRIX02_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_02_03_RGB2YUV_MATRIX02_MASK                          0x0000ffff /* rgb2yuv_matrix02, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_02_03_RGB2YUV_MATRIX03_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_02_03_RGB2YUV_MATRIX03_MASK                          0xffff0000 /* rgb2yuv_matrix03, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_10_11                             0x0070
#define DPU_VEU_PQ_R2Y_MATRIX_10_11_RGB2YUV_MATRIX10_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_10_11_RGB2YUV_MATRIX10_MASK                          0x0000ffff /* rgb2yuv_matrix10, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_10_11_RGB2YUV_MATRIX11_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_10_11_RGB2YUV_MATRIX11_MASK                          0xffff0000 /* rgb2yuv_matrix11, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_12_13                             0x0074
#define DPU_VEU_PQ_R2Y_MATRIX_12_13_RGB2YUV_MATRIX12_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_12_13_RGB2YUV_MATRIX12_MASK                          0x0000ffff /* rgb2yuv_matrix12, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_12_13_RGB2YUV_MATRIX13_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_12_13_RGB2YUV_MATRIX13_MASK                          0xffff0000 /* rgb2yuv_matrix13, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_20_21                             0x0078
#define DPU_VEU_PQ_R2Y_MATRIX_20_21_RGB2YUV_MATRIX20_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_20_21_RGB2YUV_MATRIX20_MASK                          0x0000ffff /* rgb2yuv_matrix20, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_20_21_RGB2YUV_MATRIX21_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_20_21_RGB2YUV_MATRIX21_MASK                          0xffff0000 /* rgb2yuv_matrix21, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_22_23                             0x007c
#define DPU_VEU_PQ_R2Y_MATRIX_22_23_RGB2YUV_MATRIX22_SHIFT                         0
#define DPU_VEU_PQ_R2Y_MATRIX_22_23_RGB2YUV_MATRIX22_MASK                          0x0000ffff /* rgb2yuv_matrix22, RW, 16 bit */
#define DPU_VEU_PQ_R2Y_MATRIX_22_23_RGB2YUV_MATRIX23_SHIFT                         16
#define DPU_VEU_PQ_R2Y_MATRIX_22_23_RGB2YUV_MATRIX23_MASK                          0xffff0000 /* rgb2yuv_matrix23, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_00_01                             0x0080
#define DPU_VEU_PQ_Y2R_MATRIX_00_01_YUV2RGB_MATRIX00_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_00_01_YUV2RGB_MATRIX00_MASK                          0x0000ffff /* yuv2rgb_matrix00, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_00_01_YUV2RGB_MATRIX01_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_00_01_YUV2RGB_MATRIX01_MASK                          0xffff0000 /* yuv2rgb_matrix01, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_02_03                             0x0084
#define DPU_VEU_PQ_Y2R_MATRIX_02_03_YUV2RGB_MATRIX02_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_02_03_YUV2RGB_MATRIX02_MASK                          0x0000ffff /* yuv2rgb_matrix02, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_02_03_YUV2RGB_MATRIX03_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_02_03_YUV2RGB_MATRIX03_MASK                          0xffff0000 /* yuv2rgb_matrix03, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_10_11                             0x0088
#define DPU_VEU_PQ_Y2R_MATRIX_10_11_YUV2RGB_MATRIX10_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_10_11_YUV2RGB_MATRIX10_MASK                          0x0000ffff /* yuv2rgb_matrix10, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_10_11_YUV2RGB_MATRIX11_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_10_11_YUV2RGB_MATRIX11_MASK                          0xffff0000 /* yuv2rgb_matrix11, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_12_13                             0x008c
#define DPU_VEU_PQ_Y2R_MATRIX_12_13_YUV2RGB_MATRIX12_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_12_13_YUV2RGB_MATRIX12_MASK                          0x0000ffff /* yuv2rgb_matrix12, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_12_13_YUV2RGB_MATRIX13_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_12_13_YUV2RGB_MATRIX13_MASK                          0xffff0000 /* yuv2rgb_matrix13, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_20_21                             0x0090
#define DPU_VEU_PQ_Y2R_MATRIX_20_21_YUV2RGB_MATRIX20_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_20_21_YUV2RGB_MATRIX20_MASK                          0x0000ffff /* yuv2rgb_matrix20, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_20_21_YUV2RGB_MATRIX21_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_20_21_YUV2RGB_MATRIX21_MASK                          0xffff0000 /* yuv2rgb_matrix21, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_22_23                             0x0094
#define DPU_VEU_PQ_Y2R_MATRIX_22_23_YUV2RGB_MATRIX22_SHIFT                         0
#define DPU_VEU_PQ_Y2R_MATRIX_22_23_YUV2RGB_MATRIX22_MASK                          0x0000ffff /* yuv2rgb_matrix22, RW, 16 bit */
#define DPU_VEU_PQ_Y2R_MATRIX_22_23_YUV2RGB_MATRIX23_SHIFT                         16
#define DPU_VEU_PQ_Y2R_MATRIX_22_23_YUV2RGB_MATRIX23_MASK                          0xffff0000 /* yuv2rgb_matrix23, RW, 16 bit */
#define DPU_VEU_PQ_VEU_CROP1_SIZE                               0x0098
#define DPU_VEU_PQ_VEU_CROP1_SIZE_MHSIZE_CROP1_SHIFT                               0
#define DPU_VEU_PQ_VEU_CROP1_SIZE_MHSIZE_CROP1_MASK                                0x0000ffff /* mhsize_crop1, RW, 16 bit */
#define DPU_VEU_PQ_VEU_CROP1_SIZE_MVSIZE_CROP1_SHIFT                               16
#define DPU_VEU_PQ_VEU_CROP1_SIZE_MVSIZE_CROP1_MASK                                0xffff0000 /* mvsize_crop1, RW, 16 bit */
#define DPU_VEU_PQ_CROP1_X_START_END                            0x009c
#define DPU_VEU_PQ_CROP1_X_START_END_CROP1_X_LEFT_SHIFT                            0
#define DPU_VEU_PQ_CROP1_X_START_END_CROP1_X_LEFT_MASK                             0x0000ffff /* crop1_x_left, RW, 16 bit */
#define DPU_VEU_PQ_CROP1_X_START_END_CROP1_X_RIGHT_SHIFT                           16
#define DPU_VEU_PQ_CROP1_X_START_END_CROP1_X_RIGHT_MASK                            0xffff0000 /* crop1_x_right, RW, 16 bit */
#define DPU_VEU_PQ_CROP1_Y_START_END                            0x00a0
#define DPU_VEU_PQ_CROP1_Y_START_END_CROP1_Y_TOP_SHIFT                             0
#define DPU_VEU_PQ_CROP1_Y_START_END_CROP1_Y_TOP_MASK                              0x0000ffff /* crop1_y_top, RW, 16 bit */
#define DPU_VEU_PQ_CROP1_Y_START_END_CROP1_Y_BOT_SHIFT                             16
#define DPU_VEU_PQ_CROP1_Y_START_END_CROP1_Y_BOT_MASK                              0xffff0000 /* crop1_y_bot, RW, 16 bit */
#define DPU_VEU_PQ_VEU_CROP2_SIZE                               0x00a4
#define DPU_VEU_PQ_VEU_CROP2_SIZE_MHSIZE_CROP2_SHIFT                               0
#define DPU_VEU_PQ_VEU_CROP2_SIZE_MHSIZE_CROP2_MASK                                0x0000ffff /* mhsize_crop2, RW, 16 bit */
#define DPU_VEU_PQ_VEU_CROP2_SIZE_MVSIZE_CROP2_SHIFT                               16
#define DPU_VEU_PQ_VEU_CROP2_SIZE_MVSIZE_CROP2_MASK                                0xffff0000 /* mvsize_crop2, RW, 16 bit */
#define DPU_VEU_PQ_CROP2_X_START_END                            0x00a8
#define DPU_VEU_PQ_CROP2_X_START_END_CROP2_X_LEFT_SHIFT                            0
#define DPU_VEU_PQ_CROP2_X_START_END_CROP2_X_LEFT_MASK                             0x0000ffff /* crop2_x_left, RW, 16 bit */
#define DPU_VEU_PQ_CROP2_X_START_END_CROP2_X_RIGHT_SHIFT                           16
#define DPU_VEU_PQ_CROP2_X_START_END_CROP2_X_RIGHT_MASK                            0xffff0000 /* crop2_x_right, RW, 16 bit */
#define DPU_VEU_PQ_CROP2_Y_START_END                            0x00ac
#define DPU_VEU_PQ_CROP2_Y_START_END_CROP2_Y_TOP_SHIFT                             0
#define DPU_VEU_PQ_CROP2_Y_START_END_CROP2_Y_TOP_MASK                              0x0000ffff /* crop2_y_top, RW, 16 bit */
#define DPU_VEU_PQ_CROP2_Y_START_END_CROP2_Y_BOT_SHIFT                             16
#define DPU_VEU_PQ_CROP2_Y_START_END_CROP2_Y_BOT_MASK                              0xffff0000 /* crop2_y_bot, RW, 16 bit */
#define DPU_VEU_PQ_DITHER_CTRL                                  0x00b0
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_MODE_SHIFT                                   0
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_MODE_MASK                                    0x00000001 /* dither_mode, RW, 1 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_AUTO_TEMP_SHIFT                              1
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_AUTO_TEMP_MASK                               0x00000002 /* dither_auto_temp, RW, 1 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_ROTATE_MODE_SHIFT                            2
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_ROTATE_MODE_MASK                             0x0000000c /* dither_rotate_mode, RW, 2 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH0_SHIFT                              4
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH0_MASK                               0x000000f0 /* dither_out_dpth0, RW, 4 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH1_SHIFT                              8
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH1_MASK                               0x00000f00 /* dither_out_dpth1, RW, 4 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH2_SHIFT                              12
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_OUT_DPTH2_MASK                               0x0000f000 /* dither_out_dpth2, RW, 4 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_TEMP_VALUE_SHIFT                             16
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_TEMP_VALUE_MASK                              0x007f0000 /* dither_temp_value, RW, 7 bit */
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_PATTERN_BIT_SHIFT                            23
#define DPU_VEU_PQ_DITHER_CTRL_DITHER_PATTERN_BIT_MASK                             0x03800000 /* dither_pattern_bit, RW, 3 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_00_03                         0x00b4
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP00_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP00_MASK                    0x000000ff /* dither_bayer_map00, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP01_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP01_MASK                    0x0000ff00 /* dither_bayer_map01, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP02_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP02_MASK                    0x00ff0000 /* dither_bayer_map02, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP03_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_00_03_DITHER_BAYER_MAP03_MASK                    0xff000000 /* dither_bayer_map03, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_04_07                         0x00b8
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP04_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP04_MASK                    0x000000ff /* dither_bayer_map04, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP05_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP05_MASK                    0x0000ff00 /* dither_bayer_map05, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP06_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP06_MASK                    0x00ff0000 /* dither_bayer_map06, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP07_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_04_07_DITHER_BAYER_MAP07_MASK                    0xff000000 /* dither_bayer_map07, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_10_13                         0x00bc
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP10_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP10_MASK                    0x000000ff /* dither_bayer_map10, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP11_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP11_MASK                    0x0000ff00 /* dither_bayer_map11, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP12_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP12_MASK                    0x00ff0000 /* dither_bayer_map12, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP13_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_10_13_DITHER_BAYER_MAP13_MASK                    0xff000000 /* dither_bayer_map13, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_14_17                         0x00c0
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP14_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP14_MASK                    0x000000ff /* dither_bayer_map14, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP15_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP15_MASK                    0x0000ff00 /* dither_bayer_map15, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP16_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP16_MASK                    0x00ff0000 /* dither_bayer_map16, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP17_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_14_17_DITHER_BAYER_MAP17_MASK                    0xff000000 /* dither_bayer_map17, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_20_23                         0x00c4
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP20_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP20_MASK                    0x000000ff /* dither_bayer_map20, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP21_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP21_MASK                    0x0000ff00 /* dither_bayer_map21, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP22_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP22_MASK                    0x00ff0000 /* dither_bayer_map22, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP23_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_20_23_DITHER_BAYER_MAP23_MASK                    0xff000000 /* dither_bayer_map23, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_24_27                         0x00c8
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP24_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP24_MASK                    0x000000ff /* dither_bayer_map24, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP25_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP25_MASK                    0x0000ff00 /* dither_bayer_map25, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP26_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP26_MASK                    0x00ff0000 /* dither_bayer_map26, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP27_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_24_27_DITHER_BAYER_MAP27_MASK                    0xff000000 /* dither_bayer_map27, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_30_33                         0x00cc
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP30_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP30_MASK                    0x000000ff /* dither_bayer_map30, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP31_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP31_MASK                    0x0000ff00 /* dither_bayer_map31, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP32_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP32_MASK                    0x00ff0000 /* dither_bayer_map32, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP33_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_30_33_DITHER_BAYER_MAP33_MASK                    0xff000000 /* dither_bayer_map33, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_34_37                         0x00d0
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP34_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP34_MASK                    0x000000ff /* dither_bayer_map34, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP35_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP35_MASK                    0x0000ff00 /* dither_bayer_map35, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP36_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP36_MASK                    0x00ff0000 /* dither_bayer_map36, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP37_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_34_37_DITHER_BAYER_MAP37_MASK                    0xff000000 /* dither_bayer_map37, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_40_43                         0x00d4
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP40_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP40_MASK                    0x000000ff /* dither_bayer_map40, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP41_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP41_MASK                    0x0000ff00 /* dither_bayer_map41, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP42_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP42_MASK                    0x00ff0000 /* dither_bayer_map42, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP43_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_40_43_DITHER_BAYER_MAP43_MASK                    0xff000000 /* dither_bayer_map43, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_44_47                         0x00d8
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP44_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP44_MASK                    0x000000ff /* dither_bayer_map44, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP45_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP45_MASK                    0x0000ff00 /* dither_bayer_map45, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP46_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP46_MASK                    0x00ff0000 /* dither_bayer_map46, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP47_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_44_47_DITHER_BAYER_MAP47_MASK                    0xff000000 /* dither_bayer_map47, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_50_53                         0x00dc
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP50_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP50_MASK                    0x000000ff /* dither_bayer_map50, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP51_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP51_MASK                    0x0000ff00 /* dither_bayer_map51, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP52_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP52_MASK                    0x00ff0000 /* dither_bayer_map52, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP53_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_50_53_DITHER_BAYER_MAP53_MASK                    0xff000000 /* dither_bayer_map53, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_54_57                         0x00e0
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP54_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP54_MASK                    0x000000ff /* dither_bayer_map54, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP55_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP55_MASK                    0x0000ff00 /* dither_bayer_map55, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP56_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP56_MASK                    0x00ff0000 /* dither_bayer_map56, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP57_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_54_57_DITHER_BAYER_MAP57_MASK                    0xff000000 /* dither_bayer_map57, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_60_63                         0x00e4
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP60_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP60_MASK                    0x000000ff /* dither_bayer_map60, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP61_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP61_MASK                    0x0000ff00 /* dither_bayer_map61, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP62_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP62_MASK                    0x00ff0000 /* dither_bayer_map62, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP63_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_60_63_DITHER_BAYER_MAP63_MASK                    0xff000000 /* dither_bayer_map63, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_64_67                         0x00e8
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP64_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP64_MASK                    0x000000ff /* dither_bayer_map64, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP65_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP65_MASK                    0x0000ff00 /* dither_bayer_map65, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP66_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP66_MASK                    0x00ff0000 /* dither_bayer_map66, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP67_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_64_67_DITHER_BAYER_MAP67_MASK                    0xff000000 /* dither_bayer_map67, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_70_73                         0x00ec
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP70_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP70_MASK                    0x000000ff /* dither_bayer_map70, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP71_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP71_MASK                    0x0000ff00 /* dither_bayer_map71, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP72_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP72_MASK                    0x00ff0000 /* dither_bayer_map72, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP73_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_70_73_DITHER_BAYER_MAP73_MASK                    0xff000000 /* dither_bayer_map73, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_74_77                         0x00f0
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP74_SHIFT                   0
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP74_MASK                    0x000000ff /* dither_bayer_map74, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP75_SHIFT                   8
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP75_MASK                    0x0000ff00 /* dither_bayer_map75, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP76_SHIFT                   16
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP76_MASK                    0x00ff0000 /* dither_bayer_map76, RW, 8 bit */
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP77_SHIFT                   24
#define DPU_VEU_PQ_DITHER_PATTERN_74_77_DITHER_BAYER_MAP77_MASK                    0xff000000 /* dither_bayer_map77, RW, 8 bit */
#define DPU_VEU_PQ_FMT_CVT                                      0x00f4
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A0_SHIFT                                        0
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A0_MASK                                         0x000000ff /* fmt_cvt_A0, RW, 8 bit */
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A1_SHIFT                                        8
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A1_MASK                                         0x0000ff00 /* fmt_cvt_A1, RW, 8 bit */
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A2_SHIFT                                        16
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_A2_MASK                                         0x00ff0000 /* fmt_cvt_A2, RW, 8 bit */
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_NARROW_MODE_SHIFT                               24
#define DPU_VEU_PQ_FMT_CVT_FMT_CVT_NARROW_MODE_MASK                                0x01000000 /* fmt_cvt_narrow_mode, RW, 1 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_00_01                         0x00f8
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_00_01_FMT_CVT_RGB2YUV_MATRIX00_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_00_01_FMT_CVT_RGB2YUV_MATRIX00_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix00, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_00_01_FMT_CVT_RGB2YUV_MATRIX01_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_00_01_FMT_CVT_RGB2YUV_MATRIX01_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix01, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_02_03                         0x00fc
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_02_03_FMT_CVT_RGB2YUV_MATRIX02_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_02_03_FMT_CVT_RGB2YUV_MATRIX02_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix02, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_02_03_FMT_CVT_RGB2YUV_MATRIX03_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_02_03_FMT_CVT_RGB2YUV_MATRIX03_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix03, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_10_11                         0x0100
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_10_11_FMT_CVT_RGB2YUV_MATRIX10_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_10_11_FMT_CVT_RGB2YUV_MATRIX10_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix10, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_10_11_FMT_CVT_RGB2YUV_MATRIX11_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_10_11_FMT_CVT_RGB2YUV_MATRIX11_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix11, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_12_13                         0x0104
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_12_13_FMT_CVT_RGB2YUV_MATRIX12_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_12_13_FMT_CVT_RGB2YUV_MATRIX12_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix12, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_12_13_FMT_CVT_RGB2YUV_MATRIX13_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_12_13_FMT_CVT_RGB2YUV_MATRIX13_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix13, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_20_21                         0x0108
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_20_21_FMT_CVT_RGB2YUV_MATRIX20_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_20_21_FMT_CVT_RGB2YUV_MATRIX20_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix20, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_20_21_FMT_CVT_RGB2YUV_MATRIX21_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_20_21_FMT_CVT_RGB2YUV_MATRIX21_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix21, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_22_23                         0x010c
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_22_23_FMT_CVT_RGB2YUV_MATRIX22_SHIFT             0
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_22_23_FMT_CVT_RGB2YUV_MATRIX22_MASK              0x0000ffff /* fmt_cvt_rgb2yuv_matrix22, RW, 16 bit */
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_22_23_FMT_CVT_RGB2YUV_MATRIX23_SHIFT             16
#define DPU_VEU_PQ_CVT_R2Y_MATRIX_22_23_FMT_CVT_RGB2YUV_MATRIX23_MASK              0xffff0000 /* fmt_cvt_rgb2yuv_matrix23, RW, 16 bit */
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_0_1                         0x0110
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_0_1_YUV_CVT_HOR_COEF0_SHIFT                    0
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_0_1_YUV_CVT_HOR_COEF0_MASK                     0x000003ff /* yuv_cvt_hor_coef0, RW, 10 bit */
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_0_1_YUV_CVT_HOR_COEF1_SHIFT                    16
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_0_1_YUV_CVT_HOR_COEF1_MASK                     0x03ff0000 /* yuv_cvt_hor_coef1, RW, 10 bit */
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_2                           0x0114
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_2_YUV_CVT_HOR_COEF2_SHIFT                      0
#define DPU_VEU_PQ_YUV_CVT_HOR_COEF_2_YUV_CVT_HOR_COEF2_MASK                       0x000003ff /* yuv_cvt_hor_coef2, RW, 10 bit */
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_1                        0x0118
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_1_DAT_CVT_OUT_FORMAT_SHIFT                  0
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_1_DAT_CVT_OUT_FORMAT_MASK                   0x0000001f /* dat_cvt_out_format, RW, 5 bit */
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_2                        0x011c
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_2_YUV_CVT_VER_COEF_SHIFT                    0
#define DPU_VEU_PQ_CVT_FORMAT_VER_COEF_2_YUV_CVT_VER_COEF_MASK                     0x000003ff /* yuv_cvt_ver_coef, RW, 10 bit */
#define DPU_VEU_PQ_CRC_MANAGER_EN                               0x0140
#define DPU_VEU_PQ_CRC_MANAGER_EN_CRC_CAL_EN_SHIFT                                 0
#define DPU_VEU_PQ_CRC_MANAGER_EN_CRC_CAL_EN_MASK                                  0x00000001 /* crc_cal_en, RW, 1 bit */
#define DPU_VEU_PQ_CRC_MANAGER_MUX_SEL                          0x0144
#define DPU_VEU_PQ_CRC_MANAGER_MUX_SEL_DATA_W38_4P_MUX_SEL_SHIFT                   0
#define DPU_VEU_PQ_CRC_MANAGER_MUX_SEL_DATA_W38_4P_MUX_SEL_MASK                    0x00000007 /* data_w38_4p_mux_sel, RW, 3 bit */
#define DPU_VEU_PQ_CRC_MANAGER_INIT_VALUE_LOW_32BITS            0x0148
#define DPU_VEU_PQ_CRC_MANAGER_INIT_VALUE_HIGH_32BITS           0x014c
#define DPU_VEU_PQ_CRC_MANAGER_XOR_VALUE_LOW_32BITS             0x0150
#define DPU_VEU_PQ_CRC_MANAGER_XOR_VALUE_HIGH_32BITS            0x0154
#define DPU_VEU_PQ_CRC_MANAGER_OUT_RES_LOW_32BITS               0x0158
#define DPU_VEU_PQ_CRC_MANAGER_OUT_RES_HIGH_32BITS              0x015c
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_RAW                0x0160
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_RAW_INT_SCL_1D_SCL_2D_RAW_SHIFT       0 /* int_scl_1d_scl_2d_raw, W1C, 1 bit */
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_FORCE              0x0164
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_FORCE_INT_SCL_1D_SCL_2D_RAW_SHIFT     0 /* int_scl_1d_scl_2d_raw, W1S, 1 bit */
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_MASK               0x0168
#define DPU_VEU_PQ_INT_SCL_1D_SCL_2D_IRQ_INT_STATUS             0x016c



/**
  * @union       dpu_veu_pq_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_reg_default_ns_t;
/**
  * @union       dpu_veu_pq_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_reg_default_se_t;
/**
  * @union       dpu_veu_pq_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_veu_pq_reload_en_ns_t;
/**
  * @union       dpu_veu_pq_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, 1：电平，立即更新安全寄存器，debug使用 */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, 1:每一帧reload一次安全寄存器 */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, 0：读安全的preload寄存器；\n1：读安全的shadow寄存器 */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_veu_pq_reload_en_se_t;
/**
  * @union       dpu_veu_pq_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_force_pulse_t;
/**
  * @union       dpu_veu_pq_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_force_pulse_se_t;
/**
  * @union       dpu_veu_pq_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_secu_en_t;
/**
  * @union       dpu_veu_pq_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_veu_pq_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_lbus_err_irq_int_force_t;
/**
  * @union       dpu_veu_pq_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_veu_pq_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_lbus_err_irq_int_status_t;
/**
  * @union       dpu_veu_pq_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_veu_pq_lbus_err_int_addr_t;
/**
  * @union       dpu_veu_pq_alpha_disable_t
  * @address     0x0040
  * @brief       alpha_disable signal come from top
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int alpha_disable :  1; /* RW, reset: 0x0, 0:alpha_yes  1:alpha_no(wait for rtl update) */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_alpha_disable_t;
/**
  * @union       dpu_veu_pq_prealpha_enable_t
  * @address     0x0044
  * @brief       PreAlpha IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prealpha_en :  1; /* RW, reset: 0x0, prealpha enable */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_prealpha_enable_t;
/**
  * @union       dpu_veu_pq_nonprealpha_enable_t
  * @address     0x0048
  * @brief       NonPreAlpha IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nonprealpha_en :  1; /* RW, reset: 0x0, nonprealpha enable */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_nonprealpha_enable_t;
/**
  * @union       dpu_veu_pq_r2y_enable_t
  * @address     0x004c
  * @brief       R2Y IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_en :  1; /* RW, reset: 0x0, r2y enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_r2y_enable_t;
/**
  * @union       dpu_veu_pq_y2r_enable_t
  * @address     0x0050
  * @brief       Y2R IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_en :  1; /* RW, reset: 0x0, y2r enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_y2r_enable_t;
/**
  * @union       dpu_veu_pq_crop1_enable_t
  * @address     0x0054
  * @brief       CROP1 IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop1_en   :  1; /* RW, reset: 0x0, crop1 enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_crop1_enable_t;
/**
  * @union       dpu_veu_pq_crop2_enable_t
  * @address     0x0058
  * @brief       CROP2 IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop2_en   :  1; /* RW, reset: 0x0, crop2 enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_crop2_enable_t;
/**
  * @union       dpu_veu_pq_veu_dither_enable_t
  * @address     0x005c
  * @brief       Dither IP enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_en  :  1; /* RW, reset: 0x0, dither enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_veu_dither_enable_t;
/**
  * @union       dpu_veu_pq_nonprealpha_offset12_t
  * @address     0x0060
  * @brief       NonPreAlpha offset cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nonprealpha_offset1 : 10; /* RW, reset: 0x000, 输入为YUVA时，单通道offset配置范围[0，1023]，offset1/2/3分别对应Y/U/V；\nRGBA时，offset需配置为0 */
        unsigned int nonprealpha_offset2 : 10; /* RW, reset: 0x000,  输入为YUVA时，单通道offset配置范围[0，1023]，offset1/2/3分别对应Y/U/V；\nRGBA时，offset需配置为0  */
        unsigned int nonprealpha_offset3 : 10; /* RW, reset: 0x000,  输入为YUVA时，单通道offset配置范围[0，1023]，offset1/2/3分别对应Y/U/V；\nRGBA时，offset需配置为0  */
        unsigned int reserved_0          :  2; /* NA, reserved */
    } reg;
} dpu_veu_pq_nonprealpha_offset12_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_00_01_t
  * @address     0x0068
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix00 : 16; /* RW, reset: 0x04c9, rgb2yuv_matrix00(1225) */
        unsigned int rgb2yuv_matrix01 : 16; /* RW, reset: 0x0964, rgb2yuv_matrix01(2404) */
    } reg;
} dpu_veu_pq_r2y_matrix_00_01_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_02_03_t
  * @address     0x006c
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix02 : 16; /* RW, reset: 0x01d3, rgb2yuv_matrix02(467) */
        unsigned int rgb2yuv_matrix03 : 16; /* RW, reset: 0x0000, rgb2yuv_matrix03(0) */
    } reg;
} dpu_veu_pq_r2y_matrix_02_03_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_10_11_t
  * @address     0x0070
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix10 : 16; /* RW, reset: 0xfd4d, rgb2yuv_matrix10(-691) */
        unsigned int rgb2yuv_matrix11 : 16; /* RW, reset: 0xfab3, rgb2yuv_matrix11(-1357) */
    } reg;
} dpu_veu_pq_r2y_matrix_10_11_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_12_13_t
  * @address     0x0074
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix12 : 16; /* RW, reset: 0x0800, rgb2yuv_matrix12(2048) */
        unsigned int rgb2yuv_matrix13 : 16; /* RW, reset: 0x0200, rgb2yuv_matrix13(512) */
    } reg;
} dpu_veu_pq_r2y_matrix_12_13_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_20_21_t
  * @address     0x0078
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix20 : 16; /* RW, reset: 0x0800, rgb2yuv_matrix20(2048) */
        unsigned int rgb2yuv_matrix21 : 16; /* RW, reset: 0xf94d, rgb2yuv_matrix21(-1715) */
    } reg;
} dpu_veu_pq_r2y_matrix_20_21_t;
/**
  * @union       dpu_veu_pq_r2y_matrix_22_23_t
  * @address     0x007c
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix22 : 16; /* RW, reset: 0xfeb3, rgb2yuv_matrix22(-333) */
        unsigned int rgb2yuv_matrix23 : 16; /* RW, reset: 0x0200, rgb2yuv_matrix23(512) */
    } reg;
} dpu_veu_pq_r2y_matrix_22_23_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_00_01_t
  * @address     0x0080
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix00 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix00(4096) */
        unsigned int yuv2rgb_matrix01 : 16; /* RW, reset: 0x0000, yuv2rgb_matrix01(0) */
    } reg;
} dpu_veu_pq_y2r_matrix_00_01_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_02_03_t
  * @address     0x0084
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix02 : 16; /* RW, reset: 0x1670, yuv2rgb_matrix02(5744) */
        unsigned int yuv2rgb_matrix03 : 16; /* RW, reset: 0xfd32, yuv2rgb_matrix03(-718) */
    } reg;
} dpu_veu_pq_y2r_matrix_02_03_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_10_11_t
  * @address     0x0088
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix10 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix10(4096) */
        unsigned int yuv2rgb_matrix11 : 16; /* RW, reset: 0xfa80, yuv2rgb_matrix11(-1408) */
    } reg;
} dpu_veu_pq_y2r_matrix_10_11_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_12_13_t
  * @address     0x008c
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix12 : 16; /* RW, reset: 0xf494, yuv2rgb_matrix12(-2924) */
        unsigned int yuv2rgb_matrix13 : 16; /* RW, reset: 0x021e, yuv2rgb_matrix13(542) */
    } reg;
} dpu_veu_pq_y2r_matrix_12_13_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_20_21_t
  * @address     0x0090
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix20 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix20(4096) */
        unsigned int yuv2rgb_matrix21 : 16; /* RW, reset: 0x1c5c, yuv2rgb_matrix21(7260) */
    } reg;
} dpu_veu_pq_y2r_matrix_20_21_t;
/**
  * @union       dpu_veu_pq_y2r_matrix_22_23_t
  * @address     0x0094
  * @brief       Y2R IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix22 : 16; /* RW, reset: 0x0000, yuv2rgb_matrix22(0) */
        unsigned int yuv2rgb_matrix23 : 16; /* RW, reset: 0xfc75, yuv2rgb_matrix23(-907) */
    } reg;
} dpu_veu_pq_y2r_matrix_22_23_t;
/**
  * @union       dpu_veu_pq_veu_crop1_size_t
  * @address     0x0098
  * @brief       CROP1 IP size cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mhsize_crop1 : 16; /* RW, reset: 0x0000, hsize_crop1(input) */
        unsigned int mvsize_crop1 : 16; /* RW, reset: 0x0000, vsize_crop1(input) */
    } reg;
} dpu_veu_pq_veu_crop1_size_t;
/**
  * @union       dpu_veu_pq_crop1_x_start_end_t
  * @address     0x009c
  * @brief       CROP1 IP border cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop1_x_left  : 16; /* RW, reset: 0x0000, crop1horizotal start point */
        unsigned int crop1_x_right : 16; /* RW, reset: 0x0000, crop1 horizotal end point */
    } reg;
} dpu_veu_pq_crop1_x_start_end_t;
/**
  * @union       dpu_veu_pq_crop1_y_start_end_t
  * @address     0x00a0
  * @brief       CROP1 IP border cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop1_y_top : 16; /* RW, reset: 0x0000, crop1 vertical start line */
        unsigned int crop1_y_bot : 16; /* RW, reset: 0x0000, crop1 vertical end line */
    } reg;
} dpu_veu_pq_crop1_y_start_end_t;
/**
  * @union       dpu_veu_pq_veu_crop2_size_t
  * @address     0x00a4
  * @brief       CROP2 IP size cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mhsize_crop2 : 16; /* RW, reset: 0x0000, hsize_crop2(input) */
        unsigned int mvsize_crop2 : 16; /* RW, reset: 0x0000, vsize_crop2(input) */
    } reg;
} dpu_veu_pq_veu_crop2_size_t;
/**
  * @union       dpu_veu_pq_crop2_x_start_end_t
  * @address     0x00a8
  * @brief       CROP2 IP border cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop2_x_left  : 16; /* RW, reset: 0x0000, crop2 horizotal start point */
        unsigned int crop2_x_right : 16; /* RW, reset: 0x0000, crop2 horizotal end point */
    } reg;
} dpu_veu_pq_crop2_x_start_end_t;
/**
  * @union       dpu_veu_pq_crop2_y_start_end_t
  * @address     0x00ac
  * @brief       CROP2 IP border cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop2_y_top : 16; /* RW, reset: 0x0000, crop2vertical start line */
        unsigned int crop2_y_bot : 16; /* RW, reset: 0x0000, crop2 vertical end line */
    } reg;
} dpu_veu_pq_crop2_y_start_end_t;
/**
  * @union       dpu_veu_pq_dither_ctrl_t
  * @address     0x00b0
  * @brief       Dither IP control signals cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_mode        :  1; /* RW, reset: 0x0, 0:ARM   1: pattern */
        unsigned int dither_auto_temp   :  1; /* RW, reset: 0x0, autotemp enable */
        unsigned int dither_rotate_mode :  2; /* RW, reset: 0x0,  */
        unsigned int dither_out_dpth0   :  4; /* RW, reset: 0x5, channel R output bit */
        unsigned int dither_out_dpth1   :  4; /* RW, reset: 0x6, channel G output bit */
        unsigned int dither_out_dpth2   :  4; /* RW, reset: 0x5, channel B output bit */
        unsigned int dither_temp_value  :  7; /* RW, reset: 0x00, reg change frame by frame */
        unsigned int dither_pattern_bit :  3; /* RW, reset: 0x6, Max bits in bayer map */
        unsigned int reserved_0         :  6; /* NA, reserved */
    } reg;
} dpu_veu_pq_dither_ctrl_t;
/**
  * @union       dpu_veu_pq_dither_pattern_00_03_t
  * @address     0x00b4
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map00 :  8; /* RW, reset: 0x00, dither_bayer_map00 */
        unsigned int dither_bayer_map01 :  8; /* RW, reset: 0x20, dither_bayer_map01 */
        unsigned int dither_bayer_map02 :  8; /* RW, reset: 0x08, dither_bayer_map02 */
        unsigned int dither_bayer_map03 :  8; /* RW, reset: 0x28, dither_bayer_map03 */
    } reg;
} dpu_veu_pq_dither_pattern_00_03_t;
/**
  * @union       dpu_veu_pq_dither_pattern_04_07_t
  * @address     0x00b8
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map04 :  8; /* RW, reset: 0x02, dither_bayer_map04 */
        unsigned int dither_bayer_map05 :  8; /* RW, reset: 0x22, dither_bayer_map05 */
        unsigned int dither_bayer_map06 :  8; /* RW, reset: 0x0a, dither_bayer_map06 */
        unsigned int dither_bayer_map07 :  8; /* RW, reset: 0x2a, dither_bayer_map07 */
    } reg;
} dpu_veu_pq_dither_pattern_04_07_t;
/**
  * @union       dpu_veu_pq_dither_pattern_10_13_t
  * @address     0x00bc
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map10 :  8; /* RW, reset: 0x30, dither_bayer_map10 */
        unsigned int dither_bayer_map11 :  8; /* RW, reset: 0x10, dither_bayer_map11 */
        unsigned int dither_bayer_map12 :  8; /* RW, reset: 0x38, dither_bayer_map12 */
        unsigned int dither_bayer_map13 :  8; /* RW, reset: 0x18, dither_bayer_map13 */
    } reg;
} dpu_veu_pq_dither_pattern_10_13_t;
/**
  * @union       dpu_veu_pq_dither_pattern_14_17_t
  * @address     0x00c0
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map14 :  8; /* RW, reset: 0x32, dither_bayer_map14 */
        unsigned int dither_bayer_map15 :  8; /* RW, reset: 0x12, dither_bayer_map15 */
        unsigned int dither_bayer_map16 :  8; /* RW, reset: 0x3a, dither_bayer_map16 */
        unsigned int dither_bayer_map17 :  8; /* RW, reset: 0x1a, dither_bayer_map17 */
    } reg;
} dpu_veu_pq_dither_pattern_14_17_t;
/**
  * @union       dpu_veu_pq_dither_pattern_20_23_t
  * @address     0x00c4
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map20 :  8; /* RW, reset: 0x0c, dither_bayer_map20 */
        unsigned int dither_bayer_map21 :  8; /* RW, reset: 0x2c, dither_bayer_map21 */
        unsigned int dither_bayer_map22 :  8; /* RW, reset: 0x04, dither_bayer_map22 */
        unsigned int dither_bayer_map23 :  8; /* RW, reset: 0x24, dither_bayer_map23 */
    } reg;
} dpu_veu_pq_dither_pattern_20_23_t;
/**
  * @union       dpu_veu_pq_dither_pattern_24_27_t
  * @address     0x00c8
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map24 :  8; /* RW, reset: 0x0e, dither_bayer_map24 */
        unsigned int dither_bayer_map25 :  8; /* RW, reset: 0x2e, dither_bayer_map25 */
        unsigned int dither_bayer_map26 :  8; /* RW, reset: 0x06, dither_bayer_map26 */
        unsigned int dither_bayer_map27 :  8; /* RW, reset: 0x26, dither_bayer_map27 */
    } reg;
} dpu_veu_pq_dither_pattern_24_27_t;
/**
  * @union       dpu_veu_pq_dither_pattern_30_33_t
  * @address     0x00cc
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map30 :  8; /* RW, reset: 0x3c, dither_bayer_map30 */
        unsigned int dither_bayer_map31 :  8; /* RW, reset: 0x1c, dither_bayer_map31 */
        unsigned int dither_bayer_map32 :  8; /* RW, reset: 0x34, dither_bayer_map32 */
        unsigned int dither_bayer_map33 :  8; /* RW, reset: 0x14, dither_bayer_map33 */
    } reg;
} dpu_veu_pq_dither_pattern_30_33_t;
/**
  * @union       dpu_veu_pq_dither_pattern_34_37_t
  * @address     0x00d0
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map34 :  8; /* RW, reset: 0x3e, dither_bayer_map34 */
        unsigned int dither_bayer_map35 :  8; /* RW, reset: 0x1e, dither_bayer_map35 */
        unsigned int dither_bayer_map36 :  8; /* RW, reset: 0x36, dither_bayer_map36 */
        unsigned int dither_bayer_map37 :  8; /* RW, reset: 0x16, dither_bayer_map37 */
    } reg;
} dpu_veu_pq_dither_pattern_34_37_t;
/**
  * @union       dpu_veu_pq_dither_pattern_40_43_t
  * @address     0x00d4
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map40 :  8; /* RW, reset: 0x03, dither_bayer_map40 */
        unsigned int dither_bayer_map41 :  8; /* RW, reset: 0x23, dither_bayer_map41 */
        unsigned int dither_bayer_map42 :  8; /* RW, reset: 0x0b, dither_bayer_map42 */
        unsigned int dither_bayer_map43 :  8; /* RW, reset: 0x2b, dither_bayer_map43 */
    } reg;
} dpu_veu_pq_dither_pattern_40_43_t;
/**
  * @union       dpu_veu_pq_dither_pattern_44_47_t
  * @address     0x00d8
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map44 :  8; /* RW, reset: 0x01, dither_bayer_map44 */
        unsigned int dither_bayer_map45 :  8; /* RW, reset: 0x21, dither_bayer_map45 */
        unsigned int dither_bayer_map46 :  8; /* RW, reset: 0x09, dither_bayer_map46 */
        unsigned int dither_bayer_map47 :  8; /* RW, reset: 0x29, dither_bayer_map47 */
    } reg;
} dpu_veu_pq_dither_pattern_44_47_t;
/**
  * @union       dpu_veu_pq_dither_pattern_50_53_t
  * @address     0x00dc
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map50 :  8; /* RW, reset: 0x33, dither_bayer_map50 */
        unsigned int dither_bayer_map51 :  8; /* RW, reset: 0x13, dither_bayer_map51 */
        unsigned int dither_bayer_map52 :  8; /* RW, reset: 0x3b, dither_bayer_map52 */
        unsigned int dither_bayer_map53 :  8; /* RW, reset: 0x1b, dither_bayer_map53 */
    } reg;
} dpu_veu_pq_dither_pattern_50_53_t;
/**
  * @union       dpu_veu_pq_dither_pattern_54_57_t
  * @address     0x00e0
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map54 :  8; /* RW, reset: 0x31, dither_bayer_map54 */
        unsigned int dither_bayer_map55 :  8; /* RW, reset: 0x11, dither_bayer_map55 */
        unsigned int dither_bayer_map56 :  8; /* RW, reset: 0x39, dither_bayer_map56 */
        unsigned int dither_bayer_map57 :  8; /* RW, reset: 0x19, dither_bayer_map57 */
    } reg;
} dpu_veu_pq_dither_pattern_54_57_t;
/**
  * @union       dpu_veu_pq_dither_pattern_60_63_t
  * @address     0x00e4
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map60 :  8; /* RW, reset: 0x0f, dither_bayer_map60 */
        unsigned int dither_bayer_map61 :  8; /* RW, reset: 0x2f, dither_bayer_map61 */
        unsigned int dither_bayer_map62 :  8; /* RW, reset: 0x07, dither_bayer_map62 */
        unsigned int dither_bayer_map63 :  8; /* RW, reset: 0x27, dither_bayer_map63 */
    } reg;
} dpu_veu_pq_dither_pattern_60_63_t;
/**
  * @union       dpu_veu_pq_dither_pattern_64_67_t
  * @address     0x00e8
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map64 :  8; /* RW, reset: 0x0d, dither_bayer_map64 */
        unsigned int dither_bayer_map65 :  8; /* RW, reset: 0x2d, dither_bayer_map65 */
        unsigned int dither_bayer_map66 :  8; /* RW, reset: 0x05, dither_bayer_map66 */
        unsigned int dither_bayer_map67 :  8; /* RW, reset: 0x25, dither_bayer_map67 */
    } reg;
} dpu_veu_pq_dither_pattern_64_67_t;
/**
  * @union       dpu_veu_pq_dither_pattern_70_73_t
  * @address     0x00ec
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map70 :  8; /* RW, reset: 0x3f, dither_bayer_map70 */
        unsigned int dither_bayer_map71 :  8; /* RW, reset: 0x1f, dither_bayer_map71 */
        unsigned int dither_bayer_map72 :  8; /* RW, reset: 0x37, dither_bayer_map72 */
        unsigned int dither_bayer_map73 :  8; /* RW, reset: 0x17, dither_bayer_map73 */
    } reg;
} dpu_veu_pq_dither_pattern_70_73_t;
/**
  * @union       dpu_veu_pq_dither_pattern_74_77_t
  * @address     0x00f0
  * @brief       Dither IP pattern cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map74 :  8; /* RW, reset: 0x3d, dither_bayer_map74 */
        unsigned int dither_bayer_map75 :  8; /* RW, reset: 0x1d, dither_bayer_map75 */
        unsigned int dither_bayer_map76 :  8; /* RW, reset: 0x35, dither_bayer_map76 */
        unsigned int dither_bayer_map77 :  8; /* RW, reset: 0x15, dither_bayer_map77 */
    } reg;
} dpu_veu_pq_dither_pattern_74_77_t;
/**
  * @union       dpu_veu_pq_fmt_cvt_t
  * @address     0x00f4
  * @brief       R2Y IP control signals cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_a0          :  8; /* RW, reset: 0x00,  */
        unsigned int fmt_cvt_a1          :  8; /* RW, reset: 0x00,  */
        unsigned int fmt_cvt_a2          :  8; /* RW, reset: 0x00,  */
        unsigned int fmt_cvt_narrow_mode :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0          :  7; /* NA, reserved */
    } reg;
} dpu_veu_pq_fmt_cvt_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_00_01_t
  * @address     0x00f8
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix00 : 16; /* RW, reset: 0x0367,  */
        unsigned int fmt_cvt_rgb2yuv_matrix01 : 16; /* RW, reset: 0x0b71,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_00_01_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_02_03_t
  * @address     0x00fc
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix02 : 16; /* RW, reset: 0x0128,  */
        unsigned int fmt_cvt_rgb2yuv_matrix03 : 16; /* RW, reset: 0x0000,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_02_03_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_10_11_t
  * @address     0x0100
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix10 : 16; /* RW, reset: 0xfe2b,  */
        unsigned int fmt_cvt_rgb2yuv_matrix11 : 16; /* RW, reset: 0xf9d5,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_10_11_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_12_13_t
  * @address     0x0104
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix12 : 16; /* RW, reset: 0x0800,  */
        unsigned int fmt_cvt_rgb2yuv_matrix13 : 16; /* RW, reset: 0x0080,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_12_13_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_20_21_t
  * @address     0x0108
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix20 : 16; /* RW, reset: 0x0800,  */
        unsigned int fmt_cvt_rgb2yuv_matrix21 : 16; /* RW, reset: 0xf8bc,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_20_21_t;
/**
  * @union       dpu_veu_pq_cvt_r2y_matrix_22_23_t
  * @address     0x010c
  * @brief       R2Y IP matrix cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix22 : 16; /* RW, reset: 0xff44,  */
        unsigned int fmt_cvt_rgb2yuv_matrix23 : 16; /* RW, reset: 0x0080,  */
    } reg;
} dpu_veu_pq_cvt_r2y_matrix_22_23_t;
/**
  * @union       dpu_veu_pq_yuv_cvt_hor_coef_0_1_t
  * @address     0x0110
  * @brief       yuv_cvt_hor coefficient cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv_cvt_hor_coef0 : 10; /* RW, reset: 0x020,  */
        unsigned int reserved_0        :  6; /* NA, Reserved */
        unsigned int yuv_cvt_hor_coef1 : 10; /* RW, reset: 0x060,  */
        unsigned int reserved_1        :  6; /* NA, reserved */
    } reg;
} dpu_veu_pq_yuv_cvt_hor_coef_0_1_t;
/**
  * @union       dpu_veu_pq_yuv_cvt_hor_coef_2_t
  * @address     0x0114
  * @brief       yuv_cvt_hor coefficient cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv_cvt_hor_coef2 : 10; /* RW, reset: 0x060,  */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_veu_pq_yuv_cvt_hor_coef_2_t;
/**
  * @union       dpu_veu_pq_cvt_format_ver_coef_1_t
  * @address     0x0118
  * @brief       cvt_format_ver coefficient cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dat_cvt_out_format :  5; /* RW, reset: 0x00,  */
        unsigned int reserved_0         : 27; /* NA, reserved */
    } reg;
} dpu_veu_pq_cvt_format_ver_coef_1_t;
/**
  * @union       dpu_veu_pq_cvt_format_ver_coef_2_t
  * @address     0x011c
  * @brief       cvt_format_ver coefficient cfg info
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv_cvt_ver_coef : 10; /* RW, reset: 0x080,  */
        unsigned int reserved_0       : 22; /* NA, reserved */
    } reg;
} dpu_veu_pq_cvt_format_ver_coef_2_t;
/**
  * @union       dpu_veu_pq_crc_manager_en_t
  * @address     0x0140
  * @brief       crc_manager module enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_cal_en :  1; /* RW, reset: 0x0, crc_manager module enable flag */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_veu_pq_crc_manager_en_t;
/**
  * @union       dpu_veu_pq_crc_manager_mux_sel_t
  * @address     0x0144
  * @brief       crc_manager module mux_sel ctrl flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_w38_4p_mux_sel :  3; /* RW, reset: 0x0, crc_manager module mux_sel ctrl flag;\n3'h5: prealpha input VBUS;\n3'h4: R2Y output VBUS;\n3'h3: scaler_1d_8x8 output VBUS;\n3'h2: DE output VBUS;\n3'h1: scaler_2d output VBUS;\n3'h0: crop4 output VBUS;\nother values: invalid; */
        unsigned int reserved_0          : 29; /* NA, reserved */
    } reg;
} dpu_veu_pq_crc_manager_mux_sel_t;
/**
  * @union       dpu_veu_pq_crc_manager_init_value_low_32bits_t
  * @address     0x0148
  * @brief       crc_manager module calculating initial value, low 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_4p_init_p1_p0 : 32; /* RW, reset: 0x00000000, crc_manager module calculating initial value, low 32bits */
    } reg;
} dpu_veu_pq_crc_manager_init_value_low_32bits_t;
/**
  * @union       dpu_veu_pq_crc_manager_init_value_high_32bits_t
  * @address     0x014c
  * @brief       crc_manager module calculating initial value, high 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_4p_init_p3_p2 : 32; /* RW, reset: 0x00000000, crc_manager module calculating initial value, high 32bits */
    } reg;
} dpu_veu_pq_crc_manager_init_value_high_32bits_t;
/**
  * @union       dpu_veu_pq_crc_manager_xor_value_low_32bits_t
  * @address     0x0150
  * @brief       crc_manager module calculating xor value, low 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_4p_xor_out_p1_p0 : 32; /* RW, reset: 0x00000000, crc_manager module calculating xor value, low 32bits */
    } reg;
} dpu_veu_pq_crc_manager_xor_value_low_32bits_t;
/**
  * @union       dpu_veu_pq_crc_manager_xor_value_high_32bits_t
  * @address     0x0154
  * @brief       crc_manager module calculating xor value, high 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_4p_xor_out_p3_p2 : 32; /* RW, reset: 0x00000000, crc_manager module calculating xor value, high 32bits */
    } reg;
} dpu_veu_pq_crc_manager_xor_value_high_32bits_t;
/**
  * @union       dpu_veu_pq_crc_manager_out_res_low_32bits_t
  * @address     0x0158
  * @brief       crc_manager module calculating output value, high 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_4p_p1_p0 : 32; /* RO, reset: 0x00000000, crc_manager module calculating output value, low 32bits */
    } reg;
} dpu_veu_pq_crc_manager_out_res_low_32bits_t;
/**
  * @union       dpu_veu_pq_crc_manager_out_res_high_32bits_t
  * @address     0x015c
  * @brief       crc_manager module calculating output value, high 32bits
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_4p_p3_p2 : 32; /* RO, reset: 0x00000000, crc_manager module calculating output value, high 32bits */
    } reg;
} dpu_veu_pq_crc_manager_out_res_high_32bits_t;
/**
  * @union       dpu_veu_pq_int_scl_1d_scl_2d_irq_int_raw_t
  * @address     0x0160
  * @brief       int for scl_1d and scl_2d RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_scl_1d_scl_2d_raw : 32; /* W1C, reset: 0x00000000, int for scl_1d and scl_2d: \nwhen scl_1d and scl_2d are enable at the same time, this pulse is high raw, default 0 */
    } reg;
} dpu_veu_pq_int_scl_1d_scl_2d_irq_int_raw_t;
/**
  * @union       dpu_veu_pq_int_scl_1d_scl_2d_irq_int_force_t
  * @address     0x0164
  * @brief       int for scl_1d and scl_2d RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_scl_1d_scl_2d_raw : 32; /* W1S, reset: 0x00000000, int for scl_1d and scl_2d: \nwhen scl_1d and scl_2d are enable at the same time, this pulse is high force, write 1 set, debug use */
    } reg;
} dpu_veu_pq_int_scl_1d_scl_2d_irq_int_force_t;
/**
  * @union       dpu_veu_pq_int_scl_1d_scl_2d_irq_int_mask_t
  * @address     0x0168
  * @brief       int for scl_1d and scl_2d RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_scl_1d_scl_2d_mask : 32; /* RW, reset: 0xffffffff, int for scl_1d and scl_2d: \nwhen scl_1d and scl_2d are enable at the same time, this pulse is high mask, default 1, int off */
    } reg;
} dpu_veu_pq_int_scl_1d_scl_2d_irq_int_mask_t;
/**
  * @union       dpu_veu_pq_int_scl_1d_scl_2d_irq_int_status_t
  * @address     0x016c
  * @brief       int for scl_1d and scl_2d RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_scl_1d_scl_2d_status : 32; /* RO, reset: 0x00000000, int for scl_1d and scl_2d: \nwhen scl_1d and scl_2d are enable at the same time, this pulse is high stauts default 0 */
    } reg;
} dpu_veu_pq_int_scl_1d_scl_2d_irq_int_status_t;


struct dpu_hw_veu_pq_common {
  dpu_veu_pq_reg_default_ns_t def_ns;
  dpu_veu_pq_reg_default_se_t def_se;
  dpu_veu_pq_reload_en_ns_t reload_en_ns;
  dpu_veu_pq_reload_en_se_t reload_en_se;
  dpu_veu_pq_force_pulse_t force_pulse;
  dpu_veu_pq_force_pulse_se_t force_pulse_se;
  dpu_veu_pq_secu_en_t secu_en;
};

struct dpu_hw_veu_pq_top {
  dpu_veu_pq_alpha_disable_t alpha_disable;
  dpu_veu_pq_prealpha_enable_t prealpha_enable;
  dpu_veu_pq_nonprealpha_enable_t nonprealpha_enable;
  dpu_veu_pq_r2y_enable_t r2y_enable;
  dpu_veu_pq_y2r_enable_t y2r_enable;
  dpu_veu_pq_crop1_enable_t crop1_enable;
  dpu_veu_pq_crop2_enable_t crop2_enable;
  dpu_veu_pq_veu_dither_enable_t dither_enable;
};

struct dpu_hw_veu_pq_r2y {
  dpu_veu_pq_r2y_matrix_00_01_t matrix[6];
};

struct dpu_hw_veu_pq_y2r {
  dpu_veu_pq_y2r_matrix_00_01_t matrix[6];
};

struct dpu_hw_veu_pq_crop1 {
  dpu_veu_pq_veu_crop1_size_t size;
  dpu_veu_pq_crop1_x_start_end_t x_start_end;
  dpu_veu_pq_crop1_y_start_end_t y_start_end;
};

struct dpu_hw_veu_pq_crop2 {
  dpu_veu_pq_veu_crop2_size_t size;
  dpu_veu_pq_crop2_x_start_end_t x_start_end;
  dpu_veu_pq_crop2_y_start_end_t y_start_end;
};

struct dpu_hw_veu_pq_dither {
  dpu_veu_pq_dither_ctrl_t ctrl;
  dpu_veu_pq_dither_pattern_00_03_t pattern[16];
};

struct dpu_hw_veu_pq_dat_cvt {
  dpu_veu_pq_fmt_cvt_t fmt_cvt;
  dpu_veu_pq_r2y_matrix_00_01_t matrix[6];

  dpu_veu_pq_yuv_cvt_hor_coef_0_1_t yuv_cvt_hor_coef_0_1;
  dpu_veu_pq_yuv_cvt_hor_coef_2_t yuv_cvt_hor_coef_2;
  dpu_veu_pq_cvt_format_ver_coef_1_t cvt_format_ver_coef_1;
  dpu_veu_pq_cvt_format_ver_coef_2_t cvt_format_ver_coef_2;
};

struct dpu_hw_veu_pq_crc {
  dpu_veu_pq_crc_manager_en_t en;
  dpu_veu_pq_crc_manager_mux_sel_t mux_sel;
  dpu_veu_pq_crc_manager_init_value_low_32bits_t init_value_low_32bits;
  dpu_veu_pq_crc_manager_init_value_high_32bits_t init_value_high_32bits;
  dpu_veu_pq_crc_manager_xor_value_low_32bits_t xor_value_low_32bits;
  dpu_veu_pq_crc_manager_xor_value_high_32bits_t xor_value_high_32bits;
  dpu_veu_pq_crc_manager_out_res_low_32bits_t out_res_low_32bits;
  dpu_veu_pq_crc_manager_out_res_high_32bits_t out_res_high_32bits;
};

struct dpu_hw_veu_pq_config {
  struct dpu_hw_veu_pq_common common;

  struct dpu_hw_veu_pq_top pq_top;

  dpu_veu_pq_nonprealpha_offset12_t non_prealpha;
  struct dpu_hw_veu_pq_r2y r2y;
  struct dpu_hw_veu_pq_y2r y2r;

  struct dpu_hw_veu_pq_crop1 crop1;
  struct dpu_hw_veu_pq_crop2 crop2;
  struct dpu_hw_veu_pq_dither dither;
  struct dpu_hw_veu_pq_dat_cvt dat_cvt;

  struct dpu_hw_veu_pq_crc crc_manager;

  struct dpu_hw_scaler_8x8tap_config scaler_1d;
  struct dpu_hw_scaler_2d_config scaler_2d;
  struct dpu_hw_de_config de;
};
#endif /* __DPU_VEU_PQ_REGIF_H__ */
