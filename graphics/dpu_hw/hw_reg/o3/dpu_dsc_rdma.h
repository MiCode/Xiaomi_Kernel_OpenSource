/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_dsc_rdma
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:31
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_DSC_RDMA_REGIF_H__
#define __DPU_DSC_RDMA_REGIF_H__

#define DPU_DSC_RDMA_REG_DEFAULT_NS                 0x0000
#define DPU_DSC_RDMA_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT           0 /* reg_default_ns, W1P, 1 bit */
#define DPU_DSC_RDMA_REG_DEFAULT_SE                 0x0004
#define DPU_DSC_RDMA_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT           0 /* reg_default_se, W1P, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_NS                   0x000c
#define DPU_DSC_RDMA_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT            0
#define DPU_DSC_RDMA_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK             0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT            1
#define DPU_DSC_RDMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK             0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT             2
#define DPU_DSC_RDMA_RELOAD_EN_NS_SHADOW_READ_EN_MASK              0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_SE                   0x0010
#define DPU_DSC_RDMA_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT         0
#define DPU_DSC_RDMA_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK          0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT         1
#define DPU_DSC_RDMA_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK          0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_DSC_RDMA_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT          2
#define DPU_DSC_RDMA_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK           0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_DSC_RDMA_FORCE_PULSE                    0x0014
#define DPU_DSC_RDMA_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT          0 /* force_update_pulse, W1P, 1 bit */
#define DPU_DSC_RDMA_FORCE_PULSE_SE                 0x0018
#define DPU_DSC_RDMA_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT    0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_DSC_RDMA_SECU_EN                        0x001c
#define DPU_DSC_RDMA_SECU_EN_SECU_EN_SHIFT                         0
#define DPU_DSC_RDMA_SECU_EN_SECU_EN_MASK                          0x00000001 /* secu_en, RW, 1 bit */
#define DPU_DSC_RDMA_AXI_CFG_0                      0x0040
#define DPU_DSC_RDMA_AXI_CFG_0_OUTSTANDING_NUM_SHIFT               0
#define DPU_DSC_RDMA_AXI_CFG_0_OUTSTANDING_NUM_MASK                0x0000001f /* outstanding_num, RW, 5 bit */
#define DPU_DSC_RDMA_AXI_CFG_0_REQ_CONTI_NUM_SHIFT                 5
#define DPU_DSC_RDMA_AXI_CFG_0_REQ_CONTI_NUM_MASK                  0x00000060 /* req_conti_num, RW, 2 bit */
#define DPU_DSC_RDMA_AXI_CFG_0_RD_BURST_LEN_SHIFT                  8
#define DPU_DSC_RDMA_AXI_CFG_0_RD_BURST_LEN_MASK                   0x00003f00 /* rd_burst_len, RW, 6 bit */
#define DPU_DSC_RDMA_AXI_CFG_0_BURST_SPLIT_EN_SHIFT                16
#define DPU_DSC_RDMA_AXI_CFG_0_BURST_SPLIT_EN_MASK                 0x00010000 /* burst_split_en, RW, 1 bit */
#define DPU_DSC_RDMA_AXI_CFG_0_BURST_SPLIT_UNIT_SHIFT              17
#define DPU_DSC_RDMA_AXI_CFG_0_BURST_SPLIT_UNIT_MASK               0x00020000 /* burst_split_unit, RW, 1 bit */
#define DPU_DSC_RDMA_AXI_CFG_1                      0x0044
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RQOS_SHIFT                      0
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RQOS_MASK                       0x0000000f /* axi_rqos, RW, 4 bit */
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RREGION_SHIFT                   4
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RREGION_MASK                    0x000000f0 /* axi_rregion, RW, 4 bit */
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RCACHE_SHIFT                    8
#define DPU_DSC_RDMA_AXI_CFG_1_AXI_RCACHE_MASK                     0x00000f00 /* axi_rcache, RW, 4 bit */
#define DPU_DSC_RDMA_AXI_CFG_2                      0x0048
#define DPU_DSC_RDMA_AXI_CFG_2_NSAID_SEL_SHIFT                     0
#define DPU_DSC_RDMA_AXI_CFG_2_NSAID_SEL_MASK                      0x00000001 /* nsaid_sel, RW, 1 bit */
#define DPU_DSC_RDMA_RD_BASE_ADDR_0                 0x004c
#define DPU_DSC_RDMA_RD_BASE_ADDR_1                 0x0050
#define DPU_DSC_RDMA_RD_BASE_ADDR_1_RD_BASE_HEIGHT_ADDR_SHIFT      0
#define DPU_DSC_RDMA_RD_BASE_ADDR_1_RD_BASE_HEIGHT_ADDR_MASK       0x00000fff /* rd_base_height_addr, RW, 12 bit */
#define DPU_DSC_RDMA_RD_DATA_SIZE_CFG               0x0054
#define DPU_DSC_RDMA_RD_DATA_SIZE_CFG_RD_DATA_WIDTH_SHIFT          0
#define DPU_DSC_RDMA_RD_DATA_SIZE_CFG_RD_DATA_WIDTH_MASK           0x0000ffff /* rd_data_width, RW, 16 bit */
#define DPU_DSC_RDMA_RD_DATA_SIZE_CFG_RD_DATA_HEIGHT_SHIFT         16
#define DPU_DSC_RDMA_RD_DATA_SIZE_CFG_RD_DATA_HEIGHT_MASK          0xffff0000 /* rd_data_height, RW, 16 bit */
#define DPU_DSC_RDMA_RD_DATA_STRIDE_CFG             0x0058
#define DPU_DSC_RDMA_RD_DATA_STRIDE_CFG_RD_DATA_STRIDE_SHIFT       0
#define DPU_DSC_RDMA_RD_DATA_STRIDE_CFG_RD_DATA_STRIDE_MASK        0x0000ffff /* rd_data_stride, RW, 16 bit */
#define DPU_DSC_RDMA_SECU_BIT                       0x0060
#define DPU_DSC_RDMA_SECU_BIT_DSCR_AXI_SECU_EN_SHIFT               0
#define DPU_DSC_RDMA_SECU_BIT_DSCR_AXI_SECU_EN_MASK                0x00000001 /* dscr_axi_secu_en, RW, 1 bit */
#define DPU_DSC_RDMA_QOS_LEVEL                      0x0064
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL0_SHIFT               0
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL0_MASK                0x0000000f /* obuf_arqos_lvl0, RW, 4 bit */
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL1_SHIFT               4
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL1_MASK                0x000000f0 /* obuf_arqos_lvl1, RW, 4 bit */
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL2_SHIFT               8
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL2_MASK                0x00000f00 /* obuf_arqos_lvl2, RW, 4 bit */
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL3_SHIFT               12
#define DPU_DSC_RDMA_QOS_LEVEL_OBUF_ARQOS_LVL3_MASK                0x0000f000 /* obuf_arqos_lvl3, RW, 4 bit */
#define DPU_DSC_RDMA_QOS_LEVEL_RDMA_QOS_MAX_SHIFT                  16
#define DPU_DSC_RDMA_QOS_LEVEL_RDMA_QOS_MAX_MASK                   0x000f0000 /* rdma_qos_max, RW, 4 bit */
#define DPU_DSC_RDMA_URGEN_CFG                      0x0068
#define DPU_DSC_RDMA_URGEN_CFG_SW_QOS_EN_SHIFT                     0
#define DPU_DSC_RDMA_URGEN_CFG_SW_QOS_EN_MASK                      0x00000001 /* sw_qos_en, RW, 1 bit */
#define DPU_DSC_RDMA_URGEN_CFG_SW_URGENT_EN_SHIFT                  1
#define DPU_DSC_RDMA_URGEN_CFG_SW_URGENT_EN_MASK                   0x00000002 /* sw_urgent_en, RW, 1 bit */
#define DPU_DSC_RDMA_URGEN_CFG_SW_URGENT_SHIFT                     2
#define DPU_DSC_RDMA_URGEN_CFG_SW_URGENT_MASK                      0x00000004 /* sw_urgent, RW, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_RAW                 0x0070
#define DPU_DSC_RDMA_RD_INT_INT_RAW_DMA_RD_EOF_RAW_SHIFT           0 /* dma_rd_eof_raw, W1C, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_RAW_RDMA_URGENT_IRQ_RAW_SHIFT      1 /* rdma_urgent_irq_raw, W1C, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_FORCE               0x0074
#define DPU_DSC_RDMA_RD_INT_INT_FORCE_DMA_RD_EOF_RAW_SHIFT         0 /* dma_rd_eof_raw, W1S, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_FORCE_RDMA_URGENT_IRQ_RAW_SHIFT    1 /* rdma_urgent_irq_raw, W1S, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_MASK                0x0078
#define DPU_DSC_RDMA_RD_INT_INT_MASK_DMA_RD_EOF_MASK_SHIFT         0
#define DPU_DSC_RDMA_RD_INT_INT_MASK_DMA_RD_EOF_MASK_MASK          0x00000001 /* dma_rd_eof_mask, RW, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_MASK_RDMA_URGENT_IRQ_MASK_SHIFT    1
#define DPU_DSC_RDMA_RD_INT_INT_MASK_RDMA_URGENT_IRQ_MASK_MASK     0x00000002 /* rdma_urgent_irq_mask, RW, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_STATUS              0x007c
#define DPU_DSC_RDMA_RD_INT_INT_STATUS_DMA_RD_EOF_STATUS_SHIFT     0
#define DPU_DSC_RDMA_RD_INT_INT_STATUS_DMA_RD_EOF_STATUS_MASK      0x00000001 /* dma_rd_eof_status, RO, 1 bit */
#define DPU_DSC_RDMA_RD_INT_INT_STATUS_RDMA_URGENT_IRQ_STATUS_SHIFT 1
#define DPU_DSC_RDMA_RD_INT_INT_STATUS_RDMA_URGENT_IRQ_STATUS_MASK  0x00000002 /* rdma_urgent_irq_status, RO, 1 bit */
#define DPU_DSC_RDMA_DEBUG                          0x00c0
#define DPU_DSC_RDMA_DEBUG2                         0x00c4



