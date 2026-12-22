/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_l2c_cfg
 *
 */

#ifndef __BELL_L2C_CFG_REGIF_H__
#define __BELL_L2C_CFG_REGIF_H__

#define BELL_L2C_CFG_HEAD                              0x0000
#define BELL_L2C_CFG_GLOBAL_CFG                        0x0004
#define BELL_L2C_CFG_GLOBAL_CFG_INTERLEAVE_UNIT_SHIFT                              0
#define BELL_L2C_CFG_GLOBAL_CFG_INTERLEAVE_UNIT_MASK                               0x00000003
#define BELL_L2C_CFG_GLOBAL_CFG_DISPATCH_HASH_ENABLE_SHIFT                         2
#define BELL_L2C_CFG_GLOBAL_CFG_DISPATCH_HASH_ENABLE_MASK                          0x00000004
#define BELL_L2C_CFG_GLOBAL_CFG_RW_OSD_NUM_SHIFT                                   3
#define BELL_L2C_CFG_GLOBAL_CFG_RW_OSD_NUM_MASK                                    0x000003f8
#define BELL_L2C_CFG_GLOBAL_CFG_MEMATTR_SHIFT                                      10
#define BELL_L2C_CFG_GLOBAL_CFG_MEMATTR_MASK                                       0x00003c00
#define BELL_L2C_CFG_GLOBAL_CFG_L2C_CG_DISABLE_SHIFT                               14
#define BELL_L2C_CFG_GLOBAL_CFG_L2C_CG_DISABLE_MASK                                0x00004000
#define BELL_L2C_CFG_GLOBAL_CFG_TRANSCLASS_0_CFG_SHIFT                             15
#define BELL_L2C_CFG_GLOBAL_CFG_TRANSCLASS_0_CFG_MASK                              0x00078000
#define BELL_L2C_CFG_GLOBAL_CFG_TRANSCLASS_1_CFG_SHIFT                             19
#define BELL_L2C_CFG_GLOBAL_CFG_TRANSCLASS_1_CFG_MASK                              0x00780000
#define BELL_L2C_CFG_GLOBAL_CFG_RETRY_EN_SHIFT                                     23
#define BELL_L2C_CFG_GLOBAL_CFG_RETRY_EN_MASK                                      0x00800000
#define BELL_L2C_CFG_PARTGP0_CFG                       0x0008
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_0_SHIFT                                    0
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_0_MASK                                     0x000003ff
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_1_SHIFT                                    10
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_1_MASK                                     0x000ffc00
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_2_SHIFT                                    20
#define BELL_L2C_CFG_PARTGP0_CFG_PARTID_2_MASK                                     0x3ff00000
#define BELL_L2C_CFG_PARTGP1_CFG                       0x000c
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_3_SHIFT                                    0
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_3_MASK                                     0x000003ff
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_4_SHIFT                                    10
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_4_MASK                                     0x000ffc00
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_5_SHIFT                                    20
#define BELL_L2C_CFG_PARTGP1_CFG_PARTID_5_MASK                                     0x3ff00000
#define BELL_L2C_CFG_PARTGP2_CFG                       0x0010
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_6_SHIFT                                    0
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_6_MASK                                     0x000003ff
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_7_SHIFT                                    10
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_7_MASK                                     0x000ffc00
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_8_SHIFT                                    20
#define BELL_L2C_CFG_PARTGP2_CFG_PARTID_8_MASK                                     0x3ff00000
#define BELL_L2C_CFG_PARTGP3_CFG                       0x0014
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_9_SHIFT                                    0
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_9_MASK                                     0x000003ff
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_10_SHIFT                                   10
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_10_MASK                                    0x000ffc00
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_11_SHIFT                                   20
#define BELL_L2C_CFG_PARTGP3_CFG_PARTID_11_MASK                                    0x3ff00000
#define BELL_L2C_CFG_PARTGP4_CFG                       0x0018
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_12_SHIFT                                   0
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_12_MASK                                    0x000003ff
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_13_SHIFT                                   10
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_13_MASK                                    0x000ffc00
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_14_SHIFT                                   20
#define BELL_L2C_CFG_PARTGP4_CFG_PARTID_14_MASK                                    0x3ff00000
#define BELL_L2C_CFG_PARTGP5_CFG                       0x001c
#define BELL_L2C_CFG_PARTGP5_CFG_PARTID_15_SHIFT                                   0
#define BELL_L2C_CFG_PARTGP5_CFG_PARTID_15_MASK                                    0x000003ff
#define BELL_L2C_CFG_BW_CTR_D_CFG0                     0x0020
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_D_CFC_EN_CFG0_SHIFT                          0
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_D_CFC_EN_CFG0_MASK                           0x00000001
#define BELL_L2C_CFG_BW_CTR_D_CFG0_URG_LEVEL_ENABLE_CFG0_SHIFT                     1
#define BELL_L2C_CFG_BW_CTR_D_CFG0_URG_LEVEL_ENABLE_CFG0_MASK                      0x00000002
#define BELL_L2C_CFG_BW_CTR_D_CFG0_CBUSY_LEVEL_ENABLE_CFG0_SHIFT                   2
#define BELL_L2C_CFG_BW_CTR_D_CFG0_CBUSY_LEVEL_ENABLE_CFG0_MASK                    0x00000004
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_SCALE_D_CFG0_SHIFT                           3
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_SCALE_D_CFG0_MASK                            0x00000038
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_SAT_D_CFG0_SHIFT                             6
#define BELL_L2C_CFG_BW_CTR_D_CFG0_BW_SAT_D_CFG0_MASK                              0x003fffc0
#define BELL_L2C_CFG_BW_CTR_D_CFG1                     0x0024
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_D_CFC_EN_CFG1_SHIFT                          0
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_D_CFC_EN_CFG1_MASK                           0x00000001
#define BELL_L2C_CFG_BW_CTR_D_CFG1_URG_LEVEL_ENABLE_CFG1_SHIFT                     1
#define BELL_L2C_CFG_BW_CTR_D_CFG1_URG_LEVEL_ENABLE_CFG1_MASK                      0x00000002
#define BELL_L2C_CFG_BW_CTR_D_CFG1_CBUSY_LEVEL_ENABLE_CFG1_SHIFT                   2
#define BELL_L2C_CFG_BW_CTR_D_CFG1_CBUSY_LEVEL_ENABLE_CFG1_MASK                    0x00000004
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_SCALE_D_CFG1_SHIFT                           3
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_SCALE_D_CFG1_MASK                            0x00000038
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_SAT_D_CFG1_SHIFT                             6
#define BELL_L2C_CFG_BW_CTR_D_CFG1_BW_SAT_D_CFG1_MASK                              0x003fffc0
#define BELL_L2C_CFG_BW_CTR_S_CFG                      0x0028
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_S_CFC_EN_SHIFT                                0
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_S_CFC_EN_MASK                                 0x00000001
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_TGT_S_CFG_SHIFT                               1
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_TGT_S_CFG_MASK                                0x000007fe
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_SCALE_S_CFG_SHIFT                             11
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_SCALE_S_CFG_MASK                              0x00003800
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_SAT_S_CFG_SHIFT                               14
#define BELL_L2C_CFG_BW_CTR_S_CFG_BW_SAT_S_CFG_MASK                                0x3fffc000
#define BELL_L2C_CFG_QOS_GROUP_0_CFG                   0x002c
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_0_READ_SHIFT                              0
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_0_READ_MASK                               0x0000000f
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_0_WRITE_SHIFT                             4
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_0_WRITE_MASK                              0x000000f0
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_1_READ_SHIFT                              8
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_1_READ_MASK                               0x00000f00
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_1_WRITE_SHIFT                             12
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_1_WRITE_MASK                              0x0000f000
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_2_READ_SHIFT                              16
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_2_READ_MASK                               0x000f0000
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_2_WRITE_SHIFT                             20
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_2_WRITE_MASK                              0x00f00000
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_3_READ_SHIFT                              24
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_3_READ_MASK                               0x0f000000
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_3_WRITE_SHIFT                             28
#define BELL_L2C_CFG_QOS_GROUP_0_CFG_QOS_3_WRITE_MASK                              0xf0000000
#define BELL_L2C_CFG_QOS_GROUP_1_CFG                   0x0030
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_4_READ_SHIFT                              0
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_4_READ_MASK                               0x0000000f
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_4_WRITE_SHIFT                             4
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_4_WRITE_MASK                              0x000000f0
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_5_READ_SHIFT                              8
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_5_READ_MASK                               0x00000f00
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_5_WRITE_SHIFT                             12
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_5_WRITE_MASK                              0x0000f000
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_6_READ_SHIFT                              16
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_6_READ_MASK                               0x000f0000
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_6_WRITE_SHIFT                             20
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_6_WRITE_MASK                              0x00f00000
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_7_READ_SHIFT                              24
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_7_READ_MASK                               0x0f000000
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_7_WRITE_SHIFT                             28
#define BELL_L2C_CFG_QOS_GROUP_1_CFG_QOS_7_WRITE_MASK                              0xf0000000
#define BELL_L2C_CFG_QOS_GROUP_2_CFG                   0x0034
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_8_READ_SHIFT                              0
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_8_READ_MASK                               0x0000000f
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_8_WRITE_SHIFT                             4
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_8_WRITE_MASK                              0x000000f0
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_9_READ_SHIFT                              8
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_9_READ_MASK                               0x00000f00
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_9_WRITE_SHIFT                             12
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_9_WRITE_MASK                              0x0000f000
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_10_READ_SHIFT                             16
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_10_READ_MASK                              0x000f0000
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_10_WRITE_SHIFT                            20
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_10_WRITE_MASK                             0x00f00000
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_11_READ_SHIFT                             24
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_11_READ_MASK                              0x0f000000
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_11_WRITE_SHIFT                            28
#define BELL_L2C_CFG_QOS_GROUP_2_CFG_QOS_11_WRITE_MASK                             0xf0000000
#define BELL_L2C_CFG_QOS_GROUP_3_CFG                   0x0038
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_12_READ_SHIFT                             0
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_12_READ_MASK                              0x0000000f
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_12_WRITE_SHIFT                            4
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_12_WRITE_MASK                             0x000000f0
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_13_READ_SHIFT                             8
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_13_READ_MASK                              0x00000f00
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_13_WRITE_SHIFT                            12
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_13_WRITE_MASK                             0x0000f000
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_14_READ_SHIFT                             16
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_14_READ_MASK                              0x000f0000
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_14_WRITE_SHIFT                            20
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_14_WRITE_MASK                             0x00f00000
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_15_READ_SHIFT                             24
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_15_READ_MASK                              0x0f000000
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_15_WRITE_SHIFT                            28
#define BELL_L2C_CFG_QOS_GROUP_3_CFG_QOS_15_WRITE_MASK                             0xf0000000
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG0                 0x003c
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG0_TGT_VAL_0_CFG0_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG0_TGT_VAL_0_CFG0_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG0_TGT_VAL_1_CFG0_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG0_TGT_VAL_1_CFG0_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG0                 0x0040
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG0_TGT_VAL_2_CFG0_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG0_TGT_VAL_2_CFG0_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG0_TGT_VAL_3_CFG0_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG0_TGT_VAL_3_CFG0_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG0                 0x0044
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG0_TGT_VAL_4_CFG0_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG0_TGT_VAL_4_CFG0_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG0_TGT_VAL_5_CFG0_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG0_TGT_VAL_5_CFG0_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG0                 0x0048
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG0_TGT_VAL_6_CFG0_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG0_TGT_VAL_6_CFG0_MASK                         0x0000ffff
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0                0x004c
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_0_CFG0_SHIFT                       0
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_0_CFG0_MASK                        0x000000ff
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_1_CFG0_SHIFT                       8
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_1_CFG0_MASK                        0x0000ff00
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_2_CFG0_SHIFT                       16
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_2_CFG0_MASK                        0x00ff0000
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_3_CFG0_SHIFT                       24
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG0_OSD_VAL_3_CFG0_MASK                        0xff000000
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0                0x0050
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_4_CFG0_SHIFT                       0
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_4_CFG0_MASK                        0x000000ff
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_5_CFG0_SHIFT                       8
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_5_CFG0_MASK                        0x0000ff00
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_6_CFG0_SHIFT                       16
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG0_OSD_VAL_6_CFG0_MASK                        0x00ff0000
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG1                 0x0054
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG1_TGT_VAL_0_CFG1_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG1_TGT_VAL_0_CFG1_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG1_TGT_VAL_1_CFG1_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_0_CFG1_TGT_VAL_1_CFG1_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG1                 0x0058
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG1_TGT_VAL_2_CFG1_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG1_TGT_VAL_2_CFG1_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG1_TGT_VAL_3_CFG1_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_1_CFG1_TGT_VAL_3_CFG1_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG1                 0x005c
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG1_TGT_VAL_4_CFG1_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG1_TGT_VAL_4_CFG1_MASK                         0x0000ffff
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG1_TGT_VAL_5_CFG1_SHIFT                        16
#define BELL_L2C_CFG_BW_N_GROUP_2_CFG1_TGT_VAL_5_CFG1_MASK                         0xffff0000
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG1                 0x0060
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG1_TGT_VAL_6_CFG1_SHIFT                        0
#define BELL_L2C_CFG_BW_N_GROUP_3_CFG1_TGT_VAL_6_CFG1_MASK                         0x0000ffff
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1                0x0064
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_0_CFG1_SHIFT                       0
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_0_CFG1_MASK                        0x000000ff
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_1_CFG1_SHIFT                       8
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_1_CFG1_MASK                        0x0000ff00
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_2_CFG1_SHIFT                       16
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_2_CFG1_MASK                        0x00ff0000
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_3_CFG1_SHIFT                       24
#define BELL_L2C_CFG_OSD_M_GROUP_0_CFG1_OSD_VAL_3_CFG1_MASK                        0xff000000
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1                0x0068
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_4_CFG1_SHIFT                       0
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_4_CFG1_MASK                        0x000000ff
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_5_CFG1_SHIFT                       8
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_5_CFG1_MASK                        0x0000ff00
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_6_CFG1_SHIFT                       16
#define BELL_L2C_CFG_OSD_M_GROUP_1_CFG1_OSD_VAL_6_CFG1_MASK                        0x00ff0000
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG             0x006c
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_L_THRESHOLD_SHIFT               0
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_L_THRESHOLD_MASK                0x000003ff
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_H_THRESHOLD_SHIFT               10
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_H_THRESHOLD_MASK                0x000ffc00
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_TIMEOUT_VAL_SHIFT               20
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_TIMEOUT_VAL_MASK                0x3ff00000
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_TINEOUT_EN_SHIFT                30
#define BELL_L2C_CFG_TRANS_THRESHOLD_0_CFG_TRANS_0_TINEOUT_EN_MASK                 0x40000000
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG             0x0070
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_L_THRESHOLD_SHIFT               0
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_L_THRESHOLD_MASK                0x000003ff
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_H_THRESHOLD_SHIFT               10
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_H_THRESHOLD_MASK                0x000ffc00
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_TIMEOUT_VAL_SHIFT               20
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_TIMEOUT_VAL_MASK                0x3ff00000
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_TINEOUT_EN_SHIFT                30
#define BELL_L2C_CFG_TRANS_THRESHOLD_1_CFG_TRANS_1_TINEOUT_EN_MASK                 0x40000000
#define BELL_L2C_CFG_DB_L2C_BUSY                       0x4000
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CORE_ACTIVE_PRE_SHIFT                         0
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CORE_ACTIVE_PRE_MASK                          0x00000001
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CUPM_BUSY_SHIFT                               1
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CUPM_BUSY_MASK                                0x00000002
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CUPS_BUSY_SHIFT                               2
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_CUPS_BUSY_MASK                                0x00000004
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_IFIFO_BUSY_SHIFT                              3
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_IFIFO_BUSY_MASK                               0x00000008
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_WDBUF_BUSY_SHIFT                              4
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_WDBUF_BUSY_MASK                               0x00000010
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_TAG_BUSY_SHIFT                                5
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_TAG_BUSY_MASK                                 0x00000020
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_RQ_BUSY_SHIFT                                 6
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_RQ_BUSY_MASK                                  0x00000040
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_PQ_BUSY_SHIFT                                 7
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_PQ_BUSY_MASK                                  0x00000080
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_DA_BUSY_SHIFT                                 8
#define BELL_L2C_CFG_DB_L2C_BUSY_L2C_DA_BUSY_MASK                                  0x00000100
#define BELL_L2C_CFG_DB_L2C_SLVCNT0                    0x4004
#define BELL_L2C_CFG_DB_L2C_SLVCNT1                    0x4008
#define BELL_L2C_CFG_DB_L2C_SLVCNT2                    0x400c
#define BELL_L2C_CFG_DB_L2C_SLVCNT3                    0x4010
#define BELL_L2C_CFG_DB_L2C_SLVCNT4                    0x4014
#define BELL_L2C_CFG_DB_L2C_SLVCNT5                    0x4018
#define BELL_L2C_CFG_DB_L2C_SLVCNT6                    0x401c
#define BELL_L2C_CFG_DB_L2C_SLVCNT7                    0x4020
#define BELL_L2C_CFG_DB_L2C_SLVCNT8                    0x4024
#define BELL_L2C_CFG_DB_L2C_SLVCNT9                    0x4028
#define BELL_L2C_CFG_DB_L2C_SLVCNT10                   0x402c
#define BELL_L2C_CFG_DB_IFIFO_CTR                      0x4030
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_NEMPTY_FCHK_SHIFT                      0
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_NEMPTY_FCHK_MASK                       0x00000001
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_WDAT_OVERREAD_ERROR_SHIFT              1
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_WDAT_OVERREAD_ERROR_MASK               0x00000002
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_WDAT_OVERWRITE_ERROR_SHIFT             2
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_WDBUF_WDAT_OVERWRITE_ERROR_MASK              0x00000004
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_CMOQ_NEMPTY_FCHK_SHIFT                 3
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_CMOQ_NEMPTY_FCHK_MASK                  0x00000008
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID0_SHIFT         4
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID0_MASK          0x00000010
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID1_SHIFT         5
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID1_MASK          0x00000020
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID2_SHIFT         6
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID2_MASK          0x00000040
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID3_SHIFT         7
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID3_MASK          0x00000080
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID4_SHIFT         8
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID4_MASK          0x00000100
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID5_SHIFT         9
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID5_MASK          0x00000200
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID6_SHIFT         10
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID6_MASK          0x00000400
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID7_SHIFT         11
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_OVERFLOW_ERROR_PID7_MASK          0x00000800
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID0_SHIFT        12
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID0_MASK         0x00001000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID1_SHIFT        13
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID1_MASK         0x00002000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID2_SHIFT        14
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID2_MASK         0x00004000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID3_SHIFT        15
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID3_MASK         0x00008000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID4_SHIFT        16
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID4_MASK         0x00010000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID5_SHIFT        17
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID5_MASK         0x00020000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID6_SHIFT        18
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID6_MASK         0x00040000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID7_SHIFT        19
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_PCNT_UNDERFLOW_ERROR_PID7_MASK         0x00080000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_CMOQ_OVERWRITE_ERROR_SHIFT             20
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2C_IFIFO_CMOQ_OVERWRITE_ERROR_MASK              0x00100000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2_CUP_SLV_RETRY_SRC_NUM_OVERFLOW_ERROR_L2C_SHIFT 21
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2_CUP_SLV_RETRY_SRC_NUM_OVERFLOW_ERROR_L2C_MASK  0x00200000
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2_CUP_SLV_RETRY_TGTID_CONFLICT_ERROR_L2C_SHIFT  22
#define BELL_L2C_CFG_DB_IFIFO_CTR_L2_CUP_SLV_RETRY_TGTID_CONFLICT_ERROR_L2C_MASK   0x00400000
#define BELL_L2C_CFG_DB_TAG                            0x4034
#define BELL_L2C_CFG_DB_TAG_S1_PIPE_VLD_SHIFT                                      0
#define BELL_L2C_CFG_DB_TAG_S1_PIPE_VLD_MASK                                       0x00000001
#define BELL_L2C_CFG_DB_TAG_S2_PIPE_VLD_SHIFT                                      1
#define BELL_L2C_CFG_DB_TAG_S2_PIPE_VLD_MASK                                       0x00000002
#define BELL_L2C_CFG_DB_TAG_S3_PIPE_EN_DLY_SHIFT                                   2
#define BELL_L2C_CFG_DB_TAG_S3_PIPE_EN_DLY_MASK                                    0x00000004
#define BELL_L2C_CFG_DB_TAG_S2_HT_TAG_CMO_NEED_LOOP_SHIFT                          3
#define BELL_L2C_CFG_DB_TAG_S2_HT_TAG_CMO_NEED_LOOP_MASK                           0x00000008
#define BELL_L2C_CFG_DB_TAG_S2_HT_TAG_CMO_LOOP_WAY_DONE_SHIFT                      4
#define BELL_L2C_CFG_DB_TAG_S2_HT_TAG_CMO_LOOP_WAY_DONE_MASK                       0x00000010
#define BELL_L2C_CFG_DB_TAG_PQ_TAG_REQ_RDY0_SHIFT                                  5
#define BELL_L2C_CFG_DB_TAG_PQ_TAG_REQ_RDY0_MASK                                   0x00000020
#define BELL_L2C_CFG_DB_TAG_RQ_TAG_REQ_RDY_SHIFT                                   6
#define BELL_L2C_CFG_DB_TAG_RQ_TAG_REQ_RDY_MASK                                    0x00000040
#define BELL_L2C_CFG_DB_TAG_DEBUG_L2C_LINE_REP_VLD_SHIFT                           7
#define BELL_L2C_CFG_DB_TAG_DEBUG_L2C_LINE_REP_VLD_MASK                            0x00000080
#define BELL_L2C_CFG_DB_TAG_CNT_GP0                    0x4038
#define BELL_L2C_CFG_DB_TAG_CNT_GP0_HT_TAG_PARTID_CNT_AR_0_SHIFT                   0
#define BELL_L2C_CFG_DB_TAG_CNT_GP0_HT_TAG_PARTID_CNT_AR_0_MASK                    0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP0_HT_TAG_PARTID_CNT_AR_1_SHIFT                   16
#define BELL_L2C_CFG_DB_TAG_CNT_GP0_HT_TAG_PARTID_CNT_AR_1_MASK                    0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP1                    0x403c
#define BELL_L2C_CFG_DB_TAG_CNT_GP1_HT_TAG_PARTID_CNT_AR_2_SHIFT                   0
#define BELL_L2C_CFG_DB_TAG_CNT_GP1_HT_TAG_PARTID_CNT_AR_2_MASK                    0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP1_HT_TAG_PARTID_CNT_AR_3_SHIFT                   16
#define BELL_L2C_CFG_DB_TAG_CNT_GP1_HT_TAG_PARTID_CNT_AR_3_MASK                    0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP2                    0x4040
#define BELL_L2C_CFG_DB_TAG_CNT_GP2_HT_TAG_PARTID_CNT_AR_4_SHIFT                   0
#define BELL_L2C_CFG_DB_TAG_CNT_GP2_HT_TAG_PARTID_CNT_AR_4_MASK                    0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP2_HT_TAG_PARTID_CNT_AR_5_SHIFT                   16
#define BELL_L2C_CFG_DB_TAG_CNT_GP2_HT_TAG_PARTID_CNT_AR_5_MASK                    0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP3                    0x4044
#define BELL_L2C_CFG_DB_TAG_CNT_GP3_HT_TAG_PARTID_CNT_AR_6_SHIFT                   0
#define BELL_L2C_CFG_DB_TAG_CNT_GP3_HT_TAG_PARTID_CNT_AR_6_MASK                    0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP3_HT_TAG_PARTID_CNT_AR_7_SHIFT                   16
#define BELL_L2C_CFG_DB_TAG_CNT_GP3_HT_TAG_PARTID_CNT_AR_7_MASK                    0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP4                    0x4048
#define BELL_L2C_CFG_DB_TAG_CNT_GP4_HT_TAG_PARTID_CNT_AR_8_SHIFT                   0
#define BELL_L2C_CFG_DB_TAG_CNT_GP4_HT_TAG_PARTID_CNT_AR_8_MASK                    0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP4_HT_TAG_PARTID_CNT_AR_9_SHIFT                   16
#define BELL_L2C_CFG_DB_TAG_CNT_GP4_HT_TAG_PARTID_CNT_AR_9_MASK                    0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP5                    0x404c
#define BELL_L2C_CFG_DB_TAG_CNT_GP5_HT_TAG_PARTID_CNT_AR_10_SHIFT                  0
#define BELL_L2C_CFG_DB_TAG_CNT_GP5_HT_TAG_PARTID_CNT_AR_10_MASK                   0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP5_HT_TAG_PARTID_CNT_AR_11_SHIFT                  16
#define BELL_L2C_CFG_DB_TAG_CNT_GP5_HT_TAG_PARTID_CNT_AR_11_MASK                   0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP6                    0x4050
#define BELL_L2C_CFG_DB_TAG_CNT_GP6_HT_TAG_PARTID_CNT_AR_12_SHIFT                  0
#define BELL_L2C_CFG_DB_TAG_CNT_GP6_HT_TAG_PARTID_CNT_AR_12_MASK                   0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP6_HT_TAG_PARTID_CNT_AR_13_SHIFT                  16
#define BELL_L2C_CFG_DB_TAG_CNT_GP6_HT_TAG_PARTID_CNT_AR_13_MASK                   0x07ff0000
#define BELL_L2C_CFG_DB_TAG_CNT_GP7                    0x4054
#define BELL_L2C_CFG_DB_TAG_CNT_GP7_HT_TAG_PARTID_CNT_AR_14_SHIFT                  0
#define BELL_L2C_CFG_DB_TAG_CNT_GP7_HT_TAG_PARTID_CNT_AR_14_MASK                   0x000007ff
#define BELL_L2C_CFG_DB_TAG_CNT_GP7_HT_TAG_PARTID_CNT_AR_15_SHIFT                  16
#define BELL_L2C_CFG_DB_TAG_CNT_GP7_HT_TAG_PARTID_CNT_AR_15_MASK                   0x07ff0000
#define BELL_L2C_CFG_DB_RQ_BUSY                        0x4058
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_RQLL_BUSY_SHIFT                                 0
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_RQLL_BUSY_MASK                                  0x00000001
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_PIPE_BUSY_SHIFT                                 1
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_PIPE_BUSY_MASK                                  0x00000002
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_SLBUF_BUSY_SHIFT                                2
#define BELL_L2C_CFG_DB_RQ_BUSY_RQ_SLBUF_BUSY_MASK                                 0x00000004
#define BELL_L2C_CFG_DB_RQ_RQLL                        0x405c
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_GP_ACK_NOT_ONEHOT_ERROR_L2C_RQLL_SHIFT      0
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_GP_ACK_NOT_ONEHOT_ERROR_L2C_RQLL_MASK       0x00000001
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_NEW_ATTACHED_SAME_ERROR_L2C_RQLL_SHIFT      1
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_NEW_ATTACHED_SAME_ERROR_L2C_RQLL_MASK       0x00000002
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_MULTI_ATTACHED_NODE_ERROR_L2C_RQLL_SHIFT    2
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_MULTI_ATTACHED_NODE_ERROR_L2C_RQLL_MASK     0x00000004
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_RQBUF_CRDT_OVERFLOW_ERROR_SHIFT           3
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_RQBUF_CRDT_OVERFLOW_ERROR_MASK            0x00000008
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_SLBUF_CRDT_OVERFLOW_ERROR_SHIFT           4
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_SLBUF_CRDT_OVERFLOW_ERROR_MASK            0x00000010
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_WRBUF_CRDT_OVERFLOW_ERROR_SHIFT           5
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_WRBUF_CRDT_OVERFLOW_ERROR_MASK            0x00000020
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_ATMBUF_CRDT_OVERFLOW_ERROR_SHIFT          6
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_ATMBUF_CRDT_OVERFLOW_ERROR_MASK           0x00000040
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_POP_REQ_FCHK_L2C_RQLL_SHIFT                 7
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_POP_REQ_FCHK_L2C_RQLL_MASK                  0x00000080
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_POP_LINK_ID_FCHK_L2C_RQLL_SHIFT             8
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_POP_LINK_ID_FCHK_L2C_RQLL_MASK              0x0003ff00
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_NEMPTY_FCHK_L2C_RQLL_SHIFT                  18
#define BELL_L2C_CFG_DB_RQ_RQLL_L2_LLM_NEMPTY_FCHK_L2C_RQLL_MASK                   0x00040000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_RQBUF_CRDT_FCHK_SHIFT                 19
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_RQBUF_CRDT_FCHK_MASK                  0x00080000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_SLBUF_CRDT_FCHK_SHIFT                 20
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_SLBUF_CRDT_FCHK_MASK                  0x00100000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_WRBUF_CRDT_FCHK_SHIFT                 21
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_WRBUF_CRDT_FCHK_MASK                  0x00200000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_ATMBUF_CRDT_FCHK_SHIFT                22
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_HAS_ATMBUF_CRDT_FCHK_MASK                 0x00400000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_DB_DATA_RDY_FCHK_SHIFT                    23
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_DB_DATA_RDY_FCHK_MASK                     0x00800000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_UNPEND_FCHK_SHIFT                         24
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_UNPEND_FCHK_MASK                          0x01000000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_WDBUF_DATA_RDY_FCHK_SHIFT                 25
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_WDBUF_DATA_RDY_FCHK_MASK                  0x02000000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_POP_TYPE_FCHK_SHIFT                       26
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_POP_TYPE_FCHK_MASK                        0x1c000000
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_TAG_OUT_2BUF_NEMPTY_FCHK_SHIFT            29
#define BELL_L2C_CFG_DB_RQ_RQLL_L2C_RQLL_TAG_OUT_2BUF_NEMPTY_FCHK_MASK             0x20000000
#define BELL_L2C_CFG_DB_RQ_PIPE                        0x4060
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_WDBUF_RD_VLD_SHIFT                              0
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_WDBUF_RD_VLD_MASK                               0x00000001
#define BELL_L2C_CFG_DB_RQ_PIPE_WDBUF_RQ_RD_RDY_SHIFT                              1
#define BELL_L2C_CFG_DB_RQ_PIPE_WDBUF_RQ_RD_RDY_MASK                               0x00000002
#define BELL_L2C_CFG_DB_RQ_PIPE_P1_IN_VLD_SHIFT                                    2
#define BELL_L2C_CFG_DB_RQ_PIPE_P1_IN_VLD_MASK                                     0x00000004
#define BELL_L2C_CFG_DB_RQ_PIPE_P1_IN_RDY_SHIFT                                    3
#define BELL_L2C_CFG_DB_RQ_PIPE_P1_IN_RDY_MASK                                     0x00000008
#define BELL_L2C_CFG_DB_RQ_PIPE_P2_IN_VLD_SHIFT                                    4
#define BELL_L2C_CFG_DB_RQ_PIPE_P2_IN_VLD_MASK                                     0x00000010
#define BELL_L2C_CFG_DB_RQ_PIPE_P2_IN_RDY_SHIFT                                    5
#define BELL_L2C_CFG_DB_RQ_PIPE_P2_IN_RDY_MASK                                     0x00000020
#define BELL_L2C_CFG_DB_RQ_PIPE_P3_IN_VLD_SHIFT                                    6
#define BELL_L2C_CFG_DB_RQ_PIPE_P3_IN_VLD_MASK                                     0x00000040
#define BELL_L2C_CFG_DB_RQ_PIPE_P3_IN_RDY_SHIFT                                    7
#define BELL_L2C_CFG_DB_RQ_PIPE_P3_IN_RDY_MASK                                     0x00000080
#define BELL_L2C_CFG_DB_RQ_PIPE_RQBUF_OUT_VLD_SHIFT                                8
#define BELL_L2C_CFG_DB_RQ_PIPE_RQBUF_OUT_VLD_MASK                                 0x00000100
#define BELL_L2C_CFG_DB_RQ_PIPE_RQBUF_OUT_RDY_SHIFT                                9
#define BELL_L2C_CFG_DB_RQ_PIPE_RQBUF_OUT_RDY_MASK                                 0x00000200
#define BELL_L2C_CFG_DB_RQ_PIPE_WRBUF_OUT_VLD0_SHIFT                               10
#define BELL_L2C_CFG_DB_RQ_PIPE_WRBUF_OUT_VLD0_MASK                                0x00000400
#define BELL_L2C_CFG_DB_RQ_PIPE_WRBUF_OUT_RDY0_SHIFT                               11
#define BELL_L2C_CFG_DB_RQ_PIPE_WRBUF_OUT_RDY0_MASK                                0x00000800
#define BELL_L2C_CFG_DB_RQ_PIPE_PIPE_ATMBUF_CHK_VLD_SHIFT                          12
#define BELL_L2C_CFG_DB_RQ_PIPE_PIPE_ATMBUF_CHK_VLD_MASK                           0x00001000
#define BELL_L2C_CFG_DB_RQ_PIPE_ATMBUF_PIPE_CHK_RDY_SHIFT                          13
#define BELL_L2C_CFG_DB_RQ_PIPE_ATMBUF_PIPE_CHK_RDY_MASK                           0x00002000
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_DA_ATMDATA_VLD_SHIFT                            14
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_DA_ATMDATA_VLD_MASK                             0x00004000
#define BELL_L2C_CFG_DB_RQ_PIPE_DA_RQ_ATMDATA_RDY_SHIFT                            15
#define BELL_L2C_CFG_DB_RQ_PIPE_DA_RQ_ATMDATA_RDY_MASK                             0x00008000
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_DA_REQ_VLD_SHIFT                                16
#define BELL_L2C_CFG_DB_RQ_PIPE_RQ_DA_REQ_VLD_MASK                                 0x00010000
#define BELL_L2C_CFG_DB_RQ_PIPE_DA_RQ_REQ_RDY_SHIFT                                17
#define BELL_L2C_CFG_DB_RQ_PIPE_DA_RQ_REQ_RDY_MASK                                 0x00020000
#define BELL_L2C_CFG_DB_RQ_SLBUF                       0x4064
#define BELL_L2C_CFG_DB_RQ_SLBUF_PIPE_SLBUF_REQ_VLD_SHIFT                          0
#define BELL_L2C_CFG_DB_RQ_SLBUF_PIPE_SLBUF_REQ_VLD_MASK                           0x00000001
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_PIPE_REQ_RDY_SHIFT                          1
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_PIPE_REQ_RDY_MASK                           0x00000002
#define BELL_L2C_CFG_DB_RQ_SLBUF_RQ_PQ_REQ_VLD0_SHIFT                              2
#define BELL_L2C_CFG_DB_RQ_SLBUF_RQ_PQ_REQ_VLD0_MASK                               0x00000004
#define BELL_L2C_CFG_DB_RQ_SLBUF_PQ_RQ_REQ_RDY0_SHIFT                              3
#define BELL_L2C_CFG_DB_RQ_SLBUF_PQ_RQ_REQ_RDY0_MASK                               0x00000008
#define BELL_L2C_CFG_DB_RQ_SLBUF_RQ_CUPS_RSP_VLD_SHIFT                             4
#define BELL_L2C_CFG_DB_RQ_SLBUF_RQ_CUPS_RSP_VLD_MASK                              0x00000010
#define BELL_L2C_CFG_DB_RQ_SLBUF_CUPS_RQ_RSP_RDY_SHIFT                             5
#define BELL_L2C_CFG_DB_RQ_SLBUF_CUPS_RQ_RSP_RDY_MASK                              0x00000020
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_ENTRY0_STATE_SHIFT                          8
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_ENTRY0_STATE_MASK                           0x00000700
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_ENTRY1_STATE_SHIFT                          11
#define BELL_L2C_CFG_DB_RQ_SLBUF_SLBUF_ENTRY1_STATE_MASK                           0x00003800
#define BELL_L2C_CFG_DB_PQ_BUSY                        0x4068
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_DBFIFO_BUSY_SHIFT                               0
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_DBFIFO_BUSY_MASK                                0x00000001
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_PQLL_BUSY_SHIFT                                 1
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_PQLL_BUSY_MASK                                  0x00000002
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_PIPE_BUSY_SHIFT                                 2
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_PIPE_BUSY_MASK                                  0x00000004
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_IDM_BUSY_SHIFT                                  3
#define BELL_L2C_CFG_DB_PQ_BUSY_PQ_IDM_BUSY_MASK                                   0x00000008
#define BELL_L2C_CFG_DB_PQ_DBFIFO                      0x406c
#define BELL_L2C_CFG_DB_PQ_DBFIFO_TAG_PQ_REQ_VLD1_SHIFT                            0
#define BELL_L2C_CFG_DB_PQ_DBFIFO_TAG_PQ_REQ_VLD1_MASK                             0x00000001
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQ_TAG_REQ_RDY1_SHIFT                            1
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQ_TAG_REQ_RDY1_MASK                             0x00000002
#define BELL_L2C_CFG_DB_PQ_DBFIFO_RQ_PQ_REQ_VLD1_SHIFT                             2
#define BELL_L2C_CFG_DB_PQ_DBFIFO_RQ_PQ_REQ_VLD1_MASK                              0x00000004
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQ_RQ_REQ_RDY1_SHIFT                             3
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQ_RQ_REQ_RDY1_MASK                              0x00000008
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_OUT_VLD_SHIFT                             4
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_OUT_VLD_MASK                              0x00000010
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_OUT_RDY_SHIFT                             5
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_OUT_RDY_MASK                              0x00000020
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_PQLL_REQ_VLD_SHIFT                        6
#define BELL_L2C_CFG_DB_PQ_DBFIFO_DBFIFO_PQLL_REQ_VLD_MASK                         0x00000040
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQLL_DBFIFO_REQ_RDY_SHIFT                        7
#define BELL_L2C_CFG_DB_PQ_DBFIFO_PQLL_DBFIFO_REQ_RDY_MASK                         0x00000080
#define BELL_L2C_CFG_DB_PQ_PQLL0                       0x4070
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_MULTI_ATTACHED_NODE_ERROR_L2C_PQLL_SHIFT   0
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_MULTI_ATTACHED_NODE_ERROR_L2C_PQLL_MASK    0x00000001
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_NEW_ATTACHED_SAME_ERROR_L2C_PQLL_SHIFT     1
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_NEW_ATTACHED_SAME_ERROR_L2C_PQLL_MASK      0x00000002
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_GP_ACK_NOT_ONEHOT_ERROR_L2C_PQLL_SHIFT     2
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_GP_ACK_NOT_ONEHOT_ERROR_L2C_PQLL_MASK      0x00000004
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_NEMPTY_FCHK_L2C_PQLL_SHIFT                 3
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_NEMPTY_FCHK_L2C_PQLL_MASK                  0x00000008
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_POP_LINK_ID_FCHK_L2C_PQLL_SHIFT            4
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_POP_LINK_ID_FCHK_L2C_PQLL_MASK             0x00000030
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_POP_REQ_FCHK_L2C_PQLL_SHIFT                6
#define BELL_L2C_CFG_DB_PQ_PQLL0_L2_LLM_POP_REQ_FCHK_L2C_PQLL_MASK                 0x00000040
#define BELL_L2C_CFG_DB_PQ_PQLL1                       0x4074
#define BELL_L2C_CFG_DB_PQ_PQLL1_P0_HEAD_REQ_VLD_SHIFT                             0
#define BELL_L2C_CFG_DB_PQ_PQLL1_P0_HEAD_REQ_VLD_MASK                              0x0000000f
#define BELL_L2C_CFG_DB_PQ_PQLL1_P0_HEAD_ACK_VEC_SHIFT                             4
#define BELL_L2C_CFG_DB_PQ_PQLL1_P0_HEAD_ACK_VEC_MASK                              0x000000f0
#define BELL_L2C_CFG_DB_PQ_PQLL1_P1_REQ_IN_VLD_SHIFT                               8
#define BELL_L2C_CFG_DB_PQ_PQLL1_P1_REQ_IN_VLD_MASK                                0x00000100
#define BELL_L2C_CFG_DB_PQ_PQLL1_P1_REQ_IN_RDY_SHIFT                               9
#define BELL_L2C_CFG_DB_PQ_PQLL1_P1_REQ_IN_RDY_MASK                                0x00000200
#define BELL_L2C_CFG_DB_PQ_PQLL1_P2_REQ_IN_VLD_SHIFT                               10
#define BELL_L2C_CFG_DB_PQ_PQLL1_P2_REQ_IN_VLD_MASK                                0x00000400
#define BELL_L2C_CFG_DB_PQ_PQLL1_P2_REQ_IN_RDY_SHIFT                               11
#define BELL_L2C_CFG_DB_PQ_PQLL1_P2_REQ_IN_RDY_MASK                                0x00000800
#define BELL_L2C_CFG_DB_PQ_PQLL1_P3_REQ_IN_VLD_SHIFT                               12
#define BELL_L2C_CFG_DB_PQ_PQLL1_P3_REQ_IN_VLD_MASK                                0x0000f000
#define BELL_L2C_CFG_DB_PQ_PQLL1_P3_REQ_IN_RDY_SHIFT                               16
#define BELL_L2C_CFG_DB_PQ_PQLL1_P3_REQ_IN_RDY_MASK                                0x000f0000
#define BELL_L2C_CFG_DB_PQ_PQLL1_PQLL_PIPE_REQ_VLD_SHIFT                           20
#define BELL_L2C_CFG_DB_PQ_PQLL1_PQLL_PIPE_REQ_VLD_MASK                            0x00100000
#define BELL_L2C_CFG_DB_PQ_PQLL1_PIPE_PQLL_REQ_RDY_SHIFT                           21
#define BELL_L2C_CFG_DB_PQ_PQLL1_PIPE_PQLL_REQ_RDY_MASK                            0x00200000
#define BELL_L2C_CFG_DB_PQ_PQLL2                       0x4078
#define BELL_L2C_CFG_DB_PQ_PQLL2_HAS_CREDIT_VEC_SHIFT                              0
#define BELL_L2C_CFG_DB_PQ_PQLL2_HAS_CREDIT_VEC_MASK                               0x0000000f
#define BELL_L2C_CFG_DB_PQ_PQLL2_P3_REQ_CANGO_SHIFT                                4
#define BELL_L2C_CFG_DB_PQ_PQLL2_P3_REQ_CANGO_MASK                                 0x000000f0
#define BELL_L2C_CFG_DB_PQ_PQLL2_ABUF_OUT_CHK_PASS_SHIFT                           8
#define BELL_L2C_CFG_DB_PQ_PQLL2_ABUF_OUT_CHK_PASS_MASK                            0x00000f00
#define BELL_L2C_CFG_DB_PQ_PQLL2_ABUF_FULL_SHIFT                                   12
#define BELL_L2C_CFG_DB_PQ_PQLL2_ABUF_FULL_MASK                                    0x00001000
#define BELL_L2C_CFG_DB_PQ_PIPE                        0x407c
#define BELL_L2C_CFG_DB_PQ_PIPE_PQ_DA_RD_VLD_SHIFT                                 0
#define BELL_L2C_CFG_DB_PQ_PIPE_PQ_DA_RD_VLD_MASK                                  0x00000001
#define BELL_L2C_CFG_DB_PQ_PIPE_DA_PQ_RD_RDY_SHIFT                                 1
#define BELL_L2C_CFG_DB_PQ_PIPE_DA_PQ_RD_RDY_MASK                                  0x00000002
#define BELL_L2C_CFG_DB_PQ_PIPE_PQ_WDBUF_RD_VLD_SHIFT                              2
#define BELL_L2C_CFG_DB_PQ_PIPE_PQ_WDBUF_RD_VLD_MASK                               0x00000004
#define BELL_L2C_CFG_DB_PQ_PIPE_WDBUF_PQ_RD_RDY_SHIFT                              3
#define BELL_L2C_CFG_DB_PQ_PIPE_WDBUF_PQ_RD_RDY_MASK                               0x00000008
#define BELL_L2C_CFG_DB_PQ_PIPE_PQBUF_OUT_VLD_SHIFT                                4
#define BELL_L2C_CFG_DB_PQ_PIPE_PQBUF_OUT_VLD_MASK                                 0x00000010
#define BELL_L2C_CFG_DB_PQ_PIPE_PQBUF_OUT_RDY_SHIFT                                5
#define BELL_L2C_CFG_DB_PQ_PIPE_PQBUF_OUT_RDY_MASK                                 0x00000020
#define BELL_L2C_CFG_DB_PQ_PIPE_WRBUF_OUT_VLD1_SHIFT                               6
#define BELL_L2C_CFG_DB_PQ_PIPE_WRBUF_OUT_VLD1_MASK                                0x00000040
#define BELL_L2C_CFG_DB_PQ_PIPE_WRBUF_OUT_RDY1_SHIFT                               7
#define BELL_L2C_CFG_DB_PQ_PIPE_WRBUF_OUT_RDY1_MASK                                0x00000080
#define BELL_L2C_CFG_DB_PQ_PIPE_WBBUF_OUT_VLD_SHIFT                                8
#define BELL_L2C_CFG_DB_PQ_PIPE_WBBUF_OUT_VLD_MASK                                 0x00000100
#define BELL_L2C_CFG_DB_PQ_PIPE_WBBUF_OUT_RDY_SHIFT                                9
#define BELL_L2C_CFG_DB_PQ_PIPE_WBBUF_OUT_RDY_MASK                                 0x00000200
#define BELL_L2C_CFG_DB_PQ_PIPE_PIPE_IDM_REQ_VLD_SHIFT                             10
#define BELL_L2C_CFG_DB_PQ_PIPE_PIPE_IDM_REQ_VLD_MASK                              0x00000400
#define BELL_L2C_CFG_DB_PQ_PIPE_IDM_PIPE_REQ_RDY_SHIFT                             11
#define BELL_L2C_CFG_DB_PQ_PIPE_IDM_PIPE_REQ_RDY_MASK                              0x00000800
#define BELL_L2C_CFG_DB_PQ_IDM                         0x4080
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_CUPM_REQ_VLD_SHIFT                               0
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_CUPM_REQ_VLD_MASK                                0x00000003
#define BELL_L2C_CFG_DB_PQ_IDM_CUPM_PQ_REQ_RDY_SHIFT                               2
#define BELL_L2C_CFG_DB_PQ_IDM_CUPM_PQ_REQ_RDY_MASK                                0x0000000c
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_DA_RDATA_VLD_SHIFT                               4
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_DA_RDATA_VLD_MASK                                0x00000010
#define BELL_L2C_CFG_DB_PQ_IDM_DA_PQ_RDATA_RDY_SHIFT                               5
#define BELL_L2C_CFG_DB_PQ_IDM_DA_PQ_RDATA_RDY_MASK                                0x00000020
#define BELL_L2C_CFG_DB_PQ_IDM_TXNID_EMPTY_SHIFT                                   6
#define BELL_L2C_CFG_DB_PQ_IDM_TXNID_EMPTY_MASK                                    0x00000040
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_TXNID_RLS_DONE_SHIFT                             7
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_TXNID_RLS_DONE_MASK                              0x00000080
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_REQ_OSD_DONE_SHIFT                               8
#define BELL_L2C_CFG_DB_PQ_IDM_PQ_REQ_OSD_DONE_MASK                                0x00000100
#define BELL_L2C_CFG_DB_DA_PIPE                        0x4084
#define BELL_L2C_CFG_DB_DA_PIPE_DA_RT_CUPS_DBUF_EMPTY_SHIFT                        0
#define BELL_L2C_CFG_DB_DA_PIPE_DA_RT_CUPS_DBUF_EMPTY_MASK                         0x00000001
#define BELL_L2C_CFG_DB_DA_PIPE_BYPS_RT_DBUF_EMPTY_SHIFT                           1
#define BELL_L2C_CFG_DB_DA_PIPE_BYPS_RT_DBUF_EMPTY_MASK                            0x00000002
#define BELL_L2C_CFG_DB_DA_PIPE_DA_RT_CUPS_DBUF_FULL_SHIFT                         2
#define BELL_L2C_CFG_DB_DA_PIPE_DA_RT_CUPS_DBUF_FULL_MASK                          0x00000004
#define BELL_L2C_CFG_DB_DA_PIPE_BYPS_RT_DBUF_FULL_SHIFT                            3
#define BELL_L2C_CFG_DB_DA_PIPE_BYPS_RT_DBUF_FULL_MASK                             0x00000008
#define BELL_L2C_CFG_DB_DA_PIPE_DA_DMEM_CBUF_CNT_AR_1_SHIFT                        4
#define BELL_L2C_CFG_DB_DA_PIPE_DA_DMEM_CBUF_CNT_AR_1_MASK                         0x00000070
#define BELL_L2C_CFG_DB_DA_PIPE_DA_DMEM_CBUF_CNT_AR_0_SHIFT                        7
#define BELL_L2C_CFG_DB_DA_PIPE_DA_DMEM_CBUF_CNT_AR_0_MASK                         0x00000380
#define BELL_L2C_CFG_DB_DA_PIPE_DA_PQ_VLD_DLY_SHIFT                                10
#define BELL_L2C_CFG_DB_DA_PIPE_DA_PQ_VLD_DLY_MASK                                 0x00001c00
#define BELL_L2C_CFG_DB_DA_PIPE_DEBUG_DA_RT_VLD_DLY_MERGE_SHIFT                    13
#define BELL_L2C_CFG_DB_DA_PIPE_DEBUG_DA_RT_VLD_DLY_MERGE_MASK                     0x0000e000
#define BELL_L2C_CFG_DB_DA_ATM                         0x4088
#define BELL_L2C_CFG_DB_DA_ATM_ATM_REQ_VLD_SHIFT                                   0
#define BELL_L2C_CFG_DB_DA_ATM_ATM_REQ_VLD_MASK                                    0x00000001
#define BELL_L2C_CFG_DB_DA_ATM_CUR_STATE_SHIFT                                     1
#define BELL_L2C_CFG_DB_DA_ATM_CUR_STATE_MASK                                      0x00000002
#define BELL_L2C_CFG_DB_DA_ATM_P1_ATM_REQ_VLD_SHIFT                                2
#define BELL_L2C_CFG_DB_DA_ATM_P1_ATM_REQ_VLD_MASK                                 0x00000004
#define BELL_L2C_CFG_DB_DA_ATM_P2_VALID_SHIFT                                      3
#define BELL_L2C_CFG_DB_DA_ATM_P2_VALID_MASK                                       0x00000008
#define BELL_L2C_CFG_DB_DA_ATM_ATM_RDATA_RDY_SHIFT                                 4
#define BELL_L2C_CFG_DB_DA_ATM_ATM_RDATA_RDY_MASK                                  0x00000010
#define BELL_L2C_CFG_DB_DA_ATM_ATM_OPDATA_RDY_SHIFT                                5
#define BELL_L2C_CFG_DB_DA_ATM_ATM_OPDATA_RDY_MASK                                 0x00000020
#define BELL_L2C_CFG_DB_CUPM_GP0                       0x408c
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RDAT_CHN_EMPTY_SHIFT                         0
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RDAT_CHN_EMPTY_MASK                          0x00000001
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RSP_CHN_EMPTY_SHIFT                          1
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RSP_CHN_EMPTY_MASK                           0x00000002
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_EMPTY_SHIFT                         2
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_EMPTY_MASK                          0x00000004
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_REQ_CHN_EMPTY_SHIFT                          3
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_REQ_CHN_EMPTY_MASK                           0x00000008
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_BUF_EMPTY_FLAG_SHIFT                    4
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_BUF_EMPTY_FLAG_MASK                     0x00000010
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RDAT_CHN_FULL_SHIFT                          5
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RDAT_CHN_FULL_MASK                           0x00000020
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RSP_CHN_FULL_SHIFT                           6
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RSP_CHN_FULL_MASK                            0x00000040
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_FULL_SHIFT                          7
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_FULL_MASK                           0x00000080
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_REQ_CHN_FULL_SHIFT                           8
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_REQ_CHN_FULL_MASK                            0x00000100
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_DBF_RDY_PRE_SHIFT                   9
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WDAT_CHN_DBF_RDY_PRE_MASK                    0x00000200
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RBUF_RELEASE_EN_D0_SHIFT                     10
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_RBUF_RELEASE_EN_D0_MASK                      0x00000400
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_SHIFT                          11
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_MASK                           0x00000800
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_D0_SHIFT                       12
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_D0_MASK                        0x00001000
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_D1_SHIFT                       13
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_WBUF_LOOP_REN_D1_MASK                        0x00002000
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_VLD_SHIFT                       14
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_VLD_MASK                        0x0000c000
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_RWTYPE_SHIFT                    16
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_RWTYPE_MASK                     0x00030000
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_BSTART_SHIFT                    18
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_BSTART_MASK                     0x000c0000
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_BEND_SHIFT                      20
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_BEND_MASK                       0x00300000
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_UPSTREAM_RDY_SHIFT                           22
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_UPSTREAM_RDY_MASK                            0x00c00000
#define BELL_L2C_CFG_DB_CUPM_GP0_BLOCK_N_FLAG_SHIFT                                24
#define BELL_L2C_CFG_DB_CUPM_GP0_BLOCK_N_FLAG_MASK                                 0x01000000
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_ISO_FLAG_SHIFT                               25
#define BELL_L2C_CFG_DB_CUPM_GP0_CMST_ISO_FLAG_MASK                                0x02000000
#define BELL_L2C_CFG_DB_CUPM_GP0_RETRY_SRCID_BLOCK_FLAG_SHIFT                      26
#define BELL_L2C_CFG_DB_CUPM_GP0_RETRY_SRCID_BLOCK_FLAG_MASK                       0x0c000000
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_DAT_FLAG_SHIFT                  28
#define BELL_L2C_CFG_DB_CUPM_GP0_UPSTREAM_CMST_REQ_DAT_FLAG_MASK                   0x30000000
#define BELL_L2C_CFG_DB_CUPM_GP0_DEBUG_TC_ERROR_FLAG_SHIFT                         30
#define BELL_L2C_CFG_DB_CUPM_GP0_DEBUG_TC_ERROR_FLAG_MASK                          0x40000000
#define BELL_L2C_CFG_DB_CUPM_GP1                       0x4090
#define BELL_L2C_CFG_DB_CUPM_GP2                       0x4094
#define BELL_L2C_CFG_DB_CUPM_GP2_CMST_RBUF_VLD_39_32_SHIFT                         0
#define BELL_L2C_CFG_DB_CUPM_GP2_CMST_RBUF_VLD_39_32_MASK                          0x000000ff
#define BELL_L2C_CFG_DB_CUPM_GP2_CMST_WBUF_VLD_23_0_SHIFT                          8
#define BELL_L2C_CFG_DB_CUPM_GP2_CMST_WBUF_VLD_23_0_MASK                           0xffffff00
#define BELL_L2C_CFG_DB_CUPM_GP3                       0x4098
#define BELL_L2C_CFG_DB_CUPM_GP4                       0x409c
#define BELL_L2C_CFG_DB_CUPM_GP4_CMST_WBUF_VLD_79_56_SHIFT                         0
#define BELL_L2C_CFG_DB_CUPM_GP4_CMST_WBUF_VLD_79_56_MASK                          0x00ffffff
#define BELL_L2C_CFG_DB_CUPM_GP4_CMST_RSP_RECEIVE_FLAG_7_0_SHIFT                   24
#define BELL_L2C_CFG_DB_CUPM_GP4_CMST_RSP_RECEIVE_FLAG_7_0_MASK                    0xff000000
#define BELL_L2C_CFG_DB_CUPM_GP5                       0x40a0
#define BELL_L2C_CFG_DB_CUPM_GP6                       0x40a4
#define BELL_L2C_CFG_DB_CUPM_GP7                       0x40a8
#define BELL_L2C_CFG_DB_CUPM_GP7_CMST_RSP_WRITE_COMP_FLAG_39_32_SHIFT              0
#define BELL_L2C_CFG_DB_CUPM_GP7_CMST_RSP_WRITE_COMP_FLAG_39_32_MASK               0x000000ff
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_CMO_NEQ_RSP_ERROR_SHIFT                     8
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_CMO_NEQ_RSP_ERROR_MASK                      0x00000100
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_WRITE_DAT_NEQ_WDAT_ERROR_SHIFT              9
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_WRITE_DAT_NEQ_WDAT_ERROR_MASK               0x00000200
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_READ_DAT_NEQ_RDAT_ERROR_SHIFT               10
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_READ_DAT_NEQ_RDAT_ERROR_MASK                0x00000400
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_PACKEGE_READ_NEQ_RSP_ERROR_SHIFT            11
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_PACKEGE_READ_NEQ_RSP_ERROR_MASK             0x00000800
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_PACKEGE_TOTAL_ERROR_SHIFT                   12
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_PACKEGE_TOTAL_ERROR_MASK                    0x00001000
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_RETRY_CMP_FLAG_0_SHIFT                      13
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_RETRY_CMP_FLAG_0_MASK                       0x00002000
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_RETRY_CMP_FLAG_1_SHIFT                      14
#define BELL_L2C_CFG_DB_CUPM_GP7_DEBUG_RETRY_CMP_FLAG_1_MASK                       0x00004000
#define BELL_L2C_CFG_TAIL                              0x40ac

