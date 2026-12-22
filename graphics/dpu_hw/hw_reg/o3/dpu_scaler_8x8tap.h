/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_scaler_8x8tap
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 3KiB
 * GenerateDate : 2024-12-19 19:25:48
 * author/date  : 2024.8.27/liuhongyu3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_SCALER_8X8TAP_REGIF_H__
#define __DPU_SCALER_8X8TAP_REGIF_H__

#define DPU_SCALER_8X8TAP_REG_DEFAULT_NS                      0x0000
#define DPU_SCALER_8X8TAP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT               0 /* reg_default_ns, W1P, 1 bit */
#define DPU_SCALER_8X8TAP_REG_DEFAULT_SE                      0x0004
#define DPU_SCALER_8X8TAP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT               0 /* reg_default_se, W1P, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS                        0x000c
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                0
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                 0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                1
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                 0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                 2
#define DPU_SCALER_8X8TAP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                  0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE                        0x0010
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT             0
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK              0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT             1
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK              0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT              2
#define DPU_SCALER_8X8TAP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK               0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_SCALER_8X8TAP_FORCE_PULSE                         0x0014
#define DPU_SCALER_8X8TAP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT              0 /* force_update_pulse, W1P, 1 bit */
#define DPU_SCALER_8X8TAP_FORCE_PULSE_SE                      0x0018
#define DPU_SCALER_8X8TAP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT        0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_SCALER_8X8TAP_SECU_EN                             0x001c
#define DPU_SCALER_8X8TAP_SECU_EN_SECU_EN_SHIFT                             0
#define DPU_SCALER_8X8TAP_SECU_EN_SECU_EN_MASK                              0x00000001 /* secu_en, RW, 1 bit */
#define DPU_SCALER_8X8TAP_SCL_EN                              0x0040
#define DPU_SCALER_8X8TAP_SCL_EN_SCL8X8_EN_SHIFT                            0
#define DPU_SCALER_8X8TAP_SCL_EN_SCL8X8_EN_MASK                             0x00000001 /* scl8x8_en, RW, 1 bit */
#define DPU_SCALER_8X8TAP_VH_ENABLE                           0x0044
#define DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_HOR_ENABLE_SHIFT                 0
#define DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_HOR_ENABLE_MASK                  0x00000001 /* m_nscl_hor_enable, RW, 1 bit */
#define DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_VER_ENABLE_SHIFT                 1
#define DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_VER_ENABLE_MASK                  0x00000002 /* m_nscl_ver_enable, RW, 1 bit */
#define DPU_SCALER_8X8TAP_SCL_INPUTSIZE                       0x0050
#define DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_WIDTH_SHIFT            0
#define DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_WIDTH_MASK             0x0000ffff /* m_nscl_input_width, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_HEIGHT_SHIFT           16
#define DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_HEIGHT_MASK            0xffff0000 /* m_nscl_input_height, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE                      0x0054
#define DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_WIDTH_SHIFT          0
#define DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_WIDTH_MASK           0x0000ffff /* m_nscl_output_width, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_HEIGHT_SHIFT         16
#define DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_HEIGHT_MASK          0xffff0000 /* m_nscl_output_height, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE1                   0x0058
#define DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32                  0x005c
#define DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32_M_NSCL_HOR_INIT_PHASE_H1B_SHIFT 0
#define DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32_M_NSCL_HOR_INIT_PHASE_H1B_MASK  0x00000001 /* m_nscl_hor_init_phase_h1b, RW, 1 bit */
#define DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE1                   0x0060
#define DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32                  0x0064
#define DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32_M_NSCL_VER_INIT_PHASE_H1B_SHIFT 0
#define DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32_M_NSCL_VER_INIT_PHASE_H1B_MASK  0x00000001 /* m_nscl_ver_init_phase_h1b, RW, 1 bit */
#define DPU_SCALER_8X8TAP_SCL_H_DELTA_PHASE                   0x0068
#define DPU_SCALER_8X8TAP_SCL_H_DELTA_PHASE_M_NSCL_HOR_DELTA_PHASE_SHIFT    0
#define DPU_SCALER_8X8TAP_SCL_H_DELTA_PHASE_M_NSCL_HOR_DELTA_PHASE_MASK     0x000fffff /* m_nscl_hor_delta_phase, RW, 20 bit */
#define DPU_SCALER_8X8TAP_SCL_V_DELTA_PHASE                   0x006c
#define DPU_SCALER_8X8TAP_SCL_V_DELTA_PHASE_M_NSCL_VER_DELTA_PHASE_SHIFT    0
#define DPU_SCALER_8X8TAP_SCL_V_DELTA_PHASE_M_NSCL_VER_DELTA_PHASE_MASK     0x000fffff /* m_nscl_ver_delta_phase, RW, 20 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_0                          0x0070
#define DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF0_SHIFT                 0
#define DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF0_MASK                  0x0000ffff /* m_nscl_hor_coef0, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF1_SHIFT                 16
#define DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF1_MASK                  0xffff0000 /* m_nscl_hor_coef1, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_1                          0x0074
#define DPU_SCALER_8X8TAP_SCL_COEF_1_M_NSCL_HOR_COEF2_SHIFT                 0
#define DPU_SCALER_8X8TAP_SCL_COEF_1_M_NSCL_HOR_COEF2_MASK                  0x0000ffff /* m_nscl_hor_coef2, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_1_M_NSCL_HOR_COEF3_SHIFT                 16
#define DPU_SCALER_8X8TAP_SCL_COEF_1_M_NSCL_HOR_COEF3_MASK                  0xffff0000 /* m_nscl_hor_coef3, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_2                          0x0078
#define DPU_SCALER_8X8TAP_SCL_COEF_2_M_NSCL_HOR_COEF4_SHIFT                 0
#define DPU_SCALER_8X8TAP_SCL_COEF_2_M_NSCL_HOR_COEF4_MASK                  0x0000ffff /* m_nscl_hor_coef4, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_2_M_NSCL_HOR_COEF5_SHIFT                 16
#define DPU_SCALER_8X8TAP_SCL_COEF_2_M_NSCL_HOR_COEF5_MASK                  0xffff0000 /* m_nscl_hor_coef5, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_3                          0x007c
#define DPU_SCALER_8X8TAP_SCL_COEF_3_M_NSCL_HOR_COEF6_SHIFT                 0
#define DPU_SCALER_8X8TAP_SCL_COEF_3_M_NSCL_HOR_COEF6_MASK                  0x0000ffff /* m_nscl_hor_coef6, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_3_M_NSCL_HOR_COEF7_SHIFT                 16
#define DPU_SCALER_8X8TAP_SCL_COEF_3_M_NSCL_HOR_COEF7_MASK                  0xffff0000 /* m_nscl_hor_coef7, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_4                          0x0080
#define DPU_SCALER_8X8TAP_SCL_COEF_4_M_NSCL_HOR_COEF8_SHIFT                 0
#define DPU_SCALER_8X8TAP_SCL_COEF_4_M_NSCL_HOR_COEF8_MASK                  0x0000ffff /* m_nscl_hor_coef8, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_4_M_NSCL_HOR_COEF9_SHIFT                 16
#define DPU_SCALER_8X8TAP_SCL_COEF_4_M_NSCL_HOR_COEF9_MASK                  0xffff0000 /* m_nscl_hor_coef9, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_5                          0x0084
#define DPU_SCALER_8X8TAP_SCL_COEF_5_M_NSCL_HOR_COEF10_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_5_M_NSCL_HOR_COEF10_MASK                 0x0000ffff /* m_nscl_hor_coef10, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_5_M_NSCL_HOR_COEF11_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_5_M_NSCL_HOR_COEF11_MASK                 0xffff0000 /* m_nscl_hor_coef11, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_6                          0x0088
#define DPU_SCALER_8X8TAP_SCL_COEF_6_M_NSCL_HOR_COEF12_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_6_M_NSCL_HOR_COEF12_MASK                 0x0000ffff /* m_nscl_hor_coef12, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_6_M_NSCL_HOR_COEF13_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_6_M_NSCL_HOR_COEF13_MASK                 0xffff0000 /* m_nscl_hor_coef13, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_7                          0x008c
#define DPU_SCALER_8X8TAP_SCL_COEF_7_M_NSCL_HOR_COEF14_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_7_M_NSCL_HOR_COEF14_MASK                 0x0000ffff /* m_nscl_hor_coef14, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_7_M_NSCL_HOR_COEF15_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_7_M_NSCL_HOR_COEF15_MASK                 0xffff0000 /* m_nscl_hor_coef15, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_8                          0x0090
#define DPU_SCALER_8X8TAP_SCL_COEF_8_M_NSCL_HOR_COEF16_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_8_M_NSCL_HOR_COEF16_MASK                 0x0000ffff /* m_nscl_hor_coef16, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_8_M_NSCL_HOR_COEF17_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_8_M_NSCL_HOR_COEF17_MASK                 0xffff0000 /* m_nscl_hor_coef17, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_9                          0x0094
#define DPU_SCALER_8X8TAP_SCL_COEF_9_M_NSCL_HOR_COEF18_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_9_M_NSCL_HOR_COEF18_MASK                 0x0000ffff /* m_nscl_hor_coef18, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_9_M_NSCL_HOR_COEF19_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_9_M_NSCL_HOR_COEF19_MASK                 0xffff0000 /* m_nscl_hor_coef19, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_10                         0x0098
#define DPU_SCALER_8X8TAP_SCL_COEF_10_M_NSCL_HOR_COEF20_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_10_M_NSCL_HOR_COEF20_MASK                0x0000ffff /* m_nscl_hor_coef20, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_10_M_NSCL_HOR_COEF21_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_10_M_NSCL_HOR_COEF21_MASK                0xffff0000 /* m_nscl_hor_coef21, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_11                         0x009c
#define DPU_SCALER_8X8TAP_SCL_COEF_11_M_NSCL_HOR_COEF22_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_11_M_NSCL_HOR_COEF22_MASK                0x0000ffff /* m_nscl_hor_coef22, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_11_M_NSCL_HOR_COEF23_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_11_M_NSCL_HOR_COEF23_MASK                0xffff0000 /* m_nscl_hor_coef23, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_12                         0x00a0
#define DPU_SCALER_8X8TAP_SCL_COEF_12_M_NSCL_HOR_COEF24_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_12_M_NSCL_HOR_COEF24_MASK                0x0000ffff /* m_nscl_hor_coef24, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_12_M_NSCL_HOR_COEF25_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_12_M_NSCL_HOR_COEF25_MASK                0xffff0000 /* m_nscl_hor_coef25, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_13                         0x00a4
#define DPU_SCALER_8X8TAP_SCL_COEF_13_M_NSCL_HOR_COEF26_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_13_M_NSCL_HOR_COEF26_MASK                0x0000ffff /* m_nscl_hor_coef26, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_13_M_NSCL_HOR_COEF27_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_13_M_NSCL_HOR_COEF27_MASK                0xffff0000 /* m_nscl_hor_coef27, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_14                         0x00a8
#define DPU_SCALER_8X8TAP_SCL_COEF_14_M_NSCL_HOR_COEF28_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_14_M_NSCL_HOR_COEF28_MASK                0x0000ffff /* m_nscl_hor_coef28, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_14_M_NSCL_HOR_COEF29_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_14_M_NSCL_HOR_COEF29_MASK                0xffff0000 /* m_nscl_hor_coef29, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_15                         0x00ac
#define DPU_SCALER_8X8TAP_SCL_COEF_15_M_NSCL_HOR_COEF30_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_15_M_NSCL_HOR_COEF30_MASK                0x0000ffff /* m_nscl_hor_coef30, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_15_M_NSCL_HOR_COEF31_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_15_M_NSCL_HOR_COEF31_MASK                0xffff0000 /* m_nscl_hor_coef31, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_16                         0x00b0
#define DPU_SCALER_8X8TAP_SCL_COEF_16_M_NSCL_HOR_COEF32_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_16_M_NSCL_HOR_COEF32_MASK                0x0000ffff /* m_nscl_hor_coef32, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_16_M_NSCL_HOR_COEF33_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_16_M_NSCL_HOR_COEF33_MASK                0xffff0000 /* m_nscl_hor_coef33, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_17                         0x00b4
#define DPU_SCALER_8X8TAP_SCL_COEF_17_M_NSCL_HOR_COEF34_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_17_M_NSCL_HOR_COEF34_MASK                0x0000ffff /* m_nscl_hor_coef34, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_17_M_NSCL_HOR_COEF35_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_17_M_NSCL_HOR_COEF35_MASK                0xffff0000 /* m_nscl_hor_coef35, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_18                         0x00b8
#define DPU_SCALER_8X8TAP_SCL_COEF_18_M_NSCL_HOR_COEF36_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_18_M_NSCL_HOR_COEF36_MASK                0x0000ffff /* m_nscl_hor_coef36, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_18_M_NSCL_HOR_COEF37_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_18_M_NSCL_HOR_COEF37_MASK                0xffff0000 /* m_nscl_hor_coef37, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_19                         0x00bc
#define DPU_SCALER_8X8TAP_SCL_COEF_19_M_NSCL_HOR_COEF38_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_19_M_NSCL_HOR_COEF38_MASK                0x0000ffff /* m_nscl_hor_coef38, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_19_M_NSCL_HOR_COEF39_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_19_M_NSCL_HOR_COEF39_MASK                0xffff0000 /* m_nscl_hor_coef39, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_20                         0x00c0
#define DPU_SCALER_8X8TAP_SCL_COEF_20_M_NSCL_HOR_COEF40_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_20_M_NSCL_HOR_COEF40_MASK                0x0000ffff /* m_nscl_hor_coef40, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_20_M_NSCL_HOR_COEF41_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_20_M_NSCL_HOR_COEF41_MASK                0xffff0000 /* m_nscl_hor_coef41, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_21                         0x00c4
#define DPU_SCALER_8X8TAP_SCL_COEF_21_M_NSCL_HOR_COEF42_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_21_M_NSCL_HOR_COEF42_MASK                0x0000ffff /* m_nscl_hor_coef42, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_21_M_NSCL_HOR_COEF43_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_21_M_NSCL_HOR_COEF43_MASK                0xffff0000 /* m_nscl_hor_coef43, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_22                         0x00c8
#define DPU_SCALER_8X8TAP_SCL_COEF_22_M_NSCL_HOR_COEF44_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_22_M_NSCL_HOR_COEF44_MASK                0x0000ffff /* m_nscl_hor_coef44, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_22_M_NSCL_HOR_COEF45_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_22_M_NSCL_HOR_COEF45_MASK                0xffff0000 /* m_nscl_hor_coef45, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_23                         0x00cc
#define DPU_SCALER_8X8TAP_SCL_COEF_23_M_NSCL_HOR_COEF46_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_23_M_NSCL_HOR_COEF46_MASK                0x0000ffff /* m_nscl_hor_coef46, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_23_M_NSCL_HOR_COEF47_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_23_M_NSCL_HOR_COEF47_MASK                0xffff0000 /* m_nscl_hor_coef47, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_24                         0x00d0
#define DPU_SCALER_8X8TAP_SCL_COEF_24_M_NSCL_HOR_COEF48_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_24_M_NSCL_HOR_COEF48_MASK                0x0000ffff /* m_nscl_hor_coef48, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_24_M_NSCL_HOR_COEF49_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_24_M_NSCL_HOR_COEF49_MASK                0xffff0000 /* m_nscl_hor_coef49, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_25                         0x00d4
#define DPU_SCALER_8X8TAP_SCL_COEF_25_M_NSCL_HOR_COEF50_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_25_M_NSCL_HOR_COEF50_MASK                0x0000ffff /* m_nscl_hor_coef50, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_25_M_NSCL_HOR_COEF51_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_25_M_NSCL_HOR_COEF51_MASK                0xffff0000 /* m_nscl_hor_coef51, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_26                         0x00d8
#define DPU_SCALER_8X8TAP_SCL_COEF_26_M_NSCL_HOR_COEF52_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_26_M_NSCL_HOR_COEF52_MASK                0x0000ffff /* m_nscl_hor_coef52, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_26_M_NSCL_HOR_COEF53_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_26_M_NSCL_HOR_COEF53_MASK                0xffff0000 /* m_nscl_hor_coef53, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_27                         0x00dc
#define DPU_SCALER_8X8TAP_SCL_COEF_27_M_NSCL_HOR_COEF54_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_27_M_NSCL_HOR_COEF54_MASK                0x0000ffff /* m_nscl_hor_coef54, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_27_M_NSCL_HOR_COEF55_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_27_M_NSCL_HOR_COEF55_MASK                0xffff0000 /* m_nscl_hor_coef55, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_28                         0x00e0
#define DPU_SCALER_8X8TAP_SCL_COEF_28_M_NSCL_HOR_COEF56_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_28_M_NSCL_HOR_COEF56_MASK                0x0000ffff /* m_nscl_hor_coef56, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_28_M_NSCL_HOR_COEF57_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_28_M_NSCL_HOR_COEF57_MASK                0xffff0000 /* m_nscl_hor_coef57, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_29                         0x00e4
#define DPU_SCALER_8X8TAP_SCL_COEF_29_M_NSCL_HOR_COEF58_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_29_M_NSCL_HOR_COEF58_MASK                0x0000ffff /* m_nscl_hor_coef58, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_29_M_NSCL_HOR_COEF59_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_29_M_NSCL_HOR_COEF59_MASK                0xffff0000 /* m_nscl_hor_coef59, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_30                         0x00e8
#define DPU_SCALER_8X8TAP_SCL_COEF_30_M_NSCL_HOR_COEF60_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_30_M_NSCL_HOR_COEF60_MASK                0x0000ffff /* m_nscl_hor_coef60, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_30_M_NSCL_HOR_COEF61_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_30_M_NSCL_HOR_COEF61_MASK                0xffff0000 /* m_nscl_hor_coef61, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_31                         0x00ec
#define DPU_SCALER_8X8TAP_SCL_COEF_31_M_NSCL_HOR_COEF62_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_31_M_NSCL_HOR_COEF62_MASK                0x0000ffff /* m_nscl_hor_coef62, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_31_M_NSCL_HOR_COEF63_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_31_M_NSCL_HOR_COEF63_MASK                0xffff0000 /* m_nscl_hor_coef63, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_32                         0x00f0
#define DPU_SCALER_8X8TAP_SCL_COEF_32_M_NSCL_HOR_COEF64_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_32_M_NSCL_HOR_COEF64_MASK                0x0000ffff /* m_nscl_hor_coef64, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_32_M_NSCL_HOR_COEF65_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_32_M_NSCL_HOR_COEF65_MASK                0xffff0000 /* m_nscl_hor_coef65, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_33                         0x00f4
#define DPU_SCALER_8X8TAP_SCL_COEF_33_M_NSCL_HOR_COEF66_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_33_M_NSCL_HOR_COEF66_MASK                0x0000ffff /* m_nscl_hor_coef66, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_33_M_NSCL_HOR_COEF67_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_33_M_NSCL_HOR_COEF67_MASK                0xffff0000 /* m_nscl_hor_coef67, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_34                         0x00f8
#define DPU_SCALER_8X8TAP_SCL_COEF_34_M_NSCL_HOR_COEF68_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_34_M_NSCL_HOR_COEF68_MASK                0x0000ffff /* m_nscl_hor_coef68, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_34_M_NSCL_HOR_COEF69_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_34_M_NSCL_HOR_COEF69_MASK                0xffff0000 /* m_nscl_hor_coef69, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_35                         0x00fc
#define DPU_SCALER_8X8TAP_SCL_COEF_35_M_NSCL_HOR_COEF70_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_35_M_NSCL_HOR_COEF70_MASK                0x0000ffff /* m_nscl_hor_coef70, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_35_M_NSCL_HOR_COEF71_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_35_M_NSCL_HOR_COEF71_MASK                0xffff0000 /* m_nscl_hor_coef71, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_36                         0x0100
#define DPU_SCALER_8X8TAP_SCL_COEF_36_M_NSCL_HOR_COEF72_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_36_M_NSCL_HOR_COEF72_MASK                0x0000ffff /* m_nscl_hor_coef72, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_36_M_NSCL_HOR_COEF73_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_36_M_NSCL_HOR_COEF73_MASK                0xffff0000 /* m_nscl_hor_coef73, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_37                         0x0104
#define DPU_SCALER_8X8TAP_SCL_COEF_37_M_NSCL_HOR_COEF74_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_37_M_NSCL_HOR_COEF74_MASK                0x0000ffff /* m_nscl_hor_coef74, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_37_M_NSCL_HOR_COEF75_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_37_M_NSCL_HOR_COEF75_MASK                0xffff0000 /* m_nscl_hor_coef75, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_38                         0x0108
#define DPU_SCALER_8X8TAP_SCL_COEF_38_M_NSCL_HOR_COEF76_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_38_M_NSCL_HOR_COEF76_MASK                0x0000ffff /* m_nscl_hor_coef76, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_38_M_NSCL_HOR_COEF77_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_38_M_NSCL_HOR_COEF77_MASK                0xffff0000 /* m_nscl_hor_coef77, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_39                         0x010c
#define DPU_SCALER_8X8TAP_SCL_COEF_39_M_NSCL_HOR_COEF78_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_39_M_NSCL_HOR_COEF78_MASK                0x0000ffff /* m_nscl_hor_coef78, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_39_M_NSCL_HOR_COEF79_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_39_M_NSCL_HOR_COEF79_MASK                0xffff0000 /* m_nscl_hor_coef79, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_40                         0x0110
#define DPU_SCALER_8X8TAP_SCL_COEF_40_M_NSCL_HOR_COEF80_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_40_M_NSCL_HOR_COEF80_MASK                0x0000ffff /* m_nscl_hor_coef80, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_40_M_NSCL_HOR_COEF81_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_40_M_NSCL_HOR_COEF81_MASK                0xffff0000 /* m_nscl_hor_coef81, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_41                         0x0114
#define DPU_SCALER_8X8TAP_SCL_COEF_41_M_NSCL_HOR_COEF82_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_41_M_NSCL_HOR_COEF82_MASK                0x0000ffff /* m_nscl_hor_coef82, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_41_M_NSCL_HOR_COEF83_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_41_M_NSCL_HOR_COEF83_MASK                0xffff0000 /* m_nscl_hor_coef83, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_42                         0x0118
#define DPU_SCALER_8X8TAP_SCL_COEF_42_M_NSCL_HOR_COEF84_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_42_M_NSCL_HOR_COEF84_MASK                0x0000ffff /* m_nscl_hor_coef84, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_42_M_NSCL_HOR_COEF85_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_42_M_NSCL_HOR_COEF85_MASK                0xffff0000 /* m_nscl_hor_coef85, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_43                         0x011c
#define DPU_SCALER_8X8TAP_SCL_COEF_43_M_NSCL_HOR_COEF86_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_43_M_NSCL_HOR_COEF86_MASK                0x0000ffff /* m_nscl_hor_coef86, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_43_M_NSCL_HOR_COEF87_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_43_M_NSCL_HOR_COEF87_MASK                0xffff0000 /* m_nscl_hor_coef87, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_44                         0x0120
#define DPU_SCALER_8X8TAP_SCL_COEF_44_M_NSCL_HOR_COEF88_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_44_M_NSCL_HOR_COEF88_MASK                0x0000ffff /* m_nscl_hor_coef88, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_44_M_NSCL_HOR_COEF89_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_44_M_NSCL_HOR_COEF89_MASK                0xffff0000 /* m_nscl_hor_coef89, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_45                         0x0124
#define DPU_SCALER_8X8TAP_SCL_COEF_45_M_NSCL_HOR_COEF90_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_45_M_NSCL_HOR_COEF90_MASK                0x0000ffff /* m_nscl_hor_coef90, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_45_M_NSCL_HOR_COEF91_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_45_M_NSCL_HOR_COEF91_MASK                0xffff0000 /* m_nscl_hor_coef91, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_46                         0x0128
#define DPU_SCALER_8X8TAP_SCL_COEF_46_M_NSCL_HOR_COEF92_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_46_M_NSCL_HOR_COEF92_MASK                0x0000ffff /* m_nscl_hor_coef92, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_46_M_NSCL_HOR_COEF93_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_46_M_NSCL_HOR_COEF93_MASK                0xffff0000 /* m_nscl_hor_coef93, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_47                         0x012c
#define DPU_SCALER_8X8TAP_SCL_COEF_47_M_NSCL_HOR_COEF94_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_47_M_NSCL_HOR_COEF94_MASK                0x0000ffff /* m_nscl_hor_coef94, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_47_M_NSCL_HOR_COEF95_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_47_M_NSCL_HOR_COEF95_MASK                0xffff0000 /* m_nscl_hor_coef95, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_48                         0x0130
#define DPU_SCALER_8X8TAP_SCL_COEF_48_M_NSCL_HOR_COEF96_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_48_M_NSCL_HOR_COEF96_MASK                0x0000ffff /* m_nscl_hor_coef96, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_48_M_NSCL_HOR_COEF97_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_48_M_NSCL_HOR_COEF97_MASK                0xffff0000 /* m_nscl_hor_coef97, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_49                         0x0134
#define DPU_SCALER_8X8TAP_SCL_COEF_49_M_NSCL_HOR_COEF98_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_49_M_NSCL_HOR_COEF98_MASK                0x0000ffff /* m_nscl_hor_coef98, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_49_M_NSCL_HOR_COEF99_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_49_M_NSCL_HOR_COEF99_MASK                0xffff0000 /* m_nscl_hor_coef99, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_50                         0x0138
#define DPU_SCALER_8X8TAP_SCL_COEF_50_M_NSCL_HOR_COEF100_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_50_M_NSCL_HOR_COEF100_MASK               0x0000ffff /* m_nscl_hor_coef100, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_50_M_NSCL_HOR_COEF101_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_50_M_NSCL_HOR_COEF101_MASK               0xffff0000 /* m_nscl_hor_coef101, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_51                         0x013c
#define DPU_SCALER_8X8TAP_SCL_COEF_51_M_NSCL_HOR_COEF102_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_51_M_NSCL_HOR_COEF102_MASK               0x0000ffff /* m_nscl_hor_coef102, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_51_M_NSCL_HOR_COEF103_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_51_M_NSCL_HOR_COEF103_MASK               0xffff0000 /* m_nscl_hor_coef103, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_52                         0x0140
#define DPU_SCALER_8X8TAP_SCL_COEF_52_M_NSCL_HOR_COEF104_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_52_M_NSCL_HOR_COEF104_MASK               0x0000ffff /* m_nscl_hor_coef104, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_52_M_NSCL_HOR_COEF105_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_52_M_NSCL_HOR_COEF105_MASK               0xffff0000 /* m_nscl_hor_coef105, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_53                         0x0144
#define DPU_SCALER_8X8TAP_SCL_COEF_53_M_NSCL_HOR_COEF106_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_53_M_NSCL_HOR_COEF106_MASK               0x0000ffff /* m_nscl_hor_coef106, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_53_M_NSCL_HOR_COEF107_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_53_M_NSCL_HOR_COEF107_MASK               0xffff0000 /* m_nscl_hor_coef107, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_54                         0x0148
#define DPU_SCALER_8X8TAP_SCL_COEF_54_M_NSCL_HOR_COEF108_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_54_M_NSCL_HOR_COEF108_MASK               0x0000ffff /* m_nscl_hor_coef108, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_54_M_NSCL_HOR_COEF109_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_54_M_NSCL_HOR_COEF109_MASK               0xffff0000 /* m_nscl_hor_coef109, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_55                         0x014c
#define DPU_SCALER_8X8TAP_SCL_COEF_55_M_NSCL_HOR_COEF110_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_55_M_NSCL_HOR_COEF110_MASK               0x0000ffff /* m_nscl_hor_coef110, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_55_M_NSCL_HOR_COEF111_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_55_M_NSCL_HOR_COEF111_MASK               0xffff0000 /* m_nscl_hor_coef111, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_56                         0x0150
#define DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF0_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF0_MASK                 0x0000ffff /* m_nscl_ver_coef0, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF1_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF1_MASK                 0xffff0000 /* m_nscl_ver_coef1, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_57                         0x0154
#define DPU_SCALER_8X8TAP_SCL_COEF_57_M_NSCL_VER_COEF2_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_57_M_NSCL_VER_COEF2_MASK                 0x0000ffff /* m_nscl_ver_coef2, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_57_M_NSCL_VER_COEF3_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_57_M_NSCL_VER_COEF3_MASK                 0xffff0000 /* m_nscl_ver_coef3, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_58                         0x0158
#define DPU_SCALER_8X8TAP_SCL_COEF_58_M_NSCL_VER_COEF4_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_58_M_NSCL_VER_COEF4_MASK                 0x0000ffff /* m_nscl_ver_coef4, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_58_M_NSCL_VER_COEF5_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_58_M_NSCL_VER_COEF5_MASK                 0xffff0000 /* m_nscl_ver_coef5, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_59                         0x015c
#define DPU_SCALER_8X8TAP_SCL_COEF_59_M_NSCL_VER_COEF6_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_59_M_NSCL_VER_COEF6_MASK                 0x0000ffff /* m_nscl_ver_coef6, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_59_M_NSCL_VER_COEF7_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_59_M_NSCL_VER_COEF7_MASK                 0xffff0000 /* m_nscl_ver_coef7, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_60                         0x0160
#define DPU_SCALER_8X8TAP_SCL_COEF_60_M_NSCL_VER_COEF8_SHIFT                0
#define DPU_SCALER_8X8TAP_SCL_COEF_60_M_NSCL_VER_COEF8_MASK                 0x0000ffff /* m_nscl_ver_coef8, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_60_M_NSCL_VER_COEF9_SHIFT                16
#define DPU_SCALER_8X8TAP_SCL_COEF_60_M_NSCL_VER_COEF9_MASK                 0xffff0000 /* m_nscl_ver_coef9, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_61                         0x0164
#define DPU_SCALER_8X8TAP_SCL_COEF_61_M_NSCL_VER_COEF10_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_61_M_NSCL_VER_COEF10_MASK                0x0000ffff /* m_nscl_ver_coef10, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_61_M_NSCL_VER_COEF11_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_61_M_NSCL_VER_COEF11_MASK                0xffff0000 /* m_nscl_ver_coef11, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_62                         0x0168
#define DPU_SCALER_8X8TAP_SCL_COEF_62_M_NSCL_VER_COEF12_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_62_M_NSCL_VER_COEF12_MASK                0x0000ffff /* m_nscl_ver_coef12, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_62_M_NSCL_VER_COEF13_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_62_M_NSCL_VER_COEF13_MASK                0xffff0000 /* m_nscl_ver_coef13, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_63                         0x016c
#define DPU_SCALER_8X8TAP_SCL_COEF_63_M_NSCL_VER_COEF14_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_63_M_NSCL_VER_COEF14_MASK                0x0000ffff /* m_nscl_ver_coef14, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_63_M_NSCL_VER_COEF15_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_63_M_NSCL_VER_COEF15_MASK                0xffff0000 /* m_nscl_ver_coef15, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_64                         0x0170
#define DPU_SCALER_8X8TAP_SCL_COEF_64_M_NSCL_VER_COEF16_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_64_M_NSCL_VER_COEF16_MASK                0x0000ffff /* m_nscl_ver_coef16, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_64_M_NSCL_VER_COEF17_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_64_M_NSCL_VER_COEF17_MASK                0xffff0000 /* m_nscl_ver_coef17, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_65                         0x0174
#define DPU_SCALER_8X8TAP_SCL_COEF_65_M_NSCL_VER_COEF18_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_65_M_NSCL_VER_COEF18_MASK                0x0000ffff /* m_nscl_ver_coef18, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_65_M_NSCL_VER_COEF19_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_65_M_NSCL_VER_COEF19_MASK                0xffff0000 /* m_nscl_ver_coef19, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_66                         0x0178
#define DPU_SCALER_8X8TAP_SCL_COEF_66_M_NSCL_VER_COEF20_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_66_M_NSCL_VER_COEF20_MASK                0x0000ffff /* m_nscl_ver_coef20, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_66_M_NSCL_VER_COEF21_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_66_M_NSCL_VER_COEF21_MASK                0xffff0000 /* m_nscl_ver_coef21, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_67                         0x017c
#define DPU_SCALER_8X8TAP_SCL_COEF_67_M_NSCL_VER_COEF22_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_67_M_NSCL_VER_COEF22_MASK                0x0000ffff /* m_nscl_ver_coef22, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_67_M_NSCL_VER_COEF23_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_67_M_NSCL_VER_COEF23_MASK                0xffff0000 /* m_nscl_ver_coef23, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_68                         0x0180
#define DPU_SCALER_8X8TAP_SCL_COEF_68_M_NSCL_VER_COEF24_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_68_M_NSCL_VER_COEF24_MASK                0x0000ffff /* m_nscl_ver_coef24, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_68_M_NSCL_VER_COEF25_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_68_M_NSCL_VER_COEF25_MASK                0xffff0000 /* m_nscl_ver_coef25, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_69                         0x0184
#define DPU_SCALER_8X8TAP_SCL_COEF_69_M_NSCL_VER_COEF26_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_69_M_NSCL_VER_COEF26_MASK                0x0000ffff /* m_nscl_ver_coef26, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_69_M_NSCL_VER_COEF27_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_69_M_NSCL_VER_COEF27_MASK                0xffff0000 /* m_nscl_ver_coef27, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_70                         0x0188
#define DPU_SCALER_8X8TAP_SCL_COEF_70_M_NSCL_VER_COEF28_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_70_M_NSCL_VER_COEF28_MASK                0x0000ffff /* m_nscl_ver_coef28, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_70_M_NSCL_VER_COEF29_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_70_M_NSCL_VER_COEF29_MASK                0xffff0000 /* m_nscl_ver_coef29, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_71                         0x018c
#define DPU_SCALER_8X8TAP_SCL_COEF_71_M_NSCL_VER_COEF30_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_71_M_NSCL_VER_COEF30_MASK                0x0000ffff /* m_nscl_ver_coef30, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_71_M_NSCL_VER_COEF31_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_71_M_NSCL_VER_COEF31_MASK                0xffff0000 /* m_nscl_ver_coef31, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_72                         0x0190
#define DPU_SCALER_8X8TAP_SCL_COEF_72_M_NSCL_VER_COEF32_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_72_M_NSCL_VER_COEF32_MASK                0x0000ffff /* m_nscl_ver_coef32, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_72_M_NSCL_VER_COEF33_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_72_M_NSCL_VER_COEF33_MASK                0xffff0000 /* m_nscl_ver_coef33, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_73                         0x0194
#define DPU_SCALER_8X8TAP_SCL_COEF_73_M_NSCL_VER_COEF34_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_73_M_NSCL_VER_COEF34_MASK                0x0000ffff /* m_nscl_ver_coef34, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_73_M_NSCL_VER_COEF35_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_73_M_NSCL_VER_COEF35_MASK                0xffff0000 /* m_nscl_ver_coef35, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_74                         0x0198
#define DPU_SCALER_8X8TAP_SCL_COEF_74_M_NSCL_VER_COEF36_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_74_M_NSCL_VER_COEF36_MASK                0x0000ffff /* m_nscl_ver_coef36, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_74_M_NSCL_VER_COEF37_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_74_M_NSCL_VER_COEF37_MASK                0xffff0000 /* m_nscl_ver_coef37, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_75                         0x019c
#define DPU_SCALER_8X8TAP_SCL_COEF_75_M_NSCL_VER_COEF38_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_75_M_NSCL_VER_COEF38_MASK                0x0000ffff /* m_nscl_ver_coef38, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_75_M_NSCL_VER_COEF39_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_75_M_NSCL_VER_COEF39_MASK                0xffff0000 /* m_nscl_ver_coef39, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_76                         0x01a0
#define DPU_SCALER_8X8TAP_SCL_COEF_76_M_NSCL_VER_COEF40_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_76_M_NSCL_VER_COEF40_MASK                0x0000ffff /* m_nscl_ver_coef40, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_76_M_NSCL_VER_COEF41_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_76_M_NSCL_VER_COEF41_MASK                0xffff0000 /* m_nscl_ver_coef41, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_77                         0x01a4
#define DPU_SCALER_8X8TAP_SCL_COEF_77_M_NSCL_VER_COEF42_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_77_M_NSCL_VER_COEF42_MASK                0x0000ffff /* m_nscl_ver_coef42, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_77_M_NSCL_VER_COEF43_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_77_M_NSCL_VER_COEF43_MASK                0xffff0000 /* m_nscl_ver_coef43, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_78                         0x01a8
#define DPU_SCALER_8X8TAP_SCL_COEF_78_M_NSCL_VER_COEF44_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_78_M_NSCL_VER_COEF44_MASK                0x0000ffff /* m_nscl_ver_coef44, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_78_M_NSCL_VER_COEF45_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_78_M_NSCL_VER_COEF45_MASK                0xffff0000 /* m_nscl_ver_coef45, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_79                         0x01ac
#define DPU_SCALER_8X8TAP_SCL_COEF_79_M_NSCL_VER_COEF46_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_79_M_NSCL_VER_COEF46_MASK                0x0000ffff /* m_nscl_ver_coef46, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_79_M_NSCL_VER_COEF47_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_79_M_NSCL_VER_COEF47_MASK                0xffff0000 /* m_nscl_ver_coef47, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_80                         0x01b0
#define DPU_SCALER_8X8TAP_SCL_COEF_80_M_NSCL_VER_COEF48_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_80_M_NSCL_VER_COEF48_MASK                0x0000ffff /* m_nscl_ver_coef48, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_80_M_NSCL_VER_COEF49_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_80_M_NSCL_VER_COEF49_MASK                0xffff0000 /* m_nscl_ver_coef49, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_81                         0x01b4
#define DPU_SCALER_8X8TAP_SCL_COEF_81_M_NSCL_VER_COEF50_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_81_M_NSCL_VER_COEF50_MASK                0x0000ffff /* m_nscl_ver_coef50, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_81_M_NSCL_VER_COEF51_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_81_M_NSCL_VER_COEF51_MASK                0xffff0000 /* m_nscl_ver_coef51, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_82                         0x01b8
#define DPU_SCALER_8X8TAP_SCL_COEF_82_M_NSCL_VER_COEF52_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_82_M_NSCL_VER_COEF52_MASK                0x0000ffff /* m_nscl_ver_coef52, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_82_M_NSCL_VER_COEF53_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_82_M_NSCL_VER_COEF53_MASK                0xffff0000 /* m_nscl_ver_coef53, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_83                         0x01bc
#define DPU_SCALER_8X8TAP_SCL_COEF_83_M_NSCL_VER_COEF54_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_83_M_NSCL_VER_COEF54_MASK                0x0000ffff /* m_nscl_ver_coef54, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_83_M_NSCL_VER_COEF55_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_83_M_NSCL_VER_COEF55_MASK                0xffff0000 /* m_nscl_ver_coef55, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_84                         0x01c0
#define DPU_SCALER_8X8TAP_SCL_COEF_84_M_NSCL_VER_COEF56_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_84_M_NSCL_VER_COEF56_MASK                0x0000ffff /* m_nscl_ver_coef56, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_84_M_NSCL_VER_COEF57_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_84_M_NSCL_VER_COEF57_MASK                0xffff0000 /* m_nscl_ver_coef57, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_85                         0x01c4
#define DPU_SCALER_8X8TAP_SCL_COEF_85_M_NSCL_VER_COEF58_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_85_M_NSCL_VER_COEF58_MASK                0x0000ffff /* m_nscl_ver_coef58, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_85_M_NSCL_VER_COEF59_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_85_M_NSCL_VER_COEF59_MASK                0xffff0000 /* m_nscl_ver_coef59, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_86                         0x01c8
#define DPU_SCALER_8X8TAP_SCL_COEF_86_M_NSCL_VER_COEF60_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_86_M_NSCL_VER_COEF60_MASK                0x0000ffff /* m_nscl_ver_coef60, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_86_M_NSCL_VER_COEF61_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_86_M_NSCL_VER_COEF61_MASK                0xffff0000 /* m_nscl_ver_coef61, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_87                         0x01cc
#define DPU_SCALER_8X8TAP_SCL_COEF_87_M_NSCL_VER_COEF62_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_87_M_NSCL_VER_COEF62_MASK                0x0000ffff /* m_nscl_ver_coef62, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_87_M_NSCL_VER_COEF63_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_87_M_NSCL_VER_COEF63_MASK                0xffff0000 /* m_nscl_ver_coef63, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_88                         0x01d0
#define DPU_SCALER_8X8TAP_SCL_COEF_88_M_NSCL_VER_COEF64_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_88_M_NSCL_VER_COEF64_MASK                0x0000ffff /* m_nscl_ver_coef64, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_88_M_NSCL_VER_COEF65_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_88_M_NSCL_VER_COEF65_MASK                0xffff0000 /* m_nscl_ver_coef65, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_89                         0x01d4
#define DPU_SCALER_8X8TAP_SCL_COEF_89_M_NSCL_VER_COEF66_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_89_M_NSCL_VER_COEF66_MASK                0x0000ffff /* m_nscl_ver_coef66, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_89_M_NSCL_VER_COEF67_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_89_M_NSCL_VER_COEF67_MASK                0xffff0000 /* m_nscl_ver_coef67, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_90                         0x01d8
#define DPU_SCALER_8X8TAP_SCL_COEF_90_M_NSCL_VER_COEF68_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_90_M_NSCL_VER_COEF68_MASK                0x0000ffff /* m_nscl_ver_coef68, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_90_M_NSCL_VER_COEF69_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_90_M_NSCL_VER_COEF69_MASK                0xffff0000 /* m_nscl_ver_coef69, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_91                         0x01dc
#define DPU_SCALER_8X8TAP_SCL_COEF_91_M_NSCL_VER_COEF70_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_91_M_NSCL_VER_COEF70_MASK                0x0000ffff /* m_nscl_ver_coef70, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_91_M_NSCL_VER_COEF71_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_91_M_NSCL_VER_COEF71_MASK                0xffff0000 /* m_nscl_ver_coef71, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_92                         0x01e0
#define DPU_SCALER_8X8TAP_SCL_COEF_92_M_NSCL_VER_COEF72_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_92_M_NSCL_VER_COEF72_MASK                0x0000ffff /* m_nscl_ver_coef72, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_92_M_NSCL_VER_COEF73_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_92_M_NSCL_VER_COEF73_MASK                0xffff0000 /* m_nscl_ver_coef73, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_93                         0x01e4
#define DPU_SCALER_8X8TAP_SCL_COEF_93_M_NSCL_VER_COEF74_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_93_M_NSCL_VER_COEF74_MASK                0x0000ffff /* m_nscl_ver_coef74, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_93_M_NSCL_VER_COEF75_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_93_M_NSCL_VER_COEF75_MASK                0xffff0000 /* m_nscl_ver_coef75, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_94                         0x01e8
#define DPU_SCALER_8X8TAP_SCL_COEF_94_M_NSCL_VER_COEF76_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_94_M_NSCL_VER_COEF76_MASK                0x0000ffff /* m_nscl_ver_coef76, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_94_M_NSCL_VER_COEF77_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_94_M_NSCL_VER_COEF77_MASK                0xffff0000 /* m_nscl_ver_coef77, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_95                         0x01ec
#define DPU_SCALER_8X8TAP_SCL_COEF_95_M_NSCL_VER_COEF78_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_95_M_NSCL_VER_COEF78_MASK                0x0000ffff /* m_nscl_ver_coef78, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_95_M_NSCL_VER_COEF79_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_95_M_NSCL_VER_COEF79_MASK                0xffff0000 /* m_nscl_ver_coef79, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_96                         0x01f0
#define DPU_SCALER_8X8TAP_SCL_COEF_96_M_NSCL_VER_COEF80_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_96_M_NSCL_VER_COEF80_MASK                0x0000ffff /* m_nscl_ver_coef80, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_96_M_NSCL_VER_COEF81_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_96_M_NSCL_VER_COEF81_MASK                0xffff0000 /* m_nscl_ver_coef81, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_97                         0x02ec
#define DPU_SCALER_8X8TAP_SCL_COEF_97_M_NSCL_VER_COEF82_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_97_M_NSCL_VER_COEF82_MASK                0x0000ffff /* m_nscl_ver_coef82, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_97_M_NSCL_VER_COEF83_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_97_M_NSCL_VER_COEF83_MASK                0xffff0000 /* m_nscl_ver_coef83, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_98                         0x02f0
#define DPU_SCALER_8X8TAP_SCL_COEF_98_M_NSCL_VER_COEF84_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_98_M_NSCL_VER_COEF84_MASK                0x0000ffff /* m_nscl_ver_coef84, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_98_M_NSCL_VER_COEF85_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_98_M_NSCL_VER_COEF85_MASK                0xffff0000 /* m_nscl_ver_coef85, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_99                         0x03ec
#define DPU_SCALER_8X8TAP_SCL_COEF_99_M_NSCL_VER_COEF86_SHIFT               0
#define DPU_SCALER_8X8TAP_SCL_COEF_99_M_NSCL_VER_COEF86_MASK                0x0000ffff /* m_nscl_ver_coef86, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_99_M_NSCL_VER_COEF87_SHIFT               16
#define DPU_SCALER_8X8TAP_SCL_COEF_99_M_NSCL_VER_COEF87_MASK                0xffff0000 /* m_nscl_ver_coef87, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_100                        0x03f0
#define DPU_SCALER_8X8TAP_SCL_COEF_100_M_NSCL_VER_COEF88_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_100_M_NSCL_VER_COEF88_MASK               0x0000ffff /* m_nscl_ver_coef88, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_100_M_NSCL_VER_COEF89_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_100_M_NSCL_VER_COEF89_MASK               0xffff0000 /* m_nscl_ver_coef89, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_101                        0x04ec
#define DPU_SCALER_8X8TAP_SCL_COEF_101_M_NSCL_VER_COEF90_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_101_M_NSCL_VER_COEF90_MASK               0x0000ffff /* m_nscl_ver_coef90, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_101_M_NSCL_VER_COEF91_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_101_M_NSCL_VER_COEF91_MASK               0xffff0000 /* m_nscl_ver_coef91, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_102                        0x04f0
#define DPU_SCALER_8X8TAP_SCL_COEF_102_M_NSCL_VER_COEF92_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_102_M_NSCL_VER_COEF92_MASK               0x0000ffff /* m_nscl_ver_coef92, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_102_M_NSCL_VER_COEF93_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_102_M_NSCL_VER_COEF93_MASK               0xffff0000 /* m_nscl_ver_coef93, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_103                        0x05ec
#define DPU_SCALER_8X8TAP_SCL_COEF_103_M_NSCL_VER_COEF94_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_103_M_NSCL_VER_COEF94_MASK               0x0000ffff /* m_nscl_ver_coef94, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_103_M_NSCL_VER_COEF95_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_103_M_NSCL_VER_COEF95_MASK               0xffff0000 /* m_nscl_ver_coef95, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_104                        0x05f0
#define DPU_SCALER_8X8TAP_SCL_COEF_104_M_NSCL_VER_COEF96_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_104_M_NSCL_VER_COEF96_MASK               0x0000ffff /* m_nscl_ver_coef96, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_104_M_NSCL_VER_COEF97_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_104_M_NSCL_VER_COEF97_MASK               0xffff0000 /* m_nscl_ver_coef97, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_105                        0x06ec
#define DPU_SCALER_8X8TAP_SCL_COEF_105_M_NSCL_VER_COEF98_SHIFT              0
#define DPU_SCALER_8X8TAP_SCL_COEF_105_M_NSCL_VER_COEF98_MASK               0x0000ffff /* m_nscl_ver_coef98, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_105_M_NSCL_VER_COEF99_SHIFT              16
#define DPU_SCALER_8X8TAP_SCL_COEF_105_M_NSCL_VER_COEF99_MASK               0xffff0000 /* m_nscl_ver_coef99, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_106                        0x06f0
#define DPU_SCALER_8X8TAP_SCL_COEF_106_M_NSCL_VER_COEF100_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_106_M_NSCL_VER_COEF100_MASK              0x0000ffff /* m_nscl_ver_coef100, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_106_M_NSCL_VER_COEF101_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_106_M_NSCL_VER_COEF101_MASK              0xffff0000 /* m_nscl_ver_coef101, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_107                        0x07ec
#define DPU_SCALER_8X8TAP_SCL_COEF_107_M_NSCL_VER_COEF102_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_107_M_NSCL_VER_COEF102_MASK              0x0000ffff /* m_nscl_ver_coef102, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_107_M_NSCL_VER_COEF103_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_107_M_NSCL_VER_COEF103_MASK              0xffff0000 /* m_nscl_ver_coef103, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_108                        0x07f0
#define DPU_SCALER_8X8TAP_SCL_COEF_108_M_NSCL_VER_COEF104_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_108_M_NSCL_VER_COEF104_MASK              0x0000ffff /* m_nscl_ver_coef104, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_108_M_NSCL_VER_COEF105_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_108_M_NSCL_VER_COEF105_MASK              0xffff0000 /* m_nscl_ver_coef105, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_109                        0x08ec
#define DPU_SCALER_8X8TAP_SCL_COEF_109_M_NSCL_VER_COEF106_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_109_M_NSCL_VER_COEF106_MASK              0x0000ffff /* m_nscl_ver_coef106, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_109_M_NSCL_VER_COEF107_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_109_M_NSCL_VER_COEF107_MASK              0xffff0000 /* m_nscl_ver_coef107, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_110                        0x08f0
#define DPU_SCALER_8X8TAP_SCL_COEF_110_M_NSCL_VER_COEF108_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_110_M_NSCL_VER_COEF108_MASK              0x0000ffff /* m_nscl_ver_coef108, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_110_M_NSCL_VER_COEF109_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_110_M_NSCL_VER_COEF109_MASK              0xffff0000 /* m_nscl_ver_coef109, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_111                        0x09ec
#define DPU_SCALER_8X8TAP_SCL_COEF_111_M_NSCL_VER_COEF110_SHIFT             0
#define DPU_SCALER_8X8TAP_SCL_COEF_111_M_NSCL_VER_COEF110_MASK              0x0000ffff /* m_nscl_ver_coef110, RW, 16 bit */
#define DPU_SCALER_8X8TAP_SCL_COEF_111_M_NSCL_VER_COEF111_SHIFT             16
#define DPU_SCALER_8X8TAP_SCL_COEF_111_M_NSCL_VER_COEF111_MASK              0xffff0000 /* m_nscl_ver_coef111, RW, 16 bit */



