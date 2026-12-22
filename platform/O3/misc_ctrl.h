/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for misc_ctrl
 *
 */

#ifndef MISC_CTRL_REGIF_H
#define MISC_CTRL_REGIF_H

#define MISC_CTRL_M85_NMI_CTRL                            0x0000
#define MISC_CTRL_M85_NMI_CTRL_M85_NMI_SW_INTR_SHIFT                                 0
#define MISC_CTRL_M85_NMI_CTRL_M85_NMI_SW_INTR_MASK                                  0x00000001
#define MISC_CTRL_M85_NMI_CTRL_M85_WDTINTR_MASK_SHIFT                                1
#define MISC_CTRL_M85_NMI_CTRL_M85_WDTINTR_MASK_MASK                                 0x00000002
#define MISC_CTRL_M85_ACPU_STATE_FLAG                     0x0004
#define MISC_CTRL_VDSP_SW_INTR_CTRL                       0x0008
#define MISC_CTRL_VDSP_SW_INTR_CTRL_VDSP_SW_INTR_SHIFT                               0
#define MISC_CTRL_VDSP_SW_INTR_CTRL_VDSP_SW_INTR_MASK                                0x00000001
#define MISC_CTRL_VDSP_ACPU_STATE_FLAG                    0x000c
#define MISC_CTRL_NPU_TIMESTAMP_L                         0x0010
#define MISC_CTRL_NPU_TIMESTAMP_H                         0x0014
#define MISC_CTRL_CGBYPASS                                0x0018
#define MISC_CTRL_CGBYPASS_CGBYPASS_SHIFT                                            0
#define MISC_CTRL_CGBYPASS_CGBYPASS_MASK                                             0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_m85_nmi_sw_intr  :  1;
        unsigned int misc_ctrl_m85_wdtintr_mask :  1;
        unsigned int reserved_0                 : 30;
    } reg;
}misc_ctrl_m85_nmi_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_m85_acpu_state_flag : 32;
    } reg;
}misc_ctrl_m85_acpu_state_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_vdsp_sw_intr :  1;
        unsigned int reserved_0             : 31;
    } reg;
}misc_ctrl_vdsp_sw_intr_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_vdsp_acpu_state_flag : 32;
    } reg;
}misc_ctrl_vdsp_acpu_state_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_npu_timestamp_l : 32;
    } reg;
}misc_ctrl_npu_timestamp_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int misc_ctrl_npu_timestamp_h : 32;
    } reg;
}misc_ctrl_npu_timestamp_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgbypass   :  1;
        unsigned int reserved_0 : 31;
    } reg;
}misc_ctrl_cgbypass_t;

#endif
