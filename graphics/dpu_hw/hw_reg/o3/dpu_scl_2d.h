/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_scl_2d
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 8KiB
 * GenerateDate : 2024-12-19 19:25:57
 * author/date  : 2024.8.27/liuhongyu3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_SCL_2D_REGIF_H__
#define __DPU_SCL_2D_REGIF_H__

#define DPU_SCL_2D_REG_DEFAULT_NS                    0x0000
#define DPU_SCL_2D_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_SCL_2D_REG_DEFAULT_SE                    0x0004
#define DPU_SCL_2D_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                 0 /* reg_default_se, W1P, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_NS                      0x000c
#define DPU_SCL_2D_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                  0
#define DPU_SCL_2D_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                   0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                  1
#define DPU_SCL_2D_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                   0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                   2
#define DPU_SCL_2D_RELOAD_EN_NS_SHADOW_READ_EN_MASK                    0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_SE                      0x0010
#define DPU_SCL_2D_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT               0
#define DPU_SCL_2D_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT               1
#define DPU_SCL_2D_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_SCL_2D_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                2
#define DPU_SCL_2D_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                 0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_SCL_2D_FORCE_PULSE                       0x0014
#define DPU_SCL_2D_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                0 /* force_update_pulse, W1P, 1 bit */
#define DPU_SCL_2D_FORCE_PULSE_SE                    0x0018
#define DPU_SCL_2D_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT          0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_SCL_2D_SECU_EN                           0x001c
#define DPU_SCL_2D_SECU_EN_SECU_EN_SHIFT                               0
#define DPU_SCL_2D_SECU_EN_SECU_EN_MASK                                0x00000001 /* secu_en, RW, 1 bit */
#define DPU_SCL_2D_SCL_2D_ENABLE                     0x0040
#define DPU_SCL_2D_SCL_2D_ENABLE_SCALER_2D_EN_SHIFT                    0
#define DPU_SCL_2D_SCL_2D_ENABLE_SCALER_2D_EN_MASK                     0x00000001 /* SCALER_2D_EN, RW, 1 bit */
#define DPU_SCL_2D_IN_IMAGE                          0x0050
#define DPU_SCL_2D_IN_IMAGE_IN_HEIGHT_SHIFT                            0
#define DPU_SCL_2D_IN_IMAGE_IN_HEIGHT_MASK                             0x00003fff /* IN_HEIGHT, RW, 14 bit */
#define DPU_SCL_2D_IN_IMAGE_IN_WIDTH_SHIFT                             14
#define DPU_SCL_2D_IN_IMAGE_IN_WIDTH_MASK                              0x07ffc000 /* IN_WIDTH, RW, 13 bit */
#define DPU_SCL_2D_OUT_IMAGE                         0x0054
#define DPU_SCL_2D_OUT_IMAGE_OUT_HEIGHT_SHIFT                          0
#define DPU_SCL_2D_OUT_IMAGE_OUT_HEIGHT_MASK                           0x00003fff /* OUT_HEIGHT, RW, 14 bit */
#define DPU_SCL_2D_OUT_IMAGE_OUT_WIDTH_SHIFT                           14
#define DPU_SCL_2D_OUT_IMAGE_OUT_WIDTH_MASK                            0x0fffc000 /* OUT_WIDTH, RW, 14 bit */
#define DPU_SCL_2D_INTERP_METHOD                     0x0058
#define DPU_SCL_2D_INTERP_METHOD_INTERP_METHOD_SHIFT                   0
#define DPU_SCL_2D_INTERP_METHOD_INTERP_METHOD_MASK                    0x00000001 /* INTERP_METHOD, RW, 1 bit */
#define DPU_SCL_2D_EDGE_STRERNGTH                    0x005c
#define DPU_SCL_2D_EDGE_STRERNGTH_EDGE_STRENGTH_SHIFT                  0
#define DPU_SCL_2D_EDGE_STRERNGTH_EDGE_STRENGTH_MASK                   0x000000ff /* EDGE_STRENGTH, RW, 8 bit */
#define DPU_SCL_2D_THRESHLOD_EDGE                    0x0060
#define DPU_SCL_2D_THRESHLOD_EDGE_THRESHLOD_EDGE_SHIFT                 0
#define DPU_SCL_2D_THRESHLOD_EDGE_THRESHLOD_EDGE_MASK                  0x0000007f /* THRESHLOD_EDGE, RW, 7 bit */
#define DPU_SCL_2D_STRIPE_INIT_PHASE                 0x0064
#define DPU_SCL_2D_STRIPE_INIT_PHASE_STRIPE_INIT_PHASE_SHIFT           0
#define DPU_SCL_2D_STRIPE_INIT_PHASE_STRIPE_INIT_PHASE_MASK            0x07ffffff /* STRIPE_INIT_PHASE, RW, 27 bit */
#define DPU_SCL_2D_STEP_PHASE                        0x0068
#define DPU_SCL_2D_STEP_PHASE_STEP_WID_SHIFT                           0
#define DPU_SCL_2D_STEP_PHASE_STEP_WID_MASK                            0x0000ffff /* STEP_WID, RW, 16 bit */
#define DPU_SCL_2D_STEP_PHASE_STEP_HEI_SHIFT                           16
#define DPU_SCL_2D_STEP_PHASE_STEP_HEI_MASK                            0xffff0000 /* STEP_HEI, RW, 16 bit */
#define DPU_SCL_2D_CALU_VALUE                        0x006c
#define DPU_SCL_2D_CALU_VALUE_VAL_CLIP1_SHIFT                          0
#define DPU_SCL_2D_CALU_VALUE_VAL_CLIP1_MASK                           0x0000000f /* VAL_CLIP1, RW, 4 bit */
#define DPU_SCL_2D_CALU_VALUE_VAL_CLIP0_SHIFT                          4
#define DPU_SCL_2D_CALU_VALUE_VAL_CLIP0_MASK                           0x000000f0 /* VAL_CLIP0, RW, 4 bit */
#define DPU_SCL_2D_CALU_VALUE_TYPE_SUM_TH_SHIFT                        8
#define DPU_SCL_2D_CALU_VALUE_TYPE_SUM_TH_MASK                         0x00003f00 /* TYPE_SUM_TH, RW, 6 bit */
#define DPU_SCL_2D_CALU_VALUE_FLAT_VALUE_SHIFT                         14
#define DPU_SCL_2D_CALU_VALUE_FLAT_VALUE_MASK                          0x000fc000 /* FLAT_VALUE, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT            0x007c
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT0_SHIFT 0
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT0_MASK  0x0000001f /* ARRAY_ANGLE_WEIGHT_LUT0, RW, 5 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT1_SHIFT 5
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT1_MASK  0x000003e0 /* ARRAY_ANGLE_WEIGHT_LUT1, RW, 5 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT2_SHIFT 10
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT2_MASK  0x00007c00 /* ARRAY_ANGLE_WEIGHT_LUT2, RW, 5 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT3_SHIFT 15
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT3_MASK  0x000f8000 /* ARRAY_ANGLE_WEIGHT_LUT3, RW, 5 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT4_SHIFT 20
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT_ARRAY_ANGLE_WEIGHT_LUT4_MASK  0x01f00000 /* ARRAY_ANGLE_WEIGHT_LUT4, RW, 5 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0           0x0080
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT0_SHIFT      0
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT0_MASK       0x0000003f /* ARRAY_CONFI_LUT0, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT1_SHIFT      6
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT1_MASK       0x00000fc0 /* ARRAY_CONFI_LUT1, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT2_SHIFT      12
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT2_MASK       0x0003f000 /* ARRAY_CONFI_LUT2, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT3_SHIFT      18
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT3_MASK       0x00fc0000 /* ARRAY_CONFI_LUT3, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT4_SHIFT      24
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT0_ARRAY_CONFI_LUT4_MASK       0x3f000000 /* ARRAY_CONFI_LUT4, RW, 6 bit */
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT1           0x0084
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT1_ARRAY_CONFI_LUT5_SHIFT      0
#define DPU_SCL_2D_ARRAY_ANGLE_WEIGHT_LUT1_ARRAY_CONFI_LUT5_MASK       0x0000003f /* ARRAY_CONFI_LUT5, RW, 6 bit */


