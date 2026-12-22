/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dsi_wrap_sctrl
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 4KiB
 * GenerateDate : 2025-02-19 10:08:50
 * author/date  : 2024.2.28/Lixiaojie3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DSI_WRAP_SCTRL_REGIF_H__
#define __DSI_WRAP_SCTRL_REGIF_H__

#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG                              0x0000
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_MODE_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_MODE_MASK                              0x00000001 /* cfg_phy_mode, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE0_SHIFT                 1
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE0_MASK                  0x00000002 /* cfg_phy_forcetxstopmode0, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE1_SHIFT                 2
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE1_MASK                  0x00000004 /* cfg_phy_forcetxstopmode1, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE2_SHIFT                 3
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE2_MASK                  0x00000008 /* cfg_phy_forcetxstopmode2, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE3_SHIFT                 4
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE3_MASK                  0x00000010 /* cfg_phy_forcetxstopmode3, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE_DCK_SHIFT              5
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCETXSTOPMODE_DCK_MASK               0x00000020 /* cfg_phy_forcetxstopmode_dck, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_DCK_SHIFT                  6
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_DCK_MASK                   0x00000040 /* cfg_phy_forcerxmode_dck, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_SHIFT                      7
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_FORCERXMODE_MASK                       0x00000080 /* cfg_phy_forcerxmode, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_LANE0_TURNDISABLE_SHIFT                8
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_LANE0_TURNDISABLE_MASK                 0x00000100 /* cfg_phy_lane0_turndisable, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_0_SHIFT                  9
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_0_MASK                   0x00000e00 /* cfg_phy_txsynctypehs0_0, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_0_SHIFT                  12
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_0_MASK                   0x00007000 /* cfg_phy_txsynctypehs1_0, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_1_SHIFT                  15
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_1_MASK                   0x00038000 /* cfg_phy_txsynctypehs0_1, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_1_SHIFT                  18
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_1_MASK                   0x001c0000 /* cfg_phy_txsynctypehs1_1, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_2_SHIFT                  21
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS0_2_MASK                   0x00e00000 /* cfg_phy_txsynctypehs0_2, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_2_SHIFT                  24
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXSYNCTYPEHS1_2_MASK                   0x07000000 /* cfg_phy_txsynctypehs1_2, RW, 3 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXHSIDLECLKHS_SHIFT                    27
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TXHSIDLECLKHS_MASK                     0x08000000 /* cfg_phy_txhsidleclkhs, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_BIST_EN_SHIFT                          28
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_BIST_EN_MASK                           0x10000000 /* cfg_phy_bist_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_CONT_EN_SHIFT                          29
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_CONT_EN_MASK                           0x20000000 /* cfg_phy_cont_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TEST_STOP_CLK_EN_SHIFT                 30
#define DSI_WRAP_SCTRL_PHY_TOP_IF_CFG_CFG_PHY_TEST_STOP_CLK_EN_MASK                  0x40000000 /* cfg_phy_test_stop_clk_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0                                0x0010
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_SHIFT                              0
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_READY_MASK                               0x00000001 /* cfg_phy_ready, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_SHIFT                               1
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_LOCK_MASK                                0x00000002 /* cfg_pll_lock, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_OK_SHIFT                            2
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_OK_MASK                             0x00000004 /* cfg_phy_bist_ok, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_DONE_SHIFT                          3
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PHY_BIST_DONE_MASK                           0x00000008 /* cfg_phy_bist_done, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_VPL_DET_SHIFT                            4
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_PLL_VPL_DET_MASK                             0x00000010 /* cfg_pll_vpl_det, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_TXHSIDLECLKREADYHS_SHIFT                     5
#define DSI_WRAP_SCTRL_PHY_STATUS_0_CFG_TXHSIDLECLKREADYHS_MASK                      0x00000020 /* cfg_txhsidleclkreadyhs, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1                                0x0014
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE0_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE0_MASK                              0x00000001 /* cfg_stopstate0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE1_SHIFT                             1
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE1_MASK                              0x00000002 /* cfg_stopstate1, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE2_SHIFT                             2
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE2_MASK                              0x00000004 /* cfg_stopstate2, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE3_SHIFT                             3
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE3_MASK                              0x00000008 /* cfg_stopstate3, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE_DCK_SHIFT                          4
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_STOPSTATE_DCK_MASK                           0x00000010 /* cfg_stopstate_dck, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT0_SHIFT                         8
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT0_MASK                          0x00000100 /* cfg_ulpsactivenot0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT1_SHIFT                         9
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT1_MASK                          0x00000200 /* cfg_ulpsactivenot1, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT2_SHIFT                         10
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT2_MASK                          0x00000400 /* cfg_ulpsactivenot2, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT3_SHIFT                         11
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT3_MASK                          0x00000800 /* cfg_ulpsactivenot3, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT_DCK_SHIFT                      12
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_ULPSACTIVENOT_DCK_MASK                       0x00001000 /* cfg_ulpsactivenot_dck, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION0_SHIFT                             16
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION0_MASK                              0x00010000 /* cfg_direction0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION1_SHIFT                             17
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION1_MASK                              0x00020000 /* cfg_direction1, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION2_SHIFT                             18
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION2_MASK                              0x00040000 /* cfg_direction2, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION3_SHIFT                             19
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_DIRECTION3_MASK                              0x00080000 /* cfg_direction3, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS0_SHIFT                             20
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS0_MASK                              0x00100000 /* cfg_txreadyhs0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS1_SHIFT                             21
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS1_MASK                              0x00200000 /* cfg_txreadyhs1, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS2_SHIFT                             22
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS2_MASK                              0x00400000 /* cfg_txreadyhs2, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS3_SHIFT                             23
#define DSI_WRAP_SCTRL_PHY_STATUS_1_CFG_TXREADYHS3_MASK                              0x00800000 /* cfg_txreadyhs3, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2                                0x0018
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_PHY_PARITY_ERROR_SHIFT                       0
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_PHY_PARITY_ERROR_MASK                        0x00000001 /* cfg_phy_parity_error, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRESC0_SHIFT                                1
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRESC0_MASK                                 0x00000002 /* cfg_erresc0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRSYNCESC0_SHIFT                            2
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRSYNCESC0_MASK                             0x00000004 /* cfg_errsyncesc0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTROL0_SHIFT                            3
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTROL0_MASK                             0x00000008 /* cfg_errcontrol0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP0_0_SHIFT                     4
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP0_0_MASK                      0x00000010 /* cfg_errcontentionlp0_0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP1_0_SHIFT                     5
#define DSI_WRAP_SCTRL_PHY_STATUS_2_CFG_ERRCONTENTIONLP1_0_MASK                      0x00000020 /* cfg_errcontentionlp1_0, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0                                0x0020
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_ATB_SENSE_SEL_SHIFT                      0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_ATB_SENSE_SEL_MASK                       0x00000001 /* cfg_pll_atb_sense_sel, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CPBIAS_CNTRL_SHIFT                       1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CPBIAS_CNTRL_MASK                        0x000000fe /* cfg_pll_cpbias_cntrl, RW, 7 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_GMP_CNTRL_SHIFT                          8
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_GMP_CNTRL_MASK                           0x00000300 /* cfg_pll_gmp_cntrl, RW, 2 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CLKSEL_SHIFT                             10
#define DSI_WRAP_SCTRL_PHY_PLL_CFG0_CFG_PLL_CLKSEL_MASK                              0x00000c00 /* cfg_pll_clksel, RW, 2 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1                                0x0024
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_GP_CLKEN_SHIFT                           0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_GP_CLKEN_MASK                            0x00000001 /* cfg_pll_gp_clken, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_INT_CNTRL_SHIFT                          1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_INT_CNTRL_MASK                           0x0000007e /* cfg_pll_int_cntrl, RW, 6 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_M_SHIFT                                  7
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_M_MASK                                   0x0007ff80 /* cfg_pll_m, RW, 12 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_OPMODE_SHIFT                            19
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_OPMODE_MASK                             0x00f80000 /* cfg_mpll_opmode, RW, 5 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_N_SHIFT                                  24
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_PLL_N_MASK                                   0x3f000000 /* cfg_pll_n, RW, 6 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_PRG_32_SHIFT                            30
#define DSI_WRAP_SCTRL_PHY_PLL_CFG1_CFG_MPLL_PRG_32_MASK                             0x40000000 /* cfg_mpll_prg_32, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG2                                0x0028
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3                                0x002c
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_PROP_CNTRL_SHIFT                         0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_PROP_CNTRL_MASK                          0x0000003f /* cfg_pll_prop_cntrl, RW, 6 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH1_SHIFT                                6
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH1_MASK                                 0x0000ffc0 /* cfg_pll_th1, RW, 10 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH2_SHIFT                                16
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH2_MASK                                 0x00ff0000 /* cfg_pll_th2, RW, 8 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH3_SHIFT                                24
#define DSI_WRAP_SCTRL_PHY_PLL_CFG3_CFG_PLL_TH3_MASK                                 0xff000000 /* cfg_pll_th3, RW, 8 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4                                0x0030
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_VCO_CNTRL_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_VCO_CNTRL_MASK                           0x0000003f /* cfg_pll_vco_cntrl, RW, 6 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_CLKOUTEN_LEFT_SHIFT                      6
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_CLKOUTEN_LEFT_MASK                       0x00000040 /* cfg_pll_clkouten_left, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_MEAS_IV_SHIFT                            7
#define DSI_WRAP_SCTRL_PHY_PLL_CFG4_CFG_PLL_MEAS_IV_MASK                             0x01ffff80 /* cfg_pll_meas_iv, RW, 18 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5                                0x0034
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRACN_UPDATE_EN_SHIFT                   0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRACN_UPDATE_EN_MASK                    0x00000001 /* cfg_mpll_fracn_update_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SSC_EN_SHIFT                            1
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SSC_EN_MASK                             0x00000002 /* cfg_mpll_ssc_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRAC_EN_SHIFT                           2
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_FRAC_EN_MASK                            0x00000004 /* cfg_mpll_frac_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SPREAD_TYPE_SHIFT                       3
#define DSI_WRAP_SCTRL_PHY_PLL_CFG5_CFG_MPLL_SPREAD_TYPE_MASK                        0x00000018 /* cfg_mpll_spread_type, RW, 2 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6                                0x0038
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6_CFG_MPLL_SSC_PEAK_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG6_CFG_MPLL_SSC_PEAK_MASK                           0x000fffff /* cfg_mpll_ssc_peak, RW, 20 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7                                0x003c
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7_CFG_MPLL_STEPSIZE_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG7_CFG_MPLL_STEPSIZE_MASK                           0x001fffff /* cfg_mpll_stepsize, RW, 21 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8                                0x0040
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_MINT_SHIFT                              0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_MINT_MASK                               0x00000fff /* cfg_mpll_mint, RW, 12 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_FRAC_QUOT_SHIFT                         12
#define DSI_WRAP_SCTRL_PHY_PLL_CFG8_CFG_MPLL_FRAC_QUOT_MASK                          0x0ffff000 /* cfg_mpll_frac_quot, RW, 16 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9                                0x0044
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_REM_SHIFT                          0
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_REM_MASK                           0x0000ffff /* cfg_mpll_frac_rem, RW, 16 bit */
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_DEN_SHIFT                          16
#define DSI_WRAP_SCTRL_PHY_PLL_CFG9_CFG_MPLL_FRAC_DEN_MASK                           0xffff0000 /* cfg_mpll_frac_den, RW, 16 bit */
#define DSI_WRAP_SCTRL_PHY_CONT_DATA                               0x0048
#define DSI_WRAP_SCTRL_PHY_CONT_DATA_CFG_CONT_DATA_SHIFT                             0
#define DSI_WRAP_SCTRL_PHY_CONT_DATA_CFG_CONT_DATA_MASK                              0x000007ff /* cfg_cont_data, RO, 11 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0                                 0x0050
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_EN_SHIFT                               0
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_EN_MASK                                0x00000001 /* cfg_dsi_vg_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_OPMODE_SHIFT                           1
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_OPMODE_MASK                            0x00000002 /* cfg_dsi_vg_opmode, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLOR_DEPTH_SHIFT                      2
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLOR_DEPTH_MASK                       0x0000000c /* cfg_dsi_vg_color_depth, RW, 2 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_DPMODE_SHIFT                           4
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_DPMODE_MASK                            0x00000070 /* cfg_dsi_vg_dpmode, RW, 3 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_SHUTDN_REQ_SHIFT                       7
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_SHUTDN_REQ_MASK                        0x00000080 /* cfg_dsi_vg_shutdn_req, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLORM_REQ_SHIFT                       8
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_COLORM_REQ_MASK                        0x00000100 /* cfg_dsi_vg_colorm_req, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIBERNATE_EN_SHIFT                     9
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIBERNATE_EN_MASK                      0x00000200 /* cfg_dsi_vg_hibernate_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIB_NUM_SHIFT                          10
#define DSI_WRAP_SCTRL_DSI_VG_CFG0_CFG_DSI_VG_HIB_NUM_MASK                           0x0003fc00 /* cfg_dsi_vg_hib_num, RW, 8 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG1                                 0x0054
#define DSI_WRAP_SCTRL_DSI_VG_CFG1_CFG_DSI_VG_INTR_HNUM_SHIFT                        0
#define DSI_WRAP_SCTRL_DSI_VG_CFG1_CFG_DSI_VG_INTR_HNUM_MASK                         0x0000ffff /* cfg_dsi_vg_intr_hnum, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG2                                 0x0058
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HSA_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HSA_MASK                               0x0000ffff /* cfg_dsi_vg_hsa, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HBP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG2_CFG_DSI_VG_HBP_MASK                               0xffff0000 /* cfg_dsi_vg_hbp, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG3                                 0x005c
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HACT_SHIFT                             0
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HACT_MASK                              0x0000ffff /* cfg_dsi_vg_hact, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HFP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG3_CFG_DSI_VG_HFP_MASK                               0xffff0000 /* cfg_dsi_vg_hfp, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG4                                 0x0060
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VSA_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VSA_MASK                               0x0000ffff /* cfg_dsi_vg_vsa, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VBP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG4_CFG_DSI_VG_VBP_MASK                               0xffff0000 /* cfg_dsi_vg_vbp, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG5                                 0x0064
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VACT_SHIFT                             0
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VACT_MASK                              0x0000ffff /* cfg_dsi_vg_vact, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VFP_SHIFT                              16
#define DSI_WRAP_SCTRL_DSI_VG_CFG5_CFG_DSI_VG_VFP_MASK                               0xffff0000 /* cfg_dsi_vg_vfp, RW, 16 bit */
#define DSI_WRAP_SCTRL_DSI_VG_STATE0                               0x0068
#define DSI_WRAP_SCTRL_DSI_VG_STATE0_DSI_VG_STATE_SHIFT                              0
#define DSI_WRAP_SCTRL_DSI_VG_STATE0_DSI_VG_STATE_MASK                               0x000001ff /* dsi_vg_state, RO, 9 bit */
#define DSI_WRAP_SCTRL_DSI_VG_ERR0                                 0x006c
#define DSI_WRAP_SCTRL_DSI_VG_ERR0_DSI_VG_ERR_SHIFT                                  0
#define DSI_WRAP_SCTRL_DSI_VG_ERR0_DSI_VG_ERR_MASK                                   0x0000001f /* dsi_vg_err, RO, 5 bit */
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL                              0x0070
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL_CFG_DSI_IPI_IF_SEL_SHIFT                       0
#define DSI_WRAP_SCTRL_DSI_IPI_IF_SEL_CFG_DSI_IPI_IF_SEL_MASK                        0x00000001 /* cfg_dsi_ipi_if_sel, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE                              0x0074
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_DSI_VG_TE_TRIGGER_SHIFT                    0 /* cfg_dsi_vg_te_trigger, W1P, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_AUTO_TEAR_EN_SHIFT                      1
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_AUTO_TEAR_EN_MASK                       0x00000002 /* cfg_vg_auto_tear_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_DDIC_TE_EN_SHIFT                        2
#define DSI_WRAP_SCTRL_DSI_VG_TE_MODE_CFG_VG_DDIC_TE_EN_MASK                         0x00000004 /* cfg_vg_ddic_te_en, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL                               0x0080
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL_CFG_DSI_DOZE_LANE0_STOPSTATE_MASK_SHIFT         0
#define DSI_WRAP_SCTRL_DSI_DOZE_CTRL_CFG_DSI_DOZE_LANE0_STOPSTATE_MASK_MASK          0x00000001 /* cfg_dsi_doze_lane0_stopstate_mask, RW, 1 bit */
#define DSI_WRAP_SCTRL_CDPHY_DTB                                   0x0090
#define DSI_WRAP_SCTRL_CDPHY_DTB_CFG_CDPHY_DTB_SHIFT                                 0
#define DSI_WRAP_SCTRL_CDPHY_DTB_CFG_CDPHY_DTB_MASK                                  0x000000ff /* cfg_cdphy_dtb, RO, 8 bit */
#define DSI_WRAP_SCTRL_DSI_TSETPIN                                 0x009c
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL                             0x00a0
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL_CFG_TESTPOINT_DATA_SEL_SHIFT                  0
#define DSI_WRAP_SCTRL_DSI_TSETPIN_SEL_CFG_TESTPOINT_DATA_SEL_MASK                   0x00000007 /* cfg_testpoint_data_sel, RW, 3 bit */
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE                     0x00b0
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_ENABLE_SHIFT      0
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_ENABLE_MASK       0x00000001 /* cfg_dsi_clk_measure_enable, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_SEL_SHIFT         1
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_SEL_MASK          0x0000000e /* cfg_dsi_clk_measure_sel, RW, 3 bit */
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_NUM_SHIFT         4
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_CFG_DSI_CLK_MEASURE_NUM_MASK          0xfffffff0 /* cfg_dsi_clk_measure_num, RW, 28 bit */
#define DSI_WRAP_SCTRL_DSI_CLK_FREQUCR_MEASURE_R                   0x00b4
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD                             0x00e0
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD_ST_PHY_MON_OUT_VALID_SHIFT                    0
#define DSI_WRAP_SCTRL_PHY_MON_OUT_VLD_ST_PHY_MON_OUT_VALID_MASK                     0x00000001 /* st_phy_mon_out_valid, RO, 1 bit */
#define DSI_WRAP_SCTRL_PHY_MON_OUT0                                0x00e4
#define DSI_WRAP_SCTRL_PHY_MON_OUT1                                0x00e8
#define DSI_WRAP_SCTRL_DSI_HALT_SEL                                0x00f4
#define DSI_WRAP_SCTRL_DSI_HALT_SEL_CFG_DSI_HALT_SEL_SHIFT                           0
#define DSI_WRAP_SCTRL_DSI_HALT_SEL_CFG_DSI_HALT_SEL_MASK                            0x00000001 /* cfg_dsi_halt_sel, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0                             0x0100
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_ENABLE_SHIFT                       0
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_ENABLE_MASK                        0x00000001 /* cfg_ohsync_enable, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_POLAR_SHIFT                        1
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_POLAR_MASK                         0x00000002 /* cfg_ohsync_polar, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_DELAY_IND_SHIFT                    2
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG0_CFG_OHSYNC_DELAY_IND_MASK                     0x00000004 /* cfg_ohsync_delay_ind, RW, 1 bit */
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1                             0x0104
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_LEN_SHIFT                          0
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_LEN_MASK                           0x000003ff /* cfg_ohsync_len, RW, 10 bit */
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_DELAY_PIX_NUM_SHIFT                16
#define DSI_WRAP_SCTRL_DSI_OHSYNC_CFG1_CFG_OHSYNC_DELAY_PIX_NUM_MASK                 0xffff0000 /* cfg_ohsync_delay_pix_num, RW, 16 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW                  0x0200
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_VG_TE_TRRIGGER_RAW_SHIFT           0 /* vg_te_trrigger_raw, W1C, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_VG_FRAME_SYNC_RAW_SHIFT            1 /* vg_frame_sync_raw, W1C, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_DSI_CTRL_ULPS_ENTRY_RAW_SHIFT      2 /* dsi_ctrl_ulps_entry_raw, W1C, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_RAW_DSI_CTRL_ULPS_EXIT_RAW_SHIFT       3 /* dsi_ctrl_ulps_exit_raw, W1C, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE                0x0204
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_VG_TE_TRRIGGER_RAW_SHIFT         0 /* vg_te_trrigger_raw, W1S, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_VG_FRAME_SYNC_RAW_SHIFT          1 /* vg_frame_sync_raw, W1S, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_DSI_CTRL_ULPS_ENTRY_RAW_SHIFT    2 /* dsi_ctrl_ulps_entry_raw, W1S, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_FORCE_DSI_CTRL_ULPS_EXIT_RAW_SHIFT     3 /* dsi_ctrl_ulps_exit_raw, W1S, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK                 0x0208
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_TE_TRRIGGER_MASK_SHIFT         0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_TE_TRRIGGER_MASK_MASK          0x00000001 /* vg_te_trrigger_mask, RW, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_FRAME_SYNC_MASK_SHIFT          1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_VG_FRAME_SYNC_MASK_MASK           0x00000002 /* vg_frame_sync_mask, RW, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_ENTRY_MASK_SHIFT    2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_ENTRY_MASK_MASK     0x00000004 /* dsi_ctrl_ulps_entry_mask, RW, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_EXIT_MASK_SHIFT     3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_MASK_DSI_CTRL_ULPS_EXIT_MASK_MASK      0x00000008 /* dsi_ctrl_ulps_exit_mask, RW, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS               0x020c
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_TE_TRRIGGER_STATUS_SHIFT     0
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_TE_TRRIGGER_STATUS_MASK      0x00000001 /* vg_te_trrigger_status, RO, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_FRAME_SYNC_STATUS_SHIFT      1
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_VG_FRAME_SYNC_STATUS_MASK       0x00000002 /* vg_frame_sync_status, RO, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_ENTRY_STATUS_SHIFT 2
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_ENTRY_STATUS_MASK  0x00000004 /* dsi_ctrl_ulps_entry_status, RO, 1 bit */
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_EXIT_STATUS_SHIFT 3
#define DSI_WRAP_SCTRL_INTR_DSI_WRAP_MISC_INT_STATUS_DSI_CTRL_ULPS_EXIT_STATUS_MASK  0x00000008 /* dsi_ctrl_ulps_exit_status, RO, 1 bit */
#define DSI_WRAP_SCTRL_VERSION_TAIL                                0x0ffc



