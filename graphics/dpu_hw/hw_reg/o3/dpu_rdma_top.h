/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_rdma_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:26:56
 * author/date  : 2024.6.20/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_RDMA_TOP_REGIF_H__
#define __DPU_RDMA_TOP_REGIF_H__

#define DPU_RDMA_TOP_REG_DEFAULT_NS                       0x0000
#define DPU_RDMA_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                        0 /* reg_default_ns, W1P, 1 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG                         0x0040
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB0_RR_MODE_SHIFT                            0
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB0_RR_MODE_MASK                             0x00000001 /* arb0_rr_mode, RW, 1 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB1_RR_MODE_SHIFT                            1
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB1_RR_MODE_MASK                             0x00000002 /* arb1_rr_mode, RW, 1 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB2_RR_MODE_SHIFT                            2
#define DPU_RDMA_TOP_ARB_CTRL_CFG_ARB2_RR_MODE_MASK                             0x00000004 /* arb2_rr_mode, RW, 1 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG_IMAGE_RR_RATIO_SHIFT                          8
#define DPU_RDMA_TOP_ARB_CTRL_CFG_IMAGE_RR_RATIO_MASK                           0x0000ff00 /* image_rr_ratio, RW, 8 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG_PIXEL_NUM_TH_SHIFT                            16
#define DPU_RDMA_TOP_ARB_CTRL_CFG_PIXEL_NUM_TH_MASK                             0x003f0000 /* pixel_num_th, RW, 6 bit */
#define DPU_RDMA_TOP_ARB_CTRL_CFG_CMDLIST_ENABLE_SHIFT                          22
#define DPU_RDMA_TOP_ARB_CTRL_CFG_CMDLIST_ENABLE_MASK                           0x00400000 /* cmdlist_enable, RW, 1 bit */
#define DPU_RDMA_TOP_ARB0_DMAC_CFG                        0x0044
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_ID_TRANS_SHIFT                         0
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_ID_TRANS_MASK                          0x00000001 /* dmac0_id_trans, RW, 1 bit */
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_BURST_LEN_SHIFT                        1
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_BURST_LEN_MASK                         0x0000000e /* dmac0_burst_len, RW, 3 bit */
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_OSD_NUM_SHIFT                          8
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_OSD_NUM_MASK                           0x0000ff00 /* dmac0_osd_num, RW, 8 bit */
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_WR_OSD_NUM_SHIFT                       16
#define DPU_RDMA_TOP_ARB0_DMAC_CFG_DMAC0_WR_OSD_NUM_MASK                        0x00ff0000 /* dmac0_wr_osd_num, RW, 8 bit */
#define DPU_RDMA_TOP_ARB1_DMAC_CFG                        0x0048
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_ID_TRANS_SHIFT                         0
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_ID_TRANS_MASK                          0x00000001 /* dmac1_id_trans, RW, 1 bit */
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_BURST_LEN_SHIFT                        1
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_BURST_LEN_MASK                         0x0000000e /* dmac1_burst_len, RW, 3 bit */
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_OSD_NUM_SHIFT                          8
#define DPU_RDMA_TOP_ARB1_DMAC_CFG_DMAC1_OSD_NUM_MASK                           0x0000ff00 /* dmac1_osd_num, RW, 8 bit */
#define DPU_RDMA_TOP_ARB2_DMAC_CFG                        0x004c
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_ID_TRANS_SHIFT                         0
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_ID_TRANS_MASK                          0x00000001 /* dmac2_id_trans, RW, 1 bit */
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_BURST_LEN_SHIFT                        1
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_BURST_LEN_MASK                         0x0000000e /* dmac2_burst_len, RW, 3 bit */
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_OSD_NUM_SHIFT                          8
#define DPU_RDMA_TOP_ARB2_DMAC_CFG_DMAC2_OSD_NUM_MASK                           0x0000ff00 /* dmac2_osd_num, RW, 8 bit */
#define DPU_RDMA_TOP_ARB_DMAC_TIMELIMIT                   0x0050
#define DPU_RDMA_TOP_ARB_DMAC_TIMELIMIT_RDMA_TIMEOUT_LIMIT_SHIFT                0
#define DPU_RDMA_TOP_ARB_DMAC_TIMELIMIT_RDMA_TIMEOUT_LIMIT_MASK                 0x0000ffff /* rdma_timeout_limit, RW, 16 bit */
#define DPU_RDMA_TOP_ARB_DMAC_TIMELIMIT_WDMA_TIMEOUT_LIMIT_SHIFT                16
#define DPU_RDMA_TOP_ARB_DMAC_TIMELIMIT_WDMA_TIMEOUT_LIMIT_MASK                 0xffff0000 /* wdma_timeout_limit, RW, 16 bit */
#define DPU_RDMA_TOP_ARB0_QOS_MODE                        0x0054
#define DPU_RDMA_TOP_ARB0_QOS_MODE_DMAC0_QOS_MODE_SHIFT                         0
#define DPU_RDMA_TOP_ARB0_QOS_MODE_DMAC0_QOS_MODE_MASK                          0x00000001 /* dmac0_qos_mode, RW, 1 bit */
#define DPU_RDMA_TOP_ARB1_QOS_MODE                        0x0058
#define DPU_RDMA_TOP_ARB1_QOS_MODE_DMAC1_QOS_MODE_SHIFT                         0
#define DPU_RDMA_TOP_ARB1_QOS_MODE_DMAC1_QOS_MODE_MASK                          0x00000001 /* dmac1_qos_mode, RW, 1 bit */
#define DPU_RDMA_TOP_ARB2_QOS_MODE                        0x005c
#define DPU_RDMA_TOP_ARB2_QOS_MODE_DMAC2_QOS_MODE_SHIFT                         0
#define DPU_RDMA_TOP_ARB2_QOS_MODE_DMAC2_QOS_MODE_MASK                          0x00000001 /* dmac2_qos_mode, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW                0x00f0
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_CMDLIST_RDMA_TIMEOUT_RAW_SHIFT       0 /* cmdlist_rdma_timeout_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_CMDLIST_RDMA_RESP_ERR_RAW_SHIFT      1 /* cmdlist_rdma_resp_err_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_WDMA_TIMEOUT_RAW_SHIFT            2 /* wb_wdma_timeout_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_WDMA_RESP_ERR_RAW_SHIFT           3 /* wb_wdma_resp_err_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_MMU_TLB_MISS_RAW_SHIFT            4 /* wb_mmu_tlb_miss_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_MMU_TBU_SIZE_ERR_RAW_SHIFT        5 /* wb_mmu_tbu_size_err_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_MMU_RDMA_TIMEOUT_RAW_SHIFT        6 /* wb_mmu_rdma_timeout_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_MMU_RDMA_RESP_ERR_RAW_SHIFT       7 /* wb_mmu_rdma_resp_err_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_RAW_WB_MMU_VA_MISMATCH_RAW_SHIFT         8 /* wb_mmu_va_mismatch_raw, W1C, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE              0x00f4
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_CMDLIST_RDMA_TIMEOUT_RAW_SHIFT     0 /* cmdlist_rdma_timeout_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_CMDLIST_RDMA_RESP_ERR_RAW_SHIFT    1 /* cmdlist_rdma_resp_err_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_WDMA_TIMEOUT_RAW_SHIFT          2 /* wb_wdma_timeout_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_WDMA_RESP_ERR_RAW_SHIFT         3 /* wb_wdma_resp_err_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_MMU_TLB_MISS_RAW_SHIFT          4 /* wb_mmu_tlb_miss_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_MMU_TBU_SIZE_ERR_RAW_SHIFT      5 /* wb_mmu_tbu_size_err_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_MMU_RDMA_TIMEOUT_RAW_SHIFT      6 /* wb_mmu_rdma_timeout_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_MMU_RDMA_RESP_ERR_RAW_SHIFT     7 /* wb_mmu_rdma_resp_err_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_FORCE_WB_MMU_VA_MISMATCH_RAW_SHIFT       8 /* wb_mmu_va_mismatch_raw, W1S, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK               0x00f8
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_CMDLIST_RDMA_TIMEOUT_MASK_SHIFT     0
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_CMDLIST_RDMA_TIMEOUT_MASK_MASK      0x00000001 /* cmdlist_rdma_timeout_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_CMDLIST_RDMA_RESP_ERR_MASK_SHIFT    1
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_CMDLIST_RDMA_RESP_ERR_MASK_MASK     0x00000002 /* cmdlist_rdma_resp_err_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_WDMA_TIMEOUT_MASK_SHIFT          2
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_WDMA_TIMEOUT_MASK_MASK           0x00000004 /* wb_wdma_timeout_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_WDMA_RESP_ERR_MASK_SHIFT         3
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_WDMA_RESP_ERR_MASK_MASK          0x00000008 /* wb_wdma_resp_err_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_TLB_MISS_MASK_SHIFT          4
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_TLB_MISS_MASK_MASK           0x00000010 /* wb_mmu_tlb_miss_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_TBU_SIZE_ERR_MASK_SHIFT      5
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_TBU_SIZE_ERR_MASK_MASK       0x00000020 /* wb_mmu_tbu_size_err_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_RDMA_TIMEOUT_MASK_SHIFT      6
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_RDMA_TIMEOUT_MASK_MASK       0x00000040 /* wb_mmu_rdma_timeout_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_RDMA_RESP_ERR_MASK_SHIFT     7
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_RDMA_RESP_ERR_MASK_MASK      0x00000080 /* wb_mmu_rdma_resp_err_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_VA_MISMATCH_MASK_SHIFT       8
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_MASK_WB_MMU_VA_MISMATCH_MASK_MASK        0x00000100 /* wb_mmu_va_mismatch_mask, RW, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS             0x00fc
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_CMDLIST_RDMA_TIMEOUT_STATUS_SHIFT 0
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_CMDLIST_RDMA_TIMEOUT_STATUS_MASK  0x00000001 /* cmdlist_rdma_timeout_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_CMDLIST_RDMA_RESP_ERR_STATUS_SHIFT 1
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_CMDLIST_RDMA_RESP_ERR_STATUS_MASK  0x00000002 /* cmdlist_rdma_resp_err_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_WDMA_TIMEOUT_STATUS_SHIFT      2
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_WDMA_TIMEOUT_STATUS_MASK       0x00000004 /* wb_wdma_timeout_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_WDMA_RESP_ERR_STATUS_SHIFT     3
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_WDMA_RESP_ERR_STATUS_MASK      0x00000008 /* wb_wdma_resp_err_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_TLB_MISS_STATUS_SHIFT      4
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_TLB_MISS_STATUS_MASK       0x00000010 /* wb_mmu_tlb_miss_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_TBU_SIZE_ERR_STATUS_SHIFT  5
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_TBU_SIZE_ERR_STATUS_MASK   0x00000020 /* wb_mmu_tbu_size_err_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_RDMA_TIMEOUT_STATUS_SHIFT  6
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_RDMA_TIMEOUT_STATUS_MASK   0x00000040 /* wb_mmu_rdma_timeout_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_RDMA_RESP_ERR_STATUS_SHIFT 7
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_RDMA_RESP_ERR_STATUS_MASK  0x00000080 /* wb_mmu_rdma_resp_err_status, RO, 1 bit */
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_VA_MISMATCH_STATUS_SHIFT   8
#define DPU_RDMA_TOP_TOP_DEBUG_INT_INT_STATUS_WB_MMU_VA_MISMATCH_STATUS_MASK    0x00000100 /* wb_mmu_va_mismatch_status, RO, 1 bit */
#define DPU_RDMA_TOP_ARB0_DBG_INFO                        0x0100
#define DPU_RDMA_TOP_ARB1_DBG_INFO                        0x0104
#define DPU_RDMA_TOP_ARB2_DBG_INFO                        0x0108



