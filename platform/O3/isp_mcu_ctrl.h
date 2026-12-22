/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for isp_mcu_ctrl
 *
 */

#ifndef __ISP_MCU_CTRL_REGIF_H__
#define __ISP_MCU_CTRL_REGIF_H__

#define ISP_MCU_CTRL_VERSION                            0x0000
#define ISP_MCU_CTRL_CPU_HALT0                          0x0004
#define ISP_MCU_CTRL_CPU_HALT0_CPU_HALT0_SHIFT                             0
#define ISP_MCU_CTRL_CPU_HALT0_CPU_HALT0_MASK                              0x00000001
#define ISP_MCU_CTRL_CPU_HALT1                          0x0008
#define ISP_MCU_CTRL_CPU_HALT1_CPU_HALT1_SHIFT                             0
#define ISP_MCU_CTRL_CPU_HALT1_CPU_HALT1_MASK                              0x00000001
#define ISP_MCU_CTRL_CFG_RV_BARADDR0_LOW                0x000c
#define ISP_MCU_CTRL_CFG_RV_BARADDR0_HIGH               0x0010
#define ISP_MCU_CTRL_CFG_RV_BARADDR0_HIGH_CFG_RV_BARADDR0_H_SHIFT          0
#define ISP_MCU_CTRL_CFG_RV_BARADDR0_HIGH_CFG_RV_BARADDR0_H_MASK           0x0000003f
#define ISP_MCU_CTRL_CFG_RV_BARADDR1_LOW                0x0014
#define ISP_MCU_CTRL_CFG_RV_BARADDR1_HIGH               0x0018
#define ISP_MCU_CTRL_CFG_RV_BARADDR1_HIGH_CFG_RV_BARADDR1_H_SHIFT          0
#define ISP_MCU_CTRL_CFG_RV_BARADDR1_HIGH_CFG_RV_BARADDR1_H_MASK           0x0000003f
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL                  0x001c
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSM_DLY_BYPASS_SHIFT        0
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSM_DLY_BYPASS_MASK         0x00000001
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSM_DLY_CNT_SHIFT           1
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSM_DLY_CNT_MASK            0x000001fe
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QBYPASS_SHIFT               9
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QBYPASS_MASK                0x00000200
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QREQN_SOFT_SHIFT            10
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QREQN_SOFT_MASK             0x00000400
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSMCLKEN_SHIFT              11
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSMCLKEN_MASK               0x00000800
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSMIDLE_SHIFT               12
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_QSMIDLE_MASK                0x00001000
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_EN_SHIFT                    13
#define ISP_MCU_CTRL_CLK_CPU_GATE_CTRL_CLK_CPU_EN_MASK                     0x00002000
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL                  0x0020
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSM_DLY_BYPASS_SHIFT        0
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSM_DLY_BYPASS_MASK         0x00000001
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSM_DLY_CNT_SHIFT           1
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSM_DLY_CNT_MASK            0x000001fe
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QBYPASS_SHIFT               9
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QBYPASS_MASK                0x00000200
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QREQN_SOFT_SHIFT            10
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QREQN_SOFT_MASK             0x00000400
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSMCLKEN_SHIFT              11
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSMCLKEN_MASK               0x00000800
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSMIDLE_SHIFT               12
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_QSMIDLE_MASK                0x00001000
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_EN_SHIFT                    13
#define ISP_MCU_CTRL_CLK_ATB_GATE_CTRL_CLK_ATB_EN_MASK                     0x00002000
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL              0x0024
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSM_DLY_BYPASS_SHIFT 0
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSM_DLY_BYPASS_MASK  0x00000001
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSM_DLY_CNT_SHIFT   1
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSM_DLY_CNT_MASK    0x000001fe
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QBYPASS_SHIFT       9
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QBYPASS_MASK        0x00000200
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QREQN_SOFT_SHIFT    10
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QREQN_SOFT_MASK     0x00000400
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSMCLKEN_SHIFT      11
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSMCLKEN_MASK       0x00000800
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSMIDLE_SHIFT       12
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_QSMIDLE_MASK        0x00001000
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_EN_SHIFT            13
#define ISP_MCU_CTRL_CLK_DBG_CPU_GATE_CTRL_CLK_DBG_CPU_EN_MASK             0x00002000
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL                  0x0028
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSM_DLY_BYPASS_SHIFT        0
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSM_DLY_BYPASS_MASK         0x00000001
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSM_DLY_CNT_SHIFT           1
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSM_DLY_CNT_MASK            0x000001fe
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QBYPASS_SHIFT               9
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QBYPASS_MASK                0x00000200
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QREQN_SOFT_SHIFT            10
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QREQN_SOFT_MASK             0x00000400
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSMCLKEN_SHIFT              11
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSMCLKEN_MASK               0x00000800
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSMIDLE_SHIFT               12
#define ISP_MCU_CTRL_CLK_DBG_GATE_CTRL_CLK_DBG_QSMIDLE_MASK                0x00001000
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL                 0x002c
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSM_DLY_BYPASS_SHIFT      0
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSM_DLY_BYPASS_MASK       0x00000001
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSM_DLY_CNT_SHIFT         1
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSM_DLY_CNT_MASK          0x000001fe
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QBYPASS_SHIFT             9
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QBYPASS_MASK              0x00000200
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QREQN_SOFT_SHIFT          10
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QREQN_SOFT_MASK           0x00000400
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSMCLKEN_SHIFT            11
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSMCLKEN_MASK             0x00000800
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSMIDLE_SHIFT             12
#define ISP_MCU_CTRL_CLK_INTC_GATE_CTRL_CLK_INTC_QSMIDLE_MASK              0x00001000
#define ISP_MCU_CTRL_CPU_PCSM_STATE                     0x0030
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CORE0PCSMSTATE_SHIFT                   0
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CORE0PCSMSTATE_MASK                    0x0000000f
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CORE1PCSMSTATE_SHIFT                   4
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CORE1PCSMSTATE_MASK                    0x000000f0
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CLUSTERPCSMSTATE_SHIFT                 8
#define ISP_MCU_CTRL_CPU_PCSM_STATE_CLUSTERPCSMSTATE_MASK                  0x00003f00
#define ISP_MCU_CTRL_TIMER_WDT_PAUSE                    0x0034
#define ISP_MCU_CTRL_TIMER_WDT_PAUSE_ISP_MCU_TIMER_PAUSE_SHIFT             0
#define ISP_MCU_CTRL_TIMER_WDT_PAUSE_ISP_MCU_TIMER_PAUSE_MASK              0x0000000f
#define ISP_MCU_CTRL_TIMER_WDT_PAUSE_ISP_MCU_WDT_PAUSE_SHIFT               4
#define ISP_MCU_CTRL_TIMER_WDT_PAUSE_ISP_MCU_WDT_PAUSE_MASK                0x00000010
#define ISP_MCU_CTRL_ISP_MCU_MM_QOS                     0x0038
#define ISP_MCU_CTRL_ISP_MCU_MM_QOS_ISP_MCU_MM_ARQOS_SHIFT                 0
#define ISP_MCU_CTRL_ISP_MCU_MM_QOS_ISP_MCU_MM_ARQOS_MASK                  0x0000000f
#define ISP_MCU_CTRL_ISP_MCU_MM_QOS_ISP_MCU_MM_AWQOS_SHIFT                 4
#define ISP_MCU_CTRL_ISP_MCU_MM_QOS_ISP_MCU_MM_AWQOS_MASK                  0x000000f0
#define ISP_MCU_CTRL_ISP_MCU_UART_DEBUG                 0x003c
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_0             0x0040
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_0_MCU_ISP_CFG_ADDR_MAP_0_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_0_MCU_ISP_CFG_ADDR_MAP_0_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_1             0x0044
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_1_MCU_ISP_CFG_ADDR_MAP_1_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_1_MCU_ISP_CFG_ADDR_MAP_1_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_2             0x0048
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_2_MCU_ISP_CFG_ADDR_MAP_2_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_2_MCU_ISP_CFG_ADDR_MAP_2_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_3             0x004c
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_3_MCU_ISP_CFG_ADDR_MAP_3_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_3_MCU_ISP_CFG_ADDR_MAP_3_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_4             0x0050
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_4_MCU_ISP_CFG_ADDR_MAP_4_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_4_MCU_ISP_CFG_ADDR_MAP_4_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_6             0x0054
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_6_MCU_ISP_CFG_ADDR_MAP_6_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_6_MCU_ISP_CFG_ADDR_MAP_6_MASK    0x7f000000
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_7             0x0058
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_7_MCU_ISP_CFG_ADDR_MAP_7_SHIFT   24
#define ISP_MCU_CTRL_MCU_ISP_CFG_ADDR_MAP_7_MCU_ISP_CFG_ADDR_MAP_7_MASK    0x7f000000
#define ISP_MCU_CTRL_CPU_WAKEUP_CTRL                    0x005c
#define ISP_MCU_CTRL_CPU_WAKEUP_CTRL_ACELS_HW_WAKEUP_BYPASS_SHIFT          0
#define ISP_MCU_CTRL_CPU_WAKEUP_CTRL_ACELS_HW_WAKEUP_BYPASS_MASK           0x00000001
#define ISP_MCU_CTRL_CPU_WAKEUP_CTRL_UB_HW_WAKEUP_BYPASS_SHIFT             1
#define ISP_MCU_CTRL_CPU_WAKEUP_CTRL_UB_HW_WAKEUP_BYPASS_MASK              0x00000002

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} isp_mcu_ctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_halt0  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} isp_mcu_ctrl_cpu_halt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_halt1  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} isp_mcu_ctrl_cpu_halt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_rv_baraddr0_l : 32;
    } reg;
} isp_mcu_ctrl_cfg_rv_baraddr0_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_rv_baraddr0_h :  6;
        unsigned int reserved_0        : 26;
    } reg;
} isp_mcu_ctrl_cfg_rv_baraddr0_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_rv_baraddr1_l : 32;
    } reg;
} isp_mcu_ctrl_cfg_rv_baraddr1_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_rv_baraddr1_h :  6;
        unsigned int reserved_0        : 26;
    } reg;
} isp_mcu_ctrl_cfg_rv_baraddr1_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_cpu_qsm_dly_bypass :  1;
        unsigned int clk_cpu_qsm_dly_cnt    :  8;
        unsigned int clk_cpu_qbypass        :  1;
        unsigned int clk_cpu_qreqn_soft     :  1;
        unsigned int clk_cpu_qsmclken       :  1;
        unsigned int clk_cpu_qsmidle        :  1;
        unsigned int clk_cpu_en             :  1;
        unsigned int reserved_0             : 18;
    } reg;
} isp_mcu_ctrl_clk_cpu_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_atb_qsm_dly_bypass :  1;
        unsigned int clk_atb_qsm_dly_cnt    :  8;
        unsigned int clk_atb_qbypass        :  1;
        unsigned int clk_atb_qreqn_soft     :  1;
        unsigned int clk_atb_qsmclken       :  1;
        unsigned int clk_atb_qsmidle        :  1;
        unsigned int clk_atb_en             :  1;
        unsigned int reserved_0             : 18;
    } reg;
} isp_mcu_ctrl_clk_atb_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_cpu_qsm_dly_bypass :  1;
        unsigned int clk_dbg_cpu_qsm_dly_cnt    :  8;
        unsigned int clk_dbg_cpu_qbypass        :  1;
        unsigned int clk_dbg_cpu_qreqn_soft     :  1;
        unsigned int clk_dbg_cpu_qsmclken       :  1;
        unsigned int clk_dbg_cpu_qsmidle        :  1;
        unsigned int clk_dbg_cpu_en             :  1;
        unsigned int reserved_0                 : 18;
    } reg;
} isp_mcu_ctrl_clk_dbg_cpu_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_qsm_dly_bypass :  1;
        unsigned int clk_dbg_qsm_dly_cnt    :  8;
        unsigned int clk_dbg_qbypass        :  1;
        unsigned int clk_dbg_qreqn_soft     :  1;
        unsigned int clk_dbg_qsmclken       :  1;
        unsigned int clk_dbg_qsmidle        :  1;
        unsigned int reserved_0             : 19;
    } reg;
} isp_mcu_ctrl_clk_dbg_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_intc_qsm_dly_bypass :  1;
        unsigned int clk_intc_qsm_dly_cnt    :  8;
        unsigned int clk_intc_qbypass        :  1;
        unsigned int clk_intc_qreqn_soft     :  1;
        unsigned int clk_intc_qsmclken       :  1;
        unsigned int clk_intc_qsmidle        :  1;
        unsigned int reserved_0              : 19;
    } reg;
} isp_mcu_ctrl_clk_intc_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0pcsmstate   :  4;
        unsigned int core1pcsmstate   :  4;
        unsigned int clusterpcsmstate :  6;
        unsigned int reserved_0       : 18;
    } reg;
} isp_mcu_ctrl_cpu_pcsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_timer_pause :  4;
        unsigned int isp_mcu_wdt_pause   :  1;
        unsigned int reserved_0          : 11;
        unsigned int _bm_                : 16;
    } reg;
} isp_mcu_ctrl_timer_wdt_pause_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_mm_arqos :  4;
        unsigned int isp_mcu_mm_awqos :  4;
        unsigned int reserved_0       : 24;
    } reg;
} isp_mcu_ctrl_isp_mcu_mm_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_uart_debug : 32;
    } reg;
} isp_mcu_ctrl_isp_mcu_uart_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_0 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_1 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_2 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_3 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_4 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_6 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             : 24;
        unsigned int mcu_isp_cfg_addr_map_7 :  7;
        unsigned int reserved_1             :  1;
    } reg;
} isp_mcu_ctrl_mcu_isp_cfg_addr_map_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acels_hw_wakeup_bypass :  1;
        unsigned int ub_hw_wakeup_bypass    :  1;
        unsigned int reserved_0             : 30;
    } reg;
} isp_mcu_ctrl_cpu_wakeup_ctrl_t;

#endif
