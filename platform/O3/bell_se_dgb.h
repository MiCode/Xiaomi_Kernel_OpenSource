/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_se_dgb
 *
 */

#ifndef __BELL_SE_DGB_REGIF_H__
#define __BELL_SE_DGB_REGIF_H__

#define BEL13_HEAD         0x0000
#define BEL13_SE_DB0       0x0004
#define BEL13_SE_DB0_SE_ACTIVE_SHIFT          0
#define BEL13_SE_DB0_SE_ACTIVE_MASK           0x00000001
#define BEL13_SE_DB0_SE_PIPE_ACTIVE_SHIFT     1
#define BEL13_SE_DB0_SE_PIPE_ACTIVE_MASK      0x0000001e
#define BEL13_SE_DB0_SE_SU_WB_ACTIVE_SHIFT    5
#define BEL13_SE_DB0_SE_SU_WB_ACTIVE_MASK     0x000001e0
#define BEL13_SE_DB0_SE_SU_SRF_ACTIVE_SHIFT   9
#define BEL13_SE_DB0_SE_SU_SRF_ACTIVE_MASK    0x00001e00
#define BEL13_SE_DB0_SE_SLSU_ACTIVE_SHIFT     13
#define BEL13_SE_DB0_SE_SLSU_ACTIVE_MASK      0x00006000
#define BEL13_SE_DB0_SE_RSV0_SHIFT            15
#define BEL13_SE_DB0_SE_RSV0_MASK             0xffff8000
#define BEL13_SE_DB1       0x0008
#define BEL13_SE_DB1_SET0_CRT_BUF_LEN_SHIFT   0
#define BEL13_SE_DB1_SET0_CRT_BUF_LEN_MASK    0x0000000f
#define BEL13_SE_DB1_SET1_CRT_BUF_LEN_SHIFT   4
#define BEL13_SE_DB1_SET1_CRT_BUF_LEN_MASK    0x000000f0
#define BEL13_SE_DB1_SLS0_L1D_CMD_CNT_SHIFT   8
#define BEL13_SE_DB1_SLS0_L1D_CMD_CNT_MASK    0x00001f00
#define BEL13_SE_DB1_SLS0_L1D_DATA_CNT_SHIFT  13
#define BEL13_SE_DB1_SLS0_L1D_DATA_CNT_MASK   0x0003e000
#define BEL13_SE_DB1_RRSP_BUF0_FULL_SHIFT     18
#define BEL13_SE_DB1_RRSP_BUF0_FULL_MASK      0x00040000
#define BEL13_SE_DB1_RRSP_BUF0_EMPTY_SHIFT    19
#define BEL13_SE_DB1_RRSP_BUF0_EMPTY_MASK     0x00080000
#define BEL13_SE_DB1_SET0_WBUF_FULL_SHIFT     20
#define BEL13_SE_DB1_SET0_WBUF_FULL_MASK      0x00100000
#define BEL13_SE_DB1_SET0_WBUF_EMPTY_SHIFT    21
#define BEL13_SE_DB1_SET0_WBUF_EMPTY_MASK     0x00200000
#define BEL13_SE_DB1_SET1_WBUF_FULL_SHIFT     22
#define BEL13_SE_DB1_SET1_WBUF_FULL_MASK      0x00400000
#define BEL13_SE_DB1_SET1_WBUF_EMPTY_SHIFT    23
#define BEL13_SE_DB1_SET1_WBUF_EMPTY_MASK     0x00800000
#define BEL13_SE_DB1_SE_RSV1_SHIFT            24
#define BEL13_SE_DB1_SE_RSV1_MASK             0xff000000
#define BEL13_SE_DB2       0x000c
#define BEL13_SE_DB2_SET2_CRT_BUF_LEN_SHIFT   0
#define BEL13_SE_DB2_SET2_CRT_BUF_LEN_MASK    0x0000000f
#define BEL13_SE_DB2_SET3_CRT_BUF_LEN_SHIFT   4
#define BEL13_SE_DB2_SET3_CRT_BUF_LEN_MASK    0x000000f0
#define BEL13_SE_DB2_SLS1_L1D_CMD_CNT_SHIFT   8
#define BEL13_SE_DB2_SLS1_L1D_CMD_CNT_MASK    0x00001f00
#define BEL13_SE_DB2_SLS1_L1D_DATA_CNT_SHIFT  13
#define BEL13_SE_DB2_SLS1_L1D_DATA_CNT_MASK   0x0003e000
#define BEL13_SE_DB2_RRSP_BUF1_FULL_SHIFT     18
#define BEL13_SE_DB2_RRSP_BUF1_FULL_MASK      0x00040000
#define BEL13_SE_DB2_RRSP_BUF1_EMPTY_SHIFT    19
#define BEL13_SE_DB2_RRSP_BUF1_EMPTY_MASK     0x00080000
#define BEL13_SE_DB2_SET2_WR_BUF_FULL_SHIFT   20
#define BEL13_SE_DB2_SET2_WR_BUF_FULL_MASK    0x00100000
#define BEL13_SE_DB2_SET2_WR_BUF_EMPTY_SHIFT  21
#define BEL13_SE_DB2_SET2_WR_BUF_EMPTY_MASK   0x00200000
#define BEL13_SE_DB2_SET3_WR_BUF_FULL_SHIFT   22
#define BEL13_SE_DB2_SET3_WR_BUF_FULL_MASK    0x00400000
#define BEL13_SE_DB2_SET3_WR_BUF_EMPTY_SHIFT  23
#define BEL13_SE_DB2_SET3_WR_BUF_EMPTY_MASK   0x00800000
#define BEL13_SE_DB2_SE_RSV2_SHIFT            24
#define BEL13_SE_DB2_SE_RSV2_MASK             0xff000000
#define BEL13_SE_DB3       0x0010
#define BEL13_SE_DB4       0x0014
#define BEL13_SE_DB5       0x0018
#define BEL13_SE_DB6       0x001c
#define BEL13_SE_DB7       0x0020
#define BEL13_SE_DB8       0x0024
#define BEL13_SE_DB9       0x0028
#define BEL13_SE_DB10      0x002c
#define BEL13_SE_DB11      0x0030
#define BEL13_SE_DB11_SET0_BARSYNC_ERR_SHIFT  0
#define BEL13_SE_DB11_SET0_BARSYNC_ERR_MASK   0x00000001
#define BEL13_SE_DB11_SET1_BARSYNC_ERR_SHIFT  1
#define BEL13_SE_DB11_SET1_BARSYNC_ERR_MASK   0x00000002
#define BEL13_SE_DB11_SET2_BARSYNC_ERR_SHIFT  2
#define BEL13_SE_DB11_SET2_BARSYNC_ERR_MASK   0x00000004
#define BEL13_SE_DB11_SET3_BARSYNC_ERR_SHIFT  3
#define BEL13_SE_DB11_SET3_BARSYNC_ERR_MASK   0x00000008
#define BEL13_SE_DB11_SET0_BARSYNC_WPID_SHIFT 4
#define BEL13_SE_DB11_SET0_BARSYNC_WPID_MASK  0x00000070
#define BEL13_SE_DB11_SET1_BARSYNC_WPID_SHIFT 7
#define BEL13_SE_DB11_SET1_BARSYNC_WPID_MASK  0x00000380
#define BEL13_SE_DB11_SET2_BARSYNC_WPID_SHIFT 10
#define BEL13_SE_DB11_SET2_BARSYNC_WPID_MASK  0x00001c00
#define BEL13_SE_DB11_SET3_BARSYNC_WPID_SHIFT 13
#define BEL13_SE_DB11_SET3_BARSYNC_WPID_MASK  0x0000e000
#define BEL13_SE_DB11_SET0_SLS_ADDR_ERR_SHIFT 16
#define BEL13_SE_DB11_SET0_SLS_ADDR_ERR_MASK  0x00010000
#define BEL13_SE_DB11_SET1_SLS_ADDR_ERR_SHIFT 17
#define BEL13_SE_DB11_SET1_SLS_ADDR_ERR_MASK  0x00020000
#define BEL13_SE_DB11_SET2_SLS_ADDR_ERR_SHIFT 18
#define BEL13_SE_DB11_SET2_SLS_ADDR_ERR_MASK  0x00040000
#define BEL13_SE_DB11_SET3_SLS_ADDR_ERR_SHIFT 19
#define BEL13_SE_DB11_SET3_SLS_ADDR_ERR_MASK  0x00080000
#define BEL13_SE_DB11_SET0_SLS_WPID_SHIFT     20
#define BEL13_SE_DB11_SET0_SLS_WPID_MASK      0x00700000
#define BEL13_SE_DB11_SET1_SLS_WPID_SHIFT     23
#define BEL13_SE_DB11_SET1_SLS_WPID_MASK      0x03800000
#define BEL13_SE_DB11_SET2_SLS_WPID_SHIFT     26
#define BEL13_SE_DB11_SET2_SLS_WPID_MASK      0x1c000000
#define BEL13_SE_DB11_SET3_SLS_WPID_SHIFT     29
#define BEL13_SE_DB11_SET3_SLS_WPID_MASK      0xe0000000
#define BEL13_SE_DB12      0x0034
#define BEL13_SE_DB13      0x0038
#define BEL13_SE_DB14      0x003c
#define BEL13_SE_DB15      0x0040
#define BEL13_SE_DB16      0x0044
#define BEL13_SE_DB16_SET0_BARSYNC_PC_H_SHIFT 0
#define BEL13_SE_DB16_SET0_BARSYNC_PC_H_MASK  0x0000001f
#define BEL13_SE_DB16_SET1_BARSYNC_PC_H_SHIFT 5
#define BEL13_SE_DB16_SET1_BARSYNC_PC_H_MASK  0x000003e0
#define BEL13_SE_DB16_SET2_BARSYNC_PC_H_SHIFT 10
#define BEL13_SE_DB16_SET2_BARSYNC_PC_H_MASK  0x00007c00
#define BEL13_SE_DB16_SET3_BARSYNC_PC_H_SHIFT 15
#define BEL13_SE_DB16_SET3_BARSYNC_PC_H_MASK  0x000f8000
#define BEL13_SE_DB16_SE_RSV3_SHIFT           20
#define BEL13_SE_DB16_SE_RSV3_MASK            0xfff00000
#define BEL13_SE_DB17      0x0048
#define BEL13_SE_DB17_SET0_SLS_ERR_OPC_SHIFT  0
#define BEL13_SE_DB17_SET0_SLS_ERR_OPC_MASK   0x0000001f
#define BEL13_SE_DB17_SET0_SLS_ERR_DFMT_SHIFT 5
#define BEL13_SE_DB17_SET0_SLS_ERR_DFMT_MASK  0x000000e0
#define BEL13_SE_DB17_SET1_SLS_ERR_OPC_SHIFT  8
#define BEL13_SE_DB17_SET1_SLS_ERR_OPC_MASK   0x00001f00
#define BEL13_SE_DB17_SET1_SLS_ERR_DFMT_SHIFT 13
#define BEL13_SE_DB17_SET1_SLS_ERR_DFMT_MASK  0x0000e000
#define BEL13_SE_DB17_SET2_SLS_ERR_OPC_SHIFT  16
#define BEL13_SE_DB17_SET2_SLS_ERR_OPC_MASK   0x001f0000
#define BEL13_SE_DB17_SET2_SLS_ERR_DFMT_SHIFT 21
#define BEL13_SE_DB17_SET2_SLS_ERR_DFMT_MASK  0x00e00000
#define BEL13_SE_DB17_SET3_SLS_ERR_OPC_SHIFT  24
#define BEL13_SE_DB17_SET3_SLS_ERR_OPC_MASK   0x1f000000
#define BEL13_SE_DB17_SET3_SLS_ERR_DFMT_SHIFT 29
#define BEL13_SE_DB17_SET3_SLS_ERR_DFMT_MASK  0xe0000000
#define BEL13_SE_DB18      0x004c
#define BEL13_SE_DB18_SET0_SLS_ADDR_OOB_SHIFT 0
#define BEL13_SE_DB18_SET0_SLS_ADDR_OOB_MASK  0x00000001
#define BEL13_SE_DB18_SET1_SLS_ADDR_OOB_SHIFT 1
#define BEL13_SE_DB18_SET1_SLS_ADDR_OOB_MASK  0x00000002
#define BEL13_SE_DB18_SET2_SLS_ADDR_OOB_SHIFT 2
#define BEL13_SE_DB18_SET2_SLS_ADDR_OOB_MASK  0x00000004
#define BEL13_SE_DB18_SET3_SLS_ADDR_OOB_SHIFT 3
#define BEL13_SE_DB18_SET3_SLS_ADDR_OOB_MASK  0x00000008
#define BEL13_SE_DB18_SET0_SLS_OOB_WPID_SHIFT 4
#define BEL13_SE_DB18_SET0_SLS_OOB_WPID_MASK  0x00000070
#define BEL13_SE_DB18_SET1_SLS_OOB_WPID_SHIFT 7
#define BEL13_SE_DB18_SET1_SLS_OOB_WPID_MASK  0x00000380
#define BEL13_SE_DB18_SET2_SLS_OOB_WPID_SHIFT 10
#define BEL13_SE_DB18_SET2_SLS_OOB_WPID_MASK  0x00001c00
#define BEL13_SE_DB18_SET3_SLS_OOB_WPID_SHIFT 13
#define BEL13_SE_DB18_SET3_SLS_OOB_WPID_MASK  0x0000e000
#define BEL13_SE_DB18_SE_RSV4_SHIFT           16
#define BEL13_SE_DB18_SE_RSV4_MASK            0xffff0000
#define BEL13_SE_DB19      0x0050
#define BEL13_SE_DB19_SET0_SLS_OOB_OPC_SHIFT  0
#define BEL13_SE_DB19_SET0_SLS_OOB_OPC_MASK   0x0000001f
#define BEL13_SE_DB19_SET0_SLS_OOB_DFMT_SHIFT 5
#define BEL13_SE_DB19_SET0_SLS_OOB_DFMT_MASK  0x000000e0
#define BEL13_SE_DB19_SET1_SLS_OOB_OPC_SHIFT  8
#define BEL13_SE_DB19_SET1_SLS_OOB_OPC_MASK   0x00001f00
#define BEL13_SE_DB19_SET1_SLS_OOB_DFMT_SHIFT 13
#define BEL13_SE_DB19_SET1_SLS_OOB_DFMT_MASK  0x0000e000
#define BEL13_SE_DB19_SET2_SLS_OOB_OPC_SHIFT  16
#define BEL13_SE_DB19_SET2_SLS_OOB_OPC_MASK   0x001f0000
#define BEL13_SE_DB19_SET2_SLS_OOB_DFMT_SHIFT 21
#define BEL13_SE_DB19_SET2_SLS_OOB_DFMT_MASK  0x00e00000
#define BEL13_SE_DB19_SET3_SLS_OOB_OPC_SHIFT  24
#define BEL13_SE_DB19_SET3_SLS_OOB_OPC_MASK   0x1f000000
#define BEL13_SE_DB19_SET3_SLS_OOB_DFMT_SHIFT 29
#define BEL13_SE_DB19_SET3_SLS_OOB_DFMT_MASK  0xe0000000
#define BEL13_SE_DB20      0x0054
#define BEL13_SE_DB21      0x0058
#define BEL13_SE_DB22      0x005c
#define BEL13_SE_DB23      0x0060
#define BEL13_SE_DB24      0x0064
#define BEL13_SE_DB25      0x0068
#define BEL13_TAIL         0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel13_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_active        :  1;
        unsigned int se_pipe_active   :  4;
        unsigned int se_su_wb_active  :  4;
        unsigned int se_su_srf_active :  4;
        unsigned int se_slsu_active   :  2;
        unsigned int se_rsv0          : 17;
    } reg;
} bel13_se_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_crt_buf_len  :  4;
        unsigned int set1_crt_buf_len  :  4;
        unsigned int sls0_l1d_cmd_cnt  :  5;
        unsigned int sls0_l1d_data_cnt :  5;
        unsigned int rrsp_buf0_full    :  1;
        unsigned int rrsp_buf0_empty   :  1;
        unsigned int set0_wbuf_full    :  1;
        unsigned int set0_wbuf_empty   :  1;
        unsigned int set1_wbuf_full    :  1;
        unsigned int set1_wbuf_empty   :  1;
        unsigned int se_rsv1           :  8;
    } reg;
} bel13_se_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set2_crt_buf_len  :  4;
        unsigned int set3_crt_buf_len  :  4;
        unsigned int sls1_l1d_cmd_cnt  :  5;
        unsigned int sls1_l1d_data_cnt :  5;
        unsigned int rrsp_buf1_full    :  1;
        unsigned int rrsp_buf1_empty   :  1;
        unsigned int set2_wr_buf_full  :  1;
        unsigned int set2_wr_buf_empty :  1;
        unsigned int set3_wr_buf_full  :  1;
        unsigned int set3_wr_buf_empty :  1;
        unsigned int se_rsv2           :  8;
    } reg;
} bel13_se_db2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls0_st_req_msk_lo : 32;
    } reg;
} bel13_se_db3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls0_st_req_msk_hi : 32;
    } reg;
} bel13_se_db4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls1_st_req_msk_lo : 32;
    } reg;
} bel13_se_db5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls1_st_req_msk_hi : 32;
    } reg;
} bel13_se_db6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls0_ld_req_msk_lo : 32;
    } reg;
} bel13_se_db7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls0_ld_req_msk_hi : 32;
    } reg;
} bel13_se_db8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls1_ld_req_msk_lo : 32;
    } reg;
} bel13_se_db9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls1_ld_req_msk_hi : 32;
    } reg;
} bel13_se_db10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_barsync_err  :  1;
        unsigned int set1_barsync_err  :  1;
        unsigned int set2_barsync_err  :  1;
        unsigned int set3_barsync_err  :  1;
        unsigned int set0_barsync_wpid :  3;
        unsigned int set1_barsync_wpid :  3;
        unsigned int set2_barsync_wpid :  3;
        unsigned int set3_barsync_wpid :  3;
        unsigned int set0_sls_addr_err :  1;
        unsigned int set1_sls_addr_err :  1;
        unsigned int set2_sls_addr_err :  1;
        unsigned int set3_sls_addr_err :  1;
        unsigned int set0_sls_wpid     :  3;
        unsigned int set1_sls_wpid     :  3;
        unsigned int set2_sls_wpid     :  3;
        unsigned int set3_sls_wpid     :  3;
    } reg;
} bel13_se_db11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_barsync_pc_l : 32;
    } reg;
} bel13_se_db12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set1_barsync_pc_l : 32;
    } reg;
} bel13_se_db13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set2_barsync_pc_l : 32;
    } reg;
} bel13_se_db14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set3_barsync_pc_l : 32;
    } reg;
} bel13_se_db15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_barsync_pc_h :  5;
        unsigned int set1_barsync_pc_h :  5;
        unsigned int set2_barsync_pc_h :  5;
        unsigned int set3_barsync_pc_h :  5;
        unsigned int se_rsv3           : 12;
    } reg;
} bel13_se_db16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_sls_err_opc  :  5;
        unsigned int set0_sls_err_dfmt :  3;
        unsigned int set1_sls_err_opc  :  5;
        unsigned int set1_sls_err_dfmt :  3;
        unsigned int set2_sls_err_opc  :  5;
        unsigned int set2_sls_err_dfmt :  3;
        unsigned int set3_sls_err_opc  :  5;
        unsigned int set3_sls_err_dfmt :  3;
    } reg;
} bel13_se_db17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_sls_addr_oob :  1;
        unsigned int set1_sls_addr_oob :  1;
        unsigned int set2_sls_addr_oob :  1;
        unsigned int set3_sls_addr_oob :  1;
        unsigned int set0_sls_oob_wpid :  3;
        unsigned int set1_sls_oob_wpid :  3;
        unsigned int set2_sls_oob_wpid :  3;
        unsigned int set3_sls_oob_wpid :  3;
        unsigned int se_rsv4           : 16;
    } reg;
} bel13_se_db18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set0_sls_oob_opc  :  5;
        unsigned int set0_sls_oob_dfmt :  3;
        unsigned int set1_sls_oob_opc  :  5;
        unsigned int set1_sls_oob_dfmt :  3;
        unsigned int set2_sls_oob_opc  :  5;
        unsigned int set2_sls_oob_dfmt :  3;
        unsigned int set3_sls_oob_opc  :  5;
        unsigned int set3_sls_oob_dfmt :  3;
    } reg;
} bel13_se_db19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp20 : 32;
    } reg;
} bel13_se_db20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp21 : 32;
    } reg;
} bel13_se_db21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp22 : 32;
    } reg;
} bel13_se_db22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp23 : 32;
    } reg;
} bel13_se_db23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp24 : 32;
    } reg;
} bel13_se_db24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int se_dbg_gp25 : 32;
    } reg;
} bel13_se_db25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel13_tail_t;

#endif
