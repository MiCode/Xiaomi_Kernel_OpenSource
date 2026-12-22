/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_hw_blur_scl_wrapper
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 32KiB
 * GenerateDate : 2024-12-19 19:25:05
 * author/date  : 2024.8.27/haoxiaofei
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_HW_BLUR_SCL_WRAPPER_REGIF_H__
#define __DPU_HW_BLUR_SCL_WRAPPER_REGIF_H__

#define DPU_HW_BLUR_SCL_WRAPPER_REG_DEFAULT_NS                            0x0000
#define DPU_HW_BLUR_SCL_WRAPPER_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                       0 /* reg_default_ns, W1P, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS                              0x000c
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                        0
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                         0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                        1
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                         0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                         2
#define DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_SHADOW_READ_EN_MASK                          0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_FORCE_PULSE                               0x0014
#define DPU_HW_BLUR_SCL_WRAPPER_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                      0 /* force_update_pulse, W1P, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_EN                                   0x0040
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_EN_BLUR_ENABLE_SHIFT                                 0
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_EN_BLUR_ENABLE_MASK                                  0x00000001 /* BLUR_ENABLE, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG                               0x0048
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_WIDTH_SHIFT                        0
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_WIDTH_MASK                         0x00000fff /* BLUR_INPUT_WIDTH, RW, 12 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_HEIGHT_SHIFT                       12
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_HEIGHT_MASK                        0x00fff000 /* BLUR_INPUT_HEIGHT, RW, 12 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_EN                                    0x0090
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_EN_SCL_UPBLUR_ENABLE_SHIFT                            0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_EN_SCL_UPBLUR_ENABLE_MASK                             0x00000001 /* SCL_UPBLUR_ENABLE, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG                                0x0098
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_WIDTH_SHIFT                   0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_WIDTH_MASK                    0x000003ff /* SCL_UPBLUR_INPUT_WIDTH, RW, 10 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_HEIGHT_SHIFT                  10
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_HEIGHT_MASK                   0x001ffc00 /* SCL_UPBLUR_INPUT_HEIGHT, RW, 11 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG                               0x009c
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_WIDTH_SHIFT                 0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_WIDTH_MASK                  0x00000fff /* SCL_UPBLUR_OUTPUT_WIDTH, RW, 12 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_HEIGHT_SHIFT                12
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_HEIGHT_MASK                 0x01fff000 /* SCL_UPBLUR_OUTPUT_HEIGHT, RW, 13 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_HORI                             0x00a0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_HORI_SCL_UPBLUR_SCALER_BLUR_STEP_HORI_SHIFT      0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_HORI_SCL_UPBLUR_SCALER_BLUR_STEP_HORI_MASK       0x0003ffff /* SCL_UPBLUR_SCALER_BLUR_STEP_HORI, RW, 18 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_VERT                             0x00a4
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_VERT_SCL_UPBLUR_SCALER_BLUR_STEP_VERT_SHIFT      0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_VERT_SCL_UPBLUR_SCALER_BLUR_STEP_VERT_MASK       0x0003ffff /* SCL_UPBLUR_SCALER_BLUR_STEP_VERT, RW, 18 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_EN                                  0x08c0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_EN_NOISE_BLUR_ENABLE_SHIFT                          0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_EN_NOISE_BLUR_ENABLE_MASK                           0x00000001 /* NOISE_BLUR_ENABLE, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG                              0x08c8
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_WIDTH_SHIFT                 0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_WIDTH_MASK                  0x00000fff /* NOISE_BLUR_INPUT_WIDTH, RW, 12 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_HEIGHT_SHIFT                12
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_HEIGHT_MASK                 0x01fff000 /* NOISE_BLUR_INPUT_HEIGHT, RW, 13 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_MONO_MODE                           0x08cc
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_MONO_MODE_NOISE_BLUR_MONO_MODE_SHIFT                0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_MONO_MODE_NOISE_BLUR_MONO_MODE_MASK                 0x00000001 /* NOISE_BLUR_MONO_MODE, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GAUSS_MODE                          0x08d0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GAUSS_MODE_NOISE_BLUR_GAUSS_MODE_SHIFT              0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GAUSS_MODE_NOISE_BLUR_GAUSS_MODE_MASK               0x00000001 /* NOISE_BLUR_GAUSS_MODE, RW, 1 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_INIT_SEED                           0x08d4
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_INIT_SEED_NOISE_BLUR_INIT_SEED_SHIFT                0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_INIT_SEED_NOISE_BLUR_INIT_SEED_MASK                 0x0007ffff /* NOISE_BLUR_INIT_SEED, RW, 19 bit */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GRAIN_STRE                          0x08d8
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GRAIN_STRE_NOISE_BLUR_GRAIN_STRENGTH_SHIFT          0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_GRAIN_STRE_NOISE_BLUR_GRAIN_STRENGTH_MASK           0x00000007 /* NOISE_BLUR_GRAIN_STRENGTH, RW, 3 bit */


/* part 'BLUR_WEIGHT' declare --> */
#define BLUR_WEIGHT_BASE_0  0x4c
#define BLUR_WEIGHT_BASE_1  0x50
#define BLUR_WEIGHT_BASE_2  0x54
#define BLUR_WEIGHT_BASE_3  0x58
#define BLUR_WEIGHT_BASE_4  0x5c
#define BLUR_WEIGHT_BASE_5  0x60
#define BLUR_WEIGHT_BASE_6  0x64
/* part 'BLUR_WEIGHT' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_WEIGHT_4(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_WEIGHT_4_BLUR_ARRAY_WEIGHT_4_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_WEIGHT_4_BLUR_ARRAY_WEIGHT_4_MASK  0x00007fff /* BLUR_ARRAY_WEIGHT_4, RW, 15 bit */
/* <--- part 'BLUR_WEIGHT' declare */