/**
  * @union       dpu_rdma_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_top_reg_default_ns_t;
/**
  * @union       dpu_rdma_top_arb_ctrl_cfg_t
  * @address     0x0040
  * @brief       arb ctrl cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_rr_mode   :  1; /* RW, reset: 0x0, 1：round-robin mode for arbiter0\n0:  hardware auro-arbitration. */
        unsigned int arb1_rr_mode   :  1; /* RW, reset: 0x0, 1：round-robin mode for arbiter1\n0:  hardware auro-arbitration. */
        unsigned int arb2_rr_mode   :  1; /* RW, reset: 0x0, 1：round-robin mode for arbiter2\n0:  hardware auro-arbitration. */
        unsigned int reserved_0     :  5; /* NA, Reserved */
        unsigned int image_rr_ratio :  8; /* RW, reset: 0x40, the round-robin ratio between cmdlist and rdma pixel layer, only used for veu */
        unsigned int pixel_num_th   :  6; /* RW, reset: 0x10, the threshold buffer level for cmdlist and rdma pixel layer arbiter. Only used for veu */
        unsigned int cmdlist_enable :  1; /* RW, reset: 0x0, 1:使能cmdlist和img_layer之间加权仲裁；\n0：cmdlist和img_layer之间为round-robin仲裁 or 固定优先级仲裁；\n仅在veu中使用,其余partion固定配置为0 */
        unsigned int reserved_1     :  9; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb_ctrl_cfg_t;
