/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_postpipe
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:25:29
 * author/date  : 2024.8.30/maxinhua
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_POSTPIPE_REGIF_H__
#define __DPU_POSTPIPE_REGIF_H__

#define DPU_POSTPIPE_REG_DEFAULT_NS                        0x0000
#define DPU_POSTPIPE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT               0 /* reg_default_ns, W1P, 1 bit */
#define DPU_POSTPIPE_REG_DEFAULT_SE                        0x0004
#define DPU_POSTPIPE_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT               0 /* reg_default_se, W1P, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_NS                          0x000c
#define DPU_POSTPIPE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                0
#define DPU_POSTPIPE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                 0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                1
#define DPU_POSTPIPE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                 0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                 2
#define DPU_POSTPIPE_RELOAD_EN_NS_SHADOW_READ_EN_MASK                  0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_SE                          0x0010
#define DPU_POSTPIPE_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT             0
#define DPU_POSTPIPE_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK              0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT             1
#define DPU_POSTPIPE_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK              0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_POSTPIPE_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT              2
#define DPU_POSTPIPE_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK               0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_POSTPIPE_FORCE_PULSE                           0x0014
#define DPU_POSTPIPE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT              0 /* force_update_pulse, W1P, 1 bit */
#define DPU_POSTPIPE_FORCE_PULSE_SE                        0x0018
#define DPU_POSTPIPE_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT        0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_POSTPIPE_SECU_EN                               0x001c
#define DPU_POSTPIPE_SECU_EN_SECU_EN_SHIFT                             0
#define DPU_POSTPIPE_SECU_EN_SECU_EN_MASK                              0x00000001 /* secu_en, RW, 1 bit */
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_RAW                  0x0020
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT       0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_FORCE                0x0024
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT     0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_MASK                 0x0028
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT     0
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK      0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_STATUS               0x002c
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_POSTPIPE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_POSTPIPE_LBUS_ERR_INT_ADDR                     0x0030
#define DPU_POSTPIPE_POST_DITHER_LITE_EN                   0x0040
#define DPU_POSTPIPE_POST_DITHER_LITE_EN_WB_DITHER_LITER_EN_SHIFT      0
#define DPU_POSTPIPE_POST_DITHER_LITE_EN_WB_DITHER_LITER_EN_MASK       0x00000001 /* wb_dither_liter_en, RW, 1 bit */
#define DPU_POSTPIPE_POST_IN_SIZE                          0x0044
#define DPU_POSTPIPE_POST_IN_SIZE_M_INWIDTH_SHIFT                      0
#define DPU_POSTPIPE_POST_IN_SIZE_M_INWIDTH_MASK                       0x0000ffff /* m_inwidth, RW, 16 bit */
#define DPU_POSTPIPE_POST_IN_SIZE_M_INHEIGHT_SHIFT                     16
#define DPU_POSTPIPE_POST_IN_SIZE_M_INHEIGHT_MASK                      0xffff0000 /* m_inheight, RW, 16 bit */
#define DPU_POSTPIPE_POST_OUT_SIZE                         0x0048
#define DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_WIDTH_SHIFT                 0
#define DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_WIDTH_MASK                  0x0000ffff /* m_scale_width, RW, 16 bit */
#define DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_HEIGHT_SHIFT                16
#define DPU_POSTPIPE_POST_OUT_SIZE_M_SCALE_HEIGHT_MASK                 0xffff0000 /* m_scale_height, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_EN                         0x0070
#define DPU_POSTPIPE_MUL_MATRIX_EN_MUL_MARTRIX_EN_SHIFT                0
#define DPU_POSTPIPE_MUL_MATRIX_EN_MUL_MARTRIX_EN_MASK                 0x00000001 /* mul_martrix_en, RW, 1 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_0                    0x0074
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE0_SHIFT      0
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE0_MASK       0x0000ffff /* m_pendmatrix_table0, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE1_SHIFT      16
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_0_M_PENDMATRIX_TABLE1_MASK       0xffff0000 /* m_pendmatrix_table1, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_1                    0x0078
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_1_M_PENDMATRIX_TABLE2_SHIFT      0
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_1_M_PENDMATRIX_TABLE2_MASK       0x0000ffff /* m_pendmatrix_table2, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_1_M_PENDMATRIX_TABLE3_SHIFT      16
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_1_M_PENDMATRIX_TABLE3_MASK       0xffff0000 /* m_pendmatrix_table3, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_2                    0x007c
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_2_M_PENDMATRIX_TABLE4_SHIFT      0
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_2_M_PENDMATRIX_TABLE4_MASK       0x0000ffff /* m_pendmatrix_table4, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_2_M_PENDMATRIX_TABLE5_SHIFT      16
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_2_M_PENDMATRIX_TABLE5_MASK       0xffff0000 /* m_pendmatrix_table5, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_3                    0x0080
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_3_M_PENDMATRIX_TABLE6_SHIFT      0
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_3_M_PENDMATRIX_TABLE6_MASK       0x0000ffff /* m_pendmatrix_table6, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_3_M_PENDMATRIX_TABLE7_SHIFT      16
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_3_M_PENDMATRIX_TABLE7_MASK       0xffff0000 /* m_pendmatrix_table7, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_4                    0x0084
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_4_M_PENDMATRIX_TABLE8_SHIFT      0
#define DPU_POSTPIPE_MUL_MATRIX_TABLE_4_M_PENDMATRIX_TABLE8_MASK       0x0000ffff /* m_pendmatrix_table8, RW, 16 bit */
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_0                   0x0088
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET0_SHIFT    0
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET0_MASK     0x00001fff /* m_pendmatrix_offset0, RW, 13 bit */
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET1_SHIFT    13
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_0_M_PENDMATRIX_OFFSET1_MASK     0x03ffe000 /* m_pendmatrix_offset1, RW, 13 bit */
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_1                   0x008c
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_1_M_PENDMATRIX_OFFSET2_SHIFT    0
#define DPU_POSTPIPE_MUL_MATRIX_OFFSET_1_M_PENDMATRIX_OFFSET2_MASK     0x00001fff /* m_pendmatrix_offset2, RW, 13 bit */
#define DPU_POSTPIPE_Y2R_EN                                0x0090
#define DPU_POSTPIPE_Y2R_EN_Y2R_EN_SHIFT                               0
#define DPU_POSTPIPE_Y2R_EN_Y2R_EN_MASK                                0x00000001 /* y2r_en, RW, 1 bit */
#define DPU_POSTPIPE_Y2R_TABLE0                            0x00b4
#define DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX00_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX00_MASK                  0x0000ffff /* rgb2yuv_matrix00, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX01_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE0_RGB2YUV_MATRIX01_MASK                  0xffff0000 /* rgb2yuv_matrix01, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE1                            0x0098
#define DPU_POSTPIPE_Y2R_TABLE1_RGB2YUV_MATRIX02_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE1_RGB2YUV_MATRIX02_MASK                  0x0000ffff /* rgb2yuv_matrix02, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE1_RGB2YUV_MATRIX03_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE1_RGB2YUV_MATRIX03_MASK                  0xffff0000 /* rgb2yuv_matrix03, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE2                            0x009c
#define DPU_POSTPIPE_Y2R_TABLE2_RGB2YUV_MATRIX10_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE2_RGB2YUV_MATRIX10_MASK                  0x0000ffff /* rgb2yuv_matrix10, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE2_RGB2YUV_MATRIX11_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE2_RGB2YUV_MATRIX11_MASK                  0xffff0000 /* rgb2yuv_matrix11, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE3                            0x00a0
#define DPU_POSTPIPE_Y2R_TABLE3_RGB2YUV_MATRIX12_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE3_RGB2YUV_MATRIX12_MASK                  0x0000ffff /* rgb2yuv_matrix12, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE3_RGB2YUV_MATRIX13_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE3_RGB2YUV_MATRIX13_MASK                  0xffff0000 /* rgb2yuv_matrix13, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE4                            0x00a4
#define DPU_POSTPIPE_Y2R_TABLE4_RGB2YUV_MATRIX20_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE4_RGB2YUV_MATRIX20_MASK                  0x0000ffff /* rgb2yuv_matrix20, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE4_RGB2YUV_MATRIX21_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE4_RGB2YUV_MATRIX21_MASK                  0xffff0000 /* rgb2yuv_matrix21, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE5                            0x00a8
#define DPU_POSTPIPE_Y2R_TABLE5_RGB2YUV_MATRIX22_SHIFT                 0
#define DPU_POSTPIPE_Y2R_TABLE5_RGB2YUV_MATRIX22_MASK                  0x0000ffff /* rgb2yuv_matrix22, RW, 16 bit */
#define DPU_POSTPIPE_Y2R_TABLE5_RGB2YUV_MATRIX23_SHIFT                 16
#define DPU_POSTPIPE_Y2R_TABLE5_RGB2YUV_MATRIX23_MASK                  0xffff0000 /* rgb2yuv_matrix23, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_EN                                0x00b0
#define DPU_POSTPIPE_R2Y_EN_R2Y_EN_SHIFT                               0
#define DPU_POSTPIPE_R2Y_EN_R2Y_EN_MASK                                0x00000001 /* r2y_en, RW, 1 bit */
#define DPU_POSTPIPE_R2Y_TABLE0                            0x0094
#define DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX00_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX00_MASK                  0x0000ffff /* yuv2rgb_matrix00, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX01_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE0_YUV2RGB_MATRIX01_MASK                  0xffff0000 /* yuv2rgb_matrix01, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE1                            0x00b8
#define DPU_POSTPIPE_R2Y_TABLE1_YUV2RGB_MATRIX02_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE1_YUV2RGB_MATRIX02_MASK                  0x0000ffff /* yuv2rgb_matrix02, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE1_YUV2RGB_MATRIX03_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE1_YUV2RGB_MATRIX03_MASK                  0xffff0000 /* yuv2rgb_matrix03, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE2                            0x00bc
#define DPU_POSTPIPE_R2Y_TABLE2_YUV2RGB_MATRIX10_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE2_YUV2RGB_MATRIX10_MASK                  0x0000ffff /* yuv2rgb_matrix10, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE2_YUV2RGB_MATRIX11_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE2_YUV2RGB_MATRIX11_MASK                  0xffff0000 /* yuv2rgb_matrix11, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE3                            0x00c0
#define DPU_POSTPIPE_R2Y_TABLE3_YUV2RGB_MATRIX12_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE3_YUV2RGB_MATRIX12_MASK                  0x0000ffff /* yuv2rgb_matrix12, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE3_YUV2RGB_MATRIX13_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE3_YUV2RGB_MATRIX13_MASK                  0xffff0000 /* yuv2rgb_matrix13, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE4                            0x00c4
#define DPU_POSTPIPE_R2Y_TABLE4_YUV2RGB_MATRIX20_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE4_YUV2RGB_MATRIX20_MASK                  0x0000ffff /* yuv2rgb_matrix20, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE4_YUV2RGB_MATRIX21_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE4_YUV2RGB_MATRIX21_MASK                  0xffff0000 /* yuv2rgb_matrix21, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE5                            0x00c8
#define DPU_POSTPIPE_R2Y_TABLE5_YUV2RGB_MATRIX22_SHIFT                 0
#define DPU_POSTPIPE_R2Y_TABLE5_YUV2RGB_MATRIX22_MASK                  0x0000ffff /* yuv2rgb_matrix22, RW, 16 bit */
#define DPU_POSTPIPE_R2Y_TABLE5_YUV2RGB_MATRIX23_SHIFT                 16
#define DPU_POSTPIPE_R2Y_TABLE5_YUV2RGB_MATRIX23_MASK                  0xffff0000 /* yuv2rgb_matrix23, RW, 16 bit */
#define DPU_POSTPIPE_DD_CROP_EN                            0x00f0
#define DPU_POSTPIPE_DD_CROP_EN_DD_CROP_EN_SHIFT                       0
#define DPU_POSTPIPE_DD_CROP_EN_DD_CROP_EN_MASK                        0x00000001 /* dd_crop_en, RW, 1 bit */
#define DPU_POSTPIPE_DD_CROP_X                             0x00f4
#define DPU_POSTPIPE_DD_CROP_X_CROP0_X_LEFT_SHIFT                      0
#define DPU_POSTPIPE_DD_CROP_X_CROP0_X_LEFT_MASK                       0x0000ffff /* crop0_x_left, RW, 16 bit */
#define DPU_POSTPIPE_DD_CROP_X_CROP0_X_RIGHT_SHIFT                     16
#define DPU_POSTPIPE_DD_CROP_X_CROP0_X_RIGHT_MASK                      0xffff0000 /* crop0_x_right, RW, 16 bit */
#define DPU_POSTPIPE_DD_CROP_Y                             0x00f8
#define DPU_POSTPIPE_DD_CROP_Y_CROP0_Y_TOP_SHIFT                       0
#define DPU_POSTPIPE_DD_CROP_Y_CROP0_Y_TOP_MASK                        0x0000ffff /* crop0_y_top, RW, 16 bit */
#define DPU_POSTPIPE_DD_CROP_Y_CROP0_Y_BOT_SHIFT                       16
#define DPU_POSTPIPE_DD_CROP_Y_CROP0_Y_BOT_MASK                        0xffff0000 /* crop0_y_bot, RW, 16 bit */
#define DPU_POSTPIPE_DD_FORMAT                             0x00fc
#define DPU_POSTPIPE_DD_FORMAT_DD_OUT_FORMAT_SHIFT                     0
#define DPU_POSTPIPE_DD_FORMAT_DD_OUT_FORMAT_MASK                      0x00000003 /* dd_out_format, RW, 2 bit */
#define DPU_POSTPIPE_DITHER_EN                             0x0110
#define DPU_POSTPIPE_DITHER_EN_DITHER_EN_SHIFT                         0
#define DPU_POSTPIPE_DITHER_EN_DITHER_EN_MASK                          0x00000001 /* dither_en, RW, 1 bit */
#define DPU_POSTPIPE_DITHER_MODE                           0x0114
#define DPU_POSTPIPE_DITHER_MODE_DITHER_MODE_SHIFT                     0
#define DPU_POSTPIPE_DITHER_MODE_DITHER_MODE_MASK                      0x00000001 /* dither_mode, RW, 1 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_AUTO_TEMP_SHIFT                1
#define DPU_POSTPIPE_DITHER_MODE_DITHER_AUTO_TEMP_MASK                 0x00000002 /* dither_auto_temp, RW, 1 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_ROTATE_MODE_SHIFT              2
#define DPU_POSTPIPE_DITHER_MODE_DITHER_ROTATE_MODE_MASK               0x0000000c /* dither_rotate_mode, RW, 2 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH0_SHIFT                4
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH0_MASK                 0x000000f0 /* dither_out_dpth0, RW, 4 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH1_SHIFT                8
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH1_MASK                 0x00000f00 /* dither_out_dpth1, RW, 4 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH2_SHIFT                12
#define DPU_POSTPIPE_DITHER_MODE_DITHER_OUT_DPTH2_MASK                 0x0000f000 /* dither_out_dpth2, RW, 4 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_TEMP_VALUE_SHIFT               16
#define DPU_POSTPIPE_DITHER_MODE_DITHER_TEMP_VALUE_MASK                0x007f0000 /* dither_temp_value, RW, 7 bit */
#define DPU_POSTPIPE_DITHER_MODE_DITHER_PATTERN_BIT_SHIFT              23
#define DPU_POSTPIPE_DITHER_MODE_DITHER_PATTERN_BIT_MASK               0x03800000 /* dither_pattern_bit, RW, 3 bit */
#define DPU_POSTPIPE_DITHER_MAP_1                          0x0118
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP00_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP00_MASK              0x000000ff /* dither_bayer_map00, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP01_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP01_MASK              0x0000ff00 /* dither_bayer_map01, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP02_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP02_MASK              0x00ff0000 /* dither_bayer_map02, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP03_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_1_DITHER_BAYER_MAP03_MASK              0xff000000 /* dither_bayer_map03, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_2                          0x011c
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP04_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP04_MASK              0x000000ff /* dither_bayer_map04, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP05_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP05_MASK              0x0000ff00 /* dither_bayer_map05, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP06_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP06_MASK              0x00ff0000 /* dither_bayer_map06, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP07_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_2_DITHER_BAYER_MAP07_MASK              0xff000000 /* dither_bayer_map07, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_3                          0x0120
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP10_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP10_MASK              0x000000ff /* dither_bayer_map10, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP11_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP11_MASK              0x0000ff00 /* dither_bayer_map11, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP12_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP12_MASK              0x00ff0000 /* dither_bayer_map12, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP13_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_3_DITHER_BAYER_MAP13_MASK              0xff000000 /* dither_bayer_map13, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_4                          0x0124
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP14_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP14_MASK              0x000000ff /* dither_bayer_map14, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP15_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP15_MASK              0x0000ff00 /* dither_bayer_map15, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP16_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP16_MASK              0x00ff0000 /* dither_bayer_map16, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP17_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_4_DITHER_BAYER_MAP17_MASK              0xff000000 /* dither_bayer_map17, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_5                          0x0128
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP20_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP20_MASK              0x000000ff /* dither_bayer_map20, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP21_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP21_MASK              0x0000ff00 /* dither_bayer_map21, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP22_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP22_MASK              0x00ff0000 /* dither_bayer_map22, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP23_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_5_DITHER_BAYER_MAP23_MASK              0xff000000 /* dither_bayer_map23, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_6                          0x012c
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP24_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP24_MASK              0x000000ff /* dither_bayer_map24, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP25_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP25_MASK              0x0000ff00 /* dither_bayer_map25, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP26_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP26_MASK              0x00ff0000 /* dither_bayer_map26, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP27_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_6_DITHER_BAYER_MAP27_MASK              0xff000000 /* dither_bayer_map27, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_7                          0x0130
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP30_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP30_MASK              0x000000ff /* dither_bayer_map30, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP31_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP31_MASK              0x0000ff00 /* dither_bayer_map31, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP32_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP32_MASK              0x00ff0000 /* dither_bayer_map32, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP33_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_7_DITHER_BAYER_MAP33_MASK              0xff000000 /* dither_bayer_map33, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_8                          0x0134
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP34_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP34_MASK              0x000000ff /* dither_bayer_map34, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP35_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP35_MASK              0x0000ff00 /* dither_bayer_map35, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP36_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP36_MASK              0x00ff0000 /* dither_bayer_map36, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP37_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_8_DITHER_BAYER_MAP37_MASK              0xff000000 /* dither_bayer_map37, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_9                          0x0138
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP40_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP40_MASK              0x000000ff /* dither_bayer_map40, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP41_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP41_MASK              0x0000ff00 /* dither_bayer_map41, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP42_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP42_MASK              0x00ff0000 /* dither_bayer_map42, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP43_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_9_DITHER_BAYER_MAP43_MASK              0xff000000 /* dither_bayer_map43, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_A                          0x013c
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP44_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP44_MASK              0x000000ff /* dither_bayer_map44, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP45_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP45_MASK              0x0000ff00 /* dither_bayer_map45, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP46_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP46_MASK              0x00ff0000 /* dither_bayer_map46, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP47_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_A_DITHER_BAYER_MAP47_MASK              0xff000000 /* dither_bayer_map47, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_B                          0x0140
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP50_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP50_MASK              0x000000ff /* dither_bayer_map50, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP51_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP51_MASK              0x0000ff00 /* dither_bayer_map51, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP52_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP52_MASK              0x00ff0000 /* dither_bayer_map52, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP53_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_B_DITHER_BAYER_MAP53_MASK              0xff000000 /* dither_bayer_map53, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_C                          0x0144
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP54_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP54_MASK              0x000000ff /* dither_bayer_map54, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP55_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP55_MASK              0x0000ff00 /* dither_bayer_map55, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP56_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP56_MASK              0x00ff0000 /* dither_bayer_map56, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP57_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_C_DITHER_BAYER_MAP57_MASK              0xff000000 /* dither_bayer_map57, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_D                          0x0148
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP60_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP60_MASK              0x000000ff /* dither_bayer_map60, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP61_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP61_MASK              0x0000ff00 /* dither_bayer_map61, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP62_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP62_MASK              0x00ff0000 /* dither_bayer_map62, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP63_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_D_DITHER_BAYER_MAP63_MASK              0xff000000 /* dither_bayer_map63, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_E                          0x014c
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP64_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP64_MASK              0x000000ff /* dither_bayer_map64, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP65_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP65_MASK              0x0000ff00 /* dither_bayer_map65, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP66_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP66_MASK              0x00ff0000 /* dither_bayer_map66, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP67_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_E_DITHER_BAYER_MAP67_MASK              0xff000000 /* dither_bayer_map67, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_F                          0x0150
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP70_SHIFT             0
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP70_MASK              0x000000ff /* dither_bayer_map70, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP71_SHIFT             8
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP71_MASK              0x0000ff00 /* dither_bayer_map71, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP72_SHIFT             16
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP72_MASK              0x00ff0000 /* dither_bayer_map72, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP73_SHIFT             24
#define DPU_POSTPIPE_DITHER_MAP_F_DITHER_BAYER_MAP73_MASK              0xff000000 /* dither_bayer_map73, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_10                         0x0154
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP74_SHIFT            0
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP74_MASK             0x000000ff /* dither_bayer_map74, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP75_SHIFT            8
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP75_MASK             0x0000ff00 /* dither_bayer_map75, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP76_SHIFT            16
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP76_MASK             0x00ff0000 /* dither_bayer_map76, RW, 8 bit */
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP77_SHIFT            24
#define DPU_POSTPIPE_DITHER_MAP_10_DITHER_BAYER_MAP77_MASK             0xff000000 /* dither_bayer_map77, RW, 8 bit */
#define DPU_POSTPIPE_BYPASS_CTRL                           0x0160
#define DPU_POSTPIPE_BYPASS_CTRL_ACRP_BYPASS_SHIFT                     0
#define DPU_POSTPIPE_BYPASS_CTRL_ACRP_BYPASS_MASK                      0x00000001 /* ACRP_BYPASS, RW, 1 bit */
#define DPU_POSTPIPE_FRAME_SIZE                            0x0164
#define DPU_POSTPIPE_FRAME_SIZE_ACRP_FRAME_WIDTH_SHIFT                 0
#define DPU_POSTPIPE_FRAME_SIZE_ACRP_FRAME_WIDTH_MASK                  0x00001fff /* ACRP_FRAME_WIDTH, RW, 13 bit */
#define DPU_POSTPIPE_FRAME_SIZE_ACRP_FRAME_HEIGHT_SHIFT                16
#define DPU_POSTPIPE_FRAME_SIZE_ACRP_FRAME_HEIGHT_MASK                 0x1fff0000 /* ACRP_FRAME_HEIGHT, RW, 13 bit */
#define DPU_POSTPIPE_WORK_MODE                             0x0168
#define DPU_POSTPIPE_WORK_MODE_ACRP_WHITE_MODE_EN_SHIFT                0
#define DPU_POSTPIPE_WORK_MODE_ACRP_WHITE_MODE_EN_MASK                 0x00000001 /* ACRP_WHITE_MODE_EN, RW, 1 bit */
#define DPU_POSTPIPE_WORK_MODE_ACRP_SPR_POS_SHIFT                      1
#define DPU_POSTPIPE_WORK_MODE_ACRP_SPR_POS_MASK                       0x00000002 /* ACRP_SPR_POS, RW, 1 bit */
#define DPU_POSTPIPE_WORK_MODE_ACRP_WORK_MODE_SHIFT                    2
#define DPU_POSTPIPE_WORK_MODE_ACRP_WORK_MODE_MASK                     0x00000004 /* ACRP_WORK_MODE, RW, 1 bit */
#define DPU_POSTPIPE_WORK_MODE_ACRP_PIXEL_FORMAT_SHIFT                 3
#define DPU_POSTPIPE_WORK_MODE_ACRP_PIXEL_FORMAT_MASK                  0x00000008 /* ACRP_PIXEL_FORMAT, RW, 1 bit */
#define DPU_POSTPIPE_SETVAL0                               0x016c
#define DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_R_SHIFT                       0
#define DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_R_MASK                        0x00000fff /* ACRP_SETVAL_R, RW, 12 bit */
#define DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_G_SHIFT                       16
#define DPU_POSTPIPE_SETVAL0_ACRP_SETVAL_G_MASK                        0x0fff0000 /* ACRP_SETVAL_G, RW, 12 bit */
#define DPU_POSTPIPE_SETVAL1                               0x0170
#define DPU_POSTPIPE_SETVAL1_ACRP_SETVAL_B_SHIFT                       0
#define DPU_POSTPIPE_SETVAL1_ACRP_SETVAL_B_MASK                        0x00000fff /* ACRP_SETVAL_B, RW, 12 bit */
#define DPU_POSTPIPE_BS_LEN                                0x0174
#define DPU_POSTPIPE_BS_LEN_ACRP_BS_LEN_SHIFT                          0
#define DPU_POSTPIPE_BS_LEN_ACRP_BS_LEN_MASK                           0x00ffffff /* ACRP_BS_LEN, RW, 24 bit */
#define DPU_POSTPIPE_FR_CRC_EN                             0x0190
#define DPU_POSTPIPE_FR_CRC_EN_FR_CRC_EN_SHIFT                         0
#define DPU_POSTPIPE_FR_CRC_EN_FR_CRC_EN_MASK                          0x00000001 /* fr_crc_en, RW, 1 bit */
#define DPU_POSTPIPE_CRC_MANAGER_CTRL                      0x01e0
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_CRC_CAL_EN_SHIFT                 0
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_CRC_CAL_EN_MASK                  0x00000001 /* crc_cal_en, RW, 1 bit */
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_DATA_W30_2P_MUX_SEL_SHIFT        1
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_DATA_W30_2P_MUX_SEL_MASK         0x0000000e /* data_w30_2p_mux_sel, RW, 3 bit */
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_DATA_W36_2P_MUX_SEL_SHIFT        4
#define DPU_POSTPIPE_CRC_MANAGER_CTRL_DATA_W36_2P_MUX_SEL_MASK         0x00000070 /* data_w36_2p_mux_sel, RW, 3 bit */
#define DPU_POSTPIPE_CRC_MANAGER_30_2P_INIT                0x01e4
#define DPU_POSTPIPE_CRC_MANAGER_30_2P_XOR_OUT             0x01e8
#define DPU_POSTPIPE_CRC_MANAGER_36_2P_INIT                0x01ec
#define DPU_POSTPIPE_CRC_MANAGER_36_2P_XOR_OUT             0x01f0
#define DPU_POSTPIPE_CRC_MANAGER_30_OUT_2P                 0x01f4
#define DPU_POSTPIPE_CRC_MANAGER_36_OUT_2P                 0x01f8
#define DPU_POSTPIPE_POSTPIPE_INT_INT_RAW                  0x0200
#define DPU_POSTPIPE_POSTPIPE_INT_INT_RAW_POSTPIPE_IRQ_RAW_SHIFT       0 /* postpipe_irq_raw, W1C, 1 bit */
#define DPU_POSTPIPE_POSTPIPE_INT_INT_FORCE                0x0204
#define DPU_POSTPIPE_POSTPIPE_INT_INT_FORCE_POSTPIPE_IRQ_RAW_SHIFT     0 /* postpipe_irq_raw, W1S, 1 bit */
#define DPU_POSTPIPE_POSTPIPE_INT_INT_MASK                 0x0208
#define DPU_POSTPIPE_POSTPIPE_INT_INT_STATUS               0x020c
#define DPU_POSTPIPE_POSTPIPE_DEBUG_INFO                   0x0210
#define DPU_POSTPIPE_POSTPIPE_DEBUG_INFO_DITHER_IN_PIX_CNT_SHIFT       0
#define DPU_POSTPIPE_POSTPIPE_DEBUG_INFO_DITHER_IN_PIX_CNT_MASK        0x0000ffff /* dither_in_pix_cnt, RO, 16 bit */
#define DPU_POSTPIPE_POSTPIPE_DEBUG_INFO_DITHER_IN_LN_CNT_SHIFT        16
#define DPU_POSTPIPE_POSTPIPE_DEBUG_INFO_DITHER_IN_LN_CNT_MASK         0xffff0000 /* dither_in_ln_cnt, RO, 16 bit */


