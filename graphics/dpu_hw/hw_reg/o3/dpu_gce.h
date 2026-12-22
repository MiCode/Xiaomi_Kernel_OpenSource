/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_gce
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2024-12-19 19:24:32
 * author/date  : 2024.8.28/yanglongjun
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_GCE_REGIF_H__
#define __DPU_GCE_REGIF_H__

#define DPU_GCE_REG_DEFAULT_NS          0x0000
#define DPU_GCE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT        0 /* reg_default_ns, W1P, 1 bit */
#define DPU_GCE_RELOAD_EN_NS            0x000c
#define DPU_GCE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT         0
#define DPU_GCE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK          0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_GCE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT         1
#define DPU_GCE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK          0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_GCE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT          2
#define DPU_GCE_RELOAD_EN_NS_SHADOW_READ_EN_MASK           0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_GCE_FORCE_PULSE             0x0014
#define DPU_GCE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT       0 /* force_update_pulse, W1P, 1 bit */
#define DPU_GCE_ENABLE_CTRL             0x0040
#define DPU_GCE_ENABLE_CTRL_ENABLE_SHIFT                   0
#define DPU_GCE_ENABLE_CTRL_ENABLE_MASK                    0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_GCE_FIRST_FRAME_CTRL        0x0044
#define DPU_GCE_FIRST_FRAME_CTRL_FIRST_FRAME_EN_SHIFT      0
#define DPU_GCE_FIRST_FRAME_CTRL_FIRST_FRAME_EN_MASK       0x00000001 /* FIRST_FRAME_EN, RW, 1 bit */
#define DPU_GCE_POWER_ON_CTRL           0x0048
#define DPU_GCE_POWER_ON_CTRL_POWER_ON_RECOVERY_SHIFT      0
#define DPU_GCE_POWER_ON_CTRL_POWER_ON_RECOVERY_MASK       0x00000001 /* POWER_ON_RECOVERY, RW, 1 bit */
#define DPU_GCE_ROI_COOR                0x0050
#define DPU_GCE_ROI_COOR_ROI_X_SHIFT                       0
#define DPU_GCE_ROI_COOR_ROI_X_MASK                        0x00001fff /* ROI_X, RW, 13 bit */
#define DPU_GCE_ROI_COOR_ROI_Y_SHIFT                       16
#define DPU_GCE_ROI_COOR_ROI_Y_MASK                        0x0fff0000 /* ROI_Y, RW, 12 bit */
#define DPU_GCE_ROI_SIZE                0x0054
#define DPU_GCE_ROI_SIZE_ROI_W_SHIFT                       0
#define DPU_GCE_ROI_SIZE_ROI_W_MASK                        0x00001fff /* ROI_W, RW, 13 bit */
#define DPU_GCE_ROI_SIZE_ROI_H_SHIFT                       16
#define DPU_GCE_ROI_SIZE_ROI_H_MASK                        0x1fff0000 /* ROI_H, RW, 13 bit */
#define DPU_GCE_HIST_MODE_SEL           0x00a0
#define DPU_GCE_HIST_MODE_SEL_HIST_MODE_SHIFT              0
#define DPU_GCE_HIST_MODE_SEL_HIST_MODE_MASK               0x00000001 /* HIST_MODE, RW, 1 bit */
#define DPU_GCE_TM_MODE_SEL             0x00b0
#define DPU_GCE_TM_MODE_SEL_TM_MODE_SHIFT                  0
#define DPU_GCE_TM_MODE_SEL_TM_MODE_MASK                   0x00000001 /* TM_MODE, RW, 1 bit */
#define DPU_GCE_TM_ALPHA_CTRL           0x00b4
#define DPU_GCE_TM_ALPHA_CTRL_DST_ALPHA_SHIFT              0
#define DPU_GCE_TM_ALPHA_CTRL_DST_ALPHA_MASK               0x000000ff /* DST_ALPHA, RW, 8 bit */
#define DPU_GCE_TM_ALPHA_CTRL_ALPHA_STEP_SHIFT             8
#define DPU_GCE_TM_ALPHA_CTRL_ALPHA_STEP_MASK              0x0000ff00 /* ALPHA_STEP, RW, 8 bit */
#define DPU_GCE_TM_ALPHA_CTRL_SKIP_FRAMES_SHIFT            16
#define DPU_GCE_TM_ALPHA_CTRL_SKIP_FRAMES_MASK             0x00ff0000 /* SKIP_FRAMES, RW, 8 bit */
#define DPU_GCE_HIST_READ_DONE          0x00c0
#define DPU_GCE_HIST_READ_DONE_HIST_READ_DONE_SHIFT        0
#define DPU_GCE_HIST_READ_DONE_HIST_READ_DONE_MASK         0x00000001 /* HIST_READ_DONE, HSRW, 1 bit */
#define DPU_GCE_CURVE_WRITE_DONE        0x00c4
#define DPU_GCE_CURVE_WRITE_DONE_CURVE_WRITE_DONE_SHIFT    0
#define DPU_GCE_CURVE_WRITE_DONE_CURVE_WRITE_DONE_MASK     0x00000001 /* CURVE_WRITE_DONE, HSRW, 1 bit */
#define DPU_GCE_DEBUG_CTRL              0x00d0
#define DPU_GCE_DEBUG_CTRL_DEBUG_EN_SHIFT                  0
#define DPU_GCE_DEBUG_CTRL_DEBUG_EN_MASK                   0x00000001 /* DEBUG_EN, RW, 1 bit */
#define DPU_GCE_Y_MIX_RATIO             0x00f0
#define DPU_GCE_Y_MIX_RATIO_Y_MIX_RATIO_SHIFT              0
#define DPU_GCE_Y_MIX_RATIO_Y_MIX_RATIO_MASK               0x000001ff /* Y_MIX_RATIO, RW, 9 bit */
#define DPU_GCE_CUR_ALPHA               0x0110
#define DPU_GCE_CUR_ALPHA_CUR_ALPHA_SHIFT                  0
#define DPU_GCE_CUR_ALPHA_CUR_ALPHA_MASK                   0x000000ff /* CUR_ALPHA, HSRW, 8 bit */
#define DPU_GCE_CUR_ALPHA_SKIP_FRAME_CNT_SHIFT             16
#define DPU_GCE_CUR_ALPHA_SKIP_FRAME_CNT_MASK              0x00ff0000 /* SKIP_FRAME_CNT, HSRW, 8 bit */
#define DPU_GCE_GLOBAL_CURVE0           0x0320
#define DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_0_SHIFT   0
#define DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_0_MASK    0x000003ff /* ARRAY_GLOBAL_CURVE_0, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_1_SHIFT   16
#define DPU_GCE_GLOBAL_CURVE0_ARRAY_GLOBAL_CURVE_1_MASK    0x03ff0000 /* ARRAY_GLOBAL_CURVE_1, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE1           0x0324
#define DPU_GCE_GLOBAL_CURVE1_ARRAY_GLOBAL_CURVE_2_SHIFT   0
#define DPU_GCE_GLOBAL_CURVE1_ARRAY_GLOBAL_CURVE_2_MASK    0x000003ff /* ARRAY_GLOBAL_CURVE_2, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE1_ARRAY_GLOBAL_CURVE_3_SHIFT   16
#define DPU_GCE_GLOBAL_CURVE1_ARRAY_GLOBAL_CURVE_3_MASK    0x03ff0000 /* ARRAY_GLOBAL_CURVE_3, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE2           0x0328
#define DPU_GCE_GLOBAL_CURVE2_ARRAY_GLOBAL_CURVE_4_SHIFT   0
#define DPU_GCE_GLOBAL_CURVE2_ARRAY_GLOBAL_CURVE_4_MASK    0x000003ff /* ARRAY_GLOBAL_CURVE_4, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE2_ARRAY_GLOBAL_CURVE_5_SHIFT   16
#define DPU_GCE_GLOBAL_CURVE2_ARRAY_GLOBAL_CURVE_5_MASK    0x03ff0000 /* ARRAY_GLOBAL_CURVE_5, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE3           0x032c
#define DPU_GCE_GLOBAL_CURVE3_ARRAY_GLOBAL_CURVE_6_SHIFT   0
#define DPU_GCE_GLOBAL_CURVE3_ARRAY_GLOBAL_CURVE_6_MASK    0x000003ff /* ARRAY_GLOBAL_CURVE_6, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE3_ARRAY_GLOBAL_CURVE_7_SHIFT   16
#define DPU_GCE_GLOBAL_CURVE3_ARRAY_GLOBAL_CURVE_7_MASK    0x03ff0000 /* ARRAY_GLOBAL_CURVE_7, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE4           0x0330
#define DPU_GCE_GLOBAL_CURVE4_ARRAY_GLOBAL_CURVE_8_SHIFT   0
#define DPU_GCE_GLOBAL_CURVE4_ARRAY_GLOBAL_CURVE_8_MASK    0x000003ff /* ARRAY_GLOBAL_CURVE_8, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE4_ARRAY_GLOBAL_CURVE_9_SHIFT   16
#define DPU_GCE_GLOBAL_CURVE4_ARRAY_GLOBAL_CURVE_9_MASK    0x03ff0000 /* ARRAY_GLOBAL_CURVE_9, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE5           0x0334
#define DPU_GCE_GLOBAL_CURVE5_ARRAY_GLOBAL_CURVE_10_SHIFT  0
#define DPU_GCE_GLOBAL_CURVE5_ARRAY_GLOBAL_CURVE_10_MASK   0x000003ff /* ARRAY_GLOBAL_CURVE_10, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE5_ARRAY_GLOBAL_CURVE_11_SHIFT  16
#define DPU_GCE_GLOBAL_CURVE5_ARRAY_GLOBAL_CURVE_11_MASK   0x03ff0000 /* ARRAY_GLOBAL_CURVE_11, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE6           0x0338
#define DPU_GCE_GLOBAL_CURVE6_ARRAY_GLOBAL_CURVE_12_SHIFT  0
#define DPU_GCE_GLOBAL_CURVE6_ARRAY_GLOBAL_CURVE_12_MASK   0x000003ff /* ARRAY_GLOBAL_CURVE_12, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE6_ARRAY_GLOBAL_CURVE_13_SHIFT  16
#define DPU_GCE_GLOBAL_CURVE6_ARRAY_GLOBAL_CURVE_13_MASK   0x03ff0000 /* ARRAY_GLOBAL_CURVE_13, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE7           0x033c
#define DPU_GCE_GLOBAL_CURVE7_ARRAY_GLOBAL_CURVE_14_SHIFT  0
#define DPU_GCE_GLOBAL_CURVE7_ARRAY_GLOBAL_CURVE_14_MASK   0x000003ff /* ARRAY_GLOBAL_CURVE_14, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE7_ARRAY_GLOBAL_CURVE_15_SHIFT  16
#define DPU_GCE_GLOBAL_CURVE7_ARRAY_GLOBAL_CURVE_15_MASK   0x03ff0000 /* ARRAY_GLOBAL_CURVE_15, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE8           0x0340
#define DPU_GCE_GLOBAL_CURVE8_ARRAY_GLOBAL_CURVE_16_SHIFT  0
#define DPU_GCE_GLOBAL_CURVE8_ARRAY_GLOBAL_CURVE_16_MASK   0x000003ff /* ARRAY_GLOBAL_CURVE_16, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE8_ARRAY_GLOBAL_CURVE_17_SHIFT  16
#define DPU_GCE_GLOBAL_CURVE8_ARRAY_GLOBAL_CURVE_17_MASK   0x03ff0000 /* ARRAY_GLOBAL_CURVE_17, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE9           0x0344
#define DPU_GCE_GLOBAL_CURVE9_ARRAY_GLOBAL_CURVE_18_SHIFT  0
#define DPU_GCE_GLOBAL_CURVE9_ARRAY_GLOBAL_CURVE_18_MASK   0x000003ff /* ARRAY_GLOBAL_CURVE_18, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE9_ARRAY_GLOBAL_CURVE_19_SHIFT  16
#define DPU_GCE_GLOBAL_CURVE9_ARRAY_GLOBAL_CURVE_19_MASK   0x03ff0000 /* ARRAY_GLOBAL_CURVE_19, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE10          0x0348
#define DPU_GCE_GLOBAL_CURVE10_ARRAY_GLOBAL_CURVE_20_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE10_ARRAY_GLOBAL_CURVE_20_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_20, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE10_ARRAY_GLOBAL_CURVE_21_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE10_ARRAY_GLOBAL_CURVE_21_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_21, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE11          0x034c
#define DPU_GCE_GLOBAL_CURVE11_ARRAY_GLOBAL_CURVE_22_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE11_ARRAY_GLOBAL_CURVE_22_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_22, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE11_ARRAY_GLOBAL_CURVE_23_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE11_ARRAY_GLOBAL_CURVE_23_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_23, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE12          0x0350
#define DPU_GCE_GLOBAL_CURVE12_ARRAY_GLOBAL_CURVE_24_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE12_ARRAY_GLOBAL_CURVE_24_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_24, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE12_ARRAY_GLOBAL_CURVE_25_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE12_ARRAY_GLOBAL_CURVE_25_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_25, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE13          0x0354
#define DPU_GCE_GLOBAL_CURVE13_ARRAY_GLOBAL_CURVE_26_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE13_ARRAY_GLOBAL_CURVE_26_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_26, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE13_ARRAY_GLOBAL_CURVE_27_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE13_ARRAY_GLOBAL_CURVE_27_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_27, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE14          0x0358
#define DPU_GCE_GLOBAL_CURVE14_ARRAY_GLOBAL_CURVE_28_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE14_ARRAY_GLOBAL_CURVE_28_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_28, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE14_ARRAY_GLOBAL_CURVE_29_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE14_ARRAY_GLOBAL_CURVE_29_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_29, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE15          0x035c
#define DPU_GCE_GLOBAL_CURVE15_ARRAY_GLOBAL_CURVE_30_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE15_ARRAY_GLOBAL_CURVE_30_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_30, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE15_ARRAY_GLOBAL_CURVE_31_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE15_ARRAY_GLOBAL_CURVE_31_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_31, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE16          0x0360
#define DPU_GCE_GLOBAL_CURVE16_ARRAY_GLOBAL_CURVE_32_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE16_ARRAY_GLOBAL_CURVE_32_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_32, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE16_ARRAY_GLOBAL_CURVE_33_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE16_ARRAY_GLOBAL_CURVE_33_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_33, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE17          0x0364
#define DPU_GCE_GLOBAL_CURVE17_ARRAY_GLOBAL_CURVE_34_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE17_ARRAY_GLOBAL_CURVE_34_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_34, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE17_ARRAY_GLOBAL_CURVE_35_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE17_ARRAY_GLOBAL_CURVE_35_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_35, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE18          0x0368
#define DPU_GCE_GLOBAL_CURVE18_ARRAY_GLOBAL_CURVE_36_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE18_ARRAY_GLOBAL_CURVE_36_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_36, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE18_ARRAY_GLOBAL_CURVE_37_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE18_ARRAY_GLOBAL_CURVE_37_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_37, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE19          0x036c
#define DPU_GCE_GLOBAL_CURVE19_ARRAY_GLOBAL_CURVE_38_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE19_ARRAY_GLOBAL_CURVE_38_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_38, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE19_ARRAY_GLOBAL_CURVE_39_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE19_ARRAY_GLOBAL_CURVE_39_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_39, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE20          0x0370
#define DPU_GCE_GLOBAL_CURVE20_ARRAY_GLOBAL_CURVE_40_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE20_ARRAY_GLOBAL_CURVE_40_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_40, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE20_ARRAY_GLOBAL_CURVE_41_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE20_ARRAY_GLOBAL_CURVE_41_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_41, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE21          0x0374
#define DPU_GCE_GLOBAL_CURVE21_ARRAY_GLOBAL_CURVE_42_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE21_ARRAY_GLOBAL_CURVE_42_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_42, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE21_ARRAY_GLOBAL_CURVE_43_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE21_ARRAY_GLOBAL_CURVE_43_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_43, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE22          0x0378
#define DPU_GCE_GLOBAL_CURVE22_ARRAY_GLOBAL_CURVE_44_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE22_ARRAY_GLOBAL_CURVE_44_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_44, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE22_ARRAY_GLOBAL_CURVE_45_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE22_ARRAY_GLOBAL_CURVE_45_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_45, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE23          0x037c
#define DPU_GCE_GLOBAL_CURVE23_ARRAY_GLOBAL_CURVE_46_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE23_ARRAY_GLOBAL_CURVE_46_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_46, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE23_ARRAY_GLOBAL_CURVE_47_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE23_ARRAY_GLOBAL_CURVE_47_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_47, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE24          0x0380
#define DPU_GCE_GLOBAL_CURVE24_ARRAY_GLOBAL_CURVE_48_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE24_ARRAY_GLOBAL_CURVE_48_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_48, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE24_ARRAY_GLOBAL_CURVE_49_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE24_ARRAY_GLOBAL_CURVE_49_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_49, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE25          0x0384
#define DPU_GCE_GLOBAL_CURVE25_ARRAY_GLOBAL_CURVE_50_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE25_ARRAY_GLOBAL_CURVE_50_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_50, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE25_ARRAY_GLOBAL_CURVE_51_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE25_ARRAY_GLOBAL_CURVE_51_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_51, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE26          0x0388
#define DPU_GCE_GLOBAL_CURVE26_ARRAY_GLOBAL_CURVE_52_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE26_ARRAY_GLOBAL_CURVE_52_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_52, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE26_ARRAY_GLOBAL_CURVE_53_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE26_ARRAY_GLOBAL_CURVE_53_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_53, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE27          0x038c
#define DPU_GCE_GLOBAL_CURVE27_ARRAY_GLOBAL_CURVE_54_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE27_ARRAY_GLOBAL_CURVE_54_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_54, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE27_ARRAY_GLOBAL_CURVE_55_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE27_ARRAY_GLOBAL_CURVE_55_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_55, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE28          0x0390
#define DPU_GCE_GLOBAL_CURVE28_ARRAY_GLOBAL_CURVE_56_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE28_ARRAY_GLOBAL_CURVE_56_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_56, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE28_ARRAY_GLOBAL_CURVE_57_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE28_ARRAY_GLOBAL_CURVE_57_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_57, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE29          0x0394
#define DPU_GCE_GLOBAL_CURVE29_ARRAY_GLOBAL_CURVE_58_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE29_ARRAY_GLOBAL_CURVE_58_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_58, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE29_ARRAY_GLOBAL_CURVE_59_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE29_ARRAY_GLOBAL_CURVE_59_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_59, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE30          0x0398
#define DPU_GCE_GLOBAL_CURVE30_ARRAY_GLOBAL_CURVE_60_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE30_ARRAY_GLOBAL_CURVE_60_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_60, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE30_ARRAY_GLOBAL_CURVE_61_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE30_ARRAY_GLOBAL_CURVE_61_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_61, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE31          0x039c
#define DPU_GCE_GLOBAL_CURVE31_ARRAY_GLOBAL_CURVE_62_SHIFT 0
#define DPU_GCE_GLOBAL_CURVE31_ARRAY_GLOBAL_CURVE_62_MASK  0x000003ff /* ARRAY_GLOBAL_CURVE_62, RW, 10 bit */
#define DPU_GCE_GLOBAL_CURVE31_ARRAY_GLOBAL_CURVE_63_SHIFT 16
#define DPU_GCE_GLOBAL_CURVE31_ARRAY_GLOBAL_CURVE_63_MASK  0x03ff0000 /* ARRAY_GLOBAL_CURVE_63, RW, 10 bit */