/**
  * @union       dpu_rdma_top_arb0_dmac_cfg_t
  * @address     0x0044
  * @brief       arb0_dmac_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac0_id_trans   :  1; /* RW, reset: 0x1, 1: axi id transfer from rdma master(layer_id+osd_id);\n0: axi id generate by dmac; */
        unsigned int dmac0_burst_len  :  3; /* RW, reset: 0x0, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0       :  4; /* NA, Reserved */
        unsigned int dmac0_osd_num    :  8; /* RW, reset: 0x00, dmac read outstanding num\n0: there is no read outstanding limitation on dmac\n1-255: max restrictions of  dmac read outstanding */
        unsigned int dmac0_wr_osd_num :  8; /* RW, reset: 0x00, dmac write outstanding num\n0: there is no read outstanding limitation on dmac\n1-255: max restrictions of  dmac read outstanding \nonly used in veu */
        unsigned int reserved_1       :  8; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb0_dmac_cfg_t;
/**
  * @union       dpu_rdma_top_arb1_dmac_cfg_t
  * @address     0x0048
  * @brief       arb1_dmac_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac1_id_trans  :  1; /* RW, reset: 0x1, 1: axi id transfer from rdma master(layer_id+osd_id);\n0: axi id generate by dmac; */
        unsigned int dmac1_burst_len :  3; /* RW, reset: 0x0, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0      :  4; /* NA, Reserved */
        unsigned int dmac1_osd_num   :  8; /* RW, reset: 0x00, dmac read outstanding num\n0: there is no read outstanding limitation on dmac\n1-255: max restrictions of  dmac read outstanding */
        unsigned int reserved_1      : 16; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb1_dmac_cfg_t;