#define CMO0_CFG_BASE_0  0x100
#define CMO0_CFG_BASE_1  0x104

#define BELL_L2C_CFG_CMO0_CFG(base)              base + 0x00
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_OPC_SHIFT 0
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_OPC_MASK  0x00000003
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_TYPE_SHIFT 2
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_TYPE_MASK  0x00000004
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_PID_SHIFT 3
#define BELL_L2C_CFG_CMO0_CFG_CMO_CFG_PID_MASK  0x00000038
#define BELL_L2C_CFG_CMO0_CFG_CMO_TAG_ID_SHIFT  6
#define BELL_L2C_CFG_CMO0_CFG_CMO_TAG_ID_MASK   0x00007fc0

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_l2c_cfg_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int interleave_unit      :  2;
        unsigned int dispatch_hash_enable :  1;
        unsigned int rw_osd_num           :  7;
        unsigned int memattr              :  4;
        unsigned int l2c_cg_disable       :  1;
        unsigned int transclass_0_cfg     :  4;
        unsigned int transclass_1_cfg     :  4;
        unsigned int retry_en             :  1;
        unsigned int reserved_0           :  8;
    } reg;
} bell_l2c_cfg_global_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_0   : 10;
        unsigned int partid_1   : 10;
        unsigned int partid_2   : 10;
        unsigned int reserved_0 :  2;
    } reg;
} bell_l2c_cfg_partgp0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_3   : 10;
        unsigned int partid_4   : 10;
        unsigned int partid_5   : 10;
        unsigned int reserved_0 :  2;
    } reg;
} bell_l2c_cfg_partgp1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_6   : 10;
        unsigned int partid_7   : 10;
        unsigned int partid_8   : 10;
        unsigned int reserved_0 :  2;
    } reg;
} bell_l2c_cfg_partgp2_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_9   : 10;
        unsigned int partid_10  : 10;
        unsigned int partid_11  : 10;
        unsigned int reserved_0 :  2;
    } reg;
} bell_l2c_cfg_partgp3_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_12  : 10;
        unsigned int partid_13  : 10;
        unsigned int partid_14  : 10;
        unsigned int reserved_0 :  2;
    } reg;
} bell_l2c_cfg_partgp4_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_15  : 10;
        unsigned int reserved_0 : 22;
    } reg;
} bell_l2c_cfg_partgp5_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_d_cfc_en_cfg0        :  1;
        unsigned int urg_level_enable_cfg0   :  1;
        unsigned int cbusy_level_enable_cfg0 :  1;
        unsigned int bw_scale_d_cfg0         :  3;
        unsigned int bw_sat_d_cfg0           : 16;
        unsigned int reserved_0              : 10;
    } reg;
} bell_l2c_cfg_bw_ctr_d_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_d_cfc_en_cfg1        :  1;
        unsigned int urg_level_enable_cfg1   :  1;
        unsigned int cbusy_level_enable_cfg1 :  1;
        unsigned int bw_scale_d_cfg1         :  3;
        unsigned int bw_sat_d_cfg1           : 16;
        unsigned int reserved_0              : 10;
    } reg;
} bell_l2c_cfg_bw_ctr_d_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_s_cfc_en    :  1;
        unsigned int bw_tgt_s_cfg   : 10;
        unsigned int bw_scale_s_cfg :  3;
        unsigned int bw_sat_s_cfg   : 16;
        unsigned int reserved_0     :  2;
    } reg;
} bell_l2c_cfg_bw_ctr_s_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_0_read  :  4;
        unsigned int qos_0_write :  4;
        unsigned int qos_1_read  :  4;
        unsigned int qos_1_write :  4;
        unsigned int qos_2_read  :  4;
        unsigned int qos_2_write :  4;
        unsigned int qos_3_read  :  4;
        unsigned int qos_3_write :  4;
    } reg;
} bell_l2c_cfg_qos_group_0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_4_read  :  4;
        unsigned int qos_4_write :  4;
        unsigned int qos_5_read  :  4;
        unsigned int qos_5_write :  4;
        unsigned int qos_6_read  :  4;
        unsigned int qos_6_write :  4;
        unsigned int qos_7_read  :  4;
        unsigned int qos_7_write :  4;
    } reg;
} bell_l2c_cfg_qos_group_1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_8_read   :  4;
        unsigned int qos_8_write  :  4;
        unsigned int qos_9_read   :  4;
        unsigned int qos_9_write  :  4;
        unsigned int qos_10_read  :  4;
        unsigned int qos_10_write :  4;
        unsigned int qos_11_read  :  4;
        unsigned int qos_11_write :  4;
    } reg;
} bell_l2c_cfg_qos_group_2_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_12_read  :  4;
        unsigned int qos_12_write :  4;
        unsigned int qos_13_read  :  4;
        unsigned int qos_13_write :  4;
        unsigned int qos_14_read  :  4;
        unsigned int qos_14_write :  4;
        unsigned int qos_15_read  :  4;
        unsigned int qos_15_write :  4;
    } reg;
} bell_l2c_cfg_qos_group_3_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_0_cfg0 : 16;
        unsigned int tgt_val_1_cfg0 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_0_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_2_cfg0 : 16;
        unsigned int tgt_val_3_cfg0 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_1_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_4_cfg0 : 16;
        unsigned int tgt_val_5_cfg0 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_2_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_6_cfg0 : 16;
        unsigned int reserved_0     : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_3_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_0_cfg0 :  8;
        unsigned int osd_val_1_cfg0 :  8;
        unsigned int osd_val_2_cfg0 :  8;
        unsigned int osd_val_3_cfg0 :  8;
    } reg;
} bell_l2c_cfg_osd_m_group_0_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_4_cfg0 :  8;
        unsigned int osd_val_5_cfg0 :  8;
        unsigned int osd_val_6_cfg0 :  8;
        unsigned int reserved_0     :  8;
    } reg;
} bell_l2c_cfg_osd_m_group_1_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_0_cfg1 : 16;
        unsigned int tgt_val_1_cfg1 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_0_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_2_cfg1 : 16;
        unsigned int tgt_val_3_cfg1 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_1_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_4_cfg1 : 16;
        unsigned int tgt_val_5_cfg1 : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_2_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_6_cfg1 : 16;
        unsigned int reserved_0     : 16;
    } reg;
} bell_l2c_cfg_bw_n_group_3_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_0_cfg1 :  8;
        unsigned int osd_val_1_cfg1 :  8;
        unsigned int osd_val_2_cfg1 :  8;
        unsigned int osd_val_3_cfg1 :  8;
    } reg;
} bell_l2c_cfg_osd_m_group_0_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_4_cfg1 :  8;
        unsigned int osd_val_5_cfg1 :  8;
        unsigned int osd_val_6_cfg1 :  8;
        unsigned int reserved_0     :  8;
    } reg;
} bell_l2c_cfg_osd_m_group_1_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trans_0_l_threshold : 10;
        unsigned int trans_0_h_threshold : 10;
        unsigned int trans_0_timeout_val : 10;
        unsigned int trans_0_tineout_en  :  1;
        unsigned int reserved_0          :  1;
    } reg;
} bell_l2c_cfg_trans_threshold_0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trans_1_l_threshold : 10;
        unsigned int trans_1_h_threshold : 10;
        unsigned int trans_1_timeout_val : 10;
        unsigned int trans_1_tineout_en  :  1;
        unsigned int reserved_0          :  1;
    } reg;
} bell_l2c_cfg_trans_threshold_1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_core_active_pre :  1;
        unsigned int l2c_cupm_busy       :  1;
        unsigned int l2c_cups_busy       :  1;
        unsigned int l2c_ififo_busy      :  1;
        unsigned int l2c_wdbuf_busy      :  1;
        unsigned int l2c_tag_busy        :  1;
        unsigned int l2c_rq_busy         :  1;
        unsigned int l2c_pq_busy         :  1;
        unsigned int l2c_da_busy         :  1;
        unsigned int reserved_0          : 23;
    } reg;
} bell_l2c_cfg_db_l2c_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_req_rd_nretry_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_req_rd_nretry_tsize_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_req_wr_nretry_1rsp_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_req_wr_nretry_2rsp_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_comp_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_compdbidrsp_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_dbidrsp_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_pcrdgrant_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_readreceipt_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rsp_retryack_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_csa_rdat_compdata_sum_fchk : 32;
    } reg;
} bell_l2c_cfg_db_l2c_slvcnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2c_wdbuf_nempty_fchk                       :  1;
        unsigned int l2c_wdbuf_wdat_overread_error               :  1;
        unsigned int l2c_wdbuf_wdat_overwrite_error              :  1;
        unsigned int l2c_ififo_cmoq_nempty_fchk                  :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid0          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid1          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid2          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid3          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid4          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid5          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid6          :  1;
        unsigned int l2c_ififo_pcnt_overflow_error_pid7          :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid0         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid1         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid2         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid3         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid4         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid5         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid6         :  1;
        unsigned int l2c_ififo_pcnt_underflow_error_pid7         :  1;
        unsigned int l2c_ififo_cmoq_overwrite_error              :  1;
        unsigned int l2_cup_slv_retry_src_num_overflow_error_l2c :  1;
        unsigned int l2_cup_slv_retry_tgtid_conflict_error_l2c   :  1;
        unsigned int reserved_0                                  :  9;
    } reg;
} bell_l2c_cfg_db_ififo_ctr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int s1_pipe_vld                 :  1;
        unsigned int s2_pipe_vld                 :  1;
        unsigned int s3_pipe_en_dly              :  1;
        unsigned int s2_ht_tag_cmo_need_loop     :  1;
        unsigned int s2_ht_tag_cmo_loop_way_done :  1;
        unsigned int pq_tag_req_rdy0             :  1;
        unsigned int rq_tag_req_rdy              :  1;
        unsigned int debug_l2c_line_rep_vld      :  1;
        unsigned int reserved_0                  : 24;
    } reg;
} bell_l2c_cfg_db_tag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_0 : 11;
        unsigned int reserved_0             :  5;
        unsigned int ht_tag_partid_cnt_ar_1 : 11;
        unsigned int reserved_1             :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_2 : 11;
        unsigned int reserved_0             :  5;
        unsigned int ht_tag_partid_cnt_ar_3 : 11;
        unsigned int reserved_1             :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_4 : 11;
        unsigned int reserved_0             :  5;
        unsigned int ht_tag_partid_cnt_ar_5 : 11;
        unsigned int reserved_1             :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_6 : 11;
        unsigned int reserved_0             :  5;
        unsigned int ht_tag_partid_cnt_ar_7 : 11;
        unsigned int reserved_1             :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_8 : 11;
        unsigned int reserved_0             :  5;
        unsigned int ht_tag_partid_cnt_ar_9 : 11;
        unsigned int reserved_1             :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_10 : 11;
        unsigned int reserved_0              :  5;
        unsigned int ht_tag_partid_cnt_ar_11 : 11;
        unsigned int reserved_1              :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_12 : 11;
        unsigned int reserved_0              :  5;
        unsigned int ht_tag_partid_cnt_ar_13 : 11;
        unsigned int reserved_1              :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ht_tag_partid_cnt_ar_14 : 11;
        unsigned int reserved_0              :  5;
        unsigned int ht_tag_partid_cnt_ar_15 : 11;
        unsigned int reserved_1              :  5;
    } reg;
} bell_l2c_cfg_db_tag_cnt_gp7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rq_rqll_busy  :  1;
        unsigned int rq_pipe_busy  :  1;
        unsigned int rq_slbuf_busy :  1;
        unsigned int reserved_0    : 29;
    } reg;
} bell_l2c_cfg_db_rq_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_llm_gp_ack_not_onehot_error_l2c_rqll   :  1;
        unsigned int l2_llm_new_attached_same_error_l2c_rqll   :  1;
        unsigned int l2_llm_multi_attached_node_error_l2c_rqll :  1;
        unsigned int l2c_rqll_rqbuf_crdt_overflow_error        :  1;
        unsigned int l2c_rqll_slbuf_crdt_overflow_error        :  1;
        unsigned int l2c_rqll_wrbuf_crdt_overflow_error        :  1;
        unsigned int l2c_rqll_atmbuf_crdt_overflow_error       :  1;
        unsigned int l2_llm_pop_req_fchk_l2c_rqll              :  1;
        unsigned int l2_llm_pop_link_id_fchk_l2c_rqll          : 10;
        unsigned int l2_llm_nempty_fchk_l2c_rqll               :  1;
        unsigned int l2c_rqll_has_rqbuf_crdt_fchk              :  1;
        unsigned int l2c_rqll_has_slbuf_crdt_fchk              :  1;
        unsigned int l2c_rqll_has_wrbuf_crdt_fchk              :  1;
        unsigned int l2c_rqll_has_atmbuf_crdt_fchk             :  1;
        unsigned int l2c_rqll_db_data_rdy_fchk                 :  1;
        unsigned int l2c_rqll_unpend_fchk                      :  1;
        unsigned int l2c_rqll_wdbuf_data_rdy_fchk              :  1;
        unsigned int l2c_rqll_pop_type_fchk                    :  3;
        unsigned int l2c_rqll_tag_out_2buf_nempty_fchk         :  1;
        unsigned int reserved_0                                :  2;
    } reg;
} bell_l2c_cfg_db_rq_rqll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rq_wdbuf_rd_vld     :  1;
        unsigned int wdbuf_rq_rd_rdy     :  1;
        unsigned int p1_in_vld           :  1;
        unsigned int p1_in_rdy           :  1;
        unsigned int p2_in_vld           :  1;
        unsigned int p2_in_rdy           :  1;
        unsigned int p3_in_vld           :  1;
        unsigned int p3_in_rdy           :  1;
        unsigned int rqbuf_out_vld       :  1;
        unsigned int rqbuf_out_rdy       :  1;
        unsigned int wrbuf_out_vld0      :  1;
        unsigned int wrbuf_out_rdy0      :  1;
        unsigned int pipe_atmbuf_chk_vld :  1;
        unsigned int atmbuf_pipe_chk_rdy :  1;
        unsigned int rq_da_atmdata_vld   :  1;
        unsigned int da_rq_atmdata_rdy   :  1;
        unsigned int rq_da_req_vld       :  1;
        unsigned int da_rq_req_rdy       :  1;
        unsigned int reserved_0          : 14;
    } reg;
} bell_l2c_cfg_db_rq_pipe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pipe_slbuf_req_vld :  1;
        unsigned int slbuf_pipe_req_rdy :  1;
        unsigned int rq_pq_req_vld0     :  1;
        unsigned int pq_rq_req_rdy0     :  1;
        unsigned int rq_cups_rsp_vld    :  1;
        unsigned int cups_rq_rsp_rdy    :  1;
        unsigned int reserved_0         :  2;
        unsigned int slbuf_entry0_state :  3;
        unsigned int slbuf_entry1_state :  3;
        unsigned int reserved_1         : 18;
    } reg;
} bell_l2c_cfg_db_rq_slbuf_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pq_dbfifo_busy :  1;
        unsigned int pq_pqll_busy   :  1;
        unsigned int pq_pipe_busy   :  1;
        unsigned int pq_idm_busy    :  1;
        unsigned int reserved_0     : 28;
    } reg;
} bell_l2c_cfg_db_pq_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tag_pq_req_vld1     :  1;
        unsigned int pq_tag_req_rdy1     :  1;
        unsigned int rq_pq_req_vld1      :  1;
        unsigned int pq_rq_req_rdy1      :  1;
        unsigned int dbfifo_out_vld      :  1;
        unsigned int dbfifo_out_rdy      :  1;
        unsigned int dbfifo_pqll_req_vld :  1;
        unsigned int pqll_dbfifo_req_rdy :  1;
        unsigned int reserved_0          : 24;
    } reg;
} bell_l2c_cfg_db_pq_dbfifo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_llm_multi_attached_node_error_l2c_pqll :  1;
        unsigned int l2_llm_new_attached_same_error_l2c_pqll   :  1;
        unsigned int l2_llm_gp_ack_not_onehot_error_l2c_pqll   :  1;
        unsigned int l2_llm_nempty_fchk_l2c_pqll               :  1;
        unsigned int l2_llm_pop_link_id_fchk_l2c_pqll          :  2;
        unsigned int l2_llm_pop_req_fchk_l2c_pqll              :  1;
        unsigned int reserved_0                                : 25;
    } reg;
} bell_l2c_cfg_db_pq_pqll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_head_req_vld   :  4;
        unsigned int p0_head_ack_vec   :  4;
        unsigned int p1_req_in_vld     :  1;
        unsigned int p1_req_in_rdy     :  1;
        unsigned int p2_req_in_vld     :  1;
        unsigned int p2_req_in_rdy     :  1;
        unsigned int p3_req_in_vld     :  4;
        unsigned int p3_req_in_rdy     :  4;
        unsigned int pqll_pipe_req_vld :  1;
        unsigned int pipe_pqll_req_rdy :  1;
        unsigned int reserved_0        : 10;
    } reg;
} bell_l2c_cfg_db_pq_pqll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int has_credit_vec    :  4;
        unsigned int p3_req_cango      :  4;
        unsigned int abuf_out_chk_pass :  4;
        unsigned int abuf_full         :  1;
        unsigned int reserved_0        : 19;
    } reg;
} bell_l2c_cfg_db_pq_pqll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pq_da_rd_vld     :  1;
        unsigned int da_pq_rd_rdy     :  1;
        unsigned int pq_wdbuf_rd_vld  :  1;
        unsigned int wdbuf_pq_rd_rdy  :  1;
        unsigned int pqbuf_out_vld    :  1;
        unsigned int pqbuf_out_rdy    :  1;
        unsigned int wrbuf_out_vld1   :  1;
        unsigned int wrbuf_out_rdy1   :  1;
        unsigned int wbbuf_out_vld    :  1;
        unsigned int wbbuf_out_rdy    :  1;
        unsigned int pipe_idm_req_vld :  1;
        unsigned int idm_pipe_req_rdy :  1;
        unsigned int reserved_0       : 20;
    } reg;
} bell_l2c_cfg_db_pq_pipe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pq_cupm_req_vld   :  2;
        unsigned int cupm_pq_req_rdy   :  2;
        unsigned int pq_da_rdata_vld   :  1;
        unsigned int da_pq_rdata_rdy   :  1;
        unsigned int txnid_empty       :  1;
        unsigned int pq_txnid_rls_done :  1;
        unsigned int pq_req_osd_done   :  1;
        unsigned int reserved_0        : 23;
    } reg;
} bell_l2c_cfg_db_pq_idm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int da_rt_cups_dbuf_empty     :  1;
        unsigned int byps_rt_dbuf_empty        :  1;
        unsigned int da_rt_cups_dbuf_full      :  1;
        unsigned int byps_rt_dbuf_full         :  1;
        unsigned int da_dmem_cbuf_cnt_ar_1     :  3;
        unsigned int da_dmem_cbuf_cnt_ar_0     :  3;
        unsigned int da_pq_vld_dly             :  3;
        unsigned int debug_da_rt_vld_dly_merge :  3;
        unsigned int reserved_0                : 16;
    } reg;
} bell_l2c_cfg_db_da_pipe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int atm_req_vld    :  1;
        unsigned int cur_state      :  1;
        unsigned int p1_atm_req_vld :  1;
        unsigned int p2_valid       :  1;
        unsigned int atm_rdata_rdy  :  1;
        unsigned int atm_opdata_rdy :  1;
        unsigned int reserved_0     : 26;
    } reg;
} bell_l2c_cfg_db_da_atm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rdat_chn_empty        :  1;
        unsigned int cmst_rsp_chn_empty         :  1;
        unsigned int cmst_wdat_chn_empty        :  1;
        unsigned int cmst_req_chn_empty         :  1;
        unsigned int cmst_wdat_buf_empty_flag   :  1;
        unsigned int cmst_rdat_chn_full         :  1;
        unsigned int cmst_rsp_chn_full          :  1;
        unsigned int cmst_wdat_chn_full         :  1;
        unsigned int cmst_req_chn_full          :  1;
        unsigned int cmst_wdat_chn_dbf_rdy_pre  :  1;
        unsigned int cmst_rbuf_release_en_d0    :  1;
        unsigned int cmst_wbuf_loop_ren         :  1;
        unsigned int cmst_wbuf_loop_ren_d0      :  1;
        unsigned int cmst_wbuf_loop_ren_d1      :  1;
        unsigned int upstream_cmst_req_vld      :  2;
        unsigned int upstream_cmst_req_rwtype   :  2;
        unsigned int upstream_cmst_req_bstart   :  2;
        unsigned int upstream_cmst_req_bend     :  2;
        unsigned int cmst_upstream_rdy          :  2;
        unsigned int block_n_flag               :  1;
        unsigned int cmst_iso_flag              :  1;
        unsigned int retry_srcid_block_flag     :  2;
        unsigned int upstream_cmst_req_dat_flag :  2;
        unsigned int debug_tc_error_flag        :  1;
        unsigned int reserved_0                 :  1;
    } reg;
} bell_l2c_cfg_db_cupm_gp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rbuf_vld_31_0 : 32;
    } reg;
} bell_l2c_cfg_db_cupm_gp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rbuf_vld_39_32 :  8;
        unsigned int cmst_wbuf_vld_23_0  : 24;
    } reg;
} bell_l2c_cfg_db_cupm_gp2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_wbuf_vld_55_24 : 32;
    } reg;
} bell_l2c_cfg_db_cupm_gp3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_wbuf_vld_79_56       : 24;
        unsigned int cmst_rsp_receive_flag_7_0 :  8;
    } reg;
} bell_l2c_cfg_db_cupm_gp4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rsp_receive_flag_39_8 : 32;
    } reg;
} bell_l2c_cfg_db_cupm_gp5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rsp_write_comp_flag_31_0 : 32;
    } reg;
} bell_l2c_cfg_db_cupm_gp6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmst_rsp_write_comp_flag_39_32   :  8;
        unsigned int debug_cmo_neq_rsp_error          :  1;
        unsigned int debug_write_dat_neq_wdat_error   :  1;
        unsigned int debug_read_dat_neq_rdat_error    :  1;
        unsigned int debug_packege_read_neq_rsp_error :  1;
        unsigned int debug_packege_total_error        :  1;
        unsigned int debug_retry_cmp_flag_0           :  1;
        unsigned int debug_retry_cmp_flag_1           :  1;
        unsigned int reserved_0                       : 17;
    } reg;
} bell_l2c_cfg_db_cupm_gp7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_l2c_cfg_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_cfg_opc  :  2;
        unsigned int cmo_cfg_type :  1;
        unsigned int cmo_cfg_pid  :  3;
        unsigned int cmo_tag_id   :  9;
        unsigned int reserved_0   : 17;
    } reg;
} bell_l2c_cfg_cmo0_cfg_t;

#endif
