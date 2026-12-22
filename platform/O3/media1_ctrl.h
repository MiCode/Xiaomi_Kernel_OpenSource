/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for media1_ctrl
 *
 */

#ifndef __MEDIA1_CTRL_REGIF_H__
#define __MEDIA1_CTRL_REGIF_H__

#define MEDIA1_CTRL_POWER_GROUP0                                    0x0000
#define MEDIA1_CTRL_POWER_GROUP0_SC_MEDIA1_SUBSYS_MTCMOS_EN_SHIFT                                  0
#define MEDIA1_CTRL_POWER_GROUP0_SC_MEDIA1_SUBSYS_MTCMOS_EN_MASK                                   0x00000001
#define MEDIA1_CTRL_POWER_STATUS0                                   0x0004
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART3_MTCMOS_ACK_SHIFT                                       0
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART3_MTCMOS_ACK_MASK                                        0x00000001
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART2_MTCMOS_ACK_SHIFT                                       1
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART2_MTCMOS_ACK_MASK                                        0x00000002
#define MEDIA1_CTRL_POWER_STATUS0_DPU_P1H0_MTCMOS_ACK_SHIFT                                        2
#define MEDIA1_CTRL_POWER_STATUS0_DPU_P1H0_MTCMOS_ACK_MASK                                         0x00000004
#define MEDIA1_CTRL_POWER_STATUS0_DPU_P1H1_MTCMOS_ACK_SHIFT                                        3
#define MEDIA1_CTRL_POWER_STATUS0_DPU_P1H1_MTCMOS_ACK_MASK                                         0x00000008
#define MEDIA1_CTRL_POWER_STATUS0_DISP_SUBSYS_MTCMOS_ACK_SHIFT                                     4
#define MEDIA1_CTRL_POWER_STATUS0_DISP_SUBSYS_MTCMOS_ACK_MASK                                      0x00000010
#define MEDIA1_CTRL_POWER_STATUS0_VEU_SUBSYS_MTCMOS_ACK_SHIFT                                      5
#define MEDIA1_CTRL_POWER_STATUS0_VEU_SUBSYS_MTCMOS_ACK_MASK                                       0x00000020
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_SUBSYS_MTCMOS_ACK_0_SHIFT                                   6
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_SUBSYS_MTCMOS_ACK_0_MASK                                    0x00000040
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_SUBSYS_MTCMOS_ACK_1_SHIFT                                   7
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_SUBSYS_MTCMOS_ACK_1_MASK                                    0x00000080
#define MEDIA1_CTRL_POWER_STATUS0_MEDIA1_SUBSYS_MTCMOS_ACK_SHIFT                                   8
#define MEDIA1_CTRL_POWER_STATUS0_MEDIA1_SUBSYS_MTCMOS_ACK_MASK                                    0x00000100
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_MTCMOS_ACK_PD_SHIFT                                         9
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_MTCMOS_ACK_PD_MASK                                          0x00000200
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_MTCMOS_ACK_PU_SHIFT                                         10
#define MEDIA1_CTRL_POWER_STATUS0_VDEC_MTCMOS_ACK_PU_MASK                                          0x00000400
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART1_MTCMOS_ACK_PD_SHIFT                                    11
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART1_MTCMOS_ACK_PD_MASK                                     0x00000800
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART1_MTCMOS_ACK_PU_SHIFT                                    12
#define MEDIA1_CTRL_POWER_STATUS0_DPU_PART1_MTCMOS_ACK_PU_MASK                                     0x00001000
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP0                               0x0020
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP0_SC_MEDIA1_TOP_MEM_SD_SHIFT                                   0
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP0_SC_MEDIA1_TOP_MEM_SD_MASK                                    0x00000001
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP0_SC_VDEC_CORE_MEM_SD_SEL_SHIFT                                1
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP0_SC_VDEC_CORE_MEM_SD_SEL_MASK                                 0x00000002
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2                               0x0028
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_P1H1_MEM_DS_SHIFT                                     0
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_P1H1_MEM_DS_MASK                                      0x0000003f
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_P1H0_MEM_DS_SHIFT                                     6
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_P1H0_MEM_DS_MASK                                      0x00000fc0
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_PART2_MEM_DS_SHIFT                                    12
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_PART2_MEM_DS_MASK                                     0x00001000
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_PART3_MEM_DS_SHIFT                                    13
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_DPU_PART3_MEM_DS_MASK                                     0x00002000
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_VEU_SUBSYS_MEM_DS_SHIFT                                   14
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP2_SC_VEU_SUBSYS_MEM_DS_MASK                                    0x00004000
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7                               0x003c
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_DISP_MEM_DS_SHIFT                                         0
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_DISP_MEM_DS_MASK                                          0x0000000f
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_CORE_MEM_DS_SHIFT                                    6
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_CORE_MEM_DS_MASK                                     0x000003c0
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_SUBSYS_MEM_DS_SHIFT                                  10
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_SUBSYS_MEM_DS_MASK                                   0x00000400
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_MEDIA1_TOP_MEM_DS_SHIFT                                   12
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_MEDIA1_TOP_MEM_DS_MASK                                    0x00001000
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_CORE_MEM_DS_SEL_SHIFT                                13
#define MEDIA1_CTRL_MEM_LPCTRL_GROUP7_SC_VDEC_CORE_MEM_DS_SEL_MASK                                 0x00002000
#define MEDIA1_CTRL_MEM_LPSTATUS0                                   0x0040
#define MEDIA1_CTRL_MEM_LPSTATUS0_MEDIA1_TOP_MEM_SD_ACK_SHIFT                                      0
#define MEDIA1_CTRL_MEM_LPSTATUS0_MEDIA1_TOP_MEM_SD_ACK_MASK                                       0x00000001
#define MEDIA1_CTRL_MEM_LPSTATUS1                                   0x0044
#define MEDIA1_CTRL_MEM_LPSTATUS1_VDEC_SUBSYS_MEM_DS_ACK_SHIFT                                     0
#define MEDIA1_CTRL_MEM_LPSTATUS1_VDEC_SUBSYS_MEM_DS_ACK_MASK                                      0x00000001
#define MEDIA1_CTRL_MEM_LPSTATUS1_VEU_SUBSYS_MEM_DS_ACK_SHIFT                                      1
#define MEDIA1_CTRL_MEM_LPSTATUS1_VEU_SUBSYS_MEM_DS_ACK_MASK                                       0x00000002
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_PART2_MEM_DS_ACK_SHIFT                                       2
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_PART2_MEM_DS_ACK_MASK                                        0x00000004
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_PART3_MEM_DS_ACK_SHIFT                                       3
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_PART3_MEM_DS_ACK_MASK                                        0x00000008
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_P1H1_MEM_DS_ACK_SHIFT                                        4
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_P1H1_MEM_DS_ACK_MASK                                         0x000003f0
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_P1H0_MEM_DS_ACK_SHIFT                                        10
#define MEDIA1_CTRL_MEM_LPSTATUS1_DPU_P1H0_MEM_DS_ACK_MASK                                         0x0000fc00
#define MEDIA1_CTRL_MEM_LPSTATUS1_DISP_SUBSYS_MEM_DS_ACK_SHIFT                                     16
#define MEDIA1_CTRL_MEM_LPSTATUS1_DISP_SUBSYS_MEM_DS_ACK_MASK                                      0x000f0000
#define MEDIA1_CTRL_MEM_LPSTATUS1_VDEC_CORE_MEM_DS_ACK_SHIFT                                       23
#define MEDIA1_CTRL_MEM_LPSTATUS1_VDEC_CORE_MEM_DS_ACK_MASK                                        0x07800000
#define MEDIA1_CTRL_MEM_LPSTATUS1_MEDIA1_TOP_MEM_DS_ACK_SHIFT                                      27
#define MEDIA1_CTRL_MEM_LPSTATUS1_MEDIA1_TOP_MEM_DS_ACK_MASK                                       0x08000000
#define MEDIA1_CTRL_GPC_DPU_PART1_PWRUP_SRC_SEL                     0x0048
#define MEDIA1_CTRL_GPC_DPU_PART1_PWRUP_SRC_SEL_GPC_DPU_PART1_PWRUP_SRC_SEL_SHIFT                  0
#define MEDIA1_CTRL_GPC_DPU_PART1_PWRUP_SRC_SEL_GPC_DPU_PART1_PWRUP_SRC_SEL_MASK                   0x00000001
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET                               0x0100
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_VEU_GPC_SHIFT                                         0
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_VDEC_GPC_SHIFT                                        1
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DISP_SUBSYS_GPC_SHIFT                                 2
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART1_GPC_SHIFT                                   3
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART2_GPC_SHIFT                                   4
#define MEDIA1_CTRL_GPC_CLK_GATE0_SET_GT_CLK_DPU_PART3_GPC_SHIFT                                   5
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR                               0x0104
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_VEU_GPC_SHIFT                                         0
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_VDEC_GPC_SHIFT                                        1
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_DISP_SUBSYS_GPC_SHIFT                                 2
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_DPU_PART1_GPC_SHIFT                                   3
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_DPU_PART2_GPC_SHIFT                                   4
#define MEDIA1_CTRL_GPC_CLK_GATE0_CLR_GT_CLK_DPU_PART3_GPC_SHIFT                                   5
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ                              0x0108
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_VEU_GPC_SHIFT                                        0
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_VEU_GPC_MASK                                         0x00000001
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_VDEC_GPC_SHIFT                                       1
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_VDEC_GPC_MASK                                        0x00000002
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DISP_SUBSYS_GPC_SHIFT                                2
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DISP_SUBSYS_GPC_MASK                                 0x00000004
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART1_GPC_SHIFT                                  3
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART1_GPC_MASK                                   0x00000008
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART2_GPC_SHIFT                                  4
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART2_GPC_MASK                                   0x00000010
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART3_GPC_SHIFT                                  5
#define MEDIA1_CTRL_GPC_CLK_GATE0_READ_GT_CLK_DPU_PART3_GPC_MASK                                   0x00000020
#define MEDIA1_CTRL_GPC_CLK_STATUS0                                 0x0110
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_VEU_GPC_SHIFT                                           0
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_VEU_GPC_MASK                                            0x00000001
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_VDEC_GPC_SHIFT                                          1
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_VDEC_GPC_MASK                                           0x00000002
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DISP_SUBSYS_GPC_SHIFT                                   2
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DISP_SUBSYS_GPC_MASK                                    0x00000004
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART1_GPC_SHIFT                                     3
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART1_GPC_MASK                                      0x00000008
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART2_GPC_SHIFT                                     4
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART2_GPC_MASK                                      0x00000010
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART3_GPC_SHIFT                                     5
#define MEDIA1_CTRL_GPC_CLK_STATUS0_ST_CLK_DPU_PART3_GPC_MASK                                      0x00000020
#define MEDIA1_CTRL_GPC_RESET_SET                                   0x0114
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_VEU_GPC_N_SHIFT                                           0
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_VDEC_GPC_N_SHIFT                                          1
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_DISP_SUBSYS_GPC_N_SHIFT                                   2
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_DPU_PART1_GPC_N_SHIFT                                     3
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_DPU_PART2_GPC_N_SHIFT                                     4
#define MEDIA1_CTRL_GPC_RESET_SET_IP_RST_DPU_PART3_GPC_N_SHIFT                                     5
#define MEDIA1_CTRL_GPC_RESET_CLR                                   0x0118
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_VEU_GPC_N_SHIFT                                           0
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_VDEC_GPC_N_SHIFT                                          1
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_DISP_SUBSYS_GPC_N_SHIFT                                   2
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_DPU_PART1_GPC_N_SHIFT                                     3
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_DPU_PART2_GPC_N_SHIFT                                     4
#define MEDIA1_CTRL_GPC_RESET_CLR_IP_RST_DPU_PART3_GPC_N_SHIFT                                     5
#define MEDIA1_CTRL_GPC_RESET_READ                                  0x011c
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_VEU_GPC_N_SHIFT                                          0
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_VEU_GPC_N_MASK                                           0x00000001
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_VDEC_GPC_N_SHIFT                                         1
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_VDEC_GPC_N_MASK                                          0x00000002
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DISP_SUBSYS_GPC_N_SHIFT                                  2
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DISP_SUBSYS_GPC_N_MASK                                   0x00000004
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART1_GPC_N_SHIFT                                    3
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART1_GPC_N_MASK                                     0x00000008
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART2_GPC_N_SHIFT                                    4
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART2_GPC_N_MASK                                     0x00000010
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART3_GPC_N_SHIFT                                    5
#define MEDIA1_CTRL_GPC_RESET_READ_IP_RST_DPU_PART3_GPC_N_MASK                                     0x00000020
#define MEDIA1_CTRL_GPC_CLK_DIV_GROUP                               0x0120
#define MEDIA1_CTRL_GPC_CLK_DIV_GROUP_DIV_CLK_MEDIA1_GPC_SHIFT                                     6
#define MEDIA1_CTRL_GPC_CLK_DIV_GROUP_DIV_CLK_MEDIA1_GPC_MASK                                      0x00000fc0
#define MEDIA1_CTRL_GPC_CLK_DIV_DONE                                0x0124
#define MEDIA1_CTRL_GPC_CLK_DIV_DONE_DIV_DONE_CLK_MEDIA1_GPC_SHIFT                                 0
#define MEDIA1_CTRL_GPC_CLK_DIV_DONE_DIV_DONE_CLK_MEDIA1_GPC_MASK                                  0x00000001
#define MEDIA1_CTRL_GPC_CLK_GATE1                                   0x0128
#define MEDIA1_CTRL_GPC_CLK_GATE1_SC_GT_CLK_MEDIA1_GPC_SHIFT                                       0
#define MEDIA1_CTRL_GPC_CLK_GATE1_SC_GT_CLK_MEDIA1_GPC_MASK                                        0x00000001
#define MEDIA1_CTRL_MEM_CTRL_BUS_LOW                                0x0300
#define MEDIA1_CTRL_MEM_CTRL_BUS_MID                                0x0304
#define MEDIA1_CTRL_MEM_CTRL_BUS_HIGH                               0x0308
#define MEDIA1_CTRL_MEM_MRB_ACK                                     0x0310
#define MEDIA1_CTRL_MEM_MRB_ACK_MRB_ACK_MEDIA1_SHIFT                                               0
#define MEDIA1_CTRL_MEM_MRB_ACK_MRB_ACK_MEDIA1_MASK                                                0x00000001
#define MEDIA1_CTRL_TESTPIN_SEL                                     0x0500
#define MEDIA1_CTRL_TESTPIN_SEL_TESTPIN_SEL_SHIFT                                                  0
#define MEDIA1_CTRL_TESTPIN_SEL_TESTPIN_SEL_MASK                                                   0x00000003
#define MEDIA1_CTRL_M1_BUS_IDLE                                     0x0600
#define MEDIA1_CTRL_M1_BUS_IDLE_M1_NOC_M1SS_IDLEACK_SHIFT                                          0
#define MEDIA1_CTRL_M1_BUS_IDLE_M1_NOC_M1SS_IDLEACK_MASK                                           0x00000001
#define MEDIA1_CTRL_M1_BUS_IDLE_M1_NOC_M1SS_IDLE_SHIFT                                             1
#define MEDIA1_CTRL_M1_BUS_IDLE_M1_NOC_M1SS_IDLE_MASK                                              0x00000002
#define MEDIA1_CTRL_M1_BUS_IDLE_MEDIA1_BUS_VEU_IDLE_SHIFT                                          3
#define MEDIA1_CTRL_M1_BUS_IDLE_MEDIA1_BUS_VEU_IDLE_MASK                                           0x00000008
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_CUB_PWR_SYS_REQ_TO_DPU_SHIFT                                  6
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_CUB_PWR_SYS_REQ_TO_DPU_MASK                                   0x00000040
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLEREQ_TO_DPU_SHIFT                                 7
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLEREQ_TO_DPU_MASK                                  0x00000080
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLEACK_SHIFT                                        8
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLEACK_MASK                                         0x00000100
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLE_SHIFT                                           9
#define MEDIA1_CTRL_M1_BUS_IDLE_DPU_NOC_DPUSS_IDLE_MASK                                            0x00000200
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_BUS_DPU_PART2_IDLE_SHIFT                                      11
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_BUS_DPU_PART2_IDLE_MASK                                       0x00000800
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_BUS_DPU_PART1_IDLE_SHIFT                                      13
#define MEDIA1_CTRL_M1_BUS_IDLE_DISP_BUS_DPU_PART1_IDLE_MASK                                       0x00002000
#define MEDIA1_CTRL_M1_BUS_IDLE_MEDIA1_BUS_VDEC_IDLE_SHIFT                                         19
#define MEDIA1_CTRL_M1_BUS_IDLE_MEDIA1_BUS_VDEC_IDLE_MASK                                          0x00080000
#define MEDIA1_CTRL_NOC_IDLE_REQ                                    0x0604
#define MEDIA1_CTRL_NOC_IDLE_REQ_M1_NOC_M1SS_IDLEREQ_SHIFT                                         0
#define MEDIA1_CTRL_NOC_IDLE_REQ_M1_NOC_M1SS_IDLEREQ_MASK                                          0x00000001
#define MEDIA1_CTRL_CUB_PWR_STATE                                   0x0608
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_MST_STS_1_SHIFT                                     0
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_MST_STS_1_MASK                                      0x00000001
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_MST_STS_0_SHIFT                                     1
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_MST_STS_0_MASK                                      0x00000002
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_SLV_STS_1_SHIFT                                     2
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_SLV_STS_1_MASK                                      0x00000004
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_SLV_STS_0_SHIFT                                     3
#define MEDIA1_CTRL_CUB_PWR_STATE_DISP_CUB_PWR_SLV_STS_0_MASK                                      0x00000008
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL                                0x1500
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_IN_DPU_BUS_GPC_SHIFT                                 0
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_IN_DPU_BUS_GPC_MASK                                  0x0000000f
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_OUT_DPU_BUS_GPC_SHIFT                                4
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_OUT_DPU_BUS_GPC_MASK                                 0x000000f0
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_OUT_DPU_BUS_GPC_UB_SHIFT                             8
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_OUT_DPU_BUS_GPC_UB_MASK                              0x0003ff00
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_BYPASS_DPU_BUS_GPC_SHIFT                             18
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DEBOUNCE_BYPASS_DPU_BUS_GPC_MASK                              0x00040000
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DPU_BUS_GPC_BYPASS_SHIFT                                      19
#define MEDIA1_CTRL_DPU_BUS_GPC_CTRL_DPU_BUS_GPC_BYPASS_MASK                                       0x00080000
#define MEDIA1_CTRL_M1_NS_FIRWALL_ADDR                              0x2000
#define MEDIA1_CTRL_M1_NS_FIRWALL_ERROR                             0x2004
#define MEDIA1_CTRL_M1_NS_FIRWALL_ERROR_NS_FW_ERROR_SHIFT                                          0
#define MEDIA1_CTRL_M1_NS_FIRWALL_ERROR_NS_FW_ERROR_MASK                                           0x00000001
#define MEDIA1_CTRL_M1_NS_FIRWALL_PMID                              0x2008
#define MEDIA1_CTRL_M1_NS_FIRWALL_PMID_NS_FW_FAIL_PMID_SHIFT                                       0
#define MEDIA1_CTRL_M1_NS_FIRWALL_PMID_NS_FW_FAIL_PMID_MASK                                        0x000000ff
#define MEDIA1_CTRL_M1_NS_FIRWALL_CLEAR                             0x200c
#define MEDIA1_CTRL_M1_NS_FIRWALL_CLEAR_NS_FW_CLEAR_SHIFT                                          0
#define MEDIA1_CTRL_UB_CHECKBIT                                     0x2010
#define MEDIA1_CTRL_UB_CHECKBIT_UB_CHECKBIT_SHIFT                                                  0
#define MEDIA1_CTRL_UB_CHECKBIT_UB_CHECKBIT_MASK                                                   0x0000ffff
#define MEDIA1_CTRL_DPU_DVFS_CHIP_PAD_SEL                           0x3000
#define MEDIA1_CTRL_DPU_DVFS_CHIP_PAD_SEL_CHIP_PAD_SEL_SHIFT                                       0
#define MEDIA1_CTRL_DPU_DVFS_CHIP_PAD_SEL_CHIP_PAD_SEL_MASK                                        0x00000001
#define MEDIA1_CTRL_VERSION_REG                                     0x3ffc

