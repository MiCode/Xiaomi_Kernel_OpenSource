/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_dsc_wdma
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:35
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_DSC_WDMA_REGIF_H__
#define __DPU_DSC_WDMA_REGIF_H__

#define DPU_DSC_WDMA_REG_DEFAULT_NS                      0x0000
#define DPU_DSC_WDMA_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT              0 /* reg_default_ns, W1P, 1 bit */
#define DPU_DSC_WDMA_REG_DEFAULT_SE                      0x0004
#define DPU_DSC_WDMA_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT              0 /* reg_default_se, W1P, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_NS                        0x000c
#define DPU_DSC_WDMA_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT               0
#define DPU_DSC_WDMA_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT               1
#define DPU_DSC_WDMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                2
#define DPU_DSC_WDMA_RELOAD_EN_NS_SHADOW_READ_EN_MASK                 0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_SE                        0x0010
#define DPU_DSC_WDMA_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT            0
#define DPU_DSC_WDMA_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK             0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT            1
#define DPU_DSC_WDMA_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK             0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_DSC_WDMA_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT             2
#define DPU_DSC_WDMA_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK              0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_DSC_WDMA_FORCE_PULSE                         0x0014
#define DPU_DSC_WDMA_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT             0 /* force_update_pulse, W1P, 1 bit */
#define DPU_DSC_WDMA_FORCE_PULSE_SE                      0x0018
#define DPU_DSC_WDMA_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT       0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_DSC_WDMA_SECU_EN                             0x001c
#define DPU_DSC_WDMA_SECU_EN_SECU_EN_SHIFT                            0
#define DPU_DSC_WDMA_SECU_EN_SECU_EN_MASK                             0x00000001 /* secu_en, RW, 1 bit */
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_RAW                0x0020
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT      0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_FORCE              0x0024
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT    0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_MASK               0x0028
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK     0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_STATUS             0x002c
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_DSC_WDMA_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_DSC_WDMA_LBUS_ERR_INT_ADDR                   0x0030
#define DPU_DSC_WDMA_AXI_CFG_0                           0x0040
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_OUTSTANDING_NUM_SHIFT         0
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_OUTSTANDING_NUM_MASK          0x0000001f /* dsc_wdma_outstanding_num, RW, 5 bit */
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BURST_LEN_SHIFT               8
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BURST_LEN_MASK                0x00001f00 /* dsc_wdma_burst_len, RW, 5 bit */
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BOUNDARY_EN_SHIFT             16
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BOUNDARY_EN_MASK              0x00010000 /* dsc_wdma_boundary_en, RW, 1 bit */
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BURST_BOUNDARY_SHIFT          17
#define DPU_DSC_WDMA_AXI_CFG_0_DSC_WDMA_BURST_BOUNDARY_MASK           0x00020000 /* dsc_wdma_burst_boundary, RW, 1 bit */
#define DPU_DSC_WDMA_AXI_CFG_0_DD_LN_DATA_32BYTE_ALIGN_EN_SHIFT       18
#define DPU_DSC_WDMA_AXI_CFG_0_DD_LN_DATA_32BYTE_ALIGN_EN_MASK        0x00040000 /* dd_ln_data_32byte_align_en, RW, 1 bit */
#define DPU_DSC_WDMA_AXI_CFG_1                           0x0044
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_QOS_SHIFT                     0
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_QOS_MASK                      0x0000000f /* dsc_wdma_qos, RW, 4 bit */
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_REGION_SHIFT                  4
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_REGION_MASK                   0x000000f0 /* dsc_wdma_region, RW, 4 bit */
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_CACHE_SHIFT                   8
#define DPU_DSC_WDMA_AXI_CFG_1_DSC_WDMA_CACHE_MASK                    0x00000f00 /* dsc_wdma_cache, RW, 4 bit */
#define DPU_DSC_WDMA_AXI_CFG_2                           0x0048
#define DPU_DSC_WDMA_AXI_CFG_2_DSC_WDMA_NSAID_SEL_SHIFT               0
#define DPU_DSC_WDMA_AXI_CFG_2_DSC_WDMA_NSAID_SEL_MASK                0x00000001 /* dsc_wdma_nsaid_sel, RW, 1 bit */
#define DPU_DSC_WDMA_WR_BASE_ADDR_0                      0x004c
#define DPU_DSC_WDMA_WR_BASE_ADDR_1                      0x0050
#define DPU_DSC_WDMA_WR_BASE_ADDR_1_DSC_WDMA_BASE_ADDR_HIGH_SHIFT     0
#define DPU_DSC_WDMA_WR_BASE_ADDR_1_DSC_WDMA_BASE_ADDR_HIGH_MASK      0x00000fff /* dsc_wdma_base_addr_high, RW, 12 bit */
#define DPU_DSC_WDMA_WR_DATA_SIZE_CFG                    0x0054
#define DPU_DSC_WDMA_WR_DATA_SIZE_CFG_DSC_WDMA_HSIZE_SHIFT            0
#define DPU_DSC_WDMA_WR_DATA_SIZE_CFG_DSC_WDMA_HSIZE_MASK             0x0000ffff /* dsc_wdma_hsize, RW, 16 bit */
#define DPU_DSC_WDMA_WR_DATA_SIZE_CFG_DSC_WDMA_VSIZE_SHIFT            16
#define DPU_DSC_WDMA_WR_DATA_SIZE_CFG_DSC_WDMA_VSIZE_MASK             0xffff0000 /* dsc_wdma_vsize, RW, 16 bit */
#define DPU_DSC_WDMA_WR_DATA_STRIDE_CFG                  0x0058
#define DPU_DSC_WDMA_WR_DATA_STRIDE_CFG_DSC_WDMA_STRIDE_SHIFT         0
#define DPU_DSC_WDMA_WR_DATA_STRIDE_CFG_DSC_WDMA_STRIDE_MASK          0x0000ffff /* dsc_wdma_stride, RW, 16 bit */
#define DPU_DSC_WDMA_MAX_CONTINUE_CMD_CFG                0x005c
#define DPU_DSC_WDMA_MAX_CONTINUE_CMD_CFG_WDMA_CONTINUE_CMD_NUM_SHIFT 0
#define DPU_DSC_WDMA_MAX_CONTINUE_CMD_CFG_WDMA_CONTINUE_CMD_NUM_MASK  0x000001ff /* wdma_continue_cmd_num, RW, 9 bit */
#define DPU_DSC_WDMA_SECU_BIT                            0x0060
#define DPU_DSC_WDMA_SECU_BIT_DSCW_AXI_SECU_EN_SHIFT                  0
#define DPU_DSC_WDMA_SECU_BIT_DSCW_AXI_SECU_EN_MASK                   0x00000001 /* dscw_axi_secu_en, RW, 1 bit */
#define DPU_DSC_WDMA_DEBUG                               0x00c0