/* part 'FR_CRC_CTRL' declare --> */
#define FR_CRC_CTRL_BASE_0  0x194
#define FR_CRC_CTRL_BASE_1  0x198
#define FR_CRC_CTRL_BASE_2  0x19c
#define FR_CRC_CTRL_BASE_3  0x1a0
/* part 'FR_CRC_CTRL' defines */
#define DPU_POSTPIPE_FR_CRC_CTRL_0(base)              base + 0x00
#define DPU_POSTPIPE_FR_CRC_CTRL_0_M_PCRCINIT_0_SHIFT 0
#define DPU_POSTPIPE_FR_CRC_CTRL_0_M_PCRCINIT_0_MASK  0x0000ffff /* m_pcrcinit_0, RW, 16 bit */
#define DPU_POSTPIPE_FR_CRC_CTRL_0_M_PXOROUT_0_SHIFT 16
#define DPU_POSTPIPE_FR_CRC_CTRL_0_M_PXOROUT_0_MASK  0xffff0000 /* m_pXorout_0, RW, 16 bit */
/* <--- part 'FR_CRC_CTRL' declare */

/* part 'FR_CRC_OUT' declare --> */
#define FR_CRC_OUT_BASE_0  0x1a4
#define FR_CRC_OUT_BASE_1  0x1a8
#define FR_CRC_OUT_BASE_2  0x1ac
#define FR_CRC_OUT_BASE_3  0x1b0
/* part 'FR_CRC_OUT' defines */
#define DPU_POSTPIPE_FR_CRC_OUT_0(base)              base + 0x00
/* <--- part 'FR_CRC_OUT' declare */

