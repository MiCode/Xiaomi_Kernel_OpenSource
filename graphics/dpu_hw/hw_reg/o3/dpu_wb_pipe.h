/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_wb_pipe
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 3KiB
 * GenerateDate : 2024-12-19 19:26:45
 * author/date  : 2024.8.27/liuhongyu3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_WB_PIPE_REGIF_H__
#define __DPU_WB_PIPE_REGIF_H__

#define DPU_WB_PIPE_REG_DEFAULT_NS                        0x0000
#define DPU_WB_PIPE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                            0 /* reg_default_ns, W1P, 1 bit */
#define DPU_WB_PIPE_RELOAD_EN_NS                          0x0004
#define DPU_WB_PIPE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                             0
#define DPU_WB_PIPE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                              0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_WB_PIPE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                             1
#define DPU_WB_PIPE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                              0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_WB_PIPE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                              2
#define DPU_WB_PIPE_RELOAD_EN_NS_SHADOW_READ_EN_MASK                               0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_WB_PIPE_FORCE_PULSE                           0x0008
#define DPU_WB_PIPE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                           0 /* force_update_pulse, W1P, 1 bit */
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_RAW                  0x0020
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                    0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_FORCE                0x0024
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                  0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_MASK                 0x0028
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                  0
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                   0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_STATUS               0x002c
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT              0
#define DPU_WB_PIPE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK               0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_WB_PIPE_LBUS_ERR_INT_ADDR                     0x0030
#define DPU_WB_PIPE_WB_CROP2_EN                           0x0040
#define DPU_WB_PIPE_WB_CROP2_EN_WB_CROP2_EN_SHIFT                                  0
#define DPU_WB_PIPE_WB_CROP2_EN_WB_CROP2_EN_MASK                                   0x00000001 /* wb_crop2_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_CROP1_EN                           0x0044
#define DPU_WB_PIPE_WB_CROP1_EN_WB_CROP1_EN_SHIFT                                  0
#define DPU_WB_PIPE_WB_CROP1_EN_WB_CROP1_EN_MASK                                   0x00000001 /* wb_crop1_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_CROP0_EN                           0x0048
#define DPU_WB_PIPE_WB_CROP0_EN_WB_CROP0_EN_SHIFT                                  0
#define DPU_WB_PIPE_WB_CROP0_EN_WB_CROP0_EN_MASK                                   0x00000001 /* wb_crop0_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_TMG_EN                             0x004c
#define DPU_WB_PIPE_WB_TMG_EN_WB_TMG_EN_SHIFT                                      0
#define DPU_WB_PIPE_WB_TMG_EN_WB_TMG_EN_MASK                                       0x00000001 /* wb_tmg_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_DITHER_EN                          0x0050
#define DPU_WB_PIPE_WB_DITHER_EN_WB_DITHER_EN_SHIFT                                0
#define DPU_WB_PIPE_WB_DITHER_EN_WB_DITHER_EN_MASK                                 0x00000001 /* wb_dither_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_ENABLE                 0x0054
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_ENABLE_WB_SCL0_DNBLUR_ENABLE_SHIFT              0
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_ENABLE_WB_SCL0_DNBLUR_ENABLE_MASK               0x00000001 /* wb_scl0_dnblur_enable, RW, 1 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_ENABLE                 0x0058
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_ENABLE_WB_SCL1_DNBLUR_ENABLE_SHIFT              0
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_ENABLE_WB_SCL1_DNBLUR_ENABLE_MASK               0x00000001 /* wb_scl1_dnblur_enable, RW, 1 bit */
#define DPU_WB_PIPE_WB_OUT_FORMAT_M                       0x0060
#define DPU_WB_PIPE_WB_OUT_FORMAT_M_WB_OUT_FORMAT_M_SHIFT                          0
#define DPU_WB_PIPE_WB_OUT_FORMAT_M_WB_OUT_FORMAT_M_MASK                           0x0000001f /* wb_out_format_m, RW, 5 bit */
#define DPU_WB_PIPE_WB_OFFLINE_EN                         0x0064
#define DPU_WB_PIPE_WB_OFFLINE_EN_WB_OFFLINE_EN_SHIFT                              0
#define DPU_WB_PIPE_WB_OFFLINE_EN_WB_OFFLINE_EN_MASK                               0x00000001 /* wb_offline_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_IN_SIZE                            0x0068
#define DPU_WB_PIPE_WB_IN_SIZE_WB_IN_WIDTH_SHIFT                                   0
#define DPU_WB_PIPE_WB_IN_SIZE_WB_IN_WIDTH_MASK                                    0x0000ffff /* wb_in_width, RW, 16 bit */
#define DPU_WB_PIPE_WB_IN_SIZE_WB_IN_HEIGHT_SHIFT                                  16
#define DPU_WB_PIPE_WB_IN_SIZE_WB_IN_HEIGHT_MASK                                   0xffff0000 /* wb_in_height, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE                   0x0070
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A0_SHIFT                           0
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A0_MASK                            0x000000ff /* fmt_cvt_A0, RW, 8 bit */
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A1_SHIFT                           8
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A1_MASK                            0x0000ff00 /* fmt_cvt_A1, RW, 8 bit */
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A2_SHIFT                           16
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_A2_MASK                            0x00ff0000 /* fmt_cvt_A2, RW, 8 bit */
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_NARROW_MODE_SHIFT                  24
#define DPU_WB_PIPE_FMT_CVT_NARROW_MODE_FMT_CVT_NARROW_MODE_MASK                   0x01000000 /* fmt_cvt_narrow_mode, RW, 1 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0               0x0074
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0_FMT_CVT_RGB2YUV_MATRIX00_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0_FMT_CVT_RGB2YUV_MATRIX00_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix00, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0_FMT_CVT_RGB2YUV_MATRIX01_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX0_FMT_CVT_RGB2YUV_MATRIX01_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix01, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX1               0x0078
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX1_FMT_CVT_RGB2YUV_MATRIX02_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX1_FMT_CVT_RGB2YUV_MATRIX02_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix02, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX1_FMT_CVT_RGB2YUV_MATRIX03_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX1_FMT_CVT_RGB2YUV_MATRIX03_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix03, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX2               0x007c
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX2_FMT_CVT_RGB2YUV_MATRIX10_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX2_FMT_CVT_RGB2YUV_MATRIX10_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix10, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX2_FMT_CVT_RGB2YUV_MATRIX11_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX2_FMT_CVT_RGB2YUV_MATRIX11_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix11, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX3               0x0080
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX3_FMT_CVT_RGB2YUV_MATRIX12_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX3_FMT_CVT_RGB2YUV_MATRIX12_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix12, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX3_FMT_CVT_RGB2YUV_MATRIX13_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX3_FMT_CVT_RGB2YUV_MATRIX13_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix13, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX4               0x0084
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX4_FMT_CVT_RGB2YUV_MATRIX20_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX4_FMT_CVT_RGB2YUV_MATRIX20_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix20, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX4_FMT_CVT_RGB2YUV_MATRIX21_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX4_FMT_CVT_RGB2YUV_MATRIX21_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix21, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX5               0x0088
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX5_FMT_CVT_RGB2YUV_MATRIX22_SHIFT         0
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX5_FMT_CVT_RGB2YUV_MATRIX22_MASK          0x0000ffff /* fmt_cvt_rgb2yuv_matrix22, RW, 16 bit */
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX5_FMT_CVT_RGB2YUV_MATRIX23_SHIFT         16
#define DPU_WB_PIPE_FMT_CVT_RGB2YUV_MATRIX5_FMT_CVT_RGB2YUV_MATRIX23_MASK          0xffff0000 /* fmt_cvt_rgb2yuv_matrix23, RW, 16 bit */
#define DPU_WB_PIPE_YUV_CVT_COEF0                         0x008c
#define DPU_WB_PIPE_YUV_CVT_COEF0_YUV_CVT_HOR_COEF0_SHIFT                          0
#define DPU_WB_PIPE_YUV_CVT_COEF0_YUV_CVT_HOR_COEF0_MASK                           0x000003ff /* yuv_cvt_hor_coef0, RW, 10 bit */
#define DPU_WB_PIPE_YUV_CVT_COEF0_YUV_CVT_HOR_COEF1_SHIFT                          16
#define DPU_WB_PIPE_YUV_CVT_COEF0_YUV_CVT_HOR_COEF1_MASK                           0x03ff0000 /* yuv_cvt_hor_coef1, RW, 10 bit */
#define DPU_WB_PIPE_YUV_CVT_COEF1                         0x0090
#define DPU_WB_PIPE_YUV_CVT_COEF1_YUV_CVT_HOR_COEF2_SHIFT                          0
#define DPU_WB_PIPE_YUV_CVT_COEF1_YUV_CVT_HOR_COEF2_MASK                           0x000003ff /* yuv_cvt_hor_coef2, RW, 10 bit */
#define DPU_WB_PIPE_YUV_CVT_COEF1_YUV_CVT_VER_COEF_SHIFT                           16
#define DPU_WB_PIPE_YUV_CVT_COEF1_YUV_CVT_VER_COEF_MASK                            0x03ff0000 /* yuv_cvt_ver_coef, RW, 10 bit */
#define DPU_WB_PIPE_WB_DITHER                             0x00a0
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_AUTO_TEMP_EN_SHIFT                         0
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_AUTO_TEMP_EN_MASK                          0x00000001 /* wb_dither_auto_temp_en, RW, 1 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_ROT_MODE_SHIFT                             1
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_ROT_MODE_MASK                              0x00000006 /* wb_dither_rot_mode, RW, 2 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_MODE_SHIFT                                 3
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_MODE_MASK                                  0x00000008 /* wb_dither_mode, RW, 1 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH0_SHIFT                            4
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH0_MASK                             0x000000f0 /* wb_dither_out_dpth0, RW, 4 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH1_SHIFT                            8
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH1_MASK                             0x00000f00 /* wb_dither_out_dpth1, RW, 4 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH2_SHIFT                            12
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_OUT_DPTH2_MASK                             0x0000f000 /* wb_dither_out_dpth2, RW, 4 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_TMP_VALUE_SHIFT                            16
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_TMP_VALUE_MASK                             0x007f0000 /* wb_dither_tmp_value, RW, 7 bit */
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_PATTERN_BITS_SHIFT                         24
#define DPU_WB_PIPE_WB_DITHER_WB_DITHER_PATTERN_BITS_MASK                          0x07000000 /* wb_dither_pattern_bits, RW, 3 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_1                      0x00a4
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP0_SHIFT                    0
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP0_MASK                     0x000000ff /* wb_dither_bayer_map0, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP1_SHIFT                    8
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP1_MASK                     0x0000ff00 /* wb_dither_bayer_map1, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP2_SHIFT                    16
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP2_MASK                     0x00ff0000 /* wb_dither_bayer_map2, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP3_SHIFT                    24
#define DPU_WB_PIPE_WB_DITHER_COEF_1_WB_DITHER_BAYER_MAP3_MASK                     0xff000000 /* wb_dither_bayer_map3, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_2                      0x00a8
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP4_SHIFT                    0
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP4_MASK                     0x000000ff /* wb_dither_bayer_map4, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP5_SHIFT                    8
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP5_MASK                     0x0000ff00 /* wb_dither_bayer_map5, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP6_SHIFT                    16
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP6_MASK                     0x00ff0000 /* wb_dither_bayer_map6, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP7_SHIFT                    24
#define DPU_WB_PIPE_WB_DITHER_COEF_2_WB_DITHER_BAYER_MAP7_MASK                     0xff000000 /* wb_dither_bayer_map7, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_3                      0x00ac
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP8_SHIFT                    0
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP8_MASK                     0x000000ff /* wb_dither_bayer_map8, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP9_SHIFT                    8
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP9_MASK                     0x0000ff00 /* wb_dither_bayer_map9, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP10_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP10_MASK                    0x00ff0000 /* wb_dither_bayer_map10, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP11_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_3_WB_DITHER_BAYER_MAP11_MASK                    0xff000000 /* wb_dither_bayer_map11, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_4                      0x00b0
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP12_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP12_MASK                    0x000000ff /* wb_dither_bayer_map12, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP13_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP13_MASK                    0x0000ff00 /* wb_dither_bayer_map13, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP14_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP14_MASK                    0x00ff0000 /* wb_dither_bayer_map14, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP15_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_4_WB_DITHER_BAYER_MAP15_MASK                    0xff000000 /* wb_dither_bayer_map15, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_5                      0x00b4
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP16_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP16_MASK                    0x000000ff /* wb_dither_bayer_map16, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP17_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP17_MASK                    0x0000ff00 /* wb_dither_bayer_map17, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP18_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP18_MASK                    0x00ff0000 /* wb_dither_bayer_map18, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP19_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_5_WB_DITHER_BAYER_MAP19_MASK                    0xff000000 /* wb_dither_bayer_map19, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_6                      0x00b8
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP20_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP20_MASK                    0x000000ff /* wb_dither_bayer_map20, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP21_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP21_MASK                    0x0000ff00 /* wb_dither_bayer_map21, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP22_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP22_MASK                    0x00ff0000 /* wb_dither_bayer_map22, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP23_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_6_WB_DITHER_BAYER_MAP23_MASK                    0xff000000 /* wb_dither_bayer_map23, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_7                      0x00bc
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP24_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP24_MASK                    0x000000ff /* wb_dither_bayer_map24, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP25_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP25_MASK                    0x0000ff00 /* wb_dither_bayer_map25, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP26_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP26_MASK                    0x00ff0000 /* wb_dither_bayer_map26, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP27_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_7_WB_DITHER_BAYER_MAP27_MASK                    0xff000000 /* wb_dither_bayer_map27, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_8                      0x00c0
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP28_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP28_MASK                    0x000000ff /* wb_dither_bayer_map28, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP29_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP29_MASK                    0x0000ff00 /* wb_dither_bayer_map29, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP30_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP30_MASK                    0x00ff0000 /* wb_dither_bayer_map30, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP31_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_8_WB_DITHER_BAYER_MAP31_MASK                    0xff000000 /* wb_dither_bayer_map31, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_9                      0x00c4
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP32_SHIFT                   0
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP32_MASK                    0x000000ff /* wb_dither_bayer_map32, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP33_SHIFT                   8
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP33_MASK                    0x0000ff00 /* wb_dither_bayer_map33, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP34_SHIFT                   16
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP34_MASK                    0x00ff0000 /* wb_dither_bayer_map34, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP35_SHIFT                   24
#define DPU_WB_PIPE_WB_DITHER_COEF_9_WB_DITHER_BAYER_MAP35_MASK                    0xff000000 /* wb_dither_bayer_map35, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_10                     0x00c8
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP36_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP36_MASK                   0x000000ff /* wb_dither_bayer_map36, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP37_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP37_MASK                   0x0000ff00 /* wb_dither_bayer_map37, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP38_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP38_MASK                   0x00ff0000 /* wb_dither_bayer_map38, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP39_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_10_WB_DITHER_BAYER_MAP39_MASK                   0xff000000 /* wb_dither_bayer_map39, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_11                     0x00cc
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP40_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP40_MASK                   0x000000ff /* wb_dither_bayer_map40, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP41_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP41_MASK                   0x0000ff00 /* wb_dither_bayer_map41, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP42_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP42_MASK                   0x00ff0000 /* wb_dither_bayer_map42, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP43_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_11_WB_DITHER_BAYER_MAP43_MASK                   0xff000000 /* wb_dither_bayer_map43, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_12                     0x00d0
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP44_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP44_MASK                   0x000000ff /* wb_dither_bayer_map44, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP45_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP45_MASK                   0x0000ff00 /* wb_dither_bayer_map45, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP46_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP46_MASK                   0x00ff0000 /* wb_dither_bayer_map46, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP47_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_12_WB_DITHER_BAYER_MAP47_MASK                   0xff000000 /* wb_dither_bayer_map47, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_13                     0x00d4
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP48_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP48_MASK                   0x000000ff /* wb_dither_bayer_map48, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP49_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP49_MASK                   0x0000ff00 /* wb_dither_bayer_map49, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP50_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP50_MASK                   0x00ff0000 /* wb_dither_bayer_map50, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP51_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_13_WB_DITHER_BAYER_MAP51_MASK                   0xff000000 /* wb_dither_bayer_map51, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_14                     0x00d8
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP52_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP52_MASK                   0x000000ff /* wb_dither_bayer_map52, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP53_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP53_MASK                   0x0000ff00 /* wb_dither_bayer_map53, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP54_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP54_MASK                   0x00ff0000 /* wb_dither_bayer_map54, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP55_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_14_WB_DITHER_BAYER_MAP55_MASK                   0xff000000 /* wb_dither_bayer_map55, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_15                     0x00dc
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP56_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP56_MASK                   0x000000ff /* wb_dither_bayer_map56, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP57_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP57_MASK                   0x0000ff00 /* wb_dither_bayer_map57, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP58_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP58_MASK                   0x00ff0000 /* wb_dither_bayer_map58, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP59_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_15_WB_DITHER_BAYER_MAP59_MASK                   0xff000000 /* wb_dither_bayer_map59, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_16                     0x00e0
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP60_SHIFT                  0
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP60_MASK                   0x000000ff /* wb_dither_bayer_map60, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP61_SHIFT                  8
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP61_MASK                   0x0000ff00 /* wb_dither_bayer_map61, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP62_SHIFT                  16
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP62_MASK                   0x00ff0000 /* wb_dither_bayer_map62, RW, 8 bit */
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP63_SHIFT                  24
#define DPU_WB_PIPE_WB_DITHER_COEF_16_WB_DITHER_BAYER_MAP63_MASK                   0xff000000 /* wb_dither_bayer_map63, RW, 8 bit */
#define DPU_WB_PIPE_WB_TMG_MODE                           0x00f0
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_MODE_SHIFT                                  0
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_MODE_MASK                                   0x00000001 /* wb_tmg_mode, RW, 1 bit */
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_FIRST_FRAME_SHIFT                           1
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_FIRST_FRAME_MASK                            0x00000002 /* wb_tmg_first_frame, RW, 1 bit */
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_LAST_FRAME_SHIFT                            2
#define DPU_WB_PIPE_WB_TMG_MODE_WB_TMG_LAST_FRAME_MASK                             0x00000004 /* wb_tmg_last_frame, RW, 1 bit */
#define DPU_WB_PIPE_WB_TMG_VFP_VSYNC                      0x00f4
#define DPU_WB_PIPE_WB_TMG_VFP_VSYNC_WB_TMG_VSYNC_SHIFT                            0
#define DPU_WB_PIPE_WB_TMG_VFP_VSYNC_WB_TMG_VSYNC_MASK                             0x0000ffff /* wb_tmg_vsync, RW, 16 bit */
#define DPU_WB_PIPE_WB_TMG_VFP_VSYNC_WB_TMG_VFP_SHIFT                              16
#define DPU_WB_PIPE_WB_TMG_VFP_VSYNC_WB_TMG_VFP_MASK                               0xffff0000 /* wb_tmg_vfp, RW, 16 bit */
#define DPU_WB_PIPE_WB_TMG_VBP_VACT                       0x00f8
#define DPU_WB_PIPE_WB_TMG_VBP_VACT_WB_TMG_VACTIVE_SHIFT                           0
#define DPU_WB_PIPE_WB_TMG_VBP_VACT_WB_TMG_VACTIVE_MASK                            0x0000ffff /* wb_tmg_vactive, RW, 16 bit */
#define DPU_WB_PIPE_WB_TMG_VBP_VACT_WB_TMG_VBP_SHIFT                               16
#define DPU_WB_PIPE_WB_TMG_VBP_VACT_WB_TMG_VBP_MASK                                0xffff0000 /* wb_tmg_vbp, RW, 16 bit */
#define DPU_WB_PIPE_WB_TMG_HACT                           0x00fc
#define DPU_WB_PIPE_WB_TMG_HACT_WB_TMG_HACTIVE_SHIFT                               0
#define DPU_WB_PIPE_WB_TMG_HACT_WB_TMG_HACTIVE_MASK                                0x0000ffff /* wb_tmg_hactive, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH0                       0x0100
#define DPU_WB_PIPE_BUF_LVL_QOS_TH0_BUF_LVL_QOS_TH_UP0_SHIFT                       0
#define DPU_WB_PIPE_BUF_LVL_QOS_TH0_BUF_LVL_QOS_TH_UP0_MASK                        0x0000ffff /* buf_lvl_qos_th_up0, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH0_BUF_LVL_QOS_TH_DOWN0_SHIFT                     16
#define DPU_WB_PIPE_BUF_LVL_QOS_TH0_BUF_LVL_QOS_TH_DOWN0_MASK                      0xffff0000 /* buf_lvl_qos_th_down0, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH1                       0x0104
#define DPU_WB_PIPE_BUF_LVL_QOS_TH1_BUF_LVL_QOS_TH_UP1_SHIFT                       0
#define DPU_WB_PIPE_BUF_LVL_QOS_TH1_BUF_LVL_QOS_TH_UP1_MASK                        0x0000ffff /* buf_lvl_qos_th_up1, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH1_BUF_LVL_QOS_TH_DOWN1_SHIFT                     16
#define DPU_WB_PIPE_BUF_LVL_QOS_TH1_BUF_LVL_QOS_TH_DOWN1_MASK                      0xffff0000 /* buf_lvl_qos_th_down1, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH2                       0x0108
#define DPU_WB_PIPE_BUF_LVL_QOS_TH2_BUF_LVL_QOS_TH_UP2_SHIFT                       0
#define DPU_WB_PIPE_BUF_LVL_QOS_TH2_BUF_LVL_QOS_TH_UP2_MASK                        0x0000ffff /* buf_lvl_qos_th_up2, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_QOS_TH2_BUF_LVL_QOS_TH_DOWN2_SHIFT                     16
#define DPU_WB_PIPE_BUF_LVL_QOS_TH2_BUF_LVL_QOS_TH_DOWN2_MASK                      0xffff0000 /* buf_lvl_qos_th_down2, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_URGENT_TH                     0x010c
#define DPU_WB_PIPE_BUF_LVL_URGENT_TH_BUF_LVL_URGENT_TH_UP_SHIFT                   0
#define DPU_WB_PIPE_BUF_LVL_URGENT_TH_BUF_LVL_URGENT_TH_UP_MASK                    0x0000ffff /* buf_lvl_urgent_th_up, RW, 16 bit */
#define DPU_WB_PIPE_BUF_LVL_URGENT_TH_BUF_LVL_URGENT_TH_DOWN_SHIFT                 16
#define DPU_WB_PIPE_BUF_LVL_URGENT_TH_BUF_LVL_URGENT_TH_DOWN_MASK                  0xffff0000 /* buf_lvl_urgent_th_down, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP0_LTOP                         0x0110
#define DPU_WB_PIPE_WB_CROP0_LTOP_WB_CROP0_LTOPX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP0_LTOP_WB_CROP0_LTOPX_MASK                              0x0000ffff /* wb_crop0_ltopx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP0_LTOP_WB_CROP0_LTOPY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP0_LTOP_WB_CROP0_LTOPY_MASK                              0xffff0000 /* wb_crop0_ltopy, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP0_RBOT                         0x0114
#define DPU_WB_PIPE_WB_CROP0_RBOT_WB_CROP0_RBOTX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP0_RBOT_WB_CROP0_RBOTX_MASK                              0x0000ffff /* wb_crop0_rbotx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP0_RBOT_WB_CROP0_RBOTY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP0_RBOT_WB_CROP0_RBOTY_MASK                              0xffff0000 /* wb_crop0_rboty, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP1_LTOP                         0x0118
#define DPU_WB_PIPE_WB_CROP1_LTOP_WB_CROP1_LTOPX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP1_LTOP_WB_CROP1_LTOPX_MASK                              0x0000ffff /* wb_crop1_ltopx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP1_LTOP_WB_CROP1_LTOPY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP1_LTOP_WB_CROP1_LTOPY_MASK                              0xffff0000 /* wb_crop1_ltopy, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP1_RBOT                         0x011c
#define DPU_WB_PIPE_WB_CROP1_RBOT_WB_CROP1_RBOTX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP1_RBOT_WB_CROP1_RBOTX_MASK                              0x0000ffff /* wb_crop1_rbotx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP1_RBOT_WB_CROP1_RBOTY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP1_RBOT_WB_CROP1_RBOTY_MASK                              0xffff0000 /* wb_crop1_rboty, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP2_LTOP                         0x0120
#define DPU_WB_PIPE_WB_CROP2_LTOP_WB_CROP2_LTOPX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP2_LTOP_WB_CROP2_LTOPX_MASK                              0x0000ffff /* wb_crop2_ltopx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP2_LTOP_WB_CROP2_LTOPY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP2_LTOP_WB_CROP2_LTOPY_MASK                              0xffff0000 /* wb_crop2_ltopy, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP2_RBOT                         0x0124
#define DPU_WB_PIPE_WB_CROP2_RBOT_WB_CROP2_RBOTX_SHIFT                             0
#define DPU_WB_PIPE_WB_CROP2_RBOT_WB_CROP2_RBOTX_MASK                              0x0000ffff /* wb_crop2_rbotx, RW, 16 bit */
#define DPU_WB_PIPE_WB_CROP2_RBOT_WB_CROP2_RBOTY_SHIFT                             16
#define DPU_WB_PIPE_WB_CROP2_RBOT_WB_CROP2_RBOTY_MASK                              0xffff0000 /* wb_crop2_rboty, RW, 16 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE             0x0130
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_WIDTH_SHIFT     0
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_WIDTH_MASK      0x000003ff /* wb_scl0_dnblur_input_width, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_HEIGHT_SHIFT    10
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_INPUT_SIZE_WB_SCL0_DNBLUR_INPUT_HEIGHT_MASK     0x007ffc00 /* wb_scl0_dnblur_input_height, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE            0x0134
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_WIDTH_SHIFT   0
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_WIDTH_MASK    0x000001ff /* wb_scl0_dnblur_output_width, RW, 9 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_HEIGHT_SHIFT  9
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_OUTPUT_SIZE_WB_SCL0_DNBLUR_OUTPUT_HEIGHT_MASK   0x003ffe00 /* wb_scl0_dnblur_output_height, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE             0x0138
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_WIDTH_SHIFT     0
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_WIDTH_MASK      0x000003ff /* wb_scl1_dnblur_input_width, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_HEIGHT_SHIFT    10
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_INPUT_SIZE_WB_SCL1_DNBLUR_INPUT_HEIGHT_MASK     0x007ffc00 /* wb_scl1_dnblur_input_height, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE            0x013c
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_WIDTH_SHIFT   0
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_WIDTH_MASK    0x000001ff /* wb_scl1_dnblur_output_width, RW, 9 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_HEIGHT_SHIFT  9
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_OUTPUT_SIZE_WB_SCL1_DNBLUR_OUTPUT_HEIGHT_MASK   0x003ffe00 /* wb_scl1_dnblur_output_height, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP                   0x0140
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_HORI_SHIFT             0
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_HORI_MASK              0x00001fff /* wb_scl0_dnblur_step_hori, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_VERT_SHIFT             13
#define DPU_WB_PIPE_WB_SCL0_DNBLUR_STEP_WB_SCL0_DNBLUR_STEP_VERT_MASK              0x03ffe000 /* wb_scl0_dnblur_step_vert, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP                   0x0144
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_HORI_SHIFT             0
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_HORI_MASK              0x00001fff /* wb_scl1_dnblur_step_hori, RW, 13 bit */
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_VERT_SHIFT             13
#define DPU_WB_PIPE_WB_SCL1_DNBLUR_STEP_WB_SCL1_DNBLUR_STEP_VERT_MASK              0x03ffe000 /* wb_scl1_dnblur_step_vert, RW, 13 bit */
#define DPU_WB_PIPE_RESERVED                              0x07f8
#define DPU_WB_PIPE_WB_DBG_BUS0                           0x07fc
#define DPU_WB_PIPE_WB_DBG_BUS1                           0x0800
#define DPU_WB_PIPE_WB_DBG_BUS2                           0x0804
#define DPU_WB_PIPE_WB_DBG_BUS2_WB_DBG_BUS2_SHIFT                                  0
#define DPU_WB_PIPE_WB_DBG_BUS2_WB_DBG_BUS2_MASK                                   0x00ffffff /* wb_dbg_bus2, RO, 24 bit */
#define DPU_WB_PIPE_WB_TMG_SW_CLR                         0x080c
#define DPU_WB_PIPE_WB_TMG_SW_CLR_WB_TMG_SW_CLR_SHIFT                              0 /* wb_tmg_sw_clr, W1P, 1 bit */
#define DPU_WB_PIPE_CRC_MANAGER_CTRL                      0x0810
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_CRC_CAL_EN_SHIFT                              0
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_CRC_CAL_EN_MASK                               0x00000001 /* crc_cal_en, RW, 1 bit */
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_DATA_W38_2P_MUX_SEL_SHIFT                     1
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_DATA_W38_2P_MUX_SEL_MASK                      0x0000000e /* data_w38_2p_mux_sel, RW, 3 bit */
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_DATA_W32_2P_MUX_SEL_SHIFT                     4
#define DPU_WB_PIPE_CRC_MANAGER_CTRL_DATA_W32_2P_MUX_SEL_MASK                      0x00000070 /* data_w32_2p_mux_sel, RW, 3 bit */
#define DPU_WB_PIPE_CRC_MANAGER_30_2P_INIT                0x0814
#define DPU_WB_PIPE_CRC_MANAGER_30_2P_XOR_OUT             0x0818
#define DPU_WB_PIPE_CRC_MANAGER_36_2P_INIT                0x081c
#define DPU_WB_PIPE_CRC_MANAGER_36_2P_XOR_OUT             0x0820
#define DPU_WB_PIPE_CRC_MANAGER_30_OUT_2P                 0x0824
#define DPU_WB_PIPE_CRC_MANAGER_36_OUT_2P                 0x0828


