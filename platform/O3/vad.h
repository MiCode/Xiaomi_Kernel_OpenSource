/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for vad
 *
 */

#ifndef __VAD_REGIF_H__
#define __VAD_REGIF_H__

#define VAD_SWITCH_CTRL           0x0000
#define VAD_SWITCH_CTRL_ENABLE_SWITCH_SHIFT                 0
#define VAD_SWITCH_CTRL_ENABLE_SWITCH_MASK                  0x00000001
#define VAD_SWITCH_CTRL_GMM_SWITCH_SHIFT                    4
#define VAD_SWITCH_CTRL_GMM_SWITCH_MASK                     0x00000010
#define VAD_SWITCH_CTRL_UPDATE_AGGMODE_SWITCH_SHIFT         8
#define VAD_SWITCH_CTRL_UPDATE_AGGMODE_SWITCH_MASK          0x00000100
#define VAD_SWITCH_CTRL_GMM_SMOOTH_SWITCH_SHIFT             12
#define VAD_SWITCH_CTRL_GMM_SMOOTH_SWITCH_MASK              0x00001000
#define VAD_SWITCH_CTRL_XCORR_SWITCH_SHIFT                  16
#define VAD_SWITCH_CTRL_XCORR_SWITCH_MASK                   0x00010000
#define VAD_SWITCH_CTRL_XCORR_SMOOTH_SWITCH_SHIFT           20
#define VAD_SWITCH_CTRL_XCORR_SMOOTH_SWITCH_MASK            0x00100000
#define VAD_SWITCH_CTRL_TOTAL_SMOOTH_SWITCH_SHIFT           24
#define VAD_SWITCH_CTRL_TOTAL_SMOOTH_SWITCH_MASK            0x01000000
#define VAD_GMM_DEFAULT_MODE      0x0004
#define VAD_GMM_DEFAULT_MODE_DEFAULT_AGG_MODE_SHIFT         0
#define VAD_GMM_DEFAULT_MODE_DEFAULT_AGG_MODE_MASK          0x00000003
#define VAD_GMM_NOISE_WEIGHT0     0x0008
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_0_SHIFT     0
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_0_MASK      0x0000007f
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_1_SHIFT     8
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_1_MASK      0x00007f00
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_2_SHIFT     16
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_2_MASK      0x007f0000
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_3_SHIFT     24
#define VAD_GMM_NOISE_WEIGHT0_NOISE_DATA_WEIGHT_3_MASK      0x7f000000
#define VAD_GMM_NOISE_WEIGHT1     0x000c
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_4_SHIFT     0
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_4_MASK      0x0000007f
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_5_SHIFT     8
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_5_MASK      0x00007f00
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_6_SHIFT     16
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_6_MASK      0x007f0000
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_7_SHIFT     24
#define VAD_GMM_NOISE_WEIGHT1_NOISE_DATA_WEIGHT_7_MASK      0x7f000000
#define VAD_GMM_NOISE_WEIGHT2     0x0010
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_8_SHIFT     0
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_8_MASK      0x0000007f
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_9_SHIFT     8
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_9_MASK      0x00007f00
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_10_SHIFT    16
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_10_MASK     0x007f0000
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_11_SHIFT    24
#define VAD_GMM_NOISE_WEIGHT2_NOISE_DATA_WEIGHT_11_MASK     0x7f000000
#define VAD_GMM_SPEECH_WEIGHT0    0x0014
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_0_SHIFT   0
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_0_MASK    0x0000007f
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_1_SHIFT   8
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_1_MASK    0x00007f00
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_2_SHIFT   16
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_2_MASK    0x007f0000
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_3_SHIFT   24
#define VAD_GMM_SPEECH_WEIGHT0_SPEECH_DATA_WEIGHT_3_MASK    0x7f000000
#define VAD_GMM_SPEECH_WEIGHT1    0x0018
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_4_SHIFT   0
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_4_MASK    0x0000007f
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_5_SHIFT   8
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_5_MASK    0x00007f00
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_6_SHIFT   16
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_6_MASK    0x007f0000
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_7_SHIFT   24
#define VAD_GMM_SPEECH_WEIGHT1_SPEECH_DATA_WEIGHT_7_MASK    0x7f000000
#define VAD_GMM_SPEECH_WEIGHT2    0x001c
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_8_SHIFT   0
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_8_MASK    0x0000007f
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_9_SHIFT   8
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_9_MASK    0x00007f00
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_10_SHIFT  16
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_10_MASK   0x007f0000
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_11_SHIFT  24
#define VAD_GMM_SPEECH_WEIGHT2_SPEECH_DATA_WEIGHT_11_MASK   0x7f000000
#define VAD_NOISE_MEAN_0          0x0020
#define VAD_NOISE_MEAN_0_NOISE_DATA_MEAN_0_SHIFT            0
#define VAD_NOISE_MEAN_0_NOISE_DATA_MEAN_0_MASK             0x00003fff
#define VAD_NOISE_MEAN_0_NOISE_DATA_MEAN_1_SHIFT            16
#define VAD_NOISE_MEAN_0_NOISE_DATA_MEAN_1_MASK             0x3fff0000
#define VAD_NOISE_MEAN_1          0x0024
#define VAD_NOISE_MEAN_1_NOISE_DATA_MEAN_2_SHIFT            0
#define VAD_NOISE_MEAN_1_NOISE_DATA_MEAN_2_MASK             0x00003fff
#define VAD_NOISE_MEAN_1_NOISE_DATA_MEAN_3_SHIFT            16
#define VAD_NOISE_MEAN_1_NOISE_DATA_MEAN_3_MASK             0x3fff0000
#define VAD_NOISE_MEAN_2          0x0028
#define VAD_NOISE_MEAN_2_NOISE_DATA_MEAN_4_SHIFT            0
#define VAD_NOISE_MEAN_2_NOISE_DATA_MEAN_4_MASK             0x00003fff
#define VAD_NOISE_MEAN_2_NOISE_DATA_MEAN_5_SHIFT            16
#define VAD_NOISE_MEAN_2_NOISE_DATA_MEAN_5_MASK             0x3fff0000
#define VAD_NOISE_MEAN_3          0x002c
#define VAD_NOISE_MEAN_3_NOISE_DATA_MEAN_6_SHIFT            0
#define VAD_NOISE_MEAN_3_NOISE_DATA_MEAN_6_MASK             0x00003fff
#define VAD_NOISE_MEAN_3_NOISE_DATA_MEAN_7_SHIFT            16
#define VAD_NOISE_MEAN_3_NOISE_DATA_MEAN_7_MASK             0x3fff0000
#define VAD_NOISE_MEAN_4          0x0030
#define VAD_NOISE_MEAN_4_NOISE_DATA_MEAN_8_SHIFT            0
#define VAD_NOISE_MEAN_4_NOISE_DATA_MEAN_8_MASK             0x00003fff
#define VAD_NOISE_MEAN_4_NOISE_DATA_MEAN_9_SHIFT            16
#define VAD_NOISE_MEAN_4_NOISE_DATA_MEAN_9_MASK             0x3fff0000
#define VAD_NOISE_MEAN_5          0x0034
#define VAD_NOISE_MEAN_5_NOISE_DATA_MEAN_10_SHIFT           0
#define VAD_NOISE_MEAN_5_NOISE_DATA_MEAN_10_MASK            0x00003fff
#define VAD_NOISE_MEAN_5_NOISE_DATA_MEAN_11_SHIFT           16
#define VAD_NOISE_MEAN_5_NOISE_DATA_MEAN_11_MASK            0x3fff0000
#define VAD_SPEECH_MEAN_0         0x0038
#define VAD_SPEECH_MEAN_0_SPEECH_DATA_MEAN_0_SHIFT          0
#define VAD_SPEECH_MEAN_0_SPEECH_DATA_MEAN_0_MASK           0x00003fff
#define VAD_SPEECH_MEAN_0_SPEECH_DATA_MEAN_1_SHIFT          16
#define VAD_SPEECH_MEAN_0_SPEECH_DATA_MEAN_1_MASK           0x3fff0000
#define VAD_SPEECH_MEAN_1         0x003c
#define VAD_SPEECH_MEAN_1_SPEECH_DATA_MEAN_2_SHIFT          0
#define VAD_SPEECH_MEAN_1_SPEECH_DATA_MEAN_2_MASK           0x00003fff
#define VAD_SPEECH_MEAN_1_SPEECH_DATA_MEAN_3_SHIFT          16
#define VAD_SPEECH_MEAN_1_SPEECH_DATA_MEAN_3_MASK           0x3fff0000
#define VAD_SPEECH_MEAN_2         0x0040
#define VAD_SPEECH_MEAN_2_SPEECH_DATA_MEAN_4_SHIFT          0
#define VAD_SPEECH_MEAN_2_SPEECH_DATA_MEAN_4_MASK           0x00003fff
#define VAD_SPEECH_MEAN_2_SPEECH_DATA_MEAN_5_SHIFT          16
#define VAD_SPEECH_MEAN_2_SPEECH_DATA_MEAN_5_MASK           0x3fff0000
#define VAD_SPEECH_MEAN_3         0x0044
#define VAD_SPEECH_MEAN_3_SPEECH_DATA_MEAN_6_SHIFT          0
#define VAD_SPEECH_MEAN_3_SPEECH_DATA_MEAN_6_MASK           0x00003fff
#define VAD_SPEECH_MEAN_3_SPEECH_DATA_MEAN_7_SHIFT          16
#define VAD_SPEECH_MEAN_3_SPEECH_DATA_MEAN_7_MASK           0x3fff0000
#define VAD_SPEECH_MEAN_4         0x0048
#define VAD_SPEECH_MEAN_4_SPEECH_DATA_MEAN_8_SHIFT          0
#define VAD_SPEECH_MEAN_4_SPEECH_DATA_MEAN_8_MASK           0x00003fff
#define VAD_SPEECH_MEAN_4_SPEECH_DATA_MEAN_9_SHIFT          16
#define VAD_SPEECH_MEAN_4_SPEECH_DATA_MEAN_9_MASK           0x3fff0000
#define VAD_SPEECH_MEAN_5         0x004c
#define VAD_SPEECH_MEAN_5_SPEECH_DATA_MEAN_10_SHIFT         0
#define VAD_SPEECH_MEAN_5_SPEECH_DATA_MEAN_10_MASK          0x00003fff
#define VAD_SPEECH_MEAN_5_SPEECH_DATA_MEAN_11_SHIFT         16
#define VAD_SPEECH_MEAN_5_SPEECH_DATA_MEAN_11_MASK          0x3fff0000
#define VAD_NOISE_STDS_0          0x0050
#define VAD_NOISE_STDS_0_NOISE_DATA_STDS_0_SHIFT            0
#define VAD_NOISE_STDS_0_NOISE_DATA_STDS_0_MASK             0x000007ff
#define VAD_NOISE_STDS_0_NOISE_DATA_STDS_1_SHIFT            16
#define VAD_NOISE_STDS_0_NOISE_DATA_STDS_1_MASK             0x07ff0000
#define VAD_NOISE_STDS_1          0x0054
#define VAD_NOISE_STDS_1_NOISE_DATA_STDS_2_SHIFT            0
#define VAD_NOISE_STDS_1_NOISE_DATA_STDS_2_MASK             0x000007ff
#define VAD_NOISE_STDS_1_NOISE_DATA_STDS_3_SHIFT            16
#define VAD_NOISE_STDS_1_NOISE_DATA_STDS_3_MASK             0x07ff0000
#define VAD_NOISE_STDS_2          0x0058
#define VAD_NOISE_STDS_2_NOISE_DATA_STDS_4_SHIFT            0
#define VAD_NOISE_STDS_2_NOISE_DATA_STDS_4_MASK             0x000007ff
#define VAD_NOISE_STDS_2_NOISE_DATA_STDS_5_SHIFT            16
#define VAD_NOISE_STDS_2_NOISE_DATA_STDS_5_MASK             0x07ff0000
#define VAD_NOISE_STDS_3          0x005c
#define VAD_NOISE_STDS_3_NOISE_DATA_STDS_6_SHIFT            0
#define VAD_NOISE_STDS_3_NOISE_DATA_STDS_6_MASK             0x000007ff
#define VAD_NOISE_STDS_3_NOISE_DATA_STDS_7_SHIFT            16
#define VAD_NOISE_STDS_3_NOISE_DATA_STDS_7_MASK             0x07ff0000
#define VAD_NOISE_STDS_4          0x0060
#define VAD_NOISE_STDS_4_NOISE_DATA_STDS_8_SHIFT            0
#define VAD_NOISE_STDS_4_NOISE_DATA_STDS_8_MASK             0x000007ff
#define VAD_NOISE_STDS_4_NOISE_DATA_STDS_9_SHIFT            16
#define VAD_NOISE_STDS_4_NOISE_DATA_STDS_9_MASK             0x07ff0000
#define VAD_NOISE_STDS_5          0x0064
#define VAD_NOISE_STDS_5_NOISE_DATA_STDS_10_SHIFT           0
#define VAD_NOISE_STDS_5_NOISE_DATA_STDS_10_MASK            0x000007ff
#define VAD_NOISE_STDS_5_NOISE_DATA_STDS_11_SHIFT           16
#define VAD_NOISE_STDS_5_NOISE_DATA_STDS_11_MASK            0x07ff0000
#define VAD_SPEECH_STDS_0         0x0068
#define VAD_SPEECH_STDS_0_SPEECH_DATA_STDS_0_SHIFT          0
#define VAD_SPEECH_STDS_0_SPEECH_DATA_STDS_0_MASK           0x000007ff
#define VAD_SPEECH_STDS_0_SPEECH_DATA_STDS_1_SHIFT          16
#define VAD_SPEECH_STDS_0_SPEECH_DATA_STDS_1_MASK           0x07ff0000
#define VAD_SPEECH_STDS_1         0x006c
#define VAD_SPEECH_STDS_1_SPEECH_DATA_STDS_2_SHIFT          0
#define VAD_SPEECH_STDS_1_SPEECH_DATA_STDS_2_MASK           0x000007ff
#define VAD_SPEECH_STDS_1_SPEECH_DATA_STDS_3_SHIFT          16
#define VAD_SPEECH_STDS_1_SPEECH_DATA_STDS_3_MASK           0x07ff0000
#define VAD_SPEECH_STDS_2         0x0070
#define VAD_SPEECH_STDS_2_SPEECH_DATA_STDS_4_SHIFT          0
#define VAD_SPEECH_STDS_2_SPEECH_DATA_STDS_4_MASK           0x000007ff
#define VAD_SPEECH_STDS_2_SPEECH_DATA_STDS_5_SHIFT          16
#define VAD_SPEECH_STDS_2_SPEECH_DATA_STDS_5_MASK           0x07ff0000
#define VAD_SPEECH_STDS_3         0x0074
#define VAD_SPEECH_STDS_3_SPEECH_DATA_STDS_6_SHIFT          0
#define VAD_SPEECH_STDS_3_SPEECH_DATA_STDS_6_MASK           0x000007ff
#define VAD_SPEECH_STDS_3_SPEECH_DATA_STDS_7_SHIFT          16
#define VAD_SPEECH_STDS_3_SPEECH_DATA_STDS_7_MASK           0x07ff0000
#define VAD_SPEECH_STDS_4         0x0078
#define VAD_SPEECH_STDS_4_SPEECH_DATA_STDS_8_SHIFT          0
#define VAD_SPEECH_STDS_4_SPEECH_DATA_STDS_8_MASK           0x000007ff
#define VAD_SPEECH_STDS_4_SPEECH_DATA_STDS_9_SHIFT          16
#define VAD_SPEECH_STDS_4_SPEECH_DATA_STDS_9_MASK           0x07ff0000
#define VAD_SPEECH_STDS_5         0x007c
#define VAD_SPEECH_STDS_5_SPEECH_DATA_STDS_10_SHIFT         0
#define VAD_SPEECH_STDS_5_SPEECH_DATA_STDS_10_MASK          0x000007ff
#define VAD_SPEECH_STDS_5_SPEECH_DATA_STDS_11_SHIFT         16
#define VAD_SPEECH_STDS_5_SPEECH_DATA_STDS_11_MASK          0x07ff0000
#define VAD_MINIMUM_DIFF_0        0x0080
#define VAD_MINIMUM_DIFF_0_MINIMUM_DIFF_0_SHIFT             0
#define VAD_MINIMUM_DIFF_0_MINIMUM_DIFF_0_MASK              0x000003ff
#define VAD_MINIMUM_DIFF_0_MINIMUM_DIFF_1_SHIFT             16
#define VAD_MINIMUM_DIFF_0_MINIMUM_DIFF_1_MASK              0x03ff0000
#define VAD_MINIMUM_DIFF_1        0x0084
#define VAD_MINIMUM_DIFF_1_MINIMUM_DIFF_2_SHIFT             0
#define VAD_MINIMUM_DIFF_1_MINIMUM_DIFF_2_MASK              0x000003ff
#define VAD_MINIMUM_DIFF_1_MINIMUM_DIFF_3_SHIFT             16
#define VAD_MINIMUM_DIFF_1_MINIMUM_DIFF_3_MASK              0x03ff0000
#define VAD_MINIMUM_DIFF_2        0x0088
#define VAD_MINIMUM_DIFF_2_MINIMUM_DIFF_4_SHIFT             0
#define VAD_MINIMUM_DIFF_2_MINIMUM_DIFF_4_MASK              0x000003ff
#define VAD_MINIMUM_DIFF_2_MINIMUM_DIFF_5_SHIFT             16
#define VAD_MINIMUM_DIFF_2_MINIMUM_DIFF_5_MASK              0x03ff0000
#define VAD_MAXIMUM_SPEECH_0      0x008c
#define VAD_MAXIMUM_SPEECH_0_MAXIMUM_SPEECH_0_SHIFT         0
#define VAD_MAXIMUM_SPEECH_0_MAXIMUM_SPEECH_0_MASK          0x00003fff
#define VAD_MAXIMUM_SPEECH_0_MAXIMUM_SPEECH_1_SHIFT         16
#define VAD_MAXIMUM_SPEECH_0_MAXIMUM_SPEECH_1_MASK          0x3fff0000
#define VAD_MAXIMUM_SPEECH_1      0x0090
#define VAD_MAXIMUM_SPEECH_1_MAXIMUM_SPEECH_2_SHIFT         0
#define VAD_MAXIMUM_SPEECH_1_MAXIMUM_SPEECH_2_MASK          0x00003fff
#define VAD_MAXIMUM_SPEECH_1_MAXIMUM_SPEECH_3_SHIFT         16
#define VAD_MAXIMUM_SPEECH_1_MAXIMUM_SPEECH_3_MASK          0x3fff0000
#define VAD_MAXIMUM_SPEECH_2      0x0094
#define VAD_MAXIMUM_SPEECH_2_MAXIMUM_SPEECH_4_SHIFT         0
#define VAD_MAXIMUM_SPEECH_2_MAXIMUM_SPEECH_4_MASK          0x00003fff
#define VAD_MAXIMUM_SPEECH_2_MAXIMUM_SPEECH_5_SHIFT         16
#define VAD_MAXIMUM_SPEECH_2_MAXIMUM_SPEECH_5_MASK          0x3fff0000
#define VAD_MAXIMUM_NOISE_0       0x0098
#define VAD_MAXIMUM_NOISE_0_MAXIMUM_NOISE_0_SHIFT           0
#define VAD_MAXIMUM_NOISE_0_MAXIMUM_NOISE_0_MASK            0x00003fff
#define VAD_MAXIMUM_NOISE_0_MAXIMUM_NOISE_1_SHIFT           16
#define VAD_MAXIMUM_NOISE_0_MAXIMUM_NOISE_1_MASK            0x3fff0000
#define VAD_MAXIMUM_NOISE_1       0x009c
#define VAD_MAXIMUM_NOISE_1_MAXIMUM_NOISE_2_SHIFT           0
#define VAD_MAXIMUM_NOISE_1_MAXIMUM_NOISE_2_MASK            0x00003fff
#define VAD_MAXIMUM_NOISE_1_MAXIMUM_NOISE_3_SHIFT           16
#define VAD_MAXIMUM_NOISE_1_MAXIMUM_NOISE_3_MASK            0x3fff0000
#define VAD_MAXIMUM_NOISE_2       0x00a0
#define VAD_MAXIMUM_NOISE_2_MAXIMUM_NOISE_4_SHIFT           0
#define VAD_MAXIMUM_NOISE_2_MAXIMUM_NOISE_4_MASK            0x00003fff
#define VAD_MAXIMUM_NOISE_2_MAXIMUM_NOISE_5_SHIFT           16
#define VAD_MAXIMUM_NOISE_2_MAXIMUM_NOISE_5_MASK            0x3fff0000
#define VAD_MINIMUM_MEAN          0x00a4
#define VAD_MINIMUM_MEAN_MINIMUM_MEAN_0_SHIFT               0
#define VAD_MINIMUM_MEAN_MINIMUM_MEAN_0_MASK                0x000003ff
#define VAD_MINIMUM_MEAN_MINIMUM_MEAN_1_SHIFT               16
#define VAD_MINIMUM_MEAN_MINIMUM_MEAN_1_MASK                0x03ff0000
#define VAD_OFFSET_VECTOR_0       0x00a8
#define VAD_OFFSET_VECTOR_0_OFFSET_VECTOR_0_SHIFT           0
#define VAD_OFFSET_VECTOR_0_OFFSET_VECTOR_0_MASK            0x000001ff
#define VAD_OFFSET_VECTOR_0_OFFSET_VECTOR_1_SHIFT           16
#define VAD_OFFSET_VECTOR_0_OFFSET_VECTOR_1_MASK            0x01ff0000
#define VAD_OFFSET_VECTOR_1       0x00ac
#define VAD_OFFSET_VECTOR_1_OFFSET_VECTOR_2_SHIFT           0
#define VAD_OFFSET_VECTOR_1_OFFSET_VECTOR_2_MASK            0x000001ff
#define VAD_OFFSET_VECTOR_1_OFFSET_VECTOR_3_SHIFT           16
#define VAD_OFFSET_VECTOR_1_OFFSET_VECTOR_3_MASK            0x01ff0000
#define VAD_OFFSET_VECTOR_2       0x00b0
#define VAD_OFFSET_VECTOR_2_OFFSET_VECTOR_4_SHIFT           0
#define VAD_OFFSET_VECTOR_2_OFFSET_VECTOR_4_MASK            0x000001ff
#define VAD_OFFSET_VECTOR_2_OFFSET_VECTOR_5_SHIFT           16
#define VAD_OFFSET_VECTOR_2_OFFSET_VECTOR_5_MASK            0x01ff0000
#define VAD_MINSTD_ENERGY         0x00b4
#define VAD_MINSTD_ENERGY_GAUSSIAN_MIN_STD_SHIFT            0
#define VAD_MINSTD_ENERGY_GAUSSIAN_MIN_STD_MASK             0x000001ff
#define VAD_MINSTD_ENERGY_MIN_ENERGY_SHIFT                  16
#define VAD_MINSTD_ENERGY_MIN_ENERGY_MASK                   0x03ff0000
#define VAD_MAX_COUNT             0x00b8
#define VAD_MAX_COUNT_MAX_COUNT_SHIFT                       0
#define VAD_MAX_COUNT_MAX_COUNT_MASK                        0x000003ff
#define VAD_LOCAL_SUM_THR         0x00bc
#define VAD_LOCAL_SUM_THR_LOCAL_SUM_THR_SHIFT               0
#define VAD_LOCAL_SUM_THR_LOCAL_SUM_THR_MASK                0x0000001f
#define VAD_AGGMODE_THR_0         0x00c0
#define VAD_AGGMODE_THR_0_TOTAL_NOISE_MEAN_THR_0_SHIFT      0
#define VAD_AGGMODE_THR_0_TOTAL_NOISE_MEAN_THR_0_MASK       0x000fffff
#define VAD_AGGMODE_THR_1         0x00c4
#define VAD_AGGMODE_THR_1_TOTAL_NOISE_MEAN_THR_1_SHIFT      0
#define VAD_AGGMODE_THR_1_TOTAL_NOISE_MEAN_THR_1_MASK       0x000fffff
#define VAD_AGGMODE_THR_2         0x00c8
#define VAD_AGGMODE_THR_2_TOTAL_NOISE_MEAN_THR_2_SHIFT      0
#define VAD_AGGMODE_THR_2_TOTAL_NOISE_MEAN_THR_2_MASK       0x000fffff
#define VAD_GMM_SPEECH_FRAMES     0x00cc
#define VAD_GMM_SPEECH_FRAMES_GMM_SPEECH_FRAMES_PLUS_SHIFT  0
#define VAD_GMM_SPEECH_FRAMES_GMM_SPEECH_FRAMES_PLUS_MASK   0x0000001f
#define VAD_GMM_SPEECH_FRAMES_GMM_SPEECH_FRAMES_MEDIUM_SHIFT 8
#define VAD_GMM_SPEECH_FRAMES_GMM_SPEECH_FRAMES_MEDIUM_MASK  0x00001f00
#define VAD_OVER_HANG_MAX1        0x00d0
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH0_SHIFT         0
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH0_MASK          0x0000003f
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH1_SHIFT         8
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH1_MASK          0x00003f00
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH2_SHIFT         16
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH2_MASK          0x003f0000
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH3_SHIFT         24
#define VAD_OVER_HANG_MAX1_OVER_HANG_MAX1_TH3_MASK          0x3f000000
#define VAD_OVER_HANG_MAX2        0x00d4
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH0_SHIFT         0
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH0_MASK          0x0000003f
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH1_SHIFT         8
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH1_MASK          0x00003f00
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH2_SHIFT         16
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH2_MASK          0x003f0000
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH3_SHIFT         24
#define VAD_OVER_HANG_MAX2_OVER_HANG_MAX2_TH3_MASK          0x3f000000
#define VAD_LOCAL_THRESHOLD       0x00d8
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH0_SHIFT       0
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH0_MASK        0x0000007f
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH1_SHIFT       8
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH1_MASK        0x00007f00
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH2_SHIFT       16
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH2_MASK        0x007f0000
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH3_SHIFT       24
#define VAD_LOCAL_THRESHOLD_LOCAL_THRESHOLD_TH3_MASK        0x7f000000
#define VAD_GLOBAL_THRESHOLD1     0x00dc
#define VAD_GLOBAL_THRESHOLD1_GLOBAL_THRESHOLD_TH0_SHIFT    0
#define VAD_GLOBAL_THRESHOLD1_GLOBAL_THRESHOLD_TH0_MASK     0x00000fff
#define VAD_GLOBAL_THRESHOLD1_GLOBAL_THRESHOLD_TH1_SHIFT    16
#define VAD_GLOBAL_THRESHOLD1_GLOBAL_THRESHOLD_TH1_MASK     0x0fff0000
#define VAD_GLOBAL_THRESHOLD2     0x00e0
#define VAD_GLOBAL_THRESHOLD2_GLOBAL_THRESHOLD_TH2_SHIFT    0
#define VAD_GLOBAL_THRESHOLD2_GLOBAL_THRESHOLD_TH2_MASK     0x00000fff
#define VAD_GLOBAL_THRESHOLD2_GLOBAL_THRESHOLD_TH3_SHIFT    16
#define VAD_GLOBAL_THRESHOLD2_GLOBAL_THRESHOLD_TH3_MASK     0x0fff0000
#define VAD_XCORR_MODE_TIME       0x00e4
#define VAD_XCORR_MODE_TIME_XCORR_MODE_TIME_SHIFT           0
#define VAD_XCORR_MODE_TIME_XCORR_MODE_TIME_MASK            0x00000001
#define VAD_XCORR_RATIO           0x00e8
#define VAD_XCORR_RATIO_NOISE_ENERGY_RATIO_SHIFT            0
#define VAD_XCORR_RATIO_NOISE_ENERGY_RATIO_MASK             0x000003ff
#define VAD_XCORR_RATIO_NOISE_XCORR_RATIO_SHIFT             16
#define VAD_XCORR_RATIO_NOISE_XCORR_RATIO_MASK              0x03ff0000
#define VAD_XCORR_FORGET_PARR     0x00ec
#define VAD_XCORR_FORGET_PARR_INITIAL_ENERGY_SM_SHIFT       0
#define VAD_XCORR_FORGET_PARR_INITIAL_ENERGY_SM_MASK        0x0000001f
#define VAD_XCORR_FORGET_PARR_INITIAL_XCORR_SM_SHIFT        8
#define VAD_XCORR_FORGET_PARR_INITIAL_XCORR_SM_MASK         0x00001f00
#define VAD_XCORR_FORGET_PARR_TEMP_ENERGY_SM_SHIFT          16
#define VAD_XCORR_FORGET_PARR_TEMP_ENERGY_SM_MASK           0x001f0000
#define VAD_XCORR_FORGET_PARR_TEMP_XCORR_SM_SHIFT           24
#define VAD_XCORR_FORGET_PARR_TEMP_XCORR_SM_MASK            0x1f000000
#define VAD_XCORR_THR_0           0x00f0
#define VAD_XCORR_THR_0_XCORR_THR_0_SHIFT                   0
#define VAD_XCORR_THR_0_XCORR_THR_0_MASK                    0x07ffffff
#define VAD_XCORR_THR_1           0x00f4
#define VAD_XCORR_THR_1_XCORR_THR_1_SHIFT                   0
#define VAD_XCORR_THR_1_XCORR_THR_1_MASK                    0x07ffffff
#define VAD_XCORR_EN_THR_0        0x00f8
#define VAD_XCORR_EN_THR_0_XCORR_EN_THR_0_SHIFT             0
#define VAD_XCORR_EN_THR_0_XCORR_EN_THR_0_MASK              0x07ffffff
#define VAD_XCORR_EN_THR_1        0x00fc
#define VAD_XCORR_EN_THR_1_XCORR_EN_THR_1_SHIFT             0
#define VAD_XCORR_EN_THR_1_XCORR_EN_THR_1_MASK              0x07ffffff
#define VAD_INIT_NOISE_ENERGY     0x0100
#define VAD_INIT_NOISE_ENERGY_NOISE_LONGTERM_SHIFT          0
#define VAD_INIT_NOISE_ENERGY_NOISE_LONGTERM_MASK           0x07ffffff
#define VAD_XCORR_POST_PROC       0x0104
#define VAD_XCORR_POST_PROC_SPEECH_FRAME_PLUS_SHIFT         0
#define VAD_XCORR_POST_PROC_SPEECH_FRAME_PLUS_MASK          0x0000001f
#define VAD_XCORR_POST_PROC_SPEECH_FRAME_MEDIUM_SHIFT       8
#define VAD_XCORR_POST_PROC_SPEECH_FRAME_MEDIUM_MASK        0x00000f00
#define VAD_XCORR_POST_PROC_OVERHANG_PLUS_SHIFT             12
#define VAD_XCORR_POST_PROC_OVERHANG_PLUS_MASK              0x0003f000
#define VAD_XCORR_POST_PROC_OVERHANG_MEDIUM_SHIFT           20
#define VAD_XCORR_POST_PROC_OVERHANG_MEDIUM_MASK            0x01f00000
#define VAD_TOTAL_SMOOTH          0x0108
#define VAD_TOTAL_SMOOTH_CONSEC_MIN_SHIFT                   0
#define VAD_TOTAL_SMOOTH_CONSEC_MIN_MASK                    0x0000000f
#define VAD_TOTAL_SMOOTH_DYNAMIC_BUFFER_SHIFT               8
#define VAD_TOTAL_SMOOTH_DYNAMIC_BUFFER_MASK                0x00000f00
#define VAD_TOTAL_SMOOTH_OUTPUT_GAP_SHIFT                   12
#define VAD_TOTAL_SMOOTH_OUTPUT_GAP_MASK                    0x0000f000
#define VAD_TOTAL_SMOOTH_GAIN_SHIFT                         16
#define VAD_TOTAL_SMOOTH_GAIN_MASK                          0x001f0000
#define VAD_TOP_SEL               0x010c
#define VAD_TOP_SEL_PDM_I2S_SEL_SHIFT                       0
#define VAD_TOP_SEL_PDM_I2S_SEL_MASK                        0x00000001
#define VAD_TOP_SEL_L_R_SEL_SHIFT                           1
#define VAD_TOP_SEL_L_R_SEL_MASK                            0x00000002
#define VAD_TOP_SEL_FIFO_SD_SEL_SHIFT                       2
#define VAD_TOP_SEL_FIFO_SD_SEL_MASK                        0x00000004
#define VAD_TOP_SEL_ITR_MODE_SHIFT                          3
#define VAD_TOP_SEL_ITR_MODE_MASK                           0x00000008
#define VAD_PDM                   0x0110
#define VAD_PDM_PDM_DEC_MODE_SHIFT                          0
#define VAD_PDM_PDM_DEC_MODE_MASK                           0x00000007
#define VAD_PDM_PDM_GAIN_SHIFT                              3
#define VAD_PDM_PDM_GAIN_MASK                               0x00000038
#define VAD_PDM_PDM_UX_SWAP_SHIFT                           6
#define VAD_PDM_PDM_UX_SWAP_MASK                            0x000000c0
#define VAD_FIFO_AL_ITR           0x0114
#define VAD_FIFO_AL_ITR_FIFO_AE_LVL_SHIFT                   0
#define VAD_FIFO_AL_ITR_FIFO_AE_LVL_MASK                    0x00001fff
#define VAD_FIFO_AL_ITR_FIFO_AF_LVL_SHIFT                   16
#define VAD_FIFO_AL_ITR_FIFO_AF_LVL_MASK                    0x1fff0000
#define VAD_INTR_CLR              0x0118
#define VAD_INTR_CLR_ADSP_ITR_CLR_SHIFT                     0
#define VAD_INTR_CLR_LPCR_ITR_CLR_SHIFT                     1
#define VAD_INTR_CLR_FIFO_ITR_MASK_SHIFT                    2
#define VAD_INTR_CLR_FIFO_ITR_MASK_MASK                     0x0000003c
#define VAD_INTR_CLR_FLAG_ITR_MASK_SHIFT                    6
#define VAD_INTR_CLR_FLAG_ITR_MASK_MASK                     0x00000040
#define VAD_FIFO_PTR              0x011c
#define VAD_FIFO_PTR_FIFO_W_PTR_SHIFT                       0
#define VAD_FIFO_PTR_FIFO_W_PTR_MASK                        0x00001fff
#define VAD_FIFO_PTR_FIFO_R_PTR_SHIFT                       16
#define VAD_FIFO_PTR_FIFO_R_PTR_MASK                        0x1fff0000
#define VAD_DATA_CNT              0x0120
#define VAD_FIFO_DATA             0x0124
#define VAD_FIFO_STATE            0x0128
#define VAD_FIFO_STATE_FLAG_SHIFT                           0
#define VAD_FIFO_STATE_FLAG_MASK                            0x00000001
#define VAD_FIFO_STATE_FIFO_STATE_SHIFT                     4
#define VAD_FIFO_STATE_FIFO_STATE_MASK                      0x000000f0
#define VAD_FIFO_STATE_FIFO_ERR_STATUS_SHIFT                8
#define VAD_FIFO_STATE_FIFO_ERR_STATUS_MASK                 0x00000300
#define VAD_FLAG_ITR_CTRL         0x0118
#define VAD_FLAG_ITR_CTRL_LPCR_ITR_CLR_SHIFT                1

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_enable_switch     :  1;
        unsigned int reserved_0            :  3;
        unsigned int gmm_switch            :  1;
        unsigned int reserved_1            :  3;
        unsigned int update_aggmode_switch :  1;
        unsigned int reserved_2            :  3;
        unsigned int gmm_smooth_switch     :  1;
        unsigned int reserved_3            :  3;
        unsigned int xcorr_switch          :  1;
        unsigned int reserved_4            :  3;
        unsigned int xcorr_smooth_switch   :  1;
        unsigned int reserved_5            :  3;
        unsigned int total_smooth_switch   :  1;
        unsigned int reserved_6            :  7;
    } reg;
} vad_switch_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int default_agg_mode :  2;
        unsigned int reserved_0       : 30;
    } reg;
} vad_gmm_default_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_weight_0 :  7;
        unsigned int reserved_0          :  1;
        unsigned int noise_data_weight_1 :  7;
        unsigned int reserved_1          :  1;
        unsigned int noise_data_weight_2 :  7;
        unsigned int reserved_2          :  1;
        unsigned int noise_data_weight_3 :  7;
        unsigned int reserved_3          :  1;
    } reg;
} vad_gmm_noise_weight0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_weight_4 :  7;
        unsigned int reserved_0          :  1;
        unsigned int noise_data_weight_5 :  7;
        unsigned int reserved_1          :  1;
        unsigned int noise_data_weight_6 :  7;
        unsigned int reserved_2          :  1;
        unsigned int noise_data_weight_7 :  7;
        unsigned int reserved_3          :  1;
    } reg;
} vad_gmm_noise_weight1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_weight_8  :  7;
        unsigned int reserved_0           :  1;
        unsigned int noise_data_weight_9  :  7;
        unsigned int reserved_1           :  1;
        unsigned int noise_data_weight_10 :  7;
        unsigned int reserved_2           :  1;
        unsigned int noise_data_weight_11 :  7;
        unsigned int reserved_3           :  1;
    } reg;
} vad_gmm_noise_weight2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_weight_0 :  7;
        unsigned int reserved_0           :  1;
        unsigned int speech_data_weight_1 :  7;
        unsigned int reserved_1           :  1;
        unsigned int speech_data_weight_2 :  7;
        unsigned int reserved_2           :  1;
        unsigned int speech_data_weight_3 :  7;
        unsigned int reserved_3           :  1;
    } reg;
} vad_gmm_speech_weight0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_weight_4 :  7;
        unsigned int reserved_0           :  1;
        unsigned int speech_data_weight_5 :  7;
        unsigned int reserved_1           :  1;
        unsigned int speech_data_weight_6 :  7;
        unsigned int reserved_2           :  1;
        unsigned int speech_data_weight_7 :  7;
        unsigned int reserved_3           :  1;
    } reg;
} vad_gmm_speech_weight1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_weight_8  :  7;
        unsigned int reserved_0            :  1;
        unsigned int speech_data_weight_9  :  7;
        unsigned int reserved_1            :  1;
        unsigned int speech_data_weight_10 :  7;
        unsigned int reserved_2            :  1;
        unsigned int speech_data_weight_11 :  7;
        unsigned int reserved_3            :  1;
    } reg;
} vad_gmm_speech_weight2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_0 : 14;
        unsigned int reserved_0        :  2;
        unsigned int noise_data_mean_1 : 14;
        unsigned int reserved_1        :  2;
    } reg;
} vad_noise_mean_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_2 : 14;
        unsigned int reserved_0        :  2;
        unsigned int noise_data_mean_3 : 14;
        unsigned int reserved_1        :  2;
    } reg;
} vad_noise_mean_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_4 : 14;
        unsigned int reserved_0        :  2;
        unsigned int noise_data_mean_5 : 14;
        unsigned int reserved_1        :  2;
    } reg;
} vad_noise_mean_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_6 : 14;
        unsigned int reserved_0        :  2;
        unsigned int noise_data_mean_7 : 14;
        unsigned int reserved_1        :  2;
    } reg;
} vad_noise_mean_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_8 : 14;
        unsigned int reserved_0        :  2;
        unsigned int noise_data_mean_9 : 14;
        unsigned int reserved_1        :  2;
    } reg;
} vad_noise_mean_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_mean_10 : 14;
        unsigned int reserved_0         :  2;
        unsigned int noise_data_mean_11 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_noise_mean_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_0 : 14;
        unsigned int reserved_0         :  2;
        unsigned int speech_data_mean_1 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_speech_mean_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_2 : 14;
        unsigned int reserved_0         :  2;
        unsigned int speech_data_mean_3 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_speech_mean_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_4 : 14;
        unsigned int reserved_0         :  2;
        unsigned int speech_data_mean_5 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_speech_mean_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_6 : 14;
        unsigned int reserved_0         :  2;
        unsigned int speech_data_mean_7 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_speech_mean_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_8 : 14;
        unsigned int reserved_0         :  2;
        unsigned int speech_data_mean_9 : 14;
        unsigned int reserved_1         :  2;
    } reg;
} vad_speech_mean_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_mean_10 : 14;
        unsigned int reserved_0          :  2;
        unsigned int speech_data_mean_11 : 14;
        unsigned int reserved_1          :  2;
    } reg;
} vad_speech_mean_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_0 : 11;
        unsigned int reserved_0        :  5;
        unsigned int noise_data_stds_1 : 11;
        unsigned int reserved_1        :  5;
    } reg;
} vad_noise_stds_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_2 : 11;
        unsigned int reserved_0        :  5;
        unsigned int noise_data_stds_3 : 11;
        unsigned int reserved_1        :  5;
    } reg;
} vad_noise_stds_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_4 : 11;
        unsigned int reserved_0        :  5;
        unsigned int noise_data_stds_5 : 11;
        unsigned int reserved_1        :  5;
    } reg;
} vad_noise_stds_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_6 : 11;
        unsigned int reserved_0        :  5;
        unsigned int noise_data_stds_7 : 11;
        unsigned int reserved_1        :  5;
    } reg;
} vad_noise_stds_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_8 : 11;
        unsigned int reserved_0        :  5;
        unsigned int noise_data_stds_9 : 11;
        unsigned int reserved_1        :  5;
    } reg;
} vad_noise_stds_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_data_stds_10 : 11;
        unsigned int reserved_0         :  5;
        unsigned int noise_data_stds_11 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_noise_stds_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_0 : 11;
        unsigned int reserved_0         :  5;
        unsigned int speech_data_stds_1 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_speech_stds_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_2 : 11;
        unsigned int reserved_0         :  5;
        unsigned int speech_data_stds_3 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_speech_stds_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_4 : 11;
        unsigned int reserved_0         :  5;
        unsigned int speech_data_stds_5 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_speech_stds_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_6 : 11;
        unsigned int reserved_0         :  5;
        unsigned int speech_data_stds_7 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_speech_stds_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_8 : 11;
        unsigned int reserved_0         :  5;
        unsigned int speech_data_stds_9 : 11;
        unsigned int reserved_1         :  5;
    } reg;
} vad_speech_stds_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_data_stds_10 : 11;
        unsigned int reserved_0          :  5;
        unsigned int speech_data_stds_11 : 11;
        unsigned int reserved_1          :  5;
    } reg;
} vad_speech_stds_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int minimum_diff_0 : 10;
        unsigned int reserved_0     :  6;
        unsigned int minimum_diff_1 : 10;
        unsigned int reserved_1     :  6;
    } reg;
} vad_minimum_diff_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int minimum_diff_2 : 10;
        unsigned int reserved_0     :  6;
        unsigned int minimum_diff_3 : 10;
        unsigned int reserved_1     :  6;
    } reg;
} vad_minimum_diff_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int minimum_diff_4 : 10;
        unsigned int reserved_0     :  6;
        unsigned int minimum_diff_5 : 10;
        unsigned int reserved_1     :  6;
    } reg;
} vad_minimum_diff_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_speech_0 : 14;
        unsigned int reserved_0       :  2;
        unsigned int maximum_speech_1 : 14;
        unsigned int reserved_1       :  2;
    } reg;
} vad_maximum_speech_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_speech_2 : 14;
        unsigned int reserved_0       :  2;
        unsigned int maximum_speech_3 : 14;
        unsigned int reserved_1       :  2;
    } reg;
} vad_maximum_speech_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_speech_4 : 14;
        unsigned int reserved_0       :  2;
        unsigned int maximum_speech_5 : 14;
        unsigned int reserved_1       :  2;
    } reg;
} vad_maximum_speech_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_noise_0 : 14;
        unsigned int reserved_0      :  2;
        unsigned int maximum_noise_1 : 14;
        unsigned int reserved_1      :  2;
    } reg;
} vad_maximum_noise_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_noise_2 : 14;
        unsigned int reserved_0      :  2;
        unsigned int maximum_noise_3 : 14;
        unsigned int reserved_1      :  2;
    } reg;
} vad_maximum_noise_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int maximum_noise_4 : 14;
        unsigned int reserved_0      :  2;
        unsigned int maximum_noise_5 : 14;
        unsigned int reserved_1      :  2;
    } reg;
} vad_maximum_noise_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int minimum_mean_0 : 10;
        unsigned int reserved_0     :  6;
        unsigned int minimum_mean_1 : 10;
        unsigned int reserved_1     :  6;
    } reg;
} vad_minimum_mean_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int offset_vector_0 :  9;
        unsigned int reserved_0      :  7;
        unsigned int offset_vector_1 :  9;
        unsigned int reserved_1      :  7;
    } reg;
} vad_offset_vector_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int offset_vector_2 :  9;
        unsigned int reserved_0      :  7;
        unsigned int offset_vector_3 :  9;
        unsigned int reserved_1      :  7;
    } reg;
} vad_offset_vector_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int offset_vector_4 :  9;
        unsigned int reserved_0      :  7;
        unsigned int offset_vector_5 :  9;
        unsigned int reserved_1      :  7;
    } reg;
} vad_offset_vector_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gaussian_min_std :  9;
        unsigned int reserved_0       :  7;
        unsigned int min_energy       : 10;
        unsigned int reserved_1       :  6;
    } reg;
} vad_minstd_energy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int max_count  : 10;
        unsigned int reserved_0 : 22;
    } reg;
} vad_max_count_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int local_sum_thr :  5;
        unsigned int reserved_0    : 27;
    } reg;
} vad_local_sum_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int total_noise_mean_thr_0 : 20;
        unsigned int reserved_0             : 12;
    } reg;
} vad_aggmode_thr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int total_noise_mean_thr_1 : 20;
        unsigned int reserved_0             : 12;
    } reg;
} vad_aggmode_thr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int total_noise_mean_thr_2 : 20;
        unsigned int reserved_0             : 12;
    } reg;
} vad_aggmode_thr_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gmm_speech_frames_plus   :  5;
        unsigned int reserved_0               :  3;
        unsigned int gmm_speech_frames_medium :  5;
        unsigned int reserved_1               : 19;
    } reg;
} vad_gmm_speech_frames_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int over_hang_max1_th0 :  6;
        unsigned int reserved_0         :  2;
        unsigned int over_hang_max1_th1 :  6;
        unsigned int reserved_1         :  2;
        unsigned int over_hang_max1_th2 :  6;
        unsigned int reserved_2         :  2;
        unsigned int over_hang_max1_th3 :  6;
        unsigned int reserved_3         :  2;
    } reg;
} vad_over_hang_max1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int over_hang_max2_th0 :  6;
        unsigned int reserved_0         :  2;
        unsigned int over_hang_max2_th1 :  6;
        unsigned int reserved_1         :  2;
        unsigned int over_hang_max2_th2 :  6;
        unsigned int reserved_2         :  2;
        unsigned int over_hang_max2_th3 :  6;
        unsigned int reserved_3         :  2;
    } reg;
} vad_over_hang_max2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int local_threshold_th0 :  7;
        unsigned int reserved_0          :  1;
        unsigned int local_threshold_th1 :  7;
        unsigned int reserved_1          :  1;
        unsigned int local_threshold_th2 :  7;
        unsigned int reserved_2          :  1;
        unsigned int local_threshold_th3 :  7;
        unsigned int reserved_3          :  1;
    } reg;
} vad_local_threshold_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int global_threshold_th0 : 12;
        unsigned int reserved_0           :  4;
        unsigned int global_threshold_th1 : 12;
        unsigned int reserved_1           :  4;
    } reg;
} vad_global_threshold1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int global_threshold_th2 : 12;
        unsigned int reserved_0           :  4;
        unsigned int global_threshold_th3 : 12;
        unsigned int reserved_1           :  4;
    } reg;
} vad_global_threshold2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xcorr_mode_time :  1;
        unsigned int reserved_0      : 31;
    } reg;
} vad_xcorr_mode_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_energy_ratio : 10;
        unsigned int reserved_0         :  6;
        unsigned int noise_xcorr_ratio  : 10;
        unsigned int reserved_1         :  6;
    } reg;
} vad_xcorr_ratio_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int initial_energy_sm :  5;
        unsigned int reserved_0        :  3;
        unsigned int initial_xcorr_sm  :  5;
        unsigned int reserved_1        :  3;
        unsigned int temp_energy_sm    :  5;
        unsigned int reserved_2        :  3;
        unsigned int temp_xcorr_sm     :  5;
        unsigned int reserved_3        :  3;
    } reg;
} vad_xcorr_forget_parr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xcorr_thr_0 : 27;
        unsigned int reserved_0  :  5;
    } reg;
} vad_xcorr_thr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xcorr_thr_1 : 27;
        unsigned int reserved_0  :  5;
    } reg;
} vad_xcorr_thr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xcorr_en_thr_0 : 27;
        unsigned int reserved_0     :  5;
    } reg;
} vad_xcorr_en_thr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xcorr_en_thr_1 : 27;
        unsigned int reserved_0     :  5;
    } reg;
} vad_xcorr_en_thr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int noise_longterm : 27;
        unsigned int reserved_0     :  5;
    } reg;
} vad_init_noise_energy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speech_frame_plus   :  5;
        unsigned int reserved_0          :  3;
        unsigned int speech_frame_medium :  4;
        unsigned int overhang_plus       :  6;
        unsigned int reserved_1          :  2;
        unsigned int overhang_medium     :  5;
        unsigned int reserved_2          :  7;
    } reg;
} vad_xcorr_post_proc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_consec_min :  4;
        unsigned int reserved_0     :  4;
        unsigned int dynamic_buffer :  4;
        unsigned int vad_output_gap :  4;
        unsigned int vad_gain       :  5;
        unsigned int reserved_1     : 11;
    } reg;
} vad_total_smooth_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdm_i2s_sel  :  1;
        unsigned int vad_l_r_sel  :  1;
        unsigned int fifo_sd_sel  :  1;
        unsigned int vad_itr_mode :  1;
        unsigned int reserved_0   : 28;
    } reg;
} vad_top_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdm_dec_mode :  3;
        unsigned int pdm_gain     :  3;
        unsigned int pdm_ux_swap  :  2;
        unsigned int reserved_0   : 24;
    } reg;
} vad_pdm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_fifo_ae_lvl : 13;
        unsigned int reserved_0      :  3;
        unsigned int vad_fifo_af_lvl : 13;
        unsigned int reserved_1      :  3;
    } reg;
} vad_fifo_al_itr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_adsp_itr_clr  :  1;
        unsigned int vad_lpcr_itr_clr  :  1;
        unsigned int vad_fifo_itr_mask :  4;
        unsigned int vad_flag_itr_mask :  1;
        unsigned int reserved_0        : 25;
    } reg;
} vad_intr_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_fifo_w_ptr : 13;
        unsigned int reserved_0     :  3;
        unsigned int vad_fifo_r_ptr : 13;
        unsigned int reserved_1     :  3;
    } reg;
} vad_fifo_ptr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_data_cnt : 32;
    } reg;
} vad_data_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_fifo_data : 32;
    } reg;
} vad_fifo_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vad_flag        :  1;
        unsigned int reserved_0      :  3;
        unsigned int vad_fifo_state  :  4;
        unsigned int fifo_err_status :  2;
        unsigned int reserved_1      : 22;
    } reg;
} vad_fifo_state_t;

#endif
