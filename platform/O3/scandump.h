/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for scandump
 *
 */

#ifndef SCANDUMP_REGIF_H
#define SCANDUMP_REGIF_H

#define SCANDUMP_CTRL                     0x0000
#define SCANDUMP_CTRL_TRIGGER_MASK_SHIFT                0
#define SCANDUMP_CTRL_TRIGGER_MASK_MASK                 0x00000001
#define SCANDUMP_CTRL_MODE_SHIFT                        1
#define SCANDUMP_CTRL_MODE_MASK                         0x00000002
#define SCANDUMP_CTRL_SW_TRIGGER_SHIFT                  2
#define SCANDUMP_CTRL_INTR_MASK_SHIFT                   3
#define SCANDUMP_CTRL_INTR_MASK_MASK                    0x00000008
#define SCANDUMP_CTRL_INTR_CLEAR_SHIFT                  4
#define SCANDUMP_SHIFT_VALUE_INIT         0x0004
#define SCANDUMP_FLAG                     0x0008
#define SCANDUMP_STATE                    0x000c
#define SCANDUMP_STATE_TRIGGER_STATE_SHIFT              0
#define SCANDUMP_STATE_TRIGGER_STATE_MASK               0x00000001
#define SCANDUMP_STATE_SHIFT_STATE_SHIFT                1
#define SCANDUMP_STATE_SHIFT_STATE_MASK                 0x00000002
#define SCANDUMP_STATE_SECURITY_SHIFT                   2
#define SCANDUMP_STATE_SECURITY_MASK                    0x00000004
#define SCANDUMP_STATE_INTR_STATE_SHIFT                 3
#define SCANDUMP_STATE_INTR_STATE_MASK                  0x00000008
#define SCANDUMP_SHIFT_CNT_VALUE          0x0010

typedef union {
    unsigned int val;
    struct {
        unsigned int trigger_mask  :  1;
        unsigned int scandump_mode :  1;
        unsigned int sw_trigger    :  1;
        unsigned int intr_mask     :  1;
        unsigned int intr_clear    :  1;
        unsigned int reserved_0    : 27;
    } reg;
} scandump_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int shift_value_init : 32;
    } reg;
} scandump_shift_value_init_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scandump_flag : 32;
    } reg;
} scandump_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trigger_state     :  1;
        unsigned int shift_state       :  1;
        unsigned int scandump_security :  1;
        unsigned int intr_state        :  1;
        unsigned int reserved_0        : 28;
    } reg;
} scandump_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int shift_cnt_value : 32;
    } reg;
} scandump_shift_cnt_value_t;

#endif
