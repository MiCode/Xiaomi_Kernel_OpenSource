/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_ais_dgb
 *
 */

#ifndef __BELL_AIS_DGB_REGIF_H__
#define __BELL_AIS_DGB_REGIF_H__

#define BEL10_HEAD             0x0000
#define BEL10_AISEQ_DBG0       0x0004
#define BEL10_AISEQ_DBG0_WS0_CMD_RCV_SHIFT 0
#define BEL10_AISEQ_DBG0_WS0_CMD_RCV_MASK  0x0000ffff
#define BEL10_AISEQ_DBG0_WS0_CMD_RSP_SHIFT 16
#define BEL10_AISEQ_DBG0_WS0_CMD_RSP_MASK  0xffff0000
#define BEL10_AISEQ_DBG1       0x0008
#define BEL10_AISEQ_DBG1_WS1_CMD_RCV_SHIFT 0
#define BEL10_AISEQ_DBG1_WS1_CMD_RCV_MASK  0x0000ffff
#define BEL10_AISEQ_DBG1_WS1_CMD_RSP_SHIFT 16
#define BEL10_AISEQ_DBG1_WS1_CMD_RSP_MASK  0xffff0000
#define BEL10_AISEQ_DBG2       0x000c
#define BEL10_AISEQ_DBG3       0x0010
#define BEL10_AISEQ_DBG4       0x0014
#define BEL10_AISEQ_DBG5       0x0018
#define BEL10_AISEQ_DBG6       0x001c
#define BEL10_AISEQ_DBG7       0x0020
#define BEL10_AISEQ_DBG8       0x0024
#define BEL10_AISEQ_DBG8_CTX0_WARPID_SHIFT 0
#define BEL10_AISEQ_DBG8_CTX0_WARPID_MASK  0x0000003f
#define BEL10_AISEQ_DBG8_WID_RSV1_SHIFT    6
#define BEL10_AISEQ_DBG8_WID_RSV1_MASK     0x000000c0
#define BEL10_AISEQ_DBG8_CTX1_WARPID_SHIFT 8
#define BEL10_AISEQ_DBG8_CTX1_WARPID_MASK  0x00003f00
#define BEL10_AISEQ_DBG8_WID_RSV0_SHIFT    14
#define BEL10_AISEQ_DBG8_WID_RSV0_MASK     0xffffc000
#define BEL10_AISEQ_DBG9       0x0028
#define BEL10_AISEQ_DBG9_AILS_CREDIT_SHIFT 0
#define BEL10_AISEQ_DBG9_AILS_CREDIT_MASK  0x000000ff
#define BEL10_AISEQ_DBG9_MTX_CREDIT_SHIFT  8
#define BEL10_AISEQ_DBG9_MTX_CREDIT_MASK   0x0000ff00
#define BEL10_AISEQ_DBG9_SDP_CREDIT_SHIFT  16
#define BEL10_AISEQ_DBG9_SDP_CREDIT_MASK   0x00ff0000
#define BEL10_AISEQ_DBG9_CRE_RSV_SHIFT     24
#define BEL10_AISEQ_DBG9_CRE_RSV_MASK      0xff000000
#define BEL10_AISEQ_DBG10      0x002c
#define BEL10_AISEQ_DBG10_OPCODE_SHIFT     0
#define BEL10_AISEQ_DBG10_OPCODE_MASK      0x00000001
#define BEL10_AISEQ_DBG10_CONV_MODE_SHIFT  1
#define BEL10_AISEQ_DBG10_CONV_MODE_MASK   0x00000002
#define BEL10_AISEQ_DBG10_A_FMT_SHIFT      2
#define BEL10_AISEQ_DBG10_A_FMT_MASK       0x00000004
#define BEL10_AISEQ_DBG10_W_FMT_SHIFT      3
#define BEL10_AISEQ_DBG10_W_FMT_MASK       0x00000008
#define BEL10_AISEQ_DBG10_PD_MODE_SHIFT    4
#define BEL10_AISEQ_DBG10_PD_MODE_MASK     0x00000010
#define BEL10_AISEQ_DBG10_GRP_SIZE_SHIFT   5
#define BEL10_AISEQ_DBG10_GRP_SIZE_MASK    0x00000020
#define BEL10_AISEQ_DBG10_GRP_FMT_SHIFT    6
#define BEL10_AISEQ_DBG10_GRP_FMT_MASK     0x00000040
#define BEL10_AISEQ_DBG10_RELU_OP_SHIFT    7
#define BEL10_AISEQ_DBG10_RELU_OP_MASK     0x00000080
#define BEL10_AISEQ_DBG10_EWOP_SHIFT       8
#define BEL10_AISEQ_DBG10_EWOP_MASK        0x00000100
#define BEL10_AISEQ_DBG10_EXCP_RSVD0_SHIFT 9
#define BEL10_AISEQ_DBG10_EXCP_RSVD0_MASK  0x0000fe00
#define BEL10_AISEQ_DBG10_WARP_ID_SHIFT    16
#define BEL10_AISEQ_DBG10_WARP_ID_MASK     0x003f0000
#define BEL10_AISEQ_DBG10_EXCP_RSVD1_SHIFT 22
#define BEL10_AISEQ_DBG10_EXCP_RSVD1_MASK  0xffc00000
#define BEL10_AISEQ_DBG11      0x0030
#define BEL10_AISEQ_DBG11_IDLE_SHIFT       0
#define BEL10_AISEQ_DBG11_IDLE_MASK        0x00000001
#define BEL10_AISEQ_DBG11_DBG_RSV2_SHIFT   1
#define BEL10_AISEQ_DBG11_DBG_RSV2_MASK    0xfffffffe
#define BEL10_AISEQ_DBG12      0x0034
#define BEL10_AISEQ_DBG13      0x0038
#define BEL10_AISEQ_DBG14      0x003c
#define BEL10_AISEQ_DBG15      0x0040
#define BEL10_AISEQ_DBG16      0x0044
#define BEL10_AISEQ_DBG17      0x0048
#define BEL10_AISEQ_DBG18      0x004c
#define BEL10_AISEQ_DBG19      0x0050
#define BEL10_AISEQ_DBG20      0x0054
#define BEL10_AISEQ_DBG21      0x0058
#define BEL10_AISEQ_DBG22      0x005c
#define BEL10_AISEQ_DBG23      0x0060
#define BEL10_AISEQ_DBG24      0x0064
#define BEL10_AISEQ_DBG25      0x0068
#define BEL10_AISEQ_DBG26      0x006c
#define BEL10_AISEQ_DBG27      0x0070
#define BEL10_AISEQ_DBG28      0x0074
#define BEL10_AISEQ_DBG29      0x0078
#define BEL10_AISEQ_DBG30      0x007c
#define BEL10_AISEQ_DBG31      0x0080
#define BEL10_AISEQ_DBG32      0x0084
#define BEL10_AISEQ_DBG33      0x0088
#define BEL10_AISEQ_DBG34      0x008c
#define BEL10_AISEQ_DBG35      0x0090
#define BEL10_AISEQ_DBG36      0x0094
#define BEL10_AISEQ_DBG37      0x0098
#define BEL10_AISEQ_DBG38      0x009c
#define BEL10_AISEQ_DBG39      0x00a0
#define BEL10_AISEQ_DBG40      0x00a4
#define BEL10_AISEQ_DBG41      0x00a8
#define BEL10_AISEQ_DBG42      0x00ac
#define BEL10_AISEQ_DBG43      0x00b0
#define BEL10_AISEQ_DBG44      0x00b4
#define BEL10_AISEQ_DBG45      0x00b8
#define BEL10_AISEQ_DBG46      0x00bc
#define BEL10_AISEQ_DBG47      0x00c0
#define BEL10_AISEQ_DBG48      0x00c4
#define BEL10_AISEQ_DBG49      0x00c8
#define BEL10_AISEQ_DBG50      0x00cc
#define BEL10_AISEQ_DBG51      0x00d0
#define BEL10_AISEQ_DBG52      0x00d4
#define BEL10_AISEQ_DBG53      0x00d8
#define BEL10_AISEQ_DBG54      0x00dc
#define BEL10_AISEQ_DBG55      0x00e0
#define BEL10_AISEQ_DBG56      0x00e4
#define BEL10_AISEQ_DBG57      0x00e8
#define BEL10_AISEQ_DBG58      0x00ec
#define BEL10_AISEQ_DBG59      0x00f0
#define BEL10_AISEQ_DBG60      0x00f4
#define BEL10_AISEQ_DBG61      0x00f8
#define BEL10_AISEQ_DBG62      0x00fc
#define BEL10_TAIL             0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel10_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ws0_cmd_rcv : 16;
        unsigned int ws0_cmd_rsp : 16;
    } reg;
} bel10_aiseq_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ws1_cmd_rcv : 16;
        unsigned int ws1_cmd_rsp : 16;
    } reg;
} bel10_aiseq_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ails_sc_send : 32;
    } reg;
} bel10_aiseq_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ails_sc_done : 32;
    } reg;
} bel10_aiseq_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mtx_sc_send : 32;
    } reg;
} bel10_aiseq_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mtx_sc_done : 32;
    } reg;
} bel10_aiseq_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdp_sc_send : 32;
    } reg;
} bel10_aiseq_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdp_sc_done : 32;
    } reg;
} bel10_aiseq_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_warpid :  6;
        unsigned int wid_rsv1    :  2;
        unsigned int ctx1_warpid :  6;
        unsigned int wid_rsv0    : 18;
    } reg;
} bel10_aiseq_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ails_credit :  8;
        unsigned int mtx_credit  :  8;
        unsigned int sdp_credit  :  8;
        unsigned int cre_rsv     :  8;
    } reg;
} bel10_aiseq_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opcode     :  1;
        unsigned int conv_mode  :  1;
        unsigned int a_fmt      :  1;
        unsigned int w_fmt      :  1;
        unsigned int pd_mode    :  1;
        unsigned int grp_size   :  1;
        unsigned int grp_fmt    :  1;
        unsigned int relu_op    :  1;
        unsigned int ewop       :  1;
        unsigned int excp_rsvd0 :  7;
        unsigned int warp_id    :  6;
        unsigned int excp_rsvd1 : 10;
    } reg;
} bel10_aiseq_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle       :  1;
        unsigned int dbg_rsv2   : 31;
    } reg;
} bel10_aiseq_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pi_wait    : 32;
    } reg;
} bel10_aiseq_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsv4   : 32;
    } reg;
} bel10_aiseq_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_rsv5   : 32;
    } reg;
} bel10_aiseq_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_0     : 32;
    } reg;
} bel10_aiseq_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_1     : 32;
    } reg;
} bel10_aiseq_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_2     : 32;
    } reg;
} bel10_aiseq_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_3     : 32;
    } reg;
} bel10_aiseq_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_4     : 32;
    } reg;
} bel10_aiseq_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_5     : 32;
    } reg;
} bel10_aiseq_dbg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_6     : 32;
    } reg;
} bel10_aiseq_dbg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_7     : 32;
    } reg;
} bel10_aiseq_dbg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_8     : 32;
    } reg;
} bel10_aiseq_dbg23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_9     : 32;
    } reg;
} bel10_aiseq_dbg24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_10    : 32;
    } reg;
} bel10_aiseq_dbg25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_11    : 32;
    } reg;
} bel10_aiseq_dbg26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_12    : 32;
    } reg;
} bel10_aiseq_dbg27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_13    : 32;
    } reg;
} bel10_aiseq_dbg28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_14    : 32;
    } reg;
} bel10_aiseq_dbg29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_15    : 32;
    } reg;
} bel10_aiseq_dbg30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_16    : 32;
    } reg;
} bel10_aiseq_dbg31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_17    : 32;
    } reg;
} bel10_aiseq_dbg32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_18    : 32;
    } reg;
} bel10_aiseq_dbg33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_19    : 32;
    } reg;
} bel10_aiseq_dbg34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_20    : 32;
    } reg;
} bel10_aiseq_dbg35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_21    : 32;
    } reg;
} bel10_aiseq_dbg36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_22    : 32;
    } reg;
} bel10_aiseq_dbg37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx0_23    : 32;
    } reg;
} bel10_aiseq_dbg38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_0     : 32;
    } reg;
} bel10_aiseq_dbg39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_1     : 32;
    } reg;
} bel10_aiseq_dbg40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_2     : 32;
    } reg;
} bel10_aiseq_dbg41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_3     : 32;
    } reg;
} bel10_aiseq_dbg42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_4     : 32;
    } reg;
} bel10_aiseq_dbg43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_5     : 32;
    } reg;
} bel10_aiseq_dbg44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_6     : 32;
    } reg;
} bel10_aiseq_dbg45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_7     : 32;
    } reg;
} bel10_aiseq_dbg46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_8     : 32;
    } reg;
} bel10_aiseq_dbg47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_9     : 32;
    } reg;
} bel10_aiseq_dbg48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_10    : 32;
    } reg;
} bel10_aiseq_dbg49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_11    : 32;
    } reg;
} bel10_aiseq_dbg50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_12    : 32;
    } reg;
} bel10_aiseq_dbg51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_13    : 32;
    } reg;
} bel10_aiseq_dbg52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_14    : 32;
    } reg;
} bel10_aiseq_dbg53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_15    : 32;
    } reg;
} bel10_aiseq_dbg54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_16    : 32;
    } reg;
} bel10_aiseq_dbg55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_17    : 32;
    } reg;
} bel10_aiseq_dbg56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_18    : 32;
    } reg;
} bel10_aiseq_dbg57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_19    : 32;
    } reg;
} bel10_aiseq_dbg58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_20    : 32;
    } reg;
} bel10_aiseq_dbg59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_21    : 32;
    } reg;
} bel10_aiseq_dbg60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_22    : 32;
    } reg;
} bel10_aiseq_dbg61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx1_23    : 32;
    } reg;
} bel10_aiseq_dbg62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel10_tail_t;

#endif
