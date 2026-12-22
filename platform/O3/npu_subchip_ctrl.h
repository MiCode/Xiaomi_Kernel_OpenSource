/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_subchip_ctrl
 *
 */

#ifndef __NPU_SUBCHIP_CTRL_REGIF_H__
#define __NPU_SUBCHIP_CTRL_REGIF_H__

#define NPU_SUBCHIP_CTRL_VERSION_START                              0x0000
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0                            0x2000
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_CP_IDLE_SHIFT                             0
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_CP_IDLE_MASK                              0x00000001
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_CP_IDLEACK_SHIFT                          1
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_CP_IDLEACK_MASK                           0x00000002
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_VDSP_IDLE_SHIFT                           2
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_VDSP_IDLE_MASK                            0x00000004
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_VDSP_IDLEACK_SHIFT                        3
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_VDSP_IDLEACK_MASK                         0x00000008
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_M85_IDLE_SHIFT                            4
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_M85_IDLE_MASK                             0x00000010
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_M85_IDLE_ACK_SHIFT                        5
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_M85_IDLE_ACK_MASK                         0x00000020
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_NPUSS_IDLE_SHIFT                          6
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_NPUSS_IDLE_MASK                           0x00000040
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_NPUSS_IDLE_ACK_SHIFT                      7
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS0_NPU_NOC_NPUSS_IDLE_ACK_MASK                       0x00000080
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS1                            0x2004
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS1_NPU_NOC_NO_PENDINGD_TRANS_PCTRL_SHIFT             0
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS1_NPU_NOC_NO_PENDINGD_TRANS_PCTRL_MASK              0x1fffffff
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS1_NPU_NOC_NO_PENDINGD_TRANS_SHIFT                   29
#define NPU_SUBCHIP_CTRL_NPU_NOC_STATUS1_NPU_NOC_NO_PENDINGD_TRANS_MASK                    0x20000000
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS                             0x2008
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFG_NOC_NO_PENDING_TRANS_PCTRL_SHIFT               0
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFG_NOC_NO_PENDING_TRANS_PCTRL_MASK                0x000001ff
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_NO_PENDING_TRANS_SHIFT                      9
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_NO_PENDING_TRANS_MASK                       0x00000200
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_SS_IDLEACK_SHIFT                            10
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_SS_IDLEACK_MASK                             0x00000400
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_SS_IDLE_SHIFT                               11
#define NPU_SUBCHIP_CTRL_CFG_NOC_STATUS_CFGNOC_SS_IDLE_MASK                                0x00000800
#define NPU_SUBCHIP_CTRL_NOC_CTRL                                   0x200c
#define NPU_SUBCHIP_CTRL_NOC_CTRL_CFGNOC_IDLEREQ_SHIFT                                     0
#define NPU_SUBCHIP_CTRL_NOC_CTRL_CFGNOC_IDLEREQ_MASK                                      0x00000001
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_CP_IDLEREQ_SHIFT                                 1
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_CP_IDLEREQ_MASK                                  0x00000002
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_VDSP_IDLEREQ_SHIFT                               2
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_VDSP_IDLEREQ_MASK                                0x00000004
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_M85_IDLEREQ_SHIFT                                3
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_M85_IDLEREQ_MASK                                 0x00000008
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_NPUSS_IDLEREQ_SHIFT                              4
#define NPU_SUBCHIP_CTRL_NOC_CTRL_NPU_NOC_NPUSS_IDLEREQ_MASK                               0x00000010
#define NPU_SUBCHIP_CTRL_NOC_STATE_TIMEOUT                          0x2010
#define NPU_SUBCHIP_CTRL_NOC_STATE_TIMEOUT_NPU_NOC_TGT_TIMEOUT_PCTRL_SHIFT                 0
#define NPU_SUBCHIP_CTRL_NOC_STATE_TIMEOUT_NPU_NOC_TGT_TIMEOUT_PCTRL_MASK                  0x00000fff
#define NPU_SUBCHIP_CTRL_NOC_STATE_TIMEOUT_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_SHIFT             12
#define NPU_SUBCHIP_CTRL_NOC_STATE_TIMEOUT_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_MASK              0x0000f000
#define NPU_SUBCHIP_CTRL_INTR_CUB                                   0x2014
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_SHIFT                 0
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB3_PDS_WRAP_MASK                  0x00000001
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_SHIFT                 1
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB2_PDS_WRAP_MASK                  0x00000002
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_SHIFT                 2
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB1_PDS_WRAP_MASK                  0x00000004
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_SHIFT                 3
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB0_PDS_WRAP_MASK                  0x00000008
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU3_NPUCUB_WRAP_SHIFT                        4
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU3_NPUCUB_WRAP_MASK                         0x00000010
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU2_NPUCUB_WRAP_SHIFT                        5
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU2_NPUCUB_WRAP_MASK                         0x00000020
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU1_NPUCUB_WRAP_SHIFT                        6
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU1_NPUCUB_WRAP_MASK                         0x00000040
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU0_NPUCUB_WRAP_SHIFT                        7
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_TBU0_NPUCUB_WRAP_MASK                         0x00000080
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_PAXC_NPUCUB_WRAP_SHIFT                        8
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_PAXC_NPUCUB_WRAP_MASK                         0x00000100
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_STS_PAXC_NPU_SHIFT                                  9
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_STS_PAXC_NPU_MASK                                   0x00000200
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_ERR_PAXC_NPU_SHIFT                                  10
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_ERR_PAXC_NPU_MASK                                   0x00000400
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_SHIFT                 11
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_MASK                  0x00000800
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_SHIFT                 12
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_MASK                  0x00001000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_SHIFT                 13
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_MASK                  0x00002000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_SHIFT                 14
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_MASK                  0x00004000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC0_WRAP_SHIFT                       15
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC0_WRAP_MASK                        0x00008000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC1_WRAP_SHIFT                       16
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC1_WRAP_MASK                        0x00010000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC2_WRAP_SHIFT                       17
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC2_WRAP_MASK                        0x00020000
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC3_WRAP_SHIFT                       18
#define NPU_SUBCHIP_CTRL_INTR_CUB_INTR_UB_AA_NPUCUB_RCFC3_WRAP_MASK                        0x00040000
#define NPU_SUBCHIP_CTRL_INTR_MASK                                  0x2018
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_ACPU_SHIFT                                 0
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_ACPU_MASK                                  0x00000001
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_SH_SHIFT                                   1
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_SH_MASK                                    0x00000002
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_LPCORE_SHIFT                               2
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_UB_MASK_LPCORE_MASK                                0x00000004
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_STS_PAXC_MASK_ACPU_SHIFT                           3
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_STS_PAXC_MASK_ACPU_MASK                            0x00000008
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_STS_PAXC_MASK_LPCORE_SHIFT                         4
#define NPU_SUBCHIP_CTRL_INTR_MASK_INTR_STS_PAXC_MASK_LPCORE_MASK                          0x00000010
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0                          0x201c
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TCU_BELL_ACPU_SHIFT                0
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TCU_BELL_ACPU_MASK                 0x00000001
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TBU_BELL_ACPU_SHIFT                1
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TBU_BELL_ACPU_MASK                 0x00000002
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TBU_BELL_ACPU_SHIFT                2
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TBU_BELL_ACPU_MASK                 0x00000004
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_GLOBAL_TCU_BELL_ACPU_SHIFT          3
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_GLOBAL_TCU_BELL_ACPU_MASK           0x00000008
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_GLOBAL_TCU_BELL_ACPU_SHIFT           4
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_GLOBAL_TCU_BELL_ACPU_MASK            0x00000010
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_UB_ACPU_SHIFT                          5
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_UB_ACPU_MASK                           0x00000020
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_M85_LOCKUP_ACPU_SHIFT                  6
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_M85_LOCKUP_ACPU_MASK                   0x00000040
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_M85_SAHBWABORT_ACPU_SHIFT                  7
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_M85_SAHBWABORT_ACPU_MASK                   0x00000080
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DPM_ACPU_SHIFT                         8
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DPM_ACPU_MASK                          0x00000100
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DPM_PCD_ACPU_SHIFT                     9
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DPM_PCD_ACPU_MASK                      0x00000200
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DMMU_ACPU_SHIFT                        10
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_DMMU_ACPU_MASK                         0x00000400
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PLL_WRAP_ACPU_SHIFT                    11
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PLL_WRAP_ACPU_MASK                     0x00000800
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_CFG_NOC_ERR_ACPU_SHIFT                 12
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_CFG_NOC_ERR_ACPU_MASK                  0x00001000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NOC_ERR_ACPU_SHIFT                     13
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NOC_ERR_ACPU_MASK                      0x00002000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_GLOBAL_TCU_ACPU_SHIFT               14
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_GLOBAL_TCU_ACPU_MASK                0x00004000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_GLOBAL_TCU_ACPU_SHIFT                15
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_GLOBAL_TCU_ACPU_MASK                 0x00008000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_CMD_TCU_ACPU_SHIFT                  16
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_CMD_TCU_ACPU_MASK                   0x00010000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_CMD_TCU_ACPU_SHIFT                   17
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_CMD_TCU_ACPU_MASK                    0x00020000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_EVENT_TCU_ACPU_SHIFT                18
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_EVENT_TCU_ACPU_MASK                 0x00040000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_EVENT_TCU_ACPU_SHIFT                 19
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_EVENT_TCU_ACPU_MASK                  0x00080000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TCU_MCU_ACPU_SHIFT                 20
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TCU_MCU_ACPU_MASK                  0x00100000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TCU_MCU_ACPU_SHIFT                 21
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TCU_MCU_ACPU_MASK                  0x00200000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TBU_MCU_ACPU_SHIFT                 22
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_PMU_TBU_MCU_ACPU_MASK                  0x00400000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TBU_MCU_ACPU_SHIFT                 23
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_RAS_TBU_MCU_ACPU_MASK                  0x00800000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_WDT1_MCU_VDSP_ACPU_SHIFT               24
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_WDT1_MCU_VDSP_ACPU_MASK                0x01000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_WDT0_MCU_ACPU_SHIFT                    25
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_WDT0_MCU_ACPU_MASK                     0x02000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_VDSP_ACPU_SHIFT                     26
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_VDSP_ACPU_MASK                      0x04000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_VDSP_ACPU_SHIFT                      27
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_VDSP_ACPU_MASK                       0x08000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_V_IPCMINT2_ACPU_SHIFT                  28
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_V_IPCMINT2_ACPU_MASK                   0x10000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_V_IPCMINT1_ACPU_SHIFT                  29
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_V_IPCMINT1_ACPU_MASK                   0x20000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_IPCMINT2_ACPU_SHIFT                 30
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_NS_IPCMINT2_ACPU_MASK                  0x40000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_IPCMINT2_ACPU_SHIFT                  31
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_0_INTR_NPU_S_IPCMINT2_ACPU_MASK                   0x80000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1                          0x2020
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_NS_CMD_TCU_BELL_ACPU_SHIFT             0
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_NS_CMD_TCU_BELL_ACPU_MASK              0x00000001
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_S_CMD_TCU_BELL_ACPU_SHIFT              1
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_S_CMD_TCU_BELL_ACPU_MASK               0x00000002
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_NS_EVENT_TCU_BELL_ACPU_SHIFT           2
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_NS_EVENT_TCU_BELL_ACPU_MASK            0x00000004
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_S_EVENT_TCU_BELL_ACPU_SHIFT            3
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_S_EVENT_TCU_BELL_ACPU_MASK             0x00000008
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_RAS_TCU_BELL_ACPU_SHIFT                4
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_1_INTR_NPU_RAS_TCU_BELL_ACPU_MASK                 0x00000010
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0                     0x2024
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TCU_BELL_ACPU_MASK_SHIFT      0
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TCU_BELL_ACPU_MASK_MASK       0x00000001
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TBU_BELL_ACPU_MASK_SHIFT      1
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TBU_BELL_ACPU_MASK_MASK       0x00000002
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TBU_BELL_ACPU_MASK_SHIFT      2
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TBU_BELL_ACPU_MASK_MASK       0x00000004
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_GLOBAL_TCU_BELL_ACPU_MASK_SHIFT 3
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_GLOBAL_TCU_BELL_ACPU_MASK_MASK  0x00000008
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_GLOBAL_TCU_BELL_ACPU_MASK_SHIFT 4
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_GLOBAL_TCU_BELL_ACPU_MASK_MASK  0x00000010
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_UB_ACPU_MASK_SHIFT                5
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_UB_ACPU_MASK_MASK                 0x00000020
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_M85_LOCKUP_ACPU_MASK_SHIFT        6
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_M85_LOCKUP_ACPU_MASK_MASK         0x00000040
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_M85_SAHBWABORT_ACPU_MASK_SHIFT        7
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_M85_SAHBWABORT_ACPU_MASK_MASK         0x00000080
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DPM_ACPU_MASK_SHIFT               8
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DPM_ACPU_MASK_MASK                0x00000100
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DPM_PCD_ACPU_MASK_SHIFT           9
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DPM_PCD_ACPU_MASK_MASK            0x00000200
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DMMU_ACPU_MASK_SHIFT              10
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_DMMU_ACPU_MASK_MASK               0x00000400
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PLL_WRAP_ACPU_MASK_SHIFT          11
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PLL_WRAP_ACPU_MASK_MASK           0x00000800
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_CFG_NOC_ERR_ACPU_MASK_SHIFT       12
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_CFG_NOC_ERR_ACPU_MASK_MASK        0x00001000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NOC_ERR_ACPU_MASK_SHIFT           13
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NOC_ERR_ACPU_MASK_MASK            0x00002000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_GLOBAL_TCU_ACPU_MASK_SHIFT     14
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_GLOBAL_TCU_ACPU_MASK_MASK      0x00004000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_GLOBAL_TCU_ACPU_MASK_SHIFT      15
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_GLOBAL_TCU_ACPU_MASK_MASK       0x00008000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_CMD_TCU_ACPU_MASK_SHIFT        16
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_CMD_TCU_ACPU_MASK_MASK         0x00010000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_CMD_TCU_ACPU_MASK_SHIFT         17
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_CMD_TCU_ACPU_MASK_MASK          0x00020000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_EVENT_TCU_ACPU_MASK_SHIFT      18
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_EVENT_TCU_ACPU_MASK_MASK       0x00040000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_EVENT_TCU_ACPU_MASK_SHIFT       19
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_EVENT_TCU_ACPU_MASK_MASK        0x00080000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TCU_MCU_ACPU_MASK_SHIFT       20
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TCU_MCU_ACPU_MASK_MASK        0x00100000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TCU_MCU_ACPU_MASK_SHIFT       21
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TCU_MCU_ACPU_MASK_MASK        0x00200000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TBU_MCU_ACPU_MASK_SHIFT       22
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_PMU_TBU_MCU_ACPU_MASK_MASK        0x00400000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TBU_MCU_ACPU_MASK_SHIFT       23
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_RAS_TBU_MCU_ACPU_MASK_MASK        0x00800000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_WDT1_MCU_VDSP_ACPU_MASK_SHIFT     24
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_WDT1_MCU_VDSP_ACPU_MASK_MASK      0x01000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_WDT0_MCU_ACPU_MASK_SHIFT          25
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_WDT0_MCU_ACPU_MASK_MASK           0x02000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_VDSP_ACPU_MASK_SHIFT           26
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_VDSP_ACPU_MASK_MASK            0x04000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_VDSP_ACPU_MASK_SHIFT            27
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_VDSP_ACPU_MASK_MASK             0x08000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_V_IPCMINT2_ACPU_MASK_SHIFT        28
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_V_IPCMINT2_ACPU_MASK_MASK         0x10000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_V_IPCMINT1_ACPU_MASK_SHIFT        29
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_V_IPCMINT1_ACPU_MASK_MASK         0x20000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_IPCMINT2_ACPU_MASK_SHIFT       30
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_NS_IPCMINT2_ACPU_MASK_MASK        0x40000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_IPCMINT2_ACPU_MASK_SHIFT        31
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_0_INTR_NPU_S_IPCMINT2_ACPU_MASK_MASK         0x80000000
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1                     0x2028
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_NS_CMD_TCU_BELL_ACPU_MASK_SHIFT   0
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_NS_CMD_TCU_BELL_ACPU_MASK_MASK    0x00000001
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_S_CMD_TCU_BELL_ACPU_MASK_SHIFT    1
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_S_CMD_TCU_BELL_ACPU_MASK_MASK     0x00000002
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_NS_EVENT_TCU_BELL_ACPU_MASK_SHIFT 2
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_NS_EVENT_TCU_BELL_ACPU_MASK_MASK  0x00000004
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_S_EVENT_TCU_BELL_ACPU_MASK_SHIFT  3
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_S_EVENT_TCU_BELL_ACPU_MASK_MASK   0x00000008
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_RAS_TCU_BELL_ACPU_MASK_SHIFT      4
#define NPU_SUBCHIP_CTRL_PCIE_MERGE_INTR_MASK_1_INTR_NPU_RAS_TCU_BELL_ACPU_MASK_MASK       0x00000010
#define NPU_SUBCHIP_CTRL_UB_STATUS                                  0x202c
#define NPU_SUBCHIP_CTRL_UB_STATUS_UB_NO_PENDING_SHIFT                                     0
#define NPU_SUBCHIP_CTRL_UB_STATUS_UB_NO_PENDING_MASK                                      0x00000001
#define NPU_SUBCHIP_CTRL_UB_STATUS_INTR_UB_ROW_SHIFT                                       1
#define NPU_SUBCHIP_CTRL_UB_STATUS_INTR_UB_ROW_MASK                                        0x00000002
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_0_SHIFT                              2
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_0_MASK                               0x00000004
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_0_SHIFT                              3
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_0_MASK                               0x00000008
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_1_SHIFT                              4
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_1_MASK                               0x00000010
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_1_SHIFT                              5
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_1_MASK                               0x00000020
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_2_SHIFT                              6
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_2_MASK                               0x00000040
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_2_SHIFT                              7
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_2_MASK                               0x00000080
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_3_SHIFT                              8
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_ACK_3_MASK                               0x00000100
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_3_SHIFT                              9
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_SLV_REQ_3_MASK                               0x00000200
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_0_SHIFT                              10
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_0_MASK                               0x00000400
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_1_SHIFT                              11
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_1_MASK                               0x00000800
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_2_SHIFT                              12
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_2_MASK                               0x00001000
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_3_SHIFT                              13
#define NPU_SUBCHIP_CTRL_UB_STATUS_AA_MST_PWR_MST_STS_3_MASK                               0x00002000
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE                                 0x2030
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_SHIFT        0
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_MASK         0x00000001
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_SHIFT         1
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB3_PDM_WRAP_MASK          0x00000002
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_SHIFT        2
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_MASK         0x00000004
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_SHIFT         3
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB2_PDM_WRAP_MASK          0x00000008
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_SHIFT        4
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_MASK         0x00000010
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_SHIFT         5
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB1_PDM_WRAP_MASK          0x00000020
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_SHIFT        6
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_CUB_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_MASK         0x00000040
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_SHIFT         7
#define NPU_SUBCHIP_CTRL_UB_AA_IDLE_AA_IDLE_MS_UB_AA_NPUCUB_SYSCUB0_PDM_WRAP_MASK          0x00000080
#define NPU_SUBCHIP_CTRL_RS_STATE                                   0x2034
#define NPU_SUBCHIP_CTRL_RS_STATE_ST_CLK_RS_NPUCFG2SYSCFG_SHIFT                            0
#define NPU_SUBCHIP_CTRL_RS_STATE_ST_CLK_RS_NPUCFG2SYSCFG_MASK                             0x00000001
#define NPU_SUBCHIP_CTRL_RS_STATE_ST_CLK_RS_SYSCFG2NPUCFG_SHIFT                            1
#define NPU_SUBCHIP_CTRL_RS_STATE_ST_CLK_RS_SYSCFG2NPUCFG_MASK                             0x00000002
#define NPU_SUBCHIP_CTRL_PD_PC_STATE                                0x2038
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_CKG_STATE_PD_PC_SHIFT                                 0
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_CKG_STATE_PD_PC_MASK                                  0x00000001
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_PD_IDLE_PD_PC_SHIFT                                   1
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_PD_IDLE_PD_PC_MASK                                    0x00000002
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_PWR_DFX_PD_PC_SHIFT                                   2
#define NPU_SUBCHIP_CTRL_PD_PC_STATE_PWR_DFX_PD_PC_MASK                                    0x0000001c
#define NPU_SUBCHIP_CTRL_PD_PC_CTRL                                 0x203c
#define NPU_SUBCHIP_CTRL_PD_PC_CTRL_CKG_BYP_PD_PC_PDM_SHIFT                                0
#define NPU_SUBCHIP_CTRL_PD_PC_CTRL_CKG_BYP_PD_PC_PDM_MASK                                 0x00000001
#define NPU_SUBCHIP_CTRL_UB_MAINBUS_CTRL                            0x2040
#define NPU_SUBCHIP_CTRL_UB_MAINBUS_CTRL_PSEL_CLK_CFG_BYPASS_SHIFT                         0
#define NPU_SUBCHIP_CTRL_UB_MAINBUS_CTRL_PSEL_CLK_CFG_BYPASS_MASK                          0x00000001
#define NPU_SUBCHIP_CTRL_NPU_SUBCHIP_ECO_NONSEC_RSV                 0x2044
#define NPU_SUBCHIP_CTRL_NPU_SUBCHIP_ECO_NONSEC_RSV_SUBCHIP_NONSEC_WR_SHIFT                0
#define NPU_SUBCHIP_CTRL_NPU_SUBCHIP_ECO_NONSEC_RSV_SUBCHIP_NONSEC_WR_MASK                 0x0000ffff
#define NPU_SUBCHIP_CTRL_NPU_SUBCHIP_ECO_NONSEC_RSV_SUBCHIP_NONSEC_RD_SHIFT                16
#define NPU_SUBCHIP_CTRL_NPU_SUBCHIP_ECO_NONSEC_RSV_SUBCHIP_NONSEC_RD_MASK                 0xffff0000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_subchip_ctrl_version_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_cp_idle        :  1;
        unsigned int npu_noc_cp_idleack     :  1;
        unsigned int npu_noc_vdsp_idle      :  1;
        unsigned int npu_noc_vdsp_idleack   :  1;
        unsigned int npu_noc_m85_idle       :  1;
        unsigned int npu_noc_m85_idle_ack   :  1;
        unsigned int npu_noc_npuss_idle     :  1;
        unsigned int npu_noc_npuss_idle_ack :  1;
        unsigned int reserved_0             : 24;
    } reg;
} npu_subchip_ctrl_npu_noc_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_no_pendingd_trans_pctrl : 29;
        unsigned int npu_noc_no_pendingd_trans       :  1;
        unsigned int reserved_0                      :  2;
    } reg;
} npu_subchip_ctrl_npu_noc_status1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_noc_no_pending_trans_pctrl :  9;
        unsigned int cfgnoc_no_pending_trans        :  1;
        unsigned int cfgnoc_ss_idleack              :  1;
        unsigned int cfgnoc_ss_idle                 :  1;
        unsigned int reserved_0                     : 20;
    } reg;
} npu_subchip_ctrl_cfg_noc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgnoc_idlereq        :  1;
        unsigned int npu_noc_cp_idlereq    :  1;
        unsigned int npu_noc_vdsp_idlereq  :  1;
        unsigned int npu_noc_m85_idlereq   :  1;
        unsigned int npu_noc_npuss_idlereq :  1;
        unsigned int reserved_0            : 27;
    } reg;
} npu_subchip_ctrl_noc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_tgt_timeout_pctrl     : 12;
        unsigned int npu_cfg_noc_tgt_timeout_pctrl :  4;
        unsigned int reserved_0                    : 16;
    } reg;
} npu_subchip_ctrl_noc_state_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_npucub_syscub3_pds_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub2_pds_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub1_pds_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub0_pds_wrap :  1;
        unsigned int intr_ub_aa_tbu3_npucub_wrap        :  1;
        unsigned int intr_ub_aa_tbu2_npucub_wrap        :  1;
        unsigned int intr_ub_aa_tbu1_npucub_wrap        :  1;
        unsigned int intr_ub_aa_tbu0_npucub_wrap        :  1;
        unsigned int intr_ub_aa_paxc_npucub_wrap        :  1;
        unsigned int intr_sts_paxc_npu                  :  1;
        unsigned int intr_err_paxc_npu                  :  1;
        unsigned int intr_ub_aa_npucub_syscub0_pdm_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub1_pdm_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub2_pdm_wrap :  1;
        unsigned int intr_ub_aa_npucub_syscub3_pdm_wrap :  1;
        unsigned int intr_ub_aa_npucub_rcfc0_wrap       :  1;
        unsigned int intr_ub_aa_npucub_rcfc1_wrap       :  1;
        unsigned int intr_ub_aa_npucub_rcfc2_wrap       :  1;
        unsigned int intr_ub_aa_npucub_rcfc3_wrap       :  1;
        unsigned int reserved_0                         : 13;
    } reg;
} npu_subchip_ctrl_intr_cub_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_mask_acpu         :  1;
        unsigned int intr_ub_mask_sh           :  1;
        unsigned int intr_ub_mask_lpcore       :  1;
        unsigned int intr_sts_paxc_mask_acpu   :  1;
        unsigned int intr_sts_paxc_mask_lpcore :  1;
        unsigned int reserved_0                : 27;
    } reg;
} npu_subchip_ctrl_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_npu_pmu_tcu_bell_acpu       :  1;
        unsigned int intr_npu_ras_tbu_bell_acpu       :  1;
        unsigned int intr_npu_pmu_tbu_bell_acpu       :  1;
        unsigned int intr_npu_ns_global_tcu_bell_acpu :  1;
        unsigned int intr_npu_s_global_tcu_bell_acpu  :  1;
        unsigned int intr_npu_ub_acpu                 :  1;
        unsigned int intr_npu_m85_lockup_acpu         :  1;
        unsigned int intr_m85_sahbwabort_acpu         :  1;
        unsigned int intr_npu_dpm_acpu                :  1;
        unsigned int intr_npu_dpm_pcd_acpu            :  1;
        unsigned int intr_npu_dmmu_acpu               :  1;
        unsigned int intr_npu_pll_wrap_acpu           :  1;
        unsigned int intr_npu_cfg_noc_err_acpu        :  1;
        unsigned int intr_npu_noc_err_acpu            :  1;
        unsigned int intr_npu_ns_global_tcu_acpu      :  1;
        unsigned int intr_npu_s_global_tcu_acpu       :  1;
        unsigned int intr_npu_ns_cmd_tcu_acpu         :  1;
        unsigned int intr_npu_s_cmd_tcu_acpu          :  1;
        unsigned int intr_npu_ns_event_tcu_acpu       :  1;
        unsigned int intr_npu_s_event_tcu_acpu        :  1;
        unsigned int intr_npu_pmu_tcu_mcu_acpu        :  1;
        unsigned int intr_npu_ras_tcu_mcu_acpu        :  1;
        unsigned int intr_npu_pmu_tbu_mcu_acpu        :  1;
        unsigned int intr_npu_ras_tbu_mcu_acpu        :  1;
        unsigned int intr_npu_wdt1_mcu_vdsp_acpu      :  1;
        unsigned int intr_npu_wdt0_mcu_acpu           :  1;
        unsigned int intr_npu_ns_vdsp_acpu            :  1;
        unsigned int intr_npu_s_vdsp_acpu             :  1;
        unsigned int intr_npu_v_ipcmint2_acpu         :  1;
        unsigned int intr_npu_v_ipcmint1_acpu         :  1;
        unsigned int intr_npu_ns_ipcmint2_acpu        :  1;
        unsigned int intr_npu_s_ipcmint2_acpu         :  1;
    } reg;
} npu_subchip_ctrl_pcie_merge_intr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_npu_ns_cmd_tcu_bell_acpu   :  1;
        unsigned int intr_npu_s_cmd_tcu_bell_acpu    :  1;
        unsigned int intr_npu_ns_event_tcu_bell_acpu :  1;
        unsigned int intr_npu_s_event_tcu_bell_acpu  :  1;
        unsigned int intr_npu_ras_tcu_bell_acpu      :  1;
        unsigned int reserved_0                      : 27;
    } reg;
} npu_subchip_ctrl_pcie_merge_intr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_npu_pmu_tcu_bell_acpu_mask       :  1;
        unsigned int intr_npu_ras_tbu_bell_acpu_mask       :  1;
        unsigned int intr_npu_pmu_tbu_bell_acpu_mask       :  1;
        unsigned int intr_npu_ns_global_tcu_bell_acpu_mask :  1;
        unsigned int intr_npu_s_global_tcu_bell_acpu_mask  :  1;
        unsigned int intr_npu_ub_acpu_mask                 :  1;
        unsigned int intr_npu_m85_lockup_acpu_mask         :  1;
        unsigned int intr_m85_sahbwabort_acpu_mask         :  1;
        unsigned int intr_npu_dpm_acpu_mask                :  1;
        unsigned int intr_npu_dpm_pcd_acpu_mask            :  1;
        unsigned int intr_npu_dmmu_acpu_mask               :  1;
        unsigned int intr_npu_pll_wrap_acpu_mask           :  1;
        unsigned int intr_npu_cfg_noc_err_acpu_mask        :  1;
        unsigned int intr_npu_noc_err_acpu_mask            :  1;
        unsigned int intr_npu_ns_global_tcu_acpu_mask      :  1;
        unsigned int intr_npu_s_global_tcu_acpu_mask       :  1;
        unsigned int intr_npu_ns_cmd_tcu_acpu_mask         :  1;
        unsigned int intr_npu_s_cmd_tcu_acpu_mask          :  1;
        unsigned int intr_npu_ns_event_tcu_acpu_mask       :  1;
        unsigned int intr_npu_s_event_tcu_acpu_mask        :  1;
        unsigned int intr_npu_pmu_tcu_mcu_acpu_mask        :  1;
        unsigned int intr_npu_ras_tcu_mcu_acpu_mask        :  1;
        unsigned int intr_npu_pmu_tbu_mcu_acpu_mask        :  1;
        unsigned int intr_npu_ras_tbu_mcu_acpu_mask        :  1;
        unsigned int intr_npu_wdt1_mcu_vdsp_acpu_mask      :  1;
        unsigned int intr_npu_wdt0_mcu_acpu_mask           :  1;
        unsigned int intr_npu_ns_vdsp_acpu_mask            :  1;
        unsigned int intr_npu_s_vdsp_acpu_mask             :  1;
        unsigned int intr_npu_v_ipcmint2_acpu_mask         :  1;
        unsigned int intr_npu_v_ipcmint1_acpu_mask         :  1;
        unsigned int intr_npu_ns_ipcmint2_acpu_mask        :  1;
        unsigned int intr_npu_s_ipcmint2_acpu_mask         :  1;
    } reg;
} npu_subchip_ctrl_pcie_merge_intr_mask_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_npu_ns_cmd_tcu_bell_acpu_mask   :  1;
        unsigned int intr_npu_s_cmd_tcu_bell_acpu_mask    :  1;
        unsigned int intr_npu_ns_event_tcu_bell_acpu_mask :  1;
        unsigned int intr_npu_s_event_tcu_bell_acpu_mask  :  1;
        unsigned int intr_npu_ras_tcu_bell_acpu_mask      :  1;
        unsigned int reserved_0                           : 27;
    } reg;
} npu_subchip_ctrl_pcie_merge_intr_mask_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_no_pending        :  1;
        unsigned int intr_ub_row          :  1;
        unsigned int aa_mst_pwr_mst_ack_0 :  1;
        unsigned int aa_mst_pwr_slv_req_0 :  1;
        unsigned int aa_mst_pwr_mst_ack_1 :  1;
        unsigned int aa_mst_pwr_slv_req_1 :  1;
        unsigned int aa_mst_pwr_mst_ack_2 :  1;
        unsigned int aa_mst_pwr_slv_req_2 :  1;
        unsigned int aa_mst_pwr_mst_ack_3 :  1;
        unsigned int aa_mst_pwr_slv_req_3 :  1;
        unsigned int aa_mst_pwr_mst_sts_0 :  1;
        unsigned int aa_mst_pwr_mst_sts_1 :  1;
        unsigned int aa_mst_pwr_mst_sts_2 :  1;
        unsigned int aa_mst_pwr_mst_sts_3 :  1;
        unsigned int reserved_0           : 18;
    } reg;
} npu_subchip_ctrl_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_idle_cub_ub_aa_npucub_syscub3_pdm_wrap :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub3_pdm_wrap  :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub2_pdm_wrap :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub2_pdm_wrap  :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub1_pdm_wrap :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub1_pdm_wrap  :  1;
        unsigned int aa_idle_cub_ub_aa_npucub_syscub0_pdm_wrap :  1;
        unsigned int aa_idle_ms_ub_aa_npucub_syscub0_pdm_wrap  :  1;
        unsigned int reserved_0                                : 24;
    } reg;
} npu_subchip_ctrl_ub_aa_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_rs_npucfg2syscfg :  1;
        unsigned int st_clk_rs_syscfg2npucfg :  1;
        unsigned int reserved_0              : 30;
    } reg;
} npu_subchip_ctrl_rs_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_state_pd_pc :  1;
        unsigned int pd_idle_pd_pc   :  1;
        unsigned int pwr_dfx_pd_pc   :  3;
        unsigned int reserved_0      : 27;
    } reg;
} npu_subchip_ctrl_pd_pc_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_byp_pd_pc_pdm :  1;
        unsigned int reserved_0        : 31;
    } reg;
} npu_subchip_ctrl_pd_pc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int psel_clk_cfg_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} npu_subchip_ctrl_ub_mainbus_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subchip_nonsec_wr : 16;
        unsigned int subchip_nonsec_rd : 16;
    } reg;
} npu_subchip_ctrl_npu_subchip_eco_nonsec_rsv_t;

#endif
