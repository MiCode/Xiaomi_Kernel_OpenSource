/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_tmg
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2025-02-18 19:19:25
 * author/date  : 2024.6.21/zhanyubin
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_TMG_REGIF_H__
#define __DPU_TMG_REGIF_H__

#define DPU_TMG_REG_DEFAULT_NS                  0x0000
#define DPU_TMG_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                  0 /* reg_default_ns, W1P, 1 bit */
#define DPU_TMG_REG_DEFAULT_SE                  0x0004
#define DPU_TMG_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                  0 /* reg_default_se, W1P, 1 bit */
#define DPU_TMG_RELOAD_EN_NS                    0x000c
#define DPU_TMG_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                   0
#define DPU_TMG_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                    0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_TMG_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                   1
#define DPU_TMG_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                    0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_TMG_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                    2
#define DPU_TMG_RELOAD_EN_NS_SHADOW_READ_EN_MASK                     0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_TMG_RELOAD_EN_SE                    0x0010
#define DPU_TMG_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                0
#define DPU_TMG_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                 0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_TMG_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                1
#define DPU_TMG_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                 0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_TMG_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                 2
#define DPU_TMG_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                  0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_TMG_FORCE_PULSE                     0x0014
#define DPU_TMG_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                 0 /* force_update_pulse, W1P, 1 bit */
#define DPU_TMG_FORCE_PULSE_SE                  0x0018
#define DPU_TMG_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT           0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_TMG_SECU_EN                         0x001c
#define DPU_TMG_SECU_EN_SECU_EN_SHIFT                                0
#define DPU_TMG_SECU_EN_SECU_EN_MASK                                 0x00000001 /* secu_en, RW, 1 bit */
#define DPU_TMG_LBUS_ERR_IRQ_INT_RAW            0x0020
#define DPU_TMG_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT          0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_TMG_LBUS_ERR_IRQ_INT_FORCE          0x0024
#define DPU_TMG_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT        0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_TMG_LBUS_ERR_IRQ_INT_MASK           0x0028
#define DPU_TMG_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT        0
#define DPU_TMG_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK         0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_TMG_LBUS_ERR_IRQ_INT_STATUS         0x002c
#define DPU_TMG_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT    0
#define DPU_TMG_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK     0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_TMG_LBUS_ERR_INT_ADDR               0x0030
#define DPU_TMG_TMG_ENABLE                      0x0050
#define DPU_TMG_TMG_ENABLE_TMG_EN_SHIFT                              0
#define DPU_TMG_TMG_ENABLE_TMG_EN_MASK                               0x00000001 /* TMG_EN, RW, 1 bit */
#define DPU_TMG_TMG_SCREEN_MODE_SET             0x0054
#define DPU_TMG_TMG_SCREEN_MODE_SET_SCREEN_MODE_SHIFT                0
#define DPU_TMG_TMG_SCREEN_MODE_SET_SCREEN_MODE_MASK                 0x00000001 /* SCREEN_MODE, RW, 1 bit */
#define DPU_TMG_TMG_SBS_SET                     0x0058
#define DPU_TMG_TMG_SBS_SET_SBS_EN_SHIFT                             0
#define DPU_TMG_TMG_SBS_SET_SBS_EN_MASK                              0x00000001 /* SBS_EN, RW, 1 bit */
#define DPU_TMG_SUSPEND_EN                      0x0070
#define DPU_TMG_SUSPEND_EN_SUSPEND_EN_SHIFT                          0
#define DPU_TMG_SUSPEND_EN_SUSPEND_EN_MASK                           0x00000001 /* SUSPEND_EN, RW, 1 bit */
#define DPU_TMG_BASE_FRAME_SEL                  0x0090
#define DPU_TMG_BASE_FRAME_SEL_BASE_SEL_SHIFT                        0
#define DPU_TMG_BASE_FRAME_SEL_BASE_SEL_MASK                         0x00000003 /* BASE_SEL, RW, 2 bit */
#define DPU_TMG_H_RESOLUTION                    0x0094
#define DPU_TMG_H_RESOLUTION_HACT_SHIFT                              0
#define DPU_TMG_H_RESOLUTION_HACT_MASK                               0x000fffff /* HACT, RW, 20 bit */
#define DPU_TMG_H_RESOLUTION_FSM                0x0098
#define DPU_TMG_H_RESOLUTION_FSM_HACT_FSM_SHIFT                      0
#define DPU_TMG_H_RESOLUTION_FSM_HACT_FSM_MASK                       0x000fffff /* HACT_FSM, RW, 20 bit */
#define DPU_TMG_V_RESOLUTION                    0x009c
#define DPU_TMG_V_RESOLUTION_VACT_SHIFT                              0
#define DPU_TMG_V_RESOLUTION_VACT_MASK                               0x000fffff /* VACT, RW, 20 bit */
#define DPU_TMG_HSA_0                           0x00a0
#define DPU_TMG_HSA_0_HSA0_SHIFT                                     0
#define DPU_TMG_HSA_0_HSA0_MASK                                      0x000fffff /* HSA0, RW, 20 bit */
#define DPU_TMG_HBP_0                           0x00a4
#define DPU_TMG_HBP_0_HBP0_SHIFT                                     0
#define DPU_TMG_HBP_0_HBP0_MASK                                      0x000fffff /* HBP0, RW, 20 bit */
#define DPU_TMG_HFP_0                           0x00a8
#define DPU_TMG_HFP_0_HFP0_SHIFT                                     0
#define DPU_TMG_HFP_0_HFP0_MASK                                      0x000fffff /* HFP0, RW, 20 bit */
#define DPU_TMG_VSA_0                           0x00ac
#define DPU_TMG_VSA_0_VSA0_SHIFT                                     0
#define DPU_TMG_VSA_0_VSA0_MASK                                      0x000fffff /* VSA0, RW, 20 bit */
#define DPU_TMG_VBP_0                           0x00b0
#define DPU_TMG_VBP_0_VBP0_SHIFT                                     0
#define DPU_TMG_VBP_0_VBP0_MASK                                      0x000fffff /* VBP0, RW, 20 bit */
#define DPU_TMG_VFP_0                           0x00b4
#define DPU_TMG_VFP_0_VFP0_SHIFT                                     0
#define DPU_TMG_VFP_0_VFP0_MASK                                      0x000fffff /* VFP0, RW, 20 bit */
#define DPU_TMG_EXT_VFP_0                       0x00b8
#define DPU_TMG_EXT_VFP_0_EXT_VFP0_SHIFT                             0
#define DPU_TMG_EXT_VFP_0_EXT_VFP0_MASK                              0x000fffff /* EXT_VFP0, RW, 20 bit */
#define DPU_TMG_HSA_1                           0x00bc
#define DPU_TMG_HSA_1_HSA1_SHIFT                                     0
#define DPU_TMG_HSA_1_HSA1_MASK                                      0x000fffff /* HSA1, RW, 20 bit */
#define DPU_TMG_HBP_1                           0x00c0
#define DPU_TMG_HBP_1_HBP1_SHIFT                                     0
#define DPU_TMG_HBP_1_HBP1_MASK                                      0x000fffff /* HBP1, RW, 20 bit */
#define DPU_TMG_HFP_1                           0x00c4
#define DPU_TMG_HFP_1_HFP1_SHIFT                                     0
#define DPU_TMG_HFP_1_HFP1_MASK                                      0x000fffff /* HFP1, RW, 20 bit */
#define DPU_TMG_VSA_1                           0x00c8
#define DPU_TMG_VSA_1_VSA1_SHIFT                                     0
#define DPU_TMG_VSA_1_VSA1_MASK                                      0x000fffff /* VSA1, RW, 20 bit */
#define DPU_TMG_VBP_1                           0x00cc
#define DPU_TMG_VBP_1_VBP1_SHIFT                                     0
#define DPU_TMG_VBP_1_VBP1_MASK                                      0x000fffff /* VBP1, RW, 20 bit */
#define DPU_TMG_VFP_1                           0x00d0
#define DPU_TMG_VFP_1_VFP1_SHIFT                                     0
#define DPU_TMG_VFP_1_VFP1_MASK                                      0x000fffff /* VFP1, RW, 20 bit */
#define DPU_TMG_EXT_VFP_1                       0x00d4
#define DPU_TMG_EXT_VFP_1_EXT_VFP1_SHIFT                             0
#define DPU_TMG_EXT_VFP_1_EXT_VFP1_MASK                              0x000fffff /* EXT_VFP1, RW, 20 bit */
#define DPU_TMG_HSA_2                           0x00d8
#define DPU_TMG_HSA_2_HSA2_SHIFT                                     0
#define DPU_TMG_HSA_2_HSA2_MASK                                      0x000fffff /* HSA2, RW, 20 bit */
#define DPU_TMG_HBP_2                           0x00dc
#define DPU_TMG_HBP_2_HBP2_SHIFT                                     0
#define DPU_TMG_HBP_2_HBP2_MASK                                      0x000fffff /* HBP2, RW, 20 bit */
#define DPU_TMG_HFP_2                           0x00e0
#define DPU_TMG_HFP_2_HFP2_SHIFT                                     0
#define DPU_TMG_HFP_2_HFP2_MASK                                      0x000fffff /* HFP2, RW, 20 bit */
#define DPU_TMG_VSA_2                           0x00e4
#define DPU_TMG_VSA_2_VSA2_SHIFT                                     0
#define DPU_TMG_VSA_2_VSA2_MASK                                      0x000fffff /* VSA2, RW, 20 bit */
#define DPU_TMG_VBP_2                           0x00e8
#define DPU_TMG_VBP_2_VBP2_SHIFT                                     0
#define DPU_TMG_VBP_2_VBP2_MASK                                      0x000fffff /* VBP2, RW, 20 bit */
#define DPU_TMG_VFP_2                           0x00ec
#define DPU_TMG_VFP_2_VFP2_SHIFT                                     0
#define DPU_TMG_VFP_2_VFP2_MASK                                      0x000fffff /* VFP2, RW, 20 bit */
#define DPU_TMG_EXT_VFP_2                       0x0100
#define DPU_TMG_EXT_VFP_2_EXT_VFP2_SHIFT                             0
#define DPU_TMG_EXT_VFP_2_EXT_VFP2_MASK                              0x000fffff /* EXT_VFP2, RW, 20 bit */
#define DPU_TMG_HSA_3                           0x0104
#define DPU_TMG_HSA_3_HSA3_SHIFT                                     0
#define DPU_TMG_HSA_3_HSA3_MASK                                      0x000fffff /* HSA3, RW, 20 bit */
#define DPU_TMG_HBP_3                           0x0108
#define DPU_TMG_HBP_3_HBP3_SHIFT                                     0
#define DPU_TMG_HBP_3_HBP3_MASK                                      0x000fffff /* HBP3, RW, 20 bit */
#define DPU_TMG_HFP_3                           0x010c
#define DPU_TMG_HFP_3_HFP3_SHIFT                                     0
#define DPU_TMG_HFP_3_HFP3_MASK                                      0x000fffff /* HFP3, RW, 20 bit */
#define DPU_TMG_VSA_3                           0x0110
#define DPU_TMG_VSA_3_VSA3_SHIFT                                     0
#define DPU_TMG_VSA_3_VSA3_MASK                                      0x000fffff /* VSA3, RW, 20 bit */
#define DPU_TMG_VBP_3                           0x0114
#define DPU_TMG_VBP_3_VBP3_SHIFT                                     0
#define DPU_TMG_VBP_3_VBP3_MASK                                      0x000fffff /* VBP3, RW, 20 bit */
#define DPU_TMG_VFP_3                           0x0118
#define DPU_TMG_VFP_3_VFP3_SHIFT                                     0
#define DPU_TMG_VFP_3_VFP3_MASK                                      0x000fffff /* VFP3, RW, 20 bit */
#define DPU_TMG_EXT_VFP_3                       0x011c
#define DPU_TMG_EXT_VFP_3_EXT_VFP3_SHIFT                             0
#define DPU_TMG_EXT_VFP_3_EXT_VFP3_MASK                              0x000fffff /* EXT_VFP3, RW, 20 bit */
#define DPU_TMG_INIT_TIMING                     0x0130
#define DPU_TMG_INIT_TIMING_INIT_LN_NUM_SHIFT                        0
#define DPU_TMG_INIT_TIMING_INIT_LN_NUM_MASK                         0x000fffff /* INIT_LN_NUM, RW, 20 bit */
#define DPU_TMG_TMG_PREFETCH                    0x0140
#define DPU_TMG_TMG_PREFETCH_PREFETCH_SET_SHIFT                      0
#define DPU_TMG_TMG_PREFETCH_PREFETCH_SET_MASK                       0x000fffff /* PREFETCH_SET, RW, 20 bit */
#define DPU_TMG_TMG_PREFETCH_PREFETCH_POS_SEL_SHIFT                  20
#define DPU_TMG_TMG_PREFETCH_PREFETCH_POS_SEL_MASK                   0x00100000 /* PREFETCH_POS_SEL, RW, 1 bit */
#define DPU_TMG_SENSOR_VSYNC_SET                0x0150
#define DPU_TMG_SENSOR_VSYNC_SET_SENSOR_VSYNC_LN_NUM_SHIFT           0
#define DPU_TMG_SENSOR_VSYNC_SET_SENSOR_VSYNC_LN_NUM_MASK            0x000fffff /* SENSOR_VSYNC_LN_NUM, RW, 20 bit */
#define DPU_TMG_SENSOR_VSYNC_SET_SENSOR_VSYNC_MODE_SHIFT             20
#define DPU_TMG_SENSOR_VSYNC_SET_SENSOR_VSYNC_MODE_MASK              0x00300000 /* SENSOR_VSYNC_MODE, RW, 2 bit */
#define DPU_TMG_TP_VSYNC_SET                    0x0154
#define DPU_TMG_TP_VSYNC_SET_TP_VSYNC_LN_NUM_SHIFT                   0
#define DPU_TMG_TP_VSYNC_SET_TP_VSYNC_LN_NUM_MASK                    0x000fffff /* TP_VSYNC_LN_NUM, RW, 20 bit */
#define DPU_TMG_TP_VSYNC_SET_TP_VSYNC_MODE_SHIFT                     20
#define DPU_TMG_TP_VSYNC_SET_TP_VSYNC_MODE_MASK                      0x00300000 /* TP_VSYNC_MODE, RW, 2 bit */
#define DPU_TMG_VACT_CFG_LN                     0x0180
#define DPU_TMG_VACT_CFG_LN_VACT_CFG_LN_SHIFT                        0
#define DPU_TMG_VACT_CFG_LN_VACT_CFG_LN_MASK                         0x000fffff /* VACT_CFG_LN, RW, 20 bit */
#define DPU_TMG_VACT_HOF                        0x0184
#define DPU_TMG_VACT_HOF_VACT_HOF_SEL_SHIFT                          0
#define DPU_TMG_VACT_HOF_VACT_HOF_SEL_MASK                           0x00000003 /* VACT_HOF_SEL, RW, 2 bit */
#define DPU_TMG_CFG_CMDLIST_EVENT               0x0188
#define DPU_TMG_CFG_CMDLIST_EVENT_CMDLIST_EVENT_LN_NUM_SHIFT         0
#define DPU_TMG_CFG_CMDLIST_EVENT_CMDLIST_EVENT_LN_NUM_MASK          0x000fffff /* CMDLIST_EVENT_LN_NUM, RW, 20 bit */
#define DPU_TMG_TMG_DATA_FORMAT                 0x01a0
#define DPU_TMG_TMG_DATA_FORMAT_TMG_FORMAT_SHIFT                     0
#define DPU_TMG_TMG_DATA_FORMAT_TMG_FORMAT_MASK                      0x00000003 /* TMG_FORMAT, RW, 2 bit */
#define DPU_TMG_IPI_DATA_FORMAT                 0x01a4
#define DPU_TMG_IPI_DATA_FORMAT_IPI_FORMAT_SHIFT                     0
#define DPU_TMG_IPI_DATA_FORMAT_IPI_FORMAT_MASK                      0x0000001f /* IPI_FORMAT, RW, 5 bit */
#define DPU_TMG_IPI_DATA_FORMAT_IPI_COLOR_DEPTH_SHIFT                16
#define DPU_TMG_IPI_DATA_FORMAT_IPI_COLOR_DEPTH_MASK                 0x001f0000 /* IPI_COLOR_DEPTH, RW, 5 bit */
#define DPU_TMG_IPI_IF_CMD                      0x01b0
#define DPU_TMG_IPI_IF_CMD_IPI_TEAR_EN_SHIFT                         0
#define DPU_TMG_IPI_IF_CMD_IPI_TEAR_EN_MASK                          0x00000001 /* IPI_TEAR_EN, RW, 1 bit */
#define DPU_TMG_IPI_IF_CMD_IPI_SHUTDW_EN_SHIFT                       1
#define DPU_TMG_IPI_IF_CMD_IPI_SHUTDW_EN_MASK                        0x00000002 /* IPI_SHUTDW_EN, RW, 1 bit */
#define DPU_TMG_IPI_IF_CMD_IPI_COLORM_EN_SHIFT                       2
#define DPU_TMG_IPI_IF_CMD_IPI_COLORM_EN_MASK                        0x00000004 /* IPI_COLORM_EN, RW, 1 bit */
#define DPU_TMG_IPI_IF_CMD_IPI_TEAR_SBS_MODE_SHIFT                   4
#define DPU_TMG_IPI_IF_CMD_IPI_TEAR_SBS_MODE_MASK                    0x00000030 /* IPI_TEAR_SBS_MODE, RW, 2 bit */
#define DPU_TMG_IPI_HIBERNATE_ENTER             0x01b4
#define DPU_TMG_IPI_HIBERNATE_ENTER_IPI_HIBERNATE_EN_SHIFT           0
#define DPU_TMG_IPI_HIBERNATE_ENTER_IPI_HIBERNATE_EN_MASK            0x00000001 /* IPI_HIBERNATE_EN, RW, 1 bit */
#define DPU_TMG_IPI_HIBERNATE_ENTER_HIBERNATE_ENTER_LN_NUM_SHIFT     4
#define DPU_TMG_IPI_HIBERNATE_ENTER_HIBERNATE_ENTER_LN_NUM_MASK      0x00fffff0 /* HIBERNATE_ENTER_LN_NUM, RW, 20 bit */
#define DPU_TMG_IPI_HIBERNATE_EXIT              0x01b8
#define DPU_TMG_IPI_HIBERNATE_EXIT_HIBERNATE_EXIT_LN_NUM_SHIFT       0
#define DPU_TMG_IPI_HIBERNATE_EXIT_HIBERNATE_EXIT_LN_NUM_MASK        0x000fffff /* HIBERNATE_EXIT_LN_NUM, RW, 20 bit */
#define DPU_TMG_IPI_IF_POL                      0x01bc
#define DPU_TMG_IPI_IF_POL_IPI_VSYNC_POL_SHIFT                       0
#define DPU_TMG_IPI_IF_POL_IPI_VSYNC_POL_MASK                        0x00000001 /* IPI_VSYNC_POL, RW, 1 bit */
#define DPU_TMG_IPI_IF_POL_IPI_HSYNC_POL_SHIFT                       1
#define DPU_TMG_IPI_IF_POL_IPI_HSYNC_POL_MASK                        0x00000002 /* IPI_HSYNC_POL, RW, 1 bit */
#define DPU_TMG_IPI_IF_POL_IPI_DATAEN_POL_SHIFT                      2
#define DPU_TMG_IPI_IF_POL_IPI_DATAEN_POL_MASK                       0x00000004 /* IPI_DATAEN_POL, RW, 1 bit */
#define DPU_TMG_DEEP_LP11_EN                    0x01c0
#define DPU_TMG_DEEP_LP11_EN_DEEP_LP11_EN_SHIFT                      0
#define DPU_TMG_DEEP_LP11_EN_DEEP_LP11_EN_MASK                       0x00000001 /* DEEP_LP11_EN, RW, 1 bit */
#define DPU_TMG_DEEP_LP11_EXIT                  0x01c4
#define DPU_TMG_DEEP_LP11_EXIT_DEEP_LP11_EXIT_LN_NUM_SHIFT           0
#define DPU_TMG_DEEP_LP11_EXIT_DEEP_LP11_EXIT_LN_NUM_MASK            0x000fffff /* DEEP_LP11_EXIT_LN_NUM, RW, 20 bit */
#define DPU_TMG_DEEP_LP11_GAP_NUM               0x01c8
#define DPU_TMG_DEEP_LP11_GAP_NUM_DEEP_LP11_GAP_NUM_SHIFT            0
#define DPU_TMG_DEEP_LP11_GAP_NUM_DEEP_LP11_GAP_NUM_MASK             0x000fffff /* DEEP_LP11_GAP_NUM, RW, 20 bit */
#define DPU_TMG_DEEP_LP11_FLAG                  0x01cc
#define DPU_TMG_DEEP_LP11_FLAG_DEEP_LP11_FLAG_FOR_SW_SHIFT           0
#define DPU_TMG_DEEP_LP11_FLAG_DEEP_LP11_FLAG_FOR_SW_MASK            0x00000001 /* deep_lp11_flag_for_sw, RO, 1 bit */
#define DPU_TMG_HSYNC_MASK_START                0x01d0
#define DPU_TMG_HSYNC_MASK_START_IPI_HSYNC_MASK_START_SHIFT          0
#define DPU_TMG_HSYNC_MASK_START_IPI_HSYNC_MASK_START_MASK           0x000fffff /* IPI_HSYNC_MASK_START, RW, 20 bit */
#define DPU_TMG_HSYNC_MASK_NUM                  0x01d4
#define DPU_TMG_HSYNC_MASK_NUM_IPI_HSYNC_MASK_NUM_SHIFT              0 /* IPI_HSYNC_MASK_NUM, W1P, 1 bit */
#define DPU_TMG_CMD_MODE_SEL                    0x0200
#define DPU_TMG_CMD_MODE_SEL_COMMAND_MODE_SHIFT                      0
#define DPU_TMG_CMD_MODE_SEL_COMMAND_MODE_MASK                       0x00000001 /* COMMAND_MODE, RW, 1 bit */
#define DPU_TMG_CMD_TE_SEL                      0x0204
#define DPU_TMG_CMD_TE_SEL_TE_SRC_SEL_SHIFT                          0
#define DPU_TMG_CMD_TE_SEL_TE_SRC_SEL_MASK                           0x00000003 /* TE_SRC_SEL, RW, 2 bit */
#define DPU_TMG_CMD_TE_SEL_TE_MODE_SHIFT                             4
#define DPU_TMG_CMD_TE_SEL_TE_MODE_MASK                              0x000000f0 /* TE_MODE, RW, 4 bit */
#define DPU_TMG_CMD_TE_DET_SEL                  0x0208
#define DPU_TMG_CMD_TE_DET_SEL_TE_DET_SEL_SHIFT                      0
#define DPU_TMG_CMD_TE_DET_SEL_TE_DET_SEL_MASK                       0x00000001 /* TE_DET_SEL, RW, 1 bit */
#define DPU_TMG_CMD_MODE_SW_TE                  0x020c
#define DPU_TMG_CMD_MODE_SW_TE_SW_TE_SHIFT                           0 /* SW_TE, W1P, 1 bit */
#define DPU_TMG_CMD_WT_DATA_SET                 0x0210
#define DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_EN_SHIFT               0
#define DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_EN_MASK                0x00000001 /* CMD_WAIT_DATA_EN, RW, 1 bit */
#define DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_TOUT_SHIFT             4
#define DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_TOUT_MASK              0xfffffff0 /* CMD_WAIT_DATA_TOUT, RW, 28 bit */
#define DPU_TMG_CMD_WT_DATA_MIS_TE_HTRE         0x0214
#define DPU_TMG_CMD_WT_DATA_MIS_TE_HTRE_CMD_WT_DATA_MIS_TE_THRE_SHIFT 0
#define DPU_TMG_CMD_WT_DATA_MIS_TE_HTRE_CMD_WT_DATA_MIS_TE_THRE_MASK  0x0fffffff /* CMD_WT_DATA_MIS_TE_THRE, RW, 28 bit */
#define DPU_TMG_CMD_PART_UPDATE_V               0x0218
#define DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_SHIFT              0
#define DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_MASK               0x00000001 /* PARTIAL_MODE_EN, RW, 1 bit */
#define DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_SHIFT                     4
#define DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_MASK                      0x00fffff0 /* VACT_PAR, RW, 20 bit */
#define DPU_TMG_CMD_PART_UPDATE_H               0x021c
#define DPU_TMG_CMD_PART_UPDATE_H_HACT_PAR_SHIFT                     0
#define DPU_TMG_CMD_PART_UPDATE_H_HACT_PAR_MASK                      0x000fffff /* HACT_PAR, RW, 20 bit */
#define DPU_TMG_CMD_PART_UPDATE_H_FSM           0x0220
#define DPU_TMG_CMD_PART_UPDATE_H_FSM_HACT_FSM_PAR_SHIFT             0
#define DPU_TMG_CMD_PART_UPDATE_H_FSM_HACT_FSM_PAR_MASK              0x000fffff /* HACT_FSM_PAR, RW, 20 bit */
#define DPU_TMG_DDIC_VACT_DET                   0x0224
#define DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_EN_SHIFT                 0
#define DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_EN_MASK                  0x00000001 /* DDIC_VACT_DET_EN, RW, 1 bit */
#define DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_THRE_SHIFT               4
#define DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_THRE_MASK                0xfffffff0 /* DDIC_VACT_DET_THRE, RW, 28 bit */
#define DPU_TMG_DDIC_TE_DEBOUNCE                0x0228
#define DPU_TMG_DDIC_TE_DEBOUNCE_TE_DEBOUNCE_IN_TIME_SHIFT           0
#define DPU_TMG_DDIC_TE_DEBOUNCE_TE_DEBOUNCE_IN_TIME_MASK            0x0000ffff /* TE_DEBOUNCE_IN_TIME, RW, 16 bit */
#define DPU_TMG_DDIC_TE_DEBOUNCE_TE_DEBOUNCE_OUT_TIME_SHIFT          16
#define DPU_TMG_DDIC_TE_DEBOUNCE_TE_DEBOUNCE_OUT_TIME_MASK           0xffff0000 /* TE_DEBOUNCE_OUT_TIME, RW, 16 bit */
#define DPU_TMG_DDIC_TE_DEBOUNCE_BYPASS         0x022c
#define DPU_TMG_DDIC_TE_DEBOUNCE_BYPASS_TE_DEBOUNCE_BYPASS_SHIFT     0
#define DPU_TMG_DDIC_TE_DEBOUNCE_BYPASS_TE_DEBOUNCE_BYPASS_MASK      0x00000001 /* TE_DEBOUNCE_BYPASS, RW, 1 bit */
#define DPU_TMG_DDIC_TE_TOUT                    0x0230
#define DPU_TMG_DDIC_TE_TOUT_DDIC_TE_TOUT_DET_EN_SHIFT               0
#define DPU_TMG_DDIC_TE_TOUT_DDIC_TE_TOUT_DET_EN_MASK                0x00000001 /* DDIC_TE_TOUT_DET_EN, RW, 1 bit */
#define DPU_TMG_DDIC_TE_TOUT_DDIC_TE_TOUT_DET_THRE_SHIFT             4
#define DPU_TMG_DDIC_TE_TOUT_DDIC_TE_TOUT_DET_THRE_MASK              0x00fffff0 /* DDIC_TE_TOUT_DET_THRE, RW, 20 bit */
#define DPU_TMG_VRR_EN_SET                      0x0250
#define DPU_TMG_VRR_EN_SET_VRR_EN_SHIFT                              0
#define DPU_TMG_VRR_EN_SET_VRR_EN_MASK                               0x00000001 /* VRR_EN, RW, 1 bit */
#define DPU_TMG_VRR_DDIC_EM_SET                 0x0254
#define DPU_TMG_VRR_DDIC_EM_SET_DDIC_EM_EN_SHIFT                     0
#define DPU_TMG_VRR_DDIC_EM_SET_DDIC_EM_EN_MASK                      0x00000001 /* DDIC_EM_EN, RW, 1 bit */
#define DPU_TMG_CMD_VRR_SKIP_EM                 0x0258
#define DPU_TMG_CMD_VRR_SKIP_EM_CMD_ACT_SKIP_EM_NUM_SHIFT            0
#define DPU_TMG_CMD_VRR_SKIP_EM_CMD_ACT_SKIP_EM_NUM_MASK             0x0000ffff /* CMD_ACT_SKIP_EM_NUM, RW, 16 bit */
#define DPU_TMG_CMD_VRR_SKIP_EM_CMD_BLK_SKIP_EM_NUM_SHIFT            16
#define DPU_TMG_CMD_VRR_SKIP_EM_CMD_BLK_SKIP_EM_NUM_MASK             0xffff0000 /* CMD_BLK_SKIP_EM_NUM, RW, 16 bit */
#define DPU_TMG_CMD_VRR_SKIP_FRAME              0x025c
#define DPU_TMG_CMD_VRR_SKIP_FRAME_CMD_SKIP_TE_NUM_SHIFT             0
#define DPU_TMG_CMD_VRR_SKIP_FRAME_CMD_SKIP_TE_NUM_MASK              0x0000ffff /* CMD_SKIP_TE_NUM, RW, 16 bit */
#define DPU_TMG_VID_VRR_ARP_EN                  0x0260
#define DPU_TMG_VID_VRR_ARP_EN_VID_DET_TE_EN_SHIFT                   0
#define DPU_TMG_VID_VRR_ARP_EN_VID_DET_TE_EN_MASK                    0x00000001 /* VID_DET_TE_EN, RW, 1 bit */
#define DPU_TMG_VID_VRR_SKIP                    0x0264
#define DPU_TMG_VID_VRR_SKIP_VID_SKIP_FRAME_NUM_SHIFT                0
#define DPU_TMG_VID_VRR_SKIP_VID_SKIP_FRAME_NUM_MASK                 0x000000ff /* VID_SKIP_FRAME_NUM, RW, 8 bit */
#define DPU_TMG_VRR_AT_ONCE_DEADLINE            0x0268
#define DPU_TMG_VRR_AT_ONCE_DEADLINE_AT_ONCE_DEADLINE_SHIFT          0
#define DPU_TMG_VRR_AT_ONCE_DEADLINE_AT_ONCE_DEADLINE_MASK           0x000fffff /* AT_ONCE_DEADLINE, RW, 20 bit */
#define DPU_TMG_VRR_AT_ONCE_EN                  0x026c
#define DPU_TMG_VRR_AT_ONCE_EN_VRR_AT_ONCE_SHIFT                     0 /* VRR_AT_ONCE, W1P, 1 bit */
#define DPU_TMG_MI_SYNC_SET                     0x0290
#define DPU_TMG_MI_SYNC_SET_MI_SYNC_EN_SHIFT                         0
#define DPU_TMG_MI_SYNC_SET_MI_SYNC_EN_MASK                          0x00000001 /* MI_SYNC_EN, RW, 1 bit */
#define DPU_TMG_MI_SYNC_SET_MS_CWU_TOUT_THRE_SHIFT                   4
#define DPU_TMG_MI_SYNC_SET_MS_CWU_TOUT_THRE_MASK                    0x000ffff0 /* MS_CWU_TOUT_THRE, RW, 16 bit */
#define DPU_TMG_CFG_WINDOW_MODE                 0x02b0
#define DPU_TMG_CFG_WINDOW_MODE_CFG_WINDOW_MODE_SHIFT                0
#define DPU_TMG_CFG_WINDOW_MODE_CFG_WINDOW_MODE_MASK                 0x00000001 /* CFG_WINDOW_MODE, RW, 1 bit */
#define DPU_TMG_NML_CMDLIST_START               0x02b4
#define DPU_TMG_NML_CMDLIST_START_CMDLIST_LN_START_SHIFT             0
#define DPU_TMG_NML_CMDLIST_START_CMDLIST_LN_START_MASK              0x000fffff /* CMDLIST_LN_START, RW, 20 bit */
#define DPU_TMG_NML_CMDLIST_END                 0x02b8
#define DPU_TMG_NML_CMDLIST_END_CMDLIST_LN_END_SHIFT                 0
#define DPU_TMG_NML_CMDLIST_END_CMDLIST_LN_END_MASK                  0x000fffff /* CMDLIST_LN_END, RW, 20 bit */
#define DPU_TMG_NML_CMDLIST_CYCLE_START         0x02bc
#define DPU_TMG_NML_CMDLIST_CYCLE_START_CMDLIST_CYCLE_START_SHIFT    0
#define DPU_TMG_NML_CMDLIST_CYCLE_START_CMDLIST_CYCLE_START_MASK     0x000fffff /* CMDLIST_CYCLE_START, RW, 20 bit */
#define DPU_TMG_NML_CMDLIST_CYCLE_END           0x02c0
#define DPU_TMG_NML_CMDLIST_CYCLE_END_CMDLIST_CYCLE_END_SHIFT        0
#define DPU_TMG_NML_CMDLIST_CYCLE_END_CMDLIST_CYCLE_END_MASK         0x000fffff /* CMDLIST_CYCLE_END, RW, 20 bit */
#define DPU_TMG_CWU_NUM_INDEX                   0x02c4
#define DPU_TMG_CWU_NUM_INDEX_CWU_NUM_SHIFT                          0
#define DPU_TMG_CWU_NUM_INDEX_CWU_NUM_MASK                           0x0000ffff /* CWU_NUM, RW, 16 bit */
#define DPU_TMG_CWU_NUM_INDEX_CWU_INDEX_SHIFT                        16
#define DPU_TMG_CWU_NUM_INDEX_CWU_INDEX_MASK                         0xffff0000 /* CWU_INDEX, RW, 16 bit */
#define DPU_TMG_CWU_UNIT                        0x02c8
#define DPU_TMG_CWU_UNIT_CWU_UNIT_SHIFT                              0
#define DPU_TMG_CWU_UNIT_CWU_UNIT_MASK                               0x0000ffff /* CWU_UNIT, RW, 16 bit */
#define DPU_TMG_CWU_UNIT_CWU_REM_SHIFT                               16
#define DPU_TMG_CWU_UNIT_CWU_REM_MASK                                0xffff0000 /* CWU_REM, RW, 16 bit */
#define DPU_TMG_CWU_BASE_LAST_CWU               0x02cc
#define DPU_TMG_CWU_BASE_LAST_CWU_CWU_BASE_NUM_SHIFT                 0
#define DPU_TMG_CWU_BASE_LAST_CWU_CWU_BASE_NUM_MASK                  0x0000ffff /* CWU_BASE_NUM, RW, 16 bit */
#define DPU_TMG_CWU_INDEX_START_POSITION        0x02d0
#define DPU_TMG_CWU_INDEX_START_POSITION_CWU_INDEX_START_POS_SHIFT   0
#define DPU_TMG_CWU_INDEX_START_POSITION_CWU_INDEX_START_POS_MASK    0x000fffff /* CWU_INDEX_START_POS, RW, 20 bit */
#define DPU_TMG_CWU_BASE_START_POSITION         0x02d4
#define DPU_TMG_CWU_BASE_START_POSITION_CWU_BASE_START_POS_SHIFT     0
#define DPU_TMG_CWU_BASE_START_POSITION_CWU_BASE_START_POS_MASK      0x000fffff /* CWU_BASE_START_POS, RW, 20 bit */
#define DPU_TMG_DIMMING_CFG0                    0x02d8
#define DPU_TMG_DIMMING_CFG0_DIMMING_EN_SHIFT                        0
#define DPU_TMG_DIMMING_CFG0_DIMMING_EN_MASK                         0x00000001 /* DIMMING_EN, RW, 1 bit */
#define DPU_TMG_DIMMING_CFG0_DIMMING_SEQ_NUM_SHIFT                   4
#define DPU_TMG_DIMMING_CFG0_DIMMING_SEQ_NUM_MASK                    0x000000f0 /* DIMMING_SEQ_NUM, RW, 4 bit */
#define DPU_TMG_DIMMING_CFG1                    0x02dc
#define DPU_TMG_DIMMING_CFG1_SEQ0_TOUT_THRE_SHIFT                    0
#define DPU_TMG_DIMMING_CFG1_SEQ0_TOUT_THRE_MASK                     0x000003ff /* SEQ0_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG1_SEQ0_REPEAT_TIMES_SHIFT                 10
#define DPU_TMG_DIMMING_CFG1_SEQ0_REPEAT_TIMES_MASK                  0x0000fc00 /* SEQ0_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG1_SEQ1_TOUT_THRE_SHIFT                    16
#define DPU_TMG_DIMMING_CFG1_SEQ1_TOUT_THRE_MASK                     0x03ff0000 /* SEQ1_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG1_SEQ1_REPEAT_TIMES_SHIFT                 26
#define DPU_TMG_DIMMING_CFG1_SEQ1_REPEAT_TIMES_MASK                  0xfc000000 /* SEQ1_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG2                    0x02e0
#define DPU_TMG_DIMMING_CFG2_SEQ2_TOUT_THRE_SHIFT                    0
#define DPU_TMG_DIMMING_CFG2_SEQ2_TOUT_THRE_MASK                     0x000003ff /* SEQ2_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG2_SEQ2_REPEAT_TIMES_SHIFT                 10
#define DPU_TMG_DIMMING_CFG2_SEQ2_REPEAT_TIMES_MASK                  0x0000fc00 /* SEQ2_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG2_SEQ3_TOUT_THRE_SHIFT                    16
#define DPU_TMG_DIMMING_CFG2_SEQ3_TOUT_THRE_MASK                     0x03ff0000 /* SEQ3_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG2_SEQ3_REPEAT_TIMES_SHIFT                 26
#define DPU_TMG_DIMMING_CFG2_SEQ3_REPEAT_TIMES_MASK                  0xfc000000 /* SEQ3_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG3                    0x02e4
#define DPU_TMG_DIMMING_CFG3_SEQ4_TOUT_THRE_SHIFT                    0
#define DPU_TMG_DIMMING_CFG3_SEQ4_TOUT_THRE_MASK                     0x000003ff /* SEQ4_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG3_SEQ4_REPEAT_TIMES_SHIFT                 10
#define DPU_TMG_DIMMING_CFG3_SEQ4_REPEAT_TIMES_MASK                  0x0000fc00 /* SEQ4_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG3_SEQ5_TOUT_THRE_SHIFT                    16
#define DPU_TMG_DIMMING_CFG3_SEQ5_TOUT_THRE_MASK                     0x03ff0000 /* SEQ5_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG3_SEQ5_REPEAT_TIMES_SHIFT                 26
#define DPU_TMG_DIMMING_CFG3_SEQ5_REPEAT_TIMES_MASK                  0xfc000000 /* SEQ5_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG4                    0x02e8
#define DPU_TMG_DIMMING_CFG4_SEQ6_TOUT_THRE_SHIFT                    0
#define DPU_TMG_DIMMING_CFG4_SEQ6_TOUT_THRE_MASK                     0x000003ff /* SEQ6_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG4_SEQ6_REPEAT_TIMES_SHIFT                 10
#define DPU_TMG_DIMMING_CFG4_SEQ6_REPEAT_TIMES_MASK                  0x0000fc00 /* SEQ6_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG4_SEQ7_TOUT_THRE_SHIFT                    16
#define DPU_TMG_DIMMING_CFG4_SEQ7_TOUT_THRE_MASK                     0x03ff0000 /* SEQ7_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG4_SEQ7_REPEAT_TIMES_SHIFT                 26
#define DPU_TMG_DIMMING_CFG4_SEQ7_REPEAT_TIMES_MASK                  0xfc000000 /* SEQ7_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG5                    0x02ec
#define DPU_TMG_DIMMING_CFG5_SEQ8_TOUT_THRE_SHIFT                    0
#define DPU_TMG_DIMMING_CFG5_SEQ8_TOUT_THRE_MASK                     0x000003ff /* SEQ8_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG5_SEQ8_REPEAT_TIMES_SHIFT                 10
#define DPU_TMG_DIMMING_CFG5_SEQ8_REPEAT_TIMES_MASK                  0x0000fc00 /* SEQ8_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG5_SEQ9_TOUT_THRE_SHIFT                    16
#define DPU_TMG_DIMMING_CFG5_SEQ9_TOUT_THRE_MASK                     0x03ff0000 /* SEQ9_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG5_SEQ9_REPEAT_TIMES_SHIFT                 26
#define DPU_TMG_DIMMING_CFG5_SEQ9_REPEAT_TIMES_MASK                  0xfc000000 /* SEQ9_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG6                    0x02f0
#define DPU_TMG_DIMMING_CFG6_SEQ10_TOUT_THRE_SHIFT                   0
#define DPU_TMG_DIMMING_CFG6_SEQ10_TOUT_THRE_MASK                    0x000003ff /* SEQ10_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG6_SEQ10_REPEAT_TIMES_SHIFT                10
#define DPU_TMG_DIMMING_CFG6_SEQ10_REPEAT_TIMES_MASK                 0x0000fc00 /* SEQ10_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG6_SEQ11_TOUT_THRE_SHIFT                   16
#define DPU_TMG_DIMMING_CFG6_SEQ11_TOUT_THRE_MASK                    0x03ff0000 /* SEQ11_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG6_SEQ11_REPEAT_TIMES_SHIFT                26
#define DPU_TMG_DIMMING_CFG6_SEQ11_REPEAT_TIMES_MASK                 0xfc000000 /* SEQ11_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG7                    0x02f4
#define DPU_TMG_DIMMING_CFG7_SEQ12_TOUT_THRE_SHIFT                   0
#define DPU_TMG_DIMMING_CFG7_SEQ12_TOUT_THRE_MASK                    0x000003ff /* SEQ12_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG7_SEQ12_REPEAT_TIMES_SHIFT                10
#define DPU_TMG_DIMMING_CFG7_SEQ12_REPEAT_TIMES_MASK                 0x0000fc00 /* SEQ12_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG7_SEQ13_TOUT_THRE_SHIFT                   16
#define DPU_TMG_DIMMING_CFG7_SEQ13_TOUT_THRE_MASK                    0x03ff0000 /* SEQ13_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG7_SEQ13_REPEAT_TIMES_SHIFT                26
#define DPU_TMG_DIMMING_CFG7_SEQ13_REPEAT_TIMES_MASK                 0xfc000000 /* SEQ13_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG8                    0x02f8
#define DPU_TMG_DIMMING_CFG8_SEQ14_TOUT_THRE_SHIFT                   0
#define DPU_TMG_DIMMING_CFG8_SEQ14_TOUT_THRE_MASK                    0x000003ff /* SEQ14_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG8_SEQ14_REPEAT_TIMES_SHIFT                10
#define DPU_TMG_DIMMING_CFG8_SEQ14_REPEAT_TIMES_MASK                 0x0000fc00 /* SEQ14_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DIMMING_CFG8_SEQ15_TOUT_THRE_SHIFT                   16
#define DPU_TMG_DIMMING_CFG8_SEQ15_TOUT_THRE_MASK                    0x03ff0000 /* SEQ15_TOUT_THRE, RW, 10 bit */
#define DPU_TMG_DIMMING_CFG8_SEQ15_REPEAT_TIMES_SHIFT                26
#define DPU_TMG_DIMMING_CFG8_SEQ15_REPEAT_TIMES_MASK                 0xfc000000 /* SEQ15_REPEAT_TIMES, RW, 6 bit */
#define DPU_TMG_DOZE_RISING                     0x0300
#define DPU_TMG_DOZE_RISING_DOZE_ENTER_EN_SHIFT                      0
#define DPU_TMG_DOZE_RISING_DOZE_ENTER_EN_MASK                       0x00000001 /* DOZE_ENTER_EN, RW, 1 bit */
#define DPU_TMG_DOZE_RISING_DOZE_DLY_FM_SHIFT                        4
#define DPU_TMG_DOZE_RISING_DOZE_DLY_FM_MASK                         0x00000ff0 /* DOZE_DLY_FM, RW, 8 bit */
#define DPU_TMG_DOZE_RISING_DOZE_LN_START_SHIFT                      12
#define DPU_TMG_DOZE_RISING_DOZE_LN_START_MASK                       0xfffff000 /* DOZE_LN_START, RW, 20 bit */
#define DPU_TMG_DOZE_FALLING                    0x0304
#define DPU_TMG_DOZE_FALLING_DOZE_PRE_FM_SHIFT                       0
#define DPU_TMG_DOZE_FALLING_DOZE_PRE_FM_MASK                        0x000000ff /* DOZE_PRE_FM, RW, 8 bit */
#define DPU_TMG_DOZE_FALLING_DOZE_LN_END_SHIFT                       8
#define DPU_TMG_DOZE_FALLING_DOZE_LN_END_MASK                        0x0fffff00 /* DOZE_LN_END, RW, 20 bit */
#define DPU_TMG_PWDW_RISING                     0x0308
#define DPU_TMG_PWDW_RISING_PART_PW_EN_SHIFT                         0
#define DPU_TMG_PWDW_RISING_PART_PW_EN_MASK                          0x00000001 /* PART_PW_EN, RW, 1 bit */
#define DPU_TMG_PWDW_RISING_PART_PWDW_DLY_FM_SHIFT                   4
#define DPU_TMG_PWDW_RISING_PART_PWDW_DLY_FM_MASK                    0x00000ff0 /* PART_PWDW_DLY_FM, RW, 8 bit */
#define DPU_TMG_PWDW_RISING_PART_PWDW_LN_START_SHIFT                 12
#define DPU_TMG_PWDW_RISING_PART_PWDW_LN_START_MASK                  0xfffff000 /* PART_PWDW_LN_START, RW, 20 bit */
#define DPU_TMG_PW_READY_THRE                   0x030c
#define DPU_TMG_PW_READY_THRE_PW_READY_THRE_SHIFT                    0
#define DPU_TMG_PW_READY_THRE_PW_READY_THRE_MASK                     0x00003fff /* PW_READY_THRE, RW, 14 bit */
#define DPU_TMG_ULPS_ENTER                      0x0310
#define DPU_TMG_ULPS_ENTER_ULPS_EN_SHIFT                             0
#define DPU_TMG_ULPS_ENTER_ULPS_EN_MASK                              0x00000001 /* ULPS_EN, RW, 1 bit */
#define DPU_TMG_ULPS_ENTER_ULPS_ENTER_DLY_FM_SHIFT                   4
#define DPU_TMG_ULPS_ENTER_ULPS_ENTER_DLY_FM_MASK                    0x00000ff0 /* ULPS_ENTER_DLY_FM, RW, 8 bit */
#define DPU_TMG_ULPS_ENTER_ULPS_ENTER_LN_START_SHIFT                 12
#define DPU_TMG_ULPS_ENTER_ULPS_ENTER_LN_START_MASK                  0xfffff000 /* ULPS_ENTER_LN_START, RW, 20 bit */
#define DPU_TMG_IDLE_DVFS_GAP                   0x0314
#define DPU_TMG_IDLE_DVFS_GAP_IDLE_DVFS_GAP_NUM_SHIFT                0
#define DPU_TMG_IDLE_DVFS_GAP_IDLE_DVFS_GAP_NUM_MASK                 0x000fffff /* IDLE_DVFS_GAP_NUM, RW, 20 bit */
#define DPU_TMG_AUTO_CG_SET                     0x0318
#define DPU_TMG_AUTO_CG_SET_TOP_CG_GAP_NUM_SHIFT                     0
#define DPU_TMG_AUTO_CG_SET_TOP_CG_GAP_NUM_MASK                      0x000000ff /* TOP_CG_GAP_NUM, RW, 8 bit */
#define DPU_TMG_AUTO_CG_SET_CG_GAP_NUM_SHIFT                         8
#define DPU_TMG_AUTO_CG_SET_CG_GAP_NUM_MASK                          0x0000ff00 /* CG_GAP_NUM, RW, 8 bit */
#define DPU_TMG_SRAM_LP_RISING                  0x031c
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_ENTER_EN_SHIFT                0
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_ENTER_EN_MASK                 0x00000001 /* SRAM_LP_ENTER_EN, RW, 1 bit */
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_DLY_FM_SHIFT                  4
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_DLY_FM_MASK                   0x00000ff0 /* SRAM_LP_DLY_FM, RW, 8 bit */
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_LN_START_SHIFT                12
#define DPU_TMG_SRAM_LP_RISING_SRAM_LP_LN_START_MASK                 0xfffff000 /* SRAM_LP_LN_START, RW, 20 bit */
#define DPU_TMG_SRAM_LP_FALLING                 0x0320
#define DPU_TMG_SRAM_LP_FALLING_SRAM_LP_PRE_FM_SHIFT                 0
#define DPU_TMG_SRAM_LP_FALLING_SRAM_LP_PRE_FM_MASK                  0x000000ff /* SRAM_LP_PRE_FM, RW, 8 bit */
#define DPU_TMG_SRAM_LP_FALLING_SRAM_LP_LN_END_SHIFT                 8
#define DPU_TMG_SRAM_LP_FALLING_SRAM_LP_LN_END_MASK                  0x0fffff00 /* SRAM_LP_LN_END, RW, 20 bit */
#define DPU_TMG_UNDERFLOW_LP_ENABLE             0x032c
#define DPU_TMG_UNDERFLOW_LP_ENABLE_UNDERFLOW_LP_EN_SHIFT            0
#define DPU_TMG_UNDERFLOW_LP_ENABLE_UNDERFLOW_LP_EN_MASK             0x000000ff /* UNDERFLOW_LP_EN, RW, 8 bit */
#define DPU_TMG_AUTO_TEST_MODE                  0x0340
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_EN_SHIFT                0
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_EN_MASK                 0x00000001 /* AUTO_SELFTEST_EN, RW, 1 bit */
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_SRC_SHIFT               1
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_SRC_MASK                0x00000002 /* AUTO_SELFTEST_SRC, RW, 1 bit */
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_MODE_SHIFT              4
#define DPU_TMG_AUTO_TEST_MODE_AUTO_SELFTEST_MODE_MASK               0x000000f0 /* AUTO_SELFTEST_MODE, RW, 4 bit */
#define DPU_TMG_AUTO_TEST_MANU                  0x0344
#define DPU_TMG_AUTO_TEST_MANU_AUTO_SELFTEST_MAN_RGB_SHIFT           0
#define DPU_TMG_AUTO_TEST_MANU_AUTO_SELFTEST_MAN_RGB_MASK            0x3fffffff /* AUTO_SELFTEST_MAN_RGB, RW, 30 bit */
#define DPU_TMG_AUTO_GEN_RELOAD                 0x0348
#define DPU_TMG_AUTO_GEN_RELOAD_SELF_GEN_RELOAD_PLS_SHIFT            0 /* SELF_GEN_RELOAD_PLS, W1P, 1 bit */
#define DPU_TMG_TIMSTAMP_LOW                    0x0370
#define DPU_TMG_TIMSTAMP_HIGH                   0x0374
#define DPU_TMG_TMG_DEBUG_EN                    0x0390
#define DPU_TMG_TMG_DEBUG_EN_IPI_CRC_EN_SHIFT                        0
#define DPU_TMG_TMG_DEBUG_EN_IPI_CRC_EN_MASK                         0x00000001 /* IPI_CRC_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_EN_UNDERFLOW_CNT_EN_SHIFT                  1
#define DPU_TMG_TMG_DEBUG_EN_UNDERFLOW_CNT_EN_MASK                   0x00000002 /* UNDERFLOW_CNT_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_EN_DDIC_TE_DRIFT_EN_SHIFT                  2
#define DPU_TMG_TMG_DEBUG_EN_DDIC_TE_DRIFT_EN_MASK                   0x00000004 /* DDIC_TE_DRIFT_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_EN_MIPI_ULPS_ST_DET_EN_SHIFT               3
#define DPU_TMG_TMG_DEBUG_EN_MIPI_ULPS_ST_DET_EN_MASK                0x00000008 /* MIPI_ULPS_ST_DET_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_EN_IPI_HALT_DET_EN_SHIFT                   4
#define DPU_TMG_TMG_DEBUG_EN_IPI_HALT_DET_EN_MASK                    0x00000010 /* IPI_HALT_DET_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_EN_IPI_DATAEN_BUBBLE_DET_EN_SHIFT          5
#define DPU_TMG_TMG_DEBUG_EN_IPI_DATAEN_BUBBLE_DET_EN_MASK           0x00000020 /* IPI_DATAEN_BUBBLE_DET_EN, RW, 1 bit */
#define DPU_TMG_TMG_DEBUG_CRC_SET               0x0394
#define DPU_TMG_TMG_DEBUG_CRC_SET_IPI_DATA_CRC_XOR_OUT_SHIFT         0
#define DPU_TMG_TMG_DEBUG_CRC_SET_IPI_DATA_CRC_XOR_OUT_MASK          0x0000ffff /* IPI_DATA_CRC_XOR_OUT, RW, 16 bit */
#define DPU_TMG_TMG_DEBUG_CRC_SET_IPI_DATA_CRC_INIT_SHIFT            16
#define DPU_TMG_TMG_DEBUG_CRC_SET_IPI_DATA_CRC_INIT_MASK             0xffff0000 /* IPI_DATA_CRC_INIT, RW, 16 bit */
#define DPU_TMG_TMG_OBUF_DEBUG_0                0x0398
#define DPU_TMG_TMG_OBUF_DEBUG_0_OBUF_LVL_CNT_START_SHIFT            0
#define DPU_TMG_TMG_OBUF_DEBUG_0_OBUF_LVL_CNT_START_MASK             0x000fffff /* OBUF_LVL_CNT_START, RW, 20 bit */
#define DPU_TMG_TMG_OBUF_DEBUG_1                0x039c
#define DPU_TMG_TMG_OBUF_DEBUG_1_OBUF_LVL_CNT_END_SHIFT              0
#define DPU_TMG_TMG_OBUF_DEBUG_1_OBUF_LVL_CNT_END_MASK               0x000fffff /* OBUF_LVL_CNT_END, RW, 20 bit */
#define DPU_TMG_TMG_OBUF_DEBUG_2                0x03a0
#define DPU_TMG_TMG_OBUF_DEBUG_2_OBUF_LVL_CNT_1TO4_SHIFT             0
#define DPU_TMG_TMG_OBUF_DEBUG_2_OBUF_LVL_CNT_1TO4_MASK              0x000fffff /* OBUF_LVL_CNT_1TO4, RW, 20 bit */
#define DPU_TMG_TMG_OBUF_DEBUG_3                0x03a4
#define DPU_TMG_TMG_OBUF_DEBUG_3_OBUF_LVL_CNT_2TO4_SHIFT             0
#define DPU_TMG_TMG_OBUF_DEBUG_3_OBUF_LVL_CNT_2TO4_MASK              0x000fffff /* OBUF_LVL_CNT_2TO4, RW, 20 bit */
#define DPU_TMG_TMG_OBUF_DEBUG_4                0x03a8
#define DPU_TMG_TMG_OBUF_DEBUG_4_OBUF_LVL_CNT_3TO4_SHIFT             0
#define DPU_TMG_TMG_OBUF_DEBUG_4_OBUF_LVL_CNT_3TO4_MASK              0x000fffff /* OBUF_LVL_CNT_3TO4, RW, 20 bit */
#define DPU_TMG_TMG_DEBUG_WORK_EN               0x03b0
#define DPU_TMG_TMG_DEBUG_WORK_EN_TMG_WORK_EN_SHIFT                  0
#define DPU_TMG_TMG_DEBUG_WORK_EN_TMG_WORK_EN_MASK                   0x00000001 /* tmg_work_en, RO, 1 bit */
#define DPU_TMG_TMG_DEBUG_CRC01                 0x03b4
#define DPU_TMG_TMG_DEBUG_CRC23                 0x03b8
#define DPU_TMG_TMG_DEBUG_CRC01_SBS             0x03bc
#define DPU_TMG_TMG_DEBUG_CRC23_SBS             0x03c0
#define DPU_TMG_TMG_DEBUG_V                     0x03c4
#define DPU_TMG_TMG_DEBUG_V_FSM_DEBUG_SHIFT     20
#define DPU_TMG_TMG_DEBUG_H                     0x03c8
#define DPU_TMG_TMG_DEBUG_UNDERFLOW             0x03cc
#define DPU_TMG_TMG_DEBUG_IPI_IF                0x03d0
#define DPU_TMG_TMG_DEBUG_IP                    0x03d4
#define DPU_TMG_TMG_DEBUG_LP                    0x03d8
#define DPU_TMG_TMG_DEBUG_MI_SYNC               0x03dc
#define DPU_TMG_TMG_DEBUG_VRR                   0x03e0
#define DPU_TMG_TMG_DEBUG_TE_DEFIT              0x03e4
#define DPU_TMG_TMG_DEBUG_WAIT_DATA             0x03e8
#define DPU_TMG_TMG_DEBUG_IPI_CTRL              0x03ec