/* part 'GLOBAL_HIST' declare --> */
#define GLOBAL_HIST_BASE_0    0x120
#define GLOBAL_HIST_BASE_1    0x124
#define GLOBAL_HIST_BASE_2    0x128
#define GLOBAL_HIST_BASE_3    0x12c
#define GLOBAL_HIST_BASE_4    0x130
#define GLOBAL_HIST_BASE_5    0x134
#define GLOBAL_HIST_BASE_6    0x138
#define GLOBAL_HIST_BASE_7    0x13c
#define GLOBAL_HIST_BASE_8    0x140
#define GLOBAL_HIST_BASE_9    0x144
#define GLOBAL_HIST_BASE_10   0x148
#define GLOBAL_HIST_BASE_11   0x14c
#define GLOBAL_HIST_BASE_12   0x150
#define GLOBAL_HIST_BASE_13   0x154
#define GLOBAL_HIST_BASE_14   0x158
#define GLOBAL_HIST_BASE_15   0x15c
#define GLOBAL_HIST_BASE_16   0x160
#define GLOBAL_HIST_BASE_17   0x164
#define GLOBAL_HIST_BASE_18   0x168
#define GLOBAL_HIST_BASE_19   0x16c
#define GLOBAL_HIST_BASE_20   0x170
#define GLOBAL_HIST_BASE_21   0x174
#define GLOBAL_HIST_BASE_22   0x178
#define GLOBAL_HIST_BASE_23   0x17c
#define GLOBAL_HIST_BASE_24   0x180
#define GLOBAL_HIST_BASE_25   0x184
#define GLOBAL_HIST_BASE_26   0x188
#define GLOBAL_HIST_BASE_27   0x18c
#define GLOBAL_HIST_BASE_28   0x190
#define GLOBAL_HIST_BASE_29   0x194
#define GLOBAL_HIST_BASE_30   0x198
#define GLOBAL_HIST_BASE_31   0x19c
#define GLOBAL_HIST_BASE_32   0x1a0
#define GLOBAL_HIST_BASE_33   0x1a4
#define GLOBAL_HIST_BASE_34   0x1a8
#define GLOBAL_HIST_BASE_35   0x1ac
#define GLOBAL_HIST_BASE_36   0x1b0
#define GLOBAL_HIST_BASE_37   0x1b4
#define GLOBAL_HIST_BASE_38   0x1b8
#define GLOBAL_HIST_BASE_39   0x1bc
#define GLOBAL_HIST_BASE_40   0x1c0
#define GLOBAL_HIST_BASE_41   0x1c4
#define GLOBAL_HIST_BASE_42   0x1c8
#define GLOBAL_HIST_BASE_43   0x1cc
#define GLOBAL_HIST_BASE_44   0x1d0
#define GLOBAL_HIST_BASE_45   0x1d4
#define GLOBAL_HIST_BASE_46   0x1d8
#define GLOBAL_HIST_BASE_47   0x1dc
#define GLOBAL_HIST_BASE_48   0x1e0
#define GLOBAL_HIST_BASE_49   0x1e4
#define GLOBAL_HIST_BASE_50   0x1e8
#define GLOBAL_HIST_BASE_51   0x1ec
#define GLOBAL_HIST_BASE_52   0x1f0
#define GLOBAL_HIST_BASE_53   0x1f4
#define GLOBAL_HIST_BASE_54   0x1f8
#define GLOBAL_HIST_BASE_55   0x1fc
#define GLOBAL_HIST_BASE_56   0x200
#define GLOBAL_HIST_BASE_57   0x204
#define GLOBAL_HIST_BASE_58   0x208
#define GLOBAL_HIST_BASE_59   0x20c
#define GLOBAL_HIST_BASE_60   0x210
#define GLOBAL_HIST_BASE_61   0x214
#define GLOBAL_HIST_BASE_62   0x218
#define GLOBAL_HIST_BASE_63   0x21c
#define GLOBAL_HIST_BASE_64   0x220
#define GLOBAL_HIST_BASE_65   0x224
#define GLOBAL_HIST_BASE_66   0x228
#define GLOBAL_HIST_BASE_67   0x22c
#define GLOBAL_HIST_BASE_68   0x230
#define GLOBAL_HIST_BASE_69   0x234
#define GLOBAL_HIST_BASE_70   0x238
#define GLOBAL_HIST_BASE_71   0x23c
#define GLOBAL_HIST_BASE_72   0x240
#define GLOBAL_HIST_BASE_73   0x244
#define GLOBAL_HIST_BASE_74   0x248
#define GLOBAL_HIST_BASE_75   0x24c
#define GLOBAL_HIST_BASE_76   0x250
#define GLOBAL_HIST_BASE_77   0x254
#define GLOBAL_HIST_BASE_78   0x258
#define GLOBAL_HIST_BASE_79   0x25c
#define GLOBAL_HIST_BASE_80   0x260
#define GLOBAL_HIST_BASE_81   0x264
#define GLOBAL_HIST_BASE_82   0x268
#define GLOBAL_HIST_BASE_83   0x26c
#define GLOBAL_HIST_BASE_84   0x270
#define GLOBAL_HIST_BASE_85   0x274
#define GLOBAL_HIST_BASE_86   0x278
#define GLOBAL_HIST_BASE_87   0x27c
#define GLOBAL_HIST_BASE_88   0x280
#define GLOBAL_HIST_BASE_89   0x284
#define GLOBAL_HIST_BASE_90   0x288
#define GLOBAL_HIST_BASE_91   0x28c
#define GLOBAL_HIST_BASE_92   0x290
#define GLOBAL_HIST_BASE_93   0x294
#define GLOBAL_HIST_BASE_94   0x298
#define GLOBAL_HIST_BASE_95   0x29c
#define GLOBAL_HIST_BASE_96   0x2a0
#define GLOBAL_HIST_BASE_97   0x2a4
#define GLOBAL_HIST_BASE_98   0x2a8
#define GLOBAL_HIST_BASE_99   0x2ac
#define GLOBAL_HIST_BASE_100  0x2b0
#define GLOBAL_HIST_BASE_101  0x2b4
#define GLOBAL_HIST_BASE_102  0x2b8
#define GLOBAL_HIST_BASE_103  0x2bc
#define GLOBAL_HIST_BASE_104  0x2c0
#define GLOBAL_HIST_BASE_105  0x2c4
#define GLOBAL_HIST_BASE_106  0x2c8
#define GLOBAL_HIST_BASE_107  0x2cc
#define GLOBAL_HIST_BASE_108  0x2d0
#define GLOBAL_HIST_BASE_109  0x2d4
#define GLOBAL_HIST_BASE_110  0x2d8
#define GLOBAL_HIST_BASE_111  0x2dc
#define GLOBAL_HIST_BASE_112  0x2e0
#define GLOBAL_HIST_BASE_113  0x2e4
#define GLOBAL_HIST_BASE_114  0x2e8
#define GLOBAL_HIST_BASE_115  0x2ec
#define GLOBAL_HIST_BASE_116  0x2f0
#define GLOBAL_HIST_BASE_117  0x2f4
#define GLOBAL_HIST_BASE_118  0x2f8
#define GLOBAL_HIST_BASE_119  0x2fc
#define GLOBAL_HIST_BASE_120  0x300
#define GLOBAL_HIST_BASE_121  0x304
#define GLOBAL_HIST_BASE_122  0x308
#define GLOBAL_HIST_BASE_123  0x30c
#define GLOBAL_HIST_BASE_124  0x310
#define GLOBAL_HIST_BASE_125  0x314
#define GLOBAL_HIST_BASE_126  0x318
#define GLOBAL_HIST_BASE_127  0x31c
/* part 'GLOBAL_HIST' defines */
#define DPU_GCE_GLOBAL_HIST_48(base)         base + 0x00
#define DPU_GCE_GLOBAL_HIST_48_ARRAY_GLOBAL_HIST_48_SHIFT 0
#define DPU_GCE_GLOBAL_HIST_48_ARRAY_GLOBAL_HIST_48_MASK  0x003fffff /* ARRAY_GLOBAL_HIST_48, RO, 22 bit */
/* <--- part 'GLOBAL_HIST' declare */