/**
  * @union       dsi_wrap_sctrl_phy_top_if_cfg_t
  * @address     0x0000
  * @brief       PHY_TOP_IF_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_mode                :  1; /* RW, reset: 0x0, Phy mode sel\n0:D Phy\n1:C Phy */
        unsigned int cfg_phy_forcetxstopmode0    :  1; /* RW, reset: 0x0, Force lane module into transmit mode/generate stop state.(Active State: high) */
        unsigned int cfg_phy_forcetxstopmode1    :  1; /* RW, reset: 0x0, Force lane module into transmit mode/generate stop state.(Active State: high) */
        unsigned int cfg_phy_forcetxstopmode2    :  1; /* RW, reset: 0x0, Force lane module into transmit mode/generate stop state.(Active State: high) */
        unsigned int cfg_phy_forcetxstopmode3    :  1; /* RW, reset: 0x0, Force lane module into transmit mode/generate stop state.(Active State: high) */
        unsigned int cfg_phy_forcetxstopmode_dck :  1; /* RW, reset: 0x0, Dphy clock lane force lane/trio module into transmit mode/generate stop state.(Active State: high) */
        unsigned int cfg_phy_forcerxmode_dck     :  1; /* RW, reset: 0x0, Dphy clock lane force lane/trio module into receive mode/wait for stop state.(Active State: high) */
        unsigned int cfg_phy_forcerxmode         :  1; /* RW, reset: 0x0, Force lane module into reveive mode/wait for stop state.(Active State: high) */
        unsigned int cfg_phy_lane0_turndisable   :  1; /* RW, reset: 0x0, disable lane0 turn-around.(1:disable lane0 turnaround; 0:enable lane0 turnaround) */
        unsigned int cfg_phy_txsynctypehs0_0     :  3; /* RW, reset: 0x0, HS command to choose the sync type. */
        unsigned int cfg_phy_txsynctypehs1_0     :  3; /* RW, reset: 0x0, HS command to choose the sync type. */
        unsigned int cfg_phy_txsynctypehs0_1     :  3; /* RW, reset: 0x0, HS command to choose the sync type. */
        unsigned int cfg_phy_txsynctypehs1_1     :  3; /* RW, reset: 0x0, HS command to choose the sync type. */
        unsigned int cfg_phy_txsynctypehs0_2     :  3; /* RW, reset: 0x0, HS command to choose the sync type. */
        unsigned int cfg_phy_txsynctypehs1_2     :  3; /* RW, reset: 0x0, HS command to choose the sync type.\nSync Type 0: 3444440 \nSync Type 1: 3444441 \nSync Type 2: 3444442 \nSync Type 3: 3444443 \nSync Type 4: 3444444 */
        unsigned int cfg_phy_txhsidleclkhs       :  1; /* RW, reset: 0x0, reserved for future use */
        unsigned int cfg_phy_bist_en             :  1; /* RW, reset: 0x0, bist test enable */
        unsigned int cfg_phy_cont_en             :  1; /* RW, reset: 0x0, cont test enable */
        unsigned int cfg_phy_test_stop_clk_en    :  1; /* RW, reset: 0x0, test stop clk enable */
        unsigned int reserved_0                  :  1; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_top_if_cfg_t;
