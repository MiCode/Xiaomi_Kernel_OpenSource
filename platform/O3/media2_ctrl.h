/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for media2_ctrl
 *
 */

#ifndef __MEDIA2_CTRL_REGIF_H__
#define __MEDIA2_CTRL_REGIF_H__

#define MEDIA2_CTRL_VERSION_S                        0x0000
#define MEDIA2_CTRL_M2_NOC_DISC_REQ                  0x1000
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_TBULL_IDLEREQ_SHIFT  0
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_TBULL_IDLEREQ_MASK   0x00000001
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_ISPSS_IDLEREQ_SHIFT  1
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_ISPSS_IDLEREQ_MASK   0x00000002
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_M2SS_IDLEREQ_SHIFT   2
#define MEDIA2_CTRL_M2_NOC_DISC_REQ_M2_NOC_M2SS_IDLEREQ_MASK    0x00000004
#define MEDIA2_CTRL_M2_NOC_DISC_ACK                  0x1004
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_VENC_IDLE_SHIFT      0
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_VENC_IDLE_MASK       0x00000001
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_VENC_IDLEACK_SHIFT   1
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_VENC_IDLEACK_MASK    0x00000002
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_TBULL_IDLE_SHIFT     2
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_TBULL_IDLE_MASK      0x00000004
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_TBULL_IDLEACK_SHIFT  3
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_TBULL_IDLEACK_MASK   0x00000008
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_ISPSS_IDLE_SHIFT     4
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_ISPSS_IDLE_MASK      0x00000010
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_ISPSS_IDLEACK_SHIFT  5
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_ISPSS_IDLEACK_MASK   0x00000020
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_M2SS_IDLE_SHIFT      6
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_M2SS_IDLE_MASK       0x00000040
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_M2SS_IDLEACK_SHIFT   7
#define MEDIA2_CTRL_M2_NOC_DISC_ACK_M2_NOC_M2SS_IDLEACK_MASK    0x00000080
#define MEDIA2_CTRL_ISP_NOC_DISC_REQ                 0x1008
#define MEDIA2_CTRL_ISP_NOC_DISC_REQ_ISP_NOC_MCUSS_IDLEREQ_SHIFT 0
#define MEDIA2_CTRL_ISP_NOC_DISC_REQ_ISP_NOC_MCUSS_IDLEREQ_MASK  0x00000001
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK                 0x100c
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_PE_IDLE_SHIFT      0
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_PE_IDLE_MASK       0x00000001
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_PE_IDLEACK_SHIFT   1
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_PE_IDLEACK_MASK    0x00000002
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_MCUSS_IDLE_SHIFT   2
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_MCUSS_IDLE_MASK    0x00000004
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_MCUSS_IDLEACK_SHIFT 3
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_MCUSS_IDLEACK_MASK  0x00000008
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR1_IDLE_SHIFT   4
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR1_IDLE_MASK    0x00000010
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR1_IDLEACK_SHIFT 5
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR1_IDLEACK_MASK  0x00000020
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR0_IDLE_SHIFT   6
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR0_IDLE_MASK    0x00000040
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR0_IDLEACK_SHIFT 7
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHR0_IDLEACK_MASK  0x00000080
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHD_IDLE_SHIFT    8
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHD_IDLE_MASK     0x00000100
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHD_IDLEACK_SHIFT 9
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_FEHD_IDLEACK_MASK  0x00000200
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_CVELA_IDLE_SHIFT   10
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_CVELA_IDLE_MASK    0x00000400
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_CVELA_IDLEACK_SHIFT 11
#define MEDIA2_CTRL_ISP_NOC_DISC_ACK_ISP_NOC_CVELA_IDLEACK_MASK  0x00000800
#define MEDIA2_CTRL_PROCM_CFG_0_L                    0x1400
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_CLEAR_SHIFT             0
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_CLEAR_MASK              0x00000001
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_RO_SEL_SHIFT            1
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_RO_SEL_MASK             0x000000fe
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_TIMER_SEL_SHIFT         8
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_TIMER_SEL_MASK          0x00000300
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_RO_CLK_DIV_SHIFT        10
#define MEDIA2_CTRL_PROCM_CFG_0_L_PROCM_RO_CLK_DIV_MASK         0x00000400
#define MEDIA2_CTRL_PROCM_CFG_1_L                    0x1404
#define MEDIA2_CTRL_PROCM_CFG_1_L_PROCM_RO_EN_SHIFT             0
#define MEDIA2_CTRL_PROCM_CFG_1_L_PROCM_RO_EN_MASK              0x00000001
#define MEDIA2_CTRL_PROCM_CFG_1_L_PROCM_RO_DBG_CLK_DIV_SHIFT    1
#define MEDIA2_CTRL_PROCM_CFG_1_L_PROCM_RO_DBG_CLK_DIV_MASK     0x0000007e
#define MEDIA2_CTRL_PROCM_CLK_GT_L_SET               0x1408
#define MEDIA2_CTRL_PROCM_CLK_GT_L_SET_PROCM_CLK_GT_SHIFT       0
#define MEDIA2_CTRL_PROCM_CLK_GT_L_CLR               0x140c
#define MEDIA2_CTRL_PROCM_CLK_GT_L_CLR_PROCM_CLK_GT_SHIFT       0
#define MEDIA2_CTRL_PROCM_CLK_GT_L_READ              0x1410
#define MEDIA2_CTRL_PROCM_CLK_GT_L_READ_PROCM_CLK_GT_SHIFT      0
#define MEDIA2_CTRL_PROCM_CLK_GT_L_READ_PROCM_CLK_GT_MASK       0x00000001
#define MEDIA2_CTRL_PROCM_DOUT_L                     0x1414
#define MEDIA2_CTRL_PROCM_DOUT_L_PROCM_DOUT_SHIFT               0
#define MEDIA2_CTRL_PROCM_DOUT_L_PROCM_DOUT_MASK                0x01ffffff
#define MEDIA2_CTRL_PERF_GATE_BYPASS                 0x1500
#define MEDIA2_CTRL_PERF_GATE_BYPASS_PERF_GATE_BYPASS_SHIFT     0
#define MEDIA2_CTRL_PERF_GATE_BYPASS_PERF_GATE_BYPASS_MASK      0x00000001
#define MEDIA2_CTRL_MEDIA2_MEM_CFG_REG_0             0x1800
#define MEDIA2_CTRL_MEDIA2_MEM_CFG_REG_1             0x1804
#define MEDIA2_CTRL_MEDIA2_MEM_CFG_REG_2             0x1808
#define MEDIA2_CTRL_VENC_CTRL                        0x1830
#define MEDIA2_CTRL_VENC_CTRL_VENC_TC_CLEAR_SHIFT               0
#define MEDIA2_CTRL_VENC_CTRL_VENC_TC_CLEAR_MASK                0x00000001
#define MEDIA2_CTRL_NS_FIREWALL_ST                   0x2000
#define MEDIA2_CTRL_NS_FIREWALL_ST_NS_FW_CLEAR_SHIFT            0
#define MEDIA2_CTRL_NS_FIREWALL_ST_NS_FW_PERROR_SHIFT           1
#define MEDIA2_CTRL_NS_FIREWALL_ST_NS_FW_PERROR_MASK            0x00000002
#define MEDIA2_CTRL_NS_FIREWALL_ST_NS_FW_FAIL_PMID_SHIFT        8
#define MEDIA2_CTRL_NS_FIREWALL_ST_NS_FW_FAIL_PMID_MASK         0x0000ff00
#define MEDIA2_CTRL_NS_FIREWALL_FAIL_ADDR            0x2004
#define MEDIA2_CTRL_TESTPIN_SEL                      0x2010
#define MEDIA2_CTRL_TESTPIN_SEL_SC_TESTPIN_SEL_SHIFT            0
#define MEDIA2_CTRL_TESTPIN_SEL_SC_TESTPIN_SEL_MASK             0x00000001
#define MEDIA2_CTRL_BIST_SEL_ST                      0x3000
#define MEDIA2_CTRL_BIST_SEL_ST_SC_M2_SEL_TCU_BIST_SHIFT        0
#define MEDIA2_CTRL_BIST_SEL_ST_SC_M2_SEL_TCU_BIST_MASK         0x00000001
#define MEDIA2_CTRL_UB_CTRL                          0x3040
#define MEDIA2_CTRL_UB_CTRL_UB_CHECKBIT_SHIFT                   0
#define MEDIA2_CTRL_UB_CTRL_UB_CHECKBIT_MASK                    0x0000ffff
#define MEDIA2_CTRL_VERSION_E                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} media2_ctrl_version_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2_noc_tbull_idlereq :  1;
        unsigned int m2_noc_ispss_idlereq :  1;
        unsigned int m2_noc_m2ss_idlereq  :  1;
        unsigned int reserved_0           : 13;
        unsigned int _bm_                 : 16;
    } reg;
} media2_ctrl_m2_noc_disc_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2_noc_venc_idle     :  1;
        unsigned int m2_noc_venc_idleack  :  1;
        unsigned int m2_noc_tbull_idle    :  1;
        unsigned int m2_noc_tbull_idleack :  1;
        unsigned int m2_noc_ispss_idle    :  1;
        unsigned int m2_noc_ispss_idleack :  1;
        unsigned int m2_noc_m2ss_idle     :  1;
        unsigned int m2_noc_m2ss_idleack  :  1;
        unsigned int reserved_0           : 24;
    } reg;
} media2_ctrl_m2_noc_disc_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_mcuss_idlereq :  1;
        unsigned int reserved_0            : 15;
        unsigned int _bm_                  : 16;
    } reg;
} media2_ctrl_isp_noc_disc_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_pe_idle       :  1;
        unsigned int isp_noc_pe_idleack    :  1;
        unsigned int isp_noc_mcuss_idle    :  1;
        unsigned int isp_noc_mcuss_idleack :  1;
        unsigned int isp_noc_fehr1_idle    :  1;
        unsigned int isp_noc_fehr1_idleack :  1;
        unsigned int isp_noc_fehr0_idle    :  1;
        unsigned int isp_noc_fehr0_idleack :  1;
        unsigned int isp_noc_fehd_idle     :  1;
        unsigned int isp_noc_fehd_idleack  :  1;
        unsigned int isp_noc_cvela_idle    :  1;
        unsigned int isp_noc_cvela_idleack :  1;
        unsigned int reserved_0            : 20;
    } reg;
} media2_ctrl_isp_noc_disc_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clear      :  1;
        unsigned int procm_ro_sel     :  7;
        unsigned int procm_timer_sel  :  2;
        unsigned int procm_ro_clk_div :  1;
        unsigned int reserved_0       : 21;
    } reg;
} media2_ctrl_procm_cfg_0_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_en          :  1;
        unsigned int procm_ro_dbg_clk_div :  6;
        unsigned int reserved_0           : 25;
    } reg;
} media2_ctrl_procm_cfg_1_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clk_gt :  1;
        unsigned int reserved_0   : 31;
    } reg;
} media2_ctrl_procm_clk_gt_l_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clk_gt :  1;
        unsigned int reserved_0   : 31;
    } reg;
} media2_ctrl_procm_clk_gt_l_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clk_gt :  1;
        unsigned int reserved_0   : 31;
    } reg;
} media2_ctrl_procm_clk_gt_l_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_dout : 25;
        unsigned int reserved_0 :  7;
    } reg;
} media2_ctrl_procm_dout_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_gate_bypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media2_ctrl_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_0 : 32;
    } reg;
} media2_ctrl_media2_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_1 : 32;
    } reg;
} media2_ctrl_media2_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_2 : 32;
    } reg;
} media2_ctrl_media2_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_tc_clear :  1;
        unsigned int reserved_0    : 31;
    } reg;
} media2_ctrl_venc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_clear     :  1;
        unsigned int ns_fw_perror    :  1;
        unsigned int reserved_0      :  6;
        unsigned int ns_fw_fail_pmid :  8;
        unsigned int reserved_1      : 16;
    } reg;
} media2_ctrl_ns_firewall_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_fw_fail_paddr : 32;
    } reg;
} media2_ctrl_ns_firewall_fail_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_testpin_sel :  1;
        unsigned int reserved_0     : 31;
    } reg;
} media2_ctrl_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_m2_sel_tcu_bist :  1;
        unsigned int reserved_0         : 31;
    } reg;
} media2_ctrl_bist_sel_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_checkbit : 16;
        unsigned int reserved_0  : 16;
    } reg;
} media2_ctrl_ub_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2_ctrl_version_end : 32;
    } reg;
} media2_ctrl_version_e_t;

#endif
