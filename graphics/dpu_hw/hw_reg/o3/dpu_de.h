/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_de
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2024-12-19 19:24:17
 * author/date  : 2024.8.29/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_DE_REGIF_H__
#define __DPU_DE_REGIF_H__

#define DPU_DE_REG_DEFAULT_NS               0x0000
#define DPU_DE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                0 /* reg_default_ns, W1P, 1 bit */
#define DPU_DE_RELOAD_EN_NS                 0x000c
#define DPU_DE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                 0
#define DPU_DE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                  0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                 1
#define DPU_DE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                  0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                  2
#define DPU_DE_RELOAD_EN_NS_SHADOW_READ_EN_MASK                   0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DE_FORCE_PULSE                  0x0014
#define DPU_DE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT               0 /* force_update_pulse, W1P, 1 bit */
#define DPU_DE_DE_EN                        0x0040
#define DPU_DE_DE_EN_ENABLE_SHIFT                                 0
#define DPU_DE_DE_EN_ENABLE_MASK                                  0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_DE_UV_PROC_EN                   0x0044
#define DPU_DE_UV_PROC_EN_UV_EN_SHIFT                             0
#define DPU_DE_UV_PROC_EN_UV_EN_MASK                              0x00000001 /* UV_EN, RW, 1 bit */
#define DPU_DE_OUTLIER_REMOVE_EN            0x0048
#define DPU_DE_OUTLIER_REMOVE_EN_OUTLIER_REMOVE_EN_SHIFT          0
#define DPU_DE_OUTLIER_REMOVE_EN_OUTLIER_REMOVE_EN_MASK           0x00000001 /* OUTLIER_REMOVE_EN, RW, 1 bit */
#define DPU_DE_NS_EN                        0x004c
#define DPU_DE_NS_EN_NS_EN_SHIFT                                  0
#define DPU_DE_NS_EN_NS_EN_MASK                                   0x00000001 /* NS_EN, RW, 1 bit */
#define DPU_DE_INK_MODE_EN                  0x0050
#define DPU_DE_INK_MODE_EN_INK_EN_SHIFT                           0
#define DPU_DE_INK_MODE_EN_INK_EN_MASK                            0x00000001 /* INK_EN, RW, 1 bit */
#define DPU_DE_LYR01_SFT_BIT_WGT            0x0054
#define DPU_DE_LYR01_SFT_BIT_WGT_FIRST_SHIFT_BIT_WEIGHT_SHIFT     0
#define DPU_DE_LYR01_SFT_BIT_WGT_FIRST_SHIFT_BIT_WEIGHT_MASK      0x0000000f /* FIRST_SHIFT_BIT_WEIGHT, RW, 4 bit */
#define DPU_DE_LYR01_SFT_BIT_WGT_SECOND_SHIFT_BIT_WEIGHT_SHIFT    4
#define DPU_DE_LYR01_SFT_BIT_WGT_SECOND_SHIFT_BIT_WEIGHT_MASK     0x000000f0 /* SECOND_SHIFT_BIT_WEIGHT, RW, 4 bit */
#define DPU_DE_LYR01_BIT_SFT                0x046c
#define DPU_DE_LYR01_BIT_SFT_FIRST_BIT_SFT_SHIFT                  0
#define DPU_DE_LYR01_BIT_SFT_FIRST_BIT_SFT_MASK                   0x00000007 /* FIRST_BIT_SFT, RW, 3 bit */
#define DPU_DE_LYR01_BIT_SFT_SECOND_BIT_SFT_SHIFT                 3
#define DPU_DE_LYR01_BIT_SFT_SECOND_BIT_SFT_MASK                  0x00000038 /* SECOND_BIT_SFT, RW, 3 bit */
#define DPU_DE_CONTRAST_SMOOTH_RATIO        0x0470
#define DPU_DE_CONTRAST_SMOOTH_RATIO_EDGE_RATIO_SHIFT             0
#define DPU_DE_CONTRAST_SMOOTH_RATIO_EDGE_RATIO_MASK              0x000003ff /* EDGE_RATIO, RW, 10 bit */
#define DPU_DE_CONTRAST_SMOOTH_RATIO_CONTRAST_SMOOTH_RATIO_SHIFT  10
#define DPU_DE_CONTRAST_SMOOTH_RATIO_CONTRAST_SMOOTH_RATIO_MASK   0x0007fc00 /* CONTRAST_SMOOTH_RATIO, RW, 9 bit */
#define DPU_DE_NOISE_MEDIAN_RATIO           0x0474
#define DPU_DE_NOISE_MEDIAN_RATIO_NOISE_VALUE_SHIFT               0
#define DPU_DE_NOISE_MEDIAN_RATIO_NOISE_VALUE_MASK                0x000000ff /* NOISE_VALUE, RW, 8 bit */
#define DPU_DE_NOISE_MEDIAN_RATIO_MEDIAN_RATIO_SHIFT              8
#define DPU_DE_NOISE_MEDIAN_RATIO_MEDIAN_RATIO_MASK               0x0001ff00 /* MEDIAN_RATIO, RW, 9 bit */
#define DPU_DE_LAP_RATIO                    0x0478
#define DPU_DE_LAP_RATIO_LAP_RATIO_SHIFT                          0
#define DPU_DE_LAP_RATIO_LAP_RATIO_MASK                           0x000007ff /* LAP_RATIO, RW, 11 bit */
#define DPU_DE_LYR_MAX_MIN_OFFSET           0x047c
#define DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MAX_OFFSET_SHIFT            0
#define DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MAX_OFFSET_MASK             0x000003ff /* LYR_MAX_OFFSET, RW, 10 bit */
#define DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MIN_OFFSET_SHIFT            10
#define DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MIN_OFFSET_MASK             0x000ffc00 /* LYR_MIN_OFFSET, RW, 10 bit */
#define DPU_DE_UBLEND_RATIO                 0x0480
#define DPU_DE_UBLEND_RATIO_UBLEND_RATIO_SHIFT                    0
#define DPU_DE_UBLEND_RATIO_UBLEND_RATIO_MASK                     0x000000ff /* UBLEND_RATIO, RW, 8 bit */
#define DPU_DE_INLIER_OUTLIER_THD_NUM       0x0588
#define DPU_DE_INLIER_OUTLIER_THD_NUM_INLIER_THRESHOLD_SHIFT      0
#define DPU_DE_INLIER_OUTLIER_THD_NUM_INLIER_THRESHOLD_MASK       0x000003ff /* INLIER_THRESHOLD, RW, 10 bit */
#define DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_SHIFT     10
#define DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_MASK      0x000ffc00 /* OUTLIER_THRESHOLD, RW, 10 bit */
#define DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_NUM_SHIFT 20
#define DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_NUM_MASK  0x00f00000 /* OUTLIER_THRESHOLD_NUM, RW, 4 bit */
#define DPU_DE_LF_MF_THD                    0x058c
#define DPU_DE_LF_MF_THD_INK_LF_THD_SHIFT                         0
#define DPU_DE_LF_MF_THD_INK_LF_THD_MASK                          0x000003ff /* INK_LF_THD, RW, 10 bit */
#define DPU_DE_LF_MF_THD_INK_MF_THD_SHIFT                         10
#define DPU_DE_LF_MF_THD_INK_MF_THD_MASK                          0x000ffc00 /* INK_MF_THD, RW, 10 bit */
#define DPU_DE_DE_IMG_SIZE                  0x0590
#define DPU_DE_DE_IMG_SIZE_IMG_HEIGHT_SHIFT                       0
#define DPU_DE_DE_IMG_SIZE_IMG_HEIGHT_MASK                        0x00003fff /* IMG_HEIGHT, RW, 14 bit */
#define DPU_DE_DE_IMG_SIZE_IMG_WIDTH_SHIFT                        16
#define DPU_DE_DE_IMG_SIZE_IMG_WIDTH_MASK                         0x3fff0000 /* IMG_WIDTH, RW, 14 bit */


