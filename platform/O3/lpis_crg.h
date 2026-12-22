/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for lpis_crg
 *
 */

#ifndef __LPIS_CRG_REGIF_H__
#define __LPIS_CRG_REGIF_H__

#define LPIS_CRG_CLKGT0_SET           0x0010
#define LPIS_CRG_CLKGT0_SET_GT_CLK_AUD_NOC_CFG_SHIFT                           0
#define LPIS_CRG_CLKGT0_SET_GT_CLK_AUD_NOC_DATA_SHIFT                          1
#define LPIS_CRG_CLKGT0_SET_GT_PCLK_IPC_NS_SHIFT                               2
#define LPIS_CRG_CLKGT0_SET_GT_CLK_UART12_SHIFT                                3
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPISRT2SYS0NOC_NDB_SLV_SHIFT                4
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPCTRL2BROADCAST_NDB_SLV_SHIFT              7
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS_PROCM_SHIFT                            8
#define LPIS_CRG_CLKGT0_SET_GT_CLK_HPM_SHIFT                                   11
#define LPIS_CRG_CLKGT0_SET_GT_PCLK_AUD_DJTAG_MST_SHIFT                        12
#define LPIS_CRG_CLKGT0_SET_GT_PCLK_AUD_DJTAG_SHIFT                            13
#define LPIS_CRG_CLKGT0_SET_GT_MCLK_OUT_SHIFT                                  14
#define LPIS_CRG_CLKGT0_SET_GT_PCLK_CRG_AUDIO_SHIFT                            15
#define LPIS_CRG_CLKGT0_SET_GT_CLK_AUDIO_UART_LPIS_SHIFT                       16
#define LPIS_CRG_CLKGT0_SET_GT_CLK_OUT0_SHIFT                                  17
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS2SYS0NOC_NDB_SLV_SHIFT                  18
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS2LMS_I2S_SHIFT                          19
#define LPIS_CRG_CLKGT0_SET_GT_PCLK_SPINLOCK_SHIFT                             20
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS_BUS_AUDIO_SHIFT                        21
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS2AUDIO_I2S_SHIFT                        22
#define LPIS_CRG_CLKGT0_SET_GT_CLK_LPIS_AUDIO_SHIFT                            23
#define LPIS_CRG_CLKGT0_SET_GT_CLK_DEBUG_APB_AUDIO_SHIFT                       24
#define LPIS_CRG_CLKGT0_SET_GT_CLKIN_REF_AUDIO_SHIFT                           25
#define LPIS_CRG_CLKGT0_SET_GT_CLK_PPLL3_AUDIO_SHIFT                           26
#define LPIS_CRG_CLKGT0_CLR           0x0014
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_AUD_NOC_CFG_SHIFT                           0
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_AUD_NOC_DATA_SHIFT                          1
#define LPIS_CRG_CLKGT0_CLR_GT_PCLK_IPC_NS_SHIFT                               2
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_UART12_SHIFT                                3
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPISRT2SYS0NOC_NDB_SLV_SHIFT                4
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPCTRL2BROADCAST_NDB_SLV_SHIFT              7
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS_PROCM_SHIFT                            8
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_HPM_SHIFT                                   11
#define LPIS_CRG_CLKGT0_CLR_GT_PCLK_AUD_DJTAG_MST_SHIFT                        12
#define LPIS_CRG_CLKGT0_CLR_GT_PCLK_AUD_DJTAG_SHIFT                            13
#define LPIS_CRG_CLKGT0_CLR_GT_MCLK_OUT_SHIFT                                  14
#define LPIS_CRG_CLKGT0_CLR_GT_PCLK_CRG_AUDIO_SHIFT                            15
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_AUDIO_UART_LPIS_SHIFT                       16
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_OUT0_SHIFT                                  17
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS2SYS0NOC_NDB_SLV_SHIFT                  18
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS2LMS_I2S_SHIFT                          19
#define LPIS_CRG_CLKGT0_CLR_GT_PCLK_SPINLOCK_SHIFT                             20
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS_BUS_AUDIO_SHIFT                        21
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS2AUDIO_I2S_SHIFT                        22
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_LPIS_AUDIO_SHIFT                            23
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_DEBUG_APB_AUDIO_SHIFT                       24
#define LPIS_CRG_CLKGT0_CLR_GT_CLKIN_REF_AUDIO_SHIFT                           25
#define LPIS_CRG_CLKGT0_CLR_GT_CLK_PPLL3_AUDIO_SHIFT                           26
#define LPIS_CRG_CLKGT0_READ          0x0018
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CFG_SHIFT                          0
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_CFG_MASK                           0x00000001
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_DATA_SHIFT                         1
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUD_NOC_DATA_MASK                          0x00000002
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_IPC_NS_SHIFT                              2
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_IPC_NS_MASK                               0x00000004
#define LPIS_CRG_CLKGT0_READ_GT_CLK_UART12_SHIFT                               3
#define LPIS_CRG_CLKGT0_READ_GT_CLK_UART12_MASK                                0x00000008
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPISRT2SYS0NOC_NDB_SLV_SHIFT               4
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPISRT2SYS0NOC_NDB_SLV_MASK                0x00000010
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPCTRL2BROADCAST_NDB_SLV_SHIFT             7
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPCTRL2BROADCAST_NDB_SLV_MASK              0x00000080
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_PROCM_SHIFT                           8
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_PROCM_MASK                            0x00000100
#define LPIS_CRG_CLKGT0_READ_GT_CLK_HPM_SHIFT                                  11
#define LPIS_CRG_CLKGT0_READ_GT_CLK_HPM_MASK                                   0x00000800
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_AUD_DJTAG_MST_SHIFT                       12
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_AUD_DJTAG_MST_MASK                        0x00001000
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_AUD_DJTAG_SHIFT                           13
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_AUD_DJTAG_MASK                            0x00002000
#define LPIS_CRG_CLKGT0_READ_GT_MCLK_OUT_SHIFT                                 14
#define LPIS_CRG_CLKGT0_READ_GT_MCLK_OUT_MASK                                  0x00004000
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_CRG_AUDIO_SHIFT                           15
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_CRG_AUDIO_MASK                            0x00008000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUDIO_UART_LPIS_SHIFT                      16
#define LPIS_CRG_CLKGT0_READ_GT_CLK_AUDIO_UART_LPIS_MASK                       0x00010000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_OUT0_SHIFT                                 17
#define LPIS_CRG_CLKGT0_READ_GT_CLK_OUT0_MASK                                  0x00020000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2SYS0NOC_NDB_SLV_SHIFT                 18
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2SYS0NOC_NDB_SLV_MASK                  0x00040000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2LMS_I2S_SHIFT                         19
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2LMS_I2S_MASK                          0x00080000
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_SPINLOCK_SHIFT                            20
#define LPIS_CRG_CLKGT0_READ_GT_PCLK_SPINLOCK_MASK                             0x00100000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_BUS_AUDIO_SHIFT                       21
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_BUS_AUDIO_MASK                        0x00200000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2AUDIO_I2S_SHIFT                       22
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS2AUDIO_I2S_MASK                        0x00400000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_AUDIO_SHIFT                           23
#define LPIS_CRG_CLKGT0_READ_GT_CLK_LPIS_AUDIO_MASK                            0x00800000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_DEBUG_APB_AUDIO_SHIFT                      24
#define LPIS_CRG_CLKGT0_READ_GT_CLK_DEBUG_APB_AUDIO_MASK                       0x01000000
#define LPIS_CRG_CLKGT0_READ_GT_CLKIN_REF_AUDIO_SHIFT                          25
#define LPIS_CRG_CLKGT0_READ_GT_CLKIN_REF_AUDIO_MASK                           0x02000000
#define LPIS_CRG_CLKGT0_READ_GT_CLK_PPLL3_AUDIO_SHIFT                          26
#define LPIS_CRG_CLKGT0_READ_GT_CLK_PPLL3_AUDIO_MASK                           0x04000000
#define LPIS_CRG_CLKST0               0x001c
#define LPIS_CRG_CLKST0_ST_CLK_AUD_NOC_CFG_SHIFT                               0
#define LPIS_CRG_CLKST0_ST_CLK_AUD_NOC_CFG_MASK                                0x00000001
#define LPIS_CRG_CLKST0_ST_CLK_AUD_NOC_DATA_SHIFT                              1
#define LPIS_CRG_CLKST0_ST_CLK_AUD_NOC_DATA_MASK                               0x00000002
#define LPIS_CRG_CLKST0_ST_PCLK_IPC_NS_SHIFT                                   2
#define LPIS_CRG_CLKST0_ST_PCLK_IPC_NS_MASK                                    0x00000004
#define LPIS_CRG_CLKST0_ST_CLK_UART12_SHIFT                                    3
#define LPIS_CRG_CLKST0_ST_CLK_UART12_MASK                                     0x00000008
#define LPIS_CRG_CLKST0_ST_CLK_LPISRT2SYS0NOC_NDB_SLV_SHIFT                    4
#define LPIS_CRG_CLKST0_ST_CLK_LPISRT2SYS0NOC_NDB_SLV_MASK                     0x00000010
#define LPIS_CRG_CLKST0_ST_CLK_LPCTRL2BROADCAST_NDB_SLV_SHIFT                  7
#define LPIS_CRG_CLKST0_ST_CLK_LPCTRL2BROADCAST_NDB_SLV_MASK                   0x00000080
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_PROCM_SHIFT                                8
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_PROCM_MASK                                 0x00000100
#define LPIS_CRG_CLKST0_ST_CLK_HPM_SHIFT                                       11
#define LPIS_CRG_CLKST0_ST_CLK_HPM_MASK                                        0x00000800
#define LPIS_CRG_CLKST0_ST_PCLK_AUD_DJTAG_MST_SHIFT                            12
#define LPIS_CRG_CLKST0_ST_PCLK_AUD_DJTAG_MST_MASK                             0x00001000
#define LPIS_CRG_CLKST0_ST_PCLK_AUD_DJTAG_SHIFT                                13
#define LPIS_CRG_CLKST0_ST_PCLK_AUD_DJTAG_MASK                                 0x00002000
#define LPIS_CRG_CLKST0_ST_MCLK_OUT_SHIFT                                      14
#define LPIS_CRG_CLKST0_ST_MCLK_OUT_MASK                                       0x00004000
#define LPIS_CRG_CLKST0_ST_PCLK_CRG_AUDIO_SHIFT                                15
#define LPIS_CRG_CLKST0_ST_PCLK_CRG_AUDIO_MASK                                 0x00008000
#define LPIS_CRG_CLKST0_ST_CLK_AUDIO_UART_LPIS_SHIFT                           16
#define LPIS_CRG_CLKST0_ST_CLK_AUDIO_UART_LPIS_MASK                            0x00010000
#define LPIS_CRG_CLKST0_ST_CLK_OUT0_SHIFT                                      17
#define LPIS_CRG_CLKST0_ST_CLK_OUT0_MASK                                       0x00020000
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2SYS0NOC_NDB_SLV_SHIFT                      18
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2SYS0NOC_NDB_SLV_MASK                       0x00040000
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2LMS_I2S_SHIFT                              19
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2LMS_I2S_MASK                               0x00080000
#define LPIS_CRG_CLKST0_ST_PCLK_SPINLOCK_SHIFT                                 20
#define LPIS_CRG_CLKST0_ST_PCLK_SPINLOCK_MASK                                  0x00100000
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_BUS_AUDIO_SHIFT                            21
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_BUS_AUDIO_MASK                             0x00200000
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2AUDIO_I2S_SHIFT                            22
#define LPIS_CRG_CLKST0_ST_CLK_LPIS2AUDIO_I2S_MASK                             0x00400000
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_AUDIO_SHIFT                                23
#define LPIS_CRG_CLKST0_ST_CLK_LPIS_AUDIO_MASK                                 0x00800000
#define LPIS_CRG_CLKST0_ST_CLK_DEBUG_APB_AUDIO_SHIFT                           24
#define LPIS_CRG_CLKST0_ST_CLK_DEBUG_APB_AUDIO_MASK                            0x01000000
#define LPIS_CRG_CLKST0_ST_CLKIN_REF_AUDIO_SHIFT                               25
#define LPIS_CRG_CLKST0_ST_CLKIN_REF_AUDIO_MASK                                0x02000000
#define LPIS_CRG_CLKST0_ST_CLK_PPLL3_AUDIO_SHIFT                               26
#define LPIS_CRG_CLKST0_ST_CLK_PPLL3_AUDIO_MASK                                0x04000000
#define LPIS_CRG_CLKST0_ST_CLK_GPLL_SHIFT                                      31
#define LPIS_CRG_CLKST0_ST_CLK_GPLL_MASK                                       0x80000000
#define LPIS_CRG_RST0_SET             0x0020
#define LPIS_CRG_RST0_SET_IP_PRST_IPC_NS_N_SHIFT                               0
#define LPIS_CRG_RST0_SET_IP_RST_LPCTRL2BROADCAST_NDB_SLV_N_SHIFT              1
#define LPIS_CRG_RST0_SET_IP_RST_I2C29_N_SHIFT                                 2
#define LPIS_CRG_RST0_SET_IP_RST_I2C28_N_SHIFT                                 3
#define LPIS_CRG_RST0_SET_IP_RST_UART12_N_SHIFT                                4
#define LPIS_CRG_RST0_SET_IP_RST_LPIS_PROCM_N_SHIFT                            5
#define LPIS_CRG_RST0_SET_IP_PRST_I2C29_N_SHIFT                                6
#define LPIS_CRG_RST0_SET_IP_PRST_I2C28_N_SHIFT                                7
#define LPIS_CRG_RST0_SET_IP_RST_LPISRT2SYS0NOC_NDB_SLV_N_SHIFT                8
#define LPIS_CRG_RST0_SET_IP_RST_HPM_N_SHIFT                                   9
#define LPIS_CRG_RST0_SET_IP_RST_AUDIO_N_SHIFT                                 10
#define LPIS_CRG_RST0_SET_IP_RST_AUDIO_CRG_N_SHIFT                             11
#define LPIS_CRG_RST0_SET_IP_PRST_SPINLOCK_N_SHIFT                             12
#define LPIS_CRG_RST0_SET_IP_RST_LPIS2SYS0NOC_NDB_SLV_N_SHIFT                  13
#define LPIS_CRG_RST0_SET_IP_PRST_AUD_DJTAG_N_SHIFT                            14
#define LPIS_CRG_RST0_CLR             0x0024
#define LPIS_CRG_RST0_CLR_IP_PRST_IPC_NS_N_SHIFT                               0
#define LPIS_CRG_RST0_CLR_IP_RST_LPCTRL2BROADCAST_NDB_SLV_N_SHIFT              1
#define LPIS_CRG_RST0_CLR_IP_RST_I2C29_N_SHIFT                                 2
#define LPIS_CRG_RST0_CLR_IP_RST_I2C28_N_SHIFT                                 3
#define LPIS_CRG_RST0_CLR_IP_RST_UART12_N_SHIFT                                4
#define LPIS_CRG_RST0_CLR_IP_RST_LPIS_PROCM_N_SHIFT                            5
#define LPIS_CRG_RST0_CLR_IP_PRST_I2C29_N_SHIFT                                6
#define LPIS_CRG_RST0_CLR_IP_PRST_I2C28_N_SHIFT                                7
#define LPIS_CRG_RST0_CLR_IP_RST_LPISRT2SYS0NOC_NDB_SLV_N_SHIFT                8
#define LPIS_CRG_RST0_CLR_IP_RST_HPM_N_SHIFT                                   9
#define LPIS_CRG_RST0_CLR_IP_RST_AUDIO_N_SHIFT                                 10
#define LPIS_CRG_RST0_CLR_IP_RST_AUDIO_CRG_N_SHIFT                             11
#define LPIS_CRG_RST0_CLR_IP_PRST_SPINLOCK_N_SHIFT                             12
#define LPIS_CRG_RST0_CLR_IP_RST_LPIS2SYS0NOC_NDB_SLV_N_SHIFT                  13
#define LPIS_CRG_RST0_CLR_IP_PRST_AUD_DJTAG_N_SHIFT                            14
#define LPIS_CRG_RST0_READ            0x0028
#define LPIS_CRG_RST0_READ_IP_PRST_IPC_NS_N_SHIFT                              0
#define LPIS_CRG_RST0_READ_IP_PRST_IPC_NS_N_MASK                               0x00000001
#define LPIS_CRG_RST0_READ_IP_RST_LPCTRL2BROADCAST_NDB_SLV_N_SHIFT             1
#define LPIS_CRG_RST0_READ_IP_RST_LPCTRL2BROADCAST_NDB_SLV_N_MASK              0x00000002
#define LPIS_CRG_RST0_READ_IP_RST_I2C29_N_SHIFT                                2
#define LPIS_CRG_RST0_READ_IP_RST_I2C29_N_MASK                                 0x00000004
#define LPIS_CRG_RST0_READ_IP_RST_I2C28_N_SHIFT                                3
#define LPIS_CRG_RST0_READ_IP_RST_I2C28_N_MASK                                 0x00000008
#define LPIS_CRG_RST0_READ_IP_RST_UART12_N_SHIFT                               4
#define LPIS_CRG_RST0_READ_IP_RST_UART12_N_MASK                                0x00000010
#define LPIS_CRG_RST0_READ_IP_RST_LPIS_PROCM_N_SHIFT                           5
#define LPIS_CRG_RST0_READ_IP_RST_LPIS_PROCM_N_MASK                            0x00000020
#define LPIS_CRG_RST0_READ_IP_PRST_I2C29_N_SHIFT                               6
#define LPIS_CRG_RST0_READ_IP_PRST_I2C29_N_MASK                                0x00000040
#define LPIS_CRG_RST0_READ_IP_PRST_I2C28_N_SHIFT                               7
#define LPIS_CRG_RST0_READ_IP_PRST_I2C28_N_MASK                                0x00000080
#define LPIS_CRG_RST0_READ_IP_RST_LPISRT2SYS0NOC_NDB_SLV_N_SHIFT               8
#define LPIS_CRG_RST0_READ_IP_RST_LPISRT2SYS0NOC_NDB_SLV_N_MASK                0x00000100
#define LPIS_CRG_RST0_READ_IP_RST_HPM_N_SHIFT                                  9
#define LPIS_CRG_RST0_READ_IP_RST_HPM_N_MASK                                   0x00000200
#define LPIS_CRG_RST0_READ_IP_RST_AUDIO_N_SHIFT                                10
#define LPIS_CRG_RST0_READ_IP_RST_AUDIO_N_MASK                                 0x00000400
#define LPIS_CRG_RST0_READ_IP_RST_AUDIO_CRG_N_SHIFT                            11
#define LPIS_CRG_RST0_READ_IP_RST_AUDIO_CRG_N_MASK                             0x00000800
#define LPIS_CRG_RST0_READ_IP_PRST_SPINLOCK_N_SHIFT                            12
#define LPIS_CRG_RST0_READ_IP_PRST_SPINLOCK_N_MASK                             0x00001000
#define LPIS_CRG_RST0_READ_IP_RST_LPIS2SYS0NOC_NDB_SLV_N_SHIFT                 13
#define LPIS_CRG_RST0_READ_IP_RST_LPIS2SYS0NOC_NDB_SLV_N_MASK                  0x00002000
#define LPIS_CRG_RST0_READ_IP_PRST_AUD_DJTAG_N_SHIFT                           14
#define LPIS_CRG_RST0_READ_IP_PRST_AUD_DJTAG_N_MASK                            0x00004000
#define LPIS_CRG_CLKGT1_SET           0x0030
#define LPIS_CRG_CLKGT1_SET_GT_CLK_I2C28_VOTE_SHIFT                            0
#define LPIS_CRG_CLKGT1_SET_GT_CLK_I2C29_VOTE_SHIFT                            3
#define LPIS_CRG_CLKGT1_SET_GT_PCLK_I2C28_VOTE_SHIFT                           6
#define LPIS_CRG_CLKGT1_SET_GT_PCLK_I2C29_VOTE_SHIFT                           9
#define LPIS_CRG_CLKGT1_CLR           0x0034
#define LPIS_CRG_CLKGT1_CLR_GT_CLK_I2C28_VOTE_SHIFT                            0
#define LPIS_CRG_CLKGT1_CLR_GT_CLK_I2C29_VOTE_SHIFT                            3
#define LPIS_CRG_CLKGT1_CLR_GT_PCLK_I2C28_VOTE_SHIFT                           6
#define LPIS_CRG_CLKGT1_CLR_GT_PCLK_I2C29_VOTE_SHIFT                           9
#define LPIS_CRG_CLKGT1_READ          0x0038
#define LPIS_CRG_CLKGT1_READ_GT_CLK_I2C28_VOTE_SHIFT                           0
#define LPIS_CRG_CLKGT1_READ_GT_CLK_I2C28_VOTE_MASK                            0x00000007
#define LPIS_CRG_CLKGT1_READ_GT_CLK_I2C29_VOTE_SHIFT                           3
#define LPIS_CRG_CLKGT1_READ_GT_CLK_I2C29_VOTE_MASK                            0x00000038
#define LPIS_CRG_CLKGT1_READ_GT_PCLK_I2C28_VOTE_SHIFT                          6
#define LPIS_CRG_CLKGT1_READ_GT_PCLK_I2C28_VOTE_MASK                           0x000001c0
#define LPIS_CRG_CLKGT1_READ_GT_PCLK_I2C29_VOTE_SHIFT                          9
#define LPIS_CRG_CLKGT1_READ_GT_PCLK_I2C29_VOTE_MASK                           0x00000e00
#define LPIS_CRG_CLKST1               0x003c
#define LPIS_CRG_CLKST1_ST_CLK_I2C28_SHIFT                                     0
#define LPIS_CRG_CLKST1_ST_CLK_I2C28_MASK                                      0x00000001
#define LPIS_CRG_CLKST1_ST_CLK_I2C29_SHIFT                                     3
#define LPIS_CRG_CLKST1_ST_CLK_I2C29_MASK                                      0x00000008
#define LPIS_CRG_CLKST1_ST_PCLK_I2C28_SHIFT                                    6
#define LPIS_CRG_CLKST1_ST_PCLK_I2C28_MASK                                     0x00000040
#define LPIS_CRG_CLKST1_ST_PCLK_I2C29_SHIFT                                    9
#define LPIS_CRG_CLKST1_ST_PCLK_I2C29_MASK                                     0x00000200
#define LPIS_CRG_CLKDIV0              0x0080
#define LPIS_CRG_CLKDIV0_SC_GT_CLK_LPIS_AUDIO_SHIFT                            7
#define LPIS_CRG_CLKDIV0_SC_GT_CLK_LPIS_AUDIO_MASK                             0x00000080
#define LPIS_CRG_CLKDIV0_DIV_CLK_LPIS_AUDIO_SHIFT                              8
#define LPIS_CRG_CLKDIV0_DIV_CLK_LPIS_AUDIO_MASK                               0x00003f00
#define LPIS_CRG_CLKDIV1              0x0084
#define LPIS_CRG_CLKDIV1_SC_GT_CLK_OUT_DIV_SHIFT                               0
#define LPIS_CRG_CLKDIV1_SC_GT_CLK_OUT_DIV_MASK                                0x00000001
#define LPIS_CRG_CLKDIV1_DIV_CLK_OUT_SHIFT                                     1
#define LPIS_CRG_CLKDIV1_DIV_CLK_OUT_MASK                                      0x00000006
#define LPIS_CRG_CLKDIV1_SC_GT_CLK_UART12_SHIFT                                7
#define LPIS_CRG_CLKDIV1_SC_GT_CLK_UART12_MASK                                 0x00000080
#define LPIS_CRG_CLKDIV1_DIV_CLK_UART12_SHIFT                                  8
#define LPIS_CRG_CLKDIV1_DIV_CLK_UART12_MASK                                   0x00003f00
#define LPIS_CRG_CLKDIV2              0x0088
#define LPIS_CRG_CLKDIV2_SC_GT_CLK_LPIS_PROCM_SHIFT                            0
#define LPIS_CRG_CLKDIV2_SC_GT_CLK_LPIS_PROCM_MASK                             0x00000001
#define LPIS_CRG_CLKDIV2_DIV_CLK_LPIS_PROCM_SHIFT                              1
#define LPIS_CRG_CLKDIV2_DIV_CLK_LPIS_PROCM_MASK                               0x0000007e
#define LPIS_CRG_CLKDIV2_SC_GT_CLK_LPIS2AUDIO_I2S_SHIFT                        7
#define LPIS_CRG_CLKDIV2_SC_GT_CLK_LPIS2AUDIO_I2S_MASK                         0x00000080
#define LPIS_CRG_CLKDIV2_DIV_CLK_LPIS2AUDIO_I2S_SHIFT                          8
#define LPIS_CRG_CLKDIV2_DIV_CLK_LPIS2AUDIO_I2S_MASK                           0x00003f00
#define LPIS_CRG_CLKDIV3              0x008c
#define LPIS_CRG_CLKDIV3_SC_GT_CLK_I2C_VOTE_SHIFT                              0
#define LPIS_CRG_CLKDIV3_SC_GT_CLK_I2C_VOTE_MASK                               0x00000007
#define LPIS_CRG_CLKDIV3_DIV_CLK_I2C_SHIFT                                     3
#define LPIS_CRG_CLKDIV3_DIV_CLK_I2C_MASK                                      0x000001f8
#define LPIS_CRG_PERISTAT0            0x0100
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_UART12_SHIFT                           0
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_UART12_MASK                            0x00000001
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_I2C28_SHIFT                            1
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_I2C28_MASK                             0x00000002
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_AUDIO_SHIFT                       2
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_AUDIO_MASK                        0x00000004
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_LPIS_BUS_GPLL_DIV_SHIFT               4
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_LPIS_BUS_GPLL_DIV_MASK                0x00000010
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_LPIS_BUS_LPPLL_DIV_SHIFT              5
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_LPIS_BUS_LPPLL_DIV_MASK               0x00000020
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_BUS_GPLL_DIV_SHIFT                6
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_BUS_GPLL_DIV_MASK                 0x00000040
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_BUS_LPPLL_DIV_SHIFT               7
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_BUS_LPPLL_DIV_MASK                0x00000080
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_XRSE_AO_SHIFT                          8
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_XRSE_AO_MASK                           0x00000100
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPCTRL_GPLL_DIV_SHIFT                  9
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPCTRL_GPLL_DIV_MASK                   0x00000200
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPCTRL_LPPLL_DIV_SHIFT                 10
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPCTRL_LPPLL_DIV_MASK                  0x00000400
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_BISR_SHIFT                             11
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_BISR_MASK                              0x00000800
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_PPLL1_SH_SHIFT                         12
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_PPLL1_SH_MASK                          0x00001000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_AO_APB_SHIFT                     13
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_AO_APB_MASK                      0x00002000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_XRSE_GPLL_DIV_SHIFT                    14
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_XRSE_GPLL_DIV_MASK                     0x00004000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_GPLL_SH_SHIFT                          15
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_GPLL_SH_MASK                           0x00008000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPPLL_SH_SHIFT                         16
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPPLL_SH_MASK                          0x00010000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS2AUDIO_I2S_SHIFT                   17
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS2AUDIO_I2S_MASK                    0x00020000
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_CRG_LPCTRL_GPLL_DIV_SHIFT             18
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_CRG_LPCTRL_GPLL_DIV_MASK              0x00040000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_IP_LMS_SHIFT                           19
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_IP_LMS_MASK                            0x00080000
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_CRG_LPCTRL_LPPLL_DIV_SHIFT            20
#define LPIS_CRG_PERISTAT0_DIV_DONE_PCLK_CRG_LPCTRL_LPPLL_DIV_MASK             0x00100000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_AO_ATB_SHIFT                     21
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_AO_ATB_MASK                      0x00200000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_HSS1_LPPLL_DIV_SHIFT                   22
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_HSS1_LPPLL_DIV_MASK                    0x00400000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_HSS1_GPLL_DIV_SHIFT                    23
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_HSS1_GPLL_DIV_MASK                     0x00800000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_STM_IPTEST_XRSE_SHIFT                  24
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_STM_IPTEST_XRSE_MASK                   0x01000000
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_PROCM_SHIFT                       25
#define LPIS_CRG_PERISTAT0_DIV_DONE_CLK_LPIS_PROCM_MASK                        0x02000000
#define LPIS_CRG_CLKSEL0              0x0150
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS_AUDIO_SW_SHIFT                           0
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS_AUDIO_SW_MASK                            0x00000003
#define LPIS_CRG_CLKSEL0_SEL_CLK_UART_SW_SHIFT                                 2
#define LPIS_CRG_CLKSEL0_SEL_CLK_UART_SW_MASK                                  0x00000004
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS2AUDIO_I2S_SHIFT                          3
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS2AUDIO_I2S_MASK                           0x00000018
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS_IP_SW_SHIFT                              5
#define LPIS_CRG_CLKSEL0_SEL_CLK_LPIS_IP_SW_MASK                               0x00000060
#define LPIS_CRG_CLKSEL0_SEL_CLK_OUT_SHIFT                                     7
#define LPIS_CRG_CLKSEL0_SEL_CLK_OUT_MASK                                      0x00000180
#define LPIS_CRG_PERISTAT1            0x0160
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_IP_SW_SHIFT                         0
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_IP_SW_MASK                          0x00000007
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_UART_SW_SHIFT                            3
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_UART_SW_MASK                             0x00000018
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_AUDIO_SW_SHIFT                      5
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_AUDIO_SW_MASK                       0x000000e0
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_XRSE_AO_SHIFT                            8
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_XRSE_AO_MASK                             0x00000300
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_DEBUG_AO_APB_SHIFT                       10
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_DEBUG_AO_APB_MASK                        0x00001c00
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_BISR_SW_SHIFT                            13
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_BISR_SW_MASK                             0x0000e000
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPCTRL_SHIFT                             16
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPCTRL_MASK                              0x00070000
#define LPIS_CRG_PERISTAT1_SW_ACK_PCLK_LPIS_BUS_SHIFT                          19
#define LPIS_CRG_PERISTAT1_SW_ACK_PCLK_LPIS_BUS_MASK                           0x00380000
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_BUS_SHIFT                           22
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_LPIS_BUS_MASK                            0x01c00000
#define LPIS_CRG_PERISTAT1_SW_ACK_PCLK_CRG_LPCTRL_SHIFT                        25
#define LPIS_CRG_PERISTAT1_SW_ACK_PCLK_CRG_LPCTRL_MASK                         0x0e000000
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_XRSE_SHIFT                               28
#define LPIS_CRG_PERISTAT1_SW_ACK_CLK_XRSE_MASK                                0x30000000
#define LPIS_CRG_PERISTAT2            0x0164
#define LPIS_CRG_PERISTAT2_SW_ACK_CLK_HSS1_SHIFT                               0
#define LPIS_CRG_PERISTAT2_SW_ACK_CLK_HSS1_MASK                                0x00000007
#define LPIS_CRG_PERISTAT3            0x0180
#define LPIS_CRG_PERISTAT3_LPCTRL_BUS_IDLE_STATE_SHIFT                         0
#define LPIS_CRG_PERISTAT3_LPCTRL_BUS_IDLE_STATE_MASK                          0x00000001
#define LPIS_CRG_PERISTAT3_LPIS_BUS_IDLE_STATE_SHIFT                           1
#define LPIS_CRG_PERISTAT3_LPIS_BUS_IDLE_STATE_MASK                            0x00000002
#define LPIS_CRG_PERISTAT3_AUD_BUS_DATA_IDLE_STATE_SHIFT                       2
#define LPIS_CRG_PERISTAT3_AUD_BUS_DATA_IDLE_STATE_MASK                        0x00000004
#define LPIS_CRG_PERISTAT3_AUD_BUS_CFG_IDLE_STATE_SHIFT                        3
#define LPIS_CRG_PERISTAT3_AUD_BUS_CFG_IDLE_STATE_MASK                         0x00000008
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_SPI15_DMA_SHIFT                      4
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_SPI15_DMA_MASK                       0x00000010
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_SPI16_DMA_SHIFT                      6
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_SPI16_DMA_MASK                       0x00000040
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_DMA_SHIFT                            7
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_LPIS_DMA_MASK                             0x00000080
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_DEBUG_SYS_SHIFT                           8
#define LPIS_CRG_PERISTAT3_IDLE_FLAG_DEBUG_SYS_MASK                            0x00000100
#define LPIS_CRG_AUTOFSCTRL0          0x0184
#define LPIS_CRG_AUTOFSCTRL0_AUTOFS_BYPASS_LPIS_BUS_SHIFT                      0
#define LPIS_CRG_AUTOFSCTRL0_AUTOFS_BYPASS_LPIS_BUS_MASK                       0x0000ffff
#define LPIS_CRG_PERISTAT4            0x0188
#define LPIS_CRG_PERISTAT4_LPIS_BUS_TGT_NO_PENDING_TRANS_SHIFT                 0
#define LPIS_CRG_PERISTAT4_LPIS_BUS_TGT_NO_PENDING_TRANS_MASK                  0x0000ffff
#define LPIS_CRG_PERISTAT5            0x018c
#define LPIS_CRG_AUTOFSCTRL1          0x0190
#define LPIS_CRG_AUTOFSCTRL1_AUTOFS_BYPASS_LPCTRL_BUS_SHIFT                    0
#define LPIS_CRG_AUTOFSCTRL1_AUTOFS_BYPASS_LPCTRL_BUS_MASK                     0x0000ffff
#define LPIS_CRG_PERISTAT6            0x0c00
#define LPIS_CRG_PERICTRL0            0x0c04
#define LPIS_CRG_CLKGT6_SET           0x1000
#define LPIS_CRG_CLKGT6_SET_GT_PCLK_LPIS_BUS_SHIFT                             0
#define LPIS_CRG_CLKGT6_CLR           0x1004
#define LPIS_CRG_CLKGT6_CLR_GT_PCLK_LPIS_BUS_SHIFT                             0
#define LPIS_CRG_CLKGT6_READ          0x1008
#define LPIS_CRG_CLKGT6_READ_GT_PCLK_LPIS_BUS_SHIFT                            0
#define LPIS_CRG_CLKGT6_READ_GT_PCLK_LPIS_BUS_MASK                             0x00000001
#define LPIS_CRG_CLKST6               0x100c
#define LPIS_CRG_CLKST6_ST_PCLK_LPIS_BUS_SHIFT                                 0
#define LPIS_CRG_CLKST6_ST_PCLK_LPIS_BUS_MASK                                  0x00000001
#define LPIS_CRG_RST5_SET             0x1010
#define LPIS_CRG_RST5_SET_IP_PRST_LPIS_BUS_N_SHIFT                             0
#define LPIS_CRG_RST5_CLR             0x1014
#define LPIS_CRG_RST5_CLR_IP_PRST_LPIS_BUS_N_SHIFT                             0
#define LPIS_CRG_RST5_READ            0x1018
#define LPIS_CRG_RST5_READ_IP_PRST_LPIS_BUS_N_SHIFT                            0
#define LPIS_CRG_RST5_READ_IP_PRST_LPIS_BUS_N_MASK                             0x00000001
#define LPIS_CRG_PERISTAT10           0x1c00
#define LPIS_CRG_PERICTRL6            0x1c04
#define LPIS_CRG_CLKGT10_SET          0x2000
#define LPIS_CRG_CLKGT10_SET_GT_CLK_BUS_REF_SHIFT                              0
#define LPIS_CRG_CLKGT10_SET_GT_CLKIN_REF_PERI_SHIFT                           1
#define LPIS_CRG_CLKGT10_SET_GT_PCLK_ACTRL_SHIFT                               3
#define LPIS_CRG_CLKGT10_CLR          0x2004
#define LPIS_CRG_CLKGT10_CLR_GT_CLK_BUS_REF_SHIFT                              0
#define LPIS_CRG_CLKGT10_CLR_GT_CLKIN_REF_PERI_SHIFT                           1
#define LPIS_CRG_CLKGT10_CLR_GT_PCLK_ACTRL_SHIFT                               3
#define LPIS_CRG_CLKGT10_READ         0x2008
#define LPIS_CRG_CLKGT10_READ_GT_CLK_BUS_REF_SHIFT                             0
#define LPIS_CRG_CLKGT10_READ_GT_CLK_BUS_REF_MASK                              0x00000001
#define LPIS_CRG_CLKGT10_READ_GT_CLKIN_REF_PERI_SHIFT                          1
#define LPIS_CRG_CLKGT10_READ_GT_CLKIN_REF_PERI_MASK                           0x00000002
#define LPIS_CRG_CLKGT10_READ_GT_PCLK_ACTRL_SHIFT                              3
#define LPIS_CRG_CLKGT10_READ_GT_PCLK_ACTRL_MASK                               0x00000008
#define LPIS_CRG_CLKST10              0x200c
#define LPIS_CRG_CLKST10_ST_CLK_BUS_REF_SHIFT                                  0
#define LPIS_CRG_CLKST10_ST_CLK_BUS_REF_MASK                                   0x00000001
#define LPIS_CRG_CLKST10_ST_CLKIN_REF_PERI_SHIFT                               1
#define LPIS_CRG_CLKST10_ST_CLKIN_REF_PERI_MASK                                0x00000002
#define LPIS_CRG_CLKST10_ST_PCLK_ACTRL_SHIFT                                   3
#define LPIS_CRG_CLKST10_ST_PCLK_ACTRL_MASK                                    0x00000008
#define LPIS_CRG_RST10_SET            0x2010
#define LPIS_CRG_RST10_SET_IP_PRST_ACTRL_N_SHIFT                               0
#define LPIS_CRG_RST10_CLR            0x2014
#define LPIS_CRG_RST10_CLR_IP_PRST_ACTRL_N_SHIFT                               0
#define LPIS_CRG_RST10_READ           0x2018
#define LPIS_CRG_RST10_READ_IP_PRST_ACTRL_N_SHIFT                              0
#define LPIS_CRG_RST10_READ_IP_PRST_ACTRL_N_MASK                               0x00000001
#define LPIS_CRG_CLKDIV10             0x2100
#define LPIS_CRG_CLKDIV10_SC_GT_PCLK_LPIS_BUS_GPLL_DIV_SHIFT                   0
#define LPIS_CRG_CLKDIV10_SC_GT_PCLK_LPIS_BUS_GPLL_DIV_MASK                    0x00000001
#define LPIS_CRG_CLKDIV10_DIV_PCLK_LPIS_BUS_GPLL_SHIFT                         1
#define LPIS_CRG_CLKDIV10_DIV_PCLK_LPIS_BUS_GPLL_MASK                          0x0000007e
#define LPIS_CRG_CLKDIV10_SC_GT_PCLK_LPIS_BUS_LPPLL_DIV_SHIFT                  7
#define LPIS_CRG_CLKDIV10_SC_GT_PCLK_LPIS_BUS_LPPLL_DIV_MASK                   0x00000080
#define LPIS_CRG_CLKDIV10_DIV_PCLK_LPIS_BUS_LPPLL_SHIFT                        8
#define LPIS_CRG_CLKDIV10_DIV_PCLK_LPIS_BUS_LPPLL_MASK                         0x00003f00
#define LPIS_CRG_CLKDIV11             0x2104
#define LPIS_CRG_CLKDIV11_SC_GT_CLK_LPIS_BUS_GPLL_DIV_SHIFT                    0
#define LPIS_CRG_CLKDIV11_SC_GT_CLK_LPIS_BUS_GPLL_DIV_MASK                     0x00000001
#define LPIS_CRG_CLKDIV11_DIV_CLK_LPIS_BUS_GPLL_SHIFT                          1
#define LPIS_CRG_CLKDIV11_DIV_CLK_LPIS_BUS_GPLL_MASK                           0x0000007e
#define LPIS_CRG_CLKDIV11_SC_GT_CLK_LPIS_BUS_LPPLL_DIV_SHIFT                   7
#define LPIS_CRG_CLKDIV11_SC_GT_CLK_LPIS_BUS_LPPLL_DIV_MASK                    0x00000080
#define LPIS_CRG_CLKDIV11_DIV_CLK_LPIS_BUS_LPPLL_SHIFT                         8
#define LPIS_CRG_CLKDIV11_DIV_CLK_LPIS_BUS_LPPLL_MASK                          0x00003f00
#define LPIS_CRG_CLKDIV12             0x2108
#define LPIS_CRG_CLKDIV12_SC_GT_CLK_IP_LMS_SHIFT                               0
#define LPIS_CRG_CLKDIV12_SC_GT_CLK_IP_LMS_MASK                                0x00000001
#define LPIS_CRG_CLKDIV12_DIV_CLK_IP_LMS_SHIFT                                 1
#define LPIS_CRG_CLKDIV12_DIV_CLK_IP_LMS_MASK                                  0x0000007e
#define LPIS_CRG_CLKDIV13             0x210c
#define LPIS_CRG_CLKDIV13_SC_GT_PCLK_CRG_LPCTRL_GPLL_DIV_SHIFT                 0
#define LPIS_CRG_CLKDIV13_SC_GT_PCLK_CRG_LPCTRL_GPLL_DIV_MASK                  0x00000001
#define LPIS_CRG_CLKDIV13_DIV_PCLK_CRG_LPCTRL_GPLL_SHIFT                       1
#define LPIS_CRG_CLKDIV13_DIV_PCLK_CRG_LPCTRL_GPLL_MASK                        0x0000007e
#define LPIS_CRG_CLKDIV13_SC_GT_PCLK_CRG_LPCTRL_LPPLL_DIV_SHIFT                7
#define LPIS_CRG_CLKDIV13_SC_GT_PCLK_CRG_LPCTRL_LPPLL_DIV_MASK                 0x00000080
#define LPIS_CRG_CLKDIV13_DIV_PCLK_CRG_LPCTRL_LPPLL_SHIFT                      8
#define LPIS_CRG_CLKDIV13_DIV_PCLK_CRG_LPCTRL_LPPLL_MASK                       0x00003f00
#define LPIS_CRG_CLKDIV14             0x2110
#define LPIS_CRG_CLKDIV14_SC_GT_CLK_BUS_REF_SHIFT                              0
#define LPIS_CRG_CLKDIV14_SC_GT_CLK_BUS_REF_MASK                               0x00000001
#define LPIS_CRG_CLKDIV14_DIV_CLK_BUS_REF_SHIFT                                1
#define LPIS_CRG_CLKDIV14_DIV_CLK_BUS_REF_MASK                                 0x00001ffe
#define LPIS_CRG_CLKDIV15             0x2114
#define LPIS_CRG_CLKDIV15_SC_GT_CLK_BUS_REF_H_SHIFT                            0
#define LPIS_CRG_CLKDIV15_SC_GT_CLK_BUS_REF_H_MASK                             0x00000001
#define LPIS_CRG_CLKDIV15_DIV_CLK_BUS_REF_H_SHIFT                              1
#define LPIS_CRG_CLKDIV15_DIV_CLK_BUS_REF_H_MASK                               0x00000006
#define LPIS_CRG_CLKSEL10             0x2200
#define LPIS_CRG_CLKSEL10_SEL_PCLK_LPIS_BUS_SHIFT                              0
#define LPIS_CRG_CLKSEL10_SEL_PCLK_LPIS_BUS_MASK                               0x00000003
#define LPIS_CRG_CLKSEL10_SEL_PCLK_CRG_LPCTRL_SHIFT                            2
#define LPIS_CRG_CLKSEL10_SEL_PCLK_CRG_LPCTRL_MASK                             0x0000000c
#define LPIS_CRG_CLKSEL10_SEL_CLK_BUS_REF_SHIFT                                4
#define LPIS_CRG_CLKSEL10_SEL_CLK_BUS_REF_MASK                                 0x00000010
#define LPIS_CRG_CLKSEL10_SEL_CLK_BUS_REF_PRE_SHIFT                            5
#define LPIS_CRG_CLKSEL10_SEL_CLK_BUS_REF_PRE_MASK                             0x00000020
#define LPIS_CRG_PERISTAT15           0x2c00
#define LPIS_CRG_PERICTRL10           0x2c04
#define LPIS_CRG_CLKGT16_SET          0x3000
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LMS_LPISBUS_SHIFT                          0
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPIS_DCDR_LPISBUS_SHIFT                    1
#define LPIS_CRG_CLKGT16_SET_GT_CLK_MFW_DCDR_LPISBUS_SHIFT                     2
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPCTRL_LPISBUS_SHIFT                       3
#define LPIS_CRG_CLKGT16_SET_GT_CLK_XRSE_AO_STM_MON_SHIFT                      4
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_XRSE_AO_STM_SHIFT                         5
#define LPIS_CRG_CLKGT16_SET_GT_CLK_PERI2LPIS_DBG_ATB_SHIFT                    6
#define LPIS_CRG_CLKGT16_SET_GT_CLK_PERI2LPIS_DBG_APB_SHIFT                    7
#define LPIS_CRG_CLKGT16_SET_GT_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_SHIFT           8
#define LPIS_CRG_CLKGT16_SET_GT_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_SHIFT          9
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPIS_BUS_DEBUG_AO_SHIFT                    10
#define LPIS_CRG_CLKGT16_SET_GT_CLK_DEBUG_AO_ATB_SHIFT                         11
#define LPIS_CRG_CLKGT16_SET_GT_CLK_STM_IPTEST_XRSE_SHIFT                      12
#define LPIS_CRG_CLKGT16_SET_GT_CLK_PPLL1_SH_SHIFT                             13
#define LPIS_CRG_CLKGT16_SET_GT_CLK_HSS1_SHIFT                                 14
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_CRG_LPIS2HSS1_SHIFT                       15
#define LPIS_CRG_CLKGT16_SET_GT_CLK_XRSE_SHIFT                                 16
#define LPIS_CRG_CLKGT16_SET_GT_CLK_DEBUG_AUTH_XRSE_SHIFT                      17
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_XRSE_AO_XRSE_SHIFT                        18
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_CRG_LPIS2PERI_SHIFT                       19
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_CRG_LPCTRL_SHIFT                          20
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_CRG_SENHUB_SHIFT                          21
#define LPIS_CRG_CLKGT16_SET_GT_CLK_IP_LMS_SHIFT                               22
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_LPIS_DMA_SHIFT                            23
#define LPIS_CRG_CLKGT16_SET_GT_PCLK_IPC_S_SHIFT                               24
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPIS_BUS_SH_SHIFT                          25
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPIS_BUS_SHIFT                             26
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPPLL_SH_SHIFT                             27
#define LPIS_CRG_CLKGT16_SET_GT_CLK_GPLL_SH_SHIFT                              28
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPIS_DMA_SHIFT                             29
#define LPIS_CRG_CLKGT16_SET_GT_CLK_BISR_SHIFT                                 30
#define LPIS_CRG_CLKGT16_SET_GT_CLK_LPCTRL_SHIFT                               31
#define LPIS_CRG_CLKGT16_CLR          0x3004
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LMS_LPISBUS_SHIFT                          0
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPIS_DCDR_LPISBUS_SHIFT                    1
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_MFW_DCDR_LPISBUS_SHIFT                     2
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPCTRL_LPISBUS_SHIFT                       3
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_XRSE_AO_STM_MON_SHIFT                      4
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_XRSE_AO_STM_SHIFT                         5
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_PERI2LPIS_DBG_ATB_SHIFT                    6
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_PERI2LPIS_DBG_APB_SHIFT                    7
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_SHIFT           8
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_SHIFT          9
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPIS_BUS_DEBUG_AO_SHIFT                    10
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_DEBUG_AO_ATB_SHIFT                         11
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_STM_IPTEST_XRSE_SHIFT                      12
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_PPLL1_SH_SHIFT                             13
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_HSS1_SHIFT                                 14
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_CRG_LPIS2HSS1_SHIFT                       15
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_XRSE_SHIFT                                 16
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_DEBUG_AUTH_XRSE_SHIFT                      17
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_XRSE_AO_XRSE_SHIFT                        18
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_CRG_LPIS2PERI_SHIFT                       19
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_CRG_LPCTRL_SHIFT                          20
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_CRG_SENHUB_SHIFT                          21
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_IP_LMS_SHIFT                               22
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_LPIS_DMA_SHIFT                            23
#define LPIS_CRG_CLKGT16_CLR_GT_PCLK_IPC_S_SHIFT                               24
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPIS_BUS_SH_SHIFT                          25
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPIS_BUS_SHIFT                             26
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPPLL_SH_SHIFT                             27
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_GPLL_SH_SHIFT                              28
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPIS_DMA_SHIFT                             29
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_BISR_SHIFT                                 30
#define LPIS_CRG_CLKGT16_CLR_GT_CLK_LPCTRL_SHIFT                               31
#define LPIS_CRG_CLKGT16_READ         0x3008
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LMS_LPISBUS_SHIFT                         0
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LMS_LPISBUS_MASK                          0x00000001
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_DCDR_LPISBUS_SHIFT                   1
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_DCDR_LPISBUS_MASK                    0x00000002
#define LPIS_CRG_CLKGT16_READ_GT_CLK_MFW_DCDR_LPISBUS_SHIFT                    2
#define LPIS_CRG_CLKGT16_READ_GT_CLK_MFW_DCDR_LPISBUS_MASK                     0x00000004
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPCTRL_LPISBUS_SHIFT                      3
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPCTRL_LPISBUS_MASK                       0x00000008
#define LPIS_CRG_CLKGT16_READ_GT_CLK_XRSE_AO_STM_MON_SHIFT                     4
#define LPIS_CRG_CLKGT16_READ_GT_CLK_XRSE_AO_STM_MON_MASK                      0x00000010
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_XRSE_AO_STM_SHIFT                        5
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_XRSE_AO_STM_MASK                         0x00000020
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PERI2LPIS_DBG_ATB_SHIFT                   6
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PERI2LPIS_DBG_ATB_MASK                    0x00000040
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PERI2LPIS_DBG_APB_SHIFT                   7
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PERI2LPIS_DBG_APB_MASK                    0x00000080
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_SHIFT          8
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_MASK           0x00000100
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_SHIFT         9
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_MASK          0x00000200
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_DEBUG_AO_SHIFT                   10
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_DEBUG_AO_MASK                    0x00000400
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DEBUG_AO_ATB_SHIFT                        11
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DEBUG_AO_ATB_MASK                         0x00000800
#define LPIS_CRG_CLKGT16_READ_GT_CLK_STM_IPTEST_XRSE_SHIFT                     12
#define LPIS_CRG_CLKGT16_READ_GT_CLK_STM_IPTEST_XRSE_MASK                      0x00001000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PPLL1_SH_SHIFT                            13
#define LPIS_CRG_CLKGT16_READ_GT_CLK_PPLL1_SH_MASK                             0x00002000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_HSS1_SHIFT                                14
#define LPIS_CRG_CLKGT16_READ_GT_CLK_HSS1_MASK                                 0x00004000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPIS2HSS1_SHIFT                      15
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPIS2HSS1_MASK                       0x00008000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_XRSE_SHIFT                                16
#define LPIS_CRG_CLKGT16_READ_GT_CLK_XRSE_MASK                                 0x00010000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DEBUG_AUTH_XRSE_SHIFT                     17
#define LPIS_CRG_CLKGT16_READ_GT_CLK_DEBUG_AUTH_XRSE_MASK                      0x00020000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_XRSE_AO_XRSE_SHIFT                       18
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_XRSE_AO_XRSE_MASK                        0x00040000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPIS2PERI_SHIFT                      19
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPIS2PERI_MASK                       0x00080000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPCTRL_SHIFT                         20
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_LPCTRL_MASK                          0x00100000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_SENHUB_SHIFT                         21
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_CRG_SENHUB_MASK                          0x00200000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_IP_LMS_SHIFT                              22
#define LPIS_CRG_CLKGT16_READ_GT_CLK_IP_LMS_MASK                               0x00400000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_LPIS_DMA_SHIFT                           23
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_LPIS_DMA_MASK                            0x00800000
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_IPC_S_SHIFT                              24
#define LPIS_CRG_CLKGT16_READ_GT_PCLK_IPC_S_MASK                               0x01000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_SH_SHIFT                         25
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_SH_MASK                          0x02000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_SHIFT                            26
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_BUS_MASK                             0x04000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPPLL_SH_SHIFT                            27
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPPLL_SH_MASK                             0x08000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_GPLL_SH_SHIFT                             28
#define LPIS_CRG_CLKGT16_READ_GT_CLK_GPLL_SH_MASK                              0x10000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_DMA_SHIFT                            29
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPIS_DMA_MASK                             0x20000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_BISR_SHIFT                                30
#define LPIS_CRG_CLKGT16_READ_GT_CLK_BISR_MASK                                 0x40000000
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPCTRL_SHIFT                              31
#define LPIS_CRG_CLKGT16_READ_GT_CLK_LPCTRL_MASK                               0x80000000
#define LPIS_CRG_CLKST16              0x300c
#define LPIS_CRG_CLKST16_ST_CLK_LMS_LPISBUS_SHIFT                              0
#define LPIS_CRG_CLKST16_ST_CLK_LMS_LPISBUS_MASK                               0x00000001
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_DCDR_LPISBUS_SHIFT                        1
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_DCDR_LPISBUS_MASK                         0x00000002
#define LPIS_CRG_CLKST16_ST_CLK_MFW_DCDR_LPISBUS_SHIFT                         2
#define LPIS_CRG_CLKST16_ST_CLK_MFW_DCDR_LPISBUS_MASK                          0x00000004
#define LPIS_CRG_CLKST16_ST_CLK_LPCTRL_LPISBUS_SHIFT                           3
#define LPIS_CRG_CLKST16_ST_CLK_LPCTRL_LPISBUS_MASK                            0x00000008
#define LPIS_CRG_CLKST16_ST_CLK_XRSE_AO_STM_MON_SHIFT                          4
#define LPIS_CRG_CLKST16_ST_CLK_XRSE_AO_STM_MON_MASK                           0x00000010
#define LPIS_CRG_CLKST16_ST_PCLK_XRSE_AO_STM_SHIFT                             5
#define LPIS_CRG_CLKST16_ST_PCLK_XRSE_AO_STM_MASK                              0x00000020
#define LPIS_CRG_CLKST16_ST_CLK_PERI2LPIS_DBG_ATB_SHIFT                        6
#define LPIS_CRG_CLKST16_ST_CLK_PERI2LPIS_DBG_ATB_MASK                         0x00000040
#define LPIS_CRG_CLKST16_ST_CLK_PERI2LPIS_DBG_APB_SHIFT                        7
#define LPIS_CRG_CLKST16_ST_CLK_PERI2LPIS_DBG_APB_MASK                         0x00000080
#define LPIS_CRG_CLKST16_ST_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_SHIFT               8
#define LPIS_CRG_CLKST16_ST_CLK_DBG2MFWDCDR_DJTAG_ABRG_MST_MASK                0x00000100
#define LPIS_CRG_CLKST16_ST_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_SHIFT              9
#define LPIS_CRG_CLKST16_ST_CLK_DBG2LPISDCDR_DJTAG_ABRG_MST_MASK               0x00000200
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_DEBUG_AO_SHIFT                        10
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_DEBUG_AO_MASK                         0x00000400
#define LPIS_CRG_CLKST16_ST_CLK_DEBUG_AO_ATB_SHIFT                             11
#define LPIS_CRG_CLKST16_ST_CLK_DEBUG_AO_ATB_MASK                              0x00000800
#define LPIS_CRG_CLKST16_ST_CLK_STM_IPTEST_XRSE_SHIFT                          12
#define LPIS_CRG_CLKST16_ST_CLK_STM_IPTEST_XRSE_MASK                           0x00001000
#define LPIS_CRG_CLKST16_ST_CLK_PPLL1_SH_SHIFT                                 13
#define LPIS_CRG_CLKST16_ST_CLK_PPLL1_SH_MASK                                  0x00002000
#define LPIS_CRG_CLKST16_ST_CLK_HSS1_SHIFT                                     14
#define LPIS_CRG_CLKST16_ST_CLK_HSS1_MASK                                      0x00004000
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPIS2HSS1_SHIFT                           15
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPIS2HSS1_MASK                            0x00008000
#define LPIS_CRG_CLKST16_ST_CLK_XRSE_SHIFT                                     16
#define LPIS_CRG_CLKST16_ST_CLK_XRSE_MASK                                      0x00010000
#define LPIS_CRG_CLKST16_ST_CLK_DEBUG_AUTH_XRSE_SHIFT                          17
#define LPIS_CRG_CLKST16_ST_CLK_DEBUG_AUTH_XRSE_MASK                           0x00020000
#define LPIS_CRG_CLKST16_ST_PCLK_XRSE_AO_XRSE_SHIFT                            18
#define LPIS_CRG_CLKST16_ST_PCLK_XRSE_AO_XRSE_MASK                             0x00040000
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPIS2PERI_SHIFT                           19
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPIS2PERI_MASK                            0x00080000
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPCTRL_SHIFT                              20
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_LPCTRL_MASK                               0x00100000
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_SENHUB_SHIFT                              21
#define LPIS_CRG_CLKST16_ST_PCLK_CRG_SENHUB_MASK                               0x00200000
#define LPIS_CRG_CLKST16_ST_CLK_IP_LMS_SHIFT                                   22
#define LPIS_CRG_CLKST16_ST_CLK_IP_LMS_MASK                                    0x00400000
#define LPIS_CRG_CLKST16_ST_PCLK_LPIS_DMA_SHIFT                                23
#define LPIS_CRG_CLKST16_ST_PCLK_LPIS_DMA_MASK                                 0x00800000
#define LPIS_CRG_CLKST16_ST_PCLK_IPC_S_SHIFT                                   24
#define LPIS_CRG_CLKST16_ST_PCLK_IPC_S_MASK                                    0x01000000
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_SH_SHIFT                              25
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_SH_MASK                               0x02000000
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_SHIFT                                 26
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_BUS_MASK                                  0x04000000
#define LPIS_CRG_CLKST16_ST_CLK_LPPLL_SH_SHIFT                                 27
#define LPIS_CRG_CLKST16_ST_CLK_LPPLL_SH_MASK                                  0x08000000
#define LPIS_CRG_CLKST16_ST_CLK_GPLL_SH_SHIFT                                  28
#define LPIS_CRG_CLKST16_ST_CLK_GPLL_SH_MASK                                   0x10000000
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_DMA_SHIFT                                 29
#define LPIS_CRG_CLKST16_ST_CLK_LPIS_DMA_MASK                                  0x20000000
#define LPIS_CRG_CLKST16_ST_CLK_BISR_SHIFT                                     30
#define LPIS_CRG_CLKST16_ST_CLK_BISR_MASK                                      0x40000000
#define LPIS_CRG_CLKST16_ST_CLK_LPCTRL_SHIFT                                   31
#define LPIS_CRG_CLKST16_ST_CLK_LPCTRL_MASK                                    0x80000000
#define LPIS_CRG_CLKGT17_SET          0x3010
#define LPIS_CRG_CLKGT17_SET_GT_CLK_SYSTICK_LPIS2SH_SHIFT                      0
#define LPIS_CRG_CLKGT17_SET_GT_CLK_DEBUG_APB_SH_SHIFT                         1
#define LPIS_CRG_CLKGT17_SET_GT_CLK_DEBUG_APB_LPCTRL_SHIFT                     2
#define LPIS_CRG_CLKGT17_SET_GT_CLK_DEBUG_AO_APB_SHIFT                         3
#define LPIS_CRG_CLKGT17_SET_GT_CLK_DEBUG_ATB_SH_SHIFT                         4
#define LPIS_CRG_CLKGT17_SET_GT_CLKIN_REF_SH_SHIFT                             5
#define LPIS_CRG_CLKGT17_SET_GT_CLK_DEBUG_ATB_LPCTRL_SHIFT                     6
#define LPIS_CRG_CLKGT17_CLR          0x3014
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_SYSTICK_LPIS2SH_SHIFT                      0
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_DEBUG_APB_SH_SHIFT                         1
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_DEBUG_APB_LPCTRL_SHIFT                     2
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_DEBUG_AO_APB_SHIFT                         3
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_DEBUG_ATB_SH_SHIFT                         4
#define LPIS_CRG_CLKGT17_CLR_GT_CLKIN_REF_SH_SHIFT                             5
#define LPIS_CRG_CLKGT17_CLR_GT_CLK_DEBUG_ATB_LPCTRL_SHIFT                     6
#define LPIS_CRG_CLKGT17_READ         0x3018
#define LPIS_CRG_CLKGT17_READ_GT_CLK_SYSTICK_LPIS2SH_SHIFT                     0
#define LPIS_CRG_CLKGT17_READ_GT_CLK_SYSTICK_LPIS2SH_MASK                      0x00000001
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_APB_SH_SHIFT                        1
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_APB_SH_MASK                         0x00000002
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_APB_LPCTRL_SHIFT                    2
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_APB_LPCTRL_MASK                     0x00000004
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_AO_APB_SHIFT                        3
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_AO_APB_MASK                         0x00000008
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_ATB_SH_SHIFT                        4
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_ATB_SH_MASK                         0x00000010
#define LPIS_CRG_CLKGT17_READ_GT_CLKIN_REF_SH_SHIFT                            5
#define LPIS_CRG_CLKGT17_READ_GT_CLKIN_REF_SH_MASK                             0x00000020
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_ATB_LPCTRL_SHIFT                    6
#define LPIS_CRG_CLKGT17_READ_GT_CLK_DEBUG_ATB_LPCTRL_MASK                     0x00000040
#define LPIS_CRG_CLKST17              0x301c
#define LPIS_CRG_CLKST17_ST_CLK_SYSTICK_LPIS2SH_SHIFT                          0
#define LPIS_CRG_CLKST17_ST_CLK_SYSTICK_LPIS2SH_MASK                           0x00000001
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_APB_SH_SHIFT                             1
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_APB_SH_MASK                              0x00000002
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_APB_LPCTRL_SHIFT                         2
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_APB_LPCTRL_MASK                          0x00000004
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_AO_APB_SHIFT                             3
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_AO_APB_MASK                              0x00000008
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_ATB_SH_SHIFT                             4
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_ATB_SH_MASK                              0x00000010
#define LPIS_CRG_CLKST17_ST_CLKIN_REF_SH_SHIFT                                 5
#define LPIS_CRG_CLKST17_ST_CLKIN_REF_SH_MASK                                  0x00000020
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_ATB_LPCTRL_SHIFT                         6
#define LPIS_CRG_CLKST17_ST_CLK_DEBUG_ATB_LPCTRL_MASK                          0x00000040
#define LPIS_CRG_RST16_SET            0x3050
#define LPIS_CRG_RST16_SET_IP_RST_XRSE_AO_STM_MON_N_SHIFT                      0
#define LPIS_CRG_RST16_SET_IP_PRST_XRSE_AO_STM_N_SHIFT                         1
#define LPIS_CRG_RST16_SET_IP_RST_DEBUG_AO_N_SHIFT                             2
#define LPIS_CRG_RST16_SET_IP_RST_HSS1_CRG_N_SHIFT                             3
#define LPIS_CRG_RST16_SET_IP_RST_HSS1_N_SHIFT                                 4
#define LPIS_CRG_RST16_SET_IP_RST_HSS2_CRG_N_SHIFT                             5
#define LPIS_CRG_RST16_SET_IP_RST_HSS2_N_SHIFT                                 6
#define LPIS_CRG_RST16_SET_IP_PRST_LPIS_DMA_N_SHIFT                            7
#define LPIS_CRG_RST16_SET_IP_PRST_IPC_S_N_SHIFT                               8
#define LPIS_CRG_RST16_SET_IP_RST_LPIS_BUS_N_SHIFT                             9
#define LPIS_CRG_RST16_SET_IP_RST_SH_N_SHIFT                                   11
#define LPIS_CRG_RST16_SET_IP_RST_SH_CRG_N_SHIFT                               12
#define LPIS_CRG_RST16_SET_IP_RST_XRSE_CRG_N_SHIFT                             13
#define LPIS_CRG_RST16_SET_IP_RST_XRSE_N_SHIFT                                 14
#define LPIS_CRG_RST16_CLR            0x3054
#define LPIS_CRG_RST16_CLR_IP_RST_XRSE_AO_STM_MON_N_SHIFT                      0
#define LPIS_CRG_RST16_CLR_IP_PRST_XRSE_AO_STM_N_SHIFT                         1
#define LPIS_CRG_RST16_CLR_IP_RST_DEBUG_AO_N_SHIFT                             2
#define LPIS_CRG_RST16_CLR_IP_RST_HSS1_CRG_N_SHIFT                             3
#define LPIS_CRG_RST16_CLR_IP_RST_HSS1_N_SHIFT                                 4
#define LPIS_CRG_RST16_CLR_IP_RST_HSS2_CRG_N_SHIFT                             5
#define LPIS_CRG_RST16_CLR_IP_RST_HSS2_N_SHIFT                                 6
#define LPIS_CRG_RST16_CLR_IP_PRST_LPIS_DMA_N_SHIFT                            7
#define LPIS_CRG_RST16_CLR_IP_PRST_IPC_S_N_SHIFT                               8
#define LPIS_CRG_RST16_CLR_IP_RST_LPIS_BUS_N_SHIFT                             9
#define LPIS_CRG_RST16_CLR_IP_RST_SH_N_SHIFT                                   11
#define LPIS_CRG_RST16_CLR_IP_RST_SH_CRG_N_SHIFT                               12
#define LPIS_CRG_RST16_CLR_IP_RST_XRSE_CRG_N_SHIFT                             13
#define LPIS_CRG_RST16_CLR_IP_RST_XRSE_N_SHIFT                                 14
#define LPIS_CRG_RST16_READ           0x3058
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_AO_STM_MON_N_SHIFT                     0
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_AO_STM_MON_N_MASK                      0x00000001
#define LPIS_CRG_RST16_READ_IP_PRST_XRSE_AO_STM_N_SHIFT                        1
#define LPIS_CRG_RST16_READ_IP_PRST_XRSE_AO_STM_N_MASK                         0x00000002
#define LPIS_CRG_RST16_READ_IP_RST_DEBUG_AO_N_SHIFT                            2
#define LPIS_CRG_RST16_READ_IP_RST_DEBUG_AO_N_MASK                             0x00000004
#define LPIS_CRG_RST16_READ_IP_RST_HSS1_CRG_N_SHIFT                            3
#define LPIS_CRG_RST16_READ_IP_RST_HSS1_CRG_N_MASK                             0x00000008
#define LPIS_CRG_RST16_READ_IP_RST_HSS1_N_SHIFT                                4
#define LPIS_CRG_RST16_READ_IP_RST_HSS1_N_MASK                                 0x00000010
#define LPIS_CRG_RST16_READ_IP_RST_HSS2_CRG_N_SHIFT                            5
#define LPIS_CRG_RST16_READ_IP_RST_HSS2_CRG_N_MASK                             0x00000020
#define LPIS_CRG_RST16_READ_IP_RST_HSS2_N_SHIFT                                6
#define LPIS_CRG_RST16_READ_IP_RST_HSS2_N_MASK                                 0x00000040
#define LPIS_CRG_RST16_READ_IP_PRST_LPIS_DMA_N_SHIFT                           7
#define LPIS_CRG_RST16_READ_IP_PRST_LPIS_DMA_N_MASK                            0x00000080
#define LPIS_CRG_RST16_READ_IP_PRST_IPC_S_N_SHIFT                              8
#define LPIS_CRG_RST16_READ_IP_PRST_IPC_S_N_MASK                               0x00000100
#define LPIS_CRG_RST16_READ_IP_RST_LPIS_BUS_N_SHIFT                            9
#define LPIS_CRG_RST16_READ_IP_RST_LPIS_BUS_N_MASK                             0x00000200
#define LPIS_CRG_RST16_READ_IP_RST_SH_N_SHIFT                                  11
#define LPIS_CRG_RST16_READ_IP_RST_SH_N_MASK                                   0x00000800
#define LPIS_CRG_RST16_READ_IP_RST_SH_CRG_N_SHIFT                              12
#define LPIS_CRG_RST16_READ_IP_RST_SH_CRG_N_MASK                               0x00001000
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_CRG_N_SHIFT                            13
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_CRG_N_MASK                             0x00002000
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_N_SHIFT                                14
#define LPIS_CRG_RST16_READ_IP_RST_XRSE_N_MASK                                 0x00004000
#define LPIS_CRG_PERICTRL15           0x3100
#define LPIS_CRG_PERICTRL15_XRSE_MBIT_LOCK_SHIFT                               0
#define LPIS_CRG_PERICTRL15_XRSE_MBIT_LOCK_MASK                                0x00000001
#define LPIS_CRG_CLKDIV20             0x3104
#define LPIS_CRG_CLKDIV20_SC_GT_CLK_PPLL1_SH_SHIFT                             0
#define LPIS_CRG_CLKDIV20_SC_GT_CLK_PPLL1_SH_MASK                              0x00000001
#define LPIS_CRG_CLKDIV20_DIV_CLK_PPLL1_SH_SHIFT                               1
#define LPIS_CRG_CLKDIV20_DIV_CLK_PPLL1_SH_MASK                                0x0000007e
#define LPIS_CRG_CLKDIV21             0x3108
#define LPIS_CRG_CLKDIV21_SC_GT_CLK_HSS1_GPLL_DIV_SHIFT                        0
#define LPIS_CRG_CLKDIV21_SC_GT_CLK_HSS1_GPLL_DIV_MASK                         0x00000001
#define LPIS_CRG_CLKDIV21_DIV_CLK_HSS1_GPLL_SHIFT                              1
#define LPIS_CRG_CLKDIV21_DIV_CLK_HSS1_GPLL_MASK                               0x0000007e
#define LPIS_CRG_CLKDIV21_SC_GT_CLK_DEBUG_AO_APB_SHIFT                         7
#define LPIS_CRG_CLKDIV21_SC_GT_CLK_DEBUG_AO_APB_MASK                          0x00000080
#define LPIS_CRG_CLKDIV21_DIV_CLK_DEBUG_AO_APB_SHIFT                           8
#define LPIS_CRG_CLKDIV21_DIV_CLK_DEBUG_AO_APB_MASK                            0x00003f00
#define LPIS_CRG_CLKDIV22             0x310c
#define LPIS_CRG_CLKDIV22_SC_GT_CLK_XRSE_GPLL_DIV_SHIFT                        0
#define LPIS_CRG_CLKDIV22_SC_GT_CLK_XRSE_GPLL_DIV_MASK                         0x00000001
#define LPIS_CRG_CLKDIV22_DIV_CLK_XRSE_GPLL_SHIFT                              1
#define LPIS_CRG_CLKDIV22_DIV_CLK_XRSE_GPLL_MASK                               0x0000007e
#define LPIS_CRG_CLKDIV22_SC_GT_CLK_HSS1_LPPLL_DIV_SHIFT                       7
#define LPIS_CRG_CLKDIV22_SC_GT_CLK_HSS1_LPPLL_DIV_MASK                        0x00000080
#define LPIS_CRG_CLKDIV22_DIV_CLK_HSS1_LPPLL_SHIFT                             8
#define LPIS_CRG_CLKDIV22_DIV_CLK_HSS1_LPPLL_MASK                              0x00003f00
#define LPIS_CRG_CLKDIV23             0x3110
#define LPIS_CRG_CLKDIV23_SC_GT_CLK_SYSTICK_LPIS2SH_SHIFT                      0
#define LPIS_CRG_CLKDIV23_SC_GT_CLK_SYSTICK_LPIS2SH_MASK                       0x00000001
#define LPIS_CRG_CLKDIV23_DIV_CLK_SYSTICK_LPIS2SH_SHIFT                        1
#define LPIS_CRG_CLKDIV23_DIV_CLK_SYSTICK_LPIS2SH_MASK                         0x000001fe
#define LPIS_CRG_CLKDIV23_SC_GT_CLK_BISR_SHIFT                                 9
#define LPIS_CRG_CLKDIV23_SC_GT_CLK_BISR_MASK                                  0x00000200
#define LPIS_CRG_CLKDIV23_DIV_CLK_BISR_SHIFT                                   10
#define LPIS_CRG_CLKDIV23_DIV_CLK_BISR_MASK                                    0x0000fc00
#define LPIS_CRG_CLKDIV24             0x3114
#define LPIS_CRG_CLKDIV24_SC_GT_CLK_LPPLL_SH_SHIFT                             0
#define LPIS_CRG_CLKDIV24_SC_GT_CLK_LPPLL_SH_MASK                              0x00000001
#define LPIS_CRG_CLKDIV24_DIV_CLK_LPPLL_SH_SHIFT                               1
#define LPIS_CRG_CLKDIV24_DIV_CLK_LPPLL_SH_MASK                                0x0000007e
#define LPIS_CRG_CLKDIV24_SC_GT_CLK_GPLL_SH_SHIFT                              7
#define LPIS_CRG_CLKDIV24_SC_GT_CLK_GPLL_SH_MASK                               0x00000080
#define LPIS_CRG_CLKDIV24_DIV_CLK_GPLL_SH_SHIFT                                8
#define LPIS_CRG_CLKDIV24_DIV_CLK_GPLL_SH_MASK                                 0x00003f00
#define LPIS_CRG_CLKDIV25             0x3118
#define LPIS_CRG_CLKDIV25_SC_GT_CLK_XRSE_AO_LPPLL_SHIFT                        0
#define LPIS_CRG_CLKDIV25_SC_GT_CLK_XRSE_AO_LPPLL_MASK                         0x00000001
#define LPIS_CRG_CLKDIV25_DIV_CLK_XRSE_AO_LPPLL_SHIFT                          1
#define LPIS_CRG_CLKDIV25_DIV_CLK_XRSE_AO_LPPLL_MASK                           0x0000007e
#define LPIS_CRG_CLKDIV25_SC_GT_CLK_DEBUG_AO_ATB_SHIFT                         7
#define LPIS_CRG_CLKDIV25_SC_GT_CLK_DEBUG_AO_ATB_MASK                          0x00000080
#define LPIS_CRG_CLKDIV25_DIV_CLK_DEBUG_AO_ATB_SHIFT                           8
#define LPIS_CRG_CLKDIV25_DIV_CLK_DEBUG_AO_ATB_MASK                            0x00003f00
#define LPIS_CRG_CLKDIV26             0x311c
#define LPIS_CRG_CLKDIV26_SC_GT_CLK_LPCTRL_GPLL_DIV_SHIFT                      0
#define LPIS_CRG_CLKDIV26_SC_GT_CLK_LPCTRL_GPLL_DIV_MASK                       0x00000001
#define LPIS_CRG_CLKDIV26_DIV_CLK_LPCTRL_GPLL_SHIFT                            1
#define LPIS_CRG_CLKDIV26_DIV_CLK_LPCTRL_GPLL_MASK                             0x0000007e
#define LPIS_CRG_CLKDIV26_SC_GT_CLK_LPCTRL_LPPLL_DIV_SHIFT                     7
#define LPIS_CRG_CLKDIV26_SC_GT_CLK_LPCTRL_LPPLL_DIV_MASK                      0x00000080
#define LPIS_CRG_CLKDIV26_DIV_CLK_LPCTRL_LPPLL_SHIFT                           8
#define LPIS_CRG_CLKDIV26_DIV_CLK_LPCTRL_LPPLL_MASK                            0x00003f00
#define LPIS_CRG_CLKDIV27             0x3120
#define LPIS_CRG_CLKDIV27_SC_GT_CLK_STM_IPTEST_XRSE_SHIFT                      0
#define LPIS_CRG_CLKDIV27_SC_GT_CLK_STM_IPTEST_XRSE_MASK                       0x00000001
#define LPIS_CRG_CLKDIV27_DIV_CLK_STM_IPTEST_XRSE_SHIFT                        1
#define LPIS_CRG_CLKDIV27_DIV_CLK_STM_IPTEST_XRSE_MASK                         0x0000007e
#define LPIS_CRG_CLKSEL20             0x3150
#define LPIS_CRG_CLKSEL20_SEL_CLK_LPIS_BUS_SHIFT                               0
#define LPIS_CRG_CLKSEL20_SEL_CLK_LPIS_BUS_MASK                                0x00000003
#define LPIS_CRG_CLKSEL20_SEL_CLK_BISR_SW_SHIFT                                2
#define LPIS_CRG_CLKSEL20_SEL_CLK_BISR_SW_MASK                                 0x0000000c
#define LPIS_CRG_CLKSEL20_SEL_CLK_LPCTRL_SHIFT                                 4
#define LPIS_CRG_CLKSEL20_SEL_CLK_LPCTRL_MASK                                  0x00000030
#define LPIS_CRG_CLKSEL20_SEL_CLK_DEBUG_AO_APB_SHIFT                           6
#define LPIS_CRG_CLKSEL20_SEL_CLK_DEBUG_AO_APB_MASK                            0x000000c0
#define LPIS_CRG_CLKSEL20_SEL_CLK_HSS1_SHIFT                                   8
#define LPIS_CRG_CLKSEL20_SEL_CLK_HSS1_MASK                                    0x00000300
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_SHIFT                                   10
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_MASK                                    0x00000400
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_AO_SHIFT                                11
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_AO_MASK                                 0x00000800
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_AO_STM_SHIFT                            12
#define LPIS_CRG_CLKSEL20_SEL_CLK_XRSE_AO_STM_MASK                             0x00001000
#define LPIS_CRG_PERISTAT20           0x3200
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_XRSE_AO_STM_BYPASS_SHIFT          0
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_XRSE_AO_STM_BYPASS_MASK           0x00000001
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_IPC_S_BYPASS_SHIFT                1
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_IPC_S_BYPASS_MASK                 0x00000002
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_IPC_NS_BYPASS_SHIFT               2
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_IPC_NS_BYPASS_MASK                0x00000004
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_ACTRL_BYPASS_SHIFT                3
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_ACTRL_BYPASS_MASK                 0x00000008
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_UART12_BYPASS_SHIFT               4
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_UART12_BYPASS_MASK                0x00000010
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_XRSE_DEBUG_AUTH_BYPASS_SHIFT           5
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_XRSE_DEBUG_AUTH_BYPASS_MASK            0x00000020
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_DEBUG_SYS_AO_BYPASS_SHIFT              6
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_DEBUG_SYS_AO_BYPASS_MASK               0x00000040
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_HSS1_CRG_BYPASS_SHIFT                  7
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_HSS1_CRG_BYPASS_MASK                   0x00000080
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_I2C29_BYPASS_SHIFT                8
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_I2C29_BYPASS_MASK                 0x00000100
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_I2C28_BYPASS_SHIFT                9
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_I2C28_BYPASS_MASK                 0x00000200
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_DMA_BYPASS_SHIFT                  10
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_DMA_BYPASS_MASK                   0x00000400
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_SPINLOCK_BYPASS_SHIFT             11
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_SPINLOCK_BYPASS_MASK              0x00000800
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_SENHUB_CRG_BYPASS_SHIFT                12
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_SENHUB_CRG_BYPASS_MASK                 0x00001000
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_AUDIO_CRG_BYPASS_SHIFT                 13
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_AUDIO_CRG_BYPASS_MASK                  0x00002000
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_HSS2_CRG_BYPASS_SHIFT                  14
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_HSS2_CRG_BYPASS_MASK                   0x00004000
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPCTRL2PERICRG_BYPASS_SHIFT            15
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPCTRL2PERICRG_BYPASS_MASK             0x00008000
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_LMS_DCDR_BYPASS_SHIFT             16
#define LPIS_CRG_PERISTAT20_CLKRST_FLAG_LPIS_LMS_DCDR_BYPASS_MASK              0x00010000
#define LPIS_CRG_PERICTRL19           0x3204
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_LPIS_BUS_LPPLL_DIV_BYPASS_SHIFT  0
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_LPIS_BUS_LPPLL_DIV_BYPASS_MASK   0x00000001
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_LPIS_BUS_LPPLL_DIV_BYPASS_SHIFT   1
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_LPIS_BUS_LPPLL_DIV_BYPASS_MASK    0x00000002
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_LPCTRL_LPPLL_DIV_BYPASS_SHIFT     2
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_LPCTRL_LPPLL_DIV_BYPASS_MASK      0x00000004
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLKIN_REF_PERI_BYPASS_SHIFT           3
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLKIN_REF_PERI_BYPASS_MASK            0x00000008
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_CRG_LPIS2PERI_BYPASS_SHIFT       4
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_CRG_LPIS2PERI_BYPASS_MASK        0x00000010
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_CRG_LPCTRL_LPPLL_DIV_BYPASS_SHIFT 5
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_PCLK_CRG_LPCTRL_LPPLL_DIV_BYPASS_MASK  0x00000020
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_HSS1_LPPLL_DIV_BYPASS_SHIFT       6
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_HSS1_LPPLL_DIV_BYPASS_MASK        0x00000040
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_HSS1_DOZE_BYPASS_SHIFT            7
#define LPIS_CRG_PERICTRL19_AUTOGT_SCTRL_CLK_HSS1_DOZE_BYPASS_MASK             0x00000080
#define LPIS_CRG_PERICTRL16           0x3208
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_PCLK_LPIS_BUS_BYPASS_SHIFT               0
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_PCLK_LPIS_BUS_BYPASS_MASK                0x00000001
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_LPIS_BUS_BYPASS_SHIFT                1
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_LPIS_BUS_BYPASS_MASK                 0x00000002
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_LPCTRL_BYPASS_SHIFT                  2
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_LPCTRL_BYPASS_MASK                   0x00000004
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_PCLK_CRG_LPCTRL_BYPASS_SHIFT             3
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_PCLK_CRG_LPCTRL_BYPASS_MASK              0x00000008
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_HSS1_BYPASS_SHIFT                    4
#define LPIS_CRG_PERICTRL16_SEL_SCTRL_CLK_HSS1_BYPASS_MASK                     0x00000010
#define LPIS_CRG_PERICTRL17           0x320c
#define LPIS_CRG_AUTOFSCTRL5          0x3300
#define LPIS_CRG_AUTOFSCTRL5_IDLE_FLAG_LPCTRL_M3_BYPASS_SHIFT                  0
#define LPIS_CRG_AUTOFSCTRL5_IDLE_FLAG_LPCTRL_M3_BYPASS_MASK                   0x00000001
#define LPIS_CRG_AUTOFSCTRL5_LPCTRL_BUS_NO_PENDING_TRANS_BYPASS_SHIFT          1
#define LPIS_CRG_AUTOFSCTRL5_LPCTRL_BUS_NO_PENDING_TRANS_BYPASS_MASK           0x00000002
#define LPIS_CRG_AUTOFSCTRL6          0x3304
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_IN_LPCTRL_BUS_SHIFT                      0
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_IN_LPCTRL_BUS_MASK                       0x000003ff
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_OUT_LPCTRL_BUS_SHIFT                     10
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_OUT_LPCTRL_BUS_MASK                      0x000ffc00
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_BYPASS_LPCTRL_BUS_SHIFT                  20
#define LPIS_CRG_AUTOFSCTRL6_DEBOUNCE_BYPASS_LPCTRL_BUS_MASK                   0x00100000
#define LPIS_CRG_AUTOFSCTRL6_AUTOFS_EN_LPCTRL_BUS_SHIFT                        31
#define LPIS_CRG_AUTOFSCTRL6_AUTOFS_EN_LPCTRL_BUS_MASK                         0x80000000
#define LPIS_CRG_AUTOFSCTRL7          0x3308
#define LPIS_CRG_AUTOFSCTRL7_DIV_AUTO_CLK_LPCTRL_GPLL_SHIFT                    0
#define LPIS_CRG_AUTOFSCTRL7_DIV_AUTO_CLK_LPCTRL_GPLL_MASK                     0x0000003f
#define LPIS_CRG_AUTOFSCTRL7_DIV_AUTO_CLK_LPCTRL_LPPLL_SHIFT                   6
#define LPIS_CRG_AUTOFSCTRL7_DIV_AUTO_CLK_LPCTRL_LPPLL_MASK                    0x00000fc0
#define LPIS_CRG_AUTOFSCTRL8          0x330c
#define LPIS_CRG_AUTOFSCTRL8_LPIS_BUS_TGT_NO_PENDING_TRANS_BYPASS_SHIFT        0
#define LPIS_CRG_AUTOFSCTRL8_LPIS_BUS_TGT_NO_PENDING_TRANS_BYPASS_MASK         0x0000ffff
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_DMA_BYPASS_SHIFT                   16
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_DMA_BYPASS_MASK                    0x00010000
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_SPI15_DMA_BYPASS_SHIFT             17
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_SPI15_DMA_BYPASS_MASK              0x00020000
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_SPI16_DMA_BYPASS_SHIFT             18
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_LPIS_SPI16_DMA_BYPASS_MASK              0x00040000
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_DEBUG_SYS_BYPASS_SHIFT                  19
#define LPIS_CRG_AUTOFSCTRL8_IDLE_FLAG_DEBUG_SYS_BYPASS_MASK                   0x00080000
#define LPIS_CRG_AUTOFSCTRL8_LPCTRL2LPIS_BUS_NO_PENDING_TRANS_BYPASS_SHIFT     20
#define LPIS_CRG_AUTOFSCTRL8_LPCTRL2LPIS_BUS_NO_PENDING_TRANS_BYPASS_MASK      0x00100000
#define LPIS_CRG_AUTOFSCTRL8_SYS02LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_SHIFT   21
#define LPIS_CRG_AUTOFSCTRL8_SYS02LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_MASK    0x00200000
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_DATA_TGT_NO_PENDING_TRANS_BYPASS_SHIFT 22
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_DATA_TGT_NO_PENDING_TRANS_BYPASS_MASK  0x00400000
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_SHIFT  23
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_MASK   0x00800000
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_RT_TGT_NO_PENDING_TRANS_BYPASS_SHIFT   24
#define LPIS_CRG_AUTOFSCTRL8_AUDIO2LPIS_RT_TGT_NO_PENDING_TRANS_BYPASS_MASK    0x01000000
#define LPIS_CRG_AUTOFSCTRL8_SH2LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_SHIFT     25
#define LPIS_CRG_AUTOFSCTRL8_SH2LPIS_CFG_TGT_NO_PENDING_TRANS_BYPASS_MASK      0x02000000
#define LPIS_CRG_AUTOFSCTRL8_SH2LPIS_DATA_TGT_NO_PENDING_TRANS_BYPASS_SHIFT    26
#define LPIS_CRG_AUTOFSCTRL8_SH2LPIS_DATA_TGT_NO_PENDING_TRANS_BYPASS_MASK     0x04000000
#define LPIS_CRG_AUTOFSCTRL9          0x3310
#define LPIS_CRG_AUTOFSCTRL10         0x3314
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_IN_LPIS_BUS_SHIFT                       0
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_IN_LPIS_BUS_MASK                        0x000003ff
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_OUT_LPIS_BUS_SHIFT                      10
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_OUT_LPIS_BUS_MASK                       0x000ffc00
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_BYPASS_LPIS_BUS_SHIFT                   20
#define LPIS_CRG_AUTOFSCTRL10_DEBOUNCE_BYPASS_LPIS_BUS_MASK                    0x00100000
#define LPIS_CRG_AUTOFSCTRL10_AUTOFS_EN_LPIS_BUS_SHIFT                         31
#define LPIS_CRG_AUTOFSCTRL10_AUTOFS_EN_LPIS_BUS_MASK                          0x80000000
#define LPIS_CRG_AUTOFSCTRL11         0x3318
#define LPIS_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_LPIS_BUS_GPLL_SHIFT                 0
#define LPIS_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_LPIS_BUS_GPLL_MASK                  0x0000003f
#define LPIS_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_LPIS_BUS_LPPLL_SHIFT                6
#define LPIS_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_LPIS_BUS_LPPLL_MASK                 0x00000fc0
#define LPIS_CRG_PERISTAT21           0x3c00
#define LPIS_CRG_PERICTRL18           0x3c04
#define LPIS_CRG_VERSION              0x3ffc
#define LPIS_CRG_CLKGT0_W1C           0x014
#define LPIS_CRG_CLKGT0_W1C_GT_CLK_LPIS2AUDIO_I2S_SHIFT                       22
#define LPIS_CRG_LPIS_SEL0            0x150
#define LPIS_CRG_LPIS_SEL0_SEL_CLK_LPIS2AUDIO_I2S_SHIFT                       3
#define LPIS_CRG_LPIS_SEL0_SEL_CLK_LPIS2AUDIO_I2S_MASK                        0x00000018
#define LPIS_CRG_CLKGT0_W1S           0x010
#define LPIS_CRG_CLKGT0_W1S_GT_CLK_LPIS2AUDIO_I2S_SHIFT                       22

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_noc_cfg              :  1;
        unsigned int gt_clk_aud_noc_data             :  1;
        unsigned int gt_pclk_ipc_ns                  :  1;
        unsigned int gt_clk_uart12                   :  1;
        unsigned int gt_clk_lpisrt2sys0noc_ndb_slv   :  1;
        unsigned int reserved_0                      :  2;
        unsigned int gt_clk_lpctrl2broadcast_ndb_slv :  1;
        unsigned int gt_clk_lpis_procm               :  1;
        unsigned int reserved_1                      :  2;
        unsigned int gt_clk_hpm                      :  1;
        unsigned int gt_pclk_aud_djtag_mst           :  1;
        unsigned int gt_pclk_aud_djtag               :  1;
        unsigned int gt_mclk_out                     :  1;
        unsigned int gt_pclk_crg_audio               :  1;
        unsigned int gt_clk_audio_uart_lpis          :  1;
        unsigned int gt_clk_out0                     :  1;
        unsigned int gt_clk_lpis2sys0noc_ndb_slv     :  1;
        unsigned int gt_clk_lpis2lms_i2s             :  1;
        unsigned int gt_pclk_spinlock                :  1;
        unsigned int gt_clk_lpis_bus_audio           :  1;
        unsigned int gt_clk_lpis2audio_i2s           :  1;
        unsigned int gt_clk_lpis_audio               :  1;
        unsigned int gt_clk_debug_apb_audio          :  1;
        unsigned int gt_clkin_ref_audio              :  1;
        unsigned int gt_clk_ppll3_audio              :  1;
        unsigned int reserved_2                      :  5;
    } reg;
} lpis_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_noc_cfg              :  1;
        unsigned int gt_clk_aud_noc_data             :  1;
        unsigned int gt_pclk_ipc_ns                  :  1;
        unsigned int gt_clk_uart12                   :  1;
        unsigned int gt_clk_lpisrt2sys0noc_ndb_slv   :  1;
        unsigned int reserved_0                      :  2;
        unsigned int gt_clk_lpctrl2broadcast_ndb_slv :  1;
        unsigned int gt_clk_lpis_procm               :  1;
        unsigned int reserved_1                      :  2;
        unsigned int gt_clk_hpm                      :  1;
        unsigned int gt_pclk_aud_djtag_mst           :  1;
        unsigned int gt_pclk_aud_djtag               :  1;
        unsigned int gt_mclk_out                     :  1;
        unsigned int gt_pclk_crg_audio               :  1;
        unsigned int gt_clk_audio_uart_lpis          :  1;
        unsigned int gt_clk_out0                     :  1;
        unsigned int gt_clk_lpis2sys0noc_ndb_slv     :  1;
        unsigned int gt_clk_lpis2lms_i2s             :  1;
        unsigned int gt_pclk_spinlock                :  1;
        unsigned int gt_clk_lpis_bus_audio           :  1;
        unsigned int gt_clk_lpis2audio_i2s           :  1;
        unsigned int gt_clk_lpis_audio               :  1;
        unsigned int gt_clk_debug_apb_audio          :  1;
        unsigned int gt_clkin_ref_audio              :  1;
        unsigned int gt_clk_ppll3_audio              :  1;
        unsigned int reserved_2                      :  5;
    } reg;
} lpis_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_aud_noc_cfg              :  1;
        unsigned int gt_clk_aud_noc_data             :  1;
        unsigned int gt_pclk_ipc_ns                  :  1;
        unsigned int gt_clk_uart12                   :  1;
        unsigned int gt_clk_lpisrt2sys0noc_ndb_slv   :  1;
        unsigned int reserved_0                      :  2;
        unsigned int gt_clk_lpctrl2broadcast_ndb_slv :  1;
        unsigned int gt_clk_lpis_procm               :  1;
        unsigned int reserved_1                      :  2;
        unsigned int gt_clk_hpm                      :  1;
        unsigned int gt_pclk_aud_djtag_mst           :  1;
        unsigned int gt_pclk_aud_djtag               :  1;
        unsigned int gt_mclk_out                     :  1;
        unsigned int gt_pclk_crg_audio               :  1;
        unsigned int gt_clk_audio_uart_lpis          :  1;
        unsigned int gt_clk_out0                     :  1;
        unsigned int gt_clk_lpis2sys0noc_ndb_slv     :  1;
        unsigned int gt_clk_lpis2lms_i2s             :  1;
        unsigned int gt_pclk_spinlock                :  1;
        unsigned int gt_clk_lpis_bus_audio           :  1;
        unsigned int gt_clk_lpis2audio_i2s           :  1;
        unsigned int gt_clk_lpis_audio               :  1;
        unsigned int gt_clk_debug_apb_audio          :  1;
        unsigned int gt_clkin_ref_audio              :  1;
        unsigned int gt_clk_ppll3_audio              :  1;
        unsigned int reserved_2                      :  5;
    } reg;
} lpis_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_aud_noc_cfg              :  1;
        unsigned int st_clk_aud_noc_data             :  1;
        unsigned int st_pclk_ipc_ns                  :  1;
        unsigned int st_clk_uart12                   :  1;
        unsigned int st_clk_lpisrt2sys0noc_ndb_slv   :  1;
        unsigned int reserved_0                      :  2;
        unsigned int st_clk_lpctrl2broadcast_ndb_slv :  1;
        unsigned int st_clk_lpis_procm               :  1;
        unsigned int reserved_1                      :  2;
        unsigned int st_clk_hpm                      :  1;
        unsigned int st_pclk_aud_djtag_mst           :  1;
        unsigned int st_pclk_aud_djtag               :  1;
        unsigned int st_mclk_out                     :  1;
        unsigned int st_pclk_crg_audio               :  1;
        unsigned int st_clk_audio_uart_lpis          :  1;
        unsigned int st_clk_out0                     :  1;
        unsigned int st_clk_lpis2sys0noc_ndb_slv     :  1;
        unsigned int st_clk_lpis2lms_i2s             :  1;
        unsigned int st_pclk_spinlock                :  1;
        unsigned int st_clk_lpis_bus_audio           :  1;
        unsigned int st_clk_lpis2audio_i2s           :  1;
        unsigned int st_clk_lpis_audio               :  1;
        unsigned int st_clk_debug_apb_audio          :  1;
        unsigned int st_clkin_ref_audio              :  1;
        unsigned int st_clk_ppll3_audio              :  1;
        unsigned int reserved_2                      :  4;
        unsigned int st_clk_gpll                     :  1;
    } reg;
} lpis_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ipc_ns_n                  :  1;
        unsigned int ip_rst_lpctrl2broadcast_ndb_slv_n :  1;
        unsigned int ip_rst_i2c29_n                    :  1;
        unsigned int ip_rst_i2c28_n                    :  1;
        unsigned int ip_rst_uart12_n                   :  1;
        unsigned int ip_rst_lpis_procm_n               :  1;
        unsigned int ip_prst_i2c29_n                   :  1;
        unsigned int ip_prst_i2c28_n                   :  1;
        unsigned int ip_rst_lpisrt2sys0noc_ndb_slv_n   :  1;
        unsigned int ip_rst_hpm_n                      :  1;
        unsigned int ip_rst_audio_n                    :  1;
        unsigned int ip_rst_audio_crg_n                :  1;
        unsigned int ip_prst_spinlock_n                :  1;
        unsigned int ip_rst_lpis2sys0noc_ndb_slv_n     :  1;
        unsigned int ip_prst_aud_djtag_n               :  1;
        unsigned int reserved_0                        : 17;
    } reg;
} lpis_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ipc_ns_n                  :  1;
        unsigned int ip_rst_lpctrl2broadcast_ndb_slv_n :  1;
        unsigned int ip_rst_i2c29_n                    :  1;
        unsigned int ip_rst_i2c28_n                    :  1;
        unsigned int ip_rst_uart12_n                   :  1;
        unsigned int ip_rst_lpis_procm_n               :  1;
        unsigned int ip_prst_i2c29_n                   :  1;
        unsigned int ip_prst_i2c28_n                   :  1;
        unsigned int ip_rst_lpisrt2sys0noc_ndb_slv_n   :  1;
        unsigned int ip_rst_hpm_n                      :  1;
        unsigned int ip_rst_audio_n                    :  1;
        unsigned int ip_rst_audio_crg_n                :  1;
        unsigned int ip_prst_spinlock_n                :  1;
        unsigned int ip_rst_lpis2sys0noc_ndb_slv_n     :  1;
        unsigned int ip_prst_aud_djtag_n               :  1;
        unsigned int reserved_0                        : 17;
    } reg;
} lpis_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_ipc_ns_n                  :  1;
        unsigned int ip_rst_lpctrl2broadcast_ndb_slv_n :  1;
        unsigned int ip_rst_i2c29_n                    :  1;
        unsigned int ip_rst_i2c28_n                    :  1;
        unsigned int ip_rst_uart12_n                   :  1;
        unsigned int ip_rst_lpis_procm_n               :  1;
        unsigned int ip_prst_i2c29_n                   :  1;
        unsigned int ip_prst_i2c28_n                   :  1;
        unsigned int ip_rst_lpisrt2sys0noc_ndb_slv_n   :  1;
        unsigned int ip_rst_hpm_n                      :  1;
        unsigned int ip_rst_audio_n                    :  1;
        unsigned int ip_rst_audio_crg_n                :  1;
        unsigned int ip_prst_spinlock_n                :  1;
        unsigned int ip_rst_lpis2sys0noc_ndb_slv_n     :  1;
        unsigned int ip_prst_aud_djtag_n               :  1;
        unsigned int reserved_0                        : 17;
    } reg;
} lpis_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c28_vote  :  3;
        unsigned int gt_clk_i2c29_vote  :  3;
        unsigned int gt_pclk_i2c28_vote :  3;
        unsigned int gt_pclk_i2c29_vote :  3;
        unsigned int reserved_0         : 20;
    } reg;
} lpis_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c28_vote  :  3;
        unsigned int gt_clk_i2c29_vote  :  3;
        unsigned int gt_pclk_i2c28_vote :  3;
        unsigned int gt_pclk_i2c29_vote :  3;
        unsigned int reserved_0         : 20;
    } reg;
} lpis_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c28_vote  :  3;
        unsigned int gt_clk_i2c29_vote  :  3;
        unsigned int gt_pclk_i2c28_vote :  3;
        unsigned int gt_pclk_i2c29_vote :  3;
        unsigned int reserved_0         : 20;
    } reg;
} lpis_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_i2c28  :  1;
        unsigned int reserved_0    :  2;
        unsigned int st_clk_i2c29  :  1;
        unsigned int reserved_1    :  2;
        unsigned int st_pclk_i2c28 :  1;
        unsigned int reserved_2    :  2;
        unsigned int st_pclk_i2c29 :  1;
        unsigned int reserved_3    : 22;
    } reg;
} lpis_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  7;
        unsigned int sc_gt_clk_lpis_audio :  1;
        unsigned int div_clk_lpis_audio   :  6;
        unsigned int reserved_1           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} lpis_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_out_div :  1;
        unsigned int div_clk_out       :  2;
        unsigned int reserved_0        :  4;
        unsigned int sc_gt_clk_uart12  :  1;
        unsigned int div_clk_uart12    :  6;
        unsigned int reserved_1        :  2;
        unsigned int _bm_              : 16;
    } reg;
} lpis_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lpis_procm     :  1;
        unsigned int div_clk_lpis_procm       :  6;
        unsigned int sc_gt_clk_lpis2audio_i2s :  1;
        unsigned int div_clk_lpis2audio_i2s   :  6;
        unsigned int reserved_0               :  2;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_i2c_vote :  3;
        unsigned int div_clk_i2c        :  6;
        unsigned int reserved_0         :  7;
        unsigned int _bm_               : 16;
    } reg;
} lpis_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_uart12                :  1;
        unsigned int div_done_clk_i2c28                 :  1;
        unsigned int div_done_clk_lpis_audio            :  1;
        unsigned int reserved_0                         :  1;
        unsigned int div_done_pclk_lpis_bus_gpll_div    :  1;
        unsigned int div_done_pclk_lpis_bus_lppll_div   :  1;
        unsigned int div_done_clk_lpis_bus_gpll_div     :  1;
        unsigned int div_done_clk_lpis_bus_lppll_div    :  1;
        unsigned int div_done_clk_xrse_ao               :  1;
        unsigned int div_done_clk_lpctrl_gpll_div       :  1;
        unsigned int div_done_clk_lpctrl_lppll_div      :  1;
        unsigned int div_done_clk_bisr                  :  1;
        unsigned int div_done_clk_ppll1_sh              :  1;
        unsigned int div_done_clk_debug_ao_apb          :  1;
        unsigned int div_done_clk_xrse_gpll_div         :  1;
        unsigned int div_done_clk_gpll_sh               :  1;
        unsigned int div_done_clk_lppll_sh              :  1;
        unsigned int div_done_clk_lpis2audio_i2s        :  1;
        unsigned int div_done_pclk_crg_lpctrl_gpll_div  :  1;
        unsigned int div_done_clk_ip_lms                :  1;
        unsigned int div_done_pclk_crg_lpctrl_lppll_div :  1;
        unsigned int div_done_clk_debug_ao_atb          :  1;
        unsigned int div_done_clk_hss1_lppll_div        :  1;
        unsigned int div_done_clk_hss1_gpll_div         :  1;
        unsigned int div_done_clk_stm_iptest_xrse       :  1;
        unsigned int div_done_clk_lpis_procm            :  1;
        unsigned int reserved_1                         :  6;
    } reg;
} lpis_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_lpis_audio_sw  :  2;
        unsigned int sel_clk_uart_sw        :  1;
        unsigned int sel_clk_lpis2audio_i2s :  2;
        unsigned int sel_clk_lpis_ip_sw     :  2;
        unsigned int sel_clk_out            :  2;
        unsigned int reserved_0             :  7;
        unsigned int _bm_                   : 16;
    } reg;
} lpis_crg_clksel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_lpis_ip_sw    :  3;
        unsigned int sw_ack_clk_uart_sw       :  2;
        unsigned int sw_ack_clk_lpis_audio_sw :  3;
        unsigned int sw_ack_clk_xrse_ao       :  2;
        unsigned int sw_ack_clk_debug_ao_apb  :  3;
        unsigned int sw_ack_clk_bisr_sw       :  3;
        unsigned int sw_ack_clk_lpctrl        :  3;
        unsigned int sw_ack_pclk_lpis_bus     :  3;
        unsigned int sw_ack_clk_lpis_bus      :  3;
        unsigned int sw_ack_pclk_crg_lpctrl   :  3;
        unsigned int sw_ack_clk_xrse          :  2;
        unsigned int reserved_0               :  2;
    } reg;
} lpis_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_hss1 :  3;
        unsigned int reserved_0      : 29;
    } reg;
} lpis_crg_peristat2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpctrl_bus_idle_state    :  1;
        unsigned int lpis_bus_idle_state      :  1;
        unsigned int aud_bus_data_idle_state  :  1;
        unsigned int aud_bus_cfg_idle_state   :  1;
        unsigned int idle_flag_lpis_spi15_dma :  1;
        unsigned int reserved_0               :  1;
        unsigned int idle_flag_lpis_spi16_dma :  1;
        unsigned int idle_flag_lpis_dma       :  1;
        unsigned int idle_flag_debug_sys      :  1;
        unsigned int reserved_1               : 23;
    } reg;
} lpis_crg_peristat3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_lpis_bus : 16;
        unsigned int _bm_                   : 16;
    } reg;
} lpis_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_bus_tgt_no_pending_trans : 16;
        unsigned int reserved_0                    : 16;
    } reg;
} lpis_crg_peristat4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_bus_ini_no_pending_trans : 32;
    } reg;
} lpis_crg_peristat5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_lpctrl_bus : 16;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved0_in : 32;
    } reg;
} lpis_crg_peristat6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved0_out : 32;
    } reg;
} lpis_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lpis_bus :  1;
        unsigned int reserved_0       : 31;
    } reg;
} lpis_crg_clkgt6_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lpis_bus :  1;
        unsigned int reserved_0       : 31;
    } reg;
} lpis_crg_clkgt6_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_lpis_bus :  1;
        unsigned int reserved_0       : 31;
    } reg;
} lpis_crg_clkgt6_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_lpis_bus :  1;
        unsigned int reserved_0       : 31;
    } reg;
} lpis_crg_clkst6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lpis_bus_n :  1;
        unsigned int reserved_0         : 31;
    } reg;
} lpis_crg_rst5_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lpis_bus_n :  1;
        unsigned int reserved_0         : 31;
    } reg;
} lpis_crg_rst5_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_lpis_bus_n :  1;
        unsigned int reserved_0         : 31;
    } reg;
} lpis_crg_rst5_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved1_in : 32;
    } reg;
} lpis_crg_peristat10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved1_out : 32;
    } reg;
} lpis_crg_perictrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bus_ref    :  1;
        unsigned int gt_clkin_ref_peri :  1;
        unsigned int reserved_0        :  1;
        unsigned int gt_pclk_actrl     :  1;
        unsigned int reserved_1        : 28;
    } reg;
} lpis_crg_clkgt10_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bus_ref    :  1;
        unsigned int gt_clkin_ref_peri :  1;
        unsigned int reserved_0        :  1;
        unsigned int gt_pclk_actrl     :  1;
        unsigned int reserved_1        : 28;
    } reg;
} lpis_crg_clkgt10_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bus_ref    :  1;
        unsigned int gt_clkin_ref_peri :  1;
        unsigned int reserved_0        :  1;
        unsigned int gt_pclk_actrl     :  1;
        unsigned int reserved_1        : 28;
    } reg;
} lpis_crg_clkgt10_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_bus_ref    :  1;
        unsigned int st_clkin_ref_peri :  1;
        unsigned int reserved_0        :  1;
        unsigned int st_pclk_actrl     :  1;
        unsigned int reserved_1        : 28;
    } reg;
} lpis_crg_clkst10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_actrl_n :  1;
        unsigned int reserved_0      : 31;
    } reg;
} lpis_crg_rst10_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_actrl_n :  1;
        unsigned int reserved_0      : 31;
    } reg;
} lpis_crg_rst10_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_actrl_n :  1;
        unsigned int reserved_0      : 31;
    } reg;
} lpis_crg_rst10_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_pclk_lpis_bus_gpll_div  :  1;
        unsigned int div_pclk_lpis_bus_gpll        :  6;
        unsigned int sc_gt_pclk_lpis_bus_lppll_div :  1;
        unsigned int div_pclk_lpis_bus_lppll       :  6;
        unsigned int reserved_0                    :  2;
        unsigned int _bm_                          : 16;
    } reg;
} lpis_crg_clkdiv10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lpis_bus_gpll_div  :  1;
        unsigned int div_clk_lpis_bus_gpll        :  6;
        unsigned int sc_gt_clk_lpis_bus_lppll_div :  1;
        unsigned int div_clk_lpis_bus_lppll       :  6;
        unsigned int reserved_0                   :  2;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_crg_clkdiv11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_ip_lms :  1;
        unsigned int div_clk_ip_lms   :  6;
        unsigned int reserved_0       :  9;
        unsigned int _bm_             : 16;
    } reg;
} lpis_crg_clkdiv12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_pclk_crg_lpctrl_gpll_div  :  1;
        unsigned int div_pclk_crg_lpctrl_gpll        :  6;
        unsigned int sc_gt_pclk_crg_lpctrl_lppll_div :  1;
        unsigned int div_pclk_crg_lpctrl_lppll       :  6;
        unsigned int reserved_0                      :  2;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_crg_clkdiv13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_bus_ref :  1;
        unsigned int div_clk_bus_ref   : 12;
        unsigned int reserved_0        :  3;
        unsigned int _bm_              : 16;
    } reg;
} lpis_crg_clkdiv14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_bus_ref_h :  1;
        unsigned int div_clk_bus_ref_h   :  2;
        unsigned int reserved_0          : 13;
        unsigned int _bm_                : 16;
    } reg;
} lpis_crg_clkdiv15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_pclk_lpis_bus   :  2;
        unsigned int sel_pclk_crg_lpctrl :  2;
        unsigned int sel_clk_bus_ref     :  1;
        unsigned int sel_clk_bus_ref_pre :  1;
        unsigned int reserved_0          : 10;
        unsigned int _bm_                : 16;
    } reg;
} lpis_crg_clksel10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved2_in : 32;
    } reg;
} lpis_crg_peristat15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved2_out : 32;
    } reg;
} lpis_crg_perictrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_lpisbus                 :  1;
        unsigned int gt_clk_lpis_dcdr_lpisbus           :  1;
        unsigned int gt_clk_mfw_dcdr_lpisbus            :  1;
        unsigned int gt_clk_lpctrl_lpisbus              :  1;
        unsigned int gt_clk_xrse_ao_stm_mon             :  1;
        unsigned int gt_pclk_xrse_ao_stm                :  1;
        unsigned int gt_clk_peri2lpis_dbg_atb           :  1;
        unsigned int gt_clk_peri2lpis_dbg_apb           :  1;
        unsigned int gt_clk_dbg2mfwdcdr_djtag_abrg_mst  :  1;
        unsigned int gt_clk_dbg2lpisdcdr_djtag_abrg_mst :  1;
        unsigned int gt_clk_lpis_bus_debug_ao           :  1;
        unsigned int gt_clk_debug_ao_atb                :  1;
        unsigned int gt_clk_stm_iptest_xrse             :  1;
        unsigned int gt_clk_ppll1_sh                    :  1;
        unsigned int gt_clk_hss1                        :  1;
        unsigned int gt_pclk_crg_lpis2hss1              :  1;
        unsigned int gt_clk_xrse                        :  1;
        unsigned int gt_clk_debug_auth_xrse             :  1;
        unsigned int gt_pclk_xrse_ao_xrse               :  1;
        unsigned int gt_pclk_crg_lpis2peri              :  1;
        unsigned int gt_pclk_crg_lpctrl                 :  1;
        unsigned int gt_pclk_crg_senhub                 :  1;
        unsigned int gt_clk_ip_lms                      :  1;
        unsigned int gt_pclk_lpis_dma                   :  1;
        unsigned int gt_pclk_ipc_s                      :  1;
        unsigned int gt_clk_lpis_bus_sh                 :  1;
        unsigned int gt_clk_lpis_bus                    :  1;
        unsigned int gt_clk_lppll_sh                    :  1;
        unsigned int gt_clk_gpll_sh                     :  1;
        unsigned int gt_clk_lpis_dma                    :  1;
        unsigned int gt_clk_bisr                        :  1;
        unsigned int gt_clk_lpctrl                      :  1;
    } reg;
} lpis_crg_clkgt16_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_lpisbus                 :  1;
        unsigned int gt_clk_lpis_dcdr_lpisbus           :  1;
        unsigned int gt_clk_mfw_dcdr_lpisbus            :  1;
        unsigned int gt_clk_lpctrl_lpisbus              :  1;
        unsigned int gt_clk_xrse_ao_stm_mon             :  1;
        unsigned int gt_pclk_xrse_ao_stm                :  1;
        unsigned int gt_clk_peri2lpis_dbg_atb           :  1;
        unsigned int gt_clk_peri2lpis_dbg_apb           :  1;
        unsigned int gt_clk_dbg2mfwdcdr_djtag_abrg_mst  :  1;
        unsigned int gt_clk_dbg2lpisdcdr_djtag_abrg_mst :  1;
        unsigned int gt_clk_lpis_bus_debug_ao           :  1;
        unsigned int gt_clk_debug_ao_atb                :  1;
        unsigned int gt_clk_stm_iptest_xrse             :  1;
        unsigned int gt_clk_ppll1_sh                    :  1;
        unsigned int gt_clk_hss1                        :  1;
        unsigned int gt_pclk_crg_lpis2hss1              :  1;
        unsigned int gt_clk_xrse                        :  1;
        unsigned int gt_clk_debug_auth_xrse             :  1;
        unsigned int gt_pclk_xrse_ao_xrse               :  1;
        unsigned int gt_pclk_crg_lpis2peri              :  1;
        unsigned int gt_pclk_crg_lpctrl                 :  1;
        unsigned int gt_pclk_crg_senhub                 :  1;
        unsigned int gt_clk_ip_lms                      :  1;
        unsigned int gt_pclk_lpis_dma                   :  1;
        unsigned int gt_pclk_ipc_s                      :  1;
        unsigned int gt_clk_lpis_bus_sh                 :  1;
        unsigned int gt_clk_lpis_bus                    :  1;
        unsigned int gt_clk_lppll_sh                    :  1;
        unsigned int gt_clk_gpll_sh                     :  1;
        unsigned int gt_clk_lpis_dma                    :  1;
        unsigned int gt_clk_bisr                        :  1;
        unsigned int gt_clk_lpctrl                      :  1;
    } reg;
} lpis_crg_clkgt16_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_lms_lpisbus                 :  1;
        unsigned int gt_clk_lpis_dcdr_lpisbus           :  1;
        unsigned int gt_clk_mfw_dcdr_lpisbus            :  1;
        unsigned int gt_clk_lpctrl_lpisbus              :  1;
        unsigned int gt_clk_xrse_ao_stm_mon             :  1;
        unsigned int gt_pclk_xrse_ao_stm                :  1;
        unsigned int gt_clk_peri2lpis_dbg_atb           :  1;
        unsigned int gt_clk_peri2lpis_dbg_apb           :  1;
        unsigned int gt_clk_dbg2mfwdcdr_djtag_abrg_mst  :  1;
        unsigned int gt_clk_dbg2lpisdcdr_djtag_abrg_mst :  1;
        unsigned int gt_clk_lpis_bus_debug_ao           :  1;
        unsigned int gt_clk_debug_ao_atb                :  1;
        unsigned int gt_clk_stm_iptest_xrse             :  1;
        unsigned int gt_clk_ppll1_sh                    :  1;
        unsigned int gt_clk_hss1                        :  1;
        unsigned int gt_pclk_crg_lpis2hss1              :  1;
        unsigned int gt_clk_xrse                        :  1;
        unsigned int gt_clk_debug_auth_xrse             :  1;
        unsigned int gt_pclk_xrse_ao_xrse               :  1;
        unsigned int gt_pclk_crg_lpis2peri              :  1;
        unsigned int gt_pclk_crg_lpctrl                 :  1;
        unsigned int gt_pclk_crg_senhub                 :  1;
        unsigned int gt_clk_ip_lms                      :  1;
        unsigned int gt_pclk_lpis_dma                   :  1;
        unsigned int gt_pclk_ipc_s                      :  1;
        unsigned int gt_clk_lpis_bus_sh                 :  1;
        unsigned int gt_clk_lpis_bus                    :  1;
        unsigned int gt_clk_lppll_sh                    :  1;
        unsigned int gt_clk_gpll_sh                     :  1;
        unsigned int gt_clk_lpis_dma                    :  1;
        unsigned int gt_clk_bisr                        :  1;
        unsigned int gt_clk_lpctrl                      :  1;
    } reg;
} lpis_crg_clkgt16_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_lms_lpisbus                 :  1;
        unsigned int st_clk_lpis_dcdr_lpisbus           :  1;
        unsigned int st_clk_mfw_dcdr_lpisbus            :  1;
        unsigned int st_clk_lpctrl_lpisbus              :  1;
        unsigned int st_clk_xrse_ao_stm_mon             :  1;
        unsigned int st_pclk_xrse_ao_stm                :  1;
        unsigned int st_clk_peri2lpis_dbg_atb           :  1;
        unsigned int st_clk_peri2lpis_dbg_apb           :  1;
        unsigned int st_clk_dbg2mfwdcdr_djtag_abrg_mst  :  1;
        unsigned int st_clk_dbg2lpisdcdr_djtag_abrg_mst :  1;
        unsigned int st_clk_lpis_bus_debug_ao           :  1;
        unsigned int st_clk_debug_ao_atb                :  1;
        unsigned int st_clk_stm_iptest_xrse             :  1;
        unsigned int st_clk_ppll1_sh                    :  1;
        unsigned int st_clk_hss1                        :  1;
        unsigned int st_pclk_crg_lpis2hss1              :  1;
        unsigned int st_clk_xrse                        :  1;
        unsigned int st_clk_debug_auth_xrse             :  1;
        unsigned int st_pclk_xrse_ao_xrse               :  1;
        unsigned int st_pclk_crg_lpis2peri              :  1;
        unsigned int st_pclk_crg_lpctrl                 :  1;
        unsigned int st_pclk_crg_senhub                 :  1;
        unsigned int st_clk_ip_lms                      :  1;
        unsigned int st_pclk_lpis_dma                   :  1;
        unsigned int st_pclk_ipc_s                      :  1;
        unsigned int st_clk_lpis_bus_sh                 :  1;
        unsigned int st_clk_lpis_bus                    :  1;
        unsigned int st_clk_lppll_sh                    :  1;
        unsigned int st_clk_gpll_sh                     :  1;
        unsigned int st_clk_lpis_dma                    :  1;
        unsigned int st_clk_bisr                        :  1;
        unsigned int st_clk_lpctrl                      :  1;
    } reg;
} lpis_crg_clkst16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_systick_lpis2sh  :  1;
        unsigned int gt_clk_debug_apb_sh     :  1;
        unsigned int gt_clk_debug_apb_lpctrl :  1;
        unsigned int gt_clk_debug_ao_apb     :  1;
        unsigned int gt_clk_debug_atb_sh     :  1;
        unsigned int gt_clkin_ref_sh         :  1;
        unsigned int gt_clk_debug_atb_lpctrl :  1;
        unsigned int reserved_0              : 25;
    } reg;
} lpis_crg_clkgt17_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_systick_lpis2sh  :  1;
        unsigned int gt_clk_debug_apb_sh     :  1;
        unsigned int gt_clk_debug_apb_lpctrl :  1;
        unsigned int gt_clk_debug_ao_apb     :  1;
        unsigned int gt_clk_debug_atb_sh     :  1;
        unsigned int gt_clkin_ref_sh         :  1;
        unsigned int gt_clk_debug_atb_lpctrl :  1;
        unsigned int reserved_0              : 25;
    } reg;
} lpis_crg_clkgt17_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_systick_lpis2sh  :  1;
        unsigned int gt_clk_debug_apb_sh     :  1;
        unsigned int gt_clk_debug_apb_lpctrl :  1;
        unsigned int gt_clk_debug_ao_apb     :  1;
        unsigned int gt_clk_debug_atb_sh     :  1;
        unsigned int gt_clkin_ref_sh         :  1;
        unsigned int gt_clk_debug_atb_lpctrl :  1;
        unsigned int reserved_0              : 25;
    } reg;
} lpis_crg_clkgt17_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_systick_lpis2sh  :  1;
        unsigned int st_clk_debug_apb_sh     :  1;
        unsigned int st_clk_debug_apb_lpctrl :  1;
        unsigned int st_clk_debug_ao_apb     :  1;
        unsigned int st_clk_debug_atb_sh     :  1;
        unsigned int st_clkin_ref_sh         :  1;
        unsigned int st_clk_debug_atb_lpctrl :  1;
        unsigned int reserved_0              : 25;
    } reg;
} lpis_crg_clkst17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrse_ao_stm_mon_n :  1;
        unsigned int ip_prst_xrse_ao_stm_n    :  1;
        unsigned int ip_rst_debug_ao_n        :  1;
        unsigned int ip_rst_hss1_crg_n        :  1;
        unsigned int ip_rst_hss1_n            :  1;
        unsigned int ip_rst_hss2_crg_n        :  1;
        unsigned int ip_rst_hss2_n            :  1;
        unsigned int ip_prst_lpis_dma_n       :  1;
        unsigned int ip_prst_ipc_s_n          :  1;
        unsigned int ip_rst_lpis_bus_n        :  1;
        unsigned int reserved_0               :  1;
        unsigned int ip_rst_sh_n              :  1;
        unsigned int ip_rst_sh_crg_n          :  1;
        unsigned int ip_rst_xrse_crg_n        :  1;
        unsigned int ip_rst_xrse_n            :  1;
        unsigned int reserved_1               : 17;
    } reg;
} lpis_crg_rst16_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrse_ao_stm_mon_n :  1;
        unsigned int ip_prst_xrse_ao_stm_n    :  1;
        unsigned int ip_rst_debug_ao_n        :  1;
        unsigned int ip_rst_hss1_crg_n        :  1;
        unsigned int ip_rst_hss1_n            :  1;
        unsigned int ip_rst_hss2_crg_n        :  1;
        unsigned int ip_rst_hss2_n            :  1;
        unsigned int ip_prst_lpis_dma_n       :  1;
        unsigned int ip_prst_ipc_s_n          :  1;
        unsigned int ip_rst_lpis_bus_n        :  1;
        unsigned int reserved_0               :  1;
        unsigned int ip_rst_sh_n              :  1;
        unsigned int ip_rst_sh_crg_n          :  1;
        unsigned int ip_rst_xrse_crg_n        :  1;
        unsigned int ip_rst_xrse_n            :  1;
        unsigned int reserved_1               : 17;
    } reg;
} lpis_crg_rst16_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrse_ao_stm_mon_n :  1;
        unsigned int ip_prst_xrse_ao_stm_n    :  1;
        unsigned int ip_rst_debug_ao_n        :  1;
        unsigned int ip_rst_hss1_crg_n        :  1;
        unsigned int ip_rst_hss1_n            :  1;
        unsigned int ip_rst_hss2_crg_n        :  1;
        unsigned int ip_rst_hss2_n            :  1;
        unsigned int ip_prst_lpis_dma_n       :  1;
        unsigned int ip_prst_ipc_s_n          :  1;
        unsigned int ip_rst_lpis_bus_n        :  1;
        unsigned int reserved_0               :  1;
        unsigned int ip_rst_sh_n              :  1;
        unsigned int ip_rst_sh_crg_n          :  1;
        unsigned int ip_rst_xrse_crg_n        :  1;
        unsigned int ip_rst_xrse_n            :  1;
        unsigned int reserved_1               : 17;
    } reg;
} lpis_crg_rst16_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_mbit_lock :  1;
        unsigned int reserved_0     : 31;
    } reg;
} lpis_crg_perictrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_ppll1_sh :  1;
        unsigned int div_clk_ppll1_sh   :  6;
        unsigned int reserved_0         :  9;
        unsigned int _bm_               : 16;
    } reg;
} lpis_crg_clkdiv20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_hss1_gpll_div :  1;
        unsigned int div_clk_hss1_gpll       :  6;
        unsigned int sc_gt_clk_debug_ao_apb  :  1;
        unsigned int div_clk_debug_ao_apb    :  6;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} lpis_crg_clkdiv21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_xrse_gpll_div  :  1;
        unsigned int div_clk_xrse_gpll        :  6;
        unsigned int sc_gt_clk_hss1_lppll_div :  1;
        unsigned int div_clk_hss1_lppll       :  6;
        unsigned int reserved_0               :  2;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_crg_clkdiv22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_systick_lpis2sh :  1;
        unsigned int div_clk_systick_lpis2sh   :  8;
        unsigned int sc_gt_clk_bisr            :  1;
        unsigned int div_clk_bisr              :  6;
        unsigned int _bm_                      : 16;
    } reg;
} lpis_crg_clkdiv23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lppll_sh :  1;
        unsigned int div_clk_lppll_sh   :  6;
        unsigned int sc_gt_clk_gpll_sh  :  1;
        unsigned int div_clk_gpll_sh    :  6;
        unsigned int reserved_0         :  2;
        unsigned int _bm_               : 16;
    } reg;
} lpis_crg_clkdiv24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_xrse_ao_lppll :  1;
        unsigned int div_clk_xrse_ao_lppll   :  6;
        unsigned int sc_gt_clk_debug_ao_atb  :  1;
        unsigned int div_clk_debug_ao_atb    :  6;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} lpis_crg_clkdiv25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_lpctrl_gpll_div  :  1;
        unsigned int div_clk_lpctrl_gpll        :  6;
        unsigned int sc_gt_clk_lpctrl_lppll_div :  1;
        unsigned int div_clk_lpctrl_lppll       :  6;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} lpis_crg_clkdiv26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_stm_iptest_xrse :  1;
        unsigned int div_clk_stm_iptest_xrse   :  6;
        unsigned int reserved_0                :  9;
        unsigned int _bm_                      : 16;
    } reg;
} lpis_crg_clkdiv27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_lpis_bus     :  2;
        unsigned int sel_clk_bisr_sw      :  2;
        unsigned int sel_clk_lpctrl       :  2;
        unsigned int sel_clk_debug_ao_apb :  2;
        unsigned int sel_clk_hss1         :  2;
        unsigned int sel_clk_xrse         :  1;
        unsigned int sel_clk_xrse_ao      :  1;
        unsigned int sel_clk_xrse_ao_stm  :  1;
        unsigned int reserved_0           :  3;
        unsigned int _bm_                 : 16;
    } reg;
} lpis_crg_clksel20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_lpis_xrse_ao_stm_bypass :  1;
        unsigned int clkrst_flag_lpis_ipc_s_bypass       :  1;
        unsigned int clkrst_flag_lpis_ipc_ns_bypass      :  1;
        unsigned int clkrst_flag_lpis_actrl_bypass       :  1;
        unsigned int clkrst_flag_lpis_uart12_bypass      :  1;
        unsigned int clkrst_flag_xrse_debug_auth_bypass  :  1;
        unsigned int clkrst_flag_debug_sys_ao_bypass     :  1;
        unsigned int clkrst_flag_hss1_crg_bypass         :  1;
        unsigned int clkrst_flag_lpis_i2c29_bypass       :  1;
        unsigned int clkrst_flag_lpis_i2c28_bypass       :  1;
        unsigned int clkrst_flag_lpis_dma_bypass         :  1;
        unsigned int clkrst_flag_lpis_spinlock_bypass    :  1;
        unsigned int clkrst_flag_senhub_crg_bypass       :  1;
        unsigned int clkrst_flag_audio_crg_bypass        :  1;
        unsigned int clkrst_flag_hss2_crg_bypass         :  1;
        unsigned int clkrst_flag_lpctrl2pericrg_bypass   :  1;
        unsigned int clkrst_flag_lpis_lms_dcdr_bypass    :  1;
        unsigned int reserved_0                          : 15;
    } reg;
} lpis_crg_peristat20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_sctrl_pclk_lpis_bus_lppll_div_bypass   :  1;
        unsigned int autogt_sctrl_clk_lpis_bus_lppll_div_bypass    :  1;
        unsigned int autogt_sctrl_clk_lpctrl_lppll_div_bypass      :  1;
        unsigned int autogt_sctrl_clkin_ref_peri_bypass            :  1;
        unsigned int autogt_sctrl_pclk_crg_lpis2peri_bypass        :  1;
        unsigned int autogt_sctrl_pclk_crg_lpctrl_lppll_div_bypass :  1;
        unsigned int autogt_sctrl_clk_hss1_lppll_div_bypass        :  1;
        unsigned int autogt_sctrl_clk_hss1_doze_bypass             :  1;
        unsigned int reserved_0                                    : 24;
    } reg;
} lpis_crg_perictrl19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_sctrl_pclk_lpis_bus_bypass   :  1;
        unsigned int sel_sctrl_clk_lpis_bus_bypass    :  1;
        unsigned int sel_sctrl_clk_lpctrl_bypass      :  1;
        unsigned int sel_sctrl_pclk_crg_lpctrl_bypass :  1;
        unsigned int sel_sctrl_clk_hss1_bypass        :  1;
        unsigned int reserved_0                       : 27;
    } reg;
} lpis_crg_perictrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} lpis_crg_perictrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_lpctrl_m3_bypass         :  1;
        unsigned int lpctrl_bus_no_pending_trans_bypass :  1;
        unsigned int reserved_0                         : 30;
    } reg;
} lpis_crg_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_lpctrl_bus     : 10;
        unsigned int debounce_out_lpctrl_bus    : 10;
        unsigned int debounce_bypass_lpctrl_bus :  1;
        unsigned int reserved_0                 : 10;
        unsigned int autofs_en_lpctrl_bus       :  1;
    } reg;
} lpis_crg_autofsctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_lpctrl_gpll  :  6;
        unsigned int div_auto_clk_lpctrl_lppll :  6;
        unsigned int reserved_0                : 20;
    } reg;
} lpis_crg_autofsctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_bus_tgt_no_pending_trans_bypass        : 16;
        unsigned int idle_flag_lpis_dma_bypass                   :  1;
        unsigned int idle_flag_lpis_spi15_dma_bypass             :  1;
        unsigned int idle_flag_lpis_spi16_dma_bypass             :  1;
        unsigned int idle_flag_debug_sys_bypass                  :  1;
        unsigned int lpctrl2lpis_bus_no_pending_trans_bypass     :  1;
        unsigned int sys02lpis_cfg_tgt_no_pending_trans_bypass   :  1;
        unsigned int audio2lpis_data_tgt_no_pending_trans_bypass :  1;
        unsigned int audio2lpis_cfg_tgt_no_pending_trans_bypass  :  1;
        unsigned int audio2lpis_rt_tgt_no_pending_trans_bypass   :  1;
        unsigned int sh2lpis_cfg_tgt_no_pending_trans_bypass     :  1;
        unsigned int sh2lpis_data_tgt_no_pending_trans_bypass    :  1;
        unsigned int reserved_0                                  :  5;
    } reg;
} lpis_crg_autofsctrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_bus_ini_no_pending_trans_bypass : 32;
    } reg;
} lpis_crg_autofsctrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_lpis_bus     : 10;
        unsigned int debounce_out_lpis_bus    : 10;
        unsigned int debounce_bypass_lpis_bus :  1;
        unsigned int reserved_0               : 10;
        unsigned int autofs_en_lpis_bus       :  1;
    } reg;
} lpis_crg_autofsctrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_lpis_bus_gpll  :  6;
        unsigned int div_auto_clk_lpis_bus_lppll :  6;
        unsigned int reserved_0                  : 20;
    } reg;
} lpis_crg_autofsctrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved3_in : 32;
    } reg;
} lpis_crg_peristat21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_crg_reserved3_out : 32;
    } reg;
} lpis_crg_perictrl18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ver_end    : 32;
    } reg;
} lpis_crg_version_t;

#endif
