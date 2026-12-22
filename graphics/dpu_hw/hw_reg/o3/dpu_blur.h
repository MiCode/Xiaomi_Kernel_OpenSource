/*
 * Copyright (C) 2022-2023, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_blur
 *
 * ToolsVersion : reggen v2.0.1 (2024-07-30) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 10MiB
 * GenerateDate : 2024-09-04 16:26:03
 * author/date  : 2024.2.28/xiaojie3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef DPU_BLUR_REGIF_H
#define DPU_BLUR_REGIF_H

#define DPU_BLUR_REG_DEFAULT_NS                  0x0000
#define DPU_BLUR_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT         0 /*reg_default_ns 1bit*/
#define DPU_BLUR_REG_DEFAULT_SE                  0x0004
#define DPU_BLUR_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT         0 /*reg_default_se 1bit*/
#define DPU_BLUR_ICG_OVERRIDE                    0x0008
#define DPU_BLUR_ICG_OVERRIDE_ICG_OVERRIDE_SHIFT             0
#define DPU_BLUR_ICG_OVERRIDE_ICG_OVERRIDE_MASK              0x00000001 /* icg_override, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_NS                    0x000c
#define DPU_BLUR_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT          0
#define DPU_BLUR_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK           0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT          1
#define DPU_BLUR_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK           0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT           2
#define DPU_BLUR_RELOAD_EN_NS_SHADOW_READ_EN_MASK            0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_SE                    0x0010
#define DPU_BLUR_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT       0
#define DPU_BLUR_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK        0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT       1
#define DPU_BLUR_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK        0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_BLUR_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT        2
#define DPU_BLUR_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK         0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_BLUR_FORCE_PULSE                     0x0014
#define DPU_BLUR_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT        0 /*force_update_pulse 1bit*/
#define DPU_BLUR_FORCE_PULSE_SE                  0x0018
#define DPU_BLUR_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT  0 /*force_update_pulse_se 1bit*/
#define DPU_BLUR_SECU_EN_REG                     0x001c
#define DPU_BLUR_SECU_EN_REG_SECU_EN_SHIFT                   0
#define DPU_BLUR_SECU_EN_REG_SECU_EN_MASK                    0x00000001 /* secu_en, RW, 1 bit */
#define DPU_BLUR_MEM_LP_EN_REG                   0x0020
#define DPU_BLUR_MEM_LP_EN_REG_MEM_LP_EN_SHIFT               0
#define DPU_BLUR_MEM_LP_EN_REG_MEM_LP_EN_MASK                0x00000001 /* mem_lp_en, RW, 1 bit */
#define DPU_BLUR_BLUR_REG_ENABLE                 0x0040
#define DPU_BLUR_BLUR_REG_ENABLE_ENABLE_SHIFT                0
#define DPU_BLUR_BLUR_REG_ENABLE_ENABLE_MASK                 0x00000001 /* enable, RW, 1 bit */
#define DPU_BLUR_BLUR_REG_INPUT_WID_HEI          0x0048
#define DPU_BLUR_BLUR_REG_INPUT_WID_HEI_INPUT_WIDTH_SHIFT    0
#define DPU_BLUR_BLUR_REG_INPUT_WID_HEI_INPUT_WIDTH_MASK     0x00000fff /* input_width, RW, 12 bit */
#define DPU_BLUR_BLUR_REG_INPUT_WID_HEI_INPUT_HEIGHT_SHIFT   12
#define DPU_BLUR_BLUR_REG_INPUT_WID_HEI_INPUT_HEIGHT_MASK    0x00fff000 /* input_height, RW, 12 bit */


/* part 'BLUR_REG_ARRAY_WEIGHT' declare --> */
#define BLUR_REG_ARRAY_WEIGHT_BASE_0  0x4c
#define BLUR_REG_ARRAY_WEIGHT_BASE_1  0x50
#define BLUR_REG_ARRAY_WEIGHT_BASE_2  0x54
#define BLUR_REG_ARRAY_WEIGHT_BASE_3  0x58
#define BLUR_REG_ARRAY_WEIGHT_BASE_4  0x5c
#define BLUR_REG_ARRAY_WEIGHT_BASE_5  0x60
#define BLUR_REG_ARRAY_WEIGHT_BASE_6  0x64
/* part 'BLUR_REG_ARRAY_WEIGHT' defines */
#define DPU_BLUR_BLUR_REG_ARRAY_WEIGHT_4(base)          base + 0x00
#define DPU_BLUR_BLUR_REG_ARRAY_WEIGHT_4_ARRAY_WEIGHT_4_SHIFT 0
#define DPU_BLUR_BLUR_REG_ARRAY_WEIGHT_4_ARRAY_WEIGHT_4_MASK  0x0000ffff /* array_weight_4, RW, 16 bit */
/* <--- part 'BLUR_REG_ARRAY_WEIGHT' declare */