/* part 'WB_SCL0_BLUR_COEF_03' declare --> */
#define WB_SCL0_BLUR_COEF_03_BASE_0   0x3f4
#define WB_SCL0_BLUR_COEF_03_BASE_1   0x3f8
#define WB_SCL0_BLUR_COEF_03_BASE_2   0x3fc
#define WB_SCL0_BLUR_COEF_03_BASE_3   0x400
#define WB_SCL0_BLUR_COEF_03_BASE_4   0x404
#define WB_SCL0_BLUR_COEF_03_BASE_5   0x408
#define WB_SCL0_BLUR_COEF_03_BASE_6   0x40c
#define WB_SCL0_BLUR_COEF_03_BASE_7   0x410
#define WB_SCL0_BLUR_COEF_03_BASE_8   0x414
#define WB_SCL0_BLUR_COEF_03_BASE_9   0x418
#define WB_SCL0_BLUR_COEF_03_BASE_10  0x41c
#define WB_SCL0_BLUR_COEF_03_BASE_11  0x420
#define WB_SCL0_BLUR_COEF_03_BASE_12  0x424
#define WB_SCL0_BLUR_COEF_03_BASE_13  0x428
#define WB_SCL0_BLUR_COEF_03_BASE_14  0x42c
#define WB_SCL0_BLUR_COEF_03_BASE_15  0x430
#define WB_SCL0_BLUR_COEF_03_BASE_16  0x434
#define WB_SCL0_BLUR_COEF_03_BASE_17  0x438
#define WB_SCL0_BLUR_COEF_03_BASE_18  0x43c
#define WB_SCL0_BLUR_COEF_03_BASE_19  0x440
#define WB_SCL0_BLUR_COEF_03_BASE_20  0x444
#define WB_SCL0_BLUR_COEF_03_BASE_21  0x448
#define WB_SCL0_BLUR_COEF_03_BASE_22  0x44c
#define WB_SCL0_BLUR_COEF_03_BASE_23  0x450
#define WB_SCL0_BLUR_COEF_03_BASE_24  0x454
#define WB_SCL0_BLUR_COEF_03_BASE_25  0x458
#define WB_SCL0_BLUR_COEF_03_BASE_26  0x45c
#define WB_SCL0_BLUR_COEF_03_BASE_27  0x460
#define WB_SCL0_BLUR_COEF_03_BASE_28  0x464
#define WB_SCL0_BLUR_COEF_03_BASE_29  0x468
#define WB_SCL0_BLUR_COEF_03_BASE_30  0x46c
#define WB_SCL0_BLUR_COEF_03_BASE_31  0x470
#define WB_SCL0_BLUR_COEF_03_BASE_32  0x474
#define WB_SCL0_BLUR_COEF_03_BASE_33  0x478
#define WB_SCL0_BLUR_COEF_03_BASE_34  0x47c
#define WB_SCL0_BLUR_COEF_03_BASE_35  0x480
#define WB_SCL0_BLUR_COEF_03_BASE_36  0x484
#define WB_SCL0_BLUR_COEF_03_BASE_37  0x488
#define WB_SCL0_BLUR_COEF_03_BASE_38  0x48c
#define WB_SCL0_BLUR_COEF_03_BASE_39  0x490
#define WB_SCL0_BLUR_COEF_03_BASE_40  0x494
#define WB_SCL0_BLUR_COEF_03_BASE_41  0x498
#define WB_SCL0_BLUR_COEF_03_BASE_42  0x49c
/* part 'WB_SCL0_BLUR_COEF_03' defines */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_0_30_SHIFT 0
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_0_30_MASK  0x000003ff /* wb_scl0_dnblur_array_coef_03_0_30, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_1_30_SHIFT 10
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_1_30_MASK  0x000ffc00 /* wb_scl0_dnblur_array_coef_03_1_30, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_2_30_SHIFT 20
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_03_30_WB_SCL0_DNBLUR_ARRAY_COEF_03_2_30_MASK  0x3ff00000 /* wb_scl0_dnblur_array_coef_03_2_30, RW, 10 bit */
/* <--- part 'WB_SCL0_BLUR_COEF_03' declare */

