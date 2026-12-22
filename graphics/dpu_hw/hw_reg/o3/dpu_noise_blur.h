/*
 * Copyright (C) 2022-2023, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_noise_blur
 *
 * ToolsVersion : reggen v2.0.1 (2024-07-30) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 10MiB
 * GenerateDate : 2024-09-04 16:28:03
 * author/date  : 2024.8.8/haoxiaofei
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef DPU_NOISE_BLUR_REGIF_H
#define DPU_NOISE_BLUR_REGIF_H

#define DPU_NOISE_BLUR_REG_DEFAULT_NS                                         0x0000
#define DPU_NOISE_BLUR_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                                     0 /*reg_default_ns 1bit*/
#define DPU_NOISE_BLUR_REG_DEFAULT_SE                                         0x0004
#define DPU_NOISE_BLUR_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                                     0 /*reg_default_se 1bit*/
#define DPU_NOISE_BLUR_ICG_OVERRIDE                                           0x0008
#define DPU_NOISE_BLUR_ICG_OVERRIDE_ICG_OVERRIDE_SHIFT                                         0
#define DPU_NOISE_BLUR_ICG_OVERRIDE_ICG_OVERRIDE_MASK                                          0x00000001 /* icg_override, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_NS                                           0x000c
#define DPU_NOISE_BLUR_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                                      0
#define DPU_NOISE_BLUR_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                                       0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                                      1
#define DPU_NOISE_BLUR_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                                       0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                                       2
#define DPU_NOISE_BLUR_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                        0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_SE                                           0x0010
#define DPU_NOISE_BLUR_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                                   0
#define DPU_NOISE_BLUR_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                                    0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                                   1
#define DPU_NOISE_BLUR_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                                    0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_NOISE_BLUR_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                                    2
#define DPU_NOISE_BLUR_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                                     0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_NOISE_BLUR_FORCE_PULSE                                            0x0014
#define DPU_NOISE_BLUR_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                                    0 /*force_update_pulse 1bit*/
#define DPU_NOISE_BLUR_FORCE_PULSE_SE                                         0x0018
#define DPU_NOISE_BLUR_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                              0 /*force_update_pulse_se 1bit*/
#define DPU_NOISE_BLUR_SECU_EN_REG                                            0x001c
#define DPU_NOISE_BLUR_SECU_EN_REG_SECU_EN_SHIFT                                               0
#define DPU_NOISE_BLUR_SECU_EN_REG_SECU_EN_MASK                                                0x00000001 /* secu_en, RW, 1 bit */
#define DPU_NOISE_BLUR_MEM_LP_EN_REG                                          0x0020
#define DPU_NOISE_BLUR_MEM_LP_EN_REG_MEM_LP_EN_SHIFT                                           0
#define DPU_NOISE_BLUR_MEM_LP_EN_REG_MEM_LP_EN_MASK                                            0x00000001 /* mem_lp_en, RW, 1 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ENABLE                                  0x0040
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ENABLE_ENABLE_SHIFT                                      0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ENABLE_ENABLE_MASK                                       0x00000001 /* enable, RW, 1 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INPUT_WID_HEI                           0x0048
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INPUT_WID_HEI_INPUT_WIDTH_SHIFT                          0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INPUT_WID_HEI_INPUT_WIDTH_MASK                           0x00000fff /* input_width, RW, 12 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INPUT_WID_HEI_INPUT_HEIGHT_SHIFT                         12
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INPUT_WID_HEI_INPUT_HEIGHT_MASK                          0x01fff000 /* input_height, RW, 13 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_MONO_MODE                               0x004c
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_MONO_MODE_MONO_MODE_SHIFT                                0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_MONO_MODE_MONO_MODE_MASK                                 0x00000001 /* mono_mode, RW, 1 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GAUSS_MODE                              0x0050
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GAUSS_MODE_GAUSS_MODE_SHIFT                              0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GAUSS_MODE_GAUSS_MODE_MASK                               0x00000001 /* gauss_mode, RW, 1 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INIT_SEED                               0x0054
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INIT_SEED_INIT_SEED_SHIFT                                0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_INIT_SEED_INIT_SEED_MASK                                 0x0007ffff /* init_seed, RW, 19 bit */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GRAIN_STRENGTH                          0x0058
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GRAIN_STRENGTH_GRAIN_STRENGTH_SHIFT                      0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_GRAIN_STRENGTH_GRAIN_STRENGTH_MASK                       0x00000007 /* grain_strength, RW, 3 bit */