/* part 'SCL_LUT_COEF_3' declare --> */
#define SCL_LUT_COEF_3_BASE_0    0x6a8
#define SCL_LUT_COEF_3_BASE_1    0x6ac
#define SCL_LUT_COEF_3_BASE_2    0x6b0
#define SCL_LUT_COEF_3_BASE_3    0x6b4
#define SCL_LUT_COEF_3_BASE_4    0x6b8
#define SCL_LUT_COEF_3_BASE_5    0x6bc
#define SCL_LUT_COEF_3_BASE_6    0x6c0
#define SCL_LUT_COEF_3_BASE_7    0x6c4
#define SCL_LUT_COEF_3_BASE_8    0x6c8
#define SCL_LUT_COEF_3_BASE_9    0x6cc
#define SCL_LUT_COEF_3_BASE_10   0x6d0
#define SCL_LUT_COEF_3_BASE_11   0x6d4
#define SCL_LUT_COEF_3_BASE_12   0x6d8
#define SCL_LUT_COEF_3_BASE_13   0x6dc
#define SCL_LUT_COEF_3_BASE_14   0x6e0
#define SCL_LUT_COEF_3_BASE_15   0x6e4
#define SCL_LUT_COEF_3_BASE_16   0x6e8
#define SCL_LUT_COEF_3_BASE_17   0x6ec
#define SCL_LUT_COEF_3_BASE_18   0x6f0
#define SCL_LUT_COEF_3_BASE_19   0x6f4
#define SCL_LUT_COEF_3_BASE_20   0x6f8
#define SCL_LUT_COEF_3_BASE_21   0x6fc
#define SCL_LUT_COEF_3_BASE_22   0x700
#define SCL_LUT_COEF_3_BASE_23   0x704
#define SCL_LUT_COEF_3_BASE_24   0x708
#define SCL_LUT_COEF_3_BASE_25   0x70c
#define SCL_LUT_COEF_3_BASE_26   0x710
#define SCL_LUT_COEF_3_BASE_27   0x714
#define SCL_LUT_COEF_3_BASE_28   0x718
#define SCL_LUT_COEF_3_BASE_29   0x71c
#define SCL_LUT_COEF_3_BASE_30   0x720
#define SCL_LUT_COEF_3_BASE_31   0x724
#define SCL_LUT_COEF_3_BASE_32   0x728
#define SCL_LUT_COEF_3_BASE_33   0x72c
#define SCL_LUT_COEF_3_BASE_34   0x730
#define SCL_LUT_COEF_3_BASE_35   0x734
#define SCL_LUT_COEF_3_BASE_36   0x738
#define SCL_LUT_COEF_3_BASE_37   0x73c
#define SCL_LUT_COEF_3_BASE_38   0x740
#define SCL_LUT_COEF_3_BASE_39   0x744
#define SCL_LUT_COEF_3_BASE_40   0x748
#define SCL_LUT_COEF_3_BASE_41   0x74c
#define SCL_LUT_COEF_3_BASE_42   0x750
#define SCL_LUT_COEF_3_BASE_43   0x754
#define SCL_LUT_COEF_3_BASE_44   0x758
#define SCL_LUT_COEF_3_BASE_45   0x75c
#define SCL_LUT_COEF_3_BASE_46   0x760
#define SCL_LUT_COEF_3_BASE_47   0x764
#define SCL_LUT_COEF_3_BASE_48   0x768
#define SCL_LUT_COEF_3_BASE_49   0x76c
#define SCL_LUT_COEF_3_BASE_50   0x770
#define SCL_LUT_COEF_3_BASE_51   0x774
#define SCL_LUT_COEF_3_BASE_52   0x778
#define SCL_LUT_COEF_3_BASE_53   0x77c
#define SCL_LUT_COEF_3_BASE_54   0x780
#define SCL_LUT_COEF_3_BASE_55   0x784
#define SCL_LUT_COEF_3_BASE_56   0x788
#define SCL_LUT_COEF_3_BASE_57   0x78c
#define SCL_LUT_COEF_3_BASE_58   0x790
#define SCL_LUT_COEF_3_BASE_59   0x794
#define SCL_LUT_COEF_3_BASE_60   0x798
#define SCL_LUT_COEF_3_BASE_61   0x79c
#define SCL_LUT_COEF_3_BASE_62   0x7a0
#define SCL_LUT_COEF_3_BASE_63   0x7a4
#define SCL_LUT_COEF_3_BASE_64   0x7a8
#define SCL_LUT_COEF_3_BASE_65   0x7ac
#define SCL_LUT_COEF_3_BASE_66   0x7b0
#define SCL_LUT_COEF_3_BASE_67   0x7b4
#define SCL_LUT_COEF_3_BASE_68   0x7b8
#define SCL_LUT_COEF_3_BASE_69   0x7bc
#define SCL_LUT_COEF_3_BASE_70   0x7c0
#define SCL_LUT_COEF_3_BASE_71   0x7c4
#define SCL_LUT_COEF_3_BASE_72   0x7c8
#define SCL_LUT_COEF_3_BASE_73   0x7cc
#define SCL_LUT_COEF_3_BASE_74   0x7d0
#define SCL_LUT_COEF_3_BASE_75   0x7d4
#define SCL_LUT_COEF_3_BASE_76   0x7d8
#define SCL_LUT_COEF_3_BASE_77   0x7dc
#define SCL_LUT_COEF_3_BASE_78   0x7e0
#define SCL_LUT_COEF_3_BASE_79   0x7e4
#define SCL_LUT_COEF_3_BASE_80   0x7e8
#define SCL_LUT_COEF_3_BASE_81   0x7ec
#define SCL_LUT_COEF_3_BASE_82   0x7f0
#define SCL_LUT_COEF_3_BASE_83   0x7f4
#define SCL_LUT_COEF_3_BASE_84   0x7f8
#define SCL_LUT_COEF_3_BASE_85   0x7fc
#define SCL_LUT_COEF_3_BASE_86   0x800
#define SCL_LUT_COEF_3_BASE_87   0x804
#define SCL_LUT_COEF_3_BASE_88   0x808
#define SCL_LUT_COEF_3_BASE_89   0x80c
#define SCL_LUT_COEF_3_BASE_90   0x810
#define SCL_LUT_COEF_3_BASE_91   0x814
#define SCL_LUT_COEF_3_BASE_92   0x818
#define SCL_LUT_COEF_3_BASE_93   0x81c
#define SCL_LUT_COEF_3_BASE_94   0x820
#define SCL_LUT_COEF_3_BASE_95   0x824
#define SCL_LUT_COEF_3_BASE_96   0x828
#define SCL_LUT_COEF_3_BASE_97   0x82c
#define SCL_LUT_COEF_3_BASE_98   0x830
#define SCL_LUT_COEF_3_BASE_99   0x834
#define SCL_LUT_COEF_3_BASE_100  0x838
#define SCL_LUT_COEF_3_BASE_101  0x83c
#define SCL_LUT_COEF_3_BASE_102  0x840
#define SCL_LUT_COEF_3_BASE_103  0x844
#define SCL_LUT_COEF_3_BASE_104  0x848
#define SCL_LUT_COEF_3_BASE_105  0x84c
#define SCL_LUT_COEF_3_BASE_106  0x850
#define SCL_LUT_COEF_3_BASE_107  0x854
#define SCL_LUT_COEF_3_BASE_108  0x858
#define SCL_LUT_COEF_3_BASE_109  0x85c
#define SCL_LUT_COEF_3_BASE_110  0x860
#define SCL_LUT_COEF_3_BASE_111  0x864
#define SCL_LUT_COEF_3_BASE_112  0x868
#define SCL_LUT_COEF_3_BASE_113  0x86c
#define SCL_LUT_COEF_3_BASE_114  0x870
#define SCL_LUT_COEF_3_BASE_115  0x874
#define SCL_LUT_COEF_3_BASE_116  0x878
#define SCL_LUT_COEF_3_BASE_117  0x87c
#define SCL_LUT_COEF_3_BASE_118  0x880
#define SCL_LUT_COEF_3_BASE_119  0x884
#define SCL_LUT_COEF_3_BASE_120  0x888
#define SCL_LUT_COEF_3_BASE_121  0x88c
#define SCL_LUT_COEF_3_BASE_122  0x890
#define SCL_LUT_COEF_3_BASE_123  0x894
#define SCL_LUT_COEF_3_BASE_124  0x898
#define SCL_LUT_COEF_3_BASE_125  0x89c
#define SCL_LUT_COEF_3_BASE_126  0x8a0
#define SCL_LUT_COEF_3_BASE_127  0x8a4
/* part 'SCL_LUT_COEF_3' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_3_80(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_3_80_SCL_UPBLUR_ARRAY_COEF_03_80_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_3_80_SCL_UPBLUR_ARRAY_COEF_03_80_MASK  0x003fffff /* SCL_UPBLUR_ARRAY_COEF_03_80, RW, 22 bit */
/* <--- part 'SCL_LUT_COEF_3' declare */

