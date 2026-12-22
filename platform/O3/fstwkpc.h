/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for fstwkpc
 *
 */

#ifndef __FSTWKPC_REGIF_H__
#define __FSTWKPC_REGIF_H__

#define FSTWKPC_VERSION0           0x0000
#define FSTWKPC_LEVEL_WIDTH        0x0004
#define FSTWKPC_LEVEL_WIDTH_LEVEL_WIDTH_SHIFT    0
#define FSTWKPC_LEVEL_WIDTH_LEVEL_WIDTH_MASK     0x000003ff
#define FSTWKPC_BP                 0x0008
#define FSTWKPC_BP_BYPASS_ALL_SHIFT              0
#define FSTWKPC_BP_BYPASS_ALL_MASK               0x00000001
#define FSTWKPC_BP_DATSRC_WKP_SLC_MASK_SHIFT     1
#define FSTWKPC_BP_DATSRC_WKP_SLC_MASK_MASK      0x00000002
#define FSTWKPC_BP_DATSRC_WKP_DDR_MASK_SHIFT     2
#define FSTWKPC_BP_DATSRC_WKP_DDR_MASK_MASK      0x00000004
#define FSTWKPC_BP_OPCODE_WKP_SLC_MASK_SHIFT     3
#define FSTWKPC_BP_OPCODE_WKP_SLC_MASK_MASK      0x00000008
#define FSTWKPC_BP_OPCODE_WKP_DDR_MASK_SHIFT     4
#define FSTWKPC_BP_OPCODE_WKP_DDR_MASK_MASK      0x00000010
#define FSTWKPC_BP_ADDR_WKP_SLC_MASK_SHIFT       5
#define FSTWKPC_BP_ADDR_WKP_SLC_MASK_MASK        0x00000020
#define FSTWKPC_BP_ADDR_WKP_DDR_MASK_SHIFT       6
#define FSTWKPC_BP_ADDR_WKP_DDR_MASK_MASK        0x00000040
#define FSTWKPC_BP_DATSRC_PRE_EN_SHIFT           7
#define FSTWKPC_BP_DATSRC_PRE_EN_MASK            0x00000080
#define FSTWKPC_BP_OPCODE_PRE_EN_SHIFT           8
#define FSTWKPC_BP_OPCODE_PRE_EN_MASK            0x00000100
#define FSTWKPC_BP_ADDR_DIFF_PRE_EN_SHIFT        9
#define FSTWKPC_BP_ADDR_DIFF_PRE_EN_MASK         0x00000200
#define FSTWKPC_BP_WKP_DDR_MASK_SHIFT            10
#define FSTWKPC_BP_WKP_DDR_MASK_MASK             0x00000400
#define FSTWKPC_BP_WKP_SLC_MASK_SHIFT            11
#define FSTWKPC_BP_WKP_SLC_MASK_MASK             0x00000800
#define FSTWKPC_BP_PHMA_EN_SHIFT                 12
#define FSTWKPC_BP_PHMA_EN_MASK                  0x00001000
#define FSTWKPC_SRC_CFG            0x000c
#define FSTWKPC_SRC_CFG_SAMPLE_PERIOD_SHIFT      0
#define FSTWKPC_SRC_CFG_SAMPLE_PERIOD_MASK       0x000003ff
#define FSTWKPC_SRC_CFG_THRESHOLD_SLC_SHIFT      10
#define FSTWKPC_SRC_CFG_THRESHOLD_SLC_MASK       0x000ffc00
#define FSTWKPC_SRC_CFG_THRESHOLD_DDR_SHIFT      20
#define FSTWKPC_SRC_CFG_THRESHOLD_DDR_MASK       0x3ff00000
#define FSTWKPC_TRANS_CFG          0x0010
#define FSTWKPC_TRANS_CFG_READ_FLIT_SEL_SHIFT    0
#define FSTWKPC_TRANS_CFG_READ_FLIT_SEL_MASK     0x000001ff
#define FSTWKPC_TRANS_CFG_PREFETCHTGT_SHIFT      9
#define FSTWKPC_TRANS_CFG_PREFETCHTGT_MASK       0x00001e00
#define FSTWKPC_TRANS_CFG_TABLE_WALK_SHIFT       13
#define FSTWKPC_TRANS_CFG_TABLE_WALK_MASK        0x00002000
#define FSTWKPC_ADDR_CFG           0x0014
#define FSTWKPC_ADDR_CFG_TH_ADDR_SLC_SHIFT       0
#define FSTWKPC_ADDR_CFG_TH_ADDR_SLC_MASK        0x000003ff
#define FSTWKPC_ADDR_CFG_TH_ADDR_DDR_SHIFT       10
#define FSTWKPC_ADDR_CFG_TH_ADDR_DDR_MASK        0x000ffc00
#define FSTWKPC_PHMA_CFG           0x0018
#define FSTWKPC_PHMA_CFG_DDR_MODE_SEL_SHIFT      0
#define FSTWKPC_PHMA_CFG_DDR_MODE_SEL_MASK       0x00000001
#define FSTWKPC_PHMA_CFG_DDRCH_SEL_SHIFT         1
#define FSTWKPC_PHMA_CFG_DDRCH_SEL_MASK          0x00000006
#define FSTWKPC_PHMA_CFG_PHMA_SIZE_SHIFT         4
#define FSTWKPC_PHMA_CFG_PHMA_SIZE_MASK          0x00000ff0
#define FSTWKPC_PHMA_CFG_DRAM_SIZE_SHIFT         12
#define FSTWKPC_PHMA_CFG_DRAM_SIZE_MASK          0x0007f000
#define FSTWKPC_PHMA_CFG_SUBCH_SEL_SHIFT         19
#define FSTWKPC_PHMA_CFG_SUBCH_SEL_MASK          0x01f80000
#define FSTWKPC_ADDR_PHMA0         0x001c
#define FSTWKPC_ADDR_PHMA1         0x0020
#define FSTWKPC_ADDR_PHMA1_ADDR_PHMA_MASK1_SHIFT 0
#define FSTWKPC_ADDR_PHMA1_ADDR_PHMA_MASK1_MASK  0x0000000f
#define FSTWKPC_CNT_RD             0x0024
#define FSTWKPC_CNT_RD_CNT_DDR_SHIFT             0
#define FSTWKPC_CNT_RD_CNT_DDR_MASK              0x000003ff
#define FSTWKPC_CNT_RD_CNT_SLC_SHIFT             10
#define FSTWKPC_CNT_RD_CNT_SLC_MASK              0x000ffc00
#define FSTWKPC_CNT_RD_CNT_ALL_SHIFT             20
#define FSTWKPC_CNT_RD_CNT_ALL_MASK              0x3ff00000
#define FSTWKPC_CNT_WKP            0x0028
#define FSTWKPC_CNT_WKP_CNT_WAKEUP_SHIFT         0
#define FSTWKPC_CNT_WKP_CNT_WAKEUP_MASK          0x0000ffff
#define FSTWKPC_CNT_WKP_CNT_L3_SHIFT             16
#define FSTWKPC_CNT_WKP_CNT_L3_MASK              0x03ff0000
#define FSTWKPC_CNT_WKP_CNT_WAKEUP_SEL_SHIFT     26
#define FSTWKPC_CNT_WKP_CNT_WAKEUP_SEL_MASK      0x04000000
#define FSTWKPC_ADDR_RANK0         0x002c
#define FSTWKPC_ADDR_RANK1         0x0030
#define FSTWKPC_ADDR_RANK1_ADDR_RANK_MASK1_SHIFT 0
#define FSTWKPC_ADDR_RANK1_ADDR_RANK_MASK1_MASK  0x0000000f
#define FSTWKPC_SUBSC_HASH         0x0034
#define FSTWKPC_SUBSC_HASH_SUBCH_HASH_SEL_SHIFT  0
#define FSTWKPC_SUBSC_HASH_SUBCH_HASH_SEL_MASK   0x0000003f
#define FSTWKPC_SUBSC_HASH_SUBCH_HASH_EN_SHIFT   6
#define FSTWKPC_SUBSC_HASH_SUBCH_HASH_EN_MASK    0x00000040
#define FSTWKPC_SUBSC_HASH_DDR6_SHIFT            7
#define FSTWKPC_SUBSC_HASH_DDR6_MASK             0x00000080
#define FSTWKPC_SUBSC_HASH_CNT_WAKEUP_EN_SHIFT   8
#define FSTWKPC_SUBSC_HASH_CNT_WAKEUP_EN_MASK    0x00000100
#define FSTWKPC_DMC_CTL0           0x0038
#define FSTWKPC_DMC_CTL1           0x003c
#define FSTWKPC_DMC_CTL1_SUB_CHANNEL_MASK1_SHIFT 0
#define FSTWKPC_DMC_CTL1_SUB_CHANNEL_MASK1_MASK  0x0000000f
#define FSTWKPC_DMC_CTL1_SUB_CHANNEL_BYPASS_SHIFT 4
#define FSTWKPC_DMC_CTL1_SUB_CHANNEL_BYPASS_MASK  0x00000010

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} fstwkpc_version0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int level_width : 10;
        unsigned int reserved_0  : 22;
    } reg;
} fstwkpc_level_width_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_all          :  1;
        unsigned int datsrc_wkp_slc_mask :  1;
        unsigned int datsrc_wkp_ddr_mask :  1;
        unsigned int opcode_wkp_slc_mask :  1;
        unsigned int opcode_wkp_ddr_mask :  1;
        unsigned int addr_wkp_slc_mask   :  1;
        unsigned int addr_wkp_ddr_mask   :  1;
        unsigned int datsrc_pre_en       :  1;
        unsigned int opcode_pre_en       :  1;
        unsigned int addr_diff_pre_en    :  1;
        unsigned int wkp_ddr_mask        :  1;
        unsigned int wkp_slc_mask        :  1;
        unsigned int phma_en             :  1;
        unsigned int reserved_0          :  3;
        unsigned int _bm_                : 16;
    } reg;
} fstwkpc_bp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sample_period : 10;
        unsigned int threshold_slc : 10;
        unsigned int threshold_ddr : 10;
        unsigned int reserved_0    :  2;
    } reg;
} fstwkpc_src_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int read_flit_sel :  9;
        unsigned int prefetchtgt   :  4;
        unsigned int table_walk    :  1;
        unsigned int reserved_0    : 18;
    } reg;
} fstwkpc_trans_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int th_addr_slc : 10;
        unsigned int th_addr_ddr : 10;
        unsigned int reserved_0  : 12;
    } reg;
} fstwkpc_addr_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_mode_sel :  1;
        unsigned int ddrch_sel    :  2;
        unsigned int reserved_0   :  1;
        unsigned int phma_size    :  8;
        unsigned int dram_size    :  7;
        unsigned int subch_sel    :  6;
        unsigned int reserved_1   :  7;
    } reg;
} fstwkpc_phma_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_phma_mask0 : 32;
    } reg;
} fstwkpc_addr_phma0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_phma_mask1 :  4;
        unsigned int reserved_0      : 28;
    } reg;
} fstwkpc_addr_phma1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_ddr    : 10;
        unsigned int cnt_slc    : 10;
        unsigned int cnt_all    : 10;
        unsigned int reserved_0 :  2;
    } reg;
} fstwkpc_cnt_rd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_wakeup     : 16;
        unsigned int cnt_l3         : 10;
        unsigned int cnt_wakeup_sel :  1;
        unsigned int reserved_0     :  5;
    } reg;
} fstwkpc_cnt_wkp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_rank_mask0 : 32;
    } reg;
} fstwkpc_addr_rank0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int addr_rank_mask1 :  4;
        unsigned int reserved_0      : 28;
    } reg;
} fstwkpc_addr_rank1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subch_hash_sel :  6;
        unsigned int subch_hash_en  :  1;
        unsigned int ddr6           :  1;
        unsigned int cnt_wakeup_en  :  1;
        unsigned int reserved_0     :  7;
        unsigned int _bm_           : 16;
    } reg;
} fstwkpc_subsc_hash_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sub_channel_mask0 : 32;
    } reg;
} fstwkpc_dmc_ctl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sub_channel_mask1  :  4;
        unsigned int sub_channel_bypass :  1;
        unsigned int reserved_0         : 11;
        unsigned int _bm_               : 16;
    } reg;
} fstwkpc_dmc_ctl1_t;

#endif