/* part 'NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL' declare --> */
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_0   0x5c
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_1   0x60
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_2   0x64
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_3   0x68
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_4   0x6c
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_5   0x70
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_6   0x74
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_7   0x78
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_8   0x7c
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_9   0x80
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_10  0x84
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_11  0x88
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_12  0x8c
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_13  0x90
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_14  0x94
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_15  0x98
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_16  0x9c
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_17  0xa0
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_18  0xa4
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_19  0xa8
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_20  0xac
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_21  0xb0
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_22  0xb4
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_23  0xb8
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_24  0xbc
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_25  0xc0
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_26  0xc4
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_27  0xc8
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_28  0xcc
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_29  0xd0
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_30  0xd4
#define NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_BASE_31  0xd8
/* part 'NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL' defines */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_4(base)                base + 0x00
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_4_ARRAY_Y_GRAIN_CONTROL_4_SHIFT 0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL_4_ARRAY_Y_GRAIN_CONTROL_4_MASK  0x000000ff /* array_y_grain_control_4, RW, 8 bit */
/* <--- part 'NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL' declare */

/* part 'NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL' declare --> */
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_0   0xdc
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_1   0xe0
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_2   0xe4
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_3   0xe8
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_4   0xec
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_5   0xf0
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_6   0xf4
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_7   0xf8
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_8   0xfc
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_9   0x100
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_10  0x104
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_11  0x108
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_12  0x10c
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_13  0x110
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_14  0x114
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_15  0x118
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_16  0x11c
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_17  0x120
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_18  0x124
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_19  0x128
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_20  0x12c
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_21  0x130
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_22  0x134
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_23  0x138
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_24  0x13c
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_25  0x140
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_26  0x144
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_27  0x148
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_28  0x14c
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_29  0x150
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_30  0x154
#define NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_BASE_31  0x158
/* part 'NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL' defines */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_23(base)                base + 0x00
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_23_ARRAY_CB_GRAIN_CONTROL_23_SHIFT 0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL_23_ARRAY_CB_GRAIN_CONTROL_23_MASK  0x000000ff /* array_cb_grain_control_23, RW, 8 bit */
/* <--- part 'NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL' declare */

/* part 'NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL' declare --> */
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_0   0x15c
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_1   0x160
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_2   0x164
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_3   0x168
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_4   0x16c
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_5   0x170
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_6   0x174
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_7   0x178
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_8   0x17c
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_9   0x180
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_10  0x184
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_11  0x188
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_12  0x18c
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_13  0x190
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_14  0x194
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_15  0x198
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_16  0x19c
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_17  0x1a0
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_18  0x1a4
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_19  0x1a8
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_20  0x1ac
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_21  0x1b0
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_22  0x1b4
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_23  0x1b8
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_24  0x1bc
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_25  0x1c0
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_26  0x1c4
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_27  0x1c8
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_28  0x1cc
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_29  0x1d0
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_30  0x1d4
#define NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_BASE_31  0x1d8
/* part 'NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL' defines */
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_4(base)                base + 0x00
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_4_ARRAY_CR_GRAIN_CONTROL_4_SHIFT 0
#define DPU_NOISE_BLUR_NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL_4_ARRAY_CR_GRAIN_CONTROL_4_MASK  0x000000ff /* array_cr_grain_control_4, RW, 8 bit */
/* <--- part 'NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL' declare */


