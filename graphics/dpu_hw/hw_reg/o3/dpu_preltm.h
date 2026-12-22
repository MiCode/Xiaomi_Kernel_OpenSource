/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_preltm
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 500Byte
 * GenerateDate : 2024-12-19 19:25:33
 * author/date  : 2024.8.28/yanglongjun
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_PRELTM_REGIF_H__
#define __DPU_PRELTM_REGIF_H__

#define DPU_PRELTM_REG_DEFAULT_NS                 0x0000
#define DPU_PRELTM_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_PRELTM_RELOAD_EN_NS                   0x000c
#define DPU_PRELTM_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT           0
#define DPU_PRELTM_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_PRELTM_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT           1
#define DPU_PRELTM_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_PRELTM_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT            2
#define DPU_PRELTM_RELOAD_EN_NS_SHADOW_READ_EN_MASK             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_PRELTM_FORCE_PULSE                    0x0014
#define DPU_PRELTM_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_PRELTM_ENABLE_CTRL                    0x0040
#define DPU_PRELTM_ENABLE_CTRL_ENABLE_SHIFT                     0
#define DPU_PRELTM_ENABLE_CTRL_ENABLE_MASK                      0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_PRELTM_FIRST_FRAME_CTRL               0x0044
#define DPU_PRELTM_FIRST_FRAME_CTRL_IS_FIRST_FRAME_SHIFT        0
#define DPU_PRELTM_FIRST_FRAME_CTRL_IS_FIRST_FRAME_MASK         0x00000001 /* IS_FIRST_FRAME, RW, 1 bit */
#define DPU_PRELTM_BLOCK_NUM                      0x0048
#define DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_W_SHIFT                  0
#define DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_W_MASK                   0x00000007 /* BLOCK_NUM_W, RW, 3 bit */
#define DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_H_SHIFT                  16
#define DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_H_MASK                   0x00070000 /* BLOCK_NUM_H, RW, 3 bit */
#define DPU_PRELTM_BLOCK_SIZE                     0x004c
#define DPU_PRELTM_BLOCK_SIZE_BLOCK_WIDTH_SHIFT                 0
#define DPU_PRELTM_BLOCK_SIZE_BLOCK_WIDTH_MASK                  0x00000fff /* BLOCK_WIDTH, RW, 12 bit */
#define DPU_PRELTM_BLOCK_SIZE_BLOCK_HEIGHT_SHIFT                16
#define DPU_PRELTM_BLOCK_SIZE_BLOCK_HEIGHT_MASK                 0x0fff0000 /* BLOCK_HEIGHT, RW, 12 bit */
#define DPU_PRELTM_BLOCK_SIZE_RECI                0x0050
#define DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_W_RECI_SHIFT           0
#define DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_W_RECI_MASK            0x00007fff /* BLOCK_W_RECI, RW, 15 bit */
#define DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_H_RECI_SHIFT           16
#define DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_H_RECI_MASK            0x7fff0000 /* BLOCK_H_RECI, RW, 15 bit */
#define DPU_PRELTM_SAMPLE_RATIO                   0x0054
#define DPU_PRELTM_SAMPLE_RATIO_SAMPLE_W_RATIO_SHIFT            0
#define DPU_PRELTM_SAMPLE_RATIO_SAMPLE_W_RATIO_MASK             0x00000001 /* SAMPLE_W_RATIO, RW, 1 bit */
#define DPU_PRELTM_SAMPLE_RATIO_SAMPLE_H_RATIO_SHIFT            16
#define DPU_PRELTM_SAMPLE_RATIO_SAMPLE_H_RATIO_MASK             0x00010000 /* SAMPLE_H_RATIO, RW, 1 bit */
#define DPU_PRELTM_HIST_READ_DONE                 0x0070
#define DPU_PRELTM_HIST_READ_DONE_HIST_READ_DONE_SHIFT          0
#define DPU_PRELTM_HIST_READ_DONE_HIST_READ_DONE_MASK           0x00000001 /* HIST_READ_DONE, HSRW, 1 bit */
#define DPU_PRELTM_CURVE_WRITE_DONE               0x0074
#define DPU_PRELTM_CURVE_WRITE_DONE_CURVE_WRITE_DONE_SHIFT      0
#define DPU_PRELTM_CURVE_WRITE_DONE_CURVE_WRITE_DONE_MASK       0x00000001 /* CURVE_WRITE_DONE, HSRW, 1 bit */
#define DPU_PRELTM_POWER_ON_CTRL                  0x0080
#define DPU_PRELTM_POWER_ON_CTRL_POWER_ON_RECOVERY_SHIFT        0
#define DPU_PRELTM_POWER_ON_CTRL_POWER_ON_RECOVERY_MASK         0x00000001 /* POWER_ON_RECOVERY, HSRW, 1 bit */
#define DPU_PRELTM_SRAM_CURVE_PING_PONG           0x0084
#define DPU_PRELTM_SRAM_CURVE_PING_PONG_CURVE_FRAME_SWITCH_SHIFT 0
#define DPU_PRELTM_SRAM_CURVE_PING_PONG_CURVE_FRAME_SWITCH_MASK  0x00000001 /* CURVE_FRAME_SWITCH, HSRW, 1 bit */


