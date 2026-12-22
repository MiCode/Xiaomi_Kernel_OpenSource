/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pdvfs
 *
 */

#ifndef __PDVFS_REGIF_H__
#define __PDVFS_REGIF_H__

#define PDVFS_INTR_DVFS_DONE_INT_RAW                 0x0004
#define PDVFS_INTR_DVFS_DONE_INT_RAW_DONE_RAW_SHIFT                                     0
#define PDVFS_INTR_DVFS_DONE_INT_FORCE               0x0008
#define PDVFS_INTR_DVFS_DONE_INT_FORCE_DONE_RAW_SHIFT                                   0
#define PDVFS_INTR_DVFS_DONE_INT_MASK                0x000c
#define PDVFS_INTR_DVFS_DONE_INT_MASK_DONE_MASK_SHIFT                                   0
#define PDVFS_INTR_DVFS_DONE_INT_MASK_DONE_MASK_MASK                                    0x00000001
#define PDVFS_INTR_DVFS_DONE_INT_STATUS              0x0010
#define PDVFS_INTR_DVFS_DONE_INT_STATUS_DONE_STATUS_SHIFT                               0
#define PDVFS_INTR_DVFS_DONE_INT_STATUS_DONE_STATUS_MASK                                0x00000001
#define PDVFS_INTR_TIMEOUT_INT_RAW                   0x0014
#define PDVFS_INTR_TIMEOUT_INT_RAW_PLL0_TIMEOUT_IND_RAW_SHIFT                           0
#define PDVFS_INTR_TIMEOUT_INT_RAW_PLL1_TIMEOUT_IND_RAW_SHIFT                           1
#define PDVFS_INTR_TIMEOUT_INT_RAW_VOLT0_PRE_TIMEOUT_FLAG_RAW_SHIFT                     2
#define PDVFS_INTR_TIMEOUT_INT_RAW_VOLT0_POST_TIMEOUT_FLAG_RAW_SHIFT                    3
#define PDVFS_INTR_TIMEOUT_INT_RAW_VOLT1_PRE_TIMEOUT_FLAG_RAW_SHIFT                     4
#define PDVFS_INTR_TIMEOUT_INT_RAW_VOLT1_POST_TIMEOUT_FLAG_RAW_SHIFT                    5
#define PDVFS_INTR_TIMEOUT_INT_RAW_INTR_DVS_TIMEOUT0_PULSE_RAW_SHIFT                    6
#define PDVFS_INTR_TIMEOUT_INT_RAW_INTR_DVS_TIMEOUT1_PULSE_RAW_SHIFT                    7
#define PDVFS_INTR_TIMEOUT_INT_RAW_INTR_DVS_TIMEOUT2_PULSE_RAW_SHIFT                    8
#define PDVFS_INTR_TIMEOUT_INT_FORCE                 0x0018
#define PDVFS_INTR_TIMEOUT_INT_FORCE_PLL0_TIMEOUT_IND_RAW_SHIFT                         0
#define PDVFS_INTR_TIMEOUT_INT_FORCE_PLL1_TIMEOUT_IND_RAW_SHIFT                         1
#define PDVFS_INTR_TIMEOUT_INT_FORCE_VOLT0_PRE_TIMEOUT_FLAG_RAW_SHIFT                   2
#define PDVFS_INTR_TIMEOUT_INT_FORCE_VOLT0_POST_TIMEOUT_FLAG_RAW_SHIFT                  3
#define PDVFS_INTR_TIMEOUT_INT_FORCE_VOLT1_PRE_TIMEOUT_FLAG_RAW_SHIFT                   4
#define PDVFS_INTR_TIMEOUT_INT_FORCE_VOLT1_POST_TIMEOUT_FLAG_RAW_SHIFT                  5
#define PDVFS_INTR_TIMEOUT_INT_FORCE_INTR_DVS_TIMEOUT0_PULSE_RAW_SHIFT                  6
#define PDVFS_INTR_TIMEOUT_INT_FORCE_INTR_DVS_TIMEOUT1_PULSE_RAW_SHIFT                  7
#define PDVFS_INTR_TIMEOUT_INT_FORCE_INTR_DVS_TIMEOUT2_PULSE_RAW_SHIFT                  8
#define PDVFS_INTR_TIMEOUT_INT_MASK                  0x001c
#define PDVFS_INTR_TIMEOUT_INT_MASK_PLL0_TIMEOUT_IND_MASK_SHIFT                         0
#define PDVFS_INTR_TIMEOUT_INT_MASK_PLL0_TIMEOUT_IND_MASK_MASK                          0x00000001
#define PDVFS_INTR_TIMEOUT_INT_MASK_PLL1_TIMEOUT_IND_MASK_SHIFT                         1
#define PDVFS_INTR_TIMEOUT_INT_MASK_PLL1_TIMEOUT_IND_MASK_MASK                          0x00000002
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT0_PRE_TIMEOUT_FLAG_MASK_SHIFT                   2
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT0_PRE_TIMEOUT_FLAG_MASK_MASK                    0x00000004
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT0_POST_TIMEOUT_FLAG_MASK_SHIFT                  3
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT0_POST_TIMEOUT_FLAG_MASK_MASK                   0x00000008
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT1_PRE_TIMEOUT_FLAG_MASK_SHIFT                   4
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT1_PRE_TIMEOUT_FLAG_MASK_MASK                    0x00000010
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT1_POST_TIMEOUT_FLAG_MASK_SHIFT                  5
#define PDVFS_INTR_TIMEOUT_INT_MASK_VOLT1_POST_TIMEOUT_FLAG_MASK_MASK                   0x00000020
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT0_PULSE_MASK_SHIFT                  6
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT0_PULSE_MASK_MASK                   0x00000040
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT1_PULSE_MASK_SHIFT                  7
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT1_PULSE_MASK_MASK                   0x00000080
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT2_PULSE_MASK_SHIFT                  8
#define PDVFS_INTR_TIMEOUT_INT_MASK_INTR_DVS_TIMEOUT2_PULSE_MASK_MASK                   0x00000100
#define PDVFS_INTR_TIMEOUT_INT_STATUS                0x0020
#define PDVFS_INTR_TIMEOUT_INT_STATUS_PLL0_TIMEOUT_IND_STATUS_SHIFT                     0
#define PDVFS_INTR_TIMEOUT_INT_STATUS_PLL0_TIMEOUT_IND_STATUS_MASK                      0x00000001
#define PDVFS_INTR_TIMEOUT_INT_STATUS_PLL1_TIMEOUT_IND_STATUS_SHIFT                     1
#define PDVFS_INTR_TIMEOUT_INT_STATUS_PLL1_TIMEOUT_IND_STATUS_MASK                      0x00000002
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT0_PRE_TIMEOUT_FLAG_STATUS_SHIFT               2
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT0_PRE_TIMEOUT_FLAG_STATUS_MASK                0x00000004
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT0_POST_TIMEOUT_FLAG_STATUS_SHIFT              3
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT0_POST_TIMEOUT_FLAG_STATUS_MASK               0x00000008
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT1_PRE_TIMEOUT_FLAG_STATUS_SHIFT               4
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT1_PRE_TIMEOUT_FLAG_STATUS_MASK                0x00000010
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT1_POST_TIMEOUT_FLAG_STATUS_SHIFT              5
#define PDVFS_INTR_TIMEOUT_INT_STATUS_VOLT1_POST_TIMEOUT_FLAG_STATUS_MASK               0x00000020
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT0_PULSE_STATUS_SHIFT              6
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT0_PULSE_STATUS_MASK               0x00000040
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT1_PULSE_STATUS_SHIFT              7
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT1_PULSE_STATUS_MASK               0x00000080
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT2_PULSE_STATUS_SHIFT              8
#define PDVFS_INTR_TIMEOUT_INT_STATUS_INTR_DVS_TIMEOUT2_PULSE_STATUS_MASK               0x00000100
#define PDVFS_PLL_SCALE_STATE_RPT                    0x0024
#define PDVFS_PLL_SCALE_STATE_RPT_PLL0_SCALE_CUR_STATE_SHIFT                            0
#define PDVFS_PLL_SCALE_STATE_RPT_PLL0_SCALE_CUR_STATE_MASK                             0x00000007
#define PDVFS_PLL_SCALE_STATE_RPT_PLL0_SCALE_NXT_STATE_SHIFT                            3
#define PDVFS_PLL_SCALE_STATE_RPT_PLL0_SCALE_NXT_STATE_MASK                             0x00000038
#define PDVFS_PLL_SCALE_STATE_RPT_PLL1_SCALE_CUR_STATE_SHIFT                            6
#define PDVFS_PLL_SCALE_STATE_RPT_PLL1_SCALE_CUR_STATE_MASK                             0x000001c0
#define PDVFS_PLL_SCALE_STATE_RPT_PLL1_SCALE_NXT_STATE_SHIFT                            9
#define PDVFS_PLL_SCALE_STATE_RPT_PLL1_SCALE_NXT_STATE_MASK                             0x00000e00
#define PDVFS_MAIN_FSM_STATE_RPT                     0x0028
#define PDVFS_MAIN_FSM_STATE_RPT_MAIN_FSM_CUR_STATE_SHIFT                               0
#define PDVFS_MAIN_FSM_STATE_RPT_MAIN_FSM_CUR_STATE_MASK                                0x0000001f
#define PDVFS_MAIN_FSM_STATE_RPT_MAIN_FSM_NXT_STATE_SHIFT                               5
#define PDVFS_MAIN_FSM_STATE_RPT_MAIN_FSM_NXT_STATE_MASK                                0x000003e0
#define PDVFS_MAIN_FSM_STATE_RPT_FETCH_CNT_SHIFT                                        10
#define PDVFS_MAIN_FSM_STATE_RPT_FETCH_CNT_MASK                                         0x0000fc00
#define PDVFS_VOLT_SCALE_STATE_RPT                   0x002c
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT0_CUR_SCALE_STAE_SHIFT                           0
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT0_CUR_SCALE_STAE_MASK                            0x000000ff
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT0_NXT_SCALE_STAE_SHIFT                           8
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT0_NXT_SCALE_STAE_MASK                            0x0000ff00
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT1_CUR_SCALE_STAE_SHIFT                           16
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT1_CUR_SCALE_STAE_MASK                            0x00ff0000
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT1_NXT_SCALE_STAE_SHIFT                           24
#define PDVFS_VOLT_SCALE_STATE_RPT_VOLT1_NXT_SCALE_STAE_MASK                            0xff000000
#define PDVFS_VOLT_FSM_STATE_RPT                     0x0030
#define PDVFS_VOLT_FSM_STATE_RPT_NORMAL_CUR_DVS_STATE_SHIFT                             0
#define PDVFS_VOLT_FSM_STATE_RPT_NORMAL_CUR_DVS_STATE_MASK                              0x0000000f
#define PDVFS_VOLT_FSM_STATE_RPT_NORMAL_NXT_DVS_STATE_SHIFT                             4
#define PDVFS_VOLT_FSM_STATE_RPT_NORMAL_NXT_DVS_STATE_MASK                              0x000000f0
#define PDVFS_VOLT_FSM_STATE_RPT_VOLT_LINK_SCALE_STATE_SHIFT                            8
#define PDVFS_VOLT_FSM_STATE_RPT_VOLT_LINK_SCALE_STATE_MASK                             0x00001f00
#define PDVFS_VOLT_FSM_STATE_RPT_VOLT_LINK_NEXT_STATE_SHIFT                             13
#define PDVFS_VOLT_FSM_STATE_RPT_VOLT_LINK_NEXT_STATE_MASK                              0x0003e000
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_RAW           0x0040
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_RAW_QUEUE_STS_TRIG0_MODE2_RAW_SHIFT              0
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_FORCE         0x0044
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_FORCE_QUEUE_STS_TRIG0_MODE2_RAW_SHIFT            0
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_MASK          0x0048
#define PDVFS_INTR_SOFT_HELP_MODE2_INT_STATUS        0x004c
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_RAW         0x0050
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_RAW_QUEUE_STS_TRIG0_RAW_SHIFT                  0
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_FORCE       0x0054
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_FORCE_QUEUE_STS_TRIG0_RAW_SHIFT                0
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_MASK        0x0058
#define PDVFS_INTR_SOFT_HELP_MODE1_0_INT_STATUS      0x005c
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_RAW         0x0060
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_RAW_QUEUE_STS_TRIG1_RAW_SHIFT                  0
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_FORCE       0x0064
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_FORCE_QUEUE_STS_TRIG1_RAW_SHIFT                0
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_MASK        0x0068
#define PDVFS_INTR_SOFT_HELP_MODE1_1_INT_STATUS      0x006c
#define PDVFS_INTR_ERROR_INT_MASK                    0x0070
#define PDVFS_INTR_ERROR_INT_MASK_INTR_TIMEOUT_IN_MASK_SHIFT                            0
#define PDVFS_INTR_ERROR_INT_MASK_INTR_TIMEOUT_IN_MASK_MASK                             0x00000001
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE1_0_IN_MASK_SHIFT                  1
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE1_0_IN_MASK_MASK                   0x00000002
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE1_1_IN_MASK_SHIFT                  2
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE1_1_IN_MASK_MASK                   0x00000004
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE2_IN_MASK_SHIFT                    3
#define PDVFS_INTR_ERROR_INT_MASK_INTR_SOFT_HELP_MODE2_IN_MASK_MASK                     0x00000008
#define PDVFS_INTR_ERROR_INT_MASK_INTR_VDCS_TIMEOUT_IN_MASK_SHIFT                       5
#define PDVFS_INTR_ERROR_INT_MASK_INTR_VDCS_TIMEOUT_IN_MASK_MASK                        0x00000020
#define PDVFS_INTR_ERROR_INT_STATUS                  0x0074
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_TIMEOUT_IN_STATUS_SHIFT                        0
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_TIMEOUT_IN_STATUS_MASK                         0x00000001
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE1_0_IN_STATUS_SHIFT              1
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE1_0_IN_STATUS_MASK               0x00000002
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE1_1_IN_STATUS_SHIFT              2
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE1_1_IN_STATUS_MASK               0x00000004
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE2_IN_STATUS_SHIFT                3
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_SOFT_HELP_MODE2_IN_STATUS_MASK                 0x00000008
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_VDCS_TIMEOUT_IN_STATUS_SHIFT                   5
#define PDVFS_INTR_ERROR_INT_STATUS_INTR_VDCS_TIMEOUT_IN_STATUS_MASK                    0x00000020
#define PDVFS_AFTC_REQ_RPT                           0x0080
#define PDVFS_AFTC_REQ_RPT_AFTC_REQ_INVALID_CUR_NUM_SHIFT                               0
#define PDVFS_AFTC_REQ_RPT_AFTC_REQ_INVALID_CUR_NUM_MASK                                0x0000001f
#define PDVFS_AFTC_REQ_RPT_AFTC_REQ_INVALID_REQ_NUM_SHIFT                               5
#define PDVFS_AFTC_REQ_RPT_AFTC_REQ_INVALID_REQ_NUM_MASK                                0x000003e0
#define PDVFS_VDCS_CTRL_FSM_STATE                    0x0084
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PRE_CUR_STATE_SHIFT                              0
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PRE_CUR_STATE_MASK                               0x00000007
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PRE_NXT_STATE_SHIFT                              3
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PRE_NXT_STATE_MASK                               0x00000038
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_POST_CUR_STATE_SHIFT                             6
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_POST_CUR_STATE_MASK                              0x000001c0
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_POST_NXT_STATE_SHIFT                             9
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_POST_NXT_STATE_MASK                              0x00000e00
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL0_CUR_STATE_SHIFT                             12
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL0_CUR_STATE_MASK                              0x00003000
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL0_NXT_STATE_SHIFT                             14
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL0_NXT_STATE_MASK                              0x0000c000
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL1_CUR_STATE_SHIFT                             16
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL1_CUR_STATE_MASK                              0x00030000
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL1_NXT_STATE_SHIFT                             18
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_PLL1_NXT_STATE_MASK                              0x000c0000
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_EXIT_CUR_STATE_SHIFT                             20
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_EXIT_CUR_STATE_MASK                              0x00300000
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_EXIT_NXT_STATE_SHIFT                             22
#define PDVFS_VDCS_CTRL_FSM_STATE_VDCS_EXIT_NXT_STATE_MASK                              0x00c00000
#define PDVFS_INTF_VOLT0_RPT                         0x0088
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_DATA_SHIFT                                      0
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_DATA_MASK                                       0x000000ff
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_DVLD_SHIFT                                      8
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_DVLD_MASK                                       0x00000100
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_PRE_ACK_SHIFT                                   9
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_PRE_ACK_MASK                                    0x00000200
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_POST_ACK_SHIFT                                  10
#define PDVFS_INTF_VOLT0_RPT_INTF_VOLT0_POST_ACK_MASK                                   0x00000400
#define PDVFS_INTF_VOLT0_RPT_INTF_INTR_DVS_TIMEOUT0_SHIFT                               11
#define PDVFS_INTF_VOLT0_RPT_INTF_INTR_DVS_TIMEOUT0_MASK                                0x00000800
#define PDVFS_INTF_VOLT1_RPT                         0x008c
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_DATA_SHIFT                                      0
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_DATA_MASK                                       0x000000ff
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_DVLD_SHIFT                                      8
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_DVLD_MASK                                       0x00000100
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_PRE_ACK_SHIFT                                   9
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_PRE_ACK_MASK                                    0x00000200
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_POST_ACK_SHIFT                                  10
#define PDVFS_INTF_VOLT1_RPT_INTF_VOLT1_POST_ACK_MASK                                   0x00000400
#define PDVFS_INTF_VOLT1_RPT_INTF_INTR_DVS_TIMEOUT1_SHIFT                               11
#define PDVFS_INTF_VOLT1_RPT_INTF_INTR_DVS_TIMEOUT1_MASK                                0x00000800
#define PDVFS_INTF_VOLT2_RPT                         0x0090
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_DATA_SHIFT                                      0
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_DATA_MASK                                       0x000000ff
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_DVLD_SHIFT                                      8
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_DVLD_MASK                                       0x00000100
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_POST_ACK_SHIFT                                  9
#define PDVFS_INTF_VOLT2_RPT_INTF_VOLT2_POST_ACK_MASK                                   0x00000200
#define PDVFS_INTF_VOLT2_RPT_INTF_INTR_DVS_TIMEOUT2_SHIFT                               10
#define PDVFS_INTF_VOLT2_RPT_INTF_INTR_DVS_TIMEOUT2_MASK                                0x00000400
#define PDVFS_INTF_VDCS0_RPT                         0x0094
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_CTRL_SHIFT                                      0
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_CTRL_MASK                                       0x0000ffff
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_DIG_RST_N_SHIFT                                 16
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_DIG_RST_N_MASK                                  0x00010000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_RST_N_SHIFT                                     17
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_RST_N_MASK                                      0x00020000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_ACTIVE_FLAG_SHIFT                               18
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_ACTIVE_FLAG_MASK                                0x00040000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_PASSIVE_FLAG_SHIFT                              19
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_PASSIVE_FLAG_MASK                               0x00080000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_FREQ_SW_SHIFT                                   20
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_FREQ_SW_MASK                                    0x00100000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_SEL_ACK_SHIFT                                   21
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_SEL_ACK_MASK                                    0x00600000
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_LOCK_SHIFT                                      23
#define PDVFS_INTF_VDCS0_RPT_INTF_VDCS0_LOCK_MASK                                       0x00800000
#define PDVFS_INTF_VDCS1_RPT                         0x0098
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_CTRL_SHIFT                                      0
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_CTRL_MASK                                       0x0000ffff
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_DIG_RST_N_SHIFT                                 16
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_DIG_RST_N_MASK                                  0x00010000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_RST_N_SHIFT                                     17
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_RST_N_MASK                                      0x00020000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_ACTIVE_FLAG_SHIFT                               18
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_ACTIVE_FLAG_MASK                                0x00040000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_PASSIVE_FLAG_SHIFT                              19
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_PASSIVE_FLAG_MASK                               0x00080000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_FREQ_SW_SHIFT                                   20
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_FREQ_SW_MASK                                    0x00100000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_SEL_ACK_SHIFT                                   21
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_SEL_ACK_MASK                                    0x00600000
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_LOCK_SHIFT                                      23
#define PDVFS_INTF_VDCS1_RPT_INTF_VDCS1_LOCK_MASK                                       0x00800000
#define PDVFS_INTF_DIV_RPT                           0x009c
#define PDVFS_INTF_DIV_RPT_INTF_PLL_DIV_NE_SHIFT                                        0
#define PDVFS_INTF_DIV_RPT_INTF_PLL_DIV_NE_MASK                                         0x0000003f
#define PDVFS_INTF_DIV_RPT_INTF_PLL_DIV_SHIFT                                           6
#define PDVFS_INTF_DIV_RPT_INTF_PLL_DIV_MASK                                            0x00000fc0
#define PDVFS_INTF_DIV_RPT_INTF_GPLL_DIV_NE_SHIFT                                       12
#define PDVFS_INTF_DIV_RPT_INTF_GPLL_DIV_NE_MASK                                        0x0003f000
#define PDVFS_INTF_DIV_RPT_INTF_GPLL_DIV_SHIFT                                          18
#define PDVFS_INTF_DIV_RPT_INTF_GPLL_DIV_MASK                                           0x00fc0000
#define PDVFS_INTF_DEOC_AFTC_RPT                     0x00a0
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_DATA_SHIFT                                   0
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_DATA_MASK                                    0x0000001f
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_DVLD_SHIFT                                   5
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_DVLD_MASK                                    0x00000020
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_ACK_SHIFT                                    6
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DEOC_ACK_MASK                                     0x00000040
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DATA_SHIFT                                        7
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DATA_MASK                                         0x00000f80
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DVLD_SHIFT                                        12
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_DVLD_MASK                                         0x00001000
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_ACK_SHIFT                                         13
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_ACK_MASK                                          0x00002000
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_DATA_SHIFT                                   14
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_DATA_MASK                                    0x0007c000
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_DVLD_SHIFT                                   19
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_DVLD_MASK                                    0x00080000
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_ACK_SHIFT                                    20
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_ACK_MASK                                     0x00100000
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_VOLT_SCALE_START_SHIFT                       21
#define PDVFS_INTF_DEOC_AFTC_RPT_INTF_AFTC_VOLT_SCALE_START_MASK                        0x00200000
#define PDVFS_INTF_EMA_PRESURE_RPT                   0x00a4
#define PDVFS_INTF_EMA_PRESURE_RPT_INTF_CPU_EMA_SHIFT                                   0
#define PDVFS_INTF_EMA_PRESURE_RPT_INTF_CPU_EMA_MASK                                    0x001fffff
#define PDVFS_INTF_EMA_PRESURE_RPT_INTF_CPU_PRESURE_SHIFT                               21
#define PDVFS_INTF_EMA_PRESURE_RPT_INTF_CPU_PRESURE_MASK                                0x00200000
#define PDVFS_INTF_PLL0_CTRL_P0                      0x00a8
#define PDVFS_INTF_PLL0_CTRL_P0_INTF_PLL0_CTRL_P0_SHIFT                                 0
#define PDVFS_INTF_PLL0_CTRL_P0_INTF_PLL0_CTRL_P0_MASK                                  0x0fffffff
#define PDVFS_INTF_PLL0_CTRL_P1                      0x00ac
#define PDVFS_INTF_PLL0_CTRL_P1_INTF_PLL0_CTRL_P1_SHIFT                                 0
#define PDVFS_INTF_PLL0_CTRL_P1_INTF_PLL0_CTRL_P1_MASK                                  0x03ffffff
#define PDVFS_INTF_PLL0_CTRL_P1_INTF_PLL0_LOCK_SHIFT                                    26
#define PDVFS_INTF_PLL0_CTRL_P1_INTF_PLL0_LOCK_MASK                                     0x04000000
#define PDVFS_INTF_PLL1_CTRL_P0                      0x00b0
#define PDVFS_INTF_PLL1_CTRL_P0_INTF_PLL1_CTRL_P0_SHIFT                                 0
#define PDVFS_INTF_PLL1_CTRL_P0_INTF_PLL1_CTRL_P0_MASK                                  0x0fffffff
#define PDVFS_INTF_PLL1_CTRL_P1                      0x00b4
#define PDVFS_INTF_PLL1_CTRL_P1_INTF_PLL1_CTRL_P1_SHIFT                                 0
#define PDVFS_INTF_PLL1_CTRL_P1_INTF_PLL1_CTRL_P1_MASK                                  0x03ffffff
#define PDVFS_INTF_PLL1_CTRL_P1_INTF_PLL1_LOCK_SHIFT                                    26
#define PDVFS_INTF_PLL1_CTRL_P1_INTF_PLL1_LOCK_MASK                                     0x04000000
#define PDVFS_INTF_STATE_SIGNAL                      0x00b8
#define PDVFS_INTF_STATE_SIGNAL_IDLE_STATE_SHIFT                                        0
#define PDVFS_INTF_STATE_SIGNAL_IDLE_STATE_MASK                                         0x00000001
#define PDVFS_INTF_STATE_SIGNAL_LOW_FLAG_SHIFT                                          1
#define PDVFS_INTF_STATE_SIGNAL_LOW_FLAG_MASK                                           0x00000002
#define PDVFS_INTF_STATE_SIGNAL_VDCS_POWER_DOWN_FLAG_SHIFT                              2
#define PDVFS_INTF_STATE_SIGNAL_VDCS_POWER_DOWN_FLAG_MASK                               0x00000004
#define PDVFS_PRE_FSM_STATE_RPT                      0x00bc
#define PDVFS_PRE_FSM_STATE_RPT_CUR_PRE_STATE_SHIFT                                     0
#define PDVFS_PRE_FSM_STATE_RPT_CUR_PRE_STATE_MASK                                      0x00000003
#define PDVFS_PRE_FSM_STATE_RPT_NXT_PRE_STATE_SHIFT                                     2
#define PDVFS_PRE_FSM_STATE_RPT_NXT_PRE_STATE_MASK                                      0x0000000c
#define PDVFS_PROFILE_NUM_RPT                        0x00c0
#define PDVFS_PROFILE_NUM_RPT_CUR_PROFILE_NUM_SHIFT                                     0
#define PDVFS_PROFILE_NUM_RPT_CUR_PROFILE_NUM_MASK                                      0x0000001f
#define PDVFS_PROFILE_NUM_RPT_TAR_PROFILE_NUM_SHIFT                                     5
#define PDVFS_PROFILE_NUM_RPT_TAR_PROFILE_NUM_MASK                                      0x000003e0
#define PDVFS_QUEUE_0_1_RPT                          0x00c4
#define PDVFS_QUEUE_0_1_RPT_DBG_RPT_QUEUE0_SHIFT                                        0
#define PDVFS_QUEUE_0_1_RPT_DBG_RPT_QUEUE0_MASK                                         0x0000ffff
#define PDVFS_QUEUE_0_1_RPT_DBG_RPT_QUEUE1_SHIFT                                        16
#define PDVFS_QUEUE_0_1_RPT_DBG_RPT_QUEUE1_MASK                                         0xffff0000
#define PDVFS_QUEUE_2_3_RPT                          0x00c8
#define PDVFS_QUEUE_2_3_RPT_DBG_RPT_QUEUE2_SHIFT                                        0
#define PDVFS_QUEUE_2_3_RPT_DBG_RPT_QUEUE2_MASK                                         0x0000ffff
#define PDVFS_QUEUE_2_3_RPT_DBG_RPT_QUEUE3_SHIFT                                        16
#define PDVFS_QUEUE_2_3_RPT_DBG_RPT_QUEUE3_MASK                                         0xffff0000
#define PDVFS_QUEUE_4_5_RPT                          0x00cc
#define PDVFS_QUEUE_4_5_RPT_DBG_RPT_QUEUE4_SHIFT                                        0
#define PDVFS_QUEUE_4_5_RPT_DBG_RPT_QUEUE4_MASK                                         0x0000ffff
#define PDVFS_QUEUE_4_5_RPT_DBG_RPT_QUEUE5_SHIFT                                        16
#define PDVFS_QUEUE_4_5_RPT_DBG_RPT_QUEUE5_MASK                                         0xffff0000
#define PDVFS_QUEUE_6_7_RPT                          0x00d0
#define PDVFS_QUEUE_6_7_RPT_DBG_RPT_QUEUE6_SHIFT                                        0
#define PDVFS_QUEUE_6_7_RPT_DBG_RPT_QUEUE6_MASK                                         0x0000ffff
#define PDVFS_QUEUE_6_7_RPT_DBG_RPT_QUEUE7_SHIFT                                        16
#define PDVFS_QUEUE_6_7_RPT_DBG_RPT_QUEUE7_MASK                                         0xffff0000
#define PDVFS_QUEUE_8_9_RPT                          0x00d4
#define PDVFS_QUEUE_8_9_RPT_DBG_RPT_QUEUE8_SHIFT                                        0
#define PDVFS_QUEUE_8_9_RPT_DBG_RPT_QUEUE8_MASK                                         0x0000ffff
#define PDVFS_QUEUE_8_9_RPT_DBG_RPT_QUEUE9_SHIFT                                        16
#define PDVFS_QUEUE_8_9_RPT_DBG_RPT_QUEUE9_MASK                                         0xffff0000
#define PDVFS_QUEUE_10_11_RPT                        0x00d8
#define PDVFS_QUEUE_10_11_RPT_DBG_RPT_QUEUE10_SHIFT                                     0
#define PDVFS_QUEUE_10_11_RPT_DBG_RPT_QUEUE10_MASK                                      0x0000ffff
#define PDVFS_QUEUE_10_11_RPT_DBG_RPT_QUEUE11_SHIFT                                     16
#define PDVFS_QUEUE_10_11_RPT_DBG_RPT_QUEUE11_MASK                                      0xffff0000
#define PDVFS_QUEUE_12_13_RPT                        0x00dc
#define PDVFS_QUEUE_12_13_RPT_DBG_RPT_QUEUE12_SHIFT                                     0
#define PDVFS_QUEUE_12_13_RPT_DBG_RPT_QUEUE12_MASK                                      0x0000ffff
#define PDVFS_QUEUE_12_13_RPT_DBG_RPT_QUEUE13_SHIFT                                     16
#define PDVFS_QUEUE_12_13_RPT_DBG_RPT_QUEUE13_MASK                                      0xffff0000
#define PDVFS_QUEUE_14_15_RPT                        0x00e0
#define PDVFS_QUEUE_14_15_RPT_DBG_RPT_QUEUE14_SHIFT                                     0
#define PDVFS_QUEUE_14_15_RPT_DBG_RPT_QUEUE14_MASK                                      0x0000ffff
#define PDVFS_QUEUE_14_15_RPT_DBG_RPT_QUEUE15_SHIFT                                     16
#define PDVFS_QUEUE_14_15_RPT_DBG_RPT_QUEUE15_MASK                                      0xffff0000
#define PDVFS_INTF_SW_GT_RPT                         0x00e4
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_SEL_SHIFT                                          0
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_SEL_MASK                                           0x00000001
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_SEL_ACK_SHIFT                                      1
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_SEL_ACK_MASK                                       0x00000006
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_NE_SEL_SHIFT                                       3
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_NE_SEL_MASK                                        0x00000008
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_NE_SEL_ACK_SHIFT                                   4
#define PDVFS_INTF_SW_GT_RPT_INTF_SW_NE_SEL_ACK_MASK                                    0x00000030
#define PDVFS_INTF_SW_GT_RPT_GATE_GPLL_SHIFT                                            6
#define PDVFS_INTF_SW_GT_RPT_GATE_GPLL_MASK                                             0x00000040
#define PDVFS_INTF_SW_GT_RPT_GATE_GPLL_NE_SHIFT                                         7
#define PDVFS_INTF_SW_GT_RPT_GATE_GPLL_NE_MASK                                          0x00000080
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW              0x00e8
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS0_LOCK_TIMEOUT_PULSE_RAW_SHIFT              0
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS1_LOCK_TIMEOUT_PULSE_RAW_SHIFT              1
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS_EXIT_LOCK_TIMEOUT_PULSE_RAW_SHIFT          2
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS_POST_LOCK_TIMEOUT_PULSE_RAW_SHIFT          3
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_RAW_SHIFT      4
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS_PRE_CHECK_BOTH_DROP_PULSE_RAW_SHIFT        5
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS_POST_CHECK_BOTH_DROP_PULSE_RAW_SHIFT       6
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_INTR_FETCH_ERR_RAW_SHIFT                        7
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_AFTC_REQ_INVALID_IND_RAW_SHIFT                  8
#define PDVFS_INTR_VDCS_TIMEOUT_INT_RAW_VDCS1_POST_LOCK_TIMEOUT_PULSE_RAW_SHIFT         9
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE            0x00ec
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS0_LOCK_TIMEOUT_PULSE_RAW_SHIFT            0
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS1_LOCK_TIMEOUT_PULSE_RAW_SHIFT            1
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS_EXIT_LOCK_TIMEOUT_PULSE_RAW_SHIFT        2
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS_POST_LOCK_TIMEOUT_PULSE_RAW_SHIFT        3
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_RAW_SHIFT    4
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS_PRE_CHECK_BOTH_DROP_PULSE_RAW_SHIFT      5
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS_POST_CHECK_BOTH_DROP_PULSE_RAW_SHIFT     6
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_INTR_FETCH_ERR_RAW_SHIFT                      7
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_AFTC_REQ_INVALID_IND_RAW_SHIFT                8
#define PDVFS_INTR_VDCS_TIMEOUT_INT_FORCE_VDCS1_POST_LOCK_TIMEOUT_PULSE_RAW_SHIFT       9
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK             0x00f0
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS0_LOCK_TIMEOUT_PULSE_MASK_SHIFT            0
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS0_LOCK_TIMEOUT_PULSE_MASK_MASK             0x00000001
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS1_LOCK_TIMEOUT_PULSE_MASK_SHIFT            1
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS1_LOCK_TIMEOUT_PULSE_MASK_MASK             0x00000002
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_EXIT_LOCK_TIMEOUT_PULSE_MASK_SHIFT        2
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_EXIT_LOCK_TIMEOUT_PULSE_MASK_MASK         0x00000004
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_POST_LOCK_TIMEOUT_PULSE_MASK_SHIFT        3
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_POST_LOCK_TIMEOUT_PULSE_MASK_MASK         0x00000008
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_MASK_SHIFT    4
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_MASK_MASK     0x00000010
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_PRE_CHECK_BOTH_DROP_PULSE_MASK_SHIFT      5
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_PRE_CHECK_BOTH_DROP_PULSE_MASK_MASK       0x00000020
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_POST_CHECK_BOTH_DROP_PULSE_MASK_SHIFT     6
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS_POST_CHECK_BOTH_DROP_PULSE_MASK_MASK      0x00000040
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_INTR_FETCH_ERR_MASK_SHIFT                      7
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_INTR_FETCH_ERR_MASK_MASK                       0x00000080
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_AFTC_REQ_INVALID_IND_MASK_SHIFT                8
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_AFTC_REQ_INVALID_IND_MASK_MASK                 0x00000100
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS1_POST_LOCK_TIMEOUT_PULSE_MASK_SHIFT       9
#define PDVFS_INTR_VDCS_TIMEOUT_INT_MASK_VDCS1_POST_LOCK_TIMEOUT_PULSE_MASK_MASK        0x00000200
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS           0x00f4
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS0_LOCK_TIMEOUT_PULSE_STATUS_SHIFT        0
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS0_LOCK_TIMEOUT_PULSE_STATUS_MASK         0x00000001
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS1_LOCK_TIMEOUT_PULSE_STATUS_SHIFT        1
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS1_LOCK_TIMEOUT_PULSE_STATUS_MASK         0x00000002
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_EXIT_LOCK_TIMEOUT_PULSE_STATUS_SHIFT    2
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_EXIT_LOCK_TIMEOUT_PULSE_STATUS_MASK     0x00000004
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_POST_LOCK_TIMEOUT_PULSE_STATUS_SHIFT    3
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_POST_LOCK_TIMEOUT_PULSE_STATUS_MASK     0x00000008
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_STATUS_SHIFT 4
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_PRE_CHECK_ACTIVE_DROP_PULSE_STATUS_MASK  0x00000010
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_PRE_CHECK_BOTH_DROP_PULSE_STATUS_SHIFT  5
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_PRE_CHECK_BOTH_DROP_PULSE_STATUS_MASK   0x00000020
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_POST_CHECK_BOTH_DROP_PULSE_STATUS_SHIFT 6
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS_POST_CHECK_BOTH_DROP_PULSE_STATUS_MASK  0x00000040
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_INTR_FETCH_ERR_STATUS_SHIFT                  7
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_INTR_FETCH_ERR_STATUS_MASK                   0x00000080
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_AFTC_REQ_INVALID_IND_STATUS_SHIFT            8
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_AFTC_REQ_INVALID_IND_STATUS_MASK             0x00000100
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS1_POST_LOCK_TIMEOUT_PULSE_STATUS_SHIFT   9
#define PDVFS_INTR_VDCS_TIMEOUT_INT_STATUS_VDCS1_POST_LOCK_TIMEOUT_PULSE_STATUS_MASK    0x00000200
#define PDVFS_DBG_INFO_RPT0                          0x00f8
#define PDVFS_DBG_INFO_RPT0_DBG_SW_DATA_SHIFT                                           0
#define PDVFS_DBG_INFO_RPT0_DBG_SW_DATA_MASK                                            0x0000001f
#define PDVFS_DBG_INFO_RPT0_DBG_DEOC_DATA_SHIFT                                         5
#define PDVFS_DBG_INFO_RPT0_DBG_DEOC_DATA_MASK                                          0x000003e0
#define PDVFS_DBG_INFO_RPT0_DBG_AFTC_DATA_SHIFT                                         10
#define PDVFS_DBG_INFO_RPT0_DBG_AFTC_DATA_MASK                                          0x00007c00
#define PDVFS_DBG_INFO_RPT0_DBG_ARBIT_PROFILE_NUM_SHIFT                                 15
#define PDVFS_DBG_INFO_RPT0_DBG_ARBIT_PROFILE_NUM_MASK                                  0x000f8000
#define PDVFS_DBG_INFO_RPT0_DBG_PRE_DEOC_DATA_SHIFT                                     20
#define PDVFS_DBG_INFO_RPT0_DBG_PRE_DEOC_DATA_MASK                                      0x01f00000
#define PDVFS_DBG_INFO_RPT0_DBG_PRE_AFTC_DATA_SHIFT                                     25
#define PDVFS_DBG_INFO_RPT0_DBG_PRE_AFTC_DATA_MASK                                      0x3e000000
#define PDVFS_DBG_INFO_RPT1                          0x00fc
#define PDVFS_DBG_INFO_RPT1_DBG_CUR_PROFILE_NUM_SHIFT                                   0
#define PDVFS_DBG_INFO_RPT1_DBG_CUR_PROFILE_NUM_MASK                                    0x0000001f
#define PDVFS_DBG_INFO_RPT1_DBG_PRE0_CUR_PROFILE_NUM_SHIFT                              5
#define PDVFS_DBG_INFO_RPT1_DBG_PRE0_CUR_PROFILE_NUM_MASK                               0x000003e0
#define PDVFS_DBG_INFO_RPT1_DBG_PRE1_CUR_PROFILE_NUM_SHIFT                              10
#define PDVFS_DBG_INFO_RPT1_DBG_PRE1_CUR_PROFILE_NUM_MASK                               0x00007c00
#define PDVFS_DBG_INFO_RPT1_DBG_TAR_PROFILE_NUM_SHIFT                                   15
#define PDVFS_DBG_INFO_RPT1_DBG_TAR_PROFILE_NUM_MASK                                    0x000f8000
#define PDVFS_DBG_INFO_RPT1_DBG_DVFS_RUN_IND_SHIFT                                      20
#define PDVFS_DBG_INFO_RPT1_DBG_DVFS_RUN_IND_MASK                                       0x00100000
#define PDVFS_DBG_INFO_RPT1_DBG_DOWN_SHIFT_FLAG_SHIFT                                   21
#define PDVFS_DBG_INFO_RPT1_DBG_DOWN_SHIFT_FLAG_MASK                                    0x00200000
#define PDVFS_DBG_INFO_RPT1_DBG_ACK_FLAG_SHIFT                                          22
#define PDVFS_DBG_INFO_RPT1_DBG_ACK_FLAG_MASK                                           0x01c00000
#define PDVFS_DBG_INFO_RPT1_DBG_SW_ACK_SHIFT                                            25
#define PDVFS_DBG_INFO_RPT1_DBG_SW_ACK_MASK                                             0x02000000
#define PDVFS_DBG_INFO_RPT1_DBG_DEOC_ACK_SHIFT                                          26
#define PDVFS_DBG_INFO_RPT1_DBG_DEOC_ACK_MASK                                           0x04000000
#define PDVFS_DBG_INFO_RPT1_DBG_AFTC_ACK_SHIFT                                          27
#define PDVFS_DBG_INFO_RPT1_DBG_AFTC_ACK_MASK                                           0x08000000
#define PDVFS_DBG_PROFILE_INFO_RPT0                  0x0100
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM0_SHIFT                              0
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM0_MASK                               0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM1_SHIFT                              5
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM1_MASK                               0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM2_SHIFT                              10
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM2_MASK                               0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM3_SHIFT                              15
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM3_MASK                               0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM4_SHIFT                              20
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM4_MASK                               0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM5_SHIFT                              25
#define PDVFS_DBG_PROFILE_INFO_RPT0_DBG_PROFILE_NUM5_MASK                               0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT1                  0x0104
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM6_SHIFT                              0
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM6_MASK                               0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM7_SHIFT                              5
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM7_MASK                               0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM8_SHIFT                              10
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM8_MASK                               0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM9_SHIFT                              15
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM9_MASK                               0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM10_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM10_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM11_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT1_DBG_PROFILE_NUM11_MASK                              0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT2                  0x0108
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM12_SHIFT                             0
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM12_MASK                              0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM13_SHIFT                             5
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM13_MASK                              0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM14_SHIFT                             10
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM14_MASK                              0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM15_SHIFT                             15
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM15_MASK                              0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM16_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM16_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM17_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT2_DBG_PROFILE_NUM17_MASK                              0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT3                  0x010c
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM18_SHIFT                             0
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM18_MASK                              0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM19_SHIFT                             5
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM19_MASK                              0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM20_SHIFT                             10
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM20_MASK                              0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM21_SHIFT                             15
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM21_MASK                              0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM22_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM22_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM23_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT3_DBG_PROFILE_NUM23_MASK                              0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT4                  0x0110
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM24_SHIFT                             0
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM24_MASK                              0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM25_SHIFT                             5
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM25_MASK                              0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM26_SHIFT                             10
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM26_MASK                              0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM27_SHIFT                             15
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM27_MASK                              0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM28_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM28_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM29_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT4_DBG_PROFILE_NUM29_MASK                              0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT5                  0x0114
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM30_SHIFT                             0
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM30_MASK                              0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM31_SHIFT                             5
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM31_MASK                              0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM32_SHIFT                             10
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM32_MASK                              0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM33_SHIFT                             15
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM33_MASK                              0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM34_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM34_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM35_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT5_DBG_PROFILE_NUM35_MASK                              0x3e000000
#define PDVFS_DBG_PROFILE_INFO_RPT6                  0x0118
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM36_SHIFT                             0
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM36_MASK                              0x0000001f
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM37_SHIFT                             5
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM37_MASK                              0x000003e0
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM38_SHIFT                             10
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM38_MASK                              0x00007c00
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM39_SHIFT                             15
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM39_MASK                              0x000f8000
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM40_SHIFT                             20
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM40_MASK                              0x01f00000
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM41_SHIFT                             25
#define PDVFS_DBG_PROFILE_INFO_RPT6_DBG_PROFILE_NUM41_MASK                              0x3e000000
#define PDVFS_BUF_CMD0_1                             0x2000
#define PDVFS_BUF_CMD0_1_BUFFER_CMD0_SHIFT                                              0
#define PDVFS_BUF_CMD0_1_BUFFER_CMD0_MASK                                               0x0000ffff
#define PDVFS_BUF_CMD0_1_BUFFER_CMD1_SHIFT                                              16
#define PDVFS_BUF_CMD0_1_BUFFER_CMD1_MASK                                               0xffff0000
#define PDVFS_BUF_CMD2_3                             0x2004
#define PDVFS_BUF_CMD2_3_BUFFER_CMD2_SHIFT                                              0
#define PDVFS_BUF_CMD2_3_BUFFER_CMD2_MASK                                               0x0000ffff
#define PDVFS_BUF_CMD2_3_BUFFER_CMD3_SHIFT                                              16
#define PDVFS_BUF_CMD2_3_BUFFER_CMD3_MASK                                               0xffff0000
#define PDVFS_BUF_CMD4_5                             0x2008
#define PDVFS_BUF_CMD4_5_BUFFER_CMD4_SHIFT                                              0
#define PDVFS_BUF_CMD4_5_BUFFER_CMD4_MASK                                               0x0000ffff
#define PDVFS_BUF_CMD4_5_BUFFER_CMD5_SHIFT                                              16
#define PDVFS_BUF_CMD4_5_BUFFER_CMD5_MASK                                               0xffff0000
#define PDVFS_BUF_CMD6_7                             0x200c
#define PDVFS_BUF_CMD6_7_BUFFER_CMD6_SHIFT                                              0
#define PDVFS_BUF_CMD6_7_BUFFER_CMD6_MASK                                               0x0000ffff
#define PDVFS_BUF_CMD6_7_BUFFER_CMD7_SHIFT                                              16
#define PDVFS_BUF_CMD6_7_BUFFER_CMD7_MASK                                               0xffff0000
#define PDVFS_BUF_CMD8_9                             0x2010
#define PDVFS_BUF_CMD8_9_BUFFER_CMD8_SHIFT                                              0
#define PDVFS_BUF_CMD8_9_BUFFER_CMD8_MASK                                               0x0000ffff
#define PDVFS_BUF_CMD8_9_BUFFER_CMD9_SHIFT                                              16
#define PDVFS_BUF_CMD8_9_BUFFER_CMD9_MASK                                               0xffff0000
#define PDVFS_BUF_CMD10_11                           0x2014
#define PDVFS_BUF_CMD10_11_BUFFER_CMD10_SHIFT                                           0
#define PDVFS_BUF_CMD10_11_BUFFER_CMD10_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD10_11_BUFFER_CMD11_SHIFT                                           16
#define PDVFS_BUF_CMD10_11_BUFFER_CMD11_MASK                                            0xffff0000
#define PDVFS_BUF_CMD12_13                           0x2018
#define PDVFS_BUF_CMD12_13_BUFFER_CMD12_SHIFT                                           0
#define PDVFS_BUF_CMD12_13_BUFFER_CMD12_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD12_13_BUFFER_CMD13_SHIFT                                           16
#define PDVFS_BUF_CMD12_13_BUFFER_CMD13_MASK                                            0xffff0000
#define PDVFS_BUF_CMD14_15                           0x201c
#define PDVFS_BUF_CMD14_15_BUFFER_CMD14_SHIFT                                           0
#define PDVFS_BUF_CMD14_15_BUFFER_CMD14_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD14_15_BUFFER_CMD15_SHIFT                                           16
#define PDVFS_BUF_CMD14_15_BUFFER_CMD15_MASK                                            0xffff0000
#define PDVFS_BUF_CMD16_17                           0x2020
#define PDVFS_BUF_CMD16_17_BUFFER_CMD16_SHIFT                                           0
#define PDVFS_BUF_CMD16_17_BUFFER_CMD16_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD16_17_BUFFER_CMD17_SHIFT                                           16
#define PDVFS_BUF_CMD16_17_BUFFER_CMD17_MASK                                            0xffff0000
#define PDVFS_BUF_CMD18_19                           0x2024
#define PDVFS_BUF_CMD18_19_BUFFER_CMD18_SHIFT                                           0
#define PDVFS_BUF_CMD18_19_BUFFER_CMD18_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD18_19_BUFFER_CMD19_SHIFT                                           16
#define PDVFS_BUF_CMD18_19_BUFFER_CMD19_MASK                                            0xffff0000
#define PDVFS_BUF_CMD20_21                           0x2028
#define PDVFS_BUF_CMD20_21_BUFFER_CMD20_SHIFT                                           0
#define PDVFS_BUF_CMD20_21_BUFFER_CMD20_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD20_21_BUFFER_CMD21_SHIFT                                           16
#define PDVFS_BUF_CMD20_21_BUFFER_CMD21_MASK                                            0xffff0000
#define PDVFS_BUF_CMD22_23                           0x202c
#define PDVFS_BUF_CMD22_23_BUFFER_CMD22_SHIFT                                           0
#define PDVFS_BUF_CMD22_23_BUFFER_CMD22_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD22_23_BUFFER_CMD23_SHIFT                                           16
#define PDVFS_BUF_CMD22_23_BUFFER_CMD23_MASK                                            0xffff0000
#define PDVFS_BUF_CMD24_25                           0x2030
#define PDVFS_BUF_CMD24_25_BUFFER_CMD24_SHIFT                                           0
#define PDVFS_BUF_CMD24_25_BUFFER_CMD24_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD24_25_BUFFER_CMD25_SHIFT                                           16
#define PDVFS_BUF_CMD24_25_BUFFER_CMD25_MASK                                            0xffff0000
#define PDVFS_BUF_CMD26_27                           0x2034
#define PDVFS_BUF_CMD26_27_BUFFER_CMD26_SHIFT                                           0
#define PDVFS_BUF_CMD26_27_BUFFER_CMD26_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD26_27_BUFFER_CMD27_SHIFT                                           16
#define PDVFS_BUF_CMD26_27_BUFFER_CMD27_MASK                                            0xffff0000
#define PDVFS_BUF_CMD28_29                           0x2038
#define PDVFS_BUF_CMD28_29_BUFFER_CMD28_SHIFT                                           0
#define PDVFS_BUF_CMD28_29_BUFFER_CMD28_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD28_29_BUFFER_CMD29_SHIFT                                           16
#define PDVFS_BUF_CMD28_29_BUFFER_CMD29_MASK                                            0xffff0000
#define PDVFS_BUF_CMD30_31                           0x203c
#define PDVFS_BUF_CMD30_31_BUFFER_CMD30_SHIFT                                           0
#define PDVFS_BUF_CMD30_31_BUFFER_CMD30_MASK                                            0x0000ffff
#define PDVFS_BUF_CMD30_31_BUFFER_CMD31_SHIFT                                           16
#define PDVFS_BUF_CMD30_31_BUFFER_CMD31_MASK                                            0xffff0000
#define PDVFS_PROFILE0_P0                            0x2040
#define PDVFS_PROFILE0_P0_P0_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE0_P0_P0_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE0_P0_P0_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE0_P0_P0_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE0_P0_P0_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE0_P0_P0_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE0_P0_P0_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE0_P0_P0_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE0_P1                            0x2044
#define PDVFS_PROFILE0_P1_P0_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE0_P1_P0_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE0_P1_P0_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE0_P1_P0_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE0_P1_P0_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE0_P1_P0_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE0_P2                            0x2048
#define PDVFS_PROFILE0_P2_P0_EMA_SHIFT                                                  0
#define PDVFS_PROFILE0_P2_P0_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE0_P2_P0_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE0_P2_P0_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE0_P2_P0_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE0_P2_P0_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE0_P2_P0_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE0_P2_P0_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE0_P2_P0_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE0_P2_P0_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE1_P0                            0x204c
#define PDVFS_PROFILE1_P0_P1_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE1_P0_P1_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE1_P0_P1_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE1_P0_P1_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE1_P0_P1_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE1_P0_P1_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE1_P0_P1_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE1_P0_P1_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE1_P1                            0x2050
#define PDVFS_PROFILE1_P1_P1_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE1_P1_P1_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE1_P1_P1_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE1_P1_P1_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE1_P1_P1_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE1_P1_P1_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE1_P2                            0x2054
#define PDVFS_PROFILE1_P2_P1_EMA_SHIFT                                                  0
#define PDVFS_PROFILE1_P2_P1_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE1_P2_P1_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE1_P2_P1_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE1_P2_P1_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE1_P2_P1_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE1_P2_P1_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE1_P2_P1_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE1_P2_P1_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE1_P2_P1_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE2_P0                            0x2058
#define PDVFS_PROFILE2_P0_P2_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE2_P0_P2_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE2_P0_P2_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE2_P0_P2_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE2_P0_P2_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE2_P0_P2_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE2_P0_P2_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE2_P0_P2_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE2_P1                            0x205c
#define PDVFS_PROFILE2_P1_P2_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE2_P1_P2_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE2_P1_P2_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE2_P1_P2_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE2_P1_P2_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE2_P1_P2_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE2_P2                            0x2060
#define PDVFS_PROFILE2_P2_P2_EMA_SHIFT                                                  0
#define PDVFS_PROFILE2_P2_P2_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE2_P2_P2_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE2_P2_P2_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE2_P2_P2_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE2_P2_P2_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE2_P2_P2_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE2_P2_P2_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE2_P2_P2_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE2_P2_P2_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE3_P0                            0x2064
#define PDVFS_PROFILE3_P0_P3_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE3_P0_P3_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE3_P0_P3_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE3_P0_P3_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE3_P0_P3_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE3_P0_P3_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE3_P0_P3_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE3_P0_P3_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE3_P1                            0x2068
#define PDVFS_PROFILE3_P1_P3_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE3_P1_P3_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE3_P1_P3_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE3_P1_P3_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE3_P1_P3_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE3_P1_P3_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE3_P2                            0x206c
#define PDVFS_PROFILE3_P2_P3_EMA_SHIFT                                                  0
#define PDVFS_PROFILE3_P2_P3_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE3_P2_P3_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE3_P2_P3_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE3_P2_P3_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE3_P2_P3_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE3_P2_P3_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE3_P2_P3_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE3_P2_P3_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE3_P2_P3_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE4_P0                            0x2070
#define PDVFS_PROFILE4_P0_P4_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE4_P0_P4_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE4_P0_P4_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE4_P0_P4_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE4_P0_P4_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE4_P0_P4_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE4_P0_P4_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE4_P0_P4_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE4_P1                            0x2074
#define PDVFS_PROFILE4_P1_P4_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE4_P1_P4_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE4_P1_P4_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE4_P1_P4_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE4_P1_P4_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE4_P1_P4_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE4_P2                            0x2078
#define PDVFS_PROFILE4_P2_P4_EMA_SHIFT                                                  0
#define PDVFS_PROFILE4_P2_P4_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE4_P2_P4_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE4_P2_P4_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE4_P2_P4_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE4_P2_P4_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE4_P2_P4_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE4_P2_P4_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE4_P2_P4_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE4_P2_P4_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE5_P0                            0x207c
#define PDVFS_PROFILE5_P0_P5_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE5_P0_P5_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE5_P0_P5_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE5_P0_P5_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE5_P0_P5_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE5_P0_P5_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE5_P0_P5_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE5_P0_P5_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE5_P1                            0x2080
#define PDVFS_PROFILE5_P1_P5_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE5_P1_P5_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE5_P1_P5_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE5_P1_P5_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE5_P1_P5_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE5_P1_P5_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE5_P2                            0x2084
#define PDVFS_PROFILE5_P2_P5_EMA_SHIFT                                                  0
#define PDVFS_PROFILE5_P2_P5_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE5_P2_P5_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE5_P2_P5_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE5_P2_P5_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE5_P2_P5_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE5_P2_P5_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE5_P2_P5_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE5_P2_P5_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE5_P2_P5_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE6_P0                            0x2088
#define PDVFS_PROFILE6_P0_P6_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE6_P0_P6_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE6_P0_P6_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE6_P0_P6_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE6_P0_P6_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE6_P0_P6_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE6_P0_P6_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE6_P0_P6_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE6_P1                            0x208c
#define PDVFS_PROFILE6_P1_P6_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE6_P1_P6_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE6_P1_P6_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE6_P1_P6_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE6_P1_P6_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE6_P1_P6_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE6_P2                            0x2090
#define PDVFS_PROFILE6_P2_P6_EMA_SHIFT                                                  0
#define PDVFS_PROFILE6_P2_P6_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE6_P2_P6_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE6_P2_P6_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE6_P2_P6_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE6_P2_P6_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE6_P2_P6_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE6_P2_P6_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE6_P2_P6_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE6_P2_P6_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE7_P0                            0x2094
#define PDVFS_PROFILE7_P0_P7_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE7_P0_P7_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE7_P0_P7_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE7_P0_P7_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE7_P0_P7_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE7_P0_P7_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE7_P0_P7_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE7_P0_P7_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE7_P1                            0x2098
#define PDVFS_PROFILE7_P1_P7_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE7_P1_P7_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE7_P1_P7_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE7_P1_P7_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE7_P1_P7_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE7_P1_P7_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE7_P2                            0x209c
#define PDVFS_PROFILE7_P2_P7_EMA_SHIFT                                                  0
#define PDVFS_PROFILE7_P2_P7_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE7_P2_P7_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE7_P2_P7_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE7_P2_P7_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE7_P2_P7_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE7_P2_P7_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE7_P2_P7_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE7_P2_P7_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE7_P2_P7_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE8_P0                            0x20a0
#define PDVFS_PROFILE8_P0_P8_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE8_P0_P8_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE8_P0_P8_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE8_P0_P8_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE8_P0_P8_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE8_P0_P8_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE8_P0_P8_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE8_P0_P8_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE8_P1                            0x20a4
#define PDVFS_PROFILE8_P1_P8_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE8_P1_P8_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE8_P1_P8_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE8_P1_P8_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE8_P1_P8_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE8_P1_P8_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE8_P2                            0x20a8
#define PDVFS_PROFILE8_P2_P8_EMA_SHIFT                                                  0
#define PDVFS_PROFILE8_P2_P8_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE8_P2_P8_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE8_P2_P8_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE8_P2_P8_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE8_P2_P8_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE8_P2_P8_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE8_P2_P8_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE8_P2_P8_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE8_P2_P8_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE9_P0                            0x20ac
#define PDVFS_PROFILE9_P0_P9_FRAC_SHIFT                                                 0
#define PDVFS_PROFILE9_P0_P9_FRAC_MASK                                                  0x00ffffff
#define PDVFS_PROFILE9_P0_P9_GPLL_DIV_SHIFT                                             24
#define PDVFS_PROFILE9_P0_P9_GPLL_DIV_MASK                                              0x1f000000
#define PDVFS_PROFILE9_P0_P9_VDCS_SEL_SHIFT                                             29
#define PDVFS_PROFILE9_P0_P9_VDCS_SEL_MASK                                              0x20000000
#define PDVFS_PROFILE9_P0_P9_VDCS_EN_SHIFT                                              30
#define PDVFS_PROFILE9_P0_P9_VDCS_EN_MASK                                               0x40000000
#define PDVFS_PROFILE9_P1                            0x20b0
#define PDVFS_PROFILE9_P1_P9_FBDIV_SHIFT                                                0
#define PDVFS_PROFILE9_P1_P9_FBDIV_MASK                                                 0x00000fff
#define PDVFS_PROFILE9_P1_P9_VOLT_0_SHIFT                                               12
#define PDVFS_PROFILE9_P1_P9_VOLT_0_MASK                                                0x000ff000
#define PDVFS_PROFILE9_P1_P9_VOLT_2_SHIFT                                               20
#define PDVFS_PROFILE9_P1_P9_VOLT_2_MASK                                                0x0ff00000
#define PDVFS_PROFILE9_P2                            0x20b4
#define PDVFS_PROFILE9_P2_P9_EMA_SHIFT                                                  0
#define PDVFS_PROFILE9_P2_P9_EMA_MASK                                                   0x00000007
#define PDVFS_PROFILE9_P2_P9_VDCS_CALIB_SHIFT                                           3
#define PDVFS_PROFILE9_P2_P9_VDCS_CALIB_MASK                                            0x00000ff8
#define PDVFS_PROFILE9_P2_P9_PLL_DIV_SHIFT                                              12
#define PDVFS_PROFILE9_P2_P9_PLL_DIV_MASK                                               0x0001f000
#define PDVFS_PROFILE9_P2_P9_VDCS_PATH_SHIFT                                            17
#define PDVFS_PROFILE9_P2_P9_VDCS_PATH_MASK                                             0x00060000
#define PDVFS_PROFILE9_P2_P9_VDCS_VD_PARAM_SHIFT                                        19
#define PDVFS_PROFILE9_P2_P9_VDCS_VD_PARAM_MASK                                         0x00180000
#define PDVFS_PROFILE10_P0                           0x20b8
#define PDVFS_PROFILE10_P0_P10_FRAC_SHIFT                                               0
#define PDVFS_PROFILE10_P0_P10_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE10_P0_P10_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE10_P0_P10_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE10_P0_P10_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE10_P0_P10_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE10_P0_P10_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE10_P0_P10_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE10_P1                           0x20bc
#define PDVFS_PROFILE10_P1_P10_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE10_P1_P10_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE10_P1_P10_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE10_P1_P10_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE10_P1_P10_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE10_P1_P10_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE10_P2                           0x20c0
#define PDVFS_PROFILE10_P2_P10_EMA_SHIFT                                                0
#define PDVFS_PROFILE10_P2_P10_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE10_P2_P10_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE10_P2_P10_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE10_P2_P10_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE10_P2_P10_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE10_P2_P10_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE10_P2_P10_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE10_P2_P10_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE10_P2_P10_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE11_P0                           0x20c4
#define PDVFS_PROFILE11_P0_P11_FRAC_SHIFT                                               0
#define PDVFS_PROFILE11_P0_P11_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE11_P0_P11_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE11_P0_P11_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE11_P0_P11_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE11_P0_P11_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE11_P0_P11_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE11_P0_P11_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE11_P1                           0x20c8
#define PDVFS_PROFILE11_P1_P11_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE11_P1_P11_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE11_P1_P11_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE11_P1_P11_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE11_P1_P11_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE11_P1_P11_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE11_P2                           0x20cc
#define PDVFS_PROFILE11_P2_P11_EMA_SHIFT                                                0
#define PDVFS_PROFILE11_P2_P11_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE11_P2_P11_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE11_P2_P11_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE11_P2_P11_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE11_P2_P11_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE11_P2_P11_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE11_P2_P11_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE11_P2_P11_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE11_P2_P11_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE12_P0                           0x20d0
#define PDVFS_PROFILE12_P0_P12_FRAC_SHIFT                                               0
#define PDVFS_PROFILE12_P0_P12_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE12_P0_P12_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE12_P0_P12_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE12_P0_P12_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE12_P0_P12_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE12_P0_P12_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE12_P0_P12_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE12_P1                           0x20d4
#define PDVFS_PROFILE12_P1_P12_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE12_P1_P12_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE12_P1_P12_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE12_P1_P12_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE12_P1_P12_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE12_P1_P12_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE12_P2                           0x20d8
#define PDVFS_PROFILE12_P2_P12_EMA_SHIFT                                                0
#define PDVFS_PROFILE12_P2_P12_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE12_P2_P12_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE12_P2_P12_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE12_P2_P12_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE12_P2_P12_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE12_P2_P12_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE12_P2_P12_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE12_P2_P12_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE12_P2_P12_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE13_P0                           0x20dc
#define PDVFS_PROFILE13_P0_P13_FRAC_SHIFT                                               0
#define PDVFS_PROFILE13_P0_P13_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE13_P0_P13_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE13_P0_P13_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE13_P0_P13_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE13_P0_P13_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE13_P0_P13_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE13_P0_P13_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE13_P1                           0x20e0
#define PDVFS_PROFILE13_P1_P13_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE13_P1_P13_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE13_P1_P13_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE13_P1_P13_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE13_P1_P13_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE13_P1_P13_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE13_P2                           0x20e4
#define PDVFS_PROFILE13_P2_P13_EMA_SHIFT                                                0
#define PDVFS_PROFILE13_P2_P13_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE13_P2_P13_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE13_P2_P13_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE13_P2_P13_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE13_P2_P13_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE13_P2_P13_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE13_P2_P13_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE13_P2_P13_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE13_P2_P13_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE14_P0                           0x20e8
#define PDVFS_PROFILE14_P0_P14_FRAC_SHIFT                                               0
#define PDVFS_PROFILE14_P0_P14_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE14_P0_P14_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE14_P0_P14_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE14_P0_P14_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE14_P0_P14_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE14_P0_P14_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE14_P0_P14_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE14_P1                           0x20ec
#define PDVFS_PROFILE14_P1_P14_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE14_P1_P14_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE14_P1_P14_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE14_P1_P14_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE14_P1_P14_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE14_P1_P14_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE14_P2                           0x20f0
#define PDVFS_PROFILE14_P2_P14_EMA_SHIFT                                                0
#define PDVFS_PROFILE14_P2_P14_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE14_P2_P14_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE14_P2_P14_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE14_P2_P14_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE14_P2_P14_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE14_P2_P14_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE14_P2_P14_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE14_P2_P14_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE14_P2_P14_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE15_P0                           0x20f4
#define PDVFS_PROFILE15_P0_P15_FRAC_SHIFT                                               0
#define PDVFS_PROFILE15_P0_P15_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE15_P0_P15_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE15_P0_P15_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE15_P0_P15_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE15_P0_P15_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE15_P0_P15_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE15_P0_P15_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE15_P1                           0x20f8
#define PDVFS_PROFILE15_P1_P15_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE15_P1_P15_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE15_P1_P15_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE15_P1_P15_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE15_P1_P15_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE15_P1_P15_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE15_P2                           0x20fc
#define PDVFS_PROFILE15_P2_P15_EMA_SHIFT                                                0
#define PDVFS_PROFILE15_P2_P15_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE15_P2_P15_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE15_P2_P15_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE15_P2_P15_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE15_P2_P15_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE15_P2_P15_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE15_P2_P15_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE15_P2_P15_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE15_P2_P15_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE16_P0                           0x2100
#define PDVFS_PROFILE16_P0_P16_FRAC_SHIFT                                               0
#define PDVFS_PROFILE16_P0_P16_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE16_P0_P16_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE16_P0_P16_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE16_P0_P16_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE16_P0_P16_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE16_P0_P16_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE16_P0_P16_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE16_P1                           0x2104
#define PDVFS_PROFILE16_P1_P16_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE16_P1_P16_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE16_P1_P16_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE16_P1_P16_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE16_P1_P16_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE16_P1_P16_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE16_P2                           0x2108
#define PDVFS_PROFILE16_P2_P16_EMA_SHIFT                                                0
#define PDVFS_PROFILE16_P2_P16_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE16_P2_P16_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE16_P2_P16_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE16_P2_P16_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE16_P2_P16_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE16_P2_P16_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE16_P2_P16_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE16_P2_P16_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE16_P2_P16_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE17_P0                           0x210c
#define PDVFS_PROFILE17_P0_P17_FRAC_SHIFT                                               0
#define PDVFS_PROFILE17_P0_P17_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE17_P0_P17_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE17_P0_P17_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE17_P0_P17_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE17_P0_P17_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE17_P0_P17_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE17_P0_P17_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE17_P1                           0x2110
#define PDVFS_PROFILE17_P1_P17_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE17_P1_P17_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE17_P1_P17_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE17_P1_P17_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE17_P1_P17_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE17_P1_P17_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE17_P2                           0x2114
#define PDVFS_PROFILE17_P2_P17_EMA_SHIFT                                                0
#define PDVFS_PROFILE17_P2_P17_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE17_P2_P17_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE17_P2_P17_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE17_P2_P17_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE17_P2_P17_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE17_P2_P17_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE17_P2_P17_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE17_P2_P17_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE17_P2_P17_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE18_P0                           0x2118
#define PDVFS_PROFILE18_P0_P18_FRAC_SHIFT                                               0
#define PDVFS_PROFILE18_P0_P18_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE18_P0_P18_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE18_P0_P18_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE18_P0_P18_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE18_P0_P18_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE18_P0_P18_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE18_P0_P18_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE18_P1                           0x211c
#define PDVFS_PROFILE18_P1_P18_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE18_P1_P18_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE18_P1_P18_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE18_P1_P18_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE18_P1_P18_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE18_P1_P18_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE18_P2                           0x2120
#define PDVFS_PROFILE18_P2_P18_EMA_SHIFT                                                0
#define PDVFS_PROFILE18_P2_P18_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE18_P2_P18_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE18_P2_P18_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE18_P2_P18_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE18_P2_P18_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE18_P2_P18_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE18_P2_P18_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE18_P2_P18_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE18_P2_P18_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE19_P0                           0x2124
#define PDVFS_PROFILE19_P0_P19_FRAC_SHIFT                                               0
#define PDVFS_PROFILE19_P0_P19_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE19_P0_P19_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE19_P0_P19_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE19_P0_P19_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE19_P0_P19_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE19_P0_P19_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE19_P0_P19_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE19_P1                           0x2128
#define PDVFS_PROFILE19_P1_P19_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE19_P1_P19_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE19_P1_P19_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE19_P1_P19_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE19_P1_P19_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE19_P1_P19_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE19_P2                           0x212c
#define PDVFS_PROFILE19_P2_P19_EMA_SHIFT                                                0
#define PDVFS_PROFILE19_P2_P19_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE19_P2_P19_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE19_P2_P19_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE19_P2_P19_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE19_P2_P19_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE19_P2_P19_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE19_P2_P19_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE19_P2_P19_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE19_P2_P19_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE20_P0                           0x2130
#define PDVFS_PROFILE20_P0_P20_FRAC_SHIFT                                               0
#define PDVFS_PROFILE20_P0_P20_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE20_P0_P20_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE20_P0_P20_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE20_P0_P20_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE20_P0_P20_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE20_P0_P20_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE20_P0_P20_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE20_P1                           0x2134
#define PDVFS_PROFILE20_P1_P20_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE20_P1_P20_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE20_P1_P20_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE20_P1_P20_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE20_P1_P20_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE20_P1_P20_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE20_P2                           0x2138
#define PDVFS_PROFILE20_P2_P20_EMA_SHIFT                                                0
#define PDVFS_PROFILE20_P2_P20_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE20_P2_P20_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE20_P2_P20_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE20_P2_P20_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE20_P2_P20_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE20_P2_P20_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE20_P2_P20_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE20_P2_P20_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE20_P2_P20_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE21_P0                           0x213c
#define PDVFS_PROFILE21_P0_P21_FRAC_SHIFT                                               0
#define PDVFS_PROFILE21_P0_P21_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE21_P0_P21_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE21_P0_P21_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE21_P0_P21_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE21_P0_P21_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE21_P0_P21_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE21_P0_P21_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE21_P1                           0x2140
#define PDVFS_PROFILE21_P1_P21_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE21_P1_P21_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE21_P1_P21_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE21_P1_P21_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE21_P1_P21_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE21_P1_P21_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE21_P2                           0x2144
#define PDVFS_PROFILE21_P2_P21_EMA_SHIFT                                                0
#define PDVFS_PROFILE21_P2_P21_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE21_P2_P21_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE21_P2_P21_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE21_P2_P21_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE21_P2_P21_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE21_P2_P21_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE21_P2_P21_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE21_P2_P21_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE21_P2_P21_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE22_P0                           0x2148
#define PDVFS_PROFILE22_P0_P22_FRAC_SHIFT                                               0
#define PDVFS_PROFILE22_P0_P22_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE22_P0_P22_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE22_P0_P22_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE22_P0_P22_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE22_P0_P22_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE22_P0_P22_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE22_P0_P22_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE22_P1                           0x214c
#define PDVFS_PROFILE22_P1_P22_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE22_P1_P22_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE22_P1_P22_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE22_P1_P22_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE22_P1_P22_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE22_P1_P22_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE22_P2                           0x2150
#define PDVFS_PROFILE22_P2_P22_EMA_SHIFT                                                0
#define PDVFS_PROFILE22_P2_P22_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE22_P2_P22_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE22_P2_P22_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE22_P2_P22_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE22_P2_P22_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE22_P2_P22_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE22_P2_P22_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE22_P2_P22_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE22_P2_P22_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE23_P0                           0x2154
#define PDVFS_PROFILE23_P0_P23_FRAC_SHIFT                                               0
#define PDVFS_PROFILE23_P0_P23_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE23_P0_P23_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE23_P0_P23_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE23_P0_P23_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE23_P0_P23_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE23_P0_P23_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE23_P0_P23_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE23_P1                           0x2158
#define PDVFS_PROFILE23_P1_P23_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE23_P1_P23_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE23_P1_P23_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE23_P1_P23_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE23_P1_P23_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE23_P1_P23_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE23_P2                           0x215c
#define PDVFS_PROFILE23_P2_P23_EMA_SHIFT                                                0
#define PDVFS_PROFILE23_P2_P23_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE23_P2_P23_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE23_P2_P23_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE23_P2_P23_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE23_P2_P23_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE23_P2_P23_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE23_P2_P23_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE23_P2_P23_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE23_P2_P23_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE24_P0                           0x2160
#define PDVFS_PROFILE24_P0_P24_FRAC_SHIFT                                               0
#define PDVFS_PROFILE24_P0_P24_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE24_P0_P24_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE24_P0_P24_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE24_P0_P24_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE24_P0_P24_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE24_P0_P24_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE24_P0_P24_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE24_P1                           0x2164
#define PDVFS_PROFILE24_P1_P24_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE24_P1_P24_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE24_P1_P24_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE24_P1_P24_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE24_P1_P24_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE24_P1_P24_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE24_P2                           0x2168
#define PDVFS_PROFILE24_P2_P24_EMA_SHIFT                                                0
#define PDVFS_PROFILE24_P2_P24_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE24_P2_P24_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE24_P2_P24_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE24_P2_P24_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE24_P2_P24_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE24_P2_P24_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE24_P2_P24_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE24_P2_P24_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE24_P2_P24_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE25_P0                           0x216c
#define PDVFS_PROFILE25_P0_P25_FRAC_SHIFT                                               0
#define PDVFS_PROFILE25_P0_P25_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE25_P0_P25_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE25_P0_P25_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE25_P0_P25_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE25_P0_P25_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE25_P0_P25_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE25_P0_P25_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE25_P1                           0x2170
#define PDVFS_PROFILE25_P1_P25_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE25_P1_P25_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE25_P1_P25_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE25_P1_P25_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE25_P1_P25_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE25_P1_P25_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE25_P2                           0x2174
#define PDVFS_PROFILE25_P2_P25_EMA_SHIFT                                                0
#define PDVFS_PROFILE25_P2_P25_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE25_P2_P25_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE25_P2_P25_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE25_P2_P25_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE25_P2_P25_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE25_P2_P25_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE25_P2_P25_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE25_P2_P25_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE25_P2_P25_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE26_P0                           0x2178
#define PDVFS_PROFILE26_P0_P26_FRAC_SHIFT                                               0
#define PDVFS_PROFILE26_P0_P26_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE26_P0_P26_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE26_P0_P26_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE26_P0_P26_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE26_P0_P26_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE26_P0_P26_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE26_P0_P26_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE26_P1                           0x217c
#define PDVFS_PROFILE26_P1_P26_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE26_P1_P26_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE26_P1_P26_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE26_P1_P26_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE26_P1_P26_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE26_P1_P26_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE26_P2                           0x2180
#define PDVFS_PROFILE26_P2_P26_EMA_SHIFT                                                0
#define PDVFS_PROFILE26_P2_P26_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE26_P2_P26_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE26_P2_P26_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE26_P2_P26_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE26_P2_P26_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE26_P2_P26_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE26_P2_P26_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE26_P2_P26_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE26_P2_P26_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE27_P0                           0x2184
#define PDVFS_PROFILE27_P0_P27_FRAC_SHIFT                                               0
#define PDVFS_PROFILE27_P0_P27_FRAC_MASK                                                0x00ffffff
#define PDVFS_PROFILE27_P0_P27_GPLL_DIV_SHIFT                                           24
#define PDVFS_PROFILE27_P0_P27_GPLL_DIV_MASK                                            0x1f000000
#define PDVFS_PROFILE27_P0_P27_VDCS_SEL_SHIFT                                           29
#define PDVFS_PROFILE27_P0_P27_VDCS_SEL_MASK                                            0x20000000
#define PDVFS_PROFILE27_P0_P27_VDCS_EN_SHIFT                                            30
#define PDVFS_PROFILE27_P0_P27_VDCS_EN_MASK                                             0x40000000
#define PDVFS_PROFILE27_P1                           0x2188
#define PDVFS_PROFILE27_P1_P27_FBDIV_SHIFT                                              0
#define PDVFS_PROFILE27_P1_P27_FBDIV_MASK                                               0x00000fff
#define PDVFS_PROFILE27_P1_P27_VOLT_0_SHIFT                                             12
#define PDVFS_PROFILE27_P1_P27_VOLT_0_MASK                                              0x000ff000
#define PDVFS_PROFILE27_P1_P27_VOLT_2_SHIFT                                             20
#define PDVFS_PROFILE27_P1_P27_VOLT_2_MASK                                              0x0ff00000
#define PDVFS_PROFILE27_P2                           0x218c
#define PDVFS_PROFILE27_P2_P27_EMA_SHIFT                                                0
#define PDVFS_PROFILE27_P2_P27_EMA_MASK                                                 0x00000007
#define PDVFS_PROFILE27_P2_P27_VDCS_CALIB_SHIFT                                         3
#define PDVFS_PROFILE27_P2_P27_VDCS_CALIB_MASK                                          0x00000ff8
#define PDVFS_PROFILE27_P2_P27_PLL_DIV_SHIFT                                            12
#define PDVFS_PROFILE27_P2_P27_PLL_DIV_MASK                                             0x0001f000
#define PDVFS_PROFILE27_P2_P27_VDCS_PATH_SHIFT                                          17
#define PDVFS_PROFILE27_P2_P27_VDCS_PATH_MASK                                           0x00060000
#define PDVFS_PROFILE27_P2_P27_VDCS_VD_PARAM_SHIFT                                      19
#define PDVFS_PROFILE27_P2_P27_VDCS_VD_PARAM_MASK                                       0x00180000
#define PDVFS_PROFILE0_GPU_NE_P0                     0x2190
#define PDVFS_PROFILE0_GPU_NE_P0_P0_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE0_GPU_NE_P0_P0_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE0_GPU_NE_P0_P0_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE0_GPU_NE_P0_P0_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE0_GPU_NE_P0_P0_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE0_GPU_NE_P1                     0x2194
#define PDVFS_PROFILE0_GPU_NE_P1_P0_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE0_GPU_NE_P1_P0_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE0_GPU_NE_P1_P0_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE0_GPU_NE_P1_P0_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE1_GPU_NE_P0                     0x2198
#define PDVFS_PROFILE1_GPU_NE_P0_P1_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE1_GPU_NE_P0_P1_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE1_GPU_NE_P0_P1_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE1_GPU_NE_P0_P1_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE1_GPU_NE_P0_P1_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE1_GPU_NE_P1                     0x219c
#define PDVFS_PROFILE1_GPU_NE_P1_P1_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE1_GPU_NE_P1_P1_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE1_GPU_NE_P1_P1_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE1_GPU_NE_P1_P1_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE2_GPU_NE_P0                     0x21a0
#define PDVFS_PROFILE2_GPU_NE_P0_P2_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE2_GPU_NE_P0_P2_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE2_GPU_NE_P0_P2_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE2_GPU_NE_P0_P2_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE2_GPU_NE_P0_P2_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE2_GPU_NE_P1                     0x21a4
#define PDVFS_PROFILE2_GPU_NE_P1_P2_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE2_GPU_NE_P1_P2_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE2_GPU_NE_P1_P2_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE2_GPU_NE_P1_P2_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE3_GPU_NE_P0                     0x21a8
#define PDVFS_PROFILE3_GPU_NE_P0_P3_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE3_GPU_NE_P0_P3_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE3_GPU_NE_P0_P3_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE3_GPU_NE_P0_P3_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE3_GPU_NE_P0_P3_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE3_GPU_NE_P1                     0x21ac
#define PDVFS_PROFILE3_GPU_NE_P1_P3_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE3_GPU_NE_P1_P3_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE3_GPU_NE_P1_P3_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE3_GPU_NE_P1_P3_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE4_GPU_NE_P0                     0x21b0
#define PDVFS_PROFILE4_GPU_NE_P0_P4_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE4_GPU_NE_P0_P4_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE4_GPU_NE_P0_P4_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE4_GPU_NE_P0_P4_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE4_GPU_NE_P0_P4_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE4_GPU_NE_P1                     0x21b4
#define PDVFS_PROFILE4_GPU_NE_P1_P4_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE4_GPU_NE_P1_P4_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE4_GPU_NE_P1_P4_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE4_GPU_NE_P1_P4_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE5_GPU_NE_P0                     0x21b8
#define PDVFS_PROFILE5_GPU_NE_P0_P5_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE5_GPU_NE_P0_P5_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE5_GPU_NE_P0_P5_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE5_GPU_NE_P0_P5_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE5_GPU_NE_P0_P5_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE5_GPU_NE_P1                     0x21bc
#define PDVFS_PROFILE5_GPU_NE_P1_P5_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE5_GPU_NE_P1_P5_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE5_GPU_NE_P1_P5_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE5_GPU_NE_P1_P5_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE6_GPU_NE_P0                     0x21c0
#define PDVFS_PROFILE6_GPU_NE_P0_P6_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE6_GPU_NE_P0_P6_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE6_GPU_NE_P0_P6_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE6_GPU_NE_P0_P6_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE6_GPU_NE_P0_P6_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE6_GPU_NE_P1                     0x21c4
#define PDVFS_PROFILE6_GPU_NE_P1_P6_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE6_GPU_NE_P1_P6_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE6_GPU_NE_P1_P6_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE6_GPU_NE_P1_P6_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE7_GPU_NE_P0                     0x21c8
#define PDVFS_PROFILE7_GPU_NE_P0_P7_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE7_GPU_NE_P0_P7_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE7_GPU_NE_P0_P7_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE7_GPU_NE_P0_P7_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE7_GPU_NE_P0_P7_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE7_GPU_NE_P1                     0x21cc
#define PDVFS_PROFILE7_GPU_NE_P1_P7_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE7_GPU_NE_P1_P7_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE7_GPU_NE_P1_P7_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE7_GPU_NE_P1_P7_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE8_GPU_NE_P0                     0x21d0
#define PDVFS_PROFILE8_GPU_NE_P0_P8_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE8_GPU_NE_P0_P8_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE8_GPU_NE_P0_P8_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE8_GPU_NE_P0_P8_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE8_GPU_NE_P0_P8_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE8_GPU_NE_P1                     0x21d4
#define PDVFS_PROFILE8_GPU_NE_P1_P8_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE8_GPU_NE_P1_P8_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE8_GPU_NE_P1_P8_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE8_GPU_NE_P1_P8_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE9_GPU_NE_P0                     0x21d8
#define PDVFS_PROFILE9_GPU_NE_P0_P9_FBDIV_GPU_NE_SHIFT                                  0
#define PDVFS_PROFILE9_GPU_NE_P0_P9_FBDIV_GPU_NE_MASK                                   0x00000fff
#define PDVFS_PROFILE9_GPU_NE_P0_P9_GPLL_DIV_GPU_NE_SHIFT                               12
#define PDVFS_PROFILE9_GPU_NE_P0_P9_GPLL_DIV_GPU_NE_MASK                                0x0001f000
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_CALIB_GPU_NE_SHIFT                             17
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_CALIB_GPU_NE_MASK                              0x03fe0000
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_PATH_GPU_NE_SHIFT                              26
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_PATH_GPU_NE_MASK                               0x0c000000
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_VD_PARAM_GPU_NE_SHIFT                          28
#define PDVFS_PROFILE9_GPU_NE_P0_P9_VDCS_VD_PARAM_GPU_NE_MASK                           0x30000000
#define PDVFS_PROFILE9_GPU_NE_P1                     0x21dc
#define PDVFS_PROFILE9_GPU_NE_P1_P9_FRAC_GPU_NE_SHIFT                                   0
#define PDVFS_PROFILE9_GPU_NE_P1_P9_FRAC_GPU_NE_MASK                                    0x00ffffff
#define PDVFS_PROFILE9_GPU_NE_P1_P9_PLL_DIV_GPU_NE_SHIFT                                24
#define PDVFS_PROFILE9_GPU_NE_P1_P9_PLL_DIV_GPU_NE_MASK                                 0x1f000000
#define PDVFS_PROFILE10_GPU_NE_P0                    0x21e0
#define PDVFS_PROFILE10_GPU_NE_P0_P10_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE10_GPU_NE_P0_P10_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE10_GPU_NE_P0_P10_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE10_GPU_NE_P0_P10_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE10_GPU_NE_P0_P10_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE10_GPU_NE_P1                    0x21e4
#define PDVFS_PROFILE10_GPU_NE_P1_P10_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE10_GPU_NE_P1_P10_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE10_GPU_NE_P1_P10_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE10_GPU_NE_P1_P10_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE11_GPU_NE_P0                    0x21e8
#define PDVFS_PROFILE11_GPU_NE_P0_P11_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE11_GPU_NE_P0_P11_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE11_GPU_NE_P0_P11_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE11_GPU_NE_P0_P11_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE11_GPU_NE_P0_P11_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE11_GPU_NE_P1                    0x21ec
#define PDVFS_PROFILE11_GPU_NE_P1_P11_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE11_GPU_NE_P1_P11_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE11_GPU_NE_P1_P11_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE11_GPU_NE_P1_P11_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE12_GPU_NE_P0                    0x21f0
#define PDVFS_PROFILE12_GPU_NE_P0_P12_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE12_GPU_NE_P0_P12_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE12_GPU_NE_P0_P12_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE12_GPU_NE_P0_P12_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE12_GPU_NE_P0_P12_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE12_GPU_NE_P1                    0x21f4
#define PDVFS_PROFILE12_GPU_NE_P1_P12_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE12_GPU_NE_P1_P12_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE12_GPU_NE_P1_P12_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE12_GPU_NE_P1_P12_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE13_GPU_NE_P0                    0x21f8
#define PDVFS_PROFILE13_GPU_NE_P0_P13_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE13_GPU_NE_P0_P13_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE13_GPU_NE_P0_P13_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE13_GPU_NE_P0_P13_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE13_GPU_NE_P0_P13_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE13_GPU_NE_P1                    0x21fc
#define PDVFS_PROFILE13_GPU_NE_P1_P13_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE13_GPU_NE_P1_P13_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE13_GPU_NE_P1_P13_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE13_GPU_NE_P1_P13_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE14_GPU_NE_P0                    0x2200
#define PDVFS_PROFILE14_GPU_NE_P0_P14_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE14_GPU_NE_P0_P14_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE14_GPU_NE_P0_P14_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE14_GPU_NE_P0_P14_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE14_GPU_NE_P0_P14_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE14_GPU_NE_P1                    0x2204
#define PDVFS_PROFILE14_GPU_NE_P1_P14_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE14_GPU_NE_P1_P14_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE14_GPU_NE_P1_P14_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE14_GPU_NE_P1_P14_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE15_GPU_NE_P0                    0x2208
#define PDVFS_PROFILE15_GPU_NE_P0_P15_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE15_GPU_NE_P0_P15_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE15_GPU_NE_P0_P15_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE15_GPU_NE_P0_P15_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE15_GPU_NE_P0_P15_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE15_GPU_NE_P1                    0x220c
#define PDVFS_PROFILE15_GPU_NE_P1_P15_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE15_GPU_NE_P1_P15_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE15_GPU_NE_P1_P15_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE15_GPU_NE_P1_P15_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE16_GPU_NE_P0                    0x2210
#define PDVFS_PROFILE16_GPU_NE_P0_P16_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE16_GPU_NE_P0_P16_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE16_GPU_NE_P0_P16_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE16_GPU_NE_P0_P16_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE16_GPU_NE_P0_P16_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE16_GPU_NE_P1                    0x2214
#define PDVFS_PROFILE16_GPU_NE_P1_P16_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE16_GPU_NE_P1_P16_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE16_GPU_NE_P1_P16_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE16_GPU_NE_P1_P16_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE17_GPU_NE_P0                    0x2218
#define PDVFS_PROFILE17_GPU_NE_P0_P17_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE17_GPU_NE_P0_P17_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE17_GPU_NE_P0_P17_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE17_GPU_NE_P0_P17_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE17_GPU_NE_P0_P17_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE17_GPU_NE_P1                    0x221c
#define PDVFS_PROFILE17_GPU_NE_P1_P17_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE17_GPU_NE_P1_P17_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE17_GPU_NE_P1_P17_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE17_GPU_NE_P1_P17_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE18_GPU_NE_P0                    0x2220
#define PDVFS_PROFILE18_GPU_NE_P0_P18_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE18_GPU_NE_P0_P18_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE18_GPU_NE_P0_P18_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE18_GPU_NE_P0_P18_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE18_GPU_NE_P0_P18_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE18_GPU_NE_P1                    0x2224
#define PDVFS_PROFILE18_GPU_NE_P1_P18_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE18_GPU_NE_P1_P18_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE18_GPU_NE_P1_P18_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE18_GPU_NE_P1_P18_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_PROFILE19_GPU_NE_P0                    0x2228
#define PDVFS_PROFILE19_GPU_NE_P0_P19_FBDIV_GPU_NE_SHIFT                                0
#define PDVFS_PROFILE19_GPU_NE_P0_P19_FBDIV_GPU_NE_MASK                                 0x00000fff
#define PDVFS_PROFILE19_GPU_NE_P0_P19_GPLL_DIV_GPU_NE_SHIFT                             12
#define PDVFS_PROFILE19_GPU_NE_P0_P19_GPLL_DIV_GPU_NE_MASK                              0x0001f000
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_CALIB_GPU_NE_SHIFT                           17
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_CALIB_GPU_NE_MASK                            0x03fe0000
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_PATH_GPU_NE_SHIFT                            26
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_PATH_GPU_NE_MASK                             0x0c000000
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_VD_PARAM_GPU_NE_SHIFT                        28
#define PDVFS_PROFILE19_GPU_NE_P0_P19_VDCS_VD_PARAM_GPU_NE_MASK                         0x30000000
#define PDVFS_PROFILE19_GPU_NE_P1                    0x222c
#define PDVFS_PROFILE19_GPU_NE_P1_P19_FRAC_GPU_NE_SHIFT                                 0
#define PDVFS_PROFILE19_GPU_NE_P1_P19_FRAC_GPU_NE_MASK                                  0x00ffffff
#define PDVFS_PROFILE19_GPU_NE_P1_P19_PLL_DIV_GPU_NE_SHIFT                              24
#define PDVFS_PROFILE19_GPU_NE_P1_P19_PLL_DIV_GPU_NE_MASK                               0x1f000000
#define PDVFS_CMD_VDCS_VOLT_CFG                      0x2230
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_CALIB_GPU_NE_SHIFT                             0
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_CALIB_GPU_NE_MASK                              0x000001ff
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_PATH_GPU_NE_SHIFT                              9
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_PATH_GPU_NE_MASK                               0x00000600
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_CALIB_SHIFT                                    11
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_CALIB_MASK                                     0x000ff800
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_PATH_SHIFT                                     20
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_VDCS_PATH_MASK                                      0x00300000
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_CH2_VOLT_DATA_SHIFT                                 22
#define PDVFS_CMD_VDCS_VOLT_CFG_CMD_CH2_VOLT_DATA_MASK                                  0x3fc00000
#define PDVFS_CMD_MODE_START                         0x2234
#define PDVFS_CMD_MODE_START_CMD_DVFS_START_SHIFT                                       0
#define PDVFS_MODE_CFG                               0x2238
#define PDVFS_MODE_CFG_CMD_QUEUE_MODE_SHIFT                                             0
#define PDVFS_MODE_CFG_CMD_QUEUE_MODE_MASK                                              0x00000001
#define PDVFS_MODE_CFG_NORMAL_OR_LINK_MODE_SHIFT                                        1
#define PDVFS_MODE_CFG_NORMAL_OR_LINK_MODE_MASK                                         0x00000002
#define PDVFS_MODE_CFG_VOLT0_SEL_ACK_MODE_SHIFT                                         2
#define PDVFS_MODE_CFG_VOLT0_SEL_ACK_MODE_MASK                                          0x00000004
#define PDVFS_MODE_CFG_VOLT1_SEL_ACK_MODE_SHIFT                                         3
#define PDVFS_MODE_CFG_VOLT1_SEL_ACK_MODE_MASK                                          0x00000008
#define PDVFS_MODE_CFG_ONE_CTRL_TWO_MODE_SHIFT                                          4
#define PDVFS_MODE_CFG_ONE_CTRL_TWO_MODE_MASK                                           0x00000010
#define PDVFS_MODE_CFG_VOLT0_DVS_MODE_SHIFT                                             5
#define PDVFS_MODE_CFG_VOLT0_DVS_MODE_MASK                                              0x00000020
#define PDVFS_MODE_CFG_VOLT1_DVS_MODE_SHIFT                                             6
#define PDVFS_MODE_CFG_VOLT1_DVS_MODE_MASK                                              0x00000040
#define PDVFS_MODE_CFG_VOLT0_DVS_WAIT_MODE_SHIFT                                        7
#define PDVFS_MODE_CFG_VOLT0_DVS_WAIT_MODE_MASK                                         0x00000080
#define PDVFS_MODE_CFG_VOLT1_DVS_WAIT_MODE_SHIFT                                        8
#define PDVFS_MODE_CFG_VOLT1_DVS_WAIT_MODE_MASK                                         0x00000100
#define PDVFS_MODE_CFG_FREQ_UP_SCALE_MODE_SHIFT                                         9
#define PDVFS_MODE_CFG_FREQ_UP_SCALE_MODE_MASK                                          0x00000200
#define PDVFS_MODE_CFG_FREQ_DN_SCALE_MODE_SHIFT                                         10
#define PDVFS_MODE_CFG_FREQ_DN_SCALE_MODE_MASK                                          0x00000400
#define PDVFS_MODE_CFG_AFTC_MODE_SHIFT                                                  11
#define PDVFS_MODE_CFG_AFTC_MODE_MASK                                                   0x00000800
#define PDVFS_MODE_CFG_MODE1_BAKUP_MODE_SHIFT                                           12
#define PDVFS_MODE_CFG_MODE1_BAKUP_MODE_MASK                                            0x00001000
#define PDVFS_MODE_CFG_MODE1_MODE2_SEL_SHIFT                                            13
#define PDVFS_MODE_CFG_MODE1_MODE2_SEL_MASK                                             0x00002000
#define PDVFS_MODE_CFG_GPU_MODE_SHIFT                                                   14
#define PDVFS_MODE_CFG_GPU_MODE_MASK                                                    0x00004000
#define PDVFS_MODE_CFG_MIN_FREQ_TRANS_MODE_SHIFT                                        15
#define PDVFS_MODE_CFG_MIN_FREQ_TRANS_MODE_MASK                                         0x00008000
#define PDVFS_BYPASS_CFG                             0x223c
#define PDVFS_BYPASS_CFG_BYPASS_PIPELINE_SHIFT                                          0
#define PDVFS_BYPASS_CFG_BYPASS_PIPELINE_MASK                                           0x00000001
#define PDVFS_BYPASS_CFG_BYPASS_VOLT_CONST_SHIFT                                        1
#define PDVFS_BYPASS_CFG_BYPASS_VOLT_CONST_MASK                                         0x00000002
#define PDVFS_BYPASS_CFG_VOLT0_BYPASS_DVS_POWER_ON_SHIFT                                2
#define PDVFS_BYPASS_CFG_VOLT0_BYPASS_DVS_POWER_ON_MASK                                 0x00000004
#define PDVFS_BYPASS_CFG_VOLT0_BYPASS_DVS_POWER_OFF_SHIFT                               3
#define PDVFS_BYPASS_CFG_VOLT0_BYPASS_DVS_POWER_OFF_MASK                                0x00000008
#define PDVFS_BYPASS_CFG_BYPASS_PLL0_TIMEOUT_SHIFT                                      4
#define PDVFS_BYPASS_CFG_BYPASS_PLL0_TIMEOUT_MASK                                       0x00000010
#define PDVFS_BYPASS_CFG_BYPASS_PLL1_TIMEOUT_SHIFT                                      5
#define PDVFS_BYPASS_CFG_BYPASS_PLL1_TIMEOUT_MASK                                       0x00000020
#define PDVFS_BYPASS_CFG_BYPASS_VDCS0_CS_SHIFT                                          6
#define PDVFS_BYPASS_CFG_BYPASS_VDCS0_CS_MASK                                           0x00000040
#define PDVFS_BYPASS_CFG_BYPASS_VDCS1_CS_SHIFT                                          7
#define PDVFS_BYPASS_CFG_BYPASS_VDCS1_CS_MASK                                           0x00000080
#define PDVFS_BYPASS_CFG_BYPASS_VDCS0_DIG_RST_SHIFT                                     8
#define PDVFS_BYPASS_CFG_BYPASS_VDCS0_DIG_RST_MASK                                      0x00000100
#define PDVFS_BYPASS_CFG_BYPASS_VDCS1_DIG_RST_SHIFT                                     9
#define PDVFS_BYPASS_CFG_BYPASS_VDCS1_DIG_RST_MASK                                      0x00000200
#define PDVFS_BYPASS_CFG_BYPASS_VDCS_POWER_DOWN_SHIFT                                   10
#define PDVFS_BYPASS_CFG_BYPASS_VDCS_POWER_DOWN_MASK                                    0x00000400
#define PDVFS_BYPASS_CFG_BYPASS_VDCS_SHIFT                                              11
#define PDVFS_BYPASS_CFG_BYPASS_VDCS_MASK                                               0x00000800
#define PDVFS_TIME_CFG                               0x2240
#define PDVFS_TIME_CFG_GT_TIME_CFG_SHIFT                                                0
#define PDVFS_TIME_CFG_GT_TIME_CFG_MASK                                                 0x000000ff
#define PDVFS_TIME_CFG_EMA_TIME_CFG_SHIFT                                               8
#define PDVFS_TIME_CFG_EMA_TIME_CFG_MASK                                                0x0000ff00
#define PDVFS_TIME_CFG_DIV_TIME_CFG_SHIFT                                               16
#define PDVFS_TIME_CFG_DIV_TIME_CFG_MASK                                                0x00ff0000
#define PDVFS_TIME_CFG_PIPELINE_TIME_CFG_SHIFT                                          24
#define PDVFS_TIME_CFG_PIPELINE_TIME_CFG_MASK                                           0xff000000
#define PDVFS_VOLT0_TIMEOUT_CFG                      0x2244
#define PDVFS_VOLT0_TIMEOUT_CFG_VOLT0_PRE_TIMEOUT_CFG_SHIFT                             0
#define PDVFS_VOLT0_TIMEOUT_CFG_VOLT0_PRE_TIMEOUT_CFG_MASK                              0x0000ffff
#define PDVFS_VOLT0_TIMEOUT_CFG_VOLT0_POST_TIMEOUT_CFG_SHIFT                            16
#define PDVFS_VOLT0_TIMEOUT_CFG_VOLT0_POST_TIMEOUT_CFG_MASK                             0xffff0000
#define PDVFS_VOLT1_TIMEOUT_CFG                      0x2248
#define PDVFS_VOLT1_TIMEOUT_CFG_VOLT1_PRE_TIMEOUT_CFG_SHIFT                             0
#define PDVFS_VOLT1_TIMEOUT_CFG_VOLT1_PRE_TIMEOUT_CFG_MASK                              0x0000ffff
#define PDVFS_VOLT1_TIMEOUT_CFG_VOLT1_POST_TIMEOUT_CFG_SHIFT                            16
#define PDVFS_VOLT1_TIMEOUT_CFG_VOLT1_POST_TIMEOUT_CFG_MASK                             0xffff0000
#define PDVFS_VOLT0_RATE_CFG                         0x224c
#define PDVFS_VOLT0_RATE_CFG_VOLT0_VOLT_RATE_UP_CFG_SHIFT                               0
#define PDVFS_VOLT0_RATE_CFG_VOLT0_VOLT_RATE_UP_CFG_MASK                                0x00003fff
#define PDVFS_VOLT0_RATE_CFG_VOLT0_VOLT_RATE_DN_CFG_SHIFT                               14
#define PDVFS_VOLT0_RATE_CFG_VOLT0_VOLT_RATE_DN_CFG_MASK                                0x0fffc000
#define PDVFS_VOLT1_RATE_CFG                         0x2250
#define PDVFS_VOLT1_RATE_CFG_VOLT1_VOLT_RATE_UP_CFG_SHIFT                               0
#define PDVFS_VOLT1_RATE_CFG_VOLT1_VOLT_RATE_UP_CFG_MASK                                0x00003fff
#define PDVFS_VOLT1_RATE_CFG_VOLT1_VOLT_RATE_DN_CFG_SHIFT                               14
#define PDVFS_VOLT1_RATE_CFG_VOLT1_VOLT_RATE_DN_CFG_MASK                                0x0fffc000
#define PDVFS_VOLT0_PRE_TIME_CFG                     0x2254
#define PDVFS_VOLT0_PRE_TIME_CFG_VOLT0_PRE_TIME_UP_CFG_SHIFT                            0
#define PDVFS_VOLT0_PRE_TIME_CFG_VOLT0_PRE_TIME_UP_CFG_MASK                             0x000003ff
#define PDVFS_VOLT0_PRE_TIME_CFG_VOLT0_PRE_TIME_DN_CFG_SHIFT                            10
#define PDVFS_VOLT0_PRE_TIME_CFG_VOLT0_PRE_TIME_DN_CFG_MASK                             0x000ffc00
#define PDVFS_VOLT1_PRE_TIME_CFG                     0x2258
#define PDVFS_VOLT1_PRE_TIME_CFG_VOLT1_PRE_TIME_UP_CFG_SHIFT                            0
#define PDVFS_VOLT1_PRE_TIME_CFG_VOLT1_PRE_TIME_UP_CFG_MASK                             0x000003ff
#define PDVFS_VOLT1_PRE_TIME_CFG_VOLT1_PRE_TIME_DN_CFG_SHIFT                            10
#define PDVFS_VOLT1_PRE_TIME_CFG_VOLT1_PRE_TIME_DN_CFG_MASK                             0x000ffc00
#define PDVFS_VOLT0_FIX_TIME_CFG                     0x225c
#define PDVFS_VOLT0_FIX_TIME_CFG_VOLT0_FIX_TIME_UP_CFG_SHIFT                            0
#define PDVFS_VOLT0_FIX_TIME_CFG_VOLT0_FIX_TIME_UP_CFG_MASK                             0x000003ff
#define PDVFS_VOLT0_FIX_TIME_CFG_VOLT0_FIX_TIME_DN_CFG_SHIFT                            10
#define PDVFS_VOLT0_FIX_TIME_CFG_VOLT0_FIX_TIME_DN_CFG_MASK                             0x000ffc00
#define PDVFS_VOLT1_FIX_TIME_CFG                     0x2260
#define PDVFS_VOLT1_FIX_TIME_CFG_VOLT1_FIX_TIME_UP_CFG_SHIFT                            0
#define PDVFS_VOLT1_FIX_TIME_CFG_VOLT1_FIX_TIME_UP_CFG_MASK                             0x000003ff
#define PDVFS_VOLT1_FIX_TIME_CFG_VOLT1_FIX_TIME_DN_CFG_SHIFT                            10
#define PDVFS_VOLT1_FIX_TIME_CFG_VOLT1_FIX_TIME_DN_CFG_MASK                             0x000ffc00
#define PDVFS_VOLT0_OPEN_CLOSE_TIME_CFG              0x2264
#define PDVFS_VOLT0_OPEN_CLOSE_TIME_CFG_VOLT0_OPEN_TIME_CFG_SHIFT                       0
#define PDVFS_VOLT0_OPEN_CLOSE_TIME_CFG_VOLT0_OPEN_TIME_CFG_MASK                        0x000003ff
#define PDVFS_VOLT0_OPEN_CLOSE_TIME_CFG_VOLT0_CLOSE_TIME_CFG_SHIFT                      10
#define PDVFS_VOLT0_OPEN_CLOSE_TIME_CFG_VOLT0_CLOSE_TIME_CFG_MASK                       0x000ffc00
#define PDVFS_VOLT1_OPEN_CLOSE_TIME_CFG              0x2268
#define PDVFS_VOLT1_OPEN_CLOSE_TIME_CFG_VOLT1_OPEN_TIME_CFG_SHIFT                       0
#define PDVFS_VOLT1_OPEN_CLOSE_TIME_CFG_VOLT1_OPEN_TIME_CFG_MASK                        0x000003ff
#define PDVFS_VOLT1_OPEN_CLOSE_TIME_CFG_VOLT1_CLOSE_TIME_CFG_SHIFT                      10
#define PDVFS_VOLT1_OPEN_CLOSE_TIME_CFG_VOLT1_CLOSE_TIME_CFG_MASK                       0x000ffc00
#define PDVFS_US_CFG                                 0x226c
#define PDVFS_US_CFG_US_CFG_SHIFT                                                       0
#define PDVFS_US_CFG_US_CFG_MASK                                                        0x000003ff
#define PDVFS_NORMAL_VOLT_MEM_VOTE                   0x2270
#define PDVFS_NORMAL_VOLT_MEM_VOTE_LINK_MEM_VOTE_SHIFT                                  8
#define PDVFS_NORMAL_VOLT_MEM_VOTE_LINK_MEM_VOTE_MASK                                   0x00000100
#define PDVFS_LINK_MEM_STAGE_CFG                     0x2274
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE0_CFG_SHIFT                                  0
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE0_CFG_MASK                                   0x000000ff
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE1_CFG_SHIFT                                  8
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE1_CFG_MASK                                   0x0000ff00
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE2_CFG_SHIFT                                  16
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE2_CFG_MASK                                   0x00ff0000
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE3_CFG_SHIFT                                  24
#define PDVFS_LINK_MEM_STAGE_CFG_VOLT_STAGE3_CFG_MASK                                   0xff000000
#define PDVFS_LINK_MEM_CFG_P0                        0x2278
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE0_MEM_DATA_SHIFT                                0
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE0_MEM_DATA_MASK                                 0x000000ff
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE1_MEM_DATA_SHIFT                                8
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE1_MEM_DATA_MASK                                 0x0000ff00
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE2_MEM_DATA_SHIFT                                16
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE2_MEM_DATA_MASK                                 0x00ff0000
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE3_MEM_DATA_SHIFT                                24
#define PDVFS_LINK_MEM_CFG_P0_VOLT_STAGE3_MEM_DATA_MASK                                 0xff000000
#define PDVFS_LINK_MEM_CFG_P1                        0x227c
#define PDVFS_LINK_MEM_CFG_P1_VOLT_STAGE4_MEM_DATA_SHIFT                                0
#define PDVFS_LINK_MEM_CFG_P1_VOLT_STAGE4_MEM_DATA_MASK                                 0x000000ff
#define PDVFS_PLL_TIMEOUT_CFG                        0x2280
#define PDVFS_PLL_TIMEOUT_CFG_PLL0_TIMEOUT_CFG_SHIFT                                    0
#define PDVFS_PLL_TIMEOUT_CFG_PLL0_TIMEOUT_CFG_MASK                                     0x000003ff
#define PDVFS_PLL_TIMEOUT_CFG_PLL1_TIMEOUT_CFG_SHIFT                                    10
#define PDVFS_PLL_TIMEOUT_CFG_PLL1_TIMEOUT_CFG_MASK                                     0x000ffc00
#define PDVFS_PLL0_SCALE_CFG                         0x2284
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_FBDIV_IND_SHIFT                                  0
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_FBDIV_IND_MASK                                   0x00000001
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_FRAC_IND_SHIFT                                   1
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_FRAC_IND_MASK                                    0x00000002
#define PDVFS_PLL0_SCALE_CFG_PLL0_CS_OPEN_THRESHOLD_SHIFT                               2
#define PDVFS_PLL0_SCALE_CFG_PLL0_CS_OPEN_THRESHOLD_MASK                                0x0000003c
#define PDVFS_PLL0_SCALE_CFG_PLL0_MULTIPLE_COARSE_STEP_SHIFT                            6
#define PDVFS_PLL0_SCALE_CFG_PLL0_MULTIPLE_COARSE_STEP_MASK                             0x000003c0
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_WAIT_TIME_CFG_SHIFT                              10
#define PDVFS_PLL0_SCALE_CFG_PLL0_STEP_WAIT_TIME_CFG_MASK                               0x00003c00
#define PDVFS_PLL0_SCALE_CFG_PLL0_FINE_TUNE_UP_EN_SHIFT                                 14
#define PDVFS_PLL0_SCALE_CFG_PLL0_FINE_TUNE_UP_EN_MASK                                  0x00004000
#define PDVFS_PLL0_SCALE_CFG_PLL0_FINE_TUNE_DN_EN_SHIFT                                 15
#define PDVFS_PLL0_SCALE_CFG_PLL0_FINE_TUNE_DN_EN_MASK                                  0x00008000
#define PDVFS_PLL1_SCALE_CFG                         0x2288
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_FBDIV_IND_SHIFT                                  0
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_FBDIV_IND_MASK                                   0x00000001
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_FRAC_IND_SHIFT                                   1
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_FRAC_IND_MASK                                    0x00000002
#define PDVFS_PLL1_SCALE_CFG_PLL1_CS_OPEN_THRESHOLD_SHIFT                               2
#define PDVFS_PLL1_SCALE_CFG_PLL1_CS_OPEN_THRESHOLD_MASK                                0x0000003c
#define PDVFS_PLL1_SCALE_CFG_PLL1_MULTIPLE_COARSE_STEP_SHIFT                            6
#define PDVFS_PLL1_SCALE_CFG_PLL1_MULTIPLE_COARSE_STEP_MASK                             0x000003c0
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_WAIT_TIME_CFG_SHIFT                              10
#define PDVFS_PLL1_SCALE_CFG_PLL1_STEP_WAIT_TIME_CFG_MASK                               0x00003c00
#define PDVFS_PLL1_SCALE_CFG_PLL1_FINE_TUNE_UP_EN_SHIFT                                 14
#define PDVFS_PLL1_SCALE_CFG_PLL1_FINE_TUNE_UP_EN_MASK                                  0x00004000
#define PDVFS_PLL1_SCALE_CFG_PLL1_FINE_TUNE_DN_EN_SHIFT                                 15
#define PDVFS_PLL1_SCALE_CFG_PLL1_FINE_TUNE_DN_EN_MASK                                  0x00008000
#define PDVFS_PROFILE_NUM_CFG                        0x228c
#define PDVFS_PROFILE_NUM_CFG_MAX_PROFILE_CFG_SHIFT                                     0
#define PDVFS_PROFILE_NUM_CFG_MAX_PROFILE_CFG_MASK                                      0x0000001f
#define PDVFS_PROFILE_NUM_CFG_VDCS_PROFILE_CFG_SHIFT                                    5
#define PDVFS_PROFILE_NUM_CFG_VDCS_PROFILE_CFG_MASK                                     0x000003e0
#define PDVFS_PLL0_LOWEST_FBDIV                      0x2290
#define PDVFS_PLL0_LOWEST_FBDIV_PLL0_LOWEST_FBDIV_CFG_SHIFT                             0
#define PDVFS_PLL0_LOWEST_FBDIV_PLL0_LOWEST_FBDIV_CFG_MASK                              0x00000fff
#define PDVFS_PLL0_LOWEST_FRAC                       0x2294
#define PDVFS_PLL0_LOWEST_FRAC_PLL0_LOWEST_FRAC_CFG_SHIFT                               0
#define PDVFS_PLL0_LOWEST_FRAC_PLL0_LOWEST_FRAC_CFG_MASK                                0x00ffffff
#define PDVFS_PLL1_LOWEST_FBDIV                      0x2298
#define PDVFS_PLL1_LOWEST_FBDIV_PLL1_LOWEST_FBDIV_CFG_SHIFT                             0
#define PDVFS_PLL1_LOWEST_FBDIV_PLL1_LOWEST_FBDIV_CFG_MASK                              0x00000fff
#define PDVFS_PLL1_LOWEST_FRAC                       0x229c
#define PDVFS_PLL1_LOWEST_FRAC_PLL1_LOWEST_FRAC_CFG_SHIFT                               0
#define PDVFS_PLL1_LOWEST_FRAC_PLL1_LOWEST_FRAC_CFG_MASK                                0x00ffffff
#define PDVFS_PLL0_HIGHEST_FBDIV                     0x22a0
#define PDVFS_PLL0_HIGHEST_FBDIV_PLL0_HIGHEST_FBDIV_CFG_SHIFT                           0
#define PDVFS_PLL0_HIGHEST_FBDIV_PLL0_HIGHEST_FBDIV_CFG_MASK                            0x00000fff
#define PDVFS_PLL0_HIGHEST_FRAC                      0x22a4
#define PDVFS_PLL0_HIGHEST_FRAC_PLL0_HIGHEST_FRAC_CFG_SHIFT                             0
#define PDVFS_PLL0_HIGHEST_FRAC_PLL0_HIGHEST_FRAC_CFG_MASK                              0x00ffffff
#define PDVFS_PLL1_HIGHEST_FBDIV                     0x22a8
#define PDVFS_PLL1_HIGHEST_FBDIV_PLL1_HIGHEST_FBDIV_CFG_SHIFT                           0
#define PDVFS_PLL1_HIGHEST_FBDIV_PLL1_HIGHEST_FBDIV_CFG_MASK                            0x00000fff
#define PDVFS_PLL1_HIGHEST_FRAC                      0x22ac
#define PDVFS_PLL1_HIGHEST_FRAC_PLL1_HIGHEST_FRAC_CFG_SHIFT                             0
#define PDVFS_PLL1_HIGHEST_FRAC_PLL1_HIGHEST_FRAC_CFG_MASK                              0x00ffffff
#define PDVFS_DELTA_FBDIV                            0x22b0
#define PDVFS_DELTA_FBDIV_DELTA_FBDIV_CFG_SHIFT                                         0
#define PDVFS_DELTA_FBDIV_DELTA_FBDIV_CFG_MASK                                          0x00000fff
#define PDVFS_DELTA_FRAC                             0x22b4
#define PDVFS_DELTA_FRAC_DELTA_FRAC_CFG_SHIFT                                           0
#define PDVFS_DELTA_FRAC_DELTA_FRAC_CFG_MASK                                            0x00ffffff
#define PDVFS_QUEUE_MASK0                            0x22b8
#define PDVFS_QUEUE_MASK1                            0x22bc
#define PDVFS_SW_PROFILE_VOTE                        0x22c0
#define PDVFS_SW_PROFILE_VOTE_SW_DATA_SHIFT                                             0
#define PDVFS_SW_PROFILE_VOTE_SW_DATA_MASK                                              0x0000001f
#define PDVFS_SW_PROFILE_VOTE_SW_DVLD_SHIFT                                             5
#define PDVFS_SW_PROFILE_VOTE_SW_ACK_SHIFT                                              6
#define PDVFS_SW_PROFILE_VOTE_SW_ACK_MASK                                               0x00000040
#define PDVFS_CMD_VD_PARAM                           0x22c4
#define PDVFS_CMD_VD_PARAM_CMD_VDCS_VD_PARAM_GPU_NE_SHIFT                               0
#define PDVFS_CMD_VD_PARAM_CMD_VDCS_VD_PARAM_GPU_NE_MASK                                0x00000003
#define PDVFS_CMD_VD_PARAM_CMD_VDCS_VD_PARAM_SHIFT                                      2
#define PDVFS_CMD_VD_PARAM_CMD_VDCS_VD_PARAM_MASK                                       0x0000000c
#define PDVFS_SOFT_VOLT0                             0x22c8
#define PDVFS_SOFT_VOLT0_SOFT_VOLT0_DATA_SHIFT                                          0
#define PDVFS_SOFT_VOLT0_SOFT_VOLT0_DATA_MASK                                           0x000000ff
#define PDVFS_SOFT_VOLT0_SOFT_VOLT0_DVLD_SHIFT                                          8
#define PDVFS_SOFT_VOLT0_SOFT_VOLT0_DVLD_MASK                                           0x00000100
#define PDVFS_SOFT_VOLT0_SOFT_EN_VOLT0_SHIFT                                            9
#define PDVFS_SOFT_VOLT0_SOFT_EN_VOLT0_MASK                                             0x00000200
#define PDVFS_SOFT_VOLT1                             0x22cc
#define PDVFS_SOFT_VOLT1_SOFT_VOLT1_DATA_SHIFT                                          0
#define PDVFS_SOFT_VOLT1_SOFT_VOLT1_DATA_MASK                                           0x000000ff
#define PDVFS_SOFT_VOLT1_SOFT_VOLT1_DVLD_SHIFT                                          8
#define PDVFS_SOFT_VOLT1_SOFT_VOLT1_DVLD_MASK                                           0x00000100
#define PDVFS_SOFT_VOLT1_SOFT_EN_VOLT1_SHIFT                                            9
#define PDVFS_SOFT_VOLT1_SOFT_EN_VOLT1_MASK                                             0x00000200
#define PDVFS_SOFT_VOLT2                             0x22d0
#define PDVFS_SOFT_VOLT2_SOFT_VOLT2_DATA_SHIFT                                          0
#define PDVFS_SOFT_VOLT2_SOFT_VOLT2_DATA_MASK                                           0x000000ff
#define PDVFS_SOFT_VOLT2_SOFT_VOLT2_DVLD_SHIFT                                          8
#define PDVFS_SOFT_VOLT2_SOFT_VOLT2_DVLD_MASK                                           0x00000100
#define PDVFS_SOFT_VOLT2_SOFT_EN_VOLT2_SHIFT                                            9
#define PDVFS_SOFT_VOLT2_SOFT_EN_VOLT2_MASK                                             0x00000200
#define PDVFS_SOFT_GT_SW_PIPELINE                    0x22d4
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_PIPELINE_SHIFT                                0
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_PIPELINE_MASK                                 0x00000001
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_PIPELINE_SHIFT                                   1
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_PIPELINE_MASK                                    0x00000002
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_GT_GPLL_SHIFT                                 2
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_GT_GPLL_MASK                                  0x00000004
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_GT_GPLL_SHIFT                                    3
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_GT_GPLL_MASK                                     0x00000008
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_GT_GPLL_NE_SHIFT                              4
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_GT_GPLL_NE_MASK                               0x00000010
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_GT_GPLL_NE_SHIFT                                 5
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_GT_GPLL_NE_MASK                                  0x00000020
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_SW_SEL_SHIFT                                  6
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_SW_SEL_MASK                                   0x00000040
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_SW_SEL_SHIFT                                     7
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_SW_SEL_MASK                                      0x00000080
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_VDCS_SEL_SHIFT                                8
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_EN_VDCS_SEL_MASK                                 0x00000100
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_VDCS_SEL_SHIFT                                   9
#define PDVFS_SOFT_GT_SW_PIPELINE_SOFT_VDCS_SEL_MASK                                    0x00000200
#define PDVFS_SOFT_DIV                               0x22d8
#define PDVFS_SOFT_DIV_SOFT_GPLL_DIV_SHIFT                                              0
#define PDVFS_SOFT_DIV_SOFT_GPLL_DIV_MASK                                               0x0000003f
#define PDVFS_SOFT_DIV_SOFT_EN_GPLL_DIV_SHIFT                                           6
#define PDVFS_SOFT_DIV_SOFT_EN_GPLL_DIV_MASK                                            0x00000040
#define PDVFS_SOFT_DIV_SOFT_PLL_DIV_SHIFT                                               7
#define PDVFS_SOFT_DIV_SOFT_PLL_DIV_MASK                                                0x00001f80
#define PDVFS_SOFT_DIV_SOFT_EN_PLL_DIV_SHIFT                                            13
#define PDVFS_SOFT_DIV_SOFT_EN_PLL_DIV_MASK                                             0x00002000
#define PDVFS_SOFT_DIV_NE                            0x22dc
#define PDVFS_SOFT_DIV_NE_SOFT_GPLL_DIV_NE_SHIFT                                        0
#define PDVFS_SOFT_DIV_NE_SOFT_GPLL_DIV_NE_MASK                                         0x0000003f
#define PDVFS_SOFT_DIV_NE_SOFT_EN_GPLL_DIV_NE_SHIFT                                     6
#define PDVFS_SOFT_DIV_NE_SOFT_EN_GPLL_DIV_NE_MASK                                      0x00000040
#define PDVFS_SOFT_DIV_NE_SOFT_PLL_DIV_NE_SHIFT                                         7
#define PDVFS_SOFT_DIV_NE_SOFT_PLL_DIV_NE_MASK                                          0x00001f80
#define PDVFS_SOFT_DIV_NE_SOFT_EN_PLL_DIV_NE_SHIFT                                      13
#define PDVFS_SOFT_DIV_NE_SOFT_EN_PLL_DIV_NE_MASK                                       0x00002000
#define PDVFS_SOFT_EMA                               0x22e0
#define PDVFS_SOFT_EMA_SOFT_CPU_EMA_SHIFT                                               0
#define PDVFS_SOFT_EMA_SOFT_CPU_EMA_MASK                                                0x001fffff
#define PDVFS_SOFT_EMA_SOFT_EN_CPU_EMA_SHIFT                                            21
#define PDVFS_SOFT_EMA_SOFT_EN_CPU_EMA_MASK                                             0x00200000
#define PDVFS_EMA_0P35                               0x22e4
#define PDVFS_EMA_0P35_EMA_0P35_SHIFT                                                   0
#define PDVFS_EMA_0P35_EMA_0P35_MASK                                                    0x001fffff
#define PDVFS_EMA_0P45                               0x22e8
#define PDVFS_EMA_0P45_EMA_0P45_SHIFT                                                   0
#define PDVFS_EMA_0P45_EMA_0P45_MASK                                                    0x001fffff
#define PDVFS_EMA_0P55                               0x22ec
#define PDVFS_EMA_0P55_EMA_0P55_SHIFT                                                   0
#define PDVFS_EMA_0P55_EMA_0P55_MASK                                                    0x001fffff
#define PDVFS_EMA_0P65                               0x22f0
#define PDVFS_EMA_0P65_EMA_0P65_SHIFT                                                   0
#define PDVFS_EMA_0P65_EMA_0P65_MASK                                                    0x001fffff
#define PDVFS_EMA_0P75                               0x22f4
#define PDVFS_EMA_0P75_EMA_0P75_SHIFT                                                   0
#define PDVFS_EMA_0P75_EMA_0P75_MASK                                                    0x001fffff
#define PDVFS_EMA_0P85                               0x22f8
#define PDVFS_EMA_0P85_EMA_0P85_SHIFT                                                   0
#define PDVFS_EMA_0P85_EMA_0P85_MASK                                                    0x001fffff
#define PDVFS_EMA_0P95                               0x22fc
#define PDVFS_EMA_0P95_EMA_0P95_SHIFT                                                   0
#define PDVFS_EMA_0P95_EMA_0P95_MASK                                                    0x001fffff
#define PDVFS_EMA_1P05                               0x2300
#define PDVFS_EMA_1P05_EMA_1P05_SHIFT                                                   0
#define PDVFS_EMA_1P05_EMA_1P05_MASK                                                    0x001fffff
#define PDVFS_SOFT_CFG_PLL0_CTRL0                    0x2304
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_EN_SHIFT                                    0
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_EN_MASK                                     0x00000001
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_BYPASS_SHIFT                                1
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_BYPASS_MASK                                 0x00000002
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_REFDIV_SHIFT                                2
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_REFDIV_MASK                                 0x000000fc
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_FBDIV_SHIFT                                 8
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_FBDIV_MASK                                  0x000fff00
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_POSTIV1_SHIFT                               20
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_POSTIV1_MASK                                0x00700000
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_POSTIV2_SHIFT                               23
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_POSTIV2_MASK                                0x03800000
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_DVLD_SHIFT                                  26
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_DVLD_MASK                                   0x04000000
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_GT_SHIFT                                    27
#define PDVFS_SOFT_CFG_PLL0_CTRL0_SOFT_PLL0_GT_MASK                                     0x08000000
#define PDVFS_SOFT_CFG_PLL0_CTRL1                    0x2308
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_FRAC_SHIFT                                  0
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_FRAC_MASK                                   0x00ffffff
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_DSMEN_SHIFT                                 24
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_DSMEN_MASK                                  0x01000000
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_DACEN_SHIFT                                 25
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_PLL0_DACEN_MASK                                  0x02000000
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_EN_PLL0_SHIFT                                    26
#define PDVFS_SOFT_CFG_PLL0_CTRL1_SOFT_EN_PLL0_MASK                                     0x04000000
#define PDVFS_SOFT_CFG_PLL1_CTRL0                    0x230c
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_EN_SHIFT                                    0
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_EN_MASK                                     0x00000001
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_BYPASS_SHIFT                                1
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_BYPASS_MASK                                 0x00000002
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_REFDIV_SHIFT                                2
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_REFDIV_MASK                                 0x000000fc
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_FBDIV_SHIFT                                 8
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_FBDIV_MASK                                  0x000fff00
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_POSTIV1_SHIFT                               20
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_POSTIV1_MASK                                0x00700000
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_POSTIV2_SHIFT                               23
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_POSTIV2_MASK                                0x03800000
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_DVLD_SHIFT                                  26
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_DVLD_MASK                                   0x04000000
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_GT_SHIFT                                    27
#define PDVFS_SOFT_CFG_PLL1_CTRL0_SOFT_PLL1_GT_MASK                                     0x08000000
#define PDVFS_SOFT_CFG_PLL1_CTRL1                    0x2310
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_FRAC_SHIFT                                  0
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_FRAC_MASK                                   0x00ffffff
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_DSMEN_SHIFT                                 24
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_DSMEN_MASK                                  0x01000000
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_DACEN_SHIFT                                 25
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_PLL1_DACEN_MASK                                  0x02000000
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_EN_PLL1_SHIFT                                    26
#define PDVFS_SOFT_CFG_PLL1_CTRL1_SOFT_EN_PLL1_MASK                                     0x04000000
#define PDVFS_SOFT_VDCS0_CTRL                        0x2314
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_EN_ACTIVE_SHIFT                                0
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_EN_ACTIVE_MASK                                 0x00000001
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_EN_PASSIVE_SHIFT                               1
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_EN_PASSIVE_MASK                                0x00000002
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_CALIB_SHIFT                                    2
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_CALIB_MASK                                     0x000007fc
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_PATH_SHIFT                                     11
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_PATH_MASK                                      0x00001800
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_VD_PARAM_SHIFT                                 13
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_VDCS0_VD_PARAM_MASK                                  0x00006000
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_EN_VDCS0_SHIFT                                       15
#define PDVFS_SOFT_VDCS0_CTRL_SOFT_EN_VDCS0_MASK                                        0x00008000
#define PDVFS_SOFT_VDCS1_CTRL                        0x2318
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_EN_ACTIVE_SHIFT                                0
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_EN_ACTIVE_MASK                                 0x00000001
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_EN_PASSIVE_SHIFT                               1
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_EN_PASSIVE_MASK                                0x00000002
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_CALIB_SHIFT                                    2
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_CALIB_MASK                                     0x000007fc
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_PATH_SHIFT                                     11
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_PATH_MASK                                      0x00001800
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_VD_PARAM_SHIFT                                 13
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_VDCS1_VD_PARAM_MASK                                  0x00006000
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_EN_VDCS1_SHIFT                                       15
#define PDVFS_SOFT_VDCS1_CTRL_SOFT_EN_VDCS1_MASK                                        0x00008000
#define PDVFS_SOFT_VDCS_DIG_RST                      0x231c
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_DIG_RST_N_SHIFT                              0
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_DIG_RST_N_MASK                               0x00000001
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_RST_N_SHIFT                                  1
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_RST_N_MASK                                   0x00000002
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_CS_SHIFT                                     2
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS0_CS_MASK                                      0x00000004
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_DIG_RST_N_SHIFT                              3
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_DIG_RST_N_MASK                               0x00000008
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_RST_N_SHIFT                                  4
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_RST_N_MASK                                   0x00000010
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_CS_SHIFT                                     5
#define PDVFS_SOFT_VDCS_DIG_RST_SOFT_VDCS1_CS_MASK                                      0x00000020
#define PDVFS_INIT_PROFILE_NUM                       0x2320
#define PDVFS_INIT_PROFILE_NUM_INIT_PROFILE_NUM_SHIFT                                   0
#define PDVFS_INIT_PROFILE_NUM_INIT_PROFILE_NUM_MASK                                    0x0000001f
#define PDVFS_INIT_PROFILE_NUM_INIT_PROFILE_SEL_SHIFT                                   5
#define PDVFS_LOW_VOLT                               0x2324
#define PDVFS_LOW_VOLT_LOW_GEAR_VOLT_SHIFT                                              0
#define PDVFS_LOW_VOLT_LOW_GEAR_VOLT_MASK                                               0x000000ff
#define PDVFS_LOW_VOLT_LOW_PROFILE_NUM_SHIFT                                            8
#define PDVFS_LOW_VOLT_LOW_PROFILE_NUM_MASK                                             0x00001f00
#define PDVFS_LOW_VOLT_BYPASS_LOW_FLAG_SHIFT                                            13
#define PDVFS_LOW_VOLT_BYPASS_LOW_FLAG_MASK                                             0x00002000
#define PDVFS_LOW_VOLT_LOW_FLAG_MODE_SHIFT                                              14
#define PDVFS_LOW_VOLT_LOW_FLAG_MODE_MASK                                               0x00004000
#define PDVFS_AUTO_GATE_CFG                          0x2328
#define PDVFS_AUTO_GATE_CFG_BYPASS_AUTO_GT_SHIFT                                        0
#define PDVFS_AUTO_GATE_CFG_BYPASS_AUTO_GT_MASK                                         0x00000001
#define PDVFS_AUTO_GATE_CFG_AUTOGT_PDVFS_SHIFT                                          1
#define PDVFS_AUTO_GATE_CFG_AUTOGT_PDVFS_MASK                                           0x00000002
#define PDVFS_AFTC_DEOC_EN                           0x232c
#define PDVFS_AFTC_DEOC_EN_AFTC_VOTE_EN_SHIFT                                           0
#define PDVFS_AFTC_DEOC_EN_AFTC_VOTE_EN_MASK                                            0x00000001
#define PDVFS_AFTC_DEOC_EN_DEOC_VOTE_EN_SHIFT                                           1
#define PDVFS_AFTC_DEOC_EN_DEOC_VOTE_EN_MASK                                            0x00000002
#define PDVFS_VDCS_TIMEOUT_CFG                       0x2330
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_LOCK_TIMEOUT_CFG_SHIFT                              0
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_LOCK_TIMEOUT_CFG_MASK                               0x000003ff
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_CALIB_TIMEOUT_CFG_SHIFT                             10
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_CALIB_TIMEOUT_CFG_MASK                              0x000ffc00
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_CHECK_DROP_TIMEOUT_CFG_SHIFT                        20
#define PDVFS_VDCS_TIMEOUT_CFG_VDCS_CHECK_DROP_TIMEOUT_CFG_MASK                         0x7ff00000
#define PDVFS_VDCS_LOWEST_FREQ_FBDIV                 0x2334
#define PDVFS_VDCS_LOWEST_FREQ_FBDIV_VDCS_LOWEST_FREQ_FBDIV_SHIFT                       0
#define PDVFS_VDCS_LOWEST_FREQ_FBDIV_VDCS_LOWEST_FREQ_FBDIV_MASK                        0x00000fff
#define PDVFS_VDCS_LOWEST_FREQ_FRAC                  0x2338
#define PDVFS_VDCS_LOWEST_FREQ_FRAC_VDCS_LOWEST_FREQ_FRAC_SHIFT                         0
#define PDVFS_VDCS_LOWEST_FREQ_FRAC_VDCS_LOWEST_FREQ_FRAC_MASK                          0x00ffffff
#define PDVFS_PARAMETER_READY                        0x233c
#define PDVFS_PARAMETER_READY_PARAM_READY_SHIFT                                         0
#define PDVFS_PARAMETER_READY_PARAM_READY_MASK                                          0x00000001
#define PDVFS_SEND_PROFILE_TIME                      0x2340
#define PDVFS_SEND_PROFILE_TIME_SEND_PROFILE_TIME_THD_SHIFT                             0
#define PDVFS_SEND_PROFILE_TIME_SEND_PROFILE_TIME_THD_MASK                              0x0000000f
#define PDVFS_RSV0                                   0x2344
#define PDVFS_RSV1                                   0x2348
#define PDVFS_VERSION                                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_done_raw :  1;
        unsigned int reserved_0     : 31;
    } reg;
} pdvfs_intr_dvfs_done_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_done_raw :  1;
        unsigned int reserved_0     : 31;
    } reg;
} pdvfs_intr_dvfs_done_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_done_mask :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pdvfs_intr_dvfs_done_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_done_status :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pdvfs_intr_dvfs_done_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_timeout_ind_raw        :  1;
        unsigned int pll1_timeout_ind_raw        :  1;
        unsigned int volt0_pre_timeout_flag_raw  :  1;
        unsigned int volt0_post_timeout_flag_raw :  1;
        unsigned int volt1_pre_timeout_flag_raw  :  1;
        unsigned int volt1_post_timeout_flag_raw :  1;
        unsigned int intr_dvs_timeout0_pulse_raw :  1;
        unsigned int intr_dvs_timeout1_pulse_raw :  1;
        unsigned int intr_dvs_timeout2_pulse_raw :  1;
        unsigned int reserved_0                  : 23;
    } reg;
} pdvfs_intr_timeout_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_timeout_ind_raw        :  1;
        unsigned int pll1_timeout_ind_raw        :  1;
        unsigned int volt0_pre_timeout_flag_raw  :  1;
        unsigned int volt0_post_timeout_flag_raw :  1;
        unsigned int volt1_pre_timeout_flag_raw  :  1;
        unsigned int volt1_post_timeout_flag_raw :  1;
        unsigned int intr_dvs_timeout0_pulse_raw :  1;
        unsigned int intr_dvs_timeout1_pulse_raw :  1;
        unsigned int intr_dvs_timeout2_pulse_raw :  1;
        unsigned int reserved_0                  : 23;
    } reg;
} pdvfs_intr_timeout_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_timeout_ind_mask        :  1;
        unsigned int pll1_timeout_ind_mask        :  1;
        unsigned int volt0_pre_timeout_flag_mask  :  1;
        unsigned int volt0_post_timeout_flag_mask :  1;
        unsigned int volt1_pre_timeout_flag_mask  :  1;
        unsigned int volt1_post_timeout_flag_mask :  1;
        unsigned int intr_dvs_timeout0_pulse_mask :  1;
        unsigned int intr_dvs_timeout1_pulse_mask :  1;
        unsigned int intr_dvs_timeout2_pulse_mask :  1;
        unsigned int reserved_0                   : 23;
    } reg;
} pdvfs_intr_timeout_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_timeout_ind_status        :  1;
        unsigned int pll1_timeout_ind_status        :  1;
        unsigned int volt0_pre_timeout_flag_status  :  1;
        unsigned int volt0_post_timeout_flag_status :  1;
        unsigned int volt1_pre_timeout_flag_status  :  1;
        unsigned int volt1_post_timeout_flag_status :  1;
        unsigned int intr_dvs_timeout0_pulse_status :  1;
        unsigned int intr_dvs_timeout1_pulse_status :  1;
        unsigned int intr_dvs_timeout2_pulse_status :  1;
        unsigned int reserved_0                     : 23;
    } reg;
} pdvfs_intr_timeout_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_scale_cur_state :  3;
        unsigned int pll0_scale_nxt_state :  3;
        unsigned int pll1_scale_cur_state :  3;
        unsigned int pll1_scale_nxt_state :  3;
        unsigned int reserved_0           : 20;
    } reg;
} pdvfs_pll_scale_state_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int main_fsm_cur_state :  5;
        unsigned int main_fsm_nxt_state :  5;
        unsigned int fetch_cnt          :  6;
        unsigned int reserved_0         : 16;
    } reg;
} pdvfs_main_fsm_state_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_cur_scale_stae :  8;
        unsigned int volt0_nxt_scale_stae :  8;
        unsigned int volt1_cur_scale_stae :  8;
        unsigned int volt1_nxt_scale_stae :  8;
    } reg;
} pdvfs_volt_scale_state_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int normal_cur_dvs_state  :  4;
        unsigned int normal_nxt_dvs_state  :  4;
        unsigned int volt_link_scale_state :  5;
        unsigned int volt_link_next_state  :  5;
        unsigned int reserved_0            : 14;
    } reg;
} pdvfs_volt_fsm_state_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_mode2_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_mode2_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_mode2_mask : 32;
    } reg;
} pdvfs_intr_soft_help_mode2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_mode2_status : 32;
    } reg;
} pdvfs_intr_soft_help_mode2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_mask : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig0_status : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig1_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig1_raw : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig1_mask : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_sts_trig1_status : 32;
    } reg;
} pdvfs_intr_soft_help_mode1_1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_in_mask           :  1;
        unsigned int intr_soft_help_mode1_0_in_mask :  1;
        unsigned int intr_soft_help_mode1_1_in_mask :  1;
        unsigned int intr_soft_help_mode2_in_mask   :  1;
        unsigned int reserved_0                     :  1;
        unsigned int intr_vdcs_timeout_in_mask      :  1;
        unsigned int reserved_1                     : 26;
    } reg;
} pdvfs_intr_error_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_in_status           :  1;
        unsigned int intr_soft_help_mode1_0_in_status :  1;
        unsigned int intr_soft_help_mode1_1_in_status :  1;
        unsigned int intr_soft_help_mode2_in_status   :  1;
        unsigned int reserved_0                       :  1;
        unsigned int intr_vdcs_timeout_in_status      :  1;
        unsigned int reserved_1                       : 26;
    } reg;
} pdvfs_intr_error_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aftc_req_invalid_cur_num :  5;
        unsigned int aftc_req_invalid_req_num :  5;
        unsigned int reserved_0               : 22;
    } reg;
} pdvfs_aftc_req_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs_pre_cur_state  :  3;
        unsigned int vdcs_pre_nxt_state  :  3;
        unsigned int vdcs_post_cur_state :  3;
        unsigned int vdcs_post_nxt_state :  3;
        unsigned int vdcs_pll0_cur_state :  2;
        unsigned int vdcs_pll0_nxt_state :  2;
        unsigned int vdcs_pll1_cur_state :  2;
        unsigned int vdcs_pll1_nxt_state :  2;
        unsigned int vdcs_exit_cur_state :  2;
        unsigned int vdcs_exit_nxt_state :  2;
        unsigned int reserved_0          :  8;
    } reg;
} pdvfs_vdcs_ctrl_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_volt0_data        :  8;
        unsigned int intf_volt0_dvld        :  1;
        unsigned int intf_volt0_pre_ack     :  1;
        unsigned int intf_volt0_post_ack    :  1;
        unsigned int intf_intr_dvs_timeout0 :  1;
        unsigned int reserved_0             : 20;
    } reg;
} pdvfs_intf_volt0_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_volt1_data        :  8;
        unsigned int intf_volt1_dvld        :  1;
        unsigned int intf_volt1_pre_ack     :  1;
        unsigned int intf_volt1_post_ack    :  1;
        unsigned int intf_intr_dvs_timeout1 :  1;
        unsigned int reserved_0             : 20;
    } reg;
} pdvfs_intf_volt1_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_volt2_data        :  8;
        unsigned int intf_volt2_dvld        :  1;
        unsigned int intf_volt2_post_ack    :  1;
        unsigned int intf_intr_dvs_timeout2 :  1;
        unsigned int reserved_0             : 21;
    } reg;
} pdvfs_intf_volt2_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_vdcs0_ctrl         : 16;
        unsigned int intf_vdcs0_dig_rst_n    :  1;
        unsigned int intf_vdcs0_rst_n        :  1;
        unsigned int intf_vdcs0_active_flag  :  1;
        unsigned int intf_vdcs0_passive_flag :  1;
        unsigned int intf_vdcs0_freq_sw      :  1;
        unsigned int intf_vdcs0_sel_ack      :  2;
        unsigned int intf_vdcs0_lock         :  1;
        unsigned int reserved_0              :  8;
    } reg;
} pdvfs_intf_vdcs0_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_vdcs1_ctrl         : 16;
        unsigned int intf_vdcs1_dig_rst_n    :  1;
        unsigned int intf_vdcs1_rst_n        :  1;
        unsigned int intf_vdcs1_active_flag  :  1;
        unsigned int intf_vdcs1_passive_flag :  1;
        unsigned int intf_vdcs1_freq_sw      :  1;
        unsigned int intf_vdcs1_sel_ack      :  2;
        unsigned int intf_vdcs1_lock         :  1;
        unsigned int reserved_0              :  8;
    } reg;
} pdvfs_intf_vdcs1_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_pll_div_ne  :  6;
        unsigned int intf_pll_div     :  6;
        unsigned int intf_gpll_div_ne :  6;
        unsigned int intf_gpll_div    :  6;
        unsigned int reserved_0       :  8;
    } reg;
} pdvfs_intf_div_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_deoc_data             :  5;
        unsigned int intf_deoc_dvld             :  1;
        unsigned int intf_deoc_ack              :  1;
        unsigned int intf_pdvfs_data            :  5;
        unsigned int intf_pdvfs_dvld            :  1;
        unsigned int intf_pdvfs_ack             :  1;
        unsigned int intf_aftc_data             :  5;
        unsigned int intf_aftc_dvld             :  1;
        unsigned int intf_aftc_ack              :  1;
        unsigned int intf_aftc_volt_scale_start :  1;
        unsigned int reserved_0                 : 10;
    } reg;
} pdvfs_intf_deoc_aftc_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_cpu_ema     : 21;
        unsigned int intf_cpu_presure :  1;
        unsigned int reserved_0       : 10;
    } reg;
} pdvfs_intf_ema_presure_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_pll0_ctrl_p0 : 28;
        unsigned int reserved_0        :  4;
    } reg;
} pdvfs_intf_pll0_ctrl_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_pll0_ctrl_p1 : 26;
        unsigned int intf_pll0_lock    :  1;
        unsigned int reserved_0        :  5;
    } reg;
} pdvfs_intf_pll0_ctrl_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_pll1_ctrl_p0 : 28;
        unsigned int reserved_0        :  4;
    } reg;
} pdvfs_intf_pll1_ctrl_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_pll1_ctrl_p1 : 26;
        unsigned int intf_pll1_lock    :  1;
        unsigned int reserved_0        :  5;
    } reg;
} pdvfs_intf_pll1_ctrl_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_idle_state     :  1;
        unsigned int pdvfs_low_flag       :  1;
        unsigned int vdcs_power_down_flag :  1;
        unsigned int reserved_0           : 29;
    } reg;
} pdvfs_intf_state_signal_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_pre_state :  2;
        unsigned int nxt_pre_state :  2;
        unsigned int reserved_0    : 28;
    } reg;
} pdvfs_pre_fsm_state_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_profile_num :  5;
        unsigned int tar_profile_num :  5;
        unsigned int reserved_0      : 22;
    } reg;
} pdvfs_profile_num_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue0 : 16;
        unsigned int dbg_rpt_queue1 : 16;
    } reg;
} pdvfs_queue_0_1_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue2 : 16;
        unsigned int dbg_rpt_queue3 : 16;
    } reg;
} pdvfs_queue_2_3_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue4 : 16;
        unsigned int dbg_rpt_queue5 : 16;
    } reg;
} pdvfs_queue_4_5_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue6 : 16;
        unsigned int dbg_rpt_queue7 : 16;
    } reg;
} pdvfs_queue_6_7_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue8 : 16;
        unsigned int dbg_rpt_queue9 : 16;
    } reg;
} pdvfs_queue_8_9_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue10 : 16;
        unsigned int dbg_rpt_queue11 : 16;
    } reg;
} pdvfs_queue_10_11_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue12 : 16;
        unsigned int dbg_rpt_queue13 : 16;
    } reg;
} pdvfs_queue_12_13_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rpt_queue14 : 16;
        unsigned int dbg_rpt_queue15 : 16;
    } reg;
} pdvfs_queue_14_15_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_sw_sel        :  1;
        unsigned int intf_sw_sel_ack    :  2;
        unsigned int intf_sw_ne_sel     :  1;
        unsigned int intf_sw_ne_sel_ack :  2;
        unsigned int gate_gpll          :  1;
        unsigned int gate_gpll_ne       :  1;
        unsigned int reserved_0         : 24;
    } reg;
} pdvfs_intf_sw_gt_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs0_lock_timeout_pulse_raw         :  1;
        unsigned int vdcs1_lock_timeout_pulse_raw         :  1;
        unsigned int vdcs_exit_lock_timeout_pulse_raw     :  1;
        unsigned int vdcs_post_lock_timeout_pulse_raw     :  1;
        unsigned int vdcs_pre_check_active_drop_pulse_raw :  1;
        unsigned int vdcs_pre_check_both_drop_pulse_raw   :  1;
        unsigned int vdcs_post_check_both_drop_pulse_raw  :  1;
        unsigned int intr_fetch_err_raw                   :  1;
        unsigned int aftc_req_invalid_ind_raw             :  1;
        unsigned int vdcs1_post_lock_timeout_pulse_raw    :  1;
        unsigned int reserved_0                           : 22;
    } reg;
} pdvfs_intr_vdcs_timeout_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs0_lock_timeout_pulse_raw         :  1;
        unsigned int vdcs1_lock_timeout_pulse_raw         :  1;
        unsigned int vdcs_exit_lock_timeout_pulse_raw     :  1;
        unsigned int vdcs_post_lock_timeout_pulse_raw     :  1;
        unsigned int vdcs_pre_check_active_drop_pulse_raw :  1;
        unsigned int vdcs_pre_check_both_drop_pulse_raw   :  1;
        unsigned int vdcs_post_check_both_drop_pulse_raw  :  1;
        unsigned int intr_fetch_err_raw                   :  1;
        unsigned int aftc_req_invalid_ind_raw             :  1;
        unsigned int vdcs1_post_lock_timeout_pulse_raw    :  1;
        unsigned int reserved_0                           : 22;
    } reg;
} pdvfs_intr_vdcs_timeout_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs0_lock_timeout_pulse_mask         :  1;
        unsigned int vdcs1_lock_timeout_pulse_mask         :  1;
        unsigned int vdcs_exit_lock_timeout_pulse_mask     :  1;
        unsigned int vdcs_post_lock_timeout_pulse_mask     :  1;
        unsigned int vdcs_pre_check_active_drop_pulse_mask :  1;
        unsigned int vdcs_pre_check_both_drop_pulse_mask   :  1;
        unsigned int vdcs_post_check_both_drop_pulse_mask  :  1;
        unsigned int intr_fetch_err_mask                   :  1;
        unsigned int aftc_req_invalid_ind_mask             :  1;
        unsigned int vdcs1_post_lock_timeout_pulse_mask    :  1;
        unsigned int reserved_0                            : 22;
    } reg;
} pdvfs_intr_vdcs_timeout_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs0_lock_timeout_pulse_status         :  1;
        unsigned int vdcs1_lock_timeout_pulse_status         :  1;
        unsigned int vdcs_exit_lock_timeout_pulse_status     :  1;
        unsigned int vdcs_post_lock_timeout_pulse_status     :  1;
        unsigned int vdcs_pre_check_active_drop_pulse_status :  1;
        unsigned int vdcs_pre_check_both_drop_pulse_status   :  1;
        unsigned int vdcs_post_check_both_drop_pulse_status  :  1;
        unsigned int intr_fetch_err_status                   :  1;
        unsigned int aftc_req_invalid_ind_status             :  1;
        unsigned int vdcs1_post_lock_timeout_pulse_status    :  1;
        unsigned int reserved_0                              : 22;
    } reg;
} pdvfs_intr_vdcs_timeout_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_sw_data           :  5;
        unsigned int dbg_deoc_data         :  5;
        unsigned int dbg_aftc_data         :  5;
        unsigned int dbg_arbit_profile_num :  5;
        unsigned int dbg_pre_deoc_data     :  5;
        unsigned int dbg_pre_aftc_data     :  5;
        unsigned int reserved_0            :  2;
    } reg;
} pdvfs_dbg_info_rpt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_cur_profile_num      :  5;
        unsigned int dbg_pre0_cur_profile_num :  5;
        unsigned int dbg_pre1_cur_profile_num :  5;
        unsigned int dbg_tar_profile_num      :  5;
        unsigned int dbg_dvfs_run_ind         :  1;
        unsigned int dbg_down_shift_flag      :  1;
        unsigned int dbg_ack_flag             :  3;
        unsigned int dbg_sw_ack               :  1;
        unsigned int dbg_deoc_ack             :  1;
        unsigned int dbg_aftc_ack             :  1;
        unsigned int reserved_0               :  4;
    } reg;
} pdvfs_dbg_info_rpt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num0 :  5;
        unsigned int dbg_profile_num1 :  5;
        unsigned int dbg_profile_num2 :  5;
        unsigned int dbg_profile_num3 :  5;
        unsigned int dbg_profile_num4 :  5;
        unsigned int dbg_profile_num5 :  5;
        unsigned int reserved_0       :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num6  :  5;
        unsigned int dbg_profile_num7  :  5;
        unsigned int dbg_profile_num8  :  5;
        unsigned int dbg_profile_num9  :  5;
        unsigned int dbg_profile_num10 :  5;
        unsigned int dbg_profile_num11 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num12 :  5;
        unsigned int dbg_profile_num13 :  5;
        unsigned int dbg_profile_num14 :  5;
        unsigned int dbg_profile_num15 :  5;
        unsigned int dbg_profile_num16 :  5;
        unsigned int dbg_profile_num17 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num18 :  5;
        unsigned int dbg_profile_num19 :  5;
        unsigned int dbg_profile_num20 :  5;
        unsigned int dbg_profile_num21 :  5;
        unsigned int dbg_profile_num22 :  5;
        unsigned int dbg_profile_num23 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num24 :  5;
        unsigned int dbg_profile_num25 :  5;
        unsigned int dbg_profile_num26 :  5;
        unsigned int dbg_profile_num27 :  5;
        unsigned int dbg_profile_num28 :  5;
        unsigned int dbg_profile_num29 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num30 :  5;
        unsigned int dbg_profile_num31 :  5;
        unsigned int dbg_profile_num32 :  5;
        unsigned int dbg_profile_num33 :  5;
        unsigned int dbg_profile_num34 :  5;
        unsigned int dbg_profile_num35 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_profile_num36 :  5;
        unsigned int dbg_profile_num37 :  5;
        unsigned int dbg_profile_num38 :  5;
        unsigned int dbg_profile_num39 :  5;
        unsigned int dbg_profile_num40 :  5;
        unsigned int dbg_profile_num41 :  5;
        unsigned int reserved_0        :  2;
    } reg;
} pdvfs_dbg_profile_info_rpt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd0 : 16;
        unsigned int buffer_cmd1 : 16;
    } reg;
} pdvfs_buf_cmd0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd2 : 16;
        unsigned int buffer_cmd3 : 16;
    } reg;
} pdvfs_buf_cmd2_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd4 : 16;
        unsigned int buffer_cmd5 : 16;
    } reg;
} pdvfs_buf_cmd4_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd6 : 16;
        unsigned int buffer_cmd7 : 16;
    } reg;
} pdvfs_buf_cmd6_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd8 : 16;
        unsigned int buffer_cmd9 : 16;
    } reg;
} pdvfs_buf_cmd8_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd10 : 16;
        unsigned int buffer_cmd11 : 16;
    } reg;
} pdvfs_buf_cmd10_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd12 : 16;
        unsigned int buffer_cmd13 : 16;
    } reg;
} pdvfs_buf_cmd12_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd14 : 16;
        unsigned int buffer_cmd15 : 16;
    } reg;
} pdvfs_buf_cmd14_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd16 : 16;
        unsigned int buffer_cmd17 : 16;
    } reg;
} pdvfs_buf_cmd16_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd18 : 16;
        unsigned int buffer_cmd19 : 16;
    } reg;
} pdvfs_buf_cmd18_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd20 : 16;
        unsigned int buffer_cmd21 : 16;
    } reg;
} pdvfs_buf_cmd20_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd22 : 16;
        unsigned int buffer_cmd23 : 16;
    } reg;
} pdvfs_buf_cmd22_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd24 : 16;
        unsigned int buffer_cmd25 : 16;
    } reg;
} pdvfs_buf_cmd24_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd26 : 16;
        unsigned int buffer_cmd27 : 16;
    } reg;
} pdvfs_buf_cmd26_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd28 : 16;
        unsigned int buffer_cmd29 : 16;
    } reg;
} pdvfs_buf_cmd28_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int buffer_cmd30 : 16;
        unsigned int buffer_cmd31 : 16;
    } reg;
} pdvfs_buf_cmd30_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_frac     : 24;
        unsigned int p0_gpll_div :  5;
        unsigned int p0_vdcs_sel :  1;
        unsigned int p0_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile0_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_fbdiv   : 12;
        unsigned int p0_volt_0  :  8;
        unsigned int p0_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile0_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_ema           :  3;
        unsigned int p0_vdcs_calib    :  9;
        unsigned int p0_pll_div       :  5;
        unsigned int p0_vdcs_path     :  2;
        unsigned int p0_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile0_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_frac     : 24;
        unsigned int p1_gpll_div :  5;
        unsigned int p1_vdcs_sel :  1;
        unsigned int p1_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile1_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_fbdiv   : 12;
        unsigned int p1_volt_0  :  8;
        unsigned int p1_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile1_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_ema           :  3;
        unsigned int p1_vdcs_calib    :  9;
        unsigned int p1_pll_div       :  5;
        unsigned int p1_vdcs_path     :  2;
        unsigned int p1_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile1_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p2_frac     : 24;
        unsigned int p2_gpll_div :  5;
        unsigned int p2_vdcs_sel :  1;
        unsigned int p2_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile2_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p2_fbdiv   : 12;
        unsigned int p2_volt_0  :  8;
        unsigned int p2_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile2_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p2_ema           :  3;
        unsigned int p2_vdcs_calib    :  9;
        unsigned int p2_pll_div       :  5;
        unsigned int p2_vdcs_path     :  2;
        unsigned int p2_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile2_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p3_frac     : 24;
        unsigned int p3_gpll_div :  5;
        unsigned int p3_vdcs_sel :  1;
        unsigned int p3_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile3_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p3_fbdiv   : 12;
        unsigned int p3_volt_0  :  8;
        unsigned int p3_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile3_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p3_ema           :  3;
        unsigned int p3_vdcs_calib    :  9;
        unsigned int p3_pll_div       :  5;
        unsigned int p3_vdcs_path     :  2;
        unsigned int p3_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile3_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p4_frac     : 24;
        unsigned int p4_gpll_div :  5;
        unsigned int p4_vdcs_sel :  1;
        unsigned int p4_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile4_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p4_fbdiv   : 12;
        unsigned int p4_volt_0  :  8;
        unsigned int p4_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile4_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p4_ema           :  3;
        unsigned int p4_vdcs_calib    :  9;
        unsigned int p4_pll_div       :  5;
        unsigned int p4_vdcs_path     :  2;
        unsigned int p4_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile4_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p5_frac     : 24;
        unsigned int p5_gpll_div :  5;
        unsigned int p5_vdcs_sel :  1;
        unsigned int p5_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile5_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p5_fbdiv   : 12;
        unsigned int p5_volt_0  :  8;
        unsigned int p5_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile5_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p5_ema           :  3;
        unsigned int p5_vdcs_calib    :  9;
        unsigned int p5_pll_div       :  5;
        unsigned int p5_vdcs_path     :  2;
        unsigned int p5_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile5_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p6_frac     : 24;
        unsigned int p6_gpll_div :  5;
        unsigned int p6_vdcs_sel :  1;
        unsigned int p6_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile6_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p6_fbdiv   : 12;
        unsigned int p6_volt_0  :  8;
        unsigned int p6_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile6_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p6_ema           :  3;
        unsigned int p6_vdcs_calib    :  9;
        unsigned int p6_pll_div       :  5;
        unsigned int p6_vdcs_path     :  2;
        unsigned int p6_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile6_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p7_frac     : 24;
        unsigned int p7_gpll_div :  5;
        unsigned int p7_vdcs_sel :  1;
        unsigned int p7_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile7_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p7_fbdiv   : 12;
        unsigned int p7_volt_0  :  8;
        unsigned int p7_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile7_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p7_ema           :  3;
        unsigned int p7_vdcs_calib    :  9;
        unsigned int p7_pll_div       :  5;
        unsigned int p7_vdcs_path     :  2;
        unsigned int p7_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile7_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p8_frac     : 24;
        unsigned int p8_gpll_div :  5;
        unsigned int p8_vdcs_sel :  1;
        unsigned int p8_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile8_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p8_fbdiv   : 12;
        unsigned int p8_volt_0  :  8;
        unsigned int p8_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile8_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p8_ema           :  3;
        unsigned int p8_vdcs_calib    :  9;
        unsigned int p8_pll_div       :  5;
        unsigned int p8_vdcs_path     :  2;
        unsigned int p8_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile8_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p9_frac     : 24;
        unsigned int p9_gpll_div :  5;
        unsigned int p9_vdcs_sel :  1;
        unsigned int p9_vdcs_en  :  1;
        unsigned int reserved_0  :  1;
    } reg;
} pdvfs_profile9_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p9_fbdiv   : 12;
        unsigned int p9_volt_0  :  8;
        unsigned int p9_volt_2  :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile9_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p9_ema           :  3;
        unsigned int p9_vdcs_calib    :  9;
        unsigned int p9_pll_div       :  5;
        unsigned int p9_vdcs_path     :  2;
        unsigned int p9_vdcs_vd_param :  2;
        unsigned int reserved_0       : 11;
    } reg;
} pdvfs_profile9_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p10_frac     : 24;
        unsigned int p10_gpll_div :  5;
        unsigned int p10_vdcs_sel :  1;
        unsigned int p10_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile10_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p10_fbdiv  : 12;
        unsigned int p10_volt_0 :  8;
        unsigned int p10_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile10_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p10_ema           :  3;
        unsigned int p10_vdcs_calib    :  9;
        unsigned int p10_pll_div       :  5;
        unsigned int p10_vdcs_path     :  2;
        unsigned int p10_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile10_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p11_frac     : 24;
        unsigned int p11_gpll_div :  5;
        unsigned int p11_vdcs_sel :  1;
        unsigned int p11_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile11_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p11_fbdiv  : 12;
        unsigned int p11_volt_0 :  8;
        unsigned int p11_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile11_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p11_ema           :  3;
        unsigned int p11_vdcs_calib    :  9;
        unsigned int p11_pll_div       :  5;
        unsigned int p11_vdcs_path     :  2;
        unsigned int p11_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile11_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p12_frac     : 24;
        unsigned int p12_gpll_div :  5;
        unsigned int p12_vdcs_sel :  1;
        unsigned int p12_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile12_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p12_fbdiv  : 12;
        unsigned int p12_volt_0 :  8;
        unsigned int p12_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile12_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p12_ema           :  3;
        unsigned int p12_vdcs_calib    :  9;
        unsigned int p12_pll_div       :  5;
        unsigned int p12_vdcs_path     :  2;
        unsigned int p12_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile12_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p13_frac     : 24;
        unsigned int p13_gpll_div :  5;
        unsigned int p13_vdcs_sel :  1;
        unsigned int p13_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile13_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p13_fbdiv  : 12;
        unsigned int p13_volt_0 :  8;
        unsigned int p13_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile13_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p13_ema           :  3;
        unsigned int p13_vdcs_calib    :  9;
        unsigned int p13_pll_div       :  5;
        unsigned int p13_vdcs_path     :  2;
        unsigned int p13_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile13_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p14_frac     : 24;
        unsigned int p14_gpll_div :  5;
        unsigned int p14_vdcs_sel :  1;
        unsigned int p14_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile14_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p14_fbdiv  : 12;
        unsigned int p14_volt_0 :  8;
        unsigned int p14_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile14_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p14_ema           :  3;
        unsigned int p14_vdcs_calib    :  9;
        unsigned int p14_pll_div       :  5;
        unsigned int p14_vdcs_path     :  2;
        unsigned int p14_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile14_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p15_frac     : 24;
        unsigned int p15_gpll_div :  5;
        unsigned int p15_vdcs_sel :  1;
        unsigned int p15_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile15_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p15_fbdiv  : 12;
        unsigned int p15_volt_0 :  8;
        unsigned int p15_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile15_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p15_ema           :  3;
        unsigned int p15_vdcs_calib    :  9;
        unsigned int p15_pll_div       :  5;
        unsigned int p15_vdcs_path     :  2;
        unsigned int p15_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile15_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p16_frac     : 24;
        unsigned int p16_gpll_div :  5;
        unsigned int p16_vdcs_sel :  1;
        unsigned int p16_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile16_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p16_fbdiv  : 12;
        unsigned int p16_volt_0 :  8;
        unsigned int p16_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile16_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p16_ema           :  3;
        unsigned int p16_vdcs_calib    :  9;
        unsigned int p16_pll_div       :  5;
        unsigned int p16_vdcs_path     :  2;
        unsigned int p16_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile16_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p17_frac     : 24;
        unsigned int p17_gpll_div :  5;
        unsigned int p17_vdcs_sel :  1;
        unsigned int p17_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile17_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p17_fbdiv  : 12;
        unsigned int p17_volt_0 :  8;
        unsigned int p17_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile17_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p17_ema           :  3;
        unsigned int p17_vdcs_calib    :  9;
        unsigned int p17_pll_div       :  5;
        unsigned int p17_vdcs_path     :  2;
        unsigned int p17_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile17_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p18_frac     : 24;
        unsigned int p18_gpll_div :  5;
        unsigned int p18_vdcs_sel :  1;
        unsigned int p18_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile18_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p18_fbdiv  : 12;
        unsigned int p18_volt_0 :  8;
        unsigned int p18_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile18_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p18_ema           :  3;
        unsigned int p18_vdcs_calib    :  9;
        unsigned int p18_pll_div       :  5;
        unsigned int p18_vdcs_path     :  2;
        unsigned int p18_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile18_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p19_frac     : 24;
        unsigned int p19_gpll_div :  5;
        unsigned int p19_vdcs_sel :  1;
        unsigned int p19_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile19_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p19_fbdiv  : 12;
        unsigned int p19_volt_0 :  8;
        unsigned int p19_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile19_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p19_ema           :  3;
        unsigned int p19_vdcs_calib    :  9;
        unsigned int p19_pll_div       :  5;
        unsigned int p19_vdcs_path     :  2;
        unsigned int p19_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile19_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p20_frac     : 24;
        unsigned int p20_gpll_div :  5;
        unsigned int p20_vdcs_sel :  1;
        unsigned int p20_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile20_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p20_fbdiv  : 12;
        unsigned int p20_volt_0 :  8;
        unsigned int p20_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile20_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p20_ema           :  3;
        unsigned int p20_vdcs_calib    :  9;
        unsigned int p20_pll_div       :  5;
        unsigned int p20_vdcs_path     :  2;
        unsigned int p20_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile20_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p21_frac     : 24;
        unsigned int p21_gpll_div :  5;
        unsigned int p21_vdcs_sel :  1;
        unsigned int p21_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile21_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p21_fbdiv  : 12;
        unsigned int p21_volt_0 :  8;
        unsigned int p21_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile21_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p21_ema           :  3;
        unsigned int p21_vdcs_calib    :  9;
        unsigned int p21_pll_div       :  5;
        unsigned int p21_vdcs_path     :  2;
        unsigned int p21_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile21_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p22_frac     : 24;
        unsigned int p22_gpll_div :  5;
        unsigned int p22_vdcs_sel :  1;
        unsigned int p22_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile22_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p22_fbdiv  : 12;
        unsigned int p22_volt_0 :  8;
        unsigned int p22_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile22_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p22_ema           :  3;
        unsigned int p22_vdcs_calib    :  9;
        unsigned int p22_pll_div       :  5;
        unsigned int p22_vdcs_path     :  2;
        unsigned int p22_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile22_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p23_frac     : 24;
        unsigned int p23_gpll_div :  5;
        unsigned int p23_vdcs_sel :  1;
        unsigned int p23_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile23_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p23_fbdiv  : 12;
        unsigned int p23_volt_0 :  8;
        unsigned int p23_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile23_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p23_ema           :  3;
        unsigned int p23_vdcs_calib    :  9;
        unsigned int p23_pll_div       :  5;
        unsigned int p23_vdcs_path     :  2;
        unsigned int p23_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile23_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p24_frac     : 24;
        unsigned int p24_gpll_div :  5;
        unsigned int p24_vdcs_sel :  1;
        unsigned int p24_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile24_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p24_fbdiv  : 12;
        unsigned int p24_volt_0 :  8;
        unsigned int p24_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile24_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p24_ema           :  3;
        unsigned int p24_vdcs_calib    :  9;
        unsigned int p24_pll_div       :  5;
        unsigned int p24_vdcs_path     :  2;
        unsigned int p24_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile24_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p25_frac     : 24;
        unsigned int p25_gpll_div :  5;
        unsigned int p25_vdcs_sel :  1;
        unsigned int p25_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile25_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p25_fbdiv  : 12;
        unsigned int p25_volt_0 :  8;
        unsigned int p25_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile25_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p25_ema           :  3;
        unsigned int p25_vdcs_calib    :  9;
        unsigned int p25_pll_div       :  5;
        unsigned int p25_vdcs_path     :  2;
        unsigned int p25_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile25_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p26_frac     : 24;
        unsigned int p26_gpll_div :  5;
        unsigned int p26_vdcs_sel :  1;
        unsigned int p26_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile26_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p26_fbdiv  : 12;
        unsigned int p26_volt_0 :  8;
        unsigned int p26_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile26_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p26_ema           :  3;
        unsigned int p26_vdcs_calib    :  9;
        unsigned int p26_pll_div       :  5;
        unsigned int p26_vdcs_path     :  2;
        unsigned int p26_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile26_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p27_frac     : 24;
        unsigned int p27_gpll_div :  5;
        unsigned int p27_vdcs_sel :  1;
        unsigned int p27_vdcs_en  :  1;
        unsigned int reserved_0   :  1;
    } reg;
} pdvfs_profile27_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p27_fbdiv  : 12;
        unsigned int p27_volt_0 :  8;
        unsigned int p27_volt_2 :  8;
        unsigned int reserved_0 :  4;
    } reg;
} pdvfs_profile27_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p27_ema           :  3;
        unsigned int p27_vdcs_calib    :  9;
        unsigned int p27_pll_div       :  5;
        unsigned int p27_vdcs_path     :  2;
        unsigned int p27_vdcs_vd_param :  2;
        unsigned int reserved_0        : 11;
    } reg;
} pdvfs_profile27_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_fbdiv_gpu_ne         : 12;
        unsigned int p0_gpll_div_gpu_ne      :  5;
        unsigned int p0_vdcs_calib_gpu_ne    :  9;
        unsigned int p0_vdcs_path_gpu_ne     :  2;
        unsigned int p0_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile0_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_frac_gpu_ne    : 24;
        unsigned int p0_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile0_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_fbdiv_gpu_ne         : 12;
        unsigned int p1_gpll_div_gpu_ne      :  5;
        unsigned int p1_vdcs_calib_gpu_ne    :  9;
        unsigned int p1_vdcs_path_gpu_ne     :  2;
        unsigned int p1_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile1_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_frac_gpu_ne    : 24;
        unsigned int p1_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile1_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p2_fbdiv_gpu_ne         : 12;
        unsigned int p2_gpll_div_gpu_ne      :  5;
        unsigned int p2_vdcs_calib_gpu_ne    :  9;
        unsigned int p2_vdcs_path_gpu_ne     :  2;
        unsigned int p2_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile2_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p2_frac_gpu_ne    : 24;
        unsigned int p2_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile2_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p3_fbdiv_gpu_ne         : 12;
        unsigned int p3_gpll_div_gpu_ne      :  5;
        unsigned int p3_vdcs_calib_gpu_ne    :  9;
        unsigned int p3_vdcs_path_gpu_ne     :  2;
        unsigned int p3_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile3_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p3_frac_gpu_ne    : 24;
        unsigned int p3_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile3_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p4_fbdiv_gpu_ne         : 12;
        unsigned int p4_gpll_div_gpu_ne      :  5;
        unsigned int p4_vdcs_calib_gpu_ne    :  9;
        unsigned int p4_vdcs_path_gpu_ne     :  2;
        unsigned int p4_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile4_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p4_frac_gpu_ne    : 24;
        unsigned int p4_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile4_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p5_fbdiv_gpu_ne         : 12;
        unsigned int p5_gpll_div_gpu_ne      :  5;
        unsigned int p5_vdcs_calib_gpu_ne    :  9;
        unsigned int p5_vdcs_path_gpu_ne     :  2;
        unsigned int p5_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile5_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p5_frac_gpu_ne    : 24;
        unsigned int p5_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile5_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p6_fbdiv_gpu_ne         : 12;
        unsigned int p6_gpll_div_gpu_ne      :  5;
        unsigned int p6_vdcs_calib_gpu_ne    :  9;
        unsigned int p6_vdcs_path_gpu_ne     :  2;
        unsigned int p6_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile6_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p6_frac_gpu_ne    : 24;
        unsigned int p6_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile6_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p7_fbdiv_gpu_ne         : 12;
        unsigned int p7_gpll_div_gpu_ne      :  5;
        unsigned int p7_vdcs_calib_gpu_ne    :  9;
        unsigned int p7_vdcs_path_gpu_ne     :  2;
        unsigned int p7_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile7_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p7_frac_gpu_ne    : 24;
        unsigned int p7_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile7_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p8_fbdiv_gpu_ne         : 12;
        unsigned int p8_gpll_div_gpu_ne      :  5;
        unsigned int p8_vdcs_calib_gpu_ne    :  9;
        unsigned int p8_vdcs_path_gpu_ne     :  2;
        unsigned int p8_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile8_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p8_frac_gpu_ne    : 24;
        unsigned int p8_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile8_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p9_fbdiv_gpu_ne         : 12;
        unsigned int p9_gpll_div_gpu_ne      :  5;
        unsigned int p9_vdcs_calib_gpu_ne    :  9;
        unsigned int p9_vdcs_path_gpu_ne     :  2;
        unsigned int p9_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0              :  2;
    } reg;
} pdvfs_profile9_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p9_frac_gpu_ne    : 24;
        unsigned int p9_pll_div_gpu_ne :  5;
        unsigned int reserved_0        :  3;
    } reg;
} pdvfs_profile9_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p10_fbdiv_gpu_ne         : 12;
        unsigned int p10_gpll_div_gpu_ne      :  5;
        unsigned int p10_vdcs_calib_gpu_ne    :  9;
        unsigned int p10_vdcs_path_gpu_ne     :  2;
        unsigned int p10_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile10_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p10_frac_gpu_ne    : 24;
        unsigned int p10_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile10_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p11_fbdiv_gpu_ne         : 12;
        unsigned int p11_gpll_div_gpu_ne      :  5;
        unsigned int p11_vdcs_calib_gpu_ne    :  9;
        unsigned int p11_vdcs_path_gpu_ne     :  2;
        unsigned int p11_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile11_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p11_frac_gpu_ne    : 24;
        unsigned int p11_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile11_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p12_fbdiv_gpu_ne         : 12;
        unsigned int p12_gpll_div_gpu_ne      :  5;
        unsigned int p12_vdcs_calib_gpu_ne    :  9;
        unsigned int p12_vdcs_path_gpu_ne     :  2;
        unsigned int p12_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile12_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p12_frac_gpu_ne    : 24;
        unsigned int p12_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile12_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p13_fbdiv_gpu_ne         : 12;
        unsigned int p13_gpll_div_gpu_ne      :  5;
        unsigned int p13_vdcs_calib_gpu_ne    :  9;
        unsigned int p13_vdcs_path_gpu_ne     :  2;
        unsigned int p13_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile13_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p13_frac_gpu_ne    : 24;
        unsigned int p13_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile13_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p14_fbdiv_gpu_ne         : 12;
        unsigned int p14_gpll_div_gpu_ne      :  5;
        unsigned int p14_vdcs_calib_gpu_ne    :  9;
        unsigned int p14_vdcs_path_gpu_ne     :  2;
        unsigned int p14_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile14_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p14_frac_gpu_ne    : 24;
        unsigned int p14_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile14_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p15_fbdiv_gpu_ne         : 12;
        unsigned int p15_gpll_div_gpu_ne      :  5;
        unsigned int p15_vdcs_calib_gpu_ne    :  9;
        unsigned int p15_vdcs_path_gpu_ne     :  2;
        unsigned int p15_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile15_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p15_frac_gpu_ne    : 24;
        unsigned int p15_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile15_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p16_fbdiv_gpu_ne         : 12;
        unsigned int p16_gpll_div_gpu_ne      :  5;
        unsigned int p16_vdcs_calib_gpu_ne    :  9;
        unsigned int p16_vdcs_path_gpu_ne     :  2;
        unsigned int p16_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile16_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p16_frac_gpu_ne    : 24;
        unsigned int p16_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile16_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p17_fbdiv_gpu_ne         : 12;
        unsigned int p17_gpll_div_gpu_ne      :  5;
        unsigned int p17_vdcs_calib_gpu_ne    :  9;
        unsigned int p17_vdcs_path_gpu_ne     :  2;
        unsigned int p17_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile17_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p17_frac_gpu_ne    : 24;
        unsigned int p17_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile17_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p18_fbdiv_gpu_ne         : 12;
        unsigned int p18_gpll_div_gpu_ne      :  5;
        unsigned int p18_vdcs_calib_gpu_ne    :  9;
        unsigned int p18_vdcs_path_gpu_ne     :  2;
        unsigned int p18_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile18_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p18_frac_gpu_ne    : 24;
        unsigned int p18_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile18_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p19_fbdiv_gpu_ne         : 12;
        unsigned int p19_gpll_div_gpu_ne      :  5;
        unsigned int p19_vdcs_calib_gpu_ne    :  9;
        unsigned int p19_vdcs_path_gpu_ne     :  2;
        unsigned int p19_vdcs_vd_param_gpu_ne :  2;
        unsigned int reserved_0               :  2;
    } reg;
} pdvfs_profile19_gpu_ne_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p19_frac_gpu_ne    : 24;
        unsigned int p19_pll_div_gpu_ne :  5;
        unsigned int reserved_0         :  3;
    } reg;
} pdvfs_profile19_gpu_ne_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_vdcs_calib_gpu_ne :  9;
        unsigned int cmd_vdcs_path_gpu_ne  :  2;
        unsigned int cmd_vdcs_calib        :  9;
        unsigned int cmd_vdcs_path         :  2;
        unsigned int cmd_ch2_volt_data     :  8;
        unsigned int reserved_0            :  2;
    } reg;
} pdvfs_cmd_vdcs_volt_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_dvfs_start :  1;
        unsigned int reserved_0     : 31;
    } reg;
} pdvfs_cmd_mode_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_queue_mode      :  1;
        unsigned int normal_or_link_mode :  1;
        unsigned int volt0_sel_ack_mode  :  1;
        unsigned int volt1_sel_ack_mode  :  1;
        unsigned int one_ctrl_two_mode   :  1;
        unsigned int volt0_dvs_mode      :  1;
        unsigned int volt1_dvs_mode      :  1;
        unsigned int volt0_dvs_wait_mode :  1;
        unsigned int volt1_dvs_wait_mode :  1;
        unsigned int freq_up_scale_mode  :  1;
        unsigned int freq_dn_scale_mode  :  1;
        unsigned int aftc_mode           :  1;
        unsigned int mode1_bakup_mode    :  1;
        unsigned int mode1_mode2_sel     :  1;
        unsigned int gpu_mode            :  1;
        unsigned int min_freq_trans_mode :  1;
        unsigned int reserved_0          : 16;
    } reg;
} pdvfs_mode_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_pipeline            :  1;
        unsigned int bypass_volt_const          :  1;
        unsigned int volt0_bypass_dvs_power_on  :  1;
        unsigned int volt0_bypass_dvs_power_off :  1;
        unsigned int bypass_pll0_timeout        :  1;
        unsigned int bypass_pll1_timeout        :  1;
        unsigned int bypass_vdcs0_cs            :  1;
        unsigned int bypass_vdcs1_cs            :  1;
        unsigned int bypass_vdcs0_dig_rst       :  1;
        unsigned int bypass_vdcs1_dig_rst       :  1;
        unsigned int bypass_vdcs_power_down     :  1;
        unsigned int bypass_vdcs                :  1;
        unsigned int reserved_0                 : 20;
    } reg;
} pdvfs_bypass_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_time_cfg       :  8;
        unsigned int ema_time_cfg      :  8;
        unsigned int div_time_cfg      :  8;
        unsigned int pipeline_time_cfg :  8;
    } reg;
} pdvfs_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_pre_timeout_cfg  : 16;
        unsigned int volt0_post_timeout_cfg : 16;
    } reg;
} pdvfs_volt0_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt1_pre_timeout_cfg  : 16;
        unsigned int volt1_post_timeout_cfg : 16;
    } reg;
} pdvfs_volt1_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_volt_rate_up_cfg : 14;
        unsigned int volt0_volt_rate_dn_cfg : 14;
        unsigned int reserved_0             :  4;
    } reg;
} pdvfs_volt0_rate_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt1_volt_rate_up_cfg : 14;
        unsigned int volt1_volt_rate_dn_cfg : 14;
        unsigned int reserved_0             :  4;
    } reg;
} pdvfs_volt1_rate_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_pre_time_up_cfg : 10;
        unsigned int volt0_pre_time_dn_cfg : 10;
        unsigned int reserved_0            : 12;
    } reg;
} pdvfs_volt0_pre_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt1_pre_time_up_cfg : 10;
        unsigned int volt1_pre_time_dn_cfg : 10;
        unsigned int reserved_0            : 12;
    } reg;
} pdvfs_volt1_pre_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_fix_time_up_cfg : 10;
        unsigned int volt0_fix_time_dn_cfg : 10;
        unsigned int reserved_0            : 12;
    } reg;
} pdvfs_volt0_fix_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt1_fix_time_up_cfg : 10;
        unsigned int volt1_fix_time_dn_cfg : 10;
        unsigned int reserved_0            : 12;
    } reg;
} pdvfs_volt1_fix_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt0_open_time_cfg  : 10;
        unsigned int volt0_close_time_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} pdvfs_volt0_open_close_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt1_open_time_cfg  : 10;
        unsigned int volt1_close_time_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} pdvfs_volt1_open_close_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int us_cfg     : 10;
        unsigned int reserved_0 : 22;
    } reg;
} pdvfs_us_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  8;
        unsigned int link_mem_vote :  1;
        unsigned int reserved_1    : 23;
    } reg;
} pdvfs_normal_volt_mem_vote_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt_stage0_cfg :  8;
        unsigned int volt_stage1_cfg :  8;
        unsigned int volt_stage2_cfg :  8;
        unsigned int volt_stage3_cfg :  8;
    } reg;
} pdvfs_link_mem_stage_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt_stage0_mem_data :  8;
        unsigned int volt_stage1_mem_data :  8;
        unsigned int volt_stage2_mem_data :  8;
        unsigned int volt_stage3_mem_data :  8;
    } reg;
} pdvfs_link_mem_cfg_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int volt_stage4_mem_data :  8;
        unsigned int reserved_0           : 24;
    } reg;
} pdvfs_link_mem_cfg_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_timeout_cfg : 10;
        unsigned int pll1_timeout_cfg : 10;
        unsigned int reserved_0       : 12;
    } reg;
} pdvfs_pll_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_step_fbdiv_ind       :  1;
        unsigned int pll0_step_frac_ind        :  1;
        unsigned int pll0_cs_open_threshold    :  4;
        unsigned int pll0_multiple_coarse_step :  4;
        unsigned int pll0_step_wait_time_cfg   :  4;
        unsigned int pll0_fine_tune_up_en      :  1;
        unsigned int pll0_fine_tune_dn_en      :  1;
        unsigned int reserved_0                : 16;
    } reg;
} pdvfs_pll0_scale_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll1_step_fbdiv_ind       :  1;
        unsigned int pll1_step_frac_ind        :  1;
        unsigned int pll1_cs_open_threshold    :  4;
        unsigned int pll1_multiple_coarse_step :  4;
        unsigned int pll1_step_wait_time_cfg   :  4;
        unsigned int pll1_fine_tune_up_en      :  1;
        unsigned int pll1_fine_tune_dn_en      :  1;
        unsigned int reserved_0                : 16;
    } reg;
} pdvfs_pll1_scale_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int max_profile_cfg  :  5;
        unsigned int vdcs_profile_cfg :  5;
        unsigned int reserved_0       : 22;
    } reg;
} pdvfs_profile_num_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_lowest_fbdiv_cfg : 12;
        unsigned int reserved_0            : 20;
    } reg;
} pdvfs_pll0_lowest_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_lowest_frac_cfg : 24;
        unsigned int reserved_0           :  8;
    } reg;
} pdvfs_pll0_lowest_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll1_lowest_fbdiv_cfg : 12;
        unsigned int reserved_0            : 20;
    } reg;
} pdvfs_pll1_lowest_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll1_lowest_frac_cfg : 24;
        unsigned int reserved_0           :  8;
    } reg;
} pdvfs_pll1_lowest_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_highest_fbdiv_cfg : 12;
        unsigned int reserved_0             : 20;
    } reg;
} pdvfs_pll0_highest_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll0_highest_frac_cfg : 24;
        unsigned int reserved_0            :  8;
    } reg;
} pdvfs_pll0_highest_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll1_highest_fbdiv_cfg : 12;
        unsigned int reserved_0             : 20;
    } reg;
} pdvfs_pll1_highest_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll1_highest_frac_cfg : 24;
        unsigned int reserved_0            :  8;
    } reg;
} pdvfs_pll1_highest_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int delta_fbdiv_cfg : 12;
        unsigned int reserved_0      : 20;
    } reg;
} pdvfs_delta_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int delta_frac_cfg : 24;
        unsigned int reserved_0     :  8;
    } reg;
} pdvfs_delta_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_mask0 : 32;
    } reg;
} pdvfs_queue_mask0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int queue_mask1 : 32;
    } reg;
} pdvfs_queue_mask1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_data    :  5;
        unsigned int sw_dvld    :  1;
        unsigned int sw_ack     :  1;
        unsigned int reserved_0 : 25;
    } reg;
} pdvfs_sw_profile_vote_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_vdcs_vd_param_gpu_ne :  2;
        unsigned int cmd_vdcs_vd_param        :  2;
        unsigned int reserved_0               : 28;
    } reg;
} pdvfs_cmd_vd_param_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_volt0_data :  8;
        unsigned int soft_volt0_dvld :  1;
        unsigned int soft_en_volt0   :  1;
        unsigned int reserved_0      :  6;
        unsigned int _bm_            : 16;
    } reg;
} pdvfs_soft_volt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_volt1_data :  8;
        unsigned int soft_volt1_dvld :  1;
        unsigned int soft_en_volt1   :  1;
        unsigned int reserved_0      :  6;
        unsigned int _bm_            : 16;
    } reg;
} pdvfs_soft_volt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_volt2_data :  8;
        unsigned int soft_volt2_dvld :  1;
        unsigned int soft_en_volt2   :  1;
        unsigned int reserved_0      :  6;
        unsigned int _bm_            : 16;
    } reg;
} pdvfs_soft_volt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_en_pipeline   :  1;
        unsigned int soft_pipeline      :  1;
        unsigned int soft_en_gt_gpll    :  1;
        unsigned int soft_gt_gpll       :  1;
        unsigned int soft_en_gt_gpll_ne :  1;
        unsigned int soft_gt_gpll_ne    :  1;
        unsigned int soft_en_sw_sel     :  1;
        unsigned int soft_sw_sel        :  1;
        unsigned int soft_en_vdcs_sel   :  1;
        unsigned int soft_vdcs_sel      :  1;
        unsigned int reserved_0         :  6;
        unsigned int _bm_               : 16;
    } reg;
} pdvfs_soft_gt_sw_pipeline_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_gpll_div    :  6;
        unsigned int soft_en_gpll_div :  1;
        unsigned int soft_pll_div     :  6;
        unsigned int soft_en_pll_div  :  1;
        unsigned int reserved_0       :  2;
        unsigned int _bm_             : 16;
    } reg;
} pdvfs_soft_div_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_gpll_div_ne    :  6;
        unsigned int soft_en_gpll_div_ne :  1;
        unsigned int soft_pll_div_ne     :  6;
        unsigned int soft_en_pll_div_ne  :  1;
        unsigned int reserved_0          :  2;
        unsigned int _bm_                : 16;
    } reg;
} pdvfs_soft_div_ne_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_cpu_ema    : 21;
        unsigned int soft_en_cpu_ema :  1;
        unsigned int reserved_0      : 10;
    } reg;
} pdvfs_soft_ema_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p35   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p45   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p55   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p65   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p65_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p75   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p75_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p85   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p85_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_0p95   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_0p95_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ema_1p05   : 21;
        unsigned int reserved_0 : 11;
    } reg;
} pdvfs_ema_1p05_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_pll0_en      :  1;
        unsigned int soft_pll0_bypass  :  1;
        unsigned int soft_pll0_refdiv  :  6;
        unsigned int soft_pll0_fbdiv   : 12;
        unsigned int soft_pll0_postiv1 :  3;
        unsigned int soft_pll0_postiv2 :  3;
        unsigned int soft_pll0_dvld    :  1;
        unsigned int soft_pll0_gt      :  1;
        unsigned int reserved_0        :  4;
    } reg;
} pdvfs_soft_cfg_pll0_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_pll0_frac  : 24;
        unsigned int soft_pll0_dsmen :  1;
        unsigned int soft_pll0_dacen :  1;
        unsigned int soft_en_pll0    :  1;
        unsigned int reserved_0      :  5;
    } reg;
} pdvfs_soft_cfg_pll0_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_pll1_en      :  1;
        unsigned int soft_pll1_bypass  :  1;
        unsigned int soft_pll1_refdiv  :  6;
        unsigned int soft_pll1_fbdiv   : 12;
        unsigned int soft_pll1_postiv1 :  3;
        unsigned int soft_pll1_postiv2 :  3;
        unsigned int soft_pll1_dvld    :  1;
        unsigned int soft_pll1_gt      :  1;
        unsigned int reserved_0        :  4;
    } reg;
} pdvfs_soft_cfg_pll1_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_pll1_frac  : 24;
        unsigned int soft_pll1_dsmen :  1;
        unsigned int soft_pll1_dacen :  1;
        unsigned int soft_en_pll1    :  1;
        unsigned int reserved_0      :  5;
    } reg;
} pdvfs_soft_cfg_pll1_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_vdcs0_en_active  :  1;
        unsigned int soft_vdcs0_en_passive :  1;
        unsigned int soft_vdcs0_calib      :  9;
        unsigned int soft_vdcs0_path       :  2;
        unsigned int soft_vdcs0_vd_param   :  2;
        unsigned int soft_en_vdcs0         :  1;
        unsigned int _bm_                  : 16;
    } reg;
} pdvfs_soft_vdcs0_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_vdcs1_en_active  :  1;
        unsigned int soft_vdcs1_en_passive :  1;
        unsigned int soft_vdcs1_calib      :  9;
        unsigned int soft_vdcs1_path       :  2;
        unsigned int soft_vdcs1_vd_param   :  2;
        unsigned int soft_en_vdcs1         :  1;
        unsigned int _bm_                  : 16;
    } reg;
} pdvfs_soft_vdcs1_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_vdcs0_dig_rst_n :  1;
        unsigned int soft_vdcs0_rst_n     :  1;
        unsigned int soft_vdcs0_cs        :  1;
        unsigned int soft_vdcs1_dig_rst_n :  1;
        unsigned int soft_vdcs1_rst_n     :  1;
        unsigned int soft_vdcs1_cs        :  1;
        unsigned int reserved_0           : 10;
        unsigned int _bm_                 : 16;
    } reg;
} pdvfs_soft_vdcs_dig_rst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int init_profile_num :  5;
        unsigned int init_profile_sel :  1;
        unsigned int reserved_0       : 26;
    } reg;
} pdvfs_init_profile_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int low_gear_volt         :  8;
        unsigned int low_profile_num       :  5;
        unsigned int bypass_pdvfs_low_flag :  1;
        unsigned int low_flag_mode         :  1;
        unsigned int reserved_0            :  1;
        unsigned int _bm_                  : 16;
    } reg;
} pdvfs_low_volt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_auto_gt :  1;
        unsigned int autogt_pdvfs   :  1;
        unsigned int reserved_0     : 30;
    } reg;
} pdvfs_auto_gate_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aftc_vote_en :  1;
        unsigned int deoc_vote_en :  1;
        unsigned int reserved_0   : 30;
    } reg;
} pdvfs_aftc_deoc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs_lock_timeout_cfg       : 10;
        unsigned int vdcs_calib_timeout_cfg      : 10;
        unsigned int vdcs_check_drop_timeout_cfg : 11;
        unsigned int reserved_0                  :  1;
    } reg;
} pdvfs_vdcs_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs_lowest_freq_fbdiv : 12;
        unsigned int reserved_0             : 20;
    } reg;
} pdvfs_vdcs_lowest_freq_fbdiv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdcs_lowest_freq_frac : 24;
        unsigned int reserved_0            :  8;
    } reg;
} pdvfs_vdcs_lowest_freq_frac_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int param_ready :  1;
        unsigned int reserved_0  : 31;
    } reg;
} pdvfs_parameter_ready_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int send_profile_time_thd :  4;
        unsigned int reserved_0            : 28;
    } reg;
} pdvfs_send_profile_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_rsv0 : 32;
    } reg;
} pdvfs_rsv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_rsv1 : 32;
    } reg;
} pdvfs_rsv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_version : 32;
    } reg;
} pdvfs_version_t;

#endif
