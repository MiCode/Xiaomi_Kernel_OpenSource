/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_histogram
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:24:52
 * author/date  : 2024.8.27/liuhongyu3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_HISTOGRAM_REGIF_H__
#define __DPU_HISTOGRAM_REGIF_H__

#define DPU_HISTOGRAM_REG_DEFAULT_NS                    0x0000
#define DPU_HISTOGRAM_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT            0 /* reg_default_ns, W1P, 1 bit */
#define DPU_HISTOGRAM_REG_DEFAULT_SE                    0x0004
#define DPU_HISTOGRAM_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT            0 /* reg_default_se, W1P, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_NS                      0x000c
#define DPU_HISTOGRAM_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT             0
#define DPU_HISTOGRAM_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK              0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT             1
#define DPU_HISTOGRAM_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK              0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT              2
#define DPU_HISTOGRAM_RELOAD_EN_NS_SHADOW_READ_EN_MASK               0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_SE                      0x0010
#define DPU_HISTOGRAM_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT          0
#define DPU_HISTOGRAM_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK           0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT          1
#define DPU_HISTOGRAM_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK           0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_HISTOGRAM_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT           2
#define DPU_HISTOGRAM_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK            0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_HISTOGRAM_FORCE_PULSE                       0x0014
#define DPU_HISTOGRAM_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT           0 /* force_update_pulse, W1P, 1 bit */
#define DPU_HISTOGRAM_FORCE_PULSE_SE                    0x0018
#define DPU_HISTOGRAM_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT     0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_HISTOGRAM_SECU_EN                           0x001c
#define DPU_HISTOGRAM_SECU_EN_SECU_EN_SHIFT                          0
#define DPU_HISTOGRAM_SECU_EN_SECU_EN_MASK                           0x00000001 /* secu_en, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_ENABLE                       0x0040
#define DPU_HISTOGRAM_HIST_ENABLE_HIST_EN_SHIFT                      0
#define DPU_HISTOGRAM_HIST_ENABLE_HIST_EN_MASK                       0x00000001 /* HIST_EN, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_PQ_ROI_EN                    0x0048
#define DPU_HISTOGRAM_HIST_PQ_ROI_EN_HIST_ROI_PQ_EN_SHIFT            0
#define DPU_HISTOGRAM_HIST_PQ_ROI_EN_HIST_ROI_PQ_EN_MASK             0x00000001 /* HIST_ROI_PQ_EN, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_BLK_EN                       0x004c
#define DPU_HISTOGRAM_HIST_BLK_EN_HIST_BLK_EN_SHIFT                  0
#define DPU_HISTOGRAM_HIST_BLK_EN_HIST_BLK_EN_MASK                   0x00000001 /* HIST_BLK_EN, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_SEC_EN                       0x0050
#define DPU_HISTOGRAM_HIST_SEC_EN_HIST_ROI_SEC_EN_SHIFT              0
#define DPU_HISTOGRAM_HIST_SEC_EN_HIST_ROI_SEC_EN_MASK               0x00000001 /* HIST_ROI_SEC_EN, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_POS                          0x0060
#define DPU_HISTOGRAM_HIST_POS_HIST_POS_SHIFT                        0
#define DPU_HISTOGRAM_HIST_POS_HIST_POS_MASK                         0x00000003 /* HIST_POS, RW, 2 bit */
#define DPU_HISTOGRAM_HIST_READ_MODE                    0x0064
#define DPU_HISTOGRAM_HIST_READ_MODE_HIST_READ_MODE_SHIFT            0
#define DPU_HISTOGRAM_HIST_READ_MODE_HIST_READ_MODE_MASK             0x00000001 /* HIST_READ_MODE, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_READ_DONE                    0x0068
#define DPU_HISTOGRAM_HIST_READ_DONE_HIST_READ_DONE_SHIFT            0
#define DPU_HISTOGRAM_HIST_READ_DONE_HIST_READ_DONE_MASK             0x00000001 /* HIST_READ_DONE, HSRW, 1 bit */
#define DPU_HISTOGRAM_HIST_BINN                         0x006c
#define DPU_HISTOGRAM_HIST_BINN_HIST_BINN_SHIFT                      0
#define DPU_HISTOGRAM_HIST_BINN_HIST_BINN_MASK                       0x01ffffff /* HIST_BINN, RO, 25 bit */
#define DPU_HISTOGRAM_HIST_RE_READ_BIN                  0x0070
#define DPU_HISTOGRAM_HIST_RE_READ_BIN_HIST_RE_READ_BIN_SHIFT        0
#define DPU_HISTOGRAM_HIST_RE_READ_BIN_HIST_RE_READ_BIN_MASK         0x00000001 /* HIST_RE_READ_BIN, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_MODE                         0x0074
#define DPU_HISTOGRAM_HIST_MODE_HIST_CHNL_SHIFT                      0
#define DPU_HISTOGRAM_HIST_MODE_HIST_CHNL_MASK                       0x00000001 /* HIST_CHNL, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_MODE_HIST_MODE_SHIFT                      1
#define DPU_HISTOGRAM_HIST_MODE_HIST_MODE_MASK                       0x00000002 /* HIST_MODE, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_BIT_DEPTH                    0x0078
#define DPU_HISTOGRAM_HIST_BIT_DEPTH_HIST_BIT_POS_SHIFT              0
#define DPU_HISTOGRAM_HIST_BIT_DEPTH_HIST_BIT_POS_MASK               0x00000003 /* HIST_BIT_POS, RW, 2 bit */
#define DPU_HISTOGRAM_HIST_ADDR                         0x007c
#define DPU_HISTOGRAM_HIST_ADDR_HIST_READ_BIN_BASE_ADDR_SHIFT        0
#define DPU_HISTOGRAM_HIST_ADDR_HIST_READ_BIN_BASE_ADDR_MASK         0x000003ff /* HIST_READ_BIN_BASE_ADDR, RW, 10 bit */
#define DPU_HISTOGRAM_HIST_USE_LEFT                     0x0080
#define DPU_HISTOGRAM_HIST_USE_LEFT_HIST_USE_LEFT_SHIFT              0
#define DPU_HISTOGRAM_HIST_USE_LEFT_HIST_USE_LEFT_MASK               0x00000001 /* HIST_USE_LEFT, RW, 1 bit */
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_X                 0x0090
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_BGN_SHIFT  0
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_BGN_MASK   0x00003fff /* HIST_ROI_PQ_POS_X_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_END_SHIFT  16
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_END_MASK   0x3fff0000 /* HIST_ROI_PQ_POS_X_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y                 0x0094
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_BGN_SHIFT  0
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_BGN_MASK   0x00003fff /* HIST_ROI_PQ_POS_Y_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_END_SHIFT  16
#define DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_END_MASK   0x3fff0000 /* HIST_ROI_PQ_POS_Y_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_BLK_POS_X                    0x00a0
#define DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_BGN_SHIFT        0
#define DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_BGN_MASK         0x00003fff /* HIST_BLK_POS_X_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_END_SHIFT        16
#define DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_END_MASK         0x3fff0000 /* HIST_BLK_POS_X_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_BLK_POS_Y                    0x00a4
#define DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_BGN_SHIFT        0
#define DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_BGN_MASK         0x00003fff /* HIST_BLK_POS_Y_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_END_SHIFT        16
#define DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_END_MASK         0x3fff0000 /* HIST_BLK_POS_Y_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_X                0x00a8
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_BGN_SHIFT 0
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_BGN_MASK  0x00003fff /* HIST_ROI_SEC_POS_X_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_END_SHIFT 16
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_END_MASK  0x3fff0000 /* HIST_ROI_SEC_POS_X_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y                0x00ac
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_BGN_SHIFT 0
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_BGN_MASK  0x00003fff /* HIST_ROI_SEC_POS_Y_BGN, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_END_SHIFT 16
#define DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_END_MASK  0x3fff0000 /* HIST_ROI_SEC_POS_Y_END, RW, 14 bit */
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF01              0x00b0
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF0_SHIFT 0
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF0_MASK  0x000007ff /* HIST_MODE_WGT_COEF0, RW, 11 bit */
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF1_SHIFT 16
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF1_MASK  0x07ff0000 /* HIST_MODE_WGT_COEF1, RW, 11 bit */
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF2               0x00b4
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF2_HIST_MODE_WGT_COEF2_SHIFT  0
#define DPU_HISTOGRAM_HIST_MODE_WGT_COEF2_HIST_MODE_WGT_COEF2_MASK   0x000007ff /* HIST_MODE_WGT_COEF2, RW, 11 bit */



