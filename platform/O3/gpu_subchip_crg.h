/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for gpu_subchip_crg
 *
 */

#ifndef __GPU_SUBCHIP_CRG_REGIF_H__
#define __GPU_SUBCHIP_CRG_REGIF_H__

#define GPU_SUBCHIP_CRG_CLKGT0_SET                  0x0000
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_CUB_CFG_SHIFT                      0
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_PROCM_SHIFT                        1
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_HPM_SHIFT                          2
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_DEOC_SHIFT                         3
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_DPM_WRAP_SHIFT                     4
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_PCLK_GPU_PERFMON_SHIFT                     7
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_SUBCHIP_CTRL_SHIFT                 8
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_DVS_MEM_SHIFT                      9
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_PDVFS_CORE_NE_SHIFT                10
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_PDVFS_TOP_SHIFT                    11
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_DPM_DPP_SHIFT                      15
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_DEOC_DPP_SHIFT                     16
#define GPU_SUBCHIP_CRG_CLKGT0_SET_GT_CLK_GPU_CUB_DATA_SHIFT                     17
#define GPU_SUBCHIP_CRG_CLKGT0_CLR                  0x0004
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_CUB_CFG_SHIFT                      0
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_PROCM_SHIFT                        1
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_HPM_SHIFT                          2
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_DEOC_SHIFT                         3
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_DPM_WRAP_SHIFT                     4
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_PCLK_GPU_PERFMON_SHIFT                     7
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_SUBCHIP_CTRL_SHIFT                 8
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_DVS_MEM_SHIFT                      9
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_PDVFS_CORE_NE_SHIFT                10
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_PDVFS_TOP_SHIFT                    11
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_DPM_DPP_SHIFT                      15
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_DEOC_DPP_SHIFT                     16
#define GPU_SUBCHIP_CRG_CLKGT0_CLR_GT_CLK_GPU_CUB_DATA_SHIFT                     17
#define GPU_SUBCHIP_CRG_CLKGT0_READ                 0x0008
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_CUB_CFG_SHIFT                     0
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_CUB_CFG_MASK                      0x00000001
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PROCM_SHIFT                       1
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PROCM_MASK                        0x00000002
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_HPM_SHIFT                         2
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_HPM_MASK                          0x00000004
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DEOC_SHIFT                        3
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DEOC_MASK                         0x00000008
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DPM_WRAP_SHIFT                    4
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DPM_WRAP_MASK                     0x00000010
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_GPU_PERFMON_SHIFT                    7
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_PCLK_GPU_PERFMON_MASK                     0x00000080
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_SUBCHIP_CTRL_SHIFT                8
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_SUBCHIP_CTRL_MASK                 0x00000100
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DVS_MEM_SHIFT                     9
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DVS_MEM_MASK                      0x00000200
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PDVFS_CORE_NE_SHIFT               10
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PDVFS_CORE_NE_MASK                0x00000400
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PDVFS_TOP_SHIFT                   11
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_PDVFS_TOP_MASK                    0x00000800
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DPM_DPP_SHIFT                     15
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DPM_DPP_MASK                      0x00008000
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DEOC_DPP_SHIFT                    16
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_DEOC_DPP_MASK                     0x00010000
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_CUB_DATA_SHIFT                    17
#define GPU_SUBCHIP_CRG_CLKGT0_READ_GT_CLK_GPU_CUB_DATA_MASK                     0x00020000
#define GPU_SUBCHIP_CRG_CLKST0                      0x000c
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_CUB_CFG_SHIFT                          0
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_CUB_CFG_MASK                           0x00000001
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PROCM_SHIFT                            1
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PROCM_MASK                             0x00000002
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_HPM_SHIFT                              2
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_HPM_MASK                               0x00000004
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DEOC_SHIFT                             3
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DEOC_MASK                              0x00000008
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DPM_WRAP_SHIFT                         4
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DPM_WRAP_MASK                          0x00000010
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_SUBCHIP_DEBUG_BLOCK_PCMP_SHIFT         5
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_SUBCHIP_DEBUG_BLOCK_PCMP_MASK          0x00000020
#define GPU_SUBCHIP_CRG_CLKST0_ST_PCLK_GPU_PERFMON_SHIFT                         7
#define GPU_SUBCHIP_CRG_CLKST0_ST_PCLK_GPU_PERFMON_MASK                          0x00000080
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_SUBCHIP_CTRL_SHIFT                     8
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_SUBCHIP_CTRL_MASK                      0x00000100
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DVS_MEM_SHIFT                          9
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DVS_MEM_MASK                           0x00000200
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PDVFS_CORE_NE_SHIFT                    10
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PDVFS_CORE_NE_MASK                     0x00000400
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PDVFS_TOP_SHIFT                        11
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_PDVFS_TOP_MASK                         0x00000800
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DPM_DPP_SHIFT                          15
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DPM_DPP_MASK                           0x00008000
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DEOC_DPP_SHIFT                         16
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_DEOC_DPP_MASK                          0x00010000
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_CUB_DATA_SHIFT                         17
#define GPU_SUBCHIP_CRG_CLKST0_ST_CLK_GPU_CUB_DATA_MASK                          0x00020000
#define GPU_SUBCHIP_CRG_RST0_SET                    0x0010
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_PROCM_N_SHIFT                        0
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_HPM_N_SHIFT                          1
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_CUB_N_SHIFT                          2
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_DEOC_N_SHIFT                         3
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_DPM_WRAP_N_SHIFT                     4
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_SUBCHIP_CTRL_N_SHIFT                 5
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_DVS_MEM_N_SHIFT                      7
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_PDVFS_CORE_NE_N_SHIFT                8
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_PDVFS_TOP_N_SHIFT                    9
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_DEOC_DPP_N_SHIFT                     12
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_DPM_DPP_N_SHIFT                      13
#define GPU_SUBCHIP_CRG_RST0_SET_IP_RST_GPU_SUBSYS_DEBUG_BLOCK_N_SHIFT           14
#define GPU_SUBCHIP_CRG_RST0_CLR                    0x0014
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_PROCM_N_SHIFT                        0
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_HPM_N_SHIFT                          1
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_CUB_N_SHIFT                          2
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_DEOC_N_SHIFT                         3
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_DPM_WRAP_N_SHIFT                     4
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_SUBCHIP_CTRL_N_SHIFT                 5
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_DVS_MEM_N_SHIFT                      7
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_PDVFS_CORE_NE_N_SHIFT                8
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_PDVFS_TOP_N_SHIFT                    9
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_DEOC_DPP_N_SHIFT                     12
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_DPM_DPP_N_SHIFT                      13
#define GPU_SUBCHIP_CRG_RST0_CLR_IP_RST_GPU_SUBSYS_DEBUG_BLOCK_N_SHIFT           14
#define GPU_SUBCHIP_CRG_RST0_READ                   0x0018
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PROCM_N_SHIFT                       0
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PROCM_N_MASK                        0x00000001
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_HPM_N_SHIFT                         1
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_HPM_N_MASK                          0x00000002
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_CUB_N_SHIFT                         2
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_CUB_N_MASK                          0x00000004
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DEOC_N_SHIFT                        3
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DEOC_N_MASK                         0x00000008
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DPM_WRAP_N_SHIFT                    4
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DPM_WRAP_N_MASK                     0x00000010
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_SUBCHIP_CTRL_N_SHIFT                5
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_SUBCHIP_CTRL_N_MASK                 0x00000020
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DVS_MEM_N_SHIFT                     7
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DVS_MEM_N_MASK                      0x00000080
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PDVFS_CORE_NE_N_SHIFT               8
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PDVFS_CORE_NE_N_MASK                0x00000100
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PDVFS_TOP_N_SHIFT                   9
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_PDVFS_TOP_N_MASK                    0x00000200
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DEOC_DPP_N_SHIFT                    12
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DEOC_DPP_N_MASK                     0x00001000
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DPM_DPP_N_SHIFT                     13
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_DPM_DPP_N_MASK                      0x00002000
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_SUBSYS_DEBUG_BLOCK_N_SHIFT          14
#define GPU_SUBCHIP_CRG_RST0_READ_IP_RST_GPU_SUBSYS_DEBUG_BLOCK_N_MASK           0x00004000
#define GPU_SUBCHIP_CRG_CLKGT1_SET                  0x0020
#define GPU_SUBCHIP_CRG_CLKGT1_SET_GT_ACLK_GPU_MAGNI_ASYNC_SLV_SHIFT             0
#define GPU_SUBCHIP_CRG_CLKGT1_SET_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_SHIFT       1
#define GPU_SUBCHIP_CRG_CLKGT1_SET_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_SHIFT      3
#define GPU_SUBCHIP_CRG_CLKGT1_CLR                  0x0024
#define GPU_SUBCHIP_CRG_CLKGT1_CLR_GT_ACLK_GPU_MAGNI_ASYNC_SLV_SHIFT             0
#define GPU_SUBCHIP_CRG_CLKGT1_CLR_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_SHIFT       1
#define GPU_SUBCHIP_CRG_CLKGT1_CLR_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_SHIFT      3
#define GPU_SUBCHIP_CRG_CLKGT1_READ                 0x0028
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_ACLK_GPU_MAGNI_ASYNC_SLV_SHIFT            0
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_ACLK_GPU_MAGNI_ASYNC_SLV_MASK             0x00000001
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_SHIFT      1
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_MASK       0x00000002
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_SHIFT     3
#define GPU_SUBCHIP_CRG_CLKGT1_READ_GT_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_MASK      0x00000008
#define GPU_SUBCHIP_CRG_CLKST1                      0x002c
#define GPU_SUBCHIP_CRG_CLKST1_ST_ACLK_GPU_MAGNI_ASYNC_SLV_SHIFT                 0
#define GPU_SUBCHIP_CRG_CLKST1_ST_ACLK_GPU_MAGNI_ASYNC_SLV_MASK                  0x00000001
#define GPU_SUBCHIP_CRG_CLKST1_ST_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_SHIFT           1
#define GPU_SUBCHIP_CRG_CLKST1_ST_CLK_GPU_SUBSYS_DEBUG_BLOCK_ATB_MASK            0x00000002
#define GPU_SUBCHIP_CRG_CLKST1_ST_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_SHIFT          3
#define GPU_SUBCHIP_CRG_CLKST1_ST_CLK_GPU_SUBSYS_DEBUG_BLOCK_PCMP_MASK           0x00000008
#define GPU_SUBCHIP_CRG_CLKDIV0                     0x0030
#define GPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_GPU_DPM_SHIFT                          0
#define GPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_GPU_DPM_MASK                           0x00000001
#define GPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_GPU_DPM_SHIFT                            1
#define GPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_GPU_DPM_MASK                             0x0000007e
#define GPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_GPU_HPM_SHIFT                          8
#define GPU_SUBCHIP_CRG_CLKDIV0_SC_GT_CLK_GPU_HPM_MASK                           0x00000100
#define GPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_GPU_HPM_SHIFT                            9
#define GPU_SUBCHIP_CRG_CLKDIV0_DIV_CLK_GPU_HPM_MASK                             0x00007e00
#define GPU_SUBCHIP_CRG_PERISTAT0                   0x0034
#define GPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_GPU_DPM_DIV_SHIFT                 0
#define GPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_GPU_DPM_DIV_MASK                  0x00000001
#define GPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_GPU_HPM_DIV_SHIFT                 1
#define GPU_SUBCHIP_CRG_PERISTAT0_DIV_DONE_CLK_GPU_HPM_DIV_MASK                  0x00000002
#define GPU_SUBCHIP_CRG_PERICTRL0                   0x0040
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SUBSYS_DEBUG_BLOCK_BYPASS_SHIFT 1
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SUBSYS_DEBUG_BLOCK_BYPASS_MASK  0x00000002
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SMMU_WRAP_BYPASS_SHIFT         3
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SMMU_WRAP_BYPASS_MASK          0x00000008
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_CUB_WRAP_BYPASS_SHIFT          4
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_CUB_WRAP_BYPASS_MASK           0x00000010
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DVS_MEM_BYPASS_SHIFT           5
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DVS_MEM_BYPASS_MASK            0x00000020
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_PDVFS_CORE_NE_BYPASS_SHIFT     6
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_PDVFS_CORE_NE_BYPASS_MASK      0x00000040
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_PDVFS_TOP_BYPASS_SHIFT         7
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_PDVFS_TOP_BYPASS_MASK          0x00000080
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DEOC_BYPASS_SHIFT              8
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DEOC_BYPASS_MASK               0x00000100
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DPM_WRAP_BYPASS_SHIFT          9
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_DPM_WRAP_BYPASS_MASK           0x00000200
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SUBCHIP_CTRL_BYPASS_SHIFT      10
#define GPU_SUBCHIP_CRG_PERICTRL0_CLKRST_FLAG_GPU_SUBCHIP_CTRL_BYPASS_MASK       0x00000400
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0                 0x0050
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_SMMU_BYPASS_SHIFT              0
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_SMMU_BYPASS_MASK               0x00000001
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_PERF_BYPASS_SHIFT              1
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_PERF_BYPASS_MASK               0x00000002
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_ADB_SLV_BYPASS_SHIFT           2
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_ADB_SLV_BYPASS_MASK            0x00000004
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_ADB_MST_BYPASS_SHIFT           3
#define GPU_SUBCHIP_CRG_AUTOFSCTRL0_IDLE_FLAG_GPU_ADB_MST_BYPASS_MASK            0x00000008
#define GPU_SUBCHIP_CRG_PERISTAT1                   0x0054
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_SMMU_SHIFT                       0
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_SMMU_MASK                        0x00000001
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_PERF_SHIFT                       1
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_PERF_MASK                        0x00000002
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_ADB_SLV_SHIFT                    2
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_ADB_SLV_MASK                     0x00000004
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_ADB_MST_SHIFT                    3
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU_ADB_MST_MASK                     0x00000008
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU2PERI_CUB_SHIFT                   16
#define GPU_SUBCHIP_CRG_PERISTAT1_IDLE_FLAG_GPU2PERI_CUB_MASK                    0x00010000
#define GPU_SUBCHIP_CRG_RSV_IN                      0x3ff4
#define GPU_SUBCHIP_CRG_RSV_OUT                     0x3ff8
#define GPU_SUBCHIP_CRG_VERSION_TAIL                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_gpu_cub_cfg       :  1;
        unsigned int gt_clk_gpu_procm         :  1;
        unsigned int gt_clk_gpu_hpm           :  1;
        unsigned int gt_clk_gpu_deoc          :  1;
        unsigned int gt_clk_gpu_dpm_wrap      :  1;
        unsigned int reserved_0               :  2;
        unsigned int gt_pclk_gpu_perfmon      :  1;
        unsigned int gt_clk_gpu_subchip_ctrl  :  1;
        unsigned int gt_clk_gpu_dvs_mem       :  1;
        unsigned int gt_clk_gpu_pdvfs_core_ne :  1;
        unsigned int gt_clk_gpu_pdvfs_top     :  1;
        unsigned int reserved_1               :  3;
        unsigned int gt_clk_gpu_dpm_dpp       :  1;
        unsigned int gt_clk_gpu_deoc_dpp      :  1;
        unsigned int gt_clk_gpu_cub_data      :  1;
        unsigned int reserved_2               : 14;
    } reg;
} gpu_subchip_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_gpu_cub_cfg       :  1;
        unsigned int gt_clk_gpu_procm         :  1;
        unsigned int gt_clk_gpu_hpm           :  1;
        unsigned int gt_clk_gpu_deoc          :  1;
        unsigned int gt_clk_gpu_dpm_wrap      :  1;
        unsigned int reserved_0               :  2;
        unsigned int gt_pclk_gpu_perfmon      :  1;
        unsigned int gt_clk_gpu_subchip_ctrl  :  1;
        unsigned int gt_clk_gpu_dvs_mem       :  1;
        unsigned int gt_clk_gpu_pdvfs_core_ne :  1;
        unsigned int gt_clk_gpu_pdvfs_top     :  1;
        unsigned int reserved_1               :  3;
        unsigned int gt_clk_gpu_dpm_dpp       :  1;
        unsigned int gt_clk_gpu_deoc_dpp      :  1;
        unsigned int gt_clk_gpu_cub_data      :  1;
        unsigned int reserved_2               : 14;
    } reg;
} gpu_subchip_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_gpu_cub_cfg       :  1;
        unsigned int gt_clk_gpu_procm         :  1;
        unsigned int gt_clk_gpu_hpm           :  1;
        unsigned int gt_clk_gpu_deoc          :  1;
        unsigned int gt_clk_gpu_dpm_wrap      :  1;
        unsigned int reserved_0               :  2;
        unsigned int gt_pclk_gpu_perfmon      :  1;
        unsigned int gt_clk_gpu_subchip_ctrl  :  1;
        unsigned int gt_clk_gpu_dvs_mem       :  1;
        unsigned int gt_clk_gpu_pdvfs_core_ne :  1;
        unsigned int gt_clk_gpu_pdvfs_top     :  1;
        unsigned int reserved_1               :  3;
        unsigned int gt_clk_gpu_dpm_dpp       :  1;
        unsigned int gt_clk_gpu_deoc_dpp      :  1;
        unsigned int gt_clk_gpu_cub_data      :  1;
        unsigned int reserved_2               : 14;
    } reg;
} gpu_subchip_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_gpu_cub_cfg                  :  1;
        unsigned int st_clk_gpu_procm                    :  1;
        unsigned int st_clk_gpu_hpm                      :  1;
        unsigned int st_clk_gpu_deoc                     :  1;
        unsigned int st_clk_gpu_dpm_wrap                 :  1;
        unsigned int st_clk_gpu_subchip_debug_block_pcmp :  1;
        unsigned int reserved_0                          :  1;
        unsigned int st_pclk_gpu_perfmon                 :  1;
        unsigned int st_clk_gpu_subchip_ctrl             :  1;
        unsigned int st_clk_gpu_dvs_mem                  :  1;
        unsigned int st_clk_gpu_pdvfs_core_ne            :  1;
        unsigned int st_clk_gpu_pdvfs_top                :  1;
        unsigned int reserved_1                          :  3;
        unsigned int st_clk_gpu_dpm_dpp                  :  1;
        unsigned int st_clk_gpu_deoc_dpp                 :  1;
        unsigned int st_clk_gpu_cub_data                 :  1;
        unsigned int reserved_2                          : 14;
    } reg;
} gpu_subchip_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_gpu_procm_n              :  1;
        unsigned int ip_rst_gpu_hpm_n                :  1;
        unsigned int ip_rst_gpu_cub_n                :  1;
        unsigned int ip_rst_gpu_deoc_n               :  1;
        unsigned int ip_rst_gpu_dpm_wrap_n           :  1;
        unsigned int ip_rst_gpu_subchip_ctrl_n       :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_gpu_dvs_mem_n            :  1;
        unsigned int ip_rst_gpu_pdvfs_core_ne_n      :  1;
        unsigned int ip_rst_gpu_pdvfs_top_n          :  1;
        unsigned int reserved_1                      :  2;
        unsigned int ip_rst_gpu_deoc_dpp_n           :  1;
        unsigned int ip_rst_gpu_dpm_dpp_n            :  1;
        unsigned int ip_rst_gpu_subsys_debug_block_n :  1;
        unsigned int reserved_2                      : 17;
    } reg;
} gpu_subchip_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_gpu_procm_n              :  1;
        unsigned int ip_rst_gpu_hpm_n                :  1;
        unsigned int ip_rst_gpu_cub_n                :  1;
        unsigned int ip_rst_gpu_deoc_n               :  1;
        unsigned int ip_rst_gpu_dpm_wrap_n           :  1;
        unsigned int ip_rst_gpu_subchip_ctrl_n       :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_gpu_dvs_mem_n            :  1;
        unsigned int ip_rst_gpu_pdvfs_core_ne_n      :  1;
        unsigned int ip_rst_gpu_pdvfs_top_n          :  1;
        unsigned int reserved_1                      :  2;
        unsigned int ip_rst_gpu_deoc_dpp_n           :  1;
        unsigned int ip_rst_gpu_dpm_dpp_n            :  1;
        unsigned int ip_rst_gpu_subsys_debug_block_n :  1;
        unsigned int reserved_2                      : 17;
    } reg;
} gpu_subchip_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_gpu_procm_n              :  1;
        unsigned int ip_rst_gpu_hpm_n                :  1;
        unsigned int ip_rst_gpu_cub_n                :  1;
        unsigned int ip_rst_gpu_deoc_n               :  1;
        unsigned int ip_rst_gpu_dpm_wrap_n           :  1;
        unsigned int ip_rst_gpu_subchip_ctrl_n       :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_gpu_dvs_mem_n            :  1;
        unsigned int ip_rst_gpu_pdvfs_core_ne_n      :  1;
        unsigned int ip_rst_gpu_pdvfs_top_n          :  1;
        unsigned int reserved_1                      :  2;
        unsigned int ip_rst_gpu_deoc_dpp_n           :  1;
        unsigned int ip_rst_gpu_dpm_dpp_n            :  1;
        unsigned int ip_rst_gpu_subsys_debug_block_n :  1;
        unsigned int reserved_2                      : 17;
    } reg;
} gpu_subchip_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_gpu_magni_async_slv        :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_atb  :  1;
        unsigned int reserved_0                         :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_pcmp :  1;
        unsigned int reserved_1                         : 28;
    } reg;
} gpu_subchip_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_gpu_magni_async_slv        :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_atb  :  1;
        unsigned int reserved_0                         :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_pcmp :  1;
        unsigned int reserved_1                         : 28;
    } reg;
} gpu_subchip_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_aclk_gpu_magni_async_slv        :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_atb  :  1;
        unsigned int reserved_0                         :  1;
        unsigned int gt_clk_gpu_subsys_debug_block_pcmp :  1;
        unsigned int reserved_1                         : 28;
    } reg;
} gpu_subchip_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_aclk_gpu_magni_async_slv        :  1;
        unsigned int st_clk_gpu_subsys_debug_block_atb  :  1;
        unsigned int reserved_0                         :  1;
        unsigned int st_clk_gpu_subsys_debug_block_pcmp :  1;
        unsigned int reserved_1                         : 28;
    } reg;
} gpu_subchip_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_gpu_dpm :  1;
        unsigned int div_clk_gpu_dpm   :  6;
        unsigned int reserved_0        :  1;
        unsigned int sc_gt_clk_gpu_hpm :  1;
        unsigned int div_clk_gpu_hpm   :  6;
        unsigned int reserved_1        :  1;
        unsigned int _bm_              : 16;
    } reg;
} gpu_subchip_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_gpu_dpm_div :  1;
        unsigned int div_done_clk_gpu_hpm_div :  1;
        unsigned int reserved_0               : 30;
    } reg;
} gpu_subchip_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                                :  1;
        unsigned int clkrst_flag_gpu_subsys_debug_block_bypass :  1;
        unsigned int reserved_1                                :  1;
        unsigned int clkrst_flag_gpu_smmu_wrap_bypass          :  1;
        unsigned int clkrst_flag_gpu_cub_wrap_bypass           :  1;
        unsigned int clkrst_flag_gpu_dvs_mem_bypass            :  1;
        unsigned int clkrst_flag_gpu_pdvfs_core_ne_bypass      :  1;
        unsigned int clkrst_flag_gpu_pdvfs_top_bypass          :  1;
        unsigned int clkrst_flag_gpu_deoc_bypass               :  1;
        unsigned int clkrst_flag_gpu_dpm_wrap_bypass           :  1;
        unsigned int clkrst_flag_gpu_subchip_ctrl_bypass       :  1;
        unsigned int reserved_2                                : 21;
    } reg;
} gpu_subchip_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_gpu_smmu_bypass    :  1;
        unsigned int idle_flag_gpu_perf_bypass    :  1;
        unsigned int idle_flag_gpu_adb_slv_bypass :  1;
        unsigned int idle_flag_gpu_adb_mst_bypass :  1;
        unsigned int reserved_0                   : 28;
    } reg;
} gpu_subchip_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_gpu_smmu     :  1;
        unsigned int idle_flag_gpu_perf     :  1;
        unsigned int idle_flag_gpu_adb_slv  :  1;
        unsigned int idle_flag_gpu_adb_mst  :  1;
        unsigned int reserved_0             : 12;
        unsigned int idle_flag_gpu2peri_cub :  1;
        unsigned int reserved_1             : 15;
    } reg;
} gpu_subchip_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_subchip_crg_reg_rsv_in : 32;
    } reg;
} gpu_subchip_crg_rsv_in_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_subchip_crg_reg_rsv_out : 32;
    } reg;
} gpu_subchip_crg_rsv_out_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tatl : 32;
    } reg;
} gpu_subchip_crg_version_tail_t;

#endif
