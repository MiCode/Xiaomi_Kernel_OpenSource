/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for xrcp_reg
 *
 */

#ifndef __XRCP_REG_REGIF_H__
#define __XRCP_REG_REGIF_H__

#define XRCP_REG_XRCP_CMDFIFO_STATUS                 0x0000
#define XRCP_REG_XRCP_CMDFIFO_STATUS_XRCP_MST_CMD_FIFO_STATUS_SHIFT       0
#define XRCP_REG_XRCP_CMDFIFO_STATUS_XRCP_MST_CMD_FIFO_STATUS_MASK        0x000001ff
#define XRCP_REG_XRCP_CMD_START_ADDRESS_LOW          0x0100
#define XRCP_REG_XRCP_CMD_START_ADDRESS_HIGH         0x0104
#define XRCP_REG_XRCP_CMD_CFG_DONE                   0x0108
#define XRCP_REG_XRCP_CMD_CFG_DONE_XRCP_CMD_CFG_DONE_SHIFT                0
#define XRCP_REG_XRCP_INT_MASK                       0x0200
#define XRCP_REG_XRCP_INT_MASK_XRCP_INTR_MASK_SHIFT                       0
#define XRCP_REG_XRCP_INT_MASK_XRCP_INTR_MASK_MASK                        0x00000007
#define XRCP_REG_XRCP_INT_RAW_STATUS                 0x0204
#define XRCP_REG_XRCP_INT_RAW_STATUS_XRCP_INTR_RAW_STATUS_SHIFT           0
#define XRCP_REG_XRCP_INT_RAW_STATUS_XRCP_INTR_RAW_STATUS_MASK            0x00000007
#define XRCP_REG_XRCP_INT_STATUS                     0x0208
#define XRCP_REG_XRCP_INT_STATUS_XRCP_INTR_STATUS_SHIFT                   0
#define XRCP_REG_XRCP_INT_STATUS_XRCP_INTR_STATUS_MASK                    0x00000007
#define XRCP_REG_XRCP_INT_CLR                        0x020c
#define XRCP_REG_XRCP_INT_CLR_XRCP_INTR_CLR_SHIFT                         0
#define XRCP_REG_XRCP_STATUS0                        0x0210
#define XRCP_REG_XRCP_STATUS1                        0x0214
#define XRCP_REG_XRCP_STATUS2                        0x0218
#define XRCP_REG_XRCP_STATUS3                        0x021c
#define XRCP_REG_XRCP_STATUS3_XRCP_CMDID_LAST_FINISHED_SHIFT              0
#define XRCP_REG_XRCP_STATUS3_XRCP_CMDID_LAST_FINISHED_MASK               0x0000ffff
#define XRCP_REG_XRCP_STATUS3_XRCP_CMDID_IS_PROCESSING_SHIFT              16
#define XRCP_REG_XRCP_STATUS3_XRCP_CMDID_IS_PROCESSING_MASK               0xffff0000
#define XRCP_REG_XRCP_STATUS4                        0x0220
#define XRCP_REG_XRCP_STATUS4_ENGMST_TRANS_BUSY_SHIFT                     0
#define XRCP_REG_XRCP_STATUS4_ENGMST_TRANS_BUSY_MASK                      0x00000001
#define XRCP_REG_XRCP_STATUS4_ENGMST_WR_BUSY_SHIFT                        1
#define XRCP_REG_XRCP_STATUS4_ENGMST_WR_BUSY_MASK                         0x00000002
#define XRCP_REG_XRCP_STATUS4_ENGMST_RD_BUSY_SHIFT                        2
#define XRCP_REG_XRCP_STATUS4_ENGMST_RD_BUSY_MASK                         0x00000004
#define XRCP_REG_XRCP_STATUS4_MSU_BUSY_SHIFT                              3
#define XRCP_REG_XRCP_STATUS4_MSU_BUSY_MASK                               0x00000008
#define XRCP_REG_XRCP_DBG_RD_FIFO_LEVEL              0x0300
#define XRCP_REG_XRCP_DBG_RD_FIFO_LEVEL_XRCP_MST_RD_FIFO_AF_LEVEL_SHIFT   0
#define XRCP_REG_XRCP_DBG_RD_FIFO_LEVEL_XRCP_MST_RD_FIFO_AF_LEVEL_MASK    0x000001ff
#define XRCP_REG_XRCP_DBG_RD_FIFO_LEVEL_XRCP_MST_RD_FIFO_AE_LEVEL_SHIFT   9
#define XRCP_REG_XRCP_DBG_RD_FIFO_LEVEL_XRCP_MST_RD_FIFO_AE_LEVEL_MASK    0x00000e00
#define XRCP_REG_XRCP_DBG_WR_FIFO_LEVEL              0x0304
#define XRCP_REG_XRCP_DBG_WR_FIFO_LEVEL_XRCP_MST_WR_FIFO_AF_LEVEL_SHIFT   0
#define XRCP_REG_XRCP_DBG_WR_FIFO_LEVEL_XRCP_MST_WR_FIFO_AF_LEVEL_MASK    0x000000ff
#define XRCP_REG_XRCP_DBG_WR_FIFO_LEVEL_XRCP_MST_WR_FIFO_AE_LEVEL_SHIFT   8
#define XRCP_REG_XRCP_DBG_WR_FIFO_LEVEL_XRCP_MST_WR_FIFO_AE_LEVEL_MASK    0x00000700
#define XRCP_REG_XRCP_DBG_CMD_FIFO_LEVEL             0x0308
#define XRCP_REG_XRCP_DBG_CMD_FIFO_LEVEL_XRCP_MST_CMD_FIFO_AF_LEVEL_SHIFT 0
#define XRCP_REG_XRCP_DBG_CMD_FIFO_LEVEL_XRCP_MST_CMD_FIFO_AF_LEVEL_MASK  0x0000003f
#define XRCP_REG_XRCP_DBG_CMD_FIFO_LEVEL_XRCP_MST_CMD_FIFO_AE_LEVEL_SHIFT 6
#define XRCP_REG_XRCP_DBG_CMD_FIFO_LEVEL_XRCP_MST_CMD_FIFO_AE_LEVEL_MASK  0x00000fc0
#define XRCP_REG_XRCP_DBG_METAFIFO_LEVEL             0x030c
#define XRCP_REG_XRCP_DBG_METAFIFO_LEVEL_XRCP_MST_METAFIFO_AF_LEVEL_SHIFT 0
#define XRCP_REG_XRCP_DBG_METAFIFO_LEVEL_XRCP_MST_METAFIFO_AF_LEVEL_MASK  0x0000000f
#define XRCP_REG_XRCP_DBG_METAFIFO_LEVEL_XRCP_MST_METAFIFO_AE_LEVEL_SHIFT 4
#define XRCP_REG_XRCP_DBG_METAFIFO_LEVEL_XRCP_MST_METAFIFO_AE_LEVEL_MASK  0x000000f0
#define XRCP_REG_XRCP_DBG_RD_FIFO_STATUS             0x0310
#define XRCP_REG_XRCP_DBG_RD_FIFO_STATUS_XRCP_MST_RD_FIFO_STATUS_SHIFT    0
#define XRCP_REG_XRCP_DBG_RD_FIFO_STATUS_XRCP_MST_RD_FIFO_STATUS_MASK     0x00003fff
#define XRCP_REG_XRCP_DBG_WR_FIFO_STATUS             0x0314
#define XRCP_REG_XRCP_DBG_WR_FIFO_STATUS_XRCP_MST_WR_FIFO_STATUS_SHIFT    0
#define XRCP_REG_XRCP_DBG_WR_FIFO_STATUS_XRCP_MST_WR_FIFO_STATUS_MASK     0x00001fff
#define XRCP_REG_XRCP_DBG_META_FIFO_STATUS           0x031c
#define XRCP_REG_XRCP_DBG_META_FIFO_STATUS_XRCP_MST_META_FIFO_STATUS_SHIFT 0
#define XRCP_REG_XRCP_DBG_META_FIFO_STATUS_XRCP_MST_META_FIFO_STATUS_MASK  0x000001ff
#define XRCP_REG_XRCP_DBG_FIFO_ERR                   0x0320
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_CMD_FIFO_ERR_SHIFT            0
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_CMD_FIFO_ERR_MASK             0x00000003
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_RD_FIFO_ERR_SHIFT             2
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_RD_FIFO_ERR_MASK              0x0000000c
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_WR_FIFO_ERR_SHIFT             4
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_WR_FIFO_ERR_MASK              0x00000030
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_META_FIFO_ERR_SHIFT           6
#define XRCP_REG_XRCP_DBG_FIFO_ERR_XRCP_MST_META_FIFO_ERR_MASK            0x000000c0
#define XRCP_REG_XRCP_DATA_FIFO_CLR                  0x0324
#define XRCP_REG_XRCP_DATA_FIFO_CLR_IFIFO_CLEAR_SHIFT                     0
#define XRCP_REG_XRCP_DATA_FIFO_CLR_IFIFO_CLEAR_MASK                      0x00000001
#define XRCP_REG_XRCP_DATA_FIFO_CLR_OFIFO_CLEAR_SHIFT                     1
#define XRCP_REG_XRCP_DATA_FIFO_CLR_OFIFO_CLEAR_MASK                      0x00000002
#define XRCP_REG_XRCP_DATA_FIFO_CLR_METAFIFO_CLEAR_SHIFT                  2
#define XRCP_REG_XRCP_DATA_FIFO_CLR_METAFIFO_CLEAR_MASK                   0x00000004
#define XRCP_REG_XRCP_CMD_FIFO_CLR                   0x0328
#define XRCP_REG_XRCP_CMD_FIFO_CLR_CMDFIFO_WR_CLEAR_SHIFT                 0
#define XRCP_REG_XRCP_CMD_FIFO_CLR_CMDFIFO_WR_CLEAR_MASK                  0x00000001
#define XRCP_REG_XRCP_CMD_FIFO_CLR_CMDFIFO_RD_CLEAR_SHIFT                 1
#define XRCP_REG_XRCP_CMD_FIFO_CLR_CMDFIFO_RD_CLEAR_MASK                  0x00000002
#define XRCP_REG_XRCP_CACHE_CFG                      0x032c
#define XRCP_REG_XRCP_CACHE_CFG_WR_MCACHE_CFG_SHIFT                       0
#define XRCP_REG_XRCP_CACHE_CFG_WR_MCACHE_CFG_MASK                        0x0000000f
#define XRCP_REG_XRCP_CACHE_CFG_RD_MCACHE_CFG_SHIFT                       4
#define XRCP_REG_XRCP_CACHE_CFG_RD_MCACHE_CFG_MASK                        0x000000f0
#define XRCP_REG_XRCP_DBG_MST_RESP                   0x0330
#define XRCP_REG_XRCP_DBG_MST_RESP_XRCP_DBG_MST_RESP_SHIFT                0
#define XRCP_REG_XRCP_DBG_MST_RESP_XRCP_DBG_MST_RESP_MASK                 0x003fffff
#define XRCP_REG_XRCP_DBG_SEL                        0x0334
#define XRCP_REG_XRCP_DBG_SEL_XRCP_DBG_SEL_SHIFT                          0
#define XRCP_REG_XRCP_DBG_SEL_XRCP_DBG_SEL_MASK                           0x0000003f
#define XRCP_REG_XRCP_DBG_GROUP                      0x0338
#define XRCP_REG_XRCP_DBG_ERR_CLR                    0x033c
#define XRCP_REG_XRCP_DBG_ERR_CLR_XRCP_DBG_ERR_CLR_SHIFT                  0
#define XRCP_REG_XRCP_TESTPIN_SEL                    0x0340
#define XRCP_REG_XRCP_TESTPIN_SEL_XRCP_TESTPIN_SEL_SHIFT                  0
#define XRCP_REG_XRCP_TESTPIN_SEL_XRCP_TESTPIN_SEL_MASK                   0x0000003f
#define XRCP_REG_XRCP_VERSION                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_cmd_fifo_status :  9;
        unsigned int reserved_0               : 23;
    } reg;
} xrcp_reg_xrcp_cmdfifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_address_low : 32;
    } reg;
} xrcp_reg_xrcp_cmd_start_address_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_address_high : 32;
    } reg;
} xrcp_reg_xrcp_cmd_start_address_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_cfg_done :  1;
        unsigned int reserved_0        : 31;
    } reg;
} xrcp_reg_xrcp_cmd_cfg_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_intr_mask :  3;
        unsigned int reserved_0     : 13;
        unsigned int _bm_           : 16;
    } reg;
} xrcp_reg_xrcp_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_intr_raw_status :  3;
        unsigned int reserved_0           : 29;
    } reg;
} xrcp_reg_xrcp_int_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_intr_status :  3;
        unsigned int reserved_0       : 29;
    } reg;
} xrcp_reg_xrcp_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_intr_clr :  3;
        unsigned int reserved_0    : 29;
    } reg;
} xrcp_reg_xrcp_int_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_received_cnt : 32;
    } reg;
} xrcp_reg_xrcp_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_processed_cnt : 32;
    } reg;
} xrcp_reg_xrcp_status1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmd_processing_cnt : 32;
    } reg;
} xrcp_reg_xrcp_status2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_cmdid_last_finished : 16;
        unsigned int xrcp_cmdid_is_processing : 16;
    } reg;
} xrcp_reg_xrcp_status3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int engmst_trans_busy :  1;
        unsigned int engmst_wr_busy    :  1;
        unsigned int engmst_rd_busy    :  1;
        unsigned int msu_busy          :  1;
        unsigned int reserved_0        : 28;
    } reg;
} xrcp_reg_xrcp_status4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_rd_fifo_af_level :  9;
        unsigned int xrcp_mst_rd_fifo_ae_level :  3;
        unsigned int reserved_0                :  4;
        unsigned int _bm_                      : 16;
    } reg;
} xrcp_reg_xrcp_dbg_rd_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_wr_fifo_af_level :  8;
        unsigned int xrcp_mst_wr_fifo_ae_level :  3;
        unsigned int reserved_0                :  5;
        unsigned int _bm_                      : 16;
    } reg;
} xrcp_reg_xrcp_dbg_wr_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_cmd_fifo_af_level :  6;
        unsigned int xrcp_mst_cmd_fifo_ae_level :  6;
        unsigned int reserved_0                 :  4;
        unsigned int _bm_                       : 16;
    } reg;
} xrcp_reg_xrcp_dbg_cmd_fifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_metafifo_af_level :  4;
        unsigned int xrcp_mst_metafifo_ae_level :  4;
        unsigned int reserved_0                 :  8;
        unsigned int _bm_                       : 16;
    } reg;
} xrcp_reg_xrcp_dbg_metafifo_level_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_rd_fifo_status : 14;
        unsigned int reserved_0              : 18;
    } reg;
} xrcp_reg_xrcp_dbg_rd_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_wr_fifo_status : 13;
        unsigned int reserved_0              : 19;
    } reg;
} xrcp_reg_xrcp_dbg_wr_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_meta_fifo_status :  9;
        unsigned int reserved_0                : 23;
    } reg;
} xrcp_reg_xrcp_dbg_meta_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_mst_cmd_fifo_err  :  2;
        unsigned int xrcp_mst_rd_fifo_err   :  2;
        unsigned int xrcp_mst_wr_fifo_err   :  2;
        unsigned int xrcp_mst_meta_fifo_err :  2;
        unsigned int reserved_0             : 24;
    } reg;
} xrcp_reg_xrcp_dbg_fifo_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ififo_clear    :  1;
        unsigned int ofifo_clear    :  1;
        unsigned int metafifo_clear :  1;
        unsigned int reserved_0     : 13;
        unsigned int _bm_           : 16;
    } reg;
} xrcp_reg_xrcp_data_fifo_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdfifo_wr_clear :  1;
        unsigned int cmdfifo_rd_clear :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} xrcp_reg_xrcp_cmd_fifo_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wr_mcache_cfg :  4;
        unsigned int rd_mcache_cfg :  4;
        unsigned int reserved_0    :  8;
        unsigned int _bm_          : 16;
    } reg;
} xrcp_reg_xrcp_cache_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_dbg_mst_resp : 22;
        unsigned int reserved_0        : 10;
    } reg;
} xrcp_reg_xrcp_dbg_mst_resp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_dbg_sel :  6;
        unsigned int reserved_0   : 26;
    } reg;
} xrcp_reg_xrcp_dbg_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_dbg_group : 32;
    } reg;
} xrcp_reg_xrcp_dbg_group_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_dbg_err_clr :  1;
        unsigned int reserved_0       : 31;
    } reg;
} xrcp_reg_xrcp_dbg_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_testpin_sel :  6;
        unsigned int reserved_0       : 26;
    } reg;
} xrcp_reg_xrcp_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_version : 32;
    } reg;
} xrcp_reg_xrcp_version_t;

#endif
