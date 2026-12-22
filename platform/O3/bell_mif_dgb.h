/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_mif_dgb
 *
 */

#ifndef __BELL_MIF_DGB_REGIF_H__
#define __BELL_MIF_DGB_REGIF_H__

#define BEL0B_HEAD           0x0000
#define BEL0B_MIF_DBG0       0x0004
#define BEL0B_MIF_DBG0_RD_OTS_PORT0_SHIFT    0
#define BEL0B_MIF_DBG0_RD_OTS_PORT0_MASK     0x000000ff
#define BEL0B_MIF_DBG0_WR_OTS_PORT0_SHIFT    8
#define BEL0B_MIF_DBG0_WR_OTS_PORT0_MASK     0x0000ff00
#define BEL0B_MIF_DBG0_RD_OTS_PORT1_SHIFT    16
#define BEL0B_MIF_DBG0_RD_OTS_PORT1_MASK     0x00ff0000
#define BEL0B_MIF_DBG0_WR_OTS_PORT1_SHIFT    24
#define BEL0B_MIF_DBG0_WR_OTS_PORT1_MASK     0xff000000
#define BEL0B_MIF_DBG1       0x0008
#define BEL0B_MIF_DBG1_L0I0_RDAT_CREDIT_SHIFT 0
#define BEL0B_MIF_DBG1_L0I0_RDAT_CREDIT_MASK  0x000000ff
#define BEL0B_MIF_DBG1_L0I1_RDAT_CREDIT_SHIFT 8
#define BEL0B_MIF_DBG1_L0I1_RDAT_CREDIT_MASK  0x0000ff00
#define BEL0B_MIF_DBG1_L1D0_RDAT_CREDIT_SHIFT 16
#define BEL0B_MIF_DBG1_L1D0_RDAT_CREDIT_MASK  0x00ff0000
#define BEL0B_MIF_DBG1_L1D1_RDAT_CREDIT_SHIFT 24
#define BEL0B_MIF_DBG1_L1D1_RDAT_CREDIT_MASK  0xff000000
#define BEL0B_MIF_DBG2       0x000c
#define BEL0B_MIF_DBG2_TMAR_DATA_CREDIT_SHIFT 0
#define BEL0B_MIF_DBG2_TMAR_DATA_CREDIT_MASK  0x000000ff
#define BEL0B_MIF_DBG2_RSVD_CREDIT_SHIFT     8
#define BEL0B_MIF_DBG2_RSVD_CREDIT_MASK      0xffffff00
#define BEL0B_MIF_DBG3       0x0010
#define BEL0B_MIF_DBG3_L0I0_REQ_BSTATE_SHIFT 0
#define BEL0B_MIF_DBG3_L0I0_REQ_BSTATE_MASK  0x000000ff
#define BEL0B_MIF_DBG3_L0I1_REQ_BSTATE_SHIFT 8
#define BEL0B_MIF_DBG3_L0I1_REQ_BSTATE_MASK  0x0000ff00
#define BEL0B_MIF_DBG3_L1D0_REQ_BSTATE_SHIFT 16
#define BEL0B_MIF_DBG3_L1D0_REQ_BSTATE_MASK  0x00ff0000
#define BEL0B_MIF_DBG3_L1D1_REQ_BSTATE_SHIFT 24
#define BEL0B_MIF_DBG3_L1D1_REQ_BSTATE_MASK  0xff000000
#define BEL0B_MIF_DBG4       0x0014
#define BEL0B_MIF_DBG4_TMAR_REQ_BSTATE_SHIFT 0
#define BEL0B_MIF_DBG4_TMAR_REQ_BSTATE_MASK  0x000000ff
#define BEL0B_MIF_DBG4_TMAW_REQ_BSTATE_SHIFT 8
#define BEL0B_MIF_DBG4_TMAW_REQ_BSTATE_MASK  0x0000ff00
#define BEL0B_MIF_DBG4_PCB_REQ_BSTATE_SHIFT  16
#define BEL0B_MIF_DBG4_PCB_REQ_BSTATE_MASK   0x00ff0000
#define BEL0B_MIF_DBG4_RSVD_BSTATE_SHIFT     24
#define BEL0B_MIF_DBG4_RSVD_BSTATE_MASK      0xff000000
#define BEL0B_MIF_DBG5       0x0018
#define BEL0B_MIF_DBG5_TMAW_WDAT_BSTATE_SHIFT 0
#define BEL0B_MIF_DBG5_TMAW_WDAT_BSTATE_MASK  0x000000ff
#define BEL0B_MIF_DBG5_PCB_WDAT_BSTATE_SHIFT 8
#define BEL0B_MIF_DBG5_PCB_WDAT_BSTATE_MASK  0x0000ff00
#define BEL0B_MIF_DBG5_L1D0_WDAT_BSTATE_SHIFT 16
#define BEL0B_MIF_DBG5_L1D0_WDAT_BSTATE_MASK  0x00ff0000
#define BEL0B_MIF_DBG5_L1D1_WDAT_BSTATE_SHIFT 24
#define BEL0B_MIF_DBG5_L1D1_WDAT_BSTATE_MASK  0xff000000
#define BEL0B_MIF_DBG6       0x001c
#define BEL0B_MIF_DBG6_P0_REQ_V_SHIFT        0
#define BEL0B_MIF_DBG6_P0_REQ_V_MASK         0x00000001
#define BEL0B_MIF_DBG6_P0_REQ_R_SHIFT        1
#define BEL0B_MIF_DBG6_P0_REQ_R_MASK         0x00000002
#define BEL0B_MIF_DBG6_P1_REQ_V_SHIFT        2
#define BEL0B_MIF_DBG6_P1_REQ_V_MASK         0x00000004
#define BEL0B_MIF_DBG6_P1_REQ_R_SHIFT        3
#define BEL0B_MIF_DBG6_P1_REQ_R_MASK         0x00000008
#define BEL0B_MIF_DBG6_P0_WDAT_V_SHIFT       4
#define BEL0B_MIF_DBG6_P0_WDAT_V_MASK        0x00000010
#define BEL0B_MIF_DBG6_P0_WDAT_R_SHIFT       5
#define BEL0B_MIF_DBG6_P0_WDAT_R_MASK        0x00000020
#define BEL0B_MIF_DBG6_P1_WDAT_V_SHIFT       6
#define BEL0B_MIF_DBG6_P1_WDAT_V_MASK        0x00000040
#define BEL0B_MIF_DBG6_P1_WDAT_R_SHIFT       7
#define BEL0B_MIF_DBG6_P1_WDAT_R_MASK        0x00000080
#define BEL0B_MIF_DBG6_P0_RDAT_V_SHIFT       8
#define BEL0B_MIF_DBG6_P0_RDAT_V_MASK        0x00000100
#define BEL0B_MIF_DBG6_P0_RDAT_R_SHIFT       9
#define BEL0B_MIF_DBG6_P0_RDAT_R_MASK        0x00000200
#define BEL0B_MIF_DBG6_P1_RDAT_V_SHIFT       10
#define BEL0B_MIF_DBG6_P1_RDAT_V_MASK        0x00000400
#define BEL0B_MIF_DBG6_P1_RDAT_R_SHIFT       11
#define BEL0B_MIF_DBG6_P1_RDAT_R_MASK        0x00000800
#define BEL0B_MIF_DBG6_P0_CRSP_V_SHIFT       12
#define BEL0B_MIF_DBG6_P0_CRSP_V_MASK        0x00001000
#define BEL0B_MIF_DBG6_P0_CRSP_R_SHIFT       13
#define BEL0B_MIF_DBG6_P0_CRSP_R_MASK        0x00002000
#define BEL0B_MIF_DBG6_P1_CRSP_V_SHIFT       14
#define BEL0B_MIF_DBG6_P1_CRSP_V_MASK        0x00004000
#define BEL0B_MIF_DBG6_P1_CRSP_R_SHIFT       15
#define BEL0B_MIF_DBG6_P1_CRSP_R_MASK        0x00008000
#define BEL0B_MIF_DBG6_RSVD_VR_SHIFT         16
#define BEL0B_MIF_DBG6_RSVD_VR_MASK          0xffff0000
#define BEL0B_MIF_DBG7       0x0020
#define BEL0B_MIF_DBG7_MIF_BUSY_SHIFT        0
#define BEL0B_MIF_DBG7_MIF_BUSY_MASK         0x00000001
#define BEL0B_MIF_DBG7_MIF_BUSY_RSV_SHIFT    1
#define BEL0B_MIF_DBG7_MIF_BUSY_RSV_MASK     0xfffffffe
#define BEL0B_MIF_DBG8       0x0024
#define BEL0B_MIF_DBG8_EXPT_REQ_PA_SHIFT     0
#define BEL0B_MIF_DBG8_EXPT_REQ_PA_MASK      0x00000001
#define BEL0B_MIF_DBG8_EXPT_RD_TID_SHIFT     1
#define BEL0B_MIF_DBG8_EXPT_RD_TID_MASK      0x00000002
#define BEL0B_MIF_DBG8_EXPT_WR_TID_SHIFT     2
#define BEL0B_MIF_DBG8_EXPT_WR_TID_MASK      0x00000004
#define BEL0B_MIF_DBG8_DBG_RSVD0_SHIFT       3
#define BEL0B_MIF_DBG8_DBG_RSVD0_MASK        0xfffffff8
#define BEL0B_MIF_DBG9       0x0028
#define BEL0B_MIF_DBG10      0x002c
#define BEL0B_MIF_DBG11      0x0030
#define BEL0B_MIF_DBG11_EXPT_INFO_2_SHIFT    0
#define BEL0B_MIF_DBG11_EXPT_INFO_2_MASK     0x07ffffff
#define BEL0B_MIF_DBG11_DBG_RSVD3_SHIFT      27
#define BEL0B_MIF_DBG11_DBG_RSVD3_MASK       0xf8000000
#define BEL0B_MIF_DBG12      0x0034
#define BEL0B_MIF_DBG13      0x0038
#define BEL0B_MIF_DBG14      0x003c
#define BEL0B_MIF_DBG15      0x0040
#define BEL0B_MIF_DBG16      0x0044
#define BEL0B_MIF_DBG16_P0_WDAT_CNT_SHIFT    0
#define BEL0B_MIF_DBG16_P0_WDAT_CNT_MASK     0x0000ffff
#define BEL0B_MIF_DBG16_P0_REQ_CNT_SHIFT     16
#define BEL0B_MIF_DBG16_P0_REQ_CNT_MASK      0xffff0000
#define BEL0B_MIF_DBG17      0x0048
#define BEL0B_MIF_DBG17_P0_CRSP_CNT_SHIFT    0
#define BEL0B_MIF_DBG17_P0_CRSP_CNT_MASK     0x0000ffff
#define BEL0B_MIF_DBG17_P0_RDAT_CNT_SHIFT    16
#define BEL0B_MIF_DBG17_P0_RDAT_CNT_MASK     0xffff0000
#define BEL0B_MIF_DBG18      0x004c
#define BEL0B_MIF_DBG18_P1_WDAT_CNT_SHIFT    0
#define BEL0B_MIF_DBG18_P1_WDAT_CNT_MASK     0x0000ffff
#define BEL0B_MIF_DBG18_P1_REQ_CNT_SHIFT     16
#define BEL0B_MIF_DBG18_P1_REQ_CNT_MASK      0xffff0000
#define BEL0B_MIF_DBG19      0x0050
#define BEL0B_MIF_DBG19_P1_CRSP_CNT_SHIFT    0
#define BEL0B_MIF_DBG19_P1_CRSP_CNT_MASK     0x0000ffff
#define BEL0B_MIF_DBG19_P1_RDAT_CNT_SHIFT    16
#define BEL0B_MIF_DBG19_P1_RDAT_CNT_MASK     0xffff0000
#define BEL0B_TAIL           0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0b_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_ots_port0 :  8;
        unsigned int wr_ots_port0 :  8;
        unsigned int rd_ots_port1 :  8;
        unsigned int wr_ots_port1 :  8;
    } reg;
} bel0b_mif_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l0i0_rdat_credit :  8;
        unsigned int l0i1_rdat_credit :  8;
        unsigned int l1d0_rdat_credit :  8;
        unsigned int l1d1_rdat_credit :  8;
    } reg;
} bel0b_mif_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmar_data_credit :  8;
        unsigned int rsvd_credit      : 24;
    } reg;
} bel0b_mif_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l0i0_req_bstate :  8;
        unsigned int l0i1_req_bstate :  8;
        unsigned int l1d0_req_bstate :  8;
        unsigned int l1d1_req_bstate :  8;
    } reg;
} bel0b_mif_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmar_req_bstate :  8;
        unsigned int tmaw_req_bstate :  8;
        unsigned int pcb_req_bstate  :  8;
        unsigned int rsvd_bstate     :  8;
    } reg;
} bel0b_mif_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmaw_wdat_bstate :  8;
        unsigned int pcb_wdat_bstate  :  8;
        unsigned int l1d0_wdat_bstate :  8;
        unsigned int l1d1_wdat_bstate :  8;
    } reg;
} bel0b_mif_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_req_v   :  1;
        unsigned int p0_req_r   :  1;
        unsigned int p1_req_v   :  1;
        unsigned int p1_req_r   :  1;
        unsigned int p0_wdat_v  :  1;
        unsigned int p0_wdat_r  :  1;
        unsigned int p1_wdat_v  :  1;
        unsigned int p1_wdat_r  :  1;
        unsigned int p0_rdat_v  :  1;
        unsigned int p0_rdat_r  :  1;
        unsigned int p1_rdat_v  :  1;
        unsigned int p1_rdat_r  :  1;
        unsigned int p0_crsp_v  :  1;
        unsigned int p0_crsp_r  :  1;
        unsigned int p1_crsp_v  :  1;
        unsigned int p1_crsp_r  :  1;
        unsigned int rsvd_vr    : 16;
    } reg;
} bel0b_mif_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif_busy     :  1;
        unsigned int mif_busy_rsv : 31;
    } reg;
} bel0b_mif_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int expt_req_pa :  1;
        unsigned int expt_rd_tid :  1;
        unsigned int expt_wr_tid :  1;
        unsigned int dbg_rsvd0   : 29;
    } reg;
} bel0b_mif_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int expt_info_0 : 32;
    } reg;
} bel0b_mif_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int expt_info_1 : 32;
    } reg;
} bel0b_mif_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int expt_info_2 : 27;
        unsigned int dbg_rsvd3   :  5;
    } reg;
} bel0b_mif_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsvd4  : 32;
    } reg;
} bel0b_mif_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsvd5  : 32;
    } reg;
} bel0b_mif_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsvd6  : 32;
    } reg;
} bel0b_mif_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsvd7  : 32;
    } reg;
} bel0b_mif_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_wdat_cnt : 16;
        unsigned int p0_req_cnt  : 16;
    } reg;
} bel0b_mif_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p0_crsp_cnt : 16;
        unsigned int p0_rdat_cnt : 16;
    } reg;
} bel0b_mif_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_wdat_cnt : 16;
        unsigned int p1_req_cnt  : 16;
    } reg;
} bel0b_mif_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int p1_crsp_cnt : 16;
        unsigned int p1_rdat_cnt : 16;
    } reg;
} bel0b_mif_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0b_tail_t;

#endif