/* part 'WB_SCL1_BLUR_COEF_00' declare --> */
#define WB_SCL1_BLUR_COEF_00_BASE_0   0x4a0
#define WB_SCL1_BLUR_COEF_00_BASE_1   0x4a4
#define WB_SCL1_BLUR_COEF_00_BASE_2   0x4a8
#define WB_SCL1_BLUR_COEF_00_BASE_3   0x4ac
#define WB_SCL1_BLUR_COEF_00_BASE_4   0x4b0
#define WB_SCL1_BLUR_COEF_00_BASE_5   0x4b4
#define WB_SCL1_BLUR_COEF_00_BASE_6   0x4b8
#define WB_SCL1_BLUR_COEF_00_BASE_7   0x4bc
#define WB_SCL1_BLUR_COEF_00_BASE_8   0x4c0
#define WB_SCL1_BLUR_COEF_00_BASE_9   0x4c4
#define WB_SCL1_BLUR_COEF_00_BASE_10  0x4c8
#define WB_SCL1_BLUR_COEF_00_BASE_11  0x4cc
#define WB_SCL1_BLUR_COEF_00_BASE_12  0x4d0
#define WB_SCL1_BLUR_COEF_00_BASE_13  0x4d4
#define WB_SCL1_BLUR_COEF_00_BASE_14  0x4d8
#define WB_SCL1_BLUR_COEF_00_BASE_15  0x4dc
#define WB_SCL1_BLUR_COEF_00_BASE_16  0x4e0
#define WB_SCL1_BLUR_COEF_00_BASE_17  0x4e4
#define WB_SCL1_BLUR_COEF_00_BASE_18  0x4e8
#define WB_SCL1_BLUR_COEF_00_BASE_19  0x4ec
#define WB_SCL1_BLUR_COEF_00_BASE_20  0x4f0
#define WB_SCL1_BLUR_COEF_00_BASE_21  0x4f4
#define WB_SCL1_BLUR_COEF_00_BASE_22  0x4f8
#define WB_SCL1_BLUR_COEF_00_BASE_23  0x4fc
#define WB_SCL1_BLUR_COEF_00_BASE_24  0x500
#define WB_SCL1_BLUR_COEF_00_BASE_25  0x504
#define WB_SCL1_BLUR_COEF_00_BASE_26  0x508
#define WB_SCL1_BLUR_COEF_00_BASE_27  0x50c
#define WB_SCL1_BLUR_COEF_00_BASE_28  0x510
#define WB_SCL1_BLUR_COEF_00_BASE_29  0x514
#define WB_SCL1_BLUR_COEF_00_BASE_30  0x518
#define WB_SCL1_BLUR_COEF_00_BASE_31  0x51c
#define WB_SCL1_BLUR_COEF_00_BASE_32  0x520
#define WB_SCL1_BLUR_COEF_00_BASE_33  0x524
#define WB_SCL1_BLUR_COEF_00_BASE_34  0x528
#define WB_SCL1_BLUR_COEF_00_BASE_35  0x52c
#define WB_SCL1_BLUR_COEF_00_BASE_36  0x530
#define WB_SCL1_BLUR_COEF_00_BASE_37  0x534
#define WB_SCL1_BLUR_COEF_00_BASE_38  0x538
#define WB_SCL1_BLUR_COEF_00_BASE_39  0x53c
#define WB_SCL1_BLUR_COEF_00_BASE_40  0x540
#define WB_SCL1_BLUR_COEF_00_BASE_41  0x544
#define WB_SCL1_BLUR_COEF_00_BASE_42  0x548
/* part 'WB_SCL1_BLUR_COEF_00' defines */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_0_34_SHIFT 0
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_0_34_MASK  0x000003ff /* wb_scl1_dnblur_array_coef_00_0_34, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_1_34_SHIFT 10
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_1_34_MASK  0x000ffc00 /* wb_scl1_dnblur_array_coef_00_1_34, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_2_34_SHIFT 20
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_00_34_WB_SCL1_DNBLUR_ARRAY_COEF_00_2_34_MASK  0x3ff00000 /* wb_scl1_dnblur_array_coef_00_2_34, RW, 10 bit */
/* <--- part 'WB_SCL1_BLUR_COEF_00' declare */

