/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_composer_x
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2024-12-19 19:23:44
 * author/date  : 2024.9.02/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_COMPOSER_X_REGIF_H__
#define __DPU_COMPOSER_X_REGIF_H__

#define DPU_COMPOSER_X_REG_DEFAULT_NS                         0x0000
#define DPU_COMPOSER_X_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                              0 /* reg_default_ns, W1P, 1 bit */
#define DPU_COMPOSER_X_REG_DEFAULT_SE                         0x0004
#define DPU_COMPOSER_X_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                              0 /* reg_default_se, W1P, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_NS                           0x000c
#define DPU_COMPOSER_X_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                               0
#define DPU_COMPOSER_X_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                                0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                               1
#define DPU_COMPOSER_X_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                                0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                                2
#define DPU_COMPOSER_X_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                 0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_SE                           0x0010
#define DPU_COMPOSER_X_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                            0
#define DPU_COMPOSER_X_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                             0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                            1
#define DPU_COMPOSER_X_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                             0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_COMPOSER_X_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                             2
#define DPU_COMPOSER_X_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                              0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_COMPOSER_X_FORCE_PULSE                            0x0014
#define DPU_COMPOSER_X_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                             0 /* force_update_pulse, W1P, 1 bit */
#define DPU_COMPOSER_X_FORCE_PULSE_SE                         0x0018
#define DPU_COMPOSER_X_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                       0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_COMPOSER_X_SECU_EN                                0x001c
#define DPU_COMPOSER_X_SECU_EN_SECU_EN_0_SHIFT                                          0
#define DPU_COMPOSER_X_SECU_EN_SECU_EN_0_MASK                                           0x00000001 /* secu_en_0, RW, 1 bit */
#define DPU_COMPOSER_X_SECU_EN_SECU_EN_1_SHIFT                                          1
#define DPU_COMPOSER_X_SECU_EN_SECU_EN_1_MASK                                           0x00000002 /* secu_en_1, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_EN                                0x0040
#define DPU_COMPOSER_X_CMPS_EN_MODULE_ENABLE_SHIFT                                      0
#define DPU_COMPOSER_X_CMPS_EN_MODULE_ENABLE_MASK                                       0x00000001 /* module_enable, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_SIZE                              0x0044
#define DPU_COMPOSER_X_CMPS_SIZE_DST_W_SHIFT                                            0
#define DPU_COMPOSER_X_CMPS_SIZE_DST_W_MASK                                             0x0000ffff /* dst_w, RW, 16 bit */
#define DPU_COMPOSER_X_CMPS_SIZE_DST_H_SHIFT                                            16
#define DPU_COMPOSER_X_CMPS_SIZE_DST_H_MASK                                             0xffff0000 /* dst_h, RW, 16 bit */
#define DPU_COMPOSER_X_BG_COLOR_R                             0x0048
#define DPU_COMPOSER_X_BG_COLOR_R_BG_COLOR_R_SHIFT                                      0
#define DPU_COMPOSER_X_BG_COLOR_R_BG_COLOR_R_MASK                                       0x000003ff /* bg_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_BG_COLOR_G                             0x004c
#define DPU_COMPOSER_X_BG_COLOR_G_BG_COLOR_G_SHIFT                                      0
#define DPU_COMPOSER_X_BG_COLOR_G_BG_COLOR_G_MASK                                       0x000003ff /* bg_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_BG_COLOR_B                             0x0050
#define DPU_COMPOSER_X_BG_COLOR_B_BG_COLOR_B_SHIFT                                      0
#define DPU_COMPOSER_X_BG_COLOR_B_BG_COLOR_B_MASK                                       0x000003ff /* bg_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_BG_COLOR_A                             0x0054
#define DPU_COMPOSER_X_BG_COLOR_A_BG_COLOR_A_SHIFT                                      0
#define DPU_COMPOSER_X_BG_COLOR_A_BG_COLOR_A_MASK                                       0x000000ff /* bg_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR0_X_START_END                       0x0058
#define DPU_COMPOSER_X_LYR0_X_START_END_LAYER00_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR0_X_START_END_LAYER00_AREA_LEFT_MASK                          0x0000ffff /* layer00_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR0_X_START_END_LAYER00_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR0_X_START_END_LAYER00_AREA_RIGHT_MASK                         0xffff0000 /* layer00_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR0_Y_START_END                       0x005c
#define DPU_COMPOSER_X_LYR0_Y_START_END_LAYER00_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR0_Y_START_END_LAYER00_AREA_TOP_MASK                           0x0000ffff /* layer00_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR0_Y_START_END_LAYER00_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR0_Y_START_END_LAYER00_AREA_BOTTOM_MASK                        0xffff0000 /* layer00_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR0_SOLID_R                           0x0060
#define DPU_COMPOSER_X_LYR0_SOLID_R_LAYER00_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR0_SOLID_R_LAYER00_SOLID_COLOR_R_MASK                          0x000003ff /* layer00_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR0_SOLID_G                           0x0064
#define DPU_COMPOSER_X_LYR0_SOLID_G_LAYER00_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR0_SOLID_G_LAYER00_SOLID_COLOR_G_MASK                          0x000003ff /* layer00_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR0_SOLID_B_A                         0x0068
#define DPU_COMPOSER_X_LYR0_SOLID_B_A_LAYER00_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR0_SOLID_B_A_LAYER00_SOLID_COLOR_B_MASK                        0x000003ff /* layer00_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR0_SOLID_B_A_LAYER00_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR0_SOLID_B_A_LAYER00_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer00_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR0_BLEND                             0x006c
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_BLEND_SEL_MASK                                0x00000003 /* layer00_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_BLEND_MODE_MASK                               0x0000000c /* layer00_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer00_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_ALPHA_RATIO_MASK                              0x00001fe0 /* layer00_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR0_BLEND_LAYER00_LAYER_ALPHA_MASK                              0x001fe000 /* layer00_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR0_CTRL                              0x0070
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_EN_MASK                                        0x00000001 /* layer00_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_DMA_ID_MASK                                    0x0000001e /* layer00_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_SOLID_EN_MASK                                  0x00000020 /* layer00_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR0_CTRL_LAYER00_SOLID_AREA_MODE_MASK                           0x00000040 /* layer00_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR1_X_START_END                       0x0074
#define DPU_COMPOSER_X_LYR1_X_START_END_LAYER01_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR1_X_START_END_LAYER01_AREA_LEFT_MASK                          0x0000ffff /* layer01_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR1_X_START_END_LAYER01_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR1_X_START_END_LAYER01_AREA_RIGHT_MASK                         0xffff0000 /* layer01_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR1_Y_START_END                       0x0078
#define DPU_COMPOSER_X_LYR1_Y_START_END_LAYER01_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR1_Y_START_END_LAYER01_AREA_TOP_MASK                           0x0000ffff /* layer01_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR1_Y_START_END_LAYER01_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR1_Y_START_END_LAYER01_AREA_BOTTOM_MASK                        0xffff0000 /* layer01_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR1_SOLID_R                           0x007c
#define DPU_COMPOSER_X_LYR1_SOLID_R_LAYER01_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR1_SOLID_R_LAYER01_SOLID_COLOR_R_MASK                          0x000003ff /* layer01_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR1_SOLID_G                           0x0080
#define DPU_COMPOSER_X_LYR1_SOLID_G_LAYER01_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR1_SOLID_G_LAYER01_SOLID_COLOR_G_MASK                          0x000003ff /* layer01_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR1_SOLID_B_A                         0x0084
#define DPU_COMPOSER_X_LYR1_SOLID_B_A_LAYER01_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR1_SOLID_B_A_LAYER01_SOLID_COLOR_B_MASK                        0x000003ff /* layer01_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR1_SOLID_B_A_LAYER01_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR1_SOLID_B_A_LAYER01_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer01_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR1_BLEND                             0x0088
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_BLEND_SEL_MASK                                0x00000003 /* layer01_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_BLEND_MODE_MASK                               0x0000000c /* layer01_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer01_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_ALPHA_RATIO_MASK                              0x00001fe0 /* layer01_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR1_BLEND_LAYER01_LAYER_ALPHA_MASK                              0x001fe000 /* layer01_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR1_CTRL                              0x008c
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_EN_MASK                                        0x00000001 /* layer01_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_DMA_ID_MASK                                    0x0000001e /* layer01_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_SOLID_EN_MASK                                  0x00000020 /* layer01_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR1_CTRL_LAYER01_SOLID_AREA_MODE_MASK                           0x00000040 /* layer01_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR2_X_START_END                       0x0090
#define DPU_COMPOSER_X_LYR2_X_START_END_LAYER02_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR2_X_START_END_LAYER02_AREA_LEFT_MASK                          0x0000ffff /* layer02_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR2_X_START_END_LAYER02_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR2_X_START_END_LAYER02_AREA_RIGHT_MASK                         0xffff0000 /* layer02_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR2_Y_START_END                       0x0094
#define DPU_COMPOSER_X_LYR2_Y_START_END_LAYER02_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR2_Y_START_END_LAYER02_AREA_TOP_MASK                           0x0000ffff /* layer02_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR2_Y_START_END_LAYER02_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR2_Y_START_END_LAYER02_AREA_BOTTOM_MASK                        0xffff0000 /* layer02_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR2_SOLID_R                           0x0098
#define DPU_COMPOSER_X_LYR2_SOLID_R_LAYER02_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR2_SOLID_R_LAYER02_SOLID_COLOR_R_MASK                          0x000003ff /* layer02_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR2_SOLID_G                           0x009c
#define DPU_COMPOSER_X_LYR2_SOLID_G_LAYER02_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR2_SOLID_G_LAYER02_SOLID_COLOR_G_MASK                          0x000003ff /* layer02_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR2_SOLID_B_A                         0x00a0
#define DPU_COMPOSER_X_LYR2_SOLID_B_A_LAYER02_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR2_SOLID_B_A_LAYER02_SOLID_COLOR_B_MASK                        0x000003ff /* layer02_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR2_SOLID_B_A_LAYER02_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR2_SOLID_B_A_LAYER02_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer02_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR2_BLEND                             0x00a4
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_BLEND_SEL_MASK                                0x00000003 /* layer02_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_BLEND_MODE_MASK                               0x0000000c /* layer02_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer02_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_ALPHA_RATIO_MASK                              0x00001fe0 /* layer02_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR2_BLEND_LAYER02_LAYER_ALPHA_MASK                              0x001fe000 /* layer02_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR2_CTRL                              0x00a8
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_EN_MASK                                        0x00000001 /* layer02_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_DMA_ID_MASK                                    0x0000001e /* layer02_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_SOLID_EN_MASK                                  0x00000020 /* layer02_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR2_CTRL_LAYER02_SOLID_AREA_MODE_MASK                           0x00000040 /* layer02_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR3_X_START_END                       0x00ac
#define DPU_COMPOSER_X_LYR3_X_START_END_LAYER03_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR3_X_START_END_LAYER03_AREA_LEFT_MASK                          0x0000ffff /* layer03_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR3_X_START_END_LAYER03_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR3_X_START_END_LAYER03_AREA_RIGHT_MASK                         0xffff0000 /* layer03_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR3_Y_START_END                       0x00b0
#define DPU_COMPOSER_X_LYR3_Y_START_END_LAYER03_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR3_Y_START_END_LAYER03_AREA_TOP_MASK                           0x0000ffff /* layer03_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR3_Y_START_END_LAYER03_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR3_Y_START_END_LAYER03_AREA_BOTTOM_MASK                        0xffff0000 /* layer03_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR3_SOLID_R                           0x00b4
#define DPU_COMPOSER_X_LYR3_SOLID_R_LAYER03_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR3_SOLID_R_LAYER03_SOLID_COLOR_R_MASK                          0x000003ff /* layer03_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR3_SOLID_G                           0x00b8
#define DPU_COMPOSER_X_LYR3_SOLID_G_LAYER03_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR3_SOLID_G_LAYER03_SOLID_COLOR_G_MASK                          0x000003ff /* layer03_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR3_SOLID_B_A                         0x00bc
#define DPU_COMPOSER_X_LYR3_SOLID_B_A_LAYER03_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR3_SOLID_B_A_LAYER03_SOLID_COLOR_B_MASK                        0x000003ff /* layer03_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR3_SOLID_B_A_LAYER03_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR3_SOLID_B_A_LAYER03_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer03_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR3_BLEND                             0x00c0
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_BLEND_SEL_MASK                                0x00000003 /* layer03_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_BLEND_MODE_MASK                               0x0000000c /* layer03_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer03_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_ALPHA_RATIO_MASK                              0x00001fe0 /* layer03_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR3_BLEND_LAYER03_LAYER_ALPHA_MASK                              0x001fe000 /* layer03_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR3_CTRL                              0x00c4
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_EN_MASK                                        0x00000001 /* layer03_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_DMA_ID_MASK                                    0x0000001e /* layer03_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_SOLID_EN_MASK                                  0x00000020 /* layer03_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR3_CTRL_LAYER03_SOLID_AREA_MODE_MASK                           0x00000040 /* layer03_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR4_X_START_END                       0x00c8
#define DPU_COMPOSER_X_LYR4_X_START_END_LAYER04_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR4_X_START_END_LAYER04_AREA_LEFT_MASK                          0x0000ffff /* layer04_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR4_X_START_END_LAYER04_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR4_X_START_END_LAYER04_AREA_RIGHT_MASK                         0xffff0000 /* layer04_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR4_Y_START_END                       0x00cc
#define DPU_COMPOSER_X_LYR4_Y_START_END_LAYER04_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR4_Y_START_END_LAYER04_AREA_TOP_MASK                           0x0000ffff /* layer04_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR4_Y_START_END_LAYER04_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR4_Y_START_END_LAYER04_AREA_BOTTOM_MASK                        0xffff0000 /* layer04_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR4_SOLID_R                           0x00d0
#define DPU_COMPOSER_X_LYR4_SOLID_R_LAYER04_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR4_SOLID_R_LAYER04_SOLID_COLOR_R_MASK                          0x000003ff /* layer04_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR4_SOLID_G                           0x00d4
#define DPU_COMPOSER_X_LYR4_SOLID_G_LAYER04_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR4_SOLID_G_LAYER04_SOLID_COLOR_G_MASK                          0x000003ff /* layer04_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR4_SOLID_B_A                         0x00d8
#define DPU_COMPOSER_X_LYR4_SOLID_B_A_LAYER04_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR4_SOLID_B_A_LAYER04_SOLID_COLOR_B_MASK                        0x000003ff /* layer04_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR4_SOLID_B_A_LAYER04_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR4_SOLID_B_A_LAYER04_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer04_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR4_BLEND                             0x00dc
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_BLEND_SEL_MASK                                0x00000003 /* layer04_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_BLEND_MODE_MASK                               0x0000000c /* layer04_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer04_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_ALPHA_RATIO_MASK                              0x00001fe0 /* layer04_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR4_BLEND_LAYER04_LAYER_ALPHA_MASK                              0x001fe000 /* layer04_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR4_CTRL                              0x00e0
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_EN_MASK                                        0x00000001 /* layer04_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_DMA_ID_MASK                                    0x0000001e /* layer04_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_SOLID_EN_MASK                                  0x00000020 /* layer04_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR4_CTRL_LAYER04_SOLID_AREA_MODE_MASK                           0x00000040 /* layer04_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR5_X_START_END                       0x00e4
#define DPU_COMPOSER_X_LYR5_X_START_END_LAYER05_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR5_X_START_END_LAYER05_AREA_LEFT_MASK                          0x0000ffff /* layer05_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR5_X_START_END_LAYER05_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR5_X_START_END_LAYER05_AREA_RIGHT_MASK                         0xffff0000 /* layer05_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR5_Y_START_END                       0x00e8
#define DPU_COMPOSER_X_LYR5_Y_START_END_LAYER05_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR5_Y_START_END_LAYER05_AREA_TOP_MASK                           0x0000ffff /* layer05_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR5_Y_START_END_LAYER05_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR5_Y_START_END_LAYER05_AREA_BOTTOM_MASK                        0xffff0000 /* layer05_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR5_SOLID_R                           0x00ec
#define DPU_COMPOSER_X_LYR5_SOLID_R_LAYER05_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR5_SOLID_R_LAYER05_SOLID_COLOR_R_MASK                          0x000003ff /* layer05_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR5_SOLID_G                           0x00f0
#define DPU_COMPOSER_X_LYR5_SOLID_G_LAYER05_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR5_SOLID_G_LAYER05_SOLID_COLOR_G_MASK                          0x000003ff /* layer05_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR5_SOLID_B_A                         0x00f4
#define DPU_COMPOSER_X_LYR5_SOLID_B_A_LAYER05_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR5_SOLID_B_A_LAYER05_SOLID_COLOR_B_MASK                        0x000003ff /* layer05_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR5_SOLID_B_A_LAYER05_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR5_SOLID_B_A_LAYER05_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer05_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR5_BLEND                             0x00f8
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_BLEND_SEL_MASK                                0x00000003 /* layer05_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_BLEND_MODE_MASK                               0x0000000c /* layer05_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer05_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_ALPHA_RATIO_MASK                              0x00001fe0 /* layer05_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR5_BLEND_LAYER05_LAYER_ALPHA_MASK                              0x001fe000 /* layer05_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR5_CTRL                              0x00fc
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_EN_MASK                                        0x00000001 /* layer05_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_DMA_ID_MASK                                    0x0000001e /* layer05_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_SOLID_EN_MASK                                  0x00000020 /* layer05_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR5_CTRL_LAYER05_SOLID_AREA_MODE_MASK                           0x00000040 /* layer05_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR6_X_START_END                       0x0100
#define DPU_COMPOSER_X_LYR6_X_START_END_LAYER06_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR6_X_START_END_LAYER06_AREA_LEFT_MASK                          0x0000ffff /* layer06_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR6_X_START_END_LAYER06_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR6_X_START_END_LAYER06_AREA_RIGHT_MASK                         0xffff0000 /* layer06_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR6_Y_START_END                       0x0104
#define DPU_COMPOSER_X_LYR6_Y_START_END_LAYER06_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR6_Y_START_END_LAYER06_AREA_TOP_MASK                           0x0000ffff /* layer06_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR6_Y_START_END_LAYER06_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR6_Y_START_END_LAYER06_AREA_BOTTOM_MASK                        0xffff0000 /* layer06_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR6_SOLID_R                           0x0108
#define DPU_COMPOSER_X_LYR6_SOLID_R_LAYER06_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR6_SOLID_R_LAYER06_SOLID_COLOR_R_MASK                          0x000003ff /* layer06_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR6_SOLID_G                           0x010c
#define DPU_COMPOSER_X_LYR6_SOLID_G_LAYER06_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR6_SOLID_G_LAYER06_SOLID_COLOR_G_MASK                          0x000003ff /* layer06_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR6_SOLID_B_A                         0x0110
#define DPU_COMPOSER_X_LYR6_SOLID_B_A_LAYER06_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR6_SOLID_B_A_LAYER06_SOLID_COLOR_B_MASK                        0x000003ff /* layer06_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR6_SOLID_B_A_LAYER06_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR6_SOLID_B_A_LAYER06_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer06_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR6_BLEND                             0x0114
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_BLEND_SEL_MASK                                0x00000003 /* layer06_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_BLEND_MODE_MASK                               0x0000000c /* layer06_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer06_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_ALPHA_RATIO_MASK                              0x00001fe0 /* layer06_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR6_BLEND_LAYER06_LAYER_ALPHA_MASK                              0x001fe000 /* layer06_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR6_CTRL                              0x0118
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_EN_MASK                                        0x00000001 /* layer06_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_DMA_ID_MASK                                    0x0000001e /* layer06_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_SOLID_EN_MASK                                  0x00000020 /* layer06_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR6_CTRL_LAYER06_SOLID_AREA_MODE_MASK                           0x00000040 /* layer06_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR7_X_START_END                       0x011c
#define DPU_COMPOSER_X_LYR7_X_START_END_LAYER07_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR7_X_START_END_LAYER07_AREA_LEFT_MASK                          0x0000ffff /* layer07_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR7_X_START_END_LAYER07_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR7_X_START_END_LAYER07_AREA_RIGHT_MASK                         0xffff0000 /* layer07_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR7_Y_START_END                       0x0120
#define DPU_COMPOSER_X_LYR7_Y_START_END_LAYER07_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR7_Y_START_END_LAYER07_AREA_TOP_MASK                           0x0000ffff /* layer07_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR7_Y_START_END_LAYER07_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR7_Y_START_END_LAYER07_AREA_BOTTOM_MASK                        0xffff0000 /* layer07_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR7_SOLID_R                           0x0124
#define DPU_COMPOSER_X_LYR7_SOLID_R_LAYER07_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR7_SOLID_R_LAYER07_SOLID_COLOR_R_MASK                          0x000003ff /* layer07_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR7_SOLID_G                           0x0128
#define DPU_COMPOSER_X_LYR7_SOLID_G_LAYER07_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR7_SOLID_G_LAYER07_SOLID_COLOR_G_MASK                          0x000003ff /* layer07_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR7_SOLID_B_A                         0x012c
#define DPU_COMPOSER_X_LYR7_SOLID_B_A_LAYER07_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR7_SOLID_B_A_LAYER07_SOLID_COLOR_B_MASK                        0x000003ff /* layer07_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR7_SOLID_B_A_LAYER07_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR7_SOLID_B_A_LAYER07_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer07_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR7_BLEND                             0x0130
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_BLEND_SEL_MASK                                0x00000003 /* layer07_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_BLEND_MODE_MASK                               0x0000000c /* layer07_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer07_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_ALPHA_RATIO_MASK                              0x00001fe0 /* layer07_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR7_BLEND_LAYER07_LAYER_ALPHA_MASK                              0x001fe000 /* layer07_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR7_CTRL                              0x0134
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_EN_MASK                                        0x00000001 /* layer07_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_DMA_ID_MASK                                    0x0000001e /* layer07_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_SOLID_EN_MASK                                  0x00000020 /* layer07_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR7_CTRL_LAYER07_SOLID_AREA_MODE_MASK                           0x00000040 /* layer07_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR8_X_START_END                       0x0138
#define DPU_COMPOSER_X_LYR8_X_START_END_LAYER08_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR8_X_START_END_LAYER08_AREA_LEFT_MASK                          0x0000ffff /* layer08_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR8_X_START_END_LAYER08_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR8_X_START_END_LAYER08_AREA_RIGHT_MASK                         0xffff0000 /* layer08_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR8_Y_START_END                       0x013c
#define DPU_COMPOSER_X_LYR8_Y_START_END_LAYER08_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR8_Y_START_END_LAYER08_AREA_TOP_MASK                           0x0000ffff /* layer08_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR8_Y_START_END_LAYER08_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR8_Y_START_END_LAYER08_AREA_BOTTOM_MASK                        0xffff0000 /* layer08_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR8_SOLID_R                           0x0140
#define DPU_COMPOSER_X_LYR8_SOLID_R_LAYER08_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR8_SOLID_R_LAYER08_SOLID_COLOR_R_MASK                          0x000003ff /* layer08_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR8_SOLID_G                           0x0144
#define DPU_COMPOSER_X_LYR8_SOLID_G_LAYER08_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR8_SOLID_G_LAYER08_SOLID_COLOR_G_MASK                          0x000003ff /* layer08_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR8_SOLID_B_A                         0x0148
#define DPU_COMPOSER_X_LYR8_SOLID_B_A_LAYER08_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR8_SOLID_B_A_LAYER08_SOLID_COLOR_B_MASK                        0x000003ff /* layer08_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR8_SOLID_B_A_LAYER08_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR8_SOLID_B_A_LAYER08_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer08_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR8_BLEND                             0x014c
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_BLEND_SEL_MASK                                0x00000003 /* layer08_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_BLEND_MODE_MASK                               0x0000000c /* layer08_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer08_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_ALPHA_RATIO_MASK                              0x00001fe0 /* layer08_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR8_BLEND_LAYER08_LAYER_ALPHA_MASK                              0x001fe000 /* layer08_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR8_CTRL                              0x0150
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_EN_MASK                                        0x00000001 /* layer08_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_DMA_ID_MASK                                    0x0000001e /* layer08_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_SOLID_EN_MASK                                  0x00000020 /* layer08_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR8_CTRL_LAYER08_SOLID_AREA_MODE_MASK                           0x00000040 /* layer08_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR9_X_START_END                       0x0154
#define DPU_COMPOSER_X_LYR9_X_START_END_LAYER09_AREA_LEFT_SHIFT                         0
#define DPU_COMPOSER_X_LYR9_X_START_END_LAYER09_AREA_LEFT_MASK                          0x0000ffff /* layer09_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR9_X_START_END_LAYER09_AREA_RIGHT_SHIFT                        16
#define DPU_COMPOSER_X_LYR9_X_START_END_LAYER09_AREA_RIGHT_MASK                         0xffff0000 /* layer09_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR9_Y_START_END                       0x0158
#define DPU_COMPOSER_X_LYR9_Y_START_END_LAYER09_AREA_TOP_SHIFT                          0
#define DPU_COMPOSER_X_LYR9_Y_START_END_LAYER09_AREA_TOP_MASK                           0x0000ffff /* layer09_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR9_Y_START_END_LAYER09_AREA_BOTTOM_SHIFT                       16
#define DPU_COMPOSER_X_LYR9_Y_START_END_LAYER09_AREA_BOTTOM_MASK                        0xffff0000 /* layer09_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR9_SOLID_R                           0x015c
#define DPU_COMPOSER_X_LYR9_SOLID_R_LAYER09_SOLID_COLOR_R_SHIFT                         0
#define DPU_COMPOSER_X_LYR9_SOLID_R_LAYER09_SOLID_COLOR_R_MASK                          0x000003ff /* layer09_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR9_SOLID_G                           0x0160
#define DPU_COMPOSER_X_LYR9_SOLID_G_LAYER09_SOLID_COLOR_G_SHIFT                         0
#define DPU_COMPOSER_X_LYR9_SOLID_G_LAYER09_SOLID_COLOR_G_MASK                          0x000003ff /* layer09_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR9_SOLID_B_A                         0x0164
#define DPU_COMPOSER_X_LYR9_SOLID_B_A_LAYER09_SOLID_COLOR_B_SHIFT                       0
#define DPU_COMPOSER_X_LYR9_SOLID_B_A_LAYER09_SOLID_COLOR_B_MASK                        0x000003ff /* layer09_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR9_SOLID_B_A_LAYER09_SOLID_COLOR_A_SHIFT                       10
#define DPU_COMPOSER_X_LYR9_SOLID_B_A_LAYER09_SOLID_COLOR_A_MASK                        0x0003fc00 /* layer09_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR9_BLEND                             0x0168
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_BLEND_SEL_SHIFT                               0
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_BLEND_SEL_MASK                                0x00000003 /* layer09_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_BLEND_MODE_SHIFT                              2
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_BLEND_MODE_MASK                               0x0000000c /* layer09_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_SPE_ALPHA_MODE_SHIFT                          4
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_SPE_ALPHA_MODE_MASK                           0x00000010 /* layer09_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_ALPHA_RATIO_SHIFT                             5
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_ALPHA_RATIO_MASK                              0x00001fe0 /* layer09_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_LAYER_ALPHA_SHIFT                             13
#define DPU_COMPOSER_X_LYR9_BLEND_LAYER09_LAYER_ALPHA_MASK                              0x001fe000 /* layer09_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR9_CTRL                              0x016c
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_EN_SHIFT                                       0
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_EN_MASK                                        0x00000001 /* layer09_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_DMA_ID_SHIFT                                   1
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_DMA_ID_MASK                                    0x0000001e /* layer09_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_SOLID_EN_SHIFT                                 5
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_SOLID_EN_MASK                                  0x00000020 /* layer09_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_SOLID_AREA_MODE_SHIFT                          6
#define DPU_COMPOSER_X_LYR9_CTRL_LAYER09_SOLID_AREA_MODE_MASK                           0x00000040 /* layer09_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR10_X_START_END                      0x0170
#define DPU_COMPOSER_X_LYR10_X_START_END_LAYER10_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR10_X_START_END_LAYER10_AREA_LEFT_MASK                         0x0000ffff /* layer10_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR10_X_START_END_LAYER10_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR10_X_START_END_LAYER10_AREA_RIGHT_MASK                        0xffff0000 /* layer10_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR10_Y_START_END                      0x0174
#define DPU_COMPOSER_X_LYR10_Y_START_END_LAYER10_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR10_Y_START_END_LAYER10_AREA_TOP_MASK                          0x0000ffff /* layer10_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR10_Y_START_END_LAYER10_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR10_Y_START_END_LAYER10_AREA_BOTTOM_MASK                       0xffff0000 /* layer10_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR10_SOLID_R                          0x0178
#define DPU_COMPOSER_X_LYR10_SOLID_R_LAYER10_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR10_SOLID_R_LAYER10_SOLID_COLOR_R_MASK                         0x000003ff /* layer10_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR10_SOLID_G                          0x017c
#define DPU_COMPOSER_X_LYR10_SOLID_G_LAYER10_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR10_SOLID_G_LAYER10_SOLID_COLOR_G_MASK                         0x000003ff /* layer10_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR10_SOLID_B_A                        0x0180
#define DPU_COMPOSER_X_LYR10_SOLID_B_A_LAYER10_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR10_SOLID_B_A_LAYER10_SOLID_COLOR_B_MASK                       0x000003ff /* layer10_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR10_SOLID_B_A_LAYER10_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR10_SOLID_B_A_LAYER10_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer10_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR10_BLEND                            0x0184
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_BLEND_SEL_MASK                               0x00000003 /* layer10_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_BLEND_MODE_MASK                              0x0000000c /* layer10_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer10_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_ALPHA_RATIO_MASK                             0x00001fe0 /* layer10_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR10_BLEND_LAYER10_LAYER_ALPHA_MASK                             0x001fe000 /* layer10_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR10_CTRL                             0x0188
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_EN_MASK                                       0x00000001 /* layer10_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_DMA_ID_MASK                                   0x0000001e /* layer10_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_SOLID_EN_MASK                                 0x00000020 /* layer10_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR10_CTRL_LAYER10_SOLID_AREA_MODE_MASK                          0x00000040 /* layer10_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR11_X_START_END                      0x018c
#define DPU_COMPOSER_X_LYR11_X_START_END_LAYER11_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR11_X_START_END_LAYER11_AREA_LEFT_MASK                         0x0000ffff /* layer11_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR11_X_START_END_LAYER11_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR11_X_START_END_LAYER11_AREA_RIGHT_MASK                        0xffff0000 /* layer11_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR11_Y_START_END                      0x0190
#define DPU_COMPOSER_X_LYR11_Y_START_END_LAYER11_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR11_Y_START_END_LAYER11_AREA_TOP_MASK                          0x0000ffff /* layer11_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR11_Y_START_END_LAYER11_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR11_Y_START_END_LAYER11_AREA_BOTTOM_MASK                       0xffff0000 /* layer11_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR11_SOLID_R                          0x0194
#define DPU_COMPOSER_X_LYR11_SOLID_R_LAYER11_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR11_SOLID_R_LAYER11_SOLID_COLOR_R_MASK                         0x000003ff /* layer11_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR11_SOLID_G                          0x0198
#define DPU_COMPOSER_X_LYR11_SOLID_G_LAYER11_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR11_SOLID_G_LAYER11_SOLID_COLOR_G_MASK                         0x000003ff /* layer11_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR11_SOLID_B_A                        0x019c
#define DPU_COMPOSER_X_LYR11_SOLID_B_A_LAYER11_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR11_SOLID_B_A_LAYER11_SOLID_COLOR_B_MASK                       0x000003ff /* layer11_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR11_SOLID_B_A_LAYER11_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR11_SOLID_B_A_LAYER11_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer11_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR11_BLEND                            0x01a0
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_BLEND_SEL_MASK                               0x00000003 /* layer11_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_BLEND_MODE_MASK                              0x0000000c /* layer11_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer11_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_ALPHA_RATIO_MASK                             0x00001fe0 /* layer11_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR11_BLEND_LAYER11_LAYER_ALPHA_MASK                             0x001fe000 /* layer11_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR11_CTRL                             0x01a4
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_EN_MASK                                       0x00000001 /* layer11_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_DMA_ID_MASK                                   0x0000001e /* layer11_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_SOLID_EN_MASK                                 0x00000020 /* layer11_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR11_CTRL_LAYER11_SOLID_AREA_MODE_MASK                          0x00000040 /* layer11_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR12_X_START_END                      0x01a8
#define DPU_COMPOSER_X_LYR12_X_START_END_LAYER12_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR12_X_START_END_LAYER12_AREA_LEFT_MASK                         0x0000ffff /* layer12_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR12_X_START_END_LAYER12_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR12_X_START_END_LAYER12_AREA_RIGHT_MASK                        0xffff0000 /* layer12_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR12_Y_START_END                      0x01ac
#define DPU_COMPOSER_X_LYR12_Y_START_END_LAYER12_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR12_Y_START_END_LAYER12_AREA_TOP_MASK                          0x0000ffff /* layer12_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR12_Y_START_END_LAYER12_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR12_Y_START_END_LAYER12_AREA_BOTTOM_MASK                       0xffff0000 /* layer12_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR12_SOLID_R                          0x01b0
#define DPU_COMPOSER_X_LYR12_SOLID_R_LAYER12_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR12_SOLID_R_LAYER12_SOLID_COLOR_R_MASK                         0x000003ff /* layer12_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR12_SOLID_G                          0x01b4
#define DPU_COMPOSER_X_LYR12_SOLID_G_LAYER12_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR12_SOLID_G_LAYER12_SOLID_COLOR_G_MASK                         0x000003ff /* layer12_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR12_SOLID_B_A                        0x01b8
#define DPU_COMPOSER_X_LYR12_SOLID_B_A_LAYER12_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR12_SOLID_B_A_LAYER12_SOLID_COLOR_B_MASK                       0x000003ff /* layer12_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR12_SOLID_B_A_LAYER12_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR12_SOLID_B_A_LAYER12_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer12_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR12_BLEND                            0x01bc
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_BLEND_SEL_MASK                               0x00000003 /* layer12_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_BLEND_MODE_MASK                              0x0000000c /* layer12_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer12_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_ALPHA_RATIO_MASK                             0x00001fe0 /* layer12_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR12_BLEND_LAYER12_LAYER_ALPHA_MASK                             0x001fe000 /* layer12_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR12_CTRL                             0x01c0
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_EN_MASK                                       0x00000001 /* layer12_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_DMA_ID_MASK                                   0x0000001e /* layer12_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_SOLID_EN_MASK                                 0x00000020 /* layer12_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR12_CTRL_LAYER12_SOLID_AREA_MODE_MASK                          0x00000040 /* layer12_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR13_X_START_END                      0x01c4
#define DPU_COMPOSER_X_LYR13_X_START_END_LAYER13_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR13_X_START_END_LAYER13_AREA_LEFT_MASK                         0x0000ffff /* layer13_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR13_X_START_END_LAYER13_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR13_X_START_END_LAYER13_AREA_RIGHT_MASK                        0xffff0000 /* layer13_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR13_Y_START_END                      0x01c8
#define DPU_COMPOSER_X_LYR13_Y_START_END_LAYER13_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR13_Y_START_END_LAYER13_AREA_TOP_MASK                          0x0000ffff /* layer13_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR13_Y_START_END_LAYER13_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR13_Y_START_END_LAYER13_AREA_BOTTOM_MASK                       0xffff0000 /* layer13_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR13_SOLID_R                          0x01cc
#define DPU_COMPOSER_X_LYR13_SOLID_R_LAYER13_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR13_SOLID_R_LAYER13_SOLID_COLOR_R_MASK                         0x000003ff /* layer13_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR13_SOLID_G                          0x01d0
#define DPU_COMPOSER_X_LYR13_SOLID_G_LAYER13_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR13_SOLID_G_LAYER13_SOLID_COLOR_G_MASK                         0x000003ff /* layer13_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR13_SOLID_B_A                        0x01d4
#define DPU_COMPOSER_X_LYR13_SOLID_B_A_LAYER13_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR13_SOLID_B_A_LAYER13_SOLID_COLOR_B_MASK                       0x000003ff /* layer13_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR13_SOLID_B_A_LAYER13_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR13_SOLID_B_A_LAYER13_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer13_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR13_BLEND                            0x01d8
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_BLEND_SEL_MASK                               0x00000003 /* layer13_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_BLEND_MODE_MASK                              0x0000000c /* layer13_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer13_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_ALPHA_RATIO_MASK                             0x00001fe0 /* layer13_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR13_BLEND_LAYER13_LAYER_ALPHA_MASK                             0x001fe000 /* layer13_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR13_CTRL                             0x01dc
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_EN_MASK                                       0x00000001 /* layer13_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_DMA_ID_MASK                                   0x0000001e /* layer13_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_SOLID_EN_MASK                                 0x00000020 /* layer13_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR13_CTRL_LAYER13_SOLID_AREA_MODE_MASK                          0x00000040 /* layer13_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR14_X_START_END                      0x01e0
#define DPU_COMPOSER_X_LYR14_X_START_END_LAYER14_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR14_X_START_END_LAYER14_AREA_LEFT_MASK                         0x0000ffff /* layer14_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR14_X_START_END_LAYER14_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR14_X_START_END_LAYER14_AREA_RIGHT_MASK                        0xffff0000 /* layer14_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR14_Y_START_END                      0x01e4
#define DPU_COMPOSER_X_LYR14_Y_START_END_LAYER14_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR14_Y_START_END_LAYER14_AREA_TOP_MASK                          0x0000ffff /* layer14_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR14_Y_START_END_LAYER14_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR14_Y_START_END_LAYER14_AREA_BOTTOM_MASK                       0xffff0000 /* layer14_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR14_SOLID_R                          0x01e8
#define DPU_COMPOSER_X_LYR14_SOLID_R_LAYER14_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR14_SOLID_R_LAYER14_SOLID_COLOR_R_MASK                         0x000003ff /* layer14_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR14_SOLID_G                          0x01ec
#define DPU_COMPOSER_X_LYR14_SOLID_G_LAYER14_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR14_SOLID_G_LAYER14_SOLID_COLOR_G_MASK                         0x000003ff /* layer14_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR14_SOLID_B_A                        0x01f0
#define DPU_COMPOSER_X_LYR14_SOLID_B_A_LAYER14_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR14_SOLID_B_A_LAYER14_SOLID_COLOR_B_MASK                       0x000003ff /* layer14_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR14_SOLID_B_A_LAYER14_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR14_SOLID_B_A_LAYER14_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer14_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR14_BLEND                            0x01f4
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_BLEND_SEL_MASK                               0x00000003 /* layer14_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_BLEND_MODE_MASK                              0x0000000c /* layer14_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer14_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_ALPHA_RATIO_MASK                             0x00001fe0 /* layer14_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR14_BLEND_LAYER14_LAYER_ALPHA_MASK                             0x001fe000 /* layer14_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR14_CTRL                             0x01f8
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_EN_MASK                                       0x00000001 /* layer14_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_DMA_ID_MASK                                   0x0000001e /* layer14_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_SOLID_EN_MASK                                 0x00000020 /* layer14_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR14_CTRL_LAYER14_SOLID_AREA_MODE_MASK                          0x00000040 /* layer14_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR15_X_START_END                      0x01fc
#define DPU_COMPOSER_X_LYR15_X_START_END_LAYER15_AREA_LEFT_SHIFT                        0
#define DPU_COMPOSER_X_LYR15_X_START_END_LAYER15_AREA_LEFT_MASK                         0x0000ffff /* layer15_area_left, RW, 16 bit */
#define DPU_COMPOSER_X_LYR15_X_START_END_LAYER15_AREA_RIGHT_SHIFT                       16
#define DPU_COMPOSER_X_LYR15_X_START_END_LAYER15_AREA_RIGHT_MASK                        0xffff0000 /* layer15_area_right, RW, 16 bit */
#define DPU_COMPOSER_X_LYR15_Y_START_END                      0x0200
#define DPU_COMPOSER_X_LYR15_Y_START_END_LAYER15_AREA_TOP_SHIFT                         0
#define DPU_COMPOSER_X_LYR15_Y_START_END_LAYER15_AREA_TOP_MASK                          0x0000ffff /* layer15_area_top, RW, 16 bit */
#define DPU_COMPOSER_X_LYR15_Y_START_END_LAYER15_AREA_BOTTOM_SHIFT                      16
#define DPU_COMPOSER_X_LYR15_Y_START_END_LAYER15_AREA_BOTTOM_MASK                       0xffff0000 /* layer15_area_bottom, RW, 16 bit */
#define DPU_COMPOSER_X_LYR15_SOLID_R                          0x0204
#define DPU_COMPOSER_X_LYR15_SOLID_R_LAYER15_SOLID_COLOR_R_SHIFT                        0
#define DPU_COMPOSER_X_LYR15_SOLID_R_LAYER15_SOLID_COLOR_R_MASK                         0x000003ff /* layer15_solid_color_r, RW, 10 bit */
#define DPU_COMPOSER_X_LYR15_SOLID_G                          0x0208
#define DPU_COMPOSER_X_LYR15_SOLID_G_LAYER15_SOLID_COLOR_G_SHIFT                        0
#define DPU_COMPOSER_X_LYR15_SOLID_G_LAYER15_SOLID_COLOR_G_MASK                         0x000003ff /* layer15_solid_color_g, RW, 10 bit */
#define DPU_COMPOSER_X_LYR15_SOLID_B_A                        0x020c
#define DPU_COMPOSER_X_LYR15_SOLID_B_A_LAYER15_SOLID_COLOR_B_SHIFT                      0
#define DPU_COMPOSER_X_LYR15_SOLID_B_A_LAYER15_SOLID_COLOR_B_MASK                       0x000003ff /* layer15_solid_color_b, RW, 10 bit */
#define DPU_COMPOSER_X_LYR15_SOLID_B_A_LAYER15_SOLID_COLOR_A_SHIFT                      10
#define DPU_COMPOSER_X_LYR15_SOLID_B_A_LAYER15_SOLID_COLOR_A_MASK                       0x0003fc00 /* layer15_solid_color_a, RW, 8 bit */
#define DPU_COMPOSER_X_LYR15_BLEND                            0x0210
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_BLEND_SEL_SHIFT                              0
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_BLEND_SEL_MASK                               0x00000003 /* layer15_blend_sel, RW, 2 bit */
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_BLEND_MODE_SHIFT                             2
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_BLEND_MODE_MASK                              0x0000000c /* layer15_blend_mode, RW, 2 bit */
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_SPE_ALPHA_MODE_SHIFT                         4
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_SPE_ALPHA_MODE_MASK                          0x00000010 /* layer15_spe_alpha_mode, RW, 1 bit */
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_ALPHA_RATIO_SHIFT                            5
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_ALPHA_RATIO_MASK                             0x00001fe0 /* layer15_alpha_ratio, RW, 8 bit */
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_LAYER_ALPHA_SHIFT                            13
#define DPU_COMPOSER_X_LYR15_BLEND_LAYER15_LAYER_ALPHA_MASK                             0x001fe000 /* layer15_layer_alpha, RW, 8 bit */
#define DPU_COMPOSER_X_LYR15_CTRL                             0x0214
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_EN_SHIFT                                      0
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_EN_MASK                                       0x00000001 /* layer15_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_DMA_ID_SHIFT                                  1
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_DMA_ID_MASK                                   0x0000001e /* layer15_dma_id, RW, 4 bit */
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_SOLID_EN_SHIFT                                5
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_SOLID_EN_MASK                                 0x00000020 /* layer15_solid_en, RW, 1 bit */
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_SOLID_AREA_MODE_SHIFT                         6
#define DPU_COMPOSER_X_LYR15_CTRL_LAYER15_SOLID_AREA_MODE_MASK                          0x00000040 /* layer15_solid_area_mode, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_PROC_LOC                          0x0258
#define DPU_COMPOSER_X_CRC_EN                                 0x0360
#define DPU_COMPOSER_X_CRC_EN_CRC_EN_SHIFT                                              0
#define DPU_COMPOSER_X_CRC_EN_CRC_EN_MASK                                               0x0000ffff /* CRC_EN, RW, 16 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_RAW                  0x0470
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_RAW_CMPS_LYR00_DMA_SECU_ERR_INT_RAW_SHIFT      0 /* CMPS_LYR00_DMA_SECU_ERR_INT_raw, W1C, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_RAW_CMPS_LYR01_DMA_SECU_ERR_INT_RAW_SHIFT      1 /* CMPS_LYR01_DMA_SECU_ERR_INT_raw, W1C, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_RAW_CMPS_LYR_NUM_ERR_INT_RAW_SHIFT             2 /* CMPS_LYR_NUM_ERR_INT_raw, W1C, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_RAW_CMPS_SECU_EN_VAL_ERR_INT_RAW_SHIFT         3 /* CMPS_SECU_EN_VAL_ERR_INT_raw, W1C, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_FORCE                0x0474
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_FORCE_CMPS_LYR00_DMA_SECU_ERR_INT_RAW_SHIFT    0 /* CMPS_LYR00_DMA_SECU_ERR_INT_raw, W1S, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_FORCE_CMPS_LYR01_DMA_SECU_ERR_INT_RAW_SHIFT    1 /* CMPS_LYR01_DMA_SECU_ERR_INT_raw, W1S, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_FORCE_CMPS_LYR_NUM_ERR_INT_RAW_SHIFT           2 /* CMPS_LYR_NUM_ERR_INT_raw, W1S, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_FORCE_CMPS_SECU_EN_VAL_ERR_INT_RAW_SHIFT       3 /* CMPS_SECU_EN_VAL_ERR_INT_raw, W1S, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK                 0x0478
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR00_DMA_SECU_ERR_INT_MASK_SHIFT    0
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR00_DMA_SECU_ERR_INT_MASK_MASK     0x00000001 /* CMPS_LYR00_DMA_SECU_ERR_INT_mask, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR01_DMA_SECU_ERR_INT_MASK_SHIFT    1
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR01_DMA_SECU_ERR_INT_MASK_MASK     0x00000002 /* CMPS_LYR01_DMA_SECU_ERR_INT_mask, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR_NUM_ERR_INT_MASK_SHIFT           2
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_LYR_NUM_ERR_INT_MASK_MASK            0x00000004 /* CMPS_LYR_NUM_ERR_INT_mask, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_SECU_EN_VAL_ERR_INT_MASK_SHIFT       3
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_MASK_CMPS_SECU_EN_VAL_ERR_INT_MASK_MASK        0x00000008 /* CMPS_SECU_EN_VAL_ERR_INT_mask, RW, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS               0x047c
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR00_DMA_SECU_ERR_INT_STATUS_SHIFT 0
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR00_DMA_SECU_ERR_INT_STATUS_MASK  0x00000001 /* CMPS_LYR00_DMA_SECU_ERR_INT_status, RO, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR01_DMA_SECU_ERR_INT_STATUS_SHIFT 1
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR01_DMA_SECU_ERR_INT_STATUS_MASK  0x00000002 /* CMPS_LYR01_DMA_SECU_ERR_INT_status, RO, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR_NUM_ERR_INT_STATUS_SHIFT       2
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_LYR_NUM_ERR_INT_STATUS_MASK        0x00000004 /* CMPS_LYR_NUM_ERR_INT_status, RO, 1 bit */
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_SECU_EN_VAL_ERR_INT_STATUS_SHIFT   3
#define DPU_COMPOSER_X_CMPS_SECU_INT_INT_STATUS_CMPS_SECU_EN_VAL_ERR_INT_STATUS_MASK    0x00000008 /* CMPS_SECU_EN_VAL_ERR_INT_status, RO, 1 bit */