/* part 'ARRAY_COEF_02' declare --> */
#define ARRAY_COEF_02_BASE_0   0x1e0
#define ARRAY_COEF_02_BASE_1   0x1e4
#define ARRAY_COEF_02_BASE_2   0x1e8
#define ARRAY_COEF_02_BASE_3   0x1ec
#define ARRAY_COEF_02_BASE_4   0x1f0
#define ARRAY_COEF_02_BASE_5   0x1f4
#define ARRAY_COEF_02_BASE_6   0x1f8
#define ARRAY_COEF_02_BASE_7   0x1fc
#define ARRAY_COEF_02_BASE_8   0x200
#define ARRAY_COEF_02_BASE_9   0x204
#define ARRAY_COEF_02_BASE_10  0x208
#define ARRAY_COEF_02_BASE_11  0x20c
#define ARRAY_COEF_02_BASE_12  0x210
#define ARRAY_COEF_02_BASE_13  0x214
#define ARRAY_COEF_02_BASE_14  0x218
#define ARRAY_COEF_02_BASE_15  0x21c
#define ARRAY_COEF_02_BASE_16  0x220
#define ARRAY_COEF_02_BASE_17  0x224
#define ARRAY_COEF_02_BASE_18  0x228
#define ARRAY_COEF_02_BASE_19  0x22c
#define ARRAY_COEF_02_BASE_20  0x230
#define ARRAY_COEF_02_BASE_21  0x234
#define ARRAY_COEF_02_BASE_22  0x238
#define ARRAY_COEF_02_BASE_23  0x23c
#define ARRAY_COEF_02_BASE_24  0x240
#define ARRAY_COEF_02_BASE_25  0x244
#define ARRAY_COEF_02_BASE_26  0x248
#define ARRAY_COEF_02_BASE_27  0x24c
#define ARRAY_COEF_02_BASE_28  0x250
#define ARRAY_COEF_02_BASE_29  0x254
#define ARRAY_COEF_02_BASE_30  0x258
#define ARRAY_COEF_02_BASE_31  0x25c
#define ARRAY_COEF_02_BASE_32  0x260
#define ARRAY_COEF_02_BASE_33  0x264
#define ARRAY_COEF_02_BASE_34  0x268
#define ARRAY_COEF_02_BASE_35  0x26c
#define ARRAY_COEF_02_BASE_36  0x270
#define ARRAY_COEF_02_BASE_37  0x274
#define ARRAY_COEF_02_BASE_38  0x278
#define ARRAY_COEF_02_BASE_39  0x27c
#define ARRAY_COEF_02_BASE_40  0x280
#define ARRAY_COEF_02_BASE_41  0x284
#define ARRAY_COEF_02_BASE_42  0x288
/* part 'ARRAY_COEF_02' defines */
#define DPU_SCL_2D_ARRAY_COEF_02_11(base)            base + 0x00
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_0_11_SHIFT 0
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_0_11_MASK  0x000003ff /* ARRAY_COEF_02_0_11, RW, 10 bit */
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_1_11_SHIFT 10
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_1_11_MASK  0x000ffc00 /* ARRAY_COEF_02_1_11, RW, 10 bit */
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_2_11_SHIFT 20
#define DPU_SCL_2D_ARRAY_COEF_02_11_ARRAY_COEF_02_2_11_MASK  0x3ff00000 /* ARRAY_COEF_02_2_11, RW, 10 bit */
/* <--- part 'ARRAY_COEF_02' declare */

