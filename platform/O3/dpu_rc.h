/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for dpu_rc
 *
 */

#ifndef __DPU_RC_REGIF_H__
#define __DPU_RC_REGIF_H__

#define DPU_RC_REG_DEFAULT_NS       0x0000
#define DPU_RC_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT 0
#define DPU_RC_RELOAD_EN_NS         0x000c
#define DPU_RC_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT  0
#define DPU_RC_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK   0x00000001
#define DPU_RC_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT  1
#define DPU_RC_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK   0x00000002
#define DPU_RC_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT   2
#define DPU_RC_RELOAD_EN_NS_SHADOW_READ_EN_MASK    0x00000004
#define DPU_RC_FORCE_PULSE          0x0014
#define DPU_RC_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT 0
#define DPU_RC_BYPASS_CTRL          0x0040
#define DPU_RC_BYPASS_CTRL_ACRP_BYPASS_SHIFT       0
#define DPU_RC_BYPASS_CTRL_ACRP_BYPASS_MASK        0x00000001
#define DPU_RC_FRAME_SIZE           0x0044
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_WIDTH_SHIFT   0
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_WIDTH_MASK    0x00001fff
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_HEIGHT_SHIFT  16
#define DPU_RC_FRAME_SIZE_ACRP_FRAME_HEIGHT_MASK   0x1fff0000
#define DPU_RC_WORK_MODE            0x0048
#define DPU_RC_WORK_MODE_ACRP_WHITE_MODE_EN_SHIFT  0
#define DPU_RC_WORK_MODE_ACRP_WHITE_MODE_EN_MASK   0x00000001
#define DPU_RC_WORK_MODE_ACRP_SPR_POS_SHIFT        1
#define DPU_RC_WORK_MODE_ACRP_SPR_POS_MASK         0x00000002
#define DPU_RC_WORK_MODE_ACRP_WORK_MODE_SHIFT      2
#define DPU_RC_WORK_MODE_ACRP_WORK_MODE_MASK       0x00000004
#define DPU_RC_WORK_MODE_ACRP_PIXEL_FORMAT_SHIFT   3
#define DPU_RC_WORK_MODE_ACRP_PIXEL_FORMAT_MASK    0x00000008
#define DPU_RC_SETVAL0              0x004c
#define DPU_RC_SETVAL0_ACRP_SETVAL_R_SHIFT         0
#define DPU_RC_SETVAL0_ACRP_SETVAL_R_MASK          0x00000fff
#define DPU_RC_SETVAL0_ACRP_SETVAL_G_SHIFT         16
#define DPU_RC_SETVAL0_ACRP_SETVAL_G_MASK          0x0fff0000
#define DPU_RC_SETVAL1              0x0050
#define DPU_RC_SETVAL1_ACRP_SETVAL_B_SHIFT         0
#define DPU_RC_SETVAL1_ACRP_SETVAL_B_MASK          0x00000fff
#define DPU_RC_BS_LEN               0x0054
#define DPU_RC_BS_LEN_ACRP_BS_LEN_SHIFT            0
#define DPU_RC_BS_LEN_ACRP_BS_LEN_MASK             0x00ffffff

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1;
        unsigned int reserved_0     : 31;
    } reg;
} dpu_rc_reg_default_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1;
        unsigned int vsync_update_en :  1;
        unsigned int shadow_read_en  :  1;
        unsigned int reserved_0      : 29;
    } reg;
} dpu_rc_reload_en_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1;
        unsigned int reserved_0         : 31;
    } reg;
} dpu_rc_force_pulse_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bypass :  1;
        unsigned int reserved_0  : 31;
    } reg;
} dpu_rc_bypass_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_frame_width  : 13;
        unsigned int reserved_0        :  3;
        unsigned int acrp_frame_height : 13;
        unsigned int reserved_1        :  3;
    } reg;
} dpu_rc_frame_size_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_white_mode_en :  1;
        unsigned int acrp_spr_pos       :  1;
        unsigned int acrp_work_mode     :  1;
        unsigned int acrp_pixel_format  :  1;
        unsigned int reserved_0         : 28;
    } reg;
} dpu_rc_work_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_r : 12;
        unsigned int reserved_0    :  4;
        unsigned int acrp_setval_g : 12;
        unsigned int reserved_1    :  4;
    } reg;
} dpu_rc_setval0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_setval_b : 12;
        unsigned int reserved_0    : 20;
    } reg;
} dpu_rc_setval1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acrp_bs_len : 24;
        unsigned int reserved_0  :  8;
    } reg;
} dpu_rc_bs_len_t;

#endif
