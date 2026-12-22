/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cpu_nn_rmt_reg
 *
 */

#ifndef __CPU_NN_RMT_REG_REGIF_H__
#define __CPU_NN_RMT_REG_REGIF_H__

#define CPU_NN_RMT_REG_VERSION                        0x0000
#define CPU_NN_RMT_REG_NN_RMT_CTRL                    0x0004
#define CPU_NN_RMT_REG_NN_RMT_CTRL_RF_NN_RMT_ENABLE_SHIFT 0
#define CPU_NN_RMT_REG_NN_RMT_CTRL_RF_NN_RMT_ENABLE_MASK  0x00000001
#define CPU_NN_RMT_REG_NN_RMT_CTRL_RF_NN_RMT_CLR_SHIFT    1
#define CPU_NN_RMT_REG_NN_RMT_CTRL_RF_NN_RMT_CLR_MASK     0x00000002
#define CPU_NN_RMT_REG_NN_RMT_WT_LENGTH               0x0008
#define CPU_NN_RMT_REG_NN_RMT_WT_LENGTH_RF_WT_LENGTH_SHIFT 0
#define CPU_NN_RMT_REG_NN_RMT_WT_LENGTH_RF_WT_LENGTH_MASK  0x000003ff

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} cpu_nn_rmt_reg_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_nn_rmt_enable :  1;
        unsigned int rf_nn_rmt_clr    :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} cpu_nn_rmt_reg_nn_rmt_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_wt_length : 10;
        unsigned int reserved_0   : 22;
    } reg;
} cpu_nn_rmt_reg_nn_rmt_wt_length_t;

#endif