/* part 'ARRAY_VAR_LUT' declare --> */
#define ARRAY_VAR_LUT_BASE_0  0x70
#define ARRAY_VAR_LUT_BASE_1  0x74
#define ARRAY_VAR_LUT_BASE_2  0x78
/* part 'ARRAY_VAR_LUT' defines */
#define DPU_SCL_2D_ARRAY_VAR_LUT_0(base)            base + 0x00
#define DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT0_0_SHIFT 0
#define DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT0_0_MASK  0x000007ff /* ARRAY_VAR_LUT0_0, RW, 11 bit */
#define DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT1_0_SHIFT 11
#define DPU_SCL_2D_ARRAY_VAR_LUT_0_ARRAY_VAR_LUT1_0_MASK  0x003ff800 /* ARRAY_VAR_LUT1_0, RW, 11 bit */
/* <--- part 'ARRAY_VAR_LUT' declare */

/* part 'ARRAY_COEF_01' declare --> */
#define ARRAY_COEF_01_BASE_0   0x134
#define ARRAY_COEF_01_BASE_1   0x138
#define ARRAY_COEF_01_BASE_2   0x13c
#define ARRAY_COEF_01_BASE_3   0x140
#define ARRAY_COEF_01_BASE_4   0x144
#define ARRAY_COEF_01_BASE_5   0x148
#define ARRAY_COEF_01_BASE_6   0x14c
#define ARRAY_COEF_01_BASE_7   0x150
#define ARRAY_COEF_01_BASE_8   0x154
#define ARRAY_COEF_01_BASE_9   0x158
#define ARRAY_COEF_01_BASE_10  0x15c
#define ARRAY_COEF_01_BASE_11  0x160
#define ARRAY_COEF_01_BASE_12  0x164
#define ARRAY_COEF_01_BASE_13  0x168
#define ARRAY_COEF_01_BASE_14  0x16c
#define ARRAY_COEF_01_BASE_15  0x170
#define ARRAY_COEF_01_BASE_16  0x174
#define ARRAY_COEF_01_BASE_17  0x178
#define ARRAY_COEF_01_BASE_18  0x17c
#define ARRAY_COEF_01_BASE_19  0x180
#define ARRAY_COEF_01_BASE_20  0x184
#define ARRAY_COEF_01_BASE_21  0x188
#define ARRAY_COEF_01_BASE_22  0x18c
#define ARRAY_COEF_01_BASE_23  0x190
#define ARRAY_COEF_01_BASE_24  0x194
#define ARRAY_COEF_01_BASE_25  0x198
#define ARRAY_COEF_01_BASE_26  0x19c
#define ARRAY_COEF_01_BASE_27  0x1a0
#define ARRAY_COEF_01_BASE_28  0x1a4
#define ARRAY_COEF_01_BASE_29  0x1a8
#define ARRAY_COEF_01_BASE_30  0x1ac
#define ARRAY_COEF_01_BASE_31  0x1b0
#define ARRAY_COEF_01_BASE_32  0x1b4
#define ARRAY_COEF_01_BASE_33  0x1b8
#define ARRAY_COEF_01_BASE_34  0x1bc
#define ARRAY_COEF_01_BASE_35  0x1c0
#define ARRAY_COEF_01_BASE_36  0x1c4
#define ARRAY_COEF_01_BASE_37  0x1c8
#define ARRAY_COEF_01_BASE_38  0x1cc
#define ARRAY_COEF_01_BASE_39  0x1d0
#define ARRAY_COEF_01_BASE_40  0x1d4
#define ARRAY_COEF_01_BASE_41  0x1d8
#define ARRAY_COEF_01_BASE_42  0x1dc
/* part 'ARRAY_COEF_01' defines */
#define DPU_SCL_2D_ARRAY_COEF_01_22(base)            base + 0x00
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_0_22_SHIFT 0
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_0_22_MASK  0x000003ff /* ARRAY_COEF_01_0_22, RW, 10 bit */
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_1_22_SHIFT 10
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_1_22_MASK  0x000ffc00 /* ARRAY_COEF_01_1_22, RW, 10 bit */
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_2_22_SHIFT 20
#define DPU_SCL_2D_ARRAY_COEF_01_22_ARRAY_COEF_01_2_22_MASK  0x3ff00000 /* ARRAY_COEF_01_2_22, RW, 10 bit */
/* <--- part 'ARRAY_COEF_01' declare */

