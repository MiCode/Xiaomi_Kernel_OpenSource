/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for nub_tpac
 *
 */

#ifndef __NUB_TPAC_REGIF_H__
#define __NUB_TPAC_REGIF_H__

#define NUB_TPAC_HEAD                         0x0000
#define NUB_TPAC_CKG_BYP                      0x0004
#define NUB_TPAC_CKG_BYP_VCC_REQ_CKG_BYP_SHIFT                                0
#define NUB_TPAC_CKG_BYP_VCC_REQ_CKG_BYP_MASK                                 0x00000001
#define NUB_TPAC_CKG_BYP_VCC_RSP_CKG_BYP_SHIFT                                1
#define NUB_TPAC_CKG_BYP_VCC_RSP_CKG_BYP_MASK                                 0x00000002
#define NUB_TPAC_CKG_BYP_PCQ_CKG_BYP_SHIFT                                    2
#define NUB_TPAC_CKG_BYP_PCQ_CKG_BYP_MASK                                     0x00000004
#define NUB_TPAC_CKG_BYP_PCT_CKG_BYP_SHIFT                                    3
#define NUB_TPAC_CKG_BYP_PCT_CKG_BYP_MASK                                     0x00000008
#define NUB_TPAC_CKG_BYP_WDB_CKG_BYP_SHIFT                                    4
#define NUB_TPAC_CKG_BYP_WDB_CKG_BYP_MASK                                     0x00000010
#define NUB_TPAC_CKG_BYP_RSP_CKG_BYP_SHIFT                                    5
#define NUB_TPAC_CKG_BYP_RSP_CKG_BYP_MASK                                     0x00000020
#define NUB_TPAC_CKG_BYP_TRANSM_RD_CKG_BYP_SHIFT                              6
#define NUB_TPAC_CKG_BYP_TRANSM_RD_CKG_BYP_MASK                               0x00000040
#define NUB_TPAC_CKG_BYP_TRANSM_WR_CKG_BYP_SHIFT                              7
#define NUB_TPAC_CKG_BYP_TRANSM_WR_CKG_BYP_MASK                               0x00000080
#define NUB_TPAC_CKG_BYP_TMO_CKG_BYP_SHIFT                                    8
#define NUB_TPAC_CKG_BYP_TMO_CKG_BYP_MASK                                     0x00000100
#define NUB_TPAC_CKG_DLY_EN                   0x0008
#define NUB_TPAC_CKG_DLY_EN_VCC_REQ_CKG_IDLE_DLY_EN_SHIFT                     0
#define NUB_TPAC_CKG_DLY_EN_VCC_REQ_CKG_IDLE_DLY_EN_MASK                      0x00000001
#define NUB_TPAC_CKG_DLY_EN_VCC_RSP_CKG_IDLE_DLY_EN_SHIFT                     1
#define NUB_TPAC_CKG_DLY_EN_VCC_RSP_CKG_IDLE_DLY_EN_MASK                      0x00000002
#define NUB_TPAC_CKG_DLY_EN_PCQ_CKG_IDLE_DLY_EN_SHIFT                         2
#define NUB_TPAC_CKG_DLY_EN_PCQ_CKG_IDLE_DLY_EN_MASK                          0x00000004
#define NUB_TPAC_CKG_DLY_EN_PCT_CKG_IDLE_DLY_EN_SHIFT                         3
#define NUB_TPAC_CKG_DLY_EN_PCT_CKG_IDLE_DLY_EN_MASK                          0x00000008
#define NUB_TPAC_CKG_DLY_EN_WDB_CKG_IDLE_DLY_EN_SHIFT                         4
#define NUB_TPAC_CKG_DLY_EN_WDB_CKG_IDLE_DLY_EN_MASK                          0x00000010
#define NUB_TPAC_CKG_DLY_EN_RSP_CKG_IDLE_DLY_EN_SHIFT                         5
#define NUB_TPAC_CKG_DLY_EN_RSP_CKG_IDLE_DLY_EN_MASK                          0x00000020
#define NUB_TPAC_CKG_DLY_EN_TRANSM_RD_CKG_IDLE_DLY_EN_SHIFT                   6
#define NUB_TPAC_CKG_DLY_EN_TRANSM_RD_CKG_IDLE_DLY_EN_MASK                    0x00000040
#define NUB_TPAC_CKG_DLY_EN_TRANSM_WR_CKG_IDLE_DLY_EN_SHIFT                   7
#define NUB_TPAC_CKG_DLY_EN_TRANSM_WR_CKG_IDLE_DLY_EN_MASK                    0x00000080
#define NUB_TPAC_CKG_DLY_EN_TMO_CKG_IDLE_DLY_EN_SHIFT                         8
#define NUB_TPAC_CKG_DLY_EN_TMO_CKG_IDLE_DLY_EN_MASK                          0x00000100
#define NUB_TPAC_CKG_STATE                    0x000c
#define NUB_TPAC_CKG_STATE_VCC_REQ_CKG_STATE_SHIFT                            0
#define NUB_TPAC_CKG_STATE_VCC_REQ_CKG_STATE_MASK                             0x00000001
#define NUB_TPAC_CKG_STATE_VCC_RSP_CKG_STATE_SHIFT                            1
#define NUB_TPAC_CKG_STATE_VCC_RSP_CKG_STATE_MASK                             0x00000002
#define NUB_TPAC_CKG_STATE_PCQ_CKG_STATE_SHIFT                                2
#define NUB_TPAC_CKG_STATE_PCQ_CKG_STATE_MASK                                 0x00000004
#define NUB_TPAC_CKG_STATE_PCT_CKG_STATE_SHIFT                                3
#define NUB_TPAC_CKG_STATE_PCT_CKG_STATE_MASK                                 0x00000008
#define NUB_TPAC_CKG_STATE_WDB_CKG_STATE_SHIFT                                4
#define NUB_TPAC_CKG_STATE_WDB_CKG_STATE_MASK                                 0x00000010
#define NUB_TPAC_CKG_STATE_RSP_CKG_STATE_SHIFT                                5
#define NUB_TPAC_CKG_STATE_RSP_CKG_STATE_MASK                                 0x00000020
#define NUB_TPAC_CKG_STATE_TRANSM_RD_CKG_STATE_SHIFT                          6
#define NUB_TPAC_CKG_STATE_TRANSM_RD_CKG_STATE_MASK                           0x00000040
#define NUB_TPAC_CKG_STATE_TRANSM_WR_CKG_STATE_SHIFT                          7
#define NUB_TPAC_CKG_STATE_TRANSM_WR_CKG_STATE_MASK                           0x00000080
#define NUB_TPAC_CKG_STATE_TMO_CKG_STATE_SHIFT                                8
#define NUB_TPAC_CKG_STATE_TMO_CKG_STATE_MASK                                 0x00000100
#define NUB_TPAC_CTRL0                        0x0040
#define NUB_TPAC_CTRL0_PCQ_BPS_EN_SHIFT                                       0
#define NUB_TPAC_CTRL0_PCQ_BPS_EN_MASK                                        0x00000001
#define NUB_TPAC_CTRL0_ROB_BPS_EN_SHIFT                                       1
#define NUB_TPAC_CTRL0_ROB_BPS_EN_MASK                                        0x00000002
#define NUB_TPAC_CTRL0_ROB_SAF_EN_SHIFT                                       2
#define NUB_TPAC_CTRL0_ROB_SAF_EN_MASK                                        0x00000004
#define NUB_TPAC_CTRL0_RTY_BLOCK_VC_EN_SHIFT                                  3
#define NUB_TPAC_CTRL0_RTY_BLOCK_VC_EN_MASK                                   0x00000008
#define NUB_TPAC_CTRL0_RTY_BLOCK_PCQ_EN_SHIFT                                 4
#define NUB_TPAC_CTRL0_RTY_BLOCK_PCQ_EN_MASK                                  0x00000010
#define NUB_TPAC_CTRL0_CBUSY_URGLVL_EN_SHIFT                                  5
#define NUB_TPAC_CTRL0_CBUSY_URGLVL_EN_MASK                                   0x00000020
#define NUB_TPAC_CTRL0_TRANSM_RD_EN_SHIFT                                     6
#define NUB_TPAC_CTRL0_TRANSM_RD_EN_MASK                                      0x00000040
#define NUB_TPAC_CTRL0_TRANSM_RD_WATERLINE_INTR_EN_SHIFT                      7
#define NUB_TPAC_CTRL0_TRANSM_RD_WATERLINE_INTR_EN_MASK                       0x00000080
#define NUB_TPAC_CTRL0_TRANSM_WR_EN_SHIFT                                     8
#define NUB_TPAC_CTRL0_TRANSM_WR_EN_MASK                                      0x00000100
#define NUB_TPAC_CTRL0_TRANSM_WR_WATERLINE_INTR_EN_SHIFT                      9
#define NUB_TPAC_CTRL0_TRANSM_WR_WATERLINE_INTR_EN_MASK                       0x00000200
#define NUB_TPAC_CTRL0_ROB_FAIR_ALLOC_EN_SHIFT                                10
#define NUB_TPAC_CTRL0_ROB_FAIR_ALLOC_EN_MASK                                 0x00000400
#define NUB_TPAC_CTRL4                        0x0084
#define NUB_TPAC_CTRL4_RD_SFC_BW_EN_SHIFT                                     0
#define NUB_TPAC_CTRL4_RD_SFC_BW_EN_MASK                                      0x00000001
#define NUB_TPAC_CTRL4_RD_SFC_OST_EN_SHIFT                                    1
#define NUB_TPAC_CTRL4_RD_SFC_OST_EN_MASK                                     0x00000002
#define NUB_TPAC_CTRL4_WR_SFC_BW_EN_SHIFT                                     2
#define NUB_TPAC_CTRL4_WR_SFC_BW_EN_MASK                                      0x00000004
#define NUB_TPAC_CTRL4_WR_SFC_OST_EN_SHIFT                                    3
#define NUB_TPAC_CTRL4_WR_SFC_OST_EN_MASK                                     0x00000008
#define NUB_TPAC_LUT0                         0x00c0
#define NUB_TPAC_LUT0_REMAP_RQOS0_SHIFT                                       0
#define NUB_TPAC_LUT0_REMAP_RQOS0_MASK                                        0x0000000f
#define NUB_TPAC_LUT0_REMAP_RQOS1_SHIFT                                       4
#define NUB_TPAC_LUT0_REMAP_RQOS1_MASK                                        0x000000f0
#define NUB_TPAC_LUT0_REMAP_RQOS2_SHIFT                                       8
#define NUB_TPAC_LUT0_REMAP_RQOS2_MASK                                        0x00000f00
#define NUB_TPAC_LUT0_REMAP_RQOS3_SHIFT                                       12
#define NUB_TPAC_LUT0_REMAP_RQOS3_MASK                                        0x0000f000
#define NUB_TPAC_LUT0_REMAP_RQOS4_SHIFT                                       16
#define NUB_TPAC_LUT0_REMAP_RQOS4_MASK                                        0x000f0000
#define NUB_TPAC_LUT0_REMAP_RQOS5_SHIFT                                       20
#define NUB_TPAC_LUT0_REMAP_RQOS5_MASK                                        0x00f00000
#define NUB_TPAC_LUT0_REMAP_RQOS6_SHIFT                                       24
#define NUB_TPAC_LUT0_REMAP_RQOS6_MASK                                        0x0f000000
#define NUB_TPAC_LUT0_REMAP_RQOS7_SHIFT                                       28
#define NUB_TPAC_LUT0_REMAP_RQOS7_MASK                                        0xf0000000
#define NUB_TPAC_LUT1                         0x00c4
#define NUB_TPAC_LUT1_REMAP_RQOS8_SHIFT                                       0
#define NUB_TPAC_LUT1_REMAP_RQOS8_MASK                                        0x0000000f
#define NUB_TPAC_LUT1_REMAP_RQOS9_SHIFT                                       4
#define NUB_TPAC_LUT1_REMAP_RQOS9_MASK                                        0x000000f0
#define NUB_TPAC_LUT1_REMAP_RQOS10_SHIFT                                      8
#define NUB_TPAC_LUT1_REMAP_RQOS10_MASK                                       0x00000f00
#define NUB_TPAC_LUT1_REMAP_RQOS11_SHIFT                                      12
#define NUB_TPAC_LUT1_REMAP_RQOS11_MASK                                       0x0000f000
#define NUB_TPAC_LUT1_REMAP_RQOS12_SHIFT                                      16
#define NUB_TPAC_LUT1_REMAP_RQOS12_MASK                                       0x000f0000
#define NUB_TPAC_LUT1_REMAP_RQOS13_SHIFT                                      20
#define NUB_TPAC_LUT1_REMAP_RQOS13_MASK                                       0x00f00000
#define NUB_TPAC_LUT1_REMAP_RQOS14_SHIFT                                      24
#define NUB_TPAC_LUT1_REMAP_RQOS14_MASK                                       0x0f000000
#define NUB_TPAC_LUT1_REMAP_RQOS15_SHIFT                                      28
#define NUB_TPAC_LUT1_REMAP_RQOS15_MASK                                       0xf0000000
#define NUB_TPAC_LUT2                         0x00c8
#define NUB_TPAC_LUT2_REMAP_WQOS0_SHIFT                                       0
#define NUB_TPAC_LUT2_REMAP_WQOS0_MASK                                        0x0000000f
#define NUB_TPAC_LUT2_REMAP_WQOS1_SHIFT                                       4
#define NUB_TPAC_LUT2_REMAP_WQOS1_MASK                                        0x000000f0
#define NUB_TPAC_LUT2_REMAP_WQOS2_SHIFT                                       8
#define NUB_TPAC_LUT2_REMAP_WQOS2_MASK                                        0x00000f00
#define NUB_TPAC_LUT2_REMAP_WQOS3_SHIFT                                       12
#define NUB_TPAC_LUT2_REMAP_WQOS3_MASK                                        0x0000f000
#define NUB_TPAC_LUT2_REMAP_WQOS4_SHIFT                                       16
#define NUB_TPAC_LUT2_REMAP_WQOS4_MASK                                        0x000f0000
#define NUB_TPAC_LUT2_REMAP_WQOS5_SHIFT                                       20
#define NUB_TPAC_LUT2_REMAP_WQOS5_MASK                                        0x00f00000
#define NUB_TPAC_LUT2_REMAP_WQOS6_SHIFT                                       24
#define NUB_TPAC_LUT2_REMAP_WQOS6_MASK                                        0x0f000000
#define NUB_TPAC_LUT2_REMAP_WQOS7_SHIFT                                       28
#define NUB_TPAC_LUT2_REMAP_WQOS7_MASK                                        0xf0000000
#define NUB_TPAC_LUT3                         0x00cc
#define NUB_TPAC_LUT3_REMAP_WQOS8_SHIFT                                       0
#define NUB_TPAC_LUT3_REMAP_WQOS8_MASK                                        0x0000000f
#define NUB_TPAC_LUT3_REMAP_WQOS9_SHIFT                                       4
#define NUB_TPAC_LUT3_REMAP_WQOS9_MASK                                        0x000000f0
#define NUB_TPAC_LUT3_REMAP_WQOS10_SHIFT                                      8
#define NUB_TPAC_LUT3_REMAP_WQOS10_MASK                                       0x00000f00
#define NUB_TPAC_LUT3_REMAP_WQOS11_SHIFT                                      12
#define NUB_TPAC_LUT3_REMAP_WQOS11_MASK                                       0x0000f000
#define NUB_TPAC_LUT3_REMAP_WQOS12_SHIFT                                      16
#define NUB_TPAC_LUT3_REMAP_WQOS12_MASK                                       0x000f0000
#define NUB_TPAC_LUT3_REMAP_WQOS13_SHIFT                                      20
#define NUB_TPAC_LUT3_REMAP_WQOS13_MASK                                       0x00f00000
#define NUB_TPAC_LUT3_REMAP_WQOS14_SHIFT                                      24
#define NUB_TPAC_LUT3_REMAP_WQOS14_MASK                                       0x0f000000
#define NUB_TPAC_LUT3_REMAP_WQOS15_SHIFT                                      28
#define NUB_TPAC_LUT3_REMAP_WQOS15_MASK                                       0xf0000000
#define NUB_TPAC_LUT4                         0x00d0
#define NUB_TPAC_LUT4_URGLVL_CBUSY0_SHIFT                                     0
#define NUB_TPAC_LUT4_URGLVL_CBUSY0_MASK                                      0x0000000f
#define NUB_TPAC_LUT4_URGLVL_CBUSY1_SHIFT                                     4
#define NUB_TPAC_LUT4_URGLVL_CBUSY1_MASK                                      0x000000f0
#define NUB_TPAC_LUT4_URGLVL_CBUSY2_SHIFT                                     8
#define NUB_TPAC_LUT4_URGLVL_CBUSY2_MASK                                      0x00000f00
#define NUB_TPAC_LUT4_URGLVL_CBUSY3_SHIFT                                     12
#define NUB_TPAC_LUT4_URGLVL_CBUSY3_MASK                                      0x0000f000
#define NUB_TPAC_LUT4_URGLVL_CBUSY4_SHIFT                                     16
#define NUB_TPAC_LUT4_URGLVL_CBUSY4_MASK                                      0x000f0000
#define NUB_TPAC_LUT4_URGLVL_CBUSY5_SHIFT                                     20
#define NUB_TPAC_LUT4_URGLVL_CBUSY5_MASK                                      0x00f00000
#define NUB_TPAC_LUT4_URGLVL_CBUSY6_SHIFT                                     24
#define NUB_TPAC_LUT4_URGLVL_CBUSY6_MASK                                      0x0f000000
#define NUB_TPAC_LUT4_URGLVL_CBUSY7_SHIFT                                     28
#define NUB_TPAC_LUT4_URGLVL_CBUSY7_MASK                                      0xf0000000
#define NUB_TPAC_LUT5                         0x00d4
#define NUB_TPAC_LUT5_URGLVL_CBUSY8_SHIFT                                     0
#define NUB_TPAC_LUT5_URGLVL_CBUSY8_MASK                                      0x0000000f
#define NUB_TPAC_LUT5_URGLVL_CBUSY9_SHIFT                                     4
#define NUB_TPAC_LUT5_URGLVL_CBUSY9_MASK                                      0x000000f0
#define NUB_TPAC_LUT5_URGLVL_CBUSY10_SHIFT                                    8
#define NUB_TPAC_LUT5_URGLVL_CBUSY10_MASK                                     0x00000f00
#define NUB_TPAC_LUT5_URGLVL_CBUSY11_SHIFT                                    12
#define NUB_TPAC_LUT5_URGLVL_CBUSY11_MASK                                     0x0000f000
#define NUB_TPAC_LUT5_URGLVL_CBUSY12_SHIFT                                    16
#define NUB_TPAC_LUT5_URGLVL_CBUSY12_MASK                                     0x000f0000
#define NUB_TPAC_LUT5_URGLVL_CBUSY13_SHIFT                                    20
#define NUB_TPAC_LUT5_URGLVL_CBUSY13_MASK                                     0x00f00000
#define NUB_TPAC_LUT5_URGLVL_CBUSY14_SHIFT                                    24
#define NUB_TPAC_LUT5_URGLVL_CBUSY14_MASK                                     0x0f000000
#define NUB_TPAC_LUT5_URGLVL_CBUSY15_SHIFT                                    28
#define NUB_TPAC_LUT5_URGLVL_CBUSY15_MASK                                     0xf0000000
#define NUB_TPAC_LUT6                         0x00d8
#define NUB_TPAC_LUT6_TC_VC0_RD_SHIFT                                         0
#define NUB_TPAC_LUT6_TC_VC0_RD_MASK                                          0x0000000f
#define NUB_TPAC_LUT6_TC_VC1_RD_SHIFT                                         4
#define NUB_TPAC_LUT6_TC_VC1_RD_MASK                                          0x000000f0
#define NUB_TPAC_LUT6_TC_VC2_RD_SHIFT                                         8
#define NUB_TPAC_LUT6_TC_VC2_RD_MASK                                          0x00000f00
#define NUB_TPAC_LUT6_TC_VC3_RD_SHIFT                                         12
#define NUB_TPAC_LUT6_TC_VC3_RD_MASK                                          0x0000f000
#define NUB_TPAC_LUT6_TC_VC0_WR_SHIFT                                         16
#define NUB_TPAC_LUT6_TC_VC0_WR_MASK                                          0x000f0000
#define NUB_TPAC_LUT6_TC_VC1_WR_SHIFT                                         20
#define NUB_TPAC_LUT6_TC_VC1_WR_MASK                                          0x00f00000
#define NUB_TPAC_LUT6_TC_VC2_WR_SHIFT                                         24
#define NUB_TPAC_LUT6_TC_VC2_WR_MASK                                          0x0f000000
#define NUB_TPAC_LUT6_TC_VC3_WR_SHIFT                                         28
#define NUB_TPAC_LUT6_TC_VC3_WR_MASK                                          0xf0000000
#define NUB_TPAC_DFX0                         0x0600
#define NUB_TPAC_DFX0_DFX_EN_SHIFT                                            0
#define NUB_TPAC_DFX0_DFX_EN_MASK                                             0x00000001
#define NUB_TPAC_DFX0_DFX_PCQ_RD_SHIFT                                        1
#define NUB_TPAC_DFX0_DFX_PCQ_RD_MASK                                         0x00000002
#define NUB_TPAC_DFX0_DFX_PCT_RD_SHIFT                                        2
#define NUB_TPAC_DFX0_DFX_PCT_RD_MASK                                         0x00000004
#define NUB_TPAC_DFX0_DFX_RSP_RD_SHIFT                                        3
#define NUB_TPAC_DFX0_DFX_RSP_RD_MASK                                         0x00000008
#define NUB_TPAC_DFX1                         0x0604
#define NUB_TPAC_DFX2                         0x0608
#define NUB_TPAC_DFX5                         0x060c
#define NUB_TPAC_ERR0                         0x0700
#define NUB_TPAC_ERR1                         0x0704
#define NUB_TPAC_ERR2                         0x0708
#define NUB_TPAC_ERR3                         0x070c
#define NUB_TPAC_ERR4                         0x0710
#define NUB_TPAC_ERR5                         0x0714
#define NUB_TPAC_ERR8                         0x0720
#define NUB_TPAC_ERR9                         0x0724
#define NUB_TPAC_ERR10                        0x0728
#define NUB_TPAC_ERR11                        0x072c
#define NUB_TPAC_ERR12                        0x0730
#define NUB_TPAC_ERR15                        0x073c
#define NUB_TPAC_ERR16                        0x0740
#define NUB_TPAC_ERR17                        0x0744
#define NUB_TPAC_ERR18                        0x0748
#define NUB_TPAC_ERR19                        0x074c
#define NUB_TPAC_PERF0                        0x0780
#define NUB_TPAC_PERF0_VC0_RD_AFC_CYCLE_CNT_CLR_SHIFT                         0
#define NUB_TPAC_PERF0_VC0_RD_AFC_CYCLE_CNT_CLR_MASK                          0x0000ffff
#define NUB_TPAC_PERF0_VC0_WR_AFC_CYCLE_CNT_CLR_SHIFT                         16
#define NUB_TPAC_PERF0_VC0_WR_AFC_CYCLE_CNT_CLR_MASK                          0xffff0000
#define NUB_TPAC_PERF1                        0x0784
#define NUB_TPAC_PERF1_VC1_RD_AFC_CYCLE_CNT_CLR_SHIFT                         0
#define NUB_TPAC_PERF1_VC1_RD_AFC_CYCLE_CNT_CLR_MASK                          0x0000ffff
#define NUB_TPAC_PERF1_VC1_WR_AFC_CYCLE_CNT_CLR_SHIFT                         16
#define NUB_TPAC_PERF1_VC1_WR_AFC_CYCLE_CNT_CLR_MASK                          0xffff0000
#define NUB_TPAC_PERF2                        0x0788
#define NUB_TPAC_PERF2_VC2_RD_AFC_CYCLE_CNT_CLR_SHIFT                         0
#define NUB_TPAC_PERF2_VC2_RD_AFC_CYCLE_CNT_CLR_MASK                          0x0000ffff
#define NUB_TPAC_PERF2_VC2_WR_AFC_CYCLE_CNT_CLR_SHIFT                         16
#define NUB_TPAC_PERF2_VC2_WR_AFC_CYCLE_CNT_CLR_MASK                          0xffff0000
#define NUB_TPAC_PERF3                        0x078c
#define NUB_TPAC_PERF3_VC3_RD_AFC_CYCLE_CNT_CLR_SHIFT                         0
#define NUB_TPAC_PERF3_VC3_RD_AFC_CYCLE_CNT_CLR_MASK                          0x0000ffff
#define NUB_TPAC_PERF3_VC3_WR_AFC_CYCLE_CNT_CLR_SHIFT                         16
#define NUB_TPAC_PERF3_VC3_WR_AFC_CYCLE_CNT_CLR_MASK                          0xffff0000
#define NUB_TPAC_PERF4                        0x0790
#define NUB_TPAC_PERF4_VC0_RD_AFC_QOS_CNT_CLR_SHIFT                           0
#define NUB_TPAC_PERF4_VC0_RD_AFC_QOS_CNT_CLR_MASK                            0x0000ffff
#define NUB_TPAC_PERF4_VC0_WR_AFC_QOS_CNT_CLR_SHIFT                           16
#define NUB_TPAC_PERF4_VC0_WR_AFC_QOS_CNT_CLR_MASK                            0xffff0000
#define NUB_TPAC_PERF5                        0x0794
#define NUB_TPAC_PERF5_VC1_RD_AFC_QOS_CNT_CLR_SHIFT                           0
#define NUB_TPAC_PERF5_VC1_RD_AFC_QOS_CNT_CLR_MASK                            0x0000ffff
#define NUB_TPAC_PERF5_VC1_WR_AFC_QOS_CNT_CLR_SHIFT                           16
#define NUB_TPAC_PERF5_VC1_WR_AFC_QOS_CNT_CLR_MASK                            0xffff0000
#define NUB_TPAC_PERF6                        0x0798
#define NUB_TPAC_PERF6_VC2_RD_AFC_QOS_CNT_CLR_SHIFT                           0
#define NUB_TPAC_PERF6_VC2_RD_AFC_QOS_CNT_CLR_MASK                            0x0000ffff
#define NUB_TPAC_PERF6_VC2_WR_AFC_QOS_CNT_CLR_SHIFT                           16
#define NUB_TPAC_PERF6_VC2_WR_AFC_QOS_CNT_CLR_MASK                            0xffff0000
#define NUB_TPAC_PERF7                        0x079c
#define NUB_TPAC_PERF7_VC3_RD_AFC_QOS_CNT_CLR_SHIFT                           0
#define NUB_TPAC_PERF7_VC3_RD_AFC_QOS_CNT_CLR_MASK                            0x0000ffff
#define NUB_TPAC_PERF7_VC3_WR_AFC_QOS_CNT_CLR_SHIFT                           16
#define NUB_TPAC_PERF7_VC3_WR_AFC_QOS_CNT_CLR_MASK                            0xffff0000
#define NUB_TPAC_PERF10                       0x0ba0
#define NUB_TPAC_PERF10_VC0_RD_AFC_QOS_CNT_EN_SHIFT                           0
#define NUB_TPAC_PERF10_VC0_RD_AFC_QOS_CNT_EN_MASK                            0x00000001
#define NUB_TPAC_PERF10_VC0_WR_AFC_QOS_CNT_EN_SHIFT                           1
#define NUB_TPAC_PERF10_VC0_WR_AFC_QOS_CNT_EN_MASK                            0x00000002
#define NUB_TPAC_PERF10_VC1_RD_AFC_QOS_CNT_EN_SHIFT                           2
#define NUB_TPAC_PERF10_VC1_RD_AFC_QOS_CNT_EN_MASK                            0x00000004
#define NUB_TPAC_PERF10_VC1_WR_AFC_QOS_CNT_EN_SHIFT                           3
#define NUB_TPAC_PERF10_VC1_WR_AFC_QOS_CNT_EN_MASK                            0x00000008
#define NUB_TPAC_PERF10_VC2_RD_AFC_QOS_CNT_EN_SHIFT                           4
#define NUB_TPAC_PERF10_VC2_RD_AFC_QOS_CNT_EN_MASK                            0x00000010
#define NUB_TPAC_PERF10_VC2_WR_AFC_QOS_CNT_EN_SHIFT                           5
#define NUB_TPAC_PERF10_VC2_WR_AFC_QOS_CNT_EN_MASK                            0x00000020
#define NUB_TPAC_PERF10_VC3_RD_AFC_QOS_CNT_EN_SHIFT                           6
#define NUB_TPAC_PERF10_VC3_RD_AFC_QOS_CNT_EN_MASK                            0x00000040
#define NUB_TPAC_PERF10_VC3_WR_AFC_QOS_CNT_EN_SHIFT                           7
#define NUB_TPAC_PERF10_VC3_WR_AFC_QOS_CNT_EN_MASK                            0x00000080
#define NUB_TPAC_PERF10_VC0_RD_AFC_CYCLE_CNT_EN_SHIFT                         8
#define NUB_TPAC_PERF10_VC0_RD_AFC_CYCLE_CNT_EN_MASK                          0x00000100
#define NUB_TPAC_PERF10_VC0_WR_AFC_CYCLE_CNT_EN_SHIFT                         9
#define NUB_TPAC_PERF10_VC0_WR_AFC_CYCLE_CNT_EN_MASK                          0x00000200
#define NUB_TPAC_PERF10_VC1_RD_AFC_CYCLE_CNT_EN_SHIFT                         10
#define NUB_TPAC_PERF10_VC1_RD_AFC_CYCLE_CNT_EN_MASK                          0x00000400
#define NUB_TPAC_PERF10_VC1_WR_AFC_CYCLE_CNT_EN_SHIFT                         11
#define NUB_TPAC_PERF10_VC1_WR_AFC_CYCLE_CNT_EN_MASK                          0x00000800
#define NUB_TPAC_PERF10_VC2_RD_AFC_CYCLE_CNT_EN_SHIFT                         12
#define NUB_TPAC_PERF10_VC2_RD_AFC_CYCLE_CNT_EN_MASK                          0x00001000
#define NUB_TPAC_PERF10_VC2_WR_AFC_CYCLE_CNT_EN_SHIFT                         13
#define NUB_TPAC_PERF10_VC2_WR_AFC_CYCLE_CNT_EN_MASK                          0x00002000
#define NUB_TPAC_PERF10_VC3_RD_AFC_CYCLE_CNT_EN_SHIFT                         14
#define NUB_TPAC_PERF10_VC3_RD_AFC_CYCLE_CNT_EN_MASK                          0x00004000
#define NUB_TPAC_PERF10_VC3_WR_AFC_CYCLE_CNT_EN_SHIFT                         15
#define NUB_TPAC_PERF10_VC3_WR_AFC_CYCLE_CNT_EN_MASK                          0x00008000
#define NUB_TPAC_TRANSM_RD_CFG2               0x0d9c
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_MODE_SHIFT                          0
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_MODE_MASK                           0x00000001
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_SCALAR_SHIFT                        8
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_SCALAR_MASK                         0x00000f00
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_COUNTER_LINK_SHIFT                  16
#define NUB_TPAC_TRANSM_RD_CFG2_TRANSM_RD_COUNTER_LINK_MASK                   0x00010000
#define NUB_TPAC_TRANSM_WR_CFG2               0x109c
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_MODE_SHIFT                          0
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_MODE_MASK                           0x00000001
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_SCALAR_SHIFT                        8
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_SCALAR_MASK                         0x00000f00
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_COUNTER_LINK_SHIFT                  16
#define NUB_TPAC_TRANSM_WR_CFG2_TRANSM_WR_COUNTER_LINK_MASK                   0x00010000
#define NUB_TPAC_VCC_REQ_DFX0                 0x1128
#define NUB_TPAC_VCC_REQ_DFX0_RX_CMD_VLD_SHIFT                                0
#define NUB_TPAC_VCC_REQ_DFX0_RX_CMD_VLD_MASK                                 0x000000ff
#define NUB_TPAC_VCC_REQ_DFX0_RX_DATA_VLD_SHIFT                               8
#define NUB_TPAC_VCC_REQ_DFX0_RX_DATA_VLD_MASK                                0x00000f00
#define NUB_TPAC_VCC_REQ_DFX1                 0x112c
#define NUB_TPAC_VCC_REQ_DFX1_VC_AFC_BLOCK_N_SHIFT                            0
#define NUB_TPAC_VCC_REQ_DFX1_VC_AFC_BLOCK_N_MASK                             0x000000ff
#define NUB_TPAC_VCC_REQ_DFX1_VC_SFC_BLOCK_N_SHIFT                            8
#define NUB_TPAC_VCC_REQ_DFX1_VC_SFC_BLOCK_N_MASK                             0x0000ff00
#define NUB_TPAC_VCC_REQ_DFX1_VC_TFC_BLOCK_N_SHIFT                            16
#define NUB_TPAC_VCC_REQ_DFX1_VC_TFC_BLOCK_N_MASK                             0x00ff0000
#define NUB_TPAC_VCC_REQ_DFX1_RW_CMD_VLD_SHIFT                                24
#define NUB_TPAC_VCC_REQ_DFX1_RW_CMD_VLD_MASK                                 0x03000000
#define NUB_TPAC_VCC_REQ_DFX1_RW_SFC_BLOCK_N_SHIFT                            26
#define NUB_TPAC_VCC_REQ_DFX1_RW_SFC_BLOCK_N_MASK                             0x0c000000
#define NUB_TPAC_VCC_REQ_DFX1_VC_FIFO_EMPTY_SHIFT                             28
#define NUB_TPAC_VCC_REQ_DFX1_VC_FIFO_EMPTY_MASK                              0x10000000
#define NUB_TPAC_VCC_REQ_DFX1_VC_FIFO_FULL_SHIFT                              29
#define NUB_TPAC_VCC_REQ_DFX1_VC_FIFO_FULL_MASK                               0x20000000
#define NUB_TPAC_VCC_REQ_DFX1_NREQ_CMD_VLD_SHIFT                              30
#define NUB_TPAC_VCC_REQ_DFX1_NREQ_CMD_VLD_MASK                               0x40000000
#define NUB_TPAC_VCC_REQ_DFX1_NREQ_DATA_VLD_SHIFT                             31
#define NUB_TPAC_VCC_REQ_DFX1_NREQ_DATA_VLD_MASK                              0x80000000
#define NUB_TPAC_PCQ_DFX0                     0x1130
#define NUB_TPAC_PCQ_DFX1                     0x1134
#define NUB_TPAC_PCQ_DFX2                     0x1138
#define NUB_TPAC_PCQ_DFX3                     0x113c
#define NUB_TPAC_PCQ_DFX4                     0x1140
#define NUB_TPAC_PCQ_DFX5                     0x1144
#define NUB_TPAC_PCQ_DFX6                     0x1148
#define NUB_TPAC_PCQ_DFX7                     0x114c
#define NUB_TPAC_PCQ_DFX8                     0x1150
#define NUB_TPAC_PCQ_DFX9                     0x1154
#define NUB_TPAC_PCQ_DFX10                    0x1158
#define NUB_TPAC_PCQ_DFX11                    0x115c
#define NUB_TPAC_PCQ_DFX12                    0x1160
#define NUB_TPAC_PCQ_DFX12_PCQ_VC_URGENT_SHIFT                                0
#define NUB_TPAC_PCQ_DFX12_PCQ_VC_URGENT_MASK                                 0x0000000f
#define NUB_TPAC_PCQ_DFX12_RTYGRT_FIFO_EMPTY_SHIFT                            4
#define NUB_TPAC_PCQ_DFX12_RTYGRT_FIFO_EMPTY_MASK                             0x00000010
#define NUB_TPAC_PCQ_DFX12_RTYGRT_FIFO_FULL_SHIFT                             5
#define NUB_TPAC_PCQ_DFX12_RTYGRT_FIFO_FULL_MASK                              0x00000020
#define NUB_TPAC_PCT_DFX0                     0x1164
#define NUB_TPAC_PCT_DFX1                     0x1168
#define NUB_TPAC_PCT_DFX2                     0x116c
#define NUB_TPAC_PCT_DFX3                     0x1170
#define NUB_TPAC_PCT_DFX4                     0x1174
#define NUB_TPAC_PCT_DFX5                     0x1178
#define NUB_TPAC_PCT_DFX6                     0x117c
#define NUB_TPAC_PCT_DFX7                     0x1180
#define NUB_TPAC_PCT_DFX8                     0x1184
#define NUB_TPAC_PCT_DFX9                     0x1188
#define NUB_TPAC_PCT_DFX10                    0x118c
#define NUB_TPAC_PCT_DFX11                    0x1190
#define NUB_TPAC_PCT_DFX12                    0x1194
#define NUB_TPAC_PCT_DFX12_PCT_VC_URGENT_SHIFT                                0
#define NUB_TPAC_PCT_DFX12_PCT_VC_URGENT_MASK                                 0x0000000f
#define NUB_TPAC_WDB_DFX0                     0x1198
#define NUB_TPAC_WDB_DFX1                     0x119c
#define NUB_TPAC_WDB_DFX2                     0x11a0
#define NUB_TPAC_WDB_DFX2_WDB_VC_URGENT_SHIFT                                 0
#define NUB_TPAC_WDB_DFX2_WDB_VC_URGENT_MASK                                  0x0000000f
#define NUB_TPAC_WDB_DFX2_CMD_ADDR_FIFO_EMPTY_SHIFT                           4
#define NUB_TPAC_WDB_DFX2_CMD_ADDR_FIFO_EMPTY_MASK                            0x00000010
#define NUB_TPAC_WDB_DFX2_CMD_ADDR_FIFO_FULL_SHIFT                            5
#define NUB_TPAC_WDB_DFX2_CMD_ADDR_FIFO_FULL_MASK                             0x00000020
#define NUB_TPAC_RSP_DFX0                     0x11a4
#define NUB_TPAC_RSP_DFX1                     0x11a8
#define NUB_TPAC_RSP_DFX2                     0x11ac
#define NUB_TPAC_RSP_DFX3                     0x11b0
#define NUB_TPAC_RSP_DFX4                     0x11b4
#define NUB_TPAC_RSP_DFX5                     0x11b8
#define NUB_TPAC_RSP_DFX6                     0x11bc
#define NUB_TPAC_RSP_DFX7                     0x11c0
#define NUB_TPAC_RSP_DFX8                     0x11c4
#define NUB_TPAC_RSP_DFX9                     0x11c8
#define NUB_TPAC_RSP_DFX10                    0x11cc
#define NUB_TPAC_RSP_DFX11                    0x11d0
#define NUB_TPAC_RSP_DFX12                    0x11d4
#define NUB_TPAC_RSP_DFX13                    0x11d8
#define NUB_TPAC_RSP_DFX14                    0x11dc
#define NUB_TPAC_RSP_DFX15                    0x11e0
#define NUB_TPAC_RSP_DFX20                    0x11e4
#define NUB_TPAC_RSP_DFX21                    0x11e8
#define NUB_TPAC_RSP_DFX22                    0x11ec
#define NUB_TPAC_RSP_DFX23                    0x11f0
#define NUB_TPAC_INTR_ERR_INT_RAW             0x1200
#define NUB_TPAC_INTR_ERR_INT_RAW_NUP_RREQ_ERR_SINGLE_RAW_SHIFT               0
#define NUB_TPAC_INTR_ERR_INT_RAW_NUP_WREQ_ERR_HOP_RAW_SHIFT                  1
#define NUB_TPAC_INTR_ERR_INT_RAW_NUP_WREQ_ERR_NOT_ENOUGH_RAW_SHIFT           2
#define NUB_TPAC_INTR_ERR_INT_RAW_NUP_WREQ_ERR_OVERFLOW_RAW_SHIFT             3
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_CRSP_ERR_SINGLE_RAW_SHIFT               4
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_CRSP_ERR_TXNID_RAW_SHIFT                5
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_RDAT_ERR_HOP_RAW_SHIFT                  6
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_RDAT_ERR_OVERFLOW_RAW_SHIFT             7
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_RDAT_ERR_OPC_RAW_SHIFT                  8
#define NUB_TPAC_INTR_ERR_INT_RAW_CUP_RDAT_ERR_TXNID_RAW_SHIFT                9
#define NUB_TPAC_INTR_ERR_INT_RAW_PCT_TIMEOUT_RAW_SHIFT                       10
#define NUB_TPAC_INTR_ERR_INT_FORCE           0x1204
#define NUB_TPAC_INTR_ERR_INT_FORCE_NUP_RREQ_ERR_SINGLE_RAW_SHIFT             0
#define NUB_TPAC_INTR_ERR_INT_FORCE_NUP_WREQ_ERR_HOP_RAW_SHIFT                1
#define NUB_TPAC_INTR_ERR_INT_FORCE_NUP_WREQ_ERR_NOT_ENOUGH_RAW_SHIFT         2
#define NUB_TPAC_INTR_ERR_INT_FORCE_NUP_WREQ_ERR_OVERFLOW_RAW_SHIFT           3
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_CRSP_ERR_SINGLE_RAW_SHIFT             4
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_CRSP_ERR_TXNID_RAW_SHIFT              5
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_RDAT_ERR_HOP_RAW_SHIFT                6
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_RDAT_ERR_OVERFLOW_RAW_SHIFT           7
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_RDAT_ERR_OPC_RAW_SHIFT                8
#define NUB_TPAC_INTR_ERR_INT_FORCE_CUP_RDAT_ERR_TXNID_RAW_SHIFT              9
#define NUB_TPAC_INTR_ERR_INT_FORCE_PCT_TIMEOUT_RAW_SHIFT                     10
#define NUB_TPAC_INTR_ERR_INT_MASK            0x1208
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_RREQ_ERR_SINGLE_MASK_SHIFT             0
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_RREQ_ERR_SINGLE_MASK_MASK              0x00000001
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_HOP_MASK_SHIFT                1
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_HOP_MASK_MASK                 0x00000002
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_NOT_ENOUGH_MASK_SHIFT         2
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_NOT_ENOUGH_MASK_MASK          0x00000004
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_OVERFLOW_MASK_SHIFT           3
#define NUB_TPAC_INTR_ERR_INT_MASK_NUP_WREQ_ERR_OVERFLOW_MASK_MASK            0x00000008
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_CRSP_ERR_SINGLE_MASK_SHIFT             4
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_CRSP_ERR_SINGLE_MASK_MASK              0x00000010
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_CRSP_ERR_TXNID_MASK_SHIFT              5
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_CRSP_ERR_TXNID_MASK_MASK               0x00000020
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_HOP_MASK_SHIFT                6
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_HOP_MASK_MASK                 0x00000040
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_OVERFLOW_MASK_SHIFT           7
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_OVERFLOW_MASK_MASK            0x00000080
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_OPC_MASK_SHIFT                8
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_OPC_MASK_MASK                 0x00000100
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_TXNID_MASK_SHIFT              9
#define NUB_TPAC_INTR_ERR_INT_MASK_CUP_RDAT_ERR_TXNID_MASK_MASK               0x00000200
#define NUB_TPAC_INTR_ERR_INT_MASK_PCT_TIMEOUT_MASK_SHIFT                     10
#define NUB_TPAC_INTR_ERR_INT_MASK_PCT_TIMEOUT_MASK_MASK                      0x00000400
#define NUB_TPAC_INTR_ERR_INT_STATUS          0x120c
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_RREQ_ERR_SINGLE_STATUS_SHIFT         0
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_RREQ_ERR_SINGLE_STATUS_MASK          0x00000001
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_HOP_STATUS_SHIFT            1
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_HOP_STATUS_MASK             0x00000002
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_NOT_ENOUGH_STATUS_SHIFT     2
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_NOT_ENOUGH_STATUS_MASK      0x00000004
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_OVERFLOW_STATUS_SHIFT       3
#define NUB_TPAC_INTR_ERR_INT_STATUS_NUP_WREQ_ERR_OVERFLOW_STATUS_MASK        0x00000008
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_CRSP_ERR_SINGLE_STATUS_SHIFT         4
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_CRSP_ERR_SINGLE_STATUS_MASK          0x00000010
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_CRSP_ERR_TXNID_STATUS_SHIFT          5
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_CRSP_ERR_TXNID_STATUS_MASK           0x00000020
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_HOP_STATUS_SHIFT            6
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_HOP_STATUS_MASK             0x00000040
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_OVERFLOW_STATUS_SHIFT       7
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_OVERFLOW_STATUS_MASK        0x00000080
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_OPC_STATUS_SHIFT            8
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_OPC_STATUS_MASK             0x00000100
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_TXNID_STATUS_SHIFT          9
#define NUB_TPAC_INTR_ERR_INT_STATUS_CUP_RDAT_ERR_TXNID_STATUS_MASK           0x00000200
#define NUB_TPAC_INTR_ERR_INT_STATUS_PCT_TIMEOUT_STATUS_SHIFT                 10
#define NUB_TPAC_INTR_ERR_INT_STATUS_PCT_TIMEOUT_STATUS_MASK                  0x00000400
#define NUB_TPAC_INTR_STS_INT_RAW             0x1210
#define NUB_TPAC_INTR_STS_INT_RAW_TRANSM_RD_WATERLINE_OVERFLOW_RAW_SHIFT      0
#define NUB_TPAC_INTR_STS_INT_RAW_TRANSM_WR_WATERLINE_OVERFLOW_RAW_SHIFT      1
#define NUB_TPAC_INTR_STS_INT_FORCE           0x1214
#define NUB_TPAC_INTR_STS_INT_FORCE_TRANSM_RD_WATERLINE_OVERFLOW_RAW_SHIFT    0
#define NUB_TPAC_INTR_STS_INT_FORCE_TRANSM_WR_WATERLINE_OVERFLOW_RAW_SHIFT    1
#define NUB_TPAC_INTR_STS_INT_MASK            0x1218
#define NUB_TPAC_INTR_STS_INT_MASK_TRANSM_RD_WATERLINE_OVERFLOW_MASK_SHIFT    0
#define NUB_TPAC_INTR_STS_INT_MASK_TRANSM_RD_WATERLINE_OVERFLOW_MASK_MASK     0x00000001
#define NUB_TPAC_INTR_STS_INT_MASK_TRANSM_WR_WATERLINE_OVERFLOW_MASK_SHIFT    1
#define NUB_TPAC_INTR_STS_INT_MASK_TRANSM_WR_WATERLINE_OVERFLOW_MASK_MASK     0x00000002
#define NUB_TPAC_INTR_STS_INT_STATUS          0x121c
#define NUB_TPAC_INTR_STS_INT_STATUS_TRANSM_RD_WATERLINE_OVERFLOW_STATUS_SHIFT 0
#define NUB_TPAC_INTR_STS_INT_STATUS_TRANSM_RD_WATERLINE_OVERFLOW_STATUS_MASK  0x00000001
#define NUB_TPAC_INTR_STS_INT_STATUS_TRANSM_WR_WATERLINE_OVERFLOW_STATUS_SHIFT 1
#define NUB_TPAC_INTR_STS_INT_STATUS_TRANSM_WR_WATERLINE_OVERFLOW_STATUS_MASK  0x00000002
#define NUB_TPAC_ACFG0                        0x1240
#define NUB_TPAC_ACFG0_RO_TOP_CKG_BYP_SHIFT                                   0
#define NUB_TPAC_ACFG0_RO_TOP_CKG_BYP_MASK                                    0x00000001
#define NUB_TPAC_ACFG0_RO_TOP_CKG_DLY_SHIFT                                   4
#define NUB_TPAC_ACFG0_RO_TOP_CKG_DLY_MASK                                    0x00000030
#define NUB_TPAC_ACFG0_RO_SVC_CKG_BYP_SHIFT                                   8
#define NUB_TPAC_ACFG0_RO_SVC_CKG_BYP_MASK                                    0x00000f00
#define NUB_TPAC_ACFG0_RO_SVC_CKG_DLY_SHIFT                                   12
#define NUB_TPAC_ACFG0_RO_SVC_CKG_DLY_MASK                                    0x000ff000
#define NUB_TPAC_ACFG1                        0x1244
#define NUB_TPAC_ACFG1_WO_TOP_CKG_BYP_SHIFT                                   0
#define NUB_TPAC_ACFG1_WO_TOP_CKG_BYP_MASK                                    0x00000001
#define NUB_TPAC_ACFG1_WO_TOP_CKG_DLY_SHIFT                                   4
#define NUB_TPAC_ACFG1_WO_TOP_CKG_DLY_MASK                                    0x00000030
#define NUB_TPAC_ACFG1_WO_SVC_CKG_BYP_SHIFT                                   8
#define NUB_TPAC_ACFG1_WO_SVC_CKG_BYP_MASK                                    0x00000f00
#define NUB_TPAC_ACFG1_WO_SVC_CKG_DLY_SHIFT                                   12
#define NUB_TPAC_ACFG1_WO_SVC_CKG_DLY_MASK                                    0x000ff000
#define NUB_TPAC_TAIL                         0x1380

