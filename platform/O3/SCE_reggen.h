/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.

Description: head file for SCE_reggen
 */

#ifndef SCE_reggen_REGIF_H
#define SCE_reggen_REGIF_H

#define SCE_REGGEN_SCE_VERSION                      0x0000
#define SCE_REGGEN_SCE_INTR_RAW_STATUS              0x0004
#define SCE_REGGEN_SCE_INTR_RAW_STATUS_SCE_INTR_RAW_STATUS_SHIFT           0
#define SCE_REGGEN_SCE_INTR_RAW_STATUS_SCE_INTR_RAW_STATUS_MASK            0x00000003
#define SCE_REGGEN_SCE_INTR_RAW_MASK                0x0008
#define SCE_REGGEN_SCE_INTR_RAW_MASK_SCE_INTR_RAW_MASK_SHIFT               0
#define SCE_REGGEN_SCE_INTR_RAW_MASK_SCE_INTR_RAW_MASK_MASK                0x00000003
#define SCE_REGGEN_SCE_INTR_RAW_MSKED               0x000c
#define SCE_REGGEN_SCE_INTR_RAW_MSKED_SCE_INTR_RAW_MSKED_SHIFT             0
#define SCE_REGGEN_SCE_INTR_RAW_MSKED_SCE_INTR_RAW_MSKED_MASK              0x00000003
#define SCE_REGGEN_SCE_INT_CLR                      0x0010
#define SCE_REGGEN_SCE_INT_CLR_SCE_INT_CLR_SHIFT                           0
#define SCE_REGGEN_SCE_TEST_SEL                     0x0014
#define SCE_REGGEN_SCE_TEST_SEL_SCE_TESTPOINT_GROUP_SEL_SHIFT              0
#define SCE_REGGEN_SCE_TEST_SEL_SCE_TESTPOINT_GROUP_SEL_MASK               0x0000003f
#define SCE_REGGEN_SCE_TEST_SEL_SCE_ELA_GROUP_SEL_SHIFT                    6
#define SCE_REGGEN_SCE_TEST_SEL_SCE_ELA_GROUP_SEL_MASK                     0x00000fc0
#define SCE_REGGEN_SCE_AES_FAKE_RND                 0x0018
#define SCE_REGGEN_SCE_AES_FAKE_RND_SCE_AES_FAKE_RND_SHIFT                 0
#define SCE_REGGEN_SCE_AES_FAKE_RND_SCE_AES_FAKE_RND_MASK                  0x00000007
#define SCE_REGGEN_SCE_SHA_FAKE_RND                 0x001c
#define SCE_REGGEN_SCE_SHA_FAKE_RND_SCE_SHA_FAKE_RND_SHIFT                 0
#define SCE_REGGEN_SCE_SHA_FAKE_RND_SCE_SHA_FAKE_RND_MASK                  0x00000007
#define SCE_REGGEN_SCE_MST_BUSY                     0x0020
#define SCE_REGGEN_SCE_MST_BUSY_SCE_MST_BUSY_SHIFT                         0
#define SCE_REGGEN_SCE_MST_BUSY_SCE_MST_BUSY_MASK                          0x0000000f
#define SCE_REGGEN_SCE_HASH_FAKE_EN                 0x0024
#define SCE_REGGEN_SCE_HASH_FAKE_EN_SCE_HASH_FAKE_EN_SHIFT                 0
#define SCE_REGGEN_SCE_HASH_FAKE_EN_SCE_HASH_FAKE_EN_MASK                  0x00000007
#define SCE_REGGEN_SCE_DBG_TEST_GROUP0              0x0028
#define SCE_REGGEN_SCE_DBG_TEST_GROUP1              0x002c
#define SCE_REGGEN_SCE_DBG_TEST_GROUP2              0x0030
#define SCE_REGGEN_SCE_DBG_TEST_GROUP3              0x0034
#define SCE_REGGEN_SCE_DBG_TEST_GROUP4              0x0038
#define SCE_REGGEN_SCE_DBG_TEST_GROUP5              0x003c
#define SCE_REGGEN_SCE_CMD_ADDR_L                   0x0040
#define SCE_REGGEN_SCE_CMD_ADDR_H                   0x0044
#define SCE_REGGEN_SCE_CMD_CFG_DONE                 0x0048
#define SCE_REGGEN_SCE_CMD_CFG_DONE_CMD_CFG_DONE_SHIFT                     0
#define SCE_REGGEN_SCE_BURST_LEN                    0x004c
#define SCE_REGGEN_SCE_BURST_LEN_BURST_LEN_CFG_SHIFT                       0
#define SCE_REGGEN_SCE_BURST_LEN_BURST_LEN_CFG_MASK                        0x000000ff
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL            0x0054
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_AF_LEVEL_SHIFT    0
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_AF_LEVEL_MASK     0x000000ff
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_AE_LEVEL_SHIFT    8
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_AE_LEVEL_MASK     0x00000700
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_RAM_AE_LEVEL_SHIFT 16
#define SCE_REGGEN_SCE_DBG_RD_FIFO_LEVEL_SCE_MST_RD_FIFO_RAM_AE_LEVEL_MASK  0x00ff0000
#define SCE_REGGEN_SCE_DBG_WR_FIFO_LEVEL            0x0058
#define SCE_REGGEN_SCE_DBG_WR_FIFO_LEVEL_SCE_MST_WR_FIFO_AF_LEVEL_SHIFT    0
#define SCE_REGGEN_SCE_DBG_WR_FIFO_LEVEL_SCE_MST_WR_FIFO_AF_LEVEL_MASK     0x000000ff
#define SCE_REGGEN_SCE_DBG_WR_FIFO_LEVEL_SCE_MST_WR_FIFO_AE_LEVEL_SHIFT    8
#define SCE_REGGEN_SCE_DBG_WR_FIFO_LEVEL_SCE_MST_WR_FIFO_AE_LEVEL_MASK     0x00000700
#define SCE_REGGEN_SCE_DBG_CMD_FIFO_LEVEL           0x005c
#define SCE_REGGEN_SCE_DBG_CMD_FIFO_LEVEL_SCE_MST_CMD_FIFO_AF_LEVEL_SHIFT  0
#define SCE_REGGEN_SCE_DBG_CMD_FIFO_LEVEL_SCE_MST_CMD_FIFO_AF_LEVEL_MASK   0x0000001f
#define SCE_REGGEN_SCE_DBG_CMD_FIFO_LEVEL_SCE_MST_CMD_FIFO_AE_LEVEL_SHIFT  5
#define SCE_REGGEN_SCE_DBG_CMD_FIFO_LEVEL_SCE_MST_CMD_FIFO_AE_LEVEL_MASK   0x000003e0
#define SCE_REGGEN_SCE_DBG_RD_FIFO_STATUS           0x0060
#define SCE_REGGEN_SCE_DBG_RD_FIFO_STATUS_SCE_MST_RD_FIFO_STATUS_SHIFT     0
#define SCE_REGGEN_SCE_DBG_RD_FIFO_STATUS_SCE_MST_RD_FIFO_STATUS_MASK      0x00001fff
#define SCE_REGGEN_SCE_DBG_WR_FIFO_STATUS           0x0064
#define SCE_REGGEN_SCE_DBG_WR_FIFO_STATUS_SCE_MST_WR_FIFO_STATUS_SHIFT     0
#define SCE_REGGEN_SCE_DBG_WR_FIFO_STATUS_SCE_MST_WR_FIFO_STATUS_MASK      0x00001fff
#define SCE_REGGEN_SCE_CMD_FIFO_STATUS              0x0068
#define SCE_REGGEN_SCE_CMD_FIFO_STATUS_SCE_MST_CMD_FIFO_STATUS_SHIFT       0
#define SCE_REGGEN_SCE_CMD_FIFO_STATUS_SCE_MST_CMD_FIFO_STATUS_MASK        0x000001ff
#define SCE_REGGEN_SCE_DBG_FIFO_ERR                 0x006c
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_CMD_FIFO_ERR_SHIFT             0
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_CMD_FIFO_ERR_MASK              0x00000003
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_RD_FIFO_ERR_SHIFT              2
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_RD_FIFO_ERR_MASK               0x0000000c
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_WR_FIFO_ERR_SHIFT              4
#define SCE_REGGEN_SCE_DBG_FIFO_ERR_SCE_MST_WR_FIFO_ERR_MASK               0x00000030
#define SCE_REGGEN_SCE_DATA_FIFO_CLR                0x0074
#define SCE_REGGEN_SCE_DATA_FIFO_CLR_IFIFO_CLEAR_SHIFT                     0
#define SCE_REGGEN_SCE_DATA_FIFO_CLR_IFIFO_CLEAR_MASK                      0x00000001
#define SCE_REGGEN_SCE_DATA_FIFO_CLR_OFIFO_CLEAR_SHIFT                     1
#define SCE_REGGEN_SCE_DATA_FIFO_CLR_OFIFO_CLEAR_MASK                      0x00000002
#define SCE_REGGEN_SCE_CMD_FIFO_CLR                 0x007c
#define SCE_REGGEN_SCE_CMD_FIFO_CLR_CMDFIFO_CLEAR_SHIFT                    0
#define SCE_REGGEN_SCE_CMD_FIFO_CLR_CMDFIFO_CLEAR_MASK                     0x00000001
#define SCE_REGGEN_SCE_CACHE_CFG                    0x0080
#define SCE_REGGEN_SCE_CACHE_CFG_WR_MCACHE_CFG_SHIFT                       0
#define SCE_REGGEN_SCE_CACHE_CFG_WR_MCACHE_CFG_MASK                        0x0000000f
#define SCE_REGGEN_SCE_CACHE_CFG_RD_MCACHE_CFG_SHIFT                       4
#define SCE_REGGEN_SCE_CACHE_CFG_RD_MCACHE_CFG_MASK                        0x000000f0
#define SCE_REGGEN_SCE_RESP_CLR                     0x0084
#define SCE_REGGEN_SCE_RESP_CLR_MST_WERR_CLR_SHIFT                         0
#define SCE_REGGEN_SCE_RESP_CLR_MST_RERR_CLR_SHIFT                         1
#define SCE_REGGEN_SCE_DBG_MST_RESP                 0x0088
#define SCE_REGGEN_SCE_DBG_MST_RESP_SCE_DBG_MST_RESP_SHIFT                 0
#define SCE_REGGEN_SCE_DBG_MST_RESP_SCE_DBG_MST_RESP_MASK                  0x003fffff
#define SCE_REGGEN_SCE_DBG_DESC_DONE_CNT            0x008c
#define SCE_REGGEN_SCE_DBG_DESC_LD_CNT              0x0090
#define SCE_REGGEN_SCE_DBG_DESC_RUN_CNT             0x0094
#define SCE_REGGEN_SCE_DBG_SEL                      0x0098
#define SCE_REGGEN_SCE_DBG_SEL_SCE_DBG_SEL_SHIFT                           0
#define SCE_REGGEN_SCE_DBG_SEL_SCE_DBG_SEL_MASK                            0x0000003f
#define SCE_REGGEN_SCE_DBG_GROUP                    0x009c
#define SCE_REGGEN_SCE_DBG_ERR_CLR                  0x00a0
#define SCE_REGGEN_SCE_DBG_ERR_CLR_SCE_DBG_ERR_CLR_SHIFT                   0
#define SCE_REGGEN_SCE_DBG_TEST_GROUP6              0x00a4
#define SCE_REGGEN_SCE_DBG_TEST_GROUP7              0x00a8
#define SCE_REGGEN_REGFILE_CGBYPASS                 0x00ac
#define SCE_REGGEN_REGFILE_CGBYPASS_REGFILE_CGBYPASS_SHIFT                 0
#define SCE_REGGEN_REGFILE_CGBYPASS_REGFILE_CGBYPASS_MASK                  0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_version : 32;
    } reg;
} sce_reggen_sce_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_intr_raw_status :  2;
        unsigned int reserved_0          : 30;
    } reg;
} sce_reggen_sce_intr_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_intr_raw_mask :  2;
        unsigned int reserved_0        : 30;
    } reg;
} sce_reggen_sce_intr_raw_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_intr_raw_msked :  2;
        unsigned int reserved_0         : 30;
    } reg;
} sce_reggen_sce_intr_raw_msked_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_int_clr :  1;
        unsigned int reserved_0  : 31;
    } reg;
} sce_reggen_sce_int_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_testpoint_group_sel :  6;
        unsigned int sce_ela_group_sel       :  6;
        unsigned int reserved_0              : 20;
    } reg;
} sce_reggen_sce_test_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_aes_fake_rnd :  3;
        unsigned int reserved_0       : 29;
    } reg;
} sce_reggen_sce_aes_fake_rnd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sha_fake_rnd :  3;
        unsigned int reserved_0       : 29;
    } reg;
} sce_reggen_sce_sha_fake_rnd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_busy :  4;
        unsigned int reserved_0   : 28;
    } reg;
} sce_reggen_sce_mst_busy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_hash_fake_en :  3;
        unsigned int reserved_0       : 29;
    } reg;
} sce_reggen_sce_hash_fake_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group0 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group1 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group2 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group3 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group4 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group5 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_addr_l : 32;
    } reg;
} sce_reggen_sce_cmd_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_addr_h : 32;
    } reg;
} sce_reggen_sce_cmd_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_cfg_done :  1;
        unsigned int reserved_0   : 31;
    } reg;
} sce_reggen_sce_cmd_cfg_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int burst_len_cfg :  8;
        unsigned int reserved_0    : 24;
    } reg;
} sce_reggen_sce_burst_len_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_rd_fifo_af_level     :  8;
        unsigned int sce_mst_rd_fifo_ae_level     :  3;
        unsigned int reserved_0                   :  5;
        unsigned int sce_mst_rd_fifo_ram_ae_level :  8;
        unsigned int reserved_1                   :  8;
    } reg;
} sce_reggen_sce_dbg_rd_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_wr_fifo_af_level :  8;
        unsigned int sce_mst_wr_fifo_ae_level :  3;
        unsigned int reserved_0               : 21;
    } reg;
} sce_reggen_sce_dbg_wr_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_cmd_fifo_af_level :  5;
        unsigned int sce_mst_cmd_fifo_ae_level :  5;
        unsigned int reserved_0                : 22;
    } reg;
} sce_reggen_sce_dbg_cmd_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_rd_fifo_status : 13;
        unsigned int reserved_0             : 19;
    } reg;
} sce_reggen_sce_dbg_rd_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_wr_fifo_status : 13;
        unsigned int reserved_0             : 19;
    } reg;
} sce_reggen_sce_dbg_wr_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_cmd_fifo_status :  9;
        unsigned int reserved_0              : 23;
    } reg;
} sce_reggen_sce_cmd_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_mst_cmd_fifo_err :  2;
        unsigned int sce_mst_rd_fifo_err  :  2;
        unsigned int sce_mst_wr_fifo_err  :  2;
        unsigned int reserved_0           : 26;
    } reg;
} sce_reggen_sce_dbg_fifo_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ififo_clear :  1;
        unsigned int ofifo_clear :  1;
        unsigned int reserved_0  : 30;
    } reg;
} sce_reggen_sce_data_fifo_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdfifo_clear :  1;
        unsigned int reserved_0    : 31;
    } reg;
} sce_reggen_sce_cmd_fifo_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wr_mcache_cfg :  4;
        unsigned int rd_mcache_cfg :  4;
        unsigned int reserved_0    : 24;
    } reg;
} sce_reggen_sce_cache_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mst_werr_clr :  1;
        unsigned int mst_rerr_clr :  1;
        unsigned int reserved_0   : 30;
    } reg;
} sce_reggen_sce_resp_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_mst_resp : 22;
        unsigned int reserved_0       : 10;
    } reg;
} sce_reggen_sce_dbg_mst_resp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_desc_cnt : 32;
    } reg;
} sce_reggen_sce_dbg_desc_done_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_desc_ld_cnt : 32;
    } reg;
} sce_reggen_sce_dbg_desc_ld_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_desc_run_cnt : 32;
    } reg;
} sce_reggen_sce_dbg_desc_run_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_sel :  6;
        unsigned int reserved_0  : 26;
    } reg;
} sce_reggen_sce_dbg_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_group : 32;
    } reg;
} sce_reggen_sce_dbg_group_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_err_clr :  1;
        unsigned int reserved_0      : 31;
    } reg;
} sce_reggen_sce_dbg_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group6 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_dbg_test_group7 : 32;
    } reg;
} sce_reggen_sce_dbg_test_group7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int regfile_cgbypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} sce_reggen_regfile_cgbypass_t;

#endif
