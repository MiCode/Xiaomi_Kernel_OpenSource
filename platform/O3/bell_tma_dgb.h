/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_tma_dgb
 *
 */

#ifndef __BELL_TMA_DGB_REGIF_H__
#define __BELL_TMA_DGB_REGIF_H__

#define BEL0A_HEAD           0x0000
#define BEL0A_TMA_DBG0       0x0004
#define BEL0A_TMA_DBG0_LD2DSM_INST_RCV_SHIFT   0
#define BEL0A_TMA_DBG0_LD2DSM_INST_RCV_MASK    0x0000ffff
#define BEL0A_TMA_DBG0_LD2DSM_INST_DONE_SHIFT  16
#define BEL0A_TMA_DBG0_LD2DSM_INST_DONE_MASK   0xffff0000
#define BEL0A_TMA_DBG1       0x0008
#define BEL0A_TMA_DBG1_LD2L1B_INST_RCV_SHIFT   0
#define BEL0A_TMA_DBG1_LD2L1B_INST_RCV_MASK    0x0000ffff
#define BEL0A_TMA_DBG1_LD2L1B_INST_DONE_SHIFT  16
#define BEL0A_TMA_DBG1_LD2L1B_INST_DONE_MASK   0xffff0000
#define BEL0A_TMA_DBG2       0x000c
#define BEL0A_TMA_DBG2_ST_INST_RCV_SHIFT       0
#define BEL0A_TMA_DBG2_ST_INST_RCV_MASK        0x0000ffff
#define BEL0A_TMA_DBG2_ST_INST_DONE_SHIFT      16
#define BEL0A_TMA_DBG2_ST_INST_DONE_MASK       0xffff0000
#define BEL0A_TMA_DBG3       0x0010
#define BEL0A_TMA_DBG3_CP_INST_RCV_SHIFT       0
#define BEL0A_TMA_DBG3_CP_INST_RCV_MASK        0x0000ffff
#define BEL0A_TMA_DBG3_CP_INST_DONE_SHIFT      16
#define BEL0A_TMA_DBG3_CP_INST_DONE_MASK       0xffff0000
#define BEL0A_TMA_DBG4       0x0014
#define BEL0A_TMA_DBG4_RD_DSM_SEND_SHIFT       0
#define BEL0A_TMA_DBG4_RD_DSM_SEND_MASK        0x0000ffff
#define BEL0A_TMA_DBG4_RD_DSM_RCV_SHIFT        16
#define BEL0A_TMA_DBG4_RD_DSM_RCV_MASK         0xffff0000
#define BEL0A_TMA_DBG5       0x0018
#define BEL0A_TMA_DBG5_WR_DSM_SEND_SHIFT       0
#define BEL0A_TMA_DBG5_WR_DSM_SEND_MASK        0x0000ffff
#define BEL0A_TMA_DBG5_WR_DSM_RCV_SHIFT        16
#define BEL0A_TMA_DBG5_WR_DSM_RCV_MASK         0xffff0000
#define BEL0A_TMA_DBG6       0x001c
#define BEL0A_TMA_DBG6_RD_GM_SEND_SHIFT        0
#define BEL0A_TMA_DBG6_RD_GM_SEND_MASK         0x0000ffff
#define BEL0A_TMA_DBG6_RD_GM_RCV_SHIFT         16
#define BEL0A_TMA_DBG6_RD_GM_RCV_MASK          0xffff0000
#define BEL0A_TMA_DBG7       0x0020
#define BEL0A_TMA_DBG7_WR_GM_SEND_SHIFT        0
#define BEL0A_TMA_DBG7_WR_GM_SEND_MASK         0x0000ffff
#define BEL0A_TMA_DBG7_WR_GM_RCV_SHIFT         16
#define BEL0A_TMA_DBG7_WR_GM_RCV_MASK          0xffff0000
#define BEL0A_TMA_DBG8       0x0024
#define BEL0A_TMA_DBG8_CREDIT_GM_RD_SHIFT      0
#define BEL0A_TMA_DBG8_CREDIT_GM_RD_MASK       0x0000000f
#define BEL0A_TMA_DBG8_CREDIT_GM_WR_SHIFT      4
#define BEL0A_TMA_DBG8_CREDIT_GM_WR_MASK       0x000000f0
#define BEL0A_TMA_DBG8_CREDIT_DSM_RD_SHIFT     8
#define BEL0A_TMA_DBG8_CREDIT_DSM_RD_MASK      0x00000f00
#define BEL0A_TMA_DBG8_CREDIT_DSM_WR_SHIFT     12
#define BEL0A_TMA_DBG8_CREDIT_DSM_WR_MASK      0x0000f000
#define BEL0A_TMA_DBG8_CREDIT_MABR_LD_SHIFT    16
#define BEL0A_TMA_DBG8_CREDIT_MABR_LD_MASK     0x000f0000
#define BEL0A_TMA_DBG8_CREDIT_MABR_CP_SHIFT    20
#define BEL0A_TMA_DBG8_CREDIT_MABR_CP_MASK     0x00f00000
#define BEL0A_TMA_DBG8_CREDIT_RSV_SHIFT        24
#define BEL0A_TMA_DBG8_CREDIT_RSV_MASK         0xff000000
#define BEL0A_TMA_DBG9       0x0028
#define BEL0A_TMA_DBG9_OST_GM_RD_REMAIN_SHIFT  0
#define BEL0A_TMA_DBG9_OST_GM_RD_REMAIN_MASK   0x000000ff
#define BEL0A_TMA_DBG9_OST_GM_WR_REMAIN_SHIFT  8
#define BEL0A_TMA_DBG9_OST_GM_WR_REMAIN_MASK   0x0000ff00
#define BEL0A_TMA_DBG9_OST_RSV_SHIFT           16
#define BEL0A_TMA_DBG9_OST_RSV_MASK            0xffff0000
#define BEL0A_TMA_DBG10      0x002c
#define BEL0A_TMA_DBG10_LD_EXCP_WARP_ID_SHIFT  0
#define BEL0A_TMA_DBG10_LD_EXCP_WARP_ID_MASK   0x0000001f
#define BEL0A_TMA_DBG10_LD_EXCP_PU_ID_SHIFT    5
#define BEL0A_TMA_DBG10_LD_EXCP_PU_ID_MASK     0x00000020
#define BEL0A_TMA_DBG10_LD_EXCP_RSV1_SHIFT     6
#define BEL0A_TMA_DBG10_LD_EXCP_RSV1_MASK      0x0000ffc0
#define BEL0A_TMA_DBG10_LD_EXCP_1_SHIFT        16
#define BEL0A_TMA_DBG10_LD_EXCP_1_MASK         0x00010000
#define BEL0A_TMA_DBG10_LD_EXCP_2_SHIFT        17
#define BEL0A_TMA_DBG10_LD_EXCP_2_MASK         0x00020000
#define BEL0A_TMA_DBG10_LD_EXCP_3_SHIFT        18
#define BEL0A_TMA_DBG10_LD_EXCP_3_MASK         0x00040000
#define BEL0A_TMA_DBG10_LD_EXCP_4_SHIFT        19
#define BEL0A_TMA_DBG10_LD_EXCP_4_MASK         0x00080000
#define BEL0A_TMA_DBG10_LD_EXCP_5_SHIFT        20
#define BEL0A_TMA_DBG10_LD_EXCP_5_MASK         0x00100000
#define BEL0A_TMA_DBG10_LD_EXCP_6_SHIFT        21
#define BEL0A_TMA_DBG10_LD_EXCP_6_MASK         0x00200000
#define BEL0A_TMA_DBG10_LD_EXCP_RSV2_SHIFT     22
#define BEL0A_TMA_DBG10_LD_EXCP_RSV2_MASK      0xffc00000
#define BEL0A_TMA_DBG11      0x0030
#define BEL0A_TMA_DBG11_ST_EXCP_WARP_ID_SHIFT  0
#define BEL0A_TMA_DBG11_ST_EXCP_WARP_ID_MASK   0x0000001f
#define BEL0A_TMA_DBG11_ST_EXCP_PU_ID_SHIFT    5
#define BEL0A_TMA_DBG11_ST_EXCP_PU_ID_MASK     0x00000020
#define BEL0A_TMA_DBG11_ST_EXCP_RSV1_SHIFT     6
#define BEL0A_TMA_DBG11_ST_EXCP_RSV1_MASK      0x0000ffc0
#define BEL0A_TMA_DBG11_ST_EXCP_1_SHIFT        16
#define BEL0A_TMA_DBG11_ST_EXCP_1_MASK         0x00010000
#define BEL0A_TMA_DBG11_ST_EXCP_2_SHIFT        17
#define BEL0A_TMA_DBG11_ST_EXCP_2_MASK         0x00020000
#define BEL0A_TMA_DBG11_ST_EXCP_3_SHIFT        18
#define BEL0A_TMA_DBG11_ST_EXCP_3_MASK         0x00040000
#define BEL0A_TMA_DBG11_ST_EXCP_4_SHIFT        19
#define BEL0A_TMA_DBG11_ST_EXCP_4_MASK         0x00080000
#define BEL0A_TMA_DBG11_ST_EXCP_5_SHIFT        20
#define BEL0A_TMA_DBG11_ST_EXCP_5_MASK         0x00100000
#define BEL0A_TMA_DBG11_ST_EXCP_6_SHIFT        21
#define BEL0A_TMA_DBG11_ST_EXCP_6_MASK         0x00200000
#define BEL0A_TMA_DBG11_ST_EXCP_RSV2_SHIFT     22
#define BEL0A_TMA_DBG11_ST_EXCP_RSV2_MASK      0xffc00000
#define BEL0A_TMA_DBG12      0x0034
#define BEL0A_TMA_DBG12_CP_EXCP_WARP_ID_SHIFT  0
#define BEL0A_TMA_DBG12_CP_EXCP_WARP_ID_MASK   0x0000001f
#define BEL0A_TMA_DBG12_CP_EXCP_PU_ID_SHIFT    5
#define BEL0A_TMA_DBG12_CP_EXCP_PU_ID_MASK     0x00000020
#define BEL0A_TMA_DBG12_CP_EXCP_RSV1_SHIFT     6
#define BEL0A_TMA_DBG12_CP_EXCP_RSV1_MASK      0x0000ffc0
#define BEL0A_TMA_DBG12_CP_EXCP_1_SHIFT        16
#define BEL0A_TMA_DBG12_CP_EXCP_1_MASK         0x00010000
#define BEL0A_TMA_DBG12_CP_EXCP_2_SHIFT        17
#define BEL0A_TMA_DBG12_CP_EXCP_2_MASK         0x00020000
#define BEL0A_TMA_DBG12_CP_EXCP_3_SHIFT        18
#define BEL0A_TMA_DBG12_CP_EXCP_3_MASK         0x00040000
#define BEL0A_TMA_DBG12_CP_EXCP_4_SHIFT        19
#define BEL0A_TMA_DBG12_CP_EXCP_4_MASK         0x00080000
#define BEL0A_TMA_DBG12_CP_EXCP_5_SHIFT        20
#define BEL0A_TMA_DBG12_CP_EXCP_5_MASK         0x00100000
#define BEL0A_TMA_DBG12_CP_EXCP_6_SHIFT        21
#define BEL0A_TMA_DBG12_CP_EXCP_6_MASK         0x00200000
#define BEL0A_TMA_DBG12_CP_EXCP_RSV2_SHIFT     22
#define BEL0A_TMA_DBG12_CP_EXCP_RSV2_MASK      0xffc00000
#define BEL0A_TMA_DBG13      0x0038
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_1_SHIFT  0
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_1_MASK   0x00000001
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_2_SHIFT  1
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_2_MASK   0x00000002
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_3_SHIFT  2
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_3_MASK   0x00000004
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_4_SHIFT  3
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_4_MASK   0x00000008
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_5_SHIFT  4
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_5_MASK   0x00000010
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_6_SHIFT  5
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_6_MASK   0x00000020
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_RSV_SHIFT 6
#define BEL0A_TMA_DBG13_EXCP_INTERNAL_RSV_MASK  0xffffffc0
#define BEL0A_TMA_DBG14      0x003c
#define BEL0A_TMA_DBG15      0x0040
#define BEL0A_TMA_DBG16      0x0044
#define BEL0A_TMA_DBG17      0x0048
#define BEL0A_TMA_DBG18      0x004c
#define BEL0A_TMA_DBG19      0x0050
#define BEL0A_TMA_DBG20      0x0054
#define BEL0A_TMA_DBG21      0x0058
#define BEL0A_TMA_DBG22      0x005c
#define BEL0A_TAIL           0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0a_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld2dsm_inst_rcv  : 16;
        unsigned int ld2dsm_inst_done : 16;
    } reg;
} bel0a_tma_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld2l1b_inst_rcv  : 16;
        unsigned int ld2l1b_inst_done : 16;
    } reg;
} bel0a_tma_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_inst_rcv  : 16;
        unsigned int st_inst_done : 16;
    } reg;
} bel0a_tma_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cp_inst_rcv  : 16;
        unsigned int cp_inst_done : 16;
    } reg;
} bel0a_tma_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_dsm_send : 16;
        unsigned int rd_dsm_rcv  : 16;
    } reg;
} bel0a_tma_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wr_dsm_send : 16;
        unsigned int wr_dsm_rcv  : 16;
    } reg;
} bel0a_tma_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_gm_send : 16;
        unsigned int rd_gm_rcv  : 16;
    } reg;
} bel0a_tma_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wr_gm_send : 16;
        unsigned int wr_gm_rcv  : 16;
    } reg;
} bel0a_tma_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int credit_gm_rd   :  4;
        unsigned int credit_gm_wr   :  4;
        unsigned int credit_dsm_rd  :  4;
        unsigned int credit_dsm_wr  :  4;
        unsigned int credit_mabr_ld :  4;
        unsigned int credit_mabr_cp :  4;
        unsigned int credit_rsv     :  8;
    } reg;
} bel0a_tma_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ost_gm_rd_remain :  8;
        unsigned int ost_gm_wr_remain :  8;
        unsigned int ost_rsv          : 16;
    } reg;
} bel0a_tma_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld_excp_warp_id :  5;
        unsigned int ld_excp_pu_id   :  1;
        unsigned int ld_excp_rsv1    : 10;
        unsigned int ld_excp_1       :  1;
        unsigned int ld_excp_2       :  1;
        unsigned int ld_excp_3       :  1;
        unsigned int ld_excp_4       :  1;
        unsigned int ld_excp_5       :  1;
        unsigned int ld_excp_6       :  1;
        unsigned int ld_excp_rsv2    : 10;
    } reg;
} bel0a_tma_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_excp_warp_id :  5;
        unsigned int st_excp_pu_id   :  1;
        unsigned int st_excp_rsv1    : 10;
        unsigned int st_excp_1       :  1;
        unsigned int st_excp_2       :  1;
        unsigned int st_excp_3       :  1;
        unsigned int st_excp_4       :  1;
        unsigned int st_excp_5       :  1;
        unsigned int st_excp_6       :  1;
        unsigned int st_excp_rsv2    : 10;
    } reg;
} bel0a_tma_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cp_excp_warp_id :  5;
        unsigned int cp_excp_pu_id   :  1;
        unsigned int cp_excp_rsv1    : 10;
        unsigned int cp_excp_1       :  1;
        unsigned int cp_excp_2       :  1;
        unsigned int cp_excp_3       :  1;
        unsigned int cp_excp_4       :  1;
        unsigned int cp_excp_5       :  1;
        unsigned int cp_excp_6       :  1;
        unsigned int cp_excp_rsv2    : 10;
    } reg;
} bel0a_tma_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int excp_internal_1   :  1;
        unsigned int excp_internal_2   :  1;
        unsigned int excp_internal_3   :  1;
        unsigned int excp_internal_4   :  1;
        unsigned int excp_internal_5   :  1;
        unsigned int excp_internal_6   :  1;
        unsigned int excp_internal_rsv : 26;
    } reg;
} bel0a_tma_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv3 : 32;
    } reg;
} bel0a_tma_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv4 : 32;
    } reg;
} bel0a_tma_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv5 : 32;
    } reg;
} bel0a_tma_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv6 : 32;
    } reg;
} bel0a_tma_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv7 : 32;
    } reg;
} bel0a_tma_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv8 : 32;
    } reg;
} bel0a_tma_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv9 : 32;
    } reg;
} bel0a_tma_dbg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv10 : 32;
    } reg;
} bel0a_tma_dbg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tma_dbg_rsv11 : 32;
    } reg;
} bel0a_tma_dbg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0a_tail_t;

#endif