/**
  * @union       dpu_scaler_8x8tap_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_reg_default_ns_t;
/**
  * @union       dpu_scaler_8x8tap_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_reg_default_se_t;
/**
  * @union       dpu_scaler_8x8tap_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,CS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_reload_en_ns_t;
/**
  * @union       dpu_scaler_8x8tap_reload_en_se_t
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
} dpu_scaler_8x8tap_reload_en_se_t;
/**
  * @union       dpu_scaler_8x8tap_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,CS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_force_pulse_t;
/**
  * @union       dpu_scaler_8x8tap_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_force_pulse_se_t;
/**
  * @union       dpu_scaler_8x8tap_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_secu_en_t;
/**
  * @union       dpu_scaler_8x8tap_scl_en_t
  * @address     0x0040
  * @brief       SCL模块使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scl8x8_en  :  1; /* RW, reset: 0x0, scaler模块enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_scl_en_t;
/**
  * @union       dpu_scaler_8x8tap_vh_enable_t
  * @address     0x0044
  * @brief       水平垂直缩放使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_enable :  1; /* RW, reset: 0x0, 水平缩放开关 */
        unsigned int m_nscl_ver_enable :  1; /* RW, reset: 0x0, 垂直缩放开关 */
        unsigned int reserved_0        : 30; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_vh_enable_t;
