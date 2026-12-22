/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for isp_crg
 *
 */

#ifndef __ISP_CRG_REGIF_H__
#define __ISP_CRG_REGIF_H__

#define ISP_CRG_CLKDIV0               0x1000
#define ISP_CRG_CLKDIV0_SC_GT_CLK_SYS_ISP_SHIFT                      6
#define ISP_CRG_CLKDIV0_SC_GT_CLK_SYS_ISP_MASK                       0x00000040
#define ISP_CRG_CLKGT0_SET            0x1020
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_SHIFT                   0
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_TOP_SHIFT                  1
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TEST_SHIFT                  2
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP2CSI_FE_SHIFT                   3
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_PWR_CTRL_SHIFT              4
#define ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_PERF_SHIFT                    5
#define ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_TPC_SHIFT                     6
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HDR_SHIFT                   7
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HDR_SHIFT               8
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HDR_SHIFT                  9
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HRES0_SHIFT                 11
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HRES0_SHIFT             12
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HRES0_SHIFT                13
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_HRES1_SHIFT                 15
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_FE_TOP_HRES1_SHIFT             16
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_FE_HRES1_SHIFT                17
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_BE_SHIFT                       19
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_BE_SHIFT                      20
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_PE_SHIFT                       21
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_PE_SHIFT                      22
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CVE_LA_SHIFT                   23
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_CVE_LA_SHIFT                  24
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CVE_GA_SHIFT                   25
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_CVE_GA_SHIFT                  26
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_GPDMA_SHIFT                    27
#define ISP_CRG_CLKGT0_SET_GT_PCLK_ISP_GPDMA_SHIFT                   28
#define ISP_CRG_CLKGT0_SET_GT_CLK_ISP_CMDDMA_SHIFT                   29
#define ISP_CRG_CLKGT0_SET_GT_PCLK_ISP2CSI_CFG_SHIFT                 30
#define ISP_CRG_CLKGT0_SET_GT_ACLK_ISP_AXIROUTER_CFG_SHIFT           31
#define ISP_CRG_CLKGT0_CLR            0x1024
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_TOP_SHIFT                   0
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_FE_TOP_SHIFT                  1
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_TEST_SHIFT                  2
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP2CSI_FE_SHIFT                   3
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_PWR_CTRL_SHIFT              4
#define ISP_CRG_CLKGT0_CLR_GT_PCLK_ISP_PERF_SHIFT                    5
#define ISP_CRG_CLKGT0_CLR_GT_PCLK_ISP_TPC_SHIFT                     6
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_HDR_SHIFT                   7
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_TOP_HDR_SHIFT               8
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_FE_HDR_SHIFT                  9
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_HRES0_SHIFT                 11
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_TOP_HRES0_SHIFT             12
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_FE_HRES0_SHIFT                13
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_HRES1_SHIFT                 15
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_FE_TOP_HRES1_SHIFT             16
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_FE_HRES1_SHIFT                17
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_BE_SHIFT                       19
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_BE_SHIFT                      20
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_PE_SHIFT                       21
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_PE_SHIFT                      22
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_CVE_LA_SHIFT                   23
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_CVE_LA_SHIFT                  24
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_CVE_GA_SHIFT                   25
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_CVE_GA_SHIFT                  26
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_GPDMA_SHIFT                    27
#define ISP_CRG_CLKGT0_CLR_GT_PCLK_ISP_GPDMA_SHIFT                   28
#define ISP_CRG_CLKGT0_CLR_GT_CLK_ISP_CMDDMA_SHIFT                   29
#define ISP_CRG_CLKGT0_CLR_GT_PCLK_ISP2CSI_CFG_SHIFT                 30
#define ISP_CRG_CLKGT0_CLR_GT_ACLK_ISP_AXIROUTER_CFG_SHIFT           31
#define ISP_CRG_CLKGT0_READ           0x1028
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_SHIFT                  0
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_MASK                   0x00000001
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_TOP_SHIFT                 1
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_TOP_MASK                  0x00000002
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TEST_SHIFT                 2
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TEST_MASK                  0x00000004
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP2CSI_FE_SHIFT                  3
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP2CSI_FE_MASK                   0x00000008
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_PWR_CTRL_SHIFT             4
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_PWR_CTRL_MASK              0x00000010
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_PERF_SHIFT                   5
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_PERF_MASK                    0x00000020
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_TPC_SHIFT                    6
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_TPC_MASK                     0x00000040
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HDR_SHIFT                  7
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HDR_MASK                   0x00000080
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HDR_SHIFT              8
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HDR_MASK               0x00000100
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HDR_SHIFT                 9
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HDR_MASK                  0x00000200
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HRES0_SHIFT                11
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HRES0_MASK                 0x00000800
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HRES0_SHIFT            12
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HRES0_MASK             0x00001000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HRES0_SHIFT               13
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HRES0_MASK                0x00002000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HRES1_SHIFT                15
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_HRES1_MASK                 0x00008000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HRES1_SHIFT            16
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_FE_TOP_HRES1_MASK             0x00010000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HRES1_SHIFT               17
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_FE_HRES1_MASK                0x00020000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_BE_SHIFT                      19
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_BE_MASK                       0x00080000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_BE_SHIFT                     20
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_BE_MASK                      0x00100000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_PE_SHIFT                      21
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_PE_MASK                       0x00200000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_PE_SHIFT                     22
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_PE_MASK                      0x00400000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CVE_LA_SHIFT                  23
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CVE_LA_MASK                   0x00800000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_CVE_LA_SHIFT                 24
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_CVE_LA_MASK                  0x01000000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CVE_GA_SHIFT                  25
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CVE_GA_MASK                   0x02000000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_CVE_GA_SHIFT                 26
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_CVE_GA_MASK                  0x04000000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_GPDMA_SHIFT                   27
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_GPDMA_MASK                    0x08000000
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_GPDMA_SHIFT                  28
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP_GPDMA_MASK                   0x10000000
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CMDDMA_SHIFT                  29
#define ISP_CRG_CLKGT0_READ_GT_CLK_ISP_CMDDMA_MASK                   0x20000000
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP2CSI_CFG_SHIFT                30
#define ISP_CRG_CLKGT0_READ_GT_PCLK_ISP2CSI_CFG_MASK                 0x40000000
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_AXIROUTER_CFG_SHIFT          31
#define ISP_CRG_CLKGT0_READ_GT_ACLK_ISP_AXIROUTER_CFG_MASK           0x80000000
#define ISP_CRG_CLKST0                0x102c
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_SHIFT                       0
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_MASK                        0x00000001
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_TOP_SHIFT                      1
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_TOP_MASK                       0x00000002
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TEST_SHIFT                      2
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TEST_MASK                       0x00000004
#define ISP_CRG_CLKST0_ST_CLK_ISP2CSI_FE_SHIFT                       3
#define ISP_CRG_CLKST0_ST_CLK_ISP2CSI_FE_MASK                        0x00000008
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_PWR_CTRL_SHIFT                  4
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_PWR_CTRL_MASK                   0x00000010
#define ISP_CRG_CLKST0_ST_PCLK_ISP_PERF_SHIFT                        5
#define ISP_CRG_CLKST0_ST_PCLK_ISP_PERF_MASK                         0x00000020
#define ISP_CRG_CLKST0_ST_PCLK_ISP_TPC_SHIFT                         6
#define ISP_CRG_CLKST0_ST_PCLK_ISP_TPC_MASK                          0x00000040
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HDR_SHIFT                       7
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HDR_MASK                        0x00000080
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HDR_SHIFT                   8
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HDR_MASK                    0x00000100
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HDR_SHIFT                      9
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HDR_MASK                       0x00000200
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HRES0_SHIFT                     11
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HRES0_MASK                      0x00000800
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HRES0_SHIFT                 12
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HRES0_MASK                  0x00001000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HRES0_SHIFT                    13
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HRES0_MASK                     0x00002000
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HRES1_SHIFT                     15
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_HRES1_MASK                      0x00008000
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HRES1_SHIFT                 16
#define ISP_CRG_CLKST0_ST_CLK_ISP_FE_TOP_HRES1_MASK                  0x00010000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HRES1_SHIFT                    17
#define ISP_CRG_CLKST0_ST_ACLK_ISP_FE_HRES1_MASK                     0x00020000
#define ISP_CRG_CLKST0_ST_CLK_ISP_BE_SHIFT                           19
#define ISP_CRG_CLKST0_ST_CLK_ISP_BE_MASK                            0x00080000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_BE_SHIFT                          20
#define ISP_CRG_CLKST0_ST_ACLK_ISP_BE_MASK                           0x00100000
#define ISP_CRG_CLKST0_ST_CLK_ISP_PE_SHIFT                           21
#define ISP_CRG_CLKST0_ST_CLK_ISP_PE_MASK                            0x00200000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_PE_SHIFT                          22
#define ISP_CRG_CLKST0_ST_ACLK_ISP_PE_MASK                           0x00400000
#define ISP_CRG_CLKST0_ST_CLK_ISP_CVE_LA_SHIFT                       23
#define ISP_CRG_CLKST0_ST_CLK_ISP_CVE_LA_MASK                        0x00800000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_CVE_LA_SHIFT                      24
#define ISP_CRG_CLKST0_ST_ACLK_ISP_CVE_LA_MASK                       0x01000000
#define ISP_CRG_CLKST0_ST_CLK_ISP_CVE_GA_SHIFT                       25
#define ISP_CRG_CLKST0_ST_CLK_ISP_CVE_GA_MASK                        0x02000000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_CVE_GA_SHIFT                      26
#define ISP_CRG_CLKST0_ST_ACLK_ISP_CVE_GA_MASK                       0x04000000
#define ISP_CRG_CLKST0_ST_CLK_ISP_GPDMA_SHIFT                        27
#define ISP_CRG_CLKST0_ST_CLK_ISP_GPDMA_MASK                         0x08000000
#define ISP_CRG_CLKST0_ST_PCLK_ISP_GPDMA_SHIFT                       28
#define ISP_CRG_CLKST0_ST_PCLK_ISP_GPDMA_MASK                        0x10000000
#define ISP_CRG_CLKST0_ST_CLK_ISP_CMDDMA_SHIFT                       29
#define ISP_CRG_CLKST0_ST_CLK_ISP_CMDDMA_MASK                        0x20000000
#define ISP_CRG_CLKST0_ST_PCLK_ISP2CSI_CFG_SHIFT                     30
#define ISP_CRG_CLKST0_ST_PCLK_ISP2CSI_CFG_MASK                      0x40000000
#define ISP_CRG_CLKST0_ST_ACLK_ISP_AXIROUTER_CFG_SHIFT               31
#define ISP_CRG_CLKST0_ST_ACLK_ISP_AXIROUTER_CFG_MASK                0x80000000
#define ISP_CRG_CLKGT1_SET            0x1040
#define ISP_CRG_CLKGT1_SET_GT_ACLK_ISP_TOP_DJTAG_SHIFT               0
#define ISP_CRG_CLKGT1_SET_GT_PCLK_ISP_MCU_DJTAG_SHIFT               2
#define ISP_CRG_CLKGT1_SET_GT_CLK_ISP_32K_SHIFT                      4
#define ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_CFG_SHIFT              8
#define ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_CORE_SHIFT             9
#define ISP_CRG_CLKGT1_SET_GT_CLK_ISP_MCU_NOC_UB_SHIFT               10
#define ISP_CRG_CLKGT1_SET_GT_ACLK_ISP_MCU2ISP_SHIFT                 11
#define ISP_CRG_CLKGT1_CLR            0x1044
#define ISP_CRG_CLKGT1_CLR_GT_ACLK_ISP_TOP_DJTAG_SHIFT               0
#define ISP_CRG_CLKGT1_CLR_GT_PCLK_ISP_MCU_DJTAG_SHIFT               2
#define ISP_CRG_CLKGT1_CLR_GT_CLK_ISP_32K_SHIFT                      4
#define ISP_CRG_CLKGT1_CLR_GT_CLK_ISP_MCU_NOC_CFG_SHIFT              8
#define ISP_CRG_CLKGT1_CLR_GT_CLK_ISP_MCU_NOC_CORE_SHIFT             9
#define ISP_CRG_CLKGT1_CLR_GT_CLK_ISP_MCU_NOC_UB_SHIFT               10
#define ISP_CRG_CLKGT1_CLR_GT_ACLK_ISP_MCU2ISP_SHIFT                 11
#define ISP_CRG_CLKGT1_READ           0x1048
#define ISP_CRG_CLKGT1_READ_GT_ACLK_ISP_TOP_DJTAG_SHIFT              0
#define ISP_CRG_CLKGT1_READ_GT_ACLK_ISP_TOP_DJTAG_MASK               0x00000001
#define ISP_CRG_CLKGT1_READ_GT_PCLK_ISP_MCU_DJTAG_SHIFT              2
#define ISP_CRG_CLKGT1_READ_GT_PCLK_ISP_MCU_DJTAG_MASK               0x00000004
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_32K_SHIFT                     4
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_32K_MASK                      0x00000010
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_CFG_SHIFT             8
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_CFG_MASK              0x00000100
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_CORE_SHIFT            9
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_CORE_MASK             0x00000200
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_UB_SHIFT              10
#define ISP_CRG_CLKGT1_READ_GT_CLK_ISP_MCU_NOC_UB_MASK               0x00000400
#define ISP_CRG_CLKGT1_READ_GT_ACLK_ISP_MCU2ISP_SHIFT                11
#define ISP_CRG_CLKGT1_READ_GT_ACLK_ISP_MCU2ISP_MASK                 0x00000800
#define ISP_CRG_CLKST1                0x104c
#define ISP_CRG_CLKST1_ST_ACLK_ISP_TOP_DJTAG_SHIFT                   0
#define ISP_CRG_CLKST1_ST_ACLK_ISP_TOP_DJTAG_MASK                    0x00000001
#define ISP_CRG_CLKST1_ST_PCLK_ISP_MCU_DJTAG_SHIFT                   2
#define ISP_CRG_CLKST1_ST_PCLK_ISP_MCU_DJTAG_MASK                    0x00000004
#define ISP_CRG_CLKST1_ST_CLK_ISP_32K_SHIFT                          4
#define ISP_CRG_CLKST1_ST_CLK_ISP_32K_MASK                           0x00000010
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_CFG_SHIFT                  8
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_CFG_MASK                   0x00000100
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_CORE_SHIFT                 9
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_CORE_MASK                  0x00000200
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_UB_SHIFT                   10
#define ISP_CRG_CLKST1_ST_CLK_ISP_MCU_NOC_UB_MASK                    0x00000400
#define ISP_CRG_CLKST1_ST_ACLK_ISP_MCU2ISP_SHIFT                     11
#define ISP_CRG_CLKST1_ST_ACLK_ISP_MCU2ISP_MASK                      0x00000800
#define ISP_CRG_RST0_SET              0x1080
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_TOP_N_SHIFT                   0
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_TOP_CFG_N_SHIFT               1
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_PWR_CTRL_N_SHIFT              2
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_TEST_N_SHIFT                  3
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HDR_N_SHIFT                   4
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HDR_CFG_N_SHIFT               5
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HRES0_N_SHIFT                 6
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HRES0_CFG_N_SHIFT             7
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HRES1_N_SHIFT                 8
#define ISP_CRG_RST0_SET_IP_RST_ISP_FE_HRES1_CFG_N_SHIFT             9
#define ISP_CRG_RST0_SET_IP_RST_ISP_BE_N_SHIFT                       10
#define ISP_CRG_RST0_SET_IP_RST_ISP_BE_CFG_N_SHIFT                   11
#define ISP_CRG_RST0_SET_IP_RST_ISP_PE_N_SHIFT                       12
#define ISP_CRG_RST0_SET_IP_RST_ISP_PE_CFG_N_SHIFT                   13
#define ISP_CRG_RST0_SET_IP_RST_ISP_CVE_LA_N_SHIFT                   14
#define ISP_CRG_RST0_SET_IP_RST_ISP_CVE_LA_CFG_N_SHIFT               15
#define ISP_CRG_RST0_SET_IP_RST_ISP_CVE_GA_N_SHIFT                   16
#define ISP_CRG_RST0_SET_IP_RST_ISP_CVE_GA_CFG_N_SHIFT               17
#define ISP_CRG_RST0_SET_IP_RST_ISP_CMDDMA_N_SHIFT                   18
#define ISP_CRG_RST0_SET_IP_RST_ISP_CMDDMA_CFG_N_SHIFT               19
#define ISP_CRG_RST0_SET_IP_RST_ISP_GPDMA_N_SHIFT                    20
#define ISP_CRG_RST0_SET_IP_PRST_ISP_TPC_N_SHIFT                     21
#define ISP_CRG_RST0_SET_IP_ARST_ISP_AXIROUTER_CFG_N_SHIFT           22
#define ISP_CRG_RST0_SET_IP_PRST_ISP2CSI_CFG_N_SHIFT                 23
#define ISP_CRG_RST0_SET_IP_RST_ISP_32K_N_SHIFT                      24
#define ISP_CRG_RST0_SET_IP_RST_ISP_MCU_CRG_N_SHIFT                  25
#define ISP_CRG_RST0_SET_IP_RST_ISP_MCU_N_SHIFT                      26
#define ISP_CRG_RST0_SET_IP_PRST_ISP_MCU_DJTAG_N_SHIFT               27
#define ISP_CRG_RST0_CLR              0x1084
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_TOP_N_SHIFT                   0
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_TOP_CFG_N_SHIFT               1
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_PWR_CTRL_N_SHIFT              2
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_TEST_N_SHIFT                  3
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HDR_N_SHIFT                   4
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HDR_CFG_N_SHIFT               5
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HRES0_N_SHIFT                 6
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HRES0_CFG_N_SHIFT             7
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HRES1_N_SHIFT                 8
#define ISP_CRG_RST0_CLR_IP_RST_ISP_FE_HRES1_CFG_N_SHIFT             9
#define ISP_CRG_RST0_CLR_IP_RST_ISP_BE_N_SHIFT                       10
#define ISP_CRG_RST0_CLR_IP_RST_ISP_BE_CFG_N_SHIFT                   11
#define ISP_CRG_RST0_CLR_IP_RST_ISP_PE_N_SHIFT                       12
#define ISP_CRG_RST0_CLR_IP_RST_ISP_PE_CFG_N_SHIFT                   13
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CVE_LA_N_SHIFT                   14
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CVE_LA_CFG_N_SHIFT               15
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CVE_GA_N_SHIFT                   16
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CVE_GA_CFG_N_SHIFT               17
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CMDDMA_N_SHIFT                   18
#define ISP_CRG_RST0_CLR_IP_RST_ISP_CMDDMA_CFG_N_SHIFT               19
#define ISP_CRG_RST0_CLR_IP_RST_ISP_GPDMA_N_SHIFT                    20
#define ISP_CRG_RST0_CLR_IP_PRST_ISP_TPC_N_SHIFT                     21
#define ISP_CRG_RST0_CLR_IP_ARST_ISP_AXIROUTER_CFG_N_SHIFT           22
#define ISP_CRG_RST0_CLR_IP_PRST_ISP2CSI_CFG_N_SHIFT                 23
#define ISP_CRG_RST0_CLR_IP_RST_ISP_32K_N_SHIFT                      24
#define ISP_CRG_RST0_CLR_IP_RST_ISP_MCU_CRG_N_SHIFT                  25
#define ISP_CRG_RST0_CLR_IP_RST_ISP_MCU_N_SHIFT                      26
#define ISP_CRG_RST0_CLR_IP_PRST_ISP_MCU_DJTAG_N_SHIFT               27
#define ISP_CRG_RST0_READ             0x1088
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TOP_N_SHIFT                  0
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TOP_N_MASK                   0x00000001
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TOP_CFG_N_SHIFT              1
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TOP_CFG_N_MASK               0x00000002
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_PWR_CTRL_N_SHIFT             2
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_PWR_CTRL_N_MASK              0x00000004
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TEST_N_SHIFT                 3
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_TEST_N_MASK                  0x00000008
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HDR_N_SHIFT                  4
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HDR_N_MASK                   0x00000010
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HDR_CFG_N_SHIFT              5
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HDR_CFG_N_MASK               0x00000020
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES0_N_SHIFT                6
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES0_N_MASK                 0x00000040
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES0_CFG_N_SHIFT            7
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES0_CFG_N_MASK             0x00000080
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES1_N_SHIFT                8
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES1_N_MASK                 0x00000100
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES1_CFG_N_SHIFT            9
#define ISP_CRG_RST0_READ_IP_RST_ISP_FE_HRES1_CFG_N_MASK             0x00000200
#define ISP_CRG_RST0_READ_IP_RST_ISP_BE_N_SHIFT                      10
#define ISP_CRG_RST0_READ_IP_RST_ISP_BE_N_MASK                       0x00000400
#define ISP_CRG_RST0_READ_IP_RST_ISP_BE_CFG_N_SHIFT                  11
#define ISP_CRG_RST0_READ_IP_RST_ISP_BE_CFG_N_MASK                   0x00000800
#define ISP_CRG_RST0_READ_IP_RST_ISP_PE_N_SHIFT                      12
#define ISP_CRG_RST0_READ_IP_RST_ISP_PE_N_MASK                       0x00001000
#define ISP_CRG_RST0_READ_IP_RST_ISP_PE_CFG_N_SHIFT                  13
#define ISP_CRG_RST0_READ_IP_RST_ISP_PE_CFG_N_MASK                   0x00002000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_LA_N_SHIFT                  14
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_LA_N_MASK                   0x00004000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_LA_CFG_N_SHIFT              15
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_LA_CFG_N_MASK               0x00008000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_GA_N_SHIFT                  16
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_GA_N_MASK                   0x00010000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_GA_CFG_N_SHIFT              17
#define ISP_CRG_RST0_READ_IP_RST_ISP_CVE_GA_CFG_N_MASK               0x00020000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CMDDMA_N_SHIFT                  18
#define ISP_CRG_RST0_READ_IP_RST_ISP_CMDDMA_N_MASK                   0x00040000
#define ISP_CRG_RST0_READ_IP_RST_ISP_CMDDMA_CFG_N_SHIFT              19
#define ISP_CRG_RST0_READ_IP_RST_ISP_CMDDMA_CFG_N_MASK               0x00080000
#define ISP_CRG_RST0_READ_IP_RST_ISP_GPDMA_N_SHIFT                   20
#define ISP_CRG_RST0_READ_IP_RST_ISP_GPDMA_N_MASK                    0x00100000
#define ISP_CRG_RST0_READ_IP_PRST_ISP_TPC_N_SHIFT                    21
#define ISP_CRG_RST0_READ_IP_PRST_ISP_TPC_N_MASK                     0x00200000
#define ISP_CRG_RST0_READ_IP_ARST_ISP_AXIROUTER_CFG_N_SHIFT          22
#define ISP_CRG_RST0_READ_IP_ARST_ISP_AXIROUTER_CFG_N_MASK           0x00400000
#define ISP_CRG_RST0_READ_IP_PRST_ISP2CSI_CFG_N_SHIFT                23
#define ISP_CRG_RST0_READ_IP_PRST_ISP2CSI_CFG_N_MASK                 0x00800000
#define ISP_CRG_RST0_READ_IP_RST_ISP_32K_N_SHIFT                     24
#define ISP_CRG_RST0_READ_IP_RST_ISP_32K_N_MASK                      0x01000000
#define ISP_CRG_RST0_READ_IP_RST_ISP_MCU_CRG_N_SHIFT                 25
#define ISP_CRG_RST0_READ_IP_RST_ISP_MCU_CRG_N_MASK                  0x02000000
#define ISP_CRG_RST0_READ_IP_RST_ISP_MCU_N_SHIFT                     26
#define ISP_CRG_RST0_READ_IP_RST_ISP_MCU_N_MASK                      0x04000000
#define ISP_CRG_RST0_READ_IP_PRST_ISP_MCU_DJTAG_N_SHIFT              27
#define ISP_CRG_RST0_READ_IP_PRST_ISP_MCU_DJTAG_N_MASK               0x08000000
#define ISP_CRG_PERICTRL0             0x1100
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_DJTAG_BYPASS_SHIFT     0
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_DJTAG_BYPASS_MASK      0x00000001
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CFG_DCDR_BYPASS_SHIFT      1
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CFG_DCDR_BYPASS_MASK       0x00000002
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CFG_AXI_ROUTER_BYPASS_SHIFT 2
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CFG_AXI_ROUTER_BYPASS_MASK  0x00000004
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_GPDMA_BYPASS_SHIFT         3
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_GPDMA_BYPASS_MASK          0x00000008
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_TPC_BYPASS_SHIFT           4
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_TPC_BYPASS_MASK            0x00000010
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HRES1_BYPASS_SHIFT      5
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HRES1_BYPASS_MASK       0x00000020
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HRES0_BYPASS_SHIFT      6
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HRES0_BYPASS_MASK       0x00000040
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HDR_BYPASS_SHIFT        7
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_HDR_BYPASS_MASK         0x00000080
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_TOP_BYPASS_SHIFT        8
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_TOP_BYPASS_MASK         0x00000100
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CMDDMA_BYPASS_SHIFT        9
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CMDDMA_BYPASS_MASK         0x00000200
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CVE_LA_BYPASS_SHIFT        10
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CVE_LA_BYPASS_MASK         0x00000400
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CVE_GA_BYPASS_SHIFT        11
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_CVE_GA_BYPASS_MASK         0x00000800
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_PE_TOP_BYPASS_SHIFT        12
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_PE_TOP_BYPASS_MASK         0x00001000
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_BE_TOP_BYPASS_SHIFT        13
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_BE_TOP_BYPASS_MASK         0x00002000
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_BYPASS_SHIFT            14
#define ISP_CRG_PERICTRL0_CLKRST_FLAG_ISP_FE_BYPASS_MASK             0x00004000
#define ISP_CRG_M_TAIL                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  6;
        unsigned int sc_gt_clk_sys_isp :  1;
        unsigned int reserved_1        :  9;
        unsigned int _bm_              : 16;
    } reg;
} isp_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_fe_top         :  1;
        unsigned int gt_aclk_isp_fe_top        :  1;
        unsigned int gt_clk_isp_fe_test        :  1;
        unsigned int gt_clk_isp2csi_fe         :  1;
        unsigned int gt_clk_isp_fe_pwr_ctrl    :  1;
        unsigned int gt_pclk_isp_perf          :  1;
        unsigned int gt_pclk_isp_tpc           :  1;
        unsigned int gt_clk_isp_fe_hdr         :  1;
        unsigned int gt_clk_isp_fe_top_hdr     :  1;
        unsigned int gt_aclk_isp_fe_hdr        :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_isp_fe_hres0       :  1;
        unsigned int gt_clk_isp_fe_top_hres0   :  1;
        unsigned int gt_aclk_isp_fe_hres0      :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_clk_isp_fe_hres1       :  1;
        unsigned int gt_clk_isp_fe_top_hres1   :  1;
        unsigned int gt_aclk_isp_fe_hres1      :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_isp_be             :  1;
        unsigned int gt_aclk_isp_be            :  1;
        unsigned int gt_clk_isp_pe             :  1;
        unsigned int gt_aclk_isp_pe            :  1;
        unsigned int gt_clk_isp_cve_la         :  1;
        unsigned int gt_aclk_isp_cve_la        :  1;
        unsigned int gt_clk_isp_cve_ga         :  1;
        unsigned int gt_aclk_isp_cve_ga        :  1;
        unsigned int gt_clk_isp_gpdma          :  1;
        unsigned int gt_pclk_isp_gpdma         :  1;
        unsigned int gt_clk_isp_cmddma         :  1;
        unsigned int gt_pclk_isp2csi_cfg       :  1;
        unsigned int gt_aclk_isp_axirouter_cfg :  1;
    } reg;
} isp_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_fe_top         :  1;
        unsigned int gt_aclk_isp_fe_top        :  1;
        unsigned int gt_clk_isp_fe_test        :  1;
        unsigned int gt_clk_isp2csi_fe         :  1;
        unsigned int gt_clk_isp_fe_pwr_ctrl    :  1;
        unsigned int gt_pclk_isp_perf          :  1;
        unsigned int gt_pclk_isp_tpc           :  1;
        unsigned int gt_clk_isp_fe_hdr         :  1;
        unsigned int gt_clk_isp_fe_top_hdr     :  1;
        unsigned int gt_aclk_isp_fe_hdr        :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_isp_fe_hres0       :  1;
        unsigned int gt_clk_isp_fe_top_hres0   :  1;
        unsigned int gt_aclk_isp_fe_hres0      :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_clk_isp_fe_hres1       :  1;
        unsigned int gt_clk_isp_fe_top_hres1   :  1;
        unsigned int gt_aclk_isp_fe_hres1      :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_isp_be             :  1;
        unsigned int gt_aclk_isp_be            :  1;
        unsigned int gt_clk_isp_pe             :  1;
        unsigned int gt_aclk_isp_pe            :  1;
        unsigned int gt_clk_isp_cve_la         :  1;
        unsigned int gt_aclk_isp_cve_la        :  1;
        unsigned int gt_clk_isp_cve_ga         :  1;
        unsigned int gt_aclk_isp_cve_ga        :  1;
        unsigned int gt_clk_isp_gpdma          :  1;
        unsigned int gt_pclk_isp_gpdma         :  1;
        unsigned int gt_clk_isp_cmddma         :  1;
        unsigned int gt_pclk_isp2csi_cfg       :  1;
        unsigned int gt_aclk_isp_axirouter_cfg :  1;
    } reg;
} isp_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_fe_top         :  1;
        unsigned int gt_aclk_isp_fe_top        :  1;
        unsigned int gt_clk_isp_fe_test        :  1;
        unsigned int gt_clk_isp2csi_fe         :  1;
        unsigned int gt_clk_isp_fe_pwr_ctrl    :  1;
        unsigned int gt_pclk_isp_perf          :  1;
        unsigned int gt_pclk_isp_tpc           :  1;
        unsigned int gt_clk_isp_fe_hdr         :  1;
        unsigned int gt_clk_isp_fe_top_hdr     :  1;
        unsigned int gt_aclk_isp_fe_hdr        :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_isp_fe_hres0       :  1;
        unsigned int gt_clk_isp_fe_top_hres0   :  1;
        unsigned int gt_aclk_isp_fe_hres0      :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_clk_isp_fe_hres1       :  1;
        unsigned int gt_clk_isp_fe_top_hres1   :  1;
        unsigned int gt_aclk_isp_fe_hres1      :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_isp_be             :  1;
        unsigned int gt_aclk_isp_be            :  1;
        unsigned int gt_clk_isp_pe             :  1;
        unsigned int gt_aclk_isp_pe            :  1;
        unsigned int gt_clk_isp_cve_la         :  1;
        unsigned int gt_aclk_isp_cve_la        :  1;
        unsigned int gt_clk_isp_cve_ga         :  1;
        unsigned int gt_aclk_isp_cve_ga        :  1;
        unsigned int gt_clk_isp_gpdma          :  1;
        unsigned int gt_pclk_isp_gpdma         :  1;
        unsigned int gt_clk_isp_cmddma         :  1;
        unsigned int gt_pclk_isp2csi_cfg       :  1;
        unsigned int gt_aclk_isp_axirouter_cfg :  1;
    } reg;
} isp_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_isp_fe_top         :  1;
        unsigned int st_aclk_isp_fe_top        :  1;
        unsigned int st_clk_isp_fe_test        :  1;
        unsigned int st_clk_isp2csi_fe         :  1;
        unsigned int st_clk_isp_fe_pwr_ctrl    :  1;
        unsigned int st_pclk_isp_perf          :  1;
        unsigned int st_pclk_isp_tpc           :  1;
        unsigned int st_clk_isp_fe_hdr         :  1;
        unsigned int st_clk_isp_fe_top_hdr     :  1;
        unsigned int st_aclk_isp_fe_hdr        :  1;
        unsigned int reserved_0                :  1;
        unsigned int st_clk_isp_fe_hres0       :  1;
        unsigned int st_clk_isp_fe_top_hres0   :  1;
        unsigned int st_aclk_isp_fe_hres0      :  1;
        unsigned int reserved_1                :  1;
        unsigned int st_clk_isp_fe_hres1       :  1;
        unsigned int st_clk_isp_fe_top_hres1   :  1;
        unsigned int st_aclk_isp_fe_hres1      :  1;
        unsigned int reserved_2                :  1;
        unsigned int st_clk_isp_be             :  1;
        unsigned int st_aclk_isp_be            :  1;
        unsigned int st_clk_isp_pe             :  1;
        unsigned int st_aclk_isp_pe            :  1;
        unsigned int st_clk_isp_cve_la         :  1;
        unsigned int st_aclk_isp_cve_la        :  1;
        unsigned int st_clk_isp_cve_ga         :  1;
        unsigned int st_aclk_isp_cve_ga        :  1;
        unsigned int st_clk_isp_gpdma          :  1;
        unsigned int st_pclk_isp_gpdma         :  1;
        unsigned int st_clk_isp_cmddma         :  1;
        unsigned int st_pclk_isp2csi_cfg       :  1;
        unsigned int st_aclk_isp_axirouter_cfg :  1;
    } reg;
} isp_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_isp_top_djtag   :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_isp_mcu_djtag   :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_isp_32k          :  1;
        unsigned int reserved_2              :  3;
        unsigned int gt_clk_isp_mcu_noc_cfg  :  1;
        unsigned int gt_clk_isp_mcu_noc_core :  1;
        unsigned int gt_clk_isp_mcu_noc_ub   :  1;
        unsigned int gt_aclk_isp_mcu2isp     :  1;
        unsigned int reserved_3              : 20;
    } reg;
} isp_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_isp_top_djtag   :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_isp_mcu_djtag   :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_isp_32k          :  1;
        unsigned int reserved_2              :  3;
        unsigned int gt_clk_isp_mcu_noc_cfg  :  1;
        unsigned int gt_clk_isp_mcu_noc_core :  1;
        unsigned int gt_clk_isp_mcu_noc_ub   :  1;
        unsigned int gt_aclk_isp_mcu2isp     :  1;
        unsigned int reserved_3              : 20;
    } reg;
} isp_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_isp_top_djtag   :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_isp_mcu_djtag   :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_isp_32k          :  1;
        unsigned int reserved_2              :  3;
        unsigned int gt_clk_isp_mcu_noc_cfg  :  1;
        unsigned int gt_clk_isp_mcu_noc_core :  1;
        unsigned int gt_clk_isp_mcu_noc_ub   :  1;
        unsigned int gt_aclk_isp_mcu2isp     :  1;
        unsigned int reserved_3              : 20;
    } reg;
} isp_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_aclk_isp_top_djtag   :  1;
        unsigned int reserved_0              :  1;
        unsigned int st_pclk_isp_mcu_djtag   :  1;
        unsigned int reserved_1              :  1;
        unsigned int st_clk_isp_32k          :  1;
        unsigned int reserved_2              :  3;
        unsigned int st_clk_isp_mcu_noc_cfg  :  1;
        unsigned int st_clk_isp_mcu_noc_core :  1;
        unsigned int st_clk_isp_mcu_noc_ub   :  1;
        unsigned int st_aclk_isp_mcu2isp     :  1;
        unsigned int reserved_3              : 20;
    } reg;
} isp_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_fe_top_n         :  1;
        unsigned int ip_rst_isp_fe_top_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_pwr_ctrl_n    :  1;
        unsigned int ip_rst_isp_fe_test_n        :  1;
        unsigned int ip_rst_isp_fe_hdr_n         :  1;
        unsigned int ip_rst_isp_fe_hdr_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_hres0_n       :  1;
        unsigned int ip_rst_isp_fe_hres0_cfg_n   :  1;
        unsigned int ip_rst_isp_fe_hres1_n       :  1;
        unsigned int ip_rst_isp_fe_hres1_cfg_n   :  1;
        unsigned int ip_rst_isp_be_n             :  1;
        unsigned int ip_rst_isp_be_cfg_n         :  1;
        unsigned int ip_rst_isp_pe_n             :  1;
        unsigned int ip_rst_isp_pe_cfg_n         :  1;
        unsigned int ip_rst_isp_cve_la_n         :  1;
        unsigned int ip_rst_isp_cve_la_cfg_n     :  1;
        unsigned int ip_rst_isp_cve_ga_n         :  1;
        unsigned int ip_rst_isp_cve_ga_cfg_n     :  1;
        unsigned int ip_rst_isp_cmddma_n         :  1;
        unsigned int ip_rst_isp_cmddma_cfg_n     :  1;
        unsigned int ip_rst_isp_gpdma_n          :  1;
        unsigned int ip_prst_isp_tpc_n           :  1;
        unsigned int ip_arst_isp_axirouter_cfg_n :  1;
        unsigned int ip_prst_isp2csi_cfg_n       :  1;
        unsigned int ip_rst_isp_32k_n            :  1;
        unsigned int ip_rst_isp_mcu_crg_n        :  1;
        unsigned int ip_rst_isp_mcu_n            :  1;
        unsigned int ip_prst_isp_mcu_djtag_n     :  1;
        unsigned int reserved_0                  :  4;
    } reg;
} isp_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_fe_top_n         :  1;
        unsigned int ip_rst_isp_fe_top_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_pwr_ctrl_n    :  1;
        unsigned int ip_rst_isp_fe_test_n        :  1;
        unsigned int ip_rst_isp_fe_hdr_n         :  1;
        unsigned int ip_rst_isp_fe_hdr_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_hres0_n       :  1;
        unsigned int ip_rst_isp_fe_hres0_cfg_n   :  1;
        unsigned int ip_rst_isp_fe_hres1_n       :  1;
        unsigned int ip_rst_isp_fe_hres1_cfg_n   :  1;
        unsigned int ip_rst_isp_be_n             :  1;
        unsigned int ip_rst_isp_be_cfg_n         :  1;
        unsigned int ip_rst_isp_pe_n             :  1;
        unsigned int ip_rst_isp_pe_cfg_n         :  1;
        unsigned int ip_rst_isp_cve_la_n         :  1;
        unsigned int ip_rst_isp_cve_la_cfg_n     :  1;
        unsigned int ip_rst_isp_cve_ga_n         :  1;
        unsigned int ip_rst_isp_cve_ga_cfg_n     :  1;
        unsigned int ip_rst_isp_cmddma_n         :  1;
        unsigned int ip_rst_isp_cmddma_cfg_n     :  1;
        unsigned int ip_rst_isp_gpdma_n          :  1;
        unsigned int ip_prst_isp_tpc_n           :  1;
        unsigned int ip_arst_isp_axirouter_cfg_n :  1;
        unsigned int ip_prst_isp2csi_cfg_n       :  1;
        unsigned int ip_rst_isp_32k_n            :  1;
        unsigned int ip_rst_isp_mcu_crg_n        :  1;
        unsigned int ip_rst_isp_mcu_n            :  1;
        unsigned int ip_prst_isp_mcu_djtag_n     :  1;
        unsigned int reserved_0                  :  4;
    } reg;
} isp_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_fe_top_n         :  1;
        unsigned int ip_rst_isp_fe_top_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_pwr_ctrl_n    :  1;
        unsigned int ip_rst_isp_fe_test_n        :  1;
        unsigned int ip_rst_isp_fe_hdr_n         :  1;
        unsigned int ip_rst_isp_fe_hdr_cfg_n     :  1;
        unsigned int ip_rst_isp_fe_hres0_n       :  1;
        unsigned int ip_rst_isp_fe_hres0_cfg_n   :  1;
        unsigned int ip_rst_isp_fe_hres1_n       :  1;
        unsigned int ip_rst_isp_fe_hres1_cfg_n   :  1;
        unsigned int ip_rst_isp_be_n             :  1;
        unsigned int ip_rst_isp_be_cfg_n         :  1;
        unsigned int ip_rst_isp_pe_n             :  1;
        unsigned int ip_rst_isp_pe_cfg_n         :  1;
        unsigned int ip_rst_isp_cve_la_n         :  1;
        unsigned int ip_rst_isp_cve_la_cfg_n     :  1;
        unsigned int ip_rst_isp_cve_ga_n         :  1;
        unsigned int ip_rst_isp_cve_ga_cfg_n     :  1;
        unsigned int ip_rst_isp_cmddma_n         :  1;
        unsigned int ip_rst_isp_cmddma_cfg_n     :  1;
        unsigned int ip_rst_isp_gpdma_n          :  1;
        unsigned int ip_prst_isp_tpc_n           :  1;
        unsigned int ip_arst_isp_axirouter_cfg_n :  1;
        unsigned int ip_prst_isp2csi_cfg_n       :  1;
        unsigned int ip_rst_isp_32k_n            :  1;
        unsigned int ip_rst_isp_mcu_crg_n        :  1;
        unsigned int ip_rst_isp_mcu_n            :  1;
        unsigned int ip_prst_isp_mcu_djtag_n     :  1;
        unsigned int reserved_0                  :  4;
    } reg;
} isp_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_isp_mcu_djtag_bypass      :  1;
        unsigned int clkrst_flag_isp_cfg_dcdr_bypass       :  1;
        unsigned int clkrst_flag_isp_cfg_axi_router_bypass :  1;
        unsigned int clkrst_flag_isp_gpdma_bypass          :  1;
        unsigned int clkrst_flag_isp_tpc_bypass            :  1;
        unsigned int clkrst_flag_isp_fe_hres1_bypass       :  1;
        unsigned int clkrst_flag_isp_fe_hres0_bypass       :  1;
        unsigned int clkrst_flag_isp_fe_hdr_bypass         :  1;
        unsigned int clkrst_flag_isp_fe_top_bypass         :  1;
        unsigned int clkrst_flag_isp_cmddma_bypass         :  1;
        unsigned int clkrst_flag_isp_cve_la_bypass         :  1;
        unsigned int clkrst_flag_isp_cve_ga_bypass         :  1;
        unsigned int clkrst_flag_isp_pe_top_bypass         :  1;
        unsigned int clkrst_flag_isp_be_top_bypass         :  1;
        unsigned int clkrst_flag_isp_fe_bypass             :  1;
        unsigned int reserved_0                            : 17;
    } reg;
} isp_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_isp_crg_tail : 32;
    } reg;
} isp_crg_m_tail_t;

#endif
