/*
 * Copyright (C) 2022-2023, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_demura
 *
 * ToolsVersion : reggen v2.0.1 (2024-07-30) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-09-07 14:03:06
 * author/date  : 2024.8.28/maxinhua
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef DPU_DEMURA_REGIF_H
#define DPU_DEMURA_REGIF_H

#define DPU_DEMURA_REG_DEFAULT_NS           0x0000
#define DPU_DEMURA_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT            0 /*reg_default_ns 1bit*/
#define DPU_DEMURA_RELOAD_EN_NS             0x000c
#define DPU_DEMURA_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT             0
#define DPU_DEMURA_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK              0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DEMURA_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT             1
#define DPU_DEMURA_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK              0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DEMURA_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT              2
#define DPU_DEMURA_RELOAD_EN_NS_SHADOW_READ_EN_MASK               0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DEMURA_FORCE_PULSE              0x0014
#define DPU_DEMURA_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT           0 /*force_update_pulse 1bit*/
#define DPU_DEMURA_DEMURA_ENABLE            0x0040
#define DPU_DEMURA_DEMURA_ENABLE_ENABLE_SHIFT                     0
#define DPU_DEMURA_DEMURA_ENABLE_ENABLE_MASK                      0x00000001 /* enable, RW, 1 bit */
#define DPU_DEMURA_DEMURA_SIZE              0x0044
#define DPU_DEMURA_DEMURA_SIZE_IMG_HEIGHT_SHIFT                   0
#define DPU_DEMURA_DEMURA_SIZE_IMG_HEIGHT_MASK                    0x00001fff /* img_height, RW, 13 bit */
#define DPU_DEMURA_DEMURA_SIZE_IMG_HEIGHT_LENGTH                  13
#define DPU_DEMURA_DEMURA_SIZE_IMG_WIDTH_SHIFT                    16
#define DPU_DEMURA_DEMURA_SIZE_IMG_WIDTH_MASK                     0x0fff0000 /* img_width, RW, 12 bit */
#define DPU_DEMURA_DEMURA_SIZE_IMG_WIDTH_LENGTH                   12
#define DPU_DEMURA_DEMURA_CTRL              0x0048
#define DPU_DEMURA_DEMURA_CTRL_OFFSET_LAYER_SHIFT                 0
#define DPU_DEMURA_DEMURA_CTRL_OFFSET_LAYER_MASK                  0x00000007 /* offset_layer, RW, 3 bit */
#define DPU_DEMURA_DEMURA_CTRL_OFFSETDATA_PRECISION_SEL_SHIFT     4
#define DPU_DEMURA_DEMURA_CTRL_OFFSETDATA_PRECISION_SEL_MASK      0x00000010 /* offsetdata_precision_sel, RW, 1 bit */
#define DPU_DEMURA_DEMURA_CTRL_GRAY_GAIN_RANGE_SHIFT              8
#define DPU_DEMURA_DEMURA_CTRL_GRAY_GAIN_RANGE_MASK               0x00000100 /* gray_gain_range, RW, 1 bit */
#define DPU_DEMURA_DEMURA_CTRL_DYNAMIC_GAIN_RANGE_SHIFT           12
#define DPU_DEMURA_DEMURA_CTRL_DYNAMIC_GAIN_RANGE_MASK            0x00001000 /* dynamic_gain_range, RW, 1 bit */
#define DPU_DEMURA_DEMURA_CTRL_REDUCE_DATA_SHIFT                  16
#define DPU_DEMURA_DEMURA_CTRL_REDUCE_DATA_MASK                   0x0fff0000 /* reduce_data, RW, 12 bit */
#define DPU_DEMURA_DYNAMIC_GAIN             0x00e4
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_R_SHIFT              0
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_R_MASK               0x000000ff /* dynamic_gain_r, RW, 8 bit */
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_G_SHIFT              8
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_G_MASK               0x0000ff00 /* dynamic_gain_g, RW, 8 bit */
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_B_SHIFT              16
#define DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_B_MASK               0x00ff0000 /* dynamic_gain_b, RW, 8 bit */
#define DPU_DEMURA_TIMEOUT_TIME             0x00e8