/* part 'RGB2Y_COEFF' declare --> */
#define RGB2Y_COEFF_BASE_0  0xe0
#define RGB2Y_COEFF_BASE_1  0xe4
#define RGB2Y_COEFF_BASE_2  0xe8
#define RGB2Y_COEFF_BASE_3  0xec
/* part 'RGB2Y_COEFF' defines */
#define DPU_GCE_RGB2Y_COEFF_0(base)         base + 0x00
#define DPU_GCE_RGB2Y_COEFF_0_ARRAY_RGB2Y_0_SHIFT 0
#define DPU_GCE_RGB2Y_COEFF_0_ARRAY_RGB2Y_0_MASK  0x00001fff /* ARRAY_RGB2Y_0, RW, 13 bit */
/* <--- part 'RGB2Y_COEFF' declare */

/* part 'SUBROI_H' declare --> */
#define SUBROI_H_BASE_0  0x88
#define SUBROI_H_BASE_1  0x8c
#define SUBROI_H_BASE_2  0x90
#define SUBROI_H_BASE_3  0x94
/* part 'SUBROI_H' defines */
#define DPU_GCE_SUBROI_H_0(base)         base + 0x00
#define DPU_GCE_SUBROI_H_0_ARRAY_SUBROI_H_0_SHIFT 0
#define DPU_GCE_SUBROI_H_0_ARRAY_SUBROI_H_0_MASK  0x00001fff /* ARRAY_SUBROI_H_0, RW, 13 bit */
/* <--- part 'SUBROI_H' declare */