/* part 'ARRAY_COEF_00' declare --> */
#define ARRAY_COEF_00_BASE_0   0x88
#define ARRAY_COEF_00_BASE_1   0x8c
#define ARRAY_COEF_00_BASE_2   0x90
#define ARRAY_COEF_00_BASE_3   0x94
#define ARRAY_COEF_00_BASE_4   0x98
#define ARRAY_COEF_00_BASE_5   0x9c
#define ARRAY_COEF_00_BASE_6   0xa0
#define ARRAY_COEF_00_BASE_7   0xa4
#define ARRAY_COEF_00_BASE_8   0xa8
#define ARRAY_COEF_00_BASE_9   0xac
#define ARRAY_COEF_00_BASE_10  0xb0
#define ARRAY_COEF_00_BASE_11  0xb4
#define ARRAY_COEF_00_BASE_12  0xb8
#define ARRAY_COEF_00_BASE_13  0xbc
#define ARRAY_COEF_00_BASE_14  0xc0
#define ARRAY_COEF_00_BASE_15  0xc4
#define ARRAY_COEF_00_BASE_16  0xc8
#define ARRAY_COEF_00_BASE_17  0xcc
#define ARRAY_COEF_00_BASE_18  0xd0
#define ARRAY_COEF_00_BASE_19  0xd4
#define ARRAY_COEF_00_BASE_20  0xd8
#define ARRAY_COEF_00_BASE_21  0xdc
#define ARRAY_COEF_00_BASE_22  0xe0
#define ARRAY_COEF_00_BASE_23  0xe4
#define ARRAY_COEF_00_BASE_24  0xe8
#define ARRAY_COEF_00_BASE_25  0xec
#define ARRAY_COEF_00_BASE_26  0xf0
#define ARRAY_COEF_00_BASE_27  0xf4
#define ARRAY_COEF_00_BASE_28  0xf8
#define ARRAY_COEF_00_BASE_29  0xfc
#define ARRAY_COEF_00_BASE_30  0x100
#define ARRAY_COEF_00_BASE_31  0x104
#define ARRAY_COEF_00_BASE_32  0x108
#define ARRAY_COEF_00_BASE_33  0x10c
#define ARRAY_COEF_00_BASE_34  0x110
#define ARRAY_COEF_00_BASE_35  0x114
#define ARRAY_COEF_00_BASE_36  0x118
#define ARRAY_COEF_00_BASE_37  0x11c
#define ARRAY_COEF_00_BASE_38  0x120
#define ARRAY_COEF_00_BASE_39  0x124
#define ARRAY_COEF_00_BASE_40  0x128
#define ARRAY_COEF_00_BASE_41  0x12c
#define ARRAY_COEF_00_BASE_42  0x130
/* part 'ARRAY_COEF_00' defines */
#define DPU_SCL_2D_ARRAY_COEF_00_1(base)            base + 0x00
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_0_1_SHIFT 0
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_0_1_MASK  0x000001ff /* ARRAY_COEF_00_0_1, RW, 9 bit */
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_1_1_SHIFT 9
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_1_1_MASK  0x0003fe00 /* ARRAY_COEF_00_1_1, RW, 9 bit */
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_2_1_SHIFT 18
#define DPU_SCL_2D_ARRAY_COEF_00_1_ARRAY_COEF_00_2_1_MASK  0x07fc0000 /* ARRAY_COEF_00_2_1, RW, 9 bit */
/* <--- part 'ARRAY_COEF_00' declare */

