/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for lms_crg
 *
 */

#ifndef __LMS_CRG_REGIF_H__
#define __LMS_CRG_REGIF_H__

#define LMS_CRG_CLKGT0_SET                   0x0010
#define LMS_CRG_CLKGT0_SET_GT_CLK_CAM5_VOTE_SHIFT                             0
#define LMS_CRG_CLKGT0_SET_GT_CLK_I2S7_SHIFT                                  4
#define LMS_CRG_CLKGT0_SET_GT_CLK_I2S8_SHIFT                                  5
#define LMS_CRG_CLKGT0_SET_GT_CLK_CAM6_VOTE_SHIFT                             6
#define LMS_CRG_CLKGT0_CLR                   0x0014
#define LMS_CRG_CLKGT0_CLR_GT_CLK_CAM5_VOTE_SHIFT                             0
#define LMS_CRG_CLKGT0_CLR_GT_CLK_I2S7_SHIFT                                  4
#define LMS_CRG_CLKGT0_CLR_GT_CLK_I2S8_SHIFT                                  5
#define LMS_CRG_CLKGT0_CLR_GT_CLK_CAM6_VOTE_SHIFT                             6
#define LMS_CRG_CLKGT0_READ                  0x0018
#define LMS_CRG_CLKGT0_READ_GT_CLK_CAM5_VOTE_SHIFT                            0
#define LMS_CRG_CLKGT0_READ_GT_CLK_CAM5_VOTE_MASK                             0x00000007
#define LMS_CRG_CLKGT0_READ_GT_CLK_I2S7_SHIFT                                 4
#define LMS_CRG_CLKGT0_READ_GT_CLK_I2S7_MASK                                  0x00000010
#define LMS_CRG_CLKGT0_READ_GT_CLK_I2S8_SHIFT                                 5
#define LMS_CRG_CLKGT0_READ_GT_CLK_I2S8_MASK                                  0x00000020
#define LMS_CRG_CLKGT0_READ_GT_CLK_CAM6_VOTE_SHIFT                            6
#define LMS_CRG_CLKGT0_READ_GT_CLK_CAM6_VOTE_MASK                             0x000001c0
#define LMS_CRG_CLKST0                       0x001c
#define LMS_CRG_CLKST0_ST_CLK_CAM5_SHIFT                                      0
#define LMS_CRG_CLKST0_ST_CLK_CAM5_MASK                                       0x00000001
#define LMS_CRG_CLKST0_ST_CLK_I2S7_SHIFT                                      4
#define LMS_CRG_CLKST0_ST_CLK_I2S7_MASK                                       0x00000010
#define LMS_CRG_CLKST0_ST_CLK_I2S8_SHIFT                                      5
#define LMS_CRG_CLKST0_ST_CLK_I2S8_MASK                                       0x00000020
#define LMS_CRG_CLKST0_ST_CLK_CAM6_SHIFT                                      6
#define LMS_CRG_CLKST0_ST_CLK_CAM6_MASK                                       0x00000040
#define LMS_CRG_CLKGT1_SET                   0x0020
#define LMS_CRG_CLKGT1_SET_GT_CLK_CSI_RX_PHY_CFG_SHIFT                        0
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_RTC1_SHIFT                              1
#define LMS_CRG_CLKGT1_SET_GT_PCLK_LMS_RTC1_SHIFT                             2
#define LMS_CRG_CLKGT1_SET_GT_CLK_VAD_SHIFT                                   3
#define LMS_CRG_CLKGT1_SET_GT_CLK_VAD_PDM_SHIFT                               4
#define LMS_CRG_CLKGT1_SET_GT_CLK_VAD_I2S_SHIFT                               5
#define LMS_CRG_CLKGT1_SET_GT_PCLK_LMS_TIMER2_SHIFT                           6
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_TIMER00_SHIFT                           7
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_TIMER60_SHIFT                           8
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_TIMER80_SHIFT                           9
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_TIMER81_SHIFT                           10
#define LMS_CRG_CLKGT1_SET_GT_CLK_CODEC_SHIFT                                 11
#define LMS_CRG_CLKGT1_SET_GT_CLK_VAD_I2S_LMS2EXT_SHIFT                       16
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S6_LMS2EXT_SHIFT                      17
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S6_SHIFT                              18
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S7_LMS2EXT_SHIFT                      19
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S7_SHIFT                              20
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S8_LMS2EXT_SHIFT                      21
#define LMS_CRG_CLKGT1_SET_GT_CLK_LMS_I2S8_SHIFT                              22
#define LMS_CRG_CLKGT1_SET_GT_PCLK_LMS_I2S6_SHIFT                             23
#define LMS_CRG_CLKGT1_SET_GT_PCLK_LMS_I2S7_SHIFT                             24
#define LMS_CRG_CLKGT1_SET_GT_PCLK_LMS_I2S8_SHIFT                             25
#define LMS_CRG_CLKGT1_SET_GT_PCLK_SPI12_SHIFT                                26
#define LMS_CRG_CLKGT1_SET_GT_CLK_SPI12_SHIFT                                 27
#define LMS_CRG_CLKGT1_SET_GT_PCLK_SPI13_SHIFT                                28
#define LMS_CRG_CLKGT1_SET_GT_CLK_SPI13_SHIFT                                 29
#define LMS_CRG_CLKGT1_SET_GT_PCLK_SPI14_SHIFT                                30
#define LMS_CRG_CLKGT1_SET_GT_CLK_SPI14_SHIFT                                 31
#define LMS_CRG_CLKGT1_CLR                   0x0024
#define LMS_CRG_CLKGT1_CLR_GT_CLK_CSI_RX_PHY_CFG_SHIFT                        0
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_RTC1_SHIFT                              1
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_LMS_RTC1_SHIFT                             2
#define LMS_CRG_CLKGT1_CLR_GT_CLK_VAD_SHIFT                                   3
#define LMS_CRG_CLKGT1_CLR_GT_CLK_VAD_PDM_SHIFT                               4
#define LMS_CRG_CLKGT1_CLR_GT_CLK_VAD_I2S_SHIFT                               5
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_LMS_TIMER2_SHIFT                           6
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_TIMER00_SHIFT                           7
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_TIMER60_SHIFT                           8
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_TIMER80_SHIFT                           9
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_TIMER81_SHIFT                           10
#define LMS_CRG_CLKGT1_CLR_GT_CLK_CODEC_SHIFT                                 11
#define LMS_CRG_CLKGT1_CLR_GT_CLK_VAD_I2S_LMS2EXT_SHIFT                       16
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S6_LMS2EXT_SHIFT                      17
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S6_SHIFT                              18
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S7_LMS2EXT_SHIFT                      19
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S7_SHIFT                              20
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S8_LMS2EXT_SHIFT                      21
#define LMS_CRG_CLKGT1_CLR_GT_CLK_LMS_I2S8_SHIFT                              22
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_LMS_I2S6_SHIFT                             23
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_LMS_I2S7_SHIFT                             24
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_LMS_I2S8_SHIFT                             25
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_SPI12_SHIFT                                26
#define LMS_CRG_CLKGT1_CLR_GT_CLK_SPI12_SHIFT                                 27
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_SPI13_SHIFT                                28
#define LMS_CRG_CLKGT1_CLR_GT_CLK_SPI13_SHIFT                                 29
#define LMS_CRG_CLKGT1_CLR_GT_PCLK_SPI14_SHIFT                                30
#define LMS_CRG_CLKGT1_CLR_GT_CLK_SPI14_SHIFT                                 31
#define LMS_CRG_CLKGT1_READ                  0x0028
#define LMS_CRG_CLKGT1_READ_GT_CLK_CSI_RX_PHY_CFG_SHIFT                       0
#define LMS_CRG_CLKGT1_READ_GT_CLK_CSI_RX_PHY_CFG_MASK                        0x00000001
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_RTC1_SHIFT                             1
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_RTC1_MASK                              0x00000002
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_RTC1_SHIFT                            2
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_RTC1_MASK                             0x00000004
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_SHIFT                                  3
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_MASK                                   0x00000008
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_PDM_SHIFT                              4
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_PDM_MASK                               0x00000010
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_I2S_SHIFT                              5
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_I2S_MASK                               0x00000020
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_TIMER2_SHIFT                          6
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_TIMER2_MASK                           0x00000040
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER00_SHIFT                          7
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER00_MASK                           0x00000080
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER60_SHIFT                          8
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER60_MASK                           0x00000100
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER80_SHIFT                          9
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER80_MASK                           0x00000200
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER81_SHIFT                          10
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_TIMER81_MASK                           0x00000400
#define LMS_CRG_CLKGT1_READ_GT_CLK_CODEC_SHIFT                                11
#define LMS_CRG_CLKGT1_READ_GT_CLK_CODEC_MASK                                 0x00000800
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_I2S_LMS2EXT_SHIFT                      16
#define LMS_CRG_CLKGT1_READ_GT_CLK_VAD_I2S_LMS2EXT_MASK                       0x00010000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S6_LMS2EXT_SHIFT                     17
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S6_LMS2EXT_MASK                      0x00020000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S6_SHIFT                             18
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S6_MASK                              0x00040000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S7_LMS2EXT_SHIFT                     19
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S7_LMS2EXT_MASK                      0x00080000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S7_SHIFT                             20
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S7_MASK                              0x00100000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S8_LMS2EXT_SHIFT                     21
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S8_LMS2EXT_MASK                      0x00200000
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S8_SHIFT                             22
#define LMS_CRG_CLKGT1_READ_GT_CLK_LMS_I2S8_MASK                              0x00400000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S6_SHIFT                            23
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S6_MASK                             0x00800000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S7_SHIFT                            24
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S7_MASK                             0x01000000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S8_SHIFT                            25
#define LMS_CRG_CLKGT1_READ_GT_PCLK_LMS_I2S8_MASK                             0x02000000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI12_SHIFT                               26
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI12_MASK                                0x04000000
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI12_SHIFT                                27
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI12_MASK                                 0x08000000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI13_SHIFT                               28
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI13_MASK                                0x10000000
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI13_SHIFT                                29
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI13_MASK                                 0x20000000
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI14_SHIFT                               30
#define LMS_CRG_CLKGT1_READ_GT_PCLK_SPI14_MASK                                0x40000000
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI14_SHIFT                                31
#define LMS_CRG_CLKGT1_READ_GT_CLK_SPI14_MASK                                 0x80000000
#define LMS_CRG_CLKST1                       0x002c
#define LMS_CRG_CLKST1_ST_CLK_CSI_RX_PHY_CFG_SHIFT                            0
#define LMS_CRG_CLKST1_ST_CLK_CSI_RX_PHY_CFG_MASK                             0x00000001
#define LMS_CRG_CLKST1_ST_CLK_LMS_RTC1_SHIFT                                  1
#define LMS_CRG_CLKST1_ST_CLK_LMS_RTC1_MASK                                   0x00000002
#define LMS_CRG_CLKST1_ST_PCLK_LMS_RTC1_SHIFT                                 2
#define LMS_CRG_CLKST1_ST_PCLK_LMS_RTC1_MASK                                  0x00000004
#define LMS_CRG_CLKST1_ST_CLK_VAD_SHIFT                                       3
#define LMS_CRG_CLKST1_ST_CLK_VAD_MASK                                        0x00000008
#define LMS_CRG_CLKST1_ST_CLK_VAD_PDM_SHIFT                                   4
#define LMS_CRG_CLKST1_ST_CLK_VAD_PDM_MASK                                    0x00000010
#define LMS_CRG_CLKST1_ST_CLK_VAD_I2S_SHIFT                                   5
#define LMS_CRG_CLKST1_ST_CLK_VAD_I2S_MASK                                    0x00000020
#define LMS_CRG_CLKST1_ST_PCLK_LMS_TIMER2_SHIFT                               6
#define LMS_CRG_CLKST1_ST_PCLK_LMS_TIMER2_MASK                                0x00000040
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER00_SHIFT                               7
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER00_MASK                                0x00000080
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER60_SHIFT                               8
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER60_MASK                                0x00000100
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER80_SHIFT                               9
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER80_MASK                                0x00000200
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER81_SHIFT                               10
#define LMS_CRG_CLKST1_ST_CLK_LMS_TIMER81_MASK                                0x00000400
#define LMS_CRG_CLKST1_ST_CLK_CODEC_SHIFT                                     11
#define LMS_CRG_CLKST1_ST_CLK_CODEC_MASK                                      0x00000800
#define LMS_CRG_CLKST1_ST_CLK_VAD_I2S_LMS2EXT_SHIFT                           16
#define LMS_CRG_CLKST1_ST_CLK_VAD_I2S_LMS2EXT_MASK                            0x00010000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S6_LMS2EXT_SHIFT                          17
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S6_LMS2EXT_MASK                           0x00020000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S6_SHIFT                                  18
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S6_MASK                                   0x00040000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S7_LMS2EXT_SHIFT                          19
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S7_LMS2EXT_MASK                           0x00080000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S7_SHIFT                                  20
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S7_MASK                                   0x00100000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S8_LMS2EXT_SHIFT                          21
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S8_LMS2EXT_MASK                           0x00200000
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S8_SHIFT                                  22
#define LMS_CRG_CLKST1_ST_CLK_LMS_I2S8_MASK                                   0x00400000
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S6_SHIFT                                 23
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S6_MASK                                  0x00800000
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S7_SHIFT                                 24
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S7_MASK                                  0x01000000
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S8_SHIFT                                 25
#define LMS_CRG_CLKST1_ST_PCLK_LMS_I2S8_MASK                                  0x02000000
#define LMS_CRG_CLKST1_ST_PCLK_SPI12_SHIFT                                    26
#define LMS_CRG_CLKST1_ST_PCLK_SPI12_MASK                                     0x04000000
#define LMS_CRG_CLKST1_ST_CLK_SPI12_SHIFT                                     27
#define LMS_CRG_CLKST1_ST_CLK_SPI12_MASK                                      0x08000000
#define LMS_CRG_CLKST1_ST_PCLK_SPI13_SHIFT                                    28
#define LMS_CRG_CLKST1_ST_PCLK_SPI13_MASK                                     0x10000000
#define LMS_CRG_CLKST1_ST_CLK_SPI13_SHIFT                                     29
#define LMS_CRG_CLKST1_ST_CLK_SPI13_MASK                                      0x20000000
#define LMS_CRG_CLKST1_ST_PCLK_SPI14_SHIFT                                    30
#define LMS_CRG_CLKST1_ST_PCLK_SPI14_MASK                                     0x40000000
#define LMS_CRG_CLKST1_ST_CLK_SPI14_SHIFT                                     31
#define LMS_CRG_CLKST1_ST_CLK_SPI14_MASK                                      0x80000000
#define LMS_CRG_RST0_SET                     0x0030
#define LMS_CRG_RST0_SET_IP_PRST_UFS_APB_N_SHIFT                              0
#define LMS_CRG_RST0_SET_IP_RST_UFS_SYS_N_SHIFT                               1
#define LMS_CRG_RST0_SET_IP_RST_UFS_CRG_N_SHIFT                               2
#define LMS_CRG_RST0_SET_IP_RST_LMS_RTC1_N_SHIFT                              3
#define LMS_CRG_RST0_SET_IP_PRST_LMS_RTC1_N_SHIFT                             4
#define LMS_CRG_RST0_SET_IP_RST_VAD_N_SHIFT                                   5
#define LMS_CRG_RST0_SET_IP_RST_VAD_PDM_N_SHIFT                               6
#define LMS_CRG_RST0_SET_IP_RST_VAD_I2S_N_SHIFT                               7
#define LMS_CRG_RST0_SET_IP_PRST_LMS_TIMER2_N_SHIFT                           8
#define LMS_CRG_RST0_SET_IP_RST_LMS_TIMER00_N_SHIFT                           9
#define LMS_CRG_RST0_SET_IP_RST_LMS_TIMER60_N_SHIFT                           10
#define LMS_CRG_RST0_SET_IP_RST_LMS_TIMER80_N_SHIFT                           11
#define LMS_CRG_RST0_SET_IP_RST_LMS_TIMER81_N_SHIFT                           12
#define LMS_CRG_RST0_SET_IP_RST_VAD_CFG_N_SHIFT                               13
#define LMS_CRG_RST0_SET_IP_RST_VAD_I2S_CFG_N_SHIFT                           14
#define LMS_CRG_RST0_SET_IP_PRST_I3C5_N_SHIFT                                 15
#define LMS_CRG_RST0_SET_IP_PRST_I3C6_N_SHIFT                                 16
#define LMS_CRG_RST0_SET_IP_PRST_LMS_I2S6_N_SHIFT                             17
#define LMS_CRG_RST0_SET_IP_RST_LMS_I2S6_N_SHIFT                              18
#define LMS_CRG_RST0_SET_IP_PRST_LMS_I2S7_N_SHIFT                             19
#define LMS_CRG_RST0_SET_IP_RST_LMS_I2S7_N_SHIFT                              20
#define LMS_CRG_RST0_SET_IP_PRST_LMS_I2S8_N_SHIFT                             21
#define LMS_CRG_RST0_SET_IP_RST_LMS_I2S8_N_SHIFT                              22
#define LMS_CRG_RST0_SET_IP_PRST_SPI12_N_SHIFT                                23
#define LMS_CRG_RST0_SET_IP_PRST_SPI13_N_SHIFT                                24
#define LMS_CRG_RST0_SET_IP_PRST_SPI14_N_SHIFT                                25
#define LMS_CRG_RST0_CLR                     0x0034
#define LMS_CRG_RST0_CLR_IP_PRST_UFS_APB_N_SHIFT                              0
#define LMS_CRG_RST0_CLR_IP_RST_UFS_SYS_N_SHIFT                               1
#define LMS_CRG_RST0_CLR_IP_RST_UFS_CRG_N_SHIFT                               2
#define LMS_CRG_RST0_CLR_IP_RST_LMS_RTC1_N_SHIFT                              3
#define LMS_CRG_RST0_CLR_IP_PRST_LMS_RTC1_N_SHIFT                             4
#define LMS_CRG_RST0_CLR_IP_RST_VAD_N_SHIFT                                   5
#define LMS_CRG_RST0_CLR_IP_RST_VAD_PDM_N_SHIFT                               6
#define LMS_CRG_RST0_CLR_IP_RST_VAD_I2S_N_SHIFT                               7
#define LMS_CRG_RST0_CLR_IP_PRST_LMS_TIMER2_N_SHIFT                           8
#define LMS_CRG_RST0_CLR_IP_RST_LMS_TIMER00_N_SHIFT                           9
#define LMS_CRG_RST0_CLR_IP_RST_LMS_TIMER60_N_SHIFT                           10
#define LMS_CRG_RST0_CLR_IP_RST_LMS_TIMER80_N_SHIFT                           11
#define LMS_CRG_RST0_CLR_IP_RST_LMS_TIMER81_N_SHIFT                           12
#define LMS_CRG_RST0_CLR_IP_RST_VAD_CFG_N_SHIFT                               13
#define LMS_CRG_RST0_CLR_IP_RST_VAD_I2S_CFG_N_SHIFT                           14
#define LMS_CRG_RST0_CLR_IP_PRST_I3C5_N_SHIFT                                 15
#define LMS_CRG_RST0_CLR_IP_PRST_I3C6_N_SHIFT                                 16
#define LMS_CRG_RST0_CLR_IP_PRST_LMS_I2S6_N_SHIFT                             17
#define LMS_CRG_RST0_CLR_IP_RST_LMS_I2S6_N_SHIFT                              18
#define LMS_CRG_RST0_CLR_IP_PRST_LMS_I2S7_N_SHIFT                             19
#define LMS_CRG_RST0_CLR_IP_RST_LMS_I2S7_N_SHIFT                              20
#define LMS_CRG_RST0_CLR_IP_PRST_LMS_I2S8_N_SHIFT                             21
#define LMS_CRG_RST0_CLR_IP_RST_LMS_I2S8_N_SHIFT                              22
#define LMS_CRG_RST0_CLR_IP_PRST_SPI12_N_SHIFT                                23
#define LMS_CRG_RST0_CLR_IP_PRST_SPI13_N_SHIFT                                24
#define LMS_CRG_RST0_CLR_IP_PRST_SPI14_N_SHIFT                                25
#define LMS_CRG_RST0_READ                    0x0038
#define LMS_CRG_RST0_READ_IP_PRST_UFS_APB_N_SHIFT                             0
#define LMS_CRG_RST0_READ_IP_PRST_UFS_APB_N_MASK                              0x00000001
#define LMS_CRG_RST0_READ_IP_RST_UFS_SYS_N_SHIFT                              1
#define LMS_CRG_RST0_READ_IP_RST_UFS_SYS_N_MASK                               0x00000002
#define LMS_CRG_RST0_READ_IP_RST_UFS_CRG_N_SHIFT                              2
#define LMS_CRG_RST0_READ_IP_RST_UFS_CRG_N_MASK                               0x00000004
#define LMS_CRG_RST0_READ_IP_RST_LMS_RTC1_N_SHIFT                             3
#define LMS_CRG_RST0_READ_IP_RST_LMS_RTC1_N_MASK                              0x00000008
#define LMS_CRG_RST0_READ_IP_PRST_LMS_RTC1_N_SHIFT                            4
#define LMS_CRG_RST0_READ_IP_PRST_LMS_RTC1_N_MASK                             0x00000010
#define LMS_CRG_RST0_READ_IP_RST_VAD_N_SHIFT                                  5
#define LMS_CRG_RST0_READ_IP_RST_VAD_N_MASK                                   0x00000020
#define LMS_CRG_RST0_READ_IP_RST_VAD_PDM_N_SHIFT                              6
#define LMS_CRG_RST0_READ_IP_RST_VAD_PDM_N_MASK                               0x00000040
#define LMS_CRG_RST0_READ_IP_RST_VAD_I2S_N_SHIFT                              7
#define LMS_CRG_RST0_READ_IP_RST_VAD_I2S_N_MASK                               0x00000080
#define LMS_CRG_RST0_READ_IP_PRST_LMS_TIMER2_N_SHIFT                          8
#define LMS_CRG_RST0_READ_IP_PRST_LMS_TIMER2_N_MASK                           0x00000100
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER00_N_SHIFT                          9
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER00_N_MASK                           0x00000200
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER60_N_SHIFT                          10
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER60_N_MASK                           0x00000400
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER80_N_SHIFT                          11
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER80_N_MASK                           0x00000800
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER81_N_SHIFT                          12
#define LMS_CRG_RST0_READ_IP_RST_LMS_TIMER81_N_MASK                           0x00001000
#define LMS_CRG_RST0_READ_IP_RST_VAD_CFG_N_SHIFT                              13
#define LMS_CRG_RST0_READ_IP_RST_VAD_CFG_N_MASK                               0x00002000
#define LMS_CRG_RST0_READ_IP_RST_VAD_I2S_CFG_N_SHIFT                          14
#define LMS_CRG_RST0_READ_IP_RST_VAD_I2S_CFG_N_MASK                           0x00004000
#define LMS_CRG_RST0_READ_IP_PRST_I3C5_N_SHIFT                                15
#define LMS_CRG_RST0_READ_IP_PRST_I3C5_N_MASK                                 0x00008000
#define LMS_CRG_RST0_READ_IP_PRST_I3C6_N_SHIFT                                16
#define LMS_CRG_RST0_READ_IP_PRST_I3C6_N_MASK                                 0x00010000
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S6_N_SHIFT                            17
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S6_N_MASK                             0x00020000
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S6_N_SHIFT                             18
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S6_N_MASK                              0x00040000
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S7_N_SHIFT                            19
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S7_N_MASK                             0x00080000
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S7_N_SHIFT                             20
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S7_N_MASK                              0x00100000
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S8_N_SHIFT                            21
#define LMS_CRG_RST0_READ_IP_PRST_LMS_I2S8_N_MASK                             0x00200000
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S8_N_SHIFT                             22
#define LMS_CRG_RST0_READ_IP_RST_LMS_I2S8_N_MASK                              0x00400000
#define LMS_CRG_RST0_READ_IP_PRST_SPI12_N_SHIFT                               23
#define LMS_CRG_RST0_READ_IP_PRST_SPI12_N_MASK                                0x00800000
#define LMS_CRG_RST0_READ_IP_PRST_SPI13_N_SHIFT                               24
#define LMS_CRG_RST0_READ_IP_PRST_SPI13_N_MASK                                0x01000000
#define LMS_CRG_RST0_READ_IP_PRST_SPI14_N_SHIFT                               25
#define LMS_CRG_RST0_READ_IP_PRST_SPI14_N_MASK                                0x02000000
#define LMS_CRG_CLKGT2_SET                   0x0040
#define LMS_CRG_CLKGT2_SET_GT_PCLK_I3C5_VOTE_SHIFT                            0
#define LMS_CRG_CLKGT2_SET_GT_CLK_I3C5_VOTE_SHIFT                             3
#define LMS_CRG_CLKGT2_SET_GT_PCLK_I3C6_VOTE_SHIFT                            6
#define LMS_CRG_CLKGT2_SET_GT_CLK_I3C6_VOTE_SHIFT                             9
#define LMS_CRG_CLKGT2_CLR                   0x0044
#define LMS_CRG_CLKGT2_CLR_GT_PCLK_I3C5_VOTE_SHIFT                            0
#define LMS_CRG_CLKGT2_CLR_GT_CLK_I3C5_VOTE_SHIFT                             3
#define LMS_CRG_CLKGT2_CLR_GT_PCLK_I3C6_VOTE_SHIFT                            6
#define LMS_CRG_CLKGT2_CLR_GT_CLK_I3C6_VOTE_SHIFT                             9
#define LMS_CRG_CLKGT2_READ                  0x0048
#define LMS_CRG_CLKGT2_READ_GT_PCLK_I3C5_VOTE_SHIFT                           0
#define LMS_CRG_CLKGT2_READ_GT_PCLK_I3C5_VOTE_MASK                            0x00000007
#define LMS_CRG_CLKGT2_READ_GT_CLK_I3C5_VOTE_SHIFT                            3
#define LMS_CRG_CLKGT2_READ_GT_CLK_I3C5_VOTE_MASK                             0x00000038
#define LMS_CRG_CLKGT2_READ_GT_PCLK_I3C6_VOTE_SHIFT                           6
#define LMS_CRG_CLKGT2_READ_GT_PCLK_I3C6_VOTE_MASK                            0x000001c0
#define LMS_CRG_CLKGT2_READ_GT_CLK_I3C6_VOTE_SHIFT                            9
#define LMS_CRG_CLKGT2_READ_GT_CLK_I3C6_VOTE_MASK                             0x00000e00
#define LMS_CRG_CLKST2                       0x004c
#define LMS_CRG_CLKST2_ST_PCLK_I3C5_SHIFT                                     0
#define LMS_CRG_CLKST2_ST_PCLK_I3C5_MASK                                      0x00000001
#define LMS_CRG_CLKST2_ST_CLK_I3C5_SHIFT                                      3
#define LMS_CRG_CLKST2_ST_CLK_I3C5_MASK                                       0x00000008
#define LMS_CRG_CLKST2_ST_PCLK_I3C6_SHIFT                                     6
#define LMS_CRG_CLKST2_ST_PCLK_I3C6_MASK                                      0x00000040
#define LMS_CRG_CLKST2_ST_CLK_I3C6_SHIFT                                      9
#define LMS_CRG_CLKST2_ST_CLK_I3C6_MASK                                       0x00000200
#define LMS_CRG_CLKDIV0                      0x0100
#define LMS_CRG_CLKDIV0_SC_GT_CLK_VAD_SHIFT                                   0
#define LMS_CRG_CLKDIV0_SC_GT_CLK_VAD_MASK                                    0x00000001
#define LMS_CRG_CLKDIV0_DIV_CLK_VAD_SHIFT                                     1
#define LMS_CRG_CLKDIV0_DIV_CLK_VAD_MASK                                      0x0000007e
#define LMS_CRG_CLKDIV0_SC_GT_CLK_VAD_PDM_SHIFT                               7
#define LMS_CRG_CLKDIV0_SC_GT_CLK_VAD_PDM_MASK                                0x00000080
#define LMS_CRG_CLKDIV0_DIV_CLK_VAD_PDM_SHIFT                                 8
#define LMS_CRG_CLKDIV0_DIV_CLK_VAD_PDM_MASK                                  0x00003f00
#define LMS_CRG_CLKDIV1                      0x0104
#define LMS_CRG_CLKDIV1_SC_GT_CLK_VAD_I2S_SHIFT                               0
#define LMS_CRG_CLKDIV1_SC_GT_CLK_VAD_I2S_MASK                                0x00000001
#define LMS_CRG_CLKDIV1_DIV_CLK_VAD_I2S_PRE_SHIFT                             1
#define LMS_CRG_CLKDIV1_DIV_CLK_VAD_I2S_PRE_MASK                              0x0000007e
#define LMS_CRG_CLKDIV1_DIV_CLK_VAD_I2S_SHIFT                                 7
#define LMS_CRG_CLKDIV1_DIV_CLK_VAD_I2S_MASK                                  0x00000180
#define LMS_CRG_CLKDIV1_SC_GT_CLK_CODEC_SHIFT                                 9
#define LMS_CRG_CLKDIV1_SC_GT_CLK_CODEC_MASK                                  0x00000200
#define LMS_CRG_CLKDIV1_DIV_CLK_CODEC_SHIFT                                   10
#define LMS_CRG_CLKDIV1_DIV_CLK_CODEC_MASK                                    0x0000fc00
#define LMS_CRG_CLKDIV2                      0x0108
#define LMS_CRG_CLKDIV2_SC_GT_CLK_CSI_RX_PHY_CFG_SHIFT                        0
#define LMS_CRG_CLKDIV2_SC_GT_CLK_CSI_RX_PHY_CFG_MASK                         0x00000001
#define LMS_CRG_CLKDIV2_DIV_CLK_CSI_RX_PHY_CFG_SHIFT                          1
#define LMS_CRG_CLKDIV2_DIV_CLK_CSI_RX_PHY_CFG_MASK                           0x0000007e
#define LMS_CRG_CLKDIV3                      0x010c
#define LMS_CRG_CLKDIV3_SC_GT_CLK_LPPLL_TEST_SHIFT                            0
#define LMS_CRG_CLKDIV3_SC_GT_CLK_LPPLL_TEST_MASK                             0x00000001
#define LMS_CRG_CLKDIV3_DIV_CLK_LPPLL_TEST_SHIFT                              1
#define LMS_CRG_CLKDIV3_DIV_CLK_LPPLL_TEST_MASK                               0x0000007e
#define LMS_CRG_CLKDIV3_SC_GT_CLK_LMS_I2S6_SHIFT                              7
#define LMS_CRG_CLKDIV3_SC_GT_CLK_LMS_I2S6_MASK                               0x00000080
#define LMS_CRG_CLKDIV3_DIV_CLK_LMS_I2S6_FIR_SHIFT                            8
#define LMS_CRG_CLKDIV3_DIV_CLK_LMS_I2S6_FIR_MASK                             0x00003f00
#define LMS_CRG_CLKDIV3_DIV_CLK_LMS_I2S6_SHIFT                                14
#define LMS_CRG_CLKDIV3_DIV_CLK_LMS_I2S6_MASK                                 0x0000c000
#define LMS_CRG_CLKDIV4                      0x0110
#define LMS_CRG_CLKDIV4_SC_GT_CLK_LMS_I2S7_SHIFT                              0
#define LMS_CRG_CLKDIV4_SC_GT_CLK_LMS_I2S7_MASK                               0x00000001
#define LMS_CRG_CLKDIV4_DIV_CLK_LMS_I2S7_FIR_SHIFT                            1
#define LMS_CRG_CLKDIV4_DIV_CLK_LMS_I2S7_FIR_MASK                             0x0000007e
#define LMS_CRG_CLKDIV4_DIV_CLK_LMS_I2S7_SHIFT                                7
#define LMS_CRG_CLKDIV4_DIV_CLK_LMS_I2S7_MASK                                 0x00000180
#define LMS_CRG_CLKDIV5                      0x0114
#define LMS_CRG_CLKDIV5_SC_GT_CLK_LMS_I2S8_SHIFT                              0
#define LMS_CRG_CLKDIV5_SC_GT_CLK_LMS_I2S8_MASK                               0x00000001
#define LMS_CRG_CLKDIV5_DIV_CLK_LMS_I2S8_FIR_SHIFT                            1
#define LMS_CRG_CLKDIV5_DIV_CLK_LMS_I2S8_FIR_MASK                             0x0000007e
#define LMS_CRG_CLKDIV5_DIV_CLK_LMS_I2S8_SHIFT                                7
#define LMS_CRG_CLKDIV5_DIV_CLK_LMS_I2S8_MASK                                 0x00000180
#define LMS_CRG_CLKDIV6                      0x0118
#define LMS_CRG_CLKDIV6_SC_GT_CLK_SPI12_SHIFT                                 0
#define LMS_CRG_CLKDIV6_SC_GT_CLK_SPI12_MASK                                  0x00000001
#define LMS_CRG_CLKDIV6_DIV_CLK_SPI12_SHIFT                                   1
#define LMS_CRG_CLKDIV6_DIV_CLK_SPI12_MASK                                    0x0000007e
#define LMS_CRG_CLKDIV6_SC_GT_CLK_SPI13_SHIFT                                 7
#define LMS_CRG_CLKDIV6_SC_GT_CLK_SPI13_MASK                                  0x00000080
#define LMS_CRG_CLKDIV6_DIV_CLK_SPI13_SHIFT                                   8
#define LMS_CRG_CLKDIV6_DIV_CLK_SPI13_MASK                                    0x00003f00
#define LMS_CRG_CLKDIV7                      0x011c
#define LMS_CRG_CLKDIV7_SC_GT_CLK_SPI14_SHIFT                                 0
#define LMS_CRG_CLKDIV7_SC_GT_CLK_SPI14_MASK                                  0x00000001
#define LMS_CRG_CLKDIV7_DIV_CLK_SPI14_SHIFT                                   1
#define LMS_CRG_CLKDIV7_DIV_CLK_SPI14_MASK                                    0x0000007e
#define LMS_CRG_CLKDIV8                      0x0120
#define LMS_CRG_CLKDIV8_SC_GT_CLK_SYS_DIV_VOTE_SHIFT                          0
#define LMS_CRG_CLKDIV8_SC_GT_CLK_SYS_DIV_VOTE_MASK                           0x00000007
#define LMS_CRG_CLKDIV8_SC_GT_CLK_CAM_DIV_VOTE_SHIFT                          3
#define LMS_CRG_CLKDIV8_SC_GT_CLK_CAM_DIV_VOTE_MASK                           0x00000038
#define LMS_CRG_CLKDIV8_DIV_CLK_CAM_DIV_SHIFT                                 6
#define LMS_CRG_CLKDIV8_DIV_CLK_CAM_DIV_MASK                                  0x00000fc0
#define LMS_CRG_CLKSEL0                      0x0150
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM5_SHIFT                                    1
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM5_MASK                                     0x00000002
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM6_SHIFT                                    2
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM6_MASK                                     0x00000004
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM_MUX_SHIFT                                 3
#define LMS_CRG_CLKSEL0_SEL_CLK_CAM_MUX_MASK                                  0x00000008
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S6_SHIFT                                4
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S6_MASK                                 0x00000010
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S7_SHIFT                                5
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S7_MASK                                 0x00000020
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S8_SHIFT                                6
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_I2S8_MASK                                 0x00000040
#define LMS_CRG_CLKSEL0_SEL_CLK_VAD_SHIFT                                     8
#define LMS_CRG_CLKSEL0_SEL_CLK_VAD_MASK                                      0x00000300
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER00_SHIFT                             10
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER00_MASK                              0x00000400
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER60_SHIFT                             11
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER60_MASK                              0x00000800
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER80_SHIFT                             12
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER80_MASK                              0x00001000
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER81_SHIFT                             13
#define LMS_CRG_CLKSEL0_SEL_CLK_LMS_TIMER81_MASK                              0x00002000
#define LMS_CRG_CLKSEL0_SEL_CLK_CODEC_SHIFT                                   14
#define LMS_CRG_CLKSEL0_SEL_CLK_CODEC_MASK                                    0x0000c000
#define LMS_CRG_CLKSEL1                      0x0154
#define LMS_CRG_CLKSEL1_SEL_CLK_VAD_I2S_SHIFT                                 0
#define LMS_CRG_CLKSEL1_SEL_CLK_VAD_I2S_MASK                                  0x00000001
#define LMS_CRG_CLKSEL1_SEL_CLK_LMS_PLL_TEST_SHIFT                            1
#define LMS_CRG_CLKSEL1_SEL_CLK_LMS_PLL_TEST_MASK                             0x00000002
#define LMS_CRG_PERISTAT0                    0x0200
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_SHIFT                              0
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_MASK                               0x00000001
#define LMS_CRG_PERISTAT0_DIV_DONE_PCLK_LMS_ALL_DCDR_INI_SHIFT                1
#define LMS_CRG_PERISTAT0_DIV_DONE_PCLK_LMS_ALL_DCDR_INI_MASK                 0x00000002
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_GPIODB_SHIFT                      2
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_GPIODB_MASK                       0x00000004
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CODEC_SHIFT                            3
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CODEC_MASK                             0x00000008
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_I2S_PRE_SHIFT                      4
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_I2S_PRE_MASK                       0x00000010
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_I2S_SHIFT                          5
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_I2S_MASK                           0x00000020
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_I3C5_SHIFT                             6
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_I3C5_MASK                              0x00000040
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CSI_RX_PHY_CFG_SHIFT                   7
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CSI_RX_PHY_CFG_MASK                    0x00000080
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_TIMESTAMP_SHIFT                    8
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_TIMESTAMP_MASK                     0x00000100
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S6_SHIFT                         9
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S6_MASK                          0x00000200
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S7_SHIFT                         10
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S7_MASK                          0x00000400
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S8_SHIFT                         11
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S8_MASK                          0x00000800
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI12_SHIFT                            12
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI12_MASK                             0x00001000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI13_SHIFT                            13
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI13_MASK                             0x00002000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI14_SHIFT                            14
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI14_MASK                             0x00004000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S6_FIR_SHIFT                     15
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S6_FIR_MASK                      0x00008000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S7_FIR_SHIFT                     16
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S7_FIR_MASK                      0x00010000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S8_FIR_SHIFT                     17
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_I2S8_FIR_MASK                      0x00020000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CAM_DIV_SHIFT                          18
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_CAM_DIV_MASK                           0x00040000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_SPMI_SHIFT                         19
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_SPMI_MASK                          0x00080000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_TIMER_H_SHIFT                      20
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_LMS_TIMER_H_MASK                       0x00100000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_PLL_LOGIC_DIV_SHIFT                    23
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_PLL_LOGIC_DIV_MASK                     0x00800000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_PLL_LOGIC_LP32KPLL_DIV_SHIFT           24
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_PLL_LOGIC_LP32KPLL_DIV_MASK            0x01000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI10_SHIFT                            25
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI10_MASK                             0x02000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI11_SHIFT                            26
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI11_MASK                             0x04000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI15_DMA_SHIFT                        27
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI15_DMA_MASK                         0x08000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI16_DMA_SHIFT                        28
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SPI16_DMA_MASK                         0x10000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_PDM_SHIFT                          29
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_VAD_PDM_MASK                           0x20000000
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SYS_AOC_SHIFT                          31
#define LMS_CRG_PERISTAT0_DIV_DONE_CLK_SYS_AOC_MASK                           0x80000000
#define LMS_CRG_PERISTAT1                    0x0210
#define LMS_CRG_PERISTAT1_SW_ACK_PCLK_LMS_SW_SHIFT                            0
#define LMS_CRG_PERISTAT1_SW_ACK_PCLK_LMS_SW_MASK                             0x00000007
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_LMS_SPMI_SW_SHIFT                        3
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_LMS_SPMI_SW_MASK                         0x00000038
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_PLL_LOGIC_SHIFT                          6
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_PLL_LOGIC_MASK                           0x000000c0
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_LMS_IP_SW_SHIFT                          8
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_LMS_IP_SW_MASK                           0x00000300
#define LMS_CRG_PERISTAT1_SW_ACK_PCLK_LMS_ALL_DCDR_SW_SHIFT                   10
#define LMS_CRG_PERISTAT1_SW_ACK_PCLK_LMS_ALL_DCDR_SW_MASK                    0x00001c00
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_SYS_PERI_SHIFT                           13
#define LMS_CRG_PERISTAT1_SW_ACK_CLK_SYS_PERI_MASK                            0x00006000
#define LMS_CRG_LP32KPLL_DEBUG_STATE         0x0800
#define LMS_CRG_LP32KPLL_DEBUG_STATE_LP32KPLL_EN_STATE_SHIFT                  0
#define LMS_CRG_LP32KPLL_DEBUG_STATE_LP32KPLL_EN_STATE_MASK                   0x00000001
#define LMS_CRG_LP32KPLL_DEBUG_STATE_LP32KPLL_FCALOUT_SHIFT                   1
#define LMS_CRG_LP32KPLL_DEBUG_STATE_LP32KPLL_FCALOUT_MASK                    0x000001fe
#define LMS_CRG_LP32KPLL_DEBUG_STATE_ST_CLK_32KPLL_SHIFT                      9
#define LMS_CRG_LP32KPLL_DEBUG_STATE_ST_CLK_32KPLL_MASK                       0x00000200
#define LMS_CRG_LPPLL_ERR_BOOT_CNT           0x0804
#define LMS_CRG_LPPLL_ERR_BOOT_CNT_LPPLL_ERR_BOOT_CNT_SHIFT                   0
#define LMS_CRG_LPPLL_ERR_BOOT_CNT_LPPLL_ERR_BOOT_CNT_MASK                    0x00ffffff
#define LMS_CRG_LPPLL_ERR_BOOT_CNT_LPPLL_PRESS_TEST_END_SHIFT                 24
#define LMS_CRG_LPPLL_ERR_BOOT_CNT_LPPLL_PRESS_TEST_END_MASK                  0x01000000
#define LMS_CRG_LPPLL_DEBUG_STATE            0x0808
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_EN_STATE_SHIFT                        0
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_EN_STATE_MASK                         0x00000001
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_OFFSETCALOUT_SHIFT                    1
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_OFFSETCALOUT_MASK                     0x00001ffe
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_OFFSETCALLOCK_SHIFT                   13
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_OFFSETCALLOCK_MASK                    0x00002000
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_FSM_CUR_STATE_SHIFT                   14
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_FSM_CUR_STATE_MASK                    0x0003c000
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_RETRY_TIMES_CNT_SHIFT                 18
#define LMS_CRG_LPPLL_DEBUG_STATE_LPPLL_RETRY_TIMES_CNT_MASK                  0x001c0000
#define LMS_CRG_LPPLL_DEBUG_STATE_ST_CLK_LPPLL_SHIFT                          21
#define LMS_CRG_LPPLL_DEBUG_STATE_ST_CLK_LPPLL_MASK                           0x00200000
#define LMS_CRG_PLL_LOCK_STATE               0x080c
#define LMS_CRG_PLL_LOCK_STATE_LP32KPLL_LOCK_SHIFT                            0
#define LMS_CRG_PLL_LOCK_STATE_LP32KPLL_LOCK_MASK                             0x00000001
#define LMS_CRG_PLL_LOCK_STATE_LPPLL_LOCK_SHIFT                               1
#define LMS_CRG_PLL_LOCK_STATE_LPPLL_LOCK_MASK                                0x00000002
#define LMS_CRG_PLL_LOCK_STATE_LPPLL_LOCK_STATE_SHIFT                         2
#define LMS_CRG_PLL_LOCK_STATE_LPPLL_LOCK_STATE_MASK                          0x00000004
#define LMS_CRG_INTR_CLEAR_LPPLL             0x0810
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_PLL_INI_ERR_LPPLL_SHIFT           0
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_PLL_INI_ERR_LPPLL_MASK            0x00000001
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_PLL_UNLOCK_LPPLL_SHIFT            1
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_PLL_UNLOCK_LPPLL_MASK             0x00000002
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_VOTE_EN_ERR_LPPLL_SHIFT           2
#define LMS_CRG_INTR_CLEAR_LPPLL_INTR_CLEAR_VOTE_EN_ERR_LPPLL_MASK            0x00000004
#define LMS_CRG_INTR_MASK_LPPLL              0x0814
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_PLL_INI_ERR_LPPLL_SHIFT             0
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_PLL_INI_ERR_LPPLL_MASK              0x00000001
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_PLL_UNLOCK_LPPLL_SHIFT              1
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_PLL_UNLOCK_LPPLL_MASK               0x00000002
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_VOTE_EN_ERR_LPPLL_SHIFT             2
#define LMS_CRG_INTR_MASK_LPPLL_INTR_MASK_VOTE_EN_ERR_LPPLL_MASK              0x00000004
#define LMS_CRG_INTR_STATUS_PLL              0x0818
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_LPPLL_SHIFT           0
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_LPPLL_MASK            0x00000001
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_LPPLL_SHIFT            1
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_LPPLL_MASK             0x00000002
#define LMS_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_LPPLL_SHIFT           2
#define LMS_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_LPPLL_MASK            0x00000004
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_LP32KPLL_SHIFT        3
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_LP32KPLL_MASK         0x00000008
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_LP32KPLL_SHIFT         4
#define LMS_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_LP32KPLL_MASK          0x00000010
#define LMS_CRG_INTR_STATUS_PLL_MSK          0x081c
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_LPPLL_SHIFT   0
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_LPPLL_MASK    0x00000001
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_LPPLL_SHIFT    1
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_LPPLL_MASK     0x00000002
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_LPPLL_SHIFT   2
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_LPPLL_MASK    0x00000004
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_LP32KPLL_SHIFT 3
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_LP32KPLL_MASK  0x00000008
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_LP32KPLL_SHIFT 4
#define LMS_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_LP32KPLL_MASK  0x00000010
#define LMS_CRG_INTR_CLEAR_LP32KPLL          0x0820
#define LMS_CRG_INTR_CLEAR_LP32KPLL_INTR_CLEAR_PLL_INI_ERR_LP32KPLL_SHIFT     0
#define LMS_CRG_INTR_CLEAR_LP32KPLL_INTR_CLEAR_PLL_INI_ERR_LP32KPLL_MASK      0x00000001
#define LMS_CRG_INTR_CLEAR_LP32KPLL_INTR_CLEAR_PLL_UNLOCK_LP32KPLL_SHIFT      1
#define LMS_CRG_INTR_CLEAR_LP32KPLL_INTR_CLEAR_PLL_UNLOCK_LP32KPLL_MASK       0x00000002
#define LMS_CRG_INTR_MASK_LP32KPLL           0x0824
#define LMS_CRG_INTR_MASK_LP32KPLL_INTR_MASK_PLL_INI_ERR_LP32KPLL_SHIFT       0
#define LMS_CRG_INTR_MASK_LP32KPLL_INTR_MASK_PLL_INI_ERR_LP32KPLL_MASK        0x00000001
#define LMS_CRG_INTR_MASK_LP32KPLL_INTR_MASK_PLL_UNLOCK_LP32KPLL_SHIFT        1
#define LMS_CRG_INTR_MASK_LP32KPLL_INTR_MASK_PLL_UNLOCK_LP32KPLL_MASK         0x00000002
#define LMS_CRG_PERISTAT2                    0x0f00
#define LMS_CRG_PERICTRL2                    0x0f04
#define LMS_CRG_CLKGT8_SET                   0x2000
#define LMS_CRG_CLKGT8_SET_GT_PCLK_LMS_CFG_SHIFT                              0
#define LMS_CRG_CLKGT8_SET_GT_CLK_LPIS_GPIODB_SHIFT                           5
#define LMS_CRG_CLKGT8_SET_GT_PCLK_LPIS_IOCP_SHIFT                            6
#define LMS_CRG_CLKGT8_SET_GT_PCLK_SPI15_DMA_SHIFT                            7
#define LMS_CRG_CLKGT8_SET_GT_CLK_SPI15_DMA_SHIFT                             8
#define LMS_CRG_CLKGT8_SET_GT_ACLK_SPI15_DMA_SHIFT                            9
#define LMS_CRG_CLKGT8_SET_GT_PCLK_SPI16_DMA_SHIFT                            10
#define LMS_CRG_CLKGT8_SET_GT_CLK_SPI16_DMA_SHIFT                             11
#define LMS_CRG_CLKGT8_SET_GT_ACLK_SPI16_DMA_SHIFT                            12
#define LMS_CRG_CLKGT8_SET_GT_CLK_SYS_PERI_SHIFT                              13
#define LMS_CRG_CLKGT8_SET_GT_CLK_I3C7_VOTE_SHIFT                             14
#define LMS_CRG_CLKGT8_SET_GT_PCLK_I3C7_VOTE_SHIFT                            17
#define LMS_CRG_CLKGT8_SET_GT_CLK_I3C8_VOTE_SHIFT                             20
#define LMS_CRG_CLKGT8_SET_GT_PCLK_I3C8_VOTE_SHIFT                            23
#define LMS_CRG_CLKGT8_CLR                   0x2004
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_LMS_CFG_SHIFT                              0
#define LMS_CRG_CLKGT8_CLR_GT_CLK_LPIS_GPIODB_SHIFT                           5
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_LPIS_IOCP_SHIFT                            6
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_SPI15_DMA_SHIFT                            7
#define LMS_CRG_CLKGT8_CLR_GT_CLK_SPI15_DMA_SHIFT                             8
#define LMS_CRG_CLKGT8_CLR_GT_ACLK_SPI15_DMA_SHIFT                            9
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_SPI16_DMA_SHIFT                            10
#define LMS_CRG_CLKGT8_CLR_GT_CLK_SPI16_DMA_SHIFT                             11
#define LMS_CRG_CLKGT8_CLR_GT_ACLK_SPI16_DMA_SHIFT                            12
#define LMS_CRG_CLKGT8_CLR_GT_CLK_SYS_PERI_SHIFT                              13
#define LMS_CRG_CLKGT8_CLR_GT_CLK_I3C7_VOTE_SHIFT                             14
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_I3C7_VOTE_SHIFT                            17
#define LMS_CRG_CLKGT8_CLR_GT_CLK_I3C8_VOTE_SHIFT                             20
#define LMS_CRG_CLKGT8_CLR_GT_PCLK_I3C8_VOTE_SHIFT                            23
#define LMS_CRG_CLKGT8_READ                  0x2008
#define LMS_CRG_CLKGT8_READ_GT_PCLK_LMS_CFG_SHIFT                             0
#define LMS_CRG_CLKGT8_READ_GT_PCLK_LMS_CFG_MASK                              0x00000001
#define LMS_CRG_CLKGT8_READ_GT_CLK_LPIS_GPIODB_SHIFT                          5
#define LMS_CRG_CLKGT8_READ_GT_CLK_LPIS_GPIODB_MASK                           0x00000020
#define LMS_CRG_CLKGT8_READ_GT_PCLK_LPIS_IOCP_SHIFT                           6
#define LMS_CRG_CLKGT8_READ_GT_PCLK_LPIS_IOCP_MASK                            0x00000040
#define LMS_CRG_CLKGT8_READ_GT_PCLK_SPI15_DMA_SHIFT                           7
#define LMS_CRG_CLKGT8_READ_GT_PCLK_SPI15_DMA_MASK                            0x00000080
#define LMS_CRG_CLKGT8_READ_GT_CLK_SPI15_DMA_SHIFT                            8
#define LMS_CRG_CLKGT8_READ_GT_CLK_SPI15_DMA_MASK                             0x00000100
#define LMS_CRG_CLKGT8_READ_GT_ACLK_SPI15_DMA_SHIFT                           9
#define LMS_CRG_CLKGT8_READ_GT_ACLK_SPI15_DMA_MASK                            0x00000200
#define LMS_CRG_CLKGT8_READ_GT_PCLK_SPI16_DMA_SHIFT                           10
#define LMS_CRG_CLKGT8_READ_GT_PCLK_SPI16_DMA_MASK                            0x00000400
#define LMS_CRG_CLKGT8_READ_GT_CLK_SPI16_DMA_SHIFT                            11
#define LMS_CRG_CLKGT8_READ_GT_CLK_SPI16_DMA_MASK                             0x00000800
#define LMS_CRG_CLKGT8_READ_GT_ACLK_SPI16_DMA_SHIFT                           12
#define LMS_CRG_CLKGT8_READ_GT_ACLK_SPI16_DMA_MASK                            0x00001000
#define LMS_CRG_CLKGT8_READ_GT_CLK_SYS_PERI_SHIFT                             13
#define LMS_CRG_CLKGT8_READ_GT_CLK_SYS_PERI_MASK                              0x00002000
#define LMS_CRG_CLKGT8_READ_GT_CLK_I3C7_VOTE_SHIFT                            14
#define LMS_CRG_CLKGT8_READ_GT_CLK_I3C7_VOTE_MASK                             0x0001c000
#define LMS_CRG_CLKGT8_READ_GT_PCLK_I3C7_VOTE_SHIFT                           17
#define LMS_CRG_CLKGT8_READ_GT_PCLK_I3C7_VOTE_MASK                            0x000e0000
#define LMS_CRG_CLKGT8_READ_GT_CLK_I3C8_VOTE_SHIFT                            20
#define LMS_CRG_CLKGT8_READ_GT_CLK_I3C8_VOTE_MASK                             0x00700000
#define LMS_CRG_CLKGT8_READ_GT_PCLK_I3C8_VOTE_SHIFT                           23
#define LMS_CRG_CLKGT8_READ_GT_PCLK_I3C8_VOTE_MASK                            0x03800000
#define LMS_CRG_CLKST8                       0x200c
#define LMS_CRG_CLKST8_ST_PCLK_LMS_CFG_SHIFT                                  0
#define LMS_CRG_CLKST8_ST_PCLK_LMS_CFG_MASK                                   0x00000001
#define LMS_CRG_CLKST8_ST_CLK_LPIS_GPIODB_SHIFT                               5
#define LMS_CRG_CLKST8_ST_CLK_LPIS_GPIODB_MASK                                0x00000020
#define LMS_CRG_CLKST8_ST_PCLK_LPIS_IOCP_SHIFT                                6
#define LMS_CRG_CLKST8_ST_PCLK_LPIS_IOCP_MASK                                 0x00000040
#define LMS_CRG_CLKST8_ST_PCLK_SPI15_DMA_SHIFT                                7
#define LMS_CRG_CLKST8_ST_PCLK_SPI15_DMA_MASK                                 0x00000080
#define LMS_CRG_CLKST8_ST_CLK_SPI15_DMA_SHIFT                                 8
#define LMS_CRG_CLKST8_ST_CLK_SPI15_DMA_MASK                                  0x00000100
#define LMS_CRG_CLKST8_ST_ACLK_SPI15_DMA_SHIFT                                9
#define LMS_CRG_CLKST8_ST_ACLK_SPI15_DMA_MASK                                 0x00000200
#define LMS_CRG_CLKST8_ST_PCLK_SPI16_DMA_SHIFT                                10
#define LMS_CRG_CLKST8_ST_PCLK_SPI16_DMA_MASK                                 0x00000400
#define LMS_CRG_CLKST8_ST_CLK_SPI16_DMA_SHIFT                                 11
#define LMS_CRG_CLKST8_ST_CLK_SPI16_DMA_MASK                                  0x00000800
#define LMS_CRG_CLKST8_ST_ACLK_SPI16_DMA_SHIFT                                12
#define LMS_CRG_CLKST8_ST_ACLK_SPI16_DMA_MASK                                 0x00001000
#define LMS_CRG_CLKST8_ST_CLK_SYS_PERI_SHIFT                                  13
#define LMS_CRG_CLKST8_ST_CLK_SYS_PERI_MASK                                   0x00002000
#define LMS_CRG_CLKST8_ST_CLK_I3C7_SHIFT                                      14
#define LMS_CRG_CLKST8_ST_CLK_I3C7_MASK                                       0x00004000
#define LMS_CRG_CLKST8_ST_PCLK_I3C7_SHIFT                                     17
#define LMS_CRG_CLKST8_ST_PCLK_I3C7_MASK                                      0x00020000
#define LMS_CRG_CLKST8_ST_CLK_I3C8_SHIFT                                      20
#define LMS_CRG_CLKST8_ST_CLK_I3C8_MASK                                       0x00100000
#define LMS_CRG_CLKST8_ST_PCLK_I3C8_SHIFT                                     23
#define LMS_CRG_CLKST8_ST_PCLK_I3C8_MASK                                      0x00800000
#define LMS_CRG_RST8_SET                     0x2010
#define LMS_CRG_RST8_SET_IP_PRST_LMS_CFG_N_SHIFT                              0
#define LMS_CRG_RST8_SET_IP_PRST_I3C7_N_SHIFT                                 1
#define LMS_CRG_RST8_SET_IP_PRST_I3C8_N_SHIFT                                 2
#define LMS_CRG_RST8_SET_IP_PRST_LMS_N_SHIFT                                  3
#define LMS_CRG_RST8_SET_IP_RST_LPIS_GPIODB_N_SHIFT                           4
#define LMS_CRG_RST8_SET_IP_PRST_LPIS_IOCP_N_SHIFT                            5
#define LMS_CRG_RST8_SET_IP_PRST_SPI15_DMA_N_SHIFT                            6
#define LMS_CRG_RST8_SET_IP_PRST_SPI16_DMA_N_SHIFT                            7
#define LMS_CRG_RST8_CLR                     0x2014
#define LMS_CRG_RST8_CLR_IP_PRST_LMS_CFG_N_SHIFT                              0
#define LMS_CRG_RST8_CLR_IP_PRST_I3C7_N_SHIFT                                 1
#define LMS_CRG_RST8_CLR_IP_PRST_I3C8_N_SHIFT                                 2
#define LMS_CRG_RST8_CLR_IP_PRST_LMS_N_SHIFT                                  3
#define LMS_CRG_RST8_CLR_IP_RST_LPIS_GPIODB_N_SHIFT                           4
#define LMS_CRG_RST8_CLR_IP_PRST_LPIS_IOCP_N_SHIFT                            5
#define LMS_CRG_RST8_CLR_IP_PRST_SPI15_DMA_N_SHIFT                            6
#define LMS_CRG_RST8_CLR_IP_PRST_SPI16_DMA_N_SHIFT                            7
#define LMS_CRG_RST8_READ                    0x2018
#define LMS_CRG_RST8_READ_IP_PRST_LMS_CFG_N_SHIFT                             0
#define LMS_CRG_RST8_READ_IP_PRST_LMS_CFG_N_MASK                              0x00000001
#define LMS_CRG_RST8_READ_IP_PRST_I3C7_N_SHIFT                                1
#define LMS_CRG_RST8_READ_IP_PRST_I3C7_N_MASK                                 0x00000002
#define LMS_CRG_RST8_READ_IP_PRST_I3C8_N_SHIFT                                2
#define LMS_CRG_RST8_READ_IP_PRST_I3C8_N_MASK                                 0x00000004
#define LMS_CRG_RST8_READ_IP_PRST_LMS_N_SHIFT                                 3
#define LMS_CRG_RST8_READ_IP_PRST_LMS_N_MASK                                  0x00000008
#define LMS_CRG_RST8_READ_IP_RST_LPIS_GPIODB_N_SHIFT                          4
#define LMS_CRG_RST8_READ_IP_RST_LPIS_GPIODB_N_MASK                           0x00000010
#define LMS_CRG_RST8_READ_IP_PRST_LPIS_IOCP_N_SHIFT                           5
#define LMS_CRG_RST8_READ_IP_PRST_LPIS_IOCP_N_MASK                            0x00000020
#define LMS_CRG_RST8_READ_IP_PRST_SPI15_DMA_N_SHIFT                           6
#define LMS_CRG_RST8_READ_IP_PRST_SPI15_DMA_N_MASK                            0x00000040
#define LMS_CRG_RST8_READ_IP_PRST_SPI16_DMA_N_SHIFT                           7
#define LMS_CRG_RST8_READ_IP_PRST_SPI16_DMA_N_MASK                            0x00000080
#define LMS_CRG_CLKSEL10                     0x2050
#define LMS_CRG_CLKSEL10_SEL_CLK_LMS_TIMER_SHIFT                              0
#define LMS_CRG_CLKSEL10_SEL_CLK_LMS_TIMER_MASK                               0x00000001
#define LMS_CRG_CLKSEL10_SEL_CLK_LMS_IP_SW_SHIFT                              1
#define LMS_CRG_CLKSEL10_SEL_CLK_LMS_IP_SW_MASK                               0x00000002
#define LMS_CRG_CLKSEL10_SEL_PCLK_LMS_ALL_DCDR_SW_SHIFT                       2
#define LMS_CRG_CLKSEL10_SEL_PCLK_LMS_ALL_DCDR_SW_MASK                        0x0000000c
#define LMS_CRG_CLKSEL10_SEL_CLK_SYS_PERI_SHIFT                               5
#define LMS_CRG_CLKSEL10_SEL_CLK_SYS_PERI_MASK                                0x00000020
#define LMS_CRG_CLKSEL10_SEL_CLK_SYS_AOC_MUX_SHIFT                            6
#define LMS_CRG_CLKSEL10_SEL_CLK_SYS_AOC_MUX_MASK                             0x00000040
#define LMS_CRG_CLKDIV20                     0x2100
#define LMS_CRG_CLKDIV20_SC_GT_PCLK_LMS_ALL_DCDR_SW_SHIFT                     0
#define LMS_CRG_CLKDIV20_SC_GT_PCLK_LMS_ALL_DCDR_SW_MASK                      0x00000001
#define LMS_CRG_CLKDIV20_DIV_PCLK_LMS_ALL_DCDR_SHIFT                          1
#define LMS_CRG_CLKDIV20_DIV_PCLK_LMS_ALL_DCDR_MASK                           0x0000007e
#define LMS_CRG_CLKDIV20_SC_GT_CLK_LMS_TIMER_H_SHIFT                          7
#define LMS_CRG_CLKDIV20_SC_GT_CLK_LMS_TIMER_H_MASK                           0x00000080
#define LMS_CRG_CLKDIV20_DIV_CLK_LMS_TIMER_H_SHIFT                            8
#define LMS_CRG_CLKDIV20_DIV_CLK_LMS_TIMER_H_MASK                             0x00003f00
#define LMS_CRG_CLKDIV21                     0x2104
#define LMS_CRG_CLKDIV21_SC_GT_CLK_I3C5_VOTE_SHIFT                            0
#define LMS_CRG_CLKDIV21_SC_GT_CLK_I3C5_VOTE_MASK                             0x00000007
#define LMS_CRG_CLKDIV21_DIV_CLK_I3C5_SHIFT                                   3
#define LMS_CRG_CLKDIV21_DIV_CLK_I3C5_MASK                                    0x000001f8
#define LMS_CRG_CLKDIV22                     0x2108
#define LMS_CRG_CLKDIV22_SC_GT_CLK_SPI15_DMA_SHIFT                            0
#define LMS_CRG_CLKDIV22_SC_GT_CLK_SPI15_DMA_MASK                             0x00000001
#define LMS_CRG_CLKDIV22_DIV_CLK_SPI15_DMA_SHIFT                              1
#define LMS_CRG_CLKDIV22_DIV_CLK_SPI15_DMA_MASK                               0x0000007e
#define LMS_CRG_CLKDIV22_SC_GT_CLK_SPI16_DMA_SHIFT                            7
#define LMS_CRG_CLKDIV22_SC_GT_CLK_SPI16_DMA_MASK                             0x00000080
#define LMS_CRG_CLKDIV22_DIV_CLK_SPI16_DMA_SHIFT                              8
#define LMS_CRG_CLKDIV22_DIV_CLK_SPI16_DMA_MASK                               0x00003f00
#define LMS_CRG_CLKDIV23                     0x210c
#define LMS_CRG_CLKDIV23_SC_GT_CLK_LPIS_GPIODB_SHIFT                          0
#define LMS_CRG_CLKDIV23_SC_GT_CLK_LPIS_GPIODB_MASK                           0x00000001
#define LMS_CRG_CLKDIV23_DIV_CLK_LPIS_GPIODB_SHIFT                            1
#define LMS_CRG_CLKDIV23_DIV_CLK_LPIS_GPIODB_MASK                             0x0000007e
#define LMS_CRG_CLKDIV23_SC_GT_CLK_GPLL_LMS_SHIFT                             7
#define LMS_CRG_CLKDIV23_SC_GT_CLK_GPLL_LMS_MASK                              0x00000080
#define LMS_CRG_CLKDIV23_DIV_CLK_GPLL_LMS_SHIFT                               8
#define LMS_CRG_CLKDIV23_DIV_CLK_GPLL_LMS_MASK                                0x00000300
#define LMS_CRG_CLKDIV25                     0x2110
#define LMS_CRG_CLKDIV25_SC_GT_CLK_SYS_AOC_SHIFT                              0
#define LMS_CRG_CLKDIV25_SC_GT_CLK_SYS_AOC_MASK                               0x00000001
#define LMS_CRG_CLKDIV25_DIV_CLK_SYS_AOC_SHIFT                                1
#define LMS_CRG_CLKDIV25_DIV_CLK_SYS_AOC_MASK                                 0x0000007e
#define LMS_CRG_CLKDIV24                     0x2150
#define LMS_CRG_CLKDIV24_DIV_CLK_RTC_NUM_SHIFT                                0
#define LMS_CRG_CLKDIV24_DIV_CLK_RTC_NUM_MASK                                 0x0000ffff
#define LMS_CRG_CLKDIV24_DIV_CLK_RTC_DEN_SHIFT                                16
#define LMS_CRG_CLKDIV24_DIV_CLK_RTC_DEN_MASK                                 0xffff0000
#define LMS_CRG_CLKGT10_SET                  0x3000
#define LMS_CRG_CLKGT10_SET_GT_CLK_LMS_SPMI_SHIFT                             0
#define LMS_CRG_CLKGT10_SET_GT_CLK_PLL_LOGIC_SHIFT                            1
#define LMS_CRG_CLKGT10_SET_GT_CLK_LMS_WDT_SHIFT                              2
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_WDT_SHIFT                             3
#define LMS_CRG_CLKGT10_SET_GT_CLK_LPPLL_LOGIC_SHIFT                          4
#define LMS_CRG_CLKGT10_SET_GT_CLK_LP32KPLL_LOGIC_SHIFT                       5
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_SYSCNT_SHIFT                          6
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_RTC0_SHIFT                            8
#define LMS_CRG_CLKGT10_SET_GT_CLK_LMS_TIMESTAMP_SHIFT                        9
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_TIMESTAMP_SHIFT                       10
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_TIMER1_SHIFT                          11
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_TIMER0_SHIFT                          12
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_WKUPMNG_SHIFT                         14
#define LMS_CRG_CLKGT10_SET_GT_PCLK_LMS_SPMI_SHIFT                            15
#define LMS_CRG_CLKGT10_SET_GT_PCLK_SPI10_SHIFT                               16
#define LMS_CRG_CLKGT10_SET_GT_CLK_SPI10_SHIFT                                17
#define LMS_CRG_CLKGT10_SET_GT_CLK_LMS_RTC0_SHIFT                             18
#define LMS_CRG_CLKGT10_SET_GT_PCLK_SPI11_SHIFT                               19
#define LMS_CRG_CLKGT10_SET_GT_CLK_SPI11_SHIFT                                20
#define LMS_CRG_CLKGT10_SET_GT_CLKIN_REF_LPIS_SHIFT                           21
#define LMS_CRG_CLKGT10_SET_GT_CLK_LPPLL_PERI_SHIFT                           22
#define LMS_CRG_CLKGT10_SET_GT_CLK_LPPLL_LPIS_SHIFT                           23
#define LMS_CRG_CLKGT10_SET_GT_CLK_LMS_SYSCNT_SHIFT                           26
#define LMS_CRG_CLKGT10_CLR                  0x3004
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LMS_SPMI_SHIFT                             0
#define LMS_CRG_CLKGT10_CLR_GT_CLK_PLL_LOGIC_SHIFT                            1
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LMS_WDT_SHIFT                              2
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_WDT_SHIFT                             3
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LPPLL_LOGIC_SHIFT                          4
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LP32KPLL_LOGIC_SHIFT                       5
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_SYSCNT_SHIFT                          6
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_RTC0_SHIFT                            8
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LMS_TIMESTAMP_SHIFT                        9
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_TIMESTAMP_SHIFT                       10
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_TIMER1_SHIFT                          11
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_TIMER0_SHIFT                          12
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_WKUPMNG_SHIFT                         14
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_LMS_SPMI_SHIFT                            15
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_SPI10_SHIFT                               16
#define LMS_CRG_CLKGT10_CLR_GT_CLK_SPI10_SHIFT                                17
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LMS_RTC0_SHIFT                             18
#define LMS_CRG_CLKGT10_CLR_GT_PCLK_SPI11_SHIFT                               19
#define LMS_CRG_CLKGT10_CLR_GT_CLK_SPI11_SHIFT                                20
#define LMS_CRG_CLKGT10_CLR_GT_CLKIN_REF_LPIS_SHIFT                           21
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LPPLL_PERI_SHIFT                           22
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LPPLL_LPIS_SHIFT                           23
#define LMS_CRG_CLKGT10_CLR_GT_CLK_LMS_SYSCNT_SHIFT                           26
#define LMS_CRG_CLKGT10_READ                 0x3008
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_SPMI_SHIFT                            0
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_SPMI_MASK                             0x00000001
#define LMS_CRG_CLKGT10_READ_GT_CLK_PLL_LOGIC_SHIFT                           1
#define LMS_CRG_CLKGT10_READ_GT_CLK_PLL_LOGIC_MASK                            0x00000002
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_WDT_SHIFT                             2
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_WDT_MASK                              0x00000004
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_WDT_SHIFT                            3
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_WDT_MASK                             0x00000008
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_LOGIC_SHIFT                         4
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_LOGIC_MASK                          0x00000010
#define LMS_CRG_CLKGT10_READ_GT_CLK_LP32KPLL_LOGIC_SHIFT                      5
#define LMS_CRG_CLKGT10_READ_GT_CLK_LP32KPLL_LOGIC_MASK                       0x00000020
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_SYSCNT_SHIFT                         6
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_SYSCNT_MASK                          0x00000040
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_RTC0_SHIFT                           8
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_RTC0_MASK                            0x00000100
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_TIMESTAMP_SHIFT                       9
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_TIMESTAMP_MASK                        0x00000200
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMESTAMP_SHIFT                      10
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMESTAMP_MASK                       0x00000400
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMER1_SHIFT                         11
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMER1_MASK                          0x00000800
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMER0_SHIFT                         12
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_TIMER0_MASK                          0x00001000
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_WKUPMNG_SHIFT                        14
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_WKUPMNG_MASK                         0x00004000
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_SPMI_SHIFT                           15
#define LMS_CRG_CLKGT10_READ_GT_PCLK_LMS_SPMI_MASK                            0x00008000
#define LMS_CRG_CLKGT10_READ_GT_PCLK_SPI10_SHIFT                              16
#define LMS_CRG_CLKGT10_READ_GT_PCLK_SPI10_MASK                               0x00010000
#define LMS_CRG_CLKGT10_READ_GT_CLK_SPI10_SHIFT                               17
#define LMS_CRG_CLKGT10_READ_GT_CLK_SPI10_MASK                                0x00020000
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_RTC0_SHIFT                            18
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_RTC0_MASK                             0x00040000
#define LMS_CRG_CLKGT10_READ_GT_PCLK_SPI11_SHIFT                              19
#define LMS_CRG_CLKGT10_READ_GT_PCLK_SPI11_MASK                               0x00080000
#define LMS_CRG_CLKGT10_READ_GT_CLK_SPI11_SHIFT                               20
#define LMS_CRG_CLKGT10_READ_GT_CLK_SPI11_MASK                                0x00100000
#define LMS_CRG_CLKGT10_READ_GT_CLKIN_REF_LPIS_SHIFT                          21
#define LMS_CRG_CLKGT10_READ_GT_CLKIN_REF_LPIS_MASK                           0x00200000
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_PERI_SHIFT                          22
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_PERI_MASK                           0x00400000
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_LPIS_SHIFT                          23
#define LMS_CRG_CLKGT10_READ_GT_CLK_LPPLL_LPIS_MASK                           0x00800000
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_SYSCNT_SHIFT                          26
#define LMS_CRG_CLKGT10_READ_GT_CLK_LMS_SYSCNT_MASK                           0x04000000
#define LMS_CRG_CLKST10                      0x300c
#define LMS_CRG_CLKST10_ST_CLK_LMS_SPMI_SHIFT                                 0
#define LMS_CRG_CLKST10_ST_CLK_LMS_SPMI_MASK                                  0x00000001
#define LMS_CRG_CLKST10_ST_CLK_PLL_LOGIC_SHIFT                                1
#define LMS_CRG_CLKST10_ST_CLK_PLL_LOGIC_MASK                                 0x00000002
#define LMS_CRG_CLKST10_ST_CLK_LMS_WDT_SHIFT                                  2
#define LMS_CRG_CLKST10_ST_CLK_LMS_WDT_MASK                                   0x00000004
#define LMS_CRG_CLKST10_ST_PCLK_LMS_WDT_SHIFT                                 3
#define LMS_CRG_CLKST10_ST_PCLK_LMS_WDT_MASK                                  0x00000008
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_LOGIC_SHIFT                              4
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_LOGIC_MASK                               0x00000010
#define LMS_CRG_CLKST10_ST_CLK_LP32KPLL_LOGIC_SHIFT                           5
#define LMS_CRG_CLKST10_ST_CLK_LP32KPLL_LOGIC_MASK                            0x00000020
#define LMS_CRG_CLKST10_ST_PCLK_LMS_SYSCNT_SHIFT                              6
#define LMS_CRG_CLKST10_ST_PCLK_LMS_SYSCNT_MASK                               0x00000040
#define LMS_CRG_CLKST10_ST_PCLK_LMS_RTC0_SHIFT                                8
#define LMS_CRG_CLKST10_ST_PCLK_LMS_RTC0_MASK                                 0x00000100
#define LMS_CRG_CLKST10_ST_CLK_LMS_TIMESTAMP_SHIFT                            9
#define LMS_CRG_CLKST10_ST_CLK_LMS_TIMESTAMP_MASK                             0x00000200
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMESTAMP_SHIFT                           10
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMESTAMP_MASK                            0x00000400
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMER1_SHIFT                              11
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMER1_MASK                               0x00000800
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMER0_SHIFT                              12
#define LMS_CRG_CLKST10_ST_PCLK_LMS_TIMER0_MASK                               0x00001000
#define LMS_CRG_CLKST10_ST_PCLK_LMS_WKUPMNG_SHIFT                             14
#define LMS_CRG_CLKST10_ST_PCLK_LMS_WKUPMNG_MASK                              0x00004000
#define LMS_CRG_CLKST10_ST_PCLK_LMS_SPMI_SHIFT                                15
#define LMS_CRG_CLKST10_ST_PCLK_LMS_SPMI_MASK                                 0x00008000
#define LMS_CRG_CLKST10_ST_PCLK_SPI10_SHIFT                                   16
#define LMS_CRG_CLKST10_ST_PCLK_SPI10_MASK                                    0x00010000
#define LMS_CRG_CLKST10_ST_CLK_SPI10_SHIFT                                    17
#define LMS_CRG_CLKST10_ST_CLK_SPI10_MASK                                     0x00020000
#define LMS_CRG_CLKST10_ST_CLK_LMS_RTC0_SHIFT                                 18
#define LMS_CRG_CLKST10_ST_CLK_LMS_RTC0_MASK                                  0x00040000
#define LMS_CRG_CLKST10_ST_PCLK_SPI11_SHIFT                                   19
#define LMS_CRG_CLKST10_ST_PCLK_SPI11_MASK                                    0x00080000
#define LMS_CRG_CLKST10_ST_CLK_SPI11_SHIFT                                    20
#define LMS_CRG_CLKST10_ST_CLK_SPI11_MASK                                     0x00100000
#define LMS_CRG_CLKST10_ST_CLKIN_REF_LPIS_SHIFT                               21
#define LMS_CRG_CLKST10_ST_CLKIN_REF_LPIS_MASK                                0x00200000
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_PERI_SHIFT                               22
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_PERI_MASK                                0x00400000
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_LPIS_SHIFT                               23
#define LMS_CRG_CLKST10_ST_CLK_LPPLL_LPIS_MASK                                0x00800000
#define LMS_CRG_CLKST10_ST_CLK_LMS_SYSCNT_SHIFT                               26
#define LMS_CRG_CLKST10_ST_CLK_LMS_SYSCNT_MASK                                0x04000000
#define LMS_CRG_CLKGT11_SET                  0x3010
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER01_SHIFT                          1
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER10_SHIFT                          2
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER11_SHIFT                          3
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER20_SHIFT                          4
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER21_SHIFT                          5
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER30_SHIFT                          6
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER31_SHIFT                          7
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER40_SHIFT                          8
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER41_SHIFT                          9
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER50_SHIFT                          10
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER51_SHIFT                          11
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER61_SHIFT                          12
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER70_SHIFT                          13
#define LMS_CRG_CLKGT11_SET_GT_CLK_LMS_TIMER71_SHIFT                          14
#define LMS_CRG_CLKGT11_CLR                  0x3014
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER01_SHIFT                          1
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER10_SHIFT                          2
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER11_SHIFT                          3
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER20_SHIFT                          4
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER21_SHIFT                          5
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER30_SHIFT                          6
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER31_SHIFT                          7
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER40_SHIFT                          8
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER41_SHIFT                          9
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER50_SHIFT                          10
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER51_SHIFT                          11
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER61_SHIFT                          12
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER70_SHIFT                          13
#define LMS_CRG_CLKGT11_CLR_GT_CLK_LMS_TIMER71_SHIFT                          14
#define LMS_CRG_CLKGT11_READ                 0x3018
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER01_SHIFT                         1
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER01_MASK                          0x00000002
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER10_SHIFT                         2
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER10_MASK                          0x00000004
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER11_SHIFT                         3
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER11_MASK                          0x00000008
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER20_SHIFT                         4
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER20_MASK                          0x00000010
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER21_SHIFT                         5
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER21_MASK                          0x00000020
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER30_SHIFT                         6
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER30_MASK                          0x00000040
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER31_SHIFT                         7
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER31_MASK                          0x00000080
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER40_SHIFT                         8
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER40_MASK                          0x00000100
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER41_SHIFT                         9
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER41_MASK                          0x00000200
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER50_SHIFT                         10
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER50_MASK                          0x00000400
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER51_SHIFT                         11
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER51_MASK                          0x00000800
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER61_SHIFT                         12
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER61_MASK                          0x00001000
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER70_SHIFT                         13
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER70_MASK                          0x00002000
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER71_SHIFT                         14
#define LMS_CRG_CLKGT11_READ_GT_CLK_LMS_TIMER71_MASK                          0x00004000
#define LMS_CRG_CLKST11                      0x301c
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER01_SHIFT                              1
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER01_MASK                               0x00000002
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER10_SHIFT                              2
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER10_MASK                               0x00000004
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER11_SHIFT                              3
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER11_MASK                               0x00000008
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER20_SHIFT                              4
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER20_MASK                               0x00000010
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER21_SHIFT                              5
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER21_MASK                               0x00000020
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER30_SHIFT                              6
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER30_MASK                               0x00000040
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER31_SHIFT                              7
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER31_MASK                               0x00000080
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER40_SHIFT                              8
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER40_MASK                               0x00000100
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER41_SHIFT                              9
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER41_MASK                               0x00000200
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER50_SHIFT                              10
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER50_MASK                               0x00000400
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER51_SHIFT                              11
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER51_MASK                               0x00000800
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER61_SHIFT                              12
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER61_MASK                               0x00001000
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER70_SHIFT                              13
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER70_MASK                               0x00002000
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER71_SHIFT                              14
#define LMS_CRG_CLKST11_ST_CLK_LMS_TIMER71_MASK                               0x00004000
#define LMS_CRG_CLKST11_ST_CLK_SYS_LMS_SHIFT                                  15
#define LMS_CRG_CLKST11_ST_CLK_SYS_LMS_MASK                                   0x00008000
#define LMS_CRG_CLKST11_ST_PCLK_LMS_LPIS_SHIFT                                16
#define LMS_CRG_CLKST11_ST_PCLK_LMS_LPIS_MASK                                 0x00010000
#define LMS_CRG_RST11_SET                    0x3020
#define LMS_CRG_RST11_SET_IP_RST_LMS_SPMI_N_SHIFT                             0
#define LMS_CRG_RST11_SET_IP_PRST_SPI10_N_SHIFT                               1
#define LMS_CRG_RST11_SET_IP_PRST_SPI11_N_SHIFT                               2
#define LMS_CRG_RST11_SET_IP_PRST_LMS_SYSCNT_N_SHIFT                          3
#define LMS_CRG_RST11_SET_IP_PRST_LMS_TIMESTAMP_N_SHIFT                       4
#define LMS_CRG_RST11_SET_IP_PRST_LMS_RTC0_N_SHIFT                            5
#define LMS_CRG_RST11_SET_IP_PRST_LMS_TIMER1_N_SHIFT                          6
#define LMS_CRG_RST11_SET_IP_PRST_LMS_TIMER0_N_SHIFT                          7
#define LMS_CRG_RST11_SET_IP_PRST_LMS_WKUPMNG_N_SHIFT                         8
#define LMS_CRG_RST11_SET_IP_PRST_LMS_SPMI_N_SHIFT                            9
#define LMS_CRG_RST11_SET_IP_RST_LMS_RTC0_N_SHIFT                             10
#define LMS_CRG_RST11_SET_IP_RST_LP32KPLL_LOGIC_N_SHIFT                       13
#define LMS_CRG_RST11_SET_IP_RST_LPPLL_LOGIC_N_SHIFT                          14
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER01_N_SHIFT                          15
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER10_N_SHIFT                          16
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER11_N_SHIFT                          17
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER20_N_SHIFT                          18
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER21_N_SHIFT                          19
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER30_N_SHIFT                          20
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER31_N_SHIFT                          21
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER40_N_SHIFT                          22
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER41_N_SHIFT                          23
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER50_N_SHIFT                          24
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER51_N_SHIFT                          25
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER61_N_SHIFT                          26
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER70_N_SHIFT                          27
#define LMS_CRG_RST11_SET_IP_RST_LMS_TIMER71_N_SHIFT                          28
#define LMS_CRG_RST11_SET_IP_PRST_LMS_WDT_N_SHIFT                             29
#define LMS_CRG_RST11_SET_IP_RST_LMS_WDT_N_SHIFT                              30
#define LMS_CRG_RST11_CLR                    0x3024
#define LMS_CRG_RST11_CLR_IP_RST_LMS_SPMI_N_SHIFT                             0
#define LMS_CRG_RST11_CLR_IP_PRST_SPI10_N_SHIFT                               1
#define LMS_CRG_RST11_CLR_IP_PRST_SPI11_N_SHIFT                               2
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_SYSCNT_N_SHIFT                          3
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_TIMESTAMP_N_SHIFT                       4
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_RTC0_N_SHIFT                            5
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_TIMER1_N_SHIFT                          6
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_TIMER0_N_SHIFT                          7
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_WKUPMNG_N_SHIFT                         8
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_SPMI_N_SHIFT                            9
#define LMS_CRG_RST11_CLR_IP_RST_LMS_RTC0_N_SHIFT                             10
#define LMS_CRG_RST11_CLR_IP_RST_LP32KPLL_LOGIC_N_SHIFT                       13
#define LMS_CRG_RST11_CLR_IP_RST_LPPLL_LOGIC_N_SHIFT                          14
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER01_N_SHIFT                          15
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER10_N_SHIFT                          16
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER11_N_SHIFT                          17
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER20_N_SHIFT                          18
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER21_N_SHIFT                          19
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER30_N_SHIFT                          20
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER31_N_SHIFT                          21
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER40_N_SHIFT                          22
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER41_N_SHIFT                          23
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER50_N_SHIFT                          24
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER51_N_SHIFT                          25
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER61_N_SHIFT                          26
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER70_N_SHIFT                          27
#define LMS_CRG_RST11_CLR_IP_RST_LMS_TIMER71_N_SHIFT                          28
#define LMS_CRG_RST11_CLR_IP_PRST_LMS_WDT_N_SHIFT                             29
#define LMS_CRG_RST11_CLR_IP_RST_LMS_WDT_N_SHIFT                              30
#define LMS_CRG_RST11_READ                   0x3028
#define LMS_CRG_RST11_READ_IP_RST_LMS_SPMI_N_SHIFT                            0
#define LMS_CRG_RST11_READ_IP_RST_LMS_SPMI_N_MASK                             0x00000001
#define LMS_CRG_RST11_READ_IP_PRST_SPI10_N_SHIFT                              1
#define LMS_CRG_RST11_READ_IP_PRST_SPI10_N_MASK                               0x00000002
#define LMS_CRG_RST11_READ_IP_PRST_SPI11_N_SHIFT                              2
#define LMS_CRG_RST11_READ_IP_PRST_SPI11_N_MASK                               0x00000004
#define LMS_CRG_RST11_READ_IP_PRST_LMS_SYSCNT_N_SHIFT                         3
#define LMS_CRG_RST11_READ_IP_PRST_LMS_SYSCNT_N_MASK                          0x00000008
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMESTAMP_N_SHIFT                      4
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMESTAMP_N_MASK                       0x00000010
#define LMS_CRG_RST11_READ_IP_PRST_LMS_RTC0_N_SHIFT                           5
#define LMS_CRG_RST11_READ_IP_PRST_LMS_RTC0_N_MASK                            0x00000020
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMER1_N_SHIFT                         6
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMER1_N_MASK                          0x00000040
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMER0_N_SHIFT                         7
#define LMS_CRG_RST11_READ_IP_PRST_LMS_TIMER0_N_MASK                          0x00000080
#define LMS_CRG_RST11_READ_IP_PRST_LMS_WKUPMNG_N_SHIFT                        8
#define LMS_CRG_RST11_READ_IP_PRST_LMS_WKUPMNG_N_MASK                         0x00000100
#define LMS_CRG_RST11_READ_IP_PRST_LMS_SPMI_N_SHIFT                           9
#define LMS_CRG_RST11_READ_IP_PRST_LMS_SPMI_N_MASK                            0x00000200
#define LMS_CRG_RST11_READ_IP_RST_LMS_RTC0_N_SHIFT                            10
#define LMS_CRG_RST11_READ_IP_RST_LMS_RTC0_N_MASK                             0x00000400
#define LMS_CRG_RST11_READ_IP_RST_LP32KPLL_LOGIC_N_SHIFT                      13
#define LMS_CRG_RST11_READ_IP_RST_LP32KPLL_LOGIC_N_MASK                       0x00002000
#define LMS_CRG_RST11_READ_IP_RST_LPPLL_LOGIC_N_SHIFT                         14
#define LMS_CRG_RST11_READ_IP_RST_LPPLL_LOGIC_N_MASK                          0x00004000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER01_N_SHIFT                         15
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER01_N_MASK                          0x00008000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER10_N_SHIFT                         16
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER10_N_MASK                          0x00010000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER11_N_SHIFT                         17
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER11_N_MASK                          0x00020000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER20_N_SHIFT                         18
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER20_N_MASK                          0x00040000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER21_N_SHIFT                         19
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER21_N_MASK                          0x00080000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER30_N_SHIFT                         20
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER30_N_MASK                          0x00100000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER31_N_SHIFT                         21
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER31_N_MASK                          0x00200000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER40_N_SHIFT                         22
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER40_N_MASK                          0x00400000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER41_N_SHIFT                         23
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER41_N_MASK                          0x00800000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER50_N_SHIFT                         24
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER50_N_MASK                          0x01000000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER51_N_SHIFT                         25
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER51_N_MASK                          0x02000000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER61_N_SHIFT                         26
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER61_N_MASK                          0x04000000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER70_N_SHIFT                         27
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER70_N_MASK                          0x08000000
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER71_N_SHIFT                         28
#define LMS_CRG_RST11_READ_IP_RST_LMS_TIMER71_N_MASK                          0x10000000
#define LMS_CRG_RST11_READ_IP_PRST_LMS_WDT_N_SHIFT                            29
#define LMS_CRG_RST11_READ_IP_PRST_LMS_WDT_N_MASK                             0x20000000
#define LMS_CRG_RST11_READ_IP_RST_LMS_WDT_N_SHIFT                             30
#define LMS_CRG_RST11_READ_IP_RST_LMS_WDT_N_MASK                              0x40000000
#define LMS_CRG_CLKDIV40                     0x3050
#define LMS_CRG_CLKDIV40_SC_GT_CLK_LMS_SPMI_SHIFT                             0
#define LMS_CRG_CLKDIV40_SC_GT_CLK_LMS_SPMI_MASK                              0x00000001
#define LMS_CRG_CLKDIV40_DIV_CLK_LMS_SPMI_SHIFT                               1
#define LMS_CRG_CLKDIV40_DIV_CLK_LMS_SPMI_MASK                                0x0000007e
#define LMS_CRG_CLKDIV40_SC_GT_CLK_LMS_TIMESTAMP_SHIFT                        7
#define LMS_CRG_CLKDIV40_SC_GT_CLK_LMS_TIMESTAMP_MASK                         0x00000080
#define LMS_CRG_CLKDIV40_DIV_CLK_LMS_TIMESTAMP_SHIFT                          8
#define LMS_CRG_CLKDIV40_DIV_CLK_LMS_TIMESTAMP_MASK                           0x00003f00
#define LMS_CRG_CLKDIV41                     0x3054
#define LMS_CRG_CLKDIV41_SC_GT_CLK_PLL_LOGIC_DIV_SHIFT                        0
#define LMS_CRG_CLKDIV41_SC_GT_CLK_PLL_LOGIC_DIV_MASK                         0x00000001
#define LMS_CRG_CLKDIV41_DIV_CLK_PLL_LOGIC_DIV_SHIFT                          1
#define LMS_CRG_CLKDIV41_DIV_CLK_PLL_LOGIC_DIV_MASK                           0x0000007e
#define LMS_CRG_CLKDIV41_SC_GT_CLK_PLL_LOGIC_LP32KPLL_DIV_SHIFT               7
#define LMS_CRG_CLKDIV41_SC_GT_CLK_PLL_LOGIC_LP32KPLL_DIV_MASK                0x00000080
#define LMS_CRG_CLKDIV41_DIV_CLK_PLL_LOGIC_LP32KPLL_DIV_SHIFT                 8
#define LMS_CRG_CLKDIV41_DIV_CLK_PLL_LOGIC_LP32KPLL_DIV_MASK                  0x00003f00
#define LMS_CRG_CLKDIV42                     0x3058
#define LMS_CRG_CLKDIV42_SC_GT_CLK_SPI10_SHIFT                                0
#define LMS_CRG_CLKDIV42_SC_GT_CLK_SPI10_MASK                                 0x00000001
#define LMS_CRG_CLKDIV42_DIV_CLK_SPI10_SHIFT                                  1
#define LMS_CRG_CLKDIV42_DIV_CLK_SPI10_MASK                                   0x0000007e
#define LMS_CRG_CLKDIV42_SC_GT_CLK_SPI11_SHIFT                                7
#define LMS_CRG_CLKDIV42_SC_GT_CLK_SPI11_MASK                                 0x00000080
#define LMS_CRG_CLKDIV42_DIV_CLK_SPI11_SHIFT                                  8
#define LMS_CRG_CLKDIV42_DIV_CLK_SPI11_MASK                                   0x00003f00
#define LMS_CRG_CLKSEL20                     0x3100
#define LMS_CRG_CLKSEL20_SEL_CLKREF_LPPLL_SHIFT                               0
#define LMS_CRG_CLKSEL20_SEL_CLKREF_LPPLL_MASK                                0x00000001
#define LMS_CRG_CLKSEL20_SEL_PCLK_LMS_SW_SHIFT                                1
#define LMS_CRG_CLKSEL20_SEL_PCLK_LMS_SW_MASK                                 0x00000006
#define LMS_CRG_CLKSEL20_SEL_CLK_PLL_LOGIC_SHIFT                              3
#define LMS_CRG_CLKSEL20_SEL_CLK_PLL_LOGIC_MASK                               0x00000008
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER01_SHIFT                            5
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER01_MASK                             0x00000020
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER10_SHIFT                            6
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER10_MASK                             0x00000040
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER11_SHIFT                            7
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER11_MASK                             0x00000080
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER20_SHIFT                            8
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER20_MASK                             0x00000100
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER21_SHIFT                            9
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER21_MASK                             0x00000200
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER30_SHIFT                            10
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER30_MASK                             0x00000400
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER31_SHIFT                            11
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER31_MASK                             0x00000800
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER40_SHIFT                            12
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER40_MASK                             0x00001000
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER41_SHIFT                            13
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER41_MASK                             0x00002000
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER50_SHIFT                            14
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER50_MASK                             0x00004000
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER51_SHIFT                            15
#define LMS_CRG_CLKSEL20_SEL_CLK_LMS_TIMER51_MASK                             0x00008000
#define LMS_CRG_CLKSEL21                     0x3104
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER61_SHIFT                            0
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER61_MASK                             0x00000001
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER70_SHIFT                            1
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER70_MASK                             0x00000002
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER71_SHIFT                            2
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_TIMER71_MASK                             0x00000004
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_SPMI_SHIFT                               3
#define LMS_CRG_CLKSEL21_SEL_CLK_LMS_SPMI_MASK                                0x00000018
#define LMS_CRG_PERICTRL10                   0x3150
#define LMS_CRG_PERICTRL10_DDR_AUTO_REFRESH_BYPASS_CFG_SHIFT                  0
#define LMS_CRG_PERICTRL10_DDR_AUTO_REFRESH_BYPASS_CFG_MASK                   0x00000001
#define LMS_CRG_PERICTRL10_XRSE_POWER_UP_BYPASS_SHIFT                         1
#define LMS_CRG_PERICTRL10_XRSE_POWER_UP_BYPASS_MASK                          0x00000002
#define LMS_CRG_PERICTRL11                   0x3200
#define LMS_CRG_PERICTRL11_RST_REQ_SOFT_SHIFT                                 0
#define LMS_CRG_PERICTRL11_RST_REQ_SOFT_MASK                                  0x00000001
#define LMS_CRG_PERICTRL12                   0x3204
#define LMS_CRG_PERICTRL12_RST_REGION_CTRL_SHIFT                              0
#define LMS_CRG_PERICTRL12_RST_REGION_CTRL_MASK                               0x00000001
#define LMS_CRG_PERICTRL12_IO_RET_DDR_BYPASS_SHIFT                            7
#define LMS_CRG_PERICTRL12_IO_RET_DDR_BYPASS_MASK                             0x00000080
#define LMS_CRG_PERICTRL20                   0x3208
#define LMS_CRG_PERICTRL20_SC_IO_RET_DDR_SHIFT                                0
#define LMS_CRG_PERICTRL20_SC_IO_RET_DDR_MASK                                 0x00000001
#define LMS_CRG_PERICTRL20_DDR_AUTO_REFRESH_RECODER_CLR_SHIFT                 1
#define LMS_CRG_PERICTRL20_DDR_AUTO_REFRESH_RECODER_CLR_MASK                  0x00000002
#define LMS_CRG_PERICTRL13                   0x320c
#define LMS_CRG_PERICTRL13_SEL_SCTRL_PCLK_LMS_BYPASS_SHIFT                    0
#define LMS_CRG_PERICTRL13_SEL_SCTRL_PCLK_LMS_BYPASS_MASK                     0x00000001
#define LMS_CRG_PERICTRL13_SEL_SCTRL_PCLK_LMS_ALL_DCDR_BYPASS_SHIFT           1
#define LMS_CRG_PERICTRL13_SEL_SCTRL_PCLK_LMS_ALL_DCDR_BYPASS_MASK            0x00000002
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_LPPLL_PERI_BYPASS_SHIFT           2
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_LPPLL_PERI_BYPASS_MASK            0x00000004
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_SYS_PERI_BYPASS_SHIFT             3
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_SYS_PERI_BYPASS_MASK              0x00000008
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_LPPLL_LPIS_BYPASS_SHIFT           4
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_LPPLL_LPIS_BYPASS_MASK            0x00000010
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLKIN_REF_LPIS_BYPASS_SHIFT           5
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLKIN_REF_LPIS_BYPASS_MASK            0x00000020
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_PLL_LOGIC_BYPASS_SHIFT            6
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_CLK_PLL_LOGIC_BYPASS_MASK             0x00000040
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_PCLK_LMS_LPIS_BYPASS_SHIFT            7
#define LMS_CRG_PERICTRL13_AUTOGT_SCTRL_PCLK_LMS_LPIS_BYPASS_MASK             0x00000080
#define LMS_CRG_PERICTRL13_SEL_SCTRL_CLK_SYS_PERI_BYPASS_SHIFT                8
#define LMS_CRG_PERICTRL13_SEL_SCTRL_CLK_SYS_PERI_BYPASS_MASK                 0x00000100
#define LMS_CRG_PERICTRL14                   0x3210
#define LMS_CRG_PERICTRL14_SC_XRSE_MTCMOS_EN_SHIFT                            0
#define LMS_CRG_PERICTRL14_SC_XRSE_MTCMOS_EN_MASK                             0x00000001
#define LMS_CRG_PERICTRL14_SC_XRSE_ISO_EN_SHIFT                               1
#define LMS_CRG_PERICTRL14_SC_XRSE_ISO_EN_MASK                                0x00000002
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DS_SHIFT                               6
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DS_MASK                                0x00000040
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_SD_SHIFT                               7
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_SD_MASK                                0x00000080
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DR_SD_SHIFT                            8
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DR_SD_MASK                             0x00000100
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DR_DS_SHIFT                            9
#define LMS_CRG_PERICTRL14_SC_XRSE_MEM_DR_DS_MASK                             0x00000200
#define LMS_CRG_PERICTRL14_SC_XRSE_RET_MEM_SD_SHIFT                           10
#define LMS_CRG_PERICTRL14_SC_XRSE_RET_MEM_SD_MASK                            0x00000400
#define LMS_CRG_PERICTRL14_SC_XRSE_RET_MEM_DS_SHIFT                           11
#define LMS_CRG_PERICTRL14_SC_XRSE_RET_MEM_DS_MASK                            0x00000800
#define LMS_CRG_PERICTRL15                   0x3214
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPMI_BYPASS_SHIFT                  0
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPMI_BYPASS_MASK                   0x00000001
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_WKUP_MNG_BYPASS_SHIFT              1
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_WKUP_MNG_BYPASS_MASK               0x00000002
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER0_BYPASS_SHIFT                2
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER0_BYPASS_MASK                 0x00000004
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER1_BYPASS_SHIFT                3
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER1_BYPASS_MASK                 0x00000008
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER2_BYPASS_SHIFT                4
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIMER2_BYPASS_MASK                 0x00000010
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_WDT_BYPASS_SHIFT                   5
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_WDT_BYPASS_MASK                    0x00000020
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_RTC0_BYPASS_SHIFT                  6
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_RTC0_BYPASS_MASK                   0x00000040
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_RTC1_BYPASS_SHIFT                  7
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_RTC1_BYPASS_MASK                   0x00000080
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_VAD_BYPASS_SHIFT                   8
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_VAD_BYPASS_MASK                    0x00000100
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SYSCNT_BYPASS_SHIFT                9
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SYSCNT_BYPASS_MASK                 0x00000200
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_IOCP_BYPASS_SHIFT                  10
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_IOCP_BYPASS_MASK                   0x00000400
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIME_STAMP_BYPASS_SHIFT            11
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_TIME_STAMP_BYPASS_MASK             0x00000800
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C5_BYPASS_SHIFT                  12
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C5_BYPASS_MASK                   0x00001000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C6_BYPASS_SHIFT                  13
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C6_BYPASS_MASK                   0x00002000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C7_BYPASS_SHIFT                  14
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C7_BYPASS_MASK                   0x00004000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C8_BYPASS_SHIFT                  15
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I3C8_BYPASS_MASK                   0x00008000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI10_BYPASS_SHIFT                 16
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI10_BYPASS_MASK                  0x00010000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI11_BYPASS_SHIFT                 17
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI11_BYPASS_MASK                  0x00020000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI12_BYPASS_SHIFT                 18
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI12_BYPASS_MASK                  0x00040000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI13_BYPASS_SHIFT                 19
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI13_BYPASS_MASK                  0x00080000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI14_BYPASS_SHIFT                 20
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI14_BYPASS_MASK                  0x00100000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI15_DMA_BYPASS_SHIFT             21
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI15_DMA_BYPASS_MASK              0x00200000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI16_DMA_BYPASS_SHIFT             22
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_SPI16_DMA_BYPASS_MASK              0x00400000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S6_BYPASS_SHIFT                  23
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S6_BYPASS_MASK                   0x00800000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S7_BYPASS_SHIFT                  24
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S7_BYPASS_MASK                   0x01000000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S8_BYPASS_SHIFT                  25
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_I2S8_BYPASS_MASK                   0x02000000
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_CFG_BYPASS_SHIFT                   26
#define LMS_CRG_PERICTRL15_CLKRST_FLAG_LMS_CFG_BYPASS_MASK                    0x04000000
#define LMS_CRG_PERICTRL16                   0x3218
#define LMS_CRG_PERICTRL16_RST_REQ_WD_LPCTRL_MASK_SHIFT                       0
#define LMS_CRG_PERICTRL16_RST_REQ_WD_LPCTRL_MASK_MASK                        0x00000001
#define LMS_CRG_PERICTRL16_RST_REQ_WD_SENSORHUB_MASK_SHIFT                    1
#define LMS_CRG_PERICTRL16_RST_REQ_WD_SENSORHUB_MASK_MASK                     0x00000002
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XCTRL_CPU_MASK_SHIFT                    2
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XCTRL_CPU_MASK_MASK                     0x00000004
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XCTRL_DDR_MASK_SHIFT                    3
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XCTRL_DDR_MASK_MASK                     0x00000008
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XRSE_MASK_SHIFT                         4
#define LMS_CRG_PERICTRL16_RST_REQ_WD_XRSE_MASK_MASK                          0x00000010
#define LMS_CRG_PERICTRL16_RST_REQ_WD_LMS_MASK_SHIFT                          5
#define LMS_CRG_PERICTRL16_RST_REQ_WD_LMS_MASK_MASK                           0x00000020
#define LMS_CRG_PERICTRL16_RST_REQ_WD0_PERI_MASK_SHIFT                        6
#define LMS_CRG_PERICTRL16_RST_REQ_WD0_PERI_MASK_MASK                         0x00000040
#define LMS_CRG_PERICTRL16_RST_REQ_WD1_PERI_MASK_SHIFT                        7
#define LMS_CRG_PERICTRL16_RST_REQ_WD1_PERI_MASK_MASK                         0x00000080
#define LMS_CRG_PERICTRL16_RST_REQ_WD2_PERI_MASK_SHIFT                        8
#define LMS_CRG_PERICTRL16_RST_REQ_WD2_PERI_MASK_MASK                         0x00000100
#define LMS_CRG_PERICTRL16_RST_REQ_WD3_PERI_MASK_SHIFT                        9
#define LMS_CRG_PERICTRL16_RST_REQ_WD3_PERI_MASK_MASK                         0x00000200
#define LMS_CRG_PERICTRL16_RST_REQ_WD0_AUDIO_MASK_SHIFT                       10
#define LMS_CRG_PERICTRL16_RST_REQ_WD0_AUDIO_MASK_MASK                        0x00000400
#define LMS_CRG_PERICTRL16_RST_REQ_WD1_AUDIO_MASK_SHIFT                       11
#define LMS_CRG_PERICTRL16_RST_REQ_WD1_AUDIO_MASK_MASK                        0x00000800
#define LMS_CRG_PERICTRL16_RST_REQ_WD_ISP_MASK_SHIFT                          12
#define LMS_CRG_PERICTRL16_RST_REQ_WD_ISP_MASK_MASK                           0x00001000
#define LMS_CRG_PERICTRL16_RST_REQ_WD_NPU_M85_MASK_SHIFT                      13
#define LMS_CRG_PERICTRL16_RST_REQ_WD_NPU_M85_MASK_MASK                       0x00002000
#define LMS_CRG_PERICTRL16_RST_REQ_WD_NPU_DSP_MASK_SHIFT                      14
#define LMS_CRG_PERICTRL16_RST_REQ_WD_NPU_DSP_MASK_MASK                       0x00004000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUB_MASK_SHIFT                    15
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUB_MASK_MASK                     0x00008000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUM_MASK_SHIFT                    16
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUM_MASK_MASK                     0x00010000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUL_MASK_SHIFT                    17
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CPUL_MASK_MASK                     0x00020000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CME_MASK_SHIFT                     18
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_CME_MASK_MASK                      0x00040000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_NPU_MASK_SHIFT                     19
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_NPU_MASK_MASK                      0x00080000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_GPU_MASK_SHIFT                     20
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_GPU_MASK_MASK                      0x00100000
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_PERI_MASK_SHIFT                    21
#define LMS_CRG_PERICTRL16_RST_REQ_TSENSOR_PERI_MASK_MASK                     0x00200000
#define LMS_CRG_PERICTRL16_RST_REQ_STM_XRSE_AO_MASK_SHIFT                     22
#define LMS_CRG_PERICTRL16_RST_REQ_STM_XRSE_AO_MASK_MASK                      0x00400000
#define LMS_CRG_PERISTAT10                   0x321c
#define LMS_CRG_PERISTAT10_XRSE_MTCMOS_ACK_SHIFT                              0
#define LMS_CRG_PERISTAT10_XRSE_MTCMOS_ACK_MASK                               0x00000001
#define LMS_CRG_PERISTAT10_XRSE_MEM_DR_SD_ACK_SHIFT                           1
#define LMS_CRG_PERISTAT10_XRSE_MEM_DR_SD_ACK_MASK                            0x00000002
#define LMS_CRG_PERISTAT10_XRSE_MEM_DR_DS_ACK_SHIFT                           2
#define LMS_CRG_PERISTAT10_XRSE_MEM_DR_DS_ACK_MASK                            0x00000004
#define LMS_CRG_PERISTAT10_XRSE_MEM_SD_ACK_SHIFT                              3
#define LMS_CRG_PERISTAT10_XRSE_MEM_SD_ACK_MASK                               0x00000008
#define LMS_CRG_PERISTAT10_XRSE_MEM_DS_ACK_SHIFT                              4
#define LMS_CRG_PERISTAT10_XRSE_MEM_DS_ACK_MASK                               0x00000010
#define LMS_CRG_PERISTAT10_XRSE_RET_MEM_SD_ACK_SHIFT                          5
#define LMS_CRG_PERISTAT10_XRSE_RET_MEM_SD_ACK_MASK                           0x00000020
#define LMS_CRG_PERISTAT10_XRSE_RET_MEM_DS_ACK_SHIFT                          6
#define LMS_CRG_PERISTAT10_XRSE_RET_MEM_DS_ACK_MASK                           0x00000040
#define LMS_CRG_PERISTAT10_XRSE_MTCMOS_ACK_TIMEOUT_SHIFT                      7
#define LMS_CRG_PERISTAT10_XRSE_MTCMOS_ACK_TIMEOUT_MASK                       0x00000080
#define LMS_CRG_PERISTAT10_EFUSE_DONE_TIMEOUT_SHIFT                           8
#define LMS_CRG_PERISTAT10_EFUSE_DONE_TIMEOUT_MASK                            0x00000100
#define LMS_CRG_PERISTAT10_MEMREPAIR_DONE_TIMEOUT_SHIFT                       9
#define LMS_CRG_PERISTAT10_MEMREPAIR_DONE_TIMEOUT_MASK                        0x00000200
#define LMS_CRG_PERICTRL17                   0x3220
#define LMS_CRG_PERICTRL17_RST_REQ_RECODER_CLR_SHIFT                          0
#define LMS_CRG_PERICTRL17_RST_REQ_RECODER_CLR_MASK                           0x00000001
#define LMS_CRG_CLKDIV43                     0x3224
#define LMS_CRG_CLKDIV43_DIV_CLK_SYSCNT_NUM_SHIFT                             0
#define LMS_CRG_CLKDIV43_DIV_CLK_SYSCNT_NUM_MASK                              0x0000ffff
#define LMS_CRG_CLKDIV43_DIV_CLK_SYSCNT_DEN_SHIFT                             16
#define LMS_CRG_CLKDIV43_DIV_CLK_SYSCNT_DEN_MASK                              0xffff0000
#define LMS_CRG_PERISTAT11                   0x3228
#define LMS_CRG_PERISTAT12                   0x322c
#define LMS_CRG_PERISTAT12_DDR_AUTO_REFRESH_TIMEOUT_RECODER_SHIFT             8
#define LMS_CRG_PERISTAT12_DDR_AUTO_REFRESH_TIMEOUT_RECODER_MASK              0x00000100
#define LMS_CRG_LP32KPLL_PRESS_TEST          0x3500
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_PRESS_TEST_EN_SHIFT              0
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_PRESS_TEST_EN_MASK               0x00000001
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_PRESS_TEST_TIMES_SHIFT           1
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_PRESS_TEST_TIMES_MASK            0x01fffffe
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_CFG_RSV0_SHIFT                   25
#define LMS_CRG_LP32KPLL_PRESS_TEST_LP32KPLL_CFG_RSV0_MASK                    0xfe000000
#define LMS_CRG_LP32KPLL_ERR_BOOT_CNT        0x3504
#define LMS_CRG_LP32KPLL_ERR_BOOT_CNT_LP32KPLL_ERR_BOOT_CNT_SHIFT             0
#define LMS_CRG_LP32KPLL_ERR_BOOT_CNT_LP32KPLL_ERR_BOOT_CNT_MASK              0x00ffffff
#define LMS_CRG_LP32KPLL_ERR_BOOT_CNT_LP32KPLL_PRESS_TEST_END_SHIFT           24
#define LMS_CRG_LP32KPLL_ERR_BOOT_CNT_LP32KPLL_PRESS_TEST_END_MASK            0x01000000
#define LMS_CRG_LP32KPLL_LOCKTIMEOUT         0x3508
#define LMS_CRG_LP32KPLL_LOCKTIMEOUT_LP32KPLL_LOCK_TIMEOUT_SHIFT              0
#define LMS_CRG_LP32KPLL_LOCKTIMEOUT_LP32KPLL_LOCK_TIMEOUT_MASK               0x00001fff
#define LMS_CRG_LP32KPLL_LOCKTIMEOUT_LP32KPLL_CFG_RSV2_SHIFT                  13
#define LMS_CRG_LP32KPLL_LOCKTIMEOUT_LP32KPLL_CFG_RSV2_MASK                   0xffffe000
#define LMS_CRG_LP32KPLL_CTRL                0x350c
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_EN_SHIFT                               0
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_EN_MASK                                0x00000001
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_BYPASS_SHIFT                           1
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_BYPASS_MASK                            0x00000002
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_FBDIV_SHIFT                            2
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_FBDIV_MASK                             0x0000fffc
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_POSTDIV_SHIFT                          16
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_POSTDIV_MASK                           0x000f0000
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_CFG_VALID_SHIFT                        20
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_CFG_VALID_MASK                         0x00100000
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_GT_SHIFT                               21
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_GT_MASK                                0x00200000
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_CFG_RSV3_SHIFT                         22
#define LMS_CRG_LP32KPLL_CTRL_LP32KPLL_CFG_RSV3_MASK                          0xffc00000
#define LMS_CRG_LP32KPLL_DEBUG               0x3510
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_LOCKCOUNT_SHIFT                       0
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_LOCKCOUNT_MASK                        0x00000003
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_SPARE_SHIFT                           2
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_SPARE_MASK                            0x00000ffc
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALBYP_SHIFT                         12
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALBYP_MASK                          0x00001000
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALTEST_SHIFT                        13
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALTEST_MASK                         0x00002000
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALIN_SHIFT                          14
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_FCALIN_MASK                           0x003fc000
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_CFG_RSV4_SHIFT                        22
#define LMS_CRG_LP32KPLL_DEBUG_LP32KPLL_CFG_RSV4_MASK                         0xffc00000
#define LMS_CRG_LPPLL_VOTE_CFG               0x3550
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_FSM_BYPASS_SHIFT                         0
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_FSM_BYPASS_MASK                          0x00000001
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_LOCK_TIMEOUT_SHIFT                       1
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_LOCK_TIMEOUT_MASK                        0x000000fe
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_RETRY_TIME_CFG_SHIFT                     8
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_RETRY_TIME_CFG_MASK                      0x00000700
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_FSM_EN_SHIFT                             11
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_FSM_EN_MASK                              0x00000800
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_CFG_RSV0_SHIFT                           12
#define LMS_CRG_LPPLL_VOTE_CFG_LPPLL_CFG_RSV0_MASK                            0xfffff000
#define LMS_CRG_LPPLL_PRESS_TEST             0x3554
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_PRESS_TEST_EN_SHIFT                    0
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_PRESS_TEST_EN_MASK                     0x00000001
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_PRESS_TEST_TIMES_SHIFT                 1
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_PRESS_TEST_TIMES_MASK                  0x01fffffe
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_CFG_RSV1_SHIFT                         25
#define LMS_CRG_LPPLL_PRESS_TEST_LPPLL_CFG_RSV1_MASK                          0xfe000000
#define LMS_CRG_LPPLL_VOTE_MASK              0x3558
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_HW_VOTE_MASK_SHIFT                      0
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_HW_VOTE_MASK_MASK                       0x000000ff
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_SFT_VOTE_MASK_SHIFT                     8
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_SFT_VOTE_MASK_MASK                      0x0000ff00
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_CFG_RSV2_SHIFT                          16
#define LMS_CRG_LPPLL_VOTE_MASK_LPPLL_CFG_RSV2_MASK                           0xffff0000
#define LMS_CRG_LPPLL_VOTE_EN                0x355c
#define LMS_CRG_LPPLL_VOTE_EN_LPPLL_VOTE_EN_SHIFT                             0
#define LMS_CRG_LPPLL_VOTE_EN_LPPLL_VOTE_EN_MASK                              0x000000ff
#define LMS_CRG_LPPLL_VOTE_BYPASS            0x3560
#define LMS_CRG_LPPLL_VOTE_BYPASS_LPPLL_VOTE_BYPASS_SHIFT                     0
#define LMS_CRG_LPPLL_VOTE_BYPASS_LPPLL_VOTE_BYPASS_MASK                      0x000000ff
#define LMS_CRG_LPPLL_VOTE_GT                0x3564
#define LMS_CRG_LPPLL_VOTE_GT_LPPLL_VOTE_GT_SHIFT                             0
#define LMS_CRG_LPPLL_VOTE_GT_LPPLL_VOTE_GT_MASK                              0x000000ff
#define LMS_CRG_LPPLL_CTRL0                  0x3568
#define LMS_CRG_LPPLL_CTRL0_LPPLL_EN_SHIFT                                    0
#define LMS_CRG_LPPLL_CTRL0_LPPLL_EN_MASK                                     0x00000001
#define LMS_CRG_LPPLL_CTRL0_LPPLL_BYPASS_SHIFT                                1
#define LMS_CRG_LPPLL_CTRL0_LPPLL_BYPASS_MASK                                 0x00000002
#define LMS_CRG_LPPLL_CTRL0_LPPLL_REFDIV_SHIFT                                2
#define LMS_CRG_LPPLL_CTRL0_LPPLL_REFDIV_MASK                                 0x000000fc
#define LMS_CRG_LPPLL_CTRL0_LPPLL_FBDIV_SHIFT                                 8
#define LMS_CRG_LPPLL_CTRL0_LPPLL_FBDIV_MASK                                  0x0003ff00
#define LMS_CRG_LPPLL_CTRL0_LPPLL_POSTDIV_SHIFT                               18
#define LMS_CRG_LPPLL_CTRL0_LPPLL_POSTDIV_MASK                                0x001c0000
#define LMS_CRG_LPPLL_CTRL0_LPPLL_CFG_VALID_SHIFT                             21
#define LMS_CRG_LPPLL_CTRL0_LPPLL_CFG_VALID_MASK                              0x00200000
#define LMS_CRG_LPPLL_CTRL0_LPPLL_GT_SHIFT                                    22
#define LMS_CRG_LPPLL_CTRL0_LPPLL_GT_MASK                                     0x00400000
#define LMS_CRG_LPPLL_CTRL0_LPPLL_CFG_RSV3_SHIFT                              23
#define LMS_CRG_LPPLL_CTRL0_LPPLL_CFG_RSV3_MASK                               0xff800000
#define LMS_CRG_LPPLL_CTRL1                  0x356c
#define LMS_CRG_LPPLL_CTRL1_LPPLL_FRAC_SHIFT                                  0
#define LMS_CRG_LPPLL_CTRL1_LPPLL_FRAC_MASK                                   0x00ffffff
#define LMS_CRG_LPPLL_CTRL1_LPPLL_DSM_EN_SHIFT                                24
#define LMS_CRG_LPPLL_CTRL1_LPPLL_DSM_EN_MASK                                 0x01000000
#define LMS_CRG_LPPLL_CTRL1_LPPLL_DACEN_SHIFT                                 25
#define LMS_CRG_LPPLL_CTRL1_LPPLL_DACEN_MASK                                  0x02000000
#define LMS_CRG_LPPLL_CTRL1_LPPLL_CFG_RSV4_SHIFT                              26
#define LMS_CRG_LPPLL_CTRL1_LPPLL_CFG_RSV4_MASK                               0xfc000000
#define LMS_CRG_LPPLL_DEBUG                  0x3570
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALBYP_SHIFT                          0
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALBYP_MASK                           0x00000001
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALCNT_SHIFT                          1
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALCNT_MASK                           0x0000000e
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALEN_SHIFT                           4
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALEN_MASK                            0x00000010
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALIN_SHIFT                           5
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETCALIN_MASK                            0x0001ffe0
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETFASTCAL_SHIFT                         17
#define LMS_CRG_LPPLL_DEBUG_LPPLL_OFFSETFASTCAL_MASK                          0x00020000
#define LMS_CRG_LPPLL_DEBUG_LPPLL_CFG_RSV5_SHIFT                              18
#define LMS_CRG_LPPLL_DEBUG_LPPLL_CFG_RSV5_MASK                               0xfffc0000
#define LMS_CRG_PERISTAT30                   0x3800
#define LMS_CRG_PERICTRL30                   0x3804
#define LMS_CRG_VERSIONE                     0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cam5_vote :  3;
        unsigned int reserved_0       :  1;
        unsigned int gt_clk_i2s7      :  1;
        unsigned int gt_clk_i2s8      :  1;
        unsigned int gt_clk_cam6_vote :  3;
        unsigned int reserved_1       : 23;
    } reg;
} lms_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cam5_vote :  3;
        unsigned int reserved_0       :  1;
        unsigned int gt_clk_i2s7      :  1;
        unsigned int gt_clk_i2s8      :  1;
        unsigned int gt_clk_cam6_vote :  3;
        unsigned int reserved_1       : 23;
    } reg;
} lms_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cam5_vote :  3;
        unsigned int reserved_0       :  1;
        unsigned int gt_clk_i2s7      :  1;
        unsigned int gt_clk_i2s8      :  1;
        unsigned int gt_clk_cam6_vote :  3;
        unsigned int reserved_1       : 23;
    } reg;
} lms_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_cam5 :  1;
        unsigned int reserved_0  :  3;
        unsigned int st_clk_i2s7 :  1;
        unsigned int st_clk_i2s8 :  1;
        unsigned int st_clk_cam6 :  1;
        unsigned int reserved_1  : 25;
    } reg;
} lms_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_csi_rx_phy_cfg   :  1;
        unsigned int gt_clk_lms_rtc1         :  1;
        unsigned int gt_pclk_lms_rtc1        :  1;
        unsigned int gt_clk_vad              :  1;
        unsigned int gt_clk_vad_pdm          :  1;
        unsigned int gt_clk_vad_i2s          :  1;
        unsigned int gt_pclk_lms_timer2      :  1;
        unsigned int gt_clk_lms_timer00      :  1;
        unsigned int gt_clk_lms_timer60      :  1;
        unsigned int gt_clk_lms_timer80      :  1;
        unsigned int gt_clk_lms_timer81      :  1;
        unsigned int gt_clk_codec            :  1;
        unsigned int reserved_0              :  4;
        unsigned int gt_clk_vad_i2s_lms2ext  :  1;
        unsigned int gt_clk_lms_i2s6_lms2ext :  1;
        unsigned int gt_clk_lms_i2s6         :  1;
        unsigned int gt_clk_lms_i2s7_lms2ext :  1;
        unsigned int gt_clk_lms_i2s7         :  1;
        unsigned int gt_clk_lms_i2s8_lms2ext :  1;
        unsigned int gt_clk_lms_i2s8         :  1;
        unsigned int gt_pclk_lms_i2s6        :  1;
        unsigned int gt_pclk_lms_i2s7        :  1;
        unsigned int gt_pclk_lms_i2s8        :  1;
        unsigned int gt_pclk_spi12           :  1;
        unsigned int gt_clk_spi12            :  1;
        unsigned int gt_pclk_spi13           :  1;
        unsigned int gt_clk_spi13            :  1;
        unsigned int gt_pclk_spi14           :  1;
        unsigned int gt_clk_spi14            :  1;
    } reg;
} lms_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_csi_rx_phy_cfg   :  1;
        unsigned int gt_clk_lms_rtc1         :  1;
        unsigned int gt_pclk_lms_rtc1        :  1;
        unsigned int gt_clk_vad              :  1;
        unsigned int gt_clk_vad_pdm          :  1;
        unsigned int gt_clk_vad_i2s          :  1;
        unsigned int gt_pclk_lms_timer2      :  1;
        unsigned int gt_clk_lms_timer00      :  1;
        unsigned int gt_clk_lms_timer60      :  1;
        unsigned int gt_clk_lms_timer80      :  1;
        unsigned int gt_clk_lms_timer81      :  1;
        unsigned int gt_clk_codec            :  1;
        unsigned int reserved_0              :  4;
        unsigned int gt_clk_vad_i2s_lms2ext  :  1;
        unsigned int gt_clk_lms_i2s6_lms2ext :  1;
        unsigned int gt_clk_lms_i2s6         :  1;
        unsigned int gt_clk_lms_i2s7_lms2ext :  1;
        unsigned int gt_clk_lms_i2s7         :  1;
        unsigned int gt_clk_lms_i2s8_lms2ext :  1;
        unsigned int gt_clk_lms_i2s8         :  1;
        unsigned int gt_pclk_lms_i2s6        :  1;
        unsigned int gt_pclk_lms_i2s7        :  1;
        unsigned int gt_pclk_lms_i2s8        :  1;
        unsigned int gt_pclk_spi12           :  1;
        unsigned int gt_clk_spi12            :  1;
        unsigned int gt_pclk_spi13           :  1;
        unsigned int gt_clk_spi13            :  1;
        unsigned int gt_pclk_spi14           :  1;
        unsigned int gt_clk_spi14            :  1;
    } reg;
} lms_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_csi_rx_phy_cfg   :  1;
        unsigned int gt_clk_lms_rtc1         :  1;
        unsigned int gt_pclk_lms_rtc1        :  1;
        unsigned int gt_clk_vad              :  1;
        unsigned int gt_clk_vad_pdm          :  1;
        unsigned int gt_clk_vad_i2s          :  1;
        unsigned int gt_pclk_lms_timer2      :  1;
        unsigned int gt_clk_lms_timer00      :  1;
        unsigned int gt_clk_lms_timer60      :  1;
        unsigned int gt_clk_lms_timer80      :  1;
        unsigned int gt_clk_lms_timer81      :  1;
        unsigned int gt_clk_codec            :  1;
        unsigned int reserved_0              :  4;
        unsigned int gt_clk_vad_i2s_lms2ext  :  1;
        unsigned int gt_clk_lms_i2s6_lms2ext :  1;
        unsigned int gt_clk_lms_i2s6         :  1;
        unsigned int gt_clk_lms_i2s7_lms2ext :  1;
        unsigned int gt_clk_lms_i2s7         :  1;
        unsigned int gt_clk_lms_i2s8_lms2ext :  1;
        unsigned int gt_clk_lms_i2s8         :  1;
        unsigned int gt_pclk_lms_i2s6        :  1;
        unsigned int gt_pclk_lms_i2s7        :  1;
        unsigned int gt_pclk_lms_i2s8        :  1;
        unsigned int gt_pclk_spi12           :  1;
        unsigned int gt_clk_spi12            :  1;
        unsigned int gt_pclk_spi13           :  1;
        unsigned int gt_clk_spi13            :  1;
        unsigned int gt_pclk_spi14           :  1;
        unsigned int gt_clk_spi14            :  1;
    } reg;
} lms_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_csi_rx_phy_cfg   :  1;
        unsigned int st_clk_lms_rtc1         :  1;
        unsigned int st_pclk_lms_rtc1        :  1;
        unsigned int st_clk_vad              :  1;
        unsigned int st_clk_vad_pdm          :  1;
        unsigned int st_clk_vad_i2s          :  1;
        unsigned int st_pclk_lms_timer2      :  1;
        unsigned int st_clk_lms_timer00      :  1;
        unsigned int st_clk_lms_timer60      :  1;
        unsigned int st_clk_lms_timer80      :  1;
        unsigned int st_clk_lms_timer81      :  1;
        unsigned int st_clk_codec            :  1;
        unsigned int reserved_0              :  4;
        unsigned int st_clk_vad_i2s_lms2ext  :  1;
        unsigned int st_clk_lms_i2s6_lms2ext :  1;
        unsigned int st_clk_lms_i2s6         :  1;
        unsigned int st_clk_lms_i2s7_lms2ext :  1;
        unsigned int st_clk_lms_i2s7         :  1;
        unsigned int st_clk_lms_i2s8_lms2ext :  1;
        unsigned int st_clk_lms_i2s8         :  1;
        unsigned int st_pclk_lms_i2s6        :  1;
        unsigned int st_pclk_lms_i2s7        :  1;
        unsigned int st_pclk_lms_i2s8        :  1;
        unsigned int st_pclk_spi12           :  1;
        unsigned int st_clk_spi12            :  1;
        unsigned int st_pclk_spi13           :  1;
        unsigned int st_clk_spi13            :  1;
        unsigned int st_pclk_spi14           :  1;
        unsigned int st_clk_spi14            :  1;
    } reg;
} lms_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ufs_apb_n    :  1;
        unsigned int ip_rst_ufs_sys_n     :  1;
        unsigned int ip_rst_ufs_crg_n     :  1;
        unsigned int ip_rst_lms_rtc1_n    :  1;
        unsigned int ip_prst_lms_rtc1_n   :  1;
        unsigned int ip_rst_vad_n         :  1;
        unsigned int ip_rst_vad_pdm_n     :  1;
        unsigned int ip_rst_vad_i2s_n     :  1;
        unsigned int ip_prst_lms_timer2_n :  1;
        unsigned int ip_rst_lms_timer00_n :  1;
        unsigned int ip_rst_lms_timer60_n :  1;
        unsigned int ip_rst_lms_timer80_n :  1;
        unsigned int ip_rst_lms_timer81_n :  1;
        unsigned int ip_rst_vad_cfg_n     :  1;
        unsigned int ip_rst_vad_i2s_cfg_n :  1;
        unsigned int ip_prst_i3c5_n       :  1;
        unsigned int ip_prst_i3c6_n       :  1;
        unsigned int ip_prst_lms_i2s6_n   :  1;
        unsigned int ip_rst_lms_i2s6_n    :  1;
        unsigned int ip_prst_lms_i2s7_n   :  1;
        unsigned int ip_rst_lms_i2s7_n    :  1;
        unsigned int ip_prst_lms_i2s8_n   :  1;
        unsigned int ip_rst_lms_i2s8_n    :  1;
        unsigned int ip_prst_spi12_n      :  1;
        unsigned int ip_prst_spi13_n      :  1;
        unsigned int ip_prst_spi14_n      :  1;
        unsigned int reserved_0           :  6;
    } reg;
} lms_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ufs_apb_n    :  1;
        unsigned int ip_rst_ufs_sys_n     :  1;
        unsigned int ip_rst_ufs_crg_n     :  1;
        unsigned int ip_rst_lms_rtc1_n    :  1;
        unsigned int ip_prst_lms_rtc1_n   :  1;
        unsigned int ip_rst_vad_n         :  1;
        unsigned int ip_rst_vad_pdm_n     :  1;
        unsigned int ip_rst_vad_i2s_n     :  1;
        unsigned int ip_prst_lms_timer2_n :  1;
        unsigned int ip_rst_lms_timer00_n :  1;
        unsigned int ip_rst_lms_timer60_n :  1;
        unsigned int ip_rst_lms_timer80_n :  1;
        unsigned int ip_rst_lms_timer81_n :  1;
        unsigned int ip_rst_vad_cfg_n     :  1;
        unsigned int ip_rst_vad_i2s_cfg_n :  1;
        unsigned int ip_prst_i3c5_n       :  1;
        unsigned int ip_prst_i3c6_n       :  1;
        unsigned int ip_prst_lms_i2s6_n   :  1;
        unsigned int ip_rst_lms_i2s6_n    :  1;
        unsigned int ip_prst_lms_i2s7_n   :  1;
        unsigned int ip_rst_lms_i2s7_n    :  1;
        unsigned int ip_prst_lms_i2s8_n   :  1;
        unsigned int ip_rst_lms_i2s8_n    :  1;
        unsigned int ip_prst_spi12_n      :  1;
        unsigned int ip_prst_spi13_n      :  1;
        unsigned int ip_prst_spi14_n      :  1;
        unsigned int reserved_0           :  6;
    } reg;
} lms_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ufs_apb_n    :  1;
        unsigned int ip_rst_ufs_sys_n     :  1;
        unsigned int ip_rst_ufs_crg_n     :  1;
        unsigned int ip_rst_lms_rtc1_n    :  1;
        unsigned int ip_prst_lms_rtc1_n   :  1;
        unsigned int ip_rst_vad_n         :  1;
        unsigned int ip_rst_vad_pdm_n     :  1;
        unsigned int ip_rst_vad_i2s_n     :  1;
        unsigned int ip_prst_lms_timer2_n :  1;
        unsigned int ip_rst_lms_timer00_n :  1;
        unsigned int ip_rst_lms_timer60_n :  1;
        unsigned int ip_rst_lms_timer80_n :  1;
        unsigned int ip_rst_lms_timer81_n :  1;
        unsigned int ip_rst_vad_cfg_n     :  1;
        unsigned int ip_rst_vad_i2s_cfg_n :  1;
        unsigned int ip_prst_i3c5_n       :  1;
        unsigned int ip_prst_i3c6_n       :  1;
        unsigned int ip_prst_lms_i2s6_n   :  1;
        unsigned int ip_rst_lms_i2s6_n    :  1;
        unsigned int ip_prst_lms_i2s7_n   :  1;
        unsigned int ip_rst_lms_i2s7_n    :  1;
        unsigned int ip_prst_lms_i2s8_n   :  1;
        unsigned int ip_rst_lms_i2s8_n    :  1;
        unsigned int ip_prst_spi12_n      :  1;
        unsigned int ip_prst_spi13_n      :  1;
        unsigned int ip_prst_spi14_n      :  1;
        unsigned int reserved_0           :  6;
    } reg;
} lms_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c5_vote :  3;
        unsigned int gt_clk_i3c5_vote  :  3;
        unsigned int gt_pclk_i3c6_vote :  3;
        unsigned int gt_clk_i3c6_vote  :  3;
        unsigned int reserved_0        : 20;
    } reg;
} lms_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c5_vote :  3;
        unsigned int gt_clk_i3c5_vote  :  3;
        unsigned int gt_pclk_i3c6_vote :  3;
        unsigned int gt_clk_i3c6_vote  :  3;
        unsigned int reserved_0        : 20;
    } reg;
} lms_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c5_vote :  3;
        unsigned int gt_clk_i3c5_vote  :  3;
        unsigned int gt_pclk_i3c6_vote :  3;
        unsigned int gt_clk_i3c6_vote  :  3;
        unsigned int reserved_0        : 20;
    } reg;
} lms_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_i3c5 :  1;
        unsigned int reserved_0   :  2;
        unsigned int st_clk_i3c5  :  1;
        unsigned int reserved_1   :  2;
        unsigned int st_pclk_i3c6 :  1;
        unsigned int reserved_2   :  2;
        unsigned int st_clk_i3c6  :  1;
        unsigned int reserved_3   : 22;
    } reg;
} lms_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_vad     :  1;
        unsigned int div_clk_vad       :  6;
        unsigned int sc_gt_clk_vad_pdm :  1;
        unsigned int div_clk_vad_pdm   :  6;
        unsigned int reserved_0        :  2;
        unsigned int _bm_              : 16;
    } reg;
} lms_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_vad_i2s   :  1;
        unsigned int div_clk_vad_i2s_pre :  6;
        unsigned int div_clk_vad_i2s     :  2;
        unsigned int sc_gt_clk_codec     :  1;
        unsigned int div_clk_codec       :  6;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_csi_rx_phy_cfg :  1;
        unsigned int div_clk_csi_rx_phy_cfg   :  6;
        unsigned int reserved_0               :  9;
        unsigned int _bm_                     : 16;
    } reg;
} lms_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lppll_test :  1;
        unsigned int div_clk_lppll_test   :  6;
        unsigned int sc_gt_clk_lms_i2s6   :  1;
        unsigned int div_clk_lms_i2s6_fir :  6;
        unsigned int div_clk_lms_i2s6     :  2;
        unsigned int _bm_                 : 16;
    } reg;
} lms_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lms_i2s7   :  1;
        unsigned int div_clk_lms_i2s7_fir :  6;
        unsigned int div_clk_lms_i2s7     :  2;
        unsigned int reserved_0           :  7;
        unsigned int _bm_                 : 16;
    } reg;
} lms_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lms_i2s8   :  1;
        unsigned int div_clk_lms_i2s8_fir :  6;
        unsigned int div_clk_lms_i2s8     :  2;
        unsigned int reserved_0           :  7;
        unsigned int _bm_                 : 16;
    } reg;
} lms_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_spi12 :  1;
        unsigned int div_clk_spi12   :  6;
        unsigned int sc_gt_clk_spi13 :  1;
        unsigned int div_clk_spi13   :  6;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} lms_crg_clkdiv6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_spi14 :  1;
        unsigned int div_clk_spi14   :  6;
        unsigned int reserved_0      :  9;
        unsigned int _bm_            : 16;
    } reg;
} lms_crg_clkdiv7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_sys_div_vote :  3;
        unsigned int sc_gt_clk_cam_div_vote :  3;
        unsigned int div_clk_cam_div        :  6;
        unsigned int reserved_0             :  4;
        unsigned int _bm_                   : 16;
    } reg;
} lms_crg_clkdiv8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  1;
        unsigned int sel_clk_cam5        :  1;
        unsigned int sel_clk_cam6        :  1;
        unsigned int sel_clk_cam_mux     :  1;
        unsigned int sel_clk_lms_i2s6    :  1;
        unsigned int sel_clk_lms_i2s7    :  1;
        unsigned int sel_clk_lms_i2s8    :  1;
        unsigned int reserved_1          :  1;
        unsigned int sel_clk_vad         :  2;
        unsigned int sel_clk_lms_timer00 :  1;
        unsigned int sel_clk_lms_timer60 :  1;
        unsigned int sel_clk_lms_timer80 :  1;
        unsigned int sel_clk_lms_timer81 :  1;
        unsigned int sel_clk_codec       :  2;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clksel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_vad_i2s      :  1;
        unsigned int sel_clk_lms_pll_test :  1;
        unsigned int reserved_0           : 14;
        unsigned int _bm_                 : 16;
    } reg;
} lms_crg_clksel1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_vad                    :  1;
        unsigned int div_done_pclk_lms_all_dcdr_ini      :  1;
        unsigned int div_done_clk_lpis_gpiodb            :  1;
        unsigned int div_done_clk_codec                  :  1;
        unsigned int div_done_clk_vad_i2s_pre            :  1;
        unsigned int div_done_clk_vad_i2s                :  1;
        unsigned int div_done_clk_i3c5                   :  1;
        unsigned int div_done_clk_csi_rx_phy_cfg         :  1;
        unsigned int div_done_clk_lms_timestamp          :  1;
        unsigned int div_done_clk_lms_i2s6               :  1;
        unsigned int div_done_clk_lms_i2s7               :  1;
        unsigned int div_done_clk_lms_i2s8               :  1;
        unsigned int div_done_clk_spi12                  :  1;
        unsigned int div_done_clk_spi13                  :  1;
        unsigned int div_done_clk_spi14                  :  1;
        unsigned int div_done_clk_lms_i2s6_fir           :  1;
        unsigned int div_done_clk_lms_i2s7_fir           :  1;
        unsigned int div_done_clk_lms_i2s8_fir           :  1;
        unsigned int div_done_clk_cam_div                :  1;
        unsigned int div_done_clk_lms_spmi               :  1;
        unsigned int div_done_clk_lms_timer_h            :  1;
        unsigned int reserved_0                          :  2;
        unsigned int div_done_clk_pll_logic_div          :  1;
        unsigned int div_done_clk_pll_logic_lp32kpll_div :  1;
        unsigned int div_done_clk_spi10                  :  1;
        unsigned int div_done_clk_spi11                  :  1;
        unsigned int div_done_clk_spi15_dma              :  1;
        unsigned int div_done_clk_spi16_dma              :  1;
        unsigned int div_done_clk_vad_pdm                :  1;
        unsigned int reserved_1                          :  1;
        unsigned int div_done_clk_sys_aoc                :  1;
    } reg;
} lms_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_pclk_lms_sw          :  3;
        unsigned int sw_ack_clk_lms_spmi_sw      :  3;
        unsigned int sw_ack_clk_pll_logic        :  2;
        unsigned int sw_ack_clk_lms_ip_sw        :  2;
        unsigned int sw_ack_pclk_lms_all_dcdr_sw :  3;
        unsigned int sw_ack_clk_sys_peri         :  2;
        unsigned int reserved_0                  : 17;
    } reg;
} lms_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_en_state :  1;
        unsigned int lp32kpll_fcalout  :  8;
        unsigned int st_clk_32kpll     :  1;
        unsigned int reserved_0        : 22;
    } reg;
} lms_crg_lp32kpll_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_err_boot_cnt   : 24;
        unsigned int lppll_press_test_end :  1;
        unsigned int reserved_0           :  7;
    } reg;
} lms_crg_lppll_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_en_state        :  1;
        unsigned int lppll_offsetcalout    : 12;
        unsigned int lppll_offsetcallock   :  1;
        unsigned int lppll_fsm_cur_state   :  4;
        unsigned int lppll_retry_times_cnt :  3;
        unsigned int st_clk_lppll          :  1;
        unsigned int reserved_0            : 10;
    } reg;
} lms_crg_lppll_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_lock    :  1;
        unsigned int lppll_lock       :  1;
        unsigned int lppll_lock_state :  1;
        unsigned int reserved_0       : 29;
    } reg;
} lms_crg_pll_lock_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_lppll :  1;
        unsigned int intr_clear_pll_unlock_lppll  :  1;
        unsigned int intr_clear_vote_en_err_lppll :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} lms_crg_intr_clear_lppll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_lppll :  1;
        unsigned int intr_mask_pll_unlock_lppll  :  1;
        unsigned int intr_mask_vote_en_err_lppll :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} lms_crg_intr_mask_lppll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pll_ini_err_status_lppll    :  1;
        unsigned int intr_pll_unlock_status_lppll     :  1;
        unsigned int intr_vote_en_err_status_lppll    :  1;
        unsigned int intr_pll_ini_err_status_lp32kpll :  1;
        unsigned int intr_pll_unlock_status_lp32kpll  :  1;
        unsigned int reserved_0                       : 27;
    } reg;
} lms_crg_intr_status_pll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pll_ini_err_status_msk_lppll    :  1;
        unsigned int intr_pll_unlock_status_msk_lppll     :  1;
        unsigned int intr_vote_en_err_status_msk_lppll    :  1;
        unsigned int intr_pll_ini_err_status_msk_lp32kpll :  1;
        unsigned int intr_pll_unlock_status_msk_lp32kpll  :  1;
        unsigned int reserved_0                           : 27;
    } reg;
} lms_crg_intr_status_pll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_lp32kpll :  1;
        unsigned int intr_clear_pll_unlock_lp32kpll  :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} lms_crg_intr_clear_lp32kpll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_lp32kpll :  1;
        unsigned int intr_mask_pll_unlock_lp32kpll  :  1;
        unsigned int reserved_0                     : 30;
    } reg;
} lms_crg_intr_mask_lp32kpll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lms_crg_reserved0_in : 32;
    } reg;
} lms_crg_peristat2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lms_crg_reserved0_out : 32;
    } reg;
} lms_crg_perictrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lms_cfg    :  1;
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_lpis_gpiodb :  1;
        unsigned int gt_pclk_lpis_iocp  :  1;
        unsigned int gt_pclk_spi15_dma  :  1;
        unsigned int gt_clk_spi15_dma   :  1;
        unsigned int gt_aclk_spi15_dma  :  1;
        unsigned int gt_pclk_spi16_dma  :  1;
        unsigned int gt_clk_spi16_dma   :  1;
        unsigned int gt_aclk_spi16_dma  :  1;
        unsigned int gt_clk_sys_peri    :  1;
        unsigned int gt_clk_i3c7_vote   :  3;
        unsigned int gt_pclk_i3c7_vote  :  3;
        unsigned int gt_clk_i3c8_vote   :  3;
        unsigned int gt_pclk_i3c8_vote  :  3;
        unsigned int reserved_1         :  6;
    } reg;
} lms_crg_clkgt8_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lms_cfg    :  1;
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_lpis_gpiodb :  1;
        unsigned int gt_pclk_lpis_iocp  :  1;
        unsigned int gt_pclk_spi15_dma  :  1;
        unsigned int gt_clk_spi15_dma   :  1;
        unsigned int gt_aclk_spi15_dma  :  1;
        unsigned int gt_pclk_spi16_dma  :  1;
        unsigned int gt_clk_spi16_dma   :  1;
        unsigned int gt_aclk_spi16_dma  :  1;
        unsigned int gt_clk_sys_peri    :  1;
        unsigned int gt_clk_i3c7_vote   :  3;
        unsigned int gt_pclk_i3c7_vote  :  3;
        unsigned int gt_clk_i3c8_vote   :  3;
        unsigned int gt_pclk_i3c8_vote  :  3;
        unsigned int reserved_1         :  6;
    } reg;
} lms_crg_clkgt8_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lms_cfg    :  1;
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_lpis_gpiodb :  1;
        unsigned int gt_pclk_lpis_iocp  :  1;
        unsigned int gt_pclk_spi15_dma  :  1;
        unsigned int gt_clk_spi15_dma   :  1;
        unsigned int gt_aclk_spi15_dma  :  1;
        unsigned int gt_pclk_spi16_dma  :  1;
        unsigned int gt_clk_spi16_dma   :  1;
        unsigned int gt_aclk_spi16_dma  :  1;
        unsigned int gt_clk_sys_peri    :  1;
        unsigned int gt_clk_i3c7_vote   :  3;
        unsigned int gt_pclk_i3c7_vote  :  3;
        unsigned int gt_clk_i3c8_vote   :  3;
        unsigned int gt_pclk_i3c8_vote  :  3;
        unsigned int reserved_1         :  6;
    } reg;
} lms_crg_clkgt8_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_lms_cfg    :  1;
        unsigned int reserved_0         :  4;
        unsigned int st_clk_lpis_gpiodb :  1;
        unsigned int st_pclk_lpis_iocp  :  1;
        unsigned int st_pclk_spi15_dma  :  1;
        unsigned int st_clk_spi15_dma   :  1;
        unsigned int st_aclk_spi15_dma  :  1;
        unsigned int st_pclk_spi16_dma  :  1;
        unsigned int st_clk_spi16_dma   :  1;
        unsigned int st_aclk_spi16_dma  :  1;
        unsigned int st_clk_sys_peri    :  1;
        unsigned int st_clk_i3c7        :  1;
        unsigned int reserved_1         :  2;
        unsigned int st_pclk_i3c7       :  1;
        unsigned int reserved_2         :  2;
        unsigned int st_clk_i3c8        :  1;
        unsigned int reserved_3         :  2;
        unsigned int st_pclk_i3c8       :  1;
        unsigned int reserved_4         :  8;
    } reg;
} lms_crg_clkst8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lms_cfg_n    :  1;
        unsigned int ip_prst_i3c7_n       :  1;
        unsigned int ip_prst_i3c8_n       :  1;
        unsigned int ip_prst_lms_n        :  1;
        unsigned int ip_rst_lpis_gpiodb_n :  1;
        unsigned int ip_prst_lpis_iocp_n  :  1;
        unsigned int ip_prst_spi15_dma_n  :  1;
        unsigned int ip_prst_spi16_dma_n  :  1;
        unsigned int reserved_0           : 24;
    } reg;
} lms_crg_rst8_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lms_cfg_n    :  1;
        unsigned int ip_prst_i3c7_n       :  1;
        unsigned int ip_prst_i3c8_n       :  1;
        unsigned int ip_prst_lms_n        :  1;
        unsigned int ip_rst_lpis_gpiodb_n :  1;
        unsigned int ip_prst_lpis_iocp_n  :  1;
        unsigned int ip_prst_spi15_dma_n  :  1;
        unsigned int ip_prst_spi16_dma_n  :  1;
        unsigned int reserved_0           : 24;
    } reg;
} lms_crg_rst8_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lms_cfg_n    :  1;
        unsigned int ip_prst_i3c7_n       :  1;
        unsigned int ip_prst_i3c8_n       :  1;
        unsigned int ip_prst_lms_n        :  1;
        unsigned int ip_rst_lpis_gpiodb_n :  1;
        unsigned int ip_prst_lpis_iocp_n  :  1;
        unsigned int ip_prst_spi15_dma_n  :  1;
        unsigned int ip_prst_spi16_dma_n  :  1;
        unsigned int reserved_0           : 24;
    } reg;
} lms_crg_rst8_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_lms_timer        :  1;
        unsigned int sel_clk_lms_ip_sw        :  1;
        unsigned int sel_pclk_lms_all_dcdr_sw :  2;
        unsigned int reserved_0               :  1;
        unsigned int sel_clk_sys_peri         :  1;
        unsigned int sel_clk_sys_aoc_mux      :  1;
        unsigned int reserved_1               :  9;
        unsigned int _bm_                     : 16;
    } reg;
} lms_crg_clksel10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_pclk_lms_all_dcdr_sw :  1;
        unsigned int div_pclk_lms_all_dcdr      :  6;
        unsigned int sc_gt_clk_lms_timer_h      :  1;
        unsigned int div_clk_lms_timer_h        :  6;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} lms_crg_clkdiv20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_i3c5_vote :  3;
        unsigned int div_clk_i3c5        :  6;
        unsigned int reserved_0          :  7;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clkdiv21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_spi15_dma :  1;
        unsigned int div_clk_spi15_dma   :  6;
        unsigned int sc_gt_clk_spi16_dma :  1;
        unsigned int div_clk_spi16_dma   :  6;
        unsigned int reserved_0          :  2;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clkdiv22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lpis_gpiodb :  1;
        unsigned int div_clk_lpis_gpiodb   :  6;
        unsigned int sc_gt_clk_gpll_lms    :  1;
        unsigned int div_clk_gpll_lms      :  2;
        unsigned int reserved_0            :  6;
        unsigned int _bm_                  : 16;
    } reg;
} lms_crg_clkdiv23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_sys_aoc :  1;
        unsigned int div_clk_sys_aoc   :  6;
        unsigned int reserved_0        :  9;
        unsigned int _bm_              : 16;
    } reg;
} lms_crg_clkdiv25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_rtc_num : 16;
        unsigned int div_clk_rtc_den : 16;
    } reg;
} lms_crg_clkdiv24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_spmi       :  1;
        unsigned int gt_clk_pll_logic      :  1;
        unsigned int gt_clk_lms_wdt        :  1;
        unsigned int gt_pclk_lms_wdt       :  1;
        unsigned int gt_clk_lppll_logic    :  1;
        unsigned int gt_clk_lp32kpll_logic :  1;
        unsigned int gt_pclk_lms_syscnt    :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_lms_rtc0      :  1;
        unsigned int gt_clk_lms_timestamp  :  1;
        unsigned int gt_pclk_lms_timestamp :  1;
        unsigned int gt_pclk_lms_timer1    :  1;
        unsigned int gt_pclk_lms_timer0    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_pclk_lms_wkupmng   :  1;
        unsigned int gt_pclk_lms_spmi      :  1;
        unsigned int gt_pclk_spi10         :  1;
        unsigned int gt_clk_spi10          :  1;
        unsigned int gt_clk_lms_rtc0       :  1;
        unsigned int gt_pclk_spi11         :  1;
        unsigned int gt_clk_spi11          :  1;
        unsigned int gt_clkin_ref_lpis     :  1;
        unsigned int gt_clk_lppll_peri     :  1;
        unsigned int gt_clk_lppll_lpis     :  1;
        unsigned int reserved_2            :  2;
        unsigned int gt_clk_lms_syscnt     :  1;
        unsigned int reserved_3            :  5;
    } reg;
} lms_crg_clkgt10_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_spmi       :  1;
        unsigned int gt_clk_pll_logic      :  1;
        unsigned int gt_clk_lms_wdt        :  1;
        unsigned int gt_pclk_lms_wdt       :  1;
        unsigned int gt_clk_lppll_logic    :  1;
        unsigned int gt_clk_lp32kpll_logic :  1;
        unsigned int gt_pclk_lms_syscnt    :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_lms_rtc0      :  1;
        unsigned int gt_clk_lms_timestamp  :  1;
        unsigned int gt_pclk_lms_timestamp :  1;
        unsigned int gt_pclk_lms_timer1    :  1;
        unsigned int gt_pclk_lms_timer0    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_pclk_lms_wkupmng   :  1;
        unsigned int gt_pclk_lms_spmi      :  1;
        unsigned int gt_pclk_spi10         :  1;
        unsigned int gt_clk_spi10          :  1;
        unsigned int gt_clk_lms_rtc0       :  1;
        unsigned int gt_pclk_spi11         :  1;
        unsigned int gt_clk_spi11          :  1;
        unsigned int gt_clkin_ref_lpis     :  1;
        unsigned int gt_clk_lppll_peri     :  1;
        unsigned int gt_clk_lppll_lpis     :  1;
        unsigned int reserved_2            :  2;
        unsigned int gt_clk_lms_syscnt     :  1;
        unsigned int reserved_3            :  5;
    } reg;
} lms_crg_clkgt10_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_spmi       :  1;
        unsigned int gt_clk_pll_logic      :  1;
        unsigned int gt_clk_lms_wdt        :  1;
        unsigned int gt_pclk_lms_wdt       :  1;
        unsigned int gt_clk_lppll_logic    :  1;
        unsigned int gt_clk_lp32kpll_logic :  1;
        unsigned int gt_pclk_lms_syscnt    :  1;
        unsigned int reserved_0            :  1;
        unsigned int gt_pclk_lms_rtc0      :  1;
        unsigned int gt_clk_lms_timestamp  :  1;
        unsigned int gt_pclk_lms_timestamp :  1;
        unsigned int gt_pclk_lms_timer1    :  1;
        unsigned int gt_pclk_lms_timer0    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_pclk_lms_wkupmng   :  1;
        unsigned int gt_pclk_lms_spmi      :  1;
        unsigned int gt_pclk_spi10         :  1;
        unsigned int gt_clk_spi10          :  1;
        unsigned int gt_clk_lms_rtc0       :  1;
        unsigned int gt_pclk_spi11         :  1;
        unsigned int gt_clk_spi11          :  1;
        unsigned int gt_clkin_ref_lpis     :  1;
        unsigned int gt_clk_lppll_peri     :  1;
        unsigned int gt_clk_lppll_lpis     :  1;
        unsigned int reserved_2            :  2;
        unsigned int gt_clk_lms_syscnt     :  1;
        unsigned int reserved_3            :  5;
    } reg;
} lms_crg_clkgt10_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_lms_spmi       :  1;
        unsigned int st_clk_pll_logic      :  1;
        unsigned int st_clk_lms_wdt        :  1;
        unsigned int st_pclk_lms_wdt       :  1;
        unsigned int st_clk_lppll_logic    :  1;
        unsigned int st_clk_lp32kpll_logic :  1;
        unsigned int st_pclk_lms_syscnt    :  1;
        unsigned int reserved_0            :  1;
        unsigned int st_pclk_lms_rtc0      :  1;
        unsigned int st_clk_lms_timestamp  :  1;
        unsigned int st_pclk_lms_timestamp :  1;
        unsigned int st_pclk_lms_timer1    :  1;
        unsigned int st_pclk_lms_timer0    :  1;
        unsigned int reserved_1            :  1;
        unsigned int st_pclk_lms_wkupmng   :  1;
        unsigned int st_pclk_lms_spmi      :  1;
        unsigned int st_pclk_spi10         :  1;
        unsigned int st_clk_spi10          :  1;
        unsigned int st_clk_lms_rtc0       :  1;
        unsigned int st_pclk_spi11         :  1;
        unsigned int st_clk_spi11          :  1;
        unsigned int st_clkin_ref_lpis     :  1;
        unsigned int st_clk_lppll_peri     :  1;
        unsigned int st_clk_lppll_lpis     :  1;
        unsigned int reserved_2            :  2;
        unsigned int st_clk_lms_syscnt     :  1;
        unsigned int reserved_3            :  5;
    } reg;
} lms_crg_clkst10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  1;
        unsigned int gt_clk_lms_timer01 :  1;
        unsigned int gt_clk_lms_timer10 :  1;
        unsigned int gt_clk_lms_timer11 :  1;
        unsigned int gt_clk_lms_timer20 :  1;
        unsigned int gt_clk_lms_timer21 :  1;
        unsigned int gt_clk_lms_timer30 :  1;
        unsigned int gt_clk_lms_timer31 :  1;
        unsigned int gt_clk_lms_timer40 :  1;
        unsigned int gt_clk_lms_timer41 :  1;
        unsigned int gt_clk_lms_timer50 :  1;
        unsigned int gt_clk_lms_timer51 :  1;
        unsigned int gt_clk_lms_timer61 :  1;
        unsigned int gt_clk_lms_timer70 :  1;
        unsigned int gt_clk_lms_timer71 :  1;
        unsigned int reserved_1         : 17;
    } reg;
} lms_crg_clkgt11_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  1;
        unsigned int gt_clk_lms_timer01 :  1;
        unsigned int gt_clk_lms_timer10 :  1;
        unsigned int gt_clk_lms_timer11 :  1;
        unsigned int gt_clk_lms_timer20 :  1;
        unsigned int gt_clk_lms_timer21 :  1;
        unsigned int gt_clk_lms_timer30 :  1;
        unsigned int gt_clk_lms_timer31 :  1;
        unsigned int gt_clk_lms_timer40 :  1;
        unsigned int gt_clk_lms_timer41 :  1;
        unsigned int gt_clk_lms_timer50 :  1;
        unsigned int gt_clk_lms_timer51 :  1;
        unsigned int gt_clk_lms_timer61 :  1;
        unsigned int gt_clk_lms_timer70 :  1;
        unsigned int gt_clk_lms_timer71 :  1;
        unsigned int reserved_1         : 17;
    } reg;
} lms_crg_clkgt11_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  1;
        unsigned int gt_clk_lms_timer01 :  1;
        unsigned int gt_clk_lms_timer10 :  1;
        unsigned int gt_clk_lms_timer11 :  1;
        unsigned int gt_clk_lms_timer20 :  1;
        unsigned int gt_clk_lms_timer21 :  1;
        unsigned int gt_clk_lms_timer30 :  1;
        unsigned int gt_clk_lms_timer31 :  1;
        unsigned int gt_clk_lms_timer40 :  1;
        unsigned int gt_clk_lms_timer41 :  1;
        unsigned int gt_clk_lms_timer50 :  1;
        unsigned int gt_clk_lms_timer51 :  1;
        unsigned int gt_clk_lms_timer61 :  1;
        unsigned int gt_clk_lms_timer70 :  1;
        unsigned int gt_clk_lms_timer71 :  1;
        unsigned int reserved_1         : 17;
    } reg;
} lms_crg_clkgt11_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  1;
        unsigned int st_clk_lms_timer01 :  1;
        unsigned int st_clk_lms_timer10 :  1;
        unsigned int st_clk_lms_timer11 :  1;
        unsigned int st_clk_lms_timer20 :  1;
        unsigned int st_clk_lms_timer21 :  1;
        unsigned int st_clk_lms_timer30 :  1;
        unsigned int st_clk_lms_timer31 :  1;
        unsigned int st_clk_lms_timer40 :  1;
        unsigned int st_clk_lms_timer41 :  1;
        unsigned int st_clk_lms_timer50 :  1;
        unsigned int st_clk_lms_timer51 :  1;
        unsigned int st_clk_lms_timer61 :  1;
        unsigned int st_clk_lms_timer70 :  1;
        unsigned int st_clk_lms_timer71 :  1;
        unsigned int st_clk_sys_lms     :  1;
        unsigned int st_pclk_lms_lpis   :  1;
        unsigned int reserved_1         : 15;
    } reg;
} lms_crg_clkst11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_lms_spmi_n       :  1;
        unsigned int ip_prst_spi10_n         :  1;
        unsigned int ip_prst_spi11_n         :  1;
        unsigned int ip_prst_lms_syscnt_n    :  1;
        unsigned int ip_prst_lms_timestamp_n :  1;
        unsigned int ip_prst_lms_rtc0_n      :  1;
        unsigned int ip_prst_lms_timer1_n    :  1;
        unsigned int ip_prst_lms_timer0_n    :  1;
        unsigned int ip_prst_lms_wkupmng_n   :  1;
        unsigned int ip_prst_lms_spmi_n      :  1;
        unsigned int ip_rst_lms_rtc0_n       :  1;
        unsigned int reserved_0              :  2;
        unsigned int ip_rst_lp32kpll_logic_n :  1;
        unsigned int ip_rst_lppll_logic_n    :  1;
        unsigned int ip_rst_lms_timer01_n    :  1;
        unsigned int ip_rst_lms_timer10_n    :  1;
        unsigned int ip_rst_lms_timer11_n    :  1;
        unsigned int ip_rst_lms_timer20_n    :  1;
        unsigned int ip_rst_lms_timer21_n    :  1;
        unsigned int ip_rst_lms_timer30_n    :  1;
        unsigned int ip_rst_lms_timer31_n    :  1;
        unsigned int ip_rst_lms_timer40_n    :  1;
        unsigned int ip_rst_lms_timer41_n    :  1;
        unsigned int ip_rst_lms_timer50_n    :  1;
        unsigned int ip_rst_lms_timer51_n    :  1;
        unsigned int ip_rst_lms_timer61_n    :  1;
        unsigned int ip_rst_lms_timer70_n    :  1;
        unsigned int ip_rst_lms_timer71_n    :  1;
        unsigned int ip_prst_lms_wdt_n       :  1;
        unsigned int ip_rst_lms_wdt_n        :  1;
        unsigned int reserved_1              :  1;
    } reg;
} lms_crg_rst11_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_lms_spmi_n       :  1;
        unsigned int ip_prst_spi10_n         :  1;
        unsigned int ip_prst_spi11_n         :  1;
        unsigned int ip_prst_lms_syscnt_n    :  1;
        unsigned int ip_prst_lms_timestamp_n :  1;
        unsigned int ip_prst_lms_rtc0_n      :  1;
        unsigned int ip_prst_lms_timer1_n    :  1;
        unsigned int ip_prst_lms_timer0_n    :  1;
        unsigned int ip_prst_lms_wkupmng_n   :  1;
        unsigned int ip_prst_lms_spmi_n      :  1;
        unsigned int ip_rst_lms_rtc0_n       :  1;
        unsigned int reserved_0              :  2;
        unsigned int ip_rst_lp32kpll_logic_n :  1;
        unsigned int ip_rst_lppll_logic_n    :  1;
        unsigned int ip_rst_lms_timer01_n    :  1;
        unsigned int ip_rst_lms_timer10_n    :  1;
        unsigned int ip_rst_lms_timer11_n    :  1;
        unsigned int ip_rst_lms_timer20_n    :  1;
        unsigned int ip_rst_lms_timer21_n    :  1;
        unsigned int ip_rst_lms_timer30_n    :  1;
        unsigned int ip_rst_lms_timer31_n    :  1;
        unsigned int ip_rst_lms_timer40_n    :  1;
        unsigned int ip_rst_lms_timer41_n    :  1;
        unsigned int ip_rst_lms_timer50_n    :  1;
        unsigned int ip_rst_lms_timer51_n    :  1;
        unsigned int ip_rst_lms_timer61_n    :  1;
        unsigned int ip_rst_lms_timer70_n    :  1;
        unsigned int ip_rst_lms_timer71_n    :  1;
        unsigned int ip_prst_lms_wdt_n       :  1;
        unsigned int ip_rst_lms_wdt_n        :  1;
        unsigned int reserved_1              :  1;
    } reg;
} lms_crg_rst11_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_lms_spmi_n       :  1;
        unsigned int ip_prst_spi10_n         :  1;
        unsigned int ip_prst_spi11_n         :  1;
        unsigned int ip_prst_lms_syscnt_n    :  1;
        unsigned int ip_prst_lms_timestamp_n :  1;
        unsigned int ip_prst_lms_rtc0_n      :  1;
        unsigned int ip_prst_lms_timer1_n    :  1;
        unsigned int ip_prst_lms_timer0_n    :  1;
        unsigned int ip_prst_lms_wkupmng_n   :  1;
        unsigned int ip_prst_lms_spmi_n      :  1;
        unsigned int ip_rst_lms_rtc0_n       :  1;
        unsigned int reserved_0              :  2;
        unsigned int ip_rst_lp32kpll_logic_n :  1;
        unsigned int ip_rst_lppll_logic_n    :  1;
        unsigned int ip_rst_lms_timer01_n    :  1;
        unsigned int ip_rst_lms_timer10_n    :  1;
        unsigned int ip_rst_lms_timer11_n    :  1;
        unsigned int ip_rst_lms_timer20_n    :  1;
        unsigned int ip_rst_lms_timer21_n    :  1;
        unsigned int ip_rst_lms_timer30_n    :  1;
        unsigned int ip_rst_lms_timer31_n    :  1;
        unsigned int ip_rst_lms_timer40_n    :  1;
        unsigned int ip_rst_lms_timer41_n    :  1;
        unsigned int ip_rst_lms_timer50_n    :  1;
        unsigned int ip_rst_lms_timer51_n    :  1;
        unsigned int ip_rst_lms_timer61_n    :  1;
        unsigned int ip_rst_lms_timer70_n    :  1;
        unsigned int ip_rst_lms_timer71_n    :  1;
        unsigned int ip_prst_lms_wdt_n       :  1;
        unsigned int ip_rst_lms_wdt_n        :  1;
        unsigned int reserved_1              :  1;
    } reg;
} lms_crg_rst11_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lms_spmi      :  1;
        unsigned int div_clk_lms_spmi        :  6;
        unsigned int sc_gt_clk_lms_timestamp :  1;
        unsigned int div_clk_lms_timestamp   :  6;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} lms_crg_clkdiv40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_pll_logic_div          :  1;
        unsigned int div_clk_pll_logic_div            :  6;
        unsigned int sc_gt_clk_pll_logic_lp32kpll_div :  1;
        unsigned int div_clk_pll_logic_lp32kpll_div   :  6;
        unsigned int reserved_0                       :  2;
        unsigned int _bm_                             : 16;
    } reg;
} lms_crg_clkdiv41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_spi10 :  1;
        unsigned int div_clk_spi10   :  6;
        unsigned int sc_gt_clk_spi11 :  1;
        unsigned int div_clk_spi11   :  6;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} lms_crg_clkdiv42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clkref_lppll    :  1;
        unsigned int sel_pclk_lms_sw     :  2;
        unsigned int sel_clk_pll_logic   :  1;
        unsigned int reserved_0          :  1;
        unsigned int sel_clk_lms_timer01 :  1;
        unsigned int sel_clk_lms_timer10 :  1;
        unsigned int sel_clk_lms_timer11 :  1;
        unsigned int sel_clk_lms_timer20 :  1;
        unsigned int sel_clk_lms_timer21 :  1;
        unsigned int sel_clk_lms_timer30 :  1;
        unsigned int sel_clk_lms_timer31 :  1;
        unsigned int sel_clk_lms_timer40 :  1;
        unsigned int sel_clk_lms_timer41 :  1;
        unsigned int sel_clk_lms_timer50 :  1;
        unsigned int sel_clk_lms_timer51 :  1;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clksel20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_lms_timer61 :  1;
        unsigned int sel_clk_lms_timer70 :  1;
        unsigned int sel_clk_lms_timer71 :  1;
        unsigned int sel_clk_lms_spmi    :  2;
        unsigned int reserved_0          : 11;
        unsigned int _bm_                : 16;
    } reg;
} lms_crg_clksel21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_auto_refresh_bypass_cfg :  1;
        unsigned int xrse_power_up_bypass        :  1;
        unsigned int reserved_0                  : 14;
        unsigned int _bm_                        : 16;
    } reg;
} lms_crg_perictrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_req_soft :  1;
        unsigned int reserved_0   : 31;
    } reg;
} lms_crg_perictrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_region_ctrl   :  1;
        unsigned int reserved_0        :  6;
        unsigned int io_ret_ddr_bypass :  1;
        unsigned int reserved_1        : 24;
    } reg;
} lms_crg_perictrl12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_io_ret_ddr                :  1;
        unsigned int ddr_auto_refresh_recoder_clr :  1;
        unsigned int reserved_0                   : 30;
    } reg;
} lms_crg_perictrl20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_sctrl_pclk_lms_bypass          :  1;
        unsigned int sel_sctrl_pclk_lms_all_dcdr_bypass :  1;
        unsigned int autogt_sctrl_clk_lppll_peri_bypass :  1;
        unsigned int autogt_sctrl_clk_sys_peri_bypass   :  1;
        unsigned int autogt_sctrl_clk_lppll_lpis_bypass :  1;
        unsigned int autogt_sctrl_clkin_ref_lpis_bypass :  1;
        unsigned int autogt_sctrl_clk_pll_logic_bypass  :  1;
        unsigned int autogt_sctrl_pclk_lms_lpis_bypass  :  1;
        unsigned int sel_sctrl_clk_sys_peri_bypass      :  1;
        unsigned int reserved_0                         : 23;
    } reg;
} lms_crg_perictrl13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xrse_mtcmos_en  :  1;
        unsigned int sc_xrse_iso_en     :  1;
        unsigned int reserved_0         :  4;
        unsigned int sc_xrse_mem_ds     :  1;
        unsigned int sc_xrse_mem_sd     :  1;
        unsigned int sc_xrse_mem_dr_sd  :  1;
        unsigned int sc_xrse_mem_dr_ds  :  1;
        unsigned int sc_xrse_ret_mem_sd :  1;
        unsigned int sc_xrse_ret_mem_ds :  1;
        unsigned int reserved_1         :  4;
        unsigned int _bm_               : 16;
    } reg;
} lms_crg_perictrl14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_lms_spmi_bypass       :  1;
        unsigned int clkrst_flag_lms_wkup_mng_bypass   :  1;
        unsigned int clkrst_flag_lms_timer0_bypass     :  1;
        unsigned int clkrst_flag_lms_timer1_bypass     :  1;
        unsigned int clkrst_flag_lms_timer2_bypass     :  1;
        unsigned int clkrst_flag_lms_wdt_bypass        :  1;
        unsigned int clkrst_flag_lms_rtc0_bypass       :  1;
        unsigned int clkrst_flag_lms_rtc1_bypass       :  1;
        unsigned int clkrst_flag_lms_vad_bypass        :  1;
        unsigned int clkrst_flag_lms_syscnt_bypass     :  1;
        unsigned int clkrst_flag_lms_iocp_bypass       :  1;
        unsigned int clkrst_flag_lms_time_stamp_bypass :  1;
        unsigned int clkrst_flag_lms_i3c5_bypass       :  1;
        unsigned int clkrst_flag_lms_i3c6_bypass       :  1;
        unsigned int clkrst_flag_lms_i3c7_bypass       :  1;
        unsigned int clkrst_flag_lms_i3c8_bypass       :  1;
        unsigned int clkrst_flag_lms_spi10_bypass      :  1;
        unsigned int clkrst_flag_lms_spi11_bypass      :  1;
        unsigned int clkrst_flag_lms_spi12_bypass      :  1;
        unsigned int clkrst_flag_lms_spi13_bypass      :  1;
        unsigned int clkrst_flag_lms_spi14_bypass      :  1;
        unsigned int clkrst_flag_lms_spi15_dma_bypass  :  1;
        unsigned int clkrst_flag_lms_spi16_dma_bypass  :  1;
        unsigned int clkrst_flag_lms_i2s6_bypass       :  1;
        unsigned int clkrst_flag_lms_i2s7_bypass       :  1;
        unsigned int clkrst_flag_lms_i2s8_bypass       :  1;
        unsigned int clkrst_flag_lms_cfg_bypass        :  1;
        unsigned int reserved_0                        :  5;
    } reg;
} lms_crg_perictrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_req_wd_lpctrl_mask    :  1;
        unsigned int rst_req_wd_sensorhub_mask :  1;
        unsigned int rst_req_wd_xctrl_cpu_mask :  1;
        unsigned int rst_req_wd_xctrl_ddr_mask :  1;
        unsigned int rst_req_wd_xrse_mask      :  1;
        unsigned int rst_req_wd_lms_mask       :  1;
        unsigned int rst_req_wd0_peri_mask     :  1;
        unsigned int rst_req_wd1_peri_mask     :  1;
        unsigned int rst_req_wd2_peri_mask     :  1;
        unsigned int rst_req_wd3_peri_mask     :  1;
        unsigned int rst_req_wd0_audio_mask    :  1;
        unsigned int rst_req_wd1_audio_mask    :  1;
        unsigned int rst_req_wd_isp_mask       :  1;
        unsigned int rst_req_wd_npu_m85_mask   :  1;
        unsigned int rst_req_wd_npu_dsp_mask   :  1;
        unsigned int rst_req_tsensor_cpub_mask :  1;
        unsigned int rst_req_tsensor_cpum_mask :  1;
        unsigned int rst_req_tsensor_cpul_mask :  1;
        unsigned int rst_req_tsensor_cme_mask  :  1;
        unsigned int rst_req_tsensor_npu_mask  :  1;
        unsigned int rst_req_tsensor_gpu_mask  :  1;
        unsigned int rst_req_tsensor_peri_mask :  1;
        unsigned int rst_req_stm_xrse_ao_mask  :  1;
        unsigned int reserved_0                :  9;
    } reg;
} lms_crg_perictrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_mtcmos_ack         :  1;
        unsigned int xrse_mem_dr_sd_ack      :  1;
        unsigned int xrse_mem_dr_ds_ack      :  1;
        unsigned int xrse_mem_sd_ack         :  1;
        unsigned int xrse_mem_ds_ack         :  1;
        unsigned int xrse_ret_mem_sd_ack     :  1;
        unsigned int xrse_ret_mem_ds_ack     :  1;
        unsigned int xrse_mtcmos_ack_timeout :  1;
        unsigned int efuse_done_timeout      :  1;
        unsigned int memrepair_done_timeout  :  1;
        unsigned int reserved_0              : 22;
    } reg;
} lms_crg_peristat10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_req_recoder_clr :  1;
        unsigned int reserved_0          : 31;
    } reg;
} lms_crg_perictrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_syscnt_num : 16;
        unsigned int div_clk_syscnt_den : 16;
    } reg;
} lms_crg_clkdiv43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_req_recoder : 32;
    } reg;
} lms_crg_peristat11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  8;
        unsigned int ddr_auto_refresh_timeout_recoder :  1;
        unsigned int reserved_1                       : 23;
    } reg;
} lms_crg_peristat12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_press_test_en    :  1;
        unsigned int lp32kpll_press_test_times : 24;
        unsigned int lp32kpll_cfg_rsv0         :  7;
    } reg;
} lms_crg_lp32kpll_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_err_boot_cnt   : 24;
        unsigned int lp32kpll_press_test_end :  1;
        unsigned int reserved_0              :  7;
    } reg;
} lms_crg_lp32kpll_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_lock_timeout : 13;
        unsigned int lp32kpll_cfg_rsv2     : 19;
    } reg;
} lms_crg_lp32kpll_locktimeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_en        :  1;
        unsigned int lp32kpll_bypass    :  1;
        unsigned int lp32kpll_fbdiv     : 14;
        unsigned int lp32kpll_postdiv   :  4;
        unsigned int lp32kpll_cfg_valid :  1;
        unsigned int lp32kpll_gt        :  1;
        unsigned int lp32kpll_cfg_rsv3  : 10;
    } reg;
} lms_crg_lp32kpll_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lp32kpll_lockcount :  2;
        unsigned int lp32kpll_spare     : 10;
        unsigned int lp32kpll_fcalbyp   :  1;
        unsigned int lp32kpll_fcaltest  :  1;
        unsigned int lp32kpll_fcalin    :  8;
        unsigned int lp32kpll_cfg_rsv4  : 10;
    } reg;
} lms_crg_lp32kpll_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_fsm_bypass     :  1;
        unsigned int lppll_lock_timeout   :  7;
        unsigned int lppll_retry_time_cfg :  3;
        unsigned int lppll_fsm_en         :  1;
        unsigned int lppll_cfg_rsv0       : 20;
    } reg;
} lms_crg_lppll_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_press_test_en    :  1;
        unsigned int lppll_press_test_times : 24;
        unsigned int lppll_cfg_rsv1         :  7;
    } reg;
} lms_crg_lppll_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_hw_vote_mask  :  8;
        unsigned int lppll_sft_vote_mask :  8;
        unsigned int lppll_cfg_rsv2      : 16;
    } reg;
} lms_crg_lppll_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_vote_en :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} lms_crg_lppll_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_vote_bypass :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} lms_crg_lppll_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_vote_gt :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} lms_crg_lppll_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_en        :  1;
        unsigned int lppll_bypass    :  1;
        unsigned int lppll_refdiv    :  6;
        unsigned int lppll_fbdiv     : 10;
        unsigned int lppll_postdiv   :  3;
        unsigned int lppll_cfg_valid :  1;
        unsigned int lppll_gt        :  1;
        unsigned int lppll_cfg_rsv3  :  9;
    } reg;
} lms_crg_lppll_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_frac     : 24;
        unsigned int lppll_dsm_en   :  1;
        unsigned int lppll_dacen    :  1;
        unsigned int lppll_cfg_rsv4 :  6;
    } reg;
} lms_crg_lppll_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lppll_offsetcalbyp  :  1;
        unsigned int lppll_offsetcalcnt  :  3;
        unsigned int lppll_offsetcalen   :  1;
        unsigned int lppll_offsetcalin   : 12;
        unsigned int lppll_offsetfastcal :  1;
        unsigned int lppll_cfg_rsv5      : 14;
    } reg;
} lms_crg_lppll_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lms_crg_reserved1_in : 32;
    } reg;
} lms_crg_peristat30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lms_crg_reserved1_out : 32;
    } reg;
} lms_crg_perictrl30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ver_end    : 32;
    } reg;
} lms_crg_versione_t;

#endif
