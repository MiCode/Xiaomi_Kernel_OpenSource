/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cpu_smg_reg
 *
 */

#ifndef __CPU_SMG_REG_REGIF_H__
#define __CPU_SMG_REG_REGIF_H__

#define CPU_SMG_REG_VERSION                             0x0000
#define CPU_SMG_REG_SMG_CTRL                            0x0004
#define CPU_SMG_REG_SMG_CTRL_RF_SMG_EVTCNT_EN_SHIFT                       0
#define CPU_SMG_REG_SMG_CTRL_RF_SMG_EVTCNT_EN_MASK                        0x000003ff
#define CPU_SMG_REG_SMG_CNT0                            0x0200
#define CPU_SMG_REG_SMG_CNT1                            0x0204
#define CPU_SMG_REG_SMG_CNT2                            0x0208
#define CPU_SMG_REG_SMG_CNT3                            0x020c
#define CPU_SMG_REG_SMG_CNT4                            0x0210
#define CPU_SMG_REG_SMG_CNT5                            0x0214
#define CPU_SMG_REG_SMG_CNT6                            0x0218
#define CPU_SMG_REG_SMG_CNT7                            0x021c
#define CPU_SMG_REG_SMG_CNT8                            0x0220
#define CPU_SMG_REG_SMG_CNT9                            0x0224
#define CPU_SMG_REG_PMU_EVT_PARTID_FILTER_EN            0x0400
#define CPU_SMG_REG_PMU_EVT_PARTID_FILTER_EN_RF_PMU_PARTID_FILTER_EN_SHIFT 0
#define CPU_SMG_REG_PMU_EVT_PARTID_FILTER_EN_RF_PMU_PARTID_FILTER_EN_MASK  0x7fffffff
#define CPU_SMG_REG_EVT0_7_PARTID                       0x0404
#define CPU_SMG_REG_EVT8_15_PARTID                      0x0408
#define CPU_SMG_REG_EVT16_23_PARTID                     0x040c
#define CPU_SMG_REG_EVT24_31_PARTID                     0x0410

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} cpu_smg_reg_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_smg_evtcnt_en : 10;
        unsigned int reserved_0       : 22;
    } reg;
} cpu_smg_reg_smg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt21_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt22_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt23_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt24_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt25_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt26_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt27_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt28_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt29_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcnt30_value : 32;
    } reg;
} cpu_smg_reg_smg_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter_en : 31;
        unsigned int reserved_0              :  1;
    } reg;
} cpu_smg_reg_pmu_evt_partid_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter0_evtcnt : 32;
    } reg;
} cpu_smg_reg_evt0_7_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter1_evtcnt : 32;
    } reg;
} cpu_smg_reg_evt8_15_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter2_evtcnt : 32;
    } reg;
} cpu_smg_reg_evt16_23_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter3_evtcnt : 32;
    } reg;
} cpu_smg_reg_evt24_31_partid_t;

#endif
