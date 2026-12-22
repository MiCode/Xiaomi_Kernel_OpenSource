/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for MIPI_DMA_regbk_apb_slave
 *
 */

#ifndef __MIPI_DMA_REGBK_APB_SLAVE_REGIF_H__
#define __MIPI_DMA_REGBK_APB_SLAVE_REGIF_H__

#define MIPI_DMA_REGBK_APB_SLAVE_VERSION                                      0x0000
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK                                  0x0004
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_FRM_DONE_MASK_SHIFT           0
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_FRM_DONE_MASK_MASK            0x00000001
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_DATA_FIFO_ERR_MASK_SHIFT      1
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_DATA_FIFO_ERR_MASK_MASK       0x00000002
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_CMD_FIFO_ERR_MASK_SHIFT       2
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_CMD_FIFO_ERR_MASK_MASK        0x00000004
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_AXI_ERR_MASK_SHIFT            3
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_AXI_ERR_MASK_MASK             0x00000008
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_AFIFO_WR_ERR_MASK_SHIFT       4
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_MASK_WDMA_AFIFO_WR_ERR_MASK_MASK        0x00000010
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR                                   0x0008
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR_WDMA_FRM_DONE_CLR_SHIFT             0
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR_WDMA_DATA_FIFO_ERR_CLR_SHIFT        1
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR_WDMA_CMD_FIFO_ERR_CLR_SHIFT         2
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR_WDMA_AXI_ERR_CLR_SHIFT              3
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_CLR_WDMA_AFIFO_WR_ERR_CLR_SHIFT         4
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS                                   0x000c
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_FRM_DONE_STS_SHIFT             0
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_FRM_DONE_STS_MASK              0x00000001
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_DATA_FIFO_ERR_STS_SHIFT        1
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_DATA_FIFO_ERR_STS_MASK         0x00000002
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_CMD_FIFO_ERR_STS_SHIFT         2
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_CMD_FIFO_ERR_STS_MASK          0x00000004
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_AXI_ERR_STS_SHIFT              3
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_AXI_ERR_STS_MASK               0x00000008
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_AFIFO_WR_ERR_STS_SHIFT         4
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_STS_WDMA_AFIFO_WR_ERR_STS_MASK          0x00000010
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW                                   0x0010
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_FRM_DONE_RAW_SHIFT             0
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_FRM_DONE_RAW_MASK              0x00000001
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_DATA_FIFO_ERR_RAW_SHIFT        1
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_DATA_FIFO_ERR_RAW_MASK         0x00000002
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_CMD_FIFO_ERR_RAW_SHIFT         2
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_CMD_FIFO_ERR_RAW_MASK          0x00000004
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_AXI_ERR_RAW_SHIFT              3
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_AXI_ERR_RAW_MASK               0x00000008
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_AFIFO_WR_ERR_RAW_SHIFT         4
#define MIPI_DMA_REGBK_APB_SLAVE_HW_INT_RAW_WDMA_AFIFO_WR_ERR_RAW_MASK          0x00000010
#define MIPI_DMA_REGBK_APB_SLAVE_DMA_CTRL                                     0x0014
#define MIPI_DMA_REGBK_APB_SLAVE_DMA_CTRL_WDMA_VLD_VC_SHIFT                     0
#define MIPI_DMA_REGBK_APB_SLAVE_DMA_CTRL_WDMA_VLD_VC_MASK                      0x0000003f
#define MIPI_DMA_REGBK_APB_SLAVE_DMA_CTRL_AXI_WR_MAX_OSTD_SHIFT                 6
#define MIPI_DMA_REGBK_APB_SLAVE_DMA_CTRL_AXI_WR_MAX_OSTD_MASK                  0x00000fc0
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_PL_BASEADDR_L                           0x0018
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_PL_BASEADDR_H                           0x001c
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_PL_BASEADDR_H_WDMA_FRM_PL_BASEADDR_H_SHIFT 0
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_PL_BASEADDR_H_WDMA_FRM_PL_BASEADDR_H_MASK  0x000000ff
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_HD_BASEADDR_L                           0x0020
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_HD_BASEADDR_H                           0x0024
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_HD_BASEADDR_H_WDMA_FRM_HD_BASEADDR_H_SHIFT 0
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_HD_BASEADDR_H_WDMA_FRM_HD_BASEADDR_H_MASK  0x000000ff
#define MIPI_DMA_REGBK_APB_SLAVE_LINE_OFFSET                                  0x0028
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG                                   0x0030
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWPROT_SHIFT                        0
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWPROT_MASK                         0x00000007
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWCACHE_SHIFT                       3
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWCACHE_MASK                        0x00000078
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWLOCK_SHIFT                        7
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWLOCK_MASK                         0x00000080
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWQOS_SHIFT                         10
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWQOS_MASK                          0x00003c00
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWREQION_SHIFT                      14
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_AWREQION_MASK                       0x0003c000
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_PARTID_SHIFT                        18
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_WR_CFG_PARTID_MASK                         0x003c0000
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG                                   0x0034
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARPROT_SHIFT                        0
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARPROT_MASK                         0x00000007
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARCACHE_SHIFT                       3
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARCACHE_MASK                        0x00000078
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARLOCK_SHIFT                        7
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARLOCK_MASK                         0x00000080
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARQOS_SHIFT                         10
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARQOS_MASK                          0x00003c00
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARREQION_SHIFT                      14
#define MIPI_DMA_REGBK_APB_SLAVE_AXI_RD_CFG_ARREQION_MASK                       0x0003c000
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL                                     0x0038
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL_WDMA_LINE_CNT_CLR_SHIFT               0
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL_WDMA_RG_CNT_CLR_SHIFT                 1
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL_WDMA_FRM_CNT_CLR_SHIFT                2
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL_WDMA_FIR_VC_SHIFT                     6
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_CTRL_WDMA_FIR_VC_MASK                      0x000007c0
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS0                                     0x003c
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS2                                     0x0044
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS3                                     0x0048
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS4                                     0x004c
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS5                                     0x0050
#define MIPI_DMA_REGBK_APB_SLAVE_DBG_STS6                                     0x0054
#define MIPI_DMA_REGBK_APB_SLAVE_STRIDE_SEL                                   0x0058
#define MIPI_DMA_REGBK_APB_SLAVE_STRIDE_SEL_LEN_SEL_SHIFT                       0
#define MIPI_DMA_REGBK_APB_SLAVE_STRIDE_SEL_LEN_SEL_MASK                        0x00000003
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE                              0x0060
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE_WDMA_FRM_DONE_FORCE_SHIFT      0
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE_WDMA_DATA_FIFO_ERR_FORCE_SHIFT 1
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE_WDMA_CMD_FIFO_ERR_FORCE_SHIFT  2
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE_WDMA_AXI_ERR_FORCE_SHIFT       3
#define MIPI_DMA_REGBK_APB_SLAVE_WDMA_INTR_FORCE_WDMA_AFIFO_WR_ERR_FORCE_SHIFT  4
#define MIPI_DMA_REGBK_APB_SLAVE_SHADOW_BYPASS                                0x0064
#define MIPI_DMA_REGBK_APB_SLAVE_SHADOW_BYPASS_SHADOW_BYPASS_SHIFT              0
#define MIPI_DMA_REGBK_APB_SLAVE_SHADOW_BYPASS_DELAY                          0x0068
#define MIPI_DMA_REGBK_APB_SLAVE_SHADOW_BYPASS_DELAY_SHADOW_BYPASS_DELAY_SHIFT  0
#define MIPI_DMA_REGBK_APB_SLAVE_PL_AXI_ADDR_SHADOW_L                         0x006c
#define MIPI_DMA_REGBK_APB_SLAVE_PL_AXI_ADDR_SHADOW_H                         0x0070
#define MIPI_DMA_REGBK_APB_SLAVE_HD_AXI_ADDR_SHADOW_L                         0x0074
#define MIPI_DMA_REGBK_APB_SLAVE_HD_AXI_ADDR_SHADOW_H                         0x0078
#define MIPI_DMA_REGBK_APB_SLAVE_PL_AXI_ADDR_REG_L                            0x007c
#define MIPI_DMA_REGBK_APB_SLAVE_PL_AXI_ADDR_REG_H                            0x0080
#define MIPI_DMA_REGBK_APB_SLAVE_HD_AXI_ADDR_REG_L                            0x0084
#define MIPI_DMA_REGBK_APB_SLAVE_HD_AXI_ADDR_REG_H                            0x0088
#define MIPI_DMA_REGBK_APB_SLAVE_VERSION1                                     0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} mipi_dma_regbk_apb_slave_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_done_mask      :  1;
        unsigned int wdma_data_fifo_err_mask :  1;
        unsigned int wdma_cmd_fifo_err_mask  :  1;
        unsigned int wdma_axi_err_mask       :  1;
        unsigned int wdma_afifo_wr_err_mask  :  1;
        unsigned int reserved_0              : 27;
    } reg;
} mipi_dma_regbk_apb_slave_hw_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_done_clr      :  1;
        unsigned int wdma_data_fifo_err_clr :  1;
        unsigned int wdma_cmd_fifo_err_clr  :  1;
        unsigned int wdma_axi_err_clr       :  1;
        unsigned int wdma_afifo_wr_err_clr  :  1;
        unsigned int reserved_0             : 27;
    } reg;
} mipi_dma_regbk_apb_slave_hw_int_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_done_sts      :  1;
        unsigned int wdma_data_fifo_err_sts :  1;
        unsigned int wdma_cmd_fifo_err_sts  :  1;
        unsigned int wdma_axi_err_sts       :  1;
        unsigned int wdma_afifo_wr_err_sts  :  1;
        unsigned int reserved_0             : 27;
    } reg;
} mipi_dma_regbk_apb_slave_hw_int_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_done_raw      :  1;
        unsigned int wdma_data_fifo_err_raw :  1;
        unsigned int wdma_cmd_fifo_err_raw  :  1;
        unsigned int wdma_axi_err_raw       :  1;
        unsigned int wdma_afifo_wr_err_raw  :  1;
        unsigned int reserved_0             : 27;
    } reg;
} mipi_dma_regbk_apb_slave_hw_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_vld_vc     :  6;
        unsigned int axi_wr_max_ostd :  6;
        unsigned int reserved_0      : 20;
    } reg;
} mipi_dma_regbk_apb_slave_dma_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_pl_baseaddr_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_wdma_pl_baseaddr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_pl_baseaddr_h :  8;
        unsigned int reserved_0             : 24;
    } reg;
} mipi_dma_regbk_apb_slave_wdma_pl_baseaddr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_hd_baseaddr_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_wdma_hd_baseaddr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_hd_baseaddr_h :  8;
        unsigned int reserved_0             : 24;
    } reg;
} mipi_dma_regbk_apb_slave_wdma_hd_baseaddr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_line_offset : 32;
    } reg;
} mipi_dma_regbk_apb_slave_line_offset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int awprot     :  3;
        unsigned int awcache    :  4;
        unsigned int awlock     :  1;
        unsigned int reserved_0 :  2;
        unsigned int awqos      :  4;
        unsigned int awreqion   :  4;
        unsigned int partid     :  4;
        unsigned int reserved_1 : 10;
    } reg;
} mipi_dma_regbk_apb_slave_axi_wr_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int arprot     :  3;
        unsigned int arcache    :  4;
        unsigned int arlock     :  1;
        unsigned int reserved_0 :  2;
        unsigned int arqos      :  4;
        unsigned int arreqion   :  4;
        unsigned int reserved_1 : 14;
    } reg;
} mipi_dma_regbk_apb_slave_axi_rd_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_line_cnt_clr :  1;
        unsigned int wdma_rg_cnt_clr   :  1;
        unsigned int wdma_frm_cnt_clr  :  1;
        unsigned int reserved_0        :  3;
        unsigned int wdma_fir_vc       :  5;
        unsigned int reserved_1        : 21;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_cnt : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_line_cnt : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_wdma_sts0 : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_wdma_sts1 : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_wdma_sts2 : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_wdma_sts3 : 32;
    } reg;
} mipi_dma_regbk_apb_slave_dbg_sts6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int len_sel    :  2;
        unsigned int reserved_0 : 30;
    } reg;
} mipi_dma_regbk_apb_slave_stride_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_frm_done_force      :  1;
        unsigned int wdma_data_fifo_err_force :  1;
        unsigned int wdma_cmd_fifo_err_force  :  1;
        unsigned int wdma_axi_err_force       :  1;
        unsigned int wdma_afifo_wr_err_force  :  1;
        unsigned int reserved_0               : 27;
    } reg;
} mipi_dma_regbk_apb_slave_wdma_intr_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int shadow_bypass :  1;
        unsigned int reserved_0    : 31;
    } reg;
} mipi_dma_regbk_apb_slave_shadow_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int shadow_bypass_delay :  1;
        unsigned int reserved_0          : 31;
    } reg;
} mipi_dma_regbk_apb_slave_shadow_bypass_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pl_axi_addr_shadow_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_pl_axi_addr_shadow_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pl_axi_addr_shadow_h : 32;
    } reg;
} mipi_dma_regbk_apb_slave_pl_axi_addr_shadow_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hd_axi_addr_shadow_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_hd_axi_addr_shadow_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hd_axi_addr_shadow_h : 32;
    } reg;
} mipi_dma_regbk_apb_slave_hd_axi_addr_shadow_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pl_axi_addr_reg_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_pl_axi_addr_reg_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pl_axi_addr_reg_h : 32;
    } reg;
} mipi_dma_regbk_apb_slave_pl_axi_addr_reg_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hd_axi_addr_reg_l : 32;
    } reg;
} mipi_dma_regbk_apb_slave_hd_axi_addr_reg_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hd_axi_addr_reg_h : 32;
    } reg;
} mipi_dma_regbk_apb_slave_hd_axi_addr_reg_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csi_wdma_rev : 32;
    } reg;
} mipi_dma_regbk_apb_slave_version1_t;

#endif