/* part 'WB_SCL1_BLUR_COEF_01' declare --> */
#define WB_SCL1_BLUR_COEF_01_BASE_0   0x54c
#define WB_SCL1_BLUR_COEF_01_BASE_1   0x550
#define WB_SCL1_BLUR_COEF_01_BASE_2   0x554
#define WB_SCL1_BLUR_COEF_01_BASE_3   0x558
#define WB_SCL1_BLUR_COEF_01_BASE_4   0x55c
#define WB_SCL1_BLUR_COEF_01_BASE_5   0x560
#define WB_SCL1_BLUR_COEF_01_BASE_6   0x564
#define WB_SCL1_BLUR_COEF_01_BASE_7   0x568
#define WB_SCL1_BLUR_COEF_01_BASE_8   0x56c
#define WB_SCL1_BLUR_COEF_01_BASE_9   0x570
#define WB_SCL1_BLUR_COEF_01_BASE_10  0x574
#define WB_SCL1_BLUR_COEF_01_BASE_11  0x578
#define WB_SCL1_BLUR_COEF_01_BASE_12  0x57c
#define WB_SCL1_BLUR_COEF_01_BASE_13  0x580
#define WB_SCL1_BLUR_COEF_01_BASE_14  0x584
#define WB_SCL1_BLUR_COEF_01_BASE_15  0x588
#define WB_SCL1_BLUR_COEF_01_BASE_16  0x58c
#define WB_SCL1_BLUR_COEF_01_BASE_17  0x590
#define WB_SCL1_BLUR_COEF_01_BASE_18  0x594
#define WB_SCL1_BLUR_COEF_01_BASE_19  0x598
#define WB_SCL1_BLUR_COEF_01_BASE_20  0x59c
#define WB_SCL1_BLUR_COEF_01_BASE_21  0x5a0
#define WB_SCL1_BLUR_COEF_01_BASE_22  0x5a4
#define WB_SCL1_BLUR_COEF_01_BASE_23  0x5a8
#define WB_SCL1_BLUR_COEF_01_BASE_24  0x5ac
#define WB_SCL1_BLUR_COEF_01_BASE_25  0x5b0
#define WB_SCL1_BLUR_COEF_01_BASE_26  0x5b4
#define WB_SCL1_BLUR_COEF_01_BASE_27  0x5b8
#define WB_SCL1_BLUR_COEF_01_BASE_28  0x5bc
#define WB_SCL1_BLUR_COEF_01_BASE_29  0x5c0
#define WB_SCL1_BLUR_COEF_01_BASE_30  0x5c4
#define WB_SCL1_BLUR_COEF_01_BASE_31  0x5c8
#define WB_SCL1_BLUR_COEF_01_BASE_32  0x5cc
#define WB_SCL1_BLUR_COEF_01_BASE_33  0x5d0
#define WB_SCL1_BLUR_COEF_01_BASE_34  0x5d4
#define WB_SCL1_BLUR_COEF_01_BASE_35  0x5d8
#define WB_SCL1_BLUR_COEF_01_BASE_36  0x5dc
#define WB_SCL1_BLUR_COEF_01_BASE_37  0x5e0
#define WB_SCL1_BLUR_COEF_01_BASE_38  0x5e4
#define WB_SCL1_BLUR_COEF_01_BASE_39  0x5e8
#define WB_SCL1_BLUR_COEF_01_BASE_40  0x5ec
#define WB_SCL1_BLUR_COEF_01_BASE_41  0x5f0
#define WB_SCL1_BLUR_COEF_01_BASE_42  0x5f4
#define WB_SCL1_BLUR_COEF_01_BASE_43  0x5f8
#define WB_SCL1_BLUR_COEF_01_BASE_44  0x5fc
#define WB_SCL1_BLUR_COEF_01_BASE_45  0x600
#define WB_SCL1_BLUR_COEF_01_BASE_46  0x604
#define WB_SCL1_BLUR_COEF_01_BASE_47  0x608
#define WB_SCL1_BLUR_COEF_01_BASE_48  0x60c
#define WB_SCL1_BLUR_COEF_01_BASE_49  0x610
#define WB_SCL1_BLUR_COEF_01_BASE_50  0x614
#define WB_SCL1_BLUR_COEF_01_BASE_51  0x618
#define WB_SCL1_BLUR_COEF_01_BASE_52  0x61c
#define WB_SCL1_BLUR_COEF_01_BASE_53  0x620
#define WB_SCL1_BLUR_COEF_01_BASE_54  0x624
#define WB_SCL1_BLUR_COEF_01_BASE_55  0x628
#define WB_SCL1_BLUR_COEF_01_BASE_56  0x62c
#define WB_SCL1_BLUR_COEF_01_BASE_57  0x630
#define WB_SCL1_BLUR_COEF_01_BASE_58  0x634
#define WB_SCL1_BLUR_COEF_01_BASE_59  0x638
#define WB_SCL1_BLUR_COEF_01_BASE_60  0x63c
#define WB_SCL1_BLUR_COEF_01_BASE_61  0x640
#define WB_SCL1_BLUR_COEF_01_BASE_62  0x644
#define WB_SCL1_BLUR_COEF_01_BASE_63  0x648
/* part 'WB_SCL1_BLUR_COEF_01' defines */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_0_18_SHIFT 0
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_0_18_MASK  0x000007ff /* wb_scl1_dnblur_array_coef_01_0_18, RW, 11 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_1_18_SHIFT 11
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_01_18_WB_SCL1_DNBLUR_ARRAY_COEF_01_1_18_MASK  0x003ff800 /* wb_scl1_dnblur_array_coef_01_1_18, RW, 11 bit */
/* <--- part 'WB_SCL1_BLUR_COEF_01' declare */

/* part 'WB_SCL0_BLUR_COEF_01' declare --> */
#define WB_SCL0_BLUR_COEF_01_BASE_0   0x1f4
#define WB_SCL0_BLUR_COEF_01_BASE_1   0x1f8
#define WB_SCL0_BLUR_COEF_01_BASE_2   0x1fc
#define WB_SCL0_BLUR_COEF_01_BASE_3   0x200
#define WB_SCL0_BLUR_COEF_01_BASE_4   0x204
#define WB_SCL0_BLUR_COEF_01_BASE_5   0x208
#define WB_SCL0_BLUR_COEF_01_BASE_6   0x20c
#define WB_SCL0_BLUR_COEF_01_BASE_7   0x210
#define WB_SCL0_BLUR_COEF_01_BASE_8   0x214
#define WB_SCL0_BLUR_COEF_01_BASE_9   0x218
#define WB_SCL0_BLUR_COEF_01_BASE_10  0x21c
#define WB_SCL0_BLUR_COEF_01_BASE_11  0x220
#define WB_SCL0_BLUR_COEF_01_BASE_12  0x224
#define WB_SCL0_BLUR_COEF_01_BASE_13  0x228
#define WB_SCL0_BLUR_COEF_01_BASE_14  0x22c
#define WB_SCL0_BLUR_COEF_01_BASE_15  0x230
#define WB_SCL0_BLUR_COEF_01_BASE_16  0x234
#define WB_SCL0_BLUR_COEF_01_BASE_17  0x238
#define WB_SCL0_BLUR_COEF_01_BASE_18  0x23c
#define WB_SCL0_BLUR_COEF_01_BASE_19  0x240
#define WB_SCL0_BLUR_COEF_01_BASE_20  0x244
#define WB_SCL0_BLUR_COEF_01_BASE_21  0x248
#define WB_SCL0_BLUR_COEF_01_BASE_22  0x24c
#define WB_SCL0_BLUR_COEF_01_BASE_23  0x250
#define WB_SCL0_BLUR_COEF_01_BASE_24  0x254
#define WB_SCL0_BLUR_COEF_01_BASE_25  0x258
#define WB_SCL0_BLUR_COEF_01_BASE_26  0x25c
#define WB_SCL0_BLUR_COEF_01_BASE_27  0x260
#define WB_SCL0_BLUR_COEF_01_BASE_28  0x264
#define WB_SCL0_BLUR_COEF_01_BASE_29  0x268
#define WB_SCL0_BLUR_COEF_01_BASE_30  0x26c
#define WB_SCL0_BLUR_COEF_01_BASE_31  0x270
#define WB_SCL0_BLUR_COEF_01_BASE_32  0x274
#define WB_SCL0_BLUR_COEF_01_BASE_33  0x278
#define WB_SCL0_BLUR_COEF_01_BASE_34  0x27c
#define WB_SCL0_BLUR_COEF_01_BASE_35  0x280
#define WB_SCL0_BLUR_COEF_01_BASE_36  0x284
#define WB_SCL0_BLUR_COEF_01_BASE_37  0x288
#define WB_SCL0_BLUR_COEF_01_BASE_38  0x28c
#define WB_SCL0_BLUR_COEF_01_BASE_39  0x290
#define WB_SCL0_BLUR_COEF_01_BASE_40  0x294
#define WB_SCL0_BLUR_COEF_01_BASE_41  0x298
#define WB_SCL0_BLUR_COEF_01_BASE_42  0x29c
#define WB_SCL0_BLUR_COEF_01_BASE_43  0x2a0
#define WB_SCL0_BLUR_COEF_01_BASE_44  0x2a4
#define WB_SCL0_BLUR_COEF_01_BASE_45  0x2a8
#define WB_SCL0_BLUR_COEF_01_BASE_46  0x2ac
#define WB_SCL0_BLUR_COEF_01_BASE_47  0x2b0
#define WB_SCL0_BLUR_COEF_01_BASE_48  0x2b4
#define WB_SCL0_BLUR_COEF_01_BASE_49  0x2b8
#define WB_SCL0_BLUR_COEF_01_BASE_50  0x2bc
#define WB_SCL0_BLUR_COEF_01_BASE_51  0x2c0
#define WB_SCL0_BLUR_COEF_01_BASE_52  0x2c4
#define WB_SCL0_BLUR_COEF_01_BASE_53  0x2c8
#define WB_SCL0_BLUR_COEF_01_BASE_54  0x2cc
#define WB_SCL0_BLUR_COEF_01_BASE_55  0x2d0
#define WB_SCL0_BLUR_COEF_01_BASE_56  0x2d4
#define WB_SCL0_BLUR_COEF_01_BASE_57  0x2d8
#define WB_SCL0_BLUR_COEF_01_BASE_58  0x2dc
#define WB_SCL0_BLUR_COEF_01_BASE_59  0x2e0
#define WB_SCL0_BLUR_COEF_01_BASE_60  0x2e4
#define WB_SCL0_BLUR_COEF_01_BASE_61  0x2e8
#define WB_SCL0_BLUR_COEF_01_BASE_62  0x2ec
#define WB_SCL0_BLUR_COEF_01_BASE_63  0x2f0
/* part 'WB_SCL0_BLUR_COEF_01' defines */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_0_25_SHIFT 0
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_0_25_MASK  0x000007ff /* wb_scl0_dnblur_array_coef_01_0_25, RW, 11 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_1_25_SHIFT 11
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_01_25_WB_SCL0_DNBLUR_ARRAY_COEF_01_1_25_MASK  0x003ff800 /* wb_scl0_dnblur_array_coef_01_1_25, RW, 11 bit */
/* <--- part 'WB_SCL0_BLUR_COEF_01' declare */