/**
  * @union       dpu_tmg_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_tmg_reg_default_ns_t;
/**
  * @union       dpu_tmg_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_tmg_reg_default_se_t;
/**
  * @union       dpu_tmg_reload_en_ns_t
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
} dpu_tmg_reload_en_ns_t;
/**
  * @union       dpu_tmg_reload_en_se_t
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
} dpu_tmg_reload_en_se_t;
/**
  * @union       dpu_tmg_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_tmg_force_pulse_t;
/**
  * @union       dpu_tmg_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_tmg_force_pulse_se_t;
/**
  * @union       dpu_tmg_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_secu_en_t;
/**
  * @union       dpu_tmg_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_tmg_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_tmg_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_tmg_lbus_err_irq_int_force_t;
/**
  * @union       dpu_tmg_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_tmg_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_tmg_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_tmg_lbus_err_irq_int_status_t;
/**
  * @union       dpu_tmg_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, reserved */
    } reg;
} dpu_tmg_lbus_err_int_addr_t;
/**
  * @union       dpu_tmg_tmg_enable_t
  * @address     0x0050
  * @brief       tmg enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_en     :  1; /* RW, reset: 0x0, tmg使能信号（只能用CPU配置） */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_enable_t;
/**
  * @union       dpu_tmg_tmg_screen_mode_set_t
  * @address     0x0054
  * @brief       tmg screen mode set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int screen_mode :  1; /* RW, reset: 0x0, 选择支持的屏幕类型：DP固定配置为1（只能用CPU配置）\n0：Command Mode ； \n1：Video Mode； */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_screen_mode_set_t;