#define DISP_SUBSYS_GPC_BASE_0  0x11a8

#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_PU_REQ_POLL_DISP_SUBSYS_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_PU_REQ_POLL_DISP_SUBSYS_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_REQ_POLL_MSK_DISP_SUBSYS_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_REQ_POLL_MSK_DISP_SUBSYS_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_MSK_DISP_SUBSYS_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_MSK_DISP_SUBSYS_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_CLR_PU_DISP_SUBSYS_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_CLR_PU_DISP_SUBSYS_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_CLR_PU_DISP_SUBSYS_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_CLR_PU_DISP_SUBSYS_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU_DISP_SUBSYS_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_EN_DISP_SUBSYS_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_EN_DISP_SUBSYS_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_STAT_DEBUG_DISP_SUBSYS_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_STAT_DEBUG_DISP_SUBSYS_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_SOFT_CTRL_DISP_SUBSYS_GPC_SC_MEM_SD_MASK                   0x000000f0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_DISP_SUBSYS_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_DISP_SUBSYS_GPC_MEM_SD_PU_REQ_MASK          0x0000000f
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_DISP_SUBSYS_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_DISP_SUBSYS_GPC_MEM_SD_PD_REQ_MASK          0x0000000f
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL(base)              base + 0x38
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_DISP_SUBSYS_GPC_MEM_DS_PU_REQ_SHIFT        0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_DISP_SUBSYS_GPC_MEM_DS_PU_REQ_MASK         0x0000000f
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_DISP_SUBSYS_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_DISP_SUBSYS_GPC_MEM_DS_PD_REQ_MASK          0x0000000f
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_DISP_SUBSYS_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_DISP_SUBSYS_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_BYPASS_DISP_SUBSYS_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_GPC_MEM_DS_BYPASS_DISP_SUBSYS_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_DISP_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_DISP_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_DISP_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