/* part 'SUBROI_Y' declare --> */
#define SUBROI_Y_BASE_0  0x68
#define SUBROI_Y_BASE_1  0x6c
#define SUBROI_Y_BASE_2  0x70
#define SUBROI_Y_BASE_3  0x74
/* part 'SUBROI_Y' defines */
#define DPU_GCE_SUBROI_Y_0(base)         base + 0x00
#define DPU_GCE_SUBROI_Y_0_ARRAY_SUBROI_Y_0_SHIFT 0
#define DPU_GCE_SUBROI_Y_0_ARRAY_SUBROI_Y_0_MASK  0x00000fff /* ARRAY_SUBROI_Y_0, RW, 12 bit */
/* <--- part 'SUBROI_Y' declare */

/* part 'SUBROI_X' declare --> */
#define SUBROI_X_BASE_0  0x58
#define SUBROI_X_BASE_1  0x5c
#define SUBROI_X_BASE_2  0x60
#define SUBROI_X_BASE_3  0x64
/* part 'SUBROI_X' defines */
#define DPU_GCE_SUBROI_X_0(base)         base + 0x00
#define DPU_GCE_SUBROI_X_0_ARRAY_SUBROI_X_0_SHIFT 0
#define DPU_GCE_SUBROI_X_0_ARRAY_SUBROI_X_0_MASK  0x00001fff /* ARRAY_SUBROI_X_0, RW, 13 bit */
/* <--- part 'SUBROI_X' declare */