/**
  * @union       dsi_wrap_sctrl_phy_status_0_t
  * @address     0x0010
  * @brief       PHY_STATUS_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_ready          :  1; /* RO, reset: 0x0, phy ready status.If assert to 1,ind phy is ready to tx.(Active State: high) */
        unsigned int cfg_pll_lock           :  1; /* RO, reset: 0x0, pll lock ind */
        unsigned int cfg_phy_bist_ok        :  1; /* RO, reset: 0x0, phy bist OK ind */
        unsigned int cfg_phy_bist_done      :  1; /* RO, reset: 0x0, phy bist done ind */
        unsigned int cfg_pll_vpl_det        :  1; /* RO, reset: 0x0, signal from vpl detector.Vpl 1 when pll is present.(Active State: high) */
        unsigned int cfg_txhsidleclkreadyhs :  1; /* RO, reset: 0x0, reserved for future use */
        unsigned int reserved_0             : 26; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_status_0_t;
/**
  * @union       dsi_wrap_sctrl_phy_status_1_t
  * @address     0x0014
  * @brief       PHY_STATUS_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_stopstate0        :  1; /* RO, reset: 0x0, lane0 is in stop state(Active State: high) */
        unsigned int cfg_stopstate1        :  1; /* RO, reset: 0x0, lane1 is in stop state(Active State: high) */
        unsigned int cfg_stopstate2        :  1; /* RO, reset: 0x0, lane2 is in stop state(Active State: high) */
        unsigned int cfg_stopstate3        :  1; /* RO, reset: 0x0, lane3 is in stop state(Active State: high) */
        unsigned int cfg_stopstate_dck     :  1; /* RO, reset: 0x0, Clk lane is in stop state(Active State: high) */
        unsigned int reserved_0            :  3; /* NA, Reserved */
        unsigned int cfg_ulpsactivenot0    :  1; /* RO, reset: 0x0, Lane0 ULPS not active(Active State: low) */
        unsigned int cfg_ulpsactivenot1    :  1; /* RO, reset: 0x0, Lane1 ULPS not active(Active State: low) */
        unsigned int cfg_ulpsactivenot2    :  1; /* RO, reset: 0x0, Lane2 ULPS not active(Active State: low) */
        unsigned int cfg_ulpsactivenot3    :  1; /* RO, reset: 0x0, Lane3 ULPS not active(Active State: low) */
        unsigned int cfg_ulpsactivenot_dck :  1; /* RO, reset: 0x0, Clk lane ULPS not active(Active State: low) */
        unsigned int reserved_1            :  3; /* NA, Reserved */
        unsigned int cfg_direction0        :  1; /* RO, reset: 0x0, tx/rx direction(0:output;1:input) */
        unsigned int cfg_direction1        :  1; /* RO, reset: 0x0, tx/rx direction(0:output;1:input) */
        unsigned int cfg_direction2        :  1; /* RO, reset: 0x0, tx/rx direction(0:output;1:input) */
        unsigned int cfg_direction3        :  1; /* RO, reset: 0x0, tx/rx direction(0:output;1:input) */
        unsigned int cfg_txreadyhs0        :  1; /* RO, reset: 0x0, HS tx ready of lane0(Active State: high) */
        unsigned int cfg_txreadyhs1        :  1; /* RO, reset: 0x0, HS tx ready of lane1(Active State: high) */
        unsigned int cfg_txreadyhs2        :  1; /* RO, reset: 0x0, HS tx ready of lane2(Active State: high) */
        unsigned int cfg_txreadyhs3        :  1; /* RO, reset: 0x0, HS tx ready of lane3(Active State: high) */
        unsigned int reserved_2            :  8; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_status_1_t;