/* part 'FR_CRC_ROI_XY' declare --> */
#define FR_CRC_ROI_XY_BASE_0  0x1b4
#define FR_CRC_ROI_XY_BASE_1  0x1b8
#define FR_CRC_ROI_XY_BASE_2  0x1bc
#define FR_CRC_ROI_XY_BASE_3  0x1c0
/* part 'FR_CRC_ROI_XY' defines */
#define DPU_POSTPIPE_FR_CRC_ROI_XY_0(base)              base + 0x00
#define DPU_POSTPIPE_FR_CRC_ROI_XY_0_ROI_Y_0_SHIFT   0
#define DPU_POSTPIPE_FR_CRC_ROI_XY_0_ROI_Y_0_MASK    0x00001fff /* roi_y_0, RW, 13 bit */
#define DPU_POSTPIPE_FR_CRC_ROI_XY_0_ROI_X_0_SHIFT   16
#define DPU_POSTPIPE_FR_CRC_ROI_XY_0_ROI_X_0_MASK    0x1fff0000 /* roi_x_0, RW, 13 bit */
/* <--- part 'FR_CRC_ROI_XY' declare */

/* part 'FR_CRC_ROI_SIZE' declare --> */
#define FR_CRC_ROI_SIZE_BASE_0  0x1c4
#define FR_CRC_ROI_SIZE_BASE_1  0x1c8
#define FR_CRC_ROI_SIZE_BASE_2  0x1cc
#define FR_CRC_ROI_SIZE_BASE_3  0x1d0
/* part 'FR_CRC_ROI_SIZE' defines */
#define DPU_POSTPIPE_FR_CRC_ROI_SIZE_0(base)              base + 0x00
#define DPU_POSTPIPE_FR_CRC_ROI_SIZE_0_ROI_W_0_SHIFT   0
#define DPU_POSTPIPE_FR_CRC_ROI_SIZE_0_ROI_W_0_MASK    0x00001fff /* roi_w_0, RW, 13 bit */
#define DPU_POSTPIPE_FR_CRC_ROI_SIZE_0_ROI_H_0_SHIFT   16
#define DPU_POSTPIPE_FR_CRC_ROI_SIZE_0_ROI_H_0_MASK    0x1fff0000 /* roi_h_0, RW, 13 bit */
/* <--- part 'FR_CRC_ROI_SIZE' declare */