/**
  * @union       dpu_scaler_8x8tap_scl_inputsize_t
  * @address     0x0050
  * @brief       图像分辨率
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_input_width  : 16; /* RW, reset: 0x0780, 输入图像宽 */
        unsigned int m_nscl_input_height : 16; /* RW, reset: 0x0438, 输入图像高 */
    } reg;
} dpu_scaler_8x8tap_scl_inputsize_t;
/**
  * @union       dpu_scaler_8x8tap_scl_outputsize_t
  * @address     0x0054
  * @brief       图像始末灰度值配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_output_width  : 16; /* RW, reset: 0x0500, 输出图像宽 */
        unsigned int m_nscl_output_height : 16; /* RW, reset: 0x02d0, 输出图像高 */
    } reg;
} dpu_scaler_8x8tap_scl_outputsize_t;
/**
  * @union       dpu_scaler_8x8tap_scl_h_init_phase1_t
  * @address     0x0058
  * @brief       SCL MODE选择
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_init_phase_l32b : 32; /* RW, reset: 0x0000638e, 水平方向初始相位 */
    } reg;
} dpu_scaler_8x8tap_scl_h_init_phase1_t;
/**
  * @union       dpu_scaler_8x8tap_scl_h_init_phase32_t
  * @address     0x005c
  * @brief       水平方向初始相位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_init_phase_h1b :  1; /* RW, reset: 0x0, 水平方向初始相位 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_scl_h_init_phase32_t;
/**
  * @union       dpu_scaler_8x8tap_scl_v_init_phase1_t
  * @address     0x0060
  * @brief       水平方向初始相位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_init_phase_l32b : 32; /* RW, reset: 0x00004000, 垂直方向初始相位 */
    } reg;
} dpu_scaler_8x8tap_scl_v_init_phase1_t;
/**
  * @union       dpu_scaler_8x8tap_scl_v_init_phase32_t
  * @address     0x0064
  * @brief       垂直方向初始相位
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_init_phase_h1b :  1; /* RW, reset: 0x0, 垂直方向初始相位 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_scl_v_init_phase32_t;
/**
  * @union       dpu_scaler_8x8tap_scl_h_delta_phase_t
  * @address     0x0068
  * @brief       水平方向步进值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_delta_phase : 20; /* RW, reset: 0x1c71c, 用于调整水平缩放比例 */
        unsigned int reserved_0             : 12; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_scl_h_delta_phase_t;