#define DPU_PART1_GPC_BASE_0  0x1000

#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_PU_REQ_POLL_DPU_PART1_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_PU_REQ_POLL_DPU_PART1_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_REQ_POLL_MSK_DPU_PART1_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_REQ_POLL_MSK_DPU_PART1_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_MSK_DPU_PART1_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_MSK_DPU_PART1_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_CLR_PU_DPU_PART1_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_CLR_PU_DPU_PART1_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_CLR_PU_DPU_PART1_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_CLR_PU_DPU_PART1_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU_DPU_PART1_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_EN_DPU_PART1_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_EN_DPU_PART1_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_STAT_DEBUG_DPU_PART1_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_STAT_DEBUG_DPU_PART1_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_SOFT_CTRL_DPU_PART1_GPC_SC_MEM_SD_MASK                   0x0000fff0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART1_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART1_GPC_MEM_SD_PU_REQ_MASK          0x00000fff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART1_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART1_GPC_MEM_SD_PD_REQ_MASK          0x00000fff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PU_CTRL(base)               base + 0x38
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PU_CTRL_DPU_PART1_GPC_MEM_DS_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PU_CTRL_DPU_PART1_GPC_MEM_DS_PU_REQ_MASK          0x00000fff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART1_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART1_GPC_MEM_DS_PD_REQ_MASK          0x00000fff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART1_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART1_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_BYPASS_DPU_PART1_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_DPU_PART1_GPC_GPC_MEM_DS_BYPASS_DPU_PART1_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_DPU_PART1_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_DPU_PART1_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART1_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_DPU_PART1_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART1_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

