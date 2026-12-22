/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: memorymap head file---in refrence of "arm_hayden_dsu_trm.pdf"
 */

#ifndef __CPU_DEBUG_H__
#define __CPU_DEBUG_H__
#define CPU_APB_IF_PERI_CPU_TOP_MEM_CFG_REG_0                      0x0000

#define DEBUG_BLOCK_ROMTABLE                      0x0
#define CLUSTER_ROMTABLE                          0x10000
#define CLUSTER_PMU                               0x20000
#define CLUSTER_ELA                               0x30000
#define CLUSTER_CTI                               0x40000
#define CORE0_ROMTABLE                            0x80000
#define CORE0_DEBUG                               0x90000
#define CORE0_PMU                                 0xa0000
#define CORE0_ETE                                 0xb0000
#define CORE0_ELA                                 0xc0000
#define CORE0_CTI                                 0xf0000
#define CORE1_ROMTABLE                            0x100000
#define CORE1_DEBUG                               0x110000
#define CORE1_PMU                                 0x120000
#define CORE1_ETE                                 0x130000
#define CORE1_ELA                                 0x140000
#define CORE1_CTI                                 0x170000
#define CORE2_ROMTABLE                            0x180000
#define CORE2_DEBUG                               0x190000
#define CORE2_PMU                                 0x1a0000
#define CORE2_ETE                                 0x1b0000
#define CORE2_ELA                                 0x1c0000
#define CORE2_CTI                                 0x1f0000
#define CORE3_ROMTABLE                            0x200000
#define CORE3_DEBUG                               0x210000
#define CORE3_PMU                                 0x220000
#define CORE3_ETE                                 0x230000
#define CORE3_ELA                                 0x240000
#define CORE3_CTI                                 0x270000
#define CORE4_ROMTABLE                            0x280000
#define CORE4_DEBUG                               0x290000
#define CORE4_PMU                                 0x2a0000
#define CORE4_ETE                                 0x2b0000
#define CORE4_ELA                                 0x2c0000
#define CORE4_CTI                                 0x2f0000
#define CORE5_ROMTABLE                            0x300000
#define CORE5_DEBUG                               0x310000
#define CORE5_PMU                                 0x320000
#define CORE5_ETE                                 0x330000
#define CORE5_ELA                                 0x340000
#define CORE5_CTI                                 0x370000
#define CORE6_ROMTABLE                            0x380000
#define CORE6_DEBUG                               0x390000
#define CORE6_PMU                                 0x3a0000
#define CORE6_ETE                                 0x3b0000
#define CORE6_ELA                                 0x3c0000
#define CORE6_CTI                                 0x3f0000
#define CORE7_ROMTABLE                            0x400000
#define CORE7_DEBUG                               0x410000
#define CORE7_PMU                                 0x420000
#define CORE7_ETE                                 0x430000
#define CORE7_ELA                                 0x440000
#define CORE7_CTI                                 0x470000
#define CORE8_ROMTABLE                            0x480000
#define CORE8_DEBUG                               0x490000
#define CORE8_PMU                                 0x4a0000
#define CORE8_ETE                                 0x4b0000
#define CORE8_ELA                                 0x4c0000
#define CORE8_CTI                                 0x4f0000
#define CORE9_ROMTABLE                            0x500000
#define CORE9_DEBUG                               0x510000
#define CORE9_PMU                                 0x520000
#define CORE9_ETE                                 0x530000
#define CORE9_ELA                                 0x540000
#define CORE9_CTI                                 0x570000
#define CORE10_ROMTABLE                           0x580000
#define CORE10_DEBUG                              0x590000
#define CORE10_PMU                                0x5a0000
#define CORE10_ETE                                0x5b0000
#define CORE10_ELA                                0x5c0000
#define CORE10_CTI                                0x5f0000
#define CORE11_ROMTABLE                           0x600000
#define CORE11_DEBUG                              0x610000
#define CORE11_PMU                                0x620000
#define CORE11_ETE                                0x630000
#define CORE11_ELA                                0x640000
#define CORE11_CTI                                0x670000
#define CORE12_ROMTABLE                           0x680000
#define CORE12_DEBUG                              0x690000
#define CORE12_PMU                                0x6a0000
#define CORE12_ETE                                0x6b0000
#define CORE12_ELA                                0x6c0000
#define CORE12_CTI                                0x6f0000
#define CORE13_ROMTABLE                           0x700000
#define CORE13_DEBUG                              0x710000
#define CORE13_PMU                                0x720000
#define CORE13_ETE                                0x730000
#define CORE13_ELA                                0x740000
#define CORE13_CTI                                0x770000

#define LPCTRL_DAP_APBAP6                         0x2000
#define LPCTRL_DAP_ACPU_DAP_BASE                  0x30000000
#define LPCTRL_DAP_ACPU_DAP_SIZE                  0x00fff000
#define LPCTRL_DAP_ACPU_DAP_CTI                   0x30fff000

#define DSU_RAS                                   0x20000

#define CORE_N_RAS(core_id)                       (0x100000 * (core_id) + 0xA0000)
#define CME_N_RAS(id)                             (0x100000 * (id + 10) + 0xA0000)

#endif
