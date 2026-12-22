/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_outctrl_pre_cmps
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 512Byte
 * GenerateDate : 2025-02-18 19:19:17
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_OUTCTRL_PRE_CMPS_REGIF_H__
#define __DPU_OUTCTRL_PRE_CMPS_REGIF_H__

#define DPU_OUTCTRL_PRE_CMPS_REG_DEFAULT_NS                              0x0000
#define DPU_OUTCTRL_PRE_CMPS_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT              0 /* reg_default_ns, W1P, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_REG_DEFAULT_SE                              0x0004
#define DPU_OUTCTRL_PRE_CMPS_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT              0 /* reg_default_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS                                0x000c
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT               0
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT               1
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                2
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_NS_SHADOW_READ_EN_MASK                 0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE                                0x0010
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT            0
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK             0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT            1
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK             0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT             2
#define DPU_OUTCTRL_PRE_CMPS_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK              0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_FORCE_PULSE                                 0x0014
#define DPU_OUTCTRL_PRE_CMPS_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT             0 /* force_update_pulse, W1P, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_FORCE_PULSE_SE                              0x0018
#define DPU_OUTCTRL_PRE_CMPS_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT       0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_SECU_EN                                     0x001c
#define DPU_OUTCTRL_PRE_CMPS_SECU_EN_SECU_EN_SHIFT                            0
#define DPU_OUTCTRL_PRE_CMPS_SECU_EN_SECU_EN_MASK                             0x00000001 /* secu_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_RAW                        0x0020
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT      0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_FORCE                      0x0024
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT    0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_MASK                       0x0028
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK     0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_STATUS                     0x002c
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_LBUS_ERR_INT_ADDR                           0x0030
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_EN                                  0x0040
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_EN_INSPECT_EN_SHIFT                      0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_EN_INSPECT_EN_MASK                       0x00000001 /* inspect_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_CROP_EN                                     0x0044
#define DPU_OUTCTRL_PRE_CMPS_CROP_EN_CROP_EN_SHIFT                            0
#define DPU_OUTCTRL_PRE_CMPS_CROP_EN_CROP_EN_MASK                             0x00000001 /* crop_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE                                0x0048
#define DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE_OUTCTRL_HSIZE_SHIFT                 0
#define DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE_OUTCTRL_HSIZE_MASK                  0x0000ffff /* outctrl_hsize, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE_OUTCTRL_VSIZE_SHIFT                 16
#define DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE_OUTCTRL_VSIZE_MASK                  0xffff0000 /* outctrl_vsize, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_PACK_DATA_FORMAT                            0x004c
#define DPU_OUTCTRL_PRE_CMPS_PACK_DATA_FORMAT_PACK_DATA_FORMT_SHIFT           0
#define DPU_OUTCTRL_PRE_CMPS_PACK_DATA_FORMAT_PACK_DATA_FORMT_MASK            0x00000003 /* pack_data_formt, RW, 2 bit */
#define DPU_OUTCTRL_PRE_CMPS_CROP_X                                      0x0050
#define DPU_OUTCTRL_PRE_CMPS_CROP_X_CROP0_X_LEFT_SHIFT                        0
#define DPU_OUTCTRL_PRE_CMPS_CROP_X_CROP0_X_LEFT_MASK                         0x0000ffff /* crop0_x_left, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_CROP_X_CROP0_X_RIGHT_SHIFT                       16
#define DPU_OUTCTRL_PRE_CMPS_CROP_X_CROP0_X_RIGHT_MASK                        0xffff0000 /* crop0_x_right, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_CROP_Y                                      0x0054
#define DPU_OUTCTRL_PRE_CMPS_CROP_Y_CROP0_Y_TOP_SHIFT                         0
#define DPU_OUTCTRL_PRE_CMPS_CROP_Y_CROP0_Y_TOP_MASK                          0x0000ffff /* crop0_y_top, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_CROP_Y_CROP0_Y_BOT_SHIFT                         16
#define DPU_OUTCTRL_PRE_CMPS_CROP_Y_CROP0_Y_BOT_MASK                          0xffff0000 /* crop0_y_bot, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY                              0x0060
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_X_LEFT_SHIFT             0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_X_LEFT_MASK              0x0000ffff /* inspect0_x_left, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_Y_TOP_SHIFT              16
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_Y_TOP_MASK               0xffff0000 /* inspect0_y_top, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE                            0x0064
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_HSIZE_SHIFT        0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_HSIZE_MASK         0x00001fff /* inspect0_win_hsize, RW, 13 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_VSIZE_SHIFT        16
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_VSIZE_MASK         0x1fff0000 /* inspect0_win_vsize, RW, 13 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY                          0x0068
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_Y_TOP_SHIFT 0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_Y_TOP_MASK  0x0000ffff /* inspect0_sub_retc_y_top, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_X_LEFT_SHIFT 16
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_X_LEFT_MASK  0xffff0000 /* inspect0_sub_retc_x_left, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE                        0x006c
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_VSIZE_SHIFT 0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_VSIZE_MASK  0x00001fff /* inspect0_sub_win_vsize, RW, 13 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_HSIZE_SHIFT 16
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_HSIZE_MASK  0x1fff0000 /* inspect0_sub_win_hsize, RW, 13 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE                            0x0070
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_G_SHIFT       0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_G_MASK        0x0000ffff /* inspect0_win_size_g, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_RB_SHIFT      16
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_RB_MASK       0xffff0000 /* inspect0_win_size_rb, RW, 16 bit */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_DONE                                0x0080
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_DONE_INSPECT_DONE_SHIFT                  0
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_DONE_INSPECT_DONE_MASK                   0x00000001 /* inspect_done, RO, 1 bit */