#define TRANSM_WR_FILTER9_BASE_0  0xfc0
#define TRANSM_WR_FILTER9_BASE_1  0xfc4
#define TRANSM_WR_FILTER9_BASE_2  0xfc8
#define TRANSM_WR_FILTER9_BASE_3  0xfcc
#define TRANSM_WR_FILTER9_BASE_4  0xfd0
#define TRANSM_WR_FILTER9_BASE_5  0xfd4
#define TRANSM_WR_FILTER9_BASE_6  0xfd8
#define TRANSM_WR_FILTER9_BASE_7  0xfdc

#define NUB_TPAC_TRANSM_WR_FILTER9_6(base)          base + 0x00

#define ADFX4_BASE_0  0x1300
#define ADFX4_BASE_1  0x1304
#define ADFX4_BASE_2  0x1308
#define ADFX4_BASE_3  0x130c
#define ADFX4_BASE_4  0x1310
#define ADFX4_BASE_5  0x1314
#define ADFX4_BASE_6  0x1318
#define ADFX4_BASE_7  0x131c

#define NUB_TPAC_ADFX4(base)          base + 0x00

#define TRANSM_RD_FILTER1_BASE_0  0xc10
#define TRANSM_RD_FILTER1_BASE_1  0xc14
#define TRANSM_RD_FILTER1_BASE_2  0xc18
#define TRANSM_RD_FILTER1_BASE_3  0xc1c

