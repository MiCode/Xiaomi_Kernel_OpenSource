/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cpu_subchip_crg
 *
 */

#ifndef __CPU_SUBCHIP_CRG_REGIF_H__
#define __CPU_SUBCHIP_CRG_REGIF_H__

#define CPU_SUBCHIP_CRG_CLKGT0_SET                  0x2000
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_GIC_SHIFT                        0
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_CLUSTER_GIC_SHIFT                1
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_DEBUG_ATB_DSU_SHIFT                  2
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_DEBUG_ATB_CPU_SHIFT                  3
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_PERIPH_SHIFT                     5
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_PCSM_SHIFT                       6
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_PCLK_CPU_PERI_SHIFT                      8
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_PPU_SHIFT                        9
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_GPC_SHIFT                        10
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_CPU_LBMNT_SHIFT                      12
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_SCANDUMP_SHIFT                       13
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_PCLK_FUNC2SCAN_CTRL_SHIFT                15
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_ELA_SHIFT                            16
#define CPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_DEBUG_ATB_XCTRLCPU_SHIFT             17
#define CPU_SUBCHIP_CRG_CLKGT0_CLR                  0x2004
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_GIC_SHIFT                        0
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_CLUSTER_GIC_SHIFT                1
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_DEBUG_ATB_DSU_SHIFT                  2
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_DEBUG_ATB_CPU_SHIFT                  3
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_PERIPH_SHIFT                     5
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_PCSM_SHIFT                       6
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_PCLK_CPU_PERI_SHIFT                      8
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_PPU_SHIFT                        9
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_GPC_SHIFT                        10
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_CPU_LBMNT_SHIFT                      12
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_SCANDUMP_SHIFT                       13
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_PCLK_FUNC2SCAN_CTRL_SHIFT                15
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_ELA_SHIFT                            16
#define CPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_DEBUG_ATB_XCTRLCPU_SHIFT             17
#define CPU_SUBCHIP_CRG_CLKGT0_READ                 0x2008
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_GIC_SHIFT                       0
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_GIC_MASK                        0x00000001
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_CLUSTER_GIC_SHIFT               1
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_CLUSTER_GIC_MASK                0x00000002
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_DSU_SHIFT                 2
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_DSU_MASK                  0x00000004
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_CPU_SHIFT                 3
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_CPU_MASK                  0x00000008
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PERIPH_SHIFT                    5
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PERIPH_MASK                     0x00000020
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PCSM_SHIFT                      6
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PCSM_MASK                       0x00000040
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_CPU_PERI_SHIFT                     8
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_CPU_PERI_MASK                      0x00000100
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PPU_SHIFT                       9
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_PPU_MASK                        0x00000200
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_GPC_SHIFT                       10
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_GPC_MASK                        0x00000400
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_LBMNT_SHIFT                     12
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_CPU_LBMNT_MASK                      0x00001000
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_SCANDUMP_SHIFT                      13
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_SCANDUMP_MASK                       0x00002000
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_FUNC2SCAN_CTRL_SHIFT               15
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_FUNC2SCAN_CTRL_MASK                0x00008000
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_ELA_SHIFT                           16
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_ELA_MASK                            0x00010000
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_XCTRLCPU_SHIFT            17
#define CPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_DEBUG_ATB_XCTRLCPU_MASK             0x00020000
#define CPU_SUBCHIP_CRG_CLKST0                      0x200c
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_GIC_SHIFT                            0
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_GIC_MASK                             0x00000001
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_CLUSTER_GIC_SHIFT                    1
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_CLUSTER_GIC_MASK                     0x00000002
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_DSU_SHIFT                      2
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_DSU_MASK                       0x00000004
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_CPU_SHIFT                      3
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_CPU_MASK                       0x00000008
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_APB_CPU_SHIFT                      4
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_APB_CPU_MASK                       0x00000010
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PERIPH_SHIFT                         5
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PERIPH_MASK                          0x00000020
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PCSM_SHIFT                           6
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PCSM_MASK                            0x00000040
#define CPU_SUBCHIP_CRG_CLKST0_ST_PCLK_CPU_PERI_SHIFT                          8
#define CPU_SUBCHIP_CRG_CLKST0_ST_PCLK_CPU_PERI_MASK                           0x00000100
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PPU_SHIFT                            9
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_PPU_MASK                             0x00000200
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_GPC_SHIFT                            10
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_GPC_MASK                             0x00000400
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_LBMNT_SHIFT                          12
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_CPU_LBMNT_MASK                           0x00001000
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_SCANDUMP_SHIFT                           13
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_SCANDUMP_MASK                            0x00002000
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_SCANDUMP_SHIFT_SHIFT                     14
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_SCANDUMP_SHIFT_MASK                      0x00004000
#define CPU_SUBCHIP_CRG_CLKST0_ST_PCLK_FUNC2SCAN_CTRL_SHIFT                    15
#define CPU_SUBCHIP_CRG_CLKST0_ST_PCLK_FUNC2SCAN_CTRL_MASK                     0x00008000
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_ELA_SHIFT                                16
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_ELA_MASK                                 0x00010000
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_XCTRLCPU_SHIFT                 17
#define CPU_SUBCHIP_CRG_CLKST0_ST_CLK_DEBUG_ATB_XCTRLCPU_MASK                  0x00020000
#define CPU_SUBCHIP_CRG_RST0_SET                    0x2010
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_DSU_N_SHIFT                        0
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_DBG_N_SHIFT                        1
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_PCSM_N_SHIFT                       2
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_PIPROT_N_SHIFT                     3
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_GIC_N_SHIFT                        5
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_GPC_N_SHIFT                        6
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_UTILITY_ADB_SLV_N_SHIFT                11
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_UTILITY_ADB_MST_N_SHIFT                12
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_PP_ADB_SLV_N_SHIFT                     13
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_PP_ADB_MST_N_SHIFT                     14
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_GIC_DBG_N_SHIFT                    15
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_AXISTREAM_ADB_DSU_N_SHIFT              16
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_AXISTREAM_ADB_GIC_N_SHIFT              17
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPU_LBMNT_N_SHIFT                      18
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_DEBUG_ATB_CPU_N_SHIFT                  20
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_DEBUG_ATB_DSU_N_SHIFT                  21
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_SCANDUMP_N_SHIFT                       22
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPUB_CLUSTER_DIDT_N_SHIFT              23
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPUM_CLUSTER_DIDT_N_SHIFT              24
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_CPUL_CLUSTER_DIDT_N_SHIFT              25
#define CPU_SUBCHIP_CRG_RST0_SET_IP_RST_DSU_CLUSTER_DIDT_N_SHIFT               26
#define CPU_SUBCHIP_CRG_RST0_CLR                    0x2014
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_DSU_N_SHIFT                        0
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_DBG_N_SHIFT                        1
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_PCSM_N_SHIFT                       2
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_PIPROT_N_SHIFT                     3
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_GIC_N_SHIFT                        5
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_GPC_N_SHIFT                        6
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_UTILITY_ADB_SLV_N_SHIFT                11
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_UTILITY_ADB_MST_N_SHIFT                12
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_PP_ADB_SLV_N_SHIFT                     13
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_PP_ADB_MST_N_SHIFT                     14
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_GIC_DBG_N_SHIFT                    15
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_AXISTREAM_ADB_DSU_N_SHIFT              16
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_AXISTREAM_ADB_GIC_N_SHIFT              17
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPU_LBMNT_N_SHIFT                      18
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_DEBUG_ATB_CPU_N_SHIFT                  20
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_DEBUG_ATB_DSU_N_SHIFT                  21
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_SCANDUMP_N_SHIFT                       22
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPUB_CLUSTER_DIDT_N_SHIFT              23
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPUM_CLUSTER_DIDT_N_SHIFT              24
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_CPUL_CLUSTER_DIDT_N_SHIFT              25
#define CPU_SUBCHIP_CRG_RST0_CLR_IP_RST_DSU_CLUSTER_DIDT_N_SHIFT               26
#define CPU_SUBCHIP_CRG_RST0_READ                   0x2018
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_DSU_N_SHIFT                       0
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_DSU_N_MASK                        0x00000001
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_DBG_N_SHIFT                       1
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_DBG_N_MASK                        0x00000002
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_PCSM_N_SHIFT                      2
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_PCSM_N_MASK                       0x00000004
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_PIPROT_N_SHIFT                    3
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_PIPROT_N_MASK                     0x00000008
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GIC_N_SHIFT                       5
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GIC_N_MASK                        0x00000020
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GPC_N_SHIFT                       6
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GPC_N_MASK                        0x00000040
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_UTILITY_ADB_SLV_N_SHIFT               11
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_UTILITY_ADB_SLV_N_MASK                0x00000800
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_UTILITY_ADB_MST_N_SHIFT               12
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_UTILITY_ADB_MST_N_MASK                0x00001000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_PP_ADB_SLV_N_SHIFT                    13
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_PP_ADB_SLV_N_MASK                     0x00002000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_PP_ADB_MST_N_SHIFT                    14
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_PP_ADB_MST_N_MASK                     0x00004000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GIC_DBG_N_SHIFT                   15
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_GIC_DBG_N_MASK                    0x00008000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_AXISTREAM_ADB_DSU_N_SHIFT             16
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_AXISTREAM_ADB_DSU_N_MASK              0x00010000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_AXISTREAM_ADB_GIC_N_SHIFT             17
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_AXISTREAM_ADB_GIC_N_MASK              0x00020000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_LBMNT_N_SHIFT                     18
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPU_LBMNT_N_MASK                      0x00040000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DEBUG_ATB_CPU_N_SHIFT                 20
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DEBUG_ATB_CPU_N_MASK                  0x00100000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DEBUG_ATB_DSU_N_SHIFT                 21
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DEBUG_ATB_DSU_N_MASK                  0x00200000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_SCANDUMP_N_SHIFT                      22
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_SCANDUMP_N_MASK                       0x00400000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUB_CLUSTER_DIDT_N_SHIFT             23
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUB_CLUSTER_DIDT_N_MASK              0x00800000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUM_CLUSTER_DIDT_N_SHIFT             24
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUM_CLUSTER_DIDT_N_MASK              0x01000000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUL_CLUSTER_DIDT_N_SHIFT             25
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_CPUL_CLUSTER_DIDT_N_MASK              0x02000000
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DSU_CLUSTER_DIDT_N_SHIFT              26
#define CPU_SUBCHIP_CRG_RST0_READ_IP_RST_DSU_CLUSTER_DIDT_N_MASK               0x04000000
#define CPU_SUBCHIP_CRG_CLKDIV0                     0x2020
#define CPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_CPU_GIC_SHIFT                        0
#define CPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_CPU_GIC_MASK                         0x00000001
#define CPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_CPU_GIC_SHIFT                          1
#define CPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_CPU_GIC_MASK                           0x0000007e
#define CPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_CPU_CLUSTER_GIC_SHIFT                8
#define CPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_CPU_CLUSTER_GIC_MASK                 0x00000100
#define CPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_CPU_CLUSTER_GIC_SHIFT                  9
#define CPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_CPU_CLUSTER_GIC_MASK                   0x00007e00
#define CPU_SUBCHIP_CRG_CLKDIV1                     0x2024
#define CPU_SUBCHIP_CRG_CLKDIV1_SC_GT_CLK_DEBUG_ATB_DSU_SHIFT                  0
#define CPU_SUBCHIP_CRG_CLKDIV1_SC_GT_CLK_DEBUG_ATB_DSU_MASK                   0x00000001
#define CPU_SUBCHIP_CRG_CLKDIV1_DIV_CLK_DEBUG_ATB_DSU_SHIFT                    1
#define CPU_SUBCHIP_CRG_CLKDIV1_DIV_CLK_DEBUG_ATB_DSU_MASK                     0x0000007e
#define CPU_SUBCHIP_CRG_CLKDIV1_SC_GT_CLK_CPU_PPU_SHIFT                        8
#define CPU_SUBCHIP_CRG_CLKDIV1_SC_GT_CLK_CPU_PPU_MASK                         0x00000100
#define CPU_SUBCHIP_CRG_CLKDIV1_DIV_CLK_CPU_PPU_SHIFT                          9
#define CPU_SUBCHIP_CRG_CLKDIV1_DIV_CLK_CPU_PPU_MASK                           0x00007e00
#define CPU_SUBCHIP_CRG_CLKDIV2                     0x2028
#define CPU_SUBCHIP_CRG_CLKDIV2_SC_GT_CLK_CPU_PERIPH_SHIFT                     0
#define CPU_SUBCHIP_CRG_CLKDIV2_SC_GT_CLK_CPU_PERIPH_MASK                      0x00000001
#define CPU_SUBCHIP_CRG_CLKDIV2_DIV_CLK_CPU_PERIPH_SHIFT                       1
#define CPU_SUBCHIP_CRG_CLKDIV2_DIV_CLK_CPU_PERIPH_MASK                        0x0000007e
#define CPU_SUBCHIP_CRG_CLKDIV2_SC_GT_CLK_CPU_LBMNT_SHIFT                      8
#define CPU_SUBCHIP_CRG_CLKDIV2_SC_GT_CLK_CPU_LBMNT_MASK                       0x00000100
#define CPU_SUBCHIP_CRG_CLKDIV2_DIV_CLK_CPU_LBMNT_SHIFT                        9
#define CPU_SUBCHIP_CRG_CLKDIV2_DIV_CLK_CPU_LBMNT_MASK                         0x00007e00
#define CPU_SUBCHIP_CRG_CLKDIV3                     0x202c
#define CPU_SUBCHIP_CRG_CLKDIV3_SC_GT_CLK_CPU_GPC_SHIFT                        0
#define CPU_SUBCHIP_CRG_CLKDIV3_SC_GT_CLK_CPU_GPC_MASK                         0x00000001
#define CPU_SUBCHIP_CRG_CLKDIV3_DIV_CLK_CPU_GPC_SHIFT                          1
#define CPU_SUBCHIP_CRG_CLKDIV3_DIV_CLK_CPU_GPC_MASK                           0x0000007e
#define CPU_SUBCHIP_CRG_CLKDIV3_SC_GT_CLK_SCANDUMP_SHIFT                       8
#define CPU_SUBCHIP_CRG_CLKDIV3_SC_GT_CLK_SCANDUMP_MASK                        0x00000100
#define CPU_SUBCHIP_CRG_CLKDIV3_DIV_CLK_SCANDUMP_SHIFT                         9
#define CPU_SUBCHIP_CRG_CLKDIV3_DIV_CLK_SCANDUMP_MASK                          0x00000600
#define CPU_SUBCHIP_CRG_CLKSEL0                     0x2030
#define CPU_SUBCHIP_CRG_CLKSEL0_SEL_CLK_CPU_GIC_SHIFT                          0
#define CPU_SUBCHIP_CRG_CLKSEL0_SEL_CLK_CPU_GIC_MASK                           0x00000001
#define CPU_SUBCHIP_CRG_CLKSEL0_SEL_CLK_CPU_CLUSTER_GIC_SHIFT                  1
#define CPU_SUBCHIP_CRG_CLKSEL0_SEL_CLK_CPU_CLUSTER_GIC_MASK                   0x00000002
#define CPU_SUBCHIP_CRG_PERISTAT0                   0x2034
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_GIC_SHIFT                   0
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_GIC_MASK                    0x00000001
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_CLUSTER_GIC_SHIFT           3
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_CLUSTER_GIC_MASK            0x00000008
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_ATB_DSU_SHIFT             6
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_DEBUG_ATB_DSU_MASK              0x00000040
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_PPU_SHIFT                   7
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_PPU_MASK                    0x00000080
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_PERIPH_SHIFT                8
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_PERIPH_MASK                 0x00000100
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_LBMNT_SHIFT                 9
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_LBMNT_MASK                  0x00000200
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_GPC_SHIFT                   10
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_CPU_GPC_MASK                    0x00000400
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_SCANDUMP_SHIFT                  11
#define CPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_SCANDUMP_MASK                   0x00000800
#define CPU_SUBCHIP_CRG_PERISTAT1                   0x2038
#define CPU_SUBCHIP_CRG_PERISTAT1_SW_ACK_CLK_CPU_GIC_SHIFT                     0
#define CPU_SUBCHIP_CRG_PERISTAT1_SW_ACK_CLK_CPU_GIC_MASK                      0x00000003
#define CPU_SUBCHIP_CRG_PERISTAT1_SW_ACK_CLK_CPU_CLUSTER_GIC_SHIFT             2
#define CPU_SUBCHIP_CRG_PERISTAT1_SW_ACK_CLK_CPU_CLUSTER_GIC_MASK              0x0000000c
#define CPU_SUBCHIP_CRG_PERICTRL0                   0x2040
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_DSU_FUNC_APB_BYPASS_SHIFT        2
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_DSU_FUNC_APB_BYPASS_MASK         0x00000004
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_PCSM_WRAP_BYPASS_SHIFT           3
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_PCSM_WRAP_BYPASS_MASK            0x00000008
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_FUNC2SCAN_CTRL_BYPASS_SHIFT      4
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_FUNC2SCAN_CTRL_BYPASS_MASK       0x00000010
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPU_LBMNT_BYPASS_SHIFT           5
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPU_LBMNT_BYPASS_MASK            0x00000020
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_DSU_CLUSTER_DIDT_BYPASS_SHIFT    6
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_DSU_CLUSTER_DIDT_BYPASS_MASK     0x00000040
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUL_CLUSTER_DIDT_BYPASS_SHIFT   7
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUL_CLUSTER_DIDT_BYPASS_MASK    0x00000080
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUM_CLUSTER_DIDT_BYPASS_SHIFT   8
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUM_CLUSTER_DIDT_BYPASS_MASK    0x00000100
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUB_CLUSTER_DIDT_BYPASS_SHIFT   9
#define CPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_CPUB_CLUSTER_DIDT_BYPASS_MASK    0x00000200
#define CPU_SUBCHIP_CRG_PERICTRL1                   0x2044
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_LBMNT_BYPASS_SHIFT      0
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_LBMNT_BYPASS_MASK       0x00000001
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PPU_BYPASS_SHIFT        1
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PPU_BYPASS_MASK         0x00000002
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_ATB_DSU_BYPASS_SHIFT    2
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_ATB_DSU_BYPASS_MASK     0x00000004
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PERIPH_BYPASS_SHIFT     3
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PERIPH_BYPASS_MASK      0x00000008
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_CLUSTER_GIC_BYPASS_SHIFT 4
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_CLUSTER_GIC_BYPASS_MASK  0x00000010
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PERI_BYPASS_SHIFT       5
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_PERI_BYPASS_MASK        0x00000020
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_DBG_APB_BYPASS_SHIFT    6
#define CPU_SUBCHIP_CRG_PERICTRL1_GT_AUTO_DSU_SCANDUMP_DBG_APB_BYPASS_MASK     0x00000040
#define CPU_SUBCHIP_CRG_RSV_IN                      0x2ff8
#define CPU_SUBCHIP_CRG_RSV_OUT                     0x2ffc
#define CPU_SUBCHIP_CRG_VERSION_TAIL                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_gic            :  1;
        unsigned int gt_clk_cpu_cluster_gic    :  1;
        unsigned int gt_clk_debug_atb_dsu      :  1;
        unsigned int gt_clk_debug_atb_cpu      :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_cpu_periph         :  1;
        unsigned int gt_clk_cpu_pcsm           :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_pclk_cpu_peri          :  1;
        unsigned int gt_clk_cpu_ppu            :  1;
        unsigned int gt_clk_cpu_gpc            :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_cpu_lbmnt          :  1;
        unsigned int gt_clk_scandump           :  1;
        unsigned int reserved_3                :  1;
        unsigned int gt_pclk_func2scan_ctrl    :  1;
        unsigned int gt_clk_ela                :  1;
        unsigned int gt_clk_debug_atb_xctrlcpu :  1;
        unsigned int reserved_4                : 14;
    } reg;
} cpu_subchip_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_gic            :  1;
        unsigned int gt_clk_cpu_cluster_gic    :  1;
        unsigned int gt_clk_debug_atb_dsu      :  1;
        unsigned int gt_clk_debug_atb_cpu      :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_cpu_periph         :  1;
        unsigned int gt_clk_cpu_pcsm           :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_pclk_cpu_peri          :  1;
        unsigned int gt_clk_cpu_ppu            :  1;
        unsigned int gt_clk_cpu_gpc            :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_cpu_lbmnt          :  1;
        unsigned int gt_clk_scandump           :  1;
        unsigned int reserved_3                :  1;
        unsigned int gt_pclk_func2scan_ctrl    :  1;
        unsigned int gt_clk_ela                :  1;
        unsigned int gt_clk_debug_atb_xctrlcpu :  1;
        unsigned int reserved_4                : 14;
    } reg;
} cpu_subchip_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_gic            :  1;
        unsigned int gt_clk_cpu_cluster_gic    :  1;
        unsigned int gt_clk_debug_atb_dsu      :  1;
        unsigned int gt_clk_debug_atb_cpu      :  1;
        unsigned int reserved_0                :  1;
        unsigned int gt_clk_cpu_periph         :  1;
        unsigned int gt_clk_cpu_pcsm           :  1;
        unsigned int reserved_1                :  1;
        unsigned int gt_pclk_cpu_peri          :  1;
        unsigned int gt_clk_cpu_ppu            :  1;
        unsigned int gt_clk_cpu_gpc            :  1;
        unsigned int reserved_2                :  1;
        unsigned int gt_clk_cpu_lbmnt          :  1;
        unsigned int gt_clk_scandump           :  1;
        unsigned int reserved_3                :  1;
        unsigned int gt_pclk_func2scan_ctrl    :  1;
        unsigned int gt_clk_ela                :  1;
        unsigned int gt_clk_debug_atb_xctrlcpu :  1;
        unsigned int reserved_4                : 14;
    } reg;
} cpu_subchip_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_cpu_gic            :  1;
        unsigned int st_clk_cpu_cluster_gic    :  1;
        unsigned int st_clk_debug_atb_dsu      :  1;
        unsigned int st_clk_debug_atb_cpu      :  1;
        unsigned int st_clk_debug_apb_cpu      :  1;
        unsigned int st_clk_cpu_periph         :  1;
        unsigned int st_clk_cpu_pcsm           :  1;
        unsigned int reserved_0                :  1;
        unsigned int st_pclk_cpu_peri          :  1;
        unsigned int st_clk_cpu_ppu            :  1;
        unsigned int st_clk_cpu_gpc            :  1;
        unsigned int reserved_1                :  1;
        unsigned int st_clk_cpu_lbmnt          :  1;
        unsigned int st_clk_scandump           :  1;
        unsigned int st_clk_scandump_shift     :  1;
        unsigned int st_pclk_func2scan_ctrl    :  1;
        unsigned int st_clk_ela                :  1;
        unsigned int st_clk_debug_atb_xctrlcpu :  1;
        unsigned int reserved_2                : 14;
    } reg;
} cpu_subchip_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_dsu_n           :  1;
        unsigned int ip_rst_cpu_dbg_n           :  1;
        unsigned int ip_rst_cpu_pcsm_n          :  1;
        unsigned int ip_rst_cpu_piprot_n        :  1;
        unsigned int reserved_0                 :  1;
        unsigned int ip_rst_cpu_gic_n           :  1;
        unsigned int ip_rst_cpu_gpc_n           :  1;
        unsigned int reserved_1                 :  4;
        unsigned int ip_rst_utility_adb_slv_n   :  1;
        unsigned int ip_rst_utility_adb_mst_n   :  1;
        unsigned int ip_rst_pp_adb_slv_n        :  1;
        unsigned int ip_rst_pp_adb_mst_n        :  1;
        unsigned int ip_rst_cpu_gic_dbg_n       :  1;
        unsigned int ip_rst_axistream_adb_dsu_n :  1;
        unsigned int ip_rst_axistream_adb_gic_n :  1;
        unsigned int ip_rst_cpu_lbmnt_n         :  1;
        unsigned int reserved_2                 :  1;
        unsigned int ip_rst_debug_atb_cpu_n     :  1;
        unsigned int ip_rst_debug_atb_dsu_n     :  1;
        unsigned int ip_rst_scandump_n          :  1;
        unsigned int ip_rst_cpub_cluster_didt_n :  1;
        unsigned int ip_rst_cpum_cluster_didt_n :  1;
        unsigned int ip_rst_cpul_cluster_didt_n :  1;
        unsigned int ip_rst_dsu_cluster_didt_n  :  1;
        unsigned int reserved_3                 :  5;
    } reg;
} cpu_subchip_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_dsu_n           :  1;
        unsigned int ip_rst_cpu_dbg_n           :  1;
        unsigned int ip_rst_cpu_pcsm_n          :  1;
        unsigned int ip_rst_cpu_piprot_n        :  1;
        unsigned int reserved_0                 :  1;
        unsigned int ip_rst_cpu_gic_n           :  1;
        unsigned int ip_rst_cpu_gpc_n           :  1;
        unsigned int reserved_1                 :  4;
        unsigned int ip_rst_utility_adb_slv_n   :  1;
        unsigned int ip_rst_utility_adb_mst_n   :  1;
        unsigned int ip_rst_pp_adb_slv_n        :  1;
        unsigned int ip_rst_pp_adb_mst_n        :  1;
        unsigned int ip_rst_cpu_gic_dbg_n       :  1;
        unsigned int ip_rst_axistream_adb_dsu_n :  1;
        unsigned int ip_rst_axistream_adb_gic_n :  1;
        unsigned int ip_rst_cpu_lbmnt_n         :  1;
        unsigned int reserved_2                 :  1;
        unsigned int ip_rst_debug_atb_cpu_n     :  1;
        unsigned int ip_rst_debug_atb_dsu_n     :  1;
        unsigned int ip_rst_scandump_n          :  1;
        unsigned int ip_rst_cpub_cluster_didt_n :  1;
        unsigned int ip_rst_cpum_cluster_didt_n :  1;
        unsigned int ip_rst_cpul_cluster_didt_n :  1;
        unsigned int ip_rst_dsu_cluster_didt_n  :  1;
        unsigned int reserved_3                 :  5;
    } reg;
} cpu_subchip_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_dsu_n           :  1;
        unsigned int ip_rst_cpu_dbg_n           :  1;
        unsigned int ip_rst_cpu_pcsm_n          :  1;
        unsigned int ip_rst_cpu_piprot_n        :  1;
        unsigned int reserved_0                 :  1;
        unsigned int ip_rst_cpu_gic_n           :  1;
        unsigned int ip_rst_cpu_gpc_n           :  1;
        unsigned int reserved_1                 :  4;
        unsigned int ip_rst_utility_adb_slv_n   :  1;
        unsigned int ip_rst_utility_adb_mst_n   :  1;
        unsigned int ip_rst_pp_adb_slv_n        :  1;
        unsigned int ip_rst_pp_adb_mst_n        :  1;
        unsigned int ip_rst_cpu_gic_dbg_n       :  1;
        unsigned int ip_rst_axistream_adb_dsu_n :  1;
        unsigned int ip_rst_axistream_adb_gic_n :  1;
        unsigned int ip_rst_cpu_lbmnt_n         :  1;
        unsigned int reserved_2                 :  1;
        unsigned int ip_rst_debug_atb_cpu_n     :  1;
        unsigned int ip_rst_debug_atb_dsu_n     :  1;
        unsigned int ip_rst_scandump_n          :  1;
        unsigned int ip_rst_cpub_cluster_didt_n :  1;
        unsigned int ip_rst_cpum_cluster_didt_n :  1;
        unsigned int ip_rst_cpul_cluster_didt_n :  1;
        unsigned int ip_rst_dsu_cluster_didt_n  :  1;
        unsigned int reserved_3                 :  5;
    } reg;
} cpu_subchip_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_cpu_gic         :  1;
        unsigned int div_clk_cpu_gic           :  6;
        unsigned int reserved_0                :  1;
        unsigned int sc_gt_clk_cpu_cluster_gic :  1;
        unsigned int div_clk_cpu_cluster_gic   :  6;
        unsigned int reserved_1                :  1;
        unsigned int _bm_                      : 16;
    } reg;
} cpu_subchip_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_debug_atb_dsu :  1;
        unsigned int div_clk_debug_atb_dsu   :  6;
        unsigned int reserved_0              :  1;
        unsigned int sc_gt_clk_cpu_ppu       :  1;
        unsigned int div_clk_cpu_ppu         :  6;
        unsigned int reserved_1              :  1;
        unsigned int _bm_                    : 16;
    } reg;
} cpu_subchip_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_cpu_periph :  1;
        unsigned int div_clk_cpu_periph   :  6;
        unsigned int reserved_0           :  1;
        unsigned int sc_gt_clk_cpu_lbmnt  :  1;
        unsigned int div_clk_cpu_lbmnt    :  6;
        unsigned int reserved_1           :  1;
        unsigned int _bm_                 : 16;
    } reg;
} cpu_subchip_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_cpu_gpc  :  1;
        unsigned int div_clk_cpu_gpc    :  6;
        unsigned int reserved_0         :  1;
        unsigned int sc_gt_clk_scandump :  1;
        unsigned int div_clk_scandump   :  2;
        unsigned int reserved_1         :  5;
        unsigned int _bm_               : 16;
    } reg;
} cpu_subchip_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_cpu_gic         :  1;
        unsigned int sel_clk_cpu_cluster_gic :  1;
        unsigned int reserved_0              : 14;
        unsigned int _bm_                    : 16;
    } reg;
} cpu_subchip_crg_clksel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_cpu_gic         :  1;
        unsigned int reserved_0                   :  2;
        unsigned int div_done_clk_cpu_cluster_gic :  1;
        unsigned int reserved_1                   :  2;
        unsigned int div_done_clk_debug_atb_dsu   :  1;
        unsigned int div_done_clk_cpu_ppu         :  1;
        unsigned int div_done_clk_cpu_periph      :  1;
        unsigned int div_done_clk_cpu_lbmnt       :  1;
        unsigned int div_done_clk_cpu_gpc         :  1;
        unsigned int div_done_clk_scandump        :  1;
        unsigned int reserved_2                   : 20;
    } reg;
} cpu_subchip_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_cpu_gic         :  2;
        unsigned int sw_ack_clk_cpu_cluster_gic :  2;
        unsigned int reserved_0                 : 28;
    } reg;
} cpu_subchip_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                           :  2;
        unsigned int clkrst_flag_dsu_func_apb_bypass      :  1;
        unsigned int clkrst_flag_pcsm_wrap_bypass         :  1;
        unsigned int clkrst_flag_func2scan_ctrl_bypass    :  1;
        unsigned int clkrst_flag_cpu_lbmnt_bypass         :  1;
        unsigned int clkrst_flag_dsu_cluster_didt_bypass  :  1;
        unsigned int clkrst_flag_cpul_cluster_didt_bypass :  1;
        unsigned int clkrst_flag_cpum_cluster_didt_bypass :  1;
        unsigned int clkrst_flag_cpub_cluster_didt_bypass :  1;
        unsigned int reserved_1                           : 22;
    } reg;
} cpu_subchip_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_dsu_scandump_lbmnt_bypass       :  1;
        unsigned int gt_auto_dsu_scandump_ppu_bypass         :  1;
        unsigned int gt_auto_dsu_scandump_atb_dsu_bypass     :  1;
        unsigned int gt_auto_dsu_scandump_periph_bypass      :  1;
        unsigned int gt_auto_dsu_scandump_cluster_gic_bypass :  1;
        unsigned int gt_auto_dsu_scandump_peri_bypass        :  1;
        unsigned int gt_auto_dsu_scandump_dbg_apb_bypass     :  1;
        unsigned int reserved_0                              : 25;
    } reg;
} cpu_subchip_crg_perictrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_subchip_crg_reg_rsv_in : 32;
    } reg;
} cpu_subchip_crg_rsv_in_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_subchip_crg_reg_rsv_out : 32;
    } reg;
} cpu_subchip_crg_rsv_out_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tatl : 32;
    } reg;
} cpu_subchip_crg_version_tail_t;

#endif