#define VEU_SUBSYS_GPC_BASE_0  0x1258

#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_PU_REQ_POLL_VEU_SUBSYS_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_PU_REQ_POLL_VEU_SUBSYS_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_REQ_POLL_MSK_VEU_SUBSYS_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_REQ_POLL_MSK_VEU_SUBSYS_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_MSK_VEU_SUBSYS_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_MSK_VEU_SUBSYS_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_CLR_PU_VEU_SUBSYS_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_CLR_PU_VEU_SUBSYS_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_CLR_PU_VEU_SUBSYS_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_CLR_PU_VEU_SUBSYS_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU_VEU_SUBSYS_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_EN_VEU_SUBSYS_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_EN_VEU_SUBSYS_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_STAT_DEBUG_VEU_SUBSYS_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_STAT_DEBUG_VEU_SUBSYS_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_SOFT_CTRL_VEU_SUBSYS_GPC_SC_MEM_SD_MASK                   0x00000010
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_VEU_SUBSYS_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_VEU_SUBSYS_GPC_MEM_SD_PU_REQ_MASK          0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_VEU_SUBSYS_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_VEU_SUBSYS_GPC_MEM_SD_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL(base)              base + 0x38
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_VEU_SUBSYS_GPC_MEM_DS_PU_REQ_SHIFT        0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_VEU_SUBSYS_GPC_MEM_DS_PU_REQ_MASK         0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_VEU_SUBSYS_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_VEU_SUBSYS_GPC_MEM_DS_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_VEU_SUBSYS_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_VEU_SUBSYS_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_BYPASS_VEU_SUBSYS_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_GPC_MEM_DS_BYPASS_VEU_SUBSYS_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_VEU_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_VEU_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_VEU_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

#define DPU_PART3_GPC_BASE_0  0x1128

#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_PU_REQ_POLL_DPU_PART3_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_PU_REQ_POLL_DPU_PART3_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_REQ_POLL_MSK_DPU_PART3_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_REQ_POLL_MSK_DPU_PART3_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_MSK_DPU_PART3_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_MSK_DPU_PART3_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_CLR_PU_DPU_PART3_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_CLR_PU_DPU_PART3_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_CLR_PU_DPU_PART3_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_CLR_PU_DPU_PART3_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU_DPU_PART3_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_EN_DPU_PART3_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_EN_DPU_PART3_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_STAT_DEBUG_DPU_PART3_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_STAT_DEBUG_DPU_PART3_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_SOFT_CTRL_DPU_PART3_GPC_SC_MEM_SD_MASK                   0x00000010
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART3_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART3_GPC_MEM_SD_PU_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART3_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART3_GPC_MEM_SD_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC__MEM_DS_PU_CTRL(base)              base + 0x38
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC__MEM_DS_PU_CTRL_DPU_PART3_GPC_MEM_DS_PU_REQ_SHIFT        0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC__MEM_DS_PU_CTRL_DPU_PART3_GPC_MEM_DS_PU_REQ_MASK         0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART3_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART3_GPC_MEM_DS_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART3_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART3_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_BYPASS_DPU_PART3_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_DPU_PART3_GPC_GPC_MEM_DS_BYPASS_DPU_PART3_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_DPU_PART3_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_DPU_PART3_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART3_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_DPU_PART3_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART3_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