/**
  * @union       dpu_histogram_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_histogram_reg_default_ns_t;
/**
  * @union       dpu_histogram_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_histogram_reg_default_se_t;
/**
  * @union       dpu_histogram_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_histogram_reload_en_ns_t;
/**
  * @union       dpu_histogram_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, 1：电平，立即更新安全寄存器，debug使用 */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, 1:每一帧reload一次安全寄存器 */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, 0：读安全的preload寄存器；\n1：读安全的shadow寄存器 */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_histogram_reload_en_se_t;
/**
  * @union       dpu_histogram_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_histogram_force_pulse_t;
/**
  * @union       dpu_histogram_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_histogram_force_pulse_se_t;
/**
  * @union       dpu_histogram_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_histogram_secu_en_t;
/**
  * @union       dpu_histogram_hist_enable_t
  * @address     0x0040
  * @brief       HIST IP 开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_en    :  1; /* RW, reset: 0x0, histogram开启使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_enable_t;
/**
  * @union       dpu_histogram_hist_pq_roi_en_t
  * @address     0x0048
  * @brief       效果ROI使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_pq_en :  1; /* RW, reset: 0x0, 效果ROI开启使能 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_pq_roi_en_t;
/**
  * @union       dpu_histogram_hist_blk_en_t
  * @address     0x004c
  * @brief       block region使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_blk_en :  1; /* RW, reset: 0x0, block region开启使能 */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_blk_en_t;