/* part 'CRC_INIT' declare --> */
#define CRC_INIT_BASE_0   0x3a4
#define CRC_INIT_BASE_1   0x3a8
#define CRC_INIT_BASE_2   0x3ac
#define CRC_INIT_BASE_3   0x3b0
#define CRC_INIT_BASE_4   0x3b4
#define CRC_INIT_BASE_5   0x3b8
#define CRC_INIT_BASE_6   0x3bc
#define CRC_INIT_BASE_7   0x3c0
#define CRC_INIT_BASE_8   0x3c4
#define CRC_INIT_BASE_9   0x3c8
#define CRC_INIT_BASE_10  0x3cc
#define CRC_INIT_BASE_11  0x3d0
#define CRC_INIT_BASE_12  0x3d4
#define CRC_INIT_BASE_13  0x3d8
#define CRC_INIT_BASE_14  0x3dc
#define CRC_INIT_BASE_15  0x3e0
/* part 'CRC_INIT' defines */
#define DPU_COMPOSER_X_CRC_INIT_7(base)                base + 0x00
#define DPU_COMPOSER_X_CRC_INIT_7_CRC_INIT_7_SHIFT 0
#define DPU_COMPOSER_X_CRC_INIT_7_CRC_INIT_7_MASK  0x0000ffff /* CRC_INIT_7, RW, 16 bit */
/* <--- part 'CRC_INIT' declare */