/**
  * @union       dpu_dsc_rdma_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_reg_default_ns_t;
/**
  * @union       dpu_dsc_rdma_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_reg_default_se_t;
/**
  * @union       dpu_dsc_rdma_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_reload_en_ns_t;
/**
  * @union       dpu_dsc_rdma_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_reload_en_se_t;
/**
  * @union       dpu_dsc_rdma_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_force_pulse_t;
/**
  * @union       dpu_dsc_rdma_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_force_pulse_se_t;
/**
  * @union       dpu_dsc_rdma_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_secu_en_t;
/**
  * @union       dpu_dsc_rdma_axi_cfg_0_t
  * @address     0x0040
  * @brief       AXI配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outstanding_num  :  5; /* RW, reset: 0x1f, dsc wdma输出的outstanding num=this field +1\nset 0-31表示1-32 */
        unsigned int req_conti_num    :  2; /* RW, reset: 0x1, read continue number set，cmd_info可缓存的最大数量的cmd。当缓存的cmd（ar*_s）超过此数量时，dsc_rdma_reorder模块将反压master，不再接收新的cmd */
        unsigned int reserved_0       :  1; /* NA, Reserved */
        unsigned int rd_burst_len     :  6; /* RW, reset: 0x0f, dsc rdma输出的最大len=(this field +1)*16B(byte) */
        unsigned int reserved_1       :  2; /* NA, Reserved */
        unsigned int burst_split_en   :  1; /* RW, reset: 0x1, 1:boundary有效;0:boundary无效 */
        unsigned int burst_split_unit :  1; /* RW, reset: 0x0, axi write burst切分cmd的地址边界\n0:128B 1:256B */
        unsigned int reserved_2       : 14; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_axi_cfg_0_t;
