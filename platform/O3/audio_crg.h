/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for audio_crg
 *
 */

#ifndef __AUDIO_CRG_REGIF_H__
#define __AUDIO_CRG_REGIF_H__

#define AUDIO_CRG_CLKDIV1                   0x1000
#define AUDIO_CRG_CLKDIV1_DIV_CLK_AUD_NOC_DATA_SHIFT                             0
#define AUDIO_CRG_CLKDIV1_DIV_CLK_AUD_NOC_DATA_MASK                              0x0000003f
#define AUDIO_CRG_CLKDIV1_DIV_CLK_AUD_NOC_CFG_SHIFT                              8
#define AUDIO_CRG_CLKDIV1_DIV_CLK_AUD_NOC_CFG_MASK                               0x00003f00
#define AUDIO_CRG_CLKDIV2                   0x1008
#define AUDIO_CRG_CLKDIV2_SC_GT_CLK_AUD_TIMER0_SHIFT                             6
#define AUDIO_CRG_CLKDIV2_SC_GT_CLK_AUD_TIMER0_MASK                              0x00000040
#define AUDIO_CRG_CLKDIV2_DIV_CLK_AUD_TIMER0_SHIFT                               8
#define AUDIO_CRG_CLKDIV2_DIV_CLK_AUD_TIMER0_MASK                                0x00003f00
#define AUDIO_CRG_CLKDIV3                   0x100c
#define AUDIO_CRG_CLKDIV3_DIV_CLK_AUD_I2S9_FIR_SHIFT                             0
#define AUDIO_CRG_CLKDIV3_DIV_CLK_AUD_I2S9_FIR_MASK                              0x0000003f
#define AUDIO_CRG_CLKDIV3_SC_GT_CLK_AUD_I2S9_SHIFT                               6
#define AUDIO_CRG_CLKDIV3_SC_GT_CLK_AUD_I2S9_MASK                                0x00000040
#define AUDIO_CRG_CLKDIV3_DIV_CLK_AUD_I2S9_SHIFT                                 8
#define AUDIO_CRG_CLKDIV3_DIV_CLK_AUD_I2S9_MASK                                  0x00000300
#define AUDIO_CRG_CLKDIV4                   0x1010
#define AUDIO_CRG_CLKDIV4_DIV_CLK_AUDIF_I2S10_FIR_SHIFT                          0
#define AUDIO_CRG_CLKDIV4_DIV_CLK_AUDIF_I2S10_FIR_MASK                           0x0000003f
#define AUDIO_CRG_CLKDIV4_SC_GT_CLK_AUDIF_I2S10_SHIFT                            6
#define AUDIO_CRG_CLKDIV4_SC_GT_CLK_AUDIF_I2S10_MASK                             0x00000040
#define AUDIO_CRG_CLKDIV4_DIV_CLK_AUDIF_I2S10_SHIFT                              8
#define AUDIO_CRG_CLKDIV4_DIV_CLK_AUDIF_I2S10_MASK                               0x00000300
#define AUDIO_CRG_CLKDIV5                   0x1014
#define AUDIO_CRG_CLKDIV5_DIV_CLK_AUDIF_I2S11_FIR_SHIFT                          0
#define AUDIO_CRG_CLKDIV5_DIV_CLK_AUDIF_I2S11_FIR_MASK                           0x0000003f
#define AUDIO_CRG_CLKDIV5_SC_GT_CLK_AUDIF_I2S11_SHIFT                            6
#define AUDIO_CRG_CLKDIV5_SC_GT_CLK_AUDIF_I2S11_MASK                             0x00000040
#define AUDIO_CRG_CLKDIV5_DIV_CLK_AUDIF_I2S11_SHIFT                              8
#define AUDIO_CRG_CLKDIV5_DIV_CLK_AUDIF_I2S11_MASK                               0x00000300
#define AUDIO_CRG_CLKDIV6                   0x1018
#define AUDIO_CRG_CLKDIV6_DIV_CLK_AUDIF_I2S12_FIR_SHIFT                          0
#define AUDIO_CRG_CLKDIV6_DIV_CLK_AUDIF_I2S12_FIR_MASK                           0x0000003f
#define AUDIO_CRG_CLKDIV6_SC_GT_CLK_AUDIF_I2S12_SHIFT                            6
#define AUDIO_CRG_CLKDIV6_SC_GT_CLK_AUDIF_I2S12_MASK                             0x00000040
#define AUDIO_CRG_CLKDIV6_DIV_CLK_AUDIF_I2S12_SHIFT                              8
#define AUDIO_CRG_CLKDIV6_DIV_CLK_AUDIF_I2S12_MASK                               0x00000300
#define AUDIO_CRG_CLKDIV7                   0x101c
#define AUDIO_CRG_CLKDIV7_DIV_CLK_AUDIF_I2S13_FIR_SHIFT                          0
#define AUDIO_CRG_CLKDIV7_DIV_CLK_AUDIF_I2S13_FIR_MASK                           0x0000003f
#define AUDIO_CRG_CLKDIV7_SC_GT_CLK_AUDIF_I2S13_SHIFT                            6
#define AUDIO_CRG_CLKDIV7_SC_GT_CLK_AUDIF_I2S13_MASK                             0x00000040
#define AUDIO_CRG_CLKDIV7_DIV_CLK_AUDIF_I2S13_SHIFT                              8
#define AUDIO_CRG_CLKDIV7_DIV_CLK_AUDIF_I2S13_MASK                               0x00000300
#define AUDIO_CRG_CLKDIV8                   0x1020
#define AUDIO_CRG_CLKDIV8_DIV_CLK_AUDIF_I2S14_FIR_SHIFT                          0
#define AUDIO_CRG_CLKDIV8_DIV_CLK_AUDIF_I2S14_FIR_MASK                           0x0000003f
#define AUDIO_CRG_CLKDIV8_SC_GT_CLK_AUDIF_I2S14_SHIFT                            6
#define AUDIO_CRG_CLKDIV8_SC_GT_CLK_AUDIF_I2S14_MASK                             0x00000040
#define AUDIO_CRG_CLKDIV8_DIV_CLK_AUDIF_I2S14_SHIFT                              8
#define AUDIO_CRG_CLKDIV8_DIV_CLK_AUDIF_I2S14_MASK                               0x00000300
#define AUDIO_CRG_CLKDIV9                   0x1024
#define AUDIO_CRG_CLKDIV9_DIV_CLK_AUD_I2S0_FIR_SHIFT                             0
#define AUDIO_CRG_CLKDIV9_DIV_CLK_AUD_I2S0_FIR_MASK                              0x0000003f
#define AUDIO_CRG_CLKDIV9_SC_GT_CLK_AUD_I2S0_SHIFT                               6
#define AUDIO_CRG_CLKDIV9_SC_GT_CLK_AUD_I2S0_MASK                                0x00000040
#define AUDIO_CRG_CLKDIV9_DIV_CLK_AUD_I2S0_SHIFT                                 8
#define AUDIO_CRG_CLKDIV9_DIV_CLK_AUD_I2S0_MASK                                  0x00000300
#define AUDIO_CRG_CLKDIV10                  0x1028
#define AUDIO_CRG_CLKDIV10_DIV_CLK_AUD_I2S1_FIR_SHIFT                            0
#define AUDIO_CRG_CLKDIV10_DIV_CLK_AUD_I2S1_FIR_MASK                             0x0000003f
#define AUDIO_CRG_CLKDIV10_SC_GT_CLK_AUD_I2S1_SHIFT                              6
#define AUDIO_CRG_CLKDIV10_SC_GT_CLK_AUD_I2S1_MASK                               0x00000040
#define AUDIO_CRG_CLKDIV10_DIV_CLK_AUD_I2S1_SHIFT                                8
#define AUDIO_CRG_CLKDIV10_DIV_CLK_AUD_I2S1_MASK                                 0x00000300
#define AUDIO_CRG_CLKDIV11                  0x102c
#define AUDIO_CRG_CLKDIV11_DIV_CLK_AUD_I2S2_FIR_SHIFT                            0
#define AUDIO_CRG_CLKDIV11_DIV_CLK_AUD_I2S2_FIR_MASK                             0x0000003f
#define AUDIO_CRG_CLKDIV11_SC_GT_CLK_AUD_I2S2_SHIFT                              6
#define AUDIO_CRG_CLKDIV11_SC_GT_CLK_AUD_I2S2_MASK                               0x00000040
#define AUDIO_CRG_CLKDIV11_DIV_CLK_AUD_I2S2_SHIFT                                8
#define AUDIO_CRG_CLKDIV11_DIV_CLK_AUD_I2S2_MASK                                 0x00000300
#define AUDIO_CRG_CLKDIV12                  0x1030
#define AUDIO_CRG_CLKDIV12_DIV_CLK_AUD_I2S3_FIR_SHIFT                            0
#define AUDIO_CRG_CLKDIV12_DIV_CLK_AUD_I2S3_FIR_MASK                             0x0000003f
#define AUDIO_CRG_CLKDIV12_SC_GT_CLK_AUD_I2S3_SHIFT                              6
#define AUDIO_CRG_CLKDIV12_SC_GT_CLK_AUD_I2S3_MASK                               0x00000040
#define AUDIO_CRG_CLKDIV12_DIV_CLK_AUD_I2S3_SHIFT                                8
#define AUDIO_CRG_CLKDIV12_DIV_CLK_AUD_I2S3_MASK                                 0x00000300
#define AUDIO_CRG_CLKDIV13                  0x1034
#define AUDIO_CRG_CLKDIV13_DIV_CLK_AUD_I2S4_FIR_SHIFT                            0
#define AUDIO_CRG_CLKDIV13_DIV_CLK_AUD_I2S4_FIR_MASK                             0x0000003f
#define AUDIO_CRG_CLKDIV13_SC_GT_CLK_AUD_I2S4_SHIFT                              6
#define AUDIO_CRG_CLKDIV13_SC_GT_CLK_AUD_I2S4_MASK                               0x00000040
#define AUDIO_CRG_CLKDIV13_DIV_CLK_AUD_I2S4_SHIFT                                8
#define AUDIO_CRG_CLKDIV13_DIV_CLK_AUD_I2S4_MASK                                 0x00000300
#define AUDIO_CRG_CLKDIV14                  0x1038
#define AUDIO_CRG_CLKDIV14_DIV_CLK_AUD_I2S5_FIR_SHIFT                            0
#define AUDIO_CRG_CLKDIV14_DIV_CLK_AUD_I2S5_FIR_MASK                             0x0000003f
#define AUDIO_CRG_CLKDIV14_SC_GT_CLK_AUD_I2S5_SHIFT                              6
#define AUDIO_CRG_CLKDIV14_SC_GT_CLK_AUD_I2S5_MASK                               0x00000040
#define AUDIO_CRG_CLKDIV14_DIV_CLK_AUD_I2S5_SHIFT                                8
#define AUDIO_CRG_CLKDIV14_DIV_CLK_AUD_I2S5_MASK                                 0x00000300
#define AUDIO_CRG_CLKDIV15                  0x103c
#define AUDIO_CRG_CLKDIV15_DIV_CLK_AUD_D_PATH_PDM0_SHIFT                         0
#define AUDIO_CRG_CLKDIV15_DIV_CLK_AUD_D_PATH_PDM0_MASK                          0x0000003f
#define AUDIO_CRG_CLKDIV15_SC_GT_CLK_AUD_D_PATH_PDM0_SHIFT                       6
#define AUDIO_CRG_CLKDIV15_SC_GT_CLK_AUD_D_PATH_PDM0_MASK                        0x00000040
#define AUDIO_CRG_CLKDIV16                  0x1040
#define AUDIO_CRG_CLKDIV16_DIV_CLK_AUD_D_PATH_PDM1_SHIFT                         0
#define AUDIO_CRG_CLKDIV16_DIV_CLK_AUD_D_PATH_PDM1_MASK                          0x0000003f
#define AUDIO_CRG_CLKDIV16_SC_GT_CLK_AUD_D_PATH_PDM1_SHIFT                       6
#define AUDIO_CRG_CLKDIV16_SC_GT_CLK_AUD_D_PATH_PDM1_MASK                        0x00000040
#define AUDIO_CRG_CLKDIV17                  0x1044
#define AUDIO_CRG_CLKDIV17_DIV_CLK_AUD_D_PATH_PDM2_SHIFT                         0
#define AUDIO_CRG_CLKDIV17_DIV_CLK_AUD_D_PATH_PDM2_MASK                          0x0000003f
#define AUDIO_CRG_CLKDIV17_SC_GT_CLK_AUD_D_PATH_PDM2_SHIFT                       6
#define AUDIO_CRG_CLKDIV17_SC_GT_CLK_AUD_D_PATH_PDM2_MASK                        0x00000040
#define AUDIO_CRG_PERISTAT0                 0x1080
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_NOC_DATA_SHIFT                      2
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_NOC_DATA_MASK                       0x00000004
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_NOC_CFG_SHIFT                       3
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_NOC_CFG_MASK                        0x00000008
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S9_FIR_SHIFT                      4
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S9_FIR_MASK                       0x00000010
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S9_SHIFT                          5
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S9_MASK                           0x00000020
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S10_FIR_SHIFT                   6
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S10_FIR_MASK                    0x00000040
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S10_SHIFT                       7
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S10_MASK                        0x00000080
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S11_FIR_SHIFT                   8
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S11_FIR_MASK                    0x00000100
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S11_SHIFT                       9
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S11_MASK                        0x00000200
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S12_FIR_SHIFT                   10
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S12_FIR_MASK                    0x00000400
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S12_SHIFT                       11
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S12_MASK                        0x00000800
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S13_FIR_SHIFT                   12
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S13_FIR_MASK                    0x00001000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S13_SHIFT                       13
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S13_MASK                        0x00002000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S14_FIR_SHIFT                   14
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S14_FIR_MASK                    0x00004000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S14_SHIFT                       15
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUDIF_I2S14_MASK                        0x00008000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S0_FIR_SHIFT                      16
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S0_FIR_MASK                       0x00010000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S0_SHIFT                          17
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S0_MASK                           0x00020000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S1_FIR_SHIFT                      18
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S1_FIR_MASK                       0x00040000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S1_SHIFT                          19
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S1_MASK                           0x00080000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S2_FIR_SHIFT                      20
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S2_FIR_MASK                       0x00100000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S2_SHIFT                          21
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S2_MASK                           0x00200000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S3_FIR_SHIFT                      22
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S3_FIR_MASK                       0x00400000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S3_SHIFT                          23
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S3_MASK                           0x00800000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S4_FIR_SHIFT                      24
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S4_FIR_MASK                       0x01000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S4_SHIFT                          25
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S4_MASK                           0x02000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S5_FIR_SHIFT                      26
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S5_FIR_MASK                       0x04000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S5_SHIFT                          27
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_I2S5_MASK                           0x08000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM0_SHIFT                   28
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM0_MASK                    0x10000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM1_SHIFT                   29
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM1_MASK                    0x20000000
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM2_SHIFT                   30
#define AUDIO_CRG_PERISTAT0_DIV_DONE_CLK_AUD_D_PATH_PDM2_MASK                    0x40000000
#define AUDIO_CRG_CLKSEL0                   0x1090
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_CORE_SHIFT                                 0
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_CORE_MASK                                  0x00000001
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_NNE_SHIFT                                  1
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_NNE_MASK                                   0x00000002
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_TIMER0_SHIFT                               2
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_TIMER0_MASK                                0x00000004
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S10_SHIFT                              3
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S10_MASK                               0x00000008
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S11_SHIFT                              4
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S11_MASK                               0x00000010
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S12_SHIFT                              5
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S12_MASK                               0x00000020
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S13_SHIFT                              6
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S13_MASK                               0x00000040
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S14_SHIFT                              7
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUDIF_I2S14_MASK                               0x00000080
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S0_SHIFT                                 8
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S0_MASK                                  0x00000100
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S1_SHIFT                                 9
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S1_MASK                                  0x00000200
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S2_SHIFT                                 10
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S2_MASK                                  0x00000400
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S3_SHIFT                                 11
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S3_MASK                                  0x00000800
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S4_SHIFT                                 12
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S4_MASK                                  0x00001000
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S5_SHIFT                                 13
#define AUDIO_CRG_CLKSEL0_SEL_CLK_AUD_I2S5_MASK                                  0x00002000
#define AUDIO_CRG_PERISTAT1                 0x1094
#define AUDIO_CRG_PERISTAT1_SW_ACK_CLK_AUD_CORE_SHIFT                            0
#define AUDIO_CRG_PERISTAT1_SW_ACK_CLK_AUD_CORE_MASK                             0x00000003
#define AUDIO_CRG_PERISTAT1_SW_ACK_CLK_AUD_NNE_SHIFT                             2
#define AUDIO_CRG_PERISTAT1_SW_ACK_CLK_AUD_NNE_MASK                              0x0000000c
#define AUDIO_CRG_CLKGT0_SET                0x10a0
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_CORE0_SHIFT                              0
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DBG_CORE0_SHIFT                         1
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_NNE_SHIFT                                2
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_CORE1_SHIFT                              3
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DBG_CORE1_SHIFT                         4
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DMMU0_SLV_SHIFT                         6
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DMMU1_SLV_SHIFT                         7
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DMMU2_SLV_SHIFT                         8
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_NOC_CORE0_SHIFT                          9
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_NOC_NNE_SHIFT                            10
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_NOC_CORE1_SHIFT                          11
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_DMA_SHIFT                                13
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_DMA_SHIFT                               14
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_UART0_SHIFT                              15
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_UART0_SHIFT                             16
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_UART1_SHIFT                              17
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_UART1_SHIFT                             18
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_WDT0_SHIFT                               19
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_WDT0_SHIFT                              20
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_WDT1_SHIFT                               21
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_WDT1_SHIFT                              22
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_AUD_TIMER_SHIFT                             23
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_TIMER0_SHIFT                             24
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_TIMER1_SHIFT                             25
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_TIMER2_SHIFT                             26
#define AUDIO_CRG_CLKGT0_SET_GT_CLK_AUD_TIMER3_SHIFT                             27
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_PERF_MON0_SHIFT                             28
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_PERF_MON1_SHIFT                             29
#define AUDIO_CRG_CLKGT0_SET_GT_PCLK_PERF_MON2_SHIFT                             30
#define AUDIO_CRG_CLKGT0_CLR                0x10a4
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_CORE0_SHIFT                              0
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DBG_CORE0_SHIFT                         1
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_NNE_SHIFT                                2
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_CORE1_SHIFT                              3
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DBG_CORE1_SHIFT                         4
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DMMU0_SLV_SHIFT                         6
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DMMU1_SLV_SHIFT                         7
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DMMU2_SLV_SHIFT                         8
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_NOC_CORE0_SHIFT                          9
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_NOC_NNE_SHIFT                            10
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_NOC_CORE1_SHIFT                          11
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_DMA_SHIFT                                13
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_DMA_SHIFT                               14
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_UART0_SHIFT                              15
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_UART0_SHIFT                             16
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_UART1_SHIFT                              17
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_UART1_SHIFT                             18
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_WDT0_SHIFT                               19
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_WDT0_SHIFT                              20
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_WDT1_SHIFT                               21
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_WDT1_SHIFT                              22
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_AUD_TIMER_SHIFT                             23
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_TIMER0_SHIFT                             24
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_TIMER1_SHIFT                             25
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_TIMER2_SHIFT                             26
#define AUDIO_CRG_CLKGT0_CLR_GT_CLK_AUD_TIMER3_SHIFT                             27
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_PERF_MON0_SHIFT                             28
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_PERF_MON1_SHIFT                             29
#define AUDIO_CRG_CLKGT0_CLR_GT_PCLK_PERF_MON2_SHIFT                             30
#define AUDIO_CRG_CLKGT0_READ               0x10a8
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_CORE0_SHIFT                             0
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_CORE0_MASK                              0x00000001
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DBG_CORE0_SHIFT                        1
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DBG_CORE0_MASK                         0x00000002
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NNE_SHIFT                               2
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NNE_MASK                                0x00000004
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_CORE1_SHIFT                             3
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_CORE1_MASK                              0x00000008
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DBG_CORE1_SHIFT                        4
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DBG_CORE1_MASK                         0x00000010
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU0_SLV_SHIFT                        6
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU0_SLV_MASK                         0x00000040
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU1_SLV_SHIFT                        7
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU1_SLV_MASK                         0x00000080
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU2_SLV_SHIFT                        8
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMMU2_SLV_MASK                         0x00000100
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CORE0_SHIFT                         9
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CORE0_MASK                          0x00000200
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_NNE_SHIFT                           10
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_NNE_MASK                            0x00000400
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CORE1_SHIFT                         11
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CORE1_MASK                          0x00000800
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_DMA_SHIFT                               13
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_DMA_MASK                                0x00002000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMA_SHIFT                              14
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_DMA_MASK                               0x00004000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_UART0_SHIFT                             15
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_UART0_MASK                              0x00008000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_UART0_SHIFT                            16
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_UART0_MASK                             0x00010000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_UART1_SHIFT                             17
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_UART1_MASK                              0x00020000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_UART1_SHIFT                            18
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_UART1_MASK                             0x00040000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_WDT0_SHIFT                              19
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_WDT0_MASK                               0x00080000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_WDT0_SHIFT                             20
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_WDT0_MASK                              0x00100000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_WDT1_SHIFT                              21
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_WDT1_MASK                               0x00200000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_WDT1_SHIFT                             22
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_WDT1_MASK                              0x00400000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_TIMER_SHIFT                            23
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_AUD_TIMER_MASK                             0x00800000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER0_SHIFT                            24
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER0_MASK                             0x01000000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER1_SHIFT                            25
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER1_MASK                             0x02000000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER2_SHIFT                            26
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER2_MASK                             0x04000000
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER3_SHIFT                            27
#define AUDIO_CRG_CLKGT0_READ_GT_CLK_AUD_TIMER3_MASK                             0x08000000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON0_SHIFT                            28
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON0_MASK                             0x10000000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON1_SHIFT                            29
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON1_MASK                             0x20000000
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON2_SHIFT                            30
#define AUDIO_CRG_CLKGT0_READ_GT_PCLK_PERF_MON2_MASK                             0x40000000
#define AUDIO_CRG_CLKST2                    0x10ac
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_CORE0_SHIFT                                  0
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_CORE0_MASK                                   0x00000001
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DBG_CORE0_SHIFT                             1
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DBG_CORE0_MASK                              0x00000002
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NNE_SHIFT                                    2
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NNE_MASK                                     0x00000004
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_CORE1_SHIFT                                  3
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_CORE1_MASK                                   0x00000008
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DBG_CORE1_SHIFT                             4
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DBG_CORE1_MASK                              0x00000010
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU0_SLV_SHIFT                             6
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU0_SLV_MASK                              0x00000040
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU1_SLV_SHIFT                             7
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU1_SLV_MASK                              0x00000080
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU2_SLV_SHIFT                             8
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMMU2_SLV_MASK                              0x00000100
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_CORE0_SHIFT                              9
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_CORE0_MASK                               0x00000200
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_NNE_SHIFT                                10
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_NNE_MASK                                 0x00000400
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_CORE1_SHIFT                              11
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_NOC_CORE1_MASK                               0x00000800
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_DMA_SHIFT                                    13
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_DMA_MASK                                     0x00002000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMA_SHIFT                                   14
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_DMA_MASK                                    0x00004000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_UART0_SHIFT                                  15
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_UART0_MASK                                   0x00008000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_UART0_SHIFT                                 16
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_UART0_MASK                                  0x00010000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_UART1_SHIFT                                  17
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_UART1_MASK                                   0x00020000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_UART1_SHIFT                                 18
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_UART1_MASK                                  0x00040000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_WDT0_SHIFT                                   19
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_WDT0_MASK                                    0x00080000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_WDT0_SHIFT                                  20
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_WDT0_MASK                                   0x00100000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_WDT1_SHIFT                                   21
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_WDT1_MASK                                    0x00200000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_WDT1_SHIFT                                  22
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_WDT1_MASK                                   0x00400000
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_TIMER_SHIFT                                 23
#define AUDIO_CRG_CLKST2_ST_PCLK_AUD_TIMER_MASK                                  0x00800000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER0_SHIFT                                 24
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER0_MASK                                  0x01000000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER1_SHIFT                                 25
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER1_MASK                                  0x02000000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER2_SHIFT                                 26
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER2_MASK                                  0x04000000
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER3_SHIFT                                 27
#define AUDIO_CRG_CLKST2_ST_CLK_AUD_TIMER3_MASK                                  0x08000000
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON0_SHIFT                                 28
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON0_MASK                                  0x10000000
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON1_SHIFT                                 29
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON1_MASK                                  0x20000000
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON2_SHIFT                                 30
#define AUDIO_CRG_CLKST2_ST_PCLK_PERF_MON2_MASK                                  0x40000000
#define AUDIO_CRG_CLKGT1_SET                0x10c0
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_SHIFT                                  0
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_SHIFT                                 1
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S10_SHIFT                            2
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_I2S10_SHIFT                           3
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S10_AUD2EXT_SHIFT                    4
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S11_SHIFT                            5
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_I2S11_SHIFT                           6
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S11_AUD2EXT_SHIFT                    7
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S12_SHIFT                            8
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_I2S12_SHIFT                           9
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S12_AUD2EXT_SHIFT                    10
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S13_SHIFT                            11
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_I2S13_SHIFT                           12
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S13_AUD2EXT_SHIFT                    13
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S14_SHIFT                            14
#define AUDIO_CRG_CLKGT1_SET_GT_PCLK_AUDIF_I2S14_SHIFT                           15
#define AUDIO_CRG_CLKGT1_SET_GT_CLK_AUDIF_I2S14_AUD2EXT_SHIFT                    16
#define AUDIO_CRG_CLKGT1_CLR                0x10c4
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_SHIFT                                  0
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_SHIFT                                 1
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S10_SHIFT                            2
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_I2S10_SHIFT                           3
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S10_AUD2EXT_SHIFT                    4
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S11_SHIFT                            5
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_I2S11_SHIFT                           6
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S11_AUD2EXT_SHIFT                    7
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S12_SHIFT                            8
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_I2S12_SHIFT                           9
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S12_AUD2EXT_SHIFT                    10
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S13_SHIFT                            11
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_I2S13_SHIFT                           12
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S13_AUD2EXT_SHIFT                    13
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S14_SHIFT                            14
#define AUDIO_CRG_CLKGT1_CLR_GT_PCLK_AUDIF_I2S14_SHIFT                           15
#define AUDIO_CRG_CLKGT1_CLR_GT_CLK_AUDIF_I2S14_AUD2EXT_SHIFT                    16
#define AUDIO_CRG_CLKGT1_READ               0x10c8
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_SHIFT                                 0
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_MASK                                  0x00000001
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_SHIFT                                1
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_MASK                                 0x00000002
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S10_SHIFT                           2
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S10_MASK                            0x00000004
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S10_SHIFT                          3
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S10_MASK                           0x00000008
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S10_AUD2EXT_SHIFT                   4
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S10_AUD2EXT_MASK                    0x00000010
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S11_SHIFT                           5
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S11_MASK                            0x00000020
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S11_SHIFT                          6
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S11_MASK                           0x00000040
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S11_AUD2EXT_SHIFT                   7
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S11_AUD2EXT_MASK                    0x00000080
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S12_SHIFT                           8
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S12_MASK                            0x00000100
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S12_SHIFT                          9
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S12_MASK                           0x00000200
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S12_AUD2EXT_SHIFT                   10
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S12_AUD2EXT_MASK                    0x00000400
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S13_SHIFT                           11
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S13_MASK                            0x00000800
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S13_SHIFT                          12
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S13_MASK                           0x00001000
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S13_AUD2EXT_SHIFT                   13
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S13_AUD2EXT_MASK                    0x00002000
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S14_SHIFT                           14
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S14_MASK                            0x00004000
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S14_SHIFT                          15
#define AUDIO_CRG_CLKGT1_READ_GT_PCLK_AUDIF_I2S14_MASK                           0x00008000
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S14_AUD2EXT_SHIFT                   16
#define AUDIO_CRG_CLKGT1_READ_GT_CLK_AUDIF_I2S14_AUD2EXT_MASK                    0x00010000
#define AUDIO_CRG_CLKST3                    0x10cc
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_SHIFT                                      0
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_MASK                                       0x00000001
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_SHIFT                                     1
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_MASK                                      0x00000002
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S10_SHIFT                                2
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S10_MASK                                 0x00000004
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S10_SHIFT                               3
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S10_MASK                                0x00000008
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S10_AUD2EXT_SHIFT                        4
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S10_AUD2EXT_MASK                         0x00000010
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S11_SHIFT                                5
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S11_MASK                                 0x00000020
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S11_SHIFT                               6
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S11_MASK                                0x00000040
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S11_AUD2EXT_SHIFT                        7
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S11_AUD2EXT_MASK                         0x00000080
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S12_SHIFT                                8
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S12_MASK                                 0x00000100
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S12_SHIFT                               9
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S12_MASK                                0x00000200
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S12_AUD2EXT_SHIFT                        10
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S12_AUD2EXT_MASK                         0x00000400
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S13_SHIFT                                11
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S13_MASK                                 0x00000800
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S13_SHIFT                               12
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S13_MASK                                0x00001000
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S13_AUD2EXT_SHIFT                        13
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S13_AUD2EXT_MASK                         0x00002000
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S14_SHIFT                                14
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S14_MASK                                 0x00004000
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S14_SHIFT                               15
#define AUDIO_CRG_CLKST3_ST_PCLK_AUDIF_I2S14_MASK                                0x00008000
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S14_AUD2EXT_SHIFT                        16
#define AUDIO_CRG_CLKST3_ST_CLK_AUDIF_I2S14_AUD2EXT_MASK                         0x00010000
#define AUDIO_CRG_CLKGT2_SET                0x10e0
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S9_SHIFT                               0
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S9_SHIFT                              1
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S0_SHIFT                               2
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S0_SHIFT                              3
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S0_AUD2EXT_SHIFT                       4
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S1_SHIFT                               5
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S1_SHIFT                              6
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S1_AUD2EXT_SHIFT                       7
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S2_SHIFT                               8
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S2_SHIFT                              9
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S2_AUD2EXT_SHIFT                       10
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S3_SHIFT                               11
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S3_SHIFT                              12
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S3_AUD2EXT_SHIFT                       13
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S4_SHIFT                               14
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S4_SHIFT                              15
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S4_AUD2EXT_SHIFT                       16
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S5_SHIFT                               17
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_I2S5_SHIFT                              18
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_I2S5_AUD2EXT_SHIFT                       19
#define AUDIO_CRG_CLKGT2_SET_GT_PCLK_AUD_D_PATH_SHIFT                            20
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_D_PATH_PDM0_SHIFT                        21
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_D_PATH_PDM1_SHIFT                        22
#define AUDIO_CRG_CLKGT2_SET_GT_CLK_AUD_D_PATH_PDM2_SHIFT                        23
#define AUDIO_CRG_CLKGT2_CLR                0x10e4
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S9_SHIFT                               0
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S9_SHIFT                              1
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S0_SHIFT                               2
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S0_SHIFT                              3
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S0_AUD2EXT_SHIFT                       4
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S1_SHIFT                               5
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S1_SHIFT                              6
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S1_AUD2EXT_SHIFT                       7
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S2_SHIFT                               8
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S2_SHIFT                              9
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S2_AUD2EXT_SHIFT                       10
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S3_SHIFT                               11
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S3_SHIFT                              12
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S3_AUD2EXT_SHIFT                       13
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S4_SHIFT                               14
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S4_SHIFT                              15
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S4_AUD2EXT_SHIFT                       16
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S5_SHIFT                               17
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_I2S5_SHIFT                              18
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_I2S5_AUD2EXT_SHIFT                       19
#define AUDIO_CRG_CLKGT2_CLR_GT_PCLK_AUD_D_PATH_SHIFT                            20
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_D_PATH_PDM0_SHIFT                        21
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_D_PATH_PDM1_SHIFT                        22
#define AUDIO_CRG_CLKGT2_CLR_GT_CLK_AUD_D_PATH_PDM2_SHIFT                        23
#define AUDIO_CRG_CLKGT2_READ               0x10e8
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S9_SHIFT                              0
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S9_MASK                               0x00000001
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S9_SHIFT                             1
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S9_MASK                              0x00000002
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S0_SHIFT                              2
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S0_MASK                               0x00000004
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S0_SHIFT                             3
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S0_MASK                              0x00000008
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S0_AUD2EXT_SHIFT                      4
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S0_AUD2EXT_MASK                       0x00000010
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S1_SHIFT                              5
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S1_MASK                               0x00000020
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S1_SHIFT                             6
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S1_MASK                              0x00000040
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S1_AUD2EXT_SHIFT                      7
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S1_AUD2EXT_MASK                       0x00000080
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S2_SHIFT                              8
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S2_MASK                               0x00000100
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S2_SHIFT                             9
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S2_MASK                              0x00000200
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S2_AUD2EXT_SHIFT                      10
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S2_AUD2EXT_MASK                       0x00000400
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S3_SHIFT                              11
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S3_MASK                               0x00000800
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S3_SHIFT                             12
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S3_MASK                              0x00001000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S3_AUD2EXT_SHIFT                      13
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S3_AUD2EXT_MASK                       0x00002000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S4_SHIFT                              14
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S4_MASK                               0x00004000
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S4_SHIFT                             15
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S4_MASK                              0x00008000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S4_AUD2EXT_SHIFT                      16
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S4_AUD2EXT_MASK                       0x00010000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S5_SHIFT                              17
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S5_MASK                               0x00020000
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S5_SHIFT                             18
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_I2S5_MASK                              0x00040000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S5_AUD2EXT_SHIFT                      19
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_I2S5_AUD2EXT_MASK                       0x00080000
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_D_PATH_SHIFT                           20
#define AUDIO_CRG_CLKGT2_READ_GT_PCLK_AUD_D_PATH_MASK                            0x00100000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM0_SHIFT                       21
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM0_MASK                        0x00200000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM1_SHIFT                       22
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM1_MASK                        0x00400000
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM2_SHIFT                       23
#define AUDIO_CRG_CLKGT2_READ_GT_CLK_AUD_D_PATH_PDM2_MASK                        0x00800000
#define AUDIO_CRG_CLKST4                    0x10ec
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S9_SHIFT                                   0
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S9_MASK                                    0x00000001
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S9_SHIFT                                  1
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S9_MASK                                   0x00000002
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S0_SHIFT                                   2
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S0_MASK                                    0x00000004
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S0_SHIFT                                  3
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S0_MASK                                   0x00000008
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S0_AUD2EXT_SHIFT                           4
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S0_AUD2EXT_MASK                            0x00000010
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S1_SHIFT                                   5
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S1_MASK                                    0x00000020
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S1_SHIFT                                  6
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S1_MASK                                   0x00000040
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S1_AUD2EXT_SHIFT                           7
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S1_AUD2EXT_MASK                            0x00000080
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S2_SHIFT                                   8
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S2_MASK                                    0x00000100
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S2_SHIFT                                  9
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S2_MASK                                   0x00000200
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S2_AUD2EXT_SHIFT                           10
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S2_AUD2EXT_MASK                            0x00000400
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S3_SHIFT                                   11
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S3_MASK                                    0x00000800
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S3_SHIFT                                  12
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S3_MASK                                   0x00001000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S3_AUD2EXT_SHIFT                           13
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S3_AUD2EXT_MASK                            0x00002000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S4_SHIFT                                   14
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S4_MASK                                    0x00004000
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S4_SHIFT                                  15
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S4_MASK                                   0x00008000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S4_AUD2EXT_SHIFT                           16
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S4_AUD2EXT_MASK                            0x00010000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S5_SHIFT                                   17
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S5_MASK                                    0x00020000
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S5_SHIFT                                  18
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_I2S5_MASK                                   0x00040000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S5_AUD2EXT_SHIFT                           19
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_I2S5_AUD2EXT_MASK                            0x00080000
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_D_PATH_SHIFT                                20
#define AUDIO_CRG_CLKST4_ST_PCLK_AUD_D_PATH_MASK                                 0x00100000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM0_SHIFT                            21
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM0_MASK                             0x00200000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM1_SHIFT                            22
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM1_MASK                             0x00400000
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM2_SHIFT                            23
#define AUDIO_CRG_CLKST4_ST_CLK_AUD_D_PATH_PDM2_MASK                             0x00800000
#define AUDIO_CRG_RST0_SET                  0x1200
#define AUDIO_CRG_RST0_SET_IP_PRST_AUD_DBG_CORE0_N_SHIFT                         1
#define AUDIO_CRG_RST0_SET_IP_PRST_AUD_DBG_CORE1_N_SHIFT                         2
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_CORE0_DEBUG_N_SHIFT                        3
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_CORE1_DEBUG_N_SHIFT                        4
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_CORE0_N_SHIFT                              5
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_NNE_N_SHIFT                                6
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_CORE1_N_SHIFT                              7
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_DMA_N_SHIFT                                8
#define AUDIO_CRG_RST0_SET_IP_PRST_AUD_TIMER_N_SHIFT                             9
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_TIMER0_N_SHIFT                             10
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_TIMER1_N_SHIFT                             11
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_TIMER2_N_SHIFT                             12
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_TIMER3_N_SHIFT                             13
#define AUDIO_CRG_RST0_SET_IP_PRST_AUD_WDT0_N_SHIFT                              14
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_WDT0_N_SHIFT                               15
#define AUDIO_CRG_RST0_SET_IP_PRST_AUD_WDT1_N_SHIFT                              16
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_WDT1_N_SHIFT                               17
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_UART0_N_SHIFT                              18
#define AUDIO_CRG_RST0_SET_IP_RST_AUD_UART1_N_SHIFT                              19
#define AUDIO_CRG_RST0_CLR                  0x1204
#define AUDIO_CRG_RST0_CLR_IP_PRST_AUD_DBG_CORE0_N_SHIFT                         1
#define AUDIO_CRG_RST0_CLR_IP_PRST_AUD_DBG_CORE1_N_SHIFT                         2
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_CORE0_DEBUG_N_SHIFT                        3
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_CORE1_DEBUG_N_SHIFT                        4
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_CORE0_N_SHIFT                              5
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_NNE_N_SHIFT                                6
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_CORE1_N_SHIFT                              7
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_DMA_N_SHIFT                                8
#define AUDIO_CRG_RST0_CLR_IP_PRST_AUD_TIMER_N_SHIFT                             9
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_TIMER0_N_SHIFT                             10
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_TIMER1_N_SHIFT                             11
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_TIMER2_N_SHIFT                             12
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_TIMER3_N_SHIFT                             13
#define AUDIO_CRG_RST0_CLR_IP_PRST_AUD_WDT0_N_SHIFT                              14
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_WDT0_N_SHIFT                               15
#define AUDIO_CRG_RST0_CLR_IP_PRST_AUD_WDT1_N_SHIFT                              16
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_WDT1_N_SHIFT                               17
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_UART0_N_SHIFT                              18
#define AUDIO_CRG_RST0_CLR_IP_RST_AUD_UART1_N_SHIFT                              19
#define AUDIO_CRG_RST0_READ                 0x1208
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_DBG_CORE0_N_SHIFT                        1
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_DBG_CORE0_N_MASK                         0x00000002
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_DBG_CORE1_N_SHIFT                        2
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_DBG_CORE1_N_MASK                         0x00000004
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE0_DEBUG_N_SHIFT                       3
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE0_DEBUG_N_MASK                        0x00000008
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE1_DEBUG_N_SHIFT                       4
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE1_DEBUG_N_MASK                        0x00000010
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE0_N_SHIFT                             5
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE0_N_MASK                              0x00000020
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_NNE_N_SHIFT                               6
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_NNE_N_MASK                                0x00000040
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE1_N_SHIFT                             7
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_CORE1_N_MASK                              0x00000080
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_DMA_N_SHIFT                               8
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_DMA_N_MASK                                0x00000100
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_TIMER_N_SHIFT                            9
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_TIMER_N_MASK                             0x00000200
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER0_N_SHIFT                            10
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER0_N_MASK                             0x00000400
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER1_N_SHIFT                            11
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER1_N_MASK                             0x00000800
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER2_N_SHIFT                            12
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER2_N_MASK                             0x00001000
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER3_N_SHIFT                            13
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_TIMER3_N_MASK                             0x00002000
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_WDT0_N_SHIFT                             14
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_WDT0_N_MASK                              0x00004000
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_WDT0_N_SHIFT                              15
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_WDT0_N_MASK                               0x00008000
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_WDT1_N_SHIFT                             16
#define AUDIO_CRG_RST0_READ_IP_PRST_AUD_WDT1_N_MASK                              0x00010000
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_WDT1_N_SHIFT                              17
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_WDT1_N_MASK                               0x00020000
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_UART0_N_SHIFT                             18
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_UART0_N_MASK                              0x00040000
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_UART1_N_SHIFT                             19
#define AUDIO_CRG_RST0_READ_IP_RST_AUD_UART1_N_MASK                              0x00080000
#define AUDIO_CRG_RST1_SET                  0x1210
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_N_SHIFT                                  0
#define AUDIO_CRG_RST1_SET_IP_PRST_AUDIF_N_SHIFT                                 1
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_I2S10_N_SHIFT                            2
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_I2S11_N_SHIFT                            3
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_I2S12_N_SHIFT                            4
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_I2S13_N_SHIFT                            5
#define AUDIO_CRG_RST1_SET_IP_RST_AUDIF_I2S14_N_SHIFT                            6
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S0_N_SHIFT                               7
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S1_N_SHIFT                               8
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S2_N_SHIFT                               9
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S3_N_SHIFT                               10
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S4_N_SHIFT                               11
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S5_N_SHIFT                               12
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_I2S9_N_SHIFT                               13
#define AUDIO_CRG_RST1_SET_IP_PRST_AUD_D_PATH_N_SHIFT                            14
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_D_PATH_PDM0_N_SHIFT                        15
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_D_PATH_PDM1_N_SHIFT                        16
#define AUDIO_CRG_RST1_SET_IP_RST_AUD_D_PATH_PDM2_N_SHIFT                        17
#define AUDIO_CRG_RST1_CLR                  0x1214
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_N_SHIFT                                  0
#define AUDIO_CRG_RST1_CLR_IP_PRST_AUDIF_N_SHIFT                                 1
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_I2S10_N_SHIFT                            2
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_I2S11_N_SHIFT                            3
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_I2S12_N_SHIFT                            4
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_I2S13_N_SHIFT                            5
#define AUDIO_CRG_RST1_CLR_IP_RST_AUDIF_I2S14_N_SHIFT                            6
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S0_N_SHIFT                               7
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S1_N_SHIFT                               8
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S2_N_SHIFT                               9
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S3_N_SHIFT                               10
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S4_N_SHIFT                               11
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S5_N_SHIFT                               12
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_I2S9_N_SHIFT                               13
#define AUDIO_CRG_RST1_CLR_IP_PRST_AUD_D_PATH_N_SHIFT                            14
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_D_PATH_PDM0_N_SHIFT                        15
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_D_PATH_PDM1_N_SHIFT                        16
#define AUDIO_CRG_RST1_CLR_IP_RST_AUD_D_PATH_PDM2_N_SHIFT                        17
#define AUDIO_CRG_RST1_READ                 0x1218
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_N_SHIFT                                 0
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_N_MASK                                  0x00000001
#define AUDIO_CRG_RST1_READ_IP_PRST_AUDIF_N_SHIFT                                1
#define AUDIO_CRG_RST1_READ_IP_PRST_AUDIF_N_MASK                                 0x00000002
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S10_N_SHIFT                           2
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S10_N_MASK                            0x00000004
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S11_N_SHIFT                           3
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S11_N_MASK                            0x00000008
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S12_N_SHIFT                           4
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S12_N_MASK                            0x00000010
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S13_N_SHIFT                           5
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S13_N_MASK                            0x00000020
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S14_N_SHIFT                           6
#define AUDIO_CRG_RST1_READ_IP_RST_AUDIF_I2S14_N_MASK                            0x00000040
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S0_N_SHIFT                              7
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S0_N_MASK                               0x00000080
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S1_N_SHIFT                              8
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S1_N_MASK                               0x00000100
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S2_N_SHIFT                              9
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S2_N_MASK                               0x00000200
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S3_N_SHIFT                              10
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S3_N_MASK                               0x00000400
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S4_N_SHIFT                              11
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S4_N_MASK                               0x00000800
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S5_N_SHIFT                              12
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S5_N_MASK                               0x00001000
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S9_N_SHIFT                              13
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_I2S9_N_MASK                               0x00002000
#define AUDIO_CRG_RST1_READ_IP_PRST_AUD_D_PATH_N_SHIFT                           14
#define AUDIO_CRG_RST1_READ_IP_PRST_AUD_D_PATH_N_MASK                            0x00004000
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM0_N_SHIFT                       15
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM0_N_MASK                        0x00008000
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM1_N_SHIFT                       16
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM1_N_MASK                        0x00010000
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM2_N_SHIFT                       17
#define AUDIO_CRG_RST1_READ_IP_RST_AUD_D_PATH_PDM2_N_MASK                        0x00020000
#define AUDIO_CRG_PERICTRL0                 0x1300
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_CORE0_DEBUG_APB_BYPASS_SHIFT             0
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_CORE0_DEBUG_APB_BYPASS_MASK              0x00000001
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_CORE1_DEBUG_APB_BYPASS_SHIFT             1
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_CORE1_DEBUG_APB_BYPASS_MASK              0x00000002
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMA_BYPASS_SHIFT                   2
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMA_BYPASS_MASK                    0x00000004
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DPATH_BYPASS_SHIFT                 3
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DPATH_BYPASS_MASK                  0x00000008
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_TIMER_BYPASS_SHIFT                 4
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_TIMER_BYPASS_MASK                  0x00000010
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_WDT0_BYPASS_SHIFT                  5
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_WDT0_BYPASS_MASK                   0x00000020
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_WDT1_BYPASS_SHIFT                  6
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_WDT1_BYPASS_MASK                   0x00000040
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_UART0_BYPASS_SHIFT                 7
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_UART0_BYPASS_MASK                  0x00000080
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_UART1_BYPASS_SHIFT                 8
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_UART1_BYPASS_MASK                  0x00000100
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_AUDIF_BYPASS_SHIFT                 9
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_AUDIF_BYPASS_MASK                  0x00000200
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S0_BYPASS_SHIFT                  10
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S0_BYPASS_MASK                   0x00000400
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S1_BYPASS_SHIFT                  11
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S1_BYPASS_MASK                   0x00000800
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S2_BYPASS_SHIFT                  12
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S2_BYPASS_MASK                   0x00001000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S3_BYPASS_SHIFT                  13
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S3_BYPASS_MASK                   0x00002000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S4_BYPASS_SHIFT                  14
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S4_BYPASS_MASK                   0x00004000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S5_BYPASS_SHIFT                  15
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S5_BYPASS_MASK                   0x00008000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S9_BYPASS_SHIFT                  16
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_I2S9_BYPASS_MASK                   0x00010000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU0_BYPASS_SHIFT                 17
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU0_BYPASS_MASK                  0x00020000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU1_BYPASS_SHIFT                 18
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU1_BYPASS_MASK                  0x00040000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU2_BYPASS_SHIFT                 19
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIO_DMMU2_BYPASS_MASK                  0x00080000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_BYPASS_SHIFT                       22
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_BYPASS_MASK                        0x00400000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S10_BYPASS_SHIFT                 23
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S10_BYPASS_MASK                  0x00800000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S11_BYPASS_SHIFT                 24
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S11_BYPASS_MASK                  0x01000000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S12_BYPASS_SHIFT                 25
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S12_BYPASS_MASK                  0x02000000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S13_BYPASS_SHIFT                 26
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S13_BYPASS_MASK                  0x04000000
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S14_BYPASS_SHIFT                 27
#define AUDIO_CRG_PERICTRL0_CLKRST_FLAG_AUDIF_I2S14_BYPASS_MASK                  0x08000000
#define AUDIO_CRG_AUTOFSCTRL0               0x1310
#define AUDIO_CRG_AUTOFSCTRL0_AUDIO_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_SHIFT  0
#define AUDIO_CRG_AUTOFSCTRL0_AUDIO_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_MASK   0x0007ffff
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP_NNE_DATA_BYPASS_SHIFT               20
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP_NNE_DATA_BYPASS_MASK                0x00100000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP1_DATA_BYPASS_SHIFT                  21
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP1_DATA_BYPASS_MASK                   0x00200000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP0_DATA_BYPASS_SHIFT                  22
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_ADSP0_DATA_BYPASS_MASK                   0x00400000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_DMA_DATA_BYPASS_SHIFT                23
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_DMA_DATA_BYPASS_MASK                 0x00800000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT2_DATA_BYPASS_SHIFT          24
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT2_DATA_BYPASS_MASK           0x01000000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT1_DATA_BYPASS_SHIFT          25
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT1_DATA_BYPASS_MASK           0x02000000
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT0_DATA_BYPASS_SHIFT          26
#define AUDIO_CRG_AUTOFSCTRL0_IDLE_FLAG_AUD_PERFSTAT0_DATA_BYPASS_MASK           0x04000000
#define AUDIO_CRG_AUTOFSCTRL1               0x1314
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_IN_AUDIO_BUS_DATA_SHIFT                   0
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_IN_AUDIO_BUS_DATA_MASK                    0x000003ff
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_AUDIO_BUS_DATA_SHIFT                  10
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_AUDIO_BUS_DATA_MASK                   0x000ffc00
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_AUDIO_BUS_DATA_SHIFT               20
#define AUDIO_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_AUDIO_BUS_DATA_MASK                0x00100000
#define AUDIO_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_AUDIO_BUS_DATA_SHIFT                  25
#define AUDIO_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_AUDIO_BUS_DATA_MASK                   0x7e000000
#define AUDIO_CRG_AUTOFSCTRL1_AUTOFS_EN_AUDIO_BUS_DATA_SHIFT                     31
#define AUDIO_CRG_AUTOFSCTRL1_AUTOFS_EN_AUDIO_BUS_DATA_MASK                      0x80000000
#define AUDIO_CRG_AUTOFSCTRL2               0x1318
#define AUDIO_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_AUDIO_BUS_DATA_SHIFT                 0
#define AUDIO_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_AUDIO_BUS_DATA_MASK                  0x0000ffff
#define AUDIO_CRG_AUTOFSCTRL3               0x1320
#define AUDIO_CRG_AUTOFSCTRL3_AUDIO_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT   0
#define AUDIO_CRG_AUTOFSCTRL3_AUDIO_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK    0x0007ffff
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP_NNE_CFG_BYPASS_SHIFT                20
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP_NNE_CFG_BYPASS_MASK                 0x00100000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP1_CFG_BYPASS_SHIFT                   21
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP1_CFG_BYPASS_MASK                    0x00200000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP0_CFG_BYPASS_SHIFT                   22
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_ADSP0_CFG_BYPASS_MASK                    0x00400000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_DMA_CFG_BYPASS_SHIFT                 23
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_DMA_CFG_BYPASS_MASK                  0x00800000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT2_CFG_BYPASS_SHIFT           24
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT2_CFG_BYPASS_MASK            0x01000000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT1_CFG_BYPASS_SHIFT           25
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT1_CFG_BYPASS_MASK            0x02000000
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT0_CFG_BYPASS_SHIFT           26
#define AUDIO_CRG_AUTOFSCTRL3_IDLE_FLAG_AUD_PERFSTAT0_CFG_BYPASS_MASK            0x04000000
#define AUDIO_CRG_AUTOFSCTRL3_LPIS2AUDIO_BUS_TGT_NOPENDING_TRANS_CFG_BYPASS_SHIFT 27
#define AUDIO_CRG_AUTOFSCTRL3_LPIS2AUDIO_BUS_TGT_NOPENDING_TRANS_CFG_BYPASS_MASK  0x08000000
#define AUDIO_CRG_AUTOFSCTRL4               0x1324
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_IN_AUDIO_BUS_CFG_SHIFT                    0
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_IN_AUDIO_BUS_CFG_MASK                     0x000003ff
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_AUDIO_BUS_CFG_SHIFT                   10
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_AUDIO_BUS_CFG_MASK                    0x000ffc00
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_AUDIO_BUS_CFG_SHIFT                20
#define AUDIO_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_AUDIO_BUS_CFG_MASK                 0x00100000
#define AUDIO_CRG_AUTOFSCTRL4_DIV_AUTO_CLK_AUDIO_BUS_CFG_SHIFT                   25
#define AUDIO_CRG_AUTOFSCTRL4_DIV_AUTO_CLK_AUDIO_BUS_CFG_MASK                    0x7e000000
#define AUDIO_CRG_AUTOFSCTRL4_AUTOFS_EN_AUDIO_BUS_CFG_SHIFT                      31
#define AUDIO_CRG_AUTOFSCTRL4_AUTOFS_EN_AUDIO_BUS_CFG_MASK                       0x80000000
#define AUDIO_CRG_AUTOFSCTRL5               0x1328
#define AUDIO_CRG_AUTOFSCTRL5_AUTOFS_BYPASS_AUDIO_BUS_CFG_SHIFT                  0
#define AUDIO_CRG_AUTOFSCTRL5_AUTOFS_BYPASS_AUDIO_BUS_CFG_MASK                   0x0000ffff
#define AUDIO_CRG_M_TAIL                    0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_noc_data :  6;
        unsigned int reserved_0           :  2;
        unsigned int div_clk_aud_noc_cfg  :  6;
        unsigned int reserved_1           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  6;
        unsigned int sc_gt_clk_aud_timer0 :  1;
        unsigned int reserved_1           :  1;
        unsigned int div_clk_aud_timer0   :  6;
        unsigned int reserved_2           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s9_fir :  6;
        unsigned int sc_gt_clk_aud_i2s9   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s9     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_audif_i2s10_fir :  6;
        unsigned int sc_gt_clk_audif_i2s10   :  1;
        unsigned int reserved_0              :  1;
        unsigned int div_clk_audif_i2s10     :  2;
        unsigned int reserved_1              :  6;
        unsigned int _bm_                    : 16;
    } reg;
} audio_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_audif_i2s11_fir :  6;
        unsigned int sc_gt_clk_audif_i2s11   :  1;
        unsigned int reserved_0              :  1;
        unsigned int div_clk_audif_i2s11     :  2;
        unsigned int reserved_1              :  6;
        unsigned int _bm_                    : 16;
    } reg;
} audio_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_audif_i2s12_fir :  6;
        unsigned int sc_gt_clk_audif_i2s12   :  1;
        unsigned int reserved_0              :  1;
        unsigned int div_clk_audif_i2s12     :  2;
        unsigned int reserved_1              :  6;
        unsigned int _bm_                    : 16;
    } reg;
} audio_crg_clkdiv6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_audif_i2s13_fir :  6;
        unsigned int sc_gt_clk_audif_i2s13   :  1;
        unsigned int reserved_0              :  1;
        unsigned int div_clk_audif_i2s13     :  2;
        unsigned int reserved_1              :  6;
        unsigned int _bm_                    : 16;
    } reg;
} audio_crg_clkdiv7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_audif_i2s14_fir :  6;
        unsigned int sc_gt_clk_audif_i2s14   :  1;
        unsigned int reserved_0              :  1;
        unsigned int div_clk_audif_i2s14     :  2;
        unsigned int reserved_1              :  6;
        unsigned int _bm_                    : 16;
    } reg;
} audio_crg_clkdiv8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s0_fir :  6;
        unsigned int sc_gt_clk_aud_i2s0   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s0     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s1_fir :  6;
        unsigned int sc_gt_clk_aud_i2s1   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s1     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s2_fir :  6;
        unsigned int sc_gt_clk_aud_i2s2   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s2     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s3_fir :  6;
        unsigned int sc_gt_clk_aud_i2s3   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s3     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s4_fir :  6;
        unsigned int sc_gt_clk_aud_i2s4   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s4     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_i2s5_fir :  6;
        unsigned int sc_gt_clk_aud_i2s5   :  1;
        unsigned int reserved_0           :  1;
        unsigned int div_clk_aud_i2s5     :  2;
        unsigned int reserved_1           :  6;
        unsigned int _bm_                 : 16;
    } reg;
} audio_crg_clkdiv14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_d_path_pdm0   :  6;
        unsigned int sc_gt_clk_aud_d_path_pdm0 :  1;
        unsigned int reserved_0                :  9;
        unsigned int _bm_                      : 16;
    } reg;
} audio_crg_clkdiv15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_d_path_pdm1   :  6;
        unsigned int sc_gt_clk_aud_d_path_pdm1 :  1;
        unsigned int reserved_0                :  9;
        unsigned int _bm_                      : 16;
    } reg;
} audio_crg_clkdiv16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_aud_d_path_pdm2   :  6;
        unsigned int sc_gt_clk_aud_d_path_pdm2 :  1;
        unsigned int reserved_0                :  9;
        unsigned int _bm_                      : 16;
    } reg;
} audio_crg_clkdiv17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                   :  2;
        unsigned int div_done_clk_aud_noc_data    :  1;
        unsigned int div_done_clk_aud_noc_cfg     :  1;
        unsigned int div_done_clk_aud_i2s9_fir    :  1;
        unsigned int div_done_clk_aud_i2s9        :  1;
        unsigned int div_done_clk_audif_i2s10_fir :  1;
        unsigned int div_done_clk_audif_i2s10     :  1;
        unsigned int div_done_clk_audif_i2s11_fir :  1;
        unsigned int div_done_clk_audif_i2s11     :  1;
        unsigned int div_done_clk_audif_i2s12_fir :  1;
        unsigned int div_done_clk_audif_i2s12     :  1;
        unsigned int div_done_clk_audif_i2s13_fir :  1;
        unsigned int div_done_clk_audif_i2s13     :  1;
        unsigned int div_done_clk_audif_i2s14_fir :  1;
        unsigned int div_done_clk_audif_i2s14     :  1;
        unsigned int div_done_clk_aud_i2s0_fir    :  1;
        unsigned int div_done_clk_aud_i2s0        :  1;
        unsigned int div_done_clk_aud_i2s1_fir    :  1;
        unsigned int div_done_clk_aud_i2s1        :  1;
        unsigned int div_done_clk_aud_i2s2_fir    :  1;
        unsigned int div_done_clk_aud_i2s2        :  1;
        unsigned int div_done_clk_aud_i2s3_fir    :  1;
        unsigned int div_done_clk_aud_i2s3        :  1;
        unsigned int div_done_clk_aud_i2s4_fir    :  1;
        unsigned int div_done_clk_aud_i2s4        :  1;
        unsigned int div_done_clk_aud_i2s5_fir    :  1;
        unsigned int div_done_clk_aud_i2s5        :  1;
        unsigned int div_done_clk_aud_d_path_pdm0 :  1;
        unsigned int div_done_clk_aud_d_path_pdm1 :  1;
        unsigned int div_done_clk_aud_d_path_pdm2 :  1;
        unsigned int reserved_1                   :  1;
    } reg;
} audio_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_aud_core    :  1;
        unsigned int sel_clk_aud_nne     :  1;
        unsigned int sel_clk_aud_timer0  :  1;
        unsigned int sel_clk_audif_i2s10 :  1;
        unsigned int sel_clk_audif_i2s11 :  1;
        unsigned int sel_clk_audif_i2s12 :  1;
        unsigned int sel_clk_audif_i2s13 :  1;
        unsigned int sel_clk_audif_i2s14 :  1;
        unsigned int sel_clk_aud_i2s0    :  1;
        unsigned int sel_clk_aud_i2s1    :  1;
        unsigned int sel_clk_aud_i2s2    :  1;
        unsigned int sel_clk_aud_i2s3    :  1;
        unsigned int sel_clk_aud_i2s4    :  1;
        unsigned int sel_clk_aud_i2s5    :  1;
        unsigned int reserved_0          :  2;
        unsigned int _bm_                : 16;
    } reg;
} audio_crg_clksel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_aud_core :  2;
        unsigned int sw_ack_clk_aud_nne  :  2;
        unsigned int reserved_0          : 28;
    } reg;
} audio_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_core0      :  1;
        unsigned int gt_pclk_aud_dbg_core0 :  1;
        unsigned int gt_clk_aud_nne        :  1;
        unsigned int gt_clk_aud_core1      :  1;
        unsigned int gt_pclk_aud_dbg_core1 :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_aud_dmmu0_slv :  1;
        unsigned int gt_pclk_aud_dmmu1_slv :  1;
        unsigned int gt_pclk_aud_dmmu2_slv :  1;
        unsigned int gt_clk_aud_noc_core0  :  1;
        unsigned int gt_clk_aud_noc_nne    :  1;
        unsigned int gt_clk_aud_noc_core1  :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_aud_dma        :  1;
        unsigned int gt_pclk_aud_dma       :  1;
        unsigned int gt_clk_aud_uart0      :  1;
        unsigned int gt_pclk_aud_uart0     :  1;
        unsigned int gt_clk_aud_uart1      :  1;
        unsigned int gt_pclk_aud_uart1     :  1;
        unsigned int gt_clk_aud_wdt0       :  1;
        unsigned int gt_pclk_aud_wdt0      :  1;
        unsigned int gt_clk_aud_wdt1       :  1;
        unsigned int gt_pclk_aud_wdt1      :  1;
        unsigned int gt_pclk_aud_timer     :  1;
        unsigned int gt_clk_aud_timer0     :  1;
        unsigned int gt_clk_aud_timer1     :  1;
        unsigned int gt_clk_aud_timer2     :  1;
        unsigned int gt_clk_aud_timer3     :  1;
        unsigned int gt_pclk_perf_mon0     :  1;
        unsigned int gt_pclk_perf_mon1     :  1;
        unsigned int gt_pclk_perf_mon2     :  1;
        unsigned int reserved_2            :  1;
    } reg;
} audio_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_core0      :  1;
        unsigned int gt_pclk_aud_dbg_core0 :  1;
        unsigned int gt_clk_aud_nne        :  1;
        unsigned int gt_clk_aud_core1      :  1;
        unsigned int gt_pclk_aud_dbg_core1 :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_aud_dmmu0_slv :  1;
        unsigned int gt_pclk_aud_dmmu1_slv :  1;
        unsigned int gt_pclk_aud_dmmu2_slv :  1;
        unsigned int gt_clk_aud_noc_core0  :  1;
        unsigned int gt_clk_aud_noc_nne    :  1;
        unsigned int gt_clk_aud_noc_core1  :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_aud_dma        :  1;
        unsigned int gt_pclk_aud_dma       :  1;
        unsigned int gt_clk_aud_uart0      :  1;
        unsigned int gt_pclk_aud_uart0     :  1;
        unsigned int gt_clk_aud_uart1      :  1;
        unsigned int gt_pclk_aud_uart1     :  1;
        unsigned int gt_clk_aud_wdt0       :  1;
        unsigned int gt_pclk_aud_wdt0      :  1;
        unsigned int gt_clk_aud_wdt1       :  1;
        unsigned int gt_pclk_aud_wdt1      :  1;
        unsigned int gt_pclk_aud_timer     :  1;
        unsigned int gt_clk_aud_timer0     :  1;
        unsigned int gt_clk_aud_timer1     :  1;
        unsigned int gt_clk_aud_timer2     :  1;
        unsigned int gt_clk_aud_timer3     :  1;
        unsigned int gt_pclk_perf_mon0     :  1;
        unsigned int gt_pclk_perf_mon1     :  1;
        unsigned int gt_pclk_perf_mon2     :  1;
        unsigned int reserved_2            :  1;
    } reg;
} audio_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_core0      :  1;
        unsigned int gt_pclk_aud_dbg_core0 :  1;
        unsigned int gt_clk_aud_nne        :  1;
        unsigned int gt_clk_aud_core1      :  1;
        unsigned int gt_pclk_aud_dbg_core1 :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_aud_dmmu0_slv :  1;
        unsigned int gt_pclk_aud_dmmu1_slv :  1;
        unsigned int gt_pclk_aud_dmmu2_slv :  1;
        unsigned int gt_clk_aud_noc_core0  :  1;
        unsigned int gt_clk_aud_noc_nne    :  1;
        unsigned int gt_clk_aud_noc_core1  :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_aud_dma        :  1;
        unsigned int gt_pclk_aud_dma       :  1;
        unsigned int gt_clk_aud_uart0      :  1;
        unsigned int gt_pclk_aud_uart0     :  1;
        unsigned int gt_clk_aud_uart1      :  1;
        unsigned int gt_pclk_aud_uart1     :  1;
        unsigned int gt_clk_aud_wdt0       :  1;
        unsigned int gt_pclk_aud_wdt0      :  1;
        unsigned int gt_clk_aud_wdt1       :  1;
        unsigned int gt_pclk_aud_wdt1      :  1;
        unsigned int gt_pclk_aud_timer     :  1;
        unsigned int gt_clk_aud_timer0     :  1;
        unsigned int gt_clk_aud_timer1     :  1;
        unsigned int gt_clk_aud_timer2     :  1;
        unsigned int gt_clk_aud_timer3     :  1;
        unsigned int gt_pclk_perf_mon0     :  1;
        unsigned int gt_pclk_perf_mon1     :  1;
        unsigned int gt_pclk_perf_mon2     :  1;
        unsigned int reserved_2            :  1;
    } reg;
} audio_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_aud_core0      :  1;
        unsigned int st_pclk_aud_dbg_core0 :  1;
        unsigned int st_clk_aud_nne        :  1;
        unsigned int st_clk_aud_core1      :  1;
        unsigned int st_pclk_aud_dbg_core1 :  1;
        unsigned int reserved_0            :  1;
        unsigned int st_pclk_aud_dmmu0_slv :  1;
        unsigned int st_pclk_aud_dmmu1_slv :  1;
        unsigned int st_pclk_aud_dmmu2_slv :  1;
        unsigned int st_clk_aud_noc_core0  :  1;
        unsigned int st_clk_aud_noc_nne    :  1;
        unsigned int st_clk_aud_noc_core1  :  1;
        unsigned int reserved_1            :  1;
        unsigned int st_clk_aud_dma        :  1;
        unsigned int st_pclk_aud_dma       :  1;
        unsigned int st_clk_aud_uart0      :  1;
        unsigned int st_pclk_aud_uart0     :  1;
        unsigned int st_clk_aud_uart1      :  1;
        unsigned int st_pclk_aud_uart1     :  1;
        unsigned int st_clk_aud_wdt0       :  1;
        unsigned int st_pclk_aud_wdt0      :  1;
        unsigned int st_clk_aud_wdt1       :  1;
        unsigned int st_pclk_aud_wdt1      :  1;
        unsigned int st_pclk_aud_timer     :  1;
        unsigned int st_clk_aud_timer0     :  1;
        unsigned int st_clk_aud_timer1     :  1;
        unsigned int st_clk_aud_timer2     :  1;
        unsigned int st_clk_aud_timer3     :  1;
        unsigned int st_pclk_perf_mon0     :  1;
        unsigned int st_pclk_perf_mon1     :  1;
        unsigned int st_pclk_perf_mon2     :  1;
        unsigned int reserved_2            :  1;
    } reg;
} audio_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_audif               :  1;
        unsigned int gt_pclk_audif              :  1;
        unsigned int gt_clk_audif_i2s10         :  1;
        unsigned int gt_pclk_audif_i2s10        :  1;
        unsigned int gt_clk_audif_i2s10_aud2ext :  1;
        unsigned int gt_clk_audif_i2s11         :  1;
        unsigned int gt_pclk_audif_i2s11        :  1;
        unsigned int gt_clk_audif_i2s11_aud2ext :  1;
        unsigned int gt_clk_audif_i2s12         :  1;
        unsigned int gt_pclk_audif_i2s12        :  1;
        unsigned int gt_clk_audif_i2s12_aud2ext :  1;
        unsigned int gt_clk_audif_i2s13         :  1;
        unsigned int gt_pclk_audif_i2s13        :  1;
        unsigned int gt_clk_audif_i2s13_aud2ext :  1;
        unsigned int gt_clk_audif_i2s14         :  1;
        unsigned int gt_pclk_audif_i2s14        :  1;
        unsigned int gt_clk_audif_i2s14_aud2ext :  1;
        unsigned int reserved_0                 : 15;
    } reg;
} audio_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_audif               :  1;
        unsigned int gt_pclk_audif              :  1;
        unsigned int gt_clk_audif_i2s10         :  1;
        unsigned int gt_pclk_audif_i2s10        :  1;
        unsigned int gt_clk_audif_i2s10_aud2ext :  1;
        unsigned int gt_clk_audif_i2s11         :  1;
        unsigned int gt_pclk_audif_i2s11        :  1;
        unsigned int gt_clk_audif_i2s11_aud2ext :  1;
        unsigned int gt_clk_audif_i2s12         :  1;
        unsigned int gt_pclk_audif_i2s12        :  1;
        unsigned int gt_clk_audif_i2s12_aud2ext :  1;
        unsigned int gt_clk_audif_i2s13         :  1;
        unsigned int gt_pclk_audif_i2s13        :  1;
        unsigned int gt_clk_audif_i2s13_aud2ext :  1;
        unsigned int gt_clk_audif_i2s14         :  1;
        unsigned int gt_pclk_audif_i2s14        :  1;
        unsigned int gt_clk_audif_i2s14_aud2ext :  1;
        unsigned int reserved_0                 : 15;
    } reg;
} audio_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_audif               :  1;
        unsigned int gt_pclk_audif              :  1;
        unsigned int gt_clk_audif_i2s10         :  1;
        unsigned int gt_pclk_audif_i2s10        :  1;
        unsigned int gt_clk_audif_i2s10_aud2ext :  1;
        unsigned int gt_clk_audif_i2s11         :  1;
        unsigned int gt_pclk_audif_i2s11        :  1;
        unsigned int gt_clk_audif_i2s11_aud2ext :  1;
        unsigned int gt_clk_audif_i2s12         :  1;
        unsigned int gt_pclk_audif_i2s12        :  1;
        unsigned int gt_clk_audif_i2s12_aud2ext :  1;
        unsigned int gt_clk_audif_i2s13         :  1;
        unsigned int gt_pclk_audif_i2s13        :  1;
        unsigned int gt_clk_audif_i2s13_aud2ext :  1;
        unsigned int gt_clk_audif_i2s14         :  1;
        unsigned int gt_pclk_audif_i2s14        :  1;
        unsigned int gt_clk_audif_i2s14_aud2ext :  1;
        unsigned int reserved_0                 : 15;
    } reg;
} audio_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_audif               :  1;
        unsigned int st_pclk_audif              :  1;
        unsigned int st_clk_audif_i2s10         :  1;
        unsigned int st_pclk_audif_i2s10        :  1;
        unsigned int st_clk_audif_i2s10_aud2ext :  1;
        unsigned int st_clk_audif_i2s11         :  1;
        unsigned int st_pclk_audif_i2s11        :  1;
        unsigned int st_clk_audif_i2s11_aud2ext :  1;
        unsigned int st_clk_audif_i2s12         :  1;
        unsigned int st_pclk_audif_i2s12        :  1;
        unsigned int st_clk_audif_i2s12_aud2ext :  1;
        unsigned int st_clk_audif_i2s13         :  1;
        unsigned int st_pclk_audif_i2s13        :  1;
        unsigned int st_clk_audif_i2s13_aud2ext :  1;
        unsigned int st_clk_audif_i2s14         :  1;
        unsigned int st_pclk_audif_i2s14        :  1;
        unsigned int st_clk_audif_i2s14_aud2ext :  1;
        unsigned int reserved_0                 : 15;
    } reg;
} audio_crg_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_i2s9         :  1;
        unsigned int gt_pclk_aud_i2s9        :  1;
        unsigned int gt_clk_aud_i2s0         :  1;
        unsigned int gt_pclk_aud_i2s0        :  1;
        unsigned int gt_clk_aud_i2s0_aud2ext :  1;
        unsigned int gt_clk_aud_i2s1         :  1;
        unsigned int gt_pclk_aud_i2s1        :  1;
        unsigned int gt_clk_aud_i2s1_aud2ext :  1;
        unsigned int gt_clk_aud_i2s2         :  1;
        unsigned int gt_pclk_aud_i2s2        :  1;
        unsigned int gt_clk_aud_i2s2_aud2ext :  1;
        unsigned int gt_clk_aud_i2s3         :  1;
        unsigned int gt_pclk_aud_i2s3        :  1;
        unsigned int gt_clk_aud_i2s3_aud2ext :  1;
        unsigned int gt_clk_aud_i2s4         :  1;
        unsigned int gt_pclk_aud_i2s4        :  1;
        unsigned int gt_clk_aud_i2s4_aud2ext :  1;
        unsigned int gt_clk_aud_i2s5         :  1;
        unsigned int gt_pclk_aud_i2s5        :  1;
        unsigned int gt_clk_aud_i2s5_aud2ext :  1;
        unsigned int gt_pclk_aud_d_path      :  1;
        unsigned int gt_clk_aud_d_path_pdm0  :  1;
        unsigned int gt_clk_aud_d_path_pdm1  :  1;
        unsigned int gt_clk_aud_d_path_pdm2  :  1;
        unsigned int reserved_0              :  8;
    } reg;
} audio_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_i2s9         :  1;
        unsigned int gt_pclk_aud_i2s9        :  1;
        unsigned int gt_clk_aud_i2s0         :  1;
        unsigned int gt_pclk_aud_i2s0        :  1;
        unsigned int gt_clk_aud_i2s0_aud2ext :  1;
        unsigned int gt_clk_aud_i2s1         :  1;
        unsigned int gt_pclk_aud_i2s1        :  1;
        unsigned int gt_clk_aud_i2s1_aud2ext :  1;
        unsigned int gt_clk_aud_i2s2         :  1;
        unsigned int gt_pclk_aud_i2s2        :  1;
        unsigned int gt_clk_aud_i2s2_aud2ext :  1;
        unsigned int gt_clk_aud_i2s3         :  1;
        unsigned int gt_pclk_aud_i2s3        :  1;
        unsigned int gt_clk_aud_i2s3_aud2ext :  1;
        unsigned int gt_clk_aud_i2s4         :  1;
        unsigned int gt_pclk_aud_i2s4        :  1;
        unsigned int gt_clk_aud_i2s4_aud2ext :  1;
        unsigned int gt_clk_aud_i2s5         :  1;
        unsigned int gt_pclk_aud_i2s5        :  1;
        unsigned int gt_clk_aud_i2s5_aud2ext :  1;
        unsigned int gt_pclk_aud_d_path      :  1;
        unsigned int gt_clk_aud_d_path_pdm0  :  1;
        unsigned int gt_clk_aud_d_path_pdm1  :  1;
        unsigned int gt_clk_aud_d_path_pdm2  :  1;
        unsigned int reserved_0              :  8;
    } reg;
} audio_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_i2s9         :  1;
        unsigned int gt_pclk_aud_i2s9        :  1;
        unsigned int gt_clk_aud_i2s0         :  1;
        unsigned int gt_pclk_aud_i2s0        :  1;
        unsigned int gt_clk_aud_i2s0_aud2ext :  1;
        unsigned int gt_clk_aud_i2s1         :  1;
        unsigned int gt_pclk_aud_i2s1        :  1;
        unsigned int gt_clk_aud_i2s1_aud2ext :  1;
        unsigned int gt_clk_aud_i2s2         :  1;
        unsigned int gt_pclk_aud_i2s2        :  1;
        unsigned int gt_clk_aud_i2s2_aud2ext :  1;
        unsigned int gt_clk_aud_i2s3         :  1;
        unsigned int gt_pclk_aud_i2s3        :  1;
        unsigned int gt_clk_aud_i2s3_aud2ext :  1;
        unsigned int gt_clk_aud_i2s4         :  1;
        unsigned int gt_pclk_aud_i2s4        :  1;
        unsigned int gt_clk_aud_i2s4_aud2ext :  1;
        unsigned int gt_clk_aud_i2s5         :  1;
        unsigned int gt_pclk_aud_i2s5        :  1;
        unsigned int gt_clk_aud_i2s5_aud2ext :  1;
        unsigned int gt_pclk_aud_d_path      :  1;
        unsigned int gt_clk_aud_d_path_pdm0  :  1;
        unsigned int gt_clk_aud_d_path_pdm1  :  1;
        unsigned int gt_clk_aud_d_path_pdm2  :  1;
        unsigned int reserved_0              :  8;
    } reg;
} audio_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_aud_i2s9         :  1;
        unsigned int st_pclk_aud_i2s9        :  1;
        unsigned int st_clk_aud_i2s0         :  1;
        unsigned int st_pclk_aud_i2s0        :  1;
        unsigned int st_clk_aud_i2s0_aud2ext :  1;
        unsigned int st_clk_aud_i2s1         :  1;
        unsigned int st_pclk_aud_i2s1        :  1;
        unsigned int st_clk_aud_i2s1_aud2ext :  1;
        unsigned int st_clk_aud_i2s2         :  1;
        unsigned int st_pclk_aud_i2s2        :  1;
        unsigned int st_clk_aud_i2s2_aud2ext :  1;
        unsigned int st_clk_aud_i2s3         :  1;
        unsigned int st_pclk_aud_i2s3        :  1;
        unsigned int st_clk_aud_i2s3_aud2ext :  1;
        unsigned int st_clk_aud_i2s4         :  1;
        unsigned int st_pclk_aud_i2s4        :  1;
        unsigned int st_clk_aud_i2s4_aud2ext :  1;
        unsigned int st_clk_aud_i2s5         :  1;
        unsigned int st_pclk_aud_i2s5        :  1;
        unsigned int st_clk_aud_i2s5_aud2ext :  1;
        unsigned int st_pclk_aud_d_path      :  1;
        unsigned int st_clk_aud_d_path_pdm0  :  1;
        unsigned int st_clk_aud_d_path_pdm1  :  1;
        unsigned int st_clk_aud_d_path_pdm2  :  1;
        unsigned int reserved_0              :  8;
    } reg;
} audio_crg_clkst4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               :  1;
        unsigned int ip_prst_aud_dbg_core0_n  :  1;
        unsigned int ip_prst_aud_dbg_core1_n  :  1;
        unsigned int ip_rst_aud_core0_debug_n :  1;
        unsigned int ip_rst_aud_core1_debug_n :  1;
        unsigned int ip_rst_aud_core0_n       :  1;
        unsigned int ip_rst_aud_nne_n         :  1;
        unsigned int ip_rst_aud_core1_n       :  1;
        unsigned int ip_rst_aud_dma_n         :  1;
        unsigned int ip_prst_aud_timer_n      :  1;
        unsigned int ip_rst_aud_timer0_n      :  1;
        unsigned int ip_rst_aud_timer1_n      :  1;
        unsigned int ip_rst_aud_timer2_n      :  1;
        unsigned int ip_rst_aud_timer3_n      :  1;
        unsigned int ip_prst_aud_wdt0_n       :  1;
        unsigned int ip_rst_aud_wdt0_n        :  1;
        unsigned int ip_prst_aud_wdt1_n       :  1;
        unsigned int ip_rst_aud_wdt1_n        :  1;
        unsigned int ip_rst_aud_uart0_n       :  1;
        unsigned int ip_rst_aud_uart1_n       :  1;
        unsigned int reserved_1               : 12;
    } reg;
} audio_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               :  1;
        unsigned int ip_prst_aud_dbg_core0_n  :  1;
        unsigned int ip_prst_aud_dbg_core1_n  :  1;
        unsigned int ip_rst_aud_core0_debug_n :  1;
        unsigned int ip_rst_aud_core1_debug_n :  1;
        unsigned int ip_rst_aud_core0_n       :  1;
        unsigned int ip_rst_aud_nne_n         :  1;
        unsigned int ip_rst_aud_core1_n       :  1;
        unsigned int ip_rst_aud_dma_n         :  1;
        unsigned int ip_prst_aud_timer_n      :  1;
        unsigned int ip_rst_aud_timer0_n      :  1;
        unsigned int ip_rst_aud_timer1_n      :  1;
        unsigned int ip_rst_aud_timer2_n      :  1;
        unsigned int ip_rst_aud_timer3_n      :  1;
        unsigned int ip_prst_aud_wdt0_n       :  1;
        unsigned int ip_rst_aud_wdt0_n        :  1;
        unsigned int ip_prst_aud_wdt1_n       :  1;
        unsigned int ip_rst_aud_wdt1_n        :  1;
        unsigned int ip_rst_aud_uart0_n       :  1;
        unsigned int ip_rst_aud_uart1_n       :  1;
        unsigned int reserved_1               : 12;
    } reg;
} audio_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               :  1;
        unsigned int ip_prst_aud_dbg_core0_n  :  1;
        unsigned int ip_prst_aud_dbg_core1_n  :  1;
        unsigned int ip_rst_aud_core0_debug_n :  1;
        unsigned int ip_rst_aud_core1_debug_n :  1;
        unsigned int ip_rst_aud_core0_n       :  1;
        unsigned int ip_rst_aud_nne_n         :  1;
        unsigned int ip_rst_aud_core1_n       :  1;
        unsigned int ip_rst_aud_dma_n         :  1;
        unsigned int ip_prst_aud_timer_n      :  1;
        unsigned int ip_rst_aud_timer0_n      :  1;
        unsigned int ip_rst_aud_timer1_n      :  1;
        unsigned int ip_rst_aud_timer2_n      :  1;
        unsigned int ip_rst_aud_timer3_n      :  1;
        unsigned int ip_prst_aud_wdt0_n       :  1;
        unsigned int ip_rst_aud_wdt0_n        :  1;
        unsigned int ip_prst_aud_wdt1_n       :  1;
        unsigned int ip_rst_aud_wdt1_n        :  1;
        unsigned int ip_rst_aud_uart0_n       :  1;
        unsigned int ip_rst_aud_uart1_n       :  1;
        unsigned int reserved_1               : 12;
    } reg;
} audio_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_audif_n           :  1;
        unsigned int ip_prst_audif_n          :  1;
        unsigned int ip_rst_audif_i2s10_n     :  1;
        unsigned int ip_rst_audif_i2s11_n     :  1;
        unsigned int ip_rst_audif_i2s12_n     :  1;
        unsigned int ip_rst_audif_i2s13_n     :  1;
        unsigned int ip_rst_audif_i2s14_n     :  1;
        unsigned int ip_rst_aud_i2s0_n        :  1;
        unsigned int ip_rst_aud_i2s1_n        :  1;
        unsigned int ip_rst_aud_i2s2_n        :  1;
        unsigned int ip_rst_aud_i2s3_n        :  1;
        unsigned int ip_rst_aud_i2s4_n        :  1;
        unsigned int ip_rst_aud_i2s5_n        :  1;
        unsigned int ip_rst_aud_i2s9_n        :  1;
        unsigned int ip_prst_aud_d_path_n     :  1;
        unsigned int ip_rst_aud_d_path_pdm0_n :  1;
        unsigned int ip_rst_aud_d_path_pdm1_n :  1;
        unsigned int ip_rst_aud_d_path_pdm2_n :  1;
        unsigned int reserved_0               : 14;
    } reg;
} audio_crg_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_audif_n           :  1;
        unsigned int ip_prst_audif_n          :  1;
        unsigned int ip_rst_audif_i2s10_n     :  1;
        unsigned int ip_rst_audif_i2s11_n     :  1;
        unsigned int ip_rst_audif_i2s12_n     :  1;
        unsigned int ip_rst_audif_i2s13_n     :  1;
        unsigned int ip_rst_audif_i2s14_n     :  1;
        unsigned int ip_rst_aud_i2s0_n        :  1;
        unsigned int ip_rst_aud_i2s1_n        :  1;
        unsigned int ip_rst_aud_i2s2_n        :  1;
        unsigned int ip_rst_aud_i2s3_n        :  1;
        unsigned int ip_rst_aud_i2s4_n        :  1;
        unsigned int ip_rst_aud_i2s5_n        :  1;
        unsigned int ip_rst_aud_i2s9_n        :  1;
        unsigned int ip_prst_aud_d_path_n     :  1;
        unsigned int ip_rst_aud_d_path_pdm0_n :  1;
        unsigned int ip_rst_aud_d_path_pdm1_n :  1;
        unsigned int ip_rst_aud_d_path_pdm2_n :  1;
        unsigned int reserved_0               : 14;
    } reg;
} audio_crg_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_audif_n           :  1;
        unsigned int ip_prst_audif_n          :  1;
        unsigned int ip_rst_audif_i2s10_n     :  1;
        unsigned int ip_rst_audif_i2s11_n     :  1;
        unsigned int ip_rst_audif_i2s12_n     :  1;
        unsigned int ip_rst_audif_i2s13_n     :  1;
        unsigned int ip_rst_audif_i2s14_n     :  1;
        unsigned int ip_rst_aud_i2s0_n        :  1;
        unsigned int ip_rst_aud_i2s1_n        :  1;
        unsigned int ip_rst_aud_i2s2_n        :  1;
        unsigned int ip_rst_aud_i2s3_n        :  1;
        unsigned int ip_rst_aud_i2s4_n        :  1;
        unsigned int ip_rst_aud_i2s5_n        :  1;
        unsigned int ip_rst_aud_i2s9_n        :  1;
        unsigned int ip_prst_aud_d_path_n     :  1;
        unsigned int ip_rst_aud_d_path_pdm0_n :  1;
        unsigned int ip_rst_aud_d_path_pdm1_n :  1;
        unsigned int ip_rst_aud_d_path_pdm2_n :  1;
        unsigned int reserved_0               : 14;
    } reg;
} audio_crg_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_core0_debug_apb_bypass :  1;
        unsigned int clkrst_flag_core1_debug_apb_bypass :  1;
        unsigned int clkrst_flag_audio_dma_bypass       :  1;
        unsigned int clkrst_flag_audio_dpath_bypass     :  1;
        unsigned int clkrst_flag_audio_timer_bypass     :  1;
        unsigned int clkrst_flag_audio_wdt0_bypass      :  1;
        unsigned int clkrst_flag_audio_wdt1_bypass      :  1;
        unsigned int clkrst_flag_audio_uart0_bypass     :  1;
        unsigned int clkrst_flag_audio_uart1_bypass     :  1;
        unsigned int clkrst_flag_audio_audif_bypass     :  1;
        unsigned int clkrst_flag_audio_i2s0_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s1_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s2_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s3_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s4_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s5_bypass      :  1;
        unsigned int clkrst_flag_audio_i2s9_bypass      :  1;
        unsigned int clkrst_flag_audio_dmmu0_bypass     :  1;
        unsigned int clkrst_flag_audio_dmmu1_bypass     :  1;
        unsigned int clkrst_flag_audio_dmmu2_bypass     :  1;
        unsigned int reserved_0                         :  2;
        unsigned int clkrst_flag_audif_bypass           :  1;
        unsigned int clkrst_flag_audif_i2s10_bypass     :  1;
        unsigned int clkrst_flag_audif_i2s11_bypass     :  1;
        unsigned int clkrst_flag_audif_i2s12_bypass     :  1;
        unsigned int clkrst_flag_audif_i2s13_bypass     :  1;
        unsigned int clkrst_flag_audif_i2s14_bypass     :  1;
        unsigned int reserved_1                         :  4;
    } reg;
} audio_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_noc_port_no_pending_trans_data_bypass : 19;
        unsigned int reserved_0                                  :  1;
        unsigned int idle_flag_adsp_nne_data_bypass              :  1;
        unsigned int idle_flag_adsp1_data_bypass                 :  1;
        unsigned int idle_flag_adsp0_data_bypass                 :  1;
        unsigned int idle_flag_aud_dma_data_bypass               :  1;
        unsigned int idle_flag_aud_perfstat2_data_bypass         :  1;
        unsigned int idle_flag_aud_perfstat1_data_bypass         :  1;
        unsigned int idle_flag_aud_perfstat0_data_bypass         :  1;
        unsigned int reserved_1                                  :  5;
    } reg;
} audio_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_audio_bus_data     : 10;
        unsigned int debounce_out_audio_bus_data    : 10;
        unsigned int debounce_bypass_audio_bus_data :  1;
        unsigned int reserved_0                     :  4;
        unsigned int div_auto_clk_audio_bus_data    :  6;
        unsigned int autofs_en_audio_bus_data       :  1;
    } reg;
} audio_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_audio_bus_data : 16;
        unsigned int _bm_                         : 16;
    } reg;
} audio_crg_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_noc_port_no_pending_trans_cfg_bypass    : 19;
        unsigned int reserved_0                                    :  1;
        unsigned int idle_flag_adsp_nne_cfg_bypass                 :  1;
        unsigned int idle_flag_adsp1_cfg_bypass                    :  1;
        unsigned int idle_flag_adsp0_cfg_bypass                    :  1;
        unsigned int idle_flag_aud_dma_cfg_bypass                  :  1;
        unsigned int idle_flag_aud_perfstat2_cfg_bypass            :  1;
        unsigned int idle_flag_aud_perfstat1_cfg_bypass            :  1;
        unsigned int idle_flag_aud_perfstat0_cfg_bypass            :  1;
        unsigned int lpis2audio_bus_tgt_nopending_trans_cfg_bypass :  1;
        unsigned int reserved_1                                    :  4;
    } reg;
} audio_crg_autofsctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_audio_bus_cfg     : 10;
        unsigned int debounce_out_audio_bus_cfg    : 10;
        unsigned int debounce_bypass_audio_bus_cfg :  1;
        unsigned int reserved_0                    :  4;
        unsigned int div_auto_clk_audio_bus_cfg    :  6;
        unsigned int autofs_en_audio_bus_cfg       :  1;
    } reg;
} audio_crg_autofsctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_audio_bus_cfg : 16;
        unsigned int _bm_                        : 16;
    } reg;
} audio_crg_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_audio_crg_tail : 32;
    } reg;
} audio_crg_m_tail_t;

#endif