/**
  * @union       dsi_wrap_sctrl_phy_status_2_t
  * @address     0x0018
  * @brief       PHY_STATUS_2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_parity_error   :  1; /* RO, reset: 0x0, reg map parity error(Active State: high) */
        unsigned int cfg_erresc0            :  1; /* RO, reset: 0x0, Lane0 escape entry error(Active State: high) */
        unsigned int cfg_errsyncesc0        :  1; /* RO, reset: 0x0, Lane0 lp data tx sync error(Active State: high) */
        unsigned int cfg_errcontrol0        :  1; /* RO, reset: 0x0, this active high signal is asserted when an incorrect line state sequence is detected(Active State: high) */
        unsigned int cfg_errcontentionlp0_0 :  1; /* RO, reset: 0x0, lp0 contention error of lane0(Active State: high) */
        unsigned int cfg_errcontentionlp1_0 :  1; /* RO, reset: 0x0, lp1 contention error of lane0(Active State: high) */
        unsigned int reserved_0             : 26; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_status_2_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg0_t
  * @address     0x0020
  * @brief       PHY_PLL_CFG0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_atb_sense_sel :  1; /* RW, reset: 0x0, Connects internal atb bus to external bus */
        unsigned int cfg_pll_cpbias_cntrl  :  7; /* RW, reset: 0x00, Charge Pump(Active State: High)\n6:selects regulator doubler internal clk\n5:enable high speed VCO\n4:DLL mode 90 enable\n3:enable vreg for clk path\n2:Override ring cntrl in reset\n1:Enables maximum filtering on CP prop\n0:SPO calibration enable */
        unsigned int cfg_pll_gmp_cntrl     :  2; /* RW, reset: 0x0, controls V2L currents sources(Active State: High)\n00:5 sources on\n01:10 sources on\n10:20 sources on\n11:40 sources on */
        unsigned int cfg_pll_clksel        :  2; /* RW, reset: 0x0, pll output bufs enable */
        unsigned int reserved_0            : 20; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg0_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg1_t
  * @address     0x0024
  * @brief       PHY_PLL_CFG1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_gp_clken  :  1; /* RW, reset: 0x0, enable signal for clkout_gp clk(should be only asserted after lock)(Active State: High) */
        unsigned int cfg_pll_int_cntrl :  6; /* RW, reset: 0x00, integral charge pump control(Active State: High) */
        unsigned int cfg_pll_m         : 12; /* RW, reset: 0x000, controls the feedback multiplication ratio M(Active State: High) */
        unsigned int cfg_mpll_opmode   :  5; /* RW, reset: 0x10, set for CDPHY operation(5’b10000) */
        unsigned int cfg_pll_n         :  6; /* RW, reset: 0x00, controls the input frequency division ratio N(Active State: High) */
        unsigned int cfg_mpll_prg_32   :  1; /* RW, reset: 0x0, mpll_prg[32] */
        unsigned int reserved_0        :  1; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg1_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg2_t
  * @address     0x0028
  * @brief       PHY_PLL_CFG2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_prg : 32; /* RW, reset: 0x00000000, 32:30:dac_in[2:0]\n29:CP regulator output gain\n28:controls CP sens sw bypass\n27:26:control inut current multiplication in vregs\nEtc… */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg2_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg3_t
  * @address     0x002c
  * @brief       PHY_PLL_CFG3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_prop_cntrl :  6; /* RW, reset: 0x00, proportional charge pump control */
        unsigned int cfg_pll_th1        : 10; /* RW, reset: 0x000, lock detector phase error threshold */
        unsigned int cfg_pll_th2        :  8; /* RW, reset: 0x00, lock filter length */
        unsigned int cfg_pll_th3        :  8; /* RW, reset: 0x00, unlock filter length */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg3_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg4_t
  * @address     0x0030
  * @brief       PHY_PLL_CFG4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pll_vco_cntrl     :  6; /* RW, reset: 0x00, VCO operation range,needs to be set accordingly to conf file\n5:3 control of output divider\n000:2;001:4;010:8;\n011:16;100:32;101:64;\n2:0 control vco caps; */
        unsigned int cfg_pll_clkouten_left :  1; /* RW, reset: 0x0, enable signal for clkout0,90_left active 1(Active State: High) */
        unsigned int cfg_pll_meas_iv       : 18; /* RW, reset: 0x00000, 17:16,controls clk path regulator gain\n15,controls v2i cascodes to work modes:0-resistor;1:cascode;\n14:12,regulator internal ring-oscilator frequency adjust\nEtc… */
        unsigned int reserved_0            :  7; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg4_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg5_t
  * @address     0x0034
  * @brief       PHY_PLL_CFG5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_fracn_update_en :  1; /* RW, reset: 0x0, controls signals allowing to load the new settings into the \nInternal regs when operating PLL in frac mode.(Active State: High) */
        unsigned int cfg_mpll_ssc_en          :  1; /* RW, reset: 0x0, reserved(Active State: High) */
        unsigned int cfg_mpll_frac_en         :  1; /* RW, reset: 0x0, enable fractional mode(Active State: High) */
        unsigned int cfg_mpll_spread_type     :  2; /* RW, reset: 0x0, reserved */
        unsigned int reserved_0               : 27; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg5_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg6_t
  * @address     0x0038
  * @brief       PHY_PLL_CFG6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_ssc_peak : 20; /* RW, reset: 0x00000, reserved */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg6_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg7_t
  * @address     0x003c
  * @brief       PHY_PLL_CFG7
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_stepsize : 21; /* RW, reset: 0x000000, reserved */
        unsigned int reserved_0        : 11; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg7_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg8_t
  * @address     0x0040
  * @brief       PHY_PLL_CFG8
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_mint      : 12; /* RW, reset: 0x000, feedback divider that will be modulated(Active State: High) */
        unsigned int cfg_mpll_frac_quot : 16; /* RW, reset: 0x0000, quotient to be used when frac functionality is turned on(Active State: High) */
        unsigned int reserved_0         :  4; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg8_t;