/**
  * @union       dpu_tmg_tmg_sbs_set_t
  * @address     0x0058
  * @brief       tmg sbs enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sbs_en     :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nSBS使能：（只能用CPU配置）\n0：关闭SBS使能 ； \n1：打开SBS使能； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_sbs_set_t;
/**
  * @union       dpu_tmg_suspend_en_t
  * @address     0x0070
  * @brief       tmg suspend enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int suspend_en :  1; /* RW, reset: 0x0, TMG 暂停使能：（只能用CPU配置）\n0：关闭暂停功能；\n1：开启暂停功能； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_suspend_en_t;
/**
  * @union       dpu_tmg_base_frame_sel_t
  * @address     0x0090
  * @brief       base frame timing sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int base_sel   :  2; /* RW, reset: 0x0, （只供DSI_TMG使用）\nBase帧率选择：提供四组Hblank和Vblank寄存器选择；0/1/2/3 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_tmg_base_frame_sel_t;
/**
  * @union       dpu_tmg_h_resolution_t
  * @address     0x0094
  * @brief       hactive
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hact       : 20; /* RW, reset: 0x00640, 分辨率中，H方向的数值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_h_resolution_t;
/**
  * @union       dpu_tmg_h_resolution_fsm_t
  * @address     0x0098
  * @brief       hactive_fsm
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hact_fsm   : 20; /* RW, reset: 0x00640, 1.DSC数据格式:hact_fsm = (hact/6) + (（hact%6） ！= 0)；\n2. RGB数据格式：等于hact */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_h_resolution_fsm_t;
/**
  * @union       dpu_tmg_v_resolution_t
  * @address     0x009c
  * @brief       Vactive
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vact       : 20; /* RW, reset: 0x00008, 分辨率中，V方向的数值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_v_resolution_t;
/**
  * @union       dpu_tmg_hsa_0_t
  * @address     0x00a0
  * @brief       hsa_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hsa0       : 20; /* RW, reset: 0x0000c, 第0组HSA值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsa_0_t;
/**
  * @union       dpu_tmg_hbp_0_t
  * @address     0x00a4
  * @brief       hbp_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hbp0       : 20; /* RW, reset: 0x0000c, 第0组HSA值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hbp_0_t;
/**
  * @union       dpu_tmg_hfp_0_t
  * @address     0x00a8
  * @brief       hfp_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hfp0       : 20; /* RW, reset: 0x0000c, 第0组HFP值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hfp_0_t;
/**
  * @union       dpu_tmg_vsa_0_t
  * @address     0x00ac
  * @brief       vsa_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vsa0       : 20; /* RW, reset: 0x00008, 第0组VSA值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vsa_0_t;
/**
  * @union       dpu_tmg_vbp_0_t
  * @address     0x00b0
  * @brief       vbp_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vbp0       : 20; /* RW, reset: 0x00008, 第0组VBP值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vbp_0_t;
/**
  * @union       dpu_tmg_vfp_0_t
  * @address     0x00b4
  * @brief       vfp_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vfp0       : 20; /* RW, reset: 0x00008, 第0组VFP值 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vfp_0_t;
/**
  * @union       dpu_tmg_ext_vfp_0_t
  * @address     0x00b8
  * @brief       ext_vfp_0_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_vfp0   : 20; /* RW, reset: 0x00000, 第0组EXT_VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_ext_vfp_0_t;
/**
  * @union       dpu_tmg_hsa_1_t
  * @address     0x00bc
  * @brief       hsa_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hsa1       : 20; /* RW, reset: 0x0000c, 第1组HSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsa_1_t;
/**
  * @union       dpu_tmg_hbp_1_t
  * @address     0x00c0
  * @brief       hbp_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hbp1       : 20; /* RW, reset: 0x0000c, 第1组HBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hbp_1_t;
/**
  * @union       dpu_tmg_hfp_1_t
  * @address     0x00c4
  * @brief       hfp_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hfp1       : 20; /* RW, reset: 0x0000c, 第1组HFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hfp_1_t;
/**
  * @union       dpu_tmg_vsa_1_t
  * @address     0x00c8
  * @brief       vsa_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vsa1       : 20; /* RW, reset: 0x00008, 第1组VSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vsa_1_t;
/**
  * @union       dpu_tmg_vbp_1_t
  * @address     0x00cc
  * @brief       vbp_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vbp1       : 20; /* RW, reset: 0x00008, 第1组VBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vbp_1_t;
/**
  * @union       dpu_tmg_vfp_1_t
  * @address     0x00d0
  * @brief       vfp_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vfp1       : 20; /* RW, reset: 0x00008, 第1组VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vfp_1_t;
/**
  * @union       dpu_tmg_ext_vfp_1_t
  * @address     0x00d4
  * @brief       ext_vfp_1_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_vfp1   : 20; /* RW, reset: 0x00000, 第1组EXT_VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_ext_vfp_1_t;
/**
  * @union       dpu_tmg_hsa_2_t
  * @address     0x00d8
  * @brief       hsa_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hsa2       : 20; /* RW, reset: 0x0000c, 第2组HSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsa_2_t;
/**
  * @union       dpu_tmg_hbp_2_t
  * @address     0x00dc
  * @brief       hbp_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hbp2       : 20; /* RW, reset: 0x0000c, 第2组HBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hbp_2_t;
/**
  * @union       dpu_tmg_hfp_2_t
  * @address     0x00e0
  * @brief       hfp_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hfp2       : 20; /* RW, reset: 0x0000c, 第2组HFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hfp_2_t;
/**
  * @union       dpu_tmg_vsa_2_t
  * @address     0x00e4
  * @brief       vsa_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vsa2       : 20; /* RW, reset: 0x00008, 第2组VSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vsa_2_t;
/**
  * @union       dpu_tmg_vbp_2_t
  * @address     0x00e8
  * @brief       vbp_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vbp2       : 20; /* RW, reset: 0x00008, 第2组VBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vbp_2_t;
/**
  * @union       dpu_tmg_vfp_2_t
  * @address     0x00ec
  * @brief       vfp_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vfp2       : 20; /* RW, reset: 0x00008, 第2组VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vfp_2_t;
/**
  * @union       dpu_tmg_ext_vfp_2_t
  * @address     0x0100
  * @brief       ext_vfp_2_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_vfp2   : 20; /* RW, reset: 0x00000, 第2组EXT_VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_ext_vfp_2_t;
/**
  * @union       dpu_tmg_hsa_3_t
  * @address     0x0104
  * @brief       hsa_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hsa3       : 20; /* RW, reset: 0x0000c, 第3组HSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsa_3_t;
/**
  * @union       dpu_tmg_hbp_3_t
  * @address     0x0108
  * @brief       hbp_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hbp3       : 20; /* RW, reset: 0x0000c, 第3组HBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hbp_3_t;
/**
  * @union       dpu_tmg_hfp_3_t
  * @address     0x010c
  * @brief       hfp_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hfp3       : 20; /* RW, reset: 0x0000c, 第3组HFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hfp_3_t;
/**
  * @union       dpu_tmg_vsa_3_t
  * @address     0x0110
  * @brief       vsa_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vsa3       : 20; /* RW, reset: 0x00008, 第3组VSA值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vsa_3_t;
/**
  * @union       dpu_tmg_vbp_3_t
  * @address     0x0114
  * @brief       vbp_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vbp3       : 20; /* RW, reset: 0x00008, 第3组VBP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vbp_3_t;
/**
  * @union       dpu_tmg_vfp_3_t
  * @address     0x0118
  * @brief       vfp_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vfp3       : 20; /* RW, reset: 0x00008, 第3组VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vfp_3_t;
/**
  * @union       dpu_tmg_ext_vfp_3_t
  * @address     0x011c
  * @brief       ext_vfp_3_timing
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_vfp3   : 20; /* RW, reset: 0x00000, 第3组EXT_VFP值（只供DSI_TMG使用） */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_ext_vfp_3_t;
/**
  * @union       dpu_tmg_init_timing_t
  * @address     0x0130
  * @brief       tmg initial time set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int init_ln_num : 20; /* RW, reset: 0x00014, INIT状态的行数，根据实际情况调整：（只能用CPU配置） */
        unsigned int reserved_0  : 12; /* NA, reserved */
    } reg;
} dpu_tmg_init_timing_t;
/**
  * @union       dpu_tmg_tmg_prefetch_t
  * @address     0x0140
  * @brief       tmg prefetch set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prefetch_set     : 20; /* RW, reset: 0x00018, 配置提前行数（只能用CPU配置） */
        unsigned int prefetch_pos_sel :  1; /* RW, reset: 0x0, 提前多少行恢复RDMA预取正常优先级时刻点：（只能用CPU配置）\n0: 参考点为vact start\n1：参考点为vsync上升沿 */
        unsigned int reserved_0       : 11; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_prefetch_t;
