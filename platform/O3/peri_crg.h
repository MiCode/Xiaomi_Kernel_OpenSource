/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for peri_crg
 *
 */

#ifndef __PERI_CRG_REGIF_H__
#define __PERI_CRG_REGIF_H__

#define PERI_CRG_CLKGT0_SET                        0x0000
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_SPINLOCK_SHIFT                            0
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_TIMER_NS_SHIFT                            1
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER0_SHIFT                               2
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER1_SHIFT                               3
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER2_SHIFT                               4
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_TIMER3_SHIFT                               5
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_WDT0_SHIFT                                 6
#define PERI_CRG_CLKGT0_SET_GT_CLK_PERI_WDT1_SHIFT                                 7
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_WDT1_SHIFT                                8
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_WDT0_SHIFT                                9
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC1_SHIFT                                10
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC2_SHIFT                                11
#define PERI_CRG_CLKGT0_SET_GT_PCLK_PERI_IPC3_SHIFT                                12
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C0_SHIFT                                     13
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C1_SHIFT                                     14
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C2_SHIFT                                     15
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C3_SHIFT                                     16
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C4_SHIFT                                     17
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C5_SHIFT                                     18
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C6_SHIFT                                     19
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C7_SHIFT                                     20
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C8_SHIFT                                     21
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C9_SHIFT                                     22
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C11_SHIFT                                    23
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C12_SHIFT                                    24
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C13_SHIFT                                    25
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C14_SHIFT                                    26
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C15_SHIFT                                    27
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C16_SHIFT                                    28
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C17_SHIFT                                    29
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C18_SHIFT                                    30
#define PERI_CRG_CLKGT0_SET_GT_PCLK_I2C19_SHIFT                                    31
#define PERI_CRG_CLKGT0_CLR                        0x0004
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_SPINLOCK_SHIFT                            0
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_TIMER_NS_SHIFT                            1
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_TIMER0_SHIFT                               2
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_TIMER1_SHIFT                               3
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_TIMER2_SHIFT                               4
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_TIMER3_SHIFT                               5
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_WDT0_SHIFT                                 6
#define PERI_CRG_CLKGT0_CLR_GT_CLK_PERI_WDT1_SHIFT                                 7
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_WDT1_SHIFT                                8
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_WDT0_SHIFT                                9
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_IPC1_SHIFT                                10
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_IPC2_SHIFT                                11
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_PERI_IPC3_SHIFT                                12
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C0_SHIFT                                     13
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C1_SHIFT                                     14
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C2_SHIFT                                     15
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C3_SHIFT                                     16
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C4_SHIFT                                     17
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C5_SHIFT                                     18
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C6_SHIFT                                     19
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C7_SHIFT                                     20
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C8_SHIFT                                     21
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C9_SHIFT                                     22
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C11_SHIFT                                    23
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C12_SHIFT                                    24
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C13_SHIFT                                    25
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C14_SHIFT                                    26
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C15_SHIFT                                    27
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C16_SHIFT                                    28
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C17_SHIFT                                    29
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C18_SHIFT                                    30
#define PERI_CRG_CLKGT0_CLR_GT_PCLK_I2C19_SHIFT                                    31
#define PERI_CRG_CLKGT0_READ                       0x0008
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_SPINLOCK_SHIFT                           0
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_SPINLOCK_MASK                            0x00000001
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_TIMER_NS_SHIFT                           1
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_TIMER_NS_MASK                            0x00000002
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER0_SHIFT                              2
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER0_MASK                               0x00000004
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER1_SHIFT                              3
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER1_MASK                               0x00000008
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER2_SHIFT                              4
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER2_MASK                               0x00000010
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER3_SHIFT                              5
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_TIMER3_MASK                               0x00000020
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_WDT0_SHIFT                                6
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_WDT0_MASK                                 0x00000040
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_WDT1_SHIFT                                7
#define PERI_CRG_CLKGT0_READ_GT_CLK_PERI_WDT1_MASK                                 0x00000080
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_WDT1_SHIFT                               8
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_WDT1_MASK                                0x00000100
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_WDT0_SHIFT                               9
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_WDT0_MASK                                0x00000200
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC1_SHIFT                               10
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC1_MASK                                0x00000400
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC2_SHIFT                               11
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC2_MASK                                0x00000800
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC3_SHIFT                               12
#define PERI_CRG_CLKGT0_READ_GT_PCLK_PERI_IPC3_MASK                                0x00001000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C0_SHIFT                                    13
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C0_MASK                                     0x00002000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C1_SHIFT                                    14
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C1_MASK                                     0x00004000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C2_SHIFT                                    15
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C2_MASK                                     0x00008000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C3_SHIFT                                    16
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C3_MASK                                     0x00010000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C4_SHIFT                                    17
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C4_MASK                                     0x00020000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C5_SHIFT                                    18
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C5_MASK                                     0x00040000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C6_SHIFT                                    19
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C6_MASK                                     0x00080000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C7_SHIFT                                    20
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C7_MASK                                     0x00100000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C8_SHIFT                                    21
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C8_MASK                                     0x00200000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C9_SHIFT                                    22
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C9_MASK                                     0x00400000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C11_SHIFT                                   23
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C11_MASK                                    0x00800000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C12_SHIFT                                   24
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C12_MASK                                    0x01000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C13_SHIFT                                   25
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C13_MASK                                    0x02000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C14_SHIFT                                   26
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C14_MASK                                    0x04000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C15_SHIFT                                   27
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C15_MASK                                    0x08000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C16_SHIFT                                   28
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C16_MASK                                    0x10000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C17_SHIFT                                   29
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C17_MASK                                    0x20000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C18_SHIFT                                   30
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C18_MASK                                    0x40000000
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C19_SHIFT                                   31
#define PERI_CRG_CLKGT0_READ_GT_PCLK_I2C19_MASK                                    0x80000000
#define PERI_CRG_CLKST0                            0x000c
#define PERI_CRG_CLKST0_ST_PCLK_PERI_SPINLOCK_SHIFT                                0
#define PERI_CRG_CLKST0_ST_PCLK_PERI_SPINLOCK_MASK                                 0x00000001
#define PERI_CRG_CLKST0_ST_PCLK_PERI_TIMER_NS_SHIFT                                1
#define PERI_CRG_CLKST0_ST_PCLK_PERI_TIMER_NS_MASK                                 0x00000002
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER0_SHIFT                                   2
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER0_MASK                                    0x00000004
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER1_SHIFT                                   3
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER1_MASK                                    0x00000008
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER2_SHIFT                                   4
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER2_MASK                                    0x00000010
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER3_SHIFT                                   5
#define PERI_CRG_CLKST0_ST_CLK_PERI_TIMER3_MASK                                    0x00000020
#define PERI_CRG_CLKST0_ST_CLK_PERI_WDT0_SHIFT                                     6
#define PERI_CRG_CLKST0_ST_CLK_PERI_WDT0_MASK                                      0x00000040
#define PERI_CRG_CLKST0_ST_CLK_PERI_WDT1_SHIFT                                     7
#define PERI_CRG_CLKST0_ST_CLK_PERI_WDT1_MASK                                      0x00000080
#define PERI_CRG_CLKST0_ST_PCLK_PERI_WDT1_SHIFT                                    8
#define PERI_CRG_CLKST0_ST_PCLK_PERI_WDT1_MASK                                     0x00000100
#define PERI_CRG_CLKST0_ST_PCLK_PERI_WDT0_SHIFT                                    9
#define PERI_CRG_CLKST0_ST_PCLK_PERI_WDT0_MASK                                     0x00000200
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC1_SHIFT                                    10
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC1_MASK                                     0x00000400
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC2_SHIFT                                    11
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC2_MASK                                     0x00000800
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC3_SHIFT                                    12
#define PERI_CRG_CLKST0_ST_PCLK_PERI_IPC3_MASK                                     0x00001000
#define PERI_CRG_CLKST0_ST_PCLK_I2C0_SHIFT                                         13
#define PERI_CRG_CLKST0_ST_PCLK_I2C0_MASK                                          0x00002000
#define PERI_CRG_CLKST0_ST_PCLK_I2C1_SHIFT                                         14
#define PERI_CRG_CLKST0_ST_PCLK_I2C1_MASK                                          0x00004000
#define PERI_CRG_CLKST0_ST_PCLK_I2C2_SHIFT                                         15
#define PERI_CRG_CLKST0_ST_PCLK_I2C2_MASK                                          0x00008000
#define PERI_CRG_CLKST0_ST_PCLK_I2C3_SHIFT                                         16
#define PERI_CRG_CLKST0_ST_PCLK_I2C3_MASK                                          0x00010000
#define PERI_CRG_CLKST0_ST_PCLK_I2C4_SHIFT                                         17
#define PERI_CRG_CLKST0_ST_PCLK_I2C4_MASK                                          0x00020000
#define PERI_CRG_CLKST0_ST_PCLK_I2C5_SHIFT                                         18
#define PERI_CRG_CLKST0_ST_PCLK_I2C5_MASK                                          0x00040000
#define PERI_CRG_CLKST0_ST_PCLK_I2C6_SHIFT                                         19
#define PERI_CRG_CLKST0_ST_PCLK_I2C6_MASK                                          0x00080000
#define PERI_CRG_CLKST0_ST_PCLK_I2C7_SHIFT                                         20
#define PERI_CRG_CLKST0_ST_PCLK_I2C7_MASK                                          0x00100000
#define PERI_CRG_CLKST0_ST_PCLK_I2C8_SHIFT                                         21
#define PERI_CRG_CLKST0_ST_PCLK_I2C8_MASK                                          0x00200000
#define PERI_CRG_CLKST0_ST_PCLK_I2C9_SHIFT                                         22
#define PERI_CRG_CLKST0_ST_PCLK_I2C9_MASK                                          0x00400000
#define PERI_CRG_CLKST0_ST_PCLK_I2C11_SHIFT                                        23
#define PERI_CRG_CLKST0_ST_PCLK_I2C11_MASK                                         0x00800000
#define PERI_CRG_CLKST0_ST_PCLK_I2C12_SHIFT                                        24
#define PERI_CRG_CLKST0_ST_PCLK_I2C12_MASK                                         0x01000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C13_SHIFT                                        25
#define PERI_CRG_CLKST0_ST_PCLK_I2C13_MASK                                         0x02000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C14_SHIFT                                        26
#define PERI_CRG_CLKST0_ST_PCLK_I2C14_MASK                                         0x04000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C15_SHIFT                                        27
#define PERI_CRG_CLKST0_ST_PCLK_I2C15_MASK                                         0x08000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C16_SHIFT                                        28
#define PERI_CRG_CLKST0_ST_PCLK_I2C16_MASK                                         0x10000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C17_SHIFT                                        29
#define PERI_CRG_CLKST0_ST_PCLK_I2C17_MASK                                         0x20000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C18_SHIFT                                        30
#define PERI_CRG_CLKST0_ST_PCLK_I2C18_MASK                                         0x40000000
#define PERI_CRG_CLKST0_ST_PCLK_I2C19_SHIFT                                        31
#define PERI_CRG_CLKST0_ST_PCLK_I2C19_MASK                                         0x80000000
#define PERI_CRG_CLKGT1_SET                        0x0010
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C0_SHIFT                                      0
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C1_SHIFT                                      1
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C2_SHIFT                                      2
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C3_SHIFT                                      3
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C4_SHIFT                                      4
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C5_SHIFT                                      5
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C6_SHIFT                                      6
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C7_SHIFT                                      7
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C8_SHIFT                                      8
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C9_SHIFT                                      9
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C11_SHIFT                                     10
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C12_SHIFT                                     11
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C13_SHIFT                                     12
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C14_SHIFT                                     13
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C15_SHIFT                                     14
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C16_SHIFT                                     15
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C17_SHIFT                                     16
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C18_SHIFT                                     17
#define PERI_CRG_CLKGT1_SET_GT_CLK_I2C19_SHIFT                                     18
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART0_SHIFT                                     19
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART1_SHIFT                                     20
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART2_SHIFT                                     21
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART3_SHIFT                                     22
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART4_SHIFT                                     23
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART5_SHIFT                                     24
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART6_SHIFT                                     25
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART7_SHIFT                                     26
#define PERI_CRG_CLKGT1_SET_GT_CLK_UART15_SHIFT                                    27
#define PERI_CRG_CLKGT1_SET_GT_PCLK_PWM0_SHIFT                                     28
#define PERI_CRG_CLKGT1_SET_GT_PCLK_PWM1_SHIFT                                     29
#define PERI_CRG_CLKGT1_SET_GT_CLK_PWM0_SHIFT                                      30
#define PERI_CRG_CLKGT1_SET_GT_CLK_PWM1_SHIFT                                      31
#define PERI_CRG_CLKGT1_CLR                        0x0014
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C0_SHIFT                                      0
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C1_SHIFT                                      1
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C2_SHIFT                                      2
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C3_SHIFT                                      3
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C4_SHIFT                                      4
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C5_SHIFT                                      5
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C6_SHIFT                                      6
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C7_SHIFT                                      7
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C8_SHIFT                                      8
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C9_SHIFT                                      9
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C11_SHIFT                                     10
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C12_SHIFT                                     11
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C13_SHIFT                                     12
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C14_SHIFT                                     13
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C15_SHIFT                                     14
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C16_SHIFT                                     15
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C17_SHIFT                                     16
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C18_SHIFT                                     17
#define PERI_CRG_CLKGT1_CLR_GT_CLK_I2C19_SHIFT                                     18
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART0_SHIFT                                     19
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART1_SHIFT                                     20
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART2_SHIFT                                     21
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART3_SHIFT                                     22
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART4_SHIFT                                     23
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART5_SHIFT                                     24
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART6_SHIFT                                     25
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART7_SHIFT                                     26
#define PERI_CRG_CLKGT1_CLR_GT_CLK_UART15_SHIFT                                    27
#define PERI_CRG_CLKGT1_CLR_GT_PCLK_PWM0_SHIFT                                     28
#define PERI_CRG_CLKGT1_CLR_GT_PCLK_PWM1_SHIFT                                     29
#define PERI_CRG_CLKGT1_CLR_GT_CLK_PWM0_SHIFT                                      30
#define PERI_CRG_CLKGT1_CLR_GT_CLK_PWM1_SHIFT                                      31
#define PERI_CRG_CLKGT1_READ                       0x0018
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C0_SHIFT                                     0
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C0_MASK                                      0x00000001
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C1_SHIFT                                     1
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C1_MASK                                      0x00000002
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C2_SHIFT                                     2
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C2_MASK                                      0x00000004
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C3_SHIFT                                     3
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C3_MASK                                      0x00000008
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C4_SHIFT                                     4
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C4_MASK                                      0x00000010
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C5_SHIFT                                     5
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C5_MASK                                      0x00000020
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C6_SHIFT                                     6
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C6_MASK                                      0x00000040
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C7_SHIFT                                     7
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C7_MASK                                      0x00000080
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C8_SHIFT                                     8
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C8_MASK                                      0x00000100
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C9_SHIFT                                     9
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C9_MASK                                      0x00000200
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C11_SHIFT                                    10
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C11_MASK                                     0x00000400
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C12_SHIFT                                    11
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C12_MASK                                     0x00000800
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C13_SHIFT                                    12
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C13_MASK                                     0x00001000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C14_SHIFT                                    13
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C14_MASK                                     0x00002000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C15_SHIFT                                    14
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C15_MASK                                     0x00004000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C16_SHIFT                                    15
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C16_MASK                                     0x00008000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C17_SHIFT                                    16
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C17_MASK                                     0x00010000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C18_SHIFT                                    17
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C18_MASK                                     0x00020000
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C19_SHIFT                                    18
#define PERI_CRG_CLKGT1_READ_GT_CLK_I2C19_MASK                                     0x00040000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART0_SHIFT                                    19
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART0_MASK                                     0x00080000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART1_SHIFT                                    20
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART1_MASK                                     0x00100000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART2_SHIFT                                    21
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART2_MASK                                     0x00200000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART3_SHIFT                                    22
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART3_MASK                                     0x00400000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART4_SHIFT                                    23
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART4_MASK                                     0x00800000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART5_SHIFT                                    24
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART5_MASK                                     0x01000000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART6_SHIFT                                    25
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART6_MASK                                     0x02000000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART7_SHIFT                                    26
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART7_MASK                                     0x04000000
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART15_SHIFT                                   27
#define PERI_CRG_CLKGT1_READ_GT_CLK_UART15_MASK                                    0x08000000
#define PERI_CRG_CLKGT1_READ_GT_PCLK_PWM0_SHIFT                                    28
#define PERI_CRG_CLKGT1_READ_GT_PCLK_PWM0_MASK                                     0x10000000
#define PERI_CRG_CLKGT1_READ_GT_PCLK_PWM1_SHIFT                                    29
#define PERI_CRG_CLKGT1_READ_GT_PCLK_PWM1_MASK                                     0x20000000
#define PERI_CRG_CLKGT1_READ_GT_CLK_PWM0_SHIFT                                     30
#define PERI_CRG_CLKGT1_READ_GT_CLK_PWM0_MASK                                      0x40000000
#define PERI_CRG_CLKGT1_READ_GT_CLK_PWM1_SHIFT                                     31
#define PERI_CRG_CLKGT1_READ_GT_CLK_PWM1_MASK                                      0x80000000
#define PERI_CRG_CLKST1                            0x001c
#define PERI_CRG_CLKST1_ST_CLK_I2C0_SHIFT                                          0
#define PERI_CRG_CLKST1_ST_CLK_I2C0_MASK                                           0x00000001
#define PERI_CRG_CLKST1_ST_CLK_I2C1_SHIFT                                          1
#define PERI_CRG_CLKST1_ST_CLK_I2C1_MASK                                           0x00000002
#define PERI_CRG_CLKST1_ST_CLK_I2C2_SHIFT                                          2
#define PERI_CRG_CLKST1_ST_CLK_I2C2_MASK                                           0x00000004
#define PERI_CRG_CLKST1_ST_CLK_I2C3_SHIFT                                          3
#define PERI_CRG_CLKST1_ST_CLK_I2C3_MASK                                           0x00000008
#define PERI_CRG_CLKST1_ST_CLK_I2C4_SHIFT                                          4
#define PERI_CRG_CLKST1_ST_CLK_I2C4_MASK                                           0x00000010
#define PERI_CRG_CLKST1_ST_CLK_I2C5_SHIFT                                          5
#define PERI_CRG_CLKST1_ST_CLK_I2C5_MASK                                           0x00000020
#define PERI_CRG_CLKST1_ST_CLK_I2C6_SHIFT                                          6
#define PERI_CRG_CLKST1_ST_CLK_I2C6_MASK                                           0x00000040
#define PERI_CRG_CLKST1_ST_CLK_I2C7_SHIFT                                          7
#define PERI_CRG_CLKST1_ST_CLK_I2C7_MASK                                           0x00000080
#define PERI_CRG_CLKST1_ST_CLK_I2C8_SHIFT                                          8
#define PERI_CRG_CLKST1_ST_CLK_I2C8_MASK                                           0x00000100
#define PERI_CRG_CLKST1_ST_CLK_I2C9_SHIFT                                          9
#define PERI_CRG_CLKST1_ST_CLK_I2C9_MASK                                           0x00000200
#define PERI_CRG_CLKST1_ST_CLK_I2C11_SHIFT                                         10
#define PERI_CRG_CLKST1_ST_CLK_I2C11_MASK                                          0x00000400
#define PERI_CRG_CLKST1_ST_CLK_I2C12_SHIFT                                         11
#define PERI_CRG_CLKST1_ST_CLK_I2C12_MASK                                          0x00000800
#define PERI_CRG_CLKST1_ST_CLK_I2C13_SHIFT                                         12
#define PERI_CRG_CLKST1_ST_CLK_I2C13_MASK                                          0x00001000
#define PERI_CRG_CLKST1_ST_CLK_I2C14_SHIFT                                         13
#define PERI_CRG_CLKST1_ST_CLK_I2C14_MASK                                          0x00002000
#define PERI_CRG_CLKST1_ST_CLK_I2C15_SHIFT                                         14
#define PERI_CRG_CLKST1_ST_CLK_I2C15_MASK                                          0x00004000
#define PERI_CRG_CLKST1_ST_CLK_I2C16_SHIFT                                         15
#define PERI_CRG_CLKST1_ST_CLK_I2C16_MASK                                          0x00008000
#define PERI_CRG_CLKST1_ST_CLK_I2C17_SHIFT                                         16
#define PERI_CRG_CLKST1_ST_CLK_I2C17_MASK                                          0x00010000
#define PERI_CRG_CLKST1_ST_CLK_I2C18_SHIFT                                         17
#define PERI_CRG_CLKST1_ST_CLK_I2C18_MASK                                          0x00020000
#define PERI_CRG_CLKST1_ST_CLK_I2C19_SHIFT                                         18
#define PERI_CRG_CLKST1_ST_CLK_I2C19_MASK                                          0x00040000
#define PERI_CRG_CLKST1_ST_CLK_UART0_SHIFT                                         19
#define PERI_CRG_CLKST1_ST_CLK_UART0_MASK                                          0x00080000
#define PERI_CRG_CLKST1_ST_CLK_UART1_SHIFT                                         20
#define PERI_CRG_CLKST1_ST_CLK_UART1_MASK                                          0x00100000
#define PERI_CRG_CLKST1_ST_CLK_UART2_SHIFT                                         21
#define PERI_CRG_CLKST1_ST_CLK_UART2_MASK                                          0x00200000
#define PERI_CRG_CLKST1_ST_CLK_UART3_SHIFT                                         22
#define PERI_CRG_CLKST1_ST_CLK_UART3_MASK                                          0x00400000
#define PERI_CRG_CLKST1_ST_CLK_UART4_SHIFT                                         23
#define PERI_CRG_CLKST1_ST_CLK_UART4_MASK                                          0x00800000
#define PERI_CRG_CLKST1_ST_CLK_UART5_SHIFT                                         24
#define PERI_CRG_CLKST1_ST_CLK_UART5_MASK                                          0x01000000
#define PERI_CRG_CLKST1_ST_CLK_UART6_SHIFT                                         25
#define PERI_CRG_CLKST1_ST_CLK_UART6_MASK                                          0x02000000
#define PERI_CRG_CLKST1_ST_CLK_UART7_SHIFT                                         26
#define PERI_CRG_CLKST1_ST_CLK_UART7_MASK                                          0x04000000
#define PERI_CRG_CLKST1_ST_CLK_UART15_SHIFT                                        27
#define PERI_CRG_CLKST1_ST_CLK_UART15_MASK                                         0x08000000
#define PERI_CRG_CLKST1_ST_PCLK_PWM0_SHIFT                                         28
#define PERI_CRG_CLKST1_ST_PCLK_PWM0_MASK                                          0x10000000
#define PERI_CRG_CLKST1_ST_PCLK_PWM1_SHIFT                                         29
#define PERI_CRG_CLKST1_ST_PCLK_PWM1_MASK                                          0x20000000
#define PERI_CRG_CLKST1_ST_CLK_PWM0_SHIFT                                          30
#define PERI_CRG_CLKST1_ST_CLK_PWM0_MASK                                           0x40000000
#define PERI_CRG_CLKST1_ST_CLK_PWM1_SHIFT                                          31
#define PERI_CRG_CLKST1_ST_CLK_PWM1_MASK                                           0x80000000
#define PERI_CRG_CLKGT2_SET                        0x0020
#define PERI_CRG_CLKGT2_SET_GT_PCLK_I3C0_SHIFT                                     0
#define PERI_CRG_CLKGT2_SET_GT_CLK_I3C0_SHIFT                                      1
#define PERI_CRG_CLKGT2_SET_GT_PCLK_I3C2_SHIFT                                     2
#define PERI_CRG_CLKGT2_SET_GT_CLK_I3C2_SHIFT                                      3
#define PERI_CRG_CLKGT2_SET_GT_PCLK_I3C3_SHIFT                                     4
#define PERI_CRG_CLKGT2_SET_GT_CLK_I3C3_SHIFT                                      5
#define PERI_CRG_CLKGT2_SET_GT_PCLK_I3C4_SHIFT                                     6
#define PERI_CRG_CLKGT2_SET_GT_CLK_I3C4_SHIFT                                      7
#define PERI_CRG_CLKGT2_SET_GT_CLK_PCIE_AUX_SHIFT                                  10
#define PERI_CRG_CLKGT2_SET_GT_CLK_CSI_SCAN_SHIFT                                  11
#define PERI_CRG_CLKGT2_SET_GT_CLK_CSI_SYS_SHIFT                                   12
#define PERI_CRG_CLKGT2_SET_GT_CLK_CAM1_SHIFT                                      15
#define PERI_CRG_CLKGT2_SET_GT_CLK_CAM2_SHIFT                                      16
#define PERI_CRG_CLKGT2_SET_GT_CLK_CAM3_SHIFT                                      17
#define PERI_CRG_CLKGT2_SET_GT_CLK_CAM4_SHIFT                                      18
#define PERI_CRG_CLKGT2_CLR                        0x0024
#define PERI_CRG_CLKGT2_CLR_GT_PCLK_I3C0_SHIFT                                     0
#define PERI_CRG_CLKGT2_CLR_GT_CLK_I3C0_SHIFT                                      1
#define PERI_CRG_CLKGT2_CLR_GT_PCLK_I3C2_SHIFT                                     2
#define PERI_CRG_CLKGT2_CLR_GT_CLK_I3C2_SHIFT                                      3
#define PERI_CRG_CLKGT2_CLR_GT_PCLK_I3C3_SHIFT                                     4
#define PERI_CRG_CLKGT2_CLR_GT_CLK_I3C3_SHIFT                                      5
#define PERI_CRG_CLKGT2_CLR_GT_PCLK_I3C4_SHIFT                                     6
#define PERI_CRG_CLKGT2_CLR_GT_CLK_I3C4_SHIFT                                      7
#define PERI_CRG_CLKGT2_CLR_GT_CLK_PCIE_AUX_SHIFT                                  10
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CSI_SCAN_SHIFT                                  11
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CSI_SYS_SHIFT                                   12
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CAM1_SHIFT                                      15
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CAM2_SHIFT                                      16
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CAM3_SHIFT                                      17
#define PERI_CRG_CLKGT2_CLR_GT_CLK_CAM4_SHIFT                                      18
#define PERI_CRG_CLKGT2_READ                       0x0028
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C0_SHIFT                                    0
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C0_MASK                                     0x00000001
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C0_SHIFT                                     1
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C0_MASK                                      0x00000002
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C2_SHIFT                                    2
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C2_MASK                                     0x00000004
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C2_SHIFT                                     3
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C2_MASK                                      0x00000008
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C3_SHIFT                                    4
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C3_MASK                                     0x00000010
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C3_SHIFT                                     5
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C3_MASK                                      0x00000020
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C4_SHIFT                                    6
#define PERI_CRG_CLKGT2_READ_GT_PCLK_I3C4_MASK                                     0x00000040
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C4_SHIFT                                     7
#define PERI_CRG_CLKGT2_READ_GT_CLK_I3C4_MASK                                      0x00000080
#define PERI_CRG_CLKGT2_READ_GT_CLK_PCIE_AUX_SHIFT                                 10
#define PERI_CRG_CLKGT2_READ_GT_CLK_PCIE_AUX_MASK                                  0x00000400
#define PERI_CRG_CLKGT2_READ_GT_CLK_CSI_SCAN_SHIFT                                 11
#define PERI_CRG_CLKGT2_READ_GT_CLK_CSI_SCAN_MASK                                  0x00000800
#define PERI_CRG_CLKGT2_READ_GT_CLK_CSI_SYS_SHIFT                                  12
#define PERI_CRG_CLKGT2_READ_GT_CLK_CSI_SYS_MASK                                   0x00001000
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM1_SHIFT                                     15
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM1_MASK                                      0x00008000
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM2_SHIFT                                     16
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM2_MASK                                      0x00010000
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM3_SHIFT                                     17
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM3_MASK                                      0x00020000
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM4_SHIFT                                     18
#define PERI_CRG_CLKGT2_READ_GT_CLK_CAM4_MASK                                      0x00040000
#define PERI_CRG_CLKST2                            0x002c
#define PERI_CRG_CLKST2_ST_PCLK_I3C0_SHIFT                                         0
#define PERI_CRG_CLKST2_ST_PCLK_I3C0_MASK                                          0x00000001
#define PERI_CRG_CLKST2_ST_CLK_I3C0_SHIFT                                          1
#define PERI_CRG_CLKST2_ST_CLK_I3C0_MASK                                           0x00000002
#define PERI_CRG_CLKST2_ST_PCLK_I3C2_SHIFT                                         2
#define PERI_CRG_CLKST2_ST_PCLK_I3C2_MASK                                          0x00000004
#define PERI_CRG_CLKST2_ST_CLK_I3C2_SHIFT                                          3
#define PERI_CRG_CLKST2_ST_CLK_I3C2_MASK                                           0x00000008
#define PERI_CRG_CLKST2_ST_PCLK_I3C3_SHIFT                                         4
#define PERI_CRG_CLKST2_ST_PCLK_I3C3_MASK                                          0x00000010
#define PERI_CRG_CLKST2_ST_CLK_I3C3_SHIFT                                          5
#define PERI_CRG_CLKST2_ST_CLK_I3C3_MASK                                           0x00000020
#define PERI_CRG_CLKST2_ST_PCLK_I3C4_SHIFT                                         6
#define PERI_CRG_CLKST2_ST_PCLK_I3C4_MASK                                          0x00000040
#define PERI_CRG_CLKST2_ST_CLK_I3C4_SHIFT                                          7
#define PERI_CRG_CLKST2_ST_CLK_I3C4_MASK                                           0x00000080
#define PERI_CRG_CLKST2_ST_CLK_PCIE_AUX_SHIFT                                      10
#define PERI_CRG_CLKST2_ST_CLK_PCIE_AUX_MASK                                       0x00000400
#define PERI_CRG_CLKST2_ST_CLK_CSI_SYS_SHIFT                                       12
#define PERI_CRG_CLKST2_ST_CLK_CSI_SYS_MASK                                        0x00001000
#define PERI_CRG_CLKST2_ST_CLK_CAM1_SHIFT                                          15
#define PERI_CRG_CLKST2_ST_CLK_CAM1_MASK                                           0x00008000
#define PERI_CRG_CLKST2_ST_CLK_CAM2_SHIFT                                          16
#define PERI_CRG_CLKST2_ST_CLK_CAM2_MASK                                           0x00010000
#define PERI_CRG_CLKST2_ST_CLK_CAM3_SHIFT                                          17
#define PERI_CRG_CLKST2_ST_CLK_CAM3_MASK                                           0x00020000
#define PERI_CRG_CLKST2_ST_CLK_CAM4_SHIFT                                          18
#define PERI_CRG_CLKST2_ST_CLK_CAM4_MASK                                           0x00040000
#define PERI_CRG_CLKGT3_SET                        0x0030
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_PERI_VOTE_SHIFT                           0
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_PERI_VOTE_SHIFT                           3
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_PERI_VOTE_SHIFT                           6
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_PERI_VOTE_SHIFT                           9
#define PERI_CRG_CLKGT3_SET_GT_CLK_DEBUG_APB_CPU_SHIFT                             17
#define PERI_CRG_CLKGT3_SET_GT_CLK_GPU_SUBCHIP_DEBUG_PCMP_SHIFT                    18
#define PERI_CRG_CLKGT3_SET_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                           19
#define PERI_CRG_CLKGT3_SET_SC_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                        20
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL3_MEDIA1_SHIFT                              21
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL2_MEDIA1_SHIFT                              22
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL1_MEDIA1_SHIFT                              23
#define PERI_CRG_CLKGT3_SET_GT_CLK_PPLL0_MEDIA1_SHIFT                              24
#define PERI_CRG_CLKGT3_SET_GT_CLK_GPLL_MEDIA1_SHIFT                               25
#define PERI_CRG_CLKGT3_CLR                        0x0034
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL0_PERI_VOTE_SHIFT                           0
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL1_PERI_VOTE_SHIFT                           3
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL2_PERI_VOTE_SHIFT                           6
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL3_PERI_VOTE_SHIFT                           9
#define PERI_CRG_CLKGT3_CLR_GT_CLK_DEBUG_APB_CPU_SHIFT                             17
#define PERI_CRG_CLKGT3_CLR_GT_CLK_GPU_SUBCHIP_DEBUG_PCMP_SHIFT                    18
#define PERI_CRG_CLKGT3_CLR_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                           19
#define PERI_CRG_CLKGT3_CLR_SC_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                        20
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL3_MEDIA1_SHIFT                              21
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL2_MEDIA1_SHIFT                              22
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL1_MEDIA1_SHIFT                              23
#define PERI_CRG_CLKGT3_CLR_GT_CLK_PPLL0_MEDIA1_SHIFT                              24
#define PERI_CRG_CLKGT3_CLR_GT_CLK_GPLL_MEDIA1_SHIFT                               25
#define PERI_CRG_CLKGT3_READ                       0x0038
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL0_PERI_VOTE_SHIFT                          0
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL0_PERI_VOTE_MASK                           0x00000007
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL1_PERI_VOTE_SHIFT                          3
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL1_PERI_VOTE_MASK                           0x00000038
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL2_PERI_VOTE_SHIFT                          6
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL2_PERI_VOTE_MASK                           0x000001c0
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL3_PERI_VOTE_SHIFT                          9
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL3_PERI_VOTE_MASK                           0x00001e00
#define PERI_CRG_CLKGT3_READ_GT_CLK_DEBUG_APB_CPU_SHIFT                            17
#define PERI_CRG_CLKGT3_READ_GT_CLK_DEBUG_APB_CPU_MASK                             0x00020000
#define PERI_CRG_CLKGT3_READ_GT_CLK_GPU_SUBCHIP_DEBUG_PCMP_SHIFT                   18
#define PERI_CRG_CLKGT3_READ_GT_CLK_GPU_SUBCHIP_DEBUG_PCMP_MASK                    0x00040000
#define PERI_CRG_CLKGT3_READ_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                          19
#define PERI_CRG_CLKGT3_READ_GT_PCLK_MEDIA1_SYS_CFG_MASK                           0x00080000
#define PERI_CRG_CLKGT3_READ_SC_GT_PCLK_MEDIA1_SYS_CFG_SHIFT                       20
#define PERI_CRG_CLKGT3_READ_SC_GT_PCLK_MEDIA1_SYS_CFG_MASK                        0x00100000
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL3_MEDIA1_SHIFT                             21
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL3_MEDIA1_MASK                              0x00200000
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL2_MEDIA1_SHIFT                             22
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL2_MEDIA1_MASK                              0x00400000
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL1_MEDIA1_SHIFT                             23
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL1_MEDIA1_MASK                              0x00800000
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL0_MEDIA1_SHIFT                             24
#define PERI_CRG_CLKGT3_READ_GT_CLK_PPLL0_MEDIA1_MASK                              0x01000000
#define PERI_CRG_CLKGT3_READ_GT_CLK_GPLL_MEDIA1_SHIFT                              25
#define PERI_CRG_CLKGT3_READ_GT_CLK_GPLL_MEDIA1_MASK                               0x02000000
#define PERI_CRG_CLKST3                            0x003c
#define PERI_CRG_CLKST3_ST_CLK_PPLL0_PERI_SHIFT                                    0
#define PERI_CRG_CLKST3_ST_CLK_PPLL0_PERI_MASK                                     0x00000001
#define PERI_CRG_CLKST3_ST_CLK_PPLL1_PERI_SHIFT                                    1
#define PERI_CRG_CLKST3_ST_CLK_PPLL1_PERI_MASK                                     0x00000002
#define PERI_CRG_CLKST3_ST_CLK_PPLL2_PERI_SHIFT                                    2
#define PERI_CRG_CLKST3_ST_CLK_PPLL2_PERI_MASK                                     0x00000004
#define PERI_CRG_CLKST3_ST_CLK_PPLL3_PERI_SHIFT                                    3
#define PERI_CRG_CLKST3_ST_CLK_PPLL3_PERI_MASK                                     0x00000008
#define PERI_CRG_CLKST3_ST_CLK_DEBUG_APB_CPU_SHIFT                                 17
#define PERI_CRG_CLKST3_ST_CLK_DEBUG_APB_CPU_MASK                                  0x00020000
#define PERI_CRG_CLKST3_ST_CLK_GPU_SUBCHIP_DEBUG_PCMP_SHIFT                        18
#define PERI_CRG_CLKST3_ST_CLK_GPU_SUBCHIP_DEBUG_PCMP_MASK                         0x00040000
#define PERI_CRG_CLKST3_ST_PCLK_MEDIA1_SYS_CFG_SHIFT                               19
#define PERI_CRG_CLKST3_ST_PCLK_MEDIA1_SYS_CFG_MASK                                0x00080000
#define PERI_CRG_CLKGT15_SET                       0x0050
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYSBUS_CPU_TRACE_RS_PERI_SHIFT                 0
#define PERI_CRG_CLKGT15_SET_GT_PCLK_CRG_CPU_RS_PERI_SHIFT                         1
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_SHIFT             2
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_SHIFT             3
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_DSI_RS_PERI_SHIFT                       5
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYSBUS_CPU_RS_PERI_SHIFT                       6
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_CPU_RS_PERI_SHIFT                       7
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_GPU_RS_PERI_SHIFT                      8
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_HSS1_RS_PERI_SHIFT                      9
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_ISPMCU_RS_PERI_SHIFT                    10
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_CPU_ELA_RS_PERI_SHIFT                   11
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_GPU_RS_PERI_SHIFT                       12
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_NPU_ATB_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_NPU_CFG_RS_PERI_SHIFT                   14
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_NPU_RS_PERI_SHIFT                      15
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYSMEM01_ELA_RS_PERI_SHIFT                     16
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYSMEM23_ELA_RS_PERI_SHIFT                     17
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_MEDIA1_RS_PERI_SHIFT                   19
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_SHIFT               27
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_SHIFT                28
#define PERI_CRG_CLKGT15_SET_GT_CLK_SYSBUS_MEDIA1_RS_PERI_SHIFT                    29
#define PERI_CRG_CLKGT15_SET_GT_CLK_MAINBUS_MEDIA2_RS_PERI_SHIFT                   30
#define PERI_CRG_CLKGT15_SET_GT_CLK_CFGBUS_MEDIA2_RS_PERI_SHIFT                    31
#define PERI_CRG_CLKGT15_CLR                       0x0054
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYSBUS_CPU_TRACE_RS_PERI_SHIFT                 0
#define PERI_CRG_CLKGT15_CLR_GT_PCLK_CRG_CPU_RS_PERI_SHIFT                         1
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_SHIFT             2
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_SHIFT             3
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_DSI_RS_PERI_SHIFT                       5
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYSBUS_CPU_RS_PERI_SHIFT                       6
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_CPU_RS_PERI_SHIFT                       7
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_GPU_RS_PERI_SHIFT                      8
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_HSS1_RS_PERI_SHIFT                      9
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_ISPMCU_RS_PERI_SHIFT                    10
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_CPU_ELA_RS_PERI_SHIFT                   11
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_GPU_RS_PERI_SHIFT                       12
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_NPU_ATB_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_NPU_CFG_RS_PERI_SHIFT                   14
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_NPU_RS_PERI_SHIFT                      15
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYSMEM01_ELA_RS_PERI_SHIFT                     16
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYSMEM23_ELA_RS_PERI_SHIFT                     17
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_MEDIA1_RS_PERI_SHIFT                   19
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_SHIFT               27
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_SHIFT                28
#define PERI_CRG_CLKGT15_CLR_GT_CLK_SYSBUS_MEDIA1_RS_PERI_SHIFT                    29
#define PERI_CRG_CLKGT15_CLR_GT_CLK_MAINBUS_MEDIA2_RS_PERI_SHIFT                   30
#define PERI_CRG_CLKGT15_CLR_GT_CLK_CFGBUS_MEDIA2_RS_PERI_SHIFT                    31
#define PERI_CRG_CLKGT15_READ                      0x0058
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_CPU_TRACE_RS_PERI_SHIFT                0
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_CPU_TRACE_RS_PERI_MASK                 0x00000001
#define PERI_CRG_CLKGT15_READ_GT_PCLK_CRG_CPU_RS_PERI_SHIFT                        1
#define PERI_CRG_CLKGT15_READ_GT_PCLK_CRG_CPU_RS_PERI_MASK                         0x00000002
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_SHIFT            2
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_MASK             0x00000004
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_SHIFT            3
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_MASK             0x00000008
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_DSI_RS_PERI_SHIFT                      5
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_DSI_RS_PERI_MASK                       0x00000020
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_CPU_RS_PERI_SHIFT                      6
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_CPU_RS_PERI_MASK                       0x00000040
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_CPU_RS_PERI_SHIFT                      7
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_CPU_RS_PERI_MASK                       0x00000080
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_GPU_RS_PERI_SHIFT                     8
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_GPU_RS_PERI_MASK                      0x00000100
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_HSS1_RS_PERI_SHIFT                     9
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_HSS1_RS_PERI_MASK                      0x00000200
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_ISPMCU_RS_PERI_SHIFT                   10
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_ISPMCU_RS_PERI_MASK                    0x00000400
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_CPU_ELA_RS_PERI_SHIFT                  11
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_CPU_ELA_RS_PERI_MASK                   0x00000800
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_GPU_RS_PERI_SHIFT                      12
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_GPU_RS_PERI_MASK                       0x00001000
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_NPU_ATB_RS_PERI_SHIFT                  13
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_NPU_ATB_RS_PERI_MASK                   0x00002000
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_NPU_CFG_RS_PERI_SHIFT                  14
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_NPU_CFG_RS_PERI_MASK                   0x00004000
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_NPU_RS_PERI_SHIFT                     15
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_NPU_RS_PERI_MASK                      0x00008000
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSMEM01_ELA_RS_PERI_SHIFT                    16
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSMEM01_ELA_RS_PERI_MASK                     0x00010000
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSMEM23_ELA_RS_PERI_SHIFT                    17
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSMEM23_ELA_RS_PERI_MASK                     0x00020000
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA1_RS_PERI_SHIFT                  19
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA1_RS_PERI_MASK                   0x00080000
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_SHIFT              27
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_MASK               0x08000000
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_SHIFT               28
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_MASK                0x10000000
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_MEDIA1_RS_PERI_SHIFT                   29
#define PERI_CRG_CLKGT15_READ_GT_CLK_SYSBUS_MEDIA1_RS_PERI_MASK                    0x20000000
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA2_RS_PERI_SHIFT                  30
#define PERI_CRG_CLKGT15_READ_GT_CLK_MAINBUS_MEDIA2_RS_PERI_MASK                   0x40000000
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_MEDIA2_RS_PERI_SHIFT                   31
#define PERI_CRG_CLKGT15_READ_GT_CLK_CFGBUS_MEDIA2_RS_PERI_MASK                    0x80000000
#define PERI_CRG_CLKST15                           0x005c
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_CPU_TRACE_RS_PERI_SHIFT                     0
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_CPU_TRACE_RS_PERI_MASK                      0x00000001
#define PERI_CRG_CLKST15_ST_PCLK_CRG_CPU_RS_PERI_SHIFT                             1
#define PERI_CRG_CLKST15_ST_PCLK_CRG_CPU_RS_PERI_MASK                              0x00000002
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_SHIFT                 2
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU_SYSMEM01_RS_PERI_MASK                  0x00000004
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_SHIFT                 3
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU_SYSMEM23_RS_PERI_MASK                  0x00000008
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_LPIS_RS_PERI_SHIFT                          4
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_LPIS_RS_PERI_MASK                           0x00000010
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_DSI_RS_PERI_SHIFT                           5
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_DSI_RS_PERI_MASK                            0x00000020
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_CPU_RS_PERI_SHIFT                           6
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_CPU_RS_PERI_MASK                            0x00000040
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_CPU_RS_PERI_SHIFT                           7
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_CPU_RS_PERI_MASK                            0x00000080
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_GPU_RS_PERI_SHIFT                          8
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_GPU_RS_PERI_MASK                           0x00000100
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_HSS1_RS_PERI_SHIFT                          9
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_HSS1_RS_PERI_MASK                           0x00000200
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_ISPMCU_RS_PERI_SHIFT                        10
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_ISPMCU_RS_PERI_MASK                         0x00000400
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_GPU_RS_PERI_SHIFT                           12
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_GPU_RS_PERI_MASK                            0x00001000
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_NPU_ATB_RS_PERI_SHIFT                       13
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_NPU_ATB_RS_PERI_MASK                        0x00002000
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_NPU_CFG_RS_PERI_SHIFT                       14
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_NPU_CFG_RS_PERI_MASK                        0x00004000
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_NPU_RS_PERI_SHIFT                          15
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_NPU_RS_PERI_MASK                           0x00008000
#define PERI_CRG_CLKST15_ST_CLK_SYSMEM01_ELA_RS_PERI_SHIFT                         16
#define PERI_CRG_CLKST15_ST_CLK_SYSMEM01_ELA_RS_PERI_MASK                          0x00010000
#define PERI_CRG_CLKST15_ST_CLK_SYSMEM23_ELA_RS_PERI_SHIFT                         17
#define PERI_CRG_CLKST15_ST_CLK_SYSMEM23_ELA_RS_PERI_MASK                          0x00020000
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_MEDIA1_RS_PERI_SHIFT                       19
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_MEDIA1_RS_PERI_MASK                        0x00080000
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI3_RS_PERI_SHIFT                              21
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI3_RS_PERI_MASK                               0x00200000
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI2_RS_PERI_SHIFT                              22
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI2_RS_PERI_MASK                               0x00400000
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI1_RS_PERI_SHIFT                              23
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI1_RS_PERI_MASK                               0x00800000
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI0_RS_PERI_SHIFT                              24
#define PERI_CRG_CLKST15_ST_CLK_DP_IPI0_RS_PERI_MASK                               0x01000000
#define PERI_CRG_CLKST15_ST_CLK_DSI_IPI1_RS_PERI_SHIFT                             25
#define PERI_CRG_CLKST15_ST_CLK_DSI_IPI1_RS_PERI_MASK                              0x02000000
#define PERI_CRG_CLKST15_ST_CLK_DSI_IPI0_RS_PERI_SHIFT                             26
#define PERI_CRG_CLKST15_ST_CLK_DSI_IPI0_RS_PERI_MASK                              0x04000000
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_SHIFT                   27
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_CPU2SYSMEM_RS_PERI_MASK                    0x08000000
#define PERI_CRG_CLKST15_ST_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_SHIFT                    28
#define PERI_CRG_CLKST15_ST_CLK_SYS0CFGBUS_MEDIA1_RS_PERI_MASK                     0x10000000
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_MEDIA1_RS_PERI_SHIFT                        29
#define PERI_CRG_CLKST15_ST_CLK_SYSBUS_MEDIA1_RS_PERI_MASK                         0x20000000
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_MEDIA2_RS_PERI_SHIFT                       30
#define PERI_CRG_CLKST15_ST_CLK_MAINBUS_MEDIA2_RS_PERI_MASK                        0x40000000
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_MEDIA2_RS_PERI_SHIFT                        31
#define PERI_CRG_CLKST15_ST_CLK_CFGBUS_MEDIA2_RS_PERI_MASK                         0x80000000
#define PERI_CRG_CLKGT16_SET                       0x0060
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_DDRC_RS_PERI_SHIFT                     0
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_DDRCA_RS_PERI_SHIFT                    1
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWNPU_RS_PERI_SHIFT                    2
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_SYS1_RS_PERI_SHIFT                      3
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_UHAP3_RS_PERI_SHIFT                    4
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_UHAP2_RS_PERI_SHIFT                    5
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_UHAP1_RS_PERI_SHIFT                    6
#define PERI_CRG_CLKGT16_SET_GT_CLK_MAINBUS_UHAP0_RS_PERI_SHIFT                    7
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_SHIFT               12
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_SHIFT               13
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_SHIFT               14
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_SHIFT               15
#define PERI_CRG_CLKGT16_SET_GT_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_SHIFT            16
#define PERI_CRG_CLKGT16_SET_GT_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_SHIFT            17
#define PERI_CRG_CLKGT16_SET_GT_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_SHIFT            18
#define PERI_CRG_CLKGT16_SET_GT_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_SHIFT            19
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWCPU_RS_PERI_SHIFT                    20
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWGPU_RS_PERI_SHIFT                    21
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWMEDIA2_RS_PERI_SHIFT                 22
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWMEDIA1_RS_PERI_SHIFT                 23
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MFWCSI_RS_PERI_SHIFT                    24
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_MEDIA1_RS_PERI_SHIFT                    27
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_CSIIOCP_RS_PERI_SHIFT                   28
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_HSS2IOCP_RS_PERI_SHIFT                  29
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_PERIRIOCP_RS_PERI_SHIFT                 30
#define PERI_CRG_CLKGT16_SET_GT_CLK_CFGBUS_PERILIOCP_RS_PERI_SHIFT                 31
#define PERI_CRG_CLKGT16_CLR                       0x0064
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_DDRC_RS_PERI_SHIFT                     0
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_DDRCA_RS_PERI_SHIFT                    1
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWNPU_RS_PERI_SHIFT                    2
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_SYS1_RS_PERI_SHIFT                      3
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_UHAP3_RS_PERI_SHIFT                    4
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_UHAP2_RS_PERI_SHIFT                    5
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_UHAP1_RS_PERI_SHIFT                    6
#define PERI_CRG_CLKGT16_CLR_GT_CLK_MAINBUS_UHAP0_RS_PERI_SHIFT                    7
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_SHIFT               12
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_SHIFT               13
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_SHIFT               14
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_SHIFT               15
#define PERI_CRG_CLKGT16_CLR_GT_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_SHIFT            16
#define PERI_CRG_CLKGT16_CLR_GT_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_SHIFT            17
#define PERI_CRG_CLKGT16_CLR_GT_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_SHIFT            18
#define PERI_CRG_CLKGT16_CLR_GT_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_SHIFT            19
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWCPU_RS_PERI_SHIFT                    20
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWGPU_RS_PERI_SHIFT                    21
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWMEDIA2_RS_PERI_SHIFT                 22
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWMEDIA1_RS_PERI_SHIFT                 23
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MFWCSI_RS_PERI_SHIFT                    24
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_MEDIA1_RS_PERI_SHIFT                    27
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_CSIIOCP_RS_PERI_SHIFT                   28
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_HSS2IOCP_RS_PERI_SHIFT                  29
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_PERIRIOCP_RS_PERI_SHIFT                 30
#define PERI_CRG_CLKGT16_CLR_GT_CLK_CFGBUS_PERILIOCP_RS_PERI_SHIFT                 31
#define PERI_CRG_CLKGT16_READ                      0x0068
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_DDRC_RS_PERI_SHIFT                    0
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_DDRC_RS_PERI_MASK                     0x00000001
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_DDRCA_RS_PERI_SHIFT                   1
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_DDRCA_RS_PERI_MASK                    0x00000002
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWNPU_RS_PERI_SHIFT                   2
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWNPU_RS_PERI_MASK                    0x00000004
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_SYS1_RS_PERI_SHIFT                     3
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_SYS1_RS_PERI_MASK                      0x00000008
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP3_RS_PERI_SHIFT                   4
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP3_RS_PERI_MASK                    0x00000010
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP2_RS_PERI_SHIFT                   5
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP2_RS_PERI_MASK                    0x00000020
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP1_RS_PERI_SHIFT                   6
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP1_RS_PERI_MASK                    0x00000040
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP0_RS_PERI_SHIFT                   7
#define PERI_CRG_CLKGT16_READ_GT_CLK_MAINBUS_UHAP0_RS_PERI_MASK                    0x00000080
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_SHIFT              12
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_MASK               0x00001000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_SHIFT              13
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_MASK               0x00002000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_SHIFT              14
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_MASK               0x00004000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_SHIFT              15
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_MASK               0x00008000
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_SHIFT           16
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_MASK            0x00010000
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_SHIFT           17
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_MASK            0x00020000
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_SHIFT           18
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_MASK            0x00040000
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_SHIFT           19
#define PERI_CRG_CLKGT16_READ_GT_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_MASK            0x00080000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWCPU_RS_PERI_SHIFT                   20
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWCPU_RS_PERI_MASK                    0x00100000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWGPU_RS_PERI_SHIFT                   21
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWGPU_RS_PERI_MASK                    0x00200000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWMEDIA2_RS_PERI_SHIFT                22
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWMEDIA2_RS_PERI_MASK                 0x00400000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWMEDIA1_RS_PERI_SHIFT                23
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWMEDIA1_RS_PERI_MASK                 0x00800000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWCSI_RS_PERI_SHIFT                   24
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MFWCSI_RS_PERI_MASK                    0x01000000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MEDIA1_RS_PERI_SHIFT                   27
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_MEDIA1_RS_PERI_MASK                    0x08000000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_CSIIOCP_RS_PERI_SHIFT                  28
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_CSIIOCP_RS_PERI_MASK                   0x10000000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_HSS2IOCP_RS_PERI_SHIFT                 29
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_HSS2IOCP_RS_PERI_MASK                  0x20000000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_PERIRIOCP_RS_PERI_SHIFT                30
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_PERIRIOCP_RS_PERI_MASK                 0x40000000
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_PERILIOCP_RS_PERI_SHIFT                31
#define PERI_CRG_CLKGT16_READ_GT_CLK_CFGBUS_PERILIOCP_RS_PERI_MASK                 0x80000000
#define PERI_CRG_CLKST16                           0x006c
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_DDRC_RS_PERI_SHIFT                         0
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_DDRC_RS_PERI_MASK                          0x00000001
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_DDRCA_RS_PERI_SHIFT                        1
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_DDRCA_RS_PERI_MASK                         0x00000002
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWNPU_RS_PERI_SHIFT                        2
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWNPU_RS_PERI_MASK                         0x00000004
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_SYS1_RS_PERI_SHIFT                          3
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_SYS1_RS_PERI_MASK                           0x00000008
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP3_RS_PERI_SHIFT                        4
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP3_RS_PERI_MASK                         0x00000010
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP2_RS_PERI_SHIFT                        5
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP2_RS_PERI_MASK                         0x00000020
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP1_RS_PERI_SHIFT                        6
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP1_RS_PERI_MASK                         0x00000040
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP0_RS_PERI_SHIFT                        7
#define PERI_CRG_CLKST16_ST_CLK_MAINBUS_UHAP0_RS_PERI_MASK                         0x00000080
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_SHIFT                   12
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP3_RS_PERI_MASK                    0x00001000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP2_RS_PERI_MASK                    0x00002000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_SHIFT                   14
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP1_RS_PERI_MASK                    0x00004000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_SHIFT                   15
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_BC_SYSMEMP0_RS_PERI_MASK                    0x00008000
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_SHIFT                16
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRD_RS_PERI_MASK                 0x00010000
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_SHIFT                17
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRC_RS_PERI_MASK                 0x00020000
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_SHIFT                18
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRB_RS_PERI_MASK                 0x00040000
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_SHIFT                19
#define PERI_CRG_CLKST16_ST_CLK_SYSBUS_BROADCAST_DDRA_RS_PERI_MASK                 0x00080000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWCPU_RS_PERI_SHIFT                        20
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWCPU_RS_PERI_MASK                         0x00100000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWGPU_RS_PERI_SHIFT                        21
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWGPU_RS_PERI_MASK                         0x00200000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWMEDIA2_RS_PERI_SHIFT                     22
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWMEDIA2_RS_PERI_MASK                      0x00400000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWMEDIA1_RS_PERI_SHIFT                     23
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWMEDIA1_RS_PERI_MASK                      0x00800000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWCSI_RS_PERI_SHIFT                        24
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MFWCSI_RS_PERI_MASK                         0x01000000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MEDIA1_RS_PERI_SHIFT                        27
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_MEDIA1_RS_PERI_MASK                         0x08000000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_CSIIOCP_RS_PERI_SHIFT                       28
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_CSIIOCP_RS_PERI_MASK                        0x10000000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_HSS2IOCP_RS_PERI_SHIFT                      29
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_HSS2IOCP_RS_PERI_MASK                       0x20000000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_PERIRIOCP_RS_PERI_SHIFT                     30
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_PERIRIOCP_RS_PERI_MASK                      0x40000000
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_PERILIOCP_RS_PERI_SHIFT                     31
#define PERI_CRG_CLKST16_ST_CLK_CFGBUS_PERILIOCP_RS_PERI_MASK                      0x80000000
#define PERI_CRG_CLKGT17_SET                       0x0070
#define PERI_CRG_CLKGT17_SET_GT_CLK_UFS_ELA_RS_PERI_SHIFT                          6
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SATELLITE_RS_PERI_SHIFT                 7
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_CHANNEL3_RS_PERI_SHIFT                  8
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_CHANNEL3_RS_PERI_SHIFT                  9
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_SHIFT             10
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SYS1HSS2_RS_PERI_SHIFT                  11
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SYS0XRSE_RS_PERI_SHIFT                  12
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SYS0DSI_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_SYS0HSS1_RS_PERI_SHIFT                  14
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_PERILIOCP_RS_PERI_SHIFT                 15
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_SATELLITE_RS_PERI_SHIFT                 16
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_CSI_RS_PERI_SHIFT                       17
#define PERI_CRG_CLKGT17_SET_GT_CLK_XRSEAO_RS_PERI_SHIFT                           21
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_HSS2SYS1_RS_PERI_SHIFT                  22
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_HSS2SYS1_RS_PERI_SHIFT                  23
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_HSS1SYS0_RS_PERI_SHIFT                  24
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_HSS1SYS0_RS_PERI_SHIFT                  25
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_LPISLPCTRL_RS_PERI_SHIFT                26
#define PERI_CRG_CLKGT17_SET_GT_CLK_CFGBUS_LPISTRACE_RS_PERI_SHIFT                 27
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_LPISBC_RS_PERI_SHIFT                    28
#define PERI_CRG_CLKGT17_SET_GT_CLK_SYSBUS_LPISSYS0_RS_PERI_SHIFT                  29
#define PERI_CRG_CLKGT17_SET_GT_CLK_MAINBUS_DDRD_RS_PERI_SHIFT                     30
#define PERI_CRG_CLKGT17_SET_GT_CLK_MAINBUS_DDRB_RS_PERI_SHIFT                     31
#define PERI_CRG_CLKGT17_CLR                       0x0074
#define PERI_CRG_CLKGT17_CLR_GT_CLK_UFS_ELA_RS_PERI_SHIFT                          6
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SATELLITE_RS_PERI_SHIFT                 7
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_CHANNEL3_RS_PERI_SHIFT                  8
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_CHANNEL3_RS_PERI_SHIFT                  9
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_SHIFT             10
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SYS1HSS2_RS_PERI_SHIFT                  11
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SYS0XRSE_RS_PERI_SHIFT                  12
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SYS0DSI_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_SYS0HSS1_RS_PERI_SHIFT                  14
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_PERILIOCP_RS_PERI_SHIFT                 15
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_SATELLITE_RS_PERI_SHIFT                 16
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_CSI_RS_PERI_SHIFT                       17
#define PERI_CRG_CLKGT17_CLR_GT_CLK_XRSEAO_RS_PERI_SHIFT                           21
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_HSS2SYS1_RS_PERI_SHIFT                  22
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_HSS2SYS1_RS_PERI_SHIFT                  23
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_HSS1SYS0_RS_PERI_SHIFT                  24
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_HSS1SYS0_RS_PERI_SHIFT                  25
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_LPISLPCTRL_RS_PERI_SHIFT                26
#define PERI_CRG_CLKGT17_CLR_GT_CLK_CFGBUS_LPISTRACE_RS_PERI_SHIFT                 27
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_LPISBC_RS_PERI_SHIFT                    28
#define PERI_CRG_CLKGT17_CLR_GT_CLK_SYSBUS_LPISSYS0_RS_PERI_SHIFT                  29
#define PERI_CRG_CLKGT17_CLR_GT_CLK_MAINBUS_DDRD_RS_PERI_SHIFT                     30
#define PERI_CRG_CLKGT17_CLR_GT_CLK_MAINBUS_DDRB_RS_PERI_SHIFT                     31
#define PERI_CRG_CLKGT17_READ                      0x0078
#define PERI_CRG_CLKGT17_READ_GT_CLK_UFS_ELA_RS_PERI_SHIFT                         6
#define PERI_CRG_CLKGT17_READ_GT_CLK_UFS_ELA_RS_PERI_MASK                          0x00000040
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SATELLITE_RS_PERI_SHIFT                7
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SATELLITE_RS_PERI_MASK                 0x00000080
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_CHANNEL3_RS_PERI_SHIFT                 8
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_CHANNEL3_RS_PERI_MASK                  0x00000100
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_CHANNEL3_RS_PERI_SHIFT                 9
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_CHANNEL3_RS_PERI_MASK                  0x00000200
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_SHIFT            10
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_MASK             0x00000400
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS1HSS2_RS_PERI_SHIFT                 11
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS1HSS2_RS_PERI_MASK                  0x00000800
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0XRSE_RS_PERI_SHIFT                 12
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0XRSE_RS_PERI_MASK                  0x00001000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0DSI_RS_PERI_SHIFT                  13
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0DSI_RS_PERI_MASK                   0x00002000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0HSS1_RS_PERI_SHIFT                 14
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_SYS0HSS1_RS_PERI_MASK                  0x00004000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_PERILIOCP_RS_PERI_SHIFT                15
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_PERILIOCP_RS_PERI_MASK                 0x00008000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_SATELLITE_RS_PERI_SHIFT                16
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_SATELLITE_RS_PERI_MASK                 0x00010000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_CSI_RS_PERI_SHIFT                      17
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_CSI_RS_PERI_MASK                       0x00020000
#define PERI_CRG_CLKGT17_READ_GT_CLK_XRSEAO_RS_PERI_SHIFT                          21
#define PERI_CRG_CLKGT17_READ_GT_CLK_XRSEAO_RS_PERI_MASK                           0x00200000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_HSS2SYS1_RS_PERI_SHIFT                 22
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_HSS2SYS1_RS_PERI_MASK                  0x00400000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_HSS2SYS1_RS_PERI_SHIFT                 23
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_HSS2SYS1_RS_PERI_MASK                  0x00800000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_HSS1SYS0_RS_PERI_SHIFT                 24
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_HSS1SYS0_RS_PERI_MASK                  0x01000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_HSS1SYS0_RS_PERI_SHIFT                 25
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_HSS1SYS0_RS_PERI_MASK                  0x02000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_LPISLPCTRL_RS_PERI_SHIFT               26
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_LPISLPCTRL_RS_PERI_MASK                0x04000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_LPISTRACE_RS_PERI_SHIFT                27
#define PERI_CRG_CLKGT17_READ_GT_CLK_CFGBUS_LPISTRACE_RS_PERI_MASK                 0x08000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_LPISBC_RS_PERI_SHIFT                   28
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_LPISBC_RS_PERI_MASK                    0x10000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_LPISSYS0_RS_PERI_SHIFT                 29
#define PERI_CRG_CLKGT17_READ_GT_CLK_SYSBUS_LPISSYS0_RS_PERI_MASK                  0x20000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_MAINBUS_DDRD_RS_PERI_SHIFT                    30
#define PERI_CRG_CLKGT17_READ_GT_CLK_MAINBUS_DDRD_RS_PERI_MASK                     0x40000000
#define PERI_CRG_CLKGT17_READ_GT_CLK_MAINBUS_DDRB_RS_PERI_SHIFT                    31
#define PERI_CRG_CLKGT17_READ_GT_CLK_MAINBUS_DDRB_RS_PERI_MASK                     0x80000000
#define PERI_CRG_CLKST17                           0x007c
#define PERI_CRG_CLKST17_ST_CLK_UFS_ELA_RS_PERI_SHIFT                              6
#define PERI_CRG_CLKST17_ST_CLK_UFS_ELA_RS_PERI_MASK                               0x00000040
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SATELLITE_RS_PERI_SHIFT                     7
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SATELLITE_RS_PERI_MASK                      0x00000080
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_CHANNEL3_RS_PERI_SHIFT                      8
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_CHANNEL3_RS_PERI_MASK                       0x00000100
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_CHANNEL3_RS_PERI_SHIFT                      9
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_CHANNEL3_RS_PERI_MASK                       0x00000200
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_SHIFT                 10
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS1SATELLITE_RS_PERI_MASK                  0x00000400
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS1HSS2_RS_PERI_SHIFT                      11
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS1HSS2_RS_PERI_MASK                       0x00000800
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0XRSE_RS_PERI_SHIFT                      12
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0XRSE_RS_PERI_MASK                       0x00001000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0DSI_RS_PERI_SHIFT                       13
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0DSI_RS_PERI_MASK                        0x00002000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0HSS1_RS_PERI_SHIFT                      14
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_SYS0HSS1_RS_PERI_MASK                       0x00004000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_PERILIOCP_RS_PERI_SHIFT                     15
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_PERILIOCP_RS_PERI_MASK                      0x00008000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_SATELLITE_RS_PERI_SHIFT                     16
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_SATELLITE_RS_PERI_MASK                      0x00010000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_CSI_RS_PERI_SHIFT                           17
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_CSI_RS_PERI_MASK                            0x00020000
#define PERI_CRG_CLKST17_ST_CLK_XRSEAO_RS_PERI_SHIFT                               21
#define PERI_CRG_CLKST17_ST_CLK_XRSEAO_RS_PERI_MASK                                0x00200000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_HSS2SYS1_RS_PERI_SHIFT                      22
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_HSS2SYS1_RS_PERI_MASK                       0x00400000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_HSS2SYS1_RS_PERI_SHIFT                      23
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_HSS2SYS1_RS_PERI_MASK                       0x00800000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_HSS1SYS0_RS_PERI_SHIFT                      24
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_HSS1SYS0_RS_PERI_MASK                       0x01000000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_HSS1SYS0_RS_PERI_SHIFT                      25
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_HSS1SYS0_RS_PERI_MASK                       0x02000000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_LPISLPCTRL_RS_PERI_SHIFT                    26
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_LPISLPCTRL_RS_PERI_MASK                     0x04000000
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_LPISTRACE_RS_PERI_SHIFT                     27
#define PERI_CRG_CLKST17_ST_CLK_CFGBUS_LPISTRACE_RS_PERI_MASK                      0x08000000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_LPISBC_RS_PERI_SHIFT                        28
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_LPISBC_RS_PERI_MASK                         0x10000000
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_LPISSYS0_RS_PERI_SHIFT                      29
#define PERI_CRG_CLKST17_ST_CLK_SYSBUS_LPISSYS0_RS_PERI_MASK                       0x20000000
#define PERI_CRG_CLKST17_ST_CLK_MAINBUS_DDRD_RS_PERI_SHIFT                         30
#define PERI_CRG_CLKST17_ST_CLK_MAINBUS_DDRD_RS_PERI_MASK                          0x40000000
#define PERI_CRG_CLKST17_ST_CLK_MAINBUS_DDRB_RS_PERI_SHIFT                         31
#define PERI_CRG_CLKST17_ST_CLK_MAINBUS_DDRB_RS_PERI_MASK                          0x80000000
#define PERI_CRG_RST0_SET                          0x0100
#define PERI_CRG_RST0_SET_IP_PRST_PERI_SPINLOCK_N_SHIFT                            0
#define PERI_CRG_RST0_SET_IP_PRST_PERI_TIMER_NS_N_SHIFT                            1
#define PERI_CRG_RST0_SET_IP_PRST_PERI_WDT0_N_SHIFT                                2
#define PERI_CRG_RST0_SET_IP_PRST_PERI_WDT1_N_SHIFT                                3
#define PERI_CRG_RST0_SET_IP_RST_PERI_WDT0_N_SHIFT                                 4
#define PERI_CRG_RST0_SET_IP_RST_PERI_WDT1_N_SHIFT                                 5
#define PERI_CRG_RST0_SET_IP_PRST_PERI_IPC1_N_SHIFT                                6
#define PERI_CRG_RST0_SET_IP_PRST_PERI_IPC2_N_SHIFT                                7
#define PERI_CRG_RST0_SET_IP_PRST_PERI_IPC3_N_SHIFT                                8
#define PERI_CRG_RST0_SET_IP_RST_I3C0_N_SHIFT                                      9
#define PERI_CRG_RST0_SET_IP_RST_I3C2_N_SHIFT                                      10
#define PERI_CRG_RST0_SET_IP_RST_I3C3_N_SHIFT                                      11
#define PERI_CRG_RST0_SET_IP_RST_I3C4_N_SHIFT                                      12
#define PERI_CRG_RST0_SET_IP_PRST_HSS2_DJTAG_N_SHIFT                               13
#define PERI_CRG_RST0_SET_IP_RST_PERI_TIMER0_N_SHIFT                               15
#define PERI_CRG_RST0_SET_IP_RST_PERI_TIMER1_N_SHIFT                               16
#define PERI_CRG_RST0_SET_IP_RST_PERI_TIMER2_N_SHIFT                               17
#define PERI_CRG_RST0_SET_IP_RST_PERI_TIMER3_N_SHIFT                               18
#define PERI_CRG_RST0_SET_IP_RST_CSI_N_SHIFT                                       19
#define PERI_CRG_RST0_SET_IP_RST_CSI_CRG_N_SHIFT                                   20
#define PERI_CRG_RST0_SET_IP_RST_DSI_N_SHIFT                                       21
#define PERI_CRG_RST0_SET_IP_RST_DSI_CRG_N_SHIFT                                   22
#define PERI_CRG_RST0_SET_IP_RST_GPU_SUBCHIP_DEBUG_PCMP_N_SHIFT                    23
#define PERI_CRG_RST0_SET_IP_RST_PERFSTAT_N_SHIFT                                  24
#define PERI_CRG_RST0_SET_IP_RST_DEBUG_APB_CPU_N_SHIFT                             25
#define PERI_CRG_RST0_CLR                          0x0104
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_SPINLOCK_N_SHIFT                            0
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_TIMER_NS_N_SHIFT                            1
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_WDT0_N_SHIFT                                2
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_WDT1_N_SHIFT                                3
#define PERI_CRG_RST0_CLR_IP_RST_PERI_WDT0_N_SHIFT                                 4
#define PERI_CRG_RST0_CLR_IP_RST_PERI_WDT1_N_SHIFT                                 5
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_IPC1_N_SHIFT                                6
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_IPC2_N_SHIFT                                7
#define PERI_CRG_RST0_CLR_IP_PRST_PERI_IPC3_N_SHIFT                                8
#define PERI_CRG_RST0_CLR_IP_RST_I3C0_N_SHIFT                                      9
#define PERI_CRG_RST0_CLR_IP_RST_I3C2_N_SHIFT                                      10
#define PERI_CRG_RST0_CLR_IP_RST_I3C3_N_SHIFT                                      11
#define PERI_CRG_RST0_CLR_IP_RST_I3C4_N_SHIFT                                      12
#define PERI_CRG_RST0_CLR_IP_PRST_HSS2_DJTAG_N_SHIFT                               13
#define PERI_CRG_RST0_CLR_IP_RST_PERI_TIMER0_N_SHIFT                               15
#define PERI_CRG_RST0_CLR_IP_RST_PERI_TIMER1_N_SHIFT                               16
#define PERI_CRG_RST0_CLR_IP_RST_PERI_TIMER2_N_SHIFT                               17
#define PERI_CRG_RST0_CLR_IP_RST_PERI_TIMER3_N_SHIFT                               18
#define PERI_CRG_RST0_CLR_IP_RST_CSI_N_SHIFT                                       19
#define PERI_CRG_RST0_CLR_IP_RST_CSI_CRG_N_SHIFT                                   20
#define PERI_CRG_RST0_CLR_IP_RST_DSI_N_SHIFT                                       21
#define PERI_CRG_RST0_CLR_IP_RST_DSI_CRG_N_SHIFT                                   22
#define PERI_CRG_RST0_CLR_IP_RST_GPU_SUBCHIP_DEBUG_PCMP_N_SHIFT                    23
#define PERI_CRG_RST0_CLR_IP_RST_PERFSTAT_N_SHIFT                                  24
#define PERI_CRG_RST0_CLR_IP_RST_DEBUG_APB_CPU_N_SHIFT                             25
#define PERI_CRG_RST0_READ                         0x0108
#define PERI_CRG_RST0_READ_IP_PRST_PERI_SPINLOCK_N_SHIFT                           0
#define PERI_CRG_RST0_READ_IP_PRST_PERI_SPINLOCK_N_MASK                            0x00000001
#define PERI_CRG_RST0_READ_IP_PRST_PERI_TIMER_NS_N_SHIFT                           1
#define PERI_CRG_RST0_READ_IP_PRST_PERI_TIMER_NS_N_MASK                            0x00000002
#define PERI_CRG_RST0_READ_IP_PRST_PERI_WDT0_N_SHIFT                               2
#define PERI_CRG_RST0_READ_IP_PRST_PERI_WDT0_N_MASK                                0x00000004
#define PERI_CRG_RST0_READ_IP_PRST_PERI_WDT1_N_SHIFT                               3
#define PERI_CRG_RST0_READ_IP_PRST_PERI_WDT1_N_MASK                                0x00000008
#define PERI_CRG_RST0_READ_IP_RST_PERI_WDT0_N_SHIFT                                4
#define PERI_CRG_RST0_READ_IP_RST_PERI_WDT0_N_MASK                                 0x00000010
#define PERI_CRG_RST0_READ_IP_RST_PERI_WDT1_N_SHIFT                                5
#define PERI_CRG_RST0_READ_IP_RST_PERI_WDT1_N_MASK                                 0x00000020
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC1_N_SHIFT                               6
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC1_N_MASK                                0x00000040
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC2_N_SHIFT                               7
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC2_N_MASK                                0x00000080
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC3_N_SHIFT                               8
#define PERI_CRG_RST0_READ_IP_PRST_PERI_IPC3_N_MASK                                0x00000100
#define PERI_CRG_RST0_READ_IP_RST_I3C0_N_SHIFT                                     9
#define PERI_CRG_RST0_READ_IP_RST_I3C0_N_MASK                                      0x00000200
#define PERI_CRG_RST0_READ_IP_RST_I3C2_N_SHIFT                                     10
#define PERI_CRG_RST0_READ_IP_RST_I3C2_N_MASK                                      0x00000400
#define PERI_CRG_RST0_READ_IP_RST_I3C3_N_SHIFT                                     11
#define PERI_CRG_RST0_READ_IP_RST_I3C3_N_MASK                                      0x00000800
#define PERI_CRG_RST0_READ_IP_RST_I3C4_N_SHIFT                                     12
#define PERI_CRG_RST0_READ_IP_RST_I3C4_N_MASK                                      0x00001000
#define PERI_CRG_RST0_READ_IP_PRST_HSS2_DJTAG_N_SHIFT                              13
#define PERI_CRG_RST0_READ_IP_PRST_HSS2_DJTAG_N_MASK                               0x00002000
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER0_N_SHIFT                              15
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER0_N_MASK                               0x00008000
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER1_N_SHIFT                              16
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER1_N_MASK                               0x00010000
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER2_N_SHIFT                              17
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER2_N_MASK                               0x00020000
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER3_N_SHIFT                              18
#define PERI_CRG_RST0_READ_IP_RST_PERI_TIMER3_N_MASK                               0x00040000
#define PERI_CRG_RST0_READ_IP_RST_CSI_N_SHIFT                                      19
#define PERI_CRG_RST0_READ_IP_RST_CSI_N_MASK                                       0x00080000
#define PERI_CRG_RST0_READ_IP_RST_CSI_CRG_N_SHIFT                                  20
#define PERI_CRG_RST0_READ_IP_RST_CSI_CRG_N_MASK                                   0x00100000
#define PERI_CRG_RST0_READ_IP_RST_DSI_N_SHIFT                                      21
#define PERI_CRG_RST0_READ_IP_RST_DSI_N_MASK                                       0x00200000
#define PERI_CRG_RST0_READ_IP_RST_DSI_CRG_N_SHIFT                                  22
#define PERI_CRG_RST0_READ_IP_RST_DSI_CRG_N_MASK                                   0x00400000
#define PERI_CRG_RST0_READ_IP_RST_GPU_SUBCHIP_DEBUG_PCMP_N_SHIFT                   23
#define PERI_CRG_RST0_READ_IP_RST_GPU_SUBCHIP_DEBUG_PCMP_N_MASK                    0x00800000
#define PERI_CRG_RST0_READ_IP_RST_PERFSTAT_N_SHIFT                                 24
#define PERI_CRG_RST0_READ_IP_RST_PERFSTAT_N_MASK                                  0x01000000
#define PERI_CRG_RST0_READ_IP_RST_DEBUG_APB_CPU_N_SHIFT                            25
#define PERI_CRG_RST0_READ_IP_RST_DEBUG_APB_CPU_N_MASK                             0x02000000
#define PERI_CRG_RST1_SET                          0x0110
#define PERI_CRG_RST1_SET_IP_RST_I2C0_N_SHIFT                                      0
#define PERI_CRG_RST1_SET_IP_RST_I2C1_N_SHIFT                                      1
#define PERI_CRG_RST1_SET_IP_RST_I2C2_N_SHIFT                                      2
#define PERI_CRG_RST1_SET_IP_RST_I2C3_N_SHIFT                                      3
#define PERI_CRG_RST1_SET_IP_RST_I2C4_N_SHIFT                                      4
#define PERI_CRG_RST1_SET_IP_RST_I2C5_N_SHIFT                                      5
#define PERI_CRG_RST1_SET_IP_RST_I2C6_N_SHIFT                                      6
#define PERI_CRG_RST1_SET_IP_RST_I2C7_N_SHIFT                                      7
#define PERI_CRG_RST1_SET_IP_RST_I2C8_N_SHIFT                                      8
#define PERI_CRG_RST1_SET_IP_RST_I2C9_N_SHIFT                                      9
#define PERI_CRG_RST1_SET_IP_RST_I2C11_N_SHIFT                                     11
#define PERI_CRG_RST1_SET_IP_RST_I2C12_N_SHIFT                                     12
#define PERI_CRG_RST1_SET_IP_RST_I2C13_N_SHIFT                                     13
#define PERI_CRG_RST1_SET_IP_RST_I2C14_N_SHIFT                                     14
#define PERI_CRG_RST1_SET_IP_RST_I2C15_N_SHIFT                                     15
#define PERI_CRG_RST1_SET_IP_RST_I2C16_N_SHIFT                                     16
#define PERI_CRG_RST1_SET_IP_RST_I2C17_N_SHIFT                                     17
#define PERI_CRG_RST1_SET_IP_RST_I2C18_N_SHIFT                                     18
#define PERI_CRG_RST1_SET_IP_RST_I2C19_N_SHIFT                                     19
#define PERI_CRG_RST1_SET_IP_RST_UART0_N_SHIFT                                     20
#define PERI_CRG_RST1_SET_IP_RST_UART1_N_SHIFT                                     21
#define PERI_CRG_RST1_SET_IP_RST_UART2_N_SHIFT                                     22
#define PERI_CRG_RST1_SET_IP_RST_UART3_N_SHIFT                                     23
#define PERI_CRG_RST1_SET_IP_RST_UART4_N_SHIFT                                     24
#define PERI_CRG_RST1_SET_IP_RST_UART5_N_SHIFT                                     25
#define PERI_CRG_RST1_SET_IP_RST_UART6_N_SHIFT                                     26
#define PERI_CRG_RST1_SET_IP_RST_UART7_N_SHIFT                                     27
#define PERI_CRG_RST1_SET_IP_RST_UART15_N_SHIFT                                    28
#define PERI_CRG_RST1_SET_IP_RST_PWM0_N_SHIFT                                      29
#define PERI_CRG_RST1_SET_IP_RST_PWM1_N_SHIFT                                      30
#define PERI_CRG_RST1_CLR                          0x0114
#define PERI_CRG_RST1_CLR_IP_RST_I2C0_N_SHIFT                                      0
#define PERI_CRG_RST1_CLR_IP_RST_I2C1_N_SHIFT                                      1
#define PERI_CRG_RST1_CLR_IP_RST_I2C2_N_SHIFT                                      2
#define PERI_CRG_RST1_CLR_IP_RST_I2C3_N_SHIFT                                      3
#define PERI_CRG_RST1_CLR_IP_RST_I2C4_N_SHIFT                                      4
#define PERI_CRG_RST1_CLR_IP_RST_I2C5_N_SHIFT                                      5
#define PERI_CRG_RST1_CLR_IP_RST_I2C6_N_SHIFT                                      6
#define PERI_CRG_RST1_CLR_IP_RST_I2C7_N_SHIFT                                      7
#define PERI_CRG_RST1_CLR_IP_RST_I2C8_N_SHIFT                                      8
#define PERI_CRG_RST1_CLR_IP_RST_I2C9_N_SHIFT                                      9
#define PERI_CRG_RST1_CLR_IP_RST_I2C11_N_SHIFT                                     11
#define PERI_CRG_RST1_CLR_IP_RST_I2C12_N_SHIFT                                     12
#define PERI_CRG_RST1_CLR_IP_RST_I2C13_N_SHIFT                                     13
#define PERI_CRG_RST1_CLR_IP_RST_I2C14_N_SHIFT                                     14
#define PERI_CRG_RST1_CLR_IP_RST_I2C15_N_SHIFT                                     15
#define PERI_CRG_RST1_CLR_IP_RST_I2C16_N_SHIFT                                     16
#define PERI_CRG_RST1_CLR_IP_RST_I2C17_N_SHIFT                                     17
#define PERI_CRG_RST1_CLR_IP_RST_I2C18_N_SHIFT                                     18
#define PERI_CRG_RST1_CLR_IP_RST_I2C19_N_SHIFT                                     19
#define PERI_CRG_RST1_CLR_IP_RST_UART0_N_SHIFT                                     20
#define PERI_CRG_RST1_CLR_IP_RST_UART1_N_SHIFT                                     21
#define PERI_CRG_RST1_CLR_IP_RST_UART2_N_SHIFT                                     22
#define PERI_CRG_RST1_CLR_IP_RST_UART3_N_SHIFT                                     23
#define PERI_CRG_RST1_CLR_IP_RST_UART4_N_SHIFT                                     24
#define PERI_CRG_RST1_CLR_IP_RST_UART5_N_SHIFT                                     25
#define PERI_CRG_RST1_CLR_IP_RST_UART6_N_SHIFT                                     26
#define PERI_CRG_RST1_CLR_IP_RST_UART7_N_SHIFT                                     27
#define PERI_CRG_RST1_CLR_IP_RST_UART15_N_SHIFT                                    28
#define PERI_CRG_RST1_CLR_IP_RST_PWM0_N_SHIFT                                      29
#define PERI_CRG_RST1_CLR_IP_RST_PWM1_N_SHIFT                                      30
#define PERI_CRG_RST1_READ                         0x0118
#define PERI_CRG_RST1_READ_IP_RST_I2C0_N_SHIFT                                     0
#define PERI_CRG_RST1_READ_IP_RST_I2C0_N_MASK                                      0x00000001
#define PERI_CRG_RST1_READ_IP_RST_I2C1_N_SHIFT                                     1
#define PERI_CRG_RST1_READ_IP_RST_I2C1_N_MASK                                      0x00000002
#define PERI_CRG_RST1_READ_IP_RST_I2C2_N_SHIFT                                     2
#define PERI_CRG_RST1_READ_IP_RST_I2C2_N_MASK                                      0x00000004
#define PERI_CRG_RST1_READ_IP_RST_I2C3_N_SHIFT                                     3
#define PERI_CRG_RST1_READ_IP_RST_I2C3_N_MASK                                      0x00000008
#define PERI_CRG_RST1_READ_IP_RST_I2C4_N_SHIFT                                     4
#define PERI_CRG_RST1_READ_IP_RST_I2C4_N_MASK                                      0x00000010
#define PERI_CRG_RST1_READ_IP_RST_I2C5_N_SHIFT                                     5
#define PERI_CRG_RST1_READ_IP_RST_I2C5_N_MASK                                      0x00000020
#define PERI_CRG_RST1_READ_IP_RST_I2C6_N_SHIFT                                     6
#define PERI_CRG_RST1_READ_IP_RST_I2C6_N_MASK                                      0x00000040
#define PERI_CRG_RST1_READ_IP_RST_I2C7_N_SHIFT                                     7
#define PERI_CRG_RST1_READ_IP_RST_I2C7_N_MASK                                      0x00000080
#define PERI_CRG_RST1_READ_IP_RST_I2C8_N_SHIFT                                     8
#define PERI_CRG_RST1_READ_IP_RST_I2C8_N_MASK                                      0x00000100
#define PERI_CRG_RST1_READ_IP_RST_I2C9_N_SHIFT                                     9
#define PERI_CRG_RST1_READ_IP_RST_I2C9_N_MASK                                      0x00000200
#define PERI_CRG_RST1_READ_IP_RST_I2C11_N_SHIFT                                    11
#define PERI_CRG_RST1_READ_IP_RST_I2C11_N_MASK                                     0x00000800
#define PERI_CRG_RST1_READ_IP_RST_I2C12_N_SHIFT                                    12
#define PERI_CRG_RST1_READ_IP_RST_I2C12_N_MASK                                     0x00001000
#define PERI_CRG_RST1_READ_IP_RST_I2C13_N_SHIFT                                    13
#define PERI_CRG_RST1_READ_IP_RST_I2C13_N_MASK                                     0x00002000
#define PERI_CRG_RST1_READ_IP_RST_I2C14_N_SHIFT                                    14
#define PERI_CRG_RST1_READ_IP_RST_I2C14_N_MASK                                     0x00004000
#define PERI_CRG_RST1_READ_IP_RST_I2C15_N_SHIFT                                    15
#define PERI_CRG_RST1_READ_IP_RST_I2C15_N_MASK                                     0x00008000
#define PERI_CRG_RST1_READ_IP_RST_I2C16_N_SHIFT                                    16
#define PERI_CRG_RST1_READ_IP_RST_I2C16_N_MASK                                     0x00010000
#define PERI_CRG_RST1_READ_IP_RST_I2C17_N_SHIFT                                    17
#define PERI_CRG_RST1_READ_IP_RST_I2C17_N_MASK                                     0x00020000
#define PERI_CRG_RST1_READ_IP_RST_I2C18_N_SHIFT                                    18
#define PERI_CRG_RST1_READ_IP_RST_I2C18_N_MASK                                     0x00040000
#define PERI_CRG_RST1_READ_IP_RST_I2C19_N_SHIFT                                    19
#define PERI_CRG_RST1_READ_IP_RST_I2C19_N_MASK                                     0x00080000
#define PERI_CRG_RST1_READ_IP_RST_UART0_N_SHIFT                                    20
#define PERI_CRG_RST1_READ_IP_RST_UART0_N_MASK                                     0x00100000
#define PERI_CRG_RST1_READ_IP_RST_UART1_N_SHIFT                                    21
#define PERI_CRG_RST1_READ_IP_RST_UART1_N_MASK                                     0x00200000
#define PERI_CRG_RST1_READ_IP_RST_UART2_N_SHIFT                                    22
#define PERI_CRG_RST1_READ_IP_RST_UART2_N_MASK                                     0x00400000
#define PERI_CRG_RST1_READ_IP_RST_UART3_N_SHIFT                                    23
#define PERI_CRG_RST1_READ_IP_RST_UART3_N_MASK                                     0x00800000
#define PERI_CRG_RST1_READ_IP_RST_UART4_N_SHIFT                                    24
#define PERI_CRG_RST1_READ_IP_RST_UART4_N_MASK                                     0x01000000
#define PERI_CRG_RST1_READ_IP_RST_UART5_N_SHIFT                                    25
#define PERI_CRG_RST1_READ_IP_RST_UART5_N_MASK                                     0x02000000
#define PERI_CRG_RST1_READ_IP_RST_UART6_N_SHIFT                                    26
#define PERI_CRG_RST1_READ_IP_RST_UART6_N_MASK                                     0x04000000
#define PERI_CRG_RST1_READ_IP_RST_UART7_N_SHIFT                                    27
#define PERI_CRG_RST1_READ_IP_RST_UART7_N_MASK                                     0x08000000
#define PERI_CRG_RST1_READ_IP_RST_UART15_N_SHIFT                                   28
#define PERI_CRG_RST1_READ_IP_RST_UART15_N_MASK                                    0x10000000
#define PERI_CRG_RST1_READ_IP_RST_PWM0_N_SHIFT                                     29
#define PERI_CRG_RST1_READ_IP_RST_PWM0_N_MASK                                      0x20000000
#define PERI_CRG_RST1_READ_IP_RST_PWM1_N_SHIFT                                     30
#define PERI_CRG_RST1_READ_IP_RST_PWM1_N_MASK                                      0x40000000
#define PERI_CRG_RST2_SET                          0x0120
#define PERI_CRG_RST2_SET_IP_PRST_I2C0_N_SHIFT                                     0
#define PERI_CRG_RST2_SET_IP_PRST_I2C1_N_SHIFT                                     1
#define PERI_CRG_RST2_SET_IP_PRST_I2C2_N_SHIFT                                     2
#define PERI_CRG_RST2_SET_IP_PRST_I2C3_N_SHIFT                                     3
#define PERI_CRG_RST2_SET_IP_PRST_I2C4_N_SHIFT                                     4
#define PERI_CRG_RST2_SET_IP_PRST_I2C5_N_SHIFT                                     5
#define PERI_CRG_RST2_SET_IP_PRST_I2C6_N_SHIFT                                     6
#define PERI_CRG_RST2_SET_IP_PRST_I2C7_N_SHIFT                                     7
#define PERI_CRG_RST2_SET_IP_PRST_I2C8_N_SHIFT                                     8
#define PERI_CRG_RST2_SET_IP_PRST_I2C9_N_SHIFT                                     9
#define PERI_CRG_RST2_SET_IP_PRST_I2C11_N_SHIFT                                    11
#define PERI_CRG_RST2_SET_IP_PRST_I2C12_N_SHIFT                                    12
#define PERI_CRG_RST2_SET_IP_PRST_I2C13_N_SHIFT                                    13
#define PERI_CRG_RST2_SET_IP_PRST_I2C14_N_SHIFT                                    14
#define PERI_CRG_RST2_SET_IP_PRST_I2C15_N_SHIFT                                    15
#define PERI_CRG_RST2_SET_IP_PRST_I2C16_N_SHIFT                                    16
#define PERI_CRG_RST2_SET_IP_PRST_I2C17_N_SHIFT                                    17
#define PERI_CRG_RST2_SET_IP_PRST_I2C18_N_SHIFT                                    18
#define PERI_CRG_RST2_SET_IP_PRST_I2C19_N_SHIFT                                    19
#define PERI_CRG_RST2_CLR                          0x0124
#define PERI_CRG_RST2_CLR_IP_PRST_I2C0_N_SHIFT                                     0
#define PERI_CRG_RST2_CLR_IP_PRST_I2C1_N_SHIFT                                     1
#define PERI_CRG_RST2_CLR_IP_PRST_I2C2_N_SHIFT                                     2
#define PERI_CRG_RST2_CLR_IP_PRST_I2C3_N_SHIFT                                     3
#define PERI_CRG_RST2_CLR_IP_PRST_I2C4_N_SHIFT                                     4
#define PERI_CRG_RST2_CLR_IP_PRST_I2C5_N_SHIFT                                     5
#define PERI_CRG_RST2_CLR_IP_PRST_I2C6_N_SHIFT                                     6
#define PERI_CRG_RST2_CLR_IP_PRST_I2C7_N_SHIFT                                     7
#define PERI_CRG_RST2_CLR_IP_PRST_I2C8_N_SHIFT                                     8
#define PERI_CRG_RST2_CLR_IP_PRST_I2C9_N_SHIFT                                     9
#define PERI_CRG_RST2_CLR_IP_PRST_I2C11_N_SHIFT                                    11
#define PERI_CRG_RST2_CLR_IP_PRST_I2C12_N_SHIFT                                    12
#define PERI_CRG_RST2_CLR_IP_PRST_I2C13_N_SHIFT                                    13
#define PERI_CRG_RST2_CLR_IP_PRST_I2C14_N_SHIFT                                    14
#define PERI_CRG_RST2_CLR_IP_PRST_I2C15_N_SHIFT                                    15
#define PERI_CRG_RST2_CLR_IP_PRST_I2C16_N_SHIFT                                    16
#define PERI_CRG_RST2_CLR_IP_PRST_I2C17_N_SHIFT                                    17
#define PERI_CRG_RST2_CLR_IP_PRST_I2C18_N_SHIFT                                    18
#define PERI_CRG_RST2_CLR_IP_PRST_I2C19_N_SHIFT                                    19
#define PERI_CRG_RST2_READ                         0x0128
#define PERI_CRG_RST2_READ_IP_PRST_I2C0_N_SHIFT                                    0
#define PERI_CRG_RST2_READ_IP_PRST_I2C0_N_MASK                                     0x00000001
#define PERI_CRG_RST2_READ_IP_PRST_I2C1_N_SHIFT                                    1
#define PERI_CRG_RST2_READ_IP_PRST_I2C1_N_MASK                                     0x00000002
#define PERI_CRG_RST2_READ_IP_PRST_I2C2_N_SHIFT                                    2
#define PERI_CRG_RST2_READ_IP_PRST_I2C2_N_MASK                                     0x00000004
#define PERI_CRG_RST2_READ_IP_PRST_I2C3_N_SHIFT                                    3
#define PERI_CRG_RST2_READ_IP_PRST_I2C3_N_MASK                                     0x00000008
#define PERI_CRG_RST2_READ_IP_PRST_I2C4_N_SHIFT                                    4
#define PERI_CRG_RST2_READ_IP_PRST_I2C4_N_MASK                                     0x00000010
#define PERI_CRG_RST2_READ_IP_PRST_I2C5_N_SHIFT                                    5
#define PERI_CRG_RST2_READ_IP_PRST_I2C5_N_MASK                                     0x00000020
#define PERI_CRG_RST2_READ_IP_PRST_I2C6_N_SHIFT                                    6
#define PERI_CRG_RST2_READ_IP_PRST_I2C6_N_MASK                                     0x00000040
#define PERI_CRG_RST2_READ_IP_PRST_I2C7_N_SHIFT                                    7
#define PERI_CRG_RST2_READ_IP_PRST_I2C7_N_MASK                                     0x00000080
#define PERI_CRG_RST2_READ_IP_PRST_I2C8_N_SHIFT                                    8
#define PERI_CRG_RST2_READ_IP_PRST_I2C8_N_MASK                                     0x00000100
#define PERI_CRG_RST2_READ_IP_PRST_I2C9_N_SHIFT                                    9
#define PERI_CRG_RST2_READ_IP_PRST_I2C9_N_MASK                                     0x00000200
#define PERI_CRG_RST2_READ_IP_PRST_I2C11_N_SHIFT                                   11
#define PERI_CRG_RST2_READ_IP_PRST_I2C11_N_MASK                                    0x00000800
#define PERI_CRG_RST2_READ_IP_PRST_I2C12_N_SHIFT                                   12
#define PERI_CRG_RST2_READ_IP_PRST_I2C12_N_MASK                                    0x00001000
#define PERI_CRG_RST2_READ_IP_PRST_I2C13_N_SHIFT                                   13
#define PERI_CRG_RST2_READ_IP_PRST_I2C13_N_MASK                                    0x00002000
#define PERI_CRG_RST2_READ_IP_PRST_I2C14_N_SHIFT                                   14
#define PERI_CRG_RST2_READ_IP_PRST_I2C14_N_MASK                                    0x00004000
#define PERI_CRG_RST2_READ_IP_PRST_I2C15_N_SHIFT                                   15
#define PERI_CRG_RST2_READ_IP_PRST_I2C15_N_MASK                                    0x00008000
#define PERI_CRG_RST2_READ_IP_PRST_I2C16_N_SHIFT                                   16
#define PERI_CRG_RST2_READ_IP_PRST_I2C16_N_MASK                                    0x00010000
#define PERI_CRG_RST2_READ_IP_PRST_I2C17_N_SHIFT                                   17
#define PERI_CRG_RST2_READ_IP_PRST_I2C17_N_MASK                                    0x00020000
#define PERI_CRG_RST2_READ_IP_PRST_I2C18_N_SHIFT                                   18
#define PERI_CRG_RST2_READ_IP_PRST_I2C18_N_MASK                                    0x00040000
#define PERI_CRG_RST2_READ_IP_PRST_I2C19_N_SHIFT                                   19
#define PERI_CRG_RST2_READ_IP_PRST_I2C19_N_MASK                                    0x00080000
#define PERI_CRG_CLKDIV0                           0x0200
#define PERI_CRG_CLKDIV0_DIV_PCLK_PERFMON_PERI_SHIFT                               0
#define PERI_CRG_CLKDIV0_DIV_PCLK_PERFMON_PERI_MASK                                0x0000003f
#define PERI_CRG_CLKDIV0_DIV_CLK_TIMER_H_SHIFT                                     6
#define PERI_CRG_CLKDIV0_DIV_CLK_TIMER_H_MASK                                      0x00000fc0
#define PERI_CRG_CLKDIV0_SC_GT_PCLK_PERFMON_PERI_SHIFT                             12
#define PERI_CRG_CLKDIV0_SC_GT_PCLK_PERFMON_PERI_MASK                              0x00001000
#define PERI_CRG_CLKDIV0_SC_GT_CLK_TIMER_H_SHIFT                                   13
#define PERI_CRG_CLKDIV0_SC_GT_CLK_TIMER_H_MASK                                    0x00002000
#define PERI_CRG_CLKDIV1                           0x020c
#define PERI_CRG_CLKDIV1_DIV_CLK_UART0_SHIFT                                       0
#define PERI_CRG_CLKDIV1_DIV_CLK_UART0_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV1_DIV_CLK_PWM_SHIFT                                         6
#define PERI_CRG_CLKDIV1_DIV_CLK_PWM_MASK                                          0x00000fc0
#define PERI_CRG_CLKDIV1_SC_GT_CLK_UART0_SHIFT                                     12
#define PERI_CRG_CLKDIV1_SC_GT_CLK_UART0_MASK                                      0x00001000
#define PERI_CRG_CLKDIV1_SC_GT_CLK_PWM_SHIFT                                       13
#define PERI_CRG_CLKDIV1_SC_GT_CLK_PWM_MASK                                        0x00002000
#define PERI_CRG_CLKDIV2                           0x0210
#define PERI_CRG_CLKDIV2_DIV_CLK_UART4_SHIFT                                       0
#define PERI_CRG_CLKDIV2_DIV_CLK_UART4_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV2_DIV_CLK_I2C_SHIFT                                         6
#define PERI_CRG_CLKDIV2_DIV_CLK_I2C_MASK                                          0x00000fc0
#define PERI_CRG_CLKDIV2_SC_GT_CLK_UART4_SHIFT                                     12
#define PERI_CRG_CLKDIV2_SC_GT_CLK_UART4_MASK                                      0x00001000
#define PERI_CRG_CLKDIV2_SC_GT_CLK_I2C_SHIFT                                       13
#define PERI_CRG_CLKDIV2_SC_GT_CLK_I2C_MASK                                        0x00002000
#define PERI_CRG_CLKDIV15                          0x0214
#define PERI_CRG_CLKDIV15_DIV_CLK_UART3_SHIFT                                      0
#define PERI_CRG_CLKDIV15_DIV_CLK_UART3_MASK                                       0x0000003f
#define PERI_CRG_CLKDIV15_DIV_CLK_I3C_SHIFT                                        6
#define PERI_CRG_CLKDIV15_DIV_CLK_I3C_MASK                                         0x00000fc0
#define PERI_CRG_CLKDIV15_SC_GT_CLK_UART3_SHIFT                                    12
#define PERI_CRG_CLKDIV15_SC_GT_CLK_UART3_MASK                                     0x00001000
#define PERI_CRG_CLKDIV15_SC_GT_CLK_I3C_SHIFT                                      13
#define PERI_CRG_CLKDIV15_SC_GT_CLK_I3C_MASK                                       0x00002000
#define PERI_CRG_CLKDIV23                          0x021c
#define PERI_CRG_CLKDIV23_DIV_CLK_PCIE_AUX_SHIFT                                   0
#define PERI_CRG_CLKDIV23_DIV_CLK_PCIE_AUX_MASK                                    0x0000003f
#define PERI_CRG_CLKDIV23_SC_GT_CLK_PCIE_AUX_SHIFT                                 12
#define PERI_CRG_CLKDIV23_SC_GT_CLK_PCIE_AUX_MASK                                  0x00001000
#define PERI_CRG_CLKDIV14                          0x0220
#define PERI_CRG_CLKDIV14_DIV_CLK_CSI_SYS_SHIFT                                    6
#define PERI_CRG_CLKDIV14_DIV_CLK_CSI_SYS_MASK                                     0x00000fc0
#define PERI_CRG_CLKDIV14_SC_GT_CLK_CSI_SYS_SHIFT                                  13
#define PERI_CRG_CLKDIV14_SC_GT_CLK_CSI_SYS_MASK                                   0x00002000
#define PERI_CRG_CLKDIV41                          0x0224
#define PERI_CRG_CLKDIV41_DIV_CLK_CAM_38P4_SHIFT                                   0
#define PERI_CRG_CLKDIV41_DIV_CLK_CAM_38P4_MASK                                    0x00000003
#define PERI_CRG_CLKDIV41_DIV_CLK_CAM_LPPLL_SHIFT                                  2
#define PERI_CRG_CLKDIV41_DIV_CLK_CAM_LPPLL_MASK                                   0x0000007c
#define PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_38P4_SHIFT                                 7
#define PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_38P4_MASK                                  0x00000080
#define PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_LPPLL_SHIFT                                8
#define PERI_CRG_CLKDIV41_SC_GT_CLK_CAM_LPPLL_MASK                                 0x00000100
#define PERI_CRG_CLKDIV42                          0x0228
#define PERI_CRG_CLKDIV43                          0x022c
#define PERI_CRG_CLKDIV44                          0x0230
#define PERI_CRG_AUTOFSCTRL17                      0x0250
#define PERI_CRG_AUTOFSCTRL18                      0x0254
#define PERI_CRG_AUTOFSCTRL19                      0x0258
#define PERI_CRG_PERISTAT0                         0x0300
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI4_SHIFT                                 1
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI4_MASK                                  0x00000002
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI5_SHIFT                                 2
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI5_MASK                                  0x00000004
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI6_SHIFT                                 3
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_SPI6_MASK                                  0x00000008
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_PWM_SHIFT                                  4
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_PWM_MASK                                   0x00000010
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_I2C_SHIFT                                  5
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_I2C_MASK                                   0x00000020
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_I3C_SHIFT                                  6
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_I3C_MASK                                   0x00000040
#define PERI_CRG_PERISTAT0_DIV_DONE_PCLK_PERFMON_PERI_SHIFT                        7
#define PERI_CRG_PERISTAT0_DIV_DONE_PCLK_PERFMON_PERI_MASK                         0x00000080
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART0_SHIFT                                8
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART0_MASK                                 0x00000100
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART4_SHIFT                                9
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART4_MASK                                 0x00000200
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART3_SHIFT                                10
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_UART3_MASK                                 0x00000400
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_TIMER_H_SHIFT                              11
#define PERI_CRG_PERISTAT0_DIV_DONE_CLK_TIMER_H_MASK                               0x00000800
#define PERI_CRG_PERISTAT1                         0x0304
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_MAINBUS_DATA_LPPLL_DIV_SHIFT               0
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_MAINBUS_DATA_LPPLL_DIV_MASK                0x00000001
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_MAINBUS_DATA_GPLL_DIV_SHIFT                1
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_MAINBUS_DATA_GPLL_DIV_MASK                 0x00000002
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SYSBUS_DATA_LPPLL_DIV_SHIFT                2
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SYSBUS_DATA_LPPLL_DIV_MASK                 0x00000004
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SYSBUS_DATA_GPLL_SHIFT                     4
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SYSBUS_DATA_GPLL_MASK                      0x00000010
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CFGBUS_GPLL_SHIFT                          5
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CFGBUS_GPLL_MASK                           0x00000020
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CFGBUS_LPPLL_SHIFT                         7
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CFGBUS_LPPLL_MASK                          0x00000080
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI0_SHIFT                                 8
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI0_MASK                                  0x00000100
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI1_SHIFT                                 9
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI1_MASK                                  0x00000200
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI2_SHIFT                                 10
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI2_MASK                                  0x00000400
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI3_SHIFT                                 11
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI3_MASK                                  0x00000800
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI7_SHIFT                                 12
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI7_MASK                                  0x00001000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI8_SHIFT                                 13
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_SPI8_MASK                                  0x00002000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_QSPI9_SHIFT                                14
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_QSPI9_MASK                                 0x00004000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_PPLL1_DIV_SHIFT                  19
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_PPLL1_DIV_MASK                   0x00080000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_GPLL_DIV_SHIFT                   20
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_HSS2_SDIO_GPLL_DIV_MASK                    0x00100000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CSI_SYS_SHIFT                              21
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_CSI_SYS_MASK                               0x00200000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_BBIP_SHIFT                                 23
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_BBIP_MASK                                  0x00800000
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_DEBUG_APB_SHIFT                            25
#define PERI_CRG_PERISTAT1_DIV_DONE_CLK_DEBUG_APB_MASK                             0x02000000
#define PERI_CRG_PERISTAT2                         0x0308
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_DEBUG_TRACE_SHIFT                          0
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_DEBUG_TRACE_MASK                           0x00000001
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_XCTRL_DDR_SHIFT                            1
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_XCTRL_DDR_MASK                             0x00000002
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_XCTRL_CPU_SHIFT                            2
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_XCTRL_CPU_MASK                             0x00000004
#define PERI_CRG_PERISTAT2_DIV_DONE_PCLK_CRG_PERI_LPPLL_DIV_SHIFT                  3
#define PERI_CRG_PERISTAT2_DIV_DONE_PCLK_CRG_PERI_LPPLL_DIV_MASK                   0x00000008
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_HSS2_GPLL_DIV_SHIFT                        6
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_HSS2_GPLL_DIV_MASK                         0x00000040
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_HSS2_LPPLL_DIV_SHIFT                       7
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_HSS2_LPPLL_DIV_MASK                        0x00000080
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_CPU_BUS_SHIFT                              9
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_CPU_BUS_MASK                               0x00000200
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PCIE_AUX_SHIFT                             10
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PCIE_AUX_MASK                              0x00000400
#define PERI_CRG_PERISTAT2_DIV_DONE_PCLK_CRG_PERI_GPLL_DIV_SHIFT                   11
#define PERI_CRG_PERISTAT2_DIV_DONE_PCLK_CRG_PERI_GPLL_DIV_MASK                    0x00000800
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_DDR_DFICLK_GPLL_DIV_SHIFT                  14
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_DDR_DFICLK_GPLL_DIV_MASK                   0x00004000
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_GPIODB_SHIFT                               19
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_GPIODB_MASK                                0x00080000
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PERI2NPU_FUNC2_SHIFT                       20
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PERI2NPU_FUNC2_MASK                        0x00100000
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PERI2NPU_FUNC1_SHIFT                       21
#define PERI_CRG_PERISTAT2_DIV_DONE_CLK_PERI2NPU_FUNC1_MASK                        0x00200000
#define PERI_CRG_PERISTAT3                         0x0320
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_MAINBUS_DATA_GPLL_SHIFT                      0
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_MAINBUS_DATA_GPLL_MASK                       0x0000000f
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_MAINBUS_DATA_SHIFT                           4
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_MAINBUS_DATA_MASK                            0x00000070
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_SYSBUS_DATA_GPLL_SHIFT                       7
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_SYSBUS_DATA_GPLL_MASK                        0x00000780
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_SYSBUS_DATA_SHIFT                            11
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_SYSBUS_DATA_MASK                             0x00003800
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_IP_SW_SHIFT                                  14
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_IP_SW_MASK                                   0x0001c000
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_BBIP_SHIFT                                   17
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_BBIP_MASK                                    0x00060000
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_QSPI9_SHIFT                                  19
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_QSPI9_MASK                                   0x00380000
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_CSI_SYS_GPLL_SHIFT                           22
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_CSI_SYS_GPLL_MASK                            0x01c00000
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_CSI_SYS_SHIFT                                25
#define PERI_CRG_PERISTAT3_SW_ACK_CLK_CSI_SYS_MASK                                 0x0e000000
#define PERI_CRG_PERISTAT4                         0x0324
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_DEBUG_APB_SHIFT                              3
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_DEBUG_APB_MASK                               0x00000038
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_DEBUG_TRACE_SHIFT                            6
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_DEBUG_TRACE_MASK                             0x000001c0
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_XCTRL_DDR_SHIFT                              12
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_XCTRL_DDR_MASK                               0x00007000
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_XCTRL_CPU_SHIFT                              15
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_XCTRL_CPU_MASK                               0x00038000
#define PERI_CRG_PERISTAT4_SW_ACK_PCLK_CRG_PERI_SHIFT                              18
#define PERI_CRG_PERISTAT4_SW_ACK_PCLK_CRG_PERI_MASK                               0x001c0000
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_HSS2_SHIFT                                   24
#define PERI_CRG_PERISTAT4_SW_ACK_CLK_HSS2_MASK                                    0x07000000
#define PERI_CRG_PERISTAT5                         0x0328
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_DDR_DFICLK_SHIFT                             3
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_DDR_DFICLK_MASK                              0x00000038
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_CFGBUS_SHIFT                                 10
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_CFGBUS_MASK                                  0x00001c00
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_CPU_BUS_SHIFT                                13
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_CPU_BUS_MASK                                 0x0000e000
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_PERI2NPU_FUNC1_SW_SHIFT                      16
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_PERI2NPU_FUNC1_SW_MASK                       0x000f0000
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_PERI2NPU_FUNC2_SW_SHIFT                      20
#define PERI_CRG_PERISTAT5_SW_ACK_CLK_PERI2NPU_FUNC2_SW_MASK                       0x00f00000
#define PERI_CRG_CLKDIV4                           0x0330
#define PERI_CRG_CLKDIV4_SEL_CLK_CSI_SYS_GPLL_SHIFT                                0
#define PERI_CRG_CLKDIV4_SEL_CLK_CSI_SYS_GPLL_MASK                                 0x00000003
#define PERI_CRG_CLKDIV4_SEL_CLK_CSI_SYS_SHIFT                                     2
#define PERI_CRG_CLKDIV4_SEL_CLK_CSI_SYS_MASK                                      0x0000000c
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER0_SHIFT                                 8
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER0_MASK                                  0x00000100
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER1_SHIFT                                 9
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER1_MASK                                  0x00000200
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER2_SHIFT                                 10
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER2_MASK                                  0x00000400
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER3_SHIFT                                 11
#define PERI_CRG_CLKDIV4_SEL_CLK_PERI_TIMER3_MASK                                  0x00000800
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM1_SHIFT                                        12
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM1_MASK                                         0x00001000
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM2_SHIFT                                        13
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM2_MASK                                         0x00002000
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM3_SHIFT                                        14
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM3_MASK                                         0x00004000
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM4_SHIFT                                        15
#define PERI_CRG_CLKDIV4_SEL_CLK_CAM4_MASK                                         0x00008000
#define PERI_CRG_PERISTAT6                         0x0340
#define PERI_CRG_PERISTAT6_AUTOGT_STATE_CLK_DDR_DFICLK_SHIFT                       0
#define PERI_CRG_PERISTAT6_AUTOGT_STATE_CLK_DDR_DFICLK_MASK                        0x00000001
#define PERI_CRG_PERISTAT6_HW_DDR_DFICLK_GPLL_DIV_EN_STATE_SHIFT                   1
#define PERI_CRG_PERISTAT6_HW_DDR_DFICLK_GPLL_DIV_EN_STATE_MASK                    0x00000002
#define PERI_CRG_PERISTAT6_SYSBUS_IDLE_STATE_SHIFT                                 3
#define PERI_CRG_PERISTAT6_SYSBUS_IDLE_STATE_MASK                                  0x00000008
#define PERI_CRG_PERISTAT6_CFGBUS_IDLE_STATE_SHIFT                                 4
#define PERI_CRG_PERISTAT6_CFGBUS_IDLE_STATE_MASK                                  0x00000010
#define PERI_CRG_PERISTAT6_XCTRL_CPU_IDLE_STATE_SHIFT                              5
#define PERI_CRG_PERISTAT6_XCTRL_CPU_IDLE_STATE_MASK                               0x00000020
#define PERI_CRG_PERISTAT6_XCTRL_DDR_IDLE_STATE_SHIFT                              6
#define PERI_CRG_PERISTAT6_XCTRL_DDR_IDLE_STATE_MASK                               0x00000040
#define PERI_CRG_PERISTAT6_MAINBUS_AUTOFS_IDLE_STATE_SHIFT                         7
#define PERI_CRG_PERISTAT6_MAINBUS_AUTOFS_IDLE_STATE_MASK                          0x00000080
#define PERI_CRG_PERISTAT6_MAINBUS_AUTOGT_IDLE_STATE_SHIFT                         8
#define PERI_CRG_PERISTAT6_MAINBUS_AUTOGT_IDLE_STATE_MASK                          0x00000100
#define PERI_CRG_PERISTAT6_M1_NOC_DATA_IDLE_STATE_SHIFT                            9
#define PERI_CRG_PERISTAT6_M1_NOC_DATA_IDLE_STATE_MASK                             0x00000200
#define PERI_CRG_PERISTAT6_M1_NOC_CFG_IDLE_STATE_SHIFT                             10
#define PERI_CRG_PERISTAT6_M1_NOC_CFG_IDLE_STATE_MASK                              0x00000400
#define PERI_CRG_PERISTAT6_NPU_SYS_CFG_IDLE_STATE_SHIFT                            11
#define PERI_CRG_PERISTAT6_NPU_SYS_CFG_IDLE_STATE_MASK                             0x00000800
#define PERI_CRG_PERISTAT6_HSS1_NOC_CFG_IDLE_STATE_SHIFT                           12
#define PERI_CRG_PERISTAT6_HSS1_NOC_CFG_IDLE_STATE_MASK                            0x00001000
#define PERI_CRG_PERISTAT6_HSS2_NOC_DATA_IDLE_STATE_SHIFT                          13
#define PERI_CRG_PERISTAT6_HSS2_NOC_DATA_IDLE_STATE_MASK                           0x00002000
#define PERI_CRG_PERISTAT6_HSS2_NOC_CFG_IDLE_STATE_SHIFT                           14
#define PERI_CRG_PERISTAT6_HSS2_NOC_CFG_IDLE_STATE_MASK                            0x00004000
#define PERI_CRG_PERISTAT6_MEDIA2_NOC_DATA_IDLE_STATE_SHIFT                        15
#define PERI_CRG_PERISTAT6_MEDIA2_NOC_DATA_IDLE_STATE_MASK                         0x00008000
#define PERI_CRG_PERISTAT6_MEDIA2_NOC_CFG_IDLE_STATE_SHIFT                         16
#define PERI_CRG_PERISTAT6_MEDIA2_NOC_CFG_IDLE_STATE_MASK                          0x00010000
#define PERI_CRG_PERISTAT6_CPU_BUS_IDLE_STATE_SHIFT                                21
#define PERI_CRG_PERISTAT6_CPU_BUS_IDLE_STATE_MASK                                 0x00200000
#define PERI_CRG_PERICTRL58                        0x0344
#define PERI_CRG_PERICTRL58_MAINBUS_STATE_EN_SHIFT                                 0
#define PERI_CRG_PERICTRL58_MAINBUS_STATE_EN_MASK                                  0x00000001
#define PERI_CRG_PERICTRL58_MAINBUS_STATE_CLEAR_SHIFT                              1
#define PERI_CRG_PERICTRL58_MAINBUS_STATE_CLEAR_MASK                               0x00000002
#define PERI_CRG_PERICTRL58_CFGBUS_STATE_EN_SHIFT                                  2
#define PERI_CRG_PERICTRL58_CFGBUS_STATE_EN_MASK                                   0x00000004
#define PERI_CRG_PERICTRL58_CFGBUS_STATE_CLEAR_SHIFT                               3
#define PERI_CRG_PERICTRL58_CFGBUS_STATE_CLEAR_MASK                                0x00000008
#define PERI_CRG_PERICTRL58_SYSBUS_STATE_EN_SHIFT                                  4
#define PERI_CRG_PERICTRL58_SYSBUS_STATE_EN_MASK                                   0x00000010
#define PERI_CRG_PERICTRL58_SYSBUS_STATE_CLEAR_SHIFT                               5
#define PERI_CRG_PERICTRL58_SYSBUS_STATE_CLEAR_MASK                                0x00000020
#define PERI_CRG_PERISTAT28                        0x0348
#define PERI_CRG_PERISTAT29                        0x034c
#define PERI_CRG_PLL_LOCK_STATE                    0x0350
#define PERI_CRG_PLL_LOCK_STATE_PLL3_LOCK_STATE_SHIFT                              0
#define PERI_CRG_PLL_LOCK_STATE_PLL3_LOCK_STATE_MASK                               0x00000001
#define PERI_CRG_PLL_LOCK_STATE_PLL3_LOCK_SHIFT                                    1
#define PERI_CRG_PLL_LOCK_STATE_PLL3_LOCK_MASK                                     0x00000002
#define PERI_CRG_PLL_LOCK_STATE_PLL2_LOCK_STATE_SHIFT                              2
#define PERI_CRG_PLL_LOCK_STATE_PLL2_LOCK_STATE_MASK                               0x00000004
#define PERI_CRG_PLL_LOCK_STATE_PLL2_LOCK_SHIFT                                    3
#define PERI_CRG_PLL_LOCK_STATE_PLL2_LOCK_MASK                                     0x00000008
#define PERI_CRG_PLL_LOCK_STATE_PLL1_LOCK_STATE_SHIFT                              4
#define PERI_CRG_PLL_LOCK_STATE_PLL1_LOCK_STATE_MASK                               0x00000010
#define PERI_CRG_PLL_LOCK_STATE_PLL1_LOCK_SHIFT                                    5
#define PERI_CRG_PLL_LOCK_STATE_PLL1_LOCK_MASK                                     0x00000020
#define PERI_CRG_PLL_LOCK_STATE_PLL0_LOCK_STATE_SHIFT                              6
#define PERI_CRG_PLL_LOCK_STATE_PLL0_LOCK_STATE_MASK                               0x00000040
#define PERI_CRG_PLL_LOCK_STATE_PLL0_LOCK_SHIFT                                    7
#define PERI_CRG_PLL_LOCK_STATE_PLL0_LOCK_MASK                                     0x00000080
#define PERI_CRG_PLL_LOCK_STATE_GPLL_LOCK_STATE_SHIFT                              8
#define PERI_CRG_PLL_LOCK_STATE_GPLL_LOCK_STATE_MASK                               0x00000100
#define PERI_CRG_PLL_LOCK_STATE_GPLL_LOCK_SHIFT                                    9
#define PERI_CRG_PLL_LOCK_STATE_GPLL_LOCK_MASK                                     0x00000200
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL0_LOCK_STATE_SHIFT                         10
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL0_LOCK_STATE_MASK                          0x00000400
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL0_LOCK_SHIFT                               11
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL0_LOCK_MASK                                0x00000800
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL1_LOCK_STATE_SHIFT                         12
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL1_LOCK_STATE_MASK                          0x00001000
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL1_LOCK_SHIFT                               13
#define PERI_CRG_PLL_LOCK_STATE_DDR_PPLL1_LOCK_MASK                                0x00002000
#define PERI_CRG_PERISTAT30                        0x0354
#define PERI_CRG_PERISTAT31                        0x0358
#define PERI_CRG_PERISTAT32                        0x035c
#define PERI_CRG_INTR_MASK_GPLL                    0x0360
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_PLL_INI_ERR_GPLL_SHIFT                   0
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_PLL_INI_ERR_GPLL_MASK                    0x00000001
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_PLL_UNLOCK_GPLL_SHIFT                    1
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_PLL_UNLOCK_GPLL_MASK                     0x00000002
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_VOTE_EN_ERR_GPLL_SHIFT                   2
#define PERI_CRG_INTR_MASK_GPLL_INTR_MASK_VOTE_EN_ERR_GPLL_MASK                    0x00000004
#define PERI_CRG_INTR_CLEAR_GPLL                   0x0364
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_PLL_INI_ERR_GPLL_SHIFT                 0
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_PLL_INI_ERR_GPLL_MASK                  0x00000001
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_PLL_UNLOCK_GPLL_SHIFT                  1
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_PLL_UNLOCK_GPLL_MASK                   0x00000002
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_VOTE_EN_ERR_GPLL_SHIFT                 2
#define PERI_CRG_INTR_CLEAR_GPLL_INTR_CLEAR_VOTE_EN_ERR_GPLL_MASK                  0x00000004
#define PERI_CRG_INTR_MASK_PPLL0                   0x0368
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_PLL_INI_ERR_PPLL0_SHIFT                 0
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_PLL_INI_ERR_PPLL0_MASK                  0x00000001
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_PLL_UNLOCK_PPLL0_SHIFT                  1
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_PLL_UNLOCK_PPLL0_MASK                   0x00000002
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_VOTE_EN_ERR_PPLL0_SHIFT                 2
#define PERI_CRG_INTR_MASK_PPLL0_INTR_MASK_VOTE_EN_ERR_PPLL0_MASK                  0x00000004
#define PERI_CRG_INTR_CLEAR_PPLL0                  0x036c
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_PLL_INI_ERR_PPLL0_SHIFT               0
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_PLL_INI_ERR_PPLL0_MASK                0x00000001
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_PLL_UNLOCK_PPLL0_SHIFT                1
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_PLL_UNLOCK_PPLL0_MASK                 0x00000002
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_VOTE_EN_ERR_PPLL0_SHIFT               2
#define PERI_CRG_INTR_CLEAR_PPLL0_INTR_CLEAR_VOTE_EN_ERR_PPLL0_MASK                0x00000004
#define PERI_CRG_INTR_MASK_PPLL1                   0x0370
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_PLL_INI_ERR_PPLL1_SHIFT                 0
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_PLL_INI_ERR_PPLL1_MASK                  0x00000001
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_PLL_UNLOCK_PPLL1_SHIFT                  1
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_PLL_UNLOCK_PPLL1_MASK                   0x00000002
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_VOTE_EN_ERR_PPLL1_SHIFT                 2
#define PERI_CRG_INTR_MASK_PPLL1_INTR_MASK_VOTE_EN_ERR_PPLL1_MASK                  0x00000004
#define PERI_CRG_INTR_CLEAR_PPLL1                  0x0374
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_PLL_INI_ERR_PPLL1_SHIFT               0
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_PLL_INI_ERR_PPLL1_MASK                0x00000001
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_PLL_UNLOCK_PPLL1_SHIFT                1
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_PLL_UNLOCK_PPLL1_MASK                 0x00000002
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_VOTE_EN_ERR_PPLL1_SHIFT               2
#define PERI_CRG_INTR_CLEAR_PPLL1_INTR_CLEAR_VOTE_EN_ERR_PPLL1_MASK                0x00000004
#define PERI_CRG_INTR_MASK_PPLL2                   0x0378
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_PLL_INI_ERR_PPLL2_SHIFT                 0
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_PLL_INI_ERR_PPLL2_MASK                  0x00000001
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_PLL_UNLOCK_PPLL2_SHIFT                  1
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_PLL_UNLOCK_PPLL2_MASK                   0x00000002
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_VOTE_EN_ERR_PPLL2_SHIFT                 2
#define PERI_CRG_INTR_MASK_PPLL2_INTR_MASK_VOTE_EN_ERR_PPLL2_MASK                  0x00000004
#define PERI_CRG_INTR_CLEAR_PPLL2                  0x037c
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_PLL_INI_ERR_PPLL2_SHIFT               0
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_PLL_INI_ERR_PPLL2_MASK                0x00000001
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_PLL_UNLOCK_PPLL2_SHIFT                1
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_PLL_UNLOCK_PPLL2_MASK                 0x00000002
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_VOTE_EN_ERR_PPLL2_SHIFT               2
#define PERI_CRG_INTR_CLEAR_PPLL2_INTR_CLEAR_VOTE_EN_ERR_PPLL2_MASK                0x00000004
#define PERI_CRG_INTR_MASK_PPLL3                   0x0380
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_PLL_INI_ERR_PPLL3_SHIFT                 0
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_PLL_INI_ERR_PPLL3_MASK                  0x00000001
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_PLL_UNLOCK_PPLL3_SHIFT                  1
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_PLL_UNLOCK_PPLL3_MASK                   0x00000002
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_VOTE_EN_ERR_PPLL3_SHIFT                 2
#define PERI_CRG_INTR_MASK_PPLL3_INTR_MASK_VOTE_EN_ERR_PPLL3_MASK                  0x00000004
#define PERI_CRG_INTR_CLEAR_PPLL3                  0x0384
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_PLL_INI_ERR_PPLL3_SHIFT               0
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_PLL_INI_ERR_PPLL3_MASK                0x00000001
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_PLL_UNLOCK_PPLL3_SHIFT                1
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_PLL_UNLOCK_PPLL3_MASK                 0x00000002
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_VOTE_EN_ERR_PPLL3_SHIFT               2
#define PERI_CRG_INTR_CLEAR_PPLL3_INTR_CLEAR_VOTE_EN_ERR_PPLL3_MASK                0x00000004
#define PERI_CRG_INTR_MASK_DDR_PPLL0               0x0388
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_PLL_INI_ERR_DDR_PPLL0_SHIFT         0
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_PLL_INI_ERR_DDR_PPLL0_MASK          0x00000001
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_PLL_UNLOCK_DDR_PPLL0_SHIFT          1
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_PLL_UNLOCK_DDR_PPLL0_MASK           0x00000002
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_VOTE_EN_ERR_DDR_PPLL0_SHIFT         2
#define PERI_CRG_INTR_MASK_DDR_PPLL0_INTR_MASK_VOTE_EN_ERR_DDR_PPLL0_MASK          0x00000004
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0              0x038c
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_PLL_INI_ERR_DDR_PPLL0_SHIFT       0
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_PLL_INI_ERR_DDR_PPLL0_MASK        0x00000001
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_PLL_UNLOCK_DDR_PPLL0_SHIFT        1
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_PLL_UNLOCK_DDR_PPLL0_MASK         0x00000002
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_VOTE_EN_ERR_DDR_PPLL0_SHIFT       2
#define PERI_CRG_INTR_CLEAR_DDR_PPLL0_INTR_CLEAR_VOTE_EN_ERR_DDR_PPLL0_MASK        0x00000004
#define PERI_CRG_INTR_MASK_DDR_PPLL1               0x0390
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_PLL_INI_ERR_DDR_PPLL1_SHIFT         0
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_PLL_INI_ERR_DDR_PPLL1_MASK          0x00000001
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_PLL_UNLOCK_DDR_PPLL1_SHIFT          1
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_PLL_UNLOCK_DDR_PPLL1_MASK           0x00000002
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_VOTE_EN_ERR_DDR_PPLL1_SHIFT         2
#define PERI_CRG_INTR_MASK_DDR_PPLL1_INTR_MASK_VOTE_EN_ERR_DDR_PPLL1_MASK          0x00000004
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1              0x0394
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_PLL_INI_ERR_DDR_PPLL1_SHIFT       0
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_PLL_INI_ERR_DDR_PPLL1_MASK        0x00000001
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_PLL_UNLOCK_DDR_PPLL1_SHIFT        1
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_PLL_UNLOCK_DDR_PPLL1_MASK         0x00000002
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_VOTE_EN_ERR_DDR_PPLL1_SHIFT       2
#define PERI_CRG_INTR_CLEAR_DDR_PPLL1_INTR_CLEAR_VOTE_EN_ERR_DDR_PPLL1_MASK        0x00000004
#define PERI_CRG_INTR_STATUS_PLL                   0x0398
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_GPLL_SHIFT                0
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_GPLL_MASK                 0x00000001
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_GPLL_SHIFT                 1
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_GPLL_MASK                  0x00000002
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_GPLL_SHIFT                2
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_GPLL_MASK                 0x00000004
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL0_SHIFT               3
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL0_MASK                0x00000008
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL0_SHIFT                4
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL0_MASK                 0x00000010
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL0_SHIFT               5
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL0_MASK                0x00000020
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL1_SHIFT               6
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL1_MASK                0x00000040
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL1_SHIFT                7
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL1_MASK                 0x00000080
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL1_SHIFT               8
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL1_MASK                0x00000100
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL2_SHIFT               9
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL2_MASK                0x00000200
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL2_SHIFT                10
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL2_MASK                 0x00000400
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL2_SHIFT               11
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL2_MASK                0x00000800
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL3_SHIFT               12
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_PPLL3_MASK                0x00001000
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL3_SHIFT                13
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_PPLL3_MASK                 0x00002000
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL3_SHIFT               14
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_PPLL3_MASK                0x00004000
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_DDR_PPLL0_SHIFT           15
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_DDR_PPLL0_MASK            0x00008000
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_DDR_PPLL0_SHIFT            16
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_DDR_PPLL0_MASK             0x00010000
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_DDR_PPLL0_SHIFT           17
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_DDR_PPLL0_MASK            0x00020000
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_DDR_PPLL1_SHIFT           18
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_INI_ERR_STATUS_DDR_PPLL1_MASK            0x00040000
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_DDR_PPLL1_SHIFT            19
#define PERI_CRG_INTR_STATUS_PLL_INTR_PLL_UNLOCK_STATUS_DDR_PPLL1_MASK             0x00080000
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_DDR_PPLL1_SHIFT           20
#define PERI_CRG_INTR_STATUS_PLL_INTR_VOTE_EN_ERR_STATUS_DDR_PPLL1_MASK            0x00100000
#define PERI_CRG_INTR_STATUS_PLL_MSK               0x039c
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_GPLL_SHIFT        0
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_GPLL_MASK         0x00000001
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_GPLL_SHIFT         1
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_GPLL_MASK          0x00000002
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_GPLL_SHIFT        2
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_GPLL_MASK         0x00000004
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL0_SHIFT       3
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL0_MASK        0x00000008
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL0_SHIFT        4
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL0_MASK         0x00000010
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL0_SHIFT       5
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL0_MASK        0x00000020
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL1_SHIFT       6
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL1_MASK        0x00000040
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL1_SHIFT        7
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL1_MASK         0x00000080
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL1_SHIFT       8
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL1_MASK        0x00000100
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL2_SHIFT       9
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL2_MASK        0x00000200
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL2_SHIFT        10
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL2_MASK         0x00000400
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL2_SHIFT       11
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL2_MASK        0x00000800
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL3_SHIFT       12
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_PPLL3_MASK        0x00001000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL3_SHIFT        13
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_PPLL3_MASK         0x00002000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL3_SHIFT       14
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_PPLL3_MASK        0x00004000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_DDR_PPLL0_SHIFT   15
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_DDR_PPLL0_MASK    0x00008000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_DDR_PPLL0_SHIFT    16
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_DDR_PPLL0_MASK     0x00010000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_DDR_PPLL0_SHIFT   17
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_DDR_PPLL0_MASK    0x00020000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_DDR_PPLL1_SHIFT   18
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_INI_ERR_STATUS_MSK_DDR_PPLL1_MASK    0x00040000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_DDR_PPLL1_SHIFT    19
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_PLL_UNLOCK_STATUS_MSK_DDR_PPLL1_MASK     0x00080000
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_DDR_PPLL1_SHIFT   20
#define PERI_CRG_INTR_STATUS_PLL_MSK_INTR_VOTE_EN_ERR_STATUS_MSK_DDR_PPLL1_MASK    0x00100000
#define PERI_CRG_GPLL_VOTE_EN                      0x0400
#define PERI_CRG_GPLL_VOTE_EN_GPLL_VOTE_EN_SHIFT                                   0
#define PERI_CRG_GPLL_VOTE_EN_GPLL_VOTE_EN_MASK                                    0x000000ff
#define PERI_CRG_PPLL0_VOTE_MASK                   0x040c
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_HW_VOTE_MASK_SHIFT                          0
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_HW_VOTE_MASK_MASK                           0x000000ff
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_SFT_VOTE_MASK_SHIFT                         8
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_SFT_VOTE_MASK_MASK                          0x0000ff00
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_CFG_RSV2_SHIFT                              16
#define PERI_CRG_PPLL0_VOTE_MASK_PPLL0_CFG_RSV2_MASK                               0xffff0000
#define PERI_CRG_PPLL0_VOTE_EN                     0x0410
#define PERI_CRG_PPLL0_VOTE_EN_PPLL0_VOTE_EN_SHIFT                                 0
#define PERI_CRG_PPLL0_VOTE_EN_PPLL0_VOTE_EN_MASK                                  0x000000ff
#define PERI_CRG_PPLL1_VOTE_MASK                   0x041c
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_HW_VOTE_MASK_SHIFT                          0
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_HW_VOTE_MASK_MASK                           0x000000ff
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_SFT_VOTE_MASK_SHIFT                         8
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_SFT_VOTE_MASK_MASK                          0x0000ff00
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_CFG_RSV2_SHIFT                              16
#define PERI_CRG_PPLL1_VOTE_MASK_PPLL1_CFG_RSV2_MASK                               0xffff0000
#define PERI_CRG_PPLL1_VOTE_EN                     0x0420
#define PERI_CRG_PPLL1_VOTE_EN_PPLL1_VOTE_EN_SHIFT                                 0
#define PERI_CRG_PPLL1_VOTE_EN_PPLL1_VOTE_EN_MASK                                  0x000000ff
#define PERI_CRG_PPLL2_VOTE_MASK                   0x042c
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_HW_VOTE_MASK_SHIFT                          0
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_HW_VOTE_MASK_MASK                           0x000000ff
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_SFT_VOTE_MASK_SHIFT                         8
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_SFT_VOTE_MASK_MASK                          0x0000ff00
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_CFG_RSV2_SHIFT                              16
#define PERI_CRG_PPLL2_VOTE_MASK_PPLL2_CFG_RSV2_MASK                               0xffff0000
#define PERI_CRG_PPLL2_VOTE_EN                     0x0430
#define PERI_CRG_PPLL2_VOTE_EN_PPLL2_VOTE_EN_SHIFT                                 0
#define PERI_CRG_PPLL2_VOTE_EN_PPLL2_VOTE_EN_MASK                                  0x000000ff
#define PERI_CRG_PPLL3_VOTE_MASK                   0x043c
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_HW_VOTE_MASK_SHIFT                          0
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_HW_VOTE_MASK_MASK                           0x000000ff
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_SFT_VOTE_MASK_SHIFT                         8
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_SFT_VOTE_MASK_MASK                          0x0000ff00
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_CFG_RSV2_SHIFT                              16
#define PERI_CRG_PPLL3_VOTE_MASK_PPLL3_CFG_RSV2_MASK                               0xffff0000
#define PERI_CRG_PPLL3_VOTE_EN                     0x0440
#define PERI_CRG_PPLL3_VOTE_EN_PPLL3_VOTE_EN_SHIFT                                 0
#define PERI_CRG_PPLL3_VOTE_EN_PPLL3_VOTE_EN_MASK                                  0x000000ff
#define PERI_CRG_DDR_PPLL0_VOTE_EN                 0x0450
#define PERI_CRG_DDR_PPLL0_VOTE_EN_DDR_PPLL0_VOTE_EN_SHIFT                         0
#define PERI_CRG_DDR_PPLL0_VOTE_EN_DDR_PPLL0_VOTE_EN_MASK                          0x000000ff
#define PERI_CRG_DDR_PPLL1_VOTE_EN                 0x0460
#define PERI_CRG_DDR_PPLL1_VOTE_EN_DDR_PPLL1_VOTE_EN_SHIFT                         0
#define PERI_CRG_DDR_PPLL1_VOTE_EN_DDR_PPLL1_VOTE_EN_MASK                          0x000000ff
#define PERI_CRG_CLKDIV25                          0x0500
#define PERI_CRG_CLKDIV25_DIV_CLK_DDRPPLL1_TEST_SHIFT                              0
#define PERI_CRG_CLKDIV25_DIV_CLK_DDRPPLL1_TEST_MASK                               0x0000003f
#define PERI_CRG_CLKDIV25_DIV_CLK_DDRPPLL0_TEST_SHIFT                              6
#define PERI_CRG_CLKDIV25_DIV_CLK_DDRPPLL0_TEST_MASK                               0x00000fc0
#define PERI_CRG_CLKDIV25_SC_GT_CLK_DDRPPLL1_TEST_SHIFT                            12
#define PERI_CRG_CLKDIV25_SC_GT_CLK_DDRPPLL1_TEST_MASK                             0x00001000
#define PERI_CRG_CLKDIV25_SC_GT_CLK_DDRPPLL0_TEST_SHIFT                            13
#define PERI_CRG_CLKDIV25_SC_GT_CLK_DDRPPLL0_TEST_MASK                             0x00002000
#define PERI_CRG_CLKDIV26                          0x0504
#define PERI_CRG_CLKDIV26_DIV_CLK_GPLL_TEST_SHIFT                                  0
#define PERI_CRG_CLKDIV26_DIV_CLK_GPLL_TEST_MASK                                   0x0000003f
#define PERI_CRG_CLKDIV26_DIV_CLK_DDR_DFICLK_GPLL_SHIFT                            6
#define PERI_CRG_CLKDIV26_DIV_CLK_DDR_DFICLK_GPLL_MASK                             0x00000fc0
#define PERI_CRG_CLKDIV26_SC_GT_CLK_GPLL_TEST_SHIFT                                12
#define PERI_CRG_CLKDIV26_SC_GT_CLK_GPLL_TEST_MASK                                 0x00001000
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDR_DFICLK_GPLL_SHIFT                          13
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDR_DFICLK_GPLL_MASK                           0x00002000
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDRPPLL1_SHIFT                                 14
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDRPPLL1_MASK                                  0x00004000
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDRPPLL0_SHIFT                                 15
#define PERI_CRG_CLKDIV26_SC_GT_CLK_DDRPPLL0_MASK                                  0x00008000
#define PERI_CRG_CLKDIV37                          0x0508
#define PERI_CRG_CLKDIV37_DIV_CLK_PPLL1_TEST_SHIFT                                 0
#define PERI_CRG_CLKDIV37_DIV_CLK_PPLL1_TEST_MASK                                  0x0000003f
#define PERI_CRG_CLKDIV37_DIV_CLK_PPLL0_TEST_SHIFT                                 6
#define PERI_CRG_CLKDIV37_DIV_CLK_PPLL0_TEST_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV37_SC_GT_CLK_PPLL1_TEST_SHIFT                               12
#define PERI_CRG_CLKDIV37_SC_GT_CLK_PPLL1_TEST_MASK                                0x00001000
#define PERI_CRG_CLKDIV37_SC_GT_CLK_PPLL0_TEST_SHIFT                               13
#define PERI_CRG_CLKDIV37_SC_GT_CLK_PPLL0_TEST_MASK                                0x00002000
#define PERI_CRG_CLKDIV38                          0x050c
#define PERI_CRG_CLKDIV38_DIV_CLK_PPLL3_TEST_SHIFT                                 0
#define PERI_CRG_CLKDIV38_DIV_CLK_PPLL3_TEST_MASK                                  0x0000003f
#define PERI_CRG_CLKDIV38_DIV_CLK_PPLL2_TEST_SHIFT                                 6
#define PERI_CRG_CLKDIV38_DIV_CLK_PPLL2_TEST_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV38_SC_GT_CLK_PPLL3_TEST_SHIFT                               12
#define PERI_CRG_CLKDIV38_SC_GT_CLK_PPLL3_TEST_MASK                                0x00001000
#define PERI_CRG_CLKDIV38_SC_GT_CLK_PPLL2_TEST_SHIFT                               13
#define PERI_CRG_CLKDIV38_SC_GT_CLK_PPLL2_TEST_MASK                                0x00002000
#define PERI_CRG_AUTOFSCTRL23                      0x0604
#define PERI_CRG_AUTOFSCTRL23_AUTOFS_BYPASS_SYSBUS_SHIFT                           0
#define PERI_CRG_AUTOFSCTRL23_AUTOFS_BYPASS_SYSBUS_MASK                            0x0000ffff
#define PERI_CRG_AUTOFSCTRL24                      0x0608
#define PERI_CRG_AUTOFSCTRL24_AUTOFS_BYPASS_CFGBUS_SHIFT                           0
#define PERI_CRG_AUTOFSCTRL24_AUTOFS_BYPASS_CFGBUS_MASK                            0x0000ffff
#define PERI_CRG_AUTOFSCTRL25                      0x060c
#define PERI_CRG_AUTOFSCTRL25_AUTOFS_BYPASS_XCTRL_CPU_SHIFT                        0
#define PERI_CRG_AUTOFSCTRL25_AUTOFS_BYPASS_XCTRL_CPU_MASK                         0x0000ffff
#define PERI_CRG_AUTOFSCTRL26                      0x0610
#define PERI_CRG_AUTOFSCTRL26_AUTOFS_BYPASS_XCTRL_DDR_SHIFT                        0
#define PERI_CRG_AUTOFSCTRL26_AUTOFS_BYPASS_XCTRL_DDR_MASK                         0x0000ffff
#define PERI_CRG_AUTOFSCTRL27                      0x0614
#define PERI_CRG_AUTOFSCTRL27_AUTOFS_BYPASS_MAINBUS_SHIFT                          0
#define PERI_CRG_AUTOFSCTRL27_AUTOFS_BYPASS_MAINBUS_MASK                           0x0000ffff
#define PERI_CRG_AUTOFSCTRL28                      0x0618
#define PERI_CRG_AUTOFSCTRL28_AUTOFS_BYPASS_MAINBUS_UB_SHIFT                       0
#define PERI_CRG_AUTOFSCTRL28_AUTOFS_BYPASS_MAINBUS_UB_MASK                        0x0000ffff
#define PERI_CRG_AUTOFSCTRL29                      0x061c
#define PERI_CRG_AUTOFSCTRL29_AUTOFS_BYPASS_CPU_BUS_SHIFT                          0
#define PERI_CRG_AUTOFSCTRL29_AUTOFS_BYPASS_CPU_BUS_MASK                           0x0000ffff
#define PERI_CRG_PERICTRL7                         0x0650
#define PERI_CRG_PERICTRL7_SEL_PERI_PLL_TEST_SHIFT                                 0
#define PERI_CRG_PERICTRL7_SEL_PERI_PLL_TEST_MASK                                  0x0000001f
#define PERI_CRG_PERICTRL7_SEL_CLK_PERI_PLL_TEST_1ST_SHIFT                         5
#define PERI_CRG_PERICTRL7_SEL_CLK_PERI_PLL_TEST_1ST_MASK                          0x00000060
#define PERI_CRG_PERICTRL7_SEL_CLK_PERI_PLL_TEST_2ND_SHIFT                         7
#define PERI_CRG_PERICTRL7_SEL_CLK_PERI_PLL_TEST_2ND_MASK                          0x00000180
#define PERI_CRG_PERISTAT7                         0x0700
#define PERI_CRG_PERICTRL8                         0x0710
#define PERI_CRG_SYSCFG_BUS_TIMEOUT_STATUS         0x0720
#define PERI_CRG_SYSCFG_BUS_TRANS_STATUS           0x0724
#define PERI_CRG_PERICFG_BUS_STATUS                0x0728
#define PERI_CRG_PERISTAT8                         0x0738
#define PERI_CRG_PERISTAT8_M1CUB_AA_CUB_IDLE_SHIFT                                 0
#define PERI_CRG_PERISTAT8_M1CUB_AA_CUB_IDLE_MASK                                  0x00000001
#define PERI_CRG_PERISTAT8_M1CUB_AA_MS_IDLE_SHIFT                                  1
#define PERI_CRG_PERISTAT8_M1CUB_AA_MS_IDLE_MASK                                   0x00000002
#define PERI_CRG_PERISTAT8_M1CUB_NO_PENDING_SHIFT                                  2
#define PERI_CRG_PERISTAT8_M1CUB_NO_PENDING_MASK                                   0x00000004
#define PERI_CRG_PERISTAT8_DISP_CUB_NO_PENDING_SHIFT                               3
#define PERI_CRG_PERISTAT8_DISP_CUB_NO_PENDING_MASK                                0x00000008
#define PERI_CRG_PERISTAT8_DISP_CUB_AA_IDLE_SHIFT                                  4
#define PERI_CRG_PERISTAT8_DISP_CUB_AA_IDLE_MASK                                   0x00000010
#define PERI_CRG_PERISTAT8_IDLE_FLAG_NPU2PERI_CUB_SHIFT                            5
#define PERI_CRG_PERISTAT8_IDLE_FLAG_NPU2PERI_CUB_MASK                             0x00000020
#define PERI_CRG_PERISTAT8_GPU_CUB_SRT_IDLE_SHIFT                                  6
#define PERI_CRG_PERISTAT8_GPU_CUB_SRT_IDLE_MASK                                   0x00000040
#define PERI_CRG_PERISTAT8_GPU_CUB_AA_IDLE_SHIFT                                   7
#define PERI_CRG_PERISTAT8_GPU_CUB_AA_IDLE_MASK                                    0x00000080
#define PERI_CRG_PERISTAT8_GPU_CUB_NO_PENDING_SHIFT                                8
#define PERI_CRG_PERISTAT8_GPU_CUB_NO_PENDING_MASK                                 0x00000100
#define PERI_CRG_PERISTAT8_IDLE_FLAG_GPU2PERI_CUB_SHIFT                            9
#define PERI_CRG_PERISTAT8_IDLE_FLAG_GPU2PERI_CUB_MASK                             0x00000200
#define PERI_CRG_PERISTAT8_CPU_AA_IDLE_SHIFT                                       10
#define PERI_CRG_PERISTAT8_CPU_AA_IDLE_MASK                                        0x00000400
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_DDR_SHIFT                           11
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_DDR_MASK                            0x00000800
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_UB_SHIFT                            12
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_UB_MASK                             0x00001000
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_UHA_SHIFT                           13
#define PERI_CRG_PERISTAT8_IDLE_CPU_FASTWAKEUP_UHA_MASK                            0x00002000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XCTRL_DDR_M3_SHIFT                            14
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XCTRL_DDR_M3_MASK                             0x00004000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XCTRL_CPU_M3_SHIFT                            15
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XCTRL_CPU_M3_MASK                             0x00008000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU2_PERI_SHIFT                          16
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU2_PERI_MASK                           0x00010000
#define PERI_CRG_PERISTAT8_MINIISP_IDLE_FLAG_SHIFT                                 17
#define PERI_CRG_PERISTAT8_MINIISP_IDLE_FLAG_MASK                                  0x00020000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DMA_1_SHIFT                                   18
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DMA_1_MASK                                    0x00040000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DMA_0_SHIFT                                   19
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DMA_0_MASK                                    0x00080000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_MEDIA22PERI_CUB_SHIFT                         20
#define PERI_CRG_PERISTAT8_IDLE_FLAG_MEDIA22PERI_CUB_MASK                          0x00100000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DRAM_BIST_SYSDATA_SHIFT                       21
#define PERI_CRG_PERISTAT8_IDLE_FLAG_DRAM_BIST_SYSDATA_MASK                        0x00200000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XRCP_SHIFT                                    22
#define PERI_CRG_PERISTAT8_IDLE_FLAG_XRCP_MASK                                     0x00400000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SCE_SEC_SHIFT                                 23
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SCE_SEC_MASK                                  0x00800000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SCE_COMM_SHIFT                                24
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SCE_COMM_MASK                                 0x01000000
#define PERI_CRG_PERISTAT8_BBIP_IDLE_STATUS_SHIFT                                  25
#define PERI_CRG_PERISTAT8_BBIP_IDLE_STATUS_MASK                                   0x02000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU1_PERI_SHIFT                          26
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU1_PERI_MASK                           0x04000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU0_PERI_SHIFT                          27
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TBU0_PERI_MASK                           0x08000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_CPU_SHIFT                            28
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_CPU_MASK                             0x10000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_XRCP_SHIFT                           29
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_XRCP_MASK                            0x20000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TCU_PERI_SHIFT                           30
#define PERI_CRG_PERISTAT8_IDLE_FLAG_SMMU_TCU_PERI_MASK                            0x40000000
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_TCUBIST_SHIFT                        31
#define PERI_CRG_PERISTAT8_IDLE_FLAG_PERFSTAT_TCUBIST_MASK                         0x80000000
#define PERI_CRG_PERISTAT9                         0x073c
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_56_M1CUB_SHIFT                       1
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_56_M1CUB_MASK                        0x00000002
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_55_M1CUB_SHIFT                       2
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_55_M1CUB_MASK                        0x00000004
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_6_SHIFT                              3
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_6_MASK                               0x00000008
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_1_SHIFT                              4
#define PERI_CRG_PERISTAT9_IDLE_FLAG_PERFSTAT_1_MASK                               0x00000010
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRD_SHIFT                       5
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRD_MASK                        0x00000020
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRC_SHIFT                       6
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRC_MASK                        0x00000040
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRB_SHIFT                       7
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRB_MASK                        0x00000080
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRA_SHIFT                       8
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DMC_UHA_VWDB_DDRA_MASK                        0x00000100
#define PERI_CRG_PERISTAT9_XCTRL_DDR_BUS_NO_PENDING_TRANS_SHIFT                    9
#define PERI_CRG_PERISTAT9_XCTRL_DDR_BUS_NO_PENDING_TRANS_MASK                     0x00000200
#define PERI_CRG_PERISTAT9_XCTRL_CPU_BUS_NO_PENDING_TRANS_SHIFT                    10
#define PERI_CRG_PERISTAT9_XCTRL_CPU_BUS_NO_PENDING_TRANS_MASK                     0x00000400
#define PERI_CRG_PERISTAT9_SYSMEM23_SRT_IDLE_SHIFT                                 11
#define PERI_CRG_PERISTAT9_SYSMEM23_SRT_IDLE_MASK                                  0x00000800
#define PERI_CRG_PERISTAT9_SYSMEM01_SRT_IDLE_SHIFT                                 12
#define PERI_CRG_PERISTAT9_SYSMEM01_SRT_IDLE_MASK                                  0x00001000
#define PERI_CRG_PERISTAT9_SYSMEM23_AA_IDLE_SHIFT                                  13
#define PERI_CRG_PERISTAT9_SYSMEM23_AA_IDLE_MASK                                   0x00002000
#define PERI_CRG_PERISTAT9_SYSMEM01_AA_IDLE_SHIFT                                  14
#define PERI_CRG_PERISTAT9_SYSMEM01_AA_IDLE_MASK                                   0x00004000
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_3_SHIFT                                   15
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_3_MASK                                    0x00008000
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_2_SHIFT                                   16
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_2_MASK                                    0x00010000
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_1_SHIFT                                   17
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_1_MASK                                    0x00020000
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_0_SHIFT                                   18
#define PERI_CRG_PERISTAT9_UHA_NOPENDING_0_MASK                                    0x00040000
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_3_SHIFT                                19
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_3_MASK                                 0x00080000
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_3_SHIFT                                20
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_3_MASK                                 0x00100000
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_2_SHIFT                                21
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_2_MASK                                 0x00200000
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_2_SHIFT                                22
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_2_MASK                                 0x00400000
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_1_SHIFT                                23
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_1_MASK                                 0x00800000
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_1_SHIFT                                24
#define PERI_CRG_PERISTAT9_UAS_RD_NOPENDING_1_MASK                                 0x01000000
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_0_SHIFT                                25
#define PERI_CRG_PERISTAT9_USA_WR_NOPENDING_0_MASK                                 0x02000000
#define PERI_CRG_PERISTAT9_USA_RD_NOPENDING_0_SHIFT                                26
#define PERI_CRG_PERISTAT9_USA_RD_NOPENDING_0_MASK                                 0x04000000
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DRAM_BIST_SYSCUB_SHIFT                        27
#define PERI_CRG_PERISTAT9_IDLE_FLAG_DRAM_BIST_SYSCUB_MASK                         0x08000000
#define PERI_CRG_PERISTAT9_M2CUB_AA_CUB_IDLE_SHIFT                                 28
#define PERI_CRG_PERISTAT9_M2CUB_AA_CUB_IDLE_MASK                                  0x10000000
#define PERI_CRG_PERISTAT9_M2CUB_AA_MS_IDLE_SHIFT                                  29
#define PERI_CRG_PERISTAT9_M2CUB_AA_MS_IDLE_MASK                                   0x20000000
#define PERI_CRG_PERISTAT9_M2CUB_NO_PENDING_SHIFT                                  30
#define PERI_CRG_PERISTAT9_M2CUB_NO_PENDING_MASK                                   0x40000000
#define PERI_CRG_PERISTAT9_M1CUB_SRT_IDLE_SHIFT                                    31
#define PERI_CRG_PERISTAT9_M1CUB_SRT_IDLE_MASK                                     0x80000000
#define PERI_CRG_PERISTAT10                        0x0740
#define PERI_CRG_PERISTAT11                        0x0744
#define PERI_CRG_PERISTAT11_HSS1_NOC_PORT_NO_PENDING_TRANS_SHIFT                   0
#define PERI_CRG_PERISTAT11_HSS1_NOC_PORT_NO_PENDING_TRANS_MASK                    0x0001ffff
#define PERI_CRG_PERISTAT11_IDLE_FLAG_DMC_USA_DRAIN_REQ_SHIFT                      17
#define PERI_CRG_PERISTAT11_IDLE_FLAG_DMC_USA_DRAIN_REQ_MASK                       0x00020000
#define PERI_CRG_PERISTAT11_IDLE_FLAG_DMC_USA_EFFICIENCY_REQ_SHIFT                 18
#define PERI_CRG_PERISTAT11_IDLE_FLAG_DMC_USA_EFFICIENCY_REQ_MASK                  0x00040000
#define PERI_CRG_PERISTAT11_IDLE_FLAG_PMHUB_DCC_SHIFT                              19
#define PERI_CRG_PERISTAT11_IDLE_FLAG_PMHUB_DCC_MASK                               0x00080000
#define PERI_CRG_PERISTAT12                        0x0748
#define PERI_CRG_PERISTAT12_HSS2_NOC_PORT_NO_PENDING_TRANS_SHIFT                   0
#define PERI_CRG_PERISTAT12_HSS2_NOC_PORT_NO_PENDING_TRANS_MASK                    0x01ffffff
#define PERI_CRG_PERISTAT13                        0x074c
#define PERI_CRG_PERISTAT13_LPIS_NOC_TGT_NO_PENDING_TRANS_SHIFT                    0
#define PERI_CRG_PERISTAT13_LPIS_NOC_TGT_NO_PENDING_TRANS_MASK                     0x0000ffff
#define PERI_CRG_PERISTAT14                        0x0750
#define PERI_CRG_PERISTAT15                        0x0754
#define PERI_CRG_PERISTAT16                        0x0758
#define PERI_CRG_PERISTAT17                        0x075c
#define PERI_CRG_PERISTAT18                        0x0760
#define PERI_CRG_PERISTAT19                        0x0764
#define PERI_CRG_PERISTAT20                        0x0768
#define PERI_CRG_PERISTAT20_XRSE_NOC_PORT_NO_PENDING_TRANS_SHIFT                   0
#define PERI_CRG_PERISTAT20_XRSE_NOC_PORT_NO_PENDING_TRANS_MASK                    0x00ffffff
#define PERI_CRG_PERISTAT21                        0x076c
#define PERI_CRG_PERISTAT21_CPU_NOC_PORT_NO_PENDING_TRANS_SHIFT                    0
#define PERI_CRG_PERISTAT21_CPU_NOC_PORT_NO_PENDING_TRANS_MASK                     0x000fffff
#define PERI_CRG_PERISTAT22                        0x0770
#define PERI_CRG_PERISTAT22_GPUCFG_NOC_PORT_NO_PENDING_TRANS_SHIFT                 0
#define PERI_CRG_PERISTAT22_GPUCFG_NOC_PORT_NO_PENDING_TRANS_MASK                  0x000000ff
#define PERI_CRG_PERISTAT23                        0x0774
#define PERI_CRG_PERISTAT23_MEDIA2_NOC_PORT_NO_PENDING_TRANS_SHIFT                 0
#define PERI_CRG_PERISTAT23_MEDIA2_NOC_PORT_NO_PENDING_TRANS_MASK                  0x0fffffff
#define PERI_CRG_PERISTAT24                        0x0778
#define PERI_CRG_PERISTAT24_NPU_NOC_PORT_NO_PENDING_TRANS_SHIFT                    0
#define PERI_CRG_PERISTAT24_NPU_NOC_PORT_NO_PENDING_TRANS_MASK                     0x1fffffff
#define PERI_CRG_PERISTAT25                        0x077c
#define PERI_CRG_PERISTAT25_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_SHIFT                0
#define PERI_CRG_PERISTAT25_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_MASK                 0x000001ff
#define PERI_CRG_PERISTAT26                        0x0780
#define PERI_CRG_PERISTAT27                        0x0784
#define PERI_CRG_PERISTAT40                        0x0788
#define PERI_CRG_PERISTAT40_DPU_NOC_NO_PENDING_TRANS_SHIFT                         0
#define PERI_CRG_PERISTAT40_DPU_NOC_NO_PENDING_TRANS_MASK                          0x007fffff
#define PERI_CRG_PERISTAT41                        0x078c
#define PERI_CRG_PERISTAT41_MEDIA1_NOC_NO_PENDING_TRANS_SHIFT                      0
#define PERI_CRG_PERISTAT41_MEDIA1_NOC_NO_PENDING_TRANS_MASK                       0x00003fff
#define PERI_CRG_PERISTAT42                        0x0790
#define PERI_CRG_PERISTAT42_MEDIA2_NOC_NO_PENDING_TRANS_SHIFT                      0
#define PERI_CRG_PERISTAT42_MEDIA2_NOC_NO_PENDING_TRANS_MASK                       0x0fffffff
#define PERI_CRG_PERISTAT33                        0x0800
#define PERI_CRG_PERISTAT34                        0x0804
#define PERI_CRG_PERISTAT35                        0x0808
#define PERI_CRG_PERISTAT36                        0x080c
#define PERI_CRG_PERISTAT37                        0x0810
#define PERI_CRG_PERISTAT38                        0x0814
#define PERI_CRG_PERISTAT39                        0x0818
#define PERI_CRG_CLKGT4_SET                        0x1000
#define PERI_CRG_CLKGT4_SET_GT_PCLK_PERFSTAT_SHIFT                                 0
#define PERI_CRG_CLKGT4_SET_GT_CLK_DCC_SHIFT                                       1
#define PERI_CRG_CLKGT4_SET_GT_ACLK_DCC_SHIFT                                      2
#define PERI_CRG_CLKGT4_SET_GT_CLK_DMA_BUS_DATA_SHIFT                              3
#define PERI_CRG_CLKGT4_SET_GT_CLK_CFGBUS_DMA_SHIFT                                4
#define PERI_CRG_CLKGT4_SET_GT_CLK_DMA0_SHIFT                                      5
#define PERI_CRG_CLKGT4_SET_GT_CLK_DMA1_SHIFT                                      6
#define PERI_CRG_CLKGT4_SET_GT_PCLK_DMA0_SHIFT                                     7
#define PERI_CRG_CLKGT4_SET_GT_PCLK_DMA1_SHIFT                                     8
#define PERI_CRG_CLKGT4_SET_GT_CLK_DMA0_TPC_SHIFT                                  9
#define PERI_CRG_CLKGT4_SET_GT_CLK_DMA1_TPC_SHIFT                                  10
#define PERI_CRG_CLKGT4_SET_GT_PCLK_DMA0_TPC_SHIFT                                 11
#define PERI_CRG_CLKGT4_SET_GT_PCLK_DMA1_TPC_SHIFT                                 12
#define PERI_CRG_CLKGT4_SET_GT_PCLK_XRCP_TPC_SHIFT                                 13
#define PERI_CRG_CLKGT4_SET_GT_CLK_XRCP_TPC_SHIFT                                  14
#define PERI_CRG_CLKGT4_SET_GT_PCLK_XRCP_SHIFT                                     15
#define PERI_CRG_CLKGT4_SET_GT_CLK_XRCP_SHIFT                                      16
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI4_SHIFT                                     17
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI5_SHIFT                                     18
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI6_SHIFT                                     19
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI4_SHIFT                                      20
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI5_SHIFT                                      21
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI6_SHIFT                                      22
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI2_SHIFT                                     23
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI2_SHIFT                                      24
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI3_SHIFT                                     25
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI3_SHIFT                                      26
#define PERI_CRG_CLKGT4_SET_GT_ACLK_PERFSTAT_SHIFT                                 27
#define PERI_CRG_CLKGT4_SET_GT_PCLK_PERFMON_PERI_SHIFT                             28
#define PERI_CRG_CLKGT4_SET_GT_ACLK_PERFCTRL_SHIFT                                 29
#define PERI_CRG_CLKGT4_SET_GT_PCLK_SPI8_SHIFT                                     30
#define PERI_CRG_CLKGT4_SET_GT_CLK_SPI8_SHIFT                                      31
#define PERI_CRG_CLKGT4_CLR                        0x1004
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_PERFSTAT_SHIFT                                 0
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DCC_SHIFT                                       1
#define PERI_CRG_CLKGT4_CLR_GT_ACLK_DCC_SHIFT                                      2
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DMA_BUS_DATA_SHIFT                              3
#define PERI_CRG_CLKGT4_CLR_GT_CLK_CFGBUS_DMA_SHIFT                                4
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DMA0_SHIFT                                      5
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DMA1_SHIFT                                      6
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_DMA0_SHIFT                                     7
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_DMA1_SHIFT                                     8
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DMA0_TPC_SHIFT                                  9
#define PERI_CRG_CLKGT4_CLR_GT_CLK_DMA1_TPC_SHIFT                                  10
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_DMA0_TPC_SHIFT                                 11
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_DMA1_TPC_SHIFT                                 12
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_XRCP_TPC_SHIFT                                 13
#define PERI_CRG_CLKGT4_CLR_GT_CLK_XRCP_TPC_SHIFT                                  14
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_XRCP_SHIFT                                     15
#define PERI_CRG_CLKGT4_CLR_GT_CLK_XRCP_SHIFT                                      16
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI4_SHIFT                                     17
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI5_SHIFT                                     18
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI6_SHIFT                                     19
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI4_SHIFT                                      20
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI5_SHIFT                                      21
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI6_SHIFT                                      22
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI2_SHIFT                                     23
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI2_SHIFT                                      24
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI3_SHIFT                                     25
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI3_SHIFT                                      26
#define PERI_CRG_CLKGT4_CLR_GT_ACLK_PERFSTAT_SHIFT                                 27
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_PERFMON_PERI_SHIFT                             28
#define PERI_CRG_CLKGT4_CLR_GT_ACLK_PERFCTRL_SHIFT                                 29
#define PERI_CRG_CLKGT4_CLR_GT_PCLK_SPI8_SHIFT                                     30
#define PERI_CRG_CLKGT4_CLR_GT_CLK_SPI8_SHIFT                                      31
#define PERI_CRG_CLKGT4_READ                       0x1008
#define PERI_CRG_CLKGT4_READ_GT_PCLK_PERFSTAT_SHIFT                                0
#define PERI_CRG_CLKGT4_READ_GT_PCLK_PERFSTAT_MASK                                 0x00000001
#define PERI_CRG_CLKGT4_READ_GT_CLK_DCC_SHIFT                                      1
#define PERI_CRG_CLKGT4_READ_GT_CLK_DCC_MASK                                       0x00000002
#define PERI_CRG_CLKGT4_READ_GT_ACLK_DCC_SHIFT                                     2
#define PERI_CRG_CLKGT4_READ_GT_ACLK_DCC_MASK                                      0x00000004
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA_BUS_DATA_SHIFT                             3
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA_BUS_DATA_MASK                              0x00000008
#define PERI_CRG_CLKGT4_READ_GT_CLK_CFGBUS_DMA_SHIFT                               4
#define PERI_CRG_CLKGT4_READ_GT_CLK_CFGBUS_DMA_MASK                                0x00000010
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA0_SHIFT                                     5
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA0_MASK                                      0x00000020
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA1_SHIFT                                     6
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA1_MASK                                      0x00000040
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA0_SHIFT                                    7
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA0_MASK                                     0x00000080
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA1_SHIFT                                    8
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA1_MASK                                     0x00000100
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA0_TPC_SHIFT                                 9
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA0_TPC_MASK                                  0x00000200
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA1_TPC_SHIFT                                 10
#define PERI_CRG_CLKGT4_READ_GT_CLK_DMA1_TPC_MASK                                  0x00000400
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA0_TPC_SHIFT                                11
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA0_TPC_MASK                                 0x00000800
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA1_TPC_SHIFT                                12
#define PERI_CRG_CLKGT4_READ_GT_PCLK_DMA1_TPC_MASK                                 0x00001000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_XRCP_TPC_SHIFT                                13
#define PERI_CRG_CLKGT4_READ_GT_PCLK_XRCP_TPC_MASK                                 0x00002000
#define PERI_CRG_CLKGT4_READ_GT_CLK_XRCP_TPC_SHIFT                                 14
#define PERI_CRG_CLKGT4_READ_GT_CLK_XRCP_TPC_MASK                                  0x00004000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_XRCP_SHIFT                                    15
#define PERI_CRG_CLKGT4_READ_GT_PCLK_XRCP_MASK                                     0x00008000
#define PERI_CRG_CLKGT4_READ_GT_CLK_XRCP_SHIFT                                     16
#define PERI_CRG_CLKGT4_READ_GT_CLK_XRCP_MASK                                      0x00010000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI4_SHIFT                                    17
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI4_MASK                                     0x00020000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI5_SHIFT                                    18
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI5_MASK                                     0x00040000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI6_SHIFT                                    19
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI6_MASK                                     0x00080000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI4_SHIFT                                     20
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI4_MASK                                      0x00100000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI5_SHIFT                                     21
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI5_MASK                                      0x00200000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI6_SHIFT                                     22
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI6_MASK                                      0x00400000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI2_SHIFT                                    23
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI2_MASK                                     0x00800000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI2_SHIFT                                     24
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI2_MASK                                      0x01000000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI3_SHIFT                                    25
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI3_MASK                                     0x02000000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI3_SHIFT                                     26
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI3_MASK                                      0x04000000
#define PERI_CRG_CLKGT4_READ_GT_ACLK_PERFSTAT_SHIFT                                27
#define PERI_CRG_CLKGT4_READ_GT_ACLK_PERFSTAT_MASK                                 0x08000000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_PERFMON_PERI_SHIFT                            28
#define PERI_CRG_CLKGT4_READ_GT_PCLK_PERFMON_PERI_MASK                             0x10000000
#define PERI_CRG_CLKGT4_READ_GT_ACLK_PERFCTRL_SHIFT                                29
#define PERI_CRG_CLKGT4_READ_GT_ACLK_PERFCTRL_MASK                                 0x20000000
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI8_SHIFT                                    30
#define PERI_CRG_CLKGT4_READ_GT_PCLK_SPI8_MASK                                     0x40000000
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI8_SHIFT                                     31
#define PERI_CRG_CLKGT4_READ_GT_CLK_SPI8_MASK                                      0x80000000
#define PERI_CRG_CLKST4                            0x100c
#define PERI_CRG_CLKST4_ST_PCLK_PERFSTAT_SHIFT                                     0
#define PERI_CRG_CLKST4_ST_PCLK_PERFSTAT_MASK                                      0x00000001
#define PERI_CRG_CLKST4_ST_CLK_DCC_SHIFT                                           1
#define PERI_CRG_CLKST4_ST_CLK_DCC_MASK                                            0x00000002
#define PERI_CRG_CLKST4_ST_ACLK_DCC_SHIFT                                          2
#define PERI_CRG_CLKST4_ST_ACLK_DCC_MASK                                           0x00000004
#define PERI_CRG_CLKST4_ST_CLK_DMA_BUS_DATA_SHIFT                                  3
#define PERI_CRG_CLKST4_ST_CLK_DMA_BUS_DATA_MASK                                   0x00000008
#define PERI_CRG_CLKST4_ST_CLK_CFGBUS_DMA_SHIFT                                    4
#define PERI_CRG_CLKST4_ST_CLK_CFGBUS_DMA_MASK                                     0x00000010
#define PERI_CRG_CLKST4_ST_CLK_DMA0_SHIFT                                          5
#define PERI_CRG_CLKST4_ST_CLK_DMA0_MASK                                           0x00000020
#define PERI_CRG_CLKST4_ST_CLK_DMA1_SHIFT                                          6
#define PERI_CRG_CLKST4_ST_CLK_DMA1_MASK                                           0x00000040
#define PERI_CRG_CLKST4_ST_PCLK_DMA0_SHIFT                                         7
#define PERI_CRG_CLKST4_ST_PCLK_DMA0_MASK                                          0x00000080
#define PERI_CRG_CLKST4_ST_PCLK_DMA1_SHIFT                                         8
#define PERI_CRG_CLKST4_ST_PCLK_DMA1_MASK                                          0x00000100
#define PERI_CRG_CLKST4_ST_CLK_DMA0_TPC_SHIFT                                      9
#define PERI_CRG_CLKST4_ST_CLK_DMA0_TPC_MASK                                       0x00000200
#define PERI_CRG_CLKST4_ST_CLK_DMA1_TPC_SHIFT                                      10
#define PERI_CRG_CLKST4_ST_CLK_DMA1_TPC_MASK                                       0x00000400
#define PERI_CRG_CLKST4_ST_PCLK_DMA0_TPC_SHIFT                                     11
#define PERI_CRG_CLKST4_ST_PCLK_DMA0_TPC_MASK                                      0x00000800
#define PERI_CRG_CLKST4_ST_PCLK_DMA1_TPC_SHIFT                                     12
#define PERI_CRG_CLKST4_ST_PCLK_DMA1_TPC_MASK                                      0x00001000
#define PERI_CRG_CLKST4_ST_PCLK_XRCP_TPC_SHIFT                                     13
#define PERI_CRG_CLKST4_ST_PCLK_XRCP_TPC_MASK                                      0x00002000
#define PERI_CRG_CLKST4_ST_CLK_XRCP_TPC_SHIFT                                      14
#define PERI_CRG_CLKST4_ST_CLK_XRCP_TPC_MASK                                       0x00004000
#define PERI_CRG_CLKST4_ST_PCLK_XRCP_SHIFT                                         15
#define PERI_CRG_CLKST4_ST_PCLK_XRCP_MASK                                          0x00008000
#define PERI_CRG_CLKST4_ST_CLK_XRCP_SHIFT                                          16
#define PERI_CRG_CLKST4_ST_CLK_XRCP_MASK                                           0x00010000
#define PERI_CRG_CLKST4_ST_PCLK_SPI4_SHIFT                                         17
#define PERI_CRG_CLKST4_ST_PCLK_SPI4_MASK                                          0x00020000
#define PERI_CRG_CLKST4_ST_PCLK_SPI5_SHIFT                                         18
#define PERI_CRG_CLKST4_ST_PCLK_SPI5_MASK                                          0x00040000
#define PERI_CRG_CLKST4_ST_PCLK_SPI6_SHIFT                                         19
#define PERI_CRG_CLKST4_ST_PCLK_SPI6_MASK                                          0x00080000
#define PERI_CRG_CLKST4_ST_CLK_SPI4_SHIFT                                          20
#define PERI_CRG_CLKST4_ST_CLK_SPI4_MASK                                           0x00100000
#define PERI_CRG_CLKST4_ST_CLK_SPI5_SHIFT                                          21
#define PERI_CRG_CLKST4_ST_CLK_SPI5_MASK                                           0x00200000
#define PERI_CRG_CLKST4_ST_CLK_SPI6_SHIFT                                          22
#define PERI_CRG_CLKST4_ST_CLK_SPI6_MASK                                           0x00400000
#define PERI_CRG_CLKST4_ST_PCLK_SPI2_SHIFT                                         23
#define PERI_CRG_CLKST4_ST_PCLK_SPI2_MASK                                          0x00800000
#define PERI_CRG_CLKST4_ST_CLK_SPI2_SHIFT                                          24
#define PERI_CRG_CLKST4_ST_CLK_SPI2_MASK                                           0x01000000
#define PERI_CRG_CLKST4_ST_PCLK_SPI3_SHIFT                                         25
#define PERI_CRG_CLKST4_ST_PCLK_SPI3_MASK                                          0x02000000
#define PERI_CRG_CLKST4_ST_CLK_SPI3_SHIFT                                          26
#define PERI_CRG_CLKST4_ST_CLK_SPI3_MASK                                           0x04000000
#define PERI_CRG_CLKST4_ST_ACLK_PERFSTAT_SHIFT                                     27
#define PERI_CRG_CLKST4_ST_ACLK_PERFSTAT_MASK                                      0x08000000
#define PERI_CRG_CLKST4_ST_PCLK_PERFMON_PERI_SHIFT                                 28
#define PERI_CRG_CLKST4_ST_PCLK_PERFMON_PERI_MASK                                  0x10000000
#define PERI_CRG_CLKST4_ST_ACLK_PERFCTRL_SHIFT                                     29
#define PERI_CRG_CLKST4_ST_ACLK_PERFCTRL_MASK                                      0x20000000
#define PERI_CRG_CLKST4_ST_PCLK_SPI8_SHIFT                                         30
#define PERI_CRG_CLKST4_ST_PCLK_SPI8_MASK                                          0x40000000
#define PERI_CRG_CLKST4_ST_CLK_SPI8_SHIFT                                          31
#define PERI_CRG_CLKST4_ST_CLK_SPI8_MASK                                           0x80000000
#define PERI_CRG_CLKGT5_SET                        0x1010
#define PERI_CRG_CLKGT5_SET_GT_CLK_I2S16_SHIFT                                     0
#define PERI_CRG_CLKGT5_SET_GT_CLK_I2S17_SHIFT                                     1
#define PERI_CRG_CLKGT5_SET_GT_PCLK_I2S16_SHIFT                                    2
#define PERI_CRG_CLKGT5_SET_GT_PCLK_I2S17_SHIFT                                    3
#define PERI_CRG_CLKGT5_SET_GT_CLK_SYSDATA_BIST_SHIFT                              4
#define PERI_CRG_CLKGT5_SET_GT_CLK_SYSCUB_BIST_SHIFT                               5
#define PERI_CRG_CLKGT5_SET_GT_PCLK_SYSDATA_BIST_SHIFT                             6
#define PERI_CRG_CLKGT5_SET_GT_PCLK_SYSCUB_BIST_SHIFT                              7
#define PERI_CRG_CLKGT5_SET_GT_PCLK_SLCL_PERF_SHIFT                                8
#define PERI_CRG_CLKGT5_SET_GT_PCLK_SLCR_PERF_SHIFT                                9
#define PERI_CRG_CLKGT5_CLR                        0x1014
#define PERI_CRG_CLKGT5_CLR_GT_CLK_I2S16_SHIFT                                     0
#define PERI_CRG_CLKGT5_CLR_GT_CLK_I2S17_SHIFT                                     1
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_I2S16_SHIFT                                    2
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_I2S17_SHIFT                                    3
#define PERI_CRG_CLKGT5_CLR_GT_CLK_SYSDATA_BIST_SHIFT                              4
#define PERI_CRG_CLKGT5_CLR_GT_CLK_SYSCUB_BIST_SHIFT                               5
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_SYSDATA_BIST_SHIFT                             6
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_SYSCUB_BIST_SHIFT                              7
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_SLCL_PERF_SHIFT                                8
#define PERI_CRG_CLKGT5_CLR_GT_PCLK_SLCR_PERF_SHIFT                                9
#define PERI_CRG_CLKGT5_READ                       0x1018
#define PERI_CRG_CLKGT5_READ_GT_CLK_I2S16_SHIFT                                    0
#define PERI_CRG_CLKGT5_READ_GT_CLK_I2S16_MASK                                     0x00000001
#define PERI_CRG_CLKGT5_READ_GT_CLK_I2S17_SHIFT                                    1
#define PERI_CRG_CLKGT5_READ_GT_CLK_I2S17_MASK                                     0x00000002
#define PERI_CRG_CLKGT5_READ_GT_PCLK_I2S16_SHIFT                                   2
#define PERI_CRG_CLKGT5_READ_GT_PCLK_I2S16_MASK                                    0x00000004
#define PERI_CRG_CLKGT5_READ_GT_PCLK_I2S17_SHIFT                                   3
#define PERI_CRG_CLKGT5_READ_GT_PCLK_I2S17_MASK                                    0x00000008
#define PERI_CRG_CLKGT5_READ_GT_CLK_SYSDATA_BIST_SHIFT                             4
#define PERI_CRG_CLKGT5_READ_GT_CLK_SYSDATA_BIST_MASK                              0x00000010
#define PERI_CRG_CLKGT5_READ_GT_CLK_SYSCUB_BIST_SHIFT                              5
#define PERI_CRG_CLKGT5_READ_GT_CLK_SYSCUB_BIST_MASK                               0x00000020
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SYSDATA_BIST_SHIFT                            6
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SYSDATA_BIST_MASK                             0x00000040
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SYSCUB_BIST_SHIFT                             7
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SYSCUB_BIST_MASK                              0x00000080
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SLCL_PERF_SHIFT                               8
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SLCL_PERF_MASK                                0x00000100
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SLCR_PERF_SHIFT                               9
#define PERI_CRG_CLKGT5_READ_GT_PCLK_SLCR_PERF_MASK                                0x00000200
#define PERI_CRG_CLKST5                            0x101c
#define PERI_CRG_CLKST5_ST_CLK_I2S16_SHIFT                                         0
#define PERI_CRG_CLKST5_ST_CLK_I2S16_MASK                                          0x00000001
#define PERI_CRG_CLKST5_ST_CLK_I2S17_SHIFT                                         1
#define PERI_CRG_CLKST5_ST_CLK_I2S17_MASK                                          0x00000002
#define PERI_CRG_CLKST5_ST_PCLK_I2S16_SHIFT                                        2
#define PERI_CRG_CLKST5_ST_PCLK_I2S16_MASK                                         0x00000004
#define PERI_CRG_CLKST5_ST_PCLK_I2S17_SHIFT                                        3
#define PERI_CRG_CLKST5_ST_PCLK_I2S17_MASK                                         0x00000008
#define PERI_CRG_CLKST5_ST_CLK_SYSDATA_BIST_SHIFT                                  4
#define PERI_CRG_CLKST5_ST_CLK_SYSDATA_BIST_MASK                                   0x00000010
#define PERI_CRG_CLKST5_ST_CLK_SYSCUB_BIST_SHIFT                                   5
#define PERI_CRG_CLKST5_ST_CLK_SYSCUB_BIST_MASK                                    0x00000020
#define PERI_CRG_CLKST5_ST_PCLK_SYSDATA_BIST_SHIFT                                 6
#define PERI_CRG_CLKST5_ST_PCLK_SYSDATA_BIST_MASK                                  0x00000040
#define PERI_CRG_CLKST5_ST_PCLK_SYSCUB_BIST_SHIFT                                  7
#define PERI_CRG_CLKST5_ST_PCLK_SYSCUB_BIST_MASK                                   0x00000080
#define PERI_CRG_CLKST5_ST_PCLK_SLCL_PERF_SHIFT                                    8
#define PERI_CRG_CLKST5_ST_PCLK_SLCL_PERF_MASK                                     0x00000100
#define PERI_CRG_CLKST5_ST_PCLK_SLCR_PERF_SHIFT                                    9
#define PERI_CRG_CLKST5_ST_PCLK_SLCR_PERF_MASK                                     0x00000200
#define PERI_CRG_RST3_SET                          0x1100
#define PERI_CRG_RST3_SET_IP_RST_I2S16_N_SHIFT                                     0
#define PERI_CRG_RST3_SET_IP_RST_I2S17_N_SHIFT                                     1
#define PERI_CRG_RST3_SET_IP_RST_SYSDATA_BIST_N_SHIFT                              2
#define PERI_CRG_RST3_SET_IP_RST_SYSCUB_BIST_N_SHIFT                               3
#define PERI_CRG_RST3_SET_IP_RST_SPI2_N_SHIFT                                      4
#define PERI_CRG_RST3_SET_IP_RST_SPI3_N_SHIFT                                      5
#define PERI_CRG_RST3_SET_IP_RST_SPI4_N_SHIFT                                      6
#define PERI_CRG_RST3_SET_IP_RST_SPI5_N_SHIFT                                      7
#define PERI_CRG_RST3_SET_IP_RST_SPI6_N_SHIFT                                      8
#define PERI_CRG_RST3_SET_IP_RST_SPI8_N_SHIFT                                      9
#define PERI_CRG_RST3_SET_IP_RST_DMA0_N_SHIFT                                      10
#define PERI_CRG_RST3_SET_IP_RST_DMA1_N_SHIFT                                      11
#define PERI_CRG_RST3_SET_IP_RST_PERFCTRL_N_SHIFT                                  12
#define PERI_CRG_RST3_SET_IP_RST_DMA0_TPC_N_SHIFT                                  13
#define PERI_CRG_RST3_SET_IP_RST_DMA1_TPC_N_SHIFT                                  14
#define PERI_CRG_RST3_SET_IP_RST_XRCP_TPC_N_SHIFT                                  15
#define PERI_CRG_RST3_SET_IP_RST_XRCP_N_SHIFT                                      16
#define PERI_CRG_RST3_SET_IP_RST_DCC_N_SHIFT                                       17
#define PERI_CRG_RST3_SET_IP_RST_DMA_BUS_N_SHIFT                                   18
#define PERI_CRG_RST3_CLR                          0x1104
#define PERI_CRG_RST3_CLR_IP_RST_I2S16_N_SHIFT                                     0
#define PERI_CRG_RST3_CLR_IP_RST_I2S17_N_SHIFT                                     1
#define PERI_CRG_RST3_CLR_IP_RST_SYSDATA_BIST_N_SHIFT                              2
#define PERI_CRG_RST3_CLR_IP_RST_SYSCUB_BIST_N_SHIFT                               3
#define PERI_CRG_RST3_CLR_IP_RST_SPI2_N_SHIFT                                      4
#define PERI_CRG_RST3_CLR_IP_RST_SPI3_N_SHIFT                                      5
#define PERI_CRG_RST3_CLR_IP_RST_SPI4_N_SHIFT                                      6
#define PERI_CRG_RST3_CLR_IP_RST_SPI5_N_SHIFT                                      7
#define PERI_CRG_RST3_CLR_IP_RST_SPI6_N_SHIFT                                      8
#define PERI_CRG_RST3_CLR_IP_RST_SPI8_N_SHIFT                                      9
#define PERI_CRG_RST3_CLR_IP_RST_DMA0_N_SHIFT                                      10
#define PERI_CRG_RST3_CLR_IP_RST_DMA1_N_SHIFT                                      11
#define PERI_CRG_RST3_CLR_IP_RST_PERFCTRL_N_SHIFT                                  12
#define PERI_CRG_RST3_CLR_IP_RST_DMA0_TPC_N_SHIFT                                  13
#define PERI_CRG_RST3_CLR_IP_RST_DMA1_TPC_N_SHIFT                                  14
#define PERI_CRG_RST3_CLR_IP_RST_XRCP_TPC_N_SHIFT                                  15
#define PERI_CRG_RST3_CLR_IP_RST_XRCP_N_SHIFT                                      16
#define PERI_CRG_RST3_CLR_IP_RST_DCC_N_SHIFT                                       17
#define PERI_CRG_RST3_CLR_IP_RST_DMA_BUS_N_SHIFT                                   18
#define PERI_CRG_RST3_READ                         0x1108
#define PERI_CRG_RST3_READ_IP_RST_I2S16_N_SHIFT                                    0
#define PERI_CRG_RST3_READ_IP_RST_I2S16_N_MASK                                     0x00000001
#define PERI_CRG_RST3_READ_IP_RST_I2S17_N_SHIFT                                    1
#define PERI_CRG_RST3_READ_IP_RST_I2S17_N_MASK                                     0x00000002
#define PERI_CRG_RST3_READ_IP_RST_SYSDATA_BIST_N_SHIFT                             2
#define PERI_CRG_RST3_READ_IP_RST_SYSDATA_BIST_N_MASK                              0x00000004
#define PERI_CRG_RST3_READ_IP_RST_SYSCUB_BIST_N_SHIFT                              3
#define PERI_CRG_RST3_READ_IP_RST_SYSCUB_BIST_N_MASK                               0x00000008
#define PERI_CRG_RST3_READ_IP_RST_SPI2_N_SHIFT                                     4
#define PERI_CRG_RST3_READ_IP_RST_SPI2_N_MASK                                      0x00000010
#define PERI_CRG_RST3_READ_IP_RST_SPI3_N_SHIFT                                     5
#define PERI_CRG_RST3_READ_IP_RST_SPI3_N_MASK                                      0x00000020
#define PERI_CRG_RST3_READ_IP_RST_SPI4_N_SHIFT                                     6
#define PERI_CRG_RST3_READ_IP_RST_SPI4_N_MASK                                      0x00000040
#define PERI_CRG_RST3_READ_IP_RST_SPI5_N_SHIFT                                     7
#define PERI_CRG_RST3_READ_IP_RST_SPI5_N_MASK                                      0x00000080
#define PERI_CRG_RST3_READ_IP_RST_SPI6_N_SHIFT                                     8
#define PERI_CRG_RST3_READ_IP_RST_SPI6_N_MASK                                      0x00000100
#define PERI_CRG_RST3_READ_IP_RST_SPI8_N_SHIFT                                     9
#define PERI_CRG_RST3_READ_IP_RST_SPI8_N_MASK                                      0x00000200
#define PERI_CRG_RST3_READ_IP_RST_DMA0_N_SHIFT                                     10
#define PERI_CRG_RST3_READ_IP_RST_DMA0_N_MASK                                      0x00000400
#define PERI_CRG_RST3_READ_IP_RST_DMA1_N_SHIFT                                     11
#define PERI_CRG_RST3_READ_IP_RST_DMA1_N_MASK                                      0x00000800
#define PERI_CRG_RST3_READ_IP_RST_PERFCTRL_N_SHIFT                                 12
#define PERI_CRG_RST3_READ_IP_RST_PERFCTRL_N_MASK                                  0x00001000
#define PERI_CRG_RST3_READ_IP_RST_DMA0_TPC_N_SHIFT                                 13
#define PERI_CRG_RST3_READ_IP_RST_DMA0_TPC_N_MASK                                  0x00002000
#define PERI_CRG_RST3_READ_IP_RST_DMA1_TPC_N_SHIFT                                 14
#define PERI_CRG_RST3_READ_IP_RST_DMA1_TPC_N_MASK                                  0x00004000
#define PERI_CRG_RST3_READ_IP_RST_XRCP_TPC_N_SHIFT                                 15
#define PERI_CRG_RST3_READ_IP_RST_XRCP_TPC_N_MASK                                  0x00008000
#define PERI_CRG_RST3_READ_IP_RST_XRCP_N_SHIFT                                     16
#define PERI_CRG_RST3_READ_IP_RST_XRCP_N_MASK                                      0x00010000
#define PERI_CRG_RST3_READ_IP_RST_DCC_N_SHIFT                                      17
#define PERI_CRG_RST3_READ_IP_RST_DCC_N_MASK                                       0x00020000
#define PERI_CRG_RST3_READ_IP_RST_DMA_BUS_N_SHIFT                                  18
#define PERI_CRG_RST3_READ_IP_RST_DMA_BUS_N_MASK                                   0x00040000
#define PERI_CRG_CLKDIV10                          0x1200
#define PERI_CRG_CLKDIV10_DIV_CLK_SPI2_SHIFT                                       0
#define PERI_CRG_CLKDIV10_DIV_CLK_SPI2_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV10_DIV_CLK_BBIP_SHIFT                                       6
#define PERI_CRG_CLKDIV10_DIV_CLK_BBIP_MASK                                        0x00000fc0
#define PERI_CRG_CLKDIV10_SC_GT_CLK_SPI2_SHIFT                                     12
#define PERI_CRG_CLKDIV10_SC_GT_CLK_SPI2_MASK                                      0x00001000
#define PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_PPLL1_SHIFT                               13
#define PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_PPLL1_MASK                                0x00002000
#define PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_LPPLL_SHIFT                               14
#define PERI_CRG_CLKDIV10_SC_GT_CLK_BBIP_LPPLL_MASK                                0x00004000
#define PERI_CRG_CLKDIV11                          0x1204
#define PERI_CRG_CLKDIV11_DIV_CLK_SPI3_SHIFT                                       6
#define PERI_CRG_CLKDIV11_DIV_CLK_SPI3_MASK                                        0x00000fc0
#define PERI_CRG_CLKDIV11_SC_GT_CLK_SPI3_SHIFT                                     13
#define PERI_CRG_CLKDIV11_SC_GT_CLK_SPI3_MASK                                      0x00002000
#define PERI_CRG_CLKDIV12                          0x1208
#define PERI_CRG_CLKDIV12_DIV_CLK_SPI4_SHIFT                                       0
#define PERI_CRG_CLKDIV12_DIV_CLK_SPI4_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV12_DIV_CLK_SPI5_SHIFT                                       6
#define PERI_CRG_CLKDIV12_DIV_CLK_SPI5_MASK                                        0x00000fc0
#define PERI_CRG_CLKDIV12_SC_GT_CLK_SPI4_SHIFT                                     12
#define PERI_CRG_CLKDIV12_SC_GT_CLK_SPI4_MASK                                      0x00001000
#define PERI_CRG_CLKDIV12_SC_GT_CLK_SPI5_SHIFT                                     13
#define PERI_CRG_CLKDIV12_SC_GT_CLK_SPI5_MASK                                      0x00002000
#define PERI_CRG_CLKDIV13                          0x120c
#define PERI_CRG_CLKDIV13_DIV_CLK_SPI6_SHIFT                                       0
#define PERI_CRG_CLKDIV13_DIV_CLK_SPI6_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV13_DIV_CLK_SPI8_SHIFT                                       6
#define PERI_CRG_CLKDIV13_DIV_CLK_SPI8_MASK                                        0x00000fc0
#define PERI_CRG_CLKDIV13_SC_GT_CLK_SPI6_SHIFT                                     12
#define PERI_CRG_CLKDIV13_SC_GT_CLK_SPI6_MASK                                      0x00001000
#define PERI_CRG_CLKDIV13_SC_GT_CLK_SPI8_SHIFT                                     13
#define PERI_CRG_CLKDIV13_SC_GT_CLK_SPI8_MASK                                      0x00002000
#define PERI_CRG_CLKDIV46                          0x1220
#define PERI_CRG_CLKDIV46_DIV_CLK_I2S17_GPLL_SHIFT                                 0
#define PERI_CRG_CLKDIV46_DIV_CLK_I2S17_GPLL_MASK                                  0x0000003f
#define PERI_CRG_CLKDIV46_DIV_CLK_I2S16_GPLL_SHIFT                                 6
#define PERI_CRG_CLKDIV46_DIV_CLK_I2S16_GPLL_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV46_SC_GT_CLK_I2S17_GPLL_SHIFT                               12
#define PERI_CRG_CLKDIV46_SC_GT_CLK_I2S17_GPLL_MASK                                0x00001000
#define PERI_CRG_CLKDIV46_SC_GT_CLK_I2S16_GPLL_SHIFT                               13
#define PERI_CRG_CLKDIV46_SC_GT_CLK_I2S16_GPLL_MASK                                0x00002000
#define PERI_CRG_PERISTAT46                        0x1224
#define PERI_CRG_PERISTAT46_DIV_DONE_CLK_I2S17_GPLL_DIV_SHIFT                      0
#define PERI_CRG_PERISTAT46_DIV_DONE_CLK_I2S17_GPLL_DIV_MASK                       0x00000001
#define PERI_CRG_PERISTAT46_DIV_DONE_CLK_I2S16_GPLL_DIV_SHIFT                      1
#define PERI_CRG_PERISTAT46_DIV_DONE_CLK_I2S16_GPLL_DIV_MASK                       0x00000002
#define PERI_CRG_CLKDIV47                          0x1230
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S16_INV_SHIFT                                  0
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S16_INV_MASK                                   0x00000001
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S16_SHIFT                                      1
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S16_MASK                                       0x00000002
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S17_INV_SHIFT                                  2
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S17_INV_MASK                                   0x00000004
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S17_SHIFT                                      3
#define PERI_CRG_CLKDIV47_SEL_CLK_I2S17_MASK                                       0x00000008
#define PERI_CRG_CLKDIV47_SEL_CLK_BBIP_SHIFT                                       4
#define PERI_CRG_CLKDIV47_SEL_CLK_BBIP_MASK                                        0x00000010
#define PERI_CRG_CLKGT14_SET                       0x19e0
#define PERI_CRG_CLKGT14_SET_GT_CLK_PPLL0_LOGIC_SHIFT                              0
#define PERI_CRG_CLKGT14_SET_GT_CLK_PPLL1_LOGIC_SHIFT                              1
#define PERI_CRG_CLKGT14_SET_GT_CLK_PPLL2_LOGIC_SHIFT                              2
#define PERI_CRG_CLKGT14_SET_GT_CLK_PPLL3_LOGIC_SHIFT                              3
#define PERI_CRG_CLKGT14_SET_GT_CLK_GPLL_LOGIC_SHIFT                               4
#define PERI_CRG_CLKGT14_SET_GT_CLK_DDRPPLL0_LOGIC_SHIFT                           5
#define PERI_CRG_CLKGT14_SET_GT_CLK_DDRPPLL1_LOGIC_SHIFT                           6
#define PERI_CRG_CLKGT14_SET_GT_CLK_SYSBUS_BBIP_SHIFT                              7
#define PERI_CRG_CLKGT14_SET_GT_CLK_CFGBUS_BBIP_SHIFT                              8
#define PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_PROCM_SHIFT                               9
#define PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_REF_SHIFT                                 10
#define PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_ORIGIN_SHIFT                              16
#define PERI_CRG_CLKGT14_SET_GT_CLK_BBIP_SHIFT                                     18
#define PERI_CRG_CLKGT14_SET_GT_CLK_UHA_CFG_SHIFT                                  20
#define PERI_CRG_CLKGT14_SET_GT_CLK_UHA_REF_SHIFT                                  21
#define PERI_CRG_CLKGT14_SET_GT_CLK_UHA_APB_SHIFT                                  22
#define PERI_CRG_CLKGT14_SET_GT_CLK_UHA_REF_PERI_SHIFT                             25
#define PERI_CRG_CLKGT14_SET_GT_CLK_SLC_SCANDUMP_SHIFT                             26
#define PERI_CRG_CLKGT14_SET_GT_CLK_SLC_ELA_SHIFT                                  27
#define PERI_CRG_CLKGT14_CLR                       0x19e4
#define PERI_CRG_CLKGT14_CLR_GT_CLK_PPLL0_LOGIC_SHIFT                              0
#define PERI_CRG_CLKGT14_CLR_GT_CLK_PPLL1_LOGIC_SHIFT                              1
#define PERI_CRG_CLKGT14_CLR_GT_CLK_PPLL2_LOGIC_SHIFT                              2
#define PERI_CRG_CLKGT14_CLR_GT_CLK_PPLL3_LOGIC_SHIFT                              3
#define PERI_CRG_CLKGT14_CLR_GT_CLK_GPLL_LOGIC_SHIFT                               4
#define PERI_CRG_CLKGT14_CLR_GT_CLK_DDRPPLL0_LOGIC_SHIFT                           5
#define PERI_CRG_CLKGT14_CLR_GT_CLK_DDRPPLL1_LOGIC_SHIFT                           6
#define PERI_CRG_CLKGT14_CLR_GT_CLK_SYSBUS_BBIP_SHIFT                              7
#define PERI_CRG_CLKGT14_CLR_GT_CLK_CFGBUS_BBIP_SHIFT                              8
#define PERI_CRG_CLKGT14_CLR_GT_CLK_BBIP_PROCM_SHIFT                               9
#define PERI_CRG_CLKGT14_CLR_GT_CLK_BBIP_REF_SHIFT                                 10
#define PERI_CRG_CLKGT14_CLR_GT_CLK_BBIP_ORIGIN_SHIFT                              16
#define PERI_CRG_CLKGT14_CLR_GT_CLK_BBIP_SHIFT                                     18
#define PERI_CRG_CLKGT14_CLR_GT_CLK_UHA_CFG_SHIFT                                  20
#define PERI_CRG_CLKGT14_CLR_GT_CLK_UHA_REF_SHIFT                                  21
#define PERI_CRG_CLKGT14_CLR_GT_CLK_UHA_APB_SHIFT                                  22
#define PERI_CRG_CLKGT14_CLR_GT_CLK_UHA_REF_PERI_SHIFT                             25
#define PERI_CRG_CLKGT14_CLR_GT_CLK_SLC_SCANDUMP_SHIFT                             26
#define PERI_CRG_CLKGT14_CLR_GT_CLK_SLC_ELA_SHIFT                                  27
#define PERI_CRG_CLKGT14_READ                      0x19e8
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL0_LOGIC_SHIFT                             0
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL0_LOGIC_MASK                              0x00000001
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL1_LOGIC_SHIFT                             1
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL1_LOGIC_MASK                              0x00000002
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL2_LOGIC_SHIFT                             2
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL2_LOGIC_MASK                              0x00000004
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL3_LOGIC_SHIFT                             3
#define PERI_CRG_CLKGT14_READ_GT_CLK_PPLL3_LOGIC_MASK                              0x00000008
#define PERI_CRG_CLKGT14_READ_GT_CLK_GPLL_LOGIC_SHIFT                              4
#define PERI_CRG_CLKGT14_READ_GT_CLK_GPLL_LOGIC_MASK                               0x00000010
#define PERI_CRG_CLKGT14_READ_GT_CLK_DDRPPLL0_LOGIC_SHIFT                          5
#define PERI_CRG_CLKGT14_READ_GT_CLK_DDRPPLL0_LOGIC_MASK                           0x00000020
#define PERI_CRG_CLKGT14_READ_GT_CLK_DDRPPLL1_LOGIC_SHIFT                          6
#define PERI_CRG_CLKGT14_READ_GT_CLK_DDRPPLL1_LOGIC_MASK                           0x00000040
#define PERI_CRG_CLKGT14_READ_GT_CLK_SYSBUS_BBIP_SHIFT                             7
#define PERI_CRG_CLKGT14_READ_GT_CLK_SYSBUS_BBIP_MASK                              0x00000080
#define PERI_CRG_CLKGT14_READ_GT_CLK_CFGBUS_BBIP_SHIFT                             8
#define PERI_CRG_CLKGT14_READ_GT_CLK_CFGBUS_BBIP_MASK                              0x00000100
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_PROCM_SHIFT                              9
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_PROCM_MASK                               0x00000200
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_REF_SHIFT                                10
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_REF_MASK                                 0x00000400
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_ORIGIN_SHIFT                             16
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_ORIGIN_MASK                              0x00010000
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_SHIFT                                    18
#define PERI_CRG_CLKGT14_READ_GT_CLK_BBIP_MASK                                     0x00040000
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_CFG_SHIFT                                 20
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_CFG_MASK                                  0x00100000
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_REF_SHIFT                                 21
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_REF_MASK                                  0x00200000
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_APB_SHIFT                                 22
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_APB_MASK                                  0x00400000
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_REF_PERI_SHIFT                            25
#define PERI_CRG_CLKGT14_READ_GT_CLK_UHA_REF_PERI_MASK                             0x02000000
#define PERI_CRG_CLKGT14_READ_GT_CLK_SLC_SCANDUMP_SHIFT                            26
#define PERI_CRG_CLKGT14_READ_GT_CLK_SLC_SCANDUMP_MASK                             0x04000000
#define PERI_CRG_CLKGT14_READ_GT_CLK_SLC_ELA_SHIFT                                 27
#define PERI_CRG_CLKGT14_READ_GT_CLK_SLC_ELA_MASK                                  0x08000000
#define PERI_CRG_CLKST14                           0x19ec
#define PERI_CRG_CLKST14_ST_CLK_PPLL0_LOGIC_SHIFT                                  0
#define PERI_CRG_CLKST14_ST_CLK_PPLL0_LOGIC_MASK                                   0x00000001
#define PERI_CRG_CLKST14_ST_CLK_PPLL1_LOGIC_SHIFT                                  1
#define PERI_CRG_CLKST14_ST_CLK_PPLL1_LOGIC_MASK                                   0x00000002
#define PERI_CRG_CLKST14_ST_CLK_PPLL2_LOGIC_SHIFT                                  2
#define PERI_CRG_CLKST14_ST_CLK_PPLL2_LOGIC_MASK                                   0x00000004
#define PERI_CRG_CLKST14_ST_CLK_PPLL3_LOGIC_SHIFT                                  3
#define PERI_CRG_CLKST14_ST_CLK_PPLL3_LOGIC_MASK                                   0x00000008
#define PERI_CRG_CLKST14_ST_CLK_GPLL_LOGIC_SHIFT                                   4
#define PERI_CRG_CLKST14_ST_CLK_GPLL_LOGIC_MASK                                    0x00000010
#define PERI_CRG_CLKST14_ST_CLK_DDRPPLL0_LOGIC_SHIFT                               5
#define PERI_CRG_CLKST14_ST_CLK_DDRPPLL0_LOGIC_MASK                                0x00000020
#define PERI_CRG_CLKST14_ST_CLK_DDRPPLL1_LOGIC_SHIFT                               6
#define PERI_CRG_CLKST14_ST_CLK_DDRPPLL1_LOGIC_MASK                                0x00000040
#define PERI_CRG_CLKST14_ST_CLK_SYSBUS_BBIP_SHIFT                                  7
#define PERI_CRG_CLKST14_ST_CLK_SYSBUS_BBIP_MASK                                   0x00000080
#define PERI_CRG_CLKST14_ST_CLK_CFGBUS_BBIP_SHIFT                                  8
#define PERI_CRG_CLKST14_ST_CLK_CFGBUS_BBIP_MASK                                   0x00000100
#define PERI_CRG_CLKST14_ST_CLK_BBIP_PROCM_SHIFT                                   9
#define PERI_CRG_CLKST14_ST_CLK_BBIP_PROCM_MASK                                    0x00000200
#define PERI_CRG_CLKST14_ST_CLK_BBIP_REF_SHIFT                                     10
#define PERI_CRG_CLKST14_ST_CLK_BBIP_REF_MASK                                      0x00000400
#define PERI_CRG_CLKST14_ST_CLK_UHA_CFG_SLCR_SHIFT                                 13
#define PERI_CRG_CLKST14_ST_CLK_UHA_CFG_SLCR_MASK                                  0x00002000
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_SLCR_SHIFT                                 14
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_SLCR_MASK                                  0x00004000
#define PERI_CRG_CLKST14_ST_CLK_UHA_APB_SLCR_SHIFT                                 15
#define PERI_CRG_CLKST14_ST_CLK_UHA_APB_SLCR_MASK                                  0x00008000
#define PERI_CRG_CLKST14_ST_CLK_BBIP_ORIGIN_SHIFT                                  16
#define PERI_CRG_CLKST14_ST_CLK_BBIP_ORIGIN_MASK                                   0x00010000
#define PERI_CRG_CLKST14_ST_CLK_BBIP_SHIFT                                         18
#define PERI_CRG_CLKST14_ST_CLK_BBIP_MASK                                          0x00040000
#define PERI_CRG_CLKST14_ST_CLK_UHA_CFG_SLCL_SHIFT                                 20
#define PERI_CRG_CLKST14_ST_CLK_UHA_CFG_SLCL_MASK                                  0x00100000
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_SLCL_SHIFT                                 21
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_SLCL_MASK                                  0x00200000
#define PERI_CRG_CLKST14_ST_CLK_UHA_APB_SLCL_SHIFT                                 22
#define PERI_CRG_CLKST14_ST_CLK_UHA_APB_SLCL_MASK                                  0x00400000
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_PERI_SHIFT                                 25
#define PERI_CRG_CLKST14_ST_CLK_UHA_REF_PERI_MASK                                  0x02000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_01_SHIFT                              26
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_01_MASK                               0x04000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_ELA_01_SHIFT                                   27
#define PERI_CRG_CLKST14_ST_CLK_SLC_ELA_01_MASK                                    0x08000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_SHIFT_01_SHIFT                        28
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_SHIFT_01_MASK                         0x10000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_23_SHIFT                              29
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_23_MASK                               0x20000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_ELA_23_SHIFT                                   30
#define PERI_CRG_CLKST14_ST_CLK_SLC_ELA_23_MASK                                    0x40000000
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_SHIFT_23_SHIFT                        31
#define PERI_CRG_CLKST14_ST_CLK_SLC_SCANDUMP_SHIFT_23_MASK                         0x80000000
#define PERI_CRG_CLKGT6_SET                        0x2000
#define PERI_CRG_CLKGT6_SET_GT_CLK_PERI_TIMER4_SHIFT                               1
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PERI_TIMER_S_SHIFT                             2
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PCTRL_SHIFT                                    3
#define PERI_CRG_CLKGT6_SET_GT_PCLK_SPI0_SHIFT                                     4
#define PERI_CRG_CLKGT6_SET_GT_CLK_SPI0_SHIFT                                      5
#define PERI_CRG_CLKGT6_SET_GT_PCLK_SPI1_DMA_SHIFT                                 6
#define PERI_CRG_CLKGT6_SET_GT_CLK_SPI1_DMA_SHIFT                                  7
#define PERI_CRG_CLKGT6_SET_GT_ACLK_SPI1_DMA_SHIFT                                 8
#define PERI_CRG_CLKGT6_SET_GT_PCLK_SPI7_SHIFT                                     9
#define PERI_CRG_CLKGT6_SET_GT_PCLK_QSPI9_SHIFT                                    10
#define PERI_CRG_CLKGT6_SET_GT_CLK_SPI7_SHIFT                                      11
#define PERI_CRG_CLKGT6_SET_GT_CLK_QSPI9_SHIFT                                     12
#define PERI_CRG_CLKGT6_SET_GT_PCLK_I2C10_SHIFT                                    14
#define PERI_CRG_CLKGT6_SET_GT_CLK_I2C10_SHIFT                                     15
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PERIL_IOCP_SHIFT                               16
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PERIR_IOCP_SHIFT                               17
#define PERI_CRG_CLKGT6_SET_GT_CLK_CSI_IOCP_SHIFT                                  18
#define PERI_CRG_CLKGT6_SET_GT_CLK_CSI_GPIODB_SHIFT                                19
#define PERI_CRG_CLKGT6_SET_GT_CLK_HSS2_GPIO0_DB_SHIFT                             21
#define PERI_CRG_CLKGT6_SET_GT_CLK_HSS2_GPIO1_DB_SHIFT                             22
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PERIR_GPIO_SHIFT                               23
#define PERI_CRG_CLKGT6_SET_GT_PCLK_PERIL_GPIO_SHIFT                               24
#define PERI_CRG_CLKGT6_SET_GT_CLK_PERIR_GPIODB_SHIFT                              25
#define PERI_CRG_CLKGT6_SET_GT_CLK_PERIL_GPIODB_SHIFT                              26
#define PERI_CRG_CLKGT6_SET_GT_PCLK_I3C1_SHIFT                                     27
#define PERI_CRG_CLKGT6_SET_GT_CLK_I3C1_SHIFT                                      28
#define PERI_CRG_CLKGT6_SET_GT_CLK_CFGBUS_XRDC_SHIFT                               29
#define PERI_CRG_CLKGT6_SET_GT_CLK_SYSBUS_XRDC_SHIFT                               30
#define PERI_CRG_CLKGT6_CLR                        0x2004
#define PERI_CRG_CLKGT6_CLR_GT_CLK_PERI_TIMER4_SHIFT                               1
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PERI_TIMER_S_SHIFT                             2
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PCTRL_SHIFT                                    3
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_SPI0_SHIFT                                     4
#define PERI_CRG_CLKGT6_CLR_GT_CLK_SPI0_SHIFT                                      5
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_SPI1_DMA_SHIFT                                 6
#define PERI_CRG_CLKGT6_CLR_GT_CLK_SPI1_DMA_SHIFT                                  7
#define PERI_CRG_CLKGT6_CLR_GT_ACLK_SPI1_DMA_SHIFT                                 8
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_SPI7_SHIFT                                     9
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_QSPI9_SHIFT                                    10
#define PERI_CRG_CLKGT6_CLR_GT_CLK_SPI7_SHIFT                                      11
#define PERI_CRG_CLKGT6_CLR_GT_CLK_QSPI9_SHIFT                                     12
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_I2C10_SHIFT                                    14
#define PERI_CRG_CLKGT6_CLR_GT_CLK_I2C10_SHIFT                                     15
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PERIL_IOCP_SHIFT                               16
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PERIR_IOCP_SHIFT                               17
#define PERI_CRG_CLKGT6_CLR_GT_CLK_CSI_IOCP_SHIFT                                  18
#define PERI_CRG_CLKGT6_CLR_GT_CLK_CSI_GPIODB_SHIFT                                19
#define PERI_CRG_CLKGT6_CLR_GT_CLK_HSS2_GPIO0_DB_SHIFT                             21
#define PERI_CRG_CLKGT6_CLR_GT_CLK_HSS2_GPIO1_DB_SHIFT                             22
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PERIR_GPIO_SHIFT                               23
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_PERIL_GPIO_SHIFT                               24
#define PERI_CRG_CLKGT6_CLR_GT_CLK_PERIR_GPIODB_SHIFT                              25
#define PERI_CRG_CLKGT6_CLR_GT_CLK_PERIL_GPIODB_SHIFT                              26
#define PERI_CRG_CLKGT6_CLR_GT_PCLK_I3C1_SHIFT                                     27
#define PERI_CRG_CLKGT6_CLR_GT_CLK_I3C1_SHIFT                                      28
#define PERI_CRG_CLKGT6_CLR_GT_CLK_CFGBUS_XRDC_SHIFT                               29
#define PERI_CRG_CLKGT6_CLR_GT_CLK_SYSBUS_XRDC_SHIFT                               30
#define PERI_CRG_CLKGT6_READ                       0x2008
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERI_TIMER4_SHIFT                              1
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERI_TIMER4_MASK                               0x00000002
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERI_TIMER_S_SHIFT                            2
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERI_TIMER_S_MASK                             0x00000004
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PCTRL_SHIFT                                   3
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PCTRL_MASK                                    0x00000008
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI0_SHIFT                                    4
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI0_MASK                                     0x00000010
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI0_SHIFT                                     5
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI0_MASK                                      0x00000020
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI1_DMA_SHIFT                                6
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI1_DMA_MASK                                 0x00000040
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI1_DMA_SHIFT                                 7
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI1_DMA_MASK                                  0x00000080
#define PERI_CRG_CLKGT6_READ_GT_ACLK_SPI1_DMA_SHIFT                                8
#define PERI_CRG_CLKGT6_READ_GT_ACLK_SPI1_DMA_MASK                                 0x00000100
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI7_SHIFT                                    9
#define PERI_CRG_CLKGT6_READ_GT_PCLK_SPI7_MASK                                     0x00000200
#define PERI_CRG_CLKGT6_READ_GT_PCLK_QSPI9_SHIFT                                   10
#define PERI_CRG_CLKGT6_READ_GT_PCLK_QSPI9_MASK                                    0x00000400
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI7_SHIFT                                     11
#define PERI_CRG_CLKGT6_READ_GT_CLK_SPI7_MASK                                      0x00000800
#define PERI_CRG_CLKGT6_READ_GT_CLK_QSPI9_SHIFT                                    12
#define PERI_CRG_CLKGT6_READ_GT_CLK_QSPI9_MASK                                     0x00001000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_I2C10_SHIFT                                   14
#define PERI_CRG_CLKGT6_READ_GT_PCLK_I2C10_MASK                                    0x00004000
#define PERI_CRG_CLKGT6_READ_GT_CLK_I2C10_SHIFT                                    15
#define PERI_CRG_CLKGT6_READ_GT_CLK_I2C10_MASK                                     0x00008000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIL_IOCP_SHIFT                              16
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIL_IOCP_MASK                               0x00010000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIR_IOCP_SHIFT                              17
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIR_IOCP_MASK                               0x00020000
#define PERI_CRG_CLKGT6_READ_GT_CLK_CSI_IOCP_SHIFT                                 18
#define PERI_CRG_CLKGT6_READ_GT_CLK_CSI_IOCP_MASK                                  0x00040000
#define PERI_CRG_CLKGT6_READ_GT_CLK_CSI_GPIODB_SHIFT                               19
#define PERI_CRG_CLKGT6_READ_GT_CLK_CSI_GPIODB_MASK                                0x00080000
#define PERI_CRG_CLKGT6_READ_GT_CLK_HSS2_GPIO0_DB_SHIFT                            21
#define PERI_CRG_CLKGT6_READ_GT_CLK_HSS2_GPIO0_DB_MASK                             0x00200000
#define PERI_CRG_CLKGT6_READ_GT_CLK_HSS2_GPIO1_DB_SHIFT                            22
#define PERI_CRG_CLKGT6_READ_GT_CLK_HSS2_GPIO1_DB_MASK                             0x00400000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIR_GPIO_SHIFT                              23
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIR_GPIO_MASK                               0x00800000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIL_GPIO_SHIFT                              24
#define PERI_CRG_CLKGT6_READ_GT_PCLK_PERIL_GPIO_MASK                               0x01000000
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERIR_GPIODB_SHIFT                             25
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERIR_GPIODB_MASK                              0x02000000
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERIL_GPIODB_SHIFT                             26
#define PERI_CRG_CLKGT6_READ_GT_CLK_PERIL_GPIODB_MASK                              0x04000000
#define PERI_CRG_CLKGT6_READ_GT_PCLK_I3C1_SHIFT                                    27
#define PERI_CRG_CLKGT6_READ_GT_PCLK_I3C1_MASK                                     0x08000000
#define PERI_CRG_CLKGT6_READ_GT_CLK_I3C1_SHIFT                                     28
#define PERI_CRG_CLKGT6_READ_GT_CLK_I3C1_MASK                                      0x10000000
#define PERI_CRG_CLKGT6_READ_GT_CLK_CFGBUS_XRDC_SHIFT                              29
#define PERI_CRG_CLKGT6_READ_GT_CLK_CFGBUS_XRDC_MASK                               0x20000000
#define PERI_CRG_CLKGT6_READ_GT_CLK_SYSBUS_XRDC_SHIFT                              30
#define PERI_CRG_CLKGT6_READ_GT_CLK_SYSBUS_XRDC_MASK                               0x40000000
#define PERI_CRG_CLKST6                            0x200c
#define PERI_CRG_CLKST6_ST_CLK_PERI_TIMER4_SHIFT                                   1
#define PERI_CRG_CLKST6_ST_CLK_PERI_TIMER4_MASK                                    0x00000002
#define PERI_CRG_CLKST6_ST_PCLK_PERI_TIMER_S_SHIFT                                 2
#define PERI_CRG_CLKST6_ST_PCLK_PERI_TIMER_S_MASK                                  0x00000004
#define PERI_CRG_CLKST6_ST_PCLK_PCTRL_SHIFT                                        3
#define PERI_CRG_CLKST6_ST_PCLK_PCTRL_MASK                                         0x00000008
#define PERI_CRG_CLKST6_ST_PCLK_SPI0_SHIFT                                         4
#define PERI_CRG_CLKST6_ST_PCLK_SPI0_MASK                                          0x00000010
#define PERI_CRG_CLKST6_ST_CLK_SPI0_SHIFT                                          5
#define PERI_CRG_CLKST6_ST_CLK_SPI0_MASK                                           0x00000020
#define PERI_CRG_CLKST6_ST_PCLK_SPI1_DMA_SHIFT                                     6
#define PERI_CRG_CLKST6_ST_PCLK_SPI1_DMA_MASK                                      0x00000040
#define PERI_CRG_CLKST6_ST_CLK_SPI1_DMA_SHIFT                                      7
#define PERI_CRG_CLKST6_ST_CLK_SPI1_DMA_MASK                                       0x00000080
#define PERI_CRG_CLKST6_ST_ACLK_SPI1_DMA_SHIFT                                     8
#define PERI_CRG_CLKST6_ST_ACLK_SPI1_DMA_MASK                                      0x00000100
#define PERI_CRG_CLKST6_ST_PCLK_SPI7_SHIFT                                         9
#define PERI_CRG_CLKST6_ST_PCLK_SPI7_MASK                                          0x00000200
#define PERI_CRG_CLKST6_ST_PCLK_QSPI9_SHIFT                                        10
#define PERI_CRG_CLKST6_ST_PCLK_QSPI9_MASK                                         0x00000400
#define PERI_CRG_CLKST6_ST_CLK_SPI7_SHIFT                                          11
#define PERI_CRG_CLKST6_ST_CLK_SPI7_MASK                                           0x00000800
#define PERI_CRG_CLKST6_ST_CLK_QSPI9_SHIFT                                         12
#define PERI_CRG_CLKST6_ST_CLK_QSPI9_MASK                                          0x00001000
#define PERI_CRG_CLKST6_ST_PCLK_I2C10_SHIFT                                        14
#define PERI_CRG_CLKST6_ST_PCLK_I2C10_MASK                                         0x00004000
#define PERI_CRG_CLKST6_ST_CLK_I2C10_SHIFT                                         15
#define PERI_CRG_CLKST6_ST_CLK_I2C10_MASK                                          0x00008000
#define PERI_CRG_CLKST6_ST_PCLK_PERIL_IOCP_SHIFT                                   16
#define PERI_CRG_CLKST6_ST_PCLK_PERIL_IOCP_MASK                                    0x00010000
#define PERI_CRG_CLKST6_ST_PCLK_PERIR_IOCP_SHIFT                                   17
#define PERI_CRG_CLKST6_ST_PCLK_PERIR_IOCP_MASK                                    0x00020000
#define PERI_CRG_CLKST6_ST_CLK_CSI_IOCP_SHIFT                                      18
#define PERI_CRG_CLKST6_ST_CLK_CSI_IOCP_MASK                                       0x00040000
#define PERI_CRG_CLKST6_ST_CLK_CSI_GPIODB_SHIFT                                    19
#define PERI_CRG_CLKST6_ST_CLK_CSI_GPIODB_MASK                                     0x00080000
#define PERI_CRG_CLKST6_ST_CLK_HSS2_GPIO0_DB_SHIFT                                 21
#define PERI_CRG_CLKST6_ST_CLK_HSS2_GPIO0_DB_MASK                                  0x00200000
#define PERI_CRG_CLKST6_ST_CLK_HSS2_GPIO1_DB_SHIFT                                 22
#define PERI_CRG_CLKST6_ST_CLK_HSS2_GPIO1_DB_MASK                                  0x00400000
#define PERI_CRG_CLKST6_ST_PCLK_PERIR_GPIO_SHIFT                                   23
#define PERI_CRG_CLKST6_ST_PCLK_PERIR_GPIO_MASK                                    0x00800000
#define PERI_CRG_CLKST6_ST_PCLK_PERIL_GPIO_SHIFT                                   24
#define PERI_CRG_CLKST6_ST_PCLK_PERIL_GPIO_MASK                                    0x01000000
#define PERI_CRG_CLKST6_ST_CLK_PERIR_GPIODB_SHIFT                                  25
#define PERI_CRG_CLKST6_ST_CLK_PERIR_GPIODB_MASK                                   0x02000000
#define PERI_CRG_CLKST6_ST_CLK_PERIL_GPIODB_SHIFT                                  26
#define PERI_CRG_CLKST6_ST_CLK_PERIL_GPIODB_MASK                                   0x04000000
#define PERI_CRG_CLKST6_ST_PCLK_I3C1_SHIFT                                         27
#define PERI_CRG_CLKST6_ST_PCLK_I3C1_MASK                                          0x08000000
#define PERI_CRG_CLKST6_ST_CLK_I3C1_SHIFT                                          28
#define PERI_CRG_CLKST6_ST_CLK_I3C1_MASK                                           0x10000000
#define PERI_CRG_CLKST6_ST_CLK_CFGBUS_XRDC_SHIFT                                   29
#define PERI_CRG_CLKST6_ST_CLK_CFGBUS_XRDC_MASK                                    0x20000000
#define PERI_CRG_CLKST6_ST_CLK_SYSBUS_XRDC_SHIFT                                   30
#define PERI_CRG_CLKST6_ST_CLK_SYSBUS_XRDC_MASK                                    0x40000000
#define PERI_CRG_RST4_SET                          0x2100
#define PERI_CRG_RST4_SET_IP_RST_XRCC_SCECOMM_N_SHIFT                              0
#define PERI_CRG_RST4_SET_IP_RST_PERI_TIMER4_N_SHIFT                               1
#define PERI_CRG_RST4_SET_IP_PRST_PERI_TIMER_S_N_SHIFT                             2
#define PERI_CRG_RST4_SET_IP_PRST_PCTRL_N_SHIFT                                    3
#define PERI_CRG_RST4_SET_IP_RST_SPI0_N_SHIFT                                      4
#define PERI_CRG_RST4_SET_IP_RST_SPI1_DMA_N_SHIFT                                  5
#define PERI_CRG_RST4_SET_IP_RST_SPI7_N_SHIFT                                      6
#define PERI_CRG_RST4_SET_IP_RST_QSPI9_N_SHIFT                                     7
#define PERI_CRG_RST4_SET_IP_PRST_I2C10_N_SHIFT                                    8
#define PERI_CRG_RST4_SET_IP_RST_I2C10_N_SHIFT                                     9
#define PERI_CRG_RST4_SET_IP_PRST_PERIL_IOCP_N_SHIFT                               10
#define PERI_CRG_RST4_SET_IP_PRST_PERIR_IOCP_N_SHIFT                               11
#define PERI_CRG_RST4_SET_IP_RST_CSI_IOCP_N_SHIFT                                  12
#define PERI_CRG_RST4_SET_IP_RST_CSI_IOCP_CRG_N_SHIFT                              13
#define PERI_CRG_RST4_SET_IP_RST_HSS2_IOCP_CRG_N_SHIFT                             14
#define PERI_CRG_RST4_SET_IP_PRST_HSS2_IOPAD0_N_SHIFT                              15
#define PERI_CRG_RST4_SET_IP_PRST_HSS2_IOPAD1_N_SHIFT                              16
#define PERI_CRG_RST4_SET_IP_RST_HSS2_GPIO0_DB_N_SHIFT                             17
#define PERI_CRG_RST4_SET_IP_RST_HSS2_GPIO1_DB_N_SHIFT                             18
#define PERI_CRG_RST4_SET_IP_PRST_PERIR_GPIO_N_SHIFT                               19
#define PERI_CRG_RST4_SET_IP_PRST_PERIL_GPIO_N_SHIFT                               20
#define PERI_CRG_RST4_SET_IP_RST_PERIR_GPIODB_N_SHIFT                              21
#define PERI_CRG_RST4_SET_IP_RST_PERIL_GPIODB_N_SHIFT                              22
#define PERI_CRG_RST4_SET_IP_RST_CSI_GPIODB_N_SHIFT                                23
#define PERI_CRG_RST4_SET_IP_RST_I3C1_N_SHIFT                                      24
#define PERI_CRG_RST4_CLR                          0x2104
#define PERI_CRG_RST4_CLR_IP_RST_XRCC_SCECOMM_N_SHIFT                              0
#define PERI_CRG_RST4_CLR_IP_RST_PERI_TIMER4_N_SHIFT                               1
#define PERI_CRG_RST4_CLR_IP_PRST_PERI_TIMER_S_N_SHIFT                             2
#define PERI_CRG_RST4_CLR_IP_PRST_PCTRL_N_SHIFT                                    3
#define PERI_CRG_RST4_CLR_IP_RST_SPI0_N_SHIFT                                      4
#define PERI_CRG_RST4_CLR_IP_RST_SPI1_DMA_N_SHIFT                                  5
#define PERI_CRG_RST4_CLR_IP_RST_SPI7_N_SHIFT                                      6
#define PERI_CRG_RST4_CLR_IP_RST_QSPI9_N_SHIFT                                     7
#define PERI_CRG_RST4_CLR_IP_PRST_I2C10_N_SHIFT                                    8
#define PERI_CRG_RST4_CLR_IP_RST_I2C10_N_SHIFT                                     9
#define PERI_CRG_RST4_CLR_IP_PRST_PERIL_IOCP_N_SHIFT                               10
#define PERI_CRG_RST4_CLR_IP_PRST_PERIR_IOCP_N_SHIFT                               11
#define PERI_CRG_RST4_CLR_IP_RST_CSI_IOCP_N_SHIFT                                  12
#define PERI_CRG_RST4_CLR_IP_RST_CSI_IOCP_CRG_N_SHIFT                              13
#define PERI_CRG_RST4_CLR_IP_RST_HSS2_IOCP_CRG_N_SHIFT                             14
#define PERI_CRG_RST4_CLR_IP_PRST_HSS2_IOPAD0_N_SHIFT                              15
#define PERI_CRG_RST4_CLR_IP_PRST_HSS2_IOPAD1_N_SHIFT                              16
#define PERI_CRG_RST4_CLR_IP_RST_HSS2_GPIO0_DB_N_SHIFT                             17
#define PERI_CRG_RST4_CLR_IP_RST_HSS2_GPIO1_DB_N_SHIFT                             18
#define PERI_CRG_RST4_CLR_IP_PRST_PERIR_GPIO_N_SHIFT                               19
#define PERI_CRG_RST4_CLR_IP_PRST_PERIL_GPIO_N_SHIFT                               20
#define PERI_CRG_RST4_CLR_IP_RST_PERIR_GPIODB_N_SHIFT                              21
#define PERI_CRG_RST4_CLR_IP_RST_PERIL_GPIODB_N_SHIFT                              22
#define PERI_CRG_RST4_CLR_IP_RST_CSI_GPIODB_N_SHIFT                                23
#define PERI_CRG_RST4_CLR_IP_RST_I3C1_N_SHIFT                                      24
#define PERI_CRG_RST4_READ                         0x2108
#define PERI_CRG_RST4_READ_IP_RST_XRCC_SCECOMM_N_SHIFT                             0
#define PERI_CRG_RST4_READ_IP_RST_XRCC_SCECOMM_N_MASK                              0x00000001
#define PERI_CRG_RST4_READ_IP_RST_PERI_TIMER4_N_SHIFT                              1
#define PERI_CRG_RST4_READ_IP_RST_PERI_TIMER4_N_MASK                               0x00000002
#define PERI_CRG_RST4_READ_IP_PRST_PERI_TIMER_S_N_SHIFT                            2
#define PERI_CRG_RST4_READ_IP_PRST_PERI_TIMER_S_N_MASK                             0x00000004
#define PERI_CRG_RST4_READ_IP_PRST_PCTRL_N_SHIFT                                   3
#define PERI_CRG_RST4_READ_IP_PRST_PCTRL_N_MASK                                    0x00000008
#define PERI_CRG_RST4_READ_IP_RST_SPI0_N_SHIFT                                     4
#define PERI_CRG_RST4_READ_IP_RST_SPI0_N_MASK                                      0x00000010
#define PERI_CRG_RST4_READ_IP_RST_SPI1_DMA_N_SHIFT                                 5
#define PERI_CRG_RST4_READ_IP_RST_SPI1_DMA_N_MASK                                  0x00000020
#define PERI_CRG_RST4_READ_IP_RST_SPI7_N_SHIFT                                     6
#define PERI_CRG_RST4_READ_IP_RST_SPI7_N_MASK                                      0x00000040
#define PERI_CRG_RST4_READ_IP_RST_QSPI9_N_SHIFT                                    7
#define PERI_CRG_RST4_READ_IP_RST_QSPI9_N_MASK                                     0x00000080
#define PERI_CRG_RST4_READ_IP_PRST_I2C10_N_SHIFT                                   8
#define PERI_CRG_RST4_READ_IP_PRST_I2C10_N_MASK                                    0x00000100
#define PERI_CRG_RST4_READ_IP_RST_I2C10_N_SHIFT                                    9
#define PERI_CRG_RST4_READ_IP_RST_I2C10_N_MASK                                     0x00000200
#define PERI_CRG_RST4_READ_IP_PRST_PERIL_IOCP_N_SHIFT                              10
#define PERI_CRG_RST4_READ_IP_PRST_PERIL_IOCP_N_MASK                               0x00000400
#define PERI_CRG_RST4_READ_IP_PRST_PERIR_IOCP_N_SHIFT                              11
#define PERI_CRG_RST4_READ_IP_PRST_PERIR_IOCP_N_MASK                               0x00000800
#define PERI_CRG_RST4_READ_IP_RST_CSI_IOCP_N_SHIFT                                 12
#define PERI_CRG_RST4_READ_IP_RST_CSI_IOCP_N_MASK                                  0x00001000
#define PERI_CRG_RST4_READ_IP_RST_CSI_IOCP_CRG_N_SHIFT                             13
#define PERI_CRG_RST4_READ_IP_RST_CSI_IOCP_CRG_N_MASK                              0x00002000
#define PERI_CRG_RST4_READ_IP_RST_HSS2_IOCP_CRG_N_SHIFT                            14
#define PERI_CRG_RST4_READ_IP_RST_HSS2_IOCP_CRG_N_MASK                             0x00004000
#define PERI_CRG_RST4_READ_IP_PRST_HSS2_IOPAD0_N_SHIFT                             15
#define PERI_CRG_RST4_READ_IP_PRST_HSS2_IOPAD0_N_MASK                              0x00008000
#define PERI_CRG_RST4_READ_IP_PRST_HSS2_IOPAD1_N_SHIFT                             16
#define PERI_CRG_RST4_READ_IP_PRST_HSS2_IOPAD1_N_MASK                              0x00010000
#define PERI_CRG_RST4_READ_IP_RST_HSS2_GPIO0_DB_N_SHIFT                            17
#define PERI_CRG_RST4_READ_IP_RST_HSS2_GPIO0_DB_N_MASK                             0x00020000
#define PERI_CRG_RST4_READ_IP_RST_HSS2_GPIO1_DB_N_SHIFT                            18
#define PERI_CRG_RST4_READ_IP_RST_HSS2_GPIO1_DB_N_MASK                             0x00040000
#define PERI_CRG_RST4_READ_IP_PRST_PERIR_GPIO_N_SHIFT                              19
#define PERI_CRG_RST4_READ_IP_PRST_PERIR_GPIO_N_MASK                               0x00080000
#define PERI_CRG_RST4_READ_IP_PRST_PERIL_GPIO_N_SHIFT                              20
#define PERI_CRG_RST4_READ_IP_PRST_PERIL_GPIO_N_MASK                               0x00100000
#define PERI_CRG_RST4_READ_IP_RST_PERIR_GPIODB_N_SHIFT                             21
#define PERI_CRG_RST4_READ_IP_RST_PERIR_GPIODB_N_MASK                              0x00200000
#define PERI_CRG_RST4_READ_IP_RST_PERIL_GPIODB_N_SHIFT                             22
#define PERI_CRG_RST4_READ_IP_RST_PERIL_GPIODB_N_MASK                              0x00400000
#define PERI_CRG_RST4_READ_IP_RST_CSI_GPIODB_N_SHIFT                               23
#define PERI_CRG_RST4_READ_IP_RST_CSI_GPIODB_N_MASK                                0x00800000
#define PERI_CRG_RST4_READ_IP_RST_I3C1_N_SHIFT                                     24
#define PERI_CRG_RST4_READ_IP_RST_I3C1_N_MASK                                      0x01000000
#define PERI_CRG_CLKDIV9                           0x2200
#define PERI_CRG_CLKDIV9_DIV_CLK_SPI0_SHIFT                                        0
#define PERI_CRG_CLKDIV9_DIV_CLK_SPI0_MASK                                         0x0000003f
#define PERI_CRG_CLKDIV9_DIV_CLK_SPI1_DMA_SHIFT                                    6
#define PERI_CRG_CLKDIV9_DIV_CLK_SPI1_DMA_MASK                                     0x00000fc0
#define PERI_CRG_CLKDIV9_SC_GT_CLK_SPI0_SHIFT                                      12
#define PERI_CRG_CLKDIV9_SC_GT_CLK_SPI0_MASK                                       0x00001000
#define PERI_CRG_CLKDIV9_SC_GT_CLK_SPI1_DMA_SHIFT                                  13
#define PERI_CRG_CLKDIV9_SC_GT_CLK_SPI1_DMA_MASK                                   0x00002000
#define PERI_CRG_CLKDIV39                          0x2204
#define PERI_CRG_CLKDIV39_DIV_CLK_SPI7_SHIFT                                       0
#define PERI_CRG_CLKDIV39_DIV_CLK_SPI7_MASK                                        0x0000003f
#define PERI_CRG_CLKDIV39_DIV_CLK_QSPI9_SHIFT                                      6
#define PERI_CRG_CLKDIV39_DIV_CLK_QSPI9_MASK                                       0x00000fc0
#define PERI_CRG_CLKDIV39_SC_GT_CLK_SPI7_SHIFT                                     12
#define PERI_CRG_CLKDIV39_SC_GT_CLK_SPI7_MASK                                      0x00001000
#define PERI_CRG_CLKDIV39_SC_GT_CLK_QSPI9_SHIFT                                    13
#define PERI_CRG_CLKDIV39_SC_GT_CLK_QSPI9_MASK                                     0x00002000
#define PERI_CRG_CLKDIV40                          0x2208
#define PERI_CRG_CLKDIV40_DIV_CLK_HSS2_GPIO_DB_SHIFT                               0
#define PERI_CRG_CLKDIV40_DIV_CLK_HSS2_GPIO_DB_MASK                                0x0000003f
#define PERI_CRG_CLKDIV40_DIV_CLK_PERI_GPIODB_SHIFT                                6
#define PERI_CRG_CLKDIV40_DIV_CLK_PERI_GPIODB_MASK                                 0x00000fc0
#define PERI_CRG_CLKDIV40_SC_GT_CLK_PERI_GPIODB_SHIFT                              13
#define PERI_CRG_CLKDIV40_SC_GT_CLK_PERI_GPIODB_MASK                               0x00002000
#define PERI_CRG_CLKDIV45                          0x220c
#define PERI_CRG_CLKDIV45_DIV_CLK_CSI_GPIODB_SHIFT                                 0
#define PERI_CRG_CLKDIV45_DIV_CLK_CSI_GPIODB_MASK                                  0x0000000f
#define PERI_CRG_CLKDIV3                           0x2300
#define PERI_CRG_CLKDIV3_SEL_CLK_GPIODB_SHIFT                                      0
#define PERI_CRG_CLKDIV3_SEL_CLK_GPIODB_MASK                                       0x00000001
#define PERI_CRG_CLKGT7_SET                        0x3000
#define PERI_CRG_CLKGT7_SET_GT_PCLK_XRCC_ABRG_SHIFT                                0
#define PERI_CRG_CLKGT7_SET_GT_CLK_XRCC_TRNG_SHIFT                                 1
#define PERI_CRG_CLKGT7_SET_GT_CLK_XRCC_WRAPKM_SHIFT                               2
#define PERI_CRG_CLKGT7_SET_GT_CLK_XRCC_TRNG_DIV8_SHIFT                            3
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_MFWSYS1_RS_PERI_SHIFT                    6
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_MFWSYS0_RS_PERI_SHIFT                    7
#define PERI_CRG_CLKGT7_SET_GT_CLK_XRCC_SCESEC_SHIFT                               10
#define PERI_CRG_CLKGT7_SET_GT_CLK_XRCC_SCECOMM_SHIFT                              11
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_BC_USAP3_RS_PERI_SHIFT                   12
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_BC_USAP2_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_BC_USAP1_RS_PERI_SHIFT                   14
#define PERI_CRG_CLKGT7_SET_GT_CLK_CFGBUS_BC_USAP0_RS_PERI_SHIFT                   15
#define PERI_CRG_CLKGT7_CLR                        0x3004
#define PERI_CRG_CLKGT7_CLR_GT_PCLK_XRCC_ABRG_SHIFT                                0
#define PERI_CRG_CLKGT7_CLR_GT_CLK_XRCC_TRNG_SHIFT                                 1
#define PERI_CRG_CLKGT7_CLR_GT_CLK_XRCC_WRAPKM_SHIFT                               2
#define PERI_CRG_CLKGT7_CLR_GT_CLK_XRCC_TRNG_DIV8_SHIFT                            3
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_MFWSYS1_RS_PERI_SHIFT                    6
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_MFWSYS0_RS_PERI_SHIFT                    7
#define PERI_CRG_CLKGT7_CLR_GT_CLK_XRCC_SCESEC_SHIFT                               10
#define PERI_CRG_CLKGT7_CLR_GT_CLK_XRCC_SCECOMM_SHIFT                              11
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_BC_USAP3_RS_PERI_SHIFT                   12
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_BC_USAP2_RS_PERI_SHIFT                   13
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_BC_USAP1_RS_PERI_SHIFT                   14
#define PERI_CRG_CLKGT7_CLR_GT_CLK_CFGBUS_BC_USAP0_RS_PERI_SHIFT                   15
#define PERI_CRG_CLKGT7_READ                       0x3008
#define PERI_CRG_CLKGT7_READ_GT_PCLK_XRCC_ABRG_SHIFT                               0
#define PERI_CRG_CLKGT7_READ_GT_PCLK_XRCC_ABRG_MASK                                0x00000001
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_TRNG_SHIFT                                1
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_TRNG_MASK                                 0x00000002
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_WRAPKM_SHIFT                              2
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_WRAPKM_MASK                               0x00000004
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_TRNG_DIV8_SHIFT                           3
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_TRNG_DIV8_MASK                            0x00000008
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_MFWSYS1_RS_PERI_SHIFT                   6
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_MFWSYS1_RS_PERI_MASK                    0x00000040
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_MFWSYS0_RS_PERI_SHIFT                   7
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_MFWSYS0_RS_PERI_MASK                    0x00000080
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_SCESEC_SHIFT                              10
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_SCESEC_MASK                               0x00000400
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_SCECOMM_SHIFT                             11
#define PERI_CRG_CLKGT7_READ_GT_CLK_XRCC_SCECOMM_MASK                              0x00000800
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP3_RS_PERI_SHIFT                  12
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP3_RS_PERI_MASK                   0x00001000
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP2_RS_PERI_SHIFT                  13
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP2_RS_PERI_MASK                   0x00002000
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP1_RS_PERI_SHIFT                  14
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP1_RS_PERI_MASK                   0x00004000
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP0_RS_PERI_SHIFT                  15
#define PERI_CRG_CLKGT7_READ_GT_CLK_CFGBUS_BC_USAP0_RS_PERI_MASK                   0x00008000
#define PERI_CRG_CLKST7                            0x300c
#define PERI_CRG_CLKST7_ST_PCLK_XRCC_ABRG_SLV_SHIFT                                0
#define PERI_CRG_CLKST7_ST_PCLK_XRCC_ABRG_SLV_MASK                                 0x00000001
#define PERI_CRG_CLKST7_ST_CLK_XRCC_TRNG_SHIFT                                     1
#define PERI_CRG_CLKST7_ST_CLK_XRCC_TRNG_MASK                                      0x00000002
#define PERI_CRG_CLKST7_ST_CLK_XRCC_WRAPKM_SHIFT                                   2
#define PERI_CRG_CLKST7_ST_CLK_XRCC_WRAPKM_MASK                                    0x00000004
#define PERI_CRG_CLKST7_ST_CLK_XRCC_TRNG_DIV8_SHIFT                                3
#define PERI_CRG_CLKST7_ST_CLK_XRCC_TRNG_DIV8_MASK                                 0x00000008
#define PERI_CRG_CLKST7_ST_PCLK_XRCC_ABRG_MST_SHIFT                                4
#define PERI_CRG_CLKST7_ST_PCLK_XRCC_ABRG_MST_MASK                                 0x00000010
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_MFWSYS1_RS_PERI_SHIFT                        6
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_MFWSYS1_RS_PERI_MASK                         0x00000040
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_MFWSYS0_RS_PERI_SHIFT                        7
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_MFWSYS0_RS_PERI_MASK                         0x00000080
#define PERI_CRG_CLKST7_ST_CLK_XRCC_SCESEC_SHIFT                                   10
#define PERI_CRG_CLKST7_ST_CLK_XRCC_SCESEC_MASK                                    0x00000400
#define PERI_CRG_CLKST7_ST_CLK_XRCC_SCECOMM_SHIFT                                  11
#define PERI_CRG_CLKST7_ST_CLK_XRCC_SCECOMM_MASK                                   0x00000800
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP3_RS_PERI_SHIFT                       12
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP3_RS_PERI_MASK                        0x00001000
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP2_RS_PERI_SHIFT                       13
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP2_RS_PERI_MASK                        0x00002000
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP1_RS_PERI_SHIFT                       14
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP1_RS_PERI_MASK                        0x00004000
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP0_RS_PERI_SHIFT                       15
#define PERI_CRG_CLKST7_ST_CLK_CFGBUS_BC_USAP0_RS_PERI_MASK                        0x00008000
#define PERI_CRG_CLKGT8_SET                        0x3010
#define PERI_CRG_CLKGT8_SET_GT_CLK_PERI_TIMER5_SHIFT                               4
#define PERI_CRG_CLKGT8_SET_GT_CLK_PERI_TIMER6_SHIFT                               5
#define PERI_CRG_CLKGT8_SET_GT_CLK_PERI_TIMER7_SHIFT                               6
#define PERI_CRG_CLKGT8_SET_GT_PCLK_PERI_IPC0_SHIFT                                7
#define PERI_CRG_CLKGT8_CLR                        0x3014
#define PERI_CRG_CLKGT8_CLR_GT_CLK_PERI_TIMER5_SHIFT                               4
#define PERI_CRG_CLKGT8_CLR_GT_CLK_PERI_TIMER6_SHIFT                               5
#define PERI_CRG_CLKGT8_CLR_GT_CLK_PERI_TIMER7_SHIFT                               6
#define PERI_CRG_CLKGT8_CLR_GT_PCLK_PERI_IPC0_SHIFT                                7
#define PERI_CRG_CLKGT8_READ                       0x3018
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER5_SHIFT                              4
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER5_MASK                               0x00000010
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER6_SHIFT                              5
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER6_MASK                               0x00000020
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER7_SHIFT                              6
#define PERI_CRG_CLKGT8_READ_GT_CLK_PERI_TIMER7_MASK                               0x00000040
#define PERI_CRG_CLKGT8_READ_GT_PCLK_PERI_IPC0_SHIFT                               7
#define PERI_CRG_CLKGT8_READ_GT_PCLK_PERI_IPC0_MASK                                0x00000080
#define PERI_CRG_CLKST8                            0x301c
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER5_SHIFT                                   4
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER5_MASK                                    0x00000010
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER6_SHIFT                                   5
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER6_MASK                                    0x00000020
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER7_SHIFT                                   6
#define PERI_CRG_CLKST8_ST_CLK_PERI_TIMER7_MASK                                    0x00000040
#define PERI_CRG_CLKST8_ST_PCLK_PERI_IPC0_SHIFT                                    7
#define PERI_CRG_CLKST8_ST_PCLK_PERI_IPC0_MASK                                     0x00000080
#define PERI_CRG_CLKGT9_SET                        0x3020
#define PERI_CRG_CLKGT9_SET_GT_CLK_MAINBUS_DATA_SHIFT                              0
#define PERI_CRG_CLKGT9_SET_GT_CLK_CFGBUS_SHIFT                                    1
#define PERI_CRG_CLKGT9_SET_GT_CLK_SYSBUS_DATA_SHIFT                               2
#define PERI_CRG_CLKGT9_SET_GT_CLK_DDR_MAINBUS_SLV_SHIFT                           3
#define PERI_CRG_CLKGT9_SET_GT_CLK_DDR_BROADCAST_SLV_SHIFT                         4
#define PERI_CRG_CLKGT9_SET_GT_CLK_BROADCAST_SYSBUS_SHIFT                          5
#define PERI_CRG_CLKGT9_SET_GT_CLK_BROADCAST_CFGBUS_SHIFT                          6
#define PERI_CRG_CLKGT9_SET_GT_CLK_BROADCAST_XCTRLDDR_SHIFT                        7
#define PERI_CRG_CLKGT9_SET_GT_CLK_CFGBUS_XCTRLDDR_SHIFT                           8
#define PERI_CRG_CLKGT9_SET_GT_CLK_SYSBUS_CFG_SHIFT                                15
#define PERI_CRG_CLKGT9_SET_GT_CLK_SYSBUS_XCTRLDDR_SHIFT                           16
#define PERI_CRG_CLKGT9_SET_GT_PCLK_PERI_WDT3_SHIFT                                25
#define PERI_CRG_CLKGT9_SET_GT_PCLK_PERI_WDT2_SHIFT                                26
#define PERI_CRG_CLKGT9_SET_GT_CLK_GPLL_PERI_SHIFT                                 27
#define PERI_CRG_CLKGT9_CLR                        0x3024
#define PERI_CRG_CLKGT9_CLR_GT_CLK_MAINBUS_DATA_SHIFT                              0
#define PERI_CRG_CLKGT9_CLR_GT_CLK_CFGBUS_SHIFT                                    1
#define PERI_CRG_CLKGT9_CLR_GT_CLK_SYSBUS_DATA_SHIFT                               2
#define PERI_CRG_CLKGT9_CLR_GT_CLK_DDR_MAINBUS_SLV_SHIFT                           3
#define PERI_CRG_CLKGT9_CLR_GT_CLK_DDR_BROADCAST_SLV_SHIFT                         4
#define PERI_CRG_CLKGT9_CLR_GT_CLK_BROADCAST_SYSBUS_SHIFT                          5
#define PERI_CRG_CLKGT9_CLR_GT_CLK_BROADCAST_CFGBUS_SHIFT                          6
#define PERI_CRG_CLKGT9_CLR_GT_CLK_BROADCAST_XCTRLDDR_SHIFT                        7
#define PERI_CRG_CLKGT9_CLR_GT_CLK_CFGBUS_XCTRLDDR_SHIFT                           8
#define PERI_CRG_CLKGT9_CLR_GT_CLK_SYSBUS_CFG_SHIFT                                15
#define PERI_CRG_CLKGT9_CLR_GT_CLK_SYSBUS_XCTRLDDR_SHIFT                           16
#define PERI_CRG_CLKGT9_CLR_GT_PCLK_PERI_WDT3_SHIFT                                25
#define PERI_CRG_CLKGT9_CLR_GT_PCLK_PERI_WDT2_SHIFT                                26
#define PERI_CRG_CLKGT9_CLR_GT_CLK_GPLL_PERI_SHIFT                                 27
#define PERI_CRG_CLKGT9_READ                       0x3028
#define PERI_CRG_CLKGT9_READ_GT_CLK_MAINBUS_DATA_SHIFT                             0
#define PERI_CRG_CLKGT9_READ_GT_CLK_MAINBUS_DATA_MASK                              0x00000001
#define PERI_CRG_CLKGT9_READ_GT_CLK_CFGBUS_SHIFT                                   1
#define PERI_CRG_CLKGT9_READ_GT_CLK_CFGBUS_MASK                                    0x00000002
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_DATA_SHIFT                              2
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_DATA_MASK                               0x00000004
#define PERI_CRG_CLKGT9_READ_GT_CLK_DDR_MAINBUS_SLV_SHIFT                          3
#define PERI_CRG_CLKGT9_READ_GT_CLK_DDR_MAINBUS_SLV_MASK                           0x00000008
#define PERI_CRG_CLKGT9_READ_GT_CLK_DDR_BROADCAST_SLV_SHIFT                        4
#define PERI_CRG_CLKGT9_READ_GT_CLK_DDR_BROADCAST_SLV_MASK                         0x00000010
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_SYSBUS_SHIFT                         5
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_SYSBUS_MASK                          0x00000020
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_CFGBUS_SHIFT                         6
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_CFGBUS_MASK                          0x00000040
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_XCTRLDDR_SHIFT                       7
#define PERI_CRG_CLKGT9_READ_GT_CLK_BROADCAST_XCTRLDDR_MASK                        0x00000080
#define PERI_CRG_CLKGT9_READ_GT_CLK_CFGBUS_XCTRLDDR_SHIFT                          8
#define PERI_CRG_CLKGT9_READ_GT_CLK_CFGBUS_XCTRLDDR_MASK                           0x00000100
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_CFG_SHIFT                               15
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_CFG_MASK                                0x00008000
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_XCTRLDDR_SHIFT                          16
#define PERI_CRG_CLKGT9_READ_GT_CLK_SYSBUS_XCTRLDDR_MASK                           0x00010000
#define PERI_CRG_CLKGT9_READ_GT_PCLK_PERI_WDT3_SHIFT                               25
#define PERI_CRG_CLKGT9_READ_GT_PCLK_PERI_WDT3_MASK                                0x02000000
#define PERI_CRG_CLKGT9_READ_GT_PCLK_PERI_WDT2_SHIFT                               26
#define PERI_CRG_CLKGT9_READ_GT_PCLK_PERI_WDT2_MASK                                0x04000000
#define PERI_CRG_CLKGT9_READ_GT_CLK_GPLL_PERI_SHIFT                                27
#define PERI_CRG_CLKGT9_READ_GT_CLK_GPLL_PERI_MASK                                 0x08000000
#define PERI_CRG_CLKST9                            0x302c
#define PERI_CRG_CLKST9_ST_CLK_MAINBUS_DATA_SHIFT                                  0
#define PERI_CRG_CLKST9_ST_CLK_MAINBUS_DATA_MASK                                   0x00000001
#define PERI_CRG_CLKST9_ST_CLK_CFGBUS_SHIFT                                        1
#define PERI_CRG_CLKST9_ST_CLK_CFGBUS_MASK                                         0x00000002
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_DATA_SHIFT                                   2
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_DATA_MASK                                    0x00000004
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRA_SHIFT                          3
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRA_MASK                           0x00000008
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRA_SHIFT                        4
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRA_MASK                         0x00000010
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_SYSBUS_SHIFT                              5
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_SYSBUS_MASK                               0x00000020
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_CFGBUS_SHIFT                              6
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_CFGBUS_MASK                               0x00000040
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_XCTRLDDR_SHIFT                            7
#define PERI_CRG_CLKST9_ST_CLK_BROADCAST_XCTRLDDR_MASK                             0x00000080
#define PERI_CRG_CLKST9_ST_CLK_CFGBUS_XCTRLDDR_SHIFT                               8
#define PERI_CRG_CLKST9_ST_CLK_CFGBUS_XCTRLDDR_MASK                                0x00000100
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRB_SHIFT                        9
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRB_MASK                         0x00000200
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRC_SHIFT                        10
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRC_MASK                         0x00000400
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRD_SHIFT                        11
#define PERI_CRG_CLKST9_ST_CLK_DDR_BROADCAST_SLV_DDRD_MASK                         0x00000800
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRB_SHIFT                          12
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRB_MASK                           0x00001000
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRC_SHIFT                          13
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRC_MASK                           0x00002000
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRD_SHIFT                          14
#define PERI_CRG_CLKST9_ST_CLK_DDR_MAINBUS_SLV_DDRD_MASK                           0x00004000
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_CFG_SHIFT                                    15
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_CFG_MASK                                     0x00008000
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_XCTRLDDR_SHIFT                               16
#define PERI_CRG_CLKST9_ST_CLK_SYSBUS_XCTRLDDR_MASK                                0x00010000
#define PERI_CRG_CLKST9_ST_CLK_LPPLL_PERI_GT_SHIFT                                 19
#define PERI_CRG_CLKST9_ST_CLK_LPPLL_PERI_GT_MASK                                  0x00080000
#define PERI_CRG_CLKST9_ST_PCLK_PERI_WDT3_SHIFT                                    25
#define PERI_CRG_CLKST9_ST_PCLK_PERI_WDT3_MASK                                     0x02000000
#define PERI_CRG_CLKST9_ST_PCLK_PERI_WDT2_SHIFT                                    26
#define PERI_CRG_CLKST9_ST_PCLK_PERI_WDT2_MASK                                     0x04000000
#define PERI_CRG_CLKST9_ST_CLK_GPLL_PERI_SHIFT                                     27
#define PERI_CRG_CLKST9_ST_CLK_GPLL_PERI_MASK                                      0x08000000
#define PERI_CRG_CLKGT10_SET                       0x3030
#define PERI_CRG_CLKGT10_SET_GT_CLK_CFGBUS_MEDIA1_SHIFT                            0
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_DDR_SHIFT                                4
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_HSS2_SHIFT                               5
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_NPU_SHIFT                                7
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_MEDIA2_SHIFT                             8
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_MEDIA1_SHIFT                             9
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_CPU_SHIFT                                10
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_CSI_SHIFT                                11
#define PERI_CRG_CLKGT10_SET_GT_CLKIN_REF_XCTRL_DDR_SHIFT                          12
#define PERI_CRG_CLKGT10_SET_GT_CLK_PERI_WDT2_SHIFT                                28
#define PERI_CRG_CLKGT10_SET_GT_CLK_PERI_WDT3_SHIFT                                29
#define PERI_CRG_CLKGT10_CLR                       0x3034
#define PERI_CRG_CLKGT10_CLR_GT_CLK_CFGBUS_MEDIA1_SHIFT                            0
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_DDR_SHIFT                                4
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_HSS2_SHIFT                               5
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_NPU_SHIFT                                7
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_MEDIA2_SHIFT                             8
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_MEDIA1_SHIFT                             9
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_CPU_SHIFT                                10
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_CSI_SHIFT                                11
#define PERI_CRG_CLKGT10_CLR_GT_CLKIN_REF_XCTRL_DDR_SHIFT                          12
#define PERI_CRG_CLKGT10_CLR_GT_CLK_PERI_WDT2_SHIFT                                28
#define PERI_CRG_CLKGT10_CLR_GT_CLK_PERI_WDT3_SHIFT                                29
#define PERI_CRG_CLKGT10_READ                      0x3038
#define PERI_CRG_CLKGT10_READ_GT_CLK_CFGBUS_MEDIA1_SHIFT                           0
#define PERI_CRG_CLKGT10_READ_GT_CLK_CFGBUS_MEDIA1_MASK                            0x00000001
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_DDR_SHIFT                               4
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_DDR_MASK                                0x00000010
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_HSS2_SHIFT                              5
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_HSS2_MASK                               0x00000020
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_NPU_SHIFT                               7
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_NPU_MASK                                0x00000080
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_MEDIA2_SHIFT                            8
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_MEDIA2_MASK                             0x00000100
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_MEDIA1_SHIFT                            9
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_MEDIA1_MASK                             0x00000200
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_CPU_SHIFT                               10
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_CPU_MASK                                0x00000400
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_CSI_SHIFT                               11
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_CSI_MASK                                0x00000800
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_XCTRL_DDR_SHIFT                         12
#define PERI_CRG_CLKGT10_READ_GT_CLKIN_REF_XCTRL_DDR_MASK                          0x00001000
#define PERI_CRG_CLKGT10_READ_GT_CLK_PERI_WDT2_SHIFT                               28
#define PERI_CRG_CLKGT10_READ_GT_CLK_PERI_WDT2_MASK                                0x10000000
#define PERI_CRG_CLKGT10_READ_GT_CLK_PERI_WDT3_SHIFT                               29
#define PERI_CRG_CLKGT10_READ_GT_CLK_PERI_WDT3_MASK                                0x20000000
#define PERI_CRG_CLKST10                           0x303c
#define PERI_CRG_CLKST10_ST_CLK_CFGBUS_MEDIA1_SHIFT                                0
#define PERI_CRG_CLKST10_ST_CLK_CFGBUS_MEDIA1_MASK                                 0x00000001
#define PERI_CRG_CLKST10_ST_CLKIN_REF_DDR_SHIFT                                    4
#define PERI_CRG_CLKST10_ST_CLKIN_REF_DDR_MASK                                     0x00000010
#define PERI_CRG_CLKST10_ST_CLKIN_REF_HSS2_SHIFT                                   5
#define PERI_CRG_CLKST10_ST_CLKIN_REF_HSS2_MASK                                    0x00000020
#define PERI_CRG_CLKST10_ST_CLKIN_REF_NPU_SHIFT                                    7
#define PERI_CRG_CLKST10_ST_CLKIN_REF_NPU_MASK                                     0x00000080
#define PERI_CRG_CLKST10_ST_CLKIN_REF_MEDIA2_SHIFT                                 8
#define PERI_CRG_CLKST10_ST_CLKIN_REF_MEDIA2_MASK                                  0x00000100
#define PERI_CRG_CLKST10_ST_CLKIN_REF_MEDIA1_SHIFT                                 9
#define PERI_CRG_CLKST10_ST_CLKIN_REF_MEDIA1_MASK                                  0x00000200
#define PERI_CRG_CLKST10_ST_CLKIN_REF_CPU_SHIFT                                    10
#define PERI_CRG_CLKST10_ST_CLKIN_REF_CPU_MASK                                     0x00000400
#define PERI_CRG_CLKST10_ST_CLKIN_REF_CSI_SHIFT                                    11
#define PERI_CRG_CLKST10_ST_CLKIN_REF_CSI_MASK                                     0x00000800
#define PERI_CRG_CLKST10_ST_CLKIN_REF_XCTRL_DDR_SHIFT                              12
#define PERI_CRG_CLKST10_ST_CLKIN_REF_XCTRL_DDR_MASK                               0x00001000
#define PERI_CRG_CLKST10_ST_CLK_PERI_WDT2_SHIFT                                    28
#define PERI_CRG_CLKST10_ST_CLK_PERI_WDT2_MASK                                     0x10000000
#define PERI_CRG_CLKST10_ST_CLK_PERI_WDT3_SHIFT                                    29
#define PERI_CRG_CLKST10_ST_CLK_PERI_WDT3_MASK                                     0x20000000
#define PERI_CRG_CLKGT11_SET                       0x3050
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS1_NOC_SYS0CFG_SHIFT                         4
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS1_NOC_SYS0DATA_SHIFT                        5
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS1_NOC_CFG_SHIFT                             6
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS1_DBG_PERI_APB_SHIFT                       8
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS1_DJTAG_ABRG_MST_SHIFT                     9
#define PERI_CRG_CLKGT11_SET_GT_CLK_MEDIA2_SUBCHIP_DJTAG_SHIFT                     10
#define PERI_CRG_CLKGT11_SET_GT_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_SHIFT                11
#define PERI_CRG_CLKGT11_SET_GT_CLK_CFGBUS_MEDIA2_SUBCHIP_SHIFT                    12
#define PERI_CRG_CLKGT11_SET_GT_PCLK_NPU_SUBCHIP_DAP_MST_SHIFT                     13
#define PERI_CRG_CLKGT11_SET_GT_CLK_NPU_SUBCHIP_DAP_SHIFT                          14
#define PERI_CRG_CLKGT11_SET_GT_CLK_MAINBUS_NPU_SUBCHIP_SHIFT                      15
#define PERI_CRG_CLKGT11_SET_GT_CLK_CFGBUS_NPU_SUBCHIP_SHIFT                       16
#define PERI_CRG_CLKGT11_SET_GT_CLK_NPU_SUBSYS_CFG_SHIFT                           17
#define PERI_CRG_CLKGT11_SET_GT_CLK_DBG_PERI_INIT_ATB_SHIFT                        18
#define PERI_CRG_CLKGT11_SET_GT_CLK_NPU_SUBSYS_DAP_SHIFT                           19
#define PERI_CRG_CLKGT11_SET_GT_PCLK_NPU_SUBSYS_DAP_MST_SHIFT                      20
#define PERI_CRG_CLKGT11_SET_GT_CLK_DBG_PERI_ATB_SHIFT                             21
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS2_NOC_SYS1CFG_SHIFT                         22
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS2_NOC_SYS1DATA_SHIFT                        23
#define PERI_CRG_CLKGT11_SET_GT_CLK_HSS2_NOC_CFG_SHIFT                             24
#define PERI_CRG_CLKGT11_SET_GT_CLK_DEBUG_APB_SHIFT                                25
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS2_DJTAG_ABRG_SLV_SHIFT                     26
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS2_DJTAG_ABRG_MST_SHIFT                     27
#define PERI_CRG_CLKGT11_SET_GT_CLK_DEBUG_TRACE_SHIFT                              28
#define PERI_CRG_CLKGT11_SET_GT_CLK_XCTRL_DDR_SHIFT                                29
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS2_IOPAD0_SHIFT                             30
#define PERI_CRG_CLKGT11_SET_GT_PCLK_HSS2_IOPAD1_SHIFT                             31
#define PERI_CRG_CLKGT11_CLR                       0x3054
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS1_NOC_SYS0CFG_SHIFT                         4
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS1_NOC_SYS0DATA_SHIFT                        5
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS1_NOC_CFG_SHIFT                             6
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS1_DBG_PERI_APB_SHIFT                       8
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS1_DJTAG_ABRG_MST_SHIFT                     9
#define PERI_CRG_CLKGT11_CLR_GT_CLK_MEDIA2_SUBCHIP_DJTAG_SHIFT                     10
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_SHIFT                11
#define PERI_CRG_CLKGT11_CLR_GT_CLK_CFGBUS_MEDIA2_SUBCHIP_SHIFT                    12
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_NPU_SUBCHIP_DAP_MST_SHIFT                     13
#define PERI_CRG_CLKGT11_CLR_GT_CLK_NPU_SUBCHIP_DAP_SHIFT                          14
#define PERI_CRG_CLKGT11_CLR_GT_CLK_MAINBUS_NPU_SUBCHIP_SHIFT                      15
#define PERI_CRG_CLKGT11_CLR_GT_CLK_CFGBUS_NPU_SUBCHIP_SHIFT                       16
#define PERI_CRG_CLKGT11_CLR_GT_CLK_NPU_SUBSYS_CFG_SHIFT                           17
#define PERI_CRG_CLKGT11_CLR_GT_CLK_DBG_PERI_INIT_ATB_SHIFT                        18
#define PERI_CRG_CLKGT11_CLR_GT_CLK_NPU_SUBSYS_DAP_SHIFT                           19
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_NPU_SUBSYS_DAP_MST_SHIFT                      20
#define PERI_CRG_CLKGT11_CLR_GT_CLK_DBG_PERI_ATB_SHIFT                             21
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS2_NOC_SYS1CFG_SHIFT                         22
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS2_NOC_SYS1DATA_SHIFT                        23
#define PERI_CRG_CLKGT11_CLR_GT_CLK_HSS2_NOC_CFG_SHIFT                             24
#define PERI_CRG_CLKGT11_CLR_GT_CLK_DEBUG_APB_SHIFT                                25
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS2_DJTAG_ABRG_SLV_SHIFT                     26
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS2_DJTAG_ABRG_MST_SHIFT                     27
#define PERI_CRG_CLKGT11_CLR_GT_CLK_DEBUG_TRACE_SHIFT                              28
#define PERI_CRG_CLKGT11_CLR_GT_CLK_XCTRL_DDR_SHIFT                                29
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS2_IOPAD0_SHIFT                             30
#define PERI_CRG_CLKGT11_CLR_GT_PCLK_HSS2_IOPAD1_SHIFT                             31
#define PERI_CRG_CLKGT11_READ                      0x3058
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_SYS0CFG_SHIFT                        4
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_SYS0CFG_MASK                         0x00000010
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_SYS0DATA_SHIFT                       5
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_SYS0DATA_MASK                        0x00000020
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_CFG_SHIFT                            6
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS1_NOC_CFG_MASK                             0x00000040
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS1_DBG_PERI_APB_SHIFT                      8
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS1_DBG_PERI_APB_MASK                       0x00000100
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS1_DJTAG_ABRG_MST_SHIFT                    9
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS1_DJTAG_ABRG_MST_MASK                     0x00000200
#define PERI_CRG_CLKGT11_READ_GT_CLK_MEDIA2_SUBCHIP_DJTAG_SHIFT                    10
#define PERI_CRG_CLKGT11_READ_GT_CLK_MEDIA2_SUBCHIP_DJTAG_MASK                     0x00000400
#define PERI_CRG_CLKGT11_READ_GT_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_SHIFT               11
#define PERI_CRG_CLKGT11_READ_GT_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_MASK                0x00000800
#define PERI_CRG_CLKGT11_READ_GT_CLK_CFGBUS_MEDIA2_SUBCHIP_SHIFT                   12
#define PERI_CRG_CLKGT11_READ_GT_CLK_CFGBUS_MEDIA2_SUBCHIP_MASK                    0x00001000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_NPU_SUBCHIP_DAP_MST_SHIFT                    13
#define PERI_CRG_CLKGT11_READ_GT_PCLK_NPU_SUBCHIP_DAP_MST_MASK                     0x00002000
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBCHIP_DAP_SHIFT                         14
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBCHIP_DAP_MASK                          0x00004000
#define PERI_CRG_CLKGT11_READ_GT_CLK_MAINBUS_NPU_SUBCHIP_SHIFT                     15
#define PERI_CRG_CLKGT11_READ_GT_CLK_MAINBUS_NPU_SUBCHIP_MASK                      0x00008000
#define PERI_CRG_CLKGT11_READ_GT_CLK_CFGBUS_NPU_SUBCHIP_SHIFT                      16
#define PERI_CRG_CLKGT11_READ_GT_CLK_CFGBUS_NPU_SUBCHIP_MASK                       0x00010000
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBSYS_CFG_SHIFT                          17
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBSYS_CFG_MASK                           0x00020000
#define PERI_CRG_CLKGT11_READ_GT_CLK_DBG_PERI_INIT_ATB_SHIFT                       18
#define PERI_CRG_CLKGT11_READ_GT_CLK_DBG_PERI_INIT_ATB_MASK                        0x00040000
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBSYS_DAP_SHIFT                          19
#define PERI_CRG_CLKGT11_READ_GT_CLK_NPU_SUBSYS_DAP_MASK                           0x00080000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_NPU_SUBSYS_DAP_MST_SHIFT                     20
#define PERI_CRG_CLKGT11_READ_GT_PCLK_NPU_SUBSYS_DAP_MST_MASK                      0x00100000
#define PERI_CRG_CLKGT11_READ_GT_CLK_DBG_PERI_ATB_SHIFT                            21
#define PERI_CRG_CLKGT11_READ_GT_CLK_DBG_PERI_ATB_MASK                             0x00200000
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_SYS1CFG_SHIFT                        22
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_SYS1CFG_MASK                         0x00400000
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_SYS1DATA_SHIFT                       23
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_SYS1DATA_MASK                        0x00800000
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_CFG_SHIFT                            24
#define PERI_CRG_CLKGT11_READ_GT_CLK_HSS2_NOC_CFG_MASK                             0x01000000
#define PERI_CRG_CLKGT11_READ_GT_CLK_DEBUG_APB_SHIFT                               25
#define PERI_CRG_CLKGT11_READ_GT_CLK_DEBUG_APB_MASK                                0x02000000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_DJTAG_ABRG_SLV_SHIFT                    26
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_DJTAG_ABRG_SLV_MASK                     0x04000000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_DJTAG_ABRG_MST_SHIFT                    27
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_DJTAG_ABRG_MST_MASK                     0x08000000
#define PERI_CRG_CLKGT11_READ_GT_CLK_DEBUG_TRACE_SHIFT                             28
#define PERI_CRG_CLKGT11_READ_GT_CLK_DEBUG_TRACE_MASK                              0x10000000
#define PERI_CRG_CLKGT11_READ_GT_CLK_XCTRL_DDR_SHIFT                               29
#define PERI_CRG_CLKGT11_READ_GT_CLK_XCTRL_DDR_MASK                                0x20000000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_IOPAD0_SHIFT                            30
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_IOPAD0_MASK                             0x40000000
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_IOPAD1_SHIFT                            31
#define PERI_CRG_CLKGT11_READ_GT_PCLK_HSS2_IOPAD1_MASK                             0x80000000
#define PERI_CRG_CLKST11                           0x305c
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_SYS0CFG_SHIFT                             4
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_SYS0CFG_MASK                              0x00000010
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_SYS0DATA_SHIFT                            5
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_SYS0DATA_MASK                             0x00000020
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_CFG_SHIFT                                 6
#define PERI_CRG_CLKST11_ST_CLK_HSS1_NOC_CFG_MASK                                  0x00000040
#define PERI_CRG_CLKST11_ST_PCLK_HSS1_DBG_PERI_APB_SHIFT                           8
#define PERI_CRG_CLKST11_ST_PCLK_HSS1_DBG_PERI_APB_MASK                            0x00000100
#define PERI_CRG_CLKST11_ST_PCLK_HSS1_DJTAG_ABRG_MST_SHIFT                         9
#define PERI_CRG_CLKST11_ST_PCLK_HSS1_DJTAG_ABRG_MST_MASK                          0x00000200
#define PERI_CRG_CLKST11_ST_CLK_MEDIA2_SUBCHIP_DJTAG_SHIFT                         10
#define PERI_CRG_CLKST11_ST_CLK_MEDIA2_SUBCHIP_DJTAG_MASK                          0x00000400
#define PERI_CRG_CLKST11_ST_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_SHIFT                    11
#define PERI_CRG_CLKST11_ST_PCLK_MEDIA2_SUBCHIP_DJTAG_MST_MASK                     0x00000800
#define PERI_CRG_CLKST11_ST_CLK_CFGBUS_MEDIA2_SUBCHIP_SHIFT                        12
#define PERI_CRG_CLKST11_ST_CLK_CFGBUS_MEDIA2_SUBCHIP_MASK                         0x00001000
#define PERI_CRG_CLKST11_ST_PCLK_NPU_SUBCHIP_DAP_MST_SHIFT                         13
#define PERI_CRG_CLKST11_ST_PCLK_NPU_SUBCHIP_DAP_MST_MASK                          0x00002000
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBCHIP_DAP_SHIFT                              14
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBCHIP_DAP_MASK                               0x00004000
#define PERI_CRG_CLKST11_ST_CLK_MAINBUS_NPU_SUBCHIP_SHIFT                          15
#define PERI_CRG_CLKST11_ST_CLK_MAINBUS_NPU_SUBCHIP_MASK                           0x00008000
#define PERI_CRG_CLKST11_ST_CLK_CFGBUS_NPU_SUBCHIP_SHIFT                           16
#define PERI_CRG_CLKST11_ST_CLK_CFGBUS_NPU_SUBCHIP_MASK                            0x00010000
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBSYS_CFG_SHIFT                               17
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBSYS_CFG_MASK                                0x00020000
#define PERI_CRG_CLKST11_ST_CLK_DBG_PERI_INIT_ATB_SHIFT                            18
#define PERI_CRG_CLKST11_ST_CLK_DBG_PERI_INIT_ATB_MASK                             0x00040000
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBSYS_DAP_SHIFT                               19
#define PERI_CRG_CLKST11_ST_CLK_NPU_SUBSYS_DAP_MASK                                0x00080000
#define PERI_CRG_CLKST11_ST_PCLK_NPU_SUBSYS_DAP_MST_SHIFT                          20
#define PERI_CRG_CLKST11_ST_PCLK_NPU_SUBSYS_DAP_MST_MASK                           0x00100000
#define PERI_CRG_CLKST11_ST_CLK_DBG_PERI_ATB_SHIFT                                 21
#define PERI_CRG_CLKST11_ST_CLK_DBG_PERI_ATB_MASK                                  0x00200000
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_SYS1CFG_SHIFT                             22
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_SYS1CFG_MASK                              0x00400000
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_SYS1DATA_SHIFT                            23
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_SYS1DATA_MASK                             0x00800000
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_CFG_SHIFT                                 24
#define PERI_CRG_CLKST11_ST_CLK_HSS2_NOC_CFG_MASK                                  0x01000000
#define PERI_CRG_CLKST11_ST_CLK_DEBUG_APB_SHIFT                                    25
#define PERI_CRG_CLKST11_ST_CLK_DEBUG_APB_MASK                                     0x02000000
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_DJTAG_ABRG_SLV_SHIFT                         26
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_DJTAG_ABRG_SLV_MASK                          0x04000000
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_DJTAG_ABRG_MST_SHIFT                         27
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_DJTAG_ABRG_MST_MASK                          0x08000000
#define PERI_CRG_CLKST11_ST_CLK_DEBUG_TRACE_SHIFT                                  28
#define PERI_CRG_CLKST11_ST_CLK_DEBUG_TRACE_MASK                                   0x10000000
#define PERI_CRG_CLKST11_ST_CLK_XCTRL_DDR_SHIFT                                    29
#define PERI_CRG_CLKST11_ST_CLK_XCTRL_DDR_MASK                                     0x20000000
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_IOPAD0_SHIFT                                 30
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_IOPAD0_MASK                                  0x40000000
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_IOPAD1_SHIFT                                 31
#define PERI_CRG_CLKST11_ST_PCLK_HSS2_IOPAD1_MASK                                  0x80000000
#define PERI_CRG_CLKGT12_SET                       0x3060
#define PERI_CRG_CLKGT12_SET_GT_CLK_CPU_BUS_SHIFT                                  0
#define PERI_CRG_CLKGT12_SET_GT_CLK_XCTRL_CPU_SHIFT                                1
#define PERI_CRG_CLKGT12_SET_GT_CLK_MAINBUS_DDRD_R_SHIFT                           6
#define PERI_CRG_CLKGT12_SET_GT_CLK_MAINBUS_DDRC_R_SHIFT                           7
#define PERI_CRG_CLKGT12_SET_GT_CLK_MAINBUS_DDRB_R_SHIFT                           8
#define PERI_CRG_CLKGT12_SET_GT_CLK_MAINBUS_DDRA_R_SHIFT                           9
#define PERI_CRG_CLKGT12_SET_GT_CLK_GPLL_GPU_SHIFT                                 10
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_NPU_SHIFT                                 11
#define PERI_CRG_CLKGT12_SET_GT_CLK_GPLL_CPU_SHIFT                                 12
#define PERI_CRG_CLKGT12_SET_GT_CLK_HSS2_SDIO_SHIFT                                13
#define PERI_CRG_CLKGT12_SET_GT_PCLK_GPU_XCTRL2GPU_SHIFT                           16
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_PERI_SHIFT                                17
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_XCTRL_DDR_SHIFT                           18
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_GPU_SHIFT                                 19
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_HSS2_SHIFT                                20
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_CPU_SHIFT                                 21
#define PERI_CRG_CLKGT12_SET_GT_CLK_HSS2_SHIFT                                     23
#define PERI_CRG_CLKGT12_SET_GT_CLK_LPPLL_NPU_SHIFT                                24
#define PERI_CRG_CLKGT12_SET_GT_CLK_LPPLL_CPU_SHIFT                                25
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_HSS1_SHIFT                                26
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_MEDIA2_SHIFT                              27
#define PERI_CRG_CLKGT12_SET_GT_PCLK_CRG_MEDIA1_SHIFT                              28
#define PERI_CRG_CLKGT12_SET_GT_CLK_DDR_DFICLK_SHIFT                               29
#define PERI_CRG_CLKGT12_SET_GT_CLK_PERI2NPU_FUNC2_SHIFT                           30
#define PERI_CRG_CLKGT12_SET_GT_CLK_PERI2NPU_FUNC1_SHIFT                           31
#define PERI_CRG_CLKGT12_CLR                       0x3064
#define PERI_CRG_CLKGT12_CLR_GT_CLK_CPU_BUS_SHIFT                                  0
#define PERI_CRG_CLKGT12_CLR_GT_CLK_XCTRL_CPU_SHIFT                                1
#define PERI_CRG_CLKGT12_CLR_GT_CLK_MAINBUS_DDRD_R_SHIFT                           6
#define PERI_CRG_CLKGT12_CLR_GT_CLK_MAINBUS_DDRC_R_SHIFT                           7
#define PERI_CRG_CLKGT12_CLR_GT_CLK_MAINBUS_DDRB_R_SHIFT                           8
#define PERI_CRG_CLKGT12_CLR_GT_CLK_MAINBUS_DDRA_R_SHIFT                           9
#define PERI_CRG_CLKGT12_CLR_GT_CLK_GPLL_GPU_SHIFT                                 10
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_NPU_SHIFT                                 11
#define PERI_CRG_CLKGT12_CLR_GT_CLK_GPLL_CPU_SHIFT                                 12
#define PERI_CRG_CLKGT12_CLR_GT_CLK_HSS2_SDIO_SHIFT                                13
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_GPU_XCTRL2GPU_SHIFT                           16
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_PERI_SHIFT                                17
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_XCTRL_DDR_SHIFT                           18
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_GPU_SHIFT                                 19
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_HSS2_SHIFT                                20
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_CPU_SHIFT                                 21
#define PERI_CRG_CLKGT12_CLR_GT_CLK_HSS2_SHIFT                                     23
#define PERI_CRG_CLKGT12_CLR_GT_CLK_LPPLL_NPU_SHIFT                                24
#define PERI_CRG_CLKGT12_CLR_GT_CLK_LPPLL_CPU_SHIFT                                25
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_HSS1_SHIFT                                26
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_MEDIA2_SHIFT                              27
#define PERI_CRG_CLKGT12_CLR_GT_PCLK_CRG_MEDIA1_SHIFT                              28
#define PERI_CRG_CLKGT12_CLR_GT_CLK_DDR_DFICLK_SHIFT                               29
#define PERI_CRG_CLKGT12_CLR_GT_CLK_PERI2NPU_FUNC2_SHIFT                           30
#define PERI_CRG_CLKGT12_CLR_GT_CLK_PERI2NPU_FUNC1_SHIFT                           31
#define PERI_CRG_CLKGT12_READ                      0x3068
#define PERI_CRG_CLKGT12_READ_GT_CLK_CPU_BUS_SHIFT                                 0
#define PERI_CRG_CLKGT12_READ_GT_CLK_CPU_BUS_MASK                                  0x00000001
#define PERI_CRG_CLKGT12_READ_GT_CLK_XCTRL_CPU_SHIFT                               1
#define PERI_CRG_CLKGT12_READ_GT_CLK_XCTRL_CPU_MASK                                0x00000002
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRD_R_SHIFT                          6
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRD_R_MASK                           0x00000040
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRC_R_SHIFT                          7
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRC_R_MASK                           0x00000080
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRB_R_SHIFT                          8
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRB_R_MASK                           0x00000100
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRA_R_SHIFT                          9
#define PERI_CRG_CLKGT12_READ_GT_CLK_MAINBUS_DDRA_R_MASK                           0x00000200
#define PERI_CRG_CLKGT12_READ_GT_CLK_GPLL_GPU_SHIFT                                10
#define PERI_CRG_CLKGT12_READ_GT_CLK_GPLL_GPU_MASK                                 0x00000400
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_NPU_SHIFT                                11
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_NPU_MASK                                 0x00000800
#define PERI_CRG_CLKGT12_READ_GT_CLK_GPLL_CPU_SHIFT                                12
#define PERI_CRG_CLKGT12_READ_GT_CLK_GPLL_CPU_MASK                                 0x00001000
#define PERI_CRG_CLKGT12_READ_GT_CLK_HSS2_SDIO_SHIFT                               13
#define PERI_CRG_CLKGT12_READ_GT_CLK_HSS2_SDIO_MASK                                0x00002000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_GPU_XCTRL2GPU_SHIFT                          16
#define PERI_CRG_CLKGT12_READ_GT_PCLK_GPU_XCTRL2GPU_MASK                           0x00010000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_PERI_SHIFT                               17
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_PERI_MASK                                0x00020000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_XCTRL_DDR_SHIFT                          18
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_XCTRL_DDR_MASK                           0x00040000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_GPU_SHIFT                                19
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_GPU_MASK                                 0x00080000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_HSS2_SHIFT                               20
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_HSS2_MASK                                0x00100000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_CPU_SHIFT                                21
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_CPU_MASK                                 0x00200000
#define PERI_CRG_CLKGT12_READ_GT_CLK_HSS2_SHIFT                                    23
#define PERI_CRG_CLKGT12_READ_GT_CLK_HSS2_MASK                                     0x00800000
#define PERI_CRG_CLKGT12_READ_GT_CLK_LPPLL_NPU_SHIFT                               24
#define PERI_CRG_CLKGT12_READ_GT_CLK_LPPLL_NPU_MASK                                0x01000000
#define PERI_CRG_CLKGT12_READ_GT_CLK_LPPLL_CPU_SHIFT                               25
#define PERI_CRG_CLKGT12_READ_GT_CLK_LPPLL_CPU_MASK                                0x02000000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_HSS1_SHIFT                               26
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_HSS1_MASK                                0x04000000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_MEDIA2_SHIFT                             27
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_MEDIA2_MASK                              0x08000000
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_MEDIA1_SHIFT                             28
#define PERI_CRG_CLKGT12_READ_GT_PCLK_CRG_MEDIA1_MASK                              0x10000000
#define PERI_CRG_CLKGT12_READ_GT_CLK_DDR_DFICLK_SHIFT                              29
#define PERI_CRG_CLKGT12_READ_GT_CLK_DDR_DFICLK_MASK                               0x20000000
#define PERI_CRG_CLKGT12_READ_GT_CLK_PERI2NPU_FUNC2_SHIFT                          30
#define PERI_CRG_CLKGT12_READ_GT_CLK_PERI2NPU_FUNC2_MASK                           0x40000000
#define PERI_CRG_CLKGT12_READ_GT_CLK_PERI2NPU_FUNC1_SHIFT                          31
#define PERI_CRG_CLKGT12_READ_GT_CLK_PERI2NPU_FUNC1_MASK                           0x80000000
#define PERI_CRG_CLKST12                           0x306c
#define PERI_CRG_CLKST12_ST_CLK_CPU_BUS_SHIFT                                      0
#define PERI_CRG_CLKST12_ST_CLK_CPU_BUS_MASK                                       0x00000001
#define PERI_CRG_CLKST12_ST_CLK_XCTRL_CPU_SHIFT                                    1
#define PERI_CRG_CLKST12_ST_CLK_XCTRL_CPU_MASK                                     0x00000002
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRD_R_SHIFT                               6
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRD_R_MASK                                0x00000040
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRC_R_SHIFT                               7
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRC_R_MASK                                0x00000080
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRB_R_SHIFT                               8
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRB_R_MASK                                0x00000100
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRA_R_SHIFT                               9
#define PERI_CRG_CLKST12_ST_CLK_MAINBUS_DDRA_R_MASK                                0x00000200
#define PERI_CRG_CLKST12_ST_CLK_GPLL_GPU_SHIFT                                     10
#define PERI_CRG_CLKST12_ST_CLK_GPLL_GPU_MASK                                      0x00000400
#define PERI_CRG_CLKST12_ST_PCLK_CRG_NPU_SHIFT                                     11
#define PERI_CRG_CLKST12_ST_PCLK_CRG_NPU_MASK                                      0x00000800
#define PERI_CRG_CLKST12_ST_CLK_GPLL_CPU_SHIFT                                     12
#define PERI_CRG_CLKST12_ST_CLK_GPLL_CPU_MASK                                      0x00001000
#define PERI_CRG_CLKST12_ST_CLK_HSS2_SDIO_SHIFT                                    13
#define PERI_CRG_CLKST12_ST_CLK_HSS2_SDIO_MASK                                     0x00002000
#define PERI_CRG_CLKST12_ST_PCLK_GPU_XCTRL2GPU_SHIFT                               16
#define PERI_CRG_CLKST12_ST_PCLK_GPU_XCTRL2GPU_MASK                                0x00010000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_PERI_SHIFT                                    17
#define PERI_CRG_CLKST12_ST_PCLK_CRG_PERI_MASK                                     0x00020000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_XCTRL_DDR_SHIFT                               18
#define PERI_CRG_CLKST12_ST_PCLK_CRG_XCTRL_DDR_MASK                                0x00040000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_GPU_SHIFT                                     19
#define PERI_CRG_CLKST12_ST_PCLK_CRG_GPU_MASK                                      0x00080000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_HSS2_SHIFT                                    20
#define PERI_CRG_CLKST12_ST_PCLK_CRG_HSS2_MASK                                     0x00100000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_CPU_SHIFT                                     21
#define PERI_CRG_CLKST12_ST_PCLK_CRG_CPU_MASK                                      0x00200000
#define PERI_CRG_CLKST12_ST_CLK_HSS2_SHIFT                                         23
#define PERI_CRG_CLKST12_ST_CLK_HSS2_MASK                                          0x00800000
#define PERI_CRG_CLKST12_ST_CLK_LPPLL_NPU_SHIFT                                    24
#define PERI_CRG_CLKST12_ST_CLK_LPPLL_NPU_MASK                                     0x01000000
#define PERI_CRG_CLKST12_ST_CLK_LPPLL_CPU_SHIFT                                    25
#define PERI_CRG_CLKST12_ST_CLK_LPPLL_CPU_MASK                                     0x02000000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_HSS1_SHIFT                                    26
#define PERI_CRG_CLKST12_ST_PCLK_CRG_HSS1_MASK                                     0x04000000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_MEDIA2_SHIFT                                  27
#define PERI_CRG_CLKST12_ST_PCLK_CRG_MEDIA2_MASK                                   0x08000000
#define PERI_CRG_CLKST12_ST_PCLK_CRG_MEDIA1_SHIFT                                  28
#define PERI_CRG_CLKST12_ST_PCLK_CRG_MEDIA1_MASK                                   0x10000000
#define PERI_CRG_CLKST12_ST_CLK_DDR_DFICLK_SHIFT                                   29
#define PERI_CRG_CLKST12_ST_CLK_DDR_DFICLK_MASK                                    0x20000000
#define PERI_CRG_CLKST12_ST_CLK_PERI2NPU_FUNC2_SHIFT                               30
#define PERI_CRG_CLKST12_ST_CLK_PERI2NPU_FUNC2_MASK                                0x40000000
#define PERI_CRG_CLKST12_ST_CLK_PERI2NPU_FUNC1_SHIFT                               31
#define PERI_CRG_CLKST12_ST_CLK_PERI2NPU_FUNC1_MASK                                0x80000000
#define PERI_CRG_CLKGT13_SET                       0x3070
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_LPIS_SHIFT                              0
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_CPU_SHIFT                               4
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_NPU_SHIFT                               5
#define PERI_CRG_CLKGT13_SET_GT_CLK_SYSBUS_XRSESYS0_RS_PERI_SHIFT                  7
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_XRSESYS0_RS_PERI_SHIFT                  8
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_XRSE_RS_PERI_SHIFT                      9
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_GPU_SHIFT                               12
#define PERI_CRG_CLKGT13_SET_GT_CLK_CFGBUS_XRSE_SHIFT                              13
#define PERI_CRG_CLKGT13_SET_GT_CLK_SYSBUS_CPU_SHIFT                               15
#define PERI_CRG_CLKGT13_SET_GT_CLK_SYSBUS_XRSE_SHIFT                              19
#define PERI_CRG_CLKGT13_CLR                       0x3074
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_LPIS_SHIFT                              0
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_CPU_SHIFT                               4
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_NPU_SHIFT                               5
#define PERI_CRG_CLKGT13_CLR_GT_CLK_SYSBUS_XRSESYS0_RS_PERI_SHIFT                  7
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_XRSESYS0_RS_PERI_SHIFT                  8
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_XRSE_RS_PERI_SHIFT                      9
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_GPU_SHIFT                               12
#define PERI_CRG_CLKGT13_CLR_GT_CLK_CFGBUS_XRSE_SHIFT                              13
#define PERI_CRG_CLKGT13_CLR_GT_CLK_SYSBUS_CPU_SHIFT                               15
#define PERI_CRG_CLKGT13_CLR_GT_CLK_SYSBUS_XRSE_SHIFT                              19
#define PERI_CRG_CLKGT13_READ                      0x3078
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_LPIS_SHIFT                             0
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_LPIS_MASK                              0x00000001
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_CPU_SHIFT                              4
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_CPU_MASK                               0x00000010
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_NPU_SHIFT                              5
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_NPU_MASK                               0x00000020
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_XRSESYS0_RS_PERI_SHIFT                 7
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_XRSESYS0_RS_PERI_MASK                  0x00000080
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSESYS0_RS_PERI_SHIFT                 8
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSESYS0_RS_PERI_MASK                  0x00000100
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSE_RS_PERI_SHIFT                     9
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSE_RS_PERI_MASK                      0x00000200
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_GPU_SHIFT                              12
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_GPU_MASK                               0x00001000
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSE_SHIFT                             13
#define PERI_CRG_CLKGT13_READ_GT_CLK_CFGBUS_XRSE_MASK                              0x00002000
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_CPU_SHIFT                              15
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_CPU_MASK                               0x00008000
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_XRSE_SHIFT                             19
#define PERI_CRG_CLKGT13_READ_GT_CLK_SYSBUS_XRSE_MASK                              0x00080000
#define PERI_CRG_CLKST13                           0x307c
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_LPIS_SHIFT                                  0
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_LPIS_MASK                                   0x00000001
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_CPU_SHIFT                                   4
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_CPU_MASK                                    0x00000010
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_NPU_SHIFT                                   5
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_NPU_MASK                                    0x00000020
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_XRSESYS0_RS_PERI_SHIFT                      7
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_XRSESYS0_RS_PERI_MASK                       0x00000080
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSESYS0_RS_PERI_SHIFT                      8
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSESYS0_RS_PERI_MASK                       0x00000100
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSE_RS_PERI_SHIFT                          9
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSE_RS_PERI_MASK                           0x00000200
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_GPU_SHIFT                                   12
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_GPU_MASK                                    0x00001000
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSE_SHIFT                                  13
#define PERI_CRG_CLKST13_ST_CLK_CFGBUS_XRSE_MASK                                   0x00002000
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_CPU_SHIFT                                   15
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_CPU_MASK                                    0x00008000
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_XRSE_SHIFT                                  19
#define PERI_CRG_CLKST13_ST_CLK_SYSBUS_XRSE_MASK                                   0x00080000
#define PERI_CRG_CLKST13_ST_CLK_MAINBUS_GPU_SHIFT                                  27
#define PERI_CRG_CLKST13_ST_CLK_MAINBUS_GPU_MASK                                   0x08000000
#define PERI_CRG_CLKST13_ST_CLK_MAINBUS_MEDIA1_SHIFT                               28
#define PERI_CRG_CLKST13_ST_CLK_MAINBUS_MEDIA1_MASK                                0x10000000
#define PERI_CRG_RST5_SET                          0x3080
#define PERI_CRG_RST5_SET_IP_PRST_PERI_WDT2_N_SHIFT                                7
#define PERI_CRG_RST5_SET_IP_PRST_PERI_WDT3_N_SHIFT                                8
#define PERI_CRG_RST5_SET_IP_RST_PERI_TIMER5_N_SHIFT                               13
#define PERI_CRG_RST5_SET_IP_RST_PERI_TIMER6_N_SHIFT                               14
#define PERI_CRG_RST5_SET_IP_RST_PERI_TIMER7_N_SHIFT                               15
#define PERI_CRG_RST5_SET_IP_PRST_PERI_IPC0_N_SHIFT                                16
#define PERI_CRG_RST5_SET_IP_RST_UHA_REF_N_SHIFT                                   17
#define PERI_CRG_RST5_SET_IP_RST_SLC_SCANDUMP_N_SHIFT                              18
#define PERI_CRG_RST5_CLR                          0x3084
#define PERI_CRG_RST5_CLR_IP_PRST_PERI_WDT2_N_SHIFT                                7
#define PERI_CRG_RST5_CLR_IP_PRST_PERI_WDT3_N_SHIFT                                8
#define PERI_CRG_RST5_CLR_IP_RST_PERI_TIMER5_N_SHIFT                               13
#define PERI_CRG_RST5_CLR_IP_RST_PERI_TIMER6_N_SHIFT                               14
#define PERI_CRG_RST5_CLR_IP_RST_PERI_TIMER7_N_SHIFT                               15
#define PERI_CRG_RST5_CLR_IP_PRST_PERI_IPC0_N_SHIFT                                16
#define PERI_CRG_RST5_CLR_IP_RST_UHA_REF_N_SHIFT                                   17
#define PERI_CRG_RST5_CLR_IP_RST_SLC_SCANDUMP_N_SHIFT                              18
#define PERI_CRG_RST5_READ                         0x3088
#define PERI_CRG_RST5_READ_IP_PRST_PERI_WDT2_N_SHIFT                               7
#define PERI_CRG_RST5_READ_IP_PRST_PERI_WDT2_N_MASK                                0x00000080
#define PERI_CRG_RST5_READ_IP_PRST_PERI_WDT3_N_SHIFT                               8
#define PERI_CRG_RST5_READ_IP_PRST_PERI_WDT3_N_MASK                                0x00000100
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER5_N_SHIFT                              13
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER5_N_MASK                               0x00002000
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER6_N_SHIFT                              14
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER6_N_MASK                               0x00004000
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER7_N_SHIFT                              15
#define PERI_CRG_RST5_READ_IP_RST_PERI_TIMER7_N_MASK                               0x00008000
#define PERI_CRG_RST5_READ_IP_PRST_PERI_IPC0_N_SHIFT                               16
#define PERI_CRG_RST5_READ_IP_PRST_PERI_IPC0_N_MASK                                0x00010000
#define PERI_CRG_RST5_READ_IP_RST_UHA_REF_N_SHIFT                                  17
#define PERI_CRG_RST5_READ_IP_RST_UHA_REF_N_MASK                                   0x00020000
#define PERI_CRG_RST5_READ_IP_RST_SLC_SCANDUMP_N_SHIFT                             18
#define PERI_CRG_RST5_READ_IP_RST_SLC_SCANDUMP_N_MASK                              0x00040000
#define PERI_CRG_RST6_SET                          0x3090
#define PERI_CRG_RST6_SET_IP_PRST_XRCC_ABRG_N_SHIFT                                0
#define PERI_CRG_RST6_SET_IP_RST_XRCC_WRAPKM_N_SHIFT                               1
#define PERI_CRG_RST6_SET_IP_RST_XRCC_TRNG_N_SHIFT                                 2
#define PERI_CRG_RST6_SET_IP_RST_XRCC_SCESEC_N_SHIFT                               3
#define PERI_CRG_RST6_SET_IP_RST_XRDC_N_SHIFT                                      4
#define PERI_CRG_RST6_CLR                          0x3094
#define PERI_CRG_RST6_CLR_IP_PRST_XRCC_ABRG_N_SHIFT                                0
#define PERI_CRG_RST6_CLR_IP_RST_XRCC_WRAPKM_N_SHIFT                               1
#define PERI_CRG_RST6_CLR_IP_RST_XRCC_TRNG_N_SHIFT                                 2
#define PERI_CRG_RST6_CLR_IP_RST_XRCC_SCESEC_N_SHIFT                               3
#define PERI_CRG_RST6_CLR_IP_RST_XRDC_N_SHIFT                                      4
#define PERI_CRG_RST6_READ                         0x3098
#define PERI_CRG_RST6_READ_IP_PRST_XRCC_ABRG_N_SHIFT                               0
#define PERI_CRG_RST6_READ_IP_PRST_XRCC_ABRG_N_MASK                                0x00000001
#define PERI_CRG_RST6_READ_IP_RST_XRCC_WRAPKM_N_SHIFT                              1
#define PERI_CRG_RST6_READ_IP_RST_XRCC_WRAPKM_N_MASK                               0x00000002
#define PERI_CRG_RST6_READ_IP_RST_XRCC_TRNG_N_SHIFT                                2
#define PERI_CRG_RST6_READ_IP_RST_XRCC_TRNG_N_MASK                                 0x00000004
#define PERI_CRG_RST6_READ_IP_RST_XRCC_SCESEC_N_SHIFT                              3
#define PERI_CRG_RST6_READ_IP_RST_XRCC_SCESEC_N_MASK                               0x00000008
#define PERI_CRG_RST6_READ_IP_RST_XRDC_N_SHIFT                                     4
#define PERI_CRG_RST6_READ_IP_RST_XRDC_N_MASK                                      0x00000010
#define PERI_CRG_RST7_SET                          0x30a0
#define PERI_CRG_RST7_SET_IP_RST_MEDIA2_SUBCHIP_DJTAG_N_SHIFT                      2
#define PERI_CRG_RST7_SET_IP_RST_NPU_SUBSYS_DAP_N_SHIFT                            3
#define PERI_CRG_RST7_SET_IP_RST_MAINBUS_NPU_SUBCHIP_N_SHIFT                       4
#define PERI_CRG_RST7_SET_IP_RST_NPU_SUBCHIP_DAP_N_SHIFT                           5
#define PERI_CRG_RST7_SET_IP_PRST_HSS1_DBG_N_SHIFT                                 6
#define PERI_CRG_RST7_SET_IP_RST_PERI_WDT2_N_SHIFT                                 14
#define PERI_CRG_RST7_SET_IP_RST_PERI_WDT3_N_SHIFT                                 15
#define PERI_CRG_RST7_CLR                          0x30a4
#define PERI_CRG_RST7_CLR_IP_RST_MEDIA2_SUBCHIP_DJTAG_N_SHIFT                      2
#define PERI_CRG_RST7_CLR_IP_RST_NPU_SUBSYS_DAP_N_SHIFT                            3
#define PERI_CRG_RST7_CLR_IP_RST_MAINBUS_NPU_SUBCHIP_N_SHIFT                       4
#define PERI_CRG_RST7_CLR_IP_RST_NPU_SUBCHIP_DAP_N_SHIFT                           5
#define PERI_CRG_RST7_CLR_IP_PRST_HSS1_DBG_N_SHIFT                                 6
#define PERI_CRG_RST7_CLR_IP_RST_PERI_WDT2_N_SHIFT                                 14
#define PERI_CRG_RST7_CLR_IP_RST_PERI_WDT3_N_SHIFT                                 15
#define PERI_CRG_RST7_READ                         0x30a8
#define PERI_CRG_RST7_READ_IP_RST_MEDIA2_SUBCHIP_DJTAG_N_SHIFT                     2
#define PERI_CRG_RST7_READ_IP_RST_MEDIA2_SUBCHIP_DJTAG_N_MASK                      0x00000004
#define PERI_CRG_RST7_READ_IP_RST_NPU_SUBSYS_DAP_N_SHIFT                           3
#define PERI_CRG_RST7_READ_IP_RST_NPU_SUBSYS_DAP_N_MASK                            0x00000008
#define PERI_CRG_RST7_READ_IP_RST_MAINBUS_NPU_SUBCHIP_N_SHIFT                      4
#define PERI_CRG_RST7_READ_IP_RST_MAINBUS_NPU_SUBCHIP_N_MASK                       0x00000010
#define PERI_CRG_RST7_READ_IP_RST_NPU_SUBCHIP_DAP_N_SHIFT                          5
#define PERI_CRG_RST7_READ_IP_RST_NPU_SUBCHIP_DAP_N_MASK                           0x00000020
#define PERI_CRG_RST7_READ_IP_PRST_HSS1_DBG_N_SHIFT                                6
#define PERI_CRG_RST7_READ_IP_PRST_HSS1_DBG_N_MASK                                 0x00000040
#define PERI_CRG_RST7_READ_IP_RST_PERI_WDT2_N_SHIFT                                14
#define PERI_CRG_RST7_READ_IP_RST_PERI_WDT2_N_MASK                                 0x00004000
#define PERI_CRG_RST7_READ_IP_RST_PERI_WDT3_N_SHIFT                                15
#define PERI_CRG_RST7_READ_IP_RST_PERI_WDT3_N_MASK                                 0x00008000
#define PERI_CRG_RST8_SET                          0x30b0
#define PERI_CRG_RST8_SET_IP_RST_PPLL0_LOGIC_N_SHIFT                               0
#define PERI_CRG_RST8_SET_IP_RST_PPLL1_LOGIC_N_SHIFT                               1
#define PERI_CRG_RST8_SET_IP_RST_PPLL2_LOGIC_N_SHIFT                               2
#define PERI_CRG_RST8_SET_IP_RST_PPLL3_LOGIC_N_SHIFT                               3
#define PERI_CRG_RST8_SET_IP_RST_GPLL_LOGIC_N_SHIFT                                4
#define PERI_CRG_RST8_SET_IP_RST_DDRPPLL0_LOGIC_N_SHIFT                            5
#define PERI_CRG_RST8_SET_IP_RST_DDRPPLL1_LOGIC_N_SHIFT                            6
#define PERI_CRG_RST8_SET_IP_RST_SSMOD_GPLL_N_SHIFT                                11
#define PERI_CRG_RST8_SET_IP_RST_SSMOD_DDRPPLL0_N_SHIFT                            12
#define PERI_CRG_RST8_SET_IP_RST_SSMOD_DDRPPLL1_N_SHIFT                            13
#define PERI_CRG_RST8_SET_IP_RST_BROADCAST_N_SHIFT                                 21
#define PERI_CRG_RST8_CLR                          0x30b4
#define PERI_CRG_RST8_CLR_IP_RST_PPLL0_LOGIC_N_SHIFT                               0
#define PERI_CRG_RST8_CLR_IP_RST_PPLL1_LOGIC_N_SHIFT                               1
#define PERI_CRG_RST8_CLR_IP_RST_PPLL2_LOGIC_N_SHIFT                               2
#define PERI_CRG_RST8_CLR_IP_RST_PPLL3_LOGIC_N_SHIFT                               3
#define PERI_CRG_RST8_CLR_IP_RST_GPLL_LOGIC_N_SHIFT                                4
#define PERI_CRG_RST8_CLR_IP_RST_DDRPPLL0_LOGIC_N_SHIFT                            5
#define PERI_CRG_RST8_CLR_IP_RST_DDRPPLL1_LOGIC_N_SHIFT                            6
#define PERI_CRG_RST8_CLR_IP_RST_SSMOD_GPLL_N_SHIFT                                11
#define PERI_CRG_RST8_CLR_IP_RST_SSMOD_DDRPPLL0_N_SHIFT                            12
#define PERI_CRG_RST8_CLR_IP_RST_SSMOD_DDRPPLL1_N_SHIFT                            13
#define PERI_CRG_RST8_CLR_IP_RST_BROADCAST_N_SHIFT                                 21
#define PERI_CRG_RST8_READ                         0x30b8
#define PERI_CRG_RST8_READ_IP_RST_PPLL0_LOGIC_N_SHIFT                              0
#define PERI_CRG_RST8_READ_IP_RST_PPLL0_LOGIC_N_MASK                               0x00000001
#define PERI_CRG_RST8_READ_IP_RST_PPLL1_LOGIC_N_SHIFT                              1
#define PERI_CRG_RST8_READ_IP_RST_PPLL1_LOGIC_N_MASK                               0x00000002
#define PERI_CRG_RST8_READ_IP_RST_PPLL2_LOGIC_N_SHIFT                              2
#define PERI_CRG_RST8_READ_IP_RST_PPLL2_LOGIC_N_MASK                               0x00000004
#define PERI_CRG_RST8_READ_IP_RST_PPLL3_LOGIC_N_SHIFT                              3
#define PERI_CRG_RST8_READ_IP_RST_PPLL3_LOGIC_N_MASK                               0x00000008
#define PERI_CRG_RST8_READ_IP_RST_GPLL_LOGIC_N_SHIFT                               4
#define PERI_CRG_RST8_READ_IP_RST_GPLL_LOGIC_N_MASK                                0x00000010
#define PERI_CRG_RST8_READ_IP_RST_DDRPPLL0_LOGIC_N_SHIFT                           5
#define PERI_CRG_RST8_READ_IP_RST_DDRPPLL0_LOGIC_N_MASK                            0x00000020
#define PERI_CRG_RST8_READ_IP_RST_DDRPPLL1_LOGIC_N_SHIFT                           6
#define PERI_CRG_RST8_READ_IP_RST_DDRPPLL1_LOGIC_N_MASK                            0x00000040
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_GPLL_N_SHIFT                               11
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_GPLL_N_MASK                                0x00000800
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_DDRPPLL0_N_SHIFT                           12
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_DDRPPLL0_N_MASK                            0x00001000
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_DDRPPLL1_N_SHIFT                           13
#define PERI_CRG_RST8_READ_IP_RST_SSMOD_DDRPPLL1_N_MASK                            0x00002000
#define PERI_CRG_RST8_READ_IP_RST_BROADCAST_N_SHIFT                                21
#define PERI_CRG_RST8_READ_IP_RST_BROADCAST_N_MASK                                 0x00200000
#define PERI_CRG_RST9_SET                          0x30c0
#define PERI_CRG_RST9_SET_IP_RST_DEBUG_N_SHIFT                                     12
#define PERI_CRG_RST9_SET_IP_RST_NPU_SUBCHIP_N_SHIFT                               16
#define PERI_CRG_RST9_SET_IP_RST_MAINBUS_N_SHIFT                                   17
#define PERI_CRG_RST9_SET_IP_RST_SYSBUS_N_SHIFT                                    18
#define PERI_CRG_RST9_SET_IP_RST_CFGBUS_N_SHIFT                                    19
#define PERI_CRG_RST9_SET_IP_RST_SLC_N_SHIFT                                       20
#define PERI_CRG_RST9_CLR                          0x30c4
#define PERI_CRG_RST9_CLR_IP_RST_DEBUG_N_SHIFT                                     12
#define PERI_CRG_RST9_CLR_IP_RST_NPU_SUBCHIP_N_SHIFT                               16
#define PERI_CRG_RST9_CLR_IP_RST_MAINBUS_N_SHIFT                                   17
#define PERI_CRG_RST9_CLR_IP_RST_SYSBUS_N_SHIFT                                    18
#define PERI_CRG_RST9_CLR_IP_RST_CFGBUS_N_SHIFT                                    19
#define PERI_CRG_RST9_CLR_IP_RST_SLC_N_SHIFT                                       20
#define PERI_CRG_RST9_READ                         0x30c8
#define PERI_CRG_RST9_READ_IP_RST_DEBUG_N_SHIFT                                    12
#define PERI_CRG_RST9_READ_IP_RST_DEBUG_N_MASK                                     0x00001000
#define PERI_CRG_RST9_READ_IP_RST_NPU_SUBCHIP_N_SHIFT                              16
#define PERI_CRG_RST9_READ_IP_RST_NPU_SUBCHIP_N_MASK                               0x00010000
#define PERI_CRG_RST9_READ_IP_RST_MAINBUS_N_SHIFT                                  17
#define PERI_CRG_RST9_READ_IP_RST_MAINBUS_N_MASK                                   0x00020000
#define PERI_CRG_RST9_READ_IP_RST_SYSBUS_N_SHIFT                                   18
#define PERI_CRG_RST9_READ_IP_RST_SYSBUS_N_MASK                                    0x00040000
#define PERI_CRG_RST9_READ_IP_RST_CFGBUS_N_SHIFT                                   19
#define PERI_CRG_RST9_READ_IP_RST_CFGBUS_N_MASK                                    0x00080000
#define PERI_CRG_RST9_READ_IP_RST_SLC_N_SHIFT                                      20
#define PERI_CRG_RST9_READ_IP_RST_SLC_N_MASK                                       0x00100000
#define PERI_CRG_RST10_SET                         0x30d0
#define PERI_CRG_RST10_SET_IP_RST_CPU_BUS_N_SHIFT                                  0
#define PERI_CRG_RST10_SET_IP_RST_XCTRL_DDR_N_SHIFT                                1
#define PERI_CRG_RST10_SET_IP_RST_XCTRL_CPU_N_SHIFT                                2
#define PERI_CRG_RST10_SET_IP_RST_MEDIA2_N_SHIFT                                   5
#define PERI_CRG_RST10_SET_IP_RST_MEDIA1_N_SHIFT                                   6
#define PERI_CRG_RST10_SET_IP_RST_NPU_N_SHIFT                                      7
#define PERI_CRG_RST10_SET_IP_RST_GPU_N_SHIFT                                      8
#define PERI_CRG_RST10_SET_IP_RST_CPU_N_SHIFT                                      9
#define PERI_CRG_RST10_SET_IP_RST_XCTRL_DDR_CRG_N_SHIFT                            10
#define PERI_CRG_RST10_SET_IP_RST_XCTRL_CPU_CRG_N_SHIFT                            11
#define PERI_CRG_RST10_SET_IP_RST_SATCOM_CRG_N_SHIFT                               12
#define PERI_CRG_RST10_SET_IP_RST_SATCOM_N_SHIFT                                   13
#define PERI_CRG_RST10_SET_IP_RST_SLCR_CRG_N_SHIFT                                 14
#define PERI_CRG_RST10_SET_IP_RST_MEDIA2_CRG_N_SHIFT                               15
#define PERI_CRG_RST10_SET_IP_RST_MEDIA1_CRG_N_SHIFT                               16
#define PERI_CRG_RST10_SET_IP_RST_NPU_CRG_N_SHIFT                                  17
#define PERI_CRG_RST10_SET_IP_RST_GPU_CRG_N_SHIFT                                  18
#define PERI_CRG_RST10_SET_IP_RST_CPU_CRG_N_SHIFT                                  19
#define PERI_CRG_RST10_SET_IP_RST_XRDC_CRG_N_SHIFT                                 20
#define PERI_CRG_RST10_SET_IP_RST_SLCL_CRG_N_SHIFT                                 21
#define PERI_CRG_RST10_SET_IP_RST_DDR_CRG_N_SHIFT                                  22
#define PERI_CRG_RST10_SET_IP_RST_DDR_N_SHIFT                                      23
#define PERI_CRG_RST10_SET_IP_RST_DDR_CDB_SLV_N_SHIFT                              24
#define PERI_CRG_RST10_SET_IP_RST_MEDIA1_SUBCHIP_CRG_N_SHIFT                       25
#define PERI_CRG_RST10_SET_IP_RST_NPU_SUBCHIP_CRG_N_SHIFT                          26
#define PERI_CRG_RST10_SET_IP_RST_GPU_SUBCHIP_CRG_N_SHIFT                          27
#define PERI_CRG_RST10_SET_IP_RST_CPU_SUBCHIP_CRG_N_SHIFT                          28
#define PERI_CRG_RST10_SET_IP_RST_MEDIA2_SUBCHIP_N_SHIFT                           29
#define PERI_CRG_RST10_SET_IP_RST_MEDIA1_SUBCHIP_N_SHIFT                           30
#define PERI_CRG_RST10_SET_IP_RST_MEDIA2_SUBCHIP_CRG_N_SHIFT                       31
#define PERI_CRG_RST10_CLR                         0x30d4
#define PERI_CRG_RST10_CLR_IP_RST_CPU_BUS_N_SHIFT                                  0
#define PERI_CRG_RST10_CLR_IP_RST_XCTRL_DDR_N_SHIFT                                1
#define PERI_CRG_RST10_CLR_IP_RST_XCTRL_CPU_N_SHIFT                                2
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA2_N_SHIFT                                   5
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA1_N_SHIFT                                   6
#define PERI_CRG_RST10_CLR_IP_RST_NPU_N_SHIFT                                      7
#define PERI_CRG_RST10_CLR_IP_RST_GPU_N_SHIFT                                      8
#define PERI_CRG_RST10_CLR_IP_RST_CPU_N_SHIFT                                      9
#define PERI_CRG_RST10_CLR_IP_RST_XCTRL_DDR_CRG_N_SHIFT                            10
#define PERI_CRG_RST10_CLR_IP_RST_XCTRL_CPU_CRG_N_SHIFT                            11
#define PERI_CRG_RST10_CLR_IP_RST_SATCOM_CRG_N_SHIFT                               12
#define PERI_CRG_RST10_CLR_IP_RST_SATCOM_N_SHIFT                                   13
#define PERI_CRG_RST10_CLR_IP_RST_SLCR_CRG_N_SHIFT                                 14
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA2_CRG_N_SHIFT                               15
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA1_CRG_N_SHIFT                               16
#define PERI_CRG_RST10_CLR_IP_RST_NPU_CRG_N_SHIFT                                  17
#define PERI_CRG_RST10_CLR_IP_RST_GPU_CRG_N_SHIFT                                  18
#define PERI_CRG_RST10_CLR_IP_RST_CPU_CRG_N_SHIFT                                  19
#define PERI_CRG_RST10_CLR_IP_RST_XRDC_CRG_N_SHIFT                                 20
#define PERI_CRG_RST10_CLR_IP_RST_SLCL_CRG_N_SHIFT                                 21
#define PERI_CRG_RST10_CLR_IP_RST_DDR_CRG_N_SHIFT                                  22
#define PERI_CRG_RST10_CLR_IP_RST_DDR_N_SHIFT                                      23
#define PERI_CRG_RST10_CLR_IP_RST_DDR_CDB_SLV_N_SHIFT                              24
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA1_SUBCHIP_CRG_N_SHIFT                       25
#define PERI_CRG_RST10_CLR_IP_RST_NPU_SUBCHIP_CRG_N_SHIFT                          26
#define PERI_CRG_RST10_CLR_IP_RST_GPU_SUBCHIP_CRG_N_SHIFT                          27
#define PERI_CRG_RST10_CLR_IP_RST_CPU_SUBCHIP_CRG_N_SHIFT                          28
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA2_SUBCHIP_N_SHIFT                           29
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA1_SUBCHIP_N_SHIFT                           30
#define PERI_CRG_RST10_CLR_IP_RST_MEDIA2_SUBCHIP_CRG_N_SHIFT                       31
#define PERI_CRG_RST10_READ                        0x30d8
#define PERI_CRG_RST10_READ_IP_RST_CPU_BUS_N_SHIFT                                 0
#define PERI_CRG_RST10_READ_IP_RST_CPU_BUS_N_MASK                                  0x00000001
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_DDR_N_SHIFT                               1
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_DDR_N_MASK                                0x00000002
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_CPU_N_SHIFT                               2
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_CPU_N_MASK                                0x00000004
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_N_SHIFT                                  5
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_N_MASK                                   0x00000020
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_N_SHIFT                                  6
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_N_MASK                                   0x00000040
#define PERI_CRG_RST10_READ_IP_RST_NPU_N_SHIFT                                     7
#define PERI_CRG_RST10_READ_IP_RST_NPU_N_MASK                                      0x00000080
#define PERI_CRG_RST10_READ_IP_RST_GPU_N_SHIFT                                     8
#define PERI_CRG_RST10_READ_IP_RST_GPU_N_MASK                                      0x00000100
#define PERI_CRG_RST10_READ_IP_RST_CPU_N_SHIFT                                     9
#define PERI_CRG_RST10_READ_IP_RST_CPU_N_MASK                                      0x00000200
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_DDR_CRG_N_SHIFT                           10
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_DDR_CRG_N_MASK                            0x00000400
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_CPU_CRG_N_SHIFT                           11
#define PERI_CRG_RST10_READ_IP_RST_XCTRL_CPU_CRG_N_MASK                            0x00000800
#define PERI_CRG_RST10_READ_IP_RST_SATCOM_CRG_N_SHIFT                              12
#define PERI_CRG_RST10_READ_IP_RST_SATCOM_CRG_N_MASK                               0x00001000
#define PERI_CRG_RST10_READ_IP_RST_SATCOM_N_SHIFT                                  13
#define PERI_CRG_RST10_READ_IP_RST_SATCOM_N_MASK                                   0x00002000
#define PERI_CRG_RST10_READ_IP_RST_SLCR_CRG_N_SHIFT                                14
#define PERI_CRG_RST10_READ_IP_RST_SLCR_CRG_N_MASK                                 0x00004000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_CRG_N_SHIFT                              15
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_CRG_N_MASK                               0x00008000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_CRG_N_SHIFT                              16
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_CRG_N_MASK                               0x00010000
#define PERI_CRG_RST10_READ_IP_RST_NPU_CRG_N_SHIFT                                 17
#define PERI_CRG_RST10_READ_IP_RST_NPU_CRG_N_MASK                                  0x00020000
#define PERI_CRG_RST10_READ_IP_RST_GPU_CRG_N_SHIFT                                 18
#define PERI_CRG_RST10_READ_IP_RST_GPU_CRG_N_MASK                                  0x00040000
#define PERI_CRG_RST10_READ_IP_RST_CPU_CRG_N_SHIFT                                 19
#define PERI_CRG_RST10_READ_IP_RST_CPU_CRG_N_MASK                                  0x00080000
#define PERI_CRG_RST10_READ_IP_RST_XRDC_CRG_N_SHIFT                                20
#define PERI_CRG_RST10_READ_IP_RST_XRDC_CRG_N_MASK                                 0x00100000
#define PERI_CRG_RST10_READ_IP_RST_SLCL_CRG_N_SHIFT                                21
#define PERI_CRG_RST10_READ_IP_RST_SLCL_CRG_N_MASK                                 0x00200000
#define PERI_CRG_RST10_READ_IP_RST_DDR_CRG_N_SHIFT                                 22
#define PERI_CRG_RST10_READ_IP_RST_DDR_CRG_N_MASK                                  0x00400000
#define PERI_CRG_RST10_READ_IP_RST_DDR_N_SHIFT                                     23
#define PERI_CRG_RST10_READ_IP_RST_DDR_N_MASK                                      0x00800000
#define PERI_CRG_RST10_READ_IP_RST_DDR_CDB_SLV_N_SHIFT                             24
#define PERI_CRG_RST10_READ_IP_RST_DDR_CDB_SLV_N_MASK                              0x01000000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_SUBCHIP_CRG_N_SHIFT                      25
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_SUBCHIP_CRG_N_MASK                       0x02000000
#define PERI_CRG_RST10_READ_IP_RST_NPU_SUBCHIP_CRG_N_SHIFT                         26
#define PERI_CRG_RST10_READ_IP_RST_NPU_SUBCHIP_CRG_N_MASK                          0x04000000
#define PERI_CRG_RST10_READ_IP_RST_GPU_SUBCHIP_CRG_N_SHIFT                         27
#define PERI_CRG_RST10_READ_IP_RST_GPU_SUBCHIP_CRG_N_MASK                          0x08000000
#define PERI_CRG_RST10_READ_IP_RST_CPU_SUBCHIP_CRG_N_SHIFT                         28
#define PERI_CRG_RST10_READ_IP_RST_CPU_SUBCHIP_CRG_N_MASK                          0x10000000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_SUBCHIP_N_SHIFT                          29
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_SUBCHIP_N_MASK                           0x20000000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_SUBCHIP_N_SHIFT                          30
#define PERI_CRG_RST10_READ_IP_RST_MEDIA1_SUBCHIP_N_MASK                           0x40000000
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_SUBCHIP_CRG_N_SHIFT                      31
#define PERI_CRG_RST10_READ_IP_RST_MEDIA2_SUBCHIP_CRG_N_MASK                       0x80000000
#define PERI_CRG_CLKDIV5                           0x3100
#define PERI_CRG_CLKDIV5_DIV_CLK_MAINBUS_DATA_LPPLL_SHIFT                          0
#define PERI_CRG_CLKDIV5_DIV_CLK_MAINBUS_DATA_LPPLL_MASK                           0x0000003f
#define PERI_CRG_CLKDIV5_DIV_CLK_MAINBUS_DATA_GPLL_SHIFT                           6
#define PERI_CRG_CLKDIV5_DIV_CLK_MAINBUS_DATA_GPLL_MASK                            0x00000fc0
#define PERI_CRG_CLKDIV5_SC_GT_CLK_MAINBUS_DATA_LPPLL_DIV_SHIFT                    12
#define PERI_CRG_CLKDIV5_SC_GT_CLK_MAINBUS_DATA_LPPLL_DIV_MASK                     0x00001000
#define PERI_CRG_CLKDIV5_SC_GT_CLK_MAINBUS_DATA_GPLL_DIV_SHIFT                     13
#define PERI_CRG_CLKDIV5_SC_GT_CLK_MAINBUS_DATA_GPLL_DIV_MASK                      0x00002000
#define PERI_CRG_CLKDIV6                           0x3104
#define PERI_CRG_CLKDIV6_DIV_CLK_SYSBUS_DATA_LPPLL_SHIFT                           0
#define PERI_CRG_CLKDIV6_DIV_CLK_SYSBUS_DATA_LPPLL_MASK                            0x0000003f
#define PERI_CRG_CLKDIV6_DIV_CLK_XRCC_TRNG_DIV8_SHIFT                              6
#define PERI_CRG_CLKDIV6_DIV_CLK_XRCC_TRNG_DIV8_MASK                               0x00000fc0
#define PERI_CRG_CLKDIV6_SC_GT_CLK_SYSBUS_DATA_LPPLL_DIV_SHIFT                     12
#define PERI_CRG_CLKDIV6_SC_GT_CLK_SYSBUS_DATA_LPPLL_DIV_MASK                      0x00001000
#define PERI_CRG_CLKDIV6_SC_GT_CLK_XRCC_TRNG_DIV8_SHIFT                            13
#define PERI_CRG_CLKDIV6_SC_GT_CLK_XRCC_TRNG_DIV8_MASK                             0x00002000
#define PERI_CRG_CLKDIV7                           0x3108
#define PERI_CRG_CLKDIV7_DIV_CLK_SYSBUS_DATA_GPLL_SHIFT                            0
#define PERI_CRG_CLKDIV7_DIV_CLK_SYSBUS_DATA_GPLL_MASK                             0x0000003f
#define PERI_CRG_CLKDIV7_DIV_CLK_CFGBUS_GPLL_SHIFT                                 6
#define PERI_CRG_CLKDIV7_DIV_CLK_CFGBUS_GPLL_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV7_SC_GT_CLK_SYSBUS_DATA_GPLL_DIV_SHIFT                      12
#define PERI_CRG_CLKDIV7_SC_GT_CLK_SYSBUS_DATA_GPLL_DIV_MASK                       0x00001000
#define PERI_CRG_CLKDIV7_SC_GT_CLK_CFGBUS_GPLL_SHIFT                               13
#define PERI_CRG_CLKDIV7_SC_GT_CLK_CFGBUS_GPLL_MASK                                0x00002000
#define PERI_CRG_CLKDIV8                           0x310c
#define PERI_CRG_CLKDIV8_DIV_CLK_CFGBUS_LPPLL_SHIFT                                6
#define PERI_CRG_CLKDIV8_DIV_CLK_CFGBUS_LPPLL_MASK                                 0x00000fc0
#define PERI_CRG_CLKDIV8_SC_GT_CLK_CFGBUS_LPPLL_SHIFT                              13
#define PERI_CRG_CLKDIV8_SC_GT_CLK_CFGBUS_LPPLL_MASK                               0x00002000
#define PERI_CRG_CLKDIV16                          0x3124
#define PERI_CRG_CLKDIV16_DIV_CLK_UHA_REF_SHIFT                                    0
#define PERI_CRG_CLKDIV16_DIV_CLK_UHA_REF_MASK                                     0x0000003f
#define PERI_CRG_CLKDIV16_DIV_CLK_SYSMEM_DIV_SHIFT                                 6
#define PERI_CRG_CLKDIV16_DIV_CLK_SYSMEM_DIV_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV16_SC_GT_CLK_UHA_REF_SHIFT                                  13
#define PERI_CRG_CLKDIV16_SC_GT_CLK_UHA_REF_MASK                                   0x00002000
#define PERI_CRG_CLKDIV17                          0x3134
#define PERI_CRG_CLKDIV17_DIV_CLK_DEBUG_APB_SHIFT                                  0
#define PERI_CRG_CLKDIV17_DIV_CLK_DEBUG_APB_MASK                                   0x0000003f
#define PERI_CRG_CLKDIV17_DIV_CLK_SCANDUMP_SHIFT                                   6
#define PERI_CRG_CLKDIV17_DIV_CLK_SCANDUMP_MASK                                    0x00000fc0
#define PERI_CRG_CLKDIV17_SC_GT_CLK_DEBUG_APB_SHIFT                                12
#define PERI_CRG_CLKDIV17_SC_GT_CLK_DEBUG_APB_MASK                                 0x00001000
#define PERI_CRG_CLKDIV18                          0x3138
#define PERI_CRG_CLKDIV19                          0x313c
#define PERI_CRG_CLKDIV19_DIV_CLK_DEBUG_TRACE_SHIFT                                0
#define PERI_CRG_CLKDIV19_DIV_CLK_DEBUG_TRACE_MASK                                 0x0000003f
#define PERI_CRG_CLKDIV19_DIV_CLK_XCTRL_DDR_SHIFT                                  6
#define PERI_CRG_CLKDIV19_DIV_CLK_XCTRL_DDR_MASK                                   0x00000fc0
#define PERI_CRG_CLKDIV19_SC_GT_CLK_DEBUG_TRACE_SHIFT                              12
#define PERI_CRG_CLKDIV19_SC_GT_CLK_DEBUG_TRACE_MASK                               0x00001000
#define PERI_CRG_CLKDIV19_SC_GT_CLK_XCTRL_DDR_SHIFT                                13
#define PERI_CRG_CLKDIV19_SC_GT_CLK_XCTRL_DDR_MASK                                 0x00002000
#define PERI_CRG_CLKDIV20                          0x3140
#define PERI_CRG_CLKDIV20_DIV_CLK_XCTRL_CPU_SHIFT                                  0
#define PERI_CRG_CLKDIV20_DIV_CLK_XCTRL_CPU_MASK                                   0x0000003f
#define PERI_CRG_CLKDIV20_SC_GT_CLK_XCTRL_CPU_SHIFT                                12
#define PERI_CRG_CLKDIV20_SC_GT_CLK_XCTRL_CPU_MASK                                 0x00001000
#define PERI_CRG_CLKDIV22                          0x3148
#define PERI_CRG_CLKDIV22_DIV_CLK_HSS2_GPLL_SHIFT                                  0
#define PERI_CRG_CLKDIV22_DIV_CLK_HSS2_GPLL_MASK                                   0x0000003f
#define PERI_CRG_CLKDIV22_DIV_CLK_HSS2_LPPLL_SHIFT                                 6
#define PERI_CRG_CLKDIV22_DIV_CLK_HSS2_LPPLL_MASK                                  0x00000fc0
#define PERI_CRG_CLKDIV22_SC_GT_CLK_HSS2_GPLL_DIV_SHIFT                            12
#define PERI_CRG_CLKDIV22_SC_GT_CLK_HSS2_GPLL_DIV_MASK                             0x00001000
#define PERI_CRG_CLKDIV22_SC_GT_CLK_HSS2_LPPLL_DIV_SHIFT                           13
#define PERI_CRG_CLKDIV22_SC_GT_CLK_HSS2_LPPLL_DIV_MASK                            0x00002000
#define PERI_CRG_CLKDIV27                          0x315c
#define PERI_CRG_CLKDIV27_DIV_CLK_CPU_BUS_SHIFT                                    0
#define PERI_CRG_CLKDIV27_DIV_CLK_CPU_BUS_MASK                                     0x0000003f
#define PERI_CRG_CLKDIV27_SC_GT_CLK_CPU_BUS_SHIFT                                  12
#define PERI_CRG_CLKDIV27_SC_GT_CLK_CPU_BUS_MASK                                   0x00001000
#define PERI_CRG_CLKDIV29                          0x3170
#define PERI_CRG_CLKDIV29_SEL_CLK_MAINBUS_DATA_SHIFT                               2
#define PERI_CRG_CLKDIV29_SEL_CLK_MAINBUS_DATA_MASK                                0x0000000c
#define PERI_CRG_CLKDIV29_SEL_CLK_SYSBUS_DATA_SHIFT                                6
#define PERI_CRG_CLKDIV29_SEL_CLK_SYSBUS_DATA_MASK                                 0x000000c0
#define PERI_CRG_CLKDIV29_SEL_CLK_UHA_REF_SHIFT                                    9
#define PERI_CRG_CLKDIV29_SEL_CLK_UHA_REF_MASK                                     0x00000200
#define PERI_CRG_CLKDIV29_SEL_CLK_CFGBUS_SHIFT                                     10
#define PERI_CRG_CLKDIV29_SEL_CLK_CFGBUS_MASK                                      0x00000c00
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER4_SHIFT                                12
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER4_MASK                                 0x00001000
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER5_SHIFT                                13
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER5_MASK                                 0x00002000
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER6_SHIFT                                14
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER6_MASK                                 0x00004000
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER7_SHIFT                                15
#define PERI_CRG_CLKDIV29_SEL_CLK_PERI_TIMER7_MASK                                 0x00008000
#define PERI_CRG_CLKDIV30                          0x3174
#define PERI_CRG_CLKDIV30_SEL_CLK_IP_SW_SHIFT                                      1
#define PERI_CRG_CLKDIV30_SEL_CLK_IP_SW_MASK                                       0x00000006
#define PERI_CRG_CLKDIV30_SEL_CLK_UART4_SHIFT                                      3
#define PERI_CRG_CLKDIV30_SEL_CLK_UART4_MASK                                       0x00000008
#define PERI_CRG_CLKDIV30_SEL_CLK_QSPI9_SHIFT                                      4
#define PERI_CRG_CLKDIV30_SEL_CLK_QSPI9_MASK                                       0x00000030
#define PERI_CRG_CLKDIV30_SEL_CLK_MAINBUS_DATA_GPLL_SHIFT                          6
#define PERI_CRG_CLKDIV30_SEL_CLK_MAINBUS_DATA_GPLL_MASK                           0x000003c0
#define PERI_CRG_CLKDIV30_SEL_CLK_SYSBUS_DATA_GPLL_SHIFT                           12
#define PERI_CRG_CLKDIV30_SEL_CLK_SYSBUS_DATA_GPLL_MASK                            0x0000f000
#define PERI_CRG_CLKDIV31                          0x3178
#define PERI_CRG_CLKDIV31_SEL_CLK_DEBUG_APB_SHIFT                                  2
#define PERI_CRG_CLKDIV31_SEL_CLK_DEBUG_APB_MASK                                   0x0000000c
#define PERI_CRG_CLKDIV31_SEL_CLK_DEBUG_TRACE_SHIFT                                6
#define PERI_CRG_CLKDIV31_SEL_CLK_DEBUG_TRACE_MASK                                 0x000000c0
#define PERI_CRG_CLKDIV31_SEL_CLK_XCTRL_DDR_SHIFT                                  8
#define PERI_CRG_CLKDIV31_SEL_CLK_XCTRL_DDR_MASK                                   0x00000300
#define PERI_CRG_CLKDIV31_SEL_CLK_XCTRL_CPU_SHIFT                                  10
#define PERI_CRG_CLKDIV31_SEL_CLK_XCTRL_CPU_MASK                                   0x00000c00
#define PERI_CRG_CLKDIV31_SEL_PCLK_CRG_PERI_SHIFT                                  12
#define PERI_CRG_CLKDIV31_SEL_PCLK_CRG_PERI_MASK                                   0x00003000
#define PERI_CRG_CLKDIV31_SEL_CLK_CPU_BUS_SHIFT                                    14
#define PERI_CRG_CLKDIV31_SEL_CLK_CPU_BUS_MASK                                     0x0000c000
#define PERI_CRG_CLKDIV32                          0x317c
#define PERI_CRG_CLKDIV32_SEL_CLK_HSS2_SHIFT                                       2
#define PERI_CRG_CLKDIV32_SEL_CLK_HSS2_MASK                                        0x0000000c
#define PERI_CRG_CLKDIV32_SEL_CLK_HSS2_SDIO_SHIFT                                  5
#define PERI_CRG_CLKDIV32_SEL_CLK_HSS2_SDIO_MASK                                   0x00000020
#define PERI_CRG_CLKDIV32_SEL_CLK_DDR_DFICLK_SHIFT                                 6
#define PERI_CRG_CLKDIV32_SEL_CLK_DDR_DFICLK_MASK                                  0x000003c0
#define PERI_CRG_PERICTRL0                         0x31a0
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_MAINBUS_DATA_BYPASS_SHIFT                 0
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_MAINBUS_DATA_BYPASS_MASK                  0x00000001
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_SYSBUS_DATA_BYPASS_SHIFT                  1
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_SYSBUS_DATA_BYPASS_MASK                   0x00000002
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CSI_SYS_BYPASS_SHIFT                      3
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CSI_SYS_BYPASS_MASK                       0x00000008
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_XCTRL_DDR_BYPASS_SHIFT                    5
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_XCTRL_DDR_BYPASS_MASK                     0x00000020
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_XCTRL_CPU_BYPASS_SHIFT                    6
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_XCTRL_CPU_BYPASS_MASK                     0x00000040
#define PERI_CRG_PERICTRL0_SEL_SCTRL_PCLK_CRG_PERI_BYPASS_SHIFT                    7
#define PERI_CRG_PERICTRL0_SEL_SCTRL_PCLK_CRG_PERI_BYPASS_MASK                     0x00000080
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_HSS2_BYPASS_SHIFT                         9
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_HSS2_BYPASS_MASK                          0x00000200
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CPU_BUS_BYPASS_SHIFT                      10
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CPU_BUS_BYPASS_MASK                       0x00000400
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CFGBUS_BYPASS_SHIFT                       12
#define PERI_CRG_PERICTRL0_SEL_SCTRL_CLK_CFGBUS_BYPASS_MASK                        0x00001000
#define PERI_CRG_PERICTRL1                         0x31a4
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_MAINBUS_DATA_LPPLL_DIV_BYPASS_SHIFT    0
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_MAINBUS_DATA_LPPLL_DIV_BYPASS_MASK     0x00000001
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_SYSBUS_DATA_LPPLL_DIV_BYPASS_SHIFT     1
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_SYSBUS_DATA_LPPLL_DIV_BYPASS_MASK      0x00000002
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_CFGBUS_LPPLL_DIV_BYPASS_SHIFT          2
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_CFGBUS_LPPLL_DIV_BYPASS_MASK           0x00000004
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_PERI_BYPASS_SHIFT                3
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_PERI_BYPASS_MASK                 0x00000008
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_CPU_BYPASS_SHIFT                 4
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_CPU_BYPASS_MASK                  0x00000010
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_PERI_CFGBUS_BYPASS_SHIFT         5
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_LPPLL_PERI_CFGBUS_BYPASS_MASK          0x00000020
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_HSS2_LPPLL_DIV_BYPASS_SHIFT            6
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_HSS2_LPPLL_DIV_BYPASS_MASK             0x00000040
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_GPLL_LPIS_BYPASS_SHIFT                 7
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_GPLL_LPIS_BYPASS_MASK                  0x00000080
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_GPLL_PERI_BYPASS_SHIFT                 8
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_GPLL_PERI_BYPASS_MASK                  0x00000100
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_DDR_DFICLK_BYPASS_SHIFT                9
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_CLK_DDR_DFICLK_BYPASS_MASK                 0x00000200
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_PCLK_CRG_PERI_LPPLL_DIV_BYPASS_SHIFT       10
#define PERI_CRG_PERICTRL1_AUTOGT_SCTRL_PCLK_CRG_PERI_LPPLL_DIV_BYPASS_MASK        0x00000400
#define PERI_CRG_PERICTRL1_HW_DDR_DFICLK_GPLL_DIV_EN_BYPASS_SHIFT                  11
#define PERI_CRG_PERICTRL1_HW_DDR_DFICLK_GPLL_DIV_EN_BYPASS_MASK                   0x00000800
#define PERI_CRG_PERICTRL2                         0x31c0
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C0_BYPASS_SHIFT                           0
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C0_BYPASS_MASK                            0x00000001
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C1_BYPASS_SHIFT                           1
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C1_BYPASS_MASK                            0x00000002
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C2_BYPASS_SHIFT                           2
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C2_BYPASS_MASK                            0x00000004
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C3_BYPASS_SHIFT                           3
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C3_BYPASS_MASK                            0x00000008
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C4_BYPASS_SHIFT                           4
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_I3C4_BYPASS_MASK                            0x00000010
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI0_BYPASS_SHIFT                           5
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI0_BYPASS_MASK                            0x00000020
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI1_DMA_BYPASS_SHIFT                       6
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI1_DMA_BYPASS_MASK                        0x00000040
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI2_BYPASS_SHIFT                           7
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI2_BYPASS_MASK                            0x00000080
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI3_BYPASS_SHIFT                           8
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI3_BYPASS_MASK                            0x00000100
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI4_BYPASS_SHIFT                           9
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI4_BYPASS_MASK                            0x00000200
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI5_BYPASS_SHIFT                           10
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI5_BYPASS_MASK                            0x00000400
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI6_BYPASS_SHIFT                           11
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI6_BYPASS_MASK                            0x00000800
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI7_BYPASS_SHIFT                           12
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI7_BYPASS_MASK                            0x00001000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI8_BYPASS_SHIFT                           13
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_SPI8_BYPASS_MASK                            0x00002000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_QSPI9_BYPASS_SHIFT                          14
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_QSPI9_BYPASS_MASK                           0x00004000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP0_NS_BYPASS_SHIFT                   15
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP0_NS_BYPASS_MASK                    0x00008000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP1_NS_BYPASS_SHIFT                   16
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP1_NS_BYPASS_MASK                    0x00010000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP2_S_BYPASS_SHIFT                    17
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_GRP2_S_BYPASS_MASK                     0x00020000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_BYPASS_SHIFT                     18
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_BYPASS_MASK                      0x00040000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_IOCM_PERIR_BYPASS_SHIFT                     19
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_IOCM_PERIR_BYPASS_MASK                      0x00080000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_MASK_NS_BYPASS_SHIFT             20
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_MASK_NS_BYPASS_MASK              0x00100000
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_MASK_S_BYPASS_SHIFT              21
#define PERI_CRG_PERICTRL2_CLKRST_FLAG_GPIO_PERIR_MASK_S_BYPASS_MASK               0x00200000
#define PERI_CRG_PERICTRL3                         0x31c4
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PCTRL_BYPASS_SHIFT                          0
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PCTRL_BYPASS_MASK                           0x00000001
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC3_NS_BYPASS_SHIFT                   1
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC3_NS_BYPASS_MASK                    0x00000002
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC2_NS_BYPASS_SHIFT                   2
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC2_NS_BYPASS_MASK                    0x00000004
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC1_NS_BYPASS_SHIFT                   3
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC1_NS_BYPASS_MASK                    0x00000008
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC0_S_BYPASS_SHIFT                    4
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_IPC0_S_BYPASS_MASK                     0x00000010
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT3_BYPASS_SHIFT                      5
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT3_BYPASS_MASK                       0x00000020
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT2_BYPASS_SHIFT                      6
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT2_BYPASS_MASK                       0x00000040
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT1_BYPASS_SHIFT                      7
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT1_BYPASS_MASK                       0x00000080
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT0_BYPASS_SHIFT                      8
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_WDT0_BYPASS_MASK                       0x00000100
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_TIMER_S_BYPASS_SHIFT                   9
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_TIMER_S_BYPASS_MASK                    0x00000200
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_TIMER_NS_BYPASS_SHIFT                  10
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_TIMER_NS_BYPASS_MASK                   0x00000400
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SPINLOCK_BYPASS_SHIFT                  11
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SPINLOCK_BYPASS_MASK                   0x00000800
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DBG_DMA_BYPASS_SHIFT                        12
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DBG_DMA_BYPASS_MASK                         0x00001000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DBG_XRDC_BYPASS_SHIFT                       13
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DBG_XRDC_BYPASS_MASK                        0x00002000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SCECOMM_BYPASS_SHIFT                        14
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SCECOMM_BYPASS_MASK                         0x00004000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SCESEC_BYPASS_SHIFT                         15
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SCESEC_BYPASS_MASK                          0x00008000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_TRNG_BYPASS_SHIFT                           16
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_TRNG_BYPASS_MASK                            0x00010000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_WRAPKM_BYPASS_SHIFT                         17
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_WRAPKM_BYPASS_MASK                          0x00020000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_XRCP_BYPASS_SHIFT                           18
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_XRCP_BYPASS_MASK                            0x00040000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERF_CTRL_BYPASS_SHIFT                      19
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERF_CTRL_BYPASS_MASK                       0x00080000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_DCC_BYPASS_SHIFT                       20
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_DCC_BYPASS_MASK                        0x00100000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_XRCP_TPC_BYPASS_SHIFT                       21
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_XRCP_TPC_BYPASS_MASK                        0x00200000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA1_TPC_BYPASS_SHIFT                       22
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA1_TPC_BYPASS_MASK                        0x00400000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA0_TPC_BYPASS_SHIFT                       23
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA0_TPC_BYPASS_MASK                        0x00800000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA1_BYPASS_SHIFT                           24
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA1_BYPASS_MASK                            0x01000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA0_BYPASS_SHIFT                           25
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_DMA0_BYPASS_MASK                            0x02000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_LPIS2PERI_PCTRL_BYPASS_SHIFT                26
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_LPIS2PERI_PCTRL_BYPASS_MASK                 0x04000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_TCU_CORE_BYPASS_SHIFT                       27
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_TCU_CORE_BYPASS_MASK                        0x08000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SMMU_SC_BYPASS_SHIFT                        28
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_SMMU_SC_BYPASS_MASK                         0x10000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SYSDATA_BIST_BYPASS_SHIFT              29
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SYSDATA_BIST_BYPASS_MASK               0x20000000
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SYSCUB_BIST_BYPASS_SHIFT               30
#define PERI_CRG_PERICTRL3_CLKRST_FLAG_PERI_SYSCUB_BIST_BYPASS_MASK                0x40000000
#define PERI_CRG_PERICTRL4                         0x31c8
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_PWM1_BYPASS_SHIFT                           1
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_PWM1_BYPASS_MASK                            0x00000002
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_PWM0_BYPASS_SHIFT                           2
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_PWM0_BYPASS_MASK                            0x00000004
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART15_BYPASS_SHIFT                         3
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART15_BYPASS_MASK                          0x00000008
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART7_BYPASS_SHIFT                          4
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART7_BYPASS_MASK                           0x00000010
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART6_BYPASS_SHIFT                          5
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART6_BYPASS_MASK                           0x00000020
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART5_BYPASS_SHIFT                          6
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART5_BYPASS_MASK                           0x00000040
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART4_BYPASS_SHIFT                          7
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART4_BYPASS_MASK                           0x00000080
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART3_BYPASS_SHIFT                          8
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART3_BYPASS_MASK                           0x00000100
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART2_BYPASS_SHIFT                          9
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART2_BYPASS_MASK                           0x00000200
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART1_BYPASS_SHIFT                          10
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART1_BYPASS_MASK                           0x00000400
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART0_BYPASS_SHIFT                          11
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_UART0_BYPASS_MASK                           0x00000800
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C19_BYPASS_SHIFT                          12
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C19_BYPASS_MASK                           0x00001000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C18_BYPASS_SHIFT                          13
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C18_BYPASS_MASK                           0x00002000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C17_BYPASS_SHIFT                          14
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C17_BYPASS_MASK                           0x00004000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C16_BYPASS_SHIFT                          15
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C16_BYPASS_MASK                           0x00008000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C15_BYPASS_SHIFT                          16
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C15_BYPASS_MASK                           0x00010000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C14_BYPASS_SHIFT                          17
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C14_BYPASS_MASK                           0x00020000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C13_BYPASS_SHIFT                          18
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C13_BYPASS_MASK                           0x00040000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C12_BYPASS_SHIFT                          19
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C12_BYPASS_MASK                           0x00080000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C11_BYPASS_SHIFT                          20
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C11_BYPASS_MASK                           0x00100000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C10_BYPASS_SHIFT                          21
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C10_BYPASS_MASK                           0x00200000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C9_BYPASS_SHIFT                           22
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C9_BYPASS_MASK                            0x00400000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C8_BYPASS_SHIFT                           23
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C8_BYPASS_MASK                            0x00800000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C7_BYPASS_SHIFT                           24
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C7_BYPASS_MASK                            0x01000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C6_BYPASS_SHIFT                           25
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C6_BYPASS_MASK                            0x02000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C5_BYPASS_SHIFT                           26
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C5_BYPASS_MASK                            0x04000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C4_BYPASS_SHIFT                           27
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C4_BYPASS_MASK                            0x08000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C3_BYPASS_SHIFT                           28
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C3_BYPASS_MASK                            0x10000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C2_BYPASS_SHIFT                           29
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C2_BYPASS_MASK                            0x20000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C1_BYPASS_SHIFT                           30
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C1_BYPASS_MASK                            0x40000000
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C0_BYPASS_SHIFT                           31
#define PERI_CRG_PERICTRL4_CLKRST_FLAG_I2C0_BYPASS_MASK                            0x80000000
#define PERI_CRG_PERICTRL5                         0x31cc
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_SATELLITE_DBG_DAP_BYPASS_SHIFT              0
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_SATELLITE_DBG_DAP_BYPASS_MASK               0x00000001
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRD_DBG_BYPASS_SHIFT                       1
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRD_DBG_BYPASS_MASK                        0x00000002
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRC_DBG_BYPASS_SHIFT                       2
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRC_DBG_BYPASS_MASK                        0x00000004
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRB_DBG_BYPASS_SHIFT                       3
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRB_DBG_BYPASS_MASK                        0x00000008
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRA_DBG_BYPASS_SHIFT                       4
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DDRA_DBG_BYPASS_MASK                        0x00000010
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_ACPU_DBG_BYPASS_SHIFT                       5
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_ACPU_DBG_BYPASS_MASK                        0x00000020
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_DBG_BYPASS_SHIFT                        6
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_DBG_BYPASS_MASK                         0x00000040
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_DBG_DAP_BYPASS_SHIFT                    7
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_DBG_DAP_BYPASS_MASK                     0x00000080
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM2_DBG_BYPASS_SHIFT                        8
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM2_DBG_BYPASS_MASK                         0x00000100
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM2_DBG_DAP_BYPASS_SHIFT                    9
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM2_DBG_DAP_BYPASS_MASK                     0x00000200
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM1_DBG_BYPASS_SHIFT                        10
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_MM1_DBG_BYPASS_MASK                         0x00000400
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DSI_DBG_BYPASS_SHIFT                        11
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_DSI_DBG_BYPASS_MASK                         0x00000800
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_CSI_DBG_BYPASS_SHIFT                        12
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_CSI_DBG_BYPASS_MASK                         0x00001000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_HSS2_DBG_BYPASS_SHIFT                       13
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_HSS2_DBG_BYPASS_MASK                        0x00002000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_HSS1_DBG_BYPASS_SHIFT                       14
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_HSS1_DBG_BYPASS_MASK                        0x00004000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_GPU_DBG_BYPASS_SHIFT                        15
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_GPU_DBG_BYPASS_MASK                         0x00008000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_GPU_DBG_DAP_BYPASS_SHIFT                    16
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_GPU_DBG_DAP_BYPASS_MASK                     0x00010000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XRSE_DBG_DAP_BYPASS_SHIFT                   17
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XRSE_DBG_DAP_BYPASS_MASK                    0x00020000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XRSE_DBG_BYPASS_SHIFT                       18
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XRSE_DBG_BYPASS_MASK                        0x00040000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_I2S17_BYPASS_SHIFT                          19
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_I2S17_BYPASS_MASK                           0x00080000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_I2S16_BYPASS_SHIFT                          20
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_I2S16_BYPASS_MASK                           0x00100000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_CSI_IOCP_WRAP_BYPASS_SHIFT                  21
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_CSI_IOCP_WRAP_BYPASS_MASK                   0x00200000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_PERIR_IOPADWRAP_BYPASS_SHIFT                22
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_PERIR_IOPADWRAP_BYPASS_MASK                 0x00400000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_PERIL_IOPADWRAP_BYPASS_SHIFT                23
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_PERIL_IOPADWRAP_BYPASS_MASK                 0x00800000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_ACPU_DBG_DAP_BYPASS_SHIFT                   24
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_ACPU_DBG_DAP_BYPASS_MASK                    0x01000000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XCTRLDDR_DBG_DAP_BYPASS_SHIFT               25
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_XCTRLDDR_DBG_DAP_BYPASS_MASK                0x02000000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBSYS_APB_DAP_BYPASS_SHIFT             26
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBSYS_APB_DAP_BYPASS_MASK              0x04000000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_AA_CFG_BYPASS_SHIFT             27
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_AA_CFG_BYPASS_MASK              0x08000000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_CTRL_LPCTRL_BYPASS_SHIFT        28
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_CTRL_LPCTRL_BYPASS_MASK         0x10000000
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_APB_DAP_BYPASS_SHIFT            29
#define PERI_CRG_PERICTRL5_CLKRST_FLAG_NPU_SUBCHIP_APB_DAP_BYPASS_MASK             0x20000000
#define PERI_CRG_CLKDIV36                          0x31d0
#define PERI_CRG_CLKDIV36_SEL_CLK_PERI2NPU_FUNC1_SHIFT                             2
#define PERI_CRG_CLKDIV36_SEL_CLK_PERI2NPU_FUNC1_MASK                              0x0000003c
#define PERI_CRG_CLKDIV36_SEL_CLK_PERI2NPU_FUNC2_SHIFT                             6
#define PERI_CRG_CLKDIV36_SEL_CLK_PERI2NPU_FUNC2_MASK                              0x000003c0
#define PERI_CRG_CLKDIV33                          0x3204
#define PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_GPLL_SHIFT                             0
#define PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_GPLL_MASK                              0x0000003f
#define PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_PPLL1_SHIFT                            6
#define PERI_CRG_CLKDIV33_DIV_CLK_HSS2_SDIO_PPLL1_MASK                             0x00000fc0
#define PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_GPLL_SHIFT                           12
#define PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_GPLL_MASK                            0x00001000
#define PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_PPLL1_SHIFT                          13
#define PERI_CRG_CLKDIV33_SC_GT_CLK_HSS2_SDIO_PPLL1_MASK                           0x00002000
#define PERI_CRG_CLKDIV34                          0x3208
#define PERI_CRG_CLKDIV34_DIV_PCLK_CRG_PERI_LPPLL_SHIFT                            0
#define PERI_CRG_CLKDIV34_DIV_PCLK_CRG_PERI_LPPLL_MASK                             0x0000003f
#define PERI_CRG_CLKDIV34_DIV_PCLK_CRG_PERI_GPLL_SHIFT                             6
#define PERI_CRG_CLKDIV34_DIV_PCLK_CRG_PERI_GPLL_MASK                              0x00000fc0
#define PERI_CRG_CLKDIV34_SC_GT_PCLK_CRG_PERI_LPPLL_SHIFT                          12
#define PERI_CRG_CLKDIV34_SC_GT_PCLK_CRG_PERI_LPPLL_MASK                           0x00001000
#define PERI_CRG_CLKDIV34_SC_GT_PCLK_CRG_PERI_GPLL_SHIFT                           13
#define PERI_CRG_CLKDIV34_SC_GT_PCLK_CRG_PERI_GPLL_MASK                            0x00002000
#define PERI_CRG_CLKDIV35                          0x3210
#define PERI_CRG_CLKDIV35_DIV_CLK_PERI2NPU_FUNC2_SHIFT                             0
#define PERI_CRG_CLKDIV35_DIV_CLK_PERI2NPU_FUNC2_MASK                              0x0000003f
#define PERI_CRG_CLKDIV35_DIV_CLK_PERI2NPU_FUNC1_SHIFT                             6
#define PERI_CRG_CLKDIV35_DIV_CLK_PERI2NPU_FUNC1_MASK                              0x00000fc0
#define PERI_CRG_CLKDIV35_SC_GT_CLK_PERI2NPU_FUNC2_SHIFT                           12
#define PERI_CRG_CLKDIV35_SC_GT_CLK_PERI2NPU_FUNC2_MASK                            0x00001000
#define PERI_CRG_CLKDIV35_SC_GT_CLK_PERI2NPU_FUNC1_SHIFT                           13
#define PERI_CRG_CLKDIV35_SC_GT_CLK_PERI2NPU_FUNC1_MASK                            0x00002000
#define PERI_CRG_GPLL_VOTE_CFG                     0x3300
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_FSM_BYPASS_SHIFT                               0
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_FSM_BYPASS_MASK                                0x00000001
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_LOCK_TIMEOUT_SHIFT                             1
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_LOCK_TIMEOUT_MASK                              0x000003fe
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_RETRY_TIMES_CFG_SHIFT                          10
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_RETRY_TIMES_CFG_MASK                           0x00001c00
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_FSM_EN_SHIFT                                   13
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_FSM_EN_MASK                                    0x00002000
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_CFG_RSV0_SHIFT                                 14
#define PERI_CRG_GPLL_VOTE_CFG_GPLL_CFG_RSV0_MASK                                  0xffffc000
#define PERI_CRG_GPLL_PRESS_TEST                   0x3304
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_PRESS_TEST_EN_SHIFT                          0
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_PRESS_TEST_EN_MASK                           0x00000001
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_PRESS_TEST_TIMES_SHIFT                       1
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_PRESS_TEST_TIMES_MASK                        0x01fffffe
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_CFG_RSV1_SHIFT                               25
#define PERI_CRG_GPLL_PRESS_TEST_GPLL_CFG_RSV1_MASK                                0xfe000000
#define PERI_CRG_GPLL_ERR_BOOT_CNT                 0x3308
#define PERI_CRG_GPLL_ERR_BOOT_CNT_GPLL_ERR_BOOT_CNT_SHIFT                         0
#define PERI_CRG_GPLL_ERR_BOOT_CNT_GPLL_ERR_BOOT_CNT_MASK                          0x00ffffff
#define PERI_CRG_GPLL_ERR_BOOT_CNT_GPLL_PRESS_TEST_END_SHIFT                       24
#define PERI_CRG_GPLL_ERR_BOOT_CNT_GPLL_PRESS_TEST_END_MASK                        0x01000000
#define PERI_CRG_GPLL_VOTE_MASK                    0x330c
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_HW_VOTE_MASK_SHIFT                            0
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_HW_VOTE_MASK_MASK                             0x000000ff
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_SFT_VOTE_MASK_SHIFT                           8
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_SFT_VOTE_MASK_MASK                            0x0000ff00
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_CFG_RSV2_SHIFT                                16
#define PERI_CRG_GPLL_VOTE_MASK_GPLL_CFG_RSV2_MASK                                 0xffff0000
#define PERI_CRG_GPLL_VOTE_BYPASS                  0x3314
#define PERI_CRG_GPLL_VOTE_BYPASS_GPLL_VOTE_BYPASS_SHIFT                           0
#define PERI_CRG_GPLL_VOTE_BYPASS_GPLL_VOTE_BYPASS_MASK                            0x000000ff
#define PERI_CRG_GPLL_VOTE_GT                      0x3318
#define PERI_CRG_GPLL_VOTE_GT_GPLL_VOTE_GT_SHIFT                                   0
#define PERI_CRG_GPLL_VOTE_GT_GPLL_VOTE_GT_MASK                                    0x000000ff
#define PERI_CRG_GPLL_SSMOD_CFG                    0x331c
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_SSMOD_EN_SHIFT                                0
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_SSMOD_EN_MASK                                 0x00000001
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_DIVVAL_SHIFT                                  1
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_DIVVAL_MASK                                   0x0000007e
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_SPREAD_SHIFT                                  7
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_SPREAD_MASK                                   0x00000f80
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_DOWNSPREAD_SHIFT                              12
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_DOWNSPREAD_MASK                               0x00001000
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_CFG_RSV3_SHIFT                                13
#define PERI_CRG_GPLL_SSMOD_CFG_GPLL_CFG_RSV3_MASK                                 0xffffe000
#define PERI_CRG_GPLL_CTRL0                        0x3320
#define PERI_CRG_GPLL_CTRL0_GPLL_EN_SHIFT                                          0
#define PERI_CRG_GPLL_CTRL0_GPLL_EN_MASK                                           0x00000001
#define PERI_CRG_GPLL_CTRL0_GPLL_BYPASS_SHIFT                                      1
#define PERI_CRG_GPLL_CTRL0_GPLL_BYPASS_MASK                                       0x00000002
#define PERI_CRG_GPLL_CTRL0_GPLL_REFDIV_SHIFT                                      2
#define PERI_CRG_GPLL_CTRL0_GPLL_REFDIV_MASK                                       0x000000fc
#define PERI_CRG_GPLL_CTRL0_GPLL_FBDIV_SHIFT                                       8
#define PERI_CRG_GPLL_CTRL0_GPLL_FBDIV_MASK                                        0x000fff00
#define PERI_CRG_GPLL_CTRL0_GPLL_POSTDIV1_SHIFT                                    20
#define PERI_CRG_GPLL_CTRL0_GPLL_POSTDIV1_MASK                                     0x00700000
#define PERI_CRG_GPLL_CTRL0_GPLL_POSTDIV2_SHIFT                                    23
#define PERI_CRG_GPLL_CTRL0_GPLL_POSTDIV2_MASK                                     0x03800000
#define PERI_CRG_GPLL_CTRL0_GPLL_CFG_VALID_SHIFT                                   26
#define PERI_CRG_GPLL_CTRL0_GPLL_CFG_VALID_MASK                                    0x04000000
#define PERI_CRG_GPLL_CTRL0_GPLL_GT_SHIFT                                          27
#define PERI_CRG_GPLL_CTRL0_GPLL_GT_MASK                                           0x08000000
#define PERI_CRG_GPLL_CTRL0_GPLL_CFG_RSV4_SHIFT                                    28
#define PERI_CRG_GPLL_CTRL0_GPLL_CFG_RSV4_MASK                                     0xf0000000
#define PERI_CRG_GPLL_CTRL1                        0x3324
#define PERI_CRG_GPLL_CTRL1_GPLL_FRAC_SHIFT                                        0
#define PERI_CRG_GPLL_CTRL1_GPLL_FRAC_MASK                                         0x00ffffff
#define PERI_CRG_GPLL_CTRL1_GPLL_DSMEN_SHIFT                                       24
#define PERI_CRG_GPLL_CTRL1_GPLL_DSMEN_MASK                                        0x01000000
#define PERI_CRG_GPLL_CTRL1_GPLL_DACEN_SHIFT                                       25
#define PERI_CRG_GPLL_CTRL1_GPLL_DACEN_MASK                                        0x02000000
#define PERI_CRG_GPLL_CTRL1_GPLL_CFG_RSV5_SHIFT                                    26
#define PERI_CRG_GPLL_CTRL1_GPLL_CFG_RSV5_MASK                                     0xfc000000
#define PERI_CRG_GPLL_DEBUG                        0x3328
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALBYP_SHIFT                                0
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALBYP_MASK                                 0x00000001
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALCNT_SHIFT                                1
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALCNT_MASK                                 0x0000000e
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALEN_SHIFT                                 4
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALEN_MASK                                  0x00000010
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALIN_SHIFT                                 5
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALIN_MASK                                  0x0001ffe0
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALRSTN_SHIFT                               17
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETCALRSTN_MASK                                0x00020000
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETFASTCAL_SHIFT                               18
#define PERI_CRG_GPLL_DEBUG_GPLL_OFFSETFASTCAL_MASK                                0x00040000
#define PERI_CRG_GPLL_DEBUG_GPLL_CFG_RSV6_SHIFT                                    19
#define PERI_CRG_GPLL_DEBUG_GPLL_CFG_RSV6_MASK                                     0xfff80000
#define PERI_CRG_GPLL_DEBUG_STATE                  0x332c
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_EN_STATE_SHIFT                              0
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_EN_STATE_MASK                               0x00000001
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALOUT_SHIFT                          1
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALOUT_MASK                           0x00001ffe
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALLOCK_SHIFT                         13
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALLOCK_MASK                          0x00002000
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALOVF_SHIFT                          14
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_OFFSETCALOVF_MASK                           0x00004000
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_FSM_CUR_STATE_SHIFT                         15
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_FSM_CUR_STATE_MASK                          0x00078000
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_RETRY_TIMES_CNT_SHIFT                       19
#define PERI_CRG_GPLL_DEBUG_STATE_GPLL_RETRY_TIMES_CNT_MASK                        0x00380000
#define PERI_CRG_GPLL_DEBUG_STATE_ST_CLK_GPLL_SHIFT                                22
#define PERI_CRG_GPLL_DEBUG_STATE_ST_CLK_GPLL_MASK                                 0x00400000
#define PERI_CRG_PPLL0_VOTE_CFG                    0x3330
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_FSM_BYPASS_SHIFT                             0
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_FSM_BYPASS_MASK                              0x00000001
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_LOCK_TIMEOUT_SHIFT                           1
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_LOCK_TIMEOUT_MASK                            0x000003fe
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_RETRY_TIMES_CFG_SHIFT                        10
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_RETRY_TIMES_CFG_MASK                         0x00001c00
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_FSM_EN_SHIFT                                 13
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_FSM_EN_MASK                                  0x00002000
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_CFG_RSV0_SHIFT                               14
#define PERI_CRG_PPLL0_VOTE_CFG_PPLL0_CFG_RSV0_MASK                                0xffffc000
#define PERI_CRG_PPLL0_PRESS_TEST                  0x3334
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_PRESS_TEST_EN_SHIFT                        0
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_PRESS_TEST_EN_MASK                         0x00000001
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_PRESS_TEST_TIMES_SHIFT                     1
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_PRESS_TEST_TIMES_MASK                      0x01fffffe
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_CFG_RSV1_SHIFT                             25
#define PERI_CRG_PPLL0_PRESS_TEST_PPLL0_CFG_RSV1_MASK                              0xfe000000
#define PERI_CRG_PPLL0_ERR_BOOT_CNT                0x3338
#define PERI_CRG_PPLL0_ERR_BOOT_CNT_PPLL0_ERR_BOOT_CNT_SHIFT                       0
#define PERI_CRG_PPLL0_ERR_BOOT_CNT_PPLL0_ERR_BOOT_CNT_MASK                        0x00ffffff
#define PERI_CRG_PPLL0_ERR_BOOT_CNT_PPLL0_PRESS_TEST_END_SHIFT                     24
#define PERI_CRG_PPLL0_ERR_BOOT_CNT_PPLL0_PRESS_TEST_END_MASK                      0x01000000
#define PERI_CRG_PPLL0_VOTE_BYPASS                 0x3344
#define PERI_CRG_PPLL0_VOTE_BYPASS_PPLL0_VOTE_BYPASS_SHIFT                         0
#define PERI_CRG_PPLL0_VOTE_BYPASS_PPLL0_VOTE_BYPASS_MASK                          0x000000ff
#define PERI_CRG_PPLL0_VOTE_GT                     0x3348
#define PERI_CRG_PPLL0_VOTE_GT_PPLL0_VOTE_GT_SHIFT                                 0
#define PERI_CRG_PPLL0_VOTE_GT_PPLL0_VOTE_GT_MASK                                  0x000000ff
#define PERI_CRG_PPLL0_CTRL0                       0x3350
#define PERI_CRG_PPLL0_CTRL0_PPLL0_EN_SHIFT                                        0
#define PERI_CRG_PPLL0_CTRL0_PPLL0_EN_MASK                                         0x00000001
#define PERI_CRG_PPLL0_CTRL0_PPLL0_BYPASS_SHIFT                                    1
#define PERI_CRG_PPLL0_CTRL0_PPLL0_BYPASS_MASK                                     0x00000002
#define PERI_CRG_PPLL0_CTRL0_PPLL0_REFDIV_SHIFT                                    2
#define PERI_CRG_PPLL0_CTRL0_PPLL0_REFDIV_MASK                                     0x000000fc
#define PERI_CRG_PPLL0_CTRL0_PPLL0_FBDIV_SHIFT                                     8
#define PERI_CRG_PPLL0_CTRL0_PPLL0_FBDIV_MASK                                      0x000fff00
#define PERI_CRG_PPLL0_CTRL0_PPLL0_POSTDIV1_SHIFT                                  20
#define PERI_CRG_PPLL0_CTRL0_PPLL0_POSTDIV1_MASK                                   0x00700000
#define PERI_CRG_PPLL0_CTRL0_PPLL0_POSTDIV2_SHIFT                                  23
#define PERI_CRG_PPLL0_CTRL0_PPLL0_POSTDIV2_MASK                                   0x03800000
#define PERI_CRG_PPLL0_CTRL0_PPLL0_CFG_VALID_SHIFT                                 26
#define PERI_CRG_PPLL0_CTRL0_PPLL0_CFG_VALID_MASK                                  0x04000000
#define PERI_CRG_PPLL0_CTRL0_PPLL0_GT_SHIFT                                        27
#define PERI_CRG_PPLL0_CTRL0_PPLL0_GT_MASK                                         0x08000000
#define PERI_CRG_PPLL0_CTRL0_PPLL0_CFG_RSV4_SHIFT                                  28
#define PERI_CRG_PPLL0_CTRL0_PPLL0_CFG_RSV4_MASK                                   0xf0000000
#define PERI_CRG_PPLL0_CTRL1                       0x3354
#define PERI_CRG_PPLL0_DEBUG_STATE                 0x335c
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_EN_STATE_SHIFT                            0
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_EN_STATE_MASK                             0x00000001
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_FSM_CUR_STATE_SHIFT                       15
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_FSM_CUR_STATE_MASK                        0x00078000
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_RETRY_TIMES_CNT_SHIFT                     19
#define PERI_CRG_PPLL0_DEBUG_STATE_PPLL0_RETRY_TIMES_CNT_MASK                      0x00380000
#define PERI_CRG_PPLL0_DEBUG_STATE_ST_CLK_PPLL0_SHIFT                              22
#define PERI_CRG_PPLL0_DEBUG_STATE_ST_CLK_PPLL0_MASK                               0x00400000
#define PERI_CRG_PPLL1_VOTE_CFG                    0x3360
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_FSM_BYPASS_SHIFT                             0
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_FSM_BYPASS_MASK                              0x00000001
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_LOCK_TIMEOUT_SHIFT                           1
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_LOCK_TIMEOUT_MASK                            0x000003fe
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_RETRY_TIMES_CFG_SHIFT                        10
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_RETRY_TIMES_CFG_MASK                         0x00001c00
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_FSM_EN_SHIFT                                 13
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_FSM_EN_MASK                                  0x00002000
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_CFG_RSV0_SHIFT                               14
#define PERI_CRG_PPLL1_VOTE_CFG_PPLL1_CFG_RSV0_MASK                                0xffffc000
#define PERI_CRG_PPLL1_PRESS_TEST                  0x3364
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_PRESS_TEST_EN_SHIFT                        0
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_PRESS_TEST_EN_MASK                         0x00000001
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_PRESS_TEST_TIMES_SHIFT                     1
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_PRESS_TEST_TIMES_MASK                      0x01fffffe
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_CFG_RSV1_SHIFT                             25
#define PERI_CRG_PPLL1_PRESS_TEST_PPLL1_CFG_RSV1_MASK                              0xfe000000
#define PERI_CRG_PPLL1_ERR_BOOT_CNT                0x3368
#define PERI_CRG_PPLL1_ERR_BOOT_CNT_PPLL1_ERR_BOOT_CNT_SHIFT                       0
#define PERI_CRG_PPLL1_ERR_BOOT_CNT_PPLL1_ERR_BOOT_CNT_MASK                        0x00ffffff
#define PERI_CRG_PPLL1_ERR_BOOT_CNT_PPLL1_PRESS_TEST_END_SHIFT                     24
#define PERI_CRG_PPLL1_ERR_BOOT_CNT_PPLL1_PRESS_TEST_END_MASK                      0x01000000
#define PERI_CRG_PPLL1_VOTE_BYPASS                 0x3374
#define PERI_CRG_PPLL1_VOTE_BYPASS_PPLL1_VOTE_BYPASS_SHIFT                         0
#define PERI_CRG_PPLL1_VOTE_BYPASS_PPLL1_VOTE_BYPASS_MASK                          0x000000ff
#define PERI_CRG_PPLL1_VOTE_GT                     0x3378
#define PERI_CRG_PPLL1_VOTE_GT_PPLL1_VOTE_GT_SHIFT                                 0
#define PERI_CRG_PPLL1_VOTE_GT_PPLL1_VOTE_GT_MASK                                  0x000000ff
#define PERI_CRG_PPLL1_CTRL0                       0x3380
#define PERI_CRG_PPLL1_CTRL0_PPLL1_EN_SHIFT                                        0
#define PERI_CRG_PPLL1_CTRL0_PPLL1_EN_MASK                                         0x00000001
#define PERI_CRG_PPLL1_CTRL0_PPLL1_BYPASS_SHIFT                                    1
#define PERI_CRG_PPLL1_CTRL0_PPLL1_BYPASS_MASK                                     0x00000002
#define PERI_CRG_PPLL1_CTRL0_PPLL1_REFDIV_SHIFT                                    2
#define PERI_CRG_PPLL1_CTRL0_PPLL1_REFDIV_MASK                                     0x000000fc
#define PERI_CRG_PPLL1_CTRL0_PPLL1_FBDIV_SHIFT                                     8
#define PERI_CRG_PPLL1_CTRL0_PPLL1_FBDIV_MASK                                      0x000fff00
#define PERI_CRG_PPLL1_CTRL0_PPLL1_POSTDIV1_SHIFT                                  20
#define PERI_CRG_PPLL1_CTRL0_PPLL1_POSTDIV1_MASK                                   0x00700000
#define PERI_CRG_PPLL1_CTRL0_PPLL1_POSTDIV2_SHIFT                                  23
#define PERI_CRG_PPLL1_CTRL0_PPLL1_POSTDIV2_MASK                                   0x03800000
#define PERI_CRG_PPLL1_CTRL0_PPLL1_CFG_VALID_SHIFT                                 26
#define PERI_CRG_PPLL1_CTRL0_PPLL1_CFG_VALID_MASK                                  0x04000000
#define PERI_CRG_PPLL1_CTRL0_PPLL1_GT_SHIFT                                        27
#define PERI_CRG_PPLL1_CTRL0_PPLL1_GT_MASK                                         0x08000000
#define PERI_CRG_PPLL1_CTRL0_PPLL1_CFG_RSV4_SHIFT                                  28
#define PERI_CRG_PPLL1_CTRL0_PPLL1_CFG_RSV4_MASK                                   0xf0000000
#define PERI_CRG_PPLL1_CTRL1                       0x3384
#define PERI_CRG_PPLL1_DEBUG_STATE                 0x3388
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_EN_STATE_SHIFT                            0
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_EN_STATE_MASK                             0x00000001
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_FSM_CUR_STATE_SHIFT                       15
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_FSM_CUR_STATE_MASK                        0x00078000
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_RETRY_TIMES_CNT_SHIFT                     19
#define PERI_CRG_PPLL1_DEBUG_STATE_PPLL1_RETRY_TIMES_CNT_MASK                      0x00380000
#define PERI_CRG_PPLL1_DEBUG_STATE_ST_CLK_PPLL1_SHIFT                              22
#define PERI_CRG_PPLL1_DEBUG_STATE_ST_CLK_PPLL1_MASK                               0x00400000
#define PERI_CRG_PPLL2_VOTE_CFG                    0x3390
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_FSM_BYPASS_SHIFT                             0
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_FSM_BYPASS_MASK                              0x00000001
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_LOCK_TIMEOUT_SHIFT                           1
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_LOCK_TIMEOUT_MASK                            0x000003fe
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_RETRY_TIMES_CFG_SHIFT                        10
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_RETRY_TIMES_CFG_MASK                         0x00001c00
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_FSM_EN_SHIFT                                 13
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_FSM_EN_MASK                                  0x00002000
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_CFG_RSV0_SHIFT                               14
#define PERI_CRG_PPLL2_VOTE_CFG_PPLL2_CFG_RSV0_MASK                                0xffffc000
#define PERI_CRG_PPLL2_PRESS_TEST                  0x3394
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_PRESS_TEST_EN_SHIFT                        0
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_PRESS_TEST_EN_MASK                         0x00000001
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_PRESS_TEST_TIMES_SHIFT                     1
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_PRESS_TEST_TIMES_MASK                      0x01fffffe
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_CFG_RSV1_SHIFT                             25
#define PERI_CRG_PPLL2_PRESS_TEST_PPLL2_CFG_RSV1_MASK                              0xfe000000
#define PERI_CRG_PPLL2_ERR_BOOT_CNT                0x3398
#define PERI_CRG_PPLL2_ERR_BOOT_CNT_PPLL2_ERR_BOOT_CNT_SHIFT                       0
#define PERI_CRG_PPLL2_ERR_BOOT_CNT_PPLL2_ERR_BOOT_CNT_MASK                        0x00ffffff
#define PERI_CRG_PPLL2_ERR_BOOT_CNT_PPLL2_PRESS_TEST_END_SHIFT                     24
#define PERI_CRG_PPLL2_ERR_BOOT_CNT_PPLL2_PRESS_TEST_END_MASK                      0x01000000
#define PERI_CRG_PPLL2_VOTE_BYPASS                 0x33a4
#define PERI_CRG_PPLL2_VOTE_BYPASS_PPLL2_VOTE_BYPASS_SHIFT                         0
#define PERI_CRG_PPLL2_VOTE_BYPASS_PPLL2_VOTE_BYPASS_MASK                          0x000000ff
#define PERI_CRG_PPLL2_VOTE_GT                     0x33a8
#define PERI_CRG_PPLL2_VOTE_GT_PPLL2_VOTE_GT_SHIFT                                 0
#define PERI_CRG_PPLL2_VOTE_GT_PPLL2_VOTE_GT_MASK                                  0x000000ff
#define PERI_CRG_PPLL2_CTRL0                       0x33b0
#define PERI_CRG_PPLL2_CTRL0_PPLL2_EN_SHIFT                                        0
#define PERI_CRG_PPLL2_CTRL0_PPLL2_EN_MASK                                         0x00000001
#define PERI_CRG_PPLL2_CTRL0_PPLL2_BYPASS_SHIFT                                    1
#define PERI_CRG_PPLL2_CTRL0_PPLL2_BYPASS_MASK                                     0x00000002
#define PERI_CRG_PPLL2_CTRL0_PPLL2_REFDIV_SHIFT                                    2
#define PERI_CRG_PPLL2_CTRL0_PPLL2_REFDIV_MASK                                     0x000000fc
#define PERI_CRG_PPLL2_CTRL0_PPLL2_FBDIV_SHIFT                                     8
#define PERI_CRG_PPLL2_CTRL0_PPLL2_FBDIV_MASK                                      0x000fff00
#define PERI_CRG_PPLL2_CTRL0_PPLL2_POSTDIV1_SHIFT                                  20
#define PERI_CRG_PPLL2_CTRL0_PPLL2_POSTDIV1_MASK                                   0x00700000
#define PERI_CRG_PPLL2_CTRL0_PPLL2_POSTDIV2_SHIFT                                  23
#define PERI_CRG_PPLL2_CTRL0_PPLL2_POSTDIV2_MASK                                   0x03800000
#define PERI_CRG_PPLL2_CTRL0_PPLL2_CFG_VALID_SHIFT                                 26
#define PERI_CRG_PPLL2_CTRL0_PPLL2_CFG_VALID_MASK                                  0x04000000
#define PERI_CRG_PPLL2_CTRL0_PPLL2_GT_SHIFT                                        27
#define PERI_CRG_PPLL2_CTRL0_PPLL2_GT_MASK                                         0x08000000
#define PERI_CRG_PPLL2_CTRL0_PPLL2_CFG_RSV4_SHIFT                                  28
#define PERI_CRG_PPLL2_CTRL0_PPLL2_CFG_RSV4_MASK                                   0xf0000000
#define PERI_CRG_PPLL2_CTRL1                       0x33b4
#define PERI_CRG_PPLL2_DEBUG_STATE                 0x33b8
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_EN_STATE_SHIFT                            0
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_EN_STATE_MASK                             0x00000001
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_FSM_CUR_STATE_SHIFT                       15
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_FSM_CUR_STATE_MASK                        0x00078000
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_RETRY_TIMES_CNT_SHIFT                     19
#define PERI_CRG_PPLL2_DEBUG_STATE_PPLL2_RETRY_TIMES_CNT_MASK                      0x00380000
#define PERI_CRG_PPLL2_DEBUG_STATE_ST_CLK_PPLL2_SHIFT                              22
#define PERI_CRG_PPLL2_DEBUG_STATE_ST_CLK_PPLL2_MASK                               0x00400000
#define PERI_CRG_PPLL3_VOTE_CFG                    0x33d0
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_FSM_BYPASS_SHIFT                             0
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_FSM_BYPASS_MASK                              0x00000001
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_LOCK_TIMEOUT_SHIFT                           1
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_LOCK_TIMEOUT_MASK                            0x000003fe
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_RETRY_TIMES_CFG_SHIFT                        10
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_RETRY_TIMES_CFG_MASK                         0x00001c00
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_FSM_EN_SHIFT                                 13
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_FSM_EN_MASK                                  0x00002000
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_CFG_RSV0_SHIFT                               14
#define PERI_CRG_PPLL3_VOTE_CFG_PPLL3_CFG_RSV0_MASK                                0xffffc000
#define PERI_CRG_PPLL3_PRESS_TEST                  0x33d4
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_PRESS_TEST_EN_SHIFT                        0
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_PRESS_TEST_EN_MASK                         0x00000001
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_PRESS_TEST_TIMES_SHIFT                     1
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_PRESS_TEST_TIMES_MASK                      0x01fffffe
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_CFG_RSV1_SHIFT                             25
#define PERI_CRG_PPLL3_PRESS_TEST_PPLL3_CFG_RSV1_MASK                              0xfe000000
#define PERI_CRG_PPLL3_ERR_BOOT_CNT                0x33d8
#define PERI_CRG_PPLL3_ERR_BOOT_CNT_PPLL3_ERR_BOOT_CNT_SHIFT                       0
#define PERI_CRG_PPLL3_ERR_BOOT_CNT_PPLL3_ERR_BOOT_CNT_MASK                        0x00ffffff
#define PERI_CRG_PPLL3_ERR_BOOT_CNT_PPLL3_PRESS_TEST_END_SHIFT                     24
#define PERI_CRG_PPLL3_ERR_BOOT_CNT_PPLL3_PRESS_TEST_END_MASK                      0x01000000
#define PERI_CRG_PPLL3_VOTE_BYPASS                 0x33e4
#define PERI_CRG_PPLL3_VOTE_BYPASS_PPLL3_VOTE_BYPASS_SHIFT                         0
#define PERI_CRG_PPLL3_VOTE_BYPASS_PPLL3_VOTE_BYPASS_MASK                          0x000000ff
#define PERI_CRG_PPLL3_VOTE_GT                     0x33e8
#define PERI_CRG_PPLL3_VOTE_GT_PPLL3_VOTE_GT_SHIFT                                 0
#define PERI_CRG_PPLL3_VOTE_GT_PPLL3_VOTE_GT_MASK                                  0x000000ff
#define PERI_CRG_PPLL3_CTRL0                       0x33f0
#define PERI_CRG_PPLL3_CTRL0_PPLL3_EN_SHIFT                                        0
#define PERI_CRG_PPLL3_CTRL0_PPLL3_EN_MASK                                         0x00000001
#define PERI_CRG_PPLL3_CTRL0_PPLL3_BYPASS_SHIFT                                    1
#define PERI_CRG_PPLL3_CTRL0_PPLL3_BYPASS_MASK                                     0x00000002
#define PERI_CRG_PPLL3_CTRL0_PPLL3_REFDIV_SHIFT                                    2
#define PERI_CRG_PPLL3_CTRL0_PPLL3_REFDIV_MASK                                     0x000000fc
#define PERI_CRG_PPLL3_CTRL0_PPLL3_FBDIV_SHIFT                                     8
#define PERI_CRG_PPLL3_CTRL0_PPLL3_FBDIV_MASK                                      0x000fff00
#define PERI_CRG_PPLL3_CTRL0_PPLL3_POSTDIV1_SHIFT                                  20
#define PERI_CRG_PPLL3_CTRL0_PPLL3_POSTDIV1_MASK                                   0x00700000
#define PERI_CRG_PPLL3_CTRL0_PPLL3_POSTDIV2_SHIFT                                  23
#define PERI_CRG_PPLL3_CTRL0_PPLL3_POSTDIV2_MASK                                   0x03800000
#define PERI_CRG_PPLL3_CTRL0_PPLL3_CFG_VALID_SHIFT                                 26
#define PERI_CRG_PPLL3_CTRL0_PPLL3_CFG_VALID_MASK                                  0x04000000
#define PERI_CRG_PPLL3_CTRL0_PPLL3_GT_SHIFT                                        27
#define PERI_CRG_PPLL3_CTRL0_PPLL3_GT_MASK                                         0x08000000
#define PERI_CRG_PPLL3_CTRL0_PPLL3_CFG_RSV4_SHIFT                                  28
#define PERI_CRG_PPLL3_CTRL0_PPLL3_CFG_RSV4_MASK                                   0xf0000000
#define PERI_CRG_PPLL3_CTRL1                       0x33f4
#define PERI_CRG_PPLL3_DEBUG_STATE                 0x33f8
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_EN_STATE_SHIFT                            0
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_EN_STATE_MASK                             0x00000001
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_FSM_CUR_STATE_SHIFT                       15
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_FSM_CUR_STATE_MASK                        0x00078000
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_RETRY_TIMES_CNT_SHIFT                     19
#define PERI_CRG_PPLL3_DEBUG_STATE_PPLL3_RETRY_TIMES_CNT_MASK                      0x00380000
#define PERI_CRG_PPLL3_DEBUG_STATE_ST_CLK_PPLL3_SHIFT                              22
#define PERI_CRG_PPLL3_DEBUG_STATE_ST_CLK_PPLL3_MASK                               0x00400000
#define PERI_CRG_DDR_PPLL0_VOTE_CFG                0x3400
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_FSM_BYPASS_SHIFT                     0
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_FSM_BYPASS_MASK                      0x00000001
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_LOCK_TIMEOUT_SHIFT                   1
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_LOCK_TIMEOUT_MASK                    0x000003fe
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_RETRY_TIMES_CFG_SHIFT                10
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_RETRY_TIMES_CFG_MASK                 0x00001c00
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_FSM_EN_SHIFT                         13
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_FSM_EN_MASK                          0x00002000
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_CFG_RSV0_SHIFT                       14
#define PERI_CRG_DDR_PPLL0_VOTE_CFG_DDR_PPLL0_CFG_RSV0_MASK                        0xffffc000
#define PERI_CRG_DDR_PPLL0_PRESS_TEST              0x3404
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_PRESS_TEST_EN_SHIFT                0
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_PRESS_TEST_EN_MASK                 0x00000001
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_PRESS_TEST_TIMES_SHIFT             1
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_PRESS_TEST_TIMES_MASK              0x01fffffe
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_CFG_RSV1_SHIFT                     25
#define PERI_CRG_DDR_PPLL0_PRESS_TEST_DDR_PPLL0_CFG_RSV1_MASK                      0xfe000000
#define PERI_CRG_DDR_PPLL0_ERR_BOOT_CNT            0x3408
#define PERI_CRG_DDR_PPLL0_ERR_BOOT_CNT_DDR_PPLL0_ERR_BOOT_CNT_SHIFT               0
#define PERI_CRG_DDR_PPLL0_ERR_BOOT_CNT_DDR_PPLL0_ERR_BOOT_CNT_MASK                0x00ffffff
#define PERI_CRG_DDR_PPLL0_ERR_BOOT_CNT_DDR_PPLL0_PRESS_TEST_END_SHIFT             24
#define PERI_CRG_DDR_PPLL0_ERR_BOOT_CNT_DDR_PPLL0_PRESS_TEST_END_MASK              0x01000000
#define PERI_CRG_DDR_PPLL0_VOTE_MASK               0x340c
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_HW_VOTE_MASK_SHIFT                  0
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_HW_VOTE_MASK_MASK                   0x000000ff
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_SFT_VOTE_MASK_SHIFT                 8
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_SFT_VOTE_MASK_MASK                  0x0000ff00
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_CFG_RSV2_SHIFT                      16
#define PERI_CRG_DDR_PPLL0_VOTE_MASK_DDR_PPLL0_CFG_RSV2_MASK                       0xffff0000
#define PERI_CRG_DDR_PPLL0_VOTE_BYPASS             0x3414
#define PERI_CRG_DDR_PPLL0_VOTE_BYPASS_DDR_PPLL0_VOTE_BYPASS_SHIFT                 0
#define PERI_CRG_DDR_PPLL0_VOTE_BYPASS_DDR_PPLL0_VOTE_BYPASS_MASK                  0x000000ff
#define PERI_CRG_DDR_PPLL0_VOTE_GT                 0x3418
#define PERI_CRG_DDR_PPLL0_VOTE_GT_DDR_PPLL0_VOTE_GT_SHIFT                         0
#define PERI_CRG_DDR_PPLL0_VOTE_GT_DDR_PPLL0_VOTE_GT_MASK                          0x000000ff
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG               0x341c
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_SSMOD_EN_SHIFT                      0
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_SSMOD_EN_MASK                       0x00000001
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_DIVVAL_SHIFT                        1
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_DIVVAL_MASK                         0x0000007e
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_SPREAD_SHIFT                        7
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_SPREAD_MASK                         0x00000f80
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_DOWNSPREAD_SHIFT                    12
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_DOWNSPREAD_MASK                     0x00001000
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_CFG_RSV3_SHIFT                      13
#define PERI_CRG_DDR_PPLL0_SSMOD_CFG_DDR_PPLL0_CFG_RSV3_MASK                       0xffffe000
#define PERI_CRG_DDR_PPLL0_CTRL0                   0x3420
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_EN_SHIFT                                0
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_EN_MASK                                 0x00000001
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_BYPASS_SHIFT                            1
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_BYPASS_MASK                             0x00000002
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_REFDIV_SHIFT                            2
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_REFDIV_MASK                             0x000000fc
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_FBDIV_SHIFT                             8
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_FBDIV_MASK                              0x000fff00
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_POSTDIV1_SHIFT                          20
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_POSTDIV1_MASK                           0x00700000
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_POSTDIV2_SHIFT                          23
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_POSTDIV2_MASK                           0x03800000
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_CFG_VALID_SHIFT                         26
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_CFG_VALID_MASK                          0x04000000
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_GT_SHIFT                                27
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_GT_MASK                                 0x08000000
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_CFG_RSV4_SHIFT                          28
#define PERI_CRG_DDR_PPLL0_CTRL0_DDR_PPLL0_CFG_RSV4_MASK                           0xf0000000
#define PERI_CRG_DDR_PPLL0_CTRL1                   0x3424
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_FRAC_SHIFT                              0
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_FRAC_MASK                               0x00ffffff
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_DSMEN_SHIFT                             24
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_DSMEN_MASK                              0x01000000
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_DACEN_SHIFT                             25
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_DACEN_MASK                              0x02000000
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_CFG_RSV5_SHIFT                          26
#define PERI_CRG_DDR_PPLL0_CTRL1_DDR_PPLL0_CFG_RSV5_MASK                           0xfc000000
#define PERI_CRG_DDR_PPLL0_DEBUG                   0x3428
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALBYP_SHIFT                      0
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALBYP_MASK                       0x00000001
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALCNT_SHIFT                      1
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALCNT_MASK                       0x0000000e
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALEN_SHIFT                       4
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALEN_MASK                        0x00000010
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALIN_SHIFT                       5
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALIN_MASK                        0x0001ffe0
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALRSTN_SHIFT                     17
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETCALRSTN_MASK                      0x00020000
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETFASTCAL_SHIFT                     18
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_OFFSETFASTCAL_MASK                      0x00040000
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_CFG_RSV6_SHIFT                          19
#define PERI_CRG_DDR_PPLL0_DEBUG_DDR_PPLL0_CFG_RSV6_MASK                           0xfff80000
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE             0x342c
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_EN_STATE_SHIFT                    0
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_EN_STATE_MASK                     0x00000001
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALOUT_SHIFT                1
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALOUT_MASK                 0x00001ffe
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALLOCK_SHIFT               13
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALLOCK_MASK                0x00002000
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALOVF_SHIFT                14
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_OFFSETCALOVF_MASK                 0x00004000
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_FSM_CUR_STATE_SHIFT               15
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_FSM_CUR_STATE_MASK                0x00078000
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_RETRY_TIMES_CNT_SHIFT             19
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_DDR_PPLL0_RETRY_TIMES_CNT_MASK              0x00380000
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_ST_CLK_DDR_PPLL0_SHIFT                      22
#define PERI_CRG_DDR_PPLL0_DEBUG_STATE_ST_CLK_DDR_PPLL0_MASK                       0x00400000
#define PERI_CRG_DDR_PPLL1_VOTE_CFG                0x3430
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_FSM_BYPASS_SHIFT                     0
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_FSM_BYPASS_MASK                      0x00000001
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_LOCK_TIMEOUT_SHIFT                   1
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_LOCK_TIMEOUT_MASK                    0x000003fe
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_RETRY_TIMES_CFG_SHIFT                10
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_RETRY_TIMES_CFG_MASK                 0x00001c00
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_FSM_EN_SHIFT                         13
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_FSM_EN_MASK                          0x00002000
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_CFG_RSV0_SHIFT                       14
#define PERI_CRG_DDR_PPLL1_VOTE_CFG_DDR_PPLL1_CFG_RSV0_MASK                        0xffffc000
#define PERI_CRG_DDR_PPLL1_PRESS_TEST              0x3434
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_PRESS_TEST_EN_SHIFT                0
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_PRESS_TEST_EN_MASK                 0x00000001
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_PRESS_TEST_TIMES_SHIFT             1
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_PRESS_TEST_TIMES_MASK              0x01fffffe
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_CFG_RSV1_SHIFT                     25
#define PERI_CRG_DDR_PPLL1_PRESS_TEST_DDR_PPLL1_CFG_RSV1_MASK                      0xfe000000
#define PERI_CRG_DDR_PPLL1_ERR_BOOT_CNT            0x3438
#define PERI_CRG_DDR_PPLL1_ERR_BOOT_CNT_DDR_PPLL1_ERR_BOOT_CNT_SHIFT               0
#define PERI_CRG_DDR_PPLL1_ERR_BOOT_CNT_DDR_PPLL1_ERR_BOOT_CNT_MASK                0x00ffffff
#define PERI_CRG_DDR_PPLL1_ERR_BOOT_CNT_DDR_PPLL1_PRESS_TEST_END_SHIFT             24
#define PERI_CRG_DDR_PPLL1_ERR_BOOT_CNT_DDR_PPLL1_PRESS_TEST_END_MASK              0x01000000
#define PERI_CRG_DDR_PPLL1_VOTE_MASK               0x343c
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_HW_VOTE_MASK_SHIFT                  0
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_HW_VOTE_MASK_MASK                   0x000000ff
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_SFT_VOTE_MASK_SHIFT                 8
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_SFT_VOTE_MASK_MASK                  0x0000ff00
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_CFG_RSV2_SHIFT                      16
#define PERI_CRG_DDR_PPLL1_VOTE_MASK_DDR_PPLL1_CFG_RSV2_MASK                       0xffff0000
#define PERI_CRG_DDR_PPLL1_VOTE_BYPASS             0x3444
#define PERI_CRG_DDR_PPLL1_VOTE_BYPASS_DDR_PPLL1_VOTE_BYPASS_SHIFT                 0
#define PERI_CRG_DDR_PPLL1_VOTE_BYPASS_DDR_PPLL1_VOTE_BYPASS_MASK                  0x000000ff
#define PERI_CRG_DDR_PPLL1_VOTE_GT                 0x3448
#define PERI_CRG_DDR_PPLL1_VOTE_GT_DDR_PPLL1_VOTE_GT_SHIFT                         0
#define PERI_CRG_DDR_PPLL1_VOTE_GT_DDR_PPLL1_VOTE_GT_MASK                          0x000000ff
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG               0x344c
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_SSMOD_EN_SHIFT                      0
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_SSMOD_EN_MASK                       0x00000001
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_DIVVAL_SHIFT                        1
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_DIVVAL_MASK                         0x0000007e
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_SPREAD_SHIFT                        7
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_SPREAD_MASK                         0x00000f80
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_DOWNSPREAD_SHIFT                    12
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_DOWNSPREAD_MASK                     0x00001000
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_CFG_RSV3_SHIFT                      13
#define PERI_CRG_DDR_PPLL1_SSMOD_CFG_DDR_PPLL1_CFG_RSV3_MASK                       0xffffe000
#define PERI_CRG_DDR_PPLL1_CTRL0                   0x3450
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_EN_SHIFT                                0
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_EN_MASK                                 0x00000001
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_BYPASS_SHIFT                            1
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_BYPASS_MASK                             0x00000002
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_REFDIV_SHIFT                            2
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_REFDIV_MASK                             0x000000fc
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_FBDIV_SHIFT                             8
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_FBDIV_MASK                              0x000fff00
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_POSTDIV1_SHIFT                          20
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_POSTDIV1_MASK                           0x00700000
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_POSTDIV2_SHIFT                          23
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_POSTDIV2_MASK                           0x03800000
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_CFG_VALID_SHIFT                         26
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_CFG_VALID_MASK                          0x04000000
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_GT_SHIFT                                27
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_GT_MASK                                 0x08000000
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_CFG_RSV4_SHIFT                          28
#define PERI_CRG_DDR_PPLL1_CTRL0_DDR_PPLL1_CFG_RSV4_MASK                           0xf0000000
#define PERI_CRG_DDR_PPLL1_CTRL1                   0x3454
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_FRAC_SHIFT                              0
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_FRAC_MASK                               0x00ffffff
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_DSMEN_SHIFT                             24
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_DSMEN_MASK                              0x01000000
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_DACEN_SHIFT                             25
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_DACEN_MASK                              0x02000000
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_CFG_RSV5_SHIFT                          26
#define PERI_CRG_DDR_PPLL1_CTRL1_DDR_PPLL1_CFG_RSV5_MASK                           0xfc000000
#define PERI_CRG_DDR_PPLL1_DEBUG                   0x3458
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALBYP_SHIFT                      0
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALBYP_MASK                       0x00000001
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALCNT_SHIFT                      1
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALCNT_MASK                       0x0000000e
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALEN_SHIFT                       4
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALEN_MASK                        0x00000010
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALIN_SHIFT                       5
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALIN_MASK                        0x0001ffe0
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALRSTN_SHIFT                     17
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETCALRSTN_MASK                      0x00020000
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETFASTCAL_SHIFT                     18
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_OFFSETFASTCAL_MASK                      0x00040000
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_CFG_RSV6_SHIFT                          19
#define PERI_CRG_DDR_PPLL1_DEBUG_DDR_PPLL1_CFG_RSV6_MASK                           0xfff80000
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE             0x345c
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_EN_STATE_SHIFT                    0
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_EN_STATE_MASK                     0x00000001
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALOUT_SHIFT                1
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALOUT_MASK                 0x00001ffe
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALLOCK_SHIFT               13
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALLOCK_MASK                0x00002000
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALOVF_SHIFT                14
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_OFFSETCALOVF_MASK                 0x00004000
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_FSM_CUR_STATE_SHIFT               15
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_FSM_CUR_STATE_MASK                0x00078000
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_RETRY_TIMES_CNT_SHIFT             19
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_DDR_PPLL1_RETRY_TIMES_CNT_MASK              0x00380000
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_ST_CLK_DDR_PPLL1_SHIFT                      22
#define PERI_CRG_DDR_PPLL1_DEBUG_STATE_ST_CLK_DDR_PPLL1_MASK                       0x00400000
#define PERI_CRG_AUTOFSCTRL0                       0x3500
#define PERI_CRG_AUTOFSCTRL1                       0x3504
#define PERI_CRG_AUTOFSCTRL2                       0x3508
#define PERI_CRG_AUTOFSCTRL3                       0x3510
#define PERI_CRG_AUTOFSCTRL4                       0x3514
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_IN_SYSBUS_SHIFT                              0
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_IN_SYSBUS_MASK                               0x000003ff
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_SYSBUS_SHIFT                             10
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_OUT_SYSBUS_MASK                              0x000ffc00
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_SYSBUS_SHIFT                          20
#define PERI_CRG_AUTOFSCTRL4_DEBOUNCE_BYPASS_SYSBUS_MASK                           0x00100000
#define PERI_CRG_AUTOFSCTRL4_AUTOFS_EN_SYSBUS_SHIFT                                31
#define PERI_CRG_AUTOFSCTRL4_AUTOFS_EN_SYSBUS_MASK                                 0x80000000
#define PERI_CRG_AUTOFSCTRL5                       0x3518
#define PERI_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_SYSBUS_DATA_GPLL_SHIFT                   0
#define PERI_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_SYSBUS_DATA_GPLL_MASK                    0x0000003f
#define PERI_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_SYSBUS_DATA_LPPLL_SHIFT                  6
#define PERI_CRG_AUTOFSCTRL5_DIV_AUTO_CLK_SYSBUS_DATA_LPPLL_MASK                   0x00000fc0
#define PERI_CRG_AUTOFSCTRL6                       0x3520
#define PERI_CRG_AUTOFSCTRL7                       0x3524
#define PERI_CRG_AUTOFSCTRL8                       0x3528
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_IN_CFGBUS_SHIFT                              0
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_IN_CFGBUS_MASK                               0x000003ff
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_OUT_CFGBUS_SHIFT                             10
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_OUT_CFGBUS_MASK                              0x000ffc00
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_BYPASS_CFGBUS_SHIFT                          20
#define PERI_CRG_AUTOFSCTRL8_DEBOUNCE_BYPASS_CFGBUS_MASK                           0x00100000
#define PERI_CRG_AUTOFSCTRL8_AUTOFS_EN_CFGBUS_SHIFT                                31
#define PERI_CRG_AUTOFSCTRL8_AUTOFS_EN_CFGBUS_MASK                                 0x80000000
#define PERI_CRG_AUTOFSCTRL9                       0x352c
#define PERI_CRG_AUTOFSCTRL9_DIV_AUTO_CLK_CFGBUS_GPLL_SHIFT                        0
#define PERI_CRG_AUTOFSCTRL9_DIV_AUTO_CLK_CFGBUS_GPLL_MASK                         0x0000003f
#define PERI_CRG_AUTOFSCTRL9_DIV_AUTO_CLK_CFGBUS_LPPLL_SHIFT                       6
#define PERI_CRG_AUTOFSCTRL9_DIV_AUTO_CLK_CFGBUS_LPPLL_MASK                        0x00000fc0
#define PERI_CRG_AUTOFSCTRL10                      0x3530
#define PERI_CRG_AUTOFSCTRL11                      0x3534
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_IN_XCTRL_CPU_SHIFT                          0
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_IN_XCTRL_CPU_MASK                           0x000003ff
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_OUT_XCTRL_CPU_SHIFT                         10
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_OUT_XCTRL_CPU_MASK                          0x000ffc00
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_BYPASS_XCTRL_CPU_SHIFT                      20
#define PERI_CRG_AUTOFSCTRL11_DEBOUNCE_BYPASS_XCTRL_CPU_MASK                       0x00100000
#define PERI_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_XCTRL_CPU_SHIFT                         21
#define PERI_CRG_AUTOFSCTRL11_DIV_AUTO_CLK_XCTRL_CPU_MASK                          0x07e00000
#define PERI_CRG_AUTOFSCTRL11_AUTOFS_EN_XCTRL_CPU_SHIFT                            31
#define PERI_CRG_AUTOFSCTRL11_AUTOFS_EN_XCTRL_CPU_MASK                             0x80000000
#define PERI_CRG_AUTOFSCTRL12                      0x3538
#define PERI_CRG_AUTOFSCTRL13                      0x353c
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_IN_XCTRL_DDR_SHIFT                          0
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_IN_XCTRL_DDR_MASK                           0x000003ff
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_OUT_XCTRL_DDR_SHIFT                         10
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_OUT_XCTRL_DDR_MASK                          0x000ffc00
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_BYPASS_XCTRL_DDR_SHIFT                      20
#define PERI_CRG_AUTOFSCTRL13_DEBOUNCE_BYPASS_XCTRL_DDR_MASK                       0x00100000
#define PERI_CRG_AUTOFSCTRL13_DIV_AUTO_CLK_XCTRL_DDR_SHIFT                         21
#define PERI_CRG_AUTOFSCTRL13_DIV_AUTO_CLK_XCTRL_DDR_MASK                          0x07e00000
#define PERI_CRG_AUTOFSCTRL13_AUTOFS_EN_XCTRL_DDR_SHIFT                            31
#define PERI_CRG_AUTOFSCTRL13_AUTOFS_EN_XCTRL_DDR_MASK                             0x80000000
#define PERI_CRG_AUTOFSCTRL14                      0x3540
#define PERI_CRG_AUTOFSCTRL15                      0x3544
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_IN_TIME_MAINBUS_SHIFT                       0
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_IN_TIME_MAINBUS_MASK                        0x000003ff
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_OUT_TIME_MAINBUS_SHIFT                      10
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_OUT_TIME_MAINBUS_MASK                       0x000ffc00
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_BYPASS_MAINBUS_SHIFT                        20
#define PERI_CRG_AUTOFSCTRL15_DEBOUNCE_BYPASS_MAINBUS_MASK                         0x00100000
#define PERI_CRG_AUTOFSCTRL15_AUTOFS_EN_MAINBUS_SHIFT                              30
#define PERI_CRG_AUTOFSCTRL15_AUTOFS_EN_MAINBUS_MASK                               0x40000000
#define PERI_CRG_AUTOFSCTRL15_AUTOGT_BYPASS_MAINBUS_LPCTRL_SHIFT                   31
#define PERI_CRG_AUTOFSCTRL15_AUTOGT_BYPASS_MAINBUS_LPCTRL_MASK                    0x80000000
#define PERI_CRG_AUTOFSCTRL16                      0x3548
#define PERI_CRG_AUTOFSCTRL16_DIV_AUTO_CLK_MAINBUS_GPLL_SHIFT                      0
#define PERI_CRG_AUTOFSCTRL16_DIV_AUTO_CLK_MAINBUS_GPLL_MASK                       0x0000003f
#define PERI_CRG_AUTOFSCTRL16_DIV_AUTO_CLK_MAINBUS_LPPLL_SHIFT                     6
#define PERI_CRG_AUTOFSCTRL16_DIV_AUTO_CLK_MAINBUS_LPPLL_MASK                      0x00000fc0
#define PERI_CRG_PERICTRL9                         0x3560
#define PERI_CRG_PERICTRL9_DEBOUNCE_IN_TIME_DFICLK_OFF_SHIFT                       0
#define PERI_CRG_PERICTRL9_DEBOUNCE_IN_TIME_DFICLK_OFF_MASK                        0x000003ff
#define PERI_CRG_PERICTRL9_DEBOUNCE_OUT_TIME_DFICLK_OFF_SHIFT                      10
#define PERI_CRG_PERICTRL9_DEBOUNCE_OUT_TIME_DFICLK_OFF_MASK                       0x000ffc00
#define PERI_CRG_PERICTRL9_DEBOUNCE_BYPASS_DFICLK_OFF_SHIFT                        20
#define PERI_CRG_PERICTRL9_DEBOUNCE_BYPASS_DFICLK_OFF_MASK                         0x00100000
#define PERI_CRG_PERICTRL9_MAINBUS_CTRL_DFICLK_BYPASS_SHIFT                        21
#define PERI_CRG_PERICTRL9_MAINBUS_CTRL_DFICLK_BYPASS_MASK                         0x00200000
#define PERI_CRG_PERICTRL9_AUTOGT_CLK_DDR_DFICLK_BYPASS_SHIFT                      22
#define PERI_CRG_PERICTRL9_AUTOGT_CLK_DDR_DFICLK_BYPASS_MASK                       0x00400000
#define PERI_CRG_PERICTRL9_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DDR_BYPASS_SHIFT    24
#define PERI_CRG_PERICTRL9_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DDR_BYPASS_MASK     0x0f000000
#define PERI_CRG_PERICTRL10                        0x3564
#define PERI_CRG_PERICTRL10_AUTOGT_CLK_DDR_DFICLK_VOTE_BYPASS_SHIFT                0
#define PERI_CRG_PERICTRL10_AUTOGT_CLK_DDR_DFICLK_VOTE_BYPASS_MASK                 0x0000ffff
#define PERI_CRG_CLKGT18_SET                       0x3570
#define PERI_CRG_CLKGT18_SET_PMPU_ACLK_EN_UHA0_SHIFT                               0
#define PERI_CRG_CLKGT18_SET_PMPU_ACLK_EN_UHA1_SHIFT                               1
#define PERI_CRG_CLKGT18_SET_PMPU_ACLK_EN_UHA2_SHIFT                               2
#define PERI_CRG_CLKGT18_SET_PMPU_ACLK_EN_UHA3_SHIFT                               3
#define PERI_CRG_CLKGT18_CLR                       0x3574
#define PERI_CRG_CLKGT18_CLR_PMPU_ACLK_EN_UHA0_SHIFT                               0
#define PERI_CRG_CLKGT18_CLR_PMPU_ACLK_EN_UHA1_SHIFT                               1
#define PERI_CRG_CLKGT18_CLR_PMPU_ACLK_EN_UHA2_SHIFT                               2
#define PERI_CRG_CLKGT18_CLR_PMPU_ACLK_EN_UHA3_SHIFT                               3
#define PERI_CRG_CLKGT18_READ                      0x3578
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA0_SHIFT                              0
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA0_MASK                               0x00000001
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA1_SHIFT                              1
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA1_MASK                               0x00000002
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA2_SHIFT                              2
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA2_MASK                               0x00000004
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA3_SHIFT                              3
#define PERI_CRG_CLKGT18_READ_PMPU_ACLK_EN_UHA3_MASK                               0x00000008
#define PERI_CRG_CLKST18                           0x357c
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA0_SHIFT                                0
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA0_MASK                                 0x00000001
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA1_SHIFT                                1
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA1_MASK                                 0x00000002
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA2_SHIFT                                2
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA2_MASK                                 0x00000004
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA3_SHIFT                                3
#define PERI_CRG_CLKST18_PMPU_ACLK_GT_ST_UHA3_MASK                                 0x00000008
#define PERI_CRG_PERICTRL11                        0x3580
#define PERI_CRG_PERICTRL11_LPIS_NOC_TGT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT      0
#define PERI_CRG_PERICTRL11_LPIS_NOC_TGT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK       0x00000007
#define PERI_CRG_PERICTRL11_LPIS_NOC_INI_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT      3
#define PERI_CRG_PERICTRL11_LPIS_NOC_INI_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK       0x00000018
#define PERI_CRG_PERICTRL11_HSS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_7TO2_SHIFT 5
#define PERI_CRG_PERICTRL11_HSS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_7TO2_MASK  0x000007e0
#define PERI_CRG_PERICTRL11_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     12
#define PERI_CRG_PERICTRL11_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x000ff000
#define PERI_CRG_PERICTRL11_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT   20
#define PERI_CRG_PERICTRL11_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK    0x00700000
#define PERI_CRG_PERICTRL11_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT 23
#define PERI_CRG_PERICTRL11_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK  0xff800000
#define PERI_CRG_PERICTRL12                        0x3584
#define PERI_CRG_PERICTRL13                        0x3588
#define PERI_CRG_PERICTRL13_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     0
#define PERI_CRG_PERICTRL13_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x00001fff
#define PERI_CRG_PERICTRL14                        0x358c
#define PERI_CRG_PERICTRL15                        0x3590
#define PERI_CRG_PERICTRL15_DMA_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT         0
#define PERI_CRG_PERICTRL15_DMA_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK          0x0000007f
#define PERI_CRG_PERICTRL16                        0x3594
#define PERI_CRG_PERICTRL16_MINIISP_IDLE_FLAG_SYSBUS_BYPASS_SHIFT                  0
#define PERI_CRG_PERICTRL16_MINIISP_IDLE_FLAG_SYSBUS_BYPASS_MASK                   0x00000001
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DMA_1_SYSBUS_BYPASS_SHIFT                    1
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DMA_1_SYSBUS_BYPASS_MASK                     0x00000002
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DMA_0_SYSBUS_BYPASS_SHIFT                    2
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DMA_0_SYSBUS_BYPASS_MASK                     0x00000004
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DRAM_BIST_PERI_SYSBUS_BYPASS_SHIFT           3
#define PERI_CRG_PERICTRL16_IDLE_FLAG_DRAM_BIST_PERI_SYSBUS_BYPASS_MASK            0x00000008
#define PERI_CRG_PERICTRL16_XCTRL_CPU_BUS_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     4
#define PERI_CRG_PERICTRL16_XCTRL_CPU_BUS_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x00000010
#define PERI_CRG_PERICTRL16_IDLE_FLAG_PERFSTAT_XRCP_SYSBUS_BYPASS_SHIFT            5
#define PERI_CRG_PERICTRL16_IDLE_FLAG_PERFSTAT_XRCP_SYSBUS_BYPASS_MASK             0x00000020
#define PERI_CRG_PERICTRL16_IDLE_FLAG_SMMU_TBU0_PERI_SYSBUS_BYPASS_SHIFT           6
#define PERI_CRG_PERICTRL16_IDLE_FLAG_SMMU_TBU0_PERI_SYSBUS_BYPASS_MASK            0x00000040
#define PERI_CRG_PERICTRL16_IDLE_FLAG_PMHUB_DCC_BYPASS_SHIFT                       7
#define PERI_CRG_PERICTRL16_IDLE_FLAG_PMHUB_DCC_BYPASS_MASK                        0x00000080
#define PERI_CRG_PERICTRL16_IDLE_FLAG_SMMU_TBU2_PERI_SYSBUS_BYPASS_SHIFT           8
#define PERI_CRG_PERICTRL16_IDLE_FLAG_SMMU_TBU2_PERI_SYSBUS_BYPASS_MASK            0x00000100
#define PERI_CRG_PERICTRL16_DMA_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT      9
#define PERI_CRG_PERICTRL16_DMA_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK       0x1ffffe00
#define PERI_CRG_PERICTRL17                        0x3598
#define PERI_CRG_PERICTRL17_HSS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_1TO0_SHIFT 2
#define PERI_CRG_PERICTRL17_HSS1_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_1TO0_MASK  0x0000000c
#define PERI_CRG_PERICTRL17_HSS2_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     4
#define PERI_CRG_PERICTRL17_HSS2_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x00000030
#define PERI_CRG_PERICTRL17_XRSE_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     6
#define PERI_CRG_PERICTRL17_XRSE_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x00000040
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_TCUBIST_SYSBUS_BYPASS_SHIFT         7
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_TCUBIST_SYSBUS_BYPASS_MASK          0x00000080
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_6_SYSBUS_BYPASS_SHIFT               8
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_6_SYSBUS_BYPASS_MASK                0x00000100
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_1_SYSBUS_BYPASS_SHIFT               9
#define PERI_CRG_PERICTRL17_IDLE_FLAG_PERFSTAT_1_SYSBUS_BYPASS_MASK                0x00000200
#define PERI_CRG_PERICTRL17_CPU_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT      24
#define PERI_CRG_PERICTRL17_CPU_NOC_PORT_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK       0x01000000
#define PERI_CRG_PERICTRL17_XCTRL_DDR_BUS_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT     25
#define PERI_CRG_PERICTRL17_XCTRL_DDR_BUS_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK      0x02000000
#define PERI_CRG_PERICTRL17_BBIP_IDLE_STATUS_BYPASS_SHIFT                          26
#define PERI_CRG_PERICTRL17_BBIP_IDLE_STATUS_BYPASS_MASK                           0x04000000
#define PERI_CRG_PERICTRL17_IDLE_FLAG_XRCP_SYSBUS_BYPASS_SHIFT                     27
#define PERI_CRG_PERICTRL17_IDLE_FLAG_XRCP_SYSBUS_BYPASS_MASK                      0x08000000
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SCE_SEC_SYSBUS_BYPASS_SHIFT                  28
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SCE_SEC_SYSBUS_BYPASS_MASK                   0x10000000
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SCE_COMM_SYSBUS_BYPASS_SHIFT                 29
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SCE_COMM_SYSBUS_BYPASS_MASK                  0x20000000
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SMMU_TBU1_PERI_SYSBUS_BYPASS_SHIFT           30
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SMMU_TBU1_PERI_SYSBUS_BYPASS_MASK            0x40000000
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SMMU_TCU_PERI_SYSBUS_BYPASS_SHIFT            31
#define PERI_CRG_PERICTRL17_IDLE_FLAG_SMMU_TCU_PERI_SYSBUS_BYPASS_MASK             0x80000000
#define PERI_CRG_PERICTRL18                        0x359c
#define PERI_CRG_PERICTRL19                        0x35a0
#define PERI_CRG_PERICTRL20                        0x35a4
#define PERI_CRG_PERICTRL21                        0x35a8
#define PERI_CRG_PERICTRL22                        0x35ac
#define PERI_CRG_PERICTRL23                        0x35b0
#define PERI_CRG_PERICTRL23_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSBUS_BYPASS_SHIFT   0
#define PERI_CRG_PERICTRL23_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSBUS_BYPASS_MASK    0x03ffffff
#define PERI_CRG_PERICTRL24                        0x35b4
#define PERI_CRG_PERICTRL25                        0x35b8
#define PERI_CRG_PERICTRL26                        0x35bc
#define PERI_CRG_PERICTRL27                        0x35c0
#define PERI_CRG_PERICTRL28                        0x35c4
#define PERI_CRG_PERICTRL29                        0x35c8
#define PERI_CRG_PERICTRL30                        0x35cc
#define PERI_CRG_PERICTRL31                        0x35d0
#define PERI_CRG_PERICTRL32                        0x35d4
#define PERI_CRG_PERICTRL33                        0x35d8
#define PERI_CRG_PERICTRL34                        0x35dc
#define PERI_CRG_PERICTRL34_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_BYPASS_SHIFT         0
#define PERI_CRG_PERICTRL34_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_BYPASS_MASK          0x000fffff
#define PERI_CRG_PERICTRL34_SYSCFG_NOC_TGT_NO_PENDING_TRANS_CPU_BYPASS_SHIFT       20
#define PERI_CRG_PERICTRL34_SYSCFG_NOC_TGT_NO_PENDING_TRANS_CPU_BYPASS_MASK        0x00100000
#define PERI_CRG_PERICTRL34_XCTRL_CPU_BUS_NO_PENDING_TRANS_CPU_BYPASS_SHIFT        21
#define PERI_CRG_PERICTRL34_XCTRL_CPU_BUS_NO_PENDING_TRANS_CPU_BYPASS_MASK         0x00200000
#define PERI_CRG_PERICTRL35                        0x35e0
#define PERI_CRG_PERICTRL36                        0x35e4
#define PERI_CRG_PERICTRL37                        0x35e8
#define PERI_CRG_PERICTRL38                        0x35ec
#define PERI_CRG_PERICTRL38_NPU_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT         1
#define PERI_CRG_PERICTRL38_NPU_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK          0x00000006
#define PERI_CRG_PERICTRL38_CPU_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT         3
#define PERI_CRG_PERICTRL38_CPU_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK          0x00000008
#define PERI_CRG_PERICTRL38_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT        4
#define PERI_CRG_PERICTRL38_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK         0x00000010
#define PERI_CRG_PERICTRL38_XRSE_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT        5
#define PERI_CRG_PERICTRL38_XRSE_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK         0x00000020
#define PERI_CRG_PERICTRL38_LPIS_NOC_TGT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT         6
#define PERI_CRG_PERICTRL38_LPIS_NOC_TGT_NO_PENDING_TRANS_CFG_BYPASS_MASK          0x00000040
#define PERI_CRG_PERICTRL38_HSS2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT        7
#define PERI_CRG_PERICTRL38_HSS2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK         0x00000080
#define PERI_CRG_PERICTRL38_GPUCFG_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT      8
#define PERI_CRG_PERICTRL38_GPUCFG_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK       0x0000ff00
#define PERI_CRG_PERICTRL38_IDLE_FLAG_SMMU_TBU2_PERI_CFG_BYPASS_SHIFT              16
#define PERI_CRG_PERICTRL38_IDLE_FLAG_SMMU_TBU2_PERI_CFG_BYPASS_MASK               0x00010000
#define PERI_CRG_PERICTRL38_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT     17
#define PERI_CRG_PERICTRL38_NPU_CFG_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK      0x03fe0000
#define PERI_CRG_PERICTRL38_XCTRL_DDR_BUS_NO_PENDING_TRANS_CFG_BYPASS_SHIFT        26
#define PERI_CRG_PERICTRL38_XCTRL_DDR_BUS_NO_PENDING_TRANS_CFG_BYPASS_MASK         0x04000000
#define PERI_CRG_PERICTRL38_XCTRL_CPU_BUS_NO_PENDING_TRANS_CFG_BYPASS_SHIFT        27
#define PERI_CRG_PERICTRL38_XCTRL_CPU_BUS_NO_PENDING_TRANS_CFG_BYPASS_MASK         0x08000000
#define PERI_CRG_PERICTRL38_MEDIA2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT      28
#define PERI_CRG_PERICTRL38_MEDIA2_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK       0x30000000
#define PERI_CRG_PERICTRL6                         0x3600
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_CPU_CRG_BYPASS_SHIFT                        4
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_CPU_CRG_BYPASS_MASK                         0x00000010
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_GPU_CRG_BYPASS_SHIFT                        5
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_GPU_CRG_BYPASS_MASK                         0x00000020
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_MEDIA1_CRG_BYPASS_SHIFT                     8
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_MEDIA1_CRG_BYPASS_MASK                      0x00000100
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_NPU_CRG_BYPASS_SHIFT                        10
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_NPU_CRG_BYPASS_MASK                         0x00000400
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_MEDIA1_SUBSYS_BYPASS_SHIFT                  11
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_MEDIA1_SUBSYS_BYPASS_MASK                   0x00000800
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_XCTRL_DDR_CRG_BYPASS_SHIFT                  13
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_XCTRL_DDR_CRG_BYPASS_MASK                   0x00002000
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_GPU_SUBCHIP_CRG_BYPASS_SHIFT                14
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_GPU_SUBCHIP_CRG_BYPASS_MASK                 0x00004000
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_CPU_SUBCHIP_CRG_BYPASS_SHIFT                15
#define PERI_CRG_PERICTRL6_CLKRST_FLAG_CPU_SUBCHIP_CRG_BYPASS_MASK                 0x00008000
#define PERI_CRG_AUTOFSCTRL20                      0x3660
#define PERI_CRG_AUTOFSCTRL21                      0x3664
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_IN_TIME_CPU_BUS_SHIFT                       0
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_IN_TIME_CPU_BUS_MASK                        0x000003ff
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_OUT_TIME_CPU_BUS_SHIFT                      10
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_OUT_TIME_CPU_BUS_MASK                       0x000ffc00
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_BYPASS_CPU_BUS_SHIFT                        20
#define PERI_CRG_AUTOFSCTRL21_DEBOUNCE_BYPASS_CPU_BUS_MASK                         0x00100000
#define PERI_CRG_AUTOFSCTRL21_DIV_AUTO_CLK_CPU_BUS_SHIFT                           21
#define PERI_CRG_AUTOFSCTRL21_DIV_AUTO_CLK_CPU_BUS_MASK                            0x07e00000
#define PERI_CRG_AUTOFSCTRL21_AUTOFS_EN_CPU_BUS_SHIFT                              31
#define PERI_CRG_AUTOFSCTRL21_AUTOFS_EN_CPU_BUS_MASK                               0x80000000
#define PERI_CRG_PERICTRL39                        0x3700
#define PERI_CRG_PERICTRL40                        0x3704
#define PERI_CRG_PERICTRL41                        0x3708
#define PERI_CRG_PERICTRL42                        0x370c
#define PERI_CRG_PERICTRL43                        0x3710
#define PERI_CRG_PERICTRL43_CPU_NOC_PORT_NO_PENDING_TRANS_XCTRLCPU_BYPASS_SHIFT    0
#define PERI_CRG_PERICTRL43_CPU_NOC_PORT_NO_PENDING_TRANS_XCTRLCPU_BYPASS_MASK     0x0000001f
#define PERI_CRG_PERICTRL43_IDLE_FLAG_XCTRL_CPU_M3_BYPASS_SHIFT                    5
#define PERI_CRG_PERICTRL43_IDLE_FLAG_XCTRL_CPU_M3_BYPASS_MASK                     0x00000020
#define PERI_CRG_PERICTRL43_XCTRL_CPU_BUS_NO_PENDING_TRANS_BYPASS_SHIFT            6
#define PERI_CRG_PERICTRL43_XCTRL_CPU_BUS_NO_PENDING_TRANS_BYPASS_MASK             0x00000040
#define PERI_CRG_PERICTRL44                        0x3714
#define PERI_CRG_PERICTRL45                        0x3718
#define PERI_CRG_PERICTRL46                        0x371c
#define PERI_CRG_PERICTRL47                        0x3720
#define PERI_CRG_PERICTRL50                        0x3800
#define PERI_CRG_PERICTRL50_M2CUB_NO_PENDING_MAIN_BYPASS_SHIFT                     0
#define PERI_CRG_PERICTRL50_M2CUB_NO_PENDING_MAIN_BYPASS_MASK                      0x00000001
#define PERI_CRG_PERICTRL50_M1CUB_SRT_IDLE_MAIN_BYPASS_SHIFT                       1
#define PERI_CRG_PERICTRL50_M1CUB_SRT_IDLE_MAIN_BYPASS_MASK                        0x00000002
#define PERI_CRG_PERICTRL50_M1CUB_AA_CUB_IDLE_MAIN_BYPASS_SHIFT                    2
#define PERI_CRG_PERICTRL50_M1CUB_AA_CUB_IDLE_MAIN_BYPASS_MASK                     0x00000004
#define PERI_CRG_PERICTRL50_M1CUB_AA_MS_IDLE_MAIN_BYPASS_SHIFT                     3
#define PERI_CRG_PERICTRL50_M1CUB_AA_MS_IDLE_MAIN_BYPASS_MASK                      0x00000008
#define PERI_CRG_PERICTRL50_M1CUB_NO_PENDING_MAIN_BYPASS_SHIFT                     4
#define PERI_CRG_PERICTRL50_M1CUB_NO_PENDING_MAIN_BYPASS_MASK                      0x00000010
#define PERI_CRG_PERICTRL50_DISP_CUB_NO_PENDING_MAIN_BYPASS_SHIFT                  5
#define PERI_CRG_PERICTRL50_DISP_CUB_NO_PENDING_MAIN_BYPASS_MASK                   0x00000020
#define PERI_CRG_PERICTRL50_DISP_CUB_AA_IDLE_MAIN_BYPASS_SHIFT                     6
#define PERI_CRG_PERICTRL50_DISP_CUB_AA_IDLE_MAIN_BYPASS_MASK                      0x00000040
#define PERI_CRG_PERICTRL50_IDLE_FLAG_NPU2PERI_CUB_MAIN_BYPASS_SHIFT               7
#define PERI_CRG_PERICTRL50_IDLE_FLAG_NPU2PERI_CUB_MAIN_BYPASS_MASK                0x00000080
#define PERI_CRG_PERICTRL50_GPU_CUB_SRT_IDLE_MAIN_BYPASS_SHIFT                     8
#define PERI_CRG_PERICTRL50_GPU_CUB_SRT_IDLE_MAIN_BYPASS_MASK                      0x00000100
#define PERI_CRG_PERICTRL50_GPU_CUB_AA_IDLE_MAIN_BYPASS_SHIFT                      9
#define PERI_CRG_PERICTRL50_GPU_CUB_AA_IDLE_MAIN_BYPASS_MASK                       0x00000200
#define PERI_CRG_PERICTRL50_GPU_CUB_NO_PENDING_MAIN_BYPASS_SHIFT                   10
#define PERI_CRG_PERICTRL50_GPU_CUB_NO_PENDING_MAIN_BYPASS_MASK                    0x00000400
#define PERI_CRG_PERICTRL50_IDLE_FLAG_GPU2PERI_CUB_MAIN_BYPASS_SHIFT               11
#define PERI_CRG_PERICTRL50_IDLE_FLAG_GPU2PERI_CUB_MAIN_BYPASS_MASK                0x00000800
#define PERI_CRG_PERICTRL50_CPU_AA_IDLE_MAIN_BYPASS_SHIFT                          12
#define PERI_CRG_PERICTRL50_CPU_AA_IDLE_MAIN_BYPASS_MASK                           0x00001000
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_DDR_MAIN_BYPASS_SHIFT              13
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_DDR_MAIN_BYPASS_MASK               0x00002000
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_UB_MAIN_BYPASS_SHIFT               14
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_UB_MAIN_BYPASS_MASK                0x00004000
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_UHA_MAIN_BYPASS_SHIFT              15
#define PERI_CRG_PERICTRL50_IDLE_CPU_FASTWAKEUP_UHA_MAIN_BYPASS_MASK               0x00008000
#define PERI_CRG_PERICTRL50_NPU_SUBCHIP_AA_IDLE_MAIN_BYPASS_SHIFT                  16
#define PERI_CRG_PERICTRL50_NPU_SUBCHIP_AA_IDLE_MAIN_BYPASS_MASK                   0x00010000
#define PERI_CRG_PERICTRL50_IDLE_FLAG_PERFSTAT_CPU_MAIN_BYPASS_SHIFT               17
#define PERI_CRG_PERICTRL50_IDLE_FLAG_PERFSTAT_CPU_MAIN_BYPASS_MASK                0x00020000
#define PERI_CRG_PERICTRL50_MEDIA2_NOC_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT          18
#define PERI_CRG_PERICTRL50_MEDIA2_NOC_NO_PENDING_TRANS_MAIN_BYPASS_MASK           0x03fc0000
#define PERI_CRG_PERICTRL51                        0x3804
#define PERI_CRG_PERICTRL51_IDLE_FLAG_PERFSTAT_56_M1CUB_MAIN_BYPASS_SHIFT          1
#define PERI_CRG_PERICTRL51_IDLE_FLAG_PERFSTAT_56_M1CUB_MAIN_BYPASS_MASK           0x00000002
#define PERI_CRG_PERICTRL51_IDLE_FLAG_PERFSTAT_55_M1CUB_MAIN_BYPASS_SHIFT          2
#define PERI_CRG_PERICTRL51_IDLE_FLAG_PERFSTAT_55_M1CUB_MAIN_BYPASS_MASK           0x00000004
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRD_BYPASS_SHIFT               8
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRD_BYPASS_MASK                0x00000100
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRC_BYPASS_SHIFT               9
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRC_BYPASS_MASK                0x00000200
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRB_BYPASS_SHIFT               10
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRB_BYPASS_MASK                0x00000400
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRA_BYPASS_SHIFT               11
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DMC_UHA_VWDB_DDRA_BYPASS_MASK                0x00000800
#define PERI_CRG_PERICTRL51_SYSMEM23_SRT_IDLE_MAIN_BYPASS_SHIFT                    12
#define PERI_CRG_PERICTRL51_SYSMEM23_SRT_IDLE_MAIN_BYPASS_MASK                     0x00001000
#define PERI_CRG_PERICTRL51_SYSMEM01_SRT_IDLE_MAIN_BYPASS_SHIFT                    13
#define PERI_CRG_PERICTRL51_SYSMEM01_SRT_IDLE_MAIN_BYPASS_MASK                     0x00002000
#define PERI_CRG_PERICTRL51_SYSMEM23_AA_IDLE_MAIN_BYPASS_SHIFT                     14
#define PERI_CRG_PERICTRL51_SYSMEM23_AA_IDLE_MAIN_BYPASS_MASK                      0x00004000
#define PERI_CRG_PERICTRL51_SYSMEM01_AA_IDLE_MAIN_BYPASS_SHIFT                     15
#define PERI_CRG_PERICTRL51_SYSMEM01_AA_IDLE_MAIN_BYPASS_MASK                      0x00008000
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_3_MAIN_BYPASS_SHIFT                      16
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_3_MAIN_BYPASS_MASK                       0x00010000
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_2_MAIN_BYPASS_SHIFT                      17
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_2_MAIN_BYPASS_MASK                       0x00020000
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_1_MAIN_BYPASS_SHIFT                      18
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_1_MAIN_BYPASS_MASK                       0x00040000
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_0_MAIN_BYPASS_SHIFT                      19
#define PERI_CRG_PERICTRL51_UHA_NOPENDING_0_MAIN_BYPASS_MASK                       0x00080000
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_3_MAIN_BYPASS_SHIFT                   20
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_3_MAIN_BYPASS_MASK                    0x00100000
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_3_MAIN_BYPASS_SHIFT                   21
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_3_MAIN_BYPASS_MASK                    0x00200000
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_2_MAIN_BYPASS_SHIFT                   22
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_2_MAIN_BYPASS_MASK                    0x00400000
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_2_MAIN_BYPASS_SHIFT                   23
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_2_MAIN_BYPASS_MASK                    0x00800000
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_1_MAIN_BYPASS_SHIFT                   24
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_1_MAIN_BYPASS_MASK                    0x01000000
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_1_MAIN_BYPASS_SHIFT                   25
#define PERI_CRG_PERICTRL51_UAS_RD_NOPENDING_1_MAIN_BYPASS_MASK                    0x02000000
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_0_MAIN_BYPASS_SHIFT                   26
#define PERI_CRG_PERICTRL51_USA_WR_NOPENDING_0_MAIN_BYPASS_MASK                    0x04000000
#define PERI_CRG_PERICTRL51_USA_RD_NOPENDING_0_MAIN_BYPASS_SHIFT                   27
#define PERI_CRG_PERICTRL51_USA_RD_NOPENDING_0_MAIN_BYPASS_MASK                    0x08000000
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DRAM_BIST_SYSCUB_MAIN_BYPASS_SHIFT           28
#define PERI_CRG_PERICTRL51_IDLE_FLAG_DRAM_BIST_SYSCUB_MAIN_BYPASS_MASK            0x10000000
#define PERI_CRG_PERICTRL51_M2CUB_AA_CUB_IDLE_MAIN_BYPASS_SHIFT                    30
#define PERI_CRG_PERICTRL51_M2CUB_AA_CUB_IDLE_MAIN_BYPASS_MASK                     0x40000000
#define PERI_CRG_PERICTRL51_M2CUB_AA_MS_IDLE_MAIN_BYPASS_SHIFT                     31
#define PERI_CRG_PERICTRL51_M2CUB_AA_MS_IDLE_MAIN_BYPASS_MASK                      0x80000000
#define PERI_CRG_PERICTRL52                        0x3808
#define PERI_CRG_PERICTRL52_SYSCFG_NOC_TGT_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT      0
#define PERI_CRG_PERICTRL52_SYSCFG_NOC_TGT_NO_PENDING_TRANS_MAIN_BYPASS_MASK       0x00000001
#define PERI_CRG_PERICTRL52_SYSDATA_NOC_TGT_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT     1
#define PERI_CRG_PERICTRL52_SYSDATA_NOC_TGT_NO_PENDING_TRANS_MAIN_BYPASS_MASK      0x00000006
#define PERI_CRG_PERICTRL52_BROADCAST_NOC_PORT_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT  3
#define PERI_CRG_PERICTRL52_BROADCAST_NOC_PORT_NO_PENDING_TRANS_MAIN_BYPASS_MASK   0x0007fff8
#define PERI_CRG_PERICTRL52_DPU_NOC_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT             19
#define PERI_CRG_PERICTRL52_DPU_NOC_NO_PENDING_TRANS_MAIN_BYPASS_MASK              0x07f80000
#define PERI_CRG_PERICTRL52_MEDIA1_NOC_NO_PENDING_TRANS_MAIN_BYPASS_SHIFT          27
#define PERI_CRG_PERICTRL52_MEDIA1_NOC_NO_PENDING_TRANS_MAIN_BYPASS_MASK           0x78000000
#define PERI_CRG_PERICTRL53                        0x380c
#define PERI_CRG_PERICTRL54                        0x3810
#define PERI_CRG_PERICTRL54_SYSCFG_NOC_TGT_NO_PENDING_TRANS_XCTRLDDR_BYPASS_SHIFT  0
#define PERI_CRG_PERICTRL54_SYSCFG_NOC_TGT_NO_PENDING_TRANS_XCTRLDDR_BYPASS_MASK   0x00000001
#define PERI_CRG_PERICTRL54_IDLE_FLAG_XCTRL_DDR_M3_XCTRLDDR_BYPASS_SHIFT           1
#define PERI_CRG_PERICTRL54_IDLE_FLAG_XCTRL_DDR_M3_XCTRLDDR_BYPASS_MASK            0x00000002
#define PERI_CRG_PERICTRL54_XCTRL_DDR_BUS_NO_PENDING_TRANS_XCTRLDDR_BYPASS_SHIFT   2
#define PERI_CRG_PERICTRL54_XCTRL_DDR_BUS_NO_PENDING_TRANS_XCTRLDDR_BYPASS_MASK    0x00000004
#define PERI_CRG_PERICTRL55                        0x3814
#define PERI_CRG_PERICTRL56                        0x3818
#define PERI_CRG_PERICTRL57                        0x381c
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_AA_IDLE_MS_MAIN_BYPASS_SHIFT                0
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_AA_IDLE_MS_MAIN_BYPASS_MASK                 0x00000001
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_AA_IDLE_CUB_MAIN_BYPASS_SHIFT               1
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_AA_IDLE_CUB_MAIN_BYPASS_MASK                0x00000002
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_SRT_IDLE_MAIN_BYPASS_SHIFT                  2
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_SRT_IDLE_MAIN_BYPASS_MASK                   0x00000004
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_NO_PENDING_MAIN_BYPASS_SHIFT                3
#define PERI_CRG_PERICTRL57_SYSCUB_TOP_NO_PENDING_MAIN_BYPASS_MASK                 0x00000008
#define PERI_CRG_PERICTRL57_IDLE_FLAG_DMC_USA_DRAIN_REQ_MAIN_BYPASS_SHIFT          4
#define PERI_CRG_PERICTRL57_IDLE_FLAG_DMC_USA_DRAIN_REQ_MAIN_BYPASS_MASK           0x00000010
#define PERI_CRG_PERICTRL57_IDLE_FLAG_DMC_USA_EFFICIENCY_REQ_MAIN_BYPASS_SHIFT     5
#define PERI_CRG_PERICTRL57_IDLE_FLAG_DMC_USA_EFFICIENCY_REQ_MAIN_BYPASS_MASK      0x00000020

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_peri_spinlock :  1;
        unsigned int gt_pclk_peri_timer_ns :  1;
        unsigned int gt_clk_peri_timer0    :  1;
        unsigned int gt_clk_peri_timer1    :  1;
        unsigned int gt_clk_peri_timer2    :  1;
        unsigned int gt_clk_peri_timer3    :  1;
        unsigned int gt_clk_peri_wdt0      :  1;
        unsigned int gt_clk_peri_wdt1      :  1;
        unsigned int gt_pclk_peri_wdt1     :  1;
        unsigned int gt_pclk_peri_wdt0     :  1;
        unsigned int gt_pclk_peri_ipc1     :  1;
        unsigned int gt_pclk_peri_ipc2     :  1;
        unsigned int gt_pclk_peri_ipc3     :  1;
        unsigned int gt_pclk_i2c0          :  1;
        unsigned int gt_pclk_i2c1          :  1;
        unsigned int gt_pclk_i2c2          :  1;
        unsigned int gt_pclk_i2c3          :  1;
        unsigned int gt_pclk_i2c4          :  1;
        unsigned int gt_pclk_i2c5          :  1;
        unsigned int gt_pclk_i2c6          :  1;
        unsigned int gt_pclk_i2c7          :  1;
        unsigned int gt_pclk_i2c8          :  1;
        unsigned int gt_pclk_i2c9          :  1;
        unsigned int gt_pclk_i2c11         :  1;
        unsigned int gt_pclk_i2c12         :  1;
        unsigned int gt_pclk_i2c13         :  1;
        unsigned int gt_pclk_i2c14         :  1;
        unsigned int gt_pclk_i2c15         :  1;
        unsigned int gt_pclk_i2c16         :  1;
        unsigned int gt_pclk_i2c17         :  1;
        unsigned int gt_pclk_i2c18         :  1;
        unsigned int gt_pclk_i2c19         :  1;
    } reg;
} peri_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_peri_spinlock :  1;
        unsigned int gt_pclk_peri_timer_ns :  1;
        unsigned int gt_clk_peri_timer0    :  1;
        unsigned int gt_clk_peri_timer1    :  1;
        unsigned int gt_clk_peri_timer2    :  1;
        unsigned int gt_clk_peri_timer3    :  1;
        unsigned int gt_clk_peri_wdt0      :  1;
        unsigned int gt_clk_peri_wdt1      :  1;
        unsigned int gt_pclk_peri_wdt1     :  1;
        unsigned int gt_pclk_peri_wdt0     :  1;
        unsigned int gt_pclk_peri_ipc1     :  1;
        unsigned int gt_pclk_peri_ipc2     :  1;
        unsigned int gt_pclk_peri_ipc3     :  1;
        unsigned int gt_pclk_i2c0          :  1;
        unsigned int gt_pclk_i2c1          :  1;
        unsigned int gt_pclk_i2c2          :  1;
        unsigned int gt_pclk_i2c3          :  1;
        unsigned int gt_pclk_i2c4          :  1;
        unsigned int gt_pclk_i2c5          :  1;
        unsigned int gt_pclk_i2c6          :  1;
        unsigned int gt_pclk_i2c7          :  1;
        unsigned int gt_pclk_i2c8          :  1;
        unsigned int gt_pclk_i2c9          :  1;
        unsigned int gt_pclk_i2c11         :  1;
        unsigned int gt_pclk_i2c12         :  1;
        unsigned int gt_pclk_i2c13         :  1;
        unsigned int gt_pclk_i2c14         :  1;
        unsigned int gt_pclk_i2c15         :  1;
        unsigned int gt_pclk_i2c16         :  1;
        unsigned int gt_pclk_i2c17         :  1;
        unsigned int gt_pclk_i2c18         :  1;
        unsigned int gt_pclk_i2c19         :  1;
    } reg;
} peri_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_peri_spinlock :  1;
        unsigned int gt_pclk_peri_timer_ns :  1;
        unsigned int gt_clk_peri_timer0    :  1;
        unsigned int gt_clk_peri_timer1    :  1;
        unsigned int gt_clk_peri_timer2    :  1;
        unsigned int gt_clk_peri_timer3    :  1;
        unsigned int gt_clk_peri_wdt0      :  1;
        unsigned int gt_clk_peri_wdt1      :  1;
        unsigned int gt_pclk_peri_wdt1     :  1;
        unsigned int gt_pclk_peri_wdt0     :  1;
        unsigned int gt_pclk_peri_ipc1     :  1;
        unsigned int gt_pclk_peri_ipc2     :  1;
        unsigned int gt_pclk_peri_ipc3     :  1;
        unsigned int gt_pclk_i2c0          :  1;
        unsigned int gt_pclk_i2c1          :  1;
        unsigned int gt_pclk_i2c2          :  1;
        unsigned int gt_pclk_i2c3          :  1;
        unsigned int gt_pclk_i2c4          :  1;
        unsigned int gt_pclk_i2c5          :  1;
        unsigned int gt_pclk_i2c6          :  1;
        unsigned int gt_pclk_i2c7          :  1;
        unsigned int gt_pclk_i2c8          :  1;
        unsigned int gt_pclk_i2c9          :  1;
        unsigned int gt_pclk_i2c11         :  1;
        unsigned int gt_pclk_i2c12         :  1;
        unsigned int gt_pclk_i2c13         :  1;
        unsigned int gt_pclk_i2c14         :  1;
        unsigned int gt_pclk_i2c15         :  1;
        unsigned int gt_pclk_i2c16         :  1;
        unsigned int gt_pclk_i2c17         :  1;
        unsigned int gt_pclk_i2c18         :  1;
        unsigned int gt_pclk_i2c19         :  1;
    } reg;
} peri_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_peri_spinlock :  1;
        unsigned int st_pclk_peri_timer_ns :  1;
        unsigned int st_clk_peri_timer0    :  1;
        unsigned int st_clk_peri_timer1    :  1;
        unsigned int st_clk_peri_timer2    :  1;
        unsigned int st_clk_peri_timer3    :  1;
        unsigned int st_clk_peri_wdt0      :  1;
        unsigned int st_clk_peri_wdt1      :  1;
        unsigned int st_pclk_peri_wdt1     :  1;
        unsigned int st_pclk_peri_wdt0     :  1;
        unsigned int st_pclk_peri_ipc1     :  1;
        unsigned int st_pclk_peri_ipc2     :  1;
        unsigned int st_pclk_peri_ipc3     :  1;
        unsigned int st_pclk_i2c0          :  1;
        unsigned int st_pclk_i2c1          :  1;
        unsigned int st_pclk_i2c2          :  1;
        unsigned int st_pclk_i2c3          :  1;
        unsigned int st_pclk_i2c4          :  1;
        unsigned int st_pclk_i2c5          :  1;
        unsigned int st_pclk_i2c6          :  1;
        unsigned int st_pclk_i2c7          :  1;
        unsigned int st_pclk_i2c8          :  1;
        unsigned int st_pclk_i2c9          :  1;
        unsigned int st_pclk_i2c11         :  1;
        unsigned int st_pclk_i2c12         :  1;
        unsigned int st_pclk_i2c13         :  1;
        unsigned int st_pclk_i2c14         :  1;
        unsigned int st_pclk_i2c15         :  1;
        unsigned int st_pclk_i2c16         :  1;
        unsigned int st_pclk_i2c17         :  1;
        unsigned int st_pclk_i2c18         :  1;
        unsigned int st_pclk_i2c19         :  1;
    } reg;
} peri_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c0   :  1;
        unsigned int gt_clk_i2c1   :  1;
        unsigned int gt_clk_i2c2   :  1;
        unsigned int gt_clk_i2c3   :  1;
        unsigned int gt_clk_i2c4   :  1;
        unsigned int gt_clk_i2c5   :  1;
        unsigned int gt_clk_i2c6   :  1;
        unsigned int gt_clk_i2c7   :  1;
        unsigned int gt_clk_i2c8   :  1;
        unsigned int gt_clk_i2c9   :  1;
        unsigned int gt_clk_i2c11  :  1;
        unsigned int gt_clk_i2c12  :  1;
        unsigned int gt_clk_i2c13  :  1;
        unsigned int gt_clk_i2c14  :  1;
        unsigned int gt_clk_i2c15  :  1;
        unsigned int gt_clk_i2c16  :  1;
        unsigned int gt_clk_i2c17  :  1;
        unsigned int gt_clk_i2c18  :  1;
        unsigned int gt_clk_i2c19  :  1;
        unsigned int gt_clk_uart0  :  1;
        unsigned int gt_clk_uart1  :  1;
        unsigned int gt_clk_uart2  :  1;
        unsigned int gt_clk_uart3  :  1;
        unsigned int gt_clk_uart4  :  1;
        unsigned int gt_clk_uart5  :  1;
        unsigned int gt_clk_uart6  :  1;
        unsigned int gt_clk_uart7  :  1;
        unsigned int gt_clk_uart15 :  1;
        unsigned int gt_pclk_pwm0  :  1;
        unsigned int gt_pclk_pwm1  :  1;
        unsigned int gt_clk_pwm0   :  1;
        unsigned int gt_clk_pwm1   :  1;
    } reg;
} peri_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c0   :  1;
        unsigned int gt_clk_i2c1   :  1;
        unsigned int gt_clk_i2c2   :  1;
        unsigned int gt_clk_i2c3   :  1;
        unsigned int gt_clk_i2c4   :  1;
        unsigned int gt_clk_i2c5   :  1;
        unsigned int gt_clk_i2c6   :  1;
        unsigned int gt_clk_i2c7   :  1;
        unsigned int gt_clk_i2c8   :  1;
        unsigned int gt_clk_i2c9   :  1;
        unsigned int gt_clk_i2c11  :  1;
        unsigned int gt_clk_i2c12  :  1;
        unsigned int gt_clk_i2c13  :  1;
        unsigned int gt_clk_i2c14  :  1;
        unsigned int gt_clk_i2c15  :  1;
        unsigned int gt_clk_i2c16  :  1;
        unsigned int gt_clk_i2c17  :  1;
        unsigned int gt_clk_i2c18  :  1;
        unsigned int gt_clk_i2c19  :  1;
        unsigned int gt_clk_uart0  :  1;
        unsigned int gt_clk_uart1  :  1;
        unsigned int gt_clk_uart2  :  1;
        unsigned int gt_clk_uart3  :  1;
        unsigned int gt_clk_uart4  :  1;
        unsigned int gt_clk_uart5  :  1;
        unsigned int gt_clk_uart6  :  1;
        unsigned int gt_clk_uart7  :  1;
        unsigned int gt_clk_uart15 :  1;
        unsigned int gt_pclk_pwm0  :  1;
        unsigned int gt_pclk_pwm1  :  1;
        unsigned int gt_clk_pwm0   :  1;
        unsigned int gt_clk_pwm1   :  1;
    } reg;
} peri_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2c0   :  1;
        unsigned int gt_clk_i2c1   :  1;
        unsigned int gt_clk_i2c2   :  1;
        unsigned int gt_clk_i2c3   :  1;
        unsigned int gt_clk_i2c4   :  1;
        unsigned int gt_clk_i2c5   :  1;
        unsigned int gt_clk_i2c6   :  1;
        unsigned int gt_clk_i2c7   :  1;
        unsigned int gt_clk_i2c8   :  1;
        unsigned int gt_clk_i2c9   :  1;
        unsigned int gt_clk_i2c11  :  1;
        unsigned int gt_clk_i2c12  :  1;
        unsigned int gt_clk_i2c13  :  1;
        unsigned int gt_clk_i2c14  :  1;
        unsigned int gt_clk_i2c15  :  1;
        unsigned int gt_clk_i2c16  :  1;
        unsigned int gt_clk_i2c17  :  1;
        unsigned int gt_clk_i2c18  :  1;
        unsigned int gt_clk_i2c19  :  1;
        unsigned int gt_clk_uart0  :  1;
        unsigned int gt_clk_uart1  :  1;
        unsigned int gt_clk_uart2  :  1;
        unsigned int gt_clk_uart3  :  1;
        unsigned int gt_clk_uart4  :  1;
        unsigned int gt_clk_uart5  :  1;
        unsigned int gt_clk_uart6  :  1;
        unsigned int gt_clk_uart7  :  1;
        unsigned int gt_clk_uart15 :  1;
        unsigned int gt_pclk_pwm0  :  1;
        unsigned int gt_pclk_pwm1  :  1;
        unsigned int gt_clk_pwm0   :  1;
        unsigned int gt_clk_pwm1   :  1;
    } reg;
} peri_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_i2c0   :  1;
        unsigned int st_clk_i2c1   :  1;
        unsigned int st_clk_i2c2   :  1;
        unsigned int st_clk_i2c3   :  1;
        unsigned int st_clk_i2c4   :  1;
        unsigned int st_clk_i2c5   :  1;
        unsigned int st_clk_i2c6   :  1;
        unsigned int st_clk_i2c7   :  1;
        unsigned int st_clk_i2c8   :  1;
        unsigned int st_clk_i2c9   :  1;
        unsigned int st_clk_i2c11  :  1;
        unsigned int st_clk_i2c12  :  1;
        unsigned int st_clk_i2c13  :  1;
        unsigned int st_clk_i2c14  :  1;
        unsigned int st_clk_i2c15  :  1;
        unsigned int st_clk_i2c16  :  1;
        unsigned int st_clk_i2c17  :  1;
        unsigned int st_clk_i2c18  :  1;
        unsigned int st_clk_i2c19  :  1;
        unsigned int st_clk_uart0  :  1;
        unsigned int st_clk_uart1  :  1;
        unsigned int st_clk_uart2  :  1;
        unsigned int st_clk_uart3  :  1;
        unsigned int st_clk_uart4  :  1;
        unsigned int st_clk_uart5  :  1;
        unsigned int st_clk_uart6  :  1;
        unsigned int st_clk_uart7  :  1;
        unsigned int st_clk_uart15 :  1;
        unsigned int st_pclk_pwm0  :  1;
        unsigned int st_pclk_pwm1  :  1;
        unsigned int st_clk_pwm0   :  1;
        unsigned int st_clk_pwm1   :  1;
    } reg;
} peri_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c0    :  1;
        unsigned int gt_clk_i3c0     :  1;
        unsigned int gt_pclk_i3c2    :  1;
        unsigned int gt_clk_i3c2     :  1;
        unsigned int gt_pclk_i3c3    :  1;
        unsigned int gt_clk_i3c3     :  1;
        unsigned int gt_pclk_i3c4    :  1;
        unsigned int gt_clk_i3c4     :  1;
        unsigned int reserved_0      :  2;
        unsigned int gt_clk_pcie_aux :  1;
        unsigned int gt_clk_csi_scan :  1;
        unsigned int gt_clk_csi_sys  :  1;
        unsigned int reserved_1      :  2;
        unsigned int gt_clk_cam1     :  1;
        unsigned int gt_clk_cam2     :  1;
        unsigned int gt_clk_cam3     :  1;
        unsigned int gt_clk_cam4     :  1;
        unsigned int reserved_2      : 13;
    } reg;
} peri_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c0    :  1;
        unsigned int gt_clk_i3c0     :  1;
        unsigned int gt_pclk_i3c2    :  1;
        unsigned int gt_clk_i3c2     :  1;
        unsigned int gt_pclk_i3c3    :  1;
        unsigned int gt_clk_i3c3     :  1;
        unsigned int gt_pclk_i3c4    :  1;
        unsigned int gt_clk_i3c4     :  1;
        unsigned int reserved_0      :  2;
        unsigned int gt_clk_pcie_aux :  1;
        unsigned int gt_clk_csi_scan :  1;
        unsigned int gt_clk_csi_sys  :  1;
        unsigned int reserved_1      :  2;
        unsigned int gt_clk_cam1     :  1;
        unsigned int gt_clk_cam2     :  1;
        unsigned int gt_clk_cam3     :  1;
        unsigned int gt_clk_cam4     :  1;
        unsigned int reserved_2      : 13;
    } reg;
} peri_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_i3c0    :  1;
        unsigned int gt_clk_i3c0     :  1;
        unsigned int gt_pclk_i3c2    :  1;
        unsigned int gt_clk_i3c2     :  1;
        unsigned int gt_pclk_i3c3    :  1;
        unsigned int gt_clk_i3c3     :  1;
        unsigned int gt_pclk_i3c4    :  1;
        unsigned int gt_clk_i3c4     :  1;
        unsigned int reserved_0      :  2;
        unsigned int gt_clk_pcie_aux :  1;
        unsigned int gt_clk_csi_scan :  1;
        unsigned int gt_clk_csi_sys  :  1;
        unsigned int reserved_1      :  2;
        unsigned int gt_clk_cam1     :  1;
        unsigned int gt_clk_cam2     :  1;
        unsigned int gt_clk_cam3     :  1;
        unsigned int gt_clk_cam4     :  1;
        unsigned int reserved_2      : 13;
    } reg;
} peri_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_i3c0    :  1;
        unsigned int st_clk_i3c0     :  1;
        unsigned int st_pclk_i3c2    :  1;
        unsigned int st_clk_i3c2     :  1;
        unsigned int st_pclk_i3c3    :  1;
        unsigned int st_clk_i3c3     :  1;
        unsigned int st_pclk_i3c4    :  1;
        unsigned int st_clk_i3c4     :  1;
        unsigned int reserved_0      :  2;
        unsigned int st_clk_pcie_aux :  1;
        unsigned int reserved_1      :  1;
        unsigned int st_clk_csi_sys  :  1;
        unsigned int reserved_2      :  2;
        unsigned int st_clk_cam1     :  1;
        unsigned int st_clk_cam2     :  1;
        unsigned int st_clk_cam3     :  1;
        unsigned int st_clk_cam4     :  1;
        unsigned int reserved_3      : 13;
    } reg;
} peri_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_peri_vote        :  3;
        unsigned int gt_clk_ppll1_peri_vote        :  3;
        unsigned int gt_clk_ppll2_peri_vote        :  3;
        unsigned int gt_clk_ppll3_peri_vote        :  4;
        unsigned int reserved_0                    :  4;
        unsigned int gt_clk_debug_apb_cpu          :  1;
        unsigned int gt_clk_gpu_subchip_debug_pcmp :  1;
        unsigned int gt_pclk_media1_sys_cfg        :  1;
        unsigned int sc_gt_pclk_media1_sys_cfg     :  1;
        unsigned int gt_clk_ppll3_media1           :  1;
        unsigned int gt_clk_ppll2_media1           :  1;
        unsigned int gt_clk_ppll1_media1           :  1;
        unsigned int gt_clk_ppll0_media1           :  1;
        unsigned int gt_clk_gpll_media1            :  1;
        unsigned int reserved_1                    :  6;
    } reg;
} peri_crg_clkgt3_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_peri_vote        :  3;
        unsigned int gt_clk_ppll1_peri_vote        :  3;
        unsigned int gt_clk_ppll2_peri_vote        :  3;
        unsigned int gt_clk_ppll3_peri_vote        :  4;
        unsigned int reserved_0                    :  4;
        unsigned int gt_clk_debug_apb_cpu          :  1;
        unsigned int gt_clk_gpu_subchip_debug_pcmp :  1;
        unsigned int gt_pclk_media1_sys_cfg        :  1;
        unsigned int sc_gt_pclk_media1_sys_cfg     :  1;
        unsigned int gt_clk_ppll3_media1           :  1;
        unsigned int gt_clk_ppll2_media1           :  1;
        unsigned int gt_clk_ppll1_media1           :  1;
        unsigned int gt_clk_ppll0_media1           :  1;
        unsigned int gt_clk_gpll_media1            :  1;
        unsigned int reserved_1                    :  6;
    } reg;
} peri_crg_clkgt3_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_peri_vote        :  3;
        unsigned int gt_clk_ppll1_peri_vote        :  3;
        unsigned int gt_clk_ppll2_peri_vote        :  3;
        unsigned int gt_clk_ppll3_peri_vote        :  4;
        unsigned int reserved_0                    :  4;
        unsigned int gt_clk_debug_apb_cpu          :  1;
        unsigned int gt_clk_gpu_subchip_debug_pcmp :  1;
        unsigned int gt_pclk_media1_sys_cfg        :  1;
        unsigned int sc_gt_pclk_media1_sys_cfg     :  1;
        unsigned int gt_clk_ppll3_media1           :  1;
        unsigned int gt_clk_ppll2_media1           :  1;
        unsigned int gt_clk_ppll1_media1           :  1;
        unsigned int gt_clk_ppll0_media1           :  1;
        unsigned int gt_clk_gpll_media1            :  1;
        unsigned int reserved_1                    :  6;
    } reg;
} peri_crg_clkgt3_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_ppll0_peri             :  1;
        unsigned int st_clk_ppll1_peri             :  1;
        unsigned int st_clk_ppll2_peri             :  1;
        unsigned int st_clk_ppll3_peri             :  1;
        unsigned int reserved_0                    : 13;
        unsigned int st_clk_debug_apb_cpu          :  1;
        unsigned int st_clk_gpu_subchip_debug_pcmp :  1;
        unsigned int st_pclk_media1_sys_cfg        :  1;
        unsigned int reserved_1                    : 12;
    } reg;
} peri_crg_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sysbus_cpu_trace_rs_peri     :  1;
        unsigned int gt_pclk_crg_cpu_rs_peri             :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem01_rs_peri :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem23_rs_peri :  1;
        unsigned int reserved_0                          :  1;
        unsigned int gt_clk_cfgbus_dsi_rs_peri           :  1;
        unsigned int gt_clk_sysbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_mainbus_gpu_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_hss1_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_ispmcu_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_cpu_ela_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_gpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_npu_atb_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_npu_cfg_rs_peri       :  1;
        unsigned int gt_clk_mainbus_npu_rs_peri          :  1;
        unsigned int gt_clk_sysmem01_ela_rs_peri         :  1;
        unsigned int gt_clk_sysmem23_ela_rs_peri         :  1;
        unsigned int reserved_1                          :  1;
        unsigned int gt_clk_mainbus_media1_rs_peri       :  1;
        unsigned int reserved_2                          :  7;
        unsigned int gt_clk_mainbus_cpu2sysmem_rs_peri   :  1;
        unsigned int gt_clk_sys0cfgbus_media1_rs_peri    :  1;
        unsigned int gt_clk_sysbus_media1_rs_peri        :  1;
        unsigned int gt_clk_mainbus_media2_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_media2_rs_peri        :  1;
    } reg;
} peri_crg_clkgt15_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sysbus_cpu_trace_rs_peri     :  1;
        unsigned int gt_pclk_crg_cpu_rs_peri             :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem01_rs_peri :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem23_rs_peri :  1;
        unsigned int reserved_0                          :  1;
        unsigned int gt_clk_cfgbus_dsi_rs_peri           :  1;
        unsigned int gt_clk_sysbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_mainbus_gpu_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_hss1_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_ispmcu_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_cpu_ela_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_gpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_npu_atb_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_npu_cfg_rs_peri       :  1;
        unsigned int gt_clk_mainbus_npu_rs_peri          :  1;
        unsigned int gt_clk_sysmem01_ela_rs_peri         :  1;
        unsigned int gt_clk_sysmem23_ela_rs_peri         :  1;
        unsigned int reserved_1                          :  1;
        unsigned int gt_clk_mainbus_media1_rs_peri       :  1;
        unsigned int reserved_2                          :  7;
        unsigned int gt_clk_mainbus_cpu2sysmem_rs_peri   :  1;
        unsigned int gt_clk_sys0cfgbus_media1_rs_peri    :  1;
        unsigned int gt_clk_sysbus_media1_rs_peri        :  1;
        unsigned int gt_clk_mainbus_media2_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_media2_rs_peri        :  1;
    } reg;
} peri_crg_clkgt15_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_sysbus_cpu_trace_rs_peri     :  1;
        unsigned int gt_pclk_crg_cpu_rs_peri             :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem01_rs_peri :  1;
        unsigned int gt_clk_mainbus_cpu_sysmem23_rs_peri :  1;
        unsigned int reserved_0                          :  1;
        unsigned int gt_clk_cfgbus_dsi_rs_peri           :  1;
        unsigned int gt_clk_sysbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_cpu_rs_peri           :  1;
        unsigned int gt_clk_mainbus_gpu_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_hss1_rs_peri          :  1;
        unsigned int gt_clk_cfgbus_ispmcu_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_cpu_ela_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_gpu_rs_peri           :  1;
        unsigned int gt_clk_cfgbus_npu_atb_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_npu_cfg_rs_peri       :  1;
        unsigned int gt_clk_mainbus_npu_rs_peri          :  1;
        unsigned int gt_clk_sysmem01_ela_rs_peri         :  1;
        unsigned int gt_clk_sysmem23_ela_rs_peri         :  1;
        unsigned int reserved_1                          :  1;
        unsigned int gt_clk_mainbus_media1_rs_peri       :  1;
        unsigned int reserved_2                          :  7;
        unsigned int gt_clk_mainbus_cpu2sysmem_rs_peri   :  1;
        unsigned int gt_clk_sys0cfgbus_media1_rs_peri    :  1;
        unsigned int gt_clk_sysbus_media1_rs_peri        :  1;
        unsigned int gt_clk_mainbus_media2_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_media2_rs_peri        :  1;
    } reg;
} peri_crg_clkgt15_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_sysbus_cpu_trace_rs_peri     :  1;
        unsigned int st_pclk_crg_cpu_rs_peri             :  1;
        unsigned int st_clk_mainbus_cpu_sysmem01_rs_peri :  1;
        unsigned int st_clk_mainbus_cpu_sysmem23_rs_peri :  1;
        unsigned int st_clk_cfgbus_lpis_rs_peri          :  1;
        unsigned int st_clk_cfgbus_dsi_rs_peri           :  1;
        unsigned int st_clk_sysbus_cpu_rs_peri           :  1;
        unsigned int st_clk_cfgbus_cpu_rs_peri           :  1;
        unsigned int st_clk_mainbus_gpu_rs_peri          :  1;
        unsigned int st_clk_cfgbus_hss1_rs_peri          :  1;
        unsigned int st_clk_cfgbus_ispmcu_rs_peri        :  1;
        unsigned int reserved_0                          :  1;
        unsigned int st_clk_cfgbus_gpu_rs_peri           :  1;
        unsigned int st_clk_cfgbus_npu_atb_rs_peri       :  1;
        unsigned int st_clk_cfgbus_npu_cfg_rs_peri       :  1;
        unsigned int st_clk_mainbus_npu_rs_peri          :  1;
        unsigned int st_clk_sysmem01_ela_rs_peri         :  1;
        unsigned int st_clk_sysmem23_ela_rs_peri         :  1;
        unsigned int reserved_1                          :  1;
        unsigned int st_clk_mainbus_media1_rs_peri       :  1;
        unsigned int reserved_2                          :  1;
        unsigned int st_clk_dp_ipi3_rs_peri              :  1;
        unsigned int st_clk_dp_ipi2_rs_peri              :  1;
        unsigned int st_clk_dp_ipi1_rs_peri              :  1;
        unsigned int st_clk_dp_ipi0_rs_peri              :  1;
        unsigned int st_clk_dsi_ipi1_rs_peri             :  1;
        unsigned int st_clk_dsi_ipi0_rs_peri             :  1;
        unsigned int st_clk_mainbus_cpu2sysmem_rs_peri   :  1;
        unsigned int st_clk_sys0cfgbus_media1_rs_peri    :  1;
        unsigned int st_clk_sysbus_media1_rs_peri        :  1;
        unsigned int st_clk_mainbus_media2_rs_peri       :  1;
        unsigned int st_clk_cfgbus_media2_rs_peri        :  1;
    } reg;
} peri_crg_clkst15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_ddrc_rs_peri          :  1;
        unsigned int gt_clk_mainbus_ddrca_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwnpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_sys1_rs_peri           :  1;
        unsigned int gt_clk_mainbus_uhap3_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap2_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap1_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap0_rs_peri         :  1;
        unsigned int reserved_0                           :  4;
        unsigned int gt_clk_cfgbus_bc_sysmemp3_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp2_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp1_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp0_rs_peri    :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrd_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrc_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrb_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddra_rs_peri :  1;
        unsigned int gt_clk_cfgbus_mfwcpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwgpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwmedia2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwmedia1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwcsi_rs_peri         :  1;
        unsigned int reserved_1                           :  2;
        unsigned int gt_clk_cfgbus_media1_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_csiiocp_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_hss2iocp_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_peririocp_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_periliocp_rs_peri      :  1;
    } reg;
} peri_crg_clkgt16_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_ddrc_rs_peri          :  1;
        unsigned int gt_clk_mainbus_ddrca_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwnpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_sys1_rs_peri           :  1;
        unsigned int gt_clk_mainbus_uhap3_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap2_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap1_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap0_rs_peri         :  1;
        unsigned int reserved_0                           :  4;
        unsigned int gt_clk_cfgbus_bc_sysmemp3_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp2_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp1_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp0_rs_peri    :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrd_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrc_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrb_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddra_rs_peri :  1;
        unsigned int gt_clk_cfgbus_mfwcpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwgpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwmedia2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwmedia1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwcsi_rs_peri         :  1;
        unsigned int reserved_1                           :  2;
        unsigned int gt_clk_cfgbus_media1_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_csiiocp_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_hss2iocp_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_peririocp_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_periliocp_rs_peri      :  1;
    } reg;
} peri_crg_clkgt16_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_ddrc_rs_peri          :  1;
        unsigned int gt_clk_mainbus_ddrca_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwnpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_sys1_rs_peri           :  1;
        unsigned int gt_clk_mainbus_uhap3_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap2_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap1_rs_peri         :  1;
        unsigned int gt_clk_mainbus_uhap0_rs_peri         :  1;
        unsigned int reserved_0                           :  4;
        unsigned int gt_clk_cfgbus_bc_sysmemp3_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp2_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp1_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_bc_sysmemp0_rs_peri    :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrd_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrc_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddrb_rs_peri :  1;
        unsigned int gt_clk_sysbus_broadcast_ddra_rs_peri :  1;
        unsigned int gt_clk_cfgbus_mfwcpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwgpu_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_mfwmedia2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwmedia1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_mfwcsi_rs_peri         :  1;
        unsigned int reserved_1                           :  2;
        unsigned int gt_clk_cfgbus_media1_rs_peri         :  1;
        unsigned int gt_clk_cfgbus_csiiocp_rs_peri        :  1;
        unsigned int gt_clk_cfgbus_hss2iocp_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_peririocp_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_periliocp_rs_peri      :  1;
    } reg;
} peri_crg_clkgt16_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_mainbus_ddrc_rs_peri          :  1;
        unsigned int st_clk_mainbus_ddrca_rs_peri         :  1;
        unsigned int st_clk_cfgbus_mfwnpu_rs_peri         :  1;
        unsigned int st_clk_cfgbus_sys1_rs_peri           :  1;
        unsigned int st_clk_mainbus_uhap3_rs_peri         :  1;
        unsigned int st_clk_mainbus_uhap2_rs_peri         :  1;
        unsigned int st_clk_mainbus_uhap1_rs_peri         :  1;
        unsigned int st_clk_mainbus_uhap0_rs_peri         :  1;
        unsigned int reserved_0                           :  4;
        unsigned int st_clk_cfgbus_bc_sysmemp3_rs_peri    :  1;
        unsigned int st_clk_cfgbus_bc_sysmemp2_rs_peri    :  1;
        unsigned int st_clk_cfgbus_bc_sysmemp1_rs_peri    :  1;
        unsigned int st_clk_cfgbus_bc_sysmemp0_rs_peri    :  1;
        unsigned int st_clk_sysbus_broadcast_ddrd_rs_peri :  1;
        unsigned int st_clk_sysbus_broadcast_ddrc_rs_peri :  1;
        unsigned int st_clk_sysbus_broadcast_ddrb_rs_peri :  1;
        unsigned int st_clk_sysbus_broadcast_ddra_rs_peri :  1;
        unsigned int st_clk_cfgbus_mfwcpu_rs_peri         :  1;
        unsigned int st_clk_cfgbus_mfwgpu_rs_peri         :  1;
        unsigned int st_clk_cfgbus_mfwmedia2_rs_peri      :  1;
        unsigned int st_clk_cfgbus_mfwmedia1_rs_peri      :  1;
        unsigned int st_clk_cfgbus_mfwcsi_rs_peri         :  1;
        unsigned int reserved_1                           :  2;
        unsigned int st_clk_cfgbus_media1_rs_peri         :  1;
        unsigned int st_clk_cfgbus_csiiocp_rs_peri        :  1;
        unsigned int st_clk_cfgbus_hss2iocp_rs_peri       :  1;
        unsigned int st_clk_cfgbus_peririocp_rs_peri      :  1;
        unsigned int st_clk_cfgbus_periliocp_rs_peri      :  1;
    } reg;
} peri_crg_clkst16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                          :  6;
        unsigned int gt_clk_ufs_ela_rs_peri              :  1;
        unsigned int gt_clk_cfgbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_cfgbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_sysbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys1satellite_rs_peri :  1;
        unsigned int gt_clk_cfgbus_sys1hss2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0xrse_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0dsi_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_sys0hss1_rs_peri      :  1;
        unsigned int gt_clk_sysbus_periliocp_rs_peri     :  1;
        unsigned int gt_clk_sysbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_sysbus_csi_rs_peri           :  1;
        unsigned int reserved_1                          :  3;
        unsigned int gt_clk_xrseao_rs_peri               :  1;
        unsigned int gt_clk_sysbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_sysbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_lpislpctrl_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_lpistrace_rs_peri     :  1;
        unsigned int gt_clk_sysbus_lpisbc_rs_peri        :  1;
        unsigned int gt_clk_sysbus_lpissys0_rs_peri      :  1;
        unsigned int gt_clk_mainbus_ddrd_rs_peri         :  1;
        unsigned int gt_clk_mainbus_ddrb_rs_peri         :  1;
    } reg;
} peri_crg_clkgt17_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                          :  6;
        unsigned int gt_clk_ufs_ela_rs_peri              :  1;
        unsigned int gt_clk_cfgbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_cfgbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_sysbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys1satellite_rs_peri :  1;
        unsigned int gt_clk_cfgbus_sys1hss2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0xrse_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0dsi_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_sys0hss1_rs_peri      :  1;
        unsigned int gt_clk_sysbus_periliocp_rs_peri     :  1;
        unsigned int gt_clk_sysbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_sysbus_csi_rs_peri           :  1;
        unsigned int reserved_1                          :  3;
        unsigned int gt_clk_xrseao_rs_peri               :  1;
        unsigned int gt_clk_sysbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_sysbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_lpislpctrl_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_lpistrace_rs_peri     :  1;
        unsigned int gt_clk_sysbus_lpisbc_rs_peri        :  1;
        unsigned int gt_clk_sysbus_lpissys0_rs_peri      :  1;
        unsigned int gt_clk_mainbus_ddrd_rs_peri         :  1;
        unsigned int gt_clk_mainbus_ddrb_rs_peri         :  1;
    } reg;
} peri_crg_clkgt17_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                          :  6;
        unsigned int gt_clk_ufs_ela_rs_peri              :  1;
        unsigned int gt_clk_cfgbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_cfgbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_sysbus_channel3_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys1satellite_rs_peri :  1;
        unsigned int gt_clk_cfgbus_sys1hss2_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0xrse_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_sys0dsi_rs_peri       :  1;
        unsigned int gt_clk_cfgbus_sys0hss1_rs_peri      :  1;
        unsigned int gt_clk_sysbus_periliocp_rs_peri     :  1;
        unsigned int gt_clk_sysbus_satellite_rs_peri     :  1;
        unsigned int gt_clk_sysbus_csi_rs_peri           :  1;
        unsigned int reserved_1                          :  3;
        unsigned int gt_clk_xrseao_rs_peri               :  1;
        unsigned int gt_clk_sysbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss2sys1_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_sysbus_hss1sys0_rs_peri      :  1;
        unsigned int gt_clk_cfgbus_lpislpctrl_rs_peri    :  1;
        unsigned int gt_clk_cfgbus_lpistrace_rs_peri     :  1;
        unsigned int gt_clk_sysbus_lpisbc_rs_peri        :  1;
        unsigned int gt_clk_sysbus_lpissys0_rs_peri      :  1;
        unsigned int gt_clk_mainbus_ddrd_rs_peri         :  1;
        unsigned int gt_clk_mainbus_ddrb_rs_peri         :  1;
    } reg;
} peri_crg_clkgt17_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                          :  6;
        unsigned int st_clk_ufs_ela_rs_peri              :  1;
        unsigned int st_clk_cfgbus_satellite_rs_peri     :  1;
        unsigned int st_clk_cfgbus_channel3_rs_peri      :  1;
        unsigned int st_clk_sysbus_channel3_rs_peri      :  1;
        unsigned int st_clk_cfgbus_sys1satellite_rs_peri :  1;
        unsigned int st_clk_cfgbus_sys1hss2_rs_peri      :  1;
        unsigned int st_clk_cfgbus_sys0xrse_rs_peri      :  1;
        unsigned int st_clk_cfgbus_sys0dsi_rs_peri       :  1;
        unsigned int st_clk_cfgbus_sys0hss1_rs_peri      :  1;
        unsigned int st_clk_sysbus_periliocp_rs_peri     :  1;
        unsigned int st_clk_sysbus_satellite_rs_peri     :  1;
        unsigned int st_clk_sysbus_csi_rs_peri           :  1;
        unsigned int reserved_1                          :  3;
        unsigned int st_clk_xrseao_rs_peri               :  1;
        unsigned int st_clk_sysbus_hss2sys1_rs_peri      :  1;
        unsigned int st_clk_cfgbus_hss2sys1_rs_peri      :  1;
        unsigned int st_clk_cfgbus_hss1sys0_rs_peri      :  1;
        unsigned int st_clk_sysbus_hss1sys0_rs_peri      :  1;
        unsigned int st_clk_cfgbus_lpislpctrl_rs_peri    :  1;
        unsigned int st_clk_cfgbus_lpistrace_rs_peri     :  1;
        unsigned int st_clk_sysbus_lpisbc_rs_peri        :  1;
        unsigned int st_clk_sysbus_lpissys0_rs_peri      :  1;
        unsigned int st_clk_mainbus_ddrd_rs_peri         :  1;
        unsigned int st_clk_mainbus_ddrb_rs_peri         :  1;
    } reg;
} peri_crg_clkst17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_peri_spinlock_n         :  1;
        unsigned int ip_prst_peri_timer_ns_n         :  1;
        unsigned int ip_prst_peri_wdt0_n             :  1;
        unsigned int ip_prst_peri_wdt1_n             :  1;
        unsigned int ip_rst_peri_wdt0_n              :  1;
        unsigned int ip_rst_peri_wdt1_n              :  1;
        unsigned int ip_prst_peri_ipc1_n             :  1;
        unsigned int ip_prst_peri_ipc2_n             :  1;
        unsigned int ip_prst_peri_ipc3_n             :  1;
        unsigned int ip_rst_i3c0_n                   :  1;
        unsigned int ip_rst_i3c2_n                   :  1;
        unsigned int ip_rst_i3c3_n                   :  1;
        unsigned int ip_rst_i3c4_n                   :  1;
        unsigned int ip_prst_hss2_djtag_n            :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_peri_timer0_n            :  1;
        unsigned int ip_rst_peri_timer1_n            :  1;
        unsigned int ip_rst_peri_timer2_n            :  1;
        unsigned int ip_rst_peri_timer3_n            :  1;
        unsigned int ip_rst_csi_n                    :  1;
        unsigned int ip_rst_csi_crg_n                :  1;
        unsigned int ip_rst_dsi_n                    :  1;
        unsigned int ip_rst_dsi_crg_n                :  1;
        unsigned int ip_rst_gpu_subchip_debug_pcmp_n :  1;
        unsigned int ip_rst_perfstat_n               :  1;
        unsigned int ip_rst_debug_apb_cpu_n          :  1;
        unsigned int reserved_1                      :  6;
    } reg;
} peri_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_peri_spinlock_n         :  1;
        unsigned int ip_prst_peri_timer_ns_n         :  1;
        unsigned int ip_prst_peri_wdt0_n             :  1;
        unsigned int ip_prst_peri_wdt1_n             :  1;
        unsigned int ip_rst_peri_wdt0_n              :  1;
        unsigned int ip_rst_peri_wdt1_n              :  1;
        unsigned int ip_prst_peri_ipc1_n             :  1;
        unsigned int ip_prst_peri_ipc2_n             :  1;
        unsigned int ip_prst_peri_ipc3_n             :  1;
        unsigned int ip_rst_i3c0_n                   :  1;
        unsigned int ip_rst_i3c2_n                   :  1;
        unsigned int ip_rst_i3c3_n                   :  1;
        unsigned int ip_rst_i3c4_n                   :  1;
        unsigned int ip_prst_hss2_djtag_n            :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_peri_timer0_n            :  1;
        unsigned int ip_rst_peri_timer1_n            :  1;
        unsigned int ip_rst_peri_timer2_n            :  1;
        unsigned int ip_rst_peri_timer3_n            :  1;
        unsigned int ip_rst_csi_n                    :  1;
        unsigned int ip_rst_csi_crg_n                :  1;
        unsigned int ip_rst_dsi_n                    :  1;
        unsigned int ip_rst_dsi_crg_n                :  1;
        unsigned int ip_rst_gpu_subchip_debug_pcmp_n :  1;
        unsigned int ip_rst_perfstat_n               :  1;
        unsigned int ip_rst_debug_apb_cpu_n          :  1;
        unsigned int reserved_1                      :  6;
    } reg;
} peri_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_peri_spinlock_n         :  1;
        unsigned int ip_prst_peri_timer_ns_n         :  1;
        unsigned int ip_prst_peri_wdt0_n             :  1;
        unsigned int ip_prst_peri_wdt1_n             :  1;
        unsigned int ip_rst_peri_wdt0_n              :  1;
        unsigned int ip_rst_peri_wdt1_n              :  1;
        unsigned int ip_prst_peri_ipc1_n             :  1;
        unsigned int ip_prst_peri_ipc2_n             :  1;
        unsigned int ip_prst_peri_ipc3_n             :  1;
        unsigned int ip_rst_i3c0_n                   :  1;
        unsigned int ip_rst_i3c2_n                   :  1;
        unsigned int ip_rst_i3c3_n                   :  1;
        unsigned int ip_rst_i3c4_n                   :  1;
        unsigned int ip_prst_hss2_djtag_n            :  1;
        unsigned int reserved_0                      :  1;
        unsigned int ip_rst_peri_timer0_n            :  1;
        unsigned int ip_rst_peri_timer1_n            :  1;
        unsigned int ip_rst_peri_timer2_n            :  1;
        unsigned int ip_rst_peri_timer3_n            :  1;
        unsigned int ip_rst_csi_n                    :  1;
        unsigned int ip_rst_csi_crg_n                :  1;
        unsigned int ip_rst_dsi_n                    :  1;
        unsigned int ip_rst_dsi_crg_n                :  1;
        unsigned int ip_rst_gpu_subchip_debug_pcmp_n :  1;
        unsigned int ip_rst_perfstat_n               :  1;
        unsigned int ip_rst_debug_apb_cpu_n          :  1;
        unsigned int reserved_1                      :  6;
    } reg;
} peri_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2c0_n   :  1;
        unsigned int ip_rst_i2c1_n   :  1;
        unsigned int ip_rst_i2c2_n   :  1;
        unsigned int ip_rst_i2c3_n   :  1;
        unsigned int ip_rst_i2c4_n   :  1;
        unsigned int ip_rst_i2c5_n   :  1;
        unsigned int ip_rst_i2c6_n   :  1;
        unsigned int ip_rst_i2c7_n   :  1;
        unsigned int ip_rst_i2c8_n   :  1;
        unsigned int ip_rst_i2c9_n   :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_rst_i2c11_n  :  1;
        unsigned int ip_rst_i2c12_n  :  1;
        unsigned int ip_rst_i2c13_n  :  1;
        unsigned int ip_rst_i2c14_n  :  1;
        unsigned int ip_rst_i2c15_n  :  1;
        unsigned int ip_rst_i2c16_n  :  1;
        unsigned int ip_rst_i2c17_n  :  1;
        unsigned int ip_rst_i2c18_n  :  1;
        unsigned int ip_rst_i2c19_n  :  1;
        unsigned int ip_rst_uart0_n  :  1;
        unsigned int ip_rst_uart1_n  :  1;
        unsigned int ip_rst_uart2_n  :  1;
        unsigned int ip_rst_uart3_n  :  1;
        unsigned int ip_rst_uart4_n  :  1;
        unsigned int ip_rst_uart5_n  :  1;
        unsigned int ip_rst_uart6_n  :  1;
        unsigned int ip_rst_uart7_n  :  1;
        unsigned int ip_rst_uart15_n :  1;
        unsigned int ip_rst_pwm0_n   :  1;
        unsigned int ip_rst_pwm1_n   :  1;
        unsigned int reserved_1      :  1;
    } reg;
} peri_crg_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2c0_n   :  1;
        unsigned int ip_rst_i2c1_n   :  1;
        unsigned int ip_rst_i2c2_n   :  1;
        unsigned int ip_rst_i2c3_n   :  1;
        unsigned int ip_rst_i2c4_n   :  1;
        unsigned int ip_rst_i2c5_n   :  1;
        unsigned int ip_rst_i2c6_n   :  1;
        unsigned int ip_rst_i2c7_n   :  1;
        unsigned int ip_rst_i2c8_n   :  1;
        unsigned int ip_rst_i2c9_n   :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_rst_i2c11_n  :  1;
        unsigned int ip_rst_i2c12_n  :  1;
        unsigned int ip_rst_i2c13_n  :  1;
        unsigned int ip_rst_i2c14_n  :  1;
        unsigned int ip_rst_i2c15_n  :  1;
        unsigned int ip_rst_i2c16_n  :  1;
        unsigned int ip_rst_i2c17_n  :  1;
        unsigned int ip_rst_i2c18_n  :  1;
        unsigned int ip_rst_i2c19_n  :  1;
        unsigned int ip_rst_uart0_n  :  1;
        unsigned int ip_rst_uart1_n  :  1;
        unsigned int ip_rst_uart2_n  :  1;
        unsigned int ip_rst_uart3_n  :  1;
        unsigned int ip_rst_uart4_n  :  1;
        unsigned int ip_rst_uart5_n  :  1;
        unsigned int ip_rst_uart6_n  :  1;
        unsigned int ip_rst_uart7_n  :  1;
        unsigned int ip_rst_uart15_n :  1;
        unsigned int ip_rst_pwm0_n   :  1;
        unsigned int ip_rst_pwm1_n   :  1;
        unsigned int reserved_1      :  1;
    } reg;
} peri_crg_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2c0_n   :  1;
        unsigned int ip_rst_i2c1_n   :  1;
        unsigned int ip_rst_i2c2_n   :  1;
        unsigned int ip_rst_i2c3_n   :  1;
        unsigned int ip_rst_i2c4_n   :  1;
        unsigned int ip_rst_i2c5_n   :  1;
        unsigned int ip_rst_i2c6_n   :  1;
        unsigned int ip_rst_i2c7_n   :  1;
        unsigned int ip_rst_i2c8_n   :  1;
        unsigned int ip_rst_i2c9_n   :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_rst_i2c11_n  :  1;
        unsigned int ip_rst_i2c12_n  :  1;
        unsigned int ip_rst_i2c13_n  :  1;
        unsigned int ip_rst_i2c14_n  :  1;
        unsigned int ip_rst_i2c15_n  :  1;
        unsigned int ip_rst_i2c16_n  :  1;
        unsigned int ip_rst_i2c17_n  :  1;
        unsigned int ip_rst_i2c18_n  :  1;
        unsigned int ip_rst_i2c19_n  :  1;
        unsigned int ip_rst_uart0_n  :  1;
        unsigned int ip_rst_uart1_n  :  1;
        unsigned int ip_rst_uart2_n  :  1;
        unsigned int ip_rst_uart3_n  :  1;
        unsigned int ip_rst_uart4_n  :  1;
        unsigned int ip_rst_uart5_n  :  1;
        unsigned int ip_rst_uart6_n  :  1;
        unsigned int ip_rst_uart7_n  :  1;
        unsigned int ip_rst_uart15_n :  1;
        unsigned int ip_rst_pwm0_n   :  1;
        unsigned int ip_rst_pwm1_n   :  1;
        unsigned int reserved_1      :  1;
    } reg;
} peri_crg_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_i2c0_n  :  1;
        unsigned int ip_prst_i2c1_n  :  1;
        unsigned int ip_prst_i2c2_n  :  1;
        unsigned int ip_prst_i2c3_n  :  1;
        unsigned int ip_prst_i2c4_n  :  1;
        unsigned int ip_prst_i2c5_n  :  1;
        unsigned int ip_prst_i2c6_n  :  1;
        unsigned int ip_prst_i2c7_n  :  1;
        unsigned int ip_prst_i2c8_n  :  1;
        unsigned int ip_prst_i2c9_n  :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_prst_i2c11_n :  1;
        unsigned int ip_prst_i2c12_n :  1;
        unsigned int ip_prst_i2c13_n :  1;
        unsigned int ip_prst_i2c14_n :  1;
        unsigned int ip_prst_i2c15_n :  1;
        unsigned int ip_prst_i2c16_n :  1;
        unsigned int ip_prst_i2c17_n :  1;
        unsigned int ip_prst_i2c18_n :  1;
        unsigned int ip_prst_i2c19_n :  1;
        unsigned int reserved_1      : 12;
    } reg;
} peri_crg_rst2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_i2c0_n  :  1;
        unsigned int ip_prst_i2c1_n  :  1;
        unsigned int ip_prst_i2c2_n  :  1;
        unsigned int ip_prst_i2c3_n  :  1;
        unsigned int ip_prst_i2c4_n  :  1;
        unsigned int ip_prst_i2c5_n  :  1;
        unsigned int ip_prst_i2c6_n  :  1;
        unsigned int ip_prst_i2c7_n  :  1;
        unsigned int ip_prst_i2c8_n  :  1;
        unsigned int ip_prst_i2c9_n  :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_prst_i2c11_n :  1;
        unsigned int ip_prst_i2c12_n :  1;
        unsigned int ip_prst_i2c13_n :  1;
        unsigned int ip_prst_i2c14_n :  1;
        unsigned int ip_prst_i2c15_n :  1;
        unsigned int ip_prst_i2c16_n :  1;
        unsigned int ip_prst_i2c17_n :  1;
        unsigned int ip_prst_i2c18_n :  1;
        unsigned int ip_prst_i2c19_n :  1;
        unsigned int reserved_1      : 12;
    } reg;
} peri_crg_rst2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_i2c0_n  :  1;
        unsigned int ip_prst_i2c1_n  :  1;
        unsigned int ip_prst_i2c2_n  :  1;
        unsigned int ip_prst_i2c3_n  :  1;
        unsigned int ip_prst_i2c4_n  :  1;
        unsigned int ip_prst_i2c5_n  :  1;
        unsigned int ip_prst_i2c6_n  :  1;
        unsigned int ip_prst_i2c7_n  :  1;
        unsigned int ip_prst_i2c8_n  :  1;
        unsigned int ip_prst_i2c9_n  :  1;
        unsigned int reserved_0      :  1;
        unsigned int ip_prst_i2c11_n :  1;
        unsigned int ip_prst_i2c12_n :  1;
        unsigned int ip_prst_i2c13_n :  1;
        unsigned int ip_prst_i2c14_n :  1;
        unsigned int ip_prst_i2c15_n :  1;
        unsigned int ip_prst_i2c16_n :  1;
        unsigned int ip_prst_i2c17_n :  1;
        unsigned int ip_prst_i2c18_n :  1;
        unsigned int ip_prst_i2c19_n :  1;
        unsigned int reserved_1      : 12;
    } reg;
} peri_crg_rst2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_pclk_perfmon_peri   :  6;
        unsigned int div_clk_timer_h         :  6;
        unsigned int sc_gt_pclk_perfmon_peri :  1;
        unsigned int sc_gt_clk_timer_h       :  1;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} peri_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_uart0   :  6;
        unsigned int div_clk_pwm     :  6;
        unsigned int sc_gt_clk_uart0 :  1;
        unsigned int sc_gt_clk_pwm   :  1;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} peri_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_uart4   :  6;
        unsigned int div_clk_i2c     :  6;
        unsigned int sc_gt_clk_uart4 :  1;
        unsigned int sc_gt_clk_i2c   :  1;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} peri_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_uart3   :  6;
        unsigned int div_clk_i3c     :  6;
        unsigned int sc_gt_clk_uart3 :  1;
        unsigned int sc_gt_clk_i3c   :  1;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} peri_crg_clkdiv15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_pcie_aux   :  6;
        unsigned int reserved_0         :  6;
        unsigned int sc_gt_clk_pcie_aux :  1;
        unsigned int reserved_1         :  3;
        unsigned int _bm_               : 16;
    } reg;
} peri_crg_clkdiv23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        :  6;
        unsigned int div_clk_csi_sys   :  6;
        unsigned int reserved_1        :  1;
        unsigned int sc_gt_clk_csi_sys :  1;
        unsigned int reserved_2        :  2;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_clkdiv14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_cam_38p4    :  2;
        unsigned int div_clk_cam_lppll   :  5;
        unsigned int sc_gt_clk_cam_38p4  :  1;
        unsigned int sc_gt_clk_cam_lppll :  1;
        unsigned int reserved_0          :  7;
        unsigned int _bm_                : 16;
    } reg;
} peri_crg_clkdiv41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_clkdiv42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_clkdiv43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_clkdiv44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                 :  1;
        unsigned int div_done_clk_spi4          :  1;
        unsigned int div_done_clk_spi5          :  1;
        unsigned int div_done_clk_spi6          :  1;
        unsigned int div_done_clk_pwm           :  1;
        unsigned int div_done_clk_i2c           :  1;
        unsigned int div_done_clk_i3c           :  1;
        unsigned int div_done_pclk_perfmon_peri :  1;
        unsigned int div_done_clk_uart0         :  1;
        unsigned int div_done_clk_uart4         :  1;
        unsigned int div_done_clk_uart3         :  1;
        unsigned int div_done_clk_timer_h       :  1;
        unsigned int reserved_1                 : 20;
    } reg;
} peri_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_mainbus_data_lppll_div :  1;
        unsigned int div_done_clk_mainbus_data_gpll_div  :  1;
        unsigned int div_done_clk_sysbus_data_lppll_div  :  1;
        unsigned int reserved_0                          :  1;
        unsigned int div_done_clk_sysbus_data_gpll       :  1;
        unsigned int div_done_clk_cfgbus_gpll            :  1;
        unsigned int reserved_1                          :  1;
        unsigned int div_done_clk_cfgbus_lppll           :  1;
        unsigned int div_done_clk_spi0                   :  1;
        unsigned int div_done_clk_spi1                   :  1;
        unsigned int div_done_clk_spi2                   :  1;
        unsigned int div_done_clk_spi3                   :  1;
        unsigned int div_done_clk_spi7                   :  1;
        unsigned int div_done_clk_spi8                   :  1;
        unsigned int div_done_clk_qspi9                  :  1;
        unsigned int reserved_2                          :  4;
        unsigned int div_done_clk_hss2_sdio_ppll1_div    :  1;
        unsigned int div_done_clk_hss2_sdio_gpll_div     :  1;
        unsigned int div_done_clk_csi_sys                :  1;
        unsigned int reserved_3                          :  1;
        unsigned int div_done_clk_bbip                   :  1;
        unsigned int reserved_4                          :  1;
        unsigned int div_done_clk_debug_apb              :  1;
        unsigned int reserved_5                          :  6;
    } reg;
} peri_crg_peristat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_debug_trace         :  1;
        unsigned int div_done_clk_xctrl_ddr           :  1;
        unsigned int div_done_clk_xctrl_cpu           :  1;
        unsigned int div_done_pclk_crg_peri_lppll_div :  1;
        unsigned int reserved_0                       :  2;
        unsigned int div_done_clk_hss2_gpll_div       :  1;
        unsigned int div_done_clk_hss2_lppll_div      :  1;
        unsigned int reserved_1                       :  1;
        unsigned int div_done_clk_cpu_bus             :  1;
        unsigned int div_done_clk_pcie_aux            :  1;
        unsigned int div_done_pclk_crg_peri_gpll_div  :  1;
        unsigned int reserved_2                       :  2;
        unsigned int div_done_clk_ddr_dficlk_gpll_div :  1;
        unsigned int reserved_3                       :  4;
        unsigned int div_done_clk_gpiodb              :  1;
        unsigned int div_done_clk_peri2npu_func2      :  1;
        unsigned int div_done_clk_peri2npu_func1      :  1;
        unsigned int reserved_4                       : 10;
    } reg;
} peri_crg_peristat2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ack_clk_mainbus_data_gpll :  4;
        unsigned int sw_ack_clk_mainbus_data      :  3;
        unsigned int sw_ack_clk_sysbus_data_gpll  :  4;
        unsigned int sw_ack_clk_sysbus_data       :  3;
        unsigned int sw_ack_clk_ip_sw             :  3;
        unsigned int sw_ack_clk_bbip              :  2;
        unsigned int sw_ack_clk_qspi9             :  3;
        unsigned int sw_ack_clk_csi_sys_gpll      :  3;
        unsigned int sw_ack_clk_csi_sys           :  3;
        unsigned int reserved_0                   :  4;
    } reg;
} peri_crg_peristat3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  3;
        unsigned int sw_ack_clk_debug_apb   :  3;
        unsigned int sw_ack_clk_debug_trace :  3;
        unsigned int reserved_1             :  3;
        unsigned int sw_ack_clk_xctrl_ddr   :  3;
        unsigned int sw_ack_clk_xctrl_cpu   :  3;
        unsigned int sw_ack_pclk_crg_peri   :  3;
        unsigned int reserved_2             :  3;
        unsigned int sw_ack_clk_hss2        :  3;
        unsigned int reserved_3             :  5;
    } reg;
} peri_crg_peristat4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                   :  3;
        unsigned int sw_ack_clk_ddr_dficlk        :  3;
        unsigned int reserved_1                   :  4;
        unsigned int sw_ack_clk_cfgbus            :  3;
        unsigned int sw_ack_clk_cpu_bus           :  3;
        unsigned int sw_ack_clk_peri2npu_func1_sw :  4;
        unsigned int sw_ack_clk_peri2npu_func2_sw :  4;
        unsigned int reserved_2                   :  8;
    } reg;
} peri_crg_peristat5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_csi_sys_gpll :  2;
        unsigned int sel_clk_csi_sys      :  2;
        unsigned int reserved_0           :  4;
        unsigned int sel_clk_peri_timer0  :  1;
        unsigned int sel_clk_peri_timer1  :  1;
        unsigned int sel_clk_peri_timer2  :  1;
        unsigned int sel_clk_peri_timer3  :  1;
        unsigned int sel_clk_cam1         :  1;
        unsigned int sel_clk_cam2         :  1;
        unsigned int sel_clk_cam3         :  1;
        unsigned int sel_clk_cam4         :  1;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_state_clk_ddr_dficlk     :  1;
        unsigned int hw_ddr_dficlk_gpll_div_en_state :  1;
        unsigned int reserved_0                      :  1;
        unsigned int sysbus_idle_state               :  1;
        unsigned int cfgbus_idle_state               :  1;
        unsigned int xctrl_cpu_idle_state            :  1;
        unsigned int xctrl_ddr_idle_state            :  1;
        unsigned int mainbus_autofs_idle_state       :  1;
        unsigned int mainbus_autogt_idle_state       :  1;
        unsigned int m1_noc_data_idle_state          :  1;
        unsigned int m1_noc_cfg_idle_state           :  1;
        unsigned int npu_sys_cfg_idle_state          :  1;
        unsigned int hss1_noc_cfg_idle_state         :  1;
        unsigned int hss2_noc_data_idle_state        :  1;
        unsigned int hss2_noc_cfg_idle_state         :  1;
        unsigned int media2_noc_data_idle_state      :  1;
        unsigned int media2_noc_cfg_idle_state       :  1;
        unsigned int reserved_1                      :  4;
        unsigned int cpu_bus_idle_state              :  1;
        unsigned int reserved_2                      : 10;
    } reg;
} peri_crg_peristat6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mainbus_state_en    :  1;
        unsigned int mainbus_state_clear :  1;
        unsigned int cfgbus_state_en     :  1;
        unsigned int cfgbus_state_clear  :  1;
        unsigned int sysbus_state_en     :  1;
        unsigned int sysbus_state_clear  :  1;
        unsigned int reserved_0          : 26;
    } reg;
} peri_crg_perictrl58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mainbus_idle_cnt_0 : 32;
    } reg;
} peri_crg_peristat28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mainbus_idle_cnt_1 : 32;
    } reg;
} peri_crg_peristat29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll3_lock_state      :  1;
        unsigned int pll3_lock            :  1;
        unsigned int pll2_lock_state      :  1;
        unsigned int pll2_lock            :  1;
        unsigned int pll1_lock_state      :  1;
        unsigned int pll1_lock            :  1;
        unsigned int pll0_lock_state      :  1;
        unsigned int pll0_lock            :  1;
        unsigned int gpll_lock_state      :  1;
        unsigned int gpll_lock            :  1;
        unsigned int ddr_ppll0_lock_state :  1;
        unsigned int ddr_ppll0_lock       :  1;
        unsigned int ddr_ppll1_lock_state :  1;
        unsigned int ddr_ppll1_lock       :  1;
        unsigned int reserved_0           : 18;
    } reg;
} peri_crg_pll_lock_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mainbus_busy_cnt_0 : 32;
    } reg;
} peri_crg_peristat30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mainbus_busy_cnt_1 : 32;
    } reg;
} peri_crg_peristat31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysbus_idle_cnt_0 : 32;
    } reg;
} peri_crg_peristat32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_gpll :  1;
        unsigned int intr_mask_pll_unlock_gpll  :  1;
        unsigned int intr_mask_vote_en_err_gpll :  1;
        unsigned int reserved_0                 : 29;
    } reg;
} peri_crg_intr_mask_gpll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_gpll :  1;
        unsigned int intr_clear_pll_unlock_gpll  :  1;
        unsigned int intr_clear_vote_en_err_gpll :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} peri_crg_intr_clear_gpll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ppll0 :  1;
        unsigned int intr_mask_pll_unlock_ppll0  :  1;
        unsigned int intr_mask_vote_en_err_ppll0 :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} peri_crg_intr_mask_ppll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ppll0 :  1;
        unsigned int intr_clear_pll_unlock_ppll0  :  1;
        unsigned int intr_clear_vote_en_err_ppll0 :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} peri_crg_intr_clear_ppll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ppll1 :  1;
        unsigned int intr_mask_pll_unlock_ppll1  :  1;
        unsigned int intr_mask_vote_en_err_ppll1 :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} peri_crg_intr_mask_ppll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ppll1 :  1;
        unsigned int intr_clear_pll_unlock_ppll1  :  1;
        unsigned int intr_clear_vote_en_err_ppll1 :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} peri_crg_intr_clear_ppll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ppll2 :  1;
        unsigned int intr_mask_pll_unlock_ppll2  :  1;
        unsigned int intr_mask_vote_en_err_ppll2 :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} peri_crg_intr_mask_ppll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ppll2 :  1;
        unsigned int intr_clear_pll_unlock_ppll2  :  1;
        unsigned int intr_clear_vote_en_err_ppll2 :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} peri_crg_intr_clear_ppll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ppll3 :  1;
        unsigned int intr_mask_pll_unlock_ppll3  :  1;
        unsigned int intr_mask_vote_en_err_ppll3 :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} peri_crg_intr_mask_ppll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ppll3 :  1;
        unsigned int intr_clear_pll_unlock_ppll3  :  1;
        unsigned int intr_clear_vote_en_err_ppll3 :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} peri_crg_intr_clear_ppll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ddr_ppll0 :  1;
        unsigned int intr_mask_pll_unlock_ddr_ppll0  :  1;
        unsigned int intr_mask_vote_en_err_ddr_ppll0 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} peri_crg_intr_mask_ddr_ppll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ddr_ppll0 :  1;
        unsigned int intr_clear_pll_unlock_ddr_ppll0  :  1;
        unsigned int intr_clear_vote_en_err_ddr_ppll0 :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} peri_crg_intr_clear_ddr_ppll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_pll_ini_err_ddr_ppll1 :  1;
        unsigned int intr_mask_pll_unlock_ddr_ppll1  :  1;
        unsigned int intr_mask_vote_en_err_ddr_ppll1 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} peri_crg_intr_mask_ddr_ppll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_pll_ini_err_ddr_ppll1 :  1;
        unsigned int intr_clear_pll_unlock_ddr_ppll1  :  1;
        unsigned int intr_clear_vote_en_err_ddr_ppll1 :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} peri_crg_intr_clear_ddr_ppll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pll_ini_err_status_gpll      :  1;
        unsigned int intr_pll_unlock_status_gpll       :  1;
        unsigned int intr_vote_en_err_status_gpll      :  1;
        unsigned int intr_pll_ini_err_status_ppll0     :  1;
        unsigned int intr_pll_unlock_status_ppll0      :  1;
        unsigned int intr_vote_en_err_status_ppll0     :  1;
        unsigned int intr_pll_ini_err_status_ppll1     :  1;
        unsigned int intr_pll_unlock_status_ppll1      :  1;
        unsigned int intr_vote_en_err_status_ppll1     :  1;
        unsigned int intr_pll_ini_err_status_ppll2     :  1;
        unsigned int intr_pll_unlock_status_ppll2      :  1;
        unsigned int intr_vote_en_err_status_ppll2     :  1;
        unsigned int intr_pll_ini_err_status_ppll3     :  1;
        unsigned int intr_pll_unlock_status_ppll3      :  1;
        unsigned int intr_vote_en_err_status_ppll3     :  1;
        unsigned int intr_pll_ini_err_status_ddr_ppll0 :  1;
        unsigned int intr_pll_unlock_status_ddr_ppll0  :  1;
        unsigned int intr_vote_en_err_status_ddr_ppll0 :  1;
        unsigned int intr_pll_ini_err_status_ddr_ppll1 :  1;
        unsigned int intr_pll_unlock_status_ddr_ppll1  :  1;
        unsigned int intr_vote_en_err_status_ddr_ppll1 :  1;
        unsigned int reserved_0                        : 11;
    } reg;
} peri_crg_intr_status_pll_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pll_ini_err_status_msk_gpll      :  1;
        unsigned int intr_pll_unlock_status_msk_gpll       :  1;
        unsigned int intr_vote_en_err_status_msk_gpll      :  1;
        unsigned int intr_pll_ini_err_status_msk_ppll0     :  1;
        unsigned int intr_pll_unlock_status_msk_ppll0      :  1;
        unsigned int intr_vote_en_err_status_msk_ppll0     :  1;
        unsigned int intr_pll_ini_err_status_msk_ppll1     :  1;
        unsigned int intr_pll_unlock_status_msk_ppll1      :  1;
        unsigned int intr_vote_en_err_status_msk_ppll1     :  1;
        unsigned int intr_pll_ini_err_status_msk_ppll2     :  1;
        unsigned int intr_pll_unlock_status_msk_ppll2      :  1;
        unsigned int intr_vote_en_err_status_msk_ppll2     :  1;
        unsigned int intr_pll_ini_err_status_msk_ppll3     :  1;
        unsigned int intr_pll_unlock_status_msk_ppll3      :  1;
        unsigned int intr_vote_en_err_status_msk_ppll3     :  1;
        unsigned int intr_pll_ini_err_status_msk_ddr_ppll0 :  1;
        unsigned int intr_pll_unlock_status_msk_ddr_ppll0  :  1;
        unsigned int intr_vote_en_err_status_msk_ddr_ppll0 :  1;
        unsigned int intr_pll_ini_err_status_msk_ddr_ppll1 :  1;
        unsigned int intr_pll_unlock_status_msk_ddr_ppll1  :  1;
        unsigned int intr_vote_en_err_status_msk_ddr_ppll1 :  1;
        unsigned int reserved_0                            : 11;
    } reg;
} peri_crg_intr_status_pll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_vote_en :  8;
        unsigned int reserved_0   :  8;
        unsigned int _bm_         : 16;
    } reg;
} peri_crg_gpll_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_hw_vote_mask  :  8;
        unsigned int ppll0_sft_vote_mask :  8;
        unsigned int ppll0_cfg_rsv2      : 16;
    } reg;
} peri_crg_ppll0_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_vote_en :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll0_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_hw_vote_mask  :  8;
        unsigned int ppll1_sft_vote_mask :  8;
        unsigned int ppll1_cfg_rsv2      : 16;
    } reg;
} peri_crg_ppll1_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_vote_en :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll1_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_hw_vote_mask  :  8;
        unsigned int ppll2_sft_vote_mask :  8;
        unsigned int ppll2_cfg_rsv2      : 16;
    } reg;
} peri_crg_ppll2_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_vote_en :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll2_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_hw_vote_mask  :  8;
        unsigned int ppll3_sft_vote_mask :  8;
        unsigned int ppll3_cfg_rsv2      : 16;
    } reg;
} peri_crg_ppll3_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_vote_en :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll3_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_vote_en :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ddr_ppll0_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_vote_en :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ddr_ppll1_vote_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_ddrppll1_test   :  6;
        unsigned int div_clk_ddrppll0_test   :  6;
        unsigned int sc_gt_clk_ddrppll1_test :  1;
        unsigned int sc_gt_clk_ddrppll0_test :  1;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} peri_crg_clkdiv25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_gpll_test         :  6;
        unsigned int div_clk_ddr_dficlk_gpll   :  6;
        unsigned int sc_gt_clk_gpll_test       :  1;
        unsigned int sc_gt_clk_ddr_dficlk_gpll :  1;
        unsigned int sc_gt_clk_ddrppll1        :  1;
        unsigned int sc_gt_clk_ddrppll0        :  1;
        unsigned int _bm_                      : 16;
    } reg;
} peri_crg_clkdiv26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_ppll1_test   :  6;
        unsigned int div_clk_ppll0_test   :  6;
        unsigned int sc_gt_clk_ppll1_test :  1;
        unsigned int sc_gt_clk_ppll0_test :  1;
        unsigned int reserved_0           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_ppll3_test   :  6;
        unsigned int div_clk_ppll2_test   :  6;
        unsigned int sc_gt_clk_ppll3_test :  1;
        unsigned int sc_gt_clk_ppll2_test :  1;
        unsigned int reserved_0           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_sysbus : 16;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_autofsctrl23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_cfgbus : 16;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_autofsctrl24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_xctrl_cpu : 16;
        unsigned int _bm_                    : 16;
    } reg;
} peri_crg_autofsctrl25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_xctrl_ddr : 16;
        unsigned int _bm_                    : 16;
    } reg;
} peri_crg_autofsctrl26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_mainbus : 16;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_autofsctrl27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_mainbus_ub : 16;
        unsigned int _bm_                     : 16;
    } reg;
} peri_crg_autofsctrl28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_cpu_bus : 16;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_autofsctrl29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_peri_pll_test         :  5;
        unsigned int sel_clk_peri_pll_test_1st :  2;
        unsigned int sel_clk_peri_pll_test_2nd :  2;
        unsigned int reserved_0                : 23;
    } reg;
} peri_crg_perictrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_crg_reserved_in : 32;
    } reg;
} peri_crg_peristat7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_crg_reserved_out : 32;
    } reg;
} peri_crg_perictrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_syscfg_bus_timeout_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_syscfg_bus_trans_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_pericfg_bus_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_aa_cub_idle           :  1;
        unsigned int m1cub_aa_ms_idle            :  1;
        unsigned int m1cub_no_pending            :  1;
        unsigned int disp_cub_no_pending         :  1;
        unsigned int disp_cub_aa_idle            :  1;
        unsigned int idle_flag_npu2peri_cub      :  1;
        unsigned int gpu_cub_srt_idle            :  1;
        unsigned int gpu_cub_aa_idle             :  1;
        unsigned int gpu_cub_no_pending          :  1;
        unsigned int idle_flag_gpu2peri_cub      :  1;
        unsigned int cpu_aa_idle                 :  1;
        unsigned int idle_cpu_fastwakeup_ddr     :  1;
        unsigned int idle_cpu_fastwakeup_ub      :  1;
        unsigned int idle_cpu_fastwakeup_uha     :  1;
        unsigned int idle_flag_xctrl_ddr_m3      :  1;
        unsigned int idle_flag_xctrl_cpu_m3      :  1;
        unsigned int idle_flag_smmu_tbu2_peri    :  1;
        unsigned int miniisp_idle_flag           :  1;
        unsigned int idle_flag_dma_1             :  1;
        unsigned int idle_flag_dma_0             :  1;
        unsigned int idle_flag_media22peri_cub   :  1;
        unsigned int idle_flag_dram_bist_sysdata :  1;
        unsigned int idle_flag_xrcp              :  1;
        unsigned int idle_flag_sce_sec           :  1;
        unsigned int idle_flag_sce_comm          :  1;
        unsigned int bbip_idle_status            :  1;
        unsigned int idle_flag_smmu_tbu1_peri    :  1;
        unsigned int idle_flag_smmu_tbu0_peri    :  1;
        unsigned int idle_flag_perfstat_cpu      :  1;
        unsigned int idle_flag_perfstat_xrcp     :  1;
        unsigned int idle_flag_smmu_tcu_peri     :  1;
        unsigned int idle_flag_perfstat_tcubist  :  1;
    } reg;
} peri_crg_peristat8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  1;
        unsigned int idle_flag_perfstat_56_m1cub    :  1;
        unsigned int idle_flag_perfstat_55_m1cub    :  1;
        unsigned int idle_flag_perfstat_6           :  1;
        unsigned int idle_flag_perfstat_1           :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddrd    :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddrc    :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddrb    :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddra    :  1;
        unsigned int xctrl_ddr_bus_no_pending_trans :  1;
        unsigned int xctrl_cpu_bus_no_pending_trans :  1;
        unsigned int sysmem23_srt_idle              :  1;
        unsigned int sysmem01_srt_idle              :  1;
        unsigned int sysmem23_aa_idle               :  1;
        unsigned int sysmem01_aa_idle               :  1;
        unsigned int uha_nopending_3                :  1;
        unsigned int uha_nopending_2                :  1;
        unsigned int uha_nopending_1                :  1;
        unsigned int uha_nopending_0                :  1;
        unsigned int usa_wr_nopending_3             :  1;
        unsigned int uas_rd_nopending_3             :  1;
        unsigned int usa_wr_nopending_2             :  1;
        unsigned int uas_rd_nopending_2             :  1;
        unsigned int usa_wr_nopending_1             :  1;
        unsigned int uas_rd_nopending_1             :  1;
        unsigned int usa_wr_nopending_0             :  1;
        unsigned int usa_rd_nopending_0             :  1;
        unsigned int idle_flag_dram_bist_syscub     :  1;
        unsigned int m2cub_aa_cub_idle              :  1;
        unsigned int m2cub_aa_ms_idle               :  1;
        unsigned int m2cub_no_pending               :  1;
        unsigned int m1cub_srt_idle                 :  1;
    } reg;
} peri_crg_peristat9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_noc_port_no_pending_trans : 32;
    } reg;
} peri_crg_peristat10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_port_no_pending_trans   : 17;
        unsigned int idle_flag_dmc_usa_drain_req      :  1;
        unsigned int idle_flag_dmc_usa_efficiency_req :  1;
        unsigned int idle_flag_pmhub_dcc              :  1;
        unsigned int reserved_0                       : 12;
    } reg;
} peri_crg_peristat11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_port_no_pending_trans : 25;
        unsigned int reserved_0                     :  7;
    } reg;
} peri_crg_peristat12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_noc_tgt_no_pending_trans : 16;
        unsigned int reserved_0                    : 16;
    } reg;
} peri_crg_peristat13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_noc_ini_no_pending_trans : 32;
    } reg;
} peri_crg_peristat14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys1_noc_port_no_pending_trans : 32;
    } reg;
} peri_crg_peristat15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_noc_ini_no_pending_trans : 32;
    } reg;
} peri_crg_peristat16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_noc_tgt_no_pending_trans : 32;
    } reg;
} peri_crg_peristat17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_noc_port_no_pending_trans : 32;
    } reg;
} peri_crg_peristat18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_noc_port_no_pending_trans : 32;
    } reg;
} peri_crg_peristat19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_noc_port_no_pending_trans : 24;
        unsigned int reserved_0                     :  8;
    } reg;
} peri_crg_peristat20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_noc_port_no_pending_trans : 20;
        unsigned int reserved_0                    : 12;
    } reg;
} peri_crg_peristat21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpucfg_noc_port_no_pending_trans :  8;
        unsigned int reserved_0                       : 24;
    } reg;
} peri_crg_peristat22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media2_noc_port_no_pending_trans : 28;
        unsigned int reserved_0                       :  4;
    } reg;
} peri_crg_peristat23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_port_no_pending_trans : 29;
        unsigned int reserved_0                    :  3;
    } reg;
} peri_crg_peristat24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_cfg_noc_port_no_pending_trans :  9;
        unsigned int reserved_0                        : 23;
    } reg;
} peri_crg_peristat25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_ini_no_pending_trans : 32;
    } reg;
} peri_crg_peristat26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_tgt_no_pending_trans : 32;
    } reg;
} peri_crg_peristat27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_noc_no_pending_trans : 23;
        unsigned int reserved_0               :  9;
    } reg;
} peri_crg_peristat40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media1_noc_no_pending_trans : 14;
        unsigned int reserved_0                  : 18;
    } reg;
} peri_crg_peristat41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media2_noc_no_pending_trans : 28;
        unsigned int reserved_0                  :  4;
    } reg;
} peri_crg_peristat42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysbus_idle_cnt_1 : 32;
    } reg;
} peri_crg_peristat33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysbus_busy_cnt_0 : 32;
    } reg;
} peri_crg_peristat34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysbus_busy_cnt_1 : 32;
    } reg;
} peri_crg_peristat35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgbus_idle_cnt_0 : 32;
    } reg;
} peri_crg_peristat36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgbus_idle_cnt_1 : 32;
    } reg;
} peri_crg_peristat37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgbus_busy_cnt_0 : 32;
    } reg;
} peri_crg_peristat38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgbus_busy_cnt_1 : 32;
    } reg;
} peri_crg_peristat39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_perfstat     :  1;
        unsigned int gt_clk_dcc           :  1;
        unsigned int gt_aclk_dcc          :  1;
        unsigned int gt_clk_dma_bus_data  :  1;
        unsigned int gt_clk_cfgbus_dma    :  1;
        unsigned int gt_clk_dma0          :  1;
        unsigned int gt_clk_dma1          :  1;
        unsigned int gt_pclk_dma0         :  1;
        unsigned int gt_pclk_dma1         :  1;
        unsigned int gt_clk_dma0_tpc      :  1;
        unsigned int gt_clk_dma1_tpc      :  1;
        unsigned int gt_pclk_dma0_tpc     :  1;
        unsigned int gt_pclk_dma1_tpc     :  1;
        unsigned int gt_pclk_xrcp_tpc     :  1;
        unsigned int gt_clk_xrcp_tpc      :  1;
        unsigned int gt_pclk_xrcp         :  1;
        unsigned int gt_clk_xrcp          :  1;
        unsigned int gt_pclk_spi4         :  1;
        unsigned int gt_pclk_spi5         :  1;
        unsigned int gt_pclk_spi6         :  1;
        unsigned int gt_clk_spi4          :  1;
        unsigned int gt_clk_spi5          :  1;
        unsigned int gt_clk_spi6          :  1;
        unsigned int gt_pclk_spi2         :  1;
        unsigned int gt_clk_spi2          :  1;
        unsigned int gt_pclk_spi3         :  1;
        unsigned int gt_clk_spi3          :  1;
        unsigned int gt_aclk_perfstat     :  1;
        unsigned int gt_pclk_perfmon_peri :  1;
        unsigned int gt_aclk_perfctrl     :  1;
        unsigned int gt_pclk_spi8         :  1;
        unsigned int gt_clk_spi8          :  1;
    } reg;
} peri_crg_clkgt4_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_perfstat     :  1;
        unsigned int gt_clk_dcc           :  1;
        unsigned int gt_aclk_dcc          :  1;
        unsigned int gt_clk_dma_bus_data  :  1;
        unsigned int gt_clk_cfgbus_dma    :  1;
        unsigned int gt_clk_dma0          :  1;
        unsigned int gt_clk_dma1          :  1;
        unsigned int gt_pclk_dma0         :  1;
        unsigned int gt_pclk_dma1         :  1;
        unsigned int gt_clk_dma0_tpc      :  1;
        unsigned int gt_clk_dma1_tpc      :  1;
        unsigned int gt_pclk_dma0_tpc     :  1;
        unsigned int gt_pclk_dma1_tpc     :  1;
        unsigned int gt_pclk_xrcp_tpc     :  1;
        unsigned int gt_clk_xrcp_tpc      :  1;
        unsigned int gt_pclk_xrcp         :  1;
        unsigned int gt_clk_xrcp          :  1;
        unsigned int gt_pclk_spi4         :  1;
        unsigned int gt_pclk_spi5         :  1;
        unsigned int gt_pclk_spi6         :  1;
        unsigned int gt_clk_spi4          :  1;
        unsigned int gt_clk_spi5          :  1;
        unsigned int gt_clk_spi6          :  1;
        unsigned int gt_pclk_spi2         :  1;
        unsigned int gt_clk_spi2          :  1;
        unsigned int gt_pclk_spi3         :  1;
        unsigned int gt_clk_spi3          :  1;
        unsigned int gt_aclk_perfstat     :  1;
        unsigned int gt_pclk_perfmon_peri :  1;
        unsigned int gt_aclk_perfctrl     :  1;
        unsigned int gt_pclk_spi8         :  1;
        unsigned int gt_clk_spi8          :  1;
    } reg;
} peri_crg_clkgt4_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_perfstat     :  1;
        unsigned int gt_clk_dcc           :  1;
        unsigned int gt_aclk_dcc          :  1;
        unsigned int gt_clk_dma_bus_data  :  1;
        unsigned int gt_clk_cfgbus_dma    :  1;
        unsigned int gt_clk_dma0          :  1;
        unsigned int gt_clk_dma1          :  1;
        unsigned int gt_pclk_dma0         :  1;
        unsigned int gt_pclk_dma1         :  1;
        unsigned int gt_clk_dma0_tpc      :  1;
        unsigned int gt_clk_dma1_tpc      :  1;
        unsigned int gt_pclk_dma0_tpc     :  1;
        unsigned int gt_pclk_dma1_tpc     :  1;
        unsigned int gt_pclk_xrcp_tpc     :  1;
        unsigned int gt_clk_xrcp_tpc      :  1;
        unsigned int gt_pclk_xrcp         :  1;
        unsigned int gt_clk_xrcp          :  1;
        unsigned int gt_pclk_spi4         :  1;
        unsigned int gt_pclk_spi5         :  1;
        unsigned int gt_pclk_spi6         :  1;
        unsigned int gt_clk_spi4          :  1;
        unsigned int gt_clk_spi5          :  1;
        unsigned int gt_clk_spi6          :  1;
        unsigned int gt_pclk_spi2         :  1;
        unsigned int gt_clk_spi2          :  1;
        unsigned int gt_pclk_spi3         :  1;
        unsigned int gt_clk_spi3          :  1;
        unsigned int gt_aclk_perfstat     :  1;
        unsigned int gt_pclk_perfmon_peri :  1;
        unsigned int gt_aclk_perfctrl     :  1;
        unsigned int gt_pclk_spi8         :  1;
        unsigned int gt_clk_spi8          :  1;
    } reg;
} peri_crg_clkgt4_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_perfstat     :  1;
        unsigned int st_clk_dcc           :  1;
        unsigned int st_aclk_dcc          :  1;
        unsigned int st_clk_dma_bus_data  :  1;
        unsigned int st_clk_cfgbus_dma    :  1;
        unsigned int st_clk_dma0          :  1;
        unsigned int st_clk_dma1          :  1;
        unsigned int st_pclk_dma0         :  1;
        unsigned int st_pclk_dma1         :  1;
        unsigned int st_clk_dma0_tpc      :  1;
        unsigned int st_clk_dma1_tpc      :  1;
        unsigned int st_pclk_dma0_tpc     :  1;
        unsigned int st_pclk_dma1_tpc     :  1;
        unsigned int st_pclk_xrcp_tpc     :  1;
        unsigned int st_clk_xrcp_tpc      :  1;
        unsigned int st_pclk_xrcp         :  1;
        unsigned int st_clk_xrcp          :  1;
        unsigned int st_pclk_spi4         :  1;
        unsigned int st_pclk_spi5         :  1;
        unsigned int st_pclk_spi6         :  1;
        unsigned int st_clk_spi4          :  1;
        unsigned int st_clk_spi5          :  1;
        unsigned int st_clk_spi6          :  1;
        unsigned int st_pclk_spi2         :  1;
        unsigned int st_clk_spi2          :  1;
        unsigned int st_pclk_spi3         :  1;
        unsigned int st_clk_spi3          :  1;
        unsigned int st_aclk_perfstat     :  1;
        unsigned int st_pclk_perfmon_peri :  1;
        unsigned int st_aclk_perfctrl     :  1;
        unsigned int st_pclk_spi8         :  1;
        unsigned int st_clk_spi8          :  1;
    } reg;
} peri_crg_clkst4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2s16         :  1;
        unsigned int gt_clk_i2s17         :  1;
        unsigned int gt_pclk_i2s16        :  1;
        unsigned int gt_pclk_i2s17        :  1;
        unsigned int gt_clk_sysdata_bist  :  1;
        unsigned int gt_clk_syscub_bist   :  1;
        unsigned int gt_pclk_sysdata_bist :  1;
        unsigned int gt_pclk_syscub_bist  :  1;
        unsigned int gt_pclk_slcl_perf    :  1;
        unsigned int gt_pclk_slcr_perf    :  1;
        unsigned int reserved_0           : 22;
    } reg;
} peri_crg_clkgt5_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2s16         :  1;
        unsigned int gt_clk_i2s17         :  1;
        unsigned int gt_pclk_i2s16        :  1;
        unsigned int gt_pclk_i2s17        :  1;
        unsigned int gt_clk_sysdata_bist  :  1;
        unsigned int gt_clk_syscub_bist   :  1;
        unsigned int gt_pclk_sysdata_bist :  1;
        unsigned int gt_pclk_syscub_bist  :  1;
        unsigned int gt_pclk_slcl_perf    :  1;
        unsigned int gt_pclk_slcr_perf    :  1;
        unsigned int reserved_0           : 22;
    } reg;
} peri_crg_clkgt5_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_i2s16         :  1;
        unsigned int gt_clk_i2s17         :  1;
        unsigned int gt_pclk_i2s16        :  1;
        unsigned int gt_pclk_i2s17        :  1;
        unsigned int gt_clk_sysdata_bist  :  1;
        unsigned int gt_clk_syscub_bist   :  1;
        unsigned int gt_pclk_sysdata_bist :  1;
        unsigned int gt_pclk_syscub_bist  :  1;
        unsigned int gt_pclk_slcl_perf    :  1;
        unsigned int gt_pclk_slcr_perf    :  1;
        unsigned int reserved_0           : 22;
    } reg;
} peri_crg_clkgt5_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_i2s16         :  1;
        unsigned int st_clk_i2s17         :  1;
        unsigned int st_pclk_i2s16        :  1;
        unsigned int st_pclk_i2s17        :  1;
        unsigned int st_clk_sysdata_bist  :  1;
        unsigned int st_clk_syscub_bist   :  1;
        unsigned int st_pclk_sysdata_bist :  1;
        unsigned int st_pclk_syscub_bist  :  1;
        unsigned int st_pclk_slcl_perf    :  1;
        unsigned int st_pclk_slcr_perf    :  1;
        unsigned int reserved_0           : 22;
    } reg;
} peri_crg_clkst5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2s16_n        :  1;
        unsigned int ip_rst_i2s17_n        :  1;
        unsigned int ip_rst_sysdata_bist_n :  1;
        unsigned int ip_rst_syscub_bist_n  :  1;
        unsigned int ip_rst_spi2_n         :  1;
        unsigned int ip_rst_spi3_n         :  1;
        unsigned int ip_rst_spi4_n         :  1;
        unsigned int ip_rst_spi5_n         :  1;
        unsigned int ip_rst_spi6_n         :  1;
        unsigned int ip_rst_spi8_n         :  1;
        unsigned int ip_rst_dma0_n         :  1;
        unsigned int ip_rst_dma1_n         :  1;
        unsigned int ip_rst_perfctrl_n     :  1;
        unsigned int ip_rst_dma0_tpc_n     :  1;
        unsigned int ip_rst_dma1_tpc_n     :  1;
        unsigned int ip_rst_xrcp_tpc_n     :  1;
        unsigned int ip_rst_xrcp_n         :  1;
        unsigned int ip_rst_dcc_n          :  1;
        unsigned int ip_rst_dma_bus_n      :  1;
        unsigned int reserved_0            : 13;
    } reg;
} peri_crg_rst3_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2s16_n        :  1;
        unsigned int ip_rst_i2s17_n        :  1;
        unsigned int ip_rst_sysdata_bist_n :  1;
        unsigned int ip_rst_syscub_bist_n  :  1;
        unsigned int ip_rst_spi2_n         :  1;
        unsigned int ip_rst_spi3_n         :  1;
        unsigned int ip_rst_spi4_n         :  1;
        unsigned int ip_rst_spi5_n         :  1;
        unsigned int ip_rst_spi6_n         :  1;
        unsigned int ip_rst_spi8_n         :  1;
        unsigned int ip_rst_dma0_n         :  1;
        unsigned int ip_rst_dma1_n         :  1;
        unsigned int ip_rst_perfctrl_n     :  1;
        unsigned int ip_rst_dma0_tpc_n     :  1;
        unsigned int ip_rst_dma1_tpc_n     :  1;
        unsigned int ip_rst_xrcp_tpc_n     :  1;
        unsigned int ip_rst_xrcp_n         :  1;
        unsigned int ip_rst_dcc_n          :  1;
        unsigned int ip_rst_dma_bus_n      :  1;
        unsigned int reserved_0            : 13;
    } reg;
} peri_crg_rst3_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_i2s16_n        :  1;
        unsigned int ip_rst_i2s17_n        :  1;
        unsigned int ip_rst_sysdata_bist_n :  1;
        unsigned int ip_rst_syscub_bist_n  :  1;
        unsigned int ip_rst_spi2_n         :  1;
        unsigned int ip_rst_spi3_n         :  1;
        unsigned int ip_rst_spi4_n         :  1;
        unsigned int ip_rst_spi5_n         :  1;
        unsigned int ip_rst_spi6_n         :  1;
        unsigned int ip_rst_spi8_n         :  1;
        unsigned int ip_rst_dma0_n         :  1;
        unsigned int ip_rst_dma1_n         :  1;
        unsigned int ip_rst_perfctrl_n     :  1;
        unsigned int ip_rst_dma0_tpc_n     :  1;
        unsigned int ip_rst_dma1_tpc_n     :  1;
        unsigned int ip_rst_xrcp_tpc_n     :  1;
        unsigned int ip_rst_xrcp_n         :  1;
        unsigned int ip_rst_dcc_n          :  1;
        unsigned int ip_rst_dma_bus_n      :  1;
        unsigned int reserved_0            : 13;
    } reg;
} peri_crg_rst3_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_spi2         :  6;
        unsigned int div_clk_bbip         :  6;
        unsigned int sc_gt_clk_spi2       :  1;
        unsigned int sc_gt_clk_bbip_ppll1 :  1;
        unsigned int sc_gt_clk_bbip_lppll :  1;
        unsigned int reserved_0           :  1;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0     :  6;
        unsigned int div_clk_spi3   :  6;
        unsigned int reserved_1     :  1;
        unsigned int sc_gt_clk_spi3 :  1;
        unsigned int reserved_2     :  2;
        unsigned int _bm_           : 16;
    } reg;
} peri_crg_clkdiv11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_spi4   :  6;
        unsigned int div_clk_spi5   :  6;
        unsigned int sc_gt_clk_spi4 :  1;
        unsigned int sc_gt_clk_spi5 :  1;
        unsigned int reserved_0     :  2;
        unsigned int _bm_           : 16;
    } reg;
} peri_crg_clkdiv12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_spi6   :  6;
        unsigned int div_clk_spi8   :  6;
        unsigned int sc_gt_clk_spi6 :  1;
        unsigned int sc_gt_clk_spi8 :  1;
        unsigned int reserved_0     :  2;
        unsigned int _bm_           : 16;
    } reg;
} peri_crg_clkdiv13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_i2s17_gpll   :  6;
        unsigned int div_clk_i2s16_gpll   :  6;
        unsigned int sc_gt_clk_i2s17_gpll :  1;
        unsigned int sc_gt_clk_i2s16_gpll :  1;
        unsigned int reserved_0           :  2;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_i2s17_gpll_div :  1;
        unsigned int div_done_clk_i2s16_gpll_div :  1;
        unsigned int reserved_0                  : 30;
    } reg;
} peri_crg_peristat46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_i2s16_inv :  1;
        unsigned int sel_clk_i2s16     :  1;
        unsigned int sel_clk_i2s17_inv :  1;
        unsigned int sel_clk_i2s17     :  1;
        unsigned int sel_clk_bbip      :  1;
        unsigned int reserved_0        : 11;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_clkdiv47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_logic    :  1;
        unsigned int gt_clk_ppll1_logic    :  1;
        unsigned int gt_clk_ppll2_logic    :  1;
        unsigned int gt_clk_ppll3_logic    :  1;
        unsigned int gt_clk_gpll_logic     :  1;
        unsigned int gt_clk_ddrppll0_logic :  1;
        unsigned int gt_clk_ddrppll1_logic :  1;
        unsigned int gt_clk_sysbus_bbip    :  1;
        unsigned int gt_clk_cfgbus_bbip    :  1;
        unsigned int gt_clk_bbip_procm     :  1;
        unsigned int gt_clk_bbip_ref       :  1;
        unsigned int reserved_0            :  5;
        unsigned int gt_clk_bbip_origin    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_bbip           :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_uha_cfg        :  1;
        unsigned int gt_clk_uha_ref        :  1;
        unsigned int gt_clk_uha_apb        :  1;
        unsigned int reserved_3            :  2;
        unsigned int gt_clk_uha_ref_peri   :  1;
        unsigned int gt_clk_slc_scandump   :  1;
        unsigned int gt_clk_slc_ela        :  1;
        unsigned int reserved_4            :  4;
    } reg;
} peri_crg_clkgt14_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_logic    :  1;
        unsigned int gt_clk_ppll1_logic    :  1;
        unsigned int gt_clk_ppll2_logic    :  1;
        unsigned int gt_clk_ppll3_logic    :  1;
        unsigned int gt_clk_gpll_logic     :  1;
        unsigned int gt_clk_ddrppll0_logic :  1;
        unsigned int gt_clk_ddrppll1_logic :  1;
        unsigned int gt_clk_sysbus_bbip    :  1;
        unsigned int gt_clk_cfgbus_bbip    :  1;
        unsigned int gt_clk_bbip_procm     :  1;
        unsigned int gt_clk_bbip_ref       :  1;
        unsigned int reserved_0            :  5;
        unsigned int gt_clk_bbip_origin    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_bbip           :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_uha_cfg        :  1;
        unsigned int gt_clk_uha_ref        :  1;
        unsigned int gt_clk_uha_apb        :  1;
        unsigned int reserved_3            :  2;
        unsigned int gt_clk_uha_ref_peri   :  1;
        unsigned int gt_clk_slc_scandump   :  1;
        unsigned int gt_clk_slc_ela        :  1;
        unsigned int reserved_4            :  4;
    } reg;
} peri_crg_clkgt14_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_ppll0_logic    :  1;
        unsigned int gt_clk_ppll1_logic    :  1;
        unsigned int gt_clk_ppll2_logic    :  1;
        unsigned int gt_clk_ppll3_logic    :  1;
        unsigned int gt_clk_gpll_logic     :  1;
        unsigned int gt_clk_ddrppll0_logic :  1;
        unsigned int gt_clk_ddrppll1_logic :  1;
        unsigned int gt_clk_sysbus_bbip    :  1;
        unsigned int gt_clk_cfgbus_bbip    :  1;
        unsigned int gt_clk_bbip_procm     :  1;
        unsigned int gt_clk_bbip_ref       :  1;
        unsigned int reserved_0            :  5;
        unsigned int gt_clk_bbip_origin    :  1;
        unsigned int reserved_1            :  1;
        unsigned int gt_clk_bbip           :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_uha_cfg        :  1;
        unsigned int gt_clk_uha_ref        :  1;
        unsigned int gt_clk_uha_apb        :  1;
        unsigned int reserved_3            :  2;
        unsigned int gt_clk_uha_ref_peri   :  1;
        unsigned int gt_clk_slc_scandump   :  1;
        unsigned int gt_clk_slc_ela        :  1;
        unsigned int reserved_4            :  4;
    } reg;
} peri_crg_clkgt14_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_ppll0_logic           :  1;
        unsigned int st_clk_ppll1_logic           :  1;
        unsigned int st_clk_ppll2_logic           :  1;
        unsigned int st_clk_ppll3_logic           :  1;
        unsigned int st_clk_gpll_logic            :  1;
        unsigned int st_clk_ddrppll0_logic        :  1;
        unsigned int st_clk_ddrppll1_logic        :  1;
        unsigned int st_clk_sysbus_bbip           :  1;
        unsigned int st_clk_cfgbus_bbip           :  1;
        unsigned int st_clk_bbip_procm            :  1;
        unsigned int st_clk_bbip_ref              :  1;
        unsigned int reserved_0                   :  2;
        unsigned int st_clk_uha_cfg_slcr          :  1;
        unsigned int st_clk_uha_ref_slcr          :  1;
        unsigned int st_clk_uha_apb_slcr          :  1;
        unsigned int st_clk_bbip_origin           :  1;
        unsigned int reserved_1                   :  1;
        unsigned int st_clk_bbip                  :  1;
        unsigned int reserved_2                   :  1;
        unsigned int st_clk_uha_cfg_slcl          :  1;
        unsigned int st_clk_uha_ref_slcl          :  1;
        unsigned int st_clk_uha_apb_slcl          :  1;
        unsigned int reserved_3                   :  2;
        unsigned int st_clk_uha_ref_peri          :  1;
        unsigned int st_clk_slc_scandump_01       :  1;
        unsigned int st_clk_slc_ela_01            :  1;
        unsigned int st_clk_slc_scandump_shift_01 :  1;
        unsigned int st_clk_slc_scandump_23       :  1;
        unsigned int st_clk_slc_ela_23            :  1;
        unsigned int st_clk_slc_scandump_shift_23 :  1;
    } reg;
} peri_crg_clkst14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_peri_timer4   :  1;
        unsigned int gt_pclk_peri_timer_s :  1;
        unsigned int gt_pclk_pctrl        :  1;
        unsigned int gt_pclk_spi0         :  1;
        unsigned int gt_clk_spi0          :  1;
        unsigned int gt_pclk_spi1_dma     :  1;
        unsigned int gt_clk_spi1_dma      :  1;
        unsigned int gt_aclk_spi1_dma     :  1;
        unsigned int gt_pclk_spi7         :  1;
        unsigned int gt_pclk_qspi9        :  1;
        unsigned int gt_clk_spi7          :  1;
        unsigned int gt_clk_qspi9         :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_i2c10        :  1;
        unsigned int gt_clk_i2c10         :  1;
        unsigned int gt_pclk_peril_iocp   :  1;
        unsigned int gt_pclk_perir_iocp   :  1;
        unsigned int gt_clk_csi_iocp      :  1;
        unsigned int gt_clk_csi_gpiodb    :  1;
        unsigned int reserved_2           :  1;
        unsigned int gt_clk_hss2_gpio0_db :  1;
        unsigned int gt_clk_hss2_gpio1_db :  1;
        unsigned int gt_pclk_perir_gpio   :  1;
        unsigned int gt_pclk_peril_gpio   :  1;
        unsigned int gt_clk_perir_gpiodb  :  1;
        unsigned int gt_clk_peril_gpiodb  :  1;
        unsigned int gt_pclk_i3c1         :  1;
        unsigned int gt_clk_i3c1          :  1;
        unsigned int gt_clk_cfgbus_xrdc   :  1;
        unsigned int gt_clk_sysbus_xrdc   :  1;
        unsigned int reserved_3           :  1;
    } reg;
} peri_crg_clkgt6_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_peri_timer4   :  1;
        unsigned int gt_pclk_peri_timer_s :  1;
        unsigned int gt_pclk_pctrl        :  1;
        unsigned int gt_pclk_spi0         :  1;
        unsigned int gt_clk_spi0          :  1;
        unsigned int gt_pclk_spi1_dma     :  1;
        unsigned int gt_clk_spi1_dma      :  1;
        unsigned int gt_aclk_spi1_dma     :  1;
        unsigned int gt_pclk_spi7         :  1;
        unsigned int gt_pclk_qspi9        :  1;
        unsigned int gt_clk_spi7          :  1;
        unsigned int gt_clk_qspi9         :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_i2c10        :  1;
        unsigned int gt_clk_i2c10         :  1;
        unsigned int gt_pclk_peril_iocp   :  1;
        unsigned int gt_pclk_perir_iocp   :  1;
        unsigned int gt_clk_csi_iocp      :  1;
        unsigned int gt_clk_csi_gpiodb    :  1;
        unsigned int reserved_2           :  1;
        unsigned int gt_clk_hss2_gpio0_db :  1;
        unsigned int gt_clk_hss2_gpio1_db :  1;
        unsigned int gt_pclk_perir_gpio   :  1;
        unsigned int gt_pclk_peril_gpio   :  1;
        unsigned int gt_clk_perir_gpiodb  :  1;
        unsigned int gt_clk_peril_gpiodb  :  1;
        unsigned int gt_pclk_i3c1         :  1;
        unsigned int gt_clk_i3c1          :  1;
        unsigned int gt_clk_cfgbus_xrdc   :  1;
        unsigned int gt_clk_sysbus_xrdc   :  1;
        unsigned int reserved_3           :  1;
    } reg;
} peri_crg_clkgt6_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  1;
        unsigned int gt_clk_peri_timer4   :  1;
        unsigned int gt_pclk_peri_timer_s :  1;
        unsigned int gt_pclk_pctrl        :  1;
        unsigned int gt_pclk_spi0         :  1;
        unsigned int gt_clk_spi0          :  1;
        unsigned int gt_pclk_spi1_dma     :  1;
        unsigned int gt_clk_spi1_dma      :  1;
        unsigned int gt_aclk_spi1_dma     :  1;
        unsigned int gt_pclk_spi7         :  1;
        unsigned int gt_pclk_qspi9        :  1;
        unsigned int gt_clk_spi7          :  1;
        unsigned int gt_clk_qspi9         :  1;
        unsigned int reserved_1           :  1;
        unsigned int gt_pclk_i2c10        :  1;
        unsigned int gt_clk_i2c10         :  1;
        unsigned int gt_pclk_peril_iocp   :  1;
        unsigned int gt_pclk_perir_iocp   :  1;
        unsigned int gt_clk_csi_iocp      :  1;
        unsigned int gt_clk_csi_gpiodb    :  1;
        unsigned int reserved_2           :  1;
        unsigned int gt_clk_hss2_gpio0_db :  1;
        unsigned int gt_clk_hss2_gpio1_db :  1;
        unsigned int gt_pclk_perir_gpio   :  1;
        unsigned int gt_pclk_peril_gpio   :  1;
        unsigned int gt_clk_perir_gpiodb  :  1;
        unsigned int gt_clk_peril_gpiodb  :  1;
        unsigned int gt_pclk_i3c1         :  1;
        unsigned int gt_clk_i3c1          :  1;
        unsigned int gt_clk_cfgbus_xrdc   :  1;
        unsigned int gt_clk_sysbus_xrdc   :  1;
        unsigned int reserved_3           :  1;
    } reg;
} peri_crg_clkgt6_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  1;
        unsigned int st_clk_peri_timer4   :  1;
        unsigned int st_pclk_peri_timer_s :  1;
        unsigned int st_pclk_pctrl        :  1;
        unsigned int st_pclk_spi0         :  1;
        unsigned int st_clk_spi0          :  1;
        unsigned int st_pclk_spi1_dma     :  1;
        unsigned int st_clk_spi1_dma      :  1;
        unsigned int st_aclk_spi1_dma     :  1;
        unsigned int st_pclk_spi7         :  1;
        unsigned int st_pclk_qspi9        :  1;
        unsigned int st_clk_spi7          :  1;
        unsigned int st_clk_qspi9         :  1;
        unsigned int reserved_1           :  1;
        unsigned int st_pclk_i2c10        :  1;
        unsigned int st_clk_i2c10         :  1;
        unsigned int st_pclk_peril_iocp   :  1;
        unsigned int st_pclk_perir_iocp   :  1;
        unsigned int st_clk_csi_iocp      :  1;
        unsigned int st_clk_csi_gpiodb    :  1;
        unsigned int reserved_2           :  1;
        unsigned int st_clk_hss2_gpio0_db :  1;
        unsigned int st_clk_hss2_gpio1_db :  1;
        unsigned int st_pclk_perir_gpio   :  1;
        unsigned int st_pclk_peril_gpio   :  1;
        unsigned int st_clk_perir_gpiodb  :  1;
        unsigned int st_clk_peril_gpiodb  :  1;
        unsigned int st_pclk_i3c1         :  1;
        unsigned int st_clk_i3c1          :  1;
        unsigned int st_clk_cfgbus_xrdc   :  1;
        unsigned int st_clk_sysbus_xrdc   :  1;
        unsigned int reserved_3           :  1;
    } reg;
} peri_crg_clkst6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrcc_scecomm_n  :  1;
        unsigned int ip_rst_peri_timer4_n   :  1;
        unsigned int ip_prst_peri_timer_s_n :  1;
        unsigned int ip_prst_pctrl_n        :  1;
        unsigned int ip_rst_spi0_n          :  1;
        unsigned int ip_rst_spi1_dma_n      :  1;
        unsigned int ip_rst_spi7_n          :  1;
        unsigned int ip_rst_qspi9_n         :  1;
        unsigned int ip_prst_i2c10_n        :  1;
        unsigned int ip_rst_i2c10_n         :  1;
        unsigned int ip_prst_peril_iocp_n   :  1;
        unsigned int ip_prst_perir_iocp_n   :  1;
        unsigned int ip_rst_csi_iocp_n      :  1;
        unsigned int ip_rst_csi_iocp_crg_n  :  1;
        unsigned int ip_rst_hss2_iocp_crg_n :  1;
        unsigned int ip_prst_hss2_iopad0_n  :  1;
        unsigned int ip_prst_hss2_iopad1_n  :  1;
        unsigned int ip_rst_hss2_gpio0_db_n :  1;
        unsigned int ip_rst_hss2_gpio1_db_n :  1;
        unsigned int ip_prst_perir_gpio_n   :  1;
        unsigned int ip_prst_peril_gpio_n   :  1;
        unsigned int ip_rst_perir_gpiodb_n  :  1;
        unsigned int ip_rst_peril_gpiodb_n  :  1;
        unsigned int ip_rst_csi_gpiodb_n    :  1;
        unsigned int ip_rst_i3c1_n          :  1;
        unsigned int reserved_0             :  7;
    } reg;
} peri_crg_rst4_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrcc_scecomm_n  :  1;
        unsigned int ip_rst_peri_timer4_n   :  1;
        unsigned int ip_prst_peri_timer_s_n :  1;
        unsigned int ip_prst_pctrl_n        :  1;
        unsigned int ip_rst_spi0_n          :  1;
        unsigned int ip_rst_spi1_dma_n      :  1;
        unsigned int ip_rst_spi7_n          :  1;
        unsigned int ip_rst_qspi9_n         :  1;
        unsigned int ip_prst_i2c10_n        :  1;
        unsigned int ip_rst_i2c10_n         :  1;
        unsigned int ip_prst_peril_iocp_n   :  1;
        unsigned int ip_prst_perir_iocp_n   :  1;
        unsigned int ip_rst_csi_iocp_n      :  1;
        unsigned int ip_rst_csi_iocp_crg_n  :  1;
        unsigned int ip_rst_hss2_iocp_crg_n :  1;
        unsigned int ip_prst_hss2_iopad0_n  :  1;
        unsigned int ip_prst_hss2_iopad1_n  :  1;
        unsigned int ip_rst_hss2_gpio0_db_n :  1;
        unsigned int ip_rst_hss2_gpio1_db_n :  1;
        unsigned int ip_prst_perir_gpio_n   :  1;
        unsigned int ip_prst_peril_gpio_n   :  1;
        unsigned int ip_rst_perir_gpiodb_n  :  1;
        unsigned int ip_rst_peril_gpiodb_n  :  1;
        unsigned int ip_rst_csi_gpiodb_n    :  1;
        unsigned int ip_rst_i3c1_n          :  1;
        unsigned int reserved_0             :  7;
    } reg;
} peri_crg_rst4_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_xrcc_scecomm_n  :  1;
        unsigned int ip_rst_peri_timer4_n   :  1;
        unsigned int ip_prst_peri_timer_s_n :  1;
        unsigned int ip_prst_pctrl_n        :  1;
        unsigned int ip_rst_spi0_n          :  1;
        unsigned int ip_rst_spi1_dma_n      :  1;
        unsigned int ip_rst_spi7_n          :  1;
        unsigned int ip_rst_qspi9_n         :  1;
        unsigned int ip_prst_i2c10_n        :  1;
        unsigned int ip_rst_i2c10_n         :  1;
        unsigned int ip_prst_peril_iocp_n   :  1;
        unsigned int ip_prst_perir_iocp_n   :  1;
        unsigned int ip_rst_csi_iocp_n      :  1;
        unsigned int ip_rst_csi_iocp_crg_n  :  1;
        unsigned int ip_rst_hss2_iocp_crg_n :  1;
        unsigned int ip_prst_hss2_iopad0_n  :  1;
        unsigned int ip_prst_hss2_iopad1_n  :  1;
        unsigned int ip_rst_hss2_gpio0_db_n :  1;
        unsigned int ip_rst_hss2_gpio1_db_n :  1;
        unsigned int ip_prst_perir_gpio_n   :  1;
        unsigned int ip_prst_peril_gpio_n   :  1;
        unsigned int ip_rst_perir_gpiodb_n  :  1;
        unsigned int ip_rst_peril_gpiodb_n  :  1;
        unsigned int ip_rst_csi_gpiodb_n    :  1;
        unsigned int ip_rst_i3c1_n          :  1;
        unsigned int reserved_0             :  7;
    } reg;
} peri_crg_rst4_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_spi0       :  6;
        unsigned int div_clk_spi1_dma   :  6;
        unsigned int sc_gt_clk_spi0     :  1;
        unsigned int sc_gt_clk_spi1_dma :  1;
        unsigned int reserved_0         :  2;
        unsigned int _bm_               : 16;
    } reg;
} peri_crg_clkdiv9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_spi7    :  6;
        unsigned int div_clk_qspi9   :  6;
        unsigned int sc_gt_clk_spi7  :  1;
        unsigned int sc_gt_clk_qspi9 :  1;
        unsigned int reserved_0      :  2;
        unsigned int _bm_            : 16;
    } reg;
} peri_crg_clkdiv39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss2_gpio_db  :  6;
        unsigned int div_clk_peri_gpiodb   :  6;
        unsigned int reserved_0            :  1;
        unsigned int sc_gt_clk_peri_gpiodb :  1;
        unsigned int reserved_1            :  2;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_clkdiv40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_csi_gpiodb :  4;
        unsigned int reserved_0         : 12;
        unsigned int _bm_               : 16;
    } reg;
} peri_crg_clkdiv45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_gpiodb :  1;
        unsigned int reserved_0     : 15;
        unsigned int _bm_           : 16;
    } reg;
} peri_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_xrcc_abrg              :  1;
        unsigned int gt_clk_xrcc_trng               :  1;
        unsigned int gt_clk_xrcc_wrapkm             :  1;
        unsigned int gt_clk_xrcc_trng_div8          :  1;
        unsigned int reserved_0                     :  2;
        unsigned int gt_clk_cfgbus_mfwsys1_rs_peri  :  1;
        unsigned int gt_clk_cfgbus_mfwsys0_rs_peri  :  1;
        unsigned int reserved_1                     :  2;
        unsigned int gt_clk_xrcc_scesec             :  1;
        unsigned int gt_clk_xrcc_scecomm            :  1;
        unsigned int gt_clk_cfgbus_bc_usap3_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap2_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap1_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap0_rs_peri :  1;
        unsigned int reserved_2                     : 16;
    } reg;
} peri_crg_clkgt7_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_xrcc_abrg              :  1;
        unsigned int gt_clk_xrcc_trng               :  1;
        unsigned int gt_clk_xrcc_wrapkm             :  1;
        unsigned int gt_clk_xrcc_trng_div8          :  1;
        unsigned int reserved_0                     :  2;
        unsigned int gt_clk_cfgbus_mfwsys1_rs_peri  :  1;
        unsigned int gt_clk_cfgbus_mfwsys0_rs_peri  :  1;
        unsigned int reserved_1                     :  2;
        unsigned int gt_clk_xrcc_scesec             :  1;
        unsigned int gt_clk_xrcc_scecomm            :  1;
        unsigned int gt_clk_cfgbus_bc_usap3_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap2_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap1_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap0_rs_peri :  1;
        unsigned int reserved_2                     : 16;
    } reg;
} peri_crg_clkgt7_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_xrcc_abrg              :  1;
        unsigned int gt_clk_xrcc_trng               :  1;
        unsigned int gt_clk_xrcc_wrapkm             :  1;
        unsigned int gt_clk_xrcc_trng_div8          :  1;
        unsigned int reserved_0                     :  2;
        unsigned int gt_clk_cfgbus_mfwsys1_rs_peri  :  1;
        unsigned int gt_clk_cfgbus_mfwsys0_rs_peri  :  1;
        unsigned int reserved_1                     :  2;
        unsigned int gt_clk_xrcc_scesec             :  1;
        unsigned int gt_clk_xrcc_scecomm            :  1;
        unsigned int gt_clk_cfgbus_bc_usap3_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap2_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap1_rs_peri :  1;
        unsigned int gt_clk_cfgbus_bc_usap0_rs_peri :  1;
        unsigned int reserved_2                     : 16;
    } reg;
} peri_crg_clkgt7_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_xrcc_abrg_slv          :  1;
        unsigned int st_clk_xrcc_trng               :  1;
        unsigned int st_clk_xrcc_wrapkm             :  1;
        unsigned int st_clk_xrcc_trng_div8          :  1;
        unsigned int st_pclk_xrcc_abrg_mst          :  1;
        unsigned int reserved_0                     :  1;
        unsigned int st_clk_cfgbus_mfwsys1_rs_peri  :  1;
        unsigned int st_clk_cfgbus_mfwsys0_rs_peri  :  1;
        unsigned int reserved_1                     :  2;
        unsigned int st_clk_xrcc_scesec             :  1;
        unsigned int st_clk_xrcc_scecomm            :  1;
        unsigned int st_clk_cfgbus_bc_usap3_rs_peri :  1;
        unsigned int st_clk_cfgbus_bc_usap2_rs_peri :  1;
        unsigned int st_clk_cfgbus_bc_usap1_rs_peri :  1;
        unsigned int st_clk_cfgbus_bc_usap0_rs_peri :  1;
        unsigned int reserved_2                     : 16;
    } reg;
} peri_crg_clkst7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_peri_timer5 :  1;
        unsigned int gt_clk_peri_timer6 :  1;
        unsigned int gt_clk_peri_timer7 :  1;
        unsigned int gt_pclk_peri_ipc0  :  1;
        unsigned int reserved_1         : 24;
    } reg;
} peri_crg_clkgt8_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_peri_timer5 :  1;
        unsigned int gt_clk_peri_timer6 :  1;
        unsigned int gt_clk_peri_timer7 :  1;
        unsigned int gt_pclk_peri_ipc0  :  1;
        unsigned int reserved_1         : 24;
    } reg;
} peri_crg_clkgt8_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  4;
        unsigned int gt_clk_peri_timer5 :  1;
        unsigned int gt_clk_peri_timer6 :  1;
        unsigned int gt_clk_peri_timer7 :  1;
        unsigned int gt_pclk_peri_ipc0  :  1;
        unsigned int reserved_1         : 24;
    } reg;
} peri_crg_clkgt8_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  4;
        unsigned int st_clk_peri_timer5 :  1;
        unsigned int st_clk_peri_timer6 :  1;
        unsigned int st_clk_peri_timer7 :  1;
        unsigned int st_pclk_peri_ipc0  :  1;
        unsigned int reserved_1         : 24;
    } reg;
} peri_crg_clkst8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_data       :  1;
        unsigned int gt_clk_cfgbus             :  1;
        unsigned int gt_clk_sysbus_data        :  1;
        unsigned int gt_clk_ddr_mainbus_slv    :  1;
        unsigned int gt_clk_ddr_broadcast_slv  :  1;
        unsigned int gt_clk_broadcast_sysbus   :  1;
        unsigned int gt_clk_broadcast_cfgbus   :  1;
        unsigned int gt_clk_broadcast_xctrlddr :  1;
        unsigned int gt_clk_cfgbus_xctrlddr    :  1;
        unsigned int reserved_0                :  6;
        unsigned int gt_clk_sysbus_cfg         :  1;
        unsigned int gt_clk_sysbus_xctrlddr    :  1;
        unsigned int reserved_1                :  8;
        unsigned int gt_pclk_peri_wdt3         :  1;
        unsigned int gt_pclk_peri_wdt2         :  1;
        unsigned int gt_clk_gpll_peri          :  1;
        unsigned int reserved_2                :  4;
    } reg;
} peri_crg_clkgt9_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_data       :  1;
        unsigned int gt_clk_cfgbus             :  1;
        unsigned int gt_clk_sysbus_data        :  1;
        unsigned int gt_clk_ddr_mainbus_slv    :  1;
        unsigned int gt_clk_ddr_broadcast_slv  :  1;
        unsigned int gt_clk_broadcast_sysbus   :  1;
        unsigned int gt_clk_broadcast_cfgbus   :  1;
        unsigned int gt_clk_broadcast_xctrlddr :  1;
        unsigned int gt_clk_cfgbus_xctrlddr    :  1;
        unsigned int reserved_0                :  6;
        unsigned int gt_clk_sysbus_cfg         :  1;
        unsigned int gt_clk_sysbus_xctrlddr    :  1;
        unsigned int reserved_1                :  8;
        unsigned int gt_pclk_peri_wdt3         :  1;
        unsigned int gt_pclk_peri_wdt2         :  1;
        unsigned int gt_clk_gpll_peri          :  1;
        unsigned int reserved_2                :  4;
    } reg;
} peri_crg_clkgt9_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_mainbus_data       :  1;
        unsigned int gt_clk_cfgbus             :  1;
        unsigned int gt_clk_sysbus_data        :  1;
        unsigned int gt_clk_ddr_mainbus_slv    :  1;
        unsigned int gt_clk_ddr_broadcast_slv  :  1;
        unsigned int gt_clk_broadcast_sysbus   :  1;
        unsigned int gt_clk_broadcast_cfgbus   :  1;
        unsigned int gt_clk_broadcast_xctrlddr :  1;
        unsigned int gt_clk_cfgbus_xctrlddr    :  1;
        unsigned int reserved_0                :  6;
        unsigned int gt_clk_sysbus_cfg         :  1;
        unsigned int gt_clk_sysbus_xctrlddr    :  1;
        unsigned int reserved_1                :  8;
        unsigned int gt_pclk_peri_wdt3         :  1;
        unsigned int gt_pclk_peri_wdt2         :  1;
        unsigned int gt_clk_gpll_peri          :  1;
        unsigned int reserved_2                :  4;
    } reg;
} peri_crg_clkgt9_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_mainbus_data           :  1;
        unsigned int st_clk_cfgbus                 :  1;
        unsigned int st_clk_sysbus_data            :  1;
        unsigned int st_clk_ddr_mainbus_slv_ddra   :  1;
        unsigned int st_clk_ddr_broadcast_slv_ddra :  1;
        unsigned int st_clk_broadcast_sysbus       :  1;
        unsigned int st_clk_broadcast_cfgbus       :  1;
        unsigned int st_clk_broadcast_xctrlddr     :  1;
        unsigned int st_clk_cfgbus_xctrlddr        :  1;
        unsigned int st_clk_ddr_broadcast_slv_ddrb :  1;
        unsigned int st_clk_ddr_broadcast_slv_ddrc :  1;
        unsigned int st_clk_ddr_broadcast_slv_ddrd :  1;
        unsigned int st_clk_ddr_mainbus_slv_ddrb   :  1;
        unsigned int st_clk_ddr_mainbus_slv_ddrc   :  1;
        unsigned int st_clk_ddr_mainbus_slv_ddrd   :  1;
        unsigned int st_clk_sysbus_cfg             :  1;
        unsigned int st_clk_sysbus_xctrlddr        :  1;
        unsigned int reserved_0                    :  2;
        unsigned int st_clk_lppll_peri_gt          :  1;
        unsigned int reserved_1                    :  5;
        unsigned int st_pclk_peri_wdt3             :  1;
        unsigned int st_pclk_peri_wdt2             :  1;
        unsigned int st_clk_gpll_peri              :  1;
        unsigned int reserved_2                    :  4;
    } reg;
} peri_crg_clkst9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_media1   :  1;
        unsigned int reserved_0             :  3;
        unsigned int gt_clkin_ref_ddr       :  1;
        unsigned int gt_clkin_ref_hss2      :  1;
        unsigned int reserved_1             :  1;
        unsigned int gt_clkin_ref_npu       :  1;
        unsigned int gt_clkin_ref_media2    :  1;
        unsigned int gt_clkin_ref_media1    :  1;
        unsigned int gt_clkin_ref_cpu       :  1;
        unsigned int gt_clkin_ref_csi       :  1;
        unsigned int gt_clkin_ref_xctrl_ddr :  1;
        unsigned int reserved_2             : 15;
        unsigned int gt_clk_peri_wdt2       :  1;
        unsigned int gt_clk_peri_wdt3       :  1;
        unsigned int reserved_3             :  2;
    } reg;
} peri_crg_clkgt10_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_media1   :  1;
        unsigned int reserved_0             :  3;
        unsigned int gt_clkin_ref_ddr       :  1;
        unsigned int gt_clkin_ref_hss2      :  1;
        unsigned int reserved_1             :  1;
        unsigned int gt_clkin_ref_npu       :  1;
        unsigned int gt_clkin_ref_media2    :  1;
        unsigned int gt_clkin_ref_media1    :  1;
        unsigned int gt_clkin_ref_cpu       :  1;
        unsigned int gt_clkin_ref_csi       :  1;
        unsigned int gt_clkin_ref_xctrl_ddr :  1;
        unsigned int reserved_2             : 15;
        unsigned int gt_clk_peri_wdt2       :  1;
        unsigned int gt_clk_peri_wdt3       :  1;
        unsigned int reserved_3             :  2;
    } reg;
} peri_crg_clkgt10_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_media1   :  1;
        unsigned int reserved_0             :  3;
        unsigned int gt_clkin_ref_ddr       :  1;
        unsigned int gt_clkin_ref_hss2      :  1;
        unsigned int reserved_1             :  1;
        unsigned int gt_clkin_ref_npu       :  1;
        unsigned int gt_clkin_ref_media2    :  1;
        unsigned int gt_clkin_ref_media1    :  1;
        unsigned int gt_clkin_ref_cpu       :  1;
        unsigned int gt_clkin_ref_csi       :  1;
        unsigned int gt_clkin_ref_xctrl_ddr :  1;
        unsigned int reserved_2             : 15;
        unsigned int gt_clk_peri_wdt2       :  1;
        unsigned int gt_clk_peri_wdt3       :  1;
        unsigned int reserved_3             :  2;
    } reg;
} peri_crg_clkgt10_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_cfgbus_media1   :  1;
        unsigned int reserved_0             :  3;
        unsigned int st_clkin_ref_ddr       :  1;
        unsigned int st_clkin_ref_hss2      :  1;
        unsigned int reserved_1             :  1;
        unsigned int st_clkin_ref_npu       :  1;
        unsigned int st_clkin_ref_media2    :  1;
        unsigned int st_clkin_ref_media1    :  1;
        unsigned int st_clkin_ref_cpu       :  1;
        unsigned int st_clkin_ref_csi       :  1;
        unsigned int st_clkin_ref_xctrl_ddr :  1;
        unsigned int reserved_2             : 15;
        unsigned int st_clk_peri_wdt2       :  1;
        unsigned int st_clk_peri_wdt3       :  1;
        unsigned int reserved_3             :  2;
    } reg;
} peri_crg_clkst10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  4;
        unsigned int gt_clk_hss1_noc_sys0cfg          :  1;
        unsigned int gt_clk_hss1_noc_sys0data         :  1;
        unsigned int gt_clk_hss1_noc_cfg              :  1;
        unsigned int reserved_1                       :  1;
        unsigned int gt_pclk_hss1_dbg_peri_apb        :  1;
        unsigned int gt_pclk_hss1_djtag_abrg_mst      :  1;
        unsigned int gt_clk_media2_subchip_djtag      :  1;
        unsigned int gt_pclk_media2_subchip_djtag_mst :  1;
        unsigned int gt_clk_cfgbus_media2_subchip     :  1;
        unsigned int gt_pclk_npu_subchip_dap_mst      :  1;
        unsigned int gt_clk_npu_subchip_dap           :  1;
        unsigned int gt_clk_mainbus_npu_subchip       :  1;
        unsigned int gt_clk_cfgbus_npu_subchip        :  1;
        unsigned int gt_clk_npu_subsys_cfg            :  1;
        unsigned int gt_clk_dbg_peri_init_atb         :  1;
        unsigned int gt_clk_npu_subsys_dap            :  1;
        unsigned int gt_pclk_npu_subsys_dap_mst       :  1;
        unsigned int gt_clk_dbg_peri_atb              :  1;
        unsigned int gt_clk_hss2_noc_sys1cfg          :  1;
        unsigned int gt_clk_hss2_noc_sys1data         :  1;
        unsigned int gt_clk_hss2_noc_cfg              :  1;
        unsigned int gt_clk_debug_apb                 :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_slv      :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_mst      :  1;
        unsigned int gt_clk_debug_trace               :  1;
        unsigned int gt_clk_xctrl_ddr                 :  1;
        unsigned int gt_pclk_hss2_iopad0              :  1;
        unsigned int gt_pclk_hss2_iopad1              :  1;
    } reg;
} peri_crg_clkgt11_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  4;
        unsigned int gt_clk_hss1_noc_sys0cfg          :  1;
        unsigned int gt_clk_hss1_noc_sys0data         :  1;
        unsigned int gt_clk_hss1_noc_cfg              :  1;
        unsigned int reserved_1                       :  1;
        unsigned int gt_pclk_hss1_dbg_peri_apb        :  1;
        unsigned int gt_pclk_hss1_djtag_abrg_mst      :  1;
        unsigned int gt_clk_media2_subchip_djtag      :  1;
        unsigned int gt_pclk_media2_subchip_djtag_mst :  1;
        unsigned int gt_clk_cfgbus_media2_subchip     :  1;
        unsigned int gt_pclk_npu_subchip_dap_mst      :  1;
        unsigned int gt_clk_npu_subchip_dap           :  1;
        unsigned int gt_clk_mainbus_npu_subchip       :  1;
        unsigned int gt_clk_cfgbus_npu_subchip        :  1;
        unsigned int gt_clk_npu_subsys_cfg            :  1;
        unsigned int gt_clk_dbg_peri_init_atb         :  1;
        unsigned int gt_clk_npu_subsys_dap            :  1;
        unsigned int gt_pclk_npu_subsys_dap_mst       :  1;
        unsigned int gt_clk_dbg_peri_atb              :  1;
        unsigned int gt_clk_hss2_noc_sys1cfg          :  1;
        unsigned int gt_clk_hss2_noc_sys1data         :  1;
        unsigned int gt_clk_hss2_noc_cfg              :  1;
        unsigned int gt_clk_debug_apb                 :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_slv      :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_mst      :  1;
        unsigned int gt_clk_debug_trace               :  1;
        unsigned int gt_clk_xctrl_ddr                 :  1;
        unsigned int gt_pclk_hss2_iopad0              :  1;
        unsigned int gt_pclk_hss2_iopad1              :  1;
    } reg;
} peri_crg_clkgt11_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  4;
        unsigned int gt_clk_hss1_noc_sys0cfg          :  1;
        unsigned int gt_clk_hss1_noc_sys0data         :  1;
        unsigned int gt_clk_hss1_noc_cfg              :  1;
        unsigned int reserved_1                       :  1;
        unsigned int gt_pclk_hss1_dbg_peri_apb        :  1;
        unsigned int gt_pclk_hss1_djtag_abrg_mst      :  1;
        unsigned int gt_clk_media2_subchip_djtag      :  1;
        unsigned int gt_pclk_media2_subchip_djtag_mst :  1;
        unsigned int gt_clk_cfgbus_media2_subchip     :  1;
        unsigned int gt_pclk_npu_subchip_dap_mst      :  1;
        unsigned int gt_clk_npu_subchip_dap           :  1;
        unsigned int gt_clk_mainbus_npu_subchip       :  1;
        unsigned int gt_clk_cfgbus_npu_subchip        :  1;
        unsigned int gt_clk_npu_subsys_cfg            :  1;
        unsigned int gt_clk_dbg_peri_init_atb         :  1;
        unsigned int gt_clk_npu_subsys_dap            :  1;
        unsigned int gt_pclk_npu_subsys_dap_mst       :  1;
        unsigned int gt_clk_dbg_peri_atb              :  1;
        unsigned int gt_clk_hss2_noc_sys1cfg          :  1;
        unsigned int gt_clk_hss2_noc_sys1data         :  1;
        unsigned int gt_clk_hss2_noc_cfg              :  1;
        unsigned int gt_clk_debug_apb                 :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_slv      :  1;
        unsigned int gt_pclk_hss2_djtag_abrg_mst      :  1;
        unsigned int gt_clk_debug_trace               :  1;
        unsigned int gt_clk_xctrl_ddr                 :  1;
        unsigned int gt_pclk_hss2_iopad0              :  1;
        unsigned int gt_pclk_hss2_iopad1              :  1;
    } reg;
} peri_crg_clkgt11_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                       :  4;
        unsigned int st_clk_hss1_noc_sys0cfg          :  1;
        unsigned int st_clk_hss1_noc_sys0data         :  1;
        unsigned int st_clk_hss1_noc_cfg              :  1;
        unsigned int reserved_1                       :  1;
        unsigned int st_pclk_hss1_dbg_peri_apb        :  1;
        unsigned int st_pclk_hss1_djtag_abrg_mst      :  1;
        unsigned int st_clk_media2_subchip_djtag      :  1;
        unsigned int st_pclk_media2_subchip_djtag_mst :  1;
        unsigned int st_clk_cfgbus_media2_subchip     :  1;
        unsigned int st_pclk_npu_subchip_dap_mst      :  1;
        unsigned int st_clk_npu_subchip_dap           :  1;
        unsigned int st_clk_mainbus_npu_subchip       :  1;
        unsigned int st_clk_cfgbus_npu_subchip        :  1;
        unsigned int st_clk_npu_subsys_cfg            :  1;
        unsigned int st_clk_dbg_peri_init_atb         :  1;
        unsigned int st_clk_npu_subsys_dap            :  1;
        unsigned int st_pclk_npu_subsys_dap_mst       :  1;
        unsigned int st_clk_dbg_peri_atb              :  1;
        unsigned int st_clk_hss2_noc_sys1cfg          :  1;
        unsigned int st_clk_hss2_noc_sys1data         :  1;
        unsigned int st_clk_hss2_noc_cfg              :  1;
        unsigned int st_clk_debug_apb                 :  1;
        unsigned int st_pclk_hss2_djtag_abrg_slv      :  1;
        unsigned int st_pclk_hss2_djtag_abrg_mst      :  1;
        unsigned int st_clk_debug_trace               :  1;
        unsigned int st_clk_xctrl_ddr                 :  1;
        unsigned int st_pclk_hss2_iopad0              :  1;
        unsigned int st_pclk_hss2_iopad1              :  1;
    } reg;
} peri_crg_clkst11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_bus        :  1;
        unsigned int gt_clk_xctrl_cpu      :  1;
        unsigned int reserved_0            :  4;
        unsigned int gt_clk_mainbus_ddrd_r :  1;
        unsigned int gt_clk_mainbus_ddrc_r :  1;
        unsigned int gt_clk_mainbus_ddrb_r :  1;
        unsigned int gt_clk_mainbus_ddra_r :  1;
        unsigned int gt_clk_gpll_gpu       :  1;
        unsigned int gt_pclk_crg_npu       :  1;
        unsigned int gt_clk_gpll_cpu       :  1;
        unsigned int gt_clk_hss2_sdio      :  1;
        unsigned int reserved_1            :  2;
        unsigned int gt_pclk_gpu_xctrl2gpu :  1;
        unsigned int gt_pclk_crg_peri      :  1;
        unsigned int gt_pclk_crg_xctrl_ddr :  1;
        unsigned int gt_pclk_crg_gpu       :  1;
        unsigned int gt_pclk_crg_hss2      :  1;
        unsigned int gt_pclk_crg_cpu       :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_hss2           :  1;
        unsigned int gt_clk_lppll_npu      :  1;
        unsigned int gt_clk_lppll_cpu      :  1;
        unsigned int gt_pclk_crg_hss1      :  1;
        unsigned int gt_pclk_crg_media2    :  1;
        unsigned int gt_pclk_crg_media1    :  1;
        unsigned int gt_clk_ddr_dficlk     :  1;
        unsigned int gt_clk_peri2npu_func2 :  1;
        unsigned int gt_clk_peri2npu_func1 :  1;
    } reg;
} peri_crg_clkgt12_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_bus        :  1;
        unsigned int gt_clk_xctrl_cpu      :  1;
        unsigned int reserved_0            :  4;
        unsigned int gt_clk_mainbus_ddrd_r :  1;
        unsigned int gt_clk_mainbus_ddrc_r :  1;
        unsigned int gt_clk_mainbus_ddrb_r :  1;
        unsigned int gt_clk_mainbus_ddra_r :  1;
        unsigned int gt_clk_gpll_gpu       :  1;
        unsigned int gt_pclk_crg_npu       :  1;
        unsigned int gt_clk_gpll_cpu       :  1;
        unsigned int gt_clk_hss2_sdio      :  1;
        unsigned int reserved_1            :  2;
        unsigned int gt_pclk_gpu_xctrl2gpu :  1;
        unsigned int gt_pclk_crg_peri      :  1;
        unsigned int gt_pclk_crg_xctrl_ddr :  1;
        unsigned int gt_pclk_crg_gpu       :  1;
        unsigned int gt_pclk_crg_hss2      :  1;
        unsigned int gt_pclk_crg_cpu       :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_hss2           :  1;
        unsigned int gt_clk_lppll_npu      :  1;
        unsigned int gt_clk_lppll_cpu      :  1;
        unsigned int gt_pclk_crg_hss1      :  1;
        unsigned int gt_pclk_crg_media2    :  1;
        unsigned int gt_pclk_crg_media1    :  1;
        unsigned int gt_clk_ddr_dficlk     :  1;
        unsigned int gt_clk_peri2npu_func2 :  1;
        unsigned int gt_clk_peri2npu_func1 :  1;
    } reg;
} peri_crg_clkgt12_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cpu_bus        :  1;
        unsigned int gt_clk_xctrl_cpu      :  1;
        unsigned int reserved_0            :  4;
        unsigned int gt_clk_mainbus_ddrd_r :  1;
        unsigned int gt_clk_mainbus_ddrc_r :  1;
        unsigned int gt_clk_mainbus_ddrb_r :  1;
        unsigned int gt_clk_mainbus_ddra_r :  1;
        unsigned int gt_clk_gpll_gpu       :  1;
        unsigned int gt_pclk_crg_npu       :  1;
        unsigned int gt_clk_gpll_cpu       :  1;
        unsigned int gt_clk_hss2_sdio      :  1;
        unsigned int reserved_1            :  2;
        unsigned int gt_pclk_gpu_xctrl2gpu :  1;
        unsigned int gt_pclk_crg_peri      :  1;
        unsigned int gt_pclk_crg_xctrl_ddr :  1;
        unsigned int gt_pclk_crg_gpu       :  1;
        unsigned int gt_pclk_crg_hss2      :  1;
        unsigned int gt_pclk_crg_cpu       :  1;
        unsigned int reserved_2            :  1;
        unsigned int gt_clk_hss2           :  1;
        unsigned int gt_clk_lppll_npu      :  1;
        unsigned int gt_clk_lppll_cpu      :  1;
        unsigned int gt_pclk_crg_hss1      :  1;
        unsigned int gt_pclk_crg_media2    :  1;
        unsigned int gt_pclk_crg_media1    :  1;
        unsigned int gt_clk_ddr_dficlk     :  1;
        unsigned int gt_clk_peri2npu_func2 :  1;
        unsigned int gt_clk_peri2npu_func1 :  1;
    } reg;
} peri_crg_clkgt12_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_cpu_bus        :  1;
        unsigned int st_clk_xctrl_cpu      :  1;
        unsigned int reserved_0            :  4;
        unsigned int st_clk_mainbus_ddrd_r :  1;
        unsigned int st_clk_mainbus_ddrc_r :  1;
        unsigned int st_clk_mainbus_ddrb_r :  1;
        unsigned int st_clk_mainbus_ddra_r :  1;
        unsigned int st_clk_gpll_gpu       :  1;
        unsigned int st_pclk_crg_npu       :  1;
        unsigned int st_clk_gpll_cpu       :  1;
        unsigned int st_clk_hss2_sdio      :  1;
        unsigned int reserved_1            :  2;
        unsigned int st_pclk_gpu_xctrl2gpu :  1;
        unsigned int st_pclk_crg_peri      :  1;
        unsigned int st_pclk_crg_xctrl_ddr :  1;
        unsigned int st_pclk_crg_gpu       :  1;
        unsigned int st_pclk_crg_hss2      :  1;
        unsigned int st_pclk_crg_cpu       :  1;
        unsigned int reserved_2            :  1;
        unsigned int st_clk_hss2           :  1;
        unsigned int st_clk_lppll_npu      :  1;
        unsigned int st_clk_lppll_cpu      :  1;
        unsigned int st_pclk_crg_hss1      :  1;
        unsigned int st_pclk_crg_media2    :  1;
        unsigned int st_pclk_crg_media1    :  1;
        unsigned int st_clk_ddr_dficlk     :  1;
        unsigned int st_clk_peri2npu_func2 :  1;
        unsigned int st_clk_peri2npu_func1 :  1;
    } reg;
} peri_crg_clkst12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_lpis             :  1;
        unsigned int reserved_0                     :  3;
        unsigned int gt_clk_cfgbus_cpu              :  1;
        unsigned int gt_clk_cfgbus_npu              :  1;
        unsigned int reserved_1                     :  1;
        unsigned int gt_clk_sysbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrse_rs_peri     :  1;
        unsigned int reserved_2                     :  2;
        unsigned int gt_clk_cfgbus_gpu              :  1;
        unsigned int gt_clk_cfgbus_xrse             :  1;
        unsigned int reserved_3                     :  1;
        unsigned int gt_clk_sysbus_cpu              :  1;
        unsigned int reserved_4                     :  3;
        unsigned int gt_clk_sysbus_xrse             :  1;
        unsigned int reserved_5                     : 12;
    } reg;
} peri_crg_clkgt13_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_lpis             :  1;
        unsigned int reserved_0                     :  3;
        unsigned int gt_clk_cfgbus_cpu              :  1;
        unsigned int gt_clk_cfgbus_npu              :  1;
        unsigned int reserved_1                     :  1;
        unsigned int gt_clk_sysbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrse_rs_peri     :  1;
        unsigned int reserved_2                     :  2;
        unsigned int gt_clk_cfgbus_gpu              :  1;
        unsigned int gt_clk_cfgbus_xrse             :  1;
        unsigned int reserved_3                     :  1;
        unsigned int gt_clk_sysbus_cpu              :  1;
        unsigned int reserved_4                     :  3;
        unsigned int gt_clk_sysbus_xrse             :  1;
        unsigned int reserved_5                     : 12;
    } reg;
} peri_crg_clkgt13_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_cfgbus_lpis             :  1;
        unsigned int reserved_0                     :  3;
        unsigned int gt_clk_cfgbus_cpu              :  1;
        unsigned int gt_clk_cfgbus_npu              :  1;
        unsigned int reserved_1                     :  1;
        unsigned int gt_clk_sysbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrsesys0_rs_peri :  1;
        unsigned int gt_clk_cfgbus_xrse_rs_peri     :  1;
        unsigned int reserved_2                     :  2;
        unsigned int gt_clk_cfgbus_gpu              :  1;
        unsigned int gt_clk_cfgbus_xrse             :  1;
        unsigned int reserved_3                     :  1;
        unsigned int gt_clk_sysbus_cpu              :  1;
        unsigned int reserved_4                     :  3;
        unsigned int gt_clk_sysbus_xrse             :  1;
        unsigned int reserved_5                     : 12;
    } reg;
} peri_crg_clkgt13_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_cfgbus_lpis             :  1;
        unsigned int reserved_0                     :  3;
        unsigned int st_clk_cfgbus_cpu              :  1;
        unsigned int st_clk_cfgbus_npu              :  1;
        unsigned int reserved_1                     :  1;
        unsigned int st_clk_sysbus_xrsesys0_rs_peri :  1;
        unsigned int st_clk_cfgbus_xrsesys0_rs_peri :  1;
        unsigned int st_clk_cfgbus_xrse_rs_peri     :  1;
        unsigned int reserved_2                     :  2;
        unsigned int st_clk_cfgbus_gpu              :  1;
        unsigned int st_clk_cfgbus_xrse             :  1;
        unsigned int reserved_3                     :  1;
        unsigned int st_clk_sysbus_cpu              :  1;
        unsigned int reserved_4                     :  3;
        unsigned int st_clk_sysbus_xrse             :  1;
        unsigned int reserved_5                     :  7;
        unsigned int st_clk_mainbus_gpu             :  1;
        unsigned int st_clk_mainbus_media1          :  1;
        unsigned int reserved_6                     :  3;
    } reg;
} peri_crg_clkst13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  7;
        unsigned int ip_prst_peri_wdt2_n   :  1;
        unsigned int ip_prst_peri_wdt3_n   :  1;
        unsigned int reserved_1            :  4;
        unsigned int ip_rst_peri_timer5_n  :  1;
        unsigned int ip_rst_peri_timer6_n  :  1;
        unsigned int ip_rst_peri_timer7_n  :  1;
        unsigned int ip_prst_peri_ipc0_n   :  1;
        unsigned int ip_rst_uha_ref_n      :  1;
        unsigned int ip_rst_slc_scandump_n :  1;
        unsigned int reserved_2            : 13;
    } reg;
} peri_crg_rst5_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  7;
        unsigned int ip_prst_peri_wdt2_n   :  1;
        unsigned int ip_prst_peri_wdt3_n   :  1;
        unsigned int reserved_1            :  4;
        unsigned int ip_rst_peri_timer5_n  :  1;
        unsigned int ip_rst_peri_timer6_n  :  1;
        unsigned int ip_rst_peri_timer7_n  :  1;
        unsigned int ip_prst_peri_ipc0_n   :  1;
        unsigned int ip_rst_uha_ref_n      :  1;
        unsigned int ip_rst_slc_scandump_n :  1;
        unsigned int reserved_2            : 13;
    } reg;
} peri_crg_rst5_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  7;
        unsigned int ip_prst_peri_wdt2_n   :  1;
        unsigned int ip_prst_peri_wdt3_n   :  1;
        unsigned int reserved_1            :  4;
        unsigned int ip_rst_peri_timer5_n  :  1;
        unsigned int ip_rst_peri_timer6_n  :  1;
        unsigned int ip_rst_peri_timer7_n  :  1;
        unsigned int ip_prst_peri_ipc0_n   :  1;
        unsigned int ip_rst_uha_ref_n      :  1;
        unsigned int ip_rst_slc_scandump_n :  1;
        unsigned int reserved_2            : 13;
    } reg;
} peri_crg_rst5_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_xrcc_abrg_n  :  1;
        unsigned int ip_rst_xrcc_wrapkm_n :  1;
        unsigned int ip_rst_xrcc_trng_n   :  1;
        unsigned int ip_rst_xrcc_scesec_n :  1;
        unsigned int ip_rst_xrdc_n        :  1;
        unsigned int reserved_0           : 27;
    } reg;
} peri_crg_rst6_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_xrcc_abrg_n  :  1;
        unsigned int ip_rst_xrcc_wrapkm_n :  1;
        unsigned int ip_rst_xrcc_trng_n   :  1;
        unsigned int ip_rst_xrcc_scesec_n :  1;
        unsigned int ip_rst_xrdc_n        :  1;
        unsigned int reserved_0           : 27;
    } reg;
} peri_crg_rst6_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_xrcc_abrg_n  :  1;
        unsigned int ip_rst_xrcc_wrapkm_n :  1;
        unsigned int ip_rst_xrcc_trng_n   :  1;
        unsigned int ip_rst_xrcc_scesec_n :  1;
        unsigned int ip_rst_xrdc_n        :  1;
        unsigned int reserved_0           : 27;
    } reg;
} peri_crg_rst6_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                    :  2;
        unsigned int ip_rst_media2_subchip_djtag_n :  1;
        unsigned int ip_rst_npu_subsys_dap_n       :  1;
        unsigned int ip_rst_mainbus_npu_subchip_n  :  1;
        unsigned int ip_rst_npu_subchip_dap_n      :  1;
        unsigned int ip_prst_hss1_dbg_n            :  1;
        unsigned int reserved_1                    :  7;
        unsigned int ip_rst_peri_wdt2_n            :  1;
        unsigned int ip_rst_peri_wdt3_n            :  1;
        unsigned int reserved_2                    : 16;
    } reg;
} peri_crg_rst7_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                    :  2;
        unsigned int ip_rst_media2_subchip_djtag_n :  1;
        unsigned int ip_rst_npu_subsys_dap_n       :  1;
        unsigned int ip_rst_mainbus_npu_subchip_n  :  1;
        unsigned int ip_rst_npu_subchip_dap_n      :  1;
        unsigned int ip_prst_hss1_dbg_n            :  1;
        unsigned int reserved_1                    :  7;
        unsigned int ip_rst_peri_wdt2_n            :  1;
        unsigned int ip_rst_peri_wdt3_n            :  1;
        unsigned int reserved_2                    : 16;
    } reg;
} peri_crg_rst7_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                    :  2;
        unsigned int ip_rst_media2_subchip_djtag_n :  1;
        unsigned int ip_rst_npu_subsys_dap_n       :  1;
        unsigned int ip_rst_mainbus_npu_subchip_n  :  1;
        unsigned int ip_rst_npu_subchip_dap_n      :  1;
        unsigned int ip_prst_hss1_dbg_n            :  1;
        unsigned int reserved_1                    :  7;
        unsigned int ip_rst_peri_wdt2_n            :  1;
        unsigned int ip_rst_peri_wdt3_n            :  1;
        unsigned int reserved_2                    : 16;
    } reg;
} peri_crg_rst7_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_ppll0_logic_n    :  1;
        unsigned int ip_rst_ppll1_logic_n    :  1;
        unsigned int ip_rst_ppll2_logic_n    :  1;
        unsigned int ip_rst_ppll3_logic_n    :  1;
        unsigned int ip_rst_gpll_logic_n     :  1;
        unsigned int ip_rst_ddrppll0_logic_n :  1;
        unsigned int ip_rst_ddrppll1_logic_n :  1;
        unsigned int reserved_0              :  4;
        unsigned int ip_rst_ssmod_gpll_n     :  1;
        unsigned int ip_rst_ssmod_ddrppll0_n :  1;
        unsigned int ip_rst_ssmod_ddrppll1_n :  1;
        unsigned int reserved_1              :  7;
        unsigned int ip_rst_broadcast_n      :  1;
        unsigned int reserved_2              : 10;
    } reg;
} peri_crg_rst8_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_ppll0_logic_n    :  1;
        unsigned int ip_rst_ppll1_logic_n    :  1;
        unsigned int ip_rst_ppll2_logic_n    :  1;
        unsigned int ip_rst_ppll3_logic_n    :  1;
        unsigned int ip_rst_gpll_logic_n     :  1;
        unsigned int ip_rst_ddrppll0_logic_n :  1;
        unsigned int ip_rst_ddrppll1_logic_n :  1;
        unsigned int reserved_0              :  4;
        unsigned int ip_rst_ssmod_gpll_n     :  1;
        unsigned int ip_rst_ssmod_ddrppll0_n :  1;
        unsigned int ip_rst_ssmod_ddrppll1_n :  1;
        unsigned int reserved_1              :  7;
        unsigned int ip_rst_broadcast_n      :  1;
        unsigned int reserved_2              : 10;
    } reg;
} peri_crg_rst8_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_ppll0_logic_n    :  1;
        unsigned int ip_rst_ppll1_logic_n    :  1;
        unsigned int ip_rst_ppll2_logic_n    :  1;
        unsigned int ip_rst_ppll3_logic_n    :  1;
        unsigned int ip_rst_gpll_logic_n     :  1;
        unsigned int ip_rst_ddrppll0_logic_n :  1;
        unsigned int ip_rst_ddrppll1_logic_n :  1;
        unsigned int reserved_0              :  4;
        unsigned int ip_rst_ssmod_gpll_n     :  1;
        unsigned int ip_rst_ssmod_ddrppll0_n :  1;
        unsigned int ip_rst_ssmod_ddrppll1_n :  1;
        unsigned int reserved_1              :  7;
        unsigned int ip_rst_broadcast_n      :  1;
        unsigned int reserved_2              : 10;
    } reg;
} peri_crg_rst8_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           : 12;
        unsigned int ip_rst_debug_n       :  1;
        unsigned int reserved_1           :  3;
        unsigned int ip_rst_npu_subchip_n :  1;
        unsigned int ip_rst_mainbus_n     :  1;
        unsigned int ip_rst_sysbus_n      :  1;
        unsigned int ip_rst_cfgbus_n      :  1;
        unsigned int ip_rst_slc_n         :  1;
        unsigned int reserved_2           : 11;
    } reg;
} peri_crg_rst9_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           : 12;
        unsigned int ip_rst_debug_n       :  1;
        unsigned int reserved_1           :  3;
        unsigned int ip_rst_npu_subchip_n :  1;
        unsigned int ip_rst_mainbus_n     :  1;
        unsigned int ip_rst_sysbus_n      :  1;
        unsigned int ip_rst_cfgbus_n      :  1;
        unsigned int ip_rst_slc_n         :  1;
        unsigned int reserved_2           : 11;
    } reg;
} peri_crg_rst9_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           : 12;
        unsigned int ip_rst_debug_n       :  1;
        unsigned int reserved_1           :  3;
        unsigned int ip_rst_npu_subchip_n :  1;
        unsigned int ip_rst_mainbus_n     :  1;
        unsigned int ip_rst_sysbus_n      :  1;
        unsigned int ip_rst_cfgbus_n      :  1;
        unsigned int ip_rst_slc_n         :  1;
        unsigned int reserved_2           : 11;
    } reg;
} peri_crg_rst9_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_bus_n            :  1;
        unsigned int ip_rst_xctrl_ddr_n          :  1;
        unsigned int ip_rst_xctrl_cpu_n          :  1;
        unsigned int reserved_0                  :  2;
        unsigned int ip_rst_media2_n             :  1;
        unsigned int ip_rst_media1_n             :  1;
        unsigned int ip_rst_npu_n                :  1;
        unsigned int ip_rst_gpu_n                :  1;
        unsigned int ip_rst_cpu_n                :  1;
        unsigned int ip_rst_xctrl_ddr_crg_n      :  1;
        unsigned int ip_rst_xctrl_cpu_crg_n      :  1;
        unsigned int ip_rst_satcom_crg_n         :  1;
        unsigned int ip_rst_satcom_n             :  1;
        unsigned int ip_rst_slcr_crg_n           :  1;
        unsigned int ip_rst_media2_crg_n         :  1;
        unsigned int ip_rst_media1_crg_n         :  1;
        unsigned int ip_rst_npu_crg_n            :  1;
        unsigned int ip_rst_gpu_crg_n            :  1;
        unsigned int ip_rst_cpu_crg_n            :  1;
        unsigned int ip_rst_xrdc_crg_n           :  1;
        unsigned int ip_rst_slcl_crg_n           :  1;
        unsigned int ip_rst_ddr_crg_n            :  1;
        unsigned int ip_rst_ddr_n                :  1;
        unsigned int ip_rst_ddr_cdb_slv_n        :  1;
        unsigned int ip_rst_media1_subchip_crg_n :  1;
        unsigned int ip_rst_npu_subchip_crg_n    :  1;
        unsigned int ip_rst_gpu_subchip_crg_n    :  1;
        unsigned int ip_rst_cpu_subchip_crg_n    :  1;
        unsigned int ip_rst_media2_subchip_n     :  1;
        unsigned int ip_rst_media1_subchip_n     :  1;
        unsigned int ip_rst_media2_subchip_crg_n :  1;
    } reg;
} peri_crg_rst10_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_bus_n            :  1;
        unsigned int ip_rst_xctrl_ddr_n          :  1;
        unsigned int ip_rst_xctrl_cpu_n          :  1;
        unsigned int reserved_0                  :  2;
        unsigned int ip_rst_media2_n             :  1;
        unsigned int ip_rst_media1_n             :  1;
        unsigned int ip_rst_npu_n                :  1;
        unsigned int ip_rst_gpu_n                :  1;
        unsigned int ip_rst_cpu_n                :  1;
        unsigned int ip_rst_xctrl_ddr_crg_n      :  1;
        unsigned int ip_rst_xctrl_cpu_crg_n      :  1;
        unsigned int ip_rst_satcom_crg_n         :  1;
        unsigned int ip_rst_satcom_n             :  1;
        unsigned int ip_rst_slcr_crg_n           :  1;
        unsigned int ip_rst_media2_crg_n         :  1;
        unsigned int ip_rst_media1_crg_n         :  1;
        unsigned int ip_rst_npu_crg_n            :  1;
        unsigned int ip_rst_gpu_crg_n            :  1;
        unsigned int ip_rst_cpu_crg_n            :  1;
        unsigned int ip_rst_xrdc_crg_n           :  1;
        unsigned int ip_rst_slcl_crg_n           :  1;
        unsigned int ip_rst_ddr_crg_n            :  1;
        unsigned int ip_rst_ddr_n                :  1;
        unsigned int ip_rst_ddr_cdb_slv_n        :  1;
        unsigned int ip_rst_media1_subchip_crg_n :  1;
        unsigned int ip_rst_npu_subchip_crg_n    :  1;
        unsigned int ip_rst_gpu_subchip_crg_n    :  1;
        unsigned int ip_rst_cpu_subchip_crg_n    :  1;
        unsigned int ip_rst_media2_subchip_n     :  1;
        unsigned int ip_rst_media1_subchip_n     :  1;
        unsigned int ip_rst_media2_subchip_crg_n :  1;
    } reg;
} peri_crg_rst10_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_cpu_bus_n            :  1;
        unsigned int ip_rst_xctrl_ddr_n          :  1;
        unsigned int ip_rst_xctrl_cpu_n          :  1;
        unsigned int reserved_0                  :  2;
        unsigned int ip_rst_media2_n             :  1;
        unsigned int ip_rst_media1_n             :  1;
        unsigned int ip_rst_npu_n                :  1;
        unsigned int ip_rst_gpu_n                :  1;
        unsigned int ip_rst_cpu_n                :  1;
        unsigned int ip_rst_xctrl_ddr_crg_n      :  1;
        unsigned int ip_rst_xctrl_cpu_crg_n      :  1;
        unsigned int ip_rst_satcom_crg_n         :  1;
        unsigned int ip_rst_satcom_n             :  1;
        unsigned int ip_rst_slcr_crg_n           :  1;
        unsigned int ip_rst_media2_crg_n         :  1;
        unsigned int ip_rst_media1_crg_n         :  1;
        unsigned int ip_rst_npu_crg_n            :  1;
        unsigned int ip_rst_gpu_crg_n            :  1;
        unsigned int ip_rst_cpu_crg_n            :  1;
        unsigned int ip_rst_xrdc_crg_n           :  1;
        unsigned int ip_rst_slcl_crg_n           :  1;
        unsigned int ip_rst_ddr_crg_n            :  1;
        unsigned int ip_rst_ddr_n                :  1;
        unsigned int ip_rst_ddr_cdb_slv_n        :  1;
        unsigned int ip_rst_media1_subchip_crg_n :  1;
        unsigned int ip_rst_npu_subchip_crg_n    :  1;
        unsigned int ip_rst_gpu_subchip_crg_n    :  1;
        unsigned int ip_rst_cpu_subchip_crg_n    :  1;
        unsigned int ip_rst_media2_subchip_n     :  1;
        unsigned int ip_rst_media1_subchip_n     :  1;
        unsigned int ip_rst_media2_subchip_crg_n :  1;
    } reg;
} peri_crg_rst10_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_mainbus_data_lppll       :  6;
        unsigned int div_clk_mainbus_data_gpll        :  6;
        unsigned int sc_gt_clk_mainbus_data_lppll_div :  1;
        unsigned int sc_gt_clk_mainbus_data_gpll_div  :  1;
        unsigned int reserved_0                       :  2;
        unsigned int _bm_                             : 16;
    } reg;
} peri_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_sysbus_data_lppll       :  6;
        unsigned int div_clk_xrcc_trng_div8          :  6;
        unsigned int sc_gt_clk_sysbus_data_lppll_div :  1;
        unsigned int sc_gt_clk_xrcc_trng_div8        :  1;
        unsigned int reserved_0                      :  2;
        unsigned int _bm_                            : 16;
    } reg;
} peri_crg_clkdiv6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_sysbus_data_gpll       :  6;
        unsigned int div_clk_cfgbus_gpll            :  6;
        unsigned int sc_gt_clk_sysbus_data_gpll_div :  1;
        unsigned int sc_gt_clk_cfgbus_gpll          :  1;
        unsigned int reserved_0                     :  2;
        unsigned int _bm_                           : 16;
    } reg;
} peri_crg_clkdiv7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  6;
        unsigned int div_clk_cfgbus_lppll   :  6;
        unsigned int reserved_1             :  1;
        unsigned int sc_gt_clk_cfgbus_lppll :  1;
        unsigned int reserved_2             :  2;
        unsigned int _bm_                   : 16;
    } reg;
} peri_crg_clkdiv8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_uha_ref    :  6;
        unsigned int div_clk_sysmem_div :  6;
        unsigned int reserved_0         :  1;
        unsigned int sc_gt_clk_uha_ref  :  1;
        unsigned int reserved_1         :  2;
        unsigned int _bm_               : 16;
    } reg;
} peri_crg_clkdiv16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_debug_apb   :  6;
        unsigned int div_clk_scandump    :  6;
        unsigned int sc_gt_clk_debug_apb :  1;
        unsigned int reserved_0          :  3;
        unsigned int _bm_                : 16;
    } reg;
} peri_crg_clkdiv17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_clkdiv18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_debug_trace   :  6;
        unsigned int div_clk_xctrl_ddr     :  6;
        unsigned int sc_gt_clk_debug_trace :  1;
        unsigned int sc_gt_clk_xctrl_ddr   :  1;
        unsigned int reserved_0            :  2;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_clkdiv19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_xctrl_cpu   :  6;
        unsigned int reserved_0          :  6;
        unsigned int sc_gt_clk_xctrl_cpu :  1;
        unsigned int reserved_1          :  3;
        unsigned int _bm_                : 16;
    } reg;
} peri_crg_clkdiv20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss2_gpll        :  6;
        unsigned int div_clk_hss2_lppll       :  6;
        unsigned int sc_gt_clk_hss2_gpll_div  :  1;
        unsigned int sc_gt_clk_hss2_lppll_div :  1;
        unsigned int reserved_0               :  2;
        unsigned int _bm_                     : 16;
    } reg;
} peri_crg_clkdiv22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_cpu_bus   :  6;
        unsigned int reserved_0        :  6;
        unsigned int sc_gt_clk_cpu_bus :  1;
        unsigned int reserved_1        :  3;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_clkdiv27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           :  2;
        unsigned int sel_clk_mainbus_data :  2;
        unsigned int reserved_1           :  2;
        unsigned int sel_clk_sysbus_data  :  2;
        unsigned int reserved_2           :  1;
        unsigned int sel_clk_uha_ref      :  1;
        unsigned int sel_clk_cfgbus       :  2;
        unsigned int sel_clk_peri_timer4  :  1;
        unsigned int sel_clk_peri_timer5  :  1;
        unsigned int sel_clk_peri_timer6  :  1;
        unsigned int sel_clk_peri_timer7  :  1;
        unsigned int _bm_                 : 16;
    } reg;
} peri_crg_clkdiv29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                :  1;
        unsigned int sel_clk_ip_sw             :  2;
        unsigned int sel_clk_uart4             :  1;
        unsigned int sel_clk_qspi9             :  2;
        unsigned int sel_clk_mainbus_data_gpll :  4;
        unsigned int reserved_1                :  2;
        unsigned int sel_clk_sysbus_data_gpll  :  4;
        unsigned int _bm_                      : 16;
    } reg;
} peri_crg_clkdiv30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0          :  2;
        unsigned int sel_clk_debug_apb   :  2;
        unsigned int reserved_1          :  2;
        unsigned int sel_clk_debug_trace :  2;
        unsigned int sel_clk_xctrl_ddr   :  2;
        unsigned int sel_clk_xctrl_cpu   :  2;
        unsigned int sel_pclk_crg_peri   :  2;
        unsigned int sel_clk_cpu_bus     :  2;
        unsigned int _bm_                : 16;
    } reg;
} peri_crg_clkdiv31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  2;
        unsigned int sel_clk_hss2       :  2;
        unsigned int reserved_1         :  1;
        unsigned int sel_clk_hss2_sdio  :  1;
        unsigned int sel_clk_ddr_dficlk :  4;
        unsigned int reserved_2         :  6;
        unsigned int _bm_               : 16;
    } reg;
} peri_crg_clkdiv32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_sctrl_clk_mainbus_data_bypass :  1;
        unsigned int sel_sctrl_clk_sysbus_data_bypass  :  1;
        unsigned int reserved_0                        :  1;
        unsigned int sel_sctrl_clk_csi_sys_bypass      :  1;
        unsigned int reserved_1                        :  1;
        unsigned int sel_sctrl_clk_xctrl_ddr_bypass    :  1;
        unsigned int sel_sctrl_clk_xctrl_cpu_bypass    :  1;
        unsigned int sel_sctrl_pclk_crg_peri_bypass    :  1;
        unsigned int reserved_2                        :  1;
        unsigned int sel_sctrl_clk_hss2_bypass         :  1;
        unsigned int sel_sctrl_clk_cpu_bus_bypass      :  1;
        unsigned int reserved_3                        :  1;
        unsigned int sel_sctrl_clk_cfgbus_bypass       :  1;
        unsigned int reserved_4                        : 19;
    } reg;
} peri_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_sctrl_clk_mainbus_data_lppll_div_bypass :  1;
        unsigned int autogt_sctrl_clk_sysbus_data_lppll_div_bypass  :  1;
        unsigned int autogt_sctrl_clk_cfgbus_lppll_div_bypass       :  1;
        unsigned int autogt_sctrl_clk_lppll_peri_bypass             :  1;
        unsigned int autogt_sctrl_clk_lppll_cpu_bypass              :  1;
        unsigned int autogt_sctrl_clk_lppll_peri_cfgbus_bypass      :  1;
        unsigned int autogt_sctrl_clk_hss2_lppll_div_bypass         :  1;
        unsigned int autogt_sctrl_clk_gpll_lpis_bypass              :  1;
        unsigned int autogt_sctrl_clk_gpll_peri_bypass              :  1;
        unsigned int autogt_sctrl_clk_ddr_dficlk_bypass             :  1;
        unsigned int autogt_sctrl_pclk_crg_peri_lppll_div_bypass    :  1;
        unsigned int hw_ddr_dficlk_gpll_div_en_bypass               :  1;
        unsigned int reserved_0                                     : 20;
    } reg;
} peri_crg_perictrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_i3c0_bypass               :  1;
        unsigned int clkrst_flag_i3c1_bypass               :  1;
        unsigned int clkrst_flag_i3c2_bypass               :  1;
        unsigned int clkrst_flag_i3c3_bypass               :  1;
        unsigned int clkrst_flag_i3c4_bypass               :  1;
        unsigned int clkrst_flag_spi0_bypass               :  1;
        unsigned int clkrst_flag_spi1_dma_bypass           :  1;
        unsigned int clkrst_flag_spi2_bypass               :  1;
        unsigned int clkrst_flag_spi3_bypass               :  1;
        unsigned int clkrst_flag_spi4_bypass               :  1;
        unsigned int clkrst_flag_spi5_bypass               :  1;
        unsigned int clkrst_flag_spi6_bypass               :  1;
        unsigned int clkrst_flag_spi7_bypass               :  1;
        unsigned int clkrst_flag_spi8_bypass               :  1;
        unsigned int clkrst_flag_qspi9_bypass              :  1;
        unsigned int clkrst_flag_gpio_grp0_ns_bypass       :  1;
        unsigned int clkrst_flag_gpio_grp1_ns_bypass       :  1;
        unsigned int clkrst_flag_gpio_grp2_s_bypass        :  1;
        unsigned int clkrst_flag_gpio_perir_bypass         :  1;
        unsigned int clkrst_flag_iocm_perir_bypass         :  1;
        unsigned int clkrst_flag_gpio_perir_mask_ns_bypass :  1;
        unsigned int clkrst_flag_gpio_perir_mask_s_bypass  :  1;
        unsigned int reserved_0                            : 10;
    } reg;
} peri_crg_perictrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_pctrl_bypass             :  1;
        unsigned int clkrst_flag_peri_ipc3_ns_bypass      :  1;
        unsigned int clkrst_flag_peri_ipc2_ns_bypass      :  1;
        unsigned int clkrst_flag_peri_ipc1_ns_bypass      :  1;
        unsigned int clkrst_flag_peri_ipc0_s_bypass       :  1;
        unsigned int clkrst_flag_peri_wdt3_bypass         :  1;
        unsigned int clkrst_flag_peri_wdt2_bypass         :  1;
        unsigned int clkrst_flag_peri_wdt1_bypass         :  1;
        unsigned int clkrst_flag_peri_wdt0_bypass         :  1;
        unsigned int clkrst_flag_peri_timer_s_bypass      :  1;
        unsigned int clkrst_flag_peri_timer_ns_bypass     :  1;
        unsigned int clkrst_flag_peri_spinlock_bypass     :  1;
        unsigned int clkrst_flag_dbg_dma_bypass           :  1;
        unsigned int clkrst_flag_dbg_xrdc_bypass          :  1;
        unsigned int clkrst_flag_scecomm_bypass           :  1;
        unsigned int clkrst_flag_scesec_bypass            :  1;
        unsigned int clkrst_flag_trng_bypass              :  1;
        unsigned int clkrst_flag_wrapkm_bypass            :  1;
        unsigned int clkrst_flag_xrcp_bypass              :  1;
        unsigned int clkrst_flag_perf_ctrl_bypass         :  1;
        unsigned int clkrst_flag_peri_dcc_bypass          :  1;
        unsigned int clkrst_flag_xrcp_tpc_bypass          :  1;
        unsigned int clkrst_flag_dma1_tpc_bypass          :  1;
        unsigned int clkrst_flag_dma0_tpc_bypass          :  1;
        unsigned int clkrst_flag_dma1_bypass              :  1;
        unsigned int clkrst_flag_dma0_bypass              :  1;
        unsigned int clkrst_flag_lpis2peri_pctrl_bypass   :  1;
        unsigned int clkrst_flag_tcu_core_bypass          :  1;
        unsigned int clkrst_flag_smmu_sc_bypass           :  1;
        unsigned int clkrst_flag_peri_sysdata_bist_bypass :  1;
        unsigned int clkrst_flag_peri_syscub_bist_bypass  :  1;
        unsigned int reserved_0                           :  1;
    } reg;
} peri_crg_perictrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                :  1;
        unsigned int clkrst_flag_pwm1_bypass   :  1;
        unsigned int clkrst_flag_pwm0_bypass   :  1;
        unsigned int clkrst_flag_uart15_bypass :  1;
        unsigned int clkrst_flag_uart7_bypass  :  1;
        unsigned int clkrst_flag_uart6_bypass  :  1;
        unsigned int clkrst_flag_uart5_bypass  :  1;
        unsigned int clkrst_flag_uart4_bypass  :  1;
        unsigned int clkrst_flag_uart3_bypass  :  1;
        unsigned int clkrst_flag_uart2_bypass  :  1;
        unsigned int clkrst_flag_uart1_bypass  :  1;
        unsigned int clkrst_flag_uart0_bypass  :  1;
        unsigned int clkrst_flag_i2c19_bypass  :  1;
        unsigned int clkrst_flag_i2c18_bypass  :  1;
        unsigned int clkrst_flag_i2c17_bypass  :  1;
        unsigned int clkrst_flag_i2c16_bypass  :  1;
        unsigned int clkrst_flag_i2c15_bypass  :  1;
        unsigned int clkrst_flag_i2c14_bypass  :  1;
        unsigned int clkrst_flag_i2c13_bypass  :  1;
        unsigned int clkrst_flag_i2c12_bypass  :  1;
        unsigned int clkrst_flag_i2c11_bypass  :  1;
        unsigned int clkrst_flag_i2c10_bypass  :  1;
        unsigned int clkrst_flag_i2c9_bypass   :  1;
        unsigned int clkrst_flag_i2c8_bypass   :  1;
        unsigned int clkrst_flag_i2c7_bypass   :  1;
        unsigned int clkrst_flag_i2c6_bypass   :  1;
        unsigned int clkrst_flag_i2c5_bypass   :  1;
        unsigned int clkrst_flag_i2c4_bypass   :  1;
        unsigned int clkrst_flag_i2c3_bypass   :  1;
        unsigned int clkrst_flag_i2c2_bypass   :  1;
        unsigned int clkrst_flag_i2c1_bypass   :  1;
        unsigned int clkrst_flag_i2c0_bypass   :  1;
    } reg;
} peri_crg_perictrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_satellite_dbg_dap_bypass       :  1;
        unsigned int clkrst_flag_ddrd_dbg_bypass                :  1;
        unsigned int clkrst_flag_ddrc_dbg_bypass                :  1;
        unsigned int clkrst_flag_ddrb_dbg_bypass                :  1;
        unsigned int clkrst_flag_ddra_dbg_bypass                :  1;
        unsigned int clkrst_flag_acpu_dbg_bypass                :  1;
        unsigned int clkrst_flag_npu_dbg_bypass                 :  1;
        unsigned int clkrst_flag_npu_dbg_dap_bypass             :  1;
        unsigned int clkrst_flag_mm2_dbg_bypass                 :  1;
        unsigned int clkrst_flag_mm2_dbg_dap_bypass             :  1;
        unsigned int clkrst_flag_mm1_dbg_bypass                 :  1;
        unsigned int clkrst_flag_dsi_dbg_bypass                 :  1;
        unsigned int clkrst_flag_csi_dbg_bypass                 :  1;
        unsigned int clkrst_flag_hss2_dbg_bypass                :  1;
        unsigned int clkrst_flag_hss1_dbg_bypass                :  1;
        unsigned int clkrst_flag_gpu_dbg_bypass                 :  1;
        unsigned int clkrst_flag_gpu_dbg_dap_bypass             :  1;
        unsigned int clkrst_flag_xrse_dbg_dap_bypass            :  1;
        unsigned int clkrst_flag_xrse_dbg_bypass                :  1;
        unsigned int clkrst_flag_i2s17_bypass                   :  1;
        unsigned int clkrst_flag_i2s16_bypass                   :  1;
        unsigned int clkrst_flag_csi_iocp_wrap_bypass           :  1;
        unsigned int clkrst_flag_perir_iopadwrap_bypass         :  1;
        unsigned int clkrst_flag_peril_iopadwrap_bypass         :  1;
        unsigned int clkrst_flag_acpu_dbg_dap_bypass            :  1;
        unsigned int clkrst_flag_xctrlddr_dbg_dap_bypass        :  1;
        unsigned int clkrst_flag_npu_subsys_apb_dap_bypass      :  1;
        unsigned int clkrst_flag_npu_subchip_aa_cfg_bypass      :  1;
        unsigned int clkrst_flag_npu_subchip_ctrl_lpctrl_bypass :  1;
        unsigned int clkrst_flag_npu_subchip_apb_dap_bypass     :  1;
        unsigned int reserved_0                                 :  2;
    } reg;
} peri_crg_perictrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  2;
        unsigned int sel_clk_peri2npu_func1 :  4;
        unsigned int sel_clk_peri2npu_func2 :  4;
        unsigned int reserved_1             :  6;
        unsigned int _bm_                   : 16;
    } reg;
} peri_crg_clkdiv36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss2_sdio_gpll    :  6;
        unsigned int div_clk_hss2_sdio_ppll1   :  6;
        unsigned int sc_gt_clk_hss2_sdio_gpll  :  1;
        unsigned int sc_gt_clk_hss2_sdio_ppll1 :  1;
        unsigned int reserved_0                :  2;
        unsigned int _bm_                      : 16;
    } reg;
} peri_crg_clkdiv33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_pclk_crg_peri_lppll   :  6;
        unsigned int div_pclk_crg_peri_gpll    :  6;
        unsigned int sc_gt_pclk_crg_peri_lppll :  1;
        unsigned int sc_gt_pclk_crg_peri_gpll  :  1;
        unsigned int reserved_0                :  2;
        unsigned int _bm_                      : 16;
    } reg;
} peri_crg_clkdiv34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_peri2npu_func2   :  6;
        unsigned int div_clk_peri2npu_func1   :  6;
        unsigned int sc_gt_clk_peri2npu_func2 :  1;
        unsigned int sc_gt_clk_peri2npu_func1 :  1;
        unsigned int reserved_0               :  2;
        unsigned int _bm_                     : 16;
    } reg;
} peri_crg_clkdiv35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_fsm_bypass      :  1;
        unsigned int gpll_lock_timeout    :  9;
        unsigned int gpll_retry_times_cfg :  3;
        unsigned int gpll_fsm_en          :  1;
        unsigned int gpll_cfg_rsv0        : 18;
    } reg;
} peri_crg_gpll_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_press_test_en    :  1;
        unsigned int gpll_press_test_times : 24;
        unsigned int gpll_cfg_rsv1         :  7;
    } reg;
} peri_crg_gpll_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_err_boot_cnt   : 24;
        unsigned int gpll_press_test_end :  1;
        unsigned int reserved_0          :  7;
    } reg;
} peri_crg_gpll_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_hw_vote_mask  :  8;
        unsigned int gpll_sft_vote_mask :  8;
        unsigned int gpll_cfg_rsv2      : 16;
    } reg;
} peri_crg_gpll_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_vote_bypass :  8;
        unsigned int reserved_0       :  8;
        unsigned int _bm_             : 16;
    } reg;
} peri_crg_gpll_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_vote_gt :  8;
        unsigned int reserved_0   :  8;
        unsigned int _bm_         : 16;
    } reg;
} peri_crg_gpll_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_ssmod_en   :  1;
        unsigned int gpll_divval     :  6;
        unsigned int gpll_spread     :  5;
        unsigned int gpll_downspread :  1;
        unsigned int gpll_cfg_rsv3   : 19;
    } reg;
} peri_crg_gpll_ssmod_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_en        :  1;
        unsigned int gpll_bypass    :  1;
        unsigned int gpll_refdiv    :  6;
        unsigned int gpll_fbdiv     : 12;
        unsigned int gpll_postdiv1  :  3;
        unsigned int gpll_postdiv2  :  3;
        unsigned int gpll_cfg_valid :  1;
        unsigned int gpll_gt        :  1;
        unsigned int gpll_cfg_rsv4  :  4;
    } reg;
} peri_crg_gpll_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_frac     : 24;
        unsigned int gpll_dsmen    :  1;
        unsigned int gpll_dacen    :  1;
        unsigned int gpll_cfg_rsv5 :  6;
    } reg;
} peri_crg_gpll_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_offsetcalbyp  :  1;
        unsigned int gpll_offsetcalcnt  :  3;
        unsigned int gpll_offsetcalen   :  1;
        unsigned int gpll_offsetcalin   : 12;
        unsigned int gpll_offsetcalrstn :  1;
        unsigned int gpll_offsetfastcal :  1;
        unsigned int gpll_cfg_rsv6      : 13;
    } reg;
} peri_crg_gpll_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpll_en_state        :  1;
        unsigned int gpll_offsetcalout    : 12;
        unsigned int gpll_offsetcallock   :  1;
        unsigned int gpll_offsetcalovf    :  1;
        unsigned int gpll_fsm_cur_state   :  4;
        unsigned int gpll_retry_times_cnt :  3;
        unsigned int st_clk_gpll          :  1;
        unsigned int reserved_0           :  9;
    } reg;
} peri_crg_gpll_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_fsm_bypass      :  1;
        unsigned int ppll0_lock_timeout    :  9;
        unsigned int ppll0_retry_times_cfg :  3;
        unsigned int ppll0_fsm_en          :  1;
        unsigned int ppll0_cfg_rsv0        : 18;
    } reg;
} peri_crg_ppll0_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_press_test_en    :  1;
        unsigned int ppll0_press_test_times : 24;
        unsigned int ppll0_cfg_rsv1         :  7;
    } reg;
} peri_crg_ppll0_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_err_boot_cnt   : 24;
        unsigned int ppll0_press_test_end :  1;
        unsigned int reserved_0           :  7;
    } reg;
} peri_crg_ppll0_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_vote_bypass :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ppll0_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_vote_gt :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll0_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_en        :  1;
        unsigned int ppll0_bypass    :  1;
        unsigned int ppll0_refdiv    :  6;
        unsigned int ppll0_fbdiv     : 12;
        unsigned int ppll0_postdiv1  :  3;
        unsigned int ppll0_postdiv2  :  3;
        unsigned int ppll0_cfg_valid :  1;
        unsigned int ppll0_gt        :  1;
        unsigned int ppll0_cfg_rsv4  :  4;
    } reg;
} peri_crg_ppll0_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_ctrl1_rsv : 32;
    } reg;
} peri_crg_ppll0_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll0_en_state        :  1;
        unsigned int reserved_0            : 14;
        unsigned int ppll0_fsm_cur_state   :  4;
        unsigned int ppll0_retry_times_cnt :  3;
        unsigned int st_clk_ppll0          :  1;
        unsigned int reserved_1            :  9;
    } reg;
} peri_crg_ppll0_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_fsm_bypass      :  1;
        unsigned int ppll1_lock_timeout    :  9;
        unsigned int ppll1_retry_times_cfg :  3;
        unsigned int ppll1_fsm_en          :  1;
        unsigned int ppll1_cfg_rsv0        : 18;
    } reg;
} peri_crg_ppll1_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_press_test_en    :  1;
        unsigned int ppll1_press_test_times : 24;
        unsigned int ppll1_cfg_rsv1         :  7;
    } reg;
} peri_crg_ppll1_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_err_boot_cnt   : 24;
        unsigned int ppll1_press_test_end :  1;
        unsigned int reserved_0           :  7;
    } reg;
} peri_crg_ppll1_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_vote_bypass :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ppll1_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_vote_gt :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll1_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_en        :  1;
        unsigned int ppll1_bypass    :  1;
        unsigned int ppll1_refdiv    :  6;
        unsigned int ppll1_fbdiv     : 12;
        unsigned int ppll1_postdiv1  :  3;
        unsigned int ppll1_postdiv2  :  3;
        unsigned int ppll1_cfg_valid :  1;
        unsigned int ppll1_gt        :  1;
        unsigned int ppll1_cfg_rsv4  :  4;
    } reg;
} peri_crg_ppll1_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_ctrl1_rsv : 32;
    } reg;
} peri_crg_ppll1_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll1_en_state        :  1;
        unsigned int reserved_0            : 14;
        unsigned int ppll1_fsm_cur_state   :  4;
        unsigned int ppll1_retry_times_cnt :  3;
        unsigned int st_clk_ppll1          :  1;
        unsigned int reserved_1            :  9;
    } reg;
} peri_crg_ppll1_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_fsm_bypass      :  1;
        unsigned int ppll2_lock_timeout    :  9;
        unsigned int ppll2_retry_times_cfg :  3;
        unsigned int ppll2_fsm_en          :  1;
        unsigned int ppll2_cfg_rsv0        : 18;
    } reg;
} peri_crg_ppll2_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_press_test_en    :  1;
        unsigned int ppll2_press_test_times : 24;
        unsigned int ppll2_cfg_rsv1         :  7;
    } reg;
} peri_crg_ppll2_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_err_boot_cnt   : 24;
        unsigned int ppll2_press_test_end :  1;
        unsigned int reserved_0           :  7;
    } reg;
} peri_crg_ppll2_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_vote_bypass :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ppll2_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_vote_gt :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll2_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_en        :  1;
        unsigned int ppll2_bypass    :  1;
        unsigned int ppll2_refdiv    :  6;
        unsigned int ppll2_fbdiv     : 12;
        unsigned int ppll2_postdiv1  :  3;
        unsigned int ppll2_postdiv2  :  3;
        unsigned int ppll2_cfg_valid :  1;
        unsigned int ppll2_gt        :  1;
        unsigned int ppll2_cfg_rsv4  :  4;
    } reg;
} peri_crg_ppll2_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_ctrl1_rsv : 32;
    } reg;
} peri_crg_ppll2_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll2_en_state        :  1;
        unsigned int reserved_0            : 14;
        unsigned int ppll2_fsm_cur_state   :  4;
        unsigned int ppll2_retry_times_cnt :  3;
        unsigned int st_clk_ppll2          :  1;
        unsigned int reserved_1            :  9;
    } reg;
} peri_crg_ppll2_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_fsm_bypass      :  1;
        unsigned int ppll3_lock_timeout    :  9;
        unsigned int ppll3_retry_times_cfg :  3;
        unsigned int ppll3_fsm_en          :  1;
        unsigned int ppll3_cfg_rsv0        : 18;
    } reg;
} peri_crg_ppll3_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_press_test_en    :  1;
        unsigned int ppll3_press_test_times : 24;
        unsigned int ppll3_cfg_rsv1         :  7;
    } reg;
} peri_crg_ppll3_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_err_boot_cnt   : 24;
        unsigned int ppll3_press_test_end :  1;
        unsigned int reserved_0           :  7;
    } reg;
} peri_crg_ppll3_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_vote_bypass :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ppll3_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_vote_gt :  8;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} peri_crg_ppll3_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_en        :  1;
        unsigned int ppll3_bypass    :  1;
        unsigned int ppll3_refdiv    :  6;
        unsigned int ppll3_fbdiv     : 12;
        unsigned int ppll3_postdiv1  :  3;
        unsigned int ppll3_postdiv2  :  3;
        unsigned int ppll3_cfg_valid :  1;
        unsigned int ppll3_gt        :  1;
        unsigned int ppll3_cfg_rsv4  :  4;
    } reg;
} peri_crg_ppll3_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_ctrl1_rsv : 32;
    } reg;
} peri_crg_ppll3_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppll3_en_state        :  1;
        unsigned int reserved_0            : 14;
        unsigned int ppll3_fsm_cur_state   :  4;
        unsigned int ppll3_retry_times_cnt :  3;
        unsigned int st_clk_ppll3          :  1;
        unsigned int reserved_1            :  9;
    } reg;
} peri_crg_ppll3_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_fsm_bypass      :  1;
        unsigned int ddr_ppll0_lock_timeout    :  9;
        unsigned int ddr_ppll0_retry_times_cfg :  3;
        unsigned int ddr_ppll0_fsm_en          :  1;
        unsigned int ddr_ppll0_cfg_rsv0        : 18;
    } reg;
} peri_crg_ddr_ppll0_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_press_test_en    :  1;
        unsigned int ddr_ppll0_press_test_times : 24;
        unsigned int ddr_ppll0_cfg_rsv1         :  7;
    } reg;
} peri_crg_ddr_ppll0_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_err_boot_cnt   : 24;
        unsigned int ddr_ppll0_press_test_end :  1;
        unsigned int reserved_0               :  7;
    } reg;
} peri_crg_ddr_ppll0_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_hw_vote_mask  :  8;
        unsigned int ddr_ppll0_sft_vote_mask :  8;
        unsigned int ddr_ppll0_cfg_rsv2      : 16;
    } reg;
} peri_crg_ddr_ppll0_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_vote_bypass :  8;
        unsigned int reserved_0            :  8;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_ddr_ppll0_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_vote_gt :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ddr_ppll0_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_ssmod_en   :  1;
        unsigned int ddr_ppll0_divval     :  6;
        unsigned int ddr_ppll0_spread     :  5;
        unsigned int ddr_ppll0_downspread :  1;
        unsigned int ddr_ppll0_cfg_rsv3   : 19;
    } reg;
} peri_crg_ddr_ppll0_ssmod_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_en        :  1;
        unsigned int ddr_ppll0_bypass    :  1;
        unsigned int ddr_ppll0_refdiv    :  6;
        unsigned int ddr_ppll0_fbdiv     : 12;
        unsigned int ddr_ppll0_postdiv1  :  3;
        unsigned int ddr_ppll0_postdiv2  :  3;
        unsigned int ddr_ppll0_cfg_valid :  1;
        unsigned int ddr_ppll0_gt        :  1;
        unsigned int ddr_ppll0_cfg_rsv4  :  4;
    } reg;
} peri_crg_ddr_ppll0_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_frac     : 24;
        unsigned int ddr_ppll0_dsmen    :  1;
        unsigned int ddr_ppll0_dacen    :  1;
        unsigned int ddr_ppll0_cfg_rsv5 :  6;
    } reg;
} peri_crg_ddr_ppll0_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_offsetcalbyp  :  1;
        unsigned int ddr_ppll0_offsetcalcnt  :  3;
        unsigned int ddr_ppll0_offsetcalen   :  1;
        unsigned int ddr_ppll0_offsetcalin   : 12;
        unsigned int ddr_ppll0_offsetcalrstn :  1;
        unsigned int ddr_ppll0_offsetfastcal :  1;
        unsigned int ddr_ppll0_cfg_rsv6      : 13;
    } reg;
} peri_crg_ddr_ppll0_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll0_en_state        :  1;
        unsigned int ddr_ppll0_offsetcalout    : 12;
        unsigned int ddr_ppll0_offsetcallock   :  1;
        unsigned int ddr_ppll0_offsetcalovf    :  1;
        unsigned int ddr_ppll0_fsm_cur_state   :  4;
        unsigned int ddr_ppll0_retry_times_cnt :  3;
        unsigned int st_clk_ddr_ppll0          :  1;
        unsigned int reserved_0                :  9;
    } reg;
} peri_crg_ddr_ppll0_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_fsm_bypass      :  1;
        unsigned int ddr_ppll1_lock_timeout    :  9;
        unsigned int ddr_ppll1_retry_times_cfg :  3;
        unsigned int ddr_ppll1_fsm_en          :  1;
        unsigned int ddr_ppll1_cfg_rsv0        : 18;
    } reg;
} peri_crg_ddr_ppll1_vote_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_press_test_en    :  1;
        unsigned int ddr_ppll1_press_test_times : 24;
        unsigned int ddr_ppll1_cfg_rsv1         :  7;
    } reg;
} peri_crg_ddr_ppll1_press_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_err_boot_cnt   : 24;
        unsigned int ddr_ppll1_press_test_end :  1;
        unsigned int reserved_0               :  7;
    } reg;
} peri_crg_ddr_ppll1_err_boot_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_hw_vote_mask  :  8;
        unsigned int ddr_ppll1_sft_vote_mask :  8;
        unsigned int ddr_ppll1_cfg_rsv2      : 16;
    } reg;
} peri_crg_ddr_ppll1_vote_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_vote_bypass :  8;
        unsigned int reserved_0            :  8;
        unsigned int _bm_                  : 16;
    } reg;
} peri_crg_ddr_ppll1_vote_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_vote_gt :  8;
        unsigned int reserved_0        :  8;
        unsigned int _bm_              : 16;
    } reg;
} peri_crg_ddr_ppll1_vote_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_ssmod_en   :  1;
        unsigned int ddr_ppll1_divval     :  6;
        unsigned int ddr_ppll1_spread     :  5;
        unsigned int ddr_ppll1_downspread :  1;
        unsigned int ddr_ppll1_cfg_rsv3   : 19;
    } reg;
} peri_crg_ddr_ppll1_ssmod_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_en        :  1;
        unsigned int ddr_ppll1_bypass    :  1;
        unsigned int ddr_ppll1_refdiv    :  6;
        unsigned int ddr_ppll1_fbdiv     : 12;
        unsigned int ddr_ppll1_postdiv1  :  3;
        unsigned int ddr_ppll1_postdiv2  :  3;
        unsigned int ddr_ppll1_cfg_valid :  1;
        unsigned int ddr_ppll1_gt        :  1;
        unsigned int ddr_ppll1_cfg_rsv4  :  4;
    } reg;
} peri_crg_ddr_ppll1_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_frac     : 24;
        unsigned int ddr_ppll1_dsmen    :  1;
        unsigned int ddr_ppll1_dacen    :  1;
        unsigned int ddr_ppll1_cfg_rsv5 :  6;
    } reg;
} peri_crg_ddr_ppll1_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_offsetcalbyp  :  1;
        unsigned int ddr_ppll1_offsetcalcnt  :  3;
        unsigned int ddr_ppll1_offsetcalen   :  1;
        unsigned int ddr_ppll1_offsetcalin   : 12;
        unsigned int ddr_ppll1_offsetcalrstn :  1;
        unsigned int ddr_ppll1_offsetfastcal :  1;
        unsigned int ddr_ppll1_cfg_rsv6      : 13;
    } reg;
} peri_crg_ddr_ppll1_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ppll1_en_state        :  1;
        unsigned int ddr_ppll1_offsetcalout    : 12;
        unsigned int ddr_ppll1_offsetcallock   :  1;
        unsigned int ddr_ppll1_offsetcalovf    :  1;
        unsigned int ddr_ppll1_fsm_cur_state   :  4;
        unsigned int ddr_ppll1_retry_times_cnt :  3;
        unsigned int st_clk_ddr_ppll1          :  1;
        unsigned int reserved_0                :  9;
    } reg;
} peri_crg_ddr_ppll1_debug_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_sysbus     : 10;
        unsigned int debounce_out_sysbus    : 10;
        unsigned int debounce_bypass_sysbus :  1;
        unsigned int reserved_0             : 10;
        unsigned int autofs_en_sysbus       :  1;
    } reg;
} peri_crg_autofsctrl4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_sysbus_data_gpll  :  6;
        unsigned int div_auto_clk_sysbus_data_lppll :  6;
        unsigned int reserved_0                     : 20;
    } reg;
} peri_crg_autofsctrl5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_cfgbus     : 10;
        unsigned int debounce_out_cfgbus    : 10;
        unsigned int debounce_bypass_cfgbus :  1;
        unsigned int reserved_0             : 10;
        unsigned int autofs_en_cfgbus       :  1;
    } reg;
} peri_crg_autofsctrl8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_cfgbus_gpll  :  6;
        unsigned int div_auto_clk_cfgbus_lppll :  6;
        unsigned int reserved_0                : 20;
    } reg;
} peri_crg_autofsctrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_xctrl_cpu     : 10;
        unsigned int debounce_out_xctrl_cpu    : 10;
        unsigned int debounce_bypass_xctrl_cpu :  1;
        unsigned int div_auto_clk_xctrl_cpu    :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_xctrl_cpu       :  1;
    } reg;
} peri_crg_autofsctrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_xctrl_ddr     : 10;
        unsigned int debounce_out_xctrl_ddr    : 10;
        unsigned int debounce_bypass_xctrl_ddr :  1;
        unsigned int div_auto_clk_xctrl_ddr    :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_xctrl_ddr       :  1;
    } reg;
} peri_crg_autofsctrl13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_time_mainbus     : 10;
        unsigned int debounce_out_time_mainbus    : 10;
        unsigned int debounce_bypass_mainbus      :  1;
        unsigned int reserved_0                   :  9;
        unsigned int autofs_en_mainbus            :  1;
        unsigned int autogt_bypass_mainbus_lpctrl :  1;
    } reg;
} peri_crg_autofsctrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_auto_clk_mainbus_gpll  :  6;
        unsigned int div_auto_clk_mainbus_lppll :  6;
        unsigned int reserved_0                 : 20;
    } reg;
} peri_crg_autofsctrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_time_dficlk_off                    : 10;
        unsigned int debounce_out_time_dficlk_off                   : 10;
        unsigned int debounce_bypass_dficlk_off                     :  1;
        unsigned int mainbus_ctrl_dficlk_bypass                     :  1;
        unsigned int autogt_clk_ddr_dficlk_bypass                   :  1;
        unsigned int reserved_0                                     :  1;
        unsigned int broadcast_noc_port_no_pending_trans_ddr_bypass :  4;
        unsigned int reserved_1                                     :  4;
    } reg;
} peri_crg_perictrl9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autogt_clk_ddr_dficlk_vote_bypass : 16;
        unsigned int _bm_                              : 16;
    } reg;
} peri_crg_perictrl10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmpu_aclk_en_uha0 :  1;
        unsigned int pmpu_aclk_en_uha1 :  1;
        unsigned int pmpu_aclk_en_uha2 :  1;
        unsigned int pmpu_aclk_en_uha3 :  1;
        unsigned int reserved_0        : 28;
    } reg;
} peri_crg_clkgt18_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmpu_aclk_en_uha0 :  1;
        unsigned int pmpu_aclk_en_uha1 :  1;
        unsigned int pmpu_aclk_en_uha2 :  1;
        unsigned int pmpu_aclk_en_uha3 :  1;
        unsigned int reserved_0        : 28;
    } reg;
} peri_crg_clkgt18_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmpu_aclk_en_uha0 :  1;
        unsigned int pmpu_aclk_en_uha1 :  1;
        unsigned int pmpu_aclk_en_uha2 :  1;
        unsigned int pmpu_aclk_en_uha3 :  1;
        unsigned int reserved_0        : 28;
    } reg;
} peri_crg_clkgt18_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmpu_aclk_gt_st_uha0 :  1;
        unsigned int pmpu_aclk_gt_st_uha1 :  1;
        unsigned int pmpu_aclk_gt_st_uha2 :  1;
        unsigned int pmpu_aclk_gt_st_uha3 :  1;
        unsigned int reserved_0           : 28;
    } reg;
} peri_crg_clkst18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_noc_tgt_no_pending_trans_sysbus_bypass       :  3;
        unsigned int lpis_noc_ini_no_pending_trans_sysbus_bypass       :  2;
        unsigned int hss1_noc_port_no_pending_trans_sysbus_bypass_7to2 :  6;
        unsigned int reserved_0                                        :  1;
        unsigned int sys1_noc_port_no_pending_trans_sysbus_bypass      :  8;
        unsigned int sysdata_noc_tgt_no_pending_trans_sysbus_bypass    :  3;
        unsigned int broadcast_noc_port_no_pending_trans_sysbus_bypass :  9;
    } reg;
} peri_crg_perictrl11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_noc_port_no_pending_trans_cfg_bypass : 32;
    } reg;
} peri_crg_perictrl12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_noc_port_no_pending_trans_sysbus_bypass : 13;
        unsigned int reserved_0                                   : 19;
    } reg;
} peri_crg_perictrl13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys1_noc_port_no_pending_trans_cfg_bypass : 32;
    } reg;
} peri_crg_perictrl14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_noc_port_no_pending_trans_cfg_bypass :  7;
        unsigned int reserved_0                               : 25;
    } reg;
} peri_crg_perictrl15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int miniisp_idle_flag_sysbus_bypass              :  1;
        unsigned int idle_flag_dma_1_sysbus_bypass                :  1;
        unsigned int idle_flag_dma_0_sysbus_bypass                :  1;
        unsigned int idle_flag_dram_bist_peri_sysbus_bypass       :  1;
        unsigned int xctrl_cpu_bus_no_pending_trans_sysbus_bypass :  1;
        unsigned int idle_flag_perfstat_xrcp_sysbus_bypass        :  1;
        unsigned int idle_flag_smmu_tbu0_peri_sysbus_bypass       :  1;
        unsigned int idle_flag_pmhub_dcc_bypass                   :  1;
        unsigned int idle_flag_smmu_tbu2_peri_sysbus_bypass       :  1;
        unsigned int dma_noc_port_no_pending_trans_sysbus_bypass  : 20;
        unsigned int reserved_0                                   :  3;
    } reg;
} peri_crg_perictrl16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                                        :  2;
        unsigned int hss1_noc_port_no_pending_trans_sysbus_bypass_1to0 :  2;
        unsigned int hss2_noc_port_no_pending_trans_sysbus_bypass      :  2;
        unsigned int xrse_noc_port_no_pending_trans_sysbus_bypass      :  1;
        unsigned int idle_flag_perfstat_tcubist_sysbus_bypass          :  1;
        unsigned int idle_flag_perfstat_6_sysbus_bypass                :  1;
        unsigned int idle_flag_perfstat_1_sysbus_bypass                :  1;
        unsigned int reserved_1                                        : 14;
        unsigned int cpu_noc_port_no_pending_trans_sysbus_bypass       :  1;
        unsigned int xctrl_ddr_bus_no_pending_trans_sysbus_bypass      :  1;
        unsigned int bbip_idle_status_bypass                           :  1;
        unsigned int idle_flag_xrcp_sysbus_bypass                      :  1;
        unsigned int idle_flag_sce_sec_sysbus_bypass                   :  1;
        unsigned int idle_flag_sce_comm_sysbus_bypass                  :  1;
        unsigned int idle_flag_smmu_tbu1_peri_sysbus_bypass            :  1;
        unsigned int idle_flag_smmu_tcu_peri_sysbus_bypass             :  1;
    } reg;
} peri_crg_perictrl17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_noc_ini_no_pending_trans_sysbus_bypass : 26;
        unsigned int reserved_0                                     :  6;
    } reg;
} peri_crg_perictrl23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_noc_port_no_pending_trans_cfg_bypass : 32;
    } reg;
} peri_crg_perictrl28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_noc_port_no_pending_trans_cpu_bypass   : 20;
        unsigned int syscfg_noc_tgt_no_pending_trans_cpu_bypass :  1;
        unsigned int xctrl_cpu_bus_no_pending_trans_cpu_bypass  :  1;
        unsigned int reserved_0                                 : 10;
    } reg;
} peri_crg_perictrl34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                                   :  1;
        unsigned int npu_noc_port_no_pending_trans_cfg_bypass     :  2;
        unsigned int cpu_noc_port_no_pending_trans_cfg_bypass     :  1;
        unsigned int hss1_noc_port_no_pending_trans_cfg_bypass    :  1;
        unsigned int xrse_noc_port_no_pending_trans_cfg_bypass    :  1;
        unsigned int lpis_noc_tgt_no_pending_trans_cfg_bypass     :  1;
        unsigned int hss2_noc_port_no_pending_trans_cfg_bypass    :  1;
        unsigned int gpucfg_noc_port_no_pending_trans_cfg_bypass  :  8;
        unsigned int idle_flag_smmu_tbu2_peri_cfg_bypass          :  1;
        unsigned int npu_cfg_noc_port_no_pending_trans_cfg_bypass :  9;
        unsigned int xctrl_ddr_bus_no_pending_trans_cfg_bypass    :  1;
        unsigned int xctrl_cpu_bus_no_pending_trans_cfg_bypass    :  1;
        unsigned int media2_noc_port_no_pending_trans_cfg_bypass  :  2;
        unsigned int reserved_1                                   :  2;
    } reg;
} peri_crg_perictrl38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                         :  4;
        unsigned int clkrst_flag_cpu_crg_bypass         :  1;
        unsigned int clkrst_flag_gpu_crg_bypass         :  1;
        unsigned int reserved_1                         :  2;
        unsigned int clkrst_flag_media1_crg_bypass      :  1;
        unsigned int reserved_2                         :  1;
        unsigned int clkrst_flag_npu_crg_bypass         :  1;
        unsigned int clkrst_flag_media1_subsys_bypass   :  1;
        unsigned int reserved_3                         :  1;
        unsigned int clkrst_flag_xctrl_ddr_crg_bypass   :  1;
        unsigned int clkrst_flag_gpu_subchip_crg_bypass :  1;
        unsigned int clkrst_flag_cpu_subchip_crg_bypass :  1;
        unsigned int reserved_4                         : 16;
    } reg;
} peri_crg_perictrl6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_autofsctrl20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_time_cpu_bus  : 10;
        unsigned int debounce_out_time_cpu_bus : 10;
        unsigned int debounce_bypass_cpu_bus   :  1;
        unsigned int div_auto_clk_cpu_bus      :  6;
        unsigned int reserved_0                :  4;
        unsigned int autofs_en_cpu_bus         :  1;
    } reg;
} peri_crg_autofsctrl21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_noc_port_no_pending_trans_xctrlcpu_bypass :  5;
        unsigned int idle_flag_xctrl_cpu_m3_bypass                 :  1;
        unsigned int xctrl_cpu_bus_no_pending_trans_bypass         :  1;
        unsigned int reserved_0                                    : 25;
    } reg;
} peri_crg_perictrl43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_ini_no_pending_trans_cfg_bypass : 32;
    } reg;
} peri_crg_perictrl45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_tgt_no_pending_trans_cfg_bypass : 32;
    } reg;
} peri_crg_perictrl46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2cub_no_pending_main_bypass            :  1;
        unsigned int m1cub_srt_idle_main_bypass              :  1;
        unsigned int m1cub_aa_cub_idle_main_bypass           :  1;
        unsigned int m1cub_aa_ms_idle_main_bypass            :  1;
        unsigned int m1cub_no_pending_main_bypass            :  1;
        unsigned int disp_cub_no_pending_main_bypass         :  1;
        unsigned int disp_cub_aa_idle_main_bypass            :  1;
        unsigned int idle_flag_npu2peri_cub_main_bypass      :  1;
        unsigned int gpu_cub_srt_idle_main_bypass            :  1;
        unsigned int gpu_cub_aa_idle_main_bypass             :  1;
        unsigned int gpu_cub_no_pending_main_bypass          :  1;
        unsigned int idle_flag_gpu2peri_cub_main_bypass      :  1;
        unsigned int cpu_aa_idle_main_bypass                 :  1;
        unsigned int idle_cpu_fastwakeup_ddr_main_bypass     :  1;
        unsigned int idle_cpu_fastwakeup_ub_main_bypass      :  1;
        unsigned int idle_cpu_fastwakeup_uha_main_bypass     :  1;
        unsigned int npu_subchip_aa_idle_main_bypass         :  1;
        unsigned int idle_flag_perfstat_cpu_main_bypass      :  1;
        unsigned int media2_noc_no_pending_trans_main_bypass :  8;
        unsigned int reserved_0                              :  6;
    } reg;
} peri_crg_perictrl50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                              :  1;
        unsigned int idle_flag_perfstat_56_m1cub_main_bypass :  1;
        unsigned int idle_flag_perfstat_55_m1cub_main_bypass :  1;
        unsigned int reserved_1                              :  5;
        unsigned int idle_flag_dmc_uha_vwdb_ddrd_bypass      :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddrc_bypass      :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddrb_bypass      :  1;
        unsigned int idle_flag_dmc_uha_vwdb_ddra_bypass      :  1;
        unsigned int sysmem23_srt_idle_main_bypass           :  1;
        unsigned int sysmem01_srt_idle_main_bypass           :  1;
        unsigned int sysmem23_aa_idle_main_bypass            :  1;
        unsigned int sysmem01_aa_idle_main_bypass            :  1;
        unsigned int uha_nopending_3_main_bypass             :  1;
        unsigned int uha_nopending_2_main_bypass             :  1;
        unsigned int uha_nopending_1_main_bypass             :  1;
        unsigned int uha_nopending_0_main_bypass             :  1;
        unsigned int usa_wr_nopending_3_main_bypass          :  1;
        unsigned int uas_rd_nopending_3_main_bypass          :  1;
        unsigned int usa_wr_nopending_2_main_bypass          :  1;
        unsigned int uas_rd_nopending_2_main_bypass          :  1;
        unsigned int usa_wr_nopending_1_main_bypass          :  1;
        unsigned int uas_rd_nopending_1_main_bypass          :  1;
        unsigned int usa_wr_nopending_0_main_bypass          :  1;
        unsigned int usa_rd_nopending_0_main_bypass          :  1;
        unsigned int idle_flag_dram_bist_syscub_main_bypass  :  1;
        unsigned int reserved_2                              :  1;
        unsigned int m2cub_aa_cub_idle_main_bypass           :  1;
        unsigned int m2cub_aa_ms_idle_main_bypass            :  1;
    } reg;
} peri_crg_perictrl51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_tgt_no_pending_trans_main_bypass     :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_main_bypass    :  2;
        unsigned int broadcast_noc_port_no_pending_trans_main_bypass : 16;
        unsigned int dpu_noc_no_pending_trans_main_bypass            :  8;
        unsigned int media1_noc_no_pending_trans_main_bypass         :  4;
        unsigned int reserved_0                                      :  1;
    } reg;
} peri_crg_perictrl52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_tgt_no_pending_trans_xctrlddr_bypass :  1;
        unsigned int idle_flag_xctrl_ddr_m3_xctrlddr_bypass          :  1;
        unsigned int xctrl_ddr_bus_no_pending_trans_xctrlddr_bypass  :  1;
        unsigned int reserved_0                                      : 29;
    } reg;
} peri_crg_perictrl54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} peri_crg_perictrl56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_top_aa_idle_ms_main_bypass            :  1;
        unsigned int syscub_top_aa_idle_cub_main_bypass           :  1;
        unsigned int syscub_top_srt_idle_main_bypass              :  1;
        unsigned int syscub_top_no_pending_main_bypass            :  1;
        unsigned int idle_flag_dmc_usa_drain_req_main_bypass      :  1;
        unsigned int idle_flag_dmc_usa_efficiency_req_main_bypass :  1;
        unsigned int reserved_0                                   : 26;
    } reg;
} peri_crg_perictrl57_t;

#endif
