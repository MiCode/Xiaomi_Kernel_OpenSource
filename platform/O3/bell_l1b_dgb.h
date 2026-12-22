/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_l1b_dgb
 *
 */

#ifndef __BELL_L1B_DGB_REGIF_H__
#define __BELL_L1B_DGB_REGIF_H__

#define BEL0C_HEAD           0x0000
#define BEL0C_L1B_DBG0       0x0004
#define BEL0C_L1B_DBG1       0x0008
#define BEL0C_L1B_DBG2       0x000c
#define BEL0C_L1B_DBG3       0x0010
#define BEL0C_L1B_DBG4       0x0014
#define BEL0C_L1B_DBG4_CTX_CURR_ST_SHIFT                 0
#define BEL0C_L1B_DBG4_CTX_CURR_ST_MASK                  0x0000000f
#define BEL0C_L1B_DBG4_RSV_ST_SHIFT                      4
#define BEL0C_L1B_DBG4_RSV_ST_MASK                       0xfffffff0
#define BEL0C_L1B_DBG5       0x0018
#define BEL0C_L1B_DBG5_DOUBLE_CMD_END_0_SHIFT            0
#define BEL0C_L1B_DBG5_DOUBLE_CMD_END_0_MASK             0x00000001
#define BEL0C_L1B_DBG5_DOUBLE_CMD_END_1_SHIFT            1
#define BEL0C_L1B_DBG5_DOUBLE_CMD_END_1_MASK             0x00000002
#define BEL0C_L1B_DBG5_DOUBLE_CMD_START_0_SHIFT          2
#define BEL0C_L1B_DBG5_DOUBLE_CMD_START_0_MASK           0x00000004
#define BEL0C_L1B_DBG5_DOUBLE_CMD_START_1_SHIFT          3
#define BEL0C_L1B_DBG5_DOUBLE_CMD_START_1_MASK           0x00000008
#define BEL0C_L1B_DBG5_OP_CODE_OVER_0_SHIFT              4
#define BEL0C_L1B_DBG5_OP_CODE_OVER_0_MASK               0x00000010
#define BEL0C_L1B_DBG5_OP_CODE_OVER_1_SHIFT              5
#define BEL0C_L1B_DBG5_OP_CODE_OVER_1_MASK               0x00000020
#define BEL0C_L1B_DBG5_COPY_CMD_OVER_0_SHIFT             6
#define BEL0C_L1B_DBG5_COPY_CMD_OVER_0_MASK              0x00000040
#define BEL0C_L1B_DBG5_COPY_CMD_OVER_1_SHIFT             7
#define BEL0C_L1B_DBG5_COPY_CMD_OVER_1_MASK              0x00000080
#define BEL0C_L1B_DBG5_STORE_CMD_OVER_0_SHIFT            8
#define BEL0C_L1B_DBG5_STORE_CMD_OVER_0_MASK             0x00000100
#define BEL0C_L1B_DBG5_STORE_CMD_OVER_1_SHIFT            9
#define BEL0C_L1B_DBG5_STORE_CMD_OVER_1_MASK             0x00000200
#define BEL0C_L1B_DBG5_LOAD_CMD_OVER_0_SHIFT             10
#define BEL0C_L1B_DBG5_LOAD_CMD_OVER_0_MASK              0x00000400
#define BEL0C_L1B_DBG5_LOAD_CMD_OVER_1_SHIFT             11
#define BEL0C_L1B_DBG5_LOAD_CMD_OVER_1_MASK              0x00000800
#define BEL0C_L1B_DBG5_INSTRUCTION_HEAD_CHECK_0_SHIFT    12
#define BEL0C_L1B_DBG5_INSTRUCTION_HEAD_CHECK_0_MASK     0x00001000
#define BEL0C_L1B_DBG5_INSTRUCTION_HEAD_CHECK_1_SHIFT    13
#define BEL0C_L1B_DBG5_INSTRUCTION_HEAD_CHECK_1_MASK     0x00002000
#define BEL0C_L1B_DBG5_COPY_CMD_CREDIT_OVER_0_SHIFT      14
#define BEL0C_L1B_DBG5_COPY_CMD_CREDIT_OVER_0_MASK       0x00004000
#define BEL0C_L1B_DBG5_COPY_CMD_CREDIT_OVER_1_SHIFT      15
#define BEL0C_L1B_DBG5_COPY_CMD_CREDIT_OVER_1_MASK       0x00008000
#define BEL0C_L1B_DBG5_STORE_CMD_CREDIT_OVER_0_SHIFT     16
#define BEL0C_L1B_DBG5_STORE_CMD_CREDIT_OVER_0_MASK      0x00010000
#define BEL0C_L1B_DBG5_STORE_CMD_CREDIT_OVER_1_SHIFT     17
#define BEL0C_L1B_DBG5_STORE_CMD_CREDIT_OVER_1_MASK      0x00020000
#define BEL0C_L1B_DBG5_LOAD_CMD_CREDIT_OVER_0_SHIFT      18
#define BEL0C_L1B_DBG5_LOAD_CMD_CREDIT_OVER_0_MASK       0x00040000
#define BEL0C_L1B_DBG5_LOAD_CMD_CREDIT_OVER_1_SHIFT      19
#define BEL0C_L1B_DBG5_LOAD_CMD_CREDIT_OVER_1_MASK       0x00080000
#define BEL0C_L1B_DBG5_RSV0_SHIFT                        20
#define BEL0C_L1B_DBG5_RSV0_MASK                         0xfff00000
#define BEL0C_L1B_DBG6       0x001c
#define BEL0C_L1B_DBG6_COPY_CMD_CNT_0_SHIFT              0
#define BEL0C_L1B_DBG6_COPY_CMD_CNT_0_MASK               0x0000001f
#define BEL0C_L1B_DBG6_COPY_CMD_CNT_1_SHIFT              5
#define BEL0C_L1B_DBG6_COPY_CMD_CNT_1_MASK               0x000003e0
#define BEL0C_L1B_DBG6_STORE_CMD_CNT_0_SHIFT             10
#define BEL0C_L1B_DBG6_STORE_CMD_CNT_0_MASK              0x00007c00
#define BEL0C_L1B_DBG6_STORE_CMD_CNT_1_SHIFT             15
#define BEL0C_L1B_DBG6_STORE_CMD_CNT_1_MASK              0x000f8000
#define BEL0C_L1B_DBG6_LOAD_CMD_CNT_0_SHIFT              20
#define BEL0C_L1B_DBG6_LOAD_CMD_CNT_0_MASK               0x01f00000
#define BEL0C_L1B_DBG6_LOAD_CMD_CNT_1_SHIFT              25
#define BEL0C_L1B_DBG6_LOAD_CMD_CNT_1_MASK               0x3e000000
#define BEL0C_L1B_DBG6_RSV1_SHIFT                        30
#define BEL0C_L1B_DBG6_RSV1_MASK                         0xc0000000
#define BEL0C_L1B_DBG7       0x0020
#define BEL0C_L1B_DBG7_L1B_REAL_IDLE_CNT_SHIFT           0
#define BEL0C_L1B_DBG7_L1B_REAL_IDLE_CNT_MASK            0x00000fff
#define BEL0C_L1B_DBG7_L1B_IDLE_CNT_SHIFT                12
#define BEL0C_L1B_DBG7_L1B_IDLE_CNT_MASK                 0x00fff000
#define BEL0C_L1B_DBG7_MEM_FLUSH_REF_CNT_NO_EMPTY_SHIFT  24
#define BEL0C_L1B_DBG7_MEM_FLUSH_REF_CNT_NO_EMPTY_MASK   0x01000000
#define BEL0C_L1B_DBG7_RSV2_SHIFT                        25
#define BEL0C_L1B_DBG7_RSV2_MASK                         0xfe000000
#define BEL0C_L1B_DBG8       0x0024
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_BOX_CNT_SHIFT   0
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_BOX_CNT_MASK    0x00000fff
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_TRANS_ID_SHIFT  12
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_TRANS_ID_MASK   0x0000f000
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_WARP_ID_SHIFT   16
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_WARP_ID_MASK    0x003f0000
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_CONTEXT_ID_SHIFT 22
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_CONTEXT_ID_MASK  0x07c00000
#define BEL0C_L1B_DBG8_ALLOC_GEN_LOCAL_MEM_TYPE_SHIFT    27
#define BEL0C_L1B_DBG8_ALLOC_GEN_LOCAL_MEM_TYPE_MASK     0x08000000
#define BEL0C_L1B_DBG8_ALLOC_GEN_DEC_MODE_EN_SHIFT       28
#define BEL0C_L1B_DBG8_ALLOC_GEN_DEC_MODE_EN_MASK        0x10000000
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_HIT_SHIFT       29
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_HIT_MASK        0x20000000
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_AVL_SHIFT       30
#define BEL0C_L1B_DBG8_ALLOC_TABLE_ALLOC_AVL_MASK        0x40000000
#define BEL0C_L1B_DBG8_RSV3_SHIFT                        31
#define BEL0C_L1B_DBG8_RSV3_MASK                         0x80000000
#define BEL0C_L1B_DBG9       0x0028
#define BEL0C_L1B_DBG10      0x002c
#define BEL0C_L1B_DBG11      0x0030
#define BEL0C_L1B_DBG12      0x0034
#define BEL0C_L1B_DBG13      0x0038
#define BEL0C_L1B_DBG14      0x003c
#define BEL0C_L1B_DBG15      0x0040
#define BEL0C_L1B_DBG16      0x0044
#define BEL0C_L1B_DBG17      0x0048
#define BEL0C_L1B_DBG18      0x004c
#define BEL0C_L1B_DBG19      0x0050
#define BEL0C_L1B_DBG20      0x0054
#define BEL0C_L1B_DBG21      0x0058
#define BEL0C_L1B_DBG22      0x005c
#define BEL0C_TAIL           0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0c_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx_ref_cnt0 : 32;
    } reg;
} bel0c_l1b_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx_ref_cnt1 : 32;
    } reg;
} bel0c_l1b_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx_ref_cnt2 : 32;
    } reg;
} bel0c_l1b_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx_ref_cnt3 : 32;
    } reg;
} bel0c_l1b_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctx_curr_st :  4;
        unsigned int rsv_st      : 28;
    } reg;
} bel0c_l1b_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int double_cmd_end_0         :  1;
        unsigned int double_cmd_end_1         :  1;
        unsigned int double_cmd_start_0       :  1;
        unsigned int double_cmd_start_1       :  1;
        unsigned int op_code_over_0           :  1;
        unsigned int op_code_over_1           :  1;
        unsigned int copy_cmd_over_0          :  1;
        unsigned int copy_cmd_over_1          :  1;
        unsigned int store_cmd_over_0         :  1;
        unsigned int store_cmd_over_1         :  1;
        unsigned int load_cmd_over_0          :  1;
        unsigned int load_cmd_over_1          :  1;
        unsigned int instruction_head_check_0 :  1;
        unsigned int instruction_head_check_1 :  1;
        unsigned int copy_cmd_credit_over_0   :  1;
        unsigned int copy_cmd_credit_over_1   :  1;
        unsigned int store_cmd_credit_over_0  :  1;
        unsigned int store_cmd_credit_over_1  :  1;
        unsigned int load_cmd_credit_over_0   :  1;
        unsigned int load_cmd_credit_over_1   :  1;
        unsigned int rsv0                     : 12;
    } reg;
} bel0c_l1b_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int copy_cmd_cnt_0  :  5;
        unsigned int copy_cmd_cnt_1  :  5;
        unsigned int store_cmd_cnt_0 :  5;
        unsigned int store_cmd_cnt_1 :  5;
        unsigned int load_cmd_cnt_0  :  5;
        unsigned int load_cmd_cnt_1  :  5;
        unsigned int rsv1            :  2;
    } reg;
} bel0c_l1b_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1b_real_idle_cnt          : 12;
        unsigned int l1b_idle_cnt               : 12;
        unsigned int mem_flush_ref_cnt_no_empty :  1;
        unsigned int rsv2                       :  7;
    } reg;
} bel0c_l1b_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int alloc_table_alloc_box_cnt    : 12;
        unsigned int alloc_table_alloc_trans_id   :  4;
        unsigned int alloc_table_alloc_warp_id    :  6;
        unsigned int alloc_table_alloc_context_id :  5;
        unsigned int alloc_gen_local_mem_type     :  1;
        unsigned int alloc_gen_dec_mode_en        :  1;
        unsigned int alloc_table_alloc_hit        :  1;
        unsigned int alloc_table_alloc_avl        :  1;
        unsigned int rsv3                         :  1;
    } reg;
} bel0c_l1b_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv4       : 32;
    } reg;
} bel0c_l1b_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv5       : 32;
    } reg;
} bel0c_l1b_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv6       : 32;
    } reg;
} bel0c_l1b_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv7       : 32;
    } reg;
} bel0c_l1b_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv8       : 32;
    } reg;
} bel0c_l1b_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv9       : 32;
    } reg;
} bel0c_l1b_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv10      : 32;
    } reg;
} bel0c_l1b_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv11      : 32;
    } reg;
} bel0c_l1b_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv12      : 32;
    } reg;
} bel0c_l1b_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv13      : 32;
    } reg;
} bel0c_l1b_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv14      : 32;
    } reg;
} bel0c_l1b_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv15      : 32;
    } reg;
} bel0c_l1b_dbg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv16      : 32;
    } reg;
} bel0c_l1b_dbg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rsv17      : 32;
    } reg;
} bel0c_l1b_dbg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0c_tail_t;

#endif