/**
  * @union       dpu_tmg_sensor_vsync_set_t
  * @address     0x0150
  * @brief       sensor vsync set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sensor_vsync_ln_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n配置给Sensor的Vsync信号发生时刻所在行（vsync为参考点） */
        unsigned int sensor_vsync_mode   :  2; /* RW, reset: 0x0, （只供DSI_TMG使用）\nSensor Vsync输出模式：\n0：不输出；\n1：每个送显帧率输出（Video Mode不配置cfg_rdy的自刷新不输出）。\n2：每个业务帧率都输出； */
        unsigned int reserved_0          : 10; /* NA, reserved */
    } reg;
} dpu_tmg_sensor_vsync_set_t;
/**
  * @union       dpu_tmg_tp_vsync_set_t
  * @address     0x0154
  * @brief       tp vsync set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tp_vsync_ln_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n配置给TP的Vsync信号发生时刻所在行（vsync为参考点） */
        unsigned int tp_vsync_mode   :  2; /* RW, reset: 0x0, （只供DSI_TMG使用）\nTP Vsync输出使能：\n0：不输出；\n1：每个送显帧率输出（Video Mode不配置cfg_rdy的自刷新不输出）。\n2：每个业务帧率都输出； */
        unsigned int reserved_0      : 10; /* NA, reserved */
    } reg;
} dpu_tmg_tp_vsync_set_t;
/**
  * @union       dpu_tmg_vact_cfg_ln_t
  * @address     0x0180
  * @brief       vact cfg line int
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vact_cfg_ln : 20; /* RW, reset: 0x00000, Vact期间输出的中断：在指定的行输出中断；（vact start为参考点） */
        unsigned int reserved_0  : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vact_cfg_ln_t;
