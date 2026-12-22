/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_vlsu_dgb
 *
 */

#ifndef __BELL_VLSU_DGB_REGIF_H__
#define __BELL_VLSU_DGB_REGIF_H__

#define BEL08_HEAD            0x0000
#define BEL08_TAIL            0x0ffc

#define VLSU_DB0_BASE_0  0x4
#define VLSU_DB0_BASE_1  0x2c
#define VLSU_DB0_BASE_2  0x54
#define VLSU_DB0_BASE_3  0x7c

#define BEL08_VLSU_DB0(base)       base + 0x00
#define BEL08_VLSU_DB0_V_REQ_BUF_IDLE_SHIFT        0
#define BEL08_VLSU_DB0_V_REQ_BUF_IDLE_MASK         0x00000001
#define BEL08_VLSU_DB0_V_SPLIT_IDLE_SHIFT          1
#define BEL08_VLSU_DB0_V_SPLIT_IDLE_MASK           0x00000002
#define BEL08_VLSU_DB0_V_SOB_IDLE_SHIFT            2
#define BEL08_VLSU_DB0_V_SOB_IDLE_MASK             0x00000004
#define BEL08_VLSU_DB0_V_LOB_IDLE_SHIFT            3
#define BEL08_VLSU_DB0_V_LOB_IDLE_MASK             0x00000008
#define BEL08_VLSU_DB0_V_RTN_BUF_IDLE_SHIFT        4
#define BEL08_VLSU_DB0_V_RTN_BUF_IDLE_MASK         0x00000010
#define BEL08_VLSU_DB0_D_REQ_BUF_IDLE_SHIFT        5
#define BEL08_VLSU_DB0_D_REQ_BUF_IDLE_MASK         0x00000020
#define BEL08_VLSU_DB0_D_OST_QUE_IDLE_SHIFT        6
#define BEL08_VLSU_DB0_D_OST_QUE_IDLE_MASK         0x00000040
#define BEL08_VLSU_DB0_D_RTN_BUF_IDLE_SHIFT        7
#define BEL08_VLSU_DB0_D_RTN_BUF_IDLE_MASK         0x00000080
#define BEL08_VLSU_DB0_M_REQ_BUF_IDLE_SHIFT        8
#define BEL08_VLSU_DB0_M_REQ_BUF_IDLE_MASK         0x00000100
#define BEL08_VLSU_DB0_M_OST_BUF_IDLE_SHIFT        9
#define BEL08_VLSU_DB0_M_OST_BUF_IDLE_MASK         0x00000200
#define BEL08_VLSU_DB0_WA_IDLE_SHIFT               10
#define BEL08_VLSU_DB0_WA_IDLE_MASK                0x00000400
#define BEL08_VLSU_DB0_VLSU_RSV0_SHIFT             11
#define BEL08_VLSU_DB0_VLSU_RSV0_MASK              0xfffff800
#define BEL08_VLSU_DB1(base)       base + 0x04
#define BEL08_VLSU_DB1_V_REQ_BUF_FULL_SHIFT        0
#define BEL08_VLSU_DB1_V_REQ_BUF_FULL_MASK         0x00000001
#define BEL08_VLSU_DB1_V_REQ_BUF_EMPTY_SHIFT       1
#define BEL08_VLSU_DB1_V_REQ_BUF_EMPTY_MASK        0x00000002
#define BEL08_VLSU_DB1_V_REQ_BUF_W_IDLE_SHIFT      2
#define BEL08_VLSU_DB1_V_REQ_BUF_W_IDLE_MASK       0x00000004
#define BEL08_VLSU_DB1_V_REQ_BUF_R_IDLE_SHIFT      3
#define BEL08_VLSU_DB1_V_REQ_BUF_R_IDLE_MASK       0x00000008
#define BEL08_VLSU_DB1_V_SPLIT_CMD_FULL_CDT_SHIFT  4
#define BEL08_VLSU_DB1_V_SPLIT_CMD_FULL_CDT_MASK   0x00000010
#define BEL08_VLSU_DB1_V_SPLIT_DAT_FULL_CDT_SHIFT  5
#define BEL08_VLSU_DB1_V_SPLIT_DAT_FULL_CDT_MASK   0x00000020
#define BEL08_VLSU_DB1_V_SPLIT_BULK_IDLE_SHIFT     6
#define BEL08_VLSU_DB1_V_SPLIT_BULK_IDLE_MASK      0x00000040
#define BEL08_VLSU_DB1_V_SPLIT_SG_IDLE_SHIFT       7
#define BEL08_VLSU_DB1_V_SPLIT_SG_IDLE_MASK        0x00000080
#define BEL08_VLSU_DB1_V_RTN_BUF_FSM_IDLE_SHIFT    8
#define BEL08_VLSU_DB1_V_RTN_BUF_FSM_IDLE_MASK     0x00000100
#define BEL08_VLSU_DB1_V_RTN_BUF_FULL_SHIFT        9
#define BEL08_VLSU_DB1_V_RTN_BUF_FULL_MASK         0x00000200
#define BEL08_VLSU_DB1_V_RTN_BUF_EMPTY_SHIFT       10
#define BEL08_VLSU_DB1_V_RTN_BUF_EMPTY_MASK        0x00000400
#define BEL08_VLSU_DB1_V_RTN_BUF_STS_SHIFT         11
#define BEL08_VLSU_DB1_V_RTN_BUF_STS_MASK          0x0007f800
#define BEL08_VLSU_DB1_VLSU_RSV1_SHIFT             19
#define BEL08_VLSU_DB1_VLSU_RSV1_MASK              0xfff80000
#define BEL08_VLSU_DB2(base)       base + 0x08
#define BEL08_VLSU_DB3(base)       base + 0x0c
#define BEL08_VLSU_DB4(base)       base + 0x10
#define BEL08_VLSU_DB5(base)       base + 0x14
#define BEL08_VLSU_DB6(base)       base + 0x18
#define BEL08_VLSU_DB7(base)       base + 0x1c
#define BEL08_VLSU_DB8(base)       base + 0x20
#define BEL08_VLSU_DB8_D_REQ_BUF_FULL_SHIFT        0
#define BEL08_VLSU_DB8_D_REQ_BUF_FULL_MASK         0x00000001
#define BEL08_VLSU_DB8_D_REQ_BUF_EMPTY_SHIFT       1
#define BEL08_VLSU_DB8_D_REQ_BUF_EMPTY_MASK        0x00000002
#define BEL08_VLSU_DB8_D_REQ_BUF_W_IDLE_SHIFT      2
#define BEL08_VLSU_DB8_D_REQ_BUF_W_IDLE_MASK       0x00000004
#define BEL08_VLSU_DB8_D_REQ_BUF_R_IDLE_SHIFT      3
#define BEL08_VLSU_DB8_D_REQ_BUF_R_IDLE_MASK       0x00000008
#define BEL08_VLSU_DB8_D_REQ_BUF_RQ_FULL_CDT_SHIFT 4
#define BEL08_VLSU_DB8_D_REQ_BUF_RQ_FULL_CDT_MASK  0x00000010
#define BEL08_VLSU_DB8_D_REQ_BUF_DSM_FULL_CDT_SHIFT 5
#define BEL08_VLSU_DB8_D_REQ_BUF_DSM_FULL_CDT_MASK  0x00000020
#define BEL08_VLSU_DB8_D_OST_QUE_FSM_IDLE_SHIFT    6
#define BEL08_VLSU_DB8_D_OST_QUE_FSM_IDLE_MASK     0x00000040
#define BEL08_VLSU_DB8_D_OST_QUE_FULL_SHIFT        7
#define BEL08_VLSU_DB8_D_OST_QUE_FULL_MASK         0x00000080
#define BEL08_VLSU_DB8_D_OST_QUE_EMPTY_SHIFT       8
#define BEL08_VLSU_DB8_D_OST_QUE_EMPTY_MASK        0x00000100
#define BEL08_VLSU_DB8_D_RTN_BUF_FSM_IDLE_SHIFT    9
#define BEL08_VLSU_DB8_D_RTN_BUF_FSM_IDLE_MASK     0x00000200
#define BEL08_VLSU_DB8_D_RTN_BUF_FULL_SHIFT        10
#define BEL08_VLSU_DB8_D_RTN_BUF_FULL_MASK         0x00000400
#define BEL08_VLSU_DB8_D_RTN_BUF_EMPTY_SHIFT       11
#define BEL08_VLSU_DB8_D_RTN_BUF_EMPTY_MASK        0x00000800
#define BEL08_VLSU_DB8_VLSU_RSV2_SHIFT             12
#define BEL08_VLSU_DB8_VLSU_RSV2_MASK              0xfffff000
#define BEL08_VLSU_DB9(base)       base + 0x24
#define BEL08_VLSU_DB9_M_REQ_BUF_FULL_SHIFT        0
#define BEL08_VLSU_DB9_M_REQ_BUF_FULL_MASK         0x00000001
#define BEL08_VLSU_DB9_M_REQ_BUF_EMPTY_SHIFT       1
#define BEL08_VLSU_DB9_M_REQ_BUF_EMPTY_MASK        0x00000002
#define BEL08_VLSU_DB9_M_REQ_BUF_FSM_IDLE_SHIFT    2
#define BEL08_VLSU_DB9_M_REQ_BUF_FSM_IDLE_MASK     0x00000004
#define BEL08_VLSU_DB9_M_OST_BUF_WQ_FULL_SHIFT     3
#define BEL08_VLSU_DB9_M_OST_BUF_WQ_FULL_MASK      0x00000008
#define BEL08_VLSU_DB9_M_OST_BUF_WQ_EMPTY_SHIFT    4
#define BEL08_VLSU_DB9_M_OST_BUF_WQ_EMPTY_MASK     0x00000010
#define BEL08_VLSU_DB9_M_OST_BUF_STS_SHIFT         5
#define BEL08_VLSU_DB9_M_OST_BUF_STS_MASK          0x001fffe0
#define BEL08_VLSU_DB9_WA_FULL_CDT_SHIFT           21
#define BEL08_VLSU_DB9_WA_FULL_CDT_MASK            0x00200000
#define BEL08_VLSU_DB9_VLSU_RSV3_SHIFT             22
#define BEL08_VLSU_DB9_VLSU_RSV3_MASK              0xffc00000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel08_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel08_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_req_buf_idle :  1;
        unsigned int v_split_idle   :  1;
        unsigned int v_sob_idle     :  1;
        unsigned int v_lob_idle     :  1;
        unsigned int v_rtn_buf_idle :  1;
        unsigned int d_req_buf_idle :  1;
        unsigned int d_ost_que_idle :  1;
        unsigned int d_rtn_buf_idle :  1;
        unsigned int m_req_buf_idle :  1;
        unsigned int m_ost_buf_idle :  1;
        unsigned int wa_idle        :  1;
        unsigned int vlsu_rsv0      : 21;
    } reg;
} bel08_vlsu_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_req_buf_full       :  1;
        unsigned int v_req_buf_empty      :  1;
        unsigned int v_req_buf_w_idle     :  1;
        unsigned int v_req_buf_r_idle     :  1;
        unsigned int v_split_cmd_full_cdt :  1;
        unsigned int v_split_dat_full_cdt :  1;
        unsigned int v_split_bulk_idle    :  1;
        unsigned int v_split_sg_idle      :  1;
        unsigned int v_rtn_buf_fsm_idle   :  1;
        unsigned int v_rtn_buf_full       :  1;
        unsigned int v_rtn_buf_empty      :  1;
        unsigned int v_rtn_buf_sts        :  8;
        unsigned int vlsu_rsv1            : 13;
    } reg;
} bel08_vlsu_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_sob_sts_l32 : 32;
    } reg;
} bel08_vlsu_db2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_sob_sts_h32 : 32;
    } reg;
} bel08_vlsu_db3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_lob_sts_l32 : 32;
    } reg;
} bel08_vlsu_db4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_lob_sts_h32 : 32;
    } reg;
} bel08_vlsu_db5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_lob_inst_sts_l32 : 32;
    } reg;
} bel08_vlsu_db6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int v_lob_inst_sts_h32 : 32;
    } reg;
} bel08_vlsu_db7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int d_req_buf_full         :  1;
        unsigned int d_req_buf_empty        :  1;
        unsigned int d_req_buf_w_idle       :  1;
        unsigned int d_req_buf_r_idle       :  1;
        unsigned int d_req_buf_rq_full_cdt  :  1;
        unsigned int d_req_buf_dsm_full_cdt :  1;
        unsigned int d_ost_que_fsm_idle     :  1;
        unsigned int d_ost_que_full         :  1;
        unsigned int d_ost_que_empty        :  1;
        unsigned int d_rtn_buf_fsm_idle     :  1;
        unsigned int d_rtn_buf_full         :  1;
        unsigned int d_rtn_buf_empty        :  1;
        unsigned int vlsu_rsv2              : 20;
    } reg;
} bel08_vlsu_db8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m_req_buf_full     :  1;
        unsigned int m_req_buf_empty    :  1;
        unsigned int m_req_buf_fsm_idle :  1;
        unsigned int m_ost_buf_wq_full  :  1;
        unsigned int m_ost_buf_wq_empty :  1;
        unsigned int m_ost_buf_sts      : 16;
        unsigned int wa_full_cdt        :  1;
        unsigned int vlsu_rsv3          : 10;
    } reg;
} bel08_vlsu_db9_t;

#endif
