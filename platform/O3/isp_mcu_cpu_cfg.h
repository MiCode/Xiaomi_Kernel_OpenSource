/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for isp_mcu_cpu_cfg
 *
 */

#ifndef __ISP_MCU_CPU_CFG_REGIF_H__
#define __ISP_MCU_CPU_CFG_REGIF_H__

#define ISP_MCU_CPU_CFG_VERSION                             0x0000
#define ISP_MCU_CPU_CFG_CFGLLRAM                            0x002c
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMEN_SHIFT                      0
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMEN_MASK                       0x00000001
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMIMP_SHIFT                     1
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMIMP_MASK                      0x00000002
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMSHARED_SHIFT                  2
#define ISP_MCU_CPU_CFG_CFGLLRAM_CFGLLRAMSHARED_MASK                   0x00000004
#define ISP_MCU_CPU_CFG_CFGLLRAM_BROADCASTATOMICL_SHIFT                3
#define ISP_MCU_CPU_CFG_CFGLLRAM_BROADCASTATOMICL_MASK                 0x00000008
#define ISP_MCU_CPU_CFG_CFGLLRAMBASEADDR                    0x0030
#define ISP_MCU_CPU_CFG_CFGLLRAMBASEADDR_CFGLLRAMBASEADDR_SHIFT        0
#define ISP_MCU_CPU_CFG_CFGLLRAMBASEADDR_CFGLLRAMBASEADDR_MASK         0x00000fff
#define ISP_MCU_CPU_CFG_CFGMM                               0x0034
#define ISP_MCU_CPU_CFG_CFGMM_BROADCASTATOMICM_SHIFT                   0
#define ISP_MCU_CPU_CFG_CFGMM_BROADCASTATOMICM_MASK                    0x00000001
#define ISP_MCU_CPU_CFG_CFGMM_CFGMMPOISON_SHIFT                        1
#define ISP_MCU_CPU_CFG_CFGMM_CFGMMPOISON_MASK                         0x00000002
#define ISP_MCU_CPU_CFG_CFGEND                              0x0038
#define ISP_MCU_CPU_CFG_CFGEND_CFGEND_SHIFT                            0
#define ISP_MCU_CPU_CFG_CFGEND_CFGEND_MASK                             0x00000003
#define ISP_MCU_CPU_CFG_CFGSPPIMP                           0x003c
#define ISP_MCU_CPU_CFG_CFGSPPIMP_CFGSPPIMP_SHIFT                      0
#define ISP_MCU_CPU_CFG_CFGSPPIMP_CFGSPPIMP_MASK                       0x00000001
#define ISP_MCU_CPU_CFG_CFGSPPBASEADDR                      0x0040
#define ISP_MCU_CPU_CFG_CFGSPPBASEADDR_CFGSPPBASEADDR_SHIFT            0
#define ISP_MCU_CPU_CFG_CFGSPPBASEADDR_CFGSPPBASEADDR_MASK             0x00001fff
#define ISP_MCU_CPU_CFG_CFGACELSTCMBASEADDR                 0x004c
#define ISP_MCU_CPU_CFG_CFGACELSTCMBASEADDR_CFGACELSTCMBASEADDR_SHIFT  0
#define ISP_MCU_CPU_CFG_CFGACELSTCMBASEADDR_CFGACELSTCMBASEADDR_MASK   0x0000ffff
#define ISP_MCU_CPU_CFG_CFGL2EVAIMP                         0x0050
#define ISP_MCU_CPU_CFG_CFGL2EVAIMP_CFGL2EVAIMP_SHIFT                  0
#define ISP_MCU_CPU_CFG_CFGL2EVAIMP_CFGL2EVAIMP_MASK                   0x00000001
#define ISP_MCU_CPU_CFG_CFGMPIDRAFF                         0x0058
#define ISP_MCU_CPU_CFG_CFGMPIDRAFF_CFGMPIDRAFF2_SHIFT                 0
#define ISP_MCU_CPU_CFG_CFGMPIDRAFF_CFGMPIDRAFF2_MASK                  0x000000ff
#define ISP_MCU_CPU_CFG_CFGMPIDRAFF_CFGMPIDRAFF3_SHIFT                 8
#define ISP_MCU_CPU_CFG_CFGMPIDRAFF_CFGMPIDRAFF3_MASK                  0x0000ff00
#define ISP_MCU_CPU_CFG_GICDISABLE                          0x005c
#define ISP_MCU_CPU_CFG_GICDISABLE_GICDISABLE_SHIFT                    0
#define ISP_MCU_CPU_CFG_GICDISABLE_GICDISABLE_MASK                     0x00000001
#define ISP_MCU_CPU_CFG_CPUHALT                             0x0060
#define ISP_MCU_CPU_CFG_CPUHALT_CPUHALT0_SHIFT                         0
#define ISP_MCU_CPU_CFG_CPUHALT_CPUHALT0_MASK                          0x00000001
#define ISP_MCU_CPU_CFG_CPUHALT_CPUHALT1_SHIFT                         1
#define ISP_MCU_CPU_CFG_CPUHALT_CPUHALT1_MASK                          0x00000002
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL                    0x0064
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QDENY_SHIFT           0
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QDENY_MASK            0x00000001
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QACCEPTN_SHIFT        1
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QACCEPTN_MASK         0x00000002
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QREQN_SHIFT           2
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QREQN_MASK            0x00000004
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QACTIVE_SHIFT         3
#define ISP_MCU_CPU_CFG_CLK_CPU_QCHANNEL_CLK_CPU_QACTIVE_MASK          0x00000008
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL                0x0068
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QDENY_SHIFT   0
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QDENY_MASK    0x00000001
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACCEPTN_SHIFT 1
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACCEPTN_MASK  0x00000002
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QREQN_SHIFT   2
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QREQN_MASK    0x00000004
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACTIVE_SHIFT 3
#define ISP_MCU_CPU_CFG_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACTIVE_MASK  0x00000008
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL                    0x006c
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QDENY_SHIFT           0
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QDENY_MASK            0x00000001
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QACCEPTN_SHIFT        1
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QACCEPTN_MASK         0x00000002
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QREQN_SHIFT           2
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QREQN_MASK            0x00000004
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QACTIVE_SHIFT         3
#define ISP_MCU_CPU_CFG_CLK_ATB_QCHANNEL_CLK_ATB_QACTIVE_MASK          0x00000008
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL                    0x0070
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QDENY_SHIFT           0
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QDENY_MASK            0x00000001
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QACCEPTN_SHIFT        1
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QACCEPTN_MASK         0x00000002
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QREQN_SHIFT           2
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QREQN_MASK            0x00000004
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QACTIVE_SHIFT         3
#define ISP_MCU_CPU_CFG_CLK_DBG_QCHANNEL_CLK_DBG_QACTIVE_MASK          0x00000008
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL                   0x0074
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QDENY_SHIFT         0
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QDENY_MASK          0x00000001
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QACCEPTN_SHIFT      1
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QACCEPTN_MASK       0x00000002
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QREQN_SHIFT         2
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QREQN_MASK          0x00000004
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QACTIVE_SHIFT       3
#define ISP_MCU_CPU_CFG_CLK_INTC_QCHANNEL_CLK_INTC_QACTIVE_MASK        0x00000008
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL                        0x0078
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQDENY_SHIFT                    0
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQDENY_MASK                     0x00000001
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQACCEPTN_SHIFT                 1
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQACCEPTN_MASK                  0x00000002
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQREQN_SHIFT                    2
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQREQN_MASK                     0x00000004
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQACTIVE_SHIFT                  3
#define ISP_MCU_CPU_CFG_PWR_QCHANNEL_PWRQACTIVE_MASK                   0x00000008
#define ISP_MCU_CPU_CFG_COREINSTR                           0x007c
#define ISP_MCU_CPU_CFG_COREINSTR_COREINSTRRUN_SHIFT                   0
#define ISP_MCU_CPU_CFG_COREINSTR_COREINSTRRUN_MASK                    0x00000003
#define ISP_MCU_CPU_CFG_COREINSTR_COREINSTRRET_SHIFT                   2
#define ISP_MCU_CPU_CFG_COREINSTR_COREINSTRRET_MASK                    0x0000000c
#define ISP_MCU_CPU_CFG_COREPPUHWSTAT                       0x0080
#define ISP_MCU_CPU_CFG_COREPPUHWSTAT_CORE0PPUHWSTAT_SHIFT             0
#define ISP_MCU_CPU_CFG_COREPPUHWSTAT_CORE0PPUHWSTAT_MASK              0x000007ff
#define ISP_MCU_CPU_CFG_COREPPUHWSTAT_CORE1PPUHWSTAT_SHIFT             11
#define ISP_MCU_CPU_CFG_COREPPUHWSTAT_CORE1PPUHWSTAT_MASK              0x003ff800
#define ISP_MCU_CPU_CFG_CLUSTERPPUHWSTAT                    0x0084
#define ISP_MCU_CPU_CFG_CLUSTERPPUHWSTAT_CLUSTERPPUHWSTAT_SHIFT        0
#define ISP_MCU_CPU_CFG_CLUSTERPPUHWSTAT_CLUSTERPPUHWSTAT_MASK         0x0007ffff
#define ISP_MCU_CPU_CFG_DBGACK                              0x0088
#define ISP_MCU_CPU_CFG_DBGACK_DBGACK_SHIFT                            0
#define ISP_MCU_CPU_CFG_DBGACK_DBGACK_MASK                             0x00000003
#define ISP_MCU_CPU_CFG_WFI                                 0x008c
#define ISP_MCU_CPU_CFG_WFI_WFI_SHIFT                                  0
#define ISP_MCU_CPU_CFG_WFI_WFI_MASK                                   0x00000003
#define ISP_MCU_CPU_CFG_WFE                                 0x0090
#define ISP_MCU_CPU_CFG_WFE_WFE_SHIFT                                  0
#define ISP_MCU_CPU_CFG_WFE_WFE_MASK                                   0x00000003
#define ISP_MCU_CPU_CFG_GIC_GICT_ALLOW_NS                   0x0098
#define ISP_MCU_CPU_CFG_GIC_GICT_ALLOW_NS_GICT_ALLOW_NS_SHIFT          0
#define ISP_MCU_CPU_CFG_GIC_GICT_ALLOW_NS_GICT_ALLOW_NS_MASK           0x00000001
#define ISP_MCU_CPU_CFG_GIC_GICP_ALLOW_NS                   0x009c
#define ISP_MCU_CPU_CFG_GIC_GICP_ALLOW_NS_GICP_ALLOW_NS_SHIFT          0
#define ISP_MCU_CPU_CFG_GIC_GICP_ALLOW_NS_GICP_ALLOW_NS_MASK           0x00000001
#define ISP_MCU_CPU_CFG_GIC_GICD_CTLR_DS                    0x00a0
#define ISP_MCU_CPU_CFG_GIC_GICD_CTLR_DS_GICD_CTLR_DS_SHIFT            0
#define ISP_MCU_CPU_CFG_GIC_GICD_CTLR_DS_GICD_CTLR_DS_MASK             0x00000001
#define ISP_MCU_CPU_CFG_CORE0_SP_EL0_LOW                    0x00a4
#define ISP_MCU_CPU_CFG_CORE0_SP_EL0_HIGH                   0x00a8
#define ISP_MCU_CPU_CFG_CORE0_SP_EL1_LOW                    0x00ac
#define ISP_MCU_CPU_CFG_CORE0_SP_EL1_HIGH                   0x00b0
#define ISP_MCU_CPU_CFG_CORE0_SP_EL2_LOW                    0x00b4
#define ISP_MCU_CPU_CFG_CORE0_SP_EL2_HIGH                   0x00b8
#define ISP_MCU_CPU_CFG_CORE0_PC_LOW                        0x00bc
#define ISP_MCU_CPU_CFG_CORE0_PC_HIGH                       0x00c0
#define ISP_MCU_CPU_CFG_CORE1_SP_EL0_LOW                    0x00c4
#define ISP_MCU_CPU_CFG_CORE1_SP_EL0_HIGH                   0x00c8
#define ISP_MCU_CPU_CFG_CORE1_SP_EL1_LOW                    0x00cc
#define ISP_MCU_CPU_CFG_CORE1_SP_EL1_HIGH                   0x00d0
#define ISP_MCU_CPU_CFG_CORE1_SP_EL2_LOW                    0x00d4
#define ISP_MCU_CPU_CFG_CORE1_SP_EL2_HIGH                   0x00d8
#define ISP_MCU_CPU_CFG_CORE1_PC_LOW                        0x00dc
#define ISP_MCU_CPU_CFG_CORE1_PC_HIGH                       0x00e0
#define ISP_MCU_CPU_CFG_GIC_WAKEUP_CTRL                     0x00e4
#define ISP_MCU_CPU_CFG_GIC_WAKEUP_CTRL_GIC_HW_WAKEUP_BYPASS_SHIFT     0
#define ISP_MCU_CPU_CFG_GIC_WAKEUP_CTRL_GIC_HW_WAKEUP_BYPASS_MASK      0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} isp_mcu_cpu_cfg_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgllramen       :  1;
        unsigned int cfgllramimp      :  1;
        unsigned int cfgllramshared   :  1;
        unsigned int broadcastatomicl :  1;
        unsigned int reserved_0       : 12;
        unsigned int _bm_             : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgllram_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgllrambaseaddr : 12;
        unsigned int reserved_0       : 20;
    } reg;
} isp_mcu_cpu_cfg_cfgllrambaseaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcastatomicm :  1;
        unsigned int cfgmmpoison      :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgmm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgend     :  2;
        unsigned int reserved_0 : 14;
        unsigned int _bm_       : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgend_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgsppimp  :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgsppimp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgsppbaseaddr : 13;
        unsigned int reserved_0     : 19;
    } reg;
} isp_mcu_cpu_cfg_cfgsppbaseaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgacelstcmbaseaddr : 16;
        unsigned int reserved_0          : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgacelstcmbaseaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgl2evaimp :  1;
        unsigned int reserved_0  : 15;
        unsigned int _bm_        : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgl2evaimp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgmpidraff2 :  8;
        unsigned int cfgmpidraff3 :  8;
        unsigned int reserved_0   : 16;
    } reg;
} isp_mcu_cpu_cfg_cfgmpidraff_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gicdisable :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} isp_mcu_cpu_cfg_gicdisable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpuhalt0   :  1;
        unsigned int cpuhalt1   :  1;
        unsigned int reserved_0 : 30;
    } reg;
} isp_mcu_cpu_cfg_cpuhalt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_cpu_qdeny    :  1;
        unsigned int clk_cpu_qacceptn :  1;
        unsigned int clk_cpu_qreqn    :  1;
        unsigned int clk_cpu_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} isp_mcu_cpu_cfg_clk_cpu_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_cpu_qdeny    :  1;
        unsigned int clk_dbg_cpu_qacceptn :  1;
        unsigned int clk_dbg_cpu_qreqn    :  1;
        unsigned int clk_dbg_cpu_qactive  :  1;
        unsigned int reserved_0           : 28;
    } reg;
} isp_mcu_cpu_cfg_clk_dbg_cpu_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_atb_qdeny    :  1;
        unsigned int clk_atb_qacceptn :  1;
        unsigned int clk_atb_qreqn    :  1;
        unsigned int clk_atb_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} isp_mcu_cpu_cfg_clk_atb_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_qdeny    :  1;
        unsigned int clk_dbg_qacceptn :  1;
        unsigned int clk_dbg_qreqn    :  1;
        unsigned int clk_dbg_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} isp_mcu_cpu_cfg_clk_dbg_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_intc_qdeny    :  1;
        unsigned int clk_intc_qacceptn :  1;
        unsigned int clk_intc_qreqn    :  1;
        unsigned int clk_intc_qactive  :  1;
        unsigned int reserved_0        : 28;
    } reg;
} isp_mcu_cpu_cfg_clk_intc_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwrqdeny    :  1;
        unsigned int pwrqacceptn :  1;
        unsigned int pwrqreqn    :  1;
        unsigned int pwrqactive  :  1;
        unsigned int reserved_0  : 28;
    } reg;
} isp_mcu_cpu_cfg_pwr_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coreinstrrun :  2;
        unsigned int coreinstrret :  2;
        unsigned int reserved_0   : 28;
    } reg;
} isp_mcu_cpu_cfg_coreinstr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0ppuhwstat : 11;
        unsigned int core1ppuhwstat : 11;
        unsigned int reserved_0     : 10;
    } reg;
} isp_mcu_cpu_cfg_coreppuhwstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clusterppuhwstat : 19;
        unsigned int reserved_0       : 13;
    } reg;
} isp_mcu_cpu_cfg_clusterppuhwstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbgack     :  2;
        unsigned int reserved_0 : 30;
    } reg;
} isp_mcu_cpu_cfg_dbgack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wfi        :  2;
        unsigned int reserved_0 : 30;
    } reg;
} isp_mcu_cpu_cfg_wfi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wfe        :  2;
        unsigned int reserved_0 : 30;
    } reg;
} isp_mcu_cpu_cfg_wfe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gict_allow_ns :  1;
        unsigned int reserved_0    : 31;
    } reg;
} isp_mcu_cpu_cfg_gic_gict_allow_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gicp_allow_ns :  1;
        unsigned int reserved_0    : 31;
    } reg;
} isp_mcu_cpu_cfg_gic_gicp_allow_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gicd_ctlr_ds :  1;
        unsigned int reserved_0   : 31;
    } reg;
} isp_mcu_cpu_cfg_gic_gicd_ctlr_ds_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el0_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el0_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el0_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el0_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el1_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el1_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el1_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el1_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el2_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el2_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_sp_el2_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_sp_el2_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_pc_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_pc_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0_pc_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core0_pc_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el0_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el0_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el0_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el0_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el1_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el1_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el1_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el1_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el2_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el2_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_sp_el2_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_sp_el2_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_pc_low : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_pc_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core1_pc_high : 32;
    } reg;
} isp_mcu_cpu_cfg_core1_pc_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gic_hw_wakeup_bypass :  1;
        unsigned int reserved_0           : 31;
    } reg;
} isp_mcu_cpu_cfg_gic_wakeup_ctrl_t;

#endif