/* part 'RGB_MATRIX' declare --> */
#define RGB_MATRIX_BASE_0  0x58
#define RGB_MATRIX_BASE_1  0x5c
#define RGB_MATRIX_BASE_2  0x60
/* part 'RGB_MATRIX' defines */
#define DPU_PRELTM_RGB_MATRIX_0(base)            base + 0x00
#define DPU_PRELTM_RGB_MATRIX_0_ARRAY_MATRIX_TABLE_0_SHIFT 0
#define DPU_PRELTM_RGB_MATRIX_0_ARRAY_MATRIX_TABLE_0_MASK  0x0000ffff /* ARRAY_MATRIX_TABLE_0, RW, 16 bit */
/* <--- part 'RGB_MATRIX' declare */

/* part 'ARRAY_LOCAL_HIST' declare --> */
#define ARRAY_LOCAL_HIST_BASE  0x200
/* part 'ARRAY_LOCAL_HIST' defines */
#define DPU_PRELTM_ARRAY_LOCAL_HIST_EVEN_SHIFT 0
#define DPU_PRELTM_ARRAY_LOCAL_HIST_EVEN_MASK  0x0000ffff /* ARRAY_LOCAL_HIST_EVEN, RO, 16 bit */
#define DPU_PRELTM_ARRAY_LOCAL_HIST_ODD_SHIFT 16
#define DPU_PRELTM_ARRAY_LOCAL_HIST_ODD_MASK  0xffff0000 /* ARRAY_LOCAL_HIST_ODD, RO, 16 bit */
/* <--- part 'ARRAY_LOCAL_HIST' declare */

/* part 'ARRAY_LOCAL_CURVE' declare --> */
#define ARRAY_LOCAL_CURVE_BASE  0x1A00
/* part 'ARRAY_LOCAL_CURVE' defines */
#define DPU_PRELTM_ARRAY_LOCAL_CURVE_EVEN_SHIFT 0
#define DPU_PRELTM_ARRAY_LOCAL_CURVE_EVEN_MASK  0x00000fff /* ARRAY_LOCAL_CURVE_EVEN, RW, 12 bit */
#define DPU_PRELTM_ARRAY_LOCAL_CURVE_ODD_SHIFT 16
#define DPU_PRELTM_ARRAY_LOCAL_CURVE_ODD_MASK  0x0fff0000 /* ARRAY_LOCAL_CURVE_ODD, RW, 12 bit */
/* <--- part 'ARRAY_LOCAL_CURVE' declare */