/* part 'INSPECT_AVG_DATA' declare --> */
#define INSPECT_AVG_DATA_BASE_0  0x74
#define INSPECT_AVG_DATA_BASE_1  0x78
#define INSPECT_AVG_DATA_BASE_2  0x7c
/* part 'INSPECT_AVG_DATA' defines */
#define DPU_OUTCTRL_PRE_CMPS_INSPECT_AVG_DATA(base)                      base + 0x00
/* <--- part 'INSPECT_AVG_DATA' declare */


/**
  * @union       dpu_outctrl_pre_cmps_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_reg_default_ns_t;
/**
  * @union       dpu_outctrl_pre_cmps_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_reg_default_se_t;
/**
  * @union       dpu_outctrl_pre_cmps_reload_en_ns_t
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
} dpu_outctrl_pre_cmps_reload_en_ns_t;
/**
  * @union       dpu_outctrl_pre_cmps_reload_en_se_t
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
} dpu_outctrl_pre_cmps_reload_en_se_t;
/**
  * @union       dpu_outctrl_pre_cmps_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_force_pulse_t;
/**
  * @union       dpu_outctrl_pre_cmps_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_force_pulse_se_t;
/**
  * @union       dpu_outctrl_pre_cmps_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_secu_en_t;
/**
  * @union       dpu_outctrl_pre_cmps_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_outctrl_pre_cmps_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_lbus_err_irq_int_force_t;
/**
  * @union       dpu_outctrl_pre_cmps_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_outctrl_pre_cmps_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:onl0_int_raw,W1C，复位值为0 0x24:onl0_int_force,W1S，复位值为0 0x28:onl0_int_mask,RW，复位值为1 0x2c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_lbus_err_irq_int_status_t;
/**
  * @union       dpu_outctrl_pre_cmps_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_outctrl_pre_cmps_lbus_err_int_addr_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_en_t
  * @address     0x0040
  * @brief       inspect使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect_en :  1; /* RW, reset: 0x0, 1:enable 0:disable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_inspect_en_t;
/**
  * @union       dpu_outctrl_pre_cmps_crop_en_t
  * @address     0x0044
  * @brief       crop使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop_en    :  1; /* RW, reset: 0x0, 1:enable 0:disable。\n在outctrl_pre0里会同时控制crop0和crop1的使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_crop_en_t;
/**
  * @union       dpu_outctrl_pre_cmps_outctrl_size_t
  * @address     0x0048
  * @brief       outctrl_pre尺寸配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outctrl_hsize : 16; /* RW, reset: 0x0000, 配置hsize原始值（非减1配置） */
        unsigned int outctrl_vsize : 16; /* RW, reset: 0x0000, 配置vsize原始值（非减1配置） */
    } reg;
} dpu_outctrl_pre_cmps_outctrl_size_t;
/**
  * @union       dpu_outctrl_pre_cmps_pack_data_format_t
  * @address     0x004c
  * @brief       格式选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pack_data_formt :  2; /* RW, reset: 0x2, 输入format格式：\n2‘b00: SPR 10bit（只在outctrl_pre0生效）\n2’b01: SPR 8bit（只在outctrl_pre0生效）\n2‘b10: real 10bit\n2’b11: real 8bit */
        unsigned int reserved_0      : 30; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_pack_data_format_t;