/**
  * @union       dpu_tmg_vact_hof_t
  * @address     0x0184
  * @brief       vact hof int
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vact_hof_sel :  2; /* RW, reset: 0x0, vact期间的终端：\n0：Vact区间的1/2处输出中断；\n1：Vact区间的1/4处输出中断；\n2：Vact区间的3/4处输出中断； */
        unsigned int reserved_0   : 30; /* NA, reserved */
    } reg;
} dpu_tmg_vact_hof_t;
/**
  * @union       dpu_tmg_cfg_cmdlist_event_t
  * @address     0x0188
  * @brief       cfg cmdlist event
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_event_ln_num : 20; /* RW, reset: 0x00001, 可以配在V方向的任意一行，输出该cmdlist事件：（vsync为参考点）\n1. 一般是配置在TMG顶层关钟投票为低电平时刻，比如在eof之前或者配置窗口之后；\n2. 不能配置在WTTE区间上，即不能等于（VSA+VBP+VACT-1） */
        unsigned int reserved_0           : 12; /* NA, reserved */
    } reg;
} dpu_tmg_cfg_cmdlist_event_t;
/**
  * @union       dpu_tmg_tmg_data_format_t
  * @address     0x01a0
  * @brief       tmg data format set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_format :  2; /* RW, reset: 0x0, 配置TMG数据格式：\n0:RGB888\n1:RGB101010\n2:DSC */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_data_format_t;
/**
  * @union       dpu_tmg_ipi_data_format_t
  * @address     0x01a4
  * @brief       ipi data format set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_format      :  5; /* RW, reset: 0x00, DSI IPI接口，配置DSI数据格式：\n0000：RGB\n0001:  YCbCr 4:2:2\n0011：YCbCr 4:2:0\n0100:  YCbCr 4:2:2-Loosely\n0101：RGB – Loosely\n1011：Compressed Data\nDP IPI接口，配置DSI数据格式：\n00000：RGB\n00001:  YCbCr 4:2:2\n00011：YCbCr 4:2:0\n00100:  YCbCr 4:2:2-Loosely\n00101：RGB – Loosely\n01011：Compressed Data */
        unsigned int reserved_0      : 11; /* NA, Reserved */
        unsigned int ipi_color_depth :  5; /* RW, reset: 0x05, DSI IPI接口，配置DSI数据格式：\n0010： 5-6-5bits\n0011: 6bits\n0101: 8bits\n0110: 10bits\n0111： 12bits\nDP IPI接口，配置DSI数据格式：\n00010： 5-6-5bits\n00011: 6bits\n00101: 8bits\n00110: 10bits\n0111： 12bits \n01110：DSC */
        unsigned int reserved_1      : 11; /* NA, reserved */
    } reg;
} dpu_tmg_ipi_data_format_t;
/**
  * @union       dpu_tmg_ipi_if_cmd_t
  * @address     0x01b0
  * @brief       ipi if command
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_tear_en       :  1; /* RW, reset: 0x0, 带内TE使能 */
        unsigned int ipi_shutdw_en     :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nIPI接口，shut down命令 */
        unsigned int ipi_colorm_en     :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nIPI接口，color mode命令 */
        unsigned int reserved_0        :  1; /* NA, Reserved */
        unsigned int ipi_tear_sbs_mode :  2; /* RW, reset: 0x0, SBS场景下选择输出哪个MIPI端口输出ipi_tear_req信号：（只供DSI_TMG使用）\n0：DSI_TMG0;\n1:DSI_TMG1; */
        unsigned int reserved_1        : 26; /* NA, reserved */
    } reg;
} dpu_tmg_ipi_if_cmd_t;
/**
  * @union       dpu_tmg_ipi_hibernate_enter_t
  * @address     0x01b4
  * @brief       ipi hibernate enter set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_hibernate_en       :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nVideo Mode使用hiberante机制使MIPI进入和退出ULPS */
        unsigned int reserved_0             :  3; /* NA, Reserved */
        unsigned int hibernate_enter_ln_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n配置hibernate req拉高时间点（vsync为参考点） */
        unsigned int reserved_1             :  8; /* NA, reserved */
    } reg;
} dpu_tmg_ipi_hibernate_enter_t;
/**
  * @union       dpu_tmg_ipi_hibernate_exit_t
  * @address     0x01b8
  * @brief       ipi hibernate exit set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hibernate_exit_ln_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n配置hibernate req拉低时间点（vsync为参考点） */
        unsigned int reserved_0            : 12; /* NA, reserved */
    } reg;
} dpu_tmg_ipi_hibernate_exit_t;
/**
  * @union       dpu_tmg_ipi_if_pol_t
  * @address     0x01bc
  * @brief       ipi if pol set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_vsync_pol  :  1; /* RW, reset: 0x0, （只供DP_TMG使用）（只能用CPU配置）\nVsync极性，原极性高电平有效输出：\n0：原极性\n1：反极性   */
        unsigned int ipi_hsync_pol  :  1; /* RW, reset: 0x0, （只供DP_TMG使用）（只能用CPU配置）\nHsync极性，原极性高电平有效输出：\n0：原极性\n1：反极性 */
        unsigned int ipi_dataen_pol :  1; /* RW, reset: 0x0, （只供DP_TMG使用）（只能用CPU配置）\nDataen极性，原极性高电平有效输出：\n0：原极性\n1：反极性 */
        unsigned int reserved_0     : 29; /* NA, reserved */
    } reg;
} dpu_tmg_ipi_if_pol_t;
/**
  * @union       dpu_tmg_deep_lp11_en_t
  * @address     0x01c0
  * @brief       deep lp11 enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int deep_lp11_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）（只能用CPU配置）\n下一帧MIPI进入Deep lp11使能：\n0：不进入；\n1：进入； */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_tmg_deep_lp11_en_t;