/**
  * @union       dpu_postpipe_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_reg_default_ns_t;
/**
  * @union       dpu_postpipe_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_reg_default_se_t;
/**
  * @union       dpu_postpipe_reload_en_ns_t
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
} dpu_postpipe_reload_en_ns_t;
/**
  * @union       dpu_postpipe_reload_en_se_t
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
} dpu_postpipe_reload_en_se_t;
/**
  * @union       dpu_postpipe_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_force_pulse_t;
/**
  * @union       dpu_postpipe_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_force_pulse_se_t;
/**
  * @union       dpu_postpipe_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_secu_en_t;
/**
  * @union       dpu_postpipe_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_postpipe_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_lbus_err_irq_int_force_t;
/**
  * @union       dpu_postpipe_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_postpipe_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_lbus_err_irq_int_status_t;
/**
  * @union       dpu_postpipe_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_postpipe_lbus_err_int_addr_t;
/**
  * @union       dpu_postpipe_post_dither_lite_en_t
  * @address     0x0040
  * @brief       DITHER_LITE使能，配置只在PQ0通路生效
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_liter_en :  1; /* RW, reset: 0x0, DITHER_LITE使能，配置只在PQ0通路生效 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_post_dither_lite_en_t;
/**
  * @union       dpu_postpipe_post_in_size_t
  * @address     0x0044
  * @brief       PQ输入图像尺寸
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_inwidth  : 16; /* RW, reset: 0x0000, PQ输入图像尺寸宽度，配置限制见软件使用说明书 */
        unsigned int m_inheight : 16; /* RW, reset: 0x0000, PQ输入图像尺寸高度，配置限制见软件使用说明书 */
    } reg;
} dpu_postpipe_post_in_size_t;
/**
  * @union       dpu_postpipe_post_out_size_t
  * @address     0x0048
  * @brief       PQ输出图像尺寸（即PQ0sclaer输出尺寸，其他配置为输入尺寸）
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_scale_width  : 16; /* RW, reset: 0x0000, PQ输出图像尺寸宽度（即PQ0sclaer输出尺寸，其他配置为输入尺寸），配置限制见软件使用说明书 */
        unsigned int m_scale_height : 16; /* RW, reset: 0x0000, PQ输出图像尺寸高度（即PQ0sclaer输出尺寸，其他配置为输入尺寸），配置限制见软件使用说明书 */
    } reg;
} dpu_postpipe_post_out_size_t;
/**
  * @union       dpu_postpipe_mul_matrix_en_t
  * @address     0x0070
  * @brief       MUL_MATRIX IP开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mul_martrix_en :  1; /* RW, reset: 0x0, MUL_MATRIX 矩阵系数 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_mul_matrix_en_t;
/**
  * @union       dpu_postpipe_mul_matrix_table_0_t
  * @address     0x0074
  * @brief       MUL_MATRIX 矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_table0 : 16; /* RW, reset: 0x1000, MUL_MATRIX 矩阵系数 */
        unsigned int m_pendmatrix_table1 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
    } reg;
} dpu_postpipe_mul_matrix_table_0_t;
/**
  * @union       dpu_postpipe_mul_matrix_table_1_t
  * @address     0x0078
  * @brief       MUL_MATRIX 矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_table2 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
        unsigned int m_pendmatrix_table3 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
    } reg;
} dpu_postpipe_mul_matrix_table_1_t;
/**
  * @union       dpu_postpipe_mul_matrix_table_2_t
  * @address     0x007c
  * @brief       MUL_MATRIX 矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_table4 : 16; /* RW, reset: 0x1000, MUL_MATRIX 矩阵系数 */
        unsigned int m_pendmatrix_table5 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
    } reg;
} dpu_postpipe_mul_matrix_table_2_t;
/**
  * @union       dpu_postpipe_mul_matrix_table_3_t
  * @address     0x0080
  * @brief       MUL_MATRIX 矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_table6 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
        unsigned int m_pendmatrix_table7 : 16; /* RW, reset: 0x0000, MUL_MATRIX 矩阵系数 */
    } reg;
} dpu_postpipe_mul_matrix_table_3_t;
/**
  * @union       dpu_postpipe_mul_matrix_table_4_t
  * @address     0x0084
  * @brief       MUL_MATRIX 矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_table8 : 16; /* RW, reset: 0x1000, MUL_MATRIX 矩阵系数 */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_postpipe_mul_matrix_table_4_t;