/**
  * @union       dpu_rdma_top_arb2_dmac_cfg_t
  * @address     0x004c
  * @brief       arb2_dmac_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac2_id_trans  :  1; /* RW, reset: 0x1, 1: axi id transfer from rdma master(layer_id+osd_id);\n0: axi id generate by dmac; */
        unsigned int dmac2_burst_len :  3; /* RW, reset: 0x0, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0      :  4; /* NA, Reserved */
        unsigned int dmac2_osd_num   :  8; /* RW, reset: 0x00, dmac read outstanding num\n0: there is no read outstanding limitation on dmac\n1-255: max restrictions of  dmac read outstanding */
        unsigned int reserved_1      : 16; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb2_dmac_cfg_t;
/**
  * @union       dpu_rdma_top_arb_dmac_timelimit_t
  * @address     0x0050
  * @brief       arb timelimit cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_timeout_limit : 16; /* RW, reset: 0xffff, rdma timeout threshold\n不可配置为0，否则会一直触发超时中断 */
        unsigned int wdma_timeout_limit : 16; /* RW, reset: 0xffff, wdma timeout threshold，only veu used.\n不可配置为0，否则会一直触发超时中断 */
    } reg;
} dpu_rdma_top_arb_dmac_timelimit_t;
/**
  * @union       dpu_rdma_top_arb0_qos_mode_t
  * @address     0x0054
  * @brief       arb0 qos mode sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac0_qos_mode :  1; /* RW, reset: 0x1, 0: dmac arbitration by first-in first-out;\n1: dmac arbitration by qos; */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb0_qos_mode_t;