/* part 'SCL_LUT_COEF_2' declare --> */
#define SCL_LUT_COEF_2_BASE_0    0x4a8
#define SCL_LUT_COEF_2_BASE_1    0x4ac
#define SCL_LUT_COEF_2_BASE_2    0x4b0
#define SCL_LUT_COEF_2_BASE_3    0x4b4
#define SCL_LUT_COEF_2_BASE_4    0x4b8
#define SCL_LUT_COEF_2_BASE_5    0x4bc
#define SCL_LUT_COEF_2_BASE_6    0x4c0
#define SCL_LUT_COEF_2_BASE_7    0x4c4
#define SCL_LUT_COEF_2_BASE_8    0x4c8
#define SCL_LUT_COEF_2_BASE_9    0x4cc
#define SCL_LUT_COEF_2_BASE_10   0x4d0
#define SCL_LUT_COEF_2_BASE_11   0x4d4
#define SCL_LUT_COEF_2_BASE_12   0x4d8
#define SCL_LUT_COEF_2_BASE_13   0x4dc
#define SCL_LUT_COEF_2_BASE_14   0x4e0
#define SCL_LUT_COEF_2_BASE_15   0x4e4
#define SCL_LUT_COEF_2_BASE_16   0x4e8
#define SCL_LUT_COEF_2_BASE_17   0x4ec
#define SCL_LUT_COEF_2_BASE_18   0x4f0
#define SCL_LUT_COEF_2_BASE_19   0x4f4
#define SCL_LUT_COEF_2_BASE_20   0x4f8
#define SCL_LUT_COEF_2_BASE_21   0x4fc
#define SCL_LUT_COEF_2_BASE_22   0x500
#define SCL_LUT_COEF_2_BASE_23   0x504
#define SCL_LUT_COEF_2_BASE_24   0x508
#define SCL_LUT_COEF_2_BASE_25   0x50c
#define SCL_LUT_COEF_2_BASE_26   0x510
#define SCL_LUT_COEF_2_BASE_27   0x514
#define SCL_LUT_COEF_2_BASE_28   0x518
#define SCL_LUT_COEF_2_BASE_29   0x51c
#define SCL_LUT_COEF_2_BASE_30   0x520
#define SCL_LUT_COEF_2_BASE_31   0x524
#define SCL_LUT_COEF_2_BASE_32   0x528
#define SCL_LUT_COEF_2_BASE_33   0x52c
#define SCL_LUT_COEF_2_BASE_34   0x530
#define SCL_LUT_COEF_2_BASE_35   0x534
#define SCL_LUT_COEF_2_BASE_36   0x538
#define SCL_LUT_COEF_2_BASE_37   0x53c
#define SCL_LUT_COEF_2_BASE_38   0x540
#define SCL_LUT_COEF_2_BASE_39   0x544
#define SCL_LUT_COEF_2_BASE_40   0x548
#define SCL_LUT_COEF_2_BASE_41   0x54c
#define SCL_LUT_COEF_2_BASE_42   0x550
#define SCL_LUT_COEF_2_BASE_43   0x554
#define SCL_LUT_COEF_2_BASE_44   0x558
#define SCL_LUT_COEF_2_BASE_45   0x55c
#define SCL_LUT_COEF_2_BASE_46   0x560
#define SCL_LUT_COEF_2_BASE_47   0x564
#define SCL_LUT_COEF_2_BASE_48   0x568
#define SCL_LUT_COEF_2_BASE_49   0x56c
#define SCL_LUT_COEF_2_BASE_50   0x570
#define SCL_LUT_COEF_2_BASE_51   0x574
#define SCL_LUT_COEF_2_BASE_52   0x578
#define SCL_LUT_COEF_2_BASE_53   0x57c
#define SCL_LUT_COEF_2_BASE_54   0x580
#define SCL_LUT_COEF_2_BASE_55   0x584
#define SCL_LUT_COEF_2_BASE_56   0x588
#define SCL_LUT_COEF_2_BASE_57   0x58c
#define SCL_LUT_COEF_2_BASE_58   0x590
#define SCL_LUT_COEF_2_BASE_59   0x594
#define SCL_LUT_COEF_2_BASE_60   0x598
#define SCL_LUT_COEF_2_BASE_61   0x59c
#define SCL_LUT_COEF_2_BASE_62   0x5a0
#define SCL_LUT_COEF_2_BASE_63   0x5a4
#define SCL_LUT_COEF_2_BASE_64   0x5a8
#define SCL_LUT_COEF_2_BASE_65   0x5ac
#define SCL_LUT_COEF_2_BASE_66   0x5b0
#define SCL_LUT_COEF_2_BASE_67   0x5b4
#define SCL_LUT_COEF_2_BASE_68   0x5b8
#define SCL_LUT_COEF_2_BASE_69   0x5bc
#define SCL_LUT_COEF_2_BASE_70   0x5c0
#define SCL_LUT_COEF_2_BASE_71   0x5c4
#define SCL_LUT_COEF_2_BASE_72   0x5c8
#define SCL_LUT_COEF_2_BASE_73   0x5cc
#define SCL_LUT_COEF_2_BASE_74   0x5d0
#define SCL_LUT_COEF_2_BASE_75   0x5d4
#define SCL_LUT_COEF_2_BASE_76   0x5d8
#define SCL_LUT_COEF_2_BASE_77   0x5dc
#define SCL_LUT_COEF_2_BASE_78   0x5e0
#define SCL_LUT_COEF_2_BASE_79   0x5e4
#define SCL_LUT_COEF_2_BASE_80   0x5e8
#define SCL_LUT_COEF_2_BASE_81   0x5ec
#define SCL_LUT_COEF_2_BASE_82   0x5f0
#define SCL_LUT_COEF_2_BASE_83   0x5f4
#define SCL_LUT_COEF_2_BASE_84   0x5f8
#define SCL_LUT_COEF_2_BASE_85   0x5fc
#define SCL_LUT_COEF_2_BASE_86   0x600
#define SCL_LUT_COEF_2_BASE_87   0x604
#define SCL_LUT_COEF_2_BASE_88   0x608
#define SCL_LUT_COEF_2_BASE_89   0x60c
#define SCL_LUT_COEF_2_BASE_90   0x610
#define SCL_LUT_COEF_2_BASE_91   0x614
#define SCL_LUT_COEF_2_BASE_92   0x618
#define SCL_LUT_COEF_2_BASE_93   0x61c
#define SCL_LUT_COEF_2_BASE_94   0x620
#define SCL_LUT_COEF_2_BASE_95   0x624
#define SCL_LUT_COEF_2_BASE_96   0x628
#define SCL_LUT_COEF_2_BASE_97   0x62c
#define SCL_LUT_COEF_2_BASE_98   0x630
#define SCL_LUT_COEF_2_BASE_99   0x634
#define SCL_LUT_COEF_2_BASE_100  0x638
#define SCL_LUT_COEF_2_BASE_101  0x63c
#define SCL_LUT_COEF_2_BASE_102  0x640
#define SCL_LUT_COEF_2_BASE_103  0x644
#define SCL_LUT_COEF_2_BASE_104  0x648
#define SCL_LUT_COEF_2_BASE_105  0x64c
#define SCL_LUT_COEF_2_BASE_106  0x650
#define SCL_LUT_COEF_2_BASE_107  0x654
#define SCL_LUT_COEF_2_BASE_108  0x658
#define SCL_LUT_COEF_2_BASE_109  0x65c
#define SCL_LUT_COEF_2_BASE_110  0x660
#define SCL_LUT_COEF_2_BASE_111  0x664
#define SCL_LUT_COEF_2_BASE_112  0x668
#define SCL_LUT_COEF_2_BASE_113  0x66c
#define SCL_LUT_COEF_2_BASE_114  0x670
#define SCL_LUT_COEF_2_BASE_115  0x674
#define SCL_LUT_COEF_2_BASE_116  0x678
#define SCL_LUT_COEF_2_BASE_117  0x67c
#define SCL_LUT_COEF_2_BASE_118  0x680
#define SCL_LUT_COEF_2_BASE_119  0x684
#define SCL_LUT_COEF_2_BASE_120  0x688
#define SCL_LUT_COEF_2_BASE_121  0x68c
#define SCL_LUT_COEF_2_BASE_122  0x690
#define SCL_LUT_COEF_2_BASE_123  0x694
#define SCL_LUT_COEF_2_BASE_124  0x698
#define SCL_LUT_COEF_2_BASE_125  0x69c
#define SCL_LUT_COEF_2_BASE_126  0x6a0
#define SCL_LUT_COEF_2_BASE_127  0x6a4
/* part 'SCL_LUT_COEF_2' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_2_94(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_2_94_SCL_UPBLUR_ARRAY_COEF_02_94_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_2_94_SCL_UPBLUR_ARRAY_COEF_02_94_MASK  0x001fffff /* SCL_UPBLUR_ARRAY_COEF_02_94, RW, 21 bit */
/* <--- part 'SCL_LUT_COEF_2' declare */