/* part 'WB_SCL0_BLUR_COEF_00' declare --> */
#define WB_SCL0_BLUR_COEF_00_BASE_0   0x148
#define WB_SCL0_BLUR_COEF_00_BASE_1   0x14c
#define WB_SCL0_BLUR_COEF_00_BASE_2   0x150
#define WB_SCL0_BLUR_COEF_00_BASE_3   0x154
#define WB_SCL0_BLUR_COEF_00_BASE_4   0x158
#define WB_SCL0_BLUR_COEF_00_BASE_5   0x15c
#define WB_SCL0_BLUR_COEF_00_BASE_6   0x160
#define WB_SCL0_BLUR_COEF_00_BASE_7   0x164
#define WB_SCL0_BLUR_COEF_00_BASE_8   0x168
#define WB_SCL0_BLUR_COEF_00_BASE_9   0x16c
#define WB_SCL0_BLUR_COEF_00_BASE_10  0x170
#define WB_SCL0_BLUR_COEF_00_BASE_11  0x174
#define WB_SCL0_BLUR_COEF_00_BASE_12  0x178
#define WB_SCL0_BLUR_COEF_00_BASE_13  0x17c
#define WB_SCL0_BLUR_COEF_00_BASE_14  0x180
#define WB_SCL0_BLUR_COEF_00_BASE_15  0x184
#define WB_SCL0_BLUR_COEF_00_BASE_16  0x188
#define WB_SCL0_BLUR_COEF_00_BASE_17  0x18c
#define WB_SCL0_BLUR_COEF_00_BASE_18  0x190
#define WB_SCL0_BLUR_COEF_00_BASE_19  0x194
#define WB_SCL0_BLUR_COEF_00_BASE_20  0x198
#define WB_SCL0_BLUR_COEF_00_BASE_21  0x19c
#define WB_SCL0_BLUR_COEF_00_BASE_22  0x1a0
#define WB_SCL0_BLUR_COEF_00_BASE_23  0x1a4
#define WB_SCL0_BLUR_COEF_00_BASE_24  0x1a8
#define WB_SCL0_BLUR_COEF_00_BASE_25  0x1ac
#define WB_SCL0_BLUR_COEF_00_BASE_26  0x1b0
#define WB_SCL0_BLUR_COEF_00_BASE_27  0x1b4
#define WB_SCL0_BLUR_COEF_00_BASE_28  0x1b8
#define WB_SCL0_BLUR_COEF_00_BASE_29  0x1bc
#define WB_SCL0_BLUR_COEF_00_BASE_30  0x1c0
#define WB_SCL0_BLUR_COEF_00_BASE_31  0x1c4
#define WB_SCL0_BLUR_COEF_00_BASE_32  0x1c8
#define WB_SCL0_BLUR_COEF_00_BASE_33  0x1cc
#define WB_SCL0_BLUR_COEF_00_BASE_34  0x1d0
#define WB_SCL0_BLUR_COEF_00_BASE_35  0x1d4
#define WB_SCL0_BLUR_COEF_00_BASE_36  0x1d8
#define WB_SCL0_BLUR_COEF_00_BASE_37  0x1dc
#define WB_SCL0_BLUR_COEF_00_BASE_38  0x1e0
#define WB_SCL0_BLUR_COEF_00_BASE_39  0x1e4
#define WB_SCL0_BLUR_COEF_00_BASE_40  0x1e8
#define WB_SCL0_BLUR_COEF_00_BASE_41  0x1ec
#define WB_SCL0_BLUR_COEF_00_BASE_42  0x1f0
/* part 'WB_SCL0_BLUR_COEF_00' defines */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_0_4_SHIFT 0
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_0_4_MASK  0x000003ff /* wb_scl0_dnblur_array_coef_00_0_4, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_SHIFT 10
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_1_4_MASK  0x000ffc00 /* wb_scl0_dnblur_array_coef_00_1_4, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_2_4_SHIFT 20
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_00_4_WB_SCL0_DNBLUR_ARRAY_COEF_00_2_4_MASK  0x3ff00000 /* wb_scl0_dnblur_array_coef_00_2_4, RW, 10 bit */
/* <--- part 'WB_SCL0_BLUR_COEF_00' declare */

/* part 'WB_SCL1_BLUR_COEF_02' declare --> */
#define WB_SCL1_BLUR_COEF_02_BASE_0   0x64c
#define WB_SCL1_BLUR_COEF_02_BASE_1   0x650
#define WB_SCL1_BLUR_COEF_02_BASE_2   0x654
#define WB_SCL1_BLUR_COEF_02_BASE_3   0x658
#define WB_SCL1_BLUR_COEF_02_BASE_4   0x65c
#define WB_SCL1_BLUR_COEF_02_BASE_5   0x660
#define WB_SCL1_BLUR_COEF_02_BASE_6   0x664
#define WB_SCL1_BLUR_COEF_02_BASE_7   0x668
#define WB_SCL1_BLUR_COEF_02_BASE_8   0x66c
#define WB_SCL1_BLUR_COEF_02_BASE_9   0x670
#define WB_SCL1_BLUR_COEF_02_BASE_10  0x674
#define WB_SCL1_BLUR_COEF_02_BASE_11  0x678
#define WB_SCL1_BLUR_COEF_02_BASE_12  0x67c
#define WB_SCL1_BLUR_COEF_02_BASE_13  0x680
#define WB_SCL1_BLUR_COEF_02_BASE_14  0x684
#define WB_SCL1_BLUR_COEF_02_BASE_15  0x688
#define WB_SCL1_BLUR_COEF_02_BASE_16  0x68c
#define WB_SCL1_BLUR_COEF_02_BASE_17  0x690
#define WB_SCL1_BLUR_COEF_02_BASE_18  0x694
#define WB_SCL1_BLUR_COEF_02_BASE_19  0x698
#define WB_SCL1_BLUR_COEF_02_BASE_20  0x69c
#define WB_SCL1_BLUR_COEF_02_BASE_21  0x6a0
#define WB_SCL1_BLUR_COEF_02_BASE_22  0x6a4
#define WB_SCL1_BLUR_COEF_02_BASE_23  0x6a8
#define WB_SCL1_BLUR_COEF_02_BASE_24  0x6ac
#define WB_SCL1_BLUR_COEF_02_BASE_25  0x6b0
#define WB_SCL1_BLUR_COEF_02_BASE_26  0x6b4
#define WB_SCL1_BLUR_COEF_02_BASE_27  0x6b8
#define WB_SCL1_BLUR_COEF_02_BASE_28  0x6bc
#define WB_SCL1_BLUR_COEF_02_BASE_29  0x6c0
#define WB_SCL1_BLUR_COEF_02_BASE_30  0x6c4
#define WB_SCL1_BLUR_COEF_02_BASE_31  0x6c8
#define WB_SCL1_BLUR_COEF_02_BASE_32  0x6cc
#define WB_SCL1_BLUR_COEF_02_BASE_33  0x6d0
#define WB_SCL1_BLUR_COEF_02_BASE_34  0x6d4
#define WB_SCL1_BLUR_COEF_02_BASE_35  0x6d8
#define WB_SCL1_BLUR_COEF_02_BASE_36  0x6dc
#define WB_SCL1_BLUR_COEF_02_BASE_37  0x6e0
#define WB_SCL1_BLUR_COEF_02_BASE_38  0x6e4
#define WB_SCL1_BLUR_COEF_02_BASE_39  0x6e8
#define WB_SCL1_BLUR_COEF_02_BASE_40  0x6ec
#define WB_SCL1_BLUR_COEF_02_BASE_41  0x6f0
#define WB_SCL1_BLUR_COEF_02_BASE_42  0x6f4
#define WB_SCL1_BLUR_COEF_02_BASE_43  0x6f8
#define WB_SCL1_BLUR_COEF_02_BASE_44  0x6fc
#define WB_SCL1_BLUR_COEF_02_BASE_45  0x700
#define WB_SCL1_BLUR_COEF_02_BASE_46  0x704
#define WB_SCL1_BLUR_COEF_02_BASE_47  0x708
#define WB_SCL1_BLUR_COEF_02_BASE_48  0x70c
#define WB_SCL1_BLUR_COEF_02_BASE_49  0x710
#define WB_SCL1_BLUR_COEF_02_BASE_50  0x714
#define WB_SCL1_BLUR_COEF_02_BASE_51  0x718
#define WB_SCL1_BLUR_COEF_02_BASE_52  0x71c
#define WB_SCL1_BLUR_COEF_02_BASE_53  0x720
#define WB_SCL1_BLUR_COEF_02_BASE_54  0x724
#define WB_SCL1_BLUR_COEF_02_BASE_55  0x728
#define WB_SCL1_BLUR_COEF_02_BASE_56  0x72c
#define WB_SCL1_BLUR_COEF_02_BASE_57  0x730
#define WB_SCL1_BLUR_COEF_02_BASE_58  0x734
#define WB_SCL1_BLUR_COEF_02_BASE_59  0x738
#define WB_SCL1_BLUR_COEF_02_BASE_60  0x73c
#define WB_SCL1_BLUR_COEF_02_BASE_61  0x740
#define WB_SCL1_BLUR_COEF_02_BASE_62  0x744
#define WB_SCL1_BLUR_COEF_02_BASE_63  0x748
/* part 'WB_SCL1_BLUR_COEF_02' defines */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_0_43_SHIFT 0
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_0_43_MASK  0x000007ff /* wb_scl1_dnblur_array_coef_02_0_43, RW, 11 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_1_43_SHIFT 11
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_02_43_WB_SCL1_DNBLUR_ARRAY_COEF_02_1_43_MASK  0x003ff800 /* wb_scl1_dnblur_array_coef_02_1_43, RW, 11 bit */
/* <--- part 'WB_SCL1_BLUR_COEF_02' declare */

/* part 'WB_SCL1_BLUR_COEF_03' declare --> */
#define WB_SCL1_BLUR_COEF_03_BASE_0   0x74c
#define WB_SCL1_BLUR_COEF_03_BASE_1   0x750
#define WB_SCL1_BLUR_COEF_03_BASE_2   0x754
#define WB_SCL1_BLUR_COEF_03_BASE_3   0x758
#define WB_SCL1_BLUR_COEF_03_BASE_4   0x75c
#define WB_SCL1_BLUR_COEF_03_BASE_5   0x760
#define WB_SCL1_BLUR_COEF_03_BASE_6   0x764
#define WB_SCL1_BLUR_COEF_03_BASE_7   0x768
#define WB_SCL1_BLUR_COEF_03_BASE_8   0x76c
#define WB_SCL1_BLUR_COEF_03_BASE_9   0x770
#define WB_SCL1_BLUR_COEF_03_BASE_10  0x774
#define WB_SCL1_BLUR_COEF_03_BASE_11  0x778
#define WB_SCL1_BLUR_COEF_03_BASE_12  0x77c
#define WB_SCL1_BLUR_COEF_03_BASE_13  0x780
#define WB_SCL1_BLUR_COEF_03_BASE_14  0x784
#define WB_SCL1_BLUR_COEF_03_BASE_15  0x788
#define WB_SCL1_BLUR_COEF_03_BASE_16  0x78c
#define WB_SCL1_BLUR_COEF_03_BASE_17  0x790
#define WB_SCL1_BLUR_COEF_03_BASE_18  0x794
#define WB_SCL1_BLUR_COEF_03_BASE_19  0x798
#define WB_SCL1_BLUR_COEF_03_BASE_20  0x79c
#define WB_SCL1_BLUR_COEF_03_BASE_21  0x7a0
#define WB_SCL1_BLUR_COEF_03_BASE_22  0x7a4
#define WB_SCL1_BLUR_COEF_03_BASE_23  0x7a8
#define WB_SCL1_BLUR_COEF_03_BASE_24  0x7ac
#define WB_SCL1_BLUR_COEF_03_BASE_25  0x7b0
#define WB_SCL1_BLUR_COEF_03_BASE_26  0x7b4
#define WB_SCL1_BLUR_COEF_03_BASE_27  0x7b8
#define WB_SCL1_BLUR_COEF_03_BASE_28  0x7bc
#define WB_SCL1_BLUR_COEF_03_BASE_29  0x7c0
#define WB_SCL1_BLUR_COEF_03_BASE_30  0x7c4
#define WB_SCL1_BLUR_COEF_03_BASE_31  0x7c8
#define WB_SCL1_BLUR_COEF_03_BASE_32  0x7cc
#define WB_SCL1_BLUR_COEF_03_BASE_33  0x7d0
#define WB_SCL1_BLUR_COEF_03_BASE_34  0x7d4
#define WB_SCL1_BLUR_COEF_03_BASE_35  0x7d8
#define WB_SCL1_BLUR_COEF_03_BASE_36  0x7dc
#define WB_SCL1_BLUR_COEF_03_BASE_37  0x7e0
#define WB_SCL1_BLUR_COEF_03_BASE_38  0x7e4
#define WB_SCL1_BLUR_COEF_03_BASE_39  0x7e8
#define WB_SCL1_BLUR_COEF_03_BASE_40  0x7ec
#define WB_SCL1_BLUR_COEF_03_BASE_41  0x7f0
#define WB_SCL1_BLUR_COEF_03_BASE_42  0x7f4
/* part 'WB_SCL1_BLUR_COEF_03' defines */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_0_22_SHIFT 0
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_0_22_MASK  0x000003ff /* wb_scl1_dnblur_array_coef_03_0_22, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_1_22_SHIFT 10
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_1_22_MASK  0x000ffc00 /* wb_scl1_dnblur_array_coef_03_1_22, RW, 10 bit */
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_2_22_SHIFT 20
#define DPU_WB_PIPE_WB_SCL1_BLUR_COEF_03_22_WB_SCL1_DNBLUR_ARRAY_COEF_03_2_22_MASK  0x3ff00000 /* wb_scl1_dnblur_array_coef_03_2_22, RW, 10 bit */
/* <--- part 'WB_SCL1_BLUR_COEF_03' declare */

