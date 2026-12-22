/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pcie_eth_smmu_sctrl
 *
 */

#ifndef __PCIE_ETH_SMMU_SCTRL_REGIF_H__
#define __PCIE_ETH_SMMU_SCTRL_REGIF_H__

#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_TIEOFF_CFG                      0x0014
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_TIEOFF_CFG_SC_TBU_PCIE4_UTLB_ROUNDROBIN_SHIFT   0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_TIEOFF_CFG_SC_TBU_PCIE4_UTLB_ROUNDROBIN_MASK    0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_TIEOFF_CFG_SC_TBU_PCIE4_MAX_TOK_TRANS_SHIFT     1
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_TIEOFF_CFG_SC_TBU_PCIE4_MAX_TOK_TRANS_MASK      0x0000007e
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL                     0x0018
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QACTIVE_CG_THRESH_SHIFT 0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QACTIVE_CG_THRESH_MASK  0x0000ffff
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QREQN_CG_SET_SHIFT     16
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QREQN_CG_SET_MASK      0x00010000
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QCH_CG_CTRL_EN_SHIFT   17
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_CTRL_SC_TBU_PCIE4_QCH_CG_CTRL_EN_MASK    0x00020000
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE                    0x001c
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCH_CG_STATE_NXT_SHIFT 0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCH_CG_STATE_NXT_MASK  0x00000003
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCH_CG_STATE_SHIFT    2
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCH_CG_STATE_MASK     0x0000000c
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCTRL_CLKEN_ST_SHIFT  4
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QCTRL_CLKEN_ST_MASK   0x00000010
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QACTIVE_CG_ST_SHIFT   5
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QACTIVE_CG_ST_MASK    0x00000020
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QDENY_CG_ST_SHIFT     6
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QDENY_CG_ST_MASK      0x00000040
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QACCEPTN_CG_ST_SHIFT  7
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QACCEPTN_CG_ST_MASK   0x00000080
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QREQN_CG_ST_SHIFT     8
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_CG_STATE_SC_TBU_PCIE4_QREQN_CG_ST_MASK      0x00000100
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_CTRL                     0x0020
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_CTRL_SC_TBU_PCIE4_QREQN_PD_SHIFT         0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_CTRL_SC_TBU_PCIE4_QREQN_PD_MASK          0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE                    0x0024
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QACTIVE_PD_SHIFT      0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QACTIVE_PD_MASK       0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QDENY_PD_SHIFT        1
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QDENY_PD_MASK         0x00000002
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QACCEPTN_PD_SHIFT     2
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_QCH_PD_STATE_SC_TBU_PCIE4_QACCEPTN_PD_MASK      0x00000004
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_REQ                    0x0028
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_REQ_SC_TBU_PCIE4_PMUSNAPSHOT_REQ_SHIFT 0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_REQ_SC_TBU_PCIE4_PMUSNAPSHOT_REQ_MASK  0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_ACK                    0x002c
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_ACK_SC_TBU_PCIE4_PMUSNAPSHOT_ACK_SHIFT 0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PMU_SNAP_ACK_SC_TBU_PCIE4_PMUSNAPSHOT_ACK_MASK  0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_TIEOFF_CFG                        0x1014
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_TIEOFF_CFG_SC_TBU_ETH_UTLB_ROUNDROBIN_SHIFT       0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_TIEOFF_CFG_SC_TBU_ETH_UTLB_ROUNDROBIN_MASK        0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_TIEOFF_CFG_SC_TBU_ETH_MAX_TOK_TRANS_SHIFT         1
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_TIEOFF_CFG_SC_TBU_ETH_MAX_TOK_TRANS_MASK          0x0000007e
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL                       0x1018
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QACTIVE_CG_THRESH_SHIFT    0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QACTIVE_CG_THRESH_MASK     0x0000ffff
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QREQN_CG_SET_SHIFT         16
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QREQN_CG_SET_MASK          0x00010000
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QCH_CG_CTRL_EN_SHIFT       17
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_CTRL_SC_TBU_ETH_QCH_CG_CTRL_EN_MASK        0x00020000
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE                      0x101c
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCH_CG_STATE_NXT_SHIFT    0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCH_CG_STATE_NXT_MASK     0x00000003
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCH_CG_STATE_SHIFT        2
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCH_CG_STATE_MASK         0x0000000c
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCTRL_CLKEN_ST_SHIFT      4
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QCTRL_CLKEN_ST_MASK       0x00000010
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QACTIVE_CG_ST_SHIFT       5
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QACTIVE_CG_ST_MASK        0x00000020
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QDENY_CG_ST_SHIFT         6
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QDENY_CG_ST_MASK          0x00000040
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QACCEPTN_CG_ST_SHIFT      7
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QACCEPTN_CG_ST_MASK       0x00000080
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QREQN_CG_ST_SHIFT         8
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_CG_STATE_SC_TBU_ETH_QREQN_CG_ST_MASK          0x00000100
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_CTRL                       0x1020
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_CTRL_SC_TBU_ETH_QREQN_PD_SHIFT             0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_CTRL_SC_TBU_ETH_QREQN_PD_MASK              0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE                      0x1024
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QACTIVE_PD_SHIFT          0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QACTIVE_PD_MASK           0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QDENY_PD_SHIFT            1
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QDENY_PD_MASK             0x00000002
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QACCEPTN_PD_SHIFT         2
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_QCH_PD_STATE_SC_TBU_ETH_QACCEPTN_PD_MASK          0x00000004
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_REQ                      0x1028
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_REQ_SC_TBU_ETH_PMUSNAPSHOT_REQ_SHIFT     0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_REQ_SC_TBU_ETH_PMUSNAPSHOT_REQ_MASK      0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_ACK                      0x102c
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_ACK_SC_TBU_ETH_PMUSNAPSHOT_ACK_SHIFT     0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PMU_SNAP_ACK_SC_TBU_ETH_PMUSNAPSHOT_ACK_MASK      0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_BYPASS                          0x2004
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_BYPASS_SC_TBU_PCIE4_BYPASS_SHIFT                0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_BYPASS_SC_TBU_PCIE4_BYPASS_MASK                 0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PUSH_BYPASS                     0x2008
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PUSH_BYPASS_SC_TBU_PCIE4_PUSH_BYPASS_SHIFT      0
#define PCIE_ETH_SMMU_SCTRL_TBU_PCIE4_PUSH_BYPASS_SC_TBU_PCIE4_PUSH_BYPASS_MASK       0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_BYPASS                            0x3004
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_BYPASS_SC_TBU_ETH_BYPASS_SHIFT                    0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_BYPASS_SC_TBU_ETH_BYPASS_MASK                     0x00000001
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PUSH_BYPASS                       0x3008
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PUSH_BYPASS_SC_TBU_ETH_PUSH_BYPASS_SHIFT          0
#define PCIE_ETH_SMMU_SCTRL_TBU_ETH_PUSH_BYPASS_SC_TBU_ETH_PUSH_BYPASS_MASK           0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_utlb_roundrobin :  1;
        unsigned int sc_tbu_pcie4_max_tok_trans   :  6;
        unsigned int reserved_0                   : 25;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_tieoff_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_qactive_cg_thresh : 16;
        unsigned int sc_tbu_pcie4_qreqn_cg_set      :  1;
        unsigned int sc_tbu_pcie4_qch_cg_ctrl_en    :  1;
        unsigned int reserved_0                     : 14;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_qch_cg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_qch_cg_state_nxt :  2;
        unsigned int sc_tbu_pcie4_qch_cg_state     :  2;
        unsigned int sc_tbu_pcie4_qctrl_clken_st   :  1;
        unsigned int sc_tbu_pcie4_qactive_cg_st    :  1;
        unsigned int sc_tbu_pcie4_qdeny_cg_st      :  1;
        unsigned int sc_tbu_pcie4_qacceptn_cg_st   :  1;
        unsigned int sc_tbu_pcie4_qreqn_cg_st      :  1;
        unsigned int reserved_0                    : 23;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_qch_cg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_qreqn_pd :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_qch_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_qactive_pd  :  1;
        unsigned int sc_tbu_pcie4_qdeny_pd    :  1;
        unsigned int sc_tbu_pcie4_qacceptn_pd :  1;
        unsigned int reserved_0               : 29;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_qch_pd_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_pmusnapshot_req :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_pmu_snap_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_pmusnapshot_ack :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_pmu_snap_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_utlb_roundrobin :  1;
        unsigned int sc_tbu_eth_max_tok_trans   :  6;
        unsigned int reserved_0                 : 25;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_tieoff_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_qactive_cg_thresh : 16;
        unsigned int sc_tbu_eth_qreqn_cg_set      :  1;
        unsigned int sc_tbu_eth_qch_cg_ctrl_en    :  1;
        unsigned int reserved_0                   : 14;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_qch_cg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_qch_cg_state_nxt :  2;
        unsigned int sc_tbu_eth_qch_cg_state     :  2;
        unsigned int sc_tbu_eth_qctrl_clken_st   :  1;
        unsigned int sc_tbu_eth_qactive_cg_st    :  1;
        unsigned int sc_tbu_eth_qdeny_cg_st      :  1;
        unsigned int sc_tbu_eth_qacceptn_cg_st   :  1;
        unsigned int sc_tbu_eth_qreqn_cg_st      :  1;
        unsigned int reserved_0                  : 23;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_qch_cg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_qreqn_pd :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_qch_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_qactive_pd  :  1;
        unsigned int sc_tbu_eth_qdeny_pd    :  1;
        unsigned int sc_tbu_eth_qacceptn_pd :  1;
        unsigned int reserved_0             : 29;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_qch_pd_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_pmusnapshot_req :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_pmu_snap_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_pmusnapshot_ack :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_pmu_snap_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_push_bypass :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_pcie4_push_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_bypass :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_push_bypass :  1;
        unsigned int reserved_0             : 31;
    } reg;
} pcie_eth_smmu_sctrl_tbu_eth_push_bypass_t;

#endif
