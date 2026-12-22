/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_l2b_cfg
 *
 */

#ifndef __BELL_L2B_CFG_REGIF_H__
#define __BELL_L2B_CFG_REGIF_H__

#define BELL_L2B_CFG_HEAD                            0x0000
#define BELL_L2B_CFG_GLOBAL_CFG                      0x0004
#define BELL_L2B_CFG_GLOBAL_CFG_INTERLEAVE_UNIT_SHIFT                     0
#define BELL_L2B_CFG_GLOBAL_CFG_INTERLEAVE_UNIT_MASK                      0x00000003
#define BELL_L2B_CFG_GLOBAL_CFG_DISPATCH_HASH_ENABLE_SHIFT                2
#define BELL_L2B_CFG_GLOBAL_CFG_DISPATCH_HASH_ENABLE_MASK                 0x00000004
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_WRITE_OSD_NUM_SHIFT                   3
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_WRITE_OSD_NUM_MASK                    0x000007f8
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_READ_OSD_NUM_SHIFT                    11
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_READ_OSD_NUM_MASK                     0x0007f800
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_CMD_OSD_NUM_SHIFT                     19
#define BELL_L2B_CFG_GLOBAL_CFG_DMA_CMD_OSD_NUM_MASK                      0x00380000
#define BELL_L2B_CFG_GLOBAL_CFG_MEMATTR_SHIFT                             22
#define BELL_L2B_CFG_GLOBAL_CFG_MEMATTR_MASK                              0x03c00000
#define BELL_L2B_CFG_GLOBAL_CFG_L2B_CG_DISABLE_SHIFT                      26
#define BELL_L2B_CFG_GLOBAL_CFG_L2B_CG_DISABLE_MASK                       0x04000000
#define BELL_L2B_CFG_GLOBAL_CFG_RETRY_EN_SHIFT                            27
#define BELL_L2B_CFG_GLOBAL_CFG_RETRY_EN_MASK                             0x08000000
#define BELL_L2B_CFG_GLOBAL_CFG_TRANSCLASS_CFG_SHIFT                      28
#define BELL_L2B_CFG_GLOBAL_CFG_TRANSCLASS_CFG_MASK                       0xf0000000
#define BELL_L2B_CFG_PID_CFG                         0x0008
#define BELL_L2B_CFG_PID_CFG_PBHA_0_SHIFT                                 0
#define BELL_L2B_CFG_PID_CFG_PBHA_0_MASK                                  0x0000000f
#define BELL_L2B_CFG_PID_CFG_PBHA_1_SHIFT                                 4
#define BELL_L2B_CFG_PID_CFG_PBHA_1_MASK                                  0x000000f0
#define BELL_L2B_CFG_PID_CFG_PBHA_2_SHIFT                                 8
#define BELL_L2B_CFG_PID_CFG_PBHA_2_MASK                                  0x00000f00
#define BELL_L2B_CFG_PID_CFG_PBHA_3_SHIFT                                 12
#define BELL_L2B_CFG_PID_CFG_PBHA_3_MASK                                  0x0000f000
#define BELL_L2B_CFG_PID_CFG_PBHA_4_SHIFT                                 16
#define BELL_L2B_CFG_PID_CFG_PBHA_4_MASK                                  0x000f0000
#define BELL_L2B_CFG_PID_CFG_PBHA_5_SHIFT                                 20
#define BELL_L2B_CFG_PID_CFG_PBHA_5_MASK                                  0x00f00000
#define BELL_L2B_CFG_PID_CFG_PBHA_6_SHIFT                                 24
#define BELL_L2B_CFG_PID_CFG_PBHA_6_MASK                                  0x0f000000
#define BELL_L2B_CFG_PID_CFG_PBHA_7_SHIFT                                 28
#define BELL_L2B_CFG_PID_CFG_PBHA_7_MASK                                  0xf0000000
#define BELL_L2B_CFG_BW_CTR_D_CFG                    0x0030
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_D_CFC_EN_SHIFT                       0
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_D_CFC_EN_MASK                        0x00000001
#define BELL_L2B_CFG_BW_CTR_D_CFG_URG_LEVEL_ENABLE_SHIFT                  1
#define BELL_L2B_CFG_BW_CTR_D_CFG_URG_LEVEL_ENABLE_MASK                   0x00000002
#define BELL_L2B_CFG_BW_CTR_D_CFG_CBUSY_LEVEL_ENABLE_SHIFT                2
#define BELL_L2B_CFG_BW_CTR_D_CFG_CBUSY_LEVEL_ENABLE_MASK                 0x00000004
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_SCALE_D_CFG_SHIFT                    3
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_SCALE_D_CFG_MASK                     0x00000038
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_SAT_D_CFG_SHIFT                      6
#define BELL_L2B_CFG_BW_CTR_D_CFG_BW_SAT_D_CFG_MASK                       0x003fffc0
#define BELL_L2B_CFG_BW_CTR_S_CFG                    0x0034
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_S_CFC_EN_SHIFT                       0
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_S_CFC_EN_MASK                        0x00000001
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_TGT_S_CFG_SHIFT                      1
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_TGT_S_CFG_MASK                       0x000007fe
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_SCALE_S_CFG_SHIFT                    11
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_SCALE_S_CFG_MASK                     0x00003800
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_SAT_S_CFG_SHIFT                      14
#define BELL_L2B_CFG_BW_CTR_S_CFG_BW_SAT_S_CFG_MASK                       0x3fffc000
#define BELL_L2B_CFG_QOS_GROUP_0_CFG                 0x0038
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_0_READ_SHIFT                     0
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_0_READ_MASK                      0x0000000f
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_0_WRITE_SHIFT                    4
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_0_WRITE_MASK                     0x000000f0
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_1_READ_SHIFT                     8
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_1_READ_MASK                      0x00000f00
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_1_WRITE_SHIFT                    12
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_1_WRITE_MASK                     0x0000f000
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_2_READ_SHIFT                     16
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_2_READ_MASK                      0x000f0000
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_2_WRITE_SHIFT                    20
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_2_WRITE_MASK                     0x00f00000
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_3_READ_SHIFT                     24
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_3_READ_MASK                      0x0f000000
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_3_WRITE_SHIFT                    28
#define BELL_L2B_CFG_QOS_GROUP_0_CFG_QOS_3_WRITE_MASK                     0xf0000000
#define BELL_L2B_CFG_QOS_GROUP_1_CFG                 0x003c
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_4_READ_SHIFT                     0
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_4_READ_MASK                      0x0000000f
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_4_WRITE_SHIFT                    4
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_4_WRITE_MASK                     0x000000f0
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_5_READ_SHIFT                     8
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_5_READ_MASK                      0x00000f00
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_5_WRITE_SHIFT                    12
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_5_WRITE_MASK                     0x0000f000
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_6_READ_SHIFT                     16
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_6_READ_MASK                      0x000f0000
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_6_WRITE_SHIFT                    20
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_6_WRITE_MASK                     0x00f00000
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_7_READ_SHIFT                     24
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_7_READ_MASK                      0x0f000000
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_7_WRITE_SHIFT                    28
#define BELL_L2B_CFG_QOS_GROUP_1_CFG_QOS_7_WRITE_MASK                     0xf0000000
#define BELL_L2B_CFG_QOS_GROUP_2_CFG                 0x0040
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_8_READ_SHIFT                     0
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_8_READ_MASK                      0x0000000f
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_8_WRITE_SHIFT                    4
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_8_WRITE_MASK                     0x000000f0
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_9_READ_SHIFT                     8
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_9_READ_MASK                      0x00000f00
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_9_WRITE_SHIFT                    12
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_9_WRITE_MASK                     0x0000f000
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_10_READ_SHIFT                    16
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_10_READ_MASK                     0x000f0000
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_10_WRITE_SHIFT                   20
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_10_WRITE_MASK                    0x00f00000
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_11_READ_SHIFT                    24
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_11_READ_MASK                     0x0f000000
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_11_WRITE_SHIFT                   28
#define BELL_L2B_CFG_QOS_GROUP_2_CFG_QOS_11_WRITE_MASK                    0xf0000000
#define BELL_L2B_CFG_QOS_GROUP_3_CFG                 0x0044
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_12_READ_SHIFT                    0
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_12_READ_MASK                     0x0000000f
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_12_WRITE_SHIFT                   4
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_12_WRITE_MASK                    0x000000f0
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_13_READ_SHIFT                    8
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_13_READ_MASK                     0x00000f00
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_13_WRITE_SHIFT                   12
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_13_WRITE_MASK                    0x0000f000
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_14_READ_SHIFT                    16
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_14_READ_MASK                     0x000f0000
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_14_WRITE_SHIFT                   20
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_14_WRITE_MASK                    0x00f00000
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_15_READ_SHIFT                    24
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_15_READ_MASK                     0x0f000000
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_15_WRITE_SHIFT                   28
#define BELL_L2B_CFG_QOS_GROUP_3_CFG_QOS_15_WRITE_MASK                    0xf0000000
#define BELL_L2B_CFG_BW_N_GROUP_0_CFG                0x0048
#define BELL_L2B_CFG_BW_N_GROUP_0_CFG_TGT_VAL_0_SHIFT                     0
#define BELL_L2B_CFG_BW_N_GROUP_0_CFG_TGT_VAL_0_MASK                      0x0000ffff
#define BELL_L2B_CFG_BW_N_GROUP_0_CFG_TGT_VAL_1_SHIFT                     16
#define BELL_L2B_CFG_BW_N_GROUP_0_CFG_TGT_VAL_1_MASK                      0xffff0000
#define BELL_L2B_CFG_BW_N_GROUP_1_CFG                0x004c
#define BELL_L2B_CFG_BW_N_GROUP_1_CFG_TGT_VAL_2_SHIFT                     0
#define BELL_L2B_CFG_BW_N_GROUP_1_CFG_TGT_VAL_2_MASK                      0x0000ffff
#define BELL_L2B_CFG_BW_N_GROUP_1_CFG_TGT_VAL_3_SHIFT                     16
#define BELL_L2B_CFG_BW_N_GROUP_1_CFG_TGT_VAL_3_MASK                      0xffff0000
#define BELL_L2B_CFG_BW_N_GROUP_2_CFG                0x0050
#define BELL_L2B_CFG_BW_N_GROUP_2_CFG_TGT_VAL_4_SHIFT                     0
#define BELL_L2B_CFG_BW_N_GROUP_2_CFG_TGT_VAL_4_MASK                      0x0000ffff
#define BELL_L2B_CFG_BW_N_GROUP_2_CFG_TGT_VAL_5_SHIFT                     16
#define BELL_L2B_CFG_BW_N_GROUP_2_CFG_TGT_VAL_5_MASK                      0xffff0000
#define BELL_L2B_CFG_BW_N_GROUP_3_CFG                0x0054
#define BELL_L2B_CFG_BW_N_GROUP_3_CFG_TGT_VAL_6_SHIFT                     0
#define BELL_L2B_CFG_BW_N_GROUP_3_CFG_TGT_VAL_6_MASK                      0x0000ffff
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG               0x0058
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_0_SHIFT                    0
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_0_MASK                     0x000000ff
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_1_SHIFT                    8
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_1_MASK                     0x0000ff00
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_2_SHIFT                    16
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_2_MASK                     0x00ff0000
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_3_SHIFT                    24
#define BELL_L2B_CFG_OSD_M_GROUP_0_CFG_OSD_VAL_3_MASK                     0xff000000
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG               0x005c
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_4_SHIFT                    0
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_4_MASK                     0x000000ff
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_5_SHIFT                    8
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_5_MASK                     0x0000ff00
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_6_SHIFT                    16
#define BELL_L2B_CFG_OSD_M_GROUP_1_CFG_OSD_VAL_6_MASK                     0x00ff0000
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG             0x0060
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_L_THRESHOLD_SHIFT          0
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_L_THRESHOLD_MASK           0x000003ff
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_H_THRESHOLD_SHIFT          10
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_H_THRESHOLD_MASK           0x000ffc00
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_TIMEOUT_VAL_SHIFT          20
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_TIMEOUT_VAL_MASK           0x3ff00000
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_TINEOUT_EN_SHIFT           30
#define BELL_L2B_CFG_TRANS_THRESHOLD_CFG_TRANS_TINEOUT_EN_MASK            0x40000000
#define BELL_L2B_CFG_DB_L2B_GLB_INFO                 0x1000
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_IDLE_SHIFT                       0
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_IDLE_MASK                        0x00000001
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB0_BUSY_SHIFT                  1
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB0_BUSY_MASK                   0x00000002
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB1_BUSY_SHIFT                  2
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB1_BUSY_MASK                   0x00000004
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB2_BUSY_SHIFT                  3
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB2_BUSY_MASK                   0x00000008
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB3_BUSY_SHIFT                  4
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_SUB3_BUSY_MASK                   0x00000010
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_GLB_DMA_BUSY_SHIFT               5
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_L2B_GLB_DMA_BUSY_MASK                0x00000020
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_PCB_BUSY_SHIFT                       6
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_PCB_BUSY_MASK                        0x00000040
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_PCB_INFO_SHIFT                       7
#define BELL_L2B_CFG_DB_L2B_GLB_INFO_PCB_INFO_MASK                        0x00000080
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY                0x1004
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_RC_BUSY_PORT0_SUB0_SHIFT            0
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_RC_BUSY_PORT0_SUB0_MASK             0x00000001
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PSTRQ_BUSY_PORT0_SUB0_SHIFT         1
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PSTRQ_BUSY_PORT0_SUB0_MASK          0x00000002
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PRERQ_BUSY_PORT0_SUB0_SHIFT         2
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PRERQ_BUSY_PORT0_SUB0_MASK          0x00000004
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_WB_BUSY_PORT0_SUB0_SHIFT            3
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_WB_BUSY_PORT0_SUB0_MASK             0x00000008
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CSA_BUSY_PORT0_SUB0_SHIFT           4
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CSA_BUSY_PORT0_SUB0_MASK            0x00000010
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_RC_BUSY_PORT1_SUB0_SHIFT            5
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_RC_BUSY_PORT1_SUB0_MASK             0x00000020
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PSTRQ_BUSY_PORT1_SUB0_SHIFT         6
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PSTRQ_BUSY_PORT1_SUB0_MASK          0x00000040
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PRERQ_BUSY_PORT1_SUB0_SHIFT         7
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_PRERQ_BUSY_PORT1_SUB0_MASK          0x00000080
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_WB_BUSY_PORT1_SUB0_SHIFT            8
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_WB_BUSY_PORT1_SUB0_MASK             0x00000100
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CSA_BUSY_PORT1_SUB0_SHIFT           9
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CSA_BUSY_PORT1_SUB0_MASK            0x00000200
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_DB_BUSY_SUB0_SHIFT                  10
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_DB_BUSY_SUB0_MASK                   0x00000400
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_VBM_BUSY_SUB0_SHIFT                 11
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_VBM_BUSY_SUB0_MASK                  0x00000800
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CMST_BUSY_SUB0_SHIFT                12
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_CMST_BUSY_SUB0_MASK                 0x00001000
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_VBM_CTR_BUSY_SUB0_SHIFT     13
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_VBM_CTR_BUSY_SUB0_MASK      0x00002000
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_STCTR_BUSY_SUB0_SHIFT       14
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_STCTR_BUSY_SUB0_MASK        0x00004000
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_PWALK_BUSY_SUB0_SHIFT       15
#define BELL_L2B_CFG_DB_L2B_SUB0_BUSY_SUB_DMA_PWALK_BUSY_SUB0_MASK        0x00008000
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY                0x1008
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_RC_BUSY_PORT0_SUB1_SHIFT            0
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_RC_BUSY_PORT0_SUB1_MASK             0x00000001
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PSTRQ_BUSY_PORT0_SUB1_SHIFT         1
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PSTRQ_BUSY_PORT0_SUB1_MASK          0x00000002
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PRERQ_BUSY_PORT0_SUB1_SHIFT         2
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PRERQ_BUSY_PORT0_SUB1_MASK          0x00000004
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_WB_BUSY_PORT0_SUB1_SHIFT            3
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_WB_BUSY_PORT0_SUB1_MASK             0x00000008
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CSA_BUSY_PORT0_SUB1_SHIFT           4
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CSA_BUSY_PORT0_SUB1_MASK            0x00000010
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_RC_BUSY_PORT1_SUB1_SHIFT            5
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_RC_BUSY_PORT1_SUB1_MASK             0x00000020
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PSTRQ_BUSY_PORT1_SUB1_SHIFT         6
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PSTRQ_BUSY_PORT1_SUB1_MASK          0x00000040
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PRERQ_BUSY_PORT1_SUB1_SHIFT         7
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_PRERQ_BUSY_PORT1_SUB1_MASK          0x00000080
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_WB_BUSY_PORT1_SUB1_SHIFT            8
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_WB_BUSY_PORT1_SUB1_MASK             0x00000100
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CSA_BUSY_PORT1_SUB1_SHIFT           9
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CSA_BUSY_PORT1_SUB1_MASK            0x00000200
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_DB_BUSY_SUB1_SHIFT                  10
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_DB_BUSY_SUB1_MASK                   0x00000400
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_VBM_BUSY_SUB1_SHIFT                 11
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_VBM_BUSY_SUB1_MASK                  0x00000800
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CMST_BUSY_SUB1_SHIFT                12
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_CMST_BUSY_SUB1_MASK                 0x00001000
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_VBM_CTR_BUSY_SUB1_SHIFT     13
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_VBM_CTR_BUSY_SUB1_MASK      0x00002000
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_STCTR_BUSY_SUB1_SHIFT       14
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_STCTR_BUSY_SUB1_MASK        0x00004000
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_PWALK_BUSY_SUB1_SHIFT       15
#define BELL_L2B_CFG_DB_L2B_SUB1_BUSY_SUB_DMA_PWALK_BUSY_SUB1_MASK        0x00008000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0                  0x100c
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_CP_L2B_IDBF_EMPTY_SHIFT               0
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_CP_L2B_IDBF_EMPTY_MASK                0x00000001
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_GD_L2B_IDBF_EMPTY_SHIFT               1
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_GD_L2B_IDBF_EMPTY_MASK                0x00000002
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_DBF_EMPTY_SHIFT       2
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_DBF_EMPTY_MASK        0x0000003c
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_CP_RSP_DBF_EMPTY_SHIFT            6
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_CP_RSP_DBF_EMPTY_MASK             0x00000040
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_GD_RSP_DBF_EMPTY_SHIFT            7
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_GD_RSP_DBF_EMPTY_MASK             0x00000080
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_GD_L2B_IDBF_FULL_SHIFT                8
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_GD_L2B_IDBF_FULL_MASK                 0x00000100
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_CP_L2B_IDBF_FULL_SHIFT                9
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_CP_L2B_IDBF_FULL_MASK                 0x00000200
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_DBF_FULL_SHIFT        10
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_DBF_FULL_MASK         0x00003c00
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_CP_RSP_DBF_FULL_SHIFT             14
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_CP_RSP_DBF_FULL_MASK              0x00004000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_GD_RSP_DBF_FULL_SHIFT             15
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_L2B_GD_RSP_DBF_FULL_MASK              0x00008000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_PIPE_VLD_SHIFT                     16
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_PIPE_VLD_MASK                      0x00010000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_RECEIVE_CNT_AR_0_SHIFT 17
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_RECEIVE_CNT_AR_0_MASK  0x001e0000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_RECEIVE_CNT_AR_1_SHIFT 21
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_DISPATCH_RECEIVE_CNT_AR_1_MASK  0x01e00000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_CMD_RLS_MSK_0_SHIFT            25
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_DMA_CMD_RLS_MSK_0_MASK             0x02000000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_CMO_DISPATCH_RECEIVE_MSK_SHIFT     26
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_S0_CMO_DISPATCH_RECEIVE_MSK_MASK      0x3c000000
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_PRE_PIPE_VLD_SHIFT                    30
#define BELL_L2B_CFG_DB_L2B_GLB_GP0_PRE_PIPE_VLD_MASK                     0x40000000
#define BELL_L2B_CFG_DB_L2B_GLB_GP1                  0x1010
#define BELL_L2B_CFG_DB_L2B_GLB_GP1_DEBUG_INI_DMA_REC_CNT_SHIFT           0
#define BELL_L2B_CFG_DB_L2B_GLB_GP1_DEBUG_INI_DMA_REC_CNT_MASK            0x0000ffff
#define BELL_L2B_CFG_DB_L2B_GLB_GP1_DEBUG_INI_DMA_RSP_CNT_SHIFT           16
#define BELL_L2B_CFG_DB_L2B_GLB_GP1_DEBUG_INI_DMA_RSP_CNT_MASK            0xffff0000
#define BELL_L2B_CFG_TAIL                            0x1100