/* part 'GL_NODE' declare --> */
#define GL_NODE_BASE_0  0x4c
#define GL_NODE_BASE_1  0x50
#define GL_NODE_BASE_2  0x54
#define GL_NODE_BASE_3  0x58
#define GL_NODE_BASE_4  0x5c
#define GL_NODE_BASE_5  0x60
/* part 'GL_NODE' defines */
#define DPU_DEMURA_GL_NODE_4(base)            base + 0x00
#define DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_DIFF_COEF_4_SHIFT 0
#define DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_DIFF_COEF_4_MASK  0x0000ffff /* array_glnode_diff_coef_4, RW, 16 bit */
#define DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_4_SHIFT          16
#define DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_4_MASK           0x0fff0000 /* array_glnode_4, RW, 12 bit */
/* <--- part 'GL_NODE' declare */

/* part 'GRAY_NODE' declare --> */
#define GRAY_NODE_BASE_0   0x64
#define GRAY_NODE_BASE_1   0x68
#define GRAY_NODE_BASE_2   0x6c
#define GRAY_NODE_BASE_3   0x70
#define GRAY_NODE_BASE_4   0x74
#define GRAY_NODE_BASE_5   0x78
#define GRAY_NODE_BASE_6   0x7c
#define GRAY_NODE_BASE_7   0x80
#define GRAY_NODE_BASE_8   0x84
#define GRAY_NODE_BASE_9   0x88
#define GRAY_NODE_BASE_10  0x8c
#define GRAY_NODE_BASE_11  0x90
#define GRAY_NODE_BASE_12  0x94
#define GRAY_NODE_BASE_13  0x98
#define GRAY_NODE_BASE_14  0x9c
#define GRAY_NODE_BASE_15  0xa0
/* part 'GRAY_NODE' defines */
#define DPU_DEMURA_GRAY_NODE_3(base)            base + 0x00
#define DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_DIFF_COEF_3_SHIFT 0
#define DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_DIFF_COEF_3_MASK  0x0000ffff /* array_gray_node_diff_coef_3, RW, 16 bit */
#define DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_3_SHIFT          16
#define DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_3_MASK           0x0fff0000 /* array_gray_node_3, RW, 12 bit */
/* <--- part 'GRAY_NODE' declare */

/* part 'GRAY_GAIN' declare --> */
#define GRAY_GAIN_BASE_0   0xa4
#define GRAY_GAIN_BASE_1   0xa8
#define GRAY_GAIN_BASE_2   0xac
#define GRAY_GAIN_BASE_3   0xb0
#define GRAY_GAIN_BASE_4   0xb4
#define GRAY_GAIN_BASE_5   0xb8
#define GRAY_GAIN_BASE_6   0xbc
#define GRAY_GAIN_BASE_7   0xc0
#define GRAY_GAIN_BASE_8   0xc4
#define GRAY_GAIN_BASE_9   0xc8
#define GRAY_GAIN_BASE_10  0xcc
#define GRAY_GAIN_BASE_11  0xd0
#define GRAY_GAIN_BASE_12  0xd4
#define GRAY_GAIN_BASE_13  0xd8
#define GRAY_GAIN_BASE_14  0xdc
#define GRAY_GAIN_BASE_15  0xe0
/* part 'GRAY_GAIN' defines */
#define DPU_DEMURA_GRAY_GAIN_1(base)            base + 0x00
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_R_1_SHIFT 0
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_R_1_MASK  0x000000ff /* array_gray_gain_r_1, RW, 8 bit */
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_G_1_SHIFT 8
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_G_1_MASK  0x0000ff00 /* array_gray_gain_g_1, RW, 8 bit */
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_B_1_SHIFT 16
#define DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_B_1_MASK  0x00ff0000 /* array_gray_gain_b_1, RW, 8 bit */
/* <--- part 'GRAY_GAIN' declare */


