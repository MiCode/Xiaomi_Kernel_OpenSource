/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for smmu_wrapper_vdec
 *
 */

#ifndef __SMMU_WRAPPER_VDEC_REGIF_H__
#define __SMMU_WRAPPER_VDEC_REGIF_H__

#define SMMU_WRAPPER_VDEC_SMMU_TBU0_TIEOFF_CFG                    0x0000
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_TIEOFF_CFG_SC_SMMU_TBU0_UTLB_ROUNDROBIN_SHIFT   0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_TIEOFF_CFG_SC_SMMU_TBU0_UTLB_ROUNDROBIN_MASK    0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_TIEOFF_CFG_SC_SMMU_TBU0_MAX_TOK_TRANS_SHIFT     1
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_TIEOFF_CFG_SC_SMMU_TBU0_MAX_TOK_TRANS_MASK      0x0000007e
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL                   0x0004
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QACTIVE_CG_THRESH_SHIFT 0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QACTIVE_CG_THRESH_MASK  0x0000ffff
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QREQN_CG_SET_SHIFT     16
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QREQN_CG_SET_MASK      0x00010000
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QCH_CG_CTRL_EN_SHIFT   17
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_CTRL_SC_SMMU_TBU0_QCH_CG_CTRL_EN_MASK    0x00020000
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE                  0x0008
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCH_CG_STATE_NXT_SHIFT 0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCH_CG_STATE_NXT_MASK  0x00000003
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCH_CG_STATE_SHIFT    2
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCH_CG_STATE_MASK     0x0000000c
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCTRL_CLKEN_ST_SHIFT  4
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QCTRL_CLKEN_ST_MASK   0x00000010
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QACTIVE_CG_ST_SHIFT   5
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QACTIVE_CG_ST_MASK    0x00000020
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QDENY_CG_ST_SHIFT     6
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QDENY_CG_ST_MASK      0x00000040
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QACCEPTN_CG_ST_SHIFT  7
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QACCEPTN_CG_ST_MASK   0x00000080
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QREQN_CG_ST_SHIFT     8
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_CG_STATE_SC_SMMU_TBU0_QREQN_CG_ST_MASK      0x00000100
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_CTRL                   0x000c
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_CTRL_SC_SMMU_TBU0_QREQN_PD_SHIFT         0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_CTRL_SC_SMMU_TBU0_QREQN_PD_MASK          0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE                  0x0010
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QACTIVE_PD_SHIFT      0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QACTIVE_PD_MASK       0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QDENY_PD_SHIFT        1
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QDENY_PD_MASK         0x00000002
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QACCEPTN_PD_SHIFT     2
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_QCH_PD_STATE_SC_SMMU_TBU0_QACCEPTN_PD_MASK      0x00000004
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_REQ                  0x0014
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_REQ_SC_SMMU_TBU0_PMUSNAPSHOT_REQ_SHIFT 0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_REQ_SC_SMMU_TBU0_PMUSNAPSHOT_REQ_MASK  0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_ACK                  0x0018
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_ACK_SC_SMMU_TBU0_PMUSNAPSHOT_ACK_SHIFT 0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PMU_SNAP_ACK_SC_SMMU_TBU0_PMUSNAPSHOT_ACK_MASK  0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_BYPASS                        0x2004
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_BYPASS_SC_SMMU_TBU0_BYPASS_SHIFT                0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_BYPASS_SC_SMMU_TBU0_BYPASS_MASK                 0x00000001
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PUSH_BYPASS                   0x2008
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PUSH_BYPASS_SC_SMMU_TBU0_PUSH_BYPASS_SHIFT      0
#define SMMU_WRAPPER_VDEC_SMMU_TBU0_PUSH_BYPASS_SC_SMMU_TBU0_PUSH_BYPASS_MASK       0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_utlb_roundrobin :  1;
        unsigned int sc_smmu_tbu0_max_tok_trans   :  6;
        unsigned int reserved_0                   : 25;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_tieoff_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_qactive_cg_thresh : 16;
        unsigned int sc_smmu_tbu0_qreqn_cg_set      :  1;
        unsigned int sc_smmu_tbu0_qch_cg_ctrl_en    :  1;
        unsigned int reserved_0                     : 14;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_qch_cg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_qch_cg_state_nxt :  2;
        unsigned int sc_smmu_tbu0_qch_cg_state     :  2;
        unsigned int sc_smmu_tbu0_qctrl_clken_st   :  1;
        unsigned int sc_smmu_tbu0_qactive_cg_st    :  1;
        unsigned int sc_smmu_tbu0_qdeny_cg_st      :  1;
        unsigned int sc_smmu_tbu0_qacceptn_cg_st   :  1;
        unsigned int sc_smmu_tbu0_qreqn_cg_st      :  1;
        unsigned int reserved_0                    : 23;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_qch_cg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_qreqn_pd :  1;
        unsigned int reserved_0            : 31;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_qch_pd_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_qactive_pd  :  1;
        unsigned int sc_smmu_tbu0_qdeny_pd    :  1;
        unsigned int sc_smmu_tbu0_qacceptn_pd :  1;
        unsigned int reserved_0               : 29;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_qch_pd_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_pmusnapshot_req :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_pmu_snap_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_pmusnapshot_ack :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_pmu_snap_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu0_push_bypass :  1;
        unsigned int reserved_0               : 31;
    } reg;
} smmu_wrapper_vdec_smmu_tbu0_push_bypass_t;

#endif