/* part 'ARRAY_LYR_OFFSET_LOW' declare --> */
#define ARRAY_LYR_OFFSET_LOW_BASE_0  0xb8
#define ARRAY_LYR_OFFSET_LOW_BASE_1  0xbc
/* part 'ARRAY_LYR_OFFSET_LOW' defines */
#define DPU_DE_ARRAY_LYR_OFFSET_LOW_0(base)        base + 0x00
#define DPU_DE_ARRAY_LYR_OFFSET_LOW_0_ARRAY_LYR_OFFSET_LOW_0_SHIFT 0
#define DPU_DE_ARRAY_LYR_OFFSET_LOW_0_ARRAY_LYR_OFFSET_LOW_0_MASK  0x000003ff /* ARRAY_LYR_OFFSET_LOW_0, RW, 10 bit */
/* <--- part 'ARRAY_LYR_OFFSET_LOW' declare */

/* part 'ARRAY_LUMA' declare --> */
#define ARRAY_LUMA_BASE_0   0x3d4
#define ARRAY_LUMA_BASE_1   0x3d8
#define ARRAY_LUMA_BASE_2   0x3dc
#define ARRAY_LUMA_BASE_3   0x3e0
#define ARRAY_LUMA_BASE_4   0x3e4
#define ARRAY_LUMA_BASE_5   0x3e8
#define ARRAY_LUMA_BASE_6   0x3ec
#define ARRAY_LUMA_BASE_7   0x3f0
#define ARRAY_LUMA_BASE_8   0x3f4
#define ARRAY_LUMA_BASE_9   0x3f8
#define ARRAY_LUMA_BASE_10  0x3fc
#define ARRAY_LUMA_BASE_11  0x400
#define ARRAY_LUMA_BASE_12  0x404
#define ARRAY_LUMA_BASE_13  0x408
#define ARRAY_LUMA_BASE_14  0x40c
#define ARRAY_LUMA_BASE_15  0x410
#define ARRAY_LUMA_BASE_16  0x414
/* part 'ARRAY_LUMA' defines */
#define DPU_DE_ARRAY_LUMA_11(base)        base + 0x00
#define DPU_DE_ARRAY_LUMA_11_ARRAY_LUMA_11_SHIFT 0
#define DPU_DE_ARRAY_LUMA_11_ARRAY_LUMA_11_MASK  0x000001ff /* ARRAY_LUMA_11, RW, 9 bit */
/* <--- part 'ARRAY_LUMA' declare */

