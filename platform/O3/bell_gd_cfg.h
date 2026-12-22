/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_gd_cfg
 *
 */

#ifndef __BELL_GD_CFG_REGIF_H__
#define __BELL_GD_CFG_REGIF_H__

#define BELL_GD_CFG_HEAD                              0x0000
#define BELL_GD_CFG_STATE                             0x0004
#define BELL_GD_CFG_STATE_CU_POWER_ON_SHIFT                      0
#define BELL_GD_CFG_STATE_CU_POWER_ON_MASK                       0x0000000f
#define BELL_GD_CFG_CFG                               0x0008
#define BELL_GD_CFG_CFG_CFG_DSMEM_SIZE_SHIFT                     0
#define BELL_GD_CFG_CFG_CFG_DSMEM_SIZE_MASK                      0x00000003
#define BELL_GD_CFG_CHK                               0x000c
#define BELL_GD_CFG_CHK_CHK_ALC_WARP_MODE_SHIFT                  0
#define BELL_GD_CFG_CHK_CHK_ALC_WARP_MODE_MASK                   0x00000001
#define BELL_GD_CFG_GD_DEBUG_STATUS_0                 0x4000
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_WS_ABI_BUF_SHIFT           0
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_WS_ABI_BUF_MASK            0x00000003
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_CACHE_FLUSH_STATUS_SHIFT   2
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_CACHE_FLUSH_STATUS_MASK    0x0000007c
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_GD_IDLE_SHIFT              7
#define BELL_GD_CFG_GD_DEBUG_STATUS_0_GD_IDLE_MASK               0x00000080
#define BELL_GD_CFG_GD_DEBUG_STATUS_1                 0x4004
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_G2B_VALID_SHIFT         0
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_G2B_VALID_MASK          0x00000001
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_LOOP_VALID_SHIFT    1
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_LOOP_VALID_MASK     0x00000002
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_STAGE_SHIFT         2
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_STAGE_MASK          0x0000000c
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_MUX_VALID_SHIFT         4
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_MUX_VALID_MASK          0x00000010
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_BD_CREDIT_CNT_SHIFT     5
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_BD_CREDIT_CNT_MASK      0x000000e0
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_DISPATCH_DONE_SHIFT     8
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_DISPATCH_DONE_MASK      0x00000100
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_CU_REQ_SHIFT        9
#define BELL_GD_CFG_GD_DEBUG_STATUS_1_GD_ALC_CU_REQ_MASK         0x00001e00
#define BELL_GD_CFG_BD_DEBUG_STATUS_0                 0x4008
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_GD_BD_FIFO_DEPTH_SHIFT     0
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_GD_BD_FIFO_DEPTH_MASK      0x00000007
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_BLK_DONE_SHIFT          3
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_BLK_DONE_MASK           0x00000008
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_FIRST_WARP_SHIFT        4
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_FIRST_WARP_MASK         0x00000010
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_LAST_WARP_SHIFT         5
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_LAST_WARP_MASK          0x00000020
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_WARP_NUM_SHIFT          6
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_WARP_NUM_MASK           0x00001fc0
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_LAST_BLK_SHIFT          13
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_LAST_BLK_MASK           0x00002000
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_DISPATCH_DONE_SHIFT     14
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_BD_DISPATCH_DONE_MASK      0x00004000
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_WARP_DONE_FIFO_DEPTH_SHIFT 16
#define BELL_GD_CFG_BD_DEBUG_STATUS_0_WARP_DONE_FIFO_DEPTH_MASK  0xffff0000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1                 0x400c
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_CTRL_CNT_SHIFT          0
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_CTRL_CNT_MASK           0x00000003
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_GD2BD_FIFO_EMPTY_SHIFT     2
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_GD2BD_FIFO_EMPTY_MASK      0x00000004
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_GD2BD_FIFO_FULL_SHIFT      3
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_GD2BD_FIFO_FULL_MASK       0x00000008
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_TBS2BD_FIFO_EMPTY_SHIFT    4
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_TBS2BD_FIFO_EMPTY_MASK     0x000000f0
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_TBS2BD_FIFO_FULL_SHIFT     8
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_TBS2BD_FIFO_FULL_MASK      0x00000f00
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_BLK_PROCESS_IDLE_SHIFT  12
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_BLK_PROCESS_IDLE_MASK   0x00001000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_TBS_AVL_IDLE_SHIFT      13
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_TBS_AVL_IDLE_MASK       0x00002000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_INIT_DONE_AVL_IDLE_SHIFT 14
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_INIT_DONE_AVL_IDLE_MASK  0x00004000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_ICACHE_FLUSH_AVL_SHIFT  15
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_ICACHE_FLUSH_AVL_MASK   0x00008000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_BCACHE_FLUSH_AVL_SHIFT  16
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_BCACHE_FLUSH_AVL_MASK   0x00010000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_DCACHE_FLUSH_AVL_SHIFT  17
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_DCACHE_FLUSH_AVL_MASK   0x00020000
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_IDLE_SHIFT              18
#define BELL_GD_CFG_BD_DEBUG_STATUS_1_BD_IDLE_MASK               0x00040000
#define BELL_GD_CFG_TAIL                              0x7000