/* part 'NOISE_LUT_CR' declare --> */
#define NOISE_LUT_CR_BASE_0   0x9dc
#define NOISE_LUT_CR_BASE_1   0x9e0
#define NOISE_LUT_CR_BASE_2   0x9e4
#define NOISE_LUT_CR_BASE_3   0x9e8
#define NOISE_LUT_CR_BASE_4   0x9ec
#define NOISE_LUT_CR_BASE_5   0x9f0
#define NOISE_LUT_CR_BASE_6   0x9f4
#define NOISE_LUT_CR_BASE_7   0x9f8
#define NOISE_LUT_CR_BASE_8   0x9fc
#define NOISE_LUT_CR_BASE_9   0xa00
#define NOISE_LUT_CR_BASE_10  0xa04
#define NOISE_LUT_CR_BASE_11  0xa08
#define NOISE_LUT_CR_BASE_12  0xa0c
#define NOISE_LUT_CR_BASE_13  0xa10
#define NOISE_LUT_CR_BASE_14  0xa14
#define NOISE_LUT_CR_BASE_15  0xa18
#define NOISE_LUT_CR_BASE_16  0xa1c
#define NOISE_LUT_CR_BASE_17  0xa20
#define NOISE_LUT_CR_BASE_18  0xa24
#define NOISE_LUT_CR_BASE_19  0xa28
#define NOISE_LUT_CR_BASE_20  0xa2c
#define NOISE_LUT_CR_BASE_21  0xa30
#define NOISE_LUT_CR_BASE_22  0xa34
#define NOISE_LUT_CR_BASE_23  0xa38
#define NOISE_LUT_CR_BASE_24  0xa3c
#define NOISE_LUT_CR_BASE_25  0xa40
#define NOISE_LUT_CR_BASE_26  0xa44
#define NOISE_LUT_CR_BASE_27  0xa48
#define NOISE_LUT_CR_BASE_28  0xa4c
#define NOISE_LUT_CR_BASE_29  0xa50
#define NOISE_LUT_CR_BASE_30  0xa54
#define NOISE_LUT_CR_BASE_31  0xa58
/* part 'NOISE_LUT_CR' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CR_23(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CR_23_NOISE_BLUR_ARRAY_CR_GRAIN_CONTROL_23_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CR_23_NOISE_BLUR_ARRAY_CR_GRAIN_CONTROL_23_MASK  0x000000ff /* NOISE_BLUR_ARRAY_CR_GRAIN_CONTROL_23, RW, 8 bit */
/* <--- part 'NOISE_LUT_CR' declare */