/* part 'ARRAY_LYR1_MAP' declare --> */
#define ARRAY_LYR1_MAP_BASE_0   0x2d0
#define ARRAY_LYR1_MAP_BASE_1   0x2d4
#define ARRAY_LYR1_MAP_BASE_2   0x2d8
#define ARRAY_LYR1_MAP_BASE_3   0x2dc
#define ARRAY_LYR1_MAP_BASE_4   0x2e0
#define ARRAY_LYR1_MAP_BASE_5   0x2e4
#define ARRAY_LYR1_MAP_BASE_6   0x2e8
#define ARRAY_LYR1_MAP_BASE_7   0x2ec
#define ARRAY_LYR1_MAP_BASE_8   0x2f0
#define ARRAY_LYR1_MAP_BASE_9   0x2f4
#define ARRAY_LYR1_MAP_BASE_10  0x2f8
#define ARRAY_LYR1_MAP_BASE_11  0x2fc
#define ARRAY_LYR1_MAP_BASE_12  0x300
#define ARRAY_LYR1_MAP_BASE_13  0x304
#define ARRAY_LYR1_MAP_BASE_14  0x308
#define ARRAY_LYR1_MAP_BASE_15  0x30c
#define ARRAY_LYR1_MAP_BASE_16  0x310
#define ARRAY_LYR1_MAP_BASE_17  0x314
#define ARRAY_LYR1_MAP_BASE_18  0x318
#define ARRAY_LYR1_MAP_BASE_19  0x31c
#define ARRAY_LYR1_MAP_BASE_20  0x320
#define ARRAY_LYR1_MAP_BASE_21  0x324
#define ARRAY_LYR1_MAP_BASE_22  0x328
#define ARRAY_LYR1_MAP_BASE_23  0x32c
#define ARRAY_LYR1_MAP_BASE_24  0x330
#define ARRAY_LYR1_MAP_BASE_25  0x334
#define ARRAY_LYR1_MAP_BASE_26  0x338
#define ARRAY_LYR1_MAP_BASE_27  0x33c
#define ARRAY_LYR1_MAP_BASE_28  0x340
#define ARRAY_LYR1_MAP_BASE_29  0x344
#define ARRAY_LYR1_MAP_BASE_30  0x348
#define ARRAY_LYR1_MAP_BASE_31  0x34c
#define ARRAY_LYR1_MAP_BASE_32  0x350
#define ARRAY_LYR1_MAP_BASE_33  0x354
#define ARRAY_LYR1_MAP_BASE_34  0x358
#define ARRAY_LYR1_MAP_BASE_35  0x35c
#define ARRAY_LYR1_MAP_BASE_36  0x360
#define ARRAY_LYR1_MAP_BASE_37  0x364
#define ARRAY_LYR1_MAP_BASE_38  0x368
#define ARRAY_LYR1_MAP_BASE_39  0x36c
#define ARRAY_LYR1_MAP_BASE_40  0x370
#define ARRAY_LYR1_MAP_BASE_41  0x374
#define ARRAY_LYR1_MAP_BASE_42  0x378
#define ARRAY_LYR1_MAP_BASE_43  0x37c
#define ARRAY_LYR1_MAP_BASE_44  0x380
#define ARRAY_LYR1_MAP_BASE_45  0x384
#define ARRAY_LYR1_MAP_BASE_46  0x388
#define ARRAY_LYR1_MAP_BASE_47  0x38c
#define ARRAY_LYR1_MAP_BASE_48  0x390
#define ARRAY_LYR1_MAP_BASE_49  0x394
#define ARRAY_LYR1_MAP_BASE_50  0x398
#define ARRAY_LYR1_MAP_BASE_51  0x39c
#define ARRAY_LYR1_MAP_BASE_52  0x3a0
#define ARRAY_LYR1_MAP_BASE_53  0x3a4
#define ARRAY_LYR1_MAP_BASE_54  0x3a8
#define ARRAY_LYR1_MAP_BASE_55  0x3ac
#define ARRAY_LYR1_MAP_BASE_56  0x3b0
#define ARRAY_LYR1_MAP_BASE_57  0x3b4
#define ARRAY_LYR1_MAP_BASE_58  0x3b8
#define ARRAY_LYR1_MAP_BASE_59  0x3bc
#define ARRAY_LYR1_MAP_BASE_60  0x3c0
#define ARRAY_LYR1_MAP_BASE_61  0x3c4
#define ARRAY_LYR1_MAP_BASE_62  0x3c8
#define ARRAY_LYR1_MAP_BASE_63  0x3cc
#define ARRAY_LYR1_MAP_BASE_64  0x3d0
/* part 'ARRAY_LYR1_MAP' defines */
#define DPU_DE_ARRAY_LYR1_MAP_44(base)        base + 0x00
#define DPU_DE_ARRAY_LYR1_MAP_44_ARRAY_LYR1_MAP_44_SHIFT 0
#define DPU_DE_ARRAY_LYR1_MAP_44_ARRAY_LYR1_MAP_44_MASK  0x000003ff /* ARRAY_LYR1_MAP_44, RW, 10 bit */
/* <--- part 'ARRAY_LYR1_MAP' declare */

