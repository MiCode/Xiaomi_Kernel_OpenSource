/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for dmmu
 *
 */

#ifndef __DMMU_REGIF_H__
#define __DMMU_REGIF_H__

#define DMMU_CTRL                          0x0000
#define DMMU_CTRL_WINDOW_OVERLAP_ERR_INT_MASK_0_SHIFT                       0
#define DMMU_CTRL_WINDOW_OVERLAP_ERR_INT_MASK_0_MASK                        0x00000001
#define DMMU_CTRL_WINDOW_OVERLAP_ERR_INT_MASK_1_SHIFT                       1
#define DMMU_CTRL_WINDOW_OVERLAP_ERR_INT_MASK_1_MASK                        0x00000002
#define DMMU_CTRL_WINDOW_MISS_PROC_ENABLE_SHIFT                             2
#define DMMU_CTRL_WINDOW_MISS_PROC_ENABLE_MASK                              0x00000004
#define DMMU_CTRL_WINDOW_OVERLAP_PROC_ENABLE_SHIFT                          3
#define DMMU_CTRL_WINDOW_OVERLAP_PROC_ENABLE_MASK                           0x00000008
#define DMMU_CTRL_WINDOW_CFG_LOCK_SHIFT                                     31
#define DMMU_CTRL_WINDOW_CFG_LOCK_MASK                                      0x80000000
#define DMMU_WINDOW_OVERLAP_ERR_STATUS     0x0004
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_RAW_STATUS_0_SHIFT 0
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_RAW_STATUS_1_SHIFT 1
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_STATUS_0_SHIFT    2
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_STATUS_0_MASK     0x00000004
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_STATUS_1_SHIFT    3
#define DMMU_WINDOW_OVERLAP_ERR_STATUS_WINDOW_OVERLAP_ERR_STATUS_1_MASK     0x00000008
#define DMMU_WINDOW_OVERLAP_ERR_ADDR_0     0x0008
#define DMMU_WINDOW_OVERLAP_ERR_ADDR_1     0x000c
#define DMMU_WINDOW_BASE_ADDR_0            0x0010
#define DMMU_WINDOW_BASE_ADDR_0_WINDOW_BASE_ADDR_0_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_0_WINDOW_BASE_ADDR_0_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_0                  0x0014
#define DMMU_WINDOW_LEN_0_WINDOW_LEN_0_SHIFT                                12
#define DMMU_WINDOW_LEN_0_WINDOW_LEN_0_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_0           0x0018
#define DMMU_WINDOW_ENABLE_0               0x001c
#define DMMU_WINDOW_ENABLE_0_WINDOW_ENABLE_0_SHIFT                          0
#define DMMU_WINDOW_ENABLE_0_WINDOW_ENABLE_0_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_1            0x0020
#define DMMU_WINDOW_BASE_ADDR_1_WINDOW_BASE_ADDR_1_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_1_WINDOW_BASE_ADDR_1_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_1                  0x0024
#define DMMU_WINDOW_LEN_1_WINDOW_LEN_1_SHIFT                                12
#define DMMU_WINDOW_LEN_1_WINDOW_LEN_1_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_1           0x0028
#define DMMU_WINDOW_ENABLE_1               0x002c
#define DMMU_WINDOW_ENABLE_1_WINDOW_ENABLE_1_SHIFT                          0
#define DMMU_WINDOW_ENABLE_1_WINDOW_ENABLE_1_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_2            0x0030
#define DMMU_WINDOW_BASE_ADDR_2_WINDOW_BASE_ADDR_2_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_2_WINDOW_BASE_ADDR_2_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_2                  0x0034
#define DMMU_WINDOW_LEN_2_WINDOW_LEN_2_SHIFT                                12
#define DMMU_WINDOW_LEN_2_WINDOW_LEN_2_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_2           0x0038
#define DMMU_WINDOW_ENABLE_2               0x003c
#define DMMU_WINDOW_ENABLE_2_WINDOW_ENABLE_2_SHIFT                          0
#define DMMU_WINDOW_ENABLE_2_WINDOW_ENABLE_2_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_3            0x0040
#define DMMU_WINDOW_BASE_ADDR_3_WINDOW_BASE_ADDR_3_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_3_WINDOW_BASE_ADDR_3_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_3                  0x0044
#define DMMU_WINDOW_LEN_3_WINDOW_LEN_3_SHIFT                                12
#define DMMU_WINDOW_LEN_3_WINDOW_LEN_3_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_3           0x0048
#define DMMU_WINDOW_ENABLE_3               0x004c
#define DMMU_WINDOW_ENABLE_3_WINDOW_ENABLE_3_SHIFT                          0
#define DMMU_WINDOW_ENABLE_3_WINDOW_ENABLE_3_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_4            0x0050
#define DMMU_WINDOW_BASE_ADDR_4_WINDOW_BASE_ADDR_4_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_4_WINDOW_BASE_ADDR_4_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_4                  0x0054
#define DMMU_WINDOW_LEN_4_WINDOW_LEN_4_SHIFT                                12
#define DMMU_WINDOW_LEN_4_WINDOW_LEN_4_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_4           0x0058
#define DMMU_WINDOW_ENABLE_4               0x005c
#define DMMU_WINDOW_ENABLE_4_WINDOW_ENABLE_4_SHIFT                          0
#define DMMU_WINDOW_ENABLE_4_WINDOW_ENABLE_4_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_5            0x0060
#define DMMU_WINDOW_BASE_ADDR_5_WINDOW_BASE_ADDR_5_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_5_WINDOW_BASE_ADDR_5_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_5                  0x0064
#define DMMU_WINDOW_LEN_5_WINDOW_LEN_5_SHIFT                                12
#define DMMU_WINDOW_LEN_5_WINDOW_LEN_5_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_5           0x0068
#define DMMU_WINDOW_ENABLE_5               0x006c
#define DMMU_WINDOW_ENABLE_5_WINDOW_ENABLE_5_SHIFT                          0
#define DMMU_WINDOW_ENABLE_5_WINDOW_ENABLE_5_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_6            0x0070
#define DMMU_WINDOW_BASE_ADDR_6_WINDOW_BASE_ADDR_6_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_6_WINDOW_BASE_ADDR_6_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_6                  0x0074
#define DMMU_WINDOW_LEN_6_WINDOW_LEN_6_SHIFT                                12
#define DMMU_WINDOW_LEN_6_WINDOW_LEN_6_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_6           0x0078
#define DMMU_WINDOW_ENABLE_6               0x007c
#define DMMU_WINDOW_ENABLE_6_WINDOW_ENABLE_6_SHIFT                          0
#define DMMU_WINDOW_ENABLE_6_WINDOW_ENABLE_6_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_7            0x0080
#define DMMU_WINDOW_BASE_ADDR_7_WINDOW_BASE_ADDR_7_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_7_WINDOW_BASE_ADDR_7_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_7                  0x0084
#define DMMU_WINDOW_LEN_7_WINDOW_LEN_7_SHIFT                                12
#define DMMU_WINDOW_LEN_7_WINDOW_LEN_7_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_7           0x0088
#define DMMU_WINDOW_ENABLE_7               0x008c
#define DMMU_WINDOW_ENABLE_7_WINDOW_ENABLE_7_SHIFT                          0
#define DMMU_WINDOW_ENABLE_7_WINDOW_ENABLE_7_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_8            0x0090
#define DMMU_WINDOW_BASE_ADDR_8_WINDOW_BASE_ADDR_8_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_8_WINDOW_BASE_ADDR_8_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_8                  0x0094
#define DMMU_WINDOW_LEN_8_WINDOW_LEN_8_SHIFT                                12
#define DMMU_WINDOW_LEN_8_WINDOW_LEN_8_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_8           0x0098
#define DMMU_WINDOW_ENABLE_8               0x009c
#define DMMU_WINDOW_ENABLE_8_WINDOW_ENABLE_8_SHIFT                          0
#define DMMU_WINDOW_ENABLE_8_WINDOW_ENABLE_8_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_9            0x00a0
#define DMMU_WINDOW_BASE_ADDR_9_WINDOW_BASE_ADDR_9_SHIFT                    12
#define DMMU_WINDOW_BASE_ADDR_9_WINDOW_BASE_ADDR_9_MASK                     0xfffff000
#define DMMU_WINDOW_LEN_9                  0x00a4
#define DMMU_WINDOW_LEN_9_WINDOW_LEN_9_SHIFT                                12
#define DMMU_WINDOW_LEN_9_WINDOW_LEN_9_MASK                                 0xfffff000
#define DMMU_WINDOW_DST_OFFSET_9           0x00a8
#define DMMU_WINDOW_ENABLE_9               0x00ac
#define DMMU_WINDOW_ENABLE_9_WINDOW_ENABLE_9_SHIFT                          0
#define DMMU_WINDOW_ENABLE_9_WINDOW_ENABLE_9_MASK                           0x00000001
#define DMMU_WINDOW_BASE_ADDR_10           0x00b0
#define DMMU_WINDOW_BASE_ADDR_10_WINDOW_BASE_ADDR_10_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_10_WINDOW_BASE_ADDR_10_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_10                 0x00b4
#define DMMU_WINDOW_LEN_10_WINDOW_LEN_10_SHIFT                              12
#define DMMU_WINDOW_LEN_10_WINDOW_LEN_10_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_10          0x00b8
#define DMMU_WINDOW_ENABLE_10              0x00bc
#define DMMU_WINDOW_ENABLE_10_WINDOW_ENABLE_10_SHIFT                        0
#define DMMU_WINDOW_ENABLE_10_WINDOW_ENABLE_10_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_11           0x00c0
#define DMMU_WINDOW_BASE_ADDR_11_WINDOW_BASE_ADDR_11_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_11_WINDOW_BASE_ADDR_11_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_11                 0x00c4
#define DMMU_WINDOW_LEN_11_WINDOW_LEN_11_SHIFT                              12
#define DMMU_WINDOW_LEN_11_WINDOW_LEN_11_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_11          0x00c8
#define DMMU_WINDOW_ENABLE_11              0x00cc
#define DMMU_WINDOW_ENABLE_11_WINDOW_ENABLE_11_SHIFT                        0
#define DMMU_WINDOW_ENABLE_11_WINDOW_ENABLE_11_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_12           0x00d0
#define DMMU_WINDOW_BASE_ADDR_12_WINDOW_BASE_ADDR_12_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_12_WINDOW_BASE_ADDR_12_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_12                 0x00d4
#define DMMU_WINDOW_LEN_12_WINDOW_LEN_12_SHIFT                              12
#define DMMU_WINDOW_LEN_12_WINDOW_LEN_12_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_12          0x00d8
#define DMMU_WINDOW_ENABLE_12              0x00dc
#define DMMU_WINDOW_ENABLE_12_WINDOW_ENABLE_12_SHIFT                        0
#define DMMU_WINDOW_ENABLE_12_WINDOW_ENABLE_12_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_13           0x00e0
#define DMMU_WINDOW_BASE_ADDR_13_WINDOW_BASE_ADDR_13_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_13_WINDOW_BASE_ADDR_13_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_13                 0x00e4
#define DMMU_WINDOW_LEN_13_WINDOW_LEN_13_SHIFT                              12
#define DMMU_WINDOW_LEN_13_WINDOW_LEN_13_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_13          0x00e8
#define DMMU_WINDOW_ENABLE_13              0x00ec
#define DMMU_WINDOW_ENABLE_13_WINDOW_ENABLE_13_SHIFT                        0
#define DMMU_WINDOW_ENABLE_13_WINDOW_ENABLE_13_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_14           0x00f0
#define DMMU_WINDOW_BASE_ADDR_14_WINDOW_BASE_ADDR_14_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_14_WINDOW_BASE_ADDR_14_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_14                 0x00f4
#define DMMU_WINDOW_LEN_14_WINDOW_LEN_14_SHIFT                              12
#define DMMU_WINDOW_LEN_14_WINDOW_LEN_14_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_14          0x00f8
#define DMMU_WINDOW_ENABLE_14              0x00fc
#define DMMU_WINDOW_ENABLE_14_WINDOW_ENABLE_14_SHIFT                        0
#define DMMU_WINDOW_ENABLE_14_WINDOW_ENABLE_14_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_15           0x0100
#define DMMU_WINDOW_BASE_ADDR_15_WINDOW_BASE_ADDR_15_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_15_WINDOW_BASE_ADDR_15_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_15                 0x0104
#define DMMU_WINDOW_LEN_15_WINDOW_LEN_15_SHIFT                              12
#define DMMU_WINDOW_LEN_15_WINDOW_LEN_15_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_15          0x0108
#define DMMU_WINDOW_ENABLE_15              0x010c
#define DMMU_WINDOW_ENABLE_15_WINDOW_ENABLE_15_SHIFT                        0
#define DMMU_WINDOW_ENABLE_15_WINDOW_ENABLE_15_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_16           0x0110
#define DMMU_WINDOW_BASE_ADDR_16_WINDOW_BASE_ADDR_16_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_16_WINDOW_BASE_ADDR_16_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_16                 0x0114
#define DMMU_WINDOW_LEN_16_WINDOW_LEN_16_SHIFT                              12
#define DMMU_WINDOW_LEN_16_WINDOW_LEN_16_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_16          0x0118
#define DMMU_WINDOW_ENABLE_16              0x011c
#define DMMU_WINDOW_ENABLE_16_WINDOW_ENABLE_16_SHIFT                        0
#define DMMU_WINDOW_ENABLE_16_WINDOW_ENABLE_16_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_17           0x0120
#define DMMU_WINDOW_BASE_ADDR_17_WINDOW_BASE_ADDR_17_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_17_WINDOW_BASE_ADDR_17_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_17                 0x0124
#define DMMU_WINDOW_LEN_17_WINDOW_LEN_17_SHIFT                              12
#define DMMU_WINDOW_LEN_17_WINDOW_LEN_17_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_17          0x0128
#define DMMU_WINDOW_ENABLE_17              0x012c
#define DMMU_WINDOW_ENABLE_17_WINDOW_ENABLE_17_SHIFT                        0
#define DMMU_WINDOW_ENABLE_17_WINDOW_ENABLE_17_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_18           0x0130
#define DMMU_WINDOW_BASE_ADDR_18_WINDOW_BASE_ADDR_18_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_18_WINDOW_BASE_ADDR_18_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_18                 0x0134
#define DMMU_WINDOW_LEN_18_WINDOW_LEN_18_SHIFT                              12
#define DMMU_WINDOW_LEN_18_WINDOW_LEN_18_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_18          0x0138
#define DMMU_WINDOW_ENABLE_18              0x013c
#define DMMU_WINDOW_ENABLE_18_WINDOW_ENABLE_18_SHIFT                        0
#define DMMU_WINDOW_ENABLE_18_WINDOW_ENABLE_18_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_19           0x0140
#define DMMU_WINDOW_BASE_ADDR_19_WINDOW_BASE_ADDR_19_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_19_WINDOW_BASE_ADDR_19_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_19                 0x0144
#define DMMU_WINDOW_LEN_19_WINDOW_LEN_19_SHIFT                              12
#define DMMU_WINDOW_LEN_19_WINDOW_LEN_19_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_19          0x0148
#define DMMU_WINDOW_ENABLE_19              0x014c
#define DMMU_WINDOW_ENABLE_19_WINDOW_ENABLE_19_SHIFT                        0
#define DMMU_WINDOW_ENABLE_19_WINDOW_ENABLE_19_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_20           0x0150
#define DMMU_WINDOW_BASE_ADDR_20_WINDOW_BASE_ADDR_20_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_20_WINDOW_BASE_ADDR_20_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_20                 0x0154
#define DMMU_WINDOW_LEN_20_WINDOW_LEN_20_SHIFT                              12
#define DMMU_WINDOW_LEN_20_WINDOW_LEN_20_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_20          0x0158
#define DMMU_WINDOW_ENABLE_20              0x015c
#define DMMU_WINDOW_ENABLE_20_WINDOW_ENABLE_20_SHIFT                        0
#define DMMU_WINDOW_ENABLE_20_WINDOW_ENABLE_20_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_21           0x0160
#define DMMU_WINDOW_BASE_ADDR_21_WINDOW_BASE_ADDR_21_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_21_WINDOW_BASE_ADDR_21_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_21                 0x0164
#define DMMU_WINDOW_LEN_21_WINDOW_LEN_21_SHIFT                              12
#define DMMU_WINDOW_LEN_21_WINDOW_LEN_21_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_21          0x0168
#define DMMU_WINDOW_ENABLE_21              0x016c
#define DMMU_WINDOW_ENABLE_21_WINDOW_ENABLE_21_SHIFT                        0
#define DMMU_WINDOW_ENABLE_21_WINDOW_ENABLE_21_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_22           0x0170
#define DMMU_WINDOW_BASE_ADDR_22_WINDOW_BASE_ADDR_22_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_22_WINDOW_BASE_ADDR_22_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_22                 0x0174
#define DMMU_WINDOW_LEN_22_WINDOW_LEN_22_SHIFT                              12
#define DMMU_WINDOW_LEN_22_WINDOW_LEN_22_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_22          0x0178
#define DMMU_WINDOW_ENABLE_22              0x017c
#define DMMU_WINDOW_ENABLE_22_WINDOW_ENABLE_22_SHIFT                        0
#define DMMU_WINDOW_ENABLE_22_WINDOW_ENABLE_22_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_23           0x0180
#define DMMU_WINDOW_BASE_ADDR_23_WINDOW_BASE_ADDR_23_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_23_WINDOW_BASE_ADDR_23_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_23                 0x0184
#define DMMU_WINDOW_LEN_23_WINDOW_LEN_23_SHIFT                              12
#define DMMU_WINDOW_LEN_23_WINDOW_LEN_23_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_23          0x0188
#define DMMU_WINDOW_ENABLE_23              0x018c
#define DMMU_WINDOW_ENABLE_23_WINDOW_ENABLE_23_SHIFT                        0
#define DMMU_WINDOW_ENABLE_23_WINDOW_ENABLE_23_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_24           0x0190
#define DMMU_WINDOW_BASE_ADDR_24_WINDOW_BASE_ADDR_24_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_24_WINDOW_BASE_ADDR_24_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_24                 0x0194
#define DMMU_WINDOW_LEN_24_WINDOW_LEN_24_SHIFT                              12
#define DMMU_WINDOW_LEN_24_WINDOW_LEN_24_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_24          0x0198
#define DMMU_WINDOW_ENABLE_24              0x019c
#define DMMU_WINDOW_ENABLE_24_WINDOW_ENABLE_24_SHIFT                        0
#define DMMU_WINDOW_ENABLE_24_WINDOW_ENABLE_24_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_25           0x01a0
#define DMMU_WINDOW_BASE_ADDR_25_WINDOW_BASE_ADDR_25_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_25_WINDOW_BASE_ADDR_25_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_25                 0x01a4
#define DMMU_WINDOW_LEN_25_WINDOW_LEN_25_SHIFT                              12
#define DMMU_WINDOW_LEN_25_WINDOW_LEN_25_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_25          0x01a8
#define DMMU_WINDOW_ENABLE_25              0x01ac
#define DMMU_WINDOW_ENABLE_25_WINDOW_ENABLE_25_SHIFT                        0
#define DMMU_WINDOW_ENABLE_25_WINDOW_ENABLE_25_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_26           0x01b0
#define DMMU_WINDOW_BASE_ADDR_26_WINDOW_BASE_ADDR_26_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_26_WINDOW_BASE_ADDR_26_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_26                 0x01b4
#define DMMU_WINDOW_LEN_26_WINDOW_LEN_26_SHIFT                              12
#define DMMU_WINDOW_LEN_26_WINDOW_LEN_26_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_26          0x01b8
#define DMMU_WINDOW_ENABLE_26              0x01bc
#define DMMU_WINDOW_ENABLE_26_WINDOW_ENABLE_26_SHIFT                        0
#define DMMU_WINDOW_ENABLE_26_WINDOW_ENABLE_26_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_27           0x01c0
#define DMMU_WINDOW_BASE_ADDR_27_WINDOW_BASE_ADDR_27_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_27_WINDOW_BASE_ADDR_27_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_27                 0x01c4
#define DMMU_WINDOW_LEN_27_WINDOW_LEN_27_SHIFT                              12
#define DMMU_WINDOW_LEN_27_WINDOW_LEN_27_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_27          0x01c8
#define DMMU_WINDOW_ENABLE_27              0x01cc
#define DMMU_WINDOW_ENABLE_27_WINDOW_ENABLE_27_SHIFT                        0
#define DMMU_WINDOW_ENABLE_27_WINDOW_ENABLE_27_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_28           0x01d0
#define DMMU_WINDOW_BASE_ADDR_28_WINDOW_BASE_ADDR_28_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_28_WINDOW_BASE_ADDR_28_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_28                 0x01d4
#define DMMU_WINDOW_LEN_28_WINDOW_LEN_28_SHIFT                              12
#define DMMU_WINDOW_LEN_28_WINDOW_LEN_28_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_28          0x01d8
#define DMMU_WINDOW_ENABLE_28              0x01dc
#define DMMU_WINDOW_ENABLE_28_WINDOW_ENABLE_28_SHIFT                        0
#define DMMU_WINDOW_ENABLE_28_WINDOW_ENABLE_28_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_29           0x01e0
#define DMMU_WINDOW_BASE_ADDR_29_WINDOW_BASE_ADDR_29_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_29_WINDOW_BASE_ADDR_29_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_29                 0x01e4
#define DMMU_WINDOW_LEN_29_WINDOW_LEN_29_SHIFT                              12
#define DMMU_WINDOW_LEN_29_WINDOW_LEN_29_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_29          0x01e8
#define DMMU_WINDOW_ENABLE_29              0x01ec
#define DMMU_WINDOW_ENABLE_29_WINDOW_ENABLE_29_SHIFT                        0
#define DMMU_WINDOW_ENABLE_29_WINDOW_ENABLE_29_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_30           0x01f0
#define DMMU_WINDOW_BASE_ADDR_30_WINDOW_BASE_ADDR_30_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_30_WINDOW_BASE_ADDR_30_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_30                 0x01f4
#define DMMU_WINDOW_LEN_30_WINDOW_LEN_30_SHIFT                              12
#define DMMU_WINDOW_LEN_30_WINDOW_LEN_30_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_30          0x01f8
#define DMMU_WINDOW_ENABLE_30              0x01fc
#define DMMU_WINDOW_ENABLE_30_WINDOW_ENABLE_30_SHIFT                        0
#define DMMU_WINDOW_ENABLE_30_WINDOW_ENABLE_30_MASK                         0x00000001
#define DMMU_WINDOW_BASE_ADDR_31           0x0200
#define DMMU_WINDOW_BASE_ADDR_31_WINDOW_BASE_ADDR_31_SHIFT                  12
#define DMMU_WINDOW_BASE_ADDR_31_WINDOW_BASE_ADDR_31_MASK                   0xfffff000
#define DMMU_WINDOW_LEN_31                 0x0204
#define DMMU_WINDOW_LEN_31_WINDOW_LEN_31_SHIFT                              12
#define DMMU_WINDOW_LEN_31_WINDOW_LEN_31_MASK                               0xfffff000
#define DMMU_WINDOW_DST_OFFSET_31          0x0208
#define DMMU_WINDOW_ENABLE_31              0x020c
#define DMMU_WINDOW_ENABLE_31_WINDOW_ENABLE_31_SHIFT                        0
#define DMMU_WINDOW_ENABLE_31_WINDOW_ENABLE_31_MASK                         0x00000001
#define DMMU_DBG_0                         0x0400
#define DMMU_DBG_1                         0x0404
#define DMMU_DBG_1_ADDR_OUT_0_LOW_SHIFT                                     0
#define DMMU_DBG_1_ADDR_OUT_0_LOW_MASK                                      0x00000fff
#define DMMU_DBG_2                         0x0408
#define DMMU_DBG_3                         0x040c
#define DMMU_DBG_4                         0x0410
#define DMMU_DBG_4_ADDR_OUT_1_LOW_SHIFT                                     0
#define DMMU_DBG_4_ADDR_OUT_1_LOW_MASK                                      0x00000fff
#define DMMU_DBG_5                         0x0414