#define NUB_TPAC_TRANSM_RD_FILTER1(base)          base + 0x00

#define ERR6_7_BASE_0  0x718
#define ERR6_7_BASE_1  0x71c

#define NUB_TPAC_ERR6_7(base)          base + 0x00

#define TRANSM_RD_FILTER7_BASE_0  0xc80
#define TRANSM_RD_FILTER7_BASE_1  0xc84
#define TRANSM_RD_FILTER7_BASE_2  0xc88
#define TRANSM_RD_FILTER7_BASE_3  0xc8c
#define TRANSM_RD_FILTER7_BASE_4  0xc90
#define TRANSM_RD_FILTER7_BASE_5  0xc94
#define TRANSM_RD_FILTER7_BASE_6  0xc98
#define TRANSM_RD_FILTER7_BASE_7  0xc9c

#define NUB_TPAC_TRANSM_RD_FILTER7_2(base)          base + 0x00

#define TRANSM_RD_FILTER2_BASE_0  0xc20
#define TRANSM_RD_FILTER2_BASE_1  0xc24
#define TRANSM_RD_FILTER2_BASE_2  0xc28
#define TRANSM_RD_FILTER2_BASE_3  0xc2c

#define NUB_TPAC_TRANSM_RD_FILTER2(base)          base + 0x00

