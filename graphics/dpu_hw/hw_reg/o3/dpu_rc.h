/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_rc
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:25:37
 * author/date  : 2024.8.28/yanglongjun
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_RC_REGIF_H__
#define __DPU_RC_REGIF_H__

#define DPU_RC_REG_DEFAULT_NS       0x0000
#define DPU_RC_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_RC_RELOAD_EN_NS         0x000c
#define DPU_RC_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT  0
#define DPU_RC_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK   0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_RC_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT  1
#define DPU_RC_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK   0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_RC_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT   2
#define DPU_RC_RELOAD_EN_NS_SHADOW_READ_EN_MASK    0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_RC_FORCE_PULSE          0x0014
#define DPU_RC_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT 0 /* force_update_pulse, W1P, 1 bit */
#define DPU_RC_BYPASS_CTRL          0x0040
#define DPU_RC_BYPASS_CTRL_ACRP_BYPASS_SHIFT       0
#define DPU_RC_BYPASS_CTRL_ACRP_BYPASS_MASK        0x00000001 /* ACRP_BYPASS, RW, 1 bit */
#define DPU_RC_FRAME_SIZE           0x0044
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_WIDTH_SHIFT   0
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_WIDTH_MASK    0x00001fff /* ACRP_FRAME_WIDTH, RW, 13 bit */
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_HEIGHT_SHIFT  16
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_HEIGHT_MASK   0x1fff0000 /* ACRP_FRAME_HEIGHT, RW, 13 bit */
#define DPU_RC_WORK_MODE            0x0048
#define DPU_RC_WORK_MODE_ACRP_WHITE_MODE_EN_SHIFT  0
#define DPU_RC_WORK_MODE_ACRP_WHITE_MODE_EN_MASK   0x00000001 /* ACRP_WHITE_MODE_EN, RW, 1 bit */
#define DPU_RC_WORK_MODE_ACRP_SPR_POS_SHIFT        1
#define DPU_RC_WORK_MODE_ACRP_SPR_POS_MASK         0x00000002 /* ACRP_SPR_POS, RW, 1 bit */
#define DPU_RC_WORK_MODE_ACRP_WORK_MODE_SHIFT      2
#define DPU_RC_WORK_MODE_ACRP_WORK_MODE_MASK       0x00000004 /* ACRP_WORK_MODE, RW, 1 bit */
#define DPU_RC_WORK_MODE_ACRP_PIXEL_FORMAT_SHIFT   3
#define DPU_RC_WORK_MODE_ACRP_PIXEL_FORMAT_MASK    0x00000008 /* ACRP_PIXEL_FORMAT, RW, 1 bit */
#define DPU_RC_SETVAL0              0x004c
#define DPU_RC_SETVAL0_ACRP_SETVAL_R_SHIFT         0
#define DPU_RC_SETVAL0_ACRP_SETVAL_R_MASK          0x00000fff /* ACRP_SETVAL_R, RW, 12 bit */
#define DPU_RC_SETVAL0_ACRP_SETVAL_G_SHIFT         16
#define DPU_RC_SETVAL0_ACRP_SETVAL_G_MASK          0x0fff0000 /* ACRP_SETVAL_G, RW, 12 bit */
#define DPU_RC_SETVAL1              0x0050
#define DPU_RC_SETVAL1_ACRP_SETVAL_B_SHIFT         0
#define DPU_RC_SETVAL1_ACRP_SETVAL_B_MASK          0x00000fff /* ACRP_SETVAL_B, RW, 12 bit */
#define DPU_RC_BS_LEN               0x0054
#define DPU_RC_BS_LEN_ACRP_BS_LEN_SHIFT            0
#define DPU_RC_BS_LEN_ACRP_BS_LEN_MASK             0x00ffffff /* ACRP_BS_LEN, RW, 24 bit */



/**
  * @union       dpu_rc_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rc_reg_default_ns_t;
/**
  * @union       dpu_rc_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_rc_reload_en_ns_t;
/**
  * @union       dpu_rc_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_rc_force_pulse_t;
/**
  * @union       dpu_rc_bypass_ctrl_t
  * @address     0x0040
  * @brief       rc bypss/enable control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bypass :  1; /* RW, reset: 0x1, RC bypass\n1'b0 : enable \n1'b1 : bypass */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_rc_bypass_ctrl_t;
/**
  * @union       dpu_rc_frame_size_t
  * @address     0x0044
  * @brief       rc frame width and height
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_frame_width  : 13; /* RW, reset: 0x0000, Frame Width */
        unsigned int reserved_0        :  3; /* NA, Reserved */
        unsigned int acrp_frame_height : 13; /* RW, reset: 0x0000, Frame Height */
        unsigned int reserved_1        :  3; /* NA, reserved */
    } reg;
} dpu_rc_frame_size_t;
/**
  * @union       dpu_rc_work_mode_t
  * @address     0x0048
  * @brief       rc work mode select
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_white_mode_en :  1; /* RW, reset: 0x1, RC white mode enable\n1'b0 ：color mode(RGB三分量的blending系数不同)\n1'b1   ：white mode(RGB三分量的blending系数相同)\n注：ACRP_WHITE_MODE_EN在通路0下默认为0，在通路1下可配0或者1 */
        unsigned int acrp_spr_pos       :  1; /* RW, reset: 0x1, RC 数据通路选择\n1'b0: spr+rc(通路0：先做spr再做rc)\n1'b1: rc+spr(通路1：先做rc再做apr)(O3 只使用通路1)\n(O3不配置) */
        unsigned int acrp_work_mode     :  1; /* RW, reset: 0x0, RC  圆角区处理模式选择\n1’b0 ：bypass mode(对圆角不进行处理)\n1'b1 ：set value mode(对圆角用set_value进行处理) */
        unsigned int acrp_pixel_format  :  1; /* RW, reset: 0x0, RC 数据格式选择\n1'b0 ：delta rgb(通路0)/real rgb(通路1)\n1'b1 ：rgbg(通路0)\n注：REG_ACRP_PIXEL_FORMAT在通路0下可以取0或1，在通路1下默认为0\n(O3不配置) */
        unsigned int reserved_0         : 28; /* NA, reserved */
    } reg;
} dpu_rc_work_mode_t;
/**
  * @union       dpu_rc_setval0_t
  * @address     0x004c
  * @brief       set value r/g
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_r : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的R子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_0    :  4; /* NA, Reserved */
        unsigned int acrp_setval_g : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的G子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_1    :  4; /* NA, reserved */
    } reg;
} dpu_rc_setval0_t;
/**
  * @union       dpu_rc_setval1_t
  * @address     0x0050
  * @brief       set value b
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_b : 12; /* RW, reset: 0x000, 设置圆角区和刘海区的B子像素值(ACRP_WORK_MODE==1'b1时生效) */
        unsigned int reserved_0    : 20; /* NA, reserved */
    } reg;
} dpu_rc_setval1_t;
/**
  * @union       dpu_rc_bs_len_t
  * @address     0x0054
  * @brief       set bitstream length
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bs_len : 24; /* RW, reset: 0x000000, 码流长度，当该值小于实际配置的码流长度时会出错，并上报bs_err中断 */
        unsigned int reserved_0  :  8; /* NA, reserved */
    } reg;
} dpu_rc_bs_len_t;


#endif /* __DPU_RC_REGIF_H__ */
