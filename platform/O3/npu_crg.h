/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_crg
 *
 */

#ifndef __NPU_CRG_REGIF_H__
#define __NPU_CRG_REGIF_H__

#define NC_PLL_LOCK_STATE          0x0130
#define NC_PLL_LOCK_STATE_PLL_LOCK_STATE_VDSP_SHIFT                           0
#define NC_PLL_LOCK_STATE_PLL_LOCK_STATE_VDSP_MASK                            0x00000001
#define NC_PLL_LOCK_STATE_PLL_LOCK_VDSP_SHIFT                                 1
#define NC_PLL_LOCK_STATE_PLL_LOCK_VDSP_MASK                                  0x00000002
#define NC_PLL_LOCK_STATE_PLL_LOCK_STATE_CORE_SHIFT                           2
#define NC_PLL_LOCK_STATE_PLL_LOCK_STATE_CORE_MASK                            0x00000004
#define NC_PLL_LOCK_STATE_PLL_LOCK_CORE_SHIFT                                 3
#define NC_PLL_LOCK_STATE_PLL_LOCK_CORE_MASK                                  0x00000008
#define NC_PLL_INTR_MASK           0x0150
#define NC_PLL_INTR_MASK_INTR_MASK_VOTE_EN_ERR_VDSP_SHIFT                     0
#define NC_PLL_INTR_MASK_INTR_MASK_VOTE_EN_ERR_VDSP_MASK                      0x00000001
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_UNLOCK_VDSP_SHIFT                      1
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_UNLOCK_VDSP_MASK                       0x00000002
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_INI_ERR_VDSP_SHIFT                     2
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_INI_ERR_VDSP_MASK                      0x00000004
#define NC_PLL_INTR_MASK_INTR_MASK_VOTE_EN_ERR_CORE_SHIFT                     3
#define NC_PLL_INTR_MASK_INTR_MASK_VOTE_EN_ERR_CORE_MASK                      0x00000008
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_UNLOCK_CORE_SHIFT                      4
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_UNLOCK_CORE_MASK                       0x00000010
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_INI_ERR_CORE_SHIFT                     5
#define NC_PLL_INTR_MASK_INTR_MASK_PLL_INI_ERR_CORE_MASK                      0x00000020
#define NC_PLL_INTR_CLEAR          0x0154
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_VOTE_EN_ERR_VDSP_SHIFT                   0
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_VOTE_EN_ERR_VDSP_MASK                    0x00000001
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_UNLOCK_VDSP_SHIFT                    1
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_UNLOCK_VDSP_MASK                     0x00000002
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_INI_ERR_VDSP_SHIFT                   2
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_INI_ERR_VDSP_MASK                    0x00000004
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_VOTE_EN_ERR_CORE_SHIFT                   3
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_VOTE_EN_ERR_CORE_MASK                    0x00000008
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_UNLOCK_CORE_SHIFT                    4
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_UNLOCK_CORE_MASK                     0x00000010
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_INI_ERR_CORE_SHIFT                   5
#define NC_PLL_INTR_CLEAR_INTR_CLEAR_PLL_INI_ERR_CORE_MASK                    0x00000020
#define NC_PLL_INTR_STATUS         0x0158
#define NC_PLL_INTR_STATUS_INTR_VOTE_EN_ERR_STATUS_VDSP_SHIFT                 0
#define NC_PLL_INTR_STATUS_INTR_VOTE_EN_ERR_STATUS_VDSP_MASK                  0x00000001
#define NC_PLL_INTR_STATUS_INTR_PLL_UNLOCK_STATUS_VDSP_SHIFT                  1
#define NC_PLL_INTR_STATUS_INTR_PLL_UNLOCK_STATUS_VDSP_MASK                   0x00000002
#define NC_PLL_INTR_STATUS_INTR_PLL_INI_ERR_STATUS_VDSP_SHIFT                 2
#define NC_PLL_INTR_STATUS_INTR_PLL_INI_ERR_STATUS_VDSP_MASK                  0x00000004
#define NC_PLL_INTR_STATUS_INTR_VOTE_EN_ERR_STATUS_CORE_SHIFT                 3
#define NC_PLL_INTR_STATUS_INTR_VOTE_EN_ERR_STATUS_CORE_MASK                  0x00000008
#define NC_PLL_INTR_STATUS_INTR_PLL_UNLOCK_STATUS_CORE_SHIFT                  4
#define NC_PLL_INTR_STATUS_INTR_PLL_UNLOCK_STATUS_CORE_MASK                   0x00000010
#define NC_PLL_INTR_STATUS_INTR_PLL_INI_ERR_STATUS_CORE_SHIFT                 5
#define NC_PLL_INTR_STATUS_INTR_PLL_INI_ERR_STATUS_CORE_MASK                  0x00000020
#define NC_PLL_INTR_STATUS_MASK    0x015c
#define NC_PLL_INTR_STATUS_MASK_INTR_VOTE_EN_ERR_STATUS_MSK_VDSP_SHIFT        0
#define NC_PLL_INTR_STATUS_MASK_INTR_VOTE_EN_ERR_STATUS_MSK_VDSP_MASK         0x00000001
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_UNLOCK_STATUS_MSK_VDSP_SHIFT         1
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_UNLOCK_STATUS_MSK_VDSP_MASK          0x00000002
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_INI_ERR_STATUS_MSK_VDSP_SHIFT        2
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_INI_ERR_STATUS_MSK_VDSP_MASK         0x00000004
#define NC_PLL_INTR_STATUS_MASK_INTR_VOTE_EN_ERR_STATUS_MSK_CORE_SHIFT        3
#define NC_PLL_INTR_STATUS_MASK_INTR_VOTE_EN_ERR_STATUS_MSK_CORE_MASK         0x00000008
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_UNLOCK_STATUS_MSK_CORE_SHIFT         4
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_UNLOCK_STATUS_MSK_CORE_MASK          0x00000010
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_INI_ERR_STATUS_MSK_CORE_SHIFT        5
#define NC_PLL_INTR_STATUS_MASK_INTR_PLL_INI_ERR_STATUS_MSK_CORE_MASK         0x00000020
#define NC_CLKGT0_SET              0x3000
#define NC_CLKGT0_SET_GT_PCLK_NPU_SBI_SHIFT                                   0
#define NC_CLKGT0_SET_GT_CLK_NPU_SBI_SHIFT                                    1
#define NC_CLKGT0_SET_GT_PCLK_NPU_DMMU_SHIFT                                  2
#define NC_CLKGT0_SET_GT_CLK_NPU_DMMU_SHIFT                                   3
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG7_SHIFT                                  4
#define NC_CLKGT0_SET_GT_CLK_NPU_TBU7_SHIFT                                   5
#define NC_CLKGT0_SET_GT_CLK_NPU_TBU6_SHIFT                                   7
#define NC_CLKGT0_SET_GT_CLK_NPU_TBU5_SHIFT                                   9
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG4_SHIFT                                  10
#define NC_CLKGT0_SET_GT_CLK_NPU_TBU4_SHIFT                                   11
#define NC_CLKGT0_SET_GT_PCLK_NPU_TCU_SHIFT                                   12
#define NC_CLKGT0_SET_GT_CLK_NPU_TCU_SHIFT                                    13
#define NC_CLKGT0_SET_GT_CLK_NPU_NOC_DATA_SHIFT                               14
#define NC_CLKGT0_SET_GT_CLK_NPU_VDSP_ATB_M_SHIFT                             15
#define NC_CLKGT0_SET_GT_PCLK_NPU_VDSP_DBG_S_SHIFT                            16
#define NC_CLKGT0_SET_GT_ACLK_NPU_VDSP_SHIFT                                  17
#define NC_CLKGT0_SET_GT_PCLK_NPU_VDSP_SHIFT                                  18
#define NC_CLKGT0_SET_GT_CLK_NPU_VDSP_CORE_SHIFT                              19
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG3_SHIFT                                  20
#define NC_CLKGT0_SET_GT_CLK_NPU_BELL_TCU_SHIFT                               21
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG2_SHIFT                                  22
#define NC_CLKGT0_SET_GT_CLK_NPU_SMMU_CTRL_SHIFT                              23
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG1_SHIFT                                  24
#define NC_CLKGT0_SET_GT_CLK_NPU_MAIN_CUB_BUS_SHIFT                           25
#define NC_CLKGT0_SET_GT_PCLK_NPU_STG0_SHIFT                                  26
#define NC_CLKGT0_SET_GT_CLK_NPU_TBU0123_SHIFT                                27
#define NC_CLKGT0_SET_GT_PCLK_NPU_CUB_BUS_SHIFT                               28
#define NC_CLKGT0_SET_GT_CLK_NPU_CUB_BUS_SHIFT                                29
#define NC_CLKGT0_SET_GT_CLK_NPU_SMMU_CFG_SHIFT                               30
#define NC_CLKGT0_SET_GT_PCLK_NPU_TPC5_SHIFT                                  31
#define NC_CLKGT0_CLR              0x3004
#define NC_CLKGT0_CLR_GT_PCLK_NPU_SBI_SHIFT                                   0
#define NC_CLKGT0_CLR_GT_CLK_NPU_SBI_SHIFT                                    1
#define NC_CLKGT0_CLR_GT_PCLK_NPU_DMMU_SHIFT                                  2
#define NC_CLKGT0_CLR_GT_CLK_NPU_DMMU_SHIFT                                   3
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG7_SHIFT                                  4
#define NC_CLKGT0_CLR_GT_CLK_NPU_TBU7_SHIFT                                   5
#define NC_CLKGT0_CLR_GT_CLK_NPU_TBU6_SHIFT                                   7
#define NC_CLKGT0_CLR_GT_CLK_NPU_TBU5_SHIFT                                   9
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG4_SHIFT                                  10
#define NC_CLKGT0_CLR_GT_CLK_NPU_TBU4_SHIFT                                   11
#define NC_CLKGT0_CLR_GT_PCLK_NPU_TCU_SHIFT                                   12
#define NC_CLKGT0_CLR_GT_CLK_NPU_TCU_SHIFT                                    13
#define NC_CLKGT0_CLR_GT_CLK_NPU_NOC_DATA_SHIFT                               14
#define NC_CLKGT0_CLR_GT_CLK_NPU_VDSP_ATB_M_SHIFT                             15
#define NC_CLKGT0_CLR_GT_PCLK_NPU_VDSP_DBG_S_SHIFT                            16
#define NC_CLKGT0_CLR_GT_ACLK_NPU_VDSP_SHIFT                                  17
#define NC_CLKGT0_CLR_GT_PCLK_NPU_VDSP_SHIFT                                  18
#define NC_CLKGT0_CLR_GT_CLK_NPU_VDSP_CORE_SHIFT                              19
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG3_SHIFT                                  20
#define NC_CLKGT0_CLR_GT_CLK_NPU_BELL_TCU_SHIFT                               21
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG2_SHIFT                                  22
#define NC_CLKGT0_CLR_GT_CLK_NPU_SMMU_CTRL_SHIFT                              23
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG1_SHIFT                                  24
#define NC_CLKGT0_CLR_GT_CLK_NPU_MAIN_CUB_BUS_SHIFT                           25
#define NC_CLKGT0_CLR_GT_PCLK_NPU_STG0_SHIFT                                  26
#define NC_CLKGT0_CLR_GT_CLK_NPU_TBU0123_SHIFT                                27
#define NC_CLKGT0_CLR_GT_PCLK_NPU_CUB_BUS_SHIFT                               28
#define NC_CLKGT0_CLR_GT_CLK_NPU_CUB_BUS_SHIFT                                29
#define NC_CLKGT0_CLR_GT_CLK_NPU_SMMU_CFG_SHIFT                               30
#define NC_CLKGT0_CLR_GT_PCLK_NPU_TPC5_SHIFT                                  31
#define NC_CLKGT0_READ             0x3008
#define NC_CLKGT0_READ_GT_PCLK_NPU_SBI_SHIFT                                  0
#define NC_CLKGT0_READ_GT_PCLK_NPU_SBI_MASK                                   0x00000001
#define NC_CLKGT0_READ_GT_CLK_NPU_SBI_SHIFT                                   1
#define NC_CLKGT0_READ_GT_CLK_NPU_SBI_MASK                                    0x00000002
#define NC_CLKGT0_READ_GT_PCLK_NPU_DMMU_SHIFT                                 2
#define NC_CLKGT0_READ_GT_PCLK_NPU_DMMU_MASK                                  0x00000004
#define NC_CLKGT0_READ_GT_CLK_NPU_DMMU_SHIFT                                  3
#define NC_CLKGT0_READ_GT_CLK_NPU_DMMU_MASK                                   0x00000008
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG7_SHIFT                                 4
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG7_MASK                                  0x00000010
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU7_SHIFT                                  5
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU7_MASK                                   0x00000020
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU6_SHIFT                                  7
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU6_MASK                                   0x00000080
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU5_SHIFT                                  9
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU5_MASK                                   0x00000200
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG4_SHIFT                                 10
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG4_MASK                                  0x00000400
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU4_SHIFT                                  11
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU4_MASK                                   0x00000800
#define NC_CLKGT0_READ_GT_PCLK_NPU_TCU_SHIFT                                  12
#define NC_CLKGT0_READ_GT_PCLK_NPU_TCU_MASK                                   0x00001000
#define NC_CLKGT0_READ_GT_CLK_NPU_TCU_SHIFT                                   13
#define NC_CLKGT0_READ_GT_CLK_NPU_TCU_MASK                                    0x00002000
#define NC_CLKGT0_READ_GT_CLK_NPU_NOC_DATA_SHIFT                              14
#define NC_CLKGT0_READ_GT_CLK_NPU_NOC_DATA_MASK                               0x00004000
#define NC_CLKGT0_READ_GT_CLK_NPU_VDSP_ATB_M_SHIFT                            15
#define NC_CLKGT0_READ_GT_CLK_NPU_VDSP_ATB_M_MASK                             0x00008000
#define NC_CLKGT0_READ_GT_PCLK_NPU_VDSP_DBG_S_SHIFT                           16
#define NC_CLKGT0_READ_GT_PCLK_NPU_VDSP_DBG_S_MASK                            0x00010000
#define NC_CLKGT0_READ_GT_ACLK_NPU_VDSP_SHIFT                                 17
#define NC_CLKGT0_READ_GT_ACLK_NPU_VDSP_MASK                                  0x00020000
#define NC_CLKGT0_READ_GT_PCLK_NPU_VDSP_SHIFT                                 18
#define NC_CLKGT0_READ_GT_PCLK_NPU_VDSP_MASK                                  0x00040000
#define NC_CLKGT0_READ_GT_CLK_NPU_VDSP_CORE_SHIFT                             19
#define NC_CLKGT0_READ_GT_CLK_NPU_VDSP_CORE_MASK                              0x00080000
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG3_SHIFT                                 20
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG3_MASK                                  0x00100000
#define NC_CLKGT0_READ_GT_CLK_NPU_BELL_TCU_SHIFT                              21
#define NC_CLKGT0_READ_GT_CLK_NPU_BELL_TCU_MASK                               0x00200000
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG2_SHIFT                                 22
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG2_MASK                                  0x00400000
#define NC_CLKGT0_READ_GT_CLK_NPU_SMMU_CTRL_SHIFT                             23
#define NC_CLKGT0_READ_GT_CLK_NPU_SMMU_CTRL_MASK                              0x00800000
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG1_SHIFT                                 24
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG1_MASK                                  0x01000000
#define NC_CLKGT0_READ_GT_CLK_NPU_MAIN_CUB_BUS_SHIFT                          25
#define NC_CLKGT0_READ_GT_CLK_NPU_MAIN_CUB_BUS_MASK                           0x02000000
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG0_SHIFT                                 26
#define NC_CLKGT0_READ_GT_PCLK_NPU_STG0_MASK                                  0x04000000
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU0123_SHIFT                               27
#define NC_CLKGT0_READ_GT_CLK_NPU_TBU0123_MASK                                0x08000000
#define NC_CLKGT0_READ_GT_PCLK_NPU_CUB_BUS_SHIFT                              28
#define NC_CLKGT0_READ_GT_PCLK_NPU_CUB_BUS_MASK                               0x10000000
#define NC_CLKGT0_READ_GT_CLK_NPU_CUB_BUS_SHIFT                               29
#define NC_CLKGT0_READ_GT_CLK_NPU_CUB_BUS_MASK                                0x20000000
#define NC_CLKGT0_READ_GT_CLK_NPU_SMMU_CFG_SHIFT                              30
#define NC_CLKGT0_READ_GT_CLK_NPU_SMMU_CFG_MASK                               0x40000000
#define NC_CLKGT0_READ_GT_PCLK_NPU_TPC5_SHIFT                                 31
#define NC_CLKGT0_READ_GT_PCLK_NPU_TPC5_MASK                                  0x80000000
#define NC_CLKST0                  0x300c
#define NC_CLKST0_ST_PCLK_NPU_SBI_SHIFT                                       0
#define NC_CLKST0_ST_PCLK_NPU_SBI_MASK                                        0x00000001
#define NC_CLKST0_ST_CLK_NPU_SBI_SHIFT                                        1
#define NC_CLKST0_ST_CLK_NPU_SBI_MASK                                         0x00000002
#define NC_CLKST0_ST_PCLK_NPU_DMMU_SHIFT                                      2
#define NC_CLKST0_ST_PCLK_NPU_DMMU_MASK                                       0x00000004
#define NC_CLKST0_ST_CLK_NPU_DMMU_SHIFT                                       3
#define NC_CLKST0_ST_CLK_NPU_DMMU_MASK                                        0x00000008
#define NC_CLKST0_ST_PCLK_NPU_STG7_SHIFT                                      4
#define NC_CLKST0_ST_PCLK_NPU_STG7_MASK                                       0x00000010
#define NC_CLKST0_ST_CLK_NPU_TBU7_SHIFT                                       5
#define NC_CLKST0_ST_CLK_NPU_TBU7_MASK                                        0x00000020
#define NC_CLKST0_ST_CLK_NPU_TBU6_SHIFT                                       7
#define NC_CLKST0_ST_CLK_NPU_TBU6_MASK                                        0x00000080
#define NC_CLKST0_ST_CLK_NPU_TBU5_SHIFT                                       9
#define NC_CLKST0_ST_CLK_NPU_TBU5_MASK                                        0x00000200
#define NC_CLKST0_ST_PCLK_NPU_STG4_SHIFT                                      10
#define NC_CLKST0_ST_PCLK_NPU_STG4_MASK                                       0x00000400
#define NC_CLKST0_ST_CLK_NPU_TBU4_SHIFT                                       11
#define NC_CLKST0_ST_CLK_NPU_TBU4_MASK                                        0x00000800
#define NC_CLKST0_ST_PCLK_NPU_TCU_SHIFT                                       12
#define NC_CLKST0_ST_PCLK_NPU_TCU_MASK                                        0x00001000
#define NC_CLKST0_ST_CLK_NPU_TCU_SHIFT                                        13
#define NC_CLKST0_ST_CLK_NPU_TCU_MASK                                         0x00002000
#define NC_CLKST0_ST_CLK_NPU_NOC_DATA_SHIFT                                   14
#define NC_CLKST0_ST_CLK_NPU_NOC_DATA_MASK                                    0x00004000
#define NC_CLKST0_ST_CLK_NPU_VDSP_ATB_M_SHIFT                                 15
#define NC_CLKST0_ST_CLK_NPU_VDSP_ATB_M_MASK                                  0x00008000
#define NC_CLKST0_ST_PCLK_NPU_VDSP_DBG_S_SHIFT                                16
#define NC_CLKST0_ST_PCLK_NPU_VDSP_DBG_S_MASK                                 0x00010000
#define NC_CLKST0_ST_ACLK_NPU_VDSP_SHIFT                                      17
#define NC_CLKST0_ST_ACLK_NPU_VDSP_MASK                                       0x00020000
#define NC_CLKST0_ST_PCLK_NPU_VDSP_SHIFT                                      18
#define NC_CLKST0_ST_PCLK_NPU_VDSP_MASK                                       0x00040000
#define NC_CLKST0_ST_CLK_NPU_VDSP_CORE_SHIFT                                  19
#define NC_CLKST0_ST_CLK_NPU_VDSP_CORE_MASK                                   0x00080000
#define NC_CLKST0_ST_PCLK_NPU_STG3_SHIFT                                      20
#define NC_CLKST0_ST_PCLK_NPU_STG3_MASK                                       0x00100000
#define NC_CLKST0_ST_CLK_NPU_BELL_TCU_SHIFT                                   21
#define NC_CLKST0_ST_CLK_NPU_BELL_TCU_MASK                                    0x00200000
#define NC_CLKST0_ST_PCLK_NPU_STG2_SHIFT                                      22
#define NC_CLKST0_ST_PCLK_NPU_STG2_MASK                                       0x00400000
#define NC_CLKST0_ST_CLK_NPU_SMMU_CTRL_SHIFT                                  23
#define NC_CLKST0_ST_CLK_NPU_SMMU_CTRL_MASK                                   0x00800000
#define NC_CLKST0_ST_PCLK_NPU_STG1_SHIFT                                      24
#define NC_CLKST0_ST_PCLK_NPU_STG1_MASK                                       0x01000000
#define NC_CLKST0_ST_CLK_NPU_MAIN_CUB_BUS_SHIFT                               25
#define NC_CLKST0_ST_CLK_NPU_MAIN_CUB_BUS_MASK                                0x02000000
#define NC_CLKST0_ST_PCLK_NPU_STG0_SHIFT                                      26
#define NC_CLKST0_ST_PCLK_NPU_STG0_MASK                                       0x04000000
#define NC_CLKST0_ST_CLK_NPU_TBU0123_SHIFT                                    27
#define NC_CLKST0_ST_CLK_NPU_TBU0123_MASK                                     0x08000000
#define NC_CLKST0_ST_PCLK_NPU_CUB_BUS_SHIFT                                   28
#define NC_CLKST0_ST_PCLK_NPU_CUB_BUS_MASK                                    0x10000000
#define NC_CLKST0_ST_CLK_NPU_CUB_BUS_SHIFT                                    29
#define NC_CLKST0_ST_CLK_NPU_CUB_BUS_MASK                                     0x20000000
#define NC_CLKST0_ST_CLK_NPU_SMMU_CFG_SHIFT                                   30
#define NC_CLKST0_ST_CLK_NPU_SMMU_CFG_MASK                                    0x40000000
#define NC_CLKST0_ST_PCLK_NPU_TPC5_SHIFT                                      31
#define NC_CLKST0_ST_PCLK_NPU_TPC5_MASK                                       0x80000000
#define NC_CLKGT1_SET              0x3010
#define NC_CLKGT1_SET_GT_CLK_NPU_PROCM_SHIFT                                  0
#define NC_CLKGT1_SET_GT_CLK_NPU_HPM3_SHIFT                                   1
#define NC_CLKGT1_SET_GT_CLK_NPU_HPM2_SHIFT                                   2
#define NC_CLKGT1_SET_GT_CLK_NPU_HPM1_SHIFT                                   3
#define NC_CLKGT1_SET_GT_CLK_NPU_HPM0_SHIFT                                   4
#define NC_CLKGT1_SET_GT_CLK_NPU_SUBSYS_ATB_SHIFT                             5
#define NC_CLKGT1_SET_GT_CLK_NPU_CORE_DAP_SHIFT                               6
#define NC_CLKGT1_SET_GT_PCLK_NPU_MISC_SHIFT                                  7
#define NC_CLKGT1_SET_GT_PCLK_NPU_DEBUG_MISC_SHIFT                            8
#define NC_CLKGT1_SET_GT_PCLK_NPU_TPC4_SHIFT                                  10
#define NC_CLKGT1_SET_GT_PCLK_NPU_TPC3_SHIFT                                  11
#define NC_CLKGT1_SET_GT_PCLK_NPU_TPC2_SHIFT                                  12
#define NC_CLKGT1_SET_GT_PCLK_NPU_TPC1_SHIFT                                  13
#define NC_CLKGT1_SET_GT_PCLK_NPU_TPC0_SHIFT                                  14
#define NC_CLKGT1_SET_GT_CLK_NPU_VDSP_FW_SHIFT                                15
#define NC_CLKGT1_SET_GT_PCLK_NPU_SYS_CTRL_S_SHIFT                            16
#define NC_CLKGT1_SET_GT_PCLK_NPU_SYS_CTRL_NS_SHIFT                           17
#define NC_CLKGT1_SET_GT_PCLK_NPU_S_IPCM_SHIFT                                18
#define NC_CLKGT1_SET_GT_PCLK_NPU_NS_IPCM1_SHIFT                              19
#define NC_CLKGT1_SET_GT_PCLK_NPU_NS_IPCM0_SHIFT                              20
#define NC_CLKGT1_SET_GT_PCLK_NPU_STE4_SHIFT                                  21
#define NC_CLKGT1_SET_GT_PCLK_NPU_STE3_SHIFT                                  22
#define NC_CLKGT1_SET_GT_PCLK_NPU_STE2_SHIFT                                  23
#define NC_CLKGT1_SET_GT_PCLK_NPU_STE1_SHIFT                                  24
#define NC_CLKGT1_SET_GT_PCLK_NPU_STE0_SHIFT                                  25
#define NC_CLKGT1_SET_GT_CLK_SOFT_CORE_VDCS_SHIFT                             26
#define NC_CLKGT1_SET_GT_CLK_SOFT_VDSP_VDCS_SHIFT                             27
#define NC_CLKGT1_CLR              0x3014
#define NC_CLKGT1_CLR_GT_CLK_NPU_PROCM_SHIFT                                  0
#define NC_CLKGT1_CLR_GT_CLK_NPU_HPM3_SHIFT                                   1
#define NC_CLKGT1_CLR_GT_CLK_NPU_HPM2_SHIFT                                   2
#define NC_CLKGT1_CLR_GT_CLK_NPU_HPM1_SHIFT                                   3
#define NC_CLKGT1_CLR_GT_CLK_NPU_HPM0_SHIFT                                   4
#define NC_CLKGT1_CLR_GT_CLK_NPU_SUBSYS_ATB_SHIFT                             5
#define NC_CLKGT1_CLR_GT_CLK_NPU_CORE_DAP_SHIFT                               6
#define NC_CLKGT1_CLR_GT_PCLK_NPU_MISC_SHIFT                                  7
#define NC_CLKGT1_CLR_GT_PCLK_NPU_DEBUG_MISC_SHIFT                            8
#define NC_CLKGT1_CLR_GT_PCLK_NPU_TPC4_SHIFT                                  10
#define NC_CLKGT1_CLR_GT_PCLK_NPU_TPC3_SHIFT                                  11
#define NC_CLKGT1_CLR_GT_PCLK_NPU_TPC2_SHIFT                                  12
#define NC_CLKGT1_CLR_GT_PCLK_NPU_TPC1_SHIFT                                  13
#define NC_CLKGT1_CLR_GT_PCLK_NPU_TPC0_SHIFT                                  14
#define NC_CLKGT1_CLR_GT_CLK_NPU_VDSP_FW_SHIFT                                15
#define NC_CLKGT1_CLR_GT_PCLK_NPU_SYS_CTRL_S_SHIFT                            16
#define NC_CLKGT1_CLR_GT_PCLK_NPU_SYS_CTRL_NS_SHIFT                           17
#define NC_CLKGT1_CLR_GT_PCLK_NPU_S_IPCM_SHIFT                                18
#define NC_CLKGT1_CLR_GT_PCLK_NPU_NS_IPCM1_SHIFT                              19
#define NC_CLKGT1_CLR_GT_PCLK_NPU_NS_IPCM0_SHIFT                              20
#define NC_CLKGT1_CLR_GT_PCLK_NPU_STE4_SHIFT                                  21
#define NC_CLKGT1_CLR_GT_PCLK_NPU_STE3_SHIFT                                  22
#define NC_CLKGT1_CLR_GT_PCLK_NPU_STE2_SHIFT                                  23
#define NC_CLKGT1_CLR_GT_PCLK_NPU_STE1_SHIFT                                  24
#define NC_CLKGT1_CLR_GT_PCLK_NPU_STE0_SHIFT                                  25
#define NC_CLKGT1_CLR_GT_CLK_SOFT_CORE_VDCS_SHIFT                             26
#define NC_CLKGT1_CLR_GT_CLK_SOFT_VDSP_VDCS_SHIFT                             27
#define NC_CLKGT1_READ             0x3018
#define NC_CLKGT1_READ_GT_CLK_NPU_PROCM_SHIFT                                 0
#define NC_CLKGT1_READ_GT_CLK_NPU_PROCM_MASK                                  0x00000001
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM3_SHIFT                                  1
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM3_MASK                                   0x00000002
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM2_SHIFT                                  2
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM2_MASK                                   0x00000004
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM1_SHIFT                                  3
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM1_MASK                                   0x00000008
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM0_SHIFT                                  4
#define NC_CLKGT1_READ_GT_CLK_NPU_HPM0_MASK                                   0x00000010
#define NC_CLKGT1_READ_GT_CLK_NPU_SUBSYS_ATB_SHIFT                            5
#define NC_CLKGT1_READ_GT_CLK_NPU_SUBSYS_ATB_MASK                             0x00000020
#define NC_CLKGT1_READ_GT_CLK_NPU_CORE_DAP_SHIFT                              6
#define NC_CLKGT1_READ_GT_CLK_NPU_CORE_DAP_MASK                               0x00000040
#define NC_CLKGT1_READ_GT_PCLK_NPU_MISC_SHIFT                                 7
#define NC_CLKGT1_READ_GT_PCLK_NPU_MISC_MASK                                  0x00000080
#define NC_CLKGT1_READ_GT_PCLK_NPU_DEBUG_MISC_SHIFT                           8
#define NC_CLKGT1_READ_GT_PCLK_NPU_DEBUG_MISC_MASK                            0x00000100
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC4_SHIFT                                 10
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC4_MASK                                  0x00000400
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC3_SHIFT                                 11
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC3_MASK                                  0x00000800
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC2_SHIFT                                 12
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC2_MASK                                  0x00001000
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC1_SHIFT                                 13
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC1_MASK                                  0x00002000
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC0_SHIFT                                 14
#define NC_CLKGT1_READ_GT_PCLK_NPU_TPC0_MASK                                  0x00004000
#define NC_CLKGT1_READ_GT_CLK_NPU_VDSP_FW_SHIFT                               15
#define NC_CLKGT1_READ_GT_CLK_NPU_VDSP_FW_MASK                                0x00008000
#define NC_CLKGT1_READ_GT_PCLK_NPU_SYS_CTRL_S_SHIFT                           16
#define NC_CLKGT1_READ_GT_PCLK_NPU_SYS_CTRL_S_MASK                            0x00010000
#define NC_CLKGT1_READ_GT_PCLK_NPU_SYS_CTRL_NS_SHIFT                          17
#define NC_CLKGT1_READ_GT_PCLK_NPU_SYS_CTRL_NS_MASK                           0x00020000
#define NC_CLKGT1_READ_GT_PCLK_NPU_S_IPCM_SHIFT                               18
#define NC_CLKGT1_READ_GT_PCLK_NPU_S_IPCM_MASK                                0x00040000
#define NC_CLKGT1_READ_GT_PCLK_NPU_NS_IPCM1_SHIFT                             19
#define NC_CLKGT1_READ_GT_PCLK_NPU_NS_IPCM1_MASK                              0x00080000
#define NC_CLKGT1_READ_GT_PCLK_NPU_NS_IPCM0_SHIFT                             20
#define NC_CLKGT1_READ_GT_PCLK_NPU_NS_IPCM0_MASK                              0x00100000
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE4_SHIFT                                 21
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE4_MASK                                  0x00200000
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE3_SHIFT                                 22
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE3_MASK                                  0x00400000
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE2_SHIFT                                 23
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE2_MASK                                  0x00800000
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE1_SHIFT                                 24
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE1_MASK                                  0x01000000
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE0_SHIFT                                 25
#define NC_CLKGT1_READ_GT_PCLK_NPU_STE0_MASK                                  0x02000000
#define NC_CLKGT1_READ_GT_CLK_SOFT_CORE_VDCS_SHIFT                            26
#define NC_CLKGT1_READ_GT_CLK_SOFT_CORE_VDCS_MASK                             0x04000000
#define NC_CLKGT1_READ_GT_CLK_SOFT_VDSP_VDCS_SHIFT                            27
#define NC_CLKGT1_READ_GT_CLK_SOFT_VDSP_VDCS_MASK                             0x08000000
#define NC_CLKST1                  0x301c
#define NC_CLKST1_ST_CLK_NPU_PROCM_SHIFT                                      0
#define NC_CLKST1_ST_CLK_NPU_PROCM_MASK                                       0x00000001
#define NC_CLKST1_ST_CLK_NPU_HPM3_SHIFT                                       1
#define NC_CLKST1_ST_CLK_NPU_HPM3_MASK                                        0x00000002
#define NC_CLKST1_ST_CLK_NPU_HPM2_SHIFT                                       2
#define NC_CLKST1_ST_CLK_NPU_HPM2_MASK                                        0x00000004
#define NC_CLKST1_ST_CLK_NPU_HPM1_SHIFT                                       3
#define NC_CLKST1_ST_CLK_NPU_HPM1_MASK                                        0x00000008
#define NC_CLKST1_ST_CLK_NPU_HPM0_SHIFT                                       4
#define NC_CLKST1_ST_CLK_NPU_HPM0_MASK                                        0x00000010
#define NC_CLKST1_ST_CLK_NPU_SUBSYS_ATB_SHIFT                                 5
#define NC_CLKST1_ST_CLK_NPU_SUBSYS_ATB_MASK                                  0x00000020
#define NC_CLKST1_ST_CLK_NPU_CORE_DAP_SHIFT                                   6
#define NC_CLKST1_ST_CLK_NPU_CORE_DAP_MASK                                    0x00000040
#define NC_CLKST1_ST_PCLK_NPU_MISC_SHIFT                                      7
#define NC_CLKST1_ST_PCLK_NPU_MISC_MASK                                       0x00000080
#define NC_CLKST1_ST_PCLK_NPU_DEBUG_MISC_SHIFT                                8
#define NC_CLKST1_ST_PCLK_NPU_DEBUG_MISC_MASK                                 0x00000100
#define NC_CLKST1_ST_PCLK_NPU_TPC4_SHIFT                                      10
#define NC_CLKST1_ST_PCLK_NPU_TPC4_MASK                                       0x00000400
#define NC_CLKST1_ST_PCLK_NPU_TPC3_SHIFT                                      11
#define NC_CLKST1_ST_PCLK_NPU_TPC3_MASK                                       0x00000800
#define NC_CLKST1_ST_PCLK_NPU_TPC2_SHIFT                                      12
#define NC_CLKST1_ST_PCLK_NPU_TPC2_MASK                                       0x00001000
#define NC_CLKST1_ST_PCLK_NPU_TPC1_SHIFT                                      13
#define NC_CLKST1_ST_PCLK_NPU_TPC1_MASK                                       0x00002000
#define NC_CLKST1_ST_PCLK_NPU_TPC0_SHIFT                                      14
#define NC_CLKST1_ST_PCLK_NPU_TPC0_MASK                                       0x00004000
#define NC_CLKST1_ST_CLK_NPU_VDSP_FW_SHIFT                                    15
#define NC_CLKST1_ST_CLK_NPU_VDSP_FW_MASK                                     0x00008000
#define NC_CLKST1_ST_PCLK_NPU_SYS_CTRL_S_SHIFT                                16
#define NC_CLKST1_ST_PCLK_NPU_SYS_CTRL_S_MASK                                 0x00010000
#define NC_CLKST1_ST_PCLK_NPU_SYS_CTRL_NS_SHIFT                               17
#define NC_CLKST1_ST_PCLK_NPU_SYS_CTRL_NS_MASK                                0x00020000
#define NC_CLKST1_ST_PCLK_NPU_S_IPCM_SHIFT                                    18
#define NC_CLKST1_ST_PCLK_NPU_S_IPCM_MASK                                     0x00040000
#define NC_CLKST1_ST_PCLK_NPU_NS_IPCM1_SHIFT                                  19
#define NC_CLKST1_ST_PCLK_NPU_NS_IPCM1_MASK                                   0x00080000
#define NC_CLKST1_ST_PCLK_NPU_NS_IPCM0_SHIFT                                  20
#define NC_CLKST1_ST_PCLK_NPU_NS_IPCM0_MASK                                   0x00100000
#define NC_CLKST1_ST_PCLK_NPU_STE4_SHIFT                                      21
#define NC_CLKST1_ST_PCLK_NPU_STE4_MASK                                       0x00200000
#define NC_CLKST1_ST_PCLK_NPU_STE3_SHIFT                                      22
#define NC_CLKST1_ST_PCLK_NPU_STE3_MASK                                       0x00400000
#define NC_CLKST1_ST_PCLK_NPU_STE2_SHIFT                                      23
#define NC_CLKST1_ST_PCLK_NPU_STE2_MASK                                       0x00800000
#define NC_CLKST1_ST_PCLK_NPU_STE1_SHIFT                                      24
#define NC_CLKST1_ST_PCLK_NPU_STE1_MASK                                       0x01000000
#define NC_CLKST1_ST_PCLK_NPU_STE0_SHIFT                                      25
#define NC_CLKST1_ST_PCLK_NPU_STE0_MASK                                       0x02000000
#define NC_CLKGT2_SET              0x3020
#define NC_CLKGT2_SET_GT_CLK_VDSP_PLL_LOGIC_SHIFT                             0
#define NC_CLKGT2_SET_GT_CLK_CORE_PLL_LOGIC_SHIFT                             1
#define NC_CLKGT2_SET_GT_PCLK_NPU_DPM_SHIFT                                   2
#define NC_CLKGT2_SET_GT_CLK_NPU_DPM_SHIFT                                    3
#define NC_CLKGT2_SET_GT_CLK_NPU_DPM_DPP_SHIFT                                4
#define NC_CLKGT2_SET_GT_PCLK_NPU_PERF_SHIFT                                  5
#define NC_CLKGT2_SET_GT_PCLK_NPU_WTD1_SHIFT                                  6
#define NC_CLKGT2_SET_GT_PCLK_NPU_WTD0_SHIFT                                  7
#define NC_CLKGT2_SET_GT_CLK_NPU_WTD1_SHIFT                                   8
#define NC_CLKGT2_SET_GT_CLK_NPU_WTD0_SHIFT                                   9
#define NC_CLKGT2_SET_GT_PCLK_NPU_TIMER_SHIFT                                 10
#define NC_CLKGT2_SET_GT_CLK_NPU_TIMER1_SHIFT                                 11
#define NC_CLKGT2_SET_GT_CLK_NPU_TIMER0_SHIFT                                 12
#define NC_CLKGT2_SET_GT_PCLK_NPU_UART1_SHIFT                                 13
#define NC_CLKGT2_SET_GT_CLK_NPU_UART1_SHIFT                                  14
#define NC_CLKGT2_SET_GT_PCLK_NPU_UART0_SHIFT                                 15
#define NC_CLKGT2_SET_GT_CLK_NPU_UART0_SHIFT                                  16
#define NC_CLKGT2_SET_GT_CLK_SYS2BELL_CTRL_SHIFT                              17
#define NC_CLKGT2_SET_GT_CLK_SYS2BELL_BUS_SHIFT                               18
#define NC_CLKGT2_SET_GT_PCLK_SYS2BELL_SHIFT                                  19
#define NC_CLKGT2_SET_GT_ACLK_SYS2BELL_SHIFT                                  20
#define NC_CLKGT2_CLR              0x3024
#define NC_CLKGT2_CLR_GT_CLK_VDSP_PLL_LOGIC_SHIFT                             0
#define NC_CLKGT2_CLR_GT_CLK_CORE_PLL_LOGIC_SHIFT                             1
#define NC_CLKGT2_CLR_GT_PCLK_NPU_DPM_SHIFT                                   2
#define NC_CLKGT2_CLR_GT_CLK_NPU_DPM_SHIFT                                    3
#define NC_CLKGT2_CLR_GT_CLK_NPU_DPM_DPP_SHIFT                                4
#define NC_CLKGT2_CLR_GT_PCLK_NPU_PERF_SHIFT                                  5
#define NC_CLKGT2_CLR_GT_PCLK_NPU_WTD1_SHIFT                                  6
#define NC_CLKGT2_CLR_GT_PCLK_NPU_WTD0_SHIFT                                  7
#define NC_CLKGT2_CLR_GT_CLK_NPU_WTD1_SHIFT                                   8
#define NC_CLKGT2_CLR_GT_CLK_NPU_WTD0_SHIFT                                   9
#define NC_CLKGT2_CLR_GT_PCLK_NPU_TIMER_SHIFT                                 10
#define NC_CLKGT2_CLR_GT_CLK_NPU_TIMER1_SHIFT                                 11
#define NC_CLKGT2_CLR_GT_CLK_NPU_TIMER0_SHIFT                                 12
#define NC_CLKGT2_CLR_GT_PCLK_NPU_UART1_SHIFT                                 13
#define NC_CLKGT2_CLR_GT_CLK_NPU_UART1_SHIFT                                  14
#define NC_CLKGT2_CLR_GT_PCLK_NPU_UART0_SHIFT                                 15
#define NC_CLKGT2_CLR_GT_CLK_NPU_UART0_SHIFT                                  16
#define NC_CLKGT2_CLR_GT_CLK_SYS2BELL_CTRL_SHIFT                              17
#define NC_CLKGT2_CLR_GT_CLK_SYS2BELL_BUS_SHIFT                               18
#define NC_CLKGT2_CLR_GT_PCLK_SYS2BELL_SHIFT                                  19
#define NC_CLKGT2_CLR_GT_ACLK_SYS2BELL_SHIFT                                  20
#define NC_CLKGT2_READ             0x3028
#define NC_CLKGT2_READ_GT_CLK_VDSP_PLL_LOGIC_SHIFT                            0
#define NC_CLKGT2_READ_GT_CLK_VDSP_PLL_LOGIC_MASK                             0x00000001
#define NC_CLKGT2_READ_GT_CLK_CORE_PLL_LOGIC_SHIFT                            1
#define NC_CLKGT2_READ_GT_CLK_CORE_PLL_LOGIC_MASK                             0x00000002
#define NC_CLKGT2_READ_GT_PCLK_NPU_DPM_SHIFT                                  2
#define NC_CLKGT2_READ_GT_PCLK_NPU_DPM_MASK                                   0x00000004
#define NC_CLKGT2_READ_GT_CLK_NPU_DPM_SHIFT                                   3
#define NC_CLKGT2_READ_GT_CLK_NPU_DPM_MASK                                    0x00000008
#define NC_CLKGT2_READ_GT_CLK_NPU_DPM_DPP_SHIFT                               4
#define NC_CLKGT2_READ_GT_CLK_NPU_DPM_DPP_MASK                                0x00000010
#define NC_CLKGT2_READ_GT_PCLK_NPU_PERF_SHIFT                                 5
#define NC_CLKGT2_READ_GT_PCLK_NPU_PERF_MASK                                  0x00000020
#define NC_CLKGT2_READ_GT_PCLK_NPU_WTD1_SHIFT                                 6
#define NC_CLKGT2_READ_GT_PCLK_NPU_WTD1_MASK                                  0x00000040
#define NC_CLKGT2_READ_GT_PCLK_NPU_WTD0_SHIFT                                 7
#define NC_CLKGT2_READ_GT_PCLK_NPU_WTD0_MASK                                  0x00000080
#define NC_CLKGT2_READ_GT_CLK_NPU_WTD1_SHIFT                                  8
#define NC_CLKGT2_READ_GT_CLK_NPU_WTD1_MASK                                   0x00000100
#define NC_CLKGT2_READ_GT_CLK_NPU_WTD0_SHIFT                                  9
#define NC_CLKGT2_READ_GT_CLK_NPU_WTD0_MASK                                   0x00000200
#define NC_CLKGT2_READ_GT_PCLK_NPU_TIMER_SHIFT                                10
#define NC_CLKGT2_READ_GT_PCLK_NPU_TIMER_MASK                                 0x00000400
#define NC_CLKGT2_READ_GT_CLK_NPU_TIMER1_SHIFT                                11
#define NC_CLKGT2_READ_GT_CLK_NPU_TIMER1_MASK                                 0x00000800
#define NC_CLKGT2_READ_GT_CLK_NPU_TIMER0_SHIFT                                12
#define NC_CLKGT2_READ_GT_CLK_NPU_TIMER0_MASK                                 0x00001000
#define NC_CLKGT2_READ_GT_PCLK_NPU_UART1_SHIFT                                13
#define NC_CLKGT2_READ_GT_PCLK_NPU_UART1_MASK                                 0x00002000
#define NC_CLKGT2_READ_GT_CLK_NPU_UART1_SHIFT                                 14
#define NC_CLKGT2_READ_GT_CLK_NPU_UART1_MASK                                  0x00004000
#define NC_CLKGT2_READ_GT_PCLK_NPU_UART0_SHIFT                                15
#define NC_CLKGT2_READ_GT_PCLK_NPU_UART0_MASK                                 0x00008000
#define NC_CLKGT2_READ_GT_CLK_NPU_UART0_SHIFT                                 16
#define NC_CLKGT2_READ_GT_CLK_NPU_UART0_MASK                                  0x00010000
#define NC_CLKGT2_READ_GT_CLK_SYS2BELL_CTRL_SHIFT                             17
#define NC_CLKGT2_READ_GT_CLK_SYS2BELL_CTRL_MASK                              0x00020000
#define NC_CLKGT2_READ_GT_CLK_SYS2BELL_BUS_SHIFT                              18
#define NC_CLKGT2_READ_GT_CLK_SYS2BELL_BUS_MASK                               0x00040000
#define NC_CLKGT2_READ_GT_PCLK_SYS2BELL_SHIFT                                 19
#define NC_CLKGT2_READ_GT_PCLK_SYS2BELL_MASK                                  0x00080000
#define NC_CLKGT2_READ_GT_ACLK_SYS2BELL_SHIFT                                 20
#define NC_CLKGT2_READ_GT_ACLK_SYS2BELL_MASK                                  0x00100000
#define NC_CLKST2                  0x302c
#define NC_CLKST2_ST_CLK_VDSP_PLL_LOGIC_SHIFT                                 0
#define NC_CLKST2_ST_CLK_VDSP_PLL_LOGIC_MASK                                  0x00000001
#define NC_CLKST2_ST_CLK_CORE_PLL_LOGIC_SHIFT                                 1
#define NC_CLKST2_ST_CLK_CORE_PLL_LOGIC_MASK                                  0x00000002
#define NC_CLKST2_ST_PCLK_NPU_DPM_SHIFT                                       2
#define NC_CLKST2_ST_PCLK_NPU_DPM_MASK                                        0x00000004
#define NC_CLKST2_ST_CLK_NPU_DPM_SHIFT                                        3
#define NC_CLKST2_ST_CLK_NPU_DPM_MASK                                         0x00000008
#define NC_CLKST2_ST_CLK_NPU_DPM_DPP_SHIFT                                    4
#define NC_CLKST2_ST_CLK_NPU_DPM_DPP_MASK                                     0x00000010
#define NC_CLKST2_ST_PCLK_NPU_PERF_SHIFT                                      5
#define NC_CLKST2_ST_PCLK_NPU_PERF_MASK                                       0x00000020
#define NC_CLKST2_ST_PCLK_NPU_WTD1_SHIFT                                      6
#define NC_CLKST2_ST_PCLK_NPU_WTD1_MASK                                       0x00000040
#define NC_CLKST2_ST_PCLK_NPU_WTD0_SHIFT                                      7
#define NC_CLKST2_ST_PCLK_NPU_WTD0_MASK                                       0x00000080
#define NC_CLKST2_ST_CLK_NPU_WTD1_SHIFT                                       8
#define NC_CLKST2_ST_CLK_NPU_WTD1_MASK                                        0x00000100
#define NC_CLKST2_ST_CLK_NPU_WTD0_SHIFT                                       9
#define NC_CLKST2_ST_CLK_NPU_WTD0_MASK                                        0x00000200
#define NC_CLKST2_ST_PCLK_NPU_TIMER_SHIFT                                     10
#define NC_CLKST2_ST_PCLK_NPU_TIMER_MASK                                      0x00000400
#define NC_CLKST2_ST_CLK_NPU_TIMER1_SHIFT                                     11
#define NC_CLKST2_ST_CLK_NPU_TIMER1_MASK                                      0x00000800
#define NC_CLKST2_ST_CLK_NPU_TIMER0_SHIFT                                     12
#define NC_CLKST2_ST_CLK_NPU_TIMER0_MASK                                      0x00001000
#define NC_CLKST2_ST_PCLK_NPU_UART1_SHIFT                                     13
#define NC_CLKST2_ST_PCLK_NPU_UART1_MASK                                      0x00002000
#define NC_CLKST2_ST_CLK_NPU_UART1_SHIFT                                      14
#define NC_CLKST2_ST_CLK_NPU_UART1_MASK                                       0x00004000
#define NC_CLKST2_ST_PCLK_NPU_UART0_SHIFT                                     15
#define NC_CLKST2_ST_PCLK_NPU_UART0_MASK                                      0x00008000
#define NC_CLKST2_ST_CLK_NPU_UART0_SHIFT                                      16
#define NC_CLKST2_ST_CLK_NPU_UART0_MASK                                       0x00010000
#define NC_CLKST2_ST_CLK_SYS2BELL_CTRL_SHIFT                                  17
#define NC_CLKST2_ST_CLK_SYS2BELL_CTRL_MASK                                   0x00020000
#define NC_CLKST2_ST_CLK_SYS2BELL_BUS_SHIFT                                   18
#define NC_CLKST2_ST_CLK_SYS2BELL_BUS_MASK                                    0x00040000
#define NC_CLKST2_ST_PCLK_SYS2BELL_SHIFT                                      19
#define NC_CLKST2_ST_PCLK_SYS2BELL_MASK                                       0x00080000
#define NC_CLKST2_ST_ACLK_SYS2BELL_SHIFT                                      20
#define NC_CLKST2_ST_ACLK_SYS2BELL_MASK                                       0x00100000
#define NC_CLKGT3_SET              0x3030
#define NC_CLKGT3_SET_GT_CLK_NPU_MCU_CORE_SHIFT                               0
#define NC_CLKGT3_SET_GT_CLK_NPU_MCU_IWIC_SHIFT                               1
#define NC_CLKGT3_SET_GT_CLK_NPU_MCU_DBG_SHIFT                                2
#define NC_CLKGT3_SET_GT_CLK_NPU_MCU_SYSTICK_SHIFT                            3
#define NC_CLKGT3_SET_GT_ACLK_NPU_MCU_SHIFT                                   4
#define NC_CLKGT3_SET_GT_CLK_NPU_MCU_ATB_M_SHIFT                              5
#define NC_CLKGT3_SET_GT_PCLK_NPU_MCU_DBG_S_SHIFT                             6
#define NC_CLKGT3_SET_GT_PCLK_NPU_MCU_SHIFT                                   7
#define NC_CLKGT3_CLR              0x3034
#define NC_CLKGT3_CLR_GT_CLK_NPU_MCU_CORE_SHIFT                               0
#define NC_CLKGT3_CLR_GT_CLK_NPU_MCU_IWIC_SHIFT                               1
#define NC_CLKGT3_CLR_GT_CLK_NPU_MCU_DBG_SHIFT                                2
#define NC_CLKGT3_CLR_GT_CLK_NPU_MCU_SYSTICK_SHIFT                            3
#define NC_CLKGT3_CLR_GT_ACLK_NPU_MCU_SHIFT                                   4
#define NC_CLKGT3_CLR_GT_CLK_NPU_MCU_ATB_M_SHIFT                              5
#define NC_CLKGT3_CLR_GT_PCLK_NPU_MCU_DBG_S_SHIFT                             6
#define NC_CLKGT3_CLR_GT_PCLK_NPU_MCU_SHIFT                                   7
#define NC_CLKGT3_READ             0x3038
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_CORE_SHIFT                              0
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_CORE_MASK                               0x00000001
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_IWIC_SHIFT                              1
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_IWIC_MASK                               0x00000002
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_DBG_SHIFT                               2
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_DBG_MASK                                0x00000004
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_SYSTICK_SHIFT                           3
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_SYSTICK_MASK                            0x00000008
#define NC_CLKGT3_READ_GT_ACLK_NPU_MCU_SHIFT                                  4
#define NC_CLKGT3_READ_GT_ACLK_NPU_MCU_MASK                                   0x00000010
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_ATB_M_SHIFT                             5
#define NC_CLKGT3_READ_GT_CLK_NPU_MCU_ATB_M_MASK                              0x00000020
#define NC_CLKGT3_READ_GT_PCLK_NPU_MCU_DBG_S_SHIFT                            6
#define NC_CLKGT3_READ_GT_PCLK_NPU_MCU_DBG_S_MASK                             0x00000040
#define NC_CLKGT3_READ_GT_PCLK_NPU_MCU_SHIFT                                  7
#define NC_CLKGT3_READ_GT_PCLK_NPU_MCU_MASK                                   0x00000080
#define NC_CLKST3                  0x303c
#define NC_CLKST3_ST_CLK_NPU_MCU_CORE_SHIFT                                   0
#define NC_CLKST3_ST_CLK_NPU_MCU_CORE_MASK                                    0x00000001
#define NC_CLKST3_ST_CLK_NPU_MCU_IWIC_SHIFT                                   1
#define NC_CLKST3_ST_CLK_NPU_MCU_IWIC_MASK                                    0x00000002
#define NC_CLKST3_ST_CLK_NPU_MCU_DBG_SHIFT                                    2
#define NC_CLKST3_ST_CLK_NPU_MCU_DBG_MASK                                     0x00000004
#define NC_CLKST3_ST_CLK_NPU_MCU_SYSTICK_SHIFT                                3
#define NC_CLKST3_ST_CLK_NPU_MCU_SYSTICK_MASK                                 0x00000008
#define NC_CLKST3_ST_ACLK_NPU_MCU_SHIFT                                       4
#define NC_CLKST3_ST_ACLK_NPU_MCU_MASK                                        0x00000010
#define NC_CLKST3_ST_CLK_NPU_MCU_ATB_M_SHIFT                                  5
#define NC_CLKST3_ST_CLK_NPU_MCU_ATB_M_MASK                                   0x00000020
#define NC_CLKST3_ST_PCLK_NPU_MCU_DBG_S_SHIFT                                 6
#define NC_CLKST3_ST_PCLK_NPU_MCU_DBG_S_MASK                                  0x00000040
#define NC_CLKST3_ST_PCLK_NPU_MCU_SHIFT                                       7
#define NC_CLKST3_ST_PCLK_NPU_MCU_MASK                                        0x00000080
#define NC_CLKGT4_SET              0x3040
#define NC_CLKGT4_SET_GT_CLK_BELL_CMO_SHIFT                                   0
#define NC_CLKGT4_SET_GT_PCLK_BELL_L2B_SHIFT                                  1
#define NC_CLKGT4_SET_GT_CLK_BELL_L2B_SHIFT                                   2
#define NC_CLKGT4_SET_GT_PCLK_BELL_L2C_SHIFT                                  3
#define NC_CLKGT4_SET_GT_CLK_BELL_L2C_SHIFT                                   4
#define NC_CLKGT4_SET_GT_PCLK_BELL_DRT_SHIFT                                  5
#define NC_CLKGT4_SET_GT_CLK_BELL_DRT_SHIFT                                   6
#define NC_CLKGT4_SET_GT_ACLK_BELL_CP_MST_SHIFT                               7
#define NC_CLKGT4_SET_GT_PCLK_BELL_CTRL_SHIFT                                 8
#define NC_CLKGT4_SET_GT_CLK_BELL_CTRL_SHIFT                                  9
#define NC_CLKGT4_SET_GT_CLK_BELL_CU1_WARP_CMD_SHIFT                          10
#define NC_CLKGT4_SET_GT_PCLK_BELL_CU1_SHIFT                                  11
#define NC_CLKGT4_SET_GT_CLK_BELL_CU1_AA_CUP_MST_SHIFT                        12
#define NC_CLKGT4_SET_GT_CLK_BELL_CU1_SHIFT                                   13
#define NC_CLKGT4_SET_GT_CLK_BELL_CU0_WARP_CMD_SHIFT                          14
#define NC_CLKGT4_SET_GT_PCLK_BELL_CU0_SHIFT                                  15
#define NC_CLKGT4_SET_GT_CLK_BELL_CU0_AA_CUP_MST_SHIFT                        16
#define NC_CLKGT4_SET_GT_CLK_BELL_CU0_SHIFT                                   17
#define NC_CLKGT4_CLR              0x3044
#define NC_CLKGT4_CLR_GT_CLK_BELL_CMO_SHIFT                                   0
#define NC_CLKGT4_CLR_GT_PCLK_BELL_L2B_SHIFT                                  1
#define NC_CLKGT4_CLR_GT_CLK_BELL_L2B_SHIFT                                   2
#define NC_CLKGT4_CLR_GT_PCLK_BELL_L2C_SHIFT                                  3
#define NC_CLKGT4_CLR_GT_CLK_BELL_L2C_SHIFT                                   4
#define NC_CLKGT4_CLR_GT_PCLK_BELL_DRT_SHIFT                                  5
#define NC_CLKGT4_CLR_GT_CLK_BELL_DRT_SHIFT                                   6
#define NC_CLKGT4_CLR_GT_ACLK_BELL_CP_MST_SHIFT                               7
#define NC_CLKGT4_CLR_GT_PCLK_BELL_CTRL_SHIFT                                 8
#define NC_CLKGT4_CLR_GT_CLK_BELL_CTRL_SHIFT                                  9
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU1_WARP_CMD_SHIFT                          10
#define NC_CLKGT4_CLR_GT_PCLK_BELL_CU1_SHIFT                                  11
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU1_AA_CUP_MST_SHIFT                        12
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU1_SHIFT                                   13
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU0_WARP_CMD_SHIFT                          14
#define NC_CLKGT4_CLR_GT_PCLK_BELL_CU0_SHIFT                                  15
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU0_AA_CUP_MST_SHIFT                        16
#define NC_CLKGT4_CLR_GT_CLK_BELL_CU0_SHIFT                                   17
#define NC_CLKGT4_READ             0x3048
#define NC_CLKGT4_READ_GT_CLK_BELL_CMO_SHIFT                                  0
#define NC_CLKGT4_READ_GT_CLK_BELL_CMO_MASK                                   0x00000001
#define NC_CLKGT4_READ_GT_PCLK_BELL_L2B_SHIFT                                 1
#define NC_CLKGT4_READ_GT_PCLK_BELL_L2B_MASK                                  0x00000002
#define NC_CLKGT4_READ_GT_CLK_BELL_L2B_SHIFT                                  2
#define NC_CLKGT4_READ_GT_CLK_BELL_L2B_MASK                                   0x00000004
#define NC_CLKGT4_READ_GT_PCLK_BELL_L2C_SHIFT                                 3
#define NC_CLKGT4_READ_GT_PCLK_BELL_L2C_MASK                                  0x00000008
#define NC_CLKGT4_READ_GT_CLK_BELL_L2C_SHIFT                                  4
#define NC_CLKGT4_READ_GT_CLK_BELL_L2C_MASK                                   0x00000010
#define NC_CLKGT4_READ_GT_PCLK_BELL_DRT_SHIFT                                 5
#define NC_CLKGT4_READ_GT_PCLK_BELL_DRT_MASK                                  0x00000020
#define NC_CLKGT4_READ_GT_CLK_BELL_DRT_SHIFT                                  6
#define NC_CLKGT4_READ_GT_CLK_BELL_DRT_MASK                                   0x00000040
#define NC_CLKGT4_READ_GT_ACLK_BELL_CP_MST_SHIFT                              7
#define NC_CLKGT4_READ_GT_ACLK_BELL_CP_MST_MASK                               0x00000080
#define NC_CLKGT4_READ_GT_PCLK_BELL_CTRL_SHIFT                                8
#define NC_CLKGT4_READ_GT_PCLK_BELL_CTRL_MASK                                 0x00000100
#define NC_CLKGT4_READ_GT_CLK_BELL_CTRL_SHIFT                                 9
#define NC_CLKGT4_READ_GT_CLK_BELL_CTRL_MASK                                  0x00000200
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_WARP_CMD_SHIFT                         10
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_WARP_CMD_MASK                          0x00000400
#define NC_CLKGT4_READ_GT_PCLK_BELL_CU1_SHIFT                                 11
#define NC_CLKGT4_READ_GT_PCLK_BELL_CU1_MASK                                  0x00000800
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_AA_CUP_MST_SHIFT                       12
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_AA_CUP_MST_MASK                        0x00001000
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_SHIFT                                  13
#define NC_CLKGT4_READ_GT_CLK_BELL_CU1_MASK                                   0x00002000
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_WARP_CMD_SHIFT                         14
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_WARP_CMD_MASK                          0x00004000
#define NC_CLKGT4_READ_GT_PCLK_BELL_CU0_SHIFT                                 15
#define NC_CLKGT4_READ_GT_PCLK_BELL_CU0_MASK                                  0x00008000
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_AA_CUP_MST_SHIFT                       16
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_AA_CUP_MST_MASK                        0x00010000
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_SHIFT                                  17
#define NC_CLKGT4_READ_GT_CLK_BELL_CU0_MASK                                   0x00020000
#define NC_CLKST4                  0x304c
#define NC_CLKST4_ST_CLK_BELL_CMO_SHIFT                                       0
#define NC_CLKST4_ST_CLK_BELL_CMO_MASK                                        0x00000001
#define NC_CLKST4_ST_PCLK_BELL_L2B_SHIFT                                      1
#define NC_CLKST4_ST_PCLK_BELL_L2B_MASK                                       0x00000002
#define NC_CLKST4_ST_CLK_BELL_L2B_SHIFT                                       2
#define NC_CLKST4_ST_CLK_BELL_L2B_MASK                                        0x00000004
#define NC_CLKST4_ST_PCLK_BELL_L2C_SHIFT                                      3
#define NC_CLKST4_ST_PCLK_BELL_L2C_MASK                                       0x00000008
#define NC_CLKST4_ST_CLK_BELL_L2C_SHIFT                                       4
#define NC_CLKST4_ST_CLK_BELL_L2C_MASK                                        0x00000010
#define NC_CLKST4_ST_PCLK_BELL_DRT_SHIFT                                      5
#define NC_CLKST4_ST_PCLK_BELL_DRT_MASK                                       0x00000020
#define NC_CLKST4_ST_CLK_BELL_DRT_SHIFT                                       6
#define NC_CLKST4_ST_CLK_BELL_DRT_MASK                                        0x00000040
#define NC_CLKST4_ST_ACLK_BELL_CP_MST_SHIFT                                   7
#define NC_CLKST4_ST_ACLK_BELL_CP_MST_MASK                                    0x00000080
#define NC_CLKST4_ST_PCLK_BELL_CTRL_SHIFT                                     8
#define NC_CLKST4_ST_PCLK_BELL_CTRL_MASK                                      0x00000100
#define NC_CLKST4_ST_CLK_BELL_CTRL_SHIFT                                      9
#define NC_CLKST4_ST_CLK_BELL_CTRL_MASK                                       0x00000200
#define NC_CLKST4_ST_CLK_BELL_CU1_WARP_CMD_SHIFT                              10
#define NC_CLKST4_ST_CLK_BELL_CU1_WARP_CMD_MASK                               0x00000400
#define NC_CLKST4_ST_PCLK_BELL_CU1_SHIFT                                      11
#define NC_CLKST4_ST_PCLK_BELL_CU1_MASK                                       0x00000800
#define NC_CLKST4_ST_CLK_BELL_CU1_AA_CUP_MST_SHIFT                            12
#define NC_CLKST4_ST_CLK_BELL_CU1_AA_CUP_MST_MASK                             0x00001000
#define NC_CLKST4_ST_CLK_BELL_CU1_SHIFT                                       13
#define NC_CLKST4_ST_CLK_BELL_CU1_MASK                                        0x00002000
#define NC_CLKST4_ST_CLK_BELL_CU0_WARP_CMD_SHIFT                              14
#define NC_CLKST4_ST_CLK_BELL_CU0_WARP_CMD_MASK                               0x00004000
#define NC_CLKST4_ST_PCLK_BELL_CU0_SHIFT                                      15
#define NC_CLKST4_ST_PCLK_BELL_CU0_MASK                                       0x00008000
#define NC_CLKST4_ST_CLK_BELL_CU0_AA_CUP_MST_SHIFT                            16
#define NC_CLKST4_ST_CLK_BELL_CU0_AA_CUP_MST_MASK                             0x00010000
#define NC_CLKST4_ST_CLK_BELL_CU0_SHIFT                                       17
#define NC_CLKST4_ST_CLK_BELL_CU0_MASK                                        0x00020000
#define NC_CLKGT5_SET              0x3050
#define NC_CLKGT5_SET_GT_PCLK_BELL_PARTITION0_L2B_SHIFT                       0
#define NC_CLKGT5_SET_GT_CLK_BELL_PARTITION0_L2B_SHIFT                        1
#define NC_CLKGT5_SET_GT_PCLK_BELL_PARTITION0_L2C_SHIFT                       2
#define NC_CLKGT5_SET_GT_CLK_BELL_PARTITION0_L2C_SHIFT                        3
#define NC_CLKGT5_SET_GT_PCLK_BELL_PARTITION0_DRT_SHIFT                       4
#define NC_CLKGT5_SET_GT_CLK_BELL_PARTITION0_DRT_SHIFT                        5
#define NC_CLKGT5_SET_GT_CLK_BELL_PARTITION0_CTRL_SHIFT                       6
#define NC_CLKGT5_SET_GT_CLK_BELL_CU3_WARP_CMD_SHIFT                          7
#define NC_CLKGT5_SET_GT_PCLK_BELL_CU3_SHIFT                                  8
#define NC_CLKGT5_SET_GT_CLK_BELL_CU3_AA_CUP_MST_SHIFT                        9
#define NC_CLKGT5_SET_GT_CLK_BELL_CU3_SHIFT                                   10
#define NC_CLKGT5_SET_GT_CLK_BELL_CU2_WARP_CMD_SHIFT                          11
#define NC_CLKGT5_SET_GT_PCLK_BELL_CU2_SHIFT                                  12
#define NC_CLKGT5_SET_GT_CLK_BELL_CU2_AA_CUP_MST_SHIFT                        13
#define NC_CLKGT5_SET_GT_CLK_BELL_CU2_SHIFT                                   14
#define NC_CLKGT5_CLR              0x3054
#define NC_CLKGT5_CLR_GT_PCLK_BELL_PARTITION0_L2B_SHIFT                       0
#define NC_CLKGT5_CLR_GT_CLK_BELL_PARTITION0_L2B_SHIFT                        1
#define NC_CLKGT5_CLR_GT_PCLK_BELL_PARTITION0_L2C_SHIFT                       2
#define NC_CLKGT5_CLR_GT_CLK_BELL_PARTITION0_L2C_SHIFT                        3
#define NC_CLKGT5_CLR_GT_PCLK_BELL_PARTITION0_DRT_SHIFT                       4
#define NC_CLKGT5_CLR_GT_CLK_BELL_PARTITION0_DRT_SHIFT                        5
#define NC_CLKGT5_CLR_GT_CLK_BELL_PARTITION0_CTRL_SHIFT                       6
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU3_WARP_CMD_SHIFT                          7
#define NC_CLKGT5_CLR_GT_PCLK_BELL_CU3_SHIFT                                  8
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU3_AA_CUP_MST_SHIFT                        9
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU3_SHIFT                                   10
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU2_WARP_CMD_SHIFT                          11
#define NC_CLKGT5_CLR_GT_PCLK_BELL_CU2_SHIFT                                  12
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU2_AA_CUP_MST_SHIFT                        13
#define NC_CLKGT5_CLR_GT_CLK_BELL_CU2_SHIFT                                   14
#define NC_CLKGT5_READ             0x3058
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_L2B_SHIFT                      0
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_L2B_MASK                       0x00000001
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_L2B_SHIFT                       1
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_L2B_MASK                        0x00000002
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_L2C_SHIFT                      2
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_L2C_MASK                       0x00000004
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_L2C_SHIFT                       3
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_L2C_MASK                        0x00000008
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_DRT_SHIFT                      4
#define NC_CLKGT5_READ_GT_PCLK_BELL_PARTITION0_DRT_MASK                       0x00000010
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_DRT_SHIFT                       5
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_DRT_MASK                        0x00000020
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_CTRL_SHIFT                      6
#define NC_CLKGT5_READ_GT_CLK_BELL_PARTITION0_CTRL_MASK                       0x00000040
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_WARP_CMD_SHIFT                         7
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_WARP_CMD_MASK                          0x00000080
#define NC_CLKGT5_READ_GT_PCLK_BELL_CU3_SHIFT                                 8
#define NC_CLKGT5_READ_GT_PCLK_BELL_CU3_MASK                                  0x00000100
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_AA_CUP_MST_SHIFT                       9
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_AA_CUP_MST_MASK                        0x00000200
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_SHIFT                                  10
#define NC_CLKGT5_READ_GT_CLK_BELL_CU3_MASK                                   0x00000400
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_WARP_CMD_SHIFT                         11
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_WARP_CMD_MASK                          0x00000800
#define NC_CLKGT5_READ_GT_PCLK_BELL_CU2_SHIFT                                 12
#define NC_CLKGT5_READ_GT_PCLK_BELL_CU2_MASK                                  0x00001000
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_AA_CUP_MST_SHIFT                       13
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_AA_CUP_MST_MASK                        0x00002000
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_SHIFT                                  14
#define NC_CLKGT5_READ_GT_CLK_BELL_CU2_MASK                                   0x00004000
#define NC_CLKST5                  0x305c
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_L2B_SHIFT                           0
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_L2B_MASK                            0x00000001
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_L2B_SHIFT                            1
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_L2B_MASK                             0x00000002
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_L2C_SHIFT                           2
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_L2C_MASK                            0x00000004
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_L2C_SHIFT                            3
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_L2C_MASK                             0x00000008
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_DRT_SHIFT                           4
#define NC_CLKST5_ST_PCLK_BELL_PARTITION0_DRT_MASK                            0x00000010
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_DRT_SHIFT                            5
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_DRT_MASK                             0x00000020
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_CTRL_SHIFT                           6
#define NC_CLKST5_ST_CLK_BELL_PARTITION0_CTRL_MASK                            0x00000040
#define NC_CLKST5_ST_CLK_BELL_CU3_WARP_CMD_SHIFT                              7
#define NC_CLKST5_ST_CLK_BELL_CU3_WARP_CMD_MASK                               0x00000080
#define NC_CLKST5_ST_PCLK_BELL_CU3_SHIFT                                      8
#define NC_CLKST5_ST_PCLK_BELL_CU3_MASK                                       0x00000100
#define NC_CLKST5_ST_CLK_BELL_CU3_AA_CUP_MST_SHIFT                            9
#define NC_CLKST5_ST_CLK_BELL_CU3_AA_CUP_MST_MASK                             0x00000200
#define NC_CLKST5_ST_CLK_BELL_CU3_SHIFT                                       10
#define NC_CLKST5_ST_CLK_BELL_CU3_MASK                                        0x00000400
#define NC_CLKST5_ST_CLK_BELL_CU2_WARP_CMD_SHIFT                              11
#define NC_CLKST5_ST_CLK_BELL_CU2_WARP_CMD_MASK                               0x00000800
#define NC_CLKST5_ST_PCLK_BELL_CU2_SHIFT                                      12
#define NC_CLKST5_ST_PCLK_BELL_CU2_MASK                                       0x00001000
#define NC_CLKST5_ST_CLK_BELL_CU2_AA_CUP_MST_SHIFT                            13
#define NC_CLKST5_ST_CLK_BELL_CU2_AA_CUP_MST_MASK                             0x00002000
#define NC_CLKST5_ST_CLK_BELL_CU2_SHIFT                                       14
#define NC_CLKST5_ST_CLK_BELL_CU2_MASK                                        0x00004000
#define NC_RST0_SET                0x3080
#define NC_RST0_SET_IP_PRST_NPU_TPC4_N_SHIFT                                  1
#define NC_RST0_SET_IP_PRST_NPU_TPC3_N_SHIFT                                  2
#define NC_RST0_SET_IP_PRST_NPU_TPC2_N_SHIFT                                  3
#define NC_RST0_SET_IP_PRST_NPU_TPC1_N_SHIFT                                  4
#define NC_RST0_SET_IP_PRST_NPU_TPC0_N_SHIFT                                  5
#define NC_RST0_SET_IP_PRST_NPU_MISC_N_SHIFT                                  6
#define NC_RST0_SET_IP_PRST_NPU_DEBUG_MISC_N_SHIFT                            7
#define NC_RST0_SET_IP_RST_NPU_VDSP_FW_N_SHIFT                                8
#define NC_RST0_SET_IP_PRST_NPU_SYS_CTRL_S_N_SHIFT                            9
#define NC_RST0_SET_IP_PRST_NPU_SYS_CTRL_NS_N_SHIFT                           10
#define NC_RST0_SET_IP_PRST_NPU_S_IPCM_N_SHIFT                                11
#define NC_RST0_SET_IP_PRST_NPU_NS_IPCM1_N_SHIFT                              12
#define NC_RST0_SET_IP_PRST_NPU_NS_IPCM0_N_SHIFT                              13
#define NC_RST0_SET_IP_RST_NPU_SBI_N_SHIFT                                    14
#define NC_RST0_SET_IP_RST_NPU_DMMU_N_SHIFT                                   15
#define NC_RST0_SET_IP_RST_NPU_TBU7_N_SHIFT                                   16
#define NC_RST0_SET_IP_RST_NPU_TBU6_N_SHIFT                                   17
#define NC_RST0_SET_IP_RST_NPU_TBU5_N_SHIFT                                   18
#define NC_RST0_SET_IP_RST_NPU_TBU4_N_SHIFT                                   19
#define NC_RST0_SET_IP_RST_NPU_TCU_N_SHIFT                                    20
#define NC_RST0_SET_IP_RST_NPU_VDSP_CORE_N_SHIFT                              21
#define NC_RST0_SET_IP_RST_NPU_TBU3_N_SHIFT                                   22
#define NC_RST0_SET_IP_RST_NPU_TBU2_N_SHIFT                                   23
#define NC_RST0_SET_IP_RST_NPU_TBU1_N_SHIFT                                   24
#define NC_RST0_SET_IP_RST_NPU_TBU0_N_SHIFT                                   25
#define NC_RST0_SET_IP_RST_NPU_CUB_BUS_N_SHIFT                                26
#define NC_RST0_SET_IP_RST_NPU_BELL_TCU_N_SHIFT                               27
#define NC_RST0_SET_IP_RST_NPU_SMMU_CTRL_N_SHIFT                              28
#define NC_RST0_SET_IP_RST_NPU_SMMU_CFG_N_SHIFT                               29
#define NC_RST0_SET_IP_PRST_NPU_TPC5_N_SHIFT                                  30
#define NC_RST0_CLR                0x3084
#define NC_RST0_CLR_IP_PRST_NPU_TPC4_N_SHIFT                                  1
#define NC_RST0_CLR_IP_PRST_NPU_TPC3_N_SHIFT                                  2
#define NC_RST0_CLR_IP_PRST_NPU_TPC2_N_SHIFT                                  3
#define NC_RST0_CLR_IP_PRST_NPU_TPC1_N_SHIFT                                  4
#define NC_RST0_CLR_IP_PRST_NPU_TPC0_N_SHIFT                                  5
#define NC_RST0_CLR_IP_PRST_NPU_MISC_N_SHIFT                                  6
#define NC_RST0_CLR_IP_PRST_NPU_DEBUG_MISC_N_SHIFT                            7
#define NC_RST0_CLR_IP_RST_NPU_VDSP_FW_N_SHIFT                                8
#define NC_RST0_CLR_IP_PRST_NPU_SYS_CTRL_S_N_SHIFT                            9
#define NC_RST0_CLR_IP_PRST_NPU_SYS_CTRL_NS_N_SHIFT                           10
#define NC_RST0_CLR_IP_PRST_NPU_S_IPCM_N_SHIFT                                11
#define NC_RST0_CLR_IP_PRST_NPU_NS_IPCM1_N_SHIFT                              12
#define NC_RST0_CLR_IP_PRST_NPU_NS_IPCM0_N_SHIFT                              13
#define NC_RST0_CLR_IP_RST_NPU_SBI_N_SHIFT                                    14
#define NC_RST0_CLR_IP_RST_NPU_DMMU_N_SHIFT                                   15
#define NC_RST0_CLR_IP_RST_NPU_TBU7_N_SHIFT                                   16
#define NC_RST0_CLR_IP_RST_NPU_TBU6_N_SHIFT                                   17
#define NC_RST0_CLR_IP_RST_NPU_TBU5_N_SHIFT                                   18
#define NC_RST0_CLR_IP_RST_NPU_TBU4_N_SHIFT                                   19
#define NC_RST0_CLR_IP_RST_NPU_TCU_N_SHIFT                                    20
#define NC_RST0_CLR_IP_RST_NPU_VDSP_CORE_N_SHIFT                              21
#define NC_RST0_CLR_IP_RST_NPU_TBU3_N_SHIFT                                   22
#define NC_RST0_CLR_IP_RST_NPU_TBU2_N_SHIFT                                   23
#define NC_RST0_CLR_IP_RST_NPU_TBU1_N_SHIFT                                   24
#define NC_RST0_CLR_IP_RST_NPU_TBU0_N_SHIFT                                   25
#define NC_RST0_CLR_IP_RST_NPU_CUB_BUS_N_SHIFT                                26
#define NC_RST0_CLR_IP_RST_NPU_BELL_TCU_N_SHIFT                               27
#define NC_RST0_CLR_IP_RST_NPU_SMMU_CTRL_N_SHIFT                              28
#define NC_RST0_CLR_IP_RST_NPU_SMMU_CFG_N_SHIFT                               29
#define NC_RST0_CLR_IP_PRST_NPU_TPC5_N_SHIFT                                  30
#define NC_RST0_READ               0x3088
#define NC_RST0_READ_IP_PRST_NPU_TPC4_N_SHIFT                                 1
#define NC_RST0_READ_IP_PRST_NPU_TPC4_N_MASK                                  0x00000002
#define NC_RST0_READ_IP_PRST_NPU_TPC3_N_SHIFT                                 2
#define NC_RST0_READ_IP_PRST_NPU_TPC3_N_MASK                                  0x00000004
#define NC_RST0_READ_IP_PRST_NPU_TPC2_N_SHIFT                                 3
#define NC_RST0_READ_IP_PRST_NPU_TPC2_N_MASK                                  0x00000008
#define NC_RST0_READ_IP_PRST_NPU_TPC1_N_SHIFT                                 4
#define NC_RST0_READ_IP_PRST_NPU_TPC1_N_MASK                                  0x00000010
#define NC_RST0_READ_IP_PRST_NPU_TPC0_N_SHIFT                                 5
#define NC_RST0_READ_IP_PRST_NPU_TPC0_N_MASK                                  0x00000020
#define NC_RST0_READ_IP_PRST_NPU_MISC_N_SHIFT                                 6
#define NC_RST0_READ_IP_PRST_NPU_MISC_N_MASK                                  0x00000040
#define NC_RST0_READ_IP_PRST_NPU_DEBUG_MISC_N_SHIFT                           7
#define NC_RST0_READ_IP_PRST_NPU_DEBUG_MISC_N_MASK                            0x00000080
#define NC_RST0_READ_IP_RST_NPU_VDSP_FW_N_SHIFT                               8
#define NC_RST0_READ_IP_RST_NPU_VDSP_FW_N_MASK                                0x00000100
#define NC_RST0_READ_IP_PRST_NPU_SYS_CTRL_S_N_SHIFT                           9
#define NC_RST0_READ_IP_PRST_NPU_SYS_CTRL_S_N_MASK                            0x00000200
#define NC_RST0_READ_IP_PRST_NPU_SYS_CTRL_NS_N_SHIFT                          10
#define NC_RST0_READ_IP_PRST_NPU_SYS_CTRL_NS_N_MASK                           0x00000400
#define NC_RST0_READ_IP_PRST_NPU_S_IPCM_N_SHIFT                               11
#define NC_RST0_READ_IP_PRST_NPU_S_IPCM_N_MASK                                0x00000800
#define NC_RST0_READ_IP_PRST_NPU_NS_IPCM1_N_SHIFT                             12
#define NC_RST0_READ_IP_PRST_NPU_NS_IPCM1_N_MASK                              0x00001000
#define NC_RST0_READ_IP_PRST_NPU_NS_IPCM0_N_SHIFT                             13
#define NC_RST0_READ_IP_PRST_NPU_NS_IPCM0_N_MASK                              0x00002000
#define NC_RST0_READ_IP_RST_NPU_SBI_N_SHIFT                                   14
#define NC_RST0_READ_IP_RST_NPU_SBI_N_MASK                                    0x00004000
#define NC_RST0_READ_IP_RST_NPU_DMMU_N_SHIFT                                  15
#define NC_RST0_READ_IP_RST_NPU_DMMU_N_MASK                                   0x00008000
#define NC_RST0_READ_IP_RST_NPU_TBU7_N_SHIFT                                  16
#define NC_RST0_READ_IP_RST_NPU_TBU7_N_MASK                                   0x00010000
#define NC_RST0_READ_IP_RST_NPU_TBU6_N_SHIFT                                  17
#define NC_RST0_READ_IP_RST_NPU_TBU6_N_MASK                                   0x00020000
#define NC_RST0_READ_IP_RST_NPU_TBU5_N_SHIFT                                  18
#define NC_RST0_READ_IP_RST_NPU_TBU5_N_MASK                                   0x00040000
#define NC_RST0_READ_IP_RST_NPU_TBU4_N_SHIFT                                  19
#define NC_RST0_READ_IP_RST_NPU_TBU4_N_MASK                                   0x00080000
#define NC_RST0_READ_IP_RST_NPU_TCU_N_SHIFT                                   20
#define NC_RST0_READ_IP_RST_NPU_TCU_N_MASK                                    0x00100000
#define NC_RST0_READ_IP_RST_NPU_VDSP_CORE_N_SHIFT                             21
#define NC_RST0_READ_IP_RST_NPU_VDSP_CORE_N_MASK                              0x00200000
#define NC_RST0_READ_IP_RST_NPU_TBU3_N_SHIFT                                  22
#define NC_RST0_READ_IP_RST_NPU_TBU3_N_MASK                                   0x00400000
#define NC_RST0_READ_IP_RST_NPU_TBU2_N_SHIFT                                  23
#define NC_RST0_READ_IP_RST_NPU_TBU2_N_MASK                                   0x00800000
#define NC_RST0_READ_IP_RST_NPU_TBU1_N_SHIFT                                  24
#define NC_RST0_READ_IP_RST_NPU_TBU1_N_MASK                                   0x01000000
#define NC_RST0_READ_IP_RST_NPU_TBU0_N_SHIFT                                  25
#define NC_RST0_READ_IP_RST_NPU_TBU0_N_MASK                                   0x02000000
#define NC_RST0_READ_IP_RST_NPU_CUB_BUS_N_SHIFT                               26
#define NC_RST0_READ_IP_RST_NPU_CUB_BUS_N_MASK                                0x04000000
#define NC_RST0_READ_IP_RST_NPU_BELL_TCU_N_SHIFT                              27
#define NC_RST0_READ_IP_RST_NPU_BELL_TCU_N_MASK                               0x08000000
#define NC_RST0_READ_IP_RST_NPU_SMMU_CTRL_N_SHIFT                             28
#define NC_RST0_READ_IP_RST_NPU_SMMU_CTRL_N_MASK                              0x10000000
#define NC_RST0_READ_IP_RST_NPU_SMMU_CFG_N_SHIFT                              29
#define NC_RST0_READ_IP_RST_NPU_SMMU_CFG_N_MASK                               0x20000000
#define NC_RST0_READ_IP_PRST_NPU_TPC5_N_SHIFT                                 30
#define NC_RST0_READ_IP_PRST_NPU_TPC5_N_MASK                                  0x40000000
#define NC_RST1_SET                0x3090
#define NC_RST1_SET_IP_RST_VDSP_PLL_LOGIC_N_SHIFT                             0
#define NC_RST1_SET_IP_RST_CORE_PLL_LOGIC_N_SHIFT                             1
#define NC_RST1_SET_IP_RST_VDSP_PLL_SSMOD_N_SHIFT                             2
#define NC_RST1_SET_IP_RST_CORE_PLL_SSMOD_N_SHIFT                             3
#define NC_RST1_SET_IP_RST_NPU_DPM_N_SHIFT                                    4
#define NC_RST1_SET_IP_RST_NPU_DPM_DPP_N_SHIFT                                5
#define NC_RST1_SET_IP_PRST_NPU_WTD1_N_SHIFT                                  6
#define NC_RST1_SET_IP_RST_NPU_WTD1_N_SHIFT                                   7
#define NC_RST1_SET_IP_PRST_NPU_WTD0_N_SHIFT                                  8
#define NC_RST1_SET_IP_RST_NPU_WTD0_N_SHIFT                                   9
#define NC_RST1_SET_IP_PRST_NPU_TIMER_N_SHIFT                                 10
#define NC_RST1_SET_IP_RST_NPU_TIMER1_N_SHIFT                                 11
#define NC_RST1_SET_IP_RST_NPU_TIMER0_N_SHIFT                                 12
#define NC_RST1_SET_IP_RST_NPU_UART1_N_SHIFT                                  13
#define NC_RST1_SET_IP_RST_NPU_UART0_N_SHIFT                                  14
#define NC_RST1_SET_IP_RST_NPU_PROCM_N_SHIFT                                  15
#define NC_RST1_SET_IP_RST_NPU_HPM3_N_SHIFT                                   16
#define NC_RST1_SET_IP_RST_NPU_HPM2_N_SHIFT                                   17
#define NC_RST1_SET_IP_RST_NPU_HPM1_N_SHIFT                                   18
#define NC_RST1_SET_IP_RST_NPU_HPM0_N_SHIFT                                   19
#define NC_RST1_SET_IP_RST_NPU_SUBSYS_ATB_N_SHIFT                             20
#define NC_RST1_SET_IP_RST_NPU_CORE_DAP_N_SHIFT                               21
#define NC_RST1_SET_IP_RST_CORE_VDCS_N_SHIFT                                  22
#define NC_RST1_SET_IP_RST_CORE_VDCS_VD_N_SHIFT                               23
#define NC_RST1_SET_IP_RST_CORE_VDCS_CS_N_SHIFT                               24
#define NC_RST1_SET_IP_RST_VDSP_VDCS_N_SHIFT                                  25
#define NC_RST1_SET_IP_RST_VDSP_VDCS_VD_N_SHIFT                               26
#define NC_RST1_SET_IP_RST_VDSP_VDCS_CS_N_SHIFT                               27
#define NC_RST1_CLR                0x3094
#define NC_RST1_CLR_IP_RST_VDSP_PLL_LOGIC_N_SHIFT                             0
#define NC_RST1_CLR_IP_RST_CORE_PLL_LOGIC_N_SHIFT                             1
#define NC_RST1_CLR_IP_RST_VDSP_PLL_SSMOD_N_SHIFT                             2
#define NC_RST1_CLR_IP_RST_CORE_PLL_SSMOD_N_SHIFT                             3
#define NC_RST1_CLR_IP_RST_NPU_DPM_N_SHIFT                                    4
#define NC_RST1_CLR_IP_RST_NPU_DPM_DPP_N_SHIFT                                5
#define NC_RST1_CLR_IP_PRST_NPU_WTD1_N_SHIFT                                  6
#define NC_RST1_CLR_IP_RST_NPU_WTD1_N_SHIFT                                   7
#define NC_RST1_CLR_IP_PRST_NPU_WTD0_N_SHIFT                                  8
#define NC_RST1_CLR_IP_RST_NPU_WTD0_N_SHIFT                                   9
#define NC_RST1_CLR_IP_PRST_NPU_TIMER_N_SHIFT                                 10
#define NC_RST1_CLR_IP_RST_NPU_TIMER1_N_SHIFT                                 11
#define NC_RST1_CLR_IP_RST_NPU_TIMER0_N_SHIFT                                 12
#define NC_RST1_CLR_IP_RST_NPU_UART1_N_SHIFT                                  13
#define NC_RST1_CLR_IP_RST_NPU_UART0_N_SHIFT                                  14
#define NC_RST1_CLR_IP_RST_NPU_PROCM_N_SHIFT                                  15
#define NC_RST1_CLR_IP_RST_NPU_HPM3_N_SHIFT                                   16
#define NC_RST1_CLR_IP_RST_NPU_HPM2_N_SHIFT                                   17
#define NC_RST1_CLR_IP_RST_NPU_HPM1_N_SHIFT                                   18
#define NC_RST1_CLR_IP_RST_NPU_HPM0_N_SHIFT                                   19
#define NC_RST1_CLR_IP_RST_NPU_SUBSYS_ATB_N_SHIFT                             20
#define NC_RST1_CLR_IP_RST_NPU_CORE_DAP_N_SHIFT                               21
#define NC_RST1_CLR_IP_RST_CORE_VDCS_N_SHIFT                                  22
#define NC_RST1_CLR_IP_RST_CORE_VDCS_VD_N_SHIFT                               23
#define NC_RST1_CLR_IP_RST_CORE_VDCS_CS_N_SHIFT                               24
#define NC_RST1_CLR_IP_RST_VDSP_VDCS_N_SHIFT                                  25
#define NC_RST1_CLR_IP_RST_VDSP_VDCS_VD_N_SHIFT                               26
#define NC_RST1_CLR_IP_RST_VDSP_VDCS_CS_N_SHIFT                               27
#define NC_RST1_READ               0x3098
#define NC_RST1_READ_IP_RST_VDSP_PLL_LOGIC_N_SHIFT                            0
#define NC_RST1_READ_IP_RST_VDSP_PLL_LOGIC_N_MASK                             0x00000001
#define NC_RST1_READ_IP_RST_CORE_PLL_LOGIC_N_SHIFT                            1
#define NC_RST1_READ_IP_RST_CORE_PLL_LOGIC_N_MASK                             0x00000002
#define NC_RST1_READ_IP_RST_VDSP_PLL_SSMOD_N_SHIFT                            2
#define NC_RST1_READ_IP_RST_VDSP_PLL_SSMOD_N_MASK                             0x00000004
#define NC_RST1_READ_IP_RST_CORE_PLL_SSMOD_N_SHIFT                            3
#define NC_RST1_READ_IP_RST_CORE_PLL_SSMOD_N_MASK                             0x00000008
#define NC_RST1_READ_IP_RST_NPU_DPM_N_SHIFT                                   4
#define NC_RST1_READ_IP_RST_NPU_DPM_N_MASK                                    0x00000010
#define NC_RST1_READ_IP_RST_NPU_DPM_DPP_N_SHIFT                               5
#define NC_RST1_READ_IP_RST_NPU_DPM_DPP_N_MASK                                0x00000020
#define NC_RST1_READ_IP_PRST_NPU_WTD1_N_SHIFT                                 6
#define NC_RST1_READ_IP_PRST_NPU_WTD1_N_MASK                                  0x00000040
#define NC_RST1_READ_IP_RST_NPU_WTD1_N_SHIFT                                  7
#define NC_RST1_READ_IP_RST_NPU_WTD1_N_MASK                                   0x00000080
#define NC_RST1_READ_IP_PRST_NPU_WTD0_N_SHIFT                                 8
#define NC_RST1_READ_IP_PRST_NPU_WTD0_N_MASK                                  0x00000100
#define NC_RST1_READ_IP_RST_NPU_WTD0_N_SHIFT                                  9
#define NC_RST1_READ_IP_RST_NPU_WTD0_N_MASK                                   0x00000200
#define NC_RST1_READ_IP_PRST_NPU_TIMER_N_SHIFT                                10
#define NC_RST1_READ_IP_PRST_NPU_TIMER_N_MASK                                 0x00000400
#define NC_RST1_READ_IP_RST_NPU_TIMER1_N_SHIFT                                11
#define NC_RST1_READ_IP_RST_NPU_TIMER1_N_MASK                                 0x00000800
#define NC_RST1_READ_IP_RST_NPU_TIMER0_N_SHIFT                                12
#define NC_RST1_READ_IP_RST_NPU_TIMER0_N_MASK                                 0x00001000
#define NC_RST1_READ_IP_RST_NPU_UART1_N_SHIFT                                 13
#define NC_RST1_READ_IP_RST_NPU_UART1_N_MASK                                  0x00002000
#define NC_RST1_READ_IP_RST_NPU_UART0_N_SHIFT                                 14
#define NC_RST1_READ_IP_RST_NPU_UART0_N_MASK                                  0x00004000
#define NC_RST1_READ_IP_RST_NPU_PROCM_N_SHIFT                                 15
#define NC_RST1_READ_IP_RST_NPU_PROCM_N_MASK                                  0x00008000
#define NC_RST1_READ_IP_RST_NPU_HPM3_N_SHIFT                                  16
#define NC_RST1_READ_IP_RST_NPU_HPM3_N_MASK                                   0x00010000
#define NC_RST1_READ_IP_RST_NPU_HPM2_N_SHIFT                                  17
#define NC_RST1_READ_IP_RST_NPU_HPM2_N_MASK                                   0x00020000
#define NC_RST1_READ_IP_RST_NPU_HPM1_N_SHIFT                                  18
#define NC_RST1_READ_IP_RST_NPU_HPM1_N_MASK                                   0x00040000
#define NC_RST1_READ_IP_RST_NPU_HPM0_N_SHIFT                                  19
#define NC_RST1_READ_IP_RST_NPU_HPM0_N_MASK                                   0x00080000
#define NC_RST1_READ_IP_RST_NPU_SUBSYS_ATB_N_SHIFT                            20
#define NC_RST1_READ_IP_RST_NPU_SUBSYS_ATB_N_MASK                             0x00100000
#define NC_RST1_READ_IP_RST_NPU_CORE_DAP_N_SHIFT                              21
#define NC_RST1_READ_IP_RST_NPU_CORE_DAP_N_MASK                               0x00200000
#define NC_RST1_READ_IP_RST_CORE_VDCS_N_SHIFT                                 22
#define NC_RST1_READ_IP_RST_CORE_VDCS_N_MASK                                  0x00400000
#define NC_RST1_READ_IP_RST_CORE_VDCS_VD_N_SHIFT                              23
#define NC_RST1_READ_IP_RST_CORE_VDCS_VD_N_MASK                               0x00800000
#define NC_RST1_READ_IP_RST_CORE_VDCS_CS_N_SHIFT                              24
#define NC_RST1_READ_IP_RST_CORE_VDCS_CS_N_MASK                               0x01000000
#define NC_RST1_READ_IP_RST_VDSP_VDCS_N_SHIFT                                 25
#define NC_RST1_READ_IP_RST_VDSP_VDCS_N_MASK                                  0x02000000
#define NC_RST1_READ_IP_RST_VDSP_VDCS_VD_N_SHIFT                              26
#define NC_RST1_READ_IP_RST_VDSP_VDCS_VD_N_MASK                               0x04000000
#define NC_RST1_READ_IP_RST_VDSP_VDCS_CS_N_SHIFT                              27
#define NC_RST1_READ_IP_RST_VDSP_VDCS_CS_N_MASK                               0x08000000
#define NC_RST2_SET                0x30a0
#define NC_RST2_SET_IP_RST_BELL_L2B_N_SHIFT                                   0
#define NC_RST2_SET_IP_RST_BELL_L2C_N_SHIFT                                   1
#define NC_RST2_SET_IP_RST_BELL_CMO_N_SHIFT                                   2
#define NC_RST2_SET_IP_RST_BELL_DRT_N_SHIFT                                   3
#define NC_RST2_SET_IP_RST_BELL_CTRL_N_SHIFT                                  4
#define NC_RST2_SET_IP_RST_BELL_CU3_N_SHIFT                                   5
#define NC_RST2_SET_IP_RST_BELL_CU2_N_SHIFT                                   6
#define NC_RST2_SET_IP_RST_BELL_CU1_N_SHIFT                                   7
#define NC_RST2_SET_IP_RST_BELL_CU0_N_SHIFT                                   8
#define NC_RST2_SET_IP_RST_BELL_N_SHIFT                                       9
#define NC_RST2_SET_IP_RST_BELL_CRG_N_SHIFT                                   10
#define NC_RST2_CLR                0x30a4
#define NC_RST2_CLR_IP_RST_BELL_L2B_N_SHIFT                                   0
#define NC_RST2_CLR_IP_RST_BELL_L2C_N_SHIFT                                   1
#define NC_RST2_CLR_IP_RST_BELL_CMO_N_SHIFT                                   2
#define NC_RST2_CLR_IP_RST_BELL_DRT_N_SHIFT                                   3
#define NC_RST2_CLR_IP_RST_BELL_CTRL_N_SHIFT                                  4
#define NC_RST2_CLR_IP_RST_BELL_CU3_N_SHIFT                                   5
#define NC_RST2_CLR_IP_RST_BELL_CU2_N_SHIFT                                   6
#define NC_RST2_CLR_IP_RST_BELL_CU1_N_SHIFT                                   7
#define NC_RST2_CLR_IP_RST_BELL_CU0_N_SHIFT                                   8
#define NC_RST2_CLR_IP_RST_BELL_N_SHIFT                                       9
#define NC_RST2_CLR_IP_RST_BELL_CRG_N_SHIFT                                   10
#define NC_RST2_READ               0x30a8
#define NC_RST2_READ_IP_RST_BELL_L2B_N_SHIFT                                  0
#define NC_RST2_READ_IP_RST_BELL_L2B_N_MASK                                   0x00000001
#define NC_RST2_READ_IP_RST_BELL_L2C_N_SHIFT                                  1
#define NC_RST2_READ_IP_RST_BELL_L2C_N_MASK                                   0x00000002
#define NC_RST2_READ_IP_RST_BELL_CMO_N_SHIFT                                  2
#define NC_RST2_READ_IP_RST_BELL_CMO_N_MASK                                   0x00000004
#define NC_RST2_READ_IP_RST_BELL_DRT_N_SHIFT                                  3
#define NC_RST2_READ_IP_RST_BELL_DRT_N_MASK                                   0x00000008
#define NC_RST2_READ_IP_RST_BELL_CTRL_N_SHIFT                                 4
#define NC_RST2_READ_IP_RST_BELL_CTRL_N_MASK                                  0x00000010
#define NC_RST2_READ_IP_RST_BELL_CU3_N_SHIFT                                  5
#define NC_RST2_READ_IP_RST_BELL_CU3_N_MASK                                   0x00000020
#define NC_RST2_READ_IP_RST_BELL_CU2_N_SHIFT                                  6
#define NC_RST2_READ_IP_RST_BELL_CU2_N_MASK                                   0x00000040
#define NC_RST2_READ_IP_RST_BELL_CU1_N_SHIFT                                  7
#define NC_RST2_READ_IP_RST_BELL_CU1_N_MASK                                   0x00000080
#define NC_RST2_READ_IP_RST_BELL_CU0_N_SHIFT                                  8
#define NC_RST2_READ_IP_RST_BELL_CU0_N_MASK                                   0x00000100
#define NC_RST2_READ_IP_RST_BELL_N_SHIFT                                      9
#define NC_RST2_READ_IP_RST_BELL_N_MASK                                       0x00000200
#define NC_RST2_READ_IP_RST_BELL_CRG_N_SHIFT                                  10
#define NC_RST2_READ_IP_RST_BELL_CRG_N_MASK                                   0x00000400
#define NC_RST3_SET                0x30b0
#define NC_RST3_SET_IP_RST_NPU_MCU_SYSTICK_N_SHIFT                            0
#define NC_RST3_SET_IP_RST_NPU_MCU_DBG_N_SHIFT                                1
#define NC_RST3_SET_IP_RST_NPU_MCU_IWIC_N_SHIFT                               2
#define NC_RST3_SET_IP_RST_NPU_MCU_CORE_N_SHIFT                               3
#define NC_RST3_SET_IP_RST_NPU_MCU_POR_N_SHIFT                                4
#define NC_RST3_CLR                0x30b4
#define NC_RST3_CLR_IP_RST_NPU_MCU_SYSTICK_N_SHIFT                            0
#define NC_RST3_CLR_IP_RST_NPU_MCU_DBG_N_SHIFT                                1
#define NC_RST3_CLR_IP_RST_NPU_MCU_IWIC_N_SHIFT                               2
#define NC_RST3_CLR_IP_RST_NPU_MCU_CORE_N_SHIFT                               3
#define NC_RST3_CLR_IP_RST_NPU_MCU_POR_N_SHIFT                                4
#define NC_RST3_READ               0x30b8
#define NC_RST3_READ_IP_RST_NPU_MCU_SYSTICK_N_SHIFT                           0
#define NC_RST3_READ_IP_RST_NPU_MCU_SYSTICK_N_MASK                            0x00000001
#define NC_RST3_READ_IP_RST_NPU_MCU_DBG_N_SHIFT                               1
#define NC_RST3_READ_IP_RST_NPU_MCU_DBG_N_MASK                                0x00000002
#define NC_RST3_READ_IP_RST_NPU_MCU_IWIC_N_SHIFT                              2
#define NC_RST3_READ_IP_RST_NPU_MCU_IWIC_N_MASK                               0x00000004
#define NC_RST3_READ_IP_RST_NPU_MCU_CORE_N_SHIFT                              3
#define NC_RST3_READ_IP_RST_NPU_MCU_CORE_N_MASK                               0x00000008
#define NC_RST3_READ_IP_RST_NPU_MCU_POR_N_SHIFT                               4
#define NC_RST3_READ_IP_RST_NPU_MCU_POR_N_MASK                                0x00000010
#define NC_CLKDIV0                 0x30d0
#define NC_CLKDIV0_DIV_CLK_NPU_CUB_BUS_SHIFT                                  0
#define NC_CLKDIV0_DIV_CLK_NPU_CUB_BUS_MASK                                   0x0000003f
#define NC_CLKDIV0_SC_GT_CLK_NPU_CUB_BUS_SHIFT                                6
#define NC_CLKDIV0_SC_GT_CLK_NPU_CUB_BUS_MASK                                 0x00000040
#define NC_CLKDIV0_DIV_CLK_SYS2BELL_CU_SHIFT                                  7
#define NC_CLKDIV0_DIV_CLK_SYS2BELL_CU_MASK                                   0x00001f80
#define NC_CLKDIV0_SC_GT_CLK_SYS2BELL_CU_SHIFT                                13
#define NC_CLKDIV0_SC_GT_CLK_SYS2BELL_CU_MASK                                 0x00002000
#define NC_CLKDIV1                 0x30d4
#define NC_CLKDIV1_DIV_CLK_SYS2BELL_CTRL_SHIFT                                0
#define NC_CLKDIV1_DIV_CLK_SYS2BELL_CTRL_MASK                                 0x0000003f
#define NC_CLKDIV1_SC_GT_CLK_SYS2BELL_CTRL_SHIFT                              6
#define NC_CLKDIV1_SC_GT_CLK_SYS2BELL_CTRL_MASK                               0x00000040
#define NC_CLKDIV1_DIV_CLK_NPU_VDSP_CORE_SHIFT                                7
#define NC_CLKDIV1_DIV_CLK_NPU_VDSP_CORE_MASK                                 0x00001f80
#define NC_CLKDIV1_SC_GT_CLK_NPU_VDSP_CORE_SHIFT                              13
#define NC_CLKDIV1_SC_GT_CLK_NPU_VDSP_CORE_MASK                               0x00002000
#define NC_CLKDIV2                 0x30d8
#define NC_CLKDIV2_DIV_CLK_SYS2MCU_FUNC_SHIFT                                 0
#define NC_CLKDIV2_DIV_CLK_SYS2MCU_FUNC_MASK                                  0x0000003f
#define NC_CLKDIV2_SC_GT_CLK_SYS2MCU_FUNC_SHIFT                               6
#define NC_CLKDIV2_SC_GT_CLK_SYS2MCU_FUNC_MASK                                0x00000040
#define NC_CLKDIV3                 0x30dc
#define NC_CLKDIV3_DIV_CLK_NPU_MCU_SYSTICK_SHIFT                              0
#define NC_CLKDIV3_DIV_CLK_NPU_MCU_SYSTICK_MASK                               0x0000003f
#define NC_CLKDIV3_SC_GT_CLK_NPU_MCU_SYSTICK_SYS_SHIFT                        6
#define NC_CLKDIV3_SC_GT_CLK_NPU_MCU_SYSTICK_SYS_MASK                         0x00000040
#define NC_CLKDIV3_DIV_CLK_NPU_MCU_SYSTICK_LPPLL_SHIFT                        7
#define NC_CLKDIV3_DIV_CLK_NPU_MCU_SYSTICK_LPPLL_MASK                         0x00001f80
#define NC_CLKDIV3_SC_GT_CLK_NPU_MCU_SYSTICK_LPPLL_DIV_SHIFT                  13
#define NC_CLKDIV3_SC_GT_CLK_NPU_MCU_SYSTICK_LPPLL_DIV_MASK                   0x00002000
#define NC_CLKDIV4                 0x30e0
#define NC_CLKDIV4_DIV_CLK_NPU_SUBSYS_CFG_SHIFT                               0
#define NC_CLKDIV4_DIV_CLK_NPU_SUBSYS_CFG_MASK                                0x0000003f
#define NC_CLKDIV4_DIV_CLK_NPU_NOC_DATA_SHIFT                                 7
#define NC_CLKDIV4_DIV_CLK_NPU_NOC_DATA_MASK                                  0x00001f80
#define NC_CLKDIV4_SC_GT_CLK_NPU_NOC_DATA_SHIFT                               13
#define NC_CLKDIV4_SC_GT_CLK_NPU_NOC_DATA_MASK                                0x00002000
#define NC_CLKDIV5                 0x30e4
#define NC_CLKDIV5_DIV_CLK_NPU_HPM_SHIFT                                      0
#define NC_CLKDIV5_DIV_CLK_NPU_HPM_MASK                                       0x0000003f
#define NC_CLKDIV5_SC_GT_CLK_NPU_HPM_SHIFT                                    6
#define NC_CLKDIV5_SC_GT_CLK_NPU_HPM_MASK                                     0x00000040
#define NC_CLKDIV5_DIV_CLK_NPU_DPM_SHIFT                                      7
#define NC_CLKDIV5_DIV_CLK_NPU_DPM_MASK                                       0x00001f80
#define NC_CLKDIV5_SC_GT_CLK_NPU_DPM_SHIFT                                    13
#define NC_CLKDIV5_SC_GT_CLK_NPU_DPM_MASK                                     0x00002000
#define NC_CLKDIV6                 0x30e8
#define NC_CLKDIV6_DIV_CLK_NPU_TIMER0_LPPLL_SHIFT                             0
#define NC_CLKDIV6_DIV_CLK_NPU_TIMER0_LPPLL_MASK                              0x0000003f
#define NC_CLKDIV6_SC_GT_CLK_NPU_TIMER0_LPPLL_SHIFT                           6
#define NC_CLKDIV6_SC_GT_CLK_NPU_TIMER0_LPPLL_MASK                            0x00000040
#define NC_CLKDIV6_DIV_CLK_NPU_TIMER0_SYS_SHIFT                               7
#define NC_CLKDIV6_DIV_CLK_NPU_TIMER0_SYS_MASK                                0x00001f80
#define NC_CLKDIV6_SC_GT_CLK_NPU_TIMER0_SYS_SHIFT                             13
#define NC_CLKDIV6_SC_GT_CLK_NPU_TIMER0_SYS_MASK                              0x00002000
#define NC_CLKDIV7                 0x30ec
#define NC_CLKDIV7_DIV_CLK_NPU_CORE_VDCS_TEST_SHIFT                           0
#define NC_CLKDIV7_DIV_CLK_NPU_CORE_VDCS_TEST_MASK                            0x0000003f
#define NC_CLKDIV7_SC_GT_CLK_NPU_CORE_VDCS_TEST_SHIFT                         6
#define NC_CLKDIV7_SC_GT_CLK_NPU_CORE_VDCS_TEST_MASK                          0x00000040
#define NC_CLKDIV7_DIV_CLK_NPU_VDSP_VDCS_TEST_SHIFT                           7
#define NC_CLKDIV7_DIV_CLK_NPU_VDSP_VDCS_TEST_MASK                            0x00001f80
#define NC_CLKDIV7_SC_GT_CLK_NPU_VDSP_VDCS_TEST_SHIFT                         13
#define NC_CLKDIV7_SC_GT_CLK_NPU_VDSP_VDCS_TEST_MASK                          0x00002000
#define NC_CLKDIV8                 0x30f0
#define NC_CLKDIV8_DIV_CLK_NPU_CORE_PLL_TEST_SHIFT                            0
#define NC_CLKDIV8_DIV_CLK_NPU_CORE_PLL_TEST_MASK                             0x0000003f
#define NC_CLKDIV8_SC_GT_CLK_NPU_CORE_PLL_TEST_SHIFT                          6
#define NC_CLKDIV8_SC_GT_CLK_NPU_CORE_PLL_TEST_MASK                           0x00000040
#define NC_CLKDIV8_DIV_CLK_NPU_VDSP_PLL_TEST_SHIFT                            7
#define NC_CLKDIV8_DIV_CLK_NPU_VDSP_PLL_TEST_MASK                             0x00001f80
#define NC_CLKDIV8_SC_GT_CLK_NPU_VDSP_PLL_TEST_SHIFT                          13
#define NC_CLKDIV8_SC_GT_CLK_NPU_VDSP_PLL_TEST_MASK                           0x00002000
#define NC_CLKSEL0                 0x30f4
#define NC_CLKSEL0_SEL_CLK_SYS2BELL_CU_SHIFT                                  0
#define NC_CLKSEL0_SEL_CLK_SYS2BELL_CU_MASK                                   0x00000003
#define NC_CLKSEL0_SEL_CLK_NPU_VDSP_CORE_SHIFT                                2
#define NC_CLKSEL0_SEL_CLK_NPU_VDSP_CORE_MASK                                 0x0000000c
#define NC_CLKSEL0_SEL_CLK_SYS2MCU_FUNC_SHIFT                                 5
#define NC_CLKSEL0_SEL_CLK_SYS2MCU_FUNC_MASK                                  0x00000060
#define NC_CLKSEL0_SEL_CLK_NPU_NOC_DATA_SHIFT                                 7
#define NC_CLKSEL0_SEL_CLK_NPU_NOC_DATA_MASK                                  0x00000180
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER0_POST_SHIFT                              9
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER0_POST_MASK                               0x00000200
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER1_POST_SHIFT                              10
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER1_POST_MASK                               0x00000400
#define NC_CLKSEL0_SEL_NPU_PLL_TEST_SHIFT                                     11
#define NC_CLKSEL0_SEL_NPU_PLL_TEST_MASK                                      0x00001800
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER0_PRE_SHIFT                               13
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER0_PRE_MASK                                0x00002000
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER1_PRE_SHIFT                               14
#define NC_CLKSEL0_SEL_CLK_NPU_TIMER1_PRE_MASK                                0x00004000
#define NC_CLKSEL0_SEL_CLK_NPU_UART_SHIFT                                     15
#define NC_CLKSEL0_SEL_CLK_NPU_UART_MASK                                      0x00008000
#define NC_CLKSEL1                 0x30f8
#define NC_CLKSEL1_SEL_CLK_SYS2MCU_SYSTICK_SHIFT                              0
#define NC_CLKSEL1_SEL_CLK_SYS2MCU_SYSTICK_MASK                               0x00000001
#define NC_CLKST6                  0x3100
#define NC_CLKST6_SW_ACK_CLK_NPU_NOC_DATA_SW_SHIFT                            0
#define NC_CLKST6_SW_ACK_CLK_NPU_NOC_DATA_SW_MASK                             0x00000007
#define NC_CLKST6_SW_ACK_CLK_SYS2MCU_FUSW_SHIFT                               3
#define NC_CLKST6_SW_ACK_CLK_SYS2MCU_FUSW_MASK                                0x00000038
#define NC_CLKST6_SW_ACK_CLK_NPU_VDSP_CORE_SW_SHIFT                           6
#define NC_CLKST6_SW_ACK_CLK_NPU_VDSP_CORE_SW_MASK                            0x000001c0
#define NC_CLKST6_SW_ACK_CLK_SYS2BELL_CU_SW_SHIFT                             9
#define NC_CLKST6_SW_ACK_CLK_SYS2BELL_CU_SW_MASK                              0x00000e00
#define NC_CLKST7                  0x3104
#define NC_CLKST7_DIV_DONE_CLK_NPU_HPM_SHIFT                                  2
#define NC_CLKST7_DIV_DONE_CLK_NPU_HPM_MASK                                   0x00000004
#define NC_CLKST7_DIV_DONE_CLK_NPU_DPM_SHIFT                                  3
#define NC_CLKST7_DIV_DONE_CLK_NPU_DPM_MASK                                   0x00000008
#define NC_CLKST7_DIV_DONE_CLK_NPU_SUBSYS_CFG_SHIFT                           4
#define NC_CLKST7_DIV_DONE_CLK_NPU_SUBSYS_CFG_MASK                            0x00000010
#define NC_CLKST7_DIV_DONE_CLK_NPU_NOC_DATA_SHIFT                             5
#define NC_CLKST7_DIV_DONE_CLK_NPU_NOC_DATA_MASK                              0x00000020
#define NC_CLKST7_DIV_DONE_CLK_SYS2MCU_FUNC_SHIFT                             7
#define NC_CLKST7_DIV_DONE_CLK_SYS2MCU_FUNC_MASK                              0x00000080
#define NC_CLKST7_DIV_DONE_CLK_NPU_VDSP_CORE_SHIFT                            8
#define NC_CLKST7_DIV_DONE_CLK_NPU_VDSP_CORE_MASK                             0x00000100
#define NC_CLKST7_DIV_DONE_CLK_SYS2BELL_CTRL_SHIFT                            9
#define NC_CLKST7_DIV_DONE_CLK_SYS2BELL_CTRL_MASK                             0x00000200
#define NC_CLKST7_DIV_DONE_CLK_NPU_CUB_BUS_SHIFT                              10
#define NC_CLKST7_DIV_DONE_CLK_NPU_CUB_BUS_MASK                               0x00000400
#define NC_CLKST7_DIV_DONE_CLK_SYS2BELL_CU_SHIFT                              11
#define NC_CLKST7_DIV_DONE_CLK_SYS2BELL_CU_MASK                               0x00000800
#define NC_CLKST7_DIV_DONE_CLK_NPU_MCU_SYSTICK_SYS_DIV_SHIFT                  12
#define NC_CLKST7_DIV_DONE_CLK_NPU_MCU_SYSTICK_SYS_DIV_MASK                   0x00001000
#define NC_CLKST7_DIV_DONE_CLK_NPU_MCU_SYSTICK_LPPLL_DIV_SHIFT                13
#define NC_CLKST7_DIV_DONE_CLK_NPU_MCU_SYSTICK_LPPLL_DIV_MASK                 0x00002000
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER1_LPPLL_DIV_SHIFT                     14
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER1_LPPLL_DIV_MASK                      0x00004000
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER1_SYS_DIV_SHIFT                       15
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER1_SYS_DIV_MASK                        0x00008000
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER0_SYS_DIV_SHIFT                       16
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER0_SYS_DIV_MASK                        0x00010000
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER0_LPPLL_DIV_SHIFT                     17
#define NC_CLKST7_DIV_DONE_CLK_NPU_TIMER0_LPPLL_DIV_MASK                      0x00020000
#define NC_CLKST7_DIV_DONE_CLK_NPU_UART_LPPLL_DIV_SHIFT                       18
#define NC_CLKST7_DIV_DONE_CLK_NPU_UART_LPPLL_DIV_MASK                        0x00040000
#define NC_PLL_VOTE_CFG_CORE       0x3150
#define NC_PLL_VOTE_CFG_CORE_PLL_FSM_BYPASS_CORE_SHIFT                        0
#define NC_PLL_VOTE_CFG_CORE_PLL_FSM_BYPASS_CORE_MASK                         0x00000001
#define NC_PLL_VOTE_CFG_CORE_PLL_LOCK_TIMEOUT_CORE_SHIFT                      1
#define NC_PLL_VOTE_CFG_CORE_PLL_LOCK_TIMEOUT_CORE_MASK                       0x000003fe
#define NC_PLL_VOTE_CFG_CORE_PLL_RETRY_TIMES_CFG_CORE_SHIFT                   10
#define NC_PLL_VOTE_CFG_CORE_PLL_RETRY_TIMES_CFG_CORE_MASK                    0x00001c00
#define NC_PLL_VOTE_CFG_CORE_PLL_FSM_EN_CORE_SHIFT                            13
#define NC_PLL_VOTE_CFG_CORE_PLL_FSM_EN_CORE_MASK                             0x00002000
#define NC_PLL_VOTE_CFG_CORE_PLL_CFG_RSV0_CORE_SHIFT                          14
#define NC_PLL_VOTE_CFG_CORE_PLL_CFG_RSV0_CORE_MASK                           0xffffc000
#define NC_PLL_PRESS_TEST_CORE     0x3154
#define NC_PLL_PRESS_TEST_CORE_PLL_PRESS_TEST_EN_CORE_SHIFT                   0
#define NC_PLL_PRESS_TEST_CORE_PLL_PRESS_TEST_EN_CORE_MASK                    0x00000001
#define NC_PLL_PRESS_TEST_CORE_PLL_PRESS_TEST_TIMES_CORE_SHIFT                1
#define NC_PLL_PRESS_TEST_CORE_PLL_PRESS_TEST_TIMES_CORE_MASK                 0x01fffffe
#define NC_PLL_PRESS_TEST_CORE_PLL_CFG_RSV1_CORE_SHIFT                        25
#define NC_PLL_PRESS_TEST_CORE_PLL_CFG_RSV1_CORE_MASK                         0xfe000000
#define NC_PLL_ERR_BOOT_CNT_CORE   0x3158
#define NC_PLL_ERR_BOOT_CNT_CORE_PLL_ERR_BOOT_CNT_CORE_SHIFT                  0
#define NC_PLL_ERR_BOOT_CNT_CORE_PLL_ERR_BOOT_CNT_CORE_MASK                   0x00ffffff
#define NC_PLL_ERR_BOOT_CNT_CORE_PLL_PRESS_TEST_END_CORE_SHIFT                24
#define NC_PLL_ERR_BOOT_CNT_CORE_PLL_PRESS_TEST_END_CORE_MASK                 0x01000000
#define NC_PLL_VOTE_MASK_CORE      0x315c
#define NC_PLL_VOTE_MASK_CORE_PLL_HW_VOTE_MASK_CORE_SHIFT                     0
#define NC_PLL_VOTE_MASK_CORE_PLL_HW_VOTE_MASK_CORE_MASK                      0x000000ff
#define NC_PLL_VOTE_MASK_CORE_PLL_SFT_VOTE_MASK_CORE_SHIFT                    8
#define NC_PLL_VOTE_MASK_CORE_PLL_SFT_VOTE_MASK_CORE_MASK                     0x0000ff00
#define NC_PLL_VOTE_MASK_CORE_PLL_CFG_RSV2_CORE_SHIFT                         16
#define NC_PLL_VOTE_MASK_CORE_PLL_CFG_RSV2_CORE_MASK                          0xffff0000
#define NC_PLL_VOTE_EN_CORE        0x3160
#define NC_PLL_VOTE_EN_CORE_PLL_VOTE_EN_CORE_SHIFT                            0
#define NC_PLL_VOTE_EN_CORE_PLL_VOTE_EN_CORE_MASK                             0x000000ff
#define NC_PLL_VOTE_BYPASS_CORE    0x3164
#define NC_PLL_VOTE_BYPASS_CORE_PLL_VOTE_BYPASS_CORE_SHIFT                    0
#define NC_PLL_VOTE_BYPASS_CORE_PLL_VOTE_BYPASS_CORE_MASK                     0x000000ff
#define NC_PLL_VOTE_GT_CORE        0x3168
#define NC_PLL_VOTE_GT_CORE_PLL_VOTE_GT_CORE_SHIFT                            0
#define NC_PLL_VOTE_GT_CORE_PLL_VOTE_GT_CORE_MASK                             0x000000ff
#define NC_PLL_SSMOD_CFG_CORE      0x316c
#define NC_PLL_SSMOD_CFG_CORE_PLL_SSMOD_EN_CORE_SHIFT                         0
#define NC_PLL_SSMOD_CFG_CORE_PLL_SSMOD_EN_CORE_MASK                          0x00000001
#define NC_PLL_SSMOD_CFG_CORE_PLL_DIVVAL_CORE_SHIFT                           1
#define NC_PLL_SSMOD_CFG_CORE_PLL_DIVVAL_CORE_MASK                            0x0000007e
#define NC_PLL_SSMOD_CFG_CORE_PLL_SPREAD_CORE_SHIFT                           7
#define NC_PLL_SSMOD_CFG_CORE_PLL_SPREAD_CORE_MASK                            0x00000f80
#define NC_PLL_SSMOD_CFG_CORE_PLL_DOWNSPREAD_CORE_SHIFT                       12
#define NC_PLL_SSMOD_CFG_CORE_PLL_DOWNSPREAD_CORE_MASK                        0x00001000
#define NC_PLL_SSMOD_CFG_CORE_PLL_CFG_RSV3_CORE_SHIFT                         13
#define NC_PLL_SSMOD_CFG_CORE_PLL_CFG_RSV3_CORE_MASK                          0xffffe000
#define NC_PLL_CTRL0_CORE          0x3170
#define NC_PLL_CTRL0_CORE_PLL_EN_CORE_SHIFT                                   0
#define NC_PLL_CTRL0_CORE_PLL_EN_CORE_MASK                                    0x00000001
#define NC_PLL_CTRL0_CORE_PLL_BYPASS_CORE_SHIFT                               1
#define NC_PLL_CTRL0_CORE_PLL_BYPASS_CORE_MASK                                0x00000002
#define NC_PLL_CTRL0_CORE_PLL_REFDIV_CORE_SHIFT                               2
#define NC_PLL_CTRL0_CORE_PLL_REFDIV_CORE_MASK                                0x000000fc
#define NC_PLL_CTRL0_CORE_PLL_FBDIV_CORE_SHIFT                                8
#define NC_PLL_CTRL0_CORE_PLL_FBDIV_CORE_MASK                                 0x000fff00
#define NC_PLL_CTRL0_CORE_PLL_POSTDIV1_CORE_SHIFT                             20
#define NC_PLL_CTRL0_CORE_PLL_POSTDIV1_CORE_MASK                              0x00700000
#define NC_PLL_CTRL0_CORE_PLL_POSTDIV2_CORE_SHIFT                             23
#define NC_PLL_CTRL0_CORE_PLL_POSTDIV2_CORE_MASK                              0x03800000
#define NC_PLL_CTRL0_CORE_PLL_CFG_VALID_CORE_SHIFT                            26
#define NC_PLL_CTRL0_CORE_PLL_CFG_VALID_CORE_MASK                             0x04000000
#define NC_PLL_CTRL0_CORE_PLL_GT_CORE_SHIFT                                   27
#define NC_PLL_CTRL0_CORE_PLL_GT_CORE_MASK                                    0x08000000
#define NC_PLL_CTRL0_CORE_PLL_CFG_RSV4_CORE_SHIFT                             28
#define NC_PLL_CTRL0_CORE_PLL_CFG_RSV4_CORE_MASK                              0xf0000000
#define NC_PLL_CTRL1_CORE          0x3174
#define NC_PLL_CTRL1_CORE_PLL_FRAC_CORE_SHIFT                                 0
#define NC_PLL_CTRL1_CORE_PLL_FRAC_CORE_MASK                                  0x00ffffff
#define NC_PLL_CTRL1_CORE_PLL_DSM_EN_CORE_SHIFT                               24
#define NC_PLL_CTRL1_CORE_PLL_DSM_EN_CORE_MASK                                0x01000000
#define NC_PLL_CTRL1_CORE_PLL_DACEN_CORE_SHIFT                                25
#define NC_PLL_CTRL1_CORE_PLL_DACEN_CORE_MASK                                 0x02000000
#define NC_PLL_CTRL1_CORE_PLL_CFG_RSV5_CORE_SHIFT                             26
#define NC_PLL_CTRL1_CORE_PLL_CFG_RSV5_CORE_MASK                              0xfc000000
#define NC_PLL_DEBUG_CORE          0x3178
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALBYP_CORE_SHIFT                         0
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALBYP_CORE_MASK                          0x00000001
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALCNT_CORE_SHIFT                         1
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALCNT_CORE_MASK                          0x0000000e
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALEN_CORE_SHIFT                          4
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALEN_CORE_MASK                           0x00000010
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALIN_CORE_SHIFT                          5
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALIN_CORE_MASK                           0x0001ffe0
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALRSTN_CORE_SHIFT                        17
#define NC_PLL_DEBUG_CORE_PLL_OFFSETCALRSTN_CORE_MASK                         0x00020000
#define NC_PLL_DEBUG_CORE_PLL_OFFSETFASTCAL_CORE_SHIFT                        18
#define NC_PLL_DEBUG_CORE_PLL_OFFSETFASTCAL_CORE_MASK                         0x00040000
#define NC_PLL_DEBUG_CORE_PLL_CFG_RSV6_CORE_SHIFT                             19
#define NC_PLL_DEBUG_CORE_PLL_CFG_RSV6_CORE_MASK                              0xfff80000
#define NC_PLL_DEBUG_STATE_CORE    0x317c
#define NC_PLL_DEBUG_STATE_CORE_PLL_EN_STATE_CORE_SHIFT                       0
#define NC_PLL_DEBUG_STATE_CORE_PLL_EN_STATE_CORE_MASK                        0x00000001
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALOUT_CORE_SHIFT                   1
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALOUT_CORE_MASK                    0x00001ffe
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALLOCK_CORE_SHIFT                  13
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALLOCK_CORE_MASK                   0x00002000
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALOVF_CORE_SHIFT                   14
#define NC_PLL_DEBUG_STATE_CORE_PLL_OFFSETCALOVF_CORE_MASK                    0x00004000
#define NC_PLL_DEBUG_STATE_CORE_PLL_FSM_CUR_STATE_CORE_SHIFT                  15
#define NC_PLL_DEBUG_STATE_CORE_PLL_FSM_CUR_STATE_CORE_MASK                   0x00078000
#define NC_PLL_DEBUG_STATE_CORE_PLL_RETRY_TIMES_CNT_CORE_SHIFT                19
#define NC_PLL_DEBUG_STATE_CORE_PLL_RETRY_TIMES_CNT_CORE_MASK                 0x00380000
#define NC_PLL_DEBUG_STATE_CORE_ST_CLK_PLL_CORE_SHIFT                         22
#define NC_PLL_DEBUG_STATE_CORE_ST_CLK_PLL_CORE_MASK                          0x00400000
#define NC_PLL_VOTE_CFG_VDSP       0x3180
#define NC_PLL_VOTE_CFG_VDSP_PLL_FSM_BYPASS_VDSP_SHIFT                        0
#define NC_PLL_VOTE_CFG_VDSP_PLL_FSM_BYPASS_VDSP_MASK                         0x00000001
#define NC_PLL_VOTE_CFG_VDSP_PLL_LOCK_TIMEOUT_VDSP_SHIFT                      1
#define NC_PLL_VOTE_CFG_VDSP_PLL_LOCK_TIMEOUT_VDSP_MASK                       0x000003fe
#define NC_PLL_VOTE_CFG_VDSP_PLL_RETRY_TIMES_CFG_VDSP_SHIFT                   10
#define NC_PLL_VOTE_CFG_VDSP_PLL_RETRY_TIMES_CFG_VDSP_MASK                    0x00001c00
#define NC_PLL_VOTE_CFG_VDSP_PLL_FSM_EN_VDSP_SHIFT                            13
#define NC_PLL_VOTE_CFG_VDSP_PLL_FSM_EN_VDSP_MASK                             0x00002000
#define NC_PLL_VOTE_CFG_VDSP_PLL_CFG_RSV0_VDSP_SHIFT                          14
#define NC_PLL_VOTE_CFG_VDSP_PLL_CFG_RSV0_VDSP_MASK                           0xffffc000
#define NC_PLL_PRESS_TEST_VDSP     0x3184
#define NC_PLL_PRESS_TEST_VDSP_PLL_PRESS_TEST_EN_VDSP_SHIFT                   0
#define NC_PLL_PRESS_TEST_VDSP_PLL_PRESS_TEST_EN_VDSP_MASK                    0x00000001
#define NC_PLL_PRESS_TEST_VDSP_PLL_PRESS_TEST_TIMES_VDSP_SHIFT                1
#define NC_PLL_PRESS_TEST_VDSP_PLL_PRESS_TEST_TIMES_VDSP_MASK                 0x01fffffe
#define NC_PLL_PRESS_TEST_VDSP_PLL_CFG_RSV1_VDSP_SHIFT                        25
#define NC_PLL_PRESS_TEST_VDSP_PLL_CFG_RSV1_VDSP_MASK                         0xfe000000
#define NC_PLL_ERR_BOOT_CNT_VDSP   0x3188
#define NC_PLL_ERR_BOOT_CNT_VDSP_PLL_ERR_BOOT_CNT_VDSP_SHIFT                  0
#define NC_PLL_ERR_BOOT_CNT_VDSP_PLL_ERR_BOOT_CNT_VDSP_MASK                   0x00ffffff
#define NC_PLL_ERR_BOOT_CNT_VDSP_PLL_PRESS_TEST_END_VDSP_SHIFT                24
#define NC_PLL_ERR_BOOT_CNT_VDSP_PLL_PRESS_TEST_END_VDSP_MASK                 0x01000000
#define NC_PLL_VOTE_MASK_VDSP      0x318c
#define NC_PLL_VOTE_MASK_VDSP_PLL_HW_VOTE_MASK_VDSP_SHIFT                     0
#define NC_PLL_VOTE_MASK_VDSP_PLL_HW_VOTE_MASK_VDSP_MASK                      0x000000ff
#define NC_PLL_VOTE_MASK_VDSP_PLL_SFT_VOTE_MASK_VDSP_SHIFT                    8
#define NC_PLL_VOTE_MASK_VDSP_PLL_SFT_VOTE_MASK_VDSP_MASK                     0x0000ff00
#define NC_PLL_VOTE_MASK_VDSP_PLL_CFG_RSV2_VDSP_SHIFT                         16
#define NC_PLL_VOTE_MASK_VDSP_PLL_CFG_RSV2_VDSP_MASK                          0xffff0000
#define NC_PLL_VOTE_EN_VDSP        0x3190
#define NC_PLL_VOTE_EN_VDSP_PLL_VOTE_EN_VDSP_SHIFT                            0
#define NC_PLL_VOTE_EN_VDSP_PLL_VOTE_EN_VDSP_MASK                             0x000000ff
#define NC_PLL_VOTE_BYPASS_VDSP    0x3194
#define NC_PLL_VOTE_BYPASS_VDSP_PLL_VOTE_BYPASS_VDSP_SHIFT                    0
#define NC_PLL_VOTE_BYPASS_VDSP_PLL_VOTE_BYPASS_VDSP_MASK                     0x000000ff
#define NC_PLL_VOTE_GT_VDSP        0x3198
#define NC_PLL_VOTE_GT_VDSP_PLL_VOTE_GT_VDSP_SHIFT                            0
#define NC_PLL_VOTE_GT_VDSP_PLL_VOTE_GT_VDSP_MASK                             0x000000ff
#define NC_PLL_SSMOD_CFG_VDSP      0x319c
#define NC_PLL_SSMOD_CFG_VDSP_PLL_SSMOD_EN_VDSP_SHIFT                         0
#define NC_PLL_SSMOD_CFG_VDSP_PLL_SSMOD_EN_VDSP_MASK                          0x00000001
#define NC_PLL_SSMOD_CFG_VDSP_PLL_DIVVAL_VDSP_SHIFT                           1
#define NC_PLL_SSMOD_CFG_VDSP_PLL_DIVVAL_VDSP_MASK                            0x0000007e
#define NC_PLL_SSMOD_CFG_VDSP_PLL_SPREAD_VDSP_SHIFT                           7
#define NC_PLL_SSMOD_CFG_VDSP_PLL_SPREAD_VDSP_MASK                            0x00000f80
#define NC_PLL_SSMOD_CFG_VDSP_PLL_DOWNSPREAD_VDSP_SHIFT                       12
#define NC_PLL_SSMOD_CFG_VDSP_PLL_DOWNSPREAD_VDSP_MASK                        0x00001000
#define NC_PLL_SSMOD_CFG_VDSP_PLL_CFG_RSV3_VDSP_SHIFT                         13
#define NC_PLL_SSMOD_CFG_VDSP_PLL_CFG_RSV3_VDSP_MASK                          0xffffe000
#define NC_PLL_CTRL0_VDSP          0x31a0
#define NC_PLL_CTRL0_VDSP_PLL_EN_VDSP_SHIFT                                   0
#define NC_PLL_CTRL0_VDSP_PLL_EN_VDSP_MASK                                    0x00000001
#define NC_PLL_CTRL0_VDSP_PLL_BYPASS_VDSP_SHIFT                               1
#define NC_PLL_CTRL0_VDSP_PLL_BYPASS_VDSP_MASK                                0x00000002
#define NC_PLL_CTRL0_VDSP_PLL_REFDIV_VDSP_SHIFT                               2
#define NC_PLL_CTRL0_VDSP_PLL_REFDIV_VDSP_MASK                                0x000000fc
#define NC_PLL_CTRL0_VDSP_PLL_FBDIV_VDSP_SHIFT                                8
#define NC_PLL_CTRL0_VDSP_PLL_FBDIV_VDSP_MASK                                 0x000fff00
#define NC_PLL_CTRL0_VDSP_PLL_POSTDIV1_VDSP_SHIFT                             20
#define NC_PLL_CTRL0_VDSP_PLL_POSTDIV1_VDSP_MASK                              0x00700000
#define NC_PLL_CTRL0_VDSP_PLL_POSTDIV2_VDSP_SHIFT                             23
#define NC_PLL_CTRL0_VDSP_PLL_POSTDIV2_VDSP_MASK                              0x03800000
#define NC_PLL_CTRL0_VDSP_PLL_CFG_VALID_VDSP_SHIFT                            26
#define NC_PLL_CTRL0_VDSP_PLL_CFG_VALID_VDSP_MASK                             0x04000000
#define NC_PLL_CTRL0_VDSP_PLL_GT_VDSP_SHIFT                                   27
#define NC_PLL_CTRL0_VDSP_PLL_GT_VDSP_MASK                                    0x08000000
#define NC_PLL_CTRL0_VDSP_PLL_CFG_RSV4_VDSP_SHIFT                             28
#define NC_PLL_CTRL0_VDSP_PLL_CFG_RSV4_VDSP_MASK                              0xf0000000
#define NC_PLL_CTRL1_VDSP          0x31a4
#define NC_PLL_CTRL1_VDSP_PLL_FRAC_VDSP_SHIFT                                 0
#define NC_PLL_CTRL1_VDSP_PLL_FRAC_VDSP_MASK                                  0x00ffffff
#define NC_PLL_CTRL1_VDSP_PLL_DSM_EN_VDSP_SHIFT                               24
#define NC_PLL_CTRL1_VDSP_PLL_DSM_EN_VDSP_MASK                                0x01000000
#define NC_PLL_CTRL1_VDSP_PLL_DACEN_VDSP_SHIFT                                25
#define NC_PLL_CTRL1_VDSP_PLL_DACEN_VDSP_MASK                                 0x02000000
#define NC_PLL_CTRL1_VDSP_PLL_CFG_RSV5_VDSP_SHIFT                             26
#define NC_PLL_CTRL1_VDSP_PLL_CFG_RSV5_VDSP_MASK                              0xfc000000
#define NC_PLL_DEBUG_VDSP          0x31a8
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALBYP_VDSP_SHIFT                         0
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALBYP_VDSP_MASK                          0x00000001
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALCNT_VDSP_SHIFT                         1
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALCNT_VDSP_MASK                          0x0000000e
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALEN_VDSP_SHIFT                          4
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALEN_VDSP_MASK                           0x00000010
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALIN_VDSP_SHIFT                          5
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALIN_VDSP_MASK                           0x0001ffe0
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALRSTN_VDSP_SHIFT                        17
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETCALRSTN_VDSP_MASK                         0x00020000
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETFASTCAL_VDSP_SHIFT                        18
#define NC_PLL_DEBUG_VDSP_PLL_OFFSETFASTCAL_VDSP_MASK                         0x00040000
#define NC_PLL_DEBUG_VDSP_PLL_CFG_RSV6_VDSP_SHIFT                             19
#define NC_PLL_DEBUG_VDSP_PLL_CFG_RSV6_VDSP_MASK                              0xfff80000
#define NC_PLL_DEBUG_STATE_VDSP    0x31ac
#define NC_PLL_DEBUG_STATE_VDSP_PLL_EN_STATE_VDSP_SHIFT                       0
#define NC_PLL_DEBUG_STATE_VDSP_PLL_EN_STATE_VDSP_MASK                        0x00000001
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALOUT_VDSP_SHIFT                   1
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALOUT_VDSP_MASK                    0x00001ffe
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALLOCK_VDSP_SHIFT                  13
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALLOCK_VDSP_MASK                   0x00002000
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALOVF_VDSP_SHIFT                   14
#define NC_PLL_DEBUG_STATE_VDSP_PLL_OFFSETCALOVF_VDSP_MASK                    0x00004000
#define NC_PLL_DEBUG_STATE_VDSP_PLL_FSM_CUR_STATE_VDSP_SHIFT                  15
#define NC_PLL_DEBUG_STATE_VDSP_PLL_FSM_CUR_STATE_VDSP_MASK                   0x00078000
#define NC_PLL_DEBUG_STATE_VDSP_PLL_RETRY_TIMES_CNT_VDSP_SHIFT                19
#define NC_PLL_DEBUG_STATE_VDSP_PLL_RETRY_TIMES_CNT_VDSP_MASK                 0x00380000
#define NC_PLL_DEBUG_STATE_VDSP_ST_CLK_PLL_VDSP_SHIFT                         22
#define NC_PLL_DEBUG_STATE_VDSP_ST_CLK_PLL_VDSP_MASK                          0x00400000
#define NC_HPM0_CFG_0              0x31c0
#define NC_HPM0_CFG_0_HPM0_RO_EN_SHIFT                                        0
#define NC_HPM0_CFG_0_HPM0_RO_EN_MASK                                         0x00000001
#define NC_HPM0_CFG_0_HPM0_RO_SEL_SHIFT                                       1
#define NC_HPM0_CFG_0_HPM0_RO_SEL_MASK                                        0x0000001e
#define NC_HPM0_CFG_0_HPM0_RO_CLK_DIV_SHIFT                                   5
#define NC_HPM0_CFG_0_HPM0_RO_CLK_DIV_MASK                                    0x000000e0
#define NC_HPM0_CFG_0_HPM0_AGING_EN_SHIFT                                     8
#define NC_HPM0_CFG_0_HPM0_AGING_EN_MASK                                      0x00000100
#define NC_HPM0_DOUT               0x31c4
#define NC_HPM0_DOUT_HPM0_DOUT_SHIFT                                          0
#define NC_HPM0_DOUT_HPM0_DOUT_MASK                                           0x0000ffff
#define NC_HPM0_DOUT_HPM0_DATA_VLD_SHIFT                                      16
#define NC_HPM0_DOUT_HPM0_DATA_VLD_MASK                                       0x00010000
#define NC_HPM1_CFG_0              0x31c8
#define NC_HPM1_CFG_0_HPM1_RO_EN_SHIFT                                        0
#define NC_HPM1_CFG_0_HPM1_RO_EN_MASK                                         0x00000001
#define NC_HPM1_CFG_0_HPM1_RO_SEL_SHIFT                                       1
#define NC_HPM1_CFG_0_HPM1_RO_SEL_MASK                                        0x0000001e
#define NC_HPM1_CFG_0_HPM1_RO_CLK_DIV_SHIFT                                   5
#define NC_HPM1_CFG_0_HPM1_RO_CLK_DIV_MASK                                    0x000000e0
#define NC_HPM1_CFG_0_HPM1_AGING_EN_SHIFT                                     8
#define NC_HPM1_CFG_0_HPM1_AGING_EN_MASK                                      0x00000100
#define NC_HPM1_DOUT               0x31cc
#define NC_HPM1_DOUT_HPM1_DOUT_SHIFT                                          0
#define NC_HPM1_DOUT_HPM1_DOUT_MASK                                           0x0000ffff
#define NC_HPM1_DOUT_HPM1_DATA_VLD_SHIFT                                      16
#define NC_HPM1_DOUT_HPM1_DATA_VLD_MASK                                       0x00010000
#define NC_HPM2_CFG_0              0x31d0
#define NC_HPM2_CFG_0_HPM2_RO_EN_SHIFT                                        0
#define NC_HPM2_CFG_0_HPM2_RO_EN_MASK                                         0x00000001
#define NC_HPM2_CFG_0_HPM2_RO_SEL_SHIFT                                       1
#define NC_HPM2_CFG_0_HPM2_RO_SEL_MASK                                        0x0000001e
#define NC_HPM2_CFG_0_HPM2_RO_CLK_DIV_SHIFT                                   5
#define NC_HPM2_CFG_0_HPM2_RO_CLK_DIV_MASK                                    0x000000e0
#define NC_HPM2_CFG_0_HPM2_AGING_EN_SHIFT                                     8
#define NC_HPM2_CFG_0_HPM2_AGING_EN_MASK                                      0x00000100
#define NC_HPM2_DOUT               0x31d4
#define NC_HPM2_DOUT_HPM2_DOUT_SHIFT                                          0
#define NC_HPM2_DOUT_HPM2_DOUT_MASK                                           0x0000ffff
#define NC_HPM2_DOUT_HPM2_DATA_VLD_SHIFT                                      16
#define NC_HPM2_DOUT_HPM2_DATA_VLD_MASK                                       0x00010000
#define NC_HPM3_CFG_0              0x31d8
#define NC_HPM3_CFG_0_HPM3_RO_EN_SHIFT                                        0
#define NC_HPM3_CFG_0_HPM3_RO_EN_MASK                                         0x00000001
#define NC_HPM3_CFG_0_HPM3_RO_SEL_SHIFT                                       1
#define NC_HPM3_CFG_0_HPM3_RO_SEL_MASK                                        0x0000001e
#define NC_HPM3_CFG_0_HPM3_RO_CLK_DIV_SHIFT                                   5
#define NC_HPM3_CFG_0_HPM3_RO_CLK_DIV_MASK                                    0x000000e0
#define NC_HPM3_CFG_0_HPM3_AGING_EN_SHIFT                                     8
#define NC_HPM3_CFG_0_HPM3_AGING_EN_MASK                                      0x00000100
#define NC_HPM3_DOUT               0x31dc
#define NC_HPM3_DOUT_HPM3_DOUT_SHIFT                                          0
#define NC_HPM3_DOUT_HPM3_DOUT_MASK                                           0x0000ffff
#define NC_HPM3_DOUT_HPM3_DATA_VLD_SHIFT                                      16
#define NC_HPM3_DOUT_HPM3_DATA_VLD_MASK                                       0x00010000
#define NC_CORE_VDCS_CTRL0         0x3200
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_DROP_EXIT_HOLD_SHIFT                     0
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_DROP_EXIT_HOLD_MASK                      0x000003ff
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CORE_VDCS_BPS_SHIFT                      10
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CORE_VDCS_BPS_MASK                       0x00000400
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_LOCK_BPS_SHIFT                           11
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_LOCK_BPS_MASK                            0x00000800
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_GT_CLK_CORE_VDCS_BPS_SHIFT               12
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_GT_CLK_CORE_VDCS_BPS_MASK                0x00001000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CPU_WFX_BPS_SHIFT                        13
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CPU_WFX_BPS_MASK                         0x00002000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_L2_IDLE_BPS_SHIFT                        14
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_L2_IDLE_BPS_MASK                         0x00004000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_DVFS_EN_BPS_SHIFT                        15
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_DVFS_EN_BPS_MASK                         0x00008000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CPU_LOAD_BPS_SHIFT                       16
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_CPU_LOAD_BPS_MASK                        0x00010000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_VBAT_PROTECT_BPS_SHIFT                   17
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_VBAT_PROTECT_BPS_MASK                    0x00020000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DN_BPS_SHIFT                        18
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DN_BPS_MASK                         0x00040000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DIV_BPS_SHIFT                       19
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DIV_BPS_MASK                        0x00080000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DN_SEL_BPS_SHIFT                    20
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_AFTC_DN_SEL_BPS_MASK                     0x00100000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_PCD_DN_BPS_SHIFT                         21
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_PCD_DN_BPS_MASK                          0x00200000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_OCOT_DN_BPS_SHIFT                        22
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_OCOT_DN_BPS_MASK                         0x00400000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV0_BPS_SHIFT                   23
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV0_BPS_MASK                    0x00800000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV1_BPS_SHIFT                   24
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV1_BPS_MASK                    0x01000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV2_BPS_SHIFT                   25
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV2_BPS_MASK                    0x02000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV3_BPS_SHIFT                   26
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV3_BPS_MASK                    0x04000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV4_BPS_SHIFT                   27
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV4_BPS_MASK                    0x08000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV5_BPS_SHIFT                   28
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV5_BPS_MASK                    0x10000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV6_BPS_SHIFT                   29
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV6_BPS_MASK                    0x20000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV7_BPS_SHIFT                   30
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_FREQ_DN_RSV7_BPS_MASK                    0x40000000
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_PCD_DIV_BPS_SHIFT                        31
#define NC_CORE_VDCS_CTRL0_CORE_VDCS_PCD_DIV_BPS_MASK                         0x80000000
#define NC_CORE_VDCS_CTRL1         0x3204
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_CORE_VDCS_EN_HOLD_SHIFT                  0
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_CORE_VDCS_EN_HOLD_MASK                   0x000003ff
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_VBAT_ECALL_DIV_RATIO_SHIFT               10
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_VBAT_ECALL_DIV_RATIO_MASK                0x0000fc00
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_WFX_CORE_NUM_SHIFT                       16
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_WFX_CORE_NUM_MASK                        0x00030000
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_OCOT_DIV_BPS_SHIFT                       18
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_OCOT_DIV_BPS_MASK                        0x00040000
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_ECALL_FREQ_DN_BPS_SHIFT                  19
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_ECALL_FREQ_DN_BPS_MASK                   0x00080000
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_ECALL_MODE_SEL_SHIFT                     20
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_ECALL_MODE_SEL_MASK                      0x00100000
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_SMOOTH_FREQ_SCALING_BPS_SHIFT            21
#define NC_CORE_VDCS_CTRL1_CORE_VDCS_SMOOTH_FREQ_SCALING_BPS_MASK             0x00200000
#define NC_CORE_VDCS_CTRL1_CORE_CPM_EN_HOLD_THRESHOLD_SHIFT                   22
#define NC_CORE_VDCS_CTRL1_CORE_CPM_EN_HOLD_THRESHOLD_MASK                    0xffc00000
#define NC_CORE_VDCS_CTRL2         0x3208
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_FILTERSEL_SHIFT                       0
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_FILTERSEL_MASK                        0x00000007
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_LOCKDET_COUNTER_SHIFT                 3
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_LOCKDET_COUNTER_MASK                  0x00000018
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_ICPSEL_SHIFT                          5
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_ICPSEL_MASK                           0x00000060
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_FREQSEL_SHIFT                         7
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_FREQSEL_MASK                          0x00000380
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_RESERVED2_SHIFT                       10
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_RESERVED2_MASK                        0x0000fc00
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_LOCKDET_DELAY_SHIFT                      16
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_LOCKDET_DELAY_MASK                       0x00030000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_LOCKDET_PATH_SHIFT                       18
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_LOCKDET_PATH_MASK                        0x000c0000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_BIASSEL_SHIFT                         20
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_BIASSEL_MASK                          0x00700000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_DELAYLINE_RES_SHIFT                   23
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_DELAYLINE_RES_MASK                    0x07800000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_INIT_SEL_SHIFT                        27
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_INIT_SEL_MASK                         0x18000000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_ENABLE_SHIFT                          29
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_ENABLE_MASK                           0x20000000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_CLK_GATING_SHIFT                      30
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_CS_CLK_GATING_MASK                       0x40000000
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_RESERVED2_SHIFT                          31
#define NC_CORE_VDCS_CTRL2_CORE_VDCS_RESERVED2_MASK                           0x80000000
#define NC_CORE_VDCS_CTRL3         0x320c
#define NC_CORE_VDCS_CTRL4         0x3210
#define NC_CORE_VDCS_CTRL4_CORE_VDCS_VD_CLK_DRIVE_EN_SHIFT                    0
#define NC_CORE_VDCS_CTRL4_CORE_VDCS_VD_CLK_DRIVE_EN_MASK                     0x00000001
#define NC_CORE_VDCS_CTRL4_CORE_VDCS_VD_CLK_GATING_SHIFT                      1
#define NC_CORE_VDCS_CTRL4_CORE_VDCS_VD_CLK_GATING_MASK                       0x00000002
#define NC_CORE_VDCS_CTRL4_CORE_CAP_SEL_SHIFT                                 2
#define NC_CORE_VDCS_CTRL4_CORE_CAP_SEL_MASK                                  0x0000000c
#define NC_CORE_VDCS_CTRL4_CORE_CDL_CAP_SEL_SHIFT                             4
#define NC_CORE_VDCS_CTRL4_CORE_CDL_CAP_SEL_MASK                              0x00000010
#define NC_CORE_VDCS_CTRL4_CORE_CPM_DEBUG_EN_SHIFT                            5
#define NC_CORE_VDCS_CTRL4_CORE_CPM_DEBUG_EN_MASK                             0x00000020
#define NC_CORE_VDCS_CTRL4_CORE_DEBUG_THERMO_SEL_SHIFT                        6
#define NC_CORE_VDCS_CTRL4_CORE_DEBUG_THERMO_SEL_MASK                         0x00000040
#define NC_CORE_VDCS_CTRL4_CORE_RESERVED4_SHIFT                               7
#define NC_CORE_VDCS_CTRL4_CORE_RESERVED4_MASK                                0x0000ff80
#define NC_CORE_VDCS_CTRL4_CORE_CS_CLK_EN_TIME_SHIFT                          16
#define NC_CORE_VDCS_CTRL4_CORE_CS_CLK_EN_TIME_MASK                           0xffff0000
#define NC_CORE_VDCS_CTRL5         0x3214
#define NC_CORE_VDCS_CTRL5_CORE_VDCS_DIV2_STATE_TIME_SHIFT                    0
#define NC_CORE_VDCS_CTRL5_CORE_VDCS_DIV2_STATE_TIME_MASK                     0x00000fff
#define NC_CORE_VDCS_CTRL5_CORE_VDCS_DIVN_STATE_TIME_SHIFT                    12
#define NC_CORE_VDCS_CTRL5_CORE_VDCS_DIVN_STATE_TIME_MASK                     0x00fff000
#define NC_CORE_VDCS_CTRL5_CORE_CPM_EN_HOLD_BPS_SHIFT                         24
#define NC_CORE_VDCS_CTRL5_CORE_CPM_EN_HOLD_BPS_MASK                          0x01000000
#define NC_CORE_VDCS_CTRL5_CORE_RESERVED5_SHIFT                               25
#define NC_CORE_VDCS_CTRL5_CORE_RESERVED5_MASK                                0xfe000000
#define NC_CORE_VDCS_CTRL6         0x3218
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CORE_VDCS_THRESHOLD_SHIFT                0
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CORE_VDCS_THRESHOLD_MASK                 0x0000001f
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DN_SEL_SHIFT                        5
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DN_SEL_MASK                         0x00000020
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_VD_DIV_EN_SHIFT                          6
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_VD_DIV_EN_MASK                           0x00000040
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CODE_PG_SHIFT                            7
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CODE_PG_MASK                             0x00000180
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CODE_RST_SHIFT                           9
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_CODE_RST_MASK                            0x00000600
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DN_SOFT_SHIFT                       11
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DN_SOFT_MASK                        0x00000800
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DIV_SOFT_SHIFT                      12
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_FREQ_DIV_SOFT_MASK                       0x00001000
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_RESERVED6_SHIFT                          13
#define NC_CORE_VDCS_CTRL6_CORE_VDCS_RESERVED6_MASK                           0x0000e000
#define NC_CORE_VDCS_CTRL7         0x321c
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_STRETCH_ACTIVE_EN_SHIFT                  0
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_STRETCH_ACTIVE_EN_MASK                   0x00000001
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_STRETCH_PASSIVE_EN_SHIFT                 1
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_STRETCH_PASSIVE_EN_MASK                  0x00000002
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_DVFS_FREQ_DN_EN_SHIFT                    2
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_DVFS_FREQ_DN_EN_MASK                     0x00000004
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_CODE_CDL_SHIFT                 3
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_CODE_CDL_MASK                  0x000001f8
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_CODE_FDL_SHIFT                 9
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_CODE_FDL_MASK                  0x00000e00
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_PATH_SEL_SHIFT                 12
#define NC_CORE_VDCS_CTRL7_CORE_VDCS_CORE_VDCS_PATH_SEL_MASK                  0x00003000
#define NC_CORE_VDCS_CTRL7_CORE_VD_CAP_SEL_SHIFT                              14
#define NC_CORE_VDCS_CTRL7_CORE_VD_CAP_SEL_MASK                               0x0000c000
#define NC_CORE_VDCS_STATE0        0x3220
#define NC_CORE_VDCS_STATE0_CORE_VDCS_VD_OUT_SHIFT                            0
#define NC_CORE_VDCS_STATE0_CORE_VDCS_VD_OUT_MASK                             0x0000003f
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CLOCK_STRETCH_FLAG_SHIFT                6
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CLOCK_STRETCH_FLAG_MASK                 0x000000c0
#define NC_CORE_VDCS_STATE0_CORE_VDCS_DROP_DETECT_SHIFT                       8
#define NC_CORE_VDCS_STATE0_CORE_VDCS_DROP_DETECT_MASK                        0x00000100
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_LOCK_SHIFT                    9
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_LOCK_MASK                     0x00000200
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_OVER_SHIFT                    10
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_OVER_MASK                     0x00000400
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_UNDER_SHIFT                   11
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_VDCS_UNDER_MASK                    0x00000800
#define NC_CORE_VDCS_STATE0_CORE_VDCS_ST_CLK_VDCS_SHIFT                       12
#define NC_CORE_VDCS_STATE0_CORE_VDCS_ST_CLK_VDCS_MASK                        0x00001000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_WFX_STATE_SHIFT                         13
#define NC_CORE_VDCS_STATE0_CORE_VDCS_WFX_STATE_MASK                          0x0001e000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_L2_IDLE_STATE_SHIFT                     17
#define NC_CORE_VDCS_STATE0_CORE_VDCS_L2_IDLE_STATE_MASK                      0x00020000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_DVFS_EN_STATE_SHIFT                     18
#define NC_CORE_VDCS_STATE0_CORE_VDCS_DVFS_EN_STATE_MASK                      0x00040000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CPU_LOAD_STATE_SHIFT                    19
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CPU_LOAD_STATE_MASK                     0x00080000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_IDLE_STATE_SHIFT                   20
#define NC_CORE_VDCS_STATE0_CORE_VDCS_CORE_IDLE_STATE_MASK                    0x00100000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_VBAT_PROTECT_STATE_SHIFT                21
#define NC_CORE_VDCS_STATE0_CORE_VDCS_VBAT_PROTECT_STATE_MASK                 0x00200000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_AFTC_EN_STATE_SHIFT                     22
#define NC_CORE_VDCS_STATE0_CORE_VDCS_AFTC_EN_STATE_MASK                      0x01c00000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_PCD_EN_STATE_SHIFT                      25
#define NC_CORE_VDCS_STATE0_CORE_VDCS_PCD_EN_STATE_MASK                       0x06000000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_OCOT_EN_STATE_SHIFT                     27
#define NC_CORE_VDCS_STATE0_CORE_VDCS_OCOT_EN_STATE_MASK                      0x08000000
#define NC_CORE_VDCS_STATE0_CORE_VDCS_RESERVED_STATE0_SHIFT                   28
#define NC_CORE_VDCS_STATE0_CORE_VDCS_RESERVED_STATE0_MASK                    0xf0000000
#define NC_CORE_VDCS_STATE1        0x3224
#define NC_VDSP_VDCS_CTRL0         0x3230
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_DROP_EXIT_HOLD_SHIFT                     0
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_DROP_EXIT_HOLD_MASK                      0x000003ff
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_VDSP_VDCS_BPS_SHIFT                      10
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_VDSP_VDCS_BPS_MASK                       0x00000400
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_LOCK_BPS_SHIFT                           11
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_LOCK_BPS_MASK                            0x00000800
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_GT_CLK_VDSP_VDCS_BPS_SHIFT               12
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_GT_CLK_VDSP_VDCS_BPS_MASK                0x00001000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_CPU_WFX_BPS_SHIFT                        13
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_CPU_WFX_BPS_MASK                         0x00002000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_L2_IDLE_BPS_SHIFT                        14
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_L2_IDLE_BPS_MASK                         0x00004000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_DVFS_EN_BPS_SHIFT                        15
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_DVFS_EN_BPS_MASK                         0x00008000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_CPU_LOAD_BPS_SHIFT                       16
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_CPU_LOAD_BPS_MASK                        0x00010000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_VBAT_PROTECT_BPS_SHIFT                   17
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_VBAT_PROTECT_BPS_MASK                    0x00020000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DN_BPS_SHIFT                        18
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DN_BPS_MASK                         0x00040000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DIV_BPS_SHIFT                       19
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DIV_BPS_MASK                        0x00080000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DN_SEL_BPS_SHIFT                    20
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_AFTC_DN_SEL_BPS_MASK                     0x00100000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_PCD_DN_BPS_SHIFT                         21
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_PCD_DN_BPS_MASK                          0x00200000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_OCOT_DN_BPS_SHIFT                        22
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_OCOT_DN_BPS_MASK                         0x00400000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV0_BPS_SHIFT                   23
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV0_BPS_MASK                    0x00800000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV1_BPS_SHIFT                   24
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV1_BPS_MASK                    0x01000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV2_BPS_SHIFT                   25
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV2_BPS_MASK                    0x02000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV3_BPS_SHIFT                   26
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV3_BPS_MASK                    0x04000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV4_BPS_SHIFT                   27
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV4_BPS_MASK                    0x08000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV5_BPS_SHIFT                   28
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV5_BPS_MASK                    0x10000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV6_BPS_SHIFT                   29
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV6_BPS_MASK                    0x20000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV7_BPS_SHIFT                   30
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_FREQ_DN_RSV7_BPS_MASK                    0x40000000
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_PCD_DIV_BPS_SHIFT                        31
#define NC_VDSP_VDCS_CTRL0_VDSP_VDCS_PCD_DIV_BPS_MASK                         0x80000000
#define NC_VDSP_VDCS_CTRL1         0x3234
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_VDSP_VDCS_EN_HOLD_SHIFT                  0
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_VDSP_VDCS_EN_HOLD_MASK                   0x000003ff
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_VBAT_ECALL_DIV_RATIO_SHIFT               10
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_VBAT_ECALL_DIV_RATIO_MASK                0x0000fc00
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_WFX_CORE_NUM_SHIFT                       16
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_WFX_CORE_NUM_MASK                        0x00030000
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_OCOT_DIV_BPS_SHIFT                       18
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_OCOT_DIV_BPS_MASK                        0x00040000
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_ECALL_FREQ_DN_BPS_SHIFT                  19
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_ECALL_FREQ_DN_BPS_MASK                   0x00080000
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_ECALL_MODE_SEL_SHIFT                     20
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_ECALL_MODE_SEL_MASK                      0x00100000
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_SMOOTH_FREQ_SCALING_BPS_SHIFT            21
#define NC_VDSP_VDCS_CTRL1_VDSP_VDCS_SMOOTH_FREQ_SCALING_BPS_MASK             0x00200000
#define NC_VDSP_VDCS_CTRL1_VDSP_CPM_EN_HOLD_THRESHOLD_SHIFT                   22
#define NC_VDSP_VDCS_CTRL1_VDSP_CPM_EN_HOLD_THRESHOLD_MASK                    0xffc00000
#define NC_VDSP_VDCS_CTRL2         0x3238
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_FILTERSEL_SHIFT                       0
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_FILTERSEL_MASK                        0x00000007
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_LOCKDET_COUNTER_SHIFT                 3
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_LOCKDET_COUNTER_MASK                  0x00000018
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_ICPSEL_SHIFT                          5
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_ICPSEL_MASK                           0x00000060
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_FREQSEL_SHIFT                         7
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_FREQSEL_MASK                          0x00000380
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_RESERVED2_SHIFT                       10
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_RESERVED2_MASK                        0x0000fc00
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_LOCKDET_DELAY_SHIFT                      16
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_LOCKDET_DELAY_MASK                       0x00030000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_LOCKDET_PATH_SHIFT                       18
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_LOCKDET_PATH_MASK                        0x000c0000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_BIASSEL_SHIFT                         20
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_BIASSEL_MASK                          0x00700000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_DELAYLINE_RES_SHIFT                   23
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_DELAYLINE_RES_MASK                    0x07800000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_INIT_SEL_SHIFT                        27
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_INIT_SEL_MASK                         0x18000000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_ENABLE_SHIFT                          29
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_ENABLE_MASK                           0x20000000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_CLK_GATING_SHIFT                      30
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_CS_CLK_GATING_MASK                       0x40000000
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_RESERVED2_SHIFT                          31
#define NC_VDSP_VDCS_CTRL2_VDSP_VDCS_RESERVED2_MASK                           0x80000000
#define NC_VDSP_VDCS_CTRL3         0x323c
#define NC_VDSP_VDCS_CTRL4         0x3240
#define NC_VDSP_VDCS_CTRL4_VDSP_VDCS_VD_CLK_DRIVE_EN_SHIFT                    0
#define NC_VDSP_VDCS_CTRL4_VDSP_VDCS_VD_CLK_DRIVE_EN_MASK                     0x00000001
#define NC_VDSP_VDCS_CTRL4_VDSP_VDCS_VD_CLK_GATING_SHIFT                      1
#define NC_VDSP_VDCS_CTRL4_VDSP_VDCS_VD_CLK_GATING_MASK                       0x00000002
#define NC_VDSP_VDCS_CTRL4_VDSP_CAP_SEL_SHIFT                                 2
#define NC_VDSP_VDCS_CTRL4_VDSP_CAP_SEL_MASK                                  0x0000000c
#define NC_VDSP_VDCS_CTRL4_VDSP_CDL_CAP_SEL_SHIFT                             4
#define NC_VDSP_VDCS_CTRL4_VDSP_CDL_CAP_SEL_MASK                              0x00000010
#define NC_VDSP_VDCS_CTRL4_VDSP_CPM_DEBUG_EN_SHIFT                            5
#define NC_VDSP_VDCS_CTRL4_VDSP_CPM_DEBUG_EN_MASK                             0x00000020
#define NC_VDSP_VDCS_CTRL4_VDSP_DEBUG_THERMO_SEL_SHIFT                        6
#define NC_VDSP_VDCS_CTRL4_VDSP_DEBUG_THERMO_SEL_MASK                         0x00000040
#define NC_VDSP_VDCS_CTRL4_VDSP_RESERVED4_SHIFT                               7
#define NC_VDSP_VDCS_CTRL4_VDSP_RESERVED4_MASK                                0x0000ff80
#define NC_VDSP_VDCS_CTRL4_VDSP_CS_CLK_EN_TIME_SHIFT                          16
#define NC_VDSP_VDCS_CTRL4_VDSP_CS_CLK_EN_TIME_MASK                           0xffff0000
#define NC_VDSP_VDCS_CTRL5         0x3244
#define NC_VDSP_VDCS_CTRL5_VDSP_VDCS_DIV2_STATE_TIME_SHIFT                    0
#define NC_VDSP_VDCS_CTRL5_VDSP_VDCS_DIV2_STATE_TIME_MASK                     0x00000fff
#define NC_VDSP_VDCS_CTRL5_VDSP_VDCS_DIVN_STATE_TIME_SHIFT                    12
#define NC_VDSP_VDCS_CTRL5_VDSP_VDCS_DIVN_STATE_TIME_MASK                     0x00fff000
#define NC_VDSP_VDCS_CTRL5_VDSP_CPM_EN_HOLD_BPS_SHIFT                         24
#define NC_VDSP_VDCS_CTRL5_VDSP_CPM_EN_HOLD_BPS_MASK                          0x01000000
#define NC_VDSP_VDCS_CTRL5_VDSP_RESERVED5_SHIFT                               25
#define NC_VDSP_VDCS_CTRL5_VDSP_RESERVED5_MASK                                0xfe000000
#define NC_VDSP_VDCS_CTRL6         0x3248
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_VDSP_VDCS_THRESHOLD_SHIFT                0
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_VDSP_VDCS_THRESHOLD_MASK                 0x0000001f
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DN_SEL_SHIFT                        5
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DN_SEL_MASK                         0x00000020
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_VD_DIV_EN_SHIFT                          6
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_VD_DIV_EN_MASK                           0x00000040
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_CODE_PG_SHIFT                            7
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_CODE_PG_MASK                             0x00000180
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_CODE_RST_SHIFT                           9
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_CODE_RST_MASK                            0x00000600
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DN_SOFT_SHIFT                       11
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DN_SOFT_MASK                        0x00000800
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DIV_SOFT_SHIFT                      12
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_FREQ_DIV_SOFT_MASK                       0x00001000
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_RESERVED6_SHIFT                          13
#define NC_VDSP_VDCS_CTRL6_VDSP_VDCS_RESERVED6_MASK                           0x0000e000
#define NC_VDSP_VDCS_CTRL7         0x324c
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_STRETCH_ACTIVE_EN_SHIFT                  0
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_STRETCH_ACTIVE_EN_MASK                   0x00000001
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_STRETCH_PASSIVE_EN_SHIFT                 1
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_STRETCH_PASSIVE_EN_MASK                  0x00000002
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_DVFS_FREQ_DN_EN_SHIFT                    2
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_DVFS_FREQ_DN_EN_MASK                     0x00000004
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_CODE_CDL_SHIFT                 3
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_CODE_CDL_MASK                  0x000001f8
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_CODE_FDL_SHIFT                 9
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_CODE_FDL_MASK                  0x00000e00
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_PATH_SEL_SHIFT                 12
#define NC_VDSP_VDCS_CTRL7_VDSP_VDCS_VDSP_VDCS_PATH_SEL_MASK                  0x00003000
#define NC_VDSP_VDCS_CTRL7_VDSP_VD_CAP_SEL_SHIFT                              14
#define NC_VDSP_VDCS_CTRL7_VDSP_VD_CAP_SEL_MASK                               0x0000c000
#define NC_VDSP_VDCS_STATE0        0x3250
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VD_OUT_SHIFT                            0
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VD_OUT_MASK                             0x0000003f
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CLOCK_STRETCH_FLAG_SHIFT                6
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CLOCK_STRETCH_FLAG_MASK                 0x000000c0
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_DROP_DETECT_SHIFT                       8
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_DROP_DETECT_MASK                        0x00000100
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_LOCK_SHIFT                    9
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_LOCK_MASK                     0x00000200
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_OVER_SHIFT                    10
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_OVER_MASK                     0x00000400
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_UNDER_SHIFT                   11
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VDSP_VDCS_UNDER_MASK                    0x00000800
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_ST_CLK_VDCS_SHIFT                       12
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_ST_CLK_VDCS_MASK                        0x00001000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_WFX_STATE_SHIFT                         13
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_WFX_STATE_MASK                          0x0001e000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_L2_IDLE_STATE_SHIFT                     17
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_L2_IDLE_STATE_MASK                      0x00020000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_DVFS_EN_STATE_SHIFT                     18
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_DVFS_EN_STATE_MASK                      0x00040000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CPU_LOAD_STATE_SHIFT                    19
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CPU_LOAD_STATE_MASK                     0x00080000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CORE_IDLE_STATE_SHIFT                   20
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_CORE_IDLE_STATE_MASK                    0x00100000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VBAT_PROTECT_STATE_SHIFT                21
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_VBAT_PROTECT_STATE_MASK                 0x00200000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_AFTC_EN_STATE_SHIFT                     22
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_AFTC_EN_STATE_MASK                      0x01c00000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_PCD_EN_STATE_SHIFT                      25
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_PCD_EN_STATE_MASK                       0x06000000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_OCOT_EN_STATE_SHIFT                     27
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_OCOT_EN_STATE_MASK                      0x08000000
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_RESERVED_STATE0_SHIFT                   28
#define NC_VDSP_VDCS_STATE0_VDSP_VDCS_RESERVED_STATE0_MASK                    0xf0000000
#define NC_VDSP_VDCS_STATE1        0x3254
#define NC_VDCS_DVFS_CTRL          0x3258
#define NC_VDCS_DVFS_CTRL_VDSP_VDCS_DVFS_FREQ_SW_SHIFT                        0
#define NC_VDCS_DVFS_CTRL_VDSP_VDCS_DVFS_FREQ_SW_MASK                         0x00000001
#define NC_VDCS_DVFS_CTRL_CORE_VDCS_DVFS_FREQ_SW_SHIFT                        1
#define NC_VDCS_DVFS_CTRL_CORE_VDCS_DVFS_FREQ_SW_MASK                         0x00000002
#define NC_VDCS_DVFS_STATE         0x325c
#define NC_VDCS_DVFS_STATE_VDSP_VDCS_DVFS_FREQ_SW_ACK_SHIFT                   0
#define NC_VDCS_DVFS_STATE_VDSP_VDCS_DVFS_FREQ_SW_ACK_MASK                    0x00000003
#define NC_VDCS_DVFS_STATE_CORE_VDCS_DVFS_FREQ_SW_ACK_SHIFT                   2
#define NC_VDCS_DVFS_STATE_CORE_VDCS_DVFS_FREQ_SW_ACK_MASK                    0x0000000c
#define NC_CLKRST_FLAG_BYPASS0     0x3300
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_VDSP_DBG_BYPASS_SHIFT              0
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_VDSP_DBG_BYPASS_MASK               0x00000001
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UART1_BYPASS_SHIFT                 1
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UART1_BYPASS_MASK                  0x00000002
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UART0_BYPASS_SHIFT                 2
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UART0_BYPASS_MASK                  0x00000004
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_S_IPCM_BYPASS_SHIFT                3
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_S_IPCM_BYPASS_MASK                 0x00000008
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NS_IPCM1_BYPASS_SHIFT              4
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NS_IPCM1_BYPASS_MASK               0x00000010
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NS_IPCM0_BYPASS_SHIFT              5
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NS_IPCM0_BYPASS_MASK               0x00000020
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TIMER_BYPASS_SHIFT                 6
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TIMER_BYPASS_MASK                  0x00000040
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_WTD1_BYPASS_SHIFT                  7
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_WTD1_BYPASS_MASK                   0x00000080
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_WTD0_BYPASS_SHIFT                  8
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_WTD0_BYPASS_MASK                   0x00000100
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_MISC_BYPASS_SHIFT                  9
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_MISC_BYPASS_MASK                   0x00000200
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DPM_BYPASS_SHIFT                   10
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DPM_BYPASS_MASK                    0x00000400
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC4_BYPASS_SHIFT                  11
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC4_BYPASS_MASK                   0x00000800
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC3_BYPASS_SHIFT                  12
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC3_BYPASS_MASK                   0x00001000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC2_BYPASS_SHIFT                  13
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC2_BYPASS_MASK                   0x00002000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC1_BYPASS_SHIFT                  14
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC1_BYPASS_MASK                   0x00004000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC0_BYPASS_SHIFT                  15
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TPC0_BYPASS_MASK                   0x00008000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DEBUG_MISC_BYPASS_SHIFT            16
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DEBUG_MISC_BYPASS_MASK             0x00010000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_CUB_BUS_BYPASS_SHIFT               17
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_CUB_BUS_BYPASS_MASK                0x00020000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DMMU_BYPASS_SHIFT                  18
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_DMMU_BYPASS_MASK                   0x00040000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG7_BYPASS_SHIFT                  19
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG7_BYPASS_MASK                   0x00080000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NPU_SMMU_BYPASS_SHIFT              20
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_NPU_SMMU_BYPASS_MASK               0x00100000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UB_PAXC_BYPASS_SHIFT               21
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_UB_PAXC_BYPASS_MASK                0x00200000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG4_BYPASS_SHIFT                  22
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG4_BYPASS_MASK                   0x00400000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG3_BYPASS_SHIFT                  23
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG3_BYPASS_MASK                   0x00800000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG2_BYPASS_SHIFT                  24
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG2_BYPASS_MASK                   0x01000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG1_BYPASS_SHIFT                  25
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG1_BYPASS_MASK                   0x02000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG0_BYPASS_SHIFT                  26
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_STG0_BYPASS_MASK                   0x04000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TCU_BYPASS_SHIFT                   27
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_TCU_BYPASS_MASK                    0x08000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SYS_CTRL_NS_BYPASS_SHIFT           28
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SYS_CTRL_NS_BYPASS_MASK            0x10000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SYS_CTRL_S_BYPASS_SHIFT            29
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SYS_CTRL_S_BYPASS_MASK             0x20000000
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SBI_BYPASS_SHIFT                   30
#define NC_CLKRST_FLAG_BYPASS0_CLKRST_FLAG_SBI_BYPASS_MASK                    0x40000000
#define NC_CLKRST_FLAG_BYPASS1     0x3304
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_L2B_BYPASS_SHIFT        0
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_L2B_BYPASS_MASK         0x00000001
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_L2C_BYPASS_SHIFT        1
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_L2C_BYPASS_MASK         0x00000002
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_DRT_BYPASS_SHIFT        2
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_PART0_DRT_BYPASS_MASK         0x00000004
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU3_BYPASS_SHIFT              3
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU3_BYPASS_MASK               0x00000008
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU2_BYPASS_SHIFT              4
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU2_BYPASS_MASK               0x00000010
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_L2B_BYPASS_SHIFT              5
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_L2B_BYPASS_MASK               0x00000020
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_L2C_BYPASS_SHIFT              6
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_L2C_BYPASS_MASK               0x00000040
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_DRT_BYPASS_SHIFT              7
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_DRT_BYPASS_MASK               0x00000080
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CTRL_BYPASS_SHIFT             8
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CTRL_BYPASS_MASK              0x00000100
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU1_BYPASS_SHIFT              9
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU1_BYPASS_MASK               0x00000200
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU0_BYPASS_SHIFT              10
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_BELL_CU0_BYPASS_MASK               0x00000400
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_MCU_DBG_BYPASS_SHIFT           11
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_MCU_DBG_BYPASS_MASK            0x00000800
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_MCU_CFG_BYPASS_SHIFT           12
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_MCU_CFG_BYPASS_MASK            0x00001000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_SID_SSID_BYPASS_SHIFT              13
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_SID_SSID_BYPASS_MASK               0x00002000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_TPC5_BELL_TCU_BYPASS_SHIFT         14
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_TPC5_BELL_TCU_BYPASS_MASK          0x00004000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_VDSP_IDMA_BYPASS_SHIFT         15
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_VDSP_IDMA_BYPASS_MASK          0x00008000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M3_BYPASS_SHIFT            16
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M3_BYPASS_MASK             0x00010000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M2_BYPASS_SHIFT            17
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M2_BYPASS_MASK             0x00020000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M1_BYPASS_SHIFT            18
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M1_BYPASS_MASK             0x00040000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M0_BYPASS_SHIFT            19
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_STE_CUB_M0_BYPASS_MASK             0x00080000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_SYS_AACFG_BYPASS_SHIFT         20
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_SYS_AACFG_BYPASS_MASK          0x00100000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_SMMU_CTRL_BYPASS_SHIFT         21
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_SMMU_CTRL_BYPASS_MASK          0x00200000
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_BELL_SMMU_BYPASS_SHIFT         22
#define NC_CLKRST_FLAG_BYPASS1_CLKRST_FLAG_NPU_BELL_SMMU_BYPASS_MASK          0x00400000
#define NC_AUTOFSCTRL0             0x3310
#define NC_AUTOFSCTRL0_NPU_NOC_PORT_NO_PENDING_TRANS_NOC_DATA_BYPASS_SHIFT    0
#define NC_AUTOFSCTRL0_NPU_NOC_PORT_NO_PENDING_TRANS_NOC_DATA_BYPASS_MASK     0x1fffffff
#define NC_AUTOFSCTRL1             0x3314
#define NC_AUTOFSCTRL1_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_NOC_DATA_BYPASS_SHIFT 0
#define NC_AUTOFSCTRL1_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_NOC_DATA_BYPASS_MASK  0x000001ff
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_61_NOC_DATA_BYPASS_SHIFT    9
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_61_NOC_DATA_BYPASS_MASK     0x00000200
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_60_NOC_DATA_BYPASS_SHIFT    10
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_60_NOC_DATA_BYPASS_MASK     0x00000400
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_59_NOC_DATA_BYPASS_SHIFT    11
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_59_NOC_DATA_BYPASS_MASK     0x00000800
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_58_NOC_DATA_BYPASS_SHIFT    12
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_58_NOC_DATA_BYPASS_MASK     0x00001000
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_57_NOC_DATA_BYPASS_SHIFT    13
#define NC_AUTOFSCTRL1_IDLE_FLAG_PERFSTAT_NPU_CHN_57_NOC_DATA_BYPASS_MASK     0x00002000
#define NC_AUTOFSCTRL1_IDLE_FLAG_VDSP_NOC_DATA_BYPASS_SHIFT                   14
#define NC_AUTOFSCTRL1_IDLE_FLAG_VDSP_NOC_DATA_BYPASS_MASK                    0x00004000
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_CP_NOC_DATA_BYPASS_SHIFT                 15
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_CP_NOC_DATA_BYPASS_MASK                  0x00008000
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_TCU_NOC_DATA_BYPASS_SHIFT                16
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_TCU_NOC_DATA_BYPASS_MASK                 0x00010000
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_MCU_NOC_DATA_BYPASS_SHIFT                17
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_MCU_NOC_DATA_BYPASS_MASK                 0x00020000
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_VDSP_IDMA_NOC_DATA_BYPASS_SHIFT          18
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_VDSP_IDMA_NOC_DATA_BYPASS_MASK           0x00040000
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_VDSP_ID_NOC_DATA_BYPASS_SHIFT            19
#define NC_AUTOFSCTRL1_IDLE_FLAG_TPC_VDSP_ID_NOC_DATA_BYPASS_MASK             0x00080000
#define NC_AUTOFSCTRL2             0x3318
#define NC_AUTOFSCTRL2_IDLE_FLAG_CP_NOC_DATA_BYPASS_SHIFT                     0
#define NC_AUTOFSCTRL2_IDLE_FLAG_CP_NOC_DATA_BYPASS_MASK                      0x00000001
#define NC_AUTOFSCTRL2_IDLE_FLAG_MCU_NOC_DATA_BYPASS_SHIFT                    1
#define NC_AUTOFSCTRL2_IDLE_FLAG_MCU_NOC_DATA_BYPASS_MASK                     0x00000002
#define NC_AUTOFSCTRL2_IDLE_FLAG_SBI_SYNOC_DATA_BYPASS_SHIFT                  2
#define NC_AUTOFSCTRL2_IDLE_FLAG_SBI_SYNOC_DATA_BYPASS_MASK                   0x00000004
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU7_NOC_DATA_BYPASS_SHIFT              3
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU7_NOC_DATA_BYPASS_MASK               0x00000008
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU6_NOC_DATA_BYPASS_SHIFT              4
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU6_NOC_DATA_BYPASS_MASK               0x00000010
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU5_NOC_DATA_BYPASS_SHIFT              5
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU5_NOC_DATA_BYPASS_MASK               0x00000020
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU4_NOC_DATA_BYPASS_SHIFT              6
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TBU4_NOC_DATA_BYPASS_MASK               0x00000040
#define NC_AUTOFSCTRL2_IDLE_FLAG_STE4_NOC_DATA_BYPASS_SHIFT                   7
#define NC_AUTOFSCTRL2_IDLE_FLAG_STE4_NOC_DATA_BYPASS_MASK                    0x00000080
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TCU_NOC_DATA_BYPASS_SHIFT               8
#define NC_AUTOFSCTRL2_IDLE_FLAG_SMMU_TCU_NOC_DATA_BYPASS_MASK                0x00000100
#define NC_AUTOFSCTRL2_PAXC_NPU_NO_PENDING_NOC_DATA_BYPASS_SHIFT              9
#define NC_AUTOFSCTRL2_PAXC_NPU_NO_PENDING_NOC_DATA_BYPASS_MASK               0x00000200
#define NC_AUTOFSCTRL3             0x331c
#define NC_AUTOFSCTRL3_DEBOUNCE_IN_NPU_NOC_DATA_SHIFT                         0
#define NC_AUTOFSCTRL3_DEBOUNCE_IN_NPU_NOC_DATA_MASK                          0x000003ff
#define NC_AUTOFSCTRL3_DEBOUNCE_OUT_NPU_NOC_DATA_SHIFT                        10
#define NC_AUTOFSCTRL3_DEBOUNCE_OUT_NPU_NOC_DATA_MASK                         0x000ffc00
#define NC_AUTOFSCTRL3_DEBOUNCE_BYPASS_NPU_NOC_DATA_SHIFT                     20
#define NC_AUTOFSCTRL3_DEBOUNCE_BYPASS_NPU_NOC_DATA_MASK                      0x00100000
#define NC_AUTOFSCTRL3_DIV_AUTO_CLK_NPU_NOC_DATA_SHIFT                        21
#define NC_AUTOFSCTRL3_DIV_AUTO_CLK_NPU_NOC_DATA_MASK                         0x07e00000
#define NC_AUTOFSCTRL3_AUTOFS_EN_NPU_NOC_DATA_SHIFT                           31
#define NC_AUTOFSCTRL3_AUTOFS_EN_NPU_NOC_DATA_MASK                            0x80000000
#define NC_AUTOFSCTRL4             0x3320
#define NC_AUTOFSCTRL4_NPU_NOC_PORT_NO_PENDING_TRANS_SYS_CFG_BYPASS_SHIFT     0
#define NC_AUTOFSCTRL4_NPU_NOC_PORT_NO_PENDING_TRANS_SYS_CFG_BYPASS_MASK      0x1fffffff
#define NC_AUTOFSCTRL5             0x3324
#define NC_AUTOFSCTRL5_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_SYS_CFG_BYPASS_SHIFT 0
#define NC_AUTOFSCTRL5_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_SYS_CFG_BYPASS_MASK  0x000001ff
#define NC_AUTOFSCTRL5_IDLE_FLAG_L2C_SYS_CFG_BYPASS_SHIFT                     9
#define NC_AUTOFSCTRL5_IDLE_FLAG_L2C_SYS_CFG_BYPASS_MASK                      0x00000200
#define NC_AUTOFSCTRL5_IDLE_FLAG_CU_SYS_CFG_BYPASS_SHIFT                      10
#define NC_AUTOFSCTRL5_IDLE_FLAG_CU_SYS_CFG_BYPASS_MASK                       0x00000400
#define NC_AUTOFSCTRL5_IDLE_FLAG_GD_SYS_CFG_BYPASS_SHIFT                      11
#define NC_AUTOFSCTRL5_IDLE_FLAG_GD_SYS_CFG_BYPASS_MASK                       0x00000800
#define NC_AUTOFSCTRL5_IDLE_FLAG_CMO_SYS_CFG_BYPASS_SHIFT                     12
#define NC_AUTOFSCTRL5_IDLE_FLAG_CMO_SYS_CFG_BYPASS_MASK                      0x00001000
#define NC_AUTOFSCTRL5_IDLE_FLAG_MCU_CORE_SYS_CFG_BYPASS_SHIFT                14
#define NC_AUTOFSCTRL5_IDLE_FLAG_MCU_CORE_SYS_CFG_BYPASS_MASK                 0x00004000
#define NC_AUTOFSCTRL5_IDLE_FLAG_VDSP_SYS_CFG_BYPASS_SHIFT                    15
#define NC_AUTOFSCTRL5_IDLE_FLAG_VDSP_SYS_CFG_BYPASS_MASK                     0x00008000
#define NC_AUTOFSCTRL6             0x3328
#define NC_AUTOFSCTRL6_DEBOUNCE_IN_NPU_SYS_CFG_SHIFT                          0
#define NC_AUTOFSCTRL6_DEBOUNCE_IN_NPU_SYS_CFG_MASK                           0x000003ff
#define NC_AUTOFSCTRL6_DEBOUNCE_OUT_NPU_SYS_CFG_SHIFT                         10
#define NC_AUTOFSCTRL6_DEBOUNCE_OUT_NPU_SYS_CFG_MASK                          0x000ffc00
#define NC_AUTOFSCTRL6_DEBOUNCE_BYPASS_NPU_SYS_CFG_SHIFT                      20
#define NC_AUTOFSCTRL6_DEBOUNCE_BYPASS_NPU_SYS_CFG_MASK                       0x00100000
#define NC_AUTOFSCTRL6_DIV_AUTO_CLK_NPU_SYS_CFG_SHIFT                         21
#define NC_AUTOFSCTRL6_DIV_AUTO_CLK_NPU_SYS_CFG_MASK                          0x07e00000
#define NC_AUTOFSCTRL6_AUTOFS_EN_NPU_SYS_CFG_SHIFT                            31
#define NC_AUTOFSCTRL6_AUTOFS_EN_NPU_SYS_CFG_MASK                             0x80000000
#define NC_AUTOFSCTRL7             0x332c
#define NC_AUTOFSCTRL7_IDLE_FLAG_VDSP_CORE_BYPASS_SHIFT                       0
#define NC_AUTOFSCTRL7_IDLE_FLAG_VDSP_CORE_BYPASS_MASK                        0x00000001
#define NC_AUTOFSCTRL8             0x3330
#define NC_AUTOFSCTRL8_DEBOUNCE_IN_NPU_VDSP_CORE_SHIFT                        0
#define NC_AUTOFSCTRL8_DEBOUNCE_IN_NPU_VDSP_CORE_MASK                         0x000003ff
#define NC_AUTOFSCTRL8_DEBOUNCE_OUT_NPU_VDSP_CORE_SHIFT                       10
#define NC_AUTOFSCTRL8_DEBOUNCE_OUT_NPU_VDSP_CORE_MASK                        0x000ffc00
#define NC_AUTOFSCTRL8_DEBOUNCE_BYPASS_NPU_VDSP_CORE_SHIFT                    20
#define NC_AUTOFSCTRL8_DEBOUNCE_BYPASS_NPU_VDSP_CORE_MASK                     0x00100000
#define NC_AUTOFSCTRL8_DIV_AUTO_CLK_NPU_VDSP_CORE_SHIFT                       21
#define NC_AUTOFSCTRL8_DIV_AUTO_CLK_NPU_VDSP_CORE_MASK                        0x07e00000
#define NC_AUTOFSCTRL8_AUTOFS_EN_NPU_VDSP_CORE_SHIFT                          31
#define NC_AUTOFSCTRL8_AUTOFS_EN_NPU_VDSP_CORE_MASK                           0x80000000
#define NC_AUTOFSCTRL9             0x3334
#define NC_AUTOFSCTRL9_IDLE_FLAG_MCU_CORE_BYPASS_SHIFT                        0
#define NC_AUTOFSCTRL9_IDLE_FLAG_MCU_CORE_BYPASS_MASK                         0x00000001
#define NC_AUTOFSCTRL10            0x3338
#define NC_AUTOFSCTRL10_DEBOUNCE_IN_NPU_MCU_CORE_SHIFT                        0
#define NC_AUTOFSCTRL10_DEBOUNCE_IN_NPU_MCU_CORE_MASK                         0x000003ff
#define NC_AUTOFSCTRL10_DEBOUNCE_OUT_NPU_MCU_CORE_SHIFT                       10
#define NC_AUTOFSCTRL10_DEBOUNCE_OUT_NPU_MCU_CORE_MASK                        0x000ffc00
#define NC_AUTOFSCTRL10_DEBOUNCE_BYPASS_NPU_MCU_CORE_SHIFT                    20
#define NC_AUTOFSCTRL10_DEBOUNCE_BYPASS_NPU_MCU_CORE_MASK                     0x00100000
#define NC_AUTOFSCTRL10_DIV_AUTO_CLK_NPU_MCU_CORE_SHIFT                       21
#define NC_AUTOFSCTRL10_DIV_AUTO_CLK_NPU_MCU_CORE_MASK                        0x07e00000
#define NC_AUTOFSCTRL10_AUTOFS_EN_NPU_MCU_CORE_SHIFT                          31
#define NC_AUTOFSCTRL10_AUTOFS_EN_NPU_MCU_CORE_MASK                           0x80000000
#define NC_AUTOFSCTRL11            0x333c
#define NC_AUTOFSCTRL11_IDLE_FLAG_CORE_CFG_CU_CORE_BYPASS_SHIFT               0
#define NC_AUTOFSCTRL11_IDLE_FLAG_CORE_CFG_CU_CORE_BYPASS_MASK                0x00000001
#define NC_AUTOFSCTRL11_IDLE_FLAG_SBI_SYCU_CORE_BYPASS_SHIFT                  1
#define NC_AUTOFSCTRL11_IDLE_FLAG_SBI_SYCU_CORE_BYPASS_MASK                   0x00000002
#define NC_AUTOFSCTRL11_IDLE_FLAG_BELL_CUB_CU_CORE_BYPASS_SHIFT               2
#define NC_AUTOFSCTRL11_IDLE_FLAG_BELL_CUB_CU_CORE_BYPASS_MASK                0x00000004
#define NC_AUTOFSCTRL11_IDLE_FLAG_L2B_CU_CORE_BYPASS_SHIFT                    3
#define NC_AUTOFSCTRL11_IDLE_FLAG_L2B_CU_CORE_BYPASS_MASK                     0x00000008
#define NC_AUTOFSCTRL11_IDLE_FLAG_L2C_CU_CORE_BYPASS_SHIFT                    4
#define NC_AUTOFSCTRL11_IDLE_FLAG_L2C_CU_CORE_BYPASS_MASK                     0x00000010
#define NC_AUTOFSCTRL11_IDLE_FLAG_GD_CU_CORE_BYPASS_SHIFT                     5
#define NC_AUTOFSCTRL11_IDLE_FLAG_GD_CU_CORE_BYPASS_MASK                      0x00000020
#define NC_AUTOFSCTRL11_IDLE_FLAG_CP_CU_CORE_BYPASS_SHIFT                     6
#define NC_AUTOFSCTRL11_IDLE_FLAG_CP_CU_CORE_BYPASS_MASK                      0x00000040
#define NC_AUTOFSCTRL11_IDLE_FLAG_CMO_CU_CORE_BYPASS_SHIFT                    7
#define NC_AUTOFSCTRL11_IDLE_FLAG_CMO_CU_CORE_BYPASS_MASK                     0x00000080
#define NC_AUTOFSCTRL11_IDLE_FLAG_CU_CORE_BYPASS_SHIFT                        8
#define NC_AUTOFSCTRL11_IDLE_FLAG_CU_CORE_BYPASS_MASK                         0x00000100
#define NC_AUTOFSCTRL11_BELL_MISC_IDLE_CU_CORE_BYPASS_SHIFT                   9
#define NC_AUTOFSCTRL11_BELL_MISC_IDLE_CU_CORE_BYPASS_MASK                    0x00000200
#define NC_AUTOFSCTRL12            0x3340
#define NC_AUTOFSCTRL12_DEBOUNCE_IN_NPU_CU_CORE_SHIFT                         0
#define NC_AUTOFSCTRL12_DEBOUNCE_IN_NPU_CU_CORE_MASK                          0x000003ff
#define NC_AUTOFSCTRL12_DEBOUNCE_OUT_NPU_CU_CORE_SHIFT                        10
#define NC_AUTOFSCTRL12_DEBOUNCE_OUT_NPU_CU_CORE_MASK                         0x000ffc00
#define NC_AUTOFSCTRL12_DEBOUNCE_BYPASS_NPU_CU_CORE_SHIFT                     20
#define NC_AUTOFSCTRL12_DEBOUNCE_BYPASS_NPU_CU_CORE_MASK                      0x00100000
#define NC_AUTOFSCTRL12_DIV_AUTO_CLK_NPU_CU_CORE_SHIFT                        21
#define NC_AUTOFSCTRL12_DIV_AUTO_CLK_NPU_CU_CORE_MASK                         0x07e00000
#define NC_AUTOFSCTRL12_AUTOFS_EN_NPU_CU_CORE_SHIFT                           31
#define NC_AUTOFSCTRL12_AUTOFS_EN_NPU_CU_CORE_MASK                            0x80000000
#define NC_AUTOFSCTRL13            0x3344
#define NC_AUTOFSCTRL13_NPU_NOC_PORT_NO_PENDING_TRANS_CUB_DATA_BYPASS_SHIFT   0
#define NC_AUTOFSCTRL13_NPU_NOC_PORT_NO_PENDING_TRANS_CUB_DATA_BYPASS_MASK    0x1fffffff
#define NC_AUTOFSCTRL14            0x3348
#define NC_AUTOFSCTRL14_IDLE_FLAG_AA_CUP_CUB_DATA_BYPASS_SHIFT                0
#define NC_AUTOFSCTRL14_IDLE_FLAG_AA_CUP_CUB_DATA_BYPASS_MASK                 0x00000001
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU3_CUB_DATA_BYPASS_SHIFT             1
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU3_CUB_DATA_BYPASS_MASK              0x00000002
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU2_CUB_DATA_BYPASS_SHIFT             2
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU2_CUB_DATA_BYPASS_MASK              0x00000004
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU1_CUB_DATA_BYPASS_SHIFT             3
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU1_CUB_DATA_BYPASS_MASK              0x00000008
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU0_CUB_DATA_BYPASS_SHIFT             4
#define NC_AUTOFSCTRL14_IDLE_FLAG_SMMU_TBU0_CUB_DATA_BYPASS_MASK              0x00000010
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE3_CUB_DATA_BYPASS_SHIFT                  6
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE3_CUB_DATA_BYPASS_MASK                   0x00000040
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE2_CUB_DATA_BYPASS_SHIFT                  7
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE2_CUB_DATA_BYPASS_MASK                   0x00000080
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE1_CUB_DATA_BYPASS_SHIFT                  8
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE1_CUB_DATA_BYPASS_MASK                   0x00000100
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE0_CUB_DATA_BYPASS_SHIFT                  9
#define NC_AUTOFSCTRL14_IDLE_FLAG_STE0_CUB_DATA_BYPASS_MASK                   0x00000200
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_69_CUB_DATA_BYPASS_SHIFT   11
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_69_CUB_DATA_BYPASS_MASK    0x00000800
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_68_CUB_DATA_BYPASS_SHIFT   12
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_68_CUB_DATA_BYPASS_MASK    0x00001000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_67_CUB_DATA_BYPASS_SHIFT   13
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_67_CUB_DATA_BYPASS_MASK    0x00002000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_66_CUB_DATA_BYPASS_SHIFT   14
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_66_CUB_DATA_BYPASS_MASK    0x00004000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_65_CUB_DATA_BYPASS_SHIFT   15
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_65_CUB_DATA_BYPASS_MASK    0x00008000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_64_CUB_DATA_BYPASS_SHIFT   16
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_64_CUB_DATA_BYPASS_MASK    0x00010000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_63_CUB_DATA_BYPASS_SHIFT   17
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_63_CUB_DATA_BYPASS_MASK    0x00020000
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_62_CUB_DATA_BYPASS_SHIFT   18
#define NC_AUTOFSCTRL14_IDLE_FLAG_PERFSTAT_NPU_CHN_62_CUB_DATA_BYPASS_MASK    0x00040000
#define NC_AUTOFSCTRL14_IDLE_FLAG_BELL_CUB_CUB_DATA_BYPASS_SHIFT              20
#define NC_AUTOFSCTRL14_IDLE_FLAG_BELL_CUB_CUB_DATA_BYPASS_MASK               0x00100000
#define NC_AUTOFSCTRL14_IDLE_FLAG_L2B_CUB_DATA_BYPASS_SHIFT                   21
#define NC_AUTOFSCTRL14_IDLE_FLAG_L2B_CUB_DATA_BYPASS_MASK                    0x00200000
#define NC_AUTOFSCTRL14_IDLE_FLAG_L2C_CUB_DATA_BYPASS_SHIFT                   22
#define NC_AUTOFSCTRL14_IDLE_FLAG_L2C_CUB_DATA_BYPASS_MASK                    0x00400000
#define NC_AUTOFSCTRL14_IDLE_FLAG_GD_CUB_DATA_BYPASS_SHIFT                    23
#define NC_AUTOFSCTRL14_IDLE_FLAG_GD_CUB_DATA_BYPASS_MASK                     0x00800000
#define NC_AUTOFSCTRL14_IDLE_FLAG_CP_CUB_DATA_BYPASS_SHIFT                    24
#define NC_AUTOFSCTRL14_IDLE_FLAG_CP_CUB_DATA_BYPASS_MASK                     0x01000000
#define NC_AUTOFSCTRL14_IDLE_FLAG_CMO_CUB_DATA_BYPASS_SHIFT                   25
#define NC_AUTOFSCTRL14_IDLE_FLAG_CMO_CUB_DATA_BYPASS_MASK                    0x02000000
#define NC_AUTOFSCTRL14_IDLE_FLAG_CU_CUB_DATA_BYPASS_SHIFT                    26
#define NC_AUTOFSCTRL14_IDLE_FLAG_CU_CUB_DATA_BYPASS_MASK                     0x04000000
#define NC_AUTOFSCTRL15            0x334c
#define NC_AUTOFSCTRL15_DEBOUNCE_IN_NPU_CUB_DATA_SHIFT                        0
#define NC_AUTOFSCTRL15_DEBOUNCE_IN_NPU_CUB_DATA_MASK                         0x000003ff
#define NC_AUTOFSCTRL15_DEBOUNCE_OUT_NPU_CUB_DATA_SHIFT                       10
#define NC_AUTOFSCTRL15_DEBOUNCE_OUT_NPU_CUB_DATA_MASK                        0x000ffc00
#define NC_AUTOFSCTRL15_DEBOUNCE_BYPASS_NPU_CUB_DATA_SHIFT                    20
#define NC_AUTOFSCTRL15_DEBOUNCE_BYPASS_NPU_CUB_DATA_MASK                     0x00100000
#define NC_AUTOFSCTRL15_DIV_AUTO_CLK_NPU_CUB_DATA_SHIFT                       21
#define NC_AUTOFSCTRL15_DIV_AUTO_CLK_NPU_CUB_DATA_MASK                        0x07e00000
#define NC_AUTOFSCTRL15_AUTOFS_EN_NPU_CUB_DATA_SHIFT                          31
#define NC_AUTOFSCTRL15_AUTOFS_EN_NPU_CUB_DATA_MASK                           0x80000000
#define NC_AUTOFSCTRL16            0x3350
#define NC_AUTOFSCTRL16_NPU_CU_CORE_IDLE_STATE_SHIFT                          0
#define NC_AUTOFSCTRL16_NPU_CU_CORE_IDLE_STATE_MASK                           0x00000001
#define NC_AUTOFSCTRL16_NPU_MCU_CORE_IDLE_STATE_SHIFT                         1
#define NC_AUTOFSCTRL16_NPU_MCU_CORE_IDLE_STATE_MASK                          0x00000002
#define NC_AUTOFSCTRL16_NPU_VDSP_CORE_IDLE_STATE_SHIFT                        2
#define NC_AUTOFSCTRL16_NPU_VDSP_CORE_IDLE_STATE_MASK                         0x00000004
#define NC_AUTOFSCTRL16_NPU_NOC_DATA_IDLE_STATE_SHIFT                         3
#define NC_AUTOFSCTRL16_NPU_NOC_DATA_IDLE_STATE_MASK                          0x00000008
#define NC_AUTOFSCTRL16_NPU_CUB_DATA_IDLE_STATE_SHIFT                         4
#define NC_AUTOFSCTRL16_NPU_CUB_DATA_IDLE_STATE_MASK                          0x00000010
#define NC_AUTOFSCTRL16_IDLE_FLAG_BELL_CUB_SHIFT                              5
#define NC_AUTOFSCTRL16_IDLE_FLAG_BELL_CUB_MASK                               0x00000020
#define NC_AUTOFSCTRL16_IDLE_FLAG_L2B_SHIFT                                   6
#define NC_AUTOFSCTRL16_IDLE_FLAG_L2B_MASK                                    0x00000040
#define NC_AUTOFSCTRL16_IDLE_FLAG_L2C_SHIFT                                   7
#define NC_AUTOFSCTRL16_IDLE_FLAG_L2C_MASK                                    0x00000080
#define NC_AUTOFSCTRL16_IDLE_FLAG_CU_SHIFT                                    8
#define NC_AUTOFSCTRL16_IDLE_FLAG_CU_MASK                                     0x00000100
#define NC_AUTOFSCTRL16_IDLE_FLAG_GD_SHIFT                                    9
#define NC_AUTOFSCTRL16_IDLE_FLAG_GD_MASK                                     0x00000200
#define NC_AUTOFSCTRL16_IDLE_FLAG_CMO_SHIFT                                   10
#define NC_AUTOFSCTRL16_IDLE_FLAG_CMO_MASK                                    0x00000400
#define NC_AUTOFSCTRL16_IDLE_FLAG_CP_SHIFT                                    11
#define NC_AUTOFSCTRL16_IDLE_FLAG_CP_MASK                                     0x00000800
#define NC_AUTOFSCTRL16_IDLE_FLAG_STE4_SHIFT                                  12
#define NC_AUTOFSCTRL16_IDLE_FLAG_STE4_MASK                                   0x00001000
#define NC_AUTOFSCTRL16_IDLE_FLAG_MCU_SHIFT                                   13
#define NC_AUTOFSCTRL16_IDLE_FLAG_MCU_MASK                                    0x00002000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SBI_SYNC_SHIFT                              14
#define NC_AUTOFSCTRL16_IDLE_FLAG_SBI_SYNC_MASK                               0x00004000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU7_SHIFT                             15
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU7_MASK                              0x00008000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU6_SHIFT                             16
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU6_MASK                              0x00010000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU5_SHIFT                             17
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU5_MASK                              0x00020000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU4_SHIFT                             18
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TBU4_MASK                              0x00040000
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TCU_SHIFT                              19
#define NC_AUTOFSCTRL16_IDLE_FLAG_SMMU_TCU_MASK                               0x00080000
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_CP_SHIFT                                20
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_CP_MASK                                 0x00100000
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_TCU_SHIFT                               21
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_TCU_MASK                                0x00200000
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_MCU_SHIFT                               22
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_MCU_MASK                                0x00400000
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_VDSP_IDMA_SHIFT                         23
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_VDSP_IDMA_MASK                          0x00800000
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_VDSP_ID_SHIFT                           24
#define NC_AUTOFSCTRL16_IDLE_FLAG_TPC_VDSP_ID_MASK                            0x01000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_61_SHIFT                   25
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_61_MASK                    0x02000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_60_SHIFT                   26
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_60_MASK                    0x04000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_59_SHIFT                   27
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_59_MASK                    0x08000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_58_SHIFT                   28
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_58_MASK                    0x10000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_57_SHIFT                   29
#define NC_AUTOFSCTRL16_IDLE_FLAG_PERFSTAT_NPU_CHN_57_MASK                    0x20000000
#define NC_AUTOFSCTRL16_IDLE_FLAG_VDSP_SHIFT                                  30
#define NC_AUTOFSCTRL16_IDLE_FLAG_VDSP_MASK                                   0x40000000
#define NC_AUTOFSCTRL16_PAXC_NPU_NO_PENDING_SHIFT                             31
#define NC_AUTOFSCTRL16_PAXC_NPU_NO_PENDING_MASK                              0x80000000
#define NC_IDLE_STATE1             0x3354
#define NC_IDLE_STATE1_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_SHIFT                0
#define NC_IDLE_STATE1_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_MASK                 0x000001ff
#define NC_IDLE_STATE1_IDLE_FLAG_AA_CUP_SHIFT                                 9
#define NC_IDLE_STATE1_IDLE_FLAG_AA_CUP_MASK                                  0x00000200
#define NC_IDLE_STATE1_IDLE_FLAG_STE3_SHIFT                                   14
#define NC_IDLE_STATE1_IDLE_FLAG_STE3_MASK                                    0x00004000
#define NC_IDLE_STATE1_IDLE_FLAG_STE2_SHIFT                                   15
#define NC_IDLE_STATE1_IDLE_FLAG_STE2_MASK                                    0x00008000
#define NC_IDLE_STATE1_IDLE_FLAG_STE1_SHIFT                                   16
#define NC_IDLE_STATE1_IDLE_FLAG_STE1_MASK                                    0x00010000
#define NC_IDLE_STATE1_IDLE_FLAG_STE0_SHIFT                                   17
#define NC_IDLE_STATE1_IDLE_FLAG_STE0_MASK                                    0x00020000
#define NC_IDLE_STATE1_IDLE_FLAG_NPU_CUB_SHIFT                                18
#define NC_IDLE_STATE1_IDLE_FLAG_NPU_CUB_MASK                                 0x00040000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_69_SHIFT                    19
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_69_MASK                     0x00080000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_68_SHIFT                    20
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_68_MASK                     0x00100000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_67_SHIFT                    21
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_67_MASK                     0x00200000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_66_SHIFT                    22
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_66_MASK                     0x00400000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_65_SHIFT                    23
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_65_MASK                     0x00800000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_64_SHIFT                    24
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_64_MASK                     0x01000000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_63_SHIFT                    25
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_63_MASK                     0x02000000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_62_SHIFT                    26
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_NPU_CHN_62_MASK                     0x04000000
#define NC_IDLE_STATE1_IDLE_FLAG_BELL_ALL_IDLE_SHIFT                          27
#define NC_IDLE_STATE1_IDLE_FLAG_BELL_ALL_IDLE_MASK                           0x08000000
#define NC_IDLE_STATE1_IDLE_FLAG_TPC_BELL_TCU_SHIFT                           28
#define NC_IDLE_STATE1_IDLE_FLAG_TPC_BELL_TCU_MASK                            0x10000000
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_BELL_TCU_SHIFT                      29
#define NC_IDLE_STATE1_IDLE_FLAG_PERFSTAT_BELL_TCU_MASK                       0x20000000
#define NC_IDLE_STATE2             0x3358
#define NC_IDLE_STATE2_NPU_NOC_PORT_NO_PENDING_TRANS_SHIFT                    0
#define NC_IDLE_STATE2_NPU_NOC_PORT_NO_PENDING_TRANS_MASK                     0x1fffffff
#define NC_AUTOFS_BYPASS0          0x3360
#define NC_AUTOFS_BYPASS0_AUTOFS_BYPASS_NPU_NOC_DATA_SHIFT                    0
#define NC_AUTOFS_BYPASS0_AUTOFS_BYPASS_NPU_NOC_DATA_MASK                     0x0000ffff
#define NC_AUTOFS_BYPASS1          0x3364
#define NC_AUTOFS_BYPASS1_AUTOFS_BYPASS_NPU_SYS_CFG_SHIFT                     0
#define NC_AUTOFS_BYPASS1_AUTOFS_BYPASS_NPU_SYS_CFG_MASK                      0x0000ffff
#define NC_AUTOFS_BYPASS2          0x3368
#define NC_AUTOFS_BYPASS2_AUTOFS_BYPASS_NPU_VDSP_CORE_SHIFT                   0
#define NC_AUTOFS_BYPASS2_AUTOFS_BYPASS_NPU_VDSP_CORE_MASK                    0x0000ffff
#define NC_AUTOFS_BYPASS3          0x336c
#define NC_AUTOFS_BYPASS3_AUTOFS_BYPASS_NPU_MCU_CORE_SHIFT                    0
#define NC_AUTOFS_BYPASS3_AUTOFS_BYPASS_NPU_MCU_CORE_MASK                     0x0000ffff
#define NC_AUTOFS_BYPASS4          0x3370
#define NC_AUTOFS_BYPASS4_AUTOFS_BYPASS_NPU_CU_CORE_SHIFT                     0
#define NC_AUTOFS_BYPASS4_AUTOFS_BYPASS_NPU_CU_CORE_MASK                      0x0000ffff
#define NC_AUTOFS_BYPASS5          0x3374
#define NC_AUTOFS_BYPASS5_AUTOFS_BYPASS_NPU_CUB_DATA_SHIFT                    0
#define NC_AUTOFS_BYPASS5_AUTOFS_BYPASS_NPU_CUB_DATA_MASK                     0x0000ffff
#define NC_CLKDIV9                 0x3400
#define NC_CLKDIV9_DIV_CLK_NPU_TIMER1_LPPLL_SHIFT                             0
#define NC_CLKDIV9_DIV_CLK_NPU_TIMER1_LPPLL_MASK                              0x0000003f
#define NC_CLKDIV9_SC_GT_CLK_NPU_TIMER1_LPPLL_SHIFT                           6
#define NC_CLKDIV9_SC_GT_CLK_NPU_TIMER1_LPPLL_MASK                            0x00000040
#define NC_CLKDIV9_DIV_CLK_NPU_TIMER1_SYS_SHIFT                               7
#define NC_CLKDIV9_DIV_CLK_NPU_TIMER1_SYS_MASK                                0x00001f80
#define NC_CLKDIV9_SC_GT_CLK_NPU_TIMER1_SYS_SHIFT                             13
#define NC_CLKDIV9_SC_GT_CLK_NPU_TIMER1_SYS_MASK                              0x00002000
#define NC_CLKDIV10                0x3404
#define NC_CLKDIV10_DIV_CLK_UART_LPPLL_SHIFT                                  0
#define NC_CLKDIV10_DIV_CLK_UART_LPPLL_MASK                                   0x0000003f
#define NC_CLKDIV10_SC_GT_CLK_NPU_UART_LPPLL_DIV_SHIFT                        6
#define NC_CLKDIV10_SC_GT_CLK_NPU_UART_LPPLL_DIV_MASK                         0x00000040
#define NC_CLKDIV10_SC_GT_CLK_NPU_UART_SYS_SHIFT                              7
#define NC_CLKDIV10_SC_GT_CLK_NPU_UART_SYS_MASK                               0x00000080
#define NC_IDLE_STATE3             0x3408
#define NC_IDLE_STATE3_BELL_MISC_IDLE_SHIFT                                   0
#define NC_IDLE_STATE3_BELL_MISC_IDLE_MASK                                    0x00000001
#define NC_IDLE_STATE3_PD_IDLE_PD_PC_PDS_SHIFT                                1
#define NC_IDLE_STATE3_PD_IDLE_PD_PC_PDS_MASK                                 0x00000002
#define NC_IDLE_STATE3_SRT_IDLE_RDAT_SHIFT                                    2
#define NC_IDLE_STATE3_SRT_IDLE_RDAT_MASK                                     0x00000004
#define NC_IDLE_STATE3_SRT_IDLE_CRSP_SHIFT                                    3
#define NC_IDLE_STATE3_SRT_IDLE_CRSP_MASK                                     0x00000008
#define NC_IDLE_STATE3_SRT_IDLE_WDAT_SHIFT                                    4
#define NC_IDLE_STATE3_SRT_IDLE_WDAT_MASK                                     0x00000010
#define NC_IDLE_STATE3_SRT_IDLE_REQ_SHIFT                                     5
#define NC_IDLE_STATE3_SRT_IDLE_REQ_MASK                                      0x00000020
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB3_OSD_SHIFT                           6
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB3_OSD_MASK                            0x00000040
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB2_OSD_SHIFT                           7
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB2_OSD_MASK                            0x00000080
#define NC_IDLE_STATE3_IDLE_FLAG_L2C3_OSD_SHIFT                               8
#define NC_IDLE_STATE3_IDLE_FLAG_L2C3_OSD_MASK                                0x00000100
#define NC_IDLE_STATE3_IDLE_FLAG_L2C2_OSD_SHIFT                               9
#define NC_IDLE_STATE3_IDLE_FLAG_L2C2_OSD_MASK                                0x00000200
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB1_OSD_SHIFT                           10
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB1_OSD_MASK                            0x00000400
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB0_OSD_SHIFT                           11
#define NC_IDLE_STATE3_IDLE_FLAG_L2B_SUB0_OSD_MASK                            0x00000800
#define NC_IDLE_STATE3_IDLE_FLAG_L2C1_OSD_SHIFT                               12
#define NC_IDLE_STATE3_IDLE_FLAG_L2C1_OSD_MASK                                0x00001000
#define NC_IDLE_STATE3_IDLE_FLAG_L2C0_OSD_SHIFT                               13
#define NC_IDLE_STATE3_IDLE_FLAG_L2C0_OSD_MASK                                0x00002000
#define NC_IDLE_STATE3_IDLE_FLAG_CU3_MIF_DDR_SHIFT                            14
#define NC_IDLE_STATE3_IDLE_FLAG_CU3_MIF_DDR_MASK                             0x00004000
#define NC_IDLE_STATE3_IDLE_FLAG_CU2_MIF_DDR_SHIFT                            15
#define NC_IDLE_STATE3_IDLE_FLAG_CU2_MIF_DDR_MASK                             0x00008000
#define NC_IDLE_STATE3_IDLE_FLAG_CU1_MIF_DDR_SHIFT                            16
#define NC_IDLE_STATE3_IDLE_FLAG_CU1_MIF_DDR_MASK                             0x00010000
#define NC_IDLE_STATE3_IDLE_FLAG_CU0_MIF_DDR_SHIFT                            17
#define NC_IDLE_STATE3_IDLE_FLAG_CU0_MIF_DDR_MASK                             0x00020000
#define NC_IDLE_STATE3_BELL_CUB_BUS_IDLE_SHIFT                                18
#define NC_IDLE_STATE3_BELL_CUB_BUS_IDLE_MASK                                 0x00040000
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU3_SHIFT                              19
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU3_MASK                               0x00080000
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU2_SHIFT                              20
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU2_MASK                               0x00100000
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU1_SHIFT                              21
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU1_MASK                               0x00200000
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU0_SHIFT                              22
#define NC_IDLE_STATE3_IDLE_FLAG_SMMU_TBU0_MASK                               0x00400000
#define NC_IDLE_STATE3_IDLE_FLAG_BELL_TCU_SHIFT                               23
#define NC_IDLE_STATE3_IDLE_FLAG_BELL_TCU_MASK                                0x00800000
#define NC_AUTOFSCTRL17            0x340c
#define NC_AUTOFSCTRL17_PD_IDLE_PD_PC_PDS_DATA_BYPASS_SHIFT                   1
#define NC_AUTOFSCTRL17_PD_IDLE_PD_PC_PDS_DATA_BYPASS_MASK                    0x00000002
#define NC_AUTOFSCTRL17_SRT_IDLE_RDAT_DATA_BYPASS_SHIFT                       2
#define NC_AUTOFSCTRL17_SRT_IDLE_RDAT_DATA_BYPASS_MASK                        0x00000004
#define NC_AUTOFSCTRL17_SRT_IDLE_CRSP_DATA_BYPASS_SHIFT                       3
#define NC_AUTOFSCTRL17_SRT_IDLE_CRSP_DATA_BYPASS_MASK                        0x00000008
#define NC_AUTOFSCTRL17_SRT_IDLE_WDAT_DATA_BYPASS_SHIFT                       4
#define NC_AUTOFSCTRL17_SRT_IDLE_WDAT_DATA_BYPASS_MASK                        0x00000010
#define NC_AUTOFSCTRL17_SRT_IDLE_REQ_DATA_BYPASS_SHIFT                        5
#define NC_AUTOFSCTRL17_SRT_IDLE_REQ_DATA_BYPASS_MASK                         0x00000020
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB3_OSD_DATA_BYPASS_SHIFT              6
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB3_OSD_DATA_BYPASS_MASK               0x00000040
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB2_OSD_DATA_BYPASS_SHIFT              7
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB2_OSD_DATA_BYPASS_MASK               0x00000080
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C3_OSD_DATA_BYPASS_SHIFT                  8
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C3_OSD_DATA_BYPASS_MASK                   0x00000100
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C2_OSD_DATA_BYPASS_SHIFT                  9
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C2_OSD_DATA_BYPASS_MASK                   0x00000200
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB1_OSD_DATA_BYPASS_SHIFT              10
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB1_OSD_DATA_BYPASS_MASK               0x00000400
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB0_OSD_DATA_BYPASS_SHIFT              11
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2B_SUB0_OSD_DATA_BYPASS_MASK               0x00000800
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C1_OSD_DATA_BYPASS_SHIFT                  12
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C1_OSD_DATA_BYPASS_MASK                   0x00001000
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C0_OSD_DATA_BYPASS_SHIFT                  13
#define NC_AUTOFSCTRL17_IDLE_FLAG_L2C0_OSD_DATA_BYPASS_MASK                   0x00002000
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU3_MIF_DDR_DATA_BYPASS_SHIFT               14
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU3_MIF_DDR_DATA_BYPASS_MASK                0x00004000
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU2_MIF_DDR_DATA_BYPASS_SHIFT               15
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU2_MIF_DDR_DATA_BYPASS_MASK                0x00008000
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU1_MIF_DDR_DATA_BYPASS_SHIFT               16
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU1_MIF_DDR_DATA_BYPASS_MASK                0x00010000
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU0_MIF_DDR_DATA_BYPASS_SHIFT               17
#define NC_AUTOFSCTRL17_IDLE_FLAG_CU0_MIF_DDR_DATA_BYPASS_MASK                0x00020000
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU3_NOC_DATA_BYPASS_SHIFT             19
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU3_NOC_DATA_BYPASS_MASK              0x00080000
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU2_NOC_DATA_BYPASS_SHIFT             20
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU2_NOC_DATA_BYPASS_MASK              0x00100000
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU1_NOC_DATA_BYPASS_SHIFT             21
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU1_NOC_DATA_BYPASS_MASK              0x00200000
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU0_NOC_DATA_BYPASS_SHIFT             22
#define NC_AUTOFSCTRL17_IDLE_FLAG_SMMU_TBU0_NOC_DATA_BYPASS_MASK              0x00400000
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_TCU_DATA_BYPASS_SHIFT                  23
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_TCU_DATA_BYPASS_MASK                   0x00800000
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_SRT_BYPASS_SHIFT                       24
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_SRT_BYPASS_MASK                        0x01000000
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_DRT_BYPASS_SHIFT                       25
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_DRT_BYPASS_MASK                        0x02000000
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_AA_BYPASS_SHIFT                        26
#define NC_AUTOFSCTRL17_IDLE_FLAG_BELL_AA_BYPASS_MASK                         0x04000000
#define NC_AUTOFSCTRL17_IDLE_FLAG_TPC_BELL_TCU_NOC_DATA_BYPASS_SHIFT          27
#define NC_AUTOFSCTRL17_IDLE_FLAG_TPC_BELL_TCU_NOC_DATA_BYPASS_MASK           0x08000000
#define NC_AUTOFSCTRL17_IDLE_FLAG_PERFSTAT_BELL_TCU_NOC_DATA_BYPASS_SHIFT     28
#define NC_AUTOFSCTRL17_IDLE_FLAG_PERFSTAT_BELL_TCU_NOC_DATA_BYPASS_MASK      0x10000000
#define NC_AUTOFSCTRL18            0x3410
#define NC_AUTOFSCTRL18_IDLE_FLAG_AA_CUP_MAINBUS_BYPASS_SHIFT                 0
#define NC_AUTOFSCTRL18_IDLE_FLAG_AA_CUP_MAINBUS_BYPASS_MASK                  0x00000001
#define NC_AUTOFSCTRL18_PD_IDLE_PD_PC_PDS_MAINBUS_BYPASS_SHIFT                1
#define NC_AUTOFSCTRL18_PD_IDLE_PD_PC_PDS_MAINBUS_BYPASS_MASK                 0x00000002
#define NC_AUTOFSCTRL18_SRT_IDLE_RDAT_MAINBUS_BYPASS_SHIFT                    2
#define NC_AUTOFSCTRL18_SRT_IDLE_RDAT_MAINBUS_BYPASS_MASK                     0x00000004
#define NC_AUTOFSCTRL18_SRT_IDLE_CRSP_MAINBUS_BYPASS_SHIFT                    3
#define NC_AUTOFSCTRL18_SRT_IDLE_CRSP_MAINBUS_BYPASS_MASK                     0x00000008
#define NC_AUTOFSCTRL18_SRT_IDLE_WDAT_MAINBUS_BYPASS_SHIFT                    4
#define NC_AUTOFSCTRL18_SRT_IDLE_WDAT_MAINBUS_BYPASS_MASK                     0x00000010
#define NC_AUTOFSCTRL18_SRT_IDLE_REQ_MAINBUS_BYPASS_SHIFT                     5
#define NC_AUTOFSCTRL18_SRT_IDLE_REQ_MAINBUS_BYPASS_MASK                      0x00000020
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU3_MIF_DDR_MAINBUS_BYPASS_SHIFT            6
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU3_MIF_DDR_MAINBUS_BYPASS_MASK             0x00000040
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU2_MIF_DDR_MAINBUS_BYPASS_SHIFT            7
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU2_MIF_DDR_MAINBUS_BYPASS_MASK             0x00000080
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU1_MIF_DDR_MAINBUS_BYPASS_SHIFT            8
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU1_MIF_DDR_MAINBUS_BYPASS_MASK             0x00000100
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU0_MIF_DDR_MAINBUS_BYPASS_SHIFT            9
#define NC_AUTOFSCTRL18_IDLE_FLAG_CU0_MIF_DDR_MAINBUS_BYPASS_MASK             0x00000200
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE3_CUB_MAINBUS_BYPASS_SHIFT               10
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE3_CUB_MAINBUS_BYPASS_MASK                0x00000400
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE2_CUB_MAINBUS_BYPASS_SHIFT               11
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE2_CUB_MAINBUS_BYPASS_MASK                0x00000800
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE1_CUB_MAINBUS_BYPASS_SHIFT               12
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE1_CUB_MAINBUS_BYPASS_MASK                0x00001000
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE0_CUB_MAINBUS_BYPASS_SHIFT               13
#define NC_AUTOFSCTRL18_IDLE_FLAG_STE0_CUB_MAINBUS_BYPASS_MASK                0x00002000
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU3_CUB_MAINBUS_BYPASS_SHIFT          14
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU3_CUB_MAINBUS_BYPASS_MASK           0x00004000
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU2_CUB_MAINBUS_BYPASS_SHIFT          15
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU2_CUB_MAINBUS_BYPASS_MASK           0x00008000
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU1_CUB_MAINBUS_BYPASS_SHIFT          16
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU1_CUB_MAINBUS_BYPASS_MASK           0x00010000
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU0_CUB_MAINBUS_BYPASS_SHIFT          17
#define NC_AUTOFSCTRL18_IDLE_FLAG_SMMU_TBU0_CUB_MAINBUS_BYPASS_MASK           0x00020000
#define NC_AUTOFSCTRL18_NPU_NOC_PORT_NO_PENDING_TRANS_MAINBUS_BYPASS_SHIFT    18
#define NC_AUTOFSCTRL18_NPU_NOC_PORT_NO_PENDING_TRANS_MAINBUS_BYPASS_MASK     0x003c0000
#define NC_AUTOFSCTRL18_PAXC_NPU_NO_PENDING_MAINBUS_BYPASS_SHIFT              22
#define NC_AUTOFSCTRL18_PAXC_NPU_NO_PENDING_MAINBUS_BYPASS_MASK               0x00400000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB3_OSD_MAINBUS_BYPASS_SHIFT           23
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB3_OSD_MAINBUS_BYPASS_MASK            0x00800000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB2_OSD_MAINBUS_BYPASS_SHIFT           24
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB2_OSD_MAINBUS_BYPASS_MASK            0x01000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C3_OSD_MAINBUS_BYPASS_SHIFT               25
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C3_OSD_MAINBUS_BYPASS_MASK                0x02000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C2_OSD_MAINBUS_BYPASS_SHIFT               26
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C2_OSD_MAINBUS_BYPASS_MASK                0x04000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB1_OSD_MAINBUS_BYPASS_SHIFT           27
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB1_OSD_MAINBUS_BYPASS_MASK            0x08000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB0_OSD_MAINBUS_BYPASS_SHIFT           28
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2B_SUB0_OSD_MAINBUS_BYPASS_MASK            0x10000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C1_OSD_MAINBUS_BYPASS_SHIFT               29
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C1_OSD_MAINBUS_BYPASS_MASK                0x20000000
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C0_OSD_MAINBUS_BYPASS_SHIFT               30
#define NC_AUTOFSCTRL18_IDLE_FLAG_L2C0_OSD_MAINBUS_BYPASS_MASK                0x40000000
#define NC_NPU_CRG_VERSION         0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_lock_state_vdsp :  1;
        unsigned int pll_lock_vdsp       :  1;
        unsigned int pll_lock_state_core :  1;
        unsigned int pll_lock_core       :  1;
        unsigned int reserved_0          : 28;
    } reg;
} nc_pll_lock_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_vdsp :  1;
        unsigned int intr_mask_pll_unlock_vdsp  :  1;
        unsigned int intr_mask_pll_ini_err_vdsp :  1;
        unsigned int intr_mask_vote_en_err_core :  1;
        unsigned int intr_mask_pll_unlock_core  :  1;
        unsigned int intr_mask_pll_ini_err_core :  1;
        unsigned int reserved_0                 : 26;
    } reg;
} nc_pll_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_vdsp :  1;
        unsigned int intr_clear_pll_unlock_vdsp  :  1;
        unsigned int intr_clear_pll_ini_err_vdsp :  1;
        unsigned int intr_clear_vote_en_err_core :  1;
        unsigned int intr_clear_pll_unlock_core  :  1;
        unsigned int intr_clear_pll_ini_err_core :  1;
        unsigned int reserved_0                  : 26;
    } reg;
} nc_pll_intr_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_vdsp :  1;
        unsigned int intr_pll_unlock_status_vdsp  :  1;
        unsigned int intr_pll_ini_err_status_vdsp :  1;
        unsigned int intr_vote_en_err_status_core :  1;
        unsigned int intr_pll_unlock_status_core  :  1;
        unsigned int intr_pll_ini_err_status_core :  1;
        unsigned int reserved_0                   : 26;
    } reg;
} nc_pll_intr_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_vdsp :  1;
        unsigned int intr_pll_unlock_status_msk_vdsp  :  1;
        unsigned int intr_pll_ini_err_status_msk_vdsp :  1;
        unsigned int intr_vote_en_err_status_msk_core :  1;
        unsigned int intr_pll_unlock_status_msk_core  :  1;
        unsigned int intr_pll_ini_err_status_msk_core :  1;
        unsigned int reserved_0                       : 26;
    } reg;
} nc_pll_intr_status_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_npu_sbi         :  1;
        unsigned int gt_clk_npu_sbi          :  1;
        unsigned int gt_pclk_npu_dmmu        :  1;
        unsigned int gt_clk_npu_dmmu         :  1;
        unsigned int gt_pclk_npu_stg7        :  1;
        unsigned int gt_clk_npu_tbu7         :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_clk_npu_tbu6         :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_npu_tbu5         :  1;
        unsigned int gt_pclk_npu_stg4        :  1;
        unsigned int gt_clk_npu_tbu4         :  1;
        unsigned int gt_pclk_npu_tcu         :  1;
        unsigned int gt_clk_npu_tcu          :  1;
        unsigned int gt_clk_npu_noc_data     :  1;
        unsigned int gt_clk_npu_vdsp_atb_m   :  1;
        unsigned int gt_pclk_npu_vdsp_dbg_s  :  1;
        unsigned int gt_aclk_npu_vdsp        :  1;
        unsigned int gt_pclk_npu_vdsp        :  1;
        unsigned int gt_clk_npu_vdsp_core    :  1;
        unsigned int gt_pclk_npu_stg3        :  1;
        unsigned int gt_clk_npu_bell_tcu     :  1;
        unsigned int gt_pclk_npu_stg2        :  1;
        unsigned int gt_clk_npu_smmu_ctrl    :  1;
        unsigned int gt_pclk_npu_stg1        :  1;
        unsigned int gt_clk_npu_main_cub_bus :  1;
        unsigned int gt_pclk_npu_stg0        :  1;
        unsigned int gt_clk_npu_tbu0123      :  1;
        unsigned int gt_pclk_npu_cub_bus     :  1;
        unsigned int gt_clk_npu_cub_bus      :  1;
        unsigned int gt_clk_npu_smmu_cfg     :  1;
        unsigned int gt_pclk_npu_tpc5        :  1;
    } reg;
} nc_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_npu_sbi         :  1;
        unsigned int gt_clk_npu_sbi          :  1;
        unsigned int gt_pclk_npu_dmmu        :  1;
        unsigned int gt_clk_npu_dmmu         :  1;
        unsigned int gt_pclk_npu_stg7        :  1;
        unsigned int gt_clk_npu_tbu7         :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_clk_npu_tbu6         :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_npu_tbu5         :  1;
        unsigned int gt_pclk_npu_stg4        :  1;
        unsigned int gt_clk_npu_tbu4         :  1;
        unsigned int gt_pclk_npu_tcu         :  1;
        unsigned int gt_clk_npu_tcu          :  1;
        unsigned int gt_clk_npu_noc_data     :  1;
        unsigned int gt_clk_npu_vdsp_atb_m   :  1;
        unsigned int gt_pclk_npu_vdsp_dbg_s  :  1;
        unsigned int gt_aclk_npu_vdsp        :  1;
        unsigned int gt_pclk_npu_vdsp        :  1;
        unsigned int gt_clk_npu_vdsp_core    :  1;
        unsigned int gt_pclk_npu_stg3        :  1;
        unsigned int gt_clk_npu_bell_tcu     :  1;
        unsigned int gt_pclk_npu_stg2        :  1;
        unsigned int gt_clk_npu_smmu_ctrl    :  1;
        unsigned int gt_pclk_npu_stg1        :  1;
        unsigned int gt_clk_npu_main_cub_bus :  1;
        unsigned int gt_pclk_npu_stg0        :  1;
        unsigned int gt_clk_npu_tbu0123      :  1;
        unsigned int gt_pclk_npu_cub_bus     :  1;
        unsigned int gt_clk_npu_cub_bus      :  1;
        unsigned int gt_clk_npu_smmu_cfg     :  1;
        unsigned int gt_pclk_npu_tpc5        :  1;
    } reg;
} nc_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_npu_sbi         :  1;
        unsigned int gt_clk_npu_sbi          :  1;
        unsigned int gt_pclk_npu_dmmu        :  1;
        unsigned int gt_clk_npu_dmmu         :  1;
        unsigned int gt_pclk_npu_stg7        :  1;
        unsigned int gt_clk_npu_tbu7         :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_clk_npu_tbu6         :  1;
        unsigned int reserved_1              :  1;
        unsigned int gt_clk_npu_tbu5         :  1;
        unsigned int gt_pclk_npu_stg4        :  1;
        unsigned int gt_clk_npu_tbu4         :  1;
        unsigned int gt_pclk_npu_tcu         :  1;
        unsigned int gt_clk_npu_tcu          :  1;
        unsigned int gt_clk_npu_noc_data     :  1;
        unsigned int gt_clk_npu_vdsp_atb_m   :  1;
        unsigned int gt_pclk_npu_vdsp_dbg_s  :  1;
        unsigned int gt_aclk_npu_vdsp        :  1;
        unsigned int gt_pclk_npu_vdsp        :  1;
        unsigned int gt_clk_npu_vdsp_core    :  1;
        unsigned int gt_pclk_npu_stg3        :  1;
        unsigned int gt_clk_npu_bell_tcu     :  1;
        unsigned int gt_pclk_npu_stg2        :  1;
        unsigned int gt_clk_npu_smmu_ctrl    :  1;
        unsigned int gt_pclk_npu_stg1        :  1;
        unsigned int gt_clk_npu_main_cub_bus :  1;
        unsigned int gt_pclk_npu_stg0        :  1;
        unsigned int gt_clk_npu_tbu0123      :  1;
        unsigned int gt_pclk_npu_cub_bus     :  1;
        unsigned int gt_clk_npu_cub_bus      :  1;
        unsigned int gt_clk_npu_smmu_cfg     :  1;
        unsigned int gt_pclk_npu_tpc5        :  1;
    } reg;
} nc_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_npu_sbi         :  1;
        unsigned int st_clk_npu_sbi          :  1;
        unsigned int st_pclk_npu_dmmu        :  1;
        unsigned int st_clk_npu_dmmu         :  1;
        unsigned int st_pclk_npu_stg7        :  1;
        unsigned int st_clk_npu_tbu7         :  1;
        unsigned int reserved_0              :  1;
        unsigned int st_clk_npu_tbu6         :  1;
        unsigned int reserved_1              :  1;
        unsigned int st_clk_npu_tbu5         :  1;
        unsigned int st_pclk_npu_stg4        :  1;
        unsigned int st_clk_npu_tbu4         :  1;
        unsigned int st_pclk_npu_tcu         :  1;
        unsigned int st_clk_npu_tcu          :  1;
        unsigned int st_clk_npu_noc_data     :  1;
        unsigned int st_clk_npu_vdsp_atb_m   :  1;
        unsigned int st_pclk_npu_vdsp_dbg_s  :  1;
        unsigned int st_aclk_npu_vdsp        :  1;
        unsigned int st_pclk_npu_vdsp        :  1;
        unsigned int st_clk_npu_vdsp_core    :  1;
        unsigned int st_pclk_npu_stg3        :  1;
        unsigned int st_clk_npu_bell_tcu     :  1;
        unsigned int st_pclk_npu_stg2        :  1;
        unsigned int st_clk_npu_smmu_ctrl    :  1;
        unsigned int st_pclk_npu_stg1        :  1;
        unsigned int st_clk_npu_main_cub_bus :  1;
        unsigned int st_pclk_npu_stg0        :  1;
        unsigned int st_clk_npu_tbu0123      :  1;
        unsigned int st_pclk_npu_cub_bus     :  1;
        unsigned int st_clk_npu_cub_bus      :  1;
        unsigned int st_clk_npu_smmu_cfg     :  1;
        unsigned int st_pclk_npu_tpc5        :  1;
    } reg;
} nc_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_procm        :  1;
        unsigned int gt_clk_npu_hpm3         :  1;
        unsigned int gt_clk_npu_hpm2         :  1;
        unsigned int gt_clk_npu_hpm1         :  1;
        unsigned int gt_clk_npu_hpm0         :  1;
        unsigned int gt_clk_npu_subsys_atb   :  1;
        unsigned int gt_clk_npu_core_dap     :  1;
        unsigned int gt_pclk_npu_misc        :  1;
        unsigned int gt_pclk_npu_debug_misc  :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_npu_tpc4        :  1;
        unsigned int gt_pclk_npu_tpc3        :  1;
        unsigned int gt_pclk_npu_tpc2        :  1;
        unsigned int gt_pclk_npu_tpc1        :  1;
        unsigned int gt_pclk_npu_tpc0        :  1;
        unsigned int gt_clk_npu_vdsp_fw      :  1;
        unsigned int gt_pclk_npu_sys_ctrl_s  :  1;
        unsigned int gt_pclk_npu_sys_ctrl_ns :  1;
        unsigned int gt_pclk_npu_s_ipcm      :  1;
        unsigned int gt_pclk_npu_ns_ipcm1    :  1;
        unsigned int gt_pclk_npu_ns_ipcm0    :  1;
        unsigned int gt_pclk_npu_ste4        :  1;
        unsigned int gt_pclk_npu_ste3        :  1;
        unsigned int gt_pclk_npu_ste2        :  1;
        unsigned int gt_pclk_npu_ste1        :  1;
        unsigned int gt_pclk_npu_ste0        :  1;
        unsigned int gt_clk_soft_core_vdcs   :  1;
        unsigned int gt_clk_soft_vdsp_vdcs   :  1;
        unsigned int reserved_1              :  4;
    } reg;
} nc_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_procm        :  1;
        unsigned int gt_clk_npu_hpm3         :  1;
        unsigned int gt_clk_npu_hpm2         :  1;
        unsigned int gt_clk_npu_hpm1         :  1;
        unsigned int gt_clk_npu_hpm0         :  1;
        unsigned int gt_clk_npu_subsys_atb   :  1;
        unsigned int gt_clk_npu_core_dap     :  1;
        unsigned int gt_pclk_npu_misc        :  1;
        unsigned int gt_pclk_npu_debug_misc  :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_npu_tpc4        :  1;
        unsigned int gt_pclk_npu_tpc3        :  1;
        unsigned int gt_pclk_npu_tpc2        :  1;
        unsigned int gt_pclk_npu_tpc1        :  1;
        unsigned int gt_pclk_npu_tpc0        :  1;
        unsigned int gt_clk_npu_vdsp_fw      :  1;
        unsigned int gt_pclk_npu_sys_ctrl_s  :  1;
        unsigned int gt_pclk_npu_sys_ctrl_ns :  1;
        unsigned int gt_pclk_npu_s_ipcm      :  1;
        unsigned int gt_pclk_npu_ns_ipcm1    :  1;
        unsigned int gt_pclk_npu_ns_ipcm0    :  1;
        unsigned int gt_pclk_npu_ste4        :  1;
        unsigned int gt_pclk_npu_ste3        :  1;
        unsigned int gt_pclk_npu_ste2        :  1;
        unsigned int gt_pclk_npu_ste1        :  1;
        unsigned int gt_pclk_npu_ste0        :  1;
        unsigned int gt_clk_soft_core_vdcs   :  1;
        unsigned int gt_clk_soft_vdsp_vdcs   :  1;
        unsigned int reserved_1              :  4;
    } reg;
} nc_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_procm        :  1;
        unsigned int gt_clk_npu_hpm3         :  1;
        unsigned int gt_clk_npu_hpm2         :  1;
        unsigned int gt_clk_npu_hpm1         :  1;
        unsigned int gt_clk_npu_hpm0         :  1;
        unsigned int gt_clk_npu_subsys_atb   :  1;
        unsigned int gt_clk_npu_core_dap     :  1;
        unsigned int gt_pclk_npu_misc        :  1;
        unsigned int gt_pclk_npu_debug_misc  :  1;
        unsigned int reserved_0              :  1;
        unsigned int gt_pclk_npu_tpc4        :  1;
        unsigned int gt_pclk_npu_tpc3        :  1;
        unsigned int gt_pclk_npu_tpc2        :  1;
        unsigned int gt_pclk_npu_tpc1        :  1;
        unsigned int gt_pclk_npu_tpc0        :  1;
        unsigned int gt_clk_npu_vdsp_fw      :  1;
        unsigned int gt_pclk_npu_sys_ctrl_s  :  1;
        unsigned int gt_pclk_npu_sys_ctrl_ns :  1;
        unsigned int gt_pclk_npu_s_ipcm      :  1;
        unsigned int gt_pclk_npu_ns_ipcm1    :  1;
        unsigned int gt_pclk_npu_ns_ipcm0    :  1;
        unsigned int gt_pclk_npu_ste4        :  1;
        unsigned int gt_pclk_npu_ste3        :  1;
        unsigned int gt_pclk_npu_ste2        :  1;
        unsigned int gt_pclk_npu_ste1        :  1;
        unsigned int gt_pclk_npu_ste0        :  1;
        unsigned int gt_clk_soft_core_vdcs   :  1;
        unsigned int gt_clk_soft_vdsp_vdcs   :  1;
        unsigned int reserved_1              :  4;
    } reg;
} nc_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_npu_procm        :  1;
        unsigned int st_clk_npu_hpm3         :  1;
        unsigned int st_clk_npu_hpm2         :  1;
        unsigned int st_clk_npu_hpm1         :  1;
        unsigned int st_clk_npu_hpm0         :  1;
        unsigned int st_clk_npu_subsys_atb   :  1;
        unsigned int st_clk_npu_core_dap     :  1;
        unsigned int st_pclk_npu_misc        :  1;
        unsigned int st_pclk_npu_debug_misc  :  1;
        unsigned int reserved_0              :  1;
        unsigned int st_pclk_npu_tpc4        :  1;
        unsigned int st_pclk_npu_tpc3        :  1;
        unsigned int st_pclk_npu_tpc2        :  1;
        unsigned int st_pclk_npu_tpc1        :  1;
        unsigned int st_pclk_npu_tpc0        :  1;
        unsigned int st_clk_npu_vdsp_fw      :  1;
        unsigned int st_pclk_npu_sys_ctrl_s  :  1;
        unsigned int st_pclk_npu_sys_ctrl_ns :  1;
        unsigned int st_pclk_npu_s_ipcm      :  1;
        unsigned int st_pclk_npu_ns_ipcm1    :  1;
        unsigned int st_pclk_npu_ns_ipcm0    :  1;
        unsigned int st_pclk_npu_ste4        :  1;
        unsigned int st_pclk_npu_ste3        :  1;
        unsigned int st_pclk_npu_ste2        :  1;
        unsigned int st_pclk_npu_ste1        :  1;
        unsigned int st_pclk_npu_ste0        :  1;
        unsigned int reserved_1              :  6;
    } reg;
} nc_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdsp_pll_logic :  1;
        unsigned int gt_clk_core_pll_logic :  1;
        unsigned int gt_pclk_npu_dpm       :  1;
        unsigned int gt_clk_npu_dpm        :  1;
        unsigned int gt_clk_npu_dpm_dpp    :  1;
        unsigned int gt_pclk_npu_perf      :  1;
        unsigned int gt_pclk_npu_wtd1      :  1;
        unsigned int gt_pclk_npu_wtd0      :  1;
        unsigned int gt_clk_npu_wtd1       :  1;
        unsigned int gt_clk_npu_wtd0       :  1;
        unsigned int gt_pclk_npu_timer     :  1;
        unsigned int gt_clk_npu_timer1     :  1;
        unsigned int gt_clk_npu_timer0     :  1;
        unsigned int gt_pclk_npu_uart1     :  1;
        unsigned int gt_clk_npu_uart1      :  1;
        unsigned int gt_pclk_npu_uart0     :  1;
        unsigned int gt_clk_npu_uart0      :  1;
        unsigned int gt_clk_sys2bell_ctrl  :  1;
        unsigned int gt_clk_sys2bell_bus   :  1;
        unsigned int gt_pclk_sys2bell      :  1;
        unsigned int gt_aclk_sys2bell      :  1;
        unsigned int reserved_0            : 11;
    } reg;
} nc_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdsp_pll_logic :  1;
        unsigned int gt_clk_core_pll_logic :  1;
        unsigned int gt_pclk_npu_dpm       :  1;
        unsigned int gt_clk_npu_dpm        :  1;
        unsigned int gt_clk_npu_dpm_dpp    :  1;
        unsigned int gt_pclk_npu_perf      :  1;
        unsigned int gt_pclk_npu_wtd1      :  1;
        unsigned int gt_pclk_npu_wtd0      :  1;
        unsigned int gt_clk_npu_wtd1       :  1;
        unsigned int gt_clk_npu_wtd0       :  1;
        unsigned int gt_pclk_npu_timer     :  1;
        unsigned int gt_clk_npu_timer1     :  1;
        unsigned int gt_clk_npu_timer0     :  1;
        unsigned int gt_pclk_npu_uart1     :  1;
        unsigned int gt_clk_npu_uart1      :  1;
        unsigned int gt_pclk_npu_uart0     :  1;
        unsigned int gt_clk_npu_uart0      :  1;
        unsigned int gt_clk_sys2bell_ctrl  :  1;
        unsigned int gt_clk_sys2bell_bus   :  1;
        unsigned int gt_pclk_sys2bell      :  1;
        unsigned int gt_aclk_sys2bell      :  1;
        unsigned int reserved_0            : 11;
    } reg;
} nc_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_vdsp_pll_logic :  1;
        unsigned int gt_clk_core_pll_logic :  1;
        unsigned int gt_pclk_npu_dpm       :  1;
        unsigned int gt_clk_npu_dpm        :  1;
        unsigned int gt_clk_npu_dpm_dpp    :  1;
        unsigned int gt_pclk_npu_perf      :  1;
        unsigned int gt_pclk_npu_wtd1      :  1;
        unsigned int gt_pclk_npu_wtd0      :  1;
        unsigned int gt_clk_npu_wtd1       :  1;
        unsigned int gt_clk_npu_wtd0       :  1;
        unsigned int gt_pclk_npu_timer     :  1;
        unsigned int gt_clk_npu_timer1     :  1;
        unsigned int gt_clk_npu_timer0     :  1;
        unsigned int gt_pclk_npu_uart1     :  1;
        unsigned int gt_clk_npu_uart1      :  1;
        unsigned int gt_pclk_npu_uart0     :  1;
        unsigned int gt_clk_npu_uart0      :  1;
        unsigned int gt_clk_sys2bell_ctrl  :  1;
        unsigned int gt_clk_sys2bell_bus   :  1;
        unsigned int gt_pclk_sys2bell      :  1;
        unsigned int gt_aclk_sys2bell      :  1;
        unsigned int reserved_0            : 11;
    } reg;
} nc_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_vdsp_pll_logic :  1;
        unsigned int st_clk_core_pll_logic :  1;
        unsigned int st_pclk_npu_dpm       :  1;
        unsigned int st_clk_npu_dpm        :  1;
        unsigned int st_clk_npu_dpm_dpp    :  1;
        unsigned int st_pclk_npu_perf      :  1;
        unsigned int st_pclk_npu_wtd1      :  1;
        unsigned int st_pclk_npu_wtd0      :  1;
        unsigned int st_clk_npu_wtd1       :  1;
        unsigned int st_clk_npu_wtd0       :  1;
        unsigned int st_pclk_npu_timer     :  1;
        unsigned int st_clk_npu_timer1     :  1;
        unsigned int st_clk_npu_timer0     :  1;
        unsigned int st_pclk_npu_uart1     :  1;
        unsigned int st_clk_npu_uart1      :  1;
        unsigned int st_pclk_npu_uart0     :  1;
        unsigned int st_clk_npu_uart0      :  1;
        unsigned int st_clk_sys2bell_ctrl  :  1;
        unsigned int st_clk_sys2bell_bus   :  1;
        unsigned int st_pclk_sys2bell      :  1;
        unsigned int st_aclk_sys2bell      :  1;
        unsigned int reserved_0            : 11;
    } reg;
} nc_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_mcu_core    :  1;
        unsigned int gt_clk_npu_mcu_iwic    :  1;
        unsigned int gt_clk_npu_mcu_dbg     :  1;
        unsigned int gt_clk_npu_mcu_systick :  1;
        unsigned int gt_aclk_npu_mcu        :  1;
        unsigned int gt_clk_npu_mcu_atb_m   :  1;
        unsigned int gt_pclk_npu_mcu_dbg_s  :  1;
        unsigned int gt_pclk_npu_mcu        :  1;
        unsigned int reserved_0             : 24;
    } reg;
} nc_clkgt3_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_mcu_core    :  1;
        unsigned int gt_clk_npu_mcu_iwic    :  1;
        unsigned int gt_clk_npu_mcu_dbg     :  1;
        unsigned int gt_clk_npu_mcu_systick :  1;
        unsigned int gt_aclk_npu_mcu        :  1;
        unsigned int gt_clk_npu_mcu_atb_m   :  1;
        unsigned int gt_pclk_npu_mcu_dbg_s  :  1;
        unsigned int gt_pclk_npu_mcu        :  1;
        unsigned int reserved_0             : 24;
    } reg;
} nc_clkgt3_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_npu_mcu_core    :  1;
        unsigned int gt_clk_npu_mcu_iwic    :  1;
        unsigned int gt_clk_npu_mcu_dbg     :  1;
        unsigned int gt_clk_npu_mcu_systick :  1;
        unsigned int gt_aclk_npu_mcu        :  1;
        unsigned int gt_clk_npu_mcu_atb_m   :  1;
        unsigned int gt_pclk_npu_mcu_dbg_s  :  1;
        unsigned int gt_pclk_npu_mcu        :  1;
        unsigned int reserved_0             : 24;
    } reg;
} nc_clkgt3_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_npu_mcu_core    :  1;
        unsigned int st_clk_npu_mcu_iwic    :  1;
        unsigned int st_clk_npu_mcu_dbg     :  1;
        unsigned int st_clk_npu_mcu_systick :  1;
        unsigned int st_aclk_npu_mcu        :  1;
        unsigned int st_clk_npu_mcu_atb_m   :  1;
        unsigned int st_pclk_npu_mcu_dbg_s  :  1;
        unsigned int st_pclk_npu_mcu        :  1;
        unsigned int reserved_0             : 24;
    } reg;
} nc_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bell_cmo            :  1;
        unsigned int gt_pclk_bell_l2b           :  1;
        unsigned int gt_clk_bell_l2b            :  1;
        unsigned int gt_pclk_bell_l2c           :  1;
        unsigned int gt_clk_bell_l2c            :  1;
        unsigned int gt_pclk_bell_drt           :  1;
        unsigned int gt_clk_bell_drt            :  1;
        unsigned int gt_aclk_bell_cp_mst        :  1;
        unsigned int gt_pclk_bell_ctrl          :  1;
        unsigned int gt_clk_bell_ctrl           :  1;
        unsigned int gt_clk_bell_cu1_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu1           :  1;
        unsigned int gt_clk_bell_cu1_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu1            :  1;
        unsigned int gt_clk_bell_cu0_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu0           :  1;
        unsigned int gt_clk_bell_cu0_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu0            :  1;
        unsigned int reserved_0                 : 14;
    } reg;
} nc_clkgt4_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bell_cmo            :  1;
        unsigned int gt_pclk_bell_l2b           :  1;
        unsigned int gt_clk_bell_l2b            :  1;
        unsigned int gt_pclk_bell_l2c           :  1;
        unsigned int gt_clk_bell_l2c            :  1;
        unsigned int gt_pclk_bell_drt           :  1;
        unsigned int gt_clk_bell_drt            :  1;
        unsigned int gt_aclk_bell_cp_mst        :  1;
        unsigned int gt_pclk_bell_ctrl          :  1;
        unsigned int gt_clk_bell_ctrl           :  1;
        unsigned int gt_clk_bell_cu1_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu1           :  1;
        unsigned int gt_clk_bell_cu1_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu1            :  1;
        unsigned int gt_clk_bell_cu0_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu0           :  1;
        unsigned int gt_clk_bell_cu0_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu0            :  1;
        unsigned int reserved_0                 : 14;
    } reg;
} nc_clkgt4_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_bell_cmo            :  1;
        unsigned int gt_pclk_bell_l2b           :  1;
        unsigned int gt_clk_bell_l2b            :  1;
        unsigned int gt_pclk_bell_l2c           :  1;
        unsigned int gt_clk_bell_l2c            :  1;
        unsigned int gt_pclk_bell_drt           :  1;
        unsigned int gt_clk_bell_drt            :  1;
        unsigned int gt_aclk_bell_cp_mst        :  1;
        unsigned int gt_pclk_bell_ctrl          :  1;
        unsigned int gt_clk_bell_ctrl           :  1;
        unsigned int gt_clk_bell_cu1_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu1           :  1;
        unsigned int gt_clk_bell_cu1_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu1            :  1;
        unsigned int gt_clk_bell_cu0_warp_cmd   :  1;
        unsigned int gt_pclk_bell_cu0           :  1;
        unsigned int gt_clk_bell_cu0_aa_cup_mst :  1;
        unsigned int gt_clk_bell_cu0            :  1;
        unsigned int reserved_0                 : 14;
    } reg;
} nc_clkgt4_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_bell_cmo            :  1;
        unsigned int st_pclk_bell_l2b           :  1;
        unsigned int st_clk_bell_l2b            :  1;
        unsigned int st_pclk_bell_l2c           :  1;
        unsigned int st_clk_bell_l2c            :  1;
        unsigned int st_pclk_bell_drt           :  1;
        unsigned int st_clk_bell_drt            :  1;
        unsigned int st_aclk_bell_cp_mst        :  1;
        unsigned int st_pclk_bell_ctrl          :  1;
        unsigned int st_clk_bell_ctrl           :  1;
        unsigned int st_clk_bell_cu1_warp_cmd   :  1;
        unsigned int st_pclk_bell_cu1           :  1;
        unsigned int st_clk_bell_cu1_aa_cup_mst :  1;
        unsigned int st_clk_bell_cu1            :  1;
        unsigned int st_clk_bell_cu0_warp_cmd   :  1;
        unsigned int st_pclk_bell_cu0           :  1;
        unsigned int st_clk_bell_cu0_aa_cup_mst :  1;
        unsigned int st_clk_bell_cu0            :  1;
        unsigned int reserved_0                 : 14;
    } reg;
} nc_clkst4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_bell_partition0_l2b :  1;
        unsigned int gt_clk_bell_partition0_l2b  :  1;
        unsigned int gt_pclk_bell_partition0_l2c :  1;
        unsigned int gt_clk_bell_partition0_l2c  :  1;
        unsigned int gt_pclk_bell_partition0_drt :  1;
        unsigned int gt_clk_bell_partition0_drt  :  1;
        unsigned int gt_clk_bell_partition0_ctrl :  1;
        unsigned int gt_clk_bell_cu3_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu3            :  1;
        unsigned int gt_clk_bell_cu3_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu3             :  1;
        unsigned int gt_clk_bell_cu2_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu2            :  1;
        unsigned int gt_clk_bell_cu2_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu2             :  1;
        unsigned int reserved_0                  : 17;
    } reg;
} nc_clkgt5_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_bell_partition0_l2b :  1;
        unsigned int gt_clk_bell_partition0_l2b  :  1;
        unsigned int gt_pclk_bell_partition0_l2c :  1;
        unsigned int gt_clk_bell_partition0_l2c  :  1;
        unsigned int gt_pclk_bell_partition0_drt :  1;
        unsigned int gt_clk_bell_partition0_drt  :  1;
        unsigned int gt_clk_bell_partition0_ctrl :  1;
        unsigned int gt_clk_bell_cu3_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu3            :  1;
        unsigned int gt_clk_bell_cu3_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu3             :  1;
        unsigned int gt_clk_bell_cu2_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu2            :  1;
        unsigned int gt_clk_bell_cu2_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu2             :  1;
        unsigned int reserved_0                  : 17;
    } reg;
} nc_clkgt5_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_bell_partition0_l2b :  1;
        unsigned int gt_clk_bell_partition0_l2b  :  1;
        unsigned int gt_pclk_bell_partition0_l2c :  1;
        unsigned int gt_clk_bell_partition0_l2c  :  1;
        unsigned int gt_pclk_bell_partition0_drt :  1;
        unsigned int gt_clk_bell_partition0_drt  :  1;
        unsigned int gt_clk_bell_partition0_ctrl :  1;
        unsigned int gt_clk_bell_cu3_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu3            :  1;
        unsigned int gt_clk_bell_cu3_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu3             :  1;
        unsigned int gt_clk_bell_cu2_warp_cmd    :  1;
        unsigned int gt_pclk_bell_cu2            :  1;
        unsigned int gt_clk_bell_cu2_aa_cup_mst  :  1;
        unsigned int gt_clk_bell_cu2             :  1;
        unsigned int reserved_0                  : 17;
    } reg;
} nc_clkgt5_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_bell_partition0_l2b :  1;
        unsigned int st_clk_bell_partition0_l2b  :  1;
        unsigned int st_pclk_bell_partition0_l2c :  1;
        unsigned int st_clk_bell_partition0_l2c  :  1;
        unsigned int st_pclk_bell_partition0_drt :  1;
        unsigned int st_clk_bell_partition0_drt  :  1;
        unsigned int st_clk_bell_partition0_ctrl :  1;
        unsigned int st_clk_bell_cu3_warp_cmd    :  1;
        unsigned int st_pclk_bell_cu3            :  1;
        unsigned int st_clk_bell_cu3_aa_cup_mst  :  1;
        unsigned int st_clk_bell_cu3             :  1;
        unsigned int st_clk_bell_cu2_warp_cmd    :  1;
        unsigned int st_pclk_bell_cu2            :  1;
        unsigned int st_clk_bell_cu2_aa_cup_mst  :  1;
        unsigned int st_clk_bell_cu2             :  1;
        unsigned int reserved_0                  : 17;
    } reg;
} nc_clkst5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                :  1;
        unsigned int ip_prst_npu_tpc4_n        :  1;
        unsigned int ip_prst_npu_tpc3_n        :  1;
        unsigned int ip_prst_npu_tpc2_n        :  1;
        unsigned int ip_prst_npu_tpc1_n        :  1;
        unsigned int ip_prst_npu_tpc0_n        :  1;
        unsigned int ip_prst_npu_misc_n        :  1;
        unsigned int ip_prst_npu_debug_misc_n  :  1;
        unsigned int ip_rst_npu_vdsp_fw_n      :  1;
        unsigned int ip_prst_npu_sys_ctrl_s_n  :  1;
        unsigned int ip_prst_npu_sys_ctrl_ns_n :  1;
        unsigned int ip_prst_npu_s_ipcm_n      :  1;
        unsigned int ip_prst_npu_ns_ipcm1_n    :  1;
        unsigned int ip_prst_npu_ns_ipcm0_n    :  1;
        unsigned int ip_rst_npu_sbi_n          :  1;
        unsigned int ip_rst_npu_dmmu_n         :  1;
        unsigned int ip_rst_npu_tbu7_n         :  1;
        unsigned int ip_rst_npu_tbu6_n         :  1;
        unsigned int ip_rst_npu_tbu5_n         :  1;
        unsigned int ip_rst_npu_tbu4_n         :  1;
        unsigned int ip_rst_npu_tcu_n          :  1;
        unsigned int ip_rst_npu_vdsp_core_n    :  1;
        unsigned int ip_rst_npu_tbu3_n         :  1;
        unsigned int ip_rst_npu_tbu2_n         :  1;
        unsigned int ip_rst_npu_tbu1_n         :  1;
        unsigned int ip_rst_npu_tbu0_n         :  1;
        unsigned int ip_rst_npu_cub_bus_n      :  1;
        unsigned int ip_rst_npu_bell_tcu_n     :  1;
        unsigned int ip_rst_npu_smmu_ctrl_n    :  1;
        unsigned int ip_rst_npu_smmu_cfg_n     :  1;
        unsigned int ip_prst_npu_tpc5_n        :  1;
        unsigned int reserved_1                :  1;
    } reg;
} nc_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                :  1;
        unsigned int ip_prst_npu_tpc4_n        :  1;
        unsigned int ip_prst_npu_tpc3_n        :  1;
        unsigned int ip_prst_npu_tpc2_n        :  1;
        unsigned int ip_prst_npu_tpc1_n        :  1;
        unsigned int ip_prst_npu_tpc0_n        :  1;
        unsigned int ip_prst_npu_misc_n        :  1;
        unsigned int ip_prst_npu_debug_misc_n  :  1;
        unsigned int ip_rst_npu_vdsp_fw_n      :  1;
        unsigned int ip_prst_npu_sys_ctrl_s_n  :  1;
        unsigned int ip_prst_npu_sys_ctrl_ns_n :  1;
        unsigned int ip_prst_npu_s_ipcm_n      :  1;
        unsigned int ip_prst_npu_ns_ipcm1_n    :  1;
        unsigned int ip_prst_npu_ns_ipcm0_n    :  1;
        unsigned int ip_rst_npu_sbi_n          :  1;
        unsigned int ip_rst_npu_dmmu_n         :  1;
        unsigned int ip_rst_npu_tbu7_n         :  1;
        unsigned int ip_rst_npu_tbu6_n         :  1;
        unsigned int ip_rst_npu_tbu5_n         :  1;
        unsigned int ip_rst_npu_tbu4_n         :  1;
        unsigned int ip_rst_npu_tcu_n          :  1;
        unsigned int ip_rst_npu_vdsp_core_n    :  1;
        unsigned int ip_rst_npu_tbu3_n         :  1;
        unsigned int ip_rst_npu_tbu2_n         :  1;
        unsigned int ip_rst_npu_tbu1_n         :  1;
        unsigned int ip_rst_npu_tbu0_n         :  1;
        unsigned int ip_rst_npu_cub_bus_n      :  1;
        unsigned int ip_rst_npu_bell_tcu_n     :  1;
        unsigned int ip_rst_npu_smmu_ctrl_n    :  1;
        unsigned int ip_rst_npu_smmu_cfg_n     :  1;
        unsigned int ip_prst_npu_tpc5_n        :  1;
        unsigned int reserved_1                :  1;
    } reg;
} nc_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                :  1;
        unsigned int ip_prst_npu_tpc4_n        :  1;
        unsigned int ip_prst_npu_tpc3_n        :  1;
        unsigned int ip_prst_npu_tpc2_n        :  1;
        unsigned int ip_prst_npu_tpc1_n        :  1;
        unsigned int ip_prst_npu_tpc0_n        :  1;
        unsigned int ip_prst_npu_misc_n        :  1;
        unsigned int ip_prst_npu_debug_misc_n  :  1;
        unsigned int ip_rst_npu_vdsp_fw_n      :  1;
        unsigned int ip_prst_npu_sys_ctrl_s_n  :  1;
        unsigned int ip_prst_npu_sys_ctrl_ns_n :  1;
        unsigned int ip_prst_npu_s_ipcm_n      :  1;
        unsigned int ip_prst_npu_ns_ipcm1_n    :  1;
        unsigned int ip_prst_npu_ns_ipcm0_n    :  1;
        unsigned int ip_rst_npu_sbi_n          :  1;
        unsigned int ip_rst_npu_dmmu_n         :  1;
        unsigned int ip_rst_npu_tbu7_n         :  1;
        unsigned int ip_rst_npu_tbu6_n         :  1;
        unsigned int ip_rst_npu_tbu5_n         :  1;
        unsigned int ip_rst_npu_tbu4_n         :  1;
        unsigned int ip_rst_npu_tcu_n          :  1;
        unsigned int ip_rst_npu_vdsp_core_n    :  1;
        unsigned int ip_rst_npu_tbu3_n         :  1;
        unsigned int ip_rst_npu_tbu2_n         :  1;
        unsigned int ip_rst_npu_tbu1_n         :  1;
        unsigned int ip_rst_npu_tbu0_n         :  1;
        unsigned int ip_rst_npu_cub_bus_n      :  1;
        unsigned int ip_rst_npu_bell_tcu_n     :  1;
        unsigned int ip_rst_npu_smmu_ctrl_n    :  1;
        unsigned int ip_rst_npu_smmu_cfg_n     :  1;
        unsigned int ip_prst_npu_tpc5_n        :  1;
        unsigned int reserved_1                :  1;
    } reg;
} nc_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_vdsp_pll_logic_n :  1;
        unsigned int ip_rst_core_pll_logic_n :  1;
        unsigned int ip_rst_vdsp_pll_ssmod_n :  1;
        unsigned int ip_rst_core_pll_ssmod_n :  1;
        unsigned int ip_rst_npu_dpm_n        :  1;
        unsigned int ip_rst_npu_dpm_dpp_n    :  1;
        unsigned int ip_prst_npu_wtd1_n      :  1;
        unsigned int ip_rst_npu_wtd1_n       :  1;
        unsigned int ip_prst_npu_wtd0_n      :  1;
        unsigned int ip_rst_npu_wtd0_n       :  1;
        unsigned int ip_prst_npu_timer_n     :  1;
        unsigned int ip_rst_npu_timer1_n     :  1;
        unsigned int ip_rst_npu_timer0_n     :  1;
        unsigned int ip_rst_npu_uart1_n      :  1;
        unsigned int ip_rst_npu_uart0_n      :  1;
        unsigned int ip_rst_npu_procm_n      :  1;
        unsigned int ip_rst_npu_hpm3_n       :  1;
        unsigned int ip_rst_npu_hpm2_n       :  1;
        unsigned int ip_rst_npu_hpm1_n       :  1;
        unsigned int ip_rst_npu_hpm0_n       :  1;
        unsigned int ip_rst_npu_subsys_atb_n :  1;
        unsigned int ip_rst_npu_core_dap_n   :  1;
        unsigned int ip_rst_core_vdcs_n      :  1;
        unsigned int ip_rst_core_vdcs_vd_n   :  1;
        unsigned int ip_rst_core_vdcs_cs_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_n      :  1;
        unsigned int ip_rst_vdsp_vdcs_vd_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_cs_n   :  1;
        unsigned int reserved_0              :  4;
    } reg;
} nc_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_vdsp_pll_logic_n :  1;
        unsigned int ip_rst_core_pll_logic_n :  1;
        unsigned int ip_rst_vdsp_pll_ssmod_n :  1;
        unsigned int ip_rst_core_pll_ssmod_n :  1;
        unsigned int ip_rst_npu_dpm_n        :  1;
        unsigned int ip_rst_npu_dpm_dpp_n    :  1;
        unsigned int ip_prst_npu_wtd1_n      :  1;
        unsigned int ip_rst_npu_wtd1_n       :  1;
        unsigned int ip_prst_npu_wtd0_n      :  1;
        unsigned int ip_rst_npu_wtd0_n       :  1;
        unsigned int ip_prst_npu_timer_n     :  1;
        unsigned int ip_rst_npu_timer1_n     :  1;
        unsigned int ip_rst_npu_timer0_n     :  1;
        unsigned int ip_rst_npu_uart1_n      :  1;
        unsigned int ip_rst_npu_uart0_n      :  1;
        unsigned int ip_rst_npu_procm_n      :  1;
        unsigned int ip_rst_npu_hpm3_n       :  1;
        unsigned int ip_rst_npu_hpm2_n       :  1;
        unsigned int ip_rst_npu_hpm1_n       :  1;
        unsigned int ip_rst_npu_hpm0_n       :  1;
        unsigned int ip_rst_npu_subsys_atb_n :  1;
        unsigned int ip_rst_npu_core_dap_n   :  1;
        unsigned int ip_rst_core_vdcs_n      :  1;
        unsigned int ip_rst_core_vdcs_vd_n   :  1;
        unsigned int ip_rst_core_vdcs_cs_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_n      :  1;
        unsigned int ip_rst_vdsp_vdcs_vd_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_cs_n   :  1;
        unsigned int reserved_0              :  4;
    } reg;
} nc_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_vdsp_pll_logic_n :  1;
        unsigned int ip_rst_core_pll_logic_n :  1;
        unsigned int ip_rst_vdsp_pll_ssmod_n :  1;
        unsigned int ip_rst_core_pll_ssmod_n :  1;
        unsigned int ip_rst_npu_dpm_n        :  1;
        unsigned int ip_rst_npu_dpm_dpp_n    :  1;
        unsigned int ip_prst_npu_wtd1_n      :  1;
        unsigned int ip_rst_npu_wtd1_n       :  1;
        unsigned int ip_prst_npu_wtd0_n      :  1;
        unsigned int ip_rst_npu_wtd0_n       :  1;
        unsigned int ip_prst_npu_timer_n     :  1;
        unsigned int ip_rst_npu_timer1_n     :  1;
        unsigned int ip_rst_npu_timer0_n     :  1;
        unsigned int ip_rst_npu_uart1_n      :  1;
        unsigned int ip_rst_npu_uart0_n      :  1;
        unsigned int ip_rst_npu_procm_n      :  1;
        unsigned int ip_rst_npu_hpm3_n       :  1;
        unsigned int ip_rst_npu_hpm2_n       :  1;
        unsigned int ip_rst_npu_hpm1_n       :  1;
        unsigned int ip_rst_npu_hpm0_n       :  1;
        unsigned int ip_rst_npu_subsys_atb_n :  1;
        unsigned int ip_rst_npu_core_dap_n   :  1;
        unsigned int ip_rst_core_vdcs_n      :  1;
        unsigned int ip_rst_core_vdcs_vd_n   :  1;
        unsigned int ip_rst_core_vdcs_cs_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_n      :  1;
        unsigned int ip_rst_vdsp_vdcs_vd_n   :  1;
        unsigned int ip_rst_vdsp_vdcs_cs_n   :  1;
        unsigned int reserved_0              :  4;
    } reg;
} nc_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_bell_l2b_n  :  1;
        unsigned int ip_rst_bell_l2c_n  :  1;
        unsigned int ip_rst_bell_cmo_n  :  1;
        unsigned int ip_rst_bell_drt_n  :  1;
        unsigned int ip_rst_bell_ctrl_n :  1;
        unsigned int ip_rst_bell_cu3_n  :  1;
        unsigned int ip_rst_bell_cu2_n  :  1;
        unsigned int ip_rst_bell_cu1_n  :  1;
        unsigned int ip_rst_bell_cu0_n  :  1;
        unsigned int ip_rst_bell_n      :  1;
        unsigned int ip_rst_bell_crg_n  :  1;
        unsigned int reserved_0         : 21;
    } reg;
} nc_rst2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_bell_l2b_n  :  1;
        unsigned int ip_rst_bell_l2c_n  :  1;
        unsigned int ip_rst_bell_cmo_n  :  1;
        unsigned int ip_rst_bell_drt_n  :  1;
        unsigned int ip_rst_bell_ctrl_n :  1;
        unsigned int ip_rst_bell_cu3_n  :  1;
        unsigned int ip_rst_bell_cu2_n  :  1;
        unsigned int ip_rst_bell_cu1_n  :  1;
        unsigned int ip_rst_bell_cu0_n  :  1;
        unsigned int ip_rst_bell_n      :  1;
        unsigned int ip_rst_bell_crg_n  :  1;
        unsigned int reserved_0         : 21;
    } reg;
} nc_rst2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_bell_l2b_n  :  1;
        unsigned int ip_rst_bell_l2c_n  :  1;
        unsigned int ip_rst_bell_cmo_n  :  1;
        unsigned int ip_rst_bell_drt_n  :  1;
        unsigned int ip_rst_bell_ctrl_n :  1;
        unsigned int ip_rst_bell_cu3_n  :  1;
        unsigned int ip_rst_bell_cu2_n  :  1;
        unsigned int ip_rst_bell_cu1_n  :  1;
        unsigned int ip_rst_bell_cu0_n  :  1;
        unsigned int ip_rst_bell_n      :  1;
        unsigned int ip_rst_bell_crg_n  :  1;
        unsigned int reserved_0         : 21;
    } reg;
} nc_rst2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_npu_mcu_systick_n :  1;
        unsigned int ip_rst_npu_mcu_dbg_n     :  1;
        unsigned int ip_rst_npu_mcu_iwic_n    :  1;
        unsigned int ip_rst_npu_mcu_core_n    :  1;
        unsigned int ip_rst_npu_mcu_por_n     :  1;
        unsigned int reserved_0               : 27;
    } reg;
} nc_rst3_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_npu_mcu_systick_n :  1;
        unsigned int ip_rst_npu_mcu_dbg_n     :  1;
        unsigned int ip_rst_npu_mcu_iwic_n    :  1;
        unsigned int ip_rst_npu_mcu_core_n    :  1;
        unsigned int ip_rst_npu_mcu_por_n     :  1;
        unsigned int reserved_0               : 27;
    } reg;
} nc_rst3_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_npu_mcu_systick_n :  1;
        unsigned int ip_rst_npu_mcu_dbg_n     :  1;
        unsigned int ip_rst_npu_mcu_iwic_n    :  1;
        unsigned int ip_rst_npu_mcu_core_n    :  1;
        unsigned int ip_rst_npu_mcu_por_n     :  1;
        unsigned int reserved_0               : 27;
    } reg;
} nc_rst3_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_cub_bus   :  6;
        unsigned int sc_gt_clk_npu_cub_bus :  1;
        unsigned int div_clk_sys2bell_cu   :  6;
        unsigned int sc_gt_clk_sys2bell_cu :  1;
        unsigned int reserved_0            :  2;
        unsigned int _bm_                  : 16;
    } reg;
} nc_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_sys2bell_ctrl   :  6;
        unsigned int sc_gt_clk_sys2bell_ctrl :  1;
        unsigned int div_clk_npu_vdsp_core   :  6;
        unsigned int sc_gt_clk_npu_vdsp_core :  1;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} nc_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_sys2mcu_func   :  6;
        unsigned int sc_gt_clk_sys2mcu_func :  1;
        unsigned int reserved_0             :  9;
        unsigned int _bm_                   : 16;
    } reg;
} nc_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_mcu_systick             :  6;
        unsigned int sc_gt_clk_npu_mcu_systick_sys       :  1;
        unsigned int div_clk_npu_mcu_systick_lppll       :  6;
        unsigned int sc_gt_clk_npu_mcu_systick_lppll_div :  1;
        unsigned int reserved_0                          :  2;
        unsigned int _bm_                                : 16;
    } reg;
} nc_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_subsys_cfg :  6;
        unsigned int reserved_0             :  1;
        unsigned int div_clk_npu_noc_data   :  6;
        unsigned int sc_gt_clk_npu_noc_data :  1;
        unsigned int reserved_1             :  2;
        unsigned int _bm_                   : 16;
    } reg;
} nc_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_hpm   :  6;
        unsigned int sc_gt_clk_npu_hpm :  1;
        unsigned int div_clk_npu_dpm   :  6;
        unsigned int sc_gt_clk_npu_dpm :  1;
        unsigned int reserved_0        :  2;
        unsigned int _bm_              : 16;
    } reg;
} nc_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_timer0_lppll   :  6;
        unsigned int sc_gt_clk_npu_timer0_lppll :  1;
        unsigned int div_clk_npu_timer0_sys     :  6;
        unsigned int sc_gt_clk_npu_timer0_sys   :  1;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} nc_clkdiv6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_core_vdcs_test   :  6;
        unsigned int sc_gt_clk_npu_core_vdcs_test :  1;
        unsigned int div_clk_npu_vdsp_vdcs_test   :  6;
        unsigned int sc_gt_clk_npu_vdsp_vdcs_test :  1;
        unsigned int reserved_0                   :  2;
        unsigned int _bm_                         : 16;
    } reg;
} nc_clkdiv7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_core_pll_test   :  6;
        unsigned int sc_gt_clk_npu_core_pll_test :  1;
        unsigned int div_clk_npu_vdsp_pll_test   :  6;
        unsigned int sc_gt_clk_npu_vdsp_pll_test :  1;
        unsigned int reserved_0                  :  2;
        unsigned int _bm_                        : 16;
    } reg;
} nc_clkdiv8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_sys2bell_cu     :  2;
        unsigned int sel_clk_npu_vdsp_core   :  2;
        unsigned int reserved_0              :  1;
        unsigned int sel_clk_sys2mcu_func    :  2;
        unsigned int sel_clk_npu_noc_data    :  2;
        unsigned int sel_clk_npu_timer0_post :  1;
        unsigned int sel_clk_npu_timer1_post :  1;
        unsigned int sel_npu_pll_test        :  2;
        unsigned int sel_clk_npu_timer0_pre  :  1;
        unsigned int sel_clk_npu_timer1_pre  :  1;
        unsigned int sel_clk_npu_uart        :  1;
        unsigned int _bm_                    : 16;
    } reg;
} nc_clksel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_sys2mcu_systick :  1;
        unsigned int reserved_0              : 15;
        unsigned int _bm_                    : 16;
    } reg;
} nc_clksel1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_npu_noc_data_sw  :  3;
        unsigned int sw_ack_clk_sys2mcu_func_sw  :  3;
        unsigned int sw_ack_clk_npu_vdsp_core_sw :  3;
        unsigned int sw_ack_clk_sys2bell_cu_sw   :  3;
        unsigned int reserved_0                  : 20;
    } reg;
} nc_clkst6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                             :  2;
        unsigned int div_done_clk_npu_hpm                   :  1;
        unsigned int div_done_clk_npu_dpm                   :  1;
        unsigned int div_done_clk_npu_subsys_cfg            :  1;
        unsigned int div_done_clk_npu_noc_data              :  1;
        unsigned int reserved_1                             :  1;
        unsigned int div_done_clk_sys2mcu_func              :  1;
        unsigned int div_done_clk_npu_vdsp_core             :  1;
        unsigned int div_done_clk_sys2bell_ctrl             :  1;
        unsigned int div_done_clk_npu_cub_bus               :  1;
        unsigned int div_done_clk_sys2bell_cu               :  1;
        unsigned int div_done_clk_npu_mcu_systick_sys_div   :  1;
        unsigned int div_done_clk_npu_mcu_systick_lppll_div :  1;
        unsigned int div_done_clk_npu_timer1_lppll_div      :  1;
        unsigned int div_done_clk_npu_timer1_sys_div        :  1;
        unsigned int div_done_clk_npu_timer0_sys_div        :  1;
        unsigned int div_done_clk_npu_timer0_lppll_div      :  1;
        unsigned int div_done_clk_npu_uart_lppll_div        :  1;
        unsigned int reserved_2                             : 13;
    } reg;
} nc_clkst7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_core      :  1;
        unsigned int pll_lock_timeout_core    :  9;
        unsigned int pll_retry_times_cfg_core :  3;
        unsigned int pll_fsm_en_core          :  1;
        unsigned int pll_cfg_rsv0_core        : 18;
    } reg;
} nc_pll_vote_cfg_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_core    :  1;
        unsigned int pll_press_test_times_core : 24;
        unsigned int pll_cfg_rsv1_core         :  7;
    } reg;
} nc_pll_press_test_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_err_boot_cnt_core   : 24;
        unsigned int pll_press_test_end_core :  1;
        unsigned int reserved_0              :  7;
    } reg;
} nc_pll_err_boot_cnt_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_core  :  8;
        unsigned int pll_sft_vote_mask_core :  8;
        unsigned int pll_cfg_rsv2_core      : 16;
    } reg;
} nc_pll_vote_mask_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_core :  8;
        unsigned int reserved_0       :  8;
        unsigned int _bm_             : 16;
    } reg;
} nc_pll_vote_en_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_core :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} nc_pll_vote_bypass_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_core :  8;
        unsigned int reserved_0       :  8;
        unsigned int _bm_             : 16;
    } reg;
} nc_pll_vote_gt_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_ssmod_en_core   :  1;
        unsigned int pll_divval_core     :  6;
        unsigned int pll_spread_core     :  5;
        unsigned int pll_downspread_core :  1;
        unsigned int pll_cfg_rsv3_core   : 19;
    } reg;
} nc_pll_ssmod_cfg_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_core        :  1;
        unsigned int pll_bypass_core    :  1;
        unsigned int pll_refdiv_core    :  6;
        unsigned int pll_fbdiv_core     : 12;
        unsigned int pll_postdiv1_core  :  3;
        unsigned int pll_postdiv2_core  :  3;
        unsigned int pll_cfg_valid_core :  1;
        unsigned int pll_gt_core        :  1;
        unsigned int pll_cfg_rsv4_core  :  4;
    } reg;
} nc_pll_ctrl0_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_core     : 24;
        unsigned int pll_dsm_en_core   :  1;
        unsigned int pll_dacen_core    :  1;
        unsigned int pll_cfg_rsv5_core :  6;
    } reg;
} nc_pll_ctrl1_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_core  :  1;
        unsigned int pll_offsetcalcnt_core  :  3;
        unsigned int pll_offsetcalen_core   :  1;
        unsigned int pll_offsetcalin_core   : 12;
        unsigned int pll_offsetcalrstn_core :  1;
        unsigned int pll_offsetfastcal_core :  1;
        unsigned int pll_cfg_rsv6_core      : 13;
    } reg;
} nc_pll_debug_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_core        :  1;
        unsigned int pll_offsetcalout_core    : 12;
        unsigned int pll_offsetcallock_core   :  1;
        unsigned int pll_offsetcalovf_core    :  1;
        unsigned int pll_fsm_cur_state_core   :  4;
        unsigned int pll_retry_times_cnt_core :  3;
        unsigned int st_clk_pll_core          :  1;
        unsigned int reserved_0               :  9;
    } reg;
} nc_pll_debug_state_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_vdsp      :  1;
        unsigned int pll_lock_timeout_vdsp    :  9;
        unsigned int pll_retry_times_cfg_vdsp :  3;
        unsigned int pll_fsm_en_vdsp          :  1;
        unsigned int pll_cfg_rsv0_vdsp        : 18;
    } reg;
} nc_pll_vote_cfg_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_vdsp    :  1;
        unsigned int pll_press_test_times_vdsp : 24;
        unsigned int pll_cfg_rsv1_vdsp         :  7;
    } reg;
} nc_pll_press_test_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_err_boot_cnt_vdsp   : 24;
        unsigned int pll_press_test_end_vdsp :  1;
        unsigned int reserved_0              :  7;
    } reg;
} nc_pll_err_boot_cnt_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_vdsp  :  8;
        unsigned int pll_sft_vote_mask_vdsp :  8;
        unsigned int pll_cfg_rsv2_vdsp      : 16;
    } reg;
} nc_pll_vote_mask_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_vdsp :  8;
        unsigned int reserved_0       :  8;
        unsigned int _bm_             : 16;
    } reg;
} nc_pll_vote_en_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_vdsp :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} nc_pll_vote_bypass_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_vdsp :  8;
        unsigned int reserved_0       :  8;
        unsigned int _bm_             : 16;
    } reg;
} nc_pll_vote_gt_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_ssmod_en_vdsp   :  1;
        unsigned int pll_divval_vdsp     :  6;
        unsigned int pll_spread_vdsp     :  5;
        unsigned int pll_downspread_vdsp :  1;
        unsigned int pll_cfg_rsv3_vdsp   : 19;
    } reg;
} nc_pll_ssmod_cfg_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_vdsp        :  1;
        unsigned int pll_bypass_vdsp    :  1;
        unsigned int pll_refdiv_vdsp    :  6;
        unsigned int pll_fbdiv_vdsp     : 12;
        unsigned int pll_postdiv1_vdsp  :  3;
        unsigned int pll_postdiv2_vdsp  :  3;
        unsigned int pll_cfg_valid_vdsp :  1;
        unsigned int pll_gt_vdsp        :  1;
        unsigned int pll_cfg_rsv4_vdsp  :  4;
    } reg;
} nc_pll_ctrl0_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_vdsp     : 24;
        unsigned int pll_dsm_en_vdsp   :  1;
        unsigned int pll_dacen_vdsp    :  1;
        unsigned int pll_cfg_rsv5_vdsp :  6;
    } reg;
} nc_pll_ctrl1_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_vdsp  :  1;
        unsigned int pll_offsetcalcnt_vdsp  :  3;
        unsigned int pll_offsetcalen_vdsp   :  1;
        unsigned int pll_offsetcalin_vdsp   : 12;
        unsigned int pll_offsetcalrstn_vdsp :  1;
        unsigned int pll_offsetfastcal_vdsp :  1;
        unsigned int pll_cfg_rsv6_vdsp      : 13;
    } reg;
} nc_pll_debug_vdsp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_vdsp        :  1;
        unsigned int pll_offsetcalout_vdsp    : 12;
        unsigned int pll_offsetcallock_vdsp   :  1;
        unsigned int pll_offsetcalovf_vdsp    :  1;
        unsigned int pll_fsm_cur_state_vdsp   :  4;
        unsigned int pll_retry_times_cnt_vdsp :  3;
        unsigned int st_clk_pll_vdsp          :  1;
        unsigned int reserved_0               :  9;
    } reg;
} nc_pll_debug_state_vdsp_t;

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
} nc_hpm0_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm0_dout     : 16;
        unsigned int hpm0_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} nc_hpm0_dout_t;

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
} nc_hpm1_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm1_dout     : 16;
        unsigned int hpm1_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} nc_hpm1_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm2_ro_en      :  1;
        unsigned int hpm2_ro_sel     :  4;
        unsigned int hpm2_ro_clk_div :  3;
        unsigned int hpm2_aging_en   :  1;
        unsigned int reserved_0      :  7;
        unsigned int _bm_            : 16;
    } reg;
} nc_hpm2_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm2_dout     : 16;
        unsigned int hpm2_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} nc_hpm2_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm3_ro_en      :  1;
        unsigned int hpm3_ro_sel     :  4;
        unsigned int hpm3_ro_clk_div :  3;
        unsigned int hpm3_aging_en   :  1;
        unsigned int reserved_0      :  7;
        unsigned int _bm_            : 16;
    } reg;
} nc_hpm3_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm3_dout     : 16;
        unsigned int hpm3_data_vld :  1;
        unsigned int reserved_0    : 15;
    } reg;
} nc_hpm3_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_drop_exit_hold       : 10;
        unsigned int core_vdcs_core_vdcs_bps        :  1;
        unsigned int core_vdcs_lock_bps             :  1;
        unsigned int core_vdcs_gt_clk_core_vdcs_bps :  1;
        unsigned int core_vdcs_cpu_wfx_bps          :  1;
        unsigned int core_vdcs_l2_idle_bps          :  1;
        unsigned int core_vdcs_dvfs_en_bps          :  1;
        unsigned int core_vdcs_cpu_load_bps         :  1;
        unsigned int core_vdcs_vbat_protect_bps     :  1;
        unsigned int core_vdcs_aftc_dn_bps          :  1;
        unsigned int core_vdcs_aftc_div_bps         :  1;
        unsigned int core_vdcs_aftc_dn_sel_bps      :  1;
        unsigned int core_vdcs_pcd_dn_bps           :  1;
        unsigned int core_vdcs_ocot_dn_bps          :  1;
        unsigned int core_vdcs_freq_dn_rsv0_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv1_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv2_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv3_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv4_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv5_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv6_bps     :  1;
        unsigned int core_vdcs_freq_dn_rsv7_bps     :  1;
        unsigned int core_vdcs_pcd_div_bps          :  1;
    } reg;
} nc_core_vdcs_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_core_vdcs_en_hold       : 10;
        unsigned int core_vdcs_vbat_ecall_div_ratio    :  6;
        unsigned int core_vdcs_wfx_core_num            :  2;
        unsigned int core_vdcs_ocot_div_bps            :  1;
        unsigned int core_vdcs_ecall_freq_dn_bps       :  1;
        unsigned int core_vdcs_ecall_mode_sel          :  1;
        unsigned int core_vdcs_smooth_freq_scaling_bps :  1;
        unsigned int core_cpm_en_hold_threshold        : 10;
    } reg;
} nc_core_vdcs_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_cs_filtersel       :  3;
        unsigned int core_vdcs_cs_lockdet_counter :  2;
        unsigned int core_vdcs_cs_icpsel          :  2;
        unsigned int core_vdcs_cs_freqsel         :  3;
        unsigned int core_vdcs_cs_reserved2       :  6;
        unsigned int core_vdcs_lockdet_delay      :  2;
        unsigned int core_vdcs_lockdet_path       :  2;
        unsigned int core_vdcs_cs_biassel         :  3;
        unsigned int core_vdcs_cs_delayline_res   :  4;
        unsigned int core_vdcs_cs_init_sel        :  2;
        unsigned int core_vdcs_cs_enable          :  1;
        unsigned int core_vdcs_cs_clk_gating      :  1;
        unsigned int core_vdcs_reserved2          :  1;
    } reg;
} nc_core_vdcs_ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_reserved3 : 32;
    } reg;
} nc_core_vdcs_ctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_vd_clk_drive_en :  1;
        unsigned int core_vdcs_vd_clk_gating   :  1;
        unsigned int core_cap_sel              :  2;
        unsigned int core_cdl_cap_sel          :  1;
        unsigned int core_cpm_debug_en         :  1;
        unsigned int core_debug_thermo_sel     :  1;
        unsigned int core_reserved4            :  9;
        unsigned int core_cs_clk_en_time       : 16;
    } reg;
} nc_core_vdcs_ctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_div2_state_time : 12;
        unsigned int core_vdcs_divn_state_time : 12;
        unsigned int core_cpm_en_hold_bps      :  1;
        unsigned int core_reserved5            :  7;
    } reg;
} nc_core_vdcs_ctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_core_vdcs_threshold :  5;
        unsigned int core_vdcs_freq_dn_sel         :  1;
        unsigned int core_vdcs_vd_div_en           :  1;
        unsigned int core_vdcs_code_pg             :  2;
        unsigned int core_vdcs_code_rst            :  2;
        unsigned int core_vdcs_freq_dn_soft        :  1;
        unsigned int core_vdcs_freq_div_soft       :  1;
        unsigned int core_vdcs_reserved6           :  3;
        unsigned int _bm_                          : 16;
    } reg;
} nc_core_vdcs_ctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_stretch_active_en  :  1;
        unsigned int core_vdcs_stretch_passive_en :  1;
        unsigned int core_vdcs_dvfs_freq_dn_en    :  1;
        unsigned int core_vdcs_core_vdcs_code_cdl :  6;
        unsigned int core_vdcs_core_vdcs_code_fdl :  3;
        unsigned int core_vdcs_core_vdcs_path_sel :  2;
        unsigned int core_vd_cap_sel              :  2;
        unsigned int _bm_                         : 16;
    } reg;
} nc_core_vdcs_ctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_vd_out             :  6;
        unsigned int core_vdcs_clock_stretch_flag :  2;
        unsigned int core_vdcs_drop_detect        :  1;
        unsigned int core_vdcs_core_vdcs_lock     :  1;
        unsigned int core_vdcs_core_vdcs_over     :  1;
        unsigned int core_vdcs_core_vdcs_under    :  1;
        unsigned int core_vdcs_st_clk_vdcs        :  1;
        unsigned int core_vdcs_wfx_state          :  4;
        unsigned int core_vdcs_l2_idle_state      :  1;
        unsigned int core_vdcs_dvfs_en_state      :  1;
        unsigned int core_vdcs_cpu_load_state     :  1;
        unsigned int core_vdcs_core_idle_state    :  1;
        unsigned int core_vdcs_vbat_protect_state :  1;
        unsigned int core_vdcs_aftc_en_state      :  3;
        unsigned int core_vdcs_pcd_en_state       :  2;
        unsigned int core_vdcs_ocot_en_state      :  1;
        unsigned int core_vdcs_reserved_state0    :  4;
    } reg;
} nc_core_vdcs_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_vdcs_cpmout_thermo : 32;
    } reg;
} nc_core_vdcs_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_drop_exit_hold       : 10;
        unsigned int vdsp_vdcs_vdsp_vdcs_bps        :  1;
        unsigned int vdsp_vdcs_lock_bps             :  1;
        unsigned int vdsp_vdcs_gt_clk_vdsp_vdcs_bps :  1;
        unsigned int vdsp_vdcs_cpu_wfx_bps          :  1;
        unsigned int vdsp_vdcs_l2_idle_bps          :  1;
        unsigned int vdsp_vdcs_dvfs_en_bps          :  1;
        unsigned int vdsp_vdcs_cpu_load_bps         :  1;
        unsigned int vdsp_vdcs_vbat_protect_bps     :  1;
        unsigned int vdsp_vdcs_aftc_dn_bps          :  1;
        unsigned int vdsp_vdcs_aftc_div_bps         :  1;
        unsigned int vdsp_vdcs_aftc_dn_sel_bps      :  1;
        unsigned int vdsp_vdcs_pcd_dn_bps           :  1;
        unsigned int vdsp_vdcs_ocot_dn_bps          :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv0_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv1_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv2_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv3_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv4_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv5_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv6_bps     :  1;
        unsigned int vdsp_vdcs_freq_dn_rsv7_bps     :  1;
        unsigned int vdsp_vdcs_pcd_div_bps          :  1;
    } reg;
} nc_vdsp_vdcs_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_vdsp_vdcs_en_hold       : 10;
        unsigned int vdsp_vdcs_vbat_ecall_div_ratio    :  6;
        unsigned int vdsp_vdcs_wfx_core_num            :  2;
        unsigned int vdsp_vdcs_ocot_div_bps            :  1;
        unsigned int vdsp_vdcs_ecall_freq_dn_bps       :  1;
        unsigned int vdsp_vdcs_ecall_mode_sel          :  1;
        unsigned int vdsp_vdcs_smooth_freq_scaling_bps :  1;
        unsigned int vdsp_cpm_en_hold_threshold        : 10;
    } reg;
} nc_vdsp_vdcs_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_cs_filtersel       :  3;
        unsigned int vdsp_vdcs_cs_lockdet_counter :  2;
        unsigned int vdsp_vdcs_cs_icpsel          :  2;
        unsigned int vdsp_vdcs_cs_freqsel         :  3;
        unsigned int vdsp_vdcs_cs_reserved2       :  6;
        unsigned int vdsp_vdcs_lockdet_delay      :  2;
        unsigned int vdsp_vdcs_lockdet_path       :  2;
        unsigned int vdsp_vdcs_cs_biassel         :  3;
        unsigned int vdsp_vdcs_cs_delayline_res   :  4;
        unsigned int vdsp_vdcs_cs_init_sel        :  2;
        unsigned int vdsp_vdcs_cs_enable          :  1;
        unsigned int vdsp_vdcs_cs_clk_gating      :  1;
        unsigned int vdsp_vdcs_reserved2          :  1;
    } reg;
} nc_vdsp_vdcs_ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_reserved3 : 32;
    } reg;
} nc_vdsp_vdcs_ctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_vd_clk_drive_en :  1;
        unsigned int vdsp_vdcs_vd_clk_gating   :  1;
        unsigned int vdsp_cap_sel              :  2;
        unsigned int vdsp_cdl_cap_sel          :  1;
        unsigned int vdsp_cpm_debug_en         :  1;
        unsigned int vdsp_debug_thermo_sel     :  1;
        unsigned int vdsp_reserved4            :  9;
        unsigned int vdsp_cs_clk_en_time       : 16;
    } reg;
} nc_vdsp_vdcs_ctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_div2_state_time : 12;
        unsigned int vdsp_vdcs_divn_state_time : 12;
        unsigned int vdsp_cpm_en_hold_bps      :  1;
        unsigned int vdsp_reserved5            :  7;
    } reg;
} nc_vdsp_vdcs_ctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_vdsp_vdcs_threshold :  5;
        unsigned int vdsp_vdcs_freq_dn_sel         :  1;
        unsigned int vdsp_vdcs_vd_div_en           :  1;
        unsigned int vdsp_vdcs_code_pg             :  2;
        unsigned int vdsp_vdcs_code_rst            :  2;
        unsigned int vdsp_vdcs_freq_dn_soft        :  1;
        unsigned int vdsp_vdcs_freq_div_soft       :  1;
        unsigned int vdsp_vdcs_reserved6           :  3;
        unsigned int _bm_                          : 16;
    } reg;
} nc_vdsp_vdcs_ctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_stretch_active_en  :  1;
        unsigned int vdsp_vdcs_stretch_passive_en :  1;
        unsigned int vdsp_vdcs_dvfs_freq_dn_en    :  1;
        unsigned int vdsp_vdcs_vdsp_vdcs_code_cdl :  6;
        unsigned int vdsp_vdcs_vdsp_vdcs_code_fdl :  3;
        unsigned int vdsp_vdcs_vdsp_vdcs_path_sel :  2;
        unsigned int vdsp_vd_cap_sel              :  2;
        unsigned int _bm_                         : 16;
    } reg;
} nc_vdsp_vdcs_ctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_vd_out             :  6;
        unsigned int vdsp_vdcs_clock_stretch_flag :  2;
        unsigned int vdsp_vdcs_drop_detect        :  1;
        unsigned int vdsp_vdcs_vdsp_vdcs_lock     :  1;
        unsigned int vdsp_vdcs_vdsp_vdcs_over     :  1;
        unsigned int vdsp_vdcs_vdsp_vdcs_under    :  1;
        unsigned int vdsp_vdcs_st_clk_vdcs        :  1;
        unsigned int vdsp_vdcs_wfx_state          :  4;
        unsigned int vdsp_vdcs_l2_idle_state      :  1;
        unsigned int vdsp_vdcs_dvfs_en_state      :  1;
        unsigned int vdsp_vdcs_cpu_load_state     :  1;
        unsigned int vdsp_vdcs_core_idle_state    :  1;
        unsigned int vdsp_vdcs_vbat_protect_state :  1;
        unsigned int vdsp_vdcs_aftc_en_state      :  3;
        unsigned int vdsp_vdcs_pcd_en_state       :  2;
        unsigned int vdsp_vdcs_ocot_en_state      :  1;
        unsigned int vdsp_vdcs_reserved_state0    :  4;
    } reg;
} nc_vdsp_vdcs_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_cpmout_thermo : 32;
    } reg;
} nc_vdsp_vdcs_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_dvfs_freq_sw :  1;
        unsigned int core_vdcs_dvfs_freq_sw :  1;
        unsigned int reserved_0             : 14;
        unsigned int _bm_                   : 16;
    } reg;
} nc_vdcs_dvfs_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_vdcs_dvfs_freq_sw_ack :  2;
        unsigned int core_vdcs_dvfs_freq_sw_ack :  2;
        unsigned int reserved_0                 : 28;
    } reg;
} nc_vdcs_dvfs_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_vdsp_dbg_bypass    :  1;
        unsigned int clkrst_flag_uart1_bypass       :  1;
        unsigned int clkrst_flag_uart0_bypass       :  1;
        unsigned int clkrst_flag_s_ipcm_bypass      :  1;
        unsigned int clkrst_flag_ns_ipcm1_bypass    :  1;
        unsigned int clkrst_flag_ns_ipcm0_bypass    :  1;
        unsigned int clkrst_flag_timer_bypass       :  1;
        unsigned int clkrst_flag_wtd1_bypass        :  1;
        unsigned int clkrst_flag_wtd0_bypass        :  1;
        unsigned int clkrst_flag_misc_bypass        :  1;
        unsigned int clkrst_flag_dpm_bypass         :  1;
        unsigned int clkrst_flag_tpc4_bypass        :  1;
        unsigned int clkrst_flag_tpc3_bypass        :  1;
        unsigned int clkrst_flag_tpc2_bypass        :  1;
        unsigned int clkrst_flag_tpc1_bypass        :  1;
        unsigned int clkrst_flag_tpc0_bypass        :  1;
        unsigned int clkrst_flag_debug_misc_bypass  :  1;
        unsigned int clkrst_flag_cub_bus_bypass     :  1;
        unsigned int clkrst_flag_dmmu_bypass        :  1;
        unsigned int clkrst_flag_stg7_bypass        :  1;
        unsigned int clkrst_flag_npu_smmu_bypass    :  1;
        unsigned int clkrst_flag_ub_paxc_bypass     :  1;
        unsigned int clkrst_flag_stg4_bypass        :  1;
        unsigned int clkrst_flag_stg3_bypass        :  1;
        unsigned int clkrst_flag_stg2_bypass        :  1;
        unsigned int clkrst_flag_stg1_bypass        :  1;
        unsigned int clkrst_flag_stg0_bypass        :  1;
        unsigned int clkrst_flag_tcu_bypass         :  1;
        unsigned int clkrst_flag_sys_ctrl_ns_bypass :  1;
        unsigned int clkrst_flag_sys_ctrl_s_bypass  :  1;
        unsigned int clkrst_flag_sbi_bypass         :  1;
        unsigned int reserved_0                     :  1;
    } reg;
} nc_clkrst_flag_bypass0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_bell_part0_l2b_bypass :  1;
        unsigned int clkrst_flag_bell_part0_l2c_bypass :  1;
        unsigned int clkrst_flag_bell_part0_drt_bypass :  1;
        unsigned int clkrst_flag_bell_cu3_bypass       :  1;
        unsigned int clkrst_flag_bell_cu2_bypass       :  1;
        unsigned int clkrst_flag_bell_l2b_bypass       :  1;
        unsigned int clkrst_flag_bell_l2c_bypass       :  1;
        unsigned int clkrst_flag_bell_drt_bypass       :  1;
        unsigned int clkrst_flag_bell_ctrl_bypass      :  1;
        unsigned int clkrst_flag_bell_cu1_bypass       :  1;
        unsigned int clkrst_flag_bell_cu0_bypass       :  1;
        unsigned int clkrst_flag_npu_mcu_dbg_bypass    :  1;
        unsigned int clkrst_flag_npu_mcu_cfg_bypass    :  1;
        unsigned int clkrst_flag_sid_ssid_bypass       :  1;
        unsigned int clkrst_flag_tpc5_bell_tcu_bypass  :  1;
        unsigned int clkrst_flag_ste_vdsp_idma_bypass  :  1;
        unsigned int clkrst_flag_ste_cub_m3_bypass     :  1;
        unsigned int clkrst_flag_ste_cub_m2_bypass     :  1;
        unsigned int clkrst_flag_ste_cub_m1_bypass     :  1;
        unsigned int clkrst_flag_ste_cub_m0_bypass     :  1;
        unsigned int clkrst_flag_npu_sys_aacfg_bypass  :  1;
        unsigned int clkrst_flag_npu_smmu_ctrl_bypass  :  1;
        unsigned int clkrst_flag_npu_bell_smmu_bypass  :  1;
        unsigned int reserved_0                        :  9;
    } reg;
} nc_clkrst_flag_bypass1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_port_no_pending_trans_noc_data_bypass : 29;
        unsigned int reserved_0                                    :  3;
    } reg;
} nc_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_cfg_noc_port_no_pending_trans_noc_data_bypass :  9;
        unsigned int idle_flag_perfstat_npu_chn_61_noc_data_bypass     :  1;
        unsigned int idle_flag_perfstat_npu_chn_60_noc_data_bypass     :  1;
        unsigned int idle_flag_perfstat_npu_chn_59_noc_data_bypass     :  1;
        unsigned int idle_flag_perfstat_npu_chn_58_noc_data_bypass     :  1;
        unsigned int idle_flag_perfstat_npu_chn_57_noc_data_bypass     :  1;
        unsigned int idle_flag_vdsp_noc_data_bypass                    :  1;
        unsigned int idle_flag_tpc_cp_noc_data_bypass                  :  1;
        unsigned int idle_flag_tpc_tcu_noc_data_bypass                 :  1;
        unsigned int idle_flag_tpc_mcu_noc_data_bypass                 :  1;
        unsigned int idle_flag_tpc_vdsp_idma_noc_data_bypass           :  1;
        unsigned int idle_flag_tpc_vdsp_id_noc_data_bypass             :  1;
        unsigned int reserved_0                                        : 12;
    } reg;
} nc_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_cp_noc_data_bypass        :  1;
        unsigned int idle_flag_mcu_noc_data_bypass       :  1;
        unsigned int idle_flag_sbi_sync_noc_data_bypass  :  1;
        unsigned int idle_flag_smmu_tbu7_noc_data_bypass :  1;
        unsigned int idle_flag_smmu_tbu6_noc_data_bypass :  1;
        unsigned int idle_flag_smmu_tbu5_noc_data_bypass :  1;
        unsigned int idle_flag_smmu_tbu4_noc_data_bypass :  1;
        unsigned int idle_flag_ste4_noc_data_bypass      :  1;
        unsigned int idle_flag_smmu_tcu_noc_data_bypass  :  1;
        unsigned int paxc_npu_no_pending_noc_data_bypass :  1;
        unsigned int reserved_0                          : 22;
    } reg;
} nc_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_noc_data     : 10;
        unsigned int debounce_out_npu_noc_data    : 10;
        unsigned int debounce_bypass_npu_noc_data :  1;
        unsigned int div_auto_clk_npu_noc_data    :  6;
        unsigned int reserved_0                   :  4;
        unsigned int autofs_en_npu_noc_data       :  1;
    } reg;
} nc_autofsctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_port_no_pending_trans_sys_cfg_bypass : 29;
        unsigned int reserved_0                                   :  3;
    } reg;
} nc_autofsctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_cfg_noc_port_no_pending_trans_sys_cfg_bypass :  9;
        unsigned int idle_flag_l2c_sys_cfg_bypass                     :  1;
        unsigned int idle_flag_cu_sys_cfg_bypass                      :  1;
        unsigned int idle_flag_gd_sys_cfg_bypass                      :  1;
        unsigned int idle_flag_cmo_sys_cfg_bypass                     :  1;
        unsigned int reserved_0                                       :  1;
        unsigned int idle_flag_mcu_core_sys_cfg_bypass                :  1;
        unsigned int idle_flag_vdsp_sys_cfg_bypass                    :  1;
        unsigned int reserved_1                                       : 16;
    } reg;
} nc_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_sys_cfg     : 10;
        unsigned int debounce_out_npu_sys_cfg    : 10;
        unsigned int debounce_bypass_npu_sys_cfg :  1;
        unsigned int div_auto_clk_npu_sys_cfg    :  6;
        unsigned int reserved_0                  :  4;
        unsigned int autofs_en_npu_sys_cfg       :  1;
    } reg;
} nc_autofsctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_vdsp_core_bypass :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} nc_autofsctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_vdsp_core     : 10;
        unsigned int debounce_out_npu_vdsp_core    : 10;
        unsigned int debounce_bypass_npu_vdsp_core :  1;
        unsigned int div_auto_clk_npu_vdsp_core    :  6;
        unsigned int reserved_0                    :  4;
        unsigned int autofs_en_npu_vdsp_core       :  1;
    } reg;
} nc_autofsctrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_mcu_core_bypass :  1;
        unsigned int reserved_0                : 31;
    } reg;
} nc_autofsctrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_mcu_core     : 10;
        unsigned int debounce_out_npu_mcu_core    : 10;
        unsigned int debounce_bypass_npu_mcu_core :  1;
        unsigned int div_auto_clk_npu_mcu_core    :  6;
        unsigned int reserved_0                   :  4;
        unsigned int autofs_en_npu_mcu_core       :  1;
    } reg;
} nc_autofsctrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_core_cfg_cu_core_bypass :  1;
        unsigned int idle_flag_sbi_sync_cu_core_bypass :  1;
        unsigned int idle_flag_bell_cub_cu_core_bypass :  1;
        unsigned int idle_flag_l2b_cu_core_bypass      :  1;
        unsigned int idle_flag_l2c_cu_core_bypass      :  1;
        unsigned int idle_flag_gd_cu_core_bypass       :  1;
        unsigned int idle_flag_cp_cu_core_bypass       :  1;
        unsigned int idle_flag_cmo_cu_core_bypass      :  1;
        unsigned int idle_flag_cu_core_bypass          :  1;
        unsigned int bell_misc_idle_cu_core_bypass     :  1;
        unsigned int reserved_0                        : 22;
    } reg;
} nc_autofsctrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_cu_core     : 10;
        unsigned int debounce_out_npu_cu_core    : 10;
        unsigned int debounce_bypass_npu_cu_core :  1;
        unsigned int div_auto_clk_npu_cu_core    :  6;
        unsigned int reserved_0                  :  4;
        unsigned int autofs_en_npu_cu_core       :  1;
    } reg;
} nc_autofsctrl12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_port_no_pending_trans_cub_data_bypass : 29;
        unsigned int reserved_0                                    :  3;
    } reg;
} nc_autofsctrl13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_aa_cup_cub_data_bypass              :  1;
        unsigned int idle_flag_smmu_tbu3_cub_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu2_cub_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu1_cub_data_bypass           :  1;
        unsigned int idle_flag_smmu_tbu0_cub_data_bypass           :  1;
        unsigned int reserved_0                                    :  1;
        unsigned int idle_flag_ste3_cub_data_bypass                :  1;
        unsigned int idle_flag_ste2_cub_data_bypass                :  1;
        unsigned int idle_flag_ste1_cub_data_bypass                :  1;
        unsigned int idle_flag_ste0_cub_data_bypass                :  1;
        unsigned int reserved_1                                    :  1;
        unsigned int idle_flag_perfstat_npu_chn_69_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_68_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_67_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_66_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_65_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_64_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_63_cub_data_bypass :  1;
        unsigned int idle_flag_perfstat_npu_chn_62_cub_data_bypass :  1;
        unsigned int reserved_2                                    :  1;
        unsigned int idle_flag_bell_cub_cub_data_bypass            :  1;
        unsigned int idle_flag_l2b_cub_data_bypass                 :  1;
        unsigned int idle_flag_l2c_cub_data_bypass                 :  1;
        unsigned int idle_flag_gd_cub_data_bypass                  :  1;
        unsigned int idle_flag_cp_cub_data_bypass                  :  1;
        unsigned int idle_flag_cmo_cub_data_bypass                 :  1;
        unsigned int idle_flag_cu_cub_data_bypass                  :  1;
        unsigned int reserved_3                                    :  5;
    } reg;
} nc_autofsctrl14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_npu_cub_data     : 10;
        unsigned int debounce_out_npu_cub_data    : 10;
        unsigned int debounce_bypass_npu_cub_data :  1;
        unsigned int div_auto_clk_npu_cub_data    :  6;
        unsigned int reserved_0                   :  4;
        unsigned int autofs_en_npu_cub_data       :  1;
    } reg;
} nc_autofsctrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_cu_core_idle_state        :  1;
        unsigned int npu_mcu_core_idle_state       :  1;
        unsigned int npu_vdsp_core_idle_state      :  1;
        unsigned int npu_noc_data_idle_state       :  1;
        unsigned int npu_cub_data_idle_state       :  1;
        unsigned int idle_flag_bell_cub            :  1;
        unsigned int idle_flag_l2b                 :  1;
        unsigned int idle_flag_l2c                 :  1;
        unsigned int idle_flag_cu                  :  1;
        unsigned int idle_flag_gd                  :  1;
        unsigned int idle_flag_cmo                 :  1;
        unsigned int idle_flag_cp                  :  1;
        unsigned int idle_flag_ste4                :  1;
        unsigned int idle_flag_mcu                 :  1;
        unsigned int idle_flag_sbi_sync            :  1;
        unsigned int idle_flag_smmu_tbu7           :  1;
        unsigned int idle_flag_smmu_tbu6           :  1;
        unsigned int idle_flag_smmu_tbu5           :  1;
        unsigned int idle_flag_smmu_tbu4           :  1;
        unsigned int idle_flag_smmu_tcu            :  1;
        unsigned int idle_flag_tpc_cp              :  1;
        unsigned int idle_flag_tpc_tcu             :  1;
        unsigned int idle_flag_tpc_mcu             :  1;
        unsigned int idle_flag_tpc_vdsp_idma       :  1;
        unsigned int idle_flag_tpc_vdsp_id         :  1;
        unsigned int idle_flag_perfstat_npu_chn_61 :  1;
        unsigned int idle_flag_perfstat_npu_chn_60 :  1;
        unsigned int idle_flag_perfstat_npu_chn_59 :  1;
        unsigned int idle_flag_perfstat_npu_chn_58 :  1;
        unsigned int idle_flag_perfstat_npu_chn_57 :  1;
        unsigned int idle_flag_vdsp                :  1;
        unsigned int paxc_npu_no_pending           :  1;
    } reg;
} nc_autofsctrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_cfg_noc_port_no_pending_trans :  9;
        unsigned int idle_flag_aa_cup                  :  1;
        unsigned int reserved_0                        :  4;
        unsigned int idle_flag_ste3                    :  1;
        unsigned int idle_flag_ste2                    :  1;
        unsigned int idle_flag_ste1                    :  1;
        unsigned int idle_flag_ste0                    :  1;
        unsigned int idle_flag_npu_cub                 :  1;
        unsigned int idle_flag_perfstat_npu_chn_69     :  1;
        unsigned int idle_flag_perfstat_npu_chn_68     :  1;
        unsigned int idle_flag_perfstat_npu_chn_67     :  1;
        unsigned int idle_flag_perfstat_npu_chn_66     :  1;
        unsigned int idle_flag_perfstat_npu_chn_65     :  1;
        unsigned int idle_flag_perfstat_npu_chn_64     :  1;
        unsigned int idle_flag_perfstat_npu_chn_63     :  1;
        unsigned int idle_flag_perfstat_npu_chn_62     :  1;
        unsigned int idle_flag_bell_all_idle           :  1;
        unsigned int idle_flag_tpc_bell_tcu            :  1;
        unsigned int idle_flag_perfstat_bell_tcu       :  1;
        unsigned int reserved_1                        :  2;
    } reg;
} nc_idle_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_port_no_pending_trans : 29;
        unsigned int reserved_0                    :  3;
    } reg;
} nc_idle_state2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_noc_data : 16;
        unsigned int _bm_                       : 16;
    } reg;
} nc_autofs_bypass0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_sys_cfg : 16;
        unsigned int _bm_                      : 16;
    } reg;
} nc_autofs_bypass1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_vdsp_core : 16;
        unsigned int _bm_                        : 16;
    } reg;
} nc_autofs_bypass2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_mcu_core : 16;
        unsigned int _bm_                       : 16;
    } reg;
} nc_autofs_bypass3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_cu_core : 16;
        unsigned int _bm_                      : 16;
    } reg;
} nc_autofs_bypass4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_npu_cub_data : 16;
        unsigned int _bm_                       : 16;
    } reg;
} nc_autofs_bypass5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_npu_timer1_lppll   :  6;
        unsigned int sc_gt_clk_npu_timer1_lppll :  1;
        unsigned int div_clk_npu_timer1_sys     :  6;
        unsigned int sc_gt_clk_npu_timer1_sys   :  1;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} nc_clkdiv9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_uart_lppll           :  6;
        unsigned int sc_gt_clk_npu_uart_lppll_div :  1;
        unsigned int sc_gt_clk_npu_uart_sys       :  1;
        unsigned int reserved_0                   :  8;
        unsigned int _bm_                         : 16;
    } reg;
} nc_clkdiv10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bell_misc_idle         :  1;
        unsigned int pd_idle_pd_pc_pds      :  1;
        unsigned int srt_idle_rdat          :  1;
        unsigned int srt_idle_crsp          :  1;
        unsigned int srt_idle_wdat          :  1;
        unsigned int srt_idle_req           :  1;
        unsigned int idle_flag_l2b_sub3_osd :  1;
        unsigned int idle_flag_l2b_sub2_osd :  1;
        unsigned int idle_flag_l2c3_osd     :  1;
        unsigned int idle_flag_l2c2_osd     :  1;
        unsigned int idle_flag_l2b_sub1_osd :  1;
        unsigned int idle_flag_l2b_sub0_osd :  1;
        unsigned int idle_flag_l2c1_osd     :  1;
        unsigned int idle_flag_l2c0_osd     :  1;
        unsigned int idle_flag_cu3_mif_ddr  :  1;
        unsigned int idle_flag_cu2_mif_ddr  :  1;
        unsigned int idle_flag_cu1_mif_ddr  :  1;
        unsigned int idle_flag_cu0_mif_ddr  :  1;
        unsigned int bell_cub_bus_idle      :  1;
        unsigned int idle_flag_smmu_tbu3    :  1;
        unsigned int idle_flag_smmu_tbu2    :  1;
        unsigned int idle_flag_smmu_tbu1    :  1;
        unsigned int idle_flag_smmu_tbu0    :  1;
        unsigned int idle_flag_bell_tcu     :  1;
        unsigned int reserved_0             :  8;
    } reg;
} nc_idle_state3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                                  :  1;
        unsigned int pd_idle_pd_pc_pds_data_bypass               :  1;
        unsigned int srt_idle_rdat_data_bypass                   :  1;
        unsigned int srt_idle_crsp_data_bypass                   :  1;
        unsigned int srt_idle_wdat_data_bypass                   :  1;
        unsigned int srt_idle_req_data_bypass                    :  1;
        unsigned int idle_flag_l2b_sub3_osd_data_bypass          :  1;
        unsigned int idle_flag_l2b_sub2_osd_data_bypass          :  1;
        unsigned int idle_flag_l2c3_osd_data_bypass              :  1;
        unsigned int idle_flag_l2c2_osd_data_bypass              :  1;
        unsigned int idle_flag_l2b_sub1_osd_data_bypass          :  1;
        unsigned int idle_flag_l2b_sub0_osd_data_bypass          :  1;
        unsigned int idle_flag_l2c1_osd_data_bypass              :  1;
        unsigned int idle_flag_l2c0_osd_data_bypass              :  1;
        unsigned int idle_flag_cu3_mif_ddr_data_bypass           :  1;
        unsigned int idle_flag_cu2_mif_ddr_data_bypass           :  1;
        unsigned int idle_flag_cu1_mif_ddr_data_bypass           :  1;
        unsigned int idle_flag_cu0_mif_ddr_data_bypass           :  1;
        unsigned int reserved_1                                  :  1;
        unsigned int idle_flag_smmu_tbu3_noc_data_bypass         :  1;
        unsigned int idle_flag_smmu_tbu2_noc_data_bypass         :  1;
        unsigned int idle_flag_smmu_tbu1_noc_data_bypass         :  1;
        unsigned int idle_flag_smmu_tbu0_noc_data_bypass         :  1;
        unsigned int idle_flag_bell_tcu_data_bypass              :  1;
        unsigned int idle_flag_bell_srt_bypass                   :  1;
        unsigned int idle_flag_bell_drt_bypass                   :  1;
        unsigned int idle_flag_bell_aa_bypass                    :  1;
        unsigned int idle_flag_tpc_bell_tcu_noc_data_bypass      :  1;
        unsigned int idle_flag_perfstat_bell_tcu_noc_data_bypass :  1;
        unsigned int reserved_2                                  :  3;
    } reg;
} nc_autofsctrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_aa_cup_mainbus_bypass              :  1;
        unsigned int pd_idle_pd_pc_pds_mainbus_bypass             :  1;
        unsigned int srt_idle_rdat_mainbus_bypass                 :  1;
        unsigned int srt_idle_crsp_mainbus_bypass                 :  1;
        unsigned int srt_idle_wdat_mainbus_bypass                 :  1;
        unsigned int srt_idle_req_mainbus_bypass                  :  1;
        unsigned int idle_flag_cu3_mif_ddr_mainbus_bypass         :  1;
        unsigned int idle_flag_cu2_mif_ddr_mainbus_bypass         :  1;
        unsigned int idle_flag_cu1_mif_ddr_mainbus_bypass         :  1;
        unsigned int idle_flag_cu0_mif_ddr_mainbus_bypass         :  1;
        unsigned int idle_flag_ste3_cub_mainbus_bypass            :  1;
        unsigned int idle_flag_ste2_cub_mainbus_bypass            :  1;
        unsigned int idle_flag_ste1_cub_mainbus_bypass            :  1;
        unsigned int idle_flag_ste0_cub_mainbus_bypass            :  1;
        unsigned int idle_flag_smmu_tbu3_cub_mainbus_bypass       :  1;
        unsigned int idle_flag_smmu_tbu2_cub_mainbus_bypass       :  1;
        unsigned int idle_flag_smmu_tbu1_cub_mainbus_bypass       :  1;
        unsigned int idle_flag_smmu_tbu0_cub_mainbus_bypass       :  1;
        unsigned int npu_noc_port_no_pending_trans_mainbus_bypass :  4;
        unsigned int paxc_npu_no_pending_mainbus_bypass           :  1;
        unsigned int idle_flag_l2b_sub3_osd_mainbus_bypass        :  1;
        unsigned int idle_flag_l2b_sub2_osd_mainbus_bypass        :  1;
        unsigned int idle_flag_l2c3_osd_mainbus_bypass            :  1;
        unsigned int idle_flag_l2c2_osd_mainbus_bypass            :  1;
        unsigned int idle_flag_l2b_sub1_osd_mainbus_bypass        :  1;
        unsigned int idle_flag_l2b_sub0_osd_mainbus_bypass        :  1;
        unsigned int idle_flag_l2c1_osd_mainbus_bypass            :  1;
        unsigned int idle_flag_l2c0_osd_mainbus_bypass            :  1;
        unsigned int reserved_0                                   :  1;
    } reg;
} nc_autofsctrl18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_crg_version : 32;
    } reg;
} nc_npu_crg_version_t;

#endif