#define TRANSM_WR_FILTER15_BASE_0  0x1030
#define TRANSM_WR_FILTER15_BASE_1  0x1034
#define TRANSM_WR_FILTER15_BASE_2  0x1038
#define TRANSM_WR_FILTER15_BASE_3  0x103c

#define NUB_TPAC_TRANSM_WR_FILTER15(base)          base + 0x00

#define ADFX7_BASE_0  0x1360
#define ADFX7_BASE_1  0x1364
#define ADFX7_BASE_2  0x1368
#define ADFX7_BASE_3  0x136c
#define ADFX7_BASE_4  0x1370
#define ADFX7_BASE_5  0x1374
#define ADFX7_BASE_6  0x1378
#define ADFX7_BASE_7  0x137c

#define NUB_TPAC_ADFX7_1(base)          base + 0x00

#define TRANSM_RD_FILTER10_BASE_0  0xce0
#define TRANSM_RD_FILTER10_BASE_1  0xce4
#define TRANSM_RD_FILTER10_BASE_2  0xce8
#define TRANSM_RD_FILTER10_BASE_3  0xcec

#define NUB_TPAC_TRANSM_RD_FILTER10(base)          base + 0x00

#define CFC2_BASE_0  0x500
#define CFC2_BASE_1  0x504
#define CFC2_BASE_2  0x508
#define CFC2_BASE_3  0x50c
#define CFC2_BASE_4  0x510
#define CFC2_BASE_5  0x514
#define CFC2_BASE_6  0x518
#define CFC2_BASE_7  0x51c

#define NUB_TPAC_CFC2_7(base)          base + 0x00
#define NUB_TPAC_CFC2_7_VC_SFC_BW_TGT_7_SHIFT  0
#define NUB_TPAC_CFC2_7_VC_SFC_BW_TGT_7_MASK   0x000003ff
#define NUB_TPAC_CFC2_7_VC_SFC_BW_SCALE_7_SHIFT 12
#define NUB_TPAC_CFC2_7_VC_SFC_BW_SCALE_7_MASK  0x00007000
#define NUB_TPAC_CFC2_7_VC_SFC_BW_SAT_7_SHIFT  16
#define NUB_TPAC_CFC2_7_VC_SFC_BW_SAT_7_MASK   0xffff0000

#define TRANSM_WR_FILTER4_BASE_0  0xf40
#define TRANSM_WR_FILTER4_BASE_1  0xf44
#define TRANSM_WR_FILTER4_BASE_2  0xf48
#define TRANSM_WR_FILTER4_BASE_3  0xf4c

#define NUB_TPAC_TRANSM_WR_FILTER4(base)          base + 0x00

#define TRANSM_WR_FILTER11_BASE_0  0xff0
#define TRANSM_WR_FILTER11_BASE_1  0xff4
#define TRANSM_WR_FILTER11_BASE_2  0xff8
#define TRANSM_WR_FILTER11_BASE_3  0xffc

#define NUB_TPAC_TRANSM_WR_FILTER11(base)          base + 0x00

#define TRANSM_RD_FILTER14_BASE_0  0xd20
#define TRANSM_RD_FILTER14_BASE_1  0xd24
#define TRANSM_RD_FILTER14_BASE_2  0xd28
#define TRANSM_RD_FILTER14_BASE_3  0xd2c

#define NUB_TPAC_TRANSM_RD_FILTER14(base)          base + 0x00

#define ADFX0_BASE_0  0x1280
#define ADFX0_BASE_1  0x1284
#define ADFX0_BASE_2  0x1288
#define ADFX0_BASE_3  0x128c
#define ADFX0_BASE_4  0x1290
#define ADFX0_BASE_5  0x1294
#define ADFX0_BASE_6  0x1298
#define ADFX0_BASE_7  0x129c

#define NUB_TPAC_ADFX0(base)          base + 0x00

#define TRANSM_WR_FILTER5_BASE_0  0xf50
#define TRANSM_WR_FILTER5_BASE_1  0xf54
#define TRANSM_WR_FILTER5_BASE_2  0xf58
#define TRANSM_WR_FILTER5_BASE_3  0xf5c

#define NUB_TPAC_TRANSM_WR_FILTER5(base)          base + 0x00

#define TRANSM_WR_CFG0_BASE_0  0x1060
#define TRANSM_WR_CFG0_BASE_1  0x1064
#define TRANSM_WR_CFG0_BASE_2  0x1068
#define TRANSM_WR_CFG0_BASE_3  0x106c
#define TRANSM_WR_CFG0_BASE_4  0x1070

#define NUB_TPAC_TRANSM_WR_CFG0_2(base)          base + 0x00

#define TRANSM_WR_FILTER6_BASE_0  0xf60
#define TRANSM_WR_FILTER6_BASE_1  0xf64
#define TRANSM_WR_FILTER6_BASE_2  0xf68
#define TRANSM_WR_FILTER6_BASE_3  0xf6c
#define TRANSM_WR_FILTER6_BASE_4  0xf70
#define TRANSM_WR_FILTER6_BASE_5  0xf74
#define TRANSM_WR_FILTER6_BASE_6  0xf78
#define TRANSM_WR_FILTER6_BASE_7  0xf7c

#define NUB_TPAC_TRANSM_WR_FILTER6_2(base)          base + 0x00

#define ADFX5_BASE_0  0x1320
#define ADFX5_BASE_1  0x1324
#define ADFX5_BASE_2  0x1328
#define ADFX5_BASE_3  0x132c
#define ADFX5_BASE_4  0x1330
#define ADFX5_BASE_5  0x1334
#define ADFX5_BASE_6  0x1338
#define ADFX5_BASE_7  0x133c

#define NUB_TPAC_ADFX5(base)          base + 0x00

#define TRANSM_WR_STS_BASE_0  0x1100
#define TRANSM_WR_STS_BASE_1  0x1104
#define TRANSM_WR_STS_BASE_2  0x1108
#define TRANSM_WR_STS_BASE_3  0x110c
#define TRANSM_WR_STS_BASE_4  0x1110
#define TRANSM_WR_STS_BASE_5  0x1114
#define TRANSM_WR_STS_BASE_6  0x1118
#define TRANSM_WR_STS_BASE_7  0x111c
#define TRANSM_WR_STS_BASE_8  0x1120
#define TRANSM_WR_STS_BASE_9  0x1124

#define NUB_TPAC_TRANSM_WR_STS_3(base)          base + 0x00

#define TRANSM_RD_FILTER3_BASE_0  0xc30
#define TRANSM_RD_FILTER3_BASE_1  0xc34
#define TRANSM_RD_FILTER3_BASE_2  0xc38
#define TRANSM_RD_FILTER3_BASE_3  0xc3c

#define NUB_TPAC_TRANSM_RD_FILTER3(base)          base + 0x00

#define TRANSM_RD_FILTER6_BASE_0  0xc60
#define TRANSM_RD_FILTER6_BASE_1  0xc64
#define TRANSM_RD_FILTER6_BASE_2  0xc68
#define TRANSM_RD_FILTER6_BASE_3  0xc6c
#define TRANSM_RD_FILTER6_BASE_4  0xc70
#define TRANSM_RD_FILTER6_BASE_5  0xc74
#define TRANSM_RD_FILTER6_BASE_6  0xc78
#define TRANSM_RD_FILTER6_BASE_7  0xc7c

#define NUB_TPAC_TRANSM_RD_FILTER6(base)          base + 0x00

#define CTRL1_BASE_0  0x44
#define CTRL1_BASE_1  0x48
#define CTRL1_BASE_2  0x4c
#define CTRL1_BASE_3  0x50
#define CTRL1_BASE_4  0x54
#define CTRL1_BASE_5  0x58
#define CTRL1_BASE_6  0x5c
#define CTRL1_BASE_7  0x60

#define NUB_TPAC_CTRL1_4(base)          base + 0x00
#define NUB_TPAC_CTRL1_4_VC_AFC_BW_EN_4_SHIFT 0
#define NUB_TPAC_CTRL1_4_VC_AFC_BW_EN_4_MASK  0x00000001
#define NUB_TPAC_CTRL1_4_VC_AFC_OST_EN_4_SHIFT 1
#define NUB_TPAC_CTRL1_4_VC_AFC_OST_EN_4_MASK  0x00000002
#define NUB_TPAC_CTRL1_4_VC_SFC_BW_EN_4_SHIFT 2
#define NUB_TPAC_CTRL1_4_VC_SFC_BW_EN_4_MASK  0x00000004
#define NUB_TPAC_CTRL1_4_VC_SFC_OST_EN_4_SHIFT 3
#define NUB_TPAC_CTRL1_4_VC_SFC_OST_EN_4_MASK  0x00000008

#define CFC0_BASE_0    0x100
#define CFC0_BASE_1    0x104
#define CFC0_BASE_2    0x108
#define CFC0_BASE_3    0x10c
#define CFC0_BASE_4    0x110
#define CFC0_BASE_5    0x114
#define CFC0_BASE_6    0x118
#define CFC0_BASE_7    0x11c
#define CFC0_BASE_8    0x120
#define CFC0_BASE_9    0x124
#define CFC0_BASE_10   0x128
#define CFC0_BASE_11   0x12c
#define CFC0_BASE_12   0x130
#define CFC0_BASE_13   0x134
#define CFC0_BASE_14   0x138
#define CFC0_BASE_15   0x13c
#define CFC0_BASE_16   0x140
#define CFC0_BASE_17   0x144
#define CFC0_BASE_18   0x148
#define CFC0_BASE_19   0x14c
#define CFC0_BASE_20   0x150
#define CFC0_BASE_21   0x154
#define CFC0_BASE_22   0x158
#define CFC0_BASE_23   0x15c
#define CFC0_BASE_24   0x160
#define CFC0_BASE_25   0x164
#define CFC0_BASE_26   0x168
#define CFC0_BASE_27   0x16c
#define CFC0_BASE_28   0x170
#define CFC0_BASE_29   0x174
#define CFC0_BASE_30   0x178
#define CFC0_BASE_31   0x17c
#define CFC0_BASE_32   0x180
#define CFC0_BASE_33   0x184
#define CFC0_BASE_34   0x188
#define CFC0_BASE_35   0x18c
#define CFC0_BASE_36   0x190
#define CFC0_BASE_37   0x194
#define CFC0_BASE_38   0x198
#define CFC0_BASE_39   0x19c
#define CFC0_BASE_40   0x1a0
#define CFC0_BASE_41   0x1a4
#define CFC0_BASE_42   0x1a8
#define CFC0_BASE_43   0x1ac
#define CFC0_BASE_44   0x1b0
#define CFC0_BASE_45   0x1b4
#define CFC0_BASE_46   0x1b8
#define CFC0_BASE_47   0x1bc
#define CFC0_BASE_48   0x1c0
#define CFC0_BASE_49   0x1c4
#define CFC0_BASE_50   0x1c8
#define CFC0_BASE_51   0x1cc
#define CFC0_BASE_52   0x1d0
#define CFC0_BASE_53   0x1d4
#define CFC0_BASE_54   0x1d8
#define CFC0_BASE_55   0x1dc
#define CFC0_BASE_56   0x1e0
#define CFC0_BASE_57   0x1e4
#define CFC0_BASE_58   0x1e8
#define CFC0_BASE_59   0x1ec
#define CFC0_BASE_60   0x1f0
#define CFC0_BASE_61   0x1f4
#define CFC0_BASE_62   0x1f8
#define CFC0_BASE_63   0x1fc
#define CFC0_BASE_64   0x200
#define CFC0_BASE_65   0x204
#define CFC0_BASE_66   0x208
#define CFC0_BASE_67   0x20c
#define CFC0_BASE_68   0x210
#define CFC0_BASE_69   0x214
#define CFC0_BASE_70   0x218
#define CFC0_BASE_71   0x21c
#define CFC0_BASE_72   0x220
#define CFC0_BASE_73   0x224
#define CFC0_BASE_74   0x228
#define CFC0_BASE_75   0x22c
#define CFC0_BASE_76   0x230
#define CFC0_BASE_77   0x234
#define CFC0_BASE_78   0x238
#define CFC0_BASE_79   0x23c
#define CFC0_BASE_80   0x240
#define CFC0_BASE_81   0x244
#define CFC0_BASE_82   0x248
#define CFC0_BASE_83   0x24c
#define CFC0_BASE_84   0x250
#define CFC0_BASE_85   0x254
#define CFC0_BASE_86   0x258
#define CFC0_BASE_87   0x25c
#define CFC0_BASE_88   0x260
#define CFC0_BASE_89   0x264
#define CFC0_BASE_90   0x268
#define CFC0_BASE_91   0x26c
#define CFC0_BASE_92   0x270
#define CFC0_BASE_93   0x274
#define CFC0_BASE_94   0x278
#define CFC0_BASE_95   0x27c
#define CFC0_BASE_96   0x280
#define CFC0_BASE_97   0x284
#define CFC0_BASE_98   0x288
#define CFC0_BASE_99   0x28c
#define CFC0_BASE_100  0x290
#define CFC0_BASE_101  0x294
#define CFC0_BASE_102  0x298
#define CFC0_BASE_103  0x29c
#define CFC0_BASE_104  0x2a0
#define CFC0_BASE_105  0x2a4
#define CFC0_BASE_106  0x2a8
#define CFC0_BASE_107  0x2ac
#define CFC0_BASE_108  0x2b0
#define CFC0_BASE_109  0x2b4
#define CFC0_BASE_110  0x2b8
#define CFC0_BASE_111  0x2bc
#define CFC0_BASE_112  0x2c0
#define CFC0_BASE_113  0x2c4
#define CFC0_BASE_114  0x2c8
#define CFC0_BASE_115  0x2cc
#define CFC0_BASE_116  0x2d0
#define CFC0_BASE_117  0x2d4
#define CFC0_BASE_118  0x2d8
#define CFC0_BASE_119  0x2dc
#define CFC0_BASE_120  0x2e0
#define CFC0_BASE_121  0x2e4
#define CFC0_BASE_122  0x2e8
#define CFC0_BASE_123  0x2ec
#define CFC0_BASE_124  0x2f0
#define CFC0_BASE_125  0x2f4
#define CFC0_BASE_126  0x2f8
#define CFC0_BASE_127  0x2fc