/* part 'WB_SCL0_BLUR_COEF_02' declare --> */
#define WB_SCL0_BLUR_COEF_02_BASE_0   0x2f4
#define WB_SCL0_BLUR_COEF_02_BASE_1   0x2f8
#define WB_SCL0_BLUR_COEF_02_BASE_2   0x2fc
#define WB_SCL0_BLUR_COEF_02_BASE_3   0x300
#define WB_SCL0_BLUR_COEF_02_BASE_4   0x304
#define WB_SCL0_BLUR_COEF_02_BASE_5   0x308
#define WB_SCL0_BLUR_COEF_02_BASE_6   0x30c
#define WB_SCL0_BLUR_COEF_02_BASE_7   0x310
#define WB_SCL0_BLUR_COEF_02_BASE_8   0x314
#define WB_SCL0_BLUR_COEF_02_BASE_9   0x318
#define WB_SCL0_BLUR_COEF_02_BASE_10  0x31c
#define WB_SCL0_BLUR_COEF_02_BASE_11  0x320
#define WB_SCL0_BLUR_COEF_02_BASE_12  0x324
#define WB_SCL0_BLUR_COEF_02_BASE_13  0x328
#define WB_SCL0_BLUR_COEF_02_BASE_14  0x32c
#define WB_SCL0_BLUR_COEF_02_BASE_15  0x330
#define WB_SCL0_BLUR_COEF_02_BASE_16  0x334
#define WB_SCL0_BLUR_COEF_02_BASE_17  0x338
#define WB_SCL0_BLUR_COEF_02_BASE_18  0x33c
#define WB_SCL0_BLUR_COEF_02_BASE_19  0x340
#define WB_SCL0_BLUR_COEF_02_BASE_20  0x344
#define WB_SCL0_BLUR_COEF_02_BASE_21  0x348
#define WB_SCL0_BLUR_COEF_02_BASE_22  0x34c
#define WB_SCL0_BLUR_COEF_02_BASE_23  0x350
#define WB_SCL0_BLUR_COEF_02_BASE_24  0x354
#define WB_SCL0_BLUR_COEF_02_BASE_25  0x358
#define WB_SCL0_BLUR_COEF_02_BASE_26  0x35c
#define WB_SCL0_BLUR_COEF_02_BASE_27  0x360
#define WB_SCL0_BLUR_COEF_02_BASE_28  0x364
#define WB_SCL0_BLUR_COEF_02_BASE_29  0x368
#define WB_SCL0_BLUR_COEF_02_BASE_30  0x36c
#define WB_SCL0_BLUR_COEF_02_BASE_31  0x370
#define WB_SCL0_BLUR_COEF_02_BASE_32  0x374
#define WB_SCL0_BLUR_COEF_02_BASE_33  0x378
#define WB_SCL0_BLUR_COEF_02_BASE_34  0x37c
#define WB_SCL0_BLUR_COEF_02_BASE_35  0x380
#define WB_SCL0_BLUR_COEF_02_BASE_36  0x384
#define WB_SCL0_BLUR_COEF_02_BASE_37  0x388
#define WB_SCL0_BLUR_COEF_02_BASE_38  0x38c
#define WB_SCL0_BLUR_COEF_02_BASE_39  0x390
#define WB_SCL0_BLUR_COEF_02_BASE_40  0x394
#define WB_SCL0_BLUR_COEF_02_BASE_41  0x398
#define WB_SCL0_BLUR_COEF_02_BASE_42  0x39c
#define WB_SCL0_BLUR_COEF_02_BASE_43  0x3a0
#define WB_SCL0_BLUR_COEF_02_BASE_44  0x3a4
#define WB_SCL0_BLUR_COEF_02_BASE_45  0x3a8
#define WB_SCL0_BLUR_COEF_02_BASE_46  0x3ac
#define WB_SCL0_BLUR_COEF_02_BASE_47  0x3b0
#define WB_SCL0_BLUR_COEF_02_BASE_48  0x3b4
#define WB_SCL0_BLUR_COEF_02_BASE_49  0x3b8
#define WB_SCL0_BLUR_COEF_02_BASE_50  0x3bc
#define WB_SCL0_BLUR_COEF_02_BASE_51  0x3c0
#define WB_SCL0_BLUR_COEF_02_BASE_52  0x3c4
#define WB_SCL0_BLUR_COEF_02_BASE_53  0x3c8
#define WB_SCL0_BLUR_COEF_02_BASE_54  0x3cc
#define WB_SCL0_BLUR_COEF_02_BASE_55  0x3d0
#define WB_SCL0_BLUR_COEF_02_BASE_56  0x3d4
#define WB_SCL0_BLUR_COEF_02_BASE_57  0x3d8
#define WB_SCL0_BLUR_COEF_02_BASE_58  0x3dc
#define WB_SCL0_BLUR_COEF_02_BASE_59  0x3e0
#define WB_SCL0_BLUR_COEF_02_BASE_60  0x3e4
#define WB_SCL0_BLUR_COEF_02_BASE_61  0x3e8
#define WB_SCL0_BLUR_COEF_02_BASE_62  0x3ec
#define WB_SCL0_BLUR_COEF_02_BASE_63  0x3f0
/* part 'WB_SCL0_BLUR_COEF_02' defines */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30(base)             base + 0x00
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_0_30_SHIFT 0
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_0_30_MASK  0x000007ff /* wb_scl0_dnblur_array_coef_02_0_30, RW, 11 bit */
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_1_30_SHIFT 11
#define DPU_WB_PIPE_WB_SCL0_BLUR_COEF_02_30_WB_SCL0_DNBLUR_ARRAY_COEF_02_1_30_MASK  0x003ff800 /* wb_scl0_dnblur_array_coef_02_1_30, RW, 11 bit */
/* <--- part 'WB_SCL0_BLUR_COEF_02' declare */


/**
  * @union       dpu_wb_pipe_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_reg_default_ns_t;
/**
  * @union       dpu_wb_pipe_reload_en_ns_t
  * @address     0x0004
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
} dpu_wb_pipe_reload_en_ns_t;
/**
  * @union       dpu_wb_pipe_force_pulse_t
  * @address     0x0008
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_force_pulse_t;
/**
  * @union       dpu_wb_pipe_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_wb_pipe_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_lbus_err_irq_int_force_t;
/**
  * @union       dpu_wb_pipe_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_wb_pipe_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_lbus_err_irq_int_status_t;
/**
  * @union       dpu_wb_pipe_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_wb_pipe_lbus_err_int_addr_t;
/**
  * @union       dpu_wb_pipe_wb_crop2_en_t
  * @address     0x0040
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop2_en :  1; /* RW, reset: 0x0, wb内的crop0模块enable */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_crop2_en_t;
/**
  * @union       dpu_wb_pipe_wb_crop1_en_t
  * @address     0x0044
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop1_en :  1; /* RW, reset: 0x0, wb内的crop1模块enable */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_crop1_en_t;
/**
  * @union       dpu_wb_pipe_wb_crop0_en_t
  * @address     0x0048
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop0_en :  1; /* RW, reset: 0x0, wb内的crop2模块enable */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_crop0_en_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_en_t
  * @address     0x004c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_en  :  1; /* RW, reset: 0x0, wb内的tmp模块enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_tmg_en_t;
/**
  * @union       dpu_wb_pipe_wb_dither_en_t
  * @address     0x0050
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_en :  1; /* RW, reset: 0x0, wb内的dither模块enable */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_dither_en_t;
/**
  * @union       dpu_wb_pipe_wb_scl0_dnblur_enable_t
  * @address     0x0054
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_enable :  1; /* RW, reset: 0x0, wb内的scl_dnblur模块enable */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_dnblur_enable_t;
/**
  * @union       dpu_wb_pipe_wb_scl1_dnblur_enable_t
  * @address     0x0058
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_enable :  1; /* RW, reset: 0x0, wb内的scl_dnblur模块enable */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_dnblur_enable_t;
/**
  * @union       dpu_wb_pipe_wb_out_format_m_t
  * @address     0x0060
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_out_format_m :  5; /* RW, reset: 0x00, wb输出数据格式 */
        unsigned int reserved_0      : 27; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_out_format_m_t;