/* part 'SCL_LUT_COEF_1' declare --> */
#define SCL_LUT_COEF_1_BASE_0    0x2a8
#define SCL_LUT_COEF_1_BASE_1    0x2ac
#define SCL_LUT_COEF_1_BASE_2    0x2b0
#define SCL_LUT_COEF_1_BASE_3    0x2b4
#define SCL_LUT_COEF_1_BASE_4    0x2b8
#define SCL_LUT_COEF_1_BASE_5    0x2bc
#define SCL_LUT_COEF_1_BASE_6    0x2c0
#define SCL_LUT_COEF_1_BASE_7    0x2c4
#define SCL_LUT_COEF_1_BASE_8    0x2c8
#define SCL_LUT_COEF_1_BASE_9    0x2cc
#define SCL_LUT_COEF_1_BASE_10   0x2d0
#define SCL_LUT_COEF_1_BASE_11   0x2d4
#define SCL_LUT_COEF_1_BASE_12   0x2d8
#define SCL_LUT_COEF_1_BASE_13   0x2dc
#define SCL_LUT_COEF_1_BASE_14   0x2e0
#define SCL_LUT_COEF_1_BASE_15   0x2e4
#define SCL_LUT_COEF_1_BASE_16   0x2e8
#define SCL_LUT_COEF_1_BASE_17   0x2ec
#define SCL_LUT_COEF_1_BASE_18   0x2f0
#define SCL_LUT_COEF_1_BASE_19   0x2f4
#define SCL_LUT_COEF_1_BASE_20   0x2f8
#define SCL_LUT_COEF_1_BASE_21   0x2fc
#define SCL_LUT_COEF_1_BASE_22   0x300
#define SCL_LUT_COEF_1_BASE_23   0x304
#define SCL_LUT_COEF_1_BASE_24   0x308
#define SCL_LUT_COEF_1_BASE_25   0x30c
#define SCL_LUT_COEF_1_BASE_26   0x310
#define SCL_LUT_COEF_1_BASE_27   0x314
#define SCL_LUT_COEF_1_BASE_28   0x318
#define SCL_LUT_COEF_1_BASE_29   0x31c
#define SCL_LUT_COEF_1_BASE_30   0x320
#define SCL_LUT_COEF_1_BASE_31   0x324
#define SCL_LUT_COEF_1_BASE_32   0x328
#define SCL_LUT_COEF_1_BASE_33   0x32c
#define SCL_LUT_COEF_1_BASE_34   0x330
#define SCL_LUT_COEF_1_BASE_35   0x334
#define SCL_LUT_COEF_1_BASE_36   0x338
#define SCL_LUT_COEF_1_BASE_37   0x33c
#define SCL_LUT_COEF_1_BASE_38   0x340
#define SCL_LUT_COEF_1_BASE_39   0x344
#define SCL_LUT_COEF_1_BASE_40   0x348
#define SCL_LUT_COEF_1_BASE_41   0x34c
#define SCL_LUT_COEF_1_BASE_42   0x350
#define SCL_LUT_COEF_1_BASE_43   0x354
#define SCL_LUT_COEF_1_BASE_44   0x358
#define SCL_LUT_COEF_1_BASE_45   0x35c
#define SCL_LUT_COEF_1_BASE_46   0x360
#define SCL_LUT_COEF_1_BASE_47   0x364
#define SCL_LUT_COEF_1_BASE_48   0x368
#define SCL_LUT_COEF_1_BASE_49   0x36c
#define SCL_LUT_COEF_1_BASE_50   0x370
#define SCL_LUT_COEF_1_BASE_51   0x374
#define SCL_LUT_COEF_1_BASE_52   0x378
#define SCL_LUT_COEF_1_BASE_53   0x37c
#define SCL_LUT_COEF_1_BASE_54   0x380
#define SCL_LUT_COEF_1_BASE_55   0x384
#define SCL_LUT_COEF_1_BASE_56   0x388
#define SCL_LUT_COEF_1_BASE_57   0x38c
#define SCL_LUT_COEF_1_BASE_58   0x390
#define SCL_LUT_COEF_1_BASE_59   0x394
#define SCL_LUT_COEF_1_BASE_60   0x398
#define SCL_LUT_COEF_1_BASE_61   0x39c
#define SCL_LUT_COEF_1_BASE_62   0x3a0
#define SCL_LUT_COEF_1_BASE_63   0x3a4
#define SCL_LUT_COEF_1_BASE_64   0x3a8
#define SCL_LUT_COEF_1_BASE_65   0x3ac
#define SCL_LUT_COEF_1_BASE_66   0x3b0
#define SCL_LUT_COEF_1_BASE_67   0x3b4
#define SCL_LUT_COEF_1_BASE_68   0x3b8
#define SCL_LUT_COEF_1_BASE_69   0x3bc
#define SCL_LUT_COEF_1_BASE_70   0x3c0
#define SCL_LUT_COEF_1_BASE_71   0x3c4
#define SCL_LUT_COEF_1_BASE_72   0x3c8
#define SCL_LUT_COEF_1_BASE_73   0x3cc
#define SCL_LUT_COEF_1_BASE_74   0x3d0
#define SCL_LUT_COEF_1_BASE_75   0x3d4
#define SCL_LUT_COEF_1_BASE_76   0x3d8
#define SCL_LUT_COEF_1_BASE_77   0x3dc
#define SCL_LUT_COEF_1_BASE_78   0x3e0
#define SCL_LUT_COEF_1_BASE_79   0x3e4
#define SCL_LUT_COEF_1_BASE_80   0x3e8
#define SCL_LUT_COEF_1_BASE_81   0x3ec
#define SCL_LUT_COEF_1_BASE_82   0x3f0
#define SCL_LUT_COEF_1_BASE_83   0x3f4
#define SCL_LUT_COEF_1_BASE_84   0x3f8
#define SCL_LUT_COEF_1_BASE_85   0x3fc
#define SCL_LUT_COEF_1_BASE_86   0x400
#define SCL_LUT_COEF_1_BASE_87   0x404
#define SCL_LUT_COEF_1_BASE_88   0x408
#define SCL_LUT_COEF_1_BASE_89   0x40c
#define SCL_LUT_COEF_1_BASE_90   0x410
#define SCL_LUT_COEF_1_BASE_91   0x414
#define SCL_LUT_COEF_1_BASE_92   0x418
#define SCL_LUT_COEF_1_BASE_93   0x41c
#define SCL_LUT_COEF_1_BASE_94   0x420
#define SCL_LUT_COEF_1_BASE_95   0x424
#define SCL_LUT_COEF_1_BASE_96   0x428
#define SCL_LUT_COEF_1_BASE_97   0x42c
#define SCL_LUT_COEF_1_BASE_98   0x430
#define SCL_LUT_COEF_1_BASE_99   0x434
#define SCL_LUT_COEF_1_BASE_100  0x438
#define SCL_LUT_COEF_1_BASE_101  0x43c
#define SCL_LUT_COEF_1_BASE_102  0x440
#define SCL_LUT_COEF_1_BASE_103  0x444
#define SCL_LUT_COEF_1_BASE_104  0x448
#define SCL_LUT_COEF_1_BASE_105  0x44c
#define SCL_LUT_COEF_1_BASE_106  0x450
#define SCL_LUT_COEF_1_BASE_107  0x454
#define SCL_LUT_COEF_1_BASE_108  0x458
#define SCL_LUT_COEF_1_BASE_109  0x45c
#define SCL_LUT_COEF_1_BASE_110  0x460
#define SCL_LUT_COEF_1_BASE_111  0x464
#define SCL_LUT_COEF_1_BASE_112  0x468
#define SCL_LUT_COEF_1_BASE_113  0x46c
#define SCL_LUT_COEF_1_BASE_114  0x470
#define SCL_LUT_COEF_1_BASE_115  0x474
#define SCL_LUT_COEF_1_BASE_116  0x478
#define SCL_LUT_COEF_1_BASE_117  0x47c
#define SCL_LUT_COEF_1_BASE_118  0x480
#define SCL_LUT_COEF_1_BASE_119  0x484
#define SCL_LUT_COEF_1_BASE_120  0x488
#define SCL_LUT_COEF_1_BASE_121  0x48c
#define SCL_LUT_COEF_1_BASE_122  0x490
#define SCL_LUT_COEF_1_BASE_123  0x494
#define SCL_LUT_COEF_1_BASE_124  0x498
#define SCL_LUT_COEF_1_BASE_125  0x49c
#define SCL_LUT_COEF_1_BASE_126  0x4a0
#define SCL_LUT_COEF_1_BASE_127  0x4a4
/* part 'SCL_LUT_COEF_1' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_1_106(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_1_106_SCL_UPBLUR_ARRAY_COEF_01_106_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_1_106_SCL_UPBLUR_ARRAY_COEF_01_106_MASK  0x001fffff /* SCL_UPBLUR_ARRAY_COEF_01_106, RW, 21 bit */
/* <--- part 'SCL_LUT_COEF_1' declare */

