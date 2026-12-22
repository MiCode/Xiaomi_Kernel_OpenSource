/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for csi_sctrl
 *
 */

#ifndef __CSI_SCTRL_REGIF_H__
#define __CSI_SCTRL_REGIF_H__

#define CSI_SCTRL_RX_FRAME_CNT0                                          0x0000
#define CSI_SCTRL_RX_FRAME_CNT0_RX_FRAME_CNT_CLR_SHIFT                                                    0
#define CSI_SCTRL_RX_FRAME_CNT1                                          0x0004
#define CSI_SCTRL_RX_FRAME_CNT2                                          0x0008
#define CSI_SCTRL_RX_FRAME_CNT3                                          0x000c
#define CSI_SCTRL_RX_FRAME_CNT4                                          0x0010
#define CSI_SCTRL_RX_FRAME_CNT5                                          0x0014
#define CSI_SCTRL_RX_FRAME_CNT6                                          0x0018
#define CSI_SCTRL_RX_FRAME_CNT7                                          0x001c
#define CSI_SCTRL_RX_FRAME_CNT8                                          0x0020
#define CSI_SCTRL_RX_FRAME_CNT9                                          0x0024
#define CSI_SCTRL_RX_FRAME_CNT10                                         0x0028
#define CSI_SCTRL_RX_FRAME_CNT11                                         0x002c
#define CSI_SCTRL_RX_FRAME_CNT11_INT_RX_FS_CLR_SHIFT                                                      0
#define CSI_SCTRL_RX_FRAME_CNT12                                         0x0030
#define CSI_SCTRL_RX_FRAME_CNT12_INT_RX_FS_MASK_SHIFT                                                     0
#define CSI_SCTRL_RX_FRAME_CNT12_INT_RX_FS_MASK_MASK                                                      0x0000000f
#define CSI_SCTRL_RX_FRAME_CNT13                                         0x0034
#define CSI_SCTRL_RX_FRAME_CNT13_INT_RX_FE_CLR_SHIFT                                                      0
#define CSI_SCTRL_RX_FRAME_CNT14                                         0x0038
#define CSI_SCTRL_RX_FRAME_CNT14_INT_RX_FE_MASK_SHIFT                                                     0
#define CSI_SCTRL_RX_FRAME_CNT14_INT_RX_FE_MASK_MASK                                                      0x0000000f
#define CSI_SCTRL_RX_FRAME_CNT15                                         0x003c
#define CSI_SCTRL_RX_FRAME_CNT15_INT_RX_FS_ST_SHIFT                                                       0
#define CSI_SCTRL_RX_FRAME_CNT15_INT_RX_FS_ST_MASK                                                        0x0000000f
#define CSI_SCTRL_RX_FRAME_CNT16                                         0x0040
#define CSI_SCTRL_RX_FRAME_CNT16_INT_RX_FE_ST_SHIFT                                                       0
#define CSI_SCTRL_RX_FRAME_CNT16_INT_RX_FE_ST_MASK                                                        0x0000000f
#define CSI_SCTRL_RX_FRAME_CNT17                                         0x0044
#define CSI_SCTRL_RX_FRAME_CNT17_RX_FRAME_CNT_VC0_SHIFT                                                   0
#define CSI_SCTRL_RX_FRAME_CNT17_RX_FRAME_CNT_VC0_MASK                                                    0x0000001f
#define CSI_SCTRL_RX_FRAME_CNT18                                         0x0048
#define CSI_SCTRL_RX_FRAME_CNT18_RX_FRAME_CNT_VC1_SHIFT                                                   0
#define CSI_SCTRL_RX_FRAME_CNT18_RX_FRAME_CNT_VC1_MASK                                                    0x0000001f
#define CSI_SCTRL_RX_FRAME_CNT19                                         0x004c
#define CSI_SCTRL_RX_FRAME_CNT19_RX_FRAME_CNT_VC2_SHIFT                                                   0
#define CSI_SCTRL_RX_FRAME_CNT19_RX_FRAME_CNT_VC2_MASK                                                    0x0000001f
#define CSI_SCTRL_RX_FRAME_CNT20                                         0x0050
#define CSI_SCTRL_RX_FRAME_CNT20_RX_FRAME_CNT_VC3_SHIFT                                                   0
#define CSI_SCTRL_RX_FRAME_CNT20_RX_FRAME_CNT_VC3_MASK                                                    0x0000001f
#define CSI_SCTRL_RX_FRAME_CNT21                                         0x0054
#define CSI_SCTRL_RX_FRAME_CNT21_RX_FRAME_CNT_RD_EN_SHIFT                                                 0
#define CSI_SCTRL_RX_FRAME_CNT21_RX_TIME_STAMP_RD_EN_SHIFT                                                4
#define CSI_SCTRL_RX_FRAME_CNT22                                         0x0058
#define CSI_SCTRL_RX_FRAME_CNT22_INT_RX_FS_SHIFT                                                          0
#define CSI_SCTRL_RX_FRAME_CNT22_INT_RX_FS_MASK                                                           0x00000001
#define CSI_SCTRL_RX_FRAME_CNT22_INT_RX_FE_SHIFT                                                          1
#define CSI_SCTRL_RX_FRAME_CNT22_INT_RX_FE_MASK                                                           0x00000002
#define CSI_SCTRL_CSTS0                                                  0x0100
#define CSI_SCTRL_CSTS0_CSTS_HLTDBG_SHIFT                                                                 0
#define CSI_SCTRL_CSTS0_CSTS_HLTDBG_MASK                                                                  0x00000001
#define CSI_SCTRL_CSTS1                                                  0x0104
#define CSI_SCTRL_CSTS1_CSTS_LOW_FREQ_SEL_SHIFT                                                           0
#define CSI_SCTRL_CSTS1_CSTS_LOW_FREQ_SEL_MASK                                                            0x00000001
#define CSI_SCTRL_CSTS2                                                  0x0108
#define CSI_SCTRL_CSTS2_CSTS_LOW_FREQ_STEP_SHIFT                                                          0
#define CSI_SCTRL_CSTS2_CSTS_LOW_FREQ_STEP_MASK                                                           0x0000ffff
#define CSI_SCTRL_RX_BUF5                                                0x0144
#define CSI_SCTRL_RX_BUF5_RX_BUF_SDI_OUT_PERIOD_SHIFT                                                     0
#define CSI_SCTRL_RX_BUF5_RX_BUF_SDI_OUT_PERIOD_MASK                                                      0x0000000f
#define CSI_SCTRL_RX_BUF6                                                0x0148
#define CSI_SCTRL_RX_BUF6_RX_BUF_SDI_OUT_VLD_CYCLES_SHIFT                                                 0
#define CSI_SCTRL_RX_BUF6_RX_BUF_SDI_OUT_VLD_CYCLES_MASK                                                  0x0000000f
#define CSI_SCTRL_FRAME_CNT_DEBUG0                                       0x014c
#define CSI_SCTRL_FRAME_CNT_DEBUG1                                       0x0150
#define CSI_SCTRL_FRAME_CNT_DEBUG2                                       0x0154
#define CSI_SCTRL_FRAME_CNT_DEBUG3                                       0x0158
#define CSI_SCTRL_FRAME_CNT_DEBUG4                                       0x015c
#define CSI_SCTRL_FRAME_CNT_DEBUG5                                       0x0160
#define CSI_SCTRL_FRAME_CNT_DEBUG6                                       0x0164
#define CSI_SCTRL_FRAME_CNT_DEBUG7                                       0x0168
#define CSI_SCTRL_RX_PHY_BIST_EN                                         0x0200
#define CSI_SCTRL_RX_PHY_BIST_EN_RX_PHY_BIST_EN_SHIFT                                                     0
#define CSI_SCTRL_RX_PHY_BIST_EN_RX_PHY_BIST_EN_MASK                                                      0x00000001
#define CSI_SCTRL_RX_PHY_BIST                                            0x0204
#define CSI_SCTRL_RX_PHY_BIST_RX_PHY_BIST_DONE_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_BIST_RX_PHY_BIST_DONE_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_BIST_RX_PHY_BIST_OK_SHIFT                                                        1
#define CSI_SCTRL_RX_PHY_BIST_RX_PHY_BIST_OK_MASK                                                         0x00000002
#define CSI_SCTRL_RX_PHY_CONT_EN                                         0x0208
#define CSI_SCTRL_RX_PHY_CONT_EN_RX_PHY_CONT_EN_SHIFT                                                     0
#define CSI_SCTRL_RX_PHY_CONT_EN_RX_PHY_CONT_EN_MASK                                                      0x00000001
#define CSI_SCTRL_RX_PHY_CONT_DATA                                       0x020c
#define CSI_SCTRL_RX_PHY_CONT_DATA_RX_PHY_CONT_DATA_SHIFT                                                 0
#define CSI_SCTRL_RX_PHY_CONT_DATA_RX_PHY_CONT_DATA_MASK                                                  0x000007ff
#define CSI_SCTRL_RX_PHY_RES1                                            0x0210
#define CSI_SCTRL_RX_PHY_RES1_RX_PHY_TEST_STOP_CLK_EN_SHIFT                                               0
#define CSI_SCTRL_RX_PHY_RES1_RX_PHY_TEST_STOP_CLK_EN_MASK                                                0x00000001
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN                                      0x0214
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_DCK_SHIFT                                               0
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_DCK_MASK                                                0x00000001
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCETXSTOPMODE_DCK_SHIFT                                      1
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCETXSTOPMODE_DCK_MASK                                       0x00000002
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_DCK_SHIFT                                          2
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_DCK_MASK                                           0x00000004
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_3_SHIFT                                            3
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_3_MASK                                             0x00000008
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_3_SHIFT                                                 4
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_3_MASK                                                  0x00000010
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_2_SHIFT                                            5
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_2_MASK                                             0x00000020
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_2_SHIFT                                                 6
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_2_MASK                                                  0x00000040
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_1_SHIFT                                            7
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_1_MASK                                             0x00000080
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_1_SHIFT                                                 8
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_1_MASK                                                  0x00000100
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_0_SHIFT                                            9
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_FORCERXMODE_0_MASK                                             0x00000200
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_0_SHIFT                                                 10
#define CSI_SCTRL_RX_PHY_CKL_DL0_EN_RX_PHY_ENABLE_0_MASK                                                  0x00000400
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS                                    0x0218
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_ULPSACTIVENOT_0_SHIFT                                        0
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_ULPSACTIVENOT_0_MASK                                         0x00000001
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXSKEWCALHS_0_SHIFT                                          1
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXSKEWCALHS_0_MASK                                           0x00000002
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_ULPSACTIVENOT_DCK_SHIFT                                      2
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_ULPSACTIVENOT_DCK_MASK                                       0x00000004
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXCLKACTIVEHS_DCK_SHIFT                                      3
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXCLKACTIVEHS_DCK_MASK                                       0x00000008
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXCLKACTIVEHS_DCK1_SHIFT                                     4
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXCLKACTIVEHS_DCK1_MASK                                      0x00000010
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXULPSCLKNOT_DCK_SHIFT                                       5
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXULPSCLKNOT_DCK_MASK                                        0x00000020
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXULPSCLKNOT_DCK1_SHIFT                                      6
#define CSI_SCTRL_RX_PHY_CKL_DL0_ULPS_RX_PHY_RXULPSCLKNOT_DCK1_MASK                                       0x00000040
#define CSI_SCTRL_RX_PHY_DL1_ULPS                                        0x021c
#define CSI_SCTRL_RX_PHY_DL1_ULPS_RX_PHY_ULPSACTIVENOT_1_SHIFT                                            0
#define CSI_SCTRL_RX_PHY_DL1_ULPS_RX_PHY_ULPSACTIVENOT_1_MASK                                             0x00000001
#define CSI_SCTRL_RX_PHY_DL1_ULPS_RX_PHY_RXSKEWCALHS_1_SHIFT                                              1
#define CSI_SCTRL_RX_PHY_DL1_ULPS_RX_PHY_RXSKEWCALHS_1_MASK                                               0x00000002
#define CSI_SCTRL_RX_PHY_DL2_ULPS                                        0x0220
#define CSI_SCTRL_RX_PHY_DL2_ULPS_RX_PHY_ULPSACTIVENOT_2_SHIFT                                            0
#define CSI_SCTRL_RX_PHY_DL2_ULPS_RX_PHY_ULPSACTIVENOT_2_MASK                                             0x00000001
#define CSI_SCTRL_RX_PHY_DL2_ULPS_RX_PHY_RXSKEWCALHS_2_SHIFT                                              1
#define CSI_SCTRL_RX_PHY_DL2_ULPS_RX_PHY_RXSKEWCALHS_2_MASK                                               0x00000002
#define CSI_SCTRL_RX_PHY_DL3_ULPS                                        0x0224
#define CSI_SCTRL_RX_PHY_DL3_ULPS_RX_PHY_ULPSACTIVENOT_3_SHIFT                                            0
#define CSI_SCTRL_RX_PHY_DL3_ULPS_RX_PHY_ULPSACTIVENOT_3_MASK                                             0x00000001
#define CSI_SCTRL_RX_PHY_DL3_ULPS_RX_PHY_RXSKEWCALHS_3_SHIFT                                              1
#define CSI_SCTRL_RX_PHY_DL3_ULPS_RX_PHY_RXSKEWCALHS_3_MASK                                               0x00000002
#define CSI_SCTRL_RX_PHY_REDY_STOP                                       0x0228
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_READY_SHIFT                                                     0
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_READY_MASK                                                      0x00000001
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_PARITY_ERROR_SHIFT                                              1
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_PARITY_ERROR_MASK                                               0x00000002
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_DCK_SHIFT                                            2
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_DCK_MASK                                             0x00000004
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_0_SHIFT                                              3
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_0_MASK                                               0x00000008
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_1_SHIFT                                              4
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_1_MASK                                               0x00000010
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_2_SHIFT                                              5
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_2_MASK                                               0x00000020
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_3_SHIFT                                              6
#define CSI_SCTRL_RX_PHY_REDY_STOP_RX_PHY_STOP_STATE_3_MASK                                               0x00000040
#define CSI_SCTRL_RX_PHY_DTB_OUT                                         0x022c
#define CSI_SCTRL_RX_PHY_DTB_OUT_RX_PHY_DEBUG_OUT_SHIFT                                                   0
#define CSI_SCTRL_RX_PHY_DTB_OUT_RX_PHY_DEBUG_OUT_MASK                                                    0x000000ff
#define CSI_SCTRL_RX_PHY_DATAWIDTH                                       0x0230
#define CSI_SCTRL_RX_PHY_DATAWIDTH_RX_PHY_RXDATAWIDTHHS_SHIFT                                             0
#define CSI_SCTRL_RX_PHY_DATAWIDTH_RX_PHY_RXDATAWIDTHHS_MASK                                              0x00000003
#define CSI_SCTRL_RX_PHY_ALTCAL                                          0x0240
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_0_SHIFT                                                  0
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_0_MASK                                                   0x00000001
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_1_SHIFT                                                  1
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_1_MASK                                                   0x00000002
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_2_SHIFT                                                  2
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_2_MASK                                                   0x00000004
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_3_SHIFT                                                  3
#define CSI_SCTRL_RX_PHY_ALTCAL_RXALTERNATECALHS_3_MASK                                                   0x00000008
#define CSI_SCTRL_RX_PHY_RES2                                            0x0244
#define CSI_SCTRL_RX_PHY_RES2_DPHY_RX_CLK_AG_IN_SHIFT                                                     0
#define CSI_SCTRL_RX_PHY_RES2_DPHY_RX_CLK_AG_IN_MASK                                                      0x00000007
#define CSI_SCTRL_RX_PHY_RES3                                            0x0248
#define CSI_SCTRL_RX_PHY_RES3_DPHY_RX_CLK_AG_OUT_SHIFT                                                    0
#define CSI_SCTRL_RX_PHY_RES3_DPHY_RX_CLK_AG_OUT_MASK                                                     0x00000007
#define CSI_SCTRL_RX_PHY_TXESC0                                          0x024c
#define CSI_SCTRL_RX_PHY_TXESC0_TXREQUESTESC_0_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_TXESC0_TXREQUESTESC_0_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_TXESC0_TXLPDTESC_0_SHIFT                                                         1
#define CSI_SCTRL_RX_PHY_TXESC0_TXLPDTESC_0_MASK                                                          0x00000002
#define CSI_SCTRL_RX_PHY_TXESC0_TXULPSEXIT_0_SHIFT                                                        2
#define CSI_SCTRL_RX_PHY_TXESC0_TXULPSEXIT_0_MASK                                                         0x00000004
#define CSI_SCTRL_RX_PHY_TXESC0_TXULPSESC_0_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_TXESC0_TXULPSESC_0_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_TXESC0_TXTRIGGERESC_0_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_TXESC0_TXTRIGGERESC_0_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_TXESC0_TXDATAESC_0_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_TXESC0_TXDATAESC_0_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_TXESC0_TXVALIDESC_0_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_TXESC0_TXVALIDESC_0_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_TXESC0_TURNREQUEST_0_SHIFT                                                       17
#define CSI_SCTRL_RX_PHY_TXESC0_TURNREQUEST_0_MASK                                                        0x00020000
#define CSI_SCTRL_RX_PHY_TXESC0_TURNDISABLE_0_SHIFT                                                       18
#define CSI_SCTRL_RX_PHY_TXESC0_TURNDISABLE_0_MASK                                                        0x00040000
#define CSI_SCTRL_RX_PHY_TXESC0_FORCETXSTOPMODE_0_SHIFT                                                   19
#define CSI_SCTRL_RX_PHY_TXESC0_FORCETXSTOPMODE_0_MASK                                                    0x00080000
#define CSI_SCTRL_RX_PHY_RXESC0                                          0x0250
#define CSI_SCTRL_RX_PHY_RXESC0_TXREADYESC_0_SHIFT                                                        0
#define CSI_SCTRL_RX_PHY_RXESC0_TXREADYESC_0_MASK                                                         0x00000001
#define CSI_SCTRL_RX_PHY_RXESC0_RXCLKESC_0_SHIFT                                                          1
#define CSI_SCTRL_RX_PHY_RXESC0_RXCLKESC_0_MASK                                                           0x00000002
#define CSI_SCTRL_RX_PHY_RXESC0_RXLPDTESC_0_SHIFT                                                         2
#define CSI_SCTRL_RX_PHY_RXESC0_RXLPDTESC_0_MASK                                                          0x00000004
#define CSI_SCTRL_RX_PHY_RXESC0_RXULPSESC_0_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_RXESC0_RXULPSESC_0_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_RXESC0_RXTRIGGERESC_0_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXESC0_RXTRIGGERESC_0_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXESC0_RXDATAESC_0_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_RXESC0_RXDATAESC_0_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_RXESC0_RXVALIDESC_0_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_RXESC0_RXVALIDESC_0_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_RXALP0                                          0x0254
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPNIBBLE0_0_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPNIBBLE0_0_MASK                                                       0x0000000f
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPNIBBLE1_0_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPNIBBLE1_0_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPCODE0_0_SHIFT                                                        8
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPCODE0_0_MASK                                                         0x00000f00
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPCODE1_0_SHIFT                                                        12
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPCODE1_0_MASK                                                         0x0000f000
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPVALIDHS_0_SHIFT                                                      16
#define CSI_SCTRL_RX_PHY_RXALP0_RXALPVALIDHS_0_MASK                                                       0x00030000
#define CSI_SCTRL_RX_PHY_TXESC1                                          0x0258
#define CSI_SCTRL_RX_PHY_TXESC1_TXREQUESTESC_1_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_TXESC1_TXREQUESTESC_1_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_TXESC1_TXLPDTESC_1_SHIFT                                                         1
#define CSI_SCTRL_RX_PHY_TXESC1_TXLPDTESC_1_MASK                                                          0x00000002
#define CSI_SCTRL_RX_PHY_TXESC1_TXULPSEXIT_1_SHIFT                                                        2
#define CSI_SCTRL_RX_PHY_TXESC1_TXULPSEXIT_1_MASK                                                         0x00000004
#define CSI_SCTRL_RX_PHY_TXESC1_TXULPSESC_1_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_TXESC1_TXULPSESC_1_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_TXESC1_TXTRIGGERESC_1_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_TXESC1_TXTRIGGERESC_1_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_TXESC1_TXDATAESC_1_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_TXESC1_TXDATAESC_1_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_TXESC1_TXVALIDESC_1_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_TXESC1_TXVALIDESC_1_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_TXESC1_TURNREQUEST_1_SHIFT                                                       17
#define CSI_SCTRL_RX_PHY_TXESC1_TURNREQUEST_1_MASK                                                        0x00020000
#define CSI_SCTRL_RX_PHY_TXESC1_TURNDISABLE_1_SHIFT                                                       18
#define CSI_SCTRL_RX_PHY_TXESC1_TURNDISABLE_1_MASK                                                        0x00040000
#define CSI_SCTRL_RX_PHY_TXESC1_FORCETXSTOPMODE_1_SHIFT                                                   19
#define CSI_SCTRL_RX_PHY_TXESC1_FORCETXSTOPMODE_1_MASK                                                    0x00080000
#define CSI_SCTRL_RX_PHY_RXESC1                                          0x025c
#define CSI_SCTRL_RX_PHY_RXESC1_TXREADYESC_1_SHIFT                                                        0
#define CSI_SCTRL_RX_PHY_RXESC1_TXREADYESC_1_MASK                                                         0x00000001
#define CSI_SCTRL_RX_PHY_RXESC1_RXCLKESC_1_SHIFT                                                          1
#define CSI_SCTRL_RX_PHY_RXESC1_RXCLKESC_1_MASK                                                           0x00000002
#define CSI_SCTRL_RX_PHY_RXESC1_RXLPDTESC_1_SHIFT                                                         2
#define CSI_SCTRL_RX_PHY_RXESC1_RXLPDTESC_1_MASK                                                          0x00000004
#define CSI_SCTRL_RX_PHY_RXESC1_RXULPSESC_1_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_RXESC1_RXULPSESC_1_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_RXESC1_RXTRIGGERESC_1_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXESC1_RXTRIGGERESC_1_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXESC1_RXDATAESC_1_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_RXESC1_RXDATAESC_1_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_RXESC1_RXVALIDESC_1_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_RXESC1_RXVALIDESC_1_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_RXALP1                                          0x0260
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPNIBBLE0_1_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPNIBBLE0_1_MASK                                                       0x0000000f
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPNIBBLE1_1_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPNIBBLE1_1_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPCODE0_1_SHIFT                                                        8
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPCODE0_1_MASK                                                         0x00000f00
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPCODE1_1_SHIFT                                                        12
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPCODE1_1_MASK                                                         0x0000f000
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPVALIDHS_1_SHIFT                                                      16
#define CSI_SCTRL_RX_PHY_RXALP1_RXALPVALIDHS_1_MASK                                                       0x00030000
#define CSI_SCTRL_RX_PHY_TXESC2                                          0x0264
#define CSI_SCTRL_RX_PHY_TXESC2_TXREQUESTESC_2_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_TXESC2_TXREQUESTESC_2_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_TXESC2_TXLPDTESC_2_SHIFT                                                         1
#define CSI_SCTRL_RX_PHY_TXESC2_TXLPDTESC_2_MASK                                                          0x00000002
#define CSI_SCTRL_RX_PHY_TXESC2_TXULPSEXIT_2_SHIFT                                                        2
#define CSI_SCTRL_RX_PHY_TXESC2_TXULPSEXIT_2_MASK                                                         0x00000004
#define CSI_SCTRL_RX_PHY_TXESC2_TXULPSESC_2_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_TXESC2_TXULPSESC_2_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_TXESC2_TXTRIGGERESC_2_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_TXESC2_TXTRIGGERESC_2_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_TXESC2_TXDATAESC_2_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_TXESC2_TXDATAESC_2_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_TXESC2_TXVALIDESC_2_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_TXESC2_TXVALIDESC_2_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_TXESC2_TURNREQUEST_2_SHIFT                                                       17
#define CSI_SCTRL_RX_PHY_TXESC2_TURNREQUEST_2_MASK                                                        0x00020000
#define CSI_SCTRL_RX_PHY_TXESC2_TURNDISABLE_2_SHIFT                                                       18
#define CSI_SCTRL_RX_PHY_TXESC2_TURNDISABLE_2_MASK                                                        0x00040000
#define CSI_SCTRL_RX_PHY_TXESC2_FORCETXSTOPMODE_2_SHIFT                                                   19
#define CSI_SCTRL_RX_PHY_TXESC2_FORCETXSTOPMODE_2_MASK                                                    0x00080000
#define CSI_SCTRL_RX_PHY_RXESC2                                          0x0268
#define CSI_SCTRL_RX_PHY_RXESC2_TXREADYESC_2_SHIFT                                                        0
#define CSI_SCTRL_RX_PHY_RXESC2_TXREADYESC_2_MASK                                                         0x00000001
#define CSI_SCTRL_RX_PHY_RXESC2_RXCLKESC_2_SHIFT                                                          1
#define CSI_SCTRL_RX_PHY_RXESC2_RXCLKESC_2_MASK                                                           0x00000002
#define CSI_SCTRL_RX_PHY_RXESC2_RXLPDTESC_2_SHIFT                                                         2
#define CSI_SCTRL_RX_PHY_RXESC2_RXLPDTESC_2_MASK                                                          0x00000004
#define CSI_SCTRL_RX_PHY_RXESC2_RXULPSESC_2_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_RXESC2_RXULPSESC_2_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_RXESC2_RXTRIGGERESC_2_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXESC2_RXTRIGGERESC_2_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXESC2_RXDATAESC_2_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_RXESC2_RXDATAESC_2_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_RXESC2_RXVALIDESC_2_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_RXESC2_RXVALIDESC_2_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_RXALP2                                          0x026c
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPNIBBLE0_2_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPNIBBLE0_2_MASK                                                       0x0000000f
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPNIBBLE1_2_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPNIBBLE1_2_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPCODE0_2_SHIFT                                                        8
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPCODE0_2_MASK                                                         0x00000f00
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPCODE1_2_SHIFT                                                        12
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPCODE1_2_MASK                                                         0x0000f000
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPVALIDHS_2_SHIFT                                                      16
#define CSI_SCTRL_RX_PHY_RXALP2_RXALPVALIDHS_2_MASK                                                       0x00030000
#define CSI_SCTRL_RX_PHY_TXESC3                                          0x0270
#define CSI_SCTRL_RX_PHY_TXESC3_TXREQUESTESC_3_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_TXESC3_TXREQUESTESC_3_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_TXESC3_TXLPDTESC_3_SHIFT                                                         1
#define CSI_SCTRL_RX_PHY_TXESC3_TXLPDTESC_3_MASK                                                          0x00000002
#define CSI_SCTRL_RX_PHY_TXESC3_TXULPSEXIT_3_SHIFT                                                        2
#define CSI_SCTRL_RX_PHY_TXESC3_TXULPSEXIT_3_MASK                                                         0x00000004
#define CSI_SCTRL_RX_PHY_TXESC3_TXULPSESC_3_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_TXESC3_TXULPSESC_3_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_TXESC3_TXTRIGGERESC_3_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_TXESC3_TXTRIGGERESC_3_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_TXESC3_TXDATAESC_3_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_TXESC3_TXDATAESC_3_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_TXESC3_TXVALIDESC_3_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_TXESC3_TXVALIDESC_3_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_TXESC3_TURNREQUEST_3_SHIFT                                                       17
#define CSI_SCTRL_RX_PHY_TXESC3_TURNREQUEST_3_MASK                                                        0x00020000
#define CSI_SCTRL_RX_PHY_TXESC3_TURNDISABLE_3_SHIFT                                                       18
#define CSI_SCTRL_RX_PHY_TXESC3_TURNDISABLE_3_MASK                                                        0x00040000
#define CSI_SCTRL_RX_PHY_TXESC3_FORCETXSTOPMODE_3_SHIFT                                                   19
#define CSI_SCTRL_RX_PHY_TXESC3_FORCETXSTOPMODE_3_MASK                                                    0x00080000
#define CSI_SCTRL_RX_PHY_RXESC3                                          0x0274
#define CSI_SCTRL_RX_PHY_RXESC3_TXREADYESC_3_SHIFT                                                        0
#define CSI_SCTRL_RX_PHY_RXESC3_TXREADYESC_3_MASK                                                         0x00000001
#define CSI_SCTRL_RX_PHY_RXESC3_RXCLKESC_3_SHIFT                                                          1
#define CSI_SCTRL_RX_PHY_RXESC3_RXCLKESC_3_MASK                                                           0x00000002
#define CSI_SCTRL_RX_PHY_RXESC3_RXLPDTESC_3_SHIFT                                                         2
#define CSI_SCTRL_RX_PHY_RXESC3_RXLPDTESC_3_MASK                                                          0x00000004
#define CSI_SCTRL_RX_PHY_RXESC3_RXULPSESC_3_SHIFT                                                         3
#define CSI_SCTRL_RX_PHY_RXESC3_RXULPSESC_3_MASK                                                          0x00000008
#define CSI_SCTRL_RX_PHY_RXESC3_RXTRIGGERESC_3_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_RXESC3_RXTRIGGERESC_3_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_RXESC3_RXDATAESC_3_SHIFT                                                         8
#define CSI_SCTRL_RX_PHY_RXESC3_RXDATAESC_3_MASK                                                          0x0000ff00
#define CSI_SCTRL_RX_PHY_RXESC3_RXVALIDESC_3_SHIFT                                                        16
#define CSI_SCTRL_RX_PHY_RXESC3_RXVALIDESC_3_MASK                                                         0x00010000
#define CSI_SCTRL_RX_PHY_RES4                                            0x0278
#define CSI_SCTRL_RX_PHY_RES4_DPHY_HSACTIVERX_AG_IN_SHIFT                                                 0
#define CSI_SCTRL_RX_PHY_RES4_DPHY_HSACTIVERX_AG_IN_MASK                                                  0x00000001
#define CSI_SCTRL_RX_PHY_RES5                                            0x027c
#define CSI_SCTRL_RX_PHY_RES5_DPHY_HSACTIVERX_AG_OUT_SHIFT                                                0
#define CSI_SCTRL_RX_PHY_RES5_DPHY_HSACTIVERX_AG_OUT_MASK                                                 0x00000001
#define CSI_SCTRL_RX_PHY_VALID_ACT                                       0x0280
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_0_SHIFT                                                      0
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_0_MASK                                                       0x00000001
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_0_SHIFT                                                     1
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_0_MASK                                                      0x00000002
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_0_SHIFT                                                       2
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_0_MASK                                                        0x0000000c
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_0_SHIFT                                                      4
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_0_MASK                                                       0x000000f0
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_1_SHIFT                                                      8
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_1_MASK                                                       0x00000100
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_1_SHIFT                                                     9
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_1_MASK                                                      0x00000200
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_1_SHIFT                                                       10
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_1_MASK                                                        0x00000c00
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_1_SHIFT                                                      12
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_1_MASK                                                       0x0000f000
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_2_SHIFT                                                      16
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_2_MASK                                                       0x00010000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_2_SHIFT                                                     17
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_2_MASK                                                      0x00020000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_2_SHIFT                                                       18
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_2_MASK                                                        0x000c0000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_2_SHIFT                                                      20
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_2_MASK                                                       0x00f00000
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_3_SHIFT                                                      24
#define CSI_SCTRL_RX_PHY_VALID_ACT_DIRECTION_3_MASK                                                       0x01000000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_3_SHIFT                                                     25
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXACTIVEHS_3_MASK                                                      0x02000000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_3_SHIFT                                                       26
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXSYNCHS_3_MASK                                                        0x04000000
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_3_SHIFT                                                      28
#define CSI_SCTRL_RX_PHY_VALID_ACT_RXVALIDHS_3_MASK                                                       0xf0000000
#define CSI_SCTRL_RX_PHY_SYNCTYPE                                        0x0284
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_0_SHIFT                                                   0
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_0_MASK                                                    0x00000007
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_0_SHIFT                                                   4
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_0_MASK                                                    0x00000070
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_1_SHIFT                                                   8
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_1_MASK                                                    0x00000700
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_1_SHIFT                                                   12
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_1_MASK                                                    0x00007000
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_2_SHIFT                                                   16
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS0_2_MASK                                                    0x00070000
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_2_SHIFT                                                   20
#define CSI_SCTRL_RX_PHY_SYNCTYPE_RXSYNCTYPEHS1_2_MASK                                                    0x00700000
#define CSI_SCTRL_RX_PHY_RES6                                            0x0288
#define CSI_SCTRL_RX_PHY_RES7                                            0x028c
#define CSI_SCTRL_RX_PHY_RES8                                            0x0290
#define CSI_SCTRL_RX_PHY_RES8_RX_PHY_MON_OUT_VALID_SHIFT                                                  0
#define CSI_SCTRL_RX_PHY_RES8_RX_PHY_MON_OUT_VALID_MASK                                                   0x00000001
#define CSI_SCTRL_RX_PHY_ALP_CTRL                                        0x0294
#define CSI_SCTRL_RX_PHY_ALP_CTRL_ALPMODE_SHIFT                                                           0
#define CSI_SCTRL_RX_PHY_ALP_CTRL_ALPMODE_MASK                                                            0x00000001
#define CSI_SCTRL_RX_CTRL_AUTOGATE_EN                                    0x0298
#define CSI_SCTRL_RX_CTRL_AUTOGATE_EN_SYS_CLK_AUTOGATE_EN_ST_SHIFT                                        0
#define CSI_SCTRL_RX_CTRL_AUTOGATE_EN_SYS_CLK_AUTOGATE_EN_ST_MASK                                         0x00000001
#define CSI_SCTRL_RX_CTRL_COREBUSY                                       0x0300
#define CSI_SCTRL_RX_CTRL_COREBUSY_RX_CTRL_CORE_BUSY_SHIFT                                                0
#define CSI_SCTRL_RX_CTRL_COREBUSY_RX_CTRL_CORE_BUSY_MASK                                                 0x00000001
#define CSI_SCTRL_RX_CTRL_COREBUSY_SDI_ERR_SHIFT                                                          1
#define CSI_SCTRL_RX_CTRL_COREBUSY_SDI_ERR_MASK                                                           0x00000006
#define CSI_SCTRL_SYS_CLK_AUTO_GATE_CTRL                                 0x0304
#define CSI_SCTRL_SYS_CLK_AUTO_GATE_CTRL_GT_AUTO_CLK_SYS_BYPASS_SHIFT                                     0
#define CSI_SCTRL_SYS_CLK_AUTO_GATE_CTRL_GT_AUTO_CLK_SYS_BYPASS_MASK                                      0x00000001
#define CSI_SCTRL_SYS_CLK_AUTO_GATE_CTRL_GT_AUTO_CLK_SYS_PSEL_BYPASS_SHIFT                                1
#define CSI_SCTRL_SYS_CLK_AUTO_GATE_CTRL_GT_AUTO_CLK_SYS_PSEL_BYPASS_MASK                                 0x00000002
#define CSI_SCTRL_LINE_CNT_CLR                                           0x0308
#define CSI_SCTRL_LINE_CNT_CLR_LINE_CNT_CLR_SHIFT                                                         0
#define CSI_SCTRL_LINE_CNT_RD_EN                                         0x030c
#define CSI_SCTRL_LINE_CNT_RD_EN_LINE_CNT_RD_EN_SHIFT                                                     0
#define CSI_SCTRL_LINE_CNT                                               0x0310
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_RAW                0x0400
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_RAW_RX_SDI_BUF_PLD_FIFO_WR_ERR_RAW_SHIFT            0
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_FORCE              0x0404
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_FORCE_RX_SDI_BUF_PLD_FIFO_WR_ERR_RAW_SHIFT          0
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_MASK               0x0408
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_MASK_RX_SDI_BUF_PLD_FIFO_WR_ERR_MASK_SHIFT          0
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_MASK_RX_SDI_BUF_PLD_FIFO_WR_ERR_MASK_MASK           0x00000001
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_STATUS             0x040c
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_STATUS_RX_SDI_BUF_PLD_FIFO_WR_ERR_STATUS_SHIFT      0
#define CSI_SCTRL_INTR_RX_SDI_BUF_PLD_FIFO_WR_ERR_INT_STATUS_RX_SDI_BUF_PLD_FIFO_WR_ERR_STATUS_MASK       0x00000001
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_RAW             0x0410
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_RAW_RX_SDI_BUF_HEADER_FIFO_WR_ERR_RAW_SHIFT      0
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_FORCE           0x0414
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_FORCE_RX_SDI_BUF_HEADER_FIFO_WR_ERR_RAW_SHIFT    0
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_MASK            0x0418
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_MASK_RX_SDI_BUF_HEADER_FIFO_WR_ERR_MASK_SHIFT    0
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_MASK_RX_SDI_BUF_HEADER_FIFO_WR_ERR_MASK_MASK     0x00000001
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_STATUS          0x041c
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_STATUS_RX_SDI_BUF_HEADER_FIFO_WR_ERR_STATUS_SHIFT 0
#define CSI_SCTRL_INTR_RX_SDI_BUF_HEADER_FIFO_WR_ERR_INT_STATUS_RX_SDI_BUF_HEADER_FIFO_WR_ERR_STATUS_MASK  0x00000001
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_RAW                         0x0420
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_RAW_RX_SDI_BUF_WC_ERR_RAW_SHIFT                              0
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_FORCE                       0x0424
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_FORCE_RX_SDI_BUF_WC_ERR_RAW_SHIFT                            0
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_MASK                        0x0428
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_MASK_RX_SDI_BUF_WC_ERR_MASK_SHIFT                            0
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_MASK_RX_SDI_BUF_WC_ERR_MASK_MASK                             0x00000001
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_STATUS                      0x042c
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_STATUS_RX_SDI_BUF_WC_ERR_STATUS_SHIFT                        0
#define CSI_SCTRL_INTR_RX_SDI_BUF_WC_ERR_INT_STATUS_RX_SDI_BUF_WC_ERR_STATUS_MASK                         0x00000001
#define CSI_SCTRL_VERSION1                                               0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_clr :  4;
        unsigned int reserved_0       : 28;
    } reg;
} csi_sctrl_rx_frame_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_time_stamp_l : 32;
    } reg;
} csi_sctrl_rx_frame_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_time_stamp_h : 32;
    } reg;
} csi_sctrl_rx_frame_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_frame_cnt_l : 32;
    } reg;
} csi_sctrl_rx_frame_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_frame_cnt_h : 32;
    } reg;
} csi_sctrl_rx_frame_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_frame_cnt_l : 32;
    } reg;
} csi_sctrl_rx_frame_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_frame_cnt_h : 32;
    } reg;
} csi_sctrl_rx_frame_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_frame_cnt_l : 32;
    } reg;
} csi_sctrl_rx_frame_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_frame_cnt_h : 32;
    } reg;
} csi_sctrl_rx_frame_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_frame_cnt_l : 32;
    } reg;
} csi_sctrl_rx_frame_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_frame_cnt_h : 32;
    } reg;
} csi_sctrl_rx_frame_cnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fs_clr :  4;
        unsigned int reserved_0    : 28;
    } reg;
} csi_sctrl_rx_frame_cnt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fs_mask :  4;
        unsigned int reserved_0     : 28;
    } reg;
} csi_sctrl_rx_frame_cnt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fe_clr :  4;
        unsigned int reserved_0    : 28;
    } reg;
} csi_sctrl_rx_frame_cnt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fe_mask :  4;
        unsigned int reserved_0     : 28;
    } reg;
} csi_sctrl_rx_frame_cnt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fs_st :  4;
        unsigned int reserved_0   : 28;
    } reg;
} csi_sctrl_rx_frame_cnt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fe_st :  4;
        unsigned int reserved_0   : 28;
    } reg;
} csi_sctrl_rx_frame_cnt16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_vc0 :  5;
        unsigned int reserved_0       : 27;
    } reg;
} csi_sctrl_rx_frame_cnt17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_vc1 :  5;
        unsigned int reserved_0       : 27;
    } reg;
} csi_sctrl_rx_frame_cnt18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_vc2 :  5;
        unsigned int reserved_0       : 27;
    } reg;
} csi_sctrl_rx_frame_cnt19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_vc3 :  5;
        unsigned int reserved_0       : 27;
    } reg;
} csi_sctrl_rx_frame_cnt20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_frame_cnt_rd_en  :  4;
        unsigned int rx_time_stamp_rd_en :  1;
        unsigned int reserved_0          : 27;
    } reg;
} csi_sctrl_rx_frame_cnt21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_rx_fs  :  1;
        unsigned int int_rx_fe  :  1;
        unsigned int reserved_0 : 30;
    } reg;
} csi_sctrl_rx_frame_cnt22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csts_hltdbg :  1;
        unsigned int reserved_0  : 31;
    } reg;
} csi_sctrl_csts0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csts_low_freq_sel :  1;
        unsigned int reserved_0        : 31;
    } reg;
} csi_sctrl_csts1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csts_low_freq_step : 16;
        unsigned int reserved_0         : 16;
    } reg;
} csi_sctrl_csts2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_buf_sdi_out_period :  4;
        unsigned int reserved_0            : 28;
    } reg;
} csi_sctrl_rx_buf5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_buf_sdi_out_vld_cycles :  4;
        unsigned int reserved_0                : 28;
    } reg;
} csi_sctrl_rx_buf6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_fs_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_fs_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_fs_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_fs_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc0_fe_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc1_fe_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc2_fe_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vc3_fe_debug_reg : 32;
    } reg;
} csi_sctrl_frame_cnt_debug7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_bist_en :  1;
        unsigned int reserved_0     : 31;
    } reg;
} csi_sctrl_rx_phy_bist_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_bist_done :  1;
        unsigned int rx_phy_bist_ok   :  1;
        unsigned int reserved_0       : 30;
    } reg;
} csi_sctrl_rx_phy_bist_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_cont_en :  1;
        unsigned int reserved_0     : 31;
    } reg;
} csi_sctrl_rx_phy_cont_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_cont_data : 11;
        unsigned int reserved_0       : 21;
    } reg;
} csi_sctrl_rx_phy_cont_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_test_stop_clk_en :  1;
        unsigned int reserved_0              : 31;
    } reg;
} csi_sctrl_rx_phy_res1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_enable_dck          :  1;
        unsigned int rx_phy_forcetxstopmode_dck :  1;
        unsigned int rx_phy_forcerxmode_dck     :  1;
        unsigned int rx_phy_forcerxmode_3       :  1;
        unsigned int rx_phy_enable_3            :  1;
        unsigned int rx_phy_forcerxmode_2       :  1;
        unsigned int rx_phy_enable_2            :  1;
        unsigned int rx_phy_forcerxmode_1       :  1;
        unsigned int rx_phy_enable_1            :  1;
        unsigned int rx_phy_forcerxmode_0       :  1;
        unsigned int rx_phy_enable_0            :  1;
        unsigned int reserved_0                 : 21;
    } reg;
} csi_sctrl_rx_phy_ckl_dl0_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_ulpsactivenot_0    :  1;
        unsigned int rx_phy_rxskewcalhs_0      :  1;
        unsigned int rx_phy_ulpsactivenot_dck  :  1;
        unsigned int rx_phy_rxclkactivehs_dck  :  1;
        unsigned int rx_phy_rxclkactivehs_dck1 :  1;
        unsigned int rx_phy_rxulpsclknot_dck   :  1;
        unsigned int rx_phy_rxulpsclknot_dck1  :  1;
        unsigned int reserved_0                : 25;
    } reg;
} csi_sctrl_rx_phy_ckl_dl0_ulps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_ulpsactivenot_1 :  1;
        unsigned int rx_phy_rxskewcalhs_1   :  1;
        unsigned int reserved_0             : 30;
    } reg;
} csi_sctrl_rx_phy_dl1_ulps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_ulpsactivenot_2 :  1;
        unsigned int rx_phy_rxskewcalhs_2   :  1;
        unsigned int reserved_0             : 30;
    } reg;
} csi_sctrl_rx_phy_dl2_ulps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_ulpsactivenot_3 :  1;
        unsigned int rx_phy_rxskewcalhs_3   :  1;
        unsigned int reserved_0             : 30;
    } reg;
} csi_sctrl_rx_phy_dl3_ulps_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_ready          :  1;
        unsigned int rx_phy_parity_error   :  1;
        unsigned int rx_phy_stop_state_dck :  1;
        unsigned int rx_phy_stop_state_0   :  1;
        unsigned int rx_phy_stop_state_1   :  1;
        unsigned int rx_phy_stop_state_2   :  1;
        unsigned int rx_phy_stop_state_3   :  1;
        unsigned int reserved_0            : 25;
    } reg;
} csi_sctrl_rx_phy_redy_stop_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_debug_out :  8;
        unsigned int reserved_0       : 24;
    } reg;
} csi_sctrl_rx_phy_dtb_out_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_rxdatawidthhs :  2;
        unsigned int reserved_0           : 30;
    } reg;
} csi_sctrl_rx_phy_datawidth_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rxalternatecalhs_0 :  1;
        unsigned int rxalternatecalhs_1 :  1;
        unsigned int rxalternatecalhs_2 :  1;
        unsigned int rxalternatecalhs_3 :  1;
        unsigned int reserved_0         : 28;
    } reg;
} csi_sctrl_rx_phy_altcal_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dphy_rx_clk_ag_in :  3;
        unsigned int reserved_0        : 29;
    } reg;
} csi_sctrl_rx_phy_res2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dphy_rx_clk_ag_out :  3;
        unsigned int reserved_0         : 29;
    } reg;
} csi_sctrl_rx_phy_res3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txrequestesc_0    :  1;
        unsigned int txlpdtesc_0       :  1;
        unsigned int txulpsexit_0      :  1;
        unsigned int txulpsesc_0       :  1;
        unsigned int txtriggeresc_0    :  4;
        unsigned int txdataesc_0       :  8;
        unsigned int txvalidesc_0      :  1;
        unsigned int turnrequest_0     :  1;
        unsigned int turndisable_0     :  1;
        unsigned int forcetxstopmode_0 :  1;
        unsigned int reserved_0        : 12;
    } reg;
} csi_sctrl_rx_phy_txesc0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txreadyesc_0   :  1;
        unsigned int rxclkesc_0     :  1;
        unsigned int rxlpdtesc_0    :  1;
        unsigned int rxulpsesc_0    :  1;
        unsigned int rxtriggeresc_0 :  4;
        unsigned int rxdataesc_0    :  8;
        unsigned int rxvalidesc_0   :  1;
        unsigned int reserved_0     : 15;
    } reg;
} csi_sctrl_rx_phy_rxesc0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rxalpnibble0_0 :  4;
        unsigned int rxalpnibble1_0 :  4;
        unsigned int rxalpcode0_0   :  4;
        unsigned int rxalpcode1_0   :  4;
        unsigned int rxalpvalidhs_0 :  2;
        unsigned int reserved_0     : 14;
    } reg;
} csi_sctrl_rx_phy_rxalp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txrequestesc_1    :  1;
        unsigned int txlpdtesc_1       :  1;
        unsigned int txulpsexit_1      :  1;
        unsigned int txulpsesc_1       :  1;
        unsigned int txtriggeresc_1    :  4;
        unsigned int txdataesc_1       :  8;
        unsigned int txvalidesc_1      :  1;
        unsigned int turnrequest_1     :  1;
        unsigned int turndisable_1     :  1;
        unsigned int forcetxstopmode_1 :  1;
        unsigned int reserved_0        : 12;
    } reg;
} csi_sctrl_rx_phy_txesc1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txreadyesc_1   :  1;
        unsigned int rxclkesc_1     :  1;
        unsigned int rxlpdtesc_1    :  1;
        unsigned int rxulpsesc_1    :  1;
        unsigned int rxtriggeresc_1 :  4;
        unsigned int rxdataesc_1    :  8;
        unsigned int rxvalidesc_1   :  1;
        unsigned int reserved_0     : 15;
    } reg;
} csi_sctrl_rx_phy_rxesc1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rxalpnibble0_1 :  4;
        unsigned int rxalpnibble1_1 :  4;
        unsigned int rxalpcode0_1   :  4;
        unsigned int rxalpcode1_1   :  4;
        unsigned int rxalpvalidhs_1 :  2;
        unsigned int reserved_0     : 14;
    } reg;
} csi_sctrl_rx_phy_rxalp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txrequestesc_2    :  1;
        unsigned int txlpdtesc_2       :  1;
        unsigned int txulpsexit_2      :  1;
        unsigned int txulpsesc_2       :  1;
        unsigned int txtriggeresc_2    :  4;
        unsigned int txdataesc_2       :  8;
        unsigned int txvalidesc_2      :  1;
        unsigned int turnrequest_2     :  1;
        unsigned int turndisable_2     :  1;
        unsigned int forcetxstopmode_2 :  1;
        unsigned int reserved_0        : 12;
    } reg;
} csi_sctrl_rx_phy_txesc2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txreadyesc_2   :  1;
        unsigned int rxclkesc_2     :  1;
        unsigned int rxlpdtesc_2    :  1;
        unsigned int rxulpsesc_2    :  1;
        unsigned int rxtriggeresc_2 :  4;
        unsigned int rxdataesc_2    :  8;
        unsigned int rxvalidesc_2   :  1;
        unsigned int reserved_0     : 15;
    } reg;
} csi_sctrl_rx_phy_rxesc2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rxalpnibble0_2 :  4;
        unsigned int rxalpnibble1_2 :  4;
        unsigned int rxalpcode0_2   :  4;
        unsigned int rxalpcode1_2   :  4;
        unsigned int rxalpvalidhs_2 :  2;
        unsigned int reserved_0     : 14;
    } reg;
} csi_sctrl_rx_phy_rxalp2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txrequestesc_3    :  1;
        unsigned int txlpdtesc_3       :  1;
        unsigned int txulpsexit_3      :  1;
        unsigned int txulpsesc_3       :  1;
        unsigned int txtriggeresc_3    :  4;
        unsigned int txdataesc_3       :  8;
        unsigned int txvalidesc_3      :  1;
        unsigned int turnrequest_3     :  1;
        unsigned int turndisable_3     :  1;
        unsigned int forcetxstopmode_3 :  1;
        unsigned int reserved_0        : 12;
    } reg;
} csi_sctrl_rx_phy_txesc3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txreadyesc_3   :  1;
        unsigned int rxclkesc_3     :  1;
        unsigned int rxlpdtesc_3    :  1;
        unsigned int rxulpsesc_3    :  1;
        unsigned int rxtriggeresc_3 :  4;
        unsigned int rxdataesc_3    :  8;
        unsigned int rxvalidesc_3   :  1;
        unsigned int reserved_0     : 15;
    } reg;
} csi_sctrl_rx_phy_rxesc3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dphy_hsactiverx_ag_in :  1;
        unsigned int reserved_0            : 31;
    } reg;
} csi_sctrl_rx_phy_res4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dphy_hsactiverx_ag_out :  1;
        unsigned int reserved_0             : 31;
    } reg;
} csi_sctrl_rx_phy_res5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int direction_0  :  1;
        unsigned int rxactivehs_0 :  1;
        unsigned int rxsynchs_0   :  2;
        unsigned int rxvalidhs_0  :  4;
        unsigned int direction_1  :  1;
        unsigned int rxactivehs_1 :  1;
        unsigned int rxsynchs_1   :  2;
        unsigned int rxvalidhs_1  :  4;
        unsigned int direction_2  :  1;
        unsigned int rxactivehs_2 :  1;
        unsigned int rxsynchs_2   :  2;
        unsigned int rxvalidhs_2  :  4;
        unsigned int direction_3  :  1;
        unsigned int rxactivehs_3 :  1;
        unsigned int rxsynchs_3   :  1;
        unsigned int reserved_0   :  1;
        unsigned int rxvalidhs_3  :  4;
    } reg;
} csi_sctrl_rx_phy_valid_act_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rxsynctypehs0_0 :  3;
        unsigned int reserved_0      :  1;
        unsigned int rxsynctypehs1_0 :  3;
        unsigned int reserved_1      :  1;
        unsigned int rxsynctypehs0_1 :  3;
        unsigned int reserved_2      :  1;
        unsigned int rxsynctypehs1_1 :  3;
        unsigned int reserved_3      :  1;
        unsigned int rxsynctypehs0_2 :  3;
        unsigned int reserved_4      :  1;
        unsigned int rxsynctypehs1_2 :  3;
        unsigned int reserved_5      :  9;
    } reg;
} csi_sctrl_rx_phy_synctype_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_mon_out_l : 32;
    } reg;
} csi_sctrl_rx_phy_res6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_mon_out_h : 32;
    } reg;
} csi_sctrl_rx_phy_res7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_phy_mon_out_valid :  1;
        unsigned int reserved_0           : 31;
    } reg;
} csi_sctrl_rx_phy_res8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int alpmode    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} csi_sctrl_rx_phy_alp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys_clk_autogate_en_st :  1;
        unsigned int reserved_0             : 31;
    } reg;
} csi_sctrl_rx_ctrl_autogate_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_ctrl_core_busy :  1;
        unsigned int sdi_err           :  2;
        unsigned int reserved_0        : 29;
    } reg;
} csi_sctrl_rx_ctrl_corebusy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_clk_sys_bypass      :  1;
        unsigned int gt_auto_clk_sys_psel_bypass :  1;
        unsigned int reserved_0                  : 30;
    } reg;
} csi_sctrl_sys_clk_auto_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int line_cnt_clr :  1;
        unsigned int reserved_0   : 31;
    } reg;
} csi_sctrl_line_cnt_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int line_cnt_rd_en :  1;
        unsigned int reserved_0     : 31;
    } reg;
} csi_sctrl_line_cnt_rd_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int line_cnt   : 32;
    } reg;
} csi_sctrl_line_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_pld_fifo_wr_err_raw :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_pld_fifo_wr_err_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_pld_fifo_wr_err_raw :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_pld_fifo_wr_err_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_pld_fifo_wr_err_mask :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_pld_fifo_wr_err_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_pld_fifo_wr_err_status :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_pld_fifo_wr_err_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_header_fifo_wr_err_raw :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_header_fifo_wr_err_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_header_fifo_wr_err_raw :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_header_fifo_wr_err_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_header_fifo_wr_err_mask :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_header_fifo_wr_err_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_header_fifo_wr_err_status :  1;
        unsigned int reserved_0                           : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_header_fifo_wr_err_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_wc_err_raw :  1;
        unsigned int reserved_0            : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_wc_err_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_wc_err_raw :  1;
        unsigned int reserved_0            : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_wc_err_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_wc_err_mask :  1;
        unsigned int reserved_0             : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_wc_err_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rx_sdi_buf_wc_err_status :  1;
        unsigned int reserved_0               : 31;
    } reg;
} csi_sctrl_intr_rx_sdi_buf_wc_err_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csi_sctrl_rev : 32;
    } reg;
} csi_sctrl_version1_t;

#endif
