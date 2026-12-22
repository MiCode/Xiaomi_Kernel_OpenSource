/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for pwm_ctrl
 *
 */

#ifndef __PWM_CTRL_REGIF_H__
#define __PWM_CTRL_REGIF_H__

#define PWM_CTRL_EN_REG                        0x0600
#define PWM_CTRL_EN_REG_SW_RGB3_EN_SHIFT                         0
#define PWM_CTRL_EN_REG_SW_RGB3_EN_MASK                          0x00000001
#define PWM_CTRL_EN_REG_SW_RGB2_EN_SHIFT                         1
#define PWM_CTRL_EN_REG_SW_RGB2_EN_MASK                          0x00000002
#define PWM_CTRL_EN_REG_SW_RGB1_EN_SHIFT                         2
#define PWM_CTRL_EN_REG_SW_RGB1_EN_MASK                          0x00000004
#define PWM_CTRL_MODE_REG                      0x0601
#define PWM_CTRL_MODE_REG_SW_RGB3_MODE_SHIFT                     0
#define PWM_CTRL_MODE_REG_SW_RGB3_MODE_MASK                      0x00000003
#define PWM_CTRL_MODE_REG_SW_RGB2_MODE_SHIFT                     2
#define PWM_CTRL_MODE_REG_SW_RGB2_MODE_MASK                      0x0000000c
#define PWM_CTRL_MODE_REG_SW_RGB1_MODE_SHIFT                     4
#define PWM_CTRL_MODE_REG_SW_RGB1_MODE_MASK                      0x00000030
#define PWM_CTRL_RGB1_PWM_FRE_REG              0x0602
#define PWM_CTRL_RGB1_PWM_FRE_REG_SW_RGB1_PWM_FRE_SHIFT          0
#define PWM_CTRL_RGB1_PWM_FRE_REG_SW_RGB1_PWM_FRE_MASK           0x00000007
#define PWM_CTRL_RGB1_DIMMING_DUTY_REG         0x0603
#define PWM_CTRL_RGB1_DIMMING_DUTY_REG_SW_RGB1_DIMMING_DUTY_SHIFT 0
#define PWM_CTRL_RGB1_DIMMING_DUTY_REG_SW_RGB1_DIMMING_DUTY_MASK  0x0000007f
#define PWM_CTRL_RGBL_TON_TOFF_REG             0x0604
#define PWM_CTRL_RGBL_TON_TOFF_REG_SW_RGB1_TON_SHIFT             0
#define PWM_CTRL_RGBL_TON_TOFF_REG_SW_RGB1_TON_MASK              0x0000000f
#define PWM_CTRL_RGBL_TON_TOFF_REG_SW_RGB1_TOFF_SHIFT            4
#define PWM_CTRL_RGBL_TON_TOFF_REG_SW_RGB1_TOFF_MASK             0x000000f0
#define PWM_CTRL_RGBL_TR1_TR2_REG              0x0605
#define PWM_CTRL_RGBL_TR1_TR2_REG_SW_RGB1_TR2_SHIFT              0
#define PWM_CTRL_RGBL_TR1_TR2_REG_SW_RGB1_TR2_MASK               0x0000000f
#define PWM_CTRL_RGBL_TR1_TR2_REG_SW_RGB1_TR1_SHIFT              4
#define PWM_CTRL_RGBL_TR1_TR2_REG_SW_RGB1_TR1_MASK               0x000000f0
#define PWM_CTRL_RGBL_TF1_TF2_REG              0x0606
#define PWM_CTRL_RGBL_TF1_TF2_REG_SW_RGB1_TF2_SHIFT              0
#define PWM_CTRL_RGBL_TF1_TF2_REG_SW_RGB1_TF2_MASK               0x0000000f
#define PWM_CTRL_RGBL_TF1_TF2_REG_SW_RGB1_TF1_SHIFT              4
#define PWM_CTRL_RGBL_TF1_TF2_REG_SW_RGB1_TF1_MASK               0x000000f0
#define PWM_CTRL_RGB2_PWM_FRE_REG              0x0607
#define PWM_CTRL_RGB2_PWM_FRE_REG_SW_RGB2_PWM_FRE_SHIFT          0
#define PWM_CTRL_RGB2_PWM_FRE_REG_SW_RGB2_PWM_FRE_MASK           0x00000007
#define PWM_CTRL_RGB2_DIMMING_DUTY_REG         0x0608
#define PWM_CTRL_RGB2_DIMMING_DUTY_REG_SW_RGB2_DIMMING_DUTY_SHIFT 0
#define PWM_CTRL_RGB2_DIMMING_DUTY_REG_SW_RGB2_DIMMING_DUTY_MASK  0x0000007f
#define PWM_CTRL_RGB2_TON_TOFF_REG             0x0609
#define PWM_CTRL_RGB2_TON_TOFF_REG_SW_RGB2_TON_SHIFT             0
#define PWM_CTRL_RGB2_TON_TOFF_REG_SW_RGB2_TON_MASK              0x0000000f
#define PWM_CTRL_RGB2_TON_TOFF_REG_SW_RGB2_TOFF_SHIFT            4
#define PWM_CTRL_RGB2_TON_TOFF_REG_SW_RGB2_TOFF_MASK             0x000000f0
#define PWM_CTRL_RGB2_TR1_TR2_REG              0x060a
#define PWM_CTRL_RGB2_TR1_TR2_REG_SW_RGB2_TR2_SHIFT              0
#define PWM_CTRL_RGB2_TR1_TR2_REG_SW_RGB2_TR2_MASK               0x0000000f
#define PWM_CTRL_RGB2_TR1_TR2_REG_SW_RGB2_TR1_SHIFT              4
#define PWM_CTRL_RGB2_TR1_TR2_REG_SW_RGB2_TR1_MASK               0x000000f0
#define PWM_CTRL_RGB2_TF1_TF2_REG              0x060b
#define PWM_CTRL_RGB2_TF1_TF2_REG_SW_RGB2_TF2_SHIFT              0
#define PWM_CTRL_RGB2_TF1_TF2_REG_SW_RGB2_TF2_MASK               0x0000000f
#define PWM_CTRL_RGB2_TF1_TF2_REG_SW_RGB2_TF1_SHIFT              4
#define PWM_CTRL_RGB2_TF1_TF2_REG_SW_RGB2_TF1_MASK               0x000000f0
#define PWM_CTRL_RGB3_PWM_FRE_REG              0x060c
#define PWM_CTRL_RGB3_PWM_FRE_REG_SW_RGB3_PWM_FRE_SHIFT          0
#define PWM_CTRL_RGB3_PWM_FRE_REG_SW_RGB3_PWM_FRE_MASK           0x00000007
#define PWM_CTRL_RGB3_DIMMING_DUTY_REG         0x060d
#define PWM_CTRL_RGB3_DIMMING_DUTY_REG_SW_RGB3_DIMMING_DUTY_SHIFT 0
#define PWM_CTRL_RGB3_DIMMING_DUTY_REG_SW_RGB3_DIMMING_DUTY_MASK  0x0000007f
#define PWM_CTRL_RGB3_TON_TOFF_REG             0x060e
#define PWM_CTRL_RGB3_TON_TOFF_REG_SW_RGB3_TON_SHIFT             0
#define PWM_CTRL_RGB3_TON_TOFF_REG_SW_RGB3_TON_MASK              0x0000000f
#define PWM_CTRL_RGB3_TON_TOFF_REG_SW_RGB3_TOFF_SHIFT            4
#define PWM_CTRL_RGB3_TON_TOFF_REG_SW_RGB3_TOFF_MASK             0x000000f0
#define PWM_CTRL_RGB3_TR1_TR2_REG              0x060f
#define PWM_CTRL_RGB3_TR1_TR2_REG_SW_RGB3_TR2_SHIFT              0
#define PWM_CTRL_RGB3_TR1_TR2_REG_SW_RGB3_TR2_MASK               0x0000000f
#define PWM_CTRL_RGB3_TR1_TR2_REG_SW_RGB3_TR1_SHIFT              4
#define PWM_CTRL_RGB3_TR1_TR2_REG_SW_RGB3_TR1_MASK               0x000000f0
#define PWM_CTRL_RGB3_TF1_TF2_REG              0x0610
#define PWM_CTRL_RGB3_TF1_TF2_REG_SW_RGB3_TF2_SHIFT              0
#define PWM_CTRL_RGB3_TF1_TF2_REG_SW_RGB3_TF2_MASK               0x0000000f
#define PWM_CTRL_RGB3_TF1_TF2_REG_SW_RGB3_TF1_SHIFT              4
#define PWM_CTRL_RGB3_TF1_TF2_REG_SW_RGB3_TF1_MASK               0x000000f0
#define PWM_CTRL_DEBUG1_REG                    0x0611
#define PWM_CTRL_DEBUG2_REG                    0x0612
#define PWM_CTRL_DEBUG3_REG                    0x0613
#define PWM_CTRL_DEBUG4_REG                    0x0614

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_en :  1;
        unsigned int sw_rgb2_en :  1;
        unsigned int sw_rgb1_en :  1;
        unsigned int reserved_0 :  5;
    } reg;
} pwm_ctrl_en_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_mode :  2;
        unsigned int sw_rgb2_mode :  2;
        unsigned int sw_rgb1_mode :  2;
        unsigned int reserved_0   :  2;
    } reg;
} pwm_ctrl_mode_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb1_pwm_fre :  3;
        unsigned int reserved_0      :  5;
    } reg;
} pwm_ctrl_rgb1_pwm_fre_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb1_dimming_duty :  7;
        unsigned int reserved_0           :  1;
    } reg;
} pwm_ctrl_rgb1_dimming_duty_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb1_ton  :  4;
        unsigned int sw_rgb1_toff :  4;
    } reg;
} pwm_ctrl_rgbl_ton_toff_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb1_tr2 :  4;
        unsigned int sw_rgb1_tr1 :  4;
    } reg;
} pwm_ctrl_rgbl_tr1_tr2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb1_tf2 :  4;
        unsigned int sw_rgb1_tf1 :  4;
    } reg;
} pwm_ctrl_rgbl_tf1_tf2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb2_pwm_fre :  3;
        unsigned int reserved_0      :  5;
    } reg;
} pwm_ctrl_rgb2_pwm_fre_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb2_dimming_duty :  7;
        unsigned int reserved_0           :  1;
    } reg;
} pwm_ctrl_rgb2_dimming_duty_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb2_ton  :  4;
        unsigned int sw_rgb2_toff :  4;
    } reg;
} pwm_ctrl_rgb2_ton_toff_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb2_tr2 :  4;
        unsigned int sw_rgb2_tr1 :  4;
    } reg;
} pwm_ctrl_rgb2_tr1_tr2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb2_tf2 :  4;
        unsigned int sw_rgb2_tf1 :  4;
    } reg;
} pwm_ctrl_rgb2_tf1_tf2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_pwm_fre :  3;
        unsigned int reserved_0      :  5;
    } reg;
} pwm_ctrl_rgb3_pwm_fre_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_dimming_duty :  7;
        unsigned int reserved_0           :  1;
    } reg;
} pwm_ctrl_rgb3_dimming_duty_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_ton  :  4;
        unsigned int sw_rgb3_toff :  4;
    } reg;
} pwm_ctrl_rgb3_ton_toff_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_tr2 :  4;
        unsigned int sw_rgb3_tr1 :  4;
    } reg;
} pwm_ctrl_rgb3_tr1_tr2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rgb3_tf2 :  4;
        unsigned int sw_rgb3_tf1 :  4;
    } reg;
} pwm_ctrl_rgb3_tf1_tf2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_ctrl_debug_7_0 :  8;
    } reg;
} pwm_ctrl_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_ctrl_debug_15_8 :  8;
    } reg;
} pwm_ctrl_debug2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_ctrl_debug_23_16 :  8;
    } reg;
} pwm_ctrl_debug3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwm_ctrl_debug_31_24 :  8;
    } reg;
} pwm_ctrl_debug4_reg_t;

#endif
