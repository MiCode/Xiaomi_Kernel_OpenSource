/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for media1_crg
 *
 */

#ifndef __MEDIA1_CRG_REGIF_H__
#define __MEDIA1_CRG_REGIF_H__

#define MEDIA1_CRG_CLKSW0                     0x0800
#define MEDIA1_CRG_CLKSW0_SEL_CLK_MEDIA1_NOC_DATA_SHIFT                      6
#define MEDIA1_CRG_CLKSW0_SEL_CLK_MEDIA1_NOC_DATA_MASK                       0x000003c0
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU_DSC1_SHIFT                             10
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU_DSC1_MASK                              0x00000400
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU_DSC0_SHIFT                             11
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU_DSC0_MASK                              0x00000800
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU2DSI_IPI1_SHIFT                         12
#define MEDIA1_CRG_CLKSW0_SEL_CLK_DPU2DSI_IPI1_MASK                          0x00001000
#define MEDIA1_CRG_CLKST0                     0x0804
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_VEU_INI_SHIFT                       4
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_VEU_INI_MASK                        0x000000f0
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_VDEC_CORE_SHIFT                         8
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_VDEC_CORE_MASK                          0x00000f00
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_MEDIA1_NOC_DATA_SHIFT                   12
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_MEDIA1_NOC_DATA_MASK                    0x0000f000
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_DSC1_SHIFT                          16
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_DSC1_MASK                           0x00030000
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_DSC0_SHIFT                          18
#define MEDIA1_CRG_CLKST0_SW_ACK_CLK_DPU_DSC0_MASK                           0x000c0000
#define MEDIA1_CRG_CLKST0_SW_ACK_PCLK_MEDIA1_SYS_CFG_SHIFT                   20
#define MEDIA1_CRG_CLKST0_SW_ACK_PCLK_MEDIA1_SYS_CFG_MASK                    0x00f00000
#define MEDIA1_CRG_CLKDIV1                    0x0808
#define MEDIA1_CRG_CLKDIV1_DIV_PCLK_MEDIA1_SYS_CFG_SHIFT                     1
#define MEDIA1_CRG_CLKDIV1_DIV_PCLK_MEDIA1_SYS_CFG_MASK                      0x0000007e
#define MEDIA1_CRG_CLKDIV1_SC_GT_CLK_DPU_VEU_INI_SHIFT                       7
#define MEDIA1_CRG_CLKDIV1_SC_GT_CLK_DPU_VEU_INI_MASK                        0x00000080
#define MEDIA1_CRG_CLKDIV1_DIV_SW_CLK_DPU_VEU_INI_SHIFT                      8
#define MEDIA1_CRG_CLKDIV1_DIV_SW_CLK_DPU_VEU_INI_MASK                       0x00003f00
#define MEDIA1_CRG_CLKDIV2                    0x080c
#define MEDIA1_CRG_CLKDIV2_SC_GT_CLK_VDEC_CORE_SHIFT                         0
#define MEDIA1_CRG_CLKDIV2_SC_GT_CLK_VDEC_CORE_MASK                          0x00000001
#define MEDIA1_CRG_CLKDIV2_DIV_CLK_VDEC_CORE_SHIFT                           1
#define MEDIA1_CRG_CLKDIV2_DIV_CLK_VDEC_CORE_MASK                            0x0000007e
#define MEDIA1_CRG_CLKDIV2_SC_GT_CLK_MEDIA1_NOC_DATA_SHIFT                   7
#define MEDIA1_CRG_CLKDIV2_SC_GT_CLK_MEDIA1_NOC_DATA_MASK                    0x00000080
#define MEDIA1_CRG_CLKDIV2_DIV_CLK_MEDIA1_NOC_DATA_SHIFT                     8
#define MEDIA1_CRG_CLKDIV2_DIV_CLK_MEDIA1_NOC_DATA_MASK                      0x00003f00
#define MEDIA1_CRG_CLKDIV3                    0x0810
#define MEDIA1_CRG_CLKDIV4                    0x0814
#define MEDIA1_CRG_CLKDIV4_SC_GT_CLK_MEDIA1_HPM_SHIFT                        0
#define MEDIA1_CRG_CLKDIV4_SC_GT_CLK_MEDIA1_HPM_MASK                         0x00000001
#define MEDIA1_CRG_CLKDIV4_DIV_CLK_MEDIA1_HPM_SHIFT                          1
#define MEDIA1_CRG_CLKDIV4_DIV_CLK_MEDIA1_HPM_MASK                           0x0000007e
#define MEDIA1_CRG_CLKDIV5                    0x0818
#define MEDIA1_CRG_CLKST1                     0x081c
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_HPM_SHIFT                      2
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_HPM_MASK                       0x00000004
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_VDEC_CORE_SHIFT                       5
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_VDEC_CORE_MASK                        0x00000020
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_NOC_DATA_SHIFT                 6
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_MEDIA1_NOC_DATA_MASK                  0x00000040
#define MEDIA1_CRG_CLKST1_DIV_DONE_PCLK_MEDIA1_SYS_CFG_SHIFT                 7
#define MEDIA1_CRG_CLKST1_DIV_DONE_PCLK_MEDIA1_SYS_CFG_MASK                  0x00000080
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_DPU_VEU_INI_SHIFT                     8
#define MEDIA1_CRG_CLKST1_DIV_DONE_CLK_DPU_VEU_INI_MASK                      0x00000100
#define MEDIA1_CRG_CLKGT0_SET                 0x0820
#define MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_CUB_PERF_SHIFT                  0
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_CUB_PERF_SHIFT                  1
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_M1CUB_DATA_SHIFT                        2
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_MEDIA1_NOC_DATA_SHIFT                   3
#define MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_TCU_SHIFT                       4
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DISP_CUB_CFG_SHIFT                      6
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_NOC_CFG_SHIFT                           7
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DPU_NOC_XUB_CFG_SHIFT                  8
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DSI_CFG_SHIFT                          9
#define MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_BIST_SW_SHIFT                   10
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_MEDIA1_HPM_SHIFT                        11
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DPU_P2_PERFMON_SHIFT                   12
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DPU_P1H1_PERFMON_SHIFT                 13
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DPU_P1H0_PERFMON_SHIFT                 14
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_DPU_P0_PERFMON_SHIFT                   15
#define MEDIA1_CRG_CLKGT0_SET_GT_ACLK_MEDIA1_PERF_SHIFT                      16
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_BIST_SHIFT                      17
#define MEDIA1_CRG_CLKGT0_SET_GT_PCLK_MEDIA1_PERF_SHIFT                      18
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DSI_IPI0_SHIFT                      20
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DSI_IPI1_SHIFT                      21
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DP_IPI0_SHIFT                       22
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DP_IPI1_SHIFT                       23
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DP_IPI2_SHIFT                       24
#define MEDIA1_CRG_CLKGT0_SET_GT_CLK_DPU_DP_IPI3_SHIFT                       25
#define MEDIA1_CRG_CLKGT0_CLR                 0x0824
#define MEDIA1_CRG_CLKGT0_CLR_GT_ACLK_MEDIA1_CUB_PERF_SHIFT                  0
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_MEDIA1_CUB_PERF_SHIFT                  1
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_M1CUB_DATA_SHIFT                        2
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_MEDIA1_NOC_DATA_SHIFT                   3
#define MEDIA1_CRG_CLKGT0_CLR_GT_ACLK_MEDIA1_TCU_SHIFT                       4
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DISP_CUB_CFG_SHIFT                      6
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_NOC_CFG_SHIFT                           7
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DPU_NOC_XUB_CFG_SHIFT                  8
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DSI_CFG_SHIFT                          9
#define MEDIA1_CRG_CLKGT0_CLR_GT_ACLK_MEDIA1_BIST_SW_SHIFT                   10
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_MEDIA1_HPM_SHIFT                        11
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DPU_P2_PERFMON_SHIFT                   12
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DPU_P1H1_PERFMON_SHIFT                 13
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DPU_P1H0_PERFMON_SHIFT                 14
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_DPU_P0_PERFMON_SHIFT                   15
#define MEDIA1_CRG_CLKGT0_CLR_GT_ACLK_MEDIA1_PERF_SHIFT                      16
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_MEDIA1_BIST_SHIFT                      17
#define MEDIA1_CRG_CLKGT0_CLR_GT_PCLK_MEDIA1_PERF_SHIFT                      18
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DSI_IPI0_SHIFT                      20
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DSI_IPI1_SHIFT                      21
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DP_IPI0_SHIFT                       22
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DP_IPI1_SHIFT                       23
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DP_IPI2_SHIFT                       24
#define MEDIA1_CRG_CLKGT0_CLR_GT_CLK_DPU_DP_IPI3_SHIFT                       25
#define MEDIA1_CRG_CLKGT0_READ                0x0828
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_CUB_PERF_SHIFT                 0
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_CUB_PERF_MASK                  0x00000001
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_CUB_PERF_SHIFT                 1
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_CUB_PERF_MASK                  0x00000002
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_M1CUB_DATA_SHIFT                       2
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_M1CUB_DATA_MASK                        0x00000004
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_MEDIA1_NOC_DATA_SHIFT                  3
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_MEDIA1_NOC_DATA_MASK                   0x00000008
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_TCU_SHIFT                      4
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_TCU_MASK                       0x00000010
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DISP_CUB_CFG_SHIFT                     6
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DISP_CUB_CFG_MASK                      0x00000040
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_NOC_CFG_SHIFT                          7
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_NOC_CFG_MASK                           0x00000080
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_NOC_XUB_CFG_SHIFT                 8
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_NOC_XUB_CFG_MASK                  0x00000100
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DSI_CFG_SHIFT                         9
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DSI_CFG_MASK                          0x00000200
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_BIST_SW_SHIFT                  10
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_BIST_SW_MASK                   0x00000400
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_MEDIA1_HPM_SHIFT                       11
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_MEDIA1_HPM_MASK                        0x00000800
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P2_PERFMON_SHIFT                  12
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P2_PERFMON_MASK                   0x00001000
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P1H1_PERFMON_SHIFT                13
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P1H1_PERFMON_MASK                 0x00002000
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P1H0_PERFMON_SHIFT                14
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P1H0_PERFMON_MASK                 0x00004000
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P0_PERFMON_SHIFT                  15
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_DPU_P0_PERFMON_MASK                   0x00008000
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_PERF_SHIFT                     16
#define MEDIA1_CRG_CLKGT0_READ_GT_ACLK_MEDIA1_PERF_MASK                      0x00010000
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_BIST_SHIFT                     17
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_BIST_MASK                      0x00020000
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_PERF_SHIFT                     18
#define MEDIA1_CRG_CLKGT0_READ_GT_PCLK_MEDIA1_PERF_MASK                      0x00040000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DSI_IPI0_SHIFT                     20
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DSI_IPI0_MASK                      0x00100000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DSI_IPI1_SHIFT                     21
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DSI_IPI1_MASK                      0x00200000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI0_SHIFT                      22
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI0_MASK                       0x00400000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI1_SHIFT                      23
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI1_MASK                       0x00800000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI2_SHIFT                      24
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI2_MASK                       0x01000000
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI3_SHIFT                      25
#define MEDIA1_CRG_CLKGT0_READ_GT_CLK_DPU_DP_IPI3_MASK                       0x02000000
#define MEDIA1_CRG_CLKST2                     0x082c
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_CUB_PERF_SHIFT                      0
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_CUB_PERF_MASK                       0x00000001
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_CUB_PERF_SHIFT                      1
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_CUB_PERF_MASK                       0x00000002
#define MEDIA1_CRG_CLKST2_ST_CLK_M1CUB_DATA_SHIFT                            2
#define MEDIA1_CRG_CLKST2_ST_CLK_M1CUB_DATA_MASK                             0x00000004
#define MEDIA1_CRG_CLKST2_ST_CLK_MEDIA1_NOC_DATA_SHIFT                       3
#define MEDIA1_CRG_CLKST2_ST_CLK_MEDIA1_NOC_DATA_MASK                        0x00000008
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_TCU_SHIFT                           4
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_TCU_MASK                            0x00000010
#define MEDIA1_CRG_CLKST2_ST_CLK_DISP_CUB_CFG_SHIFT                          6
#define MEDIA1_CRG_CLKST2_ST_CLK_DISP_CUB_CFG_MASK                           0x00000040
#define MEDIA1_CRG_CLKST2_ST_CLK_NOC_CFG_SHIFT                               7
#define MEDIA1_CRG_CLKST2_ST_CLK_NOC_CFG_MASK                                0x00000080
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_NOC_XUB_CFG_SHIFT                      8
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_NOC_XUB_CFG_MASK                       0x00000100
#define MEDIA1_CRG_CLKST2_ST_PCLK_DSI_CFG_SHIFT                              9
#define MEDIA1_CRG_CLKST2_ST_PCLK_DSI_CFG_MASK                               0x00000200
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_BIST_SW_SHIFT                       10
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_BIST_SW_MASK                        0x00000400
#define MEDIA1_CRG_CLKST2_ST_CLK_MEDIA1_HPM_SHIFT                            11
#define MEDIA1_CRG_CLKST2_ST_CLK_MEDIA1_HPM_MASK                             0x00000800
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P2_PERFMON_SHIFT                       12
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P2_PERFMON_MASK                        0x00001000
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P1H1_PERFMON_SHIFT                     13
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P1H1_PERFMON_MASK                      0x00002000
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P1H0_PERFMON_SHIFT                     14
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P1H0_PERFMON_MASK                      0x00004000
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P0_PERFMON_SHIFT                       15
#define MEDIA1_CRG_CLKST2_ST_PCLK_DPU_P0_PERFMON_MASK                        0x00008000
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_PERF_SHIFT                          16
#define MEDIA1_CRG_CLKST2_ST_ACLK_MEDIA1_PERF_MASK                           0x00010000
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_BIST_SHIFT                          17
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_BIST_MASK                           0x00020000
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_PERF_SHIFT                          18
#define MEDIA1_CRG_CLKST2_ST_PCLK_MEDIA1_PERF_MASK                           0x00040000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DSI_IPI0_SHIFT                          20
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DSI_IPI0_MASK                           0x00100000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DSI_IPI1_SHIFT                          21
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DSI_IPI1_MASK                           0x00200000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI0_SHIFT                           22
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI0_MASK                            0x00400000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI1_SHIFT                           23
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI1_MASK                            0x00800000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI2_SHIFT                           24
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI2_MASK                            0x01000000
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI3_SHIFT                           25
#define MEDIA1_CRG_CLKST2_ST_CLK_DPU_DP_IPI3_MASK                            0x02000000
#define MEDIA1_CRG_CLKGT1_SET                 0x0830
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P0_SHIFT                            0
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P1H0_SHIFT                          1
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P1H1_SHIFT                          2
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P2_SHIFT                            3
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P3_SHIFT                            4
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_DSC0_SHIFT                          5
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_DSC1_SHIFT                          6
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_VEU_SHIFT                           7
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P1H0_AXI_SHIFT                      8
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P1H1_AXI_SHIFT                      9
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P2_AXI_SHIFT                        10
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_P0_AXI_SHIFT                        11
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_NOC_DATA_SHIFT                      13
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DPU_VEU_AXI_SHIFT                       14
#define MEDIA1_CRG_CLKGT1_SET_GT_PCLK_DPU_CFG_SHIFT                          19
#define MEDIA1_CRG_CLKGT1_SET_GT_PCLK_VEU_CFG_SHIFT                          20
#define MEDIA1_CRG_CLKGT1_SET_GT_PCLK_VEU_PERF_SHIFT                         29
#define MEDIA1_CRG_CLKGT1_SET_GT_CLK_DISP_CUB_DATA_SHIFT                     30
#define MEDIA1_CRG_CLKGT1_CLR                 0x0834
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P0_SHIFT                            0
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P1H0_SHIFT                          1
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P1H1_SHIFT                          2
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P2_SHIFT                            3
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P3_SHIFT                            4
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_DSC0_SHIFT                          5
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_DSC1_SHIFT                          6
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_VEU_SHIFT                           7
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P1H0_AXI_SHIFT                      8
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P1H1_AXI_SHIFT                      9
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P2_AXI_SHIFT                        10
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_P0_AXI_SHIFT                        11
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_NOC_DATA_SHIFT                      13
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DPU_VEU_AXI_SHIFT                       14
#define MEDIA1_CRG_CLKGT1_CLR_GT_PCLK_DPU_CFG_SHIFT                          19
#define MEDIA1_CRG_CLKGT1_CLR_GT_PCLK_VEU_CFG_SHIFT                          20
#define MEDIA1_CRG_CLKGT1_CLR_GT_PCLK_VEU_PERF_SHIFT                         29
#define MEDIA1_CRG_CLKGT1_CLR_GT_CLK_DISP_CUB_DATA_SHIFT                     30
#define MEDIA1_CRG_CLKGT1_READ                0x0838
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P0_SHIFT                           0
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P0_MASK                            0x00000001
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H0_SHIFT                         1
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H0_MASK                          0x00000002
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H1_SHIFT                         2
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H1_MASK                          0x00000004
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P2_SHIFT                           3
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P2_MASK                            0x00000008
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P3_SHIFT                           4
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P3_MASK                            0x00000010
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_DSC0_SHIFT                         5
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_DSC0_MASK                          0x00000020
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_DSC1_SHIFT                         6
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_DSC1_MASK                          0x00000040
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_VEU_SHIFT                          7
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_VEU_MASK                           0x00000080
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H0_AXI_SHIFT                     8
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H0_AXI_MASK                      0x00000100
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H1_AXI_SHIFT                     9
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P1H1_AXI_MASK                      0x00000200
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P2_AXI_SHIFT                       10
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P2_AXI_MASK                        0x00000400
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P0_AXI_SHIFT                       11
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_P0_AXI_MASK                        0x00000800
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_NOC_DATA_SHIFT                     13
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_NOC_DATA_MASK                      0x00002000
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_VEU_AXI_SHIFT                      14
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DPU_VEU_AXI_MASK                       0x00004000
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_DPU_CFG_SHIFT                         19
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_DPU_CFG_MASK                          0x00080000
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_VEU_CFG_SHIFT                         20
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_VEU_CFG_MASK                          0x00100000
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_VEU_PERF_SHIFT                        29
#define MEDIA1_CRG_CLKGT1_READ_GT_PCLK_VEU_PERF_MASK                         0x20000000
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DISP_CUB_DATA_SHIFT                    30
#define MEDIA1_CRG_CLKGT1_READ_GT_CLK_DISP_CUB_DATA_MASK                     0x40000000
#define MEDIA1_CRG_CLKST3                     0x083c
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P0_SHIFT                                0
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P0_MASK                                 0x00000001
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H0_SHIFT                              1
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H0_MASK                               0x00000002
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H1_SHIFT                              2
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H1_MASK                               0x00000004
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P2_SHIFT                                3
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P2_MASK                                 0x00000008
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P3_SHIFT                                4
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P3_MASK                                 0x00000010
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_DSC0_SHIFT                              5
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_DSC0_MASK                               0x00000020
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_DSC1_SHIFT                              6
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_DSC1_MASK                               0x00000040
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_VEU_SHIFT                               7
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_VEU_MASK                                0x00000080
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H0_AXI_SHIFT                          8
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H0_AXI_MASK                           0x00000100
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H1_AXI_SHIFT                          9
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P1H1_AXI_MASK                           0x00000200
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P2_AXI_SHIFT                            10
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P2_AXI_MASK                             0x00000400
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P0_AXI_SHIFT                            11
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_P0_AXI_MASK                             0x00000800
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_NOC_DATA_SHIFT                          13
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_NOC_DATA_MASK                           0x00002000
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_VEU_AXI_SHIFT                           14
#define MEDIA1_CRG_CLKST3_ST_CLK_DPU_VEU_AXI_MASK                            0x00004000
#define MEDIA1_CRG_CLKST3_ST_PCLK_DPU_CFG_SHIFT                              19
#define MEDIA1_CRG_CLKST3_ST_PCLK_DPU_CFG_MASK                               0x00080000
#define MEDIA1_CRG_CLKST3_ST_PCLK_VEU_CFG_SHIFT                              20
#define MEDIA1_CRG_CLKST3_ST_PCLK_VEU_CFG_MASK                               0x00100000
#define MEDIA1_CRG_CLKST3_ST_PCLK_VEU_PERF_SHIFT                             29
#define MEDIA1_CRG_CLKST3_ST_PCLK_VEU_PERF_MASK                              0x20000000
#define MEDIA1_CRG_CLKST3_ST_CLK_DISP_CUB_DATA_SHIFT                         30
#define MEDIA1_CRG_CLKST3_ST_CLK_DISP_CUB_DATA_MASK                          0x40000000
#define MEDIA1_CRG_CLKGT2_SET                 0x0840
#define MEDIA1_CRG_CLKGT2_SET_GT_CLK_VDEC_CORE_SHIFT                         0
#define MEDIA1_CRG_CLKGT2_SET_GT_ACLK_VDEC_DATA_SHIFT                        1
#define MEDIA1_CRG_CLKGT2_SET_GT_PCLK_VDEC_CFG_SHIFT                         4
#define MEDIA1_CRG_CLKGT2_SET_GT_PCLK_VDEC_PERF_SHIFT                        6
#define MEDIA1_CRG_CLKGT2_SET_GT_CLK_DPU_DVFS_SHIFT                          7
#define MEDIA1_CRG_CLKGT2_SET_GT_CLK_DPU_DVFS_DISP_SHIFT                     8
#define MEDIA1_CRG_CLKGT2_CLR                 0x0844
#define MEDIA1_CRG_CLKGT2_CLR_GT_CLK_VDEC_CORE_SHIFT                         0
#define MEDIA1_CRG_CLKGT2_CLR_GT_ACLK_VDEC_DATA_SHIFT                        1
#define MEDIA1_CRG_CLKGT2_CLR_GT_PCLK_VDEC_CFG_SHIFT                         4
#define MEDIA1_CRG_CLKGT2_CLR_GT_PCLK_VDEC_PERF_SHIFT                        6
#define MEDIA1_CRG_CLKGT2_CLR_GT_CLK_DPU_DVFS_SHIFT                          7
#define MEDIA1_CRG_CLKGT2_CLR_GT_CLK_DPU_DVFS_DISP_SHIFT                     8
#define MEDIA1_CRG_CLKGT2_READ                0x0848
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_VDEC_CORE_SHIFT                        0
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_VDEC_CORE_MASK                         0x00000001
#define MEDIA1_CRG_CLKGT2_READ_GT_ACLK_VDEC_DATA_SHIFT                       1
#define MEDIA1_CRG_CLKGT2_READ_GT_ACLK_VDEC_DATA_MASK                        0x00000002
#define MEDIA1_CRG_CLKGT2_READ_GT_PCLK_VDEC_CFG_SHIFT                        4
#define MEDIA1_CRG_CLKGT2_READ_GT_PCLK_VDEC_CFG_MASK                         0x00000010
#define MEDIA1_CRG_CLKGT2_READ_GT_PCLK_VDEC_PERF_SHIFT                       6
#define MEDIA1_CRG_CLKGT2_READ_GT_PCLK_VDEC_PERF_MASK                        0x00000040
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_DPU_DVFS_SHIFT                         7
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_DPU_DVFS_MASK                          0x00000080
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_DPU_DVFS_DISP_SHIFT                    8
#define MEDIA1_CRG_CLKGT2_READ_GT_CLK_DPU_DVFS_DISP_MASK                     0x00000100
#define MEDIA1_CRG_CLKST4                     0x084c
#define MEDIA1_CRG_CLKST4_ST_CLK_VDEC_CORE_SHIFT                             0
#define MEDIA1_CRG_CLKST4_ST_CLK_VDEC_CORE_MASK                              0x00000001
#define MEDIA1_CRG_CLKST4_ST_ACLK_VDEC_DATA_SHIFT                            1
#define MEDIA1_CRG_CLKST4_ST_ACLK_VDEC_DATA_MASK                             0x00000002
#define MEDIA1_CRG_CLKST4_ST_PCLK_VDEC_CFG_SHIFT                             4
#define MEDIA1_CRG_CLKST4_ST_PCLK_VDEC_CFG_MASK                              0x00000010
#define MEDIA1_CRG_CLKST4_ST_PCLK_VDEC_PERF_SHIFT                            6
#define MEDIA1_CRG_CLKST4_ST_PCLK_VDEC_PERF_MASK                             0x00000040
#define MEDIA1_CRG_CLKST4_ST_CLK_DPU_DVFS_M1_SHIFT                           7
#define MEDIA1_CRG_CLKST4_ST_CLK_DPU_DVFS_M1_MASK                            0x00000080
#define MEDIA1_CRG_CLKST4_ST_CLK_DPU_DVFS_DISP_SHIFT                         8
#define MEDIA1_CRG_CLKST4_ST_CLK_DPU_DVFS_DISP_MASK                          0x00000100
#define MEDIA1_CRG_CLKGT3_SET                 0x0850
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_VEU_CFG_SHIFT                           0
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_VEU_CFG_AXI_SHIFT                       1
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P0_SHIFT                        2
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P1H0_SHIFT                      3
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P1H1_SHIFT                      4
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P2_SHIFT                        5
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P3_SHIFT                        6
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P1H0_AXI_SHIFT                  7
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P1H1_AXI_SHIFT                  8
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P2_AXI_SHIFT                    9
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CFG_P0_AXI_SHIFT                    10
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P0_SHIFT                       11
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P1H0_SHIFT                     12
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P1H1_SHIFT                     13
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P2_SHIFT                       14
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P3_SHIFT                       15
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P1H0_AXI_SHIFT                 16
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P1H1_AXI_SHIFT                 17
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P2_AXI_SHIFT                   18
#define MEDIA1_CRG_CLKGT3_SET_GT_CLK_DPU_CORE_P0_AXI_SHIFT                   19
#define MEDIA1_CRG_CLKGT3_SET_GT_BACKUP_CFG_TOP_MCLK_SHIFT                   20
#define MEDIA1_CRG_CLKGT3_SET_GT_BACKUP_CFG_TOP_ACLK_SHIFT                   21
#define MEDIA1_CRG_CLKGT3_CLR                 0x0854
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_VEU_CFG_SHIFT                           0
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_VEU_CFG_AXI_SHIFT                       1
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P0_SHIFT                        2
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P1H0_SHIFT                      3
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P1H1_SHIFT                      4
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P2_SHIFT                        5
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P3_SHIFT                        6
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P1H0_AXI_SHIFT                  7
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P1H1_AXI_SHIFT                  8
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P2_AXI_SHIFT                    9
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CFG_P0_AXI_SHIFT                    10
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P0_SHIFT                       11
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P1H0_SHIFT                     12
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P1H1_SHIFT                     13
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P2_SHIFT                       14
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P3_SHIFT                       15
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P1H0_AXI_SHIFT                 16
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P1H1_AXI_SHIFT                 17
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P2_AXI_SHIFT                   18
#define MEDIA1_CRG_CLKGT3_CLR_GT_CLK_DPU_CORE_P0_AXI_SHIFT                   19
#define MEDIA1_CRG_CLKGT3_CLR_GT_BACKUP_CFG_TOP_MCLK_SHIFT                   20
#define MEDIA1_CRG_CLKGT3_CLR_GT_BACKUP_CFG_TOP_ACLK_SHIFT                   21
#define MEDIA1_CRG_CLKGT3_READ                0x0858
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_VEU_CFG_SHIFT                          0
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_VEU_CFG_MASK                           0x00000001
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_VEU_CFG_AXI_SHIFT                      1
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_VEU_CFG_AXI_MASK                       0x00000002
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P0_SHIFT                       2
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P0_MASK                        0x00000004
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H0_SHIFT                     3
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H0_MASK                      0x00000008
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H1_SHIFT                     4
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H1_MASK                      0x00000010
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P2_SHIFT                       5
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P2_MASK                        0x00000020
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P3_SHIFT                       6
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P3_MASK                        0x00000040
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H0_AXI_SHIFT                 7
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H0_AXI_MASK                  0x00000080
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H1_AXI_SHIFT                 8
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P1H1_AXI_MASK                  0x00000100
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P2_AXI_SHIFT                   9
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P2_AXI_MASK                    0x00000200
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P0_AXI_SHIFT                   10
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CFG_P0_AXI_MASK                    0x00000400
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P0_SHIFT                      11
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P0_MASK                       0x00000800
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H0_SHIFT                    12
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H0_MASK                     0x00001000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H1_SHIFT                    13
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H1_MASK                     0x00002000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P2_SHIFT                      14
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P2_MASK                       0x00004000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P3_SHIFT                      15
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P3_MASK                       0x00008000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H0_AXI_SHIFT                16
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H0_AXI_MASK                 0x00010000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H1_AXI_SHIFT                17
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P1H1_AXI_MASK                 0x00020000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P2_AXI_SHIFT                  18
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P2_AXI_MASK                   0x00040000
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P0_AXI_SHIFT                  19
#define MEDIA1_CRG_CLKGT3_READ_GT_CLK_DPU_CORE_P0_AXI_MASK                   0x00080000
#define MEDIA1_CRG_CLKGT3_READ_GT_BACKUP_CFG_TOP_MCLK_SHIFT                  20
#define MEDIA1_CRG_CLKGT3_READ_GT_BACKUP_CFG_TOP_MCLK_MASK                   0x00100000
#define MEDIA1_CRG_CLKGT3_READ_GT_BACKUP_CFG_TOP_ACLK_SHIFT                  21
#define MEDIA1_CRG_CLKGT3_READ_GT_BACKUP_CFG_TOP_ACLK_MASK                   0x00200000
#define MEDIA1_CRG_CLKST5                     0x085c
#define MEDIA1_CRG_CLKST5_ST_CLK_VEU_CFG_SHIFT                               0
#define MEDIA1_CRG_CLKST5_ST_CLK_VEU_CFG_MASK                                0x00000001
#define MEDIA1_CRG_CLKST5_ST_CLK_VEU_CFG_AXI_SHIFT                           1
#define MEDIA1_CRG_CLKST5_ST_CLK_VEU_CFG_AXI_MASK                            0x00000002
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P0_SHIFT                            2
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P0_MASK                             0x00000004
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H0_SHIFT                          3
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H0_MASK                           0x00000008
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H1_SHIFT                          4
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H1_MASK                           0x00000010
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P2_SHIFT                            5
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P2_MASK                             0x00000020
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P3_SHIFT                            6
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P3_MASK                             0x00000040
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H0_AXI_SHIFT                      7
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H0_AXI_MASK                       0x00000080
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H1_AXI_SHIFT                      8
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P1H1_AXI_MASK                       0x00000100
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P2_AXI_SHIFT                        9
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P2_AXI_MASK                         0x00000200
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P0_AXI_SHIFT                        10
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CFG_P0_AXI_MASK                         0x00000400
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P0_SHIFT                           11
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P0_MASK                            0x00000800
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H0_SHIFT                         12
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H0_MASK                          0x00001000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H1_SHIFT                         13
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H1_MASK                          0x00002000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P2_SHIFT                           14
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P2_MASK                            0x00004000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P3_SHIFT                           15
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P3_MASK                            0x00008000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H0_AXI_SHIFT                     16
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H0_AXI_MASK                      0x00010000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H1_AXI_SHIFT                     17
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P1H1_AXI_MASK                      0x00020000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P2_AXI_SHIFT                       18
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P2_AXI_MASK                        0x00040000
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P0_AXI_SHIFT                       19
#define MEDIA1_CRG_CLKST5_ST_CLK_DPU_CORE_P0_AXI_MASK                        0x00080000
#define MEDIA1_CRG_CLKST5_ST_BACKUP_CFG_TOP_MCLK_SHIFT                       20
#define MEDIA1_CRG_CLKST5_ST_BACKUP_CFG_TOP_MCLK_MASK                        0x00100000
#define MEDIA1_CRG_CLKST5_ST_BACKUP_CFG_TOP_ACLK_SHIFT                       21
#define MEDIA1_CRG_CLKST5_ST_BACKUP_CFG_TOP_ACLK_MASK                        0x00200000
#define MEDIA1_CRG_CLKST6                     0x0874
#define MEDIA1_CRG_CLKST6_DIV_CLK_MEDIA1_NOC_DATA_INI_SHIFT                  1
#define MEDIA1_CRG_CLKST6_DIV_CLK_MEDIA1_NOC_DATA_INI_MASK                   0x0000007e
#define MEDIA1_CRG_CLKST6_DIV_CLK_DPU_VEU_INI_SHIFT                          19
#define MEDIA1_CRG_CLKST6_DIV_CLK_DPU_VEU_INI_MASK                           0x01f80000
#define MEDIA1_CRG_RST0_SET                   0x0880
#define MEDIA1_CRG_RST0_SET_IP_RST_VDEC_CORE_N_SHIFT                         2
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DSI0_N_SHIFT                          6
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DSI1_N_SHIFT                          7
#define MEDIA1_CRG_RST0_SET_IP_RST_DISP_NOC_CFG_N_SHIFT                      9
#define MEDIA1_CRG_RST0_SET_IP_RST_DISP_NOC_DATA_N_SHIFT                     10
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DSC1_N_SHIFT                          14
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DSC0_N_SHIFT                          15
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_N_SHIFT                               22
#define MEDIA1_CRG_RST0_SET_IP_RST_DISP_CUB_CFG_N_SHIFT                      23
#define MEDIA1_CRG_RST0_SET_IP_RST_MEDIA1_HPM_N_SHIFT                        24
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_CRG_N_SHIFT                           25
#define MEDIA1_CRG_RST0_SET_IP_RST_VEU_N_SHIFT                               26
#define MEDIA1_CRG_RST0_SET_IP_RST_VEU_CRG_N_SHIFT                           27
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DVFS_N_SHIFT                          28
#define MEDIA1_CRG_RST0_SET_IP_RST_DISP_CUB_DATA_N_SHIFT                     29
#define MEDIA1_CRG_RST0_SET_IP_RST_MEDIA1_TCU_N_SHIFT                        30
#define MEDIA1_CRG_RST0_SET_IP_RST_DPU_DVFS_DISP_N_SHIFT                     31
#define MEDIA1_CRG_RST0_CLR                   0x0884
#define MEDIA1_CRG_RST0_CLR_IP_RST_VDEC_CORE_N_SHIFT                         2
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DSI0_N_SHIFT                          6
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DSI1_N_SHIFT                          7
#define MEDIA1_CRG_RST0_CLR_IP_RST_DISP_NOC_CFG_N_SHIFT                      9
#define MEDIA1_CRG_RST0_CLR_IP_RST_DISP_NOC_DATA_N_SHIFT                     10
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DSC1_N_SHIFT                          14
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DSC0_N_SHIFT                          15
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_N_SHIFT                               22
#define MEDIA1_CRG_RST0_CLR_IP_RST_DISP_CUB_CFG_N_SHIFT                      23
#define MEDIA1_CRG_RST0_CLR_IP_RST_MEDIA1_HPM_N_SHIFT                        24
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_CRG_N_SHIFT                           25
#define MEDIA1_CRG_RST0_CLR_IP_RST_VEU_N_SHIFT                               26
#define MEDIA1_CRG_RST0_CLR_IP_RST_VEU_CRG_N_SHIFT                           27
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DVFS_N_SHIFT                          28
#define MEDIA1_CRG_RST0_CLR_IP_RST_DISP_CUB_DATA_N_SHIFT                     29
#define MEDIA1_CRG_RST0_CLR_IP_RST_MEDIA1_TCU_N_SHIFT                        30
#define MEDIA1_CRG_RST0_CLR_IP_RST_DPU_DVFS_DISP_N_SHIFT                     31
#define MEDIA1_CRG_RST0_READ                  0x0888
#define MEDIA1_CRG_RST0_READ_IP_RST_VDEC_CORE_N_SHIFT                        2
#define MEDIA1_CRG_RST0_READ_IP_RST_VDEC_CORE_N_MASK                         0x00000004
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSI0_N_SHIFT                         6
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSI0_N_MASK                          0x00000040
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSI1_N_SHIFT                         7
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSI1_N_MASK                          0x00000080
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_NOC_CFG_N_SHIFT                     9
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_NOC_CFG_N_MASK                      0x00000200
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_NOC_DATA_N_SHIFT                    10
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_NOC_DATA_N_MASK                     0x00000400
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSC1_N_SHIFT                         14
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSC1_N_MASK                          0x00004000
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSC0_N_SHIFT                         15
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DSC0_N_MASK                          0x00008000
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_N_SHIFT                              22
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_N_MASK                               0x00400000
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_CUB_CFG_N_SHIFT                     23
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_CUB_CFG_N_MASK                      0x00800000
#define MEDIA1_CRG_RST0_READ_IP_RST_MEDIA1_HPM_N_SHIFT                       24
#define MEDIA1_CRG_RST0_READ_IP_RST_MEDIA1_HPM_N_MASK                        0x01000000
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_CRG_N_SHIFT                          25
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_CRG_N_MASK                           0x02000000
#define MEDIA1_CRG_RST0_READ_IP_RST_VEU_N_SHIFT                              26
#define MEDIA1_CRG_RST0_READ_IP_RST_VEU_N_MASK                               0x04000000
#define MEDIA1_CRG_RST0_READ_IP_RST_VEU_CRG_N_SHIFT                          27
#define MEDIA1_CRG_RST0_READ_IP_RST_VEU_CRG_N_MASK                           0x08000000
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DVFS_N_SHIFT                         28
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DVFS_N_MASK                          0x10000000
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_CUB_DATA_N_SHIFT                    29
#define MEDIA1_CRG_RST0_READ_IP_RST_DISP_CUB_DATA_N_MASK                     0x20000000
#define MEDIA1_CRG_RST0_READ_IP_RST_MEDIA1_TCU_N_SHIFT                       30
#define MEDIA1_CRG_RST0_READ_IP_RST_MEDIA1_TCU_N_MASK                        0x40000000
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DVFS_DISP_N_SHIFT                    31
#define MEDIA1_CRG_RST0_READ_IP_RST_DPU_DVFS_DISP_N_MASK                     0x80000000
#define MEDIA1_CRG_RST1_SET                   0x0890
#define MEDIA1_CRG_RST1_SET_IP_RST_MEDIA1_CUB_PERF_N_SHIFT                   10
#define MEDIA1_CRG_RST1_SET_IP_RST_MEDIA1_PERF_N_SHIFT                       11
#define MEDIA1_CRG_RST1_SET_IP_RST_MEDIA1_BIST_N_SHIFT                       13
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_DP0_N_SHIFT                           17
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_DP1_N_SHIFT                           18
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_DP2_N_SHIFT                           19
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_DP3_N_SHIFT                           20
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P3_CRG_N_SHIFT                        21
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P2_CRG_N_SHIFT                        22
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P1H1_CRG_N_SHIFT                      23
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P1H0_CRG_N_SHIFT                      24
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P3_N_SHIFT                            26
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P2_N_SHIFT                            27
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P1H1_N_SHIFT                          28
#define MEDIA1_CRG_RST1_SET_IP_RST_DPU_P1H0_N_SHIFT                          29
#define MEDIA1_CRG_RST1_CLR                   0x0894
#define MEDIA1_CRG_RST1_CLR_IP_RST_MEDIA1_CUB_PERF_N_SHIFT                   10
#define MEDIA1_CRG_RST1_CLR_IP_RST_MEDIA1_PERF_N_SHIFT                       11
#define MEDIA1_CRG_RST1_CLR_IP_RST_MEDIA1_BIST_N_SHIFT                       13
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_DP0_N_SHIFT                           17
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_DP1_N_SHIFT                           18
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_DP2_N_SHIFT                           19
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_DP3_N_SHIFT                           20
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P3_CRG_N_SHIFT                        21
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P2_CRG_N_SHIFT                        22
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P1H1_CRG_N_SHIFT                      23
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P1H0_CRG_N_SHIFT                      24
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P3_N_SHIFT                            26
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P2_N_SHIFT                            27
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P1H1_N_SHIFT                          28
#define MEDIA1_CRG_RST1_CLR_IP_RST_DPU_P1H0_N_SHIFT                          29
#define MEDIA1_CRG_RST1_READ                  0x0898
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_CUB_PERF_N_SHIFT                  10
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_CUB_PERF_N_MASK                   0x00000400
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_PERF_N_SHIFT                      11
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_PERF_N_MASK                       0x00000800
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_BIST_N_SHIFT                      13
#define MEDIA1_CRG_RST1_READ_IP_RST_MEDIA1_BIST_N_MASK                       0x00002000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP0_N_SHIFT                          17
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP0_N_MASK                           0x00020000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP1_N_SHIFT                          18
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP1_N_MASK                           0x00040000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP2_N_SHIFT                          19
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP2_N_MASK                           0x00080000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP3_N_SHIFT                          20
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_DP3_N_MASK                           0x00100000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P3_CRG_N_SHIFT                       21
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P3_CRG_N_MASK                        0x00200000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P2_CRG_N_SHIFT                       22
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P2_CRG_N_MASK                        0x00400000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H1_CRG_N_SHIFT                     23
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H1_CRG_N_MASK                      0x00800000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H0_CRG_N_SHIFT                     24
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H0_CRG_N_MASK                      0x01000000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P3_N_SHIFT                           26
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P3_N_MASK                            0x04000000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P2_N_SHIFT                           27
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P2_N_MASK                            0x08000000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H1_N_SHIFT                         28
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H1_N_MASK                          0x10000000
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H0_N_SHIFT                         29
#define MEDIA1_CRG_RST1_READ_IP_RST_DPU_P1H0_N_MASK                          0x20000000
#define MEDIA1_CRG_M1_CLKRST_BYPASS           0x0900
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_VDEC_SUBSYS_BYPASS_SHIFT     3
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_VDEC_SUBSYS_BYPASS_MASK      0x00000008
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_VEU_SUBSYS_BYPASS_SHIFT      4
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_VEU_SUBSYS_BYPASS_MASK       0x00000010
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_DISP_SUBSYS_BYPASS_SHIFT     5
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_DISP_SUBSYS_BYPASS_MASK      0x00000020
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_DPU_DVFS_BYPASS_SHIFT        6
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_DPU_DVFS_BYPASS_MASK         0x00000040
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_CUB_BYPASS_SHIFT      7
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_CUB_BYPASS_MASK       0x00000080
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_NOC_BYPASS_SHIFT      8
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_NOC_BYPASS_MASK       0x00000100
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_TCU_BYPASS_SHIFT      9
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_TCU_BYPASS_MASK       0x00000200
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_BIST_BYPASS_SHIFT     10
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_BIST_BYPASS_MASK      0x00000400
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_TPC_BYPASS_SHIFT      11
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_TPC_BYPASS_MASK       0x00000800
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_SYS_CTRL_BYPASS_SHIFT 12
#define MEDIA1_CRG_M1_CLKRST_BYPASS_CLKRST_FLAG_MEDIA1_SYS_CTRL_BYPASS_MASK  0x00001000
#define MEDIA1_CRG_M1_DPU_BYPASS_0            0x0910
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_VEU_TOP_REGFILE_BYPASS_SHIFT       0
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_VEU_TOP_REGFILE_BYPASS_MASK        0x00000001
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_TOP_REGFILE_BYPASS_SHIFT       1
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_TOP_REGFILE_BYPASS_MASK        0x00000002
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_MCP2_AXI_BYPASS_SHIFT          2
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_MCP2_AXI_BYPASS_MASK           0x00000004
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_MCP2_BYPASS_SHIFT              3
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_MCP2_BYPASS_MASK               0x00000008
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P0_BYPASS_SHIFT           6
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P0_BYPASS_MASK            0x00000040
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H0_BYPASS_SHIFT         7
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H0_BYPASS_MASK          0x00000080
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H1_BYPASS_SHIFT         8
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H1_BYPASS_MASK          0x00000100
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P2_BYPASS_SHIFT           9
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P2_BYPASS_MASK            0x00000200
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P3_BYPASS_SHIFT           10
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P3_BYPASS_MASK            0x00000400
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P0_AXI_BYPASS_SHIFT       11
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P0_AXI_BYPASS_MASK        0x00000800
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H0_AXI_BYPASS_SHIFT     12
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H0_AXI_BYPASS_MASK      0x00001000
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H1_AXI_BYPASS_SHIFT     13
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P1H1_AXI_BYPASS_MASK      0x00002000
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P2_AXI_BYPASS_SHIFT       14
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CORE_P2_AXI_BYPASS_MASK        0x00004000
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CFG_P0_BYPASS_SHIFT            15
#define MEDIA1_CRG_M1_DPU_BYPASS_0_AUTOGT_DPU_CFG_P0_BYPASS_MASK             0x00008000
#define MEDIA1_CRG_M1_DPU_BYPASS_1            0x0914
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H0_BYPASS_SHIFT          0
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H0_BYPASS_MASK           0x00000001
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H1_BYPASS_SHIFT          1
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H1_BYPASS_MASK           0x00000002
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P2_BYPASS_SHIFT            2
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P2_BYPASS_MASK             0x00000004
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P3_BYPASS_SHIFT            3
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P3_BYPASS_MASK             0x00000008
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P0_AXI_BYPASS_SHIFT        4
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P0_AXI_BYPASS_MASK         0x00000010
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H0_AXI_BYPASS_SHIFT      5
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H0_AXI_BYPASS_MASK       0x00000020
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H1_AXI_BYPASS_SHIFT      6
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P1H1_AXI_BYPASS_MASK       0x00000040
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P2_AXI_BYPASS_SHIFT        7
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_DPU_CFG_P2_AXI_BYPASS_MASK         0x00000080
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_BACKUP_CFG_TOP_MCLK_BYPASS_SHIFT   8
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_BACKUP_CFG_TOP_MCLK_BYPASS_MASK    0x00000100
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_BACKUP_CFG_TOP_ACLK_BYPASS_SHIFT   9
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_BACKUP_CFG_TOP_ACLK_BYPASS_MASK    0x00000200
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_VEU_CFG_BYPASS_SHIFT               10
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_VEU_CFG_BYPASS_MASK                0x00000400
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_VEU_CFG_AXI_BYPASS_SHIFT           11
#define MEDIA1_CRG_M1_DPU_BYPASS_1_AUTOGT_VEU_CFG_AXI_BYPASS_MASK            0x00000800
#define MEDIA1_CRG_CLKSW2                     0x0a00
#define MEDIA1_CRG_CLKSW2_SEL_CLK_DPU_VEU_INI_SHIFT                          4
#define MEDIA1_CRG_CLKSW2_SEL_CLK_DPU_VEU_INI_MASK                           0x000000f0
#define MEDIA1_CRG_CLKSW2_SEL_CLK_VDEC_CORE_SHIFT                            8
#define MEDIA1_CRG_CLKSW2_SEL_CLK_VDEC_CORE_MASK                             0x00000f00
#define MEDIA1_CRG_CLKSW2_SEL_PCLK_MEDIA1_SYS_CFG_SHIFT                      12
#define MEDIA1_CRG_CLKSW2_SEL_PCLK_MEDIA1_SYS_CFG_MASK                       0x0000f000
#define MEDIA1_CRG_CLKST7                     0x0a10
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_MEDIA1_SHIFT                         0
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_MEDIA1_MASK                          0x00000001
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TCU_SHIFT                           1
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TCU_MASK                            0x00000002
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_NOC_NRT_SHIFT                   2
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_NOC_NRT_MASK                    0x00000004
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_TCU_SHIFT                       3
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_TCU_MASK                        0x00000008
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_VDEC_SHIFT                           4
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_VDEC_MASK                            0x00000010
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TBU_VDEC_SHIFT                      5
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TBU_VDEC_MASK                       0x00000020
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_VDEC_SHIFT                      6
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_VDEC_MASK                       0x00000040
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_VDEC_CORE_SHIFT                          7
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_VDEC_CORE_MASK                           0x00000080
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_VEU_SHIFT                            8
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_TPC_VEU_MASK                             0x00000100
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TBU_VEU_SHIFT                       9
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_SMMU_TBU_VEU_MASK                        0x00000200
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_VEU_SHIFT                       10
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_PERFSTAT_VEU_MASK                        0x00000400
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_VEU_CORE_SHIFT                           11
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_VEU_CORE_MASK                            0x00000800
#define MEDIA1_CRG_CLKST7_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_SHIFT            12
#define MEDIA1_CRG_CLKST7_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_MASK             0x03fff000
#define MEDIA1_CRG_CLKST7_DPU_NOC_DATA_IDLE_STATE_SHIFT                      26
#define MEDIA1_CRG_CLKST7_DPU_NOC_DATA_IDLE_STATE_MASK                       0x04000000
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_DRAM_BIST_MEDIA1_SHIFT                   27
#define MEDIA1_CRG_CLKST7_IDLE_FLAG_DRAM_BIST_MEDIA1_MASK                    0x08000000
#define MEDIA1_CRG_CLKST8                     0x0a14
#define MEDIA1_CRG_CLKST8_DPU_IDLE_IPI0_SHIFT                                1
#define MEDIA1_CRG_CLKST8_DPU_IDLE_IPI0_MASK                                 0x00000002
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_DRAM_BIST_DPU_SHIFT                      2
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_DRAM_BIST_DPU_MASK                       0x00000004
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P2_TBU1_DPU_SHIFT                   3
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P2_TBU1_DPU_MASK                    0x00000008
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P2_TBU0_DPU_SHIFT                   4
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P2_TBU0_DPU_MASK                    0x00000010
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H1_TBU1_DPU_SHIFT                 5
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H1_TBU1_DPU_MASK                  0x00000020
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H1_TBU0_DPU_SHIFT                 6
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H1_TBU0_DPU_MASK                  0x00000040
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H0_TBU1_DPU_SHIFT                 7
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H0_TBU1_DPU_MASK                  0x00000080
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H0_TBU0_DPU_SHIFT                 8
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P1H0_TBU0_DPU_MASK                  0x00000100
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P0_TBU0_DPU_SHIFT                   9
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_P0_TBU0_DPU_MASK                    0x00000200
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_TCU_DPU_SHIFT                       10
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_SMMU_TCU_DPU_MASK                        0x00000400
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_TCU_BIST_TOP_TPC_DPU_SHIFT               11
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_TCU_BIST_TOP_TPC_DPU_MASK                0x00000800
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_DSC_RD_TOP_TPC_DPU_SHIFT                 12
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_DSC_RD_TOP_TPC_DPU_MASK                  0x00001000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_WDMA_TOP_TPC1_DPU_SHIFT                  13
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_WDMA_TOP_TPC1_DPU_MASK                   0x00002000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_WDMA_TOP_TPC0_DPU_SHIFT                  14
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_WDMA_TOP_TPC0_DPU_MASK                   0x00004000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC1_P2_DPU_SHIFT               15
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC1_P2_DPU_MASK                0x00008000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC0_P2_DPU_SHIFT               16
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC0_P2_DPU_MASK                0x00010000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC1_P1H0_DPU_SHIFT             17
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC1_P1H0_DPU_MASK              0x00020000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC0_P1H0_DPU_SHIFT             18
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_RDMA_TOP_TPC0_P1H0_DPU_MASK              0x00040000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_50_DPU_SHIFT                    19
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_50_DPU_MASK                     0x00080000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_49_DPU_SHIFT                    20
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_49_DPU_MASK                     0x00100000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_48_DPU_SHIFT                    21
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_48_DPU_MASK                     0x00200000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_47_DPU_SHIFT                    22
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_47_DPU_MASK                     0x00400000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_46_DPU_SHIFT                    23
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_46_DPU_MASK                     0x00800000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_45_DPU_SHIFT                    24
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_45_DPU_MASK                     0x01000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_44_DPU_SHIFT                    25
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_44_DPU_MASK                     0x02000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_43_DPU_SHIFT                    26
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_43_DPU_MASK                     0x04000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_42_DPU_SHIFT                    27
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_42_DPU_MASK                     0x08000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_41_DPU_SHIFT                    28
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_41_DPU_MASK                     0x10000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_40_DPU_SHIFT                    29
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_40_DPU_MASK                     0x20000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_39_DPU_SHIFT                    30
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_39_DPU_MASK                     0x40000000
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_38_DPU_SHIFT                    31
#define MEDIA1_CRG_CLKST8_IDLE_FLAG_PERFSTAT_38_DPU_MASK                     0x80000000
#define MEDIA1_CRG_CLKST9                     0x0a18
#define MEDIA1_CRG_CLKST9_DISP_CUB_AA_IDLE_SHIFT                             0
#define MEDIA1_CRG_CLKST9_DISP_CUB_AA_IDLE_MASK                              0x00000001
#define MEDIA1_CRG_CLKST9_DISP_CUB_NO_PENDING_SHIFT                          1
#define MEDIA1_CRG_CLKST9_DISP_CUB_NO_PENDING_MASK                           0x00000002
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI5_SHIFT                                2
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI5_MASK                                 0x00000004
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI4_SHIFT                                3
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI4_MASK                                 0x00000008
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI3_SHIFT                                4
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI3_MASK                                 0x00000010
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI2_SHIFT                                5
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI2_MASK                                 0x00000020
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI1_SHIFT                                6
#define MEDIA1_CRG_CLKST9_DPU_IDLE_IPI1_MASK                                 0x00000040
#define MEDIA1_CRG_CLKST9_M1CUB_SRT_IDLE_SHIFT                               7
#define MEDIA1_CRG_CLKST9_M1CUB_SRT_IDLE_MASK                                0x00000080
#define MEDIA1_CRG_CLKST9_M1CUB_AA_CUB_IDLE_SHIFT                            8
#define MEDIA1_CRG_CLKST9_M1CUB_AA_CUB_IDLE_MASK                             0x00000100
#define MEDIA1_CRG_CLKST9_M1CUB_AA_MS_IDLE_SHIFT                             9
#define MEDIA1_CRG_CLKST9_M1CUB_AA_MS_IDLE_MASK                              0x00000200
#define MEDIA1_CRG_CLKST9_M1_CUB_NO_PENDING_SHIFT                            10
#define MEDIA1_CRG_CLKST9_M1_CUB_NO_PENDING_MASK                             0x00000400
#define MEDIA1_CRG_CLKST9_IDLE_FLAG_CFG_BUS_PERI2MEDIA1_SHIFT                11
#define MEDIA1_CRG_CLKST9_IDLE_FLAG_CFG_BUS_PERI2MEDIA1_MASK                 0x00000800
#define MEDIA1_CRG_CLKST9_IDLE_FLAG_DEBUG_SYS_PERI_SHIFT                     12
#define MEDIA1_CRG_CLKST9_IDLE_FLAG_DEBUG_SYS_PERI_MASK                      0x00001000
#define MEDIA1_CRG_CLKST10                    0x0a20
#define MEDIA1_CRG_CLKST10_DPU_NOC_PORT_NO_PENDING_TRANS_SHIFT               0
#define MEDIA1_CRG_CLKST10_DPU_NOC_PORT_NO_PENDING_TRANS_MASK                0x007fffff
#define MEDIA1_CRG_AUTOFSCTRL0                0x0a80
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_MEDIA1_BYPASS_SHIFT             0
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_MEDIA1_BYPASS_MASK              0x00000001
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TCU_BYPASS_SHIFT               1
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TCU_BYPASS_MASK                0x00000002
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_NOC_NRT_BYPASS_SHIFT       2
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_NOC_NRT_BYPASS_MASK        0x00000004
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_TCU_BYPASS_SHIFT           3
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_TCU_BYPASS_MASK            0x00000008
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_VDEC_BYPASS_SHIFT               4
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_VDEC_BYPASS_MASK                0x00000010
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_VDEC_BYPASS_SHIFT          5
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_VDEC_BYPASS_MASK           0x00000020
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_VDEC_BYPASS_SHIFT          6
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_VDEC_BYPASS_MASK           0x00000040
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_VDEC_CORE_BYPASS_SHIFT              7
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_VDEC_CORE_BYPASS_MASK               0x00000080
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_VEU_BYPASS_SHIFT                8
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_TPC_VEU_BYPASS_MASK                 0x00000100
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_VEU_BYPASS_SHIFT           9
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_SMMU_TBU_VEU_BYPASS_MASK            0x00000200
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_VEU_BYPASS_SHIFT           10
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_VEU_BYPASS_MASK            0x00000400
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_VEU_CORE_BYPASS_SHIFT               11
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_VEU_CORE_BYPASS_MASK                0x00000800
#define MEDIA1_CRG_AUTOFSCTRL0_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_BYPASS_SHIFT 12
#define MEDIA1_CRG_AUTOFSCTRL0_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_BYPASS_MASK  0x03fff000
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_DRAM_BIST_MEDIA1_BYPASS_SHIFT       26
#define MEDIA1_CRG_AUTOFSCTRL0_IDLE_FLAG_DRAM_BIST_MEDIA1_BYPASS_MASK        0x04000000
#define MEDIA1_CRG_AUTOFSCTRL1                0x0a90
#define MEDIA1_CRG_AUTOFSCTRL1_DPU_IDLE_IPI0_BYPASS_SHIFT                    1
#define MEDIA1_CRG_AUTOFSCTRL1_DPU_IDLE_IPI0_BYPASS_MASK                     0x00000002
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_DRAM_BIST_DPU_BYPASS_SHIFT          2
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_DRAM_BIST_DPU_BYPASS_MASK           0x00000004
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P2_TBU1_DPU_BYPASS_SHIFT       3
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P2_TBU1_DPU_BYPASS_MASK        0x00000008
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P2_TBU0_DPU_BYPASS_SHIFT       4
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P2_TBU0_DPU_BYPASS_MASK        0x00000010
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H1_TBU1_DPU_BYPASS_SHIFT     5
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H1_TBU1_DPU_BYPASS_MASK      0x00000020
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H1_TBU0_DPU_BYPASS_SHIFT     6
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H1_TBU0_DPU_BYPASS_MASK      0x00000040
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H0_TBU1_DPU_BYPASS_SHIFT     7
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H0_TBU1_DPU_BYPASS_MASK      0x00000080
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H0_TBU0_DPU_BYPASS_SHIFT     8
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P1H0_TBU0_DPU_BYPASS_MASK      0x00000100
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P0_TBU0_DPU_BYPASS_SHIFT       9
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_P0_TBU0_DPU_BYPASS_MASK        0x00000200
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_TCU_DPU_BYPASS_SHIFT           10
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_SMMU_TCU_DPU_BYPASS_MASK            0x00000400
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_TCU_BIST_TOP_TPC_DPU_BYPASS_SHIFT   11
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_TCU_BIST_TOP_TPC_DPU_BYPASS_MASK    0x00000800
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_DSC_RD_TOP_TPC_DPU_BYPASS_SHIFT     12
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_DSC_RD_TOP_TPC_DPU_BYPASS_MASK      0x00001000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_WDMA_TOP_TPC1_DPU_BYPASS_SHIFT      13
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_WDMA_TOP_TPC1_DPU_BYPASS_MASK       0x00002000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_WDMA_TOP_TPC0_DPU_BYPASS_SHIFT      14
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_WDMA_TOP_TPC0_DPU_BYPASS_MASK       0x00004000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC1_P2_DPU_BYPASS_SHIFT   15
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC1_P2_DPU_BYPASS_MASK    0x00008000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC0_P2_DPU_BYPASS_SHIFT   16
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC0_P2_DPU_BYPASS_MASK    0x00010000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC1_P1H0_DPU_BYPASS_SHIFT 17
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC1_P1H0_DPU_BYPASS_MASK  0x00020000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC0_P1H0_DPU_BYPASS_SHIFT 18
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_RDMA_TOP_TPC0_P1H0_DPU_BYPASS_MASK  0x00040000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_50_DPU_BYPASS_SHIFT        19
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_50_DPU_BYPASS_MASK         0x00080000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_49_DPU_BYPASS_SHIFT        20
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_49_DPU_BYPASS_MASK         0x00100000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_48_DPU_BYPASS_SHIFT        21
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_48_DPU_BYPASS_MASK         0x00200000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_47_DPU_BYPASS_SHIFT        22
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_47_DPU_BYPASS_MASK         0x00400000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_46_DPU_BYPASS_SHIFT        23
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_46_DPU_BYPASS_MASK         0x00800000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_45_DPU_BYPASS_SHIFT        24
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_45_DPU_BYPASS_MASK         0x01000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_44_DPU_BYPASS_SHIFT        25
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_44_DPU_BYPASS_MASK         0x02000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_43_DPU_BYPASS_SHIFT        26
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_43_DPU_BYPASS_MASK         0x04000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_42_DPU_BYPASS_SHIFT        27
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_42_DPU_BYPASS_MASK         0x08000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_41_DPU_BYPASS_SHIFT        28
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_41_DPU_BYPASS_MASK         0x10000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_40_DPU_BYPASS_SHIFT        29
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_40_DPU_BYPASS_MASK         0x20000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_39_DPU_BYPASS_SHIFT        30
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_39_DPU_BYPASS_MASK         0x40000000
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_38_DPU_BYPASS_SHIFT        31
#define MEDIA1_CRG_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_38_DPU_BYPASS_MASK         0x80000000
#define MEDIA1_CRG_AUTOFSCTRL2                0x0aa0
#define MEDIA1_CRG_AUTOFSCTRL2_DISP_CUB_AA_IDLE_BYPASS_SHIFT                 0
#define MEDIA1_CRG_AUTOFSCTRL2_DISP_CUB_AA_IDLE_BYPASS_MASK                  0x00000001
#define MEDIA1_CRG_AUTOFSCTRL2_DISP_CUB_NO_PENDING_BYPASS_SHIFT              1
#define MEDIA1_CRG_AUTOFSCTRL2_DISP_CUB_NO_PENDING_BYPASS_MASK               0x00000002
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI5_BYPASS_SHIFT                    2
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI5_BYPASS_MASK                     0x00000004
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI4_BYPASS_SHIFT                    3
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI4_BYPASS_MASK                     0x00000008
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI3_BYPASS_SHIFT                    4
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI3_BYPASS_MASK                     0x00000010
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI2_BYPASS_SHIFT                    5
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI2_BYPASS_MASK                     0x00000020
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI1_BYPASS_SHIFT                    6
#define MEDIA1_CRG_AUTOFSCTRL2_DPU_IDLE_IPI1_BYPASS_MASK                     0x00000040
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_SRT_IDLE_BYPASS_SHIFT                   7
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_SRT_IDLE_BYPASS_MASK                    0x00000080
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_AA_CUB_IDLE_BYPASS_SHIFT                8
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_AA_CUB_IDLE_BYPASS_MASK                 0x00000100
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_AA_MS_IDLE_BYPASS_SHIFT                 9
#define MEDIA1_CRG_AUTOFSCTRL2_M1CUB_AA_MS_IDLE_BYPASS_MASK                  0x00000200
#define MEDIA1_CRG_AUTOFSCTRL2_M1_CUB_NO_PENDING_BYPASS_SHIFT                10
#define MEDIA1_CRG_AUTOFSCTRL2_M1_CUB_NO_PENDING_BYPASS_MASK                 0x00000400
#define MEDIA1_CRG_AUTOFSCTRL2_IDLE_FLAG_CFG_BUS_PERI2MEDIA1_BYPASS_SHIFT    11
#define MEDIA1_CRG_AUTOFSCTRL2_IDLE_FLAG_CFG_BUS_PERI2MEDIA1_BYPASS_MASK     0x00000800
#define MEDIA1_CRG_AUTOFSCTRL2_IDLE_FLAG_DEBUG_SYS_PERI_BYPASS_SHIFT         12
#define MEDIA1_CRG_AUTOFSCTRL2_IDLE_FLAG_DEBUG_SYS_PERI_BYPASS_MASK          0x00001000
#define MEDIA1_CRG_AUTOFSCTRL5                0x0ab0
#define MEDIA1_CRG_AUTOFSCTRL5_DPU_NOC_PORT_NO_PENDING_TRANS_BYPASS_SHIFT    0
#define MEDIA1_CRG_AUTOFSCTRL5_DPU_NOC_PORT_NO_PENDING_TRANS_BYPASS_MASK     0x007fffff
#define MEDIA1_CRG_AUTOFSCTRL3                0x0b10
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_IN_M1_NOC_CFG_SHIFT                  0
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_IN_M1_NOC_CFG_MASK                   0x000003ff
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_OUT_M1_NOC_CFG_SHIFT                 10
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_OUT_M1_NOC_CFG_MASK                  0x000ffc00
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_BYPASS_M1_NOC_CFG_SHIFT              20
#define MEDIA1_CRG_AUTOFSCTRL3_DEBOUNCE_BYPASS_M1_NOC_CFG_MASK               0x00100000
#define MEDIA1_CRG_AUTOFSCTRL3_DIV_AUTO_CLK_M1_NOC_CFG_SHIFT                 21
#define MEDIA1_CRG_AUTOFSCTRL3_DIV_AUTO_CLK_M1_NOC_CFG_MASK                  0x07e00000
#define MEDIA1_CRG_AUTOFSCTRL3_AUTOFS_EN_M1_NOC_CFG_SHIFT                    31
#define MEDIA1_CRG_AUTOFSCTRL3_AUTOFS_EN_M1_NOC_CFG_MASK                     0x80000000
#define MEDIA1_CRG_AUTOFSCTRL4                0x0b20
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_IN_M1_NOC_DATA_SHIFT                 0
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_IN_M1_NOC_DATA_MASK                  0x000003ff
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_M1_NOC_DATA_SHIFT                10
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_M1_NOC_DATA_MASK                 0x000ffc00
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_M1_NOC_DATA_SHIFT             20
#define MEDIA1_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_M1_NOC_DATA_MASK              0x00100000
#define MEDIA1_CRG_AUTOFSCTRL4_DIV_AUTO_CLK_M1_NOC_DATA_SHIFT                21
#define MEDIA1_CRG_AUTOFSCTRL4_DIV_AUTO_CLK_M1_NOC_DATA_MASK                 0x07e00000
#define MEDIA1_CRG_AUTOFSCTRL4_AUTOFS_EN_M1_NOC_DATA_SHIFT                   31
#define MEDIA1_CRG_AUTOFSCTRL4_AUTOFS_EN_M1_NOC_DATA_MASK                    0x80000000
#define MEDIA1_CRG_AUTOGTCTRL5                0x0b30
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_IN_DPU_CORE_SHIFT                    0
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_IN_DPU_CORE_MASK                     0x000003ff
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_OUT_DPU_CORE_SHIFT                   10
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_OUT_DPU_CORE_MASK                    0x000ffc00
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_BYPASS_DPU_CORE_SHIFT                20
#define MEDIA1_CRG_AUTOGTCTRL5_DEBOUNCE_BYPASS_DPU_CORE_MASK                 0x00100000
#define MEDIA1_CRG_AUTOGTCTRL6                0x0b40
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_IN_DPU_AXI_SHIFT                     0
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_IN_DPU_AXI_MASK                      0x000003ff
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_OUT_DPU_AXI_SHIFT                    10
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_OUT_DPU_AXI_MASK                     0x000ffc00
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_BYPASS_DPU_AXI_SHIFT                 20
#define MEDIA1_CRG_AUTOGTCTRL6_DEBOUNCE_BYPASS_DPU_AXI_MASK                  0x00100000
#define MEDIA1_CRG_AUTOGTCTRL7                0x0b50
#define MEDIA1_CRG_AUTOGTCTRL7_ACTEXT_DPU_P0_CFG_SHIFT                       0
#define MEDIA1_CRG_AUTOGTCTRL7_ACTEXT_DPU_P0_CFG_MASK                        0x0000ffff
#define MEDIA1_CRG_AUTOGTCTRL7_ACTEXT_VEU_CFG_SHIFT                          16
#define MEDIA1_CRG_AUTOGTCTRL7_ACTEXT_VEU_CFG_MASK                           0xffff0000
#define MEDIA1_CRG_AUTOGTCTRL8                0x0b60
#define MEDIA1_CRG_AUTOGTCTRL8_ACTEXT_BACKUP_TOP_ACLK_CG_CFG_SHIFT           0
#define MEDIA1_CRG_AUTOGTCTRL8_ACTEXT_BACKUP_TOP_ACLK_CG_CFG_MASK            0x0000ffff
#define MEDIA1_CRG_AUTOGTCTRL8_ACTEXT_BACKUP_TOP_MCLK_CG_CFG_SHIFT           16
#define MEDIA1_CRG_AUTOGTCTRL8_ACTEXT_BACKUP_TOP_MCLK_CG_CFG_MASK            0xffff0000
#define MEDIA1_CRG_AUTOFSCTRL9                0x0b70
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_IN_DPU_NOC_DATA_SHIFT                0
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_IN_DPU_NOC_DATA_MASK                 0x000003ff
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_OUT_DPU_NOC_DATA_SHIFT               10
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_OUT_DPU_NOC_DATA_MASK                0x000ffc00
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_BYPASS_DPU_NOC_DATA_SHIFT            20
#define MEDIA1_CRG_AUTOFSCTRL9_DEBOUNCE_BYPASS_DPU_NOC_DATA_MASK             0x00100000
#define MEDIA1_CRG_AUTOFSCTRL9_AUTOFS_EN_DPU_NOC_DATA_SHIFT                  21
#define MEDIA1_CRG_AUTOFSCTRL9_AUTOFS_EN_DPU_NOC_DATA_MASK                   0x00200000
#define MEDIA1_CRG_AUTOFSCTRL10               0x0b80
#define MEDIA1_CRG_AUTOFSCTRL10_DIV_AUTO_CLK_DPU_NOC_DATA_GPLL_SHIFT         0
#define MEDIA1_CRG_AUTOFSCTRL10_DIV_AUTO_CLK_DPU_NOC_DATA_GPLL_MASK          0x0000003f
#define MEDIA1_CRG_AUTOFSCTRL10_DIV_AUTO_CLK_DPU_NOC_DATA_PPLL0_SHIFT        6
#define MEDIA1_CRG_AUTOFSCTRL10_DIV_AUTO_CLK_DPU_NOC_DATA_PPLL0_MASK         0x00000fc0
#define MEDIA1_CRG_IDLE_STATE                 0x0c00
#define MEDIA1_CRG_AUTOFS_BYPASS0             0x0d00
#define MEDIA1_CRG_AUTOFS_BYPASS0_AUTOFS_BYPASS_M1_NOC_DATA_SHIFT            0
#define MEDIA1_CRG_AUTOFS_BYPASS0_AUTOFS_BYPASS_M1_NOC_DATA_MASK             0x0000ffff
#define MEDIA1_CRG_AUTOFS_BYPASS1             0x0d20
#define MEDIA1_CRG_AUTOFS_BYPASS1_AUTOFS_BYPASS_M1_BUS_CFG_SHIFT             0
#define MEDIA1_CRG_AUTOFS_BYPASS1_AUTOFS_BYPASS_M1_BUS_CFG_MASK              0x0000ffff
#define MEDIA1_CRG_AUTOFS_BYPASS2             0x0d24
#define MEDIA1_CRG_AUTOFS_BYPASS2_AUTOFS_BYPASS_DPU_NOC_DATA_SHIFT           0
#define MEDIA1_CRG_AUTOFS_BYPASS2_AUTOFS_BYPASS_DPU_NOC_DATA_MASK            0x0000ffff
#define MEDIA1_CRG_AUTOGT_BYPASS2             0x0d30
#define MEDIA1_CRG_AUTOGT_BYPASS3             0x0d40
#define MEDIA1_CRG_AUTOGT_BYPASS3_AXI_DPU_IDLE_BYPASS_SHIFT                  0
#define MEDIA1_CRG_AUTOGT_BYPASS3_AXI_DPU_IDLE_BYPASS_MASK                   0x0000003f
#define MEDIA1_CRG_AUTOGT_BYPASS3_CORE_DPU_IDLE_BYPASS_SHIFT                 6
#define MEDIA1_CRG_AUTOGT_BYPASS3_CORE_DPU_IDLE_BYPASS_MASK                  0x00000fc0
#define MEDIA1_CRG_AUTOGT_BYPASS4             0x0d50
#define MEDIA1_CRG_AUTOGT_BYPASS4_CORE_DISP_BUS_NOPENDING_BYPASS_SHIFT       0
#define MEDIA1_CRG_AUTOGT_BYPASS4_CORE_DISP_BUS_NOPENDING_BYPASS_MASK        0x0007ffff
#define MEDIA1_CRG_AUTOGT_BYPASS5             0x0d60
#define MEDIA1_CRG_AUTOGT_BYPASS5_AXI_DISP_BUS_NOPENDING_BYPASS_SHIFT        0
#define MEDIA1_CRG_AUTOGT_BYPASS5_AXI_DISP_BUS_NOPENDING_BYPASS_MASK         0x0007ffff
#define MEDIA1_CRG_AUTOGT_STATE               0x0e00
#define MEDIA1_CRG_M1_HPM0_CFG_0              0x1000
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_EN_SHIFT                            0
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_EN_MASK                             0x00000001
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_SEL_SHIFT                           1
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_SEL_MASK                            0x0000001e
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_CLK_DIV_SHIFT                       5
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_RO_CLK_DIV_MASK                        0x000000e0
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_AGING_EN_SHIFT                         8
#define MEDIA1_CRG_M1_HPM0_CFG_0_HPM0_AGING_EN_MASK                          0x00000100
#define MEDIA1_CRG_M1_HPM0_DOUT               0x1004
#define MEDIA1_CRG_M1_HPM0_DOUT_HPM0_DOUT_SHIFT                              0
#define MEDIA1_CRG_M1_HPM0_DOUT_HPM0_DOUT_MASK                               0x0000ffff
#define MEDIA1_CRG_M1_HPM0_DOUT_HPM0_DATA_VLD_SHIFT                          16
#define MEDIA1_CRG_M1_HPM0_DOUT_HPM0_DATA_VLD_MASK                           0x00010000
#define MEDIA1_CRG_M1_HPM1_CFG_0              0x1020
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_EN_SHIFT                            0
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_EN_MASK                             0x00000001
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_SEL_SHIFT                           1
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_SEL_MASK                            0x0000001e
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_CLK_DIV_SHIFT                       5
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_RO_CLK_DIV_MASK                        0x000000e0
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_AGING_EN_SHIFT                         8
#define MEDIA1_CRG_M1_HPM1_CFG_0_HPM1_AGING_EN_MASK                          0x00000100
#define MEDIA1_CRG_M1_HPM1_DOUT               0x1024
#define MEDIA1_CRG_M1_HPM1_DOUT_HPM1_DOUT_SHIFT                              0
#define MEDIA1_CRG_M1_HPM1_DOUT_HPM1_DOUT_MASK                               0x0000ffff
#define MEDIA1_CRG_M1_HPM1_DOUT_HPM1_DATA_VLD_SHIFT                          16
#define MEDIA1_CRG_M1_HPM1_DOUT_HPM1_DATA_VLD_MASK                           0x00010000

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  6;
        unsigned int sel_clk_media1_noc_data :  4;
        unsigned int sel_clk_dpu_dsc1        :  1;
        unsigned int sel_clk_dpu_dsc0        :  1;
        unsigned int sel_clk_dpu2dsi_ipi1    :  1;
        unsigned int reserved_1              :  3;
        unsigned int _bm_                    : 16;
    } reg;
} media1_crg_clksw0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                 :  4;
        unsigned int sw_ack_clk_dpu_veu_ini     :  4;
        unsigned int sw_ack_clk_vdec_core       :  4;
        unsigned int sw_ack_clk_media1_noc_data :  4;
        unsigned int sw_ack_clk_dpu_dsc1        :  2;
        unsigned int sw_ack_clk_dpu_dsc0        :  2;
        unsigned int sw_ack_pclk_media1_sys_cfg :  4;
        unsigned int reserved_1                 :  8;
    } reg;
} media1_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  1;
        unsigned int div_pclk_media1_sys_cfg :  6;
        unsigned int sc_gt_clk_dpu_veu_ini   :  1;
        unsigned int div_sw_clk_dpu_veu_ini  :  6;
        unsigned int reserved_1              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} media1_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_vdec_core       :  1;
        unsigned int div_clk_vdec_core         :  6;
        unsigned int sc_gt_clk_media1_noc_data :  1;
        unsigned int div_clk_media1_noc_data   :  6;
        unsigned int reserved_0                :  2;
        unsigned int _bm_                      : 16;
    } reg;
} media1_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} media1_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_media1_hpm :  1;
        unsigned int div_clk_media1_hpm   :  6;
        unsigned int reserved_0           :  9;
        unsigned int _bm_                 : 16;
    } reg;
} media1_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} media1_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                   :  2;
        unsigned int div_done_clk_media1_hpm      :  1;
        unsigned int reserved_1                   :  2;
        unsigned int div_done_clk_vdec_core       :  1;
        unsigned int div_done_clk_media1_noc_data :  1;
        unsigned int div_done_pclk_media1_sys_cfg :  1;
        unsigned int div_done_clk_dpu_veu_ini     :  1;
        unsigned int reserved_2                   : 23;
    } reg;
} media1_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_media1_cub_perf  :  1;
        unsigned int gt_pclk_media1_cub_perf  :  1;
        unsigned int gt_clk_m1cub_data        :  1;
        unsigned int gt_clk_media1_noc_data   :  1;
        unsigned int gt_aclk_media1_tcu       :  1;
        unsigned int reserved_0               :  1;
        unsigned int gt_clk_disp_cub_cfg      :  1;
        unsigned int gt_clk_noc_cfg           :  1;
        unsigned int gt_pclk_dpu_noc_xub_cfg  :  1;
        unsigned int gt_pclk_dsi_cfg          :  1;
        unsigned int gt_aclk_media1_bist_sw   :  1;
        unsigned int gt_clk_media1_hpm        :  1;
        unsigned int gt_pclk_dpu_p2_perfmon   :  1;
        unsigned int gt_pclk_dpu_p1h1_perfmon :  1;
        unsigned int gt_pclk_dpu_p1h0_perfmon :  1;
        unsigned int gt_pclk_dpu_p0_perfmon   :  1;
        unsigned int gt_aclk_media1_perf      :  1;
        unsigned int gt_pclk_media1_bist      :  1;
        unsigned int gt_pclk_media1_perf      :  1;
        unsigned int reserved_1               :  1;
        unsigned int gt_clk_dpu_dsi_ipi0      :  1;
        unsigned int gt_clk_dpu_dsi_ipi1      :  1;
        unsigned int gt_clk_dpu_dp_ipi0       :  1;
        unsigned int gt_clk_dpu_dp_ipi1       :  1;
        unsigned int gt_clk_dpu_dp_ipi2       :  1;
        unsigned int gt_clk_dpu_dp_ipi3       :  1;
        unsigned int reserved_2               :  6;
    } reg;
} media1_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_media1_cub_perf  :  1;
        unsigned int gt_pclk_media1_cub_perf  :  1;
        unsigned int gt_clk_m1cub_data        :  1;
        unsigned int gt_clk_media1_noc_data   :  1;
        unsigned int gt_aclk_media1_tcu       :  1;
        unsigned int reserved_0               :  1;
        unsigned int gt_clk_disp_cub_cfg      :  1;
        unsigned int gt_clk_noc_cfg           :  1;
        unsigned int gt_pclk_dpu_noc_xub_cfg  :  1;
        unsigned int gt_pclk_dsi_cfg          :  1;
        unsigned int gt_aclk_media1_bist_sw   :  1;
        unsigned int gt_clk_media1_hpm        :  1;
        unsigned int gt_pclk_dpu_p2_perfmon   :  1;
        unsigned int gt_pclk_dpu_p1h1_perfmon :  1;
        unsigned int gt_pclk_dpu_p1h0_perfmon :  1;
        unsigned int gt_pclk_dpu_p0_perfmon   :  1;
        unsigned int gt_aclk_media1_perf      :  1;
        unsigned int gt_pclk_media1_bist      :  1;
        unsigned int gt_pclk_media1_perf      :  1;
        unsigned int reserved_1               :  1;
        unsigned int gt_clk_dpu_dsi_ipi0      :  1;
        unsigned int gt_clk_dpu_dsi_ipi1      :  1;
        unsigned int gt_clk_dpu_dp_ipi0       :  1;
        unsigned int gt_clk_dpu_dp_ipi1       :  1;
        unsigned int gt_clk_dpu_dp_ipi2       :  1;
        unsigned int gt_clk_dpu_dp_ipi3       :  1;
        unsigned int reserved_2               :  6;
    } reg;
} media1_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_media1_cub_perf  :  1;
        unsigned int gt_pclk_media1_cub_perf  :  1;
        unsigned int gt_clk_m1cub_data        :  1;
        unsigned int gt_clk_media1_noc_data   :  1;
        unsigned int gt_aclk_media1_tcu       :  1;
        unsigned int reserved_0               :  1;
        unsigned int gt_clk_disp_cub_cfg      :  1;
        unsigned int gt_clk_noc_cfg           :  1;
        unsigned int gt_pclk_dpu_noc_xub_cfg  :  1;
        unsigned int gt_pclk_dsi_cfg          :  1;
        unsigned int gt_aclk_media1_bist_sw   :  1;
        unsigned int gt_clk_media1_hpm        :  1;
        unsigned int gt_pclk_dpu_p2_perfmon   :  1;
        unsigned int gt_pclk_dpu_p1h1_perfmon :  1;
        unsigned int gt_pclk_dpu_p1h0_perfmon :  1;
        unsigned int gt_pclk_dpu_p0_perfmon   :  1;
        unsigned int gt_aclk_media1_perf      :  1;
        unsigned int gt_pclk_media1_bist      :  1;
        unsigned int gt_pclk_media1_perf      :  1;
        unsigned int reserved_1               :  1;
        unsigned int gt_clk_dpu_dsi_ipi0      :  1;
        unsigned int gt_clk_dpu_dsi_ipi1      :  1;
        unsigned int gt_clk_dpu_dp_ipi0       :  1;
        unsigned int gt_clk_dpu_dp_ipi1       :  1;
        unsigned int gt_clk_dpu_dp_ipi2       :  1;
        unsigned int gt_clk_dpu_dp_ipi3       :  1;
        unsigned int reserved_2               :  6;
    } reg;
} media1_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_aclk_media1_cub_perf  :  1;
        unsigned int st_pclk_media1_cub_perf  :  1;
        unsigned int st_clk_m1cub_data        :  1;
        unsigned int st_clk_media1_noc_data   :  1;
        unsigned int st_aclk_media1_tcu       :  1;
        unsigned int reserved_0               :  1;
        unsigned int st_clk_disp_cub_cfg      :  1;
        unsigned int st_clk_noc_cfg           :  1;
        unsigned int st_pclk_dpu_noc_xub_cfg  :  1;
        unsigned int st_pclk_dsi_cfg          :  1;
        unsigned int st_aclk_media1_bist_sw   :  1;
        unsigned int st_clk_media1_hpm        :  1;
        unsigned int st_pclk_dpu_p2_perfmon   :  1;
        unsigned int st_pclk_dpu_p1h1_perfmon :  1;
        unsigned int st_pclk_dpu_p1h0_perfmon :  1;
        unsigned int st_pclk_dpu_p0_perfmon   :  1;
        unsigned int st_aclk_media1_perf      :  1;
        unsigned int st_pclk_media1_bist      :  1;
        unsigned int st_pclk_media1_perf      :  1;
        unsigned int reserved_1               :  1;
        unsigned int st_clk_dpu_dsi_ipi0      :  1;
        unsigned int st_clk_dpu_dsi_ipi1      :  1;
        unsigned int st_clk_dpu_dp_ipi0       :  1;
        unsigned int st_clk_dpu_dp_ipi1       :  1;
        unsigned int st_clk_dpu_dp_ipi2       :  1;
        unsigned int st_clk_dpu_dp_ipi3       :  1;
        unsigned int reserved_2               :  6;
    } reg;
} media1_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dpu_p0        :  1;
        unsigned int gt_clk_dpu_p1h0      :  1;
        unsigned int gt_clk_dpu_p1h1      :  1;
        unsigned int gt_clk_dpu_p2        :  1;
        unsigned int gt_clk_dpu_p3        :  1;
        unsigned int gt_clk_dpu_dsc0      :  1;
        unsigned int gt_clk_dpu_dsc1      :  1;
        unsigned int gt_clk_dpu_veu       :  1;
        unsigned int gt_clk_dpu_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_p2_axi    :  1;
        unsigned int gt_clk_dpu_p0_axi    :  1;
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_dpu_noc_data  :  1;
        unsigned int gt_clk_dpu_veu_axi   :  1;
        unsigned int reserved_1           :  4;
        unsigned int gt_pclk_dpu_cfg      :  1;
        unsigned int gt_pclk_veu_cfg      :  1;
        unsigned int reserved_2           :  8;
        unsigned int gt_pclk_veu_perf     :  1;
        unsigned int gt_clk_disp_cub_data :  1;
        unsigned int reserved_3           :  1;
    } reg;
} media1_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dpu_p0        :  1;
        unsigned int gt_clk_dpu_p1h0      :  1;
        unsigned int gt_clk_dpu_p1h1      :  1;
        unsigned int gt_clk_dpu_p2        :  1;
        unsigned int gt_clk_dpu_p3        :  1;
        unsigned int gt_clk_dpu_dsc0      :  1;
        unsigned int gt_clk_dpu_dsc1      :  1;
        unsigned int gt_clk_dpu_veu       :  1;
        unsigned int gt_clk_dpu_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_p2_axi    :  1;
        unsigned int gt_clk_dpu_p0_axi    :  1;
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_dpu_noc_data  :  1;
        unsigned int gt_clk_dpu_veu_axi   :  1;
        unsigned int reserved_1           :  4;
        unsigned int gt_pclk_dpu_cfg      :  1;
        unsigned int gt_pclk_veu_cfg      :  1;
        unsigned int reserved_2           :  8;
        unsigned int gt_pclk_veu_perf     :  1;
        unsigned int gt_clk_disp_cub_data :  1;
        unsigned int reserved_3           :  1;
    } reg;
} media1_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dpu_p0        :  1;
        unsigned int gt_clk_dpu_p1h0      :  1;
        unsigned int gt_clk_dpu_p1h1      :  1;
        unsigned int gt_clk_dpu_p2        :  1;
        unsigned int gt_clk_dpu_p3        :  1;
        unsigned int gt_clk_dpu_dsc0      :  1;
        unsigned int gt_clk_dpu_dsc1      :  1;
        unsigned int gt_clk_dpu_veu       :  1;
        unsigned int gt_clk_dpu_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_p2_axi    :  1;
        unsigned int gt_clk_dpu_p0_axi    :  1;
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_dpu_noc_data  :  1;
        unsigned int gt_clk_dpu_veu_axi   :  1;
        unsigned int reserved_1           :  4;
        unsigned int gt_pclk_dpu_cfg      :  1;
        unsigned int gt_pclk_veu_cfg      :  1;
        unsigned int reserved_2           :  8;
        unsigned int gt_pclk_veu_perf     :  1;
        unsigned int gt_clk_disp_cub_data :  1;
        unsigned int reserved_3           :  1;
    } reg;
} media1_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dpu_p0        :  1;
        unsigned int st_clk_dpu_p1h0      :  1;
        unsigned int st_clk_dpu_p1h1      :  1;
        unsigned int st_clk_dpu_p2        :  1;
        unsigned int st_clk_dpu_p3        :  1;
        unsigned int st_clk_dpu_dsc0      :  1;
        unsigned int st_clk_dpu_dsc1      :  1;
        unsigned int st_clk_dpu_veu       :  1;
        unsigned int st_clk_dpu_p1h0_axi  :  1;
        unsigned int st_clk_dpu_p1h1_axi  :  1;
        unsigned int st_clk_dpu_p2_axi    :  1;
        unsigned int st_clk_dpu_p0_axi    :  1;
        unsigned int reserved_0           :  1;
        unsigned int st_clk_dpu_noc_data  :  1;
        unsigned int st_clk_dpu_veu_axi   :  1;
        unsigned int reserved_1           :  4;
        unsigned int st_pclk_dpu_cfg      :  1;
        unsigned int st_pclk_veu_cfg      :  1;
        unsigned int reserved_2           :  8;
        unsigned int st_pclk_veu_perf     :  1;
        unsigned int st_clk_disp_cub_data :  1;
        unsigned int reserved_3           :  1;
    } reg;
} media1_crg_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdec_core     :  1;
        unsigned int gt_aclk_vdec_data    :  1;
        unsigned int reserved_0           :  2;
        unsigned int gt_pclk_vdec_cfg     :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_vdec_perf    :  1;
        unsigned int gt_clk_dpu_dvfs      :  1;
        unsigned int gt_clk_dpu_dvfs_disp :  1;
        unsigned int reserved_2           : 23;
    } reg;
} media1_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdec_core     :  1;
        unsigned int gt_aclk_vdec_data    :  1;
        unsigned int reserved_0           :  2;
        unsigned int gt_pclk_vdec_cfg     :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_vdec_perf    :  1;
        unsigned int gt_clk_dpu_dvfs      :  1;
        unsigned int gt_clk_dpu_dvfs_disp :  1;
        unsigned int reserved_2           : 23;
    } reg;
} media1_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdec_core     :  1;
        unsigned int gt_aclk_vdec_data    :  1;
        unsigned int reserved_0           :  2;
        unsigned int gt_pclk_vdec_cfg     :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_vdec_perf    :  1;
        unsigned int gt_clk_dpu_dvfs      :  1;
        unsigned int gt_clk_dpu_dvfs_disp :  1;
        unsigned int reserved_2           : 23;
    } reg;
} media1_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_vdec_core     :  1;
        unsigned int st_aclk_vdec_data    :  1;
        unsigned int reserved_0           :  2;
        unsigned int st_pclk_vdec_cfg     :  1;
        unsigned int reserved_1           :  1;
        unsigned int st_pclk_vdec_perf    :  1;
        unsigned int st_clk_dpu_dvfs_m1   :  1;
        unsigned int st_clk_dpu_dvfs_disp :  1;
        unsigned int reserved_2           : 23;
    } reg;
} media1_crg_clkst4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_cfg           :  1;
        unsigned int gt_clk_veu_cfg_axi       :  1;
        unsigned int gt_clk_dpu_cfg_p0        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0      :  1;
        unsigned int gt_clk_dpu_cfg_p1h1      :  1;
        unsigned int gt_clk_dpu_cfg_p2        :  1;
        unsigned int gt_clk_dpu_cfg_p3        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p2_axi    :  1;
        unsigned int gt_clk_dpu_cfg_p0_axi    :  1;
        unsigned int gt_clk_dpu_core_p0       :  1;
        unsigned int gt_clk_dpu_core_p1h0     :  1;
        unsigned int gt_clk_dpu_core_p1h1     :  1;
        unsigned int gt_clk_dpu_core_p2       :  1;
        unsigned int gt_clk_dpu_core_p3       :  1;
        unsigned int gt_clk_dpu_core_p1h0_axi :  1;
        unsigned int gt_clk_dpu_core_p1h1_axi :  1;
        unsigned int gt_clk_dpu_core_p2_axi   :  1;
        unsigned int gt_clk_dpu_core_p0_axi   :  1;
        unsigned int gt_backup_cfg_top_mclk   :  1;
        unsigned int gt_backup_cfg_top_aclk   :  1;
        unsigned int reserved_0               : 10;
    } reg;
} media1_crg_clkgt3_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_cfg           :  1;
        unsigned int gt_clk_veu_cfg_axi       :  1;
        unsigned int gt_clk_dpu_cfg_p0        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0      :  1;
        unsigned int gt_clk_dpu_cfg_p1h1      :  1;
        unsigned int gt_clk_dpu_cfg_p2        :  1;
        unsigned int gt_clk_dpu_cfg_p3        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p2_axi    :  1;
        unsigned int gt_clk_dpu_cfg_p0_axi    :  1;
        unsigned int gt_clk_dpu_core_p0       :  1;
        unsigned int gt_clk_dpu_core_p1h0     :  1;
        unsigned int gt_clk_dpu_core_p1h1     :  1;
        unsigned int gt_clk_dpu_core_p2       :  1;
        unsigned int gt_clk_dpu_core_p3       :  1;
        unsigned int gt_clk_dpu_core_p1h0_axi :  1;
        unsigned int gt_clk_dpu_core_p1h1_axi :  1;
        unsigned int gt_clk_dpu_core_p2_axi   :  1;
        unsigned int gt_clk_dpu_core_p0_axi   :  1;
        unsigned int gt_backup_cfg_top_mclk   :  1;
        unsigned int gt_backup_cfg_top_aclk   :  1;
        unsigned int reserved_0               : 10;
    } reg;
} media1_crg_clkgt3_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_cfg           :  1;
        unsigned int gt_clk_veu_cfg_axi       :  1;
        unsigned int gt_clk_dpu_cfg_p0        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0      :  1;
        unsigned int gt_clk_dpu_cfg_p1h1      :  1;
        unsigned int gt_clk_dpu_cfg_p2        :  1;
        unsigned int gt_clk_dpu_cfg_p3        :  1;
        unsigned int gt_clk_dpu_cfg_p1h0_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p1h1_axi  :  1;
        unsigned int gt_clk_dpu_cfg_p2_axi    :  1;
        unsigned int gt_clk_dpu_cfg_p0_axi    :  1;
        unsigned int gt_clk_dpu_core_p0       :  1;
        unsigned int gt_clk_dpu_core_p1h0     :  1;
        unsigned int gt_clk_dpu_core_p1h1     :  1;
        unsigned int gt_clk_dpu_core_p2       :  1;
        unsigned int gt_clk_dpu_core_p3       :  1;
        unsigned int gt_clk_dpu_core_p1h0_axi :  1;
        unsigned int gt_clk_dpu_core_p1h1_axi :  1;
        unsigned int gt_clk_dpu_core_p2_axi   :  1;
        unsigned int gt_clk_dpu_core_p0_axi   :  1;
        unsigned int gt_backup_cfg_top_mclk   :  1;
        unsigned int gt_backup_cfg_top_aclk   :  1;
        unsigned int reserved_0               : 10;
    } reg;
} media1_crg_clkgt3_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_veu_cfg           :  1;
        unsigned int st_clk_veu_cfg_axi       :  1;
        unsigned int st_clk_dpu_cfg_p0        :  1;
        unsigned int st_clk_dpu_cfg_p1h0      :  1;
        unsigned int st_clk_dpu_cfg_p1h1      :  1;
        unsigned int st_clk_dpu_cfg_p2        :  1;
        unsigned int st_clk_dpu_cfg_p3        :  1;
        unsigned int st_clk_dpu_cfg_p1h0_axi  :  1;
        unsigned int st_clk_dpu_cfg_p1h1_axi  :  1;
        unsigned int st_clk_dpu_cfg_p2_axi    :  1;
        unsigned int st_clk_dpu_cfg_p0_axi    :  1;
        unsigned int st_clk_dpu_core_p0       :  1;
        unsigned int st_clk_dpu_core_p1h0     :  1;
        unsigned int st_clk_dpu_core_p1h1     :  1;
        unsigned int st_clk_dpu_core_p2       :  1;
        unsigned int st_clk_dpu_core_p3       :  1;
        unsigned int st_clk_dpu_core_p1h0_axi :  1;
        unsigned int st_clk_dpu_core_p1h1_axi :  1;
        unsigned int st_clk_dpu_core_p2_axi   :  1;
        unsigned int st_clk_dpu_core_p0_axi   :  1;
        unsigned int st_backup_cfg_top_mclk   :  1;
        unsigned int st_backup_cfg_top_aclk   :  1;
        unsigned int reserved_0               : 10;
    } reg;
} media1_crg_clkst5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                  :  1;
        unsigned int div_clk_media1_noc_data_ini :  6;
        unsigned int reserved_1                  : 12;
        unsigned int div_clk_dpu_veu_ini         :  6;
        unsigned int reserved_2                  :  7;
    } reg;
} media1_crg_clkst6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  2;
        unsigned int ip_rst_vdec_core_n     :  1;
        unsigned int reserved_1             :  3;
        unsigned int ip_rst_dpu_dsi0_n      :  1;
        unsigned int ip_rst_dpu_dsi1_n      :  1;
        unsigned int reserved_2             :  1;
        unsigned int ip_rst_disp_noc_cfg_n  :  1;
        unsigned int ip_rst_disp_noc_data_n :  1;
        unsigned int reserved_3             :  3;
        unsigned int ip_rst_dpu_dsc1_n      :  1;
        unsigned int ip_rst_dpu_dsc0_n      :  1;
        unsigned int reserved_4             :  6;
        unsigned int ip_rst_dpu_n           :  1;
        unsigned int ip_rst_disp_cub_cfg_n  :  1;
        unsigned int ip_rst_media1_hpm_n    :  1;
        unsigned int ip_rst_dpu_crg_n       :  1;
        unsigned int ip_rst_veu_n           :  1;
        unsigned int ip_rst_veu_crg_n       :  1;
        unsigned int ip_rst_dpu_dvfs_n      :  1;
        unsigned int ip_rst_disp_cub_data_n :  1;
        unsigned int ip_rst_media1_tcu_n    :  1;
        unsigned int ip_rst_dpu_dvfs_disp_n :  1;
    } reg;
} media1_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  2;
        unsigned int ip_rst_vdec_core_n     :  1;
        unsigned int reserved_1             :  3;
        unsigned int ip_rst_dpu_dsi0_n      :  1;
        unsigned int ip_rst_dpu_dsi1_n      :  1;
        unsigned int reserved_2             :  1;
        unsigned int ip_rst_disp_noc_cfg_n  :  1;
        unsigned int ip_rst_disp_noc_data_n :  1;
        unsigned int reserved_3             :  3;
        unsigned int ip_rst_dpu_dsc1_n      :  1;
        unsigned int ip_rst_dpu_dsc0_n      :  1;
        unsigned int reserved_4             :  6;
        unsigned int ip_rst_dpu_n           :  1;
        unsigned int ip_rst_disp_cub_cfg_n  :  1;
        unsigned int ip_rst_media1_hpm_n    :  1;
        unsigned int ip_rst_dpu_crg_n       :  1;
        unsigned int ip_rst_veu_n           :  1;
        unsigned int ip_rst_veu_crg_n       :  1;
        unsigned int ip_rst_dpu_dvfs_n      :  1;
        unsigned int ip_rst_disp_cub_data_n :  1;
        unsigned int ip_rst_media1_tcu_n    :  1;
        unsigned int ip_rst_dpu_dvfs_disp_n :  1;
    } reg;
} media1_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  2;
        unsigned int ip_rst_vdec_core_n     :  1;
        unsigned int reserved_1             :  3;
        unsigned int ip_rst_dpu_dsi0_n      :  1;
        unsigned int ip_rst_dpu_dsi1_n      :  1;
        unsigned int reserved_2             :  1;
        unsigned int ip_rst_disp_noc_cfg_n  :  1;
        unsigned int ip_rst_disp_noc_data_n :  1;
        unsigned int reserved_3             :  3;
        unsigned int ip_rst_dpu_dsc1_n      :  1;
        unsigned int ip_rst_dpu_dsc0_n      :  1;
        unsigned int reserved_4             :  6;
        unsigned int ip_rst_dpu_n           :  1;
        unsigned int ip_rst_disp_cub_cfg_n  :  1;
        unsigned int ip_rst_media1_hpm_n    :  1;
        unsigned int ip_rst_dpu_crg_n       :  1;
        unsigned int ip_rst_veu_n           :  1;
        unsigned int ip_rst_veu_crg_n       :  1;
        unsigned int ip_rst_dpu_dvfs_n      :  1;
        unsigned int ip_rst_disp_cub_data_n :  1;
        unsigned int ip_rst_media1_tcu_n    :  1;
        unsigned int ip_rst_dpu_dvfs_disp_n :  1;
    } reg;
} media1_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               : 10;
        unsigned int ip_rst_media1_cub_perf_n :  1;
        unsigned int ip_rst_media1_perf_n     :  1;
        unsigned int reserved_1               :  1;
        unsigned int ip_rst_media1_bist_n     :  1;
        unsigned int reserved_2               :  3;
        unsigned int ip_rst_dpu_dp0_n         :  1;
        unsigned int ip_rst_dpu_dp1_n         :  1;
        unsigned int ip_rst_dpu_dp2_n         :  1;
        unsigned int ip_rst_dpu_dp3_n         :  1;
        unsigned int ip_rst_dpu_p3_crg_n      :  1;
        unsigned int ip_rst_dpu_p2_crg_n      :  1;
        unsigned int ip_rst_dpu_p1h1_crg_n    :  1;
        unsigned int ip_rst_dpu_p1h0_crg_n    :  1;
        unsigned int reserved_3               :  1;
        unsigned int ip_rst_dpu_p3_n          :  1;
        unsigned int ip_rst_dpu_p2_n          :  1;
        unsigned int ip_rst_dpu_p1h1_n        :  1;
        unsigned int ip_rst_dpu_p1h0_n        :  1;
        unsigned int reserved_4               :  2;
    } reg;
} media1_crg_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               : 10;
        unsigned int ip_rst_media1_cub_perf_n :  1;
        unsigned int ip_rst_media1_perf_n     :  1;
        unsigned int reserved_1               :  1;
        unsigned int ip_rst_media1_bist_n     :  1;
        unsigned int reserved_2               :  3;
        unsigned int ip_rst_dpu_dp0_n         :  1;
        unsigned int ip_rst_dpu_dp1_n         :  1;
        unsigned int ip_rst_dpu_dp2_n         :  1;
        unsigned int ip_rst_dpu_dp3_n         :  1;
        unsigned int ip_rst_dpu_p3_crg_n      :  1;
        unsigned int ip_rst_dpu_p2_crg_n      :  1;
        unsigned int ip_rst_dpu_p1h1_crg_n    :  1;
        unsigned int ip_rst_dpu_p1h0_crg_n    :  1;
        unsigned int reserved_3               :  1;
        unsigned int ip_rst_dpu_p3_n          :  1;
        unsigned int ip_rst_dpu_p2_n          :  1;
        unsigned int ip_rst_dpu_p1h1_n        :  1;
        unsigned int ip_rst_dpu_p1h0_n        :  1;
        unsigned int reserved_4               :  2;
    } reg;
} media1_crg_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               : 10;
        unsigned int ip_rst_media1_cub_perf_n :  1;
        unsigned int ip_rst_media1_perf_n     :  1;
        unsigned int reserved_1               :  1;
        unsigned int ip_rst_media1_bist_n     :  1;
        unsigned int reserved_2               :  3;
        unsigned int ip_rst_dpu_dp0_n         :  1;
        unsigned int ip_rst_dpu_dp1_n         :  1;
        unsigned int ip_rst_dpu_dp2_n         :  1;
        unsigned int ip_rst_dpu_dp3_n         :  1;
        unsigned int ip_rst_dpu_p3_crg_n      :  1;
        unsigned int ip_rst_dpu_p2_crg_n      :  1;
        unsigned int ip_rst_dpu_p1h1_crg_n    :  1;
        unsigned int ip_rst_dpu_p1h0_crg_n    :  1;
        unsigned int reserved_3               :  1;
        unsigned int ip_rst_dpu_p3_n          :  1;
        unsigned int ip_rst_dpu_p2_n          :  1;
        unsigned int ip_rst_dpu_p1h1_n        :  1;
        unsigned int ip_rst_dpu_p1h0_n        :  1;
        unsigned int reserved_4               :  2;
    } reg;
} media1_crg_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                         :  3;
        unsigned int clkrst_flag_vdec_subsys_bypass     :  1;
        unsigned int clkrst_flag_veu_subsys_bypass      :  1;
        unsigned int clkrst_flag_disp_subsys_bypass     :  1;
        unsigned int clkrst_flag_dpu_dvfs_bypass        :  1;
        unsigned int clkrst_flag_media1_cub_bypass      :  1;
        unsigned int clkrst_flag_media1_noc_bypass      :  1;
        unsigned int clkrst_flag_media1_tcu_bypass      :  1;
        unsigned int clkrst_flag_media1_bist_bypass     :  1;
        unsigned int clkrst_flag_media1_tpc_bypass      :  1;
        unsigned int clkrst_flag_media1_sys_ctrl_bypass :  1;
        unsigned int reserved_1                         :  3;
        unsigned int _bm_                               : 16;
    } reg;
} media1_crg_m1_clkrst_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_veu_top_regfile_bypass   :  1;
        unsigned int autogt_dpu_top_regfile_bypass   :  1;
        unsigned int autogt_dpu_mcp2_axi_bypass      :  1;
        unsigned int autogt_dpu_mcp2_bypass          :  1;
        unsigned int reserved_0                      :  2;
        unsigned int autogt_dpu_core_p0_bypass       :  1;
        unsigned int autogt_dpu_core_p1h0_bypass     :  1;
        unsigned int autogt_dpu_core_p1h1_bypass     :  1;
        unsigned int autogt_dpu_core_p2_bypass       :  1;
        unsigned int autogt_dpu_core_p3_bypass       :  1;
        unsigned int autogt_dpu_core_p0_axi_bypass   :  1;
        unsigned int autogt_dpu_core_p1h0_axi_bypass :  1;
        unsigned int autogt_dpu_core_p1h1_axi_bypass :  1;
        unsigned int autogt_dpu_core_p2_axi_bypass   :  1;
        unsigned int autogt_dpu_cfg_p0_bypass        :  1;
        unsigned int _bm_                            : 16;
    } reg;
} media1_crg_m1_dpu_bypass_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_dpu_cfg_p1h0_bypass        :  1;
        unsigned int autogt_dpu_cfg_p1h1_bypass        :  1;
        unsigned int autogt_dpu_cfg_p2_bypass          :  1;
        unsigned int autogt_dpu_cfg_p3_bypass          :  1;
        unsigned int autogt_dpu_cfg_p0_axi_bypass      :  1;
        unsigned int autogt_dpu_cfg_p1h0_axi_bypass    :  1;
        unsigned int autogt_dpu_cfg_p1h1_axi_bypass    :  1;
        unsigned int autogt_dpu_cfg_p2_axi_bypass      :  1;
        unsigned int autogt_backup_cfg_top_mclk_bypass :  1;
        unsigned int autogt_backup_cfg_top_aclk_bypass :  1;
        unsigned int autogt_veu_cfg_bypass             :  1;
        unsigned int autogt_veu_cfg_axi_bypass         :  1;
        unsigned int reserved_0                        :  4;
        unsigned int _bm_                              : 16;
    } reg;
} media1_crg_m1_dpu_bypass_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  4;
        unsigned int sel_clk_dpu_veu_ini     :  4;
        unsigned int sel_clk_vdec_core       :  4;
        unsigned int sel_pclk_media1_sys_cfg :  4;
        unsigned int _bm_                    : 16;
    } reg;
} media1_crg_clksw2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_tpc_media1              :  1;
        unsigned int idle_flag_smmu_tcu                :  1;
        unsigned int idle_flag_perfstat_noc_nrt        :  1;
        unsigned int idle_flag_perfstat_tcu            :  1;
        unsigned int idle_flag_tpc_vdec                :  1;
        unsigned int idle_flag_smmu_tbu_vdec           :  1;
        unsigned int idle_flag_perfstat_vdec           :  1;
        unsigned int idle_flag_vdec_core               :  1;
        unsigned int idle_flag_tpc_veu                 :  1;
        unsigned int idle_flag_smmu_tbu_veu            :  1;
        unsigned int idle_flag_perfstat_veu            :  1;
        unsigned int idle_flag_veu_core                :  1;
        unsigned int media1_noc_no_pending_trans_pctrl : 14;
        unsigned int dpu_noc_data_idle_state           :  1;
        unsigned int idle_flag_dram_bist_media1        :  1;
        unsigned int reserved_0                        :  4;
    } reg;
} media1_crg_clkst7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  1;
        unsigned int dpu_idle_ipi0                    :  1;
        unsigned int idle_flag_dram_bist_dpu          :  1;
        unsigned int idle_flag_smmu_p2_tbu1_dpu       :  1;
        unsigned int idle_flag_smmu_p2_tbu0_dpu       :  1;
        unsigned int idle_flag_smmu_p1h1_tbu1_dpu     :  1;
        unsigned int idle_flag_smmu_p1h1_tbu0_dpu     :  1;
        unsigned int idle_flag_smmu_p1h0_tbu1_dpu     :  1;
        unsigned int idle_flag_smmu_p1h0_tbu0_dpu     :  1;
        unsigned int idle_flag_smmu_p0_tbu0_dpu       :  1;
        unsigned int idle_flag_smmu_tcu_dpu           :  1;
        unsigned int idle_flag_tcu_bist_top_tpc_dpu   :  1;
        unsigned int idle_flag_dsc_rd_top_tpc_dpu     :  1;
        unsigned int idle_flag_wdma_top_tpc1_dpu      :  1;
        unsigned int idle_flag_wdma_top_tpc0_dpu      :  1;
        unsigned int idle_flag_rdma_top_tpc1_p2_dpu   :  1;
        unsigned int idle_flag_rdma_top_tpc0_p2_dpu   :  1;
        unsigned int idle_flag_rdma_top_tpc1_p1h0_dpu :  1;
        unsigned int idle_flag_rdma_top_tpc0_p1h0_dpu :  1;
        unsigned int idle_flag_perfstat_50_dpu        :  1;
        unsigned int idle_flag_perfstat_49_dpu        :  1;
        unsigned int idle_flag_perfstat_48_dpu        :  1;
        unsigned int idle_flag_perfstat_47_dpu        :  1;
        unsigned int idle_flag_perfstat_46_dpu        :  1;
        unsigned int idle_flag_perfstat_45_dpu        :  1;
        unsigned int idle_flag_perfstat_44_dpu        :  1;
        unsigned int idle_flag_perfstat_43_dpu        :  1;
        unsigned int idle_flag_perfstat_42_dpu        :  1;
        unsigned int idle_flag_perfstat_41_dpu        :  1;
        unsigned int idle_flag_perfstat_40_dpu        :  1;
        unsigned int idle_flag_perfstat_39_dpu        :  1;
        unsigned int idle_flag_perfstat_38_dpu        :  1;
    } reg;
} media1_crg_clkst8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_cub_aa_idle              :  1;
        unsigned int disp_cub_no_pending           :  1;
        unsigned int dpu_idle_ipi5                 :  1;
        unsigned int dpu_idle_ipi4                 :  1;
        unsigned int dpu_idle_ipi3                 :  1;
        unsigned int dpu_idle_ipi2                 :  1;
        unsigned int dpu_idle_ipi1                 :  1;
        unsigned int m1cub_srt_idle                :  1;
        unsigned int m1cub_aa_cub_idle             :  1;
        unsigned int m1cub_aa_ms_idle              :  1;
        unsigned int m1_cub_no_pending             :  1;
        unsigned int idle_flag_cfg_bus_peri2media1 :  1;
        unsigned int idle_flag_debug_sys_peri      :  1;
        unsigned int reserved_0                    : 19;
    } reg;
} media1_crg_clkst9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_noc_port_no_pending_trans : 23;
        unsigned int reserved_0                    :  9;
    } reg;
} media1_crg_clkst10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_tpc_media1_bypass              :  1;
        unsigned int idle_flag_smmu_tcu_bypass                :  1;
        unsigned int idle_flag_perfstat_noc_nrt_bypass        :  1;
        unsigned int idle_flag_perfstat_tcu_bypass            :  1;
        unsigned int idle_flag_tpc_vdec_bypass                :  1;
        unsigned int idle_flag_smmu_tbu_vdec_bypass           :  1;
        unsigned int idle_flag_perfstat_vdec_bypass           :  1;
        unsigned int idle_flag_vdec_core_bypass               :  1;
        unsigned int idle_flag_tpc_veu_bypass                 :  1;
        unsigned int idle_flag_smmu_tbu_veu_bypass            :  1;
        unsigned int idle_flag_perfstat_veu_bypass            :  1;
        unsigned int idle_flag_veu_core_bypass                :  1;
        unsigned int media1_noc_no_pending_trans_pctrl_bypass : 14;
        unsigned int idle_flag_dram_bist_media1_bypass        :  1;
        unsigned int reserved_0                               :  5;
    } reg;
} media1_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                              :  1;
        unsigned int dpu_idle_ipi0_bypass                    :  1;
        unsigned int idle_flag_dram_bist_dpu_bypass          :  1;
        unsigned int idle_flag_smmu_p2_tbu1_dpu_bypass       :  1;
        unsigned int idle_flag_smmu_p2_tbu0_dpu_bypass       :  1;
        unsigned int idle_flag_smmu_p1h1_tbu1_dpu_bypass     :  1;
        unsigned int idle_flag_smmu_p1h1_tbu0_dpu_bypass     :  1;
        unsigned int idle_flag_smmu_p1h0_tbu1_dpu_bypass     :  1;
        unsigned int idle_flag_smmu_p1h0_tbu0_dpu_bypass     :  1;
        unsigned int idle_flag_smmu_p0_tbu0_dpu_bypass       :  1;
        unsigned int idle_flag_smmu_tcu_dpu_bypass           :  1;
        unsigned int idle_flag_tcu_bist_top_tpc_dpu_bypass   :  1;
        unsigned int idle_flag_dsc_rd_top_tpc_dpu_bypass     :  1;
        unsigned int idle_flag_wdma_top_tpc1_dpu_bypass      :  1;
        unsigned int idle_flag_wdma_top_tpc0_dpu_bypass      :  1;
        unsigned int idle_flag_rdma_top_tpc1_p2_dpu_bypass   :  1;
        unsigned int idle_flag_rdma_top_tpc0_p2_dpu_bypass   :  1;
        unsigned int idle_flag_rdma_top_tpc1_p1h0_dpu_bypass :  1;
        unsigned int idle_flag_rdma_top_tpc0_p1h0_dpu_bypass :  1;
        unsigned int idle_flag_perfstat_50_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_49_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_48_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_47_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_46_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_45_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_44_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_43_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_42_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_41_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_40_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_39_dpu_bypass        :  1;
        unsigned int idle_flag_perfstat_38_dpu_bypass        :  1;
    } reg;
} media1_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_cub_aa_idle_bypass              :  1;
        unsigned int disp_cub_no_pending_bypass           :  1;
        unsigned int dpu_idle_ipi5_bypass                 :  1;
        unsigned int dpu_idle_ipi4_bypass                 :  1;
        unsigned int dpu_idle_ipi3_bypass                 :  1;
        unsigned int dpu_idle_ipi2_bypass                 :  1;
        unsigned int dpu_idle_ipi1_bypass                 :  1;
        unsigned int m1cub_srt_idle_bypass                :  1;
        unsigned int m1cub_aa_cub_idle_bypass             :  1;
        unsigned int m1cub_aa_ms_idle_bypass              :  1;
        unsigned int m1_cub_no_pending_bypass             :  1;
        unsigned int idle_flag_cfg_bus_peri2media1_bypass :  1;
        unsigned int idle_flag_debug_sys_peri_bypass      :  1;
        unsigned int reserved_0                           : 19;
    } reg;
} media1_crg_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_noc_port_no_pending_trans_bypass : 23;
        unsigned int reserved_0                           :  9;
    } reg;
} media1_crg_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_m1_noc_cfg     : 10;
        unsigned int debounce_out_m1_noc_cfg    : 10;
        unsigned int debounce_bypass_m1_noc_cfg :  1;
        unsigned int div_auto_clk_m1_noc_cfg    :  6;
        unsigned int reserved_0                 :  4;
        unsigned int autofs_en_m1_noc_cfg       :  1;
    } reg;
} media1_crg_autofsctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_m1_noc_data     : 10;
        unsigned int debounce_out_m1_noc_data    : 10;
        unsigned int debounce_bypass_m1_noc_data :  1;
        unsigned int div_auto_clk_m1_noc_data    :  6;
        unsigned int reserved_0                  :  4;
        unsigned int autofs_en_m1_noc_data       :  1;
    } reg;
} media1_crg_autofsctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_dpu_core     : 10;
        unsigned int debounce_out_dpu_core    : 10;
        unsigned int debounce_bypass_dpu_core :  1;
        unsigned int reserved_0               : 11;
    } reg;
} media1_crg_autogtctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_dpu_axi     : 10;
        unsigned int debounce_out_dpu_axi    : 10;
        unsigned int debounce_bypass_dpu_axi :  1;
        unsigned int reserved_0              : 11;
    } reg;
} media1_crg_autogtctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int actext_dpu_p0_cfg : 16;
        unsigned int actext_veu_cfg    : 16;
    } reg;
} media1_crg_autogtctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int actext_backup_top_aclk_cg_cfg : 16;
        unsigned int actext_backup_top_mclk_cg_cfg : 16;
    } reg;
} media1_crg_autogtctrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_dpu_noc_data     : 10;
        unsigned int debounce_out_dpu_noc_data    : 10;
        unsigned int debounce_bypass_dpu_noc_data :  1;
        unsigned int autofs_en_dpu_noc_data       :  1;
        unsigned int reserved_0                   : 10;
    } reg;
} media1_crg_autofsctrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_dpu_noc_data_gpll  :  6;
        unsigned int div_auto_clk_dpu_noc_data_ppll0 :  6;
        unsigned int reserved_0                      : 20;
    } reg;
} media1_crg_autofsctrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} media1_crg_idle_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_m1_noc_data : 16;
        unsigned int _bm_                      : 16;
    } reg;
} media1_crg_autofs_bypass0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_m1_bus_cfg : 16;
        unsigned int _bm_                     : 16;
    } reg;
} media1_crg_autofs_bypass1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_dpu_noc_data : 16;
        unsigned int _bm_                       : 16;
    } reg;
} media1_crg_autofs_bypass2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} media1_crg_autogt_bypass2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axi_dpu_idle_bypass  :  6;
        unsigned int core_dpu_idle_bypass :  6;
        unsigned int reserved_0           : 20;
    } reg;
} media1_crg_autogt_bypass3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_disp_bus_nopending_bypass : 19;
        unsigned int reserved_0                     : 13;
    } reg;
} media1_crg_autogt_bypass4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axi_disp_bus_nopending_bypass : 19;
        unsigned int reserved_0                    : 13;
    } reg;
} media1_crg_autogt_bypass5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} media1_crg_autogt_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm0_ro_en      :  1;
        unsigned int hpm0_ro_sel     :  4;
        unsigned int hpm0_ro_clk_div :  3;
        unsigned int hpm0_aging_en   :  1;
        unsigned int reserved_0      :  7;
        unsigned int _bm_            : 16;
    } reg;
} media1_crg_m1_hpm0_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm0_dout     : 16;
        unsigned int hpm0_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} media1_crg_m1_hpm0_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm1_ro_en      :  1;
        unsigned int hpm1_ro_sel     :  4;
        unsigned int hpm1_ro_clk_div :  3;
        unsigned int hpm1_aging_en   :  1;
        unsigned int reserved_0      :  7;
        unsigned int _bm_            : 16;
    } reg;
} media1_crg_m1_hpm1_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm1_dout     : 16;
        unsigned int hpm1_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} media1_crg_m1_hpm1_dout_t;

#endif