/* part 'ROI_W' declare --> */
#define ROI_W_BASE_0   0x2e0
#define ROI_W_BASE_1   0x2e4
#define ROI_W_BASE_2   0x2e8
#define ROI_W_BASE_3   0x2ec
#define ROI_W_BASE_4   0x2f0
#define ROI_W_BASE_5   0x2f4
#define ROI_W_BASE_6   0x2f8
#define ROI_W_BASE_7   0x2fc
#define ROI_W_BASE_8   0x300
#define ROI_W_BASE_9   0x304
#define ROI_W_BASE_10  0x308
#define ROI_W_BASE_11  0x30c
#define ROI_W_BASE_12  0x310
#define ROI_W_BASE_13  0x314
#define ROI_W_BASE_14  0x318
#define ROI_W_BASE_15  0x31c
/* part 'ROI_W' defines */
#define DPU_COMPOSER_X_ROI_W_7(base)                base + 0x00
#define DPU_COMPOSER_X_ROI_W_7_ROI_W_7_SHIFT   0
#define DPU_COMPOSER_X_ROI_W_7_ROI_W_7_MASK    0x000001ff /* ROI_W_7, RW, 9 bit */
/* <--- part 'ROI_W' declare */

/* part 'LYR0_15_PROC_LOC' declare --> */
#define LYR0_15_PROC_LOC_BASE_0   0x218
#define LYR0_15_PROC_LOC_BASE_1   0x21c
#define LYR0_15_PROC_LOC_BASE_2   0x220
#define LYR0_15_PROC_LOC_BASE_3   0x224
#define LYR0_15_PROC_LOC_BASE_4   0x228
#define LYR0_15_PROC_LOC_BASE_5   0x22c
#define LYR0_15_PROC_LOC_BASE_6   0x230
#define LYR0_15_PROC_LOC_BASE_7   0x234
#define LYR0_15_PROC_LOC_BASE_8   0x238
#define LYR0_15_PROC_LOC_BASE_9   0x23c
#define LYR0_15_PROC_LOC_BASE_10  0x240
#define LYR0_15_PROC_LOC_BASE_11  0x244
#define LYR0_15_PROC_LOC_BASE_12  0x248
#define LYR0_15_PROC_LOC_BASE_13  0x24c
#define LYR0_15_PROC_LOC_BASE_14  0x250
#define LYR0_15_PROC_LOC_BASE_15  0x254
/* part 'LYR0_15_PROC_LOC' defines */
#define DPU_COMPOSER_X_LYR0_15_PROC_LOC_4(base)                base + 0x00
/* <--- part 'LYR0_15_PROC_LOC' declare */