/* part 'NOISE_LUT_CB' declare --> */
#define NOISE_LUT_CB_BASE_0   0x95c
#define NOISE_LUT_CB_BASE_1   0x960
#define NOISE_LUT_CB_BASE_2   0x964
#define NOISE_LUT_CB_BASE_3   0x968
#define NOISE_LUT_CB_BASE_4   0x96c
#define NOISE_LUT_CB_BASE_5   0x970
#define NOISE_LUT_CB_BASE_6   0x974
#define NOISE_LUT_CB_BASE_7   0x978
#define NOISE_LUT_CB_BASE_8   0x97c
#define NOISE_LUT_CB_BASE_9   0x980
#define NOISE_LUT_CB_BASE_10  0x984
#define NOISE_LUT_CB_BASE_11  0x988
#define NOISE_LUT_CB_BASE_12  0x98c
#define NOISE_LUT_CB_BASE_13  0x990
#define NOISE_LUT_CB_BASE_14  0x994
#define NOISE_LUT_CB_BASE_15  0x998
#define NOISE_LUT_CB_BASE_16  0x99c
#define NOISE_LUT_CB_BASE_17  0x9a0
#define NOISE_LUT_CB_BASE_18  0x9a4
#define NOISE_LUT_CB_BASE_19  0x9a8
#define NOISE_LUT_CB_BASE_20  0x9ac
#define NOISE_LUT_CB_BASE_21  0x9b0
#define NOISE_LUT_CB_BASE_22  0x9b4
#define NOISE_LUT_CB_BASE_23  0x9b8
#define NOISE_LUT_CB_BASE_24  0x9bc
#define NOISE_LUT_CB_BASE_25  0x9c0
#define NOISE_LUT_CB_BASE_26  0x9c4
#define NOISE_LUT_CB_BASE_27  0x9c8
#define NOISE_LUT_CB_BASE_28  0x9cc
#define NOISE_LUT_CB_BASE_29  0x9d0
#define NOISE_LUT_CB_BASE_30  0x9d4
#define NOISE_LUT_CB_BASE_31  0x9d8
/* part 'NOISE_LUT_CB' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CB_23(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CB_23_NOISE_BLUR_ARRAY_CB_GRAIN_CONTROL_23_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_CB_23_NOISE_BLUR_ARRAY_CB_GRAIN_CONTROL_23_MASK  0x000000ff /* NOISE_BLUR_ARRAY_CB_GRAIN_CONTROL_23, RW, 8 bit */
/* <--- part 'NOISE_LUT_CB' declare */

/* part 'SCL_LUT_COEF_0' declare --> */
#define SCL_LUT_COEF_0_BASE_0    0xa8
#define SCL_LUT_COEF_0_BASE_1    0xac
#define SCL_LUT_COEF_0_BASE_2    0xb0
#define SCL_LUT_COEF_0_BASE_3    0xb4
#define SCL_LUT_COEF_0_BASE_4    0xb8
#define SCL_LUT_COEF_0_BASE_5    0xbc
#define SCL_LUT_COEF_0_BASE_6    0xc0
#define SCL_LUT_COEF_0_BASE_7    0xc4
#define SCL_LUT_COEF_0_BASE_8    0xc8
#define SCL_LUT_COEF_0_BASE_9    0xcc
#define SCL_LUT_COEF_0_BASE_10   0xd0
#define SCL_LUT_COEF_0_BASE_11   0xd4
#define SCL_LUT_COEF_0_BASE_12   0xd8
#define SCL_LUT_COEF_0_BASE_13   0xdc
#define SCL_LUT_COEF_0_BASE_14   0xe0
#define SCL_LUT_COEF_0_BASE_15   0xe4
#define SCL_LUT_COEF_0_BASE_16   0xe8
#define SCL_LUT_COEF_0_BASE_17   0xec
#define SCL_LUT_COEF_0_BASE_18   0xf0
#define SCL_LUT_COEF_0_BASE_19   0xf4
#define SCL_LUT_COEF_0_BASE_20   0xf8
#define SCL_LUT_COEF_0_BASE_21   0xfc
#define SCL_LUT_COEF_0_BASE_22   0x100
#define SCL_LUT_COEF_0_BASE_23   0x104
#define SCL_LUT_COEF_0_BASE_24   0x108
#define SCL_LUT_COEF_0_BASE_25   0x10c
#define SCL_LUT_COEF_0_BASE_26   0x110
#define SCL_LUT_COEF_0_BASE_27   0x114
#define SCL_LUT_COEF_0_BASE_28   0x118
#define SCL_LUT_COEF_0_BASE_29   0x11c
#define SCL_LUT_COEF_0_BASE_30   0x120
#define SCL_LUT_COEF_0_BASE_31   0x124
#define SCL_LUT_COEF_0_BASE_32   0x128
#define SCL_LUT_COEF_0_BASE_33   0x12c
#define SCL_LUT_COEF_0_BASE_34   0x130
#define SCL_LUT_COEF_0_BASE_35   0x134
#define SCL_LUT_COEF_0_BASE_36   0x138
#define SCL_LUT_COEF_0_BASE_37   0x13c
#define SCL_LUT_COEF_0_BASE_38   0x140
#define SCL_LUT_COEF_0_BASE_39   0x144
#define SCL_LUT_COEF_0_BASE_40   0x148
#define SCL_LUT_COEF_0_BASE_41   0x14c
#define SCL_LUT_COEF_0_BASE_42   0x150
#define SCL_LUT_COEF_0_BASE_43   0x154
#define SCL_LUT_COEF_0_BASE_44   0x158
#define SCL_LUT_COEF_0_BASE_45   0x15c
#define SCL_LUT_COEF_0_BASE_46   0x160
#define SCL_LUT_COEF_0_BASE_47   0x164
#define SCL_LUT_COEF_0_BASE_48   0x168
#define SCL_LUT_COEF_0_BASE_49   0x16c
#define SCL_LUT_COEF_0_BASE_50   0x170
#define SCL_LUT_COEF_0_BASE_51   0x174
#define SCL_LUT_COEF_0_BASE_52   0x178
#define SCL_LUT_COEF_0_BASE_53   0x17c
#define SCL_LUT_COEF_0_BASE_54   0x180
#define SCL_LUT_COEF_0_BASE_55   0x184
#define SCL_LUT_COEF_0_BASE_56   0x188
#define SCL_LUT_COEF_0_BASE_57   0x18c
#define SCL_LUT_COEF_0_BASE_58   0x190
#define SCL_LUT_COEF_0_BASE_59   0x194
#define SCL_LUT_COEF_0_BASE_60   0x198
#define SCL_LUT_COEF_0_BASE_61   0x19c
#define SCL_LUT_COEF_0_BASE_62   0x1a0
#define SCL_LUT_COEF_0_BASE_63   0x1a4
#define SCL_LUT_COEF_0_BASE_64   0x1a8
#define SCL_LUT_COEF_0_BASE_65   0x1ac
#define SCL_LUT_COEF_0_BASE_66   0x1b0
#define SCL_LUT_COEF_0_BASE_67   0x1b4
#define SCL_LUT_COEF_0_BASE_68   0x1b8
#define SCL_LUT_COEF_0_BASE_69   0x1bc
#define SCL_LUT_COEF_0_BASE_70   0x1c0
#define SCL_LUT_COEF_0_BASE_71   0x1c4
#define SCL_LUT_COEF_0_BASE_72   0x1c8
#define SCL_LUT_COEF_0_BASE_73   0x1cc
#define SCL_LUT_COEF_0_BASE_74   0x1d0
#define SCL_LUT_COEF_0_BASE_75   0x1d4
#define SCL_LUT_COEF_0_BASE_76   0x1d8
#define SCL_LUT_COEF_0_BASE_77   0x1dc
#define SCL_LUT_COEF_0_BASE_78   0x1e0
#define SCL_LUT_COEF_0_BASE_79   0x1e4
#define SCL_LUT_COEF_0_BASE_80   0x1e8
#define SCL_LUT_COEF_0_BASE_81   0x1ec
#define SCL_LUT_COEF_0_BASE_82   0x1f0
#define SCL_LUT_COEF_0_BASE_83   0x1f4
#define SCL_LUT_COEF_0_BASE_84   0x1f8
#define SCL_LUT_COEF_0_BASE_85   0x1fc
#define SCL_LUT_COEF_0_BASE_86   0x200
#define SCL_LUT_COEF_0_BASE_87   0x204
#define SCL_LUT_COEF_0_BASE_88   0x208
#define SCL_LUT_COEF_0_BASE_89   0x20c
#define SCL_LUT_COEF_0_BASE_90   0x210
#define SCL_LUT_COEF_0_BASE_91   0x214
#define SCL_LUT_COEF_0_BASE_92   0x218
#define SCL_LUT_COEF_0_BASE_93   0x21c
#define SCL_LUT_COEF_0_BASE_94   0x220
#define SCL_LUT_COEF_0_BASE_95   0x224
#define SCL_LUT_COEF_0_BASE_96   0x228
#define SCL_LUT_COEF_0_BASE_97   0x22c
#define SCL_LUT_COEF_0_BASE_98   0x230
#define SCL_LUT_COEF_0_BASE_99   0x234
#define SCL_LUT_COEF_0_BASE_100  0x238
#define SCL_LUT_COEF_0_BASE_101  0x23c
#define SCL_LUT_COEF_0_BASE_102  0x240
#define SCL_LUT_COEF_0_BASE_103  0x244
#define SCL_LUT_COEF_0_BASE_104  0x248
#define SCL_LUT_COEF_0_BASE_105  0x24c
#define SCL_LUT_COEF_0_BASE_106  0x250
#define SCL_LUT_COEF_0_BASE_107  0x254
#define SCL_LUT_COEF_0_BASE_108  0x258
#define SCL_LUT_COEF_0_BASE_109  0x25c
#define SCL_LUT_COEF_0_BASE_110  0x260
#define SCL_LUT_COEF_0_BASE_111  0x264
#define SCL_LUT_COEF_0_BASE_112  0x268
#define SCL_LUT_COEF_0_BASE_113  0x26c
#define SCL_LUT_COEF_0_BASE_114  0x270
#define SCL_LUT_COEF_0_BASE_115  0x274
#define SCL_LUT_COEF_0_BASE_116  0x278
#define SCL_LUT_COEF_0_BASE_117  0x27c
#define SCL_LUT_COEF_0_BASE_118  0x280
#define SCL_LUT_COEF_0_BASE_119  0x284
#define SCL_LUT_COEF_0_BASE_120  0x288
#define SCL_LUT_COEF_0_BASE_121  0x28c
#define SCL_LUT_COEF_0_BASE_122  0x290
#define SCL_LUT_COEF_0_BASE_123  0x294
#define SCL_LUT_COEF_0_BASE_124  0x298
#define SCL_LUT_COEF_0_BASE_125  0x29c
#define SCL_LUT_COEF_0_BASE_126  0x2a0
#define SCL_LUT_COEF_0_BASE_127  0x2a4
/* part 'SCL_LUT_COEF_0' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_0_54(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_0_54_SCL_UPBLUR_ARRAY_COEF_00_54_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_SCL_LUT_COEF_0_54_SCL_UPBLUR_ARRAY_COEF_00_54_MASK  0x003fffff /* SCL_UPBLUR_ARRAY_COEF_00_54, RW, 22 bit */
/* <--- part 'SCL_LUT_COEF_0' declare */