/**
  * @union       dpu_tmg_deep_lp11_exit_t
  * @address     0x01c4
  * @brief       deep lp11 exit
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int deep_lp11_exit_ln_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n配置Deep_lp11_en信号拉低的时刻点（行首）（vsync为参考点） */
        unsigned int reserved_0            : 12; /* NA, reserved */
    } reg;
} dpu_tmg_deep_lp11_exit_t;
/**
  * @union       dpu_tmg_deep_lp11_gap_num_t
  * @address     0x01c8
  * @brief       deep lp11 gap number
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int deep_lp11_gap_num : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n表示deep lp11保持为高电平超过20us所需要的行数，硬件内部可能会多0~1行的误差；（20us/(Htotal/4*Tipi_clk）） */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_deep_lp11_gap_num_t;
/**
  * @union       dpu_tmg_deep_lp11_flag_t
  * @address     0x01cc
  * @brief       deep lp11 flag for sw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int deep_lp11_flag_for_sw :  1; /* RO, reset: 0x0, （只供DSI_TMG使用）\n软件根据此信号配置REG_DEEP_LP11_EN信号：\n此信号为低电平的时候才能配置REG_DEEP_LP11_EN信号为1 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_tmg_deep_lp11_flag_t;
/**
  * @union       dpu_tmg_hsync_mask_start_t
  * @address     0x01d0
  * @brief       ipi hsync mask start ln
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_hsync_mask_start : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nipi hsync开始屏蔽的位置，只能配置在VFP或者EXT_VFP区间配置，在Video Mode使用，表示从VFP指定行开始屏蔽IPI HSYNC输出（vsync为参考点） */
        unsigned int reserved_0           : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsync_mask_start_t;
/**
  * @union       dpu_tmg_hsync_mask_num_t
  * @address     0x01d4
  * @brief       ipi hsync mask ln number
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_hsync_mask_num : 20; /* W1P, reset: 0x00000, （只供DSI_TMG使用）（只能用CPU配置）\nipi hsync屏蔽数量，在Video Mode使用，表示从VFP屏蔽IPI HSYNC数量； */
        unsigned int reserved_0         : 12; /* NA, reserved */
    } reg;
} dpu_tmg_hsync_mask_num_t;
/**
  * @union       dpu_tmg_cmd_mode_sel_t
  * @address     0x0200
  * @brief       command mode select
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int command_mode :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\n配置Command Mode模式：\n0：手动模式；\n1：自动模式； */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_mode_sel_t;
/**
  * @union       dpu_tmg_cmd_te_sel_t
  * @address     0x0204
  * @brief       command te select
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int te_src_sel :  2; /* RW, reset: 0x0, （只供DSI_TMG使用）\n选择输出TE源：\n0：ddic 输出的te信号；\n1：dsi控制器输出的te信号；\n2：tmg寄存器产生的te标志； */
        unsigned int reserved_0 :  2; /* NA, Reserved */
        unsigned int te_mode    :  4; /* RW, reset: 0x0, （只供DSI_TMG使用）\n选择TE有效方式：\n0：Skip Frame按照Base帧率输出TE信号；\n1：Skip Frame按照Base帧率不输出TE信号；\n2：Skip Frame/Long-V期间TE保持为高电平；\n3：Skip Frame/Long-V期间TE保持为EM脉冲； */
        unsigned int reserved_1 : 24; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_te_sel_t;
/**
  * @union       dpu_tmg_cmd_te_det_sel_t
  * @address     0x0208
  * @brief       command te detect mode select
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int te_det_sel :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）（只能用CPU配置）\n选择TE有效方式：\n0：TE上升沿；\n1：不检测TE信号； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_te_det_sel_t;
/**
  * @union       dpu_tmg_cmd_mode_sw_te_t
  * @address     0x020c
  * @brief       command mode SW TE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_te      :  1; /* W1P, reset: 0x0, （只供DSI_TMG使用）（只能用CPU配置）\n配置Command Mode模式软件TE：\n0：不产生；\n1：产生； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_mode_sw_te_t;
/**
  * @union       dpu_tmg_cmd_wt_data_set_t
  * @address     0x0210
  * @brief       command wait data set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_wait_data_en   :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nCommand Mode防花屏使能：\n0：不开启；\n1：开启； */
        unsigned int reserved_0         :  3; /* NA, Reserved */
        unsigned int cmd_wait_data_tout : 28; /* RW, reset: 0x02625a0, （只供DSI_TMG使用）\n打开防花屏功能时，一直等待一帧数据发完，超过阈值时发生tout：防花屏阈值= 防花屏时间/IPI时钟周期 */
    } reg;
} dpu_tmg_cmd_wt_data_set_t;
/**
  * @union       dpu_tmg_cmd_wt_data_mis_te_htre_t
  * @address     0x0214
  * @brief       command wait data miss te threshold
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_wt_data_mis_te_thre : 28; /* RW, reset: 0x000000a, （只供DSI_TMG使用）\nCommand Mode防花屏时间超过该阈值是判断后续是否会miss te */
        unsigned int reserved_0              :  4; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_wt_data_mis_te_htre_t;
/**
  * @union       dpu_tmg_cmd_part_update_v_t
  * @address     0x0218
  * @brief       command partial update_v
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int partial_mode_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nCommand Mode局部刷新使能：\n0：不开启；\n1：开启； */
        unsigned int reserved_0      :  3; /* NA, Reserved */
        unsigned int vact_par        : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nCommand Mode局部刷V方向分辨率 */
        unsigned int reserved_1      :  8; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_part_update_v_t;
/**
  * @union       dpu_tmg_cmd_part_update_h_t
  * @address     0x021c
  * @brief       command partial update_h
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hact_par   : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n局部刷新H方向 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_part_update_h_t;
/**
  * @union       dpu_tmg_cmd_part_update_h_fsm_t
  * @address     0x0220
  * @brief       command partial update_h
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hact_fsm_par : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n局部刷新时：\n1.DSC数据格式:hact_fsm_par = (hact_par/6) + (（hact_par%6） ！= 0)；\n2. RGB数据格式：等于hact_par */
        unsigned int reserved_0   : 12; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_part_update_h_fsm_t;
/**
  * @union       dpu_tmg_ddic_vact_det_t
  * @address     0x0224
  * @brief       ddic vact det set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ddic_vact_det_en   :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nCommand Mode检测DDIC VACT区间的使能：\n0：不开启；\n1：开启； */
        unsigned int reserved_0         :  3; /* NA, Reserved */
        unsigned int ddic_vact_det_thre : 28; /* RW, reset: 0x0000000, （只供DSI_TMG使用）\nTE下降沿之后的规定行数才能认为是DDIC的VACT区间。 */
    } reg;
} dpu_tmg_ddic_vact_det_t;
/**
  * @union       dpu_tmg_ddic_te_debounce_t
  * @address     0x0228
  * @brief       ddic te debounce
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int te_debounce_in_time  : 16; /* RW, reset: 0x000f, （只供DSI_TMG使用）（只能用CPU配置）\nCommand Mode TE信号滤毛刺：保持高电平阈值： */
        unsigned int te_debounce_out_time : 16; /* RW, reset: 0x000f, （只供DSI_TMG使用）（只能用CPU配置）\nCommand Mode TE信号滤毛刺：保持低电平阈值： */
    } reg;
} dpu_tmg_ddic_te_debounce_t;
/**
  * @union       dpu_tmg_ddic_te_debounce_bypass_t
  * @address     0x022c
  * @brief       ddic te debounce bypass
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int te_debounce_bypass :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）（只能用CPU配置）\nCommand Mode TE信号滤毛刺功能bypass：\n0:使能TE滤毛刺功能；\n1：不使能TE滤毛刺功能； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_tmg_ddic_te_debounce_bypass_t;
/**
  * @union       dpu_tmg_ddic_te_tout_t
  * @address     0x0230
  * @brief       ddic te tout
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ddic_te_tout_det_en   :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nCommand Mode检测DDIC TE超时使能：\n0：不开启；\n1：开启； */
        unsigned int reserved_0            :  3; /* NA, Reserved */
        unsigned int ddic_te_tout_det_thre : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nCommand VFP结束后在规定的时间内没见到TE信号，则认为超时。 */
        unsigned int reserved_1            :  8; /* NA, reserved */
    } reg;
} dpu_tmg_ddic_te_tout_t;
/**
  * @union       dpu_tmg_vrr_en_set_t
  * @address     0x0250
  * @brief       vrr set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vrr_en     :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nVRR使能：\n0：不开启；\n1：开启； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_vrr_en_set_t;
/**
  * @union       dpu_tmg_vrr_ddic_em_set_t
  * @address     0x0254
  * @brief       vrr ddic em set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ddic_em_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nDDIC EM使能标志：\n0：不支持EM，VRR使用Skip Frame；\n1：支持EM； */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_tmg_vrr_ddic_em_set_t;
/**
  * @union       dpu_tmg_cmd_vrr_skip_em_t
  * @address     0x0258
  * @brief       command skip em te set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_act_skip_em_num : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\nte_mode=3时，TMG在DDICBase帧存在的TE个数 */
        unsigned int cmd_blk_skip_em_num : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\nte_mode=3时，TMG在DDIC Long-V或者1个Skip Frame需要跳过的TE个数。\n    1）当DDIC为Base帧率+Long-V时，REG_CMD_BLK_SKIP_EM_NUM等于DDIC Long-V区间输出的TE个数，此时REG_CMD_SKIP_TE_NUM = REG_CMD_ACT_SKIP_EM_NUM + REG_CMD_BLK_SKIP_EM_NUM.\n    2）当DDIC为Base帧率+Skip Frame时，REG_CMD_BLK_SKIP_EM_NUM等于DDIC 1个Skip Frame区间输出的TE个数，此时REG_CMD_SKIP_TE_NUM = CMD_ACT_SKIP_EM_NUM + （CMD_BLK_SKIP_EM_NUM * DDIC跳帧数量） */
    } reg;
} dpu_tmg_cmd_vrr_skip_em_t;
/**
  * @union       dpu_tmg_cmd_vrr_skip_frame_t
  * @address     0x025c
  * @brief       command skip frame te set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_skip_te_num : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\nte_mode=0时：\n1. TMG需要跳过的TE个数。te_mode=1时，也可通过配置此寄存器实现Skip Frame:\nte_mode=3：\n1. 如果DDIC存在Skip Frame，那么CMD_SKIP_TE_NUM=CMD_ACT_SKIP_EM_NUM + CMD_BLK_SKIP_EM_NUM * DDIC跳帧数量;\n2. 如果DDIC为Long-V形式，那么CMD_SKIP_TE_NUM=CMD_ACT_SKIP_EM_NUM + CMD_BLK_SKIP_EM_NUM */
        unsigned int reserved_0      : 16; /* NA, reserved */
    } reg;
} dpu_tmg_cmd_vrr_skip_frame_t;
/**
  * @union       dpu_tmg_vid_vrr_arp_en_t
  * @address     0x0260
  * @brief       Video ARP enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vid_det_te_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nVideo ARP使能标志：\n0：不支持ARP；\n1：支持ARP； */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_tmg_vid_vrr_arp_en_t;
/**
  * @union       dpu_tmg_vid_vrr_skip_t
  * @address     0x0264
  * @brief       Video skip Frame set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vid_skip_frame_num :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\nVideo ModeTMG需要跳过的Frame个数。 */
        unsigned int reserved_0         : 24; /* NA, reserved */
    } reg;
} dpu_tmg_vid_vrr_skip_t;
/**
  * @union       dpu_tmg_vrr_at_once_deadline_t
  * @address     0x0268
  * @brief       vrr deadline
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int at_once_deadline : 20; /* RW, reset: 0x00002, （只供DSI_TMG使用）\n配置VRR模式立即响应发生时刻的参考点：\n在此时刻之前（包括此配置时刻），下一帧进行送显；反之，则下下一帧进行送新图像。 */
        unsigned int reserved_0       : 12; /* NA, reserved */
    } reg;
} dpu_tmg_vrr_at_once_deadline_t;
/**
  * @union       dpu_tmg_vrr_at_once_en_t
  * @address     0x026c
  * @brief       vrr enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vrr_at_once :  1; /* W1P, reset: 0x0, （只供DSI_TMG使用）（只能用CPU配置）\nVRR立即响应使能：\n0：不触发；\n1：触发； */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_tmg_vrr_at_once_en_t;