/* part 'ARRAY_LYR0_MAP' declare --> */
#define ARRAY_LYR0_MAP_BASE_0   0xc8
#define ARRAY_LYR0_MAP_BASE_1   0xcc
#define ARRAY_LYR0_MAP_BASE_2   0xd0
#define ARRAY_LYR0_MAP_BASE_3   0xd4
#define ARRAY_LYR0_MAP_BASE_4   0xd8
#define ARRAY_LYR0_MAP_BASE_5   0xdc
#define ARRAY_LYR0_MAP_BASE_6   0xe0
#define ARRAY_LYR0_MAP_BASE_7   0xe4
#define ARRAY_LYR0_MAP_BASE_8   0xe8
#define ARRAY_LYR0_MAP_BASE_9   0xec
#define ARRAY_LYR0_MAP_BASE_10  0xf0
#define ARRAY_LYR0_MAP_BASE_11  0xf4
#define ARRAY_LYR0_MAP_BASE_12  0xf8
#define ARRAY_LYR0_MAP_BASE_13  0xfc
#define ARRAY_LYR0_MAP_BASE_14  0x100
#define ARRAY_LYR0_MAP_BASE_15  0x104
#define ARRAY_LYR0_MAP_BASE_16  0x108
#define ARRAY_LYR0_MAP_BASE_17  0x10c
#define ARRAY_LYR0_MAP_BASE_18  0x110
#define ARRAY_LYR0_MAP_BASE_19  0x114
#define ARRAY_LYR0_MAP_BASE_20  0x118
#define ARRAY_LYR0_MAP_BASE_21  0x11c
#define ARRAY_LYR0_MAP_BASE_22  0x120
#define ARRAY_LYR0_MAP_BASE_23  0x124
#define ARRAY_LYR0_MAP_BASE_24  0x128
#define ARRAY_LYR0_MAP_BASE_25  0x12c
#define ARRAY_LYR0_MAP_BASE_26  0x130
#define ARRAY_LYR0_MAP_BASE_27  0x134
#define ARRAY_LYR0_MAP_BASE_28  0x138
#define ARRAY_LYR0_MAP_BASE_29  0x13c
#define ARRAY_LYR0_MAP_BASE_30  0x140
#define ARRAY_LYR0_MAP_BASE_31  0x144
#define ARRAY_LYR0_MAP_BASE_32  0x148
#define ARRAY_LYR0_MAP_BASE_33  0x14c
#define ARRAY_LYR0_MAP_BASE_34  0x150
#define ARRAY_LYR0_MAP_BASE_35  0x154
#define ARRAY_LYR0_MAP_BASE_36  0x158
#define ARRAY_LYR0_MAP_BASE_37  0x15c
#define ARRAY_LYR0_MAP_BASE_38  0x160
#define ARRAY_LYR0_MAP_BASE_39  0x164
#define ARRAY_LYR0_MAP_BASE_40  0x168
#define ARRAY_LYR0_MAP_BASE_41  0x16c
#define ARRAY_LYR0_MAP_BASE_42  0x170
#define ARRAY_LYR0_MAP_BASE_43  0x174
#define ARRAY_LYR0_MAP_BASE_44  0x178
#define ARRAY_LYR0_MAP_BASE_45  0x17c
#define ARRAY_LYR0_MAP_BASE_46  0x180
#define ARRAY_LYR0_MAP_BASE_47  0x184
#define ARRAY_LYR0_MAP_BASE_48  0x188
#define ARRAY_LYR0_MAP_BASE_49  0x18c
#define ARRAY_LYR0_MAP_BASE_50  0x190
#define ARRAY_LYR0_MAP_BASE_51  0x194
#define ARRAY_LYR0_MAP_BASE_52  0x198
#define ARRAY_LYR0_MAP_BASE_53  0x19c
#define ARRAY_LYR0_MAP_BASE_54  0x1a0
#define ARRAY_LYR0_MAP_BASE_55  0x1a4
#define ARRAY_LYR0_MAP_BASE_56  0x1a8
#define ARRAY_LYR0_MAP_BASE_57  0x1ac
#define ARRAY_LYR0_MAP_BASE_58  0x1b0
#define ARRAY_LYR0_MAP_BASE_59  0x1b4
#define ARRAY_LYR0_MAP_BASE_60  0x1b8
#define ARRAY_LYR0_MAP_BASE_61  0x1bc
#define ARRAY_LYR0_MAP_BASE_62  0x1c0
#define ARRAY_LYR0_MAP_BASE_63  0x1c4
#define ARRAY_LYR0_MAP_BASE_64  0x1c8
/* part 'ARRAY_LYR0_MAP' defines */
#define DPU_DE_ARRAY_LYR0_MAP_40(base)        base + 0x00
#define DPU_DE_ARRAY_LYR0_MAP_40_ARRAY_LYR0_MAP_40_SHIFT 0
#define DPU_DE_ARRAY_LYR0_MAP_40_ARRAY_LYR0_MAP_40_MASK  0x000003ff /* ARRAY_LYR0_MAP_40, RW, 10 bit */
/* <--- part 'ARRAY_LYR0_MAP' declare */

