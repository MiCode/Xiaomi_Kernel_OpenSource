/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_tpg
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:26:07
 * author/date  : 2024.8.27/liuhongyu3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_TPG_REGIF_H__
#define __DPU_TPG_REGIF_H__

#define DPU_TPG_REG_DEFAULT_NS             0x0000
#define DPU_TPG_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT        0 /* reg_default_ns, W1P, 1 bit */
#define DPU_TPG_REG_DEFAULT_SE             0x0004
#define DPU_TPG_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT        0 /* reg_default_se, W1P, 1 bit */
#define DPU_TPG_RELOAD_EN_NS               0x000c
#define DPU_TPG_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT         0
#define DPU_TPG_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK          0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_TPG_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT         1
#define DPU_TPG_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK          0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_TPG_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT          2
#define DPU_TPG_RELOAD_EN_NS_SHADOW_READ_EN_MASK           0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_TPG_RELOAD_EN_SE               0x0010
#define DPU_TPG_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT      0
#define DPU_TPG_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK       0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_TPG_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT      1
#define DPU_TPG_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK       0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_TPG_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT       2
#define DPU_TPG_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK        0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_TPG_FORCE_PULSE                0x0014
#define DPU_TPG_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT       0 /* force_update_pulse, W1P, 1 bit */
#define DPU_TPG_FORCE_PULSE_SE             0x0018
#define DPU_TPG_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT 0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_TPG_SECU_EN                    0x001c
#define DPU_TPG_SECU_EN_SECU_EN_SHIFT                      0
#define DPU_TPG_SECU_EN_SECU_EN_MASK                       0x00000001 /* secu_en, RW, 1 bit */
#define DPU_TPG_TPG_EN                     0x0040
#define DPU_TPG_TPG_EN_ENABLE_SHIFT                        0
#define DPU_TPG_TPG_EN_ENABLE_MASK                         0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_TPG_BLANK_CYCLE                0x0048
#define DPU_TPG_BLANK_CYCLE_START_DELAY_SHIFT              0
#define DPU_TPG_BLANK_CYCLE_START_DELAY_MASK               0x000003ff /* START_DELAY, RW, 10 bit */
#define DPU_TPG_BLANK_CYCLE_H_BLANK_SHIFT                  11
#define DPU_TPG_BLANK_CYCLE_H_BLANK_MASK                   0x003ff800 /* H_BLANK, RW, 11 bit */
#define DPU_TPG_PATTERN_MODE               0x0050
#define DPU_TPG_PATTERN_MODE_PATTERN_MODE_SHIFT            0
#define DPU_TPG_PATTERN_MODE_PATTERN_MODE_MASK             0x00000007 /* PATTERN_MODE, RW, 3 bit */
#define DPU_TPG_TPG_OUTSIZE                0x0054
#define DPU_TPG_TPG_OUTSIZE_IMAGE_WIDTH_SHIFT              0
#define DPU_TPG_TPG_OUTSIZE_IMAGE_WIDTH_MASK               0x00001fff /* IMAGE_WIDTH, RW, 13 bit */
#define DPU_TPG_TPG_OUTSIZE_IMAGE_HEIGHT_SHIFT             16
#define DPU_TPG_TPG_OUTSIZE_IMAGE_HEIGHT_MASK              0x1fff0000 /* IMAGE_HEIGHT, RW, 13 bit */
#define DPU_TPG_TPG_VALUE                  0x0058
#define DPU_TPG_TPG_VALUE_START_VALUE_SHIFT                0
#define DPU_TPG_TPG_VALUE_START_VALUE_MASK                 0x000003ff /* START_VALUE, RW, 10 bit */
#define DPU_TPG_TPG_VALUE_END_VALUE_SHIFT                  16
#define DPU_TPG_TPG_VALUE_END_VALUE_MASK                   0x03ff0000 /* END_VALUE, RW, 10 bit */
#define DPU_TPG_TPG_STEP_SIZE              0x005c
#define DPU_TPG_TPG_STEP_SIZE_HORI_STEP_SIZE_SHIFT         0
#define DPU_TPG_TPG_STEP_SIZE_HORI_STEP_SIZE_MASK          0x000007ff /* HORI_STEP_SIZE, RW, 11 bit */
#define DPU_TPG_TPG_STEP_SIZE_VERT_STEP_SIZE_SHIFT         16
#define DPU_TPG_TPG_STEP_SIZE_VERT_STEP_SIZE_MASK          0x07ff0000 /* VERT_STEP_SIZE, RW, 11 bit */
#define DPU_TPG_TPG_REPEAT_NUM             0x0060
#define DPU_TPG_TPG_REPEAT_NUM_HORI_REPEAT_NUM_SHIFT       0
#define DPU_TPG_TPG_REPEAT_NUM_HORI_REPEAT_NUM_MASK        0x000003ff /* HORI_REPEAT_NUM, RW, 10 bit */
#define DPU_TPG_TPG_REPEAT_NUM_VERT_REPEAT_NUM_SHIFT       16
#define DPU_TPG_TPG_REPEAT_NUM_VERT_REPEAT_NUM_MASK        0x01ff0000 /* VERT_REPEAT_NUM, RW, 9 bit */
#define DPU_TPG_TPG_COLOR                  0x0064
#define DPU_TPG_TPG_COLOR_COLOR_SHIFT                      0
#define DPU_TPG_TPG_COLOR_COLOR_MASK                       0x3fffffff /* COLOR, RW, 30 bit */
#define DPU_TPG_TPG_FRM_NUM                0x0068
#define DPU_TPG_TPG_FRM_NUM_FRM_NUM_SHIFT                  0
#define DPU_TPG_TPG_FRM_NUM_FRM_NUM_MASK                   0x00000003 /* FRM_NUM, RW, 2 bit */
#define DPU_TPG_TPG_ALPHA                  0x006c
#define DPU_TPG_TPG_ALPHA_ALPHA_VALUE_SHIFT                0
#define DPU_TPG_TPG_ALPHA_ALPHA_VALUE_MASK                 0x000000ff /* ALPHA_VALUE, RW, 8 bit */
#define DPU_TPG_TPG_ALPHA_ALPHA_TYPE_SHIFT                 8
#define DPU_TPG_TPG_ALPHA_ALPHA_TYPE_MASK                  0x00000100 /* ALPHA_TYPE, RW, 1 bit */
#define DPU_TPG_TPG_SWITCH                 0x0070
#define DPU_TPG_TPG_SWITCH_SWITCH_MODE_SHIFT               0
#define DPU_TPG_TPG_SWITCH_SWITCH_MODE_MASK                0x00000001 /* SWITCH_MODE, RW, 1 bit */
#define DPU_TPG_TPG_SWITCH_SWITCH_CHANNEL_SHIFT            1
#define DPU_TPG_TPG_SWITCH_SWITCH_CHANNEL_MASK             0x00000006 /* SWITCH_CHANNEL, RW, 2 bit */
#define DPU_TPG_TPG_BIT_DEPTH              0x0074
#define DPU_TPG_TPG_BIT_DEPTH_BIT_DEPTH_SHIFT              0
#define DPU_TPG_TPG_BIT_DEPTH_BIT_DEPTH_MASK               0x00000003 /* BIT_DEPTH, RW, 2 bit */
#define DPU_TPG_TPG_CHESSBOARD_SIZE        0x0078
#define DPU_TPG_TPG_CHESSBOARD_SIZE_CHESSBOARD_HEIGHT_SHIFT 0
#define DPU_TPG_TPG_CHESSBOARD_SIZE_CHESSBOARD_HEIGHT_MASK  0x000003ff /* CHESSBOARD_HEIGHT, RW, 10 bit */
#define DPU_TPG_TPG_CHESSBOARD_SIZE_CHESSBOARD_WIDTH_SHIFT 10
#define DPU_TPG_TPG_CHESSBOARD_SIZE_CHESSBOARD_WIDTH_MASK  0x000ffc00 /* CHESSBOARD_WIDTH, RW, 10 bit */