/* part 'ARRAY_COEF_03' declare --> */
#define ARRAY_COEF_03_BASE_0   0x28c
#define ARRAY_COEF_03_BASE_1   0x290
#define ARRAY_COEF_03_BASE_2   0x294
#define ARRAY_COEF_03_BASE_3   0x298
#define ARRAY_COEF_03_BASE_4   0x29c
#define ARRAY_COEF_03_BASE_5   0x2a0
#define ARRAY_COEF_03_BASE_6   0x2a4
#define ARRAY_COEF_03_BASE_7   0x2a8
#define ARRAY_COEF_03_BASE_8   0x2ac
#define ARRAY_COEF_03_BASE_9   0x2b0
#define ARRAY_COEF_03_BASE_10  0x2b4
#define ARRAY_COEF_03_BASE_11  0x2b8
#define ARRAY_COEF_03_BASE_12  0x2bc
#define ARRAY_COEF_03_BASE_13  0x2c0
#define ARRAY_COEF_03_BASE_14  0x2c4
#define ARRAY_COEF_03_BASE_15  0x2c8
#define ARRAY_COEF_03_BASE_16  0x2cc
#define ARRAY_COEF_03_BASE_17  0x2d0
#define ARRAY_COEF_03_BASE_18  0x2d4
#define ARRAY_COEF_03_BASE_19  0x2d8
#define ARRAY_COEF_03_BASE_20  0x2dc
#define ARRAY_COEF_03_BASE_21  0x2e0
#define ARRAY_COEF_03_BASE_22  0x2e4
#define ARRAY_COEF_03_BASE_23  0x2e8
#define ARRAY_COEF_03_BASE_24  0x2ec
#define ARRAY_COEF_03_BASE_25  0x2f0
#define ARRAY_COEF_03_BASE_26  0x2f4
#define ARRAY_COEF_03_BASE_27  0x2f8
#define ARRAY_COEF_03_BASE_28  0x2fc
#define ARRAY_COEF_03_BASE_29  0x300
#define ARRAY_COEF_03_BASE_30  0x304
#define ARRAY_COEF_03_BASE_31  0x308
#define ARRAY_COEF_03_BASE_32  0x30c
#define ARRAY_COEF_03_BASE_33  0x310
#define ARRAY_COEF_03_BASE_34  0x314
#define ARRAY_COEF_03_BASE_35  0x318
#define ARRAY_COEF_03_BASE_36  0x31c
#define ARRAY_COEF_03_BASE_37  0x320
#define ARRAY_COEF_03_BASE_38  0x324
#define ARRAY_COEF_03_BASE_39  0x328
#define ARRAY_COEF_03_BASE_40  0x32c
#define ARRAY_COEF_03_BASE_41  0x330
#define ARRAY_COEF_03_BASE_42  0x334
/* part 'ARRAY_COEF_03' defines */
#define DPU_SCL_2D_ARRAY_COEF_03_5(base)            base + 0x00
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_0_5_SHIFT 0
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_0_5_MASK  0x000001ff /* ARRAY_COEF_03_0_5, RW, 9 bit */
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_1_5_SHIFT 9
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_1_5_MASK  0x0003fe00 /* ARRAY_COEF_03_1_5, RW, 9 bit */
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_2_5_SHIFT 18
#define DPU_SCL_2D_ARRAY_COEF_03_5_ARRAY_COEF_03_2_5_MASK  0x07fc0000 /* ARRAY_COEF_03_2_5, RW, 9 bit */
/* <--- part 'ARRAY_COEF_03' declare */