/**
  * @union       dpu_demura_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_demura_reg_default_ns_t;
/**
  * @union       dpu_demura_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器； 1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_demura_reload_en_ns_t;
/**
  * @union       dpu_demura_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_demura_force_pulse_t;
/**
  * @union       dpu_demura_demura_enable_t
  * @address     0x0040
  * @brief       demura IP 开关使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, demura_enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_demura_demura_enable_t;
/**
  * @union       dpu_demura_demura_size_t
  * @address     0x0044
  * @brief       demura 图像大小配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int img_height : 13; /* RW, reset: 0x0960,  */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int img_width  : 12; /* RW, reset: 0x438,  */
        unsigned int reserved_1 :  4; /* NA, reserved */
    } reg;
} dpu_demura_demura_size_t;
/**
  * @union       dpu_demura_demura_ctrl_t
  * @address     0x0048
  * @brief       demura 计算参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int offset_layer             :  3; /* RW, reset: 0x6, 补偿值层数 */
        unsigned int reserved_0               :  1; /* NA, Reserved */
        unsigned int offsetdata_precision_sel :  1; /* RW, reset: 0x0, offset补偿值的范围；由终端提供 */
        unsigned int reserved_1               :  3; /* NA, Reserved */
        unsigned int gray_gain_range          :  1; /* RW, reset: 0x0, gray_gain的范围，由终端提供 */
        unsigned int reserved_2               :  3; /* NA, Reserved */
        unsigned int dynamic_gain_range       :  1; /* RW, reset: 0x0, dynamic_gain的范围，由终端提供 */
        unsigned int reserved_3               :  3; /* NA, Reserved */
        unsigned int reduce_data              : 12; /* RW, reset: 0x000, 输入像素remap值 */
        unsigned int reserved_4               :  4; /* NA, reserved */
    } reg;
} dpu_demura_demura_ctrl_t;
/**
  * @union       dpu_demura_dynamic_gain_t
  * @address     0x00e4
  * @brief       dynamic_gain 补偿值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dynamic_gain_r :  8; /* RW, reset: 0x20,  */
        unsigned int dynamic_gain_g :  8; /* RW, reset: 0x20,  */
        unsigned int dynamic_gain_b :  8; /* RW, reset: 0x20,  */
        unsigned int reserved_0     :  8; /* NA, reserved */
    } reg;
} dpu_demura_dynamic_gain_t;
/**
  * @union       dpu_demura_timeout_time_t
  * @address     0x00e8
  * @brief       offset数据超时等待时间，指示因offset数据延迟的总cyc数，超过该值会报中断
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int timeout_cnt : 32; /* RW, reset: 0x0000ffff,  */
    } reg;
} dpu_demura_timeout_time_t;

/*part 'GL_NODE' start --> */
/**
  * @union       dpu_demura_gl_node_0_t
  * @address     0x004c
  * @brief       offset灰阶值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_glnode_diff_coef_0 : 16; /* RW, reset: 0x00f2, 相邻灰阶插值的倒数，由终端提供； n!=0 :array_glnode_diff_coef[n] =1/(array_glnode[n] -array_glnode[n-1]); n=0 :array_glnode_diff_coef[n] =1/(array_glnode[n] -0); */
        unsigned int array_glnode_0           : 12; /* RW, reset: 0x10f, offset补偿值所处灰阶，至多6层； 由终端提供，相邻层数灰阶差值需在2以上 */
        unsigned int reserved_0               :  4; /* NA, reserved */
    } reg;
} dpu_demura_gl_node_0_t;
/*<-- part 'GL_NODE' end*/

/*part 'GRAY_NODE' start --> */
/**
  * @union       dpu_demura_gray_node_0_t
  * @address     0x0064
  * @brief       gray_gain灰阶值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_gray_node_diff_coef_0 : 16; /* RW, reset: 0x0555, 相邻灰阶插值的倒数，由终端提供； n!=16:array_gray_node_diff_coef[n] =1/(array_gray_node[n+1] -array_gray_node[n]); n=16 :固定为0，冗余配置； */
        unsigned int array_gray_node_0           : 12; /* RW, reset: 0x00f, gray_gain补偿值所处灰阶，固定16层； 由终端提供，相邻层数灰阶差值需在2以上 */
        unsigned int reserved_0                  :  4; /* NA, reserved */
    } reg;
} dpu_demura_gray_node_0_t;
/*<-- part 'GRAY_NODE' end*/

/*part 'GRAY_GAIN' start --> */
/**
  * @union       dpu_demura_gray_gain_0_t
  * @address     0x00a4
  * @brief       gray_gain 补偿值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_gray_gain_r_0 :  8; /* RW, reset: 0x20,  */
        unsigned int array_gray_gain_g_0 :  8; /* RW, reset: 0x20,  */
        unsigned int array_gray_gain_b_0 :  8; /* RW, reset: 0x20, gray层在所处灰阶层的补偿值，固定16个 */
        unsigned int reserved_0          :  8; /* NA, reserved */
    } reg;
} dpu_demura_gray_gain_0_t;
/*<-- part 'GRAY_GAIN' end*/

#endif /* DPU_DEMURA_REGIF_H */
