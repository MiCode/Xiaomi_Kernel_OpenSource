/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_v_pre_pipe_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:26:15
 * author/date  : 2024.9.01/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_V_PRE_PIPE_TOP_REGIF_H__
#define __DPU_V_PRE_PIPE_TOP_REGIF_H__

#define DPU_V_PRE_PIPE_TOP_REG_DEFAULT_NS                            0x0000
#define DPU_V_PRE_PIPE_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS                              0x000c
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                  0
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                   0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                  1
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                   0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                   2
#define DPU_V_PRE_PIPE_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                    0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_FORCE_PULSE                               0x0014
#define DPU_V_PRE_PIPE_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                0 /* force_update_pulse, W1P, 1 bit */
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_RAW                      0x0020
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT         0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_FORCE                    0x0024
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT       0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_MASK                     0x0028
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT       0
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK        0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_STATUS                   0x002c
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT   0
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK    0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_V_PRE_PIPE_TOP_LBUS_ERR_INT_ADDR                         0x0030
#define DPU_V_PRE_PIPE_TOP_WB_RIGHT_FLAG                             0x0040
#define DPU_V_PRE_PIPE_TOP_WB_RIGHT_FLAG_WB_RIGHT_SIGN_EN_SHIFT                0
#define DPU_V_PRE_PIPE_TOP_WB_RIGHT_FLAG_WB_RIGHT_SIGN_EN_MASK                 0x00000001 /* wb_right_sign_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE                             0x0044
#define DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE_ALPHA_DISABLE_SHIFT                   0
#define DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE_ALPHA_DISABLE_MASK                    0x00000001 /* alpha_disable, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_SBS_EN                                    0x0048
#define DPU_V_PRE_PIPE_TOP_SBS_EN_SBS_EN_SHIFT                                 0
#define DPU_V_PRE_PIPE_TOP_SBS_EN_SBS_EN_MASK                                  0x00000001 /* sbs_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_EN                                    0x004c
#define DPU_V_PRE_PIPE_TOP_R2Y_EN_R2Y_EN_SHIFT                                 0
#define DPU_V_PRE_PIPE_TOP_R2Y_EN_R2Y_EN_MASK                                  0x00000001 /* r2y_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_EN                                    0x0050
#define DPU_V_PRE_PIPE_TOP_Y2R_EN_Y2R_EN_SHIFT                                 0
#define DPU_V_PRE_PIPE_TOP_Y2R_EN_Y2R_EN_MASK                                  0x00000001 /* y2r_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_PREALPHA_EN                               0x0054
#define DPU_V_PRE_PIPE_TOP_PREALPHA_EN_PREALPHA_EN_SHIFT                       0
#define DPU_V_PRE_PIPE_TOP_PREALPHA_EN_PREALPHA_EN_MASK                        0x00000001 /* PREALPHA_EN, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN                            0x005c
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN_NON_PREALPHA_EN_SHIFT                0
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN_NON_PREALPHA_EN_MASK                 0x00000001 /* NON_PREALPHA_EN, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET                        0x0060
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET0_SHIFT                    0
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET0_MASK                     0x000003ff /* OFFSET0, RW, 10 bit */
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET1_SHIFT                    10
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET1_MASK                     0x000ffc00 /* OFFSET1, RW, 10 bit */
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET2_SHIFT                    20
#define DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET2_MASK                     0x3ff00000 /* OFFSET2, RW, 10 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01                          0x0070
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX00_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX00_MASK              0x0000ffff /* rgb2yuv_matrix00, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX01_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX01_MASK              0xffff0000 /* rgb2yuv_matrix01, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_02_03                          0x0074
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_02_03_RGB2YUV_MATRIX02_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_02_03_RGB2YUV_MATRIX02_MASK              0x0000ffff /* rgb2yuv_matrix02, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_02_03_RGB2YUV_MATRIX03_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_02_03_RGB2YUV_MATRIX03_MASK              0xffff0000 /* rgb2yuv_matrix03, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_10_11                          0x0078
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_10_11_RGB2YUV_MATRIX10_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_10_11_RGB2YUV_MATRIX10_MASK              0x0000ffff /* rgb2yuv_matrix10, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_10_11_RGB2YUV_MATRIX11_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_10_11_RGB2YUV_MATRIX11_MASK              0xffff0000 /* rgb2yuv_matrix11, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_12_13                          0x007c
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_12_13_RGB2YUV_MATRIX12_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_12_13_RGB2YUV_MATRIX12_MASK              0x0000ffff /* rgb2yuv_matrix12, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_12_13_RGB2YUV_MATRIX13_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_12_13_RGB2YUV_MATRIX13_MASK              0xffff0000 /* rgb2yuv_matrix13, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_20_21                          0x0080
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_20_21_RGB2YUV_MATRIX20_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_20_21_RGB2YUV_MATRIX20_MASK              0x0000ffff /* rgb2yuv_matrix20, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_20_21_RGB2YUV_MATRIX21_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_20_21_RGB2YUV_MATRIX21_MASK              0xffff0000 /* rgb2yuv_matrix21, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_22_23                          0x0084
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_22_23_RGB2YUV_MATRIX22_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_22_23_RGB2YUV_MATRIX22_MASK              0x0000ffff /* rgb2yuv_matrix22, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_22_23_RGB2YUV_MATRIX23_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_22_23_RGB2YUV_MATRIX23_MASK              0xffff0000 /* rgb2yuv_matrix23, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01                          0x0088
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX00_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX00_MASK              0x0000ffff /* yuv2rgb_matrix00, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX01_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX01_MASK              0xffff0000 /* yuv2rgb_matrix01, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_02_03                          0x008c
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_02_03_YUV2RGB_MATRIX02_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_02_03_YUV2RGB_MATRIX02_MASK              0x0000ffff /* yuv2rgb_matrix02, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_02_03_YUV2RGB_MATRIX03_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_02_03_YUV2RGB_MATRIX03_MASK              0xffff0000 /* yuv2rgb_matrix03, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_10_11                          0x0090
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_10_11_YUV2RGB_MATRIX10_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_10_11_YUV2RGB_MATRIX10_MASK              0x0000ffff /* yuv2rgb_matrix10, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_10_11_YUV2RGB_MATRIX11_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_10_11_YUV2RGB_MATRIX11_MASK              0xffff0000 /* yuv2rgb_matrix11, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_12_13                          0x0094
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_12_13_YUV2RGB_MATRIX12_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_12_13_YUV2RGB_MATRIX12_MASK              0x0000ffff /* yuv2rgb_matrix12, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_12_13_YUV2RGB_MATRIX13_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_12_13_YUV2RGB_MATRIX13_MASK              0xffff0000 /* yuv2rgb_matrix13, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_20_21                          0x0098
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_20_21_YUV2RGB_MATRIX20_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_20_21_YUV2RGB_MATRIX20_MASK              0x0000ffff /* yuv2rgb_matrix20, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_20_21_YUV2RGB_MATRIX21_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_20_21_YUV2RGB_MATRIX21_MASK              0xffff0000 /* yuv2rgb_matrix21, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_22_23                          0x009c
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_22_23_YUV2RGB_MATRIX22_SHIFT             0
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_22_23_YUV2RGB_MATRIX22_MASK              0x0000ffff /* yuv2rgb_matrix22, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_22_23_YUV2RGB_MATRIX23_SHIFT             16
#define DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_22_23_YUV2RGB_MATRIX23_MASK              0xffff0000 /* yuv2rgb_matrix23, RW, 16 bit */
#define DPU_V_PRE_PIPE_TOP_DITHER_LITE_EN                            0x00a4
#define DPU_V_PRE_PIPE_TOP_DITHER_LITE_EN_DITHER_EN_SHIFT                      0
#define DPU_V_PRE_PIPE_TOP_DITHER_LITE_EN_DITHER_EN_MASK                       0x00000001 /* DITHER_EN, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_V_PIPE_PROC_LOC                           0x00a8
#define DPU_V_PRE_PIPE_TOP_CRC_MANAGER_EN                            0x00b0
#define DPU_V_PRE_PIPE_TOP_CRC_MANAGER_EN_CRC_CAL_EN_SHIFT                     0
#define DPU_V_PRE_PIPE_TOP_CRC_MANAGER_EN_CRC_CAL_EN_MASK                      0x00000001 /* crc_cal_en, RW, 1 bit */
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL                               0x00b4
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_4P_MUX_SEL_SHIFT               0
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_4P_MUX_SEL_MASK                0x00000007 /* data_w38_4p_mux_sel, RW, 3 bit */
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_2P_MUX_SEL_SHIFT               3
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_2P_MUX_SEL_MASK                0x00000038 /* data_w38_2p_mux_sel, RW, 3 bit */
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W44_2P_MUX_SEL_SHIFT               6
#define DPU_V_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W44_2P_MUX_SEL_MASK                0x000001c0 /* data_w44_2p_mux_sel, RW, 3 bit */
#define DPU_V_PRE_PIPE_TOP_CRC_INIT_4PW38_LOW_32                     0x00b8
#define DPU_V_PRE_PIPE_TOP_CRC_INIT_4PW38_HIGH_32                    0x00bc
#define DPU_V_PRE_PIPE_TOP_CRC_XOR_4PW38_LOW_32                      0x00c0
#define DPU_V_PRE_PIPE_TOP_CRC_XOR_4PW38_HIGH_32                     0x00c4
#define DPU_V_PRE_PIPE_TOP_CRC_RES_4PW38_LOW_32                      0x00c8
#define DPU_V_PRE_PIPE_TOP_CRC_RES_4PW38_HIGH_32                     0x00cc
#define DPU_V_PRE_PIPE_TOP_CRC_INIT_2PW44                            0x00d0
#define DPU_V_PRE_PIPE_TOP_CRC_XOR_2PW44                             0x00d4
#define DPU_V_PRE_PIPE_TOP_CRC_RES_2PW44                             0x00d8
#define DPU_V_PRE_PIPE_TOP_CRC_INIT_2PW38                            0x00dc
#define DPU_V_PRE_PIPE_TOP_CRC_XOR_2PW38                             0x00e0
#define DPU_V_PRE_PIPE_TOP_CRC_RES_2PW38                             0x00e4
#define DPU_V_PRE_PIPE_TOP_V_PIPE_BLANK                              0x00e8
#define DPU_V_PRE_PIPE_TOP_V_PIPE_BLANK_HBLANK_TH_CFG_SHIFT                    0
#define DPU_V_PRE_PIPE_TOP_V_PIPE_BLANK_HBLANK_TH_CFG_MASK                     0x000000ff /* HBLANK_TH_CFG, RW, 8 bit */
#define DPU_V_PRE_PIPE_TOP_V_PIPE_BLANK_VBLANK_TH_CFG_SHIFT                    8
#define DPU_V_PRE_PIPE_TOP_V_PIPE_BLANK_VBLANK_TH_CFG_MASK                     0x0000ff00 /* VBLANK_TH_CFG, RW, 8 bit */
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_RAW                       0x00f0
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_RAW_PREPIPE_IRQ_RAW_SHIFT           0 /* prepipe_irq_raw, W1C, 1 bit */
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_FORCE                     0x00f4
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_FORCE_PREPIPE_IRQ_RAW_SHIFT         0 /* prepipe_irq_raw, W1S, 1 bit */
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_MASK                      0x00f8
#define DPU_V_PRE_PIPE_TOP_PREPIPE_INT_INT_STATUS                    0x00fc