/**
  * @union       dsi_wrap_sctrl_phy_pll_cfg9_t
  * @address     0x0044
  * @brief       PHY_PLL_CFG9
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mpll_frac_rem : 16; /* RW, reset: 0x0000, remainder to be used when frac func is turned on(Active State: High) */
        unsigned int cfg_mpll_frac_den : 16; /* RW, reset: 0x0000, denominator to be used when frac func is turned on(Active State: High) */
    } reg;
} dsi_wrap_sctrl_phy_pll_cfg9_t;
/**
  * @union       dsi_wrap_sctrl_phy_cont_data_t
  * @address     0x0048
  * @brief       PHY_CONT_DATA
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_cont_data : 11; /* RO, reset: 0x000, IO continuity data */
        unsigned int reserved_0    : 21; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_cont_data_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg0_t
  * @address     0x0050
  * @brief       dsi vg config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_en           :  1; /* RW, reset: 0x0, vg enable(Active State: high) */
        unsigned int cfg_dsi_vg_opmode       :  1; /* RW, reset: 0x0, set for vg opration mode \n1’b0:Video Mode\n1’b1:Data Stream Mode */
        unsigned int cfg_dsi_vg_color_depth  :  2; /* RW, reset: 0x0, set for vg color depth\n2’b00:RGB-6bits\n2’b01:RGB-8bits\n2’b10:RGB-10bits\n2’b11:Reserved */
        unsigned int cfg_dsi_vg_dpmode       :  3; /* RW, reset: 0x0, set for vg display mode\n3’d0:Horizontal Color Bars\n3’d1:Pure Red Images\n3’d2:Pure Green Images\n3’d3:Pure Blue Images\n3’d4:Checkboard Images */
        unsigned int cfg_dsi_vg_shutdn_req   :  1; /* RW, reset: 0x0, vg shutdn command require(Active State: high) */
        unsigned int cfg_dsi_vg_colorm_req   :  1; /* RW, reset: 0x0, vg colorm command require(Active State: high) */
        unsigned int cfg_dsi_vg_hibernate_en :  1; /* RW, reset: 0x0, vg hibernate enable(Active State: high) */
        unsigned int cfg_dsi_vg_hib_num      :  8; /* RW, reset: 0x00, set for vg hibernate frame number */
        unsigned int reserved_0              : 14; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg0_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg1_t
  * @address     0x0054
  * @brief       dsi vg config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_intr_hnum : 16; /* RW, reset: 0x0000, set for vg interrupt line number */
        unsigned int reserved_0           : 16; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg1_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg2_t
  * @address     0x0058
  * @brief       dsi vg config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_hsa : 16; /* RW, reset: 0x0000, set for vg dsi_hsa timing parameter */
        unsigned int cfg_dsi_vg_hbp : 16; /* RW, reset: 0x0000, set for vg dsi_hbp timing parameter */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg2_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg3_t
  * @address     0x005c
  * @brief       dsi vg config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_hact : 16; /* RW, reset: 0x0000, set for vg dsi_hact timing parameter */
        unsigned int cfg_dsi_vg_hfp  : 16; /* RW, reset: 0x0000, set for vg dsi_hfp timing parameter */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg3_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg4_t
  * @address     0x0060
  * @brief       dsi vg config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_vsa : 16; /* RW, reset: 0x0000, set for vg dsi_vsa timing parameter */
        unsigned int cfg_dsi_vg_vbp : 16; /* RW, reset: 0x0000, set for vg dsi_vbp timing parameter */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg4_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_cfg5_t
  * @address     0x0064
  * @brief       dsi vg config5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_vact : 16; /* RW, reset: 0x0000, set for vg dsi_vact timing parameter */
        unsigned int cfg_dsi_vg_vfp  : 16; /* RW, reset: 0x0000, set for vg dsi_vfp timing parameter */
    } reg;
} dsi_wrap_sctrl_dsi_vg_cfg5_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_state0_t
  * @address     0x0068
  * @brief       dsi vg state0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_vg_state :  9; /* RO, reset: 0x001, vg state\n[8]:DS_END\n[7]:DS_TEAR\n[6]:DS_TANSFER\n[5]:DS_START\n[4]:VID_VFP\n[3]:VID_VACT\n[2]:VID_VBP\n[1]:VID_VSA\n[0]:IDLE */
        unsigned int reserved_0   : 23; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_vg_state0_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_err0_t
  * @address     0x006c
  * @brief       dsi vg err0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_vg_err :  5; /* RO, reset: 0x00, vg err\n[4]:HALT_ERR\n当配置为Video mode启动IVG模块后，输入反压信号halt拉高时会置位。\n[3]:DS_CMD_ERR\n当配置为Data Stream mode启动后，输入信号ipi_hibernate_st拉高时置位。\n[2]:VID_CMD_ERR\n当配置为Video Mode启动后，输入信号ipi_tear_st拉高时置位。\n[1]:MODE_ERR\n配置为Data Stream Mode启动时，配置显示命令，或hibernate_en拉高时置位；\n配置为Video Mode启动时，当ipi_tear_en拉高时置位；\n可配置中断行号大于总行数时置位；\n配置色深无对应时置位。\n[0]:TIMING_ERR:\nVideo Mode下行定时或VACT参数小于9，场定时参数VFP小于2时置位。\nData Stream Mode下VACT参数或HACT参数小于9时置位。 */
        unsigned int reserved_0 : 27; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_vg_err0_t;