/**
  * @union       dpu_tpg_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_tpg_reg_default_ns_t;
/**
  * @union       dpu_tpg_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_tpg_reg_default_se_t;
/**
  * @union       dpu_tpg_reload_en_ns_t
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
} dpu_tpg_reload_en_ns_t;
/**
  * @union       dpu_tpg_reload_en_se_t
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
} dpu_tpg_reload_en_se_t;
/**
  * @union       dpu_tpg_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_tpg_force_pulse_t;
/**
  * @union       dpu_tpg_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_tpg_force_pulse_se_t;
/**
  * @union       dpu_tpg_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tpg_secu_en_t;
/**
  * @union       dpu_tpg_tpg_en_t
  * @address     0x0040
  * @brief       TPG IP 开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, testpattern开启使能 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_en_t;
/**
  * @union       dpu_tpg_blank_cycle_t
  * @address     0x0048
  * @brief       blank区间参数控制
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int start_delay : 10; /* RW, reset: 0x000, i_start之后，delay多少拍输出有效数据 */
        unsigned int reserved_0  :  1; /* NA, Reserved */
        unsigned int h_blank     : 11; /* RW, reset: 0x000, 针对后级模块，表示在一行图像结束，一行的结束到下一行的开始插入的cycle数。 */
        unsigned int reserved_1  : 10; /* NA, reserved */
    } reg;
} dpu_tpg_blank_cycle_t;
/**
  * @union       dpu_tpg_pattern_mode_t
  * @address     0x0050
  * @brief       TPG MODE选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pattern_mode :  3; /* RW, reset: 0x3, TPG_mode选择\n0-Ramp pattern 0\n1-Ramp pattern 1\n2-Solid color\n3-Checker board\n4-100% color bar\n5-75% color bar\n6-TestPatternMode之间的切换\n7-某一帧的静态Pattern图像的移动 */
        unsigned int reserved_0   : 29; /* NA, reserved */
    } reg;
} dpu_tpg_pattern_mode_t;
/**
  * @union       dpu_tpg_tpg_outsize_t
  * @address     0x0054
  * @brief       图像分辨率
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int image_width  : 13; /* RW, reset: 0x0780, 输出图像宽度 */
        unsigned int reserved_0   :  3; /* NA, Reserved */
        unsigned int image_height : 13; /* RW, reset: 0x0438, 输出图像高度 */
        unsigned int reserved_1   :  3; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_outsize_t;
