/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for ub_drt
 *
 */

#ifndef UB_DRT_REGIF_H
#define UB_DRT_REGIF_H

#define UB_DRT_DRT_CTRL       0x0000
#define UB_DRT_DRT_CTRL_IN_CKG_BYPASS_SHIFT   0
#define UB_DRT_DRT_CTRL_IN_CKG_BYPASS_MASK    0x00000001
#define UB_DRT_DRT_CTRL_IN_CKG_IDLE_DLY_SHIFT 1
#define UB_DRT_DRT_CTRL_IN_CKG_IDLE_DLY_MASK  0x0000000e
#define UB_DRT_DRT_CTRL_FM_CKG_BYPASS_SHIFT   4
#define UB_DRT_DRT_CTRL_FM_CKG_BYPASS_MASK    0x00000010
#define UB_DRT_DRT_CTRL_FM_CKG_IDLE_DLY_SHIFT 5
#define UB_DRT_DRT_CTRL_FM_CKG_IDLE_DLY_MASK  0x000000e0
#define UB_DRT_DRT_CTRL_OUT_CKG_BYPASS_SHIFT  8
#define UB_DRT_DRT_CTRL_OUT_CKG_BYPASS_MASK   0x00000100
#define UB_DRT_DRT_CTRL_OUT_CKG_IDLE_DLY_SHIFT 9
#define UB_DRT_DRT_CTRL_OUT_CKG_IDLE_DLY_MASK  0x00000e00
#define UB_DRT_DRT_CTRL_TOP_CKG_BYPASS_SHIFT  12
#define UB_DRT_DRT_CTRL_TOP_CKG_BYPASS_MASK   0x00001000
#define UB_DRT_DRT_CTRL_TOP_CKG_IDLE_DLY_SHIFT 13
#define UB_DRT_DRT_CTRL_TOP_CKG_IDLE_DLY_MASK  0x0000e000

typedef union {
    unsigned int val;
    struct {
        unsigned int in_ckg_bypass    :  1;
        unsigned int in_ckg_idle_dly  :  3;
        unsigned int fm_ckg_bypass    :  1;
        unsigned int fm_ckg_idle_dly  :  3;
        unsigned int out_ckg_bypass   :  1;
        unsigned int out_ckg_idle_dly :  3;
        unsigned int top_ckg_bypass   :  1;
        unsigned int top_ckg_idle_dly :  3;
        unsigned int reserved_0       : 16;
    } reg;
} ub_drt_drt_ctrl_t;

#endif