/* part 'ARRAY_UV_MAP' declare --> */
#define ARRAY_UV_MAP_BASE_0   0x484
#define ARRAY_UV_MAP_BASE_1   0x488
#define ARRAY_UV_MAP_BASE_2   0x48c
#define ARRAY_UV_MAP_BASE_3   0x490
#define ARRAY_UV_MAP_BASE_4   0x494
#define ARRAY_UV_MAP_BASE_5   0x498
#define ARRAY_UV_MAP_BASE_6   0x49c
#define ARRAY_UV_MAP_BASE_7   0x4a0
#define ARRAY_UV_MAP_BASE_8   0x4a4
#define ARRAY_UV_MAP_BASE_9   0x4a8
#define ARRAY_UV_MAP_BASE_10  0x4ac
#define ARRAY_UV_MAP_BASE_11  0x4b0
#define ARRAY_UV_MAP_BASE_12  0x4b4
#define ARRAY_UV_MAP_BASE_13  0x4b8
#define ARRAY_UV_MAP_BASE_14  0x4bc
#define ARRAY_UV_MAP_BASE_15  0x4c0
#define ARRAY_UV_MAP_BASE_16  0x4c4
#define ARRAY_UV_MAP_BASE_17  0x4c8
#define ARRAY_UV_MAP_BASE_18  0x4cc
#define ARRAY_UV_MAP_BASE_19  0x4d0
#define ARRAY_UV_MAP_BASE_20  0x4d4
#define ARRAY_UV_MAP_BASE_21  0x4d8
#define ARRAY_UV_MAP_BASE_22  0x4dc
#define ARRAY_UV_MAP_BASE_23  0x4e0
#define ARRAY_UV_MAP_BASE_24  0x4e4
#define ARRAY_UV_MAP_BASE_25  0x4e8
#define ARRAY_UV_MAP_BASE_26  0x4ec
#define ARRAY_UV_MAP_BASE_27  0x4f0
#define ARRAY_UV_MAP_BASE_28  0x4f4
#define ARRAY_UV_MAP_BASE_29  0x4f8
#define ARRAY_UV_MAP_BASE_30  0x4fc
#define ARRAY_UV_MAP_BASE_31  0x500
#define ARRAY_UV_MAP_BASE_32  0x504
#define ARRAY_UV_MAP_BASE_33  0x508
#define ARRAY_UV_MAP_BASE_34  0x50c
#define ARRAY_UV_MAP_BASE_35  0x510
#define ARRAY_UV_MAP_BASE_36  0x514
#define ARRAY_UV_MAP_BASE_37  0x518
#define ARRAY_UV_MAP_BASE_38  0x51c
#define ARRAY_UV_MAP_BASE_39  0x520
#define ARRAY_UV_MAP_BASE_40  0x524
#define ARRAY_UV_MAP_BASE_41  0x528
#define ARRAY_UV_MAP_BASE_42  0x52c
#define ARRAY_UV_MAP_BASE_43  0x530
#define ARRAY_UV_MAP_BASE_44  0x534
#define ARRAY_UV_MAP_BASE_45  0x538
#define ARRAY_UV_MAP_BASE_46  0x53c
#define ARRAY_UV_MAP_BASE_47  0x540
#define ARRAY_UV_MAP_BASE_48  0x544
#define ARRAY_UV_MAP_BASE_49  0x548
#define ARRAY_UV_MAP_BASE_50  0x54c
#define ARRAY_UV_MAP_BASE_51  0x550
#define ARRAY_UV_MAP_BASE_52  0x554
#define ARRAY_UV_MAP_BASE_53  0x558
#define ARRAY_UV_MAP_BASE_54  0x55c
#define ARRAY_UV_MAP_BASE_55  0x560
#define ARRAY_UV_MAP_BASE_56  0x564
#define ARRAY_UV_MAP_BASE_57  0x568
#define ARRAY_UV_MAP_BASE_58  0x56c
#define ARRAY_UV_MAP_BASE_59  0x570
#define ARRAY_UV_MAP_BASE_60  0x574
#define ARRAY_UV_MAP_BASE_61  0x578
#define ARRAY_UV_MAP_BASE_62  0x57c
#define ARRAY_UV_MAP_BASE_63  0x580
#define ARRAY_UV_MAP_BASE_64  0x584
/* part 'ARRAY_UV_MAP' defines */
#define DPU_DE_ARRAY_UV_MAP_52(base)        base + 0x00
#define DPU_DE_ARRAY_UV_MAP_52_ARRAY_UV_MAP_52_SHIFT 0
#define DPU_DE_ARRAY_UV_MAP_52_ARRAY_UV_MAP_52_MASK  0x000001ff /* ARRAY_UV_MAP_52, RW, 9 bit */
/* <--- part 'ARRAY_UV_MAP' declare */

/* part 'LYR0_GS_FLT_WGT' declare --> */
#define LYR0_GS_FLT_WGT_BASE_0  0x58
#define LYR0_GS_FLT_WGT_BASE_1  0x5c
#define LYR0_GS_FLT_WGT_BASE_2  0x60
#define LYR0_GS_FLT_WGT_BASE_3  0x64
#define LYR0_GS_FLT_WGT_BASE_4  0x68
#define LYR0_GS_FLT_WGT_BASE_5  0x6c
#define LYR0_GS_FLT_WGT_BASE_6  0x70
#define LYR0_GS_FLT_WGT_BASE_7  0x74
#define LYR0_GS_FLT_WGT_BASE_8  0x78
/* part 'LYR0_GS_FLT_WGT' defines */
#define DPU_DE_LYR0_GS_FLT_WGT_4(base)        base + 0x00
#define DPU_DE_LYR0_GS_FLT_WGT_4_ARRAY_LYR0_GS_FLT_WT_4_SHIFT 0
#define DPU_DE_LYR0_GS_FLT_WGT_4_ARRAY_LYR0_GS_FLT_WT_4_MASK  0x000001ff /* ARRAY_LYR0_GS_FLT_WT_4, RW, 9 bit */
/* <--- part 'LYR0_GS_FLT_WGT' declare */

/* part 'ARRAY_CONTRAST' declare --> */
#define ARRAY_CONTRAST_BASE_0   0x418
#define ARRAY_CONTRAST_BASE_1   0x41c
#define ARRAY_CONTRAST_BASE_2   0x420
#define ARRAY_CONTRAST_BASE_3   0x424
#define ARRAY_CONTRAST_BASE_4   0x428
#define ARRAY_CONTRAST_BASE_5   0x42c
#define ARRAY_CONTRAST_BASE_6   0x430
#define ARRAY_CONTRAST_BASE_7   0x434
#define ARRAY_CONTRAST_BASE_8   0x438
#define ARRAY_CONTRAST_BASE_9   0x43c
#define ARRAY_CONTRAST_BASE_10  0x440
#define ARRAY_CONTRAST_BASE_11  0x444
#define ARRAY_CONTRAST_BASE_12  0x448
#define ARRAY_CONTRAST_BASE_13  0x44c
#define ARRAY_CONTRAST_BASE_14  0x450
#define ARRAY_CONTRAST_BASE_15  0x454
#define ARRAY_CONTRAST_BASE_16  0x458
/* part 'ARRAY_CONTRAST' defines */
#define DPU_DE_ARRAY_CONTRAST_9(base)        base + 0x00
#define DPU_DE_ARRAY_CONTRAST_9_ARRAY_CONTRAST_9_SHIFT 0
#define DPU_DE_ARRAY_CONTRAST_9_ARRAY_CONTRAST_9_MASK  0x000001ff /* ARRAY_CONTRAST_9, RW, 9 bit */
/* <--- part 'ARRAY_CONTRAST' declare */

