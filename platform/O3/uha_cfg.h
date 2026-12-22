/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for uha_cfg
 *
 */

#ifndef __UHA_CFG_REGIF_H__
#define __UHA_CFG_REGIF_H__

#define UHA_CFG_HEAD_VERSION                                        0x0000
#define UHA_CFG_TP_DO_EN                                            0x0004
#define UHA_CFG_TP_DO_EN_CFG2TP_DODWT_ENA_SHIFT                                                                  0
#define UHA_CFG_TP_DO_EN_CFG2TP_DODWT_ENA_MASK                                                                   0x00000001
#define UHA_CFG_TP_DO_EN_CFG2TP_DODMT_ENA_SHIFT                                                                  1
#define UHA_CFG_TP_DO_EN_CFG2TP_DODMT_ENA_MASK                                                                   0x00000002
#define UHA_CFG_PARTID_QUOTA0                                       0x0008
#define UHA_CFG_PARTID_QUOTA0_PARTID0_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA0_PARTID0_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA0_PARTID0_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA0_PARTID0_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA1                                       0x000c
#define UHA_CFG_PARTID_QUOTA1_PARTID1_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA1_PARTID1_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA1_PARTID1_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA1_PARTID1_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA2                                       0x0010
#define UHA_CFG_PARTID_QUOTA2_PARTID2_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA2_PARTID2_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA2_PARTID2_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA2_PARTID2_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA3                                       0x0014
#define UHA_CFG_PARTID_QUOTA3_PARTID3_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA3_PARTID3_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA3_PARTID3_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA3_PARTID3_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA4                                       0x0018
#define UHA_CFG_PARTID_QUOTA4_PARTID4_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA4_PARTID4_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA4_PARTID4_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA4_PARTID4_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA5                                       0x001c
#define UHA_CFG_PARTID_QUOTA5_PARTID5_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA5_PARTID5_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA5_PARTID5_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA5_PARTID5_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA6                                       0x0020
#define UHA_CFG_PARTID_QUOTA6_PARTID6_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA6_PARTID6_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA6_PARTID6_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA6_PARTID6_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA7                                       0x0024
#define UHA_CFG_PARTID_QUOTA7_PARTID7_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA7_PARTID7_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA7_PARTID7_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA7_PARTID7_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA8                                       0x0028
#define UHA_CFG_PARTID_QUOTA8_PARTID8_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA8_PARTID8_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA8_PARTID8_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA8_PARTID8_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA9                                       0x002c
#define UHA_CFG_PARTID_QUOTA9_PARTID9_QUOTA_L_SHIFT                                                              0
#define UHA_CFG_PARTID_QUOTA9_PARTID9_QUOTA_L_MASK                                                               0x0000ffff
#define UHA_CFG_PARTID_QUOTA9_PARTID9_QUOTA_H_SHIFT                                                              16
#define UHA_CFG_PARTID_QUOTA9_PARTID9_QUOTA_H_MASK                                                               0xffff0000
#define UHA_CFG_PARTID_QUOTA10                                      0x0030
#define UHA_CFG_PARTID_QUOTA10_PARTID10_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA10_PARTID10_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA10_PARTID10_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA10_PARTID10_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA11                                      0x0034
#define UHA_CFG_PARTID_QUOTA11_PARTID11_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA11_PARTID11_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA11_PARTID11_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA11_PARTID11_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA12                                      0x0038
#define UHA_CFG_PARTID_QUOTA12_PARTID12_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA12_PARTID12_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA12_PARTID12_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA12_PARTID12_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA13                                      0x003c
#define UHA_CFG_PARTID_QUOTA13_PARTID13_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA13_PARTID13_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA13_PARTID13_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA13_PARTID13_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA14                                      0x0040
#define UHA_CFG_PARTID_QUOTA14_PARTID14_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA14_PARTID14_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA14_PARTID14_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA14_PARTID14_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA15                                      0x0044
#define UHA_CFG_PARTID_QUOTA15_PARTID15_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA15_PARTID15_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA15_PARTID15_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA15_PARTID15_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA16                                      0x0048
#define UHA_CFG_PARTID_QUOTA16_PARTID16_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA16_PARTID16_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA16_PARTID16_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA16_PARTID16_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA17                                      0x004c
#define UHA_CFG_PARTID_QUOTA17_PARTID17_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA17_PARTID17_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA17_PARTID17_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA17_PARTID17_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA18                                      0x0050
#define UHA_CFG_PARTID_QUOTA18_PARTID18_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA18_PARTID18_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA18_PARTID18_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA18_PARTID18_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA19                                      0x0054
#define UHA_CFG_PARTID_QUOTA19_PARTID19_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA19_PARTID19_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA19_PARTID19_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA19_PARTID19_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA20                                      0x0058
#define UHA_CFG_PARTID_QUOTA20_PARTID20_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA20_PARTID20_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA20_PARTID20_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA20_PARTID20_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA21                                      0x005c
#define UHA_CFG_PARTID_QUOTA21_PARTID21_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA21_PARTID21_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA21_PARTID21_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA21_PARTID21_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA22                                      0x0060
#define UHA_CFG_PARTID_QUOTA22_PARTID22_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA22_PARTID22_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA22_PARTID22_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA22_PARTID22_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA23                                      0x0064
#define UHA_CFG_PARTID_QUOTA23_PARTID23_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA23_PARTID23_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA23_PARTID23_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA23_PARTID23_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA24                                      0x0068
#define UHA_CFG_PARTID_QUOTA24_PARTID24_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA24_PARTID24_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA24_PARTID24_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA24_PARTID24_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA25                                      0x006c
#define UHA_CFG_PARTID_QUOTA25_PARTID25_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA25_PARTID25_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA25_PARTID25_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA25_PARTID25_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA26                                      0x0070
#define UHA_CFG_PARTID_QUOTA26_PARTID26_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA26_PARTID26_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA26_PARTID26_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA26_PARTID26_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA27                                      0x0074
#define UHA_CFG_PARTID_QUOTA27_PARTID27_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA27_PARTID27_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA27_PARTID27_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA27_PARTID27_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA28                                      0x0078
#define UHA_CFG_PARTID_QUOTA28_PARTID28_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA28_PARTID28_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA28_PARTID28_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA28_PARTID28_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA29                                      0x007c
#define UHA_CFG_PARTID_QUOTA29_PARTID29_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA29_PARTID29_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA29_PARTID29_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA29_PARTID29_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA30                                      0x0080
#define UHA_CFG_PARTID_QUOTA30_PARTID30_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA30_PARTID30_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA30_PARTID30_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA30_PARTID30_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA31                                      0x0084
#define UHA_CFG_PARTID_QUOTA31_PARTID31_QUOTA_L_SHIFT                                                            0
#define UHA_CFG_PARTID_QUOTA31_PARTID31_QUOTA_L_MASK                                                             0x0000ffff
#define UHA_CFG_PARTID_QUOTA31_PARTID31_QUOTA_H_SHIFT                                                            16
#define UHA_CFG_PARTID_QUOTA31_PARTID31_QUOTA_H_MASK                                                             0xffff0000
#define UHA_CFG_PARTID_QUOTA_CNT0                                   0x0088
#define UHA_CFG_PARTID_QUOTA_CNT1                                   0x008c
#define UHA_CFG_PARTID_QUOTA_CNT2                                   0x0090
#define UHA_CFG_PARTID_QUOTA_CNT3                                   0x0094
#define UHA_CFG_PARTID_QUOTA_CNT4                                   0x0098
#define UHA_CFG_PARTID_QUOTA_CNT5                                   0x009c
#define UHA_CFG_PARTID_QUOTA_CNT6                                   0x00a0
#define UHA_CFG_PARTID_QUOTA_CNT7                                   0x00a4
#define UHA_CFG_PARTID_QUOTA_CNT8                                   0x00a8
#define UHA_CFG_PARTID_QUOTA_CNT9                                   0x00ac
#define UHA_CFG_PARTID_QUOTA_CNT10                                  0x00b0
#define UHA_CFG_PARTID_QUOTA_CNT11                                  0x00b4
#define UHA_CFG_PARTID_QUOTA_CNT12                                  0x00b8
#define UHA_CFG_PARTID_QUOTA_CNT13                                  0x00bc
#define UHA_CFG_PARTID_QUOTA_CNT14                                  0x00c0
#define UHA_CFG_PARTID_QUOTA_CNT15                                  0x00c4
#define UHA_CFG_PARTID_QUOTA_CNT16                                  0x00c8
#define UHA_CFG_PARTID_QUOTA_CNT17                                  0x00cc
#define UHA_CFG_PARTID_QUOTA_CNT18                                  0x00d0
#define UHA_CFG_PARTID_QUOTA_CNT19                                  0x00d4
#define UHA_CFG_PARTID_QUOTA_CNT20                                  0x00d8
#define UHA_CFG_PARTID_QUOTA_CNT21                                  0x00dc
#define UHA_CFG_PARTID_QUOTA_CNT22                                  0x00e0
#define UHA_CFG_PARTID_QUOTA_CNT23                                  0x00e4
#define UHA_CFG_PARTID_QUOTA_CNT24                                  0x00e8
#define UHA_CFG_PARTID_QUOTA_CNT25                                  0x00ec
#define UHA_CFG_PARTID_QUOTA_CNT26                                  0x00f0
#define UHA_CFG_PARTID_QUOTA_CNT27                                  0x00f4
#define UHA_CFG_PARTID_QUOTA_CNT28                                  0x00f8
#define UHA_CFG_PARTID_QUOTA_CNT29                                  0x00fc
#define UHA_CFG_PARTID_QUOTA_CNT30                                  0x0100
#define UHA_CFG_PARTID_QUOTA_CNT31                                  0x0104
#define UHA_CFG_PARTID_PRIORITY                                     0x0108
#define UHA_CFG_PARTID0_ALLOC_WAY_BITMAP                            0x010c
#define UHA_CFG_PARTID1_ALLOC_WAY_BITMAP                            0x0110
#define UHA_CFG_PARTID2_ALLOC_WAY_BITMAP                            0x0114
#define UHA_CFG_PARTID3_ALLOC_WAY_BITMAP                            0x0118
#define UHA_CFG_PARTID4_ALLOC_WAY_BITMAP                            0x011c
#define UHA_CFG_PARTID5_ALLOC_WAY_BITMAP                            0x0120
#define UHA_CFG_PARTID6_ALLOC_WAY_BITMAP                            0x0124
#define UHA_CFG_PARTID7_ALLOC_WAY_BITMAP                            0x0128
#define UHA_CFG_PARTID8_ALLOC_WAY_BITMAP                            0x012c
#define UHA_CFG_PARTID9_ALLOC_WAY_BITMAP                            0x0130
#define UHA_CFG_PARTID10_ALLOC_WAY_BITMAP                           0x0134
#define UHA_CFG_PARTID11_ALLOC_WAY_BITMAP                           0x0138
#define UHA_CFG_PARTID12_ALLOC_WAY_BITMAP                           0x013c
#define UHA_CFG_PARTID13_ALLOC_WAY_BITMAP                           0x0140
#define UHA_CFG_PARTID14_ALLOC_WAY_BITMAP                           0x0144
#define UHA_CFG_PARTID15_ALLOC_WAY_BITMAP                           0x0148
#define UHA_CFG_PARTID16_ALLOC_WAY_BITMAP                           0x014c
#define UHA_CFG_PARTID17_ALLOC_WAY_BITMAP                           0x0150
#define UHA_CFG_PARTID18_ALLOC_WAY_BITMAP                           0x0154
#define UHA_CFG_PARTID19_ALLOC_WAY_BITMAP                           0x0158
#define UHA_CFG_PARTID20_ALLOC_WAY_BITMAP                           0x015c
#define UHA_CFG_PARTID21_ALLOC_WAY_BITMAP                           0x0160
#define UHA_CFG_PARTID22_ALLOC_WAY_BITMAP                           0x0164
#define UHA_CFG_PARTID23_ALLOC_WAY_BITMAP                           0x0168
#define UHA_CFG_PARTID24_ALLOC_WAY_BITMAP                           0x016c
#define UHA_CFG_PARTID25_ALLOC_WAY_BITMAP                           0x0170
#define UHA_CFG_PARTID26_ALLOC_WAY_BITMAP                           0x0174
#define UHA_CFG_PARTID27_ALLOC_WAY_BITMAP                           0x0178
#define UHA_CFG_PARTID28_ALLOC_WAY_BITMAP                           0x017c
#define UHA_CFG_PARTID29_ALLOC_WAY_BITMAP                           0x0180
#define UHA_CFG_PARTID30_ALLOC_WAY_BITMAP                           0x0184
#define UHA_CFG_PARTID31_ALLOC_WAY_BITMAP                           0x0188
#define UHA_CFG_PARTID0_LOOKUP_WAY_BITMAP                           0x018c
#define UHA_CFG_PARTID1_LOOKUP_WAY_BITMAP                           0x0190
#define UHA_CFG_PARTID2_LOOKUP_WAY_BITMAP                           0x0194
#define UHA_CFG_PARTID3_LOOKUP_WAY_BITMAP                           0x0198
#define UHA_CFG_PARTID4_LOOKUP_WAY_BITMAP                           0x019c
#define UHA_CFG_PARTID5_LOOKUP_WAY_BITMAP                           0x01a0
#define UHA_CFG_PARTID6_LOOKUP_WAY_BITMAP                           0x01a4
#define UHA_CFG_PARTID7_LOOKUP_WAY_BITMAP                           0x01a8
#define UHA_CFG_PARTID8_LOOKUP_WAY_BITMAP                           0x01ac
#define UHA_CFG_PARTID9_LOOKUP_WAY_BITMAP                           0x01b0
#define UHA_CFG_PARTID10_LOOKUP_WAY_BITMAP                          0x01b4
#define UHA_CFG_PARTID11_LOOKUP_WAY_BITMAP                          0x01b8
#define UHA_CFG_PARTID12_LOOKUP_WAY_BITMAP                          0x01bc
#define UHA_CFG_PARTID13_LOOKUP_WAY_BITMAP                          0x01c0
#define UHA_CFG_PARTID14_LOOKUP_WAY_BITMAP                          0x01c4
#define UHA_CFG_PARTID15_LOOKUP_WAY_BITMAP                          0x01c8
#define UHA_CFG_PARTID16_LOOKUP_WAY_BITMAP                          0x01cc
#define UHA_CFG_PARTID17_LOOKUP_WAY_BITMAP                          0x01d0
#define UHA_CFG_PARTID18_LOOKUP_WAY_BITMAP                          0x01d4
#define UHA_CFG_PARTID19_LOOKUP_WAY_BITMAP                          0x01d8
#define UHA_CFG_PARTID20_LOOKUP_WAY_BITMAP                          0x01dc
#define UHA_CFG_PARTID21_LOOKUP_WAY_BITMAP                          0x01e0
#define UHA_CFG_PARTID22_LOOKUP_WAY_BITMAP                          0x01e4
#define UHA_CFG_PARTID23_LOOKUP_WAY_BITMAP                          0x01e8
#define UHA_CFG_PARTID24_LOOKUP_WAY_BITMAP                          0x01ec
#define UHA_CFG_PARTID25_LOOKUP_WAY_BITMAP                          0x01f0
#define UHA_CFG_PARTID26_LOOKUP_WAY_BITMAP                          0x01f4
#define UHA_CFG_PARTID27_LOOKUP_WAY_BITMAP                          0x01f8
#define UHA_CFG_PARTID28_LOOKUP_WAY_BITMAP                          0x01fc
#define UHA_CFG_PARTID29_LOOKUP_WAY_BITMAP                          0x0200
#define UHA_CFG_PARTID30_LOOKUP_WAY_BITMAP                          0x0204
#define UHA_CFG_PARTID31_LOOKUP_WAY_BITMAP                          0x0208
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0                          0x020c
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID0_REPLACEMENT_POLICIES_SHIFT                                    0
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID0_REPLACEMENT_POLICIES_MASK                                     0x00000007
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID1_REPLACEMENT_POLICIES_SHIFT                                    4
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID1_REPLACEMENT_POLICIES_MASK                                     0x00000070
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID2_REPLACEMENT_POLICIES_SHIFT                                    8
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID2_REPLACEMENT_POLICIES_MASK                                     0x00000700
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID3_REPLACEMENT_POLICIES_SHIFT                                    12
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID3_REPLACEMENT_POLICIES_MASK                                     0x00007000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID4_REPLACEMENT_POLICIES_SHIFT                                    16
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID4_REPLACEMENT_POLICIES_MASK                                     0x00070000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID5_REPLACEMENT_POLICIES_SHIFT                                    20
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID5_REPLACEMENT_POLICIES_MASK                                     0x00700000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID6_REPLACEMENT_POLICIES_SHIFT                                    24
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID6_REPLACEMENT_POLICIES_MASK                                     0x07000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID7_REPLACEMENT_POLICIES_SHIFT                                    28
#define UHA_CFG_PARTID_REPLACEMENT_POLICY0_PARTID7_REPLACEMENT_POLICIES_MASK                                     0x70000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1                          0x0210
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID8_REPLACEMENT_POLICIES_SHIFT                                    0
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID8_REPLACEMENT_POLICIES_MASK                                     0x00000007
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID9_REPLACEMENT_POLICIES_SHIFT                                    4
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID9_REPLACEMENT_POLICIES_MASK                                     0x00000070
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID10_REPLACEMENT_POLICIES_SHIFT                                   8
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID10_REPLACEMENT_POLICIES_MASK                                    0x00000700
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID11_REPLACEMENT_POLICIES_SHIFT                                   12
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID11_REPLACEMENT_POLICIES_MASK                                    0x00007000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID12_REPLACEMENT_POLICIES_SHIFT                                   16
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID12_REPLACEMENT_POLICIES_MASK                                    0x00070000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID13_REPLACEMENT_POLICIES_SHIFT                                   20
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID13_REPLACEMENT_POLICIES_MASK                                    0x00700000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID14_REPLACEMENT_POLICIES_SHIFT                                   24
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID14_REPLACEMENT_POLICIES_MASK                                    0x07000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID15_REPLACEMENT_POLICIES_SHIFT                                   28
#define UHA_CFG_PARTID_REPLACEMENT_POLICY1_PARTID15_REPLACEMENT_POLICIES_MASK                                    0x70000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2                          0x0214
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID16_REPLACEMENT_POLICIES_SHIFT                                   0
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID16_REPLACEMENT_POLICIES_MASK                                    0x00000007
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID17_REPLACEMENT_POLICIES_SHIFT                                   4
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID17_REPLACEMENT_POLICIES_MASK                                    0x00000070
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID18_REPLACEMENT_POLICIES_SHIFT                                   8
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID18_REPLACEMENT_POLICIES_MASK                                    0x00000700
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID19_REPLACEMENT_POLICIES_SHIFT                                   12
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID19_REPLACEMENT_POLICIES_MASK                                    0x00007000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID20_REPLACEMENT_POLICIES_SHIFT                                   16
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID20_REPLACEMENT_POLICIES_MASK                                    0x00070000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID21_REPLACEMENT_POLICIES_SHIFT                                   20
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID21_REPLACEMENT_POLICIES_MASK                                    0x00700000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID22_REPLACEMENT_POLICIES_SHIFT                                   24
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID22_REPLACEMENT_POLICIES_MASK                                    0x07000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID23_REPLACEMENT_POLICIES_SHIFT                                   28
#define UHA_CFG_PARTID_REPLACEMENT_POLICY2_PARTID23_REPLACEMENT_POLICIES_MASK                                    0x70000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3                          0x0218
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID24_REPLACEMENT_POLICIES_SHIFT                                   0
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID24_REPLACEMENT_POLICIES_MASK                                    0x00000007
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID25_REPLACEMENT_POLICIES_SHIFT                                   4
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID25_REPLACEMENT_POLICIES_MASK                                    0x00000070
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID26_REPLACEMENT_POLICIES_SHIFT                                   8
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID26_REPLACEMENT_POLICIES_MASK                                    0x00000700
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID27_REPLACEMENT_POLICIES_SHIFT                                   12
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID27_REPLACEMENT_POLICIES_MASK                                    0x00007000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID28_REPLACEMENT_POLICIES_SHIFT                                   16
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID28_REPLACEMENT_POLICIES_MASK                                    0x00070000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID29_REPLACEMENT_POLICIES_SHIFT                                   20
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID29_REPLACEMENT_POLICIES_MASK                                    0x00700000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID30_REPLACEMENT_POLICIES_SHIFT                                   24
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID30_REPLACEMENT_POLICIES_MASK                                    0x07000000
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID31_REPLACEMENT_POLICIES_SHIFT                                   28
#define UHA_CFG_PARTID_REPLACEMENT_POLICY3_PARTID31_REPLACEMENT_POLICIES_MASK                                    0x70000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE0                             0x021c
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID0_READ_ALLOC_MODE_SHIFT                                            0
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID0_READ_ALLOC_MODE_MASK                                             0x0000000f
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID1_READ_ALLOC_MODE_SHIFT                                            4
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID1_READ_ALLOC_MODE_MASK                                             0x000000f0
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID2_READ_ALLOC_MODE_SHIFT                                            8
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID2_READ_ALLOC_MODE_MASK                                             0x00000f00
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID3_READ_ALLOC_MODE_SHIFT                                            12
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID3_READ_ALLOC_MODE_MASK                                             0x0000f000
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID4_READ_ALLOC_MODE_SHIFT                                            16
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID4_READ_ALLOC_MODE_MASK                                             0x000f0000
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID5_READ_ALLOC_MODE_SHIFT                                            20
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID5_READ_ALLOC_MODE_MASK                                             0x00f00000
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID6_READ_ALLOC_MODE_SHIFT                                            24
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID6_READ_ALLOC_MODE_MASK                                             0x0f000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID7_READ_ALLOC_MODE_SHIFT                                            28
#define UHA_CFG_PARTID_READ_ALLOC_MODE0_PARTID7_READ_ALLOC_MODE_MASK                                             0xf0000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE1                             0x0220
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID8_READ_ALLOC_MODE_SHIFT                                            0
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID8_READ_ALLOC_MODE_MASK                                             0x0000000f
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID9_READ_ALLOC_MODE_SHIFT                                            4
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID9_READ_ALLOC_MODE_MASK                                             0x000000f0
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID10_READ_ALLOC_MODE_SHIFT                                           8
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID10_READ_ALLOC_MODE_MASK                                            0x00000f00
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID11_READ_ALLOC_MODE_SHIFT                                           12
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID11_READ_ALLOC_MODE_MASK                                            0x0000f000
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID12_READ_ALLOC_MODE_SHIFT                                           16
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID12_READ_ALLOC_MODE_MASK                                            0x000f0000
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID13_READ_ALLOC_MODE_SHIFT                                           20
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID13_READ_ALLOC_MODE_MASK                                            0x00f00000
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID14_READ_ALLOC_MODE_SHIFT                                           24
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID14_READ_ALLOC_MODE_MASK                                            0x0f000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID15_READ_ALLOC_MODE_SHIFT                                           28
#define UHA_CFG_PARTID_READ_ALLOC_MODE1_PARTID15_READ_ALLOC_MODE_MASK                                            0xf0000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE2                             0x0224
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID16_READ_ALLOC_MODE_SHIFT                                           0
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID16_READ_ALLOC_MODE_MASK                                            0x0000000f
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID17_READ_ALLOC_MODE_SHIFT                                           4
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID17_READ_ALLOC_MODE_MASK                                            0x000000f0
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID18_READ_ALLOC_MODE_SHIFT                                           8
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID18_READ_ALLOC_MODE_MASK                                            0x00000f00
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID19_READ_ALLOC_MODE_SHIFT                                           12
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID19_READ_ALLOC_MODE_MASK                                            0x0000f000
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID20_READ_ALLOC_MODE_SHIFT                                           16
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID20_READ_ALLOC_MODE_MASK                                            0x000f0000
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID21_READ_ALLOC_MODE_SHIFT                                           20
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID21_READ_ALLOC_MODE_MASK                                            0x00f00000
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID22_READ_ALLOC_MODE_SHIFT                                           24
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID22_READ_ALLOC_MODE_MASK                                            0x0f000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID23_READ_ALLOC_MODE_SHIFT                                           28
#define UHA_CFG_PARTID_READ_ALLOC_MODE2_PARTID23_READ_ALLOC_MODE_MASK                                            0xf0000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE3                             0x0228
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID24_READ_ALLOC_MODE_SHIFT                                           0
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID24_READ_ALLOC_MODE_MASK                                            0x0000000f
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID25_READ_ALLOC_MODE_SHIFT                                           4
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID25_READ_ALLOC_MODE_MASK                                            0x000000f0
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID26_READ_ALLOC_MODE_SHIFT                                           8
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID26_READ_ALLOC_MODE_MASK                                            0x00000f00
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID27_READ_ALLOC_MODE_SHIFT                                           12
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID27_READ_ALLOC_MODE_MASK                                            0x0000f000
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID28_READ_ALLOC_MODE_SHIFT                                           16
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID28_READ_ALLOC_MODE_MASK                                            0x000f0000
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID29_READ_ALLOC_MODE_SHIFT                                           20
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID29_READ_ALLOC_MODE_MASK                                            0x00f00000
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID30_READ_ALLOC_MODE_SHIFT                                           24
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID30_READ_ALLOC_MODE_MASK                                            0x0f000000
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID31_READ_ALLOC_MODE_SHIFT                                           28
#define UHA_CFG_PARTID_READ_ALLOC_MODE3_PARTID31_READ_ALLOC_MODE_MASK                                            0xf0000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0                            0x022c
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID0_WRITE_ALLOC_MODE_SHIFT                                          0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID0_WRITE_ALLOC_MODE_MASK                                           0x0000000f
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID1_WRITE_ALLOC_MODE_SHIFT                                          4
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID1_WRITE_ALLOC_MODE_MASK                                           0x000000f0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID2_WRITE_ALLOC_MODE_SHIFT                                          8
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID2_WRITE_ALLOC_MODE_MASK                                           0x00000f00
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID3_WRITE_ALLOC_MODE_SHIFT                                          12
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID3_WRITE_ALLOC_MODE_MASK                                           0x0000f000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID4_WRITE_ALLOC_MODE_SHIFT                                          16
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID4_WRITE_ALLOC_MODE_MASK                                           0x000f0000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID5_WRITE_ALLOC_MODE_SHIFT                                          20
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID5_WRITE_ALLOC_MODE_MASK                                           0x00f00000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID6_WRITE_ALLOC_MODE_SHIFT                                          24
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID6_WRITE_ALLOC_MODE_MASK                                           0x0f000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID7_WRITE_ALLOC_MODE_SHIFT                                          28
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE0_PARTID7_WRITE_ALLOC_MODE_MASK                                           0xf0000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1                            0x0230
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID8_WRITE_ALLOC_MODE_SHIFT                                          0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID8_WRITE_ALLOC_MODE_MASK                                           0x0000000f
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID9_WRITE_ALLOC_MODE_SHIFT                                          4
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID9_WRITE_ALLOC_MODE_MASK                                           0x000000f0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID10_WRITE_ALLOC_MODE_SHIFT                                         8
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID10_WRITE_ALLOC_MODE_MASK                                          0x00000f00
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID11_WRITE_ALLOC_MODE_SHIFT                                         12
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID11_WRITE_ALLOC_MODE_MASK                                          0x0000f000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID12_WRITE_ALLOC_MODE_SHIFT                                         16
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID12_WRITE_ALLOC_MODE_MASK                                          0x000f0000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID13_WRITE_ALLOC_MODE_SHIFT                                         20
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID13_WRITE_ALLOC_MODE_MASK                                          0x00f00000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID14_WRITE_ALLOC_MODE_SHIFT                                         24
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID14_WRITE_ALLOC_MODE_MASK                                          0x0f000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID15_WRITE_ALLOC_MODE_SHIFT                                         28
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE1_PARTID15_WRITE_ALLOC_MODE_MASK                                          0xf0000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2                            0x0234
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID16_WRITE_ALLOC_MODE_SHIFT                                         0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID16_WRITE_ALLOC_MODE_MASK                                          0x0000000f
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID17_WRITE_ALLOC_MODE_SHIFT                                         4
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID17_WRITE_ALLOC_MODE_MASK                                          0x000000f0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID18_WRITE_ALLOC_MODE_SHIFT                                         8
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID18_WRITE_ALLOC_MODE_MASK                                          0x00000f00
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID19_WRITE_ALLOC_MODE_SHIFT                                         12
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID19_WRITE_ALLOC_MODE_MASK                                          0x0000f000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID20_WRITE_ALLOC_MODE_SHIFT                                         16
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID20_WRITE_ALLOC_MODE_MASK                                          0x000f0000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID21_WRITE_ALLOC_MODE_SHIFT                                         20
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID21_WRITE_ALLOC_MODE_MASK                                          0x00f00000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID22_WRITE_ALLOC_MODE_SHIFT                                         24
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID22_WRITE_ALLOC_MODE_MASK                                          0x0f000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID23_WRITE_ALLOC_MODE_SHIFT                                         28
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE2_PARTID23_WRITE_ALLOC_MODE_MASK                                          0xf0000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3                            0x0238
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID24_WRITE_ALLOC_MODE_SHIFT                                         0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID24_WRITE_ALLOC_MODE_MASK                                          0x0000000f
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID25_WRITE_ALLOC_MODE_SHIFT                                         4
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID25_WRITE_ALLOC_MODE_MASK                                          0x000000f0
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID26_WRITE_ALLOC_MODE_SHIFT                                         8
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID26_WRITE_ALLOC_MODE_MASK                                          0x00000f00
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID27_WRITE_ALLOC_MODE_SHIFT                                         12
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID27_WRITE_ALLOC_MODE_MASK                                          0x0000f000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID28_WRITE_ALLOC_MODE_SHIFT                                         16
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID28_WRITE_ALLOC_MODE_MASK                                          0x000f0000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID29_WRITE_ALLOC_MODE_SHIFT                                         20
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID29_WRITE_ALLOC_MODE_MASK                                          0x00f00000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID30_WRITE_ALLOC_MODE_SHIFT                                         24
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID30_WRITE_ALLOC_MODE_MASK                                          0x0f000000
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID31_WRITE_ALLOC_MODE_SHIFT                                         28
#define UHA_CFG_PARTID_WRITE_ALLOC_MODE3_PARTID31_WRITE_ALLOC_MODE_MASK                                          0xf0000000
#define UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA                         0x023c
#define UHA_CFG_PARTID_SPC_RD_DRAMC_ENA                             0x0240
#define UHA_CFG_PARTID_SPC_RD_DRAMC_ENA_PARTID_SPC_RD_DRAMC_ENA_SHIFT                                            0
#define UHA_CFG_PARTID_SPC_RD_DRAMC_ENA_PARTID_SPC_RD_DRAMC_ENA_MASK                                             0x00000001
#define UHA_CFG_SAME_PARTID_REPLACE_ENA                             0x0244
#define UHA_CFG_SAME_PRI_STICKY_ENA                                 0x0248
#define UHA_CFG_PARTID_BYPASSUHA_ENA                                0x024c
#define UHA_CFG_PCQ_RESERVED_NUM_SINGLE                             0x0250
#define UHA_CFG_PCQ_RESERVED_NUM_SINGLE_PCQ_RESERVED_NUM_SINGLE_SHIFT                                            0
#define UHA_CFG_PCQ_RESERVED_NUM_SINGLE_PCQ_RESERVED_NUM_SINGLE_MASK                                             0x000000ff
#define UHA_CFG_PCQ_RESERVED_NUM_DOUBLE                             0x0254
#define UHA_CFG_PCQ_RESERVED_NUM_DOUBLE_PCQ_RESERVED_NUM_DOUBLE_SHIFT                                            0
#define UHA_CFG_PCQ_RESERVED_NUM_DOUBLE_PCQ_RESERVED_NUM_DOUBLE_MASK                                             0x000000ff
#define UHA_CFG_WTB_RESETVED_NUM                                    0x0258
#define UHA_CFG_WTB_RESETVED_NUM_WTB_RESERVED_NUM_SHIFT                                                          0
#define UHA_CFG_WTB_RESETVED_NUM_WTB_RESERVED_NUM_MASK                                                           0x0000003f
#define UHA_CFG_WVB_RESERVED_NUM                                    0x025c
#define UHA_CFG_WVB_RESERVED_NUM_WVB_RESERVED_NUM_SHIFT                                                          0
#define UHA_CFG_WVB_RESERVED_NUM_WVB_RESERVED_NUM_MASK                                                           0x0000003f
#define UHA_CFG_WRITEUNIQUE_ALLOC_MODE                              0x0260
#define UHA_CFG_WRITEUNIQUE_ALLOC_MODE_WRITEUNIQUE_ALLOC_MODE_SHIFT                                              0
#define UHA_CFG_WRITEUNIQUE_ALLOC_MODE_WRITEUNIQUE_ALLOC_MODE_MASK                                               0x00000001
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0                          0x0268
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID0_RD_SW_INITIAL_RRPV_SHIFT                                      0
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID0_RD_SW_INITIAL_RRPV_MASK                                       0x00000003
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID1_RD_SW_INITIAL_RRPV_SHIFT                                      2
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID1_RD_SW_INITIAL_RRPV_MASK                                       0x0000000c
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID2_RD_SW_INITIAL_RRPV_SHIFT                                      4
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID2_RD_SW_INITIAL_RRPV_MASK                                       0x00000030
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID3_RD_SW_INITIAL_RRPV_SHIFT                                      6
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID3_RD_SW_INITIAL_RRPV_MASK                                       0x000000c0
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID4_RD_SW_INITIAL_RRPV_SHIFT                                      8
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID4_RD_SW_INITIAL_RRPV_MASK                                       0x00000300
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID5_RD_SW_INITIAL_RRPV_SHIFT                                      10
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID5_RD_SW_INITIAL_RRPV_MASK                                       0x00000c00
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID6_RD_SW_INITIAL_RRPV_SHIFT                                      12
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID6_RD_SW_INITIAL_RRPV_MASK                                       0x00003000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID7_RD_SW_INITIAL_RRPV_SHIFT                                      14
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID7_RD_SW_INITIAL_RRPV_MASK                                       0x0000c000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID8_RD_SW_INITIAL_RRPV_SHIFT                                      16
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID8_RD_SW_INITIAL_RRPV_MASK                                       0x00030000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID9_RD_SW_INITIAL_RRPV_SHIFT                                      18
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID9_RD_SW_INITIAL_RRPV_MASK                                       0x000c0000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID10_RD_SW_INITIAL_RRPV_SHIFT                                     20
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID10_RD_SW_INITIAL_RRPV_MASK                                      0x00300000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID11_RD_SW_INITIAL_RRPV_SHIFT                                     22
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID11_RD_SW_INITIAL_RRPV_MASK                                      0x00c00000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID12_RD_SW_INITIAL_RRPV_SHIFT                                     24
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID12_RD_SW_INITIAL_RRPV_MASK                                      0x03000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID13_RD_SW_INITIAL_RRPV_SHIFT                                     26
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID13_RD_SW_INITIAL_RRPV_MASK                                      0x0c000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID14_RD_SW_INITIAL_RRPV_SHIFT                                     28
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID14_RD_SW_INITIAL_RRPV_MASK                                      0x30000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID15_RD_SW_INITIAL_RRPV_SHIFT                                     30
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0_PARTID15_RD_SW_INITIAL_RRPV_MASK                                      0xc0000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1                          0x026c
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID16_RD_SW_INITIAL_RRPV_SHIFT                                     0
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID16_RD_SW_INITIAL_RRPV_MASK                                      0x00000003
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID17_RD_SW_INITIAL_RRPV_SHIFT                                     2
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID17_RD_SW_INITIAL_RRPV_MASK                                      0x0000000c
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID18_RD_SW_INITIAL_RRPV_SHIFT                                     4
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID18_RD_SW_INITIAL_RRPV_MASK                                      0x00000030
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID19_RD_SW_INITIAL_RRPV_SHIFT                                     6
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID19_RD_SW_INITIAL_RRPV_MASK                                      0x000000c0
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID20_RD_SW_INITIAL_RRPV_SHIFT                                     8
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID20_RD_SW_INITIAL_RRPV_MASK                                      0x00000300
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID21_RD_SW_INITIAL_RRPV_SHIFT                                     10
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID21_RD_SW_INITIAL_RRPV_MASK                                      0x00000c00
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID22_RD_SW_INITIAL_RRPV_SHIFT                                     12
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID22_RD_SW_INITIAL_RRPV_MASK                                      0x00003000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID23_RD_SW_INITIAL_RRPV_SHIFT                                     14
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID23_RD_SW_INITIAL_RRPV_MASK                                      0x0000c000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID24_RD_SW_INITIAL_RRPV_SHIFT                                     16
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID24_RD_SW_INITIAL_RRPV_MASK                                      0x00030000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID25_RD_SW_INITIAL_RRPV_SHIFT                                     18
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID25_RD_SW_INITIAL_RRPV_MASK                                      0x000c0000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID26_RD_SW_INITIAL_RRPV_SHIFT                                     20
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID26_RD_SW_INITIAL_RRPV_MASK                                      0x00300000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID27_RD_SW_INITIAL_RRPV_SHIFT                                     22
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID27_RD_SW_INITIAL_RRPV_MASK                                      0x00c00000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID28_RD_SW_INITIAL_RRPV_SHIFT                                     24
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID28_RD_SW_INITIAL_RRPV_MASK                                      0x03000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID29_RD_SW_INITIAL_RRPV_SHIFT                                     26
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID29_RD_SW_INITIAL_RRPV_MASK                                      0x0c000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID30_RD_SW_INITIAL_RRPV_SHIFT                                     28
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID30_RD_SW_INITIAL_RRPV_MASK                                      0x30000000
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID31_RD_SW_INITIAL_RRPV_SHIFT                                     30
#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV1_PARTID31_RD_SW_INITIAL_RRPV_MASK                                      0xc0000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0                          0x0270
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID0_WR_SW_INITIAL_RRPV_SHIFT                                      0
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID0_WR_SW_INITIAL_RRPV_MASK                                       0x00000003
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID1_WR_SW_INITIAL_RRPV_SHIFT                                      2
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID1_WR_SW_INITIAL_RRPV_MASK                                       0x0000000c
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID2_WR_SW_INITIAL_RRPV_SHIFT                                      4
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID2_WR_SW_INITIAL_RRPV_MASK                                       0x00000030
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID3_WR_SW_INITIAL_RRPV_SHIFT                                      6
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID3_WR_SW_INITIAL_RRPV_MASK                                       0x000000c0
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID4_WR_SW_INITIAL_RRPV_SHIFT                                      8
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID4_WR_SW_INITIAL_RRPV_MASK                                       0x00000300
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID5_WR_SW_INITIAL_RRPV_SHIFT                                      10
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID5_WR_SW_INITIAL_RRPV_MASK                                       0x00000c00
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID6_WR_SW_INITIAL_RRPV_SHIFT                                      12
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID6_WR_SW_INITIAL_RRPV_MASK                                       0x00003000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID7_WR_SW_INITIAL_RRPV_SHIFT                                      14
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID7_WR_SW_INITIAL_RRPV_MASK                                       0x0000c000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID8_WR_SW_INITIAL_RRPV_SHIFT                                      16
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID8_WR_SW_INITIAL_RRPV_MASK                                       0x00030000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID9_WR_SW_INITIAL_RRPV_SHIFT                                      18
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID9_WR_SW_INITIAL_RRPV_MASK                                       0x000c0000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID10_WR_SW_INITIAL_RRPV_SHIFT                                     20
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID10_WR_SW_INITIAL_RRPV_MASK                                      0x00300000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID11_WR_SW_INITIAL_RRPV_SHIFT                                     22
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID11_WR_SW_INITIAL_RRPV_MASK                                      0x00c00000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID12_WR_SW_INITIAL_RRPV_SHIFT                                     24
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID12_WR_SW_INITIAL_RRPV_MASK                                      0x03000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID13_WR_SW_INITIAL_RRPV_SHIFT                                     26
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID13_WR_SW_INITIAL_RRPV_MASK                                      0x0c000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID14_WR_SW_INITIAL_RRPV_SHIFT                                     28
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID14_WR_SW_INITIAL_RRPV_MASK                                      0x30000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID15_WR_SW_INITIAL_RRPV_SHIFT                                     30
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV0_PARTID15_WR_SW_INITIAL_RRPV_MASK                                      0xc0000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1                          0x0274
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID16_WR_SW_INITIAL_RRPV_SHIFT                                     0
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID16_WR_SW_INITIAL_RRPV_MASK                                      0x00000003
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID17_WR_SW_INITIAL_RRPV_SHIFT                                     2
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID17_WR_SW_INITIAL_RRPV_MASK                                      0x0000000c
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID18_WR_SW_INITIAL_RRPV_SHIFT                                     4
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID18_WR_SW_INITIAL_RRPV_MASK                                      0x00000030
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID19_WR_SW_INITIAL_RRPV_SHIFT                                     6
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID19_WR_SW_INITIAL_RRPV_MASK                                      0x000000c0
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID20_WR_SW_INITIAL_RRPV_SHIFT                                     8
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID20_WR_SW_INITIAL_RRPV_MASK                                      0x00000300
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID21_WR_SW_INITIAL_RRPV_SHIFT                                     10
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID21_WR_SW_INITIAL_RRPV_MASK                                      0x00000c00
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID22_WR_SW_INITIAL_RRPV_SHIFT                                     12
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID22_WR_SW_INITIAL_RRPV_MASK                                      0x00003000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID23_WR_SW_INITIAL_RRPV_SHIFT                                     14
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID23_WR_SW_INITIAL_RRPV_MASK                                      0x0000c000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID24_WR_SW_INITIAL_RRPV_SHIFT                                     16
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID24_WR_SW_INITIAL_RRPV_MASK                                      0x00030000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID25_WR_SW_INITIAL_RRPV_SHIFT                                     18
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID25_WR_SW_INITIAL_RRPV_MASK                                      0x000c0000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID26_WR_SW_INITIAL_RRPV_SHIFT                                     20
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID26_WR_SW_INITIAL_RRPV_MASK                                      0x00300000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID27_WR_SW_INITIAL_RRPV_SHIFT                                     22
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID27_WR_SW_INITIAL_RRPV_MASK                                      0x00c00000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID28_WR_SW_INITIAL_RRPV_SHIFT                                     24
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID28_WR_SW_INITIAL_RRPV_MASK                                      0x03000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID29_WR_SW_INITIAL_RRPV_SHIFT                                     26
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID29_WR_SW_INITIAL_RRPV_MASK                                      0x0c000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID30_WR_SW_INITIAL_RRPV_SHIFT                                     28
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID30_WR_SW_INITIAL_RRPV_MASK                                      0x30000000
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID31_WR_SW_INITIAL_RRPV_SHIFT                                     30
#define UHA_CFG_PARTID_WR_SW_INITIAL_RRPV1_PARTID31_WR_SW_INITIAL_RRPV_MASK                                      0xc0000000
#define UHA_CFG_VWDB_TH_LVL0                                        0x0278
#define UHA_CFG_VWDB_TH_LVL1                                        0x027c
#define UHA_CFG_VWDB_TH_LVL2                                        0x0280
#define UHA_CFG_VWDB_TH_LVL3                                        0x0284
#define UHA_CFG_VWDB_TH_LVL4                                        0x0288
#define UHA_CFG_VWDB_TH_LVL5                                        0x028c
#define UHA_CFG_VWDB_TH_LVL6                                        0x0290
#define UHA_CFG_VWDB_TH_LVL7                                        0x0294
#define UHA_CFG_VWDB_TH_SEL                                         0x0298
#define UHA_CFG_VWDB_TH_SEL_VWDB_TH_SEL_SHIFT                                                                    0
#define UHA_CFG_VWDB_TH_SEL_VWDB_TH_SEL_MASK                                                                     0x00000001
#define UHA_CFG_SEQUENTIAL_HINT_SUPPORT_ENA                         0x029c
#define UHA_CFG_SEQUENTIAL_HINT_SUPPORT_ENA_SEQUENTIAL_HINT_SUPPORT_ENA_SHIFT                                    0
#define UHA_CFG_SEQUENTIAL_HINT_SUPPORT_ENA_SEQUENTIAL_HINT_SUPPORT_ENA_MASK                                     0x00000001
#define UHA_CFG_VWDB_SUPPORT_ENA                                    0x02a0
#define UHA_CFG_VWDB_SUPPORT_ENA_VWDB_SUPPORT_ENA_SHIFT                                                          0
#define UHA_CFG_VWDB_SUPPORT_ENA_VWDB_SUPPORT_ENA_MASK                                                           0x00000001
#define UHA_CFG_SW_ECC_ERR_INSERT_EN                                0x02a4
#define UHA_CFG_SW_ECC_ERR_INSERT_EN_SW_ECC_ERR_INSERT_EN_SHIFT                                                  0
#define UHA_CFG_SW_ECC_ERR_INSERT_TYPE                              0x02a8
#define UHA_CFG_SW_ECC_ERR_INSERT_TYPE_SW_ECC_ERR_INSERT_TYPE_SHIFT                                              0
#define UHA_CFG_SW_ECC_ERR_INSERT_TYPE_SW_ECC_ERR_INSERT_TYPE_MASK                                               0x00000001
#define UHA_CFG_SW_ECC_ERR_INSERT_SET                               0x02ac
#define UHA_CFG_SW_ECC_ERR_INSERT_SET_SW_ECC_ERR_INSERT_SET_SHIFT                                                0
#define UHA_CFG_SW_ECC_ERR_INSERT_SET_SW_ECC_ERR_INSERT_SET_MASK                                                 0x00001fff
#define UHA_CFG_SW_ECC_ERR_INSERT_WAY_MAP                           0x02b0
#define UHA_CFG_PCQ_TOKEN_USE2_RESERVED                             0x02b4
#define UHA_CFG_PCQ_TOKEN_USE2_RESERVED_PCQ_TOKEN_USE2_RESERVED_SHIFT                                            0
#define UHA_CFG_PCQ_TOKEN_USE2_RESERVED_PCQ_TOKEN_USE2_RESERVED_MASK                                             0x000000ff
#define UHA_CFG_CFGCMO_INARB_QOS_TH                                 0x02b8
#define UHA_CFG_CFGCMO_INARB_QOS_TH_CFGCMO_INARB_QOS_TH_SHIFT                                                    0
#define UHA_CFG_CFGCMO_INARB_QOS_TH_CFGCMO_INARB_QOS_TH_MASK                                                     0x0000000f
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_DIS_INTR_ENA             0x02bc
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_DIS_INTR_ENA_WRITEEVICT_HIT_ACPU_ACCESS_DIS_INTR_ENA_SHIFT            0
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_DIS_INTR_ENA_WRITEEVICT_HIT_ACPU_ACCESS_DIS_INTR_ENA_MASK             0x00000001
#define UHA_CFG_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA                 0x02c0
#define UHA_CFG_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA_SHIFT                    0
#define UHA_CFG_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA_MASK                     0x00000001
#define UHA_CFG_DSU_WR_HIT_ACPU_ACCESS_DIS_INTR_ENA                 0x02c4
#define UHA_CFG_DSU_WR_HIT_ACPU_ACCESS_DIS_INTR_ENA_DSU_WR_HIT_ACPU_ACCESS_DIS_INTR_ENA_SHIFT                    0
#define UHA_CFG_DSU_WR_HIT_ACPU_ACCESS_DIS_INTR_ENA_DSU_WR_HIT_ACPU_ACCESS_DIS_INTR_ENA_MASK                     0x00000001
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_ENA_INTR_ENA             0x02c8
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_ENA_INTR_ENA_WRITEEVICT_HIT_ACPU_ACCESS_ENA_INTR_ENA_SHIFT            0
#define UHA_CFG_WRITEEVICT_HIT_ACPU_ACCESS_ENA_INTR_ENA_WRITEEVICT_HIT_ACPU_ACCESS_ENA_INTR_ENA_MASK             0x00000001
#define UHA_CFG_TAG_SINGLE_ERR_INTR_ENA                             0x02cc
#define UHA_CFG_TAG_SINGLE_ERR_INTR_ENA_TAG_SINGLE_ERR_INTR_ENA_SHIFT                                            0
#define UHA_CFG_TAG_SINGLE_ERR_INTR_ENA_TAG_SINGLE_ERR_INTR_ENA_MASK                                             0x00000001
#define UHA_CFG_TAG_SINGLE_ERR_WATERLVL                             0x02d0
#define UHA_CFG_TAG_SINGLE_ERR_WATERLVL_TAG_SINGLE_ERR_WATERLVL_SHIFT                                            0
#define UHA_CFG_TAG_SINGLE_ERR_WATERLVL_TAG_SINGLE_ERR_WATERLVL_MASK                                             0x0000001f
#define UHA_CFG_TAG_SINGLE_ERR_CNT                                  0x02d4
#define UHA_CFG_TAG_SINGLE_ERR_CNT_TAG_SINGLE_ERR_CNT_SHIFT                                                      0
#define UHA_CFG_TAG_SINGLE_ERR_CNT_TAG_SINGLE_ERR_CNT_MASK                                                       0x0000001f
#define UHA_CFG_TAG_SINGLE_ERR_CNT_CLR                              0x02d8
#define UHA_CFG_TAG_SINGLE_ERR_CNT_CLR_TAG_SINGLE_ERR_CNT_CLR_SHIFT                                              0
#define UHA_CFG_HIT_DIFF_PARTID_INTR_ENA                            0x02dc
#define UHA_CFG_HIT_DIFF_PARTID_INTR_ENA_HIT_DIFF_PARTID_INTR_ENA_SHIFT                                          0
#define UHA_CFG_HIT_DIFF_PARTID_INTR_ENA_HIT_DIFF_PARTID_INTR_ENA_MASK                                           0x00000001
#define UHA_CFG_TAG_INVALID_EN                                      0x02e0
#define UHA_CFG_TAG_INVALID_EN_TAG_INVALID_EN_SHIFT                                                              0
#define UHA_CFG_TAG_INVALID_WAY_MAP                                 0x02e4
#define UHA_CFG_TAG_INVALID_DONE                                    0x02e8
#define UHA_CFG_TAG_INVALID_DONE_TAG_INVALID_DONE_SHIFT                                                          0
#define UHA_CFG_TAG_INVALID_DONE_TAG_INVALID_DONE_MASK                                                           0x00000001
#define UHA_CFG_BRRIP_TH                                            0x02ec
#define UHA_CFG_BRRIP_TH_BRRIP_TH_SHIFT                                                                          0
#define UHA_CFG_BRRIP_TH_BRRIP_TH_MASK                                                                           0x0000ffff
#define UHA_CFG_BIP_TH                                              0x02f0
#define UHA_CFG_BIP_TH_BIP_TH_SHIFT                                                                              0
#define UHA_CFG_BIP_TH_BIP_TH_MASK                                                                               0x0000ffff
#define UHA_CFG_COV_CUPCMO_CLEANSH_ENA                              0x02f4
#define UHA_CFG_COV_CUPCMO_CLEANSH_ENA_COV_CUPCMO_CLEANSH_ENA_SHIFT                                              0
#define UHA_CFG_COV_CUPCMO_CLEANSH_ENA_COV_CUPCMO_CLEANSH_ENA_MASK                                               0x00000001
#define UHA_CFG_UHA_DIRTY_LINE_CNT                                  0x02f8
#define UHA_CFG_UHA_DIRTY_LINE_CNT_UHA_DIRTY_LINE_CNT_SHIFT                                                      0
#define UHA_CFG_UHA_DIRTY_LINE_CNT_UHA_DIRTY_LINE_CNT_MASK                                                       0x0001ffff
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT                         0x02fc
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_UHA_RRPV_MAX_DIRTY_LINE_CNT_SHIFT                                    0
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_UHA_RRPV_MAX_DIRTY_LINE_CNT_MASK                                     0x0001ffff
#define UHA_CFG_UHA_DIRTY_LINE_CNT_ENA                              0x0300
#define UHA_CFG_UHA_DIRTY_LINE_CNT_ENA_UHA_DIRTY_LINE_CNT_ENA_SHIFT                                              0
#define UHA_CFG_UHA_DIRTY_LINE_CNT_ENA_UHA_DIRTY_LINE_CNT_ENA_MASK                                               0x00000001
#define UHA_CFG_UHA_DIRTY_LINE_CNT_CLR                              0x0304
#define UHA_CFG_UHA_DIRTY_LINE_CNT_CLR_UHA_DIRTY_LINE_CNT_CLR_SHIFT                                              0
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA                     0x0308
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA_SHIFT                            0
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA_MASK                             0x00000001
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_CLR                     0x030c
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_CLR_UHA_RRPV_MAX_DIRTY_LINE_CNT_CLR_SHIFT                            0
#define UHA_CFG_SAME_ADDR_DIFF_NS_INTR_ENA                          0x0310
#define UHA_CFG_SAME_ADDR_DIFF_NS_INTR_ENA_SAME_ADDR_DIFF_NS_INTR_ENA_SHIFT                                      0
#define UHA_CFG_SAME_ADDR_DIFF_NS_INTR_ENA_SAME_ADDR_DIFF_NS_INTR_ENA_MASK                                       0x00000001
#define UHA_CFG_PARTID_QUOTA_CNT_CLR                                0x0314
#define UHA_CFG_PARTID_QUOTA_CNT_CLR_PARTID_QUOTA_CNT_CLR_SHIFT                                                  0
#define UHA_CFG_PARTID_RD_SW_REPLACEMENT_ENA                        0x0318
#define UHA_CFG_PARTID_WR_SW_REPLACEMENT_ENA                        0x031c
#define UHA_CFG_WRITEUNIQUE_SW_REPLACEMENT_ENA                      0x0320
#define UHA_CFG_WRITEUNIQUE_SW_REPLACEMENT_ENA_WRITEUNIQUE_SW_REPLACEMENT_ENA_SHIFT                              0
#define UHA_CFG_WRITEUNIQUE_SW_REPLACEMENT_ENA_WRITEUNIQUE_SW_REPLACEMENT_ENA_MASK                               0x00000001
#define UHA_CFG_WRITEUNIQUE_SW_INITIAL_RRPV                         0x0324
#define UHA_CFG_WRITEUNIQUE_SW_INITIAL_RRPV_WRITEUNIQUE_SW_INITIAL_RRPV_SHIFT                                    0
#define UHA_CFG_WRITEUNIQUE_SW_INITIAL_RRPV_WRITEUNIQUE_SW_INITIAL_RRPV_MASK                                     0x00000003
#define UHA_CFG_WRITEUNIQUE_DYN_MODIFIED_ENA                        0x0328
#define UHA_CFG_WRITEUNIQUE_DYN_MODIFIED_ENA_WRITEUNIQUE_DYN_MODIFIED_ENA_SHIFT                                  0
#define UHA_CFG_WRITEUNIQUE_DYN_MODIFIED_ENA_WRITEUNIQUE_DYN_MODIFIED_ENA_MASK                                   0x00000001
#define UHA_CFG_VICTIM_WAYBIND_PRIORITY_ENA                         0x032c
#define UHA_CFG_VICTIM_SAME_RRPV_CLEAN_FIRST_ENA                    0x0330
#define UHA_CFG_UHA_DIRTY_LINE_CNT_PARTID_SEL                       0x0334
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_PARTID_SEL              0x0338
#define UHA_CFG_UHA_LINE_CNT                                        0x033c
#define UHA_CFG_UHA_LINE_CNT_ENA                                    0x0340
#define UHA_CFG_UHA_LINE_CNT_ENA_UHA_LINE_CNT_ENA_SHIFT                                                          0
#define UHA_CFG_UHA_LINE_CNT_ENA_UHA_LINE_CNT_ENA_MASK                                                           0x00000001
#define UHA_CFG_UHA_LINE_CNT_CLR                                    0x0344
#define UHA_CFG_UHA_LINE_CNT_CLR_UHA_LINE_CNT_CLR_SHIFT                                                          0
#define UHA_CFG_VWDB_TH_ISO_EN                                      0x0348
#define UHA_CFG_VWDB_TH_ISO_EN_VWDB_TH_ISO_EN_SHIFT                                                              0
#define UHA_CFG_VWDB_TH_ISO_EN_VWDB_TH_ISO_EN_MASK                                                               0x00000001
#define UHA_CFG_VWDB_TH                                             0x034c
#define UHA_CFG_VWDB_TH_VWDB_TH_SHIFT                                                                            0
#define UHA_CFG_VWDB_TH_VWDB_TH_MASK                                                                             0x000000ff
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL0                       0x0350
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL1                       0x0354
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL2                       0x0358
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL3                       0x035c
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL4                       0x0360
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL5                       0x0364
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL6                       0x0368
#define UHA_CFG_VWDB_URGENCY_LVL_UP_WATERLVL7                       0x036c
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL0                       0x0370
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL1                       0x0374
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL2                       0x0378
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL3                       0x037c
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL4                       0x0380
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL5                       0x0384
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL6                       0x0388
#define UHA_CFG_VWDB_URGENCY_LVL_DN_WATERLVL7                       0x038c
#define UHA_CFG_PURE_VICTIM_ENA                                     0x0390
#define UHA_CFG_DRQ_WATERLVL_QNAP                                   0x0394
#define UHA_CFG_DRQ_WATERLVL_QNAP_DRQ_WATERLVL_QNAP_SHIFT                                                        0
#define UHA_CFG_DRQ_WATERLVL_QNAP_DRQ_WATERLVL_QNAP_MASK                                                         0x0000001f
#define UHA_CFG_PARTID_LINE_CNT_SW_UPD_ENA                          0x0398
#define UHA_CFG_PARTID_LINE_CNT_SW_UPD_ENA_PARTID_LINE_CNT_SW_UPD_ENA_SHIFT                                      0
#define UHA_CFG_PARTID0_LINE_CNT_SW_UPD_VALUE                       0x039c
#define UHA_CFG_PARTID1_LINE_CNT_SW_UPD_VALUE                       0x03a0
#define UHA_CFG_PARTID2_LINE_CNT_SW_UPD_VALUE                       0x03a4
#define UHA_CFG_PARTID3_LINE_CNT_SW_UPD_VALUE                       0x03a8
#define UHA_CFG_PARTID4_LINE_CNT_SW_UPD_VALUE                       0x03ac
#define UHA_CFG_PARTID5_LINE_CNT_SW_UPD_VALUE                       0x03b0
#define UHA_CFG_PARTID6_LINE_CNT_SW_UPD_VALUE                       0x03b4
#define UHA_CFG_PARTID7_LINE_CNT_SW_UPD_VALUE                       0x03b8
#define UHA_CFG_PARTID8_LINE_CNT_SW_UPD_VALUE                       0x03bc
#define UHA_CFG_PARTID9_LINE_CNT_SW_UPD_VALUE                       0x03c0
#define UHA_CFG_PARTID10_LINE_CNT_SW_UPD_VALUE                      0x03c4
#define UHA_CFG_PARTID11_LINE_CNT_SW_UPD_VALUE                      0x03c8
#define UHA_CFG_PARTID12_LINE_CNT_SW_UPD_VALUE                      0x03cc
#define UHA_CFG_PARTID13_LINE_CNT_SW_UPD_VALUE                      0x03d0
#define UHA_CFG_PARTID14_LINE_CNT_SW_UPD_VALUE                      0x03d4
#define UHA_CFG_PARTID15_LINE_CNT_SW_UPD_VALUE                      0x03d8
#define UHA_CFG_PARTID16_LINE_CNT_SW_UPD_VALUE                      0x03dc
#define UHA_CFG_PARTID17_LINE_CNT_SW_UPD_VALUE                      0x03e0
#define UHA_CFG_PARTID18_LINE_CNT_SW_UPD_VALUE                      0x03e4
#define UHA_CFG_PARTID19_LINE_CNT_SW_UPD_VALUE                      0x03e8
#define UHA_CFG_PARTID20_LINE_CNT_SW_UPD_VALUE                      0x03ec
#define UHA_CFG_PARTID21_LINE_CNT_SW_UPD_VALUE                      0x03f0
#define UHA_CFG_PARTID22_LINE_CNT_SW_UPD_VALUE                      0x03f4
#define UHA_CFG_PARTID23_LINE_CNT_SW_UPD_VALUE                      0x03f8
#define UHA_CFG_PARTID24_LINE_CNT_SW_UPD_VALUE                      0x03fc
#define UHA_CFG_PARTID25_LINE_CNT_SW_UPD_VALUE                      0x0400
#define UHA_CFG_PARTID26_LINE_CNT_SW_UPD_VALUE                      0x0404
#define UHA_CFG_PARTID27_LINE_CNT_SW_UPD_VALUE                      0x0408
#define UHA_CFG_PARTID28_LINE_CNT_SW_UPD_VALUE                      0x040c
#define UHA_CFG_PARTID29_LINE_CNT_SW_UPD_VALUE                      0x0410
#define UHA_CFG_PARTID30_LINE_CNT_SW_UPD_VALUE                      0x0414
#define UHA_CFG_PARTID31_LINE_CNT_SW_UPD_VALUE                      0x0418
#define UHA_CFG_UHA_DIRTY_LINE_CNT_SW_UPD_ENA                       0x041c
#define UHA_CFG_UHA_DIRTY_LINE_CNT_SW_UPD_ENA_UHA_DIRTY_LINE_CNT_SW_UPD_ENA_SHIFT                                0
#define UHA_CFG_UHA_DIRTY_LINE_CNT_SW_UPD_VALUE                     0x0420
#define UHA_CFG_UHA_DIRTY_LINE_CNT_SW_UPD_VALUE_UHA_DIRTY_LINE_CNT_SW_UPD_VALUE_SHIFT                            0
#define UHA_CFG_UHA_DIRTY_LINE_CNT_SW_UPD_VALUE_UHA_DIRTY_LINE_CNT_SW_UPD_VALUE_MASK                             0x0001ffff
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_ENA              0x0424
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_ENA_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_ENA_SHIFT              0
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_VALUE            0x0428
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_VALUE_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_VALUE_SHIFT          0
#define UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_VALUE_UHA_RRPV_MAX_DIRTY_LINE_CNT_SW_UPD_VALUE_MASK           0x0001ffff
#define UHA_CFG_UHA_LINE_CNT_SW_UPD_ENA                             0x042c
#define UHA_CFG_UHA_LINE_CNT_SW_UPD_ENA_UHA_LINE_CNT_SW_UPD_ENA_SHIFT                                            0
#define UHA_CFG_UHA_LINE_CNT_SW_UPD_VALUE                           0x0430
#define UHA_CFG_NONDSU_CFG_DIS_HIT_DSU_INTR_ENA                     0x0434
#define UHA_CFG_NONDSU_CFG_DIS_HIT_DSU_INTR_ENA_NONDSU_CFG_DIS_HIT_DSU_INTR_ENA_SHIFT                            0
#define UHA_CFG_NONDSU_CFG_DIS_HIT_DSU_INTR_ENA_NONDSU_CFG_DIS_HIT_DSU_INTR_ENA_MASK                             0x00000001
#define UHA_CFG_TAG_DOUBLE_ECC_ERR_INTR_ENA                         0x0438
#define UHA_CFG_TAG_DOUBLE_ECC_ERR_INTR_ENA_TAG_DOUBLE_ECC_ERR_INTR_ENA_SHIFT                                    0
#define UHA_CFG_TAG_DOUBLE_ECC_ERR_INTR_ENA_TAG_DOUBLE_ECC_ERR_INTR_ENA_MASK                                     0x00000001
#define UHA_CFG_DRMAC_LAT                                           0x0500
#define UHA_CFG_DRMAC_LAT_CFG2DRAMC_REG_RD_LAT_O_SHIFT                                                           0
#define UHA_CFG_DRMAC_LAT_CFG2DRAMC_REG_RD_LAT_O_MASK                                                            0x00000001
#define UHA_CFG_DRMAC_LAT_CFG2DRAMC_REG_WR_LAT_O_SHIFT                                                           1
#define UHA_CFG_DRMAC_LAT_CFG2DRAMC_REG_WR_LAT_O_MASK                                                            0x00000006
#define UHA_CFG_DRAMC_RW_INTERLEAVE                                 0x0504
#define UHA_CFG_DRAMC_RW_INTERLEAVE_CFG2DRAMC_REG_RW_INTERLEAVE_O_SHIFT                                          0
#define UHA_CFG_DRAMC_RW_INTERLEAVE_CFG2DRAMC_REG_RW_INTERLEAVE_O_MASK                                           0x00000001
#define UHA_CFG_DRAMC_LAT_RECEIVE                                   0x0508
#define UHA_CFG_DRAMC_LAT_RECEIVE_DRAMC2CFG_REG_RECEIVED_I_SHIFT                                                 0
#define UHA_CFG_DRAMC_LAT_RECEIVE_DRAMC2CFG_REG_RECEIVED_I_MASK                                                  0x00000001
#define UHA_CFG_DRAMC_BYP_DISABLE                                   0x050c
#define UHA_CFG_DRAMC_BYP_DISABLE_DRMAC_DB_BYP_DISABLE_SHIFT                                                     0
#define UHA_CFG_DRAMC_BYP_DISABLE_DRMAC_DB_BYP_DISABLE_MASK                                                      0x00000001
#define UHA_CFG_DRAMC_BYP_DISABLE_DRAMC_TP_BYP_DISABLE_SHIFT                                                     4
#define UHA_CFG_DRAMC_BYP_DISABLE_DRAMC_TP_BYP_DISABLE_MASK                                                      0x00000010
#define UHA_CFG_DRAMC_ECCERROR_INJECT                               0x0510
#define UHA_CFG_DRAMC_ECCERROR_INJECT_CFG2DRAMC_REG_ECCERROR_INJECT_O_SHIFT                                      0
#define UHA_CFG_DRAMC_ECCERROR_INJECT_CFG2DRAMC_REG_ECCERROR_INJECT_O_MASK                                       0x00000003
#define UHA_CFG_RSP_DAT_ERR                                         0x0514
#define UHA_CFG_RSP_DAT_ERR_RSP_DAT_ERR_SHIFT                                                                    0
#define UHA_CFG_RSP_DAT_ERR_RSP_DAT_ERR_MASK                                                                     0x00000001
#define UHA_CFG_DRAMC_CANCEL_D1_EN                                  0x0518
#define UHA_CFG_DRAMC_CANCEL_D1_EN_DRAMC_CANCEL_D1_EN_SHIFT                                                      0
#define UHA_CFG_DRAMC_CANCEL_D1_EN_DRAMC_CANCEL_D1_EN_MASK                                                       0x00000001
#define UHA_CFG_DRAMC_DMEM_CLK_STRETCH_EN                           0x051c
#define UHA_CFG_DRAMC_DMEM_CLK_STRETCH_EN_DMEM_CLK_STRETCH_EN_SHIFT                                              0
#define UHA_CFG_DRAMC_DMEM_CLK_STRETCH_EN_DMEM_CLK_STRETCH_EN_MASK                                               0x00000001
#define UHA_CFG_MST_EDFS_BYPASS_EN                                  0x0600
#define UHA_CFG_MST_EDFS_BYPASS_EN_CFG2DB_EDFS_BYPASS_EN_O_SHIFT                                                 0
#define UHA_CFG_MST_EDFS_BYPASS_EN_CFG2DB_EDFS_BYPASS_EN_O_MASK                                                  0x00000001
#define UHA_CFG_DB_ECCERROR_INJECT                                  0x0604
#define UHA_CFG_DB_ECCERROR_INJECT_CFG2DB_ECCERROR_INJECT_O_SHIFT                                                0
#define UHA_CFG_DB_ECCERROR_INJECT_CFG2DB_ECCERROR_INJECT_O_MASK                                                 0x00000003
#define UHA_CFG_UHA_EVICT_QOS                                       0x0700
#define UHA_CFG_UHA_EVICT_QOS_CFG2PCQ_EVICT_QOS_O_SHIFT                                                          0
#define UHA_CFG_UHA_EVICT_QOS_CFG2PCQ_EVICT_QOS_O_MASK                                                           0x0000000f
#define UHA_CFG_ICQ_CFG_CMO_RETRY_BLOCK                             0x0708
#define UHA_CFG_ICQ_CFG_CMO_RETRY_BLOCK_CFG2PCQ_ICQ_CFG_CMO_RETRY_BLOCK_O_SHIFT                                  0
#define UHA_CFG_ICQ_CFG_CMO_RETRY_BLOCK_CFG2PCQ_ICQ_CFG_CMO_RETRY_BLOCK_O_MASK                                   0x00000001
#define UHA_CFG_PCQ_RETRY_BLOCK                                     0x070c
#define UHA_CFG_PCQ_RETRY_BLOCK_CFG2PCQ_RETRY_BLOCK_O_SHIFT                                                      0
#define UHA_CFG_PCQ_RETRY_BLOCK_CFG2PCQ_RETRY_BLOCK_O_MASK                                                       0x00000001
#define UHA_CFG_PCQ_PENDING_TOKEN_TH                                0x0710
#define UHA_CFG_PCQ_PENDING_TOKEN_TH_PCQ_PENDING_TOKEN_TH_SHIFT                                                  0
#define UHA_CFG_PCQ_PENDING_TOKEN_TH_PCQ_PENDING_TOKEN_TH_MASK                                                   0x0000003f
#define UHA_CFG_RAS_TIMEOUT_LINERAS_TIMEOUT_LINE                    0x0714
#define UHA_CFG_RAS_SEC_REPORT_THD                                  0x0718
#define UHA_CFG_RAS_SEC_REPORT_THD_RAS_SEC_REPORT_THD_SHIFT                                                      0
#define UHA_CFG_RAS_SEC_REPORT_THD_RAS_SEC_REPORT_THD_MASK                                                       0x0000003f
#define UHA_CFG_SEC_ERR_REPORT_ENABLE_ESEC_ERR_REPORT_ENABLE        0x071c
#define UHA_CFG_SEC_ERR_REPORT_ENABLE_ESEC_ERR_REPORT_ENABLE_SEC_ERROR_REPORT_ENABLESEC_ERROR_REPORT_ENABLE_SHIFT 0
#define UHA_CFG_SEC_ERR_REPORT_ENABLE_ESEC_ERR_REPORT_ENABLE_SEC_ERROR_REPORT_ENABLESEC_ERROR_REPORT_ENABLE_MASK  0x00000001
#define UHA_CFG_WE_DSU_HIT_CFG_ERR_RESP_ENA                         0x0720
#define UHA_CFG_WE_DSU_HIT_CFG_ERR_RESP_ENA_WE_DSU_HIT_CFG_ERROR_RESP_ENA_SHIFT                                  0
#define UHA_CFG_WE_DSU_HIT_CFG_ERR_RESP_ENA_WE_DSU_HIT_CFG_ERROR_RESP_ENA_MASK                                   0x00000001
#define UHA_CFG_RD_DSU_HIT_CFG_ERR_RESP_ENA                         0x0724
#define UHA_CFG_RD_DSU_HIT_CFG_ERR_RESP_ENA_RD_DSU_HIT_CFG_ERROR_RESP_ENA_SHIFT                                  0
#define UHA_CFG_RD_DSU_HIT_CFG_ERR_RESP_ENA_RD_DSU_HIT_CFG_ERROR_RESP_ENA_MASK                                   0x00000001
#define UHA_CFG_OT_DSU_HIT_CFG_ERROR_RESP_ENA                       0x0728
#define UHA_CFG_OT_DSU_HIT_CFG_ERROR_RESP_ENA_OT_DSU_HIT_CFG_ERROR_RESP_ENA_SHIFT                                0
#define UHA_CFG_OT_DSU_HIT_CFG_ERROR_RESP_ENA_OT_DSU_HIT_CFG_ERROR_RESP_ENA_MASK                                 0x00000001
#define UHA_CFG_PCQ_RAS_MEM_DEC_REPORT_EN                           0x072c
#define UHA_CFG_PCQ_RAS_MEM_DEC_REPORT_EN_PCQ_RAS_MEM_DEC_REPORT_EN_SHIFT                                        0
#define UHA_CFG_PCQ_RAS_MEM_DEC_REPORT_EN_PCQ_RAS_MEM_DEC_REPORT_EN_MASK                                         0x00000001
#define UHA_CFG_PCQ_RAS_OVERPKG_ERROR_REPORT_EN                     0x0730
#define UHA_CFG_PCQ_RAS_OVERPKG_ERROR_REPORT_EN_PCQ_RAS_OVERPKG_ERROR_REPORT_EN_SHIFT                            0
#define UHA_CFG_PCQ_RAS_OVERPKG_ERROR_REPORT_EN_PCQ_RAS_OVERPKG_ERROR_REPORT_EN_MASK                             0x00000001
#define UHA_CFG_PCQ_RAS_BUS_ERROR_REPORT_EN                         0x0734
#define UHA_CFG_PCQ_RAS_BUS_ERROR_REPORT_EN_PCQ_RAS_BUS_ERROR_REPORT_EN_SHIFT                                    0
#define UHA_CFG_PCQ_RAS_BUS_ERROR_REPORT_EN_PCQ_RAS_BUS_ERROR_REPORT_EN_MASK                                     0x00000001
#define UHA_CFG_M_TRANSCLASS_ENABLE                                 0x0800
#define UHA_CFG_M_TRANSCLASS_ENABLE_TRANSCLASS_ALLOWRETRY_ENABLE_SHIFT                                           4
#define UHA_CFG_M_TRANSCLASS_ENABLE_TRANSCLASS_ALLOWRETRY_ENABLE_MASK                                            0x00000ff0
#define UHA_CFG_M_TRANSCLASS0_THRD                                  0x0804
#define UHA_CFG_M_TRANSCLASS0_THRD_TRANSCLASS0_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS0_THRD_TRANSCLASS0_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS0_THRD_TRANSCLASS0_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS0_THRD_TRANSCLASS0_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS1_THRD                                  0x0808
#define UHA_CFG_M_TRANSCLASS1_THRD_TRANSCLASS1_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS1_THRD_TRANSCLASS1_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS1_THRD_TRANSCLASS1_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS1_THRD_TRANSCLASS1_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS2_THRD                                  0x080c
#define UHA_CFG_M_TRANSCLASS2_THRD_TRANSCLASS2_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS2_THRD_TRANSCLASS2_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS2_THRD_TRANSCLASS2_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS2_THRD_TRANSCLASS2_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS3_THRD                                  0x0810
#define UHA_CFG_M_TRANSCLASS3_THRD_TRANSCLASS3_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS3_THRD_TRANSCLASS3_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS3_THRD_TRANSCLASS3_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS3_THRD_TRANSCLASS3_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS4_THRD                                  0x0814
#define UHA_CFG_M_TRANSCLASS4_THRD_TRANSCLASS4_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS4_THRD_TRANSCLASS4_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS4_THRD_TRANSCLASS4_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS4_THRD_TRANSCLASS4_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS5_THRD                                  0x0818
#define UHA_CFG_M_TRANSCLASS5_THRD_TRANSCLASS5_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS5_THRD_TRANSCLASS5_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS5_THRD_TRANSCLASS5_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS5_THRD_TRANSCLASS5_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS6_THRD                                  0x081c
#define UHA_CFG_M_TRANSCLASS6_THRD_TRANSCLASS6_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS6_THRD_TRANSCLASS6_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS6_THRD_TRANSCLASS6_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS6_THRD_TRANSCLASS6_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS7_THRD                                  0x0820
#define UHA_CFG_M_TRANSCLASS7_THRD_TRANSCLASS7_PCGRT_THRD_SHIFT                                                  0
#define UHA_CFG_M_TRANSCLASS7_THRD_TRANSCLASS7_PCGRT_THRD_MASK                                                   0x000003ff
#define UHA_CFG_M_TRANSCLASS7_THRD_TRANSCLASS7_RETRY_THRD_SHIFT                                                  16
#define UHA_CFG_M_TRANSCLASS7_THRD_TRANSCLASS7_RETRY_THRD_MASK                                                   0x03ff0000
#define UHA_CFG_M_TRANSCLASS_RTY_TMO_ENA                            0x0824
#define UHA_CFG_M_TRANSCLASS_RTY_TMO_ENA_TRANSCLASS_RTY_TIMEOUT_ENABLE_SHIFT                                     0
#define UHA_CFG_M_TRANSCLASS_RTY_TMO_ENA_TRANSCLASS_RTY_TIMEOUT_ENABLE_MASK                                      0x00000001
#define UHA_CFG_M_TRANSCLASS0_RTY_TMO                               0x0828
#define UHA_CFG_M_TRANSCLASS0_RTY_TMO_TRANSCALSS0_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS0_RTY_TMO_TRANSCALSS0_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS0_RTY_TMO_TRANSCALSS0_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS0_RTY_TMO_TRANSCALSS0_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS1_RTY_TMO                               0x082c
#define UHA_CFG_M_TRANSCLASS1_RTY_TMO_TRANSCALSS1_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS1_RTY_TMO_TRANSCALSS1_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS1_RTY_TMO_TRANSCALSS1_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS1_RTY_TMO_TRANSCALSS1_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS2_RTY_TMO                               0x0830
#define UHA_CFG_M_TRANSCLASS2_RTY_TMO_TRANSCALSS2_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS2_RTY_TMO_TRANSCALSS2_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS2_RTY_TMO_TRANSCALSS2_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS2_RTY_TMO_TRANSCALSS2_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS3_RTY_TMO                               0x0834
#define UHA_CFG_M_TRANSCLASS3_RTY_TMO_TRANSCALSS3_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS3_RTY_TMO_TRANSCALSS3_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS3_RTY_TMO_TRANSCALSS3_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS3_RTY_TMO_TRANSCALSS3_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS4_RTY_TMO                               0x0838
#define UHA_CFG_M_TRANSCLASS4_RTY_TMO_TRANSCALSS4_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS4_RTY_TMO_TRANSCALSS4_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS4_RTY_TMO_TRANSCALSS4_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS4_RTY_TMO_TRANSCALSS4_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS5_RTY_TMO                               0x083c
#define UHA_CFG_M_TRANSCLASS5_RTY_TMO_TRANSCALSS5_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS5_RTY_TMO_TRANSCALSS5_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS5_RTY_TMO_TRANSCALSS5_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS5_RTY_TMO_TRANSCALSS5_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS6_RTY_TMO                               0x0840
#define UHA_CFG_M_TRANSCLASS6_RTY_TMO_TRANSCALSS6_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS6_RTY_TMO_TRANSCALSS6_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS6_RTY_TMO_TRANSCALSS6_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS6_RTY_TMO_TRANSCALSS6_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_TRANSCLASS7_RTY_TMO                               0x0844
#define UHA_CFG_M_TRANSCLASS7_RTY_TMO_TRANSCALSS7_RTY_TIMEOUT_SHIFT                                              0
#define UHA_CFG_M_TRANSCLASS7_RTY_TMO_TRANSCALSS7_RTY_TIMEOUT_MASK                                               0x0000ffff
#define UHA_CFG_M_TRANSCLASS7_RTY_TMO_TRANSCALSS7_PRI_SHIFT                                                      16
#define UHA_CFG_M_TRANSCLASS7_RTY_TMO_TRANSCALSS7_PRI_MASK                                                       0x00070000
#define UHA_CFG_M_ICQ_BYPASS_ENABLE                                 0x084c
#define UHA_CFG_M_ICQ_BYPASS_ENABLE_ICQ_BYPASS_ENABLE_SHIFT                                                      0
#define UHA_CFG_M_ICQ_BYPASS_ENABLE_ICQ_BYPASS_ENABLE_MASK                                                       0x00000001
#define UHA_CFG_M_ICQ_SCH_TIMEOUT_CFG                               0x0850
#define UHA_CFG_M_ICQ_SCH_TIMEOUT_CFG_ICQ_SCH_TIMER_SHIFT                                                        0
#define UHA_CFG_M_ICQ_SCH_TIMEOUT_CFG_ICQ_SCH_TIMER_MASK                                                         0x0fffffff
#define UHA_CFG_M_ICQ_SCH_TIMEOUT_CFG_ICQ_SCH_TIMER_ENABLE_SHIFT                                                 28
#define UHA_CFG_M_ICQ_SCH_TIMEOUT_CFG_ICQ_SCH_TIMER_ENABLE_MASK                                                  0x10000000
#define UHA_CFG_M_ICQ_FORCE_CLR_HZD_FLAG_CFG                        0x0854
#define UHA_CFG_M_ICQ_FORCE_CLR_HZD_FLAG_CFG_ICQ_FORCE_CLR_HZD_FLAG_SHIFT                                        0
#define UHA_CFG_M_ICQ_FORCE_CLR_HZD_FLAG_CFG_ICQ_FORCE_CLR_HZD_FLAG_MASK                                         0x00000001
#define UHA_CFG_M_ERF_CBUSY_MODE_CFG                                0x0858
#define UHA_CFG_M_ERF_CBUSY_MODE_CFG_ERF_CBUSY_MODE_SHIFT                                                        0
#define UHA_CFG_M_ERF_CBUSY_MODE_CFG_ERF_CBUSY_MODE_MASK                                                         0x00000003
#define UHA_CFG_M_ECFM_FC_MODE_CFG                                  0x085c
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_URG_LVL_MODE_SHIFT                                                       0
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_URG_LVL_MODE_MASK                                                        0x00000001
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_FC_ENA_SHIFT                                                             4
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_FC_ENA_MASK                                                              0x00000010
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_FC_MOD_SHIFT                                                             8
#define UHA_CFG_M_ECFM_FC_MODE_CFG_ECFM_FC_MOD_MASK                                                              0x00000300
#define UHA_CFG_M_ECFM_URG_LVL0_BW_TGT                              0x0860
#define UHA_CFG_M_ECFM_URG_LVL0_BW_TGT_ECFM_URG_LVL0_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL0_BW_TGT_ECFM_URG_LVL0_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL0_BW_TGT_ECFM_URG_LVL0_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL0_BW_TGT_ECFM_URG_LVL0_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SAT                              0x0864
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SAT_ECFM_URG_LVL0_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SAT_ECFM_URG_LVL0_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SCALE                            0x0868
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SCALE_ECFM_URG_LVL0_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL0_BW_SCALE_ECFM_URG_LVL0_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY0_URG_LVL                               0x086c
#define UHA_CFG_M_ECFM_CBUSY0_URG_LVL_ECFM_CBUSY0_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY0_URG_LVL_ECFM_CBUSY0_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL1_BW_TGT                              0x0870
#define UHA_CFG_M_ECFM_URG_LVL1_BW_TGT_ECFM_URG_LVL1_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL1_BW_TGT_ECFM_URG_LVL1_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL1_BW_TGT_ECFM_URG_LVL1_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL1_BW_TGT_ECFM_URG_LVL1_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SAT                              0x0874
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SAT_ECFM_URG_LVL1_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SAT_ECFM_URG_LVL1_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SCALE                            0x0878
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SCALE_ECFM_URG_LVL1_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL1_BW_SCALE_ECFM_URG_LVL1_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY1_URG_LVL                               0x087c
#define UHA_CFG_M_ECFM_CBUSY1_URG_LVL_ECFM_CBUSY1_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY1_URG_LVL_ECFM_CBUSY1_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL2_BW_TGT                              0x0880
#define UHA_CFG_M_ECFM_URG_LVL2_BW_TGT_ECFM_URG_LVL2_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL2_BW_TGT_ECFM_URG_LVL2_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL2_BW_TGT_ECFM_URG_LVL2_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL2_BW_TGT_ECFM_URG_LVL2_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SAT                              0x0884
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SAT_ECFM_URG_LVL2_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SAT_ECFM_URG_LVL2_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SCALE                            0x0888
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SCALE_ECFM_URG_LVL2_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL2_BW_SCALE_ECFM_URG_LVL2_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY2_URG_LVL                               0x088c
#define UHA_CFG_M_ECFM_CBUSY2_URG_LVL_ECFM_CBUSY2_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY2_URG_LVL_ECFM_CBUSY2_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL3_BW_TGT                              0x0890
#define UHA_CFG_M_ECFM_URG_LVL3_BW_TGT_ECFM_URG_LVL3_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL3_BW_TGT_ECFM_URG_LVL3_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL3_BW_TGT_ECFM_URG_LVL3_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL3_BW_TGT_ECFM_URG_LVL3_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SAT                              0x0894
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SAT_ECFM_URG_LVL3_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SAT_ECFM_URG_LVL3_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SCALE                            0x0898
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SCALE_ECFM_URG_LVL3_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL3_BW_SCALE_ECFM_URG_LVL3_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY3_URG_LVL                               0x089c
#define UHA_CFG_M_ECFM_CBUSY3_URG_LVL_ECFM_CBUSY3_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY3_URG_LVL_ECFM_CBUSY3_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL4_BW_TGT                              0x08a0
#define UHA_CFG_M_ECFM_URG_LVL4_BW_TGT_ECFM_URG_LVL4_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL4_BW_TGT_ECFM_URG_LVL4_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL4_BW_TGT_ECFM_URG_LVL4_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL4_BW_TGT_ECFM_URG_LVL4_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SAT                              0x08a4
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SAT_ECFM_URG_LVL4_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SAT_ECFM_URG_LVL4_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SCALE                            0x08a8
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SCALE_ECFM_URG_LVL4_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL4_BW_SCALE_ECFM_URG_LVL4_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY4_URG_LVL                               0x08ac
#define UHA_CFG_M_ECFM_CBUSY4_URG_LVL_ECFM_CBUSY4_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY4_URG_LVL_ECFM_CBUSY4_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL5_BW_TGT                              0x08b0
#define UHA_CFG_M_ECFM_URG_LVL5_BW_TGT_ECFM_URG_LVL5_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL5_BW_TGT_ECFM_URG_LVL5_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL5_BW_TGT_ECFM_URG_LVL5_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL5_BW_TGT_ECFM_URG_LVL5_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SAT                              0x08b4
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SAT_ECFM_URG_LVL5_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SAT_ECFM_URG_LVL5_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SCALE                            0x08b8
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SCALE_ECFM_URG_LVL5_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL5_BW_SCALE_ECFM_URG_LVL5_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY5_URG_LVL                               0x08bc
#define UHA_CFG_M_ECFM_CBUSY5_URG_LVL_ECFM_CBUSY5_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY5_URG_LVL_ECFM_CBUSY5_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL6_BW_TGT                              0x08c0
#define UHA_CFG_M_ECFM_URG_LVL6_BW_TGT_ECFM_URG_LVL6_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL6_BW_TGT_ECFM_URG_LVL6_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL6_BW_TGT_ECFM_URG_LVL6_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL6_BW_TGT_ECFM_URG_LVL6_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SAT                              0x08c4
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SAT_ECFM_URG_LVL6_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SAT_ECFM_URG_LVL6_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SCALE                            0x08c8
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SCALE_ECFM_URG_LVL6_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL6_BW_SCALE_ECFM_URG_LVL6_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY6_URG_LVL                               0x08cc
#define UHA_CFG_M_ECFM_CBUSY6_URG_LVL_ECFM_CBUSY6_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY6_URG_LVL_ECFM_CBUSY6_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_ECFM_URG_LVL7_BW_TGT                              0x08d0
#define UHA_CFG_M_ECFM_URG_LVL7_BW_TGT_ECFM_URG_LVL7_BW_TGT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL7_BW_TGT_ECFM_URG_LVL7_BW_TGT_MASK                                                 0x000003ff
#define UHA_CFG_M_ECFM_URG_LVL7_BW_TGT_ECFM_URG_LVL7_OSD_TGT_SHIFT                                               16
#define UHA_CFG_M_ECFM_URG_LVL7_BW_TGT_ECFM_URG_LVL7_OSD_TGT_MASK                                                0x03ff0000
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SAT                              0x08d4
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SAT_ECFM_URG_LVL7_BW_SAT_SHIFT                                                0
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SAT_ECFM_URG_LVL7_BW_SAT_MASK                                                 0x0000ffff
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SCALE                            0x08d8
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SCALE_ECFM_URG_LVL7_BW_SCALE_SHIFT                                            0
#define UHA_CFG_M_ECFM_URG_LVL7_BW_SCALE_ECFM_URG_LVL7_BW_SCALE_MASK                                             0x00000007
#define UHA_CFG_M_ECFM_CBUSY7_URG_LVL                               0x08dc
#define UHA_CFG_M_ECFM_CBUSY7_URG_LVL_ECFM_CBUSY7_URG_LVL_SHIFT                                                  0
#define UHA_CFG_M_ECFM_CBUSY7_URG_LVL_ECFM_CBUSY7_URG_LVL_MASK                                                   0x00000007
#define UHA_CFG_M_URGG_URGENCY_LEVEL0_THRD                          0x08e0
#define UHA_CFG_M_URGG_URGENCY_LEVEL0_THRD_URGG_URGENCY_LEVEL0_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL0_THRD_URGG_URGENCY_LEVEL0_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL0_THRD_URGG_URGENCY_LEVEL0_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL0_THRD_URGG_URGENCY_LEVEL0_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL1_THRD                          0x08e4
#define UHA_CFG_M_URGG_URGENCY_LEVEL1_THRD_URGG_URGENCY_LEVEL1_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL1_THRD_URGG_URGENCY_LEVEL1_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL1_THRD_URGG_URGENCY_LEVEL1_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL1_THRD_URGG_URGENCY_LEVEL1_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL2_THRD                          0x08e8
#define UHA_CFG_M_URGG_URGENCY_LEVEL2_THRD_URGG_URGENCY_LEVEL2_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL2_THRD_URGG_URGENCY_LEVEL2_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL2_THRD_URGG_URGENCY_LEVEL2_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL2_THRD_URGG_URGENCY_LEVEL2_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL3_THRD                          0x08ec
#define UHA_CFG_M_URGG_URGENCY_LEVEL3_THRD_URGG_URGENCY_LEVEL3_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL3_THRD_URGG_URGENCY_LEVEL3_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL3_THRD_URGG_URGENCY_LEVEL3_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL3_THRD_URGG_URGENCY_LEVEL3_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL4_THRD                          0x08f0
#define UHA_CFG_M_URGG_URGENCY_LEVEL4_THRD_URGG_URGENCY_LEVEL4_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL4_THRD_URGG_URGENCY_LEVEL4_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL4_THRD_URGG_URGENCY_LEVEL4_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL4_THRD_URGG_URGENCY_LEVEL4_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL5_THRD                          0x08f4
#define UHA_CFG_M_URGG_URGENCY_LEVEL5_THRD_URGG_URGENCY_LEVEL5_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL5_THRD_URGG_URGENCY_LEVEL5_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL5_THRD_URGG_URGENCY_LEVEL5_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL5_THRD_URGG_URGENCY_LEVEL5_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL6_THRD                          0x08f8
#define UHA_CFG_M_URGG_URGENCY_LEVEL6_THRD_URGG_URGENCY_LEVEL6_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL6_THRD_URGG_URGENCY_LEVEL6_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL6_THRD_URGG_URGENCY_LEVEL6_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL6_THRD_URGG_URGENCY_LEVEL6_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_M_URGG_URGENCY_LEVEL7_THRD                          0x08fc
#define UHA_CFG_M_URGG_URGENCY_LEVEL7_THRD_URGG_URGENCY_LEVEL7_THRD_SHIFT                                        0
#define UHA_CFG_M_URGG_URGENCY_LEVEL7_THRD_URGG_URGENCY_LEVEL7_THRD_MASK                                         0x000000ff
#define UHA_CFG_M_URGG_URGENCY_LEVEL7_THRD_URGG_URGENCY_LEVEL7_HIGH_THRD_SHIFT                                   16
#define UHA_CFG_M_URGG_URGENCY_LEVEL7_THRD_URGG_URGENCY_LEVEL7_HIGH_THRD_MASK                                    0x00ff0000
#define UHA_CFG_ICQ_SLOW_WAKEUP_ENABLE                              0x0900
#define UHA_CFG_ICQ_SLOW_WAKEUP_ENABLE_ICQ_SLOW_WAKEUP_ENABLE_SHIFT                                              0
#define UHA_CFG_ICQ_SLOW_WAKEUP_ENABLE_ICQ_SLOW_WAKEUP_ENABLE_MASK                                               0x00000001
#define UHA_CFG_ICQ_SLOW_WAKEUP_WATERLINE                           0x0904
#define UHA_CFG_ICQ_SLOW_WAKEUP_WATERLINE_ICQ_SLOW_WAKEUP_WATERLINE_SHIFT                                        0
#define UHA_CFG_ICQ_SLOW_WAKEUP_WATERLINE_ICQ_SLOW_WAKEUP_WATERLINE_MASK                                         0x0000003f
#define UHA_CFG_ICQ_SLOW_WAKEUP_QOS                                 0x0908
#define UHA_CFG_ICQ_SLOW_WAKEUP_QOS_ICQ_SLOW_WAKEUP_QOS_SHIFT                                                    0
#define UHA_CFG_ICQ_SLOW_WAKEUP_QOS_ICQ_SLOW_WAKEUP_QOS_MASK                                                     0x00000007
#define UHA_CFG_ICQ_SLOW_WAKEUP_TIMER                               0x090c
#define UHA_CFG_ICQ_SLOW_WAKEUP_TIMER_ICQ_SLOW_WAKEUP_TIMER_SHIFT                                                0
#define UHA_CFG_ICQ_SLOW_WAKEUP_TIMER_ICQ_SLOW_WAKEUP_TIMER_MASK                                                 0x0fffffff
#define UHA_CFG_ECFM_TRANSCLASS                                     0x0910
#define UHA_CFG_ECFM_TRANSCLASS_ECFM_TRANSCLASS_SHIFT                                                            0
#define UHA_CFG_ECFM_TRANSCLASS_ECFM_TRANSCLASS_MASK                                                             0x0000000f
#define UHA_CFG_LP_PWPR                                             0x0a00
#define UHA_CFG_LP_PWPR_LP_PWR_POLICY_SHIFT                                                                      0
#define UHA_CFG_LP_PWPR_LP_PWR_POLICY_MASK                                                                       0x00000001
#define UHA_CFG_LP_PWPR_LP_SLEEP_LEVEL_SHIFT                                                                     1
#define UHA_CFG_LP_PWPR_LP_SLEEP_LEVEL_MASK                                                                      0x00000002
#define UHA_CFG_LP_STA_CFG                                          0x0a04
#define UHA_CFG_LP_STA_CFG_LP_STA_UP_SHIFT                                                                       0
#define UHA_CFG_LP_STA_CFG_LP_STA_UP_MASK                                                                        0x00000001
#define UHA_CFG_LP_STA_CFG_LP_STA_TMEM_SHIFT                                                                     4
#define UHA_CFG_LP_STA_CFG_LP_STA_TMEM_MASK                                                                      0x00000010
#define UHA_CFG_LP_STA_CFG_LP_STA_WG_SHIFT                                                                       8
#define UHA_CFG_LP_STA_CFG_LP_STA_WG_MASK                                                                        0x00000f00
#define UHA_CFG_LP_STA_REQ                                          0x0a08
#define UHA_CFG_LP_STA_REQ_LP_STA_REQ_SHIFT                                                                      0
#define UHA_CFG_LP_STA_DONE                                         0x0a0c
#define UHA_CFG_LP_STA_DONE_LP_STA_DONE_SHIFT                                                                    0
#define UHA_CFG_LP_STA_DONE_LP_STA_DONE_MASK                                                                     0x00000001
#define UHA_CFG_LP_DYN_EN                                           0x0a10
#define UHA_CFG_LP_DYN_EN_DYN_DMEM_EN_SHIFT                                                                      0
#define UHA_CFG_LP_DYN_EN_DYN_DMEM_EN_MASK                                                                       0x00000001
#define UHA_CFG_LP_DYN_EN_DMEM_LS2DS_EN_SHIFT                                                                    4
#define UHA_CFG_LP_DYN_EN_DMEM_LS2DS_EN_MASK                                                                     0x00000010
#define UHA_CFG_LP_DYN_EN_DYN_TMEM_EN_SHIFT                                                                      8
#define UHA_CFG_LP_DYN_EN_DYN_TMEM_EN_MASK                                                                       0x00000100
#define UHA_CFG_LP_DYN_EN_TMEM_LS2DS_EN_SHIFT                                                                    12
#define UHA_CFG_LP_DYN_EN_TMEM_LS2DS_EN_MASK                                                                     0x00001000
#define UHA_CFG_LP_DYN_DMEM_TIMER                                   0x0a14
#define UHA_CFG_LP_DMEM_LS_IDLE_TIME                                0x0a18
#define UHA_CFG_LP_DYN_TMEM_TIMER                                   0x0a1c
#define UHA_CFG_LP_TMEM_LS_IDLE_TIME                                0x0a20
#define UHA_CFG_LP_CPU_FASTWAKE                                     0x0a24
#define UHA_CFG_LP_CPU_FASTWAKE_CPU_FASTWAKE_ENABLE_SHIFT                                                        0
#define UHA_CFG_LP_CPU_FASTWAKE_CPU_FASTWAKE_ENABLE_MASK                                                         0x00000001
#define UHA_CFG_LP_CPU_FASTWAKE_DMEM_DS2LS_EN_SHIFT                                                              4
#define UHA_CFG_LP_CPU_FASTWAKE_DMEM_DS2LS_EN_MASK                                                               0x00000010
#define UHA_CFG_LP_DMEM_WG_STATE                                    0x0a2c
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG0_STATE_SHIFT                                                            0
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG0_STATE_MASK                                                             0x00000003
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG1_STATE_SHIFT                                                            4
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG1_STATE_MASK                                                             0x00000030
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG2_STATE_SHIFT                                                            8
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG2_STATE_MASK                                                             0x00000300
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG3_STATE_SHIFT                                                            12
#define UHA_CFG_LP_DMEM_WG_STATE_DMEM_WG3_STATE_MASK                                                             0x00003000
#define UHA_CFG_LP_TMEM_STATE                                       0x0a30
#define UHA_CFG_LP_TMEM_STATE_TMEM_STATE_SHIFT                                                                   0
#define UHA_CFG_LP_TMEM_STATE_TMEM_STATE_MASK                                                                    0x00000003
#define UHA_CFG_LP_DMEM_CE2LP_TIME                                  0x0a38
#define UHA_CFG_LP_DMEM_CE2LP_TIME_DMEM_CE2LP_TIME_SHIFT                                                         0
#define UHA_CFG_LP_DMEM_CE2LP_TIME_DMEM_CE2LP_TIME_MASK                                                          0x00000007
#define UHA_CFG_LP_DMEM_SDWKDS_TIME                                 0x0a3c
#define UHA_CFG_LP_DMEM_SDWKDS_TIME_DMEM_SDWKDS_TIME_SHIFT                                                       0
#define UHA_CFG_LP_DMEM_SDWKDS_TIME_DMEM_SDWKDS_TIME_MASK                                                        0x0000ffff
#define UHA_CFG_LP_DMEM_LSWK2CLK_TIME                               0x0a40
#define UHA_CFG_LP_DMEM_LSWK2CLK_TIME_DMEM_LS2K2CLK_TIME_SHIFT                                                   0
#define UHA_CFG_LP_DMEM_LSWK2CLK_TIME_DMEM_LS2K2CLK_TIME_MASK                                                    0x0000ffff
#define UHA_CFG_LP_DMEM_ENTER_LS_TIME                               0x0a44
#define UHA_CFG_LP_DMEM_ENTER_LS_TIME_DMEM_ENTER_LS_TIME_SHIFT                                                   0
#define UHA_CFG_LP_DMEM_ENTER_LS_TIME_DMEM_ENTER_LS_TIME_MASK                                                    0x0000ffff
#define UHA_CFG_LP_DMEM_QUIT_SD_TIME                                0x0a48
#define UHA_CFG_LP_DMEM_QUIT_DS_TIME                                0x0a4c
#define UHA_CFG_LP_TMEM_CE2LP_TIME                                  0x0a54
#define UHA_CFG_LP_TMEM_CE2LP_TIME_TMEM_CE2LP_TIME_SHIFT                                                         0
#define UHA_CFG_LP_TMEM_CE2LP_TIME_TMEM_CE2LP_TIME_MASK                                                          0x00000007
#define UHA_CFG_LP_TMEM_SDWKDS_TIME                                 0x0a58
#define UHA_CFG_LP_TMEM_SDWKDS_TIME_TMEM_SDWKDS_TIME_SHIFT                                                       0
#define UHA_CFG_LP_TMEM_SDWKDS_TIME_TMEM_SDWKDS_TIME_MASK                                                        0x0000ffff
#define UHA_CFG_LP_TMEM_LSWK2CLK_TIME                               0x0a5c
#define UHA_CFG_LP_TMEM_LSWK2CLK_TIME_TMEM_LS2K2CLK_TIME_SHIFT                                                   0
#define UHA_CFG_LP_TMEM_LSWK2CLK_TIME_TMEM_LS2K2CLK_TIME_MASK                                                    0x0000ffff
#define UHA_CFG_LP_TMEM_ENTER_LS_TIME                               0x0a60
#define UHA_CFG_LP_TMEM_ENTER_LS_TIME_TMEM_ENTER_LS_TIME_SHIFT                                                   0
#define UHA_CFG_LP_TMEM_ENTER_LS_TIME_TMEM_ENTER_LS_TIME_MASK                                                    0x0000ffff
#define UHA_CFG_LP_TMEM_QUIT_SD_TIME                                0x0a64
#define UHA_CFG_LP_TMEM_QUIT_DS_TIME                                0x0a68
#define UHA_CFG_LP_CHAIN_ENTER_DELAY                                0x0a6c
#define UHA_CFG_LP_CHAIN_QUIT_DELAY                                 0x0a70
#define UHA_CFG_LP_MEM_INIT_DONE                                    0x0a74
#define UHA_CFG_LP_MEM_INIT_DONE_TMEM_INIT_DONE_SHIFT                                                            0
#define UHA_CFG_LP_MEM_INIT_DONE_TMEM_INIT_DONE_MASK                                                             0x00000001
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG0_INIT_DONE_SHIFT                                                        1
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG0_INIT_DONE_MASK                                                         0x00000002
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG1_INIT_DONE_SHIFT                                                        2
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG1_INIT_DONE_MASK                                                         0x00000004
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG2_INIT_DONE_SHIFT                                                        3
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG2_INIT_DONE_MASK                                                         0x00000008
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG3_INIT_DONE_SHIFT                                                        4
#define UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG3_INIT_DONE_MASK                                                         0x00000010
#define UHA_CFG_LP_RET_EN                                           0x0a78
#define UHA_CFG_LP_RET_EN_LP_RET_EN_SHIFT                                                                        0
#define UHA_CFG_LP_RET_DONE                                         0x0a7c
#define UHA_CFG_LP_RET_DONE_LP_RET_DONE_SHIFT                                                                    0
#define UHA_CFG_LP_RET_DONE_LP_RET_DONE_MASK                                                                     0x00000001
#define UHA_CFG_LP_SW_WAKE_DONE                                     0x0a80
#define UHA_CFG_LP_SW_WAKE_DONE_SW_WAKE_DONE_SHIFT                                                               0
#define UHA_CFG_LP_DELAY_SLEEP_TIME                                 0x0a84
#define UHA_CFG_LP_DELAY_SLEEP_TIME_DELAY_SLEEP_TIME_SHIFT                                                       0
#define UHA_CFG_LP_DELAY_SLEEP_TIME_DELAY_SLEEP_TIME_MASK                                                        0x00000007
#define UHA_CFG_LP_QNAP_EN                                          0x0a88
#define UHA_CFG_LP_QNAP_EN_LP_QNAP_EN_SHIFT                                                                      0
#define UHA_CFG_LP_QNAP_EN_LP_QNAP_EN_MASK                                                                       0x00000001
#define UHA_CFG_LP_CHAIN_LS_DELAY                                   0x0a8c
#define UHA_CFG_LP_CHAIN_LS_DELAY_DMEM_ENTER_LS_DELAY_SHIFT                                                      0
#define UHA_CFG_LP_CHAIN_LS_DELAY_DMEM_ENTER_LS_DELAY_MASK                                                       0x0000000f
#define UHA_CFG_LP_CHAIN_LS_DELAY_DMEM_QUIT_LS_DELAY_SHIFT                                                       4
#define UHA_CFG_LP_CHAIN_LS_DELAY_DMEM_QUIT_LS_DELAY_MASK                                                        0x000000f0
#define UHA_CFG_LP_CHAIN_LS_DELAY_TMEM_ENTER_LS_DELAY_SHIFT                                                      8
#define UHA_CFG_LP_CHAIN_LS_DELAY_TMEM_ENTER_LS_DELAY_MASK                                                       0x00000f00
#define UHA_CFG_LP_CHAIN_LS_DELAY_TMEM_QUIT_LS_DELAY_SHIFT                                                       12
#define UHA_CFG_LP_CHAIN_LS_DELAY_TMEM_QUIT_LS_DELAY_MASK                                                        0x0000f000
#define UHA_CFG_LP_CHAIN_DELAY_BPS                                  0x0a90
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_ENTER_DELAY_BPS_SHIFT                                                   0
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_ENTER_DELAY_BPS_MASK                                                    0x00000001
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_QUIT_DELAY_BPS_SHIFT                                                    4
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_QUIT_DELAY_BPS_MASK                                                     0x00000010
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_BPS_SHIFT                                                               8
#define UHA_CFG_LP_CHAIN_DELAY_BPS_CHAIN_BPS_MASK                                                                0x00000100
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_DMEM_ENTER_LS_BPS_SHIFT                                                    12
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_DMEM_ENTER_LS_BPS_MASK                                                     0x00001000
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_DMEM_QUIT_LS_BPS_SHIFT                                                     16
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_DMEM_QUIT_LS_BPS_MASK                                                      0x00010000
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_TMEM_ENTER_LS_BPS_SHIFT                                                    20
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_TMEM_ENTER_LS_BPS_MASK                                                     0x00100000
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_TMEM_QUIT_LS_BPS_SHIFT                                                     24
#define UHA_CFG_LP_CHAIN_DELAY_BPS_LP_TMEM_QUIT_LS_BPS_MASK                                                      0x01000000
#define UHA_CFG_LP_SOFT_RESET                                       0x0a94
#define UHA_CFG_LP_SOFT_RESET_LP_SOFT_RESET_SHIFT                                                                0
#define UHA_CFG_LP_SOFT_RESET_LP_SOFT_RESET_MASK                                                                 0x00000001
#define UHA_CFG_LP_DMEM_DS2LS_DELAY                                 0x0a98
#define UHA_CFG_LP_DMEM_DS2LS_DELAY_LP_DMEM_DS2LS_DELAY_SHIFT                                                    0
#define UHA_CFG_LP_DMEM_DS2LS_DELAY_LP_DMEM_DS2LS_DELAY_MASK                                                     0x0000ffff
#define UHA_CFG_TOP_CKG_BPS                                         0x0b00
#define UHA_CFG_TOP_CKG_BPS_TOP_CKG_IDLE_DLY_SHIFT                                                               4
#define UHA_CFG_TOP_CKG_BPS_TOP_CKG_IDLE_DLY_MASK                                                                0x000000f0
#define UHA_CFG_TOP_CLKEN                                           0x0b04
#define UHA_CFG_TOP_CLKEN_TOP_CLKEN_SHIFT                                                                        0
#define UHA_CFG_TOP_CLKEN_TOP_CLKEN_MASK                                                                         0x00000001
#define UHA_CFG_TP_INARB_CKG_BPS                                    0x0b08
#define UHA_CFG_TP_INARB_CKG_BPS_TP_INARB_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_TP_INARB_CKG_BPS_TP_INARB_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_TP_TPIPE_CKG_BPS                                    0x0b0c
#define UHA_CFG_TP_TPIPE_CKG_BPS_TP_TPIPE_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_TP_TPIPE_CKG_BPS_TP_TPIPE_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_TP_WTB_CKG_BPS                                      0x0b10
#define UHA_CFG_TP_WTB_CKG_BPS_TP_WTB_CKG_IDLE_DLY_SHIFT                                                         4
#define UHA_CFG_TP_WTB_CKG_BPS_TP_WTB_CKG_IDLE_DLY_MASK                                                          0x000000f0
#define UHA_CFG_TP_VPIPE_CKG_BPS                                    0x0b14
#define UHA_CFG_TP_VPIPE_CKG_BPS_TP_VPIPE_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_TP_VPIPE_CKG_BPS_TP_VPIPE_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_TP_WVB_CKG_BPS                                      0x0b18
#define UHA_CFG_TP_WVB_CKG_BPS_TP_WVB_CKG_IDLE_DLY_SHIFT                                                         4
#define UHA_CFG_TP_WVB_CKG_BPS_TP_WVB_CKG_IDLE_DLY_MASK                                                          0x000000f0
#define UHA_CFG_TP_VCM_CKG_BPS                                      0x0b1c
#define UHA_CFG_TP_VCM_CKG_BPS_TP_VCM_CKG_IDLE_DLY_SHIFT                                                         4
#define UHA_CFG_TP_VCM_CKG_BPS_TP_VCM_CKG_IDLE_DLY_MASK                                                          0x000000f0
#define UHA_CFG_TP_TGM_CKG_BPS                                      0x0b20
#define UHA_CFG_TP_TGM_CKG_BPS_TP_TGM_CKG_IDLE_DLY_SHIFT                                                         4
#define UHA_CFG_TP_TGM_CKG_BPS_TP_TGM_CKG_IDLE_DLY_MASK                                                          0x000000f0
#define UHA_CFG_DRAMC_DRQ_CKG_BPS                                   0x0b24
#define UHA_CFG_DRAMC_DRQ_CKG_BPS_DRAMC_DRQ_CKG_IDLE_DLY_SHIFT                                                   4
#define UHA_CFG_DRAMC_DRQ_CKG_BPS_DRAMC_DRQ_CKG_IDLE_DLY_MASK                                                    0x000000f0
#define UHA_CFG_DRAMC_IQ_CKG_BPS                                    0x0b28
#define UHA_CFG_DRAMC_IQ_CKG_BPS_DRAMC_IQ_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_DRAMC_IQ_CKG_BPS_DRAMC_IQ_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_DRAMC_BR_CKG_BPS                                    0x0b2c
#define UHA_CFG_DRAMC_BR_CKG_BPS_DRAMC_BR_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_DRAMC_BR_CKG_BPS_DRAMC_BR_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_DRAMC_OB_CKG_BPS                                    0x0b30
#define UHA_CFG_DRAMC_OB_CKG_BPS_DRAMC_OB_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_DRAMC_OB_CKG_BPS_DRAMC_OB_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_DB_MEM_CKG_BPS                                      0x0b38
#define UHA_CFG_DB_MEM_CKG_BPS_DBMEM_CKG_IDLE_DLY_SHIFT                                                          4
#define UHA_CFG_DB_MEM_CKG_BPS_DBMEM_CKG_IDLE_DLY_MASK                                                           0x000000f0
#define UHA_CFG_DB_MBUF_CKG_BPS                                     0x0b3c
#define UHA_CFG_DB_MBUF_CKG_BPS_DB_MBUF_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_DB_MBUF_CKG_BPS_DB_MBUF_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_DB_RRS_CKG_BPS                                      0x0b40
#define UHA_CFG_DB_RRS_CKG_BPS_DB_RRS_CKG_IDLE_DLY_SHIFT                                                         4
#define UHA_CFG_DB_RRS_CKG_BPS_DB_RRS_CKG_IDLE_DLY_MASK                                                          0x000000f0
#define UHA_CFG_DB_CTRL_CKG_BPS                                     0x0b44
#define UHA_CFG_DB_CTRL_CKG_BPS_DB_CTRL_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_DB_CTRL_CKG_BPS_DB_CTRL_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_DB_WBUF_CKG_BPS                                     0x0b48
#define UHA_CFG_DB_WBUF_CKG_BPS_DB_WBUF_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_DB_WBUF_CKG_BPS_DB_WBUF_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_DB_RBUF_CKG_BPS                                     0x0b4c
#define UHA_CFG_DB_RBUF_CKG_BPS_DB_RBUF_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_DB_RBUF_CKG_BPS_DB_RBUF_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_DB_OTHER_CKG_BPS                                    0x0b50
#define UHA_CFG_DB_OTHER_CKG_BPS_DB_OTHER_CKG_IDLE_DLY_SHIFT                                                     4
#define UHA_CFG_DB_OTHER_CKG_BPS_DB_OTHER_CKG_IDLE_DLY_MASK                                                      0x000000f0
#define UHA_CFG_EDFM_CKG_BPS                                        0x0b54
#define UHA_CFG_EDFM_CKG_BPS_EDFM_CKG_IDLE_DLY_SHIFT                                                             4
#define UHA_CFG_EDFM_CKG_BPS_EDFM_CKG_IDLE_DLY_MASK                                                              0x000000f0
#define UHA_CFG_EDFS_CKG_BPS                                        0x0b58
#define UHA_CFG_EDFS_CKG_BPS_EDFS_CKG_IDLE_DLY_SHIFT                                                             4
#define UHA_CFG_EDFS_CKG_BPS_EDFS_CKG_IDLE_DLY_MASK                                                              0x000000f0
#define UHA_CFG_ERFS_CKG_BPS                                        0x0b5c
#define UHA_CFG_ERFS_CKG_BPS_ERFS_CKG_IDLE_DLY_SHIFT                                                             4
#define UHA_CFG_ERFS_CKG_BPS_ERFS_CKG_IDLE_DLY_MASK                                                              0x000000f0
#define UHA_CFG_ECFM_CKG_BPS                                        0x0b60
#define UHA_CFG_ECFM_CKG_BPS_ECFM_CKG_IDLE_DLY_SHIFT                                                             4
#define UHA_CFG_ECFM_CKG_BPS_ECFM_CKG_IDLE_DLY_MASK                                                              0x000000f0
#define UHA_CFG_ICQ_CKG_BPS                                         0x0b64
#define UHA_CFG_ICQ_CKG_BPS_ICQ_CKG_IDLE_DLY_SHIFT                                                               4
#define UHA_CFG_ICQ_CKG_BPS_ICQ_CKG_IDLE_DLY_MASK                                                                0x000000f0
#define UHA_CFG_ICQ_BUF_CKG_BPS                                     0x0b68
#define UHA_CFG_ICQ_BUF_CKG_BPS_ICQ_BUF_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_ICQ_BUF_CKG_BPS_ICQ_BUF_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_CMO_CKG_BPS                                         0x0b6c
#define UHA_CFG_CMO_CKG_BPS_CFG2CMO_CKG_IDLE_DLY_SHIFT                                                           4
#define UHA_CFG_CMO_CKG_BPS_CFG2CMO_CKG_IDLE_DLY_MASK                                                            0x000000f0
#define UHA_CFG_PCQ_CKG_BPS                                         0x0b70
#define UHA_CFG_PCQ_CKG_BPS_PCQ_CKG_IDLE_DLY_SHIFT                                                               4
#define UHA_CFG_PCQ_CKG_BPS_PCQ_CKG_IDLE_DLY_MASK                                                                0x000000f0
#define UHA_CFG_LP_CKG_BPS                                          0x0b74
#define UHA_CFG_LP_CKG_BPS_LP_CKG_IDLE_DLY_SHIFT                                                                 4
#define UHA_CFG_LP_CKG_BPS_LP_CKG_IDLE_DLY_MASK                                                                  0x000000f0
#define UHA_CFG_PMU_CLKEN                                           0x0b7c
#define UHA_CFG_PMU_CKG_BPS                                         0x0b80
#define UHA_CFG_PMU_CKG_BPS_PMU_CKG_IDLE_DLY_SHIFT                                                               4
#define UHA_CFG_PMU_CKG_BPS_PMU_CKG_IDLE_DLY_MASK                                                                0x000000f0
#define UHA_CFG_ECFM_FC_CKG_BPS                                     0x0b84
#define UHA_CFG_ECFM_FC_CKG_BPS_ECFM_FC_CKG_IDLE_DLY_SHIFT                                                       4
#define UHA_CFG_ECFM_FC_CKG_BPS_ECFM_FC_CKG_IDLE_DLY_MASK                                                        0x000000f0
#define UHA_CFG_CFG_OTHER_CKG_BPS                                   0x0b90
#define UHA_CFG_CFG_OTHER_CKG_BPS_CFG_OTHER_CKG_IDLE_DLY_SHIFT                                                   4
#define UHA_CFG_CFG_OTHER_CKG_BPS_CFG_OTHER_CKG_IDLE_DLY_MASK                                                    0x000000f0
#define UHA_CFG_UHA_CKG_BPS                                         0x0b94
#define UHA_CFG_UHA_CKG_BPS_TOP_CKG_BPS_SHIFT                                                                    0
#define UHA_CFG_UHA_CKG_BPS_TOP_CKG_BPS_MASK                                                                     0x00000001
#define UHA_CFG_UHA_CKG_BPS_TP_INARB_CKG_BPS_SHIFT                                                               1
#define UHA_CFG_UHA_CKG_BPS_TP_INARB_CKG_BPS_MASK                                                                0x00000002
#define UHA_CFG_UHA_CKG_BPS_TP_TPIPE_CKG_BPS_SHIFT                                                               2
#define UHA_CFG_UHA_CKG_BPS_TP_TPIPE_CKG_BPS_MASK                                                                0x00000004
#define UHA_CFG_UHA_CKG_BPS_TP_WTB_CKG_BPS_SHIFT                                                                 3
#define UHA_CFG_UHA_CKG_BPS_TP_WTB_CKG_BPS_MASK                                                                  0x00000008
#define UHA_CFG_UHA_CKG_BPS_TP_VPIPE_CKG_BPS_SHIFT                                                               4
#define UHA_CFG_UHA_CKG_BPS_TP_VPIPE_CKG_BPS_MASK                                                                0x00000010
#define UHA_CFG_UHA_CKG_BPS_TP_WVB_CKG_BPS_SHIFT                                                                 5
#define UHA_CFG_UHA_CKG_BPS_TP_WVB_CKG_BPS_MASK                                                                  0x00000020
#define UHA_CFG_UHA_CKG_BPS_TP_VCM_CKG_BPS_SHIFT                                                                 6
#define UHA_CFG_UHA_CKG_BPS_TP_VCM_CKG_BPS_MASK                                                                  0x00000040
#define UHA_CFG_UHA_CKG_BPS_TP_TGM_CKG_BPS_SHIFT                                                                 7
#define UHA_CFG_UHA_CKG_BPS_TP_TGM_CKG_BPS_MASK                                                                  0x00000080
#define UHA_CFG_UHA_CKG_BPS_DRAMC_DRQ_CKG_BPS_SHIFT                                                              8
#define UHA_CFG_UHA_CKG_BPS_DRAMC_DRQ_CKG_BPS_MASK                                                               0x00000100
#define UHA_CFG_UHA_CKG_BPS_DRAMC_IQ_CKG_BPS_SHIFT                                                               9
#define UHA_CFG_UHA_CKG_BPS_DRAMC_IQ_CKG_BPS_MASK                                                                0x00000200
#define UHA_CFG_UHA_CKG_BPS_DRAMC_BR_CKG_BPS_SHIFT                                                               10
#define UHA_CFG_UHA_CKG_BPS_DRAMC_BR_CKG_BPS_MASK                                                                0x00000400
#define UHA_CFG_UHA_CKG_BPS_DRAMC_OB_CKG_BPS_SHIFT                                                               11
#define UHA_CFG_UHA_CKG_BPS_DRAMC_OB_CKG_BPS_MASK                                                                0x00000800
#define UHA_CFG_UHA_CKG_BPS_DBMEM_CKG_BPS_SHIFT                                                                  12
#define UHA_CFG_UHA_CKG_BPS_DBMEM_CKG_BPS_MASK                                                                   0x00001000
#define UHA_CFG_UHA_CKG_BPS_DB_MBUF_CKG_BPS_SHIFT                                                                13
#define UHA_CFG_UHA_CKG_BPS_DB_MBUF_CKG_BPS_MASK                                                                 0x00002000
#define UHA_CFG_UHA_CKG_BPS_DB_RRS_CKG_BPS_SHIFT                                                                 14
#define UHA_CFG_UHA_CKG_BPS_DB_RRS_CKG_BPS_MASK                                                                  0x00004000
#define UHA_CFG_UHA_CKG_BPS_DB_CTRL_CKG_BPS_SHIFT                                                                15
#define UHA_CFG_UHA_CKG_BPS_DB_CTRL_CKG_BPS_MASK                                                                 0x00008000
#define UHA_CFG_UHA_CKG_BPS_DB_WBUF_CKG_BPS_SHIFT                                                                16
#define UHA_CFG_UHA_CKG_BPS_DB_WBUF_CKG_BPS_MASK                                                                 0x00010000
#define UHA_CFG_UHA_CKG_BPS_DB_RBUF_CKG_BPS_SHIFT                                                                17
#define UHA_CFG_UHA_CKG_BPS_DB_RBUF_CKG_BPS_MASK                                                                 0x00020000
#define UHA_CFG_UHA_CKG_BPS_DB_OTHER_CKG_BPS_SHIFT                                                               18
#define UHA_CFG_UHA_CKG_BPS_DB_OTHER_CKG_BPS_MASK                                                                0x00040000
#define UHA_CFG_UHA_CKG_BPS_EDFM_CKG_BPS_SHIFT                                                                   19
#define UHA_CFG_UHA_CKG_BPS_EDFM_CKG_BPS_MASK                                                                    0x00080000
#define UHA_CFG_UHA_CKG_BPS_EDFS_CKG_BPS_SHIFT                                                                   20
#define UHA_CFG_UHA_CKG_BPS_EDFS_CKG_BPS_MASK                                                                    0x00100000
#define UHA_CFG_UHA_CKG_BPS_ERFS_CKG_BPS_SHIFT                                                                   21
#define UHA_CFG_UHA_CKG_BPS_ERFS_CKG_BPS_MASK                                                                    0x00200000
#define UHA_CFG_UHA_CKG_BPS_ECFM_CKG_BPS_SHIFT                                                                   22
#define UHA_CFG_UHA_CKG_BPS_ECFM_CKG_BPS_MASK                                                                    0x00400000
#define UHA_CFG_UHA_CKG_BPS_ICQ_CKG_BPS_SHIFT                                                                    23
#define UHA_CFG_UHA_CKG_BPS_ICQ_CKG_BPS_MASK                                                                     0x00800000
#define UHA_CFG_UHA_CKG_BPS_ICQ_BUF_CKG_BPS_SHIFT                                                                24
#define UHA_CFG_UHA_CKG_BPS_ICQ_BUF_CKG_BPS_MASK                                                                 0x01000000
#define UHA_CFG_UHA_CKG_BPS_CFG2CMO_CKG_BPS_SHIFT                                                                25
#define UHA_CFG_UHA_CKG_BPS_CFG2CMO_CKG_BPS_MASK                                                                 0x02000000
#define UHA_CFG_UHA_CKG_BPS_PCQ_CKG_BPS_SHIFT                                                                    26
#define UHA_CFG_UHA_CKG_BPS_PCQ_CKG_BPS_MASK                                                                     0x04000000
#define UHA_CFG_UHA_CKG_BPS_LP_CKG_BPS_SHIFT                                                                     27
#define UHA_CFG_UHA_CKG_BPS_LP_CKG_BPS_MASK                                                                      0x08000000
#define UHA_CFG_UHA_CKG_BPS_DBG_CKG_BPS_SHIFT                                                                    28
#define UHA_CFG_UHA_CKG_BPS_DBG_CKG_BPS_MASK                                                                     0x10000000
#define UHA_CFG_UHA_CKG_BPS_PMU_CKG_BPS_SHIFT                                                                    29
#define UHA_CFG_UHA_CKG_BPS_PMU_CKG_BPS_MASK                                                                     0x20000000
#define UHA_CFG_UHA_CKG_BPS_ECFM_FC_CKG_BPS_SHIFT                                                                30
#define UHA_CFG_UHA_CKG_BPS_ECFM_FC_CKG_BPS_MASK                                                                 0x40000000
#define UHA_CFG_UHA_CKG_BPS_CFG_OTHER_CKG_BPS_SHIFT                                                              31
#define UHA_CFG_UHA_CKG_BPS_CFG_OTHER_CKG_BPS_MASK                                                               0x80000000
#define UHA_CFG_BPS                                                 0x0b98
#define UHA_CFG_BPS_BPS_SHIFT                                                                                    0
#define UHA_CFG_BPS_BPS_MASK                                                                                     0x00000001
#define UHA_CFG_UHA_TAG_GRP0_INST0_MEM_CFG_REG_0                    0x0c00
#define UHA_CFG_UHA_TAG_GRP0_INST0_MEM_CFG_REG_1                    0x0c04
#define UHA_CFG_UHA_TAG_GRP0_INST0_MEM_CFG_REG_2                    0x0c08
#define UHA_CFG_UHA_VICTIM_INST0_MEM_CFG_REG_0                      0x0cc0
#define UHA_CFG_UHA_VICTIM_INST0_MEM_CFG_REG_1                      0x0cc4
#define UHA_CFG_UHA_VICTIM_INST0_MEM_CFG_REG_2                      0x0cc8
#define UHA_CFG_UHA_DATA_INST0_MEM_CFG_REG_0                        0x0cf0
#define UHA_CFG_UHA_DATA_INST0_MEM_CFG_REG_1                        0x0cf4
#define UHA_CFG_UHA_DATA_INST0_MEM_CFG_REG_2                        0x0cf8
#define UHA_CFG_UHA_DATA_INST1_MEM_CFG_REG_0                        0x0cfc
#define UHA_CFG_UHA_DATA_INST1_MEM_CFG_REG_1                        0x0d00
#define UHA_CFG_UHA_DATA_INST1_MEM_CFG_REG_2                        0x0d04
#define UHA_CFG_UHA_DB_INST0_MEM_CFG_REG_0                          0x0e70
#define UHA_CFG_UHA_DB_INST0_MEM_CFG_REG_1                          0x0e74
#define UHA_CFG_UHA_DB_INST0_MEM_CFG_REG_2                          0x0e78
#define UHA_CFG_TP_DFX_INARB_SEL                                    0x1000
#define UHA_CFG_TP_DFX_INARB_SEL_TP_INARB_DFX_SEL_SHIFT                                                          0
#define UHA_CFG_TP_DFX_INARB_SEL_TP_INARB_DFX_SEL_MASK                                                           0x00000007
#define UHA_CFG_TP_DFX_INARB_INFO                                   0x1004
#define UHA_CFG_TP_DFX_VPIPE_SEL                                    0x1008
#define UHA_CFG_TP_DFX_VPIPE_SEL_TP_VPIPE_DFX_SEL_SHIFT                                                          0
#define UHA_CFG_TP_DFX_VPIPE_SEL_TP_VPIPE_DFX_SEL_MASK                                                           0x0000000f
#define UHA_CFG_TP_DFX_VPIPE_INFO                                   0x100c
#define UHA_CFG_TP_DFX_WVB_SEL                                      0x1010
#define UHA_CFG_TP_DFX_WVB_SEL_TP_WVB_DFX_SEL_SHIFT                                                              0
#define UHA_CFG_TP_DFX_WVB_SEL_TP_WVB_DFX_SEL_MASK                                                               0x0000001f
#define UHA_CFG_TP_DFX_WVB_INFO1                                    0x1014
#define UHA_CFG_TP_DFX_WVB_INFO2                                    0x1018
#define UHA_CFG_TP_DFX_WTB_SEL                                      0x101c
#define UHA_CFG_TP_DFX_WTB_SEL_TP_WTB_DFX_SEL_SHIFT                                                              0
#define UHA_CFG_TP_DFX_WTB_SEL_TP_WTB_DFX_SEL_MASK                                                               0x0000001f
#define UHA_CFG_TP_DFX_WTB_INFO1                                    0x1020
#define UHA_CFG_TP_DFX_WTB_INFO2                                    0x1024
#define UHA_CFG_TP_PIPE_DFX_FIRST_ENA                               0x1028
#define UHA_CFG_TP_PIPE_DFX_FIRST_ENA_TP_PIPE_DFX_FIRST_ENA_SHIFT                                                0
#define UHA_CFG_TP_PIPE_DFX_FIRST_ENA_TP_PIPE_DFX_FIRST_ENA_MASK                                                 0x00000001
#define UHA_CFG_TP_PIPE_DFX_PROBE_ENA                               0x102c
#define UHA_CFG_TP_PIPE_DFX_PROBE_ENA_TP_PIPE_DFX_PROBE_ENA_SHIFT                                                0
#define UHA_CFG_TP_PIPE_DFX_PROBE_ENA_TP_PIPE_DFX_PROBE_ENA_MASK                                                 0x00000001
#define UHA_CFG_TP_PIPE_DFX_PARTID_MAP                              0x1030
#define UHA_CFG_TP_PIPE_DFX_OPCODE_MSK                              0x1034
#define UHA_CFG_TP_PIPE_DFX_OPCODE_MSK_TP_PIPE_DFX_OPCODE_MSK_SHIFT                                              0
#define UHA_CFG_TP_PIPE_DFX_OPCODE_MSK_TP_PIPE_DFX_OPCODE_MSK_MASK                                               0x00000001
#define UHA_CFG_TP_PIPE_DFX_OPCODE                                  0x1038
#define UHA_CFG_TP_PIPE_DFX_OPCODE_TP_PIPE_DFX_OPCODE_SHIFT                                                      0
#define UHA_CFG_TP_PIPE_DFX_OPCODE_TP_PIPE_DFX_OPCODE_MASK                                                       0x000000ff
#define UHA_CFG_TP_PIPE_DFX_VWDB_CFGCMO_ENA                         0x103c
#define UHA_CFG_TP_PIPE_DFX_VWDB_CFGCMO_ENA_TP_PIPE_DFX_VWDB_CFGCMO_ENA_SHIFT                                    0
#define UHA_CFG_TP_PIPE_DFX_VWDB_CFGCMO_ENA_TP_PIPE_DFX_VWDB_CFGCMO_ENA_MASK                                     0x00000001
#define UHA_CFG_TP_PIPE_DFX_SRCID_MSK                               0x1040
#define UHA_CFG_TP_PIPE_DFX_SRCID_MSK_TP_PIPE_DFX_SRCID_MSK_SHIFT                                                0
#define UHA_CFG_TP_PIPE_DFX_SRCID_MSK_TP_PIPE_DFX_SRCID_MSK_MASK                                                 0x00000001
#define UHA_CFG_TP_PIPE_DFX_SRCID                                   0x1044
#define UHA_CFG_TP_PIPE_DFX_SRCID_TP_PIPE_DFX_SRCID_SHIFT                                                        0
#define UHA_CFG_TP_PIPE_DFX_SRCID_TP_PIPE_DFX_SRCID_MASK                                                         0x0000ffff
#define UHA_CFG_TP_PIPE_DFX_ADDR_MSK                                0x1048
#define UHA_CFG_TP_PIPE_DFX_ADDR_MSK_TP_PIPE_DFX_ADDR_MSK_SHIFT                                                  0
#define UHA_CFG_TP_PIPE_DFX_ADDR_MSK_TP_PIPE_DFX_ADDR_MSK_MASK                                                   0x00000001
#define UHA_CFG_TP_PIPE_DFX_ADDR_L                                  0x104c
#define UHA_CFG_TP_PIPE_DFX_ADDR_H                                  0x1050
#define UHA_CFG_TP_PIPE_DFX_INDEX_MSK                               0x1054
#define UHA_CFG_TP_PIPE_DFX_INDEX_MSK_TP_PIPE_INDEX_MSK_SHIFT                                                    0
#define UHA_CFG_TP_PIPE_DFX_INDEX_MSK_TP_PIPE_INDEX_MSK_MASK                                                     0x00000001
#define UHA_CFG_TP_PIPE_DFX_INDEX                                   0x1058
#define UHA_CFG_TP_PIPE_DFX_INDEX_TP_PIPE_DFX_INDEX_SHIFT                                                        0
#define UHA_CFG_TP_PIPE_DFX_INDEX_TP_PIPE_DFX_INDEX_MASK                                                         0x00001fff
#define UHA_CFG_TP_PIPE_DFX_WAY_MAP                                 0x105c
#define UHA_CFG_TP_PIPE_DFX_TXNID_MSK                               0x1060
#define UHA_CFG_TP_PIPE_DFX_TXNID_MSK_TP_PIPE_DFX_TXNID_MSK_SHIFT                                                0
#define UHA_CFG_TP_PIPE_DFX_TXNID_MSK_TP_PIPE_DFX_TXNID_MSK_MASK                                                 0x00000001
#define UHA_CFG_TP_PIPE_DFX_TXNID                                   0x1064
#define UHA_CFG_TP_PIPE_DFX_TXNID_TP_PIPE_DFX_TXNID_SHIFT                                                        0
#define UHA_CFG_TP_PIPE_DFX_TXNID_TP_PIPE_DFX_TXNID_MASK                                                         0x00000fff
#define UHA_CFG_TP_PIPE_DFX_HZD_MSK                                 0x1068
#define UHA_CFG_TP_PIPE_DFX_HZD_MSK_TP_PIPE_DFX_HZD_MSK_SHIFT                                                    0
#define UHA_CFG_TP_PIPE_DFX_HZD_MSK_TP_PIPE_DFX_HZD_MSK_MASK                                                     0x00000001
#define UHA_CFG_TP_PIPE_DFX_INFO_CLR                                0x106c
#define UHA_CFG_TP_PIPE_DFX_INFO_CLR_TP_PIPE_DFX_INFO_CLR_SHIFT                                                  0
#define UHA_CFG_TP_PIPE_DFX_TYPE_SEL                                0x1070
#define UHA_CFG_TP_PIPE_DFX_TYPE_SEL_TP_PIPE_DFX_TYPE_SEL_SHIFT                                                  0
#define UHA_CFG_TP_PIPE_DFX_TYPE_SEL_TP_PIPE_DFX_TYPE_SEL_MASK                                                   0x0000000f
#define UHA_CFG_TP_PIPE_DFX_PART_SEL                                0x1074
#define UHA_CFG_TP_PIPE_DFX_PART_SEL_TP_PIPE_DFX_PART_SEL_SHIFT                                                  0
#define UHA_CFG_TP_PIPE_DFX_PART_SEL_TP_PIPE_DFX_PART_SEL_MASK                                                   0x0000000f
#define UHA_CFG_TP_PIPE_DFX_INFO_VLD_MAP                            0x1078
#define UHA_CFG_TP_PIPE_DFX_INFO_VLD_MAP_TP_PIPE_DFX_INFO_VLD_MAP_SHIFT                                          0
#define UHA_CFG_TP_PIPE_DFX_INFO_VLD_MAP_TP_PIPE_DFX_INFO_VLD_MAP_MASK                                           0x000000ff
#define UHA_CFG_TP_PIPE_DFX_INFO0                                   0x107c
#define UHA_CFG_TP_PIPE_DFX_INFO1                                   0x1080
#define UHA_CFG_TP_PIPE_DFX_INFO2                                   0x1084
#define UHA_CFG_TP_PIPE_DFX_INFO3                                   0x1088
#define UHA_CFG_TP_PIPE_CKG_STATE                                   0x108c
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WTB_CKG_STATE_EQ_SHIFT                                                  0
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WTB_CKG_STATE_EQ_MASK                                                   0x00000001
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WTB_CKG_STATE_IQ_SHIFT                                                  1
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WTB_CKG_STATE_IQ_MASK                                                   0x00000002
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WVB_CKG_STATE_EQ_SHIFT                                                  2
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WVB_CKG_STATE_EQ_MASK                                                   0x00000004
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WVB_CKG_STATE_IQ_SHIFT                                                  3
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_WVB_CKG_STATE_IQ_MASK                                                   0x00000008
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_DFX_SHIFT                                               4
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_DFX_MASK                                                0x00000010
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TOP_SHIFT                                               5
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TOP_MASK                                                0x00000020
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC4_SHIFT                                               6
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC4_MASK                                                0x00000040
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC3_SHIFT                                               7
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC3_MASK                                                0x00000080
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC2_SHIFT                                               8
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_TPIPE_CKG_STATE_TC2_MASK                                                0x00000100
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_VPIPE_CKG_STATE_SHIFT                                                   9
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_VPIPE_CKG_STATE_MASK                                                    0x00000200
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_INARB_CKG_STATE_TC1_SHIFT                                               10
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_INARB_CKG_STATE_TC1_MASK                                                0x00000400
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_INARB_CKG_STATE_TOP_SHIFT                                               11
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_INARB_CKG_STATE_TOP_MASK                                                0x00000800
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_CKG_STATE_MBIST_SHIFT                                                   12
#define UHA_CFG_TP_PIPE_CKG_STATE_TP2CFG_CKG_STATE_MBIST_MASK                                                    0x00001000
#define UHA_CFG_TP_TGM_CKG_STATE                                    0x1090
#define UHA_CFG_TP_VCM_CKG_STATE                                    0x1094
#define UHA_CFG_TP_VCM_CKG_STATE_TP2CFG_VCM_CKG_STATE_SHIFT                                                      0
#define UHA_CFG_TP_VCM_CKG_STATE_TP2CFG_VCM_CKG_STATE_MASK                                                       0x0000000f
#define UHA_CFG_DRAMC_DFX_DRQ_BUSY                                  0x1100
#define UHA_CFG_DRAMC_DFX_DRQ_BUSY_DRAMC_DFX_DRQ_BUSY_SHIFT                                                      0
#define UHA_CFG_DRAMC_DFX_DRQ_BUSY_DRAMC_DFX_DRQ_BUSY_MASK                                                       0x0000ffff
#define UHA_CFG_DRAMC_DFX_DRQ_SEL                                   0x1104
#define UHA_CFG_DRAMC_DFX_DRQ_SEL_DRAMC_DFX_DRQ_SEL_SHIFT                                                        0
#define UHA_CFG_DRAMC_DFX_DRQ_SEL_DRAMC_DFX_DRQ_SEL_MASK                                                         0x0000000f
#define UHA_CFG_DRAMC_DFX_DRQ_INFO0                                 0x1108
#define UHA_CFG_DRAMC_DFX_DRQ_INFO1                                 0x110c
#define UHA_CFG_DRAMC_DFX_DRQ_INFO2                                 0x1110
#define UHA_CFG_DRAMC_DFX_IQ_BUSY                                   0x1114
#define UHA_CFG_DRAMC_DFX_IQ_BUSY_DRAMC_DFX_IQ_BUSY_SHIFT                                                        0
#define UHA_CFG_DRAMC_DFX_IQ_BUSY_DRAMC_DFX_IQ_BUSY_MASK                                                         0x0000ffff
#define UHA_CFG_DRAMC_DFX_IQ_SEL                                    0x1118
#define UHA_CFG_DRAMC_DFX_IQ_SEL_DRAMC_DFX_IQ_SEL_SHIFT                                                          0
#define UHA_CFG_DRAMC_DFX_IQ_SEL_DRAMC_DFX_IQ_SEL_MASK                                                           0x0000000f
#define UHA_CFG_DRAMC_DFX_IQ_INFO0                                  0x111c
#define UHA_CFG_DRAMC_DFX_IQ_INFO1                                  0x1120
#define UHA_CFG_DRAMC_DFX_IQ_INFO2                                  0x1124
#define UHA_CFG_DRAMC_DFX_BR_BUSY                                   0x1128
#define UHA_CFG_DRAMC_DFX_BR_BUSY_DRAMC_DFX_BR_BUSY_SHIFT                                                        0
#define UHA_CFG_DRAMC_DFX_BR_BUSY_DRAMC_DFX_BR_BUSY_MASK                                                         0x0000ffff
#define UHA_CFG_DRAMC_DFX_BR_SEL                                    0x112c
#define UHA_CFG_DRAMC_DFX_BR_SEL_DRAMC_DFX_BR_SEL_SHIFT                                                          0
#define UHA_CFG_DRAMC_DFX_BR_SEL_DRAMC_DFX_BR_SEL_MASK                                                           0x0000000f
#define UHA_CFG_DRAMC_DFX_BR_INFO0                                  0x1130
#define UHA_CFG_DRAMC_DFX_BR_INFO1                                  0x1134
#define UHA_CFG_DRAMC_DFX_BR_INFO2                                  0x1138
#define UHA_CFG_DRAMC_DFX_OB_BUSY                                   0x113c
#define UHA_CFG_DRAMC_DFX_OB_BUSY_DRAMC_DFX_OB_BUSY_SHIFT                                                        0
#define UHA_CFG_DRAMC_DFX_OB_BUSY_DRAMC_DFX_OB_BUSY_MASK                                                         0x0000ffff
#define UHA_CFG_DRAMC_DFX_OB_SEL                                    0x1140
#define UHA_CFG_DRAMC_DFX_OB_SEL_DRAMC_DFX_OB_SEL_SHIFT                                                          0
#define UHA_CFG_DRAMC_DFX_OB_SEL_DRAMC_DFX_OB_SEL_MASK                                                           0x0000000f
#define UHA_CFG_DRAMC_DFX_OB_INFO0                                  0x1144
#define UHA_CFG_DRAMC_DFX_OB_INFO1                                  0x1148
#define UHA_CFG_DRAMC_DRQ_RESIZE                                    0x114c
#define UHA_CFG_DRAMC_DRQ_RESIZE_DRQ_MASK_BIT_SHIFT                                                              0
#define UHA_CFG_DRAMC_DRQ_RESIZE_DRQ_MASK_BIT_MASK                                                               0x0000ffff
#define UHA_CFG_DRAMC_DRQ_RESIZE_DRQ_TOKEN_RESERVED_NUM_SHIFT                                                    16
#define UHA_CFG_DRAMC_DRQ_RESIZE_DRQ_TOKEN_RESERVED_NUM_MASK                                                     0x001f0000
#define UHA_CFG_DRAMC_UB_RESIZE                                     0x1150
#define UHA_CFG_DRAMC_UB_RESIZE_UB_MASK_BIT_SHIFT                                                                0
#define UHA_CFG_DRAMC_UB_RESIZE_UB_MASK_BIT_MASK                                                                 0x0000ffff
#define UHA_CFG_DRAMC_CKG_STATE0                                    0x1154
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_DRQ_SHIFT                                                   0
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_DRQ_MASK                                                    0x0000ffff
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_DRQ_TOKEN_SHIFT                                             16
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_DRQ_TOKEN_MASK                                              0x00010000
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_IQ_SHIFT                                                    17
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_IQ_MASK                                                     0x01fe0000
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_REQ_IQ_SHIFT                                                25
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_REQ_IQ_MASK                                                 0x02000000
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_LAT_CFG_SHIFT                                               26
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_LAT_CFG_MASK                                                0x04000000
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_REQ_OB_SHIFT                                                27
#define UHA_CFG_DRAMC_CKG_STATE0_DRAMC2CFG_CKG_U_CKG_REQ_OB_MASK                                                 0x08000000
#define UHA_CFG_DRAMC_CKG_STATE1                                    0x1158
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_MEMI_SHIFT                                                  0
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_MEMI_MASK                                                   0x0000000f
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_MEMO_SHIFT                                                  4
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_MEMO_MASK                                                   0x000000f0
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_OB_SHIFT                                                    8
#define UHA_CFG_DRAMC_CKG_STATE1_DRAMC2CFG_CKG_U_CKG_OB_MASK                                                     0x000fff00
#define UHA_CFG_DB_DFX_SWBUF_BUSY                                   0x1200
#define UHA_CFG_DB_DFX_SWBUF_BUSY_DB_DFX_SWBUF_BUSY_SHIFT                                                        0
#define UHA_CFG_DB_DFX_SWBUF_BUSY_DB_DFX_SWBUF_BUSY_MASK                                                         0x000000ff
#define UHA_CFG_DB_DFX_SWBUF_SEL                                    0x1204
#define UHA_CFG_DB_DFX_SWBUF_SEL_DB_DFX_SWBUF_SEL_SHIFT                                                          0
#define UHA_CFG_DB_DFX_SWBUF_SEL_DB_DFX_SWBUF_SEL_MASK                                                           0x00000007
#define UHA_CFG_DB_DFX_SWBUF_INFO                                   0x1208
#define UHA_CFG_DB_DFX_MRBUF_BUSY                                   0x120c
#define UHA_CFG_DB_DFX_MRBUF_BUSY_DB_DFX_MRBUF_BUSY_SHIFT                                                        0
#define UHA_CFG_DB_DFX_MRBUF_BUSY_DB_DFX_MRBUF_BUSY_MASK                                                         0x000000ff
#define UHA_CFG_DB_DFX_MRBUF_SEL                                    0x1210
#define UHA_CFG_DB_DFX_MRBUF_SEL_DB_DFX_MRBUF_SEL_SHIFT                                                          0
#define UHA_CFG_DB_DFX_MRBUF_SEL_DB_DFX_MRBUF_SEL_MASK                                                           0x00000007
#define UHA_CFG_DB_DFX_MRBUF_INFO                                   0x1214
#define UHA_CFG_DB_DFX_MGBUF_BUSY                                   0x1218
#define UHA_CFG_DB_DFX_MGBUF_BUSY_DB_DFX_MGBUF_BUSY_SHIFT                                                        0
#define UHA_CFG_DB_DFX_MGBUF_BUSY_DB_DFX_MGBUF_BUSY_MASK                                                         0x000000ff
#define UHA_CFG_DB_DFX_MGBUF_SEL                                    0x121c
#define UHA_CFG_DB_DFX_MGBUF_SEL_DB_DFX_MGBUF_SEL_SHIFT                                                          0
#define UHA_CFG_DB_DFX_MGBUF_SEL_DB_DFX_MGBUF_SEL_MASK                                                           0x00000007
#define UHA_CFG_DB_DFX_MGBUF_INFO                                   0x1220
#define UHA_CFG_DB_DFX_RS_BUSY                                      0x1224
#define UHA_CFG_DB_DFX_RS_BUSY_DB_DFX_RS_BUSY_SHIFT                                                              0
#define UHA_CFG_DB_DFX_RS_BUSY_DB_DFX_RS_BUSY_MASK                                                               0x00000003
#define UHA_CFG_DB_DFX_RS_SEL                                       0x1228
#define UHA_CFG_DB_DFX_RS_SEL_DB_DFX_RS_SEL_SHIFT                                                                0
#define UHA_CFG_DB_DFX_RS_SEL_DB_DFX_RS_SEL_MASK                                                                 0x00000001
#define UHA_CFG_DB_DFX_RS_INFO                                      0x122c
#define UHA_CFG_DB_DFX_CTRL_BUSY0                                   0x1230
#define UHA_CFG_DB_DFX_CTRL_BUSY1                                   0x1234
#define UHA_CFG_DB_DFX_CTRL_SEL                                     0x1238
#define UHA_CFG_DB_DFX_CTRL_SEL_DB_DFX_CTRL_SEL_SHIFT                                                            0
#define UHA_CFG_DB_DFX_CTRL_SEL_DB_DFX_CTRL_SEL_MASK                                                             0x0000003f
#define UHA_CFG_DB_DFX_CTRL_INFO                                    0x123c
#define UHA_CFG_DB_SLV_WRBUF_MASK                                   0x1240
#define UHA_CFG_DB_MST_RDBUF_MASK                                   0x1244
#define UHA_CFG_DB_MERGE_BUF_MASK                                   0x1248
#define UHA_CFG_DB_CTRL_ENTRY_CKG_STATE0                            0x124c
#define UHA_CFG_DB_CTRL_ENTRY_CKG_STATE1                            0x1250
#define UHA_CFG_DB_CKG_STATE                                        0x1254
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_DRAMC_WR_CKG_SHIFT                                                      0
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_DRAMC_WR_CKG_MASK                                                       0x00000001
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_DBMEM_CKG_SHIFT                                                         1
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_DBMEM_CKG_MASK                                                          0x00000002
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_CTRL_CKG_SHIFT                                                          2
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_CTRL_CKG_MASK                                                           0x00000004
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_MERGE_BUF_CKG_SHIFT                                                     3
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_MERGE_BUF_CKG_MASK                                                      0x00000008
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_RD_CKG_SHIFT                                                            4
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_RD_CKG_MASK                                                             0x00000010
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_REQ_RS_DRAMC_CKG_SHIFT                                                  5
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_REQ_RS_DRAMC_CKG_MASK                                                   0x00000020
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_REQ_RS_EDF_CKG_SHIFT                                                    6
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_REQ_RS_EDF_CKG_MASK                                                     0x000000c0
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_WR_CKG_SHIFT                                                            8
#define UHA_CFG_DB_CKG_STATE_DB2CFG_U_DB_WR_CKG_MASK                                                             0x00000100
#define UHA_CFG_DB_BUF_CKG_STATE                                    0x1258
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_SLV_WDAT_BUF_CKG_SHIFT                                              0
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_SLV_WDAT_BUF_CKG_MASK                                               0x000000ff
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_MST_RDAT_BUF_CKG_SHIFT                                              8
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_MST_RDAT_BUF_CKG_MASK                                               0x0000ff00
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_MB_ENTRY_CKG_SHIFT                                                  16
#define UHA_CFG_DB_BUF_CKG_STATE_DB2CFG_U_DB_MB_ENTRY_CKG_MASK                                                   0x00ff0000
#define UHA_CFG_DB_VLD_RDY_STATE                                    0x125c
#define UHA_CFG_DB_VLD_RDY_STATE_MST_DB_RXDAT_VLD_RDY_SHIFT                                                      0
#define UHA_CFG_DB_VLD_RDY_STATE_MST_DB_RXDAT_VLD_RDY_MASK                                                       0x00000001
#define UHA_CFG_DB_VLD_RDY_STATE_SLV_DB_RXDAT_VLD_RDY_SHIFT                                                      1
#define UHA_CFG_DB_VLD_RDY_STATE_SLV_DB_RXDAT_VLD_RDY_MASK                                                       0x00000002
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_EDFM_VLD_RDY_SHIFT                                                       2
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_EDFM_VLD_RDY_MASK                                                        0x00000004
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_EDFS_VLD_RDY_SHIFT                                                       3
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_EDFS_VLD_RDY_MASK                                                        0x00000008
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_DRAMC_VLD_RDY_SHIFT                                                      4
#define UHA_CFG_DB_VLD_RDY_STATE_PCQ_DB_DRAMC_VLD_RDY_MASK                                                       0x00000010
#define UHA_CFG_DB_VLD_RDY_STATE_DB_TP_TOKEN_REQ_SHIFT                                                           5
#define UHA_CFG_DB_VLD_RDY_STATE_DB_TP_TOKEN_REQ_MASK                                                            0x00000020
#define UHA_CFG_ICQ_BUF_STATE                                       0x1300
#define UHA_CFG_ICQ_BUF_STATE_ICQ_BUF_EMPTY_SHIFT                                                                0
#define UHA_CFG_ICQ_BUF_STATE_ICQ_BUF_EMPTY_MASK                                                                 0x00000001
#define UHA_CFG_ICQ_BUF_STATE_ICQ_BUF_FULL_SHIFT                                                                 1
#define UHA_CFG_ICQ_BUF_STATE_ICQ_BUF_FULL_MASK                                                                  0x00000002
#define UHA_CFG_ICQ_BUF_BUSY                                        0x1304
#define UHA_CFG_ICQ_BUF_SEL                                         0x1308
#define UHA_CFG_ICQ_BUF_SEL_ICQ_BUF_SEL_SHIFT                                                                    0
#define UHA_CFG_ICQ_BUF_SEL_ICQ_BUF_SEL_MASK                                                                     0x0000003f
#define UHA_CFG_ICQ_BUF_FSM_STATE                                   0x130c
#define UHA_CFG_ICQ_BUF_FSM_STATE_ICQ_BUF_STATE_SHIFT                                                            0
#define UHA_CFG_ICQ_BUF_FSM_STATE_ICQ_BUF_STATE_MASK                                                             0x0000003f
#define UHA_CFG_ECFM_FIFO_STATE                                     0x1310
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_VWDB_FIFO_EMPTY_SHIFT                                                       0
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_VWDB_FIFO_EMPTY_MASK                                                        0x00000001
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_VWDB_FIFO_FULL_SHIFT                                                        1
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_VWDB_FIFO_FULL_MASK                                                         0x00000002
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_TP_FIFO_EMPTY_SHIFT                                                         4
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_TP_FIFO_EMPTY_MASK                                                          0x00000010
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_TP_FIFO_FULL_SHIFT                                                          5
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_TP_FIFO_FULL_MASK                                                           0x00000020
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_PCQ_FIFO_EMPTY_SHIFT                                                        8
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_PCQ_FIFO_EMPTY_MASK                                                         0x00000100
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_PCQ_FIFO_FULL_SHIFT                                                         9
#define UHA_CFG_ECFM_FIFO_STATE_ECFM_PCQ_FIFO_FULL_MASK                                                          0x00000200
#define UHA_CFG_EDFS_FIFO_STATE                                     0x1314
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_BYP_FIFO_EMPTY_SHIFT                                                     0
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_BYP_FIFO_EMPTY_MASK                                                      0x00000001
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_BYP_FIFO_FULL_SHIFT                                                      1
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_BYP_FIFO_FULL_MASK                                                       0x00000002
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_FIFO_EMPTY_SHIFT                                                         4
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_FIFO_EMPTY_MASK                                                          0x00000010
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_FIFO_FULL_SHIFT                                                          5
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DB_FIFO_FULL_MASK                                                           0x00000020
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DRAMC_FIFO_EMPTY_SHIFT                                                      8
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DRAMC_FIFO_EMPTY_MASK                                                       0x00000100
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DRAMC_FIFO_FULL_SHIFT                                                       9
#define UHA_CFG_EDFS_FIFO_STATE_EDFS_DRAMC_FIFO_FULL_MASK                                                        0x00000200
#define UHA_CFG_EDFM_FIFO_STATE                                     0x1318
#define UHA_CFG_EDFM_FIFO_STATE_EDFM_FIFO_EMPTY_SHIFT                                                            0
#define UHA_CFG_EDFM_FIFO_STATE_EDFM_FIFO_EMPTY_MASK                                                             0x00000001
#define UHA_CFG_EDFM_FIFO_STATE_EDFM_FIFO_FULL_SHIFT                                                             1
#define UHA_CFG_EDFM_FIFO_STATE_EDFM_FIFO_FULL_MASK                                                              0x00000002
#define UHA_CFG_ERFS_FIFO_STATE                                     0x131c
#define UHA_CFG_ERFS_FIFO_STATE_ERFS_FIFO_EMPTY_SHIFT                                                            0
#define UHA_CFG_ERFS_FIFO_STATE_ERFS_FIFO_EMPTY_MASK                                                             0x00000001
#define UHA_CFG_ERFS_FIFO_STATE_ERFS_FIFO_FULL_SHIFT                                                             1
#define UHA_CFG_ERFS_FIFO_STATE_ERFS_FIFO_FULL_MASK                                                              0x00000002
#define UHA_CFG_ICQ_BUF_RX_CUP_CNT                                  0x1320
#define UHA_CFG_ICQ_BUF_RX_CMO_CNT                                  0x1324
#define UHA_CFG_ICQ_BUF_RX_FLUSH_CNT                                0x1328
#define UHA_CFG_ICQ_BUF_TX_NORMAL_CNT                               0x132c
#define UHA_CFG_ICQ_BUF_TX_BYPASS_CNT                               0x1330
#define UHA_CFG_ICQ_RETRY_RX_CNT                                    0x1334
#define UHA_CFG_ICQ_RETRY_TX_ACK_CNT                                0x1338
#define UHA_CFG_ICQ_RETRY_TX_PCRDT_CNT                              0x133c
#define UHA_CFG_ICQ_BUF_CNT                                         0x1340
#define UHA_CFG_ICQ_BUF_CNT_ICQ_BUF_CNT_SHIFT                                                                    0
#define UHA_CFG_ICQ_BUF_CNT_ICQ_BUF_CNT_MASK                                                                     0x0000ffff
#define UHA_CFG_ICQ_RTY_FIFO_STATE                                  0x1344
#define UHA_CFG_ICQ_RTY_FIFO_STATE_ICQ_RTY_FIFO_EMPTY_SHIFT                                                      0
#define UHA_CFG_ICQ_RTY_FIFO_STATE_ICQ_RTY_FIFO_EMPTY_MASK                                                       0x00000001
#define UHA_CFG_ICQ_RTY_FIFO_STATE_ICQ_RTY_FIFO_FULL_SHIFT                                                       1
#define UHA_CFG_ICQ_RTY_FIFO_STATE_ICQ_RTY_FIFO_FULL_MASK                                                        0x00000002
#define UHA_CFG_ICQ_RTY_ENT_STATE                                   0x1348
#define UHA_CFG_ICQ_RTY_ENT_STATE_ICQ_RTY_ENT_EMPTY_SHIFT                                                        0
#define UHA_CFG_ICQ_RTY_ENT_STATE_ICQ_RTY_ENT_EMPTY_MASK                                                         0x00000001
#define UHA_CFG_ICQ_RTY_ENT_STATE_ICQ_RTY_ENT_FULL_SHIFT                                                         1
#define UHA_CFG_ICQ_RTY_ENT_STATE_ICQ_RTY_ENT_FULL_MASK                                                          0x00000002
#define UHA_CFG_ICQ_RTY_ENT_SEL                                     0x134c
#define UHA_CFG_ICQ_RTY_ENT_SEL_ICQ_RTY_ENT_SEL_SHIFT                                                            0
#define UHA_CFG_ICQ_RTY_ENT_SEL_ICQ_RTY_ENT_SEL_MASK                                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_ENT_INFO0                                   0x1350
#define UHA_CFG_ICQ_RTY_ENT_INFO1                                   0x1354
#define UHA_CFG_ICQ_RTY_ENT_INFO2                                   0x1358
#define UHA_CFG_ICQ_RTY_TRSNSCLASS0_OSD_CNT                         0x135c
#define UHA_CFG_ICQ_RTY_TRSNSCLASS0_OSD_CNT_ICQ_RTY_TC0_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS0_OSD_CNT_ICQ_RTY_TC0_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS1_OSD_CNT                         0x1360
#define UHA_CFG_ICQ_RTY_TRSNSCLASS1_OSD_CNT_ICQ_RTY_TC1_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS1_OSD_CNT_ICQ_RTY_TC1_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS2_OSD_CNT                         0x1364
#define UHA_CFG_ICQ_RTY_TRSNSCLASS2_OSD_CNT_ICQ_RTY_TC2_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS2_OSD_CNT_ICQ_RTY_TC2_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS3_OSD_CNT                         0x1368
#define UHA_CFG_ICQ_RTY_TRSNSCLASS3_OSD_CNT_ICQ_RTY_TC3_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS3_OSD_CNT_ICQ_RTY_TC3_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS4_OSD_CNT                         0x136c
#define UHA_CFG_ICQ_RTY_TRSNSCLASS4_OSD_CNT_ICQ_RTY_TC4_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS4_OSD_CNT_ICQ_RTY_TC4_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS5_OSD_CNT                         0x1370
#define UHA_CFG_ICQ_RTY_TRSNSCLASS5_OSD_CNT_ICQ_RTY_TC5_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS5_OSD_CNT_ICQ_RTY_TC5_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS6_OSD_CNT                         0x1374
#define UHA_CFG_ICQ_RTY_TRSNSCLASS6_OSD_CNT_ICQ_RTY_TC6_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS6_OSD_CNT_ICQ_RTY_TC6_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_RTY_TRSNSCLASS7_OSD_CNT                         0x1378
#define UHA_CFG_ICQ_RTY_TRSNSCLASS7_OSD_CNT_ICQ_RTY_TC7_OSD_CNT_SHIFT                                            0
#define UHA_CFG_ICQ_RTY_TRSNSCLASS7_OSD_CNT_ICQ_RTY_TC7_OSD_CNT_MASK                                             0x0000ffff
#define UHA_CFG_ICQ_BUF_CNT_CLR                                     0x137c
#define UHA_CFG_ICQ_BUF_CNT_CLR_ICQ_BUF_CNT_CLR_SHIFT                                                            0
#define UHA_CFG_ICQ_BUF_RESIZE                                      0x1380
#define UHA_CFG_ICQ_PARTID_CNT0                                     0x1384
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID0_CNT_SHIFT                                                            0
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID0_CNT_MASK                                                             0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID1_CNT_SHIFT                                                            8
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID1_CNT_MASK                                                             0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID2_CNT_SHIFT                                                            16
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID2_CNT_MASK                                                             0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID3_CNT_SHIFT                                                            24
#define UHA_CFG_ICQ_PARTID_CNT0_ICQ_PARTID3_CNT_MASK                                                             0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT1                                     0x1388
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID4_CNT_SHIFT                                                            0
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID4_CNT_MASK                                                             0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID5_CNT_SHIFT                                                            8
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID5_CNT_MASK                                                             0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID6_CNT_SHIFT                                                            16
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID6_CNT_MASK                                                             0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID7_CNT_SHIFT                                                            24
#define UHA_CFG_ICQ_PARTID_CNT1_ICQ_PARTID7_CNT_MASK                                                             0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT2                                     0x138c
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID8_CNT_SHIFT                                                            0
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID8_CNT_MASK                                                             0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID9_CNT_SHIFT                                                            8
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID9_CNT_MASK                                                             0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID10_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID10_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID11_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT2_ICQ_PARTID11_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT3                                     0x1390
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID12_CNT_SHIFT                                                           0
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID12_CNT_MASK                                                            0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID13_CNT_SHIFT                                                           8
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID13_CNT_MASK                                                            0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID14_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID14_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID15_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT3_ICQ_PARTID15_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT4                                     0x1394
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID16_CNT_SHIFT                                                           0
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID16_CNT_MASK                                                            0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID17_CNT_SHIFT                                                           8
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID17_CNT_MASK                                                            0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID18_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID18_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID19_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT4_ICQ_PARTID19_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT5                                     0x1398
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID20_CNT_SHIFT                                                           0
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID20_CNT_MASK                                                            0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID21_CNT_SHIFT                                                           8
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID21_CNT_MASK                                                            0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID22_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID22_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID23_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT5_ICQ_PARTID23_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT6                                     0x139c
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID24_CNT_SHIFT                                                           0
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID24_CNT_MASK                                                            0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID25_CNT_SHIFT                                                           8
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID25_CNT_MASK                                                            0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID26_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID26_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID27_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT6_ICQ_PARTID27_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_PARTID_CNT7                                     0x13a0
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID28_CNT_SHIFT                                                           0
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID28_CNT_MASK                                                            0x0000003f
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID29_CNT_SHIFT                                                           8
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID29_CNT_MASK                                                            0x00003f00
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID30_CNT_SHIFT                                                           16
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID30_CNT_MASK                                                            0x003f0000
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID31_CNT_SHIFT                                                           24
#define UHA_CFG_ICQ_PARTID_CNT7_ICQ_PARTID31_CNT_MASK                                                            0x3f000000
#define UHA_CFG_ICQ_BUF_HZD                                         0x13a4
#define UHA_CFG_QUE_VLD_RDY_STATE                                   0x13a8
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_SLV_VLD_RDY_STATE_SHIFT                                                    0
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_SLV_VLD_RDY_STATE_MASK                                                     0x00000001
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_CMO_VLD_RDY_STATE_SHIFT                                                    1
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_CMO_VLD_RDY_STATE_MASK                                                     0x00000002
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_RTY_VLD_RDY_STATE_SHIFT                                                    2
#define UHA_CFG_QUE_VLD_RDY_STATE_ICQ_RTY_VLD_RDY_STATE_MASK                                                     0x00000004
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_SLV_VLD_RDY_STATE_SHIFT                                                   3
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_SLV_VLD_RDY_STATE_MASK                                                    0x00000008
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DRAMC_VLD_RDY_STATE_SHIFT                                                 4
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DRAMC_VLD_RDY_STATE_MASK                                                  0x00000010
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DB_BPS_VLD_RDY_STATE_SHIFT                                                5
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DB_BPS_VLD_RDY_STATE_MASK                                                 0x00000020
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DB_VLD_RDY_STATE_SHIFT                                                    6
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFS_DB_VLD_RDY_STATE_MASK                                                     0x00000040
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFM_MST_VLD_RDY_STATE_SHIFT                                                   7
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFM_MST_VLD_RDY_STATE_MASK                                                    0x00000080
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFM_DB_VLD_RDY_STATE_SHIFT                                                    8
#define UHA_CFG_QUE_VLD_RDY_STATE_EDFM_DB_VLD_RDY_STATE_MASK                                                     0x00000100
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_SLV_VLD_RDY_STATE_SHIFT                                                   9
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_SLV_VLD_RDY_STATE_MASK                                                    0x00000200
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_ICQ_VLD_RDY_STATE_SHIFT                                                   10
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_ICQ_VLD_RDY_STATE_MASK                                                    0x00000400
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_PCQ_VLD_RDY_STATE_SHIFT                                                   11
#define UHA_CFG_QUE_VLD_RDY_STATE_ERFS_PCQ_VLD_RDY_STATE_MASK                                                    0x00000800
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_MST_VLD_RDY_STATE_SHIFT                                                   12
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_MST_VLD_RDY_STATE_MASK                                                    0x00001000
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_TP_VLD_RDY_STATE_SHIFT                                                    13
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_TP_VLD_RDY_STATE_MASK                                                     0x00002000
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_PCQ_VLD_RDY_STATE_SHIFT                                                   14
#define UHA_CFG_QUE_VLD_RDY_STATE_ECFM_PCQ_VLD_RDY_STATE_MASK                                                    0x00004000
#define UHA_CFG_QUE_CKG_STATE                                       0x13ac
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_RTY_STATE_SHIFT                                                        0
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_RTY_STATE_MASK                                                         0x00000001
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ICQ_STATE_SHIFT                                                        1
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ICQ_STATE_MASK                                                         0x00000002
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ERFS_STATE_SHIFT                                                       2
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ERFS_STATE_MASK                                                        0x00000004
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_EDFS_STATE_SHIFT                                                       3
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_EDFS_STATE_MASK                                                        0x00000008
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_EDFM_STATE_SHIFT                                                       4
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_EDFM_STATE_MASK                                                        0x00000010
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_OSD_FC_STATE_SHIFT                                                     5
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_OSD_FC_STATE_MASK                                                      0x00000020
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_BW_FC_STATE_SHIFT                                                      6
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_BW_FC_STATE_MASK                                                       0x00000040
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_OSD_STATE_SHIFT                                                        7
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_OSD_STATE_MASK                                                         0x00000080
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ECFM_STATE_SHIFT                                                       8
#define UHA_CFG_QUE_CKG_STATE_QUE2CFG_CLK_ECFM_STATE_MASK                                                        0x00000100
#define UHA_CFG_QUE_BUF_CKG_STATE                                   0x13b0
#define UHA_CFG_QUE_BUF_DATA_CKG_STATE                              0x13b4
#define UHA_CFG_ICQ_RTY_DFX_EN                                      0x13b8
#define UHA_CFG_ICQ_RTY_DFX_EN_ICQ_RTY_DEL_EN_SHIFT                                                              0
#define UHA_CFG_ICQ_RTY_DFX_EN_ICQ_RTY_DEL_EN_MASK                                                               0x00000001
#define UHA_CFG_ICQ_RTY_DFX_EN_ICQ_RTY_ENT_SEL_EN_SHIFT                                                          4
#define UHA_CFG_ICQ_RTY_DFX_EN_ICQ_RTY_ENT_SEL_EN_MASK                                                           0x00000010
#define UHA_CFG_ICQ_BUF_DFX_EN                                      0x13bc
#define UHA_CFG_ICQ_BUF_DFX_EN_ICQ_BUF_DFX_EN_SHIFT                                                              0
#define UHA_CFG_ICQ_BUF_DFX_EN_ICQ_BUF_DFX_EN_MASK                                                               0x00000001
#define UHA_CFG_ICQ_BUF_DFX_EN_ICQ_BUF_PARTID_EN_SHIFT                                                           4
#define UHA_CFG_ICQ_BUF_DFX_EN_ICQ_BUF_PARTID_EN_MASK                                                            0x00000010
#define UHA_CFG_CFGCMO_BUF_STATE                                    0x1400
#define UHA_CFG_CFGCMO_FIFO_STATE                                   0x1404
#define UHA_CFG_CFGCMO_FIFO_STATE_CMO2CFG_FIFO_STATE_SHIFT                                                       0
#define UHA_CFG_CFGCMO_FIFO_STATE_CMO2CFG_FIFO_STATE_MASK                                                        0x00000003
#define UHA_CFG_CFGCMO_OST                                          0x1408
#define UHA_CFG_CFGCMO_OST_CMO2CFG_CFGCMO_OST_SHIFT                                                              0
#define UHA_CFG_CFGCMO_OST_CMO2CFG_CFGCMO_OST_MASK                                                               0x0000000f
#define UHA_CFG_VWDBCMO_OST                                         0x140c
#define UHA_CFG_VWDBCMO_OST_CMO2CFG_VWDBCMO_OST_SHIFT                                                            0
#define UHA_CFG_VWDBCMO_OST_CMO2CFG_VWDBCMO_OST_MASK                                                             0x0000001f
#define UHA_CFG_CMO_CKG_STATE                                       0x1410
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_FIFO_CKG_SHIFT                                                      0
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_FIFO_CKG_MASK                                                       0x00000001
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_STATE_CKG_SHIFT                                                     1
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_STATE_CKG_MASK                                                      0x00000002
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_DATA_CKG_SHIFT                                                      2
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CFGCMO_DATA_CKG_MASK                                                       0x00000004
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_UHA_CKG_SHIFT                                                              3
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_UHA_CKG_MASK                                                               0x00000008
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CMO_CKG_SHIFT                                                              4
#define UHA_CFG_CMO_CKG_STATE_CMO2CFG_CMO_CKG_MASK                                                               0x00000010
#define UHA_CFG_CFGCMO_EVENT_STATE                                  0x1414
#define UHA_CFG_CFGCMO_EVENT_STATE_CMO2CFG_CFGCMO_EVENT_STATE_SHIFT                                              0
#define UHA_CFG_CFGCMO_EVENT_STATE_CMO2CFG_CFGCMO_EVENT_STATE_MASK                                               0x0000007f
#define UHA_CFG_LP_DMEM_FSM0                                        0x1500
#define UHA_CFG_LP_DMEM_FSM0_DMEM_FSM0_STABLE_SHIFT                                                              0
#define UHA_CFG_LP_DMEM_FSM0_DMEM_FSM0_STABLE_MASK                                                               0x00000001
#define UHA_CFG_LP_DMEM_FSM0_DMEM_FSM0_STATE_SHIFT                                                               4
#define UHA_CFG_LP_DMEM_FSM0_DMEM_FSM0_STATE_MASK                                                                0x00000070
#define UHA_CFG_LP_DMEM_FSM1                                        0x1504
#define UHA_CFG_LP_DMEM_FSM1_DMEM_FSM1_STABLE_SHIFT                                                              0
#define UHA_CFG_LP_DMEM_FSM1_DMEM_FSM1_STABLE_MASK                                                               0x00000001
#define UHA_CFG_LP_DMEM_FSM1_DMEM_FSM1_STATE_SHIFT                                                               4
#define UHA_CFG_LP_DMEM_FSM1_DMEM_FSM1_STATE_MASK                                                                0x00000070
#define UHA_CFG_LP_DMEM_FSM2                                        0x1508
#define UHA_CFG_LP_DMEM_FSM2_DMEM_FSM2_STABLE_SHIFT                                                              0
#define UHA_CFG_LP_DMEM_FSM2_DMEM_FSM2_STABLE_MASK                                                               0x00000001
#define UHA_CFG_LP_DMEM_FSM2_DMEM_FSM2_STATE_SHIFT                                                               4
#define UHA_CFG_LP_DMEM_FSM2_DMEM_FSM2_STATE_MASK                                                                0x00000070
#define UHA_CFG_LP_DMEM_FSM3                                        0x150c
#define UHA_CFG_LP_DMEM_FSM3_DMEM_FSM3_STABLE_SHIFT                                                              0
#define UHA_CFG_LP_DMEM_FSM3_DMEM_FSM3_STABLE_MASK                                                               0x00000001
#define UHA_CFG_LP_DMEM_FSM3_DMEM_FSM3_STATE_SHIFT                                                               4
#define UHA_CFG_LP_DMEM_FSM3_DMEM_FSM3_STATE_MASK                                                                0x00000070
#define UHA_CFG_LP_TMEM_FSM                                         0x1510
#define UHA_CFG_LP_TMEM_FSM_TMEM_FSM_STABLE_SHIFT                                                                0
#define UHA_CFG_LP_TMEM_FSM_TMEM_FSM_STABLE_MASK                                                                 0x00000001
#define UHA_CFG_LP_TMEM_FSM_TMEM_FSM_STATE_SHIFT                                                                 4
#define UHA_CFG_LP_TMEM_FSM_TMEM_FSM_STATE_MASK                                                                  0x00000070
#define UHA_CFG_LP_DMEM_HIS_FSM0                                    0x1514
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_LAST_FSM0_SHIFT                                                            0
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_LAST_FSM0_MASK                                                             0x00000007
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_SECOND_FSM0_SHIFT                                                          4
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_SECOND_FSM0_MASK                                                           0x00000070
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_THIRD_FSM0_SHIFT                                                           8
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_THIRD_FSM0_MASK                                                            0x00000700
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_FOURTH_FSM0_SHIFT                                                          12
#define UHA_CFG_LP_DMEM_HIS_FSM0_DMEM_FOURTH_FSM0_MASK                                                           0x00007000
#define UHA_CFG_LP_DMEM_HIS_FSM1                                    0x1518
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_LAST_FSM1_SHIFT                                                            0
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_LAST_FSM1_MASK                                                             0x00000007
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_SECOND_FSM1_SHIFT                                                          4
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_SECOND_FSM1_MASK                                                           0x00000070
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_THIRD_FSM1_SHIFT                                                           8
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_THIRD_FSM1_MASK                                                            0x00000700
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_FOURTH_FSM1_SHIFT                                                          12
#define UHA_CFG_LP_DMEM_HIS_FSM1_DMEM_FOURTH_FSM1_MASK                                                           0x00007000
#define UHA_CFG_LP_DMEM_HIS_FSM2                                    0x151c
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_LAST_FSM2_SHIFT                                                            0
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_LAST_FSM2_MASK                                                             0x00000007
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_SECOND_FSM2_SHIFT                                                          4
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_SECOND_FSM2_MASK                                                           0x00000070
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_THIRD_FSM2_SHIFT                                                           8
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_THIRD_FSM2_MASK                                                            0x00000700
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_FOURTH_FSM2_SHIFT                                                          12
#define UHA_CFG_LP_DMEM_HIS_FSM2_DMEM_FOURTH_FSM2_MASK                                                           0x00007000
#define UHA_CFG_LP_DMEM_HIS_FSM3                                    0x1520
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_LAST_FSM3_SHIFT                                                            0
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_LAST_FSM3_MASK                                                             0x00000007
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_SECOND_FSM3_SHIFT                                                          4
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_SECOND_FSM3_MASK                                                           0x00000070
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_THIRD_FSM3_SHIFT                                                           8
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_THIRD_FSM3_MASK                                                            0x00000700
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_FOURTH_FSM3_SHIFT                                                          12
#define UHA_CFG_LP_DMEM_HIS_FSM3_DMEM_FOURTH_FSM3_MASK                                                           0x00007000
#define UHA_CFG_LP_TMEM_HIS_FSM                                     0x1524
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_LAST_FSM_SHIFT                                                              0
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_LAST_FSM_MASK                                                               0x00000007
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_SECOND_FSM_SHIFT                                                            4
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_SECOND_FSM_MASK                                                             0x00000070
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_THIRD_FSM_SHIFT                                                             8
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_THIRD_FSM_MASK                                                              0x00000700
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_FOURTH_FSM_SHIFT                                                            12
#define UHA_CFG_LP_TMEM_HIS_FSM_TMEM_FOURTH_FSM_MASK                                                             0x00007000
#define UHA_CFG_LP_HW_DMEM_SD                                       0x1528
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG0_SD_SHIFT                                                               0
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG0_SD_MASK                                                                0x00000001
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG1_SD_SHIFT                                                               4
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG1_SD_MASK                                                                0x00000010
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG2_SD_SHIFT                                                               8
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG2_SD_MASK                                                                0x00000100
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG3_SD_SHIFT                                                               12
#define UHA_CFG_LP_HW_DMEM_SD_HW_DMEM_WG3_SD_MASK                                                                0x00001000
#define UHA_CFG_LP_HW_DMEM_DS                                       0x152c
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG0_DS_SHIFT                                                               0
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG0_DS_MASK                                                                0x00000001
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG1_DS_SHIFT                                                               4
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG1_DS_MASK                                                                0x00000010
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG2_DS_SHIFT                                                               8
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG2_DS_MASK                                                                0x00000100
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG3_DS_SHIFT                                                               12
#define UHA_CFG_LP_HW_DMEM_DS_HW_DMEM_WG3_DS_MASK                                                                0x00001000
#define UHA_CFG_LP_HW_DMEM_LS                                       0x1530
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST0_LS_SHIFT                                                         0
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST0_LS_MASK                                                          0x00000001
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST1_LS_SHIFT                                                         1
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST1_LS_MASK                                                          0x00000002
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST2_LS_SHIFT                                                         2
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST2_LS_MASK                                                          0x00000004
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST3_LS_SHIFT                                                         3
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST3_LS_MASK                                                          0x00000008
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST4_LS_SHIFT                                                         4
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST4_LS_MASK                                                          0x00000010
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST5_LS_SHIFT                                                         5
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST5_LS_MASK                                                          0x00000020
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST6_LS_SHIFT                                                         6
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST6_LS_MASK                                                          0x00000040
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST7_LS_SHIFT                                                         7
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG0_INST7_LS_MASK                                                          0x00000080
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST0_LS_SHIFT                                                         8
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST0_LS_MASK                                                          0x00000100
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST1_LS_SHIFT                                                         9
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST1_LS_MASK                                                          0x00000200
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST2_LS_SHIFT                                                         10
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST2_LS_MASK                                                          0x00000400
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST3_LS_SHIFT                                                         11
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST3_LS_MASK                                                          0x00000800
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST4_LS_SHIFT                                                         12
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST4_LS_MASK                                                          0x00001000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST5_LS_SHIFT                                                         13
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST5_LS_MASK                                                          0x00002000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST6_LS_SHIFT                                                         14
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST6_LS_MASK                                                          0x00004000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST7_LS_SHIFT                                                         15
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG1_INST7_LS_MASK                                                          0x00008000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST0_LS_SHIFT                                                         16
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST0_LS_MASK                                                          0x00010000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST1_LS_SHIFT                                                         17
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST1_LS_MASK                                                          0x00020000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST2_LS_SHIFT                                                         18
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST2_LS_MASK                                                          0x00040000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST3_LS_SHIFT                                                         19
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST3_LS_MASK                                                          0x00080000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST4_LS_SHIFT                                                         20
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST4_LS_MASK                                                          0x00100000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST5_LS_SHIFT                                                         21
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST5_LS_MASK                                                          0x00200000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST6_LS_SHIFT                                                         22
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST6_LS_MASK                                                          0x00400000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST7_LS_SHIFT                                                         23
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG2_INST7_LS_MASK                                                          0x00800000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST0_LS_SHIFT                                                         24
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST0_LS_MASK                                                          0x01000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST1_LS_SHIFT                                                         25
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST1_LS_MASK                                                          0x02000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST2_LS_SHIFT                                                         26
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST2_LS_MASK                                                          0x04000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST3_LS_SHIFT                                                         27
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST3_LS_MASK                                                          0x08000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST4_LS_SHIFT                                                         28
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST4_LS_MASK                                                          0x10000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST5_LS_SHIFT                                                         29
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST5_LS_MASK                                                          0x20000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST6_LS_SHIFT                                                         30
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST6_LS_MASK                                                          0x40000000
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST7_LS_SHIFT                                                         31
#define UHA_CFG_LP_HW_DMEM_LS_HW_DMEM_WG3_INST7_LS_MASK                                                          0x80000000
#define UHA_CFG_LP_HW_TMEM_SD                                       0x1534
#define UHA_CFG_LP_HW_TMEM_SD_HW_TMEM_SD_SHIFT                                                                   0
#define UHA_CFG_LP_HW_TMEM_SD_HW_TMEM_SD_MASK                                                                    0x00000001
#define UHA_CFG_LP_HW_TMEM_DS                                       0x1538
#define UHA_CFG_LP_HW_TMEM_DS_HW_TMEM_DS_SHIFT                                                                   0
#define UHA_CFG_LP_HW_TMEM_DS_HW_TMEM_DS_MASK                                                                    0x00000001
#define UHA_CFG_LP_HW_TMEM_LS                                       0x153c
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST0_LS_SHIFT                                                        0
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST0_LS_MASK                                                         0x00000001
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST1_LS_SHIFT                                                        1
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST1_LS_MASK                                                         0x00000002
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST2_LS_SHIFT                                                        2
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST2_LS_MASK                                                         0x00000004
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST3_LS_SHIFT                                                        3
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST3_LS_MASK                                                         0x00000008
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST4_LS_SHIFT                                                        4
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST4_LS_MASK                                                         0x00000010
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST5_LS_SHIFT                                                        5
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST5_LS_MASK                                                         0x00000020
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST6_LS_SHIFT                                                        6
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST6_LS_MASK                                                         0x00000040
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST7_LS_SHIFT                                                        7
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP0_INST7_LS_MASK                                                         0x00000080
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST0_LS_SHIFT                                                        8
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST0_LS_MASK                                                         0x00000100
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST1_LS_SHIFT                                                        9
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST1_LS_MASK                                                         0x00000200
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST2_LS_SHIFT                                                        10
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST2_LS_MASK                                                         0x00000400
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST3_LS_SHIFT                                                        11
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST3_LS_MASK                                                         0x00000800
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST4_LS_SHIFT                                                        12
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST4_LS_MASK                                                         0x00001000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST5_LS_SHIFT                                                        13
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST5_LS_MASK                                                         0x00002000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST6_LS_SHIFT                                                        14
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST6_LS_MASK                                                         0x00004000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST7_LS_SHIFT                                                        15
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP1_INST7_LS_MASK                                                         0x00008000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST0_LS_SHIFT                                                        16
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST0_LS_MASK                                                         0x00010000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST1_LS_SHIFT                                                        17
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST1_LS_MASK                                                         0x00020000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST2_LS_SHIFT                                                        18
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST2_LS_MASK                                                         0x00040000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST3_LS_SHIFT                                                        19
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST3_LS_MASK                                                         0x00080000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST4_LS_SHIFT                                                        20
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST4_LS_MASK                                                         0x00100000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST5_LS_SHIFT                                                        21
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST5_LS_MASK                                                         0x00200000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST6_LS_SHIFT                                                        22
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST6_LS_MASK                                                         0x00400000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST7_LS_SHIFT                                                        23
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP2_INST7_LS_MASK                                                         0x00800000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST0_LS_SHIFT                                                        24
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST0_LS_MASK                                                         0x01000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST1_LS_SHIFT                                                        25
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST1_LS_MASK                                                         0x02000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST2_LS_SHIFT                                                        26
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST2_LS_MASK                                                         0x04000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST3_LS_SHIFT                                                        27
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST3_LS_MASK                                                         0x08000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST4_LS_SHIFT                                                        28
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST4_LS_MASK                                                         0x10000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST5_LS_SHIFT                                                        29
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST5_LS_MASK                                                         0x20000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST6_LS_SHIFT                                                        30
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST6_LS_MASK                                                         0x40000000
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST7_LS_SHIFT                                                        31
#define UHA_CFG_LP_HW_TMEM_LS_HW_TMEM_GRP3_INST7_LS_MASK                                                         0x80000000
#define UHA_CFG_LP_ACTIVE                                           0x1540
#define UHA_CFG_LP_ACTIVE_LP_ACTIVE_SHIFT                                                                        0
#define UHA_CFG_LP_ACTIVE_LP_ACTIVE_MASK                                                                         0x00000001
#define UHA_CFG_LP_ACTIVE_LP_DYNCTRL_ACTIVE_SHIFT                                                                4
#define UHA_CFG_LP_ACTIVE_LP_DYNCTRL_ACTIVE_MASK                                                                 0x00000010
#define UHA_CFG_LP_ACTIVE_LP_MTU_ACTIVE_SHIFT                                                                    8
#define UHA_CFG_LP_ACTIVE_LP_MTU_ACTIVE_MASK                                                                     0x00000100
#define UHA_CFG_LP_ACTIVE_LP_MEMCTRL_ACTIVE_SHIFT                                                                12
#define UHA_CFG_LP_ACTIVE_LP_MEMCTRL_ACTIVE_MASK                                                                 0x00001000
#define UHA_CFG_LP_CKG_STATE                                        0x1544
#define UHA_CFG_LP_CKG_STATE_LP2CFG_DYNCTRL_CKG_STATE_SHIFT                                                      0
#define UHA_CFG_LP_CKG_STATE_LP2CFG_DYNCTRL_CKG_STATE_MASK                                                       0x00000001
#define UHA_CFG_LP_CKG_STATE_LP2CFG_MTU_CKG_STATE_SHIFT                                                          1
#define UHA_CFG_LP_CKG_STATE_LP2CFG_MTU_CKG_STATE_MASK                                                           0x00000002
#define UHA_CFG_LP_CKG_STATE_LP2CFG_MEMCTRL_CKG_STATE_SHIFT                                                      2
#define UHA_CFG_LP_CKG_STATE_LP2CFG_MEMCTRL_CKG_STATE_MASK                                                       0x00000004
#define UHA_CFG_PCQ_BUSY_ENTRY0                                     0x1600
#define UHA_CFG_PCQ_BUSY_ENTRY1                                     0x1604
#define UHA_CFG_PCQ_ENTRY_ENTRY_ID                                  0x1608
#define UHA_CFG_PCQ_ENTRY_ENTRY_ID_PCQ_ENTRY_ID_SHIFT                                                            0
#define UHA_CFG_PCQ_ENTRY_ENTRY_ID_PCQ_ENTRY_ID_MASK                                                             0x0000003f
#define UHA_CFG_PCQ_FSM_STATE                                       0x160c
#define UHA_CFG_PCQ_FSM_STATE_PCQ_MAIN_FSM_STATE_SHIFT                                                           0
#define UHA_CFG_PCQ_FSM_STATE_PCQ_MAIN_FSM_STATE_MASK                                                            0x0000000f
#define UHA_CFG_PCQ_FSM_STATE_PCQ_MREQ_FSM_STATE_SHIFT                                                           4
#define UHA_CFG_PCQ_FSM_STATE_PCQ_MREQ_FSM_STATE_MASK                                                            0x000000f0
#define UHA_CFG_PCQ_FSM_STATE_PCQ_ECC_FSM_STATE_SHIFT                                                            8
#define UHA_CFG_PCQ_FSM_STATE_PCQ_ECC_FSM_STATE_MASK                                                             0x00000700
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_EDFS_FSM_STATE_SHIFT                                                   12
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_EDFS_FSM_STATE_MASK                                                    0x00007000
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_DRAMC_FSM_STATE_SHIFT                                                  16
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_DRAMC_FSM_STATE_MASK                                                   0x00030000
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_EDFM_FSM_STATE_SHIFT                                                   20
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DB_SEND_EDFM_FSM_STATE_MASK                                                    0x00300000
#define UHA_CFG_PCQ_FSM_STATE_TX_RESP_FSM_STATE_SHIFT                                                            24
#define UHA_CFG_PCQ_FSM_STATE_TX_RESP_FSM_STATE_MASK                                                             0x03000000
#define UHA_CFG_PCQ_FSM_STATE_PCQ_RXRESP_RECV_SHIFT                                                              28
#define UHA_CFG_PCQ_FSM_STATE_PCQ_RXRESP_RECV_MASK                                                               0x10000000
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DATA_SEND_SHIFT                                                                29
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DATA_SEND_MASK                                                                 0x20000000
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DATA_ALLOC_SHIFT                                                               30
#define UHA_CFG_PCQ_FSM_STATE_PCQ_DATA_ALLOC_MASK                                                                0x40000000
#define UHA_CFG_PCQ_STATE0                                          0x1610
#define UHA_CFG_PCQ_STATE0_DRAMC_SWAP_DONE_SHIFT                                                                 0
#define UHA_CFG_PCQ_STATE0_DRAMC_SWAP_DONE_MASK                                                                  0x00000001
#define UHA_CFG_PCQ_STATE0_DB_MERGE_DONE_SHIFT                                                                   1
#define UHA_CFG_PCQ_STATE0_DB_MERGE_DONE_MASK                                                                    0x00000002
#define UHA_CFG_PCQ_STATE0_DRAMC_ALLOC_DONE_SHIFT                                                                2
#define UHA_CFG_PCQ_STATE0_DRAMC_ALLOC_DONE_MASK                                                                 0x00000004
#define UHA_CFG_PCQ_STATE0_DRAMC_SEND_EDFS_SHIFT                                                                 3
#define UHA_CFG_PCQ_STATE0_DRAMC_SEND_EDFS_MASK                                                                  0x00000008
#define UHA_CFG_PCQ_STATE0_DRAMC_WRDB_DONE_SHIFT                                                                 4
#define UHA_CFG_PCQ_STATE0_DRAMC_WRDB_DONE_MASK                                                                  0x00000010
#define UHA_CFG_PCQ_STATE0_MAIN_EARLY_COMPACK_RECV_SHIFT                                                         5
#define UHA_CFG_PCQ_STATE0_MAIN_EARLY_COMPACK_RECV_MASK                                                          0x00000020
#define UHA_CFG_PCQ_STATE0_MAIN_COMPACK_RECV_SHIFT                                                               6
#define UHA_CFG_PCQ_STATE0_MAIN_COMPACK_RECV_MASK                                                                0x00000040
#define UHA_CFG_PCQ_STATE0_MAIN_COMPACK_RECV_ALL_SHIFT                                                           7
#define UHA_CFG_PCQ_STATE0_MAIN_COMPACK_RECV_ALL_MASK                                                            0x00000080
#define UHA_CFG_PCQ_STATE0_MAIN_READRECEIPT_RECV_SHIFT                                                           8
#define UHA_CFG_PCQ_STATE0_MAIN_READRECEIPT_RECV_MASK                                                            0x00000100
#define UHA_CFG_PCQ_STATE0_SLV_WRDATA_RECV_SHIFT                                                                 9
#define UHA_CFG_PCQ_STATE0_SLV_WRDATA_RECV_MASK                                                                  0x00000200
#define UHA_CFG_PCQ_STATE0_MREQ_MST_DATA_RECV_SHIFT                                                              10
#define UHA_CFG_PCQ_STATE0_MREQ_MST_DATA_RECV_MASK                                                               0x00000400
#define UHA_CFG_PCQ_STATE0_MREQ_RESP_RECV_SHIFT                                                                  11
#define UHA_CFG_PCQ_STATE0_MREQ_RESP_RECV_MASK                                                                   0x00000800
#define UHA_CFG_PCQ_STATE0_MREQ_COMP_RECV_SHIFT                                                                  12
#define UHA_CFG_PCQ_STATE0_MREQ_COMP_RECV_MASK                                                                   0x00001000
#define UHA_CFG_PCQ_STATE0_TP_REQ_OPCODE_SHIFT                                                                   13
#define UHA_CFG_PCQ_STATE0_TP_REQ_OPCODE_MASK                                                                    0x001fe000
#define UHA_CFG_PCQ_STATE0_TP_REQ_HIT_SHIFT                                                                      21
#define UHA_CFG_PCQ_STATE0_TP_REQ_HIT_MASK                                                                       0x00600000
#define UHA_CFG_PCQ_STATE0_TP_REQ_DOUBLE_LINE_FLAG_SHIFT                                                         23
#define UHA_CFG_PCQ_STATE0_TP_REQ_DOUBLE_LINE_FLAG_MASK                                                          0x00800000
#define UHA_CFG_PCQ_STATE0_TP_REQ_DO_DWT_OR_DMT_SHIFT                                                            28
#define UHA_CFG_PCQ_STATE0_TP_REQ_DO_DWT_OR_DMT_MASK                                                             0x10000000
#define UHA_CFG_PCQ_STATE0_TP_REQ_EXPCOMP_ACK_SHIFT                                                              29
#define UHA_CFG_PCQ_STATE0_TP_REQ_EXPCOMP_ACK_MASK                                                               0x20000000
#define UHA_CFG_PCQ_STATE0_TP_REQ_ORDER_SHIFT                                                                    30
#define UHA_CFG_PCQ_STATE0_TP_REQ_ORDER_MASK                                                                     0xc0000000
#define UHA_CFG_PCQ_STATE1                                          0x1614
#define UHA_CFG_PCQ_STATE1_TP_REQ_EVICT_VALID_SHIFT                                                              0
#define UHA_CFG_PCQ_STATE1_TP_REQ_EVICT_VALID_MASK                                                               0x00000003
#define UHA_CFG_PCQ_STATE1_TP_REQ_SECURE_HIT_SHIFT                                                               2
#define UHA_CFG_PCQ_STATE1_TP_REQ_SECURE_HIT_MASK                                                                0x00000004
#define UHA_CFG_PCQ_STATE1_RDDB_DRAMC_VLD_NOT_RDY_SHIFT                                                          3
#define UHA_CFG_PCQ_STATE1_RDDB_DRAMC_VLD_NOT_RDY_MASK                                                           0x00000008
#define UHA_CFG_PCQ_STATE1_RDDB_EDFM_VLD_NOT_RDY_SHIFT                                                           4
#define UHA_CFG_PCQ_STATE1_RDDB_EDFM_VLD_NOT_RDY_MASK                                                            0x00000010
#define UHA_CFG_PCQ_STATE1_RDDB_EDFS_VLD_NOT_RDY_SHIFT                                                           5
#define UHA_CFG_PCQ_STATE1_RDDB_EDFS_VLD_NOT_RDY_MASK                                                            0x00000020
#define UHA_CFG_PCQ_STATE1_SLV_RXRSP_VLD_NOT_RDY_SHIFT                                                           6
#define UHA_CFG_PCQ_STATE1_SLV_RXRSP_VLD_NOT_RDY_MASK                                                            0x00000040
#define UHA_CFG_PCQ_STATE1_MST_RXRSP_VLD_NOT_RDY_SHIFT                                                           7
#define UHA_CFG_PCQ_STATE1_MST_RXRSP_VLD_NOT_RDY_MASK                                                            0x00000080
#define UHA_CFG_PCQ_STATE1_ERFS_REQ_VLD_NOT_RDY_SHIFT                                                            8
#define UHA_CFG_PCQ_STATE1_ERFS_REQ_VLD_NOT_RDY_MASK                                                             0x00000100
#define UHA_CFG_PCQ_STATE1_ECFM_REQ_VLD_NOT_RDY_SHIFT                                                            9
#define UHA_CFG_PCQ_STATE1_ECFM_REQ_VLD_NOT_RDY_MASK                                                             0x00000200
#define UHA_CFG_PCQ_STATE1_TP_REQ_VLD_NOT_RDY_SHIFT                                                              10
#define UHA_CFG_PCQ_STATE1_TP_REQ_VLD_NOT_RDY_MASK                                                               0x00000400
#define UHA_CFG_PCQ_STATE1_TP_REQ_READ_POLICY_SHIFT                                                              11
#define UHA_CFG_PCQ_STATE1_TP_REQ_READ_POLICY_MASK                                                               0x00007800
#define UHA_CFG_PCQ_STATE1_TP_REQ_WRITE_POLICY_SHIFT                                                             15
#define UHA_CFG_PCQ_STATE1_TP_REQ_WRITE_POLICY_MASK                                                              0x00078000
#define UHA_CFG_PARTID0_BYPASS_CNT_NUM                              0x1618
#define UHA_CFG_PARTID0_BYPASS_CNT_NUM_PARTID0_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID0_BYPASS_CNT_NUM_PARTID0_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID1_BYPASS_CNT_NUM                              0x161c
#define UHA_CFG_PARTID1_BYPASS_CNT_NUM_PARTID1_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID1_BYPASS_CNT_NUM_PARTID1_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID2_BYPASS_CNT_NUM                              0x1620
#define UHA_CFG_PARTID2_BYPASS_CNT_NUM_PARTID2_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID2_BYPASS_CNT_NUM_PARTID2_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID3_BYPASS_CNT_NUM                              0x1624
#define UHA_CFG_PARTID3_BYPASS_CNT_NUM_PARTID3_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID3_BYPASS_CNT_NUM_PARTID3_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID4_BYPASS_CNT_NUM                              0x1628
#define UHA_CFG_PARTID4_BYPASS_CNT_NUM_PARTID4_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID4_BYPASS_CNT_NUM_PARTID4_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID5_BYPASS_CNT_NUM                              0x162c
#define UHA_CFG_PARTID5_BYPASS_CNT_NUM_PARTID5_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID5_BYPASS_CNT_NUM_PARTID5_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID6_BYPASS_CNT_NUM                              0x1630
#define UHA_CFG_PARTID6_BYPASS_CNT_NUM_PARTID6_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID6_BYPASS_CNT_NUM_PARTID6_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID7_BYPASS_CNT_NUM                              0x1634
#define UHA_CFG_PARTID7_BYPASS_CNT_NUM_PARTID7_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID7_BYPASS_CNT_NUM_PARTID7_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID8_BYPASS_CNT_NUM                              0x1638
#define UHA_CFG_PARTID8_BYPASS_CNT_NUM_PARTID8_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID8_BYPASS_CNT_NUM_PARTID8_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID9_BYPASS_CNT_NUM                              0x163c
#define UHA_CFG_PARTID9_BYPASS_CNT_NUM_PARTID9_BYPASS_CNT_NUM_SHIFT                                              0
#define UHA_CFG_PARTID9_BYPASS_CNT_NUM_PARTID9_BYPASS_CNT_NUM_MASK                                               0x0000007f
#define UHA_CFG_PARTID10_BYPASS_CNT_NUM                             0x1640
#define UHA_CFG_PARTID10_BYPASS_CNT_NUM_PARTID10_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID10_BYPASS_CNT_NUM_PARTID10_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID11_BYPASS_CNT_NUM                             0x1644
#define UHA_CFG_PARTID11_BYPASS_CNT_NUM_PARTID11_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID11_BYPASS_CNT_NUM_PARTID11_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID12_BYPASS_CNT_NUM                             0x1648
#define UHA_CFG_PARTID12_BYPASS_CNT_NUM_PARTID12_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID12_BYPASS_CNT_NUM_PARTID12_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID13_BYPASS_CNT_NUM                             0x164c
#define UHA_CFG_PARTID13_BYPASS_CNT_NUM_PARTID13_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID13_BYPASS_CNT_NUM_PARTID13_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID14_BYPASS_CNT_NUM                             0x1650
#define UHA_CFG_PARTID14_BYPASS_CNT_NUM_PARTID14_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID14_BYPASS_CNT_NUM_PARTID14_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID15_BYPASS_CNT_NUM                             0x1654
#define UHA_CFG_PARTID15_BYPASS_CNT_NUM_PARTID15_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID15_BYPASS_CNT_NUM_PARTID15_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID16_BYPASS_CNT_NUM                             0x1658
#define UHA_CFG_PARTID16_BYPASS_CNT_NUM_PARTID16_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID16_BYPASS_CNT_NUM_PARTID16_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID17_BYPASS_CNT_NUM                             0x165c
#define UHA_CFG_PARTID17_BYPASS_CNT_NUM_PARTID17_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID17_BYPASS_CNT_NUM_PARTID17_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID18_BYPASS_CNT_NUM                             0x1660
#define UHA_CFG_PARTID18_BYPASS_CNT_NUM_PARTID18_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID18_BYPASS_CNT_NUM_PARTID18_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID19_BYPASS_CNT_NUM                             0x1664
#define UHA_CFG_PARTID19_BYPASS_CNT_NUM_PARTID19_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID19_BYPASS_CNT_NUM_PARTID19_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID20_BYPASS_CNT_NUM                             0x1668
#define UHA_CFG_PARTID20_BYPASS_CNT_NUM_PARTID20_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID20_BYPASS_CNT_NUM_PARTID20_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID21_BYPASS_CNT_NUM                             0x166c
#define UHA_CFG_PARTID21_BYPASS_CNT_NUM_PARTID21_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID21_BYPASS_CNT_NUM_PARTID21_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID22_BYPASS_CNT_NUM                             0x1670
#define UHA_CFG_PARTID22_BYPASS_CNT_NUM_PARTID22_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID22_BYPASS_CNT_NUM_PARTID22_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID23_BYPASS_CNT_NUM                             0x1674
#define UHA_CFG_PARTID23_BYPASS_CNT_NUM_PARTID23_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID23_BYPASS_CNT_NUM_PARTID23_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID24_BYPASS_CNT_NUM                             0x1678
#define UHA_CFG_PARTID24_BYPASS_CNT_NUM_PARTID24_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID24_BYPASS_CNT_NUM_PARTID24_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID25_BYPASS_CNT_NUM                             0x167c
#define UHA_CFG_PARTID25_BYPASS_CNT_NUM_PARTID25_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID25_BYPASS_CNT_NUM_PARTID25_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID26_BYPASS_CNT_NUM                             0x1680
#define UHA_CFG_PARTID26_BYPASS_CNT_NUM_PARTID26_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID26_BYPASS_CNT_NUM_PARTID26_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID27_BYPASS_CNT_NUM                             0x1684
#define UHA_CFG_PARTID27_BYPASS_CNT_NUM_PARTID27_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID27_BYPASS_CNT_NUM_PARTID27_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID28_BYPASS_CNT_NUM                             0x1688
#define UHA_CFG_PARTID28_BYPASS_CNT_NUM_PARTID28_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID28_BYPASS_CNT_NUM_PARTID28_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID29_BYPASS_CNT_NUM                             0x168c
#define UHA_CFG_PARTID29_BYPASS_CNT_NUM_PARTID29_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID29_BYPASS_CNT_NUM_PARTID29_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID30_BYPASS_CNT_NUM                             0x1690
#define UHA_CFG_PARTID30_BYPASS_CNT_NUM_PARTID30_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID30_BYPASS_CNT_NUM_PARTID30_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PARTID31_BYPASS_CNT_NUM                             0x1694
#define UHA_CFG_PARTID31_BYPASS_CNT_NUM_PARTID31_BYPASS_CNT_NUM_SHIFT                                            0
#define UHA_CFG_PARTID31_BYPASS_CNT_NUM_PARTID31_BYPASS_CNT_NUM_MASK                                             0x0000007f
#define UHA_CFG_PCQ_CKG_STATE                                       0x1698
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_ECC_BUSY_CG_CKG_SHIFT                                                0
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_ECC_BUSY_CG_CKG_MASK                                                 0x00000001
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_TOP_BUSY_CG_CKG_SHIFT                                                1
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_TOP_BUSY_CG_CKG_MASK                                                 0x00000002
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_TOP_PIPE_CG_CKG_SHIFT                                                2
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_PCQ_TOP_PIPE_CG_CKG_MASK                                                 0x00000004
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_TXRX_SRCIDBUF_CKG_SHIFT                                                  3
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_TXRX_SRCIDBUF_CKG_MASK                                                   0x00000008
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_TXRX_RTYBUF_CKG_SHIFT                                                    4
#define UHA_CFG_PCQ_CKG_STATE_PCQ2CFG_U_TXRX_RTYBUF_CKG_MASK                                                     0x00000010
#define UHA_CFG_PCQ_RB_BUF_CKG_STATE0                               0x169c
#define UHA_CFG_PCQ_RB_BUF_CKG_STATE1                               0x16a0
#define UHA_CFG_PCQ_RB_PIPE_BUF_CKG_STATE0                          0x16a4
#define UHA_CFG_PCQ_RB_PIPE_BUF_CKG_STATE1                          0x16a8
#define UHA_CFG_PCQ_RB_ACTIVE_BUF_CKG_STATE0                        0x16ac
#define UHA_CFG_PCQ_RB_ACTIVE_BUF_CKG_STATE1                        0x16b0
#define UHA_CFG_TOP_CKG_STATE                                       0x16b4
#define UHA_CFG_TOP_CKG_STATE_TOP2CFG_U_TOP_CKG_SHIFT                                                            0
#define UHA_CFG_TOP_CKG_STATE_TOP2CFG_U_TOP_CKG_MASK                                                             0x00000001
#define UHA_CFG_TOP_CKG_STATE_TOP2CFG_U_CLK_UHA_DATA_GATE_SHIFT                                                  1
#define UHA_CFG_TOP_CKG_STATE_TOP2CFG_U_CLK_UHA_DATA_GATE_MASK                                                   0x00000002
#define UHA_CFG_PMU_CKG_STATE                                       0x16b8
#define UHA_CFG_UHA_IDLE_STATE                                      0x16bc
#define UHA_CFG_UHA_IDLE_STATE_UHA_IDLE_STATE_SHIFT                                                              0
#define UHA_CFG_UHA_IDLE_STATE_UHA_IDLE_STATE_MASK                                                               0x00000001
#define UHA_CFG_UHA_IDLE_STATE_UHA_ICQ_IDLE_STATE_SHIFT                                                          1
#define UHA_CFG_UHA_IDLE_STATE_UHA_ICQ_IDLE_STATE_MASK                                                           0x00000002
#define UHA_CFG_UHA_IDLE_STATE_UHA_EDFS_IDLE_STATE_SHIFT                                                         2
#define UHA_CFG_UHA_IDLE_STATE_UHA_EDFS_IDLE_STATE_MASK                                                          0x00000004
#define UHA_CFG_UHA_IDLE_STATE_UHA_EDFM_IDLE_STATE_SHIFT                                                         3
#define UHA_CFG_UHA_IDLE_STATE_UHA_EDFM_IDLE_STATE_MASK                                                          0x00000008
#define UHA_CFG_UHA_IDLE_STATE_UHA_ECFM_IDLE_STATE_SHIFT                                                         4
#define UHA_CFG_UHA_IDLE_STATE_UHA_ECFM_IDLE_STATE_MASK                                                          0x00000010
#define UHA_CFG_UHA_IDLE_STATE_UHA_ERFS_IDLE_STATE_SHIFT                                                         5
#define UHA_CFG_UHA_IDLE_STATE_UHA_ERFS_IDLE_STATE_MASK                                                          0x00000020
#define UHA_CFG_UHA_IDLE_STATE_UHA_TP_IDLE_STATE_SHIFT                                                           6
#define UHA_CFG_UHA_IDLE_STATE_UHA_TP_IDLE_STATE_MASK                                                            0x00000040
#define UHA_CFG_UHA_IDLE_STATE_UHA_DRAMC_IDLE_STATE_SHIFT                                                        7
#define UHA_CFG_UHA_IDLE_STATE_UHA_DRAMC_IDLE_STATE_MASK                                                         0x00000080
#define UHA_CFG_UHA_IDLE_STATE_UHA_PCQ_IDLE_STATE_SHIFT                                                          8
#define UHA_CFG_UHA_IDLE_STATE_UHA_PCQ_IDLE_STATE_MASK                                                           0x00000100
#define UHA_CFG_UHA_IDLE_STATE_UHA_DB_IDLE_STATE_SHIFT                                                           9
#define UHA_CFG_UHA_IDLE_STATE_UHA_DB_IDLE_STATE_MASK                                                            0x00000200
#define UHA_CFG_UHA_IDLE_STATE_UHA_CMO_IDLE_STATE_SHIFT                                                          10
#define UHA_CFG_UHA_IDLE_STATE_UHA_CMO_IDLE_STATE_MASK                                                           0x00000400
#define UHA_CFG_UHA_IDLE_STATE_UHA_PMU_IDLE_STATE_SHIFT                                                          11
#define UHA_CFG_UHA_IDLE_STATE_UHA_PMU_IDLE_STATE_MASK                                                           0x00000800
#define UHA_CFG_UHA_IDLE_STATE_UHA_LP_IDLE_STATE_SHIFT                                                           12
#define UHA_CFG_UHA_IDLE_STATE_UHA_LP_IDLE_STATE_MASK                                                            0x00001000
#define UHA_CFG_UHA_IDLE_STATE_IDLE_STATE_SHIFT                                                                  13
#define UHA_CFG_UHA_IDLE_STATE_IDLE_STATE_MASK                                                                   0x00002000
#define UHA_CFG_UHA_IDLE_STATE_UHA_SLV_IDLE_STATE_SHIFT                                                          14
#define UHA_CFG_UHA_IDLE_STATE_UHA_SLV_IDLE_STATE_MASK                                                           0x00004000
#define UHA_CFG_UHA_IDLE_STATE_UHA_MST_IDLE_STATE_SHIFT                                                          15
#define UHA_CFG_UHA_IDLE_STATE_UHA_MST_IDLE_STATE_MASK                                                           0x00008000
#define UHA_CFG_CFG_CKG_STATE                                       0x16c0
#define UHA_CFG_CFG_CKG_STATE_CFG_U_UHA_OTHER_CKG_STATE_SHIFT                                                    0
#define UHA_CFG_CFG_CKG_STATE_CFG_U_UHA_OTHER_CKG_STATE_MASK                                                     0x00000001
#define UHA_CFG_CFG_CKG_STATE_CFG_U_CFG_OTHER_CKG_STATE_SHIFT                                                    1
#define UHA_CFG_CFG_CKG_STATE_CFG_U_CFG_OTHER_CKG_STATE_MASK                                                     0x00000002
#define UHA_CFG_CFG_CKG_STATE_DBG_U_CKG_STATE_SHIFT                                                              2
#define UHA_CFG_CFG_CKG_STATE_DBG_U_CKG_STATE_MASK                                                               0x00000004
#define UHA_CFG_DBG_FSM_STATE                                       0x16c4
#define UHA_CFG_DBG_FSM_STATE_DBG_FSM_STATE_SHIFT                                                                0
#define UHA_CFG_DBG_FSM_STATE_DBG_FSM_STATE_MASK                                                                 0x00000003
#define UHA_CFG_UHA_ABNRMAL_INFO_CLR                                0x1700
#define UHA_CFG_UHA_ABNRMAL_INFO_CLR_UHA_ABNRML_INFO_CLR_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_TYPE                                0x1704
#define UHA_CFG_UHA_ABNRMAL_REQ_TYPE_UHA_ABNRML_REQ_TYPE_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_TYPE_UHA_ABNRML_REQ_TYPE_MASK                                                    0x0000001f
#define UHA_CFG_UHA_ABNRMAL_REQ_STATE                               0x1708
#define UHA_CFG_UHA_ABNRMAL_REQ_STATE_UHA_ABNRML_REQ_STATE_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_REQ_STATE_UHA_ABNRML_REQ_STATE_MASK                                                  0x0000000f
#define UHA_CFG_UHA_ABNRMAL_REQ_MEMATTR                             0x170c
#define UHA_CFG_UHA_ABNRMAL_REQ_MEMATTR_UHA_ABNRML_REQ_MEMATTR_SHIFT                                             0
#define UHA_CFG_UHA_ABNRMAL_REQ_MEMATTR_UHA_ABNRML_REQ_MEMATTR_MASK                                              0x0000000f
#define UHA_CFG_UHA_ABNRMAL_REQ_NS                                  0x1710
#define UHA_CFG_UHA_ABNRMAL_REQ_NS_UHA_ABNRML_REQ_NS_SHIFT                                                       0
#define UHA_CFG_UHA_ABNRMAL_REQ_NS_UHA_ABNRML_REQ_NS_MASK                                                        0x00000001
#define UHA_CFG_UHA_ABNRMAL_REQ_ADDR_L                              0x1714
#define UHA_CFG_UHA_ABNRMAL_REQ_ADDR_H                              0x1718
#define UHA_CFG_UHA_ABNRMAL_REQ_OPCODE                              0x171c
#define UHA_CFG_UHA_ABNRMAL_REQ_OPCODE_UHA_ABNRML_REQ_OPCODE_SHIFT                                               0
#define UHA_CFG_UHA_ABNRMAL_REQ_OPCODE_UHA_ABNRML_REQ_OPCODE_MASK                                                0x000000ff
#define UHA_CFG_UHA_ABNRMAL_REQ_TSIZE                               0x1720
#define UHA_CFG_UHA_ABNRMAL_REQ_TSIZE_UHA_ABNRML_REQ_TSIZE_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_REQ_TSIZE_UHA_ABNRML_REQ_TSIZE_MASK                                                  0x000001ff
#define UHA_CFG_UHA_ABNRMAL_REQ_SRCID                               0x1724
#define UHA_CFG_UHA_ABNRMAL_REQ_SRCID_UHA_ABNRML_REQ_SRCID_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_REQ_SRCID_UHA_ABNRML_REQ_SRCID_MASK                                                  0x0000ffff
#define UHA_CFG_UHA_ABNRMAL_REQ_TGTID                               0x1728
#define UHA_CFG_UHA_ABNRMAL_REQ_TGTID_UHA_ABNRML_REQ_TGTID_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_REQ_TGTID_UHA_ABNRML_REQ_TGTID_MASK                                                  0x0000ffff
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC0                              0x172c
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC1                              0x1730
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC2                              0x1734
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC3                              0x1738
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC4                              0x173c
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC5                              0x1740
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC6                              0x1744
#define UHA_CFG_UHA_ABNRMAL_REQ_RSVDC7                              0x1748
#define UHA_CFG_UHA_ABNRMAL_REQ_EXCL                                0x174c
#define UHA_CFG_UHA_ABNRMAL_REQ_EXCL_UHA_ABNRML_REQ_EXCL_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_EXCL_UHA_ABNRML_REQ_EXCL_MASK                                                    0x00000001
#define UHA_CFG_UHA_ABNRMAL_WAY                                     0x1750
#define UHA_CFG_UHA_ABNRMAL_REQ_QOS                                 0x1754
#define UHA_CFG_UHA_ABNRMAL_REQ_QOS_UHA_ABNRML_REQ_QOS_SHIFT                                                     0
#define UHA_CFG_UHA_ABNRMAL_REQ_QOS_UHA_ABNRML_REQ_QOS_MASK                                                      0x0000000f
#define UHA_CFG_UHA_ABNRMAL_REQ_LPID                                0x1758
#define UHA_CFG_UHA_ABNRMAL_REQ_LPID_UHA_ABNRML_REQ_LPID_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_LPID_UHA_ABNRML_REQ_LPID_MASK                                                    0x000000ff
#define UHA_CFG_UHA_ABNRMAL_REQ_DODWT_OR_SNPATTR                    0x175c
#define UHA_CFG_UHA_ABNRMAL_REQ_DODWT_OR_SNPATTR_UHA_ABNRML_REQ_DODWT_OR_SNPATTR_SHIFT                           0
#define UHA_CFG_UHA_ABNRMAL_REQ_DODWT_OR_SNPATTR_UHA_ABNRML_REQ_DODWT_OR_SNPATTR_MASK                            0x00000001
#define UHA_CFG_UHA_ABNRMAL_REQ_BURST                               0x1760
#define UHA_CFG_UHA_ABNRMAL_REQ_BURST_UHA_ABNRML_REQ_BURST_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_REQ_BURST_UHA_ABNRML_REQ_BURST_MASK                                                  0x00000001
#define UHA_CFG_UHA_ABNRMAL_REQ_PBHA                                0x1764
#define UHA_CFG_UHA_ABNRMAL_REQ_PBHA_UHA_ABNRML_REQ_PBHA_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_PBHA_UHA_ABNRML_REQ_PBHA_MASK                                                    0x000000ff
#define UHA_CFG_UHA_ABNRMAL_REQ_MPAM                                0x1768
#define UHA_CFG_UHA_ABNRMAL_REQ_MPAM_UHA_ABNRML_REQ_MPAM_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_REQ_MPAM_UHA_ABNRML_REQ_MPAM_MASK                                                    0x000007ff
#define UHA_CFG_UHA_ABNRMAL_SET_INDEX                               0x176c
#define UHA_CFG_UHA_ABNRMAL_SET_INDEX_UHA_ABNRML_SET_INDEX_SHIFT                                                 0
#define UHA_CFG_UHA_ABNRMAL_SET_INDEX_UHA_ABNRML_SET_INDEX_MASK                                                  0x00001fff
#define UHA_CFG_UHA_ABNRMAL_MEM_ADDR                                0x1770
#define UHA_CFG_UHA_ABNRMAL_MEM_ADDR_UHA_ABNRML_MEM_ADDR_SHIFT                                                   0
#define UHA_CFG_UHA_ABNRMAL_MEM_ADDR_UHA_ABNRML_MEM_ADDR_MASK                                                    0x0000003f
#define UHA_CFG_UHA_ABNRMAL_RESPERR                                 0x1774
#define UHA_CFG_UHA_ABNRMAL_RESPERR_UHA_ABNRML_RESPERR_SHIFT                                                     0
#define UHA_CFG_UHA_ABNRMAL_RESPERR_UHA_ABNRML_RESPERR_MASK                                                      0x00000003
#define UHA_CFG_LP_ERR_STATUS                                       0x1800
#define UHA_CFG_LP_ERR_STATUS_LP_ERR_SHIFT                                                                       0
#define UHA_CFG_LP_ERR_STATUS_LP_ERR_MASK                                                                        0x0000007f
#define UHA_CFG_LP_ERR_CLR                                          0x1804
#define UHA_CFG_LP_ERR_CLR_LP_ERR_CLR_SHIFT                                                                      0
#define UHA_CFG_ICQ_RCV_ADDR0                                       0x1808
#define UHA_CFG_ICQ_RCV_ADDR1                                       0x180c
#define UHA_CFG_ICQ_RCV_ADDR_CLR                                    0x1810
#define UHA_CFG_ICQ_RCV_ADDR_CLR_ICQ_RCV_ADDR_CLR_SHIFT                                                          0
#define UHA_CFG_ICQ_RCV_STATE                                       0x1814
#define UHA_CFG_ICQ_RCV_STATE_ICQ_IRQ_ERR_INFO_SHIFT                                                             0
#define UHA_CFG_ICQ_RCV_STATE_ICQ_IRQ_ERR_INFO_MASK                                                              0x00000003
#define UHA_CFG_ICQ_RCV_STATUS                                      0x1818
#define UHA_CFG_ICQ_RCV_STATUS_ICQ_RCV_ERR_STATUS_SHIFT                                                          0
#define UHA_CFG_ICQ_RCV_STATUS_ICQ_RCV_ERR_STATUS_MASK                                                           0x0000000f
#define UHA_CFG_ICQ_RCV_MEMATTR                                     0x181c
#define UHA_CFG_ICQ_RCV_MEMATTR_ICQ_RCV_ERR_MEMATTR_SHIFT                                                        0
#define UHA_CFG_ICQ_RCV_MEMATTR_ICQ_RCV_ERR_MEMATTR_MASK                                                         0x0000000f
#define UHA_CFG_ICQ_RCV_NS                                          0x1820
#define UHA_CFG_ICQ_RCV_NS_ICQ_RCV_ERR_NS_SHIFT                                                                  0
#define UHA_CFG_ICQ_RCV_NS_ICQ_RCV_ERR_NS_MASK                                                                   0x00000001
#define UHA_CFG_ICQ_RCV_OPCODE                                      0x1824
#define UHA_CFG_ICQ_RCV_OPCODE_ICQ_RCV_ERR_OPC_SHIFT                                                             0
#define UHA_CFG_ICQ_RCV_OPCODE_ICQ_RCV_ERR_OPC_MASK                                                              0x000000ff
#define UHA_CFG_ICQ_RCV_TSIZE                                       0x1828
#define UHA_CFG_ICQ_RCV_TSIZE_ICQ_RCV_ERR_TSIZE_SHIFT                                                            0
#define UHA_CFG_ICQ_RCV_TSIZE_ICQ_RCV_ERR_TSIZE_MASK                                                             0x0000007f
#define UHA_CFG_ICQ_RCV_SRCID                                       0x182c
#define UHA_CFG_ICQ_RCV_SRCID_ICQ_RCV_ERR_SRCID_SHIFT                                                            0
#define UHA_CFG_ICQ_RCV_SRCID_ICQ_RCV_ERR_SRCID_MASK                                                             0x00000fff
#define UHA_CFG_ICQ_RCV_TGTID                                       0x1830
#define UHA_CFG_ICQ_RCV_TGTID_ICQ_RCV_ERR_TGTID_SHIFT                                                            0
#define UHA_CFG_ICQ_RCV_TGTID_ICQ_RCV_ERR_TGTID_MASK                                                             0x00000fff
#define UHA_CFG_ICQ_RCV_RSVDC                                       0x1834
#define UHA_CFG_ICQ_RCV_RSVDC_ICQ_RCV_ERR_RSVDC_SHIFT                                                            0
#define UHA_CFG_ICQ_RCV_RSVDC_ICQ_RCV_ERR_RSVDC_MASK                                                             0x003fffff
#define UHA_CFG_ICQ_RCV_EXCL                                        0x1838
#define UHA_CFG_ICQ_RCV_EXCL_ICQ_RCV_ERR_EXCL_SHIFT                                                              0
#define UHA_CFG_ICQ_RCV_EXCL_ICQ_RCV_ERR_EXCL_MASK                                                               0x00000001
#define UHA_CFG_ICQ_RCV_PARTID                                      0x183c
#define UHA_CFG_ICQ_RCV_PARTID_ICQ_RCV_ERR_PARTID_SHIFT                                                          0
#define UHA_CFG_ICQ_RCV_PARTID_ICQ_RCV_ERR_PARTID_MASK                                                           0x0000003f
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW                                0x1900
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR0_RAW_SHIFT                                                 0
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR1_RAW_SHIFT                                                 1
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR2_RAW_SHIFT                                                 2
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR3_RAW_SHIFT                                                 3
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR4_RAW_SHIFT                                                 4
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR5_RAW_SHIFT                                                 5
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR6_RAW_SHIFT                                                 6
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR7_RAW_SHIFT                                                 7
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR8_RAW_SHIFT                                                 8
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR9_RAW_SHIFT                                                 9
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR10_RAW_SHIFT                                                10
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR11_RAW_SHIFT                                                11
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR12_RAW_SHIFT                                                12
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR13_RAW_SHIFT                                                13
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR14_RAW_SHIFT                                                14
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_CFGCMO_DONE_INTR15_RAW_SHIFT                                                15
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_PMU_TIMER_INTR_RAW_SHIFT                                                    16
#define UHA_CFG_UHA_FUNC_IRQ_INT_RAW_PMU_EVT_INTR_RAW_SHIFT                                                      17
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE                              0x1904
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR0_RAW_SHIFT                                               0
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR1_RAW_SHIFT                                               1
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR2_RAW_SHIFT                                               2
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR3_RAW_SHIFT                                               3
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR4_RAW_SHIFT                                               4
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR5_RAW_SHIFT                                               5
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR6_RAW_SHIFT                                               6
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR7_RAW_SHIFT                                               7
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR8_RAW_SHIFT                                               8
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR9_RAW_SHIFT                                               9
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR10_RAW_SHIFT                                              10
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR11_RAW_SHIFT                                              11
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR12_RAW_SHIFT                                              12
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR13_RAW_SHIFT                                              13
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR14_RAW_SHIFT                                              14
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_CFGCMO_DONE_INTR15_RAW_SHIFT                                              15
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_PMU_TIMER_INTR_RAW_SHIFT                                                  16
#define UHA_CFG_UHA_FUNC_IRQ_INT_FORCE_PMU_EVT_INTR_RAW_SHIFT                                                    17
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK                               0x1908
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR0_MASK_SHIFT                                               0
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR0_MASK_MASK                                                0x00000001
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR1_MASK_SHIFT                                               1
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR1_MASK_MASK                                                0x00000002
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR2_MASK_SHIFT                                               2
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR2_MASK_MASK                                                0x00000004
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR3_MASK_SHIFT                                               3
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR3_MASK_MASK                                                0x00000008
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR4_MASK_SHIFT                                               4
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR4_MASK_MASK                                                0x00000010
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR5_MASK_SHIFT                                               5
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR5_MASK_MASK                                                0x00000020
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR6_MASK_SHIFT                                               6
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR6_MASK_MASK                                                0x00000040
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR7_MASK_SHIFT                                               7
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR7_MASK_MASK                                                0x00000080
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR8_MASK_SHIFT                                               8
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR8_MASK_MASK                                                0x00000100
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR9_MASK_SHIFT                                               9
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR9_MASK_MASK                                                0x00000200
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR10_MASK_SHIFT                                              10
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR10_MASK_MASK                                               0x00000400
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR11_MASK_SHIFT                                              11
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR11_MASK_MASK                                               0x00000800
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR12_MASK_SHIFT                                              12
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR12_MASK_MASK                                               0x00001000
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR13_MASK_SHIFT                                              13
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR13_MASK_MASK                                               0x00002000
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR14_MASK_SHIFT                                              14
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR14_MASK_MASK                                               0x00004000
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR15_MASK_SHIFT                                              15
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_CFGCMO_DONE_INTR15_MASK_MASK                                               0x00008000
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_PMU_TIMER_INTR_MASK_SHIFT                                                  16
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_PMU_TIMER_INTR_MASK_MASK                                                   0x00010000
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_PMU_EVT_INTR_MASK_SHIFT                                                    17
#define UHA_CFG_UHA_FUNC_IRQ_INT_MASK_PMU_EVT_INTR_MASK_MASK                                                     0x00020000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS                             0x190c
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR0_STATUS_SHIFT                                           0
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR0_STATUS_MASK                                            0x00000001
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR1_STATUS_SHIFT                                           1
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR1_STATUS_MASK                                            0x00000002
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR2_STATUS_SHIFT                                           2
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR2_STATUS_MASK                                            0x00000004
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR3_STATUS_SHIFT                                           3
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR3_STATUS_MASK                                            0x00000008
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR4_STATUS_SHIFT                                           4
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR4_STATUS_MASK                                            0x00000010
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR5_STATUS_SHIFT                                           5
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR5_STATUS_MASK                                            0x00000020
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR6_STATUS_SHIFT                                           6
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR6_STATUS_MASK                                            0x00000040
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR7_STATUS_SHIFT                                           7
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR7_STATUS_MASK                                            0x00000080
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR8_STATUS_SHIFT                                           8
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR8_STATUS_MASK                                            0x00000100
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR9_STATUS_SHIFT                                           9
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR9_STATUS_MASK                                            0x00000200
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR10_STATUS_SHIFT                                          10
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR10_STATUS_MASK                                           0x00000400
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR11_STATUS_SHIFT                                          11
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR11_STATUS_MASK                                           0x00000800
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR12_STATUS_SHIFT                                          12
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR12_STATUS_MASK                                           0x00001000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR13_STATUS_SHIFT                                          13
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR13_STATUS_MASK                                           0x00002000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR14_STATUS_SHIFT                                          14
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR14_STATUS_MASK                                           0x00004000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR15_STATUS_SHIFT                                          15
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_CFGCMO_DONE_INTR15_STATUS_MASK                                           0x00008000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_PMU_TIMER_INTR_STATUS_SHIFT                                              16
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_PMU_TIMER_INTR_STATUS_MASK                                               0x00010000
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_PMU_EVT_INTR_STATUS_SHIFT                                                17
#define UHA_CFG_UHA_FUNC_IRQ_INT_STATUS_PMU_EVT_INTR_STATUS_MASK                                                 0x00020000
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW                                 0x1950
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR0_RAW_SHIFT                                                   0
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR1_RAW_SHIFT                                                   1
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR2_RAW_SHIFT                                                   2
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR3_RAW_SHIFT                                                   3
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR4_RAW_SHIFT                                                   4
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR5_RAW_SHIFT                                                   5
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR6_RAW_SHIFT                                                   6
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR7_RAW_SHIFT                                                   7
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR8_RAW_SHIFT                                                   8
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR9_RAW_SHIFT                                                   9
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR10_RAW_SHIFT                                                  10
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR11_RAW_SHIFT                                                  11
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR12_RAW_SHIFT                                                  12
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR13_RAW_SHIFT                                                  13
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR14_RAW_SHIFT                                                  14
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_CFGCMO_ERR_INTR15_RAW_SHIFT                                                  15
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_UHA_ERR_INTR_RAW_SHIFT                                                       16
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_LP_ERR_INTR_RAW_SHIFT                                                        17
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_DBG_ERR_INTR_RAW_SHIFT                                                       18
#define UHA_CFG_UHA_ERR_IRQ_INT_RAW_QUE_ERR_INTR_RAW_SHIFT                                                       19
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE                               0x1954
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR0_RAW_SHIFT                                                 0
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR1_RAW_SHIFT                                                 1
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR2_RAW_SHIFT                                                 2
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR3_RAW_SHIFT                                                 3
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR4_RAW_SHIFT                                                 4
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR5_RAW_SHIFT                                                 5
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR6_RAW_SHIFT                                                 6
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR7_RAW_SHIFT                                                 7
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR8_RAW_SHIFT                                                 8
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR9_RAW_SHIFT                                                 9
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR10_RAW_SHIFT                                                10
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR11_RAW_SHIFT                                                11
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR12_RAW_SHIFT                                                12
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR13_RAW_SHIFT                                                13
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR14_RAW_SHIFT                                                14
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_CFGCMO_ERR_INTR15_RAW_SHIFT                                                15
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_UHA_ERR_INTR_RAW_SHIFT                                                     16
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_LP_ERR_INTR_RAW_SHIFT                                                      17
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_DBG_ERR_INTR_RAW_SHIFT                                                     18
#define UHA_CFG_UHA_ERR_IRQ_INT_FORCE_QUE_ERR_INTR_RAW_SHIFT                                                     19
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK                                0x1958
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR0_MASK_SHIFT                                                 0
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR0_MASK_MASK                                                  0x00000001
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR1_MASK_SHIFT                                                 1
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR1_MASK_MASK                                                  0x00000002
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR2_MASK_SHIFT                                                 2
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR2_MASK_MASK                                                  0x00000004
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR3_MASK_SHIFT                                                 3
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR3_MASK_MASK                                                  0x00000008
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR4_MASK_SHIFT                                                 4
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR4_MASK_MASK                                                  0x00000010
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR5_MASK_SHIFT                                                 5
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR5_MASK_MASK                                                  0x00000020
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR6_MASK_SHIFT                                                 6
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR6_MASK_MASK                                                  0x00000040
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR7_MASK_SHIFT                                                 7
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR7_MASK_MASK                                                  0x00000080
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR8_MASK_SHIFT                                                 8
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR8_MASK_MASK                                                  0x00000100
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR9_MASK_SHIFT                                                 9
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR9_MASK_MASK                                                  0x00000200
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR10_MASK_SHIFT                                                10
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR10_MASK_MASK                                                 0x00000400
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR11_MASK_SHIFT                                                11
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR11_MASK_MASK                                                 0x00000800
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR12_MASK_SHIFT                                                12
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR12_MASK_MASK                                                 0x00001000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR13_MASK_SHIFT                                                13
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR13_MASK_MASK                                                 0x00002000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR14_MASK_SHIFT                                                14
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR14_MASK_MASK                                                 0x00004000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR15_MASK_SHIFT                                                15
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_CFGCMO_ERR_INTR15_MASK_MASK                                                 0x00008000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_UHA_ERR_INTR_MASK_SHIFT                                                     16
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_UHA_ERR_INTR_MASK_MASK                                                      0x00010000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_LP_ERR_INTR_MASK_SHIFT                                                      17
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_LP_ERR_INTR_MASK_MASK                                                       0x00020000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_DBG_ERR_INTR_MASK_SHIFT                                                     18
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_DBG_ERR_INTR_MASK_MASK                                                      0x00040000
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_QUE_ERR_INTR_MASK_SHIFT                                                     19
#define UHA_CFG_UHA_ERR_IRQ_INT_MASK_QUE_ERR_INTR_MASK_MASK                                                      0x00080000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS                              0x195c
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR0_STATUS_SHIFT                                             0
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR0_STATUS_MASK                                              0x00000001
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR1_STATUS_SHIFT                                             1
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR1_STATUS_MASK                                              0x00000002
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR2_STATUS_SHIFT                                             2
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR2_STATUS_MASK                                              0x00000004
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR3_STATUS_SHIFT                                             3
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR3_STATUS_MASK                                              0x00000008
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR4_STATUS_SHIFT                                             4
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR4_STATUS_MASK                                              0x00000010
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR5_STATUS_SHIFT                                             5
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR5_STATUS_MASK                                              0x00000020
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR6_STATUS_SHIFT                                             6
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR6_STATUS_MASK                                              0x00000040
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR7_STATUS_SHIFT                                             7
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR7_STATUS_MASK                                              0x00000080
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR8_STATUS_SHIFT                                             8
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR8_STATUS_MASK                                              0x00000100
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR9_STATUS_SHIFT                                             9
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR9_STATUS_MASK                                              0x00000200
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR10_STATUS_SHIFT                                            10
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR10_STATUS_MASK                                             0x00000400
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR11_STATUS_SHIFT                                            11
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR11_STATUS_MASK                                             0x00000800
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR12_STATUS_SHIFT                                            12
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR12_STATUS_MASK                                             0x00001000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR13_STATUS_SHIFT                                            13
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR13_STATUS_MASK                                             0x00002000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR14_STATUS_SHIFT                                            14
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR14_STATUS_MASK                                             0x00004000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR15_STATUS_SHIFT                                            15
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_CFGCMO_ERR_INTR15_STATUS_MASK                                             0x00008000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_UHA_ERR_INTR_STATUS_SHIFT                                                 16
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_UHA_ERR_INTR_STATUS_MASK                                                  0x00010000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_LP_ERR_INTR_STATUS_SHIFT                                                  17
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_LP_ERR_INTR_STATUS_MASK                                                   0x00020000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_DBG_ERR_INTR_STATUS_SHIFT                                                 18
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_DBG_ERR_INTR_STATUS_MASK                                                  0x00040000
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_QUE_ERR_INTR_STATUS_SHIFT                                                 19
#define UHA_CFG_UHA_ERR_IRQ_INT_STATUS_QUE_ERR_INTR_STATUS_MASK                                                  0x00080000
#define UHA_CFG_APP_FILTER_EN                                       0x2000
#define UHA_CFG_APP_FILTER_EN_CFG2PMU_APP_FILTER_EN_SHIFT                                                        0
#define UHA_CFG_APP_FILTER_EN_CFG2PMU_APP_FILTER_EN_MASK                                                         0x0000ffff
#define UHA_CFG_APP_FILTER_EVT0                                     0x2004
#define UHA_CFG_APP_FILTER_EVT0_CFG2PMU_APP_FLITER_EVT0_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT0_CFG2PMU_APP_FLITER_EVT0_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT1                                     0x2008
#define UHA_CFG_APP_FILTER_EVT1_CFG2PMU_APP_FLITER_EVT1_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT1_CFG2PMU_APP_FLITER_EVT1_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT2                                     0x200c
#define UHA_CFG_APP_FILTER_EVT2_CFG2PMU_APP_FLITER_EVT2_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT2_CFG2PMU_APP_FLITER_EVT2_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT3                                     0x2010
#define UHA_CFG_APP_FILTER_EVT3_CFG2PMU_APP_FLITER_EVT3_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT3_CFG2PMU_APP_FLITER_EVT3_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT4                                     0x2014
#define UHA_CFG_APP_FILTER_EVT4_CFG2PMU_APP_FLITER_EVT4_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT4_CFG2PMU_APP_FLITER_EVT4_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT5                                     0x2018
#define UHA_CFG_APP_FILTER_EVT5_CFG2PMU_APP_FLITER_EVT5_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT5_CFG2PMU_APP_FLITER_EVT5_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT6                                     0x201c
#define UHA_CFG_APP_FILTER_EVT6_CFG2PMU_APP_FLITER_EVT6_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT6_CFG2PMU_APP_FLITER_EVT6_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT7                                     0x2020
#define UHA_CFG_APP_FILTER_EVT7_CFG2PMU_APP_FLITER_EVT7_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT7_CFG2PMU_APP_FLITER_EVT7_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT8                                     0x2024
#define UHA_CFG_APP_FILTER_EVT8_CFG2PMU_APP_FLITER_EVT8_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT8_CFG2PMU_APP_FLITER_EVT8_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT9                                     0x2028
#define UHA_CFG_APP_FILTER_EVT9_CFG2PMU_APP_FLITER_EVT9_SHIFT                                                    0
#define UHA_CFG_APP_FILTER_EVT9_CFG2PMU_APP_FLITER_EVT9_MASK                                                     0x000001ff
#define UHA_CFG_APP_FILTER_EVT10                                    0x202c
#define UHA_CFG_APP_FILTER_EVT10_CFG2PMU_APP_FLITER_EVT10_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT10_CFG2PMU_APP_FLITER_EVT10_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_EVT11                                    0x2030
#define UHA_CFG_APP_FILTER_EVT11_CFG2PMU_APP_FLITER_EVT11_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT11_CFG2PMU_APP_FLITER_EVT11_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_EVT12                                    0x2034
#define UHA_CFG_APP_FILTER_EVT12_CFG2PMU_APP_FLITER_EVT12_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT12_CFG2PMU_APP_FLITER_EVT12_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_EVT13                                    0x2038
#define UHA_CFG_APP_FILTER_EVT13_CFG2PMU_APP_FLITER_EVT13_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT13_CFG2PMU_APP_FLITER_EVT13_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_EVT14                                    0x203c
#define UHA_CFG_APP_FILTER_EVT14_CFG2PMU_APP_FLITER_EVT14_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT14_CFG2PMU_APP_FLITER_EVT14_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_EVT15                                    0x2040
#define UHA_CFG_APP_FILTER_EVT15_CFG2PMU_APP_FLITER_EVT15_SHIFT                                                  0
#define UHA_CFG_APP_FILTER_EVT15_CFG2PMU_APP_FLITER_EVT15_MASK                                                   0x000001ff
#define UHA_CFG_APP_FILTER_CNT_MAP0                                 0x2044
#define UHA_CFG_APP_FILTER_CNT_MAP1                                 0x2048
#define UHA_CFG_APP_FILTER_CNT_MAP2                                 0x204c
#define UHA_CFG_APP_FILTER_CNT_MAP3                                 0x2050
#define UHA_CFG_APP_FILTER_CNT_MAP4                                 0x2054
#define UHA_CFG_APP_FILTER_CNT_MAP5                                 0x2058
#define UHA_CFG_APP_FILTER_CNT_MAP6                                 0x205c
#define UHA_CFG_APP_FILTER_CNT_MAP7                                 0x2060
#define UHA_CFG_APP_FILTER_CNT_MAP8                                 0x2064
#define UHA_CFG_APP_FILTER_CNT_MAP9                                 0x2068
#define UHA_CFG_APP_FILTER_CNT_MAP10                                0x206c
#define UHA_CFG_APP_FILTER_CNT_MAP11                                0x2070
#define UHA_CFG_APP_FILTER_CNT_MAP12                                0x2074
#define UHA_CFG_APP_FILTER_CNT_MAP13                                0x2078
#define UHA_CFG_APP_FILTER_CNT_MAP14                                0x207c
#define UHA_CFG_APP_FILTER_CNT_MAP15                                0x2080
#define UHA_CFG_APP_FILTER_BITMASK0                                 0x2084
#define UHA_CFG_APP_FILTER_BITMASK0_CFG2PMU_APP_FILTER_BITMASK0_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK0_CFG2PMU_APP_FILTER_BITMASK0_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK1                                 0x2088
#define UHA_CFG_APP_FILTER_BITMASK1_CFG2PMU_APP_FILTER_BITMASK1_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK1_CFG2PMU_APP_FILTER_BITMASK1_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK2                                 0x208c
#define UHA_CFG_APP_FILTER_BITMASK2_CFG2PMU_APP_FILTER_BITMASK2_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK2_CFG2PMU_APP_FILTER_BITMASK2_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK3                                 0x2090
#define UHA_CFG_APP_FILTER_BITMASK3_CFG2PMU_APP_FILTER_BITMASK3_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK3_CFG2PMU_APP_FILTER_BITMASK3_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK4                                 0x2094
#define UHA_CFG_APP_FILTER_BITMASK4_CFG2PMU_APP_FILTER_BITMASK4_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK4_CFG2PMU_APP_FILTER_BITMASK4_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK5                                 0x2098
#define UHA_CFG_APP_FILTER_BITMASK5_CFG2PMU_APP_FILTER_BITMASK5_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK5_CFG2PMU_APP_FILTER_BITMASK5_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK6                                 0x209c
#define UHA_CFG_APP_FILTER_BITMASK6_CFG2PMU_APP_FILTER_BITMASK6_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK6_CFG2PMU_APP_FILTER_BITMASK6_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK7                                 0x20a0
#define UHA_CFG_APP_FILTER_BITMASK7_CFG2PMU_APP_FILTER_BITMASK7_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK7_CFG2PMU_APP_FILTER_BITMASK7_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK8                                 0x20a4
#define UHA_CFG_APP_FILTER_BITMASK8_CFG2PMU_APP_FILTER_BITMASK8_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK8_CFG2PMU_APP_FILTER_BITMASK8_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK9                                 0x20a8
#define UHA_CFG_APP_FILTER_BITMASK9_CFG2PMU_APP_FILTER_BITMASK9_SHIFT                                            0
#define UHA_CFG_APP_FILTER_BITMASK9_CFG2PMU_APP_FILTER_BITMASK9_MASK                                             0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK10                                0x20ac
#define UHA_CFG_APP_FILTER_BITMASK10_CFG2PMU_APP_FILTER_BITMASK10_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK10_CFG2PMU_APP_FILTER_BITMASK10_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK11                                0x20b0
#define UHA_CFG_APP_FILTER_BITMASK11_CFG2PMU_APP_FILTER_BITMASK11_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK11_CFG2PMU_APP_FILTER_BITMASK11_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK12                                0x20b4
#define UHA_CFG_APP_FILTER_BITMASK12_CFG2PMU_APP_FILTER_BITMASK12_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK12_CFG2PMU_APP_FILTER_BITMASK12_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK13                                0x20b8
#define UHA_CFG_APP_FILTER_BITMASK13_CFG2PMU_APP_FILTER_BITMASK13_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK13_CFG2PMU_APP_FILTER_BITMASK13_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK14                                0x20bc
#define UHA_CFG_APP_FILTER_BITMASK14_CFG2PMU_APP_FILTER_BITMASK14_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK14_CFG2PMU_APP_FILTER_BITMASK14_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_BITMASK15                                0x20c0
#define UHA_CFG_APP_FILTER_BITMASK15_CFG2PMU_APP_FILTER_BITMASK15_SHIFT                                          0
#define UHA_CFG_APP_FILTER_BITMASK15_CFG2PMU_APP_FILTER_BITMASK15_MASK                                           0x0000007f
#define UHA_CFG_APP_FILTER_PARTID_BITMAP0                           0x20c4
#define UHA_CFG_APP_FILTER_PARTID_BITMAP1                           0x20c8
#define UHA_CFG_APP_FILTER_PARTID_BITMAP2                           0x20cc
#define UHA_CFG_APP_FILTER_PARTID_BITMAP3                           0x20d0
#define UHA_CFG_APP_FILTER_PARTID_BITMAP4                           0x20d4
#define UHA_CFG_APP_FILTER_PARTID_BITMAP5                           0x20d8
#define UHA_CFG_APP_FILTER_PARTID_BITMAP6                           0x20dc
#define UHA_CFG_APP_FILTER_PARTID_BITMAP7                           0x20e0
#define UHA_CFG_APP_FILTER_PARTID_BITMAP8                           0x20e4
#define UHA_CFG_APP_FILTER_PARTID_BITMAP9                           0x20e8
#define UHA_CFG_APP_FILTER_PARTID_BITMAP10                          0x20ec
#define UHA_CFG_APP_FILTER_PARTID_BITMAP11                          0x20f0
#define UHA_CFG_APP_FILTER_PARTID_BITMAP12                          0x20f4
#define UHA_CFG_APP_FILTER_PARTID_BITMAP13                          0x20f8
#define UHA_CFG_APP_FILTER_PARTID_BITMAP14                          0x20fc
#define UHA_CFG_APP_FILTER_PARTID_BITMAP15                          0x2100
#define UHA_CFG_APP_FILTER_TRANS_TYPE0                              0x2104
#define UHA_CFG_APP_FILTER_TRANS_TYPE0_CFG2PMU_APP_FILTER_TRANS_TYPE0_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE0_CFG2PMU_APP_FILTER_TRANS_TYPE0_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE1                              0x2108
#define UHA_CFG_APP_FILTER_TRANS_TYPE1_CFG2PMU_APP_FILTER_TRANS_TYPE1_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE1_CFG2PMU_APP_FILTER_TRANS_TYPE1_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE2                              0x210c
#define UHA_CFG_APP_FILTER_TRANS_TYPE2_CFG2PMU_APP_FILTER_TRANS_TYPE2_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE2_CFG2PMU_APP_FILTER_TRANS_TYPE2_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE3                              0x2110
#define UHA_CFG_APP_FILTER_TRANS_TYPE3_CFG2PMU_APP_FILTER_TRANS_TYPE3_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE3_CFG2PMU_APP_FILTER_TRANS_TYPE3_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE4                              0x2114
#define UHA_CFG_APP_FILTER_TRANS_TYPE4_CFG2PMU_APP_FILTER_TRANS_TYPE4_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE4_CFG2PMU_APP_FILTER_TRANS_TYPE4_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE5                              0x2118
#define UHA_CFG_APP_FILTER_TRANS_TYPE5_CFG2PMU_APP_FILTER_TRANS_TYPE5_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE5_CFG2PMU_APP_FILTER_TRANS_TYPE5_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE6                              0x211c
#define UHA_CFG_APP_FILTER_TRANS_TYPE6_CFG2PMU_APP_FILTER_TRANS_TYPE6_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE6_CFG2PMU_APP_FILTER_TRANS_TYPE6_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE7                              0x2120
#define UHA_CFG_APP_FILTER_TRANS_TYPE7_CFG2PMU_APP_FILTER_TRANS_TYPE7_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE7_CFG2PMU_APP_FILTER_TRANS_TYPE7_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE8                              0x2124
#define UHA_CFG_APP_FILTER_TRANS_TYPE8_CFG2PMU_APP_FILTER_TRANS_TYPE8_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE8_CFG2PMU_APP_FILTER_TRANS_TYPE8_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE9                              0x2128
#define UHA_CFG_APP_FILTER_TRANS_TYPE9_CFG2PMU_APP_FILTER_TRANS_TYPE9_SHIFT                                      0
#define UHA_CFG_APP_FILTER_TRANS_TYPE9_CFG2PMU_APP_FILTER_TRANS_TYPE9_MASK                                       0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE10                             0x212c
#define UHA_CFG_APP_FILTER_TRANS_TYPE10_CFG2PMU_APP_FILTER_TRANS_TYPE10_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE10_CFG2PMU_APP_FILTER_TRANS_TYPE10_MASK                                     0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE11                             0x2130
#define UHA_CFG_APP_FILTER_TRANS_TYPE11_CFG2PMU_APP_FILTER_TRANS_TYPE11_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE11_CFG2PMU_APP_FILTER_TRANS_TYPE11_MASK                                     0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE12                             0x2134
#define UHA_CFG_APP_FILTER_TRANS_TYPE12_CFG2PMU_APP_FILTER_TRANS_TYPE12_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE12_CFG2PMU_APP_FILTER_TRANS_TYPE12_MASK                                     0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE13                             0x2138
#define UHA_CFG_APP_FILTER_TRANS_TYPE13_CFG2PMU_APP_FILTER_TRANS_TYPE13_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE13_CFG2PMU_APP_FILTER_TRANS_TYPE13_MASK                                     0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE14                             0x213c
#define UHA_CFG_APP_FILTER_TRANS_TYPE14_CFG2PMU_APP_FILTER_TRANS_TYPE14_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE14_CFG2PMU_APP_FILTER_TRANS_TYPE14_MASK                                     0x0000003f
#define UHA_CFG_APP_FILTER_TRANS_TYPE15                             0x2140
#define UHA_CFG_APP_FILTER_TRANS_TYPE15_CFG2PMU_APP_FILTER_TRANS_TYPE15_SHIFT                                    0
#define UHA_CFG_APP_FILTER_TRANS_TYPE15_CFG2PMU_APP_FILTER_TRANS_TYPE15_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_EN                                       0x2144
#define UHA_CFG_PFM_FILTER_EN_CFG2PMU_PFM_FLITER_EN_SHIFT                                                        0
#define UHA_CFG_PFM_FILTER_EN_CFG2PMU_PFM_FLITER_EN_MASK                                                         0x0000ffff
#define UHA_CFG_PFM_FILTER_EVT0                                     0x2148
#define UHA_CFG_PFM_FILTER_EVT0_CFG2PMU_PFM_FLITER_EVT0_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT0_CFG2PMU_PFM_FLITER_EVT0_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT1                                     0x214c
#define UHA_CFG_PFM_FILTER_EVT1_CFG2PMU_PFM_FLITER_EVT1_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT1_CFG2PMU_PFM_FLITER_EVT1_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT2                                     0x2150
#define UHA_CFG_PFM_FILTER_EVT2_CFG2PMU_PFM_FLITER_EVT2_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT2_CFG2PMU_PFM_FLITER_EVT2_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT3                                     0x2154
#define UHA_CFG_PFM_FILTER_EVT3_CFG2PMU_PFM_FLITER_EVT3_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT3_CFG2PMU_PFM_FLITER_EVT3_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT4                                     0x2158
#define UHA_CFG_PFM_FILTER_EVT4_CFG2PMU_PFM_FLITER_EVT4_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT4_CFG2PMU_PFM_FLITER_EVT4_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT5                                     0x215c
#define UHA_CFG_PFM_FILTER_EVT5_CFG2PMU_PFM_FLITER_EVT5_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT5_CFG2PMU_PFM_FLITER_EVT5_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT6                                     0x2160
#define UHA_CFG_PFM_FILTER_EVT6_CFG2PMU_PFM_FLITER_EVT6_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT6_CFG2PMU_PFM_FLITER_EVT6_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT7                                     0x2164
#define UHA_CFG_PFM_FILTER_EVT7_CFG2PMU_PFM_FLITER_EVT7_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT7_CFG2PMU_PFM_FLITER_EVT7_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT8                                     0x2168
#define UHA_CFG_PFM_FILTER_EVT8_CFG2PMU_PFM_FLITER_EVT8_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT8_CFG2PMU_PFM_FLITER_EVT8_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT9                                     0x216c
#define UHA_CFG_PFM_FILTER_EVT9_CFG2PMU_PFM_FLITER_EVT9_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_EVT9_CFG2PMU_PFM_FLITER_EVT9_MASK                                                     0x000001ff
#define UHA_CFG_PFM_FILTER_EVT10                                    0x2170
#define UHA_CFG_PFM_FILTER_EVT10_CFG2PMU_PFM_FLITER_EVT10_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT10_CFG2PMU_PFM_FLITER_EVT10_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_EVT11                                    0x2174
#define UHA_CFG_PFM_FILTER_EVT11_CFG2PMU_PFM_FLITER_EVT11_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT11_CFG2PMU_PFM_FLITER_EVT11_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_EVT12                                    0x2178
#define UHA_CFG_PFM_FILTER_EVT12_CFG2PMU_PFM_FLITER_EVT12_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT12_CFG2PMU_PFM_FLITER_EVT12_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_EVT13                                    0x217c
#define UHA_CFG_PFM_FILTER_EVT13_CFG2PMU_PFM_FLITER_EVT13_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT13_CFG2PMU_PFM_FLITER_EVT13_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_EVT14                                    0x2180
#define UHA_CFG_PFM_FILTER_EVT14_CFG2PMU_PFM_FLITER_EVT14_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT14_CFG2PMU_PFM_FLITER_EVT14_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_EVT15                                    0x2184
#define UHA_CFG_PFM_FILTER_EVT15_CFG2PMU_PFM_FLITER_EVT15_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_EVT15_CFG2PMU_PFM_FLITER_EVT15_MASK                                                   0x000001ff
#define UHA_CFG_PFM_FILTER_CNT_MAP0                                 0x2188
#define UHA_CFG_PFM_FILTER_CNT_MAP1                                 0x218c
#define UHA_CFG_PFM_FILTER_CNT_MAP2                                 0x2190
#define UHA_CFG_PFM_FILTER_CNT_MAP3                                 0x2194
#define UHA_CFG_PFM_FILTER_CNT_MAP4                                 0x2198
#define UHA_CFG_PFM_FILTER_CNT_MAP5                                 0x219c
#define UHA_CFG_PFM_FILTER_CNT_MAP6                                 0x21a0
#define UHA_CFG_PFM_FILTER_CNT_MAP7                                 0x21a4
#define UHA_CFG_PFM_FILTER_CNT_MAP8                                 0x21a8
#define UHA_CFG_PFM_FILTER_CNT_MAP9                                 0x21ac
#define UHA_CFG_PFM_FILTER_CNT_MAP10                                0x21b0
#define UHA_CFG_PFM_FILTER_CNT_MAP11                                0x21b4
#define UHA_CFG_PFM_FILTER_CNT_MAP12                                0x21b8
#define UHA_CFG_PFM_FILTER_CNT_MAP13                                0x21bc
#define UHA_CFG_PFM_FILTER_CNT_MAP14                                0x21c0
#define UHA_CFG_PFM_FILTER_CNT_MAP15                                0x21c4
#define UHA_CFG_PFM_FILTER_BITMASK0                                 0x21c8
#define UHA_CFG_PFM_FILTER_BITMASK0_CFG2PMU_PFM_FILTER_BITMASK0_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK0_CFG2PMU_PFM_FILTER_BITMASK0_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK1                                 0x21cc
#define UHA_CFG_PFM_FILTER_BITMASK1_CFG2PMU_PFM_FILTER_BITMASK1_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK1_CFG2PMU_PFM_FILTER_BITMASK1_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK2                                 0x21d0
#define UHA_CFG_PFM_FILTER_BITMASK2_CFG2PMU_PFM_FILTER_BITMASK2_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK2_CFG2PMU_PFM_FILTER_BITMASK2_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK3                                 0x21d4
#define UHA_CFG_PFM_FILTER_BITMASK3_CFG2PMU_PFM_FILTER_BITMASK3_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK3_CFG2PMU_PFM_FILTER_BITMASK3_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK4                                 0x21d8
#define UHA_CFG_PFM_FILTER_BITMASK4_CFG2PMU_PFM_FILTER_BITMASK4_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK4_CFG2PMU_PFM_FILTER_BITMASK4_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK5                                 0x21dc
#define UHA_CFG_PFM_FILTER_BITMASK5_CFG2PMU_PFM_FILTER_BITMASK5_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK5_CFG2PMU_PFM_FILTER_BITMASK5_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK6                                 0x21e0
#define UHA_CFG_PFM_FILTER_BITMASK6_CFG2PMU_PFM_FILTER_BITMASK6_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK6_CFG2PMU_PFM_FILTER_BITMASK6_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK7                                 0x21e4
#define UHA_CFG_PFM_FILTER_BITMASK7_CFG2PMU_PFM_FILTER_BITMASK7_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK7_CFG2PMU_PFM_FILTER_BITMASK7_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK8                                 0x21e8
#define UHA_CFG_PFM_FILTER_BITMASK8_CFG2PMU_PFM_FILTER_BITMASK8_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK8_CFG2PMU_PFM_FILTER_BITMASK8_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK9                                 0x21ec
#define UHA_CFG_PFM_FILTER_BITMASK9_CFG2PMU_PFM_FILTER_BITMASK9_SHIFT                                            0
#define UHA_CFG_PFM_FILTER_BITMASK9_CFG2PMU_PFM_FILTER_BITMASK9_MASK                                             0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK10                                0x21f0
#define UHA_CFG_PFM_FILTER_BITMASK10_CFG2PMU_PFM_FILTER_BITMASK10_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK10_CFG2PMU_PFM_FILTER_BITMASK10_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK11                                0x21f4
#define UHA_CFG_PFM_FILTER_BITMASK11_CFG2PMU_PFM_FILTER_BITMASK11_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK11_CFG2PMU_PFM_FILTER_BITMASK11_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK12                                0x21f8
#define UHA_CFG_PFM_FILTER_BITMASK12_CFG2PMU_PFM_FILTER_BITMASK12_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK12_CFG2PMU_PFM_FILTER_BITMASK12_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK13                                0x21fc
#define UHA_CFG_PFM_FILTER_BITMASK13_CFG2PMU_PFM_FILTER_BITMASK13_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK13_CFG2PMU_PFM_FILTER_BITMASK13_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK14                                0x2200
#define UHA_CFG_PFM_FILTER_BITMASK14_CFG2PMU_PFM_FILTER_BITMASK14_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK14_CFG2PMU_PFM_FILTER_BITMASK14_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_BITMASK15                                0x2204
#define UHA_CFG_PFM_FILTER_BITMASK15_CFG2PMU_PFM_FILTER_BITMASK15_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_BITMASK15_CFG2PMU_PFM_FILTER_BITMASK15_MASK                                           0x0000007f
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP0                           0x2208
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP1                           0x220c
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP2                           0x2210
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP3                           0x2214
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP4                           0x2218
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP5                           0x221c
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP6                           0x2220
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP7                           0x2224
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP8                           0x2228
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP9                           0x222c
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP10                          0x2230
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP11                          0x2234
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP12                          0x2238
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP13                          0x223c
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP14                          0x2240
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP15                          0x2244
#define UHA_CFG_PFM_FILTER_TRANS_TYPE0                              0x2248
#define UHA_CFG_PFM_FILTER_TRANS_TYPE0_CFG2PMU_PFM_FILTER_TRANS_TYPE0_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE0_CFG2PMU_PFM_FILTER_TRANS_TYPE0_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE1                              0x224c
#define UHA_CFG_PFM_FILTER_TRANS_TYPE1_CFG2PMU_PFM_FILTER_TRANS_TYPE1_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE1_CFG2PMU_PFM_FILTER_TRANS_TYPE1_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE2                              0x2250
#define UHA_CFG_PFM_FILTER_TRANS_TYPE2_CFG2PMU_PFM_FILTER_TRANS_TYPE2_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE2_CFG2PMU_PFM_FILTER_TRANS_TYPE2_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE3                              0x2254
#define UHA_CFG_PFM_FILTER_TRANS_TYPE3_CFG2PMU_PFM_FILTER_TRANS_TYPE3_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE3_CFG2PMU_PFM_FILTER_TRANS_TYPE3_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE4                              0x2258
#define UHA_CFG_PFM_FILTER_TRANS_TYPE4_CFG2PMU_PFM_FILTER_TRANS_TYPE4_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE4_CFG2PMU_PFM_FILTER_TRANS_TYPE4_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE5                              0x225c
#define UHA_CFG_PFM_FILTER_TRANS_TYPE5_CFG2PMU_PFM_FILTER_TRANS_TYPE5_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE5_CFG2PMU_PFM_FILTER_TRANS_TYPE5_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE6                              0x2260
#define UHA_CFG_PFM_FILTER_TRANS_TYPE6_CFG2PMU_PFM_FILTER_TRANS_TYPE6_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE6_CFG2PMU_PFM_FILTER_TRANS_TYPE6_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE7                              0x2264
#define UHA_CFG_PFM_FILTER_TRANS_TYPE7_CFG2PMU_PFM_FILTER_TRANS_TYPE7_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE7_CFG2PMU_PFM_FILTER_TRANS_TYPE7_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE8                              0x2268
#define UHA_CFG_PFM_FILTER_TRANS_TYPE8_CFG2PMU_PFM_FILTER_TRANS_TYPE8_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE8_CFG2PMU_PFM_FILTER_TRANS_TYPE8_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE9                              0x226c
#define UHA_CFG_PFM_FILTER_TRANS_TYPE9_CFG2PMU_PFM_FILTER_TRANS_TYPE9_SHIFT                                      0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE9_CFG2PMU_PFM_FILTER_TRANS_TYPE9_MASK                                       0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE10                             0x2270
#define UHA_CFG_PFM_FILTER_TRANS_TYPE10_CFG2PMU_PFM_FILTER_TRANS_TYPE10_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE10_CFG2PMU_PFM_FILTER_TRANS_TYPE10_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE11                             0x2274
#define UHA_CFG_PFM_FILTER_TRANS_TYPE11_CFG2PMU_PFM_FILTER_TRANS_TYPE11_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE11_CFG2PMU_PFM_FILTER_TRANS_TYPE11_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE12                             0x2278
#define UHA_CFG_PFM_FILTER_TRANS_TYPE12_CFG2PMU_PFM_FILTER_TRANS_TYPE12_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE12_CFG2PMU_PFM_FILTER_TRANS_TYPE12_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE13                             0x227c
#define UHA_CFG_PFM_FILTER_TRANS_TYPE13_CFG2PMU_PFM_FILTER_TRANS_TYPE13_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE13_CFG2PMU_PFM_FILTER_TRANS_TYPE13_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE14                             0x2280
#define UHA_CFG_PFM_FILTER_TRANS_TYPE14_CFG2PMU_PFM_FILTER_TRANS_TYPE14_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE14_CFG2PMU_PFM_FILTER_TRANS_TYPE14_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_TRANS_TYPE15                             0x2284
#define UHA_CFG_PFM_FILTER_TRANS_TYPE15_CFG2PMU_PFM_FILTER_TRANS_TYPE15_SHIFT                                    0
#define UHA_CFG_PFM_FILTER_TRANS_TYPE15_CFG2PMU_PFM_FILTER_TRANS_TYPE15_MASK                                     0x0000003f
#define UHA_CFG_PFM_FILTER_SRCID0                                   0x2288
#define UHA_CFG_PFM_FILTER_SRCID0_CFG2PMU_PFM_FILTER_SRCID0_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID0_CFG2PMU_PFM_FILTER_SRCID0_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID1                                   0x228c
#define UHA_CFG_PFM_FILTER_SRCID1_CFG2PMU_PFM_FILTER_SRCID1_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID1_CFG2PMU_PFM_FILTER_SRCID1_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID2                                   0x2290
#define UHA_CFG_PFM_FILTER_SRCID2_CFG2PMU_PFM_FILTER_SRCID2_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID2_CFG2PMU_PFM_FILTER_SRCID2_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID3                                   0x2294
#define UHA_CFG_PFM_FILTER_SRCID3_CFG2PMU_PFM_FILTER_SRCID3_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID3_CFG2PMU_PFM_FILTER_SRCID3_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID4                                   0x2298
#define UHA_CFG_PFM_FILTER_SRCID4_CFG2PMU_PFM_FILTER_SRCID4_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID4_CFG2PMU_PFM_FILTER_SRCID4_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID5                                   0x229c
#define UHA_CFG_PFM_FILTER_SRCID5_CFG2PMU_PFM_FILTER_SRCID5_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID5_CFG2PMU_PFM_FILTER_SRCID5_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID6                                   0x22a0
#define UHA_CFG_PFM_FILTER_SRCID6_CFG2PMU_PFM_FILTER_SRCID6_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID6_CFG2PMU_PFM_FILTER_SRCID6_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID7                                   0x22a4
#define UHA_CFG_PFM_FILTER_SRCID7_CFG2PMU_PFM_FILTER_SRCID7_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID7_CFG2PMU_PFM_FILTER_SRCID7_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID8                                   0x22a8
#define UHA_CFG_PFM_FILTER_SRCID8_CFG2PMU_PFM_FILTER_SRCID8_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID8_CFG2PMU_PFM_FILTER_SRCID8_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID9                                   0x22ac
#define UHA_CFG_PFM_FILTER_SRCID9_CFG2PMU_PFM_FILTER_SRCID9_SHIFT                                                0
#define UHA_CFG_PFM_FILTER_SRCID9_CFG2PMU_PFM_FILTER_SRCID9_MASK                                                 0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID10                                  0x22b0
#define UHA_CFG_PFM_FILTER_SRCID10_CFG2PMU_PFM_FILTER_SRCID10_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID10_CFG2PMU_PFM_FILTER_SRCID10_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID11                                  0x22b4
#define UHA_CFG_PFM_FILTER_SRCID11_CFG2PMU_PFM_FILTER_SRCID11_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID11_CFG2PMU_PFM_FILTER_SRCID11_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID12                                  0x22b8
#define UHA_CFG_PFM_FILTER_SRCID12_CFG2PMU_PFM_FILTER_SRCID12_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID12_CFG2PMU_PFM_FILTER_SRCID12_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID13                                  0x22bc
#define UHA_CFG_PFM_FILTER_SRCID13_CFG2PMU_PFM_FILTER_SRCID13_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID13_CFG2PMU_PFM_FILTER_SRCID13_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID14                                  0x22c0
#define UHA_CFG_PFM_FILTER_SRCID14_CFG2PMU_PFM_FILTER_SRCID14_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID14_CFG2PMU_PFM_FILTER_SRCID14_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_SRCID15                                  0x22c4
#define UHA_CFG_PFM_FILTER_SRCID15_CFG2PMU_PFM_FILTER_SRCID15_SHIFT                                              0
#define UHA_CFG_PFM_FILTER_SRCID15_CFG2PMU_PFM_FILTER_SRCID15_MASK                                               0x00000fff
#define UHA_CFG_PFM_FILTER_BURST                                    0x22c8
#define UHA_CFG_PFM_FILTER_BURST_CFG2PMU_PFM_FILTER_BURST_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_BURST_CFG2PMU_PFM_FILTER_BURST_MASK                                                   0x0000ffff
#define UHA_CFG_PFM_FILTER_FULL_FLAG                                0x22cc
#define UHA_CFG_PFM_FILTER_FULL_FLAG_CFG2PMU_PFM_FILTER_FULL_FLAG_SHIFT                                          0
#define UHA_CFG_PFM_FILTER_FULL_FLAG_CFG2PMU_PFM_FILTER_FULL_FLAG_MASK                                           0x0000ffff
#define UHA_CFG_PFM_FILTER_START_ADDR0                              0x22d0
#define UHA_CFG_PFM_FILTER_START_ADDR1                              0x22d4
#define UHA_CFG_PFM_FILTER_START_ADDR2                              0x22d8
#define UHA_CFG_PFM_FILTER_START_ADDR3                              0x22dc
#define UHA_CFG_PFM_FILTER_START_ADDR4                              0x22e0
#define UHA_CFG_PFM_FILTER_START_ADDR5                              0x22e4
#define UHA_CFG_PFM_FILTER_START_ADDR6                              0x22e8
#define UHA_CFG_PFM_FILTER_START_ADDR7                              0x22ec
#define UHA_CFG_PFM_FILTER_START_ADDR8                              0x22f0
#define UHA_CFG_PFM_FILTER_START_ADDR9                              0x22f4
#define UHA_CFG_PFM_FILTER_START_ADDR10                             0x22f8
#define UHA_CFG_PFM_FILTER_START_ADDR11                             0x22fc
#define UHA_CFG_PFM_FILTER_START_ADDR12                             0x2300
#define UHA_CFG_PFM_FILTER_START_ADDR13                             0x2304
#define UHA_CFG_PFM_FILTER_START_ADDR14                             0x2308
#define UHA_CFG_PFM_FILTER_START_ADDR15                             0x230c
#define UHA_CFG_PFM_FILTER_END_ADDR0                                0x2310
#define UHA_CFG_PFM_FILTER_END_ADDR1                                0x2314
#define UHA_CFG_PFM_FILTER_END_ADDR2                                0x2318
#define UHA_CFG_PFM_FILTER_END_ADDR3                                0x231c
#define UHA_CFG_PFM_FILTER_END_ADDR4                                0x2320
#define UHA_CFG_PFM_FILTER_END_ADDR5                                0x2324
#define UHA_CFG_PFM_FILTER_END_ADDR6                                0x2328
#define UHA_CFG_PFM_FILTER_END_ADDR7                                0x232c
#define UHA_CFG_PFM_FILTER_END_ADDR8                                0x2330
#define UHA_CFG_PFM_FILTER_END_ADDR9                                0x2334
#define UHA_CFG_PFM_FILTER_END_ADDR10                               0x2338
#define UHA_CFG_PFM_FILTER_END_ADDR11                               0x233c
#define UHA_CFG_PFM_FILTER_END_ADDR12                               0x2340
#define UHA_CFG_PFM_FILTER_END_ADDR13                               0x2344
#define UHA_CFG_PFM_FILTER_END_ADDR14                               0x2348
#define UHA_CFG_PFM_FILTER_END_ADDR15                               0x234c
#define UHA_CFG_PFM_FILTER_QOS0                                     0x2350
#define UHA_CFG_PFM_FILTER_QOS0_CFG2PMU_PFM_FILTER_QOS0_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS0_CFG2PMU_PFM_FILTER_QOS0_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS1                                     0x2354
#define UHA_CFG_PFM_FILTER_QOS1_CFG2PMU_PFM_FILTER_QOS1_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS1_CFG2PMU_PFM_FILTER_QOS1_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS2                                     0x2358
#define UHA_CFG_PFM_FILTER_QOS2_CFG2PMU_PFM_FILTER_QOS2_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS2_CFG2PMU_PFM_FILTER_QOS2_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS3                                     0x235c
#define UHA_CFG_PFM_FILTER_QOS3_CFG2PMU_PFM_FILTER_QOS3_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS3_CFG2PMU_PFM_FILTER_QOS3_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS4                                     0x2360
#define UHA_CFG_PFM_FILTER_QOS4_CFG2PMU_PFM_FILTER_QOS4_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS4_CFG2PMU_PFM_FILTER_QOS4_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS5                                     0x2364
#define UHA_CFG_PFM_FILTER_QOS5_CFG2PMU_PFM_FILTER_QOS5_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS5_CFG2PMU_PFM_FILTER_QOS5_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS6                                     0x2368
#define UHA_CFG_PFM_FILTER_QOS6_CFG2PMU_PFM_FILTER_QOS6_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS6_CFG2PMU_PFM_FILTER_QOS6_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS7                                     0x236c
#define UHA_CFG_PFM_FILTER_QOS7_CFG2PMU_PFM_FILTER_QOS7_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS7_CFG2PMU_PFM_FILTER_QOS7_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS8                                     0x2370
#define UHA_CFG_PFM_FILTER_QOS8_CFG2PMU_PFM_FILTER_QOS8_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS8_CFG2PMU_PFM_FILTER_QOS8_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS9                                     0x2374
#define UHA_CFG_PFM_FILTER_QOS9_CFG2PMU_PFM_FILTER_QOS9_SHIFT                                                    0
#define UHA_CFG_PFM_FILTER_QOS9_CFG2PMU_PFM_FILTER_QOS9_MASK                                                     0x00000007
#define UHA_CFG_PFM_FILTER_QOS10                                    0x2378
#define UHA_CFG_PFM_FILTER_QOS10_CFG2PMU_PFM_FILTER_QOS10_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS10_CFG2PMU_PFM_FILTER_QOS10_MASK                                                   0x00000007
#define UHA_CFG_PFM_FILTER_QOS11                                    0x237c
#define UHA_CFG_PFM_FILTER_QOS11_CFG2PMU_PFM_FILTER_QOS11_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS11_CFG2PMU_PFM_FILTER_QOS11_MASK                                                   0x00000007
#define UHA_CFG_PFM_FILTER_QOS12                                    0x2380
#define UHA_CFG_PFM_FILTER_QOS12_CFG2PMU_PFM_FILTER_QOS12_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS12_CFG2PMU_PFM_FILTER_QOS12_MASK                                                   0x00000007
#define UHA_CFG_PFM_FILTER_QOS13                                    0x2384
#define UHA_CFG_PFM_FILTER_QOS13_CFG2PMU_PFM_FILTER_QOS13_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS13_CFG2PMU_PFM_FILTER_QOS13_MASK                                                   0x00000007
#define UHA_CFG_PFM_FILTER_QOS14                                    0x2388
#define UHA_CFG_PFM_FILTER_QOS14_CFG2PMU_PFM_FILTER_QOS14_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS14_CFG2PMU_PFM_FILTER_QOS14_MASK                                                   0x00000007
#define UHA_CFG_PFM_FILTER_QOS15                                    0x238c
#define UHA_CFG_PFM_FILTER_QOS15_CFG2PMU_PFM_FILTER_QOS15_SHIFT                                                  0
#define UHA_CFG_PFM_FILTER_QOS15_CFG2PMU_PFM_FILTER_QOS15_MASK                                                   0x00000007
#define UHA_CFG_DRAMC_FILTER_EN                                     0x2390
#define UHA_CFG_DRAMC_FILTER_EN_CFG2PMU_DRAMC_FILTER_EN_SHIFT                                                    0
#define UHA_CFG_DRAMC_FILTER_EN_CFG2PMU_DRAMC_FILTER_EN_MASK                                                     0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT0                                   0x2394
#define UHA_CFG_DRAMC_FILTER_EVT0_CFG2PMU_DRAMC_FILTER_EVT0_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT0_CFG2PMU_DRAMC_FILTER_EVT0_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT1                                   0x2398
#define UHA_CFG_DRAMC_FILTER_EVT1_CFG2PMU_DRAMC_FILTER_EVT1_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT1_CFG2PMU_DRAMC_FILTER_EVT1_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT2                                   0x239c
#define UHA_CFG_DRAMC_FILTER_EVT2_CFG2PMU_DRAMC_FILTER_EVT2_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT2_CFG2PMU_DRAMC_FILTER_EVT2_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT3                                   0x23a0
#define UHA_CFG_DRAMC_FILTER_EVT3_CFG2PMU_DRAMC_FILTER_EVT3_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT3_CFG2PMU_DRAMC_FILTER_EVT3_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT4                                   0x23a4
#define UHA_CFG_DRAMC_FILTER_EVT4_CFG2PMU_DRAMC_FILTER_EVT4_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT4_CFG2PMU_DRAMC_FILTER_EVT4_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT5                                   0x23a8
#define UHA_CFG_DRAMC_FILTER_EVT5_CFG2PMU_DRAMC_FILTER_EVT5_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT5_CFG2PMU_DRAMC_FILTER_EVT5_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT6                                   0x23ac
#define UHA_CFG_DRAMC_FILTER_EVT6_CFG2PMU_DRAMC_FILTER_EVT6_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT6_CFG2PMU_DRAMC_FILTER_EVT6_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_EVT7                                   0x23b0
#define UHA_CFG_DRAMC_FILTER_EVT7_CFG2PMU_DRAMC_FILTER_EVT7_SHIFT                                                0
#define UHA_CFG_DRAMC_FILTER_EVT7_CFG2PMU_DRAMC_FILTER_EVT7_MASK                                                 0x000000ff
#define UHA_CFG_DRAMC_FILTER_CNT_MAP0                               0x23b4
#define UHA_CFG_DRAMC_FILTER_CNT_MAP1                               0x23b8
#define UHA_CFG_DRAMC_FILTER_CNT_MAP2                               0x23bc
#define UHA_CFG_DRAMC_FILTER_CNT_MAP3                               0x23c0
#define UHA_CFG_DRAMC_FILTER_CNT_MAP4                               0x23c4
#define UHA_CFG_DRAMC_FILTER_CNT_MAP5                               0x23c8
#define UHA_CFG_DRAMC_FILTER_CNT_MAP6                               0x23cc
#define UHA_CFG_DRAMC_FILTER_CNT_MAP7                               0x23d0
#define UHA_CFG_DB_FILTER_EN                                        0x23d4
#define UHA_CFG_DB_FILTER_EN_CFG2PMU_DB_FILTER_EN_SHIFT                                                          0
#define UHA_CFG_DB_FILTER_EN_CFG2PMU_DB_FILTER_EN_MASK                                                           0x000000ff
#define UHA_CFG_DB_FILTER_EVT0                                      0x23d8
#define UHA_CFG_DB_FILTER_EVT0_CFG2PMU_DB_FILTER_EVT0_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT0_CFG2PMU_DB_FILTER_EVT0_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT1                                      0x23dc
#define UHA_CFG_DB_FILTER_EVT1_CFG2PMU_DB_FILTER_EVT1_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT1_CFG2PMU_DB_FILTER_EVT1_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT2                                      0x23e0
#define UHA_CFG_DB_FILTER_EVT2_CFG2PMU_DB_FILTER_EVT2_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT2_CFG2PMU_DB_FILTER_EVT2_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT3                                      0x23e4
#define UHA_CFG_DB_FILTER_EVT3_CFG2PMU_DB_FILTER_EVT3_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT3_CFG2PMU_DB_FILTER_EVT3_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT4                                      0x23e8
#define UHA_CFG_DB_FILTER_EVT4_CFG2PMU_DB_FILTER_EVT4_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT4_CFG2PMU_DB_FILTER_EVT4_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT5                                      0x23ec
#define UHA_CFG_DB_FILTER_EVT5_CFG2PMU_DB_FILTER_EVT5_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT5_CFG2PMU_DB_FILTER_EVT5_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT6                                      0x23f0
#define UHA_CFG_DB_FILTER_EVT6_CFG2PMU_DB_FILTER_EVT6_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT6_CFG2PMU_DB_FILTER_EVT6_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_EVT7                                      0x23f4
#define UHA_CFG_DB_FILTER_EVT7_CFG2PMU_DB_FILTER_EVT7_SHIFT                                                      0
#define UHA_CFG_DB_FILTER_EVT7_CFG2PMU_DB_FILTER_EVT7_MASK                                                       0x0000000f
#define UHA_CFG_DB_FILTER_CNT_MAP0                                  0x23f8
#define UHA_CFG_DB_FILTER_CNT_MAP1                                  0x23fc
#define UHA_CFG_DB_FILTER_CNT_MAP2                                  0x2400
#define UHA_CFG_DB_FILTER_CNT_MAP3                                  0x2404
#define UHA_CFG_DB_FILTER_CNT_MAP4                                  0x2408
#define UHA_CFG_DB_FILTER_CNT_MAP5                                  0x240c
#define UHA_CFG_DB_FILTER_CNT_MAP6                                  0x2410
#define UHA_CFG_DB_FILTER_CNT_MAP7                                  0x2414
#define UHA_CFG_LP_FILTER_EN                                        0x2418
#define UHA_CFG_LP_FILTER_EN_CFG2PMU_LP_FILTER_EN_SHIFT                                                          0
#define UHA_CFG_LP_FILTER_EN_CFG2PMU_LP_FILTER_EN_MASK                                                           0x000003ff
#define UHA_CFG_LP_FILETR_EVT0                                      0x241c
#define UHA_CFG_LP_FILETR_EVT1                                      0x2420
#define UHA_CFG_LP_FILETR_EVT2                                      0x2424
#define UHA_CFG_LP_FILETR_EVT3                                      0x2428
#define UHA_CFG_LP_FILETR_EVT4                                      0x242c
#define UHA_CFG_LP_FILETR_EVT5                                      0x2430
#define UHA_CFG_LP_FILETR_EVT6                                      0x2434
#define UHA_CFG_LP_FILETR_EVT7                                      0x2438
#define UHA_CFG_LP_FILETR_EVT8                                      0x243c
#define UHA_CFG_LP_FILETR_EVT9                                      0x2440
#define UHA_CFG_LP_FILTER_CNT_MAP0                                  0x2444
#define UHA_CFG_LP_FILTER_CNT_MAP1                                  0x2448
#define UHA_CFG_LP_FILTER_CNT_MAP2                                  0x244c
#define UHA_CFG_LP_FILTER_CNT_MAP3                                  0x2450
#define UHA_CFG_LP_FILTER_CNT_MAP4                                  0x2454
#define UHA_CFG_LP_FILTER_CNT_MAP5                                  0x2458
#define UHA_CFG_LP_FILTER_CNT_MAP6                                  0x245c
#define UHA_CFG_LP_FILTER_CNT_MAP7                                  0x2460
#define UHA_CFG_LP_FILTER_CNT_MAP8                                  0x2464
#define UHA_CFG_LP_FILTER_CNT_MAP9                                  0x2468
#define UHA_CFG_CNT_LINK                                            0x246c
#define UHA_CFG_CNT_LINK_CFG2PMU_CNT_LINK_SHIFT                                                                  0
#define UHA_CFG_CNT_LINK_CFG2PMU_CNT_LINK_MASK                                                                   0x0000ffff
#define UHA_CFG_EVT_INTR_EN                                         0x2470
#define UHA_CFG_EVT_THR0                                            0x2474
#define UHA_CFG_EVT_THR1                                            0x2478
#define UHA_CFG_EVT_THR2                                            0x247c
#define UHA_CFG_EVT_THR3                                            0x2480
#define UHA_CFG_EVT_THR4                                            0x2484
#define UHA_CFG_EVT_THR5                                            0x2488
#define UHA_CFG_EVT_THR6                                            0x248c
#define UHA_CFG_EVT_THR7                                            0x2490
#define UHA_CFG_EVT_THR8                                            0x2494
#define UHA_CFG_EVT_THR9                                            0x2498
#define UHA_CFG_EVT_THR10                                           0x249c
#define UHA_CFG_EVT_THR11                                           0x24a0
#define UHA_CFG_EVT_THR12                                           0x24a4
#define UHA_CFG_EVT_THR13                                           0x24a8
#define UHA_CFG_EVT_THR14                                           0x24ac
#define UHA_CFG_EVT_THR15                                           0x24b0
#define UHA_CFG_EVT_THR16                                           0x24b4
#define UHA_CFG_EVT_THR17                                           0x24b8
#define UHA_CFG_EVT_THR18                                           0x24bc
#define UHA_CFG_EVT_THR19                                           0x24c0
#define UHA_CFG_EVT_THR20                                           0x24c4
#define UHA_CFG_EVT_THR21                                           0x24c8
#define UHA_CFG_EVT_THR22                                           0x24cc
#define UHA_CFG_EVT_THR23                                           0x24d0
#define UHA_CFG_EVT_THR24                                           0x24d4
#define UHA_CFG_EVT_THR25                                           0x24d8
#define UHA_CFG_EVT_THR26                                           0x24dc
#define UHA_CFG_EVT_THR27                                           0x24e0
#define UHA_CFG_EVT_THR28                                           0x24e4
#define UHA_CFG_EVT_THR29                                           0x24e8
#define UHA_CFG_EVT_THR30                                           0x24ec
#define UHA_CFG_EVT_THR31                                           0x24f0
#define UHA_CFG_TIMER_INTR_EN                                       0x24f4
#define UHA_CFG_TIMER_THR0                                          0x24f8
#define UHA_CFG_TIMER_THR1                                          0x24fc
#define UHA_CFG_TIMER_THR2                                          0x2500
#define UHA_CFG_TIMER_THR3                                          0x2504
#define UHA_CFG_TIMER_THR4                                          0x2508
#define UHA_CFG_TIMER_THR5                                          0x250c
#define UHA_CFG_TIMER_THR6                                          0x2510
#define UHA_CFG_TIMER_THR7                                          0x2514
#define UHA_CFG_TIMER_THR8                                          0x2518
#define UHA_CFG_TIMER_THR9                                          0x251c
#define UHA_CFG_TIMER_THR10                                         0x2520
#define UHA_CFG_TIMER_THR11                                         0x2524
#define UHA_CFG_TIMER_THR12                                         0x2528
#define UHA_CFG_TIMER_THR13                                         0x252c
#define UHA_CFG_TIMER_THR14                                         0x2530
#define UHA_CFG_TIMER_THR15                                         0x2534
#define UHA_CFG_TIMER_THR16                                         0x2538
#define UHA_CFG_TIMER_THR17                                         0x253c
#define UHA_CFG_TIMER_THR18                                         0x2540
#define UHA_CFG_TIMER_THR19                                         0x2544
#define UHA_CFG_TIMER_THR20                                         0x2548
#define UHA_CFG_TIMER_THR21                                         0x254c
#define UHA_CFG_TIMER_THR22                                         0x2550
#define UHA_CFG_TIMER_THR23                                         0x2554
#define UHA_CFG_TIMER_THR24                                         0x2558
#define UHA_CFG_TIMER_THR25                                         0x255c
#define UHA_CFG_TIMER_THR26                                         0x2560
#define UHA_CFG_TIMER_THR27                                         0x2564
#define UHA_CFG_TIMER_THR28                                         0x2568
#define UHA_CFG_TIMER_THR29                                         0x256c
#define UHA_CFG_TIMER_THR30                                         0x2570
#define UHA_CFG_TIMER_THR31                                         0x2574
#define UHA_CFG_TIMER_MODE                                          0x2578
#define UHA_CFG_EVT_CNT0                                            0x257c
#define UHA_CFG_EVT_CNT1                                            0x2580
#define UHA_CFG_EVT_CNT2                                            0x2584
#define UHA_CFG_EVT_CNT3                                            0x2588
#define UHA_CFG_EVT_CNT4                                            0x258c
#define UHA_CFG_EVT_CNT5                                            0x2590
#define UHA_CFG_EVT_CNT6                                            0x2594
#define UHA_CFG_EVT_CNT7                                            0x2598
#define UHA_CFG_EVT_CNT8                                            0x259c
#define UHA_CFG_EVT_CNT9                                            0x25a0
#define UHA_CFG_EVT_CNT10                                           0x25a4
#define UHA_CFG_EVT_CNT11                                           0x25a8
#define UHA_CFG_EVT_CNT12                                           0x25ac
#define UHA_CFG_EVT_CNT13                                           0x25b0
#define UHA_CFG_EVT_CNT14                                           0x25b4
#define UHA_CFG_EVT_CNT15                                           0x25b8
#define UHA_CFG_EVT_CNT16                                           0x25bc
#define UHA_CFG_EVT_CNT17                                           0x25c0
#define UHA_CFG_EVT_CNT18                                           0x25c4
#define UHA_CFG_EVT_CNT19                                           0x25c8
#define UHA_CFG_EVT_CNT20                                           0x25cc
#define UHA_CFG_EVT_CNT21                                           0x25d0
#define UHA_CFG_EVT_CNT22                                           0x25d4
#define UHA_CFG_EVT_CNT23                                           0x25d8
#define UHA_CFG_EVT_CNT24                                           0x25dc
#define UHA_CFG_EVT_CNT25                                           0x25e0
#define UHA_CFG_EVT_CNT26                                           0x25e4
#define UHA_CFG_EVT_CNT27                                           0x25e8
#define UHA_CFG_EVT_CNT28                                           0x25ec
#define UHA_CFG_EVT_CNT29                                           0x25f0
#define UHA_CFG_EVT_CNT30                                           0x25f4
#define UHA_CFG_EVT_CNT31                                           0x25f8
#define UHA_CFG_TIMER_CNT0                                          0x25fc
#define UHA_CFG_TIMER_CNT1                                          0x2600
#define UHA_CFG_TIMER_CNT2                                          0x2604
#define UHA_CFG_TIMER_CNT3                                          0x2608
#define UHA_CFG_TIMER_CNT4                                          0x260c
#define UHA_CFG_TIMER_CNT5                                          0x2610
#define UHA_CFG_TIMER_CNT6                                          0x2614
#define UHA_CFG_TIMER_CNT7                                          0x2618
#define UHA_CFG_TIMER_CNT8                                          0x261c
#define UHA_CFG_TIMER_CNT9                                          0x2620
#define UHA_CFG_TIMER_CNT10                                         0x2624
#define UHA_CFG_TIMER_CNT11                                         0x2628
#define UHA_CFG_TIMER_CNT12                                         0x262c
#define UHA_CFG_TIMER_CNT13                                         0x2630
#define UHA_CFG_TIMER_CNT14                                         0x2634
#define UHA_CFG_TIMER_CNT15                                         0x2638
#define UHA_CFG_TIMER_CNT16                                         0x263c
#define UHA_CFG_TIMER_CNT17                                         0x2640
#define UHA_CFG_TIMER_CNT18                                         0x2644
#define UHA_CFG_TIMER_CNT19                                         0x2648
#define UHA_CFG_TIMER_CNT20                                         0x264c
#define UHA_CFG_TIMER_CNT21                                         0x2650
#define UHA_CFG_TIMER_CNT22                                         0x2654
#define UHA_CFG_TIMER_CNT23                                         0x2658
#define UHA_CFG_TIMER_CNT24                                         0x265c
#define UHA_CFG_TIMER_CNT25                                         0x2660
#define UHA_CFG_TIMER_CNT26                                         0x2664
#define UHA_CFG_TIMER_CNT27                                         0x2668
#define UHA_CFG_TIMER_CNT28                                         0x266c
#define UHA_CFG_TIMER_CNT29                                         0x2670
#define UHA_CFG_TIMER_CNT30                                         0x2674
#define UHA_CFG_TIMER_CNT31                                         0x2678
#define UHA_CFG_EVT_INTR_STATE                                      0x267c
#define UHA_CFG_TIMER_INTR_STATE                                    0x2680
#define UHA_CFG_CNT_CLR_EN                                          0x2684
#define UHA_CFG_TIMER_CNT_START                                     0x2688
#define UHA_CFG_TIMER_CNT_END                                       0x268c
#define UHA_CFG_CNT_GLOBAL_EN                                       0x2690
#define UHA_CFG_CMO_DATA                                            0x5000
#define UHA_CFG_CFGCMO_STATE0                                       0x5004
#define UHA_CFG_CFGCMO_STATE1                                       0x5008
#define UHA_CFG_CFGCMO_STATE2                                       0x500c
#define UHA_CFG_CFGCMO_STATE3                                       0x5010
#define UHA_CFG_CMO_NS_ERR_INTR_EN                                  0x5014
#define UHA_CFG_CMO_NS_ERR_INTR_EN_CFG2CMO_NS_ERR_INTR_EN_SHIFT                                                  0
#define UHA_CFG_CMO_NS_ERR_INTR_EN_CFG2CMO_NS_ERR_INTR_EN_MASK                                                   0x00000001
#define UHA_CFG_INTERLEAVE_MODE                                     0x5018
#define UHA_CFG_INTERLEAVE_MODE_CFG2CMO_INTERLEAVE_MODE_SHIFT                                                    0
#define UHA_CFG_INTERLEAVE_MODE_CFG2CMO_INTERLEAVE_MODE_MASK                                                     0x00000003
#define UHA_CFG_ADDR_MODE                                           0x501c
#define UHA_CFG_ADDR_MODE_CFG2CMO_ADDR_MODE_SHIFT                                                                0
#define UHA_CFG_ADDR_MODE_CFG2CMO_ADDR_MODE_MASK                                                                 0x00000001
#define UHA_CFG_CFGCMO_QOS                                          0x5020
#define UHA_CFG_CFGCMO_QOS_CFG2CMO_CFGCMO_QOS_SHIFT                                                              0
#define UHA_CFG_CFGCMO_QOS_CFG2CMO_CFGCMO_QOS_MASK                                                               0x0000000f
#define UHA_CFG_VWDB_CMO_EN                                         0x5028
#define UHA_CFG_VWDB_CMO_EN_CFG2CMO_VWDBCMO_EN_SHIFT                                                             0
#define UHA_CFG_VWDB_CMO_EN_CFG2CMO_VWDBCMO_EN_MASK                                                              0x00000001
#define UHA_CFG_VWDB_CMO_FLUSH_SIZE                                 0x5034
#define UHA_CFG_VWDB_CMO_FLUSH_SIZE_CFG2CMO_VWDBCMO_FLUSH_SIZE_SHIFT                                             0
#define UHA_CFG_VWDB_CMO_FLUSH_SIZE_CFG2CMO_VWDBCMO_FLUSH_SIZE_MASK                                              0x00000001
#define UHA_CFG_VWDB_CMO_PARTID_BITMAP                              0x503c
#define UHA_CFG_GLITCH_FILTER_CFG                                   0x5040
#define UHA_CFG_GLITCH_FILTER_CFG_CFG2CMO_GLITCH_FILTER_SHIFT                                                    0
#define UHA_CFG_GLITCH_FILTER_CFG_CFG2CMO_GLITCH_FILTER_MASK                                                     0x00000007
#define UHA_CFG_TP_VWDB_CMO_FIFO_THR                                0x504c
#define UHA_CFG_TP_VWDB_CMO_FIFO_THR_CFG2CMO_TP_VWDBCMO_FIFO_THR_SHIFT                                           0
#define UHA_CFG_TP_VWDB_CMO_FIFO_THR_CFG2CMO_TP_VWDBCMO_FIFO_THR_MASK                                            0x0000001f
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT0                              0x5050
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT0_CFG2CMO_CFGCMO_URG_LVL_FC_TGT0_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT0_CFG2CMO_CFGCMO_URG_LVL_FC_TGT0_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT1                              0x5054
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT1_CFG2CMO_CFGCMO_URG_LVL_FC_TGT1_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT1_CFG2CMO_CFGCMO_URG_LVL_FC_TGT1_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT2                              0x5058
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT2_CFG2CMO_CFGCMO_URG_LVL_FC_TGT2_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT2_CFG2CMO_CFGCMO_URG_LVL_FC_TGT2_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT3                              0x505c
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT3_CFG2CMO_CFGCMO_URG_LVL_FC_TGT3_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT3_CFG2CMO_CFGCMO_URG_LVL_FC_TGT3_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT4                              0x5060
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT4_CFG2CMO_CFGCMO_URG_LVL_FC_TGT4_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT4_CFG2CMO_CFGCMO_URG_LVL_FC_TGT4_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT5                              0x5064
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT5_CFG2CMO_CFGCMO_URG_LVL_FC_TGT5_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT5_CFG2CMO_CFGCMO_URG_LVL_FC_TGT5_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT6                              0x5068
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT6_CFG2CMO_CFGCMO_URG_LVL_FC_TGT6_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT6_CFG2CMO_CFGCMO_URG_LVL_FC_TGT6_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT7                              0x506c
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT7_CFG2CMO_CFGCMO_URG_LVL_FC_TGT7_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_TGT7_CFG2CMO_CFGCMO_URG_LVL_FC_TGT7_MASK                                       0x000003ff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE0                            0x5070
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE0_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE0_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE0_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE0_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE1                            0x5074
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE1_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE1_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE1_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE1_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE2                            0x5078
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE2_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE2_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE2_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE2_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE3                            0x507c
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE3_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE3_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE3_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE3_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE4                            0x5080
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE4_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE4_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE4_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE4_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE5                            0x5084
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE5_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE5_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE5_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE5_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE6                            0x5088
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE6_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE6_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE6_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE6_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE7                            0x508c
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE7_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE7_SHIFT                                  0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SCALE7_CFG2CMO_CFGCMO_URG_LVL_FC_SCALE7_MASK                                   0x00000007
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT0                              0x5090
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT0_CFG2CMO_CFGCMO_URG_LVL_FC_SAT0_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT0_CFG2CMO_CFGCMO_URG_LVL_FC_SAT0_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT1                              0x5094
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT1_CFG2CMO_CFGCMO_URG_LVL_FC_SAT1_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT1_CFG2CMO_CFGCMO_URG_LVL_FC_SAT1_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT2                              0x5098
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT2_CFG2CMO_CFGCMO_URG_LVL_FC_SAT2_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT2_CFG2CMO_CFGCMO_URG_LVL_FC_SAT2_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT3                              0x509c
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT3_CFG2CMO_CFGCMO_URG_LVL_FC_SAT3_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT3_CFG2CMO_CFGCMO_URG_LVL_FC_SAT3_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT4                              0x50a0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT4_CFG2CMO_CFGCMO_URG_LVL_FC_SAT4_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT4_CFG2CMO_CFGCMO_URG_LVL_FC_SAT4_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT5                              0x50a4
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT5_CFG2CMO_CFGCMO_URG_LVL_FC_SAT5_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT5_CFG2CMO_CFGCMO_URG_LVL_FC_SAT5_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT6                              0x50a8
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT6_CFG2CMO_CFGCMO_URG_LVL_FC_SAT6_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT6_CFG2CMO_CFGCMO_URG_LVL_FC_SAT6_MASK                                       0x0000ffff
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT7                              0x50ac
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT7_CFG2CMO_CFGCMO_URG_LVL_FC_SAT7_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_SAT7_CFG2CMO_CFGCMO_URG_LVL_FC_SAT7_MASK                                       0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT0                            0x50b0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT0_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT0_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT0_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT0_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT1                            0x50b4
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT1_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT1_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT1_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT1_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT2                            0x50b8
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT2_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT2_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT2_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT2_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT3                            0x50bc
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT3_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT3_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT3_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT3_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT4                            0x50c0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT4_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT4_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT4_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT4_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT5                            0x50c4
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT5_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT5_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT5_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT5_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT6                            0x50c8
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT6_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT6_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT6_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT6_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT7                            0x50cc
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT7_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT7_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT7_CFG2CMO_VWDBCMO_URG_LVL_FC_TGT7_MASK                                    0x000003ff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE0                          0x50d0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE0_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE0_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE0_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE0_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE1                          0x50d4
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE1_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE1_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE1_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE1_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE2                          0x50d8
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE2_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE2_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE2_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE2_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE3                          0x50dc
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE3_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE3_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE3_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE3_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE4                          0x50e0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE4_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE4_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE4_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE4_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE5                          0x50e4
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE5_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE5_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE5_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE5_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE6                          0x50e8
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE6_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE6_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE6_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE6_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE7                          0x50ec
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE7_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE7_SHIFT                               0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SCALE7_CFG2CMO_VWDBCMO_URG_LVL_FC_SCALE7_MASK                                0x00000007
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT0                            0x50f0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT0_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT0_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT0_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT0_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT1                            0x50f4
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT1_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT1_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT1_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT1_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT2                            0x50f8
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT2_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT2_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT2_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT2_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT3                            0x50fc
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT3_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT3_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT3_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT3_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT4                            0x5100
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT4_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT4_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT4_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT4_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT5                            0x5104
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT5_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT5_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT5_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT5_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT6                            0x5108
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT6_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT6_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT6_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT6_MASK                                    0x0000ffff
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT7                            0x510c
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT7_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT7_SHIFT                                   0
#define UHA_CFG_VWDB_CMO_URG_LVL_FC_SAT7_CFG2CMO_VWDBCMO_URG_LVL_FC_SAT7_MASK                                    0x0000ffff
#define UHA_CFG_TP_VWDBCMO_FIFO_FC_EN                               0x5118
#define UHA_CFG_TP_VWDBCMO_FIFO_FC_EN_CFG2CMO_TP_VWDBCMO_FIFO_FC_EN_SHIFT                                        0
#define UHA_CFG_TP_VWDBCMO_FIFO_FC_EN_CFG2CMO_TP_VWDBCMO_FIFO_FC_EN_MASK                                         0x00000001
#define UHA_CFG_CFGCMO_URG_LVL_FC_EN                                0x511c
#define UHA_CFG_CFGCMO_URG_LVL_FC_EN_CFG2CMO_CFGCMO_URG_LVL_FC_EN_SHIFT                                          0
#define UHA_CFG_CFGCMO_URG_LVL_FC_EN_CFG2CMO_CFGCMO_URG_LVL_FC_EN_MASK                                           0x00000003
#define UHA_CFG_VWDBCMO_URG_LVL_FC_EN                               0x5120
#define UHA_CFG_VWDBCMO_URG_LVL_FC_EN_CFG2CMO_VWDBCMO_URG_LVL_FC_EN_SHIFT                                        0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_EN_CFG2CMO_VWDBCMO_URG_LVL_FC_EN_MASK                                         0x00000003
#define UHA_CFG_CFGCMO_INTR_CLR                                     0x5128
#define UHA_CFG_CFGCMO_INTR_CLR_CFG2CMO_ERR_INTR_CLR_SHIFT                                                       0
#define UHA_CFG_CFGCMO_INTR_CLR_CFG2CMO_DONE_INTR_CLR_SHIFT                                                      16
#define UHA_CFG_VWDBCMO_QOS_L                                       0x512c
#define UHA_CFG_VWDBCMO_QOS_L_CFG2CMO_VWDBCMO_QOS_LOW_SHIFT                                                      0
#define UHA_CFG_VWDBCMO_QOS_L_CFG2CMO_VWDBCMO_QOS_LOW_MASK                                                       0x00000007
#define UHA_CFG_VWDBCMO_QOS_H                                       0x5130
#define UHA_CFG_VWDBCMO_QOS_H_CFG2CMO_VWDBCMO_QOS_HIGH_SHIFT                                                     0
#define UHA_CFG_VWDBCMO_QOS_H_CFG2CMO_VWDBCMO_QOS_HIGH_MASK                                                      0x00000007
#define UHA_CFG_VWDBCMO_STATIC_FC_EN                                0x5134
#define UHA_CFG_VWDBCMO_STATIC_FC_EN_CFG2CMO_VWDBCMO_STATIC_FC_EN_SHIFT                                          0
#define UHA_CFG_VWDBCMO_STATIC_FC_EN_CFG2CMO_VWDBCMO_STATIC_FC_EN_MASK                                           0x00000003
#define UHA_CFG_CFGCMO_STATIC_FC_EN                                 0x5138
#define UHA_CFG_CFGCMO_STATIC_FC_EN_CFG2CMO_CFGCMO_STATIC_FC_EN_SHIFT                                            0
#define UHA_CFG_CFGCMO_STATIC_FC_EN_CFG2CMO_CFGCMO_STATIC_FC_EN_MASK                                             0x00000003
#define UHA_CFG_VWDBCMO_STATIC_FC_TGT                               0x513c
#define UHA_CFG_VWDBCMO_STATIC_FC_TGT_CFG2CMO_VWDBCMO_STATIC_FC_TGT_SHIFT                                        0
#define UHA_CFG_VWDBCMO_STATIC_FC_TGT_CFG2CMO_VWDBCMO_STATIC_FC_TGT_MASK                                         0x000003ff
#define UHA_CFG_CFGCMO_STATIC_FC_TGT                                0x5140
#define UHA_CFG_CFGCMO_STATIC_FC_TGT_CFG2CMO_CFGCMO_STATIC_FC_TGT_SHIFT                                          0
#define UHA_CFG_CFGCMO_STATIC_FC_TGT_CFG2CMO_CFGCMO_STATIC_FC_TGT_MASK                                           0x000003ff
#define UHA_CFG_CFGCMO_STATIC_FC_SAT                                0x5144
#define UHA_CFG_CFGCMO_STATIC_FC_SAT_CFG2CMO_CFGCMO_STATIC_FC_SAT_SHIFT                                          0
#define UHA_CFG_CFGCMO_STATIC_FC_SAT_CFG2CMO_CFGCMO_STATIC_FC_SAT_MASK                                           0x0000ffff
#define UHA_CFG_VWDBCMO_STATIC_FC_SAT                               0x5148
#define UHA_CFG_VWDBCMO_STATIC_FC_SAT_CFG2CMO_VWDBCMO_STATIC_FC_SAT_SHIFT                                        0
#define UHA_CFG_VWDBCMO_STATIC_FC_SAT_CFG2CMO_VWDBCMO_STATIC_FC_SAT_MASK                                         0x0000ffff
#define UHA_CFG_CFGCMO_STATIC_FC_SCALE                              0x514c
#define UHA_CFG_CFGCMO_STATIC_FC_SCALE_CFG2CMO_CFGCMO_STATIC_FC_SCALE_SHIFT                                      0
#define UHA_CFG_CFGCMO_STATIC_FC_SCALE_CFG2CMO_CFGCMO_STATIC_FC_SCALE_MASK                                       0x00000007
#define UHA_CFG_VWDBCMO_STATIC_FC_SCALE                             0x5150
#define UHA_CFG_VWDBCMO_STATIC_FC_SCALE_CFG2CMO_VWDB_STATIC_FC_SCALE_SHIFT                                       0
#define UHA_CFG_VWDBCMO_STATIC_FC_SCALE_CFG2CMO_VWDB_STATIC_FC_SCALE_MASK                                        0x00000007
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST0                             0x515c
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST0_CFG2CMO_VWDBCMO_URG_LVL_FC_OST0_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST0_CFG2CMO_VWDBCMO_URG_LVL_FC_OST0_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST1                             0x5160
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST1_CFG2CMO_VWDBCMO_URG_LVL_FC_OST1_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST1_CFG2CMO_VWDBCMO_URG_LVL_FC_OST1_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST2                             0x5164
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST2_CFG2CMO_VWDBCMO_URG_LVL_FC_OST2_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST2_CFG2CMO_VWDBCMO_URG_LVL_FC_OST2_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST3                             0x5168
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST3_CFG2CMO_VWDBCMO_URG_LVL_FC_OST3_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST3_CFG2CMO_VWDBCMO_URG_LVL_FC_OST3_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST4                             0x516c
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST4_CFG2CMO_VWDBCMO_URG_LVL_FC_OST4_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST4_CFG2CMO_VWDBCMO_URG_LVL_FC_OST4_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST5                             0x5170
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST5_CFG2CMO_VWDBCMO_URG_LVL_FC_OST5_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST5_CFG2CMO_VWDBCMO_URG_LVL_FC_OST5_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST6                             0x5174
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST6_CFG2CMO_VWDBCMO_URG_LVL_FC_OST6_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST6_CFG2CMO_VWDBCMO_URG_LVL_FC_OST6_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST7                             0x5178
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST7_CFG2CMO_VWDBCMO_URG_LVL_FC_OST7_SHIFT                                    0
#define UHA_CFG_VWDBCMO_URG_LVL_FC_OST7_CFG2CMO_VWDBCMO_URG_LVL_FC_OST7_MASK                                     0x0000001f
#define UHA_CFG_VWDBCMO_STATIC_FC_OST                               0x517c
#define UHA_CFG_VWDBCMO_STATIC_FC_OST_CFG2CMO_VWDBCMO_STATIC_FC_OST_SHIFT                                        0
#define UHA_CFG_VWDBCMO_STATIC_FC_OST_CFG2CMO_VWDBCMO_STATIC_FC_OST_MASK                                         0x0000001f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST0                              0x5180
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST0_CFG2CMO_CFGCMO_URG_LVL_FC_OST0_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST0_CFG2CMO_CFGCMO_URG_LVL_FC_OST0_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST1                              0x5184
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST1_CFG2CMO_CFGCMO_URG_LVL_FC_OST1_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST1_CFG2CMO_CFGCMO_URG_LVL_FC_OST1_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST2                              0x5188
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST2_CFG2CMO_CFGCMO_URG_LVL_FC_OST2_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST2_CFG2CMO_CFGCMO_URG_LVL_FC_OST2_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST3                              0x518c
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST3_CFG2CMO_CFGCMO_URG_LVL_FC_OST3_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST3_CFG2CMO_CFGCMO_URG_LVL_FC_OST3_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST4                              0x5190
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST4_CFG2CMO_CFGCMO_URG_LVL_FC_OST4_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST4_CFG2CMO_CFGCMO_URG_LVL_FC_OST4_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST5                              0x5194
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST5_CFG2CMO_CFGCMO_URG_LVL_FC_OST5_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST5_CFG2CMO_CFGCMO_URG_LVL_FC_OST5_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST6                              0x5198
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST6_CFG2CMO_CFGCMO_URG_LVL_FC_OST6_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST6_CFG2CMO_CFGCMO_URG_LVL_FC_OST6_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST7                              0x519c
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST7_CFG2CMO_CFGCMO_URG_LVL_FC_OST7_SHIFT                                      0
#define UHA_CFG_CFGCMO_URG_LVL_FC_OST7_CFG2CMO_CFGCMO_URG_LVL_FC_OST7_MASK                                       0x0000000f
#define UHA_CFG_CFGCMO_STATIC_FC_OST                                0x51a0
#define UHA_CFG_CFGCMO_STATIC_FC_OST_CFG2CMO_CFGCMO_STATIC_FC_OST_SHIFT                                          0
#define UHA_CFG_CFGCMO_STATIC_FC_OST_CFG2CMO_CFGCMO_STATIC_FC_OST_MASK                                           0x0000000f
#define UHA_CFG_CFGCMO_TEST_MODE                                    0x51a4
#define UHA_CFG_CFGCMO_TEST_MODE_CFG2CMO_CFGCMO_TEST_MODE_SHIFT                                                  0
#define UHA_CFG_CFGCMO_TEST_MODE_CFG2CMO_CFGCMO_TEST_MODE_MASK                                                   0x00000001
#define UHA_CFG_CFGCMO_TEST_IDX                                     0x51a8
#define UHA_CFG_CFGCMO_TEST_IDX_CFG2CMO_CFGCMO_TEST_IDX_SHIFT                                                    0
#define UHA_CFG_CFGCMO_TEST_IDX_CFG2CMO_CFGCMO_TEST_IDX_MASK                                                     0x00001fff
#define UHA_CFG_CFGCMO_TEST_WAY                                     0x51ac
#define UHA_CFG_DBG_GLOBAL_EN                                       0x7000
#define UHA_CFG_DBG_GLOBAL_EN_DBG_GLOBAL_EN_SHIFT                                                                0
#define UHA_CFG_DBG_GLOBAL_EN_DBG_GLOBAL_EN_MASK                                                                 0x00000001
#define UHA_CFG_DBG_CTL                                             0x7004
#define UHA_CFG_DBG_CTL_DBG_CHUNK_SEL_SHIFT                                                                      0
#define UHA_CFG_DBG_CTL_DBG_CHUNK_SEL_MASK                                                                       0x0000001f
#define UHA_CFG_DBG_CTL_DBG_WAY_SHIFT                                                                            5
#define UHA_CFG_DBG_CTL_DBG_WAY_MASK                                                                             0x000003e0
#define UHA_CFG_DBG_CTL_DBG_INDEX_SHIFT                                                                          10
#define UHA_CFG_DBG_CTL_DBG_INDEX_MASK                                                                           0x007ffc00
#define UHA_CFG_DBG_CTL_DBG_SLICE_ID_SHIFT                                                                       23
#define UHA_CFG_DBG_CTL_DBG_SLICE_ID_MASK                                                                        0x01800000
#define UHA_CFG_DBG_START_EN                                        0x7008
#define UHA_CFG_DBG_START_EN_DBG_START_EN_SHIFT                                                                  0
#define UHA_CFG_DBG_DMEM_DATA0                                      0x700c
#define UHA_CFG_DBG_DMEM_DATA1                                      0x7010
#define UHA_CFG_DBG_TMEM_DATA0                                      0x7014
#define UHA_CFG_DBG_TMEM_DATA1                                      0x7018
#define UHA_CFG_DBG_DONE                                            0x701c
#define UHA_CFG_DBG_DONE_DBG_DONE_SHIFT                                                                          0
#define UHA_CFG_DBG_DONE_DBG_DONE_MASK                                                                           0x00000001
#define UHA_CFG_DBG_ERR                                             0x7020
#define UHA_CFG_DBG_ERR_DBG_COMP_ERR_SHIFT                                                                       0
#define UHA_CFG_DBG_ERR_DBG_COMP_ERR_MASK                                                                        0x00000001
#define UHA_CFG_DBG_ERR_DBG_SD_ERR_SHIFT                                                                         1
#define UHA_CFG_DBG_ERR_DBG_SD_ERR_MASK                                                                          0x00000002
#define UHA_CFG_DBG_ERR_CLR                                         0x7024
#define UHA_CFG_DBG_ERR_CLR_DBG_ERR_CLR_SHIFT                                                                    0
#define UHA_CFG_M_SLICE_ID_CFG                                      0x7028
#define UHA_CFG_M_SLICE_ID_CFG_SLICE_ID_SHIFT                                                                    0
#define UHA_CFG_M_SLICE_ID_CFG_SLICE_ID_MASK                                                                     0x00000003
#define UHA_CFG_M_CFG_HASH                                          0x8000
#define UHA_CFG_M_CFG_HASH_HASH_ENABLE_SHIFT                                                                     0
#define UHA_CFG_M_CFG_HASH_HASH_ENABLE_MASK                                                                      0x00000001
#define UHA_CFG_M_CFG_HASH_DDR_MODE_SHIFT                                                                        4
#define UHA_CFG_M_CFG_HASH_DDR_MODE_MASK                                                                         0x00000010
#define UHA_CFG_M_ADDRMAP1                                          0x8004
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_RANK_BIT0_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_RANK_BIT0_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_SC_BIT0_SHIFT                                                                 5
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_SC_BIT0_MASK                                                                  0x000003e0
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_CHANNEL_BIT0_SHIFT                                                            10
#define UHA_CFG_M_ADDRMAP1_ADDRMAP_CHANNEL_BIT0_MASK                                                             0x00007c00
#define UHA_CFG_M_ADDRMAP3                                          0x8008
#define UHA_CFG_M_ADDRMAP3_ADDRMAP_BANK_BIT0_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP3_ADDRMAP_BANK_BIT0_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP3_ADDRMAP_BANK_BIT1_SHIFT                                                               8
#define UHA_CFG_M_ADDRMAP3_ADDRMAP_BANK_BIT1_MASK                                                                0x00001f00
#define UHA_CFG_M_ADDRMAP4                                          0x800c
#define UHA_CFG_M_ADDRMAP4_ADDRMAP_BG_BIT0_SHIFT                                                                 0
#define UHA_CFG_M_ADDRMAP4_ADDRMAP_BG_BIT0_MASK                                                                  0x0000001f
#define UHA_CFG_M_ADDRMAP4_ADDRMAP_BG_BIT1_SHIFT                                                                 8
#define UHA_CFG_M_ADDRMAP4_ADDRMAP_BG_BIT1_MASK                                                                  0x00001f00
#define UHA_CFG_M_ADDRMAP5                                          0x8010
#define UHA_CFG_M_ADDRMAP5_ADDRMAP_COL_BIT5_SHIFT                                                                0
#define UHA_CFG_M_ADDRMAP5_ADDRMAP_COL_BIT5_MASK                                                                 0x0000001f
#define UHA_CFG_M_ADDRMAP5_ADDRMAP_COL_BIT6_SHIFT                                                                8
#define UHA_CFG_M_ADDRMAP5_ADDRMAP_COL_BIT6_MASK                                                                 0x00001f00
#define UHA_CFG_M_ADDRMAP6                                          0x8014
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT1_SHIFT                                                                0
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT1_MASK                                                                 0x0000001f
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT2_SHIFT                                                                8
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT2_MASK                                                                 0x00001f00
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT3_SHIFT                                                                16
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT3_MASK                                                                 0x001f0000
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT4_SHIFT                                                                24
#define UHA_CFG_M_ADDRMAP6_ADDRMAP_COL_BIT4_MASK                                                                 0x1f000000
#define UHA_CFG_M_ADDRMAP7                                          0x8018
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT14_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT14_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT15_SHIFT                                                               8
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT15_MASK                                                                0x00001f00
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT16_SHIFT                                                               16
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT16_MASK                                                                0x001f0000
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT17_SHIFT                                                               24
#define UHA_CFG_M_ADDRMAP7_ADDRMAP_ROW_BIT17_MASK                                                                0x1f000000
#define UHA_CFG_M_ADDRMAP8                                          0x801c
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT10_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT10_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT11_SHIFT                                                               8
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT11_MASK                                                                0x00001f00
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT12_SHIFT                                                               16
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT12_MASK                                                                0x001f0000
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT13_SHIFT                                                               24
#define UHA_CFG_M_ADDRMAP8_ADDRMAP_ROW_BIT13_MASK                                                                0x1f000000
#define UHA_CFG_M_ADDRMAP9                                          0x8020
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT6_SHIFT                                                                0
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT6_MASK                                                                 0x0000001f
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT7_SHIFT                                                                8
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT7_MASK                                                                 0x00001f00
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT8_SHIFT                                                                16
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT8_MASK                                                                 0x001f0000
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT9_SHIFT                                                                24
#define UHA_CFG_M_ADDRMAP9_ADDRMAP_ROW_BIT9_MASK                                                                 0x1f000000
#define UHA_CFG_M_ADDRMAP10                                         0x8024
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT2_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT2_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT3_SHIFT                                                               8
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT3_MASK                                                                0x00001f00
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT4_SHIFT                                                               16
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT4_MASK                                                                0x001f0000
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT5_SHIFT                                                               24
#define UHA_CFG_M_ADDRMAP10_ADDRMAP_ROW_BIT5_MASK                                                                0x1f000000
#define UHA_CFG_M_ADDRMAP11                                         0x8028
#define UHA_CFG_M_ADDRMAP11_ADDRMAP_ROW_BIT0_SHIFT                                                               0
#define UHA_CFG_M_ADDRMAP11_ADDRMAP_ROW_BIT0_MASK                                                                0x0000001f
#define UHA_CFG_M_ADDRMAP11_ADDRMAP_ROW_BIT1_SHIFT                                                               8
#define UHA_CFG_M_ADDRMAP11_ADDRMAP_ROW_BIT1_MASK                                                                0x00001f00
#define UHA_CFG_M_COL5_HASH_SRC_SEL                                 0x802c
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL2_TO_COL5_HASH_EN_SHIFT                                                   0
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL2_TO_COL5_HASH_EN_MASK                                                    0x00000001
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL3_TO_COL5_HASH_EN_SHIFT                                                   1
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL3_TO_COL5_HASH_EN_MASK                                                    0x00000002
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL4_TO_COL5_HASH_EN_SHIFT                                                   2
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL4_TO_COL5_HASH_EN_MASK                                                    0x00000004
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL5_TO_COL5_HASH_EN_SHIFT                                                   3
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL5_TO_COL5_HASH_EN_MASK                                                    0x00000008
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL6_TO_COL5_HASH_EN_SHIFT                                                   4
#define UHA_CFG_M_COL5_HASH_SRC_SEL_COL6_TO_COL5_HASH_EN_MASK                                                    0x00000010
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW0_TO_COL5_HASH_EN_SHIFT                                                   5
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW0_TO_COL5_HASH_EN_MASK                                                    0x00000020
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW1_TO_COL5_HASH_EN_SHIFT                                                   6
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW1_TO_COL5_HASH_EN_MASK                                                    0x00000040
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW2_TO_COL5_HASH_EN_SHIFT                                                   7
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW2_TO_COL5_HASH_EN_MASK                                                    0x00000080
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW3_TO_COL5_HASH_EN_SHIFT                                                   8
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW3_TO_COL5_HASH_EN_MASK                                                    0x00000100
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW4_TO_COL5_HASH_EN_SHIFT                                                   9
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW4_TO_COL5_HASH_EN_MASK                                                    0x00000200
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW5_TO_COL5_HASH_EN_SHIFT                                                   10
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW5_TO_COL5_HASH_EN_MASK                                                    0x00000400
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW6_TO_COL5_HASH_EN_SHIFT                                                   11
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW6_TO_COL5_HASH_EN_MASK                                                    0x00000800
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW7_TO_COL5_HASH_EN_SHIFT                                                   12
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW7_TO_COL5_HASH_EN_MASK                                                    0x00001000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW8_TO_COL5_HASH_EN_SHIFT                                                   13
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW8_TO_COL5_HASH_EN_MASK                                                    0x00002000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW9_TO_COL5_HASH_EN_SHIFT                                                   14
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW9_TO_COL5_HASH_EN_MASK                                                    0x00004000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW10_TO_COL5_HASH_EN_SHIFT                                                  15
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW10_TO_COL5_HASH_EN_MASK                                                   0x00008000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW11_TO_COL5_HASH_EN_SHIFT                                                  16
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW11_TO_COL5_HASH_EN_MASK                                                   0x00010000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW12_TO_COL5_HASH_EN_SHIFT                                                  17
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW12_TO_COL5_HASH_EN_MASK                                                   0x00020000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW13_TO_COL5_HASH_EN_SHIFT                                                  18
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW13_TO_COL5_HASH_EN_MASK                                                   0x00040000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW14_TO_COL5_HASH_EN_SHIFT                                                  19
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW14_TO_COL5_HASH_EN_MASK                                                   0x00080000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW15_TO_COL5_HASH_EN_SHIFT                                                  20
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW15_TO_COL5_HASH_EN_MASK                                                   0x00100000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW16_TO_COL5_HASH_EN_SHIFT                                                  21
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW16_TO_COL5_HASH_EN_MASK                                                   0x00200000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW17_TO_COL5_HASH_EN_SHIFT                                                  22
#define UHA_CFG_M_COL5_HASH_SRC_SEL_ROW17_TO_COL5_HASH_EN_MASK                                                   0x00400000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BA0_TO_COL5_HASH_EN_SHIFT                                                    23
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BA0_TO_COL5_HASH_EN_MASK                                                     0x00800000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BA1_TO_COL5_HASH_EN_SHIFT                                                    24
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BA1_TO_COL5_HASH_EN_MASK                                                     0x01000000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BG0_TO_COL5_HASH_EN_SHIFT                                                    25
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BG0_TO_COL5_HASH_EN_MASK                                                     0x02000000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BG1_TO_COL5_HASH_EN_SHIFT                                                    26
#define UHA_CFG_M_COL5_HASH_SRC_SEL_BG1_TO_COL5_HASH_EN_MASK                                                     0x04000000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_SC_TO_COL5_HASH_EN_SHIFT                                                     27
#define UHA_CFG_M_COL5_HASH_SRC_SEL_SC_TO_COL5_HASH_EN_MASK                                                      0x08000000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_CS_TO_COL5_HASH_EN_SHIFT                                                     28
#define UHA_CFG_M_COL5_HASH_SRC_SEL_CS_TO_COL5_HASH_EN_MASK                                                      0x10000000
#define UHA_CFG_M_COL5_HASH_SRC_SEL_CHANNEL_TO_COL5_HASH_EN_SHIFT                                                29
#define UHA_CFG_M_COL5_HASH_SRC_SEL_CHANNEL_TO_COL5_HASH_EN_MASK                                                 0x20000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL                                 0x8030
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL2_TO_COL4_HASH_EN_SHIFT                                                   0
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL2_TO_COL4_HASH_EN_MASK                                                    0x00000001
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL3_TO_COL4_HASH_EN_SHIFT                                                   1
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL3_TO_COL4_HASH_EN_MASK                                                    0x00000002
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL4_TO_COL4_HASH_EN_SHIFT                                                   2
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL4_TO_COL4_HASH_EN_MASK                                                    0x00000004
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL5_TO_COL4_HASH_EN_SHIFT                                                   3
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL5_TO_COL4_HASH_EN_MASK                                                    0x00000008
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL6_TO_COL4_HASH_EN_SHIFT                                                   4
#define UHA_CFG_M_COL4_HASH_SRC_SEL_COL6_TO_COL4_HASH_EN_MASK                                                    0x00000010
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW0_TO_COL4_HASH_EN_SHIFT                                                   5
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW0_TO_COL4_HASH_EN_MASK                                                    0x00000020
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW1_TO_COL4_HASH_EN_SHIFT                                                   6
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW1_TO_COL4_HASH_EN_MASK                                                    0x00000040
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW2_TO_COL4_HASH_EN_SHIFT                                                   7
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW2_TO_COL4_HASH_EN_MASK                                                    0x00000080
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW3_TO_COL4_HASH_EN_SHIFT                                                   8
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW3_TO_COL4_HASH_EN_MASK                                                    0x00000100
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW4_TO_COL4_HASH_EN_SHIFT                                                   9
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW4_TO_COL4_HASH_EN_MASK                                                    0x00000200
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW5_TO_COL4_HASH_EN_SHIFT                                                   10
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW5_TO_COL4_HASH_EN_MASK                                                    0x00000400
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW6_TO_COL4_HASH_EN_SHIFT                                                   11
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW6_TO_COL4_HASH_EN_MASK                                                    0x00000800
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW7_TO_COL4_HASH_EN_SHIFT                                                   12
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW7_TO_COL4_HASH_EN_MASK                                                    0x00001000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW8_TO_COL4_HASH_EN_SHIFT                                                   13
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW8_TO_COL4_HASH_EN_MASK                                                    0x00002000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW9_TO_COL4_HASH_EN_SHIFT                                                   14
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW9_TO_COL4_HASH_EN_MASK                                                    0x00004000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW10_TO_COL4_HASH_EN_SHIFT                                                  15
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW10_TO_COL4_HASH_EN_MASK                                                   0x00008000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW11_TO_COL4_HASH_EN_SHIFT                                                  16
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW11_TO_COL4_HASH_EN_MASK                                                   0x00010000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW12_TO_COL4_HASH_EN_SHIFT                                                  17
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW12_TO_COL4_HASH_EN_MASK                                                   0x00020000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW13_TO_COL4_HASH_EN_SHIFT                                                  18
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW13_TO_COL4_HASH_EN_MASK                                                   0x00040000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW14_TO_COL4_HASH_EN_SHIFT                                                  19
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW14_TO_COL4_HASH_EN_MASK                                                   0x00080000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW15_TO_COL4_HASH_EN_SHIFT                                                  20
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW15_TO_COL4_HASH_EN_MASK                                                   0x00100000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW16_TO_COL4_HASH_EN_SHIFT                                                  21
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW16_TO_COL4_HASH_EN_MASK                                                   0x00200000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW17_TO_COL4_HASH_EN_SHIFT                                                  22
#define UHA_CFG_M_COL4_HASH_SRC_SEL_ROW17_TO_COL4_HASH_EN_MASK                                                   0x00400000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BA0_TO_COL4_HASH_EN_SHIFT                                                    23
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BA0_TO_COL4_HASH_EN_MASK                                                     0x00800000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BA1_TO_COL4_HASH_EN_SHIFT                                                    24
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BA1_TO_COL4_HASH_EN_MASK                                                     0x01000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BG0_TO_COL4_HASH_EN_SHIFT                                                    25
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BG0_TO_COL4_HASH_EN_MASK                                                     0x02000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BG1_TO_COL4_HASH_EN_SHIFT                                                    26
#define UHA_CFG_M_COL4_HASH_SRC_SEL_BG1_TO_COL4_HASH_EN_MASK                                                     0x04000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_SC_TO_COL4_HASH_EN_SHIFT                                                     27
#define UHA_CFG_M_COL4_HASH_SRC_SEL_SC_TO_COL4_HASH_EN_MASK                                                      0x08000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_CS_TO_COL4_HASH_EN_SHIFT                                                     28
#define UHA_CFG_M_COL4_HASH_SRC_SEL_CS_TO_COL4_HASH_EN_MASK                                                      0x10000000
#define UHA_CFG_M_COL4_HASH_SRC_SEL_CHANNEL_TO_COL4_HASH_EN_SHIFT                                                29
#define UHA_CFG_M_COL4_HASH_SRC_SEL_CHANNEL_TO_COL4_HASH_EN_MASK                                                 0x20000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL                                 0x8034
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL2_TO_COL3_HASH_EN_SHIFT                                                   0
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL2_TO_COL3_HASH_EN_MASK                                                    0x00000001
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL3_TO_COL3_HASH_EN_SHIFT                                                   1
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL3_TO_COL3_HASH_EN_MASK                                                    0x00000002
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL4_TO_COL3_HASH_EN_SHIFT                                                   2
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL4_TO_COL3_HASH_EN_MASK                                                    0x00000004
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL5_TO_COL3_HASH_EN_SHIFT                                                   3
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL5_TO_COL3_HASH_EN_MASK                                                    0x00000008
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL6_TO_COL3_HASH_EN_SHIFT                                                   4
#define UHA_CFG_M_COL3_HASH_SRC_SEL_COL6_TO_COL3_HASH_EN_MASK                                                    0x00000010
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW0_TO_COL3_HASH_EN_SHIFT                                                   5
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW0_TO_COL3_HASH_EN_MASK                                                    0x00000020
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW1_TO_COL3_HASH_EN_SHIFT                                                   6
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW1_TO_COL3_HASH_EN_MASK                                                    0x00000040
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW2_TO_COL3_HASH_EN_SHIFT                                                   7
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW2_TO_COL3_HASH_EN_MASK                                                    0x00000080
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW3_TO_COL3_HASH_EN_SHIFT                                                   8
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW3_TO_COL3_HASH_EN_MASK                                                    0x00000100
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW4_TO_COL3_HASH_EN_SHIFT                                                   9
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW4_TO_COL3_HASH_EN_MASK                                                    0x00000200
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW5_TO_COL3_HASH_EN_SHIFT                                                   10
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW5_TO_COL3_HASH_EN_MASK                                                    0x00000400
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW6_TO_COL3_HASH_EN_SHIFT                                                   11
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW6_TO_COL3_HASH_EN_MASK                                                    0x00000800
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW7_TO_COL3_HASH_EN_SHIFT                                                   12
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW7_TO_COL3_HASH_EN_MASK                                                    0x00001000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW8_TO_COL3_HASH_EN_SHIFT                                                   13
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW8_TO_COL3_HASH_EN_MASK                                                    0x00002000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW9_TO_COL3_HASH_EN_SHIFT                                                   14
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW9_TO_COL3_HASH_EN_MASK                                                    0x00004000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW10_TO_COL3_HASH_EN_SHIFT                                                  15
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW10_TO_COL3_HASH_EN_MASK                                                   0x00008000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW11_TO_COL3_HASH_EN_SHIFT                                                  16
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW11_TO_COL3_HASH_EN_MASK                                                   0x00010000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW12_TO_COL3_HASH_EN_SHIFT                                                  17
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW12_TO_COL3_HASH_EN_MASK                                                   0x00020000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW13_TO_COL3_HASH_EN_SHIFT                                                  18
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW13_TO_COL3_HASH_EN_MASK                                                   0x00040000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW14_TO_COL3_HASH_EN_SHIFT                                                  19
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW14_TO_COL3_HASH_EN_MASK                                                   0x00080000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW15_TO_COL3_HASH_EN_SHIFT                                                  20
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW15_TO_COL3_HASH_EN_MASK                                                   0x00100000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW16_TO_COL3_HASH_EN_SHIFT                                                  21
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW16_TO_COL3_HASH_EN_MASK                                                   0x00200000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW17_TO_COL3_HASH_EN_SHIFT                                                  22
#define UHA_CFG_M_COL3_HASH_SRC_SEL_ROW17_TO_COL3_HASH_EN_MASK                                                   0x00400000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BA0_TO_COL3_HASH_EN_SHIFT                                                    23
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BA0_TO_COL3_HASH_EN_MASK                                                     0x00800000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BA1_TO_COL3_HASH_EN_SHIFT                                                    24
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BA1_TO_COL3_HASH_EN_MASK                                                     0x01000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BG0_TO_COL3_HASH_EN_SHIFT                                                    25
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BG0_TO_COL3_HASH_EN_MASK                                                     0x02000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BG1_TO_COL3_HASH_EN_SHIFT                                                    26
#define UHA_CFG_M_COL3_HASH_SRC_SEL_BG1_TO_COL3_HASH_EN_MASK                                                     0x04000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_SC_TO_COL3_HASH_EN_SHIFT                                                     27
#define UHA_CFG_M_COL3_HASH_SRC_SEL_SC_TO_COL3_HASH_EN_MASK                                                      0x08000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_CS_TO_COL3_HASH_EN_SHIFT                                                     28
#define UHA_CFG_M_COL3_HASH_SRC_SEL_CS_TO_COL3_HASH_EN_MASK                                                      0x10000000
#define UHA_CFG_M_COL3_HASH_SRC_SEL_CHANNEL_TO_COL3_HASH_EN_SHIFT                                                29
#define UHA_CFG_M_COL3_HASH_SRC_SEL_CHANNEL_TO_COL3_HASH_EN_MASK                                                 0x20000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL                                 0x8038
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL2_TO_COL2_HASH_EN_SHIFT                                                   0
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL2_TO_COL2_HASH_EN_MASK                                                    0x00000001
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL3_TO_COL2_HASH_EN_SHIFT                                                   1
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL3_TO_COL2_HASH_EN_MASK                                                    0x00000002
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL4_TO_COL2_HASH_EN_SHIFT                                                   2
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL4_TO_COL2_HASH_EN_MASK                                                    0x00000004
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL5_TO_COL2_HASH_EN_SHIFT                                                   3
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL5_TO_COL2_HASH_EN_MASK                                                    0x00000008
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL6_TO_COL2_HASH_EN_SHIFT                                                   4
#define UHA_CFG_M_COL2_HASH_SRC_SEL_COL6_TO_COL2_HASH_EN_MASK                                                    0x00000010
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW0_TO_COL2_HASH_EN_SHIFT                                                   5
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW0_TO_COL2_HASH_EN_MASK                                                    0x00000020
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW1_TO_COL2_HASH_EN_SHIFT                                                   6
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW1_TO_COL2_HASH_EN_MASK                                                    0x00000040
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW2_TO_COL2_HASH_EN_SHIFT                                                   7
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW2_TO_COL2_HASH_EN_MASK                                                    0x00000080
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW3_TO_COL2_HASH_EN_SHIFT                                                   8
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW3_TO_COL2_HASH_EN_MASK                                                    0x00000100
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW4_TO_COL2_HASH_EN_SHIFT                                                   9
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW4_TO_COL2_HASH_EN_MASK                                                    0x00000200
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW5_TO_COL2_HASH_EN_SHIFT                                                   10
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW5_TO_COL2_HASH_EN_MASK                                                    0x00000400
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW6_TO_COL2_HASH_EN_SHIFT                                                   11
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW6_TO_COL2_HASH_EN_MASK                                                    0x00000800
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW7_TO_COL2_HASH_EN_SHIFT                                                   12
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW7_TO_COL2_HASH_EN_MASK                                                    0x00001000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW8_TO_COL2_HASH_EN_SHIFT                                                   13
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW8_TO_COL2_HASH_EN_MASK                                                    0x00002000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW9_TO_COL2_HASH_EN_SHIFT                                                   14
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW9_TO_COL2_HASH_EN_MASK                                                    0x00004000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW10_TO_COL2_HASH_EN_SHIFT                                                  15
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW10_TO_COL2_HASH_EN_MASK                                                   0x00008000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW11_TO_COL2_HASH_EN_SHIFT                                                  16
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW11_TO_COL2_HASH_EN_MASK                                                   0x00010000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW12_TO_COL2_HASH_EN_SHIFT                                                  17
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW12_TO_COL2_HASH_EN_MASK                                                   0x00020000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW13_TO_COL2_HASH_EN_SHIFT                                                  18
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW13_TO_COL2_HASH_EN_MASK                                                   0x00040000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW14_TO_COL2_HASH_EN_SHIFT                                                  19
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW14_TO_COL2_HASH_EN_MASK                                                   0x00080000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW15_TO_COL2_HASH_EN_SHIFT                                                  20
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW15_TO_COL2_HASH_EN_MASK                                                   0x00100000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW16_TO_COL2_HASH_EN_SHIFT                                                  21
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW16_TO_COL2_HASH_EN_MASK                                                   0x00200000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW17_TO_COL2_HASH_EN_SHIFT                                                  22
#define UHA_CFG_M_COL2_HASH_SRC_SEL_ROW17_TO_COL2_HASH_EN_MASK                                                   0x00400000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BA0_TO_COL2_HASH_EN_SHIFT                                                    23
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BA0_TO_COL2_HASH_EN_MASK                                                     0x00800000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BA1_TO_COL2_HASH_EN_SHIFT                                                    24
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BA1_TO_COL2_HASH_EN_MASK                                                     0x01000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BG0_TO_COL2_HASH_EN_SHIFT                                                    25
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BG0_TO_COL2_HASH_EN_MASK                                                     0x02000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BG1_TO_COL2_HASH_EN_SHIFT                                                    26
#define UHA_CFG_M_COL2_HASH_SRC_SEL_BG1_TO_COL2_HASH_EN_MASK                                                     0x04000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_SC_TO_COL2_HASH_EN_SHIFT                                                     27
#define UHA_CFG_M_COL2_HASH_SRC_SEL_SC_TO_COL2_HASH_EN_MASK                                                      0x08000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_CS_TO_COL2_HASH_EN_SHIFT                                                     28
#define UHA_CFG_M_COL2_HASH_SRC_SEL_CS_TO_COL2_HASH_EN_MASK                                                      0x10000000
#define UHA_CFG_M_COL2_HASH_SRC_SEL_CHANNEL_TO_COL2_HASH_EN_SHIFT                                                29
#define UHA_CFG_M_COL2_HASH_SRC_SEL_CHANNEL_TO_COL2_HASH_EN_MASK                                                 0x20000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL                                  0x803c
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL2_TO_BA0_HASH_EN_SHIFT                                                     0
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL2_TO_BA0_HASH_EN_MASK                                                      0x00000001
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL3_TO_BA0_HASH_EN_SHIFT                                                     1
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL3_TO_BA0_HASH_EN_MASK                                                      0x00000002
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL4_TO_BA0_HASH_EN_SHIFT                                                     2
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL4_TO_BA0_HASH_EN_MASK                                                      0x00000004
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL5_TO_BA0_HASH_EN_SHIFT                                                     3
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL5_TO_BA0_HASH_EN_MASK                                                      0x00000008
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL6_TO_BA0_HASH_EN_SHIFT                                                     4
#define UHA_CFG_M_BA0_HASH_SRC_SEL_COL6_TO_BA0_HASH_EN_MASK                                                      0x00000010
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW0_TO_BA0_HASH_EN_SHIFT                                                     5
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW0_TO_BA0_HASH_EN_MASK                                                      0x00000020
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW1_TO_BA0_HASH_EN_SHIFT                                                     6
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW1_TO_BA0_HASH_EN_MASK                                                      0x00000040
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW2_TO_BA0_HASH_EN_SHIFT                                                     7
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW2_TO_BA0_HASH_EN_MASK                                                      0x00000080
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW3_TO_BA0_HASH_EN_SHIFT                                                     8
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW3_TO_BA0_HASH_EN_MASK                                                      0x00000100
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW4_TO_BA0_HASH_EN_SHIFT                                                     9
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW4_TO_BA0_HASH_EN_MASK                                                      0x00000200
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW5_TO_BA0_HASH_EN_SHIFT                                                     10
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW5_TO_BA0_HASH_EN_MASK                                                      0x00000400
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW6_TO_BA0_HASH_EN_SHIFT                                                     11
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW6_TO_BA0_HASH_EN_MASK                                                      0x00000800
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW7_TO_BA0_HASH_EN_SHIFT                                                     12
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW7_TO_BA0_HASH_EN_MASK                                                      0x00001000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW8_TO_BA0_HASH_EN_SHIFT                                                     13
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW8_TO_BA0_HASH_EN_MASK                                                      0x00002000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW9_TO_BA0_HASH_EN_SHIFT                                                     14
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW9_TO_BA0_HASH_EN_MASK                                                      0x00004000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW10_TO_BA0_HASH_EN_SHIFT                                                    15
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW10_TO_BA0_HASH_EN_MASK                                                     0x00008000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW11_TO_BA0_HASH_EN_SHIFT                                                    16
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW11_TO_BA0_HASH_EN_MASK                                                     0x00010000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW12_TO_BA0_HASH_EN_SHIFT                                                    17
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW12_TO_BA0_HASH_EN_MASK                                                     0x00020000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW13_TO_BA0_HASH_EN_SHIFT                                                    18
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW13_TO_BA0_HASH_EN_MASK                                                     0x00040000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW14_TO_BA0_HASH_EN_SHIFT                                                    19
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW14_TO_BA0_HASH_EN_MASK                                                     0x00080000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW15_TO_BA0_HASH_EN_SHIFT                                                    20
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW15_TO_BA0_HASH_EN_MASK                                                     0x00100000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW16_TO_BA0_HASH_EN_SHIFT                                                    21
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW16_TO_BA0_HASH_EN_MASK                                                     0x00200000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW17_TO_BA0_HASH_EN_SHIFT                                                    22
#define UHA_CFG_M_BA0_HASH_SRC_SEL_ROW17_TO_BA0_HASH_EN_MASK                                                     0x00400000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BA0_TO_BA0_HASH_EN_SHIFT                                                      23
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BA0_TO_BA0_HASH_EN_MASK                                                       0x00800000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BA1_TO_BA0_HASH_EN_SHIFT                                                      24
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BA1_TO_BA0_HASH_EN_MASK                                                       0x01000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BG0_TO_BA0_HASH_EN_SHIFT                                                      25
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BG0_TO_BA0_HASH_EN_MASK                                                       0x02000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BG1_TO_BA0_HASH_EN_SHIFT                                                      26
#define UHA_CFG_M_BA0_HASH_SRC_SEL_BG1_TO_BA0_HASH_EN_MASK                                                       0x04000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_SC_TO_BA0_HASH_EN_SHIFT                                                       27
#define UHA_CFG_M_BA0_HASH_SRC_SEL_SC_TO_BA0_HASH_EN_MASK                                                        0x08000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_CS_TO_BA0_HASH_EN_SHIFT                                                       28
#define UHA_CFG_M_BA0_HASH_SRC_SEL_CS_TO_BA0_HASH_EN_MASK                                                        0x10000000
#define UHA_CFG_M_BA0_HASH_SRC_SEL_CHANNEL_TO_BA0_HASH_EN_SHIFT                                                  29
#define UHA_CFG_M_BA0_HASH_SRC_SEL_CHANNEL_TO_BA0_HASH_EN_MASK                                                   0x20000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL                                  0x8040
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL2_TO_BA1_HASH_EN_SHIFT                                                     0
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL2_TO_BA1_HASH_EN_MASK                                                      0x00000001
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL3_TO_BA1_HASH_EN_SHIFT                                                     1
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL3_TO_BA1_HASH_EN_MASK                                                      0x00000002
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL4_TO_BA1_HASH_EN_SHIFT                                                     2
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL4_TO_BA1_HASH_EN_MASK                                                      0x00000004
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL5_TO_BA1_HASH_EN_SHIFT                                                     3
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL5_TO_BA1_HASH_EN_MASK                                                      0x00000008
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL6_TO_BA1_HASH_EN_SHIFT                                                     4
#define UHA_CFG_M_BA1_HASH_SRC_SEL_COL6_TO_BA1_HASH_EN_MASK                                                      0x00000010
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW0_TO_BA1_HASH_EN_SHIFT                                                     5
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW0_TO_BA1_HASH_EN_MASK                                                      0x00000020
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW1_TO_BA1_HASH_EN_SHIFT                                                     6
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW1_TO_BA1_HASH_EN_MASK                                                      0x00000040
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW2_TO_BA1_HASH_EN_SHIFT                                                     7
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW2_TO_BA1_HASH_EN_MASK                                                      0x00000080
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW3_TO_BA1_HASH_EN_SHIFT                                                     8
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW3_TO_BA1_HASH_EN_MASK                                                      0x00000100
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW4_TO_BA1_HASH_EN_SHIFT                                                     9
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW4_TO_BA1_HASH_EN_MASK                                                      0x00000200
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW5_TO_BA1_HASH_EN_SHIFT                                                     10
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW5_TO_BA1_HASH_EN_MASK                                                      0x00000400
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW6_TO_BA1_HASH_EN_SHIFT                                                     11
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW6_TO_BA1_HASH_EN_MASK                                                      0x00000800
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW7_TO_BA1_HASH_EN_SHIFT                                                     12
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW7_TO_BA1_HASH_EN_MASK                                                      0x00001000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW8_TO_BA1_HASH_EN_SHIFT                                                     13
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW8_TO_BA1_HASH_EN_MASK                                                      0x00002000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW9_TO_BA1_HASH_EN_SHIFT                                                     14
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW9_TO_BA1_HASH_EN_MASK                                                      0x00004000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW10_TO_BA1_HASH_EN_SHIFT                                                    15
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW10_TO_BA1_HASH_EN_MASK                                                     0x00008000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW11_TO_BA1_HASH_EN_SHIFT                                                    16
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW11_TO_BA1_HASH_EN_MASK                                                     0x00010000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW12_TO_BA1_HASH_EN_SHIFT                                                    17
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW12_TO_BA1_HASH_EN_MASK                                                     0x00020000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW13_TO_BA1_HASH_EN_SHIFT                                                    18
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW13_TO_BA1_HASH_EN_MASK                                                     0x00040000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW14_TO_BA1_HASH_EN_SHIFT                                                    19
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW14_TO_BA1_HASH_EN_MASK                                                     0x00080000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW15_TO_BA1_HASH_EN_SHIFT                                                    20
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW15_TO_BA1_HASH_EN_MASK                                                     0x00100000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW16_TO_BA1_HASH_EN_SHIFT                                                    21
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW16_TO_BA1_HASH_EN_MASK                                                     0x00200000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW17_TO_BA1_HASH_EN_SHIFT                                                    22
#define UHA_CFG_M_BA1_HASH_SRC_SEL_ROW17_TO_BA1_HASH_EN_MASK                                                     0x00400000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BA0_TO_BA1_HASH_EN_SHIFT                                                      23
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BA0_TO_BA1_HASH_EN_MASK                                                       0x00800000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BA1_TO_BA1_HASH_EN_SHIFT                                                      24
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BA1_TO_BA1_HASH_EN_MASK                                                       0x01000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BG0_TO_BA1_HASH_EN_SHIFT                                                      25
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BG0_TO_BA1_HASH_EN_MASK                                                       0x02000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BG1_TO_BA1_HASH_EN_SHIFT                                                      26
#define UHA_CFG_M_BA1_HASH_SRC_SEL_BG1_TO_BA1_HASH_EN_MASK                                                       0x04000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_SC_TO_BA1_HASH_EN_SHIFT                                                       27
#define UHA_CFG_M_BA1_HASH_SRC_SEL_SC_TO_BA1_HASH_EN_MASK                                                        0x08000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_CS_TO_BA1_HASH_EN_SHIFT                                                       28
#define UHA_CFG_M_BA1_HASH_SRC_SEL_CS_TO_BA1_HASH_EN_MASK                                                        0x10000000
#define UHA_CFG_M_BA1_HASH_SRC_SEL_CHANNEL_TO_BA1_HASH_EN_SHIFT                                                  29
#define UHA_CFG_M_BA1_HASH_SRC_SEL_CHANNEL_TO_BA1_HASH_EN_MASK                                                   0x20000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL                                  0x8044
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL2_TO_BG0_HASH_EN_SHIFT                                                     0
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL2_TO_BG0_HASH_EN_MASK                                                      0x00000001
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL3_TO_BG0_HASH_EN_SHIFT                                                     1
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL3_TO_BG0_HASH_EN_MASK                                                      0x00000002
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL4_TO_BG0_HASH_EN_SHIFT                                                     2
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL4_TO_BG0_HASH_EN_MASK                                                      0x00000004
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL5_TO_BG0_HASH_EN_SHIFT                                                     3
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL5_TO_BG0_HASH_EN_MASK                                                      0x00000008
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL6_TO_BG0_HASH_EN_SHIFT                                                     4
#define UHA_CFG_M_BG0_HASH_SRC_SEL_COL6_TO_BG0_HASH_EN_MASK                                                      0x00000010
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW0_TO_BG0_HASH_EN_SHIFT                                                     5
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW0_TO_BG0_HASH_EN_MASK                                                      0x00000020
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW1_TO_BG0_HASH_EN_SHIFT                                                     6
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW1_TO_BG0_HASH_EN_MASK                                                      0x00000040
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW2_TO_BG0_HASH_EN_SHIFT                                                     7
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW2_TO_BG0_HASH_EN_MASK                                                      0x00000080
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW3_TO_BG0_HASH_EN_SHIFT                                                     8
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW3_TO_BG0_HASH_EN_MASK                                                      0x00000100
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW4_TO_BG0_HASH_EN_SHIFT                                                     9
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW4_TO_BG0_HASH_EN_MASK                                                      0x00000200
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW5_TO_BG0_HASH_EN_SHIFT                                                     10
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW5_TO_BG0_HASH_EN_MASK                                                      0x00000400
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW6_TO_BG0_HASH_EN_SHIFT                                                     11
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW6_TO_BG0_HASH_EN_MASK                                                      0x00000800
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW7_TO_BG0_HASH_EN_SHIFT                                                     12
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW7_TO_BG0_HASH_EN_MASK                                                      0x00001000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW8_TO_BG0_HASH_EN_SHIFT                                                     13
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW8_TO_BG0_HASH_EN_MASK                                                      0x00002000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW9_TO_BG0_HASH_EN_SHIFT                                                     14
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW9_TO_BG0_HASH_EN_MASK                                                      0x00004000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW10_TO_BG0_HASH_EN_SHIFT                                                    15
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW10_TO_BG0_HASH_EN_MASK                                                     0x00008000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW11_TO_BG0_HASH_EN_SHIFT                                                    16
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW11_TO_BG0_HASH_EN_MASK                                                     0x00010000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW12_TO_BG0_HASH_EN_SHIFT                                                    17
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW12_TO_BG0_HASH_EN_MASK                                                     0x00020000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW13_TO_BG0_HASH_EN_SHIFT                                                    18
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW13_TO_BG0_HASH_EN_MASK                                                     0x00040000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW14_TO_BG0_HASH_EN_SHIFT                                                    19
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW14_TO_BG0_HASH_EN_MASK                                                     0x00080000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW15_TO_BG0_HASH_EN_SHIFT                                                    20
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW15_TO_BG0_HASH_EN_MASK                                                     0x00100000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW16_TO_BG0_HASH_EN_SHIFT                                                    21
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW16_TO_BG0_HASH_EN_MASK                                                     0x00200000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW17_TO_BG0_HASH_EN_SHIFT                                                    22
#define UHA_CFG_M_BG0_HASH_SRC_SEL_ROW17_TO_BG0_HASH_EN_MASK                                                     0x00400000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BA0_TO_BG0_HASH_EN_SHIFT                                                      23
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BA0_TO_BG0_HASH_EN_MASK                                                       0x00800000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BA1_TO_BG0_HASH_EN_SHIFT                                                      24
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BA1_TO_BG0_HASH_EN_MASK                                                       0x01000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BG0_TO_BG0_HASH_EN_SHIFT                                                      25
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BG0_TO_BG0_HASH_EN_MASK                                                       0x02000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BG1_TO_BG0_HASH_EN_SHIFT                                                      26
#define UHA_CFG_M_BG0_HASH_SRC_SEL_BG1_TO_BG0_HASH_EN_MASK                                                       0x04000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_SC_TO_BG0_HASH_EN_SHIFT                                                       27
#define UHA_CFG_M_BG0_HASH_SRC_SEL_SC_TO_BG0_HASH_EN_MASK                                                        0x08000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_CS_TO_BG0_HASH_EN_SHIFT                                                       28
#define UHA_CFG_M_BG0_HASH_SRC_SEL_CS_TO_BG0_HASH_EN_MASK                                                        0x10000000
#define UHA_CFG_M_BG0_HASH_SRC_SEL_CHANNEL_TO_BG0_HASH_EN_SHIFT                                                  29
#define UHA_CFG_M_BG0_HASH_SRC_SEL_CHANNEL_TO_BG0_HASH_EN_MASK                                                   0x20000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL                                  0x8048
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL2_TO_BG1_HASH_EN_SHIFT                                                     0
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL2_TO_BG1_HASH_EN_MASK                                                      0x00000001
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL3_TO_BG1_HASH_EN_SHIFT                                                     1
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL3_TO_BG1_HASH_EN_MASK                                                      0x00000002
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL4_TO_BG1_HASH_EN_SHIFT                                                     2
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL4_TO_BG1_HASH_EN_MASK                                                      0x00000004
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL5_TO_BG1_HASH_EN_SHIFT                                                     3
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL5_TO_BG1_HASH_EN_MASK                                                      0x00000008
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL6_TO_BG1_HASH_EN_SHIFT                                                     4
#define UHA_CFG_M_BG1_HASH_SRC_SEL_COL6_TO_BG1_HASH_EN_MASK                                                      0x00000010
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW0_TO_BG1_HASH_EN_SHIFT                                                     5
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW0_TO_BG1_HASH_EN_MASK                                                      0x00000020
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW1_TO_BG1_HASH_EN_SHIFT                                                     6
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW1_TO_BG1_HASH_EN_MASK                                                      0x00000040
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW2_TO_BG1_HASH_EN_SHIFT                                                     7
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW2_TO_BG1_HASH_EN_MASK                                                      0x00000080
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW3_TO_BG1_HASH_EN_SHIFT                                                     8
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW3_TO_BG1_HASH_EN_MASK                                                      0x00000100
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW4_TO_BG1_HASH_EN_SHIFT                                                     9
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW4_TO_BG1_HASH_EN_MASK                                                      0x00000200
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW5_TO_BG1_HASH_EN_SHIFT                                                     10
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW5_TO_BG1_HASH_EN_MASK                                                      0x00000400
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW6_TO_BG1_HASH_EN_SHIFT                                                     11
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW6_TO_BG1_HASH_EN_MASK                                                      0x00000800
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW7_TO_BG1_HASH_EN_SHIFT                                                     12
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW7_TO_BG1_HASH_EN_MASK                                                      0x00001000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW8_TO_BG1_HASH_EN_SHIFT                                                     13
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW8_TO_BG1_HASH_EN_MASK                                                      0x00002000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW9_TO_BG1_HASH_EN_SHIFT                                                     14
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW9_TO_BG1_HASH_EN_MASK                                                      0x00004000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW10_TO_BG1_HASH_EN_SHIFT                                                    15
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW10_TO_BG1_HASH_EN_MASK                                                     0x00008000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW11_TO_BG1_HASH_EN_SHIFT                                                    16
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW11_TO_BG1_HASH_EN_MASK                                                     0x00010000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW12_TO_BG1_HASH_EN_SHIFT                                                    17
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW12_TO_BG1_HASH_EN_MASK                                                     0x00020000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW13_TO_BG1_HASH_EN_SHIFT                                                    18
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW13_TO_BG1_HASH_EN_MASK                                                     0x00040000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW14_TO_BG1_HASH_EN_SHIFT                                                    19
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW14_TO_BG1_HASH_EN_MASK                                                     0x00080000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW15_TO_BG1_HASH_EN_SHIFT                                                    20
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW15_TO_BG1_HASH_EN_MASK                                                     0x00100000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW16_TO_BG1_HASH_EN_SHIFT                                                    21
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW16_TO_BG1_HASH_EN_MASK                                                     0x00200000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW17_TO_BG1_HASH_EN_SHIFT                                                    22
#define UHA_CFG_M_BG1_HASH_SRC_SEL_ROW17_TO_BG1_HASH_EN_MASK                                                     0x00400000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BA0_TO_BG1_HASH_EN_SHIFT                                                      23
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BA0_TO_BG1_HASH_EN_MASK                                                       0x00800000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BA1_TO_BG1_HASH_EN_SHIFT                                                      24
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BA1_TO_BG1_HASH_EN_MASK                                                       0x01000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BG0_TO_BG1_HASH_EN_SHIFT                                                      25
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BG0_TO_BG1_HASH_EN_MASK                                                       0x02000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BG1_TO_BG1_HASH_EN_SHIFT                                                      26
#define UHA_CFG_M_BG1_HASH_SRC_SEL_BG1_TO_BG1_HASH_EN_MASK                                                       0x04000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_SC_TO_BG1_HASH_EN_SHIFT                                                       27
#define UHA_CFG_M_BG1_HASH_SRC_SEL_SC_TO_BG1_HASH_EN_MASK                                                        0x08000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_CS_TO_BG1_HASH_EN_SHIFT                                                       28
#define UHA_CFG_M_BG1_HASH_SRC_SEL_CS_TO_BG1_HASH_EN_MASK                                                        0x10000000
#define UHA_CFG_M_BG1_HASH_SRC_SEL_CHANNEL_TO_BG1_HASH_EN_SHIFT                                                  29
#define UHA_CFG_M_BG1_HASH_SRC_SEL_CHANNEL_TO_BG1_HASH_EN_MASK                                                   0x20000000
#define UHA_CFG_M_CS_HASH_SRC_SEL                                   0x804c
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL2_TO_CS_HASH_EN_SHIFT                                                       0
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL2_TO_CS_HASH_EN_MASK                                                        0x00000001
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL3_TO_CS_HASH_EN_SHIFT                                                       1
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL3_TO_CS_HASH_EN_MASK                                                        0x00000002
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL4_TO_CS_HASH_EN_SHIFT                                                       2
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL4_TO_CS_HASH_EN_MASK                                                        0x00000004
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL5_TO_CS_HASH_EN_SHIFT                                                       3
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL5_TO_CS_HASH_EN_MASK                                                        0x00000008
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL6_TO_CS_HASH_EN_SHIFT                                                       4
#define UHA_CFG_M_CS_HASH_SRC_SEL_COL6_TO_CS_HASH_EN_MASK                                                        0x00000010
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW0_TO_CS_HASH_EN_SHIFT                                                       5
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW0_TO_CS_HASH_EN_MASK                                                        0x00000020
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW1_TO_CS_HASH_EN_SHIFT                                                       6
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW1_TO_CS_HASH_EN_MASK                                                        0x00000040
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW2_TO_CS_HASH_EN_SHIFT                                                       7
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW2_TO_CS_HASH_EN_MASK                                                        0x00000080
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW3_TO_CS_HASH_EN_SHIFT                                                       8
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW3_TO_CS_HASH_EN_MASK                                                        0x00000100
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW4_TO_CS_HASH_EN_SHIFT                                                       9
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW4_TO_CS_HASH_EN_MASK                                                        0x00000200
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW5_TO_CS_HASH_EN_SHIFT                                                       10
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW5_TO_CS_HASH_EN_MASK                                                        0x00000400
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW6_TO_CS_HASH_EN_SHIFT                                                       11
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW6_TO_CS_HASH_EN_MASK                                                        0x00000800
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW7_TO_CS_HASH_EN_SHIFT                                                       12
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW7_TO_CS_HASH_EN_MASK                                                        0x00001000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW8_TO_CS_HASH_EN_SHIFT                                                       13
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW8_TO_CS_HASH_EN_MASK                                                        0x00002000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW9_TO_CS_HASH_EN_SHIFT                                                       14
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW9_TO_CS_HASH_EN_MASK                                                        0x00004000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW10_TO_CS_HASH_EN_SHIFT                                                      15
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW10_TO_CS_HASH_EN_MASK                                                       0x00008000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW11_TO_CS_HASH_EN_SHIFT                                                      16
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW11_TO_CS_HASH_EN_MASK                                                       0x00010000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW12_TO_CS_HASH_EN_SHIFT                                                      17
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW12_TO_CS_HASH_EN_MASK                                                       0x00020000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW13_TO_CS_HASH_EN_SHIFT                                                      18
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW13_TO_CS_HASH_EN_MASK                                                       0x00040000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW14_TO_CS_HASH_EN_SHIFT                                                      19
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW14_TO_CS_HASH_EN_MASK                                                       0x00080000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW15_TO_CS_HASH_EN_SHIFT                                                      20
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW15_TO_CS_HASH_EN_MASK                                                       0x00100000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW16_TO_CS_HASH_EN_SHIFT                                                      21
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW16_TO_CS_HASH_EN_MASK                                                       0x00200000
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW17_TO_CS_HASH_EN_SHIFT                                                      22
#define UHA_CFG_M_CS_HASH_SRC_SEL_ROW17_TO_CS_HASH_EN_MASK                                                       0x00400000
#define UHA_CFG_M_CS_HASH_SRC_SEL_BA0_TO_CS_HASH_EN_SHIFT                                                        23
#define UHA_CFG_M_CS_HASH_SRC_SEL_BA0_TO_CS_HASH_EN_MASK                                                         0x00800000
#define UHA_CFG_M_CS_HASH_SRC_SEL_BA1_TO_CS_HASH_EN_SHIFT                                                        24
#define UHA_CFG_M_CS_HASH_SRC_SEL_BA1_TO_CS_HASH_EN_MASK                                                         0x01000000
#define UHA_CFG_M_CS_HASH_SRC_SEL_BG0_TO_CS_HASH_EN_SHIFT                                                        25
#define UHA_CFG_M_CS_HASH_SRC_SEL_BG0_TO_CS_HASH_EN_MASK                                                         0x02000000
#define UHA_CFG_M_CS_HASH_SRC_SEL_BG1_TO_CS_HASH_EN_SHIFT                                                        26
#define UHA_CFG_M_CS_HASH_SRC_SEL_BG1_TO_CS_HASH_EN_MASK                                                         0x04000000
#define UHA_CFG_M_CS_HASH_SRC_SEL_SC_TO_CS_HASH_EN_SHIFT                                                         27
#define UHA_CFG_M_CS_HASH_SRC_SEL_SC_TO_CS_HASH_EN_MASK                                                          0x08000000
#define UHA_CFG_M_CS_HASH_SRC_SEL_CS_TO_CS_HASH_EN_SHIFT                                                         28
#define UHA_CFG_M_CS_HASH_SRC_SEL_CS_TO_CS_HASH_EN_MASK                                                          0x10000000
#define UHA_CFG_M_CS_HASH_SRC_SEL_CHANNEL_TO_CS_HASH_EN_SHIFT                                                    29
#define UHA_CFG_M_CS_HASH_SRC_SEL_CHANNEL_TO_CS_HASH_EN_MASK                                                     0x20000000
#define UHA_CFG_M_SC_HASH_SRC_SEL                                   0x8050
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL2_TO_SC_HASH_EN_SHIFT                                                       0
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL2_TO_SC_HASH_EN_MASK                                                        0x00000001
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL3_TO_SC_HASH_EN_SHIFT                                                       1
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL3_TO_SC_HASH_EN_MASK                                                        0x00000002
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL4_TO_SC_HASH_EN_SHIFT                                                       2
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL4_TO_SC_HASH_EN_MASK                                                        0x00000004
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL5_TO_SC_HASH_EN_SHIFT                                                       3
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL5_TO_SC_HASH_EN_MASK                                                        0x00000008
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL6_TO_SC_HASH_EN_SHIFT                                                       4
#define UHA_CFG_M_SC_HASH_SRC_SEL_COL6_TO_SC_HASH_EN_MASK                                                        0x00000010
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW0_TO_SC_HASH_EN_SHIFT                                                       5
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW0_TO_SC_HASH_EN_MASK                                                        0x00000020
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW1_TO_SC_HASH_EN_SHIFT                                                       6
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW1_TO_SC_HASH_EN_MASK                                                        0x00000040
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW2_TO_SC_HASH_EN_SHIFT                                                       7
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW2_TO_SC_HASH_EN_MASK                                                        0x00000080
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW3_TO_SC_HASH_EN_SHIFT                                                       8
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW3_TO_SC_HASH_EN_MASK                                                        0x00000100
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW4_TO_SC_HASH_EN_SHIFT                                                       9
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW4_TO_SC_HASH_EN_MASK                                                        0x00000200
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW5_TO_SC_HASH_EN_SHIFT                                                       10
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW5_TO_SC_HASH_EN_MASK                                                        0x00000400
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW6_TO_SC_HASH_EN_SHIFT                                                       11
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW6_TO_SC_HASH_EN_MASK                                                        0x00000800
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW7_TO_SC_HASH_EN_SHIFT                                                       12
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW7_TO_SC_HASH_EN_MASK                                                        0x00001000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW8_TO_SC_HASH_EN_SHIFT                                                       13
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW8_TO_SC_HASH_EN_MASK                                                        0x00002000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW9_TO_SC_HASH_EN_SHIFT                                                       14
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW9_TO_SC_HASH_EN_MASK                                                        0x00004000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW10_TO_SC_HASH_EN_SHIFT                                                      15
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW10_TO_SC_HASH_EN_MASK                                                       0x00008000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW11_TO_SC_HASH_EN_SHIFT                                                      16
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW11_TO_SC_HASH_EN_MASK                                                       0x00010000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW12_TO_SC_HASH_EN_SHIFT                                                      17
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW12_TO_SC_HASH_EN_MASK                                                       0x00020000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW13_TO_SC_HASH_EN_SHIFT                                                      18
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW13_TO_SC_HASH_EN_MASK                                                       0x00040000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW14_TO_SC_HASH_EN_SHIFT                                                      19
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW14_TO_SC_HASH_EN_MASK                                                       0x00080000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW15_TO_SC_HASH_EN_SHIFT                                                      20
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW15_TO_SC_HASH_EN_MASK                                                       0x00100000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW16_TO_SC_HASH_EN_SHIFT                                                      21
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW16_TO_SC_HASH_EN_MASK                                                       0x00200000
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW17_TO_SC_HASH_EN_SHIFT                                                      22
#define UHA_CFG_M_SC_HASH_SRC_SEL_ROW17_TO_SC_HASH_EN_MASK                                                       0x00400000
#define UHA_CFG_M_SC_HASH_SRC_SEL_BA0_TO_SC_HASH_EN_SHIFT                                                        23
#define UHA_CFG_M_SC_HASH_SRC_SEL_BA0_TO_SC_HASH_EN_MASK                                                         0x00800000
#define UHA_CFG_M_SC_HASH_SRC_SEL_BA1_TO_SC_HASH_EN_SHIFT                                                        24
#define UHA_CFG_M_SC_HASH_SRC_SEL_BA1_TO_SC_HASH_EN_MASK                                                         0x01000000
#define UHA_CFG_M_SC_HASH_SRC_SEL_BG0_TO_SC_HASH_EN_SHIFT                                                        25
#define UHA_CFG_M_SC_HASH_SRC_SEL_BG0_TO_SC_HASH_EN_MASK                                                         0x02000000
#define UHA_CFG_M_SC_HASH_SRC_SEL_BG1_TO_SC_HASH_EN_SHIFT                                                        26
#define UHA_CFG_M_SC_HASH_SRC_SEL_BG1_TO_SC_HASH_EN_MASK                                                         0x04000000
#define UHA_CFG_M_SC_HASH_SRC_SEL_SC_TO_SC_HASH_EN_SHIFT                                                         27
#define UHA_CFG_M_SC_HASH_SRC_SEL_SC_TO_SC_HASH_EN_MASK                                                          0x08000000
#define UHA_CFG_M_SC_HASH_SRC_SEL_CS_TO_SC_HASH_EN_SHIFT                                                         28
#define UHA_CFG_M_SC_HASH_SRC_SEL_CS_TO_SC_HASH_EN_MASK                                                          0x10000000
#define UHA_CFG_M_SC_HASH_SRC_SEL_CHANNEL_TO_SC_HASH_EN_SHIFT                                                    29
#define UHA_CFG_M_SC_HASH_SRC_SEL_CHANNEL_TO_SC_HASH_EN_MASK                                                     0x20000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL                              0x8054
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL2_TO_CHANNEL_HASH_EN_SHIFT                                             0
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL2_TO_CHANNEL_HASH_EN_MASK                                              0x00000001
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL3_TO_CHANNEL_HASH_EN_SHIFT                                             1
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL3_TO_CHANNEL_HASH_EN_MASK                                              0x00000002
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL4_TO_CHANNEL_HASH_EN_SHIFT                                             2
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL4_TO_CHANNEL_HASH_EN_MASK                                              0x00000004
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL5_TO_CHANNEL_HASH_EN_SHIFT                                             3
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL5_TO_CHANNEL_HASH_EN_MASK                                              0x00000008
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL6_TO_CHANNEL_HASH_EN_SHIFT                                             4
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_COL6_TO_CHANNEL_HASH_EN_MASK                                              0x00000010
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW0_TO_CHANNEL_HASH_EN_SHIFT                                             5
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW0_TO_CHANNEL_HASH_EN_MASK                                              0x00000020
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW1_TO_CHANNEL_HASH_EN_SHIFT                                             6
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW1_TO_CHANNEL_HASH_EN_MASK                                              0x00000040
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW2_TO_CHANNEL_HASH_EN_SHIFT                                             7
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW2_TO_CHANNEL_HASH_EN_MASK                                              0x00000080
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW3_TO_CHANNEL_HASH_EN_SHIFT                                             8
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW3_TO_CHANNEL_HASH_EN_MASK                                              0x00000100
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW4_TO_CHANNEL_HASH_EN_SHIFT                                             9
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW4_TO_CHANNEL_HASH_EN_MASK                                              0x00000200
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW5_TO_CHANNEL_HASH_EN_SHIFT                                             10
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW5_TO_CHANNEL_HASH_EN_MASK                                              0x00000400
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW6_TO_CHANNEL_HASH_EN_SHIFT                                             11
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW6_TO_CHANNEL_HASH_EN_MASK                                              0x00000800
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW7_TO_CHANNEL_HASH_EN_SHIFT                                             12
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW7_TO_CHANNEL_HASH_EN_MASK                                              0x00001000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW8_TO_CHANNEL_HASH_EN_SHIFT                                             13
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW8_TO_CHANNEL_HASH_EN_MASK                                              0x00002000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW9_TO_CHANNEL_HASH_EN_SHIFT                                             14
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW9_TO_CHANNEL_HASH_EN_MASK                                              0x00004000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW10_TO_CHANNEL_HASH_EN_SHIFT                                            15
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW10_TO_CHANNEL_HASH_EN_MASK                                             0x00008000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW11_TO_CHANNEL_HASH_EN_SHIFT                                            16
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW11_TO_CHANNEL_HASH_EN_MASK                                             0x00010000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW12_TO_CHANNEL_HASH_EN_SHIFT                                            17
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW12_TO_CHANNEL_HASH_EN_MASK                                             0x00020000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW13_TO_CHANNEL_HASH_EN_SHIFT                                            18
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW13_TO_CHANNEL_HASH_EN_MASK                                             0x00040000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW14_TO_CHANNEL_HASH_EN_SHIFT                                            19
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW14_TO_CHANNEL_HASH_EN_MASK                                             0x00080000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW15_TO_CHANNEL_HASH_EN_SHIFT                                            20
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW15_TO_CHANNEL_HASH_EN_MASK                                             0x00100000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW16_TO_CHANNEL_HASH_EN_SHIFT                                            21
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW16_TO_CHANNEL_HASH_EN_MASK                                             0x00200000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW17_TO_CHANNEL_HASH_EN_SHIFT                                            22
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_ROW17_TO_CHANNEL_HASH_EN_MASK                                             0x00400000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BA0_TO_CHANNEL_HASH_EN_SHIFT                                              23
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BA0_TO_CHANNEL_HASH_EN_MASK                                               0x00800000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BA1_TO_CHANNEL_HASH_EN_SHIFT                                              24
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BA1_TO_CHANNEL_HASH_EN_MASK                                               0x01000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BG0_TO_CHANNEL_HASH_EN_SHIFT                                              25
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BG0_TO_CHANNEL_HASH_EN_MASK                                               0x02000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BG1_TO_CHANNEL_HASH_EN_SHIFT                                              26
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_BG1_TO_CHANNEL_HASH_EN_MASK                                               0x04000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_SC_TO_CHANNEL_HASH_EN_SHIFT                                               27
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_SC_TO_CHANNEL_HASH_EN_MASK                                                0x08000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_CS_TO_CHANNEL_HASH_EN_SHIFT                                               28
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_CS_TO_CHANNEL_HASH_EN_MASK                                                0x10000000
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_CHANNEL_TO_CHANNEL_HASH_EN_SHIFT                                          29
#define UHA_CFG_M_CHANNEL_HASH_SRC_SEL_CHANNEL_TO_CHANNEL_HASH_EN_MASK                                           0x20000000
#define UHA_CFG_PARTID_READ_INV_ENA                                 0x8100
#define UHA_CFG_VWDB_CFGCMO_SECURE_ENA                              0x8104
#define UHA_CFG_VWDB_CFGCMO_SECURE_ENA_VWDB_CFGCMO_SECURE_ENA_SHIFT                                              0
#define UHA_CFG_VWDB_CFGCMO_SECURE_ENA_VWDB_CFGCMO_SECURE_ENA_MASK                                               0x00000001
#define UHA_CFG_DBG_SEC_EN                                          0x8108
#define UHA_CFG_DBG_SEC_EN_DBG_SEC_EN_SHIFT                                                                      0
#define UHA_CFG_DBG_SEC_EN_DBG_SEC_EN_MASK                                                                       0x00000001
#define UHA_CFG_PARTID_ACPU_ACCESS_ENA                              0x10000
#define UHA_CFG_TAIL_VERSION                                        0x17ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} uha_cfg_head_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2tp_dodwt_ena :  1;
        unsigned int cfg2tp_dodmt_ena :  1;
        unsigned int reserved_0       : 30;
    } reg;
} uha_cfg_tp_do_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_quota_l : 16;
        unsigned int partid0_quota_h : 16;
    } reg;
} uha_cfg_partid_quota0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_quota_l : 16;
        unsigned int partid1_quota_h : 16;
    } reg;
} uha_cfg_partid_quota1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_quota_l : 16;
        unsigned int partid2_quota_h : 16;
    } reg;
} uha_cfg_partid_quota2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_quota_l : 16;
        unsigned int partid3_quota_h : 16;
    } reg;
} uha_cfg_partid_quota3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_quota_l : 16;
        unsigned int partid4_quota_h : 16;
    } reg;
} uha_cfg_partid_quota4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_quota_l : 16;
        unsigned int partid5_quota_h : 16;
    } reg;
} uha_cfg_partid_quota5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_quota_l : 16;
        unsigned int partid6_quota_h : 16;
    } reg;
} uha_cfg_partid_quota6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_quota_l : 16;
        unsigned int partid7_quota_h : 16;
    } reg;
} uha_cfg_partid_quota7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_quota_l : 16;
        unsigned int partid8_quota_h : 16;
    } reg;
} uha_cfg_partid_quota8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_quota_l : 16;
        unsigned int partid9_quota_h : 16;
    } reg;
} uha_cfg_partid_quota9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_quota_l : 16;
        unsigned int partid10_quota_h : 16;
    } reg;
} uha_cfg_partid_quota10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_quota_l : 16;
        unsigned int partid11_quota_h : 16;
    } reg;
} uha_cfg_partid_quota11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_quota_l : 16;
        unsigned int partid12_quota_h : 16;
    } reg;
} uha_cfg_partid_quota12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_quota_l : 16;
        unsigned int partid13_quota_h : 16;
    } reg;
} uha_cfg_partid_quota13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_quota_l : 16;
        unsigned int partid14_quota_h : 16;
    } reg;
} uha_cfg_partid_quota14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_quota_l : 16;
        unsigned int partid15_quota_h : 16;
    } reg;
} uha_cfg_partid_quota15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_quota_l : 16;
        unsigned int partid16_quota_h : 16;
    } reg;
} uha_cfg_partid_quota16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_quota_l : 16;
        unsigned int partid17_quota_h : 16;
    } reg;
} uha_cfg_partid_quota17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_quota_l : 16;
        unsigned int partid18_quota_h : 16;
    } reg;
} uha_cfg_partid_quota18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_quota_l : 16;
        unsigned int partid19_quota_h : 16;
    } reg;
} uha_cfg_partid_quota19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_quota_l : 16;
        unsigned int partid20_quota_h : 16;
    } reg;
} uha_cfg_partid_quota20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_quota_l : 16;
        unsigned int partid21_quota_h : 16;
    } reg;
} uha_cfg_partid_quota21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_quota_l : 16;
        unsigned int partid22_quota_h : 16;
    } reg;
} uha_cfg_partid_quota22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_quota_l : 16;
        unsigned int partid23_quota_h : 16;
    } reg;
} uha_cfg_partid_quota23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_quota_l : 16;
        unsigned int partid24_quota_h : 16;
    } reg;
} uha_cfg_partid_quota24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_quota_l : 16;
        unsigned int partid25_quota_h : 16;
    } reg;
} uha_cfg_partid_quota25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_quota_l : 16;
        unsigned int partid26_quota_h : 16;
    } reg;
} uha_cfg_partid_quota26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_quota_l : 16;
        unsigned int partid27_quota_h : 16;
    } reg;
} uha_cfg_partid_quota27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_quota_l : 16;
        unsigned int partid28_quota_h : 16;
    } reg;
} uha_cfg_partid_quota28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_quota_l : 16;
        unsigned int partid29_quota_h : 16;
    } reg;
} uha_cfg_partid_quota29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_quota_l : 16;
        unsigned int partid30_quota_h : 16;
    } reg;
} uha_cfg_partid_quota30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_quota_l : 16;
        unsigned int partid31_quota_h : 16;
    } reg;
} uha_cfg_partid_quota31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_quota_cnt : 32;
    } reg;
} uha_cfg_partid_quota_cnt31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_priority : 32;
    } reg;
} uha_cfg_partid_priority_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid0_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid1_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid2_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid3_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid4_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid5_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid6_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid7_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid8_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid9_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid10_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid11_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid12_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid13_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid14_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid15_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid16_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid17_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid18_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid19_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid20_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid21_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid22_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid23_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid24_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid25_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid26_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid27_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid28_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid29_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid30_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_alloc_way_bitmap : 32;
    } reg;
} uha_cfg_partid31_alloc_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid0_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid1_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid2_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid3_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid4_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid5_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid6_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid7_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid8_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid9_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid10_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid11_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid12_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid13_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid14_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid15_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid16_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid17_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid18_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid19_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid20_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid21_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid22_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid23_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid24_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid25_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid26_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid27_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid28_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid29_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid30_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_lookup_way_bitmap : 32;
    } reg;
} uha_cfg_partid31_lookup_way_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_replacement_policies :  3;
        unsigned int reserved_0                   :  1;
        unsigned int partid1_replacement_policies :  3;
        unsigned int reserved_1                   :  1;
        unsigned int partid2_replacement_policies :  3;
        unsigned int reserved_2                   :  1;
        unsigned int partid3_replacement_policies :  3;
        unsigned int reserved_3                   :  1;
        unsigned int partid4_replacement_policies :  3;
        unsigned int reserved_4                   :  1;
        unsigned int partid5_replacement_policies :  3;
        unsigned int reserved_5                   :  1;
        unsigned int partid6_replacement_policies :  3;
        unsigned int reserved_6                   :  1;
        unsigned int partid7_replacement_policies :  3;
        unsigned int reserved_7                   :  1;
    } reg;
} uha_cfg_partid_replacement_policy0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_replacement_policies  :  3;
        unsigned int reserved_0                    :  1;
        unsigned int partid9_replacement_policies  :  3;
        unsigned int reserved_1                    :  1;
        unsigned int partid10_replacement_policies :  3;
        unsigned int reserved_2                    :  1;
        unsigned int partid11_replacement_policies :  3;
        unsigned int reserved_3                    :  1;
        unsigned int partid12_replacement_policies :  3;
        unsigned int reserved_4                    :  1;
        unsigned int partid13_replacement_policies :  3;
        unsigned int reserved_5                    :  1;
        unsigned int partid14_replacement_policies :  3;
        unsigned int reserved_6                    :  1;
        unsigned int partid15_replacement_policies :  3;
        unsigned int reserved_7                    :  1;
    } reg;
} uha_cfg_partid_replacement_policy1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_replacement_policies :  3;
        unsigned int reserved_0                    :  1;
        unsigned int partid17_replacement_policies :  3;
        unsigned int reserved_1                    :  1;
        unsigned int partid18_replacement_policies :  3;
        unsigned int reserved_2                    :  1;
        unsigned int partid19_replacement_policies :  3;
        unsigned int reserved_3                    :  1;
        unsigned int partid20_replacement_policies :  3;
        unsigned int reserved_4                    :  1;
        unsigned int partid21_replacement_policies :  3;
        unsigned int reserved_5                    :  1;
        unsigned int partid22_replacement_policies :  3;
        unsigned int reserved_6                    :  1;
        unsigned int partid23_replacement_policies :  3;
        unsigned int reserved_7                    :  1;
    } reg;
} uha_cfg_partid_replacement_policy2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_replacement_policies :  3;
        unsigned int reserved_0                    :  1;
        unsigned int partid25_replacement_policies :  3;
        unsigned int reserved_1                    :  1;
        unsigned int partid26_replacement_policies :  3;
        unsigned int reserved_2                    :  1;
        unsigned int partid27_replacement_policies :  3;
        unsigned int reserved_3                    :  1;
        unsigned int partid28_replacement_policies :  3;
        unsigned int reserved_4                    :  1;
        unsigned int partid29_replacement_policies :  3;
        unsigned int reserved_5                    :  1;
        unsigned int partid30_replacement_policies :  3;
        unsigned int reserved_6                    :  1;
        unsigned int partid31_replacement_policies :  3;
        unsigned int reserved_7                    :  1;
    } reg;
} uha_cfg_partid_replacement_policy3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_read_alloc_mode :  4;
        unsigned int partid1_read_alloc_mode :  4;
        unsigned int partid2_read_alloc_mode :  4;
        unsigned int partid3_read_alloc_mode :  4;
        unsigned int partid4_read_alloc_mode :  4;
        unsigned int partid5_read_alloc_mode :  4;
        unsigned int partid6_read_alloc_mode :  4;
        unsigned int partid7_read_alloc_mode :  4;
    } reg;
} uha_cfg_partid_read_alloc_mode0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_read_alloc_mode  :  4;
        unsigned int partid9_read_alloc_mode  :  4;
        unsigned int partid10_read_alloc_mode :  4;
        unsigned int partid11_read_alloc_mode :  4;
        unsigned int partid12_read_alloc_mode :  4;
        unsigned int partid13_read_alloc_mode :  4;
        unsigned int partid14_read_alloc_mode :  4;
        unsigned int partid15_read_alloc_mode :  4;
    } reg;
} uha_cfg_partid_read_alloc_mode1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_read_alloc_mode :  4;
        unsigned int partid17_read_alloc_mode :  4;
        unsigned int partid18_read_alloc_mode :  4;
        unsigned int partid19_read_alloc_mode :  4;
        unsigned int partid20_read_alloc_mode :  4;
        unsigned int partid21_read_alloc_mode :  4;
        unsigned int partid22_read_alloc_mode :  4;
        unsigned int partid23_read_alloc_mode :  4;
    } reg;
} uha_cfg_partid_read_alloc_mode2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_read_alloc_mode :  4;
        unsigned int partid25_read_alloc_mode :  4;
        unsigned int partid26_read_alloc_mode :  4;
        unsigned int partid27_read_alloc_mode :  4;
        unsigned int partid28_read_alloc_mode :  4;
        unsigned int partid29_read_alloc_mode :  4;
        unsigned int partid30_read_alloc_mode :  4;
        unsigned int partid31_read_alloc_mode :  4;
    } reg;
} uha_cfg_partid_read_alloc_mode3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_write_alloc_mode :  4;
        unsigned int partid1_write_alloc_mode :  4;
        unsigned int partid2_write_alloc_mode :  4;
        unsigned int partid3_write_alloc_mode :  4;
        unsigned int partid4_write_alloc_mode :  4;
        unsigned int partid5_write_alloc_mode :  4;
        unsigned int partid6_write_alloc_mode :  4;
        unsigned int partid7_write_alloc_mode :  4;
    } reg;
} uha_cfg_partid_write_alloc_mode0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_write_alloc_mode  :  4;
        unsigned int partid9_write_alloc_mode  :  4;
        unsigned int partid10_write_alloc_mode :  4;
        unsigned int partid11_write_alloc_mode :  4;
        unsigned int partid12_write_alloc_mode :  4;
        unsigned int partid13_write_alloc_mode :  4;
        unsigned int partid14_write_alloc_mode :  4;
        unsigned int partid15_write_alloc_mode :  4;
    } reg;
} uha_cfg_partid_write_alloc_mode1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_write_alloc_mode :  4;
        unsigned int partid17_write_alloc_mode :  4;
        unsigned int partid18_write_alloc_mode :  4;
        unsigned int partid19_write_alloc_mode :  4;
        unsigned int partid20_write_alloc_mode :  4;
        unsigned int partid21_write_alloc_mode :  4;
        unsigned int partid22_write_alloc_mode :  4;
        unsigned int partid23_write_alloc_mode :  4;
    } reg;
} uha_cfg_partid_write_alloc_mode2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_write_alloc_mode :  4;
        unsigned int partid25_write_alloc_mode :  4;
        unsigned int partid26_write_alloc_mode :  4;
        unsigned int partid27_write_alloc_mode :  4;
        unsigned int partid28_write_alloc_mode :  4;
        unsigned int partid29_write_alloc_mode :  4;
        unsigned int partid30_write_alloc_mode :  4;
        unsigned int partid31_write_alloc_mode :  4;
    } reg;
} uha_cfg_partid_write_alloc_mode3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_alloc_policy_sel_ena : 32;
    } reg;
} uha_cfg_partid_alloc_policy_sel_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_spc_rd_dramc_ena :  1;
        unsigned int reserved_0              : 31;
    } reg;
} uha_cfg_partid_spc_rd_dramc_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int same_partid_replace_ena : 32;
    } reg;
} uha_cfg_same_partid_replace_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int same_pri_sticky_ena : 32;
    } reg;
} uha_cfg_same_pri_sticky_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_bypassuha_ena : 32;
    } reg;
} uha_cfg_partid_bypassuha_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_reserved_num_single :  8;
        unsigned int reserved_0              : 24;
    } reg;
} uha_cfg_pcq_reserved_num_single_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_reserved_num_double :  8;
        unsigned int reserved_0              : 24;
    } reg;
} uha_cfg_pcq_reserved_num_double_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wtb_reserved_num :  6;
        unsigned int reserved_0       : 26;
    } reg;
} uha_cfg_wtb_resetved_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wvb_reserved_num :  6;
        unsigned int reserved_0       : 26;
    } reg;
} uha_cfg_wvb_reserved_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeunique_alloc_mode :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_writeunique_alloc_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_rd_sw_initial_rrpv  :  2;
        unsigned int partid1_rd_sw_initial_rrpv  :  2;
        unsigned int partid2_rd_sw_initial_rrpv  :  2;
        unsigned int partid3_rd_sw_initial_rrpv  :  2;
        unsigned int partid4_rd_sw_initial_rrpv  :  2;
        unsigned int partid5_rd_sw_initial_rrpv  :  2;
        unsigned int partid6_rd_sw_initial_rrpv  :  2;
        unsigned int partid7_rd_sw_initial_rrpv  :  2;
        unsigned int partid8_rd_sw_initial_rrpv  :  2;
        unsigned int partid9_rd_sw_initial_rrpv  :  2;
        unsigned int partid10_rd_sw_initial_rrpv :  2;
        unsigned int partid11_rd_sw_initial_rrpv :  2;
        unsigned int partid12_rd_sw_initial_rrpv :  2;
        unsigned int partid13_rd_sw_initial_rrpv :  2;
        unsigned int partid14_rd_sw_initial_rrpv :  2;
        unsigned int partid15_rd_sw_initial_rrpv :  2;
    } reg;
} uha_cfg_partid_rd_sw_initial_rrpv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_rd_sw_initial_rrpv :  2;
        unsigned int partid17_rd_sw_initial_rrpv :  2;
        unsigned int partid18_rd_sw_initial_rrpv :  2;
        unsigned int partid19_rd_sw_initial_rrpv :  2;
        unsigned int partid20_rd_sw_initial_rrpv :  2;
        unsigned int partid21_rd_sw_initial_rrpv :  2;
        unsigned int partid22_rd_sw_initial_rrpv :  2;
        unsigned int partid23_rd_sw_initial_rrpv :  2;
        unsigned int partid24_rd_sw_initial_rrpv :  2;
        unsigned int partid25_rd_sw_initial_rrpv :  2;
        unsigned int partid26_rd_sw_initial_rrpv :  2;
        unsigned int partid27_rd_sw_initial_rrpv :  2;
        unsigned int partid28_rd_sw_initial_rrpv :  2;
        unsigned int partid29_rd_sw_initial_rrpv :  2;
        unsigned int partid30_rd_sw_initial_rrpv :  2;
        unsigned int partid31_rd_sw_initial_rrpv :  2;
    } reg;
} uha_cfg_partid_rd_sw_initial_rrpv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_wr_sw_initial_rrpv  :  2;
        unsigned int partid1_wr_sw_initial_rrpv  :  2;
        unsigned int partid2_wr_sw_initial_rrpv  :  2;
        unsigned int partid3_wr_sw_initial_rrpv  :  2;
        unsigned int partid4_wr_sw_initial_rrpv  :  2;
        unsigned int partid5_wr_sw_initial_rrpv  :  2;
        unsigned int partid6_wr_sw_initial_rrpv  :  2;
        unsigned int partid7_wr_sw_initial_rrpv  :  2;
        unsigned int partid8_wr_sw_initial_rrpv  :  2;
        unsigned int partid9_wr_sw_initial_rrpv  :  2;
        unsigned int partid10_wr_sw_initial_rrpv :  2;
        unsigned int partid11_wr_sw_initial_rrpv :  2;
        unsigned int partid12_wr_sw_initial_rrpv :  2;
        unsigned int partid13_wr_sw_initial_rrpv :  2;
        unsigned int partid14_wr_sw_initial_rrpv :  2;
        unsigned int partid15_wr_sw_initial_rrpv :  2;
    } reg;
} uha_cfg_partid_wr_sw_initial_rrpv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_wr_sw_initial_rrpv :  2;
        unsigned int partid17_wr_sw_initial_rrpv :  2;
        unsigned int partid18_wr_sw_initial_rrpv :  2;
        unsigned int partid19_wr_sw_initial_rrpv :  2;
        unsigned int partid20_wr_sw_initial_rrpv :  2;
        unsigned int partid21_wr_sw_initial_rrpv :  2;
        unsigned int partid22_wr_sw_initial_rrpv :  2;
        unsigned int partid23_wr_sw_initial_rrpv :  2;
        unsigned int partid24_wr_sw_initial_rrpv :  2;
        unsigned int partid25_wr_sw_initial_rrpv :  2;
        unsigned int partid26_wr_sw_initial_rrpv :  2;
        unsigned int partid27_wr_sw_initial_rrpv :  2;
        unsigned int partid28_wr_sw_initial_rrpv :  2;
        unsigned int partid29_wr_sw_initial_rrpv :  2;
        unsigned int partid30_wr_sw_initial_rrpv :  2;
        unsigned int partid31_wr_sw_initial_rrpv :  2;
    } reg;
} uha_cfg_partid_wr_sw_initial_rrpv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl0 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl1 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl2 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl3 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl4 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl5 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl6 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_lvl7 : 32;
    } reg;
} uha_cfg_vwdb_th_lvl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_sel :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_vwdb_th_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sequential_hint_support_ena :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} uha_cfg_sequential_hint_support_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_support_ena :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_vwdb_support_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ecc_err_insert_en :  1;
        unsigned int reserved_0           : 31;
    } reg;
} uha_cfg_sw_ecc_err_insert_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ecc_err_insert_type :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_sw_ecc_err_insert_type_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ecc_err_insert_set : 13;
        unsigned int reserved_0            : 19;
    } reg;
} uha_cfg_sw_ecc_err_insert_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ecc_err_insert_way_map : 32;
    } reg;
} uha_cfg_sw_ecc_err_insert_way_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_token_use2_reserved :  8;
        unsigned int reserved_0              : 24;
    } reg;
} uha_cfg_pcq_token_use2_reserved_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_inarb_qos_th :  4;
        unsigned int reserved_0          : 28;
    } reg;
} uha_cfg_cfgcmo_inarb_qos_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeevict_hit_acpu_access_dis_intr_ena :  1;
        unsigned int reserved_0                              : 31;
    } reg;
} uha_cfg_writeevict_hit_acpu_access_dis_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsu_rd_hit_acpu_access_dis_intr_ena :  1;
        unsigned int reserved_0                          : 31;
    } reg;
} uha_cfg_dsu_rd_hit_acpu_access_dis_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsu_wr_hit_acpu_access_dis_intr_ena :  1;
        unsigned int reserved_0                          : 31;
    } reg;
} uha_cfg_dsu_wr_hit_acpu_access_dis_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeevict_hit_acpu_access_ena_intr_ena :  1;
        unsigned int reserved_0                              : 31;
    } reg;
} uha_cfg_writeevict_hit_acpu_access_ena_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_single_err_intr_ena :  1;
        unsigned int reserved_0              : 31;
    } reg;
} uha_cfg_tag_single_err_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_single_err_waterlvl :  5;
        unsigned int reserved_0              : 27;
    } reg;
} uha_cfg_tag_single_err_waterlvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_single_err_cnt :  5;
        unsigned int reserved_0         : 27;
    } reg;
} uha_cfg_tag_single_err_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_single_err_cnt_clr :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_tag_single_err_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hit_diff_partid_intr_ena :  1;
        unsigned int reserved_0               : 31;
    } reg;
} uha_cfg_hit_diff_partid_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_invalid_en :  1;
        unsigned int reserved_0     : 31;
    } reg;
} uha_cfg_tag_invalid_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_invalid_way_map : 32;
    } reg;
} uha_cfg_tag_invalid_way_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_invalid_done :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_tag_invalid_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int brrip_th   : 16;
        unsigned int reserved_0 : 16;
    } reg;
} uha_cfg_brrip_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bip_th     : 16;
        unsigned int reserved_0 : 16;
    } reg;
} uha_cfg_bip_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cov_cupcmo_cleansh_ena :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_cov_cupcmo_cleansh_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt : 17;
        unsigned int reserved_0         : 15;
    } reg;
} uha_cfg_uha_dirty_line_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt : 17;
        unsigned int reserved_0                  : 15;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt_ena :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_uha_dirty_line_cnt_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt_clr :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_uha_dirty_line_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt_ena :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt_clr :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int same_addr_diff_ns_intr_ena :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} uha_cfg_same_addr_diff_ns_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_quota_cnt_clr : 32;
    } reg;
} uha_cfg_partid_quota_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_rd_sw_replacement_ena : 32;
    } reg;
} uha_cfg_partid_rd_sw_replacement_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_wr_sw_replacement_ena : 32;
    } reg;
} uha_cfg_partid_wr_sw_replacement_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeunique_sw_replacement_ena :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} uha_cfg_writeunique_sw_replacement_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeunique_sw_initial_rrpv :  2;
        unsigned int reserved_0                  : 30;
    } reg;
} uha_cfg_writeunique_sw_initial_rrpv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int writeunique_dyn_modified_ena :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} uha_cfg_writeunique_dyn_modified_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int victim_waybind_priority_ena : 32;
    } reg;
} uha_cfg_victim_waybind_priority_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int victim_same_rrpv_clean_first_ena : 32;
    } reg;
} uha_cfg_victim_same_rrpv_clean_first_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt_partid_sel : 32;
    } reg;
} uha_cfg_uha_dirty_line_cnt_partid_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt_partid_sel : 32;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_partid_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_line_cnt : 32;
    } reg;
} uha_cfg_uha_line_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_line_cnt_ena :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_uha_line_cnt_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_line_cnt_clr :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_uha_line_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th_iso_en :  1;
        unsigned int reserved_0     : 31;
    } reg;
} uha_cfg_vwdb_th_iso_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_th    :  8;
        unsigned int reserved_0 : 24;
    } reg;
} uha_cfg_vwdb_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl0 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl1 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl2 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl3 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl4 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl5 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl6 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_up_waterlvl7 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_up_waterlvl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl0 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl1 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl2 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl3 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl4 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl5 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl6 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urgency_lvl_dn_waterlvl7 : 32;
    } reg;
} uha_cfg_vwdb_urgency_lvl_dn_waterlvl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pure_victim_ena : 32;
    } reg;
} uha_cfg_pure_victim_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int drq_waterlvl_qnap :  5;
        unsigned int reserved_0        : 27;
    } reg;
} uha_cfg_drq_waterlvl_qnap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_line_cnt_sw_upd_ena : 32;
    } reg;
} uha_cfg_partid_line_cnt_sw_upd_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid0_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid1_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid2_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid3_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid4_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid5_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid6_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid7_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid8_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid9_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid10_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid11_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid12_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid13_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid14_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid15_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid16_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid17_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid18_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid19_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid20_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid21_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid22_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid23_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid24_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid25_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid26_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid27_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid28_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid29_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid30_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_partid31_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt_sw_upd_ena :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_uha_dirty_line_cnt_sw_upd_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_dirty_line_cnt_sw_upd_value : 17;
        unsigned int reserved_0                      : 15;
    } reg;
} uha_cfg_uha_dirty_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt_sw_upd_ena :  1;
        unsigned int reserved_0                             : 31;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_sw_upd_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_rrpv_max_dirty_line_cnt_sw_upd_value : 17;
        unsigned int reserved_0                               : 15;
    } reg;
} uha_cfg_uha_rrpv_max_dirty_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_line_cnt_sw_upd_ena :  1;
        unsigned int reserved_0              : 31;
    } reg;
} uha_cfg_uha_line_cnt_sw_upd_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_line_cnt_sw_upd_value : 32;
    } reg;
} uha_cfg_uha_line_cnt_sw_upd_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nondsu_cfg_dis_hit_dsu_intr_ena :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} uha_cfg_nondsu_cfg_dis_hit_dsu_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_double_ecc_err_intr_ena :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} uha_cfg_tag_double_ecc_err_intr_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2dramc_reg_rd_lat_o :  1;
        unsigned int cfg2dramc_reg_wr_lat_o :  2;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_drmac_lat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2dramc_reg_rw_interleave_o :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_dramc_rw_interleave_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc2cfg_reg_received_i :  1;
        unsigned int reserved_0               : 31;
    } reg;
} uha_cfg_dramc_lat_receive_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int drmac_db_byp_disable :  1;
        unsigned int reserved_0           :  3;
        unsigned int dramc_tp_byp_disable :  1;
        unsigned int reserved_1           : 27;
    } reg;
} uha_cfg_dramc_byp_disable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2dramc_reg_eccerror_inject_o :  2;
        unsigned int reserved_0                      : 30;
    } reg;
} uha_cfg_dramc_eccerror_inject_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsp_dat_err :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_rsp_dat_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_cancel_d1_en :  1;
        unsigned int reserved_0         : 31;
    } reg;
} uha_cfg_dramc_cancel_d1_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_clk_stretch_en :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uha_cfg_dramc_dmem_clk_stretch_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2db_edfs_bypass_en_o :  1;
        unsigned int reserved_0              : 31;
    } reg;
} uha_cfg_mst_edfs_bypass_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2db_eccerror_inject_o :  2;
        unsigned int reserved_0               : 30;
    } reg;
} uha_cfg_db_eccerror_inject_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pcq_evict_qos_o :  4;
        unsigned int reserved_0          : 28;
    } reg;
} uha_cfg_uha_evict_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pcq_icq_cfg_cmo_retry_block_o :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} uha_cfg_icq_cfg_cmo_retry_block_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pcq_retry_block_o :  1;
        unsigned int reserved_0            : 31;
    } reg;
} uha_cfg_pcq_retry_block_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_pending_token_th :  6;
        unsigned int reserved_0           : 26;
    } reg;
} uha_cfg_pcq_pending_token_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ras_timeout_lineras_timeout_line : 32;
    } reg;
} uha_cfg_ras_timeout_lineras_timeout_line_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ras_sec_report_thd :  6;
        unsigned int reserved_0         : 26;
    } reg;
} uha_cfg_ras_sec_report_thd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sec_error_report_enablesec_error_report_enable :  1;
        unsigned int reserved_0                                     : 31;
    } reg;
} uha_cfg_sec_err_report_enable_esec_err_report_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int we_dsu_hit_cfg_error_resp_ena :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_we_dsu_hit_cfg_err_resp_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_dsu_hit_cfg_error_resp_ena :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_rd_dsu_hit_cfg_err_resp_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ot_dsu_hit_cfg_error_resp_ena :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_ot_dsu_hit_cfg_error_resp_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_ras_mem_dec_report_en :  1;
        unsigned int reserved_0                : 31;
    } reg;
} uha_cfg_pcq_ras_mem_dec_report_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_ras_overpkg_error_report_en :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} uha_cfg_pcq_ras_overpkg_error_report_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_ras_bus_error_report_en :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} uha_cfg_pcq_ras_bus_error_report_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                   :  4;
        unsigned int transclass_allowretry_enable :  8;
        unsigned int reserved_1                   : 20;
    } reg;
} uha_cfg_m_transclass_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass0_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass0_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass0_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass1_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass1_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass1_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass2_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass2_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass2_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass3_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass3_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass3_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass4_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass4_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass4_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass5_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass5_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass5_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass6_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass6_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass6_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass7_pcgrt_thrd : 10;
        unsigned int reserved_0             :  6;
        unsigned int transclass7_retry_thrd : 10;
        unsigned int reserved_1             :  6;
    } reg;
} uha_cfg_m_transclass7_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass_rty_timeout_enable :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_m_transclass_rty_tmo_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss0_rty_timeout : 16;
        unsigned int transcalss0_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass0_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss1_rty_timeout : 16;
        unsigned int transcalss1_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass1_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss2_rty_timeout : 16;
        unsigned int transcalss2_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass2_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss3_rty_timeout : 16;
        unsigned int transcalss3_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass3_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss4_rty_timeout : 16;
        unsigned int transcalss4_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass4_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss5_rty_timeout : 16;
        unsigned int transcalss5_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass5_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss6_rty_timeout : 16;
        unsigned int transcalss6_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass6_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transcalss7_rty_timeout : 16;
        unsigned int transcalss7_pri         :  3;
        unsigned int reserved_0              : 13;
    } reg;
} uha_cfg_m_transclass7_rty_tmo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_bypass_enable :  1;
        unsigned int reserved_0        : 31;
    } reg;
} uha_cfg_m_icq_bypass_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_sch_timer        : 28;
        unsigned int icq_sch_timer_enable :  1;
        unsigned int reserved_0           :  3;
    } reg;
} uha_cfg_m_icq_sch_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_force_clr_hzd_flag :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_m_icq_force_clr_hzd_flag_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int erf_cbusy_mode :  2;
        unsigned int reserved_0     : 30;
    } reg;
} uha_cfg_m_erf_cbusy_mode_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl_mode :  1;
        unsigned int reserved_0        :  3;
        unsigned int ecfm_fc_ena       :  1;
        unsigned int reserved_1        :  3;
        unsigned int ecfm_fc_mod       :  2;
        unsigned int reserved_2        : 22;
    } reg;
} uha_cfg_m_ecfm_fc_mode_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl0_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl0_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl0_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl0_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl0_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl0_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl0_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy0_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy0_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl1_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl1_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl1_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl1_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl1_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl1_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl1_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy1_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy1_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl2_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl2_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl2_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl2_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl2_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl2_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl2_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy2_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy2_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl3_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl3_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl3_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl3_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl3_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl3_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl3_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy3_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy3_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl4_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl4_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl4_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl4_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl4_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl4_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl4_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy4_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy4_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl5_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl5_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl5_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl5_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl5_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl5_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl5_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy5_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy5_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl6_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl6_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl6_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl6_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl6_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl6_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl6_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy6_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy6_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl7_bw_tgt  : 10;
        unsigned int reserved_0            :  6;
        unsigned int ecfm_urg_lvl7_osd_tgt : 10;
        unsigned int reserved_1            :  6;
    } reg;
} uha_cfg_m_ecfm_urg_lvl7_bw_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl7_bw_sat : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_m_ecfm_urg_lvl7_bw_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_urg_lvl7_bw_scale :  3;
        unsigned int reserved_0             : 29;
    } reg;
} uha_cfg_m_ecfm_urg_lvl7_bw_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_cbusy7_urg_lvl :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_m_ecfm_cbusy7_urg_lvl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level0_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level0_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level0_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level1_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level1_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level1_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level2_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level2_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level2_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level3_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level3_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level3_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level4_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level4_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level4_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level5_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level5_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level5_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level6_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level6_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level6_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_urgency_level7_thrd      :  8;
        unsigned int reserved_0                    :  8;
        unsigned int urgg_urgency_level7_high_thrd :  8;
        unsigned int reserved_1                    :  8;
    } reg;
} uha_cfg_m_urgg_urgency_level7_thrd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_slow_wakeup_enable :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_icq_slow_wakeup_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_slow_wakeup_waterline :  6;
        unsigned int reserved_0                : 26;
    } reg;
} uha_cfg_icq_slow_wakeup_waterline_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_slow_wakeup_qos :  3;
        unsigned int reserved_0          : 29;
    } reg;
} uha_cfg_icq_slow_wakeup_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_slow_wakeup_timer : 28;
        unsigned int reserved_0            :  4;
    } reg;
} uha_cfg_icq_slow_wakeup_timer_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_transclass :  4;
        unsigned int reserved_0      : 28;
    } reg;
} uha_cfg_ecfm_transclass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_pwr_policy  :  1;
        unsigned int lp_sleep_level :  1;
        unsigned int reserved_0     : 30;
    } reg;
} uha_cfg_lp_pwpr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_sta_up   :  1;
        unsigned int reserved_0  :  3;
        unsigned int lp_sta_tmem :  1;
        unsigned int reserved_1  :  3;
        unsigned int lp_sta_wg   :  4;
        unsigned int reserved_2  : 20;
    } reg;
} uha_cfg_lp_sta_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_sta_req :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_lp_sta_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_sta_done :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_lp_sta_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dyn_dmem_en   :  1;
        unsigned int reserved_0    :  3;
        unsigned int dmem_ls2ds_en :  1;
        unsigned int reserved_1    :  3;
        unsigned int dyn_tmem_en   :  1;
        unsigned int reserved_2    :  3;
        unsigned int tmem_ls2ds_en :  1;
        unsigned int reserved_3    : 19;
    } reg;
} uha_cfg_lp_dyn_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dyn_dmem_timer : 32;
    } reg;
} uha_cfg_lp_dyn_dmem_timer_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_ls_idle_time : 32;
    } reg;
} uha_cfg_lp_dmem_ls_idle_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dyn_tmem_timer : 32;
    } reg;
} uha_cfg_lp_dyn_tmem_timer_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_ls_idle_time : 32;
    } reg;
} uha_cfg_lp_tmem_ls_idle_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_fastwake_enable :  1;
        unsigned int reserved_0          :  3;
        unsigned int dmem_ds2ls_en       :  1;
        unsigned int reserved_1          : 27;
    } reg;
} uha_cfg_lp_cpu_fastwake_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_wg0_state :  2;
        unsigned int reserved_0     :  2;
        unsigned int dmem_wg1_state :  2;
        unsigned int reserved_1     :  2;
        unsigned int dmem_wg2_state :  2;
        unsigned int reserved_2     :  2;
        unsigned int dmem_wg3_state :  2;
        unsigned int reserved_3     : 18;
    } reg;
} uha_cfg_lp_dmem_wg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_state :  2;
        unsigned int reserved_0 : 30;
    } reg;
} uha_cfg_lp_tmem_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_ce2lp_time :  3;
        unsigned int reserved_0      : 29;
    } reg;
} uha_cfg_lp_dmem_ce2lp_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_sdwkds_time : 16;
        unsigned int reserved_0       : 16;
    } reg;
} uha_cfg_lp_dmem_sdwkds_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_ls2k2clk_time : 16;
        unsigned int reserved_0         : 16;
    } reg;
} uha_cfg_lp_dmem_lswk2clk_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_enter_ls_time : 16;
        unsigned int reserved_0         : 16;
    } reg;
} uha_cfg_lp_dmem_enter_ls_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_quit_sd_time : 32;
    } reg;
} uha_cfg_lp_dmem_quit_sd_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_quit_ds_time : 32;
    } reg;
} uha_cfg_lp_dmem_quit_ds_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_ce2lp_time :  3;
        unsigned int reserved_0      : 29;
    } reg;
} uha_cfg_lp_tmem_ce2lp_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_sdwkds_time : 16;
        unsigned int reserved_0       : 16;
    } reg;
} uha_cfg_lp_tmem_sdwkds_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_ls2k2clk_time : 16;
        unsigned int reserved_0         : 16;
    } reg;
} uha_cfg_lp_tmem_lswk2clk_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_enter_ls_time : 16;
        unsigned int reserved_0         : 16;
    } reg;
} uha_cfg_lp_tmem_enter_ls_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_quit_sd_time : 32;
    } reg;
} uha_cfg_lp_tmem_quit_sd_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_quit_ds_time : 32;
    } reg;
} uha_cfg_lp_tmem_quit_ds_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chain_enter_delay : 32;
    } reg;
} uha_cfg_lp_chain_enter_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chain_quit_delay : 32;
    } reg;
} uha_cfg_lp_chain_quit_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_init_done     :  1;
        unsigned int dmem_wg0_init_done :  1;
        unsigned int dmem_wg1_init_done :  1;
        unsigned int dmem_wg2_init_done :  1;
        unsigned int dmem_wg3_init_done :  1;
        unsigned int reserved_0         : 27;
    } reg;
} uha_cfg_lp_mem_init_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_ret_en  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_lp_ret_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_ret_done :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_lp_ret_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_wake_done :  1;
        unsigned int reserved_0   : 31;
    } reg;
} uha_cfg_lp_sw_wake_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int delay_sleep_time :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uha_cfg_lp_delay_sleep_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_qnap_en :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_lp_qnap_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_enter_ls_delay :  4;
        unsigned int dmem_quit_ls_delay  :  4;
        unsigned int tmem_enter_ls_delay :  4;
        unsigned int tmem_quit_ls_delay  :  4;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_lp_chain_ls_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chain_enter_delay_bps :  1;
        unsigned int reserved_0            :  3;
        unsigned int chain_quit_delay_bps  :  1;
        unsigned int reserved_1            :  3;
        unsigned int chain_bps             :  1;
        unsigned int reserved_2            :  3;
        unsigned int lp_dmem_enter_ls_bps  :  1;
        unsigned int reserved_3            :  3;
        unsigned int lp_dmem_quit_ls_bps   :  1;
        unsigned int reserved_4            :  3;
        unsigned int lp_tmem_enter_ls_bps  :  1;
        unsigned int reserved_5            :  3;
        unsigned int lp_tmem_quit_ls_bps   :  1;
        unsigned int reserved_6            :  7;
    } reg;
} uha_cfg_lp_chain_delay_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_soft_reset :  1;
        unsigned int reserved_0    : 31;
    } reg;
} uha_cfg_lp_soft_reset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_dmem_ds2ls_delay : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_lp_dmem_ds2ls_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0       :  4;
        unsigned int top_ckg_idle_dly :  4;
        unsigned int reserved_1       : 24;
    } reg;
} uha_cfg_top_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_clken  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_top_clken_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int tp_inarb_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_tp_inarb_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int tp_tpipe_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_tp_tpipe_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  4;
        unsigned int tp_wtb_ckg_idle_dly :  4;
        unsigned int reserved_1          : 24;
    } reg;
} uha_cfg_tp_wtb_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int tp_vpipe_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_tp_vpipe_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  4;
        unsigned int tp_wvb_ckg_idle_dly :  4;
        unsigned int reserved_1          : 24;
    } reg;
} uha_cfg_tp_wvb_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  4;
        unsigned int tp_vcm_ckg_idle_dly :  4;
        unsigned int reserved_1          : 24;
    } reg;
} uha_cfg_tp_vcm_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  4;
        unsigned int tp_tgm_ckg_idle_dly :  4;
        unsigned int reserved_1          : 24;
    } reg;
} uha_cfg_tp_tgm_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int dramc_drq_ckg_idle_dly :  4;
        unsigned int reserved_1             : 24;
    } reg;
} uha_cfg_dramc_drq_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dramc_iq_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_dramc_iq_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dramc_br_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_dramc_br_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dramc_ob_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_dramc_ob_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  4;
        unsigned int dbmem_ckg_idle_dly :  4;
        unsigned int reserved_1         : 24;
    } reg;
} uha_cfg_db_mem_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int db_mbuf_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_db_mbuf_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  4;
        unsigned int db_rrs_ckg_idle_dly :  4;
        unsigned int reserved_1          : 24;
    } reg;
} uha_cfg_db_rrs_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int db_ctrl_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_db_ctrl_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int db_wbuf_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_db_wbuf_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int db_rbuf_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_db_rbuf_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int db_other_ckg_idle_dly :  4;
        unsigned int reserved_1            : 24;
    } reg;
} uha_cfg_db_other_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  4;
        unsigned int edfm_ckg_idle_dly :  4;
        unsigned int reserved_1        : 24;
    } reg;
} uha_cfg_edfm_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  4;
        unsigned int edfs_ckg_idle_dly :  4;
        unsigned int reserved_1        : 24;
    } reg;
} uha_cfg_edfs_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  4;
        unsigned int erfs_ckg_idle_dly :  4;
        unsigned int reserved_1        : 24;
    } reg;
} uha_cfg_erfs_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  4;
        unsigned int ecfm_ckg_idle_dly :  4;
        unsigned int reserved_1        : 24;
    } reg;
} uha_cfg_ecfm_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0       :  4;
        unsigned int icq_ckg_idle_dly :  4;
        unsigned int reserved_1       : 24;
    } reg;
} uha_cfg_icq_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int icq_buf_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_icq_buf_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int cfg2cmo_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_cmo_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0       :  4;
        unsigned int pcq_ckg_idle_dly :  4;
        unsigned int reserved_1       : 24;
    } reg;
} uha_cfg_pcq_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0      :  4;
        unsigned int lp_ckg_idle_dly :  4;
        unsigned int reserved_1      : 24;
    } reg;
} uha_cfg_lp_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu_clken  : 32;
    } reg;
} uha_cfg_pmu_clken_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0       :  4;
        unsigned int pmu_ckg_idle_dly :  4;
        unsigned int reserved_1       : 24;
    } reg;
} uha_cfg_pmu_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  4;
        unsigned int ecfm_fc_ckg_idle_dly :  4;
        unsigned int reserved_1           : 24;
    } reg;
} uha_cfg_ecfm_fc_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int cfg_other_ckg_idle_dly :  4;
        unsigned int reserved_1             : 24;
    } reg;
} uha_cfg_cfg_other_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_ckg_bps       :  1;
        unsigned int tp_inarb_ckg_bps  :  1;
        unsigned int tp_tpipe_ckg_bps  :  1;
        unsigned int tp_wtb_ckg_bps    :  1;
        unsigned int tp_vpipe_ckg_bps  :  1;
        unsigned int tp_wvb_ckg_bps    :  1;
        unsigned int tp_vcm_ckg_bps    :  1;
        unsigned int tp_tgm_ckg_bps    :  1;
        unsigned int dramc_drq_ckg_bps :  1;
        unsigned int dramc_iq_ckg_bps  :  1;
        unsigned int dramc_br_ckg_bps  :  1;
        unsigned int dramc_ob_ckg_bps  :  1;
        unsigned int dbmem_ckg_bps     :  1;
        unsigned int db_mbuf_ckg_bps   :  1;
        unsigned int db_rrs_ckg_bps    :  1;
        unsigned int db_ctrl_ckg_bps   :  1;
        unsigned int db_wbuf_ckg_bps   :  1;
        unsigned int db_rbuf_ckg_bps   :  1;
        unsigned int db_other_ckg_bps  :  1;
        unsigned int edfm_ckg_bps      :  1;
        unsigned int edfs_ckg_bps      :  1;
        unsigned int erfs_ckg_bps      :  1;
        unsigned int ecfm_ckg_bps      :  1;
        unsigned int icq_ckg_bps       :  1;
        unsigned int icq_buf_ckg_bps   :  1;
        unsigned int cfg2cmo_ckg_bps   :  1;
        unsigned int pcq_ckg_bps       :  1;
        unsigned int lp_ckg_bps        :  1;
        unsigned int dbg_ckg_bps       :  1;
        unsigned int pmu_ckg_bps       :  1;
        unsigned int ecfm_fc_ckg_bps   :  1;
        unsigned int cfg_other_ckg_bps :  1;
    } reg;
} uha_cfg_uha_ckg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_cfg_bps :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_bps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_tag_grp0_inst0_ram_ctrl_0 : 32;
    } reg;
} uha_cfg_uha_tag_grp0_inst0_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_tag_grp0_inst0_ram_ctrl_1 : 32;
    } reg;
} uha_cfg_uha_tag_grp0_inst0_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_tag_grp0_inst0_ram_ctrl_2 : 32;
    } reg;
} uha_cfg_uha_tag_grp0_inst0_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_victim_inst0_ram_ctrl_0 : 32;
    } reg;
} uha_cfg_uha_victim_inst0_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_victim_inst0_ram_ctrl_1 : 32;
    } reg;
} uha_cfg_uha_victim_inst0_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_victim_inst0_ram_ctrl_2 : 32;
    } reg;
} uha_cfg_uha_victim_inst0_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst0_ram_ctrl_0 : 32;
    } reg;
} uha_cfg_uha_data_inst0_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst0_ram_ctrl_1 : 32;
    } reg;
} uha_cfg_uha_data_inst0_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst0_ram_ctrl_2 : 32;
    } reg;
} uha_cfg_uha_data_inst0_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst1_ram_ctrl_0 : 32;
    } reg;
} uha_cfg_uha_data_inst1_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst1_ram_ctrl_1 : 32;
    } reg;
} uha_cfg_uha_data_inst1_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_inst1_ram_ctrl_2 : 32;
    } reg;
} uha_cfg_uha_data_inst1_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_db_inst0_ram_ctrl_0 : 32;
    } reg;
} uha_cfg_uha_db_inst0_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_db_inst0_ram_ctrl_1 : 32;
    } reg;
} uha_cfg_uha_db_inst0_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_db_inst0_ram_ctrl_2 : 32;
    } reg;
} uha_cfg_uha_db_inst0_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_inarb_dfx_sel :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uha_cfg_tp_dfx_inarb_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_inarb_dfx_info : 32;
    } reg;
} uha_cfg_tp_dfx_inarb_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_vpipe_dfx_sel :  4;
        unsigned int reserved_0       : 28;
    } reg;
} uha_cfg_tp_dfx_vpipe_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_vpipe_dfx_info : 32;
    } reg;
} uha_cfg_tp_dfx_vpipe_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wvb_dfx_sel :  5;
        unsigned int reserved_0     : 27;
    } reg;
} uha_cfg_tp_dfx_wvb_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wvb_dfx_info_1 : 32;
    } reg;
} uha_cfg_tp_dfx_wvb_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wvb_dfx_info_2 : 32;
    } reg;
} uha_cfg_tp_dfx_wvb_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wtb_dfx_sel :  5;
        unsigned int reserved_0     : 27;
    } reg;
} uha_cfg_tp_dfx_wtb_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wtb_dfx_info_1 : 32;
    } reg;
} uha_cfg_tp_dfx_wtb_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_wtb_dfx_info_2 : 32;
    } reg;
} uha_cfg_tp_dfx_wtb_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_first_ena :  1;
        unsigned int reserved_0            : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_first_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_probe_ena :  1;
        unsigned int reserved_0            : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_probe_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_partid_map : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_partid_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_opcode_msk :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_opcode_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_opcode :  8;
        unsigned int reserved_0         : 24;
    } reg;
} uha_cfg_tp_pipe_dfx_opcode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_vwdb_cfgcmo_ena :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_vwdb_cfgcmo_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_srcid_msk :  1;
        unsigned int reserved_0            : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_srcid_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_srcid : 16;
        unsigned int reserved_0        : 16;
    } reg;
} uha_cfg_tp_pipe_dfx_srcid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_addr_msk :  1;
        unsigned int reserved_0           : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_addr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_addr_l : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_addr_h : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_index_msk :  1;
        unsigned int reserved_0        : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_index_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_index : 13;
        unsigned int reserved_0        : 19;
    } reg;
} uha_cfg_tp_pipe_dfx_index_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_way_map : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_way_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_txnid_msk :  1;
        unsigned int reserved_0            : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_txnid_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_txnid : 12;
        unsigned int reserved_0        : 20;
    } reg;
} uha_cfg_tp_pipe_dfx_txnid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_hzd_msk :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_hzd_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_clr :  1;
        unsigned int reserved_0           : 31;
    } reg;
} uha_cfg_tp_pipe_dfx_info_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_type_sel :  4;
        unsigned int reserved_0           : 28;
    } reg;
} uha_cfg_tp_pipe_dfx_type_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_part_sel :  4;
        unsigned int reserved_0           : 28;
    } reg;
} uha_cfg_tp_pipe_dfx_part_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_vld_map :  8;
        unsigned int reserved_0               : 24;
    } reg;
} uha_cfg_tp_pipe_dfx_info_vld_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_0 : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_1 : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_2 : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_pipe_dfx_info_3 : 32;
    } reg;
} uha_cfg_tp_pipe_dfx_info3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp2cfg_wtb_ckg_state_eq    :  1;
        unsigned int tp2cfg_wtb_ckg_state_iq    :  1;
        unsigned int tp2cfg_wvb_ckg_state_eq    :  1;
        unsigned int tp2cfg_wvb_ckg_state_iq    :  1;
        unsigned int tp2cfg_tpipe_ckg_state_dfx :  1;
        unsigned int tp2cfg_tpipe_ckg_state_top :  1;
        unsigned int tp2cfg_tpipe_ckg_state_tc4 :  1;
        unsigned int tp2cfg_tpipe_ckg_state_tc3 :  1;
        unsigned int tp2cfg_tpipe_ckg_state_tc2 :  1;
        unsigned int tp2cfg_vpipe_ckg_state     :  1;
        unsigned int tp2cfg_inarb_ckg_state_tc1 :  1;
        unsigned int tp2cfg_inarb_ckg_state_top :  1;
        unsigned int tp2cfg_ckg_state_mbist     :  1;
        unsigned int reserved_0                 : 19;
    } reg;
} uha_cfg_tp_pipe_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp2cfg_tgm_ckg_state : 32;
    } reg;
} uha_cfg_tp_tgm_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp2cfg_vcm_ckg_state :  4;
        unsigned int reserved_0           : 28;
    } reg;
} uha_cfg_tp_vcm_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_drq_busy : 16;
        unsigned int reserved_0         : 16;
    } reg;
} uha_cfg_dramc_dfx_drq_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_drq_sel :  4;
        unsigned int reserved_0        : 28;
    } reg;
} uha_cfg_dramc_dfx_drq_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_drq_info0 : 32;
    } reg;
} uha_cfg_dramc_dfx_drq_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_drq_info1 : 32;
    } reg;
} uha_cfg_dramc_dfx_drq_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_drq_info2 : 32;
    } reg;
} uha_cfg_dramc_dfx_drq_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_iq_busy : 16;
        unsigned int reserved_0        : 16;
    } reg;
} uha_cfg_dramc_dfx_iq_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_iq_sel :  4;
        unsigned int reserved_0       : 28;
    } reg;
} uha_cfg_dramc_dfx_iq_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_iq_info0 : 32;
    } reg;
} uha_cfg_dramc_dfx_iq_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_iq_info1 : 32;
    } reg;
} uha_cfg_dramc_dfx_iq_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_iq_info2 : 32;
    } reg;
} uha_cfg_dramc_dfx_iq_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_br_busy : 16;
        unsigned int reserved_0        : 16;
    } reg;
} uha_cfg_dramc_dfx_br_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_br_sel :  4;
        unsigned int reserved_0       : 28;
    } reg;
} uha_cfg_dramc_dfx_br_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_br_info0 : 32;
    } reg;
} uha_cfg_dramc_dfx_br_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_br_info1 : 32;
    } reg;
} uha_cfg_dramc_dfx_br_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_br_info2 : 32;
    } reg;
} uha_cfg_dramc_dfx_br_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_ob_busy : 16;
        unsigned int reserved_0        : 16;
    } reg;
} uha_cfg_dramc_dfx_ob_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_ob_sel :  4;
        unsigned int reserved_0       : 28;
    } reg;
} uha_cfg_dramc_dfx_ob_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_ob_info0 : 32;
    } reg;
} uha_cfg_dramc_dfx_ob_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_dfx_ob_info1 : 32;
    } reg;
} uha_cfg_dramc_dfx_ob_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int drq_mask_bit           : 16;
        unsigned int drq_token_reserved_num :  5;
        unsigned int reserved_0             : 11;
    } reg;
} uha_cfg_dramc_drq_resize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_mask_bit : 16;
        unsigned int reserved_0  : 16;
    } reg;
} uha_cfg_dramc_ub_resize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc2cfg_ckg_u_ckg_drq       : 16;
        unsigned int dramc2cfg_ckg_u_ckg_drq_token :  1;
        unsigned int dramc2cfg_ckg_u_ckg_iq        :  8;
        unsigned int dramc2cfg_ckg_u_ckg_req_iq    :  1;
        unsigned int dramc2cfg_ckg_u_ckg_lat_cfg   :  1;
        unsigned int dramc2cfg_ckg_u_ckg_req_ob    :  1;
        unsigned int reserved_0                    :  4;
    } reg;
} uha_cfg_dramc_ckg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc2cfg_ckg_u_ckg_memi :  4;
        unsigned int dramc2cfg_ckg_u_ckg_memo :  4;
        unsigned int dramc2cfg_ckg_u_ckg_ob   : 12;
        unsigned int reserved_0               : 12;
    } reg;
} uha_cfg_dramc_ckg_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_swbuf_busy :  8;
        unsigned int reserved_0        : 24;
    } reg;
} uha_cfg_db_dfx_swbuf_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_swbuf_sel :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uha_cfg_db_dfx_swbuf_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_swbuf_info : 32;
    } reg;
} uha_cfg_db_dfx_swbuf_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mrbuf_busy :  8;
        unsigned int reserved_0        : 24;
    } reg;
} uha_cfg_db_dfx_mrbuf_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mrbuf_sel :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uha_cfg_db_dfx_mrbuf_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mrbuf_info : 32;
    } reg;
} uha_cfg_db_dfx_mrbuf_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mgbuf_busy :  8;
        unsigned int reserved_0        : 24;
    } reg;
} uha_cfg_db_dfx_mgbuf_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mgbuf_sel :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uha_cfg_db_dfx_mgbuf_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_mgbuf_info : 32;
    } reg;
} uha_cfg_db_dfx_mgbuf_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_rs_busy :  2;
        unsigned int reserved_0     : 30;
    } reg;
} uha_cfg_db_dfx_rs_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_rs_sel :  1;
        unsigned int reserved_0    : 31;
    } reg;
} uha_cfg_db_dfx_rs_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_rs_info : 32;
    } reg;
} uha_cfg_db_dfx_rs_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_ctrl_busy0 : 32;
    } reg;
} uha_cfg_db_dfx_ctrl_busy0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_ctrl_busy1 : 32;
    } reg;
} uha_cfg_db_dfx_ctrl_busy1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_ctrl_sel :  6;
        unsigned int reserved_0      : 26;
    } reg;
} uha_cfg_db_dfx_ctrl_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_dfx_ctrl_info : 32;
    } reg;
} uha_cfg_db_dfx_ctrl_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_slv_wrbuf_mask : 32;
    } reg;
} uha_cfg_db_slv_wrbuf_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_mst_rdbuf_mask : 32;
    } reg;
} uha_cfg_db_mst_rdbuf_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_merge_buf_mask : 32;
    } reg;
} uha_cfg_db_merge_buf_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db2cfg_u_db_ctrl_entry_ckg0 : 32;
    } reg;
} uha_cfg_db_ctrl_entry_ckg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db2cfg_u_db_ctrl_entry_ckg1 : 32;
    } reg;
} uha_cfg_db_ctrl_entry_ckg_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db2cfg_u_db_dramc_wr_ckg     :  1;
        unsigned int db2cfg_u_db_dbmem_ckg        :  1;
        unsigned int db2cfg_u_db_ctrl_ckg         :  1;
        unsigned int db2cfg_u_db_merge_buf_ckg    :  1;
        unsigned int db2cfg_u_db_rd_ckg           :  1;
        unsigned int db2cfg_u_db_req_rs_dramc_ckg :  1;
        unsigned int db2cfg_u_db_req_rs_edf_ckg   :  2;
        unsigned int db2cfg_u_db_wr_ckg           :  1;
        unsigned int reserved_0                   : 23;
    } reg;
} uha_cfg_db_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db2cfg_u_db_slv_wdat_buf_ckg :  8;
        unsigned int db2cfg_u_db_mst_rdat_buf_ckg :  8;
        unsigned int db2cfg_u_db_mb_entry_ckg     :  8;
        unsigned int reserved_0                   :  8;
    } reg;
} uha_cfg_db_buf_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mst_db_rxdat_vld_rdy :  1;
        unsigned int slv_db_rxdat_vld_rdy :  1;
        unsigned int pcq_db_edfm_vld_rdy  :  1;
        unsigned int pcq_db_edfs_vld_rdy  :  1;
        unsigned int pcq_db_dramc_vld_rdy :  1;
        unsigned int db_tp_token_req      :  1;
        unsigned int reserved_0           : 26;
    } reg;
} uha_cfg_db_vld_rdy_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_empty :  1;
        unsigned int icq_buf_full  :  1;
        unsigned int reserved_0    : 30;
    } reg;
} uha_cfg_icq_buf_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_busy : 32;
    } reg;
} uha_cfg_icq_buf_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_sel :  6;
        unsigned int reserved_0  : 26;
    } reg;
} uha_cfg_icq_buf_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_state :  6;
        unsigned int reserved_0    : 26;
    } reg;
} uha_cfg_icq_buf_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ecfm_vwdb_fifo_empty :  1;
        unsigned int ecfm_vwdb_fifo_full  :  1;
        unsigned int reserved_0           :  2;
        unsigned int ecfm_tp_fifo_empty   :  1;
        unsigned int ecfm_tp_fifo_full    :  1;
        unsigned int reserved_1           :  2;
        unsigned int ecfm_pcq_fifo_empty  :  1;
        unsigned int ecfm_pcq_fifo_full   :  1;
        unsigned int reserved_2           : 22;
    } reg;
} uha_cfg_ecfm_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int edfs_db_byp_fifo_empty :  1;
        unsigned int edfs_db_byp_fifo_full  :  1;
        unsigned int reserved_0             :  2;
        unsigned int edfs_db_fifo_empty     :  1;
        unsigned int edfs_db_fifo_full      :  1;
        unsigned int reserved_1             :  2;
        unsigned int edfs_dramc_fifo_empty  :  1;
        unsigned int edfs_dramc_fifo_full   :  1;
        unsigned int reserved_2             : 22;
    } reg;
} uha_cfg_edfs_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int edfm_fifo_empty :  1;
        unsigned int edfm_fifo_full  :  1;
        unsigned int reserved_0      : 30;
    } reg;
} uha_cfg_edfm_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int erfs_fifo_empty :  1;
        unsigned int erfs_fifo_full  :  1;
        unsigned int reserved_0      : 30;
    } reg;
} uha_cfg_erfs_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_rx_cup_cnt : 32;
    } reg;
} uha_cfg_icq_buf_rx_cup_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_rx_cmo_cnt : 32;
    } reg;
} uha_cfg_icq_buf_rx_cmo_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_rx_flush_cnt : 32;
    } reg;
} uha_cfg_icq_buf_rx_flush_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_tx_normal_cnt : 32;
    } reg;
} uha_cfg_icq_buf_tx_normal_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_tx_bypass_cnt : 32;
    } reg;
} uha_cfg_icq_buf_tx_bypass_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_retry_rx_cnt : 32;
    } reg;
} uha_cfg_icq_retry_rx_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_retry_tx_ack_cnt : 32;
    } reg;
} uha_cfg_icq_retry_tx_ack_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_retry_tx_pcrdt_cnt : 32;
    } reg;
} uha_cfg_icq_retry_tx_pcrdt_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_cnt : 16;
        unsigned int reserved_0  : 16;
    } reg;
} uha_cfg_icq_buf_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_fifo_empty :  1;
        unsigned int icq_rty_fifo_full  :  1;
        unsigned int reserved_0         : 30;
    } reg;
} uha_cfg_icq_rty_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_ent_empty :  1;
        unsigned int icq_rty_ent_full  :  1;
        unsigned int reserved_0        : 30;
    } reg;
} uha_cfg_icq_rty_ent_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_ent_sel : 16;
        unsigned int reserved_0      : 16;
    } reg;
} uha_cfg_icq_rty_ent_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_ent_info0 : 32;
    } reg;
} uha_cfg_icq_rty_ent_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_ent_info1 : 32;
    } reg;
} uha_cfg_icq_rty_ent_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_ent_info2 : 32;
    } reg;
} uha_cfg_icq_rty_ent_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc0_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass0_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc1_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass1_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc2_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass2_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc3_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass3_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc4_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass4_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc5_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass5_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc6_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass6_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_tc7_osd_cnt : 16;
        unsigned int reserved_0          : 16;
    } reg;
} uha_cfg_icq_rty_trsnsclass7_osd_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_cnt_clr :  1;
        unsigned int reserved_0      : 31;
    } reg;
} uha_cfg_icq_buf_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_mask : 32;
    } reg;
} uha_cfg_icq_buf_resize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid0_cnt :  6;
        unsigned int reserved_0      :  2;
        unsigned int icq_partid1_cnt :  6;
        unsigned int reserved_1      :  2;
        unsigned int icq_partid2_cnt :  6;
        unsigned int reserved_2      :  2;
        unsigned int icq_partid3_cnt :  6;
        unsigned int reserved_3      :  2;
    } reg;
} uha_cfg_icq_partid_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid4_cnt :  6;
        unsigned int reserved_0      :  2;
        unsigned int icq_partid5_cnt :  6;
        unsigned int reserved_1      :  2;
        unsigned int icq_partid6_cnt :  6;
        unsigned int reserved_2      :  2;
        unsigned int icq_partid7_cnt :  6;
        unsigned int reserved_3      :  2;
    } reg;
} uha_cfg_icq_partid_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid8_cnt  :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid9_cnt  :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid10_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid11_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid12_cnt :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid13_cnt :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid14_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid15_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid16_cnt :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid17_cnt :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid18_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid19_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid20_cnt :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid21_cnt :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid22_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid23_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid24_cnt :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid25_cnt :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid26_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid27_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_partid28_cnt :  6;
        unsigned int reserved_0       :  2;
        unsigned int icq_partid29_cnt :  6;
        unsigned int reserved_1       :  2;
        unsigned int icq_partid30_cnt :  6;
        unsigned int reserved_2       :  2;
        unsigned int icq_partid31_cnt :  6;
        unsigned int reserved_3       :  2;
    } reg;
} uha_cfg_icq_partid_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_hzd : 32;
    } reg;
} uha_cfg_icq_buf_hzd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_slv_vld_rdy_state     :  1;
        unsigned int icq_cmo_vld_rdy_state     :  1;
        unsigned int icq_rty_vld_rdy_state     :  1;
        unsigned int edfs_slv_vld_rdy_state    :  1;
        unsigned int edfs_dramc_vld_rdy_state  :  1;
        unsigned int edfs_db_bps_vld_rdy_state :  1;
        unsigned int edfs_db_vld_rdy_state     :  1;
        unsigned int edfm_mst_vld_rdy_state    :  1;
        unsigned int edfm_db_vld_rdy_state     :  1;
        unsigned int erfs_slv_vld_rdy_state    :  1;
        unsigned int erfs_icq_vld_rdy_state    :  1;
        unsigned int erfs_pcq_vld_rdy_state    :  1;
        unsigned int ecfm_mst_vld_rdy_state    :  1;
        unsigned int ecfm_tp_vld_rdy_state     :  1;
        unsigned int ecfm_pcq_vld_rdy_state    :  1;
        unsigned int reserved_0                : 17;
    } reg;
} uha_cfg_que_vld_rdy_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int que2cfg_clk_rty_state    :  1;
        unsigned int que2cfg_clk_icq_state    :  1;
        unsigned int que2cfg_clk_erfs_state   :  1;
        unsigned int que2cfg_clk_edfs_state   :  1;
        unsigned int que2cfg_clk_edfm_state   :  1;
        unsigned int que2cfg_clk_osd_fc_state :  1;
        unsigned int que2cfg_clk_bw_fc_state  :  1;
        unsigned int que2cfg_clk_osd_state    :  1;
        unsigned int que2cfg_clk_ecfm_state   :  1;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_que_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int que2cfg_clk_buf_state : 32;
    } reg;
} uha_cfg_que_buf_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int que2cfg_clk_buf_data_state : 32;
    } reg;
} uha_cfg_que_buf_data_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rty_del_en     :  1;
        unsigned int reserved_0         :  3;
        unsigned int icq_rty_ent_sel_en :  1;
        unsigned int reserved_1         : 27;
    } reg;
} uha_cfg_icq_rty_dfx_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_buf_dfx_en    :  1;
        unsigned int reserved_0        :  3;
        unsigned int icq_buf_partid_en :  1;
        unsigned int reserved_1        : 27;
    } reg;
} uha_cfg_icq_buf_dfx_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_buf_state : 32;
    } reg;
} uha_cfg_cfgcmo_buf_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_fifo_state :  2;
        unsigned int reserved_0         : 30;
    } reg;
} uha_cfg_cfgcmo_fifo_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_cfgcmo_ost :  4;
        unsigned int reserved_0         : 28;
    } reg;
} uha_cfg_cfgcmo_ost_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_vwdbcmo_ost :  5;
        unsigned int reserved_0          : 27;
    } reg;
} uha_cfg_vwdbcmo_ost_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_cfgcmo_fifo_ckg  :  1;
        unsigned int cmo2cfg_cfgcmo_state_ckg :  1;
        unsigned int cmo2cfg_cfgcmo_data_ckg  :  1;
        unsigned int cmo2cfg_uha_ckg          :  1;
        unsigned int cmo2cfg_cmo_ckg          :  1;
        unsigned int reserved_0               : 27;
    } reg;
} uha_cfg_cmo_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo2cfg_cfgcmo_event_state :  7;
        unsigned int reserved_0                 : 25;
    } reg;
} uha_cfg_cfgcmo_event_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_fsm0_stable :  1;
        unsigned int reserved_0       :  3;
        unsigned int dmem_fsm0_state  :  3;
        unsigned int reserved_1       : 25;
    } reg;
} uha_cfg_lp_dmem_fsm0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_fsm1_stable :  1;
        unsigned int reserved_0       :  3;
        unsigned int dmem_fsm1_state  :  3;
        unsigned int reserved_1       : 25;
    } reg;
} uha_cfg_lp_dmem_fsm1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_fsm2_stable :  1;
        unsigned int reserved_0       :  3;
        unsigned int dmem_fsm2_state  :  3;
        unsigned int reserved_1       : 25;
    } reg;
} uha_cfg_lp_dmem_fsm2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_fsm3_stable :  1;
        unsigned int reserved_0       :  3;
        unsigned int dmem_fsm3_state  :  3;
        unsigned int reserved_1       : 25;
    } reg;
} uha_cfg_lp_dmem_fsm3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_fsm_stable :  1;
        unsigned int reserved_0      :  3;
        unsigned int tmem_fsm_state  :  3;
        unsigned int reserved_1      : 25;
    } reg;
} uha_cfg_lp_tmem_fsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_last_fsm0   :  3;
        unsigned int reserved_0       :  1;
        unsigned int dmem_second_fsm0 :  3;
        unsigned int reserved_1       :  1;
        unsigned int dmem_third_fsm0  :  3;
        unsigned int reserved_2       :  1;
        unsigned int dmem_fourth_fsm0 :  3;
        unsigned int reserved_3       : 17;
    } reg;
} uha_cfg_lp_dmem_his_fsm0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_last_fsm1   :  3;
        unsigned int reserved_0       :  1;
        unsigned int dmem_second_fsm1 :  3;
        unsigned int reserved_1       :  1;
        unsigned int dmem_third_fsm1  :  3;
        unsigned int reserved_2       :  1;
        unsigned int dmem_fourth_fsm1 :  3;
        unsigned int reserved_3       : 17;
    } reg;
} uha_cfg_lp_dmem_his_fsm1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_last_fsm2   :  3;
        unsigned int reserved_0       :  1;
        unsigned int dmem_second_fsm2 :  3;
        unsigned int reserved_1       :  1;
        unsigned int dmem_third_fsm2  :  3;
        unsigned int reserved_2       :  1;
        unsigned int dmem_fourth_fsm2 :  3;
        unsigned int reserved_3       : 17;
    } reg;
} uha_cfg_lp_dmem_his_fsm2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmem_last_fsm3   :  3;
        unsigned int reserved_0       :  1;
        unsigned int dmem_second_fsm3 :  3;
        unsigned int reserved_1       :  1;
        unsigned int dmem_third_fsm3  :  3;
        unsigned int reserved_2       :  1;
        unsigned int dmem_fourth_fsm3 :  3;
        unsigned int reserved_3       : 17;
    } reg;
} uha_cfg_lp_dmem_his_fsm3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmem_last_fsm   :  3;
        unsigned int reserved_0      :  1;
        unsigned int tmem_second_fsm :  3;
        unsigned int reserved_1      :  1;
        unsigned int tmem_third_fsm  :  3;
        unsigned int reserved_2      :  1;
        unsigned int tmem_fourth_fsm :  3;
        unsigned int reserved_3      : 17;
    } reg;
} uha_cfg_lp_tmem_his_fsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_dmem_wg0_sd :  1;
        unsigned int reserved_0     :  3;
        unsigned int hw_dmem_wg1_sd :  1;
        unsigned int reserved_1     :  3;
        unsigned int hw_dmem_wg2_sd :  1;
        unsigned int reserved_2     :  3;
        unsigned int hw_dmem_wg3_sd :  1;
        unsigned int reserved_3     : 19;
    } reg;
} uha_cfg_lp_hw_dmem_sd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_dmem_wg0_ds :  1;
        unsigned int reserved_0     :  3;
        unsigned int hw_dmem_wg1_ds :  1;
        unsigned int reserved_1     :  3;
        unsigned int hw_dmem_wg2_ds :  1;
        unsigned int reserved_2     :  3;
        unsigned int hw_dmem_wg3_ds :  1;
        unsigned int reserved_3     : 19;
    } reg;
} uha_cfg_lp_hw_dmem_ds_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_dmem_wg0_inst0_ls :  1;
        unsigned int hw_dmem_wg0_inst1_ls :  1;
        unsigned int hw_dmem_wg0_inst2_ls :  1;
        unsigned int hw_dmem_wg0_inst3_ls :  1;
        unsigned int hw_dmem_wg0_inst4_ls :  1;
        unsigned int hw_dmem_wg0_inst5_ls :  1;
        unsigned int hw_dmem_wg0_inst6_ls :  1;
        unsigned int hw_dmem_wg0_inst7_ls :  1;
        unsigned int hw_dmem_wg1_inst0_ls :  1;
        unsigned int hw_dmem_wg1_inst1_ls :  1;
        unsigned int hw_dmem_wg1_inst2_ls :  1;
        unsigned int hw_dmem_wg1_inst3_ls :  1;
        unsigned int hw_dmem_wg1_inst4_ls :  1;
        unsigned int hw_dmem_wg1_inst5_ls :  1;
        unsigned int hw_dmem_wg1_inst6_ls :  1;
        unsigned int hw_dmem_wg1_inst7_ls :  1;
        unsigned int hw_dmem_wg2_inst0_ls :  1;
        unsigned int hw_dmem_wg2_inst1_ls :  1;
        unsigned int hw_dmem_wg2_inst2_ls :  1;
        unsigned int hw_dmem_wg2_inst3_ls :  1;
        unsigned int hw_dmem_wg2_inst4_ls :  1;
        unsigned int hw_dmem_wg2_inst5_ls :  1;
        unsigned int hw_dmem_wg2_inst6_ls :  1;
        unsigned int hw_dmem_wg2_inst7_ls :  1;
        unsigned int hw_dmem_wg3_inst0_ls :  1;
        unsigned int hw_dmem_wg3_inst1_ls :  1;
        unsigned int hw_dmem_wg3_inst2_ls :  1;
        unsigned int hw_dmem_wg3_inst3_ls :  1;
        unsigned int hw_dmem_wg3_inst4_ls :  1;
        unsigned int hw_dmem_wg3_inst5_ls :  1;
        unsigned int hw_dmem_wg3_inst6_ls :  1;
        unsigned int hw_dmem_wg3_inst7_ls :  1;
    } reg;
} uha_cfg_lp_hw_dmem_ls_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_tmem_sd :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_lp_hw_tmem_sd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_tmem_ds :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_lp_hw_tmem_ds_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_tmem_grp0_inst0_ls :  1;
        unsigned int hw_tmem_grp0_inst1_ls :  1;
        unsigned int hw_tmem_grp0_inst2_ls :  1;
        unsigned int hw_tmem_grp0_inst3_ls :  1;
        unsigned int hw_tmem_grp0_inst4_ls :  1;
        unsigned int hw_tmem_grp0_inst5_ls :  1;
        unsigned int hw_tmem_grp0_inst6_ls :  1;
        unsigned int hw_tmem_grp0_inst7_ls :  1;
        unsigned int hw_tmem_grp1_inst0_ls :  1;
        unsigned int hw_tmem_grp1_inst1_ls :  1;
        unsigned int hw_tmem_grp1_inst2_ls :  1;
        unsigned int hw_tmem_grp1_inst3_ls :  1;
        unsigned int hw_tmem_grp1_inst4_ls :  1;
        unsigned int hw_tmem_grp1_inst5_ls :  1;
        unsigned int hw_tmem_grp1_inst6_ls :  1;
        unsigned int hw_tmem_grp1_inst7_ls :  1;
        unsigned int hw_tmem_grp2_inst0_ls :  1;
        unsigned int hw_tmem_grp2_inst1_ls :  1;
        unsigned int hw_tmem_grp2_inst2_ls :  1;
        unsigned int hw_tmem_grp2_inst3_ls :  1;
        unsigned int hw_tmem_grp2_inst4_ls :  1;
        unsigned int hw_tmem_grp2_inst5_ls :  1;
        unsigned int hw_tmem_grp2_inst6_ls :  1;
        unsigned int hw_tmem_grp2_inst7_ls :  1;
        unsigned int hw_tmem_grp3_inst0_ls :  1;
        unsigned int hw_tmem_grp3_inst1_ls :  1;
        unsigned int hw_tmem_grp3_inst2_ls :  1;
        unsigned int hw_tmem_grp3_inst3_ls :  1;
        unsigned int hw_tmem_grp3_inst4_ls :  1;
        unsigned int hw_tmem_grp3_inst5_ls :  1;
        unsigned int hw_tmem_grp3_inst6_ls :  1;
        unsigned int hw_tmem_grp3_inst7_ls :  1;
    } reg;
} uha_cfg_lp_hw_tmem_ls_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_active         :  1;
        unsigned int reserved_0        :  3;
        unsigned int lp_dynctrl_active :  1;
        unsigned int reserved_1        :  3;
        unsigned int lp_mtu_active     :  1;
        unsigned int reserved_2        :  3;
        unsigned int lp_memctrl_active :  1;
        unsigned int reserved_3        : 19;
    } reg;
} uha_cfg_lp_active_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp2cfg_dynctrl_ckg_state :  1;
        unsigned int lp2cfg_mtu_ckg_state     :  1;
        unsigned int lp2cfg_memctrl_ckg_state :  1;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_lp_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_busy_entry0 : 32;
    } reg;
} uha_cfg_pcq_busy_entry0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_busy_entry1 : 32;
    } reg;
} uha_cfg_pcq_busy_entry1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_entry_id :  6;
        unsigned int reserved_0   : 26;
    } reg;
} uha_cfg_pcq_entry_entry_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_main_fsm_state          :  4;
        unsigned int pcq_mreq_fsm_state          :  4;
        unsigned int pcq_ecc_fsm_state           :  3;
        unsigned int reserved_0                  :  1;
        unsigned int pcq_db_send_edfs_fsm_state  :  3;
        unsigned int reserved_1                  :  1;
        unsigned int pcq_db_send_dramc_fsm_state :  2;
        unsigned int reserved_2                  :  2;
        unsigned int pcq_db_send_edfm_fsm_state  :  2;
        unsigned int reserved_3                  :  2;
        unsigned int tx_resp_fsm_state           :  2;
        unsigned int reserved_4                  :  2;
        unsigned int pcq_rxresp_recv             :  1;
        unsigned int pcq_data_send               :  1;
        unsigned int pcq_data_alloc              :  1;
        unsigned int reserved_5                  :  1;
    } reg;
} uha_cfg_pcq_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dramc_swap_done         :  1;
        unsigned int db_merge_done           :  1;
        unsigned int dramc_alloc_done        :  1;
        unsigned int dramc_send_edfs         :  1;
        unsigned int dramc_wrdb_done         :  1;
        unsigned int main_early_compack_recv :  1;
        unsigned int main_compack_recv       :  1;
        unsigned int main_compack_recv_all   :  1;
        unsigned int main_readreceipt_recv   :  1;
        unsigned int slv_wrdata_recv         :  1;
        unsigned int mreq_mst_data_recv      :  1;
        unsigned int mreq_resp_recv          :  1;
        unsigned int mreq_comp_recv          :  1;
        unsigned int tp_req_opcode           :  8;
        unsigned int tp_req_hit              :  2;
        unsigned int tp_req_double_line_flag :  1;
        unsigned int reserved_0              :  4;
        unsigned int tp_req_do_dwt_or_dmt    :  1;
        unsigned int tp_req_expcomp_ack      :  1;
        unsigned int tp_req_order            :  2;
    } reg;
} uha_cfg_pcq_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_req_evict_valid     :  2;
        unsigned int tp_req_secure_hit      :  1;
        unsigned int rddb_dramc_vld_not_rdy :  1;
        unsigned int rddb_edfm_vld_not_rdy  :  1;
        unsigned int rddb_edfs_vld_not_rdy  :  1;
        unsigned int slv_rxrsp_vld_not_rdy  :  1;
        unsigned int mst_rxrsp_vld_not_rdy  :  1;
        unsigned int erfs_req_vld_not_rdy   :  1;
        unsigned int ecfm_req_vld_not_rdy   :  1;
        unsigned int tp_req_vld_not_rdy     :  1;
        unsigned int tp_req_read_policy     :  4;
        unsigned int tp_req_write_policy    :  4;
        unsigned int reserved_0             : 13;
    } reg;
} uha_cfg_pcq_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid0_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid0_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid1_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid1_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid2_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid2_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid3_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid3_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid4_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid4_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid5_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid5_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid6_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid6_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid7_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid7_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid8_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid8_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid9_bypass_cnt_num :  7;
        unsigned int reserved_0             : 25;
    } reg;
} uha_cfg_partid9_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid10_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid10_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid11_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid11_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid12_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid12_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid13_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid13_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid14_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid14_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid15_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid15_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid16_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid16_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid17_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid17_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid18_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid18_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid19_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid19_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid20_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid20_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid21_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid21_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid22_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid22_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid23_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid23_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid24_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid24_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid25_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid25_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid26_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid26_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid27_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid27_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid28_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid28_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid29_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid29_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid30_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid30_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid31_bypass_cnt_num :  7;
        unsigned int reserved_0              : 25;
    } reg;
} uha_cfg_partid31_bypass_cnt_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_ecc_busy_cg_ckg :  1;
        unsigned int pcq2cfg_u_pcq_top_busy_cg_ckg :  1;
        unsigned int pcq2cfg_u_pcq_top_pipe_cg_ckg :  1;
        unsigned int pcq2cfg_u_txrx_srcidbuf_ckg   :  1;
        unsigned int pcq2cfg_u_txrx_rtybuf_ckg     :  1;
        unsigned int reserved_0                    : 27;
    } reg;
} uha_cfg_pcq_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_buf_cg_ckg0 : 32;
    } reg;
} uha_cfg_pcq_rb_buf_ckg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_buf_cg_ckg1 : 32;
    } reg;
} uha_cfg_pcq_rb_buf_ckg_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_pipe_buf_cg_ckg0 : 32;
    } reg;
} uha_cfg_pcq_rb_pipe_buf_ckg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_pipe_buf_cg_ckg1 : 32;
    } reg;
} uha_cfg_pcq_rb_pipe_buf_ckg_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_active_buf_cg_ckg0 : 32;
    } reg;
} uha_cfg_pcq_rb_active_buf_ckg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq2cfg_u_pcq_rb_active_buf_cg_ckg1 : 32;
    } reg;
} uha_cfg_pcq_rb_active_buf_ckg_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top2cfg_u_top_ckg           :  1;
        unsigned int top2cfg_u_clk_uha_data_gate :  1;
        unsigned int reserved_0                  : 30;
    } reg;
} uha_cfg_top_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_ckg : 32;
    } reg;
} uha_cfg_pmu_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_idle_state       :  1;
        unsigned int uha_icq_idle_state   :  1;
        unsigned int uha_edfs_idle_state  :  1;
        unsigned int uha_edfm_idle_state  :  1;
        unsigned int uha_ecfm_idle_state  :  1;
        unsigned int uha_erfs_idle_state  :  1;
        unsigned int uha_tp_idle_state    :  1;
        unsigned int uha_dramc_idle_state :  1;
        unsigned int uha_pcq_idle_state   :  1;
        unsigned int uha_db_idle_state    :  1;
        unsigned int uha_cmo_idle_state   :  1;
        unsigned int uha_pmu_idle_state   :  1;
        unsigned int uha_lp_idle_state    :  1;
        unsigned int uha_cfg_idle_state   :  1;
        unsigned int uha_slv_idle_state   :  1;
        unsigned int uha_mst_idle_state   :  1;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_uha_idle_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_u_uha_other_ckg_state :  1;
        unsigned int cfg_u_cfg_other_ckg_state :  1;
        unsigned int dbg_u_ckg_state           :  1;
        unsigned int reserved_0                : 29;
    } reg;
} uha_cfg_cfg_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_fsm_state :  2;
        unsigned int reserved_0    : 30;
    } reg;
} uha_cfg_dbg_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_info_clr :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uha_cfg_uha_abnrmal_info_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_type :  5;
        unsigned int reserved_0          : 27;
    } reg;
} uha_cfg_uha_abnrmal_req_type_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_state :  4;
        unsigned int reserved_0           : 28;
    } reg;
} uha_cfg_uha_abnrmal_req_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_memattr :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_uha_abnrmal_req_memattr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_ns :  1;
        unsigned int reserved_0        : 31;
    } reg;
} uha_cfg_uha_abnrmal_req_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_addr_l : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_addr_h : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_opcode :  8;
        unsigned int reserved_0            : 24;
    } reg;
} uha_cfg_uha_abnrmal_req_opcode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_tsize :  9;
        unsigned int reserved_0           : 23;
    } reg;
} uha_cfg_uha_abnrmal_req_tsize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_srcid : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_uha_abnrmal_req_srcid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_tgtid : 16;
        unsigned int reserved_0           : 16;
    } reg;
} uha_cfg_uha_abnrmal_req_tgtid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc0 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc1 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc2 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc3 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc4 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc5 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc6 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_rsvdc7 : 32;
    } reg;
} uha_cfg_uha_abnrmal_req_rsvdc7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_excl :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uha_cfg_uha_abnrmal_req_excl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_way : 32;
    } reg;
} uha_cfg_uha_abnrmal_way_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_qos :  4;
        unsigned int reserved_0         : 28;
    } reg;
} uha_cfg_uha_abnrmal_req_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_lpid :  8;
        unsigned int reserved_0          : 24;
    } reg;
} uha_cfg_uha_abnrmal_req_lpid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_dodwt_or_snpattr :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} uha_cfg_uha_abnrmal_req_dodwt_or_snpattr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_burst :  1;
        unsigned int reserved_0           : 31;
    } reg;
} uha_cfg_uha_abnrmal_req_burst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_pbha :  8;
        unsigned int reserved_0          : 24;
    } reg;
} uha_cfg_uha_abnrmal_req_pbha_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_req_mpam : 11;
        unsigned int reserved_0          : 21;
    } reg;
} uha_cfg_uha_abnrmal_req_mpam_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_set_index : 13;
        unsigned int reserved_0           : 19;
    } reg;
} uha_cfg_uha_abnrmal_set_index_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_mem_addr :  6;
        unsigned int reserved_0          : 26;
    } reg;
} uha_cfg_uha_abnrmal_mem_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_abnrml_resperr :  2;
        unsigned int reserved_0         : 30;
    } reg;
} uha_cfg_uha_abnrmal_resperr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_err     :  7;
        unsigned int reserved_0 : 25;
    } reg;
} uha_cfg_lp_err_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp_err_clr :  7;
        unsigned int reserved_0 : 25;
    } reg;
} uha_cfg_lp_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_itl_err_addr0 : 32;
    } reg;
} uha_cfg_icq_rcv_addr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_itl_err_addr1 : 32;
    } reg;
} uha_cfg_icq_rcv_addr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_addr_clr :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_icq_rcv_addr_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_irq_err_info :  2;
        unsigned int reserved_0       : 30;
    } reg;
} uha_cfg_icq_rcv_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_status :  4;
        unsigned int reserved_0         : 28;
    } reg;
} uha_cfg_icq_rcv_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_memattr :  4;
        unsigned int reserved_0          : 28;
    } reg;
} uha_cfg_icq_rcv_memattr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_ns :  1;
        unsigned int reserved_0     : 31;
    } reg;
} uha_cfg_icq_rcv_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_opc :  8;
        unsigned int reserved_0      : 24;
    } reg;
} uha_cfg_icq_rcv_opcode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_tsize :  7;
        unsigned int reserved_0        : 25;
    } reg;
} uha_cfg_icq_rcv_tsize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_srcid : 12;
        unsigned int reserved_0        : 20;
    } reg;
} uha_cfg_icq_rcv_srcid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_tgtid : 12;
        unsigned int reserved_0        : 20;
    } reg;
} uha_cfg_icq_rcv_tgtid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_rsvdc : 22;
        unsigned int reserved_0        : 10;
    } reg;
} uha_cfg_icq_rcv_rsvdc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_excl :  1;
        unsigned int reserved_0       : 31;
    } reg;
} uha_cfg_icq_rcv_excl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icq_rcv_err_partid :  6;
        unsigned int reserved_0         : 26;
    } reg;
} uha_cfg_icq_rcv_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_done_intr0_raw  :  1;
        unsigned int cfgcmo_done_intr1_raw  :  1;
        unsigned int cfgcmo_done_intr2_raw  :  1;
        unsigned int cfgcmo_done_intr3_raw  :  1;
        unsigned int cfgcmo_done_intr4_raw  :  1;
        unsigned int cfgcmo_done_intr5_raw  :  1;
        unsigned int cfgcmo_done_intr6_raw  :  1;
        unsigned int cfgcmo_done_intr7_raw  :  1;
        unsigned int cfgcmo_done_intr8_raw  :  1;
        unsigned int cfgcmo_done_intr9_raw  :  1;
        unsigned int cfgcmo_done_intr10_raw :  1;
        unsigned int cfgcmo_done_intr11_raw :  1;
        unsigned int cfgcmo_done_intr12_raw :  1;
        unsigned int cfgcmo_done_intr13_raw :  1;
        unsigned int cfgcmo_done_intr14_raw :  1;
        unsigned int cfgcmo_done_intr15_raw :  1;
        unsigned int pmu_timer_intr_raw     :  1;
        unsigned int pmu_evt_intr_raw       :  1;
        unsigned int reserved_0             : 14;
    } reg;
} uha_cfg_uha_func_irq_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_done_intr0_raw  :  1;
        unsigned int cfgcmo_done_intr1_raw  :  1;
        unsigned int cfgcmo_done_intr2_raw  :  1;
        unsigned int cfgcmo_done_intr3_raw  :  1;
        unsigned int cfgcmo_done_intr4_raw  :  1;
        unsigned int cfgcmo_done_intr5_raw  :  1;
        unsigned int cfgcmo_done_intr6_raw  :  1;
        unsigned int cfgcmo_done_intr7_raw  :  1;
        unsigned int cfgcmo_done_intr8_raw  :  1;
        unsigned int cfgcmo_done_intr9_raw  :  1;
        unsigned int cfgcmo_done_intr10_raw :  1;
        unsigned int cfgcmo_done_intr11_raw :  1;
        unsigned int cfgcmo_done_intr12_raw :  1;
        unsigned int cfgcmo_done_intr13_raw :  1;
        unsigned int cfgcmo_done_intr14_raw :  1;
        unsigned int cfgcmo_done_intr15_raw :  1;
        unsigned int pmu_timer_intr_raw     :  1;
        unsigned int pmu_evt_intr_raw       :  1;
        unsigned int reserved_0             : 14;
    } reg;
} uha_cfg_uha_func_irq_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_done_intr0_mask  :  1;
        unsigned int cfgcmo_done_intr1_mask  :  1;
        unsigned int cfgcmo_done_intr2_mask  :  1;
        unsigned int cfgcmo_done_intr3_mask  :  1;
        unsigned int cfgcmo_done_intr4_mask  :  1;
        unsigned int cfgcmo_done_intr5_mask  :  1;
        unsigned int cfgcmo_done_intr6_mask  :  1;
        unsigned int cfgcmo_done_intr7_mask  :  1;
        unsigned int cfgcmo_done_intr8_mask  :  1;
        unsigned int cfgcmo_done_intr9_mask  :  1;
        unsigned int cfgcmo_done_intr10_mask :  1;
        unsigned int cfgcmo_done_intr11_mask :  1;
        unsigned int cfgcmo_done_intr12_mask :  1;
        unsigned int cfgcmo_done_intr13_mask :  1;
        unsigned int cfgcmo_done_intr14_mask :  1;
        unsigned int cfgcmo_done_intr15_mask :  1;
        unsigned int pmu_timer_intr_mask     :  1;
        unsigned int pmu_evt_intr_mask       :  1;
        unsigned int reserved_0              : 14;
    } reg;
} uha_cfg_uha_func_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_done_intr0_status  :  1;
        unsigned int cfgcmo_done_intr1_status  :  1;
        unsigned int cfgcmo_done_intr2_status  :  1;
        unsigned int cfgcmo_done_intr3_status  :  1;
        unsigned int cfgcmo_done_intr4_status  :  1;
        unsigned int cfgcmo_done_intr5_status  :  1;
        unsigned int cfgcmo_done_intr6_status  :  1;
        unsigned int cfgcmo_done_intr7_status  :  1;
        unsigned int cfgcmo_done_intr8_status  :  1;
        unsigned int cfgcmo_done_intr9_status  :  1;
        unsigned int cfgcmo_done_intr10_status :  1;
        unsigned int cfgcmo_done_intr11_status :  1;
        unsigned int cfgcmo_done_intr12_status :  1;
        unsigned int cfgcmo_done_intr13_status :  1;
        unsigned int cfgcmo_done_intr14_status :  1;
        unsigned int cfgcmo_done_intr15_status :  1;
        unsigned int pmu_timer_intr_status     :  1;
        unsigned int pmu_evt_intr_status       :  1;
        unsigned int reserved_0                : 14;
    } reg;
} uha_cfg_uha_func_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_err_intr0_raw  :  1;
        unsigned int cfgcmo_err_intr1_raw  :  1;
        unsigned int cfgcmo_err_intr2_raw  :  1;
        unsigned int cfgcmo_err_intr3_raw  :  1;
        unsigned int cfgcmo_err_intr4_raw  :  1;
        unsigned int cfgcmo_err_intr5_raw  :  1;
        unsigned int cfgcmo_err_intr6_raw  :  1;
        unsigned int cfgcmo_err_intr7_raw  :  1;
        unsigned int cfgcmo_err_intr8_raw  :  1;
        unsigned int cfgcmo_err_intr9_raw  :  1;
        unsigned int cfgcmo_err_intr10_raw :  1;
        unsigned int cfgcmo_err_intr11_raw :  1;
        unsigned int cfgcmo_err_intr12_raw :  1;
        unsigned int cfgcmo_err_intr13_raw :  1;
        unsigned int cfgcmo_err_intr14_raw :  1;
        unsigned int cfgcmo_err_intr15_raw :  1;
        unsigned int uha_err_intr_raw      :  1;
        unsigned int lp_err_intr_raw       :  1;
        unsigned int dbg_err_intr_raw      :  1;
        unsigned int que_err_intr_raw      :  1;
        unsigned int reserved_0            : 12;
    } reg;
} uha_cfg_uha_err_irq_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_err_intr0_raw  :  1;
        unsigned int cfgcmo_err_intr1_raw  :  1;
        unsigned int cfgcmo_err_intr2_raw  :  1;
        unsigned int cfgcmo_err_intr3_raw  :  1;
        unsigned int cfgcmo_err_intr4_raw  :  1;
        unsigned int cfgcmo_err_intr5_raw  :  1;
        unsigned int cfgcmo_err_intr6_raw  :  1;
        unsigned int cfgcmo_err_intr7_raw  :  1;
        unsigned int cfgcmo_err_intr8_raw  :  1;
        unsigned int cfgcmo_err_intr9_raw  :  1;
        unsigned int cfgcmo_err_intr10_raw :  1;
        unsigned int cfgcmo_err_intr11_raw :  1;
        unsigned int cfgcmo_err_intr12_raw :  1;
        unsigned int cfgcmo_err_intr13_raw :  1;
        unsigned int cfgcmo_err_intr14_raw :  1;
        unsigned int cfgcmo_err_intr15_raw :  1;
        unsigned int uha_err_intr_raw      :  1;
        unsigned int lp_err_intr_raw       :  1;
        unsigned int dbg_err_intr_raw      :  1;
        unsigned int que_err_intr_raw      :  1;
        unsigned int reserved_0            : 12;
    } reg;
} uha_cfg_uha_err_irq_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_err_intr0_mask  :  1;
        unsigned int cfgcmo_err_intr1_mask  :  1;
        unsigned int cfgcmo_err_intr2_mask  :  1;
        unsigned int cfgcmo_err_intr3_mask  :  1;
        unsigned int cfgcmo_err_intr4_mask  :  1;
        unsigned int cfgcmo_err_intr5_mask  :  1;
        unsigned int cfgcmo_err_intr6_mask  :  1;
        unsigned int cfgcmo_err_intr7_mask  :  1;
        unsigned int cfgcmo_err_intr8_mask  :  1;
        unsigned int cfgcmo_err_intr9_mask  :  1;
        unsigned int cfgcmo_err_intr10_mask :  1;
        unsigned int cfgcmo_err_intr11_mask :  1;
        unsigned int cfgcmo_err_intr12_mask :  1;
        unsigned int cfgcmo_err_intr13_mask :  1;
        unsigned int cfgcmo_err_intr14_mask :  1;
        unsigned int cfgcmo_err_intr15_mask :  1;
        unsigned int uha_err_intr_mask      :  1;
        unsigned int lp_err_intr_mask       :  1;
        unsigned int dbg_err_intr_mask      :  1;
        unsigned int que_err_intr_mask      :  1;
        unsigned int reserved_0             : 12;
    } reg;
} uha_cfg_uha_err_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgcmo_err_intr0_status  :  1;
        unsigned int cfgcmo_err_intr1_status  :  1;
        unsigned int cfgcmo_err_intr2_status  :  1;
        unsigned int cfgcmo_err_intr3_status  :  1;
        unsigned int cfgcmo_err_intr4_status  :  1;
        unsigned int cfgcmo_err_intr5_status  :  1;
        unsigned int cfgcmo_err_intr6_status  :  1;
        unsigned int cfgcmo_err_intr7_status  :  1;
        unsigned int cfgcmo_err_intr8_status  :  1;
        unsigned int cfgcmo_err_intr9_status  :  1;
        unsigned int cfgcmo_err_intr10_status :  1;
        unsigned int cfgcmo_err_intr11_status :  1;
        unsigned int cfgcmo_err_intr12_status :  1;
        unsigned int cfgcmo_err_intr13_status :  1;
        unsigned int cfgcmo_err_intr14_status :  1;
        unsigned int cfgcmo_err_intr15_status :  1;
        unsigned int uha_err_intr_status      :  1;
        unsigned int lp_err_intr_status       :  1;
        unsigned int dbg_err_intr_status      :  1;
        unsigned int que_err_intr_status      :  1;
        unsigned int reserved_0               : 12;
    } reg;
} uha_cfg_uha_err_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_en : 16;
        unsigned int reserved_0            : 16;
    } reg;
} uha_cfg_app_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt0 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt1 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt2 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt3 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt4 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt5 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt6 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt7 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt8 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt9 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_app_filter_evt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt10 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt11 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt12 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt13 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt14 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_fliter_evt15 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_app_filter_evt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map0 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map1 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map2 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map3 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map4 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map5 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map6 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map7 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map8 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map9 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map10 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map11 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map12 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map13 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map14 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_cnt_map15 : 32;
    } reg;
} uha_cfg_app_filter_cnt_map15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask0 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask1 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask2 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask3 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask4 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask5 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask6 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask7 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask8 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask9 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_app_filter_bitmask9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask10 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask11 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask12 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask13 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask14 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_bitmask15 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_app_filter_bitmask15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap0 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap1 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap2 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap3 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap4 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap5 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap6 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap7 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap8 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap9 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap10 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap11 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap12 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap13 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap14 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_partid_bitmap15 : 32;
    } reg;
} uha_cfg_app_filter_partid_bitmap15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type0 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type1 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type2 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type3 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type4 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type5 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type6 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type7 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type8 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type9 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_app_filter_trans_type9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type10 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type11 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type12 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type13 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type14 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_app_filter_trans_type15 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_app_filter_trans_type15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_en : 16;
        unsigned int reserved_0            : 16;
    } reg;
} uha_cfg_pfm_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt0 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt1 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt2 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt3 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt4 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt5 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt6 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt7 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt8 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt9 :  9;
        unsigned int reserved_0              : 23;
    } reg;
} uha_cfg_pfm_filter_evt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt10 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt11 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt12 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt13 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt14 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_fliter_evt15 :  9;
        unsigned int reserved_0               : 23;
    } reg;
} uha_cfg_pfm_filter_evt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map0 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map1 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map2 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map3 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map4 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map5 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map6 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map7 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map8 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map9 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map10 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map11 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map12 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map13 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map14 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_cnt_map15 : 32;
    } reg;
} uha_cfg_pfm_filter_cnt_map15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask0 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask1 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask2 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask3 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask4 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask5 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask6 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask7 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask8 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask9 :  7;
        unsigned int reserved_0                  : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask10 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask11 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask12 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask13 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask14 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_bitmask15 :  7;
        unsigned int reserved_0                   : 25;
    } reg;
} uha_cfg_pfm_filter_bitmask15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap0 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap1 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap2 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap3 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap4 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap5 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap6 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap7 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap8 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap9 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap10 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap11 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap12 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap13 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap14 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_partid_bitmap15 : 32;
    } reg;
} uha_cfg_pfm_filter_partid_bitmap15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type0 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type1 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type2 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type3 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type4 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type5 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type6 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type7 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type8 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type9 :  6;
        unsigned int reserved_0                     : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type10 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type11 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type12 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type13 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type14 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_trans_type15 :  6;
        unsigned int reserved_0                      : 26;
    } reg;
} uha_cfg_pfm_filter_trans_type15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid0 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid1 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid2 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid3 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid4 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid5 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid6 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid7 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid8 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid9 : 12;
        unsigned int reserved_0                : 20;
    } reg;
} uha_cfg_pfm_filter_srcid9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid10 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid11 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid12 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid13 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid14 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_srcid15 : 12;
        unsigned int reserved_0                 : 20;
    } reg;
} uha_cfg_pfm_filter_srcid15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_burst : 16;
        unsigned int reserved_0               : 16;
    } reg;
} uha_cfg_pfm_filter_burst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_full_flag : 16;
        unsigned int reserved_0                   : 16;
    } reg;
} uha_cfg_pfm_filter_full_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr0 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr1 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr2 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr3 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr4 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr5 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr6 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr7 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr8 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr9 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr10 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr11 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr12 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr13 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr14 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_start_addr15 : 32;
    } reg;
} uha_cfg_pfm_filter_start_addr15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr0 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr1 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr2 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr3 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr4 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr5 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr6 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr7 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr8 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr9 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr10 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr11 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr12 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr13 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr14 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_end_addr15 : 32;
    } reg;
} uha_cfg_pfm_filter_end_addr15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos0 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos1 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos2 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos3 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos4 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos5 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos6 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos7 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos8 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos9 :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_pfm_filter_qos9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos10 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos11 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos12 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos13 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos14 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_pfm_filter_qos15 :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_pfm_filter_qos15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_en :  8;
        unsigned int reserved_0              : 24;
    } reg;
} uha_cfg_dramc_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt0 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt1 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt2 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt3 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt4 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt5 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt6 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_evt7 :  8;
        unsigned int reserved_0                : 24;
    } reg;
} uha_cfg_dramc_filter_evt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map0 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map1 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map2 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map3 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map4 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map5 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map6 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_dramc_filter_cnt_map7 : 32;
    } reg;
} uha_cfg_dramc_filter_cnt_map7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_en :  8;
        unsigned int reserved_0           : 24;
    } reg;
} uha_cfg_db_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt0 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt1 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt2 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt3 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt4 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt5 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt6 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_evt7 :  4;
        unsigned int reserved_0             : 28;
    } reg;
} uha_cfg_db_filter_evt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map0 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map1 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map2 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map3 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map4 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map5 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map6 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_db_filter_cnt_map7 : 32;
    } reg;
} uha_cfg_db_filter_cnt_map7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_en : 10;
        unsigned int reserved_0           : 22;
    } reg;
} uha_cfg_lp_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt0 : 32;
    } reg;
} uha_cfg_lp_filetr_evt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt1 : 32;
    } reg;
} uha_cfg_lp_filetr_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt2 : 32;
    } reg;
} uha_cfg_lp_filetr_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt3 : 32;
    } reg;
} uha_cfg_lp_filetr_evt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt4 : 32;
    } reg;
} uha_cfg_lp_filetr_evt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt5 : 32;
    } reg;
} uha_cfg_lp_filetr_evt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt6 : 32;
    } reg;
} uha_cfg_lp_filetr_evt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt7 : 32;
    } reg;
} uha_cfg_lp_filetr_evt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt8 : 32;
    } reg;
} uha_cfg_lp_filetr_evt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_evt9 : 32;
    } reg;
} uha_cfg_lp_filetr_evt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map0 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map1 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map2 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map3 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map4 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map5 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map6 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map7 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map8 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_lp_filter_cnt_map9 : 32;
    } reg;
} uha_cfg_lp_filter_cnt_map9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_cnt_link : 16;
        unsigned int reserved_0       : 16;
    } reg;
} uha_cfg_cnt_link_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_intr_en : 32;
    } reg;
} uha_cfg_evt_intr_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr0 : 32;
    } reg;
} uha_cfg_evt_thr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr1 : 32;
    } reg;
} uha_cfg_evt_thr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr2 : 32;
    } reg;
} uha_cfg_evt_thr2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr3 : 32;
    } reg;
} uha_cfg_evt_thr3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr4 : 32;
    } reg;
} uha_cfg_evt_thr4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr5 : 32;
    } reg;
} uha_cfg_evt_thr5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr6 : 32;
    } reg;
} uha_cfg_evt_thr6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr7 : 32;
    } reg;
} uha_cfg_evt_thr7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr8 : 32;
    } reg;
} uha_cfg_evt_thr8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr9 : 32;
    } reg;
} uha_cfg_evt_thr9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr10 : 32;
    } reg;
} uha_cfg_evt_thr10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr11 : 32;
    } reg;
} uha_cfg_evt_thr11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr12 : 32;
    } reg;
} uha_cfg_evt_thr12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr13 : 32;
    } reg;
} uha_cfg_evt_thr13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr14 : 32;
    } reg;
} uha_cfg_evt_thr14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr15 : 32;
    } reg;
} uha_cfg_evt_thr15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr16 : 32;
    } reg;
} uha_cfg_evt_thr16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr17 : 32;
    } reg;
} uha_cfg_evt_thr17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr18 : 32;
    } reg;
} uha_cfg_evt_thr18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr19 : 32;
    } reg;
} uha_cfg_evt_thr19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr20 : 32;
    } reg;
} uha_cfg_evt_thr20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr21 : 32;
    } reg;
} uha_cfg_evt_thr21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr22 : 32;
    } reg;
} uha_cfg_evt_thr22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr23 : 32;
    } reg;
} uha_cfg_evt_thr23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr24 : 32;
    } reg;
} uha_cfg_evt_thr24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr25 : 32;
    } reg;
} uha_cfg_evt_thr25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr26 : 32;
    } reg;
} uha_cfg_evt_thr26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr27 : 32;
    } reg;
} uha_cfg_evt_thr27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr28 : 32;
    } reg;
} uha_cfg_evt_thr28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr29 : 32;
    } reg;
} uha_cfg_evt_thr29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr30 : 32;
    } reg;
} uha_cfg_evt_thr30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_evt_thr31 : 32;
    } reg;
} uha_cfg_evt_thr31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_intr_en : 32;
    } reg;
} uha_cfg_timer_intr_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr0 : 32;
    } reg;
} uha_cfg_timer_thr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr1 : 32;
    } reg;
} uha_cfg_timer_thr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr2 : 32;
    } reg;
} uha_cfg_timer_thr2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr3 : 32;
    } reg;
} uha_cfg_timer_thr3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr4 : 32;
    } reg;
} uha_cfg_timer_thr4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr5 : 32;
    } reg;
} uha_cfg_timer_thr5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr6 : 32;
    } reg;
} uha_cfg_timer_thr6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr7 : 32;
    } reg;
} uha_cfg_timer_thr7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr8 : 32;
    } reg;
} uha_cfg_timer_thr8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr9 : 32;
    } reg;
} uha_cfg_timer_thr9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr10 : 32;
    } reg;
} uha_cfg_timer_thr10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr11 : 32;
    } reg;
} uha_cfg_timer_thr11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr12 : 32;
    } reg;
} uha_cfg_timer_thr12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr13 : 32;
    } reg;
} uha_cfg_timer_thr13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr14 : 32;
    } reg;
} uha_cfg_timer_thr14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr15 : 32;
    } reg;
} uha_cfg_timer_thr15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr16 : 32;
    } reg;
} uha_cfg_timer_thr16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr17 : 32;
    } reg;
} uha_cfg_timer_thr17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr18 : 32;
    } reg;
} uha_cfg_timer_thr18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr19 : 32;
    } reg;
} uha_cfg_timer_thr19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr20 : 32;
    } reg;
} uha_cfg_timer_thr20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr21 : 32;
    } reg;
} uha_cfg_timer_thr21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr22 : 32;
    } reg;
} uha_cfg_timer_thr22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr23 : 32;
    } reg;
} uha_cfg_timer_thr23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr24 : 32;
    } reg;
} uha_cfg_timer_thr24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr25 : 32;
    } reg;
} uha_cfg_timer_thr25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr26 : 32;
    } reg;
} uha_cfg_timer_thr26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr27 : 32;
    } reg;
} uha_cfg_timer_thr27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr28 : 32;
    } reg;
} uha_cfg_timer_thr28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr29 : 32;
    } reg;
} uha_cfg_timer_thr29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr30 : 32;
    } reg;
} uha_cfg_timer_thr30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_thr31 : 32;
    } reg;
} uha_cfg_timer_thr31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_mode : 32;
    } reg;
} uha_cfg_timer_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt0 : 32;
    } reg;
} uha_cfg_evt_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt1 : 32;
    } reg;
} uha_cfg_evt_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt2 : 32;
    } reg;
} uha_cfg_evt_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt3 : 32;
    } reg;
} uha_cfg_evt_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt4 : 32;
    } reg;
} uha_cfg_evt_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt5 : 32;
    } reg;
} uha_cfg_evt_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt6 : 32;
    } reg;
} uha_cfg_evt_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt7 : 32;
    } reg;
} uha_cfg_evt_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt8 : 32;
    } reg;
} uha_cfg_evt_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt9 : 32;
    } reg;
} uha_cfg_evt_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt10 : 32;
    } reg;
} uha_cfg_evt_cnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt11 : 32;
    } reg;
} uha_cfg_evt_cnt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt12 : 32;
    } reg;
} uha_cfg_evt_cnt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt13 : 32;
    } reg;
} uha_cfg_evt_cnt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt14 : 32;
    } reg;
} uha_cfg_evt_cnt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt15 : 32;
    } reg;
} uha_cfg_evt_cnt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt16 : 32;
    } reg;
} uha_cfg_evt_cnt16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt17 : 32;
    } reg;
} uha_cfg_evt_cnt17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt18 : 32;
    } reg;
} uha_cfg_evt_cnt18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt19 : 32;
    } reg;
} uha_cfg_evt_cnt19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt20 : 32;
    } reg;
} uha_cfg_evt_cnt20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt21 : 32;
    } reg;
} uha_cfg_evt_cnt21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt22 : 32;
    } reg;
} uha_cfg_evt_cnt22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt23 : 32;
    } reg;
} uha_cfg_evt_cnt23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt24 : 32;
    } reg;
} uha_cfg_evt_cnt24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt25 : 32;
    } reg;
} uha_cfg_evt_cnt25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt26 : 32;
    } reg;
} uha_cfg_evt_cnt26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt27 : 32;
    } reg;
} uha_cfg_evt_cnt27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt28 : 32;
    } reg;
} uha_cfg_evt_cnt28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt29 : 32;
    } reg;
} uha_cfg_evt_cnt29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt30 : 32;
    } reg;
} uha_cfg_evt_cnt30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_cnt31 : 32;
    } reg;
} uha_cfg_evt_cnt31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt0 : 32;
    } reg;
} uha_cfg_timer_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt1 : 32;
    } reg;
} uha_cfg_timer_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt2 : 32;
    } reg;
} uha_cfg_timer_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt3 : 32;
    } reg;
} uha_cfg_timer_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt4 : 32;
    } reg;
} uha_cfg_timer_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt5 : 32;
    } reg;
} uha_cfg_timer_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt6 : 32;
    } reg;
} uha_cfg_timer_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt7 : 32;
    } reg;
} uha_cfg_timer_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt8 : 32;
    } reg;
} uha_cfg_timer_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt9 : 32;
    } reg;
} uha_cfg_timer_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt10 : 32;
    } reg;
} uha_cfg_timer_cnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt11 : 32;
    } reg;
} uha_cfg_timer_cnt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt12 : 32;
    } reg;
} uha_cfg_timer_cnt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt13 : 32;
    } reg;
} uha_cfg_timer_cnt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt14 : 32;
    } reg;
} uha_cfg_timer_cnt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt15 : 32;
    } reg;
} uha_cfg_timer_cnt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt16 : 32;
    } reg;
} uha_cfg_timer_cnt16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt17 : 32;
    } reg;
} uha_cfg_timer_cnt17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt18 : 32;
    } reg;
} uha_cfg_timer_cnt18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt19 : 32;
    } reg;
} uha_cfg_timer_cnt19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt20 : 32;
    } reg;
} uha_cfg_timer_cnt20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt21 : 32;
    } reg;
} uha_cfg_timer_cnt21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt22 : 32;
    } reg;
} uha_cfg_timer_cnt22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt23 : 32;
    } reg;
} uha_cfg_timer_cnt23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt24 : 32;
    } reg;
} uha_cfg_timer_cnt24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt25 : 32;
    } reg;
} uha_cfg_timer_cnt25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt26 : 32;
    } reg;
} uha_cfg_timer_cnt26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt27 : 32;
    } reg;
} uha_cfg_timer_cnt27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt28 : 32;
    } reg;
} uha_cfg_timer_cnt28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt29 : 32;
    } reg;
} uha_cfg_timer_cnt29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt30 : 32;
    } reg;
} uha_cfg_timer_cnt30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_cnt31 : 32;
    } reg;
} uha_cfg_timer_cnt31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_evt_intr_state : 32;
    } reg;
} uha_cfg_evt_intr_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu2cfg_timer_intr_state : 32;
    } reg;
} uha_cfg_timer_intr_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_cnt_clr_en : 32;
    } reg;
} uha_cfg_cnt_clr_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_cnt_start : 32;
    } reg;
} uha_cfg_timer_cnt_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_timer_cnt_end : 32;
    } reg;
} uha_cfg_timer_cnt_end_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2pmu_cnt_global_en : 32;
    } reg;
} uha_cfg_cnt_global_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_data : 32;
    } reg;
} uha_cfg_cmo_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_state0 : 32;
    } reg;
} uha_cfg_cfgcmo_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_state1 : 32;
    } reg;
} uha_cfg_cfgcmo_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_state2 : 32;
    } reg;
} uha_cfg_cfgcmo_state2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_state3 : 32;
    } reg;
} uha_cfg_cfgcmo_state3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_ns_err_intr_en :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_cmo_ns_err_intr_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_interleave_mode :  2;
        unsigned int reserved_0              : 30;
    } reg;
} uha_cfg_interleave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_addr_mode :  1;
        unsigned int reserved_0        : 31;
    } reg;
} uha_cfg_addr_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_qos :  4;
        unsigned int reserved_0         : 28;
    } reg;
} uha_cfg_cfgcmo_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_en :  1;
        unsigned int reserved_0         : 31;
    } reg;
} uha_cfg_vwdb_cmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_flush_size :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} uha_cfg_vwdb_cmo_flush_size_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_partid_bitmap : 32;
    } reg;
} uha_cfg_vwdb_cmo_partid_bitmap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_glitch_filter :  3;
        unsigned int reserved_0            : 29;
    } reg;
} uha_cfg_glitch_filter_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_tp_vwdbcmo_fifo_thr :  5;
        unsigned int reserved_0                  : 27;
    } reg;
} uha_cfg_tp_vwdb_cmo_fifo_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt0 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt1 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt2 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt3 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt4 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt5 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt6 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_tgt7 : 10;
        unsigned int reserved_0                     : 22;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_tgt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale0 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale1 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale2 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale3 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale4 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale5 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale6 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_scale7 :  3;
        unsigned int reserved_0                       : 29;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_scale7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat0 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat1 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat2 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat3 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat4 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat5 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat6 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_sat7 : 16;
        unsigned int reserved_0                     : 16;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_sat7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt0 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt1 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt2 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt3 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt4 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt5 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt6 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_tgt7 : 10;
        unsigned int reserved_0                      : 22;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_tgt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale0 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale1 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale2 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale3 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale4 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale5 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale6 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_scale7 :  3;
        unsigned int reserved_0                        : 29;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_scale7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat0 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat1 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat2 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat3 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat4 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat5 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat6 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_sat7 : 16;
        unsigned int reserved_0                      : 16;
    } reg;
} uha_cfg_vwdb_cmo_urg_lvl_fc_sat7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_tp_vwdbcmo_fifo_fc_en :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} uha_cfg_tp_vwdbcmo_fifo_fc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_en :  2;
        unsigned int reserved_0                   : 30;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_en :  2;
        unsigned int reserved_0                    : 30;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_err_intr_clr  : 16;
        unsigned int cfg2cmo_done_intr_clr : 16;
    } reg;
} uha_cfg_cfgcmo_intr_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_qos_low :  3;
        unsigned int reserved_0              : 29;
    } reg;
} uha_cfg_vwdbcmo_qos_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_qos_high :  3;
        unsigned int reserved_0               : 29;
    } reg;
} uha_cfg_vwdbcmo_qos_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_static_fc_en :  2;
        unsigned int reserved_0                   : 30;
    } reg;
} uha_cfg_vwdbcmo_static_fc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_static_fc_en :  2;
        unsigned int reserved_0                  : 30;
    } reg;
} uha_cfg_cfgcmo_static_fc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_static_fc_tgt : 10;
        unsigned int reserved_0                    : 22;
    } reg;
} uha_cfg_vwdbcmo_static_fc_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_static_fc_tgt : 10;
        unsigned int reserved_0                   : 22;
    } reg;
} uha_cfg_cfgcmo_static_fc_tgt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_static_fc_sat : 16;
        unsigned int reserved_0                   : 16;
    } reg;
} uha_cfg_cfgcmo_static_fc_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_static_fc_sat : 16;
        unsigned int reserved_0                    : 16;
    } reg;
} uha_cfg_vwdbcmo_static_fc_sat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_static_fc_scale :  3;
        unsigned int reserved_0                     : 29;
    } reg;
} uha_cfg_cfgcmo_static_fc_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdb_static_fc_scale :  3;
        unsigned int reserved_0                   : 29;
    } reg;
} uha_cfg_vwdbcmo_static_fc_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost0 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost1 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost2 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost3 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost4 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost5 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost6 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_urg_lvl_fc_ost7 :  5;
        unsigned int reserved_0                      : 27;
    } reg;
} uha_cfg_vwdbcmo_urg_lvl_fc_ost7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_vwdbcmo_static_fc_ost :  5;
        unsigned int reserved_0                    : 27;
    } reg;
} uha_cfg_vwdbcmo_static_fc_ost_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost0 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost1 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost2 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost3 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost4 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost5 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost6 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_urg_lvl_fc_ost7 :  4;
        unsigned int reserved_0                     : 28;
    } reg;
} uha_cfg_cfgcmo_urg_lvl_fc_ost7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_static_fc_ost :  4;
        unsigned int reserved_0                   : 28;
    } reg;
} uha_cfg_cfgcmo_static_fc_ost_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_test_mode :  1;
        unsigned int reserved_0               : 31;
    } reg;
} uha_cfg_cfgcmo_test_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_test_idx : 13;
        unsigned int reserved_0              : 19;
    } reg;
} uha_cfg_cfgcmo_test_idx_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg2cmo_cfgcmo_test_way : 32;
    } reg;
} uha_cfg_cfgcmo_test_way_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_global_en :  1;
        unsigned int reserved_0    : 31;
    } reg;
} uha_cfg_dbg_global_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_chunk_sel :  5;
        unsigned int dbg_way       :  5;
        unsigned int dbg_index     : 13;
        unsigned int dbg_slice_id  :  2;
        unsigned int reserved_0    :  7;
    } reg;
} uha_cfg_dbg_ctl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_start_en :  1;
        unsigned int reserved_0   : 31;
    } reg;
} uha_cfg_dbg_start_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_dmem_data0 : 32;
    } reg;
} uha_cfg_dbg_dmem_data0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_dmem_data1 : 32;
    } reg;
} uha_cfg_dbg_dmem_data1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_tmem_data0 : 32;
    } reg;
} uha_cfg_dbg_tmem_data0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_tmem_data1 : 32;
    } reg;
} uha_cfg_dbg_tmem_data1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_done   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_dbg_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_comp_err :  1;
        unsigned int dbg_sd_err   :  1;
        unsigned int reserved_0   : 30;
    } reg;
} uha_cfg_dbg_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_err_clr :  1;
        unsigned int reserved_0  : 31;
    } reg;
} uha_cfg_dbg_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slice_id   :  2;
        unsigned int reserved_0 : 30;
    } reg;
} uha_cfg_m_slice_id_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hash_enable :  1;
        unsigned int reserved_0  :  3;
        unsigned int ddr_mode    :  1;
        unsigned int reserved_1  : 27;
    } reg;
} uha_cfg_m_cfg_hash_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_rank_bit0    :  5;
        unsigned int addrmap_sc_bit0      :  5;
        unsigned int addrmap_channel_bit0 :  5;
        unsigned int reserved_0           : 17;
    } reg;
} uha_cfg_m_addrmap1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_bank_bit0 :  5;
        unsigned int reserved_0        :  3;
        unsigned int addrmap_bank_bit1 :  5;
        unsigned int reserved_1        : 19;
    } reg;
} uha_cfg_m_addrmap3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_bg_bit0 :  5;
        unsigned int reserved_0      :  3;
        unsigned int addrmap_bg_bit1 :  5;
        unsigned int reserved_1      : 19;
    } reg;
} uha_cfg_m_addrmap4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_col_bit5 :  5;
        unsigned int reserved_0       :  3;
        unsigned int addrmap_col_bit6 :  5;
        unsigned int reserved_1       : 19;
    } reg;
} uha_cfg_m_addrmap5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_col_bit1 :  5;
        unsigned int reserved_0       :  3;
        unsigned int addrmap_col_bit2 :  5;
        unsigned int reserved_1       :  3;
        unsigned int addrmap_col_bit3 :  5;
        unsigned int reserved_2       :  3;
        unsigned int addrmap_col_bit4 :  5;
        unsigned int reserved_3       :  3;
    } reg;
} uha_cfg_m_addrmap6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_row_bit14 :  5;
        unsigned int reserved_0        :  3;
        unsigned int addrmap_row_bit15 :  5;
        unsigned int reserved_1        :  3;
        unsigned int addrmap_row_bit16 :  5;
        unsigned int reserved_2        :  3;
        unsigned int addrmap_row_bit17 :  5;
        unsigned int reserved_3        :  3;
    } reg;
} uha_cfg_m_addrmap7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_row_bit10 :  5;
        unsigned int reserved_0        :  3;
        unsigned int addrmap_row_bit11 :  5;
        unsigned int reserved_1        :  3;
        unsigned int addrmap_row_bit12 :  5;
        unsigned int reserved_2        :  3;
        unsigned int addrmap_row_bit13 :  5;
        unsigned int reserved_3        :  3;
    } reg;
} uha_cfg_m_addrmap8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_row_bit6 :  5;
        unsigned int reserved_0       :  3;
        unsigned int addrmap_row_bit7 :  5;
        unsigned int reserved_1       :  3;
        unsigned int addrmap_row_bit8 :  5;
        unsigned int reserved_2       :  3;
        unsigned int addrmap_row_bit9 :  5;
        unsigned int reserved_3       :  3;
    } reg;
} uha_cfg_m_addrmap9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_row_bit2 :  5;
        unsigned int reserved_0       :  3;
        unsigned int addrmap_row_bit3 :  5;
        unsigned int reserved_1       :  3;
        unsigned int addrmap_row_bit4 :  5;
        unsigned int reserved_2       :  3;
        unsigned int addrmap_row_bit5 :  5;
        unsigned int reserved_3       :  3;
    } reg;
} uha_cfg_m_addrmap10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addrmap_row_bit0 :  5;
        unsigned int reserved_0       :  3;
        unsigned int addrmap_row_bit1 :  5;
        unsigned int reserved_1       : 19;
    } reg;
} uha_cfg_m_addrmap11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_col5_hash_en    :  1;
        unsigned int col3_to_col5_hash_en    :  1;
        unsigned int col4_to_col5_hash_en    :  1;
        unsigned int col5_to_col5_hash_en    :  1;
        unsigned int col6_to_col5_hash_en    :  1;
        unsigned int row0_to_col5_hash_en    :  1;
        unsigned int row1_to_col5_hash_en    :  1;
        unsigned int row2_to_col5_hash_en    :  1;
        unsigned int row3_to_col5_hash_en    :  1;
        unsigned int row4_to_col5_hash_en    :  1;
        unsigned int row5_to_col5_hash_en    :  1;
        unsigned int row6_to_col5_hash_en    :  1;
        unsigned int row7_to_col5_hash_en    :  1;
        unsigned int row8_to_col5_hash_en    :  1;
        unsigned int row9_to_col5_hash_en    :  1;
        unsigned int row10_to_col5_hash_en   :  1;
        unsigned int row11_to_col5_hash_en   :  1;
        unsigned int row12_to_col5_hash_en   :  1;
        unsigned int row13_to_col5_hash_en   :  1;
        unsigned int row14_to_col5_hash_en   :  1;
        unsigned int row15_to_col5_hash_en   :  1;
        unsigned int row16_to_col5_hash_en   :  1;
        unsigned int row17_to_col5_hash_en   :  1;
        unsigned int ba0_to_col5_hash_en     :  1;
        unsigned int ba1_to_col5_hash_en     :  1;
        unsigned int bg0_to_col5_hash_en     :  1;
        unsigned int bg1_to_col5_hash_en     :  1;
        unsigned int sc_to_col5_hash_en      :  1;
        unsigned int cs_to_col5_hash_en      :  1;
        unsigned int channel_to_col5_hash_en :  1;
        unsigned int reserved_0              :  2;
    } reg;
} uha_cfg_m_col5_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_col4_hash_en    :  1;
        unsigned int col3_to_col4_hash_en    :  1;
        unsigned int col4_to_col4_hash_en    :  1;
        unsigned int col5_to_col4_hash_en    :  1;
        unsigned int col6_to_col4_hash_en    :  1;
        unsigned int row0_to_col4_hash_en    :  1;
        unsigned int row1_to_col4_hash_en    :  1;
        unsigned int row2_to_col4_hash_en    :  1;
        unsigned int row3_to_col4_hash_en    :  1;
        unsigned int row4_to_col4_hash_en    :  1;
        unsigned int row5_to_col4_hash_en    :  1;
        unsigned int row6_to_col4_hash_en    :  1;
        unsigned int row7_to_col4_hash_en    :  1;
        unsigned int row8_to_col4_hash_en    :  1;
        unsigned int row9_to_col4_hash_en    :  1;
        unsigned int row10_to_col4_hash_en   :  1;
        unsigned int row11_to_col4_hash_en   :  1;
        unsigned int row12_to_col4_hash_en   :  1;
        unsigned int row13_to_col4_hash_en   :  1;
        unsigned int row14_to_col4_hash_en   :  1;
        unsigned int row15_to_col4_hash_en   :  1;
        unsigned int row16_to_col4_hash_en   :  1;
        unsigned int row17_to_col4_hash_en   :  1;
        unsigned int ba0_to_col4_hash_en     :  1;
        unsigned int ba1_to_col4_hash_en     :  1;
        unsigned int bg0_to_col4_hash_en     :  1;
        unsigned int bg1_to_col4_hash_en     :  1;
        unsigned int sc_to_col4_hash_en      :  1;
        unsigned int cs_to_col4_hash_en      :  1;
        unsigned int channel_to_col4_hash_en :  1;
        unsigned int reserved_0              :  2;
    } reg;
} uha_cfg_m_col4_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_col3_hash_en    :  1;
        unsigned int col3_to_col3_hash_en    :  1;
        unsigned int col4_to_col3_hash_en    :  1;
        unsigned int col5_to_col3_hash_en    :  1;
        unsigned int col6_to_col3_hash_en    :  1;
        unsigned int row0_to_col3_hash_en    :  1;
        unsigned int row1_to_col3_hash_en    :  1;
        unsigned int row2_to_col3_hash_en    :  1;
        unsigned int row3_to_col3_hash_en    :  1;
        unsigned int row4_to_col3_hash_en    :  1;
        unsigned int row5_to_col3_hash_en    :  1;
        unsigned int row6_to_col3_hash_en    :  1;
        unsigned int row7_to_col3_hash_en    :  1;
        unsigned int row8_to_col3_hash_en    :  1;
        unsigned int row9_to_col3_hash_en    :  1;
        unsigned int row10_to_col3_hash_en   :  1;
        unsigned int row11_to_col3_hash_en   :  1;
        unsigned int row12_to_col3_hash_en   :  1;
        unsigned int row13_to_col3_hash_en   :  1;
        unsigned int row14_to_col3_hash_en   :  1;
        unsigned int row15_to_col3_hash_en   :  1;
        unsigned int row16_to_col3_hash_en   :  1;
        unsigned int row17_to_col3_hash_en   :  1;
        unsigned int ba0_to_col3_hash_en     :  1;
        unsigned int ba1_to_col3_hash_en     :  1;
        unsigned int bg0_to_col3_hash_en     :  1;
        unsigned int bg1_to_col3_hash_en     :  1;
        unsigned int sc_to_col3_hash_en      :  1;
        unsigned int cs_to_col3_hash_en      :  1;
        unsigned int channel_to_col3_hash_en :  1;
        unsigned int reserved_0              :  2;
    } reg;
} uha_cfg_m_col3_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_col2_hash_en    :  1;
        unsigned int col3_to_col2_hash_en    :  1;
        unsigned int col4_to_col2_hash_en    :  1;
        unsigned int col5_to_col2_hash_en    :  1;
        unsigned int col6_to_col2_hash_en    :  1;
        unsigned int row0_to_col2_hash_en    :  1;
        unsigned int row1_to_col2_hash_en    :  1;
        unsigned int row2_to_col2_hash_en    :  1;
        unsigned int row3_to_col2_hash_en    :  1;
        unsigned int row4_to_col2_hash_en    :  1;
        unsigned int row5_to_col2_hash_en    :  1;
        unsigned int row6_to_col2_hash_en    :  1;
        unsigned int row7_to_col2_hash_en    :  1;
        unsigned int row8_to_col2_hash_en    :  1;
        unsigned int row9_to_col2_hash_en    :  1;
        unsigned int row10_to_col2_hash_en   :  1;
        unsigned int row11_to_col2_hash_en   :  1;
        unsigned int row12_to_col2_hash_en   :  1;
        unsigned int row13_to_col2_hash_en   :  1;
        unsigned int row14_to_col2_hash_en   :  1;
        unsigned int row15_to_col2_hash_en   :  1;
        unsigned int row16_to_col2_hash_en   :  1;
        unsigned int row17_to_col2_hash_en   :  1;
        unsigned int ba0_to_col2_hash_en     :  1;
        unsigned int ba1_to_col2_hash_en     :  1;
        unsigned int bg0_to_col2_hash_en     :  1;
        unsigned int bg1_to_col2_hash_en     :  1;
        unsigned int sc_to_col2_hash_en      :  1;
        unsigned int cs_to_col2_hash_en      :  1;
        unsigned int channel_to_col2_hash_en :  1;
        unsigned int reserved_0              :  2;
    } reg;
} uha_cfg_m_col2_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_ba0_hash_en    :  1;
        unsigned int col3_to_ba0_hash_en    :  1;
        unsigned int col4_to_ba0_hash_en    :  1;
        unsigned int col5_to_ba0_hash_en    :  1;
        unsigned int col6_to_ba0_hash_en    :  1;
        unsigned int row0_to_ba0_hash_en    :  1;
        unsigned int row1_to_ba0_hash_en    :  1;
        unsigned int row2_to_ba0_hash_en    :  1;
        unsigned int row3_to_ba0_hash_en    :  1;
        unsigned int row4_to_ba0_hash_en    :  1;
        unsigned int row5_to_ba0_hash_en    :  1;
        unsigned int row6_to_ba0_hash_en    :  1;
        unsigned int row7_to_ba0_hash_en    :  1;
        unsigned int row8_to_ba0_hash_en    :  1;
        unsigned int row9_to_ba0_hash_en    :  1;
        unsigned int row10_to_ba0_hash_en   :  1;
        unsigned int row11_to_ba0_hash_en   :  1;
        unsigned int row12_to_ba0_hash_en   :  1;
        unsigned int row13_to_ba0_hash_en   :  1;
        unsigned int row14_to_ba0_hash_en   :  1;
        unsigned int row15_to_ba0_hash_en   :  1;
        unsigned int row16_to_ba0_hash_en   :  1;
        unsigned int row17_to_ba0_hash_en   :  1;
        unsigned int ba0_to_ba0_hash_en     :  1;
        unsigned int ba1_to_ba0_hash_en     :  1;
        unsigned int bg0_to_ba0_hash_en     :  1;
        unsigned int bg1_to_ba0_hash_en     :  1;
        unsigned int sc_to_ba0_hash_en      :  1;
        unsigned int cs_to_ba0_hash_en      :  1;
        unsigned int channel_to_ba0_hash_en :  1;
        unsigned int reserved_0             :  2;
    } reg;
} uha_cfg_m_ba0_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_ba1_hash_en    :  1;
        unsigned int col3_to_ba1_hash_en    :  1;
        unsigned int col4_to_ba1_hash_en    :  1;
        unsigned int col5_to_ba1_hash_en    :  1;
        unsigned int col6_to_ba1_hash_en    :  1;
        unsigned int row0_to_ba1_hash_en    :  1;
        unsigned int row1_to_ba1_hash_en    :  1;
        unsigned int row2_to_ba1_hash_en    :  1;
        unsigned int row3_to_ba1_hash_en    :  1;
        unsigned int row4_to_ba1_hash_en    :  1;
        unsigned int row5_to_ba1_hash_en    :  1;
        unsigned int row6_to_ba1_hash_en    :  1;
        unsigned int row7_to_ba1_hash_en    :  1;
        unsigned int row8_to_ba1_hash_en    :  1;
        unsigned int row9_to_ba1_hash_en    :  1;
        unsigned int row10_to_ba1_hash_en   :  1;
        unsigned int row11_to_ba1_hash_en   :  1;
        unsigned int row12_to_ba1_hash_en   :  1;
        unsigned int row13_to_ba1_hash_en   :  1;
        unsigned int row14_to_ba1_hash_en   :  1;
        unsigned int row15_to_ba1_hash_en   :  1;
        unsigned int row16_to_ba1_hash_en   :  1;
        unsigned int row17_to_ba1_hash_en   :  1;
        unsigned int ba0_to_ba1_hash_en     :  1;
        unsigned int ba1_to_ba1_hash_en     :  1;
        unsigned int bg0_to_ba1_hash_en     :  1;
        unsigned int bg1_to_ba1_hash_en     :  1;
        unsigned int sc_to_ba1_hash_en      :  1;
        unsigned int cs_to_ba1_hash_en      :  1;
        unsigned int channel_to_ba1_hash_en :  1;
        unsigned int reserved_0             :  2;
    } reg;
} uha_cfg_m_ba1_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_bg0_hash_en    :  1;
        unsigned int col3_to_bg0_hash_en    :  1;
        unsigned int col4_to_bg0_hash_en    :  1;
        unsigned int col5_to_bg0_hash_en    :  1;
        unsigned int col6_to_bg0_hash_en    :  1;
        unsigned int row0_to_bg0_hash_en    :  1;
        unsigned int row1_to_bg0_hash_en    :  1;
        unsigned int row2_to_bg0_hash_en    :  1;
        unsigned int row3_to_bg0_hash_en    :  1;
        unsigned int row4_to_bg0_hash_en    :  1;
        unsigned int row5_to_bg0_hash_en    :  1;
        unsigned int row6_to_bg0_hash_en    :  1;
        unsigned int row7_to_bg0_hash_en    :  1;
        unsigned int row8_to_bg0_hash_en    :  1;
        unsigned int row9_to_bg0_hash_en    :  1;
        unsigned int row10_to_bg0_hash_en   :  1;
        unsigned int row11_to_bg0_hash_en   :  1;
        unsigned int row12_to_bg0_hash_en   :  1;
        unsigned int row13_to_bg0_hash_en   :  1;
        unsigned int row14_to_bg0_hash_en   :  1;
        unsigned int row15_to_bg0_hash_en   :  1;
        unsigned int row16_to_bg0_hash_en   :  1;
        unsigned int row17_to_bg0_hash_en   :  1;
        unsigned int ba0_to_bg0_hash_en     :  1;
        unsigned int ba1_to_bg0_hash_en     :  1;
        unsigned int bg0_to_bg0_hash_en     :  1;
        unsigned int bg1_to_bg0_hash_en     :  1;
        unsigned int sc_to_bg0_hash_en      :  1;
        unsigned int cs_to_bg0_hash_en      :  1;
        unsigned int channel_to_bg0_hash_en :  1;
        unsigned int reserved_0             :  2;
    } reg;
} uha_cfg_m_bg0_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_bg1_hash_en    :  1;
        unsigned int col3_to_bg1_hash_en    :  1;
        unsigned int col4_to_bg1_hash_en    :  1;
        unsigned int col5_to_bg1_hash_en    :  1;
        unsigned int col6_to_bg1_hash_en    :  1;
        unsigned int row0_to_bg1_hash_en    :  1;
        unsigned int row1_to_bg1_hash_en    :  1;
        unsigned int row2_to_bg1_hash_en    :  1;
        unsigned int row3_to_bg1_hash_en    :  1;
        unsigned int row4_to_bg1_hash_en    :  1;
        unsigned int row5_to_bg1_hash_en    :  1;
        unsigned int row6_to_bg1_hash_en    :  1;
        unsigned int row7_to_bg1_hash_en    :  1;
        unsigned int row8_to_bg1_hash_en    :  1;
        unsigned int row9_to_bg1_hash_en    :  1;
        unsigned int row10_to_bg1_hash_en   :  1;
        unsigned int row11_to_bg1_hash_en   :  1;
        unsigned int row12_to_bg1_hash_en   :  1;
        unsigned int row13_to_bg1_hash_en   :  1;
        unsigned int row14_to_bg1_hash_en   :  1;
        unsigned int row15_to_bg1_hash_en   :  1;
        unsigned int row16_to_bg1_hash_en   :  1;
        unsigned int row17_to_bg1_hash_en   :  1;
        unsigned int ba0_to_bg1_hash_en     :  1;
        unsigned int ba1_to_bg1_hash_en     :  1;
        unsigned int bg0_to_bg1_hash_en     :  1;
        unsigned int bg1_to_bg1_hash_en     :  1;
        unsigned int sc_to_bg1_hash_en      :  1;
        unsigned int cs_to_bg1_hash_en      :  1;
        unsigned int channel_to_bg1_hash_en :  1;
        unsigned int reserved_0             :  2;
    } reg;
} uha_cfg_m_bg1_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_cs_hash_en    :  1;
        unsigned int col3_to_cs_hash_en    :  1;
        unsigned int col4_to_cs_hash_en    :  1;
        unsigned int col5_to_cs_hash_en    :  1;
        unsigned int col6_to_cs_hash_en    :  1;
        unsigned int row0_to_cs_hash_en    :  1;
        unsigned int row1_to_cs_hash_en    :  1;
        unsigned int row2_to_cs_hash_en    :  1;
        unsigned int row3_to_cs_hash_en    :  1;
        unsigned int row4_to_cs_hash_en    :  1;
        unsigned int row5_to_cs_hash_en    :  1;
        unsigned int row6_to_cs_hash_en    :  1;
        unsigned int row7_to_cs_hash_en    :  1;
        unsigned int row8_to_cs_hash_en    :  1;
        unsigned int row9_to_cs_hash_en    :  1;
        unsigned int row10_to_cs_hash_en   :  1;
        unsigned int row11_to_cs_hash_en   :  1;
        unsigned int row12_to_cs_hash_en   :  1;
        unsigned int row13_to_cs_hash_en   :  1;
        unsigned int row14_to_cs_hash_en   :  1;
        unsigned int row15_to_cs_hash_en   :  1;
        unsigned int row16_to_cs_hash_en   :  1;
        unsigned int row17_to_cs_hash_en   :  1;
        unsigned int ba0_to_cs_hash_en     :  1;
        unsigned int ba1_to_cs_hash_en     :  1;
        unsigned int bg0_to_cs_hash_en     :  1;
        unsigned int bg1_to_cs_hash_en     :  1;
        unsigned int sc_to_cs_hash_en      :  1;
        unsigned int cs_to_cs_hash_en      :  1;
        unsigned int channel_to_cs_hash_en :  1;
        unsigned int reserved_0            :  2;
    } reg;
} uha_cfg_m_cs_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_sc_hash_en    :  1;
        unsigned int col3_to_sc_hash_en    :  1;
        unsigned int col4_to_sc_hash_en    :  1;
        unsigned int col5_to_sc_hash_en    :  1;
        unsigned int col6_to_sc_hash_en    :  1;
        unsigned int row0_to_sc_hash_en    :  1;
        unsigned int row1_to_sc_hash_en    :  1;
        unsigned int row2_to_sc_hash_en    :  1;
        unsigned int row3_to_sc_hash_en    :  1;
        unsigned int row4_to_sc_hash_en    :  1;
        unsigned int row5_to_sc_hash_en    :  1;
        unsigned int row6_to_sc_hash_en    :  1;
        unsigned int row7_to_sc_hash_en    :  1;
        unsigned int row8_to_sc_hash_en    :  1;
        unsigned int row9_to_sc_hash_en    :  1;
        unsigned int row10_to_sc_hash_en   :  1;
        unsigned int row11_to_sc_hash_en   :  1;
        unsigned int row12_to_sc_hash_en   :  1;
        unsigned int row13_to_sc_hash_en   :  1;
        unsigned int row14_to_sc_hash_en   :  1;
        unsigned int row15_to_sc_hash_en   :  1;
        unsigned int row16_to_sc_hash_en   :  1;
        unsigned int row17_to_sc_hash_en   :  1;
        unsigned int ba0_to_sc_hash_en     :  1;
        unsigned int ba1_to_sc_hash_en     :  1;
        unsigned int bg0_to_sc_hash_en     :  1;
        unsigned int bg1_to_sc_hash_en     :  1;
        unsigned int sc_to_sc_hash_en      :  1;
        unsigned int cs_to_sc_hash_en      :  1;
        unsigned int channel_to_sc_hash_en :  1;
        unsigned int reserved_0            :  2;
    } reg;
} uha_cfg_m_sc_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int col2_to_channel_hash_en    :  1;
        unsigned int col3_to_channel_hash_en    :  1;
        unsigned int col4_to_channel_hash_en    :  1;
        unsigned int col5_to_channel_hash_en    :  1;
        unsigned int col6_to_channel_hash_en    :  1;
        unsigned int row0_to_channel_hash_en    :  1;
        unsigned int row1_to_channel_hash_en    :  1;
        unsigned int row2_to_channel_hash_en    :  1;
        unsigned int row3_to_channel_hash_en    :  1;
        unsigned int row4_to_channel_hash_en    :  1;
        unsigned int row5_to_channel_hash_en    :  1;
        unsigned int row6_to_channel_hash_en    :  1;
        unsigned int row7_to_channel_hash_en    :  1;
        unsigned int row8_to_channel_hash_en    :  1;
        unsigned int row9_to_channel_hash_en    :  1;
        unsigned int row10_to_channel_hash_en   :  1;
        unsigned int row11_to_channel_hash_en   :  1;
        unsigned int row12_to_channel_hash_en   :  1;
        unsigned int row13_to_channel_hash_en   :  1;
        unsigned int row14_to_channel_hash_en   :  1;
        unsigned int row15_to_channel_hash_en   :  1;
        unsigned int row16_to_channel_hash_en   :  1;
        unsigned int row17_to_channel_hash_en   :  1;
        unsigned int ba0_to_channel_hash_en     :  1;
        unsigned int ba1_to_channel_hash_en     :  1;
        unsigned int bg0_to_channel_hash_en     :  1;
        unsigned int bg1_to_channel_hash_en     :  1;
        unsigned int sc_to_channel_hash_en      :  1;
        unsigned int cs_to_channel_hash_en      :  1;
        unsigned int channel_to_channel_hash_en :  1;
        unsigned int reserved_0                 :  2;
    } reg;
} uha_cfg_m_channel_hash_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_read_inv_ena : 32;
    } reg;
} uha_cfg_partid_read_inv_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_cfgcmo_secure_ena :  1;
        unsigned int reserved_0             : 31;
    } reg;
} uha_cfg_vwdb_cfgcmo_secure_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_sec_en :  1;
        unsigned int reserved_0 : 31;
    } reg;
} uha_cfg_dbg_sec_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_acpu_access_ena : 32;
    } reg;
} uha_cfg_partid_acpu_access_ena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tail_ver   : 32;
    } reg;
} uha_cfg_tail_version_t;

#endif