/* part 'BLUR_REG_ARRAY_OFFSET' declare --> */
#define BLUR_REG_ARRAY_OFFSET_BASE_0  0x68
#define BLUR_REG_ARRAY_OFFSET_BASE_1  0x6c
#define BLUR_REG_ARRAY_OFFSET_BASE_2  0x70
#define BLUR_REG_ARRAY_OFFSET_BASE_3  0x74
#define BLUR_REG_ARRAY_OFFSET_BASE_4  0x78
#define BLUR_REG_ARRAY_OFFSET_BASE_5  0x7c
#define BLUR_REG_ARRAY_OFFSET_BASE_6  0x80
/* part 'BLUR_REG_ARRAY_OFFSET' defines */
#define DPU_BLUR_BLUR_REG_ARRAY_OFFSET_2(base)          base + 0x00
#define DPU_BLUR_BLUR_REG_ARRAY_OFFSET_2_ARRAY_OFFSET_2_SHIFT 0
#define DPU_BLUR_BLUR_REG_ARRAY_OFFSET_2_ARRAY_OFFSET_2_MASK  0x0000ffff /* array_offset_2, RW, 16 bit */
/* <--- part 'BLUR_REG_ARRAY_OFFSET' declare */


/**
  * @union       dpu_blur_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_blur_reg_default_ns_t;
/**
  * @union       dpu_blur_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_blur_reg_default_se_t;
/**
  * @union       dpu_blur_icg_override_t
  * @address     0x0008
  * @brief       icg override
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int icg_override :  1; /* RW, reset: 0x0, hw icg disable */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_blur_icg_override_t;
/**
  * @union       dpu_blur_reload_en_ns_t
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
} dpu_blur_reload_en_ns_t;
/**
  * @union       dpu_blur_reload_en_se_t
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
} dpu_blur_reload_en_se_t;
/**
  * @union       dpu_blur_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_blur_force_pulse_t;
/**
  * @union       dpu_blur_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_blur_force_pulse_se_t;
/**
  * @union       dpu_blur_secu_en_reg_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_blur_secu_en_reg_t;
/**
  * @union       dpu_blur_mem_lp_en_reg_t
  * @address     0x0020
  * @brief       memory lowpower enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mem_lp_en  :  1; /* RW, reset: 0x0, memory lowpower enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_blur_mem_lp_en_reg_t;
/**
  * @union       dpu_blur_blur_reg_enable_t
  * @address     0x0040
  * @brief       blur enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, blur enable signal */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_blur_blur_reg_enable_t;
/**
  * @union       dpu_blur_blur_reg_input_wid_hei_t
  * @address     0x0048
  * @brief       blur input width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int input_width  : 12; /* RW, reset: 0x000, input image width */
        unsigned int input_height : 12; /* RW, reset: 0x000, input image height */
        unsigned int reserved_0   :  8; /* NA, reserved */
    } reg;
} dpu_blur_blur_reg_input_wid_hei_t;

/*part 'BLUR_REG_ARRAY_WEIGHT' start --> */
/**
  * @union       dpu_blur_blur_reg_array_weight_t
  * @address     0x004c
  * @brief       blur input cfg array weight
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_weight : 16; /* RW, reset: 0x0000, blur input cfg array weight */
        unsigned int reserved_0   : 16; /* NA, reserved */
    } reg;
} dpu_blur_blur_reg_array_weight_t;
/*<-- part 'BLUR_REG_ARRAY_WEIGHT' end*/

/*part 'BLUR_REG_ARRAY_OFFSET' start --> */
/**
  * @union       dpu_blur_blur_reg_array_offset_t
  * @address     0x0068
  * @brief       blur input cfg array offset
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_offset : 16; /* RW, reset: 0x0000, blur input cfg array offset */
        unsigned int reserved_0   : 16; /* NA, reserved */
    } reg;
} dpu_blur_blur_reg_array_offset_t;
/*<-- part 'BLUR_REG_ARRAY_OFFSET' end*/

#endif /* DPU_BLUR_REGIF_H */
