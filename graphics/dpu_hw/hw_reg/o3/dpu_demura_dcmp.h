/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_demura_dcmp
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 512Byte
 * GenerateDate : 2024-12-19 19:24:11
 * author/date  : 2024.8.28/maxinhua
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_DEMURA_DCMP_REGIF_H__
#define __DPU_DEMURA_DCMP_REGIF_H__

#define DPU_DEMURA_DCMP_REG_DEFAULT_NS                0x0000
#define DPU_DEMURA_DCMP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT         0 /* reg_default_ns, W1P, 1 bit */
#define DPU_DEMURA_DCMP_RELOAD_EN_NS                  0x000c
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT          0
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK           0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT          1
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK           0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT           2
#define DPU_DEMURA_DCMP_RELOAD_EN_NS_SHADOW_READ_EN_MASK            0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DEMURA_DCMP_FORCE_PULSE                   0x0014
#define DPU_DEMURA_DCMP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT        0 /* force_update_pulse, W1P, 1 bit */
#define DPU_DEMURA_DCMP_DCMP_ENABLE                   0x0040
#define DPU_DEMURA_DCMP_DCMP_ENABLE_ENABLE_SHIFT                    0
#define DPU_DEMURA_DCMP_DCMP_ENABLE_ENABLE_MASK                     0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_DEMURA_DCMP_DCMP_FRAME                    0x0044
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_HGT_SHIFT                    0
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_HGT_MASK                     0x00001fff /* frm_hgt, RW, 13 bit */
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_HGT_LENGTH                   11
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_WTH_SHIFT                    16
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_WTH_MASK                     0x07ff0000 /* frm_wth, RW, 11 bit */
#define DPU_DEMURA_DCMP_DCMP_FRAME_FRM_WTH_LENGTH                   11
#define DPU_DEMURA_DCMP_DCMP_COMMON                   0x0048
#define DPU_DEMURA_DCMP_DCMP_COMMON_BLOCK_SIZE_SHIFT                0
#define DPU_DEMURA_DCMP_DCMP_COMMON_BLOCK_SIZE_MASK                 0x00000003 /* block_size, RW, 2 bit */
#define DPU_DEMURA_DCMP_DCMP_COMMON_INPUT_LAYERS_SHIFT              8
#define DPU_DEMURA_DCMP_DCMP_COMMON_INPUT_LAYERS_MASK               0x00000700 /* input_layers, RW, 3 bit */
#define DPU_DEMURA_DCMP_DCMP_CU_BIT                   0x004c
#define DPU_DEMURA_DCMP_DCMP_CU_BIT_CU_TAR_BITS_SHIFT               0
#define DPU_DEMURA_DCMP_DCMP_CU_BIT_CU_TAR_BITS_MASK                0x0003ffff /* cu_tar_bits, RW, 18 bit */
#define DPU_DEMURA_DCMP_DCMP_TIME_CNT                 0x0140
#define DPU_DEMURA_DCMP_DCMP_DEBUG0                   0x0144


/* part 'DCMP_CMP0' declare --> */
#define DCMP_CMP0_BASE_0   0x50
#define DCMP_CMP0_BASE_1   0x54
#define DCMP_CMP0_BASE_2   0x58
#define DCMP_CMP0_BASE_3   0x5c
#define DCMP_CMP0_BASE_4   0x60
#define DCMP_CMP0_BASE_5   0x64
#define DCMP_CMP0_BASE_6   0x68
#define DCMP_CMP0_BASE_7   0x6c
#define DCMP_CMP0_BASE_8   0x70
#define DCMP_CMP0_BASE_9   0x74
#define DCMP_CMP0_BASE_10  0x78
#define DCMP_CMP0_BASE_11  0x7c
#define DCMP_CMP0_BASE_12  0x80
#define DCMP_CMP0_BASE_13  0x84
#define DCMP_CMP0_BASE_14  0x88
#define DCMP_CMP0_BASE_15  0x8c
#define DCMP_CMP0_BASE_16  0x90
#define DCMP_CMP0_BASE_17  0x94
/* part 'DCMP_CMP0' defines */
#define DPU_DEMURA_DCMP_DCMP_CMP0_4(base)                 base + 0x00
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_SHORT_GLB_K_4_SHIFT     0
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_SHORT_GLB_K_4_MASK      0x0000000f /* array_short_glb_k_4, RW, 4 bit */
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_LONG_GLB_K_4_SHIFT      4
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_LONG_GLB_K_4_MASK       0x000000f0 /* array_long_glb_k_4, RW, 4 bit */
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_2_DE_4_SHIFT 8
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_2_DE_4_MASK  0x00000f00 /* array_pred_offset_2_de_4, RW, 4 bit */
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_3_DE_4_SHIFT 12
#define DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_3_DE_4_MASK  0x0000f000 /* array_pred_offset_3_de_4, RW, 4 bit */
/* <--- part 'DCMP_CMP0' declare */