/**
  * @union       dsi_wrap_sctrl_dsi_ipi_if_sel_t
  * @address     0x0070
  * @brief       DSI_IPI_IF_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_ipi_if_sel :  1; /* RW, reset: 0x0, Select the source of the IPI interface */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_ipi_if_sel_t;
/**
  * @union       dsi_wrap_sctrl_dsi_vg_te_mode_t
  * @address     0x0074
  * @brief       VG TE MODE SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_vg_te_trigger :  1; /* W1P, reset: 0x0, set vg te trigger */
        unsigned int cfg_vg_auto_tear_en   :  1; /* RW, reset: 0x0, vg auto tear effect enable(Active State: high) */
        unsigned int cfg_vg_ddic_te_en     :  1; /* RW, reset: 0x0, vg ddic te mode en */
        unsigned int reserved_0            : 29; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_vg_te_mode_t;
/**
  * @union       dsi_wrap_sctrl_dsi_doze_ctrl_t
  * @address     0x0080
  * @brief       DSI_DOZE_REQ_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_doze_lane0_stopstate_mask :  1; /* RW, reset: 0x0, Quasi static sig\n0:unmask lane0_stopstate;\n1:mask lane0_stopstate; */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_doze_ctrl_t;
/**
  * @union       dsi_wrap_sctrl_cdphy_dtb_t
  * @address     0x0090
  * @brief       cdphy dtb debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_cdphy_dtb :  8; /* RO, reset: 0x00, cdphy dtb data for debug */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_cdphy_dtb_t;
