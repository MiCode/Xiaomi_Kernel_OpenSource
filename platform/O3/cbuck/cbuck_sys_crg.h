/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for sys_crg
 *
 */

#ifndef __CBUCK_SYS_CRG_REGIF_H
#define __CBUCK_SYS_CRG_REGIF_H

#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0        0x0400
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SYSCTRL_CLK_BYP_SHIFT  0
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SYSCTRL_CLK_BYP_MASK   0x00000001
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SYSCFG_CLK_BYP_SHIFT   1
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SYSCFG_CLK_BYP_MASK    0x00000002
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_OTPCTRL_CLK_BYP_SHIFT  2
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_OTPCTRL_CLK_BYP_MASK   0x00000004
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_OTPCFG_CLK_BYP_SHIFT   3
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_OTPCFG_CLK_BYP_MASK    0x00000008
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_INTFPROC_CLK_BYP_SHIFT 4
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_INTFPROC_CLK_BYP_MASK  0x00000010
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_INTFCFG_CLK_BYP_SHIFT  5
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_INTFCFG_CLK_BYP_MASK   0x00000020
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SPMI_PER_CLK_BYP_SHIFT 6
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SPMI_PER_CLK_BYP_MASK  0x00000040
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SPMI_160K_CLK_BYP_SHIFT 7
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_0_SW_SPMI_160K_CLK_BYP_MASK  0x00000080
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1        0x0401
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B1_CLK_BYP_SHIFT 0
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B1_CLK_BYP_MASK  0x00000001
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B2_CLK_BYP_SHIFT 1
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B2_CLK_BYP_MASK  0x00000002
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B3_CLK_BYP_SHIFT 2
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B3_CLK_BYP_MASK  0x00000004
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B4_CLK_BYP_SHIFT 3
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B4_CLK_BYP_MASK  0x00000008
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B5_CLK_BYP_SHIFT 4
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B5_CLK_BYP_MASK  0x00000010
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B6_CLK_BYP_SHIFT 5
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCTRL_B6_CLK_BYP_MASK  0x00000020
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCFG_CLK_BYP_SHIFT    6
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_VRCFG_CLK_BYP_MASK     0x00000040
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_INNERBUS_CLK_BYP_SHIFT 7
#define CBUCK_SYS_CRG_ICG_BYPASS_REG_1_SW_INNERBUS_CLK_BYP_MASK  0x00000080
#define CBUCK_SYS_CRG_CRG_CONFIG_0            0x0402
#define CBUCK_SYS_CRG_CRG_CONFIG_0_SW_CLK_SPMI_PER_DIV_SHIFT     0
#define CBUCK_SYS_CRG_CRG_CONFIG_0_SW_CLK_SPMI_PER_DIV_MASK      0x0000000f
#define CBUCK_SYS_CRG_CRG_DEBUG_0             0x0403
#define CBUCK_SYS_CRG_CRG_DEBUG_1             0x0404

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_sysctrl_clk_byp   :  1;
        unsigned int sw_syscfg_clk_byp    :  1;
        unsigned int sw_otpctrl_clk_byp   :  1;
        unsigned int sw_otpcfg_clk_byp    :  1;
        unsigned int sw_intfproc_clk_byp  :  1;
        unsigned int sw_intfcfg_clk_byp   :  1;
        unsigned int sw_spmi_per_clk_byp  :  1;
        unsigned int sw_spmi_160k_clk_byp :  1;
    } reg;
} cbuck_sys_crg_icg_bypass_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_vrctrl_b1_clk_byp :  1;
        unsigned int sw_vrctrl_b2_clk_byp :  1;
        unsigned int sw_vrctrl_b3_clk_byp :  1;
        unsigned int sw_vrctrl_b4_clk_byp :  1;
        unsigned int sw_vrctrl_b5_clk_byp :  1;
        unsigned int sw_vrctrl_b6_clk_byp :  1;
        unsigned int sw_vrcfg_clk_byp     :  1;
        unsigned int sw_innerbus_clk_byp  :  1;
    } reg;
} cbuck_sys_crg_icg_bypass_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_clk_spmi_per_div :  4;
        unsigned int reserved_0          :  4;
    } reg;
} cbuck_sys_crg_crg_config_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_0 :  8;
    } reg;
} cbuck_sys_crg_crg_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_1 :  8;
    } reg;
} cbuck_sys_crg_crg_debug_1_t;

#endif