/**
  * @union       dpu_rdma_top_arb1_qos_mode_t
  * @address     0x0058
  * @brief       arb1 qos mode sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac1_qos_mode :  1; /* RW, reset: 0x1, 0: dmac arbitration by first-in first-out;\n1: dmac arbitration by qos; */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb1_qos_mode_t;
/**
  * @union       dpu_rdma_top_arb2_qos_mode_t
  * @address     0x005c
  * @brief       arb2 qos mode sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac2_qos_mode :  1; /* RW, reset: 0x1, 0: dmac arbitration by first-in first-out;\n1: dmac arbitration by qos; */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_top_arb2_qos_mode_t;
/**
  * @union       dpu_rdma_top_top_debug_int_int_raw_t
  * @address     0x00f0
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:top_dbg_int_raw,W1C，复位值为0 0xf4:top_dbg_int_force,W1P，复位值为0 0xf8:top_dbg_int_mask,RW，复位值为1 0xfc:top_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma_timeout_raw  :  1; /* W1C, reset: 0x0, veu arb cmdlist通路返回读axi总线超时 raw, default 0 */
        unsigned int cmdlist_rdma_resp_err_raw :  1; /* W1C, reset: 0x0, veu arb cmdlist通路返回读axi总线resp err raw, default 0 */
        unsigned int wb_wdma_timeout_raw       :  1; /* W1C, reset: 0x0, veu arb写axi总线超时 raw, default 0 */
        unsigned int wb_wdma_resp_err_raw      :  1; /* W1C, reset: 0x0, veu arb返回写axi总线resp err raw, default 0 */
        unsigned int wb_mmu_tlb_miss_raw       :  1; /* W1C, reset: 0x0, veu wb mmu tlb miss raw, default 0 */
        unsigned int wb_mmu_tbu_size_err_raw   :  1; /* W1C, reset: 0x0, veu wb mmu tbu size err raw, default 0 */
        unsigned int wb_mmu_rdma_timeout_raw   :  1; /* W1C, reset: 0x0, veu wb mmu预取tlb总线超时中断 raw, default 0 */
        unsigned int wb_mmu_rdma_resp_err_raw  :  1; /* W1C, reset: 0x0, veu wb mmu预取tlb返回axi总线resp err raw, default 0 */
        unsigned int wb_mmu_va_mismatch_raw    :  1; /* W1C, reset: 0x0, veu_wb mmu返回va_mismatch_irq raw, default 0 */
        unsigned int reserved_0                : 23; /* NA, reserved */
    } reg;
} dpu_rdma_top_top_debug_int_int_raw_t;
/**
  * @union       dpu_rdma_top_top_debug_int_int_force_t
  * @address     0x00f4
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:top_dbg_int_raw,W1C，复位值为0 0xf4:top_dbg_int_force,W1P，复位值为0 0xf8:top_dbg_int_mask,RW，复位值为1 0xfc:top_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma_timeout_raw  :  1; /* W1S, reset: 0x0, veu arb cmdlist通路返回读axi总线超时 force, write 1 set, debug use */
        unsigned int cmdlist_rdma_resp_err_raw :  1; /* W1S, reset: 0x0, veu arb cmdlist通路返回读axi总线resp err force, write 1 set, debug use */
        unsigned int wb_wdma_timeout_raw       :  1; /* W1S, reset: 0x0, veu arb写axi总线超时 force, write 1 set, debug use */
        unsigned int wb_wdma_resp_err_raw      :  1; /* W1S, reset: 0x0, veu arb返回写axi总线resp err force, write 1 set, debug use */
        unsigned int wb_mmu_tlb_miss_raw       :  1; /* W1S, reset: 0x0, veu wb mmu tlb miss force, write 1 set, debug use */
        unsigned int wb_mmu_tbu_size_err_raw   :  1; /* W1S, reset: 0x0, veu wb mmu tbu size err force, write 1 set, debug use */
        unsigned int wb_mmu_rdma_timeout_raw   :  1; /* W1S, reset: 0x0, veu wb mmu预取tlb总线超时中断 force, write 1 set, debug use */
        unsigned int wb_mmu_rdma_resp_err_raw  :  1; /* W1S, reset: 0x0, veu wb mmu预取tlb返回axi总线resp err force, write 1 set, debug use */
        unsigned int wb_mmu_va_mismatch_raw    :  1; /* W1S, reset: 0x0, veu_wb mmu返回va_mismatch_irq force, write 1 set, debug use */
        unsigned int reserved_0                : 23; /* NA, reserved */
    } reg;
} dpu_rdma_top_top_debug_int_int_force_t;
/**
  * @union       dpu_rdma_top_top_debug_int_int_mask_t
  * @address     0x00f8
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:top_dbg_int_raw,W1C，复位值为0 0xf4:top_dbg_int_force,W1P，复位值为0 0xf8:top_dbg_int_mask,RW，复位值为1 0xfc:top_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma_timeout_mask  :  1; /* RW, reset: 0x1, veu arb cmdlist通路返回读axi总线超时 mask, default 1, int off */
        unsigned int cmdlist_rdma_resp_err_mask :  1; /* RW, reset: 0x1, veu arb cmdlist通路返回读axi总线resp err mask, default 1, int off */
        unsigned int wb_wdma_timeout_mask       :  1; /* RW, reset: 0x1, veu arb写axi总线超时 mask, default 1, int off */
        unsigned int wb_wdma_resp_err_mask      :  1; /* RW, reset: 0x1, veu arb返回写axi总线resp err mask, default 1, int off */
        unsigned int wb_mmu_tlb_miss_mask       :  1; /* RW, reset: 0x1, veu wb mmu tlb miss mask, default 1, int off */
        unsigned int wb_mmu_tbu_size_err_mask   :  1; /* RW, reset: 0x1, veu wb mmu tbu size err mask, default 1, int off */
        unsigned int wb_mmu_rdma_timeout_mask   :  1; /* RW, reset: 0x1, veu wb mmu预取tlb总线超时中断 mask, default 1, int off */
        unsigned int wb_mmu_rdma_resp_err_mask  :  1; /* RW, reset: 0x1, veu wb mmu预取tlb返回axi总线resp err mask, default 1, int off */
        unsigned int wb_mmu_va_mismatch_mask    :  1; /* RW, reset: 0x1, veu_wb mmu返回va_mismatch_irq mask, default 1, int off */
        unsigned int reserved_0                 : 23; /* NA, reserved */
    } reg;
} dpu_rdma_top_top_debug_int_int_mask_t;
/**
  * @union       dpu_rdma_top_top_debug_int_int_status_t
  * @address     0x00fc
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:top_dbg_int_raw,W1C，复位值为0 0xf4:top_dbg_int_force,W1P，复位值为0 0xf8:top_dbg_int_mask,RW，复位值为1 0xfc:top_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma_timeout_status  :  1; /* RO, reset: 0x0, veu arb cmdlist通路返回读axi总线超时 stauts default 0 */
        unsigned int cmdlist_rdma_resp_err_status :  1; /* RO, reset: 0x0, veu arb cmdlist通路返回读axi总线resp err stauts default 0 */
        unsigned int wb_wdma_timeout_status       :  1; /* RO, reset: 0x0, veu arb写axi总线超时 stauts default 0 */
        unsigned int wb_wdma_resp_err_status      :  1; /* RO, reset: 0x0, veu arb返回写axi总线resp err stauts default 0 */
        unsigned int wb_mmu_tlb_miss_status       :  1; /* RO, reset: 0x0, veu wb mmu tlb miss stauts default 0 */
        unsigned int wb_mmu_tbu_size_err_status   :  1; /* RO, reset: 0x0, veu wb mmu tbu size err stauts default 0 */
        unsigned int wb_mmu_rdma_timeout_status   :  1; /* RO, reset: 0x0, veu wb mmu预取tlb总线超时中断 stauts default 0 */
        unsigned int wb_mmu_rdma_resp_err_status  :  1; /* RO, reset: 0x0, veu wb mmu预取tlb返回axi总线resp err stauts default 0 */
        unsigned int wb_mmu_va_mismatch_status    :  1; /* RO, reset: 0x0, veu_wb mmu返回va_mismatch_irq stauts default 0 */
        unsigned int reserved_0                   : 23; /* NA, reserved */
    } reg;
} dpu_rdma_top_top_debug_int_int_status_t;
/**
  * @union       dpu_rdma_top_arb0_dbg_info_t
  * @address     0x0100
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_dbg_info : 32; /* RO, reset: 0x00000000, bit7:0 axi0 read outstanding counter\nbit15:8 axi0 write outstanding counter\nbit16 axi0 wid fifo empty status (1: empty)\nbit17 axi0 wdata fifo empty status (1:empty)\nbit31:18 rsvd */
    } reg;
} dpu_rdma_top_arb0_dbg_info_t;
/**
  * @union       dpu_rdma_top_arb1_dbg_info_t
  * @address     0x0104
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_dbg_info : 32; /* RO, reset: 0x00000000, bit7:0 axi1 read outstanding counter\nbit15:8 axi1 write outstanding counter\nbit16 axi1 wid fifo empty status (1: empty)\nbit17 axi1 wdata fifo empty status (1:empty)\nbit31:18 rsvd */
    } reg;
} dpu_rdma_top_arb1_dbg_info_t;
/**
  * @union       dpu_rdma_top_arb2_dbg_info_t
  * @address     0x0108
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb2_dbg_info : 32; /* RO, reset: 0x00000000, bit7:0 axi2 read outstanding counter\nbit15:8 axi2 write outstanding counter\nbit16 axi2 wid fifo empty status (1: empty)\nbit17 axi2 wdata fifo empty status (1:empty)\nbit31:18 rsvd */
    } reg;
} dpu_rdma_top_arb2_dbg_info_t;