/**
  * @union       dpu_tmg_mi_sync_set_t
  * @address     0x0290
  * @brief       mi sync enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mi_sync_en       :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nmi-sync使能：\n0：关闭mi-sync功能\n1：开启mi-sync功能 */
        unsigned int reserved_0       :  3; /* NA, Reserved */
        unsigned int ms_cwu_tout_thre : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\nmi-sync使能打开时，硬件会自动检测软件延迟下发新帧时间，硬件自动计算延迟的CWU个数，*_cwu_cnt超过配置阈值时：\nCommand Mode按需刷：如果超时按照按需不刷进行下一帧；\n广义Video Mode：如果超时，下一帧进行DPU自刷新； */
        unsigned int reserved_1       : 12; /* NA, reserved */
    } reg;
} dpu_tmg_mi_sync_set_t;
/**
  * @union       dpu_tmg_cfg_window_mode_t
  * @address     0x02b0
  * @brief       configure window mode
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_window_mode :  1; /* RW, reset: 0x0, 配置窗口的模式：(DP固定配置为0)\n0：普通模式，参考点为Vsync起始点 ；\n1：CWU模式，参考点为CWU的起始点； */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_tmg_cfg_window_mode_t;
/**
  * @union       dpu_tmg_nml_cmdlist_start_t
  * @address     0x02b4
  * @brief       Normal cfg window ln start
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ln_start : 20; /* RW, reset: 0x00000, 配置窗口的起始点所在行：（vsync为参考点）\n1. 在Base帧率下需要大于VSA+VBP+VACT；\n2.如果存在Skip Frame并且需要进入ulps，此寄存器可以配置在Vact区间，上述约束不存在； */
        unsigned int reserved_0       : 12; /* NA, reserved */
    } reg;
} dpu_tmg_nml_cmdlist_start_t;
/**
  * @union       dpu_tmg_nml_cmdlist_end_t
  * @address     0x02b8
  * @brief       Normal cfg window ln end
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ln_end : 20; /* RW, reset: 0x00000, 配置窗口结束点所在行：（vsync为参考点）\n1.需要大于CMDLIST_LN_START，并且小于Vtotal-1 */
        unsigned int reserved_0     : 12; /* NA, reserved */
    } reg;
} dpu_tmg_nml_cmdlist_end_t;
/**
  * @union       dpu_tmg_nml_cmdlist_cycle_start_t
  * @address     0x02bc
  * @brief       Normal cfg window cycle start
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cycle_start : 20; /* RW, reset: 0x00000, 配置窗口开始点所在行的具体cycle：（hsync为参考点） */
        unsigned int reserved_0          : 12; /* NA, reserved */
    } reg;
} dpu_tmg_nml_cmdlist_cycle_start_t;
/**
  * @union       dpu_tmg_nml_cmdlist_cycle_end_t
  * @address     0x02c0
  * @brief       Normal cfg window cycle end
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cycle_end : 20; /* RW, reset: 0x00000, 配置窗口结束点所在行的具体cycle：（hsync为参考点） */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_nml_cmdlist_cycle_end_t;
/**
  * @union       dpu_tmg_cwu_num_index_t
  * @address     0x02c4
  * @brief       cwu cfg window num and index
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cwu_num    : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\n配置在当帧的CWU的数量 */
        unsigned int cwu_index  : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\n指示在当帧的第几个CWU输出配置窗口 */
    } reg;
} dpu_tmg_cwu_num_index_t;
/**
  * @union       dpu_tmg_cwu_unit_t
  * @address     0x02c8
  * @brief       cwu cfg window unit
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cwu_unit   : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\n配置在当帧的一个CWU的存在行数量 */
        unsigned int cwu_rem    : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\n当cwu_unit不能被Vtotal整除时的余数，公式：cwu_rem = Vtotal - cwu_unit x _cwu_num; */
    } reg;
} dpu_tmg_cwu_unit_t;
/**
  * @union       dpu_tmg_cwu_base_last_cwu_t
  * @address     0x02cc
  * @brief       cwu base last cwu
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cwu_base_num : 16; /* RW, reset: 0x0000, （只供DSI_TMG使用）\nBase帧率下最后一个CWU的位置 */
        unsigned int reserved_0   : 16; /* NA, reserved */
    } reg;
} dpu_tmg_cwu_base_last_cwu_t;
/**
  * @union       dpu_tmg_cwu_index_start_position_t
  * @address     0x02d0
  * @brief       cwu at once vcnt update set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cwu_index_start_pos : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n当配置窗口为CWU模式时，真实配置窗口所在的CWU的起始点位置行号：（vsync为参考点）\n配置值=CWU_UNIT*（CWU_INDEX-1）+CWU_REM */
        unsigned int reserved_0          : 12; /* NA, reserved */
    } reg;
} dpu_tmg_cwu_index_start_position_t;
/**
  * @union       dpu_tmg_cwu_base_start_position_t
  * @address     0x02d4
  * @brief       cwu at once vcnt update set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cwu_base_start_pos : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\n当配置窗口为CWU模式时，Base帧率最后一个CWU起始点的位置行号：（vsync为参考点）\n配置值=CWU_UNIT*（CWU_BASE_NUM-1）+CWU_REM */
        unsigned int reserved_0         : 12; /* NA, reserved */
    } reg;
} dpu_tmg_cwu_base_start_position_t;
/**
  * @union       dpu_tmg_dimming_cfg0_t
  * @address     0x02d8
  * @brief       dimming cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dimming_en      :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nTMG在dimming使能 */
        unsigned int reserved_0      :  3; /* NA, Reserved */
        unsigned int dimming_seq_num :  4; /* RW, reset: 0x0, （只供DSI_TMG使用）\nTMG在dimming过程中需要的帧率序列个数 */
        unsigned int reserved_1      : 24; /* NA, reserved */
    } reg;
} dpu_tmg_dimming_cfg0_t;
/**
  * @union       dpu_tmg_dimming_cfg1_t
  * @address     0x02dc
  * @brief       dimming cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq0_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence0时的misync超时阈值； */
        unsigned int seq0_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence0停留的次数； */
        unsigned int seq1_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence1时的misync超时阈值； */
        unsigned int seq1_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence1停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg1_t;
/**
  * @union       dpu_tmg_dimming_cfg2_t
  * @address     0x02e0
  * @brief       dimming cfg2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq2_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence2时的misync超时阈值； */
        unsigned int seq2_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence2停留的次数； */
        unsigned int seq3_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence3时的misync超时阈值； */
        unsigned int seq3_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence3停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg2_t;
/**
  * @union       dpu_tmg_dimming_cfg3_t
  * @address     0x02e4
  * @brief       dimming cfg3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq4_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence4时的misync超时阈值； */
        unsigned int seq4_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence4停留的次数； */
        unsigned int seq5_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence5时的misync超时阈值； */
        unsigned int seq5_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence5停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg3_t;
/**
  * @union       dpu_tmg_dimming_cfg4_t
  * @address     0x02e8
  * @brief       dimming cfg4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq6_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence6时的misync超时阈值； */
        unsigned int seq6_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence6停留的次数； */
        unsigned int seq7_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence7时的misync超时阈值； */
        unsigned int seq7_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence7停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg4_t;
/**
  * @union       dpu_tmg_dimming_cfg5_t
  * @address     0x02ec
  * @brief       dimming cfg5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq8_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence8时的misync超时阈值； */
        unsigned int seq8_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence8停留的次数； */
        unsigned int seq9_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence9时的misync超时阈值； */
        unsigned int seq9_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence9停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg5_t;
/**
  * @union       dpu_tmg_dimming_cfg6_t
  * @address     0x02f0
  * @brief       dimming cfg6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq10_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence10时的misync超时阈值； */
        unsigned int seq10_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence10停留的次数； */
        unsigned int seq11_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence11时的misync超时阈值； */
        unsigned int seq11_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence11停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg6_t;
/**
  * @union       dpu_tmg_dimming_cfg7_t
  * @address     0x02f4
  * @brief       dimming cfg7
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq12_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence12时的misync超时阈值； */
        unsigned int seq12_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence12停留的次数； */
        unsigned int seq13_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence13时的misync超时阈值； */
        unsigned int seq13_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence13停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg7_t;
/**
  * @union       dpu_tmg_dimming_cfg8_t
  * @address     0x02f8
  * @brief       dimming cfg8
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int seq14_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence14时的misync超时阈值； */
        unsigned int seq14_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence14停留的次数； */
        unsigned int seq15_tout_thre    : 10; /* RW, reset: 0x000, （只供DSI_TMG使用）\nTMG在dimming sequence15时的misync超时阈值； */
        unsigned int seq15_repeat_times :  6; /* RW, reset: 0x00, （只供DSI_TMG使用）\nTMG在dimming sequence15停留的次数； */
    } reg;
} dpu_tmg_dimming_cfg8_t;
/**
  * @union       dpu_tmg_doze_rising_t
  * @address     0x0300
  * @brief       doze request rising
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int doze_enter_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\ndoze使能信号：\n0：不允许产生进入DOZE的请求信号\n1：允许产生进入DOZE的请求信号 */
        unsigned int reserved_0    :  3; /* NA, Reserved */
        unsigned int doze_dly_fm   :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n在Base帧率下发送完数据的EOF后多少帧后产生进入DOZE的请求信号 */
        unsigned int doze_ln_start : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nDOZE窗口的起始点距离Vsync上升沿多少条line（vsync为参考点） */
    } reg;
} dpu_tmg_doze_rising_t;
/**
  * @union       dpu_tmg_doze_falling_t
  * @address     0x0304
  * @brief       doze request falling
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int doze_pre_fm :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n正常显示下比当前Skip Frame结束点提前多少个Vsync开始计数 */
        unsigned int doze_ln_end : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nDOZE窗口的起始点距离Vsync上升沿多少条line（vsync为参考点） */
        unsigned int reserved_0  :  4; /* NA, reserved */
    } reg;
} dpu_tmg_doze_falling_t;
/**
  * @union       dpu_tmg_pwdw_rising_t
  * @address     0x0308
  * @brief       Power rising
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_pw_en         :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\npartition下电使能信号：\n0：不允许产生partition上下电的请求中断；\n1：允许产生partition上下电的请求中断； */
        unsigned int reserved_0         :  3; /* NA, Reserved */
        unsigned int part_pwdw_dly_fm   :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n在Base帧率下发送完数据的EOF后多少帧后产生partition下电的请求中断 */
        unsigned int part_pwdw_ln_start : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\npartition下电的请求中断距离Vsync上升沿多少条line（vsync为参考点） */
    } reg;
} dpu_tmg_pwdw_rising_t;
/**
  * @union       dpu_tmg_pw_ready_thre_t
  * @address     0x030c
  * @brief       Power rising
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pw_ready_thre : 14; /* RW, reset: 0x0000, （只供DSI_TMG使用）\npartition上电阈值： */
        unsigned int reserved_0    : 18; /* NA, reserved */
    } reg;
} dpu_tmg_pw_ready_thre_t;
/**
  * @union       dpu_tmg_ulps_enter_t
  * @address     0x0310
  * @brief       ulps request enter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ulps_en             :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\npartition下电使能信号：\n0：不允许产生partition上下电的请求中断；\n1：允许产生partition上下电的请求中断； */
        unsigned int reserved_0          :  3; /* NA, Reserved */
        unsigned int ulps_enter_dly_fm   :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n在Base帧率下发送完数据的EOF后多少帧后产生ulps进入的请求中断 */
        unsigned int ulps_enter_ln_start : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nulps进入的请求中断距离Vsync上升沿多少条line（vsync为参考点） */
    } reg;
} dpu_tmg_ulps_enter_t;
/**
  * @union       dpu_tmg_idle_dvfs_gap_t
  * @address     0x0314
  * @brief       tmg idle dvfs gap number
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_dvfs_gap_num : 20; /* RW, reset: 0x00001, （只供DSI_TMG使用）\neof到配置窗口起始点的间距大于该寄存器时，TMG才会输出 */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_idle_dvfs_gap_t;
/**
  * @union       dpu_tmg_auto_cg_set_t
  * @address     0x0318
  * @brief       ip auto clock gating set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_cg_gap_num :  8; /* RW, reset: 0x0d, 配置顶层开关钟投票的提前开钟时间和延迟关钟时间 */
        unsigned int cg_gap_num     :  8; /* RW, reset: 0x05, 配置提前开钟时间和延迟关钟时间 */
        unsigned int reserved_0     : 16; /* NA, reserved */
    } reg;
} dpu_tmg_auto_cg_set_t;
/**
  * @union       dpu_tmg_sram_lp_rising_t
  * @address     0x031c
  * @brief       sram lp rising
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sram_lp_enter_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\nsram lp使能信号：\n0：不允许产生进入sraml lp的请求信号\n1：允许产生进入sraml lp的请求信号 */
        unsigned int reserved_0       :  3; /* NA, Reserved */
        unsigned int sram_lp_dly_fm   :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n在Base帧率下发送完数据的EOF后多少帧后产生进入sraml lp的请求信号 */
        unsigned int sram_lp_ln_start : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nsraml lp窗口的起始点距离Vsync上升沿多少条line（vsync为参考点） */
    } reg;
} dpu_tmg_sram_lp_rising_t;
/**
  * @union       dpu_tmg_sram_lp_falling_t
  * @address     0x0320
  * @brief       sram lp falling
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sram_lp_pre_fm :  8; /* RW, reset: 0x00, （只供DSI_TMG使用）\n正常显示下比当前Skip Frame结束点提前多少个Vsync开始计数 */
        unsigned int sram_lp_ln_end : 20; /* RW, reset: 0x00000, （只供DSI_TMG使用）\nsraml lp窗口的起始点距离Vsync上升沿多少条line（vsync为参考点） */
        unsigned int reserved_0     :  4; /* NA, reserved */
    } reg;
} dpu_tmg_sram_lp_falling_t;
/**
  * @union       dpu_tmg_underflow_lp_enable_t
  * @address     0x032c
  * @brief       underflow lp en
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int underflow_lp_en :  8; /* RW, reset: 0x0f, 发生underflow时，每个bit对应低功耗功能是否屏蔽：\n0：相关低功耗功能不参考underflow信息；\n1：相关低功耗功能参考underflow信息，发生underflow不使能先关低功耗功能。\n[7]:deep lp11;\n[6]:Doze;\n[5]:sram lp;\n[4]:part上下电中断；\n[3]:ulps进入退出中断；\n[2]:dvfs;\n[1]:顶层关钟投票；\n[0]:tmg和obuffer时钟门控； */
        unsigned int reserved_0      : 24; /* NA, reserved */
    } reg;
} dpu_tmg_underflow_lp_enable_t;
/**
  * @union       dpu_tmg_auto_test_mode_t
  * @address     0x0340
  * @brief       auto test mode set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int auto_selftest_en   :  1; /* RW, reset: 0x0, TMG自测模式使能：\n0：关闭；\n1：打开； */
        unsigned int auto_selftest_src  :  1; /* RW, reset: 0x0, TMG自测模式数据来源：\n0：TMG本身产生；\n1：TPG产生； */
        unsigned int reserved_0         :  2; /* NA, Reserved */
        unsigned int auto_selftest_mode :  4; /* RW, reset: 0x0, 自测模式输出纯色图：\n0：全红；\n1：全绿；\n2：全蓝；\n3：手动配置数据 */
        unsigned int reserved_1         : 24; /* NA, reserved */
    } reg;
} dpu_tmg_auto_test_mode_t;
/**
  * @union       dpu_tmg_auto_test_manu_t
  * @address     0x0344
  * @brief       auto test manual set
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int auto_selftest_man_rgb : 30; /* RW, reset: 0x00000000, RGB101010/RGB888手动配置数据 */
        unsigned int reserved_0            :  2; /* NA, reserved */
    } reg;
} dpu_tmg_auto_test_manu_t;
/**
  * @union       dpu_tmg_auto_gen_reload_t
  * @address     0x0348
  * @brief       tmg self reload gen
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int self_gen_reload_pls :  1; /* W1P, reset: 0x0, TMG内部产生reload信号（只能用CPU配置） */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_tmg_auto_gen_reload_t;
/**
  * @union       dpu_tmg_timstamp_low_t
  * @address     0x0370
  * @brief       timestamp high word
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sys_timstamp_gray_vsync0 : 32; /* RO, reset: 0x00000000, 只读寄存器，记录Vsync时间点(低32位) */
    } reg;
} dpu_tmg_timstamp_low_t;
/**
  * @union       dpu_tmg_timstamp_high_t
  * @address     0x0374
  * @brief       timestamp low word
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sys_timstamp_gray_vsync1 : 32; /* RO, reset: 0x00000000, 只读寄存器，记录Vsync时间点(低32位) */
    } reg;
} dpu_tmg_timstamp_high_t;
/**
  * @union       dpu_tmg_tmg_debug_en_t
  * @address     0x0390
  * @brief       tmg debug enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_crc_en               :  1; /* RW, reset: 0x0, IPI CRC检测使能：\n0：不开启；\n1：开启； */
        unsigned int underflow_cnt_en         :  1; /* RW, reset: 0x0, underflow记录功能使能：\n0：不开启；\n1：开启； */
        unsigned int ddic_te_drift_en         :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\n配置Command Mode模式检测TE漂移使能：\n0：不开启；\n1：开启； */
        unsigned int mipi_ulps_st_det_en      :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\n检测MIPI ULPS状态使能：\n0：不开启；\n1：开启； */
        unsigned int ipi_halt_det_en          :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\n检测IPI HALT状态使能：\n0：不开启；\n1：开启； */
        unsigned int ipi_dataen_bubble_det_en :  1; /* RW, reset: 0x0, （只供DSI_TMG使用）\n检测IPI DATAEN气泡：\n0：不开启；\n1：开启； */
        unsigned int reserved_0               : 26; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_debug_en_t;