#define NUB_TPAC_CFC0_56(base)          base + 0x00
#define NUB_TPAC_CFC0_56_VC_AFC_BW_TGT_56_SHIFT  0
#define NUB_TPAC_CFC0_56_VC_AFC_BW_TGT_56_MASK   0x000003ff
#define NUB_TPAC_CFC0_56_VC_AFC_BW_SCALE_56_SHIFT 12
#define NUB_TPAC_CFC0_56_VC_AFC_BW_SCALE_56_MASK  0x00007000
#define NUB_TPAC_CFC0_56_VC_AFC_BW_SAT_56_SHIFT  16
#define NUB_TPAC_CFC0_56_VC_AFC_BW_SAT_56_MASK   0xffff0000

#define ERR20_21_BASE_0  0x750
#define ERR20_21_BASE_1  0x754

#define NUB_TPAC_ERR20_21(base)          base + 0x00

#define TRANSM_RD_FILTER15_BASE_0  0xd30
#define TRANSM_RD_FILTER15_BASE_1  0xd34
#define TRANSM_RD_FILTER15_BASE_2  0xd38
#define TRANSM_RD_FILTER15_BASE_3  0xd3c

#define NUB_TPAC_TRANSM_RD_FILTER15(base)          base + 0x00

#define TRANSM_WR_FILTER10_BASE_0  0xfe0
#define TRANSM_WR_FILTER10_BASE_1  0xfe4
#define TRANSM_WR_FILTER10_BASE_2  0xfe8
#define TRANSM_WR_FILTER10_BASE_3  0xfec

#define NUB_TPAC_TRANSM_WR_FILTER10(base)          base + 0x00

#define CFC5_BASE_0  0x548
#define CFC5_BASE_1  0x54c

#define NUB_TPAC_CFC5(base)          base + 0x00
#define NUB_TPAC_CFC5_RW_SFC_OST_TGT_SHIFT 0
#define NUB_TPAC_CFC5_RW_SFC_OST_TGT_MASK  0x000003ff

#define TRANSM_WR_FILTER2_BASE_0  0xf20
#define TRANSM_WR_FILTER2_BASE_1  0xf24
#define TRANSM_WR_FILTER2_BASE_2  0xf28
#define TRANSM_WR_FILTER2_BASE_3  0xf2c

#define NUB_TPAC_TRANSM_WR_FILTER2(base)          base + 0x00

#define TRANSM_RD_CFG1_BASE_0  0xd74
#define TRANSM_RD_CFG1_BASE_1  0xd78
#define TRANSM_RD_CFG1_BASE_2  0xd7c
#define TRANSM_RD_CFG1_BASE_3  0xd80
#define TRANSM_RD_CFG1_BASE_4  0xd84
#define TRANSM_RD_CFG1_BASE_5  0xd88
#define TRANSM_RD_CFG1_BASE_6  0xd8c
#define TRANSM_RD_CFG1_BASE_7  0xd90
#define TRANSM_RD_CFG1_BASE_8  0xd94
#define TRANSM_RD_CFG1_BASE_9  0xd98

#define NUB_TPAC_TRANSM_RD_CFG1_4(base)          base + 0x00

#define ADFX6_BASE_0  0x1340
#define ADFX6_BASE_1  0x1344
#define ADFX6_BASE_2  0x1348
#define ADFX6_BASE_3  0x134c
#define ADFX6_BASE_4  0x1350
#define ADFX6_BASE_5  0x1354
#define ADFX6_BASE_6  0x1358
#define ADFX6_BASE_7  0x135c

#define NUB_TPAC_ADFX6_4(base)          base + 0x00

#define ADFX1_BASE_0  0x12a0
#define ADFX1_BASE_1  0x12a4
#define ADFX1_BASE_2  0x12a8
#define ADFX1_BASE_3  0x12ac
#define ADFX1_BASE_4  0x12b0
#define ADFX1_BASE_5  0x12b4
#define ADFX1_BASE_6  0x12b8
#define ADFX1_BASE_7  0x12bc

#define NUB_TPAC_ADFX1(base)          base + 0x00

#define PERF8_BASE_0    0x7a0
#define PERF8_BASE_1    0x7a4
#define PERF8_BASE_2    0x7a8
#define PERF8_BASE_3    0x7ac
#define PERF8_BASE_4    0x7b0
#define PERF8_BASE_5    0x7b4
#define PERF8_BASE_6    0x7b8
#define PERF8_BASE_7    0x7bc
#define PERF8_BASE_8    0x7c0
#define PERF8_BASE_9    0x7c4
#define PERF8_BASE_10   0x7c8
#define PERF8_BASE_11   0x7cc
#define PERF8_BASE_12   0x7d0
#define PERF8_BASE_13   0x7d4
#define PERF8_BASE_14   0x7d8
#define PERF8_BASE_15   0x7dc
#define PERF8_BASE_16   0x7e0
#define PERF8_BASE_17   0x7e4
#define PERF8_BASE_18   0x7e8
#define PERF8_BASE_19   0x7ec
#define PERF8_BASE_20   0x7f0
#define PERF8_BASE_21   0x7f4
#define PERF8_BASE_22   0x7f8
#define PERF8_BASE_23   0x7fc
#define PERF8_BASE_24   0x800
#define PERF8_BASE_25   0x804
#define PERF8_BASE_26   0x808
#define PERF8_BASE_27   0x80c
#define PERF8_BASE_28   0x810
#define PERF8_BASE_29   0x814
#define PERF8_BASE_30   0x818
#define PERF8_BASE_31   0x81c
#define PERF8_BASE_32   0x820
#define PERF8_BASE_33   0x824
#define PERF8_BASE_34   0x828
#define PERF8_BASE_35   0x82c
#define PERF8_BASE_36   0x830
#define PERF8_BASE_37   0x834
#define PERF8_BASE_38   0x838
#define PERF8_BASE_39   0x83c
#define PERF8_BASE_40   0x840
#define PERF8_BASE_41   0x844
#define PERF8_BASE_42   0x848
#define PERF8_BASE_43   0x84c
#define PERF8_BASE_44   0x850
#define PERF8_BASE_45   0x854
#define PERF8_BASE_46   0x858
#define PERF8_BASE_47   0x85c
#define PERF8_BASE_48   0x860
#define PERF8_BASE_49   0x864
#define PERF8_BASE_50   0x868
#define PERF8_BASE_51   0x86c
#define PERF8_BASE_52   0x870
#define PERF8_BASE_53   0x874
#define PERF8_BASE_54   0x878
#define PERF8_BASE_55   0x87c
#define PERF8_BASE_56   0x880
#define PERF8_BASE_57   0x884
#define PERF8_BASE_58   0x888
#define PERF8_BASE_59   0x88c
#define PERF8_BASE_60   0x890
#define PERF8_BASE_61   0x894
#define PERF8_BASE_62   0x898
#define PERF8_BASE_63   0x89c
#define PERF8_BASE_64   0x8a0
#define PERF8_BASE_65   0x8a4
#define PERF8_BASE_66   0x8a8
#define PERF8_BASE_67   0x8ac
#define PERF8_BASE_68   0x8b0
#define PERF8_BASE_69   0x8b4
#define PERF8_BASE_70   0x8b8
#define PERF8_BASE_71   0x8bc
#define PERF8_BASE_72   0x8c0
#define PERF8_BASE_73   0x8c4
#define PERF8_BASE_74   0x8c8
#define PERF8_BASE_75   0x8cc
#define PERF8_BASE_76   0x8d0
#define PERF8_BASE_77   0x8d4
#define PERF8_BASE_78   0x8d8
#define PERF8_BASE_79   0x8dc
#define PERF8_BASE_80   0x8e0
#define PERF8_BASE_81   0x8e4
#define PERF8_BASE_82   0x8e8
#define PERF8_BASE_83   0x8ec
#define PERF8_BASE_84   0x8f0
#define PERF8_BASE_85   0x8f4
#define PERF8_BASE_86   0x8f8
#define PERF8_BASE_87   0x8fc
#define PERF8_BASE_88   0x900
#define PERF8_BASE_89   0x904
#define PERF8_BASE_90   0x908
#define PERF8_BASE_91   0x90c
#define PERF8_BASE_92   0x910
#define PERF8_BASE_93   0x914
#define PERF8_BASE_94   0x918
#define PERF8_BASE_95   0x91c
#define PERF8_BASE_96   0x920
#define PERF8_BASE_97   0x924
#define PERF8_BASE_98   0x928
#define PERF8_BASE_99   0x92c
#define PERF8_BASE_100  0x930
#define PERF8_BASE_101  0x934
#define PERF8_BASE_102  0x938
#define PERF8_BASE_103  0x93c
#define PERF8_BASE_104  0x940
#define PERF8_BASE_105  0x944
#define PERF8_BASE_106  0x948
#define PERF8_BASE_107  0x94c
#define PERF8_BASE_108  0x950
#define PERF8_BASE_109  0x954
#define PERF8_BASE_110  0x958
#define PERF8_BASE_111  0x95c
#define PERF8_BASE_112  0x960
#define PERF8_BASE_113  0x964
#define PERF8_BASE_114  0x968
#define PERF8_BASE_115  0x96c
#define PERF8_BASE_116  0x970
#define PERF8_BASE_117  0x974
#define PERF8_BASE_118  0x978
#define PERF8_BASE_119  0x97c
#define PERF8_BASE_120  0x980
#define PERF8_BASE_121  0x984
#define PERF8_BASE_122  0x988
#define PERF8_BASE_123  0x98c
#define PERF8_BASE_124  0x990
#define PERF8_BASE_125  0x994
#define PERF8_BASE_126  0x998
#define PERF8_BASE_127  0x99c

#define NUB_TPAC_PERF8_58(base)          base + 0x00

#define TRANSM_WR_FILTER7_BASE_0  0xf80
#define TRANSM_WR_FILTER7_BASE_1  0xf84
#define TRANSM_WR_FILTER7_BASE_2  0xf88
#define TRANSM_WR_FILTER7_BASE_3  0xf8c
#define TRANSM_WR_FILTER7_BASE_4  0xf90
#define TRANSM_WR_FILTER7_BASE_5  0xf94
#define TRANSM_WR_FILTER7_BASE_6  0xf98
#define TRANSM_WR_FILTER7_BASE_7  0xf9c

#define NUB_TPAC_TRANSM_WR_FILTER7_7(base)          base + 0x00

#define ADFX2_BASE_0  0x12c0
#define ADFX2_BASE_1  0x12c4
#define ADFX2_BASE_2  0x12c8
#define ADFX2_BASE_3  0x12cc
#define ADFX2_BASE_4  0x12d0
#define ADFX2_BASE_5  0x12d4
#define ADFX2_BASE_6  0x12d8
#define ADFX2_BASE_7  0x12dc

#define NUB_TPAC_ADFX2_4(base)          base + 0x00

#define CTRL2_BASE_0  0x64
#define CTRL2_BASE_1  0x6c
#define CTRL2_BASE_2  0x74
#define CTRL2_BASE_3  0x7c

#define NUB_TPAC_CTRL2(base)          base + 0x00
#define NUB_TPAC_CTRL2_VC_TFC_EN_SHIFT     0
#define NUB_TPAC_CTRL2_VC_TFC_EN_MASK      0x00000001
#define NUB_TPAC_CTRL2_VC_TFC_PCQ_UWL_SHIFT 8
#define NUB_TPAC_CTRL2_VC_TFC_PCQ_UWL_MASK  0x0000ff00
#define NUB_TPAC_CTRL2_VC_TFC_PCT_UWL_SHIFT 16
#define NUB_TPAC_CTRL2_VC_TFC_PCT_UWL_MASK  0x00ff0000
#define NUB_TPAC_CTRL2_VC_TFC_WDB_UWL_SHIFT 24
#define NUB_TPAC_CTRL2_VC_TFC_WDB_UWL_MASK  0xff000000
#define NUB_TPAC_CTRL3(base)          base + 0x04
#define NUB_TPAC_CTRL3_VC_TFC_PCQ_DWL_SHIFT 8
#define NUB_TPAC_CTRL3_VC_TFC_PCQ_DWL_MASK  0x0000ff00
#define NUB_TPAC_CTRL3_VC_TFC_PCT_DWL_SHIFT 16
#define NUB_TPAC_CTRL3_VC_TFC_PCT_DWL_MASK  0x00ff0000
#define NUB_TPAC_CTRL3_VC_TFC_WDB_DWL_SHIFT 24
#define NUB_TPAC_CTRL3_VC_TFC_WDB_DWL_MASK  0xff000000

#define TRANSM_RD_FILTER5_BASE_0  0xc50
#define TRANSM_RD_FILTER5_BASE_1  0xc54
#define TRANSM_RD_FILTER5_BASE_2  0xc58
#define TRANSM_RD_FILTER5_BASE_3  0xc5c

#define NUB_TPAC_TRANSM_RD_FILTER5(base)          base + 0x00

#define CFC4_BASE_0  0x540
#define CFC4_BASE_1  0x544

#define NUB_TPAC_CFC4(base)          base + 0x00
#define NUB_TPAC_CFC4_RW_SFC_BW_TGT_SHIFT  0
#define NUB_TPAC_CFC4_RW_SFC_BW_TGT_MASK   0x000003ff
#define NUB_TPAC_CFC4_RW_SFC_BW_SCALE_SHIFT 12
#define NUB_TPAC_CFC4_RW_SFC_BW_SCALE_MASK  0x00007000
#define NUB_TPAC_CFC4_RW_SFC_BW_SAT_SHIFT  16
#define NUB_TPAC_CFC4_RW_SFC_BW_SAT_MASK   0xffff0000

#define DFX8_BASE_0  0x620
#define DFX8_BASE_1  0x624
#define DFX8_BASE_2  0x628
#define DFX8_BASE_3  0x62c

#define NUB_TPAC_DFX8(base)          base + 0x00