/* part 'LYR1_GS_FLT_WGT' declare --> */
#define LYR1_GS_FLT_WGT_BASE_0   0x7c
#define LYR1_GS_FLT_WGT_BASE_1   0x80
#define LYR1_GS_FLT_WGT_BASE_2   0x84
#define LYR1_GS_FLT_WGT_BASE_3   0x88
#define LYR1_GS_FLT_WGT_BASE_4   0x8c
#define LYR1_GS_FLT_WGT_BASE_5   0x90
#define LYR1_GS_FLT_WGT_BASE_6   0x94
#define LYR1_GS_FLT_WGT_BASE_7   0x98
#define LYR1_GS_FLT_WGT_BASE_8   0x9c
#define LYR1_GS_FLT_WGT_BASE_9   0xa0
#define LYR1_GS_FLT_WGT_BASE_10  0xa4
#define LYR1_GS_FLT_WGT_BASE_11  0xa8
#define LYR1_GS_FLT_WGT_BASE_12  0xac
#define LYR1_GS_FLT_WGT_BASE_13  0xb0
#define LYR1_GS_FLT_WGT_BASE_14  0xb4
/* part 'LYR1_GS_FLT_WGT' defines */
#define DPU_DE_LYR1_GS_FLT_WGT_0(base)        base + 0x00
#define DPU_DE_LYR1_GS_FLT_WGT_0_ARRAY_LYR1_GS_FLT_WT_0_SHIFT 0
#define DPU_DE_LYR1_GS_FLT_WGT_0_ARRAY_LYR1_GS_FLT_WT_0_MASK  0x000001ff /* ARRAY_LYR1_GS_FLT_WT_0, RW, 9 bit */
/* <--- part 'LYR1_GS_FLT_WGT' declare */

/* part 'ARRAY_LYR_BLK_CLP' declare --> */
#define ARRAY_LYR_BLK_CLP_BASE_0  0x45c
#define ARRAY_LYR_BLK_CLP_BASE_1  0x460
/* part 'ARRAY_LYR_BLK_CLP' defines */
#define DPU_DE_ARRAY_LYR_BLK_CLP_0(base)        base + 0x00
#define DPU_DE_ARRAY_LYR_BLK_CLP_0_ARRAY_LYR_BLK_CLP_0_SHIFT 0
#define DPU_DE_ARRAY_LYR_BLK_CLP_0_ARRAY_LYR_BLK_CLP_0_MASK  0x000003ff /* ARRAY_LYR_BLK_CLP_0, RW, 10 bit */
/* <--- part 'ARRAY_LYR_BLK_CLP' declare */

/* part 'ARRAY_LYR_WHT_CLP' declare --> */
#define ARRAY_LYR_WHT_CLP_BASE_0  0x464
#define ARRAY_LYR_WHT_CLP_BASE_1  0x468
/* part 'ARRAY_LYR_WHT_CLP' defines */
#define DPU_DE_ARRAY_LYR_WHT_CLP_0(base)        base + 0x00
#define DPU_DE_ARRAY_LYR_WHT_CLP_0_ARRAY_LYR_WHT_CLP_0_SHIFT 0
#define DPU_DE_ARRAY_LYR_WHT_CLP_0_ARRAY_LYR_WHT_CLP_0_MASK  0x000003ff /* ARRAY_LYR_WHT_CLP_0, RW, 10 bit */
/* <--- part 'ARRAY_LYR_WHT_CLP' declare */

/* part 'ARRAY_LYR_THD_HIGH' declare --> */
#define ARRAY_LYR_THD_HIGH_BASE_0  0xc0
#define ARRAY_LYR_THD_HIGH_BASE_1  0xc4
/* part 'ARRAY_LYR_THD_HIGH' defines */
#define DPU_DE_ARRAY_LYR_THD_HIGH_0(base)        base + 0x00
#define DPU_DE_ARRAY_LYR_THD_HIGH_0_ARRAY_LYR_THD_HIGH_0_SHIFT 0
#define DPU_DE_ARRAY_LYR_THD_HIGH_0_ARRAY_LYR_THD_HIGH_0_MASK  0x000003ff /* ARRAY_LYR_THD_HIGH_0, RW, 10 bit */
/* <--- part 'ARRAY_LYR_THD_HIGH' declare */


/**
  * @union       dpu_de_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_de_reg_default_ns_t;
/**
  * @union       dpu_de_reload_en_ns_t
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
} dpu_de_reload_en_ns_t;
/**
  * @union       dpu_de_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_de_force_pulse_t;
/**
  * @union       dpu_de_de_en_t
  * @address     0x0040
  * @brief       DE开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, DE开关，u1，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_de_de_en_t;
/**
  * @union       dpu_de_uv_proc_en_t
  * @address     0x0044
  * @brief       uv控制开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int uv_en      :  1; /* RW, reset: 0x0, uv控制开关，u1，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_de_uv_proc_en_t;
/**
  * @union       dpu_de_outlier_remove_en_t
  * @address     0x0048
  * @brief       离散点排除开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outlier_remove_en :  1; /* RW, reset: 0x0, 离散点排除开关，u1，[0,1] */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_de_outlier_remove_en_t;