/**
  * @union       dpu_v_pre_pipe_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_reg_default_ns_t;
/**
  * @union       dpu_v_pre_pipe_top_reload_en_ns_t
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
} dpu_v_pre_pipe_top_reload_en_ns_t;
/**
  * @union       dpu_v_pre_pipe_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_force_pulse_t;
/**
  * @union       dpu_v_pre_pipe_top_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_v_pre_pipe_top_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_v_pre_pipe_top_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_v_pre_pipe_top_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_v_pre_pipe_top_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_v_pre_pipe_top_lbus_err_int_addr_t;
/**
  * @union       dpu_v_pre_pipe_top_wb_right_flag_t
  * @address     0x0040
  * @brief       左右图回写flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_right_sign_en :  1; /* RW, reset: 0x0, 左右图回写flag，1:回写右图（right frame）；0:回写左图（left frame） */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_wb_right_flag_t;
/**
  * @union       dpu_v_pre_pipe_top_alpha_disable_t
  * @address     0x0044
  * @brief       Alpha_disable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int alpha_disable :  1; /* RW, reset: 0x0, 该寄存器用于alpha通道时钟门控。1：表示alpha通道数据无效；0：表示alpha通道数据有效 */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_alpha_disable_t;
/**
  * @union       dpu_v_pre_pipe_top_sbs_en_t
  * @address     0x0048
  * @brief       左右复用flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sbs_en     :  1; /* RW, reset: 0x0, 左右复用flag，1：左右图复用；0：非左右图复用。 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_sbs_en_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_en_t
  * @address     0x004c
  * @brief       R2Y开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int r2y_en     :  1; /* RW, reset: 0x0, r2y模块使能，1-Enable，0-Bypass */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_r2y_en_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_en_t
  * @address     0x0050
  * @brief       Y2R开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int y2r_en     :  1; /* RW, reset: 0x0, y2r模块使能，1-Enable，0-Bypass */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_y2r_en_t;