/* part 'CRC_RES' declare --> */
#define CRC_RES_BASE_0   0x424
#define CRC_RES_BASE_1   0x428
#define CRC_RES_BASE_2   0x42c
#define CRC_RES_BASE_3   0x430
#define CRC_RES_BASE_4   0x434
#define CRC_RES_BASE_5   0x438
#define CRC_RES_BASE_6   0x43c
#define CRC_RES_BASE_7   0x440
#define CRC_RES_BASE_8   0x444
#define CRC_RES_BASE_9   0x448
#define CRC_RES_BASE_10  0x44c
#define CRC_RES_BASE_11  0x450
#define CRC_RES_BASE_12  0x454
#define CRC_RES_BASE_13  0x458
#define CRC_RES_BASE_14  0x45c
#define CRC_RES_BASE_15  0x460
/* part 'CRC_RES' defines */
#define DPU_COMPOSER_X_CRC_RES_2(base)                base + 0x00
/* <--- part 'CRC_RES' declare */

/* part 'XOR_OUT' declare --> */
#define XOR_OUT_BASE_0   0x3e4
#define XOR_OUT_BASE_1   0x3e8
#define XOR_OUT_BASE_2   0x3ec
#define XOR_OUT_BASE_3   0x3f0
#define XOR_OUT_BASE_4   0x3f4
#define XOR_OUT_BASE_5   0x3f8
#define XOR_OUT_BASE_6   0x3fc
#define XOR_OUT_BASE_7   0x400
#define XOR_OUT_BASE_8   0x404
#define XOR_OUT_BASE_9   0x408
#define XOR_OUT_BASE_10  0x40c
#define XOR_OUT_BASE_11  0x410
#define XOR_OUT_BASE_12  0x414
#define XOR_OUT_BASE_13  0x418
#define XOR_OUT_BASE_14  0x41c
#define XOR_OUT_BASE_15  0x420
/* part 'XOR_OUT' defines */
#define DPU_COMPOSER_X_XOR_OUT_4(base)                base + 0x00
#define DPU_COMPOSER_X_XOR_OUT_4_XOR_OUT_4_SHIFT 0
#define DPU_COMPOSER_X_XOR_OUT_4_XOR_OUT_4_MASK  0x0000ffff /* XOR_OUT_4, RW, 16 bit */
/* <--- part 'XOR_OUT' declare */