/**
  * @union       dpu_wb_pipe_wb_offline_en_t
  * @address     0x0064
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_offline_en :  1; /* RW, reset: 0x0, wb离线enable */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_offline_en_t;
/**
  * @union       dpu_wb_pipe_wb_in_size_t
  * @address     0x0068
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_in_width  : 16; /* RW, reset: 0x0000, wb_输入图像宽度 */
        unsigned int wb_in_height : 16; /* RW, reset: 0x0000, wb_输入图像高度 */
    } reg;
} dpu_wb_pipe_wb_in_size_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_narrow_mode_t
  * @address     0x0070
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_a0          :  8; /* RW, reset: 0x00, 用于RGBA1010102和RGBA5551的alpha转换成2b/1b */
        unsigned int fmt_cvt_a1          :  8; /* RW, reset: 0x00, RGBA1010102 */
        unsigned int fmt_cvt_a2          :  8; /* RW, reset: 0x00, RGBA5551 */
        unsigned int fmt_cvt_narrow_mode :  1; /* RW, reset: 0x0, YUV输出1：narrow mode 0：normal mode */
        unsigned int reserved_0          :  7; /* NA, reserved */
    } reg;
} dpu_wb_pipe_fmt_cvt_narrow_mode_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix0_t
  * @address     0x0074
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix00 : 16; /* RW, reset: 0x0367, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix01 : 16; /* RW, reset: 0x0b71, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix0_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix1_t
  * @address     0x0078
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix02 : 16; /* RW, reset: 0x0128, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix03 : 16; /* RW, reset: 0x0000, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix1_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix2_t
  * @address     0x007c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix10 : 16; /* RW, reset: 0xfe2b, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix11 : 16; /* RW, reset: 0xf9d5, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix2_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix3_t
  * @address     0x0080
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix12 : 16; /* RW, reset: 0x0800, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix13 : 16; /* RW, reset: 0x0080, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix3_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix4_t
  * @address     0x0084
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix20 : 16; /* RW, reset: 0x0800, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix21 : 16; /* RW, reset: 0xf8bc, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix4_t;
/**
  * @union       dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix5_t
  * @address     0x0088
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fmt_cvt_rgb2yuv_matrix22 : 16; /* RW, reset: 0xff44, RGB转YUV使用的矩阵 */
        unsigned int fmt_cvt_rgb2yuv_matrix23 : 16; /* RW, reset: 0x0080, RGB转YUV使用的矩阵 */
    } reg;
} dpu_wb_pipe_fmt_cvt_rgb2yuv_matrix5_t;
/**
  * @union       dpu_wb_pipe_yuv_cvt_coef0_t
  * @address     0x008c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv_cvt_hor_coef0 : 10; /* RW, reset: 0x020, 数据格式转换系数 */
        unsigned int reserved_0        :  6; /* NA, Reserved */
        unsigned int yuv_cvt_hor_coef1 : 10; /* RW, reset: 0x060, 数据格式转换系数 */
        unsigned int reserved_1        :  6; /* NA, reserved */
    } reg;
} dpu_wb_pipe_yuv_cvt_coef0_t;
/**
  * @union       dpu_wb_pipe_yuv_cvt_coef1_t
  * @address     0x0090
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv_cvt_hor_coef2 : 10; /* RW, reset: 0x060, 数据格式转换系数 */
        unsigned int reserved_0        :  6; /* NA, Reserved */
        unsigned int yuv_cvt_ver_coef  : 10; /* RW, reset: 0x080, 数据格式转换系数 */
        unsigned int reserved_1        :  6; /* NA, reserved */
    } reg;
} dpu_wb_pipe_yuv_cvt_coef1_t;
/**
  * @union       dpu_wb_pipe_wb_dither_t
  * @address     0x00a0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_auto_temp_en :  1; /* RW, reset: 0x0, 1: tmp_value change frame by frame */
        unsigned int wb_dither_rot_mode     :  2; /* RW, reset: 0x0, 矩阵可以每4帧旋转一次。0-不旋转,1、2都会旋转,每 4帧完成一次循环 */
        unsigned int wb_dither_mode         :  1; /* RW, reset: 0x0, 0:ARM   1: pattern */
        unsigned int wb_dither_out_dpth0    :  4; /* RW, reset: 0x5, channel R output bit */
        unsigned int wb_dither_out_dpth1    :  4; /* RW, reset: 0x6, channel G output bit */
        unsigned int wb_dither_out_dpth2    :  4; /* RW, reset: 0x5, channel B output bit */
        unsigned int wb_dither_tmp_value    :  7; /* RW, reset: 0x00, Pixel offset in one picture */
        unsigned int reserved_0             :  1; /* NA, Reserved */
        unsigned int wb_dither_pattern_bits :  3; /* RW, reset: 0x6, Max bits in bayer map */
        unsigned int reserved_1             :  5; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_dither_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_1_t
  * @address     0x00a4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map0 :  8; /* RW, reset: 0x00, dither pattern mode init map0 */
        unsigned int wb_dither_bayer_map1 :  8; /* RW, reset: 0x20, dither pattern mode init map1 */
        unsigned int wb_dither_bayer_map2 :  8; /* RW, reset: 0x08, dither pattern mode init map2 */
        unsigned int wb_dither_bayer_map3 :  8; /* RW, reset: 0x28, dither pattern mode init map3 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_1_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_2_t
  * @address     0x00a8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map4 :  8; /* RW, reset: 0x02, dither pattern mode init map4 */
        unsigned int wb_dither_bayer_map5 :  8; /* RW, reset: 0x22, dither pattern mode init map5 */
        unsigned int wb_dither_bayer_map6 :  8; /* RW, reset: 0x0a, dither pattern mode init map6 */
        unsigned int wb_dither_bayer_map7 :  8; /* RW, reset: 0x2a, dither pattern mode init map7 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_2_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_3_t
  * @address     0x00ac
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map8  :  8; /* RW, reset: 0x30, dither pattern mode init map8 */
        unsigned int wb_dither_bayer_map9  :  8; /* RW, reset: 0x10, dither pattern mode init map9 */
        unsigned int wb_dither_bayer_map10 :  8; /* RW, reset: 0x38, dither pattern mode init map10 */
        unsigned int wb_dither_bayer_map11 :  8; /* RW, reset: 0x18, dither pattern mode init map11 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_3_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_4_t
  * @address     0x00b0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map12 :  8; /* RW, reset: 0x32, dither pattern mode init map12 */
        unsigned int wb_dither_bayer_map13 :  8; /* RW, reset: 0x12, dither pattern mode init map13 */
        unsigned int wb_dither_bayer_map14 :  8; /* RW, reset: 0x3a, dither pattern mode init map14 */
        unsigned int wb_dither_bayer_map15 :  8; /* RW, reset: 0x1a, dither pattern mode init map15 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_4_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_5_t
  * @address     0x00b4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map16 :  8; /* RW, reset: 0x0c, dither pattern mode init map16 */
        unsigned int wb_dither_bayer_map17 :  8; /* RW, reset: 0x2c, dither pattern mode init map17 */
        unsigned int wb_dither_bayer_map18 :  8; /* RW, reset: 0x04, dither pattern mode init map18 */
        unsigned int wb_dither_bayer_map19 :  8; /* RW, reset: 0x24, dither pattern mode init map19 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_5_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_6_t
  * @address     0x00b8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map20 :  8; /* RW, reset: 0x0e, dither pattern mode init map20 */
        unsigned int wb_dither_bayer_map21 :  8; /* RW, reset: 0x2e, dither pattern mode init map21 */
        unsigned int wb_dither_bayer_map22 :  8; /* RW, reset: 0x06, dither pattern mode init map22 */
        unsigned int wb_dither_bayer_map23 :  8; /* RW, reset: 0x26, dither pattern mode init map23 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_6_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_7_t
  * @address     0x00bc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map24 :  8; /* RW, reset: 0x3c, dither pattern mode init map24 */
        unsigned int wb_dither_bayer_map25 :  8; /* RW, reset: 0x1c, dither pattern mode init map25 */
        unsigned int wb_dither_bayer_map26 :  8; /* RW, reset: 0x34, dither pattern mode init map26 */
        unsigned int wb_dither_bayer_map27 :  8; /* RW, reset: 0x14, dither pattern mode init map27 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_7_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_8_t
  * @address     0x00c0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map28 :  8; /* RW, reset: 0x3e, dither pattern mode init map28 */
        unsigned int wb_dither_bayer_map29 :  8; /* RW, reset: 0x1e, dither pattern mode init map29 */
        unsigned int wb_dither_bayer_map30 :  8; /* RW, reset: 0x36, dither pattern mode init map30 */
        unsigned int wb_dither_bayer_map31 :  8; /* RW, reset: 0x16, dither pattern mode init map31 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_8_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_9_t
  * @address     0x00c4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map32 :  8; /* RW, reset: 0x03, dither pattern mode init map32 */
        unsigned int wb_dither_bayer_map33 :  8; /* RW, reset: 0x23, dither pattern mode init map33 */
        unsigned int wb_dither_bayer_map34 :  8; /* RW, reset: 0x0b, dither pattern mode init map34 */
        unsigned int wb_dither_bayer_map35 :  8; /* RW, reset: 0x2b, dither pattern mode init map35 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_9_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_10_t
  * @address     0x00c8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map36 :  8; /* RW, reset: 0x01, dither pattern mode init map36 */
        unsigned int wb_dither_bayer_map37 :  8; /* RW, reset: 0x21, dither pattern mode init map37 */
        unsigned int wb_dither_bayer_map38 :  8; /* RW, reset: 0x09, dither pattern mode init map38 */
        unsigned int wb_dither_bayer_map39 :  8; /* RW, reset: 0x29, dither pattern mode init map39 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_10_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_11_t
  * @address     0x00cc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map40 :  8; /* RW, reset: 0x33, dither pattern mode init map40 */
        unsigned int wb_dither_bayer_map41 :  8; /* RW, reset: 0x13, dither pattern mode init map41 */
        unsigned int wb_dither_bayer_map42 :  8; /* RW, reset: 0x3b, dither pattern mode init map42 */
        unsigned int wb_dither_bayer_map43 :  8; /* RW, reset: 0x1b, dither pattern mode init map43 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_11_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_12_t
  * @address     0x00d0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map44 :  8; /* RW, reset: 0x31, dither pattern mode init map44 */
        unsigned int wb_dither_bayer_map45 :  8; /* RW, reset: 0x11, dither pattern mode init map45 */
        unsigned int wb_dither_bayer_map46 :  8; /* RW, reset: 0x39, dither pattern mode init map46 */
        unsigned int wb_dither_bayer_map47 :  8; /* RW, reset: 0x19, dither pattern mode init map47 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_12_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_13_t
  * @address     0x00d4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map48 :  8; /* RW, reset: 0x0f, dither pattern mode init map48 */
        unsigned int wb_dither_bayer_map49 :  8; /* RW, reset: 0x2f, dither pattern mode init map49 */
        unsigned int wb_dither_bayer_map50 :  8; /* RW, reset: 0x07, dither pattern mode init map50 */
        unsigned int wb_dither_bayer_map51 :  8; /* RW, reset: 0x27, dither pattern mode init map51 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_13_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_14_t
  * @address     0x00d8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map52 :  8; /* RW, reset: 0x0d, dither pattern mode init map52 */
        unsigned int wb_dither_bayer_map53 :  8; /* RW, reset: 0x2d, dither pattern mode init map53 */
        unsigned int wb_dither_bayer_map54 :  8; /* RW, reset: 0x05, dither pattern mode init map54 */
        unsigned int wb_dither_bayer_map55 :  8; /* RW, reset: 0x25, dither pattern mode init map55 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_14_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_15_t
  * @address     0x00dc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map56 :  8; /* RW, reset: 0x3f, dither pattern mode init map56 */
        unsigned int wb_dither_bayer_map57 :  8; /* RW, reset: 0x1f, dither pattern mode init map57 */
        unsigned int wb_dither_bayer_map58 :  8; /* RW, reset: 0x37, dither pattern mode init map58 */
        unsigned int wb_dither_bayer_map59 :  8; /* RW, reset: 0x17, dither pattern mode init map59 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_15_t;
/**
  * @union       dpu_wb_pipe_wb_dither_coef_16_t
  * @address     0x00e0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dither_bayer_map60 :  8; /* RW, reset: 0x3d, dither pattern mode init map60 */
        unsigned int wb_dither_bayer_map61 :  8; /* RW, reset: 0x1d, dither pattern mode init map61 */
        unsigned int wb_dither_bayer_map62 :  8; /* RW, reset: 0x35, dither pattern mode init map62 */
        unsigned int wb_dither_bayer_map63 :  8; /* RW, reset: 0x15, dither pattern mode init map63 */
    } reg;
} dpu_wb_pipe_wb_dither_coef_16_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_mode_t
  * @address     0x00f0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_mode        :  1; /* RW, reset: 0x0, wb_tmg_mode */
        unsigned int wb_tmg_first_frame :  1; /* RW, reset: 0x0, wb_tmg_first_frame */
        unsigned int wb_tmg_last_frame  :  1; /* RW, reset: 0x0, wb_tmg_last_frame */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_tmg_mode_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_vfp_vsync_t
  * @address     0x00f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_vsync : 16; /* RW, reset: 0x0000, wb_tmg_vsync */
        unsigned int wb_tmg_vfp   : 16; /* RW, reset: 0x0000, wb_tmg_vfp */
    } reg;
} dpu_wb_pipe_wb_tmg_vfp_vsync_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_vbp_vact_t
  * @address     0x00f8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_vactive : 16; /* RW, reset: 0x0000, wb_tmg_vactive */
        unsigned int wb_tmg_vbp     : 16; /* RW, reset: 0x0000, wb_tmg_vbp */
    } reg;
} dpu_wb_pipe_wb_tmg_vbp_vact_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_hact_t
  * @address     0x00fc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_hactive : 16; /* RW, reset: 0x0000, wb_tmg_hactive */
        unsigned int reserved_0     : 16; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_tmg_hact_t;