#define CFC1_BASE_0    0x300
#define CFC1_BASE_1    0x304
#define CFC1_BASE_2    0x308
#define CFC1_BASE_3    0x30c
#define CFC1_BASE_4    0x310
#define CFC1_BASE_5    0x314
#define CFC1_BASE_6    0x318
#define CFC1_BASE_7    0x31c
#define CFC1_BASE_8    0x320
#define CFC1_BASE_9    0x324
#define CFC1_BASE_10   0x328
#define CFC1_BASE_11   0x32c
#define CFC1_BASE_12   0x330
#define CFC1_BASE_13   0x334
#define CFC1_BASE_14   0x338
#define CFC1_BASE_15   0x33c
#define CFC1_BASE_16   0x340
#define CFC1_BASE_17   0x344
#define CFC1_BASE_18   0x348
#define CFC1_BASE_19   0x34c
#define CFC1_BASE_20   0x350
#define CFC1_BASE_21   0x354
#define CFC1_BASE_22   0x358
#define CFC1_BASE_23   0x35c
#define CFC1_BASE_24   0x360
#define CFC1_BASE_25   0x364
#define CFC1_BASE_26   0x368
#define CFC1_BASE_27   0x36c
#define CFC1_BASE_28   0x370
#define CFC1_BASE_29   0x374
#define CFC1_BASE_30   0x378
#define CFC1_BASE_31   0x37c
#define CFC1_BASE_32   0x380
#define CFC1_BASE_33   0x384
#define CFC1_BASE_34   0x388
#define CFC1_BASE_35   0x38c
#define CFC1_BASE_36   0x390
#define CFC1_BASE_37   0x394
#define CFC1_BASE_38   0x398
#define CFC1_BASE_39   0x39c
#define CFC1_BASE_40   0x3a0
#define CFC1_BASE_41   0x3a4
#define CFC1_BASE_42   0x3a8
#define CFC1_BASE_43   0x3ac
#define CFC1_BASE_44   0x3b0
#define CFC1_BASE_45   0x3b4
#define CFC1_BASE_46   0x3b8
#define CFC1_BASE_47   0x3bc
#define CFC1_BASE_48   0x3c0
#define CFC1_BASE_49   0x3c4
#define CFC1_BASE_50   0x3c8
#define CFC1_BASE_51   0x3cc
#define CFC1_BASE_52   0x3d0
#define CFC1_BASE_53   0x3d4
#define CFC1_BASE_54   0x3d8
#define CFC1_BASE_55   0x3dc
#define CFC1_BASE_56   0x3e0
#define CFC1_BASE_57   0x3e4
#define CFC1_BASE_58   0x3e8
#define CFC1_BASE_59   0x3ec
#define CFC1_BASE_60   0x3f0
#define CFC1_BASE_61   0x3f4
#define CFC1_BASE_62   0x3f8
#define CFC1_BASE_63   0x3fc
#define CFC1_BASE_64   0x400
#define CFC1_BASE_65   0x404
#define CFC1_BASE_66   0x408
#define CFC1_BASE_67   0x40c
#define CFC1_BASE_68   0x410
#define CFC1_BASE_69   0x414
#define CFC1_BASE_70   0x418
#define CFC1_BASE_71   0x41c
#define CFC1_BASE_72   0x420
#define CFC1_BASE_73   0x424
#define CFC1_BASE_74   0x428
#define CFC1_BASE_75   0x42c
#define CFC1_BASE_76   0x430
#define CFC1_BASE_77   0x434
#define CFC1_BASE_78   0x438
#define CFC1_BASE_79   0x43c
#define CFC1_BASE_80   0x440
#define CFC1_BASE_81   0x444
#define CFC1_BASE_82   0x448
#define CFC1_BASE_83   0x44c
#define CFC1_BASE_84   0x450
#define CFC1_BASE_85   0x454
#define CFC1_BASE_86   0x458
#define CFC1_BASE_87   0x45c
#define CFC1_BASE_88   0x460
#define CFC1_BASE_89   0x464
#define CFC1_BASE_90   0x468
#define CFC1_BASE_91   0x46c
#define CFC1_BASE_92   0x470
#define CFC1_BASE_93   0x474
#define CFC1_BASE_94   0x478
#define CFC1_BASE_95   0x47c
#define CFC1_BASE_96   0x480
#define CFC1_BASE_97   0x484
#define CFC1_BASE_98   0x488
#define CFC1_BASE_99   0x48c
#define CFC1_BASE_100  0x490
#define CFC1_BASE_101  0x494
#define CFC1_BASE_102  0x498
#define CFC1_BASE_103  0x49c
#define CFC1_BASE_104  0x4a0
#define CFC1_BASE_105  0x4a4
#define CFC1_BASE_106  0x4a8
#define CFC1_BASE_107  0x4ac
#define CFC1_BASE_108  0x4b0
#define CFC1_BASE_109  0x4b4
#define CFC1_BASE_110  0x4b8
#define CFC1_BASE_111  0x4bc
#define CFC1_BASE_112  0x4c0
#define CFC1_BASE_113  0x4c4
#define CFC1_BASE_114  0x4c8
#define CFC1_BASE_115  0x4cc
#define CFC1_BASE_116  0x4d0
#define CFC1_BASE_117  0x4d4
#define CFC1_BASE_118  0x4d8
#define CFC1_BASE_119  0x4dc
#define CFC1_BASE_120  0x4e0
#define CFC1_BASE_121  0x4e4
#define CFC1_BASE_122  0x4e8
#define CFC1_BASE_123  0x4ec
#define CFC1_BASE_124  0x4f0
#define CFC1_BASE_125  0x4f4
#define CFC1_BASE_126  0x4f8
#define CFC1_BASE_127  0x4fc

#define NUB_TPAC_CFC1_108(base)          base + 0x00
#define NUB_TPAC_CFC1_108_VC_AFC_OST_TGT_108_SHIFT 0
#define NUB_TPAC_CFC1_108_VC_AFC_OST_TGT_108_MASK  0x000003ff

#define TRANSM_RD_FILTER9_BASE_0  0xcc0
#define TRANSM_RD_FILTER9_BASE_1  0xcc4
#define TRANSM_RD_FILTER9_BASE_2  0xcc8
#define TRANSM_RD_FILTER9_BASE_3  0xccc
#define TRANSM_RD_FILTER9_BASE_4  0xcd0
#define TRANSM_RD_FILTER9_BASE_5  0xcd4
#define TRANSM_RD_FILTER9_BASE_6  0xcd8
#define TRANSM_RD_FILTER9_BASE_7  0xcdc

#define NUB_TPAC_TRANSM_RD_FILTER9_3(base)          base + 0x00

#define TRANSM_WR_FILTER1_BASE_0  0xf10
#define TRANSM_WR_FILTER1_BASE_1  0xf14
#define TRANSM_WR_FILTER1_BASE_2  0xf18
#define TRANSM_WR_FILTER1_BASE_3  0xf1c

#define NUB_TPAC_TRANSM_WR_FILTER1(base)          base + 0x00

#define TRANSM_RD_FILTER16_BASE_0  0xd40
#define TRANSM_RD_FILTER16_BASE_1  0xd44
#define TRANSM_RD_FILTER16_BASE_2  0xd48
#define TRANSM_RD_FILTER16_BASE_3  0xd4c

#define NUB_TPAC_TRANSM_RD_FILTER16(base)          base + 0x00

#define TRANSM_WR_FILTER14_BASE_0  0x1020
#define TRANSM_WR_FILTER14_BASE_1  0x1024
#define TRANSM_WR_FILTER14_BASE_2  0x1028
#define TRANSM_WR_FILTER14_BASE_3  0x102c

#define NUB_TPAC_TRANSM_WR_FILTER14(base)          base + 0x00

#define TRANSM_WR_FILTER17_BASE_0  0x1050
#define TRANSM_WR_FILTER17_BASE_1  0x1054
#define TRANSM_WR_FILTER17_BASE_2  0x1058
#define TRANSM_WR_FILTER17_BASE_3  0x105c

#define NUB_TPAC_TRANSM_WR_FILTER17(base)          base + 0x00

#define ERR13_14_BASE_0  0x734
#define ERR13_14_BASE_1  0x738

#define NUB_TPAC_ERR13_14(base)          base + 0x00

#define TRANSM_RD_FILTER11_BASE_0  0xcf0
#define TRANSM_RD_FILTER11_BASE_1  0xcf4
#define TRANSM_RD_FILTER11_BASE_2  0xcf8
#define TRANSM_RD_FILTER11_BASE_3  0xcfc

#define NUB_TPAC_TRANSM_RD_FILTER11(base)          base + 0x00

#define TRANSM_RD_FILTER0_BASE_0  0xc00
#define TRANSM_RD_FILTER0_BASE_1  0xc04
#define TRANSM_RD_FILTER0_BASE_2  0xc08
#define TRANSM_RD_FILTER0_BASE_3  0xc0c

#define NUB_TPAC_TRANSM_RD_FILTER0(base)          base + 0x00

#define DFX9_BASE_0  0x630
#define DFX9_BASE_1  0x634
#define DFX9_BASE_2  0x638
#define DFX9_BASE_3  0x63c

#define NUB_TPAC_DFX9(base)          base + 0x00

#define CFC3_BASE_0  0x520
#define CFC3_BASE_1  0x524
#define CFC3_BASE_2  0x528
#define CFC3_BASE_3  0x52c
#define CFC3_BASE_4  0x530
#define CFC3_BASE_5  0x534
#define CFC3_BASE_6  0x538
#define CFC3_BASE_7  0x53c

#define NUB_TPAC_CFC3_7(base)          base + 0x00
#define NUB_TPAC_CFC3_7_VC_SFC_OST_TGT_7_SHIFT 0
#define NUB_TPAC_CFC3_7_VC_SFC_OST_TGT_7_MASK  0x000003ff

#define TRANSM_RD_FILTER17_BASE_0  0xd50
#define TRANSM_RD_FILTER17_BASE_1  0xd54
#define TRANSM_RD_FILTER17_BASE_2  0xd58
#define TRANSM_RD_FILTER17_BASE_3  0xd5c

#define NUB_TPAC_TRANSM_RD_FILTER17(base)          base + 0x00

#define TRANSM_RD_CFG0_BASE_0  0xd60
#define TRANSM_RD_CFG0_BASE_1  0xd64
#define TRANSM_RD_CFG0_BASE_2  0xd68
#define TRANSM_RD_CFG0_BASE_3  0xd6c
#define TRANSM_RD_CFG0_BASE_4  0xd70

#define NUB_TPAC_TRANSM_RD_CFG0_4(base)          base + 0x00

#define TRANSM_WR_FILTER8_BASE_0  0xfa0
#define TRANSM_WR_FILTER8_BASE_1  0xfa4
#define TRANSM_WR_FILTER8_BASE_2  0xfa8
#define TRANSM_WR_FILTER8_BASE_3  0xfac
#define TRANSM_WR_FILTER8_BASE_4  0xfb0
#define TRANSM_WR_FILTER8_BASE_5  0xfb4
#define TRANSM_WR_FILTER8_BASE_6  0xfb8
#define TRANSM_WR_FILTER8_BASE_7  0xfbc

#define NUB_TPAC_TRANSM_WR_FILTER8_3(base)          base + 0x00

#define PERF9_BASE_0    0x9a0
#define PERF9_BASE_1    0x9a4
#define PERF9_BASE_2    0x9a8
#define PERF9_BASE_3    0x9ac
#define PERF9_BASE_4    0x9b0
#define PERF9_BASE_5    0x9b4
#define PERF9_BASE_6    0x9b8
#define PERF9_BASE_7    0x9bc
#define PERF9_BASE_8    0x9c0
#define PERF9_BASE_9    0x9c4
#define PERF9_BASE_10   0x9c8
#define PERF9_BASE_11   0x9cc
#define PERF9_BASE_12   0x9d0
#define PERF9_BASE_13   0x9d4
#define PERF9_BASE_14   0x9d8
#define PERF9_BASE_15   0x9dc
#define PERF9_BASE_16   0x9e0
#define PERF9_BASE_17   0x9e4
#define PERF9_BASE_18   0x9e8
#define PERF9_BASE_19   0x9ec
#define PERF9_BASE_20   0x9f0
#define PERF9_BASE_21   0x9f4
#define PERF9_BASE_22   0x9f8
#define PERF9_BASE_23   0x9fc
#define PERF9_BASE_24   0xa00
#define PERF9_BASE_25   0xa04
#define PERF9_BASE_26   0xa08
#define PERF9_BASE_27   0xa0c
#define PERF9_BASE_28   0xa10
#define PERF9_BASE_29   0xa14
#define PERF9_BASE_30   0xa18
#define PERF9_BASE_31   0xa1c
#define PERF9_BASE_32   0xa20
#define PERF9_BASE_33   0xa24
#define PERF9_BASE_34   0xa28
#define PERF9_BASE_35   0xa2c
#define PERF9_BASE_36   0xa30
#define PERF9_BASE_37   0xa34
#define PERF9_BASE_38   0xa38
#define PERF9_BASE_39   0xa3c
#define PERF9_BASE_40   0xa40
#define PERF9_BASE_41   0xa44
#define PERF9_BASE_42   0xa48
#define PERF9_BASE_43   0xa4c
#define PERF9_BASE_44   0xa50
#define PERF9_BASE_45   0xa54
#define PERF9_BASE_46   0xa58
#define PERF9_BASE_47   0xa5c
#define PERF9_BASE_48   0xa60
#define PERF9_BASE_49   0xa64
#define PERF9_BASE_50   0xa68
#define PERF9_BASE_51   0xa6c
#define PERF9_BASE_52   0xa70
#define PERF9_BASE_53   0xa74
#define PERF9_BASE_54   0xa78
#define PERF9_BASE_55   0xa7c
#define PERF9_BASE_56   0xa80
#define PERF9_BASE_57   0xa84
#define PERF9_BASE_58   0xa88
#define PERF9_BASE_59   0xa8c
#define PERF9_BASE_60   0xa90
#define PERF9_BASE_61   0xa94
#define PERF9_BASE_62   0xa98
#define PERF9_BASE_63   0xa9c
#define PERF9_BASE_64   0xaa0
#define PERF9_BASE_65   0xaa4
#define PERF9_BASE_66   0xaa8
#define PERF9_BASE_67   0xaac
#define PERF9_BASE_68   0xab0
#define PERF9_BASE_69   0xab4
#define PERF9_BASE_70   0xab8
#define PERF9_BASE_71   0xabc
#define PERF9_BASE_72   0xac0
#define PERF9_BASE_73   0xac4
#define PERF9_BASE_74   0xac8
#define PERF9_BASE_75   0xacc
#define PERF9_BASE_76   0xad0
#define PERF9_BASE_77   0xad4
#define PERF9_BASE_78   0xad8
#define PERF9_BASE_79   0xadc
#define PERF9_BASE_80   0xae0
#define PERF9_BASE_81   0xae4
#define PERF9_BASE_82   0xae8
#define PERF9_BASE_83   0xaec
#define PERF9_BASE_84   0xaf0
#define PERF9_BASE_85   0xaf4
#define PERF9_BASE_86   0xaf8
#define PERF9_BASE_87   0xafc
#define PERF9_BASE_88   0xb00
#define PERF9_BASE_89   0xb04
#define PERF9_BASE_90   0xb08
#define PERF9_BASE_91   0xb0c
#define PERF9_BASE_92   0xb10
#define PERF9_BASE_93   0xb14
#define PERF9_BASE_94   0xb18
#define PERF9_BASE_95   0xb1c
#define PERF9_BASE_96   0xb20
#define PERF9_BASE_97   0xb24
#define PERF9_BASE_98   0xb28
#define PERF9_BASE_99   0xb2c
#define PERF9_BASE_100  0xb30
#define PERF9_BASE_101  0xb34
#define PERF9_BASE_102  0xb38
#define PERF9_BASE_103  0xb3c
#define PERF9_BASE_104  0xb40
#define PERF9_BASE_105  0xb44
#define PERF9_BASE_106  0xb48
#define PERF9_BASE_107  0xb4c
#define PERF9_BASE_108  0xb50
#define PERF9_BASE_109  0xb54
#define PERF9_BASE_110  0xb58
#define PERF9_BASE_111  0xb5c
#define PERF9_BASE_112  0xb60
#define PERF9_BASE_113  0xb64
#define PERF9_BASE_114  0xb68
#define PERF9_BASE_115  0xb6c
#define PERF9_BASE_116  0xb70
#define PERF9_BASE_117  0xb74
#define PERF9_BASE_118  0xb78
#define PERF9_BASE_119  0xb7c
#define PERF9_BASE_120  0xb80
#define PERF9_BASE_121  0xb84
#define PERF9_BASE_122  0xb88
#define PERF9_BASE_123  0xb8c
#define PERF9_BASE_124  0xb90
#define PERF9_BASE_125  0xb94
#define PERF9_BASE_126  0xb98
#define PERF9_BASE_127  0xb9c