/* part 'NOISE_LUT_Y' declare --> */
#define NOISE_LUT_Y_BASE_0   0x8dc
#define NOISE_LUT_Y_BASE_1   0x8e0
#define NOISE_LUT_Y_BASE_2   0x8e4
#define NOISE_LUT_Y_BASE_3   0x8e8
#define NOISE_LUT_Y_BASE_4   0x8ec
#define NOISE_LUT_Y_BASE_5   0x8f0
#define NOISE_LUT_Y_BASE_6   0x8f4
#define NOISE_LUT_Y_BASE_7   0x8f8
#define NOISE_LUT_Y_BASE_8   0x8fc
#define NOISE_LUT_Y_BASE_9   0x900
#define NOISE_LUT_Y_BASE_10  0x904
#define NOISE_LUT_Y_BASE_11  0x908
#define NOISE_LUT_Y_BASE_12  0x90c
#define NOISE_LUT_Y_BASE_13  0x910
#define NOISE_LUT_Y_BASE_14  0x914
#define NOISE_LUT_Y_BASE_15  0x918
#define NOISE_LUT_Y_BASE_16  0x91c
#define NOISE_LUT_Y_BASE_17  0x920
#define NOISE_LUT_Y_BASE_18  0x924
#define NOISE_LUT_Y_BASE_19  0x928
#define NOISE_LUT_Y_BASE_20  0x92c
#define NOISE_LUT_Y_BASE_21  0x930
#define NOISE_LUT_Y_BASE_22  0x934
#define NOISE_LUT_Y_BASE_23  0x938
#define NOISE_LUT_Y_BASE_24  0x93c
#define NOISE_LUT_Y_BASE_25  0x940
#define NOISE_LUT_Y_BASE_26  0x944
#define NOISE_LUT_Y_BASE_27  0x948
#define NOISE_LUT_Y_BASE_28  0x94c
#define NOISE_LUT_Y_BASE_29  0x950
#define NOISE_LUT_Y_BASE_30  0x954
#define NOISE_LUT_Y_BASE_31  0x958
/* part 'NOISE_LUT_Y' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_Y_28(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_Y_28_NOISE_BLUR_ARRAY_Y_GRAIN_CONTROL_28_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_NOISE_LUT_Y_28_NOISE_BLUR_ARRAY_Y_GRAIN_CONTROL_28_MASK  0x000000ff /* NOISE_BLUR_ARRAY_Y_GRAIN_CONTROL_28, RW, 8 bit */
/* <--- part 'NOISE_LUT_Y' declare */

/* part 'BLUR_OFFSET' declare --> */
#define BLUR_OFFSET_BASE_0  0x68
#define BLUR_OFFSET_BASE_1  0x6c
#define BLUR_OFFSET_BASE_2  0x70
#define BLUR_OFFSET_BASE_3  0x74
#define BLUR_OFFSET_BASE_4  0x78
#define BLUR_OFFSET_BASE_5  0x7c
#define BLUR_OFFSET_BASE_6  0x80
/* part 'BLUR_OFFSET' defines */
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_OFFSET_2(base)                         base + 0x00
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_OFFSET_2_BLUR_ARRAY_OFFSET_2_SHIFT 0
#define DPU_HW_BLUR_SCL_WRAPPER_BLUR_OFFSET_2_BLUR_ARRAY_OFFSET_2_MASK  0x0000ffff /* BLUR_ARRAY_OFFSET_2, RW, 16 bit */
/* <--- part 'BLUR_OFFSET' declare */