/**
  * @union       dpu_scl_2d_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_reg_default_ns_t;
/**
  * @union       dpu_scl_2d_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_reg_default_se_t;
/**
  * @union       dpu_scl_2d_reload_en_ns_t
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
} dpu_scl_2d_reload_en_ns_t;
/**
  * @union       dpu_scl_2d_reload_en_se_t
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
} dpu_scl_2d_reload_en_se_t;
/**
  * @union       dpu_scl_2d_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_force_pulse_t;
/**
  * @union       dpu_scl_2d_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_force_pulse_se_t;
/**
  * @union       dpu_scl_2d_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_secu_en_t;
/**
  * @union       dpu_scl_2d_scl_2d_enable_t
  * @address     0x0040
  * @brief       SCL_2D IP 开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scaler_2d_en :  1; /* RW, reset: 0x0, SCL开启使能 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_scl_2d_enable_t;
/**
  * @union       dpu_scl_2d_in_image_t
  * @address     0x0050
  * @brief       输入图像分辨率
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int in_height  : 14; /* RW, reset: 0x02d0, 输入图像垂直分辨率 */
        unsigned int in_width   : 13; /* RW, reset: 0x0500, 输入图像水平分辨率 */
        unsigned int reserved_0 :  5; /* NA, reserved */
    } reg;
} dpu_scl_2d_in_image_t;
/**
  * @union       dpu_scl_2d_out_image_t
  * @address     0x0054
  * @brief       输出图像分辨率
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int out_height : 14; /* RW, reset: 0x02d0, 输出图像垂直分辨率 */
        unsigned int out_width  : 14; /* RW, reset: 0x0500, 输出图像水平分辨率 */
        unsigned int reserved_0 :  4; /* NA, reserved */
    } reg;
} dpu_scl_2d_out_image_t;
/**
  * @union       dpu_scl_2d_interp_method_t
  * @address     0x0058
  * @brief       Y通道插值方式
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int interp_method :  1; /* RW, reset: 0x1, 0-Y方向4x4插值方式\n1-Y方向沿边缘插值方式 */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_scl_2d_interp_method_t;
/**
  * @union       dpu_scl_2d_edge_strerngth_t
  * @address     0x005c
  * @brief       Y通道边缘强度阈值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int edge_strength :  8; /* RW, reset: 0x40, 边缘强度，参与置信度判断 */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} dpu_scl_2d_edge_strerngth_t;
