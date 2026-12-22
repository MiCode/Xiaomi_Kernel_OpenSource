/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_sysctrl_debug
 *
 */

#ifndef __NPU_SYSCTRL_DEBUG_REGIF_H__
#define __NPU_SYSCTRL_DEBUG_REGIF_H__

#define NPU_SYSCTRL_DEBUG_VERSION                                 0x0000
#define NPU_SYSCTRL_DEBUG_BELL_PROCM_STAT                         0x0004
#define NPU_SYSCTRL_DEBUG_BELL_PROCM_STAT_PROCM_DOUT_SHIFT                             0
#define NPU_SYSCTRL_DEBUG_BELL_PROCM_STAT_PROCM_DOUT_MASK                              0x01ffffff
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG                               0x0008
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_BREAKIN_ACK_SHIFT                             0
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_BREAKIN_ACK_MASK                              0x00000001
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_BREAKOUT_SHIFT                                1
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_BREAKOUT_MASK                                 0x00000002
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_OCD_HALT_MODE_SHIFT                           2
#define NPU_SYSCTRL_DEBUG_OCD_DEBUG_VDSP_OCD_HALT_MODE_MASK                            0x00000004
#define NPU_SYSCTRL_DEBUG_SBI_MUX_IDLE                            0x000c
#define NPU_SYSCTRL_DEBUG_SBI_MUX_IDLE_ISP_EMU_IDLE_SHIFT                              0
#define NPU_SYSCTRL_DEBUG_SBI_MUX_IDLE_ISP_EMU_IDLE_MASK                               0x00000001
#define NPU_SYSCTRL_DEBUG_SBI_MUX_IDLE_SBI_SYNC_IDLE_SHIFT                             1
#define NPU_SYSCTRL_DEBUG_SBI_MUX_IDLE_SBI_SYNC_IDLE_MASK                              0x00000002
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE                          0x0010
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_0_SHIFT                    0
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_0_MASK                     0x00000001
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_1_SHIFT                    1
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_1_MASK                     0x00000002
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_2_SHIFT                    2
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_2_MASK                     0x00000004
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_3_SHIFT                    3
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_3_MASK                     0x00000008
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_4_SHIFT                    4
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_4_MASK                     0x00000010
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_5_SHIFT                    5
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_5_MASK                     0x00000020
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_6_SHIFT                    6
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_6_MASK                     0x00000040
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_7_SHIFT                    7
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_7_MASK                     0x00000080
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_8_SHIFT                    8
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_8_MASK                     0x00000100
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_9_SHIFT                    9
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_9_MASK                     0x00000200
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_10_SHIFT                   10
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_10_MASK                    0x00000400
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_11_SHIFT                   11
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_11_MASK                    0x00000800
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_12_SHIFT                   12
#define NPU_SYSCTRL_DEBUG_PERF_STAT_IDLE_IDLE_FLAG_PERFSTAT_12_MASK                    0x00001000
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG                              0x0014
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_WAITE_MODE_SHIFT                             0
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_WAITE_MODE_MASK                              0x00000001
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_FATAL_ERROR_SHIFT                            1
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_FATAL_ERROR_MASK                             0x00000002
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_FAULT_INFO_VALID_SHIFT                       2
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_VDSP_FAULT_INFO_VALID_MASK                        0x00000004
#define NPU_SYSCTRL_DEBUG_VDSP_FAULT_INFO_HIGH32                  0x0018
#define NPU_SYSCTRL_DEBUG_VDSP_FAULT_INFO_LOW32                   0x001c
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU                          0x0020
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU0_SHIFT                     0
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU0_MASK                      0x00000001
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU1_SHIFT                     1
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU1_MASK                      0x00000002
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU2_SHIFT                     2
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU2_MASK                      0x00000004
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU3_SHIFT                     3
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU3_MASK                      0x00000008
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU4_SHIFT                     4
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU4_MASK                      0x00000010
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU5_SHIFT                     5
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU5_MASK                      0x00000020
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU6_SHIFT                     6
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU6_MASK                      0x00000040
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU7_SHIFT                     7
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TBU7_MASK                      0x00000080
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TCU_SHIFT                      8
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_SMMU_TCU_MASK                       0x00000100
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_BELL_SMMU_TCU_SHIFT                 9
#define NPU_SYSCTRL_DEBUG_IDLE_FLAG_SMMU_IDLE_FLAG_BELL_SMMU_TCU_MASK                  0x00000200
#define NPU_SYSCTRL_DEBUG_SPMI_NPU_VDCS                           0x0024
#define NPU_SYSCTRL_DEBUG_SPMI_NPU_VDCS_SPMI_NPU_VDCS_OCOT_FLAG_SHIFT                  0
#define NPU_SYSCTRL_DEBUG_SPMI_NPU_VDCS_SPMI_NPU_VDCS_OCOT_FLAG_MASK                   0x00000001
#define NPU_SYSCTRL_DEBUG_TPC_STATE                               0x0028
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_MCU_SHIFT                            0
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_MCU_MASK                             0x00000001
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_TCU_SHIFT                            1
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_TCU_MASK                             0x00000002
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_VDSP_IDMA_SHIFT                      2
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_VDSP_IDMA_MASK                       0x00000004
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_CP_SHIFT                             3
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_CP_MASK                              0x00000008
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_VDSP_ID_SHIFT                        4
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_VDSP_ID_MASK                         0x00000010
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_BELL_TCU_SHIFT                       5
#define NPU_SYSCTRL_DEBUG_TPC_STATE_TPC_ACLK_IDLE_BELL_TCU_MASK                        0x00000020
#define NPU_SYSCTRL_DEBUG_VDSP_DEBUG_PC                           0x002c
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT                          0x0030
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB3_OSD_BUSY_FLAG_SHIFT                  0
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB3_OSD_BUSY_FLAG_MASK                   0x00000001
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB2_OSD_BUSY_FLAG_SHIFT                  1
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB2_OSD_BUSY_FLAG_MASK                   0x00000002
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C3_OSD_BUSY_SHIFT                           2
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C3_OSD_BUSY_MASK                            0x00000004
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C2_OSD_BUSY_SHIFT                           3
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C2_OSD_BUSY_MASK                            0x00000008
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB1_OSD_BUSY_FLAG_SHIFT                  4
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB1_OSD_BUSY_FLAG_MASK                   0x00000010
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB0_OSD_BUSY_FLAG_SHIFT                  5
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2B_SUB0_OSD_BUSY_FLAG_MASK                   0x00000020
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C1_OSD_BUSY_SHIFT                           6
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C1_OSD_BUSY_MASK                            0x00000040
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C0_OSD_BUSY_SHIFT                           7
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_L2C0_OSD_BUSY_MASK                            0x00000080
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU3_MIF_DDR_BUSY_SHIFT                        8
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU3_MIF_DDR_BUSY_MASK                         0x00000100
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU2_MIF_DDR_BUSY_SHIFT                        9
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU2_MIF_DDR_BUSY_MASK                         0x00000200
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU1_MIF_DDR_BUSY_SHIFT                        10
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU1_MIF_DDR_BUSY_MASK                         0x00000400
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU0_MIF_DDR_BUSY_SHIFT                        11
#define NPU_SYSCTRL_DEBUG_BELL_BUSY_STAT_CU0_MIF_DDR_BUSY_MASK                         0x00000800
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE                           0x0034
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_SHIFT 0
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_MASK  0x00000001
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_SHIFT 1
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_MASK  0x00000002
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_SHIFT 2
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_MASK  0x00000004
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_SHIFT 3
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_MASK  0x00000008
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_RDAT_SHIFT                            4
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_RDAT_MASK                             0x00000010
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_CRSP_SHIFT                            5
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_CRSP_MASK                             0x00000020
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_WDAT_SHIFT                            6
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_WDAT_MASK                             0x00000040
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_REQ_SHIFT                             7
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_SRT_IDLE_REQ_MASK                              0x00000080
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU3_NPUCUB_WRAP_SHIFT       8
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU3_NPUCUB_WRAP_MASK        0x00000100
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU3_NPUCUB_WRAP_SHIFT        9
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU3_NPUCUB_WRAP_MASK         0x00000200
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU2_NPUCUB_WRAP_SHIFT       10
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU2_NPUCUB_WRAP_MASK        0x00000400
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU2_NPUCUB_WRAP_SHIFT        11
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU2_NPUCUB_WRAP_MASK         0x00000800
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU1_NPUCUB_WRAP_SHIFT       12
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU1_NPUCUB_WRAP_MASK        0x00001000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU1_NPUCUB_WRAP_SHIFT        13
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU1_NPUCUB_WRAP_MASK         0x00002000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU0_NPUCUB_WRAP_SHIFT       14
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_TBU0_NPUCUB_WRAP_MASK        0x00004000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU0_NPUCUB_WRAP_SHIFT        15
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_TBU0_NPUCUB_WRAP_MASK         0x00008000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_PAXC_NPUCUB_WRAP_SHIFT       16
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_PAXC_NPUCUB_WRAP_MASK        0x00010000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_PAXC_NPUCUB_WRAP_SHIFT        17
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_PAXC_NPUCUB_WRAP_MASK         0x00020000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_PAXC_NPU_TPAC_PCT_WR_IDLE_SHIFT                18
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_PAXC_NPU_TPAC_PCT_WR_IDLE_MASK                 0x00040000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_PAXC_NPU_TPAC_PCT_RD_IDLE_SHIFT                19
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_PAXC_NPU_TPAC_PCT_RD_IDLE_MASK                 0x00080000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC3_WRAP_SHIFT      20
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC3_WRAP_MASK       0x00100000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC3_WRAP_SHIFT       21
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC3_WRAP_MASK        0x00200000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC2_WRAP_SHIFT      22
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC2_WRAP_MASK       0x00400000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC2_WRAP_SHIFT       23
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC2_WRAP_MASK        0x00800000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC1_WRAP_SHIFT      24
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC1_WRAP_MASK       0x01000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC1_WRAP_SHIFT       25
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC1_WRAP_MASK        0x02000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC0_WRAP_SHIFT      26
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_RCFC0_WRAP_MASK       0x04000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC0_WRAP_SHIFT       27
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_RCFC0_WRAP_MASK        0x08000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_SHIFT 28
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_MASK  0x10000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_SHIFT 29
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_MASK  0x20000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_SHIFT 30
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_MASK  0x40000000
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_SHIFT 31
#define NPU_SYSCTRL_DEBUG_CUB_WRAP_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_MASK  0x80000000
#define NPU_SYSCTRL_DEBUG_CUB_STAT                                0x0038
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PD_PC_PWR_DFX_SHIFT                                 0
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PD_PC_PWR_DFX_MASK                                  0x00000007
#define NPU_SYSCTRL_DEBUG_CUB_STAT_CKG_STATE_PD_PC_PDS_SHIFT                           3
#define NPU_SYSCTRL_DEBUG_CUB_STAT_CKG_STATE_PD_PC_PDS_MASK                            0x00000008
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PD_IDLE_PD_PC_PDS_SHIFT                             4
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PD_IDLE_PD_PC_PDS_MASK                              0x00000010
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_0_SHIFT                          5
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_0_MASK                           0x00000020
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_0_SHIFT                          6
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_0_MASK                           0x00000040
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_1_SHIFT                          7
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_1_MASK                           0x00000080
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_1_SHIFT                          8
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_1_MASK                           0x00000100
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_2_SHIFT                          9
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_2_MASK                           0x00000200
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_2_SHIFT                          10
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_2_MASK                           0x00000400
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_3_SHIFT                          11
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_ACK_3_MASK                           0x00000800
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_3_SHIFT                          12
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_REQ_3_MASK                           0x00001000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_0_SHIFT                          13
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_0_MASK                           0x00002000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_1_SHIFT                          14
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_1_MASK                           0x00004000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_2_SHIFT                          15
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_2_MASK                           0x00008000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_3_SHIFT                          16
#define NPU_SYSCTRL_DEBUG_CUB_STAT_AA_SLV_PWR_MST_STS_3_MASK                           0x00010000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_CUB_PAXC_IDLE_SHIFT                                 17
#define NPU_SYSCTRL_DEBUG_CUB_STAT_CUB_PAXC_IDLE_MASK                                  0x00020000
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PAXC_NO_PENDING_SHIFT                               18
#define NPU_SYSCTRL_DEBUG_CUB_STAT_PAXC_NO_PENDING_MASK                                0x00040000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE                            0x003c
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M3_SHIFT                      0
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M3_MASK                       0x00000001
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M2_SHIFT                      1
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M2_MASK                       0x00000002
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M1_SHIFT                      2
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M1_MASK                       0x00000004
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M0_SHIFT                      3
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP2AXI_M0_MASK                       0x00000008
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_DMMU_SHIFT                       4
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_DMMU_MASK                        0x00000010
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P3_SHIFT                  5
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P3_MASK                   0x00000020
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P2_SHIFT                  6
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P2_MASK                   0x00000040
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P1_SHIFT                  7
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P1_MASK                   0x00000080
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P0_SHIFT                  8
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUP256_BELL_P0_MASK                   0x00000100
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_MCU_SHIFT                        9
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_MCU_MASK                         0x00000200
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_VDSP_IDMA_SHIFT                  10
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_VDSP_IDMA_MASK                   0x00000400
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_VDSP_ID_SHIFT                    11
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_VDSP_ID_MASK                     0x00000800
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_BELL_CP_SHIFT                    12
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_AXI4_BELL_CP_MASK                     0x00001000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_PAXC_AA_SHIFT                         13
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_PAXC_AA_MASK                          0x00002000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S3_SHIFT                          14
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S3_MASK                           0x00004000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S2_SHIFT                          15
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S2_MASK                           0x00008000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S1_SHIFT                          16
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S1_MASK                           0x00010000
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S0_SHIFT                          17
#define NPU_SYSCTRL_DEBUG_RS_CLK_STATE_ST_CLK_RS_CUB_S0_MASK                           0x00020000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_sysctrl_debug_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_dout : 25;
        unsigned int reserved_0 :  7;
    } reg;
} npu_sysctrl_debug_bell_procm_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_breakin_ack   :  1;
        unsigned int vdsp_breakout      :  1;
        unsigned int vdsp_ocd_halt_mode :  1;
        unsigned int reserved_0         : 29;
    } reg;
} npu_sysctrl_debug_ocd_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_emu_idle  :  1;
        unsigned int sbi_sync_idle :  1;
        unsigned int reserved_0    : 30;
    } reg;
} npu_sysctrl_debug_sbi_mux_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_0  :  1;
        unsigned int idle_flag_perfstat_1  :  1;
        unsigned int idle_flag_perfstat_2  :  1;
        unsigned int idle_flag_perfstat_3  :  1;
        unsigned int idle_flag_perfstat_4  :  1;
        unsigned int idle_flag_perfstat_5  :  1;
        unsigned int idle_flag_perfstat_6  :  1;
        unsigned int idle_flag_perfstat_7  :  1;
        unsigned int idle_flag_perfstat_8  :  1;
        unsigned int idle_flag_perfstat_9  :  1;
        unsigned int idle_flag_perfstat_10 :  1;
        unsigned int idle_flag_perfstat_11 :  1;
        unsigned int idle_flag_perfstat_12 :  1;
        unsigned int reserved_0            : 19;
    } reg;
} npu_sysctrl_debug_perf_stat_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_waite_mode       :  1;
        unsigned int vdsp_fatal_error      :  1;
        unsigned int vdsp_fault_info_valid :  1;
        unsigned int reserved_0            : 29;
    } reg;
} npu_sysctrl_debug_vdsp_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_fault_info_32_h : 32;
    } reg;
} npu_sysctrl_debug_vdsp_fault_info_high32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_fault_info_32_l : 32;
    } reg;
} npu_sysctrl_debug_vdsp_fault_info_low32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu0     :  1;
        unsigned int idle_flag_smmu_tbu1     :  1;
        unsigned int idle_flag_smmu_tbu2     :  1;
        unsigned int idle_flag_smmu_tbu3     :  1;
        unsigned int idle_flag_smmu_tbu4     :  1;
        unsigned int idle_flag_smmu_tbu5     :  1;
        unsigned int idle_flag_smmu_tbu6     :  1;
        unsigned int idle_flag_smmu_tbu7     :  1;
        unsigned int idle_flag_smmu_tcu      :  1;
        unsigned int idle_flag_bell_smmu_tcu :  1;
        unsigned int reserved_0              : 22;
    } reg;
} npu_sysctrl_debug_idle_flag_smmu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_npu_vdcs_ocot_flag :  1;
        unsigned int reserved_0              : 31;
    } reg;
} npu_sysctrl_debug_spmi_npu_vdcs_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_aclk_idle_mcu       :  1;
        unsigned int tpc_aclk_idle_tcu       :  1;
        unsigned int tpc_aclk_idle_vdsp_idma :  1;
        unsigned int tpc_aclk_idle_cp        :  1;
        unsigned int tpc_aclk_idle_vdsp_id   :  1;
        unsigned int tpc_aclk_idle_bell_tcu  :  1;
        unsigned int reserved_0              : 26;
    } reg;
} npu_sysctrl_debug_tpc_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_debug_pc : 32;
    } reg;
} npu_sysctrl_debug_vdsp_debug_pc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2b_sub3_osd_busy_flag :  1;
        unsigned int l2b_sub2_osd_busy_flag :  1;
        unsigned int l2c3_osd_busy          :  1;
        unsigned int l2c2_osd_busy          :  1;
        unsigned int l2b_sub1_osd_busy_flag :  1;
        unsigned int l2b_sub0_osd_busy_flag :  1;
        unsigned int l2c1_osd_busy          :  1;
        unsigned int l2c0_osd_busy          :  1;
        unsigned int cu3_mif_ddr_busy       :  1;
        unsigned int cu2_mif_ddr_busy       :  1;
        unsigned int cu1_mif_ddr_busy       :  1;
        unsigned int cu0_mif_ddr_busy       :  1;
        unsigned int reserved_0             : 20;
    } reg;
} npu_sysctrl_debug_bell_busy_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_idle_ms_ub_aa_npucub_syscub3_pds_wrap  :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub2_pds_wrap  :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub1_pds_wrap  :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub0_pds_wrap  :  1;
        unsigned int srt_idle_rdat                             :  1;
        unsigned int srt_idle_crsp                             :  1;
        unsigned int srt_idle_wdat                             :  1;
        unsigned int srt_idle_req                              :  1;
        unsigned int aa_idle_cub_ub_aa_tbu3_npucub_wrap        :  1;
        unsigned int aa_idle_ms_ub_aa_tbu3_npucub_wrap         :  1;
        unsigned int aa_idle_cub_ub_aa_tbu2_npucub_wrap        :  1;
        unsigned int aa_idle_ms_ub_aa_tbu2_npucub_wrap         :  1;
        unsigned int aa_idle_cub_ub_aa_tbu1_npucub_wrap        :  1;
        unsigned int aa_idle_ms_ub_aa_tbu1_npucub_wrap         :  1;
        unsigned int aa_idle_cub_ub_aa_tbu0_npucub_wrap        :  1;
        unsigned int aa_idle_ms_ub_aa_tbu0_npucub_wrap         :  1;
        unsigned int aa_idle_cub_ub_aa_paxc_npucub_wrap        :  1;
        unsigned int aa_idle_ms_ub_aa_paxc_npucub_wrap         :  1;
        unsigned int paxc_npu_tpac_pct_wr_idle                 :  1;
        unsigned int paxc_npu_tpac_pct_rd_idle                 :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_rcfc3_wrap       :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_rcfc3_wrap        :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_rcfc2_wrap       :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_rcfc2_wrap        :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_rcfc1_wrap       :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_rcfc1_wrap        :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_rcfc0_wrap       :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_rcfc0_wrap        :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub0_pds_wrap :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub1_pds_wrap :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub2_pds_wrap :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub3_pds_wrap :  1;
    } reg;
} npu_sysctrl_debug_cub_wrap_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_pc_pwr_dfx        :  3;
        unsigned int ckg_state_pd_pc_pds  :  1;
        unsigned int pd_idle_pd_pc_pds    :  1;
        unsigned int aa_slv_pwr_mst_ack_0 :  1;
        unsigned int aa_slv_pwr_mst_req_0 :  1;
        unsigned int aa_slv_pwr_mst_ack_1 :  1;
        unsigned int aa_slv_pwr_mst_req_1 :  1;
        unsigned int aa_slv_pwr_mst_ack_2 :  1;
        unsigned int aa_slv_pwr_mst_req_2 :  1;
        unsigned int aa_slv_pwr_mst_ack_3 :  1;
        unsigned int aa_slv_pwr_mst_req_3 :  1;
        unsigned int aa_slv_pwr_mst_sts_0 :  1;
        unsigned int aa_slv_pwr_mst_sts_1 :  1;
        unsigned int aa_slv_pwr_mst_sts_2 :  1;
        unsigned int aa_slv_pwr_mst_sts_3 :  1;
        unsigned int cub_paxc_idle        :  1;
        unsigned int paxc_no_pending      :  1;
        unsigned int reserved_0           : 13;
    } reg;
} npu_sysctrl_debug_cub_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_rs_cup2axi_m3     :  1;
        unsigned int st_clk_rs_cup2axi_m2     :  1;
        unsigned int st_clk_rs_cup2axi_m1     :  1;
        unsigned int st_clk_rs_cup2axi_m0     :  1;
        unsigned int st_clk_rs_axi4_dmmu      :  1;
        unsigned int st_clk_rs_cup256_bell_p3 :  1;
        unsigned int st_clk_rs_cup256_bell_p2 :  1;
        unsigned int st_clk_rs_cup256_bell_p1 :  1;
        unsigned int st_clk_rs_cup256_bell_p0 :  1;
        unsigned int st_clk_rs_axi4_mcu       :  1;
        unsigned int st_clk_rs_axi4_vdsp_idma :  1;
        unsigned int st_clk_rs_axi4_vdsp_id   :  1;
        unsigned int st_clk_rs_axi4_bell_cp   :  1;
        unsigned int st_clk_rs_paxc_aa        :  1;
        unsigned int st_clk_rs_cub_s3         :  1;
        unsigned int st_clk_rs_cub_s2         :  1;
        unsigned int st_clk_rs_cub_s1         :  1;
        unsigned int st_clk_rs_cub_s0         :  1;
        unsigned int reserved_0               : 14;
    } reg;
} npu_sysctrl_debug_rs_clk_state_t;

#endif
