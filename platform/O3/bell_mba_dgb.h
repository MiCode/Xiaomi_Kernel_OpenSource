/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_mba_dgb
 *
 */

#ifndef __BELL_MBA_DGB_REGIF_H__
#define __BELL_MBA_DGB_REGIF_H__

#define BEL0E_HEAD            0x0000
#define BEL0E_MBAR_DBG0       0x0004
#define BEL0E_MBAR_DBG0_RNB_IDLE_SHIFT          0
#define BEL0E_MBAR_DBG0_RNB_IDLE_MASK           0x00000001
#define BEL0E_MBAR_DBG0_TWB_IDLE_SHIFT          1
#define BEL0E_MBAR_DBG0_TWB_IDLE_MASK           0x00000002
#define BEL0E_MBAR_DBG0_MBC_IDLE_SHIFT          2
#define BEL0E_MBAR_DBG0_MBC_IDLE_MASK           0x00000004
#define BEL0E_MBAR_DBG0_ARB_IDLE_SHIFT          3
#define BEL0E_MBAR_DBG0_ARB_IDLE_MASK           0x00000008
#define BEL0E_MBAR_DBG0_TXB_IDLE_SHIFT          4
#define BEL0E_MBAR_DBG0_TXB_IDLE_MASK           0x00000010
#define BEL0E_MBAR_DBG0_AVB_IDLE_SHIFT          5
#define BEL0E_MBAR_DBG0_AVB_IDLE_MASK           0x00000020
#define BEL0E_MBAR_DBG0_MBAR_IDLE_SHIFT         6
#define BEL0E_MBAR_DBG0_MBAR_IDLE_MASK          0x00000040
#define BEL0E_MBAR_DBG0_MBAR_RSV0_SHIFT         7
#define BEL0E_MBAR_DBG0_MBAR_RSV0_MASK          0xffffff80
#define BEL0E_MBAR_DBG1       0x0008
#define BEL0E_MBAR_DBG1_SERL_FIFO1_FULL_SHIFT   0
#define BEL0E_MBAR_DBG1_SERL_FIFO1_FULL_MASK    0x00000001
#define BEL0E_MBAR_DBG1_SERL_FIFO1_EMPTY_SHIFT  1
#define BEL0E_MBAR_DBG1_SERL_FIFO1_EMPTY_MASK   0x00000002
#define BEL0E_MBAR_DBG1_REQ_REG1_IDLE_SHIFT     2
#define BEL0E_MBAR_DBG1_REQ_REG1_IDLE_MASK      0x00000004
#define BEL0E_MBAR_DBG1_SERL_FIFO0_FULL_SHIFT   3
#define BEL0E_MBAR_DBG1_SERL_FIFO0_FULL_MASK    0x00000008
#define BEL0E_MBAR_DBG1_SERL_FIFO0_EMPTY_SHIFT  4
#define BEL0E_MBAR_DBG1_SERL_FIFO0_EMPTY_MASK   0x00000010
#define BEL0E_MBAR_DBG1_REQ_REG0_IDLE_SHIFT     5
#define BEL0E_MBAR_DBG1_REQ_REG0_IDLE_MASK      0x00000020
#define BEL0E_MBAR_DBG1_REQ_FIFO0_FULL_SHIFT    6
#define BEL0E_MBAR_DBG1_REQ_FIFO0_FULL_MASK     0x00000040
#define BEL0E_MBAR_DBG1_REQ_FIFO0_EMPTY_SHIFT   7
#define BEL0E_MBAR_DBG1_REQ_FIFO0_EMPTY_MASK    0x00000080
#define BEL0E_MBAR_DBG1_REQ_REG_CNT_SHIFT       8
#define BEL0E_MBAR_DBG1_REQ_REG_CNT_MASK        0x00000300
#define BEL0E_MBAR_DBG1_REQ_REG_IDLE_SHIFT      10
#define BEL0E_MBAR_DBG1_REQ_REG_IDLE_MASK       0x00000400
#define BEL0E_MBAR_DBG1_MBAR_RSV1_SHIFT         11
#define BEL0E_MBAR_DBG1_MBAR_RSV1_MASK          0xfffff800
#define BEL0E_MBAR_DBG2       0x000c
#define BEL0E_MBAR_DBG2_TMACP_TX_REQ_SHIFT      0
#define BEL0E_MBAR_DBG2_TMACP_TX_REQ_MASK       0x00000001
#define BEL0E_MBAR_DBG2_TMALD_TX_REQ_SHIFT      1
#define BEL0E_MBAR_DBG2_TMALD_TX_REQ_MASK       0x00000002
#define BEL0E_MBAR_DBG2_SDP_TX_REQ_SHIFT        2
#define BEL0E_MBAR_DBG2_SDP_TX_REQ_MASK         0x00000004
#define BEL0E_MBAR_DBG2_AVB_REQ_REQ_SHIFT       3
#define BEL0E_MBAR_DBG2_AVB_REQ_REQ_MASK        0x00000008
#define BEL0E_MBAR_DBG2_RTY_REQ_REQ_SHIFT       4
#define BEL0E_MBAR_DBG2_RTY_REQ_REQ_MASK        0x00000010
#define BEL0E_MBAR_DBG2_TMACP_TX_GNT_SHIFT      5
#define BEL0E_MBAR_DBG2_TMACP_TX_GNT_MASK       0x00000020
#define BEL0E_MBAR_DBG2_TMALD_TX_GNT_SHIFT      6
#define BEL0E_MBAR_DBG2_TMALD_TX_GNT_MASK       0x00000040
#define BEL0E_MBAR_DBG2_SDP_TX_GNT_SHIFT        7
#define BEL0E_MBAR_DBG2_SDP_TX_GNT_MASK         0x00000080
#define BEL0E_MBAR_DBG2_AVB_REQ_GNT_SHIFT       8
#define BEL0E_MBAR_DBG2_AVB_REQ_GNT_MASK        0x00000100
#define BEL0E_MBAR_DBG2_RTY_REQ_GNT_SHIFT       9
#define BEL0E_MBAR_DBG2_RTY_REQ_GNT_MASK        0x00000200
#define BEL0E_MBAR_DBG2_PIPE_IDLE_SHIFT         10
#define BEL0E_MBAR_DBG2_PIPE_IDLE_MASK          0x00000400
#define BEL0E_MBAR_DBG2_REQ_ARB_IDLE_SHIFT      11
#define BEL0E_MBAR_DBG2_REQ_ARB_IDLE_MASK       0x00000800
#define BEL0E_MBAR_DBG2_MBAR_RSV2_SHIFT         12
#define BEL0E_MBAR_DBG2_MBAR_RSV2_MASK          0xfffff000
#define BEL0E_MBAR_DBG3       0x0010
#define BEL0E_MBAR_DBG3_RREQ_PIPE_IDLE_SHIFT    0
#define BEL0E_MBAR_DBG3_RREQ_PIPE_IDLE_MASK     0x00000001
#define BEL0E_MBAR_DBG3_DSM_REQ_PIPE_IDLE_SHIFT 1
#define BEL0E_MBAR_DBG3_DSM_REQ_PIPE_IDLE_MASK  0x00000002
#define BEL0E_MBAR_DBG3_OST_REQ_BUF_IDLE_SHIFT  2
#define BEL0E_MBAR_DBG3_OST_REQ_BUF_IDLE_MASK   0x00000004
#define BEL0E_MBAR_DBG3_OST_RTN_PIPE_IDLE_SHIFT 3
#define BEL0E_MBAR_DBG3_OST_RTN_PIPE_IDLE_MASK  0x00000008
#define BEL0E_MBAR_DBG3_OST_REQ_VLD_SHIFT       4
#define BEL0E_MBAR_DBG3_OST_REQ_VLD_MASK        0x000ffff0
#define BEL0E_MBAR_DBG3_DSM_REQ_CDT_FULL_SHIFT  20
#define BEL0E_MBAR_DBG3_DSM_REQ_CDT_FULL_MASK   0x00100000
#define BEL0E_MBAR_DBG3_MBAR_RSV3_SHIFT         21
#define BEL0E_MBAR_DBG3_MBAR_RSV3_MASK          0xffe00000
#define BEL0E_MBAR_DBG4       0x0014
#define BEL0E_MBAR_DBG4_MBC_RIDX_SHIFT          0
#define BEL0E_MBAR_DBG4_MBC_RIDX_MASK           0x0000001f
#define BEL0E_MBAR_DBG4_MBC_REN_SHIFT           5
#define BEL0E_MBAR_DBG5       0x0018
#define BEL0E_MBAR_DBG5_MBC_LOCK_CNT_SHIFT      0
#define BEL0E_MBAR_DBG5_MBC_LOCK_CNT_MASK       0x0000001f
#define BEL0E_MBAR_DBG5_MBC_DIRTY_SHIFT         5
#define BEL0E_MBAR_DBG5_MBC_DIRTY_MASK          0x00000020
#define BEL0E_MBAR_DBG5_MBC_DATA_VLD_SHIFT      6
#define BEL0E_MBAR_DBG5_MBC_DATA_VLD_MASK       0x00000040
#define BEL0E_MBAR_DBG5_MBC_TAG_VLD_SHIFT       7
#define BEL0E_MBAR_DBG5_MBC_TAG_VLD_MASK        0x00000080
#define BEL0E_MBAR_DBG5_MBAR_RSV5_SHIFT         14
#define BEL0E_MBAR_DBG5_MBAR_RSV5_MASK          0xffffc000
#define BEL0E_MBAR_DBG6       0x001c
#define BEL0E_MBAR_DBG6_MBC_TAG_SHIFT           0
#define BEL0E_MBAR_DBG6_MBC_TAG_MASK            0x03ffffff
#define BEL0E_MBAR_DBG6_MBAR_RSV6_SHIFT         26
#define BEL0E_MBAR_DBG6_MBAR_RSV6_MASK          0xfc000000
#define BEL0E_MBAR_DBG7       0x0020
#define BEL0E_MBAR_DBG8       0x0024
#define BEL0E_MBAR_DBG9       0x0028
#define BEL0E_MBAR_DBG10      0x002c
#define BEL0E_MBAR_DBG10_VLS_RRSP_REQ_SHIFT     0
#define BEL0E_MBAR_DBG10_VLS_RRSP_REQ_MASK      0x0000000f
#define BEL0E_MBAR_DBG10_VLS_RRSP_GNT_SHIFT     4
#define BEL0E_MBAR_DBG10_VLS_RRSP_GNT_MASK      0x000000f0
#define BEL0E_MBAR_DBG10_VLS_WRSP_CDT_FULL_SHIFT 8
#define BEL0E_MBAR_DBG10_VLS_WRSP_CDT_FULL_MASK  0x00000f00
#define BEL0E_MBAR_DBG10_MBAR_RSV10_SHIFT       12
#define BEL0E_MBAR_DBG10_MBAR_RSV10_MASK        0xfffff000
#define BEL0E_MBAR_DBG11      0x0030
#define BEL0E_MBAR_DBG11_EXCP_OPC_SHIFT         0
#define BEL0E_MBAR_DBG11_EXCP_OPC_MASK          0x0000000f
#define BEL0E_MBAR_DBG11_EXCP_ADDR_SHIFT        4
#define BEL0E_MBAR_DBG11_EXCP_ADDR_MASK         0x00fffff0
#define BEL0E_MBAR_DBG11_EXCP_BLKID_SHIFT       24
#define BEL0E_MBAR_DBG11_EXCP_BLKID_MASK        0x3f000000
#define BEL0E_MBAR_DBG11_MBAR_RSV11_SHIFT       30
#define BEL0E_MBAR_DBG11_MBAR_RSV11_MASK        0xc0000000
#define BEL0E_MBAR_DBG12      0x0034
#define BEL0E_MBAR_DBG12_EXCP_TYPE_SHIFT        0
#define BEL0E_MBAR_DBG12_EXCP_TYPE_MASK         0x00000003
#define BEL0E_TAIL            0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0e_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rnb_idle   :  1;
        unsigned int twb_idle   :  1;
        unsigned int mbc_idle   :  1;
        unsigned int arb_idle   :  1;
        unsigned int txb_idle   :  1;
        unsigned int avb_idle   :  1;
        unsigned int mbar_idle  :  1;
        unsigned int mbar_rsv0  : 25;
    } reg;
} bel0e_mbar_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int serl_fifo1_full  :  1;
        unsigned int serl_fifo1_empty :  1;
        unsigned int req_reg1_idle    :  1;
        unsigned int serl_fifo0_full  :  1;
        unsigned int serl_fifo0_empty :  1;
        unsigned int req_reg0_idle    :  1;
        unsigned int req_fifo0_full   :  1;
        unsigned int req_fifo0_empty  :  1;
        unsigned int req_reg_cnt      :  2;
        unsigned int req_reg_idle     :  1;
        unsigned int mbar_rsv1        : 21;
    } reg;
} bel0e_mbar_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmacp_tx_req :  1;
        unsigned int tmald_tx_req :  1;
        unsigned int sdp_tx_req   :  1;
        unsigned int avb_req_req  :  1;
        unsigned int rty_req_req  :  1;
        unsigned int tmacp_tx_gnt :  1;
        unsigned int tmald_tx_gnt :  1;
        unsigned int sdp_tx_gnt   :  1;
        unsigned int avb_req_gnt  :  1;
        unsigned int rty_req_gnt  :  1;
        unsigned int pipe_idle    :  1;
        unsigned int req_arb_idle :  1;
        unsigned int mbar_rsv2    : 20;
    } reg;
} bel0e_mbar_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rreq_pipe_idle    :  1;
        unsigned int dsm_req_pipe_idle :  1;
        unsigned int ost_req_buf_idle  :  1;
        unsigned int ost_rtn_pipe_idle :  1;
        unsigned int ost_req_vld       : 16;
        unsigned int dsm_req_cdt_full  :  1;
        unsigned int mbar_rsv3         : 11;
    } reg;
} bel0e_mbar_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_ridx   :  5;
        unsigned int mbc_ren    :  1;
        unsigned int reserved_0 : 26;
    } reg;
} bel0e_mbar_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_lock_cnt :  5;
        unsigned int mbc_dirty    :  1;
        unsigned int mbc_data_vld :  1;
        unsigned int mbc_tag_vld  :  1;
        unsigned int reserved_0   :  6;
        unsigned int mbar_rsv5    : 18;
    } reg;
} bel0e_mbar_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_tag    : 26;
        unsigned int mbar_rsv6  :  6;
    } reg;
} bel0e_mbar_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_data_l32 : 32;
    } reg;
} bel0e_mbar_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_data_h32 : 32;
    } reg;
} bel0e_mbar_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int twb_vld    : 32;
    } reg;
} bel0e_mbar_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vls_rrsp_req      :  4;
        unsigned int vls_rrsp_gnt      :  4;
        unsigned int vls_wrsp_cdt_full :  4;
        unsigned int mbar_rsv10        : 20;
    } reg;
} bel0e_mbar_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int excp_opc   :  4;
        unsigned int excp_addr  : 20;
        unsigned int excp_blkid :  6;
        unsigned int mbar_rsv11 :  2;
    } reg;
} bel0e_mbar_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int excp_type  :  2;
        unsigned int reserved_0 : 30;
    } reg;
} bel0e_mbar_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0e_tail_t;

#endif