#define GD_DEBUG_WARP_STATUS_BASE_0  0x4200
#define GD_DEBUG_WARP_STATUS_BASE_1  0x4204
#define GD_DEBUG_WARP_STATUS_BASE_2  0x4208
#define GD_DEBUG_WARP_STATUS_BASE_3  0x420c
#define GD_DEBUG_WARP_STATUS_BASE_4  0x4210
#define GD_DEBUG_WARP_STATUS_BASE_5  0x4214
#define GD_DEBUG_WARP_STATUS_BASE_6  0x4218
#define GD_DEBUG_WARP_STATUS_BASE_7  0x421c

#define BELL_GD_CFG_GD_DEBUG_WARP_STATUS_4(base)             base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_gd_cfg_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cu_power_on :  4;
        unsigned int reserved_0  : 28;
    } reg;
} bell_gd_cfg_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsmem_size :  2;
        unsigned int reserved_0     : 30;
    } reg;
} bell_gd_cfg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chk_alc_warp_mode :  1;
        unsigned int reserved_0        : 31;
    } reg;
} bell_gd_cfg_chk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ws_abi_buf         :  2;
        unsigned int cache_flush_status :  5;
        unsigned int gd_idle            :  1;
        unsigned int reserved_0         : 24;
    } reg;
} bell_gd_cfg_gd_debug_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gd_g2b_valid      :  1;
        unsigned int gd_alc_loop_valid :  1;
        unsigned int gd_alc_stage      :  2;
        unsigned int gd_mux_valid      :  1;
        unsigned int gd_bd_credit_cnt  :  3;
        unsigned int gd_dispatch_done  :  1;
        unsigned int gd_alc_cu_req     :  4;
        unsigned int reserved_0        : 19;
    } reg;
} bell_gd_cfg_gd_debug_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gd_bd_fifo_depth     :  3;
        unsigned int bd_blk_done          :  1;
        unsigned int bd_first_warp        :  1;
        unsigned int bd_last_warp         :  1;
        unsigned int bd_warp_num          :  7;
        unsigned int bd_last_blk          :  1;
        unsigned int bd_dispatch_done     :  1;
        unsigned int reserved_0           :  1;
        unsigned int warp_done_fifo_depth : 16;
    } reg;
} bell_gd_cfg_bd_debug_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bd_ctrl_cnt           :  2;
        unsigned int gd2bd_fifo_empty      :  1;
        unsigned int gd2bd_fifo_full       :  1;
        unsigned int tbs2bd_fifo_empty     :  4;
        unsigned int tbs2bd_fifo_full      :  4;
        unsigned int bd_blk_process_idle   :  1;
        unsigned int bd_tbs_avl_idle       :  1;
        unsigned int bd_init_done_avl_idle :  1;
        unsigned int bd_icache_flush_avl   :  1;
        unsigned int bd_bcache_flush_avl   :  1;
        unsigned int bd_dcache_flush_avl   :  1;
        unsigned int bd_idle               :  1;
        unsigned int reserved_0            : 13;
    } reg;
} bell_gd_cfg_bd_debug_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_gd_cfg_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int warp_staus : 32;
    } reg;
} bell_gd_cfg_gd_debug_warp_status_t;

#endif