/**
  * @union       dpu_scl_2d_threshlod_edge_t
  * @address     0x0060
  * @brief       Y通道角度阈值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int threshlod_edge :  7; /* RW, reset: 0x20, 边缘阈值，判断是否为边缘的阈值 */
        unsigned int reserved_0     : 25; /* NA, reserved */
    } reg;
} dpu_scl_2d_threshlod_edge_t;
/**
  * @union       dpu_scl_2d_stripe_init_phase_t
  * @address     0x0064
  * @brief       水平初始相位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stripe_init_phase : 27; /* RW, reset: 0x0000000, 水平初始相位，应用于stripe场景，因此只有存在水平方向 */
        unsigned int reserved_0        :  5; /* NA, reserved */
    } reg;
} dpu_scl_2d_stripe_init_phase_t;
/**
  * @union       dpu_scl_2d_step_phase_t
  * @address     0x0068
  * @brief       中心点步进值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int step_wid   : 16; /* RW, reset: 0x8000, 垂直方向中心点步进值 */
        unsigned int step_hei   : 16; /* RW, reset: 0x8000, 水平方向中心点步进值 */
    } reg;
} dpu_scl_2d_step_phase_t;
/**
  * @union       dpu_scl_2d_calu_value_t
  * @address     0x006c
  * @brief       方差计算clip值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int val_clip1   :  4; /* RW, reset: 0xa, 方差计算clip值 */
        unsigned int val_clip0   :  4; /* RW, reset: 0x5, 方差计算clip值 */
        unsigned int type_sum_th :  6; /* RW, reset: 0x20, 边缘判断阈值 */
        unsigned int flat_value  :  6; /* RW, reset: 0x20, 平坦区域初始阈值 */
        unsigned int reserved_0  : 12; /* NA, reserved */
    } reg;
} dpu_scl_2d_calu_value_t;
/**
  * @union       dpu_scl_2d_array_angle_weight_lut_t
  * @address     0x007c
  * @brief       权重映射LUT表
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_angle_weight_lut0 :  5; /* RW, reset: 0x10, 权重映射LUT表 */
        unsigned int array_angle_weight_lut1 :  5; /* RW, reset: 0x0c, 权重映射LUT表 */
        unsigned int array_angle_weight_lut2 :  5; /* RW, reset: 0x08, 权重映射LUT表 */
        unsigned int array_angle_weight_lut3 :  5; /* RW, reset: 0x04, 权重映射LUT表 */
        unsigned int array_angle_weight_lut4 :  5; /* RW, reset: 0x00, 权重映射LUT表 */
        unsigned int reserved_0              :  7; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_angle_weight_lut_t;
/**
  * @union       dpu_scl_2d_array_angle_weight_lut0_t
  * @address     0x0080
  * @brief       置信度映射LUT表0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_confi_lut0 :  6; /* RW, reset: 0x20, 置信度映射LUT表 */
        unsigned int array_confi_lut1 :  6; /* RW, reset: 0x18, 置信度映射LUT表 */
        unsigned int array_confi_lut2 :  6; /* RW, reset: 0x10, 置信度映射LUT表 */
        unsigned int array_confi_lut3 :  6; /* RW, reset: 0x0b, 置信度映射LUT表 */
        unsigned int array_confi_lut4 :  6; /* RW, reset: 0x05, 置信度映射LUT表 */
        unsigned int reserved_0       :  2; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_angle_weight_lut0_t;