/**
  * @union       dpu_postpipe_mul_matrix_offset_0_t
  * @address     0x0088
  * @brief       MUL_MATRIX 偏置系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_offset0 : 13; /* RW, reset: 0x0000, End Matrix offset */
        unsigned int m_pendmatrix_offset1 : 13; /* RW, reset: 0x0000, End Matrix offset */
        unsigned int reserved_0           :  6; /* NA, reserved */
    } reg;
} dpu_postpipe_mul_matrix_offset_0_t;
/**
  * @union       dpu_postpipe_mul_matrix_offset_1_t
  * @address     0x008c
  * @brief       MUL_MATRIX 偏置系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pendmatrix_offset2 : 13; /* RW, reset: 0x0000, End Matrix offset */
        unsigned int reserved_0           : 19; /* NA, reserved */
    } reg;
} dpu_postpipe_mul_matrix_offset_1_t;
/**
  * @union       dpu_postpipe_y2r_en_t
  * @address     0x0090
  * @brief       Y2R IP开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int y2r_en     :  1; /* RW, reset: 0x0, Y2R IP开关使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_y2r_en_t;
/**
  * @union       dpu_postpipe_y2r_table0_t
  * @address     0x0094
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix00 : 16; /* RW, reset: 0x04c9, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix01 : 16; /* RW, reset: 0x0964, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table0_t;
/**
  * @union       dpu_postpipe_y2r_table1_t
  * @address     0x0098
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix02 : 16; /* RW, reset: 0x01d3, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix03 : 16; /* RW, reset: 0x0000, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table1_t;
/**
  * @union       dpu_postpipe_y2r_table2_t
  * @address     0x009c
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix10 : 16; /* RW, reset: 0xfd4d, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix11 : 16; /* RW, reset: 0xfab3, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table2_t;
/**
  * @union       dpu_postpipe_y2r_table3_t
  * @address     0x00a0
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix12 : 16; /* RW, reset: 0x0800, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix13 : 16; /* RW, reset: 0x0200, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table3_t;
/**
  * @union       dpu_postpipe_y2r_table4_t
  * @address     0x00a4
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix20 : 16; /* RW, reset: 0x0800, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix21 : 16; /* RW, reset: 0xf94d, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table4_t;
/**
  * @union       dpu_postpipe_y2r_table5_t
  * @address     0x00a8
  * @brief       Y2R 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix22 : 16; /* RW, reset: 0xfeb3, Y2R 系数矩阵 */
        unsigned int rgb2yuv_matrix23 : 16; /* RW, reset: 0x0200, Y2R 系数矩阵 */
    } reg;
} dpu_postpipe_y2r_table5_t;
/**
  * @union       dpu_postpipe_r2y_en_t
  * @address     0x00b0
  * @brief       R2Y IP开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int r2y_en     :  1; /* RW, reset: 0x0, R2Y IP开关使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_r2y_en_t;
/**
  * @union       dpu_postpipe_r2y_table0_t
  * @address     0x00b4
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix00 : 16; /* RW, reset: 0x1000, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix01 : 16; /* RW, reset: 0x0000, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table0_t;
/**
  * @union       dpu_postpipe_r2y_table1_t
  * @address     0x00b8
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix02 : 16; /* RW, reset: 0x1670, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix03 : 16; /* RW, reset: 0xfd32, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table1_t;
/**
  * @union       dpu_postpipe_r2y_table2_t
  * @address     0x00bc
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix10 : 16; /* RW, reset: 0x1000, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix11 : 16; /* RW, reset: 0xfa80, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table2_t;
/**
  * @union       dpu_postpipe_r2y_table3_t
  * @address     0x00c0
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix12 : 16; /* RW, reset: 0xf494, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix13 : 16; /* RW, reset: 0x021e, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table3_t;
/**
  * @union       dpu_postpipe_r2y_table4_t
  * @address     0x00c4
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix20 : 16; /* RW, reset: 0x1000, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix21 : 16; /* RW, reset: 0x1c5c, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table4_t;
/**
  * @union       dpu_postpipe_r2y_table5_t
  * @address     0x00c8
  * @brief       R2Y 系数矩阵
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix22 : 16; /* RW, reset: 0x0000, R2Y 系数矩阵 */
        unsigned int yuv2rgb_matrix23 : 16; /* RW, reset: 0xfc75, R2Y 系数矩阵 */
    } reg;
} dpu_postpipe_r2y_table5_t;
/**
  * @union       dpu_postpipe_dd_crop_en_t
  * @address     0x00f0
  * @brief       DD_CROP IP开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dd_crop_en :  1; /* RW, reset: 0x0, DD_CROP IP开关使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_dd_crop_en_t;
/**
  * @union       dpu_postpipe_dd_crop_x_t
  * @address     0x00f4
  * @brief       DD_CROP 横向坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop0_x_left  : 16; /* RW, reset: 0x0000, crop0 horizotal start point */
        unsigned int crop0_x_right : 16; /* RW, reset: 0x00ef, crop0 horizotal end point */
    } reg;
} dpu_postpipe_dd_crop_x_t;
/**
  * @union       dpu_postpipe_dd_crop_y_t
  * @address     0x00f8
  * @brief       DD_CROP 纵向坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop0_y_top : 16; /* RW, reset: 0x0000, crop0 vertical start line */
        unsigned int crop0_y_bot : 16; /* RW, reset: 0x00ef, crop0 vertical end line */
    } reg;
} dpu_postpipe_dd_crop_y_t;
/**
  * @union       dpu_postpipe_dd_format_t
  * @address     0x00fc
  * @brief       DD回写format
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dd_out_format :  2; /* RW, reset: 0x0, 0:RGB10\n1:RGB8\n2:YUV10\n3:YUV8 */
        unsigned int reserved_0    : 30; /* NA, reserved */
    } reg;
} dpu_postpipe_dd_format_t;
/**
  * @union       dpu_postpipe_dither_en_t
  * @address     0x0110
  * @brief       DITHER IP开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_en  :  1; /* RW, reset: 0x0, dither使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_dither_en_t;
/**
  * @union       dpu_postpipe_dither_mode_t
  * @address     0x0114
  * @brief       DITHER 模式选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_mode        :  1; /* RW, reset: 0x0, 0：误差扩散模式；1：order pattern模式 */
        unsigned int dither_auto_temp   :  1; /* RW, reset: 0x0, 自动temporalvalue使能 */
        unsigned int dither_rotate_mode :  2; /* RW, reset: 0x0, 旋转模式 */
        unsigned int dither_out_dpth0   :  4; /* RW, reset: 0x5, dither输出位宽0 */
        unsigned int dither_out_dpth1   :  4; /* RW, reset: 0x6, dither输出位宽1 */
        unsigned int dither_out_dpth2   :  4; /* RW, reset: 0x5, dither输出位宽2 */
        unsigned int dither_temp_value  :  7; /* RW, reset: 0x00, 像素整体偏移值 */
        unsigned int dither_pattern_bit :  3; /* RW, reset: 0x6, bytermap的最大Bit位 */
        unsigned int reserved_0         :  6; /* NA, reserved */
    } reg;
} dpu_postpipe_dither_mode_t;
/**
  * @union       dpu_postpipe_dither_map_1_t
  * @address     0x0118
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map00 :  8; /* RW, reset: 0x00, pattern表 */
        unsigned int dither_bayer_map01 :  8; /* RW, reset: 0x20, pattern表 */
        unsigned int dither_bayer_map02 :  8; /* RW, reset: 0x08, pattern表 */
        unsigned int dither_bayer_map03 :  8; /* RW, reset: 0x28, pattern表 */
    } reg;
} dpu_postpipe_dither_map_1_t;
/**
  * @union       dpu_postpipe_dither_map_2_t
  * @address     0x011c
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map04 :  8; /* RW, reset: 0x02, pattern表 */
        unsigned int dither_bayer_map05 :  8; /* RW, reset: 0x22, pattern表 */
        unsigned int dither_bayer_map06 :  8; /* RW, reset: 0x0a, pattern表 */
        unsigned int dither_bayer_map07 :  8; /* RW, reset: 0x2a, pattern表 */
    } reg;
} dpu_postpipe_dither_map_2_t;
/**
  * @union       dpu_postpipe_dither_map_3_t
  * @address     0x0120
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map10 :  8; /* RW, reset: 0x30, pattern表 */
        unsigned int dither_bayer_map11 :  8; /* RW, reset: 0x10, pattern表 */
        unsigned int dither_bayer_map12 :  8; /* RW, reset: 0x38, pattern表 */
        unsigned int dither_bayer_map13 :  8; /* RW, reset: 0x18, pattern表 */
    } reg;
} dpu_postpipe_dither_map_3_t;
/**
  * @union       dpu_postpipe_dither_map_4_t
  * @address     0x0124
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map14 :  8; /* RW, reset: 0x32, pattern表 */
        unsigned int dither_bayer_map15 :  8; /* RW, reset: 0x12, pattern表 */
        unsigned int dither_bayer_map16 :  8; /* RW, reset: 0x3a, pattern表 */
        unsigned int dither_bayer_map17 :  8; /* RW, reset: 0x1a, pattern表 */
    } reg;
} dpu_postpipe_dither_map_4_t;
/**
  * @union       dpu_postpipe_dither_map_5_t
  * @address     0x0128
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map20 :  8; /* RW, reset: 0x0c, pattern表 */
        unsigned int dither_bayer_map21 :  8; /* RW, reset: 0x2c, pattern表 */
        unsigned int dither_bayer_map22 :  8; /* RW, reset: 0x04, pattern表 */
        unsigned int dither_bayer_map23 :  8; /* RW, reset: 0x24, pattern表 */
    } reg;
} dpu_postpipe_dither_map_5_t;
/**
  * @union       dpu_postpipe_dither_map_6_t
  * @address     0x012c
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map24 :  8; /* RW, reset: 0x0e, pattern表 */
        unsigned int dither_bayer_map25 :  8; /* RW, reset: 0x2e, pattern表 */
        unsigned int dither_bayer_map26 :  8; /* RW, reset: 0x06, pattern表 */
        unsigned int dither_bayer_map27 :  8; /* RW, reset: 0x26, pattern表 */
    } reg;
} dpu_postpipe_dither_map_6_t;
/**
  * @union       dpu_postpipe_dither_map_7_t
  * @address     0x0130
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map30 :  8; /* RW, reset: 0x3c, pattern表 */
        unsigned int dither_bayer_map31 :  8; /* RW, reset: 0x1c, pattern表 */
        unsigned int dither_bayer_map32 :  8; /* RW, reset: 0x34, pattern表 */
        unsigned int dither_bayer_map33 :  8; /* RW, reset: 0x14, pattern表 */
    } reg;
} dpu_postpipe_dither_map_7_t;
/**
  * @union       dpu_postpipe_dither_map_8_t
  * @address     0x0134
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map34 :  8; /* RW, reset: 0x3e, pattern表 */
        unsigned int dither_bayer_map35 :  8; /* RW, reset: 0x1e, pattern表 */
        unsigned int dither_bayer_map36 :  8; /* RW, reset: 0x36, pattern表 */
        unsigned int dither_bayer_map37 :  8; /* RW, reset: 0x16, pattern表 */
    } reg;
} dpu_postpipe_dither_map_8_t;
/**
  * @union       dpu_postpipe_dither_map_9_t
  * @address     0x0138
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map40 :  8; /* RW, reset: 0x03, pattern表 */
        unsigned int dither_bayer_map41 :  8; /* RW, reset: 0x23, pattern表 */
        unsigned int dither_bayer_map42 :  8; /* RW, reset: 0x0b, pattern表 */
        unsigned int dither_bayer_map43 :  8; /* RW, reset: 0x2b, pattern表 */
    } reg;
} dpu_postpipe_dither_map_9_t;
/**
  * @union       dpu_postpipe_dither_map_a_t
  * @address     0x013c
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map44 :  8; /* RW, reset: 0x01, pattern表 */
        unsigned int dither_bayer_map45 :  8; /* RW, reset: 0x21, pattern表 */
        unsigned int dither_bayer_map46 :  8; /* RW, reset: 0x09, pattern表 */
        unsigned int dither_bayer_map47 :  8; /* RW, reset: 0x29, pattern表 */
    } reg;
} dpu_postpipe_dither_map_a_t;
/**
  * @union       dpu_postpipe_dither_map_b_t
  * @address     0x0140
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map50 :  8; /* RW, reset: 0x33, pattern表 */
        unsigned int dither_bayer_map51 :  8; /* RW, reset: 0x13, pattern表 */
        unsigned int dither_bayer_map52 :  8; /* RW, reset: 0x3b, pattern表 */
        unsigned int dither_bayer_map53 :  8; /* RW, reset: 0x1b, pattern表 */
    } reg;
} dpu_postpipe_dither_map_b_t;
/**
  * @union       dpu_postpipe_dither_map_c_t
  * @address     0x0144
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map54 :  8; /* RW, reset: 0x31, pattern表 */
        unsigned int dither_bayer_map55 :  8; /* RW, reset: 0x11, pattern表 */
        unsigned int dither_bayer_map56 :  8; /* RW, reset: 0x39, pattern表 */
        unsigned int dither_bayer_map57 :  8; /* RW, reset: 0x19, pattern表 */
    } reg;
} dpu_postpipe_dither_map_c_t;
/**
  * @union       dpu_postpipe_dither_map_d_t
  * @address     0x0148
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map60 :  8; /* RW, reset: 0x0f, pattern表 */
        unsigned int dither_bayer_map61 :  8; /* RW, reset: 0x2f, pattern表 */
        unsigned int dither_bayer_map62 :  8; /* RW, reset: 0x07, pattern表 */
        unsigned int dither_bayer_map63 :  8; /* RW, reset: 0x27, pattern表 */
    } reg;
} dpu_postpipe_dither_map_d_t;
/**
  * @union       dpu_postpipe_dither_map_e_t
  * @address     0x014c
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map64 :  8; /* RW, reset: 0x0d, pattern表 */
        unsigned int dither_bayer_map65 :  8; /* RW, reset: 0x2d, pattern表 */
        unsigned int dither_bayer_map66 :  8; /* RW, reset: 0x05, pattern表 */
        unsigned int dither_bayer_map67 :  8; /* RW, reset: 0x25, pattern表 */
    } reg;
} dpu_postpipe_dither_map_e_t;
/**
  * @union       dpu_postpipe_dither_map_f_t
  * @address     0x0150
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map70 :  8; /* RW, reset: 0x3f, pattern表 */
        unsigned int dither_bayer_map71 :  8; /* RW, reset: 0x1f, pattern表 */
        unsigned int dither_bayer_map72 :  8; /* RW, reset: 0x37, pattern表 */
        unsigned int dither_bayer_map73 :  8; /* RW, reset: 0x17, pattern表 */
    } reg;
} dpu_postpipe_dither_map_f_t;
/**
  * @union       dpu_postpipe_dither_map_10_t
  * @address     0x0154
  * @brief       DITHER BAYER LUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_bayer_map74 :  8; /* RW, reset: 0x3d, pattern表 */
        unsigned int dither_bayer_map75 :  8; /* RW, reset: 0x1d, pattern表 */
        unsigned int dither_bayer_map76 :  8; /* RW, reset: 0x35, pattern表 */
        unsigned int dither_bayer_map77 :  8; /* RW, reset: 0x15, pattern表 */
    } reg;
} dpu_postpipe_dither_map_10_t;
/**
  * @union       dpu_postpipe_bypass_ctrl_t
  * @address     0x0160
  * @brief       rc bypss/enable control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bypass :  1; /* RW, reset: 0x1, RC bypass\n1'b0 : enable \n1'b1 : bypass */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_bypass_ctrl_t;