/**
  * @union       dpu_dsc_rdma_axi_cfg_1_t
  * @address     0x0044
  * @brief       AXI配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int axi_rqos    :  4; /* RW, reset: 0x9, rdma使用的qos（与axi协议一致）if sw arqos ena, it will be used */
        unsigned int axi_rregion :  4; /* RW, reset: 0x0, rdma使用的region（与axi协议一致） */
        unsigned int axi_rcache  :  4; /* RW, reset: 0x0, rdma使用的cache（与axi协议一致） */
        unsigned int reserved_0  : 20; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_axi_cfg_1_t;
/**
  * @union       dpu_dsc_rdma_axi_cfg_2_t
  * @address     0x0048
  * @brief       nsaid寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsaid_sel  :  1; /* RW, reset: 0x0, 使用bit0选择硬件固化值，0：非安全，1：安全\n硬件固化值：\ndsc：非安全值为205，不存在安全值（硬件也固化为205）\ndeburnin：非安全值为210，安全值为242\ndemura：非安全值为222，不存在安全值（硬件也固化为222） */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_axi_cfg_2_t;
/**
  * @union       dpu_dsc_rdma_rd_base_addr_0_t
  * @address     0x004c
  * @brief       读取DDR的地址低位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rd_base_low_addr : 32; /* RW, reset: 0x00000000, dsc输出在ddr的地址LSB\n(所有地址硬件default低36b有效） */
    } reg;
} dpu_dsc_rdma_rd_base_addr_0_t;
/**
  * @union       dpu_dsc_rdma_rd_base_addr_1_t
  * @address     0x0050
  * @brief       读出DDR的地址高位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rd_base_height_addr : 12; /* RW, reset: 0x000, dsc输出在ddr的地址MSB\n(所有地址硬件default低36b有效） */
        unsigned int reserved_0          : 20; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_base_addr_1_t;