/**
  * @union       dpu_dsc_wdma_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_reg_default_ns_t;
/**
  * @union       dpu_dsc_wdma_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_reg_default_se_t;
/**
  * @union       dpu_dsc_wdma_reload_en_ns_t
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
} dpu_dsc_wdma_reload_en_ns_t;
/**
  * @union       dpu_dsc_wdma_reload_en_se_t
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
} dpu_dsc_wdma_reload_en_se_t;
/**
  * @union       dpu_dsc_wdma_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_force_pulse_t;
/**
  * @union       dpu_dsc_wdma_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_force_pulse_se_t;
/**
  * @union       dpu_dsc_wdma_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_secu_en_t;
/**
  * @union       dpu_dsc_wdma_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_dsc_wdma_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_lbus_err_irq_int_force_t;
/**
  * @union       dpu_dsc_wdma_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_dsc_wdma_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_lbus_err_irq_int_status_t;
/**
  * @union       dpu_dsc_wdma_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_dsc_wdma_lbus_err_int_addr_t;
/**
  * @union       dpu_dsc_wdma_axi_cfg_0_t
  * @address     0x0040
  * @brief       AXI配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_outstanding_num   :  5; /* RW, reset: 0x1f, dsc wdma输出的outstanding num=this field +1\nset 0-31表示1-32 */
        unsigned int reserved_0                 :  3; /* NA, Reserved */
        unsigned int dsc_wdma_burst_len         :  5; /* RW, reset: 0x0f, dsc wdma输出的最大len=(this field +1)*16B(byte) */
        unsigned int reserved_1                 :  3; /* NA, Reserved */
        unsigned int dsc_wdma_boundary_en       :  1; /* RW, reset: 0x1, 1:boundary有效;0:boundary无效 */
        unsigned int dsc_wdma_burst_boundary    :  1; /* RW, reset: 0x0, axi write burst切分cmd的地址边界\n0:128B 1:256B */
        unsigned int dd_ln_data_32byte_align_en :  1; /* RW, reset: 0x0, axi write 32byte对齐使能\n0:不使能 1:使能 */
        unsigned int reserved_2                 : 13; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_axi_cfg_0_t;