/**
  * @union       dsi_wrap_sctrl_dsi_tsetpin_t
  * @address     0x009c
  * @brief       DSI_TSETPIN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_dsi : 32; /* RO, reset: 0x00000000, testpin信号回读 */
    } reg;
} dsi_wrap_sctrl_dsi_tsetpin_t;
/**
  * @union       dsi_wrap_sctrl_dsi_tsetpin_sel_t
  * @address     0x00a0
  * @brief       DSI_TSETPIN_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_testpoint_data_sel :  3; /* RW, reset: 0x0, tp data sel\n0:sel ipi data;\n1:sel ppi data;\n2:sel DTB data;\n3:sel mon data[30:0]  & mon data valid;\n4:sel mon data[61:31] & mon data valid;\nOthers:reserved */
        unsigned int reserved_0             : 29; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_tsetpin_sel_t;
/**
  * @union       dsi_wrap_sctrl_dsi_clk_frequcr_measure_t
  * @address     0x00b0
  * @brief       dsi function clk debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_clk_measure_enable :  1; /* RW, reset: 0x0, dsi function clk measure debug enable\nPclk is the freq measure clk */
        unsigned int cfg_dsi_clk_measure_sel    :  3; /* RW, reset: 0x0, 0:sel ipi clk;\n1:sel sys clk;\n2:sel hstx clk;\n3:sel lprx clk;\n4:sel lptx clk;\n5:sel pllout 90 left; */
        unsigned int cfg_dsi_clk_measure_num    : 28; /* RW, reset: 0x0000000, ref clk num */
    } reg;
} dsi_wrap_sctrl_dsi_clk_frequcr_measure_t;
/**
  * @union       dsi_wrap_sctrl_dsi_clk_frequcr_measure_r_t
  * @address     0x00b4
  * @brief       dsi function clk debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_clk_measure_cnt : 32; /* RO, reset: 0x00000000, function clk cnt */
    } reg;
} dsi_wrap_sctrl_dsi_clk_frequcr_measure_r_t;
/**
  * @union       dsi_wrap_sctrl_phy_mon_out_vld_t
  * @address     0x00e0
  * @brief       dsi phy mon out valid
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out_valid :  1; /* RO, reset: 0x0, status of mon out valid */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_phy_mon_out_vld_t;
/**
  * @union       dsi_wrap_sctrl_phy_mon_out0_t
  * @address     0x00e4
  * @brief       dsi phy mon out0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out0 : 32; /* RO, reset: 0x00000000, mon out[31:0] */
    } reg;
} dsi_wrap_sctrl_phy_mon_out0_t;
/**
  * @union       dsi_wrap_sctrl_phy_mon_out1_t
  * @address     0x00e8
  * @brief       dsi phy mon out1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_phy_mon_out1 : 32; /* RO, reset: 0x00000000, mon out[63:32] */
    } reg;
} dsi_wrap_sctrl_phy_mon_out1_t;
/**
  * @union       dsi_wrap_sctrl_dsi_halt_sel_t
  * @address     0x00f4
  * @brief       DSI_HALT_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_halt_sel :  1; /* RW, reset: 0x0, Dsi halt sel\n0:sel af;\n1:sel half full; */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_halt_sel_t;
