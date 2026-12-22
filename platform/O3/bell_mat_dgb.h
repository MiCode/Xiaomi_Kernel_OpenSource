/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_mat_dgb
 *
 */

#ifndef __BELL_MAT_DGB_REGIF_H__
#define __BELL_MAT_DGB_REGIF_H__

#define BEL0D_HEAD              0x0000
#define BEL0D_MATRIX_DBG0       0x0004
#define BEL0D_MATRIX_DBG0_A_LD_CUR_STATE_SHIFT             0
#define BEL0D_MATRIX_DBG0_A_LD_CUR_STATE_MASK              0x00000001
#define BEL0D_MATRIX_DBG0_B_LD_CUR_STATE_SHIFT             1
#define BEL0D_MATRIX_DBG0_B_LD_CUR_STATE_MASK              0x00000002
#define BEL0D_MATRIX_DBG0_CONV_CMPT_ABUF_RD_CUR_STATE_SHIFT 2
#define BEL0D_MATRIX_DBG0_CONV_CMPT_ABUF_RD_CUR_STATE_MASK  0x00000004
#define BEL0D_MATRIX_DBG0_CONV_CMPT_CUR_STATE_SHIFT        3
#define BEL0D_MATRIX_DBG0_CONV_CMPT_CUR_STATE_MASK         0x00000008
#define BEL0D_MATRIX_DBG0_GEMM_CMPT_ABUF_RD_CUR_STATE_SHIFT 4
#define BEL0D_MATRIX_DBG0_GEMM_CMPT_ABUF_RD_CUR_STATE_MASK  0x00000010
#define BEL0D_MATRIX_DBG0_GEMM_CMPT_CUR_STATE_SHIFT        5
#define BEL0D_MATRIX_DBG0_GEMM_CMPT_CUR_STATE_MASK         0x00000020
#define BEL0D_MATRIX_DBG0_GEFP_CMPT_FLAG_SHIFT             6
#define BEL0D_MATRIX_DBG0_GEFP_CMPT_FLAG_MASK              0x00000040
#define BEL0D_MATRIX_DBG0_WINO_INT8_CMPT_FLAG_SHIFT        7
#define BEL0D_MATRIX_DBG0_WINO_INT8_CMPT_FLAG_MASK         0x00000080
#define BEL0D_MATRIX_DBG0_WINO_INT16_CMPT_FLAG_SHIFT       8
#define BEL0D_MATRIX_DBG0_WINO_INT16_CMPT_FLAG_MASK        0x00000100
#define BEL0D_MATRIX_DBG0_SEND_SDP_CUR_STATE_SHIFT         9
#define BEL0D_MATRIX_DBG0_SEND_SDP_CUR_STATE_MASK          0x00000200
#define BEL0D_MATRIX_DBG0_RSV0_SHIFT                       10
#define BEL0D_MATRIX_DBG0_RSV0_MASK                        0xfffffc00
#define BEL0D_MATRIX_DBG1       0x0008
#define BEL0D_MATRIX_DBG1_A_LD_STORED_SUBCMD_CNT_SHIFT     0
#define BEL0D_MATRIX_DBG1_A_LD_STORED_SUBCMD_CNT_MASK      0x0000001f
#define BEL0D_MATRIX_DBG1_RSV4_SHIFT                       5
#define BEL0D_MATRIX_DBG1_RSV4_MASK                        0x000000e0
#define BEL0D_MATRIX_DBG1_B_LD_STORED_SUBCMD_CNT_SHIFT     8
#define BEL0D_MATRIX_DBG1_B_LD_STORED_SUBCMD_CNT_MASK      0x00001f00
#define BEL0D_MATRIX_DBG1_RSV3_SHIFT                       13
#define BEL0D_MATRIX_DBG1_RSV3_MASK                        0x0000e000
#define BEL0D_MATRIX_DBG1_S_LD_STORED_SUBCMD_CNT_SHIFT     16
#define BEL0D_MATRIX_DBG1_S_LD_STORED_SUBCMD_CNT_MASK      0x001f0000
#define BEL0D_MATRIX_DBG1_RSV2_SHIFT                       21
#define BEL0D_MATRIX_DBG1_RSV2_MASK                        0x00e00000
#define BEL0D_MATRIX_DBG1_RSV1_SHIFT                       24
#define BEL0D_MATRIX_DBG1_RSV1_MASK                        0xff000000
#define BEL0D_MATRIX_DBG2       0x000c
#define BEL0D_MATRIX_DBG2_CUR_WR_PTR0_SHIFT                0
#define BEL0D_MATRIX_DBG2_CUR_WR_PTR0_MASK                 0x0000000f
#define BEL0D_MATRIX_DBG2_RDA_CUR_RD_PTR_SHIFT             4
#define BEL0D_MATRIX_DBG2_RDA_CUR_RD_PTR_MASK              0x000000f0
#define BEL0D_MATRIX_DBG2_RDB_CUR_RD_PTR_SHIFT             8
#define BEL0D_MATRIX_DBG2_RDB_CUR_RD_PTR_MASK              0x00000f00
#define BEL0D_MATRIX_DBG2_CMPT_CUR_RD_PTR_SHIFT            12
#define BEL0D_MATRIX_DBG2_CMPT_CUR_RD_PTR_MASK             0x0000f000
#define BEL0D_MATRIX_DBG2_RSV5_SHIFT                       16
#define BEL0D_MATRIX_DBG2_RSV5_MASK                        0xffff0000
#define BEL0D_MATRIX_DBG3       0x0010
#define BEL0D_MATRIX_DBG3_CUR_WR_PTR1_SHIFT                0
#define BEL0D_MATRIX_DBG3_CUR_WR_PTR1_MASK                 0x0000000f
#define BEL0D_MATRIX_DBG3_CUR_RD_PTR_SHIFT                 4
#define BEL0D_MATRIX_DBG3_CUR_RD_PTR_MASK                  0x000000f0
#define BEL0D_MATRIX_DBG3_CUR_STORED_SUBCMD_CNT_SHIFT      8
#define BEL0D_MATRIX_DBG3_CUR_STORED_SUBCMD_CNT_MASK       0x00001f00
#define BEL0D_MATRIX_DBG3_RSV6_SHIFT                       13
#define BEL0D_MATRIX_DBG3_RSV6_MASK                        0xffffe000
#define BEL0D_MATRIX_DBG4       0x0014
#define BEL0D_MATRIX_DBG4_MAT_RESULT_ZERO_ERROR_SHIFT      0
#define BEL0D_MATRIX_DBG4_MAT_RESULT_ZERO_ERROR_MASK       0x00000001
#define BEL0D_MATRIX_DBG4_MAT_SRC_NAN_ERROR_SHIFT          1
#define BEL0D_MATRIX_DBG4_MAT_SRC_NAN_ERROR_MASK           0x00000002
#define BEL0D_MATRIX_DBG4_MAT_RESULT_NAN_ERROR_SHIFT       2
#define BEL0D_MATRIX_DBG4_MAT_RESULT_NAN_ERROR_MASK        0x00000004
#define BEL0D_MATRIX_DBG4_MAT_SRC_INF_ERROR_SHIFT          3
#define BEL0D_MATRIX_DBG4_MAT_SRC_INF_ERROR_MASK           0x00000008
#define BEL0D_MATRIX_DBG4_MAT_RESULT_INF_ERROR_SHIFT       4
#define BEL0D_MATRIX_DBG4_MAT_RESULT_INF_ERROR_MASK        0x00000010
#define BEL0D_MATRIX_DBG5       0x0018
#define BEL0D_MATRIX_DBG5_SRC_NAN_ERROR_WARP_ID_SHIFT      0
#define BEL0D_MATRIX_DBG5_SRC_NAN_ERROR_WARP_ID_MASK       0x0000003f
#define BEL0D_MATRIX_DBG5_RSV13_SHIFT                      6
#define BEL0D_MATRIX_DBG5_RSV13_MASK                       0x000000c0
#define BEL0D_MATRIX_DBG5_RESULT_NAN_ERROR_WARP_ID_SHIFT   8
#define BEL0D_MATRIX_DBG5_RESULT_NAN_ERROR_WARP_ID_MASK    0x00003f00
#define BEL0D_MATRIX_DBG5_RSV12_SHIFT                      14
#define BEL0D_MATRIX_DBG5_RSV12_MASK                       0x0000c000
#define BEL0D_MATRIX_DBG5_SRC_INF_ERROR_WARP_ID_SHIFT      16
#define BEL0D_MATRIX_DBG5_SRC_INF_ERROR_WARP_ID_MASK       0x003f0000
#define BEL0D_MATRIX_DBG5_RSV11_SHIFT                      22
#define BEL0D_MATRIX_DBG5_RSV11_MASK                       0x00c00000
#define BEL0D_MATRIX_DBG5_RESULT_INF_ERROR_WARP_ID_SHIFT   24
#define BEL0D_MATRIX_DBG5_RESULT_INF_ERROR_WARP_ID_MASK    0x3f000000
#define BEL0D_MATRIX_DBG5_RSV10_SHIFT                      30
#define BEL0D_MATRIX_DBG5_RSV10_MASK                       0xc0000000
#define BEL0D_MATRIX_DBG6       0x001c
#define BEL0D_MATRIX_DBG6_RESULT_ZERO_ERROR_WARP_ID_SHIFT  0
#define BEL0D_MATRIX_DBG6_RESULT_ZERO_ERROR_WARP_ID_MASK   0x0000003f
#define BEL0D_MATRIX_DBG6_RSV14_SHIFT                      6
#define BEL0D_MATRIX_DBG6_RSV14_MASK                       0xffffffc0
#define BEL0D_MATRIX_DBG7       0x0020
#define BEL0D_MATRIX_DBG7_SEND_STORED_CNT_SHIFT            0
#define BEL0D_MATRIX_DBG7_SEND_STORED_CNT_MASK             0x0000001f
#define BEL0D_MATRIX_DBG7_RSV15_SHIFT                      5
#define BEL0D_MATRIX_DBG7_RSV15_MASK                       0xffffffe0
#define BEL0D_MATRIX_DBG8       0x0024
#define BEL0D_MATRIX_DBG9       0x0028
#define BEL0D_MATRIX_DBG10      0x0030
#define BEL0D_MATRIX_DBG11      0x0034
#define BEL0D_MATRIX_DBG12      0x0038
#define BEL0D_MATRIX_DBG13      0x003c
#define BEL0D_MATRIX_DBG14      0x0040
#define BEL0D_MATRIX_DBG15      0x0044
#define BEL0D_MATRIX_DBG16      0x0048
#define BEL0D_MATRIX_DBG17      0x004c
#define BEL0D_MATRIX_DBG18      0x0050
#define BEL0D_MATRIX_DBG19      0x0054
#define BEL0D_TAIL              0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0d_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_ld_cur_state              :  1;
        unsigned int b_ld_cur_state              :  1;
        unsigned int conv_cmpt_abuf_rd_cur_state :  1;
        unsigned int conv_cmpt_cur_state         :  1;
        unsigned int gemm_cmpt_abuf_rd_cur_state :  1;
        unsigned int gemm_cmpt_cur_state         :  1;
        unsigned int gefp_cmpt_flag              :  1;
        unsigned int wino_int8_cmpt_flag         :  1;
        unsigned int wino_int16_cmpt_flag        :  1;
        unsigned int send_sdp_cur_state          :  1;
        unsigned int rsv0                        : 22;
    } reg;
} bel0d_matrix_dbg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_ld_stored_subcmd_cnt :  5;
        unsigned int rsv4                   :  3;
        unsigned int b_ld_stored_subcmd_cnt :  5;
        unsigned int rsv3                   :  3;
        unsigned int s_ld_stored_subcmd_cnt :  5;
        unsigned int rsv2                   :  3;
        unsigned int rsv1                   :  8;
    } reg;
} bel0d_matrix_dbg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_wr_ptr0     :  4;
        unsigned int rda_cur_rd_ptr  :  4;
        unsigned int rdb_cur_rd_ptr  :  4;
        unsigned int cmpt_cur_rd_ptr :  4;
        unsigned int rsv5            : 16;
    } reg;
} bel0d_matrix_dbg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_wr_ptr1           :  4;
        unsigned int cur_rd_ptr            :  4;
        unsigned int cur_stored_subcmd_cnt :  5;
        unsigned int rsv6                  : 19;
    } reg;
} bel0d_matrix_dbg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mat_result_zero_error :  1;
        unsigned int mat_src_nan_error     :  1;
        unsigned int mat_result_nan_error  :  1;
        unsigned int mat_src_inf_error     :  1;
        unsigned int mat_result_inf_error  :  1;
        unsigned int reserved_0            : 27;
    } reg;
} bel0d_matrix_dbg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int src_nan_error_warp_id    :  6;
        unsigned int rsv13                    :  2;
        unsigned int result_nan_error_warp_id :  6;
        unsigned int rsv12                    :  2;
        unsigned int src_inf_error_warp_id    :  6;
        unsigned int rsv11                    :  2;
        unsigned int result_inf_error_warp_id :  6;
        unsigned int rsv10                    :  2;
    } reg;
} bel0d_matrix_dbg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int result_zero_error_warp_id :  6;
        unsigned int rsv14                     : 26;
    } reg;
} bel0d_matrix_dbg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int send_stored_cnt :  5;
        unsigned int rsv15           : 27;
    } reg;
} bel0d_matrix_dbg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group8 : 32;
    } reg;
} bel0d_matrix_dbg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group9 : 32;
    } reg;
} bel0d_matrix_dbg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group10 : 32;
    } reg;
} bel0d_matrix_dbg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group11 : 32;
    } reg;
} bel0d_matrix_dbg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group12 : 32;
    } reg;
} bel0d_matrix_dbg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group13 : 32;
    } reg;
} bel0d_matrix_dbg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group14 : 32;
    } reg;
} bel0d_matrix_dbg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group15 : 32;
    } reg;
} bel0d_matrix_dbg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group16 : 32;
    } reg;
} bel0d_matrix_dbg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group17 : 32;
    } reg;
} bel0d_matrix_dbg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group18 : 32;
    } reg;
} bel0d_matrix_dbg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_group19 : 32;
    } reg;
} bel0d_matrix_dbg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel0d_tail_t;

#endif