/**
  * @union       dpu_scaler_8x8tap_scl_v_delta_phase_t
  * @address     0x006c
  * @brief       垂直方向步进值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_delta_phase : 20; /* RW, reset: 0x18000, 用于调整垂直缩放比例 */
        unsigned int reserved_0             : 12; /* NA, reserved */
    } reg;
} dpu_scaler_8x8tap_scl_v_delta_phase_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_0_t
  * @address     0x0070
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef0 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef1 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_0_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_1_t
  * @address     0x0074
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef2 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef3 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_1_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_2_t
  * @address     0x0078
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef4 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef5 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_2_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_3_t
  * @address     0x007c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef6 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef7 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_3_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_4_t
  * @address     0x0080
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef8 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef9 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_4_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_5_t
  * @address     0x0084
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef10 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef11 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_5_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_6_t
  * @address     0x0088
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef12 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef13 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_6_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_7_t
  * @address     0x008c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef14 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef15 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_7_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_8_t
  * @address     0x0090
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef16 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef17 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_8_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_9_t
  * @address     0x0094
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef18 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef19 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_9_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_10_t
  * @address     0x0098
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef20 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef21 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_10_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_11_t
  * @address     0x009c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef22 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef23 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_11_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_12_t
  * @address     0x00a0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef24 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef25 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_12_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_13_t
  * @address     0x00a4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef26 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef27 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_13_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_14_t
  * @address     0x00a8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef28 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef29 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_14_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_15_t
  * @address     0x00ac
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef30 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef31 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_15_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_16_t
  * @address     0x00b0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef32 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef33 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_16_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_17_t
  * @address     0x00b4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef34 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef35 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_17_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_18_t
  * @address     0x00b8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef36 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef37 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_18_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_19_t
  * @address     0x00bc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef38 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef39 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_19_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_20_t
  * @address     0x00c0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef40 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef41 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_20_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_21_t
  * @address     0x00c4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef42 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef43 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_21_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_22_t
  * @address     0x00c8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef44 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef45 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_22_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_23_t
  * @address     0x00cc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef46 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef47 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_23_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_24_t
  * @address     0x00d0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef48 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef49 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_24_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_25_t
  * @address     0x00d4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef50 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef51 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_25_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_26_t
  * @address     0x00d8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef52 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef53 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_26_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_27_t
  * @address     0x00dc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef54 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef55 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_27_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_28_t
  * @address     0x00e0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef56 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef57 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_28_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_29_t
  * @address     0x00e4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef58 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef59 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_29_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_30_t
  * @address     0x00e8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef60 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef61 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_30_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_31_t
  * @address     0x00ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef62 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef63 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_31_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_32_t
  * @address     0x00f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef64 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef65 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_32_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_33_t
  * @address     0x00f4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef66 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef67 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_33_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_34_t
  * @address     0x00f8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef68 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef69 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_34_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_35_t
  * @address     0x00fc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef70 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef71 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_35_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_36_t
  * @address     0x0100
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef72 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef73 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_36_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_37_t
  * @address     0x0104
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef74 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef75 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_37_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_38_t
  * @address     0x0108
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef76 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef77 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_38_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_39_t
  * @address     0x010c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef78 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef79 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_39_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_40_t
  * @address     0x0110
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef80 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef81 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_40_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_41_t
  * @address     0x0114
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef82 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef83 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_41_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_42_t
  * @address     0x0118
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef84 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef85 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_42_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_43_t
  * @address     0x011c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef86 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef87 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_43_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_44_t
  * @address     0x0120
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef88 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef89 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_44_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_45_t
  * @address     0x0124
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef90 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef91 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_45_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_46_t
  * @address     0x0128
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef92 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef93 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_46_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_47_t
  * @address     0x012c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef94 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef95 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_47_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_48_t
  * @address     0x0130
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef96 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef97 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_48_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_49_t
  * @address     0x0134
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef98 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef99 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_49_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_50_t
  * @address     0x0138
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef100 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef101 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_50_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_51_t
  * @address     0x013c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef102 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef103 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_51_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_52_t
  * @address     0x0140
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef104 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef105 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_52_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_53_t
  * @address     0x0144
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef106 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef107 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_53_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_54_t
  * @address     0x0148
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef108 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef109 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_54_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_55_t
  * @address     0x014c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_hor_coef110 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_hor_coef111 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_55_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_56_t
  * @address     0x0150
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef0 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef1 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_56_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_57_t
  * @address     0x0154
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef2 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef3 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_57_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_58_t
  * @address     0x0158
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef4 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef5 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_58_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_59_t
  * @address     0x015c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef6 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef7 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_59_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_60_t
  * @address     0x0160
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef8 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef9 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_60_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_61_t
  * @address     0x0164
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef10 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef11 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_61_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_62_t
  * @address     0x0168
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef12 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef13 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_62_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_63_t
  * @address     0x016c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef14 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef15 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_63_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_64_t
  * @address     0x0170
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef16 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef17 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_64_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_65_t
  * @address     0x0174
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef18 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef19 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_65_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_66_t
  * @address     0x0178
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef20 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef21 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_66_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_67_t
  * @address     0x017c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef22 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef23 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_67_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_68_t
  * @address     0x0180
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef24 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef25 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_68_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_69_t
  * @address     0x0184
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef26 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef27 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_69_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_70_t
  * @address     0x0188
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef28 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef29 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_70_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_71_t
  * @address     0x018c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef30 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef31 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_71_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_72_t
  * @address     0x0190
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef32 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef33 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_72_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_73_t
  * @address     0x0194
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef34 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef35 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_73_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_74_t
  * @address     0x0198
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef36 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef37 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_74_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_75_t
  * @address     0x019c
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef38 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef39 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_75_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_76_t
  * @address     0x01a0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef40 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef41 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_76_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_77_t
  * @address     0x01a4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef42 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef43 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_77_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_78_t
  * @address     0x01a8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef44 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef45 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_78_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_79_t
  * @address     0x01ac
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef46 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef47 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_79_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_80_t
  * @address     0x01b0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef48 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef49 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_80_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_81_t
  * @address     0x01b4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef50 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef51 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_81_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_82_t
  * @address     0x01b8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef52 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef53 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_82_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_83_t
  * @address     0x01bc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef54 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef55 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_83_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_84_t
  * @address     0x01c0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef56 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef57 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_84_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_85_t
  * @address     0x01c4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef58 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef59 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_85_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_86_t
  * @address     0x01c8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef60 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef61 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_86_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_87_t
  * @address     0x01cc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef62 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef63 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_87_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_88_t
  * @address     0x01d0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef64 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef65 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_88_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_89_t
  * @address     0x01d4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef66 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef67 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_89_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_90_t
  * @address     0x01d8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef68 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef69 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_90_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_91_t
  * @address     0x01dc
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef70 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef71 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_91_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_92_t
  * @address     0x01e0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef72 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef73 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_92_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_93_t
  * @address     0x01e4
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef74 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef75 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_93_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_94_t
  * @address     0x01e8
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef76 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef77 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_94_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_95_t
  * @address     0x01ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef78 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef79 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_95_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_96_t
  * @address     0x01f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef80 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef81 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_96_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_97_t
  * @address     0x02ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef82 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef83 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_97_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_98_t
  * @address     0x02f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef84 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef85 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_98_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_99_t
  * @address     0x03ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef86 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef87 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_99_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_100_t
  * @address     0x03f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef88 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef89 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_100_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_101_t
  * @address     0x04ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef90 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef91 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_101_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_102_t
  * @address     0x04f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef92 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef93 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_102_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_103_t
  * @address     0x05ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef94 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef95 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_103_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_104_t
  * @address     0x05f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef96 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef97 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_104_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_105_t
  * @address     0x06ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef98 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef99 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_105_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_106_t
  * @address     0x06f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef100 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef101 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_106_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_107_t
  * @address     0x07ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef102 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef103 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_107_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_108_t
  * @address     0x07f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef104 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef105 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_108_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_109_t
  * @address     0x08ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef106 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef107 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_109_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_110_t
  * @address     0x08f0
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef108 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef109 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_110_t;
/**
  * @union       dpu_scaler_8x8tap_scl_coef_111_t
  * @address     0x09ec
  * @brief       系数N
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_nscl_ver_coef110 : 16; /* RW, reset: 0x0000, 系数 */
        unsigned int m_nscl_ver_coef111 : 16; /* RW, reset: 0x0000, 系数 */
    } reg;
} dpu_scaler_8x8tap_scl_coef_111_t;