/**
  * @union       dpu_dsc_wdma_axi_cfg_1_t
  * @address     0x0044
  * @brief       AXI配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_qos    :  4; /* RW, reset: 0x9, wdma使用的qos（与axi协议一致） */
        unsigned int dsc_wdma_region :  4; /* RW, reset: 0x0, wdma使用的region（与axi协议一致） */
        unsigned int dsc_wdma_cache  :  4; /* RW, reset: 0x0, wdma使用的cache（与axi协议一致） */
        unsigned int reserved_0      : 20; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_axi_cfg_1_t;
/**
  * @union       dpu_dsc_wdma_axi_cfg_2_t
  * @address     0x0048
  * @brief       nsaid寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_nsaid_sel :  1; /* RW, reset: 0x0, 使用bit0选择硬件固化值，0：非安全，1：安全\n硬件固化值：\ndsc：非安全值为206，不存在安全值（硬件也固化为206）\ndeburnin：非安全值为211，安全值为243 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_axi_cfg_2_t;
/**
  * @union       dpu_dsc_wdma_wr_base_addr_0_t
  * @address     0x004c
  * @brief       输出在DDR的地址低位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_base_addr_low : 32; /* RW, reset: 0x00000000, dsc输出在ddr的地址LSB\n(所有地址硬件default低36b有效） */
    } reg;
} dpu_dsc_wdma_wr_base_addr_0_t;
/**
  * @union       dpu_dsc_wdma_wr_base_addr_1_t
  * @address     0x0050
  * @brief       输出在DDR的地址高位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_base_addr_high : 12; /* RW, reset: 0x000, dsc输出在ddr的地址MSB\n(所有地址硬件default低36b有效） */
        unsigned int reserved_0              : 20; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_wr_base_addr_1_t;
/**
  * @union       dpu_dsc_wdma_wr_data_size_cfg_t
  * @address     0x0054
  * @brief       数据实际大小配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_hsize : 16; /* RW, reset: 0x0000, dsc数据一行实际的大小(单位byte)，16对齐,roundup(水平分辨率*pix_bit_width/240)*256/8(单位byte) */
        unsigned int dsc_wdma_vsize : 16; /* RW, reset: 0x0000, dsc数据行数 */
    } reg;
} dpu_dsc_wdma_wr_data_size_cfg_t;
/**
  * @union       dpu_dsc_wdma_wr_data_stride_cfg_t
  * @address     0x0058
  * @brief       写入stride配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_wdma_stride : 16; /* RW, reset: 0x0000, dsc数据一行占用的空间跨度(单位byte)大于等于dsc_wdma_hsize */
        unsigned int reserved_0      : 16; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_wr_data_stride_cfg_t;
/**
  * @union       dpu_dsc_wdma_max_continue_cmd_cfg_t
  * @address     0x005c
  * @brief       连续发送命令个数配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_continue_cmd_num :  9; /* RW, reset: 0x010, 最大允许连续发送的命令个数。\n0：不限制；n：最大允许master连续发送n个命令，推荐配置16/32 */
        unsigned int reserved_0            : 23; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_max_continue_cmd_cfg_t;
/**
  * @union       dpu_dsc_wdma_secu_bit_t
  * @address     0x0060
  * @brief       安全寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dscw_axi_secu_en :  1; /* RW, reset: 0x0, shadow前作为reg_secu_en，控制mmu CS寄存器；\nshadow后作为axi总线上的传输安全指示信号 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_wdma_secu_bit_t;
/**
  * @union       dpu_dsc_wdma_debug_t
  * @address     0x00c0
  * @brief       debug寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int debug_sta  : 32; /* RO, reset: 0x00000000, debug sta */
    } reg;
} dpu_dsc_wdma_debug_t;


#endif /* __DPU_DSC_WDMA_REGIF_H__ */
