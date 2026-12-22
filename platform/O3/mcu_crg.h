/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for mcu_crg
 *
 */

#ifndef __MCU_CRG_REGIF_H__
#define __MCU_CRG_REGIF_H__

#define MCU_CRG_CLKDIV0               0x1000
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_TIMER0_SHIFT              0
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_TIMER0_MASK               0x0000003f
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_INTC_SHIFT                6
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_INTC_MASK                 0x00000040
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_NOC_UB_SHIFT              8
#define MCU_CRG_CLKDIV0_DIV_CLK_ISP_MCU_NOC_UB_MASK               0x00003f00
#define MCU_CRG_CLKDIV1               0x1004
#define MCU_CRG_CLKDIV1_DIV_CLK_ISP_MCU_ATB_SHIFT                 0
#define MCU_CRG_CLKDIV1_DIV_CLK_ISP_MCU_ATB_MASK                  0x0000003f
#define MCU_CRG_CLKDIV1_DIV_PCLK_ISP_MCU_DAP_MST_SHIFT            8
#define MCU_CRG_CLKDIV1_DIV_PCLK_ISP_MCU_DAP_MST_MASK             0x00003f00
#define MCU_CRG_PERISTAT0             0x1010
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_TIMER0_SHIFT       0
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_TIMER0_MASK        0x00000001
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_NOC_UB_SHIFT       1
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_NOC_UB_MASK        0x00000002
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_ATB_SHIFT          2
#define MCU_CRG_PERISTAT0_DIV_DONE_CLK_ISP_MCU_ATB_MASK           0x00000004
#define MCU_CRG_PERISTAT0_DIV_DONE_PCLK_ISP_MCU_DAP_MST_SHIFT     3
#define MCU_CRG_PERISTAT0_DIV_DONE_PCLK_ISP_MCU_DAP_MST_MASK      0x00000008
#define MCU_CRG_CLKGT0_SET            0x1030
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_CPU_SHIFT               0
#define MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_CPU_SHIFT              1
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_INTC_SHIFT              2
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_CPU_PERIPH_SHIFT        3
#define MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_DAP_MST_SHIFT          8
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_DAP_PCMP_SHIFT          9
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_ATB_SHIFT               10
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_ATB_MST_SHIFT           11
#define MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_WDT_SHIFT              16
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_WDT_SHIFT               17
#define MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_UART_SHIFT             18
#define MCU_CRG_CLKGT0_SET_GT_PCLK_ISP_MCU_TIMER_SHIFT            19
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER0_SHIFT            20
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER1_SHIFT            21
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER2_SHIFT            22
#define MCU_CRG_CLKGT0_SET_GT_CLK_ISP_MCU_TIMER3_SHIFT            23
#define MCU_CRG_CLKGT0_CLR            0x1034
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_CPU_SHIFT               0
#define MCU_CRG_CLKGT0_CLR_GT_PCLK_ISP_MCU_CPU_SHIFT              1
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_INTC_SHIFT              2
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_CPU_PERIPH_SHIFT        3
#define MCU_CRG_CLKGT0_CLR_GT_PCLK_ISP_MCU_DAP_MST_SHIFT          8
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_DAP_PCMP_SHIFT          9
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_ATB_SHIFT               10
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_ATB_MST_SHIFT           11
#define MCU_CRG_CLKGT0_CLR_GT_PCLK_ISP_MCU_WDT_SHIFT              16
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_WDT_SHIFT               17
#define MCU_CRG_CLKGT0_CLR_GT_PCLK_ISP_MCU_UART_SHIFT             18
#define MCU_CRG_CLKGT0_CLR_GT_PCLK_ISP_MCU_TIMER_SHIFT            19
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_TIMER0_SHIFT            20
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_TIMER1_SHIFT            21
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_TIMER2_SHIFT            22
#define MCU_CRG_CLKGT0_CLR_GT_CLK_ISP_MCU_TIMER3_SHIFT            23
#define MCU_CRG_CLKGT0_READ           0x1038
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_CPU_SHIFT              0
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_CPU_MASK               0x00000001
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_CPU_SHIFT             1
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_CPU_MASK              0x00000002
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_INTC_SHIFT             2
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_INTC_MASK              0x00000004
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_CPU_PERIPH_SHIFT       3
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_CPU_PERIPH_MASK        0x00000008
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_DAP_MST_SHIFT         8
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_DAP_MST_MASK          0x00000100
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_DAP_PCMP_SHIFT         9
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_DAP_PCMP_MASK          0x00000200
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_ATB_SHIFT              10
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_ATB_MASK               0x00000400
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_ATB_MST_SHIFT          11
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_ATB_MST_MASK           0x00000800
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_WDT_SHIFT             16
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_WDT_MASK              0x00010000
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_WDT_SHIFT              17
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_WDT_MASK               0x00020000
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_UART_SHIFT            18
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_UART_MASK             0x00040000
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_TIMER_SHIFT           19
#define MCU_CRG_CLKGT0_READ_GT_PCLK_ISP_MCU_TIMER_MASK            0x00080000
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER0_SHIFT           20
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER0_MASK            0x00100000
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER1_SHIFT           21
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER1_MASK            0x00200000
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER2_SHIFT           22
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER2_MASK            0x00400000
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER3_SHIFT           23
#define MCU_CRG_CLKGT0_READ_GT_CLK_ISP_MCU_TIMER3_MASK            0x00800000
#define MCU_CRG_CLKST0                0x103c
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_CPU_SHIFT                   0
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_CPU_MASK                    0x00000001
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_CPU_SHIFT                  1
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_CPU_MASK                   0x00000002
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_INTC_SHIFT                  2
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_INTC_MASK                   0x00000004
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_CPU_PERIPH_SHIFT            3
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_CPU_PERIPH_MASK             0x00000008
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_DAP_MST_SHIFT              8
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_DAP_MST_MASK               0x00000100
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_DAP_PCMP_SHIFT              9
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_DAP_PCMP_MASK               0x00000200
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_ATB_SHIFT                   10
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_ATB_MASK                    0x00000400
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_ATB_MST_SHIFT               11
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_ATB_MST_MASK                0x00000800
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_WDT_SHIFT                  16
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_WDT_MASK                   0x00010000
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_WDT_SHIFT                   17
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_WDT_MASK                    0x00020000
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_UART_SHIFT                 18
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_UART_MASK                  0x00040000
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_TIMER_SHIFT                19
#define MCU_CRG_CLKST0_ST_PCLK_ISP_MCU_TIMER_MASK                 0x00080000
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER0_SHIFT                20
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER0_MASK                 0x00100000
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER1_SHIFT                21
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER1_MASK                 0x00200000
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER2_SHIFT                22
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER2_MASK                 0x00400000
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER3_SHIFT                23
#define MCU_CRG_CLKST0_ST_CLK_ISP_MCU_TIMER3_MASK                 0x00800000
#define MCU_CRG_RST0_SET              0x1050
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_CPU_N_SHIFT               0
#define MCU_CRG_RST0_SET_IP_PRST_ISP_MCU_CPU_N_SHIFT              1
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_INTC_N_SHIFT              2
#define MCU_CRG_RST0_SET_IP_PRST_ISP_MCU_DAP_MST_N_SHIFT          5
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_ATB_N_SHIFT               6
#define MCU_CRG_RST0_SET_IP_PRST_ISP_MCU_WDT_N_SHIFT              9
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_WDT_N_SHIFT               10
#define MCU_CRG_RST0_SET_IP_PRST_ISP_MCU_UART_N_SHIFT             11
#define MCU_CRG_RST0_SET_IP_PRST_ISP_MCU_TIMER_N_SHIFT            12
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_TIMER0_N_SHIFT            13
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_TIMER1_N_SHIFT            14
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_TIMER2_N_SHIFT            15
#define MCU_CRG_RST0_SET_IP_RST_ISP_MCU_TIMER3_N_SHIFT            16
#define MCU_CRG_RST0_CLR              0x1054
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_CPU_N_SHIFT               0
#define MCU_CRG_RST0_CLR_IP_PRST_ISP_MCU_CPU_N_SHIFT              1
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_INTC_N_SHIFT              2
#define MCU_CRG_RST0_CLR_IP_PRST_ISP_MCU_DAP_MST_N_SHIFT          5
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_ATB_N_SHIFT               6
#define MCU_CRG_RST0_CLR_IP_PRST_ISP_MCU_WDT_N_SHIFT              9
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_WDT_N_SHIFT               10
#define MCU_CRG_RST0_CLR_IP_PRST_ISP_MCU_UART_N_SHIFT             11
#define MCU_CRG_RST0_CLR_IP_PRST_ISP_MCU_TIMER_N_SHIFT            12
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_TIMER0_N_SHIFT            13
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_TIMER1_N_SHIFT            14
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_TIMER2_N_SHIFT            15
#define MCU_CRG_RST0_CLR_IP_RST_ISP_MCU_TIMER3_N_SHIFT            16
#define MCU_CRG_RST0_READ             0x1058
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_CPU_N_SHIFT              0
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_CPU_N_MASK               0x00000001
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_CPU_N_SHIFT             1
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_CPU_N_MASK              0x00000002
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_INTC_N_SHIFT             2
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_INTC_N_MASK              0x00000004
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_DAP_MST_N_SHIFT         5
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_DAP_MST_N_MASK          0x00000020
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_ATB_N_SHIFT              6
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_ATB_N_MASK               0x00000040
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_WDT_N_SHIFT             9
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_WDT_N_MASK              0x00000200
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_WDT_N_SHIFT              10
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_WDT_N_MASK               0x00000400
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_UART_N_SHIFT            11
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_UART_N_MASK             0x00000800
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_TIMER_N_SHIFT           12
#define MCU_CRG_RST0_READ_IP_PRST_ISP_MCU_TIMER_N_MASK            0x00001000
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER0_N_SHIFT           13
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER0_N_MASK            0x00002000
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER1_N_SHIFT           14
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER1_N_MASK            0x00004000
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER2_N_SHIFT           15
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER2_N_MASK            0x00008000
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER3_N_SHIFT           16
#define MCU_CRG_RST0_READ_IP_RST_ISP_MCU_TIMER3_N_MASK            0x00010000
#define MCU_CRG_PERICTRL0             0x1100
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_CPU_CFG_BYPASS_SHIFT 0
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_CPU_CFG_BYPASS_MASK  0x00000001
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_UART_BYPASS_SHIFT   1
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_UART_BYPASS_MASK    0x00000002
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_WDT_BYPASS_SHIFT    2
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_WDT_BYPASS_MASK     0x00000004
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_TIMER_BYPASS_SHIFT  3
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_TIMER_BYPASS_MASK   0x00000008
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_INTC_BYPASS_SHIFT   4
#define MCU_CRG_PERICTRL0_CLKRST_FLAG_ISP_MCU_INTC_BYPASS_MASK    0x00000010
#define MCU_CRG_M_TAIL                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_isp_mcu_timer0 :  6;
        unsigned int div_clk_isp_mcu_intc   :  1;
        unsigned int reserved_0             :  1;
        unsigned int div_clk_isp_mcu_noc_ub :  6;
        unsigned int reserved_1             :  2;
        unsigned int _bm_                   : 16;
    } reg;
} mcu_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_isp_mcu_atb      :  6;
        unsigned int reserved_0               :  2;
        unsigned int div_pclk_isp_mcu_dap_mst :  6;
        unsigned int reserved_1               :  2;
        unsigned int _bm_                     : 16;
    } reg;
} mcu_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_isp_mcu_timer0   :  1;
        unsigned int div_done_clk_isp_mcu_noc_ub   :  1;
        unsigned int div_done_clk_isp_mcu_atb      :  1;
        unsigned int div_done_pclk_isp_mcu_dap_mst :  1;
        unsigned int reserved_0                    : 28;
    } reg;
} mcu_crg_peristat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_mcu_cpu        :  1;
        unsigned int gt_pclk_isp_mcu_cpu       :  1;
        unsigned int gt_clk_isp_mcu_intc       :  1;
        unsigned int gt_clk_isp_mcu_cpu_periph :  1;
        unsigned int reserved_0                :  4;
        unsigned int gt_pclk_isp_mcu_dap_mst   :  1;
        unsigned int gt_clk_isp_mcu_dap_pcmp   :  1;
        unsigned int gt_clk_isp_mcu_atb        :  1;
        unsigned int gt_clk_isp_mcu_atb_mst    :  1;
        unsigned int reserved_1                :  4;
        unsigned int gt_pclk_isp_mcu_wdt       :  1;
        unsigned int gt_clk_isp_mcu_wdt        :  1;
        unsigned int gt_pclk_isp_mcu_uart      :  1;
        unsigned int gt_pclk_isp_mcu_timer     :  1;
        unsigned int gt_clk_isp_mcu_timer0     :  1;
        unsigned int gt_clk_isp_mcu_timer1     :  1;
        unsigned int gt_clk_isp_mcu_timer2     :  1;
        unsigned int gt_clk_isp_mcu_timer3     :  1;
        unsigned int reserved_2                :  8;
    } reg;
} mcu_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_mcu_cpu        :  1;
        unsigned int gt_pclk_isp_mcu_cpu       :  1;
        unsigned int gt_clk_isp_mcu_intc       :  1;
        unsigned int gt_clk_isp_mcu_cpu_periph :  1;
        unsigned int reserved_0                :  4;
        unsigned int gt_pclk_isp_mcu_dap_mst   :  1;
        unsigned int gt_clk_isp_mcu_dap_pcmp   :  1;
        unsigned int gt_clk_isp_mcu_atb        :  1;
        unsigned int gt_clk_isp_mcu_atb_mst    :  1;
        unsigned int reserved_1                :  4;
        unsigned int gt_pclk_isp_mcu_wdt       :  1;
        unsigned int gt_clk_isp_mcu_wdt        :  1;
        unsigned int gt_pclk_isp_mcu_uart      :  1;
        unsigned int gt_pclk_isp_mcu_timer     :  1;
        unsigned int gt_clk_isp_mcu_timer0     :  1;
        unsigned int gt_clk_isp_mcu_timer1     :  1;
        unsigned int gt_clk_isp_mcu_timer2     :  1;
        unsigned int gt_clk_isp_mcu_timer3     :  1;
        unsigned int reserved_2                :  8;
    } reg;
} mcu_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_isp_mcu_cpu        :  1;
        unsigned int gt_pclk_isp_mcu_cpu       :  1;
        unsigned int gt_clk_isp_mcu_intc       :  1;
        unsigned int gt_clk_isp_mcu_cpu_periph :  1;
        unsigned int reserved_0                :  4;
        unsigned int gt_pclk_isp_mcu_dap_mst   :  1;
        unsigned int gt_clk_isp_mcu_dap_pcmp   :  1;
        unsigned int gt_clk_isp_mcu_atb        :  1;
        unsigned int gt_clk_isp_mcu_atb_mst    :  1;
        unsigned int reserved_1                :  4;
        unsigned int gt_pclk_isp_mcu_wdt       :  1;
        unsigned int gt_clk_isp_mcu_wdt        :  1;
        unsigned int gt_pclk_isp_mcu_uart      :  1;
        unsigned int gt_pclk_isp_mcu_timer     :  1;
        unsigned int gt_clk_isp_mcu_timer0     :  1;
        unsigned int gt_clk_isp_mcu_timer1     :  1;
        unsigned int gt_clk_isp_mcu_timer2     :  1;
        unsigned int gt_clk_isp_mcu_timer3     :  1;
        unsigned int reserved_2                :  8;
    } reg;
} mcu_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_isp_mcu_cpu        :  1;
        unsigned int st_pclk_isp_mcu_cpu       :  1;
        unsigned int st_clk_isp_mcu_intc       :  1;
        unsigned int st_clk_isp_mcu_cpu_periph :  1;
        unsigned int reserved_0                :  4;
        unsigned int st_pclk_isp_mcu_dap_mst   :  1;
        unsigned int st_clk_isp_mcu_dap_pcmp   :  1;
        unsigned int st_clk_isp_mcu_atb        :  1;
        unsigned int st_clk_isp_mcu_atb_mst    :  1;
        unsigned int reserved_1                :  4;
        unsigned int st_pclk_isp_mcu_wdt       :  1;
        unsigned int st_clk_isp_mcu_wdt        :  1;
        unsigned int st_pclk_isp_mcu_uart      :  1;
        unsigned int st_pclk_isp_mcu_timer     :  1;
        unsigned int st_clk_isp_mcu_timer0     :  1;
        unsigned int st_clk_isp_mcu_timer1     :  1;
        unsigned int st_clk_isp_mcu_timer2     :  1;
        unsigned int st_clk_isp_mcu_timer3     :  1;
        unsigned int reserved_2                :  8;
    } reg;
} mcu_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_mcu_cpu_n      :  1;
        unsigned int ip_prst_isp_mcu_cpu_n     :  1;
        unsigned int ip_rst_isp_mcu_intc_n     :  1;
        unsigned int reserved_0                :  2;
        unsigned int ip_prst_isp_mcu_dap_mst_n :  1;
        unsigned int ip_rst_isp_mcu_atb_n      :  1;
        unsigned int reserved_1                :  2;
        unsigned int ip_prst_isp_mcu_wdt_n     :  1;
        unsigned int ip_rst_isp_mcu_wdt_n      :  1;
        unsigned int ip_prst_isp_mcu_uart_n    :  1;
        unsigned int ip_prst_isp_mcu_timer_n   :  1;
        unsigned int ip_rst_isp_mcu_timer0_n   :  1;
        unsigned int ip_rst_isp_mcu_timer1_n   :  1;
        unsigned int ip_rst_isp_mcu_timer2_n   :  1;
        unsigned int ip_rst_isp_mcu_timer3_n   :  1;
        unsigned int reserved_2                : 15;
    } reg;
} mcu_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_mcu_cpu_n      :  1;
        unsigned int ip_prst_isp_mcu_cpu_n     :  1;
        unsigned int ip_rst_isp_mcu_intc_n     :  1;
        unsigned int reserved_0                :  2;
        unsigned int ip_prst_isp_mcu_dap_mst_n :  1;
        unsigned int ip_rst_isp_mcu_atb_n      :  1;
        unsigned int reserved_1                :  2;
        unsigned int ip_prst_isp_mcu_wdt_n     :  1;
        unsigned int ip_rst_isp_mcu_wdt_n      :  1;
        unsigned int ip_prst_isp_mcu_uart_n    :  1;
        unsigned int ip_prst_isp_mcu_timer_n   :  1;
        unsigned int ip_rst_isp_mcu_timer0_n   :  1;
        unsigned int ip_rst_isp_mcu_timer1_n   :  1;
        unsigned int ip_rst_isp_mcu_timer2_n   :  1;
        unsigned int ip_rst_isp_mcu_timer3_n   :  1;
        unsigned int reserved_2                : 15;
    } reg;
} mcu_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_isp_mcu_cpu_n      :  1;
        unsigned int ip_prst_isp_mcu_cpu_n     :  1;
        unsigned int ip_rst_isp_mcu_intc_n     :  1;
        unsigned int reserved_0                :  2;
        unsigned int ip_prst_isp_mcu_dap_mst_n :  1;
        unsigned int ip_rst_isp_mcu_atb_n      :  1;
        unsigned int reserved_1                :  2;
        unsigned int ip_prst_isp_mcu_wdt_n     :  1;
        unsigned int ip_rst_isp_mcu_wdt_n      :  1;
        unsigned int ip_prst_isp_mcu_uart_n    :  1;
        unsigned int ip_prst_isp_mcu_timer_n   :  1;
        unsigned int ip_rst_isp_mcu_timer0_n   :  1;
        unsigned int ip_rst_isp_mcu_timer1_n   :  1;
        unsigned int ip_rst_isp_mcu_timer2_n   :  1;
        unsigned int ip_rst_isp_mcu_timer3_n   :  1;
        unsigned int reserved_2                : 15;
    } reg;
} mcu_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_isp_mcu_cpu_cfg_bypass :  1;
        unsigned int clkrst_flag_isp_mcu_uart_bypass    :  1;
        unsigned int clkrst_flag_isp_mcu_wdt_bypass     :  1;
        unsigned int clkrst_flag_isp_mcu_timer_bypass   :  1;
        unsigned int clkrst_flag_isp_mcu_intc_bypass    :  1;
        unsigned int reserved_0                         : 27;
    } reg;
} mcu_crg_perictrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_mcu_crg_tail : 32;
    } reg;
} mcu_crg_m_tail_t;

#endif
