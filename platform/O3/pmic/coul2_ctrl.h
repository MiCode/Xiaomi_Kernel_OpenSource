/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for coul2_ctrl
 *
 */

#ifndef __COUL2_CTRL_REGIF_H__
#define __COUL2_CTRL_REGIF_H__

#define COUL2_CTRL_COUL2_POCV_0                         0x1200
#define COUL2_CTRL_COUL2_POCV_1                         0x1201
#define COUL2_CTRL_COUL2_POCV_2                         0x1202
#define COUL2_CTRL_COUL2_POCI_0                         0x1203
#define COUL2_CTRL_COUL2_POCI_1                         0x1204
#define COUL2_CTRL_COUL2_POCI_2                         0x1205
#define COUL2_CTRL_COUL2_CAL_V_0                        0x1206
#define COUL2_CTRL_COUL2_CAL_V_1                        0x1207
#define COUL2_CTRL_COUL2_CAL_V_2                        0x1208
#define COUL2_CTRL_COUL2_CAL_I_0                        0x1209
#define COUL2_CTRL_COUL2_CAL_I_1                        0x120a
#define COUL2_CTRL_COUL2_CAL_I_2                        0x120b
#define COUL2_CTRL_COUL2_SAMP_V_0                       0x120c
#define COUL2_CTRL_COUL2_SAMP_V_1                       0x120d
#define COUL2_CTRL_COUL2_SAMP_V_2                       0x120e
#define COUL2_CTRL_COUL2_SAMP_I_0                       0x120f
#define COUL2_CTRL_COUL2_SAMP_I_1                       0x1210
#define COUL2_CTRL_COUL2_SAMP_I_2                       0x1211
#define COUL2_CTRL_COUL2_V_RO_0                         0x1212
#define COUL2_CTRL_COUL2_V_RO_1                         0x1213
#define COUL2_CTRL_COUL2_V_RO_2                         0x1214
#define COUL2_CTRL_COUL2_I_RO_0                         0x1215
#define COUL2_CTRL_COUL2_I_RO_1                         0x1216
#define COUL2_CTRL_COUL2_I_RO_2                         0x1217
#define COUL2_CTRL_COUL2_TEMP_0                         0x1218
#define COUL2_CTRL_COUL2_TEMP_1                         0x1219
#define COUL2_CTRL_COUL2_TEMP_1_COUL2_TEMP_1_SHIFT                            0
#define COUL2_CTRL_COUL2_TEMP_1_COUL2_TEMP_1_MASK                             0x0000000f
#define COUL2_CTRL_COUL2_LP_CNT_0                       0x121a
#define COUL2_CTRL_COUL2_LP_CNT_1                       0x121b
#define COUL2_CTRL_COUL2_LP_CNT_2                       0x121c
#define COUL2_CTRL_COUL2_V_RO_0_0                       0x121d
#define COUL2_CTRL_COUL2_V_RO_0_1                       0x121e
#define COUL2_CTRL_COUL2_V_RO_0_2                       0x121f
#define COUL2_CTRL_COUL2_V_RO_1_0                       0x1220
#define COUL2_CTRL_COUL2_V_RO_1_1                       0x1221
#define COUL2_CTRL_COUL2_V_RO_1_2                       0x1222
#define COUL2_CTRL_COUL2_V_RO_2_0                       0x1223
#define COUL2_CTRL_COUL2_V_RO_2_1                       0x1224
#define COUL2_CTRL_COUL2_V_RO_2_2                       0x1225
#define COUL2_CTRL_COUL2_V_RO_3_0                       0x1226
#define COUL2_CTRL_COUL2_V_RO_3_1                       0x1227
#define COUL2_CTRL_COUL2_V_RO_3_2                       0x1228
#define COUL2_CTRL_COUL2_V_RO_4_0                       0x1229
#define COUL2_CTRL_COUL2_V_RO_4_1                       0x122a
#define COUL2_CTRL_COUL2_V_RO_4_2                       0x122b
#define COUL2_CTRL_COUL2_V_RO_5_0                       0x122c
#define COUL2_CTRL_COUL2_V_RO_5_1                       0x122d
#define COUL2_CTRL_COUL2_V_RO_5_2                       0x122e
#define COUL2_CTRL_COUL2_V_RO_6_0                       0x122f
#define COUL2_CTRL_COUL2_V_RO_6_1                       0x1230
#define COUL2_CTRL_COUL2_V_RO_6_2                       0x1231
#define COUL2_CTRL_COUL2_V_RO_7_0                       0x1232
#define COUL2_CTRL_COUL2_V_RO_7_1                       0x1233
#define COUL2_CTRL_COUL2_V_RO_7_2                       0x1234
#define COUL2_CTRL_COUL2_I_RO_0_0                       0x1235
#define COUL2_CTRL_COUL2_I_RO_0_1                       0x1236
#define COUL2_CTRL_COUL2_I_RO_0_2                       0x1237
#define COUL2_CTRL_COUL2_I_RO_1_0                       0x1238
#define COUL2_CTRL_COUL2_I_RO_1_1                       0x1239
#define COUL2_CTRL_COUL2_I_RO_1_2                       0x123a
#define COUL2_CTRL_COUL2_I_RO_2_0                       0x123b
#define COUL2_CTRL_COUL2_I_RO_2_1                       0x123c
#define COUL2_CTRL_COUL2_I_RO_2_2                       0x123d
#define COUL2_CTRL_COUL2_I_RO_3_0                       0x123e
#define COUL2_CTRL_COUL2_I_RO_3_1                       0x123f
#define COUL2_CTRL_COUL2_I_RO_3_2                       0x1240
#define COUL2_CTRL_COUL2_I_RO_4_0                       0x1241
#define COUL2_CTRL_COUL2_I_RO_4_1                       0x1242
#define COUL2_CTRL_COUL2_I_RO_4_2                       0x1243
#define COUL2_CTRL_COUL2_I_RO_5_0                       0x1244
#define COUL2_CTRL_COUL2_I_RO_5_1                       0x1245
#define COUL2_CTRL_COUL2_I_RO_5_2                       0x1246
#define COUL2_CTRL_COUL2_I_RO_6_0                       0x1247
#define COUL2_CTRL_COUL2_I_RO_6_1                       0x1248
#define COUL2_CTRL_COUL2_I_RO_6_2                       0x1249
#define COUL2_CTRL_COUL2_I_RO_7_0                       0x124a
#define COUL2_CTRL_COUL2_I_RO_7_1                       0x124b
#define COUL2_CTRL_COUL2_I_RO_7_2                       0x124c
#define COUL2_CTRL_COUL2_TEMP_0_0                       0x124d
#define COUL2_CTRL_COUL2_TEMP_0_1                       0x124e
#define COUL2_CTRL_COUL2_TEMP_0_1_COUL2_TEMP_0_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_0_1_COUL2_TEMP_0_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_1_0                       0x124f
#define COUL2_CTRL_COUL2_TEMP_1_1                       0x1250
#define COUL2_CTRL_COUL2_TEMP_1_1_COUL2_TEMP_1_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_1_1_COUL2_TEMP_1_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_2_0                       0x1251
#define COUL2_CTRL_COUL2_TEMP_2_1                       0x1252
#define COUL2_CTRL_COUL2_TEMP_2_1_COUL2_TEMP_2_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_2_1_COUL2_TEMP_2_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_3_0                       0x1253
#define COUL2_CTRL_COUL2_TEMP_3_1                       0x1254
#define COUL2_CTRL_COUL2_TEMP_3_1_COUL2_TEMP_3_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_3_1_COUL2_TEMP_3_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_4_0                       0x1255
#define COUL2_CTRL_COUL2_TEMP_4_1                       0x1256
#define COUL2_CTRL_COUL2_TEMP_4_1_COUL2_TEMP_4_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_4_1_COUL2_TEMP_4_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_5_0                       0x1257
#define COUL2_CTRL_COUL2_TEMP_5_1                       0x1258
#define COUL2_CTRL_COUL2_TEMP_5_1_COUL2_TEMP_5_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_5_1_COUL2_TEMP_5_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_6_0                       0x1259
#define COUL2_CTRL_COUL2_TEMP_6_1                       0x125a
#define COUL2_CTRL_COUL2_TEMP_6_1_COUL2_TEMP_6_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_6_1_COUL2_TEMP_6_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_TEMP_7_0                       0x125b
#define COUL2_CTRL_COUL2_TEMP_7_1                       0x125c
#define COUL2_CTRL_COUL2_TEMP_7_1_COUL2_TEMP_7_1_SHIFT                        0
#define COUL2_CTRL_COUL2_TEMP_7_1_COUL2_TEMP_7_1_MASK                         0x0000000f
#define COUL2_CTRL_COUL2_LP_CNT_0_0                     0x125d
#define COUL2_CTRL_COUL2_LP_CNT_0_1                     0x125e
#define COUL2_CTRL_COUL2_LP_CNT_0_2                     0x125f
#define COUL2_CTRL_COUL2_LP_CNT_1_0                     0x1260
#define COUL2_CTRL_COUL2_LP_CNT_1_1                     0x1261
#define COUL2_CTRL_COUL2_LP_CNT_1_2                     0x1262
#define COUL2_CTRL_COUL2_LP_CNT_2_0                     0x1263
#define COUL2_CTRL_COUL2_LP_CNT_2_1                     0x1264
#define COUL2_CTRL_COUL2_LP_CNT_2_2                     0x1265
#define COUL2_CTRL_COUL2_LP_CNT_3_0                     0x1266
#define COUL2_CTRL_COUL2_LP_CNT_3_1                     0x1267
#define COUL2_CTRL_COUL2_LP_CNT_3_2                     0x1268
#define COUL2_CTRL_COUL2_LP_CNT_4_0                     0x1269
#define COUL2_CTRL_COUL2_LP_CNT_4_1                     0x126a
#define COUL2_CTRL_COUL2_LP_CNT_4_2                     0x126b
#define COUL2_CTRL_COUL2_LP_CNT_5_0                     0x126c
#define COUL2_CTRL_COUL2_LP_CNT_5_1                     0x126d
#define COUL2_CTRL_COUL2_LP_CNT_5_2                     0x126e
#define COUL2_CTRL_COUL2_LP_CNT_6_0                     0x126f
#define COUL2_CTRL_COUL2_LP_CNT_6_1                     0x1270
#define COUL2_CTRL_COUL2_LP_CNT_6_2                     0x1271
#define COUL2_CTRL_COUL2_LP_CNT_7_0                     0x1272
#define COUL2_CTRL_COUL2_LP_CNT_7_1                     0x1273
#define COUL2_CTRL_COUL2_LP_CNT_7_2                     0x1274
#define COUL2_CTRL_COUL2_CAL_Q_IN_0                     0x1275
#define COUL2_CTRL_COUL2_CAL_Q_IN_1                     0x1276
#define COUL2_CTRL_COUL2_CAL_Q_IN_2                     0x1277
#define COUL2_CTRL_COUL2_CAL_Q_IN_3                     0x1278
#define COUL2_CTRL_COUL2_CAL_Q_IN_4                     0x1279
#define COUL2_CTRL_COUL2_CAL_Q_OUT_0                    0x127a
#define COUL2_CTRL_COUL2_CAL_Q_OUT_1                    0x127b
#define COUL2_CTRL_COUL2_CAL_Q_OUT_2                    0x127c
#define COUL2_CTRL_COUL2_CAL_Q_OUT_3                    0x127d
#define COUL2_CTRL_COUL2_CAL_Q_OUT_4                    0x127e
#define COUL2_CTRL_COUL2_Q_IN_0                         0x127f
#define COUL2_CTRL_COUL2_Q_IN_1                         0x1280
#define COUL2_CTRL_COUL2_Q_IN_2                         0x1281
#define COUL2_CTRL_COUL2_Q_IN_3                         0x1282
#define COUL2_CTRL_COUL2_Q_IN_4                         0x1283
#define COUL2_CTRL_COUL2_Q_OUT_0                        0x1284
#define COUL2_CTRL_COUL2_Q_OUT_1                        0x1285
#define COUL2_CTRL_COUL2_Q_OUT_2                        0x1286
#define COUL2_CTRL_COUL2_Q_OUT_3                        0x1287
#define COUL2_CTRL_COUL2_Q_OUT_4                        0x1288
#define COUL2_CTRL_COUL2_Q_IN_LP_0                      0x1289
#define COUL2_CTRL_COUL2_Q_IN_LP_1                      0x128a
#define COUL2_CTRL_COUL2_Q_IN_LP_2                      0x128b
#define COUL2_CTRL_COUL2_Q_IN_LP_3                      0x128c
#define COUL2_CTRL_COUL2_Q_IN_LP_4                      0x128d
#define COUL2_CTRL_COUL2_Q_OUT_LP_0                     0x128e
#define COUL2_CTRL_COUL2_Q_OUT_LP_1                     0x128f
#define COUL2_CTRL_COUL2_Q_OUT_LP_2                     0x1290
#define COUL2_CTRL_COUL2_Q_OUT_LP_3                     0x1291
#define COUL2_CTRL_COUL2_Q_OUT_LP_4                     0x1292
#define COUL2_CTRL_SW_COUL2_CHARGE_TIME_0               0x1293
#define COUL2_CTRL_SW_COUL2_CHARGE_TIME_1               0x1294
#define COUL2_CTRL_SW_COUL2_CHARGE_TIME_2               0x1295
#define COUL2_CTRL_SW_COUL2_CHARGE_TIME_3               0x1296
#define COUL2_CTRL_SW_COUL2_DISCHARGE_TIME_0            0x1297
#define COUL2_CTRL_SW_COUL2_DISCHARGE_TIME_1            0x1298
#define COUL2_CTRL_SW_COUL2_DISCHARGE_TIME_2            0x1299
#define COUL2_CTRL_SW_COUL2_DISCHARGE_TIME_3            0x129a
#define COUL2_CTRL_SW_COUL2_EN                          0x129b
#define COUL2_CTRL_SW_COUL2_EN_SW_COUL2_EN_SHIFT                              0
#define COUL2_CTRL_SW_COUL2_EN_SW_COUL2_EN_MASK                               0x00000001
#define COUL2_CTRL_SW_COUL2_CAL_VLD_EN                  0x129f
#define COUL2_CTRL_SW_COUL2_CAL_VLD_EN_SW_COUL2_CAL_VLD_EN_SHIFT              0
#define COUL2_CTRL_SW_COUL2_CAL_VLD_EN_SW_COUL2_CAL_VLD_EN_MASK               0x00000003
#define COUL2_CTRL_SW_COUL2_DEBUG_EN                    0x12a0
#define COUL2_CTRL_SW_COUL2_DEBUG_EN_SW_COUL2_DEBUG_EN_SHIFT                  0
#define COUL2_CTRL_SW_COUL2_OFFSET_EN                   0x12a1
#define COUL2_CTRL_SW_COUL2_OFFSET_EN_SW_COUL2_OFFSET_EN_SHIFT                0
#define COUL2_CTRL_SW_COUL2_LP_FOLLOW_EN                0x12a2
#define COUL2_CTRL_SW_COUL2_LP_FOLLOW_EN_SW_COUL2_LP_FOLLOW_EN_SHIFT          0
#define COUL2_CTRL_SW_COUL2_LP_FOLLOW_EN_SW_COUL2_LP_FOLLOW_EN_MASK           0x00000001
#define COUL2_CTRL_SW_COUL2_LP_CNT_EN                   0x12a3
#define COUL2_CTRL_SW_COUL2_LP_CNT_EN_SW_COUL2_LP_CNT_EN_SHIFT                0
#define COUL2_CTRL_SW_COUL2_LP_CNT_EN_SW_COUL2_LP_CNT_EN_MASK                 0x00000001
#define COUL2_CTRL_SW_COUL2_CAPTURE_LP_EN               0x12a4
#define COUL2_CTRL_SW_COUL2_CAPTURE_LP_EN_SW_COUL2_CAPTURE_LP_EN_SHIFT        0
#define COUL2_CTRL_SW_COUL2_CAPTURE_LP_EN_SW_COUL2_CAPTURE_LP_EN_MASK         0x00000001
#define COUL2_CTRL_SW_COUL2_VI_RO_FIFO_EN               0x12a5
#define COUL2_CTRL_SW_COUL2_VI_RO_FIFO_EN_SW_COUL2_VI_RO_FIFO_EN_SHIFT        0
#define COUL2_CTRL_SW_COUL2_VI_RO_FIFO_EN_SW_COUL2_VI_RO_FIFO_EN_MASK         0x00000003
#define COUL2_CTRL_SW_COUL2_CAL_AVE_MODE                0x12a6
#define COUL2_CTRL_SW_COUL2_CAL_AVE_MODE_SW_COUL2_CAL_AVE_MODE_SHIFT          0
#define COUL2_CTRL_SW_COUL2_CAL_AVE_MODE_SW_COUL2_CAL_AVE_MODE_MASK           0x00000003
#define COUL2_CTRL_SW_COUL2_AVE_MODE                    0x12a7
#define COUL2_CTRL_SW_COUL2_AVE_MODE_SW_COUL2_AVE_MODE_SHIFT                  0
#define COUL2_CTRL_SW_COUL2_AVE_MODE_SW_COUL2_AVE_MODE_MASK                   0x00000003
#define COUL2_CTRL_SW_COUL2_LP_AVE_MODE                 0x12a8
#define COUL2_CTRL_SW_COUL2_LP_AVE_MODE_SW_COUL2_LP_AVE_MODE_SHIFT            0
#define COUL2_CTRL_SW_COUL2_LP_AVE_MODE_SW_COUL2_LP_AVE_MODE_MASK             0x00000003
#define COUL2_CTRL_SW_COUL2_LP_PERIOD_SEL               0x12a9
#define COUL2_CTRL_SW_COUL2_LP_PERIOD_SEL_SW_COUL2_LP_PERIOD_SEL_SHIFT        0
#define COUL2_CTRL_SW_COUL2_LP_PERIOD_SEL_SW_COUL2_LP_PERIOD_SEL_MASK         0x00000003
#define COUL2_CTRL_SW_COUL2_LP_DELAY_TIME_CFG           0x12aa
#define COUL2_CTRL_SW_COUL2_LP_DELAY_TIME_CFG_SW_COUL2_LP_DELAY_TIME_CFG_SHIFT 0
#define COUL2_CTRL_SW_COUL2_LP_DELAY_TIME_CFG_SW_COUL2_LP_DELAY_TIME_CFG_MASK  0x00000003
#define COUL2_CTRL_SW_COUL2_CIC_DEC                     0x12ab
#define COUL2_CTRL_SW_COUL2_CIC_DEC_SW_COUL2_CIC_DEC_SHIFT                    0
#define COUL2_CTRL_SW_COUL2_CIC_DEC_SW_COUL2_CIC_DEC_MASK                     0x00000003
#define COUL2_CTRL_SW_COUL2_THROW_SAMP_NUM              0x12ac
#define COUL2_CTRL_SW_COUL2_THROW_SAMP_NUM_SW_COUL2_THROW_SAMP_NUM_SHIFT      0
#define COUL2_CTRL_SW_COUL2_THROW_SAMP_NUM_SW_COUL2_THROW_SAMP_NUM_MASK       0x00000003
#define COUL2_CTRL_SW_COUL2_OFFSET_V_0                  0x12ad
#define COUL2_CTRL_SW_COUL2_OFFSET_V_1                  0x12ae
#define COUL2_CTRL_SW_COUL2_OFFSET_I_0                  0x12b0
#define COUL2_CTRL_SW_COUL2_OFFSET_I_1                  0x12b1
#define COUL2_CTRL_SW_COUL2_I_IN_OCD_TH_0               0x12b4
#define COUL2_CTRL_SW_COUL2_I_IN_OCD_TH_1               0x12b5
#define COUL2_CTRL_SW_COUL2_I_IN_OCD_TH_2               0x12b6
#define COUL2_CTRL_SW_COUL2_I_OUT_OCD_TH_0              0x12b8
#define COUL2_CTRL_SW_COUL2_I_OUT_OCD_TH_1              0x12b9
#define COUL2_CTRL_SW_COUL2_I_OUT_OCD_TH_2              0x12ba
#define COUL2_CTRL_SW_COUL2_UV_ALARM_TH_0               0x12bc
#define COUL2_CTRL_SW_COUL2_UV_ALARM_TH_1               0x12bd
#define COUL2_CTRL_SW_COUL2_UV_ALARM_TH_2               0x12be
#define COUL2_CTRL_SW_COUL2_Q_IN_CFG_0                  0x12bf
#define COUL2_CTRL_SW_COUL2_Q_IN_CFG_1                  0x12c0
#define COUL2_CTRL_SW_COUL2_Q_IN_CFG_2                  0x12c1
#define COUL2_CTRL_SW_COUL2_Q_IN_CFG_3                  0x12c2
#define COUL2_CTRL_SW_COUL2_Q_IN_CFG_4                  0x12c3
#define COUL2_CTRL_SW_COUL2_Q_OUT_CFG_0                 0x12c4
#define COUL2_CTRL_SW_COUL2_Q_OUT_CFG_1                 0x12c5
#define COUL2_CTRL_SW_COUL2_Q_OUT_CFG_2                 0x12c6
#define COUL2_CTRL_SW_COUL2_Q_OUT_CFG_3                 0x12c7
#define COUL2_CTRL_SW_COUL2_Q_OUT_CFG_4                 0x12c8
#define COUL2_CTRL_SW_COUL2_CFG                         0x12c9
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_CIC_V_CLK_BYP_SHIFT                  0
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_CIC_V_CLK_BYP_MASK                   0x00000001
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_CIC_I_CLK_BYP_SHIFT                  1
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_CIC_I_CLK_BYP_MASK                   0x00000002
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_RD_CLK_BYP_SHIFT                     2
#define COUL2_CTRL_SW_COUL2_CFG_SW_COUL2_RD_CLK_BYP_MASK                      0x00000004
#define COUL2_CTRL_SW_COUL2_LP_FORCE_EN                 0x12ca
#define COUL2_CTRL_SW_COUL2_LP_FORCE_EN_SW_COUL2_LP_FORCE_EN_SHIFT            0
#define COUL2_CTRL_SW_COUL2_LP_FORCE_EN_SW_COUL2_LP_FORCE_EN_MASK             0x00000001
#define COUL2_CTRL_SW_COUL2_OFFSET_VLD_MASK             0x12cb
#define COUL2_CTRL_SW_COUL2_OFFSET_VLD_MASK_SW_COUL2_OFFSET_VLD_MASK_SHIFT    0
#define COUL2_CTRL_SW_COUL2_OFFSET_VLD_MASK_SW_COUL2_OFFSET_VLD_MASK_MASK     0x00000001
#define COUL2_CTRL_COUL2_OVERFLOW_REG                   0x12cc
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_OUT_SHIFT                    2
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_OUT_MASK                     0x00000004
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_IN_SHIFT                     3
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_IN_MASK                      0x00000008
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_CAL_OUT_SHIFT                4
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_CAL_OUT_MASK                 0x00000010
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_CAL_IN_SHIFT                 5
#define COUL2_CTRL_COUL2_OVERFLOW_REG_COUL2_OV_Q_CAL_IN_MASK                  0x00000020
#define COUL2_CTRL_COUL2_DEBUG1_REG                     0x12cd
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_POFF_CAPTURE_EN_SHIFT               0
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_POFF_CAPTURE_EN_MASK                0x00000001
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_POCV_CAPTURE_EN_SHIFT               1
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_POCV_CAPTURE_EN_MASK                0x00000002
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_AUXADC_START_SHIFT                  2
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_AUXADC_START_MASK                   0x00000004
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_AUXADC_EN_SHIFT                     3
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_AUXADC_EN_MASK                      0x00000008
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_CAL_I_EN_SHIFT                      4
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_CAL_I_EN_MASK                       0x00000010
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_CAL_V_EN_SHIFT                      5
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_CAL_V_EN_MASK                       0x00000020
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_ADC_I_EN_SHIFT                      6
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_ADC_I_EN_MASK                       0x00000040
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_ADC_V_EN_SHIFT                      7
#define COUL2_CTRL_COUL2_DEBUG1_REG_COUL2_ADC_V_EN_MASK                       0x00000080
#define COUL2_CTRL_COUL2_DEBUG2_REG                     0x12ce
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_POCV_DONE_POS_SHIFT                 0
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_POCV_DONE_POS_MASK                  0x00000001
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_WAIT_TIME_DONE_SHIFT                1
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_WAIT_TIME_DONE_MASK                 0x00000002
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_WAIT_LDO_DONE_SHIFT                 2
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_WAIT_LDO_DONE_MASK                  0x00000004
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_VI_SAMP_CAPTURE_EN_SHIFT         3
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_VI_SAMP_CAPTURE_EN_MASK          0x00000008
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_END_CAPTURE_EN_SHIFT             4
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_END_CAPTURE_EN_MASK              0x00000010
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_START_CAPTURE_EN_SHIFT           5
#define COUL2_CTRL_COUL2_DEBUG2_REG_COUL2_LP_START_CAPTURE_EN_MASK            0x00000020
#define COUL2_CTRL_COUL2_DEBUG3_REG                     0x12cf
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CIC_V_CLK_EN_SHIFT                  0
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CIC_V_CLK_EN_MASK                   0x00000001
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CURR_STAT_SHIFT                     1
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CURR_STAT_MASK                      0x0000000e
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_LP_POW_ON_SHIFT                     4
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_LP_POW_ON_MASK                      0x00000010
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_LP_VI_DONE_POS_SHIFT                5
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_LP_VI_DONE_POS_MASK                 0x00000020
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CAL_DONE_POS_SHIFT                  6
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_CAL_DONE_POS_MASK                   0x00000040
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_VI_DONE_POS_SHIFT                   7
#define COUL2_CTRL_COUL2_DEBUG3_REG_COUL2_VI_DONE_POS_MASK                    0x00000080
#define COUL2_CTRL_COUL2_DEBUG4_REG                     0x12d0
#define COUL2_CTRL_COUL2_DEBUG4_REG_COUL2_CIC_I_CLK_EN_SHIFT                  0
#define COUL2_CTRL_COUL2_DEBUG4_REG_COUL2_CIC_I_CLK_EN_MASK                   0x00000001
#define COUL2_CTRL_COUL2_DEBUG4_REG_COUL2_RD_CLK_EN_SHIFT                     1
#define COUL2_CTRL_COUL2_DEBUG4_REG_COUL2_RD_CLK_EN_MASK                      0x00000002
#define COUL2_CTRL_COUL2_TEMP_TIMEOUT_EVT               0x12d1
#define COUL2_CTRL_COUL2_TEMP_TIMEOUT_EVT_COUL2_TEMP_TIMEOUT_EVT_SHIFT        0
#define COUL2_CTRL_COUL2_OV_SUM_REG                     0x12d2
#define COUL2_CTRL_COUL2_OV_SUM_REG_COUL2_OV_SUM_I_SHIFT                      0
#define COUL2_CTRL_COUL2_OV_SUM_REG_COUL2_OV_SUM_I_MASK                       0x00000001
#define COUL2_CTRL_COUL2_OV_SUM_REG_COUL2_OV_SUM_V_SHIFT                      1
#define COUL2_CTRL_COUL2_OV_SUM_REG_COUL2_OV_SUM_V_MASK                       0x00000002
#define COUL2_CTRL_SW_COUL2_VBD_MASK                    0x12d3
#define COUL2_CTRL_SW_COUL2_VBD_MASK_SW_COUL2_VBD_MASK_SHIFT                  0
#define COUL2_CTRL_SW_COUL2_VBD_MASK_SW_COUL2_VBD_MASK_MASK                   0x00000001
#define COUL2_CTRL_COUL2_OCD2VBD_EVT                    0x12d4
#define COUL2_CTRL_COUL2_OCD2VBD_EVT_COUL2_OCD2VBD_EVT_SHIFT                  0
#define COUL2_CTRL_INT_INT_RAW                          0x1300
#define COUL2_CTRL_INT_INT_RAW_COUL2_CAL_DONE_INT_RAW_SHIFT                   0
#define COUL2_CTRL_INT_INT_RAW_COUL2_I_IN_OCD_INT_RAW_SHIFT                   1
#define COUL2_CTRL_INT_INT_RAW_COUL2_I_OUT_OCD_INT_RAW_SHIFT                  2
#define COUL2_CTRL_INT_INT_RAW_COUL2_Q_IN_OTH_INT_RAW_SHIFT                   3
#define COUL2_CTRL_INT_INT_RAW_COUL2_Q_OUT_OTH_INT_RAW_SHIFT                  4
#define COUL2_CTRL_INT_INT_RAW_COUL2_UV_ALARM_INT_RAW_SHIFT                   5
#define COUL2_CTRL_INT_INT_RAW_COUL2_QUIT_LP_INT_RAW_SHIFT                    6
#define COUL2_CTRL_INT_INT_FORCE                        0x1301
#define COUL2_CTRL_INT_INT_FORCE_COUL2_CAL_DONE_INT_RAW_SHIFT                 0
#define COUL2_CTRL_INT_INT_FORCE_COUL2_I_IN_OCD_INT_RAW_SHIFT                 1
#define COUL2_CTRL_INT_INT_FORCE_COUL2_I_OUT_OCD_INT_RAW_SHIFT                2
#define COUL2_CTRL_INT_INT_FORCE_COUL2_Q_IN_OTH_INT_RAW_SHIFT                 3
#define COUL2_CTRL_INT_INT_FORCE_COUL2_Q_OUT_OTH_INT_RAW_SHIFT                4
#define COUL2_CTRL_INT_INT_FORCE_COUL2_UV_ALARM_INT_RAW_SHIFT                 5
#define COUL2_CTRL_INT_INT_FORCE_COUL2_QUIT_LP_INT_RAW_SHIFT                  6
#define COUL2_CTRL_INT_INT_MASK                         0x1302
#define COUL2_CTRL_INT_INT_MASK_COUL2_CAL_DONE_INT_MASK_SHIFT                 0
#define COUL2_CTRL_INT_INT_MASK_COUL2_CAL_DONE_INT_MASK_MASK                  0x00000001
#define COUL2_CTRL_INT_INT_MASK_COUL2_I_IN_OCD_INT_MASK_SHIFT                 1
#define COUL2_CTRL_INT_INT_MASK_COUL2_I_IN_OCD_INT_MASK_MASK                  0x00000002
#define COUL2_CTRL_INT_INT_MASK_COUL2_I_OUT_OCD_INT_MASK_SHIFT                2
#define COUL2_CTRL_INT_INT_MASK_COUL2_I_OUT_OCD_INT_MASK_MASK                 0x00000004
#define COUL2_CTRL_INT_INT_MASK_COUL2_Q_IN_OTH_INT_MASK_SHIFT                 3
#define COUL2_CTRL_INT_INT_MASK_COUL2_Q_IN_OTH_INT_MASK_MASK                  0x00000008
#define COUL2_CTRL_INT_INT_MASK_COUL2_Q_OUT_OTH_INT_MASK_SHIFT                4
#define COUL2_CTRL_INT_INT_MASK_COUL2_Q_OUT_OTH_INT_MASK_MASK                 0x00000010
#define COUL2_CTRL_INT_INT_MASK_COUL2_UV_ALARM_INT_MASK_SHIFT                 5
#define COUL2_CTRL_INT_INT_MASK_COUL2_UV_ALARM_INT_MASK_MASK                  0x00000020
#define COUL2_CTRL_INT_INT_MASK_COUL2_QUIT_LP_INT_MASK_SHIFT                  6
#define COUL2_CTRL_INT_INT_MASK_COUL2_QUIT_LP_INT_MASK_MASK                   0x00000040
#define COUL2_CTRL_INT_INT_STATUS                       0x1303
#define COUL2_CTRL_INT_INT_STATUS_COUL2_CAL_DONE_INT_STATUS_SHIFT             0
#define COUL2_CTRL_INT_INT_STATUS_COUL2_CAL_DONE_INT_STATUS_MASK              0x00000001
#define COUL2_CTRL_INT_INT_STATUS_COUL2_I_IN_OCD_INT_STATUS_SHIFT             1
#define COUL2_CTRL_INT_INT_STATUS_COUL2_I_IN_OCD_INT_STATUS_MASK              0x00000002
#define COUL2_CTRL_INT_INT_STATUS_COUL2_I_OUT_OCD_INT_STATUS_SHIFT            2
#define COUL2_CTRL_INT_INT_STATUS_COUL2_I_OUT_OCD_INT_STATUS_MASK             0x00000004
#define COUL2_CTRL_INT_INT_STATUS_COUL2_Q_IN_OTH_INT_STATUS_SHIFT             3
#define COUL2_CTRL_INT_INT_STATUS_COUL2_Q_IN_OTH_INT_STATUS_MASK              0x00000008
#define COUL2_CTRL_INT_INT_STATUS_COUL2_Q_OUT_OTH_INT_STATUS_SHIFT            4
#define COUL2_CTRL_INT_INT_STATUS_COUL2_Q_OUT_OTH_INT_STATUS_MASK             0x00000010
#define COUL2_CTRL_INT_INT_STATUS_COUL2_UV_ALARM_INT_STATUS_SHIFT             5
#define COUL2_CTRL_INT_INT_STATUS_COUL2_UV_ALARM_INT_STATUS_MASK              0x00000020
#define COUL2_CTRL_INT_INT_STATUS_COUL2_QUIT_LP_INT_STATUS_SHIFT              6
#define COUL2_CTRL_INT_INT_STATUS_COUL2_QUIT_LP_INT_STATUS_MASK               0x00000040

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_pocv_0 :  8;
    } reg;
} coul2_ctrl_coul2_pocv_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_pocv_1 :  8;
    } reg;
} coul2_ctrl_coul2_pocv_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_pocv_2 :  8;
    } reg;
} coul2_ctrl_coul2_pocv_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_poci_0 :  8;
    } reg;
} coul2_ctrl_coul2_poci_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_poci_1 :  8;
    } reg;
} coul2_ctrl_coul2_poci_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_poci_2 :  8;
    } reg;
} coul2_ctrl_coul2_poci_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_v_0 :  8;
    } reg;
} coul2_ctrl_coul2_cal_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_v_1 :  8;
    } reg;
} coul2_ctrl_coul2_cal_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_v_2 :  8;
    } reg;
} coul2_ctrl_coul2_cal_v_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_i_0 :  8;
    } reg;
} coul2_ctrl_coul2_cal_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_i_1 :  8;
    } reg;
} coul2_ctrl_coul2_cal_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_i_2 :  8;
    } reg;
} coul2_ctrl_coul2_cal_i_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_v_0 :  8;
    } reg;
} coul2_ctrl_coul2_samp_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_v_1 :  8;
    } reg;
} coul2_ctrl_coul2_samp_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_v_2 :  8;
    } reg;
} coul2_ctrl_coul2_samp_v_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_i_0 :  8;
    } reg;
} coul2_ctrl_coul2_samp_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_i_1 :  8;
    } reg;
} coul2_ctrl_coul2_samp_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_samp_i_2 :  8;
    } reg;
} coul2_ctrl_coul2_samp_i_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_1 :  4;
        unsigned int reserved_0   :  4;
    } reg;
} coul2_ctrl_coul2_temp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_0_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_0_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_0_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_1_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_1_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_1_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_2_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_2_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_2_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_3_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_3_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_3_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_4_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_4_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_4_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_5_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_5_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_5_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_6_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_6_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_6_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_7_0 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_7_1 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_v_ro_7_2 :  8;
    } reg;
} coul2_ctrl_coul2_v_ro_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_0_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_0_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_0_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_1_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_1_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_1_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_2_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_2_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_2_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_3_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_3_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_3_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_4_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_4_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_4_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_5_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_5_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_5_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_6_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_6_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_6_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_7_0 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_7_1 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_i_ro_7_2 :  8;
    } reg;
} coul2_ctrl_coul2_i_ro_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_0_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_0_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_1_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_1_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_2_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_2_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_3_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_3_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_4_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_4_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_5_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_5_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_6_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_6_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_7_0 :  8;
    } reg;
} coul2_ctrl_coul2_temp_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_7_1 :  4;
        unsigned int reserved_0     :  4;
    } reg;
} coul2_ctrl_coul2_temp_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_0_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_0_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_0_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_1_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_1_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_1_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_2_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_2_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_2_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_3_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_3_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_3_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_4_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_4_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_4_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_5_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_5_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_5_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_6_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_6_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_6_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_7_0 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_7_1 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_lp_cnt_7_2 :  8;
    } reg;
} coul2_ctrl_coul2_lp_cnt_7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_in_0 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_in_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_in_1 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_in_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_in_2 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_in_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_in_3 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_in_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_in_4 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_in_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_out_0 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_out_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_out_1 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_out_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_out_2 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_out_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_out_3 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_out_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_q_out_4 :  8;
    } reg;
} coul2_ctrl_coul2_cal_q_out_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_0 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_1 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_2 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_3 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_4 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_0 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_1 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_2 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_3 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_4 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_lp_0 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_lp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_lp_1 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_lp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_lp_2 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_lp_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_lp_3 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_lp_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_in_lp_4 :  8;
    } reg;
} coul2_ctrl_coul2_q_in_lp_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_lp_0 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_lp_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_lp_1 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_lp_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_lp_2 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_lp_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_lp_3 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_lp_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_q_out_lp_4 :  8;
    } reg;
} coul2_ctrl_coul2_q_out_lp_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_charge_time_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_charge_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_charge_time_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_charge_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_charge_time_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_charge_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_charge_time_3 :  8;
    } reg;
} coul2_ctrl_sw_coul2_charge_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_discharge_time_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_discharge_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_discharge_time_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_discharge_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_discharge_time_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_discharge_time_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_discharge_time_3 :  8;
    } reg;
} coul2_ctrl_sw_coul2_discharge_time_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_en :  1;
        unsigned int reserved_0  :  7;
    } reg;
} coul2_ctrl_sw_coul2_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_cal_vld_en :  2;
        unsigned int reserved_0          :  6;
    } reg;
} coul2_ctrl_sw_coul2_cal_vld_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_debug_en :  2;
        unsigned int reserved_0        :  6;
    } reg;
} coul2_ctrl_sw_coul2_debug_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_en :  1;
        unsigned int reserved_0         :  7;
    } reg;
} coul2_ctrl_sw_coul2_offset_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_follow_en :  1;
        unsigned int reserved_0            :  7;
    } reg;
} coul2_ctrl_sw_coul2_lp_follow_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_cnt_en :  1;
        unsigned int reserved_0         :  7;
    } reg;
} coul2_ctrl_sw_coul2_lp_cnt_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_capture_lp_en :  1;
        unsigned int reserved_0             :  7;
    } reg;
} coul2_ctrl_sw_coul2_capture_lp_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_vi_ro_fifo_en :  2;
        unsigned int reserved_0             :  6;
    } reg;
} coul2_ctrl_sw_coul2_vi_ro_fifo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_cal_ave_mode :  2;
        unsigned int reserved_0            :  6;
    } reg;
} coul2_ctrl_sw_coul2_cal_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_ave_mode :  2;
        unsigned int reserved_0        :  6;
    } reg;
} coul2_ctrl_sw_coul2_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_ave_mode :  2;
        unsigned int reserved_0           :  6;
    } reg;
} coul2_ctrl_sw_coul2_lp_ave_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_period_sel :  2;
        unsigned int reserved_0             :  6;
    } reg;
} coul2_ctrl_sw_coul2_lp_period_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_delay_time_cfg :  2;
        unsigned int reserved_0                 :  6;
    } reg;
} coul2_ctrl_sw_coul2_lp_delay_time_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_cic_dec :  2;
        unsigned int reserved_0       :  6;
    } reg;
} coul2_ctrl_sw_coul2_cic_dec_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_throw_samp_num :  2;
        unsigned int reserved_0              :  6;
    } reg;
} coul2_ctrl_sw_coul2_throw_samp_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_v_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_offset_v_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_v_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_offset_v_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_i_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_offset_i_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_i_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_offset_i_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_in_ocd_th_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_in_ocd_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_in_ocd_th_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_in_ocd_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_in_ocd_th_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_in_ocd_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_out_ocd_th_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_out_ocd_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_out_ocd_th_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_out_ocd_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_i_out_ocd_th_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_i_out_ocd_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_uv_alarm_th_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_uv_alarm_th_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_uv_alarm_th_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_uv_alarm_th_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_uv_alarm_th_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_uv_alarm_th_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_in_cfg_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_in_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_in_cfg_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_in_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_in_cfg_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_in_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_in_cfg_3 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_in_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_in_cfg_4 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_in_cfg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_out_cfg_0 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_out_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_out_cfg_1 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_out_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_out_cfg_2 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_out_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_out_cfg_3 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_out_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_q_out_cfg_4 :  8;
    } reg;
} coul2_ctrl_sw_coul2_q_out_cfg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_cic_v_clk_byp :  1;
        unsigned int sw_coul2_cic_i_clk_byp :  1;
        unsigned int sw_coul2_rd_clk_byp    :  1;
        unsigned int reserved_0             :  5;
    } reg;
} coul2_ctrl_sw_coul2_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_lp_force_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} coul2_ctrl_sw_coul2_lp_force_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_offset_vld_mask :  1;
        unsigned int reserved_0               :  7;
    } reg;
} coul2_ctrl_sw_coul2_offset_vld_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  2;
        unsigned int coul2_ov_q_out     :  1;
        unsigned int coul2_ov_q_in      :  1;
        unsigned int coul2_ov_q_cal_out :  1;
        unsigned int coul2_ov_q_cal_in  :  1;
        unsigned int reserved_1         :  2;
    } reg;
} coul2_ctrl_coul2_overflow_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_poff_capture_en :  1;
        unsigned int coul2_pocv_capture_en :  1;
        unsigned int coul2_auxadc_start    :  1;
        unsigned int coul2_auxadc_en       :  1;
        unsigned int coul2_cal_i_en        :  1;
        unsigned int coul2_cal_v_en        :  1;
        unsigned int coul2_adc_i_en        :  1;
        unsigned int coul2_adc_v_en        :  1;
    } reg;
} coul2_ctrl_coul2_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_pocv_done_pos         :  1;
        unsigned int coul2_wait_time_done        :  1;
        unsigned int coul2_wait_ldo_done         :  1;
        unsigned int coul2_lp_vi_samp_capture_en :  1;
        unsigned int coul2_lp_end_capture_en     :  1;
        unsigned int coul2_lp_start_capture_en   :  1;
        unsigned int reserved_0                  :  2;
    } reg;
} coul2_ctrl_coul2_debug2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cic_v_clk_en   :  1;
        unsigned int coul2_curr_stat      :  3;
        unsigned int coul2_lp_pow_on      :  1;
        unsigned int coul2_lp_vi_done_pos :  1;
        unsigned int coul2_cal_done_pos   :  1;
        unsigned int coul2_vi_done_pos    :  1;
    } reg;
} coul2_ctrl_coul2_debug3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cic_i_clk_en :  1;
        unsigned int coul2_rd_clk_en    :  1;
        unsigned int reserved_0         :  6;
    } reg;
} coul2_ctrl_coul2_debug4_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_temp_timeout_evt :  1;
        unsigned int reserved_0             :  7;
    } reg;
} coul2_ctrl_coul2_temp_timeout_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_ov_sum_i :  1;
        unsigned int coul2_ov_sum_v :  1;
        unsigned int reserved_0     :  6;
    } reg;
} coul2_ctrl_coul2_ov_sum_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_coul2_vbd_mask :  1;
        unsigned int reserved_0        :  7;
    } reg;
} coul2_ctrl_sw_coul2_vbd_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_ocd2vbd_evt :  1;
        unsigned int reserved_0        :  7;
    } reg;
} coul2_ctrl_coul2_ocd2vbd_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_done_int_raw  :  1;
        unsigned int coul2_i_in_ocd_int_raw  :  1;
        unsigned int coul2_i_out_ocd_int_raw :  1;
        unsigned int coul2_q_in_oth_int_raw  :  1;
        unsigned int coul2_q_out_oth_int_raw :  1;
        unsigned int coul2_uv_alarm_int_raw  :  1;
        unsigned int coul2_quit_lp_int_raw   :  1;
        unsigned int reserved_0              :  1;
    } reg;
} coul2_ctrl_int_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_done_int_raw  :  1;
        unsigned int coul2_i_in_ocd_int_raw  :  1;
        unsigned int coul2_i_out_ocd_int_raw :  1;
        unsigned int coul2_q_in_oth_int_raw  :  1;
        unsigned int coul2_q_out_oth_int_raw :  1;
        unsigned int coul2_uv_alarm_int_raw  :  1;
        unsigned int coul2_quit_lp_int_raw   :  1;
        unsigned int reserved_0              :  1;
    } reg;
} coul2_ctrl_int_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_done_int_mask  :  1;
        unsigned int coul2_i_in_ocd_int_mask  :  1;
        unsigned int coul2_i_out_ocd_int_mask :  1;
        unsigned int coul2_q_in_oth_int_mask  :  1;
        unsigned int coul2_q_out_oth_int_mask :  1;
        unsigned int coul2_uv_alarm_int_mask  :  1;
        unsigned int coul2_quit_lp_int_mask   :  1;
        unsigned int reserved_0               :  1;
    } reg;
} coul2_ctrl_int_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coul2_cal_done_int_status  :  1;
        unsigned int coul2_i_in_ocd_int_status  :  1;
        unsigned int coul2_i_out_ocd_int_status :  1;
        unsigned int coul2_q_in_oth_int_status  :  1;
        unsigned int coul2_q_out_oth_int_status :  1;
        unsigned int coul2_uv_alarm_int_status  :  1;
        unsigned int coul2_quit_lp_int_status   :  1;
        unsigned int reserved_0                 :  1;
    } reg;
} coul2_ctrl_int_int_status_t;

#endif