/* part 'ROI_X' declare --> */
#define ROI_X_BASE_0   0x260
#define ROI_X_BASE_1   0x264
#define ROI_X_BASE_2   0x268
#define ROI_X_BASE_3   0x26c
#define ROI_X_BASE_4   0x270
#define ROI_X_BASE_5   0x274
#define ROI_X_BASE_6   0x278
#define ROI_X_BASE_7   0x27c
#define ROI_X_BASE_8   0x280
#define ROI_X_BASE_9   0x284
#define ROI_X_BASE_10  0x288
#define ROI_X_BASE_11  0x28c
#define ROI_X_BASE_12  0x290
#define ROI_X_BASE_13  0x294
#define ROI_X_BASE_14  0x298
#define ROI_X_BASE_15  0x29c
/* part 'ROI_X' defines */
#define DPU_COMPOSER_X_ROI_X_7(base)                base + 0x00
#define DPU_COMPOSER_X_ROI_X_7_ROI_X_7_SHIFT   0
#define DPU_COMPOSER_X_ROI_X_7_ROI_X_7_MASK    0x0000ffff /* ROI_X_7, RW, 16 bit */
/* <--- part 'ROI_X' declare */

/* part 'ROI_H' declare --> */
#define ROI_H_BASE_0   0x320
#define ROI_H_BASE_1   0x324
#define ROI_H_BASE_2   0x328
#define ROI_H_BASE_3   0x32c
#define ROI_H_BASE_4   0x330
#define ROI_H_BASE_5   0x334
#define ROI_H_BASE_6   0x338
#define ROI_H_BASE_7   0x33c
#define ROI_H_BASE_8   0x340
#define ROI_H_BASE_9   0x344
#define ROI_H_BASE_10  0x348
#define ROI_H_BASE_11  0x34c
#define ROI_H_BASE_12  0x350
#define ROI_H_BASE_13  0x354
#define ROI_H_BASE_14  0x358
#define ROI_H_BASE_15  0x35c
/* part 'ROI_H' defines */
#define DPU_COMPOSER_X_ROI_H_4(base)                base + 0x00
#define DPU_COMPOSER_X_ROI_H_4_ROI_H_4_SHIFT   0
#define DPU_COMPOSER_X_ROI_H_4_ROI_H_4_MASK    0x000001ff /* ROI_H_4, RW, 9 bit */
/* <--- part 'ROI_H' declare */

/* part 'ROI_Y' declare --> */
#define ROI_Y_BASE_0   0x2a0
#define ROI_Y_BASE_1   0x2a4
#define ROI_Y_BASE_2   0x2a8
#define ROI_Y_BASE_3   0x2ac
#define ROI_Y_BASE_4   0x2b0
#define ROI_Y_BASE_5   0x2b4
#define ROI_Y_BASE_6   0x2b8
#define ROI_Y_BASE_7   0x2bc
#define ROI_Y_BASE_8   0x2c0
#define ROI_Y_BASE_9   0x2c4
#define ROI_Y_BASE_10  0x2c8
#define ROI_Y_BASE_11  0x2cc
#define ROI_Y_BASE_12  0x2d0
#define ROI_Y_BASE_13  0x2d4
#define ROI_Y_BASE_14  0x2d8
#define ROI_Y_BASE_15  0x2dc
/* part 'ROI_Y' defines */
#define DPU_COMPOSER_X_ROI_Y_9(base)                base + 0x00
#define DPU_COMPOSER_X_ROI_Y_9_ROI_Y_9_SHIFT   0
#define DPU_COMPOSER_X_ROI_Y_9_ROI_Y_9_MASK    0x0000ffff /* ROI_Y_9, RW, 16 bit */
/* <--- part 'ROI_Y' declare */


/**
  * @union       dpu_composer_x_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_composer_x_reg_default_ns_t;
/**
  * @union       dpu_composer_x_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_composer_x_reg_default_se_t;
/**
  * @union       dpu_composer_x_reload_en_ns_t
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
} dpu_composer_x_reload_en_ns_t;
/**
  * @union       dpu_composer_x_reload_en_se_t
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
} dpu_composer_x_reload_en_se_t;
/**
  * @union       dpu_composer_x_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_composer_x_force_pulse_t;
/**
  * @union       dpu_composer_x_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_composer_x_force_pulse_se_t;
/**
  * @union       dpu_composer_x_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en_0  :  1; /* RW, reset: 0x0, Composer layer0图层CS寄存器安全控制bit\n0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int secu_en_1  :  1; /* RW, reset: 0x0, Composer layer1图层CS寄存器安全控制bit\n0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_composer_x_secu_en_t;
/**
  * @union       dpu_composer_x_cmps_en_t
  * @address     0x0040
  * @brief       Composer开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int module_enable :  1; /* RW, reset: 0x0, 1:enable */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_composer_x_cmps_en_t;
/**
  * @union       dpu_composer_x_cmps_size_t
  * @address     0x0044
  * @brief       合成图像宽度/高度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dst_w      : 16; /* RW, reset: 0x0000, composer dst image x size，合成图输出水平宽度 */
        unsigned int dst_h      : 16; /* RW, reset: 0x0000, composer dst image y size，合成图输出垂直高度 */
    } reg;
} dpu_composer_x_cmps_size_t;
/**
  * @union       dpu_composer_x_bg_color_r_t
  * @address     0x0048
  * @brief       背景色R
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bg_color_r : 10; /* RW, reset: 0x000, Composer bg color r param，背景层r通道分量 */
        unsigned int reserved_0 : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_bg_color_r_t;
/**
  * @union       dpu_composer_x_bg_color_g_t
  * @address     0x004c
  * @brief       背景色G
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bg_color_g : 10; /* RW, reset: 0x000, Composer bg color g param，背景层g通道分量 */
        unsigned int reserved_0 : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_bg_color_g_t;
/**
  * @union       dpu_composer_x_bg_color_b_t
  * @address     0x0050
  * @brief       背景色B
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bg_color_b : 10; /* RW, reset: 0x000, Composer bg color b param，背景层b通道分量 */
        unsigned int reserved_0 : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_bg_color_b_t;
/**
  * @union       dpu_composer_x_bg_color_a_t
  * @address     0x0054
  * @brief       背景色Alpha
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bg_color_a :  8; /* RW, reset: 0x00, Composer bg color a param，背景层alpha通道分量 */
        unsigned int reserved_0 : 24; /* NA, reserved */
    } reg;
} dpu_composer_x_bg_color_a_t;
/**
  * @union       dpu_composer_x_lyr0_x_start_end_t
  * @address     0x0058
  * @brief       lyr0左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_area_left  : 16; /* RW, reset: 0x0000, layer00 blend area left，当前图层合成区域的左坐标 */
        unsigned int layer00_area_right : 16; /* RW, reset: 0x0000, layer00 blend area right，当前图层合成区域的右坐标 */
    } reg;
} dpu_composer_x_lyr0_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr0_y_start_end_t
  * @address     0x005c
  * @brief       lyr0上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_area_top    : 16; /* RW, reset: 0x0000, layer00 blend area top，当前图层合成区域的上坐标 */
        unsigned int layer00_area_bottom : 16; /* RW, reset: 0x0000, layer00 blend area bottom，当前图层合成区域的下坐标 */
    } reg;
} dpu_composer_x_lyr0_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr0_solid_r_t
  * @address     0x0060
  * @brief       lyr0 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_solid_color_r : 10; /* RW, reset: 0x000, layer00 solid color r param，当前图层solid层r通道分量 */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr0_solid_r_t;
/**
  * @union       dpu_composer_x_lyr0_solid_g_t
  * @address     0x0064
  * @brief       lyr0 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_solid_color_g : 10; /* RW, reset: 0x000, layer00 solid color g param，当前图层solid层g通道分量 */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr0_solid_g_t;
/**
  * @union       dpu_composer_x_lyr0_solid_b_a_t
  * @address     0x0068
  * @brief       lyr0 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_solid_color_b : 10; /* RW, reset: 0x000, layer00 solid color b param，当前图层solid层b通道分量 */
        unsigned int layer00_solid_color_a :  8; /* RW, reset: 0x00, layer00 solid color a param，当前图层solid层alpha通道分量 */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr0_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr0_blend_t
  * @address     0x006c
  * @brief       lyr0合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel，合成过程中alpha的选取，2’b0：使用layer alpha；2’b1：使用pixel alpha；2’b2：同时使用layer_alpha 和pixel_alpha。\n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer00_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer00_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer00_alpha_ratio    :  8; /* RW, reset: 0x00, layer00 alpha ratio used to calculate dst alpha，alpha normal合成模式下，当前层的alpha占合成后图像alpha的比例，用于计算合成后的图像alpha */
        unsigned int layer00_layer_alpha    :  8; /* RW, reset: 0x00, layer00 layer alpha，当前层的layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr0_blend_t;
/**
  * @union       dpu_composer_x_lyr0_ctrl_t
  * @address     0x0070
  * @brief       lyr0控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer00_en              :  1; /* RW, reset: 0x0, layer00 blend enable，当前层是否参与图层合成 */
        unsigned int layer00_dma_id          :  4; /* RW, reset: 0x0, layer00 dma id，当前层图像的RDMA ID，[0,9] */
        unsigned int layer00_solid_en        :  1; /* RW, reset: 0x0, layer00 solid enable，当前层是否为solid层，该功能依赖layer*_en。 */
        unsigned int layer00_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr0_ctrl_t;
/**
  * @union       dpu_composer_x_lyr1_x_start_end_t
  * @address     0x0074
  * @brief       lyr1左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_area_left  : 16; /* RW, reset: 0x0000, layer01 blend area left */
        unsigned int layer01_area_right : 16; /* RW, reset: 0x0000, layer01 blend area right */
    } reg;
} dpu_composer_x_lyr1_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr1_y_start_end_t
  * @address     0x0078
  * @brief       lyr1上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_area_top    : 16; /* RW, reset: 0x0000, layer01 blend area top */
        unsigned int layer01_area_bottom : 16; /* RW, reset: 0x0000, layer01 blend area bottom */
    } reg;
} dpu_composer_x_lyr1_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr1_solid_r_t
  * @address     0x007c
  * @brief       lyr1 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_solid_color_r : 10; /* RW, reset: 0x000, layer01 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr1_solid_r_t;
/**
  * @union       dpu_composer_x_lyr1_solid_g_t
  * @address     0x0080
  * @brief       lyr1 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_solid_color_g : 10; /* RW, reset: 0x000, layer01 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr1_solid_g_t;
/**
  * @union       dpu_composer_x_lyr1_solid_b_a_t
  * @address     0x0084
  * @brief       lyr1 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_solid_color_b : 10; /* RW, reset: 0x000, layer01 solid color b param */
        unsigned int layer01_solid_color_a :  8; /* RW, reset: 0x00, layer01 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr1_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr1_blend_t
  * @address     0x0088
  * @brief       lyr1合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer01_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer01_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer01_alpha_ratio    :  8; /* RW, reset: 0x00, layer01 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer01_layer_alpha    :  8; /* RW, reset: 0x00, layer01 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr1_blend_t;
/**
  * @union       dpu_composer_x_lyr1_ctrl_t
  * @address     0x008c
  * @brief       lyr1控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer01_en              :  1; /* RW, reset: 0x0, layer01 blend enable */
        unsigned int layer01_dma_id          :  4; /* RW, reset: 0x0, layer01 dma id */
        unsigned int layer01_solid_en        :  1; /* RW, reset: 0x0, layer01 solid enable */
        unsigned int layer01_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr1_ctrl_t;