typedef union {
    unsigned int val;
    struct {
        unsigned int window_overlap_err_int_mask_0 :  1;
        unsigned int window_overlap_err_int_mask_1 :  1;
        unsigned int window_miss_proc_enable       :  1;
        unsigned int window_overlap_proc_enable    :  1;
        unsigned int reserved_0                    : 27;
        unsigned int window_cfg_lock               :  1;
    } reg;
} dmmu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_overlap_err_raw_status_0 :  1;
        unsigned int window_overlap_err_raw_status_1 :  1;
        unsigned int window_overlap_err_status_0     :  1;
        unsigned int window_overlap_err_status_1     :  1;
        unsigned int reserved_0                      : 28;
    } reg;
} dmmu_window_overlap_err_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_overlap_err_addr_0 : 32;
    } reg;
} dmmu_window_overlap_err_addr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_overlap_err_addr_1 : 32;
    } reg;
} dmmu_window_overlap_err_addr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_0 : 20;
    } reg;
} dmmu_window_base_addr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_0 : 20;
    } reg;
} dmmu_window_len_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_0 : 32;
    } reg;
} dmmu_window_dst_offset_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_0 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_1 : 20;
    } reg;
} dmmu_window_base_addr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_1 : 20;
    } reg;
} dmmu_window_len_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_1 : 32;
    } reg;
} dmmu_window_dst_offset_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_1 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_2 : 20;
    } reg;
} dmmu_window_base_addr_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_2 : 20;
    } reg;
} dmmu_window_len_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_2 : 32;
    } reg;
} dmmu_window_dst_offset_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_2 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_3 : 20;
    } reg;
} dmmu_window_base_addr_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_3 : 20;
    } reg;
} dmmu_window_len_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_3 : 32;
    } reg;
} dmmu_window_dst_offset_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_3 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_4 : 20;
    } reg;
} dmmu_window_base_addr_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_4 : 20;
    } reg;
} dmmu_window_len_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_4 : 32;
    } reg;
} dmmu_window_dst_offset_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_4 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_5 : 20;
    } reg;
} dmmu_window_base_addr_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_5 : 20;
    } reg;
} dmmu_window_len_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_5 : 32;
    } reg;
} dmmu_window_dst_offset_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_5 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_6 : 20;
    } reg;
} dmmu_window_base_addr_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_6 : 20;
    } reg;
} dmmu_window_len_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_6 : 32;
    } reg;
} dmmu_window_dst_offset_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_6 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_7 : 20;
    } reg;
} dmmu_window_base_addr_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_7 : 20;
    } reg;
} dmmu_window_len_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_7 : 32;
    } reg;
} dmmu_window_dst_offset_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_7 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_8 : 20;
    } reg;
} dmmu_window_base_addr_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_8 : 20;
    } reg;
} dmmu_window_len_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_8 : 32;
    } reg;
} dmmu_window_dst_offset_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_8 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         : 12;
        unsigned int window_base_addr_9 : 20;
    } reg;
} dmmu_window_base_addr_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 12;
        unsigned int window_len_9 : 20;
    } reg;
} dmmu_window_len_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_9 : 32;
    } reg;
} dmmu_window_dst_offset_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_9 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dmmu_window_enable_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_10 : 20;
    } reg;
} dmmu_window_base_addr_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_10 : 20;
    } reg;
} dmmu_window_len_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_10 : 32;
    } reg;
} dmmu_window_dst_offset_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_10 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_11 : 20;
    } reg;
} dmmu_window_base_addr_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_11 : 20;
    } reg;
} dmmu_window_len_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_11 : 32;
    } reg;
} dmmu_window_dst_offset_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_11 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_12 : 20;
    } reg;
} dmmu_window_base_addr_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_12 : 20;
    } reg;
} dmmu_window_len_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_12 : 32;
    } reg;
} dmmu_window_dst_offset_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_12 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_13 : 20;
    } reg;
} dmmu_window_base_addr_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_13 : 20;
    } reg;
} dmmu_window_len_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_13 : 32;
    } reg;
} dmmu_window_dst_offset_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_13 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_14 : 20;
    } reg;
} dmmu_window_base_addr_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_14 : 20;
    } reg;
} dmmu_window_len_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_14 : 32;
    } reg;
} dmmu_window_dst_offset_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_14 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_15 : 20;
    } reg;
} dmmu_window_base_addr_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_15 : 20;
    } reg;
} dmmu_window_len_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_15 : 32;
    } reg;
} dmmu_window_dst_offset_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_15 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_16 : 20;
    } reg;
} dmmu_window_base_addr_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_16 : 20;
    } reg;
} dmmu_window_len_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_16 : 32;
    } reg;
} dmmu_window_dst_offset_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_16 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_17 : 20;
    } reg;
} dmmu_window_base_addr_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_17 : 20;
    } reg;
} dmmu_window_len_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_17 : 32;
    } reg;
} dmmu_window_dst_offset_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_17 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_18 : 20;
    } reg;
} dmmu_window_base_addr_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_18 : 20;
    } reg;
} dmmu_window_len_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_18 : 32;
    } reg;
} dmmu_window_dst_offset_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_18 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_19 : 20;
    } reg;
} dmmu_window_base_addr_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_19 : 20;
    } reg;
} dmmu_window_len_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_19 : 32;
    } reg;
} dmmu_window_dst_offset_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_19 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_20 : 20;
    } reg;
} dmmu_window_base_addr_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_20 : 20;
    } reg;
} dmmu_window_len_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_20 : 32;
    } reg;
} dmmu_window_dst_offset_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_20 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_21 : 20;
    } reg;
} dmmu_window_base_addr_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_21 : 20;
    } reg;
} dmmu_window_len_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_21 : 32;
    } reg;
} dmmu_window_dst_offset_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_21 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_22 : 20;
    } reg;
} dmmu_window_base_addr_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_22 : 20;
    } reg;
} dmmu_window_len_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_22 : 32;
    } reg;
} dmmu_window_dst_offset_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_22 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_23 : 20;
    } reg;
} dmmu_window_base_addr_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_23 : 20;
    } reg;
} dmmu_window_len_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_23 : 32;
    } reg;
} dmmu_window_dst_offset_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_23 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_24 : 20;
    } reg;
} dmmu_window_base_addr_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_24 : 20;
    } reg;
} dmmu_window_len_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_24 : 32;
    } reg;
} dmmu_window_dst_offset_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_24 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_25 : 20;
    } reg;
} dmmu_window_base_addr_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_25 : 20;
    } reg;
} dmmu_window_len_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_25 : 32;
    } reg;
} dmmu_window_dst_offset_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_25 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_26 : 20;
    } reg;
} dmmu_window_base_addr_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_26 : 20;
    } reg;
} dmmu_window_len_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_26 : 32;
    } reg;
} dmmu_window_dst_offset_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_26 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_27 : 20;
    } reg;
} dmmu_window_base_addr_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_27 : 20;
    } reg;
} dmmu_window_len_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_27 : 32;
    } reg;
} dmmu_window_dst_offset_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_27 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_28 : 20;
    } reg;
} dmmu_window_base_addr_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_28 : 20;
    } reg;
} dmmu_window_len_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_28 : 32;
    } reg;
} dmmu_window_dst_offset_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_28 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_29 : 20;
    } reg;
} dmmu_window_base_addr_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_29 : 20;
    } reg;
} dmmu_window_len_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_29 : 32;
    } reg;
} dmmu_window_dst_offset_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_29 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_30 : 20;
    } reg;
} dmmu_window_base_addr_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_30 : 20;
    } reg;
} dmmu_window_len_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_30 : 32;
    } reg;
} dmmu_window_dst_offset_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_30 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          : 12;
        unsigned int window_base_addr_31 : 20;
    } reg;
} dmmu_window_base_addr_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    : 12;
        unsigned int window_len_31 : 20;
    } reg;
} dmmu_window_len_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_dst_offset_31 : 32;
    } reg;
} dmmu_window_dst_offset_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int window_enable_31 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dmmu_window_enable_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_in_0  : 32;
    } reg;
} dmmu_dbg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_out_0_low : 12;
        unsigned int reserved_0     : 20;
    } reg;
} dmmu_dbg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_out_0_high : 32;
    } reg;
} dmmu_dbg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_in_1  : 32;
    } reg;
} dmmu_dbg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_out_1_low : 12;
        unsigned int reserved_0     : 20;
    } reg;
} dmmu_dbg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_out_1_high : 32;
    } reg;
} dmmu_dbg_5_t;

#endif
