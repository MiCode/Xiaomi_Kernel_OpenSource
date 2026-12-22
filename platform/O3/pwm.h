/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for pwm
 *
 */

#ifndef __PWM_REGIF_H__
#define __PWM_REGIF_H__

#define PWM_CTRL                   0x0000
#define PWM_CTRL_EN_SHIFT                                0
#define PWM_CTRL_EN_MASK                                 0x00000001
#define PWM_CTRL_LEV_SHIFT                               1
#define PWM_CTRL_LEV_MASK                                0x00000002
#define PWM_CTRL_IRC_MODE_SHIFT                          2
#define PWM_CTRL_IRC_MODE_MASK                           0x00000004
#define PWM_PERIOD                 0x0004
#define PWM_PERIOD_PERIOD_SHIFT                          0
#define PWM_PERIOD_PERIOD_MASK                           0x003fffff
#define PWM_STEP                   0x0008
#define PWM_STEP_STEP_PERIOD_SHIFT                       0
#define PWM_STEP_STEP_PERIOD_MASK                        0x0000ffff
#define PWM_PULSE_WIDTH            0x000c
#define PWM_PULSE_WIDTH_PULSE_WIDTH_VALUE_SHIFT          0
#define PWM_PULSE_WIDTH_PULSE_WIDTH_VALUE_MASK           0x00003fff
#define PWM_TX_LEVEL               0x0010
#define PWM_TX_LEVEL_AF_LEVEL_SHIFT                      0
#define PWM_TX_LEVEL_AF_LEVEL_MASK                       0x00000007
#define PWM_TX_DATA                0x0014
#define PWM_INTR_INT_RAW           0x1000
#define PWM_INTR_INT_RAW_DMA_INTR_RAW_SHIFT              0
#define PWM_INTR_INT_FORCE         0x1004
#define PWM_INTR_INT_FORCE_DMA_INTR_RAW_SHIFT            0
#define PWM_INTR_INT_MASK          0x1008
#define PWM_INTR_INT_MASK_DMA_INTR_MASK_SHIFT            0
#define PWM_INTR_INT_MASK_DMA_INTR_MASK_MASK             0x00000001
#define PWM_INTR_INT_STATUS        0x100c
#define PWM_INTR_INT_STATUS_DMA_INTR_STATUS_SHIFT        0
#define PWM_INTR_INT_STATUS_DMA_INTR_STATUS_MASK         0x00000001
#define PWM_VERSION_TAIL           0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_en     :  1;
        unsigned int pwm_lev    :  1;
        unsigned int irc_mode   :  1;
        unsigned int reserved_0 : 29;
    } reg;
} pwm_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_period : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pwm_period_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int step_period : 16;
        unsigned int reserved_0  : 16;
    } reg;
} pwm_step_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pulse_width_value : 14;
        unsigned int reserved_0        : 18;
    } reg;
} pwm_pulse_width_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level   :  3;
        unsigned int reserved_0 : 29;
    } reg;
} pwm_tx_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tx_data    : 32;
    } reg;
} pwm_tx_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_dma_intr_raw :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pwm_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_dma_intr_raw :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pwm_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_dma_intr_mask :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pwm_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_dma_intr_status :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pwm_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tail : 32;
    } reg;
} pwm_version_tail_t;

#endif