/**
  * @union       dpu_dsc_rdma_rd_data_size_cfg_t
  * @address     0x0054
  * @brief       数据实际大小配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rd_data_width  : 16; /* RW, reset: 0x0000, dsc数据一行实际的大小(单位byte)，16对齐,roundup（水平分辨率*pix_bit_width/240）*256/8(单位byte) */
        unsigned int rd_data_height : 16; /* RW, reset: 0x0000, dsc数据行数 */
    } reg;
} dpu_dsc_rdma_rd_data_size_cfg_t;
/**
  * @union       dpu_dsc_rdma_rd_data_stride_cfg_t
  * @address     0x0058
  * @brief       读取stride配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rd_data_stride : 16; /* RW, reset: 0x0000, dsc数据一行占用的空间跨度(单位byte) */
        unsigned int reserved_0     : 16; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_data_stride_cfg_t;
/**
  * @union       dpu_dsc_rdma_secu_bit_t
  * @address     0x0060
  * @brief       安全寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dscr_axi_secu_en :  1; /* RW, reset: 0x0, （DDRD场景(dsc/deburnin/demura)上不会使用该寄存器）\nshadow前作为reg_secu_en，控制其他CS寄存器；\nshadow后作为axi总线上的传输安全指示信号 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_secu_bit_t;
/**
  * @union       dpu_dsc_rdma_qos_level_t
  * @address     0x0064
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_arqos_lvl0 :  4; /* RW, reset: 0x4, primary arqos_lvl0 by obuf level */
        unsigned int obuf_arqos_lvl1 :  4; /* RW, reset: 0x6, primary arqos_lvl1 by obuf level */
        unsigned int obuf_arqos_lvl2 :  4; /* RW, reset: 0x8, primary arqos_lvl2 by obuf level */
        unsigned int obuf_arqos_lvl3 :  4; /* RW, reset: 0xa, primary arqos_lvl3 by obuf level */
        unsigned int rdma_qos_max    :  4; /* RW, reset: 0xb, rdma_qos限幅，默认值为11； */
        unsigned int reserved_0      : 12; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_qos_level_t;
/**
  * @union       dpu_dsc_rdma_urgen_cfg_t
  * @address     0x0068
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_qos_en    :  1; /* RW, reset: 0x0, arqos by software set, if sw_qos_en, arqos=axi_rqos */
        unsigned int sw_urgent_en :  1; /* RW, reset: 0x0, urgent by software set */
        unsigned int sw_urgent    :  1; /* RW, reset: 0x0, software urgent set */
        unsigned int reserved_0   : 29; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_urgen_cfg_t;
/**
  * @union       dpu_dsc_rdma_rd_int_int_raw_t
  * @address     0x0070
  * @brief       中断寄存器 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dma_rd_eof_raw      :  1; /* W1C, reset: 0x0, dma_rd_eof int raw, default 0 */
        unsigned int rdma_urgent_irq_raw :  1; /* W1C, reset: 0x0, rdma_urgent int raw, default 0 */
        unsigned int reserved_0          : 30; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_int_int_raw_t;
/**
  * @union       dpu_dsc_rdma_rd_int_int_force_t
  * @address     0x0074
  * @brief       中断寄存器 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dma_rd_eof_raw      :  1; /* W1S, reset: 0x0, dma_rd_eof int force, write 1 set, debug use */
        unsigned int rdma_urgent_irq_raw :  1; /* W1S, reset: 0x0, rdma_urgent int force, write 1 set, debug use */
        unsigned int reserved_0          : 30; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_int_int_force_t;
/**
  * @union       dpu_dsc_rdma_rd_int_int_mask_t
  * @address     0x0078
  * @brief       中断寄存器 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dma_rd_eof_mask      :  1; /* RW, reset: 0x1, dma_rd_eof int mask, default 1, int off */
        unsigned int rdma_urgent_irq_mask :  1; /* RW, reset: 0x1, rdma_urgent int mask, default 1, int off */
        unsigned int reserved_0           : 30; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_int_int_mask_t;
/**
  * @union       dpu_dsc_rdma_rd_int_int_status_t
  * @address     0x007c
  * @brief       中断寄存器 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dma_rd_eof_status      :  1; /* RO, reset: 0x0, dma_rd_eof int stauts default 0 */
        unsigned int rdma_urgent_irq_status :  1; /* RO, reset: 0x0, rdma_urgent int stauts default 0 */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_dsc_rdma_rd_int_int_status_t;
/**
  * @union       dpu_dsc_rdma_debug_t
  * @address     0x00c0
  * @brief       debug寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int debug_sta  : 32; /* RO, reset: 0x00000000, debug sta */
    } reg;
} dpu_dsc_rdma_debug_t;
/**
  * @union       dpu_dsc_rdma_debug2_t
  * @address     0x00c4
  * @brief       debug寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reorder_dbg : 32; /* RO, reset: 0x00000000, reorder_dbg */
    } reg;
} dpu_dsc_rdma_debug2_t;


#endif /* __DPU_DSC_RDMA_REGIF_H__ */