/**
  * @union       dpu_preltm_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_preltm_reg_default_ns_t;
/**
  * @union       dpu_preltm_reload_en_ns_t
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
} dpu_preltm_reload_en_ns_t;
/**
  * @union       dpu_preltm_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_preltm_force_pulse_t;
/**
  * @union       dpu_preltm_enable_ctrl_t
  * @address     0x0040
  * @brief       ltm enable control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, preltm enable\n1'b0: bypass\n1'b1：enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_preltm_enable_ctrl_t;
/**
  * @union       dpu_preltm_first_frame_ctrl_t
  * @address     0x0044
  * @brief       ltm is or not first frame control
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int is_first_frame :  1; /* RW, reset: 0x1, 第一帧标志\n1'b0: 非第一帧\n1'b1：第一帧\n约束：\na.当整个模块完全下电(sram/逻辑都下电)，下次上电enable后的第一帧该寄存器必须配成1\nb.reset/帧中clr(一帧没有处理完clr)，下次enable后的第一帧该寄存器必须配成1 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_preltm_first_frame_ctrl_t;
/**
  * @union       dpu_preltm_block_num_t
  * @address     0x0048
  * @brief       ltm 水平/垂直方向 block 数量
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_num_w :  3; /* RW, reset: 0x6, H方向上block的数量\n取值范围[2:6] */
        unsigned int reserved_0  : 13; /* NA, Reserved */
        unsigned int block_num_h :  3; /* RW, reset: 0x4, V方向上block的数量\n取值范围[2:4] */
        unsigned int reserved_1  : 13; /* NA, reserved */
    } reg;
} dpu_preltm_block_num_t;
/**
  * @union       dpu_preltm_block_size_t
  * @address     0x004c
  * @brief       ltm block宽度和高度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_width  : 12; /* RW, reset: 0x280, 图像块的宽度\n取值范围[64:2880]\n约束：\nBLOCK_WIDTH * BLOCK_HEIGHT <= 2^20\nBLOCK_WIDTH * BLOCK_NUM_W >=image_width\nBLOCK_WIDTH * (BLOCK_NUM_W-1) + 58 <image_width */
        unsigned int reserved_0   :  4; /* NA, Reserved */
        unsigned int block_height : 12; /* RW, reset: 0x21c, 图像块高度\n取值范围[64:1536]\n约束：\nBLOCK_WIDTH * BLOCK_HEIGHT <= 2^20\nBLOCK_HEIGHT * BLOCK_NUM_H >=image_width\nBLOCK_HEIGHT * (BLOCK_NUM_H-1) + 60 <image_width */
        unsigned int reserved_1   :  4; /* NA, reserved */
    } reg;
} dpu_preltm_block_size_t;
/**
  * @union       dpu_preltm_block_size_reci_t
  * @address     0x0050
  * @brief       ltm block宽度和高度的倒数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_w_reci : 15; /* RW, reset: 0x0199, 图像块宽度的倒数\n1/BLOCK_WIDTH*2^18 */
        unsigned int reserved_0   :  1; /* NA, Reserved */
        unsigned int block_h_reci : 15; /* RW, reset: 0x01e5, 图像块高度的倒数\n1/BLOCK_HEIGHT*2^18 */
        unsigned int reserved_1   :  1; /* NA, reserved */
    } reg;
} dpu_preltm_block_size_reci_t;
/**
  * @union       dpu_preltm_sample_ratio_t
  * @address     0x0054
  * @brief       histogram 水平/垂直方向采样点间隔值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sample_w_ratio :  1; /* RW, reset: 0x1, 直方图统计过程，图像横向采样间隔\n取值范围：0,1\n取0表示该方向上每两个点采样一次，取1表示该方向上每4个点采样一次\n约束：\nBLOCK_WIDTH* BLOCK_HEIGHT/((2^(SAMPLE_W_RATIO+1))*(2^(SAMPLE_H_RATIO+1)))<=2^16 */
        unsigned int reserved_0     : 15; /* NA, Reserved */
        unsigned int sample_h_ratio :  1; /* RW, reset: 0x0, 直方图统计过程，图像纵向采样间隔\n取值范围：0,1\n取0表示该方向上每两个点采样一次，取1表示该方向山每4个点采样一次\n约束：\nBLOCK_WIDTH* BLOCK_HEIGHT/((2^(SAMPLE_W_RATIO+1))*(2^(SAMPLE_H_RATIO+1)))<=2^16 */
        unsigned int reserved_1     : 15; /* NA, reserved */
    } reg;
} dpu_preltm_sample_ratio_t;
/**
  * @union       dpu_preltm_hist_read_done_t
  * @address     0x0070
  * @brief       hist read done，软件读完local hist配置该信号
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hist_read_done :  1; /* HSRW, reset: 0x0, Hist data 读done，为1有效(软件置1，硬件清0)\n约束：\n该信号从使用上分为两种：正常read done和dummy read done\n正常read done：在每次软件读完hist 后置1\ndummy read done：在配置为第一帧(IS_FIRST_FRAME==1)的那一帧帧前或帧中置1；在帧间下电的场景中，在模块上电后的那一帧帧前或帧中置1 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_preltm_hist_read_done_t;
/**
  * @union       dpu_preltm_curve_write_done_t
  * @address     0x0074
  * @brief       curve write done，软件配置完local curve配置该信号
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int curve_write_done :  1; /* HSRW, reset: 0x0, Curve data 写done，为1有效(软件置1，硬件清0)\n约束：\n在每次配完curve后都需要配done */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_preltm_curve_write_done_t;
/**
  * @union       dpu_preltm_power_on_ctrl_t
  * @address     0x0080
  * @brief       上电恢复寄存器标志, \n只在帧间下电模式中使用，用来恢复下电前的\n跨帧寄存器值。高电平有效。
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int power_on_recovery :  1; /* HSRW, reset: 0x0, 上电复位寄存器恢复信号(软件置1硬件清0)\n1'b1: 将寄存器(CURVE_FRAME_SWITCH)的值reload到硬件内部\n1'b0： 不reload寄存器\n约束：\na.该寄存器只在帧间上下电场景使用，如果下一帧不下电该寄存器不能配置成1\nb.在模块不使能时，该寄存器不能配成1 */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_preltm_power_on_ctrl_t;
/**
  * @union       dpu_preltm_sram_curve_ping_pong_t
  * @address     0x0084
  * @brief       SRAM ping-pong指示信号
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int curve_frame_switch :  1; /* HSRW, reset: 0x0, 在帧间上下电场景中使用。在下电前软件回读，在上电后软件回写，并配和POWER_ON_RECOVERY在硬件frame_start 位置生效，作用于硬件。 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_preltm_sram_curve_ping_pong_t;

/*part 'RGB_MATRIX' start --> */
/**
  * @union       dpu_preltm_rgb_matrix_0_t
  * @address     0x0058
  * @brief       ltm rgb2y matrix table
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_matrix_table_0 : 16; /* RW, reset: 0x10d0, RGB2Y系数\n约束：\nARRAY_MATRIX_TABLE[0]+ARRAY_MATRIX_TABLE[1]+ARRAY_MATRIX_TABLE[2]=16383 */
        unsigned int reserved_0           : 16; /* NA, reserved */
    } reg;
} dpu_preltm_rgb_matrix_0_t;
/*<-- part 'RGB_MATRIX' end*/

#endif /* __DPU_PRELTM_REGIF_H__ */