/**
  * @union       dpu_tmg_tmg_debug_crc_set_t
  * @address     0x0394
  * @brief       ipi data crc init
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_data_crc_xor_out : 16; /* RW, reset: 0x0000, ipi接口数据ipi_data1的CRC值\n[31:16] ipi_data3_crc\n[15:0]  ipi_data2_crc */
        unsigned int ipi_data_crc_init    : 16; /* RW, reset: 0x0000, ipi接口数据ipi_data1的CRC值\n[31:16] ipi_data1_crc\n[15:0]   ipi_data0_crc */
    } reg;
} dpu_tmg_tmg_debug_crc_set_t;
/**
  * @union       dpu_tmg_tmg_obuf_debug_0_t
  * @address     0x0398
  * @brief       obuf water line debug0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_lvl_cnt_start : 20; /* RW, reset: 0x00000, 计算obuffer水线平均值的起始点：\nVSA+VBP<= 该寄存器<= VSA+VBP+VACT-1 */
        unsigned int reserved_0         : 12; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_obuf_debug_0_t;
/**
  * @union       dpu_tmg_tmg_obuf_debug_1_t
  * @address     0x039c
  * @brief       obuf water line debug1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_lvl_cnt_end : 20; /* RW, reset: 0x00000, 计算obuffer水线平均值的结束点点：\nVSA+VBP<= 该寄存器<= VSA+VBP+VACT-1 */
        unsigned int reserved_0       : 12; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_obuf_debug_1_t;
/**
  * @union       dpu_tmg_tmg_obuf_debug_2_t
  * @address     0x03a0
  * @brief       obuf water line debug2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_lvl_cnt_1to4 : 20; /* RW, reset: 0x00000, 第一个obuffer水线寄存点：\nVSA+VBP<= 该寄存器<= VSA+VBP+VACT-1 */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_obuf_debug_2_t;
/**
  * @union       dpu_tmg_tmg_obuf_debug_3_t
  * @address     0x03a4
  * @brief       obuf water line debug3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_lvl_cnt_2to4 : 20; /* RW, reset: 0x00000, 第二个obuffer水线寄存点：\nVSA+VBP<= 该寄存器<= VSA+VBP+VACT-1 */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_obuf_debug_3_t;
/**
  * @union       dpu_tmg_tmg_obuf_debug_4_t
  * @address     0x03a8
  * @brief       obuf water line debug4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_lvl_cnt_3to4 : 20; /* RW, reset: 0x00000, 第三个obuffer水线寄存点：\nVSA+VBP<= 该寄存器<= VSA+VBP+VACT-1 */
        unsigned int reserved_0        : 12; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_obuf_debug_4_t;
/**
  * @union       dpu_tmg_tmg_debug_work_en_t
  * @address     0x03b0
  * @brief       tmg work enable debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_work_en :  1; /* RO, reset: 0x0, TMG使能信号shadow后的状态：\n0：TMG开启状态；\n1：TMG关闭状态； */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_tmg_tmg_debug_work_en_t;
/**
  * @union       dpu_tmg_tmg_debug_crc01_t
  * @address     0x03b4
  * @brief       ipi data crc01
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_data_crc_01 : 32; /* RO, reset: 0x00000000, ipi接口数据ipi_data1的CRC值\n[31:16] ipi_data1_crc\n[15:0]   ipi_data0_crc */
    } reg;
} dpu_tmg_tmg_debug_crc01_t;
/**
  * @union       dpu_tmg_tmg_debug_crc23_t
  * @address     0x03b8
  * @brief       ipi data crc23
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_data_crc_23 : 32; /* RO, reset: 0x00000000, ipi接口数据ipi_data1的CRC值\n[31:16] ipi_data3_crc\n[15:0]  ipi_data2_crc */
    } reg;
} dpu_tmg_tmg_debug_crc23_t;
/**
  * @union       dpu_tmg_tmg_debug_crc01_sbs_t
  * @address     0x03bc
  * @brief       ipi data crc01 sbs
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_data_crc_01_sbs : 32; /* RO, reset: 0x00000000, sbs ipi1接口数据ipi_data1的CRC值\n[31:16] ipi_data1_crc_sbs\n[15:0]   ipi_data0_crc_sbs */
    } reg;
} dpu_tmg_tmg_debug_crc01_sbs_t;
/**
  * @union       dpu_tmg_tmg_debug_crc23_sbs_t
  * @address     0x03c0
  * @brief       ipi data crc23 sbs
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ipi_data_crc_23_sbs : 32; /* RO, reset: 0x00000000, sbs ipi1接口数据ipi_data1的CRC值\n[31:16] SBS模式下，DSI TMG1 ipi_data3_crc\n[15:0]  SBS模式下，DSI TMG1 ipi_data2_crc */
    } reg;
} dpu_tmg_tmg_debug_crc23_sbs_t;
/**
  * @union       dpu_tmg_tmg_debug_v_t
  * @address     0x03c4
  * @brief       tmg v fsm debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_v_fsm_debug : 32; /* RO, reset: 0x00000000, [31:24] reserved\n[23:20] tcon_gen_vst_curr:TMG V方向状态机，可以查看内部V方向状态跳转，在TMG卡住的情况可以查看当前运行到哪个状态;\n[19:0]  tcon_gen_vcnt:TMG V方向计数器，在TMG卡住的情况可以查看当前运行到哪行; */
    } reg;
} dpu_tmg_tmg_debug_v_t;
/**
  * @union       dpu_tmg_tmg_debug_h_t
  * @address     0x03c8
  * @brief       tmg H fsm debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_h_fsm_debug : 32; /* RO, reset: 0x00000000, [31:23] reserved\n[22:20] tcon_gen_hst_curr:TMG H方向状态机，可以查看内部H方向状态跳转，在TMG卡住的情况可以查看当前运行到哪个状态;\n[19:0]  tcon_gen_hcnt:TMG h方向计数器，在TMG卡住的情况可以查看当前运行到哪个cycle; */
    } reg;
} dpu_tmg_tmg_debug_h_t;
/**
  * @union       dpu_tmg_tmg_debug_underflow_t
  * @address     0x03cc
  * @brief       tmg underflow cnt debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_underflow_cnt_debug : 32; /* RO, reset: 0x00000000, [31:30] reserved\n[29:16]: 记录一帧中多少行发生underflow次数，每帧eof会进行更新\n[15:14] reserved\n[13:0 ] : 记录多少帧发生underflow次数 */
    } reg;
} dpu_tmg_tmg_debug_underflow_t;
/**
  * @union       dpu_tmg_tmg_debug_ipi_if_t
  * @address     0x03d0
  * @brief       tmg ipi interface debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_ipi_debug : 32; /* RO, reset: 0x00000000, [31:9] reserved\n[8] :检测IPI接口上一行内dataen是否存在气泡：\n0：无气泡，1：存在气泡\n[7:6] reserved\n[5] :Command Mode 一帧内有ipi frame start和end动态侦测（只供DSI_TMG使用）\n[4] :Command Mode 一帧内ipi frame start和end是否成对出现，不是成对出现则拉高此信号（只供DSI_TMG使用）\n[3:2] reserved\n[1] :SBS模式下，检查DSI_TMG1是否产生了halt信号（只供DSI_TMG使用）\n[0] :检查DSI_TMG0是否产生了halt信号（只供DSI_TMG使用） */
    } reg;
} dpu_tmg_tmg_debug_ipi_if_t;
/**
  * @union       dpu_tmg_tmg_debug_ip_t
  * @address     0x03d4
  * @brief       tmg ipi debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_afifo_and_ctrl_debug : 32; /* RO, reset: 0x00000003, [31:15]:reserved\n[14]: ipi hsync mask flag\n[13]: ipi hsync真实mask位置；\n[12]:TMG输出给OBuffer工作状态\n[11]:SBS模式下，TMG输出给Obubffer可写入数据的指示信号；\n[10]:TMG输出给Obubffer可写入数据的指示信号；\n[9]: SBS模式下， obuf1输出数据有效使能；\n[8]: obuf输出数据有效使能；\n[7:6] :reserved\n[5]: DCON模块工作区间；\n[4]:TMG配置时钟门控使能\n[3]:SBS模式下，afifo1 full标志信号\n[2]:afifo0 full标志信号\n[1]:SBS模式下，afifo1 empty标志信号\n[0]:afifo0 full标志信号 */
    } reg;
} dpu_tmg_tmg_debug_ip_t;
/**
  * @union       dpu_tmg_tmg_debug_lp_t
  * @address     0x03d8
  * @brief       tmg low power debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_lp_debug : 32; /* RO, reset: 0x0000000f, [31:18]:reserved\n[17]: DCON模块工作区间；\n[16]:顶层关钟投票信号\n[15]:reserved\n[14]:SBS模式下，MIPI1 deep lp11的core busy信号拉低太晚了（只供DSI_TMG使用）\n[13]:MIPI0 deep lp11的core busy信号拉低太晚了（只供DSI_TMG使用）\n[12]:deep lp11有效标志（只供DSI_TMG使用）\n[11]:reserved\n[10]:SBS模式下，vact区间MIPI1的ulps状态。（只供DSI_TMG使用）\n[9]:vact区间MIPI0的ulps状态。（只供DSI_TMG使用）\n[8]:SBS模式下，MIPI1 hibernate st拉低错误（只供DSI_TMG使用）\n[7]:SBS模式下，MIPI1 hibernate st拉高错误（只供DSI_TMG使用）\n[6]:MIPI0 hibernate st拉低错误（只供DSI_TMG使用）\n[5]:MIPI0 hibernate st拉高错误（只供DSI_TMG使用）\n[4]:hibernate请求信号。（只供DSI_TMG使用）\n[3]:TMG输出的dpu idle dvfs信号（只供DSI_TMG使用）\n[2]:TMG输出的part power up ready信号（只供DSI_TMG使用）\n[1]:sram lp请求信号（只供DSI_TMG使用）\n[0]:DPU doze请求信号 */
    } reg;
} dpu_tmg_tmg_debug_lp_t;
/**
  * @union       dpu_tmg_tmg_debug_mi_sync_t
  * @address     0x03dc
  * @brief       tmg mi sync debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_mi_sync_debug : 32; /* RO, reset: 0x00000001, [31:25]:reserved\n[24]:Mi-Sync退出标志；\n[23]:Mi-Sync进入标志；\n[22]:CWU模式，真实配置窗口所在的CWU区间；\n[21]:CWU模式，最后一个CWU区间；\n[20]:CWU模式，第一个CWU区间；\n[19:17]:reserved\n[16]:Mi-sync模式中软件准备超时标志，超时时拉高（只供DSI_TMG使用）\n[15:0]:Mi-Sync中EM数量的计数器（只供DSI_TMG使用） */
    } reg;
} dpu_tmg_tmg_debug_mi_sync_t;
/**
  * @union       dpu_tmg_tmg_debug_vrr_t
  * @address     0x03e0
  * @brief       tmg vrr debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_vrr_debug : 32; /* RO, reset: 0x00000002, [31:16]:reserved\n[15:8]:VRR时的跳帧计数器（只供DSI_TMG使用）\n[7]:reserved\n[6]:TMG正在发生立即响应标志（DSI_TMG使用）\n[5]:CWU模式VRR立即响应处理完成信号（只供DSI_TMG使用）\n[4]:非CWU模式VRR立即响应处理完成信号（只供DSI_TMG使用）\n[3]:TMG刷新新图像标志\n[2]:业务帧率vsync中断帧（只供DSI_TMG使用）\n[1]:VRR功能关闭时保持一直为1，VRR功能开启时，表示为跳帧的最后一帧\n[0]:TMG送显帧标志：（只供DSI_TMG使用）\n        0：当前帧不送显\n        1：当前帧送显 */
    } reg;
} dpu_tmg_tmg_debug_vrr_t;
/**
  * @union       dpu_tmg_tmg_debug_te_defit_t
  * @address     0x03e4
  * @brief       tmg te drift debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_te_debug : 32; /* RO, reset: 0x00000000, [31:24]:reserved\n[23]:ddic vact区间标志；\n[22]:最终给状态机时钟的有效TE信号；\n[21]:ipi_tear_st；\n[20]：DDIC TE；\n[19:0]:记录TMG VFP结束后距离TE上升沿的距离（只供DSI_TMG使用）  */
    } reg;
} dpu_tmg_tmg_debug_te_defit_t;
/**
  * @union       dpu_tmg_tmg_debug_wait_data_t
  * @address     0x03e8
  * @brief       tmg wait data debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_wait_data_debug : 32; /* RO, reset: 0x00000000, [31:28] : reserved\n[27:0]:记录一帧的防花屏时间（只供DSI_TMG使用） */
    } reg;
} dpu_tmg_tmg_debug_wait_data_t;
/**
  * @union       dpu_tmg_tmg_debug_ipi_ctrl_t
  * @address     0x03ec
  * @brief       tmg ipi ctrl debug
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_ipi_ctrl_debug : 32; /* RO, reset: 0x00000000, [31]: ddic te\n[30]:TMG PRE reload信号\n[29]:TMG Real reload信号\n[28]:deep lp11 en\n[27]:ipi shutdn\n[26]:ipi colorm\n[25]:core busy sbs\n[24]:core busy \n[23]:ipi tear st sbs\n[22]:ipi tear st\n[21]:hibernate st sbs\n[20]:hibernate st \n[19]:ulps st sbs\n[18]:ulps st\n[17]:ipi_halt_sbs\n[16]:ipi_halt\n[15]:ipi_hibernate_req\n[14]:ipi tear req\n[13]:ipi frame start\n[12]:ipi frame end\n[11]:ipi dataen3\n[10]:ipi dataen2\n[9]:ipi dataen1\n[8]:ipi dataen0\n[7]:ipi hsync3\n[6]:ipi hsync2\n[5]:ipi hsync1\n[4]:ipi hsync0\n[3]:ipi vsync3\n[2]:ipi vsync2\n[1]:ipi vsync1\n[0]:ipi vsync0 */
    } reg;
} dpu_tmg_tmg_debug_ipi_ctrl_t;


#endif /* __DPU_TMG_REGIF_H__ */