#define VDEC_SUBSYS_GPC_BASE_0  0x1324

#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_PU_REQ_POLL_VDEC_SUBSYS_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_PU_REQ_POLL_VDEC_SUBSYS_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_REQ_POLL_MSK_VDEC_SUBSYS_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_REQ_POLL_MSK_VDEC_SUBSYS_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_MSK_VDEC_SUBSYS_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_MSK_VDEC_SUBSYS_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_CLR_PU_VDEC_SUBSYS_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_CLR_PU_VDEC_SUBSYS_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_CLR_PU_VDEC_SUBSYS_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_CLR_PU_VDEC_SUBSYS_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU_VDEC_SUBSYS_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_EN_VDEC_SUBSYS_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_EN_VDEC_SUBSYS_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_STAT_DEBUG_VDEC_SUBSYS_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_STAT_DEBUG_VDEC_SUBSYS_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_SOFT_CTRL_VDEC_SUBSYS_GPC_SC_MEM_SD_MASK                   0x000001f0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_VDEC_SUBSYS_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PU_CTRL_VDEC_SUBSYS_GPC_MEM_SD_PU_REQ_MASK          0x0000001f
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_VDEC_SUBSYS_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_SD_PD_CTRL_VDEC_SUBSYS_GPC_MEM_SD_PD_REQ_MASK          0x0000001f
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL(base)              base + 0x38
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_VDEC_SUBSYS_GPC_MEM_DS_PU_REQ_SHIFT        0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC__MEM_DS_PU_CTRL_VDEC_SUBSYS_GPC_MEM_DS_PU_REQ_MASK         0x0000001f
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_VDEC_SUBSYS_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_PD_CTRL_VDEC_SUBSYS_GPC_MEM_DS_PD_REQ_MASK          0x0000001f
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_VDEC_SUBSYS_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_DS_WAIT_TIMEOUT_VDEC_SUBSYS_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_BYPASS_VDEC_SUBSYS_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_GPC_MEM_DS_BYPASS_VDEC_SUBSYS_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_VDEC_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_VDEC_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_VDEC_SUBSYS_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

#define DPU_PART2_GPC_BASE_0  0x1080