/* part 'SUBROI_W' declare --> */
#define SUBROI_W_BASE_0  0x78
#define SUBROI_W_BASE_1  0x7c
#define SUBROI_W_BASE_2  0x80
#define SUBROI_W_BASE_3  0x84
/* part 'SUBROI_W' defines */
#define DPU_GCE_SUBROI_W_0(base)         base + 0x00
#define DPU_GCE_SUBROI_W_0_ARRAY_SUBROI_W_0_SHIFT 0
#define DPU_GCE_SUBROI_W_0_ARRAY_SUBROI_W_0_MASK  0x00001fff /* ARRAY_SUBROI_W_0, RW, 13 bit */
/* <--- part 'SUBROI_W' declare */


/**
  * @union       dpu_gce_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_gce_reg_default_ns_t;
/**
  * @union       dpu_gce_reload_en_ns_t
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
} dpu_gce_reload_en_ns_t;
/**
  * @union       dpu_gce_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_gce_force_pulse_t;
/**
  * @union       dpu_gce_enable_ctrl_t
  * @address     0x0040
  * @brief       gce enable control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, 模块enable信号\n1’b0: bypass\n1’b1：enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_gce_enable_ctrl_t;
/**
  * @union       dpu_gce_first_frame_ctrl_t
  * @address     0x0044
  * @brief       gce first frame control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int first_frame_en :  1; /* RW, reset: 0x1, 第一帧标志\n1’b0: 非第一帧\n1’b1：第一帧\n约束：\nreset/帧中clr(一帧没有处理完clr)，下次enable后的第一帧该寄存器必须配成1 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_gce_first_frame_ctrl_t;
/**
  * @union       dpu_gce_power_on_ctrl_t
  * @address     0x0048
  * @brief       上电恢复寄存器标志, \n只在帧间下电模式中使用，用来恢复下电前的\n跨帧寄存器值。高电平有效。
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int power_on_recovery :  1; /* RW, reset: 0x0, 上电复位寄存器恢复信号\n1'b1: 将寄存器(BLK_INVALID/SKIP_FRAME_CNT/CUR_ALPHA)的值reload到硬件内部\n1‘b0：不reload寄存器\n约束：\n下一帧不下电该寄存器不能配成1 */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_gce_power_on_ctrl_t;
/**
  * @union       dpu_gce_roi_coor_t
  * @address     0x0050
  * @brief       指定gce roi区域起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_x      : 13; /* RW, reset: 0x0000, ROI区域起始点x坐标\n有效范围[0,5758]\n约束：\n2对齐 */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int roi_y      : 12; /* RW, reset: 0x000, ROI区域起始点y坐标\n有效范围[0,4094]\n约束：\n2对齐 */
        unsigned int reserved_1 :  4; /* NA, reserved */
    } reg;
} dpu_gce_roi_coor_t;
/**
  * @union       dpu_gce_roi_size_t
  * @address     0x0054
  * @brief       指定gce roi区域size
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int roi_w      : 13; /* RW, reset: 0x0a00, ROI区域宽度\n有效范围[0,5760]\n约束：\n2对齐 */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int roi_h      : 13; /* RW, reset: 0x05a0, ROI区域高度\n有效范围[0,4096]\n约束：\n2对齐 */
        unsigned int reserved_1 :  3; /* NA, reserved */
    } reg;
} dpu_gce_roi_size_t;
/**
  * @union       dpu_gce_hist_mode_sel_t
  * @address     0x00a0
  * @brief       直方图统计模式选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_mode  :  1; /* RW, reset: 0x0, 水平方向Hist统计模式\n1'b0：隔点采样\n1'b1：均值采样\n注：垂直方向都为隔点采样 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_gce_hist_mode_sel_t;
/**
  * @union       dpu_gce_tm_mode_sel_t
  * @address     0x00b0
  * @brief       ToneMapping alpha值模式选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tm_mode    :  1; /* RW, reset: 0x1, 初始帧时域平滑模式\n1'b0：手动模式\n1'b1：自动模式 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_gce_tm_mode_sel_t;
/**
  * @union       dpu_gce_tm_alpha_ctrl_t
  * @address     0x00b4
  * @brief       ToneMapping alpha值在自动模式下跳帧控制和最终alpha值设置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dst_alpha   :  8; /* RW, reset: 0xff, 初始帧时域平滑系数 */
        unsigned int alpha_step  :  8; /* RW, reset: 0x20, 初始帧时域平滑步进控制系数，\n当TM_MODE=1时有效 */
        unsigned int skip_frames :  8; /* RW, reset: 0x02, 初始帧时域平滑跳帧控制系数，\n当TM_MODE=1时有效 */
        unsigned int reserved_0  :  8; /* NA, reserved */
    } reg;
} dpu_gce_tm_alpha_ctrl_t;
/**
  * @union       dpu_gce_hist_read_done_t
  * @address     0x00c0
  * @brief       软硬件global hist读交互控制寄存器，\n当软件读完所有hist后配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_read_done :  1; /* HSRW, reset: 0x0, global hist data 读done，为1有效(软件置1，硬件清0)\n约束：\n该信号从使用上分为两种：正常read done和dummy read done\n正常read done：在每次软件读完hist 后置1\ndummy read done：在配置为第一帧(IS_FIRST_FRAME==1)的那一帧帧前或帧中置1；在帧间下电的场景中，在模块上电后的那一帧帧前或帧中置1 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_gce_hist_read_done_t;
/**
  * @union       dpu_gce_curve_write_done_t
  * @address     0x00c4
  * @brief       软硬件global curve写交互控制寄存器，\n当软件配置完所有curve后配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int curve_write_done :  1; /* HSRW, reset: 0x0, global curve data 写done，为1有效(软件置1，硬件清0)\n约束：\n在每次配完curve后都需要配done */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_gce_curve_write_done_t;