/**
  * @union       dpu_wb_pipe_buf_lvl_qos_th0_t
  * @address     0x0100
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf_lvl_qos_th_up0   : 16; /* RW, reset: 0x00a0, buf_lvl_qos_th_up0 */
        unsigned int buf_lvl_qos_th_down0 : 16; /* RW, reset: 0x0060, buf_lvl_qos_th_down0 */
    } reg;
} dpu_wb_pipe_buf_lvl_qos_th0_t;
/**
  * @union       dpu_wb_pipe_buf_lvl_qos_th1_t
  * @address     0x0104
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf_lvl_qos_th_up1   : 16; /* RW, reset: 0x0120, buf_lvl_qos_th_up1 */
        unsigned int buf_lvl_qos_th_down1 : 16; /* RW, reset: 0x00e0, buf_lvl_qos_th_down1 */
    } reg;
} dpu_wb_pipe_buf_lvl_qos_th1_t;
/**
  * @union       dpu_wb_pipe_buf_lvl_qos_th2_t
  * @address     0x0108
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf_lvl_qos_th_up2   : 16; /* RW, reset: 0x01a0, buf_lvl_qos_th_up2 */
        unsigned int buf_lvl_qos_th_down2 : 16; /* RW, reset: 0x0160, buf_lvl_qos_th_down2 */
    } reg;
} dpu_wb_pipe_buf_lvl_qos_th2_t;
/**
  * @union       dpu_wb_pipe_buf_lvl_urgent_th_t
  * @address     0x010c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf_lvl_urgent_th_up   : 16; /* RW, reset: 0x0120, buf_lvl_urgent_th_up */
        unsigned int buf_lvl_urgent_th_down : 16; /* RW, reset: 0x00e0, buf_lvl_urgent_th_down */
    } reg;
} dpu_wb_pipe_buf_lvl_urgent_th_t;
/**
  * @union       dpu_wb_pipe_wb_crop0_ltop_t
  * @address     0x0110
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop0_ltopx : 16; /* RW, reset: 0x0000, crop左上角y坐标 */
        unsigned int wb_crop0_ltopy : 16; /* RW, reset: 0x0000, crop左上角x坐标\ncrop0位于wb输入，scaler前\n（坐标寄存器在wb_crop0_en=1时候有效） */
    } reg;
} dpu_wb_pipe_wb_crop0_ltop_t;
/**
  * @union       dpu_wb_pipe_wb_crop0_rbot_t
  * @address     0x0114
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop0_rbotx : 16; /* RW, reset: 0x0000, crop右下角y坐标 */
        unsigned int wb_crop0_rboty : 16; /* RW, reset: 0x0000, crop右下角x坐标 */
    } reg;
} dpu_wb_pipe_wb_crop0_rbot_t;
/**
  * @union       dpu_wb_pipe_wb_crop1_ltop_t
  * @address     0x0118
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop1_ltopx : 16; /* RW, reset: 0x0000, crop左上角y坐标 */
        unsigned int wb_crop1_ltopy : 16; /* RW, reset: 0x0000, crop左上角x坐标\ncrop1位于dat_cvt之前\n（坐标寄存器在wb_crop1_en=1时候有效） */
    } reg;
} dpu_wb_pipe_wb_crop1_ltop_t;
/**
  * @union       dpu_wb_pipe_wb_crop1_rbot_t
  * @address     0x011c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop1_rbotx : 16; /* RW, reset: 0x0000, crop右下角y坐标 */
        unsigned int wb_crop1_rboty : 16; /* RW, reset: 0x0000, crop右下角x坐标 */
    } reg;
} dpu_wb_pipe_wb_crop1_rbot_t;
/**
  * @union       dpu_wb_pipe_wb_crop2_ltop_t
  * @address     0x0120
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop2_ltopx : 16; /* RW, reset: 0x0000, crop左上角y坐标，yuv需要2对齐 */
        unsigned int wb_crop2_ltopy : 16; /* RW, reset: 0x0000, crop左上角x坐标\ncrop2位于dat_cvt之后\n（坐标寄存器在wb_crop2_en=1时候有效）,yuv需要2对齐 */
    } reg;
} dpu_wb_pipe_wb_crop2_ltop_t;
/**
  * @union       dpu_wb_pipe_wb_crop2_rbot_t
  * @address     0x0124
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_crop2_rbotx : 16; /* RW, reset: 0x0000, crop右下角y坐标 */
        unsigned int wb_crop2_rboty : 16; /* RW, reset: 0x0000, crop右下角x坐标 */
    } reg;
} dpu_wb_pipe_wb_crop2_rbot_t;
/**
  * @union       dpu_wb_pipe_wb_scl0_dnblur_input_size_t
  * @address     0x0130
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_input_width  : 10; /* RW, reset: 0x000, 输入图像宽度 */
        unsigned int wb_scl0_dnblur_input_height : 13; /* RW, reset: 0x0000, 输入图像高度 */
        unsigned int reserved_0                  :  9; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_dnblur_input_size_t;
/**
  * @union       dpu_wb_pipe_wb_scl0_dnblur_output_size_t
  * @address     0x0134
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_output_width  :  9; /* RW, reset: 0x000, 输出图像宽度 */
        unsigned int wb_scl0_dnblur_output_height : 13; /* RW, reset: 0x0000, 输出图像高度 */
        unsigned int reserved_0                   : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_dnblur_output_size_t;
/**
  * @union       dpu_wb_pipe_wb_scl1_dnblur_input_size_t
  * @address     0x0138
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_input_width  : 10; /* RW, reset: 0x000, 输入图像宽度 */
        unsigned int wb_scl1_dnblur_input_height : 13; /* RW, reset: 0x0000, 输入图像高度 */
        unsigned int reserved_0                  :  9; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_dnblur_input_size_t;
/**
  * @union       dpu_wb_pipe_wb_scl1_dnblur_output_size_t
  * @address     0x013c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_output_width  :  9; /* RW, reset: 0x000, 输出图像宽度 */
        unsigned int wb_scl1_dnblur_output_height : 13; /* RW, reset: 0x0000, 输出图像高度 */
        unsigned int reserved_0                   : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_dnblur_output_size_t;
/**
  * @union       dpu_wb_pipe_wb_scl0_dnblur_step_t
  * @address     0x0140
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_step_hori : 13; /* RW, reset: 0x0400, 水平移动步长 */
        unsigned int wb_scl0_dnblur_step_vert : 13; /* RW, reset: 0x0400, 垂直移动步长 */
        unsigned int reserved_0               :  6; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_dnblur_step_t;
/**
  * @union       dpu_wb_pipe_wb_scl1_dnblur_step_t
  * @address     0x0144
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_step_hori : 13; /* RW, reset: 0x0400, 水平移动步长 */
        unsigned int wb_scl1_dnblur_step_vert : 13; /* RW, reset: 0x0400, 垂直移动步长 */
        unsigned int reserved_0               :  6; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_dnblur_step_t;
/**
  * @union       dpu_wb_pipe_reserved_t
  * @address     0x07f8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32; /* NA, reserved */
    } reg;
} dpu_wb_pipe_reserved_t;
/**
  * @union       dpu_wb_pipe_wb_dbg_bus0_t
  * @address     0x07fc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus0 : 32; /* RO, reset: 0x00000000, wb维测功能 */
    } reg;
} dpu_wb_pipe_wb_dbg_bus0_t;
/**
  * @union       dpu_wb_pipe_wb_dbg_bus1_t
  * @address     0x0800
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus1 : 32; /* RO, reset: 0x00000000, wb维测功能 */
    } reg;
} dpu_wb_pipe_wb_dbg_bus1_t;
/**
  * @union       dpu_wb_pipe_wb_dbg_bus2_t
  * @address     0x0804
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus2 : 24; /* RO, reset: 0xaaaa28, wb维测功能 */
        unsigned int reserved_0  :  8; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_dbg_bus2_t;
/**
  * @union       dpu_wb_pipe_wb_tmg_sw_clr_t
  * @address     0x080c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_tmg_sw_clr :  1; /* W1P, reset: 0x0, write 1 :wb tmg sw clear */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_tmg_sw_clr_t;
/**
  * @union       dpu_wb_pipe_crc_manager_ctrl_t
  * @address     0x0810
  * @brief       CRC_MANAGER IP 控制接口
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_cal_en          :  1; /* RW, reset: 0x0, CRC_MANAGER IP使能 */
        unsigned int data_w38_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*38bit的CRC计算单元的输入CHN_2_38_NUM通道数进行配置选择，只选择一路做CRC计算：\n3‘d7 : 选择第8个channel\n3‘d6 : 选择第7个channel\n3‘d5 : 选择第6个channel\n3‘d4 : 选择第5个channel\n3‘d3:  选择第4个channel\n3‘d2 : 选择第3个channel\n3‘d1 : 选择第2个channel\n3‘d0: 选择第1个channel （默认） */
        unsigned int data_w32_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*32bit的CRC计算单元的输入CHN_2_32_NUM通道数进行配置选择，只选择一路做CRC计算：\n3‘d7 : 选择第8个channel\n3‘d6 : 选择第7个channel\n3‘d5 : 选择第6个channel\n3‘d4 : 选择第5个channel\n3‘d3:  选择第4个channel\n3‘d2 : 选择第3个channel\n3‘d1 : 选择第2个channel\n3‘d0: 选择第1个channel（默认） */
        unsigned int reserved_0          : 25; /* NA, reserved */
    } reg;
} dpu_wb_pipe_crc_manager_ctrl_t;
/**
  * @union       dpu_wb_pipe_crc_manager_30_2p_init_t
  * @address     0x0814
  * @brief       CRC_MANAGER IP INIT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_2p_init : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块init配置：\n[31:16]:对应高38bit数据的CRC计算init \n[15:0]:对应低38bit数据的CRC计算init */
    } reg;
} dpu_wb_pipe_crc_manager_30_2p_init_t;
/**
  * @union       dpu_wb_pipe_crc_manager_30_2p_xor_out_t
  * @address     0x0818
  * @brief       CRC_MANAGER IP XOR_OUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_38_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块xor_out配置：\n[31:16]:对应高38bit数据的CRC16检测模块输出结果的xor_out配置\n[15:0]:对应低38bit数据的CRC16检测模块输出结果的xor_out配置 */
    } reg;
} dpu_wb_pipe_crc_manager_30_2p_xor_out_t;
/**
  * @union       dpu_wb_pipe_crc_manager_36_2p_init_t
  * @address     0x081c
  * @brief       CRC_MANAGER IP INIT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_32_2p_init : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块init配置：\n[31:16]:对应高32bit数据的CRC计算init \n[15:0]:对应低32bit数据的CRC计算init */
    } reg;
} dpu_wb_pipe_crc_manager_36_2p_init_t;
/**
  * @union       dpu_wb_pipe_crc_manager_36_2p_xor_out_t
  * @address     0x0820
  * @brief       CRC_MANAGER IP XOR_OUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_32_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC场景下2个CRC16检测模块xor_out配置：\n[31:16]:对应高32bit数据的CRC16检测模块输出结果的xor_out配置\n[15:0]:对应低32bit数据的CRC16检测模块输出结果的xor_out配置 */
    } reg;
} dpu_wb_pipe_crc_manager_36_2p_xor_out_t;
/**
  * @union       dpu_wb_pipe_crc_manager_30_out_2p_t
  * @address     0x0824
  * @brief       CRC_MANAGER IP CRC结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_2p : 32; /* RO, reset: 0x00000000, 2PPC场景下2个CRC16计算单元的计算结果 */
    } reg;
} dpu_wb_pipe_crc_manager_30_out_2p_t;
/**
  * @union       dpu_wb_pipe_crc_manager_36_out_2p_t
  * @address     0x0828
  * @brief       CRC_MANAGER IP CRC结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w32_out_2p : 32; /* RO, reset: 0x00000000, 2PPC场景下2个CRC16计算单元的计算结果 */
    } reg;
} dpu_wb_pipe_crc_manager_36_out_2p_t;

/*part 'WB_SCL0_BLUR_COEF_03' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl0_blur_coef_03_0_t
  * @address     0x03f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_array_coef_03_0_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_03_1_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_03_2_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       :  2; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_blur_coef_03_0_t;
/*<-- part 'WB_SCL0_BLUR_COEF_03' end*/

/*part 'WB_SCL1_BLUR_COEF_00' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl1_blur_coef_00_0_t
  * @address     0x04a0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_array_coef_00_0_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_00_1_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_00_2_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       :  2; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_blur_coef_00_0_t;
/*<-- part 'WB_SCL1_BLUR_COEF_00' end*/

/*part 'WB_SCL1_BLUR_COEF_01' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl1_blur_coef_01_0_t
  * @address     0x054c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_array_coef_01_0_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_01_1_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_blur_coef_01_0_t;
/*<-- part 'WB_SCL1_BLUR_COEF_01' end*/

/*part 'WB_SCL0_BLUR_COEF_01' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl0_blur_coef_01_0_t
  * @address     0x01f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_array_coef_01_0_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_01_1_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_blur_coef_01_0_t;
/*<-- part 'WB_SCL0_BLUR_COEF_01' end*/

/*part 'WB_SCL0_BLUR_COEF_00' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl0_blur_coef_00_0_t
  * @address     0x0148
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_array_coef_00_0_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_00_1_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_00_2_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       :  2; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_blur_coef_00_0_t;
/*<-- part 'WB_SCL0_BLUR_COEF_00' end*/

/*part 'WB_SCL1_BLUR_COEF_02' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl1_blur_coef_02_0_t
  * @address     0x064c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_array_coef_02_0_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_02_1_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_blur_coef_02_0_t;
/*<-- part 'WB_SCL1_BLUR_COEF_02' end*/

/*part 'WB_SCL1_BLUR_COEF_03' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl1_blur_coef_03_0_t
  * @address     0x074c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl1_dnblur_array_coef_03_0_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_03_1_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl1_dnblur_array_coef_03_2_0 : 10; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       :  2; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl1_blur_coef_03_0_t;
/*<-- part 'WB_SCL1_BLUR_COEF_03' end*/

/*part 'WB_SCL0_BLUR_COEF_02' start --> */
/**
  * @union       dpu_wb_pipe_wb_scl0_blur_coef_02_0_t
  * @address     0x02f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_scl0_dnblur_array_coef_02_0_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int wb_scl0_dnblur_array_coef_02_1_0 : 11; /* RW, reset: 0x100, 插值系数表 */
        unsigned int reserved_0                       : 10; /* NA, reserved */
    } reg;
} dpu_wb_pipe_wb_scl0_blur_coef_02_0_t;
/*<-- part 'WB_SCL0_BLUR_COEF_02' end*/

#endif /* __DPU_WB_PIPE_REGIF_H__ */
