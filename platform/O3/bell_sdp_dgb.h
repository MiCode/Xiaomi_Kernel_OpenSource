/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_sdp_dgb
 *
 */

#ifndef __BELL_SDP_DGB_REGIF_H__
#define __BELL_SDP_DGB_REGIF_H__

#define BEL09_HEAD              0x0000
#define BEL09_DBG_SDP_GRP0      0x0004
#define BEL09_DBG_SDP_GRP0_SDP_PSUM_MACH_SHIFT       0
#define BEL09_DBG_SDP_GRP0_SDP_PSUM_MACH_MASK        0x00000007
#define BEL09_DBG_SDP_GRP0_SDP_MAIN_MACH_SHIFT       3
#define BEL09_DBG_SDP_GRP0_SDP_MAIN_MACH_MASK        0x00000038
#define BEL09_DBG_SDP_GRP0_SDP_SUBCMD_DONE_SHIFT     6
#define BEL09_DBG_SDP_GRP0_SDP_SUBCMD_DONE_MASK      0x00000040
#define BEL09_DBG_SDP_GRP0_SDP_SUBCMD_FREE_SHIFT     7
#define BEL09_DBG_SDP_GRP0_SDP_SUBCMD_FREE_MASK      0x00000080
#define BEL09_DBG_SDP_GRP0_SDP2MATRIX_DGNT_SHIFT     8
#define BEL09_DBG_SDP_GRP0_SDP2MATRIX_DGNT_MASK      0x00000100
#define BEL09_DBG_SDP_GRP0_MATRIX2SDP_DREQ_SHIFT     9
#define BEL09_DBG_SDP_GRP0_MATRIX2SDP_DREQ_MASK      0x00000200
#define BEL09_DBG_SDP_GRP0_SDP2AILS_DGNT_SHIFT       10
#define BEL09_DBG_SDP_GRP0_SDP2AILS_DGNT_MASK        0x00000400
#define BEL09_DBG_SDP_GRP0_AILS2SDP_DREQ_SHIFT       11
#define BEL09_DBG_SDP_GRP0_AILS2SDP_DREQ_MASK        0x00000800
#define BEL09_DBG_SDP_GRP0_SDP2AILS_PGNT_SHIFT       12
#define BEL09_DBG_SDP_GRP0_SDP2AILS_PGNT_MASK        0x00001000
#define BEL09_DBG_SDP_GRP0_AILS2SDP_PREQ_SHIFT       13
#define BEL09_DBG_SDP_GRP0_AILS2SDP_PREQ_MASK        0x00002000
#define BEL09_DBG_SDP_GRP0_RSV0_SHIFT                14
#define BEL09_DBG_SDP_GRP0_RSV0_MASK                 0xffffc000
#define BEL09_DBG_SDP_GRP1      0x0008
#define BEL09_DBG_SDP_GRP1_MATRIX2SDP_LAST_DFLG_SHIFT 0
#define BEL09_DBG_SDP_GRP1_MATRIX2SDP_LAST_DFLG_MASK  0x00000001
#define BEL09_DBG_SDP_GRP1_SUBCMD_FIFO_REMPTY_SHIFT  1
#define BEL09_DBG_SDP_GRP1_SUBCMD_FIFO_REMPTY_MASK   0x00000002
#define BEL09_DBG_SDP_GRP1_RSV1_SHIFT                2
#define BEL09_DBG_SDP_GRP1_RSV1_MASK                 0xfffffffc
#define BEL09_TAIL              0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel09_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdp_psum_mach   :  3;
        unsigned int sdp_main_mach   :  3;
        unsigned int sdp_subcmd_done :  1;
        unsigned int sdp_subcmd_free :  1;
        unsigned int sdp2matrix_dgnt :  1;
        unsigned int matrix2sdp_dreq :  1;
        unsigned int sdp2ails_dgnt   :  1;
        unsigned int ails2sdp_dreq   :  1;
        unsigned int sdp2ails_pgnt   :  1;
        unsigned int ails2sdp_preq   :  1;
        unsigned int rsv0            : 18;
    } reg;
} bel09_dbg_sdp_grp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int matrix2sdp_last_dflg :  1;
        unsigned int subcmd_fifo_rempty   :  1;
        unsigned int rsv1                 : 30;
    } reg;
} bel09_dbg_sdp_grp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel09_tail_t;

#endif