/**
  * @union       dpu_gce_debug_ctrl_t
  * @address     0x00d0
  * @brief       算法功能debug寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int debug_en   :  1; /* RW, reset: 0x0, debug enable \n1'b1: 打开debug，软件可以读local curve和vbus输出y值\n1'b0: 关闭debug功能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_gce_debug_ctrl_t;
/**
  * @union       dpu_gce_y_mix_ratio_t
  * @address     0x00f0
  * @brief       亮度融合权重系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int y_mix_ratio :  9; /* RW, reset: 0x100, 亮度融合权重系数 */
        unsigned int reserved_0  : 23; /* NA, reserved */
    } reg;
} dpu_gce_y_mix_ratio_t;
/**
  * @union       dpu_gce_cur_alpha_t
  * @address     0x0110
  * @brief       dimming 效果下电恢复寄存器\n该寄存器帧中不能配置,必须在帧间改配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cur_alpha      :  8; /* HSRW, reset: 0xff, 当前帧累计alpha值，只在帧间下电场景时使用 */
        unsigned int reserved_0     :  8; /* NA, Reserved */
        unsigned int skip_frame_cnt :  8; /* HSRW, reset: 0x00, skip frame计数器，只在帧间下电场景时使用 */
        unsigned int reserved_1     :  8; /* NA, reserved */
    } reg;
} dpu_gce_cur_alpha_t;
/**
  * @union       dpu_gce_global_curve0_t
  * @address     0x0320
  * @brief       软算法产生的global curve，回配给硬件，一共64个bin
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_0 : 10; /* RW, reset: 0x010, global hist bin 0 */
        unsigned int reserved_0           :  6; /* NA, Reserved */
        unsigned int array_global_curve_1 : 10; /* RW, reset: 0x020, global hist bin 1 */
        unsigned int reserved_1           :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve0_t;