/**
  * @union       dpu_postpipe_frame_size_t
  * @address     0x0164
  * @brief       rc frame width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_frame_width  : 13; /* RW, reset: 0x0000, Frame Width */
        unsigned int reserved_0        :  3; /* NA, Reserved */
        unsigned int acrp_frame_height : 13; /* RW, reset: 0x0000, Frame Height */
        unsigned int reserved_1        :  3; /* NA, reserved */
    } reg;
} dpu_postpipe_frame_size_t;
/**
  * @union       dpu_postpipe_work_mode_t
  * @address     0x0168
  * @brief       rc work mode select
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_white_mode_en :  1; /* RW, reset: 0x1, RC white mode enable\n1'b0 ：color mode(RGB三分量的blending系数不同)\n1'b1   ：white mode(RGB三分量的blending系数相同)\n注：ACRP_WHITE_MODE_EN在通路0下默认为0，在通路1下可配0或者1 */
        unsigned int acrp_spr_pos       :  1; /* RW, reset: 0x1, RC 数据通路选择\n1'b0: spr+rc(通路0：先做spr再做rc)\n1'b1: rc+spr(通路1：先做rc再做apr)(O3 只使用通路1)\n(O3不配置) */
        unsigned int acrp_work_mode     :  1; /* RW, reset: 0x0, RC  圆角区处理模式选择\n1’b0 ：bypass mode(对圆角不进行处理)\n1'b1 ：set value mode(对圆角用set_value进行处理) */
        unsigned int acrp_pixel_format  :  1; /* RW, reset: 0x0, RC 数据格式选择\n1'b0 ：delta rgb(通路0)/real rgb(通路1)\n1'b1 ：rgbg(通路0)\n注：REG_ACRP_PIXEL_FORMAT在通路0下可以取0或1，在通路1下默认为0\n(O3不配置) */
        unsigned int reserved_0         : 28; /* NA, reserved */
    } reg;
} dpu_postpipe_work_mode_t;
/**
  * @union       dpu_postpipe_setval0_t
  * @address     0x016c
  * @brief       set value r/g
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_r : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的R子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_0    :  4; /* NA, Reserved */
        unsigned int acrp_setval_g : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的G子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_1    :  4; /* NA, reserved */
    } reg;
} dpu_postpipe_setval0_t;
/**
  * @union       dpu_postpipe_setval1_t
  * @address     0x0170
  * @brief       set value b
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_b : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的B子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_0    : 20; /* NA, reserved */
    } reg;
} dpu_postpipe_setval1_t;
/**
  * @union       dpu_postpipe_bs_len_t
  * @address     0x0174
  * @brief       set bitstream length
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bs_len : 24; /* RW, reset: 0x000000, 码流长度，当该值小于实际配置的码流长度时会出错，并上报bs_err中断 */
        unsigned int reserved_0  :  8; /* NA, reserved */
    } reg;
} dpu_postpipe_bs_len_t;
/**
  * @union       dpu_postpipe_fr_crc_en_t
  * @address     0x0190
  * @brief       FR_CRC IP使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fr_crc_en  :  1; /* RW, reset: 0x0, FR_CRC IP使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_postpipe_fr_crc_en_t;
/**
  * @union       dpu_postpipe_crc_manager_ctrl_t
  * @address     0x01e0
  * @brief       CRC_MANAGER IP 控制接口
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_cal_en          :  1; /* RW, reset: 0x0, CRC_MANAGER IP使能 */
        unsigned int data_w30_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*30bit的CRC计算单元的输入CHN_2_30_NUM通道数进行配置选择，只选择一路做CRC计算：\n3‘d7 : 选择第8个channel；不使用\n3‘d6 : 选择第7个channel；postpipe输出\n3‘d5 : 选择第6个channel；de输出\n3‘d4 : 选择第5个channel；scl_2d输出\n3‘d3:  选择第4个channel；r2y输出\n3‘d2 : 选择第3个channel；mul_matrix输出\n3‘d1 : 选择第2个channel；gce输出\n3‘d0: 选择第1个channel ；postpipe输入（默认） */
        unsigned int data_w36_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*36bit的CRC计算单元的输入CHN_2_36_NUM通道数进行配置选择，只选择一路做CRC计算：\n3‘d7 : 选择第8个channel；不使用\n3‘d6 : 选择第7个channel；不使用\n3‘d5 : 选择第6个channel；deburnin输出\n3‘d4 : 选择第5个channel；spr输出\n3‘d3:  选择第4个channel；rc输出\n3‘d2 : 选择第3个channel；postpipe0,1:colormatrix输出;postpipe2,3,4,5:user_gamma输出\n3‘d1 : 选择第2个channel；lut_3d输出\n3‘d0: 选择第1个channel；y2r输出（默认） */
        unsigned int reserved_0          : 25; /* NA, reserved */
    } reg;
} dpu_postpipe_crc_manager_ctrl_t;
/**
  * @union       dpu_postpipe_crc_manager_30_2p_init_t
  * @address     0x01e4
  * @brief       CRC_MANAGER IP INIT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_30_2p_init : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块init配置：\n[31:16]:对应高30bit数据的CRC计算init \n[15:0]:对应低30bit数据的CRC计算init */
    } reg;
} dpu_postpipe_crc_manager_30_2p_init_t;
/**
  * @union       dpu_postpipe_crc_manager_30_2p_xor_out_t
  * @address     0x01e8
  * @brief       CRC_MANAGER IP XOR_OUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_30_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块xor_out配置：\n[31:16]:对应高30bit数据的CRC16检测模块输出结果的xor_out配置\n[15:0]:对应低30bit数据的CRC16检测模块输出结果的xor_out配置 */
    } reg;
} dpu_postpipe_crc_manager_30_2p_xor_out_t;
/**
  * @union       dpu_postpipe_crc_manager_36_2p_init_t
  * @address     0x01ec
  * @brief       CRC_MANAGER IP INIT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_36_2p_init : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块init配置：\n[31:16]:对应高36bit数据的CRC计算init \n[15:0]:对应低36bit数据的CRC计算init */
    } reg;
} dpu_postpipe_crc_manager_36_2p_init_t;
/**
  * @union       dpu_postpipe_crc_manager_36_2p_xor_out_t
  * @address     0x01f0
  * @brief       CRC_MANAGER IP XOR_OUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_36_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块xor_out配置：\n[31:16]:对应高36bit数据的CRC16检测模块输出结果的xor_out配置\n[15:0]:对应低36bit数据的CRC16检测模块输出结果的xor_out配置 */
    } reg;
} dpu_postpipe_crc_manager_36_2p_xor_out_t;
/**
  * @union       dpu_postpipe_crc_manager_30_out_2p_t
  * @address     0x01f4
  * @brief       CRC_MANAGER IP CRC结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w30_out_2p : 32; /* RO, reset: 0x00000000, 2PPC场景下2个CRC16计算单元的计算结果 */
    } reg;
} dpu_postpipe_crc_manager_30_out_2p_t;
/**
  * @union       dpu_postpipe_crc_manager_36_out_2p_t
  * @address     0x01f8
  * @brief       CRC_MANAGER IP CRC结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w36_out_2p : 32; /* RO, reset: 0x00000000, 2PPC场景下2个CRC16计算单元的计算结果 */
    } reg;
} dpu_postpipe_crc_manager_36_out_2p_t;
/**
  * @union       dpu_postpipe_postpipe_int_int_raw_t
  * @address     0x0200
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:postpipe_int_raw,W1C，复位值为0 0x84:postpipe_int_force,W1P，复位值为0 0x88:postpipe_int_mask,RW，复位值为1 0x8c:postpipe_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int postpipe_irq_raw : 32; /* W1C, reset: 0x00000000, bit[31:5] rsvd\nbit[4] deburnin_dcmp_timeout\nbit[3] deburnin_timeout\nbit[2] demura_dcmp_timeout\nbit[1] demura_timeout\nbit[0]  int_rc_err\npostpipe debug中断 raw, default 0 */
    } reg;
} dpu_postpipe_postpipe_int_int_raw_t;
/**
  * @union       dpu_postpipe_postpipe_int_int_force_t
  * @address     0x0204
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:postpipe_int_raw,W1C，复位值为0 0x84:postpipe_int_force,W1P，复位值为0 0x88:postpipe_int_mask,RW，复位值为1 0x8c:postpipe_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int postpipe_irq_raw : 32; /* W1S, reset: 0x00000000, bit[31:5] rsvd\nbit[4] deburnin_dcmp_timeout\nbit[3] deburnin_timeout\nbit[2] demura_dcmp_timeout\nbit[1] demura_timeout\nbit[0]  int_rc_err\npostpipe debug中断 force, write 1 set, debug use */
    } reg;
} dpu_postpipe_postpipe_int_int_force_t;
/**
  * @union       dpu_postpipe_postpipe_int_int_mask_t
  * @address     0x0208
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:postpipe_int_raw,W1C，复位值为0 0x84:postpipe_int_force,W1P，复位值为0 0x88:postpipe_int_mask,RW，复位值为1 0x8c:postpipe_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int postpipe_irq_mask : 32; /* RW, reset: 0xffffffff, bit[31:5] rsvd\nbit[4] deburnin_dcmp_timeout\nbit[3] deburnin_timeout\nbit[2] demura_dcmp_timeout\nbit[1] demura_timeout\nbit[0]  int_rc_err\npostpipe debug中断 mask, default 1, int off */
    } reg;
} dpu_postpipe_postpipe_int_int_mask_t;
/**
  * @union       dpu_postpipe_postpipe_int_int_status_t
  * @address     0x020c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:postpipe_int_raw,W1C，复位值为0 0x84:postpipe_int_force,W1P，复位值为0 0x88:postpipe_int_mask,RW，复位值为1 0x8c:postpipe_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int postpipe_irq_status : 32; /* RO, reset: 0x00000000, bit[31:5] rsvd\nbit[4] deburnin_dcmp_timeout\nbit[3] deburnin_timeout\nbit[2] demura_dcmp_timeout\nbit[1] demura_timeout\nbit[0]  int_rc_err\npostpipe debug中断 stauts default 0 */
    } reg;
} dpu_postpipe_postpipe_int_int_status_t;
/**
  * @union       dpu_postpipe_postpipe_debug_info_t
  * @address     0x0210
  * @brief       postpipe debug0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_in_pix_cnt : 16; /* RO, reset: 0x0000, dither输入图像列计数器 */
        unsigned int dither_in_ln_cnt  : 16; /* RO, reset: 0x0000, dither输入图像行计数器 */
    } reg;
} dpu_postpipe_postpipe_debug_info_t;