/**
  * @union       dsi_wrap_sctrl_dsi_ohsync_cfg0_t
  * @address     0x0100
  * @brief       dsi_ohsync_cofig0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ohsync_enable    :  1; /* RW, reset: 0x0, dsi ohsync enable */
        unsigned int cfg_ohsync_polar     :  1; /* RW, reset: 0x0, 0:follow dpu tmg;\n1:reverse dpu tmg; */
        unsigned int cfg_ohsync_delay_ind :  1; /* RW, reset: 0x0, 0:ohsync not delay 1 line\n1:ohsync delay 1lien; */
        unsigned int reserved_0           : 29; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_dsi_ohsync_cfg0_t;
/**
  * @union       dsi_wrap_sctrl_dsi_ohsync_cfg1_t
  * @address     0x0104
  * @brief       dsi_ohsync_cofig1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ohsync_len           : 10; /* RW, reset: 0x000, cfg ohsync len */
        unsigned int reserved_0               :  6; /* NA, Reserved */
        unsigned int cfg_ohsync_delay_pix_num : 16; /* RW, reset: 0x0000, cfg ohsync delay */
    } reg;
} dsi_wrap_sctrl_dsi_ohsync_cfg1_t;
/**
  * @union       dsi_wrap_sctrl_intr_dsi_wrap_misc_int_raw_t
  * @address     0x0200
  * @brief       DSI_WRAP MISC INT RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_raw      :  1; /* W1C, reset: 0x0,  raw, default 0 */
        unsigned int vg_frame_sync_raw       :  1; /* W1C, reset: 0x0,  raw, default 0 */
        unsigned int dsi_ctrl_ulps_entry_raw :  1; /* W1C, reset: 0x0,  raw, default 0 */
        unsigned int dsi_ctrl_ulps_exit_raw  :  1; /* W1C, reset: 0x0,  raw, default 0 */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_raw_t;
/**
  * @union       dsi_wrap_sctrl_intr_dsi_wrap_misc_int_force_t
  * @address     0x0204
  * @brief       DSI_WRAP MISC INT RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_raw      :  1; /* W1S, reset: 0x0,  force, write 1 set, debug use */
        unsigned int vg_frame_sync_raw       :  1; /* W1S, reset: 0x0,  force, write 1 set, debug use */
        unsigned int dsi_ctrl_ulps_entry_raw :  1; /* W1S, reset: 0x0,  force, write 1 set, debug use */
        unsigned int dsi_ctrl_ulps_exit_raw  :  1; /* W1S, reset: 0x0,  force, write 1 set, debug use */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_force_t;
/**
  * @union       dsi_wrap_sctrl_intr_dsi_wrap_misc_int_mask_t
  * @address     0x0208
  * @brief       DSI_WRAP MISC INT RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_mask      :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int vg_frame_sync_mask       :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int dsi_ctrl_ulps_entry_mask :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int dsi_ctrl_ulps_exit_mask  :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int reserved_0               : 28; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_mask_t;
/**
  * @union       dsi_wrap_sctrl_intr_dsi_wrap_misc_int_status_t
  * @address     0x020c
  * @brief       DSI_WRAP MISC INT RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vg_te_trrigger_status      :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int vg_frame_sync_status       :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int dsi_ctrl_ulps_entry_status :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int dsi_ctrl_ulps_exit_status  :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int reserved_0                 : 28; /* NA, reserved */
    } reg;
} dsi_wrap_sctrl_intr_dsi_wrap_misc_int_status_t;
/**
  * @union       dsi_wrap_sctrl_version_tail_t
  * @address     0x0ffc
  * @brief       VERSION_TAIL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap_sctrl_rsv_reg : 32; /* RW, reset: 0x5a5a5a5a,  */
    } reg;
} dsi_wrap_sctrl_version_tail_t;


#endif /* __DSI_WRAP_SCTRL_REGIF_H__ */
