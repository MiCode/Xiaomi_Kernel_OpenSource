/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for coul1_ctrl
 *
 */

#ifndef __COUL1_CTRL_REGIF_H__
#define __COUL1_CTRL_REGIF_H__

#define COUL1_CTRL_COUL1_POCV_0                         0x1000
#define COUL1_CTRL_COUL1_POCV_1                         0x1001
#define COUL1_CTRL_COUL1_POCV_2                         0x1002
#define COUL1_CTRL_COUL1_POCI_0                         0x1003
#define COUL1_CTRL_COUL1_POCI_1                         0x1004
#define COUL1_CTRL_COUL1_POCI_2                         0x1005
#define COUL1_CTRL_COUL1_CAL_V_0                        0x1006
#define COUL1_CTRL_COUL1_CAL_V_1                        0x1007
#define COUL1_CTRL_COUL1_CAL_V_2                        0x1008
#define COUL1_CTRL_COUL1_CAL_I_0                        0x1009
#define COUL1_CTRL_COUL1_CAL_I_1                        0x100a
#define COUL1_CTRL_COUL1_CAL_I_2                        0x100b
#define COUL1_CTRL_COUL1_SAMP_V_0                       0x100c
#define COUL1_CTRL_COUL1_SAMP_V_1                       0x100d
#define COUL1_CTRL_COUL1_SAMP_V_2                       0x100e
#define COUL1_CTRL_COUL1_SAMP_I_0                       0x100f
#define COUL1_CTRL_COUL1_SAMP_I_1                       0x1010
#define COUL1_CTRL_COUL1_SAMP_I_2                       0x1011
#define COUL1_CTRL_COUL1_V_RO_0                         0x1012
#define COUL1_CTRL_COUL1_V_RO_1                         0x1013
#define COUL1_CTRL_COUL1_V_RO_2                         0x1014
#define COUL1_CTRL_COUL1_I_RO_0                         0x1015
#define COUL1_CTRL_COUL1_I_RO_1                         0x1016
#define COUL1_CTRL_COUL1_I_RO_2                         0x1017
#define COUL1_CTRL_COUL1_TEMP_0                         0x1018
#define COUL1_CTRL_COUL1_TEMP_1                         0x1019
#define COUL1_CTRL_COUL1_TEMP_1_COUL1_TEMP_1_SHIFT                            0
#define COUL1_CTRL_COUL1_TEMP_1_COUL1_TEMP_1_MASK                             0x0000000f
#define COUL1_CTRL_COUL1_LP_CNT_0                       0x101a
#define COUL1_CTRL_COUL1_LP_CNT_1                       0x101b
#define COUL1_CTRL_COUL1_LP_CNT_2                       0x101c
#define COUL1_CTRL_COUL1_V_RO_0_0                       0x101d
#define COUL1_CTRL_COUL1_V_RO_0_1                       0x101e
#define COUL1_CTRL_COUL1_V_RO_0_2                       0x101f
#define COUL1_CTRL_COUL1_V_RO_1_0                       0x1020
#define COUL1_CTRL_COUL1_V_RO_1_1                       0x1021
#define COUL1_CTRL_COUL1_V_RO_1_2                       0x1022
#define COUL1_CTRL_COUL1_V_RO_2_0                       0x1023
#define COUL1_CTRL_COUL1_V_RO_2_1                       0x1024
#define COUL1_CTRL_COUL1_V_RO_2_2                       0x1025
#define COUL1_CTRL_COUL1_V_RO_3_0                       0x1026
#define COUL1_CTRL_COUL1_V_RO_3_1                       0x1027
#define COUL1_CTRL_COUL1_V_RO_3_2                       0x1028
#define COUL1_CTRL_COUL1_V_RO_4_0                       0x1029
#define COUL1_CTRL_COUL1_V_RO_4_1                       0x102a
#define COUL1_CTRL_COUL1_V_RO_4_2                       0x102b
#define COUL1_CTRL_COUL1_V_RO_5_0                       0x102c
#define COUL1_CTRL_COUL1_V_RO_5_1                       0x102d
#define COUL1_CTRL_COUL1_V_RO_5_2                       0x102e
#define COUL1_CTRL_COUL1_V_RO_6_0                       0x102f
#define COUL1_CTRL_COUL1_V_RO_6_1                       0x1030
#define COUL1_CTRL_COUL1_V_RO_6_2                       0x1031
#define COUL1_CTRL_COUL1_V_RO_7_0                       0x1032
#define COUL1_CTRL_COUL1_V_RO_7_1                       0x1033
#define COUL1_CTRL_COUL1_V_RO_7_2                       0x1034
#define COUL1_CTRL_COUL1_I_RO_0_0                       0x1035
#define COUL1_CTRL_COUL1_I_RO_0_1                       0x1036
#define COUL1_CTRL_COUL1_I_RO_0_2                       0x1037
#define COUL1_CTRL_COUL1_I_RO_1_0                       0x1038
#define COUL1_CTRL_COUL1_I_RO_1_1                       0x1039
#define COUL1_CTRL_COUL1_I_RO_1_2                       0x103a
#define COUL1_CTRL_COUL1_I_RO_2_0                       0x103b
#define COUL1_CTRL_COUL1_I_RO_2_1                       0x103c
#define COUL1_CTRL_COUL1_I_RO_2_2                       0x103d
#define COUL1_CTRL_COUL1_I_RO_3_0                       0x103e
#define COUL1_CTRL_COUL1_I_RO_3_1                       0x103f
#define COUL1_CTRL_COUL1_I_RO_3_2                       0x1040
#define COUL1_CTRL_COUL1_I_RO_4_0                       0x1041
#define COUL1_CTRL_COUL1_I_RO_4_1                       0x1042
#define COUL1_CTRL_COUL1_I_RO_4_2                       0x1043
#define COUL1_CTRL_COUL1_I_RO_5_0                       0x1044
#define COUL1_CTRL_COUL1_I_RO_5_1                       0x1045
#define COUL1_CTRL_COUL1_I_RO_5_2                       0x1046
#define COUL1_CTRL_COUL1_I_RO_6_0                       0x1047
#define COUL1_CTRL_COUL1_I_RO_6_1                       0x1048
#define COUL1_CTRL_COUL1_I_RO_6_2                       0x1049
#define COUL1_CTRL_COUL1_I_RO_7_0                       0x104a
#define COUL1_CTRL_COUL1_I_RO_7_1                       0x104b
#define COUL1_CTRL_COUL1_I_RO_7_2                       0x104c
#define COUL1_CTRL_COUL1_TEMP_0_0                       0x104d
#define COUL1_CTRL_COUL1_TEMP_0_1                       0x104e
#define COUL1_CTRL_COUL1_TEMP_0_1_COUL1_TEMP_0_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_0_1_COUL1_TEMP_0_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_1_0                       0x104f
#define COUL1_CTRL_COUL1_TEMP_1_1                       0x1050
#define COUL1_CTRL_COUL1_TEMP_1_1_COUL1_TEMP_1_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_1_1_COUL1_TEMP_1_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_2_0                       0x1051
#define COUL1_CTRL_COUL1_TEMP_2_1                       0x1052
#define COUL1_CTRL_COUL1_TEMP_2_1_COUL1_TEMP_2_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_2_1_COUL1_TEMP_2_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_3_0                       0x1053
#define COUL1_CTRL_COUL1_TEMP_3_1                       0x1054
#define COUL1_CTRL_COUL1_TEMP_3_1_COUL1_TEMP_3_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_3_1_COUL1_TEMP_3_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_4_0                       0x1055
#define COUL1_CTRL_COUL1_TEMP_4_1                       0x1056
#define COUL1_CTRL_COUL1_TEMP_4_1_COUL1_TEMP_4_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_4_1_COUL1_TEMP_4_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_5_0                       0x1057
#define COUL1_CTRL_COUL1_TEMP_5_1                       0x1058
#define COUL1_CTRL_COUL1_TEMP_5_1_COUL1_TEMP_5_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_5_1_COUL1_TEMP_5_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_6_0                       0x1059
#define COUL1_CTRL_COUL1_TEMP_6_1                       0x105a
#define COUL1_CTRL_COUL1_TEMP_6_1_COUL1_TEMP_6_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_6_1_COUL1_TEMP_6_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_TEMP_7_0                       0x105b
#define COUL1_CTRL_COUL1_TEMP_7_1                       0x105c
#define COUL1_CTRL_COUL1_TEMP_7_1_COUL1_TEMP_7_1_SHIFT                        0
#define COUL1_CTRL_COUL1_TEMP_7_1_COUL1_TEMP_7_1_MASK                         0x0000000f
#define COUL1_CTRL_COUL1_LP_CNT_0_0                     0x105d
#define COUL1_CTRL_COUL1_LP_CNT_0_1                     0x105e
#define COUL1_CTRL_COUL1_LP_CNT_0_2                     0x105f
#define COUL1_CTRL_COUL1_LP_CNT_1_0                     0x1060
#define COUL1_CTRL_COUL1_LP_CNT_1_1                     0x1061
#define COUL1_CTRL_COUL1_LP_CNT_1_2                     0x1062
#define COUL1_CTRL_COUL1_LP_CNT_2_0                     0x1063
#define COUL1_CTRL_COUL1_LP_CNT_2_1                     0x1064
#define COUL1_CTRL_COUL1_LP_CNT_2_2                     0x1065
#define COUL1_CTRL_COUL1_LP_CNT_3_0                     0x1066
#define COUL1_CTRL_COUL1_LP_CNT_3_1                     0x1067
#define COUL1_CTRL_COUL1_LP_CNT_3_2                     0x1068
#define COUL1_CTRL_COUL1_LP_CNT_4_0                     0x1069
#define COUL1_CTRL_COUL1_LP_CNT_4_1                     0x106a
#define COUL1_CTRL_COUL1_LP_CNT_4_2                     0x106b
#define COUL1_CTRL_COUL1_LP_CNT_5_0                     0x106c
#define COUL1_CTRL_COUL1_LP_CNT_5_1                     0x106d
#define COUL1_CTRL_COUL1_LP_CNT_5_2                     0x106e
#define COUL1_CTRL_COUL1_LP_CNT_6_0                     0x106f
#define COUL1_CTRL_COUL1_LP_CNT_6_1                     0x1070
#define COUL1_CTRL_COUL1_LP_CNT_6_2                     0x1071
#define COUL1_CTRL_COUL1_LP_CNT_7_0                     0x1072
#define COUL1_CTRL_COUL1_LP_CNT_7_1                     0x1073
#define COUL1_CTRL_COUL1_LP_CNT_7_2                     0x1074
#define COUL1_CTRL_COUL1_CAL_Q_IN_0                     0x1075
#define COUL1_CTRL_COUL1_CAL_Q_IN_1                     0x1076
#define COUL1_CTRL_COUL1_CAL_Q_IN_2                     0x1077
#define COUL1_CTRL_COUL1_CAL_Q_IN_3                     0x1078
#define COUL1_CTRL_COUL1_CAL_Q_IN_4                     0x1079
#define COUL1_CTRL_COUL1_CAL_Q_OUT_0                    0x107a
#define COUL1_CTRL_COUL1_CAL_Q_OUT_1                    0x107b
#define COUL1_CTRL_COUL1_CAL_Q_OUT_2                    0x107c
#define COUL1_CTRL_COUL1_CAL_Q_OUT_3                    0x107d
#define COUL1_CTRL_COUL1_CAL_Q_OUT_4                    0x107e
#define COUL1_CTRL_COUL1_Q_IN_0                         0x107f
#define COUL1_CTRL_COUL1_Q_IN_1                         0x1080
#define COUL1_CTRL_COUL1_Q_IN_2                         0x1081
#define COUL1_CTRL_COUL1_Q_IN_3                         0x1082
#define COUL1_CTRL_COUL1_Q_IN_4                         0x1083
#define COUL1_CTRL_COUL1_Q_OUT_0                        0x1084
#define COUL1_CTRL_COUL1_Q_OUT_1                        0x1085
#define COUL1_CTRL_COUL1_Q_OUT_2                        0x1086
#define COUL1_CTRL_COUL1_Q_OUT_3                        0x1087
#define COUL1_CTRL_COUL1_Q_OUT_4                        0x1088
#define COUL1_CTRL_COUL1_Q_IN_LP_0                      0x1089
#define COUL1_CTRL_COUL1_Q_IN_LP_1                      0x108a
#define COUL1_CTRL_COUL1_Q_IN_LP_2                      0x108b
#define COUL1_CTRL_COUL1_Q_IN_LP_3                      0x108c
#define COUL1_CTRL_COUL1_Q_IN_LP_4                      0x108d
#define COUL1_CTRL_COUL1_Q_OUT_LP_0                     0x108e
#define COUL1_CTRL_COUL1_Q_OUT_LP_1                     0x108f
#define COUL1_CTRL_COUL1_Q_OUT_LP_2                     0x1090
#define COUL1_CTRL_COUL1_Q_OUT_LP_3                     0x1091
#define COUL1_CTRL_COUL1_Q_OUT_LP_4                     0x1092
#define COUL1_CTRL_SW_COUL1_CHARGE_TIME_0               0x1093
#define COUL1_CTRL_SW_COUL1_CHARGE_TIME_1               0x1094
#define COUL1_CTRL_SW_COUL1_CHARGE_TIME_2               0x1095
#define COUL1_CTRL_SW_COUL1_CHARGE_TIME_3               0x1096
#define COUL1_CTRL_SW_COUL1_DISCHARGE_TIME_0            0x1097
#define COUL1_CTRL_SW_COUL1_DISCHARGE_TIME_1            0x1098
#define COUL1_CTRL_SW_COUL1_DISCHARGE_TIME_2            0x1099
#define COUL1_CTRL_SW_COUL1_DISCHARGE_TIME_3            0x109a
#define COUL1_CTRL_SW_COUL1_EN                          0x109b
#define COUL1_CTRL_SW_COUL1_EN_SW_COUL1_EN_SHIFT                              0
#define COUL1_CTRL_SW_COUL1_EN_SW_COUL1_EN_MASK                               0x00000001
#define COUL1_CTRL_SW_COUL_ADC_EN                       0x109c
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL1_ADC_V_EN_SHIFT                     0
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL1_ADC_V_EN_MASK                      0x00000001
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL1_ADC_I_EN_SHIFT                     1
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL1_ADC_I_EN_MASK                      0x00000002
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL2_ADC_V_EN_SHIFT                     2
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL2_ADC_V_EN_MASK                      0x00000004
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL2_ADC_I_EN_SHIFT                     3
#define COUL1_CTRL_SW_COUL_ADC_EN_SW_COUL2_ADC_I_EN_MASK                      0x00000008
#define COUL1_CTRL_SW_COUL_CAL_EN                       0x109e
#define COUL1_CTRL_SW_COUL_CAL_EN_SW_COUL1_CAL_EN_SHIFT                       0
#define COUL1_CTRL_SW_COUL_CAL_EN_SW_COUL2_CAL_EN_SHIFT                       1
#define COUL1_CTRL_SW_COUL1_CAL_VLD_EN                  0x109f
#define COUL1_CTRL_SW_COUL1_CAL_VLD_EN_SW_COUL1_CAL_VLD_EN_SHIFT              0
#define COUL1_CTRL_SW_COUL1_CAL_VLD_EN_SW_COUL1_CAL_VLD_EN_MASK               0x00000003
#define COUL1_CTRL_SW_COUL1_DEBUG_EN                    0x10a0
#define COUL1_CTRL_SW_COUL1_DEBUG_EN_SW_COUL1_DEBUG_EN_SHIFT                  0
#define COUL1_CTRL_SW_COUL1_OFFSET_EN                   0x10a1
#define COUL1_CTRL_SW_COUL1_OFFSET_EN_SW_COUL1_OFFSET_EN_SHIFT                0
#define COUL1_CTRL_SW_COUL1_LP_FOLLOW_EN                0x10a2
#define COUL1_CTRL_SW_COUL1_LP_FOLLOW_EN_SW_COUL1_LP_FOLLOW_EN_SHIFT          0
#define COUL1_CTRL_SW_COUL1_LP_FOLLOW_EN_SW_COUL1_LP_FOLLOW_EN_MASK           0x00000001
#define COUL1_CTRL_SW_COUL1_LP_CNT_EN                   0x10a3
#define COUL1_CTRL_SW_COUL1_LP_CNT_EN_SW_COUL1_LP_CNT_EN_SHIFT                0
#define COUL1_CTRL_SW_COUL1_LP_CNT_EN_SW_COUL1_LP_CNT_EN_MASK                 0x00000001
#define COUL1_CTRL_SW_COUL1_CAPTURE_LP_EN               0x10a4
#define COUL1_CTRL_SW_COUL1_CAPTURE_LP_EN_SW_COUL1_CAPTURE_LP_EN_SHIFT        0
#define COUL1_CTRL_SW_COUL1_CAPTURE_LP_EN_SW_COUL1_CAPTURE_LP_EN_MASK         0x00000001
#define COUL1_CTRL_SW_COUL1_VI_RO_FIFO_EN               0x10a5
#define COUL1_CTRL_SW_COUL1_VI_RO_FIFO_EN_SW_COUL1_VI_RO_FIFO_EN_SHIFT        0
#define COUL1_CTRL_SW_COUL1_VI_RO_FIFO_EN_SW_COUL1_VI_RO_FIFO_EN_MASK         0x00000003
#define COUL1_CTRL_SW_COUL1_CAL_AVE_MODE                0x10a6
#define COUL1_CTRL_SW_COUL1_CAL_AVE_MODE_SW_COUL1_CAL_AVE_MODE_SHIFT          0
#define COUL1_CTRL_SW_COUL1_CAL_AVE_MODE_SW_COUL1_CAL_AVE_MODE_MASK           0x00000003
#define COUL1_CTRL_SW_COUL1_AVE_MODE                    0x10a7
#define COUL1_CTRL_SW_COUL1_AVE_MODE_SW_COUL1_AVE_MODE_SHIFT                  0
#define COUL1_CTRL_SW_COUL1_AVE_MODE_SW_COUL1_AVE_MODE_MASK                   0x00000003
#define COUL1_CTRL_SW_COUL1_LP_AVE_MODE                 0x10a8
#define COUL1_CTRL_SW_COUL1_LP_AVE_MODE_SW_COUL1_LP_AVE_MODE_SHIFT            0
#define COUL1_CTRL_SW_COUL1_LP_AVE_MODE_SW_COUL1_LP_AVE_MODE_MASK             0x00000003
#define COUL1_CTRL_SW_COUL1_LP_PERIOD_SEL               0x10a9
#define COUL1_CTRL_SW_COUL1_LP_PERIOD_SEL_SW_COUL1_LP_PERIOD_SEL_SHIFT        0
#define COUL1_CTRL_SW_COUL1_LP_PERIOD_SEL_SW_COUL1_LP_PERIOD_SEL_MASK         0x00000003
#define COUL1_CTRL_SW_COUL1_LP_DELAY_TIME_CFG           0x10aa
#define COUL1_CTRL_SW_COUL1_LP_DELAY_TIME_CFG_SW_COUL1_LP_DELAY_TIME_CFG_SHIFT 0
#define COUL1_CTRL_SW_COUL1_LP_DELAY_TIME_CFG_SW_COUL1_LP_DELAY_TIME_CFG_MASK  0x00000003
#define COUL1_CTRL_SW_COUL1_CIC_DEC                     0x10ab
#define COUL1_CTRL_SW_COUL1_CIC_DEC_SW_COUL1_CIC_DEC_SHIFT                    0
#define COUL1_CTRL_SW_COUL1_CIC_DEC_SW_COUL1_CIC_DEC_MASK                     0x00000003
#define COUL1_CTRL_SW_COUL1_THROW_SAMP_NUM              0x10ac
#define COUL1_CTRL_SW_COUL1_THROW_SAMP_NUM_SW_COUL1_THROW_SAMP_NUM_SHIFT      0
#define COUL1_CTRL_SW_COUL1_THROW_SAMP_NUM_SW_COUL1_THROW_SAMP_NUM_MASK       0x00000003
#define COUL1_CTRL_SW_COUL1_OFFSET_V_0                  0x10ad
#define COUL1_CTRL_SW_COUL1_OFFSET_V_1                  0x10ae
#define COUL1_CTRL_SW_COUL1_OFFSET_I_0                  0x10b0
#define COUL1_CTRL_SW_COUL1_OFFSET_I_1                  0x10b1
#define COUL1_CTRL_SW_COUL1_I_IN_OCD_TH_0               0x10b4
#define COUL1_CTRL_SW_COUL1_I_IN_OCD_TH_1               0x10b5
#define COUL1_CTRL_SW_COUL1_I_IN_OCD_TH_2               0x10b6
#define COUL1_CTRL_SW_COUL1_I_OUT_OCD_TH_0              0x10b8
#define COUL1_CTRL_SW_COUL1_I_OUT_OCD_TH_1              0x10b9
#define COUL1_CTRL_SW_COUL1_I_OUT_OCD_TH_2              0x10ba
#define COUL1_CTRL_SW_COUL1_UV_ALARM_TH_0               0x10bc
#define COUL1_CTRL_SW_COUL1_UV_ALARM_TH_1               0x10bd
#define COUL1_CTRL_SW_COUL1_UV_ALARM_TH_2               0x10be
#define COUL1_CTRL_SW_COUL1_Q_IN_CFG_0                  0x10bf
#define COUL1_CTRL_SW_COUL1_Q_IN_CFG_1                  0x10c0
#define COUL1_CTRL_SW_COUL1_Q_IN_CFG_2                  0x10c1
#define COUL1_CTRL_SW_COUL1_Q_IN_CFG_3                  0x10c2
#define COUL1_CTRL_SW_COUL1_Q_IN_CFG_4                  0x10c3
#define COUL1_CTRL_SW_COUL1_Q_OUT_CFG_0                 0x10c4
#define COUL1_CTRL_SW_COUL1_Q_OUT_CFG_1                 0x10c5
#define COUL1_CTRL_SW_COUL1_Q_OUT_CFG_2                 0x10c6
#define COUL1_CTRL_SW_COUL1_Q_OUT_CFG_3                 0x10c7
#define COUL1_CTRL_SW_COUL1_Q_OUT_CFG_4                 0x10c8
#define COUL1_CTRL_SW_COUL1_CFG                         0x10c9
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_CIC_V_CLK_BYP_SHIFT                  0
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_CIC_V_CLK_BYP_MASK                   0x00000001
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_CIC_I_CLK_BYP_SHIFT                  1
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_CIC_I_CLK_BYP_MASK                   0x00000002
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_RD_CLK_BYP_SHIFT                     2
#define COUL1_CTRL_SW_COUL1_CFG_SW_COUL1_RD_CLK_BYP_MASK                      0x00000004
#define COUL1_CTRL_SW_COUL1_LP_FORCE_EN                 0x10ca
#define COUL1_CTRL_SW_COUL1_LP_FORCE_EN_SW_COUL1_LP_FORCE_EN_SHIFT            0
#define COUL1_CTRL_SW_COUL1_LP_FORCE_EN_SW_COUL1_LP_FORCE_EN_MASK             0x00000001
#define COUL1_CTRL_SW_COUL_DATA_LOCK                    0x10cb
#define COUL1_CTRL_SW_COUL_DATA_LOCK_SW_COUL_DATA_LOCK_SHIFT                  0
#define COUL1_CTRL_SW_COUL_DATA_LOCK_SW_COUL_DATA_LOCK_MASK                   0x00000001
#define COUL1_CTRL_SW_COUL1_OFFSET_VLD_MASK             0x10cc
#define COUL1_CTRL_SW_COUL1_OFFSET_VLD_MASK_SW_COUL1_OFFSET_VLD_MASK_SHIFT    0
#define COUL1_CTRL_SW_COUL1_OFFSET_VLD_MASK_SW_COUL1_OFFSET_VLD_MASK_MASK     0x00000001
#define COUL1_CTRL_COUL1_OVERFLOW_REG                   0x10cd
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_OUT_SHIFT                    2
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_OUT_MASK                     0x00000004
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_IN_SHIFT                     3
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_IN_MASK                      0x00000008
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_CAL_OUT_SHIFT                4
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_CAL_OUT_MASK                 0x00000010
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_CAL_IN_SHIFT                 5
#define COUL1_CTRL_COUL1_OVERFLOW_REG_COUL1_OV_Q_CAL_IN_MASK                  0x00000020
#define COUL1_CTRL_COUL1_DEBUG1_REG                     0x10ce
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_ADC_PWR_CHG_SHIFT               0
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_ADC_PWR_CHG_MASK                0x00000001
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_ADC_PWR_EN_SHIFT                1
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_ADC_PWR_EN_MASK                 0x00000002
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_COUL_PWR_CHG_SHIFT              2
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_COUL_PWR_CHG_MASK               0x00000004
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_COUL_PWR_EN_SHIFT               3
#define COUL1_CTRL_COUL1_DEBUG1_REG_COULC_LDO_COUL_PWR_EN_MASK                0x00000008
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_CAL_I_EN_SHIFT                      4
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_CAL_I_EN_MASK                       0x00000010
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_CAL_V_EN_SHIFT                      5
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_CAL_V_EN_MASK                       0x00000020
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_ADC_I_EN_SHIFT                      6
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_ADC_I_EN_MASK                       0x00000040
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_ADC_V_EN_SHIFT                      7
#define COUL1_CTRL_COUL1_DEBUG1_REG_COUL1_ADC_V_EN_MASK                       0x00000080
#define COUL1_CTRL_COUL1_DEBUG2_REG                     0x10cf
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_VI_SAMP_CAPTURE_EN_SHIFT         0
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_VI_SAMP_CAPTURE_EN_MASK          0x00000001
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_END_CAPTURE_EN_SHIFT             1
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_END_CAPTURE_EN_MASK              0x00000002
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_START_CAPTURE_EN_SHIFT           2
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_LP_START_CAPTURE_EN_MASK            0x00000004
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_POFF_CAPTURE_EN_SHIFT               3
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_POFF_CAPTURE_EN_MASK                0x00000008
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_POCV_CAPTURE_EN_SHIFT               4
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_POCV_CAPTURE_EN_MASK                0x00000010
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_AUXADC_START_SHIFT                  5
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_AUXADC_START_MASK                   0x00000020
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_AUXADC_EN_SHIFT                     6
#define COUL1_CTRL_COUL1_DEBUG2_REG_COUL1_AUXADC_EN_MASK                      0x00000040
#define COUL1_CTRL_COUL1_DEBUG3_REG                     0x10d0
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_LP_POW_ON_SHIFT                     0
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_LP_POW_ON_MASK                      0x00000001
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_LP_VI_DONE_POS_SHIFT                1
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_LP_VI_DONE_POS_MASK                 0x00000002
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_CAL_DONE_POS_SHIFT                  2
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_CAL_DONE_POS_MASK                   0x00000004
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_VI_DONE_POS_SHIFT                   3
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_VI_DONE_POS_MASK                    0x00000008
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_POCV_DONE_POS_SHIFT                 4
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_POCV_DONE_POS_MASK                  0x00000010
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_WAIT_TIME_DONE_SHIFT                5
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_WAIT_TIME_DONE_MASK                 0x00000020
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_WAIT_LDO_DONE_SHIFT                 6
#define COUL1_CTRL_COUL1_DEBUG3_REG_COUL1_WAIT_LDO_DONE_MASK                  0x00000040
#define COUL1_CTRL_COUL1_DEBUG4_REG                     0x10d1
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CIC_V_CLK_EN_SHIFT                  0
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CIC_V_CLK_EN_MASK                   0x00000001
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CIC_I_CLK_EN_SHIFT                  1
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CIC_I_CLK_EN_MASK                   0x00000002
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CURR_STAT_SHIFT                     2
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_CURR_STAT_MASK                      0x0000001c
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_RD_CLK_EN_SHIFT                     5
#define COUL1_CTRL_COUL1_DEBUG4_REG_COUL1_RD_CLK_EN_MASK                      0x00000020
#define COUL1_CTRL_COUL1_TEMP_TIMEOUT_EVT               0x10d2
#define COUL1_CTRL_COUL1_TEMP_TIMEOUT_EVT_COUL1_TEMP_TIMEOUT_EVT_SHIFT        0
#define COUL1_CTRL_COUL1_OV_SUM_REG                     0x10d3
#define COUL1_CTRL_COUL1_OV_SUM_REG_COUL1_OV_SUM_I_SHIFT                      0
#define COUL1_CTRL_COUL1_OV_SUM_REG_COUL1_OV_SUM_I_MASK                       0x00000001
#define COUL1_CTRL_COUL1_OV_SUM_REG_COUL1_OV_SUM_V_SHIFT                      1
#define COUL1_CTRL_COUL1_OV_SUM_REG_COUL1_OV_SUM_V_MASK                       0x00000002
#define COUL1_CTRL_SW_COUL1_VBD_MASK                    0x10d4
#define COUL1_CTRL_SW_COUL1_VBD_MASK_SW_COUL1_VBD_MASK_SHIFT                  0
#define COUL1_CTRL_SW_COUL1_VBD_MASK_SW_COUL1_VBD_MASK_MASK                   0x00000001
#define COUL1_CTRL_COUL1_OCD2VBD_EVT                    0x10d5
#define COUL1_CTRL_COUL1_OCD2VBD_EVT_COUL1_OCD2VBD_EVT_SHIFT                  0
#define COUL1_CTRL_INT_INT_RAW                          0x1100
#define COUL1_CTRL_INT_INT_RAW_COUL1_CAL_DONE_INT_RAW_SHIFT                   0
#define COUL1_CTRL_INT_INT_RAW_COUL1_I_IN_OCD_INT_RAW_SHIFT                   1
#define COUL1_CTRL_INT_INT_RAW_COUL1_I_OUT_OCD_INT_RAW_SHIFT                  2
#define COUL1_CTRL_INT_INT_RAW_COUL1_Q_IN_OTH_INT_RAW_SHIFT                   3
#define COUL1_CTRL_INT_INT_RAW_COUL1_Q_OUT_OTH_INT_RAW_SHIFT                  4
#define COUL1_CTRL_INT_INT_RAW_COUL1_UV_ALARM_INT_RAW_SHIFT                   5
#define COUL1_CTRL_INT_INT_RAW_COUL1_QUIT_LP_INT_RAW_SHIFT                    6
#define COUL1_CTRL_INT_INT_FORCE                        0x1101
#define COUL1_CTRL_INT_INT_FORCE_COUL1_CAL_DONE_INT_RAW_SHIFT                 0
#define COUL1_CTRL_INT_INT_FORCE_COUL1_I_IN_OCD_INT_RAW_SHIFT                 1
#define COUL1_CTRL_INT_INT_FORCE_COUL1_I_OUT_OCD_INT_RAW_SHIFT                2
#define COUL1_CTRL_INT_INT_FORCE_COUL1_Q_IN_OTH_INT_RAW_SHIFT                 3
#define COUL1_CTRL_INT_INT_FORCE_COUL1_Q_OUT_OTH_INT_RAW_SHIFT                4
#define COUL1_CTRL_INT_INT_FORCE_COUL1_UV_ALARM_INT_RAW_SHIFT                 5
#define COUL1_CTRL_INT_INT_FORCE_COUL1_QUIT_LP_INT_RAW_SHIFT                  6
#define COUL1_CTRL_INT_INT_MASK                         0x1102
#define COUL1_CTRL_INT_INT_MASK_COUL1_CAL_DONE_INT_MASK_SHIFT                 0
#define COUL1_CTRL_INT_INT_MASK_COUL1_CAL_DONE_INT_MASK_MASK                  0x00000001
#define COUL1_CTRL_INT_INT_MASK_COUL1_I_IN_OCD_INT_MASK_SHIFT                 1
#define COUL1_CTRL_INT_INT_MASK_COUL1_I_IN_OCD_INT_MASK_MASK                  0x00000002
#define COUL1_CTRL_INT_INT_MASK_COUL1_I_OUT_OCD_INT_MASK_SHIFT                2
#define COUL1_CTRL_INT_INT_MASK_COUL1_I_OUT_OCD_INT_MASK_MASK                 0x00000004
#define COUL1_CTRL_INT_INT_MASK_COUL1_Q_IN_OTH_INT_MASK_SHIFT                 3
#define COUL1_CTRL_INT_INT_MASK_COUL1_Q_IN_OTH_INT_MASK_MASK                  0x00000008
#define COUL1_CTRL_INT_INT_MASK_COUL1_Q_OUT_OTH_INT_MASK_SHIFT                4
#define COUL1_CTRL_INT_INT_MASK_COUL1_Q_OUT_OTH_INT_MASK_MASK                 0x00000010
#define COUL1_CTRL_INT_INT_MASK_COUL1_UV_ALARM_INT_MASK_SHIFT                 5
#define COUL1_CTRL_INT_INT_MASK_COUL1_UV_ALARM_INT_MASK_MASK                  0x00000020
#define COUL1_CTRL_INT_INT_MASK_COUL1_QUIT_LP_INT_MASK_SHIFT                  6
#define COUL1_CTRL_INT_INT_MASK_COUL1_QUIT_LP_INT_MASK_MASK                   0x00000040
#define COUL1_CTRL_INT_INT_STATUS                       0x1103
#define COUL1_CTRL_INT_INT_STATUS_COUL1_CAL_DONE_INT_STATUS_SHIFT             0
#define COUL1_CTRL_INT_INT_STATUS_COUL1_CAL_DONE_INT_STATUS_MASK              0x00000001
#define COUL1_CTRL_INT_INT_STATUS_COUL1_I_IN_OCD_INT_STATUS_SHIFT             1
#define COUL1_CTRL_INT_INT_STATUS_COUL1_I_IN_OCD_INT_STATUS_MASK              0x00000002
#define COUL1_CTRL_INT_INT_STATUS_COUL1_I_OUT_OCD_INT_STATUS_SHIFT            2
#define COUL1_CTRL_INT_INT_STATUS_COUL1_I_OUT_OCD_INT_STATUS_MASK             0x00000004
#define COUL1_CTRL_INT_INT_STATUS_COUL1_Q_IN_OTH_INT_STATUS_SHIFT             3
#define COUL1_CTRL_INT_INT_STATUS_COUL1_Q_IN_OTH_INT_STATUS_MASK              0x00000008
#define COUL1_CTRL_INT_INT_STATUS_COUL1_Q_OUT_OTH_INT_STATUS_SHIFT            4
#define COUL1_CTRL_INT_INT_STATUS_COUL1_Q_OUT_OTH_INT_STATUS_MASK             0x00000010
#define COUL1_CTRL_INT_INT_STATUS_COUL1_UV_ALARM_INT_STATUS_SHIFT             5
#define COUL1_CTRL_INT_INT_STATUS_COUL1_UV_ALARM_INT_STATUS_MASK              0x00000020
#define COUL1_CTRL_INT_INT_STATUS_COUL1_QUIT_LP_INT_STATUS_SHIFT              6
#define COUL1_CTRL_INT_INT_STATUS_COUL1_QUIT_LP_INT_STATUS_MASK               0x00000040

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_pocv_0 :  8;
    } reg;
} coul1_ctrl_coul1_pocv_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_pocv_1 :  8;
    } reg;
} coul1_ctrl_coul1_pocv_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_pocv_2 :  8;
    } reg;
} coul1_ctrl_coul1_pocv_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_poci_0 :  8;
    } reg;
} coul1_ctrl_coul1_poci_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_poci_1 :  8;
    } reg;
} coul1_ctrl_coul1_poci_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_poci_2 :  8;
    } reg;
} coul1_ctrl_coul1_poci_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_v_0 :  8;
    } reg;
} coul1_ctrl_coul1_cal_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_v_1 :  8;
    } reg;
} coul1_ctrl_coul1_cal_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_v_2 :  8;
    } reg;
} coul1_ctrl_coul1_cal_v_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_i_0 :  8;
    } reg;
} coul1_ctrl_coul1_cal_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_i_1 :  8;
    } reg;
} coul1_ctrl_coul1_cal_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_i_2 :  8;
    } reg;
} coul1_ctrl_coul1_cal_i_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_v_0 :  8;
    } reg;
} coul1_ctrl_coul1_samp_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_v_1 :  8;
    } reg;
} coul1_ctrl_coul1_samp_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_v_2 :  8;
    } reg;
} coul1_ctrl_coul1_samp_v_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_i_0 :  8;
    } reg;
} coul1_ctrl_coul1_samp_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_i_1 :  8;
    } reg;
} coul1_ctrl_coul1_samp_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_samp_i_2 :  8;
    } reg;
} coul1_ctrl_coul1_samp_i_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_1 :  4;
        unsigned int reserved_0   :  4;
    } reg;
} coul1_ctrl_coul1_temp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_0_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_0_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_0_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_1_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_1_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_1_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_2_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_2_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_2_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_3_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_3_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_3_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_4_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_4_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_4_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_5_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_5_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_5_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_6_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_6_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_6_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_7_0 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_7_1 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_v_ro_7_2 :  8;
    } reg;
} coul1_ctrl_coul1_v_ro_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_0_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_0_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_0_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_1_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_1_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_1_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_2_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_2_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_2_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_3_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_3_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_3_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_4_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_4_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_4_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_5_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_5_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_5_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_6_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_6_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_6_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_7_0 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_7_1 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_i_ro_7_2 :  8;
    } reg;
} coul1_ctrl_coul1_i_ro_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_0_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_0_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_1_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_1_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_2_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_2_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_3_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_3_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_4_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_4_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_5_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_5_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_6_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_6_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_7_0 :  8;
    } reg;
} coul1_ctrl_coul1_temp_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_7_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul1_ctrl_coul1_temp_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_0_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_0_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_0_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_1_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_1_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_1_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_2_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_2_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_2_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_3_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_3_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_3_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_4_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_4_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_4_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_5_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_5_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_5_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_6_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_6_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_6_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_7_0 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_7_1 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_cnt_7_2 :  8;
    } reg;
} coul1_ctrl_coul1_lp_cnt_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_in_0 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_in_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_in_1 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_in_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_in_2 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_in_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_in_3 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_in_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_in_4 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_in_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_out_0 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_out_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_out_1 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_out_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_out_2 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_out_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_out_3 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_out_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_q_out_4 :  8;
    } reg;
} coul1_ctrl_coul1_cal_q_out_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_0 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_1 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_2 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_3 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_4 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_0 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_1 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_2 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_3 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_4 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_lp_0 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_lp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_lp_1 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_lp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_lp_2 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_lp_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_lp_3 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_lp_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_in_lp_4 :  8;
    } reg;
} coul1_ctrl_coul1_q_in_lp_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_lp_0 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_lp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_lp_1 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_lp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_lp_2 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_lp_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_lp_3 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_lp_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_q_out_lp_4 :  8;
    } reg;
} coul1_ctrl_coul1_q_out_lp_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_charge_time_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_charge_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_charge_time_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_charge_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_charge_time_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_charge_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_charge_time_3 :  8;
    } reg;
} coul1_ctrl_sw_coul1_charge_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_discharge_time_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_discharge_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_discharge_time_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_discharge_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_discharge_time_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_discharge_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_discharge_time_3 :  8;
    } reg;
} coul1_ctrl_sw_coul1_discharge_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_en :  1;
        unsigned int reserved_0  :  7;
    } reg;
} coul1_ctrl_sw_coul1_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_adc_v_en :  1;
        unsigned int sw_coul1_adc_i_en :  1;
        unsigned int sw_coul2_adc_v_en :  1;
        unsigned int sw_coul2_adc_i_en :  1;
        unsigned int reserved_0        :  4;
    } reg;
} coul1_ctrl_sw_coul_adc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_cal_en :  1;
        unsigned int sw_coul2_cal_en :  1;
        unsigned int reserved_0      :  6;
    } reg;
} coul1_ctrl_sw_coul_cal_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_cal_vld_en :  2;
        unsigned int reserved_0          :  6;
    } reg;
} coul1_ctrl_sw_coul1_cal_vld_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_debug_en :  2;
        unsigned int reserved_0        :  6;
    } reg;
} coul1_ctrl_sw_coul1_debug_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_en :  1;
        unsigned int reserved_0         :  7;
    } reg;
} coul1_ctrl_sw_coul1_offset_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_follow_en :  1;
        unsigned int reserved_0            :  7;
    } reg;
} coul1_ctrl_sw_coul1_lp_follow_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_cnt_en :  1;
        unsigned int reserved_0         :  7;
    } reg;
} coul1_ctrl_sw_coul1_lp_cnt_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_capture_lp_en :  1;
        unsigned int reserved_0             :  7;
    } reg;
} coul1_ctrl_sw_coul1_capture_lp_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_vi_ro_fifo_en :  2;
        unsigned int reserved_0             :  6;
    } reg;
} coul1_ctrl_sw_coul1_vi_ro_fifo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_cal_ave_mode :  2;
        unsigned int reserved_0            :  6;
    } reg;
} coul1_ctrl_sw_coul1_cal_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_ave_mode :  2;
        unsigned int reserved_0        :  6;
    } reg;
} coul1_ctrl_sw_coul1_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_ave_mode :  2;
        unsigned int reserved_0           :  6;
    } reg;
} coul1_ctrl_sw_coul1_lp_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_period_sel :  2;
        unsigned int reserved_0             :  6;
    } reg;
} coul1_ctrl_sw_coul1_lp_period_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_delay_time_cfg :  2;
        unsigned int reserved_0                 :  6;
    } reg;
} coul1_ctrl_sw_coul1_lp_delay_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_cic_dec :  2;
        unsigned int reserved_0       :  6;
    } reg;
} coul1_ctrl_sw_coul1_cic_dec_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_throw_samp_num :  2;
        unsigned int reserved_0              :  6;
    } reg;
} coul1_ctrl_sw_coul1_throw_samp_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_v_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_offset_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_v_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_offset_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_i_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_offset_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_i_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_offset_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_in_ocd_th_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_in_ocd_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_in_ocd_th_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_in_ocd_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_in_ocd_th_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_in_ocd_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_out_ocd_th_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_out_ocd_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_out_ocd_th_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_out_ocd_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_i_out_ocd_th_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_i_out_ocd_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_uv_alarm_th_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_uv_alarm_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_uv_alarm_th_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_uv_alarm_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_uv_alarm_th_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_uv_alarm_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_in_cfg_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_in_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_in_cfg_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_in_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_in_cfg_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_in_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_in_cfg_3 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_in_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_in_cfg_4 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_in_cfg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_out_cfg_0 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_out_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_out_cfg_1 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_out_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_out_cfg_2 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_out_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_out_cfg_3 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_out_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_q_out_cfg_4 :  8;
    } reg;
} coul1_ctrl_sw_coul1_q_out_cfg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_cic_v_clk_byp :  1;
        unsigned int sw_coul1_cic_i_clk_byp :  1;
        unsigned int sw_coul1_rd_clk_byp    :  1;
        unsigned int reserved_0             :  5;
    } reg;
} coul1_ctrl_sw_coul1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_lp_force_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} coul1_ctrl_sw_coul1_lp_force_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul_data_lock :  1;
        unsigned int reserved_0        :  7;
    } reg;
} coul1_ctrl_sw_coul_data_lock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_offset_vld_mask :  1;
        unsigned int reserved_0               :  7;
    } reg;
} coul1_ctrl_sw_coul1_offset_vld_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  2;
        unsigned int coul1_ov_q_out     :  1;
        unsigned int coul1_ov_q_in      :  1;
        unsigned int coul1_ov_q_cal_out :  1;
        unsigned int coul1_ov_q_cal_in  :  1;
        unsigned int reserved_1         :  2;
    } reg;
} coul1_ctrl_coul1_overflow_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coulc_ldo_adc_pwr_chg  :  1;
        unsigned int coulc_ldo_adc_pwr_en   :  1;
        unsigned int coulc_ldo_coul_pwr_chg :  1;
        unsigned int coulc_ldo_coul_pwr_en  :  1;
        unsigned int coul1_cal_i_en         :  1;
        unsigned int coul1_cal_v_en         :  1;
        unsigned int coul1_adc_i_en         :  1;
        unsigned int coul1_adc_v_en         :  1;
    } reg;
} coul1_ctrl_coul1_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_vi_samp_capture_en :  1;
        unsigned int coul1_lp_end_capture_en     :  1;
        unsigned int coul1_lp_start_capture_en   :  1;
        unsigned int coul1_poff_capture_en       :  1;
        unsigned int coul1_pocv_capture_en       :  1;
        unsigned int coul1_auxadc_start          :  1;
        unsigned int coul1_auxadc_en             :  1;
        unsigned int reserved_0                  :  1;
    } reg;
} coul1_ctrl_coul1_debug2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_lp_pow_on      :  1;
        unsigned int coul1_lp_vi_done_pos :  1;
        unsigned int coul1_cal_done_pos   :  1;
        unsigned int coul1_vi_done_pos    :  1;
        unsigned int coul1_pocv_done_pos  :  1;
        unsigned int coul1_wait_time_done :  1;
        unsigned int coul1_wait_ldo_done  :  1;
        unsigned int reserved_0           :  1;
    } reg;
} coul1_ctrl_coul1_debug3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cic_v_clk_en :  1;
        unsigned int coul1_cic_i_clk_en :  1;
        unsigned int coul1_curr_stat    :  3;
        unsigned int coul1_rd_clk_en    :  1;
        unsigned int reserved_0         :  2;
    } reg;
} coul1_ctrl_coul1_debug4_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_temp_timeout_evt :  1;
        unsigned int reserved_0             :  7;
    } reg;
} coul1_ctrl_coul1_temp_timeout_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_ov_sum_i :  1;
        unsigned int coul1_ov_sum_v :  1;
        unsigned int reserved_0     :  6;
    } reg;
} coul1_ctrl_coul1_ov_sum_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul1_vbd_mask :  1;
        unsigned int reserved_0        :  7;
    } reg;
} coul1_ctrl_sw_coul1_vbd_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_ocd2vbd_evt :  1;
        unsigned int reserved_0        :  7;
    } reg;
} coul1_ctrl_coul1_ocd2vbd_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_done_int_raw  :  1;
        unsigned int coul1_i_in_ocd_int_raw  :  1;
        unsigned int coul1_i_out_ocd_int_raw :  1;
        unsigned int coul1_q_in_oth_int_raw  :  1;
        unsigned int coul1_q_out_oth_int_raw :  1;
        unsigned int coul1_uv_alarm_int_raw  :  1;
        unsigned int coul1_quit_lp_int_raw   :  1;
        unsigned int reserved_0              :  1;
    } reg;
} coul1_ctrl_int_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_done_int_raw  :  1;
        unsigned int coul1_i_in_ocd_int_raw  :  1;
        unsigned int coul1_i_out_ocd_int_raw :  1;
        unsigned int coul1_q_in_oth_int_raw  :  1;
        unsigned int coul1_q_out_oth_int_raw :  1;
        unsigned int coul1_uv_alarm_int_raw  :  1;
        unsigned int coul1_quit_lp_int_raw   :  1;
        unsigned int reserved_0              :  1;
    } reg;
} coul1_ctrl_int_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_done_int_mask  :  1;
        unsigned int coul1_i_in_ocd_int_mask  :  1;
        unsigned int coul1_i_out_ocd_int_mask :  1;
        unsigned int coul1_q_in_oth_int_mask  :  1;
        unsigned int coul1_q_out_oth_int_mask :  1;
        unsigned int coul1_uv_alarm_int_mask  :  1;
        unsigned int coul1_quit_lp_int_mask   :  1;
        unsigned int reserved_0               :  1;
    } reg;
} coul1_ctrl_int_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul1_cal_done_int_status  :  1;
        unsigned int coul1_i_in_ocd_int_status  :  1;
        unsigned int coul1_i_out_ocd_int_status :  1;
        unsigned int coul1_q_in_oth_int_status  :  1;
        unsigned int coul1_q_out_oth_int_status :  1;
        unsigned int coul1_uv_alarm_int_status  :  1;
        unsigned int coul1_quit_lp_int_status   :  1;
        unsigned int reserved_0                 :  1;
    } reg;
} coul1_ctrl_int_int_status_t;

#endif