/**
  * @union       dpu_v_pre_pipe_top_prealpha_en_t
  * @address     0x0054
  * @brief       PreAlpha开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prealpha_en :  1; /* RW, reset: 0x0, prealpha模块使能，1-Enable，0-Bypass */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_prealpha_en_t;
/**
  * @union       dpu_v_pre_pipe_top_nonprealpha_en_t
  * @address     0x005c
  * @brief       NonPreAlpha开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int non_prealpha_en :  1; /* RW, reset: 0x0, non_prealpha模块使能，1-Enable，0-Bypass */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_nonprealpha_en_t;
/**
  * @union       dpu_v_pre_pipe_top_nonprealpha_offset_t
  * @address     0x0060
  * @brief       NonPreAlpha偏移
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int offset0    : 10; /* RW, reset: 0x000, 输入为YUVA时，单通道offset配置范围[0，1023]，offset0/1/2分别对应Y/U/V；\nRGBA时，offset需配置为0 */
        unsigned int offset1    : 10; /* RW, reset: 0x000, 输入为YUVA时，单通道offset配置范围[0，1023]，offset0/1/2分别对应Y/U/V；\nRGBA时，offset需配置为0 */
        unsigned int offset2    : 10; /* RW, reset: 0x000, 输入为YUVA时，单通道offset配置范围[0，1023]，offset0/1/2分别对应Y/U/V；\nRGBA时，offset需配置为0 */
        unsigned int reserved_0 :  2; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_nonprealpha_offset_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_00_01_t
  * @address     0x0070
  * @brief       R2Y系数00/01
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix00 : 16; /* RW, reset: 0x04c9, rgb2yuv_matrix00(1225) */
        unsigned int rgb2yuv_matrix01 : 16; /* RW, reset: 0x0964, rgb2yuv_matrix01(2404) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_00_01_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_02_03_t
  * @address     0x0074
  * @brief       R2Y系数02/03
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix02 : 16; /* RW, reset: 0x01d3, rgb2yuv_matrix02(467) */
        unsigned int rgb2yuv_matrix03 : 16; /* RW, reset: 0x0000, rgb2yuv_matrix03(0) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_02_03_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_10_11_t
  * @address     0x0078
  * @brief       R2Y系数10/11
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix10 : 16; /* RW, reset: 0xfd4d, rgb2yuv_matrix10(-691) */
        unsigned int rgb2yuv_matrix11 : 16; /* RW, reset: 0xfab3, rgb2yuv_matrix11(-1357) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_10_11_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_12_13_t
  * @address     0x007c
  * @brief       R2Y系数12/13
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix12 : 16; /* RW, reset: 0x0800, rgb2yuv_matrix12(2048) */
        unsigned int rgb2yuv_matrix13 : 16; /* RW, reset: 0x0200, rgb2yuv_matrix13(512) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_12_13_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_20_21_t
  * @address     0x0080
  * @brief       R2Y系数20/21
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix20 : 16; /* RW, reset: 0x0800, rgb2yuv_matrix20(2048) */
        unsigned int rgb2yuv_matrix21 : 16; /* RW, reset: 0xf94d, rgb2yuv_matrix21(-1715) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_20_21_t;
/**
  * @union       dpu_v_pre_pipe_top_r2y_matrix_22_23_t
  * @address     0x0084
  * @brief       R2Y系数22/23
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rgb2yuv_matrix22 : 16; /* RW, reset: 0xfeb3, rgb2yuv_matrix22(-333) */
        unsigned int rgb2yuv_matrix23 : 16; /* RW, reset: 0x0200, rgb2yuv_matrix23(512) */
    } reg;
} dpu_v_pre_pipe_top_r2y_matrix_22_23_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_00_01_t
  * @address     0x0088
  * @brief       Y2R系数00/01
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix00 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix00(4096) */
        unsigned int yuv2rgb_matrix01 : 16; /* RW, reset: 0x0000, yuv2rgb_matrix01(0) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_00_01_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_02_03_t
  * @address     0x008c
  * @brief       Y2R系数02/03
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix02 : 16; /* RW, reset: 0x1670, yuv2rgb_matrix02(5744) */
        unsigned int yuv2rgb_matrix03 : 16; /* RW, reset: 0xfd32, yuv2rgb_matrix03(-718) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_02_03_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_10_11_t
  * @address     0x0090
  * @brief       Y2R系数10/11
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix10 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix10(4096) */
        unsigned int yuv2rgb_matrix11 : 16; /* RW, reset: 0xfa80, yuv2rgb_matrix11(-1408) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_10_11_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_12_13_t
  * @address     0x0094
  * @brief       Y2R系数12/13
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix12 : 16; /* RW, reset: 0xf494, yuv2rgb_matrix12(-2924) */
        unsigned int yuv2rgb_matrix13 : 16; /* RW, reset: 0x021e, yuv2rgb_matrix13(542) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_12_13_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_20_21_t
  * @address     0x0098
  * @brief       Y2R系数20/21
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix20 : 16; /* RW, reset: 0x1000, yuv2rgb_matrix20(4096) */
        unsigned int yuv2rgb_matrix21 : 16; /* RW, reset: 0x1c5c, yuv2rgb_matrix21(7260) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_20_21_t;
/**
  * @union       dpu_v_pre_pipe_top_y2r_matrix_22_23_t
  * @address     0x009c
  * @brief       Y2R系数22/23
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int yuv2rgb_matrix22 : 16; /* RW, reset: 0x0000, yuv2rgb_matrix22(0) */
        unsigned int yuv2rgb_matrix23 : 16; /* RW, reset: 0xfc75, yuv2rgb_matrix23(-907) */
    } reg;
} dpu_v_pre_pipe_top_y2r_matrix_22_23_t;
/**
  * @union       dpu_v_pre_pipe_top_dither_lite_en_t
  * @address     0x00a4
  * @brief       Dither_Lite开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dither_en  :  1; /* RW, reset: 0x0, Dither_Lite模块使能，1-Enable，0-Bypass */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_dither_lite_en_t;