#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_PU_REQ_POLL(base)                  base + 0x00
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_PU_REQ_POLL_DPU_PART2_GPC_PU_REQ_POLL_SHIFT              0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_PU_REQ_POLL_DPU_PART2_GPC_PU_REQ_POLL_MASK               0x000000ff
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_REQ_POLL_MSK(base)                 base + 0x04
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_REQ_POLL_MSK_DPU_PART2_GPC_PU_REQ_POLL_MSK_SHIFT         0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_REQ_POLL_MSK_DPU_PART2_GPC_PU_REQ_POLL_MSK_MASK          0x000000ff
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_MSK(base)                         base + 0x08
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_MSK_DPU_PART2_GPC_INTR_MSK_SHIFT                        0
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_MSK_DPU_PART2_GPC_INTR_MSK_MASK                         0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_CLR_PU(base)                      base + 0x0c
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_CLR_PU_DPU_PART2_GPC_INTR_CLR_PU_GPC_SHIFT              0
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_CLR_PU_DPU_PART2_GPC_INTR_CLR_PU_GPC_MASK               0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_CLR_PU_DPU_PART2_GPC_INTR_CLR_PD_GPC_SHIFT              1
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_CLR_PU_DPU_PART2_GPC_INTR_CLR_PD_GPC_MASK               0x00000002
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU(base)                          base + 0x10
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_INTR_PU_GPC_SHIFT                      0
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_INTR_PU_GPC_MASK                       0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_INTR_PD_GPC_SHIFT                      1
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_INTR_PD_GPC_MASK                       0x00000002
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_GPC_PWR_ON_DONE_SHIFT                  2
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_GPC_PWR_ON_DONE_MASK                   0x00000004
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_GPC_PWR_OFF_DONE_SHIFT                 3
#define MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU_DPU_PART2_GPC_GPC_PWR_OFF_DONE_MASK                  0x00000008
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_STAT(base)                         base + 0x14
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_STAT1(base)                        base + 0x18
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_EN(base)                           base + 0x1c
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_EN_DPU_PART2_GPC_GPC_EN_SHIFT                            0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_EN_DPU_PART2_GPC_GPC_EN_MASK                             0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_CTRL0(base)                        base + 0x20
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_CTRL1(base)                        base + 0x24
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_STAT_DEBUG(base)                   base + 0x28
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_STAT_DEBUG_DPU_PART2_GPC_GPC_STATE_DEBUG_SHIFT           0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_STAT_DEBUG_DPU_PART2_GPC_GPC_STATE_DEBUG_MASK            0x00000003
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL(base)                    base + 0x2c
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MTCMOS_EN_SHIFT               0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MTCMOS_EN_MASK                0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_ISO_EN_SHIFT                  1
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_ISO_EN_MASK                   0x00000002
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MRB_REQ_SHIFT                 2
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MRB_REQ_MASK                  0x00000004
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_BUS_IDLE_REQ_SHIFT            3
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_BUS_IDLE_REQ_MASK             0x00000008
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MEM_SD_SHIFT                  4
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_SOFT_CTRL_DPU_PART2_GPC_SC_MEM_SD_MASK                   0x00000010
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PU_CTRL(base)               base + 0x30
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART2_GPC_MEM_SD_PU_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PU_CTRL_DPU_PART2_GPC_MEM_SD_PU_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PD_CTRL(base)               base + 0x34
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART2_GPC_MEM_SD_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_SD_PD_CTRL_DPU_PART2_GPC_MEM_SD_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC__MEM_DS_PU_CTRL(base)              base + 0x38
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC__MEM_DS_PU_CTRL_DPU_PART2_GPC_MEM_DS_PU_REQ_SHIFT        0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC__MEM_DS_PU_CTRL_DPU_PART2_GPC_MEM_DS_PU_REQ_MASK         0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_PD_CTRL(base)               base + 0x3c
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART2_GPC_MEM_DS_PD_REQ_SHIFT         0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_PD_CTRL_DPU_PART2_GPC_MEM_DS_PD_REQ_MASK          0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_DS_WAIT_TIMEOUT(base)              base + 0x40
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART2_GPC_DS_WAIT_TIMEOUT_SHIFT      0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_DS_WAIT_TIMEOUT_DPU_PART2_GPC_DS_WAIT_TIMEOUT_MASK       0x00007fff
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_BYPASS(base)                base + 0x44
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_BYPASS_DPU_PART2_GPC_MEM_DS_BYPASS_SHIFT          0
#define MEDIA1_CTRL_DPU_PART2_GPC_GPC_MEM_DS_BYPASS_DPU_PART2_GPC_MEM_DS_BYPASS_MASK           0x00000001
#define MEDIA1_CTRL_DPU_PART2_GPC_MTCMOS_ACK_PD_BYPASS(base)             base + 0x48
#define MEDIA1_CTRL_DPU_PART2_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART2_GPC_MTCMOS_ACK_PD_BYPASS_SHIFT 0
#define MEDIA1_CTRL_DPU_PART2_GPC_MTCMOS_ACK_PD_BYPASS_DPU_PART2_GPC_MTCMOS_ACK_PD_BYPASS_MASK  0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_media1_subsys_mtcmos_en :  1;
        unsigned int reserved_0                 : 15;
        unsigned int _bm_                       : 16;
    } reg;
} media1_ctrl_power_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_mtcmos_ack     :  1;
        unsigned int dpu_part2_mtcmos_ack     :  1;
        unsigned int dpu_p1h0_mtcmos_ack      :  1;
        unsigned int dpu_p1h1_mtcmos_ack      :  1;
        unsigned int disp_subsys_mtcmos_ack   :  1;
        unsigned int veu_subsys_mtcmos_ack    :  1;
        unsigned int vdec_subsys_mtcmos_ack_0 :  1;
        unsigned int vdec_subsys_mtcmos_ack_1 :  1;
        unsigned int media1_subsys_mtcmos_ack :  1;
        unsigned int vdec_mtcmos_ack_pd       :  1;
        unsigned int vdec_mtcmos_ack_pu       :  1;
        unsigned int dpu_part1_mtcmos_ack_pd  :  1;
        unsigned int dpu_part1_mtcmos_ack_pu  :  1;
        unsigned int reserved_0               : 19;
    } reg;
} media1_ctrl_power_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_media1_top_mem_sd    :  1;
        unsigned int sc_vdec_core_mem_sd_sel :  1;
        unsigned int reserved_0              : 14;
        unsigned int _bm_                    : 16;
    } reg;
} media1_ctrl_mem_lpctrl_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_dpu_p1h1_mem_ds   :  6;
        unsigned int sc_dpu_p1h0_mem_ds   :  6;
        unsigned int sc_dpu_part2_mem_ds  :  1;
        unsigned int sc_dpu_part3_mem_ds  :  1;
        unsigned int sc_veu_subsys_mem_ds :  1;
        unsigned int reserved_0           :  1;
        unsigned int _bm_                 : 16;
    } reg;
} media1_ctrl_mem_lpctrl_group2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_disp_mem_ds          :  4;
        unsigned int reserved_0              :  2;
        unsigned int sc_vdec_core_mem_ds     :  4;
        unsigned int sc_vdec_subsys_mem_ds   :  1;
        unsigned int reserved_1              :  1;
        unsigned int sc_media1_top_mem_ds    :  1;
        unsigned int sc_vdec_core_mem_ds_sel :  1;
        unsigned int reserved_2              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} media1_ctrl_mem_lpctrl_group7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media1_top_mem_sd_ack :  1;
        unsigned int reserved_0            : 31;
    } reg;
} media1_ctrl_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_mem_ds_ack :  1;
        unsigned int veu_subsys_mem_ds_ack  :  1;
        unsigned int dpu_part2_mem_ds_ack   :  1;
        unsigned int dpu_part3_mem_ds_ack   :  1;
        unsigned int dpu_p1h1_mem_ds_ack    :  6;
        unsigned int dpu_p1h0_mem_ds_ack    :  6;
        unsigned int disp_subsys_mem_ds_ack :  4;
        unsigned int reserved_0             :  3;
        unsigned int vdec_core_mem_ds_ack   :  4;
        unsigned int media1_top_mem_ds_ack  :  1;
        unsigned int reserved_1             :  4;
    } reg;
} media1_ctrl_mem_lpstatus1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpc_dpu_part1_pwrup_src_sel :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} media1_ctrl_gpc_dpu_part1_pwrup_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_gpc         :  1;
        unsigned int gt_clk_vdec_gpc        :  1;
        unsigned int gt_clk_disp_subsys_gpc :  1;
        unsigned int gt_clk_dpu_part1_gpc   :  1;
        unsigned int gt_clk_dpu_part2_gpc   :  1;
        unsigned int gt_clk_dpu_part3_gpc   :  1;
        unsigned int reserved_0             : 26;
    } reg;
} media1_ctrl_gpc_clk_gate0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_gpc         :  1;
        unsigned int gt_clk_vdec_gpc        :  1;
        unsigned int gt_clk_disp_subsys_gpc :  1;
        unsigned int gt_clk_dpu_part1_gpc   :  1;
        unsigned int gt_clk_dpu_part2_gpc   :  1;
        unsigned int gt_clk_dpu_part3_gpc   :  1;
        unsigned int reserved_0             : 26;
    } reg;
} media1_ctrl_gpc_clk_gate0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_veu_gpc         :  1;
        unsigned int gt_clk_vdec_gpc        :  1;
        unsigned int gt_clk_disp_subsys_gpc :  1;
        unsigned int gt_clk_dpu_part1_gpc   :  1;
        unsigned int gt_clk_dpu_part2_gpc   :  1;
        unsigned int gt_clk_dpu_part3_gpc   :  1;
        unsigned int reserved_0             : 26;
    } reg;
} media1_ctrl_gpc_clk_gate0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_veu_gpc         :  1;
        unsigned int st_clk_vdec_gpc        :  1;
        unsigned int st_clk_disp_subsys_gpc :  1;
        unsigned int st_clk_dpu_part1_gpc   :  1;
        unsigned int st_clk_dpu_part2_gpc   :  1;
        unsigned int st_clk_dpu_part3_gpc   :  1;
        unsigned int reserved_0             : 26;
    } reg;
} media1_ctrl_gpc_clk_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_veu_gpc_n         :  1;
        unsigned int ip_rst_vdec_gpc_n        :  1;
        unsigned int ip_rst_disp_subsys_gpc_n :  1;
        unsigned int ip_rst_dpu_part1_gpc_n   :  1;
        unsigned int ip_rst_dpu_part2_gpc_n   :  1;
        unsigned int ip_rst_dpu_part3_gpc_n   :  1;
        unsigned int reserved_0               : 26;
    } reg;
} media1_ctrl_gpc_reset_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_veu_gpc_n         :  1;
        unsigned int ip_rst_vdec_gpc_n        :  1;
        unsigned int ip_rst_disp_subsys_gpc_n :  1;
        unsigned int ip_rst_dpu_part1_gpc_n   :  1;
        unsigned int ip_rst_dpu_part2_gpc_n   :  1;
        unsigned int ip_rst_dpu_part3_gpc_n   :  1;
        unsigned int reserved_0               : 26;
    } reg;
} media1_ctrl_gpc_reset_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_veu_gpc_n         :  1;
        unsigned int ip_rst_vdec_gpc_n        :  1;
        unsigned int ip_rst_disp_subsys_gpc_n :  1;
        unsigned int ip_rst_dpu_part1_gpc_n   :  1;
        unsigned int ip_rst_dpu_part2_gpc_n   :  1;
        unsigned int ip_rst_dpu_part3_gpc_n   :  1;
        unsigned int reserved_0               : 26;
    } reg;
} media1_ctrl_gpc_reset_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  6;
        unsigned int div_clk_media1_gpc :  6;
        unsigned int reserved_1         :  4;
        unsigned int _bm_               : 16;
    } reg;
} media1_ctrl_gpc_clk_div_group_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_media1_gpc :  1;
        unsigned int reserved_0              : 31;
    } reg;
} media1_ctrl_gpc_clk_div_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_gt_clk_media1_gpc :  1;
        unsigned int reserved_0           : 15;
        unsigned int _bm_                 : 16;
    } reg;
} media1_ctrl_gpc_clk_gate1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media1_mem_ctrl_bus_low : 32;
    } reg;
} media1_ctrl_mem_ctrl_bus_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media1_mem_ctrl_bus_mid : 32;
    } reg;
} media1_ctrl_mem_ctrl_bus_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media1_mem_ctrl_bus_high : 32;
    } reg;
} media1_ctrl_mem_ctrl_bus_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrb_ack_media1 :  1;
        unsigned int reserved_0     : 31;
    } reg;
} media1_ctrl_mem_mrb_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_sel :  2;
        unsigned int reserved_0  : 30;
    } reg;
} media1_ctrl_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1_noc_m1ss_idleack          :  1;
        unsigned int m1_noc_m1ss_idle             :  1;
        unsigned int reserved_0                   :  1;
        unsigned int media1_bus_veu_idle          :  1;
        unsigned int reserved_1                   :  2;
        unsigned int disp_cub_pwr_sys_req_to_dpu  :  1;
        unsigned int dpu_noc_dpuss_idlereq_to_dpu :  1;
        unsigned int dpu_noc_dpuss_idleack        :  1;
        unsigned int dpu_noc_dpuss_idle           :  1;
        unsigned int reserved_2                   :  1;
        unsigned int disp_bus_dpu_part2_idle      :  1;
        unsigned int reserved_3                   :  1;
        unsigned int disp_bus_dpu_part1_idle      :  1;
        unsigned int reserved_4                   :  5;
        unsigned int media1_bus_vdec_idle         :  1;
        unsigned int reserved_5                   : 12;
    } reg;
} media1_ctrl_m1_bus_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1_noc_m1ss_idlereq :  1;
        unsigned int reserved_0          : 31;
    } reg;
} media1_ctrl_noc_idle_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_cub_pwr_mst_sts_1 :  1;
        unsigned int disp_cub_pwr_mst_sts_0 :  1;
        unsigned int disp_cub_pwr_slv_sts_1 :  1;
        unsigned int disp_cub_pwr_slv_sts_0 :  1;
        unsigned int reserved_0             : 28;
    } reg;
} media1_ctrl_cub_pwr_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_dpu_bus_gpc     :  4;
        unsigned int debounce_out_dpu_bus_gpc    :  4;
        unsigned int debounce_out_dpu_bus_gpc_ub : 10;
        unsigned int debounce_bypass_dpu_bus_gpc :  1;
        unsigned int dpu_bus_gpc_bypass          :  1;
        unsigned int reserved_0                  : 12;
    } reg;
} media1_ctrl_dpu_bus_gpc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_fail_paddr : 32;
    } reg;
} media1_ctrl_m1_ns_firwall_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_error :  1;
        unsigned int reserved_0  : 31;
    } reg;
} media1_ctrl_m1_ns_firwall_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_fail_pmid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_ctrl_m1_ns_firwall_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_clear :  1;
        unsigned int reserved_0  : 31;
    } reg;
} media1_ctrl_m1_ns_firwall_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_checkbit : 16;
        unsigned int reserved_0  : 16;
    } reg;
} media1_ctrl_ub_checkbit_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chip_pad_sel :  1;
        unsigned int reserved_0   : 31;
    } reg;
} media1_ctrl_dpu_dvfs_chip_pad_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} media1_ctrl_version_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_pu_req_poll :  8;
        unsigned int reserved_0                  :  8;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                      :  8;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_intr_msk :  1;
        unsigned int reserved_0               : 15;
        unsigned int _bm_                     : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_intr_clr_pu_gpc :  1;
        unsigned int disp_subsys_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                      : 14;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_intr_pu_gpc      :  1;
        unsigned int disp_subsys_gpc_intr_pd_gpc      :  1;
        unsigned int disp_subsys_gpc_gpc_pwr_on_done  :  1;
        unsigned int disp_subsys_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                       : 28;
    } reg;
} media1_ctrl_disp_subsys_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_en :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                      : 30;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_sc_mtcmos_en    :  1;
        unsigned int disp_subsys_gpc_sc_iso_en       :  1;
        unsigned int disp_subsys_gpc_sc_mrb_req      :  1;
        unsigned int disp_subsys_gpc_sc_bus_idle_req :  1;
        unsigned int disp_subsys_gpc_sc_mem_sd       :  4;
        unsigned int reserved_0                      :  8;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mem_sd_pu_req :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mem_sd_pd_req :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mem_ds_pu_req :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc__mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mem_ds_pd_req :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                      : 17;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} media1_ctrl_disp_subsys_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_subsys_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                           : 31;
    } reg;
} media1_ctrl_disp_subsys_gpc_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_pu_req_poll :  8;
        unsigned int reserved_0                :  8;
        unsigned int _bm_                      : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                    :  8;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_intr_msk :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_intr_clr_pu_gpc :  1;
        unsigned int dpu_part1_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                    : 14;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_intr_pu_gpc      :  1;
        unsigned int dpu_part1_gpc_intr_pd_gpc      :  1;
        unsigned int dpu_part1_gpc_gpc_pwr_on_done  :  1;
        unsigned int dpu_part1_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                     : 28;
    } reg;
} media1_ctrl_dpu_part1_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_en :  1;
        unsigned int reserved_0           : 15;
        unsigned int _bm_                 : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                    : 30;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_sc_mtcmos_en    :  1;
        unsigned int dpu_part1_gpc_sc_iso_en       :  1;
        unsigned int dpu_part1_gpc_sc_mrb_req      :  1;
        unsigned int dpu_part1_gpc_sc_bus_idle_req :  1;
        unsigned int dpu_part1_gpc_sc_mem_sd       : 12;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mem_sd_pu_req : 12;
        unsigned int reserved_0                  :  4;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mem_sd_pd_req : 12;
        unsigned int reserved_0                  :  4;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mem_ds_pu_req : 12;
        unsigned int reserved_0                  :  4;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mem_ds_pd_req : 12;
        unsigned int reserved_0                  :  4;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                    : 17;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} media1_ctrl_dpu_part1_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part1_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} media1_ctrl_dpu_part1_gpc_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_pu_req_poll :  8;
        unsigned int reserved_0                 :  8;
        unsigned int _bm_                       : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                     :  8;
        unsigned int _bm_                           : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_intr_msk :  1;
        unsigned int reserved_0              : 15;
        unsigned int _bm_                    : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_intr_clr_pu_gpc :  1;
        unsigned int veu_subsys_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                     : 14;
        unsigned int _bm_                           : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_intr_pu_gpc      :  1;
        unsigned int veu_subsys_gpc_intr_pd_gpc      :  1;
        unsigned int veu_subsys_gpc_gpc_pwr_on_done  :  1;
        unsigned int veu_subsys_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                      : 28;
    } reg;
} media1_ctrl_veu_subsys_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_en :  1;
        unsigned int reserved_0            : 15;
        unsigned int _bm_                  : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                     : 30;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_sc_mtcmos_en    :  1;
        unsigned int veu_subsys_gpc_sc_iso_en       :  1;
        unsigned int veu_subsys_gpc_sc_mrb_req      :  1;
        unsigned int veu_subsys_gpc_sc_bus_idle_req :  1;
        unsigned int veu_subsys_gpc_sc_mem_sd       :  1;
        unsigned int reserved_0                     : 11;
        unsigned int _bm_                           : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mem_sd_pu_req :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mem_sd_pd_req :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mem_ds_pu_req :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc__mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mem_ds_pd_req :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                     : 17;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} media1_ctrl_veu_subsys_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_subsys_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                          : 31;
    } reg;
} media1_ctrl_veu_subsys_gpc_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_pu_req_poll :  8;
        unsigned int reserved_0                :  8;
        unsigned int _bm_                      : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                    :  8;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_intr_msk :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_intr_clr_pu_gpc :  1;
        unsigned int dpu_part3_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                    : 14;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_intr_pu_gpc      :  1;
        unsigned int dpu_part3_gpc_intr_pd_gpc      :  1;
        unsigned int dpu_part3_gpc_gpc_pwr_on_done  :  1;
        unsigned int dpu_part3_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                     : 28;
    } reg;
} media1_ctrl_dpu_part3_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_en :  1;
        unsigned int reserved_0           : 15;
        unsigned int _bm_                 : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                    : 30;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_sc_mtcmos_en    :  1;
        unsigned int dpu_part3_gpc_sc_iso_en       :  1;
        unsigned int dpu_part3_gpc_sc_mrb_req      :  1;
        unsigned int dpu_part3_gpc_sc_bus_idle_req :  1;
        unsigned int dpu_part3_gpc_sc_mem_sd       :  1;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mem_sd_pu_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mem_sd_pd_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mem_ds_pu_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc__mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mem_ds_pd_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                    : 17;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} media1_ctrl_dpu_part3_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part3_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} media1_ctrl_dpu_part3_gpc_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_pu_req_poll :  8;
        unsigned int reserved_0                  :  8;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                      :  8;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_intr_msk :  1;
        unsigned int reserved_0               : 15;
        unsigned int _bm_                     : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_intr_clr_pu_gpc :  1;
        unsigned int vdec_subsys_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                      : 14;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_intr_pu_gpc      :  1;
        unsigned int vdec_subsys_gpc_intr_pd_gpc      :  1;
        unsigned int vdec_subsys_gpc_gpc_pwr_on_done  :  1;
        unsigned int vdec_subsys_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                       : 28;
    } reg;
} media1_ctrl_vdec_subsys_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_en :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                      : 30;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_sc_mtcmos_en    :  1;
        unsigned int vdec_subsys_gpc_sc_iso_en       :  1;
        unsigned int vdec_subsys_gpc_sc_mrb_req      :  1;
        unsigned int vdec_subsys_gpc_sc_bus_idle_req :  1;
        unsigned int vdec_subsys_gpc_sc_mem_sd       :  5;
        unsigned int reserved_0                      :  7;
        unsigned int _bm_                            : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mem_sd_pu_req :  5;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mem_sd_pd_req :  5;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mem_ds_pu_req :  5;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc__mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mem_ds_pd_req :  5;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                      : 17;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} media1_ctrl_vdec_subsys_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_subsys_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                           : 31;
    } reg;
} media1_ctrl_vdec_subsys_gpc_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_pu_req_poll :  8;
        unsigned int reserved_0                :  8;
        unsigned int _bm_                      : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_pu_req_poll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_pu_req_poll_msk :  8;
        unsigned int reserved_0                    :  8;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_intr_msk :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_intr_clr_pu_gpc :  1;
        unsigned int dpu_part2_gpc_intr_clr_pd_gpc :  1;
        unsigned int reserved_0                    : 14;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_intr_pu_gpc      :  1;
        unsigned int dpu_part2_gpc_intr_pd_gpc      :  1;
        unsigned int dpu_part2_gpc_gpc_pwr_on_done  :  1;
        unsigned int dpu_part2_gpc_gpc_pwr_off_done :  1;
        unsigned int reserved_0                     : 28;
    } reg;
} media1_ctrl_dpu_part2_gpc_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_stat : 32;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_stat1 : 32;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_en :  1;
        unsigned int reserved_0           : 15;
        unsigned int _bm_                 : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_ctrl0 : 32;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_ctrl1 : 32;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_gpc_state_debug :  2;
        unsigned int reserved_0                    : 30;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_sc_mtcmos_en    :  1;
        unsigned int dpu_part2_gpc_sc_iso_en       :  1;
        unsigned int dpu_part2_gpc_sc_mrb_req      :  1;
        unsigned int dpu_part2_gpc_sc_bus_idle_req :  1;
        unsigned int dpu_part2_gpc_sc_mem_sd       :  1;
        unsigned int reserved_0                    : 11;
        unsigned int _bm_                          : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mem_sd_pu_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_mem_sd_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mem_sd_pd_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_mem_sd_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mem_ds_pu_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc__mem_ds_pu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mem_ds_pd_req :  1;
        unsigned int reserved_0                  : 15;
        unsigned int _bm_                        : 16;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_mem_ds_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_ds_wait_timeout : 15;
        unsigned int reserved_0                    : 17;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_ds_wait_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mem_ds_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} media1_ctrl_dpu_part2_gpc_gpc_mem_ds_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_part2_gpc_mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0                         : 31;
    } reg;
} media1_ctrl_dpu_part2_gpc_mtcmos_ack_pd_bypass_t;

#endif
