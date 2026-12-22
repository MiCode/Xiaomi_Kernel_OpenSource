/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_ail_dgb
 *
 */

#ifndef __BELL_AIL_DGB_REGIF_H__
#define __BELL_AIL_DGB_REGIF_H__

#define BEL0F_HEAD            0x0000
#define BEL0F_AILS_DBG0       0x0004
#define BEL0F_AILS_DBG0_DONE_TILE_NUM_SHIFT    0
#define BEL0F_AILS_DBG0_DONE_TILE_NUM_MASK     0x0000ffff
#define BEL0F_AILS_DBG0_RC_TILE_NUM_SHIFT      16
#define BEL0F_AILS_DBG0_RC_TILE_NUM_MASK       0xffff0000
#define BEL0F_AILS_DBG1       0x0008
#define BEL0F_AILS_DBG1_CMD_FIFO_EMPTY_SHIFT   0
#define BEL0F_AILS_DBG1_CMD_FIFO_EMPTY_MASK    0x00000001
#define BEL0F_AILS_DBG1_CMD_FIFO_FULL_SHIFT    1
#define BEL0F_AILS_DBG1_CMD_FIFO_FULL_MASK     0x00000002
#define BEL0F_AILS_DBG1_SUBCMD_ACT_RDY_SHIFT   2
#define BEL0F_AILS_DBG1_SUBCMD_ACT_RDY_MASK    0x00000004
#define BEL0F_AILS_DBG1_SUBCMD_WEIGHT_RDY_SHIFT 3
#define BEL0F_AILS_DBG1_SUBCMD_WEIGHT_RDY_MASK  0x00000008
#define BEL0F_AILS_DBG1_SUBCMD_PARA_RDY_SHIFT  4
#define BEL0F_AILS_DBG1_SUBCMD_PARA_RDY_MASK   0x00000010
#define BEL0F_AILS_DBG1_SUBCMD_ELW_RDY_SHIFT   5
#define BEL0F_AILS_DBG1_SUBCMD_ELW_RDY_MASK    0x00000020
#define BEL0F_AILS_DBG1_SUBCMD_WR_RDY_SHIFT    6
#define BEL0F_AILS_DBG1_SUBCMD_WR_RDY_MASK     0x00000040
#define BEL0F_AILS_DBG1_RSV14_SHIFT            7
#define BEL0F_AILS_DBG1_RSV14_MASK             0xffffff80
#define BEL0F_AILS_DBG2       0x000c
#define BEL0F_AILS_DBG2_WT_DSM_CREDIT_SHIFT    0
#define BEL0F_AILS_DBG2_WT_DSM_CREDIT_MASK     0x000000ff
#define BEL0F_AILS_DBG2_L0B_CREDIT_SHIFT       8
#define BEL0F_AILS_DBG2_L0B_CREDIT_MASK        0x0000ff00
#define BEL0F_AILS_DBG2_FM_DSM_CREDIT_SHIFT    16
#define BEL0F_AILS_DBG2_FM_DSM_CREDIT_MASK     0x00ff0000
#define BEL0F_AILS_DBG2_L0A_CREDIT_SHIFT       24
#define BEL0F_AILS_DBG2_L0A_CREDIT_MASK        0xff000000
#define BEL0F_AILS_DBG3       0x0010
#define BEL0F_AILS_DBG3_ELW_DSM_CREDIT_SHIFT   0
#define BEL0F_AILS_DBG3_ELW_DSM_CREDIT_MASK    0x000000ff
#define BEL0F_AILS_DBG3_PARA_DSM_CREDIT_SHIFT  8
#define BEL0F_AILS_DBG3_PARA_DSM_CREDIT_MASK   0x0000ff00
#define BEL0F_AILS_DBG3_ELW_GNT_SHIFT          16
#define BEL0F_AILS_DBG3_ELW_GNT_MASK           0x00010000
#define BEL0F_AILS_DBG3_ELW_REQ_SHIFT          17
#define BEL0F_AILS_DBG3_ELW_REQ_MASK           0x00020000
#define BEL0F_AILS_DBG3_PARA_GNT_SHIFT         18
#define BEL0F_AILS_DBG3_PARA_GNT_MASK          0x00040000
#define BEL0F_AILS_DBG3_PARA_REQ_SHIFT         19
#define BEL0F_AILS_DBG3_PARA_REQ_MASK          0x00080000
#define BEL0F_AILS_DBG3_RSV15_SHIFT            20
#define BEL0F_AILS_DBG3_RSV15_MASK             0xfff00000
#define BEL0F_AILS_DBG4       0x0014
#define BEL0F_AILS_DBG5       0x0018
#define BEL0F_AILS_DBG6       0x001c
#define BEL0F_AILS_DBG7       0x0020
#define BEL0F_AILS_DBG8       0x0024
#define BEL0F_AILS_DBG9       0x0028
#define BEL0F_AILS_DBG10      0x002c
#define BEL0F_AILS_DBG11      0x0030
#define BEL0F_AILS_DBG12      0x0034
#define BEL0F_AILS_DBG13      0x0038
#define BEL0F_AILS_DBG14      0x003c
#define BEL0F_AILS_DBG15      0x0040
#define BEL0F_AILS_DBG16      0x0044
#define BEL0F_AILS_DBG17      0x0048
#define BEL0F_AILS_DBG18      0x0050
#define BEL0F_AILS_DBG19      0x0054
#define BEL0F_TAIL            0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0f_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int done_tile_num : 16;
        unsigned int rc_tile_num   : 16;
    } reg;
} bel0f_ails_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_fifo_empty    :  1;
        unsigned int cmd_fifo_full     :  1;
        unsigned int subcmd_act_rdy    :  1;
        unsigned int subcmd_weight_rdy :  1;
        unsigned int subcmd_para_rdy   :  1;
        unsigned int subcmd_elw_rdy    :  1;
        unsigned int subcmd_wr_rdy     :  1;
        unsigned int rsv14             : 25;
    } reg;
} bel0f_ails_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wt_dsm_credit :  8;
        unsigned int l0b_credit    :  8;
        unsigned int fm_dsm_credit :  8;
        unsigned int l0a_credit    :  8;
    } reg;
} bel0f_ails_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int elw_dsm_credit  :  8;
        unsigned int para_dsm_credit :  8;
        unsigned int elw_gnt         :  1;
        unsigned int elw_req         :  1;
        unsigned int para_gnt        :  1;
        unsigned int para_req        :  1;
        unsigned int rsv15           : 12;
    } reg;
} bel0f_ails_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int para_sdp_num : 32;
    } reg;
} bel0f_ails_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int elw_sdp_num : 32;
    } reg;
} bel0f_ails_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv0       : 32;
    } reg;
} bel0f_ails_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv1       : 32;
    } reg;
} bel0f_ails_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv2       : 32;
    } reg;
} bel0f_ails_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv3       : 32;
    } reg;
} bel0f_ails_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv4       : 32;
    } reg;
} bel0f_ails_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv5       : 32;
    } reg;
} bel0f_ails_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv6       : 32;
    } reg;
} bel0f_ails_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv7       : 32;
    } reg;
} bel0f_ails_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv8       : 32;
    } reg;
} bel0f_ails_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv9       : 32;
    } reg;
} bel0f_ails_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv10      : 32;
    } reg;
} bel0f_ails_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv11      : 32;
    } reg;
} bel0f_ails_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv12      : 32;
    } reg;
} bel0f_ails_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv13      : 32;
    } reg;
} bel0f_ails_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0f_tail_t;

#endif