/**
  * @union       dpu_tpg_tpg_value_t
  * @address     0x0058
  * @brief       图像始末灰度值配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int start_value : 10; /* RW, reset: 0x000, 初始灰度值 */
        unsigned int reserved_0  :  6; /* NA, Reserved */
        unsigned int end_value   : 10; /* RW, reset: 0x3ff, 截止灰度值 */
        unsigned int reserved_1  :  6; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_value_t;
/**
  * @union       dpu_tpg_tpg_step_size_t
  * @address     0x005c
  * @brief       步进值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hori_step_size : 11; /* RW, reset: 0x001, 水平灰度递增步长，有符号数据。\n在Ramp pattern 0下：行方向上：以2^repeat_num个像素为单元按照2^n进行步进，n= Horizontal_repeat_num。\n其余Ramp pattern下：行方向上：单元像素值递增的大小 */
        unsigned int reserved_0     :  5; /* NA, Reserved */
        unsigned int vert_step_size : 11; /* RW, reset: 0x001, 垂直灰度递增步长\n列方向上同Horizontal_step_size */
        unsigned int reserved_1     :  5; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_step_size_t;
/**
  * @union       dpu_tpg_tpg_repeat_num_t
  * @address     0x0060
  * @brief       单像素重复次数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hori_repeat_num : 10; /* RW, reset: 0x001, 水平灰度循环次数。\n在Ramp pattern 0下：以2^n个pixel为单位进行循环， n=Horizontal_repeat_num。\n其余Ramp pattern下：行方向上：每个像素值循环的次数 */
        unsigned int reserved_0      :  6; /* NA, Reserved */
        unsigned int vert_repeat_num :  9; /* RW, reset: 0x001, 垂直灰度循环次数\n列方向上同Horizontal_repeat_num\n列方向上无约束条件 */
        unsigned int reserved_1      :  7; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_repeat_num_t;
/**
  * @union       dpu_tpg_tpg_color_t
  * @address     0x0064
  * @brief       纯图色彩
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int color      : 30; /* RW, reset: 0x000003ff, 颜色配置:\n[29:20] - -R通道；\n[19:10] -- G通道；\n[9:0] -- B通道。 */
        unsigned int reserved_0 :  2; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_color_t;
/**
  * @union       dpu_tpg_tpg_frm_num_t
  * @address     0x0068
  * @brief       动图切换频频次
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int frm_num    :  2; /* RW, reset: 0x1, 动图切换频次\n以2^ Frm_num为单位进行帧间移动 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_frm_num_t;
/**
  * @union       dpu_tpg_tpg_alpha_t
  * @address     0x006c
  * @brief       A通道配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int alpha_value :  8; /* RW, reset: 0x00, 0-Alpha通道的值等于b通道的值\n1-Alpha通道值由寄存器进行配置 */
        unsigned int alpha_type  :  1; /* RW, reset: 0x0, 配置alpha通道数值 */
        unsigned int reserved_0  : 23; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_alpha_t;
/**
  * @union       dpu_tpg_tpg_switch_t
  * @address     0x0070
  * @brief       通道选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int switch_mode    :  1; /* RW, reset: 0x0, 针对于pattern7动图,\n0-灰度图进行动图移位\n1-彩图进行颜色递增 */
        unsigned int switch_channel :  2; /* RW, reset: 0x0, 针对于pattern7动图的mode1彩图，对RGB三个通道进行选择，对选定的通道进行色彩递增 */
        unsigned int reserved_0     : 29; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_switch_t;
/**
  * @union       dpu_tpg_tpg_bit_depth_t
  * @address     0x0074
  * @brief       BIT深度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bit_depth  :  2; /* RW, reset: 0x0, 有效数据Bit\n0-10bit\n1-8bit\n2-6bit */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_bit_depth_t;
/**
  * @union       dpu_tpg_tpg_chessboard_size_t
  * @address     0x0078
  * @brief       棋盘格尺寸
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int chessboard_height : 10; /* RW, reset: 0x080, 棋盘格高度 */
        unsigned int chessboard_width  : 10; /* RW, reset: 0x080, 棋盘格宽度，PPC的整数倍 */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tpg_tpg_chessboard_size_t;


#endif /* __DPU_TPG_REGIF_H__ */
