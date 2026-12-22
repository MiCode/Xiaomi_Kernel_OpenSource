/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for sys_crg
 *
 */

#ifndef __SYS_CRG_REGIF_H__
#define __SYS_CRG_REGIF_H__

#define SYS_CRG_CRG_CONFIG1            0x0000
#define SYS_CRG_CRG_CONFIG1_SW_CRG_ADC_CLKSEL_SHIFT      0
#define SYS_CRG_CRG_CONFIG1_SW_CRG_ADC_CLKSEL_MASK       0x00000001
#define SYS_CRG_CRG_CONFIG3_2          0x0001
#define SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO2_EN_SHIFT      0
#define SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO2_EN_MASK       0x00000001
#define SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO3_EN_SHIFT      1
#define SYS_CRG_CRG_CONFIG3_2_SW_CRG_32KO3_EN_MASK       0x00000002
#define SYS_CRG_CRG_CONFIG9            0x0002
#define SYS_CRG_CRG_CONFIG9_SW_RTCCAL_CLK_BYP_SHIFT      0
#define SYS_CRG_CRG_CONFIG9_SW_RTCCAL_CLK_BYP_MASK       0x00000001
#define SYS_CRG_CRG_CONFIG9_SW_RTCCTRL_CLK_BYP_SHIFT     1
#define SYS_CRG_CRG_CONFIG9_SW_RTCCTRL_CLK_BYP_MASK      0x00000002
#define SYS_CRG_CRG_CONFIG9_SW_COUL2_CLK_BYP_SHIFT       2
#define SYS_CRG_CRG_CONFIG9_SW_COUL2_CLK_BYP_MASK        0x00000004
#define SYS_CRG_CRG_CONFIG9_SW_COUL1_CLK_BYP_SHIFT       3
#define SYS_CRG_CRG_CONFIG9_SW_COUL1_CLK_BYP_MASK        0x00000008
#define SYS_CRG_CRG_CONFIG9_SW_VRPWR_CLK_BYP_SHIFT       4
#define SYS_CRG_CRG_CONFIG9_SW_VRPWR_CLK_BYP_MASK        0x00000010
#define SYS_CRG_CRG_CONFIG9_SW_VRCTRL_CLK_BYP_SHIFT      5
#define SYS_CRG_CRG_CONFIG9_SW_VRCTRL_CLK_BYP_MASK       0x00000020
#define SYS_CRG_CRG_CONFIG9_SW_INTF_CLK_BYP_SHIFT        6
#define SYS_CRG_CRG_CONFIG9_SW_INTF_CLK_BYP_MASK         0x00000040
#define SYS_CRG_CRG_CONFIG9_SW_SPMIPER_CLK_BYP_SHIFT     7
#define SYS_CRG_CRG_CONFIG9_SW_SPMIPER_CLK_BYP_MASK      0x00000080
#define SYS_CRG_CRG_CONFIG10           0x0003
#define SYS_CRG_CRG_CONFIG10_SW_ADC_CLK_BYP_SHIFT        0
#define SYS_CRG_CRG_CONFIG10_SW_ADC_CLK_BYP_MASK         0x00000001
#define SYS_CRG_CRG_CONFIG10_SW_PWM3_CLK_BYP_SHIFT       1
#define SYS_CRG_CRG_CONFIG10_SW_PWM3_CLK_BYP_MASK        0x00000002
#define SYS_CRG_CRG_CONFIG10_SW_PWM2_CLK_BYP_SHIFT       2
#define SYS_CRG_CRG_CONFIG10_SW_PWM2_CLK_BYP_MASK        0x00000004
#define SYS_CRG_CRG_CONFIG10_SW_PWM1_CLK_BYP_SHIFT       3
#define SYS_CRG_CRG_CONFIG10_SW_PWM1_CLK_BYP_MASK        0x00000008
#define SYS_CRG_CRG_CONFIG10_SW_OTPCTRL_CLK_BYP_SHIFT    4
#define SYS_CRG_CRG_CONFIG10_SW_OTPCTRL_CLK_BYP_MASK     0x00000010
#define SYS_CRG_CRG_CONFIG10_SW_OTPREG_CLK_BYP_SHIFT     5
#define SYS_CRG_CRG_CONFIG10_SW_OTPREG_CLK_BYP_MASK      0x00000020
#define SYS_CRG_CRG_CONFIG10_SW_SPMI_CLK160_BYP_SHIFT    6
#define SYS_CRG_CRG_CONFIG10_SW_SPMI_CLK160_BYP_MASK     0x00000040
#define SYS_CRG_CRG_RECORD1            0x0004
#define SYS_CRG_CRG_RECORD1_CRG_OSC_PUPLO_EVT_SHIFT      0
#define SYS_CRG_CRG_STATUS1            0x0005
#define SYS_CRG_CRG_STATUS1_32KMUX_SRC_SHIFT             0
#define SYS_CRG_CRG_STATUS1_32KMUX_SRC_MASK              0x00000001
#define SYS_CRG_CRG_STATUS1_SWIT1_SRC_SHIFT              1
#define SYS_CRG_CRG_STATUS1_SWIT1_SRC_MASK               0x00000002
#define SYS_CRG_CRG_STATUS1_SWIT0_SRC_SHIFT              2
#define SYS_CRG_CRG_STATUS1_SWIT0_SRC_MASK               0x00000004
#define SYS_CRG_CRG_DEBUG_0            0x0006
#define SYS_CRG_CRG_DEBUG_1            0x0007
#define SYS_CRG_CRG_DEBUG_2            0x0008
#define SYS_CRG_CRG_DEBUG_3            0x0009
#define SYS_CRG_CRG_DEBUG_4            0x000a
#define SYS_CRG_CRG_DEBUG_5            0x000b
#define SYS_CRG_CRG_SEC_CONFIG1        0x2a00
#define SYS_CRG_CRG_SEC_CONFIG1_SW_CRG_CLK_DIV_SHIFT     0
#define SYS_CRG_CRG_SEC_CONFIG1_SW_CRG_CLK_DIV_MASK      0x00000007
#define SYS_CRG_CRG_SEC_CONFIG2        0x2a01
#define SYS_CRG_CRG_SEC_CONFIG2_SW_CRG_32KO1_EN_SHIFT    0
#define SYS_CRG_CRG_SEC_CONFIG2_SW_CRG_32KO1_EN_MASK     0x00000001
#define SYS_CRG_CRG_SEC_CONFIG3        0x2a02
#define SYS_CRG_CRG_SEC_CONFIG3_SW_CRG_MONT_EN_SHIFT     0
#define SYS_CRG_CRG_SEC_CONFIG3_SW_CRG_MONT_EN_MASK      0x00000001
#define SYS_CRG_CRG_SEC_CONFIG4        0x2a03
#define SYS_CRG_CRG_SEC_CONFIG4_SW_CRG_OSC_MONT_PRD_SHIFT 0
#define SYS_CRG_CRG_SEC_CONFIG4_SW_CRG_OSC_MONT_PRD_MASK  0x0000000f
#define SYS_CRG_CRG_SEC_CONFIG4_SW_CRG_OSC_LOS_TH_SHIFT  4
#define SYS_CRG_CRG_SEC_CONFIG4_SW_CRG_OSC_LOS_TH_MASK   0x000000f0
#define SYS_CRG_CRG_SEC_CONFIG5        0x2a04
#define SYS_CRG_CRG_SEC_CONFIG5_SW_CRG_CLK_DIV_LP_SHIFT  0
#define SYS_CRG_CRG_SEC_CONFIG5_SW_CRG_CLK_DIV_LP_MASK   0x00000007
#define SYS_CRG_CRG_SEC_CONFIG6        0x2a05
#define SYS_CRG_CRG_SEC_CONFIG6_SW_CLK_SPMI_PER_DIV_SHIFT 0
#define SYS_CRG_CRG_SEC_CONFIG6_SW_CLK_SPMI_PER_DIV_MASK  0x0000000f

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_adc_clksel :  1;
        unsigned int reserved_0        :  7;
    } reg;
} sys_crg_crg_config1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_32ko2_en :  1;
        unsigned int sw_crg_32ko3_en :  1;
        unsigned int reserved_0      :  6;
    } reg;
} sys_crg_crg_config3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_rtccal_clk_byp  :  1;
        unsigned int sw_rtcctrl_clk_byp :  1;
        unsigned int sw_coul2_clk_byp   :  1;
        unsigned int sw_coul1_clk_byp   :  1;
        unsigned int sw_vrpwr_clk_byp   :  1;
        unsigned int sw_vrctrl_clk_byp  :  1;
        unsigned int sw_intf_clk_byp    :  1;
        unsigned int sw_spmiper_clk_byp :  1;
    } reg;
} sys_crg_crg_config9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_adc_clk_byp     :  1;
        unsigned int sw_pwm3_clk_byp    :  1;
        unsigned int sw_pwm2_clk_byp    :  1;
        unsigned int sw_pwm1_clk_byp    :  1;
        unsigned int sw_otpctrl_clk_byp :  1;
        unsigned int sw_otpreg_clk_byp  :  1;
        unsigned int sw_spmi_clk160_byp :  1;
        unsigned int reserved_0         :  1;
    } reg;
} sys_crg_crg_config10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_osc_puplo_evt :  1;
        unsigned int reserved_0        :  7;
    } reg;
} sys_crg_crg_record1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys_crg_32kmux_src :  1;
        unsigned int sys_crg_swit1_src  :  1;
        unsigned int sys_crg_swit0_src  :  1;
        unsigned int reserved_0         :  5;
    } reg;
} sys_crg_crg_status1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_0 :  8;
    } reg;
} sys_crg_crg_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_1 :  8;
    } reg;
} sys_crg_crg_debug_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_2 :  8;
    } reg;
} sys_crg_crg_debug_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_3 :  8;
    } reg;
} sys_crg_crg_debug_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_4 :  8;
    } reg;
} sys_crg_crg_debug_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crg_debug_5 :  8;
    } reg;
} sys_crg_crg_debug_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_clk_div :  3;
        unsigned int reserved_0     :  5;
    } reg;
} sys_crg_crg_sec_config1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_32ko1_en :  1;
        unsigned int reserved_0      :  7;
    } reg;
} sys_crg_crg_sec_config2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_mont_en :  1;
        unsigned int reserved_0     :  7;
    } reg;
} sys_crg_crg_sec_config3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_osc_mont_prd :  4;
        unsigned int sw_crg_osc_los_th   :  4;
    } reg;
} sys_crg_crg_sec_config4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crg_clk_div_lp :  3;
        unsigned int reserved_0        :  5;
    } reg;
} sys_crg_crg_sec_config5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_clk_spmi_per_div :  4;
        unsigned int reserved_0          :  4;
    } reg;
} sys_crg_crg_sec_config6_t;

#endif
