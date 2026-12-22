/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for dvs
 *
 */

#ifndef __DVS_REGIF_H__
#define __DVS_REGIF_H__

#define DVS_VOLT_REQ_0                  0x1000
#define DVS_VOLT_REQ_0_SW_VOLT0_DATA_SHIFT                            0
#define DVS_VOLT_REQ_0_SW_VOLT0_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_0_SW_VOLT0_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_1                  0x1004
#define DVS_VOLT_REQ_1_SW_VOLT1_DATA_SHIFT                            0
#define DVS_VOLT_REQ_1_SW_VOLT1_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_1_SW_VOLT1_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_2                  0x1008
#define DVS_VOLT_REQ_2_SW_VOLT2_DATA_SHIFT                            0
#define DVS_VOLT_REQ_2_SW_VOLT2_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_2_SW_VOLT2_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_3                  0x100c
#define DVS_VOLT_REQ_3_SW_VOLT3_DATA_SHIFT                            0
#define DVS_VOLT_REQ_3_SW_VOLT3_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_3_SW_VOLT3_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_4                  0x1010
#define DVS_VOLT_REQ_4_SW_VOLT4_DATA_SHIFT                            0
#define DVS_VOLT_REQ_4_SW_VOLT4_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_4_SW_VOLT4_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_5                  0x1014
#define DVS_VOLT_REQ_5_SW_VOLT5_DATA_SHIFT                            0
#define DVS_VOLT_REQ_5_SW_VOLT5_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_5_SW_VOLT5_DVLD_SHIFT                            8
#define DVS_SW_BYPASS_ENABLE_0          0x1018
#define DVS_SW_BYPASS_ENABLE_0_SW_CH_ENABLE_5_0_SHIFT                 0
#define DVS_SW_BYPASS_ENABLE_0_SW_CH_ENABLE_5_0_MASK                  0x0000003f
#define DVS_HW_BYPASS                   0x101c
#define DVS_HW_BYPASS_HW_CH_BYPASS_SHIFT                              0
#define DVS_HW_BYPASS_HW_CH_BYPASS_MASK                               0x0000003f
#define DVS_HW_BYPASS_HW_CH_ENABLE_SHIFT                              6
#define DVS_HW_BYPASS_HW_CH_ENABLE_MASK                               0x00000fc0
#define DVS_DECODER_EN                  0x1020
#define DVS_DECODER_EN_PROFILE_DECODER_EN_SHIFT                       0
#define DVS_DECODER_EN_PROFILE_DECODER_EN_MASK                        0x00000fff
#define DVS_SW_STATE_ACK5_0             0x1024
#define DVS_SW_STATE_ACK5_0_SW_VOLT_ACK_5_0_SHIFT                     0
#define DVS_SW_STATE_ACK5_0_SW_VOLT_ACK_5_0_MASK                      0x0000003f
#define DVS_VDDP_STATE                  0x1028
#define DVS_VDDP_STATE_VDDP_VOLT_DATA_SHIFT                           0
#define DVS_VDDP_STATE_VDDP_VOLT_DATA_MASK                            0x000000ff
#define DVS_VDDP_STATE_VDDP_ARBIT_DATA_SHIFT                          8
#define DVS_VDDP_STATE_VDDP_ARBIT_DATA_MASK                           0x0000ff00
#define DVS_VDDP_STATE_VDDP_CUR_DATA_SHIFT                            16
#define DVS_VDDP_STATE_VDDP_CUR_DATA_MASK                             0x00ff0000
#define DVS_VDDP_STATE_VDDP_TAR_DATA_SHIFT                            24
#define DVS_VDDP_STATE_VDDP_TAR_DATA_MASK                             0xff000000
#define DVS_VDDC_STATE                  0x102c
#define DVS_VDDC_STATE_VDDC_VOLT_DATA_SHIFT                           0
#define DVS_VDDC_STATE_VDDC_VOLT_DATA_MASK                            0x000000ff
#define DVS_VDDC_STATE_VDDC_CUR_DATA_SHIFT                            8
#define DVS_VDDC_STATE_VDDC_CUR_DATA_MASK                             0x0000ff00
#define DVS_VDDC_STATE_VDDC_PREVIOUS_DATA_SHIFT                       16
#define DVS_VDDC_STATE_VDDC_PREVIOUS_DATA_MASK                        0x00ff0000
#define DVS_VDDC_STATE_VDDP_PREVIOUS_DATA_SHIFT                       24
#define DVS_VDDC_STATE_VDDP_PREVIOUS_DATA_MASK                        0xff000000
#define DVS_FSM_STATE                   0x1030
#define DVS_FSM_STATE_CUR_MAIN_STATE_SHIFT                            0
#define DVS_FSM_STATE_CUR_MAIN_STATE_MASK                             0x000003ff
#define DVS_FSM_STATE_NXT_MAIN_STATE_SHIFT                            10
#define DVS_FSM_STATE_NXT_MAIN_STATE_MASK                             0x000ffc00
#define DVS_VDDP_FSM_STATE              0x1034
#define DVS_VDDP_FSM_STATE_VDDP_CUR_STATE_SHIFT                       0
#define DVS_VDDP_FSM_STATE_VDDP_CUR_STATE_MASK                        0x0000003f
#define DVS_VDDP_FSM_STATE_VDDP_NXT_STATE_SHIFT                       6
#define DVS_VDDP_FSM_STATE_VDDP_NXT_STATE_MASK                        0x00000fc0
#define DVS_VDDP_FSM_STATE_VDDP_CUR_SCALE_STATE_SHIFT                 12
#define DVS_VDDP_FSM_STATE_VDDP_CUR_SCALE_STATE_MASK                  0x000ff000
#define DVS_VDDP_FSM_STATE_VDDP_NXT_SCALE_STATE_SHIFT                 20
#define DVS_VDDP_FSM_STATE_VDDP_NXT_SCALE_STATE_MASK                  0x0ff00000
#define DVS_VDDC_FSM_STATE              0x1038
#define DVS_VDDC_FSM_STATE_VDDC_CUR_STATE_SHIFT                       0
#define DVS_VDDC_FSM_STATE_VDDC_CUR_STATE_MASK                        0x0000003f
#define DVS_VDDC_FSM_STATE_VDDC_NXT_STATE_SHIFT                       6
#define DVS_VDDC_FSM_STATE_VDDC_NXT_STATE_MASK                        0x00000fc0
#define DVS_VDDC_FSM_STATE_VDDC_CUR_SCALE_STATE_SHIFT                 12
#define DVS_VDDC_FSM_STATE_VDDC_CUR_SCALE_STATE_MASK                  0x000ff000
#define DVS_VDDC_FSM_STATE_VDDC_NXT_SCALE_STATE_SHIFT                 20
#define DVS_VDDC_FSM_STATE_VDDC_NXT_SCALE_STATE_MASK                  0x0ff00000
#define DVS_LOW_RANK_CFG                0x103c
#define DVS_LOW_RANK_CFG_LOW_RANK_CFG_SHIFT                           0
#define DVS_LOW_RANK_CFG_LOW_RANK_CFG_MASK                            0x000000ff
#define DVS_LOW_RANK_CFG_BYPASS_LOW_VOLT_FLAG_SHIFT                   8
#define DVS_LOW_RANK_CFG_BYPASS_LOW_VOLT_FLAG_MASK                    0x00000100
#define DVS_LOW_RANK_CFG_INTF_LOW_VOLT_FLAG_SHIFT                     9
#define DVS_LOW_RANK_CFG_INTF_LOW_VOLT_FLAG_MASK                      0x00000200
#define DVS_VDDP_CFG                    0x1040
#define DVS_VDDP_CFG_US_CFG_SHIFT                                     0
#define DVS_VDDP_CFG_US_CFG_MASK                                      0x000003ff
#define DVS_VDDP_CFG_VDDP_WAIT_MODE_SHIFT                             10
#define DVS_VDDP_CFG_VDDP_WAIT_MODE_MASK                              0x00000400
#define DVS_VDDP_CFG_VDDP_SEL_ACK_MODE_SHIFT                          11
#define DVS_VDDP_CFG_VDDP_SEL_ACK_MODE_MASK                           0x00000800
#define DVS_VDDP_CFG_VDDP_GAP_WAIT_CFG_SHIFT                          12
#define DVS_VDDP_CFG_VDDP_GAP_WAIT_CFG_MASK                           0x0007f000
#define DVS_VDDP_CFG_BYPASS_VDDP_POWER_ON_SHIFT                       19
#define DVS_VDDP_CFG_BYPASS_VDDP_POWER_ON_MASK                        0x00080000
#define DVS_VDDP_CFG_BYPASS_VDDP_POWER_OFF_SHIFT                      20
#define DVS_VDDP_CFG_BYPASS_VDDP_POWER_OFF_MASK                       0x00100000
#define DVS_VDDP_OVERTIME_CFG           0x1044
#define DVS_VDDP_OVERTIME_CFG_VDDP_PRE_TIMEOUT_CFG_SHIFT              0
#define DVS_VDDP_OVERTIME_CFG_VDDP_PRE_TIMEOUT_CFG_MASK               0x0000ffff
#define DVS_VDDP_OVERTIME_CFG_VDDP_POST_TIMEOUT_CFG_SHIFT             16
#define DVS_VDDP_OVERTIME_CFG_VDDP_POST_TIMEOUT_CFG_MASK              0xffff0000
#define DVS_VDDC_CFG                    0x1048
#define DVS_VDDC_CFG_VDDC_WAIT_MODE_SHIFT                             0
#define DVS_VDDC_CFG_VDDC_WAIT_MODE_MASK                              0x00000001
#define DVS_VDDC_CFG_VDDC_SEL_ACK_MODE_SHIFT                          1
#define DVS_VDDC_CFG_VDDC_SEL_ACK_MODE_MASK                           0x00000002
#define DVS_VDDC_CFG_VDDC_GAP_WAIT_CFG_SHIFT                          2
#define DVS_VDDC_CFG_VDDC_GAP_WAIT_CFG_MASK                           0x000001fc
#define DVS_VDDC_CFG_BYPASS_VDDC_POWER_ON_SHIFT                       9
#define DVS_VDDC_CFG_BYPASS_VDDC_POWER_ON_MASK                        0x00000200
#define DVS_VDDC_CFG_BYPASS_VDDC_POWER_OFF_SHIFT                      10
#define DVS_VDDC_CFG_BYPASS_VDDC_POWER_OFF_MASK                       0x00000400
#define DVS_VDDC_OVERTIME_CFG           0x104c
#define DVS_VDDC_OVERTIME_CFG_VDDC_PRE_TIMEOUT_CFG_SHIFT              0
#define DVS_VDDC_OVERTIME_CFG_VDDC_PRE_TIMEOUT_CFG_MASK               0x0000ffff
#define DVS_VDDC_OVERTIME_CFG_VDDC_POST_TIMEOUT_CFG_SHIFT             16
#define DVS_VDDC_OVERTIME_CFG_VDDC_POST_TIMEOUT_CFG_MASK              0xffff0000
#define DVS_SW_INITIAL_0                0x1050
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_0_SHIFT                      0
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_0_MASK                       0x000000ff
#define DVS_SW_INITIAL_0_HW_INITIAL_SEL_0_SHIFT                       8
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_1_SHIFT                      9
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_1_MASK                       0x0001fe00
#define DVS_SW_INITIAL_0_HW_INITIAL_SEL_1_SHIFT                       17
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_2_SHIFT                      18
#define DVS_SW_INITIAL_0_HW_INITIAL_VOLT_2_MASK                       0x03fc0000
#define DVS_SW_INITIAL_0_HW_INITIAL_SEL_2_SHIFT                       26
#define DVS_SW_INITIAL_1                0x1054
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_3_SHIFT                      0
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_3_MASK                       0x000000ff
#define DVS_SW_INITIAL_1_HW_INITIAL_SEL_3_SHIFT                       8
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_4_SHIFT                      9
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_4_MASK                       0x0001fe00
#define DVS_SW_INITIAL_1_HW_INITIAL_SEL_4_SHIFT                       17
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_5_SHIFT                      18
#define DVS_SW_INITIAL_1_HW_INITIAL_VOLT_5_MASK                       0x03fc0000
#define DVS_SW_INITIAL_1_HW_INITIAL_SEL_5_SHIFT                       26
#define DVS_SW_INITIAL_2                0x1058
#define DVS_SW_INITIAL_2_INITIAL_CUR_VDDP_SHIFT                       0
#define DVS_SW_INITIAL_2_INITIAL_CUR_VDDP_MASK                        0x000000ff
#define DVS_SW_INITIAL_2_INITIAL_CUR_VDDC_SHIFT                       8
#define DVS_SW_INITIAL_2_INITIAL_CUR_VDDC_MASK                        0x0000ff00
#define DVS_SW_INITIAL_2_INITIAL_SEL_SHIFT                            16
#define DVS_PROFILE_0_1                 0x105c
#define DVS_PROFILE_0_1_PROFILE_VOLT0_CFG_SHIFT                       0
#define DVS_PROFILE_0_1_PROFILE_VOLT0_CFG_MASK                        0x000000ff
#define DVS_PROFILE_0_1_PROFILE_VOLT1_CFG_SHIFT                       8
#define DVS_PROFILE_0_1_PROFILE_VOLT1_CFG_MASK                        0x0000ff00
#define DVS_PROFILE_2_3                 0x1060
#define DVS_PROFILE_2_3_PROFILE_VOLT2_CFG_SHIFT                       0
#define DVS_PROFILE_2_3_PROFILE_VOLT2_CFG_MASK                        0x000000ff
#define DVS_PROFILE_2_3_PROFILE_VOLT3_CFG_SHIFT                       8
#define DVS_PROFILE_2_3_PROFILE_VOLT3_CFG_MASK                        0x0000ff00
#define DVS_PROFILE_4_5                 0x1064
#define DVS_PROFILE_4_5_PROFILE_VOLT4_CFG_SHIFT                       0
#define DVS_PROFILE_4_5_PROFILE_VOLT4_CFG_MASK                        0x000000ff
#define DVS_PROFILE_4_5_PROFILE_VOLT5_CFG_SHIFT                       8
#define DVS_PROFILE_4_5_PROFILE_VOLT5_CFG_MASK                        0x0000ff00
#define DVS_PROFILE_6_7                 0x1068
#define DVS_PROFILE_6_7_PROFILE_VOLT6_CFG_SHIFT                       0
#define DVS_PROFILE_6_7_PROFILE_VOLT6_CFG_MASK                        0x000000ff
#define DVS_PROFILE_6_7_PROFILE_VOLT7_CFG_SHIFT                       8
#define DVS_PROFILE_6_7_PROFILE_VOLT7_CFG_MASK                        0x0000ff00
#define DVS_PROFILE_8_9                 0x106c
#define DVS_PROFILE_8_9_PROFILE_VOLT8_CFG_SHIFT                       0
#define DVS_PROFILE_8_9_PROFILE_VOLT8_CFG_MASK                        0x000000ff
#define DVS_PROFILE_8_9_PROFILE_VOLT9_CFG_SHIFT                       8
#define DVS_PROFILE_8_9_PROFILE_VOLT9_CFG_MASK                        0x0000ff00
#define DVS_PROFILE_10_11               0x1070
#define DVS_PROFILE_10_11_PROFILE_VOLT10_CFG_SHIFT                    0
#define DVS_PROFILE_10_11_PROFILE_VOLT10_CFG_MASK                     0x000000ff
#define DVS_PROFILE_10_11_PROFILE_VOLT11_CFG_SHIFT                    8
#define DVS_PROFILE_10_11_PROFILE_VOLT11_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_12_13               0x1074
#define DVS_PROFILE_12_13_PROFILE_VOLT12_CFG_SHIFT                    0
#define DVS_PROFILE_12_13_PROFILE_VOLT12_CFG_MASK                     0x000000ff
#define DVS_PROFILE_12_13_PROFILE_VOLT13_CFG_SHIFT                    8
#define DVS_PROFILE_12_13_PROFILE_VOLT13_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_14_15               0x1078
#define DVS_PROFILE_14_15_PROFILE_VOLT14_CFG_SHIFT                    0
#define DVS_PROFILE_14_15_PROFILE_VOLT14_CFG_MASK                     0x000000ff
#define DVS_PROFILE_14_15_PROFILE_VOLT15_CFG_SHIFT                    8
#define DVS_PROFILE_14_15_PROFILE_VOLT15_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_16_17               0x107c
#define DVS_PROFILE_16_17_PROFILE_VOLT16_CFG_SHIFT                    0
#define DVS_PROFILE_16_17_PROFILE_VOLT16_CFG_MASK                     0x000000ff
#define DVS_PROFILE_16_17_PROFILE_VOLT17_CFG_SHIFT                    8
#define DVS_PROFILE_16_17_PROFILE_VOLT17_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_18_19               0x1080
#define DVS_PROFILE_18_19_PROFILE_VOLT18_CFG_SHIFT                    0
#define DVS_PROFILE_18_19_PROFILE_VOLT18_CFG_MASK                     0x000000ff
#define DVS_PROFILE_18_19_PROFILE_VOLT19_CFG_SHIFT                    8
#define DVS_PROFILE_18_19_PROFILE_VOLT19_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_20_21               0x1084
#define DVS_PROFILE_20_21_PROFILE_VOLT20_CFG_SHIFT                    0
#define DVS_PROFILE_20_21_PROFILE_VOLT20_CFG_MASK                     0x000000ff
#define DVS_PROFILE_20_21_PROFILE_VOLT21_CFG_SHIFT                    8
#define DVS_PROFILE_20_21_PROFILE_VOLT21_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_22_23               0x1088
#define DVS_PROFILE_22_23_PROFILE_VOLT22_CFG_SHIFT                    0
#define DVS_PROFILE_22_23_PROFILE_VOLT22_CFG_MASK                     0x000000ff
#define DVS_PROFILE_22_23_PROFILE_VOLT23_CFG_SHIFT                    8
#define DVS_PROFILE_22_23_PROFILE_VOLT23_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_24_25               0x108c
#define DVS_PROFILE_24_25_PROFILE_VOLT24_CFG_SHIFT                    0
#define DVS_PROFILE_24_25_PROFILE_VOLT24_CFG_MASK                     0x000000ff
#define DVS_PROFILE_24_25_PROFILE_VOLT25_CFG_SHIFT                    8
#define DVS_PROFILE_24_25_PROFILE_VOLT25_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_26_27               0x1090
#define DVS_PROFILE_26_27_PROFILE_VOLT26_CFG_SHIFT                    0
#define DVS_PROFILE_26_27_PROFILE_VOLT26_CFG_MASK                     0x000000ff
#define DVS_PROFILE_26_27_PROFILE_VOLT27_CFG_SHIFT                    8
#define DVS_PROFILE_26_27_PROFILE_VOLT27_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_28_29               0x1094
#define DVS_PROFILE_28_29_PROFILE_VOLT28_CFG_SHIFT                    0
#define DVS_PROFILE_28_29_PROFILE_VOLT28_CFG_MASK                     0x000000ff
#define DVS_PROFILE_28_29_PROFILE_VOLT29_CFG_SHIFT                    8
#define DVS_PROFILE_28_29_PROFILE_VOLT29_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_30_31               0x1098
#define DVS_PROFILE_30_31_PROFILE_VOLT30_CFG_SHIFT                    0
#define DVS_PROFILE_30_31_PROFILE_VOLT30_CFG_MASK                     0x000000ff
#define DVS_PROFILE_30_31_PROFILE_VOLT31_CFG_SHIFT                    8
#define DVS_PROFILE_30_31_PROFILE_VOLT31_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_32_33               0x109c
#define DVS_PROFILE_32_33_PROFILE_VOLT32_CFG_SHIFT                    0
#define DVS_PROFILE_32_33_PROFILE_VOLT32_CFG_MASK                     0x000000ff
#define DVS_PROFILE_32_33_PROFILE_VOLT33_CFG_SHIFT                    8
#define DVS_PROFILE_32_33_PROFILE_VOLT33_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_34_35               0x10a0
#define DVS_PROFILE_34_35_PROFILE_VOLT34_CFG_SHIFT                    0
#define DVS_PROFILE_34_35_PROFILE_VOLT34_CFG_MASK                     0x000000ff
#define DVS_PROFILE_34_35_PROFILE_VOLT35_CFG_SHIFT                    8
#define DVS_PROFILE_34_35_PROFILE_VOLT35_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_36_37               0x10a4
#define DVS_PROFILE_36_37_PROFILE_VOLT36_CFG_SHIFT                    0
#define DVS_PROFILE_36_37_PROFILE_VOLT36_CFG_MASK                     0x000000ff
#define DVS_PROFILE_36_37_PROFILE_VOLT37_CFG_SHIFT                    8
#define DVS_PROFILE_36_37_PROFILE_VOLT37_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_38_39               0x10a8
#define DVS_PROFILE_38_39_PROFILE_VOLT38_CFG_SHIFT                    0
#define DVS_PROFILE_38_39_PROFILE_VOLT38_CFG_MASK                     0x000000ff
#define DVS_PROFILE_38_39_PROFILE_VOLT39_CFG_SHIFT                    8
#define DVS_PROFILE_38_39_PROFILE_VOLT39_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_40_41               0x10ac
#define DVS_PROFILE_40_41_PROFILE_VOLT40_CFG_SHIFT                    0
#define DVS_PROFILE_40_41_PROFILE_VOLT40_CFG_MASK                     0x000000ff
#define DVS_PROFILE_40_41_PROFILE_VOLT41_CFG_SHIFT                    8
#define DVS_PROFILE_40_41_PROFILE_VOLT41_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_42_43               0x10b0
#define DVS_PROFILE_42_43_PROFILE_VOLT42_CFG_SHIFT                    0
#define DVS_PROFILE_42_43_PROFILE_VOLT42_CFG_MASK                     0x000000ff
#define DVS_PROFILE_42_43_PROFILE_VOLT43_CFG_SHIFT                    8
#define DVS_PROFILE_42_43_PROFILE_VOLT43_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_44_45               0x10b4
#define DVS_PROFILE_44_45_PROFILE_VOLT44_CFG_SHIFT                    0
#define DVS_PROFILE_44_45_PROFILE_VOLT44_CFG_MASK                     0x000000ff
#define DVS_PROFILE_44_45_PROFILE_VOLT45_CFG_SHIFT                    8
#define DVS_PROFILE_44_45_PROFILE_VOLT45_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_46_47               0x10b8
#define DVS_PROFILE_46_47_PROFILE_VOLT46_CFG_SHIFT                    0
#define DVS_PROFILE_46_47_PROFILE_VOLT46_CFG_MASK                     0x000000ff
#define DVS_PROFILE_46_47_PROFILE_VOLT47_CFG_SHIFT                    8
#define DVS_PROFILE_46_47_PROFILE_VOLT47_CFG_MASK                     0x0000ff00
#define DVS_VDDP_VOLT_RATE              0x10dc
#define DVS_VDDP_VOLT_RATE_VDDP_RATE_UP_CFG_SHIFT                     0
#define DVS_VDDP_VOLT_RATE_VDDP_RATE_UP_CFG_MASK                      0x00003fff
#define DVS_VDDP_VOLT_RATE_VDDP_RATE_DN_CFG_SHIFT                     14
#define DVS_VDDP_VOLT_RATE_VDDP_RATE_DN_CFG_MASK                      0x0fffc000
#define DVS_VDDP_PRE_TIME               0x10e0
#define DVS_VDDP_PRE_TIME_VDDP_PRE_TIME_UP_CFG_SHIFT                  0
#define DVS_VDDP_PRE_TIME_VDDP_PRE_TIME_UP_CFG_MASK                   0x000003ff
#define DVS_VDDP_PRE_TIME_VDDP_PRE_TIME_DN_CFG_SHIFT                  10
#define DVS_VDDP_PRE_TIME_VDDP_PRE_TIME_DN_CFG_MASK                   0x000ffc00
#define DVS_VDDP_FIX_TIME               0x10e4
#define DVS_VDDP_FIX_TIME_VDDP_FIX_TIME_UP_CFG_SHIFT                  0
#define DVS_VDDP_FIX_TIME_VDDP_FIX_TIME_UP_CFG_MASK                   0x000003ff
#define DVS_VDDP_FIX_TIME_VDDP_FIX_TIME_DN_CFG_SHIFT                  10
#define DVS_VDDP_FIX_TIME_VDDP_FIX_TIME_DN_CFG_MASK                   0x000ffc00
#define DVS_VDDP_INIT_CLOSE_TIME        0x10e8
#define DVS_VDDP_INIT_CLOSE_TIME_VDDP_OPEN_TIME_CFG_SHIFT             0
#define DVS_VDDP_INIT_CLOSE_TIME_VDDP_OPEN_TIME_CFG_MASK              0x000003ff
#define DVS_VDDP_INIT_CLOSE_TIME_VDDP_CLOSE_TIME_CFG_SHIFT            10
#define DVS_VDDP_INIT_CLOSE_TIME_VDDP_CLOSE_TIME_CFG_MASK             0x000ffc00
#define DVS_VDDC_VOLT_RATE              0x10ec
#define DVS_VDDC_VOLT_RATE_VDDC_RATE_UP_CFG_SHIFT                     0
#define DVS_VDDC_VOLT_RATE_VDDC_RATE_UP_CFG_MASK                      0x00003fff
#define DVS_VDDC_VOLT_RATE_VDDC_RATE_DN_CFG_SHIFT                     14
#define DVS_VDDC_VOLT_RATE_VDDC_RATE_DN_CFG_MASK                      0x0fffc000
#define DVS_VDDC_PRE_TIME               0x10f0
#define DVS_VDDC_PRE_TIME_VDDC_PRE_TIME_UP_CFG_SHIFT                  0
#define DVS_VDDC_PRE_TIME_VDDC_PRE_TIME_UP_CFG_MASK                   0x000003ff
#define DVS_VDDC_PRE_TIME_VDDC_PRE_TIME_DN_CFG_SHIFT                  10
#define DVS_VDDC_PRE_TIME_VDDC_PRE_TIME_DN_CFG_MASK                   0x000ffc00
#define DVS_VDDC_FIX_TIME               0x10f4
#define DVS_VDDC_FIX_TIME_VDDC_FIX_TIME_UP_CFG_SHIFT                  0
#define DVS_VDDC_FIX_TIME_VDDC_FIX_TIME_UP_CFG_MASK                   0x000003ff
#define DVS_VDDC_FIX_TIME_VDDC_FIX_TIME_DN_CFG_SHIFT                  10
#define DVS_VDDC_FIX_TIME_VDDC_FIX_TIME_DN_CFG_MASK                   0x000ffc00
#define DVS_VDDC_INIT_CLOSE_TIME        0x10f8
#define DVS_VDDC_INIT_CLOSE_TIME_VDDC_OPEN_TIME_CFG_SHIFT             0
#define DVS_VDDC_INIT_CLOSE_TIME_VDDC_OPEN_TIME_CFG_MASK              0x000003ff
#define DVS_VDDC_INIT_CLOSE_TIME_VDDC_CLOSE_TIME_CFG_SHIFT            10
#define DVS_VDDC_INIT_CLOSE_TIME_VDDC_CLOSE_TIME_CFG_MASK             0x000ffc00
#define DVS_RETENTION                   0x10fc
#define DVS_RETENTION_RETENTION_DATA_SHIFT                            0
#define DVS_RETENTION_RETENTION_DATA_MASK                             0x000000ff
#define DVS_RETENTION_RETENTION_EN_SHIFT                              8
#define DVS_RETENTION_RETENTION_EN_MASK                               0x00000100
#define DVS_RETENTION_INTR_CLR_RETENTION_SHIFT                        9
#define DVS_RETENTION_INTR_CLR_RETENTION_MASK                         0x00000200
#define DVS_RETENTION_INTR_MASK_RETENTION_SHIFT                       10
#define DVS_RETENTION_INTR_MASK_RETENTION_MASK                        0x00000400
#define DVS_VDDP_INTR_OVERTIME          0x1100
#define DVS_VDDP_INTR_OVERTIME_INTR_CLR_VDDP_PRE_TIMEOUT_SHIFT        0
#define DVS_VDDP_INTR_OVERTIME_INTR_CLR_VDDP_PRE_TIMEOUT_MASK         0x00000001
#define DVS_VDDP_INTR_OVERTIME_INTR_MASK_VDDP_PRE_TIMEOUT_SHIFT       1
#define DVS_VDDP_INTR_OVERTIME_INTR_MASK_VDDP_PRE_TIMEOUT_MASK        0x00000002
#define DVS_VDDP_INTR_OVERTIME_INTR_CLR_VDDP_POST_TIMEOUT_SHIFT       2
#define DVS_VDDP_INTR_OVERTIME_INTR_CLR_VDDP_POST_TIMEOUT_MASK        0x00000004
#define DVS_VDDP_INTR_OVERTIME_INTR_MASK_VDDP_POST_TIMEOUT_SHIFT      3
#define DVS_VDDP_INTR_OVERTIME_INTR_MASK_VDDP_POST_TIMEOUT_MASK       0x00000008
#define DVS_VDDC_INTR_OVERTIME          0x1104
#define DVS_VDDC_INTR_OVERTIME_INTR_CLR_VDDC_PRE_TIMEOUT_SHIFT        0
#define DVS_VDDC_INTR_OVERTIME_INTR_CLR_VDDC_PRE_TIMEOUT_MASK         0x00000001
#define DVS_VDDC_INTR_OVERTIME_INTR_MASK_VDDC_PRE_TIMEOUT_SHIFT       1
#define DVS_VDDC_INTR_OVERTIME_INTR_MASK_VDDC_PRE_TIMEOUT_MASK        0x00000002
#define DVS_VDDC_INTR_OVERTIME_INTR_CLR_VDDC_POST_TIMEOUT_SHIFT       2
#define DVS_VDDC_INTR_OVERTIME_INTR_CLR_VDDC_POST_TIMEOUT_MASK        0x00000004
#define DVS_VDDC_INTR_OVERTIME_INTR_MASK_VDDC_POST_TIMEOUT_SHIFT      3
#define DVS_VDDC_INTR_OVERTIME_INTR_MASK_VDDC_POST_TIMEOUT_MASK       0x00000008
#define DVS_INTR_SW0                    0x1108
#define DVS_INTR_SW0_INTR_SW_5_0_SHIFT                                0
#define DVS_INTR_SW0_INTR_SW_5_0_MASK                                 0x0000003f
#define DVS_INTR_SW0_INTR_SW_5_0_MASK_SHIFT                           6
#define DVS_INTR_SW0_INTR_SW_5_0_MASK_MASK                            0x00000fc0
#define DVS_INTR_CLR_MASK_SW0           0x110c
#define DVS_INTR_CLR_MASK_SW0_INTR_CLR_SW_5_0_SHIFT                   0
#define DVS_INTR_CLR_MASK_SW0_INTR_CLR_SW_5_0_MASK                    0x0000003f
#define DVS_INTR_CLR_MASK_SW0_INTR_MASK_SW_5_0_SHIFT                  6
#define DVS_INTR_CLR_MASK_SW0_INTR_MASK_SW_5_0_MASK                   0x00000fc0
#define DVS_VIRTUAL_CHANNAL             0x1110
#define DVS_VIRTUAL_CHANNAL_CH_VIRTUAL_DVLD_SHIFT                     0
#define DVS_VIRTUAL_CHANNAL_CH_VIRTUAL_ACK_SHIFT                      1
#define DVS_VIRTUAL_CHANNAL_CH_VIRTUAL_ACK_MASK                       0x00000002
#define DVS_VDDP_VDDC_LINK              0x1114
#define DVS_VDDP_VDDC_LINK_VDDP_ONLY_FLAG_SHIFT                       0
#define DVS_VDDP_VDDC_LINK_VDDP_ONLY_FLAG_MASK                        0x00000001
#define DVS_VDDP_VDDC_LINK_VDDC_ONLY_FLAG_SHIFT                       1
#define DVS_VDDP_VDDC_LINK_VDDC_ONLY_FLAG_MASK                        0x00000002
#define DVS_MEM_VOLT                    0x1118
#define DVS_MEM_VOLT_MEM1_VOLT_SHIFT                                  0
#define DVS_MEM_VOLT_MEM1_VOLT_MASK                                   0x000000ff
#define DVS_MEM_VOLT_MEM2_VOLT_SHIFT                                  8
#define DVS_MEM_VOLT_MEM2_VOLT_MASK                                   0x0000ff00
#define DVS_MEM_VOLT_MEM_RET_SHIFT                                    16
#define DVS_MEM_VOLT_MEM_RET_MASK                                     0x00ff0000
#define DVS_MEM_RANK_VOLT               0x111c
#define DVS_MEM_RANK_VOLT_MEM_RANK_VOLT_SHIFT                         0
#define DVS_MEM_RANK_VOLT_MEM_RANK_VOLT_MASK                          0x000000ff
#define DVS_MEM_RANK_VOLT_MEM_RANK_RET_SHIFT                          8
#define DVS_MEM_RANK_VOLT_MEM_RANK_RET_MASK                           0x0000ff00
#define DVS_MEM_RANK_VOLT_RANK_UPDATE_READY_SHIFT                     16
#define DVS_MEM_RANK_VOLT_RANK_UPDATE_READY_MASK                      0x00010000
#define DVS_BYPASS_CLK_GATE             0x1120
#define DVS_BYPASS_CLK_GATE_BYPASS_AUTO_GT_SHIFT                      0
#define DVS_BYPASS_CLK_GATE_BYPASS_AUTO_GT_MASK                       0x00000001
#define DVS_BYPASS_CLK_GATE_AUTOGT_DVS_SHIFT                          1
#define DVS_BYPASS_CLK_GATE_AUTOGT_DVS_MASK                           0x00000002
#define DVS_IP_EN                       0x1124
#define DVS_IP_EN_IP_EN_SHIFT                                         0
#define DVS_IP_EN_IP_EN_MASK                                          0x00000001
#define DVS_INPUT0_2_VOLT_RPT           0x1128
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_DATA_SHIFT                0
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_DATA_MASK                 0x000000ff
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_DVLD_SHIFT                8
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_DVLD_MASK                 0x00000100
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_ACK_SHIFT                 9
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT0_ACK_MASK                  0x00000200
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_DATA_SHIFT                10
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_DATA_MASK                 0x0003fc00
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_DVLD_SHIFT                18
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_DVLD_MASK                 0x00040000
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_ACK_SHIFT                 19
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT1_ACK_MASK                  0x00080000
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_DATA_SHIFT                20
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_DATA_MASK                 0x0ff00000
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_DVLD_SHIFT                28
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_DVLD_MASK                 0x10000000
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_ACK_SHIFT                 29
#define DVS_INPUT0_2_VOLT_RPT_INTF_HW_VOLT2_ACK_MASK                  0x20000000
#define DVS_INPUT3_5_VOLT_RPT           0x112c
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_DATA_SHIFT                0
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_DATA_MASK                 0x000000ff
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_DVLD_SHIFT                8
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_DVLD_MASK                 0x00000100
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_ACK_SHIFT                 9
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT3_ACK_MASK                  0x00000200
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_DATA_SHIFT                10
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_DATA_MASK                 0x0003fc00
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_DVLD_SHIFT                18
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_DVLD_MASK                 0x00040000
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_ACK_SHIFT                 19
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT4_ACK_MASK                  0x00080000
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_DATA_SHIFT                20
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_DATA_MASK                 0x0ff00000
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_DVLD_SHIFT                28
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_DVLD_MASK                 0x10000000
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_ACK_SHIFT                 29
#define DVS_INPUT3_5_VOLT_RPT_INTF_HW_VOLT5_ACK_MASK                  0x20000000
#define DVS_ACK_RPT                     0x1130
#define DVS_ACK_RPT_INTF_LOGIC_PRE_ACK_SHIFT                          0
#define DVS_ACK_RPT_INTF_LOGIC_PRE_ACK_MASK                           0x00000001
#define DVS_ACK_RPT_INTF_LOGIC_POST_ACK_SHIFT                         1
#define DVS_ACK_RPT_INTF_LOGIC_POST_ACK_MASK                          0x00000002
#define DVS_ACK_RPT_INTF_MEM_PRE_ACK_SHIFT                            2
#define DVS_ACK_RPT_INTF_MEM_PRE_ACK_MASK                             0x00000004
#define DVS_ACK_RPT_INTF_MEM_POST_ACK_SHIFT                           3
#define DVS_ACK_RPT_INTF_MEM_POST_ACK_MASK                            0x00000008
#define DVS_ACK_RPT_INTF_IDLE_STATE_SHIFT                             4
#define DVS_ACK_RPT_INTF_IDLE_STATE_MASK                              0x00000010
#define DVS_CH_VIRTUAL                  0x1134
#define DVS_CH_VIRTUAL_INTR_CLR_CH_VIRTUAL_SHIFT                      0
#define DVS_CH_VIRTUAL_INTR_CLR_CH_VIRTUAL_MASK                       0x00000001
#define DVS_CH_VIRTUAL_INTR_MASK_CH_VIRTUAL_SHIFT                     1
#define DVS_CH_VIRTUAL_INTR_MASK_CH_VIRTUAL_MASK                      0x00000002
#define DVS_INTR_TIMEOUT_VIRTUAL_RET    0x1138
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_CH_VIRTUAL_SHIFT            0
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_CH_VIRTUAL_MASK             0x00000001
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_CH_VIRTUAL_MASK_SHIFT       1
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_CH_VIRTUAL_MASK_MASK        0x00000002
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_PRE_TIMEOUT_SHIFT      2
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_PRE_TIMEOUT_MASK       0x00000004
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_PRE_TIMEOUT_MASK_SHIFT 3
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_PRE_TIMEOUT_MASK_MASK  0x00000008
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_POST_TIMEOUT_SHIFT     4
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_POST_TIMEOUT_MASK      0x00000010
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_POST_TIMEOUT_MASK_SHIFT 5
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDC_POST_TIMEOUT_MASK_MASK  0x00000020
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_PRE_TIMEOUT_SHIFT      6
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_PRE_TIMEOUT_MASK       0x00000040
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_PRE_TIMEOUT_MASK_SHIFT 7
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_PRE_TIMEOUT_MASK_MASK  0x00000080
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_POST_TIMEOUT_SHIFT     8
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_POST_TIMEOUT_MASK      0x00000100
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_POST_TIMEOUT_MASK_SHIFT 9
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_POST_TIMEOUT_MASK_MASK  0x00000200
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_RETENTION_SHIFT             10
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_RETENTION_MASK              0x00000400
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_RETENTION_MASK_SHIFT        11
#define DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_RETENTION_MASK_MASK         0x00000800
#define DVS_VOLT_REQ_6                  0x2000
#define DVS_VOLT_REQ_6_SW_VOLT6_DATA_SHIFT                            0
#define DVS_VOLT_REQ_6_SW_VOLT6_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_6_SW_VOLT6_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_7                  0x2004
#define DVS_VOLT_REQ_7_SW_VOLT7_DATA_SHIFT                            0
#define DVS_VOLT_REQ_7_SW_VOLT7_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_7_SW_VOLT7_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_8                  0x2008
#define DVS_VOLT_REQ_8_SW_VOLT8_DATA_SHIFT                            0
#define DVS_VOLT_REQ_8_SW_VOLT8_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_8_SW_VOLT8_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_9                  0x200c
#define DVS_VOLT_REQ_9_SW_VOLT9_DATA_SHIFT                            0
#define DVS_VOLT_REQ_9_SW_VOLT9_DATA_MASK                             0x000000ff
#define DVS_VOLT_REQ_9_SW_VOLT9_DVLD_SHIFT                            8
#define DVS_VOLT_REQ_10                 0x2010
#define DVS_VOLT_REQ_10_SW_VOLT10_DATA_SHIFT                          0
#define DVS_VOLT_REQ_10_SW_VOLT10_DATA_MASK                           0x000000ff
#define DVS_VOLT_REQ_10_SW_VOLT10_DVLD_SHIFT                          8
#define DVS_VOLT_REQ_11                 0x2014
#define DVS_VOLT_REQ_11_SW_VOLT11_DATA_SHIFT                          0
#define DVS_VOLT_REQ_11_SW_VOLT11_DATA_MASK                           0x000000ff
#define DVS_VOLT_REQ_11_SW_VOLT11_DVLD_SHIFT                          8
#define DVS_SW_BYPASS_ENABLE_1          0x2018
#define DVS_SW_BYPASS_ENABLE_1_SW_CH_ENABLE_11_6_SHIFT                0
#define DVS_SW_BYPASS_ENABLE_1_SW_CH_ENABLE_11_6_MASK                 0x0000003f
#define DVS_SW_STATE_ACK_11_6           0x201c
#define DVS_SW_STATE_ACK_11_6_SW_VOLT_ACK_11_6_SHIFT                  0
#define DVS_SW_STATE_ACK_11_6_SW_VOLT_ACK_11_6_MASK                   0x0000003f
#define DVS_PROFILE_48_49               0x2020
#define DVS_PROFILE_48_49_PROFILE_VOLT48_CFG_SHIFT                    0
#define DVS_PROFILE_48_49_PROFILE_VOLT48_CFG_MASK                     0x000000ff
#define DVS_PROFILE_48_49_PROFILE_VOLT49_CFG_SHIFT                    8
#define DVS_PROFILE_48_49_PROFILE_VOLT49_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_50_51               0x2024
#define DVS_PROFILE_50_51_PROFILE_VOLT50_CFG_SHIFT                    0
#define DVS_PROFILE_50_51_PROFILE_VOLT50_CFG_MASK                     0x000000ff
#define DVS_PROFILE_50_51_PROFILE_VOLT51_CFG_SHIFT                    8
#define DVS_PROFILE_50_51_PROFILE_VOLT51_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_52_53               0x2028
#define DVS_PROFILE_52_53_PROFILE_VOLT52_CFG_SHIFT                    0
#define DVS_PROFILE_52_53_PROFILE_VOLT52_CFG_MASK                     0x000000ff
#define DVS_PROFILE_52_53_PROFILE_VOLT53_CFG_SHIFT                    8
#define DVS_PROFILE_52_53_PROFILE_VOLT53_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_54_55               0x202c
#define DVS_PROFILE_54_55_PROFILE_VOLT54_CFG_SHIFT                    0
#define DVS_PROFILE_54_55_PROFILE_VOLT54_CFG_MASK                     0x000000ff
#define DVS_PROFILE_54_55_PROFILE_VOLT55_CFG_SHIFT                    8
#define DVS_PROFILE_54_55_PROFILE_VOLT55_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_56_57               0x2030
#define DVS_PROFILE_56_57_PROFILE_VOLT56_CFG_SHIFT                    0
#define DVS_PROFILE_56_57_PROFILE_VOLT56_CFG_MASK                     0x000000ff
#define DVS_PROFILE_56_57_PROFILE_VOLT57_CFG_SHIFT                    8
#define DVS_PROFILE_56_57_PROFILE_VOLT57_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_58_59               0x2034
#define DVS_PROFILE_58_59_PROFILE_VOLT58_CFG_SHIFT                    0
#define DVS_PROFILE_58_59_PROFILE_VOLT58_CFG_MASK                     0x000000ff
#define DVS_PROFILE_58_59_PROFILE_VOLT59_CFG_SHIFT                    8
#define DVS_PROFILE_58_59_PROFILE_VOLT59_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_60_61               0x2038
#define DVS_PROFILE_60_61_PROFILE_VOLT60_CFG_SHIFT                    0
#define DVS_PROFILE_60_61_PROFILE_VOLT60_CFG_MASK                     0x000000ff
#define DVS_PROFILE_60_61_PROFILE_VOLT61_CFG_SHIFT                    8
#define DVS_PROFILE_60_61_PROFILE_VOLT61_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_62_63               0x203c
#define DVS_PROFILE_62_63_PROFILE_VOLT62_CFG_SHIFT                    0
#define DVS_PROFILE_62_63_PROFILE_VOLT62_CFG_MASK                     0x000000ff
#define DVS_PROFILE_62_63_PROFILE_VOLT63_CFG_SHIFT                    8
#define DVS_PROFILE_62_63_PROFILE_VOLT63_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_64_65               0x2040
#define DVS_PROFILE_64_65_PROFILE_VOLT64_CFG_SHIFT                    0
#define DVS_PROFILE_64_65_PROFILE_VOLT64_CFG_MASK                     0x000000ff
#define DVS_PROFILE_64_65_PROFILE_VOLT65_CFG_SHIFT                    8
#define DVS_PROFILE_64_65_PROFILE_VOLT65_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_66_67               0x2044
#define DVS_PROFILE_66_67_PROFILE_VOLT66_CFG_SHIFT                    0
#define DVS_PROFILE_66_67_PROFILE_VOLT66_CFG_MASK                     0x000000ff
#define DVS_PROFILE_66_67_PROFILE_VOLT67_CFG_SHIFT                    8
#define DVS_PROFILE_66_67_PROFILE_VOLT67_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_68_69               0x2048
#define DVS_PROFILE_68_69_PROFILE_VOLT68_CFG_SHIFT                    0
#define DVS_PROFILE_68_69_PROFILE_VOLT68_CFG_MASK                     0x000000ff
#define DVS_PROFILE_68_69_PROFILE_VOLT69_CFG_SHIFT                    8
#define DVS_PROFILE_68_69_PROFILE_VOLT69_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_70_71               0x204c
#define DVS_PROFILE_70_71_PROFILE_VOLT70_CFG_SHIFT                    0
#define DVS_PROFILE_70_71_PROFILE_VOLT70_CFG_MASK                     0x000000ff
#define DVS_PROFILE_70_71_PROFILE_VOLT71_CFG_SHIFT                    8
#define DVS_PROFILE_70_71_PROFILE_VOLT71_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_72_73               0x2050
#define DVS_PROFILE_72_73_PROFILE_VOLT72_CFG_SHIFT                    0
#define DVS_PROFILE_72_73_PROFILE_VOLT72_CFG_MASK                     0x000000ff
#define DVS_PROFILE_72_73_PROFILE_VOLT73_CFG_SHIFT                    8
#define DVS_PROFILE_72_73_PROFILE_VOLT73_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_74_75               0x2054
#define DVS_PROFILE_74_75_PROFILE_VOLT74_CFG_SHIFT                    0
#define DVS_PROFILE_74_75_PROFILE_VOLT74_CFG_MASK                     0x000000ff
#define DVS_PROFILE_74_75_PROFILE_VOLT75_CFG_SHIFT                    8
#define DVS_PROFILE_74_75_PROFILE_VOLT75_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_76_77               0x2058
#define DVS_PROFILE_76_77_PROFILE_VOLT76_CFG_SHIFT                    0
#define DVS_PROFILE_76_77_PROFILE_VOLT76_CFG_MASK                     0x000000ff
#define DVS_PROFILE_76_77_PROFILE_VOLT77_CFG_SHIFT                    8
#define DVS_PROFILE_76_77_PROFILE_VOLT77_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_78_79               0x205c
#define DVS_PROFILE_78_79_PROFILE_VOLT78_CFG_SHIFT                    0
#define DVS_PROFILE_78_79_PROFILE_VOLT78_CFG_MASK                     0x000000ff
#define DVS_PROFILE_78_79_PROFILE_VOLT79_CFG_SHIFT                    8
#define DVS_PROFILE_78_79_PROFILE_VOLT79_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_80_81               0x2060
#define DVS_PROFILE_80_81_PROFILE_VOLT80_CFG_SHIFT                    0
#define DVS_PROFILE_80_81_PROFILE_VOLT80_CFG_MASK                     0x000000ff
#define DVS_PROFILE_80_81_PROFILE_VOLT81_CFG_SHIFT                    8
#define DVS_PROFILE_80_81_PROFILE_VOLT81_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_82_83               0x2064
#define DVS_PROFILE_82_83_PROFILE_VOLT82_CFG_SHIFT                    0
#define DVS_PROFILE_82_83_PROFILE_VOLT82_CFG_MASK                     0x000000ff
#define DVS_PROFILE_82_83_PROFILE_VOLT83_CFG_SHIFT                    8
#define DVS_PROFILE_82_83_PROFILE_VOLT83_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_84_85               0x2068
#define DVS_PROFILE_84_85_PROFILE_VOLT84_CFG_SHIFT                    0
#define DVS_PROFILE_84_85_PROFILE_VOLT84_CFG_MASK                     0x000000ff
#define DVS_PROFILE_84_85_PROFILE_VOLT85_CFG_SHIFT                    8
#define DVS_PROFILE_84_85_PROFILE_VOLT85_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_86_87               0x206c
#define DVS_PROFILE_86_87_PROFILE_VOLT86_CFG_SHIFT                    0
#define DVS_PROFILE_86_87_PROFILE_VOLT86_CFG_MASK                     0x000000ff
#define DVS_PROFILE_86_87_PROFILE_VOLT87_CFG_SHIFT                    8
#define DVS_PROFILE_86_87_PROFILE_VOLT87_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_88_89               0x2070
#define DVS_PROFILE_88_89_PROFILE_VOLT88_CFG_SHIFT                    0
#define DVS_PROFILE_88_89_PROFILE_VOLT88_CFG_MASK                     0x000000ff
#define DVS_PROFILE_88_89_PROFILE_VOLT89_CFG_SHIFT                    8
#define DVS_PROFILE_88_89_PROFILE_VOLT89_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_90_91               0x2074
#define DVS_PROFILE_90_91_PROFILE_VOLT90_CFG_SHIFT                    0
#define DVS_PROFILE_90_91_PROFILE_VOLT90_CFG_MASK                     0x000000ff
#define DVS_PROFILE_90_91_PROFILE_VOLT91_CFG_SHIFT                    8
#define DVS_PROFILE_90_91_PROFILE_VOLT91_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_92_93               0x2078
#define DVS_PROFILE_92_93_PROFILE_VOLT92_CFG_SHIFT                    0
#define DVS_PROFILE_92_93_PROFILE_VOLT92_CFG_MASK                     0x000000ff
#define DVS_PROFILE_92_93_PROFILE_VOLT93_CFG_SHIFT                    8
#define DVS_PROFILE_92_93_PROFILE_VOLT93_CFG_MASK                     0x0000ff00
#define DVS_PROFILE_94_95               0x207c
#define DVS_PROFILE_94_95_PROFILE_VOLT94_CFG_SHIFT                    0
#define DVS_PROFILE_94_95_PROFILE_VOLT94_CFG_MASK                     0x000000ff
#define DVS_PROFILE_94_95_PROFILE_VOLT95_CFG_SHIFT                    8
#define DVS_PROFILE_94_95_PROFILE_VOLT95_CFG_MASK                     0x0000ff00
#define DVS_INTR_SW1                    0x2080
#define DVS_INTR_SW1_INTR_SW_11_6_SHIFT                               0
#define DVS_INTR_SW1_INTR_SW_11_6_MASK                                0x0000003f
#define DVS_INTR_SW1_INTR_SW_11_6_MASK_SHIFT                          6
#define DVS_INTR_SW1_INTR_SW_11_6_MASK_MASK                           0x00000fc0
#define DVS_INTR_CLR_MASK_SW1           0x2084
#define DVS_INTR_CLR_MASK_SW1_INTR_CLR_SW_11_6_SHIFT                  0
#define DVS_INTR_CLR_MASK_SW1_INTR_CLR_SW_11_6_MASK                   0x0000003f
#define DVS_INTR_CLR_MASK_SW1_INTR_MASK_SW_11_6_SHIFT                 6
#define DVS_INTR_CLR_MASK_SW1_INTR_MASK_SW_11_6_MASK                  0x00000fc0
#define DVS_VERSION                     0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt0_data :  8;
        unsigned int sw_volt0_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt1_data :  8;
        unsigned int sw_volt1_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt2_data :  8;
        unsigned int sw_volt2_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt3_data :  8;
        unsigned int sw_volt3_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt4_data :  8;
        unsigned int sw_volt4_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt5_data :  8;
        unsigned int sw_volt5_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ch_enable_5_0 :  6;
        unsigned int reserved_0       : 10;
        unsigned int _bm_             : 16;
    } reg;
} dvs_sw_bypass_enable_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_ch_bypass :  6;
        unsigned int hw_ch_enable :  6;
        unsigned int reserved_0   :  4;
        unsigned int _bm_         : 16;
    } reg;
} dvs_hw_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_decoder_en : 12;
        unsigned int reserved_0         :  4;
        unsigned int _bm_               : 16;
    } reg;
} dvs_decoder_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt_ack_5_0 :  6;
        unsigned int reserved_0      : 26;
    } reg;
} dvs_sw_state_ack5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_volt_data  :  8;
        unsigned int vddp_arbit_data :  8;
        unsigned int vddp_cur_data   :  8;
        unsigned int vddp_tar_data   :  8;
    } reg;
} dvs_vddp_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_volt_data     :  8;
        unsigned int vddc_cur_data      :  8;
        unsigned int vddc_previous_data :  8;
        unsigned int vddp_previous_data :  8;
    } reg;
} dvs_vddc_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_main_state : 10;
        unsigned int nxt_main_state : 10;
        unsigned int reserved_0     : 12;
    } reg;
} dvs_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_cur_dvs_state   :  6;
        unsigned int vddp_nxt_dvs_state   :  6;
        unsigned int vddp_cur_scale_state :  8;
        unsigned int vddp_nxt_scale_state :  8;
        unsigned int reserved_0           :  4;
    } reg;
} dvs_vddp_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_cur_dvs_state   :  6;
        unsigned int vddc_nxt_dvs_state   :  6;
        unsigned int vddc_cur_scale_state :  8;
        unsigned int vddc_nxt_scale_state :  8;
        unsigned int reserved_0           :  4;
    } reg;
} dvs_vddc_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int low_rank_cfg         :  8;
        unsigned int bypass_low_volt_flag :  1;
        unsigned int intf_low_volt_flag   :  1;
        unsigned int reserved_0           : 22;
    } reg;
} dvs_low_rank_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int us_cfg                    : 10;
        unsigned int vddp_dvs_wait_mode        :  1;
        unsigned int vddp_sel_ack_mode         :  1;
        unsigned int vddp_gap_wait_cfg         :  7;
        unsigned int bypass_vddp_dvs_power_on  :  1;
        unsigned int bypass_vddp_dvs_power_off :  1;
        unsigned int reserved_0                : 11;
    } reg;
} dvs_vddp_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_pre_timeout_cfg  : 16;
        unsigned int vddp_post_timeout_cfg : 16;
    } reg;
} dvs_vddp_overtime_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_dvs_wait_mode        :  1;
        unsigned int vddc_sel_ack_mode         :  1;
        unsigned int vddc_gap_wait_cfg         :  7;
        unsigned int bypass_vddc_dvs_power_on  :  1;
        unsigned int bypass_vddc_dvs_power_off :  1;
        unsigned int reserved_0                : 21;
    } reg;
} dvs_vddc_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_pre_timeout_cfg  : 16;
        unsigned int vddc_post_timeout_cfg : 16;
    } reg;
} dvs_vddc_overtime_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_initial_volt_0 :  8;
        unsigned int hw_initial_sel_0  :  1;
        unsigned int hw_initial_volt_1 :  8;
        unsigned int hw_initial_sel_1  :  1;
        unsigned int hw_initial_volt_2 :  8;
        unsigned int hw_initial_sel_2  :  1;
        unsigned int reserved_0        :  5;
    } reg;
} dvs_sw_initial_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hw_initial_volt_3 :  8;
        unsigned int hw_initial_sel_3  :  1;
        unsigned int hw_initial_volt_4 :  8;
        unsigned int hw_initial_sel_4  :  1;
        unsigned int hw_initial_volt_5 :  8;
        unsigned int hw_initial_sel_5  :  1;
        unsigned int reserved_0        :  5;
    } reg;
} dvs_sw_initial_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int initial_cur_vddp :  8;
        unsigned int initial_cur_vddc :  8;
        unsigned int initial_sel      :  1;
        unsigned int reserved_0       : 15;
    } reg;
} dvs_sw_initial_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt0_cfg :  8;
        unsigned int profile_volt1_cfg :  8;
        unsigned int _bm_              : 16;
    } reg;
} dvs_profile_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt2_cfg :  8;
        unsigned int profile_volt3_cfg :  8;
        unsigned int _bm_              : 16;
    } reg;
} dvs_profile_2_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt4_cfg :  8;
        unsigned int profile_volt5_cfg :  8;
        unsigned int _bm_              : 16;
    } reg;
} dvs_profile_4_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt6_cfg :  8;
        unsigned int profile_volt7_cfg :  8;
        unsigned int _bm_              : 16;
    } reg;
} dvs_profile_6_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt8_cfg :  8;
        unsigned int profile_volt9_cfg :  8;
        unsigned int _bm_              : 16;
    } reg;
} dvs_profile_8_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt10_cfg :  8;
        unsigned int profile_volt11_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_10_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt12_cfg :  8;
        unsigned int profile_volt13_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_12_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt14_cfg :  8;
        unsigned int profile_volt15_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_14_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt16_cfg :  8;
        unsigned int profile_volt17_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_16_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt18_cfg :  8;
        unsigned int profile_volt19_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_18_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt20_cfg :  8;
        unsigned int profile_volt21_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_20_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt22_cfg :  8;
        unsigned int profile_volt23_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_22_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt24_cfg :  8;
        unsigned int profile_volt25_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_24_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt26_cfg :  8;
        unsigned int profile_volt27_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_26_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt28_cfg :  8;
        unsigned int profile_volt29_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_28_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt30_cfg :  8;
        unsigned int profile_volt31_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_30_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt32_cfg :  8;
        unsigned int profile_volt33_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_32_33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt34_cfg :  8;
        unsigned int profile_volt35_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_34_35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt36_cfg :  8;
        unsigned int profile_volt37_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_36_37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt38_cfg :  8;
        unsigned int profile_volt39_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_38_39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt40_cfg :  8;
        unsigned int profile_volt41_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_40_41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt42_cfg :  8;
        unsigned int profile_volt43_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_42_43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt44_cfg :  8;
        unsigned int profile_volt45_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_44_45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt46_cfg :  8;
        unsigned int profile_volt47_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_46_47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_rate_up_cfg : 14;
        unsigned int vddp_rate_dn_cfg : 14;
        unsigned int reserved_0       :  4;
    } reg;
} dvs_vddp_volt_rate_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_pre_time_up_cfg : 10;
        unsigned int vddp_pre_time_dn_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} dvs_vddp_pre_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_fix_time_up_cfg : 10;
        unsigned int vddp_fix_time_dn_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} dvs_vddp_fix_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_open_time_cfg  : 10;
        unsigned int vddp_close_time_cfg : 10;
        unsigned int reserved_0          : 12;
    } reg;
} dvs_vddp_init_close_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_rate_up_cfg : 14;
        unsigned int vddc_rate_dn_cfg : 14;
        unsigned int reserved_0       :  4;
    } reg;
} dvs_vddc_volt_rate_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_pre_time_up_cfg : 10;
        unsigned int vddc_pre_time_dn_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} dvs_vddc_pre_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_fix_time_up_cfg : 10;
        unsigned int vddc_fix_time_dn_cfg : 10;
        unsigned int reserved_0           : 12;
    } reg;
} dvs_vddc_fix_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddc_open_time_cfg  : 10;
        unsigned int vddc_close_time_cfg : 10;
        unsigned int reserved_0          : 12;
    } reg;
} dvs_vddc_init_close_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dvs_retention_data  :  8;
        unsigned int dvs_retention_en    :  1;
        unsigned int intr_clr_retention  :  1;
        unsigned int intr_mask_retention :  1;
        unsigned int reserved_0          :  5;
        unsigned int _bm_                : 16;
    } reg;
} dvs_retention_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_vddp_pre_timeout   :  1;
        unsigned int intr_mask_vddp_pre_timeout  :  1;
        unsigned int intr_clr_vddp_post_timeout  :  1;
        unsigned int intr_mask_vddp_post_timeout :  1;
        unsigned int reserved_0                  : 12;
        unsigned int _bm_                        : 16;
    } reg;
} dvs_vddp_intr_overtime_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_vddc_pre_timeout   :  1;
        unsigned int intr_mask_vddc_pre_timeout  :  1;
        unsigned int intr_clr_vddc_post_timeout  :  1;
        unsigned int intr_mask_vddc_post_timeout :  1;
        unsigned int reserved_0                  : 12;
        unsigned int _bm_                        : 16;
    } reg;
} dvs_vddc_intr_overtime_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sw_5_0      :  6;
        unsigned int intr_sw_5_0_mask :  6;
        unsigned int reserved_0       : 20;
    } reg;
} dvs_intr_sw0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_sw_5_0  :  6;
        unsigned int intr_mask_sw_5_0 :  6;
        unsigned int reserved_0       :  4;
        unsigned int _bm_             : 16;
    } reg;
} dvs_intr_clr_mask_sw0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ch_virtual_dvld :  1;
        unsigned int ch_virtual_ack  :  1;
        unsigned int reserved_0      : 30;
    } reg;
} dvs_virtual_channal_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vddp_only_flag :  1;
        unsigned int vddc_only_flag :  1;
        unsigned int reserved_0     : 30;
    } reg;
} dvs_vddp_vddc_link_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem1_volt  :  8;
        unsigned int mem2_volt  :  8;
        unsigned int mem_ret    :  8;
        unsigned int reserved_0 :  8;
    } reg;
} dvs_mem_volt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_rank_volt     :  8;
        unsigned int mem_rank_ret      :  8;
        unsigned int rank_update_ready :  1;
        unsigned int reserved_0        : 15;
    } reg;
} dvs_mem_rank_volt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_auto_gt :  1;
        unsigned int autogt_dvs     :  1;
        unsigned int reserved_0     : 30;
    } reg;
} dvs_bypass_clk_gate_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dvs_ip_en  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} dvs_ip_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_hw_volt0_data :  8;
        unsigned int intf_hw_volt0_dvld :  1;
        unsigned int intf_hw_volt0_ack  :  1;
        unsigned int intf_hw_volt1_data :  8;
        unsigned int intf_hw_volt1_dvld :  1;
        unsigned int intf_hw_volt1_ack  :  1;
        unsigned int intf_hw_volt2_data :  8;
        unsigned int intf_hw_volt2_dvld :  1;
        unsigned int intf_hw_volt2_ack  :  1;
        unsigned int reserved_0         :  2;
    } reg;
} dvs_input0_2_volt_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_hw_volt3_data :  8;
        unsigned int intf_hw_volt3_dvld :  1;
        unsigned int intf_hw_volt3_ack  :  1;
        unsigned int intf_hw_volt4_data :  8;
        unsigned int intf_hw_volt4_dvld :  1;
        unsigned int intf_hw_volt4_ack  :  1;
        unsigned int intf_hw_volt5_data :  8;
        unsigned int intf_hw_volt5_dvld :  1;
        unsigned int intf_hw_volt5_ack  :  1;
        unsigned int reserved_0         :  2;
    } reg;
} dvs_input3_5_volt_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_logic_pre_ack  :  1;
        unsigned int intf_logic_post_ack :  1;
        unsigned int intf_mem_pre_ack    :  1;
        unsigned int intf_mem_post_ack   :  1;
        unsigned int intf_dvs_idle_state :  1;
        unsigned int reserved_0          : 27;
    } reg;
} dvs_ack_rpt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_ch_virtual  :  1;
        unsigned int intr_mask_ch_virtual :  1;
        unsigned int reserved_0           : 14;
        unsigned int _bm_                 : 16;
    } reg;
} dvs_ch_virtual_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ch_virtual             :  1;
        unsigned int intr_ch_virtual_mask        :  1;
        unsigned int intr_vddc_pre_timeout       :  1;
        unsigned int intr_vddc_pre_timeout_mask  :  1;
        unsigned int intr_vddc_post_timeout      :  1;
        unsigned int intr_vddc_post_timeout_mask :  1;
        unsigned int intr_vddp_pre_timeout       :  1;
        unsigned int intr_vddp_pre_timeout_mask  :  1;
        unsigned int intr_vddp_post_timeout      :  1;
        unsigned int intr_vddp_post_timeout_mask :  1;
        unsigned int intr_retention              :  1;
        unsigned int intr_retention_mask         :  1;
        unsigned int reserved_0                  : 20;
    } reg;
} dvs_intr_timeout_virtual_ret_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt6_data :  8;
        unsigned int sw_volt6_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt7_data :  8;
        unsigned int sw_volt7_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt8_data :  8;
        unsigned int sw_volt8_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt9_data :  8;
        unsigned int sw_volt9_dvld :  1;
        unsigned int reserved_0    :  7;
        unsigned int _bm_          : 16;
    } reg;
} dvs_volt_req_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt10_data :  8;
        unsigned int sw_volt10_dvld :  1;
        unsigned int reserved_0     :  7;
        unsigned int _bm_           : 16;
    } reg;
} dvs_volt_req_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt11_data :  8;
        unsigned int sw_volt11_dvld :  1;
        unsigned int reserved_0     :  7;
        unsigned int _bm_           : 16;
    } reg;
} dvs_volt_req_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ch_enable_11_6 :  6;
        unsigned int reserved_0        : 10;
        unsigned int _bm_              : 16;
    } reg;
} dvs_sw_bypass_enable_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_volt_ack_11_6 :  6;
        unsigned int reserved_0       : 26;
    } reg;
} dvs_sw_state_ack_11_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt48_cfg :  8;
        unsigned int profile_volt49_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_48_49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt50_cfg :  8;
        unsigned int profile_volt51_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_50_51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt52_cfg :  8;
        unsigned int profile_volt53_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_52_53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt54_cfg :  8;
        unsigned int profile_volt55_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_54_55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt56_cfg :  8;
        unsigned int profile_volt57_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_56_57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt58_cfg :  8;
        unsigned int profile_volt59_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_58_59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt60_cfg :  8;
        unsigned int profile_volt61_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_60_61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt62_cfg :  8;
        unsigned int profile_volt63_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_62_63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt64_cfg :  8;
        unsigned int profile_volt65_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_64_65_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt66_cfg :  8;
        unsigned int profile_volt67_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_66_67_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt68_cfg :  8;
        unsigned int profile_volt69_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_68_69_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt70_cfg :  8;
        unsigned int profile_volt71_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_70_71_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt72_cfg :  8;
        unsigned int profile_volt73_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_72_73_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt74_cfg :  8;
        unsigned int profile_volt75_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_74_75_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt76_cfg :  8;
        unsigned int profile_volt77_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_76_77_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt78_cfg :  8;
        unsigned int profile_volt79_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_78_79_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt80_cfg :  8;
        unsigned int profile_volt81_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_80_81_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt82_cfg :  8;
        unsigned int profile_volt83_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_82_83_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt84_cfg :  8;
        unsigned int profile_volt85_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_84_85_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt86_cfg :  8;
        unsigned int profile_volt87_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_86_87_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt88_cfg :  8;
        unsigned int profile_volt89_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_88_89_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt90_cfg :  8;
        unsigned int profile_volt91_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_90_91_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt92_cfg :  8;
        unsigned int profile_volt93_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_92_93_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int profile_volt94_cfg :  8;
        unsigned int profile_volt95_cfg :  8;
        unsigned int _bm_               : 16;
    } reg;
} dvs_profile_94_95_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sw_11_6      :  6;
        unsigned int intr_sw_11_6_mask :  6;
        unsigned int reserved_0        : 20;
    } reg;
} dvs_intr_sw1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_sw_11_6  :  6;
        unsigned int intr_mask_sw_11_6 :  6;
        unsigned int reserved_0        :  4;
        unsigned int _bm_              : 16;
    } reg;
} dvs_intr_clr_mask_sw1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_version : 32;
    } reg;
} dvs_version_t;

#endif