/**
  * @union       dpu_de_ns_en_t
  * @address     0x004c
  * @brief       噪声抑制开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ns_en      :  1; /* RW, reset: 0x0, 噪声抑制开关，u1，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_de_ns_en_t;
/**
  * @union       dpu_de_ink_mode_en_t
  * @address     0x0050
  * @brief       ink模式开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ink_en     :  1; /* RW, reset: 0x0, ink开关，u1，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_de_ink_mode_en_t;
/**
  * @union       dpu_de_lyr01_sft_bit_wgt_t
  * @address     0x0054
  * @brief       高斯滤波第0/1层位移量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int first_shift_bit_weight  :  4; /* RW, reset: 0x4, 高斯滤波第0层位移量，u4，[3,11] */
        unsigned int second_shift_bit_weight :  4; /* RW, reset: 0x4, 高斯滤波第1层位移量，u4，[3,11] */
        unsigned int reserved_0              : 24; /* NA, reserved */
    } reg;
} dpu_de_lyr01_sft_bit_wgt_t;
/**
  * @union       dpu_de_lyr01_bit_sft_t
  * @address     0x046c
  * @brief       第0/1层残差值位移量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int first_bit_sft  :  3; /* RW, reset: 0x2, 第0层残差值位移量，u3，[0,4] */
        unsigned int second_bit_sft :  3; /* RW, reset: 0x2, 第1层残差值位移量，u3，[0,4] */
        unsigned int reserved_0     : 26; /* NA, reserved */
    } reg;
} dpu_de_lyr01_bit_sft_t;
/**
  * @union       dpu_de_contrast_smooth_ratio_t
  * @address     0x0470
  * @brief       强边缘控制值及边缘平滑系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int edge_ratio            : 10; /* RW, reset: 0x100, 强边缘控制值，u10，[0,1023] */
        unsigned int contrast_smooth_ratio :  9; /* RW, reset: 0x100, 边缘平滑系数，u9，[0,256] */
        unsigned int reserved_0            : 13; /* NA, reserved */
    } reg;
} dpu_de_contrast_smooth_ratio_t;
/**
  * @union       dpu_de_noise_median_ratio_t
  * @address     0x0474
  * @brief       噪声抑制的控制值及中值滤波比例
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_value  :  8; /* RW, reset: 0x00, 噪声抑制的控制值，u8，[0,255] */
        unsigned int median_ratio :  9; /* RW, reset: 0x004, 中值滤波比例，u9，[0,256] */
        unsigned int reserved_0   : 15; /* NA, reserved */
    } reg;
} dpu_de_noise_median_ratio_t;
/**
  * @union       dpu_de_lap_ratio_t
  * @address     0x0478
  * @brief       残差叠加比例
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lap_ratio  : 11; /* RW, reset: 0x080, 残差叠加比例，u11，[0,1024] */
        unsigned int reserved_0 : 21; /* NA, reserved */
    } reg;
} dpu_de_lap_ratio_t;
/**
  * @union       dpu_de_lyr_max_min_offset_t
  * @address     0x047c
  * @brief       窗口内局部极大/小值的偏移量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lyr_max_offset : 10; /* RW, reset: 0x000, 窗口内局部极大值的偏移量，u10，[0,1023] */
        unsigned int lyr_min_offset : 10; /* RW, reset: 0x000, 窗口内局部极小值的偏移量，u10，[0,1023] */
        unsigned int reserved_0     : 12; /* NA, reserved */
    } reg;
} dpu_de_lyr_max_min_offset_t;
/**
  * @union       dpu_de_ublend_ratio_t
  * @address     0x0480
  * @brief       u通道融合占比
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ublend_ratio :  8; /* RW, reset: 0x80, u通道融合占比，u8，[0,255] */
        unsigned int reserved_0   : 24; /* NA, reserved */
    } reg;
} dpu_de_ublend_ratio_t;
/**
  * @union       dpu_de_inlier_outlier_thd_num_t
  * @address     0x0588
  * @brief       内/外点判断阈值及离散点数目判断阈值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inlier_threshold      : 10; /* RW, reset: 0x024, 内点判断阈值，u10，[0,1023] */
        unsigned int outlier_threshold     : 10; /* RW, reset: 0x048, 外点判断阈值，u10，[0,1023] */
        unsigned int outlier_threshold_num :  4; /* RW, reset: 0x3, 离散点数目判断阈值，u4，[0,8] */
        unsigned int reserved_0            :  8; /* NA, reserved */
    } reg;
} dpu_de_inlier_outlier_thd_num_t;
/**
  * @union       dpu_de_lf_mf_thd_t
  * @address     0x058c
  * @brief       ink功能的低/中频阈值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ink_lf_thd : 10; /* RW, reset: 0x000, ink功能的低频阈值，u10，[0,1023] */
        unsigned int ink_mf_thd : 10; /* RW, reset: 0x032, ink功能的中频阈值，u10，[0,1023] */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_de_lf_mf_thd_t;
/**
  * @union       dpu_de_de_img_size_t
  * @address     0x0590
  * @brief       DE图像宽度/高度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int img_height : 14; /* RW, reset: 0x0010, de image hsize */
        unsigned int reserved_0 :  2; /* NA, Reserved */
        unsigned int img_width  : 14; /* RW, reset: 0x0040, de image vsize */
        unsigned int reserved_1 :  2; /* NA, reserved */
    } reg;
} dpu_de_de_img_size_t;