/* part 'DCMP_CMP1' declare --> */
#define DCMP_CMP1_BASE_0   0x9c
#define DCMP_CMP1_BASE_1   0xa0
#define DCMP_CMP1_BASE_2   0xa4
#define DCMP_CMP1_BASE_3   0xa8
#define DCMP_CMP1_BASE_4   0xac
#define DCMP_CMP1_BASE_5   0xb0
#define DCMP_CMP1_BASE_6   0xb4
#define DCMP_CMP1_BASE_7   0xb8
#define DCMP_CMP1_BASE_8   0xbc
#define DCMP_CMP1_BASE_9   0xc0
#define DCMP_CMP1_BASE_10  0xc4
#define DCMP_CMP1_BASE_11  0xc8
#define DCMP_CMP1_BASE_12  0xcc
#define DCMP_CMP1_BASE_13  0xd0
#define DCMP_CMP1_BASE_14  0xd4
#define DCMP_CMP1_BASE_15  0xd8
#define DCMP_CMP1_BASE_16  0xdc
#define DCMP_CMP1_BASE_17  0xe0
/* part 'DCMP_CMP1' defines */
#define DPU_DEMURA_DCMP_DCMP_CMP1_5(base)                 base + 0x00
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_SHIFT   0
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_MASK    0x000003ff /* array_pred_offset_1_5, RW, 10 bit */
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_2_NU_5_SHIFT 10
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_2_NU_5_MASK  0x000ffc00 /* array_pred_offset_2_nu_5, RW, 10 bit */
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_3_NU_5_SHIFT 20
#define DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_3_NU_5_MASK  0x3ff00000 /* array_pred_offset_3_nu_5, RW, 10 bit */
/* <--- part 'DCMP_CMP1' declare */

/* part 'DCMP_CMP2' declare --> */
#define DCMP_CMP2_BASE_0   0xe8
#define DCMP_CMP2_BASE_1   0xec
#define DCMP_CMP2_BASE_2   0xf0
#define DCMP_CMP2_BASE_3   0xf4
#define DCMP_CMP2_BASE_4   0xf8
#define DCMP_CMP2_BASE_5   0xfc
#define DCMP_CMP2_BASE_6   0x100
#define DCMP_CMP2_BASE_7   0x104
#define DCMP_CMP2_BASE_8   0x108
#define DCMP_CMP2_BASE_9   0x10c
#define DCMP_CMP2_BASE_10  0x110
#define DCMP_CMP2_BASE_11  0x114
#define DCMP_CMP2_BASE_12  0x118
#define DCMP_CMP2_BASE_13  0x11c
#define DCMP_CMP2_BASE_14  0x120
#define DCMP_CMP2_BASE_15  0x124
#define DCMP_CMP2_BASE_16  0x128
#define DCMP_CMP2_BASE_17  0x12c
/* part 'DCMP_CMP2' defines */
#define DPU_DEMURA_DCMP_DCMP_CMP2_5(base)                 base + 0x00
#define DPU_DEMURA_DCMP_DCMP_CMP2_5_ARRAY_PRED_OFFSET_0_5_SHIFT 0
#define DPU_DEMURA_DCMP_DCMP_CMP2_5_ARRAY_PRED_OFFSET_0_5_MASK  0x000003ff /* array_pred_offset_0_5, RW, 10 bit */
/* <--- part 'DCMP_CMP2' declare */


/**
  * @union       dpu_demura_dcmp_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_reg_default_ns_t;
/**
  * @union       dpu_demura_dcmp_reload_en_ns_t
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
} dpu_demura_dcmp_reload_en_ns_t;
/**
  * @union       dpu_demura_dcmp_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_force_pulse_t;
/**
  * @union       dpu_demura_dcmp_dcmp_enable_t
  * @address     0x0040
  * @brief       DCMP IP 开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, DCMP 开启使能，与demuraIP同开同关 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_enable_t;
/**
  * @union       dpu_demura_dcmp_dcmp_frame_t
  * @address     0x0044
  * @brief       DCMP 图像配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int frm_hgt    : 13; /* RW, reset: 0x0960, DCMP输入码流高度 */
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int frm_wth    : 11; /* RW, reset: 0x438, DCMP输入码流宽度 */
        unsigned int reserved_1 :  5; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_frame_t;