/**
  * @union       dpu_hw_blur_scl_wrapper_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_reg_default_ns_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_reload_en_ns_t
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
} dpu_hw_blur_scl_wrapper_reload_en_ns_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_force_pulse_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_blur_en_t
  * @address     0x0040
  * @brief       blur enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blur_enable :  1; /* RW, reset: 0x0, blur enable signal */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_blur_en_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_blur_in_img_t
  * @address     0x0048
  * @brief       blur input width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blur_input_width  : 12; /* RW, reset: 0x000, input image width */
        unsigned int blur_input_height : 12; /* RW, reset: 0x000, input image height */
        unsigned int reserved_0        :  8; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_blur_in_img_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_en_t
  * @address     0x0090
  * @brief       scl upblur enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_enable :  1; /* RW, reset: 0x0, scl upblur enable */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_en_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_in_img_t
  * @address     0x0098
  * @brief       scl upblur input height and width
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_input_width  : 10; /* RW, reset: 0x000, scl upblur input width */
        unsigned int scl_upblur_input_height : 11; /* RW, reset: 0x000, scl upblur input height */
        unsigned int reserved_0              : 11; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_in_img_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_out_img_t
  * @address     0x009c
  * @brief       scl upblur output height and width
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_output_width  : 12; /* RW, reset: 0x000, scl upblur output width */
        unsigned int scl_upblur_output_height : 13; /* RW, reset: 0x0000, scl upblur output height */
        unsigned int reserved_0               :  7; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_out_img_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_step_hori_t
  * @address     0x00a0
  * @brief       scl upblur step horizontal
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_scaler_blur_step_hori : 18; /* RW, reset: 0x00000, scl upblur step horizontal */
        unsigned int reserved_0                       : 14; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_step_hori_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_step_vert_t
  * @address     0x00a4
  * @brief       scl upblur step vertical
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_scaler_blur_step_vert : 18; /* RW, reset: 0x00000, scl upblur step vertical */
        unsigned int reserved_0                       : 14; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_step_vert_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_en_t
  * @address     0x08c0
  * @brief       noise_blur enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_enable :  1; /* RW, reset: 0x0, noise blur enable signal */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_en_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_in_img_t
  * @address     0x08c8
  * @brief       noise blur input width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_input_width  : 12; /* RW, reset: 0x000, input image width */
        unsigned int noise_blur_input_height : 13; /* RW, reset: 0x0000, input image height */
        unsigned int reserved_0              :  7; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_in_img_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_mono_mode_t
  * @address     0x08cc
  * @brief       noise blur mono_mode cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_mono_mode :  1; /* RW, reset: 0x0, noise blur mono_mode cfg info, when it has a value of 0, y/u/v_gain is used for calculation, and vice versa, y_gain is used for calculation */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_mono_mode_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_gauss_mode_t
  * @address     0x08d0
  * @brief       noise blur gauss_mode cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_gauss_mode :  1; /* RW, reset: 0x1, noise blur gauss_mode cfg info, when its value is 1, the resulting random noise conforms to a Gaussian distribution, and vice versa, conforms to a uniform distribution */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_gauss_mode_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_init_seed_t
  * @address     0x08d4
  * @brief       noise blur init_seed cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_init_seed : 19; /* RW, reset: 0x00001, noise blur init_seed cfg info, initial input signals for shift and XOR operations */
        unsigned int reserved_0           : 13; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_init_seed_t;
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_grain_stre_t
  * @address     0x08d8
  * @brief       noise blur grain_strength cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_grain_strength :  3; /* RW, reset: 0x3, noise blur grain_strength cfg info */
        unsigned int reserved_0                : 29; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_grain_stre_t;

/*part 'BLUR_WEIGHT' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_blur_weight_0_t
  * @address     0x004c
  * @brief       blur input cfg array weight
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blur_array_weight_0 : 15; /* RW, reset: 0x0000, blur input cfg array weight, they are the coefficient values required for linear interpolation calculations */
        unsigned int reserved_0          : 17; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_blur_weight_0_t;
/*<-- part 'BLUR_WEIGHT' end*/

/*part 'SCL_LUT_COEF_3' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_lut_coef_3_0_t
  * @address     0x06a8
  * @brief       scl upblur array coef 03
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_array_coef_03_0 : 22; /* RW, reset: 0x000000, scl upblur array coef 03 LUT, the size is 22bits*128;\nThe data in the LUT is a signed number */
        unsigned int reserved_0                 : 10; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_lut_coef_3_0_t;
/*<-- part 'SCL_LUT_COEF_3' end*/

/*part 'SCL_LUT_COEF_2' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_lut_coef_2_0_t
  * @address     0x04a8
  * @brief       scl upblur array coef 02
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_array_coef_02_0 : 21; /* RW, reset: 0x000000, scl upblur array coef 02 LUT, the size is 21bits*128;\nThe data in the LUT is a unsigned number */
        unsigned int reserved_0                 : 11; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_lut_coef_2_0_t;
/*<-- part 'SCL_LUT_COEF_2' end*/

/*part 'NOISE_LUT_CR' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_lut_cr_0_t
  * @address     0x09dc
  * @brief       noise blur array_cr_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_array_cr_grain_control_0 :  8; /* RW, reset: 0xff, noise blur array_cr_grain_control cfg info LUT, the size is 8bits*32 */
        unsigned int reserved_0                          : 24; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_lut_cr_0_t;
/*<-- part 'NOISE_LUT_CR' end*/

/*part 'SCL_LUT_COEF_1' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_lut_coef_1_0_t
  * @address     0x02a8
  * @brief       scl upblur array coef 01
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_array_coef_01_0 : 21; /* RW, reset: 0x100000, scl upblur array coef 01 LUT, the size is 21bits*128;\nThe data in the LUT is a unsigned number */
        unsigned int reserved_0                 : 11; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_lut_coef_1_0_t;
/*<-- part 'SCL_LUT_COEF_1' end*/

/*part 'NOISE_LUT_CB' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_lut_cb_0_t
  * @address     0x095c
  * @brief       noise blur array_cb_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_array_cb_grain_control_0 :  8; /* RW, reset: 0xff, noise blur array_cb_grain_control cfg info LUT, the size is 8bits*32 */
        unsigned int reserved_0                          : 24; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_lut_cb_0_t;
/*<-- part 'NOISE_LUT_CB' end*/

/*part 'SCL_LUT_COEF_0' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_scl_lut_coef_0_0_t
  * @address     0x00a8
  * @brief       scl upblur array coef 00
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl_upblur_array_coef_00_0 : 22; /* RW, reset: 0x000000, scl upblur array coef 00 LUT, the size is 22bits*128;\nThe data in the LUT is a signed number */
        unsigned int reserved_0                 : 10; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_scl_lut_coef_0_0_t;
/*<-- part 'SCL_LUT_COEF_0' end*/

/*part 'NOISE_LUT_Y' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_noise_lut_y_0_t
  * @address     0x08dc
  * @brief       noise blur array_y_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noise_blur_array_y_grain_control_0 :  8; /* RW, reset: 0xff, noise blur array_y_grain_control cfg info LUT, the size is 8bits*32 */
        unsigned int reserved_0                         : 24; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_noise_lut_y_0_t;
/*<-- part 'NOISE_LUT_Y' end*/

/*part 'BLUR_OFFSET' start --> */
/**
  * @union       dpu_hw_blur_scl_wrapper_blur_offset_0_t
  * @address     0x0068
  * @brief       blur input cfg array offset
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blur_array_offset_0 : 16; /* RW, reset: 0x0000, blur input cfg array offset, they are the coefficient values required for linear interpolation calculations */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_hw_blur_scl_wrapper_blur_offset_0_t;
/*<-- part 'BLUR_OFFSET' end*/

#endif /* __DPU_HW_BLUR_SCL_WRAPPER_REGIF_H__ */