/**
  * @union       dpu_v_pre_pipe_top_v_pipe_proc_loc_t
  * @address     0x00a8
  * @brief       GTM输入行列坐标
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe_proc_loc : 32; /* RO, reset: 0x00000000, 用于DeBug，\n0~15bit：GTM input ln_cnt；\n16~31bit：GTM input  pix_cnt */
    } reg;
} dpu_v_pre_pipe_top_v_pipe_proc_loc_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_manager_en_t
  * @address     0x00b0
  * @brief       crc_manager module enable flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_cal_en :  1; /* RW, reset: 0x0, CRC manager模块功能打开，\n1‘b1：使能CRC计算，计算结果有效\n1’b0：不使能CRC计算，计算结果全为0（默认） */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_crc_manager_en_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_mux_sel_t
  * @address     0x00b4
  * @brief       crc_manager module mux_sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int data_w38_4p_mux_sel :  3; /* RW, reset: 0x0, 对4PPC*38bit的CRC计算单元的输入CHN_4_38_NUM通道数进行配置选择，只选择一路做CRC计算。[0,1]\n3‘d1 : 选择第2个channel，X2Y output\n3‘d0 : 选择第1个channel （默认），TPG input */
        unsigned int data_w38_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*38bit的CRC计算单元的输入CHN_2_38_NUM通道数进行配置选择，只选择一路做CRC计算。[0,1]\n3‘d1 : 选择第2个channel，Dither_Lite output\n3‘d0 : 选择第1个channel （默认），NonPreAlpha input */
        unsigned int data_w44_2p_mux_sel :  3; /* RW, reset: 0x0, 对2PPC*44bit的CRC计算单元的输入CHN_2_44_NUM通道数进行配置选择，只选择一路做CRC计算。[0,4]\n3‘d4 : 选择第5个channel，3DLUT output\n3‘d3 : 选择第4个channel，CM_Lite output\n3‘d2 : 选择第3个channel，PreLTM output\n3‘d1 : 选择第2个channel，Y2R output\n3‘d0 : 选择第1个channel （默认），GTM output */
        unsigned int reserved_0          : 23; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_crc_mux_sel_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_init_4pw38_low_32_t
  * @address     0x00b8
  * @brief       4PPC 38bit数据PPC_1/PPC0 CRC计算init值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_4p_init_p1_p0 : 32; /* RW, reset: 0x00000000, 4PPC 38bit场景下PPC_0/PPC_1这两个CRC16检测模块init配置：\n[31:16]:对应PPC_1 38bit数据的CRC计算init \n[15:0] :对应PPC_0 38bit数据的CRC计算init */
    } reg;
} dpu_v_pre_pipe_top_crc_init_4pw38_low_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_init_4pw38_high_32_t
  * @address     0x00bc
  * @brief       4PPC 38bit数据PPC_3/PPC2 CRC计算init值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_4p_init_p3_p2 : 32; /* RW, reset: 0x00000000, 4PPC 38bit场景下PPC_2/PPC_3这两个CRC16检测模块init配置：\n[31:16]:对应PPC_3 38bit数据的CRC计算init \n[15:0] :对应PPC_2 38bit数据的CRC计算init */
    } reg;
} dpu_v_pre_pipe_top_crc_init_4pw38_high_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_xor_4pw38_low_32_t
  * @address     0x00c0
  * @brief       4PPC 38bit数据PPC_1/PPC0 CRC计算xor值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_4p_xor_out_p1_p0 : 32; /* RW, reset: 0x00000000, 4PPC 38bit场景下PPC_0/PPC_1这两个CRC16检测模块xor_out配置：\n[31:16]:对应PPC_1 38bit数据的CRC16 xor_out配置\n[15:0] :对应PPC_0 38bit数据的CRC16 xor_out配置 */
    } reg;
} dpu_v_pre_pipe_top_crc_xor_4pw38_low_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_xor_4pw38_high_32_t
  * @address     0x00c4
  * @brief       4PPC 38bit数据PPC_3/PPC2 CRC计算xor值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_4p_xor_out_p3_p2 : 32; /* RW, reset: 0x00000000, 4PPC 38bit场景下PPC_2/PPC_3这两个CRC16检测模块xor_out配置：\n[31:16]:对应PPC_3 38bit数据的CRC16 xor_out配置\n[15:0] :对应PPC_2 38bit数据的CRC16xor_out配置 */
    } reg;
} dpu_v_pre_pipe_top_crc_xor_4pw38_high_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_res_4pw38_low_32_t
  * @address     0x00c8
  * @brief       4PPC 38bit数据PPC_1/PPC0 CRC计算结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_4p_p1_p0 : 32; /* RO, reset: 0x00000000, 4PPC 38bit场景下PPC_0/PPC_1这两个CRC16计算结果：\n[31:16]:4PPC场景下PPC_1 CRC16计算单元的计算结果\n[15:0] :4PPC场景下PPC_0 CRC16计算单元的计算结果 */
    } reg;
} dpu_v_pre_pipe_top_crc_res_4pw38_low_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_res_4pw38_high_32_t
  * @address     0x00cc
  * @brief       4PPC 38bit数据PPC_3/PPC2 CRC计算结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_4p_p3_p2 : 32; /* RO, reset: 0x00000000, 4PPC 38bit场景下PPC_2/PPC_3这两个CRC16计算结果：\n[31:16]:4PPC场景下PPC_3 CRC16计算单元的计算结果\n[15:0] :4PPC场景下PPC_2 CRC16计算单元的计算结果 */
    } reg;
} dpu_v_pre_pipe_top_crc_res_4pw38_high_32_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_init_2pw44_t
  * @address     0x00d0
  * @brief       2PPC 44bit数据CRC计算init值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w44_2p_init : 32; /* RW, reset: 0x00000000, 2PPC 44bit场景下PPC_0/PPC_1这两个CRC16检测模块init配置：\n[31:16]:PPC_1 44bit数据的CRC计算init \n[15:0] :PPC_0 44bit数据的CRC计算init */
    } reg;
} dpu_v_pre_pipe_top_crc_init_2pw44_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_xor_2pw44_t
  * @address     0x00d4
  * @brief       2PPC 44bit数据CRC计算xor值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w44_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC 44bit场景下PPC_0/PPC_1这两个CRC16检测模块xor_out配置：\n[31:16]:PPC_1 44bit数据的CRC16 xor_out配置\n[15:0] :PPC_0 44bit数据的CRC16 xor_out配置 */
    } reg;
} dpu_v_pre_pipe_top_crc_xor_2pw44_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_res_2pw44_t
  * @address     0x00d8
  * @brief       2PPC 44bit数据PPC_1/PPC0 CRC计算结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w44_out_2p : 32; /* RO, reset: 0x00000000, 2PPC 44bit场景下PPC_0/PPC_1这两个CRC16计算结果：\n[31:16]:PPC_1 CRC16计算单元的计算结果\n[15:0] :PPC_0 CRC16计算单元的计算结果 */
    } reg;
} dpu_v_pre_pipe_top_crc_res_2pw44_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_init_2pw38_t
  * @address     0x00dc
  * @brief       2PPC 38bit数据CRC计算init值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_2p_init : 32; /* RW, reset: 0x00000000, 2PPC 38bit场景下PPC_0/PPC_1这两个CRC16检测模块init配置：\n[31:16]:PPC_1 38bit数据的CRC计算init \n[15:0] :PPC_0 38bit数据的CRC计算init */
    } reg;
} dpu_v_pre_pipe_top_crc_init_2pw38_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_xor_2pw38_t
  * @address     0x00e0
  * @brief       2PPC 38bit数据CRC计算xor值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_2p_xor_out : 32; /* RW, reset: 0x00000000, 2PPC 38bit场景下PPC_0/PPC_1这两个CRC16检测模块xor_out配置：\n[31:16]:PPC_1 44bit数据的CRC16 xor_out配置\n[15:0] :PPC_0 44bit数据的CRC16 xor_out配置 */
    } reg;
} dpu_v_pre_pipe_top_crc_xor_2pw38_t;
/**
  * @union       dpu_v_pre_pipe_top_crc_res_2pw38_t
  * @address     0x00e4
  * @brief       2PPC 38bit数据PPC_1/PPC0 CRC计算结果
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crc_w38_out_2p : 32; /* RO, reset: 0x00000000, 2PPC 38bit场景下PPC_0/PPC_1这两个CRC16计算结果：\n[31:16]:PPC_1 CRC16计算单元的计算结果\n[15:0] :PPC_0 CRC16计算单元的计算结果 */
    } reg;
} dpu_v_pre_pipe_top_crc_res_2pw38_t;
/**
  * @union       dpu_v_pre_pipe_top_v_pipe_blank_t
  * @address     0x00e8
  * @brief       V_PrePipe的hblank和\nvblank
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hblank_th_cfg :  8; /* RW, reset: 0x00, 两行像素之间的blank阈值 */
        unsigned int vblank_th_cfg :  8; /* RW, reset: 0x00, 一帧开始frame_start到第一个有效像素之间的blank阈值 */
        unsigned int reserved_0    : 16; /* NA, reserved */
    } reg;
} dpu_v_pre_pipe_top_v_pipe_blank_t;
/**
  * @union       dpu_v_pre_pipe_top_prepipe_int_int_raw_t
  * @address     0x00f0
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:lbus_err_irq_raw,W1C，复位值为0 0xf4:lbus_err_irq_force,W1S，复位值为0 0xf8:lbus_err_irq_mask,RW，复位值为1 0xfc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe_irq_raw : 32; /* W1C, reset: 0x00000000, prepipe中断，\nbit[0]:int_scl_1d_scl_2d, 当1dscl垂直开关和2dscl总开关同时enable时，该pulse拉高。\nbit[31:1]:rsvd raw, default 0 */
    } reg;
} dpu_v_pre_pipe_top_prepipe_int_int_raw_t;
/**
  * @union       dpu_v_pre_pipe_top_prepipe_int_int_force_t
  * @address     0x00f4
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:lbus_err_irq_raw,W1C，复位值为0 0xf4:lbus_err_irq_force,W1S，复位值为0 0xf8:lbus_err_irq_mask,RW，复位值为1 0xfc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe_irq_raw : 32; /* W1S, reset: 0x00000000, prepipe中断，\nbit[0]:int_scl_1d_scl_2d, 当1dscl垂直开关和2dscl总开关同时enable时，该pulse拉高。\nbit[31:1]:rsvd force, write 1 set, debug use */
    } reg;
} dpu_v_pre_pipe_top_prepipe_int_int_force_t;
/**
  * @union       dpu_v_pre_pipe_top_prepipe_int_int_mask_t
  * @address     0x00f8
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:lbus_err_irq_raw,W1C，复位值为0 0xf4:lbus_err_irq_force,W1S，复位值为0 0xf8:lbus_err_irq_mask,RW，复位值为1 0xfc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe_irq_mask : 32; /* RW, reset: 0xffffffff, prepipe中断，\nbit[0]:int_scl_1d_scl_2d, 当1dscl垂直开关和2dscl总开关同时enable时，该pulse拉高。\nbit[31:1]:rsvd mask, default 1, int off */
    } reg;
} dpu_v_pre_pipe_top_prepipe_int_int_mask_t;
/**
  * @union       dpu_v_pre_pipe_top_prepipe_int_int_status_t
  * @address     0x00fc
  * @brief       一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xf0:lbus_err_irq_raw,W1C，复位值为0 0xf4:lbus_err_irq_force,W1S，复位值为0 0xf8:lbus_err_irq_mask,RW，复位值为1 0xfc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe_irq_status : 32; /* RO, reset: 0x00000000, prepipe中断，\nbit[0]:int_scl_1d_scl_2d, 当1dscl垂直开关和2dscl总开关同时enable时，该pulse拉高。\nbit[31:1]:rsvd stauts default 0 */
    } reg;
} dpu_v_pre_pipe_top_prepipe_int_int_status_t;


#endif /* __DPU_V_PRE_PIPE_TOP_REGIF_H__ */