/*part 'ARRAY_LYR_OFFSET_LOW' start --> */
/**
  * @union       dpu_de_array_lyr_offset_low_0_t
  * @address     0x00b8
  * @brief       残差绝对值的偏移值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr_offset_low_0 : 10; /* RW, reset: 0x000, 残差绝对值的偏移值，u10*2，[0,1023] */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr_offset_low_0_t;
/*<-- part 'ARRAY_LYR_OFFSET_LOW' end*/

/*part 'ARRAY_LUMA' start --> */
/**
  * @union       dpu_de_array_luma_0_t
  * @address     0x03d4
  * @brief       基频亮度映射曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_luma_0 :  9; /* RW, reset: 0x080, 基频亮度(高斯滤波后结果)映射曲线，u9*17，[0,256] */
        unsigned int reserved_0   : 23; /* NA, reserved */
    } reg;
} dpu_de_array_luma_0_t;
/*<-- part 'ARRAY_LUMA' end*/

/*part 'ARRAY_LYR1_MAP' start --> */
/**
  * @union       dpu_de_array_lyr1_map_0_t
  * @address     0x02d0
  * @brief       第1层残差映射曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr1_map_0 : 10; /* RW, reset: 0x000, 第1层残差映射曲线，u10*65，[0,1023] */
        unsigned int reserved_0       : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr1_map_0_t;
/*<-- part 'ARRAY_LYR1_MAP' end*/

/*part 'ARRAY_LYR0_MAP' start --> */
/**
  * @union       dpu_de_array_lyr0_map_0_t
  * @address     0x00c8
  * @brief       第0层残差映射曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr0_map_0 : 10; /* RW, reset: 0x000, 第0层残差映射曲线，u10*65，[0,1023] */
        unsigned int reserved_0       : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr0_map_0_t;
/*<-- part 'ARRAY_LYR0_MAP' end*/

/*part 'ARRAY_UV_MAP' start --> */
/**
  * @union       dpu_de_array_uv_map_0_t
  * @address     0x0484
  * @brief       uv映射曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_uv_map_0 :  9; /* RW, reset: 0x080, uv映射曲线，u9*65，[0,256] */
        unsigned int reserved_0     : 23; /* NA, reserved */
    } reg;
} dpu_de_array_uv_map_0_t;
/*<-- part 'ARRAY_UV_MAP' end*/

/*part 'LYR0_GS_FLT_WGT' start --> */
/**
  * @union       dpu_de_lyr0_gs_flt_wgt_0_t
  * @address     0x0058
  * @brief       第0层高斯滤波系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr0_gs_flt_wt_0 :  9; /* RW, reset: 0x001, 第0层高斯滤波系数，u9*9，[0,256] */
        unsigned int reserved_0             : 23; /* NA, reserved */
    } reg;
} dpu_de_lyr0_gs_flt_wgt_0_t;
/*<-- part 'LYR0_GS_FLT_WGT' end*/

/*part 'ARRAY_CONTRAST' start --> */
/**
  * @union       dpu_de_array_contrast_0_t
  * @address     0x0418
  * @brief       对比度映射曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_contrast_0 :  9; /* RW, reset: 0x100, 对比度映射曲线，u9*17，[0,256] */
        unsigned int reserved_0       : 23; /* NA, reserved */
    } reg;
} dpu_de_array_contrast_0_t;
/*<-- part 'ARRAY_CONTRAST' end*/

/*part 'LYR1_GS_FLT_WGT' start --> */
/**
  * @union       dpu_de_lyr1_gs_flt_wgt_0_t
  * @address     0x007c
  * @brief       第1层高斯滤波系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr1_gs_flt_wt_0 :  9; /* RW, reset: 0x001, 第1层高斯滤波系数，u9*15，[0,256] */
        unsigned int reserved_0             : 23; /* NA, reserved */
    } reg;
} dpu_de_lyr1_gs_flt_wgt_0_t;
/*<-- part 'LYR1_GS_FLT_WGT' end*/

/*part 'ARRAY_LYR_BLK_CLP' start --> */
/**
  * @union       dpu_de_array_lyr_blk_clp_0_t
  * @address     0x045c
  * @brief       黑边最终增益的限制
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr_blk_clp_0 : 10; /* RW, reset: 0x100, 黑边（负残差）最终增益的限制，u10*2，[0,1023] */
        unsigned int reserved_0          : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr_blk_clp_0_t;
/*<-- part 'ARRAY_LYR_BLK_CLP' end*/

/*part 'ARRAY_LYR_WHT_CLP' start --> */
/**
  * @union       dpu_de_array_lyr_wht_clp_0_t
  * @address     0x0464
  * @brief       白边最终增益的限制
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr_wht_clp_0 : 10; /* RW, reset: 0x100, 白边（正残差）最终增益的限制，u10*2，[0,1023] */
        unsigned int reserved_0          : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr_wht_clp_0_t;
/*<-- part 'ARRAY_LYR_WHT_CLP' end*/

/*part 'ARRAY_LYR_THD_HIGH' start --> */
/**
  * @union       dpu_de_array_lyr_thd_high_0_t
  * @address     0x00c0
  * @brief       残差绝对值的最大值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_lyr_thd_high_0 : 10; /* RW, reset: 0x0ff, 残差绝对值的最大值，u10*2，[0,1023] */
        unsigned int reserved_0           : 22; /* NA, reserved */
    } reg;
} dpu_de_array_lyr_thd_high_0_t;
/*<-- part 'ARRAY_LYR_THD_HIGH' end*/

#endif /* __DPU_DE_REGIF_H__ */
