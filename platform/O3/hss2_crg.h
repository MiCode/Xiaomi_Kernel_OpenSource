/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for hss2_crg
 *
 */

#ifndef __HSS2_CRG_REGIF_H__
#define __HSS2_CRG_REGIF_H__

#define HSS2_CRG_CLKGT0_SET               0x0000
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_DATA_SHIFT                                 0
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE0_SHIFT                                1
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE1_SHIFT                                2
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE2_SHIFT                                3
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_PCIE3_SHIFT                                4
#define HSS2_CRG_CLKGT0_SET_GT_CLK_HSS2_NOC_SDIO_SHIFT                                 5
#define HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB0_APB_SHIFT                                6
#define HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB1_APB_SHIFT                                7
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_MST_SHIFT                                8
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_SLV_SHIFT                                9
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE0_AUX_SHIFT                                     10
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE0_FW_SHIFT                                      11
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_MST_SHIFT                                12
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_SLV_SHIFT                                13
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE1_AUX_SHIFT                                     14
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE1_FW_SHIFT                                      15
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_MST_SHIFT                                16
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_SLV_SHIFT                                17
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE2_AUX_SHIFT                                     18
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE2_FW_SHIFT                                      19
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_MST_SHIFT                                20
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_SLV_SHIFT                                21
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE3_AUX_SHIFT                                     22
#define HSS2_CRG_CLKGT0_SET_GT_CLK_PCIE3_FW_SHIFT                                      23
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE0_AXI_ABRG_MST_SHIFT                           24
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE1_AXI_ABRG_MST_SHIFT                           25
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE2_AXI_ABRG_MST_SHIFT                           26
#define HSS2_CRG_CLKGT0_SET_GT_ACLK_PCIE3_AXI_ABRG_MST_SHIFT                           27
#define HSS2_CRG_CLKGT0_CLR               0x0004
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_DATA_SHIFT                                 0
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_PCIE0_SHIFT                                1
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_PCIE1_SHIFT                                2
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_PCIE2_SHIFT                                3
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_PCIE3_SHIFT                                4
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_HSS2_NOC_SDIO_SHIFT                                 5
#define HSS2_CRG_CLKGT0_CLR_GT_PCLK_PCIE_SUB0_APB_SHIFT                                6
#define HSS2_CRG_CLKGT0_CLR_GT_PCLK_PCIE_SUB1_APB_SHIFT                                7
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE0_AXI_MST_SHIFT                                8
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE0_AXI_SLV_SHIFT                                9
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE0_AUX_SHIFT                                     10
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE0_FW_SHIFT                                      11
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE1_AXI_MST_SHIFT                                12
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE1_AXI_SLV_SHIFT                                13
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE1_AUX_SHIFT                                     14
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE1_FW_SHIFT                                      15
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE2_AXI_MST_SHIFT                                16
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE2_AXI_SLV_SHIFT                                17
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE2_AUX_SHIFT                                     18
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE2_FW_SHIFT                                      19
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE3_AXI_MST_SHIFT                                20
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE3_AXI_SLV_SHIFT                                21
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE3_AUX_SHIFT                                     22
#define HSS2_CRG_CLKGT0_CLR_GT_CLK_PCIE3_FW_SHIFT                                      23
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE0_AXI_ABRG_MST_SHIFT                           24
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE1_AXI_ABRG_MST_SHIFT                           25
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE2_AXI_ABRG_MST_SHIFT                           26
#define HSS2_CRG_CLKGT0_CLR_GT_ACLK_PCIE3_AXI_ABRG_MST_SHIFT                           27
#define HSS2_CRG_CLKGT0_READ              0x0008
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_DATA_SHIFT                                0
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_DATA_MASK                                 0x00000001
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE0_SHIFT                               1
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE0_MASK                                0x00000002
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE1_SHIFT                               2
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE1_MASK                                0x00000004
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE2_SHIFT                               3
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE2_MASK                                0x00000008
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE3_SHIFT                               4
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_PCIE3_MASK                                0x00000010
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_SDIO_SHIFT                                5
#define HSS2_CRG_CLKGT0_READ_GT_CLK_HSS2_NOC_SDIO_MASK                                 0x00000020
#define HSS2_CRG_CLKGT0_READ_GT_PCLK_PCIE_SUB0_APB_SHIFT                               6
#define HSS2_CRG_CLKGT0_READ_GT_PCLK_PCIE_SUB0_APB_MASK                                0x00000040
#define HSS2_CRG_CLKGT0_READ_GT_PCLK_PCIE_SUB1_APB_SHIFT                               7
#define HSS2_CRG_CLKGT0_READ_GT_PCLK_PCIE_SUB1_APB_MASK                                0x00000080
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_MST_SHIFT                               8
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_MST_MASK                                0x00000100
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_SLV_SHIFT                               9
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_SLV_MASK                                0x00000200
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE0_AUX_SHIFT                                    10
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE0_AUX_MASK                                     0x00000400
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE0_FW_SHIFT                                     11
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE0_FW_MASK                                      0x00000800
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_MST_SHIFT                               12
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_MST_MASK                                0x00001000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_SLV_SHIFT                               13
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_SLV_MASK                                0x00002000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE1_AUX_SHIFT                                    14
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE1_AUX_MASK                                     0x00004000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE1_FW_SHIFT                                     15
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE1_FW_MASK                                      0x00008000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_MST_SHIFT                               16
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_MST_MASK                                0x00010000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_SLV_SHIFT                               17
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_SLV_MASK                                0x00020000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE2_AUX_SHIFT                                    18
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE2_AUX_MASK                                     0x00040000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE2_FW_SHIFT                                     19
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE2_FW_MASK                                      0x00080000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_MST_SHIFT                               20
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_MST_MASK                                0x00100000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_SLV_SHIFT                               21
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_SLV_MASK                                0x00200000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE3_AUX_SHIFT                                    22
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE3_AUX_MASK                                     0x00400000
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE3_FW_SHIFT                                     23
#define HSS2_CRG_CLKGT0_READ_GT_CLK_PCIE3_FW_MASK                                      0x00800000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_ABRG_MST_SHIFT                          24
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE0_AXI_ABRG_MST_MASK                           0x01000000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_ABRG_MST_SHIFT                          25
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE1_AXI_ABRG_MST_MASK                           0x02000000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_ABRG_MST_SHIFT                          26
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE2_AXI_ABRG_MST_MASK                           0x04000000
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_ABRG_MST_SHIFT                          27
#define HSS2_CRG_CLKGT0_READ_GT_ACLK_PCIE3_AXI_ABRG_MST_MASK                           0x08000000
#define HSS2_CRG_CLKST0                   0x000c
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_DATA_SHIFT                                     0
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_DATA_MASK                                      0x00000001
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE0_SHIFT                                    1
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE0_MASK                                     0x00000002
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE1_SHIFT                                    2
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE1_MASK                                     0x00000004
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE2_SHIFT                                    3
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE2_MASK                                     0x00000008
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE3_SHIFT                                    4
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_PCIE3_MASK                                     0x00000010
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_SDIO_SHIFT                                     5
#define HSS2_CRG_CLKST0_ST_CLK_HSS2_NOC_SDIO_MASK                                      0x00000020
#define HSS2_CRG_CLKST0_ST_PCLK_PCIE_SUB0_APB_SHIFT                                    6
#define HSS2_CRG_CLKST0_ST_PCLK_PCIE_SUB0_APB_MASK                                     0x00000040
#define HSS2_CRG_CLKST0_ST_PCLK_PCIE_SUB1_APB_SHIFT                                    7
#define HSS2_CRG_CLKST0_ST_PCLK_PCIE_SUB1_APB_MASK                                     0x00000080
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_MST_SHIFT                                    8
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_MST_MASK                                     0x00000100
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_SLV_SHIFT                                    9
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_SLV_MASK                                     0x00000200
#define HSS2_CRG_CLKST0_ST_CLK_PCIE0_AUX_SHIFT                                         10
#define HSS2_CRG_CLKST0_ST_CLK_PCIE0_AUX_MASK                                          0x00000400
#define HSS2_CRG_CLKST0_ST_CLK_PCIE0_FW_SHIFT                                          11
#define HSS2_CRG_CLKST0_ST_CLK_PCIE0_FW_MASK                                           0x00000800
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_MST_SHIFT                                    12
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_MST_MASK                                     0x00001000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_SLV_SHIFT                                    13
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_SLV_MASK                                     0x00002000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE1_AUX_SHIFT                                         14
#define HSS2_CRG_CLKST0_ST_CLK_PCIE1_AUX_MASK                                          0x00004000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE1_FW_SHIFT                                          15
#define HSS2_CRG_CLKST0_ST_CLK_PCIE1_FW_MASK                                           0x00008000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_MST_SHIFT                                    16
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_MST_MASK                                     0x00010000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_SLV_SHIFT                                    17
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_SLV_MASK                                     0x00020000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE2_AUX_SHIFT                                         18
#define HSS2_CRG_CLKST0_ST_CLK_PCIE2_AUX_MASK                                          0x00040000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE2_FW_SHIFT                                          19
#define HSS2_CRG_CLKST0_ST_CLK_PCIE2_FW_MASK                                           0x00080000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_MST_SHIFT                                    20
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_MST_MASK                                     0x00100000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_SLV_SHIFT                                    21
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_SLV_MASK                                     0x00200000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE3_AUX_SHIFT                                         22
#define HSS2_CRG_CLKST0_ST_CLK_PCIE3_AUX_MASK                                          0x00400000
#define HSS2_CRG_CLKST0_ST_CLK_PCIE3_FW_SHIFT                                          23
#define HSS2_CRG_CLKST0_ST_CLK_PCIE3_FW_MASK                                           0x00800000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_ABRG_MST_SHIFT                               24
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE0_AXI_ABRG_MST_MASK                                0x01000000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_ABRG_MST_SHIFT                               25
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE1_AXI_ABRG_MST_MASK                                0x02000000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_ABRG_MST_SHIFT                               26
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE2_AXI_ABRG_MST_MASK                                0x04000000
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_ABRG_MST_SHIFT                               27
#define HSS2_CRG_CLKST0_ST_ACLK_PCIE3_AXI_ABRG_MST_MASK                                0x08000000
#define HSS2_CRG_CLKGT1_SET               0x0010
#define HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CARD_SHIFT                                     0
#define HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TX_SHIFT                                       1
#define HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CTIMER_SHIFT                                   2
#define HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TIMER_SHIFT                                    3
#define HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_BASE_SHIFT                                     4
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_SHIFT                                         5
#define HSS2_CRG_CLKGT1_SET_GT_HCLK_SDIO_SHIFT                                         6
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SCTRL_SHIFT                                   7
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_SDIO_TBU_SHIFT                                8
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE3_TBU_SHIFT                               9
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE2_TBU_SHIFT                               10
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE1_TBU_SHIFT                               11
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_PCIE0_TBU_SHIFT                               12
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_TCU_SHIFT                                     13
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_TCU_PERF_STAT_SHIFT                           14
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE3_PERF_STAT_SHIFT                              15
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE2_PERF_STAT_SHIFT                              16
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE1_PERF_STAT_SHIFT                              17
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE0_PERF_STAT_SHIFT                              18
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_TCU_TPC_SHIFT                                 19
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE3_TPC_SHIFT                                    20
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE2_TPC_SHIFT                                    21
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE1_TPC_SHIFT                                    22
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_PCIE0_TPC_SHIFT                                    23
#define HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_ABRG_MST_SHIFT                                24
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SMMU_TCU_ABRG_SLV_SHIFT                       25
#define HSS2_CRG_CLKGT1_SET_GT_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_SHIFT                     26
#define HSS2_CRG_CLKGT1_CLR               0x0014
#define HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_CARD_SHIFT                                     0
#define HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_TX_SHIFT                                       1
#define HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_CTIMER_SHIFT                                   2
#define HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_TIMER_SHIFT                                    3
#define HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_BASE_SHIFT                                     4
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_SDIO_SHIFT                                         5
#define HSS2_CRG_CLKGT1_CLR_GT_HCLK_SDIO_SHIFT                                         6
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_HSS2_SCTRL_SHIFT                                   7
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_SDIO_TBU_SHIFT                                8
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_PCIE3_TBU_SHIFT                               9
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_PCIE2_TBU_SHIFT                               10
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_PCIE1_TBU_SHIFT                               11
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_PCIE0_TBU_SHIFT                               12
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_TCU_SHIFT                                     13
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_HSS2_TCU_PERF_STAT_SHIFT                           14
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE3_PERF_STAT_SHIFT                              15
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE2_PERF_STAT_SHIFT                              16
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE1_PERF_STAT_SHIFT                              17
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE0_PERF_STAT_SHIFT                              18
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_HSS2_TCU_TPC_SHIFT                                 19
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE3_TPC_SHIFT                                    20
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE2_TPC_SHIFT                                    21
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE1_TPC_SHIFT                                    22
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_PCIE0_TPC_SHIFT                                    23
#define HSS2_CRG_CLKGT1_CLR_GT_ACLK_SDIO_ABRG_MST_SHIFT                                24
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_HSS2_SMMU_TCU_ABRG_SLV_SHIFT                       25
#define HSS2_CRG_CLKGT1_CLR_GT_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_SHIFT                     26
#define HSS2_CRG_CLKGT1_READ              0x0018
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_CARD_SHIFT                                    0
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_CARD_MASK                                     0x00000001
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_TX_SHIFT                                      1
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_TX_MASK                                       0x00000002
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_CTIMER_SHIFT                                  2
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_CTIMER_MASK                                   0x00000004
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_TIMER_SHIFT                                   3
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_TIMER_MASK                                    0x00000008
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_BASE_SHIFT                                    4
#define HSS2_CRG_CLKGT1_READ_GT_CLK_SDIO_BASE_MASK                                     0x00000010
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_SDIO_SHIFT                                        5
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_SDIO_MASK                                         0x00000020
#define HSS2_CRG_CLKGT1_READ_GT_HCLK_SDIO_SHIFT                                        6
#define HSS2_CRG_CLKGT1_READ_GT_HCLK_SDIO_MASK                                         0x00000040
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SCTRL_SHIFT                                  7
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SCTRL_MASK                                   0x00000080
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_SDIO_TBU_SHIFT                               8
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_SDIO_TBU_MASK                                0x00000100
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE3_TBU_SHIFT                              9
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE3_TBU_MASK                               0x00000200
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE2_TBU_SHIFT                              10
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE2_TBU_MASK                               0x00000400
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE1_TBU_SHIFT                              11
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE1_TBU_MASK                               0x00000800
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE0_TBU_SHIFT                              12
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_PCIE0_TBU_MASK                               0x00001000
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_TCU_SHIFT                                    13
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_HSS2_TCU_MASK                                     0x00002000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_TCU_PERF_STAT_SHIFT                          14
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_TCU_PERF_STAT_MASK                           0x00004000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE3_PERF_STAT_SHIFT                             15
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE3_PERF_STAT_MASK                              0x00008000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE2_PERF_STAT_SHIFT                             16
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE2_PERF_STAT_MASK                              0x00010000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE1_PERF_STAT_SHIFT                             17
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE1_PERF_STAT_MASK                              0x00020000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE0_PERF_STAT_SHIFT                             18
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE0_PERF_STAT_MASK                              0x00040000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_TCU_TPC_SHIFT                                19
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_TCU_TPC_MASK                                 0x00080000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE3_TPC_SHIFT                                   20
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE3_TPC_MASK                                    0x00100000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE2_TPC_SHIFT                                   21
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE2_TPC_MASK                                    0x00200000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE1_TPC_SHIFT                                   22
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE1_TPC_MASK                                    0x00400000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE0_TPC_SHIFT                                   23
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_PCIE0_TPC_MASK                                    0x00800000
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_SDIO_ABRG_MST_SHIFT                               24
#define HSS2_CRG_CLKGT1_READ_GT_ACLK_SDIO_ABRG_MST_MASK                                0x01000000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SMMU_TCU_ABRG_SLV_SHIFT                      25
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SMMU_TCU_ABRG_SLV_MASK                       0x02000000
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_SHIFT                    26
#define HSS2_CRG_CLKGT1_READ_GT_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_MASK                     0x04000000
#define HSS2_CRG_CLKST1                   0x001c
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_CARD_SHIFT                                         0
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_CARD_MASK                                          0x00000001
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_TX_SHIFT                                           1
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_TX_MASK                                            0x00000002
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_CTIMER_SHIFT                                       2
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_CTIMER_MASK                                        0x00000004
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_TIMER_SHIFT                                        3
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_TIMER_MASK                                         0x00000008
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_BASE_SHIFT                                         4
#define HSS2_CRG_CLKST1_ST_CLK_SDIO_BASE_MASK                                          0x00000010
#define HSS2_CRG_CLKST1_ST_ACLK_SDIO_SHIFT                                             5
#define HSS2_CRG_CLKST1_ST_ACLK_SDIO_MASK                                              0x00000020
#define HSS2_CRG_CLKST1_ST_HCLK_SDIO_SHIFT                                             6
#define HSS2_CRG_CLKST1_ST_HCLK_SDIO_MASK                                              0x00000040
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SCTRL_SHIFT                                       7
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SCTRL_MASK                                        0x00000080
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_SDIO_TBU_SHIFT                                    8
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_SDIO_TBU_MASK                                     0x00000100
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE3_TBU_SHIFT                                   9
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE3_TBU_MASK                                    0x00000200
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE2_TBU_SHIFT                                   10
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE2_TBU_MASK                                    0x00000400
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE1_TBU_SHIFT                                   11
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE1_TBU_MASK                                    0x00000800
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE0_TBU_SHIFT                                   12
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_PCIE0_TBU_MASK                                    0x00001000
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_TCU_SHIFT                                         13
#define HSS2_CRG_CLKST1_ST_ACLK_HSS2_TCU_MASK                                          0x00002000
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_TCU_PERF_STAT_SHIFT                               14
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_TCU_PERF_STAT_MASK                                0x00004000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE3_PERF_STAT_SHIFT                                  15
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE3_PERF_STAT_MASK                                   0x00008000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE2_PERF_STAT_SHIFT                                  16
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE2_PERF_STAT_MASK                                   0x00010000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE1_PERF_STAT_SHIFT                                  17
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE1_PERF_STAT_MASK                                   0x00020000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE0_PERF_STAT_SHIFT                                  18
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE0_PERF_STAT_MASK                                   0x00040000
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_TCU_TPC_SHIFT                                     19
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_TCU_TPC_MASK                                      0x00080000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE3_TPC_SHIFT                                        20
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE3_TPC_MASK                                         0x00100000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE2_TPC_SHIFT                                        21
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE2_TPC_MASK                                         0x00200000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE1_TPC_SHIFT                                        22
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE1_TPC_MASK                                         0x00400000
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE0_TPC_SHIFT                                        23
#define HSS2_CRG_CLKST1_ST_PCLK_PCIE0_TPC_MASK                                         0x00800000
#define HSS2_CRG_CLKST1_ST_ACLK_SDIO_ABRG_MST_SHIFT                                    24
#define HSS2_CRG_CLKST1_ST_ACLK_SDIO_ABRG_MST_MASK                                     0x01000000
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SMMU_TCU_ABRG_SLV_SHIFT                           25
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SMMU_TCU_ABRG_SLV_MASK                            0x02000000
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_SHIFT                         26
#define HSS2_CRG_CLKST1_ST_PCLK_HSS2_SMMU_SCTRL_ABRG_SLV_MASK                          0x04000000
#define HSS2_CRG_RST0_SET                 0x0020
#define HSS2_CRG_RST0_SET_IP_RST_PCIE0_POWER_UP_N_SHIFT                                0
#define HSS2_CRG_RST0_SET_IP_RST_PCIE0_MUXD_AUX_N_SHIFT                                1
#define HSS2_CRG_RST0_SET_IP_RST_PCIE0_AUX_N_SHIFT                                     2
#define HSS2_CRG_RST0_SET_IP_RST_PCIE1_POWER_UP_N_SHIFT                                3
#define HSS2_CRG_RST0_SET_IP_RST_PCIE1_MUXD_AUX_N_SHIFT                                4
#define HSS2_CRG_RST0_SET_IP_RST_PCIE1_AUX_N_SHIFT                                     5
#define HSS2_CRG_RST0_SET_IP_RST_PCIE2_POWER_UP_N_SHIFT                                6
#define HSS2_CRG_RST0_SET_IP_RST_PCIE2_MUXD_AUX_N_SHIFT                                7
#define HSS2_CRG_RST0_SET_IP_RST_PCIE2_AUX_N_SHIFT                                     8
#define HSS2_CRG_RST0_SET_IP_RST_PCIE3_POWER_UP_N_SHIFT                                9
#define HSS2_CRG_RST0_SET_IP_RST_PCIE3_MUXD_AUX_N_SHIFT                                10
#define HSS2_CRG_RST0_SET_IP_RST_PCIE3_AUX_N_SHIFT                                     11
#define HSS2_CRG_RST0_SET_IP_PRST_PCIE_SUB0_APB_N_SHIFT                                12
#define HSS2_CRG_RST0_SET_IP_PRST_PCIE_SUB1_APB_N_SHIFT                                13
#define HSS2_CRG_RST0_SET_IP_ARST_PCIE0_TIMEOUT_N_SHIFT                                14
#define HSS2_CRG_RST0_SET_IP_ARST_PCIE1_TIMEOUT_N_SHIFT                                15
#define HSS2_CRG_RST0_SET_IP_ARST_PCIE2_TIMEOUT_N_SHIFT                                16
#define HSS2_CRG_RST0_SET_IP_ARST_PCIE3_TIMEOUT_N_SHIFT                                17
#define HSS2_CRG_RST0_CLR                 0x0024
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE0_POWER_UP_N_SHIFT                                0
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE0_MUXD_AUX_N_SHIFT                                1
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE0_AUX_N_SHIFT                                     2
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE1_POWER_UP_N_SHIFT                                3
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE1_MUXD_AUX_N_SHIFT                                4
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE1_AUX_N_SHIFT                                     5
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE2_POWER_UP_N_SHIFT                                6
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE2_MUXD_AUX_N_SHIFT                                7
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE2_AUX_N_SHIFT                                     8
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE3_POWER_UP_N_SHIFT                                9
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE3_MUXD_AUX_N_SHIFT                                10
#define HSS2_CRG_RST0_CLR_IP_RST_PCIE3_AUX_N_SHIFT                                     11
#define HSS2_CRG_RST0_CLR_IP_PRST_PCIE_SUB0_APB_N_SHIFT                                12
#define HSS2_CRG_RST0_CLR_IP_PRST_PCIE_SUB1_APB_N_SHIFT                                13
#define HSS2_CRG_RST0_CLR_IP_ARST_PCIE0_TIMEOUT_N_SHIFT                                14
#define HSS2_CRG_RST0_CLR_IP_ARST_PCIE1_TIMEOUT_N_SHIFT                                15
#define HSS2_CRG_RST0_CLR_IP_ARST_PCIE2_TIMEOUT_N_SHIFT                                16
#define HSS2_CRG_RST0_CLR_IP_ARST_PCIE3_TIMEOUT_N_SHIFT                                17
#define HSS2_CRG_RST0_READ                0x0028
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_POWER_UP_N_SHIFT                               0
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_POWER_UP_N_MASK                                0x00000001
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_MUXD_AUX_N_SHIFT                               1
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_MUXD_AUX_N_MASK                                0x00000002
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_AUX_N_SHIFT                                    2
#define HSS2_CRG_RST0_READ_IP_RST_PCIE0_AUX_N_MASK                                     0x00000004
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_POWER_UP_N_SHIFT                               3
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_POWER_UP_N_MASK                                0x00000008
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_MUXD_AUX_N_SHIFT                               4
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_MUXD_AUX_N_MASK                                0x00000010
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_AUX_N_SHIFT                                    5
#define HSS2_CRG_RST0_READ_IP_RST_PCIE1_AUX_N_MASK                                     0x00000020
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_POWER_UP_N_SHIFT                               6
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_POWER_UP_N_MASK                                0x00000040
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_MUXD_AUX_N_SHIFT                               7
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_MUXD_AUX_N_MASK                                0x00000080
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_AUX_N_SHIFT                                    8
#define HSS2_CRG_RST0_READ_IP_RST_PCIE2_AUX_N_MASK                                     0x00000100
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_POWER_UP_N_SHIFT                               9
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_POWER_UP_N_MASK                                0x00000200
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_MUXD_AUX_N_SHIFT                               10
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_MUXD_AUX_N_MASK                                0x00000400
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_AUX_N_SHIFT                                    11
#define HSS2_CRG_RST0_READ_IP_RST_PCIE3_AUX_N_MASK                                     0x00000800
#define HSS2_CRG_RST0_READ_IP_PRST_PCIE_SUB0_APB_N_SHIFT                               12
#define HSS2_CRG_RST0_READ_IP_PRST_PCIE_SUB0_APB_N_MASK                                0x00001000
#define HSS2_CRG_RST0_READ_IP_PRST_PCIE_SUB1_APB_N_SHIFT                               13
#define HSS2_CRG_RST0_READ_IP_PRST_PCIE_SUB1_APB_N_MASK                                0x00002000
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE0_TIMEOUT_N_SHIFT                               14
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE0_TIMEOUT_N_MASK                                0x00004000
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE1_TIMEOUT_N_SHIFT                               15
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE1_TIMEOUT_N_MASK                                0x00008000
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE2_TIMEOUT_N_SHIFT                               16
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE2_TIMEOUT_N_MASK                                0x00010000
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE3_TIMEOUT_N_SHIFT                               17
#define HSS2_CRG_RST0_READ_IP_ARST_PCIE3_TIMEOUT_N_MASK                                0x00020000
#define HSS2_CRG_RST1_SET                 0x0030
#define HSS2_CRG_RST1_SET_IP_RST_SDIO_RX_N_SHIFT                                       0
#define HSS2_CRG_RST1_SET_IP_RST_SDIO_TX_N_SHIFT                                       1
#define HSS2_CRG_RST1_SET_IP_RST_SDIO_CTIMER_N_SHIFT                                   2
#define HSS2_CRG_RST1_SET_IP_RST_SDIO_TIMER_N_SHIFT                                    3
#define HSS2_CRG_RST1_SET_IP_RST_SDIO_BASE_N_SHIFT                                     4
#define HSS2_CRG_RST1_SET_IP_ARST_SDIO_N_SHIFT                                         5
#define HSS2_CRG_RST1_SET_IP_HRST_SDIO_N_SHIFT                                         6
#define HSS2_CRG_RST1_SET_IP_PRST_HSS2_SCTRL_N_SHIFT                                   7
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_SDIO_TBU_N_SHIFT                                8
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_PCIE3_TBU_N_SHIFT                               9
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_PCIE2_TBU_N_SHIFT                               10
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_PCIE1_TBU_N_SHIFT                               11
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_PCIE0_TBU_N_SHIFT                               12
#define HSS2_CRG_RST1_SET_IP_ARST_HSS2_TCU_N_SHIFT                                     13
#define HSS2_CRG_RST1_CLR                 0x0034
#define HSS2_CRG_RST1_CLR_IP_RST_SDIO_RX_N_SHIFT                                       0
#define HSS2_CRG_RST1_CLR_IP_RST_SDIO_TX_N_SHIFT                                       1
#define HSS2_CRG_RST1_CLR_IP_RST_SDIO_CTIMER_N_SHIFT                                   2
#define HSS2_CRG_RST1_CLR_IP_RST_SDIO_TIMER_N_SHIFT                                    3
#define HSS2_CRG_RST1_CLR_IP_RST_SDIO_BASE_N_SHIFT                                     4
#define HSS2_CRG_RST1_CLR_IP_ARST_SDIO_N_SHIFT                                         5
#define HSS2_CRG_RST1_CLR_IP_HRST_SDIO_N_SHIFT                                         6
#define HSS2_CRG_RST1_CLR_IP_PRST_HSS2_SCTRL_N_SHIFT                                   7
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_SDIO_TBU_N_SHIFT                                8
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_PCIE3_TBU_N_SHIFT                               9
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_PCIE2_TBU_N_SHIFT                               10
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_PCIE1_TBU_N_SHIFT                               11
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_PCIE0_TBU_N_SHIFT                               12
#define HSS2_CRG_RST1_CLR_IP_ARST_HSS2_TCU_N_SHIFT                                     13
#define HSS2_CRG_RST1_READ                0x0038
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_RX_N_SHIFT                                      0
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_RX_N_MASK                                       0x00000001
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_TX_N_SHIFT                                      1
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_TX_N_MASK                                       0x00000002
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_CTIMER_N_SHIFT                                  2
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_CTIMER_N_MASK                                   0x00000004
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_TIMER_N_SHIFT                                   3
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_TIMER_N_MASK                                    0x00000008
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_BASE_N_SHIFT                                    4
#define HSS2_CRG_RST1_READ_IP_RST_SDIO_BASE_N_MASK                                     0x00000010
#define HSS2_CRG_RST1_READ_IP_ARST_SDIO_N_SHIFT                                        5
#define HSS2_CRG_RST1_READ_IP_ARST_SDIO_N_MASK                                         0x00000020
#define HSS2_CRG_RST1_READ_IP_HRST_SDIO_N_SHIFT                                        6
#define HSS2_CRG_RST1_READ_IP_HRST_SDIO_N_MASK                                         0x00000040
#define HSS2_CRG_RST1_READ_IP_PRST_HSS2_SCTRL_N_SHIFT                                  7
#define HSS2_CRG_RST1_READ_IP_PRST_HSS2_SCTRL_N_MASK                                   0x00000080
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_SDIO_TBU_N_SHIFT                               8
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_SDIO_TBU_N_MASK                                0x00000100
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE3_TBU_N_SHIFT                              9
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE3_TBU_N_MASK                               0x00000200
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE2_TBU_N_SHIFT                              10
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE2_TBU_N_MASK                               0x00000400
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE1_TBU_N_SHIFT                              11
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE1_TBU_N_MASK                               0x00000800
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE0_TBU_N_SHIFT                              12
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_PCIE0_TBU_N_MASK                               0x00001000
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_TCU_N_SHIFT                                    13
#define HSS2_CRG_RST1_READ_IP_ARST_HSS2_TCU_N_MASK                                     0x00002000
#define HSS2_CRG_CLKDIV0                  0x0040
#define HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_CFG_SHIFT                                    0
#define HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_CFG_MASK                                     0x0000003f
#define HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_DATA_SHIFT                                   6
#define HSS2_CRG_CLKDIV0_DIV_CLK_HSS2_NOC_DATA_MASK                                    0x00000fc0
#define HSS2_CRG_CLKDIV0_SC_GT_CLK_HSS2_NOC_DATA_SHIFT                                 12
#define HSS2_CRG_CLKDIV0_SC_GT_CLK_HSS2_NOC_DATA_MASK                                  0x00001000
#define HSS2_CRG_CLKDIV1                  0x0050
#define HSS2_CRG_CLKDIV1_DIV_CLK_PCIE0_FW_SHIFT                                        0
#define HSS2_CRG_CLKDIV1_DIV_CLK_PCIE0_FW_MASK                                         0x0000003f
#define HSS2_CRG_CLKDIV1_DIV_HCLK_SDIO_SHIFT                                           6
#define HSS2_CRG_CLKDIV1_DIV_HCLK_SDIO_MASK                                            0x00000fc0
#define HSS2_CRG_CLKDIV1_SC_GT_CLK_PCIE0_FW_SHIFT                                      12
#define HSS2_CRG_CLKDIV1_SC_GT_CLK_PCIE0_FW_MASK                                       0x00001000
#define HSS2_CRG_CLKDIV1_SC_GT_HCLK_SDIO_SHIFT                                         13
#define HSS2_CRG_CLKDIV1_SC_GT_HCLK_SDIO_MASK                                          0x00002000
#define HSS2_CRG_CLKDIV1_SC_GT_CLK_SDIO_TX_SHIFT                                       14
#define HSS2_CRG_CLKDIV1_SC_GT_CLK_SDIO_TX_MASK                                        0x00004000
#define HSS2_CRG_CLKDIV2                  0x0060
#define HSS2_CRG_CLKDIV2_DIV_ACLK_XGMAC_AXI_SHIFT                                      0
#define HSS2_CRG_CLKDIV2_DIV_ACLK_XGMAC_AXI_MASK                                       0x0000003f
#define HSS2_CRG_CLKDIV2_SC_GT_ACLK_XGMAC_AXI_SHIFT                                    12
#define HSS2_CRG_CLKDIV2_SC_GT_ACLK_XGMAC_AXI_MASK                                     0x00001000
#define HSS2_CRG_CLKST3                   0x0070
#define HSS2_CRG_CLKST3_DIV_DONE_ACLK_XGMAC_AXI_DIV_SHIFT                              1
#define HSS2_CRG_CLKST3_DIV_DONE_ACLK_XGMAC_AXI_DIV_MASK                               0x00000002
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_PCIE0_FW_SHIFT                                    2
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_PCIE0_FW_MASK                                     0x00000004
#define HSS2_CRG_CLKST3_DIV_DONE_HCLK_SDIO_SHIFT                                       3
#define HSS2_CRG_CLKST3_DIV_DONE_HCLK_SDIO_MASK                                        0x00000008
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_CFG_SHIFT                                4
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_CFG_MASK                                 0x00000010
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_DATA_SHIFT                               5
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_HSS2_NOC_DATA_MASK                                0x00000020
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_SDIO_TX_DIV0_SHIFT                                6
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_SDIO_TX_DIV0_MASK                                 0x00000040
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_SDIO_TX_DIV1_SHIFT                                7
#define HSS2_CRG_CLKST3_DIV_DONE_CLK_SDIO_TX_DIV1_MASK                                 0x00000080
#define HSS2_CRG_HSS2CTRL0                0x0080
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE0_FW_BYPASS_SHIFT                               0
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE0_FW_BYPASS_MASK                                0x00000001
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE1_FW_BYPASS_SHIFT                               1
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE1_FW_BYPASS_MASK                                0x00000002
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE2_FW_BYPASS_SHIFT                               2
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE2_FW_BYPASS_MASK                                0x00000004
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE3_FW_BYPASS_SHIFT                               3
#define HSS2_CRG_HSS2CTRL0_REQ_CLK_PCIE3_FW_BYPASS_MASK                                0x00000008
#define HSS2_CRG_HSS2CTRL0_SDIO_ACLK_EN_BYPASS_SHIFT                                   4
#define HSS2_CRG_HSS2CTRL0_SDIO_ACLK_EN_BYPASS_MASK                                    0x00000010
#define HSS2_CRG_HSS2CTRL0_SDIO_BASE_CLK_EN_BYPASS_SHIFT                               5
#define HSS2_CRG_HSS2CTRL0_SDIO_BASE_CLK_EN_BYPASS_MASK                                0x00000020
#define HSS2_CRG_HSS2CTRL0_SDIO_TX_CLK_EN_BYPASS_SHIFT                                 6
#define HSS2_CRG_HSS2CTRL0_SDIO_TX_CLK_EN_BYPASS_MASK                                  0x00000040
#define HSS2_CRG_HSS2CTRL0_SDIO_CLK2CARD_ON_BYPASS_SHIFT                               7
#define HSS2_CRG_HSS2CTRL0_SDIO_CLK2CARD_ON_BYPASS_MASK                                0x00000080
#define HSS2_CRG_HSS2STAT0                0x0084
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE0_FW_SHIFT                                      0
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE0_FW_MASK                                       0x00000001
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE1_FW_SHIFT                                      1
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE1_FW_MASK                                       0x00000002
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE2_FW_SHIFT                                      2
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE2_FW_MASK                                       0x00000004
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE3_FW_SHIFT                                      3
#define HSS2_CRG_HSS2STAT0_REQ_CLK_PCIE3_FW_MASK                                       0x00000008
#define HSS2_CRG_HSS2STAT0_SDIO_ACLK_EN_SHIFT                                          4
#define HSS2_CRG_HSS2STAT0_SDIO_ACLK_EN_MASK                                           0x00000010
#define HSS2_CRG_HSS2STAT0_SDIO_BASE_CLK_EN_SHIFT                                      5
#define HSS2_CRG_HSS2STAT0_SDIO_BASE_CLK_EN_MASK                                       0x00000020
#define HSS2_CRG_HSS2STAT0_SDIO_TX_CLK_EN_SHIFT                                        6
#define HSS2_CRG_HSS2STAT0_SDIO_TX_CLK_EN_MASK                                         0x00000040
#define HSS2_CRG_HSS2STAT0_SDIO_CLK2CARD_ON_SHIFT                                      7
#define HSS2_CRG_HSS2STAT0_SDIO_CLK2CARD_ON_MASK                                       0x00000080
#define HSS2_CRG_HSS2CTRL1                0x0090
#define HSS2_CRG_HSS2CTRL1_SEL_CLK_HSS2_PLL_TEST_SHIFT                                 0
#define HSS2_CRG_HSS2CTRL1_SEL_CLK_HSS2_PLL_TEST_MASK                                  0x00000001
#define HSS2_CRG_CLKGT2_SET               0x00a0
#define HSS2_CRG_CLKGT2_SET_GT_PCLK_HSS2_SUB_CRG_SHIFT                                 0
#define HSS2_CRG_CLKGT2_SET_GT_CLK_HSS2_SUB_NOC_CFG_SHIFT                              1
#define HSS2_CRG_CLKGT2_CLR               0x00a4
#define HSS2_CRG_CLKGT2_CLR_GT_PCLK_HSS2_SUB_CRG_SHIFT                                 0
#define HSS2_CRG_CLKGT2_CLR_GT_CLK_HSS2_SUB_NOC_CFG_SHIFT                              1
#define HSS2_CRG_CLKGT2_READ              0x00a8
#define HSS2_CRG_CLKGT2_READ_GT_PCLK_HSS2_SUB_CRG_SHIFT                                0
#define HSS2_CRG_CLKGT2_READ_GT_PCLK_HSS2_SUB_CRG_MASK                                 0x00000001
#define HSS2_CRG_CLKGT2_READ_GT_CLK_HSS2_SUB_NOC_CFG_SHIFT                             1
#define HSS2_CRG_CLKGT2_READ_GT_CLK_HSS2_SUB_NOC_CFG_MASK                              0x00000002
#define HSS2_CRG_CLKST2                   0x00ac
#define HSS2_CRG_CLKST2_ST_PCLK_HSS2_SUB_CRG_SHIFT                                     0
#define HSS2_CRG_CLKST2_ST_PCLK_HSS2_SUB_CRG_MASK                                      0x00000001
#define HSS2_CRG_CLKST2_ST_CLK_HSS2_SUB_NOC_CFG_SHIFT                                  1
#define HSS2_CRG_CLKST2_ST_CLK_HSS2_SUB_NOC_CFG_MASK                                   0x00000002
#define HSS2_CRG_RST2_SET                 0x00b0
#define HSS2_CRG_RST2_SET_IP_RST_HSS2_SUB_N_SHIFT                                      0
#define HSS2_CRG_RST2_SET_IP_RST_HSS2_SUB_CRG_N_SHIFT                                  1
#define HSS2_CRG_RST2_CLR                 0x00b4
#define HSS2_CRG_RST2_CLR_IP_RST_HSS2_SUB_N_SHIFT                                      0
#define HSS2_CRG_RST2_CLR_IP_RST_HSS2_SUB_CRG_N_SHIFT                                  1
#define HSS2_CRG_RST2_READ                0x00b8
#define HSS2_CRG_RST2_READ_IP_RST_HSS2_SUB_N_SHIFT                                     0
#define HSS2_CRG_RST2_READ_IP_RST_HSS2_SUB_N_MASK                                      0x00000001
#define HSS2_CRG_RST2_READ_IP_RST_HSS2_SUB_CRG_N_SHIFT                                 1
#define HSS2_CRG_RST2_READ_IP_RST_HSS2_SUB_CRG_N_MASK                                  0x00000002
#define HSS2_CRG_HSS2CTRL2                0x00c0
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SUB_CRG_BYPASS_SHIFT                       0
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SUB_CRG_BYPASS_MASK                        0x00000001
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TCU_CTRL_BYPASS_SHIFT                      1
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TCU_CTRL_BYPASS_MASK                       0x00000002
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SCTRL_BYPASS_SHIFT                         2
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SCTRL_BYPASS_MASK                          0x00000004
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE3_TPC_BYPASS_SHIFT                          3
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE3_TPC_BYPASS_MASK                           0x00000008
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE2_TPC_BYPASS_SHIFT                          4
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE2_TPC_BYPASS_MASK                           0x00000010
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE1_TPC_BYPASS_SHIFT                          5
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE1_TPC_BYPASS_MASK                           0x00000020
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE0_TPC_BYPASS_SHIFT                          6
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE0_TPC_BYPASS_MASK                           0x00000040
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TCU_TPC_BYPASS_SHIFT                       7
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TCU_TPC_BYPASS_MASK                        0x00000080
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SMMU_CTRL_BYPASS_SHIFT                     8
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SMMU_CTRL_BYPASS_MASK                      0x00000100
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SUBTOP_IOCP_BYPASS_SHIFT                   9
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_SUBTOP_IOCP_BYPASS_MASK                    0x00000200
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TOP_IOCP_BYPASS_SHIFT                      10
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_HSS2_TOP_IOCP_BYPASS_MASK                       0x00000400
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE3_CTRL_DBI_BYPASS_SHIFT                     11
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE3_CTRL_DBI_BYPASS_MASK                      0x00000800
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE2_CTRL_DBI_BYPASS_SHIFT                     12
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE2_CTRL_DBI_BYPASS_MASK                      0x00001000
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE_SUB1_BYPASS_SHIFT                          13
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE_SUB1_BYPASS_MASK                           0x00002000
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE1_CTRL_DBI_BYPASS_SHIFT                     14
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE1_CTRL_DBI_BYPASS_MASK                      0x00004000
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE0_CTRL_DBI_BYPASS_SHIFT                     15
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE0_CTRL_DBI_BYPASS_MASK                      0x00008000
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE_SUB0_BYPASS_SHIFT                          16
#define HSS2_CRG_HSS2CTRL2_CLKRST_FLAG_PCIE_SUB0_BYPASS_MASK                           0x00010000
#define HSS2_CRG_CLKDIV3                  0x00d0
#define HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE0_AXI_SHIFT                                      0
#define HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE0_AXI_MASK                                       0x0000003f
#define HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE1_AXI_SHIFT                                      6
#define HSS2_CRG_CLKDIV3_DIV_ACLK_PCIE1_AXI_MASK                                       0x00000fc0
#define HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE0_AXI_SHIFT                                    12
#define HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE0_AXI_MASK                                     0x00001000
#define HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE1_AXI_SHIFT                                    13
#define HSS2_CRG_CLKDIV3_SC_GT_ACLK_PCIE1_AXI_MASK                                     0x00002000
#define HSS2_CRG_CLKDIV4                  0x00e0
#define HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE2_AXI_SHIFT                                      0
#define HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE2_AXI_MASK                                       0x0000003f
#define HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE3_AXI_SHIFT                                      6
#define HSS2_CRG_CLKDIV4_DIV_ACLK_PCIE3_AXI_MASK                                       0x00000fc0
#define HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE2_AXI_SHIFT                                    12
#define HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE2_AXI_MASK                                     0x00001000
#define HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE3_AXI_SHIFT                                    13
#define HSS2_CRG_CLKDIV4_SC_GT_ACLK_PCIE3_AXI_MASK                                     0x00002000
#define HSS2_CRG_CLKDIV5                  0x00f0
#define HSS2_CRG_CLKDIV5_DIV_ACLK_PCIE4_AXI_SHIFT                                      0
#define HSS2_CRG_CLKDIV5_DIV_ACLK_PCIE4_AXI_MASK                                       0x0000003f
#define HSS2_CRG_CLKDIV5_SC_GT_ACLK_PCIE4_AXI_SHIFT                                    6
#define HSS2_CRG_CLKDIV5_SC_GT_ACLK_PCIE4_AXI_MASK                                     0x00000040
#define HSS2_CRG_CLKST4                   0x00f4
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE0_AXI_MST_SHIFT                              0
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE0_AXI_MST_MASK                               0x00000001
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE1_AXI_MST_SHIFT                              1
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE1_AXI_MST_MASK                               0x00000002
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE2_AXI_MST_SHIFT                              2
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE2_AXI_MST_MASK                               0x00000004
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE3_AXI_MST_SHIFT                              3
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE3_AXI_MST_MASK                               0x00000008
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE4_AXI_DIV_SHIFT                              4
#define HSS2_CRG_CLKST4_DIV_DONE_ACLK_PCIE4_AXI_DIV_MASK                               0x00000010
#define HSS2_CRG_AUTOFSCTRL0              0x0100
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_SDIO_CFG_BYPASS_SHIFT                  0
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_SDIO_CFG_BYPASS_MASK                   0x00000001
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_ETH_CFG_BYPASS_SHIFT                   1
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_ETH_CFG_BYPASS_MASK                    0x00000002
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE4_CFG_BYPASS_SHIFT                 2
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE4_CFG_BYPASS_MASK                  0x00000004
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE3_CFG_BYPASS_SHIFT                 3
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE3_CFG_BYPASS_MASK                  0x00000008
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE2_CFG_BYPASS_SHIFT                 4
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE2_CFG_BYPASS_MASK                  0x00000010
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE1_CFG_BYPASS_SHIFT                 5
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE1_CFG_BYPASS_MASK                  0x00000020
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE0_CFG_BYPASS_SHIFT                 6
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_PCIE0_CFG_BYPASS_MASK                  0x00000040
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TCU_CFG_BYPASS_SHIFT                       7
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TCU_CFG_BYPASS_MASK                        0x00000080
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_TCU_CFG_BYPASS_SHIFT                   8
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_TCU_CFG_BYPASS_MASK                    0x00000100
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_ETH_CFG_BYPASS_SHIFT                   9
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_ETH_CFG_BYPASS_MASK                    0x00000200
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE4_CFG_BYPASS_SHIFT                 10
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE4_CFG_BYPASS_MASK                  0x00000400
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE3_CFG_BYPASS_SHIFT                 11
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE3_CFG_BYPASS_MASK                  0x00000800
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE2_CFG_BYPASS_SHIFT                 12
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE2_CFG_BYPASS_MASK                  0x00001000
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE1_CFG_BYPASS_SHIFT                 13
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE1_CFG_BYPASS_MASK                  0x00002000
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE0_CFG_BYPASS_SHIFT                 14
#define HSS2_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_PCIE0_CFG_BYPASS_MASK                  0x00004000
#define HSS2_CRG_AUTOFSCTRL0_ETH_IDLE_STATE_CFG_BYPASS_SHIFT                           15
#define HSS2_CRG_AUTOFSCTRL0_ETH_IDLE_STATE_CFG_BYPASS_MASK                            0x00008000
#define HSS2_CRG_AUTOFSCTRL0_SDIO_IDLE_STATE_CFG_BYPASS_SHIFT                          16
#define HSS2_CRG_AUTOFSCTRL0_SDIO_IDLE_STATE_CFG_BYPASS_MASK                           0x00010000
#define HSS2_CRG_AUTOFSCTRL0_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT       17
#define HSS2_CRG_AUTOFSCTRL0_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK        0x01fe0000
#define HSS2_CRG_AUTOFSCTRL1              0x0104
#define HSS2_CRG_AUTOFSCTRL1_HSS2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT           0
#define HSS2_CRG_AUTOFSCTRL1_HSS2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK            0x01ffffff
#define HSS2_CRG_AUTOFSCTRL1_SYS1_HSS2_CFG_NSP_64_TGT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT 25
#define HSS2_CRG_AUTOFSCTRL1_SYS1_HSS2_CFG_NSP_64_TGT_NO_PENDING_TRANS_CFG_BYPASS_MASK  0x02000000
#define HSS2_CRG_AUTOFSCTRL2              0x0108
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_IN_HSS2_NOC_CFG_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_IN_HSS2_NOC_CFG_MASK                             0x000003ff
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_OUT_HSS2_NOC_CFG_SHIFT                           10
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_OUT_HSS2_NOC_CFG_MASK                            0x000ffc00
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_BYPASS_HSS2_NOC_CFG_SHIFT                        20
#define HSS2_CRG_AUTOFSCTRL2_DEBOUNCE_BYPASS_HSS2_NOC_CFG_MASK                         0x00100000
#define HSS2_CRG_AUTOFSCTRL2_DIV_AUTO_CLK_HSS2_NOC_CFG_SHIFT                           21
#define HSS2_CRG_AUTOFSCTRL2_DIV_AUTO_CLK_HSS2_NOC_CFG_MASK                            0x07e00000
#define HSS2_CRG_AUTOFSCTRL2_AUTOFS_EN_HSS2_NOC_CFG_SHIFT                              31
#define HSS2_CRG_AUTOFSCTRL2_AUTOFS_EN_HSS2_NOC_CFG_MASK                               0x80000000
#define HSS2_CRG_AUTOFSCTRL3              0x0110
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_SDIO_DATA_BYPASS_SHIFT                 0
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_SDIO_DATA_BYPASS_MASK                  0x00000001
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_ETH_DATA_BYPASS_SHIFT                  1
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_ETH_DATA_BYPASS_MASK                   0x00000002
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE4_DATA_BYPASS_SHIFT                2
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE4_DATA_BYPASS_MASK                 0x00000004
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE3_DATA_BYPASS_SHIFT                3
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE3_DATA_BYPASS_MASK                 0x00000008
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE2_DATA_BYPASS_SHIFT                4
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE2_DATA_BYPASS_MASK                 0x00000010
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE1_DATA_BYPASS_SHIFT                5
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE1_DATA_BYPASS_MASK                 0x00000020
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE0_DATA_BYPASS_SHIFT                6
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TBU_PCIE0_DATA_BYPASS_MASK                 0x00000040
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TCU_DATA_BYPASS_SHIFT                      7
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_SMMU_TCU_DATA_BYPASS_MASK                       0x00000080
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_TCU_DATA_BYPASS_SHIFT                  8
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_TCU_DATA_BYPASS_MASK                   0x00000100
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_ETH_DATA_BYPASS_SHIFT                  9
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_ETH_DATA_BYPASS_MASK                   0x00000200
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE4_DATA_BYPASS_SHIFT                10
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE4_DATA_BYPASS_MASK                 0x00000400
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE3_DATA_BYPASS_SHIFT                11
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE3_DATA_BYPASS_MASK                 0x00000800
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE2_DATA_BYPASS_SHIFT                12
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE2_DATA_BYPASS_MASK                 0x00001000
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE1_DATA_BYPASS_SHIFT                13
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE1_DATA_BYPASS_MASK                 0x00002000
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE0_DATA_BYPASS_SHIFT                14
#define HSS2_CRG_AUTOFSCTRL3_IDLE_FLAG_PERFSTAT_PCIE0_DATA_BYPASS_MASK                 0x00004000
#define HSS2_CRG_AUTOFSCTRL3_ETH_IDLE_STATE_DATA_BYPASS_SHIFT                          15
#define HSS2_CRG_AUTOFSCTRL3_ETH_IDLE_STATE_DATA_BYPASS_MASK                           0x00008000
#define HSS2_CRG_AUTOFSCTRL3_SDIO_IDLE_STATE_DATA_BYPASS_SHIFT                         16
#define HSS2_CRG_AUTOFSCTRL3_SDIO_IDLE_STATE_DATA_BYPASS_MASK                          0x00010000
#define HSS2_CRG_AUTOFSCTRL3_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_SHIFT      17
#define HSS2_CRG_AUTOFSCTRL3_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_MASK       0x01fe0000
#define HSS2_CRG_AUTOFSCTRL4              0x0114
#define HSS2_CRG_AUTOFSCTRL4_HSS2_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_SHIFT          0
#define HSS2_CRG_AUTOFSCTRL4_HSS2_NOC_PORT_NO_PENDING_TRANS_DATA_BYPASS_MASK           0x01ffffff
#define HSS2_CRG_AUTOFSCTRL5              0x0118
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_IN_HSS2_NOC_DATA_SHIFT                           0
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_IN_HSS2_NOC_DATA_MASK                            0x000003ff
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_OUT_HSS2_NOC_DATA_SHIFT                          10
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_OUT_HSS2_NOC_DATA_MASK                           0x000ffc00
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_BYPASS_HSS2_NOC_DATA_SHIFT                       20
#define HSS2_CRG_AUTOFSCTRL5_DEBOUNCE_BYPASS_HSS2_NOC_DATA_MASK                        0x00100000
#define HSS2_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_HSS2_NOC_DATA_SHIFT                          21
#define HSS2_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_HSS2_NOC_DATA_MASK                           0x07e00000
#define HSS2_CRG_AUTOFSCTRL5_AUTOFS_EN_HSS2_NOC_DATA_SHIFT                             31
#define HSS2_CRG_AUTOFSCTRL5_AUTOFS_EN_HSS2_NOC_DATA_MASK                              0x80000000
#define HSS2_CRG_AUTOFSCTRL6              0x0120
#define HSS2_CRG_AUTOFSCTRL6_AUTOFS_BYPASS_HSS2_NOC_CFG_SHIFT                          0
#define HSS2_CRG_AUTOFSCTRL6_AUTOFS_BYPASS_HSS2_NOC_CFG_MASK                           0x0000ffff
#define HSS2_CRG_AUTOFSCTRL7              0x0130
#define HSS2_CRG_AUTOFSCTRL7_AUTOFS_BYPASS_HSS2_NOC_DATA_SHIFT                         0
#define HSS2_CRG_AUTOFSCTRL7_AUTOFS_BYPASS_HSS2_NOC_DATA_MASK                          0x0000ffff
#define HSS2_CRG_AUTOFSCTRL8              0x0140
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_SDIO_SHIFT                             0
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_SDIO_MASK                              0x00000001
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_ETH_SHIFT                              1
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_ETH_MASK                               0x00000002
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE4_SHIFT                            2
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE4_MASK                             0x00000004
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE3_SHIFT                            3
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE3_MASK                             0x00000008
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE2_SHIFT                            4
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE2_MASK                             0x00000010
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE1_SHIFT                            5
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE1_MASK                             0x00000020
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE0_SHIFT                            6
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TBU_PCIE0_MASK                             0x00000040
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TCU_SHIFT                                  7
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_SMMU_TCU_MASK                                   0x00000080
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_ETH_SHIFT                              8
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_ETH_MASK                               0x00000100
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE4_SHIFT                            9
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE4_MASK                             0x00000200
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE3_SHIFT                            10
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE3_MASK                             0x00000400
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE2_SHIFT                            11
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE2_MASK                             0x00000800
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE1_SHIFT                            12
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE1_MASK                             0x00001000
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE0_SHIFT                            13
#define HSS2_CRG_AUTOFSCTRL8_IDLE_FLAG_PERFSTAT_PCIE0_MASK                             0x00002000
#define HSS2_CRG_AUTOFSCTRL8_ETH_IDLE_STATE_SHIFT                                      14
#define HSS2_CRG_AUTOFSCTRL8_ETH_IDLE_STATE_MASK                                       0x00004000
#define HSS2_CRG_AUTOFSCTRL8_SDIO_IDLE_STATE_SHIFT                                     15
#define HSS2_CRG_AUTOFSCTRL8_SDIO_IDLE_STATE_MASK                                      0x00008000
#define HSS2_CRG_AUTOFSCTRL9              0x0150
#define HSS2_CRG_AUTOFSCTRL9_HSS2_PCIE0_CFG_NO_PENDING_TRANS_AXI_BYPASS_SHIFT          0
#define HSS2_CRG_AUTOFSCTRL9_HSS2_PCIE0_CFG_NO_PENDING_TRANS_AXI_BYPASS_MASK           0x00000001
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_SHIFT            1
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_MASK             0x00000002
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_SHIFT            2
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_MASK             0x00000004
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_DOZE_REQ_AXI_BYPASS_SHIFT                           3
#define HSS2_CRG_AUTOFSCTRL9_PCIE0_DOZE_REQ_AXI_BYPASS_MASK                            0x00000008
#define HSS2_CRG_AUTOFSCTRL9_IDLE_FLAG_PERFSTAT_PCIE0_AXI_BYPASS_SHIFT                 4
#define HSS2_CRG_AUTOFSCTRL9_IDLE_FLAG_PERFSTAT_PCIE0_AXI_BYPASS_MASK                  0x00000010
#define HSS2_CRG_AUTOFSCTRL9_IDLE_FLAG_SMMU_TBU_PCIE0_AXI_BYPASS_SHIFT                 5
#define HSS2_CRG_AUTOFSCTRL9_IDLE_FLAG_SMMU_TBU_PCIE0_AXI_BYPASS_MASK                  0x00000020
#define HSS2_CRG_AUTOFSCTRL10             0x0154
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_IN_PCIE0_AXI_SHIFT                              0
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_IN_PCIE0_AXI_MASK                               0x000003ff
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_OUT_PCIE0_AXI_SHIFT                             10
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_OUT_PCIE0_AXI_MASK                              0x000ffc00
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_BYPASS_PCIE0_AXI_SHIFT                          20
#define HSS2_CRG_AUTOFSCTRL10_DEBOUNCE_BYPASS_PCIE0_AXI_MASK                           0x00100000
#define HSS2_CRG_AUTOFSCTRL10_DIV_AUTO_ACLK_PCIE0_AXI_SHIFT                            21
#define HSS2_CRG_AUTOFSCTRL10_DIV_AUTO_ACLK_PCIE0_AXI_MASK                             0x07e00000
#define HSS2_CRG_AUTOFSCTRL10_AUTOFS_EN_PCIE0_AXI_SHIFT                                31
#define HSS2_CRG_AUTOFSCTRL10_AUTOFS_EN_PCIE0_AXI_MASK                                 0x80000000
#define HSS2_CRG_AUTOFSCTRL11             0x0158
#define HSS2_CRG_AUTOFSCTRL11_AUTOFS_BYPASS_PCIE0_AXI_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL11_AUTOFS_BYPASS_PCIE0_AXI_MASK                             0x0000ffff
#define HSS2_CRG_AUTOFSCTRL12             0x0160
#define HSS2_CRG_AUTOFSCTRL12_HSS2_PCIE1_CFG_NO_PENDING_TRANS_AXI_BYPASS_SHIFT         0
#define HSS2_CRG_AUTOFSCTRL12_HSS2_PCIE1_CFG_NO_PENDING_TRANS_AXI_BYPASS_MASK          0x00000001
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_SHIFT           1
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_MASK            0x00000002
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_SHIFT           2
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_MASK            0x00000004
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_DOZE_REQ_AXI_BYPASS_SHIFT                          3
#define HSS2_CRG_AUTOFSCTRL12_PCIE1_DOZE_REQ_AXI_BYPASS_MASK                           0x00000008
#define HSS2_CRG_AUTOFSCTRL12_IDLE_FLAG_PERFSTAT_PCIE1_AXI_BYPASS_SHIFT                4
#define HSS2_CRG_AUTOFSCTRL12_IDLE_FLAG_PERFSTAT_PCIE1_AXI_BYPASS_MASK                 0x00000010
#define HSS2_CRG_AUTOFSCTRL12_IDLE_FLAG_SMMU_TBU_PCIE1_AXI_BYPASS_SHIFT                5
#define HSS2_CRG_AUTOFSCTRL12_IDLE_FLAG_SMMU_TBU_PCIE1_AXI_BYPASS_MASK                 0x00000020
#define HSS2_CRG_AUTOFSCTRL13             0x0164
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_IN_PCIE1_AXI_SHIFT                              0
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_IN_PCIE1_AXI_MASK                               0x000003ff
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_OUT_PCIE1_AXI_SHIFT                             10
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_OUT_PCIE1_AXI_MASK                              0x000ffc00
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_BYPASS_PCIE1_AXI_SHIFT                          20
#define HSS2_CRG_AUTOFSCTRL13_DEBOUNCE_BYPASS_PCIE1_AXI_MASK                           0x00100000
#define HSS2_CRG_AUTOFSCTRL13_DIV_AUTO_ACLK_PCIE1_AXI_SHIFT                            21
#define HSS2_CRG_AUTOFSCTRL13_DIV_AUTO_ACLK_PCIE1_AXI_MASK                             0x07e00000
#define HSS2_CRG_AUTOFSCTRL13_AUTOFS_EN_PCIE1_AXI_SHIFT                                31
#define HSS2_CRG_AUTOFSCTRL13_AUTOFS_EN_PCIE1_AXI_MASK                                 0x80000000
#define HSS2_CRG_AUTOFSCTRL14             0x0168
#define HSS2_CRG_AUTOFSCTRL14_AUTOFS_BYPASS_PCIE1_AXI_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL14_AUTOFS_BYPASS_PCIE1_AXI_MASK                             0x0000ffff
#define HSS2_CRG_AUTOFSCTRL15             0x0170
#define HSS2_CRG_AUTOFSCTRL15_HSS2_PCIE2_CFG_NO_PENDING_TRANS_AXI_BYPASS_SHIFT         0
#define HSS2_CRG_AUTOFSCTRL15_HSS2_PCIE2_CFG_NO_PENDING_TRANS_AXI_BYPASS_MASK          0x00000001
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_SHIFT           1
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_MASK            0x00000002
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_SHIFT           2
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_MASK            0x00000004
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_DOZE_REQ_AXI_BYPASS_SHIFT                          3
#define HSS2_CRG_AUTOFSCTRL15_PCIE2_DOZE_REQ_AXI_BYPASS_MASK                           0x00000008
#define HSS2_CRG_AUTOFSCTRL15_IDLE_FLAG_PERFSTAT_PCIE2_AXI_BYPASS_SHIFT                4
#define HSS2_CRG_AUTOFSCTRL15_IDLE_FLAG_PERFSTAT_PCIE2_AXI_BYPASS_MASK                 0x00000010
#define HSS2_CRG_AUTOFSCTRL15_IDLE_FLAG_SMMU_TBU_PCIE2_AXI_BYPASS_SHIFT                5
#define HSS2_CRG_AUTOFSCTRL15_IDLE_FLAG_SMMU_TBU_PCIE2_AXI_BYPASS_MASK                 0x00000020
#define HSS2_CRG_AUTOFSCTRL16             0x0174
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_IN_PCIE2_AXI_SHIFT                              0
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_IN_PCIE2_AXI_MASK                               0x000003ff
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_OUT_PCIE2_AXI_SHIFT                             10
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_OUT_PCIE2_AXI_MASK                              0x000ffc00
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_BYPASS_PCIE2_AXI_SHIFT                          20
#define HSS2_CRG_AUTOFSCTRL16_DEBOUNCE_BYPASS_PCIE2_AXI_MASK                           0x00100000
#define HSS2_CRG_AUTOFSCTRL16_DIV_AUTO_ACLK_PCIE2_AXI_SHIFT                            21
#define HSS2_CRG_AUTOFSCTRL16_DIV_AUTO_ACLK_PCIE2_AXI_MASK                             0x07e00000
#define HSS2_CRG_AUTOFSCTRL16_AUTOFS_EN_PCIE2_AXI_SHIFT                                31
#define HSS2_CRG_AUTOFSCTRL16_AUTOFS_EN_PCIE2_AXI_MASK                                 0x80000000
#define HSS2_CRG_AUTOFSCTRL17             0x0178
#define HSS2_CRG_AUTOFSCTRL17_AUTOFS_BYPASS_PCIE2_AXI_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL17_AUTOFS_BYPASS_PCIE2_AXI_MASK                             0x0000ffff
#define HSS2_CRG_AUTOFSCTRL18             0x0180
#define HSS2_CRG_AUTOFSCTRL18_HSS2_PCIE3_CFG_NO_PENDING_TRANS_AXI_BYPASS_SHIFT         0
#define HSS2_CRG_AUTOFSCTRL18_HSS2_PCIE3_CFG_NO_PENDING_TRANS_AXI_BYPASS_MASK          0x00000001
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_SHIFT           1
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_MASK            0x00000002
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_SHIFT           2
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_MASK            0x00000004
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_DOZE_REQ_AXI_BYPASS_SHIFT                          3
#define HSS2_CRG_AUTOFSCTRL18_PCIE3_DOZE_REQ_AXI_BYPASS_MASK                           0x00000008
#define HSS2_CRG_AUTOFSCTRL18_IDLE_FLAG_PERFSTAT_PCIE3_AXI_BYPASS_SHIFT                4
#define HSS2_CRG_AUTOFSCTRL18_IDLE_FLAG_PERFSTAT_PCIE3_AXI_BYPASS_MASK                 0x00000010
#define HSS2_CRG_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU_PCIE3_AXI_BYPASS_SHIFT                5
#define HSS2_CRG_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU_PCIE3_AXI_BYPASS_MASK                 0x00000020
#define HSS2_CRG_AUTOFSCTRL20             0x0184
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_IN_PCIE3_AXI_SHIFT                              0
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_IN_PCIE3_AXI_MASK                               0x000003ff
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_OUT_PCIE3_AXI_SHIFT                             10
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_OUT_PCIE3_AXI_MASK                              0x000ffc00
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_BYPASS_PCIE3_AXI_SHIFT                          20
#define HSS2_CRG_AUTOFSCTRL20_DEBOUNCE_BYPASS_PCIE3_AXI_MASK                           0x00100000
#define HSS2_CRG_AUTOFSCTRL20_DIV_AUTO_ACLK_PCIE3_AXI_SHIFT                            21
#define HSS2_CRG_AUTOFSCTRL20_DIV_AUTO_ACLK_PCIE3_AXI_MASK                             0x07e00000
#define HSS2_CRG_AUTOFSCTRL20_AUTOFS_EN_PCIE3_AXI_SHIFT                                31
#define HSS2_CRG_AUTOFSCTRL20_AUTOFS_EN_PCIE3_AXI_MASK                                 0x80000000
#define HSS2_CRG_AUTOFSCTRL21             0x0188
#define HSS2_CRG_AUTOFSCTRL21_AUTOFS_BYPASS_PCIE3_AXI_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL21_AUTOFS_BYPASS_PCIE3_AXI_MASK                             0x0000ffff
#define HSS2_CRG_AUTOFSCTRL22             0x0190
#define HSS2_CRG_AUTOFSCTRL22_HSS2_PCIE4_CFG_NO_PENDING_TRANS_AXI_BYPASS_SHIFT         0
#define HSS2_CRG_AUTOFSCTRL22_HSS2_PCIE4_CFG_NO_PENDING_TRANS_AXI_BYPASS_MASK          0x00000001
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_SHIFT           1
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_HSS2_NO_PENDING_TRANS_W_AXI_BYPASS_MASK            0x00000002
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_SHIFT           2
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_HSS2_NO_PENDING_TRANS_R_AXI_BYPASS_MASK            0x00000004
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_DOZE_REQ_AXI_BYPASS_SHIFT                          3
#define HSS2_CRG_AUTOFSCTRL22_PCIE4_DOZE_REQ_AXI_BYPASS_MASK                           0x00000008
#define HSS2_CRG_AUTOFSCTRL22_IDLE_FLAG_PERFSTAT_PCIE4_AXI_BYPASS_SHIFT                4
#define HSS2_CRG_AUTOFSCTRL22_IDLE_FLAG_PERFSTAT_PCIE4_AXI_BYPASS_MASK                 0x00000010
#define HSS2_CRG_AUTOFSCTRL22_IDLE_FLAG_SMMU_TBU_PCIE4_AXI_BYPASS_SHIFT                5
#define HSS2_CRG_AUTOFSCTRL22_IDLE_FLAG_SMMU_TBU_PCIE4_AXI_BYPASS_MASK                 0x00000020
#define HSS2_CRG_AUTOFSCTRL23             0x0194
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_IN_PCIE4_AXI_SHIFT                              0
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_IN_PCIE4_AXI_MASK                               0x000003ff
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_OUT_PCIE4_AXI_SHIFT                             10
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_OUT_PCIE4_AXI_MASK                              0x000ffc00
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_BYPASS_PCIE4_AXI_SHIFT                          20
#define HSS2_CRG_AUTOFSCTRL23_DEBOUNCE_BYPASS_PCIE4_AXI_MASK                           0x00100000
#define HSS2_CRG_AUTOFSCTRL23_DIV_AUTO_ACLK_PCIE4_AXI_SHIFT                            21
#define HSS2_CRG_AUTOFSCTRL23_DIV_AUTO_ACLK_PCIE4_AXI_MASK                             0x07e00000
#define HSS2_CRG_AUTOFSCTRL23_AUTOFS_EN_PCIE4_AXI_SHIFT                                31
#define HSS2_CRG_AUTOFSCTRL23_AUTOFS_EN_PCIE4_AXI_MASK                                 0x80000000
#define HSS2_CRG_AUTOFSCTRL24             0x0198
#define HSS2_CRG_AUTOFSCTRL24_AUTOFS_BYPASS_PCIE4_AXI_SHIFT                            0
#define HSS2_CRG_AUTOFSCTRL24_AUTOFS_BYPASS_PCIE4_AXI_MASK                             0x0000ffff
#define HSS2_CRG_AUTOFSSTAT0              0x0200
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE0_AXI_SHIFT                                0
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE0_AXI_MASK                                 0x00000001
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE1_AXI_SHIFT                                1
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE1_AXI_MASK                                 0x00000002
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE2_AXI_SHIFT                                2
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE2_AXI_MASK                                 0x00000004
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE3_AXI_SHIFT                                3
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE3_AXI_MASK                                 0x00000008
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE4_AXI_SHIFT                                4
#define HSS2_CRG_AUTOFSSTAT0_IDLE_STATE_PCIE4_AXI_MASK                                 0x00000010
#define HSS2_CRG_VERSION                  0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss2_noc_data       :  1;
        unsigned int gt_clk_hss2_noc_pcie0      :  1;
        unsigned int gt_clk_hss2_noc_pcie1      :  1;
        unsigned int gt_clk_hss2_noc_pcie2      :  1;
        unsigned int gt_clk_hss2_noc_pcie3      :  1;
        unsigned int gt_clk_hss2_noc_sdio       :  1;
        unsigned int gt_pclk_pcie_sub0_apb      :  1;
        unsigned int gt_pclk_pcie_sub1_apb      :  1;
        unsigned int gt_aclk_pcie0_axi_mst      :  1;
        unsigned int gt_aclk_pcie0_axi_slv      :  1;
        unsigned int gt_clk_pcie0_aux           :  1;
        unsigned int gt_clk_pcie0_fw            :  1;
        unsigned int gt_aclk_pcie1_axi_mst      :  1;
        unsigned int gt_aclk_pcie1_axi_slv      :  1;
        unsigned int gt_clk_pcie1_aux           :  1;
        unsigned int gt_clk_pcie1_fw            :  1;
        unsigned int gt_aclk_pcie2_axi_mst      :  1;
        unsigned int gt_aclk_pcie2_axi_slv      :  1;
        unsigned int gt_clk_pcie2_aux           :  1;
        unsigned int gt_clk_pcie2_fw            :  1;
        unsigned int gt_aclk_pcie3_axi_mst      :  1;
        unsigned int gt_aclk_pcie3_axi_slv      :  1;
        unsigned int gt_clk_pcie3_aux           :  1;
        unsigned int gt_clk_pcie3_fw            :  1;
        unsigned int gt_aclk_pcie0_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie1_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie2_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie3_axi_abrg_mst :  1;
        unsigned int reserved_0                 :  4;
    } reg;
} hss2_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss2_noc_data       :  1;
        unsigned int gt_clk_hss2_noc_pcie0      :  1;
        unsigned int gt_clk_hss2_noc_pcie1      :  1;
        unsigned int gt_clk_hss2_noc_pcie2      :  1;
        unsigned int gt_clk_hss2_noc_pcie3      :  1;
        unsigned int gt_clk_hss2_noc_sdio       :  1;
        unsigned int gt_pclk_pcie_sub0_apb      :  1;
        unsigned int gt_pclk_pcie_sub1_apb      :  1;
        unsigned int gt_aclk_pcie0_axi_mst      :  1;
        unsigned int gt_aclk_pcie0_axi_slv      :  1;
        unsigned int gt_clk_pcie0_aux           :  1;
        unsigned int gt_clk_pcie0_fw            :  1;
        unsigned int gt_aclk_pcie1_axi_mst      :  1;
        unsigned int gt_aclk_pcie1_axi_slv      :  1;
        unsigned int gt_clk_pcie1_aux           :  1;
        unsigned int gt_clk_pcie1_fw            :  1;
        unsigned int gt_aclk_pcie2_axi_mst      :  1;
        unsigned int gt_aclk_pcie2_axi_slv      :  1;
        unsigned int gt_clk_pcie2_aux           :  1;
        unsigned int gt_clk_pcie2_fw            :  1;
        unsigned int gt_aclk_pcie3_axi_mst      :  1;
        unsigned int gt_aclk_pcie3_axi_slv      :  1;
        unsigned int gt_clk_pcie3_aux           :  1;
        unsigned int gt_clk_pcie3_fw            :  1;
        unsigned int gt_aclk_pcie0_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie1_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie2_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie3_axi_abrg_mst :  1;
        unsigned int reserved_0                 :  4;
    } reg;
} hss2_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss2_noc_data       :  1;
        unsigned int gt_clk_hss2_noc_pcie0      :  1;
        unsigned int gt_clk_hss2_noc_pcie1      :  1;
        unsigned int gt_clk_hss2_noc_pcie2      :  1;
        unsigned int gt_clk_hss2_noc_pcie3      :  1;
        unsigned int gt_clk_hss2_noc_sdio       :  1;
        unsigned int gt_pclk_pcie_sub0_apb      :  1;
        unsigned int gt_pclk_pcie_sub1_apb      :  1;
        unsigned int gt_aclk_pcie0_axi_mst      :  1;
        unsigned int gt_aclk_pcie0_axi_slv      :  1;
        unsigned int gt_clk_pcie0_aux           :  1;
        unsigned int gt_clk_pcie0_fw            :  1;
        unsigned int gt_aclk_pcie1_axi_mst      :  1;
        unsigned int gt_aclk_pcie1_axi_slv      :  1;
        unsigned int gt_clk_pcie1_aux           :  1;
        unsigned int gt_clk_pcie1_fw            :  1;
        unsigned int gt_aclk_pcie2_axi_mst      :  1;
        unsigned int gt_aclk_pcie2_axi_slv      :  1;
        unsigned int gt_clk_pcie2_aux           :  1;
        unsigned int gt_clk_pcie2_fw            :  1;
        unsigned int gt_aclk_pcie3_axi_mst      :  1;
        unsigned int gt_aclk_pcie3_axi_slv      :  1;
        unsigned int gt_clk_pcie3_aux           :  1;
        unsigned int gt_clk_pcie3_fw            :  1;
        unsigned int gt_aclk_pcie0_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie1_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie2_axi_abrg_mst :  1;
        unsigned int gt_aclk_pcie3_axi_abrg_mst :  1;
        unsigned int reserved_0                 :  4;
    } reg;
} hss2_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_hss2_noc_data       :  1;
        unsigned int st_clk_hss2_noc_pcie0      :  1;
        unsigned int st_clk_hss2_noc_pcie1      :  1;
        unsigned int st_clk_hss2_noc_pcie2      :  1;
        unsigned int st_clk_hss2_noc_pcie3      :  1;
        unsigned int st_clk_hss2_noc_sdio       :  1;
        unsigned int st_pclk_pcie_sub0_apb      :  1;
        unsigned int st_pclk_pcie_sub1_apb      :  1;
        unsigned int st_aclk_pcie0_axi_mst      :  1;
        unsigned int st_aclk_pcie0_axi_slv      :  1;
        unsigned int st_clk_pcie0_aux           :  1;
        unsigned int st_clk_pcie0_fw            :  1;
        unsigned int st_aclk_pcie1_axi_mst      :  1;
        unsigned int st_aclk_pcie1_axi_slv      :  1;
        unsigned int st_clk_pcie1_aux           :  1;
        unsigned int st_clk_pcie1_fw            :  1;
        unsigned int st_aclk_pcie2_axi_mst      :  1;
        unsigned int st_aclk_pcie2_axi_slv      :  1;
        unsigned int st_clk_pcie2_aux           :  1;
        unsigned int st_clk_pcie2_fw            :  1;
        unsigned int st_aclk_pcie3_axi_mst      :  1;
        unsigned int st_aclk_pcie3_axi_slv      :  1;
        unsigned int st_clk_pcie3_aux           :  1;
        unsigned int st_clk_pcie3_fw            :  1;
        unsigned int st_aclk_pcie0_axi_abrg_mst :  1;
        unsigned int st_aclk_pcie1_axi_abrg_mst :  1;
        unsigned int st_aclk_pcie2_axi_abrg_mst :  1;
        unsigned int st_aclk_pcie3_axi_abrg_mst :  1;
        unsigned int reserved_0                 :  4;
    } reg;
} hss2_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sdio_card                 :  1;
        unsigned int gt_clk_sdio_tx                   :  1;
        unsigned int gt_clk_sdio_ctimer               :  1;
        unsigned int gt_clk_sdio_timer                :  1;
        unsigned int gt_clk_sdio_base                 :  1;
        unsigned int gt_aclk_sdio                     :  1;
        unsigned int gt_hclk_sdio                     :  1;
        unsigned int gt_pclk_hss2_sctrl               :  1;
        unsigned int gt_aclk_hss2_sdio_tbu            :  1;
        unsigned int gt_aclk_hss2_pcie3_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie2_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie1_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie0_tbu           :  1;
        unsigned int gt_aclk_hss2_tcu                 :  1;
        unsigned int gt_pclk_hss2_tcu_perf_stat       :  1;
        unsigned int gt_pclk_pcie3_perf_stat          :  1;
        unsigned int gt_pclk_pcie2_perf_stat          :  1;
        unsigned int gt_pclk_pcie1_perf_stat          :  1;
        unsigned int gt_pclk_pcie0_perf_stat          :  1;
        unsigned int gt_pclk_hss2_tcu_tpc             :  1;
        unsigned int gt_pclk_pcie3_tpc                :  1;
        unsigned int gt_pclk_pcie2_tpc                :  1;
        unsigned int gt_pclk_pcie1_tpc                :  1;
        unsigned int gt_pclk_pcie0_tpc                :  1;
        unsigned int gt_aclk_sdio_abrg_mst            :  1;
        unsigned int gt_pclk_hss2_smmu_tcu_abrg_slv   :  1;
        unsigned int gt_pclk_hss2_smmu_sctrl_abrg_slv :  1;
        unsigned int reserved_0                       :  5;
    } reg;
} hss2_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sdio_card                 :  1;
        unsigned int gt_clk_sdio_tx                   :  1;
        unsigned int gt_clk_sdio_ctimer               :  1;
        unsigned int gt_clk_sdio_timer                :  1;
        unsigned int gt_clk_sdio_base                 :  1;
        unsigned int gt_aclk_sdio                     :  1;
        unsigned int gt_hclk_sdio                     :  1;
        unsigned int gt_pclk_hss2_sctrl               :  1;
        unsigned int gt_aclk_hss2_sdio_tbu            :  1;
        unsigned int gt_aclk_hss2_pcie3_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie2_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie1_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie0_tbu           :  1;
        unsigned int gt_aclk_hss2_tcu                 :  1;
        unsigned int gt_pclk_hss2_tcu_perf_stat       :  1;
        unsigned int gt_pclk_pcie3_perf_stat          :  1;
        unsigned int gt_pclk_pcie2_perf_stat          :  1;
        unsigned int gt_pclk_pcie1_perf_stat          :  1;
        unsigned int gt_pclk_pcie0_perf_stat          :  1;
        unsigned int gt_pclk_hss2_tcu_tpc             :  1;
        unsigned int gt_pclk_pcie3_tpc                :  1;
        unsigned int gt_pclk_pcie2_tpc                :  1;
        unsigned int gt_pclk_pcie1_tpc                :  1;
        unsigned int gt_pclk_pcie0_tpc                :  1;
        unsigned int gt_aclk_sdio_abrg_mst            :  1;
        unsigned int gt_pclk_hss2_smmu_tcu_abrg_slv   :  1;
        unsigned int gt_pclk_hss2_smmu_sctrl_abrg_slv :  1;
        unsigned int reserved_0                       :  5;
    } reg;
} hss2_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sdio_card                 :  1;
        unsigned int gt_clk_sdio_tx                   :  1;
        unsigned int gt_clk_sdio_ctimer               :  1;
        unsigned int gt_clk_sdio_timer                :  1;
        unsigned int gt_clk_sdio_base                 :  1;
        unsigned int gt_aclk_sdio                     :  1;
        unsigned int gt_hclk_sdio                     :  1;
        unsigned int gt_pclk_hss2_sctrl               :  1;
        unsigned int gt_aclk_hss2_sdio_tbu            :  1;
        unsigned int gt_aclk_hss2_pcie3_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie2_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie1_tbu           :  1;
        unsigned int gt_aclk_hss2_pcie0_tbu           :  1;
        unsigned int gt_aclk_hss2_tcu                 :  1;
        unsigned int gt_pclk_hss2_tcu_perf_stat       :  1;
        unsigned int gt_pclk_pcie3_perf_stat          :  1;
        unsigned int gt_pclk_pcie2_perf_stat          :  1;
        unsigned int gt_pclk_pcie1_perf_stat          :  1;
        unsigned int gt_pclk_pcie0_perf_stat          :  1;
        unsigned int gt_pclk_hss2_tcu_tpc             :  1;
        unsigned int gt_pclk_pcie3_tpc                :  1;
        unsigned int gt_pclk_pcie2_tpc                :  1;
        unsigned int gt_pclk_pcie1_tpc                :  1;
        unsigned int gt_pclk_pcie0_tpc                :  1;
        unsigned int gt_aclk_sdio_abrg_mst            :  1;
        unsigned int gt_pclk_hss2_smmu_tcu_abrg_slv   :  1;
        unsigned int gt_pclk_hss2_smmu_sctrl_abrg_slv :  1;
        unsigned int reserved_0                       :  5;
    } reg;
} hss2_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_sdio_card                 :  1;
        unsigned int st_clk_sdio_tx                   :  1;
        unsigned int st_clk_sdio_ctimer               :  1;
        unsigned int st_clk_sdio_timer                :  1;
        unsigned int st_clk_sdio_base                 :  1;
        unsigned int st_aclk_sdio                     :  1;
        unsigned int st_hclk_sdio                     :  1;
        unsigned int st_pclk_hss2_sctrl               :  1;
        unsigned int st_aclk_hss2_sdio_tbu            :  1;
        unsigned int st_aclk_hss2_pcie3_tbu           :  1;
        unsigned int st_aclk_hss2_pcie2_tbu           :  1;
        unsigned int st_aclk_hss2_pcie1_tbu           :  1;
        unsigned int st_aclk_hss2_pcie0_tbu           :  1;
        unsigned int st_aclk_hss2_tcu                 :  1;
        unsigned int st_pclk_hss2_tcu_perf_stat       :  1;
        unsigned int st_pclk_pcie3_perf_stat          :  1;
        unsigned int st_pclk_pcie2_perf_stat          :  1;
        unsigned int st_pclk_pcie1_perf_stat          :  1;
        unsigned int st_pclk_pcie0_perf_stat          :  1;
        unsigned int st_pclk_hss2_tcu_tpc             :  1;
        unsigned int st_pclk_pcie3_tpc                :  1;
        unsigned int st_pclk_pcie2_tpc                :  1;
        unsigned int st_pclk_pcie1_tpc                :  1;
        unsigned int st_pclk_pcie0_tpc                :  1;
        unsigned int st_aclk_sdio_abrg_mst            :  1;
        unsigned int st_pclk_hss2_smmu_tcu_abrg_slv   :  1;
        unsigned int st_pclk_hss2_smmu_sctrl_abrg_slv :  1;
        unsigned int reserved_0                       :  5;
    } reg;
} hss2_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_pcie0_power_up_n :  1;
        unsigned int ip_rst_pcie0_muxd_aux_n :  1;
        unsigned int ip_rst_pcie0_aux_n      :  1;
        unsigned int ip_rst_pcie1_power_up_n :  1;
        unsigned int ip_rst_pcie1_muxd_aux_n :  1;
        unsigned int ip_rst_pcie1_aux_n      :  1;
        unsigned int ip_rst_pcie2_power_up_n :  1;
        unsigned int ip_rst_pcie2_muxd_aux_n :  1;
        unsigned int ip_rst_pcie2_aux_n      :  1;
        unsigned int ip_rst_pcie3_power_up_n :  1;
        unsigned int ip_rst_pcie3_muxd_aux_n :  1;
        unsigned int ip_rst_pcie3_aux_n      :  1;
        unsigned int ip_prst_pcie_sub0_apb_n :  1;
        unsigned int ip_prst_pcie_sub1_apb_n :  1;
        unsigned int ip_arst_pcie0_timeout_n :  1;
        unsigned int ip_arst_pcie1_timeout_n :  1;
        unsigned int ip_arst_pcie2_timeout_n :  1;
        unsigned int ip_arst_pcie3_timeout_n :  1;
        unsigned int reserved_0              : 14;
    } reg;
} hss2_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_pcie0_power_up_n :  1;
        unsigned int ip_rst_pcie0_muxd_aux_n :  1;
        unsigned int ip_rst_pcie0_aux_n      :  1;
        unsigned int ip_rst_pcie1_power_up_n :  1;
        unsigned int ip_rst_pcie1_muxd_aux_n :  1;
        unsigned int ip_rst_pcie1_aux_n      :  1;
        unsigned int ip_rst_pcie2_power_up_n :  1;
        unsigned int ip_rst_pcie2_muxd_aux_n :  1;
        unsigned int ip_rst_pcie2_aux_n      :  1;
        unsigned int ip_rst_pcie3_power_up_n :  1;
        unsigned int ip_rst_pcie3_muxd_aux_n :  1;
        unsigned int ip_rst_pcie3_aux_n      :  1;
        unsigned int ip_prst_pcie_sub0_apb_n :  1;
        unsigned int ip_prst_pcie_sub1_apb_n :  1;
        unsigned int ip_arst_pcie0_timeout_n :  1;
        unsigned int ip_arst_pcie1_timeout_n :  1;
        unsigned int ip_arst_pcie2_timeout_n :  1;
        unsigned int ip_arst_pcie3_timeout_n :  1;
        unsigned int reserved_0              : 14;
    } reg;
} hss2_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_pcie0_power_up_n :  1;
        unsigned int ip_rst_pcie0_muxd_aux_n :  1;
        unsigned int ip_rst_pcie0_aux_n      :  1;
        unsigned int ip_rst_pcie1_power_up_n :  1;
        unsigned int ip_rst_pcie1_muxd_aux_n :  1;
        unsigned int ip_rst_pcie1_aux_n      :  1;
        unsigned int ip_rst_pcie2_power_up_n :  1;
        unsigned int ip_rst_pcie2_muxd_aux_n :  1;
        unsigned int ip_rst_pcie2_aux_n      :  1;
        unsigned int ip_rst_pcie3_power_up_n :  1;
        unsigned int ip_rst_pcie3_muxd_aux_n :  1;
        unsigned int ip_rst_pcie3_aux_n      :  1;
        unsigned int ip_prst_pcie_sub0_apb_n :  1;
        unsigned int ip_prst_pcie_sub1_apb_n :  1;
        unsigned int ip_arst_pcie0_timeout_n :  1;
        unsigned int ip_arst_pcie1_timeout_n :  1;
        unsigned int ip_arst_pcie2_timeout_n :  1;
        unsigned int ip_arst_pcie3_timeout_n :  1;
        unsigned int reserved_0              : 14;
    } reg;
} hss2_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_sdio_rx_n         :  1;
        unsigned int ip_rst_sdio_tx_n         :  1;
        unsigned int ip_rst_sdio_ctimer_n     :  1;
        unsigned int ip_rst_sdio_timer_n      :  1;
        unsigned int ip_rst_sdio_base_n       :  1;
        unsigned int ip_arst_sdio_n           :  1;
        unsigned int ip_hrst_sdio_n           :  1;
        unsigned int ip_prst_hss2_sctrl_n     :  1;
        unsigned int ip_arst_hss2_sdio_tbu_n  :  1;
        unsigned int ip_arst_hss2_pcie3_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie2_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie1_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie0_tbu_n :  1;
        unsigned int ip_arst_hss2_tcu_n       :  1;
        unsigned int reserved_0               : 18;
    } reg;
} hss2_crg_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_sdio_rx_n         :  1;
        unsigned int ip_rst_sdio_tx_n         :  1;
        unsigned int ip_rst_sdio_ctimer_n     :  1;
        unsigned int ip_rst_sdio_timer_n      :  1;
        unsigned int ip_rst_sdio_base_n       :  1;
        unsigned int ip_arst_sdio_n           :  1;
        unsigned int ip_hrst_sdio_n           :  1;
        unsigned int ip_prst_hss2_sctrl_n     :  1;
        unsigned int ip_arst_hss2_sdio_tbu_n  :  1;
        unsigned int ip_arst_hss2_pcie3_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie2_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie1_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie0_tbu_n :  1;
        unsigned int ip_arst_hss2_tcu_n       :  1;
        unsigned int reserved_0               : 18;
    } reg;
} hss2_crg_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_sdio_rx_n         :  1;
        unsigned int ip_rst_sdio_tx_n         :  1;
        unsigned int ip_rst_sdio_ctimer_n     :  1;
        unsigned int ip_rst_sdio_timer_n      :  1;
        unsigned int ip_rst_sdio_base_n       :  1;
        unsigned int ip_arst_sdio_n           :  1;
        unsigned int ip_hrst_sdio_n           :  1;
        unsigned int ip_prst_hss2_sctrl_n     :  1;
        unsigned int ip_arst_hss2_sdio_tbu_n  :  1;
        unsigned int ip_arst_hss2_pcie3_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie2_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie1_tbu_n :  1;
        unsigned int ip_arst_hss2_pcie0_tbu_n :  1;
        unsigned int ip_arst_hss2_tcu_n       :  1;
        unsigned int reserved_0               : 18;
    } reg;
} hss2_crg_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss2_noc_cfg    :  6;
        unsigned int div_clk_hss2_noc_data   :  6;
        unsigned int sc_gt_clk_hss2_noc_data :  1;
        unsigned int reserved_0              :  3;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_pcie0_fw   :  6;
        unsigned int div_hclk_sdio      :  6;
        unsigned int sc_gt_clk_pcie0_fw :  1;
        unsigned int sc_gt_hclk_sdio    :  1;
        unsigned int sc_gt_clk_sdio_tx  :  1;
        unsigned int reserved_0         :  1;
        unsigned int _bm_               : 16;
    } reg;
} hss2_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_xgmac_axi   :  6;
        unsigned int reserved_0           :  6;
        unsigned int sc_gt_aclk_xgmac_axi :  1;
        unsigned int reserved_1           :  3;
        unsigned int _bm_                 : 16;
    } reg;
} hss2_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                  :  1;
        unsigned int div_done_aclk_xgmac_axi_div :  1;
        unsigned int div_done_clk_pcie0_fw       :  1;
        unsigned int div_done_hclk_sdio          :  1;
        unsigned int div_done_clk_hss2_noc_cfg   :  1;
        unsigned int div_done_clk_hss2_noc_data  :  1;
        unsigned int div_done_clk_sdio_tx_div0   :  1;
        unsigned int div_done_clk_sdio_tx_div1   :  1;
        unsigned int reserved_1                  : 24;
    } reg;
} hss2_crg_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int req_clk_pcie0_fw_bypass :  1;
        unsigned int req_clk_pcie1_fw_bypass :  1;
        unsigned int req_clk_pcie2_fw_bypass :  1;
        unsigned int req_clk_pcie3_fw_bypass :  1;
        unsigned int sdio_aclk_en_bypass     :  1;
        unsigned int sdio_base_clk_en_bypass :  1;
        unsigned int sdio_tx_clk_en_bypass   :  1;
        unsigned int sdio_clk2card_on_bypass :  1;
        unsigned int reserved_0              : 24;
    } reg;
} hss2_crg_hss2ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int req_clk_pcie0_fw :  1;
        unsigned int req_clk_pcie1_fw :  1;
        unsigned int req_clk_pcie2_fw :  1;
        unsigned int req_clk_pcie3_fw :  1;
        unsigned int sdio_aclk_en     :  1;
        unsigned int sdio_base_clk_en :  1;
        unsigned int sdio_tx_clk_en   :  1;
        unsigned int sdio_clk2card_on :  1;
        unsigned int reserved_0       : 24;
    } reg;
} hss2_crg_hss2stat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_hss2_pll_test :  1;
        unsigned int reserved_0            : 31;
    } reg;
} hss2_crg_hss2ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_hss2_sub_crg    :  1;
        unsigned int gt_clk_hss2_sub_noc_cfg :  1;
        unsigned int reserved_0              : 30;
    } reg;
} hss2_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_hss2_sub_crg    :  1;
        unsigned int gt_clk_hss2_sub_noc_cfg :  1;
        unsigned int reserved_0              : 30;
    } reg;
} hss2_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_hss2_sub_crg    :  1;
        unsigned int gt_clk_hss2_sub_noc_cfg :  1;
        unsigned int reserved_0              : 30;
    } reg;
} hss2_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_hss2_sub_crg    :  1;
        unsigned int st_clk_hss2_sub_noc_cfg :  1;
        unsigned int reserved_0              : 30;
    } reg;
} hss2_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss2_sub_n     :  1;
        unsigned int ip_rst_hss2_sub_crg_n :  1;
        unsigned int reserved_0            : 30;
    } reg;
} hss2_crg_rst2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss2_sub_n     :  1;
        unsigned int ip_rst_hss2_sub_crg_n :  1;
        unsigned int reserved_0            : 30;
    } reg;
} hss2_crg_rst2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss2_sub_n     :  1;
        unsigned int ip_rst_hss2_sub_crg_n :  1;
        unsigned int reserved_0            : 30;
    } reg;
} hss2_crg_rst2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_hss2_sub_crg_bypass     :  1;
        unsigned int clkrst_flag_hss2_tcu_ctrl_bypass    :  1;
        unsigned int clkrst_flag_hss2_sctrl_bypass       :  1;
        unsigned int clkrst_flag_pcie3_tpc_bypass        :  1;
        unsigned int clkrst_flag_pcie2_tpc_bypass        :  1;
        unsigned int clkrst_flag_pcie1_tpc_bypass        :  1;
        unsigned int clkrst_flag_pcie0_tpc_bypass        :  1;
        unsigned int clkrst_flag_hss2_tcu_tpc_bypass     :  1;
        unsigned int clkrst_flag_hss2_smmu_ctrl_bypass   :  1;
        unsigned int clkrst_flag_hss2_subtop_iocp_bypass :  1;
        unsigned int clkrst_flag_hss2_top_iocp_bypass    :  1;
        unsigned int clkrst_flag_pcie3_ctrl_dbi_bypass   :  1;
        unsigned int clkrst_flag_pcie2_ctrl_dbi_bypass   :  1;
        unsigned int clkrst_flag_pcie_sub1_bypass        :  1;
        unsigned int clkrst_flag_pcie1_ctrl_dbi_bypass   :  1;
        unsigned int clkrst_flag_pcie0_ctrl_dbi_bypass   :  1;
        unsigned int clkrst_flag_pcie_sub0_bypass        :  1;
        unsigned int reserved_0                          : 15;
    } reg;
} hss2_crg_hss2ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_pcie0_axi   :  6;
        unsigned int div_aclk_pcie1_axi   :  6;
        unsigned int sc_gt_aclk_pcie0_axi :  1;
        unsigned int sc_gt_aclk_pcie1_axi :  1;
        unsigned int reserved_0           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} hss2_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_pcie2_axi   :  6;
        unsigned int div_aclk_pcie3_axi   :  6;
        unsigned int sc_gt_aclk_pcie2_axi :  1;
        unsigned int sc_gt_aclk_pcie3_axi :  1;
        unsigned int reserved_0           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} hss2_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_pcie4_axi   :  6;
        unsigned int sc_gt_aclk_pcie4_axi :  1;
        unsigned int reserved_0           :  9;
        unsigned int _bm_                 : 16;
    } reg;
} hss2_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_aclk_pcie0_axi_mst :  1;
        unsigned int div_done_aclk_pcie1_axi_mst :  1;
        unsigned int div_done_aclk_pcie2_axi_mst :  1;
        unsigned int div_done_aclk_pcie3_axi_mst :  1;
        unsigned int div_done_aclk_pcie4_axi_div :  1;
        unsigned int reserved_0                  : 27;
    } reg;
} hss2_crg_clkst4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu_sdio_cfg_bypass            :  1;
        unsigned int idle_flag_smmu_tbu_eth_cfg_bypass             :  1;
        unsigned int idle_flag_smmu_tbu_pcie4_cfg_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie3_cfg_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie2_cfg_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie1_cfg_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie0_cfg_bypass           :  1;
        unsigned int idle_flag_smmu_tcu_cfg_bypass                 :  1;
        unsigned int idle_flag_perfstat_tcu_cfg_bypass             :  1;
        unsigned int idle_flag_perfstat_eth_cfg_bypass             :  1;
        unsigned int idle_flag_perfstat_pcie4_cfg_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie3_cfg_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie2_cfg_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie1_cfg_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie0_cfg_bypass           :  1;
        unsigned int eth_idle_state_cfg_bypass                     :  1;
        unsigned int sdio_idle_state_cfg_bypass                    :  1;
        unsigned int hss2_sub_noc_port_no_pending_trans_cfg_bypass :  8;
        unsigned int reserved_0                                    :  7;
    } reg;
} hss2_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_port_no_pending_trans_cfg_bypass            : 25;
        unsigned int sys1_hss2_cfg_nsp_64_tgt_no_pending_trans_cfg_bypass :  1;
        unsigned int reserved_0                                           :  6;
    } reg;
} hss2_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_hss2_noc_cfg     : 10;
        unsigned int debounce_out_hss2_noc_cfg    : 10;
        unsigned int debounce_bypass_hss2_noc_cfg :  1;
        unsigned int div_auto_clk_hss2_noc_cfg    :  6;
        unsigned int reserved_0                   :  4;
        unsigned int autofs_en_hss2_noc_cfg       :  1;
    } reg;
} hss2_crg_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu_sdio_data_bypass            :  1;
        unsigned int idle_flag_smmu_tbu_eth_data_bypass             :  1;
        unsigned int idle_flag_smmu_tbu_pcie4_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie3_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie2_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie1_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu_pcie0_data_bypass           :  1;
        unsigned int idle_flag_smmu_tcu_data_bypass                 :  1;
        unsigned int idle_flag_perfstat_tcu_data_bypass             :  1;
        unsigned int idle_flag_perfstat_eth_data_bypass             :  1;
        unsigned int idle_flag_perfstat_pcie4_data_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie3_data_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie2_data_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie1_data_bypass           :  1;
        unsigned int idle_flag_perfstat_pcie0_data_bypass           :  1;
        unsigned int eth_idle_state_data_bypass                     :  1;
        unsigned int sdio_idle_state_data_bypass                    :  1;
        unsigned int hss2_sub_noc_port_no_pending_trans_data_bypass :  8;
        unsigned int reserved_0                                     :  7;
    } reg;
} hss2_crg_autofsctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_port_no_pending_trans_data_bypass : 25;
        unsigned int reserved_0                                 :  7;
    } reg;
} hss2_crg_autofsctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_hss2_noc_data     : 10;
        unsigned int debounce_out_hss2_noc_data    : 10;
        unsigned int debounce_bypass_hss2_noc_data :  1;
        unsigned int div_auto_clk_hss2_noc_data    :  6;
        unsigned int reserved_0                    :  4;
        unsigned int autofs_en_hss2_noc_data       :  1;
    } reg;
} hss2_crg_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_hss2_noc_cfg : 16;
        unsigned int _bm_                       : 16;
    } reg;
} hss2_crg_autofsctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_hss2_noc_data : 16;
        unsigned int _bm_                        : 16;
    } reg;
} hss2_crg_autofsctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu_sdio  :  1;
        unsigned int idle_flag_smmu_tbu_eth   :  1;
        unsigned int idle_flag_smmu_tbu_pcie4 :  1;
        unsigned int idle_flag_smmu_tbu_pcie3 :  1;
        unsigned int idle_flag_smmu_tbu_pcie2 :  1;
        unsigned int idle_flag_smmu_tbu_pcie1 :  1;
        unsigned int idle_flag_smmu_tbu_pcie0 :  1;
        unsigned int idle_flag_smmu_tcu       :  1;
        unsigned int idle_flag_perfstat_eth   :  1;
        unsigned int idle_flag_perfstat_pcie4 :  1;
        unsigned int idle_flag_perfstat_pcie3 :  1;
        unsigned int idle_flag_perfstat_pcie2 :  1;
        unsigned int idle_flag_perfstat_pcie1 :  1;
        unsigned int idle_flag_perfstat_pcie0 :  1;
        unsigned int eth_idle_state           :  1;
        unsigned int sdio_idle_state          :  1;
        unsigned int reserved_0               : 16;
    } reg;
} hss2_crg_autofsctrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_pcie0_cfg_no_pending_trans_axi_bypass :  1;
        unsigned int pcie0_hss2_no_pending_trans_w_axi_bypass   :  1;
        unsigned int pcie0_hss2_no_pending_trans_r_axi_bypass   :  1;
        unsigned int pcie0_doze_req_axi_bypass                  :  1;
        unsigned int idle_flag_perfstat_pcie0_axi_bypass        :  1;
        unsigned int idle_flag_smmu_tbu_pcie0_axi_bypass        :  1;
        unsigned int reserved_0                                 : 26;
    } reg;
} hss2_crg_autofsctrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_pcie0_axi     : 10;
        unsigned int debounce_out_pcie0_axi    : 10;
        unsigned int debounce_bypass_pcie0_axi :  1;
        unsigned int div_auto_aclk_pcie0_axi   :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_pcie0_axi       :  1;
    } reg;
} hss2_crg_autofsctrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_pcie0_axi : 16;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_autofsctrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_pcie1_cfg_no_pending_trans_axi_bypass :  1;
        unsigned int pcie1_hss2_no_pending_trans_w_axi_bypass   :  1;
        unsigned int pcie1_hss2_no_pending_trans_r_axi_bypass   :  1;
        unsigned int pcie1_doze_req_axi_bypass                  :  1;
        unsigned int idle_flag_perfstat_pcie1_axi_bypass        :  1;
        unsigned int idle_flag_smmu_tbu_pcie1_axi_bypass        :  1;
        unsigned int reserved_0                                 : 26;
    } reg;
} hss2_crg_autofsctrl12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_pcie1_axi     : 10;
        unsigned int debounce_out_pcie1_axi    : 10;
        unsigned int debounce_bypass_pcie1_axi :  1;
        unsigned int div_auto_aclk_pcie1_axi   :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_pcie1_axi       :  1;
    } reg;
} hss2_crg_autofsctrl13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_pcie1_axi : 16;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_autofsctrl14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_pcie2_cfg_no_pending_trans_axi_bypass :  1;
        unsigned int pcie2_hss2_no_pending_trans_w_axi_bypass   :  1;
        unsigned int pcie2_hss2_no_pending_trans_r_axi_bypass   :  1;
        unsigned int pcie2_doze_req_axi_bypass                  :  1;
        unsigned int idle_flag_perfstat_pcie2_axi_bypass        :  1;
        unsigned int idle_flag_smmu_tbu_pcie2_axi_bypass        :  1;
        unsigned int reserved_0                                 : 26;
    } reg;
} hss2_crg_autofsctrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_pcie2_axi     : 10;
        unsigned int debounce_out_pcie2_axi    : 10;
        unsigned int debounce_bypass_pcie2_axi :  1;
        unsigned int div_auto_aclk_pcie2_axi   :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_pcie2_axi       :  1;
    } reg;
} hss2_crg_autofsctrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_pcie2_axi : 16;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_autofsctrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_pcie3_cfg_no_pending_trans_axi_bypass :  1;
        unsigned int pcie3_hss2_no_pending_trans_w_axi_bypass   :  1;
        unsigned int pcie3_hss2_no_pending_trans_r_axi_bypass   :  1;
        unsigned int pcie3_doze_req_axi_bypass                  :  1;
        unsigned int idle_flag_perfstat_pcie3_axi_bypass        :  1;
        unsigned int idle_flag_smmu_tbu_pcie3_axi_bypass        :  1;
        unsigned int reserved_0                                 : 26;
    } reg;
} hss2_crg_autofsctrl18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_pcie3_axi     : 10;
        unsigned int debounce_out_pcie3_axi    : 10;
        unsigned int debounce_bypass_pcie3_axi :  1;
        unsigned int div_auto_aclk_pcie3_axi   :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_pcie3_axi       :  1;
    } reg;
} hss2_crg_autofsctrl20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_pcie3_axi : 16;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_autofsctrl21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_pcie4_cfg_no_pending_trans_axi_bypass :  1;
        unsigned int pcie4_hss2_no_pending_trans_w_axi_bypass   :  1;
        unsigned int pcie4_hss2_no_pending_trans_r_axi_bypass   :  1;
        unsigned int pcie4_doze_req_axi_bypass                  :  1;
        unsigned int idle_flag_perfstat_pcie4_axi_bypass        :  1;
        unsigned int idle_flag_smmu_tbu_pcie4_axi_bypass        :  1;
        unsigned int reserved_0                                 : 26;
    } reg;
} hss2_crg_autofsctrl22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_pcie4_axi     : 10;
        unsigned int debounce_out_pcie4_axi    : 10;
        unsigned int debounce_bypass_pcie4_axi :  1;
        unsigned int div_auto_aclk_pcie4_axi   :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_pcie4_axi       :  1;
    } reg;
} hss2_crg_autofsctrl23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_pcie4_axi : 16;
        unsigned int _bm_                    : 16;
    } reg;
} hss2_crg_autofsctrl24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_state_pcie0_axi :  1;
        unsigned int idle_state_pcie1_axi :  1;
        unsigned int idle_state_pcie2_axi :  1;
        unsigned int idle_state_pcie3_axi :  1;
        unsigned int idle_state_pcie4_axi :  1;
        unsigned int reserved_0           : 27;
    } reg;
} hss2_crg_autofsstat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_crg_version : 32;
    } reg;
} hss2_crg_version_t;

#endif