/**
  * @union       dpu_scl_2d_array_angle_weight_lut1_t
  * @address     0x0084
  * @brief       置信度映射LUT表1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_confi_lut5 :  6; /* RW, reset: 0x00, 置信度映射LUT表 */
        unsigned int reserved_0       : 26; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_angle_weight_lut1_t;

/*part 'ARRAY_COEF_02' start --> */
/**
  * @union       dpu_scl_2d_array_coef_02_0_t
  * @address     0x01e0
  * @brief       4x4插值系数LUT表_02
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_coef_02_0_0 : 10; /* RW, reset: 0x3ff, 4x4插值系数LUT表 */
        unsigned int array_coef_02_1_0 : 10; /* RW, reset: 0x3ff, 4x4插值系数LUT表 */
        unsigned int array_coef_02_2_0 : 10; /* RW, reset: 0x3ff, 4x4插值系数LUT表 */
        unsigned int reserved_0        :  2; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_coef_02_0_t;
/*<-- part 'ARRAY_COEF_02' end*/

/*part 'ARRAY_VAR_LUT' start --> */
/**
  * @union       dpu_scl_2d_array_var_lut_0_t
  * @address     0x0070
  * @brief       方差映射LUT表
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_var_lut0_0 : 11; /* RW, reset: 0x000, 方差映射LUT表 */
        unsigned int array_var_lut1_0 : 11; /* RW, reset: 0x066, 方差映射LUT表 */
        unsigned int reserved_0       : 10; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_var_lut_0_t;
/*<-- part 'ARRAY_VAR_LUT' end*/

/*part 'ARRAY_COEF_01' start --> */
/**
  * @union       dpu_scl_2d_array_coef_01_0_t
  * @address     0x0134
  * @brief       4x4插值系数LUT表_01
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_coef_01_0_0 : 10; /* RW, reset: 0x00b, 4x4插值系数LUT表 */
        unsigned int array_coef_01_1_0 : 10; /* RW, reset: 0x005, 4x4插值系数LUT表 */
        unsigned int array_coef_01_2_0 : 10; /* RW, reset: 0x000, 4x4插值系数LUT表 */
        unsigned int reserved_0        :  2; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_coef_01_0_t;
/*<-- part 'ARRAY_COEF_01' end*/

/*part 'ARRAY_COEF_00' start --> */
/**
  * @union       dpu_scl_2d_array_coef_00_0_t
  * @address     0x0088
  * @brief       4x4插值系数LUT表_00
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_coef_00_0_0 :  9; /* RW, reset: 0x000, 4x4插值系数LUT表 */
        unsigned int array_coef_00_1_0 :  9; /* RW, reset: 0x000, 4x4插值系数LUT表 */
        unsigned int array_coef_00_2_0 :  9; /* RW, reset: 0x000, 4x4插值系数LUT表 */
        unsigned int reserved_0        :  5; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_coef_00_0_t;
/*<-- part 'ARRAY_COEF_00' end*/

/*part 'ARRAY_COEF_03' start --> */
/**
  * @union       dpu_scl_2d_array_coef_03_0_t
  * @address     0x028c
  * @brief       4x4插值系数LUT表_03
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_coef_03_0_0 :  9; /* RW, reset: 0x1f6, 4x4插值系数LUT表 */
        unsigned int array_coef_03_1_0 :  9; /* RW, reset: 0x1fb, 4x4插值系数LUT表 */
        unsigned int array_coef_03_2_0 :  9; /* RW, reset: 0x000, 4x4插值系数LUT表 */
        unsigned int reserved_0        :  5; /* NA, reserved */
    } reg;
} dpu_scl_2d_array_coef_03_0_t;
/*<-- part 'ARRAY_COEF_03' end*/

#endif /* __DPU_SCL_2D_REGIF_H__ */
