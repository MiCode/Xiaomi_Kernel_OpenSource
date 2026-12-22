/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_misc_cfg
 *
 */

#ifndef __BELL_MISC_CFG_REGIF_H__
#define __BELL_MISC_CFG_REGIF_H__

#define BELL_MISC_HEAD                              0x0000
#define BELL_MISC_PI_ARB                            0x0100
#define BELL_MISC_DEBOUNCE_IN                       0x0108
#define BELL_MISC_DEBOUNCE_OUT                      0x010c
#define BELL_MISC_MISC_CMD                          0x0200
#define BELL_MISC_MISC_CMD_MISC_CMD_SHIFT                                0
#define BELL_MISC_MISC_CMD_MISC_PID_SHIFT                                4
#define BELL_MISC_MISC_CMD_MISC_PID_MASK                                 0x00000070
#define BELL_MISC_MISC_CMD_MISC_GID_SHIFT                                7
#define BELL_MISC_MISC_CMD_MISC_GID_MASK                                 0x00000380
#define BELL_MISC_FLUSH_MASK                        0x0210
#define BELL_MISC_FLUSH_MASK_FLUSH_CU_MASK_SHIFT                         0
#define BELL_MISC_FLUSH_MASK_FLUSH_CU_MASK_MASK                          0x0000ffff
#define BELL_MISC_FLUSH_REG_0                       0x0214
#define BELL_MISC_FLUSH_REG_0_CACHE_ENABLE_TYPE_SHIFT                    0
#define BELL_MISC_FLUSH_REG_0_CACHE_ENABLE_TYPE_MASK                     0x0000001f
#define BELL_MISC_FLUSH_REG_0_L0I_OP_MODE_SHIFT                          5
#define BELL_MISC_FLUSH_REG_0_L0I_OP_MODE_MASK                           0x00000020
#define BELL_MISC_FLUSH_REG_0_L1B_OP_MODE_SHIFT                          6
#define BELL_MISC_FLUSH_REG_0_L1B_OP_MODE_MASK                           0x00000040
#define BELL_MISC_FLUSH_REG_0_L1C_OP_MODE_SHIFT                          7
#define BELL_MISC_FLUSH_REG_0_L1C_OP_MODE_MASK                           0x00000780
#define BELL_MISC_FLUSH_REG_0_L2B_OP_MODE_SHIFT                          11
#define BELL_MISC_FLUSH_REG_0_L2B_OP_MODE_MASK                           0x00000800
#define BELL_MISC_FLUSH_REG_0_L2C_OP_MODE_SHIFT                          12
#define BELL_MISC_FLUSH_REG_0_L2C_OP_MODE_MASK                           0x00007000
#define BELL_MISC_FLUSH_REG_0_L1C_VA_BASE_LOW_SHIFT                      15
#define BELL_MISC_FLUSH_REG_0_L1C_VA_BASE_LOW_MASK                       0xffff8000
#define BELL_MISC_FLUSH_REG_1                       0x0218
#define BELL_MISC_FLUSH_REG_1_L1C_VA_BASE_HIGH_SHIFT                     0
#define BELL_MISC_FLUSH_REG_1_L1C_VA_BASE_HIGH_MASK                      0x007fffff
#define BELL_MISC_FLUSH_REG_1_L1C_VA_OFFSET_LOW_SHIFT                    23
#define BELL_MISC_FLUSH_REG_1_L1C_VA_OFFSET_LOW_MASK                     0xff800000
#define BELL_MISC_FLUSH_REG_2                       0x021c
#define BELL_MISC_FLUSH_REG_2_L1C_VA_OFFSET_HIGH_SHIFT                   0
#define BELL_MISC_FLUSH_REG_2_L1C_VA_OFFSET_HIGH_MASK                    0x0000007f
#define BELL_MISC_PERF_REG_0                        0x0230
#define BELL_MISC_PERF_REG_0_PERF_CFG_MODE_SHIFT                         8
#define BELL_MISC_PERF_REG_0_PERF_CFG_MODE_MASK                          0x00000700
#define BELL_MISC_PERF_REG_0_PERF_CFG_TOPCTRL_ENABLE_SHIFT               11
#define BELL_MISC_PERF_REG_0_PERF_CFG_TOPCTRL_ENABLE_MASK                0x00000800
#define BELL_MISC_PERF_REG_0_PERF_CFG_TOPCTRL_GROUP_SEL_SHIFT            12
#define BELL_MISC_PERF_REG_0_PERF_CFG_TOPCTRL_GROUP_SEL_MASK             0x0000f000
#define BELL_MISC_PERF_REG_0_PERF_CFG_L2_ENABLE_SHIFT                    16
#define BELL_MISC_PERF_REG_0_PERF_CFG_L2_ENABLE_MASK                     0x00010000
#define BELL_MISC_PERF_REG_0_PERF_CFG_L2_GROUP_SEL_SHIFT                 17
#define BELL_MISC_PERF_REG_0_PERF_CFG_L2_GROUP_SEL_MASK                  0x001e0000
#define BELL_MISC_PERF_REG_0_PERF_CFG_CU_ENABLE_SHIFT                    21
#define BELL_MISC_PERF_REG_0_PERF_CFG_CU_ENABLE_MASK                     0x00200000
#define BELL_MISC_PERF_REG_0_PERF_CFG_CU_GROUP_SEL_SHIFT                 22
#define BELL_MISC_PERF_REG_0_PERF_CFG_CU_GROUP_SEL_MASK                  0x03c00000
#define BELL_MISC_PERF_REG_0_PERF_CFG_TIMESTAMP_SEL_SHIFT                26
#define BELL_MISC_PERF_REG_0_PERF_CFG_TIMESTAMP_SEL_MASK                 0x04000000
#define BELL_MISC_PERF_REG_1                        0x0234
#define BELL_MISC_PERF_REG_1_PERF_CFG_BASE_ADDR_SHIFT                    1
#define BELL_MISC_PERF_REG_1_PERF_CFG_BASE_ADDR_MASK                     0xfffffffe
#define BELL_MISC_IDLE_STATUS                       0x0300
#define BELL_MISC_IDLE_STATUS_CU0_IDLE_SHIFT                             0
#define BELL_MISC_IDLE_STATUS_CU0_IDLE_MASK                              0x00000001
#define BELL_MISC_IDLE_STATUS_CU1_IDLE_SHIFT                             1
#define BELL_MISC_IDLE_STATUS_CU1_IDLE_MASK                              0x00000002
#define BELL_MISC_IDLE_STATUS_CU2_IDLE_SHIFT                             2
#define BELL_MISC_IDLE_STATUS_CU2_IDLE_MASK                              0x00000004
#define BELL_MISC_IDLE_STATUS_CU3_IDLE_SHIFT                             3
#define BELL_MISC_IDLE_STATUS_CU3_IDLE_MASK                              0x00000008
#define BELL_MISC_IDLE_STATUS_NPU_IDLE_SHIFT                             4
#define BELL_MISC_IDLE_STATUS_NPU_IDLE_MASK                              0x00000010
#define BELL_MISC_NPU_TIME_0                        0x0304
#define BELL_MISC_NPU_TIME_1                        0x0308
#define BELL_MISC_EXCEPT_0                          0x0310
#define BELL_MISC_EXCEPT_1                          0x0314
#define BELL_MISC_INTR_MISC_MCU_INT_RAW             0x0a00
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_NPU_TIMER_DONE_RAW_SHIFT         0
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_FLUSH_DONE_RAW_SHIFT             1
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_SOFT_ISO_DONE_RAW_SHIFT          2
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_PERF_SAMPLE_DONE_RAW_SHIFT       3
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_POWER_SWITCH_DONE_RAW_SHIFT      4
#define BELL_MISC_INTR_MISC_MCU_INT_RAW_EXCEPT_INTR_RAW_SHIFT            5
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE           0x0a04
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_NPU_TIMER_DONE_RAW_SHIFT       0
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_FLUSH_DONE_RAW_SHIFT           1
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_SOFT_ISO_DONE_RAW_SHIFT        2
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_PERF_SAMPLE_DONE_RAW_SHIFT     3
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_POWER_SWITCH_DONE_RAW_SHIFT    4
#define BELL_MISC_INTR_MISC_MCU_INT_FORCE_EXCEPT_INTR_RAW_SHIFT          5
#define BELL_MISC_INTR_MISC_MCU_INT_MASK            0x0a08
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_NPU_TIMER_DONE_MASK_SHIFT       0
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_NPU_TIMER_DONE_MASK_MASK        0x00000001
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_FLUSH_DONE_MASK_SHIFT           1
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_FLUSH_DONE_MASK_MASK            0x00000002
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_SOFT_ISO_DONE_MASK_SHIFT        2
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_SOFT_ISO_DONE_MASK_MASK         0x00000004
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_PERF_SAMPLE_DONE_MASK_SHIFT     3
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_PERF_SAMPLE_DONE_MASK_MASK      0x00000008
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_POWER_SWITCH_DONE_MASK_SHIFT    4
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_POWER_SWITCH_DONE_MASK_MASK     0x00000010
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_EXCEPT_INTR_MASK_SHIFT          5
#define BELL_MISC_INTR_MISC_MCU_INT_MASK_EXCEPT_INTR_MASK_MASK           0x00000020
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS          0x0a0c
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_NPU_TIMER_DONE_STATUS_SHIFT   0
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_NPU_TIMER_DONE_STATUS_MASK    0x00000001
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_FLUSH_DONE_STATUS_SHIFT       1
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_FLUSH_DONE_STATUS_MASK        0x00000002
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_SOFT_ISO_DONE_STATUS_SHIFT    2
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_SOFT_ISO_DONE_STATUS_MASK     0x00000004
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_PERF_SAMPLE_DONE_STATUS_SHIFT 3
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_PERF_SAMPLE_DONE_STATUS_MASK  0x00000008
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_POWER_SWITCH_DONE_STATUS_SHIFT 4
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_POWER_SWITCH_DONE_STATUS_MASK  0x00000010
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_EXCEPT_INTR_STATUS_SHIFT      5
#define BELL_MISC_INTR_MISC_MCU_INT_STATUS_EXCEPT_INTR_STATUS_MASK       0x00000020
#define BELL_MISC_MISC_ECO_RW_0                     0x3000
#define BELL_MISC_MISC_ECO_RW_1                     0x3004
#define BELL_MISC_MISC_ECO_RO_0                     0x3008
#define BELL_MISC_MISC_ECO_RO_1                     0x300c
#define BELL_MISC_DB_CMO_G0                         0x4000
#define BELL_MISC_DB_CMO_G0_PSLVERR_CMO_SHIFT                            0
#define BELL_MISC_DB_CMO_G0_PSLVERR_CMO_MASK                             0x0000000f
#define BELL_MISC_DB_CMO_G0_REQ_CMO_SHIFT                                4
#define BELL_MISC_DB_CMO_G0_REQ_CMO_MASK                                 0x000001f0
#define BELL_MISC_DB_CMO_G0_GRANT_CMO_SHIFT                              9
#define BELL_MISC_DB_CMO_G0_GRANT_CMO_MASK                               0x00003e00
#define BELL_MISC_DB_ENC_G0                         0x4100
#define BELL_MISC_DB_ENC_G0_DB_MISC_CP_REQ_VLD_SHIFT                     0
#define BELL_MISC_DB_ENC_G0_DB_MISC_CP_REQ_VLD_MASK                      0x00000001
#define BELL_MISC_DB_ENC_G0_DB_MISC_CP_REQ_RDY_SHIFT                     1
#define BELL_MISC_DB_ENC_G0_DB_MISC_CP_REQ_RDY_MASK                      0x00000002
#define BELL_MISC_DB_ENC_G0_DB_CP_MISC_RSP_VLD_SHIFT                     2
#define BELL_MISC_DB_ENC_G0_DB_CP_MISC_RSP_VLD_MASK                      0x00000004
#define BELL_MISC_DB_ENC_G0_DB_CP_MISC_RSP_RDY_SHIFT                     3
#define BELL_MISC_DB_ENC_G0_DB_CP_MISC_RSP_RDY_MASK                      0x00000008
#define BELL_MISC_DB_ENC_G0_DB_MISC_L2B_REQ_VLD_SHIFT                    4
#define BELL_MISC_DB_ENC_G0_DB_MISC_L2B_REQ_VLD_MASK                     0x00000010
#define BELL_MISC_DB_ENC_G0_DB_MISC_L2B_REQ_RDY_SHIFT                    5
#define BELL_MISC_DB_ENC_G0_DB_MISC_L2B_REQ_RDY_MASK                     0x00000020
#define BELL_MISC_DB_ENC_G0_DB_L2B_MISC_RSP_VLD_SHIFT                    6
#define BELL_MISC_DB_ENC_G0_DB_L2B_MISC_RSP_VLD_MASK                     0x00000040
#define BELL_MISC_DB_ENC_G0_DB_L2B_MISC_RSP_RDY_SHIFT                    7
#define BELL_MISC_DB_ENC_G0_DB_L2B_MISC_RSP_RDY_MASK                     0x00000080
#define BELL_MISC_DB_ENC_G0_DB_CU0_REQ_VLD_SHIFT                         8
#define BELL_MISC_DB_ENC_G0_DB_CU0_REQ_VLD_MASK                          0x00000100
#define BELL_MISC_DB_ENC_G0_DB_CU0_REQ_RDY_SHIFT                         9
#define BELL_MISC_DB_ENC_G0_DB_CU0_REQ_RDY_MASK                          0x00000200
#define BELL_MISC_DB_ENC_G0_DB_CU0_MISC_RSP_VLD_SHIFT                    10
#define BELL_MISC_DB_ENC_G0_DB_CU0_MISC_RSP_VLD_MASK                     0x00000400
#define BELL_MISC_DB_ENC_G0_DB_CU0_MISC_RSP_RDY_SHIFT                    11
#define BELL_MISC_DB_ENC_G0_DB_CU0_MISC_RSP_RDY_MASK                     0x00000800
#define BELL_MISC_DB_ENC_G0_DB_CU1_REQ_VLD_SHIFT                         12
#define BELL_MISC_DB_ENC_G0_DB_CU1_REQ_VLD_MASK                          0x00001000
#define BELL_MISC_DB_ENC_G0_DB_CU1_REQ_RDY_SHIFT                         13
#define BELL_MISC_DB_ENC_G0_DB_CU1_REQ_RDY_MASK                          0x00002000
#define BELL_MISC_DB_ENC_G0_DB_CU1_MISC_RSP_VLD_SHIFT                    14
#define BELL_MISC_DB_ENC_G0_DB_CU1_MISC_RSP_VLD_MASK                     0x00004000
#define BELL_MISC_DB_ENC_G0_DB_CU1_MISC_RSP_RDY_SHIFT                    15
#define BELL_MISC_DB_ENC_G0_DB_CU1_MISC_RSP_RDY_MASK                     0x00008000
#define BELL_MISC_DB_ENC_G0_DB_CU2_REQ_VLD_SHIFT                         16
#define BELL_MISC_DB_ENC_G0_DB_CU2_REQ_VLD_MASK                          0x00010000
#define BELL_MISC_DB_ENC_G0_DB_CU2_REQ_RDY_SHIFT                         17
#define BELL_MISC_DB_ENC_G0_DB_CU2_REQ_RDY_MASK                          0x00020000
#define BELL_MISC_DB_ENC_G0_DB_CU2_MISC_RSP_VLD_SHIFT                    18
#define BELL_MISC_DB_ENC_G0_DB_CU2_MISC_RSP_VLD_MASK                     0x00040000
#define BELL_MISC_DB_ENC_G0_DB_CU2_MISC_RSP_RDY_SHIFT                    19
#define BELL_MISC_DB_ENC_G0_DB_CU2_MISC_RSP_RDY_MASK                     0x00080000
#define BELL_MISC_DB_ENC_G0_DB_CU3_REQ_VLD_SHIFT                         20
#define BELL_MISC_DB_ENC_G0_DB_CU3_REQ_VLD_MASK                          0x00100000
#define BELL_MISC_DB_ENC_G0_DB_CU3_REQ_RDY_SHIFT                         21
#define BELL_MISC_DB_ENC_G0_DB_CU3_REQ_RDY_MASK                          0x00200000
#define BELL_MISC_DB_ENC_G0_DB_CU3_MISC_RSP_VLD_SHIFT                    22
#define BELL_MISC_DB_ENC_G0_DB_CU3_MISC_RSP_VLD_MASK                     0x00400000
#define BELL_MISC_DB_ENC_G0_DB_CU3_MISC_RSP_RDY_SHIFT                    23
#define BELL_MISC_DB_ENC_G0_DB_CU3_MISC_RSP_RDY_MASK                     0x00800000
#define BELL_MISC_DB_ENC_G0_DB_PERF_ENC_REQ_VLD_SHIFT                    24
#define BELL_MISC_DB_ENC_G0_DB_PERF_ENC_REQ_VLD_MASK                     0x01000000
#define BELL_MISC_DB_ENC_G0_DB_ENC_PERF_REQ_RDY_SHIFT                    25
#define BELL_MISC_DB_ENC_G0_DB_ENC_PERF_REQ_RDY_MASK                     0x02000000
#define BELL_MISC_DB_ENC_G0_DB_ENC_PERF_RSP_VLD_SHIFT                    26
#define BELL_MISC_DB_ENC_G0_DB_ENC_PERF_RSP_VLD_MASK                     0x04000000
#define BELL_MISC_DB_ENC_G0_DB_ISO_ENC_REQ_VLD_SHIFT                     27
#define BELL_MISC_DB_ENC_G0_DB_ISO_ENC_REQ_VLD_MASK                      0x08000000
#define BELL_MISC_DB_ENC_G0_DB_ENC_ISO_REQ_RDY_SHIFT                     28
#define BELL_MISC_DB_ENC_G0_DB_ENC_ISO_REQ_RDY_MASK                      0x10000000
#define BELL_MISC_DB_ENC_G0_DB_ENC_ISO_RSP_VLD_SHIFT                     29
#define BELL_MISC_DB_ENC_G0_DB_ENC_ISO_RSP_VLD_MASK                      0x20000000
#define BELL_MISC_DB_ENC_G0_DB_MISC_ENC_ACTIVE_SHIFT                     30
#define BELL_MISC_DB_ENC_G0_DB_MISC_ENC_ACTIVE_MASK                      0x40000000
#define BELL_MISC_DB_ENC_G1                         0x4104
#define BELL_MISC_DB_ENC_G1_DB_CP_REQ_CNT_SHIFT                          0
#define BELL_MISC_DB_ENC_G1_DB_CP_REQ_CNT_MASK                           0x0000ffff
#define BELL_MISC_DB_ENC_G1_DB_CP_RSP_CNT_SHIFT                          16
#define BELL_MISC_DB_ENC_G1_DB_CP_RSP_CNT_MASK                           0xffff0000
#define BELL_MISC_DB_ENC_G2                         0x4108
#define BELL_MISC_DB_ENC_G2_DB_L2B_REQ_CNT_SHIFT                         0
#define BELL_MISC_DB_ENC_G2_DB_L2B_REQ_CNT_MASK                          0x0000ffff
#define BELL_MISC_DB_ENC_G2_DB_L2B_RSP_CNT_SHIFT                         16
#define BELL_MISC_DB_ENC_G2_DB_L2B_RSP_CNT_MASK                          0xffff0000
#define BELL_MISC_DB_ENC_G3                         0x410c
#define BELL_MISC_DB_ENC_G3_DB_CU0_REQ_CNT_SHIFT                         0
#define BELL_MISC_DB_ENC_G3_DB_CU0_REQ_CNT_MASK                          0x0000ffff
#define BELL_MISC_DB_ENC_G3_DB_CU0_RSP_CNT_SHIFT                         16
#define BELL_MISC_DB_ENC_G3_DB_CU0_RSP_CNT_MASK                          0xffff0000
#define BELL_MISC_DB_ENC_G4                         0x4110
#define BELL_MISC_DB_ENC_G4_DB_CU1_REQ_CNT_SHIFT                         0
#define BELL_MISC_DB_ENC_G4_DB_CU1_REQ_CNT_MASK                          0x0000ffff
#define BELL_MISC_DB_ENC_G4_DB_CU1_RSP_CNT_SHIFT                         16
#define BELL_MISC_DB_ENC_G4_DB_CU1_RSP_CNT_MASK                          0xffff0000
#define BELL_MISC_DB_ENC_G5                         0x4114
#define BELL_MISC_DB_ENC_G5_DB_CU2_REQ_CNT_SHIFT                         0
#define BELL_MISC_DB_ENC_G5_DB_CU2_REQ_CNT_MASK                          0x0000ffff
#define BELL_MISC_DB_ENC_G5_DB_CU2_RSP_CNT_SHIFT                         16
#define BELL_MISC_DB_ENC_G5_DB_CU2_RSP_CNT_MASK                          0xffff0000
#define BELL_MISC_DB_ENC_G6                         0x4118
#define BELL_MISC_DB_ENC_G6_DB_CU3_REQ_CNT_SHIFT                         0
#define BELL_MISC_DB_ENC_G6_DB_CU3_REQ_CNT_MASK                          0x0000ffff
#define BELL_MISC_DB_ENC_G6_DB_CU3_RSP_CNT_SHIFT                         16
#define BELL_MISC_DB_ENC_G6_DB_CU3_RSP_CNT_MASK                          0xffff0000
#define BELL_MISC_DB_ISO_G0                         0x4200
#define BELL_MISC_DB_ISO_G0_DB_SOFT_ISO_STATE_SHIFT                      0
#define BELL_MISC_DB_ISO_G0_DB_SOFT_ISO_STATE_MASK                       0x00000007
#define BELL_MISC_DB_ISO_G0_DB_CU_POWER_ON_MASK_SHIFT                    3
#define BELL_MISC_DB_ISO_G0_DB_CU_POWER_ON_MASK_MASK                     0x00000078
#define BELL_MISC_DB_ISO_G0_CMO_ENGINE_IDLE_RAW_SHIFT                    7
#define BELL_MISC_DB_ISO_G0_CMO_ENGINE_IDLE_RAW_MASK                     0x00000080
#define BELL_MISC_DB_ISO_G0_L2B_HARDEN0_IDLE_RAW_SHIFT                   8
#define BELL_MISC_DB_ISO_G0_L2B_HARDEN0_IDLE_RAW_MASK                    0x00000100
#define BELL_MISC_DB_ISO_G0_L2B_HARDEN1_IDLE_RAW_SHIFT                   9
#define BELL_MISC_DB_ISO_G0_L2B_HARDEN1_IDLE_RAW_MASK                    0x00000200
#define BELL_MISC_DB_ISO_G0_L2C3_IDLE_RAW_SHIFT                          10
#define BELL_MISC_DB_ISO_G0_L2C3_IDLE_RAW_MASK                           0x00000400
#define BELL_MISC_DB_ISO_G0_L2C2_IDLE_RAW_SHIFT                          11
#define BELL_MISC_DB_ISO_G0_L2C2_IDLE_RAW_MASK                           0x00000800
#define BELL_MISC_DB_ISO_G0_L2C1_IDLE_RAW_SHIFT                          12
#define BELL_MISC_DB_ISO_G0_L2C1_IDLE_RAW_MASK                           0x00001000
#define BELL_MISC_DB_ISO_G0_L2C0_IDLE_RAW_SHIFT                          13
#define BELL_MISC_DB_ISO_G0_L2C0_IDLE_RAW_MASK                           0x00002000
#define BELL_MISC_DB_ISO_G0_CU3_IDLE_RAW_SHIFT                           14
#define BELL_MISC_DB_ISO_G0_CU3_IDLE_RAW_MASK                            0x00004000
#define BELL_MISC_DB_ISO_G0_CU2_IDLE_RAW_SHIFT                           15
#define BELL_MISC_DB_ISO_G0_CU2_IDLE_RAW_MASK                            0x00008000
#define BELL_MISC_DB_ISO_G0_CU1_IDLE_RAW_SHIFT                           16
#define BELL_MISC_DB_ISO_G0_CU1_IDLE_RAW_MASK                            0x00010000
#define BELL_MISC_DB_ISO_G0_CU0_IDLE_RAW_SHIFT                           17
#define BELL_MISC_DB_ISO_G0_CU0_IDLE_RAW_MASK                            0x00020000
#define BELL_MISC_DB_ISO_G0_GD_BD_IDLE_RAW_SHIFT                         18
#define BELL_MISC_DB_ISO_G0_GD_BD_IDLE_RAW_MASK                          0x00040000
#define BELL_MISC_DB_ISO_G0_CP_IDLE_RAW_SHIFT                            19
#define BELL_MISC_DB_ISO_G0_CP_IDLE_RAW_MASK                             0x00080000
#define BELL_MISC_DB_ISO_G0_TOP_CUB_IDLE_RAW_SHIFT                       20
#define BELL_MISC_DB_ISO_G0_TOP_CUB_IDLE_RAW_MASK                        0x00100000
#define BELL_MISC_DB_ISO_G0_CU3_AA_IDLE_RAW_SHIFT                        21
#define BELL_MISC_DB_ISO_G0_CU3_AA_IDLE_RAW_MASK                         0x00200000
#define BELL_MISC_DB_ISO_G0_CU2_AA_IDLE_RAW_SHIFT                        22
#define BELL_MISC_DB_ISO_G0_CU2_AA_IDLE_RAW_MASK                         0x00400000
#define BELL_MISC_DB_ISO_G0_CU1_AA_IDLE_RAW_SHIFT                        23
#define BELL_MISC_DB_ISO_G0_CU1_AA_IDLE_RAW_MASK                         0x00800000
#define BELL_MISC_DB_ISO_G0_CU0_AA_IDLE_RAW_SHIFT                        24
#define BELL_MISC_DB_ISO_G0_CU0_AA_IDLE_RAW_MASK                         0x01000000
#define BELL_MISC_DB_ISO_G0_DB_SOFT_ISO_CTRL_ACTIVE_SHIFT                25
#define BELL_MISC_DB_ISO_G0_DB_SOFT_ISO_CTRL_ACTIVE_MASK                 0x02000000
#define BELL_MISC_DB_FLUSH_G0                       0x4300
#define BELL_MISC_DB_FLUSH_G0_DB_CMD_FLUSH_VLD_SHIFT                     0
#define BELL_MISC_DB_FLUSH_G0_DB_CMD_FLUSH_VLD_MASK                      0x00000001
#define BELL_MISC_DB_FLUSH_G0_DB_REG_FLUSH_VLD_SHIFT                     1
#define BELL_MISC_DB_FLUSH_G0_DB_REG_FLUSH_VLD_MASK                      0x00000002
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_ONWAY_SHIFT                       2
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_ONWAY_MASK                        0x00000004
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_TYPE_SHIFT                        3
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_TYPE_MASK                         0x00000008
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_CTRL_ACTIVE_SHIFT                 4
#define BELL_MISC_DB_FLUSH_G0_DB_FLUSH_CTRL_ACTIVE_MASK                  0x00000010
#define BELL_MISC_DB_EXC_G0                         0x4400
#define BELL_MISC_DB_EXC_G0_DB_EXCEPT_CTRL_ACTIVE_SHIFT                  0
#define BELL_MISC_DB_EXC_G0_DB_EXCEPT_CTRL_ACTIVE_MASK                   0x00000001
#define BELL_MISC_DB_TIMER_G0                       0x4500
#define BELL_MISC_DB_TIMER_G0_DB_NPU_TIMER_ACTIVE_SHIFT                  0
#define BELL_MISC_DB_TIMER_G0_DB_NPU_TIMER_ACTIVE_MASK                   0x00000001
#define BELL_MISC_DB_CUB_G0                         0x4600
#define BELL_MISC_DB_CUB_G0_UB_AA_CU3_1_WRAP_IDLE_RAW_SHIFT              0
#define BELL_MISC_DB_CUB_G0_UB_AA_CU3_1_WRAP_IDLE_RAW_MASK               0x00000001
#define BELL_MISC_DB_CUB_G0_UB_AA_CU3_0_WRAP_IDLE_RAW_SHIFT              1
#define BELL_MISC_DB_CUB_G0_UB_AA_CU3_0_WRAP_IDLE_RAW_MASK               0x00000002
#define BELL_MISC_DB_CUB_G0_UB_AA_CU2_1_WRAP_IDLE_RAW_SHIFT              2
#define BELL_MISC_DB_CUB_G0_UB_AA_CU2_1_WRAP_IDLE_RAW_MASK               0x00000004
#define BELL_MISC_DB_CUB_G0_UB_AA_CU2_0_WRAP_IDLE_RAW_SHIFT              3
#define BELL_MISC_DB_CUB_G0_UB_AA_CU2_0_WRAP_IDLE_RAW_MASK               0x00000008
#define BELL_MISC_DB_CUB_G0_UB_AA_CU1_1_WRAP_IDLE_RAW_SHIFT              4
#define BELL_MISC_DB_CUB_G0_UB_AA_CU1_1_WRAP_IDLE_RAW_MASK               0x00000010
#define BELL_MISC_DB_CUB_G0_UB_AA_CU1_0_WRAP_IDLE_RAW_SHIFT              5
#define BELL_MISC_DB_CUB_G0_UB_AA_CU1_0_WRAP_IDLE_RAW_MASK               0x00000020
#define BELL_MISC_DB_CUB_G0_UB_AA_CU0_1_WRAP_IDLE_RAW_SHIFT              6
#define BELL_MISC_DB_CUB_G0_UB_AA_CU0_1_WRAP_IDLE_RAW_MASK               0x00000040
#define BELL_MISC_DB_CUB_G0_UB_AA_CU0_0_WRAP_IDLE_RAW_SHIFT              7
#define BELL_MISC_DB_CUB_G0_UB_AA_CU0_0_WRAP_IDLE_RAW_MASK               0x00000080
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B3_WRAP_IDLE_RAW_SHIFT               8
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B3_WRAP_IDLE_RAW_MASK                0x00000100
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B2_WRAP_IDLE_RAW_SHIFT               9
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B2_WRAP_IDLE_RAW_MASK                0x00000200
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B1_WRAP_IDLE_RAW_SHIFT               10
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B1_WRAP_IDLE_RAW_MASK                0x00000400
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B0_WRAP_IDLE_RAW_SHIFT               11
#define BELL_MISC_DB_CUB_G0_UB_AA_L2B0_WRAP_IDLE_RAW_MASK                0x00000800
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B3_1_WRAP_IDLE_RAW_SHIFT        12
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B3_1_WRAP_IDLE_RAW_MASK         0x00001000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B3_0_WRAP_IDLE_RAW_SHIFT        13
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B3_0_WRAP_IDLE_RAW_MASK         0x00002000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B2_1_WRAP_IDLE_RAW_SHIFT        14
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B2_1_WRAP_IDLE_RAW_MASK         0x00004000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B2_0_WRAP_IDLE_RAW_SHIFT        15
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B2_0_WRAP_IDLE_RAW_MASK         0x00008000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B1_1_WRAP_IDLE_RAW_SHIFT        16
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B1_1_WRAP_IDLE_RAW_MASK         0x00010000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B1_0_WRAP_IDLE_RAW_SHIFT        17
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B1_0_WRAP_IDLE_RAW_MASK         0x00020000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B0_1_WRAP_IDLE_RAW_SHIFT        18
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B0_1_WRAP_IDLE_RAW_MASK         0x00040000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B0_0_WRAP_IDLE_RAW_SHIFT        19
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2B0_0_WRAP_IDLE_RAW_MASK         0x00080000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU0_WRAP_IDLE_RAW_SHIFT            20
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU0_WRAP_IDLE_RAW_MASK             0x00100000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU1_WRAP_IDLE_RAW_SHIFT            21
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU1_WRAP_IDLE_RAW_MASK             0x00200000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU2_WRAP_IDLE_RAW_SHIFT            22
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU2_WRAP_IDLE_RAW_MASK             0x00400000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU3_WRAP_IDLE_RAW_SHIFT            23
#define BELL_MISC_DB_CUB_G0_UB_AA_L2_TBU3_WRAP_IDLE_RAW_MASK             0x00800000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C0_WRAP_IDLE_RAW_SHIFT               24
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C0_WRAP_IDLE_RAW_MASK                0x01000000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C1_WRAP_IDLE_RAW_SHIFT               25
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C1_WRAP_IDLE_RAW_MASK                0x02000000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C2_WRAP_IDLE_RAW_SHIFT               26
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C2_WRAP_IDLE_RAW_MASK                0x04000000
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C3_WRAP_IDLE_RAW_SHIFT               27
#define BELL_MISC_DB_CUB_G0_UB_AA_L2C3_WRAP_IDLE_RAW_MASK                0x08000000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C0_WRAP_IDLE_RAW_SHIFT          28
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C0_WRAP_IDLE_RAW_MASK           0x10000000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C1_WRAP_IDLE_RAW_SHIFT          29
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C1_WRAP_IDLE_RAW_MASK           0x20000000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C2_WRAP_IDLE_RAW_SHIFT          30
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C2_WRAP_IDLE_RAW_MASK           0x40000000
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C3_WRAP_IDLE_RAW_SHIFT          31
#define BELL_MISC_DB_CUB_G0_UB_AA_BELL_L2C3_WRAP_IDLE_RAW_MASK           0x80000000
#define BELL_MISC_DB_CUB_G1                         0x4604
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C0_0_IDLE_RAW_SHIFT                 0
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C0_0_IDLE_RAW_MASK                  0x00000001
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C0_1_IDLE_RAW_SHIFT                 1
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C0_1_IDLE_RAW_MASK                  0x00000002
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C1_0_IDLE_RAW_SHIFT                 2
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C1_0_IDLE_RAW_MASK                  0x00000004
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C1_1_IDLE_RAW_SHIFT                 3
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C1_1_IDLE_RAW_MASK                  0x00000008
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C2_0_IDLE_RAW_SHIFT                 4
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C2_0_IDLE_RAW_MASK                  0x00000010
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C2_1_IDLE_RAW_SHIFT                 5
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C2_1_IDLE_RAW_MASK                  0x00000020
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C3_0_IDLE_RAW_SHIFT                 6
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C3_0_IDLE_RAW_MASK                  0x00000040
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C3_1_IDLE_RAW_SHIFT                 7
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2C3_1_IDLE_RAW_MASK                  0x00000080
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_0_IDLE_RAW_SHIFT                   8
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_0_IDLE_RAW_MASK                    0x00000100
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_1_IDLE_RAW_SHIFT                   9
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_1_IDLE_RAW_MASK                    0x00000200
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_2_IDLE_RAW_SHIFT                   10
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_2_IDLE_RAW_MASK                    0x00000400
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_3_IDLE_RAW_SHIFT                   11
#define BELL_MISC_DB_CUB_G1_UB_SRT_L2_3_IDLE_RAW_MASK                    0x00000800
#define BELL_MISC_DB_CUB_G1_UB_RS_IDLE_BUS_RAW_SHIFT                     12
#define BELL_MISC_DB_CUB_G1_UB_RS_IDLE_BUS_RAW_MASK                      0x0ffff000
#define BELL_MISC_DB_CUB_G1_BELL_DRT0_IDLE_RAW_SHIFT                     28
#define BELL_MISC_DB_CUB_G1_BELL_DRT0_IDLE_RAW_MASK                      0x10000000
#define BELL_MISC_DB_CUB_G1_BELL_DRT1_IDLE_RAW_SHIFT                     29
#define BELL_MISC_DB_CUB_G1_BELL_DRT1_IDLE_RAW_MASK                      0x20000000
#define BELL_MISC_DB_CUB_G1_BELL_DRT2_IDLE_RAW_SHIFT                     30
#define BELL_MISC_DB_CUB_G1_BELL_DRT2_IDLE_RAW_MASK                      0x40000000
#define BELL_MISC_DB_CUB_G1_BELL_DRT3_IDLE_RAW_SHIFT                     31
#define BELL_MISC_DB_CUB_G1_BELL_DRT3_IDLE_RAW_MASK                      0x80000000
#define BELL_MISC_DB_PERF_G0                        0x5000
#define BELL_MISC_DB_PERF_G0_PERF_STATE_CUR_SHIFT                        0
#define BELL_MISC_DB_PERF_G0_PERF_STATE_CUR_MASK                         0x00000007
#define BELL_MISC_DB_PERF_G0_CP_RSP_QUEID_SHIFT                          3
#define BELL_MISC_DB_PERF_G0_CP_RSP_QUEID_MASK                           0x00000078
#define BELL_MISC_DB_PERF_G0_CP_RSP_AVL_SHIFT                            7
#define BELL_MISC_DB_PERF_G0_CP_RSP_AVL_MASK                             0x00000080
#define BELL_MISC_DB_PERF_G0_SAMPLE_FAIL_SHIFT                           8
#define BELL_MISC_DB_PERF_G0_SAMPLE_FAIL_MASK                            0x00000100
#define BELL_MISC_DB_PERF_G0_SAMPLE_DONE_SHIFT                           9
#define BELL_MISC_DB_PERF_G0_SAMPLE_DONE_MASK                            0x00000200
#define BELL_MISC_DB_PERF_G0_DONE_FLAG_SHIFT                             10
#define BELL_MISC_DB_PERF_G0_DONE_FLAG_MASK                              0x00000400
#define BELL_MISC_DB_PERF_G0_CLEAR_VLD_SHIFT                             11
#define BELL_MISC_DB_PERF_G0_CLEAR_VLD_MASK                              0x00000800
#define BELL_MISC_DB_PERF_G0_DUMP_VLD_SHIFT                              12
#define BELL_MISC_DB_PERF_G0_DUMP_VLD_MASK                               0x00001000
#define BELL_MISC_DB_PERF_G0_END_VLD_SHIFT                               13
#define BELL_MISC_DB_PERF_G0_END_VLD_MASK                                0x00002000
#define BELL_MISC_DB_PERF_G0_START_VLD_SHIFT                             14
#define BELL_MISC_DB_PERF_G0_START_VLD_MASK                              0x00004000
#define BELL_MISC_DB_PERF_G0_EXE_IS_MISC_SHIFT                           15
#define BELL_MISC_DB_PERF_G0_EXE_IS_MISC_MASK                            0x00008000
#define BELL_MISC_DB_PERF_G0_MISC_RDY_SHIFT                              16
#define BELL_MISC_DB_PERF_G0_MISC_RDY_MASK                               0x00010000
#define BELL_MISC_DB_PERF_G0_MISC_VLD_SHIFT                              17
#define BELL_MISC_DB_PERF_G0_MISC_VLD_MASK                               0x00020000
#define BELL_MISC_DB_PERF_G0_CP_RDY_SHIFT                                18
#define BELL_MISC_DB_PERF_G0_CP_RDY_MASK                                 0x00040000
#define BELL_MISC_DB_PERF_G0_CP_VLD_SHIFT                                19
#define BELL_MISC_DB_PERF_G0_CP_VLD_MASK                                 0x00080000
#define BELL_MISC_DB_PERF_G1                        0x5004
#define BELL_MISC_DB_PERF_G1_PERF_REQ_CNT_SHIFT                          0
#define BELL_MISC_DB_PERF_G1_PERF_REQ_CNT_MASK                           0x0000ffff
#define BELL_MISC_DB_PERF_G1_PERF_RSP_CNT_SHIFT                          16
#define BELL_MISC_DB_PERF_G1_PERF_RSP_CNT_MASK                           0xffff0000
#define BELL_MISC_TAIL                              0x7000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_misc_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int arb_cycles : 32;
    } reg;
} bell_misc_pi_arb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deb_in_cycle : 32;
    } reg;
} bell_misc_debounce_in_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deb_out_cycle : 32;
    } reg;
} bell_misc_debounce_out_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_cmd   :  4;
        unsigned int misc_pid   :  3;
        unsigned int misc_gid   :  3;
        unsigned int reserved_0 : 22;
    } reg;
} bell_misc_misc_cmd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int flush_cu_mask : 16;
        unsigned int reserved_0    : 16;
    } reg;
} bell_misc_flush_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cache_enable_type :  5;
        unsigned int l0i_op_mode       :  1;
        unsigned int l1b_op_mode       :  1;
        unsigned int l1c_op_mode       :  4;
        unsigned int l2b_op_mode       :  1;
        unsigned int l2c_op_mode       :  3;
        unsigned int l1c_va_base_low   : 17;
    } reg;
} bell_misc_flush_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1c_va_base_high  : 23;
        unsigned int l1c_va_offset_low :  9;
    } reg;
} bell_misc_flush_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1c_va_offset_high :  7;
        unsigned int reserved_0         : 25;
    } reg;
} bell_misc_flush_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                 :  8;
        unsigned int perf_cfg_mode              :  3;
        unsigned int perf_cfg_topctrl_enable    :  1;
        unsigned int perf_cfg_topctrl_group_sel :  4;
        unsigned int perf_cfg_l2_enable         :  1;
        unsigned int perf_cfg_l2_group_sel      :  4;
        unsigned int perf_cfg_cu_enable         :  1;
        unsigned int perf_cfg_cu_group_sel      :  4;
        unsigned int perf_cfg_timestamp_sel     :  1;
        unsigned int reserved_1                 :  5;
    } reg;
} bell_misc_perf_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0         :  1;
        unsigned int perf_cfg_base_addr : 31;
    } reg;
} bell_misc_perf_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cu0_idle   :  1;
        unsigned int cu1_idle   :  1;
        unsigned int cu2_idle   :  1;
        unsigned int cu3_idle   :  1;
        unsigned int npu_idle   :  1;
        unsigned int reserved_0 : 27;
    } reg;
} bell_misc_idle_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timestamp_low : 32;
    } reg;
} bell_misc_npu_time_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timestamp_high : 32;
    } reg;
} bell_misc_npu_time_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int except_info_low : 32;
    } reg;
} bell_misc_except_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int except_info_high : 32;
    } reg;
} bell_misc_except_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timer_done_raw    :  1;
        unsigned int flush_done_raw        :  1;
        unsigned int soft_iso_done_raw     :  1;
        unsigned int perf_sample_done_raw  :  1;
        unsigned int power_switch_done_raw :  1;
        unsigned int except_intr_raw       :  1;
        unsigned int reserved_0            : 26;
    } reg;
} bell_misc_intr_misc_mcu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timer_done_raw    :  1;
        unsigned int flush_done_raw        :  1;
        unsigned int soft_iso_done_raw     :  1;
        unsigned int perf_sample_done_raw  :  1;
        unsigned int power_switch_done_raw :  1;
        unsigned int except_intr_raw       :  1;
        unsigned int reserved_0            : 26;
    } reg;
} bell_misc_intr_misc_mcu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timer_done_mask    :  1;
        unsigned int flush_done_mask        :  1;
        unsigned int soft_iso_done_mask     :  1;
        unsigned int perf_sample_done_mask  :  1;
        unsigned int power_switch_done_mask :  1;
        unsigned int except_intr_mask       :  1;
        unsigned int reserved_0             : 26;
    } reg;
} bell_misc_intr_misc_mcu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_timer_done_status    :  1;
        unsigned int flush_done_status        :  1;
        unsigned int soft_iso_done_status     :  1;
        unsigned int perf_sample_done_status  :  1;
        unsigned int power_switch_done_status :  1;
        unsigned int except_intr_status       :  1;
        unsigned int reserved_0               : 26;
    } reg;
} bell_misc_intr_misc_mcu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_eco_rw_0 : 32;
    } reg;
} bell_misc_misc_eco_rw_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_eco_rw_1 : 32;
    } reg;
} bell_misc_misc_eco_rw_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_eco_ro_0 : 32;
    } reg;
} bell_misc_misc_eco_ro_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_eco_ro_1 : 32;
    } reg;
} bell_misc_misc_eco_ro_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pslverr_cmo :  4;
        unsigned int req_cmo     :  5;
        unsigned int grant_cmo   :  5;
        unsigned int reserved_0  : 18;
    } reg;
} bell_misc_db_cmo_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_misc_cp_req_vld  :  1;
        unsigned int db_misc_cp_req_rdy  :  1;
        unsigned int db_cp_misc_rsp_vld  :  1;
        unsigned int db_cp_misc_rsp_rdy  :  1;
        unsigned int db_misc_l2b_req_vld :  1;
        unsigned int db_misc_l2b_req_rdy :  1;
        unsigned int db_l2b_misc_rsp_vld :  1;
        unsigned int db_l2b_misc_rsp_rdy :  1;
        unsigned int db_cu0_req_vld      :  1;
        unsigned int db_cu0_req_rdy      :  1;
        unsigned int db_cu0_misc_rsp_vld :  1;
        unsigned int db_cu0_misc_rsp_rdy :  1;
        unsigned int db_cu1_req_vld      :  1;
        unsigned int db_cu1_req_rdy      :  1;
        unsigned int db_cu1_misc_rsp_vld :  1;
        unsigned int db_cu1_misc_rsp_rdy :  1;
        unsigned int db_cu2_req_vld      :  1;
        unsigned int db_cu2_req_rdy      :  1;
        unsigned int db_cu2_misc_rsp_vld :  1;
        unsigned int db_cu2_misc_rsp_rdy :  1;
        unsigned int db_cu3_req_vld      :  1;
        unsigned int db_cu3_req_rdy      :  1;
        unsigned int db_cu3_misc_rsp_vld :  1;
        unsigned int db_cu3_misc_rsp_rdy :  1;
        unsigned int db_perf_enc_req_vld :  1;
        unsigned int db_enc_perf_req_rdy :  1;
        unsigned int db_enc_perf_rsp_vld :  1;
        unsigned int db_iso_enc_req_vld  :  1;
        unsigned int db_enc_iso_req_rdy  :  1;
        unsigned int db_enc_iso_rsp_vld  :  1;
        unsigned int db_misc_enc_active  :  1;
        unsigned int reserved_0          :  1;
    } reg;
} bell_misc_db_enc_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cp_req_cnt : 16;
        unsigned int db_cp_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_l2b_req_cnt : 16;
        unsigned int db_l2b_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cu0_req_cnt : 16;
        unsigned int db_cu0_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cu1_req_cnt : 16;
        unsigned int db_cu1_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cu2_req_cnt : 16;
        unsigned int db_cu2_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cu3_req_cnt : 16;
        unsigned int db_cu3_rsp_cnt : 16;
    } reg;
} bell_misc_db_enc_g6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_soft_iso_state       :  3;
        unsigned int db_cu_power_on_mask     :  4;
        unsigned int cmo_engine_idle_raw     :  1;
        unsigned int l2b_harden0_idle_raw    :  1;
        unsigned int l2b_harden1_idle_raw    :  1;
        unsigned int l2c3_idle_raw           :  1;
        unsigned int l2c2_idle_raw           :  1;
        unsigned int l2c1_idle_raw           :  1;
        unsigned int l2c0_idle_raw           :  1;
        unsigned int cu3_idle_raw            :  1;
        unsigned int cu2_idle_raw            :  1;
        unsigned int cu1_idle_raw            :  1;
        unsigned int cu0_idle_raw            :  1;
        unsigned int gd_bd_idle_raw          :  1;
        unsigned int cp_idle_raw             :  1;
        unsigned int top_cub_idle_raw        :  1;
        unsigned int cu3_aa_idle_raw         :  1;
        unsigned int cu2_aa_idle_raw         :  1;
        unsigned int cu1_aa_idle_raw         :  1;
        unsigned int cu0_aa_idle_raw         :  1;
        unsigned int db_soft_iso_ctrl_active :  1;
        unsigned int reserved_0              :  6;
    } reg;
} bell_misc_db_iso_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_cmd_flush_vld     :  1;
        unsigned int db_reg_flush_vld     :  1;
        unsigned int db_flush_onway       :  1;
        unsigned int db_flush_type        :  1;
        unsigned int db_flush_ctrl_active :  1;
        unsigned int reserved_0           : 27;
    } reg;
} bell_misc_db_flush_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_except_ctrl_active :  1;
        unsigned int reserved_0            : 31;
    } reg;
} bell_misc_db_exc_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int db_npu_timer_active :  1;
        unsigned int reserved_0          : 31;
    } reg;
} bell_misc_db_timer_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_aa_cu3_1_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu3_0_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu2_1_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu2_0_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu1_1_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu1_0_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu0_1_wrap_idle_raw       :  1;
        unsigned int ub_aa_cu0_0_wrap_idle_raw       :  1;
        unsigned int ub_aa_l2b3_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2b2_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2b1_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2b0_wrap_idle_raw        :  1;
        unsigned int ub_aa_bell_l2b3_1_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b3_0_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b2_1_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b2_0_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b1_1_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b1_0_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b0_1_wrap_idle_raw :  1;
        unsigned int ub_aa_bell_l2b0_0_wrap_idle_raw :  1;
        unsigned int ub_aa_l2_tbu0_wrap_idle_raw     :  1;
        unsigned int ub_aa_l2_tbu1_wrap_idle_raw     :  1;
        unsigned int ub_aa_l2_tbu2_wrap_idle_raw     :  1;
        unsigned int ub_aa_l2_tbu3_wrap_idle_raw     :  1;
        unsigned int ub_aa_l2c0_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2c1_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2c2_wrap_idle_raw        :  1;
        unsigned int ub_aa_l2c3_wrap_idle_raw        :  1;
        unsigned int ub_aa_bell_l2c0_wrap_idle_raw   :  1;
        unsigned int ub_aa_bell_l2c1_wrap_idle_raw   :  1;
        unsigned int ub_aa_bell_l2c2_wrap_idle_raw   :  1;
        unsigned int ub_aa_bell_l2c3_wrap_idle_raw   :  1;
    } reg;
} bell_misc_db_cub_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_srt_l2c0_0_idle_raw :  1;
        unsigned int ub_srt_l2c0_1_idle_raw :  1;
        unsigned int ub_srt_l2c1_0_idle_raw :  1;
        unsigned int ub_srt_l2c1_1_idle_raw :  1;
        unsigned int ub_srt_l2c2_0_idle_raw :  1;
        unsigned int ub_srt_l2c2_1_idle_raw :  1;
        unsigned int ub_srt_l2c3_0_idle_raw :  1;
        unsigned int ub_srt_l2c3_1_idle_raw :  1;
        unsigned int ub_srt_l2_0_idle_raw   :  1;
        unsigned int ub_srt_l2_1_idle_raw   :  1;
        unsigned int ub_srt_l2_2_idle_raw   :  1;
        unsigned int ub_srt_l2_3_idle_raw   :  1;
        unsigned int ub_rs_idle_bus_raw     : 16;
        unsigned int bell_drt0_idle_raw     :  1;
        unsigned int bell_drt1_idle_raw     :  1;
        unsigned int bell_drt2_idle_raw     :  1;
        unsigned int bell_drt3_idle_raw     :  1;
    } reg;
} bell_misc_db_cub_g1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_state_cur :  3;
        unsigned int cp_rsp_queid   :  4;
        unsigned int cp_rsp_avl     :  1;
        unsigned int sample_fail    :  1;
        unsigned int sample_done    :  1;
        unsigned int done_flag      :  1;
        unsigned int clear_vld      :  1;
        unsigned int dump_vld       :  1;
        unsigned int end_vld        :  1;
        unsigned int start_vld      :  1;
        unsigned int exe_is_misc    :  1;
        unsigned int misc_rdy       :  1;
        unsigned int misc_vld       :  1;
        unsigned int cp_rdy         :  1;
        unsigned int cp_vld         :  1;
        unsigned int reserved_0     : 12;
    } reg;
} bell_misc_db_perf_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_req_cnt : 16;
        unsigned int perf_rsp_cnt : 16;
    } reg;
} bell_misc_db_perf_g1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_misc_tail_t;

#endif
