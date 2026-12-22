/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for dsi_wrap_sctrl
 *
 */

#ifndef __DSI_WRAP_SCTRL_REGIF_H__
#define __DSI_WRAP_SCTRL_REGIF_H__

#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG                              0x0000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_MODE_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_MODE_MASK                              0x00000001
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE0_SHIFT                 1
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE0_MASK                  0x00000002
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE1_SHIFT                 2
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE1_MASK                  0x00000004
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE2_SHIFT                 3
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE2_MASK                  0x00000008
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE3_SHIFT                 4
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE3_MASK                  0x00000010
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE_DCK_SHIFT              5
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE_DCK_MASK               0x00000020
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_DCK_SHIFT                  6
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_DCK_MASK                   0x00000040
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_SHIFT                      7
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_MASK                       0x00000080
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_LANE0_TURNDISABLE_SHIFT                8
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_LANE0_TURNDISABLE_MASK                 0x00000100
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_0_SHIFT                  9
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_0_MASK                   0x00000e00
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_0_SHIFT                  12
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_0_MASK                   0x00007000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_1_SHIFT                  15
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_1_MASK                   0x00038000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_1_SHIFT                  18
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_1_MASK                   0x001c0000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_2_SHIFT                  21
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_2_MASK                   0x00e00000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_2_SHIFT                  24
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_2_MASK                   0x07000000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXHSIDLECLKHS_SHIFT                    27
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXHSIDLECLKHS_MASK                     0x08000000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_BIST_EN_SHIFT                          28
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_BIST_EN_MASK                           0x10000000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_CONT_EN_SHIFT                          29
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_CONT_EN_MASK                           0x20000000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TEST_STOP_CLK_EN_SHIFT                 30
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TEST_STOP_CLK_EN_MASK                  0x40000000
#define DSI_WRAP_SCTRL_PHY_STATUS_0                                0x0010
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_SHIFT                              0
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK                               0x00000001
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_SHIFT                               1
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK                                0x00000002
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_OK_SHIFT                            2
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_OK_MASK                             0x00000004
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_DONE_SHIFT                          3
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_DONE_MASK                           0x00000008
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_VPL_DET_SHIFT                            4
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_VPL_DET_MASK                             0x00000010
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_TXHSIDLECLKREADYHS_SHIFT                     5
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_TXHSIDLECLKREADYHS_MASK                      0x00000020
#define DSI_WRAP_SCTRL_PHY_STATUS_1                                0x0014
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE0_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE0_MASK                              0x00000001
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE1_SHIFT                             1
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE1_MASK                              0x00000002
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE2_SHIFT                             2
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE2_MASK                              0x00000004
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE3_SHIFT                             3
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE3_MASK                              0x00000008
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE_DCK_SHIFT                          4
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE_DCK_MASK                           0x00000010
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT0_SHIFT                         8
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT0_MASK                          0x00000100
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT1_SHIFT                         9
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT1_MASK                          0x00000200
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT2_SHIFT                         10
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT2_MASK                          0x00000400
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT3_SHIFT                         11
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT3_MASK                          0x00000800
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT_DCK_SHIFT                      12
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT_DCK_MASK                       0x00001000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION0_SHIFT                             16
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION0_MASK                              0x00010000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION1_SHIFT                             17
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION1_MASK                              0x00020000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION2_SHIFT                             18
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION2_MASK                              0x00040000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION3_SHIFT                             19
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION3_MASK                              0x00080000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS0_SHIFT                             20
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS0_MASK                              0x00100000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS1_SHIFT                             21
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS1_MASK                              0x00200000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS2_SHIFT                             22
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS2_MASK                              0x00400000
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS3_SHIFT                             23
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS3_MASK                              0x00800000
#define DSI_WRAP_SCTRL_PHY_STATUS_2                                0x0018
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_PHY_PARITY_ERROR_SHIFT                       0
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_PHY_PARITY_ERROR_MASK                        0x00000001
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRESC0_SHIFT                                1
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRESC0_MASK                                 0x00000002
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRSYNCESC0_SHIFT                            2
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRSYNCESC0_MASK                             0x00000004
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTROL0_SHIFT                            3
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTROL0_MASK                             0x00000008
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP0_0_SHIFT                     4
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP0_0_MASK                      0x00000010
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP1_0_SHIFT                     5
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP1_0_MASK                      0x00000020
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0                                0x0020
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_ATB_SENSE_SEL_SHIFT                      0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_ATB_SENSE_SEL_MASK                       0x00000001
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CPBIAS_CNTRL_SHIFT                       1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CPBIAS_CNTRL_MASK                        0x000000fe
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_GMP_CNTRL_SHIFT                          8
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_GMP_CNTRL_MASK                           0x00000300
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CLKSEL_SHIFT                             10
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CLKSEL_MASK                              0x00000c00
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1                                0x0024
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_GP_CLKEN_SHIFT                           0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_GP_CLKEN_MASK                            0x00000001
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_INT_CNTRL_SHIFT                          1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_INT_CNTRL_MASK                           0x0000007e
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_M_SHIFT                                  7
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_M_MASK                                   0x0007ff80
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_OPMODE_SHIFT                            19
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_OPMODE_MASK                             0x00f80000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_N_SHIFT                                  24
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_N_MASK                                   0x3f000000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_PRG_32_SHIFT                            30
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_PRG_32_MASK                             0x40000000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG2                                0x0028
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3                                0x002c
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_PROP_CNTRL_SHIFT                         0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_PROP_CNTRL_MASK                          0x0000003f
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH1_SHIFT                                6
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH1_MASK                                 0x0000ffc0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH2_SHIFT                                16
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH2_MASK                                 0x00ff0000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH3_SHIFT                                24
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH3_MASK                                 0xff000000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4                                0x0030
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_VCO_CNTRL_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_VCO_CNTRL_MASK                           0x0000003f
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_CLKOUTEN_LEFT_SHIFT                      6
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_CLKOUTEN_LEFT_MASK                       0x00000040
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_MEAS_IV_SHIFT                            7
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_MEAS_IV_MASK                             0x01ffff80
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5                                0x0034
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRACN_UPDATE_EN_SHIFT                   0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRACN_UPDATE_EN_MASK                    0x00000001
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SSC_EN_SHIFT                            1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SSC_EN_MASK                             0x00000002
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRAC_EN_SHIFT                           2
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRAC_EN_MASK                            0x00000004
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SPREAD_TYPE_SHIFT                       3
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SPREAD_TYPE_MASK                        0x00000018
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6                                0x0038
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6_CFG_MPLL_SSC_PEAK_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6_CFG_MPLL_SSC_PEAK_MASK                           0x000fffff
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7                                0x003c
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7_CFG_MPLL_STEPSIZE_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7_CFG_MPLL_STEPSIZE_MASK                           0x001fffff
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8                                0x0040
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_MINT_SHIFT                              0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_MINT_MASK                               0x00000fff
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_FRAC_QUOT_SHIFT                         12
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_FRAC_QUOT_MASK                          0x0ffff000
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9                                0x0044
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_REM_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_REM_MASK                           0x0000ffff
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_DEN_SHIFT                          16
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_DEN_MASK                           0xffff0000
#define DSI_WRAP_SCTRL_PHY_CONT_DATA                               0x0048
#define DSI_WRAP_SCTRL_PHY_CONT_DATA_CFG_CONT_DATA_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_CONT_DATA_CFG_CONT_DATA_MASK                              0x000007ff
#define DSI_WRAP_SCTRL_DSI_VG_CFG0                                 0x0050
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_EN_SHIFT                               0
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_EN_MASK                                0x00000001
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_OPMODE_SHIFT                           1
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_OPMODE_MASK                            0x00000002
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLOR_DEPTH_SHIFT                      2
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLOR_DEPTH_MASK                       0x0000000c
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_DPMODE_SHIFT                           4
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_DPMODE_MASK                            0x00000070
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_SHUTDN_REQ_SHIFT                       7
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_SHUTDN_REQ_MASK                        0x00000080
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLORM_REQ_SHIFT                       8
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLORM_REQ_MASK                        0x00000100
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIBERNATE_EN_SHIFT                     9
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIBERNATE_EN_MASK                      0x00000200
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIB_NUM_SHIFT                          10
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIB_NUM_MASK                           0x0003fc00
#define DSI_WRAP_SCTRL_DSI_VG_CFG1                                 0x0054
#define DSI_WRAP_SCTRL_DSI_VG_CFG1_CFG_DSI_VG_INTR_HNUM_SHIFT                        0
#define DSI_WRAP_SCTRL_DSI_VG_CFG1_CFG_DSI_VG_INTR_HNUM_MASK                         0x0000ffff
#define DSI_WRAP_SCTRL_DSI_VG_CFG2                                 0x0058
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HSA_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HSA_MASK                               0x0000ffff
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HBP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HBP_MASK                               0xffff0000
#define DSI_WRAP_SCTRL_DSI_VG_CFG3                                 0x005c
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HACT_SHIFT                             0
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HACT_MASK                              0x0000ffff
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HFP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HFP_MASK                               0xffff0000
#define DSI_WRAP_SCTRL_DSI_VG_CFG4                                 0x0060
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VSA_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VSA_MASK                               0x0000ffff
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VBP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VBP_MASK                               0xffff0000
#define DSI_WRAP_SCTRL_DSI_VG_CFG5                                 0x0064
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VACT_SHIFT                             0
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VACT_MASK                              0x0000ffff
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VFP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VFP_MASK                               0xffff0000
#define DSI_WRAP_SCTRL_DSI_VG_STATE0                               0x0068
#define DSI_WRAP_SCTRL_DSI_VG_STATE0_DSI_VG_STATE_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_STATE0_DSI_VG_STATE_MASK                               0x000001ff
#define DSI_WRAP_SCTRL_DSI_VG_ERR0                                 0x006c
#define DSI_WRAP_SCTRL_DSI_VG_ERR0_DSI_VG_ERR_SHIFT                                  0
#define DSI_WRAP_SCTRL_DSI_VG_ERR0_DSI_VG_ERR_MASK                                   0x0000001f
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL                              0x0070
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL_CFG_DSI_IPI_IF_SEL_SHIFT                       0
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL_CFG_DSI_IPI_IF_SEL_MASK                        0x00000001
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE                              0x0074
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_DSI_VG_TE_TRIGGER_SHIFT                    0
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_AUTO_TEAR_EN_SHIFT                      1
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_AUTO_TEAR_EN_MASK                       0x00000002
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_DDIC_TE_EN_SHIFT                        2
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_DDIC_TE_EN_MASK                         0x00000004
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL                               0x0080
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL_CFG_DSI_DOZE_LANE0_STOPSTATE_MASK_SHIFT         0
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL_CFG_DSI_DOZE_LANE0_STOPSTATE_MASK_MASK          0x00000001
#define DSI_WRAP_SCTRL_CDPHY_DTB                                   0x0090
#define DSI_WRAP_SCTRL_CDPHY_DTB_CFG_CDPHY_DTB_SHIFT                                 0
#define DSI_WRAP_SCTRL_CDPHY_DTB_CFG_CDPHY_DTB_MASK                                  0x000000ff
#define DSI_WRAP_SCTRL_DSI_TSETPIN                                 0x009c
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL                             0x00a0
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL_CFG_TESTPOINT_DATA_SEL_SHIFT                  0
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL_CFG_TESTPOINT_DATA_SEL_MASK                   0x00000007
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE                     0x00b0
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_ENABLE_SHIFT      0
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_ENABLE_MASK       0x00000001
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_SEL_SHIFT         1
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_SEL_MASK          0x0000000e
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_NUM_SHIFT         4
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_NUM_MASK          0xfffffff0
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_R                   0x00b4
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD                             0x00e0
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD_ST_PHY_MON_OUT_VALID_SHIFT                    0
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD_ST_PHY_MON_OUT_VALID_MASK                     0x00000001
#define DSI_WRAP_SCTRL_PHY_MON_OUT0                                0x00e4
#define DSI_WRAP_SCTRL_PHY_MON_OUT1                                0x00e8
#define DSI_WRAP_SCTRL_DSI_HALT_SEL                                0x00f4
#define DSI_WRAP_SCTRL_DSI_HALT_SEL_CFG_DSI_HALT_SEL_SHIFT                           0
#define DSI_WRAP_SCTRL_DSI_HALT_SEL_CFG_DSI_HALT_SEL_MASK                            0x00000001
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0                             0x0100
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_ENABLE_SHIFT                       0
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_ENABLE_MASK                        0x00000001
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_POLAR_SHIFT                        1
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_POLAR_MASK                         0x00000002
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_DELAY_IND_SHIFT                    2
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_DELAY_IND_MASK                     0x00000004
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1                             0x0104
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_LEN_SHIFT                          0
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_LEN_MASK                           0x000003ff
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_DELAY_PIX_NUM_SHIFT                16
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_DELAY_PIX_NUM_MASK                 0xffff0000
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS                      0x0150
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_PLL_LOCK_SHIFT              0
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_PLL_LOCK_MASK               0x00000001
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_MMCM_LOCK_SHIFT             1
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_MMCM_LOCK_MASK              0x00000002
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_SYS_RST_OUT_SHIFT           2
#define DSI_WRAP_SCTRL_DSI_FPGA_XILINX_STATUS_DSI_XILINX_SYS_RST_OUT_MASK            0x00000004
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW                  0x0200
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_VG_TE_TRRIGGER_RAW_SHIFT           0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_VG_FRAME_SYNC_RAW_SHIFT            1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_DSI_CTRL_ULPS_ENTRY_RAW_SHIFT      2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_DSI_CTRL_ULPS_EXIT_RAW_SHIFT       3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE                0x0204
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_VG_TE_TRRIGGER_RAW_SHIFT         0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_VG_FRAME_SYNC_RAW_SHIFT          1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_DSI_CTRL_ULPS_ENTRY_RAW_SHIFT    2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_DSI_CTRL_ULPS_EXIT_RAW_SHIFT     3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK                 0x0208
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_TE_TRRIGGER_MASK_SHIFT         0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_TE_TRRIGGER_MASK_MASK          0x00000001
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_FRAME_SYNC_MASK_SHIFT          1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_FRAME_SYNC_MASK_MASK           0x00000002
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_ENTRY_MASK_SHIFT    2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_ENTRY_MASK_MASK     0x00000004
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_EXIT_MASK_SHIFT     3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_EXIT_MASK_MASK      0x00000008
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS               0x020c
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_TE_TRRIGGER_STATUS_SHIFT     0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_TE_TRRIGGER_STATUS_MASK      0x00000001
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_FRAME_SYNC_STATUS_SHIFT      1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_FRAME_SYNC_STATUS_MASK       0x00000002
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_ENTRY_STATUS_SHIFT 2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_ENTRY_STATUS_MASK  0x00000004
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_EXIT_STATUS_SHIFT 3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_EXIT_STATUS_MASK  0x00000008
#define DSI_WRAP_SCTRL_VERSION_TAIL                                0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_mode                :  1;
        unsigned int cfg_phy_forcetxstopmode0    :  1;
        unsigned int cfg_phy_forcetxstopmode1    :  1;
        unsigned int cfg_phy_forcetxstopmode2    :  1;
        unsigned int cfg_phy_forcetxstopmode3    :  1;
        unsigned int cfg_phy_forcetxstopmode_dck :  1;
        unsigned int cfg_phy_forcerxmode_dck     :  1;
        unsigned int cfg_phy_forcerxmode         :  1;
        unsigned int cfg_phy_lane0_turndisable   :  1;
        unsigned int cfg_phy_txsynctypehs0_0     :  3;
        unsigned int cfg_phy_txsynctypehs1_0     :  3;
        unsigned int cfg_phy_txsynctypehs0_1     :  3;
        unsigned int cfg_phy_txsynctypehs1_1     :  3;
        unsigned int cfg_phy_txsynctypehs0_2     :  3;
        unsigned int cfg_phy_txsynctypehs1_2     :  3;
        unsigned int cfg_phy_txhsidleclkhs       :  1;
        unsigned int cfg_phy_bist_en             :  1;
        unsigned int cfg_phy_cont_en             :  1;
        unsigned int cfg_phy_test_stop_clk_en    :  1;
        unsigned int reserved_0                  :  1;
    } reg;
} dsi_wrap_sctrl_phy_top_if_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_ready          :  1;
        unsigned int cfg_pll_lock           :  1;
        unsigned int cfg_phy_bist_ok        :  1;
        unsigned int cfg_phy_bist_done      :  1;
        unsigned int cfg_pll_vpl_det        :  1;
        unsigned int cfg_txhsidleclkreadyhs :  1;
        unsigned int reserved_0             : 26;
    } reg;
} dsi_wrap_sctrl_phy_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_stopstate0        :  1;
        unsigned int cfg_stopstate1        :  1;
        unsigned int cfg_stopstate2        :  1;
        unsigned int cfg_stopstate3        :  1;
        unsigned int cfg_stopstate_dck     :  1;
        unsigned int reserved_0            :  3;
        unsigned int cfg_ulpsactivenot0    :  1;
        unsigned int cfg_ulpsactivenot1    :  1;
        unsigned int cfg_ulpsactivenot2    :  1;
        unsigned int cfg_ulpsactivenot3    :  1;
        unsigned int cfg_ulpsactivenot_dck :  1;
        unsigned int reserved_1            :  3;
        unsigned int cfg_direction0        :  1;
        unsigned int cfg_direction1        :  1;
        unsigned int cfg_direction2        :  1;
        unsigned int cfg_direction3        :  1;
        unsigned int cfg_txreadyhs0        :  1;
        unsigned int cfg_txreadyhs1        :  1;
        unsigned int cfg_txreadyhs2        :  1;
        unsigned int cfg_txreadyhs3        :  1;
        unsigned int reserved_2            :  8;
    } reg;
} dsi_wrap_sctrl_phy_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_parity_error   :  1;
        unsigned int cfg_erresc0            :  1;
        unsigned int cfg_errsyncesc0        :  1;
        unsigned int cfg_errcontrol0        :  1;
        unsigned int cfg_errcontentionlp0_0 :  1;
        unsigned int cfg_errcontentionlp1_0 :  1;
        unsigned int reserved_0             : 26;
    } reg;
} dsi_wrap_sctrl_phy_status_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_atb_sense_sel :  1;
        unsigned int cfg_pll_cpbias_cntrl  :  7;
        unsigned int cfg_pll_gmp_cntrl     :  2;
        unsigned int cfg_pll_clksel        :  2;
        unsigned int reserved_0            : 20;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_gp_clken  :  1;
        unsigned int cfg_pll_int_cntrl :  6;
        unsigned int cfg_pll_m         : 12;
        unsigned int cfg_mpll_opmode   :  5;
        unsigned int cfg_pll_n         :  6;
        unsigned int cfg_mpll_prg_32   :  1;
        unsigned int reserved_0        :  1;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_prg : 32;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_prop_cntrl :  6;
        unsigned int cfg_pll_th1        : 10;
        unsigned int cfg_pll_th2        :  8;
        unsigned int cfg_pll_th3        :  8;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_vco_cntrl     :  6;
        unsigned int cfg_pll_clkouten_left :  1;
        unsigned int cfg_pll_meas_iv       : 18;
        unsigned int reserved_0            :  7;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_fracn_update_en :  1;
        unsigned int cfg_mpll_ssc_en          :  1;
        unsigned int cfg_mpll_frac_en         :  1;
        unsigned int cfg_mpll_spread_type     :  2;
        unsigned int reserved_0               : 27;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_ssc_peak : 20;
        unsigned int reserved_0        : 12;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_stepsize : 21;
        unsigned int reserved_0        : 11;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_mint      : 12;
        unsigned int cfg_mpll_frac_quot : 16;
        unsigned int reserved_0         :  4;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_frac_rem : 16;
        unsigned int cfg_mpll_frac_den : 16;
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_cont_data : 11;
        unsigned int reserved_0    : 21;
    } reg;
} dsi_wrap_sctrl_phy_cont_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_en           :  1;
        unsigned int cfg_dsi_vg_opmode       :  1;
        unsigned int cfg_dsi_vg_color_depth  :  2;
        unsigned int cfg_dsi_vg_dpmode       :  3;
        unsigned int cfg_dsi_vg_shutdn_req   :  1;
        unsigned int cfg_dsi_vg_colorm_req   :  1;
        unsigned int cfg_dsi_vg_hibernate_en :  1;
        unsigned int cfg_dsi_vg_hib_num      :  8;
        unsigned int reserved_0              : 14;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_intr_hnum : 16;
        unsigned int reserved_0           : 16;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_hsa : 16;
        unsigned int cfg_dsi_vg_hbp : 16;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_hact : 16;
        unsigned int cfg_dsi_vg_hfp  : 16;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_vsa : 16;
        unsigned int cfg_dsi_vg_vbp : 16;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_vact : 16;
        unsigned int cfg_dsi_vg_vfp  : 16;
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_vg_state :  9;
        unsigned int reserved_0   : 23;
    } reg;
} dsi_wrap_sctrl_dsi_vg_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_vg_err :  5;
        unsigned int reserved_0 : 27;
    } reg;
} dsi_wrap_sctrl_dsi_vg_err0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_ipi_if_sel :  1;
        unsigned int reserved_0         : 31;
    } reg;
} dsi_wrap_sctrl_dsi_ipi_if_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_te_trigger :  1;
        unsigned int cfg_vg_auto_tear_en   :  1;
        unsigned int cfg_vg_ddic_te_en     :  1;
        unsigned int reserved_0            : 29;
    } reg;
} dsi_wrap_sctrl_dsi_vg_te_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_doze_lane0_stopstate_mask :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} dsi_wrap_sctrl_dsi_doze_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_cdphy_dtb :  8;
        unsigned int reserved_0    : 24;
    } reg;
} dsi_wrap_sctrl_cdphy_dtb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_dsi : 32;
    } reg;
} dsi_wrap_sctrl_dsi_tsetpin_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_testpoint_data_sel :  3;
        unsigned int reserved_0             : 29;
    } reg;
} dsi_wrap_sctrl_dsi_tsetpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_clk_measure_enable :  1;
        unsigned int cfg_dsi_clk_measure_sel    :  3;
        unsigned int cfg_dsi_clk_measure_num    : 28;
    } reg;
} dsi_wrap_sctrl_dsi_clk_frequcr_measure_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_clk_measure_cnt : 32;
    } reg;
} dsi_wrap_sctrl_dsi_clk_frequcr_measure_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out_valid :  1;
        unsigned int reserved_0           : 31;
    } reg;
} dsi_wrap_sctrl_phy_mon_out_vld_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out0 : 32;
    } reg;
} dsi_wrap_sctrl_phy_mon_out0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out1 : 32;
    } reg;
} dsi_wrap_sctrl_phy_mon_out1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_halt_sel :  1;
        unsigned int reserved_0       : 31;
    } reg;
} dsi_wrap_sctrl_dsi_halt_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ohsync_enable    :  1;
        unsigned int cfg_ohsync_polar     :  1;
        unsigned int cfg_ohsync_delay_ind :  1;
        unsigned int reserved_0           : 29;
    } reg;
} dsi_wrap_sctrl_dsi_ohsync_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ohsync_len           : 10;
        unsigned int reserved_0               :  6;
        unsigned int cfg_ohsync_delay_pix_num : 16;
    } reg;
} dsi_wrap_sctrl_dsi_ohsync_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_xilinx_pll_lock    :  1;
        unsigned int dsi_xilinx_mmcm_lock   :  1;
        unsigned int dsi_xilinx_sys_rst_out :  1;
        unsigned int reserved_0             : 29;
    } reg;
} dsi_wrap_sctrl_dsi_fpga_xilinx_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_raw      :  1;
        unsigned int vg_frame_sync_raw       :  1;
        unsigned int dsi_ctrl_ulps_entry_raw :  1;
        unsigned int dsi_ctrl_ulps_exit_raw  :  1;
        unsigned int reserved_0              : 28;
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_raw      :  1;
        unsigned int vg_frame_sync_raw       :  1;
        unsigned int dsi_ctrl_ulps_entry_raw :  1;
        unsigned int dsi_ctrl_ulps_exit_raw  :  1;
        unsigned int reserved_0              : 28;
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_mask      :  1;
        unsigned int vg_frame_sync_mask       :  1;
        unsigned int dsi_ctrl_ulps_entry_mask :  1;
        unsigned int dsi_ctrl_ulps_exit_mask  :  1;
        unsigned int reserved_0               : 28;
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_status      :  1;
        unsigned int vg_frame_sync_status       :  1;
        unsigned int dsi_ctrl_ulps_entry_status :  1;
        unsigned int dsi_ctrl_ulps_exit_status  :  1;
        unsigned int reserved_0                 : 28;
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap_sctrl_rsv_reg : 32;
    } reg;
} dsi_wrap_sctrl_version_tail_t;

#endif
