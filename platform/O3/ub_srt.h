/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for ub_srt
 *
 */

#ifndef __UB_SRT_REGIF_H__
#define __UB_SRT_REGIF_H__

#define UB_SRT_VERSION           0x0000
#define UB_SRT_TAIL              0x3ffc

#define INP_CTRL_BASE_0  0x100
#define INP_CTRL_BASE_1  0x104
#define INP_CTRL_BASE_2  0x108
#define INP_CTRL_BASE_3  0x10c
#define INP_CTRL_BASE_4  0x110
#define INP_CTRL_BASE_5  0x114
#define INP_CTRL_BASE_6  0x118
#define INP_CTRL_BASE_7  0x11c

#define UB_SRT_INP_CTRL_4(base)        base + 0x00
#define UB_SRT_INP_CTRL_4_INP_SFW_SW_EN_4_SHIFT 0
#define UB_SRT_INP_CTRL_4_INP_SFW_SW_EN_4_MASK  0x00000001
#define UB_SRT_INP_CTRL_4_INP_CKG_BYP_4_SHIFT  4
#define UB_SRT_INP_CTRL_4_INP_CKG_BYP_4_MASK   0x00000010
#define UB_SRT_INP_CTRL_4_INP_CKG_DLY_4_SHIFT  5
#define UB_SRT_INP_CTRL_4_INP_CKG_DLY_4_MASK   0x00000060

#define OUTP_CTRL_BASE_0  0x200
#define OUTP_CTRL_BASE_1  0x204
#define OUTP_CTRL_BASE_2  0x208
#define OUTP_CTRL_BASE_3  0x20c
#define OUTP_CTRL_BASE_4  0x210
#define OUTP_CTRL_BASE_5  0x214
#define OUTP_CTRL_BASE_6  0x218
#define OUTP_CTRL_BASE_7  0x21c

#define UB_SRT_OUTP_CTRL_1(base)        base + 0x00
#define UB_SRT_OUTP_CTRL_1_OUTP_SFW_SW_EN_1_SHIFT 0
#define UB_SRT_OUTP_CTRL_1_OUTP_SFW_SW_EN_1_MASK  0x00000001
#define UB_SRT_OUTP_CTRL_1_OUTP_CKG_BYP_1_SHIFT  4
#define UB_SRT_OUTP_CTRL_1_OUTP_CKG_BYP_1_MASK   0x00000010
#define UB_SRT_OUTP_CTRL_1_OUTP_CKG_DLY_1_SHIFT  5
#define UB_SRT_OUTP_CTRL_1_OUTP_CKG_DLY_1_MASK   0x00000060

#define INP_DFX_BASE_0  0x300
#define INP_DFX_BASE_1  0x304
#define INP_DFX_BASE_2  0x308
#define INP_DFX_BASE_3  0x30c
#define INP_DFX_BASE_4  0x310
#define INP_DFX_BASE_5  0x314
#define INP_DFX_BASE_6  0x318
#define INP_DFX_BASE_7  0x31c

#define UB_SRT_INP_DFX_7(base)        base + 0x00

#define OUTP_DFX_BASE_0  0x400
#define OUTP_DFX_BASE_1  0x404
#define OUTP_DFX_BASE_2  0x408
#define OUTP_DFX_BASE_3  0x40c
#define OUTP_DFX_BASE_4  0x410
#define OUTP_DFX_BASE_5  0x414
#define OUTP_DFX_BASE_6  0x418
#define OUTP_DFX_BASE_7  0x41c

#define UB_SRT_OUTP_DFX(base)        base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} ub_srt_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} ub_srt_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inp_sfw_sw_en :  1;
        unsigned int reserved_0    :  3;
        unsigned int inp_ckg_byp   :  1;
        unsigned int inp_ckg_dly   :  2;
        unsigned int reserved_1    : 25;
    } reg;
} ub_srt_inp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int outp_sfw_sw_en :  1;
        unsigned int reserved_0     :  3;
        unsigned int outp_ckg_byp   :  1;
        unsigned int outp_ckg_dly   :  2;
        unsigned int reserved_1     : 25;
    } reg;
} ub_srt_outp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inp_dfx_info : 32;
    } reg;
} ub_srt_inp_dfx_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int outp_dfx_info : 32;
    } reg;
} ub_srt_outp_dfx_t;

#endif