//blow is sw define types
struct dpu_hw_rdma_top_arb_cfg {
  dpu_rdma_top_arb_ctrl_cfg_t arb_ctl_cfg;
  dpu_rdma_top_arb0_dmac_cfg_t arb0_dmac_cfg;
  dpu_rdma_top_arb1_dmac_cfg_t arb1_dmac_cfg;
  dpu_rdma_top_arb2_dmac_cfg_t arb2_dmac_cfg;
  dpu_rdma_top_arb_dmac_timelimit_t arb_dmac_timelimit;
  dpu_rdma_top_arb0_qos_mode_t arb0_qos_mode;
  dpu_rdma_top_arb1_qos_mode_t arb1_qos_mode;
  dpu_rdma_top_arb2_qos_mode_t arb2_qos_mode;
};

struct dpu_hw_rdma_top_interrupt {
  dpu_rdma_top_top_debug_int_int_raw_t int_raw;
  dpu_rdma_top_top_debug_int_int_force_t int_force;
  dpu_rdma_top_top_debug_int_int_mask_t int_mask;
  dpu_rdma_top_top_debug_int_int_status_t int_status;
};

struct dpu_hw_rdma_top_debug {
  dpu_rdma_top_arb0_dbg_info_t arb0_dbg;
  dpu_rdma_top_arb1_dbg_info_t arb1_dbg;
  dpu_rdma_top_arb2_dbg_info_t arb2_dbg;
};

struct dpu_hw_rdma_top_config {
  dpu_rdma_top_reg_default_ns_t def_ns;

  struct dpu_hw_rdma_top_arb_cfg arb_cfg;
  struct dpu_hw_rdma_top_interrupt interrupt;
  struct dpu_hw_rdma_top_debug debug;
};
#endif /* __DPU_RDMA_TOP_REGIF_H__ */
