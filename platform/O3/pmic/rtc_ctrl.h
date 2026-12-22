/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for rtc_ctrl
 *
 */

#ifndef __RTC_CTRL_REGIF_H__
#define __RTC_CTRL_REGIF_H__

#define RTC_CTRL_RTC_POCV_T_0                        0x0200
#define RTC_CTRL_RTC_POCV_T_1                        0x0201
#define RTC_CTRL_RTC_POCV_T_2                        0x0202
#define RTC_CTRL_RTC_POCV_T_3                        0x0203
#define RTC_CTRL_RTC_POFF_T_0                        0x0204
#define RTC_CTRL_RTC_POFF_T_1                        0x0205
#define RTC_CTRL_RTC_POFF_T_2                        0x0206
#define RTC_CTRL_RTC_POFF_T_3                        0x0207
#define RTC_CTRL_RTC_COUL_LP_START_T_0               0x0208
#define RTC_CTRL_RTC_COUL_LP_START_T_1               0x0209
#define RTC_CTRL_RTC_COUL_LP_START_T_2               0x020a
#define RTC_CTRL_RTC_COUL_LP_START_T_3               0x020b
#define RTC_CTRL_RTC_COUL_LP_END_T_0                 0x020c
#define RTC_CTRL_RTC_COUL_LP_END_T_1                 0x020d
#define RTC_CTRL_RTC_COUL_LP_END_T_2                 0x020e
#define RTC_CTRL_RTC_COUL_LP_END_T_3                 0x020f
#define RTC_CTRL_RTC_COUL_LP_VI_T0_0                 0x0210
#define RTC_CTRL_RTC_COUL_LP_VI_T0_1                 0x0211
#define RTC_CTRL_RTC_COUL_LP_VI_T0_2                 0x0212
#define RTC_CTRL_RTC_COUL_LP_VI_T1_0                 0x0213
#define RTC_CTRL_RTC_COUL_LP_VI_T1_1                 0x0214
#define RTC_CTRL_RTC_COUL_LP_VI_T1_2                 0x0215
#define RTC_CTRL_RTC_COUL_LP_VI_T2_0                 0x0216
#define RTC_CTRL_RTC_COUL_LP_VI_T2_1                 0x0217
#define RTC_CTRL_RTC_COUL_LP_VI_T2_2                 0x0218
#define RTC_CTRL_RTC_COUL_LP_VI_T3_0                 0x0219
#define RTC_CTRL_RTC_COUL_LP_VI_T3_1                 0x021a
#define RTC_CTRL_RTC_COUL_LP_VI_T3_2                 0x021b
#define RTC_CTRL_RTC_COUL_LP_VI_T4_0                 0x021c
#define RTC_CTRL_RTC_COUL_LP_VI_T4_1                 0x021d
#define RTC_CTRL_RTC_COUL_LP_VI_T4_2                 0x021e
#define RTC_CTRL_RTC_COUL_LP_VI_T5_0                 0x021f
#define RTC_CTRL_RTC_COUL_LP_VI_T5_1                 0x0220
#define RTC_CTRL_RTC_COUL_LP_VI_T5_2                 0x0221
#define RTC_CTRL_RTC_COUL_LP_VI_T6_0                 0x0222
#define RTC_CTRL_RTC_COUL_LP_VI_T6_1                 0x0223
#define RTC_CTRL_RTC_COUL_LP_VI_T6_2                 0x0224
#define RTC_CTRL_RTC_COUL_LP_VI_T7_0                 0x0225
#define RTC_CTRL_RTC_COUL_LP_VI_T7_1                 0x0226
#define RTC_CTRL_RTC_COUL_LP_VI_T7_2                 0x0227
#define RTC_CTRL_RTC_TIME_0                          0x0228
#define RTC_CTRL_RTC_TIME_1                          0x0229
#define RTC_CTRL_RTC_TIME_2                          0x022a
#define RTC_CTRL_RTC_TIME_3                          0x022b
#define RTC_CTRL_SW_CAL_PERIOD_CFG                   0x022d
#define RTC_CTRL_SW_CAL_PERIOD_CFG_SW_CAL_PERIOD_CFG_SHIFT                    0
#define RTC_CTRL_SW_CAL_PERIOD_CFG_SW_CAL_PERIOD_CFG_MASK                     0x00000003
#define RTC_CTRL_SW_ALARM_CFG1_EN                    0x022e
#define RTC_CTRL_SW_ALARM_CFG1_EN_SW_ALARM_CFG1_EN_SHIFT                      0
#define RTC_CTRL_SW_ALARM_CFG1_EN_SW_ALARM_CFG1_EN_MASK                       0x00000001
#define RTC_CTRL_SW_ALARM_CFG2_EN                    0x022f
#define RTC_CTRL_SW_ALARM_CFG2_EN_SW_ALARM_CFG2_EN_SHIFT                      0
#define RTC_CTRL_SW_ALARM_CFG2_EN_SW_ALARM_CFG2_EN_MASK                       0x00000001
#define RTC_CTRL_SW_RELOAD_RTC_EN                    0x0230
#define RTC_CTRL_SW_RELOAD_RTC_EN_SW_RELOAD_RTC_EN_SHIFT                      0
#define RTC_CTRL_SW_ALARM_T_CFG1_0                   0x0231
#define RTC_CTRL_SW_ALARM_T_CFG1_1                   0x0232
#define RTC_CTRL_SW_ALARM_T_CFG1_2                   0x0233
#define RTC_CTRL_SW_ALARM_T_CFG1_3                   0x0234
#define RTC_CTRL_SW_ALARM_T_CFG2_0                   0x0235
#define RTC_CTRL_SW_ALARM_T_CFG2_1                   0x0236
#define RTC_CTRL_SW_ALARM_T_CFG2_2                   0x0237
#define RTC_CTRL_SW_ALARM_T_CFG2_3                   0x0238
#define RTC_CTRL_SW_RELOAD_RTC_CFG_0                 0x0239
#define RTC_CTRL_SW_RELOAD_RTC_CFG_1                 0x023a
#define RTC_CTRL_SW_RELOAD_RTC_CFG_2                 0x023b
#define RTC_CTRL_SW_RELOAD_RTC_CFG_3                 0x023c
#define RTC_CTRL_SW_COUL_PERIOD_CAL_EN               0x023d
#define RTC_CTRL_SW_COUL_PERIOD_CAL_EN_SW_COUL_PERIOD_CAL_EN_SHIFT            0
#define RTC_CTRL_SW_COUL_PERIOD_CAL_EN_SW_COUL_PERIOD_CAL_EN_MASK             0x00000001
#define RTC_CTRL_SW_COUL_PERIOD_CAL_CFG              0x023e
#define RTC_CTRL_SW_COUL_PERIOD_CAL_CFG_SW_COUL_PERIOD_CAL_CFG_SHIFT          0
#define RTC_CTRL_SW_COUL_PERIOD_CAL_CFG_SW_COUL_PERIOD_CAL_CFG_MASK           0x00000003
#define RTC_CTRL_RTC_ABN_EVT1                        0x023f
#define RTC_CTRL_RTC_ABN_EVT1_RTC_OSC_LOSS_EVT_SHIFT                          0
#define RTC_CTRL_RTC_ABN_EVT1_RTC_REF_OTMP_EVT_SHIFT                          1
#define RTC_CTRL_RTC_ABN_EVT1_RTC_BUCK9_SCP_EVT_SHIFT                         2
#define RTC_CTRL_RTC_ABN_EVT1_RTC_BUCK9_OCP_EVT_SHIFT                         3
#define RTC_CTRL_RTC_ABN_EVT1_RTC_LDOPMUH_SCP_EVT_SHIFT                       4
#define RTC_CTRL_RTC_ABN_EVT1_RTC_LDOPMUH_OCP_EVT_SHIFT                       5
#define RTC_CTRL_RTC_ABN_EVT1_RTC_LDOXO_SCP_EVT_SHIFT                         6
#define RTC_CTRL_RTC_ABN_EVT1_RTC_LDOXO_OCP_EVT_SHIFT                         7
#define RTC_CTRL_RTC_ABN_EVT2                        0x0240
#define RTC_CTRL_RTC_ABN_EVT2_RTC_SYS_OVP_EVT_SHIFT                           0
#define RTC_CTRL_RTC_ABN_EVT2_RTC_SYS_UVP_ABS_EVT_SHIFT                       1
#define RTC_CTRL_RTC_ABN_EVT2_RTC_SYS_UVP_DEB_EVT_SHIFT                       2
#define RTC_CTRL_RTC_ABN_EVT2_RTC_LDOPMU_SCP_EVT_SHIFT                        3
#define RTC_CTRL_RTC_ABN_EVT2_RTC_POFF_CAL_FAIL_EVT_SHIFT                     4
#define RTC_CTRL_RTC_ABN_EVT2_RTC_BUCK1_SCP_EVT_SHIFT                         5
#define RTC_CTRL_RTC_ABN_EVT2_RTC_BUCK1_OCP_EVT_SHIFT                         6
#define RTC_CTRL_RTC_ABN_EVT2_RTC_LDOADC_OCP_EVT_SHIFT                        7
#define RTC_CTRL_SW_CAL_LENGTH_CFG                   0x0241
#define RTC_CTRL_SW_CAL_LENGTH_CFG_SW_CAL_LENGTH_CFG_SHIFT                    0
#define RTC_CTRL_SW_CAL_LENGTH_CFG_SW_CAL_LENGTH_CFG_MASK                     0x00000003
#define RTC_CTRL_RTCADC_TIMEOUT_EVT                  0x0242
#define RTC_CTRL_RTCADC_TIMEOUT_EVT_RTCADC_BAT1_TIMEOUT_EVT_SHIFT             0
#define RTC_CTRL_RTCADC_TIMEOUT_EVT_RTCADC_BAT2_TIMEOUT_EVT_SHIFT             1
#define RTC_CTRL_RTCADC_TIMEOUT_EVT_OVERHEAD_BAT1_SUMTIME_OVERTHRE_EVT_SHIFT  2
#define RTC_CTRL_RTCADC_TIMEOUT_EVT_OVERHEAD_BAT2_SUMTIME_OVERTHRE_EVT_SHIFT  3
#define RTC_CTRL_BAT_CLR                             0x0243
#define RTC_CTRL_BAT_CLR_SW_BAT1_SUMTIME_CLR_SHIFT                            0
#define RTC_CTRL_BAT_CLR_SW_BAT2_SUMTIME_CLR_SHIFT                            1
#define RTC_CTRL_BAT_CLR_SW_BAT1_DATAMAX_CLR_SHIFT                            2
#define RTC_CTRL_BAT_CLR_SW_BAT2_DATAMAX_CLR_SHIFT                            3
#define RTC_CTRL_SW_RTC_CNT_EN                       0x0244
#define RTC_CTRL_SW_RTC_CNT_EN_SW_RTC_CNT_EN_SHIFT                            0
#define RTC_CTRL_SW_RTC_CNT_EN_SW_RTC_CNT_EN_MASK                             0x00000001
#define RTC_CTRL_RTC_DEBUG1_REG                      0x0245
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_SE_CLK_1HZ_EN_SHIFT                       0
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_SE_CLK_1HZ_EN_MASK                        0x00000001
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CLK_1HZ_EN_SHIFT                          1
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CLK_1HZ_EN_MASK                           0x00000002
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_OSC_LOSS_SHIFT                            2
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_OSC_LOSS_MASK                             0x00000004
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CLK_19M2_OPEN_SHIFT                       3
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CLK_19M2_OPEN_MASK                        0x00000008
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_FDIV_UPDATE_SHIFT                         4
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_FDIV_UPDATE_MASK                          0x00000010
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_CNT_DONE_SHIFT                        5
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_CNT_DONE_MASK                         0x00000020
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_LEN_19M2_FLAG_SHIFT                   6
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_LEN_19M2_FLAG_MASK                    0x00000040
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_LEN_32K_FLAG_SHIFT                    7
#define RTC_CTRL_RTC_DEBUG1_REG_RTC_CAL_LEN_32K_FLAG_MASK                     0x00000080
#define RTC_CTRL_RTC_DEBUG2_REG                      0x0246
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_CAL_CURR_STAT_SHIFT                       2
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_CAL_CURR_STAT_MASK                        0x0000000c
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_TIME_PON_ALARM_SHIFT                      4
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_TIME_PON_ALARM_MASK                       0x00000010
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_LDO_XO_PON_SHIFT                          5
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_LDO_XO_PON_MASK                           0x00000020
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_LDO_XO_POFF_SHIFT                         6
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_LDO_XO_POFF_MASK                          0x00000040
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_COUL_HW_CAL_EN_SHIFT                      7
#define RTC_CTRL_RTC_DEBUG2_REG_RTC_COUL_HW_CAL_EN_MASK                       0x00000080
#define RTC_CTRL_RTC_DEBUG3_REG                      0x0247
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_EN_SHIFT                              0
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_EN_MASK                               0x00000001
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_SST_END_SHIFT                         1
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_SST_END_MASK                          0x00000002
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_RES_SW_SHIFT                          2
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_RES_SW_MASK                           0x00000004
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_THSD_EN_SHIFT                         3
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_REF_THSD_EN_MASK                          0x00000008
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_LDO_PMUH_PON_SHIFT                        4
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_LDO_PMUH_PON_MASK                         0x00000010
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_LDO_PMUH_POFF_SHIFT                       5
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_LDO_PMUH_POFF_MASK                        0x00000020
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_BUCK9_PON_SHIFT                           6
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_BUCK9_PON_MASK                            0x00000040
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_BUCK9_POFF_SHIFT                          7
#define RTC_CTRL_RTC_DEBUG3_REG_RTC_BUCK9_POFF_MASK                           0x00000080
#define RTC_CTRL_OVERHEAD_SUMTIME_THRE_0             0x0248
#define RTC_CTRL_OVERHEAD_SUMTIME_THRE_1             0x0249
#define RTC_CTRL_OVERHEAD_SUMTIME_THRE_2             0x024a
#define RTC_CTRL_RTC_DEBUG4_REG                      0x024b
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_BUCK1_PON_SHIFT                           0
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_BUCK1_PON_MASK                            0x00000001
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_BUCK1_POFF_SHIFT                          1
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_BUCK1_POFF_MASK                           0x00000002
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_LDO_ADC_PON_SHIFT                         2
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_LDO_ADC_PON_MASK                          0x00000004
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_LDO_ADC_POFF_SHIFT                        3
#define RTC_CTRL_RTC_DEBUG4_REG_RTC_LDO_ADC_POFF_MASK                         0x00000008
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_0_0          0x0250
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_0_1          0x0251
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_0_2          0x0252
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_1_0          0x0253
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_1_1          0x0254
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_1_2          0x0255
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_2_0          0x0256
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_2_1          0x0257
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_2_2          0x0258
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_3_0          0x0259
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_3_1          0x025a
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_3_2          0x025b
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_4_0          0x025c
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_4_1          0x025d
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_4_2          0x025e
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_5_0          0x025f
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_5_1          0x0260
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_5_2          0x0261
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_6_0          0x0262
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_6_1          0x0263
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_6_2          0x0264
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_7_0          0x0265
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_7_1          0x0266
#define RTC_CTRL_RTC_OVERHEAD_BAT1_TIME_7_2          0x0267
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_0_0          0x0268
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_0_1          0x0269
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_0_2          0x026a
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_1_0          0x026b
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_1_1          0x026c
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_1_2          0x026d
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_2_0          0x026e
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_2_1          0x026f
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_2_2          0x0270
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_3_0          0x0271
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_3_1          0x0272
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_3_2          0x0273
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_4_0          0x0274
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_4_1          0x0275
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_4_2          0x0276
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_5_0          0x0277
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_5_1          0x0278
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_5_2          0x0279
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_6_0          0x027a
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_6_1          0x027b
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_6_2          0x027c
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_7_0          0x027d
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_7_1          0x027e
#define RTC_CTRL_RTC_OVERHEAD_BAT2_TIME_7_2          0x027f
#define RTC_CTRL_RTC_BAT1_DATAMAX_0                  0x0280
#define RTC_CTRL_RTC_BAT1_DATAMAX_1                  0x0281
#define RTC_CTRL_RTC_BAT1_DATAMAX_1_RTC_BAT1_DATAMAX_1_SHIFT                  0
#define RTC_CTRL_RTC_BAT1_DATAMAX_1_RTC_BAT1_DATAMAX_1_MASK                   0x0000000f
#define RTC_CTRL_RTC_BAT2_DATAMAX_0                  0x0282
#define RTC_CTRL_RTC_BAT2_DATAMAX_1                  0x0283
#define RTC_CTRL_RTC_BAT2_DATAMAX_1_RTC_BAT2_DATAMAX_1_SHIFT                  0
#define RTC_CTRL_RTC_BAT2_DATAMAX_1_RTC_BAT2_DATAMAX_1_MASK                   0x0000000f
#define RTC_CTRL_RTC_OVERHEAD_BAT1_SUMTIME_0         0x0284
#define RTC_CTRL_RTC_OVERHEAD_BAT1_SUMTIME_1         0x0285
#define RTC_CTRL_RTC_OVERHEAD_BAT1_SUMTIME_2         0x0286
#define RTC_CTRL_RTC_OVERHEAD_BAT2_SUMTIME_0         0x0287
#define RTC_CTRL_RTC_OVERHEAD_BAT2_SUMTIME_1         0x0288
#define RTC_CTRL_RTC_OVERHEAD_BAT2_SUMTIME_2         0x0289
#define RTC_CTRL_RTC_TEMP_THRE_DATA0                 0x028a
#define RTC_CTRL_RTC_TEMP_THRE_DATA1                 0x028b
#define RTC_CTRL_RTC_TEMP_THRE_DATA1_RTC_TEMP_THRE_DATA1_SHIFT                0
#define RTC_CTRL_RTC_TEMP_THRE_DATA1_RTC_TEMP_THRE_DATA1_MASK                 0x0000000f
#define RTC_CTRL_RTC_BAT_NUM                         0x028c
#define RTC_CTRL_RTC_BAT_NUM_RTC_BAT_NUM_SHIFT                                0
#define RTC_CTRL_RTC_BAT_NUM_RTC_BAT_NUM_MASK                                 0x00000001
#define RTC_CTRL_RTC_INT_INT_RAW                     0x0300
#define RTC_CTRL_RTC_INT_INT_RAW_RTC_ALARM_INT_RAW_SHIFT                      0
#define RTC_CTRL_RTC_INT_INT_FORCE                   0x0301
#define RTC_CTRL_RTC_INT_INT_FORCE_RTC_ALARM_INT_RAW_SHIFT                    0
#define RTC_CTRL_RTC_INT_INT_MASK                    0x0302
#define RTC_CTRL_RTC_INT_INT_MASK_RTC_ALARM_INT_MASK_SHIFT                    0
#define RTC_CTRL_RTC_INT_INT_MASK_RTC_ALARM_INT_MASK_MASK                     0x00000001
#define RTC_CTRL_RTC_INT_INT_STATUS                  0x0303
#define RTC_CTRL_RTC_INT_INT_STATUS_RTC_ALARM_INT_STATUS_SHIFT                0
#define RTC_CTRL_RTC_INT_INT_STATUS_RTC_ALARM_INT_STATUS_MASK                 0x00000001
#define RTC_CTRL_SW_RELOAD_RTC_SE_EN                 0x2200
#define RTC_CTRL_SW_RELOAD_RTC_SE_EN_SW_RELOAD_RTC_SE_EN_SHIFT                0
#define RTC_CTRL_SW_RELOAD_RTC_SE_CFG_0              0x2201
#define RTC_CTRL_SW_RELOAD_RTC_SE_CFG_1              0x2202
#define RTC_CTRL_SW_RELOAD_RTC_SE_CFG_2              0x2203
#define RTC_CTRL_SW_RELOAD_RTC_SE_CFG_3              0x2204
#define RTC_CTRL_RTC_SE_TIME_0                       0x2205
#define RTC_CTRL_RTC_SE_TIME_1                       0x2206
#define RTC_CTRL_RTC_SE_TIME_2                       0x2207
#define RTC_CTRL_RTC_SE_TIME_3                       0x2208
#define RTC_CTRL_SW_RTC_SE_EN_CFG                    0x2209
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_RTC_SE_CNT_EN_SHIFT                      0
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_RTC_SE_CNT_EN_MASK                       0x00000001
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_RTC_POFF_CAL_EN_SHIFT                    1
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_RTC_POFF_CAL_EN_MASK                     0x00000002
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_GT_CLK_RTC_CNT_G_BYPASS_SHIFT            2
#define RTC_CTRL_SW_RTC_SE_EN_CFG_SW_GT_CLK_RTC_CNT_G_BYPASS_MASK             0x00000004
#define RTC_CTRL_SW_RTC_POFF_SAMPLE_EN               0x220a
#define RTC_CTRL_SW_RTC_POFF_SAMPLE_EN_SW_RTC_POFF_SAMPLE_EN_SHIFT            0
#define RTC_CTRL_SW_RTC_POFF_SAMPLE_EN_SW_RTC_POFF_SAMPLE_EN_MASK             0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_pocv_t_0 :  8;
    } reg;
} rtc_ctrl_rtc_pocv_t_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_pocv_t_1 :  8;
    } reg;
} rtc_ctrl_rtc_pocv_t_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_pocv_t_2 :  8;
    } reg;
} rtc_ctrl_rtc_pocv_t_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_pocv_t_3 :  8;
    } reg;
} rtc_ctrl_rtc_pocv_t_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_poff_t_0 :  8;
    } reg;
} rtc_ctrl_rtc_poff_t_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_poff_t_1 :  8;
    } reg;
} rtc_ctrl_rtc_poff_t_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_poff_t_2 :  8;
    } reg;
} rtc_ctrl_rtc_poff_t_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_poff_t_3 :  8;
    } reg;
} rtc_ctrl_rtc_poff_t_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_start_t_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_start_t_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_start_t_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_start_t_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_start_t_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_start_t_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_start_t_3 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_start_t_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_end_t_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_end_t_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_end_t_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_end_t_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_end_t_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_end_t_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_end_t_3 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_end_t_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t0_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t0_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t0_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t1_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t1_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t1_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t2_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t2_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t2_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t3_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t3_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t3_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t4_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t4_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t4_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t5_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t5_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t5_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t6_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t6_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t6_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t7_0 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t7_1 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_coul_lp_vi_t7_2 :  8;
    } reg;
} rtc_ctrl_rtc_coul_lp_vi_t7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_time_0 :  8;
    } reg;
} rtc_ctrl_rtc_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_time_1 :  8;
    } reg;
} rtc_ctrl_rtc_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_time_2 :  8;
    } reg;
} rtc_ctrl_rtc_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_time_3 :  8;
    } reg;
} rtc_ctrl_rtc_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_cal_period_cfg :  2;
        unsigned int reserved_0        :  6;
    } reg;
} rtc_ctrl_sw_cal_period_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_cfg1_en :  1;
        unsigned int reserved_0       :  7;
    } reg;
} rtc_ctrl_sw_alarm_cfg1_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_cfg2_en :  1;
        unsigned int reserved_0       :  7;
    } reg;
} rtc_ctrl_sw_alarm_cfg2_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_en :  1;
        unsigned int reserved_0       :  7;
    } reg;
} rtc_ctrl_sw_reload_rtc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg1_0 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg1_1 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg1_2 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg1_3 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg1_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg2_0 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg2_1 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg2_2 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_alarm_t_cfg2_3 :  8;
    } reg;
} rtc_ctrl_sw_alarm_t_cfg2_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_cfg_0 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_cfg_1 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_cfg_2 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_cfg_3 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul_period_cal_en :  1;
        unsigned int reserved_0            :  7;
    } reg;
} rtc_ctrl_sw_coul_period_cal_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul_period_cal_cfg :  2;
        unsigned int reserved_0             :  6;
    } reg;
} rtc_ctrl_sw_coul_period_cal_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_osc_loss_evt    :  1;
        unsigned int rtc_ref_otmp_evt    :  1;
        unsigned int rtc_buck9_scp_evt   :  1;
        unsigned int rtc_buck9_ocp_evt   :  1;
        unsigned int rtc_ldopmuh_scp_evt :  1;
        unsigned int rtc_ldopmuh_ocp_evt :  1;
        unsigned int rtc_ldoxo_scp_evt   :  1;
        unsigned int rtc_ldoxo_ocp_evt   :  1;
    } reg;
} rtc_ctrl_rtc_abn_evt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_sys_ovp_evt       :  1;
        unsigned int rtc_sys_uvp_abs_evt   :  1;
        unsigned int rtc_sys_uvp_deb_evt   :  1;
        unsigned int rtc_ldopmu_scp_evt    :  1;
        unsigned int rtc_poff_cal_fail_evt :  1;
        unsigned int rtc_buck1_scp_evt     :  1;
        unsigned int rtc_buck1_ocp_evt     :  1;
        unsigned int rtc_ldoadc_ocp_evt    :  1;
    } reg;
} rtc_ctrl_rtc_abn_evt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_cal_length_cfg :  2;
        unsigned int reserved_0        :  6;
    } reg;
} rtc_ctrl_sw_cal_length_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtcadc_bat1_timeout_evt            :  1;
        unsigned int rtcadc_bat2_timeout_evt            :  1;
        unsigned int overhead_bat1_sumtime_overthre_evt :  1;
        unsigned int overhead_bat2_sumtime_overthre_evt :  1;
        unsigned int reserved_0                         :  4;
    } reg;
} rtc_ctrl_rtcadc_timeout_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_bat1_sumtime_clr :  1;
        unsigned int sw_bat2_sumtime_clr :  1;
        unsigned int sw_bat1_datamax_clr :  1;
        unsigned int sw_bat2_datamax_clr :  1;
        unsigned int reserved_0          :  4;
    } reg;
} rtc_ctrl_bat_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rtc_cnt_en :  1;
        unsigned int reserved_0    :  7;
    } reg;
} rtc_ctrl_sw_rtc_cnt_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_se_clk_1hz_en     :  1;
        unsigned int rtc_clk_1hz_en        :  1;
        unsigned int rtc_osc_loss          :  1;
        unsigned int rtc_clk_19m2_open     :  1;
        unsigned int rtc_fdiv_update       :  1;
        unsigned int rtc_cal_cnt_done      :  1;
        unsigned int rtc_cal_len_19m2_flag :  1;
        unsigned int rtc_cal_len_32k_flag  :  1;
    } reg;
} rtc_ctrl_rtc_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  2;
        unsigned int rtc_cal_curr_stat  :  2;
        unsigned int rtc_time_pon_alarm :  1;
        unsigned int rtc_ldo_xo_pon     :  1;
        unsigned int rtc_ldo_xo_poff    :  1;
        unsigned int rtc_coul_hw_cal_en :  1;
    } reg;
} rtc_ctrl_rtc_debug2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_ref_en        :  1;
        unsigned int rtc_ref_sst_end   :  1;
        unsigned int rtc_ref_res_sw    :  1;
        unsigned int rtc_ref_thsd_en   :  1;
        unsigned int rtc_ldo_pmuh_pon  :  1;
        unsigned int rtc_ldo_pmuh_poff :  1;
        unsigned int rtc_buck9_pon     :  1;
        unsigned int rtc_buck9_poff    :  1;
    } reg;
} rtc_ctrl_rtc_debug3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int overhead_sumtime_thre_0 :  8;
    } reg;
} rtc_ctrl_overhead_sumtime_thre_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int overhead_sumtime_thre_1 :  8;
    } reg;
} rtc_ctrl_overhead_sumtime_thre_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int overhead_sumtime_thre_2 :  8;
    } reg;
} rtc_ctrl_overhead_sumtime_thre_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_buck1_pon    :  1;
        unsigned int rtc_buck1_poff   :  1;
        unsigned int rtc_ldo_adc_pon  :  1;
        unsigned int rtc_ldo_adc_poff :  1;
        unsigned int reserved_0       :  4;
    } reg;
} rtc_ctrl_rtc_debug4_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_0_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_0_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_0_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_1_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_1_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_1_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_2_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_2_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_2_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_3_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_3_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_3_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_4_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_4_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_4_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_5_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_5_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_5_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_6_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_6_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_6_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_7_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_7_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_time_7_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_time_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_0_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_0_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_0_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_1_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_1_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_1_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_2_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_2_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_2_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_3_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_3_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_3_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_4_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_4_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_4_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_5_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_5_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_5_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_6_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_6_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_6_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_7_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_7_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_time_7_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_time_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_bat1_datamax_0 :  8;
    } reg;
} rtc_ctrl_rtc_bat1_datamax_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_bat1_datamax_1 :  4;
        unsigned int reserved_0         :  4;
    } reg;
} rtc_ctrl_rtc_bat1_datamax_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_bat2_datamax_0 :  8;
    } reg;
} rtc_ctrl_rtc_bat2_datamax_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_bat2_datamax_1 :  4;
        unsigned int reserved_0         :  4;
    } reg;
} rtc_ctrl_rtc_bat2_datamax_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_sumtime_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_sumtime_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_sumtime_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_sumtime_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat1_sumtime_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat1_sumtime_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_sumtime_0 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_sumtime_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_sumtime_1 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_sumtime_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_overhead_bat2_sumtime_2 :  8;
    } reg;
} rtc_ctrl_rtc_overhead_bat2_sumtime_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_temp_thre_data0 :  8;
    } reg;
} rtc_ctrl_rtc_temp_thre_data0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_temp_thre_data1 :  4;
        unsigned int reserved_0          :  4;
    } reg;
} rtc_ctrl_rtc_temp_thre_data1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_bat_num :  1;
        unsigned int reserved_0  :  7;
    } reg;
} rtc_ctrl_rtc_bat_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_alarm_int_raw :  1;
        unsigned int reserved_0        :  7;
    } reg;
} rtc_ctrl_rtc_int_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_alarm_int_raw :  1;
        unsigned int reserved_0        :  7;
    } reg;
} rtc_ctrl_rtc_int_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_alarm_int_mask :  1;
        unsigned int reserved_0         :  7;
    } reg;
} rtc_ctrl_rtc_int_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_alarm_int_status :  1;
        unsigned int reserved_0           :  7;
    } reg;
} rtc_ctrl_rtc_int_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_se_en :  1;
        unsigned int reserved_0          :  7;
    } reg;
} rtc_ctrl_sw_reload_rtc_se_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_se_cfg_0 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_se_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_se_cfg_1 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_se_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_se_cfg_2 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_se_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_reload_rtc_se_cfg_3 :  8;
    } reg;
} rtc_ctrl_sw_reload_rtc_se_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_se_time_0 :  8;
    } reg;
} rtc_ctrl_rtc_se_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_se_time_1 :  8;
    } reg;
} rtc_ctrl_rtc_se_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_se_time_2 :  8;
    } reg;
} rtc_ctrl_rtc_se_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rtc_se_time_3 :  8;
    } reg;
} rtc_ctrl_rtc_se_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rtc_se_cnt_en           :  1;
        unsigned int sw_rtc_poff_cal_en         :  1;
        unsigned int sw_gt_clk_rtc_cnt_g_bypass :  1;
        unsigned int reserved_0                 :  5;
    } reg;
} rtc_ctrl_sw_rtc_se_en_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rtc_poff_sample_en :  1;
        unsigned int reserved_0            :  7;
    } reg;
} rtc_ctrl_sw_rtc_poff_sample_en_t;

#endif