/**
  * @union       dpu_histogram_hist_sec_en_t
  * @address     0x0050
  * @brief       安全ROI使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_sec_en :  1; /* RW, reset: 0x0, 安全ROI开启使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_sec_en_t;
/**
  * @union       dpu_histogram_hist_pos_t
  * @address     0x0060
  * @brief       Hist输入通道选通
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_pos   :  2; /* RW, reset: 0x0, Hist输入通道选通\nPrePipe：\n0-GTM前\n1-CM_LITE前\nPostPipe-P0：\n0-GCE前\n1-CM后\n2-Dither后 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_histogram_hist_pos_t;
/**
  * @union       dpu_histogram_hist_read_mode_t
  * @address     0x0064
  * @brief       Hist读bin的模式选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_read_mode :  1; /* RW, reset: 0x0, Hist读bin的模式选择\n0-在每一个eof，active寄存器update至shadow寄存器，同时将内部读指针。软件需要保证在本帧eof前读取完上帧结果，否则结果会被本帧数据覆盖。\n1-每个eof在REG_READ_DONE=1的时候，update至shadow寄存器，同时复位读指针。\nREG_READ_DONE=0的时候， shadow寄存器不进行update，也不复位读指针。 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_read_mode_t;
/**
  * @union       dpu_histogram_hist_read_done_t
  * @address     0x0068
  * @brief       HIST_READ_DONE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_read_done :  1; /* HSRW, reset: 0x0, 在REG_HIST_READ_MODE=1的情况下：\nREG_READ_DONE=1时，硬件在eof将update至shadow寄存器之后，将这个寄存器进行写低。\n软件需要在读取完结果数据后将该寄存器手动置1，硬件才会在下一个eof时更新结果。\n在REG_HIST_READ_MODE=0时，该寄存器没有作用。 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_read_done_t;
/**
  * @union       dpu_histogram_hist_binn_t
  * @address     0x006c
  * @brief       HIST_BINN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_binn  : 25; /* RO, reset: 0x0000000, 总计256组24bit的Bin，若还未统计过有效输入，读出结果可能为任意值。 */
        unsigned int reserved_0 :  7; /* NA, reserved */
    } reg;
} dpu_histogram_hist_binn_t;
/**
  * @union       dpu_histogram_hist_re_read_bin_t
  * @address     0x0070
  * @brief       HIST_RE_READ_BIN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_re_read_bin :  1; /* RW, reset: 0x0, 软件重新读取bin值，置1后BIN读指针将会保持REG_HIST_READ_BIN_BASE_ADDR中设置的值。需要软件重新置0后BIN读指针才会随读取自动递增。 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_re_read_bin_t;
/**
  * @union       dpu_histogram_hist_mode_t
  * @address     0x0074
  * @brief       HIST通道以及模式
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_chnl  :  1; /* RW, reset: 0x0, 0-A模式：仅统计加权值/最值（6bit时不支持该模式）\n1-B模式：统计加权值/最值和RGB三个通道。 */
        unsigned int hist_mode  :  1; /* RW, reset: 0x0, 1通道或者4通道中第4通道的处理方式\n0-最值方式统计\n1-权重方式统计 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_histogram_hist_mode_t;
/**
  * @union       dpu_histogram_hist_bit_depth_t
  * @address     0x0078
  * @brief       HIST bit深度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_bit_pos :  2; /* RW, reset: 0x0, HIST在PostPq位置时\n0-10bit\n1-8bit\n2-6bit\n其余位置，软件固定设置0（10bit） */
        unsigned int reserved_0   : 30; /* NA, reserved */
    } reg;
} dpu_histogram_hist_bit_depth_t;
/**
  * @union       dpu_histogram_hist_addr_t
  * @address     0x007c
  * @brief       HIST读取基地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_read_bin_base_addr : 10; /* RW, reset: 0x000, 软件可选择读取Bin的基地址值 */
        unsigned int reserved_0              : 22; /* NA, reserved */
    } reg;
} dpu_histogram_hist_addr_t;
/**
  * @union       dpu_histogram_hist_use_left_t
  * @address     0x0080
  * @brief       左右图
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_use_left :  1; /* RW, reset: 0x1, Hist在prepq时，需要选择统计左图还是右图。\n0 - 统计右图；\n1 - 统计左图。 */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_histogram_hist_use_left_t;
/**
  * @union       dpu_histogram_hist_roi_pq_pos_x_t
  * @address     0x0090
  * @brief       效果ROI列坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_pq_pos_x_bgn : 14; /* RW, reset: 0x0000, 效果ROI列起始点\n约束：起始点列坐标为PPC的整数倍 */
        unsigned int reserved_0            :  2; /* NA, Reserved */
        unsigned int hist_roi_pq_pos_x_end : 14; /* RW, reset: 0x0000, 效果ROI列结束点\n约束：总的统计列数为PPC的整数倍 */
        unsigned int reserved_1            :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_roi_pq_pos_x_t;