/**
  * @union       dpu_demura_dcmp_dcmp_common_t
  * @address     0x0048
  * @brief       DCMP 码流参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_size   :  2; /* RW, reset: 0x0, demura block 设置：\n0b00: 1*1\n0b01: 1*2\n0b10: 2*1\n0b11: 2*2 */
        unsigned int reserved_0   :  6; /* NA, Reserved */
        unsigned int input_layers :  3; /* RW, reset: 0x6, 输入码流层数，配置区间2-6 */
        unsigned int reserved_1   : 21; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_common_t;
/**
  * @union       dpu_demura_dcmp_dcmp_cu_bit_t
  * @address     0x004c
  * @brief       DCMP 行级码流长度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cu_tar_bits : 18; /* RW, reset: 0x04c00, 单行压缩bit数，具体配置规则见算法文档描述 */
        unsigned int reserved_0  : 14; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_cu_bit_t;
/**
  * @union       dpu_demura_dcmp_dcmp_time_cnt_t
  * @address     0x0140
  * @brief       timeout cnt配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int timeout_cnt : 32; /* RW, reset: 0xffffffff, 指示输入码流vld未输入影响dcmp解码性能计数器上限值 */
    } reg;
} dpu_demura_dcmp_dcmp_time_cnt_t;
/**
  * @union       dpu_demura_dcmp_dcmp_debug0_t
  * @address     0x0144
  * @brief       DEBUG  RO 寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dcmp_sta0  : 32; /* RO, reset: 0x1f815402, dcmp debug寄存器\n[31] reserved  \n[30] o_dcmp_input_timeout  输入码流超时中断\n[29] cluster_ram_out_sel  cluster 码流 ram 输出的pingpang选择\n[28:26] cluster_ram_dec_sel  cluster 码流 ram 译码的pingpang选择\n[26:21] mb_cluster_demux_rdy  cluster码流分发到6个译码通道码流 rdy\n[20:15] mb_cluster_demux_vld  cluster码流分发到6个译码通道码流 vld\n[14] label_ram_rd_sel  label 码流ram  输出 的pingpang选择\n[13] label_ram_dec_sel  label 码流ram  译码 的pingpang选择\n[12] mb_cluster_rdy  行级码流分发到cluster 的rdy\n[11] mb_cluster_vld  行级码流分发到cluater 的vld\n[12] mb_label_rdy  行级码流分发到label 的rdy\n[11] mb_label_vld  行级码流分发到label 的vld\n[10] cu_bs_rdy  行级码流 rdy\n[9:5] dec_state  dcmp 状态机\n[4] dcmp_core_busy  dcmp 模块工作状态\n[3] i_offset_ready  offset 数据ready\n[2] o_offset_valid  offset 数据valid\n[1] o_bs_ready  输入码流ready\n[0] i_bs_valid  输入码流valid */
    } reg;
} dpu_demura_dcmp_dcmp_debug0_t;

/*part 'DCMP_CMP0' start --> */
/**
  * @union       dpu_demura_dcmp_dcmp_cmp0_0_t
  * @address     0x0050
  * @brief       DCMP 压缩参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_short_glb_k_0      :  4; /* RW, reset: 0x0, 压缩参数哥伦布短表K值\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int array_long_glb_k_0       :  4; /* RW, reset: 0x0, 压缩参数哥伦布长表K值\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int array_pred_offset_2_de_0 :  4; /* RW, reset: 0x6, 压缩参数pred_offset2_de\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int array_pred_offset_3_de_0 :  4; /* RW, reset: 0x6, 压缩参数pred_offset3_de\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int reserved_0               : 16; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_cmp0_0_t;
/*<-- part 'DCMP_CMP0' end*/

/*part 'DCMP_CMP1' start --> */
/**
  * @union       dpu_demura_dcmp_dcmp_cmp1_0_t
  * @address     0x009c
  * @brief       DCMP 压缩参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_pred_offset_1_0    : 10; /* RW, reset: 0x008, 压缩参数pred_offset1\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int array_pred_offset_2_nu_0 : 10; /* RW, reset: 0x000, 压缩参数pred_offset2_nu\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int array_pred_offset_3_nu_0 : 10; /* RW, reset: 0x000, 压缩参数pred_offset3_nu\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int reserved_0               :  2; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_cmp1_0_t;
/*<-- part 'DCMP_CMP1' end*/

/*part 'DCMP_CMP2' start --> */
/**
  * @union       dpu_demura_dcmp_dcmp_cmp2_0_t
  * @address     0x00e8
  * @brief       DCMP 压缩参数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_pred_offset_0_0 : 10; /* RW, reset: 0x004, 压缩参数pred_offset0\n配置规则见算法文档描述，由压缩软算法产生 */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_demura_dcmp_dcmp_cmp2_0_t;
/*<-- part 'DCMP_CMP2' end*/

#endif /* __DPU_DEMURA_DCMP_REGIF_H__ */