#define NUB_TPAC_PERF9_44(base)          base + 0x00

#define TRANSM_WR_FILTER16_BASE_0  0x1040
#define TRANSM_WR_FILTER16_BASE_1  0x1044
#define TRANSM_WR_FILTER16_BASE_2  0x1048
#define TRANSM_WR_FILTER16_BASE_3  0x104c

#define NUB_TPAC_TRANSM_WR_FILTER16(base)          base + 0x00

#define TRANSM_RD_FILTER4_BASE_0  0xc40
#define TRANSM_RD_FILTER4_BASE_1  0xc44
#define TRANSM_RD_FILTER4_BASE_2  0xc48
#define TRANSM_RD_FILTER4_BASE_3  0xc4c

#define NUB_TPAC_TRANSM_RD_FILTER4(base)          base + 0x00

#define TRANSM_WR_FILTER3_BASE_0  0xf30
#define TRANSM_WR_FILTER3_BASE_1  0xf34
#define TRANSM_WR_FILTER3_BASE_2  0xf38
#define TRANSM_WR_FILTER3_BASE_3  0xf3c

#define NUB_TPAC_TRANSM_WR_FILTER3(base)          base + 0x00

#define TRANSM_WR_FILTER13_BASE_0  0x1010
#define TRANSM_WR_FILTER13_BASE_1  0x1014
#define TRANSM_WR_FILTER13_BASE_2  0x1018
#define TRANSM_WR_FILTER13_BASE_3  0x101c

#define NUB_TPAC_TRANSM_WR_FILTER13(base)          base + 0x00

#define TRANSM_RD_FILTER8_BASE_0  0xca0
#define TRANSM_RD_FILTER8_BASE_1  0xca4
#define TRANSM_RD_FILTER8_BASE_2  0xca8
#define TRANSM_RD_FILTER8_BASE_3  0xcac
#define TRANSM_RD_FILTER8_BASE_4  0xcb0
#define TRANSM_RD_FILTER8_BASE_5  0xcb4
#define TRANSM_RD_FILTER8_BASE_6  0xcb8
#define TRANSM_RD_FILTER8_BASE_7  0xcbc

#define NUB_TPAC_TRANSM_RD_FILTER8_3(base)          base + 0x00

#define TRANSM_WR_CFG1_BASE_0  0x1074
#define TRANSM_WR_CFG1_BASE_1  0x1078
#define TRANSM_WR_CFG1_BASE_2  0x107c
#define TRANSM_WR_CFG1_BASE_3  0x1080
#define TRANSM_WR_CFG1_BASE_4  0x1084
#define TRANSM_WR_CFG1_BASE_5  0x1088
#define TRANSM_WR_CFG1_BASE_6  0x108c
#define TRANSM_WR_CFG1_BASE_7  0x1090
#define TRANSM_WR_CFG1_BASE_8  0x1094
#define TRANSM_WR_CFG1_BASE_9  0x1098

#define NUB_TPAC_TRANSM_WR_CFG1_8(base)          base + 0x00

#define TRANSM_RD_STS_BASE_0  0xe00
#define TRANSM_RD_STS_BASE_1  0xe04
#define TRANSM_RD_STS_BASE_2  0xe08
#define TRANSM_RD_STS_BASE_3  0xe0c
#define TRANSM_RD_STS_BASE_4  0xe10
#define TRANSM_RD_STS_BASE_5  0xe14
#define TRANSM_RD_STS_BASE_6  0xe18
#define TRANSM_RD_STS_BASE_7  0xe1c
#define TRANSM_RD_STS_BASE_8  0xe20
#define TRANSM_RD_STS_BASE_9  0xe24

#define NUB_TPAC_TRANSM_RD_STS(base)          base + 0x00

#define ADFX3_BASE_0  0x12e0
#define ADFX3_BASE_1  0x12e4
#define ADFX3_BASE_2  0x12e8
#define ADFX3_BASE_3  0x12ec
#define ADFX3_BASE_4  0x12f0
#define ADFX3_BASE_5  0x12f4
#define ADFX3_BASE_6  0x12f8
#define ADFX3_BASE_7  0x12fc

#define NUB_TPAC_ADFX3_1(base)          base + 0x00

#define TRANSM_RD_FILTER13_BASE_0  0xd10
#define TRANSM_RD_FILTER13_BASE_1  0xd14
#define TRANSM_RD_FILTER13_BASE_2  0xd18
#define TRANSM_RD_FILTER13_BASE_3  0xd1c

#define NUB_TPAC_TRANSM_RD_FILTER13(base)          base + 0x00

#define DFX12_BASE_0  0x690
#define DFX12_BASE_1  0x694
#define DFX12_BASE_2  0x698
#define DFX12_BASE_3  0x69c

#define NUB_TPAC_DFX12(base)          base + 0x00

#define TRANSM_WR_FILTER0_BASE_0  0xf00
#define TRANSM_WR_FILTER0_BASE_1  0xf04
#define TRANSM_WR_FILTER0_BASE_2  0xf08
#define TRANSM_WR_FILTER0_BASE_3  0xf0c

#define NUB_TPAC_TRANSM_WR_FILTER0(base)          base + 0x00

#define TRANSM_RD_FILTER12_BASE_0  0xd00
#define TRANSM_RD_FILTER12_BASE_1  0xd04
#define TRANSM_RD_FILTER12_BASE_2  0xd08
#define TRANSM_RD_FILTER12_BASE_3  0xd0c

#define NUB_TPAC_TRANSM_RD_FILTER12(base)          base + 0x00

#define TRANSM_WR_FILTER12_BASE_0  0x1000
#define TRANSM_WR_FILTER12_BASE_1  0x1004
#define TRANSM_WR_FILTER12_BASE_2  0x1008
#define TRANSM_WR_FILTER12_BASE_3  0x100c

