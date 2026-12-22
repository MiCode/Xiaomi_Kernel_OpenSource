/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_tbs_dgb
 *
 */

#ifndef __BELL_TBS_DGB_REGIF_H__
#define __BELL_TBS_DGB_REGIF_H__

#define BEL06_HEAD         0x0000
#define BEL06_TBS_DB0      0x0004
#define BEL06_TBS_DB0_CMD_WR_ERR_SHIFT       0
#define BEL06_TBS_DB0_CMD_WR_ERR_MASK        0x00000001
#define BEL06_TBS_DB0_MSG_WR_ERR_SHIFT       1
#define BEL06_TBS_DB0_MSG_WR_ERR_MASK        0x00000006
#define BEL06_TBS_DB0_FLUSH_WR_ERR_SHIFT     3
#define BEL06_TBS_DB0_FLUSH_WR_ERR_MASK      0x00000018
#define BEL06_TBS_DB0_FLUSH_DONE_WR_ERR_SHIFT 5
#define BEL06_TBS_DB0_FLUSH_DONE_WR_ERR_MASK  0x00000060
#define BEL06_TBS_DB0_INIT_DONE_WR_ERR_SHIFT 7
#define BEL06_TBS_DB0_INIT_DONE_WR_ERR_MASK  0x00000180
#define BEL06_TBS_DB1      0x0008
#define BEL06_TBS_DB1_TBS_IDLE_SHIFT         0
#define BEL06_TBS_DB1_TBS_IDLE_MASK          0x00000001
#define BEL06_TBS_DB1_WS_MSG_FIFO_FULL_SHIFT 1
#define BEL06_TBS_DB1_WS_MSG_FIFO_FULL_MASK  0x00000006
#define BEL06_TBS_DB1_WS_MSG_FIFO_EMPTY_SHIFT 3
#define BEL06_TBS_DB1_WS_MSG_FIFO_EMPTY_MASK  0x00000018
#define BEL06_TBS_DB1_BD_MSG_FIFO_FULL_SHIFT 5
#define BEL06_TBS_DB1_BD_MSG_FIFO_FULL_MASK  0x00000020
#define BEL06_TBS_DB1_BD_MSG_FIFO_EMPTY_SHIFT 6
#define BEL06_TBS_DB1_BD_MSG_FIFO_EMPTY_MASK  0x00000040
#define BEL06_TBS_DB1_BD_WARP_OTSD_CNT_SHIFT 7
#define BEL06_TBS_DB1_BD_WARP_OTSD_CNT_MASK  0x00003f80
#define BEL06_TBS_DB1_PU0_WARP_OTSD_CNT_SHIFT 14
#define BEL06_TBS_DB1_PU0_WARP_OTSD_CNT_MASK  0x000fc000
#define BEL06_TBS_DB1_PU1_WARP_OTSD_CNT_SHIFT 20
#define BEL06_TBS_DB1_PU1_WARP_OTSD_CNT_MASK  0x03f00000
#define BEL06_TBS_DB1_WARP_INFO_CNT_SHIFT    26
#define BEL06_TBS_DB1_WARP_INFO_CNT_MASK     0x0c000000
#define BEL06_TBS_DB2      0x000c
#define BEL06_TBS_DB3      0x0010
#define BEL06_TBS_DB4      0x0014
#define BEL06_TBS_DB5      0x0018
#define BEL06_TAIL         0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel06_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_wr_err        :  1;
        unsigned int msg_wr_err        :  2;
        unsigned int flush_wr_err      :  2;
        unsigned int flush_done_wr_err :  2;
        unsigned int init_done_wr_err  :  2;
        unsigned int reserved_0        : 23;
    } reg;
} bel06_tbs_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbs_idle          :  1;
        unsigned int ws_msg_fifo_full  :  2;
        unsigned int ws_msg_fifo_empty :  2;
        unsigned int bd_msg_fifo_full  :  1;
        unsigned int bd_msg_fifo_empty :  1;
        unsigned int bd_warp_otsd_cnt  :  7;
        unsigned int pu0_warp_otsd_cnt :  6;
        unsigned int pu1_warp_otsd_cnt :  6;
        unsigned int warp_info_cnt     :  2;
        unsigned int reserved_0        :  4;
    } reg;
} bel06_tbs_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int blk_status_l : 32;
    } reg;
} bel06_tbs_db2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int blk_status_h : 32;
    } reg;
} bel06_tbs_db3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int blk_bar_status_l : 32;
    } reg;
} bel06_tbs_db4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int blk_bar_status_h : 32;
    } reg;
} bel06_tbs_db5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel06_tail_t;

#endif