/**
  * @union       dpu_composer_x_lyr2_x_start_end_t
  * @address     0x0090
  * @brief       lyr2左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_area_left  : 16; /* RW, reset: 0x0000, layer02 blend area left */
        unsigned int layer02_area_right : 16; /* RW, reset: 0x0000, layer02 blend area right */
    } reg;
} dpu_composer_x_lyr2_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr2_y_start_end_t
  * @address     0x0094
  * @brief       lyr2上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_area_top    : 16; /* RW, reset: 0x0000, layer02 blend area top */
        unsigned int layer02_area_bottom : 16; /* RW, reset: 0x0000, layer02 blend area bottom */
    } reg;
} dpu_composer_x_lyr2_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr2_solid_r_t
  * @address     0x0098
  * @brief       lyr2 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_solid_color_r : 10; /* RW, reset: 0x000, layer02 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr2_solid_r_t;
/**
  * @union       dpu_composer_x_lyr2_solid_g_t
  * @address     0x009c
  * @brief       lyr2 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_solid_color_g : 10; /* RW, reset: 0x000, layer02 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr2_solid_g_t;
/**
  * @union       dpu_composer_x_lyr2_solid_b_a_t
  * @address     0x00a0
  * @brief       lyr2 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_solid_color_b : 10; /* RW, reset: 0x000, layer02 solid color b param */
        unsigned int layer02_solid_color_a :  8; /* RW, reset: 0x00, layer02 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr2_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr2_blend_t
  * @address     0x00a4
  * @brief       lyr2合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer02_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer02_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer02_alpha_ratio    :  8; /* RW, reset: 0x00, layer02 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer02_layer_alpha    :  8; /* RW, reset: 0x00, layer02 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr2_blend_t;
/**
  * @union       dpu_composer_x_lyr2_ctrl_t
  * @address     0x00a8
  * @brief       lyr2控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer02_en              :  1; /* RW, reset: 0x0, layer02 blend enable */
        unsigned int layer02_dma_id          :  4; /* RW, reset: 0x0, layer02 dma id */
        unsigned int layer02_solid_en        :  1; /* RW, reset: 0x0, layer02 solid enable */
        unsigned int layer02_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr2_ctrl_t;
/**
  * @union       dpu_composer_x_lyr3_x_start_end_t
  * @address     0x00ac
  * @brief       lyr3左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_area_left  : 16; /* RW, reset: 0x0000, layer03 blend area left */
        unsigned int layer03_area_right : 16; /* RW, reset: 0x0000, layer03 blend area right */
    } reg;
} dpu_composer_x_lyr3_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr3_y_start_end_t
  * @address     0x00b0
  * @brief       lyr3上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_area_top    : 16; /* RW, reset: 0x0000, layer03 blend area top */
        unsigned int layer03_area_bottom : 16; /* RW, reset: 0x0000, layer03 blend area bottom */
    } reg;
} dpu_composer_x_lyr3_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr3_solid_r_t
  * @address     0x00b4
  * @brief       lyr3 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_solid_color_r : 10; /* RW, reset: 0x000, layer03 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr3_solid_r_t;
/**
  * @union       dpu_composer_x_lyr3_solid_g_t
  * @address     0x00b8
  * @brief       lyr3 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_solid_color_g : 10; /* RW, reset: 0x000, layer03 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr3_solid_g_t;
/**
  * @union       dpu_composer_x_lyr3_solid_b_a_t
  * @address     0x00bc
  * @brief       lyr3 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_solid_color_b : 10; /* RW, reset: 0x000, layer03 solid color b param */
        unsigned int layer03_solid_color_a :  8; /* RW, reset: 0x00, layer03 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr3_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr3_blend_t
  * @address     0x00c0
  * @brief       lyr3合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer03_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer03_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer03_alpha_ratio    :  8; /* RW, reset: 0x00, layer03 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer03_layer_alpha    :  8; /* RW, reset: 0x00, layer03 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr3_blend_t;
/**
  * @union       dpu_composer_x_lyr3_ctrl_t
  * @address     0x00c4
  * @brief       lyr3控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer03_en              :  1; /* RW, reset: 0x0, layer03 blend enable */
        unsigned int layer03_dma_id          :  4; /* RW, reset: 0x0, layer03 dma id */
        unsigned int layer03_solid_en        :  1; /* RW, reset: 0x0, layer03 solid enable */
        unsigned int layer03_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr3_ctrl_t;
/**
  * @union       dpu_composer_x_lyr4_x_start_end_t
  * @address     0x00c8
  * @brief       lyr4左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_area_left  : 16; /* RW, reset: 0x0000, layer04 blend area left */
        unsigned int layer04_area_right : 16; /* RW, reset: 0x0000, layer04 blend area right */
    } reg;
} dpu_composer_x_lyr4_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr4_y_start_end_t
  * @address     0x00cc
  * @brief       lyr4上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_area_top    : 16; /* RW, reset: 0x0000, layer04 blend area top */
        unsigned int layer04_area_bottom : 16; /* RW, reset: 0x0000, layer04 blend area bottom */
    } reg;
} dpu_composer_x_lyr4_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr4_solid_r_t
  * @address     0x00d0
  * @brief       lyr4 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_solid_color_r : 10; /* RW, reset: 0x000, layer04 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr4_solid_r_t;
/**
  * @union       dpu_composer_x_lyr4_solid_g_t
  * @address     0x00d4
  * @brief       lyr4 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_solid_color_g : 10; /* RW, reset: 0x000, layer04 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr4_solid_g_t;
/**
  * @union       dpu_composer_x_lyr4_solid_b_a_t
  * @address     0x00d8
  * @brief       lyr4 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_solid_color_b : 10; /* RW, reset: 0x000, layer04 solid color b param */
        unsigned int layer04_solid_color_a :  8; /* RW, reset: 0x00, layer04 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr4_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr4_blend_t
  * @address     0x00dc
  * @brief       lyr4合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer04_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer04_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer04_alpha_ratio    :  8; /* RW, reset: 0x00, layer04 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer04_layer_alpha    :  8; /* RW, reset: 0x00, layer04 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr4_blend_t;
/**
  * @union       dpu_composer_x_lyr4_ctrl_t
  * @address     0x00e0
  * @brief       lyr4控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer04_en              :  1; /* RW, reset: 0x0, layer04 blend enable */
        unsigned int layer04_dma_id          :  4; /* RW, reset: 0x0, layer04 dma id */
        unsigned int layer04_solid_en        :  1; /* RW, reset: 0x0, layer04 solid enable */
        unsigned int layer04_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr4_ctrl_t;
/**
  * @union       dpu_composer_x_lyr5_x_start_end_t
  * @address     0x00e4
  * @brief       lyr5左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_area_left  : 16; /* RW, reset: 0x0000, layer05 blend area left */
        unsigned int layer05_area_right : 16; /* RW, reset: 0x0000, layer05 blend area right */
    } reg;
} dpu_composer_x_lyr5_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr5_y_start_end_t
  * @address     0x00e8
  * @brief       lyr5上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_area_top    : 16; /* RW, reset: 0x0000, layer05 blend area top */
        unsigned int layer05_area_bottom : 16; /* RW, reset: 0x0000, layer05 blend area bottom */
    } reg;
} dpu_composer_x_lyr5_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr5_solid_r_t
  * @address     0x00ec
  * @brief       lyr5 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_solid_color_r : 10; /* RW, reset: 0x000, layer05 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr5_solid_r_t;
/**
  * @union       dpu_composer_x_lyr5_solid_g_t
  * @address     0x00f0
  * @brief       lyr5 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_solid_color_g : 10; /* RW, reset: 0x000, layer05 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr5_solid_g_t;
/**
  * @union       dpu_composer_x_lyr5_solid_b_a_t
  * @address     0x00f4
  * @brief       lyr5 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_solid_color_b : 10; /* RW, reset: 0x000, layer05 solid color b param */
        unsigned int layer05_solid_color_a :  8; /* RW, reset: 0x00, layer05 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr5_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr5_blend_t
  * @address     0x00f8
  * @brief       lyr5合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer05_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer05_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer05_alpha_ratio    :  8; /* RW, reset: 0x00, layer05 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer05_layer_alpha    :  8; /* RW, reset: 0x00, layer05 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr5_blend_t;
/**
  * @union       dpu_composer_x_lyr5_ctrl_t
  * @address     0x00fc
  * @brief       lyr5控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer05_en              :  1; /* RW, reset: 0x0, layer05 blend enable */
        unsigned int layer05_dma_id          :  4; /* RW, reset: 0x0, layer05 dma id */
        unsigned int layer05_solid_en        :  1; /* RW, reset: 0x0, layer05 solid enable */
        unsigned int layer05_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr5_ctrl_t;
/**
  * @union       dpu_composer_x_lyr6_x_start_end_t
  * @address     0x0100
  * @brief       lyr6左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_area_left  : 16; /* RW, reset: 0x0000, layer06 blend area left */
        unsigned int layer06_area_right : 16; /* RW, reset: 0x0000, layer06 blend area right */
    } reg;
} dpu_composer_x_lyr6_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr6_y_start_end_t
  * @address     0x0104
  * @brief       lyr6上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_area_top    : 16; /* RW, reset: 0x0000, layer06 blend area top */
        unsigned int layer06_area_bottom : 16; /* RW, reset: 0x0000, layer06 blend area bottom */
    } reg;
} dpu_composer_x_lyr6_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr6_solid_r_t
  * @address     0x0108
  * @brief       lyr6 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_solid_color_r : 10; /* RW, reset: 0x000, layer06 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr6_solid_r_t;
/**
  * @union       dpu_composer_x_lyr6_solid_g_t
  * @address     0x010c
  * @brief       lyr6 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_solid_color_g : 10; /* RW, reset: 0x000, layer06 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr6_solid_g_t;
/**
  * @union       dpu_composer_x_lyr6_solid_b_a_t
  * @address     0x0110
  * @brief       lyr6 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_solid_color_b : 10; /* RW, reset: 0x000, layer06 solid color b param */
        unsigned int layer06_solid_color_a :  8; /* RW, reset: 0x00, layer06 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr6_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr6_blend_t
  * @address     0x0114
  * @brief       lyr6合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer06_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer06_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer06_alpha_ratio    :  8; /* RW, reset: 0x00, layer06 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer06_layer_alpha    :  8; /* RW, reset: 0x00, layer06 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr6_blend_t;
/**
  * @union       dpu_composer_x_lyr6_ctrl_t
  * @address     0x0118
  * @brief       lyr6控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer06_en              :  1; /* RW, reset: 0x0, layer06 blend enable */
        unsigned int layer06_dma_id          :  4; /* RW, reset: 0x0, layer06 dma id */
        unsigned int layer06_solid_en        :  1; /* RW, reset: 0x0, layer06 solid enable */
        unsigned int layer06_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr6_ctrl_t;
/**
  * @union       dpu_composer_x_lyr7_x_start_end_t
  * @address     0x011c
  * @brief       lyr7左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_area_left  : 16; /* RW, reset: 0x0000, layer07 blend area left */
        unsigned int layer07_area_right : 16; /* RW, reset: 0x0000, layer07 blend area right */
    } reg;
} dpu_composer_x_lyr7_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr7_y_start_end_t
  * @address     0x0120
  * @brief       lyr7上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_area_top    : 16; /* RW, reset: 0x0000, layer07 blend area top */
        unsigned int layer07_area_bottom : 16; /* RW, reset: 0x0000, layer07 blend area bottom */
    } reg;
} dpu_composer_x_lyr7_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr7_solid_r_t
  * @address     0x0124
  * @brief       lyr7 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_solid_color_r : 10; /* RW, reset: 0x000, layer07 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr7_solid_r_t;
/**
  * @union       dpu_composer_x_lyr7_solid_g_t
  * @address     0x0128
  * @brief       lyr7 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_solid_color_g : 10; /* RW, reset: 0x000, layer07 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr7_solid_g_t;
/**
  * @union       dpu_composer_x_lyr7_solid_b_a_t
  * @address     0x012c
  * @brief       lyr7 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_solid_color_b : 10; /* RW, reset: 0x000, layer07 solid color b param */
        unsigned int layer07_solid_color_a :  8; /* RW, reset: 0x00, layer07 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr7_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr7_blend_t
  * @address     0x0130
  * @brief       lyr7合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer07_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer07_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer07_alpha_ratio    :  8; /* RW, reset: 0x00, layer07 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer07_layer_alpha    :  8; /* RW, reset: 0x00, layer07 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr7_blend_t;
/**
  * @union       dpu_composer_x_lyr7_ctrl_t
  * @address     0x0134
  * @brief       lyr7控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer07_en              :  1; /* RW, reset: 0x0, layer07 blend enable */
        unsigned int layer07_dma_id          :  4; /* RW, reset: 0x0, layer07 dma id */
        unsigned int layer07_solid_en        :  1; /* RW, reset: 0x0, layer07 solid enable */
        unsigned int layer07_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr7_ctrl_t;