/**
  * @union       dpu_noise_blur_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_reg_default_ns_t;
/**
  * @union       dpu_noise_blur_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_reg_default_se_t;
/**
  * @union       dpu_noise_blur_icg_override_t
  * @address     0x0008
  * @brief       icg override
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int icg_override :  1; /* RW, reset: 0x0, hw icg disable */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_icg_override_t;
/**
  * @union       dpu_noise_blur_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_noise_blur_reload_en_ns_t;
/**
  * @union       dpu_noise_blur_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_noise_blur_reload_en_se_t;
/**
  * @union       dpu_noise_blur_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_force_pulse_t;
/**
  * @union       dpu_noise_blur_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_force_pulse_se_t;
/**
  * @union       dpu_noise_blur_secu_en_reg_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_secu_en_reg_t;
/**
  * @union       dpu_noise_blur_mem_lp_en_reg_t
  * @address     0x0020
  * @brief       memory lowpower enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mem_lp_en  :  1; /* RW, reset: 0x0, memory lowpower enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_mem_lp_en_reg_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_enable_t
  * @address     0x0040
  * @brief       noise_blur enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, noise blur enable signal */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_enable_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_input_wid_hei_t
  * @address     0x0048
  * @brief       noise blur input width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int input_width  : 12; /* RW, reset: 0x000, input image width */
        unsigned int input_height : 13; /* RW, reset: 0x0000, input image height */
        unsigned int reserved_0   :  7; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_input_wid_hei_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_mono_mode_t
  * @address     0x004c
  * @brief       noise blur mono_mode cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mono_mode  :  1; /* RW, reset: 0x0, noise blur mono_mode cfg info */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_mono_mode_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_gauss_mode_t
  * @address     0x0050
  * @brief       noise blur gauss_mode cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gauss_mode :  1; /* RW, reset: 0x1, noise blur gauss_mode cfg info */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_gauss_mode_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_init_seed_t
  * @address     0x0054
  * @brief       noise blur init_seed cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int init_seed  : 19; /* RW, reset: 0x00000, noise blur init_seed cfg info */
        unsigned int reserved_0 : 13; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_init_seed_t;
/**
  * @union       dpu_noise_blur_noise_blur_reg_grain_strength_t
  * @address     0x0058
  * @brief       noise blur grain_strength cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int grain_strength :  3; /* RW, reset: 0x3, noise blur grain_strength cfg info */
        unsigned int reserved_0     : 29; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_grain_strength_t;

/*part 'NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL' start --> */
/**
  * @union       dpu_noise_blur_noise_blur_reg_array_y_grain_control_t
  * @address     0x005c
  * @brief       noise blur array_y_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_y_grain_control :  8; /* RW, reset: 0xff, noise blur array_y_grain_control cfg info */
        unsigned int reserved_0            : 24; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_array_y_grain_control_t;
/*<-- part 'NOISE_BLUR_REG_ARRAY_Y_GRAIN_CONTROL' end*/

/*part 'NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL' start --> */
/**
  * @union       dpu_noise_blur_noise_blur_reg_array_cb_grain_control_t
  * @address     0x00dc
  * @brief       noise blur array_cb_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_cb_grain_control :  8; /* RW, reset: 0xff, noise blur array_cb_grain_control cfg info */
        unsigned int reserved_0             : 24; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_array_cb_grain_control_t;
/*<-- part 'NOISE_BLUR_REG_ARRAY_CB_GRAIN_CONTROL' end*/

/*part 'NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL' start --> */
/**
  * @union       dpu_noise_blur_noise_blur_reg_array_cr_grain_control_t
  * @address     0x015c
  * @brief       noise blur array_cr_grain_control cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_cr_grain_control :  8; /* RW, reset: 0xff, noise blur array_cr_grain_control cfg info */
        unsigned int reserved_0             : 24; /* NA, reserved */
    } reg;
} dpu_noise_blur_noise_blur_reg_array_cr_grain_control_t;
/*<-- part 'NOISE_BLUR_REG_ARRAY_CR_GRAIN_CONTROL' end*/

#endif /* DPU_NOISE_BLUR_REGIF_H */