/*part 'FR_CRC_CTRL' start --> */
/**
  * @union       dpu_postpipe_fr_crc_ctrl_0_t
  * @address     0x0194
  * @brief       FR_CRC 输入参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_pcrcinit_0 : 16; /* RW, reset: 0xffff, crc_init (fixed value = 0xffff) */
        unsigned int m_pxorout_0  : 16; /* RW, reset: 0x0000, crc_Xorout (fixed value = 0) */
    } reg;
} dpu_postpipe_fr_crc_ctrl_0_t;
/*<-- part 'FR_CRC_CTRL' end*/

/*part 'FR_CRC_OUT' start --> */
/**
  * @union       dpu_postpipe_fr_crc_out_0_t
  * @address     0x01a4
  * @brief       FR_CRC校验值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_data_0 : 32; /* RO, reset: 0x00000000, crc校验值 */
    } reg;
} dpu_postpipe_fr_crc_out_0_t;
/*<-- part 'FR_CRC_OUT' end*/

/*part 'FR_CRC_ROI_XY' start --> */
/**
  * @union       dpu_postpipe_fr_crc_roi_xy_0_t
  * @address     0x01b4
  * @brief       FR_CRC roi 起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_y_0    : 13; /* RW, reset: 0x0000, FR_CRC roi 起始坐标Y */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int roi_x_0    : 13; /* RW, reset: 0x0000, FR_CRC roi 起始坐标X */
        unsigned int reserved_1 :  3; /* NA, reserved */
    } reg;
} dpu_postpipe_fr_crc_roi_xy_0_t;
/*<-- part 'FR_CRC_ROI_XY' end*/

/*part 'FR_CRC_ROI_SIZE' start --> */
/**
  * @union       dpu_postpipe_fr_crc_roi_size_0_t
  * @address     0x01c4
  * @brief       FR_CRC roi 区域SIZE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_w_0    : 13; /* RW, reset: 0x0000, FR_CRC roi 区域宽度 */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int roi_h_0    : 13; /* RW, reset: 0x0000, FR_CRC roi 区域高度 */
        unsigned int reserved_1 :  3; /* NA, reserved */
    } reg;
} dpu_postpipe_fr_crc_roi_size_0_t;
/*<-- part 'FR_CRC_ROI_SIZE' end*/

#endif /* __DPU_POSTPIPE_REGIF_H__ */