/**
  * @union       dpu_composer_x_lyr8_x_start_end_t
  * @address     0x0138
  * @brief       lyr8左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_area_left  : 16; /* RW, reset: 0x0000, layer08 blend area left */
        unsigned int layer08_area_right : 16; /* RW, reset: 0x0000, layer08 blend area right */
    } reg;
} dpu_composer_x_lyr8_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr8_y_start_end_t
  * @address     0x013c
  * @brief       lyr8上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_area_top    : 16; /* RW, reset: 0x0000, layer08 blend area top */
        unsigned int layer08_area_bottom : 16; /* RW, reset: 0x0000, layer08 blend area bottom */
    } reg;
} dpu_composer_x_lyr8_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr8_solid_r_t
  * @address     0x0140
  * @brief       lyr8 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_solid_color_r : 10; /* RW, reset: 0x000, layer08 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr8_solid_r_t;
/**
  * @union       dpu_composer_x_lyr8_solid_g_t
  * @address     0x0144
  * @brief       lyr8 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_solid_color_g : 10; /* RW, reset: 0x000, layer08 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr8_solid_g_t;
/**
  * @union       dpu_composer_x_lyr8_solid_b_a_t
  * @address     0x0148
  * @brief       lyr8 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_solid_color_b : 10; /* RW, reset: 0x000, layer08 solid color b param */
        unsigned int layer08_solid_color_a :  8; /* RW, reset: 0x00, layer08 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr8_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr8_blend_t
  * @address     0x014c
  * @brief       lyr8合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer08_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer08_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer08_alpha_ratio    :  8; /* RW, reset: 0x00, layer08 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer08_layer_alpha    :  8; /* RW, reset: 0x00, layer08 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr8_blend_t;
/**
  * @union       dpu_composer_x_lyr8_ctrl_t
  * @address     0x0150
  * @brief       lyr8控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer08_en              :  1; /* RW, reset: 0x0, layer08 blend enable */
        unsigned int layer08_dma_id          :  4; /* RW, reset: 0x0, layer08 dma id */
        unsigned int layer08_solid_en        :  1; /* RW, reset: 0x0, layer08 solid enable */
        unsigned int layer08_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr8_ctrl_t;
/**
  * @union       dpu_composer_x_lyr9_x_start_end_t
  * @address     0x0154
  * @brief       lyr9左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_area_left  : 16; /* RW, reset: 0x0000, layer09 blend area left */
        unsigned int layer09_area_right : 16; /* RW, reset: 0x0000, layer09 blend area right */
    } reg;
} dpu_composer_x_lyr9_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr9_y_start_end_t
  * @address     0x0158
  * @brief       lyr9上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_area_top    : 16; /* RW, reset: 0x0000, layer09 blend area top */
        unsigned int layer09_area_bottom : 16; /* RW, reset: 0x0000, layer09 blend area bottom */
    } reg;
} dpu_composer_x_lyr9_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr9_solid_r_t
  * @address     0x015c
  * @brief       lyr9 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_solid_color_r : 10; /* RW, reset: 0x000, layer09 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr9_solid_r_t;
/**
  * @union       dpu_composer_x_lyr9_solid_g_t
  * @address     0x0160
  * @brief       lyr9 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_solid_color_g : 10; /* RW, reset: 0x000, layer09 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr9_solid_g_t;
/**
  * @union       dpu_composer_x_lyr9_solid_b_a_t
  * @address     0x0164
  * @brief       lyr9 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_solid_color_b : 10; /* RW, reset: 0x000, layer09 solid color b param */
        unsigned int layer09_solid_color_a :  8; /* RW, reset: 0x00, layer09 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr9_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr9_blend_t
  * @address     0x0168
  * @brief       lyr9合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer09_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer09_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer09_alpha_ratio    :  8; /* RW, reset: 0x00, layer09 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer09_layer_alpha    :  8; /* RW, reset: 0x00, layer09 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr9_blend_t;
/**
  * @union       dpu_composer_x_lyr9_ctrl_t
  * @address     0x016c
  * @brief       lyr9控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer09_en              :  1; /* RW, reset: 0x0, layer09 blend enable */
        unsigned int layer09_dma_id          :  4; /* RW, reset: 0x0, layer09 dma id */
        unsigned int layer09_solid_en        :  1; /* RW, reset: 0x0, layer09 solid enable */
        unsigned int layer09_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr9_ctrl_t;
/**
  * @union       dpu_composer_x_lyr10_x_start_end_t
  * @address     0x0170
  * @brief       lyr10左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_area_left  : 16; /* RW, reset: 0x0000, layer10 blend area left */
        unsigned int layer10_area_right : 16; /* RW, reset: 0x0000, layer10 blend area right */
    } reg;
} dpu_composer_x_lyr10_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr10_y_start_end_t
  * @address     0x0174
  * @brief       lyr10上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_area_top    : 16; /* RW, reset: 0x0000, layer10 blend area top */
        unsigned int layer10_area_bottom : 16; /* RW, reset: 0x0000, layer10 blend area bottom */
    } reg;
} dpu_composer_x_lyr10_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr10_solid_r_t
  * @address     0x0178
  * @brief       lyr10 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_solid_color_r : 10; /* RW, reset: 0x000, layer10 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr10_solid_r_t;
/**
  * @union       dpu_composer_x_lyr10_solid_g_t
  * @address     0x017c
  * @brief       lyr10 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_solid_color_g : 10; /* RW, reset: 0x000, layer10 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr10_solid_g_t;
/**
  * @union       dpu_composer_x_lyr10_solid_b_a_t
  * @address     0x0180
  * @brief       lyr10 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_solid_color_b : 10; /* RW, reset: 0x000, layer10 solid color b param */
        unsigned int layer10_solid_color_a :  8; /* RW, reset: 0x00, layer10 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr10_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr10_blend_t
  * @address     0x0184
  * @brief       lyr10合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer10_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer10_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer10_alpha_ratio    :  8; /* RW, reset: 0x00, layer10 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer10_layer_alpha    :  8; /* RW, reset: 0x00, layer10 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr10_blend_t;
/**
  * @union       dpu_composer_x_lyr10_ctrl_t
  * @address     0x0188
  * @brief       lyr10控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer10_en              :  1; /* RW, reset: 0x0, layer10 blend enable */
        unsigned int layer10_dma_id          :  4; /* RW, reset: 0x0, layer10 dma id */
        unsigned int layer10_solid_en        :  1; /* RW, reset: 0x0, layer10 solid enable */
        unsigned int layer10_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr10_ctrl_t;
/**
  * @union       dpu_composer_x_lyr11_x_start_end_t
  * @address     0x018c
  * @brief       lyr11左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_area_left  : 16; /* RW, reset: 0x0000, layer11 blend area left */
        unsigned int layer11_area_right : 16; /* RW, reset: 0x0000, layer11 blend area right */
    } reg;
} dpu_composer_x_lyr11_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr11_y_start_end_t
  * @address     0x0190
  * @brief       lyr11上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_area_top    : 16; /* RW, reset: 0x0000, layer11 blend area top */
        unsigned int layer11_area_bottom : 16; /* RW, reset: 0x0000, layer11 blend area bottom */
    } reg;
} dpu_composer_x_lyr11_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr11_solid_r_t
  * @address     0x0194
  * @brief       lyr11 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_solid_color_r : 10; /* RW, reset: 0x000, layer11 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr11_solid_r_t;
/**
  * @union       dpu_composer_x_lyr11_solid_g_t
  * @address     0x0198
  * @brief       lyr11 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_solid_color_g : 10; /* RW, reset: 0x000, layer11 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr11_solid_g_t;
/**
  * @union       dpu_composer_x_lyr11_solid_b_a_t
  * @address     0x019c
  * @brief       lyr11 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_solid_color_b : 10; /* RW, reset: 0x000, layer11 solid color b param */
        unsigned int layer11_solid_color_a :  8; /* RW, reset: 0x00, layer11 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr11_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr11_blend_t
  * @address     0x01a0
  * @brief       lyr11合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer11_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer11_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer11_alpha_ratio    :  8; /* RW, reset: 0x00, layer11 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer11_layer_alpha    :  8; /* RW, reset: 0x00, layer11 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr11_blend_t;
/**
  * @union       dpu_composer_x_lyr11_ctrl_t
  * @address     0x01a4
  * @brief       lyr11控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer11_en              :  1; /* RW, reset: 0x0, layer11 blend enable */
        unsigned int layer11_dma_id          :  4; /* RW, reset: 0x0, layer11 dma id */
        unsigned int layer11_solid_en        :  1; /* RW, reset: 0x0, layer11 solid enable */
        unsigned int layer11_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr11_ctrl_t;
/**
  * @union       dpu_composer_x_lyr12_x_start_end_t
  * @address     0x01a8
  * @brief       lyr12左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_area_left  : 16; /* RW, reset: 0x0000, layer12 blend area left */
        unsigned int layer12_area_right : 16; /* RW, reset: 0x0000, layer12 blend area right */
    } reg;
} dpu_composer_x_lyr12_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr12_y_start_end_t
  * @address     0x01ac
  * @brief       lyr12上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_area_top    : 16; /* RW, reset: 0x0000, layer12 blend area top */
        unsigned int layer12_area_bottom : 16; /* RW, reset: 0x0000, layer12 blend area bottom */
    } reg;
} dpu_composer_x_lyr12_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr12_solid_r_t
  * @address     0x01b0
  * @brief       lyr12 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_solid_color_r : 10; /* RW, reset: 0x000, layer12 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr12_solid_r_t;
/**
  * @union       dpu_composer_x_lyr12_solid_g_t
  * @address     0x01b4
  * @brief       lyr12 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_solid_color_g : 10; /* RW, reset: 0x000, layer12 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr12_solid_g_t;
/**
  * @union       dpu_composer_x_lyr12_solid_b_a_t
  * @address     0x01b8
  * @brief       lyr12 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_solid_color_b : 10; /* RW, reset: 0x000, layer12 solid color b param */
        unsigned int layer12_solid_color_a :  8; /* RW, reset: 0x00, layer12 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr12_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr12_blend_t
  * @address     0x01bc
  * @brief       lyr12合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer12_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer12_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer12_alpha_ratio    :  8; /* RW, reset: 0x00, layer12 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer12_layer_alpha    :  8; /* RW, reset: 0x00, layer12 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr12_blend_t;
/**
  * @union       dpu_composer_x_lyr12_ctrl_t
  * @address     0x01c0
  * @brief       lyr12控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer12_en              :  1; /* RW, reset: 0x0, layer12 blend enable */
        unsigned int layer12_dma_id          :  4; /* RW, reset: 0x0, layer12 dma id */
        unsigned int layer12_solid_en        :  1; /* RW, reset: 0x0, layer12 solid enable */
        unsigned int layer12_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr12_ctrl_t;
/**
  * @union       dpu_composer_x_lyr13_x_start_end_t
  * @address     0x01c4
  * @brief       lyr13左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_area_left  : 16; /* RW, reset: 0x0000, layer13 blend area left */
        unsigned int layer13_area_right : 16; /* RW, reset: 0x0000, layer13 blend area right */
    } reg;
} dpu_composer_x_lyr13_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr13_y_start_end_t
  * @address     0x01c8
  * @brief       lyr13上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_area_top    : 16; /* RW, reset: 0x0000, layer13 blend area top */
        unsigned int layer13_area_bottom : 16; /* RW, reset: 0x0000, layer13 blend area bottom */
    } reg;
} dpu_composer_x_lyr13_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr13_solid_r_t
  * @address     0x01cc
  * @brief       lyr13 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_solid_color_r : 10; /* RW, reset: 0x000, layer13 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr13_solid_r_t;
/**
  * @union       dpu_composer_x_lyr13_solid_g_t
  * @address     0x01d0
  * @brief       lyr13 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_solid_color_g : 10; /* RW, reset: 0x000, layer13 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr13_solid_g_t;
/**
  * @union       dpu_composer_x_lyr13_solid_b_a_t
  * @address     0x01d4
  * @brief       lyr13 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_solid_color_b : 10; /* RW, reset: 0x000, layer13 solid color b param */
        unsigned int layer13_solid_color_a :  8; /* RW, reset: 0x00, layer13 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr13_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr13_blend_t
  * @address     0x01d8
  * @brief       lyr13合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer13_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer13_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer13_alpha_ratio    :  8; /* RW, reset: 0x00, layer13 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer13_layer_alpha    :  8; /* RW, reset: 0x00, layer13 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr13_blend_t;
/**
  * @union       dpu_composer_x_lyr13_ctrl_t
  * @address     0x01dc
  * @brief       lyr13控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer13_en              :  1; /* RW, reset: 0x0, layer13 blend enable */
        unsigned int layer13_dma_id          :  4; /* RW, reset: 0x0, layer13 dma id */
        unsigned int layer13_solid_en        :  1; /* RW, reset: 0x0, layer13 solid enable */
        unsigned int layer13_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr13_ctrl_t;