#define GID_SPACE_CFG_BASE_0  0x10
#define GID_SPACE_CFG_BASE_1  0x14
#define GID_SPACE_CFG_BASE_2  0x18
#define GID_SPACE_CFG_BASE_3  0x1c
#define GID_SPACE_CFG_BASE_4  0x20
#define GID_SPACE_CFG_BASE_5  0x24
#define GID_SPACE_CFG_BASE_6  0x28
#define GID_SPACE_CFG_BASE_7  0x2c

#define BELL_L2B_CFG_GID_SPACE_CFG_4(base)              base + 0x00
#define BELL_L2B_CFG_GID_SPACE_CFG_4_GID_SPACE_CFG_BASE_4_SHIFT 0
#define BELL_L2B_CFG_GID_SPACE_CFG_4_GID_SPACE_CFG_BASE_4_MASK  0x0000ffff
#define BELL_L2B_CFG_GID_SPACE_CFG_4_GID_SPACE_CFG_SIZE_4_SHIFT 16
#define BELL_L2B_CFG_GID_SPACE_CFG_4_GID_SPACE_CFG_SIZE_4_MASK  0xffff0000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_l2b_cfg_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int interleave_unit      :  2;
        unsigned int dispatch_hash_enable :  1;
        unsigned int dma_write_osd_num    :  8;
        unsigned int dma_read_osd_num     :  8;
        unsigned int dma_cmd_osd_num      :  3;
        unsigned int memattr              :  4;
        unsigned int l2b_cg_disable       :  1;
        unsigned int retry_en             :  1;
        unsigned int transclass_cfg       :  4;
    } reg;
} bell_l2b_cfg_global_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pbha_0     :  4;
        unsigned int pbha_1     :  4;
        unsigned int pbha_2     :  4;
        unsigned int pbha_3     :  4;
        unsigned int pbha_4     :  4;
        unsigned int pbha_5     :  4;
        unsigned int pbha_6     :  4;
        unsigned int pbha_7     :  4;
    } reg;
} bell_l2b_cfg_pid_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_d_cfc_en        :  1;
        unsigned int urg_level_enable   :  1;
        unsigned int cbusy_level_enable :  1;
        unsigned int bw_scale_d_cfg     :  3;
        unsigned int bw_sat_d_cfg       : 16;
        unsigned int reserved_0         : 10;
    } reg;
} bell_l2b_cfg_bw_ctr_d_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_s_cfc_en    :  1;
        unsigned int bw_tgt_s_cfg   : 10;
        unsigned int bw_scale_s_cfg :  3;
        unsigned int bw_sat_s_cfg   : 16;
        unsigned int reserved_0     :  2;
    } reg;
} bell_l2b_cfg_bw_ctr_s_cfg_t;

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
} bell_l2b_cfg_qos_group_0_cfg_t;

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
} bell_l2b_cfg_qos_group_1_cfg_t;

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
} bell_l2b_cfg_qos_group_2_cfg_t;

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
} bell_l2b_cfg_qos_group_3_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_0  : 16;
        unsigned int tgt_val_1  : 16;
    } reg;
} bell_l2b_cfg_bw_n_group_0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_2  : 16;
        unsigned int tgt_val_3  : 16;
    } reg;
} bell_l2b_cfg_bw_n_group_1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_4  : 16;
        unsigned int tgt_val_5  : 16;
    } reg;
} bell_l2b_cfg_bw_n_group_2_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_val_6  : 16;
        unsigned int reserved_0 : 16;
    } reg;
} bell_l2b_cfg_bw_n_group_3_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_0  :  8;
        unsigned int osd_val_1  :  8;
        unsigned int osd_val_2  :  8;
        unsigned int osd_val_3  :  8;
    } reg;
} bell_l2b_cfg_osd_m_group_0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_val_4  :  8;
        unsigned int osd_val_5  :  8;
        unsigned int osd_val_6  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} bell_l2b_cfg_osd_m_group_1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trans_l_threshold : 10;
        unsigned int trans_h_threshold : 10;
        unsigned int trans_timeout_val : 10;
        unsigned int trans_tineout_en  :  1;
        unsigned int reserved_0        :  1;
    } reg;
} bell_l2b_cfg_trans_threshold_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2b_idle         :  1;
        unsigned int l2b_sub0_busy    :  1;
        unsigned int l2b_sub1_busy    :  1;
        unsigned int l2b_sub2_busy    :  1;
        unsigned int l2b_sub3_busy    :  1;
        unsigned int l2b_glb_dma_busy :  1;
        unsigned int pcb_busy         :  1;
        unsigned int pcb_info         :  1;
        unsigned int reserved_0       : 24;
    } reg;
} bell_l2b_cfg_db_l2b_glb_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rc_busy_port0_sub0        :  1;
        unsigned int pstrq_busy_port0_sub0     :  1;
        unsigned int prerq_busy_port0_sub0     :  1;
        unsigned int wb_busy_port0_sub0        :  1;
        unsigned int csa_busy_port0_sub0       :  1;
        unsigned int rc_busy_port1_sub0        :  1;
        unsigned int pstrq_busy_port1_sub0     :  1;
        unsigned int prerq_busy_port1_sub0     :  1;
        unsigned int wb_busy_port1_sub0        :  1;
        unsigned int csa_busy_port1_sub0       :  1;
        unsigned int db_busy_sub0              :  1;
        unsigned int vbm_busy_sub0             :  1;
        unsigned int cmst_busy_sub0            :  1;
        unsigned int sub_dma_vbm_ctr_busy_sub0 :  1;
        unsigned int sub_dma_stctr_busy_sub0   :  1;
        unsigned int sub_dma_pwalk_busy_sub0   :  1;
        unsigned int reserved_0                : 16;
    } reg;
} bell_l2b_cfg_db_l2b_sub0_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rc_busy_port0_sub1        :  1;
        unsigned int pstrq_busy_port0_sub1     :  1;
        unsigned int prerq_busy_port0_sub1     :  1;
        unsigned int wb_busy_port0_sub1        :  1;
        unsigned int csa_busy_port0_sub1       :  1;
        unsigned int rc_busy_port1_sub1        :  1;
        unsigned int pstrq_busy_port1_sub1     :  1;
        unsigned int prerq_busy_port1_sub1     :  1;
        unsigned int wb_busy_port1_sub1        :  1;
        unsigned int csa_busy_port1_sub1       :  1;
        unsigned int db_busy_sub1              :  1;
        unsigned int vbm_busy_sub1             :  1;
        unsigned int cmst_busy_sub1            :  1;
        unsigned int sub_dma_vbm_ctr_busy_sub1 :  1;
        unsigned int sub_dma_stctr_busy_sub1   :  1;
        unsigned int sub_dma_pwalk_busy_sub1   :  1;
        unsigned int reserved_0                : 16;
    } reg;
} bell_l2b_cfg_db_l2b_sub1_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cp_l2b_idbf_empty                :  1;
        unsigned int gd_l2b_idbf_empty                :  1;
        unsigned int s0_dma_dispatch_dbf_empty        :  4;
        unsigned int l2b_cp_rsp_dbf_empty             :  1;
        unsigned int l2b_gd_rsp_dbf_empty             :  1;
        unsigned int gd_l2b_idbf_full                 :  1;
        unsigned int cp_l2b_idbf_full                 :  1;
        unsigned int s0_dma_dispatch_dbf_full         :  4;
        unsigned int l2b_cp_rsp_dbf_full              :  1;
        unsigned int l2b_gd_rsp_dbf_full              :  1;
        unsigned int s0_pipe_vld                      :  1;
        unsigned int s0_dma_dispatch_receive_cnt_ar_0 :  4;
        unsigned int s0_dma_dispatch_receive_cnt_ar_1 :  4;
        unsigned int s0_dma_cmd_rls_msk_0             :  1;
        unsigned int s0_cmo_dispatch_receive_msk      :  4;
        unsigned int pre_pipe_vld                     :  1;
        unsigned int reserved_0                       :  1;
    } reg;
} bell_l2b_cfg_db_l2b_glb_gp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ini_dma_rec_cnt : 16;
        unsigned int debug_ini_dma_rsp_cnt : 16;
    } reg;
} bell_l2b_cfg_db_l2b_glb_gp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_l2b_cfg_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gid_space_cfg_base : 16;
        unsigned int gid_space_cfg_size : 16;
    } reg;
} bell_l2b_cfg_gid_space_cfg_t;

#endif