/**
  * @union       dpu_gce_global_curve1_t
  * @address     0x0324
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_2 : 10; /* RW, reset: 0x030, global hist bin 2 */
        unsigned int reserved_0           :  6; /* NA, Reserved */
        unsigned int array_global_curve_3 : 10; /* RW, reset: 0x040, global hist bin 3 */
        unsigned int reserved_1           :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve1_t;
/**
  * @union       dpu_gce_global_curve2_t
  * @address     0x0328
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_4 : 10; /* RW, reset: 0x050, global hist bin 4 */
        unsigned int reserved_0           :  6; /* NA, Reserved */
        unsigned int array_global_curve_5 : 10; /* RW, reset: 0x060, global hist bin 5 */
        unsigned int reserved_1           :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve2_t;
/**
  * @union       dpu_gce_global_curve3_t
  * @address     0x032c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_6 : 10; /* RW, reset: 0x070, global hist bin 6 */
        unsigned int reserved_0           :  6; /* NA, Reserved */
        unsigned int array_global_curve_7 : 10; /* RW, reset: 0x080, global hist bin 7 */
        unsigned int reserved_1           :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve3_t;
/**
  * @union       dpu_gce_global_curve4_t
  * @address     0x0330
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_8 : 10; /* RW, reset: 0x090, global hist bin 8 */
        unsigned int reserved_0           :  6; /* NA, Reserved */
        unsigned int array_global_curve_9 : 10; /* RW, reset: 0x0a0, global hist bin 9 */
        unsigned int reserved_1           :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve4_t;
/**
  * @union       dpu_gce_global_curve5_t
  * @address     0x0334
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_10 : 10; /* RW, reset: 0x0b0, global hist bin 10 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_11 : 10; /* RW, reset: 0x0c0, global hist bin 11 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve5_t;
/**
  * @union       dpu_gce_global_curve6_t
  * @address     0x0338
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_12 : 10; /* RW, reset: 0x0d0, global hist bin 12 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_13 : 10; /* RW, reset: 0x0e0, global hist bin 13 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve6_t;
/**
  * @union       dpu_gce_global_curve7_t
  * @address     0x033c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_14 : 10; /* RW, reset: 0x0f0, global hist bin 14 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_15 : 10; /* RW, reset: 0x100, global hist bin 15 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve7_t;
/**
  * @union       dpu_gce_global_curve8_t
  * @address     0x0340
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_16 : 10; /* RW, reset: 0x110, global hist bin 16 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_17 : 10; /* RW, reset: 0x120, global hist bin 17 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve8_t;
/**
  * @union       dpu_gce_global_curve9_t
  * @address     0x0344
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_18 : 10; /* RW, reset: 0x130, global hist bin 18 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_19 : 10; /* RW, reset: 0x140, global hist bin 19 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve9_t;
/**
  * @union       dpu_gce_global_curve10_t
  * @address     0x0348
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_20 : 10; /* RW, reset: 0x150, global hist bin 20 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_21 : 10; /* RW, reset: 0x160, global hist bin 21 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve10_t;
/**
  * @union       dpu_gce_global_curve11_t
  * @address     0x034c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_22 : 10; /* RW, reset: 0x170, global hist bin 22 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_23 : 10; /* RW, reset: 0x180, global hist bin 23 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve11_t;
/**
  * @union       dpu_gce_global_curve12_t
  * @address     0x0350
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_24 : 10; /* RW, reset: 0x190, global hist bin 24 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_25 : 10; /* RW, reset: 0x1a0, global hist bin 25 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve12_t;
/**
  * @union       dpu_gce_global_curve13_t
  * @address     0x0354
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_26 : 10; /* RW, reset: 0x1b0, global hist bin 26 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_27 : 10; /* RW, reset: 0x1c0, global hist bin 27 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve13_t;
/**
  * @union       dpu_gce_global_curve14_t
  * @address     0x0358
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_28 : 10; /* RW, reset: 0x1d0, global hist bin 28 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_29 : 10; /* RW, reset: 0x1e0, global hist bin 29 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve14_t;
/**
  * @union       dpu_gce_global_curve15_t
  * @address     0x035c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_30 : 10; /* RW, reset: 0x1f0, global hist bin 30 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_31 : 10; /* RW, reset: 0x200, global hist bin 31 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve15_t;
/**
  * @union       dpu_gce_global_curve16_t
  * @address     0x0360
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_32 : 10; /* RW, reset: 0x210, global hist bin 32 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_33 : 10; /* RW, reset: 0x220, global hist bin 33 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve16_t;
/**
  * @union       dpu_gce_global_curve17_t
  * @address     0x0364
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_34 : 10; /* RW, reset: 0x230, global hist bin 34 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_35 : 10; /* RW, reset: 0x240, global hist bin 35 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve17_t;
/**
  * @union       dpu_gce_global_curve18_t
  * @address     0x0368
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_36 : 10; /* RW, reset: 0x250, global hist bin 36 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_37 : 10; /* RW, reset: 0x260, global hist bin 37 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve18_t;
/**
  * @union       dpu_gce_global_curve19_t
  * @address     0x036c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_38 : 10; /* RW, reset: 0x270, global hist bin 38 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_39 : 10; /* RW, reset: 0x280, global hist bin 39 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve19_t;
/**
  * @union       dpu_gce_global_curve20_t
  * @address     0x0370
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_40 : 10; /* RW, reset: 0x290, global hist bin 40 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_41 : 10; /* RW, reset: 0x2a0, global hist bin 41 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve20_t;
/**
  * @union       dpu_gce_global_curve21_t
  * @address     0x0374
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_42 : 10; /* RW, reset: 0x2b0, global hist bin 42 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_43 : 10; /* RW, reset: 0x2c0, global hist bin 43 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve21_t;
/**
  * @union       dpu_gce_global_curve22_t
  * @address     0x0378
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_44 : 10; /* RW, reset: 0x2d0, global hist bin 44 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_45 : 10; /* RW, reset: 0x2e0, global hist bin 45 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve22_t;
/**
  * @union       dpu_gce_global_curve23_t
  * @address     0x037c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_46 : 10; /* RW, reset: 0x2f0, global hist bin 46 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_47 : 10; /* RW, reset: 0x300, global hist bin 47 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve23_t;
/**
  * @union       dpu_gce_global_curve24_t
  * @address     0x0380
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_48 : 10; /* RW, reset: 0x310, global hist bin 48 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_49 : 10; /* RW, reset: 0x320, global hist bin 49 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve24_t;
/**
  * @union       dpu_gce_global_curve25_t
  * @address     0x0384
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_50 : 10; /* RW, reset: 0x330, global hist bin 50 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_51 : 10; /* RW, reset: 0x340, global hist bin 51 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve25_t;
/**
  * @union       dpu_gce_global_curve26_t
  * @address     0x0388
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_52 : 10; /* RW, reset: 0x350, global hist bin 52 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_53 : 10; /* RW, reset: 0x360, global hist bin 53 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve26_t;
/**
  * @union       dpu_gce_global_curve27_t
  * @address     0x038c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_54 : 10; /* RW, reset: 0x370, global hist bin 54 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_55 : 10; /* RW, reset: 0x380, global hist bin 55 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve27_t;
/**
  * @union       dpu_gce_global_curve28_t
  * @address     0x0390
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_56 : 10; /* RW, reset: 0x390, global hist bin 56 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_57 : 10; /* RW, reset: 0x3a0, global hist bin 57 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve28_t;
/**
  * @union       dpu_gce_global_curve29_t
  * @address     0x0394
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_58 : 10; /* RW, reset: 0x3b0, global hist bin 58 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_59 : 10; /* RW, reset: 0x3c0, global hist bin 59 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve29_t;
/**
  * @union       dpu_gce_global_curve30_t
  * @address     0x0398
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_60 : 10; /* RW, reset: 0x3d0, global hist bin 60 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_61 : 10; /* RW, reset: 0x3e0, global hist bin 61 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve30_t;
/**
  * @union       dpu_gce_global_curve31_t
  * @address     0x039c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_curve_62 : 10; /* RW, reset: 0x3ff, global hist bin 62 */
        unsigned int reserved_0            :  6; /* NA, Reserved */
        unsigned int array_global_curve_63 : 10; /* RW, reset: 0x3f0, global hist bin 63 */
        unsigned int reserved_1            :  6; /* NA, reserved */
    } reg;
} dpu_gce_global_curve31_t;

