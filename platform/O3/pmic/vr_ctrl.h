/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for vr_ctrl
 *
 */

#ifndef __VR_CTRL_REGIF_H__
#define __VR_CTRL_REGIF_H__

#define VR_CTRL_LLDO3_PWR_REG                      0x0a00
#define VR_CTRL_LLDO3_PWR_REG_SW_LLDO3_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO3_PWR_REG_SW_LLDO3_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO3_PWR_REG_VR_LLDO3_EN_SHIFT                                  7
#define VR_CTRL_LLDO3_PWR_REG_VR_LLDO3_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO3_VSET                      0x0a01
#define VR_CTRL_VR_LLDO3_VSET_VR_LLDO3_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO3_VSET_VR_LLDO3_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO3_VSET                      0x0a02
#define VR_CTRL_SW_LLDO3_VSET_SW_LLDO3_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO3_VSET_SW_LLDO3_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO4_PWR_REG                      0x0a03
#define VR_CTRL_LLDO4_PWR_REG_SW_LLDO4_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO4_PWR_REG_SW_LLDO4_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO4_PWR_REG_VR_LLDO4_EN_SHIFT                                  7
#define VR_CTRL_LLDO4_PWR_REG_VR_LLDO4_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO4_VSET                      0x0a04
#define VR_CTRL_VR_LLDO4_VSET_VR_LLDO4_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO4_VSET_VR_LLDO4_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO4_VSET                      0x0a05
#define VR_CTRL_SW_LLDO4_VSET_SW_LLDO4_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO4_VSET_SW_LLDO4_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO5_PWR_REG                      0x0a06
#define VR_CTRL_LLDO5_PWR_REG_SW_LLDO5_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO5_PWR_REG_SW_LLDO5_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO5_PWR_REG_VR_LLDO5_EN_SHIFT                                  7
#define VR_CTRL_LLDO5_PWR_REG_VR_LLDO5_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO5_VSET                      0x0a07
#define VR_CTRL_VR_LLDO5_VSET_VR_LLDO5_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO5_VSET_VR_LLDO5_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO5_VSET                      0x0a08
#define VR_CTRL_SW_LLDO5_VSET_SW_LLDO5_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO5_VSET_SW_LLDO5_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO6_PWR_REG                      0x0a09
#define VR_CTRL_LLDO6_PWR_REG_SW_LLDO6_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO6_PWR_REG_SW_LLDO6_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO6_PWR_REG_VR_LLDO6_EN_SHIFT                                  7
#define VR_CTRL_LLDO6_PWR_REG_VR_LLDO6_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO6_VSET                      0x0a0a
#define VR_CTRL_VR_LLDO6_VSET_VR_LLDO6_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO6_VSET_VR_LLDO6_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO6_VSET                      0x0a0b
#define VR_CTRL_SW_LLDO6_VSET_SW_LLDO6_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO6_VSET_SW_LLDO6_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO9_PWR_REG                      0x0a0c
#define VR_CTRL_LLDO9_PWR_REG_SW_LLDO9_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO9_PWR_REG_SW_LLDO9_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO9_PWR_REG_VR_LLDO9_EN_SHIFT                                  7
#define VR_CTRL_LLDO9_PWR_REG_VR_LLDO9_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO9_VSET                      0x0a0d
#define VR_CTRL_VR_LLDO9_VSET_VR_LLDO9_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO9_VSET_VR_LLDO9_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO9_VSET                      0x0a0e
#define VR_CTRL_SW_LLDO9_VSET_SW_LLDO9_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO9_VSET_SW_LLDO9_VSET_MASK                                 0x0000007f
#define VR_CTRL_MLDO1_PWR_REG                      0x0a0f
#define VR_CTRL_MLDO1_PWR_REG_SW_MLDO1_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO1_PWR_REG_SW_MLDO1_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO1_PWR_REG_VR_MLDO1_EN_SHIFT                                  7
#define VR_CTRL_MLDO1_PWR_REG_VR_MLDO1_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO1_VSET                      0x0a10
#define VR_CTRL_VR_MLDO1_VSET_VR_MLDO1_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO1_VSET_VR_MLDO1_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO1_VSET                      0x0a11
#define VR_CTRL_SW_MLDO1_VSET_SW_MLDO1_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO1_VSET_SW_MLDO1_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO4_PWR_REG                      0x0a12
#define VR_CTRL_MLDO4_PWR_REG_SW_MLDO4_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO4_PWR_REG_SW_MLDO4_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO4_PWR_REG_VR_MLDO4_EN_SHIFT                                  7
#define VR_CTRL_MLDO4_PWR_REG_VR_MLDO4_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO4_VSET                      0x0a13
#define VR_CTRL_VR_MLDO4_VSET_VR_MLDO4_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO4_VSET_VR_MLDO4_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO4_VSET                      0x0a14
#define VR_CTRL_SW_MLDO4_VSET_SW_MLDO4_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO4_VSET_SW_MLDO4_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO5_PWR_REG                      0x0a15
#define VR_CTRL_MLDO5_PWR_REG_SW_MLDO5_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO5_PWR_REG_SW_MLDO5_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO5_PWR_REG_VR_MLDO5_EN_SHIFT                                  7
#define VR_CTRL_MLDO5_PWR_REG_VR_MLDO5_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO5_VSET                      0x0a16
#define VR_CTRL_VR_MLDO5_VSET_VR_MLDO5_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO5_VSET_VR_MLDO5_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO5_VSET                      0x0a17
#define VR_CTRL_SW_MLDO5_VSET_SW_MLDO5_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO5_VSET_SW_MLDO5_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO6_PWR_REG                      0x0a18
#define VR_CTRL_MLDO6_PWR_REG_SW_MLDO6_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO6_PWR_REG_SW_MLDO6_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO6_PWR_REG_VR_MLDO6_EN_SHIFT                                  7
#define VR_CTRL_MLDO6_PWR_REG_VR_MLDO6_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO6_VSET                      0x0a19
#define VR_CTRL_VR_MLDO6_VSET_VR_MLDO6_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO6_VSET_VR_MLDO6_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO6_VSET                      0x0a1a
#define VR_CTRL_SW_MLDO6_VSET_SW_MLDO6_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO6_VSET_SW_MLDO6_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO7_PWR_REG                      0x0a1b
#define VR_CTRL_MLDO7_PWR_REG_SW_MLDO7_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO7_PWR_REG_SW_MLDO7_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO7_PWR_REG_VR_MLDO7_EN_SHIFT                                  7
#define VR_CTRL_MLDO7_PWR_REG_VR_MLDO7_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO7_VSET                      0x0a1c
#define VR_CTRL_VR_MLDO7_VSET_VR_MLDO7_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO7_VSET_VR_MLDO7_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO7_VSET                      0x0a1d
#define VR_CTRL_SW_MLDO7_VSET_SW_MLDO7_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO7_VSET_SW_MLDO7_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO9_PWR_REG                      0x0a1e
#define VR_CTRL_MLDO9_PWR_REG_SW_MLDO9_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO9_PWR_REG_SW_MLDO9_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO9_PWR_REG_VR_MLDO9_EN_SHIFT                                  7
#define VR_CTRL_MLDO9_PWR_REG_VR_MLDO9_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO9_VSET                      0x0a1f
#define VR_CTRL_VR_MLDO9_VSET_VR_MLDO9_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO9_VSET_VR_MLDO9_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO9_VSET                      0x0a20
#define VR_CTRL_SW_MLDO9_VSET_SW_MLDO9_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO9_VSET_SW_MLDO9_VSET_MASK                                 0x0000003f
#define VR_CTRL_HLDO1_PWR_REG                      0x0a21
#define VR_CTRL_HLDO1_PWR_REG_SW_HLDO1_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO1_PWR_REG_SW_HLDO1_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO1_PWR_REG_VR_HLDO1_EN_SHIFT                                  7
#define VR_CTRL_HLDO1_PWR_REG_VR_HLDO1_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO1_VSET                      0x0a22
#define VR_CTRL_VR_HLDO1_VSET_VR_HLDO1_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO1_VSET_VR_HLDO1_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO1_VSET                      0x0a23
#define VR_CTRL_SW_HLDO1_VSET_SW_HLDO1_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO1_VSET_SW_HLDO1_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO2_PWR_REG                      0x0a24
#define VR_CTRL_HLDO2_PWR_REG_SW_HLDO2_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO2_PWR_REG_SW_HLDO2_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO2_PWR_REG_VR_HLDO2_EN_SHIFT                                  7
#define VR_CTRL_HLDO2_PWR_REG_VR_HLDO2_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO2_VSET                      0x0a25
#define VR_CTRL_VR_HLDO2_VSET_VR_HLDO2_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO2_VSET_VR_HLDO2_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO2_VSET                      0x0a26
#define VR_CTRL_SW_HLDO2_VSET_SW_HLDO2_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO2_VSET_SW_HLDO2_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO3_PWR_REG                      0x0a27
#define VR_CTRL_HLDO3_PWR_REG_SW_HLDO3_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO3_PWR_REG_SW_HLDO3_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO3_PWR_REG_VR_HLDO3_EN_SHIFT                                  7
#define VR_CTRL_HLDO3_PWR_REG_VR_HLDO3_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO3_VSET                      0x0a28
#define VR_CTRL_VR_HLDO3_VSET_VR_HLDO3_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO3_VSET_VR_HLDO3_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO3_VSET                      0x0a29
#define VR_CTRL_SW_HLDO3_VSET_SW_HLDO3_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO3_VSET_SW_HLDO3_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO4_PWR_REG                      0x0a2a
#define VR_CTRL_HLDO4_PWR_REG_SW_HLDO4_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO4_PWR_REG_SW_HLDO4_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO4_PWR_REG_VR_HLDO4_EN_SHIFT                                  7
#define VR_CTRL_HLDO4_PWR_REG_VR_HLDO4_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO4_VSET                      0x0a2b
#define VR_CTRL_VR_HLDO4_VSET_VR_HLDO4_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO4_VSET_VR_HLDO4_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO4_VSET                      0x0a2c
#define VR_CTRL_SW_HLDO4_VSET_SW_HLDO4_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO4_VSET_SW_HLDO4_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO5_PWR_REG                      0x0a2d
#define VR_CTRL_HLDO5_PWR_REG_SW_HLDO5_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO5_PWR_REG_SW_HLDO5_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO5_PWR_REG_VR_HLDO5_EN_SHIFT                                  7
#define VR_CTRL_HLDO5_PWR_REG_VR_HLDO5_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO5_VSET                      0x0a2e
#define VR_CTRL_VR_HLDO5_VSET_VR_HLDO5_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO5_VSET_VR_HLDO5_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO5_VSET                      0x0a2f
#define VR_CTRL_SW_HLDO5_VSET_SW_HLDO5_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO5_VSET_SW_HLDO5_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO6_PWR_REG                      0x0a30
#define VR_CTRL_HLDO6_PWR_REG_SW_HLDO6_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO6_PWR_REG_SW_HLDO6_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO6_PWR_REG_VR_HLDO6_EN_SHIFT                                  7
#define VR_CTRL_HLDO6_PWR_REG_VR_HLDO6_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO6_VSET                      0x0a31
#define VR_CTRL_VR_HLDO6_VSET_VR_HLDO6_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO6_VSET_VR_HLDO6_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO6_VSET                      0x0a32
#define VR_CTRL_SW_HLDO6_VSET_SW_HLDO6_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO6_VSET_SW_HLDO6_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO7_PWR_REG                      0x0a33
#define VR_CTRL_HLDO7_PWR_REG_SW_HLDO7_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO7_PWR_REG_SW_HLDO7_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO7_PWR_REG_VR_HLDO7_EN_SHIFT                                  7
#define VR_CTRL_HLDO7_PWR_REG_VR_HLDO7_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO7_VSET                      0x0a34
#define VR_CTRL_VR_HLDO7_VSET_VR_HLDO7_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO7_VSET_VR_HLDO7_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO7_VSET                      0x0a35
#define VR_CTRL_SW_HLDO7_VSET_SW_HLDO7_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO7_VSET_SW_HLDO7_VSET_MASK                                 0x0000001f
#define VR_CTRL_HLDO8_PWR_REG                      0x0a36
#define VR_CTRL_HLDO8_PWR_REG_SW_HLDO8_PWR_EN_SHIFT                              0
#define VR_CTRL_HLDO8_PWR_REG_SW_HLDO8_PWR_EN_MASK                               0x00000001
#define VR_CTRL_HLDO8_PWR_REG_VR_HLDO8_EN_SHIFT                                  7
#define VR_CTRL_HLDO8_PWR_REG_VR_HLDO8_EN_MASK                                   0x00000080
#define VR_CTRL_VR_HLDO8_VSET                      0x0a37
#define VR_CTRL_VR_HLDO8_VSET_VR_HLDO8_VSET_SHIFT                                0
#define VR_CTRL_VR_HLDO8_VSET_VR_HLDO8_VSET_MASK                                 0x0000001f
#define VR_CTRL_SW_HLDO8_VSET                      0x0a38
#define VR_CTRL_SW_HLDO8_VSET_SW_HLDO8_VSET_SHIFT                                0
#define VR_CTRL_SW_HLDO8_VSET_SW_HLDO8_VSET_MASK                                 0x0000001f
#define VR_CTRL_LDO_COUL_PWR_REG                   0x0a39
#define VR_CTRL_LDO_COUL_PWR_REG_SW_LDO_COUL_PWR_EN_SHIFT                        0
#define VR_CTRL_LDO_COUL_PWR_REG_SW_LDO_COUL_PWR_EN_MASK                         0x00000001
#define VR_CTRL_LDO_COUL_PWR_REG_VR_LDO_COUL_EN_SHIFT                            7
#define VR_CTRL_LDO_COUL_PWR_REG_VR_LDO_COUL_EN_MASK                             0x00000080
#define VR_CTRL_VR_LDO_COUL_VSET                   0x0a3a
#define VR_CTRL_VR_LDO_COUL_VSET_VR_LDO_COUL_VSET_SHIFT                          0
#define VR_CTRL_VR_LDO_COUL_VSET_VR_LDO_COUL_VSET_MASK                           0x00000007
#define VR_CTRL_SW_LDO_COUL_VSET                   0x0a3b
#define VR_CTRL_SW_LDO_COUL_VSET_SW_LDO_COUL_VSET_SHIFT                          0
#define VR_CTRL_SW_LDO_COUL_VSET_SW_LDO_COUL_VSET_MASK                           0x00000007
#define VR_CTRL_LDO_ADC_PWR_REG                    0x0a3c
#define VR_CTRL_LDO_ADC_PWR_REG_SW_LDO_ADC_PWR_EN_SHIFT                          0
#define VR_CTRL_LDO_ADC_PWR_REG_SW_LDO_ADC_PWR_EN_MASK                           0x00000001
#define VR_CTRL_LDO_ADC_PWR_REG_VR_LDO_ADC_EN_SHIFT                              7
#define VR_CTRL_LDO_ADC_PWR_REG_VR_LDO_ADC_EN_MASK                               0x00000080
#define VR_CTRL_VR_LDO_ADC_VSET                    0x0a3d
#define VR_CTRL_VR_LDO_ADC_VSET_VR_LDO_ADC_VSET_SHIFT                            0
#define VR_CTRL_VR_LDO_ADC_VSET_VR_LDO_ADC_VSET_MASK                             0x0000000f
#define VR_CTRL_SW_LDO_ADC_VSET                    0x0a3e
#define VR_CTRL_SW_LDO_ADC_VSET_SW_LDO_ADC_VSET_SHIFT                            0
#define VR_CTRL_SW_LDO_ADC_VSET_SW_LDO_ADC_VSET_MASK                             0x0000000f
#define VR_CTRL_VR_DEBUG_0                         0x0a3f
#define VR_CTRL_VR_DEBUG_0_VR_BUCK1_SST_END_SHIFT                                0
#define VR_CTRL_VR_DEBUG_0_VR_BUCK1_SST_END_MASK                                 0x00000001
#define VR_CTRL_VR_DEBUG_0_VR_BUCK2_SST_END_SHIFT                                1
#define VR_CTRL_VR_DEBUG_0_VR_BUCK2_SST_END_MASK                                 0x00000002
#define VR_CTRL_VR_DEBUG_0_VR_BUCK3_SST_END_SHIFT                                2
#define VR_CTRL_VR_DEBUG_0_VR_BUCK3_SST_END_MASK                                 0x00000004
#define VR_CTRL_VR_DEBUG_0_VR_BUCK4_SST_END_SHIFT                                3
#define VR_CTRL_VR_DEBUG_0_VR_BUCK4_SST_END_MASK                                 0x00000008
#define VR_CTRL_VR_DEBUG_0_VR_BUCK5_SST_END_SHIFT                                4
#define VR_CTRL_VR_DEBUG_0_VR_BUCK5_SST_END_MASK                                 0x00000010
#define VR_CTRL_VR_DEBUG_0_VR_BUCK6_SST_END_SHIFT                                5
#define VR_CTRL_VR_DEBUG_0_VR_BUCK6_SST_END_MASK                                 0x00000020
#define VR_CTRL_VR_DEBUG_0_VR_BUCK7_SST_END_SHIFT                                6
#define VR_CTRL_VR_DEBUG_0_VR_BUCK7_SST_END_MASK                                 0x00000040
#define VR_CTRL_VR_DEBUG_0_VR_BUCK8_SST_END_SHIFT                                7
#define VR_CTRL_VR_DEBUG_0_VR_BUCK8_SST_END_MASK                                 0x00000080
#define VR_CTRL_VR_DEBUG_1                         0x0a40
#define VR_CTRL_VR_DEBUG_1_VR_BUCK9_SST_END_SHIFT                                0
#define VR_CTRL_VR_DEBUG_1_VR_BUCK9_SST_END_MASK                                 0x00000001
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO1_SST_END_SHIFT                               1
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO1_SST_END_MASK                                0x00000002
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO2_SST_END_SHIFT                               2
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO2_SST_END_MASK                                0x00000004
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO3_SST_END_SHIFT                               3
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO3_SST_END_MASK                                0x00000008
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO4_SST_END_SHIFT                               4
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO4_SST_END_MASK                                0x00000010
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO5_SST_END_SHIFT                               5
#define VR_CTRL_VR_DEBUG_1_VR_ULLDO5_SST_END_MASK                                0x00000020
#define VR_CTRL_VR_DEBUG_1_VR_LLDO1_SST_END_SHIFT                                6
#define VR_CTRL_VR_DEBUG_1_VR_LLDO1_SST_END_MASK                                 0x00000040
#define VR_CTRL_VR_DEBUG_1_VR_LLDO2_SST_END_SHIFT                                7
#define VR_CTRL_VR_DEBUG_1_VR_LLDO2_SST_END_MASK                                 0x00000080
#define VR_CTRL_VR_DEBUG_2                         0x0a41
#define VR_CTRL_VR_DEBUG_2_VR_LLDO3_SST_END_SHIFT                                0
#define VR_CTRL_VR_DEBUG_2_VR_LLDO3_SST_END_MASK                                 0x00000001
#define VR_CTRL_VR_DEBUG_2_VR_LLDO4_SST_END_SHIFT                                1
#define VR_CTRL_VR_DEBUG_2_VR_LLDO4_SST_END_MASK                                 0x00000002
#define VR_CTRL_VR_DEBUG_2_VR_LLDO5_SST_END_SHIFT                                2
#define VR_CTRL_VR_DEBUG_2_VR_LLDO5_SST_END_MASK                                 0x00000004
#define VR_CTRL_VR_DEBUG_2_VR_LLDO6_SST_END_SHIFT                                3
#define VR_CTRL_VR_DEBUG_2_VR_LLDO6_SST_END_MASK                                 0x00000008
#define VR_CTRL_VR_DEBUG_2_VR_LLDO7_SST_END_SHIFT                                4
#define VR_CTRL_VR_DEBUG_2_VR_LLDO7_SST_END_MASK                                 0x00000010
#define VR_CTRL_VR_DEBUG_2_VR_LLDO8_SST_END_SHIFT                                5
#define VR_CTRL_VR_DEBUG_2_VR_LLDO8_SST_END_MASK                                 0x00000020
#define VR_CTRL_VR_DEBUG_2_VR_LLDO9_SST_END_SHIFT                                6
#define VR_CTRL_VR_DEBUG_2_VR_LLDO9_SST_END_MASK                                 0x00000040
#define VR_CTRL_VR_DEBUG_2_VR_MLDO1_SST_END_SHIFT                                7
#define VR_CTRL_VR_DEBUG_2_VR_MLDO1_SST_END_MASK                                 0x00000080
#define VR_CTRL_VR_DEBUG_3                         0x0a42
#define VR_CTRL_VR_DEBUG_3_VR_MLDO2_SST_END_SHIFT                                0
#define VR_CTRL_VR_DEBUG_3_VR_MLDO2_SST_END_MASK                                 0x00000001
#define VR_CTRL_VR_DEBUG_3_VR_MLDO3_SST_END_SHIFT                                1
#define VR_CTRL_VR_DEBUG_3_VR_MLDO3_SST_END_MASK                                 0x00000002
#define VR_CTRL_VR_DEBUG_3_VR_MLDO4_SST_END_SHIFT                                2
#define VR_CTRL_VR_DEBUG_3_VR_MLDO4_SST_END_MASK                                 0x00000004
#define VR_CTRL_VR_DEBUG_3_VR_MLDO5_SST_END_SHIFT                                3
#define VR_CTRL_VR_DEBUG_3_VR_MLDO5_SST_END_MASK                                 0x00000008
#define VR_CTRL_VR_DEBUG_3_VR_MLDO6_SST_END_SHIFT                                4
#define VR_CTRL_VR_DEBUG_3_VR_MLDO6_SST_END_MASK                                 0x00000010
#define VR_CTRL_VR_DEBUG_3_VR_MLDO7_SST_END_SHIFT                                5
#define VR_CTRL_VR_DEBUG_3_VR_MLDO7_SST_END_MASK                                 0x00000020
#define VR_CTRL_VR_DEBUG_3_VR_MLDO8_SST_END_SHIFT                                6
#define VR_CTRL_VR_DEBUG_3_VR_MLDO8_SST_END_MASK                                 0x00000040
#define VR_CTRL_VR_DEBUG_3_VR_MLDO9_SST_END_SHIFT                                7
#define VR_CTRL_VR_DEBUG_3_VR_MLDO9_SST_END_MASK                                 0x00000080
#define VR_CTRL_VR_DEBUG_4                         0x0a43
#define VR_CTRL_VR_DEBUG_4_VR_HLDO1_SST_END_SHIFT                                0
#define VR_CTRL_VR_DEBUG_4_VR_HLDO1_SST_END_MASK                                 0x00000001
#define VR_CTRL_VR_DEBUG_4_VR_HLDO2_SST_END_SHIFT                                1
#define VR_CTRL_VR_DEBUG_4_VR_HLDO2_SST_END_MASK                                 0x00000002
#define VR_CTRL_VR_DEBUG_4_VR_HLDO3_SST_END_SHIFT                                2
#define VR_CTRL_VR_DEBUG_4_VR_HLDO3_SST_END_MASK                                 0x00000004
#define VR_CTRL_VR_DEBUG_4_VR_HLDO4_SST_END_SHIFT                                3
#define VR_CTRL_VR_DEBUG_4_VR_HLDO4_SST_END_MASK                                 0x00000008
#define VR_CTRL_VR_DEBUG_4_VR_HLDO5_SST_END_SHIFT                                4
#define VR_CTRL_VR_DEBUG_4_VR_HLDO5_SST_END_MASK                                 0x00000010
#define VR_CTRL_VR_DEBUG_4_VR_HLDO6_SST_END_SHIFT                                5
#define VR_CTRL_VR_DEBUG_4_VR_HLDO6_SST_END_MASK                                 0x00000020
#define VR_CTRL_VR_DEBUG_4_VR_HLDO7_SST_END_SHIFT                                6
#define VR_CTRL_VR_DEBUG_4_VR_HLDO7_SST_END_MASK                                 0x00000040
#define VR_CTRL_VR_DEBUG_4_VR_HLDO8_SST_END_SHIFT                                7
#define VR_CTRL_VR_DEBUG_4_VR_HLDO8_SST_END_MASK                                 0x00000080
#define VR_CTRL_VR_DEBUG_5                         0x0a44
#define VR_CTRL_VR_DEBUG_5_VR_LDO_XO_SST_END_SHIFT                               0
#define VR_CTRL_VR_DEBUG_5_VR_LDO_XO_SST_END_MASK                                0x00000001
#define VR_CTRL_VR_DEBUG_5_VR_LDO_BUF_SST_END_SHIFT                              1
#define VR_CTRL_VR_DEBUG_5_VR_LDO_BUF_SST_END_MASK                               0x00000002
#define VR_CTRL_VR_DEBUG_5_VR_LDO_COUL_SST_END_SHIFT                             2
#define VR_CTRL_VR_DEBUG_5_VR_LDO_COUL_SST_END_MASK                              0x00000004
#define VR_CTRL_VR_DEBUG_5_VR_LDO_ADC_SST_END_SHIFT                              3
#define VR_CTRL_VR_DEBUG_5_VR_LDO_ADC_SST_END_MASK                               0x00000008
#define VR_CTRL_VR_DEBUG_5_VR_LDO_PMUH_SST_END_SHIFT                             4
#define VR_CTRL_VR_DEBUG_5_VR_LDO_PMUH_SST_END_MASK                              0x00000010
#define VR_CTRL_VR_DEBUG_6                         0x0a45
#define VR_CTRL_VR_DEBUG_6_VR_REF_EN_SHIFT                                       0
#define VR_CTRL_VR_DEBUG_6_VR_REF_EN_MASK                                        0x00000001
#define VR_CTRL_VR_DEBUG_6_VR_REF_SST_END_SHIFT                                  1
#define VR_CTRL_VR_DEBUG_6_VR_REF_SST_END_MASK                                   0x00000002
#define VR_CTRL_VR_DEBUG_6_VR_REF_RES_SW_SHIFT                                   2
#define VR_CTRL_VR_DEBUG_6_VR_REF_RES_SW_MASK                                    0x00000004
#define VR_CTRL_VR_DEBUG_6_VR_REF_THSD_EN_SHIFT                                  3
#define VR_CTRL_VR_DEBUG_6_VR_REF_THSD_EN_MASK                                   0x00000008
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW           0x0b00
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK1_ABN_INT_RAW_SHIFT              0
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK2_ABN_INT_RAW_SHIFT              1
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK3_ABN_INT_RAW_SHIFT              2
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK4_ABN_INT_RAW_SHIFT              3
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK5_ABN_INT_RAW_SHIFT              4
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK6_ABN_INT_RAW_SHIFT              5
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK7_ABN_INT_RAW_SHIFT              6
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW_VR_BUCK8_ABN_INT_RAW_SHIFT              7
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE         0x0b01
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK1_ABN_INT_RAW_SHIFT            0
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK2_ABN_INT_RAW_SHIFT            1
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK3_ABN_INT_RAW_SHIFT            2
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK4_ABN_INT_RAW_SHIFT            3
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK5_ABN_INT_RAW_SHIFT            4
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK6_ABN_INT_RAW_SHIFT            5
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK7_ABN_INT_RAW_SHIFT            6
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_FORCE_VR_BUCK8_ABN_INT_RAW_SHIFT            7
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK          0x0b02
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK1_ABN_INT_MASK_SHIFT            0
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK1_ABN_INT_MASK_MASK             0x00000001
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK2_ABN_INT_MASK_SHIFT            1
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK2_ABN_INT_MASK_MASK             0x00000002
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK3_ABN_INT_MASK_SHIFT            2
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK3_ABN_INT_MASK_MASK             0x00000004
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK4_ABN_INT_MASK_SHIFT            3
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK4_ABN_INT_MASK_MASK             0x00000008
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK5_ABN_INT_MASK_SHIFT            4
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK5_ABN_INT_MASK_MASK             0x00000010
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK6_ABN_INT_MASK_SHIFT            5
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK6_ABN_INT_MASK_MASK             0x00000020
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK7_ABN_INT_MASK_SHIFT            6
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK7_ABN_INT_MASK_MASK             0x00000040
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK8_ABN_INT_MASK_SHIFT            7
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_MASK_VR_BUCK8_ABN_INT_MASK_MASK             0x00000080
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS        0x0b03
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK1_ABN_INT_STATUS_SHIFT        0
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK1_ABN_INT_STATUS_MASK         0x00000001
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK2_ABN_INT_STATUS_SHIFT        1
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK2_ABN_INT_STATUS_MASK         0x00000002
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK3_ABN_INT_STATUS_SHIFT        2
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK3_ABN_INT_STATUS_MASK         0x00000004
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK4_ABN_INT_STATUS_SHIFT        3
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK4_ABN_INT_STATUS_MASK         0x00000008
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK5_ABN_INT_STATUS_SHIFT        4
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK5_ABN_INT_STATUS_MASK         0x00000010
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK6_ABN_INT_STATUS_SHIFT        5
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK6_ABN_INT_STATUS_MASK         0x00000020
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK7_ABN_INT_STATUS_SHIFT        6
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK7_ABN_INT_STATUS_MASK         0x00000040
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK8_ABN_INT_STATUS_SHIFT        7
#define VR_CTRL_VRCTRL_INT1LVL_1_INT_STATUS_VR_BUCK8_ABN_INT_STATUS_MASK         0x00000080
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW           0x0b04
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_BUCK9_ABN_INT_RAW_SHIFT              0
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_ULLDO1_ABN_INT_RAW_SHIFT             1
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_ULLDO4_ABN_INT_RAW_SHIFT             2
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_ULLDO5_ABN_INT_RAW_SHIFT             3
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_PTR_ADVANCE_INT_RAW_SHIFT            4
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_PTR_TIMEOUT_INT_RAW_SHIFT            5
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_RAW_VR_MLDO2_PON_TIMEOUT_INT_RAW_SHIFT      6
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE         0x0b05
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_BUCK9_ABN_INT_RAW_SHIFT            0
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_ULLDO1_ABN_INT_RAW_SHIFT           1
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_ULLDO4_ABN_INT_RAW_SHIFT           2
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_ULLDO5_ABN_INT_RAW_SHIFT           3
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_PTR_ADVANCE_INT_RAW_SHIFT          4
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_PTR_TIMEOUT_INT_RAW_SHIFT          5
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_FORCE_VR_MLDO2_PON_TIMEOUT_INT_RAW_SHIFT    6
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK          0x0b06
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_BUCK9_ABN_INT_MASK_SHIFT            0
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_BUCK9_ABN_INT_MASK_MASK             0x00000001
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO1_ABN_INT_MASK_SHIFT           1
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO1_ABN_INT_MASK_MASK            0x00000002
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO4_ABN_INT_MASK_SHIFT           2
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO4_ABN_INT_MASK_MASK            0x00000004
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO5_ABN_INT_MASK_SHIFT           3
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_ULLDO5_ABN_INT_MASK_MASK            0x00000008
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_PTR_ADVANCE_INT_MASK_SHIFT          4
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_PTR_ADVANCE_INT_MASK_MASK           0x00000010
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_PTR_TIMEOUT_INT_MASK_SHIFT          5
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_PTR_TIMEOUT_INT_MASK_MASK           0x00000020
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_MLDO2_PON_TIMEOUT_INT_MASK_SHIFT    6
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_MASK_VR_MLDO2_PON_TIMEOUT_INT_MASK_MASK     0x00000040
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS        0x0b07
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_BUCK9_ABN_INT_STATUS_SHIFT        0
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_BUCK9_ABN_INT_STATUS_MASK         0x00000001
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO1_ABN_INT_STATUS_SHIFT       1
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO1_ABN_INT_STATUS_MASK        0x00000002
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO4_ABN_INT_STATUS_SHIFT       2
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO4_ABN_INT_STATUS_MASK        0x00000004
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO5_ABN_INT_STATUS_SHIFT       3
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_ULLDO5_ABN_INT_STATUS_MASK        0x00000008
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_PTR_ADVANCE_INT_STATUS_SHIFT      4
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_PTR_ADVANCE_INT_STATUS_MASK       0x00000010
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_PTR_TIMEOUT_INT_STATUS_SHIFT      5
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_PTR_TIMEOUT_INT_STATUS_MASK       0x00000020
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_MLDO2_PON_TIMEOUT_INT_STATUS_SHIFT 6
#define VR_CTRL_VRCTRL_INT1LVL_2_INT_STATUS_VR_MLDO2_PON_TIMEOUT_INT_STATUS_MASK  0x00000040
#define VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS        0x0b08
#define VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS_VRCTRL_INT1LVL_I1_STATUS_SHIFT       0
#define VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS_VRCTRL_INT1LVL_I1_STATUS_MASK        0x00000001
#define VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS_VRCTRL_INT1LVL_I2_STATUS_SHIFT       1
#define VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS_VRCTRL_INT1LVL_I2_STATUS_MASK        0x00000002
#define VR_CTRL_BUCK1_PWR_REG                      0x2400
#define VR_CTRL_BUCK1_PWR_REG_SW_BUCK1_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK1_PWR_REG_SW_BUCK1_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK1_PWR_REG_VR_BUCK1_EN_SHIFT                                  7
#define VR_CTRL_BUCK1_PWR_REG_VR_BUCK1_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK1_LP_REG                       0x2401
#define VR_CTRL_BUCK1_LP_REG_SW_BUCK1_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK1_LP_REG_SW_BUCK1_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK1_LP_REG_VR_BUCK1_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK1_LP_REG_VR_BUCK1_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK1_PWR_CTRL                  0x2402
#define VR_CTRL_SW_BUCK1_PWR_CTRL_SW_B1_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK1_PWR_CTRL_SW_B1_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK1_VSET                      0x2403
#define VR_CTRL_VR_BUCK1_VSET_VR_BUCK1_VSET_SHIFT                                0
#define VR_CTRL_VR_BUCK1_VSET_VR_BUCK1_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_BUCK1_VSET                      0x2404
#define VR_CTRL_SW_BUCK1_VSET_SW_BUCK1_VSET_SHIFT                                0
#define VR_CTRL_SW_BUCK1_VSET_SW_BUCK1_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_BUCK1_RAMPRATE_SW_VSET          0x2405
#define VR_CTRL_SW_BUCK1_RAMPRATE_SW_VSET_SW_B1_RPRATE_SW_VSET_SHIFT             0
#define VR_CTRL_SW_BUCK1_RAMPRATE_SW_VSET_SW_B1_RPRATE_SW_VSET_MASK              0x0000007f
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_1               0x2406
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_1_SW_BUCK1_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_1_SW_BUCK1_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_1_SW_BUCK1_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_1_SW_BUCK1_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_2               0x2407
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_2_SW_BUCK1_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_2_SW_BUCK1_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_2_SW_BUCK1_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_2_SW_BUCK1_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_3               0x2408
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_3_SW_BUCK1_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_3_SW_BUCK1_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_3_SW_BUCK1_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_3_SW_BUCK1_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_4               0x2409
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_4_SW_BUCK1_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_4_SW_BUCK1_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_4_SW_BUCK1_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK1_RAMP_CTRL_4_SW_BUCK1_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK1_RAMP_CSR                  0x240a
#define VR_CTRL_VR_BUCK1_RAMP_CSR_SW_BUCK1_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK1_RAMP_CSR_SW_BUCK1_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK1_RAMP_CSR_SW_BUCK1_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK1_RAMP_CSR_VR_BUCK1_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK1_RAMP_CSR_VR_BUCK1_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK1_DEBUG_EVT                 0x240b
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_B1_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_B1_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_B1_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_B1_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_BUCK1_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK1_DEBUG_EVT_VR_BUCK1_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK2_PWR_REG                      0x240c
#define VR_CTRL_BUCK2_PWR_REG_SW_BUCK2_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK2_PWR_REG_SW_BUCK2_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK2_PWR_REG_VR_BUCK2_EN_SHIFT                                  7
#define VR_CTRL_BUCK2_PWR_REG_VR_BUCK2_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK2_LP_REG                       0x240d
#define VR_CTRL_BUCK2_LP_REG_SW_BUCK2_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK2_LP_REG_SW_BUCK2_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK2_LP_REG_VR_BUCK2_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK2_LP_REG_VR_BUCK2_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK2_PWR_CTRL                  0x240e
#define VR_CTRL_SW_BUCK2_PWR_CTRL_SW_B2_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK2_PWR_CTRL_SW_B2_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK2_VSET                      0x240f
#define VR_CTRL_SW_BUCK2_VSET                      0x2410
#define VR_CTRL_SW_BUCK2_RAMPRATE_SW_VSET          0x2411
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_1               0x2412
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_1_SW_BUCK2_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_1_SW_BUCK2_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_1_SW_BUCK2_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_1_SW_BUCK2_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_2               0x2413
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_2_SW_BUCK2_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_2_SW_BUCK2_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_2_SW_BUCK2_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_2_SW_BUCK2_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_3               0x2414
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_3_SW_BUCK2_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_3_SW_BUCK2_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_3_SW_BUCK2_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_3_SW_BUCK2_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_4               0x2415
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_4_SW_BUCK2_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_4_SW_BUCK2_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_4_SW_BUCK2_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK2_RAMP_CTRL_4_SW_BUCK2_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK2_RAMP_CSR                  0x2416
#define VR_CTRL_VR_BUCK2_RAMP_CSR_SW_BUCK2_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK2_RAMP_CSR_SW_BUCK2_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK2_RAMP_CSR_SW_BUCK2_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK2_RAMP_CSR_VR_BUCK2_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK2_RAMP_CSR_VR_BUCK2_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK2_DEBUG_EVT                 0x2417
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_B2_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_B2_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_B2_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_B2_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_BUCK2_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK2_DEBUG_EVT_VR_BUCK2_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK3_PWR_REG                      0x2418
#define VR_CTRL_BUCK3_PWR_REG_SW_BUCK3_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK3_PWR_REG_SW_BUCK3_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK3_PWR_REG_VR_BUCK3_EN_SHIFT                                  7
#define VR_CTRL_BUCK3_PWR_REG_VR_BUCK3_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK3_LP_REG                       0x2419
#define VR_CTRL_BUCK3_LP_REG_SW_BUCK3_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK3_LP_REG_SW_BUCK3_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK3_LP_REG_VR_BUCK3_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK3_LP_REG_VR_BUCK3_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK3_PWR_CTRL                  0x241a
#define VR_CTRL_SW_BUCK3_PWR_CTRL_SW_B3_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK3_PWR_CTRL_SW_B3_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK3_VSET                      0x241b
#define VR_CTRL_SW_BUCK3_VSET                      0x241c
#define VR_CTRL_SW_BUCK3_RAMPRATE_SW_VSET          0x241d
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_1               0x241e
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_1_SW_BUCK3_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_1_SW_BUCK3_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_1_SW_BUCK3_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_1_SW_BUCK3_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_2               0x241f
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_2_SW_BUCK3_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_2_SW_BUCK3_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_2_SW_BUCK3_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_2_SW_BUCK3_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_3               0x2420
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_3_SW_BUCK3_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_3_SW_BUCK3_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_3_SW_BUCK3_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_3_SW_BUCK3_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_4               0x2421
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_4_SW_BUCK3_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_4_SW_BUCK3_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_4_SW_BUCK3_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK3_RAMP_CTRL_4_SW_BUCK3_TDN_PRE_MASK                       0x00000018
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL                0x2422
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_BUCK3_VOK_EN_SHIFT                        0
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_BUCK3_VOK_EN_MASK                         0x00000001
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_BUCK3_PG_EN_SHIFT                         1
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_BUCK3_PG_EN_MASK                          0x00000002
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_B3_PGVOK_BYP_DBG_SHIFT                    2
#define VR_CTRL_SW_BUCK3_PGVOK_CTRL_SW_B3_PGVOK_BYP_DBG_MASK                     0x00000004
#define VR_CTRL_VR_BUCK3_RAMP_CSR                  0x2423
#define VR_CTRL_VR_BUCK3_RAMP_CSR_SW_BUCK3_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK3_RAMP_CSR_SW_BUCK3_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK3_RAMP_CSR_SW_BUCK3_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK3_RAMP_CSR_VR_BUCK3_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK3_RAMP_CSR_VR_BUCK3_RAMP_STAT_MASK                        0x0000001c
#define VR_CTRL_VR_BUCK3_DEBUG_EVT                 0x2424
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_B3_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_B3_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_B3_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_B3_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_BUCK3_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK3_DEBUG_EVT_VR_BUCK3_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_VR_BUCK3_PTR_CSR                   0x2425
#define VR_CTRL_VR_BUCK3_PTR_CSR_SW_B3_PTR_TIMEOUT_CFG_SHIFT                     0
#define VR_CTRL_VR_BUCK3_PTR_CSR_SW_B3_PTR_TIMEOUT_CFG_MASK                      0x00000001
#define VR_CTRL_VR_BUCK3_PTR_CSR_SW_B3_PTR_BYPASS_SHIFT                          1
#define VR_CTRL_VR_BUCK3_PTR_CSR_SW_B3_PTR_BYPASS_MASK                           0x00000002
#define VR_CTRL_VR_BUCK3_PTR_CSR_VR_B3_PTR_TIMEOUT_EVT_SHIFT                     2
#define VR_CTRL_VR_BUCK3_PTR_CSR_VR_B3_PTR_ADVANCE_EVT_SHIFT                     3
#define VR_CTRL_BUCK4_PWR_REG                      0x2426
#define VR_CTRL_BUCK4_PWR_REG_SW_BUCK4_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK4_PWR_REG_SW_BUCK4_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK4_PWR_REG_VR_BUCK4_EN_SHIFT                                  7
#define VR_CTRL_BUCK4_PWR_REG_VR_BUCK4_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK4_LP_REG                       0x2427
#define VR_CTRL_BUCK4_LP_REG_SW_BUCK4_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK4_LP_REG_SW_BUCK4_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK4_LP_REG_VR_BUCK4_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK4_LP_REG_VR_BUCK4_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK4_PWR_CTRL                  0x2428
#define VR_CTRL_SW_BUCK4_PWR_CTRL_SW_B4_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK4_PWR_CTRL_SW_B4_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK4_VSET                      0x2429
#define VR_CTRL_SW_BUCK4_VSET                      0x242a
#define VR_CTRL_SW_BUCK4_RAMPRATE_SW_VSET          0x242b
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_1               0x242c
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_1_SW_BUCK4_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_1_SW_BUCK4_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_1_SW_BUCK4_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_1_SW_BUCK4_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_2               0x242d
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_2_SW_BUCK4_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_2_SW_BUCK4_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_2_SW_BUCK4_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_2_SW_BUCK4_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_3               0x242e
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_3_SW_BUCK4_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_3_SW_BUCK4_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_3_SW_BUCK4_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_3_SW_BUCK4_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_4               0x242f
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_4_SW_BUCK4_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_4_SW_BUCK4_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_4_SW_BUCK4_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK4_RAMP_CTRL_4_SW_BUCK4_TDN_PRE_MASK                       0x00000018
#define VR_CTRL_VR_BUCK4_RAMP_CSR                  0x2430
#define VR_CTRL_VR_BUCK4_RAMP_CSR_SW_BUCK4_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK4_RAMP_CSR_SW_BUCK4_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK4_RAMP_CSR_SW_BUCK4_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK4_RAMP_CSR_VR_BUCK4_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK4_RAMP_CSR_VR_BUCK4_RAMP_STAT_MASK                        0x0000001c
#define VR_CTRL_VR_BUCK4_DEBUG_EVT                 0x2431
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_B4_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_B4_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_B4_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_B4_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_BUCK4_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK4_DEBUG_EVT_VR_BUCK4_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_VR_BUCK4_PTR_CSR                   0x2432
#define VR_CTRL_VR_BUCK4_PTR_CSR_SW_B4_PTR_TIMEOUT_CFG_SHIFT                     0
#define VR_CTRL_VR_BUCK4_PTR_CSR_SW_B4_PTR_TIMEOUT_CFG_MASK                      0x00000001
#define VR_CTRL_VR_BUCK4_PTR_CSR_SW_B4_PTR_BYPASS_SHIFT                          1
#define VR_CTRL_VR_BUCK4_PTR_CSR_SW_B4_PTR_BYPASS_MASK                           0x00000002
#define VR_CTRL_VR_BUCK4_PTR_CSR_VR_B4_PTR_TIMEOUT_EVT_SHIFT                     2
#define VR_CTRL_VR_BUCK4_PTR_CSR_VR_B4_PTR_ADVANCE_EVT_SHIFT                     3
#define VR_CTRL_BUCK5_PWR_REG                      0x2433
#define VR_CTRL_BUCK5_PWR_REG_SW_BUCK5_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK5_PWR_REG_SW_BUCK5_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK5_PWR_REG_VR_BUCK5_EN_SHIFT                                  7
#define VR_CTRL_BUCK5_PWR_REG_VR_BUCK5_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK5_LP_REG                       0x2434
#define VR_CTRL_BUCK5_LP_REG_SW_BUCK5_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK5_LP_REG_SW_BUCK5_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK5_LP_REG_VR_BUCK5_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK5_LP_REG_VR_BUCK5_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK5_PWR_CTRL                  0x2435
#define VR_CTRL_SW_BUCK5_PWR_CTRL_SW_B5_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK5_PWR_CTRL_SW_B5_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK5_VSET                      0x2436
#define VR_CTRL_SW_BUCK5_VSET                      0x2437
#define VR_CTRL_SW_BUCK5_RAMPRATE_SW_VSET          0x2438
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_1               0x2439
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_1_SW_BUCK5_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_1_SW_BUCK5_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_1_SW_BUCK5_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_1_SW_BUCK5_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_2               0x243a
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_2_SW_BUCK5_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_2_SW_BUCK5_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_2_SW_BUCK5_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_2_SW_BUCK5_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_3               0x243b
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_3_SW_BUCK5_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_3_SW_BUCK5_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_3_SW_BUCK5_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_3_SW_BUCK5_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_4               0x243c
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_4_SW_BUCK5_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_4_SW_BUCK5_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_4_SW_BUCK5_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK5_RAMP_CTRL_4_SW_BUCK5_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK5_RAMP_CSR                  0x243d
#define VR_CTRL_VR_BUCK5_RAMP_CSR_SW_BUCK5_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK5_RAMP_CSR_SW_BUCK5_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK5_RAMP_CSR_SW_BUCK5_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK5_RAMP_CSR_VR_BUCK5_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK5_RAMP_CSR_VR_BUCK5_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK5_DEBUG_EVT                 0x243e
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_B5_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_B5_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_B5_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_B5_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_BUCK5_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK5_DEBUG_EVT_VR_BUCK5_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK6_PWR_REG                      0x243f
#define VR_CTRL_BUCK6_PWR_REG_SW_BUCK6_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK6_PWR_REG_SW_BUCK6_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK6_PWR_REG_VR_BUCK6_EN_SHIFT                                  7
#define VR_CTRL_BUCK6_PWR_REG_VR_BUCK6_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK6_LP_REG                       0x2440
#define VR_CTRL_BUCK6_LP_REG_SW_BUCK6_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK6_LP_REG_SW_BUCK6_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK6_LP_REG_VR_BUCK6_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK6_LP_REG_VR_BUCK6_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK6_PWR_CTRL                  0x2441
#define VR_CTRL_SW_BUCK6_PWR_CTRL_SW_B6_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK6_PWR_CTRL_SW_B6_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK6_VSET                      0x2442
#define VR_CTRL_SW_BUCK6_VSET                      0x2443
#define VR_CTRL_SW_BUCK6_RAMPRATE_SW_VSET          0x2444
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_1               0x2445
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_1_SW_BUCK6_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_1_SW_BUCK6_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_1_SW_BUCK6_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_1_SW_BUCK6_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_2               0x2446
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_2_SW_BUCK6_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_2_SW_BUCK6_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_2_SW_BUCK6_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_2_SW_BUCK6_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_3               0x2447
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_3_SW_BUCK6_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_3_SW_BUCK6_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_3_SW_BUCK6_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_3_SW_BUCK6_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_4               0x2448
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_4_SW_BUCK6_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_4_SW_BUCK6_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_4_SW_BUCK6_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK6_RAMP_CTRL_4_SW_BUCK6_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK6_RAMP_CSR                  0x2449
#define VR_CTRL_VR_BUCK6_RAMP_CSR_SW_BUCK6_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK6_RAMP_CSR_SW_BUCK6_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK6_RAMP_CSR_SW_BUCK6_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK6_RAMP_CSR_VR_BUCK6_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK6_RAMP_CSR_VR_BUCK6_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK6_DEBUG_EVT                 0x244a
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_B6_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_B6_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_B6_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_B6_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_BUCK6_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK6_DEBUG_EVT_VR_BUCK6_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK7_PWR_REG                      0x244b
#define VR_CTRL_BUCK7_PWR_REG_SW_BUCK7_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK7_PWR_REG_SW_BUCK7_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK7_PWR_REG_VR_BUCK7_EN_SHIFT                                  7
#define VR_CTRL_BUCK7_PWR_REG_VR_BUCK7_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK7_LP_REG                       0x244c
#define VR_CTRL_BUCK7_LP_REG_SW_BUCK7_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK7_LP_REG_SW_BUCK7_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK7_LP_REG_VR_BUCK7_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK7_LP_REG_VR_BUCK7_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK7_PWR_CTRL                  0x244d
#define VR_CTRL_SW_BUCK7_PWR_CTRL_SW_B7_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK7_PWR_CTRL_SW_B7_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK7_VSET                      0x244e
#define VR_CTRL_SW_BUCK7_VSET                      0x244f
#define VR_CTRL_SW_BUCK7_RAMPRATE_SW_VSET          0x2450
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_1               0x2451
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_1_SW_BUCK7_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_1_SW_BUCK7_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_1_SW_BUCK7_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_1_SW_BUCK7_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_2               0x2452
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_2_SW_BUCK7_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_2_SW_BUCK7_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_2_SW_BUCK7_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_2_SW_BUCK7_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_3               0x2453
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_3_SW_BUCK7_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_3_SW_BUCK7_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_3_SW_BUCK7_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_3_SW_BUCK7_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_4               0x2454
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_4_SW_BUCK7_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_4_SW_BUCK7_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_4_SW_BUCK7_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK7_RAMP_CTRL_4_SW_BUCK7_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK7_RAMP_CSR                  0x2455
#define VR_CTRL_VR_BUCK7_RAMP_CSR_SW_BUCK7_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK7_RAMP_CSR_SW_BUCK7_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK7_RAMP_CSR_SW_BUCK7_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK7_RAMP_CSR_VR_BUCK7_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK7_RAMP_CSR_VR_BUCK7_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK7_DEBUG_EVT                 0x2456
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_B7_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_B7_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_B7_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_B7_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_BUCK7_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK7_DEBUG_EVT_VR_BUCK7_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK8_PWR_REG                      0x2457
#define VR_CTRL_BUCK8_PWR_REG_SW_BUCK8_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK8_PWR_REG_SW_BUCK8_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK8_PWR_REG_VR_BUCK8_EN_SHIFT                                  7
#define VR_CTRL_BUCK8_PWR_REG_VR_BUCK8_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK8_LP_REG                       0x2458
#define VR_CTRL_BUCK8_LP_REG_SW_BUCK8_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK8_LP_REG_SW_BUCK8_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK8_LP_REG_VR_BUCK8_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK8_LP_REG_VR_BUCK8_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK8_PWR_CTRL                  0x2459
#define VR_CTRL_SW_BUCK8_PWR_CTRL_SW_B8_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK8_PWR_CTRL_SW_B8_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK8_VSET                      0x245a
#define VR_CTRL_SW_BUCK8_VSET                      0x245b
#define VR_CTRL_SW_BUCK8_RAMPRATE_SW_VSET          0x245c
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_1               0x245d
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_1_SW_BUCK8_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_1_SW_BUCK8_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_1_SW_BUCK8_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_1_SW_BUCK8_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_2               0x245e
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_2_SW_BUCK8_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_2_SW_BUCK8_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_2_SW_BUCK8_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_2_SW_BUCK8_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_3               0x245f
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_3_SW_BUCK8_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_3_SW_BUCK8_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_3_SW_BUCK8_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_3_SW_BUCK8_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_4               0x2460
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_4_SW_BUCK8_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_4_SW_BUCK8_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_4_SW_BUCK8_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK8_RAMP_CTRL_4_SW_BUCK8_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL                0x2461
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_BUCK8_VOK_EN_SHIFT                        0
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_BUCK8_VOK_EN_MASK                         0x00000001
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_BUCK8_PG_EN_SHIFT                         1
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_BUCK8_PG_EN_MASK                          0x00000002
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_B8_PGVOK_BYP_DBG_SHIFT                    2
#define VR_CTRL_SW_BUCK8_PGVOK_CTRL_SW_B8_PGVOK_BYP_DBG_MASK                     0x00000004
#define VR_CTRL_VR_BUCK8_RAMP_CSR                  0x2462
#define VR_CTRL_VR_BUCK8_RAMP_CSR_SW_BUCK8_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK8_RAMP_CSR_SW_BUCK8_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK8_RAMP_CSR_SW_BUCK8_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK8_RAMP_CSR_VR_BUCK8_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK8_RAMP_CSR_VR_BUCK8_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK8_DEBUG_EVT                 0x2463
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_B8_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_B8_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_B8_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_B8_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_BUCK8_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK8_DEBUG_EVT_VR_BUCK8_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_BUCK9_PWR_REG                      0x2464
#define VR_CTRL_BUCK9_PWR_REG_SW_BUCK9_PWR_EN_SHIFT                              0
#define VR_CTRL_BUCK9_PWR_REG_SW_BUCK9_PWR_EN_MASK                               0x00000001
#define VR_CTRL_BUCK9_PWR_REG_VR_BUCK9_EN_SHIFT                                  7
#define VR_CTRL_BUCK9_PWR_REG_VR_BUCK9_EN_MASK                                   0x00000080
#define VR_CTRL_BUCK9_LP_REG                       0x2465
#define VR_CTRL_BUCK9_LP_REG_SW_BUCK9_LP_EN_SHIFT                                0
#define VR_CTRL_BUCK9_LP_REG_SW_BUCK9_LP_EN_MASK                                 0x00000001
#define VR_CTRL_BUCK9_LP_REG_VR_BUCK9_LP_EN_SHIFT                                7
#define VR_CTRL_BUCK9_LP_REG_VR_BUCK9_LP_EN_MASK                                 0x00000080
#define VR_CTRL_SW_BUCK9_PWR_CTRL                  0x2466
#define VR_CTRL_SW_BUCK9_PWR_CTRL_SW_B9_VSET_PONMOD_EN_SHIFT                     0
#define VR_CTRL_SW_BUCK9_PWR_CTRL_SW_B9_VSET_PONMOD_EN_MASK                      0x00000001
#define VR_CTRL_VR_BUCK9_VSET                      0x2467
#define VR_CTRL_SW_BUCK9_VSET                      0x2468
#define VR_CTRL_SW_BUCK9_RAMPRATE_SW_VSET          0x2469
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_1               0x246a
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_1_SW_BUCK9_RAMPUP_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_1_SW_BUCK9_RAMPUP_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_1_SW_BUCK9_RAMPUP_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_1_SW_BUCK9_RAMPUP_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_2               0x246b
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_2_SW_BUCK9_RAMPDN_SP1_SHIFT                   0
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_2_SW_BUCK9_RAMPDN_SP1_MASK                    0x00000007
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_2_SW_BUCK9_RAMPDN_SP2_SHIFT                   3
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_2_SW_BUCK9_RAMPDN_SP2_MASK                    0x00000038
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_3               0x246c
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_3_SW_BUCK9_TUP_END_SHIFT                      0
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_3_SW_BUCK9_TUP_END_MASK                       0x00000003
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_3_SW_BUCK9_TUP_PRE_SHIFT                      2
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_3_SW_BUCK9_TUP_PRE_MASK                       0x0000000c
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_4               0x246d
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_4_SW_BUCK9_TDN_END_SHIFT                      0
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_4_SW_BUCK9_TDN_END_MASK                       0x00000007
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_4_SW_BUCK9_TDN_PRE_SHIFT                      3
#define VR_CTRL_SW_BUCK9_RAMP_CTRL_4_SW_BUCK9_TDN_PRE_MASK                       0x00000038
#define VR_CTRL_VR_BUCK9_RAMP_CSR                  0x246e
#define VR_CTRL_VR_BUCK9_RAMP_CSR_SW_BUCK9_RAMP_BK_CLR_SHIFT                     0
#define VR_CTRL_VR_BUCK9_RAMP_CSR_SW_BUCK9_RAMP_BYPASS_SHIFT                     1
#define VR_CTRL_VR_BUCK9_RAMP_CSR_SW_BUCK9_RAMP_BYPASS_MASK                      0x00000002
#define VR_CTRL_VR_BUCK9_RAMP_CSR_VR_BUCK9_RAMP_STAT_SHIFT                       2
#define VR_CTRL_VR_BUCK9_RAMP_CSR_VR_BUCK9_RAMP_STAT_MASK                        0x0000000c
#define VR_CTRL_VR_BUCK9_DEBUG_EVT                 0x246f
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_B9_ENTRYECOMD_CHGLP_SHIFT                  0
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_B9_QUITECOMD_CHGLP_SHIFT                   1
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_B9_ENTRYECOMD_CHGVSET_SHIFT                2
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_B9_QUITECOMD_CHGVSET_SHIFT                 3
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_BUCK9_RAMP_BK_SHIFT                        4
#define VR_CTRL_VR_BUCK9_DEBUG_EVT_VR_BUCK9_RAMP_BK_MASK                         0x000000f0
#define VR_CTRL_ULLDO1_PWR_REG                     0x2470
#define VR_CTRL_ULLDO1_PWR_REG_SW_ULLDO1_PWR_EN_SHIFT                            0
#define VR_CTRL_ULLDO1_PWR_REG_SW_ULLDO1_PWR_EN_MASK                             0x00000001
#define VR_CTRL_ULLDO1_PWR_REG_VR_ULLDO1_EN_SHIFT                                7
#define VR_CTRL_ULLDO1_PWR_REG_VR_ULLDO1_EN_MASK                                 0x00000080
#define VR_CTRL_SW_ULLDO1_PWR_CTRL                 0x2471
#define VR_CTRL_SW_ULLDO1_PWR_CTRL_SW_ULL1_VSET_PONMOD_EN_SHIFT                  0
#define VR_CTRL_SW_ULLDO1_PWR_CTRL_SW_ULL1_VSET_PONMOD_EN_MASK                   0x00000001
#define VR_CTRL_VR_ULLDO1_VSET                     0x2472
#define VR_CTRL_VR_ULLDO1_VSET_VR_ULLDO1_VSET_SHIFT                              0
#define VR_CTRL_VR_ULLDO1_VSET_VR_ULLDO1_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO1_VSET                     0x2473
#define VR_CTRL_SW_ULLDO1_VSET_SW_ULLDO1_VSET_SHIFT                              0
#define VR_CTRL_SW_ULLDO1_VSET_SW_ULLDO1_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO1_RAMPRATE_SW_VSET         0x2474
#define VR_CTRL_SW_ULLDO1_RAMPRATE_SW_VSET_SW_ULL1_RPRATE_SW_VSET_SHIFT          0
#define VR_CTRL_SW_ULLDO1_RAMPRATE_SW_VSET_SW_ULL1_RPRATE_SW_VSET_MASK           0x0000007f
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_1              0x2475
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_1_SW_ULLDO1_RAMPUP_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_1_SW_ULLDO1_RAMPUP_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_1_SW_ULLDO1_RAMPUP_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_1_SW_ULLDO1_RAMPUP_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_2              0x2476
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_2_SW_ULLDO1_RAMPDN_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_2_SW_ULLDO1_RAMPDN_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_2_SW_ULLDO1_RAMPDN_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_2_SW_ULLDO1_RAMPDN_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3              0x2477
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TUP_END_SHIFT                    0
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TUP_END_MASK                     0x00000003
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TUP_PRE_SHIFT                    2
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TUP_PRE_MASK                     0x0000000c
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TDN_END_SHIFT                    4
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TDN_END_MASK                     0x00000030
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TDN_PRE_SHIFT                    6
#define VR_CTRL_SW_ULLDO1_RAMP_CTRL_3_SW_ULLDO1_TDN_PRE_MASK                     0x000000c0
#define VR_CTRL_VR_ULLDO1_RAMP_CSR                 0x2478
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_SW_ULLDO1_RAMP_BK_CLR_SHIFT                   0
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_SW_ULLDO1_RAMP_BYPASS_SHIFT                   1
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_SW_ULLDO1_RAMP_BYPASS_MASK                    0x00000002
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_VR_ULLDO1_RAMP_STAT_SHIFT                     2
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_VR_ULLDO1_RAMP_STAT_MASK                      0x0000000c
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_VR_ULLDO1_RAMP_BK_SHIFT                       4
#define VR_CTRL_VR_ULLDO1_RAMP_CSR_VR_ULLDO1_RAMP_BK_MASK                        0x000000f0
#define VR_CTRL_ULLDO2_PWR_REG                     0x2479
#define VR_CTRL_ULLDO2_PWR_REG_SW_ULLDO2_PWR_EN_SHIFT                            0
#define VR_CTRL_ULLDO2_PWR_REG_SW_ULLDO2_PWR_EN_MASK                             0x00000001
#define VR_CTRL_ULLDO2_PWR_REG_VR_ULLDO2_EN_SHIFT                                7
#define VR_CTRL_ULLDO2_PWR_REG_VR_ULLDO2_EN_MASK                                 0x00000080
#define VR_CTRL_VR_ULLDO2_VSET                     0x247a
#define VR_CTRL_VR_ULLDO2_VSET_VR_ULLDO2_VSET_SHIFT                              0
#define VR_CTRL_VR_ULLDO2_VSET_VR_ULLDO2_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO2_VSET                     0x247b
#define VR_CTRL_SW_ULLDO2_VSET_SW_ULLDO2_VSET_SHIFT                              0
#define VR_CTRL_SW_ULLDO2_VSET_SW_ULLDO2_VSET_MASK                               0x0000007f
#define VR_CTRL_ULLDO3_PWR_REG                     0x247c
#define VR_CTRL_ULLDO3_PWR_REG_SW_ULLDO3_PWR_EN_SHIFT                            0
#define VR_CTRL_ULLDO3_PWR_REG_SW_ULLDO3_PWR_EN_MASK                             0x00000001
#define VR_CTRL_ULLDO3_PWR_REG_VR_ULLDO3_EN_SHIFT                                7
#define VR_CTRL_ULLDO3_PWR_REG_VR_ULLDO3_EN_MASK                                 0x00000080
#define VR_CTRL_VR_ULLDO3_VSET                     0x247d
#define VR_CTRL_VR_ULLDO3_VSET_VR_ULLDO3_VSET_SHIFT                              0
#define VR_CTRL_VR_ULLDO3_VSET_VR_ULLDO3_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO3_VSET                     0x247e
#define VR_CTRL_SW_ULLDO3_VSET_SW_ULLDO3_VSET_SHIFT                              0
#define VR_CTRL_SW_ULLDO3_VSET_SW_ULLDO3_VSET_MASK                               0x0000007f
#define VR_CTRL_ULLDO4_PWR_REG                     0x247f
#define VR_CTRL_ULLDO4_PWR_REG_SW_ULLDO4_PWR_EN_SHIFT                            0
#define VR_CTRL_ULLDO4_PWR_REG_SW_ULLDO4_PWR_EN_MASK                             0x00000001
#define VR_CTRL_ULLDO4_PWR_REG_VR_ULLDO4_EN_SHIFT                                7
#define VR_CTRL_ULLDO4_PWR_REG_VR_ULLDO4_EN_MASK                                 0x00000080
#define VR_CTRL_SW_ULLDO4_PWR_CTRL                 0x2480
#define VR_CTRL_SW_ULLDO4_PWR_CTRL_SW_ULL4_VSET_PONMOD_EN_SHIFT                  0
#define VR_CTRL_SW_ULLDO4_PWR_CTRL_SW_ULL4_VSET_PONMOD_EN_MASK                   0x00000001
#define VR_CTRL_VR_ULLDO4_VSET                     0x2481
#define VR_CTRL_VR_ULLDO4_VSET_VR_ULLDO4_VSET_SHIFT                              0
#define VR_CTRL_VR_ULLDO4_VSET_VR_ULLDO4_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO4_VSET                     0x2482
#define VR_CTRL_SW_ULLDO4_VSET_SW_ULLDO4_VSET_SHIFT                              0
#define VR_CTRL_SW_ULLDO4_VSET_SW_ULLDO4_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO4_RAMPRATE_SW_VSET         0x2483
#define VR_CTRL_SW_ULLDO4_RAMPRATE_SW_VSET_SW_ULL4_RPRATE_SW_VSET_SHIFT          0
#define VR_CTRL_SW_ULLDO4_RAMPRATE_SW_VSET_SW_ULL4_RPRATE_SW_VSET_MASK           0x0000007f
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_1              0x2484
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_1_SW_ULLDO4_RAMPUP_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_1_SW_ULLDO4_RAMPUP_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_1_SW_ULLDO4_RAMPUP_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_1_SW_ULLDO4_RAMPUP_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_2              0x2485
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_2_SW_ULLDO4_RAMPDN_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_2_SW_ULLDO4_RAMPDN_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_2_SW_ULLDO4_RAMPDN_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_2_SW_ULLDO4_RAMPDN_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3              0x2486
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TUP_END_SHIFT                    0
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TUP_END_MASK                     0x00000003
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TUP_PRE_SHIFT                    2
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TUP_PRE_MASK                     0x0000000c
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TDN_END_SHIFT                    4
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TDN_END_MASK                     0x00000030
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TDN_PRE_SHIFT                    6
#define VR_CTRL_SW_ULLDO4_RAMP_CTRL_3_SW_ULLDO4_TDN_PRE_MASK                     0x000000c0
#define VR_CTRL_VR_ULLDO4_RAMP_CSR                 0x2487
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_SW_ULLDO4_RAMP_BK_CLR_SHIFT                   0
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_SW_ULLDO4_RAMP_BYPASS_SHIFT                   1
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_SW_ULLDO4_RAMP_BYPASS_MASK                    0x00000002
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_VR_ULLDO4_RAMP_STAT_SHIFT                     2
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_VR_ULLDO4_RAMP_STAT_MASK                      0x0000000c
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_VR_ULLDO4_RAMP_BK_SHIFT                       4
#define VR_CTRL_VR_ULLDO4_RAMP_CSR_VR_ULLDO4_RAMP_BK_MASK                        0x000000f0
#define VR_CTRL_ULLDO5_PWR_REG                     0x2488
#define VR_CTRL_ULLDO5_PWR_REG_SW_ULLDO5_PWR_EN_SHIFT                            0
#define VR_CTRL_ULLDO5_PWR_REG_SW_ULLDO5_PWR_EN_MASK                             0x00000001
#define VR_CTRL_ULLDO5_PWR_REG_VR_ULLDO5_EN_SHIFT                                7
#define VR_CTRL_ULLDO5_PWR_REG_VR_ULLDO5_EN_MASK                                 0x00000080
#define VR_CTRL_SW_ULLDO5_PWR_CTRL                 0x2489
#define VR_CTRL_SW_ULLDO5_PWR_CTRL_SW_ULL5_VSET_PONMOD_EN_SHIFT                  0
#define VR_CTRL_SW_ULLDO5_PWR_CTRL_SW_ULL5_VSET_PONMOD_EN_MASK                   0x00000001
#define VR_CTRL_VR_ULLDO5_VSET                     0x248a
#define VR_CTRL_VR_ULLDO5_VSET_VR_ULLDO5_VSET_SHIFT                              0
#define VR_CTRL_VR_ULLDO5_VSET_VR_ULLDO5_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO5_VSET                     0x248b
#define VR_CTRL_SW_ULLDO5_VSET_SW_ULLDO5_VSET_SHIFT                              0
#define VR_CTRL_SW_ULLDO5_VSET_SW_ULLDO5_VSET_MASK                               0x0000007f
#define VR_CTRL_SW_ULLDO5_RAMPRATE_SW_VSET         0x248c
#define VR_CTRL_SW_ULLDO5_RAMPRATE_SW_VSET_SW_ULL5_RPRATE_SW_VSET_SHIFT          0
#define VR_CTRL_SW_ULLDO5_RAMPRATE_SW_VSET_SW_ULL5_RPRATE_SW_VSET_MASK           0x0000007f
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_1              0x248d
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_1_SW_ULLDO5_RAMPUP_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_1_SW_ULLDO5_RAMPUP_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_1_SW_ULLDO5_RAMPUP_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_1_SW_ULLDO5_RAMPUP_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_2              0x248e
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_2_SW_ULLDO5_RAMPDN_SP1_SHIFT                 0
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_2_SW_ULLDO5_RAMPDN_SP1_MASK                  0x00000007
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_2_SW_ULLDO5_RAMPDN_SP2_SHIFT                 3
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_2_SW_ULLDO5_RAMPDN_SP2_MASK                  0x00000038
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3              0x248f
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TUP_END_SHIFT                    0
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TUP_END_MASK                     0x00000003
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TUP_PRE_SHIFT                    2
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TUP_PRE_MASK                     0x0000000c
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TDN_END_SHIFT                    4
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TDN_END_MASK                     0x00000030
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TDN_PRE_SHIFT                    6
#define VR_CTRL_SW_ULLDO5_RAMP_CTRL_3_SW_ULLDO5_TDN_PRE_MASK                     0x000000c0
#define VR_CTRL_VR_ULLDO5_RAMP_CSR                 0x2490
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_SW_ULLDO5_RAMP_BK_CLR_SHIFT                   0
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_SW_ULLDO5_RAMP_BYPASS_SHIFT                   1
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_SW_ULLDO5_RAMP_BYPASS_MASK                    0x00000002
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_VR_ULLDO5_RAMP_STAT_SHIFT                     2
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_VR_ULLDO5_RAMP_STAT_MASK                      0x0000000c
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_VR_ULLDO5_RAMP_BK_SHIFT                       4
#define VR_CTRL_VR_ULLDO5_RAMP_CSR_VR_ULLDO5_RAMP_BK_MASK                        0x000000f0
#define VR_CTRL_LLDO1_PWR_REG                      0x2491
#define VR_CTRL_LLDO1_PWR_REG_SW_LLDO1_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO1_PWR_REG_SW_LLDO1_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO1_PWR_REG_VR_LLDO1_EN_SHIFT                                  7
#define VR_CTRL_LLDO1_PWR_REG_VR_LLDO1_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO1_VSET                      0x2492
#define VR_CTRL_VR_LLDO1_VSET_VR_LLDO1_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO1_VSET_VR_LLDO1_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO1_VSET                      0x2493
#define VR_CTRL_SW_LLDO1_VSET_SW_LLDO1_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO1_VSET_SW_LLDO1_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO2_PWR_REG                      0x2494
#define VR_CTRL_LLDO2_PWR_REG_SW_LLDO2_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO2_PWR_REG_SW_LLDO2_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO2_PWR_REG_VR_LLDO2_EN_SHIFT                                  7
#define VR_CTRL_LLDO2_PWR_REG_VR_LLDO2_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO2_VSET                      0x2495
#define VR_CTRL_VR_LLDO2_VSET_VR_LLDO2_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO2_VSET_VR_LLDO2_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO2_VSET                      0x2496
#define VR_CTRL_SW_LLDO2_VSET_SW_LLDO2_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO2_VSET_SW_LLDO2_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO7_PWR_REG                      0x2497
#define VR_CTRL_LLDO7_PWR_REG_SW_LLDO7_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO7_PWR_REG_SW_LLDO7_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO7_PWR_REG_VR_LLDO7_EN_SHIFT                                  7
#define VR_CTRL_LLDO7_PWR_REG_VR_LLDO7_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO7_VSET                      0x2498
#define VR_CTRL_VR_LLDO7_VSET_VR_LLDO7_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO7_VSET_VR_LLDO7_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO7_VSET                      0x2499
#define VR_CTRL_SW_LLDO7_VSET_SW_LLDO7_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO7_VSET_SW_LLDO7_VSET_MASK                                 0x0000007f
#define VR_CTRL_LLDO8_PWR_REG                      0x249a
#define VR_CTRL_LLDO8_PWR_REG_SW_LLDO8_PWR_EN_SHIFT                              0
#define VR_CTRL_LLDO8_PWR_REG_SW_LLDO8_PWR_EN_MASK                               0x00000001
#define VR_CTRL_LLDO8_PWR_REG_VR_LLDO8_EN_SHIFT                                  7
#define VR_CTRL_LLDO8_PWR_REG_VR_LLDO8_EN_MASK                                   0x00000080
#define VR_CTRL_VR_LLDO8_VSET                      0x249b
#define VR_CTRL_VR_LLDO8_VSET_VR_LLDO8_VSET_SHIFT                                0
#define VR_CTRL_VR_LLDO8_VSET_VR_LLDO8_VSET_MASK                                 0x0000007f
#define VR_CTRL_SW_LLDO8_VSET                      0x249c
#define VR_CTRL_SW_LLDO8_VSET_SW_LLDO8_VSET_SHIFT                                0
#define VR_CTRL_SW_LLDO8_VSET_SW_LLDO8_VSET_MASK                                 0x0000007f
#define VR_CTRL_MLDO2_PWR_REG                      0x249d
#define VR_CTRL_MLDO2_PWR_REG_SW_MLDO2_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO2_PWR_REG_SW_MLDO2_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO2_PWR_REG_VR_MLDO2_EN_SHIFT                                  7
#define VR_CTRL_MLDO2_PWR_REG_VR_MLDO2_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO2_VSET                      0x249e
#define VR_CTRL_VR_MLDO2_VSET_VR_MLDO2_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO2_VSET_VR_MLDO2_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO2_VSET                      0x249f
#define VR_CTRL_SW_MLDO2_VSET_SW_MLDO2_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO2_VSET_SW_MLDO2_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO2_TIMEOUT_CFG               0x24a0
#define VR_CTRL_SW_MLDO2_TIMEOUT_CFG_SW_MLDO2_TIMEOUT_CFG_SHIFT                  0
#define VR_CTRL_SW_MLDO2_TIMEOUT_CFG_SW_MLDO2_TIMEOUT_CFG_MASK                   0x00000003
#define VR_CTRL_SW_MLDO2_TIMEOUT_CFG_SW_MLDO2_AUTO_OFF_EN_SHIFT                  2
#define VR_CTRL_SW_MLDO2_TIMEOUT_CFG_SW_MLDO2_AUTO_OFF_EN_MASK                   0x00000004
#define VR_CTRL_MLDO3_PWR_REG                      0x24a1
#define VR_CTRL_MLDO3_PWR_REG_SW_MLDO3_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO3_PWR_REG_SW_MLDO3_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO3_PWR_REG_VR_MLDO3_EN_SHIFT                                  7
#define VR_CTRL_MLDO3_PWR_REG_VR_MLDO3_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO3_VSET                      0x24a2
#define VR_CTRL_VR_MLDO3_VSET_VR_MLDO3_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO3_VSET_VR_MLDO3_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO3_VSET                      0x24a3
#define VR_CTRL_SW_MLDO3_VSET_SW_MLDO3_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO3_VSET_SW_MLDO3_VSET_MASK                                 0x0000003f
#define VR_CTRL_MLDO8_PWR_REG                      0x24a4
#define VR_CTRL_MLDO8_PWR_REG_SW_MLDO8_PWR_EN_SHIFT                              0
#define VR_CTRL_MLDO8_PWR_REG_SW_MLDO8_PWR_EN_MASK                               0x00000001
#define VR_CTRL_MLDO8_PWR_REG_VR_MLDO8_EN_SHIFT                                  7
#define VR_CTRL_MLDO8_PWR_REG_VR_MLDO8_EN_MASK                                   0x00000080
#define VR_CTRL_VR_MLDO8_VSET                      0x24a5
#define VR_CTRL_VR_MLDO8_VSET_VR_MLDO8_VSET_SHIFT                                0
#define VR_CTRL_VR_MLDO8_VSET_VR_MLDO8_VSET_MASK                                 0x0000003f
#define VR_CTRL_SW_MLDO8_VSET                      0x24a6
#define VR_CTRL_SW_MLDO8_VSET_SW_MLDO8_VSET_SHIFT                                0
#define VR_CTRL_SW_MLDO8_VSET_SW_MLDO8_VSET_MASK                                 0x0000003f
#define VR_CTRL_LDO_XO_PWR_REG                     0x24a7
#define VR_CTRL_LDO_XO_PWR_REG_SW_LDO_XO_PWR_EN_SHIFT                            0
#define VR_CTRL_LDO_XO_PWR_REG_SW_LDO_XO_PWR_EN_MASK                             0x00000001
#define VR_CTRL_LDO_XO_PWR_REG_VR_LDO_XO_EN_SHIFT                                7
#define VR_CTRL_LDO_XO_PWR_REG_VR_LDO_XO_EN_MASK                                 0x00000080
#define VR_CTRL_SW_LDO_XO_VSET0                    0x24a8
#define VR_CTRL_SW_LDO_XO_VSET0_SW_LDO_XO_VSET0_SHIFT                            0
#define VR_CTRL_SW_LDO_XO_VSET0_SW_LDO_XO_VSET0_MASK                             0x00000007
#define VR_CTRL_VR_LDO_XO_VSET1                    0x24a9
#define VR_CTRL_VR_LDO_XO_VSET1_VR_LDO_XO_VSET_SHIFT                             0
#define VR_CTRL_VR_LDO_XO_VSET1_VR_LDO_XO_VSET_MASK                              0x00000007
#define VR_CTRL_SW_LDO_XO_VSET1                    0x24aa
#define VR_CTRL_SW_LDO_XO_VSET1_SW_LDO_XO_VSET1_SHIFT                            0
#define VR_CTRL_SW_LDO_XO_VSET1_SW_LDO_XO_VSET1_MASK                             0x00000007
#define VR_CTRL_SW_XO_CORE_DRV_RG                  0x24ab
#define VR_CTRL_SW_XO_CORE_DRV_RG_SW_XO_CORE_DRV_RG0_SHIFT                       0
#define VR_CTRL_SW_XO_CORE_DRV_RG_SW_XO_CORE_DRV_RG0_MASK                        0x0000000f
#define VR_CTRL_SW_XO_CORE_DRV_RG_SW_XO_CORE_DRV_RG1_SHIFT                       4
#define VR_CTRL_SW_XO_CORE_DRV_RG_SW_XO_CORE_DRV_RG1_MASK                        0x000000f0
#define VR_CTRL_SW_XO_CORE_FST_CNT                 0x24ac
#define VR_CTRL_VR_XO_CORE_CTRLSTAT                0x24ad
#define VR_CTRL_VR_XO_CORE_CTRLSTAT_VR_XO_CORE_FST_SETTLE_SHIFT                  0
#define VR_CTRL_VR_XO_CORE_CTRLSTAT_VR_XO_CORE_FST_SETTLE_MASK                   0x00000001
#define VR_CTRL_VR_XO_CORE_CTRLSTAT_VR_XO_CORE_EN_SHIFT                          1
#define VR_CTRL_VR_XO_CORE_CTRLSTAT_VR_XO_CORE_EN_MASK                           0x00000002
#define VR_CTRL_LDO_BUF_PWR_REG                    0x24ae
#define VR_CTRL_LDO_BUF_PWR_REG_SW_LDO_BUF_PWR_EN_SHIFT                          0
#define VR_CTRL_LDO_BUF_PWR_REG_SW_LDO_BUF_PWR_EN_MASK                           0x00000001
#define VR_CTRL_LDO_BUF_PWR_REG_VR_LDO_BUF_EN_SHIFT                              7
#define VR_CTRL_LDO_BUF_PWR_REG_VR_LDO_BUF_EN_MASK                               0x00000080
#define VR_CTRL_VR_LDO_BUF_VSET                    0x24af
#define VR_CTRL_VR_LDO_BUF_VSET_VR_LDO_BUF_VSET_SHIFT                            0
#define VR_CTRL_VR_LDO_BUF_VSET_VR_LDO_BUF_VSET_MASK                             0x00000007
#define VR_CTRL_SW_LDO_BUF_VSET                    0x24b0
#define VR_CTRL_SW_LDO_BUF_VSET_SW_LDO_BUF_VSET_SHIFT                            0
#define VR_CTRL_SW_LDO_BUF_VSET_SW_LDO_BUF_VSET_MASK                             0x00000007
#define VR_CTRL_LDO_PMUH_PWR_REG                   0x24b1
#define VR_CTRL_LDO_PMUH_PWR_REG_SW_LDO_PMUH_PWR_EN_SHIFT                        0
#define VR_CTRL_LDO_PMUH_PWR_REG_SW_LDO_PMUH_PWR_EN_MASK                         0x00000001
#define VR_CTRL_LDO_PMUH_PWR_REG_VR_LDO_PMUH_EN_SHIFT                            7
#define VR_CTRL_LDO_PMUH_PWR_REG_VR_LDO_PMUH_EN_MASK                             0x00000080
#define VR_CTRL_VR_LDO_PMUH_VSET                   0x24b2
#define VR_CTRL_VR_LDO_PMUH_VSET_VR_LDO_PMUH_VSET_SHIFT                          0
#define VR_CTRL_VR_LDO_PMUH_VSET_VR_LDO_PMUH_VSET_MASK                           0x0000000f
#define VR_CTRL_SW_LDO_PMUH_VSET                   0x24b3
#define VR_CTRL_SW_LDO_PMUH_VSET_SW_LDO_PMUH_VSET_SHIFT                          0
#define VR_CTRL_SW_LDO_PMUH_VSET_SW_LDO_PMUH_VSET_MASK                           0x0000000f
#define VR_CTRL_VR_LDO_PMU_VSET                    0x24b4
#define VR_CTRL_VR_LDO_PMU_VSET_VR_LDO_PMU_VSET_SHIFT                            0
#define VR_CTRL_VR_LDO_PMU_VSET_VR_LDO_PMU_VSET_MASK                             0x0000000f
#define VR_CTRL_SW_LDO_PMU_VSET                    0x24b5
#define VR_CTRL_SW_LDO_PMU_VSET_SW_LDO_PMU_VSET_SHIFT                            0
#define VR_CTRL_SW_LDO_PMU_VSET_SW_LDO_PMU_VSET_MASK                             0x0000000f
#define VR_CTRL_SW_POWER_UNLOCK                    0x24b6
#define VR_CTRL_SW_POWER_UNLOCK_SW_POWER_UNLOCK_SHIFT                            0
#define VR_CTRL_SW_POWER_UNLOCK_SW_POWER_UNLOCK_MASK                             0x00000001
#define VR_CTRL_VR_TL_BIT6_MASK_0                  0x24b7
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK1_GLB_LP_MASK_SHIFT                     0
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK1_GLB_LP_MASK_MASK                      0x00000001
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK2_GLB_LP_MASK_SHIFT                     1
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK2_GLB_LP_MASK_MASK                      0x00000002
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK3_GLB_LP_MASK_SHIFT                     2
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK3_GLB_LP_MASK_MASK                      0x00000004
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK4_GLB_LP_MASK_SHIFT                     3
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK4_GLB_LP_MASK_MASK                      0x00000008
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK5_GLB_LP_MASK_SHIFT                     4
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK5_GLB_LP_MASK_MASK                      0x00000010
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK6_GLB_LP_MASK_SHIFT                     5
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK6_GLB_LP_MASK_MASK                      0x00000020
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK7_GLB_LP_MASK_SHIFT                     6
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK7_GLB_LP_MASK_MASK                      0x00000040
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK8_GLB_LP_MASK_SHIFT                     7
#define VR_CTRL_VR_TL_BIT6_MASK_0_SW_BUCK8_GLB_LP_MASK_MASK                      0x00000080
#define VR_CTRL_VR_TL_BIT6_MASK_1                  0x24b8
#define VR_CTRL_VR_TL_BIT6_MASK_1_SW_BUCK9_GLB_LP_MASK_SHIFT                     0
#define VR_CTRL_VR_TL_BIT6_MASK_1_SW_BUCK9_GLB_LP_MASK_MASK                      0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo3_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo3_en     :  1;
    } reg;
} vr_ctrl_lldo3_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo3_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo3_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo4_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo4_en     :  1;
    } reg;
} vr_ctrl_lldo4_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo4_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo4_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo5_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo5_en     :  1;
    } reg;
} vr_ctrl_lldo5_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo5_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo5_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo6_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo6_en     :  1;
    } reg;
} vr_ctrl_lldo6_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo6_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo6_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo9_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo9_en     :  1;
    } reg;
} vr_ctrl_lldo9_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo9_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo9_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo1_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo1_en     :  1;
    } reg;
} vr_ctrl_mldo1_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo1_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo1_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo4_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo4_en     :  1;
    } reg;
} vr_ctrl_mldo4_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo4_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo4_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo5_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo5_en     :  1;
    } reg;
} vr_ctrl_mldo5_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo5_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo5_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo6_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo6_en     :  1;
    } reg;
} vr_ctrl_mldo6_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo6_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo6_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo7_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo7_en     :  1;
    } reg;
} vr_ctrl_mldo7_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo7_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo7_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo9_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo9_en     :  1;
    } reg;
} vr_ctrl_mldo9_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo9_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo9_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo1_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo1_en     :  1;
    } reg;
} vr_ctrl_hldo1_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo1_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo1_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo2_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo2_en     :  1;
    } reg;
} vr_ctrl_hldo2_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo2_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo2_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo3_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo3_en     :  1;
    } reg;
} vr_ctrl_hldo3_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo3_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo3_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo4_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo4_en     :  1;
    } reg;
} vr_ctrl_hldo4_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo4_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo4_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo5_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo5_en     :  1;
    } reg;
} vr_ctrl_hldo5_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo5_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo5_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo6_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo6_en     :  1;
    } reg;
} vr_ctrl_hldo6_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo6_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo6_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo7_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo7_en     :  1;
    } reg;
} vr_ctrl_hldo7_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo7_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo7_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo8_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_hldo8_en     :  1;
    } reg;
} vr_ctrl_hldo8_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo8_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_vr_hldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_hldo8_vset :  5;
        unsigned int reserved_0    :  3;
    } reg;
} vr_ctrl_sw_hldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_coul_pwr_en :  1;
        unsigned int reserved_0         :  6;
        unsigned int vr_ldo_coul_en     :  1;
    } reg;
} vr_ctrl_ldo_coul_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_coul_vset :  3;
        unsigned int reserved_0       :  5;
    } reg;
} vr_ctrl_vr_ldo_coul_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_coul_vset :  3;
        unsigned int reserved_0       :  5;
    } reg;
} vr_ctrl_sw_ldo_coul_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_adc_pwr_en :  1;
        unsigned int reserved_0        :  6;
        unsigned int vr_ldo_adc_en     :  1;
    } reg;
} vr_ctrl_ldo_adc_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_adc_vset :  4;
        unsigned int reserved_0      :  4;
    } reg;
} vr_ctrl_vr_ldo_adc_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_adc_vset :  4;
        unsigned int reserved_0      :  4;
    } reg;
} vr_ctrl_sw_ldo_adc_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_sst_end :  1;
        unsigned int vr_buck2_sst_end :  1;
        unsigned int vr_buck3_sst_end :  1;
        unsigned int vr_buck4_sst_end :  1;
        unsigned int vr_buck5_sst_end :  1;
        unsigned int vr_buck6_sst_end :  1;
        unsigned int vr_buck7_sst_end :  1;
        unsigned int vr_buck8_sst_end :  1;
    } reg;
} vr_ctrl_vr_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_sst_end  :  1;
        unsigned int vr_ulldo1_sst_end :  1;
        unsigned int vr_ulldo2_sst_end :  1;
        unsigned int vr_ulldo3_sst_end :  1;
        unsigned int vr_ulldo4_sst_end :  1;
        unsigned int vr_ulldo5_sst_end :  1;
        unsigned int vr_lldo1_sst_end  :  1;
        unsigned int vr_lldo2_sst_end  :  1;
    } reg;
} vr_ctrl_vr_debug_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo3_sst_end :  1;
        unsigned int vr_lldo4_sst_end :  1;
        unsigned int vr_lldo5_sst_end :  1;
        unsigned int vr_lldo6_sst_end :  1;
        unsigned int vr_lldo7_sst_end :  1;
        unsigned int vr_lldo8_sst_end :  1;
        unsigned int vr_lldo9_sst_end :  1;
        unsigned int vr_mldo1_sst_end :  1;
    } reg;
} vr_ctrl_vr_debug_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo2_sst_end :  1;
        unsigned int vr_mldo3_sst_end :  1;
        unsigned int vr_mldo4_sst_end :  1;
        unsigned int vr_mldo5_sst_end :  1;
        unsigned int vr_mldo6_sst_end :  1;
        unsigned int vr_mldo7_sst_end :  1;
        unsigned int vr_mldo8_sst_end :  1;
        unsigned int vr_mldo9_sst_end :  1;
    } reg;
} vr_ctrl_vr_debug_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_hldo1_sst_end :  1;
        unsigned int vr_hldo2_sst_end :  1;
        unsigned int vr_hldo3_sst_end :  1;
        unsigned int vr_hldo4_sst_end :  1;
        unsigned int vr_hldo5_sst_end :  1;
        unsigned int vr_hldo6_sst_end :  1;
        unsigned int vr_hldo7_sst_end :  1;
        unsigned int vr_hldo8_sst_end :  1;
    } reg;
} vr_ctrl_vr_debug_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_xo_sst_end   :  1;
        unsigned int vr_ldo_buf_sst_end  :  1;
        unsigned int vr_ldo_coul_sst_end :  1;
        unsigned int vr_ldo_adc_sst_end  :  1;
        unsigned int vr_ldo_pmuh_sst_end :  1;
        unsigned int reserved_0          :  3;
    } reg;
} vr_ctrl_vr_debug_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ref_en      :  1;
        unsigned int vr_ref_sst_end :  1;
        unsigned int vr_ref_res_sw  :  1;
        unsigned int vr_ref_thsd_en :  1;
        unsigned int reserved_0     :  4;
    } reg;
} vr_ctrl_vr_debug_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_abn_int_raw :  1;
        unsigned int vr_buck2_abn_int_raw :  1;
        unsigned int vr_buck3_abn_int_raw :  1;
        unsigned int vr_buck4_abn_int_raw :  1;
        unsigned int vr_buck5_abn_int_raw :  1;
        unsigned int vr_buck6_abn_int_raw :  1;
        unsigned int vr_buck7_abn_int_raw :  1;
        unsigned int vr_buck8_abn_int_raw :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_abn_int_raw :  1;
        unsigned int vr_buck2_abn_int_raw :  1;
        unsigned int vr_buck3_abn_int_raw :  1;
        unsigned int vr_buck4_abn_int_raw :  1;
        unsigned int vr_buck5_abn_int_raw :  1;
        unsigned int vr_buck6_abn_int_raw :  1;
        unsigned int vr_buck7_abn_int_raw :  1;
        unsigned int vr_buck8_abn_int_raw :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_abn_int_mask :  1;
        unsigned int vr_buck2_abn_int_mask :  1;
        unsigned int vr_buck3_abn_int_mask :  1;
        unsigned int vr_buck4_abn_int_mask :  1;
        unsigned int vr_buck5_abn_int_mask :  1;
        unsigned int vr_buck6_abn_int_mask :  1;
        unsigned int vr_buck7_abn_int_mask :  1;
        unsigned int vr_buck8_abn_int_mask :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_abn_int_status :  1;
        unsigned int vr_buck2_abn_int_status :  1;
        unsigned int vr_buck3_abn_int_status :  1;
        unsigned int vr_buck4_abn_int_status :  1;
        unsigned int vr_buck5_abn_int_status :  1;
        unsigned int vr_buck6_abn_int_status :  1;
        unsigned int vr_buck7_abn_int_status :  1;
        unsigned int vr_buck8_abn_int_status :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_abn_int_raw         :  1;
        unsigned int vr_ulldo1_abn_int_raw        :  1;
        unsigned int vr_ulldo4_abn_int_raw        :  1;
        unsigned int vr_ulldo5_abn_int_raw        :  1;
        unsigned int vr_ptr_advance_int_raw       :  1;
        unsigned int vr_ptr_timeout_int_raw       :  1;
        unsigned int vr_mldo2_pon_timeout_int_raw :  1;
        unsigned int reserved_0                   :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_abn_int_raw         :  1;
        unsigned int vr_ulldo1_abn_int_raw        :  1;
        unsigned int vr_ulldo4_abn_int_raw        :  1;
        unsigned int vr_ulldo5_abn_int_raw        :  1;
        unsigned int vr_ptr_advance_int_raw       :  1;
        unsigned int vr_ptr_timeout_int_raw       :  1;
        unsigned int vr_mldo2_pon_timeout_int_raw :  1;
        unsigned int reserved_0                   :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_abn_int_mask         :  1;
        unsigned int vr_ulldo1_abn_int_mask        :  1;
        unsigned int vr_ulldo4_abn_int_mask        :  1;
        unsigned int vr_ulldo5_abn_int_mask        :  1;
        unsigned int vr_ptr_advance_int_mask       :  1;
        unsigned int vr_ptr_timeout_int_mask       :  1;
        unsigned int vr_mldo2_pon_timeout_int_mask :  1;
        unsigned int reserved_0                    :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_abn_int_status         :  1;
        unsigned int vr_ulldo1_abn_int_status        :  1;
        unsigned int vr_ulldo4_abn_int_status        :  1;
        unsigned int vr_ulldo5_abn_int_status        :  1;
        unsigned int vr_ptr_advance_int_status       :  1;
        unsigned int vr_ptr_timeout_int_status       :  1;
        unsigned int vr_mldo2_pon_timeout_int_status :  1;
        unsigned int reserved_0                      :  1;
    } reg;
} vr_ctrl_vrctrl_int1lvl_2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrctrl_int1lvl_i1_status :  1;
        unsigned int vrctrl_int1lvl_i2_status :  1;
        unsigned int reserved_0               :  6;
    } reg;
} vr_ctrl_vrctrl_int2lvl_1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck1_en     :  1;
    } reg;
} vr_ctrl_buck1_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck1_lp_en :  1;
    } reg;
} vr_ctrl_buck1_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b1_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck1_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck1_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_buck1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_buck1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b1_rprate_sw_vset :  7;
        unsigned int reserved_0           :  1;
    } reg;
} vr_ctrl_sw_buck1_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_rampup_sp1 :  3;
        unsigned int sw_buck1_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck1_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_rampdn_sp1 :  3;
        unsigned int sw_buck1_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck1_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_tup_end :  2;
        unsigned int sw_buck1_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck1_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_tdn_end :  3;
        unsigned int sw_buck1_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck1_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_ramp_bk_clr :  1;
        unsigned int sw_buck1_ramp_bypass :  1;
        unsigned int vr_buck1_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck1_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b1_entryecomd_chglp   :  1;
        unsigned int vr_b1_quitecomd_chglp    :  1;
        unsigned int vr_b1_entryecomd_chgvset :  1;
        unsigned int vr_b1_quitecomd_chgvset  :  1;
        unsigned int vr_buck1_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck1_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck2_en     :  1;
    } reg;
} vr_ctrl_buck2_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck2_lp_en :  1;
    } reg;
} vr_ctrl_buck2_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b2_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck2_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck2_vset :  8;
    } reg;
} vr_ctrl_vr_buck2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_vset :  8;
    } reg;
} vr_ctrl_sw_buck2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b2_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck2_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_rampup_sp1 :  3;
        unsigned int sw_buck2_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck2_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_rampdn_sp1 :  3;
        unsigned int sw_buck2_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck2_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_tup_end :  2;
        unsigned int sw_buck2_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck2_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_tdn_end :  3;
        unsigned int sw_buck2_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck2_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck2_ramp_bk_clr :  1;
        unsigned int sw_buck2_ramp_bypass :  1;
        unsigned int vr_buck2_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck2_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b2_entryecomd_chglp   :  1;
        unsigned int vr_b2_quitecomd_chglp    :  1;
        unsigned int vr_b2_entryecomd_chgvset :  1;
        unsigned int vr_b2_quitecomd_chgvset  :  1;
        unsigned int vr_buck2_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck2_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck3_en     :  1;
    } reg;
} vr_ctrl_buck3_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck3_lp_en :  1;
    } reg;
} vr_ctrl_buck3_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b3_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck3_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck3_vset :  8;
    } reg;
} vr_ctrl_vr_buck3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_vset :  8;
    } reg;
} vr_ctrl_sw_buck3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b3_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck3_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_rampup_sp1 :  3;
        unsigned int sw_buck3_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck3_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_rampdn_sp1 :  3;
        unsigned int sw_buck3_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck3_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_tup_end :  2;
        unsigned int sw_buck3_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck3_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_tdn_end :  3;
        unsigned int sw_buck3_tdn_pre :  2;
        unsigned int reserved_0       :  3;
    } reg;
} vr_ctrl_sw_buck3_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_vok_en     :  1;
        unsigned int sw_buck3_pg_en      :  1;
        unsigned int sw_b3_pgvok_byp_dbg :  1;
        unsigned int reserved_0          :  5;
    } reg;
} vr_ctrl_sw_buck3_pgvok_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck3_ramp_bk_clr :  1;
        unsigned int sw_buck3_ramp_bypass :  1;
        unsigned int vr_buck3_ramp_stat   :  3;
        unsigned int reserved_0           :  3;
    } reg;
} vr_ctrl_vr_buck3_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b3_entryecomd_chglp   :  1;
        unsigned int vr_b3_quitecomd_chglp    :  1;
        unsigned int vr_b3_entryecomd_chgvset :  1;
        unsigned int vr_b3_quitecomd_chgvset  :  1;
        unsigned int vr_buck3_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck3_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b3_ptr_timeout_cfg :  1;
        unsigned int sw_b3_ptr_bypass      :  1;
        unsigned int vr_b3_ptr_timeout_evt :  1;
        unsigned int vr_b3_ptr_advance_evt :  1;
        unsigned int reserved_0            :  4;
    } reg;
} vr_ctrl_vr_buck3_ptr_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck4_en     :  1;
    } reg;
} vr_ctrl_buck4_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck4_lp_en :  1;
    } reg;
} vr_ctrl_buck4_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b4_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck4_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck4_vset :  8;
    } reg;
} vr_ctrl_vr_buck4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_vset :  8;
    } reg;
} vr_ctrl_sw_buck4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b4_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck4_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_rampup_sp1 :  3;
        unsigned int sw_buck4_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck4_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_rampdn_sp1 :  3;
        unsigned int sw_buck4_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck4_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_tup_end :  2;
        unsigned int sw_buck4_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck4_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_tdn_end :  3;
        unsigned int sw_buck4_tdn_pre :  2;
        unsigned int reserved_0       :  3;
    } reg;
} vr_ctrl_sw_buck4_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck4_ramp_bk_clr :  1;
        unsigned int sw_buck4_ramp_bypass :  1;
        unsigned int vr_buck4_ramp_stat   :  3;
        unsigned int reserved_0           :  3;
    } reg;
} vr_ctrl_vr_buck4_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b4_entryecomd_chglp   :  1;
        unsigned int vr_b4_quitecomd_chglp    :  1;
        unsigned int vr_b4_entryecomd_chgvset :  1;
        unsigned int vr_b4_quitecomd_chgvset  :  1;
        unsigned int vr_buck4_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck4_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b4_ptr_timeout_cfg :  1;
        unsigned int sw_b4_ptr_bypass      :  1;
        unsigned int vr_b4_ptr_timeout_evt :  1;
        unsigned int vr_b4_ptr_advance_evt :  1;
        unsigned int reserved_0            :  4;
    } reg;
} vr_ctrl_vr_buck4_ptr_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck5_en     :  1;
    } reg;
} vr_ctrl_buck5_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck5_lp_en :  1;
    } reg;
} vr_ctrl_buck5_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b5_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck5_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck5_vset :  8;
    } reg;
} vr_ctrl_vr_buck5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_vset :  8;
    } reg;
} vr_ctrl_sw_buck5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b5_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck5_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_rampup_sp1 :  3;
        unsigned int sw_buck5_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck5_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_rampdn_sp1 :  3;
        unsigned int sw_buck5_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck5_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_tup_end :  2;
        unsigned int sw_buck5_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck5_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_tdn_end :  3;
        unsigned int sw_buck5_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck5_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck5_ramp_bk_clr :  1;
        unsigned int sw_buck5_ramp_bypass :  1;
        unsigned int vr_buck5_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck5_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b5_entryecomd_chglp   :  1;
        unsigned int vr_b5_quitecomd_chglp    :  1;
        unsigned int vr_b5_entryecomd_chgvset :  1;
        unsigned int vr_b5_quitecomd_chgvset  :  1;
        unsigned int vr_buck5_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck5_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck6_en     :  1;
    } reg;
} vr_ctrl_buck6_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck6_lp_en :  1;
    } reg;
} vr_ctrl_buck6_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b6_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck6_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck6_vset :  8;
    } reg;
} vr_ctrl_vr_buck6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_vset :  8;
    } reg;
} vr_ctrl_sw_buck6_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b6_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck6_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_rampup_sp1 :  3;
        unsigned int sw_buck6_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck6_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_rampdn_sp1 :  3;
        unsigned int sw_buck6_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck6_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_tup_end :  2;
        unsigned int sw_buck6_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck6_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_tdn_end :  3;
        unsigned int sw_buck6_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck6_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck6_ramp_bk_clr :  1;
        unsigned int sw_buck6_ramp_bypass :  1;
        unsigned int vr_buck6_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck6_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b6_entryecomd_chglp   :  1;
        unsigned int vr_b6_quitecomd_chglp    :  1;
        unsigned int vr_b6_entryecomd_chgvset :  1;
        unsigned int vr_b6_quitecomd_chgvset  :  1;
        unsigned int vr_buck6_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck6_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck7_en     :  1;
    } reg;
} vr_ctrl_buck7_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck7_lp_en :  1;
    } reg;
} vr_ctrl_buck7_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b7_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck7_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck7_vset :  8;
    } reg;
} vr_ctrl_vr_buck7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_vset :  8;
    } reg;
} vr_ctrl_sw_buck7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b7_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck7_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_rampup_sp1 :  3;
        unsigned int sw_buck7_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck7_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_rampdn_sp1 :  3;
        unsigned int sw_buck7_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck7_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_tup_end :  2;
        unsigned int sw_buck7_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck7_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_tdn_end :  3;
        unsigned int sw_buck7_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck7_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck7_ramp_bk_clr :  1;
        unsigned int sw_buck7_ramp_bypass :  1;
        unsigned int vr_buck7_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck7_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b7_entryecomd_chglp   :  1;
        unsigned int vr_b7_quitecomd_chglp    :  1;
        unsigned int vr_b7_entryecomd_chgvset :  1;
        unsigned int vr_b7_quitecomd_chgvset  :  1;
        unsigned int vr_buck7_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck7_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck8_en     :  1;
    } reg;
} vr_ctrl_buck8_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck8_lp_en :  1;
    } reg;
} vr_ctrl_buck8_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b8_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck8_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck8_vset :  8;
    } reg;
} vr_ctrl_vr_buck8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_vset :  8;
    } reg;
} vr_ctrl_sw_buck8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b8_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck8_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_rampup_sp1 :  3;
        unsigned int sw_buck8_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck8_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_rampdn_sp1 :  3;
        unsigned int sw_buck8_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck8_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_tup_end :  2;
        unsigned int sw_buck8_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck8_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_tdn_end :  3;
        unsigned int sw_buck8_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck8_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_vok_en     :  1;
        unsigned int sw_buck8_pg_en      :  1;
        unsigned int sw_b8_pgvok_byp_dbg :  1;
        unsigned int reserved_0          :  5;
    } reg;
} vr_ctrl_sw_buck8_pgvok_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck8_ramp_bk_clr :  1;
        unsigned int sw_buck8_ramp_bypass :  1;
        unsigned int vr_buck8_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck8_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b8_entryecomd_chglp   :  1;
        unsigned int vr_b8_quitecomd_chglp    :  1;
        unsigned int vr_b8_entryecomd_chgvset :  1;
        unsigned int vr_b8_quitecomd_chgvset  :  1;
        unsigned int vr_buck8_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck8_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_buck9_en     :  1;
    } reg;
} vr_ctrl_buck9_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_lp_en :  1;
        unsigned int reserved_0     :  6;
        unsigned int vr_buck9_lp_en :  1;
    } reg;
} vr_ctrl_buck9_lp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b9_vset_ponmod_en :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_sw_buck9_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_buck9_vset :  8;
    } reg;
} vr_ctrl_vr_buck9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_vset :  8;
    } reg;
} vr_ctrl_sw_buck9_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_b9_rprate_sw_vset :  8;
    } reg;
} vr_ctrl_sw_buck9_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_rampup_sp1 :  3;
        unsigned int sw_buck9_rampup_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck9_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_rampdn_sp1 :  3;
        unsigned int sw_buck9_rampdn_sp2 :  3;
        unsigned int reserved_0          :  2;
    } reg;
} vr_ctrl_sw_buck9_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_tup_end :  2;
        unsigned int sw_buck9_tup_pre :  2;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_buck9_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_tdn_end :  3;
        unsigned int sw_buck9_tdn_pre :  3;
        unsigned int reserved_0       :  2;
    } reg;
} vr_ctrl_sw_buck9_ramp_ctrl_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_ramp_bk_clr :  1;
        unsigned int sw_buck9_ramp_bypass :  1;
        unsigned int vr_buck9_ramp_stat   :  2;
        unsigned int reserved_0           :  4;
    } reg;
} vr_ctrl_vr_buck9_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_b9_entryecomd_chglp   :  1;
        unsigned int vr_b9_quitecomd_chglp    :  1;
        unsigned int vr_b9_entryecomd_chgvset :  1;
        unsigned int vr_b9_quitecomd_chgvset  :  1;
        unsigned int vr_buck9_ramp_bk         :  4;
    } reg;
} vr_ctrl_vr_buck9_debug_evt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ulldo1_en     :  1;
    } reg;
} vr_ctrl_ulldo1_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull1_vset_ponmod_en :  1;
        unsigned int reserved_0             :  7;
    } reg;
} vr_ctrl_sw_ulldo1_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ulldo1_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_vr_ulldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_sw_ulldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull1_rprate_sw_vset :  7;
        unsigned int reserved_0             :  1;
    } reg;
} vr_ctrl_sw_ulldo1_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_rampup_sp1 :  3;
        unsigned int sw_ulldo1_rampup_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo1_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_rampdn_sp1 :  3;
        unsigned int sw_ulldo1_rampdn_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo1_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_tup_end :  2;
        unsigned int sw_ulldo1_tup_pre :  2;
        unsigned int sw_ulldo1_tdn_end :  2;
        unsigned int sw_ulldo1_tdn_pre :  2;
    } reg;
} vr_ctrl_sw_ulldo1_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo1_ramp_bk_clr :  1;
        unsigned int sw_ulldo1_ramp_bypass :  1;
        unsigned int vr_ulldo1_ramp_stat   :  2;
        unsigned int vr_ulldo1_ramp_bk     :  4;
    } reg;
} vr_ctrl_vr_ulldo1_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo2_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ulldo2_en     :  1;
    } reg;
} vr_ctrl_ulldo2_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ulldo2_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_vr_ulldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo2_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_sw_ulldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo3_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ulldo3_en     :  1;
    } reg;
} vr_ctrl_ulldo3_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ulldo3_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_vr_ulldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo3_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_sw_ulldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ulldo4_en     :  1;
    } reg;
} vr_ctrl_ulldo4_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull4_vset_ponmod_en :  1;
        unsigned int reserved_0             :  7;
    } reg;
} vr_ctrl_sw_ulldo4_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ulldo4_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_vr_ulldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_sw_ulldo4_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull4_rprate_sw_vset :  7;
        unsigned int reserved_0             :  1;
    } reg;
} vr_ctrl_sw_ulldo4_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_rampup_sp1 :  3;
        unsigned int sw_ulldo4_rampup_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo4_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_rampdn_sp1 :  3;
        unsigned int sw_ulldo4_rampdn_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo4_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_tup_end :  2;
        unsigned int sw_ulldo4_tup_pre :  2;
        unsigned int sw_ulldo4_tdn_end :  2;
        unsigned int sw_ulldo4_tdn_pre :  2;
    } reg;
} vr_ctrl_sw_ulldo4_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo4_ramp_bk_clr :  1;
        unsigned int sw_ulldo4_ramp_bypass :  1;
        unsigned int vr_ulldo4_ramp_stat   :  2;
        unsigned int vr_ulldo4_ramp_bk     :  4;
    } reg;
} vr_ctrl_vr_ulldo4_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ulldo5_en     :  1;
    } reg;
} vr_ctrl_ulldo5_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull5_vset_ponmod_en :  1;
        unsigned int reserved_0             :  7;
    } reg;
} vr_ctrl_sw_ulldo5_pwr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ulldo5_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_vr_ulldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_vset :  7;
        unsigned int reserved_0     :  1;
    } reg;
} vr_ctrl_sw_ulldo5_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ull5_rprate_sw_vset :  7;
        unsigned int reserved_0             :  1;
    } reg;
} vr_ctrl_sw_ulldo5_ramprate_sw_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_rampup_sp1 :  3;
        unsigned int sw_ulldo5_rampup_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo5_ramp_ctrl_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_rampdn_sp1 :  3;
        unsigned int sw_ulldo5_rampdn_sp2 :  3;
        unsigned int reserved_0           :  2;
    } reg;
} vr_ctrl_sw_ulldo5_ramp_ctrl_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_tup_end :  2;
        unsigned int sw_ulldo5_tup_pre :  2;
        unsigned int sw_ulldo5_tdn_end :  2;
        unsigned int sw_ulldo5_tdn_pre :  2;
    } reg;
} vr_ctrl_sw_ulldo5_ramp_ctrl_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ulldo5_ramp_bk_clr :  1;
        unsigned int sw_ulldo5_ramp_bypass :  1;
        unsigned int vr_ulldo5_ramp_stat   :  2;
        unsigned int vr_ulldo5_ramp_bk     :  4;
    } reg;
} vr_ctrl_vr_ulldo5_ramp_csr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo1_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo1_en     :  1;
    } reg;
} vr_ctrl_lldo1_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo1_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo1_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo1_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo2_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo2_en     :  1;
    } reg;
} vr_ctrl_lldo2_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo2_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo2_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo7_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo7_en     :  1;
    } reg;
} vr_ctrl_lldo7_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo7_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo7_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo7_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo8_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_lldo8_en     :  1;
    } reg;
} vr_ctrl_lldo8_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_lldo8_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_vr_lldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lldo8_vset :  7;
        unsigned int reserved_0    :  1;
    } reg;
} vr_ctrl_sw_lldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo2_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo2_en     :  1;
    } reg;
} vr_ctrl_mldo2_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo2_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo2_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo2_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo2_timeout_cfg :  2;
        unsigned int sw_mldo2_auto_off_en :  1;
        unsigned int reserved_0           :  5;
    } reg;
} vr_ctrl_sw_mldo2_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo3_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo3_en     :  1;
    } reg;
} vr_ctrl_mldo3_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo3_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo3_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo3_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo8_pwr_en :  1;
        unsigned int reserved_0      :  6;
        unsigned int vr_mldo8_en     :  1;
    } reg;
} vr_ctrl_mldo8_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_mldo8_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_vr_mldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_mldo8_vset :  6;
        unsigned int reserved_0    :  2;
    } reg;
} vr_ctrl_sw_mldo8_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_xo_pwr_en :  1;
        unsigned int reserved_0       :  6;
        unsigned int vr_ldo_xo_en     :  1;
    } reg;
} vr_ctrl_ldo_xo_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_xo_vset0 :  3;
        unsigned int reserved_0      :  5;
    } reg;
} vr_ctrl_sw_ldo_xo_vset0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_xo_vset :  3;
        unsigned int reserved_0     :  5;
    } reg;
} vr_ctrl_vr_ldo_xo_vset1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_xo_vset1 :  3;
        unsigned int reserved_0      :  5;
    } reg;
} vr_ctrl_sw_ldo_xo_vset1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_xo_core_drv_rg0 :  4;
        unsigned int sw_xo_core_drv_rg1 :  4;
    } reg;
} vr_ctrl_sw_xo_core_drv_rg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_xo_core_fst_cnt :  8;
    } reg;
} vr_ctrl_sw_xo_core_fst_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_xo_core_fst_settle :  1;
        unsigned int vr_xo_core_en         :  1;
        unsigned int reserved_0            :  6;
    } reg;
} vr_ctrl_vr_xo_core_ctrlstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_buf_pwr_en :  1;
        unsigned int reserved_0        :  6;
        unsigned int vr_ldo_buf_en     :  1;
    } reg;
} vr_ctrl_ldo_buf_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_buf_vset :  3;
        unsigned int reserved_0      :  5;
    } reg;
} vr_ctrl_vr_ldo_buf_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_buf_vset :  3;
        unsigned int reserved_0      :  5;
    } reg;
} vr_ctrl_sw_ldo_buf_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_pmuh_pwr_en :  1;
        unsigned int reserved_0         :  6;
        unsigned int vr_ldo_pmuh_en     :  1;
    } reg;
} vr_ctrl_ldo_pmuh_pwr_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_pmuh_vset :  4;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_vr_ldo_pmuh_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_pmuh_vset :  4;
        unsigned int reserved_0       :  4;
    } reg;
} vr_ctrl_sw_ldo_pmuh_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vr_ldo_pmu_vset :  4;
        unsigned int reserved_0      :  4;
    } reg;
} vr_ctrl_vr_ldo_pmu_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ldo_pmu_vset :  4;
        unsigned int reserved_0      :  4;
    } reg;
} vr_ctrl_sw_ldo_pmu_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_power_unlock :  1;
        unsigned int reserved_0      :  7;
    } reg;
} vr_ctrl_sw_power_unlock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck1_glb_lp_mask :  1;
        unsigned int sw_buck2_glb_lp_mask :  1;
        unsigned int sw_buck3_glb_lp_mask :  1;
        unsigned int sw_buck4_glb_lp_mask :  1;
        unsigned int sw_buck5_glb_lp_mask :  1;
        unsigned int sw_buck6_glb_lp_mask :  1;
        unsigned int sw_buck7_glb_lp_mask :  1;
        unsigned int sw_buck8_glb_lp_mask :  1;
    } reg;
} vr_ctrl_vr_tl_bit6_mask_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_buck9_glb_lp_mask :  1;
        unsigned int reserved_0           :  7;
    } reg;
} vr_ctrl_vr_tl_bit6_mask_1_t;

#endif