#define NUB_TPAC_TRANSM_WR_FILTER12(base)          base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} nub_tpac_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vcc_req_ckg_byp   :  1;
        unsigned int vcc_rsp_ckg_byp   :  1;
        unsigned int pcq_ckg_byp       :  1;
        unsigned int pct_ckg_byp       :  1;
        unsigned int wdb_ckg_byp       :  1;
        unsigned int rsp_ckg_byp       :  1;
        unsigned int transm_rd_ckg_byp :  1;
        unsigned int transm_wr_ckg_byp :  1;
        unsigned int tmo_ckg_byp       :  1;
        unsigned int reserved_0        : 23;
    } reg;
} nub_tpac_ckg_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vcc_req_ckg_idle_dly_en   :  1;
        unsigned int vcc_rsp_ckg_idle_dly_en   :  1;
        unsigned int pcq_ckg_idle_dly_en       :  1;
        unsigned int pct_ckg_idle_dly_en       :  1;
        unsigned int wdb_ckg_idle_dly_en       :  1;
        unsigned int rsp_ckg_idle_dly_en       :  1;
        unsigned int transm_rd_ckg_idle_dly_en :  1;
        unsigned int transm_wr_ckg_idle_dly_en :  1;
        unsigned int tmo_ckg_idle_dly_en       :  1;
        unsigned int reserved_0                : 23;
    } reg;
} nub_tpac_ckg_dly_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vcc_req_ckg_state   :  1;
        unsigned int vcc_rsp_ckg_state   :  1;
        unsigned int pcq_ckg_state       :  1;
        unsigned int pct_ckg_state       :  1;
        unsigned int wdb_ckg_state       :  1;
        unsigned int rsp_ckg_state       :  1;
        unsigned int transm_rd_ckg_state :  1;
        unsigned int transm_wr_ckg_state :  1;
        unsigned int tmo_ckg_state       :  1;
        unsigned int reserved_0          : 23;
    } reg;
} nub_tpac_ckg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_bps_en                  :  1;
        unsigned int rob_bps_en                  :  1;
        unsigned int rob_saf_en                  :  1;
        unsigned int rty_block_vc_en             :  1;
        unsigned int rty_block_pcq_en            :  1;
        unsigned int cbusy_urglvl_en             :  1;
        unsigned int transm_rd_en                :  1;
        unsigned int transm_rd_waterline_intr_en :  1;
        unsigned int transm_wr_en                :  1;
        unsigned int transm_wr_waterline_intr_en :  1;
        unsigned int rob_fair_alloc_en           :  1;
        unsigned int reserved_0                  : 21;
    } reg;
} nub_tpac_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_sfc_bw_en  :  1;
        unsigned int rd_sfc_ost_en :  1;
        unsigned int wr_sfc_bw_en  :  1;
        unsigned int wr_sfc_ost_en :  1;
        unsigned int reserved_0    : 28;
    } reg;
} nub_tpac_ctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int remap_rqos0 :  4;
        unsigned int remap_rqos1 :  4;
        unsigned int remap_rqos2 :  4;
        unsigned int remap_rqos3 :  4;
        unsigned int remap_rqos4 :  4;
        unsigned int remap_rqos5 :  4;
        unsigned int remap_rqos6 :  4;
        unsigned int remap_rqos7 :  4;
    } reg;
} nub_tpac_lut0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int remap_rqos8  :  4;
        unsigned int remap_rqos9  :  4;
        unsigned int remap_rqos10 :  4;
        unsigned int remap_rqos11 :  4;
        unsigned int remap_rqos12 :  4;
        unsigned int remap_rqos13 :  4;
        unsigned int remap_rqos14 :  4;
        unsigned int remap_rqos15 :  4;
    } reg;
} nub_tpac_lut1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int remap_wqos0 :  4;
        unsigned int remap_wqos1 :  4;
        unsigned int remap_wqos2 :  4;
        unsigned int remap_wqos3 :  4;
        unsigned int remap_wqos4 :  4;
        unsigned int remap_wqos5 :  4;
        unsigned int remap_wqos6 :  4;
        unsigned int remap_wqos7 :  4;
    } reg;
} nub_tpac_lut2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int remap_wqos8  :  4;
        unsigned int remap_wqos9  :  4;
        unsigned int remap_wqos10 :  4;
        unsigned int remap_wqos11 :  4;
        unsigned int remap_wqos12 :  4;
        unsigned int remap_wqos13 :  4;
        unsigned int remap_wqos14 :  4;
        unsigned int remap_wqos15 :  4;
    } reg;
} nub_tpac_lut3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urglvl_cbusy0 :  4;
        unsigned int urglvl_cbusy1 :  4;
        unsigned int urglvl_cbusy2 :  4;
        unsigned int urglvl_cbusy3 :  4;
        unsigned int urglvl_cbusy4 :  4;
        unsigned int urglvl_cbusy5 :  4;
        unsigned int urglvl_cbusy6 :  4;
        unsigned int urglvl_cbusy7 :  4;
    } reg;
} nub_tpac_lut4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urglvl_cbusy8  :  4;
        unsigned int urglvl_cbusy9  :  4;
        unsigned int urglvl_cbusy10 :  4;
        unsigned int urglvl_cbusy11 :  4;
        unsigned int urglvl_cbusy12 :  4;
        unsigned int urglvl_cbusy13 :  4;
        unsigned int urglvl_cbusy14 :  4;
        unsigned int urglvl_cbusy15 :  4;
    } reg;
} nub_tpac_lut5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tc_vc0_rd  :  4;
        unsigned int tc_vc1_rd  :  4;
        unsigned int tc_vc2_rd  :  4;
        unsigned int tc_vc3_rd  :  4;
        unsigned int tc_vc0_wr  :  4;
        unsigned int tc_vc1_wr  :  4;
        unsigned int tc_vc2_wr  :  4;
        unsigned int tc_vc3_wr  :  4;
    } reg;
} nub_tpac_lut6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_en     :  1;
        unsigned int dfx_pcq_rd :  1;
        unsigned int dfx_pct_rd :  1;
        unsigned int dfx_rsp_rd :  1;
        unsigned int reserved_0 : 28;
    } reg;
} nub_tpac_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pcq_raddr : 32;
    } reg;
} nub_tpac_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_raddr : 32;
    } reg;
} nub_tpac_dfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_rsp_raddr : 32;
    } reg;
} nub_tpac_dfx5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_tgtid : 32;
    } reg;
} nub_tpac_err0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_srcid : 32;
    } reg;
} nub_tpac_err1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_txnid : 32;
    } reg;
} nub_tpac_err2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_opc : 32;
    } reg;
} nub_tpac_err3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_sts : 32;
    } reg;
} nub_tpac_err4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_tsize : 32;
    } reg;
} nub_tpac_err5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_mmidx : 32;
    } reg;
} nub_tpac_err8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_sf : 32;
    } reg;
} nub_tpac_err9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_mattr : 32;
    } reg;
} nub_tpac_err10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_excl : 32;
    } reg;
} nub_tpac_err11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_exclid : 32;
    } reg;
} nub_tpac_err12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_tgtid : 32;
    } reg;
} nub_tpac_err15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_srcid : 32;
    } reg;
} nub_tpac_err16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_txnid : 32;
    } reg;
} nub_tpac_err17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_opc : 32;
    } reg;
} nub_tpac_err18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_resperr : 32;
    } reg;
} nub_tpac_err19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_rd_afc_cycle_cnt_clr : 16;
        unsigned int vc0_wr_afc_cycle_cnt_clr : 16;
    } reg;
} nub_tpac_perf0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_rd_afc_cycle_cnt_clr : 16;
        unsigned int vc1_wr_afc_cycle_cnt_clr : 16;
    } reg;
} nub_tpac_perf1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_rd_afc_cycle_cnt_clr : 16;
        unsigned int vc2_wr_afc_cycle_cnt_clr : 16;
    } reg;
} nub_tpac_perf2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_rd_afc_cycle_cnt_clr : 16;
        unsigned int vc3_wr_afc_cycle_cnt_clr : 16;
    } reg;
} nub_tpac_perf3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_rd_afc_qos_cnt_clr : 16;
        unsigned int vc0_wr_afc_qos_cnt_clr : 16;
    } reg;
} nub_tpac_perf4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_rd_afc_qos_cnt_clr : 16;
        unsigned int vc1_wr_afc_qos_cnt_clr : 16;
    } reg;
} nub_tpac_perf5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_rd_afc_qos_cnt_clr : 16;
        unsigned int vc2_wr_afc_qos_cnt_clr : 16;
    } reg;
} nub_tpac_perf6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_rd_afc_qos_cnt_clr : 16;
        unsigned int vc3_wr_afc_qos_cnt_clr : 16;
    } reg;
} nub_tpac_perf7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_rd_afc_qos_cnt_en   :  1;
        unsigned int vc0_wr_afc_qos_cnt_en   :  1;
        unsigned int vc1_rd_afc_qos_cnt_en   :  1;
        unsigned int vc1_wr_afc_qos_cnt_en   :  1;
        unsigned int vc2_rd_afc_qos_cnt_en   :  1;
        unsigned int vc2_wr_afc_qos_cnt_en   :  1;
        unsigned int vc3_rd_afc_qos_cnt_en   :  1;
        unsigned int vc3_wr_afc_qos_cnt_en   :  1;
        unsigned int vc0_rd_afc_cycle_cnt_en :  1;
        unsigned int vc0_wr_afc_cycle_cnt_en :  1;
        unsigned int vc1_rd_afc_cycle_cnt_en :  1;
        unsigned int vc1_wr_afc_cycle_cnt_en :  1;
        unsigned int vc2_rd_afc_cycle_cnt_en :  1;
        unsigned int vc2_wr_afc_cycle_cnt_en :  1;
        unsigned int vc3_rd_afc_cycle_cnt_en :  1;
        unsigned int vc3_wr_afc_cycle_cnt_en :  1;
        unsigned int reserved_0              : 16;
    } reg;
} nub_tpac_perf10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_mode         :  1;
        unsigned int reserved_0             :  7;
        unsigned int transm_rd_scalar       :  4;
        unsigned int reserved_1             :  4;
        unsigned int transm_rd_counter_link :  1;
        unsigned int reserved_2             : 15;
    } reg;
} nub_tpac_transm_rd_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_mode         :  1;
        unsigned int reserved_0             :  7;
        unsigned int transm_wr_scalar       :  4;
        unsigned int reserved_1             :  4;
        unsigned int transm_wr_counter_link :  1;
        unsigned int reserved_2             : 15;
    } reg;
} nub_tpac_transm_wr_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_cmd_vld  :  8;
        unsigned int rx_data_vld :  4;
        unsigned int reserved_0  : 20;
    } reg;
} nub_tpac_vcc_req_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_afc_block_n :  8;
        unsigned int vc_sfc_block_n :  8;
        unsigned int vc_tfc_block_n :  8;
        unsigned int rw_cmd_vld     :  2;
        unsigned int rw_sfc_block_n :  2;
        unsigned int vc_fifo_empty  :  1;
        unsigned int vc_fifo_full   :  1;
        unsigned int nreq_cmd_vld   :  1;
        unsigned int nreq_data_vld  :  1;
    } reg;
} nub_tpac_vcc_req_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_idle0  : 32;
    } reg;
} nub_tpac_pcq_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_idle1  : 32;
    } reg;
} nub_tpac_pcq_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_in_ord0 : 32;
    } reg;
} nub_tpac_pcq_dfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_in_ord1 : 32;
    } reg;
} nub_tpac_pcq_dfx3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_need_grt0 : 32;
    } reg;
} nub_tpac_pcq_dfx4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_need_grt1 : 32;
    } reg;
} nub_tpac_pcq_dfx5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_fsttry0 : 32;
    } reg;
} nub_tpac_pcq_dfx6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_fsttry1 : 32;
    } reg;
} nub_tpac_pcq_dfx7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_retry0 : 32;
    } reg;
} nub_tpac_pcq_dfx8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_retry1 : 32;
    } reg;
} nub_tpac_pcq_dfx9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rty_block_pcq_n0 : 32;
    } reg;
} nub_tpac_pcq_dfx10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rty_block_pcq_n1 : 32;
    } reg;
} nub_tpac_pcq_dfx11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_vc_urgent     :  4;
        unsigned int rtygrt_fifo_empty :  1;
        unsigned int rtygrt_fifo_full  :  1;
        unsigned int reserved_0        : 26;
    } reg;
} nub_tpac_pcq_dfx12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_idle0  : 32;
    } reg;
} nub_tpac_pct_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_idle1  : 32;
    } reg;
} nub_tpac_pct_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_idle2  : 32;
    } reg;
} nub_tpac_pct_dfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_idle3  : 32;
    } reg;
} nub_tpac_pct_dfx3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_in_ord0 : 32;
    } reg;
} nub_tpac_pct_dfx4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_in_ord1 : 32;
    } reg;
} nub_tpac_pct_dfx5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_in_ord2 : 32;
    } reg;
} nub_tpac_pct_dfx6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_in_ord3 : 32;
    } reg;
} nub_tpac_pct_dfx7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_lock0  : 32;
    } reg;
} nub_tpac_pct_dfx8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_lock1  : 32;
    } reg;
} nub_tpac_pct_dfx9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_lock2  : 32;
    } reg;
} nub_tpac_pct_dfx10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_lock3  : 32;
    } reg;
} nub_tpac_pct_dfx11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pct_vc_urgent :  4;
        unsigned int reserved_0    : 28;
    } reg;
} nub_tpac_pct_dfx12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdb_idle   : 32;
    } reg;
} nub_tpac_wdb_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdb_req    : 32;
    } reg;
} nub_tpac_wdb_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdb_vc_urgent       :  4;
        unsigned int cmd_addr_fifo_empty :  1;
        unsigned int cmd_addr_fifo_full  :  1;
        unsigned int reserved_0          : 26;
    } reg;
} nub_tpac_wdb_dfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ord_done0  : 32;
    } reg;
} nub_tpac_rsp_dfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ord_done1  : 32;
    } reg;
} nub_tpac_rsp_dfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ord_done2  : 32;
    } reg;
} nub_tpac_rsp_dfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ord_done3  : 32;
    } reg;
} nub_tpac_rsp_dfx3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int comp_done0 : 32;
    } reg;
} nub_tpac_rsp_dfx4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int comp_done1 : 32;
    } reg;
} nub_tpac_rsp_dfx5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int comp_done2 : 32;
    } reg;
} nub_tpac_rsp_dfx6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int comp_done3 : 32;
    } reg;
} nub_tpac_rsp_dfx7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txn_alloc_rob0 : 32;
    } reg;
} nub_tpac_rsp_dfx8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txn_alloc_rob1 : 32;
    } reg;
} nub_tpac_rsp_dfx9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txn_alloc_rob2 : 32;
    } reg;
} nub_tpac_rsp_dfx10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txn_alloc_rob3 : 32;
    } reg;
} nub_tpac_rsp_dfx11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsp_rcnt_vld0 : 32;
    } reg;
} nub_tpac_rsp_dfx12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsp_rcnt_vld1 : 32;
    } reg;
} nub_tpac_rsp_dfx13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsp_rcnt_vld2 : 32;
    } reg;
} nub_tpac_rsp_dfx14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsp_rcnt_vld3 : 32;
    } reg;
} nub_tpac_rsp_dfx15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rob_idle0  : 32;
    } reg;
} nub_tpac_rsp_dfx20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rob_idle1  : 32;
    } reg;
} nub_tpac_rsp_dfx21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rob_idle2  : 32;
    } reg;
} nub_tpac_rsp_dfx22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rob_idle3  : 32;
    } reg;
} nub_tpac_rsp_dfx23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_rreq_err_single_raw     :  1;
        unsigned int nup_wreq_err_hop_raw        :  1;
        unsigned int nup_wreq_err_not_enough_raw :  1;
        unsigned int nup_wreq_err_overflow_raw   :  1;
        unsigned int cup_crsp_err_single_raw     :  1;
        unsigned int cup_crsp_err_txnid_raw      :  1;
        unsigned int cup_rdat_err_hop_raw        :  1;
        unsigned int cup_rdat_err_overflow_raw   :  1;
        unsigned int cup_rdat_err_opc_raw        :  1;
        unsigned int cup_rdat_err_txnid_raw      :  1;
        unsigned int pct_timeout_raw             :  1;
        unsigned int reserved_0                  : 21;
    } reg;
} nub_tpac_intr_err_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_rreq_err_single_raw     :  1;
        unsigned int nup_wreq_err_hop_raw        :  1;
        unsigned int nup_wreq_err_not_enough_raw :  1;
        unsigned int nup_wreq_err_overflow_raw   :  1;
        unsigned int cup_crsp_err_single_raw     :  1;
        unsigned int cup_crsp_err_txnid_raw      :  1;
        unsigned int cup_rdat_err_hop_raw        :  1;
        unsigned int cup_rdat_err_overflow_raw   :  1;
        unsigned int cup_rdat_err_opc_raw        :  1;
        unsigned int cup_rdat_err_txnid_raw      :  1;
        unsigned int pct_timeout_raw             :  1;
        unsigned int reserved_0                  : 21;
    } reg;
} nub_tpac_intr_err_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_rreq_err_single_mask     :  1;
        unsigned int nup_wreq_err_hop_mask        :  1;
        unsigned int nup_wreq_err_not_enough_mask :  1;
        unsigned int nup_wreq_err_overflow_mask   :  1;
        unsigned int cup_crsp_err_single_mask     :  1;
        unsigned int cup_crsp_err_txnid_mask      :  1;
        unsigned int cup_rdat_err_hop_mask        :  1;
        unsigned int cup_rdat_err_overflow_mask   :  1;
        unsigned int cup_rdat_err_opc_mask        :  1;
        unsigned int cup_rdat_err_txnid_mask      :  1;
        unsigned int pct_timeout_mask             :  1;
        unsigned int reserved_0                   : 21;
    } reg;
} nub_tpac_intr_err_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_rreq_err_single_status     :  1;
        unsigned int nup_wreq_err_hop_status        :  1;
        unsigned int nup_wreq_err_not_enough_status :  1;
        unsigned int nup_wreq_err_overflow_status   :  1;
        unsigned int cup_crsp_err_single_status     :  1;
        unsigned int cup_crsp_err_txnid_status      :  1;
        unsigned int cup_rdat_err_hop_status        :  1;
        unsigned int cup_rdat_err_overflow_status   :  1;
        unsigned int cup_rdat_err_opc_status        :  1;
        unsigned int cup_rdat_err_txnid_status      :  1;
        unsigned int pct_timeout_status             :  1;
        unsigned int reserved_0                     : 21;
    } reg;
} nub_tpac_intr_err_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_waterline_overflow_raw :  1;
        unsigned int transm_wr_waterline_overflow_raw :  1;
        unsigned int reserved_0                       : 30;
    } reg;
} nub_tpac_intr_sts_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_waterline_overflow_raw :  1;
        unsigned int transm_wr_waterline_overflow_raw :  1;
        unsigned int reserved_0                       : 30;
    } reg;
} nub_tpac_intr_sts_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_waterline_overflow_mask :  1;
        unsigned int transm_wr_waterline_overflow_mask :  1;
        unsigned int reserved_0                        : 30;
    } reg;
} nub_tpac_intr_sts_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_waterline_overflow_status :  1;
        unsigned int transm_wr_waterline_overflow_status :  1;
        unsigned int reserved_0                          : 30;
    } reg;
} nub_tpac_intr_sts_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_top_ckg_byp :  1;
        unsigned int reserved_0     :  3;
        unsigned int ro_top_ckg_dly :  2;
        unsigned int reserved_1     :  2;
        unsigned int ro_svc_ckg_byp :  4;
        unsigned int ro_svc_ckg_dly :  8;
        unsigned int reserved_2     : 12;
    } reg;
} nub_tpac_acfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wo_top_ckg_byp :  1;
        unsigned int reserved_0     :  3;
        unsigned int wo_top_ckg_dly :  2;
        unsigned int reserved_1     :  2;
        unsigned int wo_svc_ckg_byp :  4;
        unsigned int wo_svc_ckg_dly :  8;
        unsigned int reserved_2     : 12;
    } reg;
} nub_tpac_acfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} nub_tpac_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_rsvdc_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wo_dfx_vc0_bp_req : 32;
    } reg;
} nub_tpac_adfx4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_srcid_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_addr : 32;
    } reg;
} nub_tpac_err6_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_addr_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_tgtid : 32;
    } reg;
} nub_tpac_transm_rd_filter2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_qos_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wo_dfx_vc3_bp_req : 32;
    } reg;
} nub_tpac_adfx7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_lpid : 32;
    } reg;
} nub_tpac_transm_rd_filter10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_sfc_bw_tgt   : 10;
        unsigned int reserved_0      :  2;
        unsigned int vc_sfc_bw_scale :  3;
        unsigned int reserved_1      :  1;
        unsigned int vc_sfc_bw_sat   : 16;
    } reg;
} nub_tpac_cfc2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_opc : 32;
    } reg;
} nub_tpac_transm_wr_filter4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_lpid_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_qos : 32;
    } reg;
} nub_tpac_transm_rd_filter14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dfx_vc0_bp_req : 32;
    } reg;
} nub_tpac_adfx0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_opc_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_event_counter_map : 32;
    } reg;
} nub_tpac_transm_wr_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_addr : 32;
    } reg;
} nub_tpac_transm_wr_filter6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wo_dfx_vc1_bp_req : 32;
    } reg;
} nub_tpac_adfx5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_bin_value : 32;
    } reg;
} nub_tpac_transm_wr_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_tgtid_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_addr : 32;
    } reg;
} nub_tpac_transm_rd_filter6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_afc_bw_en  :  1;
        unsigned int vc_afc_ost_en :  1;
        unsigned int vc_sfc_bw_en  :  1;
        unsigned int vc_sfc_ost_en :  1;
        unsigned int reserved_0    : 28;
    } reg;
} nub_tpac_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_afc_bw_tgt   : 10;
        unsigned int reserved_0      :  2;
        unsigned int vc_afc_bw_scale :  3;
        unsigned int reserved_1      :  1;
        unsigned int vc_afc_bw_sat   : 16;
    } reg;
} nub_tpac_cfc0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_err_rsvdc : 32;
    } reg;
} nub_tpac_err20_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_qos_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_lpid : 32;
    } reg;
} nub_tpac_transm_wr_filter10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rw_sfc_ost_tgt : 10;
        unsigned int reserved_0     : 22;
    } reg;
} nub_tpac_cfc5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_tgtid : 32;
    } reg;
} nub_tpac_transm_wr_filter2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_counter_waterline : 32;
    } reg;
} nub_tpac_transm_rd_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wo_dfx_vc2_bp_req : 32;
    } reg;
} nub_tpac_adfx6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dfx_vc1_bp_req : 32;
    } reg;
} nub_tpac_adfx1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int afc_cycle_cnt : 32;
    } reg;
} nub_tpac_perf8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_addr_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dfx_vc2_bp_req : 32;
    } reg;
} nub_tpac_adfx2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_tfc_en      :  1;
        unsigned int reserved_0     :  7;
        unsigned int vc_tfc_pcq_uwl :  8;
        unsigned int vc_tfc_pct_uwl :  8;
        unsigned int vc_tfc_wdb_uwl :  8;
    } reg;
} nub_tpac_ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0     :  8;
        unsigned int vc_tfc_pcq_dwl :  8;
        unsigned int vc_tfc_pct_dwl :  8;
        unsigned int vc_tfc_wdb_dwl :  8;
    } reg;
} nub_tpac_ctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_opc_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rw_sfc_bw_tgt   : 10;
        unsigned int reserved_0      :  2;
        unsigned int rw_sfc_bw_scale :  3;
        unsigned int reserved_1      :  1;
        unsigned int rw_sfc_bw_sat   : 16;
    } reg;
} nub_tpac_cfc4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pcq_rdata : 32;
    } reg;
} nub_tpac_dfx8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_afc_ost_tgt : 10;
        unsigned int reserved_0     : 22;
    } reg;
} nub_tpac_cfc1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_rsvdc_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_srcid_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_transclass : 32;
    } reg;
} nub_tpac_transm_rd_filter16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_qos : 32;
    } reg;
} nub_tpac_transm_wr_filter14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_transclass_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nup_err_user : 32;
    } reg;
} nub_tpac_err13_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_lpid_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_srcid : 32;
    } reg;
} nub_tpac_transm_rd_filter0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_rdata : 32;
    } reg;
} nub_tpac_dfx9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc_sfc_ost_tgt : 10;
        unsigned int reserved_0     : 22;
    } reg;
} nub_tpac_cfc3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_transclass_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_event_counter_map : 32;
    } reg;
} nub_tpac_transm_rd_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_rsvdc : 32;
    } reg;
} nub_tpac_transm_wr_filter8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int afc_qos_cnt : 32;
    } reg;
} nub_tpac_perf9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_transclass : 32;
    } reg;
} nub_tpac_transm_wr_filter16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_nup_opc : 32;
    } reg;
} nub_tpac_transm_rd_filter4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_tgtid_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_tsize_bitmask : 32;
    } reg;
} nub_tpac_transm_wr_filter13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_rsvdc : 32;
    } reg;
} nub_tpac_transm_rd_filter8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_counter_waterline : 32;
    } reg;
} nub_tpac_transm_wr_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_bin_value : 32;
    } reg;
} nub_tpac_transm_rd_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dfx_vc3_bp_req : 32;
    } reg;
} nub_tpac_adfx3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_tsize_bitmask : 32;
    } reg;
} nub_tpac_transm_rd_filter13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_rsp_rdata : 32;
    } reg;
} nub_tpac_dfx12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_nup_srcid : 32;
    } reg;
} nub_tpac_transm_wr_filter0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_rd_cup_tsize : 32;
    } reg;
} nub_tpac_transm_rd_filter12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transm_wr_cup_tsize : 32;
    } reg;
} nub_tpac_transm_wr_filter12_t;

#endif