/**
  * @union       dpu_outctrl_pre_cmps_crop_x_t
  * @address     0x0050
  * @brief       crop x配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop0_x_left  : 16; /* RW, reset: 0x0000, crop0 horizotal start point */
        unsigned int crop0_x_right : 16; /* RW, reset: 0x0000, crop0 horizotal end point（联动配置说明TODO） */
    } reg;
} dpu_outctrl_pre_cmps_crop_x_t;
/**
  * @union       dpu_outctrl_pre_cmps_crop_y_t
  * @address     0x0054
  * @brief       crop y配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop0_y_top : 16; /* RW, reset: 0x0000, crop0 vertical start line */
        unsigned int crop0_y_bot : 16; /* RW, reset: 0x0000, crop0 vertical end line */
    } reg;
} dpu_outctrl_pre_cmps_crop_y_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_roi_xy_t
  * @address     0x0060
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_x_left : 16; /* RW, reset: 0x0000, ROI区域左上角点横坐标：\nReal RGB:图像任意位置。\nSPR:起始位置偶对齐 */
        unsigned int inspect0_y_top  : 16; /* RW, reset: 0x0000, ROI区域左上角点纵坐标：\nReal RGB与SPR均在任意位置 */
    } reg;
} dpu_outctrl_pre_cmps_inspect_roi_xy_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_roi_size_t
  * @address     0x0064
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_win_hsize : 13; /* RW, reset: 0x0000, ROI区域宽度：\nreal RGB:需满足win_size_g<65535\nSPR:宽度偶对齐且需满足win_size_g<65535 */
        unsigned int reserved_0         :  3; /* NA, Reserved */
        unsigned int inspect0_win_vsize : 13; /* RW, reset: 0x0000, ROI区域高度：\nReal RGB与SPR需满足win_size_g<65535 */
        unsigned int reserved_1         :  3; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_inspect_roi_size_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_sub_roi_xy_t
  * @address     0x0068
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_sub_retc_y_top  : 16; /* RW, reset: 0x0000, sub_ROI区域左上角点纵坐标：\nReal RGB与SPR均在任意位置 */
        unsigned int inspect0_sub_retc_x_left : 16; /* RW, reset: 0x0000, sub_ROI区域左上角点横坐标：\nReal RGB:图像任意位置。\nSPR:起始位置偶对齐 */
    } reg;
} dpu_outctrl_pre_cmps_inspect_sub_roi_xy_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_sub_roi_size_t
  * @address     0x006c
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_sub_win_vsize : 13; /* RW, reset: 0x0000, sub_ROI区域宽度：\nReal RGB与SPR需满足win_size_g<65535 */
        unsigned int reserved_0             :  3; /* NA, Reserved */
        unsigned int inspect0_sub_win_hsize : 13; /* RW, reset: 0x0000, sub_ROI区域宽度：\nreal RGB:需满足win_size_g<65535\nSPR:宽度偶对齐且需满足win_size_g<65535 */
        unsigned int reserved_1             :  3; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_inspect_sub_roi_size_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_win_size_t
  * @address     0x0070
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_win_size_g  : 16; /* RW, reset: 0x0000, 配置计算规则=\nwin_hsize*win_vsize -\nsub_win_hsize*sub_win_vsize，限制为65535之内 */
        unsigned int inspect0_win_size_rb : 16; /* RW, reset: 0x0000, 配置计算规则\nreal RGB :win_hsize*win_vsize -\nsub_win_hsize*sub_win_vsize\nSPR:(win_hsize*win_vsize -\nsub_win_hsize*sub_win_vsize)/2 */
    } reg;
} dpu_outctrl_pre_cmps_inspect_win_size_t;
/**
  * @union       dpu_outctrl_pre_cmps_inspect_done_t
  * @address     0x0080
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect_done :  1; /* RO, reset: 0x0, inpect 统计结束标志，clr自清 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre_cmps_inspect_done_t;

/*part 'INSPECT_AVG_DATA' start --> */
/**
  * @union       dpu_outctrl_pre_cmps_inspect_avg_data_t
  * @address     0x0074
  * @brief       inspect配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int inspect0_avg_data : 32; /* RO, reset: 0x00000000, inspect 统计平均值，0x74/78/7c分别为R/G/B的统计值 */
    } reg;
} dpu_outctrl_pre_cmps_inspect_avg_data_t;
/*<-- part 'INSPECT_AVG_DATA' end*/

#endif /* __DPU_OUTCTRL_PRE_CMPS_REGIF_H__ */