/**
  * @union       dpu_histogram_hist_roi_pq_pos_y_t
  * @address     0x0094
  * @brief       效果ROI行坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_pq_pos_y_bgn : 14; /* RW, reset: 0x0000, 效果ROI行起始点 */
        unsigned int reserved_0            :  2; /* NA, Reserved */
        unsigned int hist_roi_pq_pos_y_end : 14; /* RW, reset: 0x0000, 效果ROI行结束点 */
        unsigned int reserved_1            :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_roi_pq_pos_y_t;
/**
  * @union       dpu_histogram_hist_blk_pos_x_t
  * @address     0x00a0
  * @brief       block region列坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_blk_pos_x_bgn : 14; /* RW, reset: 0x0000, block region列起始点\n约束：起始点列坐标为PPC的整数倍 */
        unsigned int reserved_0         :  2; /* NA, Reserved */
        unsigned int hist_blk_pos_x_end : 14; /* RW, reset: 0x0000, block region列结束点\n约束：总的统计列数为PPC的整数倍 */
        unsigned int reserved_1         :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_blk_pos_x_t;
/**
  * @union       dpu_histogram_hist_blk_pos_y_t
  * @address     0x00a4
  * @brief       block region行坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_blk_pos_y_bgn : 14; /* RW, reset: 0x0000, block region行起始点 */
        unsigned int reserved_0         :  2; /* NA, Reserved */
        unsigned int hist_blk_pos_y_end : 14; /* RW, reset: 0x0000, block region行结束点 */
        unsigned int reserved_1         :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_blk_pos_y_t;
/**
  * @union       dpu_histogram_hist_roi_sec_pos_x_t
  * @address     0x00a8
  * @brief       安全ROI列坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_sec_pos_x_bgn : 14; /* RW, reset: 0x0000, 安全ROI列起始点\n约束：起始点列坐标为PPC的整数倍 */
        unsigned int reserved_0             :  2; /* NA, Reserved */
        unsigned int hist_roi_sec_pos_x_end : 14; /* RW, reset: 0x0000, 安全ROI列结束点\n约束：总的统计列数为PPC的整数倍 */
        unsigned int reserved_1             :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_roi_sec_pos_x_t;
/**
  * @union       dpu_histogram_hist_roi_sec_pos_y_t
  * @address     0x00ac
  * @brief       安全ROI行坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_roi_sec_pos_y_bgn : 14; /* RW, reset: 0x0000, 安全ROI行起始点 */
        unsigned int reserved_0             :  2; /* NA, Reserved */
        unsigned int hist_roi_sec_pos_y_end : 14; /* RW, reset: 0x0000, 安全ROI行结束点 */
        unsigned int reserved_1             :  2; /* NA, reserved */
    } reg;
} dpu_histogram_hist_roi_sec_pos_y_t;
/**
  * @union       dpu_histogram_hist_mode_wgt_coef01_t
  * @address     0x00b0
  * @brief       权重参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_mode_wgt_coef0 : 11; /* RW, reset: 0x100, 权重参数0 */
        unsigned int reserved_0          :  5; /* NA, Reserved */
        unsigned int hist_mode_wgt_coef1 : 11; /* RW, reset: 0x200, 权重参数1 */
        unsigned int reserved_1          :  5; /* NA, reserved */
    } reg;
} dpu_histogram_hist_mode_wgt_coef01_t;
/**
  * @union       dpu_histogram_hist_mode_wgt_coef2_t
  * @address     0x00b4
  * @brief       权重参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_mode_wgt_coef2 : 11; /* RW, reset: 0x100, 权重参数2 */
        unsigned int reserved_0          : 21; /* NA, reserved */
    } reg;
} dpu_histogram_hist_mode_wgt_coef2_t;


#endif /* __DPU_HISTOGRAM_REGIF_H__ */