struct dpu_hw_scaler_8x8tap_common {
  dpu_scaler_8x8tap_reg_default_ns_t def_ns;
  dpu_scaler_8x8tap_reg_default_se_t def_se;
  dpu_scaler_8x8tap_reload_en_ns_t reload_en_ns;
  dpu_scaler_8x8tap_reload_en_se_t reload_en_se;
  dpu_scaler_8x8tap_force_pulse_t force_pulse;
  dpu_scaler_8x8tap_force_pulse_se_t force_pulse_se;
  dpu_scaler_8x8tap_secu_en_t secu_en;
};

struct dpu_hw_scaler_8x8tap_en {
  dpu_scaler_8x8tap_scl_en_t scl8x8_en;
  dpu_scaler_8x8tap_vh_enable_t vh_en;
};

struct dpu_hw_scaler_8x8tap_func {
  dpu_scaler_8x8tap_scl_inputsize_t inputsize;
  dpu_scaler_8x8tap_scl_outputsize_t outputsize;
  dpu_scaler_8x8tap_scl_h_init_phase1_t h_init_phase1;
  dpu_scaler_8x8tap_scl_h_init_phase32_t h_init_phase32;
  dpu_scaler_8x8tap_scl_v_init_phase1_t v_init_phase1;
  dpu_scaler_8x8tap_scl_v_init_phase32_t v_init_phase32;
  dpu_scaler_8x8tap_scl_h_delta_phase_t h_delta_phase;
  dpu_scaler_8x8tap_scl_v_delta_phase_t v_delta_phase;
};

struct dpu_hw_scaler_8x8tap_config {
  struct dpu_hw_scaler_8x8tap_common common;

  struct dpu_hw_scaler_8x8tap_en enable;
  struct dpu_hw_scaler_8x8tap_func func;

  dpu_scaler_8x8tap_scl_coef_0_t scl_coef[112];
};
#endif /* __DPU_SCALER_8X8TAP_REGIF_H__ */