/*part 'GLOBAL_HIST' start --> */
/**
  * @union       dpu_gce_global_hist_0_t
  * @address     0x0120
  * @brief       硬件产生的global hist table，一共128个bin
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_global_hist_0 : 22; /* RO, reset: 0x000000,  */
        unsigned int reserved_0          : 10; /* NA, reserved */
    } reg;
} dpu_gce_global_hist_0_t;
/*<-- part 'GLOBAL_HIST' end*/

/*part 'RGB2Y_COEFF' start --> */
/**
  * @union       dpu_gce_rgb2y_coeff_0_t
  * @address     0x00e0
  * @brief       RGB2Y映射矩阵系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_rgb2y_0 : 13; /* RW, reset: 0x0418, RGB2Y映射矩阵系数 */
        unsigned int reserved_0    : 19; /* NA, reserved */
    } reg;
} dpu_gce_rgb2y_coeff_0_t;
/*<-- part 'RGB2Y_COEFF' end*/

/*part 'SUBROI_H' start --> */
/**
  * @union       dpu_gce_subroi_h_0_t
  * @address     0x0088
  * @brief       指定4个subroi区域高度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_subroi_h_0 : 13; /* RW, reset: 0x0000, sub_ROI区域高度\n有效范围[0, 4096]\n约束：\n(subroi在roi区域内)\nARRAY_SUBROI_Y+ARRAY_SUBROI_H≤ROI_Y+ROI_H */
        unsigned int reserved_0       : 19; /* NA, reserved */
    } reg;
} dpu_gce_subroi_h_0_t;
/*<-- part 'SUBROI_H' end*/

/*part 'SUBROI_Y' start --> */
/**
  * @union       dpu_gce_subroi_y_0_t
  * @address     0x0068
  * @brief       指定4个subroi区域y方向起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_subroi_y_0 : 12; /* RW, reset: 0x000, sub_ROI区域起始点y坐标\n有效范围[0, 4095]\nsub_ROI区域起始点y坐标\n有效范围[0, 4095]\n约束：\n(subroi在roi区域内)\nROI_Y≤ARRAY_SUBROI_Y<ROI_Y+ROI_H */
        unsigned int reserved_0       : 20; /* NA, reserved */
    } reg;
} dpu_gce_subroi_y_0_t;
/*<-- part 'SUBROI_Y' end*/

/*part 'SUBROI_X' start --> */
/**
  * @union       dpu_gce_subroi_x_0_t
  * @address     0x0058
  * @brief       指定4个subroi区域x方向起始坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_subroi_x_0 : 13; /* RW, reset: 0x0000, sub_ROI区域起始点x坐标\n有效范围[0, 5759]\n约束：\n(subroi在roi区域内)\nROI_X≤ARRAY_SUBROI_X<ROI_X+ROI_W */
        unsigned int reserved_0       : 19; /* NA, reserved */
    } reg;
} dpu_gce_subroi_x_0_t;
/*<-- part 'SUBROI_X' end*/

/*part 'SUBROI_W' start --> */
/**
  * @union       dpu_gce_subroi_w_0_t
  * @address     0x0078
  * @brief       指定4个subroi区域宽度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_subroi_w_0 : 13; /* RW, reset: 0x0000, sub_ROI区域宽度\n有效范围[0, 5760]\n约束：\n(subroi在roi区域内)\nARRAY_SUBROI_X+ARRAY_SUBROI_W≤ROI_X+ROI_W */
        unsigned int reserved_0       : 19; /* NA, reserved */
    } reg;
} dpu_gce_subroi_w_0_t;
/*<-- part 'SUBROI_W' end*/

#endif /* __DPU_GCE_REGIF_H__ */
