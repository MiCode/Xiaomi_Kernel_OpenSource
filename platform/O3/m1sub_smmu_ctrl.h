/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for m1sub_smmu_ctrl
 *
 */

#ifndef __M1SUB_SMMU_CTRL_REGIF_H__
#define __M1SUB_SMMU_CTRL_REGIF_H__

#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL                                0x0000
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QACTIVE_CG_THRESH_SHIFT                       0
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QACTIVE_CG_THRESH_MASK                        0x0000ffff
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QREQN_CG_SET_SHIFT                            16
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QREQN_CG_SET_MASK                             0x00010000
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QCH_CG_CTRL_EN_SHIFT                          17
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QCH_CG_CTRL_EN_MASK                           0x00020000
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE                               0x0004
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_NXT_SHIFT                       0
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_NXT_MASK                        0x00000003
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_SHIFT                           2
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_MASK                            0x0000000c
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCTRL_CLKEN_ST_SHIFT                         4
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCTRL_CLKEN_ST_MASK                          0x00000010
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACTIVE_CG_ST_SHIFT                          5
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACTIVE_CG_ST_MASK                           0x00000020
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QDENY_CG_ST_SHIFT                            6
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QDENY_CG_ST_MASK                             0x00000040
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACCEPTN_CG_ST_SHIFT                         7
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACCEPTN_CG_ST_MASK                          0x00000080
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QREQN_CG_ST_SHIFT                            8
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QREQN_CG_ST_MASK                             0x00000100
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_CTRL                                0x0008
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_CTRL_SC_SMMU_TCU_QREQN_PD_SHIFT                                0
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_CTRL_SC_SMMU_TCU_QREQN_PD_MASK                                 0x00000001
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE                               0x000c
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACTIVE_PD_SHIFT                             0
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACTIVE_PD_MASK                              0x00000001
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QDENY_PD_SHIFT                               1
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QDENY_PD_MASK                                0x00000002
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACCEPTN_PD_SHIFT                            2
#define M1SUB_SMMU_CTRL_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACCEPTN_PD_MASK                             0x00000004
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_REQ                               0x0010
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_REQ_SC_SMMU_TCU_PMUSNAPSHOT_REQ_SHIFT                        0
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_REQ_SC_SMMU_TCU_PMUSNAPSHOT_REQ_MASK                         0x00000001
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_ACK                               0x0014
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_ACK_SC_SMMU_TCU_PMUSNAPSHOT_ACK_SHIFT                        0
#define M1SUB_SMMU_CTRL_SMMU_TCU_PMU_SNAP_ACK_SC_SMMU_TCU_PMUSNAPSHOT_ACK_MASK                         0x00000001
#define M1SUB_SMMU_CTRL_SMMU_TCU_PARTID                                     0x0018
#define M1SUB_SMMU_CTRL_SMMU_TCU_PARTID_SC_SMMU_TCU_PARTID_SHIFT                                       0
#define M1SUB_SMMU_CTRL_SMMU_TCU_PARTID_SC_SMMU_TCU_PARTID_MASK                                        0x0000000f
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_RAW                         0x0020
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_RAW_SMMU_TCU_PMU_IRPT_PULSE_RAW_SHIFT                  0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_FORCE                       0x0024
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_FORCE_SMMU_TCU_PMU_IRPT_PULSE_RAW_SHIFT                0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_MASK                        0x0028
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_MASK_SMMU_TCU_PMU_IRPT_PULSE_MASK_SHIFT                0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_MASK_SMMU_TCU_PMU_IRPT_PULSE_MASK_MASK                 0x00000001
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_STATUS                      0x002c
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_STATUS_SMMU_TCU_PMU_IRPT_PULSE_STATUS_SHIFT            0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TCU_ACPU_INT_STATUS_SMMU_TCU_PMU_IRPT_PULSE_STATUS_MASK             0x00000001
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_RAW                         0x0030
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_RAW_SMMU_TCU_RAS_IRPT_PULSE_RAW_SHIFT                  0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_FORCE                       0x0034
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_FORCE_SMMU_TCU_RAS_IRPT_PULSE_RAW_SHIFT                0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_MASK                        0x0038
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_MASK_SMMU_TCU_RAS_IRPT_PULSE_MASK_SHIFT                0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_MASK_SMMU_TCU_RAS_IRPT_PULSE_MASK_MASK                 0x00000001
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_STATUS                      0x003c
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_STATUS_SMMU_TCU_RAS_IRPT_PULSE_STATUS_SHIFT            0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TCU_ACPU_INT_STATUS_SMMU_TCU_RAS_IRPT_PULSE_STATUS_MASK             0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_RAW                   0x0040
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_RAW_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_RAW_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_FORCE                 0x0044
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_FORCE_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_RAW_SHIFT    0
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_MASK                  0x0048
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_MASK_SHIFT    0
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_MASK_MASK     0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_STATUS                0x004c
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_STATUS_SHIFT 0
#define M1SUB_SMMU_CTRL_INTR_NS_GLOBAL_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_STATUS_MASK  0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_RAW                      0x0050
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_RAW_SMMU_TCU_NS_CMD_IRPT_PULSE_RAW_SHIFT            0
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_FORCE                    0x0054
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_FORCE_SMMU_TCU_NS_CMD_IRPT_PULSE_RAW_SHIFT          0
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_MASK                     0x0058
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_CMD_IRPT_PULSE_MASK_SHIFT          0
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_CMD_IRPT_PULSE_MASK_MASK           0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_STATUS                   0x005c
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_CMD_IRPT_PULSE_STATUS_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_NS_CMD_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_CMD_IRPT_PULSE_STATUS_MASK       0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_RAW                    0x0060
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_RAW_SMMU_TCU_NS_EVENT_IRPT_PULSE_RAW_SHIFT        0
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_FORCE                  0x0064
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_FORCE_SMMU_TCU_NS_EVENT_IRPT_PULSE_RAW_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_MASK                   0x0068
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_EVENT_IRPT_PULSE_MASK_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_MASK_SMMU_TCU_NS_EVENT_IRPT_PULSE_MASK_MASK       0x00000001
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_STATUS                 0x006c
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_EVENT_IRPT_PULSE_STATUS_SHIFT  0
#define M1SUB_SMMU_CTRL_INTR_NS_EVENT_M1TCU_ACPU_INT_STATUS_SMMU_TCU_NS_EVENT_IRPT_PULSE_STATUS_MASK   0x00000001
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_RAW                         0x1100
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_RAW_SMMU_VEUTBU_PMU_IRPT_PULSE_RAW_SHIFT               0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_RAW_SMMU_VDECTBU_PMU_IRPT_PULSE_RAW_SHIFT              1
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_FORCE                       0x1104
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_FORCE_SMMU_VEUTBU_PMU_IRPT_PULSE_RAW_SHIFT             0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_FORCE_SMMU_VDECTBU_PMU_IRPT_PULSE_RAW_SHIFT            1
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_MASK                        0x1108
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_MASK_SMMU_VEUTBU_PMU_IRPT_PULSE_MASK_SHIFT             0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_MASK_SMMU_VEUTBU_PMU_IRPT_PULSE_MASK_MASK              0x00000001
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_MASK_SMMU_VDECTBU_PMU_IRPT_PULSE_MASK_SHIFT            1
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_MASK_SMMU_VDECTBU_PMU_IRPT_PULSE_MASK_MASK             0x00000002
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_STATUS                      0x110c
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_STATUS_SMMU_VEUTBU_PMU_IRPT_PULSE_STATUS_SHIFT         0
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_STATUS_SMMU_VEUTBU_PMU_IRPT_PULSE_STATUS_MASK          0x00000001
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_STATUS_SMMU_VDECTBU_PMU_IRPT_PULSE_STATUS_SHIFT        1
#define M1SUB_SMMU_CTRL_INTR_PMU_M1TBU_ACPU_INT_STATUS_SMMU_VDECTBU_PMU_IRPT_PULSE_STATUS_MASK         0x00000002
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_RAW                         0x1110
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_RAW_SMMU_VEUTBU_RAS_IRPT_PULSE_RAW_SHIFT               0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_RAW_SMMU_VDECTBU_RAS_IRPT_PULSE_RAW_SHIFT              1
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_FORCE                       0x1114
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_FORCE_SMMU_VEUTBU_RAS_IRPT_PULSE_RAW_SHIFT             0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_FORCE_SMMU_VDECTBU_RAS_IRPT_PULSE_RAW_SHIFT            1
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_MASK                        0x1118
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_MASK_SMMU_VEUTBU_RAS_IRPT_PULSE_MASK_SHIFT             0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_MASK_SMMU_VEUTBU_RAS_IRPT_PULSE_MASK_MASK              0x00000001
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_MASK_SMMU_VDECTBU_RAS_IRPT_PULSE_MASK_SHIFT            1
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_MASK_SMMU_VDECTBU_RAS_IRPT_PULSE_MASK_MASK             0x00000002
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_STATUS                      0x111c
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_STATUS_SMMU_VEUTBU_RAS_IRPT_PULSE_STATUS_SHIFT         0
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_STATUS_SMMU_VEUTBU_RAS_IRPT_PULSE_STATUS_MASK          0x00000001
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_STATUS_SMMU_VDECTBU_RAS_IRPT_PULSE_STATUS_SHIFT        1
#define M1SUB_SMMU_CTRL_INTR_RAS_M1TBU_ACPU_INT_STATUS_SMMU_VDECTBU_RAS_IRPT_PULSE_STATUS_MASK         0x00000002
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_RAW                    0x2010
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_RAW_SMMU_TCU_S_GLOBAL_IRPT_PULSE_RAW_SHIFT        0
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_FORCE                  0x2014
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_FORCE_SMMU_TCU_S_GLOBAL_IRPT_PULSE_RAW_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_MASK                   0x2018
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_GLOBAL_IRPT_PULSE_MASK_SHIFT      0
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_GLOBAL_IRPT_PULSE_MASK_MASK       0x00000001
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_STATUS                 0x201c
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_GLOBAL_IRPT_PULSE_STATUS_SHIFT  0
#define M1SUB_SMMU_CTRL_INTR_S_GLOBAL_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_GLOBAL_IRPT_PULSE_STATUS_MASK   0x00000001
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_RAW                       0x2020
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_RAW_SMMU_TCU_S_CMD_IRPT_PULSE_RAW_SHIFT              0
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_FORCE                     0x2024
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_FORCE_SMMU_TCU_S_CMD_IRPT_PULSE_RAW_SHIFT            0
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_MASK                      0x2028
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_CMD_IRPT_PULSE_MASK_SHIFT            0
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_CMD_IRPT_PULSE_MASK_MASK             0x00000001
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_STATUS                    0x202c
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_CMD_IRPT_PULSE_STATUS_SHIFT        0
#define M1SUB_SMMU_CTRL_INTR_S_CMD_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_CMD_IRPT_PULSE_STATUS_MASK         0x00000001
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_RAW                     0x2030
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_RAW_SMMU_TCU_S_EVENT_IRPT_PULSE_RAW_SHIFT          0
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_FORCE                   0x2034
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_FORCE_SMMU_TCU_S_EVENT_IRPT_PULSE_RAW_SHIFT        0
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_MASK                    0x2038
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_EVENT_IRPT_PULSE_MASK_SHIFT        0
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_MASK_SMMU_TCU_S_EVENT_IRPT_PULSE_MASK_MASK         0x00000001
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_STATUS                  0x203c
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_EVENT_IRPT_PULSE_STATUS_SHIFT    0
#define M1SUB_SMMU_CTRL_INTR_S_EVENT_M1TCU_ACPU_INT_STATUS_SMMU_TCU_S_EVENT_IRPT_PULSE_STATUS_MASK     0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qactive_cg_thresh : 16;
        unsigned int sc_smmu_tcu_qreqn_cg_set      :  1;
        unsigned int sc_smmu_tcu_qch_cg_ctrl_en    :  1;
        unsigned int reserved_0                    : 14;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_qch_cg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qch_cg_state_nxt :  2;
        unsigned int sc_smmu_tcu_qch_cg_state     :  2;
        unsigned int sc_smmu_tcu_qctrl_clken_st   :  1;
        unsigned int sc_smmu_tcu_qactive_cg_st    :  1;
        unsigned int sc_smmu_tcu_qdeny_cg_st      :  1;
        unsigned int sc_smmu_tcu_qacceptn_cg_st   :  1;
        unsigned int sc_smmu_tcu_qreqn_cg_st      :  1;
        unsigned int reserved_0                   : 23;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_qch_cg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qreqn_pd :  1;
        unsigned int reserved_0           : 31;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_qch_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qactive_pd  :  1;
        unsigned int sc_smmu_tcu_qdeny_pd    :  1;
        unsigned int sc_smmu_tcu_qacceptn_pd :  1;
        unsigned int reserved_0              : 29;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_qch_pd_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_pmusnapshot_req :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_pmu_snap_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_pmusnapshot_ack :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_pmu_snap_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_partid :  4;
        unsigned int reserved_0         : 28;
    } reg;
} m1sub_smmu_ctrl_smmu_tcu_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_raw :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_raw :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_mask :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_status :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_raw :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_raw :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_mask :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_status :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_raw :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_global_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_raw :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_global_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_mask :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_global_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_status :  1;
        unsigned int reserved_0                           : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_global_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_raw :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_cmd_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_raw :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_cmd_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_mask :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_cmd_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_status :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_cmd_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_raw :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_event_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_raw :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_event_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_mask :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_event_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_status :  1;
        unsigned int reserved_0                          : 31;
    } reg;
} m1sub_smmu_ctrl_intr_ns_event_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_pmu_irpt_pulse_raw  :  1;
        unsigned int smmu_vdectbu_pmu_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tbu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_pmu_irpt_pulse_raw  :  1;
        unsigned int smmu_vdectbu_pmu_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tbu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_pmu_irpt_pulse_mask  :  1;
        unsigned int smmu_vdectbu_pmu_irpt_pulse_mask :  1;
        unsigned int reserved_0                       : 30;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tbu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_pmu_irpt_pulse_status  :  1;
        unsigned int smmu_vdectbu_pmu_irpt_pulse_status :  1;
        unsigned int reserved_0                         : 30;
    } reg;
} m1sub_smmu_ctrl_intr_pmu_m1tbu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_ras_irpt_pulse_raw  :  1;
        unsigned int smmu_vdectbu_ras_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tbu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_ras_irpt_pulse_raw  :  1;
        unsigned int smmu_vdectbu_ras_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tbu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_ras_irpt_pulse_mask  :  1;
        unsigned int smmu_vdectbu_ras_irpt_pulse_mask :  1;
        unsigned int reserved_0                       : 30;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tbu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_veutbu_ras_irpt_pulse_status  :  1;
        unsigned int smmu_vdectbu_ras_irpt_pulse_status :  1;
        unsigned int reserved_0                         : 30;
    } reg;
} m1sub_smmu_ctrl_intr_ras_m1tbu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_raw :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_global_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_raw :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_global_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_mask :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_global_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_status :  1;
        unsigned int reserved_0                          : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_global_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_raw :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_cmd_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_raw :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_cmd_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_mask :  1;
        unsigned int reserved_0                     : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_cmd_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_cmd_m1tcu_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_event_m1tcu_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_raw :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_event_m1tcu_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_mask :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_event_m1tcu_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_status :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} m1sub_smmu_ctrl_intr_s_event_m1tcu_acpu_int_status_t;

#endif