/**
  * @union       dpu_composer_x_lyr14_x_start_end_t
  * @address     0x01e0
  * @brief       lyr14左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_area_left  : 16; /* RW, reset: 0x0000, layer14 blend area left */
        unsigned int layer14_area_right : 16; /* RW, reset: 0x0000, layer14 blend area right */
    } reg;
} dpu_composer_x_lyr14_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr14_y_start_end_t
  * @address     0x01e4
  * @brief       lyr14上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_area_top    : 16; /* RW, reset: 0x0000, layer14 blend area top */
        unsigned int layer14_area_bottom : 16; /* RW, reset: 0x0000, layer14 blend area bottom */
    } reg;
} dpu_composer_x_lyr14_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr14_solid_r_t
  * @address     0x01e8
  * @brief       lyr14 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_solid_color_r : 10; /* RW, reset: 0x000, layer14 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr14_solid_r_t;
/**
  * @union       dpu_composer_x_lyr14_solid_g_t
  * @address     0x01ec
  * @brief       lyr14 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_solid_color_g : 10; /* RW, reset: 0x000, layer14 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr14_solid_g_t;
/**
  * @union       dpu_composer_x_lyr14_solid_b_a_t
  * @address     0x01f0
  * @brief       lyr14 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_solid_color_b : 10; /* RW, reset: 0x000, layer14 solid color b param */
        unsigned int layer14_solid_color_a :  8; /* RW, reset: 0x00, layer14 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr14_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr14_blend_t
  * @address     0x01f4
  * @brief       lyr14合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer14_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer14_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer14_alpha_ratio    :  8; /* RW, reset: 0x00, layer14 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer14_layer_alpha    :  8; /* RW, reset: 0x00, layer14 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr14_blend_t;
/**
  * @union       dpu_composer_x_lyr14_ctrl_t
  * @address     0x01f8
  * @brief       lyr14控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer14_en              :  1; /* RW, reset: 0x0, layer14 blend enable */
        unsigned int layer14_dma_id          :  4; /* RW, reset: 0x0, layer14 dma id */
        unsigned int layer14_solid_en        :  1; /* RW, reset: 0x0, layer14 solid enable */
        unsigned int layer14_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr14_ctrl_t;
/**
  * @union       dpu_composer_x_lyr15_x_start_end_t
  * @address     0x01fc
  * @brief       lyr15左/右坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_area_left  : 16; /* RW, reset: 0x0000, layer15 blend area left */
        unsigned int layer15_area_right : 16; /* RW, reset: 0x0000, layer15 blend area right */
    } reg;
} dpu_composer_x_lyr15_x_start_end_t;
/**
  * @union       dpu_composer_x_lyr15_y_start_end_t
  * @address     0x0200
  * @brief       lyr15上/下坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_area_top    : 16; /* RW, reset: 0x0000, layer15 blend area top */
        unsigned int layer15_area_bottom : 16; /* RW, reset: 0x0000, layer15 blend area bottom */
    } reg;
} dpu_composer_x_lyr15_y_start_end_t;
/**
  * @union       dpu_composer_x_lyr15_solid_r_t
  * @address     0x0204
  * @brief       lyr15 solid层R分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_solid_color_r : 10; /* RW, reset: 0x000, layer15 solid color r param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr15_solid_r_t;
/**
  * @union       dpu_composer_x_lyr15_solid_g_t
  * @address     0x0208
  * @brief       lyr15 solid层G分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_solid_color_g : 10; /* RW, reset: 0x000, layer15 solid color g param */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr15_solid_g_t;
/**
  * @union       dpu_composer_x_lyr15_solid_b_a_t
  * @address     0x020c
  * @brief       lyr15 solid层B及Alpha分量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_solid_color_b : 10; /* RW, reset: 0x000, layer15 solid color b param */
        unsigned int layer15_solid_color_a :  8; /* RW, reset: 0x00, layer15 solid color a param */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr15_solid_b_a_t;
/**
  * @union       dpu_composer_x_lyr15_blend_t
  * @address     0x0210
  * @brief       lyr15合成相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_blend_sel      :  2; /* RW, reset: 0x0, layer* blend sel: \n0-layer alpha \n1-pixel alpha \n2-layer&pxl alpha */
        unsigned int layer15_blend_mode     :  2; /* RW, reset: 0x0, 合成模式选择，0：normal；1：pre_multiple；2：special */
        unsigned int layer15_spe_alpha_mode :  1; /* RW, reset: 0x0, 在alpha normal合成方式中，选择使不使用alpha_ratio，0：使用alpha ratio参与合成；1：不使用alpha ratio */
        unsigned int layer15_alpha_ratio    :  8; /* RW, reset: 0x00, layer15 alpha ratio used to \ncalculate dst alpha */
        unsigned int layer15_layer_alpha    :  8; /* RW, reset: 0x00, layer15 layer alpha */
        unsigned int reserved_0             : 11; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr15_blend_t;
/**
  * @union       dpu_composer_x_lyr15_ctrl_t
  * @address     0x0214
  * @brief       lyr15控制相关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer15_en              :  1; /* RW, reset: 0x0, layer15 blend enable */
        unsigned int layer15_dma_id          :  4; /* RW, reset: 0x0, layer15 dma id */
        unsigned int layer15_solid_en        :  1; /* RW, reset: 0x0, layer15 solid enable */
        unsigned int layer15_solid_area_mode :  1; /* RW, reset: 0x0, 当solid_en打开时，选择合成范围。0：inside；1：outside(不包括矩形区域边框) */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} dpu_composer_x_lyr15_ctrl_t;
/**
  * @union       dpu_composer_x_cmps_proc_loc_t
  * @address     0x0258
  * @brief       合成行/列坐标及输出vld/rdy
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_proc_location : 32; /* RO, reset: 0x80000000, [31]：cmps_ready_i；\n[30]：cmps_valid_o；\n[29:16]：pxl_cnt[13:0]，合成处理的列坐标，pxl number；\n[15:0]：pxl_cnt[15:0]，合成处理的行坐标，line number */
    } reg;
} dpu_composer_x_cmps_proc_loc_t;
/**
  * @union       dpu_composer_x_crc_en_t
  * @address     0x0360
  * @brief       CRC检测开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_en     : 16; /* RW, reset: 0x0000, The crc for each ROI region calculates the enable signal;\nCRC_EN[i]=1:enable cal,0<=i<=15 */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_composer_x_crc_en_t;
/**
  * @union       dpu_composer_x_cmps_secu_int_int_raw_t
  * @address     0x0470
  * @brief       cmps安全错误中断相关 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_lyr00_dma_secu_err_int_raw :  1; /* W1C, reset: 0x0, Composer layer00 secu_en_0与对应DMA安全CS值不一致的错误中断。 raw, default 0 */
        unsigned int cmps_lyr01_dma_secu_err_int_raw :  1; /* W1C, reset: 0x0, Composer layer01 secu_en_1与对应DMA安全CS值不一致的错误中断。 raw, default 0 */
        unsigned int cmps_lyr_num_err_int_raw        :  1; /* W1C, reset: 0x0, Composer同点合成图层超过8的错误中断。 raw, default 0 */
        unsigned int cmps_secu_en_val_err_int_raw    :  1; /* W1C, reset: 0x0, Composer {secu_en_1,secu_en_0}配置值为2'b10的错误中断。 raw, default 0 */
        unsigned int reserved_0                      : 28; /* NA, reserved */
    } reg;
} dpu_composer_x_cmps_secu_int_int_raw_t;
/**
  * @union       dpu_composer_x_cmps_secu_int_int_force_t
  * @address     0x0474
  * @brief       cmps安全错误中断相关 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_lyr00_dma_secu_err_int_raw :  1; /* W1S, reset: 0x0, Composer layer00 secu_en_0与对应DMA安全CS值不一致的错误中断。 force, write 1 set, debug use */
        unsigned int cmps_lyr01_dma_secu_err_int_raw :  1; /* W1S, reset: 0x0, Composer layer01 secu_en_1与对应DMA安全CS值不一致的错误中断。 force, write 1 set, debug use */
        unsigned int cmps_lyr_num_err_int_raw        :  1; /* W1S, reset: 0x0, Composer同点合成图层超过8的错误中断。 force, write 1 set, debug use */
        unsigned int cmps_secu_en_val_err_int_raw    :  1; /* W1S, reset: 0x0, Composer {secu_en_1,secu_en_0}配置值为2'b10的错误中断。 force, write 1 set, debug use */
        unsigned int reserved_0                      : 28; /* NA, reserved */
    } reg;
} dpu_composer_x_cmps_secu_int_int_force_t;
/**
  * @union       dpu_composer_x_cmps_secu_int_int_mask_t
  * @address     0x0478
  * @brief       cmps安全错误中断相关 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_lyr00_dma_secu_err_int_mask :  1; /* RW, reset: 0x1, Composer layer00 secu_en_0与对应DMA安全CS值不一致的错误中断。 mask, default 1, int off */
        unsigned int cmps_lyr01_dma_secu_err_int_mask :  1; /* RW, reset: 0x1, Composer layer01 secu_en_1与对应DMA安全CS值不一致的错误中断。 mask, default 1, int off */
        unsigned int cmps_lyr_num_err_int_mask        :  1; /* RW, reset: 0x1, Composer同点合成图层超过8的错误中断。 mask, default 1, int off */
        unsigned int cmps_secu_en_val_err_int_mask    :  1; /* RW, reset: 0x1, Composer {secu_en_1,secu_en_0}配置值为2'b10的错误中断。 mask, default 1, int off */
        unsigned int reserved_0                       : 28; /* NA, reserved */
    } reg;
} dpu_composer_x_cmps_secu_int_int_mask_t;
/**
  * @union       dpu_composer_x_cmps_secu_int_int_status_t
  * @address     0x047c
  * @brief       cmps安全错误中断相关 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_lyr00_dma_secu_err_int_status :  1; /* RO, reset: 0x0, Composer layer00 secu_en_0与对应DMA安全CS值不一致的错误中断。 stauts default 0 */
        unsigned int cmps_lyr01_dma_secu_err_int_status :  1; /* RO, reset: 0x0, Composer layer01 secu_en_1与对应DMA安全CS值不一致的错误中断。 stauts default 0 */
        unsigned int cmps_lyr_num_err_int_status        :  1; /* RO, reset: 0x0, Composer同点合成图层超过8的错误中断。 stauts default 0 */
        unsigned int cmps_secu_en_val_err_int_status    :  1; /* RO, reset: 0x0, Composer {secu_en_1,secu_en_0}配置值为2'b10的错误中断。 stauts default 0 */
        unsigned int reserved_0                         : 28; /* NA, reserved */
    } reg;
} dpu_composer_x_cmps_secu_int_int_status_t;

/*part 'CRC_INIT' start --> */
/**
  * @union       dpu_composer_x_crc_init_0_t
  * @address     0x03a4
  * @brief       CRC迭代计算初始值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_init_0 : 16; /* RW, reset: 0x0000, The initial value of the CRC calculation */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_composer_x_crc_init_0_t;
/*<-- part 'CRC_INIT' end*/

/*part 'ROI_W' start --> */
/**
  * @union       dpu_composer_x_roi_w_0_t
  * @address     0x02e0
  * @brief       ROI区域宽度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_w_0    :  9; /* RW, reset: 0x000, The width of the ROI rectangular area */
        unsigned int reserved_0 : 23; /* NA, reserved */
    } reg;
} dpu_composer_x_roi_w_0_t;
/*<-- part 'ROI_W' end*/

/*part 'LYR0_15_PROC_LOC' start --> */
/**
  * @union       dpu_composer_x_lyr0_15_proc_loc_0_t
  * @address     0x0218
  * @brief       lyr0~lyr15每一层剩余合成行数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer_proc_location_0 : 32; /* RO, reset: 0x00000000, line number waited to be processed，还剩多少行需要合成 */
    } reg;
} dpu_composer_x_lyr0_15_proc_loc_0_t;
/*<-- part 'LYR0_15_PROC_LOC' end*/

/*part 'CRC_RES' start --> */
/**
  * @union       dpu_composer_x_crc_res_0_t
  * @address     0x0424
  * @brief       安全图标检测最终输出结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_res_0  : 32; /* RO, reset: 0x00000000, The return value of the CRC hardware calculation result */
    } reg;
} dpu_composer_x_crc_res_0_t;
/*<-- part 'CRC_RES' end*/

/*part 'XOR_OUT' start --> */
/**
  * @union       dpu_composer_x_xor_out_0_t
  * @address     0x03e4
  * @brief       与CRC最终计算结果相异或的值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int xor_out_0  : 16; /* RW, reset: 0x0000, The CRC calculation results need to be XOR calculated with this variable */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_composer_x_xor_out_0_t;
/*<-- part 'XOR_OUT' end*/

/*part 'ROI_X' start --> */
/**
  * @union       dpu_composer_x_roi_x_0_t
  * @address     0x0260
  * @brief       ROI检测区域水平起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_x_0    : 16; /* RW, reset: 0x0000, The coordinate value of the point in the upper left corner of the ROI rectangular area */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_composer_x_roi_x_0_t;
/*<-- part 'ROI_X' end*/

/*part 'ROI_H' start --> */
/**
  * @union       dpu_composer_x_roi_h_0_t
  * @address     0x0320
  * @brief       ROI区域高度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_h_0    :  9; /* RW, reset: 0x000, The height of the rectangular area of the ROI */
        unsigned int reserved_0 : 23; /* NA, reserved */
    } reg;
} dpu_composer_x_roi_h_0_t;
/*<-- part 'ROI_H' end*/

/*part 'ROI_Y' start --> */
/**
  * @union       dpu_composer_x_roi_y_0_t
  * @address     0x02a0
  * @brief       ROI检测区域垂直起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_y_0    : 16; /* RW, reset: 0x0000, The coordinate value of the point in the upper left corner of the ROI rectangular area */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_composer_x_roi_y_0_t;
/*<-- part 'ROI_Y' end*/

#endif /* __DPU_COMPOSER_X_REGIF_H__ */
